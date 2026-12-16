#include "game.h"

#include "midi.h"

#include "audio.h"
#include "psx_spu.h"

uint32 sequence_volume(sint16 sequence_track, sint16 left, sint16 right, sint16 mode)
{
    return _SsVmSetSeqVol(sequence_track, left, right);
}

enum
{
    MIDI_CALLBACK_TRACK_COUNT = 32,
    MIDI_VARIABLE_COUNT = 8,
    MIDI_QUEUED_TRACK_COUNT = 8,
    MIDI_TEMPLATE_COUNT = 16,
    MIDI_TEMPLATE_TRACK_COUNT = 16,
    MIDI_MACRO_COUNT = 4,
    MIDI_MACRO_COMMAND_COUNT = 16
};

typedef struct
{
    uint8 count, variable;
    uint8 track[MIDI_TEMPLATE_TRACK_COUNT];
    uint8 min[MIDI_TEMPLATE_TRACK_COUNT];
    uint8 max[MIDI_TEMPLATE_TRACK_COUNT];
} MIDI_TRACK_TEMPLATE;

typedef struct
{
    sint32 count;
    uint8 commands[MIDI_MACRO_COMMAND_COUNT];
} MIDI_MACRO;

typedef struct
{
    uint32 mute_mask;
    uint8 skip_mode, pending_or_macro_pos, state, selector;
} MIDI_CALLBACK_TRACK;

static struct
{
    uint32 excitement;
    uint16 volume, pan, macro_active;
    uint8 queued_count, track_page;
    MIDI_CALLBACK_TRACK tracks[MIDI_CALLBACK_TRACK_COUNT];
    uint8 variables[MIDI_VARIABLE_COUNT];
    uint8 queued_tracks[MIDI_QUEUED_TRACK_COUNT];
    MIDI_TRACK_TEMPLATE templates[MIDI_TEMPLATE_COUNT];
    MIDI_MACRO macros[MIDI_MACRO_COUNT];
} midi_control;

static void midi_require_payload_range(uint32 value, uint32 limit, const char *domain)
{
    XASSERT(value < limit);
    if (value >= limit)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: MIDI %s value %u exceeds domain %u\n", domain, value, limit));
        abort();
    }
}

