#include "game_draft.h"
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */
extern sint32 sub_800EA3A4(sint32 angle);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8004EC5Cu 0x8004ec5c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_directed_impact_values(sint32 source_identity, sint32 identity, uint32 input_position, sint32 input_direction, const uint32 *native_position, const uint32 *native_direction)
{
    uint32 actor = 0u, mode = 0u, position[4], velocity[4];
    uint32 primary, secondary, camera_root, camera, product, count, axis;
    sint32 direction[3], shade = -16, coefficient, health;
    uint16 floor_y;
    if (identity >= 0)
        actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    if (r_u32(0x80115E80u) && (uint32)identity == r_u32(0x80116AB0u))
        return 0;
    if (actor)
        shade = (sint16)sub_800D0028(r_u32(actor + 8u));
    if (native_direction)
    {
        direction[0] = (sint32)native_direction[0];
        direction[1] = (sint32)native_direction[1];
        direction[2] = (sint32)native_direction[2];
        sf_vector_normalize_native(direction);
    }
    else
        sf_vector_normalize_guest_output_native((uint32)input_direction, direction);
    for (axis = 0u; axis < 3u; ++axis)
    {
        position[axis] = (native_position ? native_position[axis] : r_u32(input_position + 4u * axis)) + (direction[axis] >> 10);
        velocity[axis] = direction[axis];
    }
    position[3] = 0u;
    sf_effect_origin_native(position);
    sub_8004C5C8(1365, 0, 255);
    sub_8004C654(15, 200);
    if ((uint32)identity == r_u32(0x80116AB0u))
    {
        camera_root = r_u32(0x80115D84u);
        camera = r_u32(r_u32(camera_root));
        coefficient = r_s16(camera + 4u);
        product = (uint32)direction[0] * (uint32)coefficient;
        camera = r_u32(r_u32(camera_root));
        r_s16(camera + 10u);
        camera = r_u32(r_u32(camera_root));
        coefficient = r_s16(camera + 16u);
        product += (uint32)direction[2] * (uint32)coefficient;
        mode = 8u;
        shade += (sint32)product <= 0 ? -20 : 50;
    }
    sf_effect_velocity_native(velocity, 8191, 1);
    w_u32(0x8011697Cu, mode | (actor ? 0x10430u : 0x430u));
    primary = sub_8004C0E8(20, 0);
    if (!primary)
        return primary;
    w_u8(primary + 35u, 8u);
    w_u16(primary + 26u, 0xFC00u);
    floor_y = r_u16(0x80116B58u);
    w_u32(primary + 44u, 7u);
    w_u32(primary + 48u, 3u);
    w_u16(primary + 28u, floor_y);
    sub_8004C7B0(primary, 20);
    if (source_identity < 0 || !actor)
        return primary;
    if ((uint32)identity != r_u32(0x80116AB0u))
    {
        w_u16(primary + 20u, identity);
        health = r_s16(r_u32(actor + 24u) + 12u);
        w_u8(primary + 38u, shade);
        if (health < 51 && health < r_s16(r_u32(actor + 24u) + 8u))
            return primary;
        if (r_s16(0x80116B58u) >= (sint32)position[1])
            return primary;
        sub_8004C5F0(12, 200u);
        w_u32(0x8011697Cu, 0x10490u);
        sf_effect_velocity_native(velocity, 32767, 0);
        secondary = sub_8004C0E8(8, 0);
        if (!secondary)
            return primary;
        count = 8u;
        w_u8(secondary + 35u, 3u);
        floor_y = r_u16(0x80116B58u);
        w_u16(secondary + 26u, 0xEB75u);
        w_u32(secondary + 44u, 7u);
        w_u32(secondary + 48u, 3u);
        w_u16(secondary + 28u, floor_y);
    }
    else
    {
        w_u16(primary + 20u, identity);
        w_u8(primary + 38u, shade);
        if (!(r_u32(r_u32(actor + 16u)) & 2u))
            return primary;
        sf_effect_origin_native(position);
        sub_8004C5C8(1365, 0, 255);
        sub_8004C654(8, 128);
        w_u32(0x8011697Cu, 0x20228u);
        sf_effect_velocity_native(velocity, 511, 0);
        secondary = sub_8004C0E8(6, 0);
        if (!secondary)
            return primary;
        count = 6u;
        w_u8(secondary + 35u, 6u);
        w_u16(secondary + 26u, 0xFFF0u);
        w_u16(secondary + 28u, 0u);
        w_u32(secondary + 44u, 9u);
        w_u32(secondary + 48u, 0u);
    }
    sub_8004C7B0(secondary, count);
    w_u8(secondary + 38u, shade);
    w_u16(secondary + 20u, identity);
    return primary;
}

sint32 sub_8004EC5C(sint32 source_identity, sint32 identity, uint32 input_position, sint32 input_direction)
{
    FUNCTION_MARKER(0x8004EC5Cu, "SCUS_942.40");
    return sf_directed_impact_values(source_identity, identity, input_position, input_direction, NULL, NULL);
}

uint32 sf_directed_impact_direction_native(sint32 source, sint32 identity, uint32 position, const uint32 direction[3])
{
    return (uint32)sf_directed_impact_values(source, identity, position, 0, NULL, direction);
}

uint32 sf_directed_impact_position_native(sint32 source, sint32 identity, const uint32 position[4], uint32 direction)
{
    return (uint32)sf_directed_impact_values(source, identity, 0, (sint32)direction, position, NULL);
}

static sint32 sf_control_angle_80031488(sint32 difference)
{
    if (difference < 0)
        difference = (sint32)((uint32)difference + 4096u);
    if (difference >= 2049)
        difference = (sint32)(4096u - (uint32)difference);
    return difference;
}

static uint32 sf_control_offset_80031488(sint32 identity, sint32 player)
{
    uint32 row, offset, kind;
    if (identity == player)
        return r_u32(0x80115FB8u) << 5;
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    offset = (uint32)r_u8(row + 36u) << 5;
    if (offset)
        return offset;
    kind = r_u32(row + 36u) & 0x3000u;
    return kind == 0x1000u ? 608u : (kind == 0x2000u ? 640u : 0u);
}

