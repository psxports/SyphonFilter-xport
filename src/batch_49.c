#include "game_draft.h"

uint32 sub_8013EC60(uint32 menu)
{
    uint32 previous, callback, entry, nested, keep_selection, time, current;
    uint16 item;
    uint8 history, selected, window;
    sint32 mode;
    FUNCTION_MARKER(0x8013EC60, "FULL.MENU.OVL");
    previous = r_u32(0x8014629C);
    callback = r_u32(0x80146388 + 4 * previous);
    if (callback != 0)
    {
        if (menu != 0)
            sf_menu_cleanup_native(callback);
        else
        {
            history = r_u8(0x801462A0);
            selected = r_u8(0x8014649D + 2 * history);
            nested = r_u8(0x80146294 + selected);
            if (previous != nested)
                sf_menu_cleanup_native(callback);
        }
    }
    if (previous == 0)
    {
        current = r_u32(0x80145DA4);
        nested = r_u8(0x80146294 + current);
        callback = r_u32(0x80146388 + 4 * nested);
        if (callback != 0 && menu != nested)
            sf_menu_cleanup_native(callback);
    }
    else
    {
        item = r_u16(0x8014644E);
        if (item != 0xFFFF)
        {
            sub_80086018(item);
            w_u16(0x8014644E, 0xFFFF);
        }
    }
    keep_selection = 0;
    if (menu == 0)
    {
        history = r_u8(0x801462A0);
        selected = r_u8(0x8014649D + 2 * history);
        nested = r_u8(0x80146294 + selected);
        keep_selection = previous == nested;
    }
    if (keep_selection == 0 && previous == 0)
    {
        current = r_u32(0x80145DA4);
        nested = r_u8(0x80146294 + current);
        keep_selection = menu == nested;
    }
    if (keep_selection != 0)
    {
        if (previous == 0)
        {
            entry = r_u32(0x801462B8 + 4 * menu);
            callback = r_u32(0x8013DD44 + 4 * menu);
            w_u32(0x80145DA4, 0);
            w_u32(0x8014629C, menu);
            w_u32(0x801462A4, entry);
            sf_menu_selection_native(callback, 0, callback);
        }
        if (menu == 0)
        {
            callback = r_u32(0x8013DD44 + 4 * previous);
            sf_menu_selection_native(callback, 127, callback);
        }
        w_u32(0x8014629C, menu);
    }
    else
    {
        sub_80084BD8(r_u8(0x80145DA0));
        sub_80084BD8(r_u8(0x80145DA3));
        time = r_u32(0x801169A4);
        w_u32(0x8014629C, menu);
        w_u32(0x80145DA4, 0);
        w_u32(0x80146290, time + 10);
    }
    current = r_u32(0x8014629C);
    window = r_u8(0x80145DA0);
    entry = r_u32(0x801462B8 + 4 * current);
    w_u32(0x801462A4, entry);
    sub_80084DD0(window, 110, 130, 200);
    mode = -1;
    if (menu == 5 && r_u32(0x80146284) != 1)
        mode = 0;
    sub_80084CC0(r_u8(0x80145DA0), mode);
    return sub_8006BC98(5, 1, 0, 0);
}

uint32 sub_8013EF1C(uint32 menu)
{
    uint32 index, current;
    uint8 count, value;
    FUNCTION_MARKER(0x8013EF1C, "FULL.MENU.OVL");
    count = r_u8(0x801462A0);
    while (count >= 10)
    {
        for (index = 0; index < 10; ++index)
        {
            value = r_u8(0x8014649C + 2 * (index + 1));
            w_u8(0x8014649C + 2 * index, value);
            value = r_u8(0x8014649D + 2 * (index + 1));
            w_u8(0x8014649D + 2 * index, value);
        }
        count = r_u8(0x801462A0) - 1;
        w_u8(0x801462A0, count);
    }
    count = r_u8(0x801462A0);
    current = r_u32(0x8014629C);
    w_u8(0x8014649C + 2 * count, current);
    count = r_u8(0x801462A0);
    current = r_u32(0x80145DA4);
    w_u8(0x8014649D + 2 * count, current);
    count = r_u8(0x801462A0);
    w_u8(0x801462A0, count + 1);
    return sub_8013EC60(menu);
}

