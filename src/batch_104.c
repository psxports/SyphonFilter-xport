#include "batch.h"

static uint32 sf_effect_trail_values(sint32 identity, uint32 position, const uint32 *native_position, sint32 magnitude, sint32 enabled)
{
    uint32 special = 0u, effect, row, node, axis, value, source, x, y, z, old_x, old_z;
    sint32 selected = identity, count, index;
    sint32 direction[3];
    if (selected == 666)
        selected = -1;
    sub_8004C5DC(16u, 0x808080u);
    w_u32(0x8011697Cu, 16u);
    count = enabled ? 3 : 1;
    if (selected >= 0)
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)selected;
        value = r_u32(row);
        if (r_s16(r_u32(0x80116B98u) + 20u * value) == 108)
        {
            special = 1u;
            selected = -1;
        }
    }
    effect = native_position ? sf_effect_spawn_native(selected, native_position, count, 0, 0, magnitude, 0) : sub_8004F378(selected, position, count, 0, 0, magnitude, 0);
    if (!effect)
        return 0;
    w_u32(effect, 0x80000F00u);
    if (special)
    {
        for (axis = 0u; axis < 3u; ++axis)
        {
            node = 0x80137740u + 104u * (uint32)r_s16(effect + 30u);
            value = (native_position ? native_position[axis] : r_u32(position + 4u * axis));
            w_u32(node + 4u * axis, value);
        }
        for (axis = 0u; axis < 3u; ++axis)
        {
            node = 0x80137740u + 104u * (uint32)r_s16(effect + 30u);
            w_u32(node + 16u + 4u * axis, axis == 1u ? 0xFFFF8000u : 0u);
        }
    }
    if (!enabled)
        return effect;
    if (native_position)
        sf_sound_play_position_native(0, 0u, 0, native_position);
    else
        sub_8006BC98(0, 0u, 0, position);
    w_u32(effect + 4u, r_u32(effect + 4u) | 0x80000u);
    if (identity != 666)
        return effect;
    if (r_s16(0x80116AE4u) + 24 >= 120)
        return effect;
    sub_8004C5DC(16u, 0xFFFFFFu);
    w_u32(0x8011697Cu, 0x810u);
    index = 0;
    for (;;)
    {
        count = (sub_800EC8F4() & 1) + 2;
        if (index >= count)
            break;
        effect = native_position ? sf_effect_spawn_native(-1, native_position, 9, 0, 666, 256, 0) : sub_8004F378(-1, position, 9, 0, 666, 256, 0);
        if (effect)
        {
            direction[0] = (sub_800EC8F4() & 0xFFF) - 2047;
            direction[2] = (sub_800EC8F4() & 0xFFF) - 2047;
            direction[1] = 0;
            sf_vector_normalize_native(direction);
            w_u16(effect + 14u, (uint32)(direction[0] >> 2));
            z = (uint32)(direction[2] >> 2);
            source = r_u32(0x80115D84u);
            w_u16(effect + 18u, z);
            x = r_u32(r_u32(r_u32(source)) + 20u);
            y = r_u32(r_u32(r_u32(source)) + 24u);
            z = r_u32(r_u32(r_u32(source)) + 28u);
            y = 0u - y;
            direction[0] = (sint32)(x - (native_position ? native_position[0] : r_u32(position)));
            direction[1] = (sint32)(y - (native_position ? native_position[1] : r_u32(position + 4u)));
            direction[2] = (sint32)(z - (native_position ? native_position[2] : r_u32(position + 8u)));
            sf_vector_normalize_native(direction);
            value = r_u16(effect + 14u) + (uint32)(direction[0] >> 1);
            w_u16(effect + 14u, value);
            old_z = r_u16(effect + 18u);
            old_x = r_u16(effect + 14u);
            w_u16(effect + 18u, old_z + (uint32)(direction[2] >> 1));
            old_z = r_u16(effect + 18u);
            w_u16(effect + 14u, (uint32)((sint32)(sint16)old_x >> 1));
            w_u16(effect + 18u, (uint32)((sint32)(sint16)old_z >> 1));
            value = ((uint32)sub_800EC8F4() & 0x1FFu) + 700u;
            w_u16(effect + 16u, value * 2u);
            w_u16(effect + 26u, 0xD6EAu);
            w_u32(effect, 0x800007FFu);
        }
        ++index;
    }
    return effect;
}

sint32 sub_8004F6DC(sint32 identity, uint32 position, sint32 unused, sint32 magnitude, sint32 enabled)
{
    FUNCTION_MARKER(0x8004F6DCu, "SCUS_942.40");
    return (sint32)sf_effect_trail_values(identity, position, NULL, magnitude, enabled);
}

uint32 sf_effect_trail_native(sint32 object_index, const uint32 position[3], sint32 scale, uint32 extra)
{
    return sf_effect_trail_values(object_index, 0, position, scale, (sint32)extra);
}