sint32 sub_80031488(uint32 actor)
{
    uint32 control, target, body, position_address, player, offset, result;
    uint32 position[4], target_position[3], heading[3];
    sint32 angle, target_angle, difference, score = 0, identity;
    FUNCTION_MARKER(0x80031488u, "SCUS_942.40");
    control = r_u32(actor + 20u);
    target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)r_s16(control) + 52u);
    body = r_u32(r_u32(actor + 8u) + 12u);
    position_address = r_u32(actor + 12u);
    position[0] = r_u32(position_address);
    position[1] = r_u32(position_address + 4u);
    position[2] = r_u32(position_address + 8u);
    position[3] = r_u32(position_address + 12u);
    target_position[0] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 20u);
    target_position[1] = 0u - r_u32(r_u32(r_u32(target + 8u) + 12u) + 24u);
    target_position[2] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 28u);
    heading[0] = (uint32)r_s16(body + 4u);
    heading[1] = 0u - (uint32)r_s16(body + 10u);
    heading[2] = (uint32)r_s16(body + 16u);
    angle = ratan2((sint32)heading[2], (sint32)heading[0]);
    target_angle = ratan2((sint32)(target_position[2] - position[2]), (sint32)(target_position[0] - position[0]));
    difference = sf_control_angle_80031488((sint32)((uint32)angle - (uint32)target_angle));
    if (r_u8(actor + 34u) == 2)
        sub_80061F78(r_s16(actor + 2u), difference);
    identity = r_s16(actor + 2u);
    player = r_u32(0x80116AB0u);
    if ((uint32)identity == player)
    {
        if (difference < 113)
            score = (sint32)(113u - (uint32)difference) >> 1;
        else if (difference >= 1025)
            score = (sint32)(1024u - (uint32)difference) >> 5;
        offset = sf_control_offset_80031488(r_s16(actor + 2u), (sint32)r_u32(0x80116AB0u));
        result = difference < 1201;
        if (((r_u32(0x8010C390u + offset) >> 3) & 7u) == 2 && !result)
            score = -3000;
        w_u16(control + 56u, (uint16)score);
        return (sint32)result;
    }
    if (r_u8(0x80116944u) && (uint32)r_s16(target + 2u) == player)
    {
        w_u16(control + 54u, (uint16)-5000);
        return -5000;
    }
    result = r_u32(target + 16u);
    if (result)
        result = r_u32(result) & 8u;
    if (!result)
    {
        w_u16(control + 54u, 0);
        return (sint32)result;
    }
    {
        uint32 target_motion[4], actor_motion[4], i;
        position_address = r_u32(target + 12u);
        for (i = 0; i < 4u; ++i)
            target_motion[i] = r_u32(position_address + 32u + 4u * i);
        position_address = r_u32(actor + 12u);
        for (i = 0; i < 4u; ++i)
            actor_motion[i] = r_u32(position_address + 32u + 4u * i);
        angle = ratan2((sint32)(target_motion[2] - actor_motion[2]), (sint32)(target_motion[0] - actor_motion[0]));
        difference = sf_control_angle_80031488((sint32)((uint32)target_angle - (uint32)angle));
    }
    if (difference >= 1025)
        difference = (sint32)(2048u - (uint32)difference);
    result = (uint32)difference << 4;
    result = (uint32)((sint32)((result - (uint32)difference) << 3) >> 11);
    w_u16(control + 54u, (uint16)(0u - result));
    return (sint32)result;
}

static sint32 sf_actor_polygon_point_values(sint32 actor_address, uint32 point, uint32 position, uint32 direction, const uint32 *native_point, uint32 *native_position, uint32 *native_direction)
{
    uint32 actor = (uint32)actor_address;
    uint32 node, selected, count = 0, index, packet, flag_address;
    uint32 vertex, normal, valid, accepted = 0, iterator, factor;
    uint32 dx, dy, dz, product_x, product_y, product_z, value;
    sint32 random, remainder, scaled_x, scaled_y, scaled_z;
    node = r_u32(r_u32(actor + 8) + 40);
    while (node)
    {
        node = r_u32(node + 4);
        ++count;
    }
    if (!count)
        return 0;
    random = randPSX();
    remainder = random % (sint32)count;
    node = r_u32(r_u32(actor + 8) + 40);
    for (index = 0; (sint32)index < remainder; ++index)
        node = r_u32(node + 4);
    selected = node;
    if (point || native_point)
    {
        do
        {
            packet = r_u32(node + 12);
            valid = 0;
            if (!(packet & 3))
            {
                flag_address = r_u32(node + 8) == 4 ? packet - 1 : packet - 12;
                if (!(r_u8(flag_address) & 64))
                    valid = r_u32(packet - 4) & 0x7FFFFFFF;
            }
            if (valid)
            {
                vertex = r_u32(node + 28);
                value = (native_point ? native_point[0] : r_u32(point));
                dx = (uint32)r_s16(vertex);
                normal = r_u32(node + 16);
                dx -= value;
                dy = (uint32)r_s16(vertex + 2);
                value = (native_point ? native_point[1] : r_u32(point + 4));
                dy = 0 - dy - value;
                dz = (uint32)r_s16(vertex + 4);
                value = (native_point ? native_point[2] : r_u32(point + 8));
                dz -= value;
                product_x = (uint32)r_s16(normal) * dx;
                product_y = (uint32)r_s16(normal + 2) * dy;
                product_z = (uint32)r_s16(normal + 4) * dz;
                if ((sint32)(product_x - product_y + product_z) <= 0)
                {
                    accepted = 1;
                    selected = node;
                }
            }
            node = r_u32(node + 4);
            if (!node)
                node = r_u32(r_u32(actor + 8) + 40);
        } while (!accepted && node && node != selected);
    }
    else
        accepted = 1;
    if (accepted != 1)
        return (sint32)accepted;
    if (native_position)
        native_position[0] = (uint32)r_s16(r_u32(selected + 28));
    else
        w_u32(position, (uint32)r_s16(r_u32(selected + 28)));
    if (native_position)
        native_position[1] = (uint32)r_s16(r_u32(selected + 28) + 2);
    else
        w_u32(position + 4, (uint32)r_s16(r_u32(selected + 28) + 2));
    if (native_position)
        native_position[2] = (uint32)r_s16(r_u32(selected + 28) + 4);
    else
        w_u32(position + 8, (uint32)r_s16(r_u32(selected + 28) + 4));
    index = 1;
    if (r_s32(selected + 8) > 1)
    {
        iterator = selected + 12;
        do
        {
            vertex = r_u32(iterator + 20);
            value = (native_position ? native_position[0] : r_u32(position));
            dx = (uint32)r_s16(vertex) - value;
            vertex = r_u32(iterator + 20);
            value = (native_position ? native_position[1] : r_u32(position + 4));
            dy = (uint32)r_s16(vertex + 2) - value;
            vertex = r_u32(iterator + 20);
            value = (native_position ? native_position[2] : r_u32(position + 8));
            dz = (uint32)r_s16(vertex + 4) - value;
            factor = randPSX() & 4095;
            scaled_x = sub_800C6D4C((sint32)dx, (sint32)factor);
            scaled_y = sub_800C6D4C((sint32)dy, (sint32)factor);
            scaled_z = sub_800C6D4C((sint32)dz, (sint32)factor);
            if (native_position)
                native_position[0] = native_position[0] + (uint32)scaled_x;
            else
                w_u32(position, r_u32(position) + (uint32)scaled_x);
            if (native_position)
                native_position[1] = native_position[1] + (uint32)scaled_y;
            else
                w_u32(position + 4, r_u32(position + 4) + (uint32)scaled_y);
            ++index;
            if (native_position)
                native_position[2] = native_position[2] + (uint32)scaled_z;
            else
                w_u32(position + 8, r_u32(position + 8) + (uint32)scaled_z);
            count = r_u32(selected + 8);
            iterator += 4;
        } while ((sint32)index < (sint32)count);
    }
    if (native_position)
        native_position[1] = 0 - native_position[1];
    else
        w_u32(position + 4, 0 - r_u32(position + 4));
    if (native_direction)
        native_direction[0] = (uint32)r_s16(r_u32(selected + 16));
    else
        w_u32(direction, (uint32)r_s16(r_u32(selected + 16)));
    if (native_direction)
        native_direction[1] = 0 - (uint32)r_s16(r_u32(selected + 16) + 2);
    else
        w_u32(direction + 4, 0 - (uint32)r_s16(r_u32(selected + 16) + 2));
    if (native_direction)
        native_direction[2] = (uint32)r_s16(r_u32(selected + 16) + 4);
    else
        w_u32(direction + 8, (uint32)r_s16(r_u32(selected + 16) + 4));
    return (sint32)accepted;
}

