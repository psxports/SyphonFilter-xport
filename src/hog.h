#ifndef HOG_H
#define HOG_H

#include "file.h"
#include "stream.h"

/* encoded prefix: offsets remain relative to the original file buffer */
typedef struct
{
    uint32 tag;
    uint32 count;
    uint32 offsets_offset;
    uint32 names_offset;
    uint32 data_offset;
} HOG_HEADER;

typedef struct
{
    uint8 *data;
    uint32 size;
    uint32 capacity;
    void *mark;
} HOG_ARCHIVE;

sint32 hog_load(GAME_FILE *file, HOG_ARCHIVE *archive_ret, void *dst, uint32 capacity);
sint32 hog_header_load(const char *path, GAME_FILE_BUFFER *header_ret);

sint32 hog_open(const char *path, HOG_ARCHIVE **archive_ret);

sint32 hog_close(HOG_ARCHIVE **archive_ref);

sint32 hog_count(const HOG_ARCHIVE *archive);

sint32 hog_find(const HOG_ARCHIVE *archive, const char *name, uint8 **data_ret);

sint32 hog_name(const HOG_ARCHIVE *archive, sint32 idx, char **name_ret);

/* sectorized directory codec, including its original file metadata trailer */
typedef struct
{
    HOG_HEADER prefix;
    uint8 offsets_and_names[2020];
    uint32 source_sector;
    uint32 file_size;
} HOG_STREAM_HEADER;

sint32 hog_stream_select(const char *path, HOG_STREAM_HEADER *directory);
sint32 hog_stream_request(const char *name, uint32 *dst, uint32 capacity, uint32 payload, STREAM_DATA_COMPLETION callback);

sint32 hog_entry_buffer(const HOG_ARCHIVE *archive, sint32 idx, GAME_FILE_BUFFER *span_ret);
sint32 hog_find_entry_buffer(const HOG_ARCHIVE *archive, const char *name, GAME_FILE_BUFFER *span_ret);

_Static_assert(sizeof(HOG_HEADER) == 20, "HOG prefix extent");
_Static_assert(offsetof(HOG_HEADER, offsets_offset) == 8 && offsetof(HOG_HEADER, names_offset) == 12 && offsetof(HOG_HEADER, data_offset) == 16, "HOG prefix fields");
_Static_assert(sizeof(HOG_STREAM_HEADER) == 2048 && offsetof(HOG_STREAM_HEADER, source_sector) == 2040 && offsetof(HOG_STREAM_HEADER, file_size) == 2044, "HOG sector directory layout");

#endif