void SoundSeqCallback(sint16 sequence, sint16 track, sint16 token)
{
    FUNCTION_MARKER(0x800C4B1C, "SCUS_942.40");
    if (sequence == -1)
    {
        for (uint32 slot = 0; slot < MIDI_QUEUED_TRACK_COUNT; ++slot)
        {
            midi_control.queued_tracks[MIDI_QUEUED_TRACK_COUNT - 1 - slot] = 0;
        }
        for (uint32 idx = 0; idx < MIDI_CALLBACK_TRACK_COUNT; ++idx)
        {
            midi_control.tracks[idx].skip_mode = 0;
            midi_control.tracks[idx].pending_or_macro_pos = 0;
            midi_control.tracks[idx].state = 0;
            midi_control.tracks[idx].selector = 0;
            midi_control.tracks[idx].mute_mask = 0;
        }
        for (uint32 idx = 0; idx < MIDI_TEMPLATE_COUNT; ++idx)
        {
            midi_control.templates[idx].count = 0;
            midi_control.templates[idx].variable = 0;
            for (uint32 slot = 0; slot < MIDI_TEMPLATE_TRACK_COUNT; ++slot)
            {
                midi_control.templates[idx].track[slot] = 0;
                midi_control.templates[idx].min[slot] = 0;
                midi_control.templates[idx].max[slot] = 0;
            }
        }
        midi_control.queued_count = 0;
        return;
    }
    XASSERT(track >= 0 && track < MIDI_CALLBACK_TRACK_COUNT);
    MIDI_CALLBACK_TRACK *parser = &midi_control.tracks[(uint32)track];
    if (parser->pending_or_macro_pos)
    {
        switch ((sint32)parser->state)
        {
            case 3:
            {
                uint32 tpl_idx;
                if (!parser->skip_mode)
                {
                    tpl_idx = parser->selector;
                    midi_require_payload_range((uint8)token, MIDI_TEMPLATE_TRACK_COUNT + 1, "template count");
                    midi_control.templates[tpl_idx].count = token;
                }
                else
                    parser->selector = token;
                parser->pending_or_macro_pos = 1;
                parser->state = 11;
                return;
            }
            case 11:
            {
                uint32 tpl_idx;
                sint32 track_count;
                if (!parser->skip_mode)
                {
                    tpl_idx = parser->selector;
                    midi_require_payload_range((uint8)token, MIDI_VARIABLE_COUNT + 1, "template variable");
                    midi_control.templates[tpl_idx].variable = token;
                    track_count = midi_control.templates[parser->selector].count;
                }
                else
                    track_count = parser->selector;
                parser->pending_or_macro_pos = 3 * track_count;
                parser->state = 4;
                return;
            }
            case 4:
            {
                uint32 entry_idx, field_idx, tpl_idx;
                sint32 payload_left;
                if (!parser->skip_mode)
                {
                    entry_idx = (parser->pending_or_macro_pos - 1) / 3;
                    field_idx = parser->pending_or_macro_pos % 3;
                    tpl_idx = parser->selector;
                    if (field_idx == 0)
                        midi_control.templates[tpl_idx].track[entry_idx] = token;
                    else if (field_idx == 2)
                        midi_control.templates[tpl_idx].min[entry_idx] = token;
                    else
                        midi_control.templates[tpl_idx].max[entry_idx] = token;
                }
                payload_left = (uint8)(parser->pending_or_macro_pos - 1);
                parser->pending_or_macro_pos = payload_left;
                if (!payload_left && parser->skip_mode == 1)
                    parser->skip_mode = 0;
                return;
            }
            case 1:;
                {
                    uint32 var_idx;
                    if (!parser->skip_mode)
                    {
                        var_idx = parser->selector;
                        midi_control.variables[var_idx] = token;
                    }
                    else if (parser->skip_mode == 1)
                        parser->skip_mode = 0;
                    break;
                }
            case 2:
            case 8:
            case 9:
            case 10:;
                {
                    sint32 threshold;
                    if (parser->skip_mode)
                    {
                        if (parser->skip_mode == 1)
                            parser->skip_mode = 0;
                    }
                    else
                    {
                        if (parser->state == 2)
                        {
                            threshold = midi_control.variables[parser->selector];
                        }
                        else
                            threshold = midi_control.excitement;
                        if ((parser->state == 2 || parser->state == 9) ? threshold != token : (parser->state == 8 ? threshold < token + 1 : token - 1 < threshold))
                            parser->skip_mode = 1;
                    }
                    break;
                }
            case 12:
            case 13:;
                {
                    uint32 var_idx;
                    sint32 threshold;
                    if (parser->skip_mode)
                    {
                        if (parser->pending_or_macro_pos == 1 && parser->skip_mode == 1)
                            parser->skip_mode = 0;
                    }
                    else if (parser->pending_or_macro_pos == 2)
                    {
                        var_idx = (uint8)(token - 1);
                        midi_require_payload_range(var_idx, MIDI_VARIABLE_COUNT, "conditional variable");
                        parser->selector = var_idx;
                    }
                    else
                    {
                        threshold = midi_control.variables[parser->selector];
                        if (parser->state == 12 ? token - 1 < threshold : threshold < token + 1)
                            parser->skip_mode = 1;
                    }
                    break;
                }
            case 14:
            {
                uint32 macro_idx;
                macro_idx = (uint8)(token - 1);
                midi_require_payload_range(macro_idx, MIDI_MACRO_COUNT, "macro selector");
                parser->selector = macro_idx;
                parser->pending_or_macro_pos = 1;
                parser->state = 15;
                return;
            }
            case 15:
            {
                uint32 macro_idx;
                midi_require_payload_range(token > 0 ? (uint32)token : 0, MIDI_MACRO_COMMAND_COUNT + 1, "macro count");
                macro_idx = parser->selector;
                parser->pending_or_macro_pos = 1;
                parser->state = 16;
                midi_control.macros[macro_idx].count = token;
                return;
            }
            case 16:
            {
                uint32 macro_idx;
                sint32 macro_pos, command_count;
                macro_idx = parser->selector;
                macro_pos = parser->pending_or_macro_pos;
                midi_require_payload_range((uint32)(macro_pos - 1), MIDI_MACRO_COMMAND_COUNT, "macro position");
                midi_control.macros[macro_idx].commands[macro_pos - 1] = (uint8)token;
                macro_pos = parser->pending_or_macro_pos;
                command_count = midi_control.macros[parser->selector].count;
                macro_pos = (uint8)(macro_pos + 1);
                parser->pending_or_macro_pos = macro_pos;
                if (command_count < macro_pos)
                    parser->pending_or_macro_pos = 0;
                return;
            }
            default:
                return;
        }
        parser->pending_or_macro_pos -= 1;
        return;
    }
    if (token < 0 || token >= 128)
        return;
    if (token <= 2)
    {
        parser->pending_or_macro_pos = 1;
        parser->selector = 0;
        parser->state = token + 8;
        return;
    }
    if (token == 6 || token == 7)
    {
        parser->pending_or_macro_pos = 2;
        parser->state = token + 6;
        return;
    }
    if (token == 9 || token == 10)
        return;
    if (token == 11)
    {
        parser->pending_or_macro_pos = 1;
        parser->state = 14;
        return;
    }
    if (token >= 32 && token < 48)
    {
        parser->pending_or_macro_pos = 1;
        parser->selector = token - 32;
        parser->state = 3;
        return;
    }
    if (token >= 96 && token < 104)
    {
        parser->pending_or_macro_pos = 1;
        parser->selector = token - 96;
        parser->state = 1;
        return;
    }
    if (token >= 120)
    {
        parser->pending_or_macro_pos = 1;
        parser->selector = token - 120;
        parser->state = 2;
        return;
    }
    if (token == 4)
    {
        if (parser->skip_mode == 1)
            parser->skip_mode = 2;
        return;
    }
    if (token == 5)
    {
        if (parser->skip_mode == 2)
            parser->skip_mode = 0;
        return;
    }
    if (parser->skip_mode)
    {
        if (parser->skip_mode == 1)
            parser->skip_mode = 0;
        return;
    }
    if (token == 3)
    {
        SsSepStop(sequence, track);
        return;
    }
    if (token == 8)
    {
        midi_control.track_page = 1;
        return;
    }
    if (token < 16)
    {
        MIDI_MACRO *macro;
        sint32 command_count;
        macro = &midi_control.macros[token - 12];
        command_count = macro->count;
        midi_control.macro_active = 1;
        if (command_count > 0)
        {
            sint32 command_idx = 0;
            do
            {
                if (!(sint16)midi_control.macro_active)
                    break;
                SoundSeqCallback(sequence, track, macro->commands[command_idx]);
                command_count = macro->count;
                ++command_idx;
                if (command_idx >= command_count)
                    break;
            } while (1);
        }
        midi_control.macro_active = 0;
        return;
    }
    if (token >= 16 && token < 24 || token >= 64 && token < 80)
    {
        sint32 queued_count;
        sint16 left, right;
        midi_control.macro_active = 0;
        SsSepStop(sequence, track);
        GetVolumesFromPan(((sint16)midi_control.volume), ((sint16)midi_control.pan), &left, &right, 1);
        if (token < 24)
        {
            _SsSndSetVol(sequence, (sint16)(midi_control.variables[token - 16] - 1), left, right);
            SsSepPlay(sequence, (sint16)(midi_control.variables[token - 16] - 1), 1, 0);
            if (!midi_control.queued_count)
                return;
            queued_count = midi_control.queued_count;
        }
        else
        {
            _SsSndSetVol(sequence, (sint16)(token + 16 * midi_control.track_page - 64), left, right);
            SsSepPlay(sequence, (sint16)(token + 16 * midi_control.track_page - 64), 1, 0);
            queued_count = midi_control.queued_count;
            midi_control.track_page = 0;
            if (!queued_count)
                return;
        }
        if (queued_count > 0)
        {
            sint32 queued_idx = 0;
            do
            {
                _SsSndSetVol(sequence, midi_control.queued_tracks[queued_idx], left, right);
                ++queued_idx;
                SsSepPlay(sequence, midi_control.queued_tracks[queued_idx - 1], 1, 0);
                queued_count = midi_control.queued_count;
            } while (queued_idx < queued_count);
        }
        midi_control.queued_count = 0;
        return;
    }
    if (token < 32)
    {
        sint32 queued_count;
        sint32 track_idx = midi_control.variables[token - 24] - 1;
        queued_count = midi_control.queued_count;
        midi_require_payload_range(queued_count, MIDI_QUEUED_TRACK_COUNT, "queued track count");
        midi_control.queued_tracks[queued_count] = track_idx;
        midi_control.queued_count += 1;
        return;
    }
    if (token < 64)
    {
        uint32 var_idx, tpl_idx, mute_mask;
        sint32 track_count, control_val;
        parser->selector = token - 48;
        var_idx = midi_control.templates[(uint32)(token - 48)].variable;
        control_val = var_idx ? midi_control.variables[var_idx - 1] : (sint32)midi_control.excitement;
        track_count = midi_control.templates[parser->selector].count;
        if (track_count > 0)
        {
            sint32 idx = 0;
            do
            {
                tpl_idx = parser->selector;
                if (midi_control.templates[tpl_idx].min[idx] - 1 < control_val)
                {
                    if (control_val < midi_control.templates[tpl_idx].max[idx] + 1)
                    {
                        mute_mask = parser->mute_mask;
                        mute_mask &= ~(1u << ((uint32)midi_control.templates[tpl_idx].track[idx] - 1 & 31));
                        parser->mute_mask = mute_mask;
                        goto next_track;
                    }
                }
                mute_mask = parser->mute_mask;
                mute_mask |= 1u << ((uint32)midi_control.templates[parser->selector].track[idx] - 1 & 31);
                parser->mute_mask = mute_mask;
            next_track:;
                track_count = midi_control.templates[parser->selector].count;
                ++idx;
            } while (idx < track_count);
        }
        SsChannelMute(sequence, track, (uint16)parser->mute_mask);
        return;
    }
    if (token < 96)
    {
        sint32 queued_count;
        sint32 track_idx = token - 80 + 16 * midi_control.track_page;
        queued_count = midi_control.queued_count;
        midi_require_payload_range(queued_count, MIDI_QUEUED_TRACK_COUNT, "queued track count");
        midi_control.queued_tracks[queued_count] = track_idx;
        queued_count = midi_control.queued_count;
        midi_control.track_page = 0;
        midi_control.queued_count = queued_count + 1;
        return;
    }
    if (token < 112)
    {
        sint32 val = midi_control.variables[token - 104];
        if (val < 126)
            midi_control.variables[token - 104] = val + 1;
        return;
    }
    sint32 val = midi_control.variables[token - 112];
    if (val)
        midi_control.variables[token - 112] = val - 1;
    return;
}

