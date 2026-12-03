#include "game_draft.h"
#include "batch.h"
#include "psx_spu.h"

/* original evidence: status/decomp/full-pass-v1/sequence-step-keyoff-api-audit.json */

void sub_800F5994(void)
{
    FUNCTION_MARKER(0x800F5994u, "SCUS_942.40");
    SpuQuit();
}

uint32 sub_800FB854(sint16 bank, sint16 program, uint16 note)
{
    FUNCTION_MARKER(0x800FB854u, "SCUS_942.40");
    sf_bind_audio_vm();
    return _SsVmKeyOff(33, bank, program, note);
}
