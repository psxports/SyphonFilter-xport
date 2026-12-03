#include "game_draft.h"

uint32 sub_8003FE00(uint32 disabled)
{
    uint32 enabled;
    FUNCTION_MARKER(0x8003FE00, "SCUS_942.40");
    enabled = disabled == 0;
    w_u32(0x80115F28, enabled);
    if (enabled && r_u16(0x80115F22) != 0xFFFF)
        return sub_80015364(15, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    return 0xFFFF;
}
