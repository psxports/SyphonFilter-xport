#include "game.h"

#include "audio.h"

#include "system.h"

#include "midi.h"
#include "sound.h"
#include "psx_spu.h"

static sint32 sequence_pump(void);
static sint32 _SsSndPlay(uint32 sequence, uint32 track);

static void psyq_SsQuit(void);
static uint32 psyq__SsReadDeltaValue(sint32 sequence, sint32 track);
static void sequence_error(uint32 reason);

const SpuSequenceOpenCallbacks sound_sequence_open_callbacks = {sequence_publish, sequence_error};

static void ShutdownSound(void);

static void tick(void)
{
    sequence_pump();
}

static uint32 play(sint16 sequence, sint16 track)
{
    return _SsSndPlay(sequence, track);
}

static uint32 crescendo(sint16 sequence, sint16 track)
{
    return (uint32)((sint32)spu_sequence_guest_crescendo(sequence, track, sequence_volume));
}

static uint32 pause(sint16 sequence, sint16 track)
{
    return spu_sequence_guest_pause(sequence, track, spu_sequence_vm_sequence_key_off_protected);
}

static uint32 stop(sint16 sequence, sint16 track)
{
    return _SsSndStop(sequence, track);
}

static uint32 _SsVmFlush(void)
{
    FUNCTION_MARKER(0x800FA324, "SCUS_942.40");
    SsFlush();
    return SpuSetNoiseVoice(-1, 0);
}

sint32 reverb_enable(sint32 enabled)
{
    sint32 result = SpuSetReverb(enabled);
    if (result < 0 || result && spu_reverb_incomplete())
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Missing native SPU reverb processing adapter\n"));
        abort();
    }
    return result;
}

static sint32 reverb_apply(void)
{
    sint32 result = SpuSetReverbModeParam(&spu_reverb_attributes);
    if (spu_reverb_incomplete())
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Missing native SPU reverb parameter processing adapter\n"));
        abort();
    }
    return result;
}

sint32 reverb_mode(sint16 mode)
{
    uint32 mode_id = mode < 0 ? 0 - (uint32)mode : (uint32)mode;
    if ((mode_id & 0xFFFF) >= 10)
        return -1;
    spu_reverb_attributes.mask = 1;
    spu_reverb_attributes.mode = (sint16)(mode_id | (mode < 0 ? 256 : 0u));
    if (!(sint16)mode_id)
        reverb_enable(0);
    reverb_apply();
    return (sint16)mode_id;
}

sint32 reverb_depth(sint16 left, sint16 right)
{
    spu_reverb_attributes.mask = 6;
    spu_reverb_attributes.depth.left = (sint16)(left * 32767 / 127);
    spu_reverb_attributes.depth.right = (sint16)(right * 32767 / 127);
    return reverb_apply();
}

uint32 psyq_SsSetTickMode(sint32 tick_mode)
{
    FUNCTION_MARKER(0x800F7824, "SCUS_942.40");
    uint32 video_mode = GetVideoMode();
    return spu_sequence_select_tick_mode(tick_mode, video_mode);
}

/* FUNCTION_MARKER: 800F74F4 */
sint32 serial_volume(sint32 selector, sint16 left, sint16 right)
{
    SpuCommonAttr mix;
    sint8 input = (sint8)selector;
    if (input != 0 && input != 1)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Unbound original volume selector %d\n", input));
        abort();
    }
    memset(&mix, 0, sizeof(mix));
    if (left >= 128)
        left = 127;
    if (right >= 128)
        right = 127;
    if (input == 0)
    {
        mix.mask = 0xC0;
        mix.cd.volume.left = (sint16)(258 * left);
        mix.cd.volume.right = (sint16)(258 * right);
    }
    else
    {
        mix.mask = 0xC00;
        mix.ext.volume.left = (sint16)(258 * left);
        mix.ext.volume.right = (sint16)(258 * right);
    }
    SpuSetCommonAttr(&mix);
    /* The original common setter returns mask & 0x2000 on these paths */
    return 0;
}

/* FUNCTION_MARKER: 800E41B4 */

/* FUNCTION_MARKER: 800F6574 */
static sint32 sequence_pump(void)
{
    FUNCTION_MARKER(0x800F6574, "SCUS_942.40");
    static const SpuSequencePumpOps ops = {_SsVmFlush, play, crescendo, crescendo, spu_sequence_track_tempo_step, pause, spu_sequence_track_resume, stop};
    return spu_sequence_pump_tracks(&ops);
}

/* FUNCTION_MARKER: 800E4184 */

/* FUNCTION_MARKER: 800FDFFC */

/* FUNCTION_MARKER: 800FE004 */

/* FUNCTION_MARKER: 800FDF94 */

sint32 psyq__SsVmSeqKeyOff(sint16 sequence_track)
{
    FUNCTION_MARKER(0x800FD36C, "SCUS_942.40");
    return (sint32)spu_sequence_vm_sequence_key_off_protected(sequence_track);
}

static uint32 sequence_stop_key_off(sint16 sequence_track)
{
    return psyq__SsVmSeqKeyOff(sequence_track);
}

