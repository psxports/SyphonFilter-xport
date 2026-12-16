#include "game.h"
#include "hog.h"

static uint32 hog_stream_range(const HOG_STREAM_HEADER *directory, const char *name, uint32 *offset_ret, uint32 *bytes_ret);

static const HOG_HEADER *hog_header_view(const HOG_ARCHIVE *archive)
{
    if (!archive->data || archive->size < sizeof(HOG_HEADER) || archive->size > archive->capacity || ((uintptr)archive->data & 3u))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: malformed native HOG prefix\n"));
        abort();
    }
    return (const HOG_HEADER *)archive->data;
}

static char *hog_name_view(const HOG_ARCHIVE *archive, uint32 names, uint32 offset)
{
    if (names > archive->size || offset >= archive->size - names)
        goto invalid;
    char *text = (char *)archive->data + names + offset;
    if (!memchr(text, 0, archive->size - names - offset))
        goto invalid;
    return text;
invalid:
    DEBUG_OUTPUT(fprintf(stderr, "SF: HOG name exceeds its native file buffer\n"));
    abort();
}

static uint32 hog_names_match(const char *left, const char *right)
{
    return strcmp(left, right) == 0;
}

static sint32 hog_entry_data(const HOG_ARCHIVE *archive, sint32 idx, uint8 **data_ret)
{
    if (!archive || !archive->data || !data_ret)
        return 1;
    if (idx < 0)
        return 14;
    const HOG_HEADER *header = hog_header_view(archive);
    if (idx >= (sint32)header->count)
        return 14;
    uint32 entry_offset = header->offsets_offset + ((uint32)idx << 2);
    if (entry_offset & 3 || entry_offset > archive->size || sizeof(uint32) > archive->size - entry_offset)
        goto invalid;
    const uint32 *entry = (const uint32 *)(archive->data + entry_offset);
    uint32 offset = header->data_offset + *entry;
    if (offset > archive->size)
        goto invalid;
    *data_ret = archive->data + offset;
    return 0;
invalid:
    DEBUG_OUTPUT(fprintf(stderr, "SF: HOG entry exceeds its native file buffer\n"));
    abort();
}

static sint32 hog_find_data(const HOG_ARCHIVE *archive, const char *name, uint8 **data_ret)
{
    if (!archive || !archive->data || !name || !data_ret)
        return 1;
    const HOG_HEADER *header = hog_header_view(archive);
    if ((sint32)header->count <= 0)
        return 5;
    uint32 idx = 0, offset = 0;
    do
    {
        header = hog_header_view(archive);
        uint32 names = header->names_offset;
        char *candidate = hog_name_view(archive, names, offset);
        if (hog_names_match(name, candidate))
            break;
        header = hog_header_view(archive);
        names = header->names_offset;
        candidate = hog_name_view(archive, names, offset);
        offset += (uint32)strlen(candidate) + 1;
        header = hog_header_view(archive);
        ++idx;
    } while ((sint32)idx < (sint32)header->count);
    header = hog_header_view(archive);
    if ((sint32)idx >= (sint32)header->count)
        return 5;
    return hog_entry_data(archive, idx, data_ret);
}

typedef struct
{
    HOG_STREAM_HEADER *directory;
    uint32 sector;
} HOG_STREAM_SOURCE;

static HOG_STREAM_SOURCE streaming_hog;

static uint32 hog_stream_entry(const HOG_STREAM_HEADER *directory, const char *name, uint32 *entry_offset_ret, uint32 *idx_ret)
{
    HOG_ARCHIVE view = {(uint8 *)directory, sizeof(*directory), sizeof(*directory)};
    const HOG_HEADER *header = hog_header_view(&view);
    uint32 name_offset = header->names_offset;
    uint32 offsets_offset = header->offsets_offset;
    uint32 count;
    uint32 idx = 0;
    if (!header->count)
        return 0;
    do
    {
        char *candidate = hog_name_view(&view, 0, name_offset);
        if (hog_names_match(name, candidate))
            break;
        name_offset += (uint32)strlen(candidate) + 1;
        count = header->count;
        ++idx;
    } while (idx < count);
    if (idx >= header->count)
        return 0;
    uint32 entry_offset = offsets_offset + (idx << 2);
    if (entry_offset & 3 || entry_offset > sizeof(*directory) - sizeof(uint32))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: streaming HOG entry exceeds its sector header\n"));
        abort();
    }
    *entry_offset_ret = entry_offset;
    *idx_ret = idx;
    return 1;
}

