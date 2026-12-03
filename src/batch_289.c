#include "batch.h"

uint32 sub_8013FAC0(void)
{
    FUNCTION_MARKER(0x8013FAC0, "FULL.MENU.OVL");
    return sub_8013FAC8(r_u8(0x801462A0));
}

uint32 sub_8013FAC8(uint32 selection)
{
    uint32 count, entry;
    sint32 weapon = 1;
    FUNCTION_MARKER(0x8013FAC8, "FULL.MENU.OVL");
    count = r_u8(0x8014649D + (selection << 1));
    if (!(uint8)sf_menu_batch_42.sub_8013FA58())
        return sub_8013F188(r_u32(0x80145D58), 0, 0, 0);
    entry = r_u32(0x801464B4) + 44 * count;
    if (r_u32(entry + 40))
        sub_800C7B68(r_u32(0x80116998), entry);
    while (count)
    {
        weapon = sub_80045A84(weapon);
        --count;
    }
    sub_80145418();
    return sub_80045E24(r_s32(0x80116B9C), weapon, 0);
}