sint32 sub_800340AC(sint32 actor_address, uint32 point, uint32 position, uint32 direction)
{
    FUNCTION_MARKER(0x800340ACu, "SCUS_942.40");
    return sf_actor_polygon_point_values(actor_address, point, position, direction, NULL, NULL, NULL);
}

sint32 sf_actor_polygon_point_native(uint32 actor, const uint32 point[3], uint32 position[3], uint32 direction[3])
{
    return sf_actor_polygon_point_values((sint32)actor, 0, 0, 0, point, position, direction);
}

static sint32 sf_1abe4_motion_step(sint32 velocity)
{
    sint32 adjusted = (sint32)((uint32)velocity + (velocity < 0 ? 0xfffff001u : 4095u));
    if (adjusted >= 0)
        return adjusted >> 12;
    return (sint32)(0u - (uint32)((sint32)(0u - (uint32)adjusted) >> 12));
}

sint32 sub_8001ABE4(uint32 a1)
{
    uint32 axis, current, target, first, second, third, updated;
    sint32 displacement[3], direction[3], velocity[3];
    uint32 motion[9];
    FUNCTION_MARKER(0x8001ABE4u, "SCUS_942.40");
    for (axis = 0u; axis < 3u; ++axis)
    {
        current = r_u32(a1 + 4u * axis);
        target = r_u32(a1 + 48u + 4u * axis);
        if (current != target)
            break;
        if (r_u32(a1 + 16u + 4u * axis) != 0u)
            break;
        if (r_u32(a1 + 32u + 4u * axis) != 0u)
            break;
    }
    if (axis == 3u)
        return 0;
    for (axis = 0u; axis < 3u; ++axis)
    {
        target = r_u32(a1 + 48u + 4u * axis);
        current = r_u32(a1 + 4u * axis);
        displacement[axis] = (sint32)(target - current);
    }
    if (displacement[0] != 0 || displacement[1] != 0 || displacement[2] != 0)
    {
        direction[0] = displacement[0];
        direction[1] = displacement[1];
        direction[2] = displacement[2];
        sf_vector_normalize_native(direction);
        motion[0] = 0;
        first = (uint32)sub_800C6D4C(displacement[0], direction[0]);
        second = (uint32)sub_800C6D4C(displacement[1], direction[1]);
        third = (uint32)sub_800C6D4C(displacement[2], direction[2]);
        motion[3] = first + second + third;
        first = (uint32)sub_800C6D4C(r_s32(a1 + 16u), direction[0]);
        second = (uint32)sub_800C6D4C(r_s32(a1 + 20u), direction[1]);
        third = (uint32)sub_800C6D4C(r_s32(a1 + 24u), direction[2]);
        motion[1] = first + second + third;
        first = (uint32)sub_800C6D4C(r_s32(a1 + 32u), direction[0]);
        second = (uint32)sub_800C6D4C(r_s32(a1 + 36u), direction[1]);
        third = (uint32)sub_800C6D4C(r_s32(a1 + 40u), direction[2]);
        motion[2] = first + second + third;
        /* the reviewed scalar helper does not read words 4 and 5 */
        motion[6] = r_u32(a1 + 96u);
        motion[7] = r_u32(a1 + 100u);
        motion[8] = r_u32(a1 + 104u);
        sf_scalar_integrator_native(motion);
        velocity[0] = sub_800C6D4C(direction[0], (sint32)motion[1]);
        velocity[1] = sub_800C6D4C(direction[1], (sint32)motion[1]);
        velocity[2] = sub_800C6D4C(direction[2], (sint32)motion[1]);
    }
    else
    {
        velocity[0] = 0;
        velocity[1] = 0;
        velocity[2] = 0;
    }
    for (axis = 0u; axis < 3u; ++axis)
    {
        current = r_u32(a1 + 16u + 4u * axis);
        w_u32(a1 + 32u + 4u * axis, (uint32)velocity[axis] - current);
    }
    /* authorized repair: define the unproduced fourth velocity word */
    updated = 0u;
    w_u32(a1 + 16u, (uint32)velocity[0]);
    w_u32(a1 + 20u, (uint32)velocity[1]);
    w_u32(a1 + 24u, (uint32)velocity[2]);
    w_u32(a1 + 28u, updated);
    for (axis = 0u; axis < 3u; ++axis)
        velocity[axis] = sf_1abe4_motion_step(velocity[axis]);
    for (axis = 0u; axis < 3u; ++axis)
    {
        current = r_u32(a1 + 4u * axis);
        updated = current + (uint32)velocity[axis];
        w_u32(a1 + 4u * axis, updated);
    }
    return (sint32)updated;
}

