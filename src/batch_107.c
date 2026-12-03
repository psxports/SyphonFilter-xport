#include "batch.h"

static sint32 sf_impact_smoke_values(sint32 identity, uint32 position, const uint32 *native_position)
{
    uint32 bounds[4], velocity[4], axis, value, row, effect;
    sint32 special = 0, count, mode;
    for (axis = 0u; axis < 4u; ++axis)
        bounds[axis] = r_u32(0x80011F70u + 4u * axis);
    for (axis = 0u; axis < 4u; ++axis)
        velocity[axis] = r_u32(0x80011F80u + 4u * axis);
    if (identity != 666)
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        value = r_u32(row);
        special = r_s16(r_u32(0x80116B98u) + 20u * value) == 3;
    }
    if (native_position)
        sf_effect_origin_native(native_position);
    else
        sub_8004C354(position);
    sub_8004C5F0(16, 0xA08282u);
    w_u32(0x8011697Cu, 0x692u);
    mode = special + 3;
    sf_effect_velocity_native(velocity, 0x1FFF, mode);
    count = special * 8 + 8;
    effect = sub_8004C0E8(count, 0);
    if (effect)
    {
        w_u8(effect + 35u, 3u);
        value = native_position ? native_position[1] : r_u32(position + 4u);
        w_u16(effect + 26u, 0xF000u);
        w_u32(effect + 44u, 7u);
        w_u32(effect + 48u, 3u);
        w_u16(effect + 28u, value - 32u);
        sub_8004C7B0((sint32)effect, count);
    }
    if (native_position)
        sf_effect_bounds_native(native_position, bounds);
    else
        sf_effect_bounds_guest_native(position, bounds);
    w_u32(0x8011697Cu, 0x630u);
    sf_effect_velocity_native(velocity, 0x1FFF, mode);
    sub_8004C654(4, 0xFFFFFF);
    effect = sub_8004C0E8(count, 0);
    if (effect)
    {
        w_u8(effect + 35u, 3u);
        w_u32(effect + 44u, 7u);
        w_u16(effect + 28u, 0u);
        w_u16(effect + 26u, 0u);
        w_u32(effect + 48u, 3u);
        sub_8004C7B0((sint32)effect, count);
    }
    return (sint32)effect;
}

sint32 sub_80050ED8(sint32 identity, uint32 position)
{
    FUNCTION_MARKER(0x80050ED8u, "SCUS_942.40");
    return sf_impact_smoke_values(identity, position, NULL);
}

sint32 sf_impact_smoke_native(sint32 identity, const uint32 position[4])
{
    return sf_impact_smoke_values(identity, 0, position);
}

sint32 sub_800510E4(sint32 identity, uint32 position)
{
    FUNCTION_MARKER(0x800510E4u, "SCUS_942.40");
    return sub_80050ED8(identity, position);
}

static sint32 sf_impact_burst_values(sint32 unused, uint32 position, uint32 velocity, const uint32 *native_position, const uint32 *native_velocity)
{
    uint32 effect;
    if (native_position)
        sf_effect_origin_native(native_position);
    else
        sub_8004C354(position);
    sub_8004C654(20, 0x50B4FF);
    w_u32(0x8011697Cu, 48u);
    if (native_velocity)
        sf_effect_inward_velocity_native((const sint32 *)native_velocity, 0x7FFF, 3);
    else
        sub_8004C758(velocity, 0x7FFF, 3);
    effect = sub_8004C0E8(20, 0);
    if (effect)
    {
        w_u8(effect + 35u, 3u);
        w_u16(effect + 26u, 0xF000u);
        w_u32(effect + 44u, 7u);
        w_u16(effect + 28u, 0u);
        w_u32(effect + 48u, 3u);
        sub_8004C7B0((sint32)effect, 20);
    }
    return (sint32)effect;
}

sint32 sub_80051104(sint32 unused, uint32 position, uint32 velocity)
{
    FUNCTION_MARKER(0x80051104u, "SCUS_942.40");
    return sf_impact_burst_values(unused, position, velocity, NULL, NULL);
}

sint32 sf_impact_burst_native(uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction)
{
    return sf_impact_burst_values(0, position, direction, native_position, native_direction);
}
