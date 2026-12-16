#include "game.h"

#include "sound.h"

#include <stdlib.h>
#include <stdio.h>

#include "audio.h"

#include "psx_spu.h"
#include "midi.h"

static SOUND_BANK *FindSoundBlockByNum(sint32 bank_id);
static SOUND_BANK *SoundRegisterVABPartly(const GAME_FILE_BUFFER *header, const GAME_FILE_BUFFER *samples, uint32 bytes);
static sint32 GetPanChange(sint16 dir, sint16 cur, sint16 target);

uint8 sound_banks_loaded;
SOUND_BANK_COMPLETION sound_bank_completion;
SOUND_BANK *sound_banks[16];
SOUND_BANK *sound_channels[6];
SOUND_BANK *sound_bank_pending;
sint32 sound_bank_pending_number = -1;
SOUND_MUSIC_SELECTION sound_music;

static sint32 PlaySoundVolPanByID(sint32 id, sint16 idx, sint16 volume, sint16 pan);
static sint32 PlaySoundVolPanByNum(uint32 bank_id, sint16 idx, sint16 volume, sint16 pan);
static sint32 PlayMusicUnderscoreVolPanByID(sint32 id, sint16 idx, sint16 volume, sint16 pan);
static void SetMusicUnderscoreVol(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode);
static void SetSoundVolByID(sint32 id, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode);
static void SetSoundVolByNum(uint32 bank_id, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode);
static sint32 GetSoundVolByID(sint32 id, sint16 idx, sint16 selector);
static sint32 GetSoundVolByNum(uint32 bank_id, sint16 idx, sint16 selector);
static sint32 GetSoundNoteByID(sint32 id, sint16 idx, sint16 selector);
static sint32 GetSoundNoteByNum(uint32 bank_id, sint16 idx, sint16 selector);
static intptr StopAllSoundsInBlockByID(sint32 id);
static void StopSoundByID(sint32 id, sint16 idx);
static void StopSoundByNum(uint32 slot, sint16 idx);
static intptr StopAllSoundsInBlockByNum(uint32 slot);

sint32 SysStopSound(void)
{
    uint32 idx;
    FUNCTION_MARKER(0x8006B868, "SCUS_942.40");
    if (sound_banks_loaded)
    {
        SysStopAllSongs();
        ReverbOff();
        if (sound_common_midi.file.data)
            ReleaseMIDI(&sound_common_midi);
        if (sound_level_midi.file.data)
            ReleaseMIDI(&sound_level_midi);
        ReleaseXA(menu_xa);
        for (idx = 0; idx < 4; ++idx)
        {
            ReleaseOneSoundBlock(sound_channels[idx]);
        }
        sound_banks_loaded = 0;
    }
    return 0;
}

static sint32 SetupAllLoaded(sint16 reverb_mode, sint16 reverb_volume)
{
    FUNCTION_MARKER(0x800BF2A0, "SCUS_942.40");
    SOUND_BANK **slot;
    uint32 idx;
    uint32 count;
    SOUND_BANK *bank;
    SOUND_ENTRY *sound;
    SOUND_BANK *src_bank;
    MIDI_RESOURCE *midi;
    uint32 src_idx;
    SOUND_ENTRY *src_sound;
    uint32 flags;
    uint32 kind;
    for (slot = sound_banks; slot < sound_banks + 16; ++slot)
    {
        bank = (*slot);
        if (!bank)
            continue;
        if (bank->linked)
            continue;
        count = bank->count;
        for (idx = 0; idx < count; ++idx)
        {
            sound = ((*slot))->sounds + idx;
            if ((sound->flags & 0x1F) == 2)
            {
                midi = FindMIDIDesc((sint32)sound->reference_or_voices);
                sound = ((*slot))->sounds + idx;
                sound->sequence_or_default_note = (uint8)(uint32)(midi ? (uint16)midi->sequence : 99);
            }
        }
    }
    for (slot = sound_banks; slot < sound_banks + 16; ++slot)
    {
        bank = (*slot);
        if (!bank)
            continue;
        count = bank->count;
        for (idx = 0; idx < count; ++idx)
        {
            bank = (*slot);
            sound = bank->sounds + idx;
            kind = sound->flags & 0x1F;
            if (bank->linked && sound->flags & 0xFFE0)
            {
                kind = (sound->flags & 0x8000) ? 10 : 9;
                sound->reference_or_voices = sound->flags >> 11 & 0xF;
                sound = ((*slot))->sounds + idx;
                sound->bank = (uint8)(sound->flags >> 5 & 0x3F);
            }
            if (kind - 7 >= 2 && kind - 9 >= 2)
            {
                bank = (*slot);
                sound = bank->sounds + idx;
                sound->bank = (uint8)bank->bank;
            }
            else
            {
                sound = ((*slot))->sounds + idx;
                src_idx = sound->bank;
                if (kind - 7 < 2)
                    src_bank = FindSoundBlockByID((sint32)sound->reference_or_voices);
                else
                    src_bank = FindSoundBlockByNum((sint32)sound->reference_or_voices);
                if (src_bank)
                {
                    sound = ((*slot))->sounds + idx;
                    sound->bank = (uint8)src_bank->bank;
                    src_sound = src_bank->sounds + src_idx;
                    sound = ((*slot))->sounds + idx;
                    sound->sequence_or_default_note = src_sound->sequence_or_default_note;
                    src_sound = src_bank->sounds + src_idx;
                    sound = ((*slot))->sounds + idx;
                    sound->track = src_sound->track;
                    src_sound = src_bank->sounds + src_idx;
                    sound = ((*slot))->sounds + idx;
                    sound->program_or_count = src_sound->program_or_count;
                    src_sound = src_bank->sounds + src_idx;
                    sound = ((*slot))->sounds + idx;
                    sound->first_tone = src_sound->first_tone;
                    if (kind == 7 || kind == 9)
                    {
                        src_sound = src_bank->sounds + src_idx;
                        sound = ((*slot))->sounds + idx;
                        sound->note = src_sound->note;
                        src_sound = src_bank->sounds + src_idx;
                        sound = ((*slot))->sounds + idx;
                        sound->fine = src_sound->fine;
                        src_sound = src_bank->sounds + src_idx;
                        sound = ((*slot))->sounds + idx;
                        sound->volume = src_sound->volume;
                        src_sound = src_bank->sounds + src_idx;
                        sound = ((*slot))->sounds + idx;
                        sound->pan = src_sound->pan;
                        src_sound = src_bank->sounds + src_idx;
                        sound = ((*slot))->sounds + idx;
                        sound->default_volume = src_sound->default_volume;
                        src_sound = src_bank->sounds + src_idx;
                        sound = ((*slot))->sounds + idx;
                        sound->default_pan = src_sound->default_pan;
                        src_sound = src_bank->sounds + src_idx;
                        sound = ((*slot))->sounds + idx;
                        sound->bus = src_sound->bus;
                    }
                    src_sound = src_bank->sounds + src_idx;
                    sound = ((*slot))->sounds + idx;
                    flags = src_sound->flags;
                    if (kind == 9 || kind == 10)
                    {
                        flags = flags & 0x1F | src_idx << 5 | sound->reference_or_voices << 11;
                        if (kind == 10)
                            flags |= 0x8000;
                    }
                    sound->flags = (uint16)flags;
                }
            }
            bank = (*slot);
            sound = bank->sounds + idx;
            if ((sound->flags & 0x1F) != 2 && !bank->linked)
                sound->sequence_or_default_note = sound->note;
        }
        if (count)
            bank = (*slot);
        bank->linked = 1;
    }
    return ReverbSet(reverb_mode, reverb_volume);
}

SOUND_BANK *FindSoundBlockByID(sint32 id)
{
    FUNCTION_MARKER(0x800C2EE0, "SCUS_942.40");
    for (uint32 idx = 0; idx < 16; ++idx)
    {
        SOUND_BANK *bank = sound_banks[idx];
        if (bank && bank->identity == id)
            return bank;
    }
    return 0;
}

static SOUND_BANK *FindSoundBlockByNum(sint32 bank_id)
{
    FUNCTION_MARKER(0x800C2F28, "SCUS_942.40");
    for (uint32 idx = 0; idx < 16; ++idx)
    {
        SOUND_BANK *bank = sound_banks[idx];
        if (bank && bank->bank == bank_id)
            return bank;
    }
    return 0;
}

typedef struct
{
    uint16 flags;
    uint8 bank, sequence_or_default_note, track, program_or_count, first_tone;
    uint8 note, fine, volume;
    uint16 pan;
    uint8 default_volume, reserved0;
    uint16 default_pan;
    uint8 voice_count, original_note, bus, reserved1;
    uint32 reference_or_voices;
} SOUND_ENTRY_FILE;

typedef char SOUND_ENTRY_FILE_SIZE_CHECK[sizeof(SOUND_ENTRY_FILE) == 24 ? 1 : -1];

static const uint32 sound_bank_spu_addresses[16] = {0x1040, 0x31D80, 0, 0x505C0, 0, 0x7A000, 0, 0, 0, 0x6D2C0, 0, 0, 0, 0, 0, 0};

static HOG_ARCHIVE sound_headers;

static void sound_bank_free_object(SOUND_BANK *bank)
{
    free(bank->sounds);
    free(bank);
}

static SOUND_BANK *SoundRegisterVAB(const GAME_FILE_BUFFER *header, const GAME_FILE_BUFFER *samples)
{
    FUNCTION_MARKER(0x800BED04, "SCUS_942.40");
    return SoundRegisterVABPartly(header, samples, 0);
}

