#include "batch.h"

uint32 sub_8014057C(uint32 selection)
{
    FUNCTION_MARKER(0x8014057C, "FULL.MENU.OVL");
    return sub_80140584((sint32)selection, r_u32(0x801168D4));
}

uint32 sub_80140584(sint32 selection, uint32 owner)
{
    uint32 limit, deadline, frame, group, item, first, second, current;
    FUNCTION_MARKER(0x80140584, "FULL.MENU.OVL");
    limit = r_u32(owner + 12) - 1u;
    if (selection >= (sint32)limit)
        return 0;
    deadline = r_u32(0x80146290);
    frame = r_u32(0x801169A4);
    if (deadline >= frame)
        return 0;
    if (selection < 0)
    {
        selection = -1;
        sub_8013F020();
    }
    else
        w_u32(0x80145DA4, selection);
    group = (uint32)r_u8(0x801462B3) - 1u;
    item = r_u32(0x80145DB4u + 12u * group);
    sub_80086018(r_u16(item));
    current = r_u32(0x801168D4);
    w_u8(0x801462B3, 1);
    limit = r_u32(current + 12);
    if ((uint32)selection + 2u == limit)
    {
        first = 4;
        second = 9;
    }
    else
    {
        first = 1;
        second = selection > 0 ? 4 : 6;
    }
    sf_menu_batch_41.sub_8013E9A8(first, second);
    frame = r_u32(0x801169A4);
    current = r_u32(0x801168D4);
    w_u32(0x80146290, frame + 10u);
    item = r_u32(current + 16);
    w_u32(0x80145DB0, item + ((uint32)selection << 2) + 4u);
    return sub_8006BC98(5, 2, 0, 0);
}

uint32 sub_801406CC(sint32 selection)
{
    FUNCTION_MARKER(0x801406CC, "FULL.MENU.OVL");
    return sub_801406D4(selection, r_u32(0x80146284));
}

uint32 sub_801406D4(sint32 selection, uint32 mode)
{
    sint32 count;
    uint32 items, item;
    FUNCTION_MARKER(0x801406D4, "FULL.MENU.OVL");
    if (mode < 2)
        return sf_menu_batch_41.sub_8013EB30(0, 0, 0, 0);
    sub_8006BC98(5, 2, 0, 0);
    count = r_s32(0x80146278);
    items = r_u32(0x80146280);
    if (selection >= count)
        selection = 0;
    else if (selection < 0)
        selection = (sint32)((uint32)count - 1u);
    item = r_u16(items + (r_u32(0x80145DA4) << 1));
    sub_80086E44(item, 110, 130, 200);
    item = r_u16(items + ((uint32)selection << 1));
    w_u32(0x80145DA4, selection);
    sub_80086E44(item, 180, 180, 240);
    item = r_u16(items + (r_u32(0x80145DA4) << 1));
    return sf_menu_batch_41.sub_8013EC20(sub_800864F8(item, 0));
}
