#include "game_draft.h"

uint32 sub_8006B818(void)
{
    FUNCTION_MARKER(0x8006B818, "SCUS_942.40");
    return r_u8(0x80116023);
}

static uint32 sub_80140DB4(uint32 selection)
{
    uint32 packets, upper, result;
    FUNCTION_MARKER(0x80140DB4, "FULL.MENU.OVL");
    packets = r_u32(0x80146460);
    if (selection >= 31)
        return 0;
    sub_8006BC98(5, 2, 0, 0);
    upper = (5 * selection - 85) << 16;
    result = upper | 31;
    w_u32(0x80145DA4, selection);
    w_u32(packets + 16, upper | 0xFF6F);
    w_u32(packets + 20, result);
    return result;
}

static uint32 sub_80140E2C(uint32 previous_result)
{
    FUNCTION_MARKER(0x80140E2C, "FULL.MENU.OVL");
    return previous_result;
}

static uint32 sub_80140FC4(void)
{
    uint32 index;
    FUNCTION_MARKER(0x80140FC4, "FULL.MENU.OVL");
    for (index = 0; index < 3; ++index)
        sf_menu_batch_42.sub_8013F670(r_u32(0x80146460) + 120 * index);
    return 0;
}

static uint32 sub_8014118C(void)
{
    uint32 first, second, value, result;
    FUNCTION_MARKER(0x8014118C, "FULL.MENU.OVL");
    first = r_u32(0x80146460);
    second = first + 24;
    sub_800C7BF8(r_u32(0x80116998), first);
    sub_800C7BF8(r_u32(0x80116998), second);
    value = r_s8(0x800D37F7);
    result = (value << 16) + (value << 8) + value;
    w_u32(0x800D37F4, result);
    return result;
}

static uint32 sub_801411F8(void)
{
    uint32 index, old_x, old_y, selected_x, selected_y, offset_x, offset_y;
    uint32 delta_x, delta_y, result;
    uint32 ordering_table, packet;
    uint16 flags;
    FUNCTION_MARKER(0x801411F8, "FULL.MENU.OVL");
    sub_80044848(4);
    ordering_table = r_u32(0x80116998);
    packet = r_u32(0x8014648C);
    sub_800C7BF8(ordering_table, packet);
    for (index = 0; index < 6; ++index)
        sub_80086E44(r_u16(0x80146490 + 2 * index), 110, 130, 200);
    old_x = r_u16(0x8011658C);
    selected_x = r_u16(0x80145DA4);
    offset_x = r_u16(0x8012C7B0);
    old_y = r_u16(0x8011658E);
    selected_y = r_u16(0x80145DA6);
    delta_x = old_x - selected_x;
    delta_y = old_y - selected_y;
    w_u16(0x8012C7B0, offset_x - delta_x);
    offset_y = r_u16(0x8012C7B2);
    flags = r_u16(0x8012D69E);
    result = offset_y - delta_y;
    w_u16(0x8012C7B2, result);
    w_u16(0x8011658C, selected_x);
    w_u16(0x8011658E, selected_y);
    w_u16(0x8012D69E, flags & 0xFFFE);
    return result;
}

static uint32 sub_801412E4(void)
{
    sint32 state;
    FUNCTION_MARKER(0x801412E4, "FULL.MENU.OVL");
    state = r_s16(0x80145DAA);
    if (state != 0)
        return state;
    w_u16(0x80145DA8, 0xFFFF);
    sub_80082724();
    if (r_s16(0x80145DAA) != 0)
        w_u16(0x80145DA8, 6);
    return 6;
}

static uint32 sub_80141338(void)
{
    uint32 flags;
    FUNCTION_MARKER(0x80141338, "FULL.MENU.OVL");
    flags = sub_8005A688() != 0 ? 16 : 0;
    if (r_u32(0x80115FE8) != 0)
        flags |= 0x400;
    if (r_u8(0x80115C8A) == 0)
        flags |= 0x80;
    if (r_u32(0x801164B4) != 0)
        flags |= 0x200;
    if (r_u32(0x80115FF0) != 0)
        flags |= 0x800;
    return flags;
}

