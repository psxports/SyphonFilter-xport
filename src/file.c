#include "game.h"

#include "file.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

#include "menu.h"
#include "movie.h"

#include "psx_spu.h"

typedef struct DATA_FILE
{
    const char *path;
    uint32 sector, size;
} DATA_FILE;

/* original file extents and reviewed zero sector tails */
static const DATA_FILE data_files[] = {
    {"DATA/FOG/BASEEXT.FOG",     53257u,  4374574u},
    {"DATA/FOG/BASEEXT2.FOG",    55394u,  4258538u},
    {"DATA/FOG/BUNKER.FOG",      57474u,  3805755u},
    {"DATA/FOG/CATACOMB.FOG",    59333u,  4613667u},
    {"DATA/FOG/CAVE.FOG",        61586u,  3019644u},
    {"DATA/FOG/CAVE2.FOG",       63061u,  2713686u},
    {"DATA/FOG/CHOPPER.FOG",     64387u,  2626102u},
    {"DATA/FOG/CHURCH.FOG",      65670u,  4476076u},
    {"DATA/FOG/CHURCH2.FOG",     67856u,  3326229u},
    {"DATA/FOG/INWHOUSE.FOG",    69481u,  2930551u},
    {"DATA/FOG/LOG.BAK",         70912u,  30897u  },
    {"DATA/FOG/MUSEUM.FOG",      70928u,  4266768u},
    {"DATA/FOG/MUSEUM2.FOG",     73012u,  2902980u},
    {"DATA/FOG/PARK.FOG",        74430u,  4692842u},
    {"DATA/FOG/PARK2.FOG",       76722u,  2578995u},
    {"DATA/FOG/SILO.FOG",        77982u,  3953904u},
    {"DATA/FOG/SUBWAY.FOG",      79913u,  4814573u},
    {"DATA/FOG/SUBWAY2.FOG",     82264u,  3217014u},
    {"DATA/FOG/SUBWAY3.FOG",     83835u,  2811276u},
    {"DATA/FOG/WHOUSE.FOG",      85208u,  3249703u},
    {"DATA/FOG/WHOUSE2.FOG",     86795u,  3070507u},
    {"DATA/BIN/TCACHE.OVL",      88417u,  36864u  },
    {"DATA/COMMON/BEEPSX.VB",    88453u,  5456u   },
    {"DATA/COMMON/BEEPSX.VH",    88456u,  6688u   },
    {"DATA/COMMON/CHURCH.DEM",   88460u,  3960u   },
    {"DATA/COMMON/CAVE2.DEM",    88462u,  3960u   },
    {"DATA/COMMON/SUBWAY2.DEM",  88464u,  3960u   },
    {"DATA/COMMON/INGAME.XH",    88466u,  272u    },
    {"DATA/COMMON/INTRFACE.HOG", 88467u,  162560u },
    {"DATA/COMMON/LOG.BAK",      88547u,  19782u  },
    {"DATA/COMMON/PARK.DEM",     88557u,  3960u   },
    {"DATA/COMMON/PCHAN.HOG",    88559u,  157800u },
    {"DATA/COMMON/SPFX.HOG",     88637u,  258688u },
    {"DATA/COMMON/TITLE.HOG",    88764u,  61440u  },
    {"DATA/CUT/BUFFER2.DUM",     93291u,  1067008u},
    {"DATA/CUT/BUFFER1.DUM",     107780u, 1067008u},
    {"DATA/CUT/BUFFER3.DUM",     115229u, 1067008u},
    {"DATA/EOL/BUFFER2.DUM",     126303u, 1067008u},
    {"DATA/EOL/BUFFER1.DUM",     136856u, 1067008u},
    {"DATA/EOL/BUFFER3.DUM",     168729u, 1067008u},
    {"DATA/SOL/BUFFER1.DUM",     172443u, 1067008u},
    {"DATA/SOL/BUFFER2.DUM",     209068u, 1067008u},
    {"DATA/SOL/BUFFER5.DUM",     225221u, 1067008u},
    {"DATA/SOL/LOG.BAK",         225742u, 12678u  },
    {"DATA/SOL/BUFFER3.DUM",     264029u, 1067008u},
    {"DATA/SOL/BUFFER4.DUM",     283566u, 1067008u},
    {"DATA/DUMMY1.DAT",          298351u, 9039872u},
    {"DATA/DUMMY2.DAT",          302765u, 9039872u},
    {"DATA/DUMMY3.DAT",          307179u, 9039872u},
    {"DATA/BIN/LOG.BAK",         311593u, 19657u  },
};

