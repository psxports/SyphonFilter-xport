#include "game_draft.h"

/* original source: SCUS_942.40, complete MIPS and pseudocode */
sint32 sub_800346D0(uint32 record)
{
    uint32 index, table, actor;
    sint16 condition;
    FUNCTION_MARKER(0x800346D0u, "SCUS_942.40");
    index = r_u32(0x801169D4u);
    table = r_u32(0x80115CCCu);
    condition = r_s16(record + 20u);
    actor = r_u32(table + 76u * index + 52u);
    if (condition > 0)
    {
        sint32 identity = r_s16(actor + 2u);
        sint32 event = r_s32(record + 4u);
        return sub_80028F3C(identity, event);
    }
    return (sint32)actor;
}
