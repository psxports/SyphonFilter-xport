#include "game_draft.h"
#include "batch.h"

/* original evidence: status/decomp/full-pass-v1/remaining-transfer-pad-audit.json */

uint32 sub_80102754(uint32 buffer0, uint32 size0, uint32 buffer1, uint32 size1)
{
    FUNCTION_MARKER(0x80102754u, "SCUS_942.40");
    return InitPAD(buffer0, size0, buffer1, size1);
}

uint32 sub_80102764(void)
{
    FUNCTION_MARKER(0x80102764u, "SCUS_942.40");
    return StartPAD();
}

uint32 sub_80102774(void)
{
    FUNCTION_MARKER(0x80102774u, "SCUS_942.40");
    return xport_bios_stop_pad();
}

uint32 sub_80102784(uint32 type, uint32 destination)
{
    FUNCTION_MARKER(0x80102784u, "SCUS_942.40");
    return PAD_init2(type, destination);
}