typedef struct MEDIA_FILE
{
    const char *path;
    uint32 sector, sectors, offset;
} MEDIA_FILE;

/* extracted CDXA extents retain their original sector identities */
static const MEDIA_FILE media_files[] = {
    {"DATA/XA/INGAME.XA",     904u,    52352u, 44u},
    {"DATA/CUT/CAT2.STR",     88795u,  4496u,  44u},
    {"DATA/CUT/CATACOMB.STR", 93812u,  8328u,  44u},
    {"DATA/CUT/CHURCH2.STR",  102140u, 2256u,  44u},
    {"DATA/CUT/MUSEUM.STR",   104396u, 3384u,  44u},
    {"DATA/CUT/MUSEUM2.STR",  108301u, 704u,   44u},
    {"DATA/CUT/SILO.STR",     109005u, 6224u,  44u},
    {"DATA/CUT/SILO2.STR",    115750u, 3064u,  44u},
    {"DATA/CUT/WHOUSE.STR",   118814u, 2792u,  44u},
    {"DATA/EOL/BASE2.STR",    121607u, 1056u,  44u},
    {"DATA/EOL/BASEEXT2.STR", 122663u, 1056u,  44u},
    {"DATA/EOL/CATACOMB.STR", 123719u, 2584u,  44u},
    {"DATA/EOL/CAVE.STR",     126824u, 1472u,  44u},
    {"DATA/EOL/CAVE2.STR",    128296u, 2008u,  44u},
    {"DATA/EOL/CHOPPER.STR",  130304u, 2072u,  44u},
    {"DATA/EOL/CHURCH.STR",   132376u, 944u,   44u},
    {"DATA/EOL/INWHOUSE.STR", 133320u, 1224u,  44u},
    {"DATA/EOL/MUSEUM.STR",   134544u, 2312u,  44u},
    {"DATA/EOL/PARK2.STR",    137377u, 1792u,  44u},
    {"DATA/EOL/SILO.STR",     139169u, 26808u, 44u},
    {"DATA/EOL/SUBWAY.STR",   165977u, 2752u,  44u},
    {"DATA/EOL/SUBWAY2.STR",  169250u, 824u,   44u},
    {"DATA/EOL/SUBWAY3.STR",  170074u, 840u,   44u},
    {"DATA/EOL/WHOUSE2.STR",  170914u, 728u,   44u},
    {"DATA/SOL/989LOGO.STR",  171643u, 800u,   44u},
    {"DATA/SOL/BASEEXT.STR",  172964u, 19008u, 44u},
    {"DATA/SOL/CHOPPER.STR",  191972u, 1616u,  44u},
    {"DATA/SOL/CHURCH.STR",   193588u, 14976u, 44u},
    {"DATA/SOL/EIDETIC.STR",  208564u, 504u,   44u},
    {"DATA/SOL/INTRO.STR",    209589u, 15632u, 44u},
    {"DATA/SOL/MUSEUM.STR",   225749u, 13344u, 44u},
    {"DATA/SOL/PARK.STR",     239093u, 7792u,  44u},
    {"DATA/SOL/PARK2.STR",    246885u, 3464u,  44u},
    {"DATA/SOL/SUBWAY.STR",   250349u, 7144u,  44u},
    {"DATA/SOL/TITLE.STR",    257493u, 6536u,  44u},
    {"DATA/SOL/TRAINING.STR", 264550u, 19016u, 44u},
    {"DATA/SOL/WHOUSE.STR",   284087u, 9576u,  44u},
    {"DATA/SOL/WHOUSE2.STR",  293663u, 3536u,  44u},
    {"DATA/SOL/CATACOMB.STR", 297199u, 1152u,  44u},
};

static const MEDIA_FILE *media_at(uint32 sector)
{
    size_t idx;
    for (idx = 0; idx < sizeof(media_files) / sizeof(media_files[0]); ++idx)
    {
        if (sector >= media_files[idx].sector && sector - media_files[idx].sector < media_files[idx].sectors)
            return &media_files[idx];
    }
    return NULL;
}

