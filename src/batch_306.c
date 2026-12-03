#include "batch.h"

uint32 sub_8013F8EC(void)
{
    uint32 index;
    FUNCTION_MARKER(0x8013F8EC, "FULL.MENU.OVL");
    sub_80145418();
    sub_80014D24(r_u32(0x80145DA4));
    sub_80044848(0);
    for (index = 0; index < 26; ++index)
        sub_800453A4(index);
    return sub_80027C4C();
}