sint32 _SsSndStop(sint32 sequence, sint16 track)
{
    FUNCTION_MARKER(0x800F7314, "SCUS_942.40");
    return spu_sequence_guest_stop((sint16)sequence, track, sequence_stop_key_off);
}

uint32 _SsSndSetVol(sint32 sequence, sint16 track, uint16 left, uint16 right)
{
    FUNCTION_MARKER(0x800F7AFC, "SCUS_942.40");
    SpuSequenceTrack *track_state = spu_sequence_track((sint16)sequence, track);
    if (track_state->flags == 1)
        return _SsVmSetSeqVol((sint16)((uint32)sequence | (uint32)(sint32)track << 8), (sint16)left, (sint16)right);
    track_state->volume_left = left;
    track_state->volume_right = right;
    return 1;
}

uint32 Snd_SetPlayMode(sint32 sequence, sint32 track, sint8 mode, sint8 repeats)
{
    FUNCTION_MARKER(0x800F5B44, "SCUS_942.40");
    SpuSequenceTrack *track_state = spu_sequence_track((sint16)sequence, (sint16)track);
    track_state->stream.cursor = track_state->stream.start;
    track_state->stream.loop_start = track_state->stream.start;
    track_state->stream.replay = track_state->stream.start;
    track_state->flags &= ~0x200;
    track_state->flags &= ~4;
    track_state->play_limit = repeats;
    if (mode == 1)
    {
        track_state->flags |= 1;
        track_state->playing = mode;
        track_state->plays_done = 0;
        return _SsVmSetSeqVol((sint16)((uint32)sequence | (uint32)track << 8), (sint16)track_state->volume_left, (sint16)track_state->volume_right);
    }
    uint32 stop_flags = 1;
    if (mode == 0)
    {
        stop_flags = track_state->flags | 2;
        track_state->flags = stop_flags;
    }
    return stop_flags;
}

uint32 SsSepPlay(sint16 sequence, sint16 track, sint8 mode, sint16 repeats)
{
    FUNCTION_MARKER(0x800F594C, "SCUS_942.40");
    return Snd_SetPlayMode(sequence, track, mode, (sint8)repeats);
}

uint32 psyq_SsInit(void)
{
    FUNCTION_MARKER(0x800F2B84, "SCUS_942.40");
    SsInit();
    spu_sequence_clock()->tick = tick;
    spu_sequence_callbacks()->sequence_key_off = spu_sequence_vm_sequence_key_off_protected;
    return spu_sequence_manager()->tick_rate;
}

static sint32 _SsSndPlay(uint32 sequence, uint32 track)
{
    FUNCTION_MARKER(0x800F6A94, "SCUS_942.40");
    return (sint32)_SsSeqPlay((sint16)sequence, (sint16)track);
}

sint32 SsUtReverbOff(void)
{
    FUNCTION_MARKER(0x800F9CF4, "SCUS_942.40");
    return SpuSetReverb(0);
}

void sequence_start(void)
{
    FUNCTION_MARKER(0x800F6324, "SCUS_942.40");
    sequence_timer(1);
}

static void _SsVmDamperOff(void)
{
    FUNCTION_MARKER(0x800FA304, "SCUS_942.40");
    spu_vm_state()->release_offset = 0;
}

sint32 SsUtReverbOn(void)
{
    FUNCTION_MARKER(0x800F9D14, "SCUS_942.40");
    return reverb_enable(1);
}

void sequence_timer(sint32 vblank_counter)
{
    FUNCTION_MARKER(0x800F60F4, "SCUS_942.40");
    spu_sequence_start_timer(vblank_counter);
}

sint32 SsSepStop(sint16 sequence, sint16 track)
{
    FUNCTION_MARKER(0x800F74BC, "SCUS_942.40");
    return _SsSndStop(sequence, track);
}

static void ShutdownSound(void)
{
    FUNCTION_MARKER(0x800BFBFC, "SCUS_942.40");
    audio_reverb.depth_requested = 0;
    audio_reverb.selected_mode = 0;
    audio_reverb.volume = 0;
    SsUtReverbOff();
    reverb_mode(0);
    reverb_depth(0, 0);
    SpuClearReverbWorkArea(audio_reverb.selected_mode);
    ReleaseAllSoundBlocks();
    UnprepareXA();
    SsEnd();
    psyq_SsQuit();
}

static uint32 _SsVmDamperOn(void)
{
    FUNCTION_MARKER(0x800FA314, "SCUS_942.40");
    spu_vm_state()->release_offset = 2;
    return 2;
}

static void psyq_SsQuit(void)
{
    FUNCTION_MARKER(0x800F5994, "SCUS_942.40");
    SpuQuit();
}

static uint32 _SsVmSeKeyOff(sint16 bank, sint16 program, uint16 note)
{
    FUNCTION_MARKER(0x800FB854, "SCUS_942.40");
    return _SsVmKeyOff(33, bank, program, note);
}

static uint32 psyq_vmNoiseOff(uint32 voice)
{
    FUNCTION_MARKER(0x800FC2B4, "SCUS_942.40");
    return vmNoiseOff((uint8)voice);
}