static FILE *media_open(const MEDIA_FILE *file)
{
    FILE *stream = xport_fopen(file->path, "rb");
    long len;
    if (!stream)
        return NULL;
    if (fseek(stream, 0, SEEK_END) != 0 || (len = ftell(stream)) < 0 || (uint32)len != file->offset + file->sectors * 2352u)
    {
        fclose(stream);
        return NULL;
    }
    return stream;
}

static const DATA_FILE *data_at(uint32 sector)
{
    size_t idx;
    for (idx = 0; idx < sizeof(data_files) / sizeof(data_files[0]); ++idx)
    {
        const DATA_FILE *file = &data_files[idx];
        if (sector >= file->sector && sector - file->sector < (file->size + 2047) / 2048)
            return file;
    }
    return NULL;
}

static int matches(const char *path, const char *name)
{
    while (*path == '/' || *path == '\\')
    {
        ++path;
    }
    while (*name)
    {
        uint8 ch = (uint8)*path++;
        if (ch >= 'a' && ch <= 'z')
            ch -= 'a' - 'A';
        if (ch == '\\')
            ch = '/';
        if (ch != (uint8)*name++)
            return 0;
    }
    return !*path || path[0] == ';' && path[1] == '1' && !path[2];
}

static FILE *data_open(const DATA_FILE *file)
{
    FILE *stream = xport_fopen(file->path, "rb");
    long len;
    if (!stream)
        return NULL;
    if (fseek(stream, 0, SEEK_END) != 0 || (len = ftell(stream)) < 0 || (uint32)len != file->size)
    {
        fclose(stream);
        return NULL;
    }
    return stream;
}

static sint32 read_data(FILE *stream, const DATA_FILE *file, uint32 sector, uint8 sector_ret[2048])
{
    uint32 offset = (sector - file->sector) * 2048;
    uint32 bytes = file->size - offset;
    if (bytes > 2048)
        bytes = 2048;
    if (fseek(stream, (long)offset, SEEK_SET) != 0 || xport_fread(sector_ret, 1, bytes, stream) != bytes)
        return 0;
    // original ordinary file sector tails are reviewed zero bytes
    memset(sector_ret + bytes, 0, 2048 - bytes);
    return 1;
}

static CdlFILE *find(void *context, CdlFILE *file_ret, const char *path)
{
    size_t idx;
    for (idx = 0; idx < sizeof(data_files) / sizeof(data_files[0]); ++idx)
    {
        const DATA_FILE *file = &data_files[idx];
        const char *name;
        FILE *stream;
        if (!matches(path, file->path + 5))
            continue;
        stream = data_open(file);
        if (!stream)
            return NULL;
        fclose(stream);
        memset(file_ret, 0, sizeof(*file_ret));
        CdIntToPos((sint32)file->sector, &file_ret->pos);
        file_ret->size = file->size;
        name = strrchr(file->path, '/') + 1;
        memcpy(file_ret->name, name, strlen(name) < 15 ? strlen(name) : 15);
        if (strlen(name) <= 13)
            memcpy(file_ret->name + strlen(name), ";1", 2);
        return file_ret;
    }
    for (idx = 0; idx < sizeof(media_files) / sizeof(media_files[0]); ++idx)
    {
        const MEDIA_FILE *media = &media_files[idx];
        const char *name;
        FILE *stream;
        if (!matches(path, media->path + 5))
            continue;
        /* extracted XA cues retain the container identity */
        if (strcmp(media->path, "DATA/XA/INGAME.XA") != 0)
        {
            stream = media_open(media);
            if (!stream)
                return NULL;
            fclose(stream);
        }
        memset(file_ret, 0, sizeof(*file_ret));
        CdIntToPos((sint32)media->sector, &file_ret->pos);
        file_ret->size = media->sectors * 2048;
        name = strrchr(media->path, '/') + 1;
        memcpy(file_ret->name, name, strlen(name) < 15u ? strlen(name) : 15u);
        if (strlen(name) <= 13u)
            memcpy(file_ret->name + strlen(name), ";1", 2);
        return file_ret;
    }
    return NULL;
}

sint32 data_file_info(const char *path, CdlFILE *file_ret)
{
    return path && file_ret && find(NULL, file_ret, path) != NULL;
}