static uint32 sub_801413BC(sint32 selection)
{
    uint32 flags, current, entry, bit;
    FUNCTION_MARKER(0x801413BC, "FULL.MENU.OVL");
    flags = sub_80141338();
    current = r_u32(0x80145DA4);
    entry = 0x80145E9C + 12 * current;
    if (r_u32(entry) == 3)
    {
        bit = 1u << (current & 31);
        sf_menu_batch_41.sub_8013F298(entry, (flags & bit) == bit, 0);
    }
    sf_menu_batch_42.sub_8013FE80(selection);
    sf_menu_batch_41.sub_8013E9A8(0, 4);
    current = r_u32(0x80145DA4);
    entry = 0x80145E9C + 12 * current;
    if (r_u32(entry) == 3)
    {
        bit = 1u << (current & 31);
        return sf_menu_batch_41.sub_8013F298(entry, (flags & bit) == bit, 1);
    }
    return 1;
}

static uint32 sub_8014167C(sint32 selection)
{
    sint32 current;
    uint32 entry, selected;
    uint8 enabled, channel;
    FUNCTION_MARKER(0x8014167C, "FULL.MENU.OVL");
    current = r_s32(0x80145DA4);
    entry = 0x80146028 + 12 * (uint32)current;
    if (current >= 4)
    {
        if (current < 7)
        {
            sf_menu_batch_41.sub_8013F558(r_u32(0x80146460) + 120 * ((uint32)current - 4), 0);
            channel = sub_800C5D28();
            if (channel < 10)
                sub_8006CF48(10);
        }
        else if (current == 7)
        {
            enabled = sub_8006B818();
            sf_menu_batch_41.sub_8013F298(entry, enabled, 0);
        }
    }
    sf_menu_batch_42.sub_8013FE80(selection);
    if (selection == 127)
        return 127;
    selected = r_u32(0x80145DA4);
    if (selected - 4 < 4)
        sf_menu_batch_41.sub_8013E9A8(4, 9);
    else
        sf_menu_batch_41.sub_8013E9A8(0, 4);
    current = r_s32(0x80145DA4);
    entry = 0x80146028 + 12 * (uint32)current;
    if (current >= 4 && current < 7)
    {
        sf_menu_batch_41.sub_8013F558(r_u32(0x80146460) + 120 * ((uint32)current - 4), 1);
        return sub_8006C12C(0);
    }
    if (current == 7)
    {
        enabled = sub_8006B818();
        sf_menu_batch_41.sub_8013F298(entry, enabled, 1);
        return sub_8006C12C(0);
    }
    return sf_menu_batch_40.sub_8013DF54();
}

static uint32 sub_8014191C(void)
{
    uint8 active;
    FUNCTION_MARKER(0x8014191C, "FULL.MENU.OVL");
    sub_8006C12C(0);
    sub_8006BE10(1, 0);
    active = sub_8006C180();
    if (active != 0)
        return sub_8006C7CC();
    return active;
}

static uint32 sub_80141964(void)
{
    uint32 deadline, time, interval;
    uint8 active;
    FUNCTION_MARKER(0x80141964, "FULL.MENU.OVL");
    sub_8006C12C(0);
    deadline = r_u32(0x801464B0);
    time = r_u32(0x801169A4);
    if (time < deadline)
        return 1;
    active = sub_8006C180();
    if (active != 0)
        return active;
    sub_8006BE10(1, 0);
    sub_8006C620(166, 0, 0);
    interval = (r_u32(0x8010C3B8) >> 26) & 31;
    time = r_u32(0x801169A4);
    w_u32(0x801464B0, time + interval);
    return interval;
}

const SF_MENU_BATCH_43 sf_menu_batch_43 =
{
    sub_80140DB4, sub_80140E2C, sub_80140FC4, sub_8014118C,
    sub_801411F8, sub_801412E4, sub_80141338, sub_801413BC,
    sub_8014167C, sub_8014191C, sub_80141964
};