uint32 sub_8013F188(uint32 text, uint32 mode, uint32 selection, uint32 callback)
{
    uint32 current;
    FUNCTION_MARKER(0x8013F188, "FULL.MENU.OVL");
    current = r_u32(0x8014629C);
    w_u32(0x80146284, mode);
    if (current == 5)
        sub_8013EC60(5);
    else
        sub_8013EF1C(5);
    w_u32(0x80146288, callback);
    w_u32(0x80146268, text);
    w_u32(0x80145DA4, selection);
    if (mode == 0)
        sf_menu_batch_41.sub_8013E9A8(8, 9);
    if (mode == 0 || mode == 1)
    {
        w_u8(0x801462AD, 1);
        w_u32(0x80146278, 0);
        w_u32(0x8014627C, 0);
        return 1;
    }
    if (mode == 2)
    {
        sf_menu_batch_41.sub_8013E9A8(0, 4);
        w_u8(0x801462AD, 2);
        w_u32(0x80146278, mode);
        w_u32(0x8014627C, 0x80145D28);
        return 0x80145D28;
    }
    return 2;
}

uint32 sub_8013F020(void)
{
    uint8 count, selection, menu;
    uint32 current, callback;
    FUNCTION_MARKER(0x8013F020, "FULL.MENU.OVL");
    sf_menu_batch_40.sub_8013DF54();
    count = r_u8(0x801462A0);
    if (count == 0)
        return sub_80145418();
    --count;
    w_u8(0x801462A0, count);
    menu = r_u8(0x8014649C + 2 * count);
    sub_8013EC60(menu);
    count = r_u8(0x801462A0);
    selection = r_u8(0x8014649D + 2 * count);
    current = r_u32(0x8014629C);
    w_u32(0x80145DA4, selection);
    if (current != 0)
        return current;
    callback = r_u32(0x8013DD44);
    return sf_menu_selection_native(callback, selection, callback);
}

uint32 sub_80140058(uint32 requested)
{
    uint32 selection, previous, current, nested, callback, packet, index, first, second;
    uint8 window;
    FUNCTION_MARKER(0x80140058, "FULL.MENU.OVL");
    sub_8006BC98(5, 2, 0, 0);
    selection = requested;
    if ((sint32)selection < 0)
        selection = 5;
    else if (selection >= 6)
        selection = 0;
    first = 0;
    second = 6;
    if (selection - 1 < 2 || (selection == 0 && r_u16(r_u32(0x801464B4) + 8) == 0))
    {
        first = 6;
        second = 9;
    }
    else if (selection == 3)
    {
        first = 1;
        if (r_s32(r_u32(0x801168D4) + 12) < 2)
        {
            first = 6;
            second = 9;
        }
    }
    sf_menu_batch_41.sub_8013E9A8(first, second);
    previous = r_u32(0x80145DA4);
    if (selection != previous)
    {
        nested = r_u8(0x80146294 + previous);
        callback = r_u32(0x80146388 + 4 * nested);
        if (callback != 0)
            sf_menu_cleanup_native(callback);
        previous = r_u32(0x80145DA4);
        sub_80086E44(r_u16(r_u32(0x80145E50 + 12 * previous)), 110, 130, 200);
        previous = r_u32(0x80145DA4);
        packet = r_u32(0x80115F38);
        for (index = 0; index < 4; ++index)
            w_u32(packet + 24 * (4 * previous + 112 + index) + 12, 0x40C8826E);
        window = r_u8(0x80145DA0);
        w_u32(0x80145DA4, selection);
        sub_80084BD8(window);
        sub_80084BD8(r_u8(0x80145DA3));
        w_u32(0x80146290, r_u32(0x801169A4) + 10);
    }
    current = r_u32(0x80145DA4);
    sub_80086E44(r_u16(r_u32(0x80145E50 + 12 * current)), 180, 180, 240);
    current = r_u32(0x80145DA4);
    packet = r_u32(0x80115F38);
    for (index = 0; index < 4; ++index)
        w_u32(packet + 24 * (4 * current + 112 + index) + 12, 0x40F0B4B4);
    return sf_menu_batch_41.sub_8013EB30(60, (r_u32(0x80145DA4) << 4) | 12, 100, 11);
}