sint32 ResetMIDICallback(void)
{
    FUNCTION_MARKER(0x800C5D68, "SCUS_942.40");
    SoundSeqCallback(-1, 0, 0);
    return 0;
}

static sint32 SetGlobalExcite(uint8 level)
{
    FUNCTION_MARKER(0x800C5D04, "SCUS_942.40");
    sint32 excitement = level < 128 ? level : 127;
    midi_control.excitement = excitement;
    return excitement;
}

sint32 GetGlobalExcite(void)
{
    FUNCTION_MARKER(0x800C5D28, "SCUS_942.40");
    return (uint8)midi_control.excitement;
}

uint32 ClearMIDIMuteStatus(void)
{
    FUNCTION_MARKER(0x800C5D34, "SCUS_942.40");
    for (sint32 track = 15; track >= 0; --track)
    {
        midi_control.tracks[track].mute_mask = 0;
    }
    return 0x8010DF08;
}

void SetMIDIVolPan(sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C5D58, "SCUS_942.40");
    midi_control.volume = volume;
    midi_control.pan = pan;
}

sint32 SysUpdateMusicExciteLevel(sint32 target)
{
    sint32 level;
    FUNCTION_MARKER(0x8006CF68, "SCUS_942.40");
    level = (uint8)GetGlobalExcite();
    if (target < level)
        level -= 5;
    if (level < target)
        level = target;
    return SetGlobalExcite((uint8)level);
}

