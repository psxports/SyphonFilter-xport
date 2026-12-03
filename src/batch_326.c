#include "game_draft.h"
#include "batch.h"

static sint32 sf_park2_shift(uint32 value, uint32 amount)
{
    return (sint32)((value >> amount) | ((value & 0x80000000u) ? (~0u << (32u - amount)) : 0u));
}

static uint32 sf_park2_magnitude(uint32 value)
{
    return (sint32)value < 0 ? 0u - value : value;
}

static sint32 sf_park2_half_extent(uint16 value)
{
    sint32 half = (sint16)value / 2;
    return half < 0 ? -half : half;
}

static uint32 sf_park2_quarter(uint32 value)
{
    if ((sint32)value < 0)
        value += 3u;
    return (uint32)sf_park2_shift(value, 2u);
}

static uint32 sf_park2_required_model(uint32 resource, uint32 site)
{
    uint32 model;
    if (!sf_model_object_native(resource, &model))
    {
        /* authorized repair: reject missing or stale required model output */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF PARK2 80147A94: missing required model at %08X\n", site));
        abort();
    }
    return model;
}

static void sf_park2_reflect_velocity(uint32 vector[3], uint32 normal)
{
    uint32 nx = r_u32(normal);
    uint32 dot = (uint32)sub_800C6D4C((sint32)vector[0], (sint32)nx);
    uint32 ny = r_u32(normal + 4u);
    uint32 second = (uint32)sub_800C6D4C((sint32)vector[1], (sint32)ny);
    uint32 nz = r_u32(normal + 8u);
    uint32 third = (uint32)sub_800C6D4C((sint32)vector[2], (sint32)nz);
    dot += second;
    dot += third;
    nx = r_u32(normal);
    uint32 dx = (uint32)sub_800C6D4C((sint32)nx, (sint32)(dot << 1));
    ny = r_u32(normal + 4u);
    uint32 dy = (uint32)sub_800C6D4C((sint32)ny, (sint32)(dot << 1));
    nz = r_u32(normal + 8u);
    uint32 dz = (uint32)sub_800C6D4C((sint32)nz, (sint32)(dot << 1));
    vector[0] -= dx;
    vector[1] -= dy;
    vector[2] -= dz;
}

static void sf_park2_model_position(uint32 node, uint32 position[3])
{
    position[0] = r_u32(r_u32(node) + 20u);
    uint32 y = r_u32(r_u32(node) + 24u);
    position[2] = r_u32(r_u32(node) + 28u);
    position[1] = 0u - y;
}

static uint32 sf_park2_pack(uint32 x, uint32 y)
{
    return (x & 0xFFFFu) | (y << 16);
}