static uint32 hog_stream_extent(const HOG_STREAM_HEADER *directory, uint32 entry_offset, uint32 idx)
{
    const uint8 *bytes = (const uint8 *)directory;
    const uint32 *entry = (const uint32 *)(bytes + entry_offset);
    uint32 end, begin;
    if (idx == directory->prefix.count - 1)
    {
        end = directory->file_size;
        begin = *entry;
        return end - begin - 0x800;
    }
    uint32 next_offset = entry_offset + sizeof(uint32);
    if (next_offset > sizeof(*directory) - sizeof(uint32))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: streaming HOG next entry exceeds its sector header\n"));
        abort();
    }
    end = *(const uint32 *)(bytes + next_offset);
    begin = *entry;
    return end - begin;
}

sint32 hog_stream_select(const char *path, HOG_STREAM_HEADER *directory)
{
    FUNCTION_MARKER(0x800827A4, "SCUS_942.40");
    CdlFILE file;
    sint32 sector;
    if (!(EGSFileSearchCD(&file, path) != NULL))
        return 5;
    streaming_hog.directory = directory;
    sector = CdPosToInt(&file.pos);
    streaming_hog.sector = sector;
    return 0;
}

sint32 hog_stream_request(const char *name, uint32 *dst, uint32 capacity, uint32 payload, STREAM_DATA_COMPLETION callback)
{
    FUNCTION_MARKER(0x800827FC, "SCUS_942.40");
    uint32 offset, bytes, sector;
    if ((uint8)hog_stream_range(streaming_hog.directory, name, &offset, &bytes) == 0)
        return 5;
    if (capacity < bytes)
        return 31;
    sector = streaming_hog.sector + (offset >> 11);
    STREAM_BUFFER buffer = {dst, capacity};
    DataStream(buffer, sector, bytes >> 11, payload, callback);
    return 0;
}

sint32 hog_load(GAME_FILE *file, HOG_ARCHIVE *archive_ret, void *dst, uint32 capacity)
{
    FUNCTION_MARKER(0x800DF83C, "SCUS_942.40");
    GAME_FILE *handle = file;
    uint32 bytes, read_bytes;
    sint32 status;
    XASSERT(archive_ret != NULL);
    archive_ret->data = NULL;
    archive_ret->size = 0;
    archive_ret->capacity = 0;
    archive_ret->mark = NULL;
    status = EGSFileGetFileSize(handle, &bytes);
    if (status)
    {
        game_file_close(&handle);
        return status;
    }
    if (dst)
    {
        if (capacity < bytes)
        {
            EGSDebugAssert(1, NULL, diagnostic_file_egshog, 216);
            DEBUG_OUTPUT(fprintf(stderr, "SF 800DF83C: supplied file buffer is too small\n"));
            abort();
        }
        archive_ret->data = dst;
        archive_ret->capacity = capacity;
    }
    else
    {
        archive_ret->mark = memory_get_heap();
        archive_ret->data = memory_alloc(bytes);
        archive_ret->capacity = bytes;
        if (!archive_ret->data)
        {
            game_file_close(&handle);
            archive_ret->mark = NULL;
            return 3;
        }
    }
    status = game_file_read(handle, archive_ret->data, bytes, &read_bytes);
    archive_ret->size = read_bytes;
    if (status)
        game_file_close(&handle);
    else
        status = game_file_close(&handle);
    if (status && !dst)
    {
        memory_rewind(archive_ret->mark);
        archive_ret->data = NULL;
        archive_ret->size = 0;
        archive_ret->capacity = 0;
        archive_ret->mark = NULL;
    }
    return status;
}