// FUNCTION_MARKER 0x8005AE20u 0x8005ae20
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8005AE20(sint32 a1)
{
    uint32 actor = (uint32)a1;
    uint32 state, row, mode, control, target, action, offset, multiplier, player;
    sint32 identity, target_id, result;
    FUNCTION_MARKER(0x8005AE20u, "SCUS_942.40");
    result = r_s16(r_u32(actor + 20u));
    state = r_u32(actor + 28u);
    action = 0;
    if (result < 0)
        return result;
    result = r_u8(state + 65u);
    if (result)
        return result;
    identity = r_s16(actor + 2u);
    if ((uint32)identity == r_u32(0x80116AB0u))
    {
        result = (sint32)r_u32(0x80115FB8u);
        if (!result)
            return result;
    }
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        if (!r_u8(row + 36u))
        {
            uint32 kind = r_u32(row + 36u) & 0x3000u;
            if (kind != 0x1000u && kind != 0x2000u)
                return 0x2000;
        }
    }
    mode = r_u8(state + 75u);
    if (mode == 1 || r_s16(0x80130C88u) == 4)
        return 4;
    result = r_s16(r_u32(actor + 24u) + 8u);
    if (result <= 0)
        return result;
    if (r_u8(state + 76u))
        return 2;
    if (mode == 2)
        action = 1;
    if ((r_u32(state + 32u) & 0x100u) && r_s16(r_u32(actor + 20u) + 88u) > 0)
    {
        player = r_u32(0x80116AB0u);
        row = r_u32(0x80115CCCu) + 76u * player;
        result = r_s16(r_u32(r_u32(row + 52u) + 24u) + 8u);
        if (result > 0)
            action = 1;
    }
    else
    {
        control = r_u32(actor + 20u);
        result = r_s16(control);
        if (result >= 0)
        {
            target_id = r_s16(control + 92u);
            if (target_id >= 0)
            {
                uint32 target_flags = r_u32(control + 4u);
                result = (sint32)((uint32)target_id << 2);
                if (target_flags & 8u)
                {
                    target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)target_id + 52u);
                    result = r_s16(r_u32(target + 24u) + 8u);
                    if (result > 0)
                    {
                        result = (sint32)r_u32(target + 28u);
                        if (!result)
                        {
                            uint32 position[3], origin[3], distance;
                            position[0] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 20u);
                            position[1] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 24u);
                            position[2] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 28u);
                            position[1] = 0u - position[1];
                            origin[0] = r_u32(0x8011E660u);
                            origin[1] = r_u32(0x8011E664u);
                            origin[2] = r_u32(0x8011E668u);
                            sf_spatial_distance_native(origin, position, &distance);
                            result = (sint32)distance < 641;
                            if ((sint32)distance >= 641)
                                action = 1;
                        }
                    }
                }
            }
        }
    }
    if (!action)
        return result;
    identity = r_s16(actor + 2u);
    if ((uint32)identity == r_u32(0x80116AB0u))
        offset = r_u32(0x80115FB8u) << 5;
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        offset = (uint32)r_u8(row + 36u) << 5;
        if (!offset)
        {
            uint32 kind = r_u32(row + 36u) & 0x3000u;
            offset = kind == 0x1000u ? 608u : (kind == 0x2000u ? 640u : 0u);
        }
    }
    /* literal table base */
    multiplier = ((r_u32(0x8010C390u + offset) >> 8) & 7u) ? 3u : 1u;
    if (!(r_u32(r_u32(actor + 16u)) & 0x20u))
        sub_80059108(a1);
    control = r_u32(actor + 16u);
    if (!(r_u32(control) & 0x100u) && control)
    {
        sub_80028F3C(r_s16(actor + 2u), 43);
        w_u8(state + 76u, 10);
    }
    result = (randPSX() & 3) + 1;
    w_u8(state + 65u, (uint8)(multiplier * (uint32)result));
    return result;
}

// FUNCTION_MARKER 0x8005554Cu 0x8005554c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8005554C(sint32 a1)
{
    uint32 effect = (uint32)a1, record, height, value, colour, mode, shift, x, y, vertex;
    uint32 projected[3], point[3];
    sint32 current, next, previous = 0, prior_y, size, result, angle, parameter, trig, depth;
    FUNCTION_MARKER(0x8005554Cu, "SCUS_942.40");
    current = r_s16(effect + 30u);
    height = r_u8(effect + 35u);
    record = 0x80137740u + 104u * (uint32)current;
    sf_project_world_guest_native(record, projected);
    point[0] = r_u32(record);
    point[1] = r_u32(record + 4u) + height;
    prior_y = (sint32)projected[1];
    point[2] = r_u32(record + 8u);
    sf_project_world_native(point, projected);
    value = r_u8(effect + 36u);
    size = (sint32)(projected[1] - (uint32)prior_y);
    if ((sint32)value < size)
        size = (sint32)value;
    result = sub_80055530(size);
    w_u32(0x801166C4u, (uint32)result);
    while (current >= 0)
    {
        record = 0x80137740u + 104u * (uint32)current;
        angle = r_s16(record + 98u);
        mode = r_u32(effect + 44u);
        next = r_s16(record + 38u);
        if (mode == 9u && !sub_80054FBC(a1, (sint32)record))
            goto remove_particle;
        colour = r_u32(record + 32u);
        if (colour & 0xFF000000u)
            colour &= 0xFFFFFFu;
        w_u32(record + 52u, colour | 0x20000000u);
        if ((r_u32(effect + 4u) & 2u) && !((r_u32(0x801169A4u) + (uint32)current) & 15u))
        {
            colour = 0xFFFFFFu;
            if (r_u32(0x80115E80u) && r_u32(0x80115FB8u) == 12u)
                colour = 0xFF00u;
            w_u32(record + 52u, colour | 0x20000000u);
        }
        sf_project_world_guest_native(record, projected);
        depth = (sint32)projected[2];
        if (depth <= 0)
            goto remove_particle;
        if (!(r_u32(effect + 4u) & 0x100u))
        {
            value = (uint32)(depth >> 2) - (uint32)(depth >> 4);
            value += (uint32)r_s8(effect + 38u) - 16u;
            w_u32(record + 44u, (sint32)value < 0 ? 0u : value);
        }
        for (vertex = 0u; vertex < 3u; ++vertex)
        {
            parameter = vertex ? r_s16(record + 80u + 6u * vertex) : 0;
            trig = rcos(angle + parameter);
            shift = (12u - r_u32(0x801166C4u)) & 31u;
            parameter = vertex ? r_s16(record + 80u + 6u * vertex) : 0;
            x = projected[0] + (uint32)(trig >> shift);
            trig = rsin(angle + parameter);
            shift = (12u - r_u32(0x801166C4u)) & 31u;
            y = projected[1] + (uint32)(trig >> shift);
            w_u32(record + 56u + 4u * vertex, (uint16)x - (y << 16));
        }
        value = r_u32(effect + 4u);
        previous = current;
        if (value & 0x200u)
            w_u8(record + 55u, r_u8(record + 55u) | 2u);
        current = next;
        result = (sint32)(2u * (uint32)next);
        continue;
    remove_particle:
        sub_8004BEDC(a1, (sint32)record, previous, current);
        current = next;
        result = (sint32)(2u * (uint32)next);
    }
    return result;
}

static uint32 sf_control_offset_8003194C(sint32 identity, sint32 player)
{
    uint32 row, offset, kind;
    if (identity == player)
        return r_u32(0x80115FB8u) << 5;
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    offset = (uint32)r_u8(row + 36u) << 5;
    if (offset)
        return offset;
    kind = r_u32(row + 36u) & 0x3000u;
    return kind == 0x1000u ? 608u : (kind == 0x2000u ? 640u : 0u);
}