/* original: FULL.PARK2.OVL 80147A94..8014844C, complete MIPS and pseudocode */
static uint32 sub_80147A94(uint32 resource)
{
    FUNCTION_MARKER(0x80147A94u, "FULL.PARK2.OVL");
    uint32 hit = r_u8(0x801169C0u);
    uint32 model = sf_park2_required_model(resource, 0x80147AC8u);
    sub_800C8D98(model);
    uint32 player_address = r_u32(r_u32(0x80116B9Cu) + 12u);
    uint32 player[4];
    player[0] = r_u32(player_address);
    player[1] = r_u32(player_address + 4u);
    player[2] = r_u32(player_address + 8u);
    player[3] = r_u32(player_address + 12u);

    for (uint32 index = 0; index < 72u; ++index)
    {
        uint32 packet = 0x8014AB20u + 48u * index;
        uint32 next_packet = index == 71u ? 0x8014AB20u : packet + 48u;
        if (!r_u32(packet))
            continue;
        uint32 node = 0x8014BD48u + 12u * index;
        uint16 vertical = r_u16(node + 6u);
        uint32 transform = r_u32(node);
        w_u16(node + 6u, (uint16)(vertical - 2u));
        uint32 position[3];
        position[0] = r_u32(transform + 20u);
        uint32 y = r_u32(r_u32(node) + 24u);
        position[2] = r_u32(r_u32(node) + 28u);
        position[1] = 0u - y;
        vertical = r_u16(node + 6u);
        uint32 target_y = r_u32(0x8014A6A4u + 16u * index);
        sint32 half = sf_park2_half_extent(vertical);
        if ((sint32)sf_park2_magnitude(position[1] - target_y) < half)
        {
            sf_park2_effect_queue_position_native((sint32)index, position, model);
            continue;
        }

        uint16 horizontal = r_u16(node + 4u);
        uint32 target_x = r_u32(0x8014A6A0u + 16u * index);
        half = sf_park2_half_extent(horizontal);
        uint32 model_x = r_u32(r_u32(node) + 20u);
        uint32 reflect = (sint32)sf_park2_magnitude(model_x - target_x) < half;
        if (!reflect)
        {
            uint16 forward = r_u16(node + 8u);
            uint32 target_z = r_u32(0x8014A6A8u + 16u * index);
            half = sf_park2_half_extent(forward);
            uint32 model_z = r_u32(r_u32(node) + 28u);
            reflect = (sint32)sf_park2_magnitude(model_z - target_z) < half;
        }
        if (reflect)
        {
            position[0] = (uint32)r_s16(node + 4u);
            position[1] = (uint32)r_s16(node + 6u);
            position[2] = (uint32)r_s16(node + 8u);
            uint32 accumulator = 0x8014B8C8u + 16u * index;
            sf_park2_reflect_velocity(position, accumulator);
            w_u32(accumulator, 0u);
            w_u32(accumulator + 4u, 0u);
            w_u32(accumulator + 8u, 0u);
            w_u16(node + 4u, (uint16)sf_park2_shift(position[0], 2u));
            w_u16(node + 8u, (uint16)sf_park2_shift(position[2], 2u));
        }

        sf_park2_model_position(node, position);
        uint32 endpoint[3];
        if (r_u32(next_packet))
        {
            if (index == 71u)
            {
                transform = r_u32(0x8014BD48u);
                endpoint[0] = r_u32(transform + 20u);
                y = r_u32(transform + 24u);
                endpoint[2] = r_u32(transform + 28u);
                sint32 vx = r_s16(0x8014BD4Cu);
                endpoint[0] += (uint32)vx;
                sint32 vy = r_s16(0x8014BD4Eu);
                sint32 vz = r_s16(0x8014BD50u);
                endpoint[1] = 0u - y - 2u + (uint32)vy;
                endpoint[2] += (uint32)vz;
            }
            else
                sf_park2_model_position(node + 12u, endpoint);

            sint32 extent_x = sf_park2_shift(sf_park2_magnitude(endpoint[0] - position[0]), 3u);
            sint32 extent_y = sf_park2_shift(sf_park2_magnitude(endpoint[1] - position[1]), 3u);
            sint32 extent_z = sf_park2_shift(sf_park2_magnitude(endpoint[2] - position[2]), 3u);
            sint32 vx = r_s16(node + 4u);
            uint32 interpolate = (vx < 0 ? -vx : vx) < extent_x;
            if (!interpolate)
            {
                sint32 vy = r_s16(node + 6u);
                interpolate = (vy < 0 ? -vy : vy) < extent_y;
            }
            if (!interpolate)
            {
                sint32 vz = r_s16(node + 8u);
                interpolate = (vz < 0 ? -vz : vz) < extent_z;
            }
            if (interpolate)
            {
                endpoint[0] = position[0] + sf_park2_quarter(endpoint[0] - position[0]);
                endpoint[1] = position[1] + sf_park2_quarter(endpoint[1] - position[1]);
                endpoint[2] = position[2] + sf_park2_quarter(endpoint[2] - position[2]);
            }
        }
        else
        {
            endpoint[0] = position[0];
            endpoint[1] = position[1];
            endpoint[2] = position[2];
        }
        sf_project_world_native(endpoint, endpoint);
        position[0] += (uint32)r_s16(node + 4u);
        position[1] += (uint32)r_s16(node + 6u);
        position[2] += (uint32)r_s16(node + 8u);
        transform = r_u32(node);
        if (r_u32(transform + 32u))
            sf_model_set_position_native(transform, 0u, position);
        else
        {
            w_u32(transform + 20u, position[0]);
            w_u32(r_u32(node) + 24u, 0u - position[1]);
            w_u32(r_u32(node) + 28u, position[2]);
        }
        if ((sint32)endpoint[2] <= 0)
        {
            w_u32(packet + 40u, 0x04000400u);
            w_u32(packet + 32u, 0x04000400u);
            w_u32(packet + 24u, 0x04000400u);
            w_u32(packet + 16u, 0x04000400u);
            continue;
        }
        position[0] += (uint32)sf_park2_shift((uint32)(sint32)(sint16)r_u16(node + 4u), 1u);
        position[1] += (uint32)sf_park2_shift((uint32)(sint32)(sint16)r_u16(node + 6u), 1u);
        position[2] += (uint32)sf_park2_shift((uint32)(sint32)(sint16)r_u16(node + 8u), 1u);
        if (!hit)
        {
            uint32 distance;
            sf_vector_flat_length_native(position, player, &distance);
            if ((sint32)distance < 48)
            {
                hit = 1u;
                uint32 previous = sub_80015364(13u, 5u, 666, r_s32(0x80116AB0u), 0, 0, 0, 0);
                sub_8006CD10(0x80148E8Cu, r_u32(0x8014A3FCu), previous);
            }
        }
        sf_project_world_native(position, position);
        uint32 delta_x = position[0] - endpoint[0];
        uint32 delta_y = position[1] - endpoint[1];
        uint32 shift = 1u;
        if (r_u32(0x8014B8C8u + 16u * index) || r_u32(0x8014B8CCu + 16u * index) || r_u32(0x8014B8D0u + 16u * index))
            shift = 2u;
        uint32 width_x = (uint32)(sint32)(sint16)sf_park2_shift(delta_y << 16, 16u + shift);
        uint32 width_y = (uint32)(sint32)(sint16)sf_park2_shift(delta_x << 16, 16u + shift);
        sint32 depth = sf_park2_shift(endpoint[2], 2u);
        if ((sint32)position[2] < (sint32)endpoint[2])
            depth = sf_park2_shift(position[2], 2u);
        if (depth < 0)
            depth = 0;
        w_u32(packet + 4u, (3u * (uint32)depth) >> 2);
        w_u32(packet + 16u, sf_park2_pack(endpoint[0] - width_x, 0u - endpoint[1] - width_y));
        w_u32(packet + 24u, sf_park2_pack(endpoint[0] + width_x, width_y - endpoint[1]));
        w_u32(packet + 32u, sf_park2_pack(position[0] - width_x, 0u - position[1] - width_y));
        w_u32(packet + 40u, sf_park2_pack(position[0] + width_x, width_y - position[1]));
        uint32 red = (uint32)randPSX() & 0x7Fu;
        uint32 green = (uint32)randPSX() & 0xCFu;
        model = sf_park2_required_model(r_u32(0x80115D84u), 0x80148280u);
        uint32 color;
        if (r_u16(model + 6u) & 16u)
            color = (green + 48u) << 8;
        else
            color = (((uint32)randPSX() & 0xFFu) << 16) + ((green + 48u) << 8) + 128u + red;
        w_u32(packet + 12u, color | 0x2C000000u);
        uint8 flags = r_u8(packet + 15u);
        w_u8(packet + 15u, flags | 2u);
    }

    for (uint32 index = 0; index < 9u; ++index)
    {
        if (r_u32(0x8014B8A0u + 4u * index))
        {
            uint32 red = ((uint32)randPSX() & 31u) + 128u;
            uint32 green = (uint32)randPSX() & 31u;
            sub_800CD624(0x8014A40Cu + 44u * index, 100u, (((red >> 1) + green) << 8) + red);
        }
    }
    if (!hit)
    {
        for (uint32 index = 0; index < 9u; ++index)
        {
            if (r_u32(0x8014B8A0u + 4u * index))
            {
                uint32 first = r_u32(0x8014A678u + 4u * index) + 20u;
                uint32 target[3];
                target[0] = r_u32(first);
                target[2] = r_u32(first + 8u);
                uint32 distance;
                sf_vector_flat_length_native(target, player, &distance);
                if ((sint32)distance < 48)
                {
                    uint32 previous = sub_80015364(13u, 5u, 666, r_s32(0x80116AB0u), 0, 0, 0, 0);
                    return sub_8006CD10(0x80148E8Cu, r_u32(0x8014A3FCu), previous);
                }
            }
        }
    }
    return 0u;
}

const SF_PARK2_PENDING sf_park2_pending = {sub_80147A94};
