#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

static void sf_park2_launch_matrix(uint32 actor, uint16 coefficients[9])
{
    uint32 index;
    for (index = 0; index < 9; ++index)
    {
        uint32 matrix = r_u32(r_u32(r_u32(actor + 8) + 24) + 32);
        uint16 value = r_u16(matrix + 2 * index);
        coefficients[index] = index & 1 ? (uint16)(0 - value) : value;
    }
}

static uint32 sf_park2_launch_root_word(uint32 actor, uint32 offset)
{
    return r_u32(r_u32(r_u32(r_u32(actor + 8) + 24)) + offset);
}

sint32 sf_park2_8014844C(uint32 target)
{
    FUNCTION_MARKER(0x8014844C, "FULL.PARK2.OVL");
    uint32 index, packet, node, resource, scene, actor, player, model, value;
    uint32 origin[4], target_xz[4], point[4], distance, player_y, actor_y;
    uint32 destination, random_value, red, green, blue, slot, flags;
    uint16 coefficients[9];
    sint32 delta[3], direction[3], steps, divisor, vertical, vertical_velocity;
    SF_TARGET_RAY ray;
    if (!target)
        return -1;
    index = r_u32(0x8014A3E8);
    packet = 0x8014AB20 + 48 * index;
    value = r_u32(packet);
    node = 0x8014BD48 + 12 * index;
    if (!value)
    {
        resource = r_u32(0x80115D84);
        if (!sf_model_object_native(resource, &scene))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: PARK2 launch requires a scene resource\n"));
            abort();
        }
        sub_800C7BB0(scene, packet);
    }
    if (!sf_inventory_world_position_native(r_u32(0x8014A3FC), origin))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: PARK2 launch requires an actor origin\n"));
        abort();
    }
    origin[3] = 0;
    delta[0] = (sint32)(r_u32(target) - origin[0]);
    delta[1] = (sint32)(r_u32(target + 4) - origin[1]);
    delta[2] = (sint32)(r_u32(target + 8) - origin[2]);
    target_xz[0] = r_u32(target);
    target_xz[2] = r_u32(target + 8);
    sf_vector_planar_distance_native(target_xz, origin, &distance);
    actor = r_u32(0x8014A3FC);
    sf_park2_launch_matrix(actor, coefficients);
    point[3] = coefficients[6] | ((uint32)coefficients[7] << 16);
    direction[0] = -(sint32)(sint16)coefficients[1];
    direction[2] = -(sint32)(sint16)coefficients[7];
    player = r_u32(0x80116B9C);
    (void)sf_park2_launch_root_word(player, 20);
    player_y = sf_park2_launch_root_word(player, 24);
    (void)sf_park2_launch_root_word(player, 28);
    (void)sf_park2_launch_root_word(actor, 20);
    actor_y = sf_park2_launch_root_word(actor, 24);
    (void)sf_park2_launch_root_word(actor, 28);
    direction[1] = (sint32)(player_y - actor_y);
    index = r_u32(0x8014A3E8);
    ray.origin = origin;
    ray.vector = (const uint32 *)direction;
    ray.actor = 0;
    ray.excluded = 0;
    ray.length = 6400;
    ray.status = 0;
    ray.point = 0x8014A6A0 + (index << 4);
    ray.normal = r_u32(actor + 20) + 132;
    ray.metadata = 0;
    ray.collection_status = 0;
    ray.collection = 0;
    sf_target_direction_ray_native(&ray);
    player = r_u32(0x80116B9C);
    index = r_u32(0x8014A3E8);
    model = r_u32(player + 12);
    actor = r_u32(0x8014A3FC);
    value = r_u32(model + 300);
    w_u32(0x8014A6A4 + (index << 4), value);
    destination = 0x8014B8C8 + (index << 4);
    w_u32(destination, r_u32(r_u32(actor + 20) + 132));
    w_u32(destination + 4, r_u32(r_u32(actor + 20) + 136));
    w_u32(destination + 8, r_u32(r_u32(actor + 20) + 140));
    steps = (sint32)distance / 48;
    divisor = steps + 1;
    if (divisor == 0)
        xport_mips_break(7);
    if (divisor == -1 && delta[1] == (-2147483647 - 1))
        xport_mips_break(6);
    vertical = delta[1] / divisor;
    vertical_velocity = (sint32)((uint32)vertical + (uint32)steps);
    delta[1] = 0;
    sf_vector_normalize_native(delta);
    actor = r_u32(0x8014A3FC);
    point[0] = origin[0] + (uint32)delta[0];
    point[2] = origin[2] + (uint32)delta[2];
    point[1] = origin[1] + (uint32)vertical_velocity * (uint32)steps;
    sf_aim_position_native(actor, point, 1, 0);
    actor = r_u32(0x8014A3FC);
    sf_park2_launch_matrix(actor, coefficients);
    delta[0] = -(sint32)(sint16)coefficients[1];
    delta[1] = 0;
    delta[2] = -(sint32)(sint16)coefficients[7];
    sf_vector_normalize_native(delta);
    delta[1] = vertical_velocity;
    delta[0] /= 85;
    delta[2] /= 85;
    w_u16(node + 4, delta[0]);
    model = r_u32(node);
    w_u16(node + 6, delta[1]);
    w_u16(node + 8, delta[2]);
    if (r_u32(model + 32))
        sf_model_set_position_native(model, 0, origin);
    else
    {
        w_u32(model + 20, origin[0]);
        model = r_u32(node);
        w_u32(model + 24, 0 - origin[1]);
        model = r_u32(node);
        w_u32(model + 28, origin[2]);
    }
    index = r_u32(0x8014A3E8);
    w_u32(packet + 40, 0x04000400);
    w_u32(packet + 32, 0x04000400);
    w_u32(packet + 24, 0x04000400);
    w_u32(packet + 16, 0x04000400);
    if ((index & 15) == 3)
    {
        slot = 0x8014A598 + 44 * (uint32)((sint32)index >> 4);
        random_value = sub_800EC8F4() & 0xFFF;
        red = (220 * random_value) >> 12;
        green = (200 * random_value) >> 12;
        blue = (160 * random_value) >> 12;
        sub_800CD630(slot);
        flags = (sub_800EC8F4() & 0xFF) | 0x100;
        sub_800CD624(slot, flags, (blue << 16) + (green << 8) + red);
    }
    if (r_u32(0x8014A648))
    {
        random_value = sub_800EC8F4() & 0xFFF;
        red = (180 * random_value) >> 12;
        green = (160 * random_value) >> 12;
        blue = (120 * random_value) >> 12;
        sub_800CD624(0x8014A648, 128, (blue << 16) + (green << 8) + red);
    }
    else
        sub_800CD630(0x8014A648);
    index = r_u32(0x8014A3E8) + 1;
    w_u32(0x8014A3E8, index);
    if ((sint32)index >= 72)
        w_u32(0x8014A3E8, 0);
    return steps;
}