static uint32 psyq_SpuSetNoiseVoice(sint32 mode, uint32 voices)
{
    FUNCTION_MARKER(0x800FA7B4, "SCUS_942.40");
    return SpuSetNoiseVoice(mode, voices);
}

static uint32 scus_942_40_psyq_SpuSetNoiseVoice(sint32 mode, uint32 voices)
{
    FUNCTION_MARKER(0x800FAAA4, "SCUS_942.40");
    return SpuSetReverbVoice(mode, voices);
}

static uint32 SsUtSetReverbDelay(sint16 delay)
{
    FUNCTION_MARKER(0x800F90B4, "SCUS_942.40");
    spu_reverb_attributes.delay = delay;
    spu_reverb_attributes.mask = SPU_REV_DELAYTIME;
    return SpuSetReverbModeParam(&spu_reverb_attributes);
}

static uint32 reverb_feedback(sint16 feedback)
{
    FUNCTION_MARKER(0x800F9CB4, "SCUS_942.40");
    spu_reverb_attributes.feedback = feedback;
    spu_reverb_attributes.mask = SPU_REV_FEEDBACK;
    return SpuSetReverbModeParam(&spu_reverb_attributes);
}

uint32 _SsSetNrpnVabAttr15(uint8 mode)
{
    FUNCTION_MARKER(0x800F4684, "SCUS_942.40");
    return spu_sequence_vm_reverb_type(mode);
}

uint32 _SsSetNrpnVabAttr16(uint8 depth)
{
    FUNCTION_MARKER(0x800F46B4, "SCUS_942.40");
    return spu_sequence_vm_reverb_depth(depth, depth);
}

uint32 _SsSetNrpnVabAttr17(uint8 feedback)
{
    FUNCTION_MARKER(0x800F46E4, "SCUS_942.40");
    return reverb_feedback(feedback);
}

uint32 scus_942_40__SsSetNrpnVabAttr17(uint8 delay)
{
    FUNCTION_MARKER(0x800F4714, "SCUS_942.40");
    return SsUtSetReverbDelay(delay);
}

uint32 scus_942_40__SsSetNrpnVabAttr17_variant2(uint8 delay)
{
    FUNCTION_MARKER(0x800F4744, "SCUS_942.40");
    return SsUtSetReverbDelay(delay);
}

static uint32 psyq__SsVmKeyOff(sint16 sequence, sint16 bank, sint16 program, uint16 note)
{
    FUNCTION_MARKER(0x800FB600, "SCUS_942.40");
    return _SsVmKeyOff(sequence, bank, program, note);
}

static uint32 delta(sint16 sequence, sint16 track)
{
    return psyq__SsReadDeltaValue(sequence, track);
}

static uint32 reverb(uint32 enabled)
{
    return SpuSetReverb((sint32)enabled);
}

uint32 _SsContDamper(sint16 sequence, sint16 track, uint8 level)
{
    FUNCTION_MARKER(0x800F3634, "SCUS_942.40");
    return spu_sequence_guest_damper(sequence, track, level, delta);
}

uint32 _SsContResetAll(sint16 sequence, sint16 track)
{
    FUNCTION_MARKER(0x800F3A94, "SCUS_942.40");
    return spu_sequence_guest_reset_controllers(sequence, track, reverb, delta);
}

static void sequence_error(uint32 reason)
{
    static const char *const messages[] = {
        "Can't Open Sequence data any more\n\n",
        "This is not SEQ Data.\n",
        "This is an old SEQ Data Format.\n",
        "This is not SEP Data.\n",
    };
    XASSERT(reason < sizeof(messages) / sizeof(messages[0]));
    if (reason >= sizeof(messages) / sizeof(messages[0]))
        abort();
#ifdef _DEBUG
    (void)fputs(messages[reason], stderr);
#endif
}

void SsSetMarkCallback(sint16 sequence, sint16 track, SpuSequenceMarkCallback callback)
{
    FUNCTION_MARKER(0x800F2C64, "SCUS_942.40");
    spu_sequence_set_mark_callback(sequence, track, callback);
}

static uint32 psyq__SsReadDeltaValue(sint32 sequence, sint32 track)
{
    FUNCTION_MARKER(0x800F4D74, "SCUS_942.40");
    SpuSequenceTrack *track_state = spu_sequence_track((sint16)sequence, (sint16)track);
    return spu_sequence_stream_delta(&track_state->stream, &track_state->elapsed_delta);
}

static sint32 _SsInitSoundSep(sint32 sequence, sint32 track, sint32 bank, const uint8 *stream, uint32 stream_bytes)
{
    FUNCTION_MARKER(0x800F4E24, "SCUS_942.40");
    return spu_sequence_sep_initialize((sint16)sequence, (sint16)track, (sint16)bank, stream, stream_bytes, &sound_sequence_open_callbacks);
}

