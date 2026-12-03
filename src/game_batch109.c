#include "game_draft.h"

uint32 sub_80148CD4(sint32 selection)
{
    FUNCTION_MARKER(0x80148CD4u, "FULL.TITLE.OVL");
    uint32 state, result;
    sint32 count;
    if (selection == 1 && r_u32(0x8014A818u) != 0u)
        selection = (sint32)(2u - r_u32(0x8014A8F0u));
    state = r_u32(0x8014A8B0u);
    count = r_s32(0x8014A8B4u + (state << 2));
    result = selection < count;
    if (result != 0u && selection >= 0)
    {
        result = r_u32(0x8014B468u);
        if (result == 0u)
            result = sub_8006BC98(5, 2u, 0, 0u);
        w_u32(0x8014A8F0u, selection);
    }
    return result;
}
