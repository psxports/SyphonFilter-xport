#include "game_draft.h"
#include "batch.h"

uint32 sub_80148CB4(void)
{
    FUNCTION_MARKER(0x80148CB4u, "FULL.TITLE.OVL");
    return sub_8014785C();
}

uint32 sub_8014952C(void)
{
    uint32 active;
    FUNCTION_MARKER(0x8014952Cu, "FULL.TITLE.OVL");
    active = r_u8(0x80141A20u);
    if (active)
        return active;
    return sub_8014785C();
}