sint32 hog_header_load(const char *path, GAME_FILE_BUFFER *header_ret)
{
    FUNCTION_MARKER(0x800DF99C, "SCUS_942.40");
    uint32 read_bytes, capacity = 2048;
    GAME_FILE *file;
    sint32 header_bytes;
    XASSERT(header_ret != NULL);
    void *mark = memory_get_heap();
    uint8 *buf = memory_alloc(2048);
    if (!buf)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_egshog, 254);
        DEBUG_OUTPUT(fprintf(stderr, "SF 800DF99C: required archive header allocation failed\n"));
        abort();
    }
    if (!path)
    {
        memory_rewind(mark);
        return 1;
    }
    if (game_file_open(path, &file))
    {
        memory_rewind(mark);
        return 4;
    }
    if (game_file_read(file, buf, 2048, &read_bytes))
    {
        game_file_close(&file);
        memory_rewind(mark);
        return 4;
    }
    const HOG_HEADER *header = (const HOG_HEADER *)buf;
    header_bytes = header->data_offset;
    if (header->data_offset < 2048)
        header_bytes = 2048;
    if (header_bytes > 2048)
    {
        /* sf-hog-header-sector-rounding: read the complete directory prefix */
        uint32 aligned_bytes = header_bytes + 2047u & 0xFFFFF800;
        capacity = aligned_bytes;
        memory_rewind(mark);
        buf = memory_alloc(aligned_bytes);
        if (!buf)
        {
            EGSDebugAssert(1, NULL, diagnostic_file_egshog, 280);
            DEBUG_OUTPUT(fprintf(stderr, "SF 800DF99C: required expanded archive header allocation failed\n"));
            abort();
        }
        if (game_file_rewind(file) || game_file_read(file, buf, aligned_bytes, &read_bytes))
        {
            game_file_close(&file);
            memory_rewind(mark);
            return 4;
        }
    }
    header_ret->data = buf;
    header_ret->size = read_bytes;
    header_ret->capacity = capacity;
    game_file_close(&file);
    return 0;
}

sint32 hog_open(const char *path, HOG_ARCHIVE **archive_ret)
{
    FUNCTION_MARKER(0x800DFB74, "SCUS_942.40");
    GAME_FILE *file;
    sint32 status;
    if (!path || !archive_ret)
        return 1;
    status = game_file_open(path, &file);
    if (status)
        return status;
    void *mark = memory_get_heap();
    HOG_ARCHIVE *archive = memory_alloc(sizeof(*archive));
    *archive_ret = archive;
    if (!archive)
    {
        game_file_close(&file);
        return 3;
    }
    status = hog_load(file, archive, NULL, 0);
    if (status)
    {
        memory_rewind(mark);
        *archive_ret = NULL;
    }
    else
        archive->mark = mark;
    return status;
}

sint32 hog_close(HOG_ARCHIVE **archive_ref)
{
    FUNCTION_MARKER(0x800DFC64, "SCUS_942.40");
    if (!archive_ref)
        return 1;
    HOG_ARCHIVE *archive = *archive_ref;
    if (!archive || !archive->data)
        return 1;
    void *mark = archive->mark;
    if (mark)
        memory_rewind(mark);
    *archive_ref = NULL;
    return 0;
}

sint32 hog_count(const HOG_ARCHIVE *archive)
{
    FUNCTION_MARKER(0x800DFCD0, "SCUS_942.40");
    if (!archive || !archive->data)
        return 1;
    return (sint32)hog_header_view(archive)->count;
}

sint32 hog_find(const HOG_ARCHIVE *archive, const char *name, uint8 **data_ret)
{
    FUNCTION_MARKER(0x800DFD64, "SCUS_942.40");
    return hog_find_data(archive, name, data_ret);
}