sint32 file_prepare(GAME_FILE *file)
{
    CdlLOC location;
    const DATA_FILE *source;
    FILE *stream;
    uint32 sector, offset;
    sint32 seek_status;
    if (!file)
        return 1;
    location.minute = file->current.minute;
    location.second = file->current.second;
    location.sector = file->current.sector;
    location.track = 0;
    sector = CdPosToInt(&location);
    source = data_at(sector);
    if (!source || !(stream = data_open(source)))
        return 1;
    offset = (sector - source->sector) * 2048;
    seek_status = fseek(stream, (long)offset, SEEK_SET);
    fclose(stream);
    return seek_status == 0 ? 0 : 1;
}

sint32 file_read_sectors(GAME_FILE *file, void *dst, uint32 capacity, uint32 sectors)
{
    CdlLOC location;
    const DATA_FILE *source;
    FILE *stream;
    uint32 sector, idx;
    uint8 sector_data[2048];
    if (!file || !dst || (uint64)sectors * 2048 > capacity)
        return 1;
    location.minute = file->current.minute;
    location.second = file->current.second;
    location.sector = file->current.sector;
    location.track = 0;
    sector = CdPosToInt(&location);
    source = data_at(sector);
    if (!source || sectors > (source->size + 2047) / 2048 - (sector - source->sector) || !(stream = data_open(source)))
        return 1;
    for (idx = 0; idx < sectors; ++idx)
    {
        if (!read_data(stream, source, sector + idx, sector_data))
        {
            fclose(stream);
            return 1;
        }
        memcpy((uint8 *)dst + idx * 2048, sector_data, sizeof(sector_data));
    }
    fclose(stream);
    return 0;
}

void file_path(char *path_ret, const char *name, uint32 variant)
{
    sint32 len;
    if (!name)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Native file path requires a borrowed string\n"));
        abort();
    }
    if (variant == 0)
        len = snprintf(path_ret, 56, "%s", name);
    else if (variant == 1)
        len = snprintf(path_ret, 56, "\\COMMON\\%s;1", name);
    else if (variant == 2)
    {
        uint32 level = ((sint16)level_metadata.selected_level);
        const char *dir = level_directory_name((sint32)level);
        len = snprintf(path_ret, 56, "\\%s\\%s;1", dir, name);
    }
    else if (variant == 3)
        len = snprintf(path_ret, 56, "\\BIN\\%s;1", name);
    else
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native file path variant\n"));
        abort();
    }
    if (len < 0 || len >= 56)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native file path length\n"));
        abort();
    }
}

void file_complete(STREAM_DATA_COMPLETION callback, uint32 payload)
{
    switch (callback)
    {
        case STREAM_DATA_MENU_WEAPON:
        {
            menu_weapon_stream_update(payload);
            return;
        }
        case STREAM_DATA_MENU_TEXTURE:
        {
            menu_texture(payload);
            return;
        }
        default:
            DEBUG_OUTPUT(fprintf(stderr, "SF: unsupported native file completion %u\n", (uint32)callback));
            abort();
    }
}

static sint32 file_queue_error;

sint32 host_file_seek(uint32 handle, uint32 offset, sint32 origin)
{
    return PClseek((sint32)handle, (sint32)offset, origin);
}

void file_queue_stop(void)
{
    file_queue_error = 0;
}

sint32 file_queue_read_status(void)
{
    return file_queue_error;
}

sint32 file_queue_ready_status(void)
{
    return file_queue_error ? 5 : 2;
}

void file_queue_submit(const STREAM_REQUEST *request)
{
    uint32 sector = request->source.read.source_sector;
    const DATA_FILE *file = data_at(sector);
    uint32 count = request->source.read.sector_count;
    STREAM_BUFFER dst = request->source.read.destination;
    FILE *stream;
    file_queue_error = -1;
    if (!file || !count || count > file->sector + (file->size + 2047) / 2048 - sector || count > 1048575 || !dst.data || count * 2048 > dst.capacity_bytes)
        return;
    stream = data_open(file);
    if (!stream)
        return;
    for (uint32 idx = 0; idx < count; ++idx)
    {
        if (!read_data(stream, file, sector + idx, (uint8 *)dst.data + idx * 2048))
        {
            fclose(stream);
            return;
        }
    }
    fclose(stream);
    file_queue_error = 0;
}

static sint32 psyq_PClseek(uint32 handle, uint32 offset, sint32 origin)
{
    FUNCTION_MARKER(0x800E3D80, "SCUS_942.40");
    return host_file_seek(handle, offset, origin);
}

#include "runtime.h"

enum
{
    GAME_FILE_COUNT = 5
};