static SOUND_BANK *SoundRegisterVABPartly(const GAME_FILE_BUFFER *header, const GAME_FILE_BUFFER *samples, uint32 bytes)
{
    FUNCTION_MARKER(0x800BED9C, "SCUS_942.40");
    VabHdr vab;
    uint32 sounds_offset, count;
    if (!header || !samples || !header->data || !samples->data || header->size > header->capacity || samples->size > samples->capacity || header->size < sizeof(vab) || bytes > samples->size)
        return NULL;
    memcpy(&vab, header->data, sizeof(vab));
    sounds_offset = vab.ver;
    count = (uint8)vab.fsize;
    /* sf-vab-program-snapshot-capacity: preserve the reviewed count limit */
    if (count > 70)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: sound control count exceeds 70: %u\n", count));
        XASSERT(count <= 70u);
        abort();
    }
    if (sounds_offset > header->size || count > (header->size - sounds_offset) / sizeof(SOUND_ENTRY_FILE))
        return NULL;
    if (count && (sounds_offset & 3 || sounds_offset < 32 || sounds_offset > 2080 || count > (2080u - sounds_offset) / sizeof(SOUND_ENTRY_FILE)))
        return NULL;
    if (count && 32 + (uint8)vab.vs / 2 * 16 + 16u > sounds_offset)
        return NULL;
    sint32 bank_id = vab.id;
    if (bank_id == -1)
    {
        bank_id = 8;
        while (bank_id < 16 && sound_banks[bank_id])
        {
            ++bank_id;
        }
    }
    if (bank_id < 0 || bank_id >= 16 || !sound_bank_spu_addresses[bank_id])
        return NULL;
    XASSERT(sound_bank_pending_number == -1);
    if (sound_bank_pending_number != -1)
        return NULL;
    if (sound_banks[bank_id] || sound_bank_pending && sound_bank_pending_number == bank_id)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: sound bank %d loaded over a live native owner\n", bank_id));
        XASSERT(!sound_banks[bank_id] && (!sound_bank_pending || sound_bank_pending_number != bank_id));
        abort();
    }
    SOUND_BANK *bank = calloc(1, sizeof(*bank));
    if (!bank)
        abort();
    if (count)
    {
        bank->sounds = calloc(count, sizeof(*bank->sounds));
        if (!bank->sounds)
        {
            free(bank);
            abort();
        }
    }
    bank->identity = vab.form;
    bank->bank = bank_id;
    bank->count = (uint8)vab.fsize;
    bank->linked = (uint8)(vab.fsize >> 31);
    for (uint32 idx = 0; idx < count; ++idx)
    {
        SOUND_ENTRY_FILE file_sound;
        memcpy(&file_sound, header->data + sounds_offset + idx * sizeof(file_sound), sizeof(file_sound));
        SOUND_ENTRY *sound = bank->sounds + idx;
        sound->flags = file_sound.flags;
        sound->bank = file_sound.bank;
        sound->sequence_or_default_note = file_sound.sequence_or_default_note;
        sound->track = file_sound.track;
        sound->program_or_count = file_sound.program_or_count;
        sound->first_tone = file_sound.first_tone;
        sound->note = file_sound.note;
        sound->fine = file_sound.fine;
        sound->volume = file_sound.volume;
        sound->pan = file_sound.pan;
        sound->default_volume = file_sound.default_volume;
        sound->default_pan = file_sound.default_pan;
        sound->voice_count = file_sound.voice_count;
        sound->original_note = file_sound.original_note;
        sound->bus = file_sound.bus;
        sound->reference_or_voices = file_sound.reference_or_voices;
        uint32 kind = sound->flags & 31;
        if ((kind == 0 || kind == 1 || kind == 14) && 32 + (sound->program_or_count + 1) * 16u > sounds_offset)
        {
            sound_bank_free_object(bank);
            return NULL;
        }
        if (kind - 7 >= 2 && kind - 9 >= 2)
        {
            sound->bank = (uint8)bank_id;
            if (kind != 2)
                sound->sequence_or_default_note = sound->note;
        }
    }
    uint8 *sdk_bytes = malloc(header->size);
    if (!sdk_bytes)
    {
        sound_bank_free_object(bank);
        abort();
    }
    memcpy(sdk_bytes, header->data, header->size);
    /* game controls occupy unused VAB program bytes, not additional SDK programs */
    if (count)
        memset(sdk_bytes + sounds_offset, 0, count * sizeof(SOUND_ENTRY_FILE));
    VabHdr *sdk_vab = (VabHdr *)sdk_bytes;
    sdk_vab->form = 0x56414270;
    sdk_vab->ver = 7;
    sint16 opened = spu_vab_open_head_sticky(sdk_bytes, header->size, (sint16)bank_id, sound_bank_spu_addresses[bank_id]);
    free(sdk_bytes);
    if (opened == -1)
    {
        sound_bank_free_object(bank);
        return NULL;
    }
    bank->bank = opened;
    sint16 transferred;
    if (bytes)
        transferred = (sint16)spu_vab_trans_body_partly_native(samples->data, bytes, opened);
    else
    {
        SpuVabNativeView view;
        if (!spu_vab_native_view(opened, &view))
            abort();
        if (((view.body_bytes > 0x7EFF0 ? 0x7EFF0 : view.body_bytes) + 63 & ~63u) <= samples->capacity)
            transferred = spu_vab_trans_body_with_dma_tail(samples->data, samples->size, samples->capacity, opened);
        else
            transferred = spu_vab_trans_body_native(samples->data, samples->size, opened);
    }
    if (transferred == -1)
    {
        if (spu_vab_close_sticky(opened) == 0xFFFFFFFF)
            abort();
        sound_bank_free_object(bank);
        sound_bank_pending_number = -1;
        sound_bank_pending = NULL;
        return NULL;
    }
    sound_bank_pending = bank;
    sound_bank_pending_number = bank->bank;
    if (bytes && transferred < 0)
        return NULL;
    return bank;
}

static uint32 sound_bank_close_stopped(SOUND_BANK *bank)
{
    sint32 bank_id = bank->bank;
    XASSERT(bank_id >= 0 && bank_id < 16);
    if (bank_id < 0 || bank_id >= 16)
        abort();
    sound_events_cancel_bank(bank);
    if (sound_music.bank == bank)
    {
        sound_music.sounds = NULL;
        sound_music.bank = NULL;
    }
    if (sound_bank_pending == bank)
    {
        sound_bank_pending_number = -1;
        sound_bank_pending = NULL;
    }
    if (spu_vab_close_sticky((sint16)bank_id) == 0xFFFFFFFF)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: native VAB owner could not close bank %d\n", bank_id));
        abort();
    }
    uint32 bank_offset = (uint32)bank->bank << 2;
    sound_banks[bank->bank] = NULL;
    for (uint32 channel = 0; channel < 6; ++channel)
    {
        if (sound_channels[channel] == bank)
            sound_channels[channel] = NULL;
    }
    sound_bank_free_object(bank);
    return bank_offset;
}

static SOUND_BANK *SoundRegisterVABContinue(SOUND_BANK *bank, const GAME_FILE_BUFFER *samples, uint32 bytes)
{
    FUNCTION_MARKER(0x800BED24, "SCUS_942.40");
    if (!bank || !samples || !samples->data || samples->size > samples->capacity || bytes > samples->size)
        return NULL;
    sint32 bank_id = bank->bank;
    if (bank_id < 0 || bank_id >= 16 || sound_banks[bank_id] != bank && sound_bank_pending != bank || sound_bank_pending && sound_bank_pending != bank)
        return NULL;
    sint16 transferred = (sint16)spu_vab_trans_body_partly_native(samples->data, bytes, (sint16)bank_id);
    if (transferred == -1)
    {
        if (sound_banks[bank_id] != bank)
            sound_bank_close_stopped(bank);
        else
        {
            sound_bank_pending_number = -1;
            sound_bank_pending = NULL;
        }
        return NULL;
    }
    sound_bank_pending = bank;
    sound_bank_pending_number = bank_id;
    if (transferred != bank_id)
        return NULL;
    return bank;
}

sint32 SoundRegisterVABComplete(void)
{
    FUNCTION_MARKER(0x800BF02C, "SCUS_942.40");
    sint16 status = (sint16)psyq_SsVabTransCompleted(0);
    if (status)
    {
        uint32 bank_id = sound_bank_pending_number;
        if (bank_id != 0xFFFFFFFF)
        {
            sound_bank_pending_number = 0xFFFFFFFF;
            SOUND_BANK *bank = sound_bank_pending;
            sound_banks[bank_id] = bank;
            sound_bank_pending = NULL;
        }
    }
    return status;
}

uint32 ReleaseOneSoundBlock(SOUND_BANK *bank)
{
    FUNCTION_MARKER(0x800BF9E4, "SCUS_942.40");
    if (!bank)
        return 0;
    StopAllSoundsInBlock(bank);
    return sound_bank_close_stopped(bank);
}

void ReleaseAllSoundBlocks(void)
{
    FUNCTION_MARKER(0x800BF814, "SCUS_942.40");
    if (sound_music.sounds)
        StopMusicUnderscore();
    for (uint32 idx = 0; idx < 16; ++idx)
    {
        SOUND_BANK *bank = sound_banks[idx];
        if (bank)
            StopAllSoundsInBlock(bank);
    }
    midi_resources_release_all();
    spu_sequence_guest_all_key_off();
    for (uint32 idx = 0; idx < 16; ++idx)
    {
        SOUND_BANK **slot = &sound_banks[idx];
        SOUND_BANK *bank = (*slot);
        if (bank)
        {
            sound_bank_close_stopped(bank);
        }
    }
    if (sound_bank_pending && sound_bank_pending_number != -1)
        sound_bank_close_stopped(sound_bank_pending);
    SsEnd();
    sequence_start();
}

