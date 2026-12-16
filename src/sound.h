#ifndef SOUND_H
#define SOUND_H

#include "xport.h"
#include "file.h"
#include "midi.h"

typedef struct SOUND_ENTRY
{
    uint16 flags;
    uint8 bank;
    uint8 sequence_or_default_note;
    uint8 track;
    uint8 program_or_count;
    uint8 first_tone;
    uint8 note;
    uint8 fine;
    uint8 volume;
    uint16 pan;
    uint8 default_volume;
    uint16 default_pan;
    uint8 voice_count;
    uint8 original_note;
    uint8 bus;
    uint32 reference_or_voices;
} SOUND_ENTRY;

typedef struct SOUND_BANK
{
    sint32 identity;
    SOUND_ENTRY *sounds;
    sint32 bank;
    uint8 count;
    uint8 linked;
} SOUND_BANK;

typedef struct
{
    SOUND_ENTRY *sounds;
    SOUND_BANK *bank;
    sint16 idx;
    uint32 paused;
    uint32 paused_track_count;
    uint8 paused_tracks[MIDI_TRACK_COUNT];
} SOUND_MUSIC_SELECTION;

typedef void (*SOUND_BANK_COMPLETION_CALLBACK)(uint32 arg0, uint32 arg1);

typedef struct
{
    SOUND_BANK_COMPLETION_CALLBACK callback;
    uint32 arg0, arg1;
} SOUND_BANK_COMPLETION;

sint32 SysStopSound(void);
extern uint8 sound_banks_loaded;
extern SOUND_BANK_COMPLETION sound_bank_completion;
extern SOUND_BANK *sound_banks[16];
extern SOUND_BANK *sound_channels[6];
extern SOUND_BANK *sound_bank_pending;
extern sint32 sound_bank_pending_number;
extern SOUND_MUSIC_SELECTION sound_music;

void StopAllSoundsInBlock(SOUND_BANK *bank);
void AdjustRunningMusicVol(void);

sint32 channel_play(sint32 channel, uint32 idx, uint32 volume, uint32 pan);

sint32 PlaySoundVolPan(SOUND_BANK *bank, sint16 idx, sint16 volume, sint16 pan);

sint32 GetSoundNote(SOUND_BANK *bank, sint16 idx, sint16 selector);
sint32 SetLoopingVolume(SOUND_ENTRY *sound, sint16 left, sint16 right);
sint32 GetSoundVol(SOUND_BANK *bank, sint16 idx, sint16 selector);

void SetSoundNote(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode);
intptr sound_restore(SOUND_BANK *bank, sint16 idx, intptr previous_result);
void SetSoundPan(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 dir, sint16 steps);

void SysInitMenuSoundBank(void);

sint32 PlayMusicUnderscoreVolPan(SOUND_BANK *bank, sint16 idx, sint16 volume, sint16 pan);

void StopSound(SOUND_BANK *bank, sint16 idx);

sint32 music_clear(sint32 initial_result);

void StopMusicUnderscore(void);

void SysInitSound(const char *filename, sint32 unused_mode);
sint32 SoundRegisterVABComplete(void);
SOUND_BANK *FindSoundBlockByID(sint32 id);
uint32 ReleaseOneSoundBlock(SOUND_BANK *bank);
void ReleaseAllSoundBlocks(void);

typedef struct SOUND_EVENT
{
    sint16 kind;
    sint16 idx;
    SOUND_BANK *bank;
    uint16 interval;
    uint16 step;
    uint16 ticks;
    uint16 interval_mode;
    uint16 target;
    uint16 pan_error;
    uint16 stop;
    struct SOUND_EVENT *next;
} SOUND_EVENT;

void sound_events_reset_indices(void);
void sound_events_cancel_bank(SOUND_BANK *bank);

SOUND_EVENT *NewSoundEvent(sint16 kind, SOUND_BANK *bank, sint16 idx);
SOUND_EVENT *FindSoundEvent(sint16 kind, SOUND_BANK *bank, sint16 idx);
SOUND_EVENT *RemoveSoundEvent(SOUND_EVENT *task);

sint32 GetVoiceFromField(uint32 mask, sint16 ordinal);
void PauseMusicUnderscore(sint32 paused);

void KillAllEventsForSound(SOUND_BANK *bank, sint16 idx);

void stop_fades(void);

#include "object.h"
#include "runtime.h"

enum
{
    MAIN_RANDOM_VOICE_COUNT = 6,
    CATACOMB_RANDOM_VOICE_COUNT = 5,
    PARK2_RANDOM_VOICE_COUNT = 7,
    SUBWAY3_RANDOM_VOICE_COUNT = 1
};

typedef struct
{
    sint16 tracks[5];
    uint32 interval;
} XA_RANDOM_CONFIG;

typedef struct
{
    const XA_RANDOM_CONFIG *config;
    uint32 played;
    uint32 deadline;
} XA_RANDOM_VOICE;

extern XA_RANDOM_VOICE main_random_voices[MAIN_RANDOM_VOICE_COUNT];
extern XA_RANDOM_VOICE catacomb_random_voices[CATACOMB_RANDOM_VOICE_COUNT];
extern XA_RANDOM_VOICE park2_random_voices[PARK2_RANDOM_VOICE_COUNT];
extern XA_RANDOM_VOICE subway3_random_voices[SUBWAY3_RANDOM_VOICE_COUNT];

sint32 SysSoundPlayRandXA(XA_RANDOM_VOICE *voice, GAME_OBJECT *actor);
sint32 voice_play(XA_RANDOM_VOICE *voice);
uint32 random_voice_poll(XA_RANDOM_VOICE *voice, GAME_OBJECT *actor);
uint32 random_voice_play_once(XA_RANDOM_VOICE *voice, GAME_OBJECT *actor, uint32 fallback);
void random_voice_module_reset(GAME_MODULE_ID module);

#endif
