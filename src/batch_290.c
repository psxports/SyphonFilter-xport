#include "batch.h"

uint32 sub_8013F714(void)
{
    FUNCTION_MARKER(0x8013F714, "FULL.MENU.OVL");
    return sub_8013F71C(r_u32(0x80145DA4));
}

uint32 sub_8013F71C(uint32 selection)
{
    FUNCTION_MARKER(0x8013F71C, "FULL.MENU.OVL");
    if (selection - 1 < 2)
        return 1;
    if (!selection && !r_u16(r_u32(0x801464B4) + 8))
        return 0;
    return sub_8013EF1C(r_u8(0x80146294 + selection));
}