void SysInitSound(const char *filename, sint32 unused_mode)
{
    FUNCTION_MARKER(0x8006B2D4, "SCUS_942.40");
    char header_name[32];
    HOG_ARCHIVE *bundle;
    uint32 idx, spins = 0, prev_spins, channel = 0;
    if (!filename)
        return;
    for (;;)
    {
        while (hog_open(filename, &bundle) != 0)
        {
        }
        if (!bundle->data || bundle->size < sizeof(HOG_HEADER) || bundle->size > bundle->capacity)
            abort();
        const HOG_HEADER *bodies_header = (const HOG_HEADER *)bundle->data;
        if (bodies_header->tag > bundle->size / 4)
            abort();
        uint32 headers_offset = bodies_header->tag * 4;
        if (bundle->size - headers_offset < sizeof(HOG_HEADER))
            abort();
        uint8 *headers_data = bundle->data + headers_offset;
        const HOG_HEADER *headers_header = (const HOG_HEADER *)headers_data;
        if (headers_header->tag > (bundle->size - headers_offset) / 4)
            abort();
        uint32 sequence_offset = headers_header->tag * 4;
        if (sequence_offset && sequence_offset < sizeof(HOG_HEADER))
            abort();
        sound_headers = (HOG_ARCHIVE){headers_data, sequence_offset ? sequence_offset : bundle->size - headers_offset, bundle->capacity - headers_offset};
        HOG_ARCHIVE bodies = {bundle->data, headers_offset, bundle->capacity};
        GAME_FILE_BUFFER level_sequence = {0};
        if (sequence_offset)
            level_sequence = (GAME_FILE_BUFFER){headers_data + sequence_offset, bundle->size - headers_offset - sequence_offset, bundle->capacity - headers_offset - sequence_offset};
        for (idx = 0; idx < 4; ++idx)
        {
            sound_channels[3 - idx] = NULL;
        }
        sint32 bank_count = hog_count(&bodies);
        if (bank_count >= 10)
            EGSDebugAssert(1, NULL, diagnostic_file_sound, 449);
        spins = 0;
        for (idx = 0; (sint32)idx < bank_count; ++idx)
        {
            GAME_FILE_BUFFER samples, header;
            char *sample_name;
            if (hog_entry_buffer(&bodies, (sint32)idx, &samples) != 0 || hog_name(&bodies, (sint32)idx, &sample_name) != 0)
            {
                DEBUG_OUTPUT(fprintf(stderr, "invalid required sound bundle entry: %u\n", idx));
                abort();
            }
            uint32 len = 0;
            while (len < sizeof(header_name) && sample_name[len])
            {
                ++len;
            }
            if (!len || len == sizeof(header_name))
            {
                DEBUG_OUTPUT(fprintf(stderr, "invalid required sound asset name\n"));
                abort();
            }
            memcpy(header_name, sample_name, len + 1);
            header_name[len - 1] = 'H';
            if (hog_find_entry_buffer(&sound_headers, header_name, &header) != 0)
            {
                DEBUG_OUTPUT(fprintf(stderr, "required sound header could not be found: %s\n", header_name));
                abort();
            }
            if (strcmp(sample_name, "PL.VB") == 0)
                channel = 1;
            else if (strcmp(sample_name, "AM.VB") == 0)
                channel = 0;
            else if (strcmp(sample_name, "RC.VB") == 0)
                channel = 2;
            else if (strcmp(sample_name, "MUSIC.VB") == 0)
                channel = 3;
            /* rounded SPU DMA may borrow the following bytes in the containing file */
            samples.capacity = bundle->capacity - ((uint32)(samples.data - bundle->data));
            sound_channels[channel] = SoundRegisterVAB(&header, &samples);
            if (!sound_channels[channel])
            {
                DEBUG_OUTPUT(fprintf(stderr, "required native sound bank could not be registered: %s\n", header_name));
                abort();
            }
            spins = 0;
            for (;;)
            {
                if ((uint16)SoundRegisterVABComplete() != 0)
                    break;
                prev_spins = spins++;
                if (prev_spins >= 25000)
                    break;
            }
            if (spins >= 25000)
                break;
        }
        if (spins >= 25000)
            continue;
        memory_rewind(headers_data);
        sound_common_midi.file = (GAME_FILE_BUFFER){0};
        if (hog_find_entry_buffer(&sound_headers, "MI.MMD", &sound_common_midi.file) == 0)
            SoundRegisterMIDI(&sound_common_midi);
        sound_level_midi.file = level_sequence;
        if (sound_level_midi.file.data)
            SoundRegisterMIDI(&sound_level_midi);
        break;
    }
    SetupAllLoaded(3, 5);
    ReverbOn();
    sound_banks_loaded = 1;
    sound_excitement.shooting = 0;
    sound_excitement.bias = 0;
    object_sound_tracking.count = 0;
    sound_excitement.start_tick = 0;
    sound_excitement.interval = 0xFFFFFFFF;
    for (idx = 0; idx < OBJECT_SOUND_FOLLOW_COUNT; ++idx)
    {
        object_sound_tracking.sounds[idx].channel = -1;
        object_sound_tracking.sounds[idx].sound = -1;
        object_sound_tracking.sounds[idx].actor = NULL;
    }
    SoundSetupFootsteps();
    SetMasterVolume(AUDIO_BUS_EFFECTS, (sint8)audio_mix.user_volume[AUDIO_BUS_EFFECTS]);
    SetMasterVolume(AUDIO_BUS_MUSIC, (sint8)audio_mix.user_volume[AUDIO_BUS_MUSIC]);
    SetMasterVolume(AUDIO_BUS_VOICE, (sint8)audio_mix.user_volume[AUDIO_BUS_VOICE]);
    SetStereoMode(audio_mix.user_stereo);
    SysSetMusicExciteLevel(1);
    voice_reset();
}

static intptr bank_stop(SOUND_BANK *bank, intptr empty_result)
{
    uint8 count = bank->count;
    for (sint32 idx = 0; idx < count; ++idx)
    {
        StopSound(bank, idx);
    }
    return count ? 0 : empty_result;
}

void StopAllSoundsInBlock(SOUND_BANK *bank)
{
    FUNCTION_MARKER(0x800C2AA8, "SCUS_942.40");
    bank_stop(bank, 0);
}

void AdjustRunningMusicVol(void)
{
    FUNCTION_MARKER(0x800C0D4C, "SCUS_942.40");
    SOUND_ENTRY *sounds = sound_music.sounds;
    if (!sounds)
        return;
    SOUND_ENTRY *sound = sounds + sound_music.idx;
    SetMIDIVolPan(sound->volume, ((sint16)sound->pan));
    sound = sound_music.sounds + sound_music.idx;
    sint16 left, right;
    GetVolumesFromPan(sound->volume, ((sint16)sound->pan), &left, &right, sound->bus);
    sint32 midi_idx = FindMIDIByID((sound_music.sounds + sound_music.idx)->sequence_or_default_note);
    if (midi_idx != -1)
    {
        MIDI_RESOURCE **slot = &midi_resources[midi_idx];
        sint32 track_count = (*slot)->track_count;
        for (sint32 track = 0; track < track_count; ++track)
        {
            _SsSndSetVol((sound_music.sounds + sound_music.idx)->sequence_or_default_note, track, left, right);
            track_count = (*slot)->track_count;
        }
    }
    PauseMusicUnderscore(!left && !right);
}

sint32 channel_play(sint32 channel, uint32 idx, uint32 volume, uint32 pan)
{
    FUNCTION_MARKER(0x8006C0E8, "SCUS_942.40");
    return PlaySoundVolPan(sound_channels[channel], (sint16)idx, (uint32)(sint32)(sint16)volume, (uint32)(sint32)(sint16)pan);
}

sint32 PlaySoundVolPan(SOUND_BANK *bank, sint16 idx, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800BFC68, "SCUS_942.40");
    SOUND_ENTRY *sounds = bank->sounds;
    if (idx == -1)
        return -1;
    if (bank->count - 1 < idx)
        return -1;
    if (!sound_banks[((uint32)bank->bank)])
        return -1;
    SOUND_ENTRY *sound = sounds + idx;
    if (!sound_banks[sound->bank])
        return -1;
    if ((sound->flags & 31) == 11)
    {
        sint32 child_idx = 0;
        while (child_idx < sound->program_or_count)
        {
            SOUND_ENTRY *prev_sound = sounds + (idx + child_idx);
            if ((sint8)(prev_sound + 1)->voice_count == -1)
                return PlaySoundVolPan(bank, (sint16)(idx + child_idx + 1), volume, pan);
            if (((prev_sound + 1)->flags & 31) == 14)
            {
                sint16 voice = GetVoiceFromField((sint32)sound->reference_or_voices, child_idx);
                if ((sint16)SsVoiceCheck(voice, (uint32)sound->bank << 8 | (uint32)sound->program_or_count, sound->note))
                    return PlaySoundVolPan(bank, (sint16)(idx + child_idx + 1), volume, pan);
            }
            ++child_idx;
        }
        return -1;
    }
    if (volume != -2)
        sound->volume = (uint8)(volume == -1 ? sound->default_volume : volume);
    if (pan != -2)
        sound->pan = (uint16)(pan == -1 ? sound->default_pan : pan);
    if (audio_reverb.pending)
        ReverbOn();
    uint32 kind = sound->flags & 31;
    if (kind >= 7 && kind <= 10)
        return -1;
    if (kind != 0 && kind != 1 && kind != 2 && kind != 14)
        return idx;
    if (kind == 1)
    {
        audio_mix.loops_paused = 0;
        if ((sint8)sound->voice_count != -1)
            return -1;
    }
    if (kind == 2 && sound->sequence_or_default_note == 99)
        return -1;
    sint16 left, right;
    GetVolumesFromPan(sound->volume, ((sint16)sound->pan), &left, &right, sound->bus);
    if (kind != 1 && !left && !right)
        return kind == 2 ? -1 : idx;
    if (kind == 2)
    {
        StopSound(bank, idx);
        sint16 track = (sint8)sound->track;
        uint32 sequence = sound->sequence_or_default_note;
        if (track == -1)
        {
            _SsSndSetVol((sint16)sequence, 0, left, right);
            Snd_SetPlayMode(sound->sequence_or_default_note, 0, (sint8)1, (sint8)(sint16)(sint16)sound->program_or_count);
        }
        else
        {
            _SsSndSetVol(sequence, track, left, right);
            SsSepPlay(sound->sequence_or_default_note, (sint16)((sint8)sound->track), 1, sound->program_or_count);
        }
        return idx;
    }
    if (kind == 14)
    {
        sint32 voice_count = (sint8)sound->voice_count;
        sint32 voice_ordinal = 0;
        while (voice_ordinal < voice_count)
        {
            sint16 voice = GetVoiceFromField((sint32)sound->reference_or_voices, voice_ordinal);
            uint32 note = sound->note;
            uint32 bank_id = sound->bank;
            uint32 program = sound->program_or_count;
            if (!(sint16)SsVoiceCheck(voice, bank_id << 8 | program, note))
            {
                voice = GetVoiceFromField((sint32)sound->reference_or_voices, voice_ordinal);
                bank_id = sound->bank;
                program = sound->program_or_count;
                note = sound->note;
                ((uint32)spu_voice_set_adsr_guest(voice, (sint16)bank_id, (sint16)program, (sint16)note, ((sint16)0), ((sint16)0)));
                voice = GetVoiceFromField((sint32)sound->reference_or_voices, voice_ordinal);
                ((uint32)spu_voice_key_off_guest(voice, 0));
            }
            ++voice_ordinal;
            voice_count = (sint8)sound->voice_count;
        }
    }
    xport_bios_enter_critical();
    uint32 bank_id = sound->bank;
    uint32 program = sound->program_or_count;
    uint32 note = sound->note;
    uint32 fine = sound->fine;
    uint32 mask = spu_voice_key_on_guest(bank_id << 8 | program, note << 8 | fine, (uint16)(kind == 1 ? 1 : (uint16)left), (uint16)(kind == 1 ? 1 : (uint16)right));
    if (kind != 0)
        sound->reference_or_voices = mask;
    xport_bios_exit_critical();
    if (kind == 0)
        return idx;
    if (kind == 1)
        note = sound->note;
    sound->voice_count = (uint8)0;
    if (kind == 1)
        sound->original_note = (uint8)note;
    mask = sound->reference_or_voices;
    for (uint32 bit = 0; bit < 24; ++bit)
    {
        if (mask >> bit & 1)
            sound->voice_count = (uint8)(sound->voice_count + 1);
    }
    if (!(sint8)sound->voice_count)
        sound->voice_count = (uint8)0xFF;
    if (kind == 1)
        SetLoopingVolume(sound, left, right);
    return idx;
}