uint32 SsSepOpen(const uint8 *stream, uint32 stream_bytes, sint32 bank, sint32 tracks)
{
    FUNCTION_MARKER(0x800F2C94, "SCUS_942.40");
    return spu_sequence_sep_open(stream, stream_bytes, (sint16)bank, (sint16)tracks, &sound_sequence_open_callbacks);
}

static sint32 psyq__SsVmVSetUp(uint16 bank, sint16 program)
{
    FUNCTION_MARKER(0x800FDAB4, "SCUS_942.40");
    return spu_vab_select_native(bank, program);
}

uint32 _SsVmSetSeqVol(sint16 sequence_track, sint16 in_left, sint16 in_right)
{
    FUNCTION_MARKER(0x800FCCF4, "SCUS_942.40");
    return spu_sequence_vm_set_track_volume(sequence_track, in_left, in_right);
}

#include "voice.h"

AUDIO_MIX audio_mix = {
    {0,  0,  0  },
    {80, 75, 127},
    1,
    1,
    0,
    0,
    0
};
AUDIO_REVERB audio_reverb = {-1, 0, 0, 0};

uint32 SysSoundSetStereoFlag(uint32 stereo)
{
    uint32 status;
    FUNCTION_MARKER(0x8006B7EC, "SCUS_942.40");
    status = SetStereoMode(stereo);
    audio_mix.user_stereo = (uint8)stereo;
    return status;
}

uint32 SysSoundGetStereoFlag(void)
{
    FUNCTION_MARKER(0x8006B818, "SCUS_942.40");
    return audio_mix.user_stereo;
}

sint32 SysSoundSetMasterVolume(sint32 bus, uint32 volume)
{
    FUNCTION_MARKER(0x8006B824, "SCUS_942.40");
    XASSERT((uint32)bus < AUDIO_BUS_COUNT);
    if ((uint32)bus >= AUDIO_BUS_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: preference channel outside audio bus domain: %d\n", bus));
        abort();
    }
    audio_mix.user_volume[bus] = (uint8)volume;
    return SetMasterVolume(bus, (sint16)volume);
}

sint32 SysSoundGetMasterVolume(sint32 bus)
{
    FUNCTION_MARKER(0x8006B854, "SCUS_942.40");
    XASSERT((uint32)bus < AUDIO_BUS_COUNT);
    if ((uint32)bus >= AUDIO_BUS_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: preference channel outside audio bus domain: %d\n", bus));
        abort();
    }
    return (sint8)audio_mix.user_volume[bus];
}

void SetSoundVol(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode)
{
    FUNCTION_MARKER(0x800C12E4, "SCUS_942.40");
    if (idx == -1 || bank->count - 1 < idx)
        return;
    SOUND_ENTRY *sounds = bank->sounds;
    SOUND_ENTRY *sound = sounds + idx;
    if (target == -1)
        target = sound->default_volume;
    sint32 stop = target == -3;
    if (stop)
        target = 0;
    uint16 kind = sound->flags & 31;
    if (kind == 11)
    {
        for (sint32 ordinal = 0; ordinal < sound->program_or_count; ++ordinal)
        {
            if ((sint8)((sounds + (idx + ordinal)) + 1)->voice_count == -1)
                SetSoundVol(bank, (sint16)(idx + ordinal + 1), target, 0, 2);
        }
        return;
    }
    if (kind == 0 || kind == 14)
    {
        sound->volume = (uint8)target;
        return;
    }
    if (kind == 1)
    {
        audio_mix.loops_paused = 0;
        if ((sint8)sound->voice_count == -1)
        {
            sound->volume = (uint8)target;
            return;
        }
        if (!duration)
        {
            RemoveSoundEvent(FindSoundEvent(4, bank, idx));
            sound->volume = (uint8)target;
            sint16 left, right;
            GetVolumesFromPan((uint8)target, ((sint16)sound->pan), &left, &right, sound->bus);
            SetLoopingVolume(sound, left, right);
            if (stop)
                StopSound(bank, idx);
            return;
        }
        sint16 delta = (sint16)(target - sound->volume);
        if (!delta)
            return;
        SOUND_EVENT *task = FindSoundEvent(4, bank, idx);
        if (retarget_mode == 3 && task)
        {
            sint16 target_delta = (sint16)(target - task->target);
            if (!target_delta)
            {
                sound->volume = (uint8)target;
                sint16 left, right;
                GetVolumesFromPan((uint8)target, ((sint16)sound->pan), &left, &right, sound->bus);
                SetLoopingVolume(sound, left, right);
                RemoveSoundEvent(task);
                if (stop)
                    StopSound(bank, idx);
                return;
            }
            sint32 new_duration = delta * duration / target_delta;
            if (new_duration < 0)
                new_duration = -new_duration;
            duration = (sint16)new_duration;
            if (duration <= 0)
                duration = 1;
        }
        if (!task)
        {
            task = NewSoundEvent(4, bank, idx);
            if (!task)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: sound event pool exhausted in SetSoundVol\n"));
                XASSERT(task != 0u);
                abort();
            }
        }
        sint32 delta_mag = delta;
        if (delta_mag < 0)
            delta_mag = -delta_mag;
        if (delta_mag < duration)
        {
            sint32 interval = duration / delta;
            if (interval < 0)
                interval = -interval;
            task->interval = (uint16)interval;
            task->interval_mode = (uint16)1;
            task->ticks = task->interval;
            task->step = (uint16)(target < (sounds + idx)->volume ? -1 : 1);
        }
        else
        {
            task->interval_mode = (uint16)0;
            task->step = (uint16)(delta / duration);
        }
        task->target = target;
        task->stop = (uint16)stop;
        return;
    }
    if (kind != 2)
        return;
    uint8 sequence = sound->sequence_or_default_note;
    if (sequence == 99)
        return;
    uint8 bus = sound->bus;
    XASSERT(bus < AUDIO_BUS_COUNT);
    if (bus >= AUDIO_BUS_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: sound entry bus outside audio bus domain: %d\n", bus));
        abort();
    }
    sint16 gain = (sint16)audio_mix.volume[bus];
    sint32 new_volume = target * gain / 127;
    sint32 old_volume = sound->volume * gain / 127;
    if (new_volume == old_volume)
        return;
    sint8 track = (sint8)sound->track;
    sint16 change = (sint16)(new_volume - old_volume);
    if (track == -1)
        spu_sequence_guest_set_crescendo(sequence, 0, change, duration);
    else
        spu_sequence_guest_set_crescendo(sequence, track, change, duration);
    (sounds + idx)->volume = (uint8)target;
    if (stop)
    {
        SOUND_EVENT *task = NewSoundEvent(9, bank, idx);
        if (!task)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: sound event pool exhausted in SetSoundVol\n"));
            XASSERT(task != 0u);
            abort();
        }
        task->interval_mode = (uint16)1;
        task->ticks = duration;
    }
}

