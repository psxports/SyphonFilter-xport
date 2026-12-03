#include "batch.h"

/* original SCUS_942.40 bounds checks, complete MIPS and pseudocode reviewed */

sint32 sub_800E25D4(uint32 first, uint32 second, sint32 margin, uint32 output)
{
    FUNCTION_MARKER(0x800E25D4u, "SCUS_942.40");
    uint32 expansion = margin;
    for (uint32 offset = 0; offset < 12u; offset += 4u)
    {
        uint32 upper = r_u32(second + 16u + offset);
        sint32 first_lower = r_s32(first + offset);
        if ((sint32)(upper + expansion) < first_lower)
        {
            w_u8(output, 0);
            return 0;
        }
        uint32 lower = r_u32(second + offset);
        sint32 first_upper = r_s32(first + 16u + offset);
        if (first_upper < (sint32)(lower - expansion))
        {
            w_u8(output, 0);
            return 0;
        }
    }
    w_u8(output, 1);
    return 0;
}

sint32 sub_800E267C(uint32 first, uint32 second, sint32 margin, uint32 output)
{
    FUNCTION_MARKER(0x800E267Cu, "SCUS_942.40");
    uint32 expansion = margin;
    for (uint32 offset = 0; offset <= 8u; offset += 8u)
    {
        uint32 upper = r_u32(second + 16u + offset);
        sint32 first_lower = r_s32(first + offset);
        if ((sint32)(upper + expansion) < first_lower)
        {
            w_u8(output, 0);
            return 0;
        }
        uint32 lower = r_u32(second + offset);
        sint32 first_upper = r_s32(first + 16u + offset);
        if (first_upper < (sint32)(lower - expansion))
        {
            w_u8(output, 0);
            return 0;
        }
    }
    w_u8(output, 1);
    return 0;
}

sint32 sub_800E26F4(uint32 point, uint32 bounds, sint32 margin, uint32 output)
{
    FUNCTION_MARKER(0x800E26F4u, "SCUS_942.40");
    uint32 expansion = margin;
    for (uint32 offset = 0; offset < 12u; offset += 4u)
    {
        uint32 lower = r_u32(bounds + offset);
        sint32 value = r_s32(point + offset);
        if (value < (sint32)(lower - expansion))
        {
            w_u8(output, 0);
            return 0;
        }
        uint32 upper = r_u32(bounds + 16u + offset);
        if ((sint32)(upper + expansion) < value)
        {
            w_u8(output, 0);
            return 0;
        }
    }
    w_u8(output, 1);
    return 0;
}

static uint32 sf_point_inside_xz_values(uint32 point, const uint32 *native_point, uint32 bounds,
    sint32 margin, uint32 output, uint8 *native_inside)
{
    uint32 expansion = margin;
    uint8 inside = 1;
    for (uint32 offset = 0; offset <= 8u; offset += 8u)
    {
        uint32 lower = r_u32(bounds + offset);
        sint32 value = native_point ? (sint32)native_point[offset / 4] : r_s32(point + offset);
        if (value < (sint32)(lower - expansion))
        {
            inside = 0;
            break;
        }
        uint32 upper = r_u32(bounds + 16u + offset);
        if ((sint32)(upper + expansion) < value)
        {
            inside = 0;
            break;
        }
    }
    if (native_inside)
        *native_inside = inside;
    else
        w_u8(output, inside);
    return 0;
}

sint32 sub_800E279C(uint32 point, uint32 bounds, sint32 margin, uint32 output)
{
    FUNCTION_MARKER(0x800E279Cu, "SCUS_942.40");
    return sf_point_inside_xz_values(point, NULL, bounds, margin, output, NULL);
}

uint32 sf_point_inside_xz_native(const uint32 point[4], uint32 bounds, sint32 margin, uint8 *inside)
{
    return sf_point_inside_xz_values(0, point, bounds, margin, 0, inside);
}
