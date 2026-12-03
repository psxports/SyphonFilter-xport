#include "game_draft.h"

static uint32 sub_80144594(void)
{
    uint32 state, resource, entry, index, data;
    FUNCTION_MARKER(0x80144594, "FULL.MENU.OVL");
    state = r_u32(r_u32(0x80146454) + 40);
    if (state != 0)
        return state;
    resource = r_u32(0x801168D4);
    for (index = 0; index < 3; ++index)
    {
        entry = 0x80145DAC + 12 * index;
        w_u32(entry + 8, 0x80146408 + 2 * index);
        w_u32(entry + 4, resource + 4 * index);
        w_u32(entry, 1);
    }
    resource = r_u32(0x801168D4);
    w_u32(0x80145DD0, 1);
    data = r_u32(resource + 16);
    w_u32(0x80145DD8, 0x8014640E);
    w_u8(0x801462B3, 4);
    w_u32(0x80145DD4, data);
    return 4;
}

static uint32 sub_80144628(void)
{
    uint32 index, raw_item, rectangle, packet, ordering_table;
    uint32 left, top, bottom_left, top_left, top_right, bottom_right;
    sint32 x, y, width, height, next_x, next_y, next_width, next_height;
    uint16 item, old_x, old_y, flags;
    uint8 command;
    FUNCTION_MARKER(0x80144628, "FULL.MENU.OVL");
    sub_80044848(1);
    sf_menu_batch_41.sub_8013E9A8(9, 9);
    for (index = 0; index < 6; ++index)
        sub_80086E44(r_u16(0x80146490 + 2 * index), 0, 0, 0);
    packet = r_u32(0x80145D88);
    ordering_table = r_u32(0x80146454);
    raw_item = sub_80085E04(packet, ordering_table, 0, 0);
    item = raw_item;
    sub_80086254(item, 0);
    sub_80086E44(item, 130, 160, 200);
    rectangle = sub_800864F8(item, 0);
    packet = r_u32(0x8014648C);
    x = r_s16(rectangle);
    y = r_s16(rectangle + 2);
    height = r_s16(rectangle + 6);
    left = (uint16)(x - 5);
    top = (uint32)(y - 4) << 16;
    top_left = left | top;
    bottom_left = left | ((uint32)(y + height + 4) << 16);
    width = r_s16(rectangle + 4);
    next_x = r_s16(rectangle);
    next_width = r_s16(rectangle + 4);
    top_right = (uint16)(x + width + 5) | top;
    next_y = r_s16(rectangle + 2);
    next_height = r_s16(rectangle + 6);
    bottom_right = (uint16)(next_x + next_width + 5) | ((uint32)(next_y + next_height + 4) << 16);
    sub_800C7CEC(packet, 0, top_left, top_right, bottom_left, bottom_right);
    packet = r_u32(0x8014648C);
    command = r_u8(packet + 15);
    w_u8(packet + 15, command | 2);
    ordering_table = r_u32(0x80116998);
    packet = r_u32(0x8014648C);
    sub_800C7BB0(ordering_table, packet);
    old_x = r_u16(0x8011658C);
    old_y = r_u16(0x8011658E);
    flags = r_u16(0x8012D69E);
    w_u16(0x8014644E, raw_item);
    w_u16(0x80145DA4, old_x);
    w_u16(0x80145DA6, old_y);
    w_u16(0x8012D69E, flags | 1);
    return flags | 1;
}

static uint32 sub_801447DC(void)
{
    uint32 flags, index, entry, type, bit;
    FUNCTION_MARKER(0x801447DC, "FULL.MENU.OVL");
    flags = sf_menu_batch_43.sub_80141338();
    for (index = 0; index < 13; ++index)
    {
        entry = 0x80145E9C + 12 * index;
        type = r_u32(entry);
        if (type == 3)
        {
            bit = 1 << index;
            if ((flags & bit) == bit)
            {
                sub_80086E44(r_u16(r_u32(entry + 8) + 2), 90, 160, 90);
                sub_80086E44(r_u16(r_u32(entry + 8) + 4), 100, 60, 60);
            }
            else
            {
                sub_80086E44(r_u16(r_u32(entry + 8) + 2), 60, 100, 60);
                sub_80086E44(r_u16(r_u32(entry + 8) + 4), 160, 90, 90);
            }
        }
    }
    return 0;
}

static uint32 sub_801448D0(void)
{
    uint32 index;
    sint32 value;
    uint8 enabled;
    FUNCTION_MARKER(0x801448D0, "FULL.MENU.OVL");
    if (r_s16(0x80145DA8) == 6)
        w_u16(0x80145DA8, 0xFFFF);
    for (index = 0; index < 3; ++index)
    {
        value = sub_8006B854(index);
        sf_menu_batch_41.sub_8013F3C4(r_u32(0x80146460) + 120 * index, 16 * index - 31, 128, value);
    }
    enabled = sub_8006B818();
    return sf_menu_batch_41.sub_8013F298(0x8014607C, enabled, 0);
}

static uint32 sub_8014497C(void)
{
    sint32 level;
    FUNCTION_MARKER(0x8014497C, "FULL.MENU.OVL");
    level = r_s16(0x80130C88);
    w_u32(0x80145DA4, level);
    return level;
}