sint32 PauseAllLoops(sint32 paused)
{
    FUNCTION_MARKER(0x800C1B54, "SCUS_942.40");
    sint16 prev_paused = audio_mix.loops_paused;
    if (paused == prev_paused)
        return prev_paused;
    uint16 bus_volumes[AUDIO_BUS_COUNT];
    if (paused)
    {
        for (uint32 bus = 0; bus < AUDIO_BUS_COUNT; ++bus)
        {
            bus_volumes[bus] = audio_mix.volume[bus];
            audio_mix.volume[bus] = 0;
        }
    }
    for (uint32 bank_idx = 0; bank_idx < 16; ++bank_idx)
    {
        SOUND_BANK **slot = &sound_banks[bank_idx];
        SOUND_BANK *bank = (*slot);
        if (!bank)
            continue;
        uint8 count = bank->count;
        SOUND_ENTRY *sound = bank->sounds;
        for (sint32 idx = 0; idx < count; ++idx, ++sound)
        {
            uint16 kind = sound->flags & 31;
            if ((kind == 1 || kind == 3) && (sint8)sound->voice_count != -1 || kind == 2)
            {
                uint8 volume = sound->volume;
                bank = (*slot);
                SetSoundVol(bank, idx, volume, 0, 2);
            }
        }
    }
    if (paused)
    {
        for (uint32 bus = 0; bus < AUDIO_BUS_COUNT; ++bus)
        {
            audio_mix.volume[bus] = bus_volumes[bus];
        }
    }
    audio_mix.loops_paused = (sint16)paused;
    return 0;
}

sint32 ReverbOn(void)
{
    FUNCTION_MARKER(0x800C2C38, "SCUS_942.40");
    sint16 volume = audio_reverb.volume;
    audio_reverb.depth_requested = 1;
    audio_reverb.pending = 0;
    return reverb_depth(volume, volume);
}

sint32 ReverbOff(void)
{
    FUNCTION_MARKER(0x800C2C68, "SCUS_942.40");
    audio_reverb.depth_requested = 0;
    audio_reverb.pending = 0;
    return reverb_depth(0, 0);
}

sint32 ReverbSet(sint16 mode, sint16 volume)
{
    FUNCTION_MARKER(0x800C2C94, "SCUS_942.40");
    if (mode == -1)
        return ReverbOff();
    if (mode != audio_reverb.selected_mode)
    {
        SsUtReverbOff();
        reverb_depth(0, 0);
        reverb_mode(mode);
        SpuClearReverbWorkArea(mode);
        audio_reverb.pending = 1;
        SsUtReverbOn();
        audio_reverb.selected_mode = mode;
    }
    sint16 pending = audio_reverb.pending;
    audio_reverb.volume = volume;
    if (pending)
        return pending;
    return ReverbOn();
}

sint32 PrepareMovieSound(void)
{
    FUNCTION_MARKER(0x800C2D4C, "SCUS_942.40");
    RemoveSoundEvent(FindSoundEvent(11, 0, 100));
    SpuCommonAttr cd_mix = {.mask = 0x200, .cd = {.mix = 1}};
    SpuSetCommonAttr(&cd_mix);
    serial_volume(0, 127, 127);
    SpuCommonAttr cd_reverb = {.mask = 0x100, .cd = {.reverb = 0}};
    SpuSetCommonAttr(&cd_reverb);
    audio_mix.movie_volume = 127;
    return 127;
}