sint32 GetSoundNote(SOUND_BANK *bank, sint16 idx, sint16 selector)
{
    FUNCTION_MARKER(0x800C277C, "SCUS_942.40");
    if (idx == -1)
        return -1;
    if (bank->count - 1 < idx)
        return 0;
    SOUND_ENTRY *sounds = bank->sounds;
    if (((sounds + idx)->flags & 31) == 11)
    {
        ++idx;
        selector = -1;
    }
    if (selector == -2)
        return (sounds + idx)->note;
    if (selector == -1)
        return (sounds + idx)->sequence_or_default_note;
    return 0;
}

sint32 SetLoopingVolume(SOUND_ENTRY *sound, sint16 left, sint16 right)
{
    FUNCTION_MARKER(0x800C30EC, "SCUS_942.40");
    sint8 voice_count = (sint8)sound->voice_count;
    if (voice_count <= 0)
        return voice_count;
    for (sint32 ordinal = 0; ordinal < voice_count; ++ordinal)
    {
        sint32 voice = GetVoiceFromField((sint32)sound->reference_or_voices, ordinal);
        sint16 tone_left, tone_right;
        GetVoiceVolume(sound_banks[sound->bank], sound->program_or_count, sound->first_tone + ordinal, left, right, &tone_left, &tone_right);
        SsUtSetDetVVol((uint16)voice, tone_left, tone_right);
        voice_count = (sint8)sound->voice_count;
    }
    return 0;
}

sint32 GetSoundVol(SOUND_BANK *bank, sint16 idx, sint16 selector)
{
    FUNCTION_MARKER(0x800C19D0, "SCUS_942.40");
    if (idx == -1)
        return -1;
    if (bank->count - 1 < idx)
        return 0;
    SOUND_ENTRY *sounds = bank->sounds;
    if (((sounds + idx)->flags & 31) == 11)
    {
        ++idx;
        selector = -1;
    }
    if (selector == -2)
        return (sounds + idx)->volume;
    if (selector == -1)
        return (sounds + idx)->default_volume;
    return 0;
}

static sint32 pitch_divide(sint32 numerator, sint32 denominator, uint32 site)
{
    if (!denominator)
        arithmetic_fault(0x800C2234, site);
    if (denominator == -1 && (uint32)numerator == 0x80000000)
        arithmetic_fault(0x800C2234, site + 24);
    return numerator / denominator;
}

static void pitch(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode, intptr *raw_result)
{
    if (idx == -1)
        return;
    if (bank->count - 1 < idx)
    {
        if (raw_result)
            *raw_result = 2 * idx;
        return;
    }
    SOUND_ENTRY *sounds = bank->sounds;
    SOUND_ENTRY *sound = sounds + idx;
    uint16 kind = sound->flags & 31;
    if (kind == 11)
    {
        for (sint32 ordinal = 0; ordinal < sound->program_or_count; ++ordinal)
        {
            if ((sint8)((sounds + (idx + ordinal)) + 1)->voice_count == -1)
                SetSoundNote(bank, (sint16)(idx + ordinal + 1), target, 0, 2);
        }
        if (raw_result)
            *raw_result = 0;
        return;
    }
    if (target == -1)
        target = sound->sequence_or_default_note;
    if (target >= 128)
        target = 127;
    if (kind == 0 || kind == 14)
    {
        sound->note = (uint8)target;
        if (raw_result)
            *raw_result = (intptr)sound;
        return;
    }
    if (kind != 1)
    {
        if (raw_result)
            *raw_result = 14;
        return;
    }
    if ((sint8)sound->voice_count == -1)
    {
        sound->note = (uint8)target;
        if (raw_result)
            *raw_result = -1;
        return;
    }
    SOUND_EVENT *task = FindSoundEvent(0, bank, idx);
    if (!duration)
    {
        RemoveSoundEvent(task);
        sint8 voice_count = (sint8)sound->voice_count;
        sound->note = (uint8)target;
        for (sint32 ordinal = 0; ordinal < voice_count; ++ordinal)
        {
            sint32 voice = GetVoiceFromField((sint32)sound->reference_or_voices, ordinal);
            spu_sequence_vm_voice_set_pitch((uint16)(sint16)voice, sound->bank, sound->program_or_count, sound->original_note, sound->note, sound->fine);
            voice_count = (sint8)sound->voice_count;
        }
        if (raw_result)
            *raw_result = 0;
        return;
    }
    sint32 target_pitch = target * 127;
    sint32 delta = target_pitch - (sound->note * 127 + sound->fine);
    if (!delta)
    {
        RemoveSoundEvent(task);
        return;
    }
    if (retarget_mode == 3 && task)
    {
        sint32 target_delta = target_pitch - ((sint8)(task->target >> 8) * 127 + (task->target & 255));
        if (!target_delta)
            duration = 1;
        else
        {
            sint32 scaled_duration = pitch_divide(((sint32)((uint32)delta * (uint32)(sint32)duration)), target_delta, 0x800C2504);
            duration = (sint16)(scaled_duration < 0 ? 0 - (uint32)scaled_duration : (uint32)scaled_duration);
            if (duration <= 0)
                duration = 1;
        }
    }
    if (!task)
    {
        task = NewSoundEvent(0, bank, idx);
        if (!task)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: sound event pool exhausted in sound_pitch_values\n"));
            XASSERT(task != 0u);
            abort();
        }
    }
    if ((delta < 0 ? -delta : delta) < duration)
    {
        sint32 interval = duration / delta;
        if (interval < 0)
            interval = -interval;
        task->interval = (uint16)interval;
        task->interval_mode = (uint16)1;
        task->ticks = task->interval;
        task->step = (uint16)(target < (sounds + idx)->note ? -1 : 1);
    }
    else
    {
        task->interval_mode = (uint16)0;
        task->step = (uint16)(delta / duration);
    }
    task->target = (uint16)((sounds + idx)->fine | (uint32)target << 8);
}

void SetSoundNote(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode)
{
    FUNCTION_MARKER(0x800C2234, "SCUS_942.40");
    pitch(bank, idx, target, duration, retarget_mode, NULL);
}

intptr sound_restore(SOUND_BANK *bank, sint16 idx, intptr previous_result)
{
    pitch(bank, idx, -1, 0, 0, &previous_result);
    return previous_result;
}

static sint32 pan_divide(sint32 numerator, sint32 denominator, uint32 site)
{
    if (!denominator)
        arithmetic_fault(0x800C1CE0, site);
    if (denominator == -1 && (uint32)numerator == 0x80000000)
        arithmetic_fault(0x800C1CE0, site + 24);
    return numerator / denominator;
}