sint32 SysSetMusicExciteLevel(uint8 level)
{
    FUNCTION_MARKER(0x8006CF48, "SCUS_942.40");
    return SetGlobalExcite(level);
}

static uint32 keyoff(sint16 sequence)
{
    return psyq__SsVmSeqKeyOff(sequence);
}

static void close_sequence(sint16 sequence)
{
    spu_sequence_close(sequence, sequence_volume, keyoff);
}

MIDI_RESOURCE sound_common_midi;
MIDI_RESOURCE sound_level_midi;
MIDI_RESOURCE *midi_resources[MIDI_RESOURCE_COUNT];

typedef struct
{
    sint32 identity;
    sint16 format;
    sint16 tracks;
    sint32 bank_identity;
    sint16 sequence, reserved;
} MIDI_FILE_HEADER;

typedef char MIDI_FILE_HEADER_SIZE_CHECK[sizeof(MIDI_FILE_HEADER) == 16 ? 1 : -1];

static sint32 NextFreeMIDI(void)
{
    FUNCTION_MARKER(0x800C2FF4, "SCUS_942.40");
    for (sint32 idx = 0; idx < MIDI_RESOURCE_COUNT; ++idx)
    {
        if (!midi_resources[idx])
            return idx;
    }
    return -1;
}

MIDI_RESOURCE *FindMIDIDesc(sint32 identity)
{
    FUNCTION_MARKER(0x800C2FA8, "SCUS_942.40");
    for (uint32 idx = 0; idx < MIDI_RESOURCE_COUNT && midi_resources[idx]; ++idx)
    {
        if (midi_resources[idx]->identity == identity)
            return midi_resources[idx];
    }
    return NULL;
}

