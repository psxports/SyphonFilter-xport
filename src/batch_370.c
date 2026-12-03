#include "batch.h"
#include "../../xport/src/psx_spu.h"

static uint32 sf_sequence_delta_read(sint16 sequence, sint16 separation)
{
    return sub_800F4D74(sequence, separation);
}

static uint32 sf_sequence_reverb_switch(uint32 enabled)
{
    return (uint32)SpuSetReverb((sint32)enabled);
}

uint32 sub_800F3634(sint16 sequence, sint16 separation, uint8 value)
{
    FUNCTION_MARKER(0x800F3634u, "SCUS_942.40");
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_damper(sequence, separation, value, sf_sequence_delta_read);
}

uint32 sub_800F3A94(sint16 sequence, sint16 separation)
{
    FUNCTION_MARKER(0x800F3A94u, "SCUS_942.40");
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_reset_controllers(sequence, separation, sf_sequence_reverb_switch, sf_sequence_delta_read);
}
