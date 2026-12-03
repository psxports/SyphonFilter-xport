#include "batch.h"

sint32 sub_80051778(sint32 unused, uint32 position, sint32 colour)
{
    uint32 velocity[4], axis, effect;
    sint32 count, kind;
    FUNCTION_MARKER(0x80051778u, "SCUS_942.40");
    for (axis = 0u; axis < 4u; ++axis)
        velocity[axis] = r_u32(0x80011F60u + 4u * axis);
    sub_8004C354(position);
    count = (sub_800EC8F4() & 7) + 1;
    kind = (sub_800EC8F4() & 7) + 5;
    sub_8004C5C8(0x555, 0, 255);
    sub_8004C654(kind, colour);
    w_u32(0x8011697Cu, 32u);
    sf_effect_velocity_native(velocity, 0x7FF, 0);
    effect = sub_8004C0E8(count, 0);
    if (effect)
    {
        w_u8(effect + 35u, 8u);
        w_u16(effect + 26u, 0xE000u);
        w_u32(effect + 44u, 7u);
        w_u16(effect + 28u, 0u);
        w_u32(effect + 48u, 3u);
        sub_8004C7B0((sint32)effect, count);
    }
    return (sint32)effect;
}

static sint32 sf_actor_class_effect_values(sint32 unused, sint32 identity, uint32 position, const uint32 *native_position)
{
    uint32 velocity[4], bounds[4], axis, offset, row, entity, type, effect, secondary, value;
    sint32 kind = 0, height, floor, colour;
    for (axis = 0u; axis < 4u; ++axis)
        velocity[axis] = r_u32(0x80011F80u + 4u * axis);
    offset = 76u * (uint32)identity;
    row = r_u32(0x80115CCCu) + offset;
    entity = r_u32(row + 52u);
    if (identity != 666)
    {
        type = r_u32(row);
        kind = r_s16(r_u32(0x80116B98u) + 20u * type);
    }
    if (identity != 666 && kind == 77)
    {
        if (native_position)
            sf_effect_origin_native(native_position);
        else
            sub_8004C354(position);
        sub_8004C5C8(512, 255, 255);
        sub_8004C5F0(12, 0x204080u);
        w_u32(0x8011697Cu, 0x282u);
        sf_effect_velocity_native(velocity, 0x7FFF, 2);
        effect = sub_8004C0E8(8, 0);
        if (effect)
        {
            w_u8(effect + 35u, 4u);
            value = (native_position ? native_position[1] : r_u32(position + 4u));
            w_u16(effect + 26u, 0xD6EAu);
            w_u32(effect + 44u, 9u);
            w_u32(effect + 48u, 0u);
            w_u16(effect + 28u, value - 16u);
            sub_8004C7B0((sint32)effect, 8);
        }
        velocity[1] = 0x2000u;
        sub_8004C5C8(0x555, 0, 255);
        sub_8004C5F0(7, 0x6080C0u);
        sf_effect_velocity_native(velocity, 0xFFF, 1);
        effect = sub_8004C0E8(8, 0);
        if (effect)
        {
            w_u8(effect + 35u, 5u);
            value = (native_position ? native_position[1] : r_u32(position + 4u));
            w_u16(effect + 26u, 0xD6EAu);
            w_u32(effect + 44u, 9u);
            w_u32(effect + 48u, 0u);
            w_u16(effect + 28u, value - 16u);
            sub_8004C7B0((sint32)effect, 8);
            w_u8(effect + 36u, 3u);
        }
        return (sint32)effect;
    }
    if (identity != 666 && kind == 85)
    {
        for (axis = 0u; axis < 4u; ++axis)
            bounds[axis] = r_u32(0x80011F90u + 4u * axis);
        velocity[1] = 0x4000u;
        if (native_position)
            sf_effect_bounds_native(native_position, bounds);
        else
            sf_effect_bounds_guest_native(position, bounds);
        sub_8004C5C8(0x555, 255, 255);
        sub_8004C5F0(10, 0x102040u);
        w_u32(0x8011697Cu, 0x80u);
        height = (sint32)((native_position ? native_position[1] : r_u32(position + 4u)) - 64u);
        floor = r_s16(0x80116B58u);
        if (floor < height)
            height = floor;
        sf_effect_velocity_native(velocity, 0x7FFF, 1);
        effect = sub_8004C0E8(20, 0);
        if (effect)
        {
            w_u8(effect + 35u, 5u);
            w_u16(effect + 26u, 0xD6EAu);
            w_u16(effect + 28u, (uint32)height);
            w_u32(effect + 44u, 9u);
            w_u32(effect + 48u, 0u);
            sub_8004C7B0((sint32)effect, 20);
            w_u8(effect + 38u, 0xF6u);
        }
        sub_8004C5F0(10, 0xA152Au);
        effect = sub_8004C0E8(20, 0);
        if (effect)
        {
            w_u8(effect + 35u, 5u);
            w_u16(effect + 26u, 0xD6EAu);
            w_u16(effect + 28u, (uint32)height);
            w_u32(effect + 44u, 9u);
            w_u32(effect + 48u, 0u);
            sub_8004C7B0((sint32)effect, 20);
            w_u8(effect + 36u, 3u);
            w_u8(effect + 38u, 0xF6u);
        }
        return (sint32)effect;
    }
    if (identity != 666 && kind == 114)
    {
        for (axis = 0u; axis < 4u; ++axis)
            bounds[axis] = r_u32(0x80011FA0u + 4u * axis);
        type = r_u32(r_u32(0x80115CCCu) + offset);
        colour = r_s32(0x8010C868u + 4u * type);
        if (native_position)
            sf_effect_bounds_native(native_position, bounds);
        else
            sf_effect_bounds_guest_native(position, bounds);
        sub_8004C5C8(0x555, 0, 255);
        sub_8004C654(4, colour);
        w_u32(0x8011697Cu, 48u);
        sf_effect_velocity_native(velocity, 0xFFFF, 2);
        effect = sub_8004C0E8(20, 0);
        if (effect)
        {
            w_u8(effect + 35u, 8u);
            w_u16(effect + 26u, 0xEB75u);
            w_u16(effect + 28u, 0u);
            w_u32(effect + 44u, 9u);
            w_u32(effect + 48u, 0u);
            sub_8004C7B0((sint32)effect, 20);
            w_u8(effect + 36u, 2u);
        }
        sub_8004C654(4, (sint32)((uint32)colour + (uint32)(colour >> 1)));
        w_u32(0x8011697Cu, 32u);
        effect = sub_8004C0E8(20, 0);
        if (effect)
        {
            w_u8(effect + 35u, 8u);
            w_u16(effect + 26u, 0xF24Eu);
            w_u16(effect + 28u, 0u);
            w_u32(effect + 44u, 9u);
            w_u32(effect + 48u, 0u);
            sub_8004C7B0((sint32)effect, 20);
            w_u8(effect + 36u, 1u);
        }
        return (sint32)effect;
    }
    if (native_position)
        sf_effect_origin_native(native_position);
    else
        sub_8004C354(position);
    height = sub_800511A0((native_position ? (sint32)native_position[1] : r_s32(position + 4u)));
    sub_8004C5C8(512, 255, 255);
    sub_8004C5F0(12, 0xEF9F9Fu);
    w_u32(0x8011697Cu, 0x202u);
    sf_effect_velocity_native(velocity, 0x7FFF, 0);
    effect = sub_8004C0E8(16, 0);
    if (effect)
    {
        w_u8(effect + 35u, 8u);
        w_u16(effect + 26u, 0xD6EAu);
        w_u16(effect + 28u, (uint32)height);
        w_u32(effect + 44u, 3u);
        w_u32(effect + 48u, 0u);
        sub_8004C7B0((sint32)effect, 16);
    }
    if (r_u8(entity) & 2u)
    {
        sub_8004C5C8(0x555, 0, 255);
        sub_8004C654(8, 0xFFFF);
        w_u32(0x8011697Cu, 2u);
        sf_effect_velocity_native(velocity, 0xFFFF, 1);
        value = ((uint32)sub_800EC8F4() & 15u) + 15u;
        secondary = sub_8004C0E8((sint32)value, 0);
        if (secondary)
        {
            w_u8(secondary + 35u, 3u);
            w_u16(secondary + 26u, 0xEB75u);
            w_u16(secondary + 28u, (uint32)height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            value = ((uint32)sub_800EC8F4() & 15u) + 15u;
            sub_8004C7B0((sint32)secondary, (sint32)value);
        }
    }
    return (sint32)effect;
}

sint32 sub_80051878(sint32 unused, sint32 identity, uint32 position)
{
    FUNCTION_MARKER(0x80051878u, "SCUS_942.40");
    return sf_actor_class_effect_values(unused, identity, position, NULL);
}

uint32 sf_actor_class_effect_native(sint32 source, sint32 identity, const uint32 position[4])
{
    return (uint32)sf_actor_class_effect_values(source, identity, 0, position);
}