sint32 FindMIDIByID(sint16 sequence_id)
{
    FUNCTION_MARKER(0x800C302C, "SCUS_942.40");
    for (sint32 idx = 0; idx < MIDI_RESOURCE_COUNT; ++idx)
    {
        if (midi_resources[idx] && midi_resources[idx]->sequence == sequence_id)
            return idx;
    }
    return -1;
}

MIDI_RESOURCE **midi_resource_slot(sint16 sequence)
{
    sint32 idx = FindMIDIByID(sequence);
    XASSERT(idx >= 0 && idx < MIDI_RESOURCE_COUNT);
    if (idx < 0 || idx >= MIDI_RESOURCE_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: missing MIDI owner for sequence %d\n", sequence));
        abort();
    }
    return &midi_resources[idx];
}

sint32 SoundRegisterMIDI(MIDI_RESOURCE *midi)
{
    FUNCTION_MARKER(0x800BF158, "SCUS_942.40");
    if (!midi || !midi->file.data || midi->file.size > midi->file.capacity || midi->file.size < sizeof(MIDI_FILE_HEADER))
        return 0;
    for (uint32 i = 0; i < MIDI_RESOURCE_COUNT; ++i)
    {
        if (midi_resources[i] == midi)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: MIDI source registered over a live owner\n"));
            abort();
        }
    }
    MIDI_FILE_HEADER header;
    memcpy(&header, midi->file.data, sizeof(header));
    midi->identity = header.identity;
    midi->format = header.format;
    midi->track_count = header.tracks;
    midi->bank_identity = header.bank_identity;
    midi->sequence = header.sequence;
    if (midi->format && (midi->track_count < 0 || midi->track_count > MIDI_TRACK_COUNT))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: MIDI track count exceeds the configured mark domain\n"));
        XASSERT(midi->track_count >= 0 && midi->track_count <= MIDI_TRACK_COUNT);
        abort();
    }
    SOUND_BANK *bank = FindSoundBlockByID(midi->bank_identity);
    if (!bank)
        return 0;
    sint16 bank_id = (sint16)(uint32)bank->bank;
    sint32 idx = (sint16)NextFreeMIDI();
    if (idx == -1)
        return 0;
    MIDI_RESOURCE **slot = &midi_resources[idx];
    *slot = midi;
    const uint8 *stream = midi->file.data + sizeof(header);
    uint32 stream_bytes = midi->file.size - sizeof(header);
    uint32 sequence;
    if (!midi->format)
        sequence = spu_sequence_open(stream, stream_bytes, bank_id, &sound_sequence_open_callbacks);
    else
        sequence = SsSepOpen(stream, stream_bytes, bank_id, midi->track_count);
    (*slot)->sequence = (sint16)sequence;
    if ((*slot)->sequence < 0 || (*slot)->sequence >= 32)
    {
        *slot = NULL;
        midi->sequence = -1;
        return 0;
    }
    if (!midi->format)
        SsSetMarkCallback((*slot)->sequence, 0, SoundSeqCallback);
    else
        for (sint32 track = 0; track < midi->track_count; ++track)
        {
            SsSetMarkCallback((*slot)->sequence, (sint16)track, SoundSeqCallback);
        }
    return 1;
}

