#include "batch.h"

static sint32 sf_effect_ray_values(sint32 unused, uint32 position, sint32 direction, sint32 colour, const uint32 *native_position, const sint32 *native_direction)
{
    sint32 normalized[3];
    uint32 effect, frame;
    normalized[0] = (native_direction ? native_direction[0] : r_s32((uint32)direction));
    normalized[1] = (native_direction ? native_direction[1] : r_s32((uint32)direction + 4u));
    normalized[2] = (native_direction ? native_direction[2] : r_s32((uint32)direction + 8u));
    sf_vector_normalize_native(normalized);
    if (native_position)
        sf_effect_origin_native(native_position);
    else
        sub_8004C354(position);
    frame = r_u32(0x801169A4u);
    sub_8004C654((sint32)((frame & 1u) | 4u), colour);
    w_u32(0x8011697Cu, 32u);
    sf_effect_inward_velocity_native(normalized, 0x7FFF, 0);
    effect = sub_8004C0E8(8, 0);
    if (effect)
    {
        w_u8(effect + 35u, 3u);
        w_u32(effect + 44u, 7u);
        w_u16(effect + 28u, 0u);
        w_u16(effect + 26u, 0u);
        w_u32(effect + 48u, 3u);
        sub_8004C7B0((sint32)effect, 8);
    }
    return (sint32)effect;
}

sint32 sub_80050D1C(sint32 unused, uint32 position, sint32 direction, sint32 colour)
{
    FUNCTION_MARKER(0x80050D1Cu, "SCUS_942.40");
    return sf_effect_ray_values(unused, position, direction, colour, NULL, NULL);
}

uint32 sf_effect_ray_native(sint32 unused, const uint32 position[4], uint32 direction, uint32 colour)
{
    return (uint32)sf_effect_ray_values(unused, 0, (sint32)direction, (sint32)colour, position, NULL);
}

uint32 sf_effect_ray_guest_native(sint32 unused, uint32 position, const sint32 direction[3], sint32 colour)
{
    return (uint32)sf_effect_ray_values(unused, position, 0, colour, NULL, direction);
}

uint32 sf_effect_ray_vectors_native(sint32 unused, const uint32 position[4], const sint32 direction[3], sint32 colour)
{
    return (uint32)sf_effect_ray_values(unused, 0, 0, colour, position, direction);
}

static uint32 sf_projectile_trail_core(uint32 position, const uint32 native_position[4])
{
    uint32 velocity[4], bounds[4], axis, value, colour, effect;
    for (axis = 0u; axis < 4u; ++axis)
        velocity[axis] = r_u32(0x80011F60u + 4u * axis);
    for (axis = 0u; axis < 4u; ++axis)
        bounds[axis] = r_u32(0x80011F70u + 4u * axis);
    if (native_position)
        sf_effect_bounds_native(native_position, bounds);
    else
        sf_effect_bounds_guest_native(position, bounds);
    value = ((uint32)sub_800EC8F4() & 63u) + 100u;
    colour = ((value << 16) + (value << 8)) | value;
    sub_8004C654(3, colour);
    w_u32(0x8011697Cu, 0x430u);
    sf_effect_velocity_native(velocity, 511, 0);
    effect = sub_8004C0E8(4, 0);
    if (!effect)
        return 0u;
    w_u8(effect + 35u, 8u);
    w_u16(effect + 28u, 0u);
    w_u16(effect + 26u, 0u);
    w_u32(effect + 44u, 9u);
    w_u32(effect + 48u, 0u);
    sub_8004C7B0((sint32)effect, 4);
    w_u8(effect + 36u, 3u);
    return 3u;
}

uint32 sub_80050DD4(uint32 position)
{
    FUNCTION_MARKER(0x80050DD4, "SCUS_942.40");
    return sf_projectile_trail_core(position, NULL);
}

uint32 sf_projectile_trail_native(const uint32 position[4])
{
    return sf_projectile_trail_core(0, position);
}

uint32 sf_effect_ray_mixed_native(sint32 source, uint32 position, uint32 direction, sint32 colour, const uint32 *native_position, const uint32 *native_direction)
{
    return (uint32)sf_effect_ray_values(source, position, (sint32)direction, colour, native_position, (const sint32 *)native_direction);
}
