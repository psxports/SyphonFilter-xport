#include "batch.h"

static uint32 sf_menu_pulse_color(uint32 first, uint32 second, uint32 weight)
{
    uint32 channel, color = 0;
    for (channel = 0; channel < 3; ++channel)
    {
        uint32 shift = channel * 8;
        uint32 mixed = weight * ((first >> shift) & 255u)
            + (256u - weight) * ((second >> shift) & 255u);
        color |= ((uint32)((sint32)mixed >> 8) & 255u) << shift;
    }
    return color;
}

uint32 sub_8013E664(void)
{
    FUNCTION_MARKER(0x8013E664, "FULL.MENU.OVL");
    return sub_8013E66C(r_s32(0x80145DA4));
}

uint32 sub_8013E66C(sint32 selection)
{
    uint32 frame, weight, color, current, packets, record, delta, index;
    uint32 descriptor, node, phase, center;
    sint32 level, x, y;
    FUNCTION_MARKER(0x8013E66C, "FULL.MENU.OVL");
    frame = r_u32(0x801169A4);
    weight = (uint32)((sint32)((uint32)sub_800EA474((sint32)(frame << 8)) + 4096u) >> 5);
    if (selection <= 0)
    {
        color = sf_menu_pulse_color(0x005CFFFFu, 0x00005CFFu, weight);
        packets = r_u32(0x80146484);
        w_u32(packets + 12u, color | 0x28000000u);
        return 0x28000000u;
    }
    color = sf_menu_pulse_color(0x005C5CFFu, 0x0000FFFFu, weight);
    frame = r_u32(0x801169A4);
    current = r_u32(0x80145DA4);
    packets = r_u32(0x80146488);
    w_u32(packets + 72u * current - 60u, color | 0x28000000u);
    weight = (uint32)((sint32)((uint32)sub_800EA474((sint32)(frame << 8)) + 4096u) >> 5);
    color = sf_menu_pulse_color(0x00A4A45Cu, 0x00C05C00u, weight);
    packets = r_u32(0x80146484);
    current = r_u32(0x80145DA4);
    w_u32(packets + 12u, color | 0x28000000u);
    if (current)
    {
        level = r_s16(0x80130C88);
        record = r_u32(0x80145DB4u + 12u * current);
        delta = record - 0x8014640Au;
        index = (uint32)((sint32)((uint32)((sint32)delta >> 1) + (delta >> 31)) >> 1);
        descriptor = r_u32(0x801460E0u + ((uint32)level << 2)) + (index << 2);
    }
    else
        descriptor = 0x801460DCu;
    current = r_u32(0x80145DA4);
    packets = r_u32(0x80146488);
    node = r_u32(packets + 72u * current - 72u);
    if (!node)
        return 0;
    frame = r_u32(0x801169A4);
    x = r_s8(descriptor + 2u) - 57;
    y = r_s8(descriptor + 3u) - 5;
    center = ((uint32)x & 65535u) | ((uint32)y << 16);
    phase = (frame >> 1) & 3u;
    phase = phase < 2 ? phase + 1u : 5u - phase;
    current = r_u32(0x80145DA4);
    packets = r_u32(0x80146488);
    return sub_8003B138(packets + 72u * current - 72u, (sint32)center, (sint16)phase, phase);
}
