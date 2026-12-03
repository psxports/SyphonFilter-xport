#include "game_draft.h"
#include "batch.h"

/* original evidence: status/decomp/full-pass-v1/vab-open-transfer-wrappers-audit.json */

sint32 sub_800FDFC8(uint32 header, sint16 bank, uint32 spu_base)
{
    FUNCTION_MARKER(0x800FDFC8u, "SCUS_942.40");
    return (sint16)sub_800FE004(header, bank, 0x800FDFFCu, spu_base);
}
