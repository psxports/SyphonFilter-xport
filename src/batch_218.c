#include "game_draft.h"
#include "batch.h"

/* original evidence: status/decomp/full-pass-v1/transfer-completion-noise-audit.json */

uint32 sub_800FC2B4(uint32 voice)
{
    FUNCTION_MARKER(0x800FC2B4u, "SCUS_942.40");
    sf_bind_audio_vm();
    return vmNoiseOff((uint8)voice);
}
