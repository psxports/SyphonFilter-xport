#include "batch.h"
#include "../../xport/src/psx_spu.h"

uint32 sub_800FAC94(sint32 voice, uint32 output)
{
    uint16 envelope;
    FUNCTION_MARKER(0x800FAC94u, "SCUS_942.40");
    envelope = spu_voice_envelope(voice);
    w_u16(output, envelope);
    return envelope;
}

uint32 sub_800FB600(sint16 sequence, sint16 bank, sint16 program, uint16 note)
{
    FUNCTION_MARKER(0x800FB600u, "SCUS_942.40");
    sf_bind_audio_vm();
    return _SsVmKeyOff(sequence, bank, program, note);
}
