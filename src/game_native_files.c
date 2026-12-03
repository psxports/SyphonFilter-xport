#include "game_draft.h"
#include "batch.h"
#include "psx_spu.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>

typedef struct SF_DATA_FILE
{
    const char *path;
    uint32 sector, size;
} SF_DATA_FILE;

#include "game_data_catalog.h"

typedef struct SF_MEDIA_FILE
{
    const char *path;
    uint32 sector, sectors, offset;
} SF_MEDIA_FILE;

#include "game_media_catalog.h"

static const SF_MEDIA_FILE *sf_media_sector_file(uint32 sector)
{
    size_t index;
    for (index = 0; index < sizeof(sf_media_files) / sizeof(sf_media_files[0]); ++index)
        if (sector >= sf_media_files[index].sector && sector - sf_media_files[index].sector < sf_media_files[index].sectors)
            return &sf_media_files[index];
    return NULL;
}

static FILE *sf_media_open(const SF_MEDIA_FILE *file)
{
    FILE *stream = xport_fopen(file->path, "rb");
    long length;
    if (!stream)
        return NULL;
    if (fseek(stream, 0, SEEK_END) != 0 || (length = ftell(stream)) < 0 || (uint32)length != file->offset + file->sectors * 2352u)
    {
        fclose(stream);
        return NULL;
    }
    return stream;
}

static const SF_DATA_FILE *sf_data_sector_file(uint32 sector)
{
    size_t index;
    for (index = 0; index < sizeof(sf_data_files) / sizeof(sf_data_files[0]); ++index)
    {
        const SF_DATA_FILE *file = &sf_data_files[index];
        if (sector >= file->sector && sector - file->sector < (file->size + 2047u) / 2048u)
            return file;
    }
    return NULL;
}

static int sf_data_path_matches(const char *path, const char *name)
{
    while (*path == '/' || *path == '\\')
        ++path;
    while (*name)
    {
        uint8 character = (uint8)*path++;
        if (character >= 'a' && character <= 'z')
            character -= 'a' - 'A';
        if (character == '\\')
            character = '/';
        if (character != (uint8)*name++)
            return 0;
    }
    return !*path || (path[0] == ';' && path[1] == '1' && !path[2]);
}

static FILE *sf_data_open(const SF_DATA_FILE *file)
{
    FILE *stream = xport_fopen(file->path, "rb");
    long length;
    if (!stream)
        return NULL;
    if (fseek(stream, 0, SEEK_END) != 0 || (length = ftell(stream)) < 0 || (uint32)length != file->size)
    {
        fclose(stream);
        return NULL;
    }
    return stream;
}

static sint32 sf_data_read_sector(FILE *stream, const SF_DATA_FILE *file, uint32 sector, uint8 output[2048])
{
    uint32 offset = (sector - file->sector) * 2048u;
    uint32 bytes = file->size - offset;
    if (bytes > 2048u)
        bytes = 2048u;
    if (fseek(stream, (long)offset, SEEK_SET) != 0 || xport_fread(output, 1, bytes, stream) != bytes)
        return 0;
    // original ordinary file sector tails are reviewed zero bytes
    memset(output + bytes, 0, 2048u - bytes);
    return 1;
}

static sint32 sf_data_source_sector(void *context, uint32 sector, uint8 buffer[2352], uint32 *sector_bytes)
{
    const SF_DATA_FILE *file = sf_data_sector_file(sector);
    FILE *stream;
    sint32 result;
    if (!file)
    {
        const SF_MEDIA_FILE *media = sf_media_sector_file(sector);
        CdlLOC location;
        if (!media || !(stream = sf_media_open(media)))
            return 0;
        result = fseek(stream, (long)(media->offset + (sector - media->sector) * 2352u), SEEK_SET) == 0 && xport_fread(buffer, 1, 2352u, stream) == 2352u;
        fclose(stream);
        if (!result || !CdIntToPos((sint32)sector, &location) || memcmp(buffer + 12, &location, 3) != 0 || buffer[0] || buffer[11] || buffer[15] != 2u || memcmp(buffer + 16, buffer + 20, 4) != 0)
            return 0;
        for (uint32 byte = 1u; byte < 11u; ++byte)
            if (buffer[byte] != 255u)
                return 0;
        *sector_bytes = 2352u;
        return 1;
    }
    if (!(stream = sf_data_open(file)))
        return 0;
    result = sf_data_read_sector(stream, file, sector, buffer + 24);
    fclose(stream);
    if (result)
        *sector_bytes = 2048;
    return result;
}

