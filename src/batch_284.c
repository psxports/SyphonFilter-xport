#include "game_draft.h"
#include "batch.h"

uint32 sub_80148710(void)
{
    FUNCTION_MARKER(0x80148710u, "FULL.TITLE.OVL");
    sub_801486A8();
    sub_80016094();
    return sub_800CA750();
}

sint32 sub_8014748C(void)
{
    FUNCTION_MARKER(0x8014748Cu, "FULL.TITLE.OVL");
    uint32 index;
    sint32 x, y, width, height;
    uint16 x_bits, y_bits, width_bits, height_bits;
    uint32 left, right, top, bottom;
    for (index = 0u; index < 4u; ++index)
    {
        uint32 current_address = 0x8014B240u + 2u * index;
        uint32 target_address = 0x8014B248u + 2u * index;
        uint32 step_address = 0x8014B250u + 2u * index;
        sint32 step = r_s16(step_address);
        sint32 current = r_s16(current_address);
        sint32 target = r_s16(target_address);
        sint32 speed = step < 0 ? -step : step;
        sint32 distance = current - target;
        if (distance < 0)
            distance = target - current;
        if (distance < speed)
        {
            uint16 destination = r_u16(target_address);
            w_u16(step_address, 0u);
            w_u16(current_address, destination);
        }
        else
        {
            uint32 value = r_u16(current_address);
            uint32 increment = r_u16(step_address);
            w_u16(current_address, value + increment);
        }
    }
    x_bits = r_u16(0x8014B240u);
    y_bits = r_u16(0x8014B242u);
    width_bits = r_u16(0x8014B244u);
    x = (sint16)x_bits >> 6;
    y = (sint16)y_bits >> 6;
    width = (sint16)width_bits >> 6;
    left = x & 0xFFFFu;
    top = (uint32)y << 16;
    right = (x + width) & 0xFFFFu;
    height_bits = r_u16(0x8014B246u);
    w_u32(0x8014B074u, left | top);
    w_u32(0x8014B078u, right | top);
    height = (sint16)height_bits >> 6;
    bottom = (uint32)(y + height) << 16;
    w_u32(0x8014B07Cu, left | bottom);
    w_u32(0x8014B080u, right | bottom);
    return height;
}