static sint32 hog_id(const HOG_ARCHIVE *archive, const char *name)
{
    FUNCTION_MARKER(0x800DFEB0, "SCUS_942.40");
    if (!archive || !archive->data || !name)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: missing native HOG name lookup input\n"));
        abort();
    }
    const HOG_HEADER *header = hog_header_view(archive);
    uint32 offset = 0, idx = 0;
    if ((sint32)header->count > 0)
    {
        do
        {
            uint32 names = header->names_offset;
            if (hog_names_match(name, hog_name_view(archive, names, offset)))
                break;
            header = hog_header_view(archive);
            names = header->names_offset;
            char *candidate = hog_name_view(archive, names, offset);
            offset += (uint32)strlen(candidate) + 1;
            header = hog_header_view(archive);
            ++idx;
        } while ((sint32)idx < (sint32)header->count);
    }
    header = hog_header_view(archive);
    return (sint32)idx < (sint32)header->count ? (sint32)idx : -1;
}

sint32 hog_name(const HOG_ARCHIVE *archive, sint32 idx, char **name_ret)
{
    FUNCTION_MARKER(0x800DFF9C, "SCUS_942.40");
    if (!archive || !archive->data || !name_ret)
        return 1;
    if (idx < 0)
        return 14;
    const HOG_HEADER *header = hog_header_view(archive);
    if (idx >= (sint32)header->count)
        return 14;
    uint32 offset = 0;
    for (sint32 skipped = 0; skipped < idx; ++skipped)
    {
        header = hog_header_view(archive);
        char *candidate = hog_name_view(archive, header->names_offset, offset);
        offset += (uint32)strlen(candidate) + 1;
    }
    header = hog_header_view(archive);
    *name_ret = hog_name_view(archive, header->names_offset, offset);
    return 0;
}

static uint32 hog_stream_range(const HOG_STREAM_HEADER *directory, const char *name, uint32 *offset_ret, uint32 *bytes_ret)
{
    FUNCTION_MARKER(0x800E0070, "SCUS_942.40");
    if (!directory || !name || !offset_ret || !bytes_ret)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: missing native streaming HOG range input\n"));
        abort();
    }
    uint32 entry_offset, idx;
    if (!hog_stream_entry(directory, name, &entry_offset, &idx))
        return 0;
    uint32 data_offset = directory->prefix.data_offset;
    const uint32 *entry = (const uint32 *)((const uint8 *)directory + entry_offset);
    uint32 payload_offset = *entry;
    *offset_ret = data_offset + payload_offset;
    *bytes_ret = hog_stream_extent(directory, entry_offset, idx);
    return 1;
}

sint32 hog_entry_buffer(const HOG_ARCHIVE *archive, sint32 idx, GAME_FILE_BUFFER *span_ret)
{
    if (!archive || !archive->data || !span_ret)
        return 1;
    if (idx < 0)
        return 14;
    const HOG_HEADER *header = hog_header_view(archive);
    if ((uint32)idx >= header->count)
        return 14;
    uint32 offsets_offset = header->offsets_offset;
    uint32 data_offset = header->data_offset;
    if (offsets_offset & 3 || offsets_offset > archive->size || data_offset > archive->size || header->count > (archive->size - offsets_offset) / sizeof(uint32))
        goto invalid;
    const uint32 *offsets = (const uint32 *)(archive->data + offsets_offset);
    uint32 begin = offsets[idx];
    uint32 end = archive->size - data_offset;
    if (begin > end)
        goto invalid;
    for (uint32 scan_idx = 0; scan_idx < header->count; ++scan_idx)
    {
        uint32 candidate = offsets[scan_idx];
        if (candidate > archive->size - data_offset)
            goto invalid;
        if (candidate > begin && candidate < end)
            end = candidate;
    }
    *span_ret = (GAME_FILE_BUFFER){archive->data + data_offset + begin, end - begin, end - begin};
    return 0;
invalid:
    DEBUG_OUTPUT(fprintf(stderr, "SF: HOG entry span exceeds its native file buffer\n"));
    abort();
}

sint32 hog_find_entry_buffer(const HOG_ARCHIVE *archive, const char *name, GAME_FILE_BUFFER *span_ret)
{
    if (!archive || !archive->data || !name || !span_ret)
        return 1;
    sint32 idx = hog_id(archive, name);
    if (idx < 0)
        return 5;
    return hog_entry_buffer(archive, idx, span_ret);
}