static CdlFILE *sf_data_source_search(void *context, CdlFILE *output, const char *path)
{
    size_t index;
    for (index = 0; index < sizeof(sf_data_files) / sizeof(sf_data_files[0]); ++index)
    {
        const SF_DATA_FILE *file = &sf_data_files[index];
        const char *name;
        FILE *stream;
        if (!sf_data_path_matches(path, file->path + 5))
            continue;
        stream = sf_data_open(file);
        if (!stream)
            return NULL;
        fclose(stream);
        memset(output, 0, sizeof(*output));
        CdIntToPos((sint32)file->sector, &output->pos);
        output->size = file->size;
        name = strrchr(file->path, '/') + 1;
        memcpy(output->name, name, strlen(name) < 15 ? strlen(name) : 15);
        if (strlen(name) <= 13)
            memcpy(output->name + strlen(name), ";1", 2);
        return output;
    }
    for (index = 0; index < sizeof(sf_media_files) / sizeof(sf_media_files[0]); ++index)
    {
        const SF_MEDIA_FILE *media = &sf_media_files[index];
        const char *name;
        FILE *stream;
        if (!sf_data_path_matches(path, media->path + 5))
            continue;
        /* the XA container identity now resolves to extracted MUSIC cues */
        if (strcmp(media->path, "DATA/XA/INGAME.XA") != 0)
        {
            stream = sf_media_open(media);
            if (!stream)
                return NULL;
            fclose(stream);
        }
        memset(output, 0, sizeof(*output));
        CdIntToPos((sint32)media->sector, &output->pos);
        output->size = media->sectors * 2048u;
        name = strrchr(media->path, '/') + 1;
        memcpy(output->name, name, strlen(name) < 15u ? strlen(name) : 15u);
        if (strlen(name) <= 13u)
            memcpy(output->name + strlen(name), ";1", 2u);
        return output;
    }
    return NULL;
}

sint32 sf_data_file_info_native(const char *path, CdlFILE *output)
{
    return path && output && sf_data_source_search(NULL, output, path) != NULL;
}

sint32 sf_data_mount_native(void)
{
    const SF_DATA_FILE *last = &sf_data_files[sizeof(sf_data_files) / sizeof(sf_data_files[0]) - 1];
    XPORT_CD_SOURCE source;
    memset(&source, 0, sizeof(source));
    source.sectors = last->sector + (last->size + 2047u) / 2048u;
    source.read_sector = sf_data_source_sector;
    source.search_file = sf_data_source_search;
    return xport_cd_mount_source(&source);
}

sint32 sf_file_prepare_read_native(uint32 descriptor)
{
    CdlLOC location;
    const SF_DATA_FILE *file;
    FILE *stream;
    uint32 sector, offset;
    sint32 result;
    if (!descriptor)
        return 1;
    location.minute = r_u8(descriptor + 12);
    location.second = r_u8(descriptor + 13);
    location.sector = r_u8(descriptor + 14);
    location.track = 0;
    sector = (uint32)CdPosToInt(&location);
    file = sf_data_sector_file(sector);
    if (!file || !(stream = sf_data_open(file)))
        return 1;
    offset = (sector - file->sector) * 2048u;
    result = fseek(stream, (long)offset, SEEK_SET);
    fclose(stream);
    return result == 0 ? 0 : 1;
}

sint32 sf_file_read_sectors_native(uint32 descriptor, uint32 destination, void *native_buffer, uint32 capacity, uint32 sectors)
{
    CdlLOC location;
    const SF_DATA_FILE *file;
    FILE *stream;
    uint32 sector, index, byte;
    uint8 buffer[2048];
    if (!descriptor || (!destination && !native_buffer) || (uint64)sectors * 2048u > capacity)
        return 1;
    location.minute = r_u8(descriptor + 12);
    location.second = r_u8(descriptor + 13);
    location.sector = r_u8(descriptor + 14);
    location.track = 0;
    sector = (uint32)CdPosToInt(&location);
    file = sf_data_sector_file(sector);
    if (!file || sectors > (file->size + 2047u) / 2048u - (sector - file->sector) || !(stream = sf_data_open(file)))
        return 1;
    for (index = 0; index < sectors; ++index)
    {
        if (!sf_data_read_sector(stream, file, sector + index, buffer))
        {
            fclose(stream);
            return 1;
        }
        if (native_buffer)
            memcpy((uint8 *)native_buffer + index * 2048u, buffer, sizeof(buffer));
        else
            for (byte = 0; byte < sizeof(buffer); ++byte)
                w_u8(destination + index * 2048u + byte, buffer[byte]);
    }
    fclose(stream);
    return 0;
}

void sf_file_release_stream_native(uint32 descriptor)
{
    // resource operations close their shared file stream before returning
}

const char *sf_file_string_native(uint32 address)
{
    uint32 length = 0;
    while (r_u8(address + length))
        ++length;
    return psx_addr(address, (size_t)length + 1);
}

