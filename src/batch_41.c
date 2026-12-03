#include "game_draft.h"

static uint32 sub_8013E9A8(uint32 first, uint32 second)
{
    char text[40];
    uint32 stored, buffer, used, end, first_name, second_name;
    uint16 item;
    uint8 window;
    FUNCTION_MARKER(0x8013E9A8, "FULL.MENU.OVL");
    stored = r_u32(0x801463CC);
    if (stored == first)
    {
        stored = r_u32(0x801463D0);
        if (stored == second)
            return stored;
    }
    w_u32(0x801463CC, first);
    window = r_u8(0x80145DA2);
    w_u32(0x801463D0, second);
    if (window != 255)
    {
        if (first == 9)
            sub_80084BD8(window);
        else
            sub_80084C30(window);
    }
    if (first == 9)
        return 9;
    if (second == 9)
        sf_strcpy_guest_native(text, r_u32(0x80145D30 + 4 * first));
    else
    {
        first_name = r_u32(0x80145D30 + 4 * first);
        second_name = r_u32(0x80145D30 + 4 * second);
        sf_sprintf_two_strings_native(text, 0x8013DD78, first_name, second_name);
    }
    window = r_u8(0x80145DA2);
    buffer = r_u32(0x80146458);
    sub_80084CC0(window, 0);
    item = sf_text_add_native(r_u8(0x80145DA2), text, -1, (sint32)buffer);
    sub_800861AC(item, 1);
    used = sub_800862DC(item, 1);
    end = r_u32(0x80146458) + 1100;
    buffer += 44 * used;
    if (end < buffer)
        return sub_800DDC34(1, 0, 0x8013DD84, 1159);
    return 0;
}

static uint32 sub_8013EB30(uint32 x, uint32 y, uint32 width, uint32 height)
{
    sint32 target_x, target_y, previous_x, previous_y;
    sint32 target_width, target_height, previous_width, previous_height;
    sint32 dx, dy, dw, dh;
    FUNCTION_MARKER(0x8013EB30, "FULL.MENU.OVL");
    w_u32(0x8014646C, ((x << 6) & 0xFFFF) | (y << 22));
    target_x = r_s16(0x8014646C);
    previous_x = r_s16(0x80146474);
    target_y = r_s16(0x8014646E);
    previous_y = r_s16(0x80146476);
    w_u32(0x80146470, ((width << 6) & 0xFFFF) | (height << 22));
    dx = target_x - previous_x;
    dy = target_y - previous_y;
    target_width = r_s16(0x80146470);
    previous_width = r_s16(0x80146478);
    target_height = r_s16(0x80146472);
    previous_height = r_s16(0x8014647A);
    dw = target_width - previous_width;
    dh = target_height - previous_height;
    w_u16(0x8014647C, dx / 4);
    w_u16(0x8014647E, dy / 4);
    w_u16(0x80146480, dw / 4);
    dh /= 4;
    w_u16(0x80146482, dh);
    return dh;
}

static uint32 sub_8013EC20(uint32 rectangle)
{
    sint32 x, y, width, height;
    FUNCTION_MARKER(0x8013EC20, "FULL.MENU.OVL");
    x = r_s16(rectangle);
    y = r_s16(rectangle + 2);
    width = r_s16(rectangle + 4);
    height = r_s16(rectangle + 6);
    return sub_8013EB30(x - 3, y - 2, width + 6, height + 4);
}

static uint32 sub_8013F0D0(void)
{
    uint16 flags;
    FUNCTION_MARKER(0x8013F0D0, "FULL.MENU.OVL");
    sub_80145418();
    sub_80044848(0);
    flags = r_u16(0x8012D69E);
    w_u16(0x8012D69E, flags & 0xFFFE);
    return sub_80016184(5);
}

static uint32 sub_8013F118(void)
{
    FUNCTION_MARKER(0x8013F118, "FULL.MENU.OVL");
    sub_80145418();
    sub_80044848(0);
    return sub_80017778();
}

