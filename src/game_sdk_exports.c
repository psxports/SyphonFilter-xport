#include "batch.h"
#include "../../xport/src/psx_spu.h"
#include <stdio.h>
#include <stdlib.h>

uint32 sub_800F4A54(sint16 sequence, sint16 separation)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_meta(sequence, separation, 0x8013770Cu, _SsReadDeltaValue);
}

static void sf_sequence_bind_voice_controls(void)
{
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    xport_libsnd_bind_voice_volume(0x80131028u, 0x8012B7B8u);
}

uint32 sub_800F3024(sint16 sequence, sint16 separation, uint8 value)
{
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    xport_libsnd_bind_sequence_handlers(0x801287E0u);
    return spu_sequence_guest_data_entry(sequence, separation, value, _SsReadDeltaValue);
}

uint32 sub_800F4774(sint16 sequence, sint16 separation)
{
    sf_sequence_bind_voice_controls();
    return spu_sequence_guest_pitch_bend(sequence, separation, spu_sequence_guest_set_pitch, _SsReadDeltaValue);
}

uint32 sub_800F3474(sint16 sequence, sint16 separation, uint8 value)
{
    sf_sequence_bind_voice_controls();
    return spu_sequence_guest_pan(sequence, separation, value, spu_sequence_guest_set_voice_volume, _SsReadDeltaValue);
}

uint32 sub_800F33A4(sint16 sequence, sint16 separation, uint8 value)
{
    sf_sequence_bind_voice_controls();
    return spu_sequence_guest_volume(sequence, separation, value, spu_sequence_guest_set_voice_volume, _SsReadDeltaValue);
}

uint32 sub_800F3544(sint16 sequence, sint16 separation, uint8 value)
{
    sf_sequence_bind_voice_controls();
    return spu_sequence_guest_expression(sequence, separation, value, spu_sequence_guest_set_program_volume, spu_sequence_guest_set_voice_volume, _SsReadDeltaValue);
}

uint32 sub_800F2FA4(sint16 sequence, sint16 separation)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_bank(sequence, separation, _SsReadDeltaValue);
}

uint32 sub_800F39B4(sint16 sequence, sint16 separation, uint8 value)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_rpn_lsb(sequence, separation, value, _SsReadDeltaValue);
}

uint32 sub_800F3A24(sint16 sequence, sint16 separation, uint8 value)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_rpn_msb(sequence, separation, value, _SsReadDeltaValue);
}

static uint32 sf_sequence_control_reverb_depth(sint16 left, sint16 right)
{
    return (uint32)sub_800F9AA4(left, right);
}

uint32 sub_800F36E4(sint16 sequence, sint16 separation, uint8 value)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_reverb_depth(sequence, separation, value, sf_sequence_control_reverb_depth, _SsReadDeltaValue);
}

uint32 sf_sequence_set_volume_native(sint16 sequence, sint16 left, sint16 right, sint16 mode)
{
    return sub_800FCCF4(sequence, left, right);
}

static uint32 sf_sequence_close_key_off(sint16 sequence)
{
    return (uint32)sub_800FD36C(sequence);
}

static void sf_sequence_close_native(sint16 sequence)
{
    const SpuSequenceGuestTableBinding table = {0x8013C188u, 0x8013C5AAu, 0x8013B8C8u, 0x80130F00u};
    sf_bind_audio_vm();
    spu_sequence_guest_close(&table, sequence, sf_sequence_set_volume_native, sf_sequence_close_key_off);
}

void sub_800F2750(sint16 sequence)
{
    sf_sequence_close_native(sequence);
}

void sub_800F2774(sint16 sequence)
{
    sf_sequence_close_native(sequence);
}

void sub_800F29E4(void)
{
    SsEnd();
}

void sub_800F7E54(void)
{
    spu_sequence_guest_all_key_off();
}

void sub_800FDB94(uint16 bank)
{
    SsVabClose((sint16)bank);
}

sint32 sub_800F8864(sint16 voice, sint16 bank, sint16 program, sint16 original_note, sint32 unused, uint16 note, uint16 fine)
{
    return spu_sequence_vm_voice_set_pitch((uint16)voice, bank, program, original_note, note, fine);
}

sint32 sub_800FF1A4(uint32 low1, uint32 high1, uint32 low2, uint32 high2)
{
    uint64 first = ((uint64)high1 << 32) | low1;
    uint64 second = ((uint64)high2 << 32) | low2;
    return __ltdf2(psx_double_value(first), psx_double_value(second));
}

uint32 sub_800FA7E4(sint32 mode, uint32 voices, uint32 low_register, uint32 high_register)
{
    if (low_register == 202 && high_register == 203)
        return SpuSetNoiseVoice(mode, voices);
    if (low_register == 204 && high_register == 205)
        return SpuSetReverbVoice(mode, voices);
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF: unsupported SDK voice mask register pair %u/%u\n", low_register, high_register));
    abort();
}

static uint32 sf_sequence_nrpn_reverb_switch(uint32 enabled)
{
    return (uint32)sub_800F9BE4((sint32)enabled);
}

uint32 sub_800F3B54(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(0u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F3BE4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(1u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F3CA4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(2u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F3D34(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(3u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F3DC4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(4u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F3F74(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(5u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F4034(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(6u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F40E4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(7u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F4194(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(8u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F4244(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(9u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F4304(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(10u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F43B4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(11u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F4464(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(12u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F4544(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(13u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}

uint32 sub_800F45E4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value)
{
    sf_bind_audio_vm();
    return spu_sequence_guest_nrpn_attr(14u, bank, program, tone, attributes, value, sf_sequence_nrpn_reverb_switch);
}