uint32 sub_8003194C(sint32 a1)
{
    uint32 table, actor, control, target, result, offset, sum, i;
    sint32 target_id, identity, penalty = 0;
    FUNCTION_MARKER(0x8003194Cu, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)a1 + 52u);
    result = (uint32)r_s16(r_u32(actor + 24u) + 8u);
    control = r_u32(actor + 20u);
    if ((sint32)result <= 0 || r_s16(0x801169A0u) == a1)
    {
        sub_80031918(control);
        w_u16(control, 0xFFFFu);
        return 0xFFFFFFFFu;
    }
    target_id = r_s16(control);
    if (target_id < 0)
        return sub_80031918(control);
    target = r_u32(table + 76u * (uint32)target_id + 52u);
    for (i = 0; i < 15u; ++i)
        w_u16(control + 52u + 2u * i, 0);
    for (i = 0; i < 10u; ++i)
    {
        uint32 callback = r_u32(control + 8u + 4u * i);
        uint32 args[1];
        if (!callback)
            break;
        args[0] = actor;
        sf_draft_call(callback, 1u, args);
    }
    if ((uint32)r_u8(target + 34u) - 1u < 2u)
    {
        uint32 rotation = r_u32(r_u32(target + 8u) + 28u);
        sint32 rotation_sum = r_s16(rotation + 4u);
        rotation_sum += r_s16(rotation + 6u);
        rotation_sum += r_s16(rotation + 8u);
        if (rotation_sum < 1024)
        {
            identity = r_s16(actor + 2u);
            if ((uint32)identity == r_u32(0x80116AB0u))
            {
                if (!r_u32(0x8012F9B8u))
                    penalty = -20;
                goto score_table;
            }
            penalty = -40;
        }
    }
    identity = r_s16(actor + 2u);
score_table:
    offset = sf_control_offset_8003194C(identity, (sint32)r_u32(0x80116AB0u));
    w_u16(control + 88u, (uint16)((r_u8(0x8010C398u + offset) & 0x3Fu) + (uint32)penalty));
    for (i = 0; i < 15u; ++i)
    {
        sum = r_u16(control + 88u);
        sum += r_u16(control + 52u + 2u * i);
        w_u16(control + 88u, (uint16)sum);
    }
    if ((sint32)(sum << 16) < 0)
        w_u16(control + 88u, 0);
    result = r_u32(0x80116AB0u);
    if ((uint32)a1 != result)
        return result;
    result = r_s16(control + 88u) < 15;
    if (!result)
        return result;
    result = r_u32(control + 4u) & 2u;
    if (!result)
        return result;
    result = r_u8(0x80116B7Cu);
    if (!result)
        return result;
    identity = r_s16(actor + 2u);
    offset = sf_control_offset_8003194C(identity, a1);
    if (((r_u32(0x8010C390u + offset) >> 3) & 7u) == 1u)
        w_u16(control + 88u, 15);
    return 15u;
}

// FUNCTION_MARKER 0x8001D5ACu 0x8001d5ac
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
/* both profile readers produce four words before publishing their private output */
static void sf_camera_profile_native(uint32 mode, uint32 offset, uint32 output[4])
{
    uint32 record = r_u32(0x80119208) + 60 * mode;
    uint32 profile = r_u32(record);
    uint32 source = r_u32(0x80119204) + 168 * profile + offset;
    uint32 a = r_u32(source);
    uint32 b = r_u32(source + 4);
    uint32 c = r_u32(source + 8);
    uint32 d = r_u32(source + 12);
    output[0] = a;
    output[1] = b;
    output[2] = c;
    output[3] = d;
}

sint32 sub_8001D5AC(void)
{
    uint32 camera, primary, secondary, actor, matrix, pose, attachment;
    uint32 position[4], height, ground, difference, destination;
    sint32 slot;
    FUNCTION_MARKER(0x8001D5AC, "SCUS_942.40");
    camera = r_u32(0x80115D84);
    sub_800189FC(camera, 0, 1, 0);
    camera = r_u32(0x80115D84);
    primary = r_u32(camera + 0xD14);
    sub_800189FC(camera, 0, 2, 0);
    secondary = r_u32(r_u32(0x80115D84) + 0xD14);
    for (slot = 0; slot < 2; ++slot)
    {
        actor = r_u32(slot == 0 ? 0x80119194 : 0x80119198);
        if (!actor)
            continue;
        matrix = r_u32(r_u32(actor + 8) + 12);
        if (matrix != primary && matrix != secondary)
            continue;
        if (!r_u32(actor + 12))
            continue;
        if ((uint32)r_u8(actor + 34) - 1 >= 2)
            continue;
        sf_camera_profile_native(r_u32(0x801191EC), matrix == primary ? 0 : 16, position);
        if ((uint8)sub_8001C960(6) || (uint8)sub_8001C960(7) || (uint8)sub_8001C960(8))
            goto publish;
        pose = r_u32(actor + 12);
        if (pose)
        {
            attachment = r_u32(pose + 416);
            if (attachment && r_u32(attachment) == 1)
                goto publish;
            pose = r_u32(actor + 12);
        }
        if (!r_u8(pose + 264))
            goto publish;
        if (pose && r_u32(pose + 416))
        {
            (void)r_u32(matrix + 20);
            height = 0 - r_u32(matrix + 24);
            (void)r_u32(matrix + 28);
            ground = sub_80088ACC(actor, 1);
            difference = height - ground;
            if (slot == 0 && r_u32(0x801191EC) == 12 && r_u32(0x801191F0) != 9)
                position[1] -= 32;
            else if ((sint32)difference < 234)
                position[1] = position[1] + 105 - difference;
        }
        else
        {
            pose = r_u32(actor + 12);
            (void)r_u32(matrix + 20);
            ground = r_u32(pose + 300);
            height = 0 - r_u32(matrix + 24);
            (void)r_u32(matrix + 28);
            difference = height - ground;
            if ((sint32)difference < 234)
                position[1] = position[1] + 105 - difference;
            if (r_u32(0x801191EC) == 5)
            {
                attachment = r_u32(actor + 16);
                if (r_u8(attachment + 8) == 2 || (r_u32(attachment) & 0x100000))
                    position[1] -= 32;
            }
        }
    publish:
        camera = r_u32(0x80115D84);
        destination = camera + (matrix == primary ? 0x10C : 0x198);
        w_u32(destination, position[0]);
        w_u32(destination + 4, position[1]);
        w_u32(destination + 8, position[2]);
        w_u32(destination + 12, position[3]);
    }
    return 0;
}

// FUNCTION_MARKER 0x8004B20Cu 0x8004b20c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_actor_turn_step_8004B20C(sint32 value)
{
    if (value >= 0)
        return value >> 12;
    return (sint32)(0u - (uint32)((sint32)(0u - (uint32)value) >> 12));
}

static sint32 sf_actor_turn_wrap_8004B20C(sint32 value)
{
    if (value > 2048)
        return (sint32)((uint32)value - 4096u);
    if (value < -2048)
        return (sint32)((uint32)value + 4096u);
    return value;
}

