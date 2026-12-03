#include "game_draft.h"
#include "batch.h"

/* original evidence: status/decomp/full-pass-v1/pad-node-state-audit.json */

uint32 sub_80102670(void)
{
    FUNCTION_MARKER(0x80102670u, "SCUS_942.40");
    sub_800E3F34();
    SysDeqIntRP(1u, 0x80127C78u);
    sub_800E3F44();
    return 1u;
}

uint32 sub_80102710(void)
{
    uint32 state;
    FUNCTION_MARKER(0x80102710u, "SCUS_942.40");
    state = r_u32(0x80115C60u);
    if ((r_u32(state + 4u) & 1u) == 0u)
        return 0u;
    return r_u32(state) & 1u;
}