static GAME_FILE files[GAME_FILE_COUNT];
static uint8 initialized;
GAME_FILE *fog_file;
uint8 file_pc_paths = 1;
uint8 file_byte_offsets;

static GAME_FILE *reserve(void)
{
    FUNCTION_MARKER(0x800DED2C, "SCUS_942.40");
    if (!initialized)
    {
        initialized = 1;
        for (sint32 idx = GAME_FILE_COUNT - 1; idx >= 0; --idx)
        {
            files[idx].size = 0xCACACACA;
        }
    }
    for (uint32 idx = 0; idx < GAME_FILE_COUNT; ++idx)
    {
        if (files[idx].size == 0xCACACACA)
        {
            files[idx].size = 0;
            return &files[idx];
        }
    }
    return NULL;
}

static sint32 prepare(GAME_FILE *file)
{
    FUNCTION_MARKER(0x800DEDB4, "SCUS_942.40");
    if (file_prepare(file) != 0)
    {
        return 37;
    }
    return 0;
}

static sint32 seek(GAME_FILE *file, uint32 offset)
{
    FUNCTION_MARKER(0x800DEE4C, "SCUS_942.40");
    sint32 mode = file->end_sector;
    if (mode <= 0)
    {
        host_file_seek(0u - mode, offset, 0);
        return 0;
    }
    uint32 sector = CdPosToInt(&file->start);
    if (offset & 0x7FF)
        EGSDebugAssert(1, NULL, diagnostic_file_egsfile, 204);
    CdIntToPos(sector + (offset >> 11), &file->current);
    file->remaining = file->size - offset;
    return 0;
}

sint32 game_file_open(const char *path, GAME_FILE **file_ret)
{
    FUNCTION_MARKER(0x800DEEF4, "SCUS_942.40");
    CdlFILE metadata;
    sint32 found = 0;
    if (!path || !file_ret)
        return 1;
    *file_ret = reserve();
    if (!*file_ret)
        return 3;
    metadata.pos.track = 0;
    for (sint32 attempt = 0; attempt < 5; ++attempt)
    {
        found = (EGSFileSearchCD(&metadata, path) != NULL);
        if (found)
            break;
    }
    if (!found || !metadata.size)
    {
        uint32 error = found ? 4 : 5;
        (*file_ret)->size = 0xCACACACA;
        *file_ret = NULL;
        return error;
    }
    uint32 sector = CdPosToInt(&metadata.pos);
    (*file_ret)->start = metadata.pos;
    (*file_ret)->size = metadata.size;
    (*file_ret)->end_sector = sector + ((metadata.size + 2047) >> 11) - 1;
    (*file_ret)->current = metadata.pos;
    (*file_ret)->remaining = metadata.size;
    sint32 status = prepare(*file_ret);
    /* release the reserved slot after a failed prepare */
    if (status)
        game_file_close(file_ret);
    return status;
}

sint32 game_file_open_parts(const char *prefix, const char *suffix, GAME_FILE **file_ret)
{
    FUNCTION_MARKER(0x800DF084, "SCUS_942.40");
    char path[80], *delimiter;
    size_t prefix_len = strlen(prefix);
    if (prefix_len >= sizeof(path))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 800DF084: path prefix exceeds the private 80-byte buffer\n"));
        abort();
    }
    memcpy(path, prefix, prefix_len + 1);
    size_t suffix_len = strlen(suffix);
    if (suffix_len >= sizeof(path) - prefix_len)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 800DF084: combined path exceeds the private 80-byte buffer\n"));
        abort();
    }
    memcpy(path + prefix_len, suffix, suffix_len + 1);
    delimiter = strchr(path, ';');
    if (!delimiter)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_egsfile, 298);
        DEBUG_OUTPUT(fprintf(stderr, "SF 800DF084: required path semicolon is missing\n"));
        abort();
    }
    *delimiter = 0;
    file_pc_paths = 0;
    sint32 status = game_file_open(path, file_ret);
    file_pc_paths = 1;
    return status;
}

sint32 EGSFileGetFileSize(const GAME_FILE *file, uint32 *size_ret)
{
    FUNCTION_MARKER(0x800DF148, "SCUS_942.40");
    if (!file || !size_ret)
        return 1;
    uint32 size = file->size;
    if (file->end_sector >= 0)
        size = size + 2047 & 0xFFFFF800;
    *size_ret = size;
    return 0;
}

