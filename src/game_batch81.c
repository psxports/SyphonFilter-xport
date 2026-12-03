#include "game_draft.h"

uint32 sub_80149154(void)
{
    FUNCTION_MARKER(0x80149154u, "FULL.TITLE.OVL");
    if (r_u32(0x8014A8F0u) == 0u)
    {
        sub_80082EC0();
        sub_80016568(0x8014A4F8u);
        uint32 deadline = r_u32(0x801169A4u) + 40u;
        w_u32(0x8014A80Cu, deadline);
        return deadline;
    }
    else
    {
        return sub_80148B1C();
    }
}
