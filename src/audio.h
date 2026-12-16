#ifndef AUDIO_H
#define AUDIO_H

#include "xport.h"
#include "psx_spu.h"

sint32 reverb_enable(sint32 enabled);
sint32 reverb_mode(sint16 mode);
sint32 reverb_depth(sint16 left, sint16 right);
uint32 psyq_SsSetTickMode(sint32 tick_mode);
sint32 serial_volume(sint32 selector, sint16 left, sint16 right);

sint32 psyq__SsVmSeqKeyOff(sint16 sequence_track);
sint32 _SsSndStop(sint32 sequence, sint16 track);
uint32 _SsSndSetVol(sint32 sequence, sint16 track, uint16 left, uint16 right);
uint32 Snd_SetPlayMode(sint32 sequence, sint32 track, sint8 mode, sint8 repeats);
uint32 SsSepPlay(sint16 sequence, sint16 track, sint8 mode, sint16 repeats);
uint32 psyq_SsInit(void);

sint32 SsUtReverbOff(void);

void sequence_start(void);
sint32 SsUtReverbOn(void);

void sequence_timer(sint32 vblank_counter);

sint32 SsSepStop(sint16 sequence, sint16 track);

uint32 _SsSetNrpnVabAttr15(uint8 mode);

uint32 _SsSetNrpnVabAttr16(uint8 depth);

uint32 _SsSetNrpnVabAttr17(uint8 feedback);

uint32 scus_942_40__SsSetNrpnVabAttr17(uint8 delay);

uint32 scus_942_40__SsSetNrpnVabAttr17_variant2(uint8 delay);

uint32 _SsContDamper(sint16 sequence, sint16 track, uint8 level);

uint32 _SsContResetAll(sint16 sequence, sint16 track);

void SsSetMarkCallback(sint16 sequence, sint16 track, SpuSequenceMarkCallback callback);

uint32 SsSepOpen(const uint8 *stream, uint32 stream_bytes, sint32 bank, sint32 tracks);

uint32 _SsVmSetSeqVol(sint16 sequence_track, sint16 in_left, sint16 in_right);

extern const SpuSequenceOpenCallbacks sound_sequence_open_callbacks;
void sequence_publish(void);

#include "sound.h"

typedef enum
{
    AUDIO_BUS_EFFECTS,
    AUDIO_BUS_MUSIC,
    AUDIO_BUS_VOICE,
    AUDIO_BUS_COUNT
} AUDIO_BUS;

typedef struct
{
    uint16 volume[AUDIO_BUS_COUNT];
    uint8 user_volume[AUDIO_BUS_COUNT];
    uint8 user_stereo;
    uint16 stereo_mode;
    uint32 enabled;
    sint16 loops_paused;
    uint16 movie_volume;
} AUDIO_MIX;

extern AUDIO_MIX audio_mix;

uint32 SysSoundSetStereoFlag(uint32 stereo);
uint32 SysSoundGetStereoFlag(void);
sint32 SysSoundSetMasterVolume(sint32 bus, uint32 volume);
sint32 SysSoundGetMasterVolume(sint32 bus);
void SetSoundVol(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode);
sint32 PauseAllLoops(sint32 paused);
sint32 SetMasterVolume(sint32 bus, sint16 volume);

typedef struct
{
    sint16 selected_mode;
    sint16 volume;
    uint16 depth_requested;
    sint16 pending;
} AUDIO_REVERB;

extern AUDIO_REVERB audio_reverb;

sint32 ReverbOn(void);
sint32 ReverbOff(void);
sint32 ReverbSet(sint16 mode, sint16 volume);

sint32 PrepareMovieSound(void);

sint32 GetVolumesFromPan(sint16 volume, sint16 pan, sint16 *left, sint16 *right, sint16 bus);
sint32 SetStereoMode(sint16 stereo);

sint32 SetupSound(sint32 enabled);

sint32 GetVoiceVolume(SOUND_BANK *bank, sint16 program_idx, sint16 tone_idx, sint16 in_left, sint16 in_right, sint16 *out_left, sint16 *out_right);

sint32 psyq_SsVabTransCompleted(sint16 mode);

#endif