sint32 GetVolumesFromPan(sint16 volume, sint16 pan, sint16 *left, sint16 *right, sint16 bus)
{
    FUNCTION_MARKER(0x800C34C0, "SCUS_942.40");
    if (!left || !right)
        abort();
    XASSERT((uint32)bus < AUDIO_BUS_COUNT);
    if ((uint32)bus >= AUDIO_BUS_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: pan bus outside audio bus domain: %d\n", bus));
        abort();
    }
    sint16 bus_volume = (sint16)(volume * ((sint16)audio_mix.volume[bus]) / 127);
    if (!bus_volume)
    {
        *right = 0;
        *left = 0;
        return 0;
    }
    sint32 rear_weight = 0;
    sint32 folded_pan = pan;
    if ((uint16)(pan - 91) < 179)
    {
        sint32 rear_angle = pan - 180;
        if (rear_angle < 0)
            rear_angle = -rear_angle;
        rear_weight = 90 - rear_angle;
        folded_pan = 180 - pan;
        if (folded_pan < 0)
            folded_pan += 360;
    }
    if (folded_pan >= 91)
        folded_pan -= 360;
    sint32 balance = (folded_pan + 91) * 127 / 180;
    if (!audio_mix.stereo_mode)
    {
        sint32 mono = rear_weight ? bus_volume * 95 / 100 : bus_volume;
        *right = (sint16)mono;
        *left = (sint16)mono;
    }
    else
    {
        if (balance < 64)
        {
            *left = bus_volume;
            *right = (sint16)(bus_volume * balance / 64);
        }
        else
        {
            sint32 left_volume = balance == 64 ? bus_volume : bus_volume * (127 - balance) / 64;
            *left = (sint16)left_volume;
            *right = bus_volume;
        }
        if (rear_weight)
        {
            sint16 prev_left = *left;
            *left = (sint16)(prev_left - prev_left / 4 * rear_weight / 90);
            sint16 prev_right = *right;
            *right = (sint16)(prev_right - prev_right / 4 * rear_weight / 90);
        }
    }
    if (!*left)
        *left = 1;
    if (!*right)
        *right = 1;
    return 1;
}

sint32 SetMasterVolume(sint32 bus, sint16 volume)
{
    FUNCTION_MARKER(0x800C3814, "SCUS_942.40");
    if (xa_playback.ducking_mode && xa_playback.ducking_mode != 3 && bus != AUDIO_BUS_VOICE)
    {
        if (xa_playback.ducking_mode == 2)
            stop_fades();
        sint16 effects_volume = (sint16)xa_playback.saved_effects;
        xa_playback.ducking_mode = 0;
        SetMasterVolume(AUDIO_BUS_EFFECTS, effects_volume);
        SetMasterVolume(AUDIO_BUS_MUSIC, ((sint16)xa_playback.saved_music));
    }
    XASSERT((uint32)bus < AUDIO_BUS_COUNT);
    if ((uint32)bus >= AUDIO_BUS_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: master bus outside audio bus domain: %d\n", bus));
        abort();
    }
    uint16 *gain = audio_mix.volume + bus;
    *gain = volume;
    if (volume >= 128)
        *gain = 127;
    SOUND_ENTRY *music_sounds = sound_music.sounds;
    if (music_sounds)
    {
        if (bus == (music_sounds + sound_music.idx)->bus)
            AdjustRunningMusicVol();
    }
    if (bus == AUDIO_BUS_VOICE)
    {
        sint32 voice_volume = xa_playback.volume * 60 / 100;
        if (voice_volume >= 128)
            voice_volume = 127;
        sint16 left, right;
        GetVolumesFromPan(voice_volume, xa_playback.pan, &left, &right, 2);
        serial_volume(0, left, right);
    }
    for (uint32 bank_idx = 0; bank_idx < 16; ++bank_idx)
    {
        SOUND_BANK **slot = &sound_banks[bank_idx];
        SOUND_BANK *bank = (*slot);
        if (!bank)
            continue;
        uint8 count = bank->count;
        SOUND_ENTRY *sounds = bank->sounds;
        for (sint32 idx = 0; idx < count; ++idx)
        {
            SOUND_ENTRY *sound = sounds + idx;
            uint16 kind = sound->flags & 31;
            if ((kind == 1 || kind == 3) && (sint8)sound->voice_count != -1 || kind == 2)
            {
                uint8 cur_volume = sound->volume;
                bank = (*slot);
                SetSoundVol(bank, idx, cur_volume, 0, 2);
            }
        }
    }
    return 0;
}

sint32 SetStereoMode(sint16 stereo)
{
    FUNCTION_MARKER(0x800C3A8C, "SCUS_942.40");
    audio_mix.stereo_mode = stereo;
    if (stereo == 1)
        SsSetStereo();
    else
        SsSetMono();
    return 1;
}

