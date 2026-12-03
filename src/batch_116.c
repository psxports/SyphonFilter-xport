#include "batch.h"

uint32 sub_8005BB74(uint32 actor)
{
    uint32 target, state, result, row, category, flags, graph, offset, random;
    uint32 y, origin_y, value, player;
    sint32 identity;
    FUNCTION_MARKER(0x8005BB74u, "SCUS_942.40");
    target = r_u32(0x801169DCu);
    result = r_u8(target);
    state = r_u32(actor + 28u);
    if (!result)
        return result;
    result = r_u8(state + 76u);
    if (result)
        return result;
    result = r_u32(r_u32(actor + 16u)) & 0x01000000u;
    if (result)
        return result;
    if (sub_8005BA6C((sint32)actor) < 0)
    {
        identity = r_s16(actor + 2u);
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        category = r_u8(row + 36u);
        if (category)
        {
            if (category == 19u)
                goto restore;
        }
        else if ((r_u32(row + 36u) & 0x3000u) == 0x1000u)
            goto restore;
        identity = r_s16(actor + 2u);
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        category = r_u8(row + 36u);
        if (category)
        {
            if (category == 20u)
                goto restore;
            result = 20;
        }
        else
        {
            flags = r_u32(row + 36u) & 0x3000u;
            if (flags == 0x2000u)
                goto restore;
            result = 0x2000u;
        }
        w_u16(state + 48u, 0);
        return result;
 restore:
        identity = r_s16(actor + 2u);
        value = r_u16(0x80116926u);
        result = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        w_u8(result + 36u, (uint8)value);
        w_u16(state + 48u, 0);
        return result;
    }
    w_u16(0x80116B02u, r_u16(actor + 2u));
    w_u8(state + 65u, 0);
    y = r_u32(0x80127DACu);
    origin_y = r_u32(0x8011E664u);
    if ((sint32)(y - origin_y) >= 640)
        w_u32(0x80127DACu, y + 128u);
    else
    {
        random = (uint32)randPSX();
        value = r_u32(0x8011E650u);
        w_u32(0x80127DA8u, value + (random & 63u) - 31u);
        random = (uint32)randPSX();
        value = r_u32(0x8011E658u);
        w_u32(0x80127DB0u, value + (random & 63u) - 31u);
    }
    identity = r_s16(actor + 2u);
    target = r_u32(0x801169DCu);
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    flags = r_u32(row + 36u) & 0x3000u;
    graph = r_u32(0x80116798u);
    w_u32(target + 4u, flags == 0x2000u ? 20 : 19);
    sub_8005B438(graph, actor, 0x80127DA8u, state);
    sub_80028F3C(r_s16(actor + 2u), 59);
    w_u32(state + 36u, r_u32(0x80116A88u));
    sub_8005AD04((sint32)actor, 1);
    random = (uint32)randPSX();
    identity = r_s16(actor + 2u);
    player = r_u32(0x80116AB0u);
    if ((uint32)identity == player)
        offset = r_u32(0x80115FB8u) << 5;
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        category = r_u8(row + 36u);
        offset = category << 5;
        if (!category)
        {
            flags = r_u32(row + 36u) & 0x3000u;
            offset = flags == 0x1000u ? 608u : flags == 0x2000u ? 640u : 0;
        }
    }
    value = r_u32(0x8010C398u + offset);
    result = (random & 31u) + 20u;
    w_u8(state + 65u, 0);
    w_u8(state + 76u, (uint8)(((value >> 26) & 31u) + result));
    return result;
}