void SetSoundPan(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 dir, sint16 steps)
{
    FUNCTION_MARKER(0x800C1CE0, "SCUS_942.40");
    if (idx == -1 || bank->count - 1 < idx)
        return;
    SOUND_ENTRY *sounds = bank->sounds;
    SOUND_ENTRY *sound = sounds + idx;
    if (target == -1)
        target = sound->default_pan;
    uint16 kind = sound->flags & 31;
    if (kind == 11)
    {
        for (sint32 ordinal = 0; ordinal < sound->program_or_count; ++ordinal)
        {
            if ((sint8)((sounds + (idx + ordinal)) + 1)->voice_count == -1)
                SetSoundPan(bank, (sint16)(idx + ordinal + 1), target, 1, 0);
        }
        return;
    }
    if (kind == 0 || kind == 14)
    {
        sound->pan = target;
        return;
    }
    sint32 delta;
    SOUND_EVENT *task;
    if (kind == 1)
    {
        if ((sint8)sound->voice_count == -1)
        {
            sound->pan = target;
            return;
        }
        if (!steps)
        {
            sound->pan = target;
            sint16 left, right;
            GetVolumesFromPan(sound->volume, target, &left, &right, sound->bus);
            sint8 voice_count = (sint8)sound->voice_count;
            for (sint32 ordinal = 0; ordinal < voice_count; ++ordinal)
            {
                sint32 voice = GetVoiceFromField((sint32)sound->reference_or_voices, ordinal);
                sint16 tone_left, tone_right;
                GetVoiceVolume(sound_banks[sound->bank], sound->program_or_count, ordinal, left, right, &tone_left, &tone_right);
                SsUtSetDetVVol((uint16)voice, tone_left, tone_right);
                voice_count = (sint8)sound->voice_count;
            }
            return;
        }
        delta = GetPanChange(dir, ((sint16)sound->pan), target);
        if (!delta)
            return;
        task = NewSoundEvent(3, bank, idx);
        if (!task)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: sound event pool exhausted in SetSoundPan\n"));
            XASSERT(task != 0u);
            abort();
        }
        if ((delta < 0 ? -delta : delta) < steps)
        {
            sint32 interval = steps / delta;
            task->step = dir;
            if (interval < 0)
                interval = -interval;
            task->interval = (uint16)interval;
            task->interval_mode = (uint16)1;
            task->ticks = task->interval;
        }
        else
        {
            task->interval_mode = (uint16)0;
            task->step = (uint16)(delta / steps);
        }
    }
    else
    {
        if (kind != 2 || sound->sequence_or_default_note == 99)
            return;
        sint16 cur_pan = (sint16)sound->pan;
        if (target == cur_pan)
            return;
        delta = GetPanChange(dir, cur_pan, target);
        task = NewSoundEvent(2, bank, idx);
        if (!task)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: sound event pool exhausted in SetSoundPan\n"));
            XASSERT(task != 0u);
            abort();
        }
        if ((delta < 0 ? -delta : delta) < steps)
        {
            sint32 interval = pan_divide(steps, delta, 0x800C2088);
            task->step = dir;
            if (interval < 0)
                interval = -interval;
            task->interval = (uint16)interval;
            task->interval_mode = (uint16)1;
            task->ticks = task->interval;
        }
        else if (steps)
        {
            task->interval_mode = (uint16)0;
            task->step = (uint16)(delta / steps);
        }
    }
    task->target = target;
    task->pan_error = (uint16)-delta;
}

static void SetSoundPanByID(sint32 id, sint16 idx, sint16 target, sint16 dir, sint16 steps)
{
    FUNCTION_MARKER(0x800C214C, "SCUS_942.40");
    SOUND_BANK *bank = FindSoundBlockByID(id);
    if (bank)
        SetSoundPan(bank, idx, target, dir, steps);
}

static void SetSoundPanByNum(uint32 bank_id, sint16 idx, sint16 target, sint16 dir, sint16 steps)
{
    FUNCTION_MARKER(0x800C21C8, "SCUS_942.40");
    if (bank_id >= 16)
        return;
    SOUND_BANK **slot = &sound_banks[bank_id];
    SOUND_BANK *bank = (*slot);
    if (bank)
        SetSoundPan((*slot), idx, target, dir, steps);
}

static void SetSoundNoteByID(sint32 id, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode)
{
    FUNCTION_MARKER(0x800C2694, "SCUS_942.40");
    SOUND_BANK *bank = FindSoundBlockByID(id);
    if (bank)
        SetSoundNote(bank, idx, target, duration, retarget_mode);
}

static void SetSoundNoteByNum(uint32 bank_id, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode)
{
    FUNCTION_MARKER(0x800C2710, "SCUS_942.40");
    if (bank_id >= 16)
        return;
    SOUND_BANK **slot = &sound_banks[bank_id];
    SOUND_BANK *bank = (*slot);
    if (bank)
        SetSoundNote((*slot), idx, target, duration, retarget_mode);
}

sint32 music_clear(sint32 initial_result)
{
    SOUND_ENTRY *sounds, *sound;
    sint32 result = initial_result;
    MIDI_RESOURCE **midi_slot;
    sint32 track = 0, count;
    sounds = sound_music.sounds;
    if (!sounds)
        return result;
    sound = sounds + (uint32)(sint32)sound_music.idx;
    if ((sint8)sound->track == -1)
        return -1;
    midi_slot = midi_resource_slot(sound->sequence_or_default_note);
    count = (*midi_slot)->track_count;
    result = count;
    if (count > 0)
    {
        do
        {
            SsSepStop((sound_music.sounds + (uint32)(sint32)sound_music.idx)->sequence_or_default_note, (sint16)track);
            count = (*midi_slot)->track_count;
            ++track;
            result = track < count;
        } while (result);
    }
    sound_music.sounds = NULL;
    return result;
}

void SysInitMenuSoundBank(void)
{
    GAME_FILE_BUFFER header = {0}, samples = {0};
    void *allocation_state;
    FUNCTION_MARKER(0x8006B618, "SCUS_942.40");
    if (!SysLoadData("\\COMMON\\INGAME.XH;1", &menu_xa_resource.file, 0))
    {
        DEBUG_OUTPUT(fputs("required sound asset could not be loaded: COMMON/INGAME.XH\n", stderr));
        abort();
    }
    menu_xa = SoundRegisterXA(&menu_xa_resource);
    if (!SysLoadData("\\COMMON\\BEEPSX.VH;1", &header, 0))
    {
        DEBUG_OUTPUT(fputs("required sound asset could not be loaded: COMMON/BEEPSX.VH\n", stderr));
        abort();
    }
    allocation_state = memory_get_heap();
    if (!SysLoadData("\\COMMON\\BEEPSX.VB;1", &samples, 0))
    {
        DEBUG_OUTPUT(fputs("required sound asset could not be loaded: COMMON/BEEPSX.VB\n", stderr));
        abort();
    }
    if (samples.data && header.data)
    {
        sound_channels[5] = SoundRegisterVAB(&header, &samples);
        if (!sound_channels[5])
            abort();
        while ((uint16)SoundRegisterVABComplete() == 0)
        {
        }
    }
    SetupAllLoaded(3, 5);
    memory_set_heap(allocation_state);
}

static sint32 PlaySoundVolPanByID(sint32 id, sint16 idx, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C03CC, "SCUS_942.40");
    SOUND_BANK *bank = FindSoundBlockByID(id);
    if (!bank)
        return -1;
    return PlaySoundVolPan(bank, idx, volume, pan);
}

static sint32 PlaySoundVolPanByNum(uint32 bank_id, sint16 idx, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C0440, "SCUS_942.40");
    if (bank_id >= 16)
        return -1;
    SOUND_BANK *bank = sound_banks[bank_id];
    if (!bank)
        return -1;
    return PlaySoundVolPan(bank, idx, volume, pan);
}

sint32 PlayMusicUnderscoreVolPan(SOUND_BANK *bank, sint16 idx, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C087C, "SCUS_942.40");
    if (sound_music.sounds)
        StopMusicUnderscore();
    SOUND_ENTRY *sounds = bank->sounds;
    SOUND_ENTRY *sound = sounds + idx;
    if (volume != -2)
    {
        if (volume == -1)
            sound->volume = sound->default_volume;
        else
            sound->volume = (uint8)volume;
    }
    if (pan != -2)
    {
        if (pan == -1)
            sound->pan = sound->default_pan;
        else
            sound->pan = pan;
    }
    ResetMIDICallback();
    SetMIDIVolPan(sound->volume, ((sint16)sound->pan));
    sound_music.sounds = sounds;
    sound_music.bank = bank;
    sound_music.idx = idx;
    sound_music.paused = 0;
    sound_music.paused_track_count = 0;
    if (PlaySoundVolPan(bank, idx, sound->volume, ((sint16)sound->pan)) == -1)
        sound_music.paused = 1;
    return 1;
}

static sint32 PlayMusicUnderscoreVolPanByID(sint32 id, sint16 idx, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C0A14, "SCUS_942.40");
    SOUND_BANK *bank = FindSoundBlockByID(id);
    if (!bank)
        return 0;
    return PlayMusicUnderscoreVolPan(bank, idx, volume, pan);
}

void StopMusicUnderscore(void)
{
    FUNCTION_MARKER(0x800C0C74, "SCUS_942.40");
    SOUND_ENTRY *sounds = sound_music.sounds;
    if (!sounds)
        return;
    SOUND_ENTRY *sound = sounds + sound_music.idx;
    if ((sint8)sound->track == -1)
        return;
    uint8 sequence = sound->sequence_or_default_note;
    MIDI_RESOURCE **slot = midi_resource_slot(sequence);
    sint32 count = (*slot)->track_count;
    for (sint32 track = 0; track < count; ++track)
    {
        SsSepStop((sound_music.sounds + sound_music.idx)->sequence_or_default_note, track);
        count = (*slot)->track_count;
    }
    sound_music.sounds = NULL;
}

