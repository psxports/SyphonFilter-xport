#ifndef STREAM_H
#define STREAM_H

#include "common.h"
#include "runtime.h"

typedef struct
{
    uint32 player_reappear_ticks;
    char message[16];
} STREAM_DIAGNOSTICS;

extern STREAM_DIAGNOSTICS stream_diagnostics;

typedef enum
{
    STREAM_COMPLETE_NONE,
    STREAM_COMPLETE_FLUSHED,
    STREAM_COMPLETE_PART,
    STREAM_COMPLETE_TERRAIN,
    STREAM_COMPLETE_VRAM,
    STREAM_COMPLETE_DATA,
    STREAM_COMPLETE_CAMERA_CUT
} STREAM_COMPLETION;

typedef enum
{
    STREAM_DATA_NONE,
    STREAM_DATA_MENU_WEAPON,
    STREAM_DATA_MENU_TEXTURE
} STREAM_DATA_COMPLETION;

typedef struct
{
    uint32 *data;
    uint32 capacity_bytes;
} STREAM_BUFFER;

typedef enum
{
    STREAM_REQUEST_READ,
    STREAM_REQUEST_MODULE
} STREAM_REQUEST_KIND;

typedef struct
{
    STREAM_REQUEST_KIND kind;

    union
    {
        struct
        {
            STREAM_BUFFER destination;
            uint32 source_sector;
            uint32 sector_count;
            STREAM_DATA_COMPLETION data_completion;
        } read;

        GAME_MODULE_ID module;
    } source;

    uint8 immediate;
    STREAM_COMPLETION completion;
    uint32 payload;
    uint32 allocation_state;
    uint32 index;
} STREAM_REQUEST;

enum
{
    STREAM_REQUEST_COUNT = 30
};

STREAM_REQUEST *StreamRequest(STREAM_BUFFER dst, uint32 sector, sint32 sectors, uint8 immediate, STREAM_COMPLETION callback, uint32 payload);
STREAM_REQUEST *StreamModuleRequest(GAME_MODULE_ID module);
STREAM_REQUEST *DataStream(STREAM_BUFFER dst, uint32 sector, sint32 sectors, uint32 payload, STREAM_DATA_COMPLETION callback);

void FlushStreamRequests(sint32 payload);

uint32 StreamSynchronous(void);
uint32 PauseTerrainStream(void);
void UnpauseTerrainStream(void);
sint32 StreamLock(void);
uint32 CheckStreamRequests(uint8 skip_submit);
uint32 InitStreamRequests(void);
void stream_wait_for_vram(void);
void FlushAllStreamRequests(void);

#include "psx.h"

enum
{
    VRAM_BANK_COUNT = 2,
    VRAM_COLUMN_COUNT = 32,
    VRAM_SOURCE_POSITION_COUNT = 33
};

typedef struct
{
    CdlLOC sources[VRAM_BANK_COUNT][VRAM_SOURCE_POSITION_COUNT];
    uint8 resident[VRAM_BANK_COUNT][VRAM_COLUMN_COUNT];
    uint16 source_count;
} VRAM_STREAM_STATE;

extern VRAM_STREAM_STATE vram_stream;

sint32 VramSwap(STREAM_REQUEST *request);
void StreamVramPage(uint32 column, uint32 bank);
uint32 InitStreaming(void);

#endif
