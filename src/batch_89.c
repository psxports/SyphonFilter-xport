#include "game_draft.h"

/* original source: SCUS_942.40, complete MIPS and pseudocode */
sint32 sub_80034C00(void)
{
    FUNCTION_MARKER(0x80034C00u, "SCUS_942.40");
    sub_80016094();
    return sub_80016184(5);
}

/* original source: SCUS_942.40, complete MIPS and pseudocode */
sint32 sub_800355EC(uint32 actor)
{
    uint32 state;
    FUNCTION_MARKER(0x800355ECu, "SCUS_942.40");
    if ((uint8)sub_8003559C(actor) == 0u)
        return 0;
    state = r_u32(actor + 16u);
    return r_u8(state + 8u) != 9u;
}
