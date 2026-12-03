#include "game_draft.h"
#include "batch.h"

/* original evidence: status/decomp/full-pass-v1/voice-mask-wrapper-audit.json */

uint32 sub_800FA7B4(sint32 mode, uint32 voices)
{
    FUNCTION_MARKER(0x800FA7B4u, "SCUS_942.40");
    return sub_800FA7E4(mode, voices, 202u, 203u);
}

uint32 sub_800FAAA4(sint32 mode, uint32 voices)
{
    FUNCTION_MARKER(0x800FAAA4u, "SCUS_942.40");
    return sub_800FA7E4(mode, voices, 204u, 205u);
}
