#include "game_draft.h"
#include "batch.h"

/* original evidence: status/decomp/full-pass-v1/pad-lifecycle-callers-audit.json */
/* native PAD services replace BIOS driver patch installation */

uint32 sub_80102470(uint32 type, uint32 destination, uint32 unused0, uint32 unused1)
{
    FUNCTION_MARKER(0x80102470u, "SCUS_942.40");
    ChangeClearPAD(0u);
    sub_80102784(type, destination);
    w_u32(0x80115C58u, 1u);
    return 1u;
}

uint32 sub_80102500(uint32 buffer0, uint32 size0, uint32 buffer1, uint32 size1)
{
    FUNCTION_MARKER(0x80102500u, "SCUS_942.40");
    ChangeClearPAD(0u);
    sub_80102754(buffer0, size0, buffer1, size1);
    w_u32(0x80115C58u, 1u);
    return 1u;
}

uint32 sub_80102590(void)
{
    FUNCTION_MARKER(0x80102590u, "SCUS_942.40");
    sub_80102764();
    ChangeClearPAD(0u);
    EnablePAD();
    return 1u;
}

uint32 sub_801025C0(void)
{
    uint32 result;
    FUNCTION_MARKER(0x801025C0u, "SCUS_942.40");
    DisablePAD();
    sub_80102774();
    result = sub_80102670();
    w_u32(0x80115C58u, 0u);
    return result;
}