sint32 SetupSound(sint32 enabled)
{
    uint32 i;
    FUNCTION_MARKER(0x800BEB64, "SCUS_942.40.DEP");
    psyq_SsInit();
    audio_mix.enabled = enabled;
    spu_sequence_set_table(2, 16);
    sound_events_reset_indices();
    for (i = 0; i < 16; ++i)
    {
        sound_banks[i] = NULL;
    }
    for (i = 0; i < 6; ++i)
    {
        midi_resources[i] = NULL;
    }
    for (i = 0; i < AUDIO_BUS_COUNT; ++i)
    {
        audio_mix.volume[i] = 127;
    }
    SsSetMVol(127, 127);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 127, 127);
    audio_reverb.depth_requested = 0;
    SsUtReverbOff();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    ClearMIDIMuteStatus();
    psyq_SsSetTickMode(3);
    sequence_timer(1);
    SetStereoMode(1);
    return 1;
}

sint32 GetVoiceVolume(SOUND_BANK *bank, sint16 program_idx, sint16 tone_idx, sint16 in_left, sint16 in_right, sint16 *out_left, sint16 *out_right)
{
    FUNCTION_MARKER(0x800C31E8, "SCUS_942.40");
    sint16 peak;
    sint32 pan;
    if (in_right < in_left)
    {
        peak = in_left;
        pan = in_right * 64 / (in_left ? in_left : 1);
    }
    else
    {
        peak = in_right;
        pan = 127 - in_left * 63 / (in_right ? in_right : 1);
    }
    VabHdr header;
    ProgAtr program;
    VagAtr tone;
    if (SsUtGetVabHdr((sint16)bank->bank, &header) < 0 || SsUtGetProgAtr((sint16)bank->bank, program_idx, &program) < 0 || SsUtGetVagAtr((sint16)bank->bank, program_idx, tone_idx, &tone) < 0)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: missing native VAB attributes in voice mix\n"));
        abort();
    }
    uint32 volume = 129 * header.mvol * program.mvol;
    volume = volume / 127 * tone.vol;
    volume = volume / 127 * peak;
    uint32 right = volume / 127;
    uint32 left = right;
    if (header.pan < 65)
        right = (right * header.pan) >> 6;
    else
        left = (left * (127 - header.pan)) >> 6;
    if (program.mpan < 65)
        right = (right * program.mpan) >> 6;
    else
        left = (left * (127 - program.mpan)) >> 6;
    if (tone.pan < 65)
        right = (right * tone.pan) >> 6;
    else
        left = (left * (127 - tone.pan)) >> 6;
    sint16 input_pan = (sint16)pan;
    sint32 left_scale = 1;
    if (input_pan < 65)
        right = (right * input_pan) >> 6;
    else
    {
        left_scale = 127 - input_pan;
        left = (left * left_scale) >> 6;
    }
    *out_left = (sint16)(uint16)left;
    *out_right = (sint16)(uint16)right;
    return left_scale;
}

static uint32 sequence_reverb(uint32 enabled)
{
    return reverb_enable((sint32)enabled);
}

static uint32 depth(sint16 left, sint16 right)
{
    return reverb_depth(left, right);
}

static uint32 midi_note(uint32 sequence, uint32 track, uint32 note, uint32 velocity)
{
    return _SsNoteOn((sint16)((sint16)sequence), (sint16)((sint16)track), ((uint8)note), ((uint8)velocity));
}

static uint32 midi_program(uint32 sequence, uint32 track, uint32 program)
{
    return _SsSetProgramChange((sint16)((sint16)sequence), (sint16)((sint16)track), ((uint8)program));
}

static uint32 midi_meta(uint32 sequence, uint32 track, uint32 value)
{
    return spu_sequence_guest_meta((sint16)sequence, (sint16)track, 0, _SsReadDeltaValue);
}

static uint32 midi_pitch(uint32 sequence, uint32 track)
{
    return spu_sequence_guest_pitch_bend((sint16)sequence, (sint16)track, spu_sequence_guest_set_pitch, _SsReadDeltaValue);
}

static uint32 midi_control(uint32 sequence, uint32 track, uint32 controller)
{
    return _SsSetControlChange((sint16)((sint16)sequence), (sint16)((sint16)track), ((uint8)controller));
}

static uint32 midi_bank(uint32 sequence, uint32 track)
{
    return spu_sequence_guest_bank((sint16)sequence, (sint16)track, _SsReadDeltaValue);
}

static uint32 midi_volume(uint32 sequence, uint32 track, uint32 volume)
{
    return spu_sequence_guest_volume((sint16)sequence, (sint16)track, (uint8)volume, spu_sequence_guest_set_voice_volume, _SsReadDeltaValue);
}

static uint32 midi_pan(uint32 sequence, uint32 track, uint32 pan)
{
    return spu_sequence_guest_pan((sint16)sequence, (sint16)track, (uint8)pan, spu_sequence_guest_set_voice_volume, _SsReadDeltaValue);
}

static uint32 midi_expression(uint32 sequence, uint32 track, uint32 expression)
{
    return spu_sequence_guest_expression((sint16)sequence, (sint16)track, (uint8)expression, spu_sequence_guest_set_program_volume, spu_sequence_guest_set_voice_volume, _SsReadDeltaValue);
}