void sf_file_path_native(char *output, const char *filename, uint32 variant)
{
    sint32 length;
    if (!filename)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Native file path requires a borrowed string\n"));
        abort();
    }
    if (variant == 0)
        length = snprintf(output, 56, "%s", filename);
    else if (variant == 1)
        length = snprintf(output, 56, "\\COMMON\\%s;1", filename);
    else if (variant == 2)
    {
        uint32 index = r_s16(0x80130C88);
        uint32 name = r_u32(0x80102D1C + 4 * index);
        const char *directory = sf_file_string_native(name);
        length = snprintf(output, 56, "\\%s\\%s;1", directory, filename);
    }
    else if (variant == 3)
        length = snprintf(output, 56, "\\BIN\\%s;1", filename);
    else
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native file path variant\n"));
        abort();
    }
    if (length < 0 || length >= 56)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native file path length\n"));
        abort();
    }
}

static void sf_regular_file_kind_native(const char *filename)
{
    const char *end = filename;
    while (*end && *end != ';')
        ++end;
    if ((end - filename >= 4 && end[-4] == '.' && (end[-3] == 'S' || end[-3] == 's') && (end[-2] == 'T' || end[-2] == 't') && (end[-1] == 'R' || end[-1] == 'r')) || (end - filename >= 3 && end[-3] == '.' && (end[-2] == 'X' || end[-2] == 'x') && (end[-1] == 'A' || end[-1] == 'a')))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Raw movie or XA stream needs its native media service\n"));
        abort();
    }
}

sint32 sf_regular_file_info_native(const char *filename, uint32 *logical_size)
{
    size_t length;
    errno = 0;
    if (!xport_cd_file_size_native(filename, "DATA", &length))
    {
        if (errno == ENOMEM || errno == EMFILE || errno == ENFILE)
            return 3;
        sub_800DF43C(5);
        return 5;
    }
    if (!length)
    {
        sub_800DF43C(4);
        return 4;
    }
    sf_regular_file_kind_native(filename);
    if (length > 0xFFFFF800u)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native file size\n"));
        abort();
    }
    *logical_size = (uint32)length;
    return 0;
}

sint32 sf_regular_file_read_native(const char *filename, uint32 destination, uint32 requested, uint32 logical_size)
{
    uint32 limit, valid, transfer, index;
    size_t received;
    void *output;
    if (!destination || requested < 2048)
        return 1;
    if (!logical_size)
        return 0;
    limit = requested & ~2047u;
    valid = logical_size < limit ? logical_size : limit;
    transfer = logical_size < limit ? (logical_size + 2047u) & ~2047u : limit;
    output = psx_addr(destination, transfer);
    if (!xport_cd_file_read_native(filename, "DATA", output, valid, &received) || received != valid)
    {
        sub_800DF43C(36);
        return 36;
    }
    /* all ordinary original file sector tails are byte-proven zero */
    for (index = valid; index < transfer; ++index)
        w_u8(destination + index, 0);
    return 0;
}

uint32 sub_800E9DB4(uint32 data, uint32 descriptor)
{
    uint8 *output = SF_DRAFT_PTR(uint8, descriptor);
    uint32 flags;
    uint32 cursor;
    uint32 result;
    uint16 value;
    memcpy(&flags, SF_DRAFT_PTR(uint8, data), 4u);
    memcpy(output, &flags, 4u);
    if (flags & 8u)
    {
        uint32 length;
        cursor = data + 4u;
        memcpy(&length, SF_DRAFT_PTR(uint8, cursor), 4u);
        result = cursor + (length & ~3u) + 4u;
        cursor += 4u;
        memcpy(output + 16u, SF_DRAFT_PTR(uint8, cursor), 2u);
        memcpy(&value, SF_DRAFT_PTR(uint8, cursor + 2u), 2u);
        cursor += 4u;
        memcpy(output + 18u, &value, 2u);
        memcpy(output + 20u, SF_DRAFT_PTR(uint8, cursor), 2u);
        memcpy(&value, SF_DRAFT_PTR(uint8, cursor + 2u), 2u);
        cursor += 4u;
        memcpy(output + 24u, &cursor, 4u);
        memcpy(output + 22u, &value, 2u);
        memcpy(output + 4u, SF_DRAFT_PTR(uint8, result), 2u);
        memcpy(&value, SF_DRAFT_PTR(uint8, result + 2u), 2u);
        result += 4u;
        memcpy(output + 6u, &value, 2u);
        memcpy(output + 8u, SF_DRAFT_PTR(uint8, result), 2u);
        memcpy(&value, SF_DRAFT_PTR(uint8, result + 2u), 2u);
        result += 4u;
        memcpy(output + 12u, &result, 4u);
        memcpy(output + 10u, &value, 2u);
    }
    else
    {
        cursor = data + 8u;
        memcpy(output + 4u, SF_DRAFT_PTR(uint8, cursor), 2u);
        memcpy(&value, SF_DRAFT_PTR(uint8, cursor + 2u), 2u);
        cursor += 4u;
        memcpy(output + 6u, &value, 2u);
        memcpy(output + 8u, SF_DRAFT_PTR(uint8, cursor), 2u);
        memcpy(&value, SF_DRAFT_PTR(uint8, cursor + 2u), 2u);
        cursor += 4u;
        memcpy(output + 12u, &cursor, 4u);
        memcpy(output + 10u, &value, 2u);
        result = value;
    }
    return result;
}