static uint32 sf_actor_turn_direction_values(sint32 a1, uint32 a2, uint32 *native_output)
{
    uint32 actor = (uint32)a1, body = r_u32(actor + 12u);
    uint32 flags = r_u32(body + 404u);
    uint32 route = r_u32(body + 408u), result = body, mode, next_mode;
    uint32 player, table, x, y, z, fourth;
    sint32 heading, target, factor, applied, remaining, unused_pitch, unused_roll;
    uint32 delta, destination;
    if ((flags & 0x104u) != 4u)
        return result;
    player = r_u32(0x801169D4u);
    table = r_u32(0x80115CCCu);
    if (actor == r_u32(table + 76u * player + 52u))
        return native_output ? sf_player_turn_direction_native(native_output) : sub_80038E1C(a2);
    x = r_u32(route + 24u);
    y = r_u32(route + 28u);
    z = r_u32(route + 32u);
    fourth = r_u32(route + 36u);
    if (native_output)
        native_output[0] = x;
    else
        w_u32(a2, x);
    if (native_output)
        native_output[1] = y;
    else
        w_u32(a2 + 4u, y);
    if (native_output)
        native_output[2] = z;
    else
        w_u32(a2 + 8u, z);
    if (native_output)
        native_output[3] = fourth;
    else
        w_u32(a2 + 12u, fourth);
    if (!(native_output ? native_output[0] : r_u32(a2)) && !(native_output ? native_output[1] : r_u32(a2 + 4u)) && !(native_output ? native_output[2] : r_u32(a2 + 8u)))
        return 0u;
    unused_pitch = sf_actor_turn_step_8004B20C(r_s32(r_u32(actor + 12u) + 208u));
    heading = sf_actor_turn_step_8004B20C(r_s32(r_u32(actor + 12u) + 212u));
    unused_roll = sf_actor_turn_step_8004B20C(r_s32(r_u32(actor + 12u) + 216u));
    unused_pitch = sf_actor_turn_wrap_8004B20C((sint32)(r_u32(r_u32(actor + 12u) + 192u) + (uint32)unused_pitch));
    heading = sf_actor_turn_wrap_8004B20C((sint32)(r_u32(r_u32(actor + 12u) + 196u) + (uint32)heading));
    unused_roll = sf_actor_turn_wrap_8004B20C((sint32)(r_u32(r_u32(actor + 12u) + 200u) + (uint32)unused_roll));
    (void)unused_pitch;
    (void)unused_roll;
    x = (native_output ? native_output[0] : r_u32(a2));
    z = (native_output ? native_output[2] : r_u32(a2 + 8u));
    target = ratan2((sint32)x, (sint32)z);
    if (r_u32(r_u32(actor + 16u)) & 0x4000000u)
        factor = 0;
    else
    {
        mode = r_u32(route + 60u);
        if (mode == 5u || mode - 8u < 2u)
        {
            next_mode = r_u32(route + 64u);
            if (next_mode != 5u && next_mode - 8u >= 2u)
                factor = 0;
            else
                factor = 1;
        }
        else
            factor = 1;
        if (factor)
        {
            if (r_u8(r_u32(actor + 16u) + 8u) == 9u)
                factor = 0;
            else
            {
                mode = r_u32(route + 60u);
                if (mode == 5u || mode - 8u < 2u)
                {
                    next_mode = r_u32(route + 64u);
                    if (next_mode == 5u || next_mode - 8u < 2u)
                        factor = r_s32(route);
                    else
                        factor = r_s32(route + 4u);
                }
                else
                    factor = r_s32(route + 4u);
            }
        }
    }
    sf_angle_step_native(heading, target, factor, 1u, &applied, &remaining);
    delta = (uint32)applied << 12;
    body = r_u32(actor + 12u);
    destination = body + (factor == 4096 ? 212u : 228u);
    result = r_u32(destination) + delta;
    w_u32(destination, result);
    return result;
}

uint32 sub_8004B20C(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8004B20Cu, "SCUS_942.40");
    return sf_actor_turn_direction_values(a1, a2, NULL);
}

uint32 sf_actor_turn_direction_native(uint32 actor, uint32 output[4])
{
    return sf_actor_turn_direction_values((sint32)actor, 0, output);
}

// FUNCTION_MARKER 0x80096708u 0x80096708
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_contact_plane_values(uint32 contact, SF_NATIVE_CONTACT *native_query)
{
    uint32 polygon = (native_query ? native_query->polygon : r_u32(contact + 36));
    {
        if (native_query)
            native_query->valid = 0;
        else
            w_u8(contact + 56, 0);
    }
    sint32 normal_x = r_s16(r_u32(polygon + 8));
    sint32 normal_y = r_s16(r_u32((native_query ? native_query->polygon : r_u32(contact + 36)) + 8) + 2);
    sint32 normal_z = r_s16(r_u32((native_query ? native_query->polygon : r_u32(contact + 36)) + 8) + 4);
    uint32 motion[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 value = (native_query ? native_query->velocity[axis] : r_u32(contact + 20 + axis * 4));
        if ((sint32)value < 0)
            motion[axis] = 0 - (uint32)((sint32)(0 - value) >> 12);
        else
            motion[axis] = (sint32)value >> 12;
    }
    uint32 amount = 0 - (motion[0] * (uint32)normal_x + motion[1] * (uint32)normal_y + motion[2] * (uint32)normal_z);
    if ((sint32)amount < -21696)
        return 1;

    uint32 vertex = r_u32((native_query ? native_query->polygon : r_u32(contact + 36)) + 20);
    uint32 center_x = (native_query ? native_query->center[0] : r_u32(contact));
    uint32 relative_x = center_x - (uint32)r_s16(vertex);
    vertex = r_u32((native_query ? native_query->polygon : r_u32(contact + 36)) + 20);
    uint32 center_y = (native_query ? native_query->center[1] : r_u32(contact + 4));
    uint32 relative_y = center_y - (uint32)r_s16(vertex + 2);
    vertex = r_u32((native_query ? native_query->polygon : r_u32(contact + 36)) + 20);
    sint32 vertex_z = r_s16(vertex + 4);
    uint32 center_z = (native_query ? native_query->center[2] : r_u32(contact + 8));
    uint32 relative_z = center_z - (uint32)vertex_z;
    uint32 distance = relative_x * (uint32)normal_x + relative_y * (uint32)normal_y + relative_z * (uint32)normal_z;
    relative_x <<= 12;
    relative_y <<= 12;
    relative_z <<= 12;
    uint32 radius = (native_query ? (uint32)native_query->radius : r_u32(contact + 16)) << 12;
    uint32 separation = distance - amount - radius;
    if ((native_query ? native_query->separation_limit : r_s32(contact + 40)) < (sint32)separation)
        return (sint32)separation;
    uint32 tolerance = (native_query ? (uint32)native_query->tolerance : r_u32(contact + 44));
    if ((sint32)distance < (sint32)(0 - tolerance))
        return 1;

    {
        if (native_query)
            native_query->valid = 1;
        else
            w_u8(contact + 56, 1);
    }
    sint32 threshold = (native_query ? native_query->motion_limit : r_s32(contact + 52));
    {
        if (native_query)
            native_query->distance = distance;
        else
            w_u32(contact + 60, distance);
    }
    {
        if (native_query)
            native_query->amount = amount;
        else
            w_u32(contact + 64, amount);
    }
    uint32 x, y, z;
    if (threshold < (sint32)amount)
    {
        sint32 ratio = sub_800C6D90((sint32)distance, amount);
        x = sub_800C6D4C((native_query ? (sint32)native_query->velocity[0] : r_s32(contact + 20)), ratio);
        y = sub_800C6D4C((native_query ? (sint32)native_query->velocity[1] : r_s32(contact + 24)), ratio);
        z = sub_800C6D4C((native_query ? (sint32)native_query->velocity[2] : r_s32(contact + 28)), ratio);
    }
    else
    {
        sint32 extent = (sint32)(amount - distance);
        uint32 delta_x = sub_800C6D4C(normal_x, extent);
        uint32 delta_y = sub_800C6D4C(normal_y, extent);
        uint32 delta_z = sub_800C6D4C(normal_z, extent);
        x = (native_query ? native_query->velocity[0] : r_u32(contact + 20)) + delta_x;
        y = (native_query ? native_query->velocity[1] : r_u32(contact + 24)) + delta_y;
        z = (native_query ? native_query->velocity[2] : r_u32(contact + 28)) + delta_z;
    }
    {
        if (native_query)
            native_query->intersection[0] = relative_x + x;
        else
            w_u32(contact + 68, relative_x + x);
    }
    {
        if (native_query)
            native_query->intersection[1] = relative_y + y;
        else
            w_u32(contact + 72, relative_y + y);
    }
    uint32 result = relative_z + z;
    {
        if (native_query)
            native_query->intersection[2] = result;
        else
            w_u32(contact + 76, result);
    }
    return (sint32)result;
}