static void SetMusicUnderscoreVol(SOUND_BANK *bank, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode)
{
    FUNCTION_MARKER(0x800C0EB0, "SCUS_942.40");
    if (idx == -1 || !bank)
        return;
    SOUND_ENTRY *sounds = bank->sounds;
    SOUND_ENTRY *sound = sounds + idx;
    if (target == -1)
        target = sound->default_volume;
    sint32 stop = target == -3;
    if (stop)
        target = 0;
    if (!sound_music.sounds)
    {
        sound->volume = (uint8)target;
        return;
    }
    if (!duration)
    {
        RemoveSoundEvent(FindSoundEvent(10, bank, idx));
        sound->volume = (uint8)target;
        AdjustRunningMusicVol();
        if (stop)
            StopMusicUnderscore();
        return;
    }
    sint16 delta = (sint16)(target - sound->volume);
    if (!delta)
        return;
    SOUND_EVENT *task = FindSoundEvent(10, bank, idx);
    if (retarget_mode == 3 && task)
    {
        sint16 target_delta = (sint16)(target - task->target);
        if (!target_delta)
        {
            sound->volume = (uint8)target;
            AdjustRunningMusicVol();
            if (stop)
                StopMusicUnderscore();
            RemoveSoundEvent(task);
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
        task = NewSoundEvent(10, bank, idx);
        if (!task)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: sound event pool exhausted in SetMusicUnderscoreVol\n"));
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
}

static void SetSoundVolByID(sint32 id, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode)
{
    FUNCTION_MARKER(0x800C18E8, "SCUS_942.40");
    SOUND_BANK *bank = FindSoundBlockByID(id);
    if (bank)
        SetSoundVol(bank, idx, target, duration, retarget_mode);
}

static void SetSoundVolByNum(uint32 bank_id, sint16 idx, sint16 target, sint16 duration, sint16 retarget_mode)
{
    FUNCTION_MARKER(0x800C1964, "SCUS_942.40");
    if (bank_id >= 16)
        return;
    SOUND_BANK **slot = &sound_banks[bank_id];
    SOUND_BANK *bank = (*slot);
    if (bank)
        SetSoundVol((*slot), idx, target, duration, retarget_mode);
}

static sint32 GetSoundVolByID(sint32 id, sint16 idx, sint16 selector)
{
    FUNCTION_MARKER(0x800C1A98, "SCUS_942.40");
    SOUND_BANK *bank = FindSoundBlockByID(id);
    if (!bank)
        return 0;
    return GetSoundVol(bank, idx, selector);
}

static sint32 GetSoundVolByNum(uint32 bank_id, sint16 idx, sint16 selector)
{
    FUNCTION_MARKER(0x800C1AF8, "SCUS_942.40");
    if (bank_id >= 16)
        return -1;
    SOUND_BANK *bank = sound_banks[bank_id];
    if (!bank)
        return -1;
    return GetSoundVol(bank, idx, selector);
}

static sint32 GetSoundNoteByID(sint32 id, sint16 idx, sint16 selector)
{
    FUNCTION_MARKER(0x800C2844, "SCUS_942.40");
    SOUND_BANK *bank = FindSoundBlockByID(id);
    if (!bank)
        return 0;
    return GetSoundNote(bank, idx, selector);
}

static sint32 GetSoundNoteByNum(uint32 bank_id, sint16 idx, sint16 selector)
{
    FUNCTION_MARKER(0x800C28A4, "SCUS_942.40");
    if (bank_id >= 16)
        return -1;
    SOUND_BANK *bank = sound_banks[bank_id];
    if (!bank)
        return -1;
    return GetSoundNote(bank, idx, selector);
}

void StopSound(SOUND_BANK *bank, sint16 idx)
{
    SOUND_ENTRY *sound;
    uint32 kind, program_key, pitch_key;
    sint32 sequence, track;
    FUNCTION_MARKER(0x800C2900, "SCUS_942.40");
    if (idx == -1)
        return;
    if (bank->count - 1 < idx)
        return;
    sound = (uint32)idx + bank->sounds;
    kind = sound->flags & 31;
    if (kind == 1)
    {
        if (((sint8)sound->voice_count) == -1)
            return;
        program_key = (uint32)sound->bank << 8;
        program_key |= sound->program_or_count;
        pitch_key = (uint32)sound->original_note << 8;
        pitch_key |= sound->fine;
        SsVoKeyOff(program_key, pitch_key);
        sound->voice_count = (uint8)255;
        KillAllEventsForSound(bank, idx);
        return;
    }
    if (!kind)
        return;
    if (kind != 2)
        return;
    sequence = sound->sequence_or_default_note;
    if (sequence == 99)
        return;
    track = (sint8)sound->track;
    if (track == -1)
    {
        (uint32) _SsSndStop((sint16)sequence, 0);
        return;
    }
    SsSepStop(sequence, track);
}

static void StopSoundByID(sint32 id, sint16 idx)
{
    SOUND_BANK *bank;
    FUNCTION_MARKER(0x800C2A28, "SCUS_942.40");
    bank = FindSoundBlockByID(id);
    if (!bank || idx == -1)
        return;
    StopSound(bank, idx);
}

static void StopSoundByNum(uint32 slot, sint16 idx)
{
    uint32 bank_offset;
    SOUND_BANK *bank;
    FUNCTION_MARKER(0x800C2A64, "SCUS_942.40");
    if (slot >= 16)
        return;
    bank_offset = slot * 4;
    bank = sound_banks[slot];
    if (!bank || idx == -1)
        return;
    StopSound(bank, idx);
}

static intptr StopAllSoundsInBlockByID(sint32 id)
{
    FUNCTION_MARKER(0x800C2B18, "SCUS_942.40");
    SOUND_BANK *bank = FindSoundBlockByID(id);
    if (!bank)
        return (intptr)bank;
    return bank_stop(bank, (intptr)bank);
}

static intptr StopAllSoundsInBlockByNum(uint32 slot)
{
    SOUND_BANK *bank;
    FUNCTION_MARKER(0x800C2B48, "SCUS_942.40");
    bank = sound_banks[slot];
    if (!bank)
        return 0;
    return bank_stop(bank, 0);
}

static sint32 GetPanChange(sint16 dir, sint16 cur, sint16 target)
{
    FUNCTION_MARKER(0x800C3754, "SCUS_942.40");
    sint32 delta = target - cur;
    if (dir < 0)
    {
        if (cur < target)
            delta -= 360;
    }
    else if (target < cur)
        delta += 360;
    return (sint16)delta;
}

#include "system.h"

static sint32 advance(sint16 angle, sint16 delta);

static SOUND_EVENT sound_events[8];
static SOUND_EVENT *sound_event_head;

static sint32 FadeDownMovieSound(sint32 duration);

void sound_events_reset_indices(void)
{
    for (uint32 idx = 0; idx < 8; ++idx)
    {
        sound_events[idx].idx = -1;
    }
}

static SOUND_EVENT *GetUnusedEvent(void)
{
    FUNCTION_MARKER(0x800C4910, "SCUS_942.40");
    for (uint32 idx = 0; idx < 8; ++idx)
    {
        SOUND_EVENT *task = &sound_events[idx];
        if (task->idx == -1)
            return task;
    }
    return NULL;
}

SOUND_EVENT *NewSoundEvent(sint16 kind, SOUND_BANK *bank, sint16 idx)
{
    FUNCTION_MARKER(0x800C46F0, "SCUS_942.40");
    SOUND_EVENT *task = sound_event_head;
    if (!task)
    {
        sound_event_head = &sound_events[0];
        sound_events[0].next = NULL;
        sound_events[0].kind = kind;
        sound_events[0].idx = idx;
        sound_events[0].bank = bank;
        return &sound_events[0];
    }
    if (task->idx == idx && task->kind == kind && task->bank == bank)
        return task;
    while (task->next)
    {
        task = task->next;
        if (task && task->idx == idx && task->kind == kind && task->bank == bank)
            return task;
    }
    SOUND_EVENT *allocated = GetUnusedEvent();
    task->next = allocated;
    if (allocated)
    {
        allocated->next = NULL;
        SOUND_EVENT *next = task->next;
        next->kind = kind;
        next = task->next;
        next->idx = idx;
        next = task->next;
        next->bank = bank;
    }
    return task->next;
}

SOUND_EVENT *FindSoundEvent(sint16 kind, SOUND_BANK *bank, sint16 idx)
{
    FUNCTION_MARKER(0x800C484C, "SCUS_942.40");
    SOUND_EVENT *task = sound_event_head;
    if (!task)
        return NULL;
    if (task->idx == idx && task->kind == kind && task->bank == bank)
        return task;
    while (task->next)
    {
        task = task->next;
        if (task && task->idx == idx && task->kind == kind && task->bank == bank)
            return task;
    }
    return NULL;
}

SOUND_EVENT *RemoveSoundEvent(SOUND_EVENT *task)
{
    FUNCTION_MARKER(0x800C4978, "SCUS_942.40");
    if (!task)
        return NULL;
    SOUND_EVENT *prev = sound_event_head;
    if (prev == task)
    {
        SOUND_EVENT *next = task->next;
        task->idx = -1;
        sound_event_head = next;
        return next;
    }
    SOUND_EVENT *next = prev->next;
    while (next != task)
    {
        prev = next;
        next = prev->next;
    }
    next = task->next;
    prev->next = next;
    task->idx = -1;
    return prev->next;
}

void stop_fades(void)
{
    FUNCTION_MARKER(0x800C4AC4, "SCUS_942.40");
    SOUND_EVENT *task = sound_event_head;
    while (task)
    {
        if ((uint16)task->kind == 12 || (uint16)task->kind == 13)
            task = RemoveSoundEvent(task);
        else
            task = task->next;
    }
}

static sint32 DoSoundTick(void)
{
    FUNCTION_MARKER(0x800C3ADC, "SCUS_942.40");
    SOUND_EVENT *task = sound_event_head;
    while (task)
    {
        sint16 interval_mode = (sint16)task->interval_mode;
        if (interval_mode == 1)
        {
            uint16 ticks = task->ticks - 1;
            task->ticks = ticks;
            if ((sint16)ticks != -1)
                goto next_task;
            if ((sint16)task->interval_mode == interval_mode)
                task->ticks = task->interval;
        }
        sint16 kind = task->kind;
        SOUND_BANK *bank = task->bank;
        SOUND_ENTRY *sounds = NULL;
        if (kind == 0 || kind == 2 || kind == 3 || kind == 4 || kind == 9 || kind == 10)
            sounds = bank->sounds;
        switch (kind)
        {
            case 0:
            {
                SOUND_ENTRY *sound = sounds + task->idx;
                if ((sint8)sound->voice_count == -1)
                {
                    sound->note = (uint8)(task->target >> 8);
                    sound = sounds + task->idx;
                    sound->fine = (uint8)task->target;
                }
                else
                {
                    sint32 note = sound->note;
                    sint16 step = (sint16)task->step;
                    sint32 fine = sound->fine + step;
                    sint8 target_note = (sint8)(task->target >> 8);
                    if (note == target_note)
                    {
                        if (step < 0 && fine < (task->target & 255) || step > 0 && fine > (task->target & 255))
                            fine = (uint8)task->target;
                    }
                    else
                    {
                        if (fine >= 128)
                        {
                            ++note;
                            fine = 0;
                        }
                        if (fine < 0)
                        {
                            --note;
                            fine = note != target_note ? 127 : 0;
                        }
                    }
                    sint8 voice_count = (sint8)(sounds + task->idx)->voice_count;
                    uint16 sound_idx = task->idx;
                    for (sint32 ordinal = 0; ordinal < voice_count; ++ordinal)
                    {
                        sint32 voice = GetVoiceFromField((sounds + (sint16)sound_idx)->reference_or_voices, ordinal);
                        sound = sounds + task->idx;
                        spu_sequence_vm_voice_set_pitch((uint16)(sint16)voice, sound->bank, sound->program_or_count, sound->original_note, (uint16)note, (uint16)fine);
                        voice_count = (sint8)(sounds + task->idx)->voice_count;
                        sound_idx = task->idx;
                    }
                    sound = sounds + task->idx;
                    sound->note = (uint8)note;
                    sound = sounds + task->idx;
                    sound->fine = (uint8)fine;
                }
                sound = sounds + task->idx;
                if (sound->note != (sint8)(task->target >> 8))
                    goto next_task;
                if (sound->fine == (task->target & 255))
                    goto remove_task;
                goto next_task;
            }
            case 1:
                goto next_task;
            case 2:
            case 3:
            {
                SOUND_ENTRY *sound = sounds + task->idx;
                if (kind == 3 && (sint8)sound->voice_count == -1)
                    sound->pan = task->target;
                else
                {
                    sint16 pan, step;
                    if (kind == 2)
                    {
                        step = (sint16)task->step;
                        pan = (sint16)sound->pan;
                    }
                    else
                    {
                        pan = (sint16)sound->pan;
                        step = (sint16)task->step;
                    }
                    sint32 next_pan = advance(pan, step);
                    sound = sounds + task->idx;
                    sound->pan = (uint16)next_pan;
                    step = (sint16)task->step;
                    uint32 next_error = task->pan_error + task->step;
                    task->pan_error = (uint16)next_error;
                    if (step > 0 && (sint16)next_error > 0 || step < 0 && (sint16)next_error < 0)
                    {
                        sound = sounds + task->idx;
                        sound->pan = task->target;
                    }
                    sound = sounds + task->idx;
                    sint16 left, right;
                    GetVolumesFromPan(sound->volume, ((sint16)sound->pan), &left, &right, sound->bus);
                    sound = sounds + task->idx;
                    if (kind == 3)
                        SetLoopingVolume(sound, left, right);
                    else
                    {
                        sint8 track = (sint8)sound->track;
                        uint8 sequence = sound->sequence_or_default_note;
                        if (track == -1)
                            _SsSndSetVol(sequence, 0, left, right);
                        else
                            _SsSndSetVol(sequence, track, left, right);
                    }
                }
                sound = sounds + task->idx;
                if (((sint16)sound->pan) == ((sint16)task->target))
                    goto remove_task;
                goto next_task;
            }
            case 4:
            {
                SOUND_ENTRY *sound = sounds + task->idx;
                if ((sint8)sound->voice_count == -1)
                    sound->volume = (uint8)task->target;
                else
                {
                    sint16 step = (sint16)task->step;
                    sint16 volume = (sint16)(sound->volume + task->step);
                    if (step > 0)
                    {
                        if ((sint16)task->target < volume)
                            volume = task->target;
                    }
                    else if (step < 0)
                    {
                        if (volume < (sint16)task->target)
                            volume = task->target;
                    }
                    sound = sounds + task->idx;
                    sint16 left, right;
                    GetVolumesFromPan(volume, ((sint16)sound->pan), &left, &right, sound->bus);
                    sound = sounds + task->idx;
                    sound->volume = (uint8)volume;
                    SetLoopingVolume((sounds + task->idx), left, right);
                }
                sint16 idx = task->idx;
                sound = sounds + idx;
                if (sound->volume != (sint16)task->target)
                    goto next_task;
                if ((sint16)task->stop == 1)
                    StopSound(task->bank, idx);
                goto remove_task;
            }
            case 9:
            {
                StopSound(task->bank, task->idx);
                goto remove_task;
            }
            case 10:
            {
                SOUND_ENTRY *sound;
                if (sound_music.sounds)
                {
                    sint16 step = (sint16)task->step;
                    sint16 volume = (sint16)((sounds + task->idx)->volume + task->step);
                    if (step > 0)
                    {
                        if ((sint16)task->target < volume)
                            volume = task->target;
                    }
                    else if (step < 0)
                    {
                        if (volume < (sint16)task->target)
                            volume = task->target;
                    }
                    sound = sounds + task->idx;
                    sound->volume = (uint8)volume;
                    AdjustRunningMusicVol();
                }
                else
                {
                    sound = sounds + task->idx;
                    sound->volume = (uint8)task->target;
                }
                if ((sounds + task->idx)->volume != (sint16)task->target)
                    goto next_task;
                if ((sint16)task->stop == 1)
                    StopMusicUnderscore();
                goto remove_task;
            }
            case 11:
            {
                sint16 step = (sint16)task->step;
                sint16 volume = (sint16)(audio_mix.movie_volume + task->step);
                if (step > 0)
                {
                    if ((sint16)task->target < volume)
                        volume = task->target;
                }
                else if (step < 0)
                {
                    if (volume < (sint16)task->target)
                        volume = task->target;
                }
                audio_mix.movie_volume = volume;
                serial_volume(0, volume, volume);
                if (volume == (sint16)task->target)
                    goto remove_task;
                goto next_task;
            }
            case 12:
            case 13:
            {
                sint16 cur_kind;
                sint16 step = (sint16)task->step;
                sint16 volume = (sint16)(audio_mix.volume[task->kind - 12] + task->step);
                if (step > 0)
                {
                    if ((sint16)task->target < volume)
                        volume = task->target;
                }
                else if (step < 0)
                {
                    if (volume < (sint16)task->target)
                        volume = task->target;
                }
                cur_kind = task->kind;
                xa_playback.ducking_mode = 3;
                SetMasterVolume(cur_kind - 12, volume);
                cur_kind = task->kind;
                sint16 target_volume = (sint16)task->target;
                XASSERT((uint32)(cur_kind - 12) < AUDIO_BUS_COUNT);
                if ((uint32)(cur_kind - 12) >= AUDIO_BUS_COUNT)
                {
                    DEBUG_OUTPUT(fprintf(stderr, "SF: sound event kind outside audio bus domain: %d\n", cur_kind));
                    abort();
                }
                sint16 cur_volume = (sint16)audio_mix.volume[cur_kind - 12];
                xa_playback.ducking_mode = 2;
                if (cur_volume == target_volume)
                    goto remove_task;
                goto next_task;
            }
            default:
                continue;
        }
    next_task:
        task = task->next;
        continue;
    remove_task:
        task = RemoveSoundEvent(task);
    }
    if (sound_bank_pending_number != -1 && SoundRegisterVABComplete())
    {
        SOUND_BANK_COMPLETION_CALLBACK callback = sound_bank_completion.callback;
        if (callback)
        {
            callback(sound_bank_completion.arg0, sound_bank_completion.arg1);
            sound_bank_completion.callback = NULL;
        }
    }
    xa_finish();
    uint32 ducking_mode = xa_playback.ducking_mode;
    if (ducking_mode == 1 && !GetXAPos())
    {
        xa_playback.ducking_mode = 2;
        SOUND_EVENT *effects_fade = NewSoundEvent(12, 0, 0);
        if (effects_fade)
        {
            sint16 effects_volume;
            sint32 effects_delta = ((sint16)xa_playback.saved_effects) - ((sint16)audio_mix.volume[AUDIO_BUS_EFFECTS]);
            if (effects_delta < 40)
            {
                if (!effects_delta)
                    arithmetic_fault(0x800C3ADC, 0x800C44AC);
                sint32 interval = 40 / effects_delta;
                if (interval < 0)
                    interval = -interval;
                effects_fade->interval = (uint16)interval;
                effects_fade->interval_mode = (uint16)1;
                effects_fade->step = (uint16)1;
                effects_fade->ticks = effects_fade->interval;
            }
            else
            {
                effects_fade->interval_mode = (uint16)0;
                effects_fade->step = (uint16)(effects_delta / 40);
            }
            effects_fade->target = xa_playback.saved_effects;
            SOUND_EVENT *music_fade = NewSoundEvent(13, 0, 0);
            if (music_fade)
            {
                sint32 music_delta = ((sint16)xa_playback.saved_music) - ((sint16)audio_mix.volume[AUDIO_BUS_MUSIC]);
                if (music_delta < 40)
                {
                    if (!music_delta)
                        arithmetic_fault(0x800C3ADC, 0x800C4578);
                    sint32 interval = 40 / music_delta;
                    if (interval < 0)
                        interval = -interval;
                    music_fade->interval = (uint16)interval;
                    music_fade->interval_mode = (uint16)1;
                    music_fade->step = (uint16)1;
                    music_fade->ticks = music_fade->interval;
                }
                else
                {
                    music_fade->interval_mode = (uint16)0;
                    music_fade->step = (uint16)(music_delta / 40);
                }
                music_fade->target = xa_playback.saved_music;
            }
            else
            {
                RemoveSoundEvent(effects_fade);
                effects_volume = (sint16)xa_playback.saved_effects;
                xa_playback.ducking_mode = 1;
                SetMasterVolume(0, effects_volume);
            }
        }
        else
        {
            sint16 effects_volume = (sint16)xa_playback.saved_effects;
            xa_playback.ducking_mode = ducking_mode;
            SetMasterVolume(0, effects_volume);
        }
    }
    XA_COMPLETION_CALLBACK callback = xa_playback.on_completion;
    if (!callback)
        return 0;
    sint32 target_pos;
    if (xa_playback.completion_position == -1)
    {
        if (!GetXAPos())
            goto stopped;
        if (xa_playback.completion_position == -1)
            return -1;
    }
    if (GetXAPos())
    {
        sint32 pos = PlayingXA();
        target_pos = xa_playback.completion_position;
        if (pos < target_pos)
            return 1;
        uint32 context = xa_playback.completion_context;
        xa_playback.on_completion = NULL;
        return callback(target_pos, pos, context);
    }
stopped:
    target_pos = xa_playback.completion_position;
    uint32 context = xa_playback.completion_context;
    xa_playback.on_completion = NULL;
    return callback(target_pos, -1, context);
}

void sound_events_cancel_bank(SOUND_BANK *bank)
{
    SOUND_EVENT *task = sound_event_head;
    while (task)
    {
        if (task->bank == bank)
            task = RemoveSoundEvent(task);
        else
            task = task->next;
    }
}

sint32 GetVoiceFromField(uint32 mask, sint16 ordinal)
{
    FUNCTION_MARKER(0x800C3470, "SCUS_942.40");
    sint32 rank = -1;
    for (sint32 bit = 0; bit < 24; ++bit)
    {
        if (mask & 1 << bit)
        {
            ++rank;
            if (rank == ordinal)
                return bit;
        }
    }
    return -1;
}

void PauseMusicUnderscore(sint32 paused)
{
    FUNCTION_MARKER(0x800C0A78, "SCUS_942.40");
    SOUND_ENTRY *sounds = sound_music.sounds;
    if (!sounds)
        return;
    sint16 idx = sound_music.idx;
    SOUND_ENTRY *sound = sounds + idx;
    if ((sint8)sound->track == -1 || (sint32)sound_music.paused == paused)
        return;
    if (paused)
    {
        sound_music.paused_track_count = 0;
        uint8 sequence = sound->sequence_or_default_note;
        MIDI_RESOURCE **slot = midi_resource_slot(sequence);
        sint32 track_count = (*slot)->track_count;
        for (sint32 track = 0; track < track_count; ++track)
        {
            if ((uint16)spu_sequence_guest_playback_latch((sound_music.sounds + sound_music.idx)->sequence_or_default_note, track))
            {
                uint32 paused_count = sound_music.paused_track_count;
                sound_music.paused = 1;
                sound_music.paused_tracks[paused_count] = (uint8)track;
                paused_count = sound_music.paused_track_count;
                idx = sound_music.idx;
                sound_music.paused_track_count = paused_count + 1;
                spu_sequence_guest_request_pause((sound_music.sounds + idx)->sequence_or_default_note, track);
            }
            track_count = (*slot)->track_count;
        }
    }
    else
    {
        uint32 paused_count = sound_music.paused_track_count;
        sound_music.paused = 0;
        if (paused_count)
        {
            xport_bios_enter_critical();
            sint32 resume_count = sound_music.paused_track_count;
            for (sint32 saved_idx = 0; saved_idx < resume_count; ++saved_idx)
            {
                spu_sequence_guest_replay_mode((sound_music.sounds + sound_music.idx)->sequence_or_default_note, sound_music.paused_tracks[saved_idx]);
                resume_count = sound_music.paused_track_count;
            }
            sound_music.paused_track_count = 0;
            xport_bios_exit_critical();
        }
        else
        {
            if (PlaySoundVolPan(sound_music.bank, idx, sound->volume, ((sint16)sound->pan)) == -1)
                sound_music.paused = 1;
        }
    }
}

void KillAllEventsForSound(SOUND_BANK *bank, sint16 idx)
{
    FUNCTION_MARKER(0x800C49DC, "SCUS_942.40");
    SOUND_ENTRY *sound = bank->sounds + idx;
    if ((uint16)(sound->flags & 31) != 1)
        return;
    SOUND_EVENT *task = FindSoundEvent(4, bank, idx);
    if (task)
    {
        sound->volume = (uint8)task->target;
        RemoveSoundEvent(task);
    }
    task = FindSoundEvent(3, bank, idx);
    if (task)
    {
        sound->pan = task->target;
        RemoveSoundEvent(task);
    }
    task = FindSoundEvent(0, bank, idx);
    if (!task)
        return;
    sound->note = (uint8)(task->target >> 8);
    sound->fine = (uint8)task->target;
    RemoveSoundEvent(task);
}

static sint32 advance(sint16 angle, sint16 delta)
{
    FUNCTION_MARKER(0x800C37C4, "SCUS_942.40");
    sint16 result = (sint16)(angle + delta);
    if (result < 0)
        return result + 360;
    if (result >= 361)
        return result - 360;
    return result;
}

static sint32 FadeDownMovieSound(sint32 duration)
{
    FUNCTION_MARKER(0x800C2DB4, "SCUS_942.40");
    SOUND_EVENT *task = FindSoundEvent(11, 0, 100);
    if (!duration)
    {
        RemoveSoundEvent(task);
        return serial_volume(0, 0, 0);
    }
    if (!task)
    {
        task = NewSoundEvent(11, 0, 100);
        if (!task)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: sound event pool exhausted in FadeDownMovieSound\n"));
            XASSERT(task != 0u);
            abort();
        }
    }
    if (duration > 127)
    {
        task->interval_mode = (uint16)1;
        task->interval = (uint16)(duration / 127);
        task->step = (uint16)-1;
        task->ticks = task->interval;
        task->target = (uint16)0;
        return -1;
    }
    sint32 step = -127 / duration;
    task->interval_mode = (uint16)0;
    task->step = (uint16)step;
    task->target = (uint16)0;
    return step;
}

#include "voice.h"

static const XA_RANDOM_CONFIG main_random_configs[6] = {
    {{152, 153, 154, 155, 156}, 0},
    {{162, 163, 156, 157, 158}, 0},
    {{150, 151, 156, 157, 158}, 0},
    {{164, 165, 166, 167, 168}, 0},
    {{175, 176, 177, -1, 0},    0},
    {{478, 479, 481, -1, 0},    0},
};

XA_RANDOM_VOICE main_random_voices[6] = {
    {&main_random_configs[0], 0, 0},
    {&main_random_configs[1], 0, 0},
    {&main_random_configs[2], 0, 0},
    {&main_random_configs[3], 0, 0},
    {&main_random_configs[4], 0, 0},
    {&main_random_configs[5], 0, 0},
};

static const XA_RANDOM_CONFIG catacomb_random_configs[5] = {
    {{293, 294, -1, 0, 0},   900},
    {{295, -1, 0, 0, 0},     100},
    {{262, 263, -1, 0, 0},   900},
    {{251, 256, 264, -1, 0}, 100},
    {{252, 254, 255, -1, 0}, 100},
};

XA_RANDOM_VOICE catacomb_random_voices[5] = {
    {&catacomb_random_configs[0], 0, 0},
    {&catacomb_random_configs[1], 0, 0},
    {&catacomb_random_configs[2], 0, 0},
    {&catacomb_random_configs[3], 0, 0},
    {&catacomb_random_configs[4], 0, 0},
};

static const XA_RANDOM_CONFIG park2_random_configs[7] = {
    {{178, 179, -1, 0, 0},      0  },
    {{180, 181, 182, -1, 0},    0  },
    {{192, 193, 199, 200, -1},  100},
    {{196, 197, 183, 184, -1},  200},
    {{185, 194, 195, 204, -1},  200},
    {{186, 190, 201, 202, 203}, 200},
    {{187, 188, 189, -1, 0},    300},
};

XA_RANDOM_VOICE park2_random_voices[7] = {
    {&park2_random_configs[0], 0, 0},
    {&park2_random_configs[1], 0, 0},
    {&park2_random_configs[2], 0, 0},
    {&park2_random_configs[3], 0, 0},
    {&park2_random_configs[4], 0, 0},
    {&park2_random_configs[5], 0, 0},
    {&park2_random_configs[6], 0, 0},
};

static const XA_RANDOM_CONFIG subway3_random_configs[1] = {
    {{226, 232, 233, -1, 0}, 100},
};

XA_RANDOM_VOICE subway3_random_voices[1] = {
    {&subway3_random_configs[0], 0, 0},
};

sint32 SysSoundPlayRandXA(XA_RANDOM_VOICE *voice, GAME_OBJECT *actor)
{
    uint32 choices[4];
    uint32 count = 0;
    uint32 idx = 0;
    sint32 roll;
    uint32 selected;
    sint32 result;
    FUNCTION_MARKER(0x8006CB74, "SCUS_942.40");
    while (voice->config->tracks[idx] != -1)
    {
        if (idx >= 4)
            break;
        if ((voice->played & 1u << idx) == 0u)
            choices[count++] = idx;
        ++idx;
    }
    roll = randPSX();
    if (count == 0)
        xport_mips_break(7);
    selected = choices[roll % (sint32)count];
    voice->played |= 1u << selected;
    result = SysPlayXA(voice->config->tracks[selected], actor, 0);
    if (count == 1)
        voice->played = 0;
    return result;
}

sint32 voice_play(XA_RANDOM_VOICE *voice)
{
    FUNCTION_MARKER(0x8006CB54, "SCUS_942.40");
    return SysSoundPlayRandXA(voice, NULL);
}

uint32 random_voice_poll(XA_RANDOM_VOICE *voice, GAME_OBJECT *actor)
{
    uint32 playing;
    uint32 deadline;
    FUNCTION_MARKER(0x8006CC94, "SCUS_942.40");
    playing = (uint8)SysSoundIsXAPlaying();
    if (playing != 0)
        return playing;
    if (voice->deadline >= scene_update_clock)
        return 0;
    SysSoundPlayRandXA(voice, actor);
    deadline = scene_update_clock + voice->config->interval;
    voice->deadline = deadline;
    return deadline;
}

uint32 random_voice_play_once(XA_RANDOM_VOICE *voice, GAME_OBJECT *actor, uint32 fallback)
{
    uint32 prev, played;
    FUNCTION_MARKER(0x8006CD10, "SCUS_942.40");
    prev = voice->played;
    if (prev == 0xFFFFFFFF)
        return fallback;
    random_voice_poll(voice, actor);
    played = voice->played;
    if (played == 0 && prev != 0)
        voice->played = 0xFFFFFFFF;
    return played;
}

void random_voice_module_reset(GAME_MODULE_ID module)
{
    XA_RANDOM_VOICE *voices;
    uint32 count;
    if (module == GAME_MODULE_CATACOMB)
    {
        voices = catacomb_random_voices;
        count = CATACOMB_RANDOM_VOICE_COUNT;
    }
    else if (module == GAME_MODULE_PARK2)
    {
        voices = park2_random_voices;
        count = PARK2_RANDOM_VOICE_COUNT;
    }
    else if (module == GAME_MODULE_SUBWAY3)
    {
        voices = subway3_random_voices;
        count = SUBWAY3_RANDOM_VOICE_COUNT;
    }
    else
        return;
    for (uint32 idx = 0; idx < count; ++idx)
    {
        voices[idx].played = 0;
        voices[idx].deadline = 0;
    }
}
