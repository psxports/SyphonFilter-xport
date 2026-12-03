#include "batch.h"

static void sf_impact_repeat_values(uint32 position, sint32 size, sint32 colour, sint32 count, const uint32 *native_position)
{
    sint32 index;
    uint32 effect;
    for (index = 0; index < count; ++index)
    {
        effect = native_position ? sf_impact_particle_native(native_position, size, colour) : sub_8005123C(position, size, colour);
        if (effect) w_u8(effect + 39u, (uint32)index);
    }
}

void sub_800513AC(uint32 position, sint32 size, sint32 colour, sint32 count)
{
    FUNCTION_MARKER(0x800513ACu, "SCUS_942.40");
    sf_impact_repeat_values(position, size, colour, count, NULL);
}

void sf_impact_repeat_native(const uint32 position[3], sint32 size, sint32 colour, sint32 count)
{
    sf_impact_repeat_values(0, size, colour, count, position);
}

static sint32 sf_impact_fire_values(uint32 position, sint32 colour, const uint32 *native_position)
{
    uint32 velocity[4], axis, value, effect, floor;
    for (axis = 0u; axis < 4u; ++axis)
        velocity[axis] = r_u32(0x80011F60u + 4u * axis);
    w_u32(0x8011697Cu, 0x4090u);
    if (native_position)
        sf_effect_origin_native(native_position);
    else
        sub_8004C354(position);
    sub_8004C5C8(0x555, 0, 255);
    sub_8004C654(40, colour);
    value = ((uint32)sub_800EC8F4() & 3u) << 15;
    sf_effect_velocity_native(velocity, (sint32)(value | 0x7FFFu), 0);
    value = ((uint32)sub_800EC8F4() & 15u) + 4u;
    effect = sub_8004C0E8((sint32)value, 0);
    if (!effect) return 0;
    w_u8(effect + 35u, 8u);
    floor = r_u16(0x80116B58u);
    w_u16(effect + 26u, 0xEB75u);
    w_u32(effect + 44u, 9u);
    w_u32(effect + 48u, 0u);
    w_u16(effect + 28u, floor);
    value = ((uint32)sub_800EC8F4() & 15u) + 4u;
    sub_8004C7B0((sint32)effect, (sint32)value);
    w_u8(effect + 36u, 3u);
    return (sint32)effect;
}

sint32 sub_80051430(uint32 position, sint32 colour)
{
    FUNCTION_MARKER(0x80051430u, "SCUS_942.40");
    return sf_impact_fire_values(position, colour, NULL);
}

sint32 sf_impact_fire_native(const uint32 position[4], sint32 colour)
{
    return sf_impact_fire_values(0, colour, position);
}

static sint32 sf_effect_player_spark_values(uint32 position, const uint32 *native_position)
{
    uint32 player, source, point[4], axis, effect;
    sint32 direction[3], speed;
    player = r_u32(0x80116B9Cu);
    speed = sub_800D0028((sint32)r_u32(player + 8u));
    player = r_u32(0x80116B9Cu);
    source = r_u32(player + 12u);
    for (axis = 0u; axis < 4u; ++axis)
        point[axis] = r_u32(source + 4u * axis);
    point[1] = (native_position ? native_position[1] : r_u32(position + 4u));
    direction[0] = (sint32)(point[0] - (native_position ? native_position[0] : r_u32(position)));
    speed = (sint16)speed + 28;
    direction[1] = (sint32)(point[1] - (native_position ? native_position[1] : r_u32(position + 4u)));
    direction[2] = (sint32)(point[2] - (native_position ? native_position[2] : r_u32(position + 8u)));
    sf_vector_normalize_native(direction);
    effect = native_position ? sf_effect_ray_vectors_native(-1, native_position, direction, 0xFFC8C8) : sf_effect_ray_guest_native(-1, position, direction, 0xFFC8C8);
    if (effect) w_u8(effect + 38u, (uint32)speed);
    return (sint32)effect;
}

sint32 sub_80051684(uint32 position)
{
    FUNCTION_MARKER(0x80051684u, "SCUS_942.40");
    return sf_effect_player_spark_values(position, NULL);
}

sint32 sf_effect_player_spark_native(const uint32 position[4])
{
    return sf_effect_player_spark_values(0, position);
}