sint32 sub_80096708(uint32 contact)
{
    FUNCTION_MARKER(0x80096708, "SCUS_942.40");
    return sf_contact_plane_values(contact, NULL);
}

sint32 sf_contact_plane_native(SF_NATIVE_CONTACT *query)
{
    return sf_contact_plane_values(0, query);
}

sint32 sub_800D6C14(uint32 list, uint32 force_scan, uint32 include_marked)
{
    FUNCTION_MARKER(0x800D6C14, "SCUS_942.40");
    uint32 row = list - 4;
    for (;;)
    {
        row += 4;
        uint32 geometry = r_u32(row + 4);
        if (geometry == 0xFFFFFFFF)
            return 0;
        w_u32(0x800D6C0C, r_u32(0x800D6C0C) + 1);
        sint32 lower_y = r_s16(geometry + 16);
        if (!force_scan)
        {
            sint32 upper_y = r_s16(geometry + 18);
            sint32 left_x = r_s16(geometry + 8);
            sint32 near_z = r_s16(geometry + 10);
            sint32 right_x = r_s16(geometry + 12);
            sint32 far_z = r_s16(geometry + 14);
            uint32 height = (uint32)((upper_y + lower_y) >> 1) << 16;
            uint32 left = (left_x & 0xFFFF) | height;
            uint32 right = (right_x & 0xFFFF) | height;
            sf_gte_write_data(0, left);
            sf_gte_write_data(1, near_z);
            sf_gte_write_data(2, left);
            sf_gte_write_data(3, far_z);
            sf_gte_write_data(4, right);
            sf_gte_write_data(5, near_z);
            sf_gte_execute(0x280030);
            uint32 depth0 = sf_gte_read_data(17);
            uint32 depth1 = sf_gte_read_data(18);
            uint32 depth2 = sf_gte_read_data(19);
            uint32 screen0 = sf_gte_read_data(12);
            uint32 screen1 = sf_gte_read_data(13);
            uint32 screen2 = sf_gte_read_data(14);
            sf_gte_write_data(0, right);
            sf_gte_write_data(1, far_z);
            sf_gte_execute(0x180001);
            uint32 depth3 = sf_gte_read_data(19);
            uint32 sum = sf_polygon_checked_add(depth0, depth1, 0x800D6D18);
            sum = sf_polygon_checked_add(sum, depth2, 0x800D6D1C);
            sum = sf_polygon_checked_add(sum, depth3, 0x800D6D20);
            if (!sum)
                continue;
            if (depth0 && depth1)
            {
                uint32 screen3 = sf_gte_read_data(14);
                if (depth2 && depth3 && !(((screen0 ^ screen1) | (screen0 ^ screen2) | (screen0 ^ screen3)) & 0x8000))
                    continue;
            }
        }

        w_u32(0x800D6C10, r_u32(0x800D6C10) + 1);
        sint32 groups = (r_s16(geometry + 6) + 2) / 3;
        uint32 offset = r_u32(geometry + 36);
        uint32 polygon = geometry + 44;
        uint32 vertices = sf_polygon_checked_add(offset, geometry, 0x800D6DA0);
        uint32 vertex_cursor = vertices;
        uint32 scratch = 0x1F800000;
        do
        {
            for (uint32 component = 0; component != 6; ++component)
                sf_gte_write_data(component, r_u32(vertex_cursor + component * 4));
            sf_gte_execute(0x280030);
            vertex_cursor += 24;
            groups = sf_polygon_checked_add(groups, 0xFFFFFFFF, 0x800D6DD8);
            w_u32(scratch, sf_gte_read_data(12));
            w_u32(scratch + 4, sf_gte_read_data(17));
            w_u32(scratch + 12, sf_gte_read_data(13));
            w_u32(scratch + 16, sf_gte_read_data(18));
            w_u32(scratch + 24, sf_gte_read_data(14));
            w_u32(scratch + 28, sf_gte_read_data(19));
            scratch += 36;
        } while (groups != 0);

        sint32 polygons = r_s16(geometry + 4);
        do
        {
            uint32 flags = r_u32(polygon);
            uint32 indices0 = r_u32(polygon + 4);
            uint32 indices1 = r_u32(polygon + 8);
            uint32 screen0 = r_u32(0x1F800000 + ((indices0 >> 22) & 0x3FC));
            uint32 screen1 = r_u32(0x1F800000 + ((indices1 >> 14) & 0x3FC));
            uint32 screen2 = r_u32(0x1F800000 + ((indices1 >> 22) & 0x3FC));
            uint32 screen3 = r_u32(0x1F800000 + ((indices1 << 2) & 0x3FC));
            uint32 differences = (screen0 ^ screen1) | (screen0 ^ screen2);
            if (flags & 0x80000000)
                differences |= screen0 ^ screen3;
            if ((flags & 0x7FFFFFFF) && (differences & 0x80000000) && (differences & 0x8000))
            {
                uint32 count = r_u32(0x80116A38);
                uint32 current_flags = r_u32(polygon);
                if ((sint32)count < 20 && (include_marked || !(current_flags & 0x40000000)))
                {
                    uint32 result = sf_polygon_checked_add(0x8012FC08, count << 3, 0x800D6EEC);
                    w_u32(result, polygon);
                    w_u32(result + 4, vertices);
                    w_u32(0x80116A38, count + 1);
                }
            }
            --polygons;
            polygon += 16;
        } while (polygons > 0);
    }
}

