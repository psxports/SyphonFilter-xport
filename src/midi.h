#ifndef MIDI_H
#define MIDI_H

#include "xport.h"

void SoundSeqCallback(sint16 sequence, sint16 track, sint16 token);
sint32 ResetMIDICallback(void);

sint32 GetGlobalExcite(void);
uint32 ClearMIDIMuteStatus(void);
void SetMIDIVolPan(sint16 volume, sint16 pan);

uint32 sequence_volume(sint16 sequence_track, sint16 left, sint16 right, sint16 mode);

sint32 SysUpdateMusicExciteLevel(sint32 target);

sint32 SysSetMusicExciteLevel(uint8 level);

#include "file.h"
#include "psx_spu.h"

enum
{
    MIDI_RESOURCE_COUNT = 6,
    MIDI_TRACK_COUNT = 16
};

typedef struct
{
    GAME_FILE_BUFFER file;
    sint32 identity;
    sint32 bank_identity;
    sint16 format;
    sint16 track_count;
    sint16 sequence;
} MIDI_RESOURCE;

extern MIDI_RESOURCE sound_common_midi;
extern MIDI_RESOURCE sound_level_midi;
extern MIDI_RESOURCE *midi_resources[MIDI_RESOURCE_COUNT];

MIDI_RESOURCE **midi_resource_slot(sint16 sequence);
void midi_resources_release_all(void);
void midi_resource_arena_release(const void *first, const void *last);

sint32 FindMIDIByID(sint16 sequence_id);
sint32 SoundRegisterMIDI(MIDI_RESOURCE *midi);
MIDI_RESOURCE *FindMIDIDesc(sint32 identity);
uint32 ReleaseMIDI(MIDI_RESOURCE *midi);

#endif
