#include "batch.h"

sint32 sub_800591FC(sint32 mode)
{
    uint32 result, origin, entity = 0, selected = 0, state, flags, distance;
    uint32 nearby = 1, mask = (uint32)mode + 1u;
    sint32 cursor, candidate, variant;
    FUNCTION_MARKER(0x800591FCu, "SCUS_942.40");
    result = r_u8(0x8011691Cu) & mask;
    if (result)
        return (sint32)result;
    state = r_u32(0x801169D8u + 4u * (uint32)mode);
    w_u16(0x8011690Eu, 0);
    origin = r_u32(state + 12u);
    for (cursor = 0; cursor < 6; ++cursor)
    {
        candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
        if (candidate >= 0)
        {
            w_u16(0x8011690Eu, (uint16)(cursor + 1));
            break;
        }
    }
    while (candidate >= 0)
    {
        entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)candidate + 52u);
        if (r_s16(r_u32(entity + 24u) + 8u) > 0 && r_u8(r_u32(entity + 28u) + 72u))
        {
            sf_spatial_distance_guest_native(r_u32(entity + 12u), origin, &distance);
            if ((sint32)distance < 2560)
            {
                state = r_u32(entity + 28u);
                flags = r_u32(state + 32u);
                w_u8(state + 69u, 0);
                w_u32(state + 32u, (flags | 0x00200000u) & 0xFFFBFFFFu);
                sub_80059108((sint32)entity);
                if ((sint32)distance < 640)
                {
                    --nearby;
                    selected = entity;
                }
            }
        }
        cursor = r_s16(0x8011690Eu);
        candidate = -1;
        for (; cursor < 6; ++cursor)
        {
            candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
            if (candidate >= 0)
            {
                w_u16(0x8011690Eu, (uint16)(cursor + 1));
                break;
            }
        }
    }
    result = r_u8(0x8011691Cu);
    w_u8(0x80116961u, 0);
    result |= mask;
    w_u8(0x8011691Cu, (uint8)result);
    if (mode || !selected)
        return (sint32)result;
    result = (uint32)randPSX() & 1u;
    if (result)
        return (sint32)result;
    state = r_u32(selected + 28u);
    flags = r_u8(state + 82u);
    if (!flags)
    {
        result = r_u16(entity + 2u);
        variant = result & 1u;
    }
    else
    {
        result = 1;
        variant = flags == 1u ? 2 : -1;
    }
    if (variant < 0)
        return (sint32)result;
    if ((sint32)nearby < 0)
        result = variant == 2 ? 433u : (uint32)variant + 445u;
    else
    {
        if (nearby)
            return 2;
        result = ((uint32)randPSX() & 1u) ? (uint32)variant + 386u : (uint32)variant + 449u;
    }
    return sub_8006C620(result, (sint32)selected, 0);
}