// FUNCTION_MARKER 0x8007DFD4u 0x8007dfd4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8007DFD4(uint32 request)
{
    FUNCTION_MARKER(0x8007DFD4u, "SCUS_942.40");
    uint32 entity = r_u32(request + 4u);
    uint32 status = r_u32(entity + 16u);
    uint8 kind = r_u8(status + 8u);
    uint32 flags;
    uint32 record;
    uint32 actors;
    uint32 mode;
    uint32 mask;
    sint32 identity;
    uint8 program;
    uint8 enabled;
    if (kind == 7u)
        return 0;
    flags = r_u32(status);
    if (flags & 0x2000u)
        return 0;
    if (kind == 9u || (flags & 0x400u))
        return 0;
    if (kind == 8u)
    {
        if (!(flags & 0x200000u))
            goto disabled;
        identity = r_s16(entity + 2u);
        actors = r_u32(0x80115CCCu);
        record = actors + 76u * (uint32)identity;
        program = r_u8(record + 36u);
        if (program)
        {
            if (program == 19u)
                goto disabled;
        }
        else if ((r_u32(record + 36u) & 0x3000u) == 0x1000u)
            goto disabled;
        entity = r_u32(request + 4u);
        identity = r_s16(entity + 2u);
        actors = r_u32(0x80115CCCu);
        record = actors + 76u * (uint32)identity;
        program = r_u8(record + 36u);
        if (program)
        {
            if (program == 20u)
                goto disabled;
        }
        else if ((r_u32(record + 36u) & 0x3000u) == 0x2000u)
            goto disabled;
        mode = 1u;
        enabled = 0u;
        goto publish;
    }
    identity = r_s16(entity + 2u);
    actors = r_u32(0x80115CCCu);
    record = actors + 76u * (uint32)identity;
    program = r_u8(record + 36u);
    if (program)
    {
        if (program == 19u)
            goto unarmed;
    }
    else
    {
        mask = r_u32(record + 36u) & 0x3000u;
        if (mask != 0x2000u)
            goto unarmed;
    }
    entity = r_u32(request + 4u);
    identity = r_s16(entity + 2u);
    actors = r_u32(0x80115CCCu);
    record = actors + 76u * (uint32)identity;
    program = r_u8(record + 36u);
    if (program)
    {
        if (program == 20u)
            goto unarmed;
    }
    else if ((r_u32(record + 36u) & 0x3000u) == 0x2000u)
        goto unarmed;
    entity = r_u32(request + 4u);
    status = r_u32(entity + 16u);
    program = r_u8(status + 9u);
    if (program == 2u)
    {
        mode = 1u;
        enabled = 1u;
    }
    else if (program == 6u)
    {
        mode = 1u;
        enabled = (r_u32(status) & 2u) != 0u;
    }
    else if (program == 3u)
    {
        mode = 2u;
        enabled = 1u;
    }
    else if (program == 7u)
    {
        mode = 2u;
        enabled = (r_u32(status) & 2u) != 0u;
    }
    else
        goto disabled;
    goto publish;
unarmed:
    entity = r_u32(request + 4u);
    status = r_u32(entity + 16u);
    if (r_u8(status + 8u) == 2u && !(r_u32(status) & 2u))
        goto disabled;
    mode = 0u;
    enabled = 1u;
    goto publish;
disabled:
    mode = 0u;
    enabled = 0u;
publish:
    w_u32(request + 40u, mode);
    w_u8(request + 44u, enabled);
    entity = r_u32(request + 4u);
    status = r_u32(entity + 16u);
    if ((r_u32(status) & 0x1000000u) && r_u32(request + 40u) == 1u)
        w_u32(request + 40u, 0u);
    return 1;
}

static sint32 sf_actor_impact_delay_values(sint32 identity, sint32 target, const uint32 *native_target)
{
    uint32 objects, actor, row, kind, flags, model, position[3], distance;
    sint32 actor_identity, direction[3], result;
    objects = r_u32(0x80115CCCu);
    actor = r_u32(objects + 76u * (uint32)identity + 52u);
    actor_identity = r_s16(actor + 2u);
    row = objects + 76u * (uint32)actor_identity;
    kind = r_u8(row + 36u);
    if (!kind)
    {
        flags = r_u32(row + 36u) & 0x3000u;
        kind = flags == 0x1000u ? 19u : flags == 0x2000u ? 20u : 0u;
    }
    if (r_u32(0x80115E80u) && (uint32)identity == r_u32(0x80116AB0u))
    {
        if (kind - 12u < 2u || kind == 18u)
            return 0;
    }
    if (kind - 6u < 2u)
        return 0;
    if ((uint32)r_u8(actor + 34u) - 1u < 2u && ((uint32)identity == r_u32(0x80116AB0u) || (r_u32(r_u32(actor + 28u) + 32u) & 0x200u)))
    {
        if (!sf_inventory_world_position_native(actor, position))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "8004CD24: required inventory origin is unavailable\n"));
            abort();
        }
    }
    else
    {
        actor_identity = r_s16(actor + 2u);
        if (actor_identity == 666)
            return 0;
        objects = r_u32(0x80115CCCu);
        row = r_u32(objects + 76u * (uint32)actor_identity);
        if (r_s16(r_u32(0x80116B98u) + 20u * row) != 3)
            return 0;
        model = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 16u);
        position[0] = r_u32(model + 20u);
        position[1] = r_u32(model + 24u);
        position[2] = r_u32(model + 28u);
        position[1] = 0u - position[1];
        direction[0] = r_s16(model + 4u);
        direction[1] = r_s16(model + 10u);
        direction[2] = r_s16(model + 16u);
        direction[1] = -direction[1];
        direction[0] = sub_800C6D4C(direction[0], 256);
        direction[1] = sub_800C6D4C(direction[1], 256);
        direction[2] = sub_800C6D4C(direction[2], 256);
        position[0] += (uint32)direction[0];
        position[1] += (uint32)direction[1];
        position[2] += (uint32)direction[2];
    }
    if (native_target)
        sf_spatial_distance_native(position, native_target, &distance);
    else
        sf_spatial_distance_native_guest(position, (uint32)target, &distance);
    actor_identity = r_s16(actor + 2u);
    if ((uint32)actor_identity == r_u32(0x80116AB0u))
        kind = r_u32(0x80115FB8u);
    else
    {
        objects = r_u32(0x80115CCCu);
        kind = r_u8(objects + 76u * (uint32)actor_identity + 36u);
    }
    result = kind == 16u ? (sint32)distance >> 7 : (sint32)(distance - 512u) >> 9;
    return result < 0 ? 0 : result;
}

sint32 sub_8004CD24(sint32 identity, sint32 target)
{
    FUNCTION_MARKER(0x8004CD24u, "SCUS_942.40");
    return sf_actor_impact_delay_values(identity, target, NULL);
}

sint32 sf_actor_impact_delay_native(sint32 identity, const uint32 target[3])
{
    return sf_actor_impact_delay_values(identity, 0, target);
}

uint32 sf_directed_impact_mixed_native(sint32 source, sint32 identity, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction)
{
    return (uint32)sf_directed_impact_values(source, identity, position, (sint32)direction, native_position, native_direction);
}
