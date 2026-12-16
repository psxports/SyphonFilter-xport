#ifndef VOICE_H
#define VOICE_H

#include "file.h"

enum
{
    XA_RESOURCE_COUNT = 6
};

typedef struct
{
    uint32 identity;
    char filename[128];
    uint32 reserved_sector;
    uint32 page_offsets[];
} XA_FILE_HEADER;

typedef struct
{
    GAME_FILE_BUFFER file;
    const XA_FILE_HEADER *header;
    uint32 page_offset_count, sector;
} XA_RESOURCE;

extern XA_RESOURCE menu_xa_resource;
extern XA_RESOURCE *menu_xa;

XA_RESOURCE *SoundRegisterXA(XA_RESOURCE *xa);
XA_RESOURCE *ReleaseXA(XA_RESOURCE *xa);

XA_RESOURCE *FindXAByID(uint32 id);
void xa_resource_arena_release(const void *start, const void *limit);

#include "xport.h"

typedef sint32 (*XA_COMPLETION_CALLBACK)(sint32 position, sint32 progress, uint32 context);

typedef struct
{
    sint16 volume, pan;
    sint32 enqueue;
    uint32 ducking_mode;
    uint16 saved_effects, saved_music;
    uint32 pos, prepared, active, paused, metadata_loaded, mute_pending;
    uint16 read_failures;
    uint32 sector, channel, end_pos;
    XA_COMPLETION_CALLBACK on_completion;
    sint32 completion_position;
    uint32 completion_context;
} XA_PLAYBACK_STATE;

extern XA_PLAYBACK_STATE xa_playback;

sint32 PlayXADirect(XA_RESOURCE *xa, sint16 track, sint16 volume, sint16 pan, sint16 enqueue, sint32 cue_context, sint32 ducking_mode);

sint32 xa_volume(XA_RESOURCE *unused_resource, sint32 unused_track, sint16 volume, sint16 pan);

void UnprepareXA(void);
void voice_poll(void);

uint32 StopXA(void);
sint32 GetXAPos(void);
sint32 PlayingXA(void);
sint32 xa_finish(void);

sint32 SysSoundIsXAPlaying(void);

#include "runtime.h"

typedef struct XA_SEQUENCE XA_SEQUENCE;
typedef uint32 (*XA_SEQUENCE_PREDICATE)(void);
typedef uintptr (*XA_SEQUENCE_CALLBACK)(XA_SEQUENCE *sequence);

typedef struct
{
    XA_SEQUENCE_PREDICATE gate;
    const uint32 *tracks;
    uint32 count;
} XA_SEQUENCE_CONFIG;

struct XA_SEQUENCE
{
    XA_SEQUENCE_CALLBACK on_idle;
    const XA_SEQUENCE_CONFIG *cfg;
    uint32 idx;
};

extern XA_SEQUENCE cave_radio;
extern XA_SEQUENCE museum2_xa_sequence;

uintptr xa_sequence_start(XA_SEQUENCE *sequence);
void xa_sequence_module_reset(GAME_MODULE_ID module);

#endif
