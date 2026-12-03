#include "game_draft.h"

uint32 sub_8014D5A0(void)
{
    char text[96];
    uint32 descriptor, first, second, total = 0, cursor, result;
    uint8 window;
    sint32 count, index;
    uint16 item;
    FUNCTION_MARKER(0x8014D5A0, "FULL.INIT.OVL");
    sub_80044848(6);
    window = sub_80084998(-155, -90, 310, 170);
    w_u8(0x80115F16, window);
    sub_80084DD0(window, 110, 130, 200);
    descriptor = r_u32(0x801168D4);
    first = r_u32(descriptor);
    second = r_u32(descriptor + 4);
    sf_sprintf_two_strings_native(text, 0x8014C2B4, first, second);
    sf_text_add_native(r_u8(0x80115F16), text, -1, 0);
    result = r_u32(0x801164B0);
    if (!result)
        return result;
    descriptor = r_u32(0x801168D4);
    count = r_s32(descriptor + 12);
    if (count >= 3)
        count = 2;
    for (index = 0; index < count; ++index)
    {
        descriptor = r_u32(0x801168D4);
        first = r_u32(descriptor + 16);
        first = r_u32(first + 4 * index);
        total += sub_800EC8A4(first);
    }
    cursor = r_u32(0x801164B0);
    sub_800848D4(cursor, total);
    result = count <= 0;
    for (index = 0; index < count;)
    {
        descriptor = r_u32(0x801168D4);
        window = r_u8(0x80115F16);
        first = r_u32(descriptor + 16);
        first = r_u32(first + 4 * index);
        ++index;
        item = sub_8008582C(window, first, -1, (sint32)cursor);
        cursor += 44u * sub_800862DC(item, 0);
        result = index < count;
    }
    w_u32(0x801164B0, cursor);
    return result;
}