sint32 game_file_read(GAME_FILE *file, void *dst, uint32 bytes, uint32 *bytes_ret)
{
    FUNCTION_MARKER(0x800DF198, "SCUS_942.40");
    uint32 remaining, sectors, read_bytes, sector;
    sint32 status;
    /* sf-file-read-null-result: no native output exists to clear */
    if (!bytes_ret)
        return 1;
    if (!file || !dst)
    {
        status = 1;
        goto no_bytes;
    }
    if (file->end_sector >= 0 && bytes < 2048)
    {
        status = 1;
        goto no_bytes;
    }
    if (!file->remaining)
    {
        status = 0;
        goto no_bytes;
    }
    remaining = file->remaining;
    sectors = bytes >> 11;
    read_bytes = sectors << 11;
    if (remaining < read_bytes)
    {
        sectors = (remaining + 2047) >> 11;
        read_bytes = remaining;
    }
    *bytes_ret = read_bytes;
    if (file_read_sectors(file, dst, bytes, sectors) != 0)
    {
        *bytes_ret = 0;
        return 36;
    }
    sector = CdPosToInt(&file->current);
    CdIntToPos(sector + sectors, &file->current);
    remaining = file->remaining;
    read_bytes = *bytes_ret;
    file->remaining = remaining - read_bytes;
    return 0;
no_bytes:
    *bytes_ret = 0;
    return status;
}

sint32 game_file_rewind(GAME_FILE *file)
{
    FUNCTION_MARKER(0x800DF32C, "SCUS_942.40");
    if (!file)
        return 1;
    if (file->end_sector < 0)
        return 4;
    CdlLOC start = file->start;
    file->current = start;
    file->remaining = file->size;
    return prepare(file);
}

sint32 game_file_close(GAME_FILE **handle)
{
    FUNCTION_MARKER(0x800DF3B0, "SCUS_942.40");
    if (!handle || !*handle)
        return 1;
    GAME_FILE *file = *handle;
    file->size = 0xCACACACA;
    *handle = NULL;
    return 0;
}

static uint32 load(const char *name, GAME_FILE_BUFFER *buf, uint32 size)
{
    char path[56];
    uint32 bytes, read_bytes;
    GAME_FILE *file;
    sint32 status;
    for (uint32 attempt = 0; attempt < 6; ++attempt)
    {
        file_path(path, name, 0);
        status = game_file_open(path, &file);
        if (status)
        {
            file_path(path, name, 1);
            status = game_file_open(path, &file);
            if (status)
            {
                file_path(path, name, 2);
                status = game_file_open(path, &file);
            }
        }
        if (status)
        {
            SysIsPaused();
            continue;
        }
        void *mark = NULL;
        bytes = size;
        if ((sint32)size <= 0)
        {
            if (EGSFileGetFileSize(file, &bytes))
            {
                game_file_close(&file);
                continue;
            }
            if ((sint32)size < 0 && bytes < 0 - size)
                bytes = 0 - size;
            mark = memory_get_heap();
            buf->data = memory_alloc(bytes);
            buf->capacity = bytes;
            buf->size = 0;
        }
        uint8 *dst = buf->data;
        if (!dst)
        {
            game_file_close(&file);
            continue;
        }
        XASSERT(bytes <= buf->capacity);
        if (bytes > buf->capacity)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: file read exceeds supplied native buffer\n"));
            abort();
        }
        status = game_file_read(file, dst, bytes, &read_bytes);
        game_file_close(&file);
        if (status)
        {
            buf->size = 0;
            if (mark)
            {
                memory_rewind(mark);
                buf->data = NULL;
                buf->capacity = 0;
            }
            continue;
        }
        buf->size = read_bytes;
        return bytes;
    }
    return 0;
}

uint32 file_load_buffer(const char *name, void *dst, uint32 capacity, uint32 *bytes_ret)
{
    if (!dst || !bytes_ret || capacity < 2048 || (capacity & 2047) != 0 || capacity > 0x7FFFF800)
        abort();
    *bytes_ret = 0;
    GAME_FILE_BUFFER buf = {dst, 0, capacity};
    uint32 bytes = load(name, &buf, capacity);
    *bytes_ret = buf.size;
    return bytes;
}

uint32 SysLoadData(const char *name, GAME_FILE_BUFFER *buf, uint32 size)
{
    FUNCTION_MARKER(0x80015850, "SCUS_942.40");
    return load(name, buf, size);
}
