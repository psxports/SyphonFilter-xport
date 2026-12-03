#include "batch.h"

uint32 sub_801402CC(uint32 selection)
{
    uint32 previous, menu;
    FUNCTION_MARKER(0x801402CC, "FULL.MENU.OVL");
    previous = r_u32(0x80145DA4);
    menu = r_u32(0x8014629C);
    return sub_801402DC(selection, previous, menu);
}

uint32 sub_801402DC(uint32 requested, uint32 previous, uint32 menu)
{
    uint32 selection = requested, step = requested - previous;
    uint32 current, count, record, items, count_address, kind;
    uint16 item;
    FUNCTION_MARKER(0x801402DC, "FULL.MENU.OVL");
    if (menu)
    {
        sub_8006BC98(5, 2, 0, 0);
        sf_menu_batch_41.sub_8013E9A8(4, 9);
    }
    if (step)
    {
        menu = r_u32(0x8014629C);
        current = r_u32(0x80145DA4);
        count = r_u8(0x801462A8u + menu);
        if ((sint32)current < (sint32)count)
        {
            record = r_u32(0x801462A4) + 12u * current;
            items = r_u32(record + 8u);
            item = r_u16(items);
            if (item != 65535)
            {
                sub_80086E44(item, 110, 130, 200);
                items = r_u32(record + 8u);
            }
            item = r_u16(items + 2u);
            if (item != 65535)
                sub_80086E44(item, 110, 130, 200);
        }
    }
    else
        step = 1;
    if (selection == 127)
        return 127;
    menu = r_u32(0x8014629C);
    count = r_u8(0x801462A8u + menu);
    if ((sint32)selection < 0)
        selection = count - 1u;
    else if ((sint32)selection >= (sint32)count)
        selection = 0;
    if (r_u32(0x80145DACu + 12u * selection) == 1)
    {
        count_address = 0x801462A8u + r_u32(0x8014629C);
        selection += step;
        for (;;)
        {
            if ((sint32)selection <= 0)
                selection = (uint32)r_u8(count_address) - 1u;
            else if ((sint32)selection >= (sint32)r_u8(count_address))
                selection = 0;
            kind = r_u32(0x80145DACu + 12u * selection);
            selection += step;
            if (kind != 1)
            {
                selection -= step;
                break;
            }
        }
    }
    record = r_u32(0x801462A4) + 12u * selection;
    items = r_u32(record + 8u);
    w_u32(0x80145DA4, selection);
    if (r_u16(items) == 65535)
        return sf_menu_batch_42.sub_8013FDB8((sint32)selection);
    if (r_u16(items + 2u) == 65535)
        sub_800DDC34(1, 0, 0x8013DD84, 2059);
    item = r_u16(r_u32(record + 8u) + 2u);
    sf_menu_batch_41.sub_8013EC20(sub_800864F8(item, 0));
    sub_80086E44(r_u16(r_u32(record + 8u)), 180, 180, 240);
    return sub_80086E44(r_u16(r_u32(record + 8u) + 2u), 180, 180, 240);
}