uint32 sub_80144994(void)
{
    uint32 index, value, preset, handles, text, result, entry;
    uint8 enabled;
    uint16 item;
    FUNCTION_MARKER(0x80144994, "FULL.MENU.OVL");
    for (index = 0; index < 9; ++index)
        w_u8(0x801463D4 + index, r_u32(0x8010BAF4 + 4 * index));
    preset = sf_menu_batch_44.sub_80141DE0();
    handles = r_u32(0x801461E0);
    text = r_u32(0x80145D8C + 4 * preset);
    item = r_u16(handles + 2);
    result = sub_80086EA0(item, text);
    handles = r_u32(0x801461E0);
    w_u16(handles + 2, result);
    enabled = sub_800D85BC(5, 0, 0) == 7;
    sf_menu_batch_41.sub_8013F298(0x801461C0, enabled, 0);
    enabled = sub_800396F8();
    sf_menu_batch_41.sub_8013F298(0x801461CC, enabled, 0);
    for (index = 0; index < 9; ++index)
    {
        value = r_u8(0x801463D4 + index);
        entry = 0x801461C8 + 12 * (value + 4);
        handles = r_u32(entry);
        text = r_u32(0x8010BB18 + 4 * index);
        item = r_u16(handles + 2);
        result = sub_80086EA0(item, text);
        sub_80086254((uint16)result, 0);
        handles = r_u32(entry);
        w_u16(handles + 2, result);
    }
    return 0;
}

static uint32 sub_80144AF0(void)
{
    uint32 packets, value, ordering_table, handle_pointer;
    FUNCTION_MARKER(0x80144AF0, "FULL.MENU.OVL");
    packets = r_u32(0x80146460);
    sf_menu_batch_42.sub_8013FE80(0);
    sf_menu_batch_41.sub_8013E9A8(2, 5);
    w_u16(0x80145DA8, 0xFFFF);
    value = r_u32(0x800D37F4);
    w_u32(0x80145DA4, value & 255);
    w_u32(0x800D37F4, value << 24);
    sub_800C8148(packets, 0x00FF5C00, 0, 0);
    sub_800C7EE0(packets + 24, 0x005A1E1E, 0xFFABFF77, 0xFFAB0017,
        0x0041FF77, 0x00410017, 0x005A1E1E, 0, 0);
    ordering_table = r_u32(0x80116998);
    w_u32(packets + 4, 1);
    w_u32(packets + 28, 2);
    sub_800C7BB0(ordering_table, packets);
    sub_800C7BB0(r_u32(0x80116998), packets + 24);
    handle_pointer = r_u32(0x80145E98);
    return sub_80086E44(r_u16(handle_pointer), 180, 180, 240);
}

static uint32 sub_80141B9C(uint32 selection)
{
    uint32 current, entry, caption, enabled;
    FUNCTION_MARKER(0x80141B9C, "FULL.MENU.OVL");
    current = r_u32(0x80145DA4);
    entry = 0x801461C0 + 12 * current;
    if (current == 0)
    {
        enabled = sub_800D85BC(5, 0, 0) == 7;
        sf_menu_batch_41.sub_8013F298(entry, enabled, 0);
    }
    else if (current == 1)
    {
        enabled = sub_800396F8() & 255;
        sf_menu_batch_41.sub_8013F298(entry, enabled, 0);
    }
    else
    {
        if (current == 13)
            sub_80086E44(r_u16(r_u32(entry + 8) + 4), 110, 130, 200);
        sub_80086E44(r_u16(r_u32(entry + 8) + 2), 110, 130, 200);
    }
    if (selection == 12)
        selection = 24 - r_u32(0x80145DA4);
    else if (sf_menu_batch_44.sub_80141E44() != 0)
    {
        if ((sint32)selection < 4)
            selection = 13;
        else if ((sint32)selection >= 14)
            selection = 4;
    }
    else if (selection == 3)
        selection = 6 - r_u32(0x80145DA4);
    sf_menu_batch_42.sub_8013FE80(selection);
    current = r_u32(0x80145DA4);
    caption = current == 13 ? 0 : (sint32)current < 4 ? 4 : 7;
    sf_menu_batch_41.sub_8013E9A8(caption, 9);
    current = r_u32(0x80145DA4);
    entry = 0x801461C0 + 12 * current;
    if (current >= 14)
        return current << 2;
    switch (current)
    {
    case 0:
        enabled = sub_800D85BC(5, 0, 0) == 7;
        return sf_menu_batch_41.sub_8013F298(entry, enabled, 1);
    case 1:
        enabled = sub_800396F8() & 255;
        return sf_menu_batch_41.sub_8013F298(entry, enabled, 1);
    case 3:
        return 0x80141DC8;
    case 13:
        return sub_80086E44(r_u16(r_u32(entry + 8)), 240, 140, 140);
    default:
        return sub_80086E44(r_u16(r_u32(entry + 8) + 2), 180, 180, 240);
    }
}

const SF_MENU_BATCH_45 sf_menu_batch_45 =
{
    sub_80144594, sub_80144628, sub_801447DC, sub_801448D0,
    sub_8014497C, sub_80141B9C, sub_80144AF0
};