static uint32 sub_8013F298(uint32 owner, uint32 first_selected, uint32 focused)
{
    uint16 item;
    FUNCTION_MARKER(0x8013F298, "FULL.MENU.OVL");
    if (focused != 0)
    {
        if (first_selected != 0)
        {
            sub_80086E44(r_u16(r_u32(owner + 8) + 2), 140, 240, 140);
            sub_80086E44(r_u16(r_u32(owner + 8) + 4), 160, 90, 90);
            item = r_u16(r_u32(owner + 8) + 2);
        }
        else
        {
            sub_80086E44(r_u16(r_u32(owner + 8) + 2), 90, 160, 90);
            sub_80086E44(r_u16(r_u32(owner + 8) + 4), 240, 140, 140);
            item = r_u16(r_u32(owner + 8) + 4);
        }
        return sub_8013EC20(sub_800864F8(item, 0));
    }
    if (first_selected != 0)
    {
        sub_80086E44(r_u16(r_u32(owner + 8) + 2), 90, 160, 90);
        return sub_80086E44(r_u16(r_u32(owner + 8) + 4), 100, 60, 60);
    }
    sub_80086E44(r_u16(r_u32(owner + 8) + 2), 60, 100, 60);
    return sub_80086E44(r_u16(r_u32(owner + 8) + 4), 160, 90, 90);
}

static uint32 sub_8013F3C4(uint32 packets, uint32 y, sint32 width, uint32 endpoint)
{
    uint32 index, line, quad, y_bits, left, right, end_x, start;
    sint32 half_width;
    uint8 flags;
    FUNCTION_MARKER(0x8013F3C4, "FULL.MENU.OVL");
    half_width = width / 2;
    y_bits = (y - 5) << 16;
    left = (0 - (uint32)half_width - 57) & 0xFFFF;
    right = ((uint32)half_width - 57) & 0xFFFF;
    for (index = 0; index < 2; ++index)
    {
        line = packets + 24 * index;
        start = (index == 0 ? left : right) | y_bits;
        end_x = (endpoint - (uint32)half_width - 57) & 0xFFFF;
        sub_800C8148(line, 0x00C8826E, start, end_x | y_bits);
        flags = r_u8(line + 15);
        w_u32(line + 4, 5);
        w_u8(line + 15, flags | 2);
        sub_800C7BB0(r_u32(0x80116998), line);
    }
    y_bits = (y - 5) << 16;
    for (index = 0; index < 2; ++index)
    {
        quad = packets + 48 + 36 * index;
        sub_800C7CEC(quad, 0x00C8826E, 0, 0, 0, 0);
        flags = r_u8(quad + 15);
        w_u32(quad + 4, index + 3);
        w_u8(quad + 15, flags | 2);
        sub_800C7BB0(r_u32(0x80116998), quad);
        sub_8003B138(quad, end_x | y_bits, 2 * index + 3, index + 1);
    }
    return 0;
}

static uint32 sub_8013F558(uint32 packets, uint32 selected)
{
    uint32 color;
    uint8 flags, retained;
    FUNCTION_MARKER(0x8013F558, "FULL.MENU.OVL");
    color = selected != 0 ? 0x00F0B4B4 : 0x00C8826E;
    w_u32(packets + 12, color | 0x40000000);
    flags = r_u8(packets + 15);
    flags = selected == 0 ? flags | 2 : flags & 0xFD;
    w_u8(packets + 15, flags);
    w_u32(packets + 36, color | 0x40000000);
    flags = r_u8(packets + 39);
    w_u8(packets + 39, flags | 2);
    retained = r_u8(packets + 63);
    w_u32(packets + 96, color | 0x28000000);
    w_u8(packets + 63, retained | 2);
    flags = r_u8(packets + 99);
    flags = selected == 0 ? flags | 2 : flags & 0xFD;
    w_u8(packets + 99, flags);
    return flags;
}

static uint32 sub_8013F5FC(uint32 packets, uint32 delta)
{
    uint32 x, y, packed;
    FUNCTION_MARKER(0x8013F5FC, "FULL.MENU.OVL");
    x = r_s16(packets + 16);
    y = r_s16(packets + 18);
    x += delta;
    packed = (x & 0xFFFF) | (y << 16);
    w_u16(packets + 20, x);
    w_u16(packets + 44, x);
    sub_8003B138(packets + 48, packed, 3, 1);
    return sub_8003B138(packets + 84, packed, 5, 2);
}

const SF_MENU_BATCH_41 sf_menu_batch_41 =
{
    sub_8013E9A8, sub_8013EB30, sub_8013EC20, sub_8013F0D0,
    sub_8013F118, sub_8013F298, sub_8013F3C4, sub_8013F558,
    sub_8013F5FC
};
