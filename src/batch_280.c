#include "game_draft.h"
#include "batch.h"

void sub_80149830(uint32 index)
{
    FUNCTION_MARKER(0x80149830u, "FULL.TITLE.OVL");
    if (index != 0u)
        return;
    w_u8(0x801168D0u, 1u);
    sub_8006BC98(5, 2u, 0, 0u);
    sub_8006BC98(5, 0u, 0, 0u);
}