static uint32 midi_damper(uint32 sequence, uint32 track, uint32 value)
{
    return _SsContDamper((sint16)sequence, (sint16)track, (uint8)value);
}

static uint32 midi_nrpn_lsb(uint32 sequence, uint32 track, uint32 value)
{
    return _SsContNrpn1((sint16)((sint16)sequence), (sint16)((sint16)track), ((uint8)value));
}

static uint32 midi_nrpn_msb(uint32 sequence, uint32 track, uint32 value)
{
    return _SsContNrpn2((sint16)((sint16)sequence), (sint16)((sint16)track), ((uint8)value));
}

static uint32 midi_rpn_lsb(uint32 sequence, uint32 track, uint32 value)
{
    return spu_sequence_guest_rpn_lsb((sint16)sequence, (sint16)track, (uint8)value, _SsReadDeltaValue);
}

static uint32 midi_rpn_msb(uint32 sequence, uint32 track, uint32 value)
{
    return spu_sequence_guest_rpn_msb((sint16)sequence, (sint16)track, (uint8)value, _SsReadDeltaValue);
}

static uint32 midi_reverb(uint32 sequence, uint32 track, uint32 value)
{
    return spu_sequence_guest_reverb_depth((sint16)sequence, (sint16)track, (uint8)value, depth, _SsReadDeltaValue);
}

static uint32 midi_reset_all(uint32 sequence, uint32 track)
{
    return _SsContResetAll((sint16)sequence, (sint16)track);
}

static uint32 midi_data_entry(uint32 sequence, uint32 track, uint32 value)
{
    return spu_sequence_guest_data_entry((sint16)sequence, (sint16)track, (uint8)value, _SsReadDeltaValue);
}

static void midi_attribute0(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(0, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute1(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(1, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute2(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(2, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute3(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(3, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(4, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute5(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(5, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute6(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(6, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute7(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(7, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute8(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(8, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute9(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(9, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute10(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(10, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute11(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(11, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute12(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(12, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute13(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(13, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute14(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    spu_sequence_guest_nrpn_attr(14, bank, program, tone, attributes, value, sequence_reverb);
}

static void midi_attribute15(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    _SsSetNrpnVabAttr15(value);
}

static void midi_attribute16(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    _SsSetNrpnVabAttr16(value);
}

static void midi_attribute17(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    _SsSetNrpnVabAttr17(value);
}

static void midi_attribute18(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    scus_942_40__SsSetNrpnVabAttr17(value);
}

static void midi_attribute19(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, sint16 command, uint8 value)
{
    scus_942_40__SsSetNrpnVabAttr17_variant2(value);
}

void sequence_publish(void)
{
    SpuSequenceCallbacks *callbacks = spu_sequence_callbacks();
    callbacks->note = midi_note;
    callbacks->program = midi_program;
    callbacks->meta = midi_meta;
    callbacks->pitch = midi_pitch;
    callbacks->control = midi_control;
    callbacks->bank = midi_bank;
    callbacks->volume = midi_volume;
    callbacks->pan = midi_pan;
    callbacks->expression = midi_expression;
    callbacks->damper = midi_damper;
    callbacks->nrpn_lsb = midi_nrpn_lsb;
    callbacks->nrpn_msb = midi_nrpn_msb;
    callbacks->rpn_lsb = midi_rpn_lsb;
    callbacks->rpn_msb = midi_rpn_msb;
    callbacks->reverb = midi_reverb;
    callbacks->reset_all = midi_reset_all;
    callbacks->data_entry = midi_data_entry;
    callbacks->attributes[0] = midi_attribute0;
    callbacks->attributes[1] = midi_attribute1;
    callbacks->attributes[2] = midi_attribute2;
    callbacks->attributes[3] = midi_attribute3;
    callbacks->attributes[4] = midi_attribute4;
    callbacks->attributes[5] = midi_attribute5;
    callbacks->attributes[6] = midi_attribute6;
    callbacks->attributes[7] = midi_attribute7;
    callbacks->attributes[8] = midi_attribute8;
    callbacks->attributes[9] = midi_attribute9;
    callbacks->attributes[10] = midi_attribute10;
    callbacks->attributes[11] = midi_attribute11;
    callbacks->attributes[12] = midi_attribute12;
    callbacks->attributes[13] = midi_attribute13;
    callbacks->attributes[14] = midi_attribute14;
    callbacks->attributes[15] = midi_attribute15;
    callbacks->attributes[16] = midi_attribute16;
    callbacks->attributes[17] = midi_attribute17;
    callbacks->attributes[18] = midi_attribute18;
    callbacks->attributes[19] = midi_attribute19;
}

static sint32 completed(sint32 mode)
{
    sint32 status = SpuIsTransferCompleted(mode);
    if (spu_transfer_failed())
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Failed native SPU transfer completion owner\n"));
        abort();
    }
    return status;
}

sint32 psyq_SsVabTransCompleted(sint16 mode)
{
    FUNCTION_MARKER(0x800FE7B4, "SCUS_942.40");
    return (sint16)completed(mode);
}
