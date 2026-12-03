#include "game_draft.h"
#include "batch.h"

/* original source: SCUS_942.40, complete MIPS and pseudocode */
uint32 sub_80056F0C(sint32 index)
{
    uint32 table, actor, state, flags;
    FUNCTION_MARKER(0x80056F0Cu, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)index + 52u);
    state = r_u32(actor + 28u);
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags | 1u);
    sub_80059FCC((sint32)actor, 2, 1, 0);
    state = r_u32(actor + 28u);
    flags = r_u32(state + 32u) & 0xFFFF7FFFu;
    w_u32(state + 32u, flags);
    return flags;
}