static void midi_detach_streams(sint16 sequence)
{
    SpuSequenceManager *manager = spu_sequence_manager();
    XASSERT(sequence >= 0 && sequence < manager->sequence_count);
    if (sequence < 0 || sequence >= manager->sequence_count)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: MIDI close without a configured native sequence owner\n"));
        abort();
    }
    for (sint16 track = 0; track < manager->track_count; ++track)
    {
        spu_sequence_stream_clear(spu_sequence_stream(sequence, track));
    }
}

static uint32 midi_close_slot(uint32 idx, uint8 clear_single_mark)
{
    MIDI_RESOURCE **slot = &midi_resources[idx];
    MIDI_RESOURCE *midi = *slot;
    sint16 sequence = midi->sequence;
    if (!midi->format)
    {
        (uint32) _SsSndStop((*slot)->sequence, 0);
        if (clear_single_mark)
            SsSetMarkCallback((*slot)->sequence, 0, NULL);
        close_sequence((*slot)->sequence);
    }
    else
    {
        sint32 count = midi->track_count;
        for (sint32 track = 0; track < count; ++track)
        {
            SsSepStop((*slot)->sequence, track);
            SsSetMarkCallback((*slot)->sequence, (sint16)track, NULL);
            count = (*slot)->track_count;
        }
        close_sequence((*slot)->sequence);
    }
    midi_detach_streams(sequence);
    if (sound_music.sounds && sound_music.sounds[sound_music.idx].sequence_or_default_note == sequence)
    {
        sound_music.sounds = NULL;
        sound_music.bank = NULL;
    }
    while (idx < MIDI_RESOURCE_COUNT - 1u)
    {
        midi_resources[idx] = midi_resources[idx + 1];
        ++idx;
    }
    midi_resources[idx] = NULL;
    midi->sequence = -1;
    midi->file = (GAME_FILE_BUFFER){0};
    return idx * 4;
}

uint32 ReleaseMIDI(MIDI_RESOURCE *midi)
{
    FUNCTION_MARKER(0x800BFA30, "SCUS_942.40");
    if (!midi)
        return MIDI_RESOURCE_COUNT;
    uint32 idx = 0;
    while (idx < MIDI_RESOURCE_COUNT && midi_resources[idx] != midi)
    {
        ++idx;
    }
    if (idx == MIDI_RESOURCE_COUNT)
        return MIDI_RESOURCE_COUNT;
    return midi_close_slot(idx, 0);
}

void midi_resources_release_all(void)
{
    uint32 idx = 0;
    while (idx < MIDI_RESOURCE_COUNT)
    {
        if (midi_resources[idx])
            midi_close_slot(idx, 1);
        else
            ++idx;
    }
}

static uint8 midi_source_overlaps(const MIDI_RESOURCE *midi, uintptr first, uintptr last)
{
    if (!midi || !midi->file.data || !midi->file.capacity)
        return 0;
    uintptr base = (uintptr)midi->file.data;
    return base < first ? first - base < midi->file.capacity : base < last;
}

void midi_resource_arena_release(const void *first, const void *last)
{
    uintptr begin = (uintptr)first, end = (uintptr)last;
    if (begin >= end)
        return;
    uint32 idx = 0;
    while (idx < MIDI_RESOURCE_COUNT)
    {
        if (midi_source_overlaps(midi_resources[idx], begin, end))
            midi_close_slot(idx, 0);
        else
            ++idx;
    }
    MIDI_RESOURCE *sources[] = {&sound_common_midi, &sound_level_midi};
    for (uint32 src_idx = 0; src_idx < sizeof(sources) / sizeof(sources[0]); ++src_idx)
    {
        if (midi_source_overlaps(sources[src_idx], begin, end))
        {
            sources[src_idx]->sequence = -1;
            sources[src_idx]->file = (GAME_FILE_BUFFER){0};
        }
    }
}