uint32 sub_800EDA20(sint32 sector, uint32 position)
{
    sint32 total = (sint32)((uint32)sector + 150u);
    sint32 seconds = total / 75;
    sint32 frames = total % 75;
    sint32 minutes = seconds / 60;
    uint8 *output = SF_DRAFT_PTR(uint8, position);
    seconds %= 60;
    output[2] = (uint8)(16 * (frames / 10) + frames % 10);
    output[1] = (uint8)(16 * (seconds / 10) + seconds % 10);
    output[0] = (uint8)(16 * (minutes / 10) + minutes % 10);
    return position;
}

uint32 sub_800EF304(uint32 destination, uint32 filename)
{
    /* Use the mounted ISO directory through the native SDK boundary */
    void *output = sf_draft_guest_ptr(destination);
    const char *path = SF_DRAFT_PTR(const char, filename);
    if (!output || !path)
        return 0u;
    return CdSearchFile((CdlFILE *)output, path) ? destination : 0u;
}

void sf_overlay_name_native(char *output, uint32 short_name)
{
    const char *name = sf_file_string_native(short_name);
    sint32 length = snprintf(output, 24, "%s.OVL", name);
    if (length < 0 || length >= 24)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native overlay name length\n"));
        abort();
    }
}

uint32 sf_overlay_load_guest_native(uint32 filename, uint32 destination, uint8 buffered)
{
    const char *path = sf_file_string_native(filename);
    return sub_80015A00(path, destination, buffered);
}

uint32 sf_file_completion_callback_native(uint32 callback, uint32 payload)
{
    if (callback == 0x80015CD0)
        return sub_80015CD0();
    if (callback == 0x801432F8u)
    {
        if (r_u32(callback) != 0x27BDFF78u || r_u32(callback + 4u) != 0xAFB50074u || r_u32(callback + 8u) != 0x0080A821u)
            sf_callback_image_error(callback, "FULL.MENU.OVL");
        return sub_801432F8(payload);
    }
    if (callback == 0x80143B50u)
    {
        if (r_u32(callback) != 0x27BDFF90u || r_u32(callback + 4u) != 0xAFB10064u || r_u32(callback + 8u) != 0x00808821u)
            sf_callback_image_error(callback, "FULL.MENU.OVL");
        return sub_80143B50(payload);
    }
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native file completion callback %08X\n", callback));
    abort();
}

static sint32 sf_file_queue_error;

sint32 sf_host_file_seek_native(uint32 descriptor, uint32 offset, sint32 origin)
{
    return PClseek((sint32)descriptor, (sint32)offset, origin);
}

void sf_file_queue_stop_native(void)
{
    sub_800ED6FC(9, 0);
}

sint32 sf_file_queue_read_status_native(uint32 status)
{
    if (sf_file_queue_error)
        return sf_file_queue_error;
    return CdReadSync(1, psx_addr(status, 8));
}

sint32 sf_file_queue_ready_status_native(uint32 status)
{
    if (sf_file_queue_error)
        return 5;
    return CdSync(1, psx_addr(status, 8));
}

void sf_file_queue_submit_native(uint32 request)
{
    uint32 sector = r_u32(request + 4);
    const SF_DATA_FILE *file = sf_data_sector_file(sector);
    CdlLOC location;
    uint32 count, destination, end;
    sf_file_queue_error = 0;
    if (!file || !CdIntToPos((sint32)sector, &location) || !CdControl(2, (uint8 *)&location, NULL))
    {
        sf_file_queue_error = -1;
        return;
    }
    count = r_u32(request + 8);
    destination = r_u32(request);
    end = file->sector + (file->size + 2047u) / 2048u;
    if (!count || count > end - sector || count > 0x7FFFFFFFu / 2048u || !destination || !psx_addr(destination, (size_t)count * 2048u))
    {
        sf_file_queue_error = -1;
        return;
    }
    if (!sub_800F0384((sint32)count, destination, 128))
        sf_file_queue_error = -1;
}
