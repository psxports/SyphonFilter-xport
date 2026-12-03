#include "game_draft.h"

static uint32 sub_8013F670(uint32 packets)
{
    uint32 last;
    FUNCTION_MARKER(0x8013F670, "FULL.MENU.OVL");
    if (r_u32(packets) != 0)
        sub_800C7BF8(r_u32(0x80116998), packets);
    if (r_u32(packets + 24) != 0)
        sub_800C7BF8(r_u32(0x80116998), packets + 24);
    if (r_u32(packets + 48) != 0)
        sub_800C7BF8(r_u32(0x80116998), packets + 48);
    last = r_u32(packets + 84);
    if (last != 0)
        return sub_800C7BF8(r_u32(0x80116998), packets + 84);
    return last;
}

static uint32 sub_8013F778(void)
{
    FUNCTION_MARKER(0x8013F778, "FULL.MENU.OVL");
    return sub_8014057C(r_u32(0x80145DA4) + 1);
}

static uint32 sub_8013F7A0(void)
{
    uint32 selected, state, actor, info, player, table;
    FUNCTION_MARKER(0x8013F7A0, "FULL.MENU.OVL");
    selected = r_u32(0x80145DA4);
    if (selected >= 13)
        return 0;
    switch (selected)
    {
    case 0:
        w_u8(0x801462AA, 20);
        return sub_8013EF1C(2);
    case 1:
    case 2:
        sub_800177CC(selected - 1);
        return sub_80145418();
    case 3:
        state = r_u32(0x8011699C);
        w_u8(0x80116B24, 0);
        w_u32(state + 28, 255);
        w_u32(state + 24, 255);
        w_u32(state + 16, 255);
        w_u32(state + 20, 0);
        w_u32(state + 36, 255);
        w_u32(state + 32, 0);
        return sub_80145418();
    case 5:
        return sub_80145418();
    case 6:
        player = r_u32(0x80116AB0);
        table = r_u32(0x80115CCC);
        actor = r_u32(table + 76 * player + 52);
        w_u16(r_u32(actor + 24) + 8, 150);
        w_u16(r_u32(actor + 24) + 6, 600);
        info = r_u32(actor + 16);
        if (r_u8(info + 8) == 6)
            sub_80028A98(r_s16(actor + 2));
        return sub_80145418();
    case 8:
        sub_80047C0C();
        return sub_80145418();
    case 12:
        sub_80145418();
        return sub_80017698(1);
    default:
        return 0x8013F8DC;
    }
}

static uint32 sub_8013F948(void)
{
    uint32 selected;
    FUNCTION_MARKER(0x8013F948, "FULL.MENU.OVL");
    selected = r_u32(0x80145DA4);
    if (selected >= 11)
        return 0;
    switch (selected)
    {
    case 0:
        return sub_8013F188(r_u32(0x80145D64), 2, 0, 0x8013F148);
    case 1:
        return sub_8013F188(r_u32(0x80145D68), 2, 0, 0x8013F118);
    case 2:
        w_u8(0x801462AA, sub_800934DC() + 1);
        return sub_8013EF1C(2);
    case 3:
        return sub_8013F188(r_u32(0x80145D60), 2, 0, 0x8013F0D0);
    case 8:
        return sub_8013EF1C(8);
    case 9:
        sub_8013EF1C(12);
        return sf_menu_batch_41.sub_8013EB30(0, 0, 0, 0);
    case 10:
        return sub_8013EF1C(4);
    default:
        return 0x8013FA48;
    }
}

static uint32 sub_8013FA58(void)
{
    uint32 state, kind;
    FUNCTION_MARKER(0x8013FA58, "FULL.MENU.OVL");
    state = r_u32(r_u32(0x80116B9C) + 16);
    kind = r_u8(state + 8);
    if (kind - 1 >= 2)
        return 0;
    if (kind == 8)
        return 0;
    if ((r_u32(state) & 0x3800) != 0)
        return 0;
    return (r_u32(state + 4) & 0x80) == 0;
}

static uint32 sub_8013FD44(void)
{
    FUNCTION_MARKER(0x8013FD44, "FULL.MENU.OVL");
    w_u32(0x800D37F4, r_u32(0x80145DA4) << 24);
    return sub_8013F020();
}

static uint32 sub_8013FD78(void)
{
    uint16 low, high;
    FUNCTION_MARKER(0x8013FD78, "FULL.MENU.OVL");
    low = r_u16(0x8011658C);
    high = r_u16(0x8011658E);
    w_u16(0x80145DA4, low);
    w_u16(0x80145DA6, high);
    return sub_8013F020();
}

static uint32 sub_8013FDB8(sint32 index)
{
    uint32 entry, offset, next;
    FUNCTION_MARKER(0x8013FDB8, "FULL.MENU.OVL");
    if (index >= 0)
    {
        entry = r_u32(0x801462A4) + 12 * (uint32)index;
        do
        {
            if (r_u16(r_u32(entry + 8)) != 0xFFFF)
                break;
            --index;
            entry -= 12;
        } while (index >= 0);
    }
    next = (uint32)index + 1;
    if (index >= 0)
    {
        offset = 12 * (uint32)index;
        do
        {
            entry = r_u32(r_u32(0x801462A4) + offset + 8);
            --index;
            offset -= 12;
            w_u16(entry, 0xFFFF);
        } while (index >= 0);
    }
    sub_80084C30(r_u8(0x80145DA0));
    sub_80084C30(r_u8(0x80145DA3));
    return sub_8014573C(next);
}

static uint32 sub_8013FE80(sint32 selection)
{
    uint32 current, callback, entry, time, deadline;
    sint32 previous;
    uint16 item;
    FUNCTION_MARKER(0x8013FE80, "FULL.MENU.OVL");
    sub_8006BC98(5, 2, 0, 0);
    current = r_u32(0x8014629C);
    callback = r_u32(0x8013DD44 + 4 * current);
    if (callback == 0x8013FE80)
        sf_menu_batch_41.sub_8013E9A8(0, 4);
    time = r_u32(0x801169A4);
    deadline = r_u32(0x80146290);
    if (time >= deadline)
    {
        current = r_u32(0x8014629C);
        previous = r_s32(0x80145DA4);
        if (previous < r_u8(0x801462A8 + current))
        {
            entry = r_u32(0x801462A4) + 12 * (uint32)previous;
            item = r_u16(r_u32(entry + 8));
            if (item != 0xFFFF)
                sub_80086E44(item, 110, 130, 200);
        }
    }
    if (selection == 127)
        return 127;
    current = r_u32(0x8014629C);
    if (selection < 0)
        selection = r_u8(0x801462A8 + current) - 1;
    else if (selection >= r_u8(0x801462A8 + current))
        selection = 0;
    time = r_u32(0x801169A4);
    deadline = r_u32(0x80146290);
    w_u32(0x80145DA4, selection);
    if (time < deadline)
        return (uint32)selection << 1;
    entry = r_u32(0x801462A4) + 12 * (uint32)selection;
    item = r_u16(r_u32(entry + 8));
    if (item == 0xFFFF)
        return sub_8013FDB8(selection);
    sf_menu_batch_41.sub_8013EC20(sub_800864F8(item, 0));
    item = r_u16(r_u32(entry + 8));
    return sub_80086E44(item, 180, 180, 240);
}

const SF_MENU_BATCH_42 sf_menu_batch_42 =
{
    sub_8013F670, sub_8013F778, sub_8013F7A0, sub_8013F948,
    sub_8013FA58, sub_8013FD44, sub_8013FD78, sub_8013FDB8,
    sub_8013FE80
};
