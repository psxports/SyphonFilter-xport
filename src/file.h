#ifndef FILE_H
#define FILE_H

#include "psx.h"
#include "system.h"

typedef struct
{
    CdlLOC start;
    uint32 size;
    sint32 end_sector;
    CdlLOC current;
    uint32 remaining;
} GAME_FILE;

typedef struct
{
    uint8 *data;
    uint32 size;
    uint32 capacity;
} GAME_FILE_BUFFER;

uint32 SysLoadData(const char *name, GAME_FILE_BUFFER *buf, uint32 size);
uint32 file_load_buffer(const char *name, void *dst, uint32 capacity, uint32 *bytes_ret);

extern GAME_FILE *fog_file;
extern uint8 file_pc_paths;
extern uint8 file_byte_offsets;

sint32 game_file_open(const char *path, GAME_FILE **file_ret);
sint32 game_file_open_parts(const char *prefix, const char *suffix, GAME_FILE **file_ret);
sint32 EGSFileGetFileSize(const GAME_FILE *file, uint32 *size_ret);
sint32 game_file_read(GAME_FILE *file, void *dst, uint32 bytes, uint32 *bytes_ret);
sint32 game_file_rewind(GAME_FILE *file);
sint32 game_file_close(GAME_FILE **handle);

#include "stream.h"

sint32 data_file_info(const char *path, CdlFILE *file_ret);
sint32 file_prepare(GAME_FILE *file);
sint32 file_read_sectors(GAME_FILE *file, void *dst, uint32 capacity, uint32 sectors);
void file_path(char *path_ret, const char *name, uint32 variant);
void file_complete(STREAM_DATA_COMPLETION callback, uint32 payload);
sint32 host_file_seek(uint32 handle, uint32 offset, sint32 origin);
void file_queue_stop(void);
sint32 file_queue_read_status(void);
sint32 file_queue_ready_status(void);
void file_queue_submit(const STREAM_REQUEST *request);

#endif
