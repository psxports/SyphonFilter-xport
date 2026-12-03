#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

static sint32 sf_polygon_contains_values(uint32 point, uint32 polygon, uint32 valid, const uint32 *native_point, sint32 native_count, const sint32 (*native_vertices)[3], uint8 *native_valid)
{
    uint32 count;
    uint32 index = 0;
    uint32 current = polygon;
    if (native_valid)
        *native_valid = 1;
    else
        w_u8(valid, 1);
    count = (native_vertices ? (uint32)native_count : r_u32(polygon));
    if ((sint32)count <= 0)
        return 1;
    for (;;)
    {
        uint32 next = index + 1;
        uint32 following = next == count ? polygon : polygon + 16 * next;
        uint32 z = (native_vertices ? (uint32)native_vertices[index][2] : r_u32(current + 12));
        uint32 next_z = (native_vertices ? (uint32)native_vertices[next == count ? 0u : next][2] : r_u32(following + 12));
        uint32 dz = z - next_z;
        uint32 next_x = (native_vertices ? (uint32)native_vertices[next == count ? 0u : next][0] : r_u32(following + 4));
        uint32 x = (native_vertices ? (uint32)native_vertices[index][0] : r_u32(current + 4));
        uint32 dx = next_x - x;
        uint32 point_x = (native_point ? native_point[0] : r_u32(point));
        uint32 current_x = (native_vertices ? (uint32)native_vertices[index][0] : r_u32(current + 4));
        uint32 product = (point_x - current_x) * dz;
        uint32 point_z = (native_point ? native_point[2] : r_u32(point + 8));
        uint32 current_z = (native_vertices ? (uint32)native_vertices[index][2] : r_u32(current + 12));
        uint32 sum = product + (point_z - current_z) * dx;
        if ((sint32)sum > 0)
        {
            if (native_valid)
                *native_valid = 0;
            else
                w_u8(valid, 0);
            return 1;
        }
        count = (native_vertices ? (uint32)native_count : r_u32(polygon));
        index = next;
        current += 16;
        if ((sint32)index >= (sint32)count)
            return 1;
    }
}

sint32 sub_80088290(uint32 point, uint32 polygon, uint32 valid)
{
    FUNCTION_MARKER(0x80088290, "SCUS_942.40");
    return sf_polygon_contains_values(point, polygon, valid, NULL, 0, NULL, NULL);
}

void sf_polygon_contains_xz_native(const uint32 point[3], sint32 count, const sint32 vertices[][3], uint8 *inside)
{
    sf_polygon_contains_values(0, 0, 0, point, count, vertices, inside);
}

static void sf_model_store_position(uint32 object, uint32 *native_object, uint32 has_local, const uint32 position[3])
{
    uint32 y = 0 - position[1];
    if (has_local)
    {
        uint32 local = native_object ? native_object[8] : r_u32(object + 32);
        w_u32(local + 20, position[0]);
        local = native_object ? native_object[8] : r_u32(object + 32);
        w_u32(local + 24, y);
        local = native_object ? native_object[8] : r_u32(object + 32);
        w_u32(local + 28, position[2]);
        local = native_object ? native_object[8] : r_u32(object + 32);
        w_u8(local + 44, 1);
    }
    else if (native_object)
    {
        native_object[5] = position[0];
        native_object[6] = y;
        native_object[7] = position[2];
    }
    else
    {
        w_u32(object + 20, position[0]);
        w_u32(object + 24, y);
        w_u32(object + 28, position[2]);
    }
}

sint32 sf_model_set_position_native(uint32 model, uint32 reference, const uint32 position[3])
{
    uint32 local = r_u32(model + 32);
    uint32 parent = local ? r_u32(local + 32) : 0;
    uint32 transformed[3];
    sint32 result = sf_transform_position_native(reference, parent, position, transformed);
    sf_model_store_position(model, NULL, local, transformed);
    return result;
}

sint32 sf_local_transform_set_position_native(uint32 transform[9], uint32 reference, const uint32 position[3])
{
    uint32 local = transform[8];
    uint32 parent = local ? r_u32(local + 32) : 0;
    uint32 transformed[3];
    sint32 result = sf_transform_position_native(reference, parent, position, transformed);
    sf_model_store_position(0, transform, local, transformed);
    return result;
}

sint32 sub_800DC8AC(uint32 object, uint32 reference, uint32 input)
{
    FUNCTION_MARKER(0x800DC8AC, "SCUS_942.40");
    uint32 local = r_u32(object + 32);
    uint32 parent = local ? r_u32(local + 32) : 0;
    uint32 transformed[3];
    sint32 result = sf_transform_position_guest_native(input, reference, parent, transformed);
    sf_model_store_position(object, NULL, local, transformed);
    return result;
}

sint32 sub_8001B040(void)
{
    FUNCTION_MARKER(0x8001B040u, "SCUS_942.40");
    uint32 index, slot, entry, field, model;
    for (index = 0u; index < 2u; ++index)
    {
        slot = 0x80115D74u + 4u * index;
        entry = r_u32(slot);
        if (entry)
        {
            field = r_u32(entry);
            model = r_u32(field);
            sub_800DC40C(model, 0u, (sint32)(0x80130158u + 32u * index));
            field = r_u32(r_u32(slot));
            w_u16(field + 4u, (uint16)r_u32(0x8012C9E8u + 4u * index));
        }
    }
    for (index = 0u; index < 2u; ++index)
    {
        entry = r_u32(0x80115D74u + 4u * index);
        if (entry)
            sub_80019954((sint32)entry);
    }
    return 1;
}

sint32 sub_8006FB70(sint32 actor_address, sint32 distance)
{
    uint32 actor = (uint32)actor_address;
    uint32 pose;
    uint32 flags;
    uint32 result = 0u;
    FUNCTION_MARKER(0x8006FB70u, "SCUS_942.40");
    pose = r_u32(actor + 12u);
    flags = r_u32(pose + 404u);
    if ((flags & 4u) != 0u)
    {
        w_u32(pose + 404u, flags & 0xFFFFFEFFu);
        pose = r_u32(actor + 12u);
        flags = r_u32(pose + 404u);
    }
    if ((flags & 0x100000u) != 0u)
        w_u32(pose + 404u, flags & 0xFFF7FFFFu);
    if (distance <= 0x40000 || (r_u32(r_u32(actor + 12u) + 404u) & 4u) != 0u)
    {
        pose = r_u32(actor + 12u);
        flags = r_u32(pose + 404u);
        if ((flags & 0x100000u) == 0u)
            w_u32(pose + 404u, flags | 0x80000u);
    }
    if (distance > 0x40000)
    {
        pose = r_u32(actor + 12u);
        flags = r_u32(pose + 404u);
        result = flags | 0x100u;
        if ((flags & 4u) == 0u)
            w_u32(pose + 404u, result);
    }
    return (sint32)result;
}

sint32 sub_8008005C(void)
{
    sint32 identity, count, result, candidate;
    uint32 table, index, offset, record;
    FUNCTION_MARKER(0x8008005Cu, "SCUS_942.40");
    identity = r_s16(0x80116946u);
    count = r_s32(0x80116950u);
    result = identity * 15 + 144;
    table = r_u32(0x80116A60u) + (uint32)result;
    if (count <= 0)
        return result;
    index = 0u;
    offset = 0u;
    do
    {
        record = r_u32(0x80116A8Cu) + offset;
        count = r_s32(record + 16u);
        candidate = r_s32(record + 12u);
        if (count <= 0 && candidate != r_s16(0x80116946u))
        {
            if ((uint8)sub_800808C4((sint16)candidate, table, 1) == 0u)
                sub_80081CB4(candidate);
        }
        count = r_s32(0x80116950u);
        ++index;
        result = (sint32)index < count;
        offset += 20u;
    } while (result);
    return result;
}

sint32 sub_80027C54(uint32 entity)
{
    uint8 phase;
    w_u16(r_u32(entity + 24u) + 8u, 150u);
    w_u16(r_u32(entity + 24u) + 6u, 600u);
    sub_8004532C(1, 3 * r_u8(0x8010C3AEu));
    sub_8004532C(13, r_u8(0x8010C52Eu));
    sub_8004532C(14, 99);
    sub_8004532C(21, 0);
    if (r_s16(0x80130C88u) >= 15)
        sub_8004532C(18, 0);
    sub_80023214(r_u32(0x80116B9Cu), 1);
    sub_80045E24((sint32)r_u32(0x80116B9Cu), 1, 1);
    sub_80045C04((sint32)r_u32(0x80116B9Cu));
    sub_80040294();
    phase = r_u8(0x80116AF0u);
    if (!phase)
        return sub_80092590();
    return phase;
}

sint32 sub_800182C0(uint32 a1, uint8 a2)
{
    uint32 slot, value;
    FUNCTION_MARKER(0x800182C0u, "SCUS_942.40");
    if (a2 == 1u)
        sub_800182C0(a1, 0u);
    if (!a1)
        return 0;
    for (slot = 0u; slot < 2u; ++slot)
    {
        value = r_u32(0x80115D74u + 4u * slot);
        if (a2 == 1u)
        {
            if (!value)
            {
                w_u32(0x80115D74u + 4u * slot, a1);
                return 1;
            }
        }
        else if (value == a1)
        {
            w_u32(0x80115D74u + 4u * slot, 0u);
            return 1;
        }
    }
    return 0;
}

static sint32 sf_actor_list_request_values(uint32 a1, uint32 a2, const uint32 *native_input)
{
    uint32 node, first, second, third, fourth;
    if (!r_u32(0x80116058u))
        return 0;
    node = r_u32(a2);
    if (node)
    {
        first = (native_input ? native_input[0] : r_u32(a1));
        do
        {
            if (r_u32(node) == first)
                return 0;
            node = r_u32(node + 16u);
        } while (node);
    }
    first = r_u32(node);
    second = (native_input ? native_input[0] : r_u32(a1));
    if (first == second)
        return 0;
    node = r_u32(0x80116058u);
    w_u32(0x80116058u, r_u32(node + 16u));
    first = (native_input ? native_input[0] : r_u32(a1));
    second = (native_input ? native_input[1] : r_u32(a1 + 4u));
    third = (native_input ? native_input[2] : r_u32(a1 + 8u));
    fourth = (native_input ? native_input[3] : r_u32(a1 + 12u));
    w_u32(node, first);
    w_u32(node + 4u, second);
    w_u32(node + 8u, third);
    w_u32(node + 12u, fourth);
    first = (native_input ? native_input[4] : r_u32(a1 + 16u));
    w_u32(node + 16u, first);
    w_u8(node + 7u, 1u);
    sub_80073B28((sint32)node, a2);
    return 1;
}

sint32 sub_80073B78(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x80073B78u, "SCUS_942.40");
    return sf_actor_list_request_values(a1, a2, NULL);
}

sint32 sf_actor_list_request_native(const uint32 request[5], uint32 head)
{
    return sf_actor_list_request_values(0, head, request);
}

sint32 sub_800DA474(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800DA474, "SCUS_942.40");
    MATRIX *source = (MATRIX *)psx_addr(input, 18);
    MATRIX *destination = (MATRIX *)psx_addr(output, 20);
    if (!source || !destination)
        abort();
    TransposeMatrix(source, destination);
    w_u32(output + 20, r_u32(input + 20));
    w_u32(output + 24, r_u32(input + 24));
    w_u32(output + 28, r_u32(input + 28));
    uint32 x = r_u32(input + 20);
    uint32 y = r_u32(input + 24);
    uint32 z = r_u32(input + 28);
    VECTOR translation;
    translation.vx = 0 - x;
    translation.vy = 0 - y;
    translation.vz = 0 - z;
    ApplyMatrixLV(destination, &translation, &translation);
    w_u32(output + 20, translation.vx);
    w_u32(output + 24, translation.vy);
    w_u32(output + 28, translation.vz);
    return 0;
}

sint32 sub_8006D610(sint32 actor)
{
    uint32 threshold;
    FUNCTION_MARKER(0x8006D610u, "SCUS_942.40");
    sub_8006CFBC(actor);
    if (r_u32(0x80116804u) != 0u)
    {
        uint32 index;
        for (index = 0u; index < 10u; ++index)
        {
            uint32 slot = 0x8011E8C8u + 12u * index;
            sint32 channel = r_s32(slot);
            if (channel != -1)
            {
                uint32 voice = r_u32(slot + 4u);
                sint32 subject = r_s32(slot + 8u);
                sub_8006BFF0(channel, voice, subject, -1, -1);
            }
        }
    }
    threshold = r_u32(0x8011680Cu);
    if (threshold != 0xFFFFFFFFu)
    {
        uint32 clock = r_u32(0x801169A4u);
        uint32 start = r_u32(0x80116808u);
        if (threshold < clock - start)
            return sub_8006D408((sint32)threshold);
        return 0;
    }
    return -1;
}

uint32 sub_800D769C(void)
{
    uint32 frames, history, ticks, total, index, elapsed, video_mode;
    FUNCTION_MARKER(0x800D769C, "SCUS_942.40");
    frames = r_u32(0x8011657C);
    history = r_u32(0x80116584);
    ++frames;
    w_u32(0x8011657C, frames);
    total = r_u32(0x80116580);
    ++history;
    w_u32(0x80116584, history);
    w_u32(0x80116580, total + 1);
    if (history == 100)
        w_u32(0x80116584, 0);
    index = r_u32(0x80116584);
    ticks = r_u32(0x8011689C);
    w_u32(0x8012269C + 4 * index, ticks);
    ticks = r_u32(0x8011689C);
    elapsed = ticks - r_u32(0x80116574);
    video_mode = sub_800E4C68();
    if (elapsed >= (video_mode ? 50u : 60u))
    {
        ticks = r_u32(0x8011689C);
        frames = r_u32(0x8011657C);
        w_u32(0x8011657C, 0);
        w_u32(0x80116574, ticks);
        w_u32(0x80116578, frames);
    }
    return sub_800CA7FC();
}

uint32 sf_model_set_angles_native(uint32 model, uint32 reference, const uint32 angles[3])
{
    SVECTOR rotation;
    rotation.vx = (sint16)(uint16)(0 - angles[0]);
    rotation.vy = (sint16)(uint16)angles[1];
    rotation.vz = (sint16)(uint16)(0 - angles[2]);
    MATRIX matrix;
    RotMatrixYXZ(&rotation, &matrix);
    uint16 coefficients[9];
    for (uint32 row = 0; row < 3; ++row)
        for (uint32 column = 0; column < 3; ++column)
            coefficients[3 * row + column] = (uint16)matrix.m[row][column];
    coefficients[1] = (uint16)(0 - coefficients[1]);
    coefficients[3] = (uint16)(0 - coefficients[3]);
    coefficients[5] = (uint16)(0 - coefficients[5]);
    coefficients[7] = (uint16)(0 - coefficients[7]);
    return sf_model_rotation_native(model, reference, coefficients);
}

sint32 sub_800DBFD4(uint32 object, uint32 reference, uint32 input)
{
    FUNCTION_MARKER(0x800DBFD4, "SCUS_942.40");
    uint32 angles[3];
    angles[0] = r_u32(input);
    angles[1] = r_u32(input + 4);
    angles[2] = r_u32(input + 8);
    return (sint32)sf_model_set_angles_native(object, reference, angles);
}

sint32 sub_800DCBBC(uint32 first, uint32 second, uint32 x_axis, uint32 y_axis, uint32 z_axis)
{
    FUNCTION_MARKER(0x800DCBBC, "SCUS_942.40");
    MATRIX matrix;
    sf_relative_rotation_guest_native(first, second, &matrix);
    w_u32(x_axis, (sint32)matrix.m[0][0]);
    w_u32(x_axis + 4, (sint32)matrix.m[1][0]);
    w_u32(x_axis + 8, (sint32)matrix.m[2][0]);
    w_u32(y_axis, (sint32)matrix.m[0][1]);
    w_u32(y_axis + 4, (sint32)matrix.m[1][1]);
    w_u32(y_axis + 8, (sint32)matrix.m[2][1]);
    w_u32(z_axis, (sint32)matrix.m[0][2]);
    w_u32(z_axis + 4, (sint32)matrix.m[1][2]);
    w_u32(z_axis + 8, (sint32)matrix.m[2][2]);
    return 0;
}

uint32 sub_80083750(uint32 object, uint32 target, uint32 depth)
{
    uint32 array, delta, node, count, index, offset, value, result;
    FUNCTION_MARKER(0x80083750, "SCUS_942.40");
    array = r_u32(object);
    w_u16(object + 14, (uint16)target);
    delta = (uint32)depth - (uint32)r_s16(array + 6);
    sub_800835C8(object);
    array = r_u32(object);
    w_u16(array + 6, (uint16)depth);
    result = array;
    node = object;
    while (node)
    {
        count = r_u16(node + 12);
        result = count > 1;
        if (result)
        {
            index = 1;
            offset = 44;
            do
            {
                array = r_u32(node) + offset;
                value = r_u16(array + 6);
                ++index;
                w_u16(array + 6, (uint16)(value + delta));
                count = r_u16(node + 12);
                result = index < count;
                offset += 44;
            } while (result);
        }
        node = r_u32(node + 24);
    }
    return result;
}

static sint32 sf_actor_damage_quad_values(sint16 identity, sint32 position, sint32 direction, const uint32 *native_position, const uint32 *native_direction)
{
    uint32 table, actor, resource, result;
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)(sint32)identity + 52);
    result = r_u8(actor + 32) & 0x80;
    if (!result)
        return 0;
    resource = sub_80039F84(r_s16(r_u32(actor + 24) + 2));
    if (!resource)
        return 2;
    if (r_u8(actor + 34) == 2)
        return 2;
    if (native_position || native_direction)
        return sf_facing_quad_inputs_native((uint32)position, (uint32)direction, 0x8010CE80, resource, (sint32)actor, native_position, native_direction);
    return sub_800CCDD0(position, direction, 0x8010CE80, resource, actor);
}

sint32 sub_80069BF8(sint16 identity, sint32 position, sint32 direction)
{
    FUNCTION_MARKER(0x80069BF8, "SCUS_942.40");
    return sf_actor_damage_quad_values(identity, position, direction, NULL, NULL);
}

sint32 sf_actor_damage_quad_native(sint16 identity, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction)
{
    return sf_actor_damage_quad_values(identity, (sint32)position, (sint32)direction, native_position, native_direction);
}

sint32 sub_80069980(sint16 identity)
{
    uint32 table, actor, player, health, enabled, model, result;
    FUNCTION_MARKER(0x80069980, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)(sint32)identity + 52);
    player = r_u32(0x80116AB0);
    health = r_u32(actor + 24);
    w_u16(health + 8, 0xFFFF);
    if ((sint32)identity == (sint32)player)
    {
        health = r_u32(actor + 24);
        enabled = r_u32(0x80115E80);
        w_u16(health + 6, 0);
        if (enabled)
            sub_8002FA48(0);
    }
    result = (uint32)r_u8(actor + 34) - 1 < 2;
    if (!result)
    {
        model = r_u32(actor + 8);
        result = r_u8(model + 10) & 8;
        if (result)
            return sub_800D8F60(model);
    }
    return (sint32)result;
}

static sint32 sf_periodic_callback_core_native(uint32 callback, uint32 interval, uint32 output, uint32 *native_output)
{
    uint8 previous = r_u8(0x801168A4);
    if (!callback || !interval)
        return 1;
    w_u8(0x801168A4, 1);
    uint32 node = sub_800D7614();
    if (!node || node == 0xFFFFFFFF)
    {
        w_u8(0x801168A4, previous);
        return 3;
    }
    uint32 head = r_u32(0x801168A0);
    w_u32(node, callback);
    w_u32(node + 4, interval);
    w_u32(node + 8, interval);
    w_u32(0x801168A0, node);
    w_u32(node + 12, head);
    if (native_output)
        *native_output = node;
    else
        w_u32(output, node);
    w_u8(0x801168A4, previous);
    return 0;
}

sint32 sub_800D8930(uint32 callback, uint32 interval, uint32 output)
{
    FUNCTION_MARKER(0x800D8930, "SCUS_942.40");
    return sf_periodic_callback_core_native(callback, interval, output, NULL);
}

sint32 sf_periodic_callback_native(uint32 callback, uint32 interval, uint32 *output)
{
    return sf_periodic_callback_core_native(callback, interval, 0, output);
}

void sub_80029D88(void)
{
    FUNCTION_MARKER(0x80029D88u, "SCUS_942.40");
    uint32 node = r_u32(0x80115E40u);
    while (node)
    {
        uint32 current = node;
        uint32 actor = r_u32(current);
        uint32 controller = r_u32(actor + 16u);
        uint32 queue;
        sint32 identity;
        uint32 player;
        node = r_u32(current + 8u);
        queue = r_u32(controller + 12u);
        sub_800DE6E0(0x80115E40u, current);
        identity = r_s16(actor + 2u);
        player = r_u32(0x80116AB0u);
        if ((uint32)identity != player)
        {
            uint32 flags = r_u32(r_u32(actor + 28u) + 32u);
            if (!(flags & 0x200u))
                continue;
        }
        sub_800297A8(actor);
        sub_80029CC4(queue);
        sub_80029924(actor, 0x8010B5D0u);
    }
}

sint32 sub_800C1234(sint32 unused_resource, sint32 unused_track, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C1234, "SCUS_942.40");
    w_u16(0x80116408, volume);
    w_u16(0x8011640A, pan);
    sint32 scaled = volume * 60 / 100;
    if (scaled >= 128)
        scaled = 127;
    sint16 left, right;
    sf_audio_mix_native(scaled, pan, &left, &right, 2);
    if (left || right)
        return sub_800F74F4(0, left, right);
    return 0;
}

sint32 sub_800CACF0(sint32 angle, uint32 output)
{
    FUNCTION_MARKER(0x800CACF0, "SCUS_942.40");
    uint16 width, height;
    sint32 tangent;
    sint32 half_angle;
    sint32 result;
    if (angle >= 2048)
        return 1;
    sf_display_dimensions_native(&width, &height);
    if (angle < 0)
        half_angle = 0 - (uint32)((sint32)(0 - (uint32)angle) >> 1);
    else
        half_angle = angle >> 1;
    result = sf_tangent_native(half_angle, &tangent);
    if (result)
        return result;
    w_u32(output, sub_800C6D90((sint16)width / 2, tangent));
    return 0;
}

sint32 sf_projection_scale_native(sint32 angle, sint32 *scale)
{
    uint16 width, height;
    sint32 tangent, half_angle, result;
    if (angle >= 2048)
        return 1;
    sf_display_dimensions_native(&width, &height);
    if (angle < 0)
        half_angle = 0 - (uint32)((sint32)(0 - (uint32)angle) >> 1);
    else
        half_angle = angle >> 1;
    result = sf_tangent_native(half_angle, &tangent);
    if (result)
        return result;
    *scale = sub_800C6D90((sint16)width / 2, tangent);
    return 0;
}

uint32 sub_800CFDB0(uint32 object, uint32 identity)
{
    FUNCTION_MARKER(0x800CFDB0, "SCUS_942.40");
    // original sha256: e5e6c1ce340523a489b4bef689b412340b3d6a51536d2c66e44858afbf7ac114
    uint32 result = r_u32(0x8012D734);
    uint32 table = r_u32(object + 16);
    uint32 destination = 0x1F8000C0;
    if (identity == result)
        table = 0x8011650C;
    if (table)
    {
        result = r_u32(table);
        if ((sint32)result > 0)
        {
            uint32 index = 0;
            uint32 offset = 0;
            for (;;)
            {
                uint32 records = r_u32(table + 4);
                uint32 record = records + offset;
                result = r_u32(record);
                if (result == identity)
                {
                    sint32 count = r_s32(record + 12);
                    if (count > 0)
                    {
                        uint32 source = record + 16;
                        for (sint32 item = 0; item < count; ++item)
                        {
                            uint32 value = r_u32(source);
                            w_u32(destination, value);
                            source += 4;
                            destination += 4;
                        }
                        result = 0;
                    }
                    break;
                }
                sint32 count = r_s32(table);
                ++index;
                result = (sint32)index < count;
                offset += 60;
                if (!result)
                    break;
            }
        }
    }
    w_u32(destination, 0);
    return result;
}

uint32 sub_80091AEC(sint16 identity)
{
    uint32 result, row, actor, definition;
    FUNCTION_MARKER(0x80091AEC, "SCUS_942.40");
    result = r_u8(0x80116844);
    if (result)
        return result;
    row = r_u32(0x80115CCC) + 76 * (uint32)identity;
    actor = r_u32(row + 52);
    if (r_u8(actor + 1) & 0x80)
        return 666;
    if (identity == 666)
        return 666;
    definition = r_u32(row);
    if (r_s16(r_u32(0x80116B98) + 20 * definition) != 46)
        return 1;
    w_u8(0x80116844, 1);
    return sub_8006C620(106, 0, 1);
}

uint32 sf_list_release_result_native(uint32 head, uint32 node, uint32 previous_result)
{
    uint32 previous;
    uint32 next;
    uint32 free_head;
    uint32 result;
    if (!node)
        return previous_result;
    if (!r_u32(head))
        return 0;
    if ((node >> 24) != 0x80u)
        return 0x00FF0000u;
    result = node & 3u;
    if (((node & 0x00FFFFFFu) - 0x10000u) > 0x1F0000u || result)
        return result;
    previous = r_u32(node + 4u);
    next = r_u32(node + 8u);
    if (previous)
        w_u32(previous + 8u, next);
    else
        w_u32(head, next);
    if (next)
    {
        previous = r_u32(node + 4u);
        w_u32(next + 4u, previous);
    }
    free_head = r_u32(SF_DRAFT_GP + 0x990u);
    result = r_u16(SF_DRAFT_GP + 0x994u);
    w_u32(SF_DRAFT_GP + 0x990u, node);
    result -= 1u;
    w_u32(free_head + 4u, node);
    w_u32(node + 4u, 0u);
    w_u32(node + 8u, free_head);
    w_u16(SF_DRAFT_GP + 0x994u, (uint16)result);
    return result;
}

uint32 sub_800DE6E0(uint32 head, uint32 node)
{
    FUNCTION_MARKER(0x800DE6E0, "SCUS_942.40");
    return sf_list_release_result_native(head, node, 0);
}

sint32 sub_800D3050(uint32 ordering_index)
{
    FUNCTION_MARKER(0x800D3050, "SCUS_942.40");
    // original sha256: d2fdfa605fbcdec5184551aec9fcb0a086c819b0444063fc3982fa6cb4aa3f63
    uint32 ordering_offset = 20 * ordering_index;
    uint32 slot = 0x8012E130;
    for (uint32 index = 0; index < 60; ++index)
    {
        if (r_u32(slot + 32))
        {
            uint32 view = r_u16(0x8011644E);
            uint32 mode = r_u16(0x8012D69E + 244 * view) & 0x10;
            uint32 ordering = r_u32(0x8013D564 + ordering_offset);
            sub_800D69D8(slot, mode, ordering, slot + 40);
        }
        slot += 56;
    }
    return 0;
}

uint32 sub_800671AC(void)
{
    uint32 head, cursor, offset, attempts, node;
    FUNCTION_MARKER(0x800671AC, "SCUS_942.40");
    head = r_u8(0x801167E0);
    cursor = r_u8(0x801167E4);
    if (head == 16)
    {
        w_u8(0x8011E69D, 16);
        w_u8(0x801167E0, 0);
        w_u8(0x801167E4, 1);
        return 0x8011E680;
    }
    offset = cursor << 5;
    for (attempts = 0; attempts < 16; ++attempts)
    {
        ++cursor;
        offset += 32;
        if (cursor >= 16)
        {
            cursor = 0;
            offset = 0;
        }
        if (!r_u8(0x8011E69C + offset))
        {
            head = r_u8(0x801167E0);
            node = 0x8011E680 + offset;
            w_u8(0x801167E4, cursor);
            w_u8(node + 29, head);
            w_u8(0x801167E0, cursor);
            return node;
        }
    }
    return 0;
}

sint32 sub_800DEDB4(uint32 descriptor)
{
    FUNCTION_MARKER(0x800DEDB4, "SCUS_942.40");
    if (sf_file_prepare_read_native(descriptor) != 0)
    {
        sub_800DF43C(37);
        return 37;
    }
    return 0;
}

sint32 sub_8006B868(void)
{
    uint32 sequence, index;
    FUNCTION_MARKER(0x8006B868, "SCUS_942.40");
    if (r_u8(0x80116024))
    {
        sub_8006BF1C();
        sub_800C2C68();
        sequence = r_u32(0x801167F4);
        if (sequence)
            sub_800BFA30(sequence);
        sequence = r_u32(0x801167F0);
        if (sequence)
            sub_800BFA30(sequence);
        sub_800BF108(r_s32(0x801167F8));
        for (index = 0; index < 4; ++index)
            sub_800BF9E4(r_s32(0x8011E8A0 + 4 * index));
        w_u8(0x80116024, 0);
    }
    return 0;
}

sint32 sub_8001C9F0(uint8 enabled, uint32 object, sint8 reset)
{
    uint32 selected;
    FUNCTION_MARKER(0x8001C9F0, "SCUS_942.40");
    if (sub_8001C780(0, enabled, &selected) == 1)
    {
        if (object != 0)
            w_u32(0x80119194, object);
        sub_8001B584((sint32)selected, enabled, reset);
    }
    sub_8001C838(0, enabled);
    return 1;
}

sint32 sub_80063A6C(sint32 skip_identity, sint32 sought_identity)
{
    uint32 count, index, item, node;
    sint32 identity;
    FUNCTION_MARKER(0x80063A6Cu, "SCUS_942.40");
    count = r_u32(0x80116B74u);
    for (index = 0u; index < count; ++index)
    {
        item = r_u32(0x80130F10u + 4u * index);
        identity = -1;
        if (item != 0u && r_u32(item + 8u) == 1u)
        {
            node = r_u32(item + 72u);
            identity = r_u16(node + 20u) & 0x3FFu;
        }
        if (identity == skip_identity)
            continue;
        if (identity == sought_identity)
            return 1;
        if (identity < 0)
            return 0;
    }
    return 0;
}

sint32 sub_8008A31C(uint32 actor, uint32 request)
{
    uint32 count = r_u32(request + 36);
    uint32 index = 0, slot = request, record, value;
    FUNCTION_MARKER(0x8008A31C, "SCUS_942.40");
    if ((sint32)count > 0)
    {
        do
        {
            record = r_u32(slot + 40);
            if (r_u32(record + 76) < 2)
            {
                value = r_u32(request + count * 4 + 36);
                w_u32(slot + 40, value);
                value = r_u32(request + 36);
                w_u32(request + value * 4 + 36, record);
                value = r_u32(request + 36) - 1;
                w_u32(request + 36, value);
            }
            count = r_u32(request + 36);
            ++index;
            slot += 4;
        } while ((sint32)index < (sint32)count);
    }
    return sub_80089684(actor, request, request);
}

sint32 sub_80016184(sint8 mode)
{
    sint32 result;
    FUNCTION_MARKER(0x80016184u, "SCUS_942.40");
    sub_800D85BC(2, 0u, 0u);
    w_u16(0x8012D97Au, r_u16(0x8012D97Au) & 0xFFFEu);
    if ((uint8)mode == 3u)
        sub_8006BF1C();
    else
        sub_8006B868();
    if ((uint8)mode == 5u)
        sub_80014CF0();
    sub_80016020(2u);
    result = sub_80084698(0);
    w_u8(0x80115C7Cu, (uint8)mode);
    return result;
}

void sub_8001888C(uint32 context, sint32 value, uint32 position)
{
    FUNCTION_MARKER(0x8001888C, "SCUS_942.40");
    uint32 x, y, z, fourth;
    if (!context)
        return;
    w_u32(context + 292, value);
    if (position)
    {
        x = r_u32(position);
        y = r_u32(position + 4);
        z = r_u32(position + 8);
        fourth = r_u32(position + 12);
        w_u32(context + 408, x);
        w_u32(context + 412, y);
        w_u32(context + 416, z);
        w_u32(context + 420, fourth);
    }
    sub_80019DBC((sint32)context);
    w_u32(context + 312, 0);
    w_u32(context + 316, 0);
    w_u32(context + 320, 0);
    w_u32(context + 328, 0);
    w_u32(context + 332, 0);
    w_u32(context + 336, 0);
    w_u32(context + 360, 0);
    w_u32(context + 364, 0);
    w_u32(context + 368, 0);
    w_u32(context + 376, 0);
    w_u32(context + 380, 0);
    w_u32(context + 384, 0);
}

uint32 sub_800DE414(uint32 bytes)
{
    FUNCTION_MARKER(0x800DE414, "SCUS_942.40");
    uint32 end = r_u32(0x801165EC);
    if (!bytes)
        return 0;
    if (!end)
        sub_800DDC34(1, 0, 0x800139C8, 93);
    uint32 unaligned = end - bytes;
    uint32 begin = r_u32(0x801165E8);
    uint32 allocation = unaligned - (unaligned & 3);
    if (allocation < begin)
        sub_800DDC34(1, 0, 0x800139C8, 100);
    w_u32(0x801165EC, allocation);
    return allocation;
}

sint32 sub_80048420(uint32 state)
{
    uint32 group, offset, x, y, z, fourth;
    FUNCTION_MARKER(0x80048420, "SCUS_942.40");
    for (group = 0; group < 4; ++group)
    {
        offset = 16 * group;
        x = r_u32(state + offset + 64);
        y = r_u32(state + offset + 68);
        z = r_u32(state + offset + 72);
        fourth = r_u32(state + offset + 76);
        w_u32(state + offset, x);
        w_u32(state + offset + 4, y);
        w_u32(state + offset + 8, z);
        w_u32(state + offset + 12, fourth);
    }
    return 1;
}

static uint32 sf_text_position_outputs(uint32 window, uint32 x_address, uint32 y_address, uint16 *native_x, uint16 *native_y)
{
    uint32 node = r_u32(window + 16);
    uint32 total = 0;
    uint32 factor = 8;
    uint32 vertical;
    uint32 horizontal;
    while (node)
    {
        uint32 request = r_u32(node);
        uint32 lines = r_u8(request + 19);
        node = r_u32(node + 8);
        total += lines;
    }
    if (window && (r_u32(window) & 0x10))
        factor = 6;
    vertical = total * factor - (uint32)r_s8(window + 7);
    if (window == 0x80120F70)
        vertical = 0 - vertical;
    vertical += r_u16(window + 10);
    if (native_y)
        *native_y = (uint16)vertical;
    else
        w_u16(y_address, vertical);
    horizontal = r_u16(window + 8);
    if (native_x)
        *native_x = (uint16)horizontal;
    else
        w_u16(x_address, horizontal);
    return horizontal;
}

sint32 sub_80085794(uint32 window, uint32 x_address, uint32 y_address)
{
    FUNCTION_MARKER(0x80085794, "SCUS_942.40");
    return (sint32)sf_text_position_outputs(window, x_address, y_address, NULL, NULL);
}

uint32 sf_text_position_native(uint32 window, uint16 *x, uint16 *y)
{
    if (!x || !y)
        abort();
    return sf_text_position_outputs(window, 0, 0, x, y);
}

uint32 sub_80028720(uint32 actor, sint32 previous_index, sint32 next_index)
{
    uint32 state, table, row, mask, flags, result = 0;
    FUNCTION_MARKER(0x80028720, "SCUS_942.40");
    state = r_u32(actor + 16);
    table = r_u32(state + 20);
    if (previous_index != -1)
    {
        row = table + ((uint32)previous_index << 5);
        mask = r_u32(row + 16);
        flags = r_u32(state + 4);
        w_u32(state + 4, flags & ~mask);
        state = r_u32(actor + 16);
        mask = r_u32(row + 8);
        flags = r_u32(state);
        result = ~mask;
        w_u32(state, flags & result);
    }
    if (next_index != -1)
    {
        row = table + ((uint32)next_index << 5);
        state = r_u32(actor + 16);
        mask = r_u32(row + 12);
        flags = r_u32(state + 4);
        w_u32(state + 4, flags | mask);
        state = r_u32(actor + 16);
        mask = r_u32(row + 4);
        flags = r_u32(state);
        result = flags | mask;
        w_u32(state, result);
    }
    return result;
}

uint32 sub_8002C2E8(uint32 actor, uint32 source, uint8 enabled)
{
    uint32 flags, descriptor;
    FUNCTION_MARKER(0x8002C2E8u, "SCUS_942.40");
    flags = r_u8(actor);
    descriptor = r_u32(actor + 24);
    if (enabled)
    {
        uint16 health;
        w_u8(actor, (flags | 8) & 0x7F);
        health = r_u16(descriptor + 6);
        w_u16(descriptor + 8, health);
    }
    else
    {
        w_u8(actor, (flags & 0xF7) | 0x80);
        w_u16(descriptor + 8, 0xFFFF);
    }
    if ((r_u8(source) & 0x40) == 0)
    {
        uint32 model = r_u32(source + 8);
        if (r_u32(model) == 0)
            return 0;
    }
    return sub_8002C264(actor);
}

sint32 sub_800511A0(sint32 height)
{
    uint32 mode, count, index, row;
    sint32 boundary;
    FUNCTION_MARKER(0x800511A0u, "SCUS_942.40");
    mode = r_u16(0x80130C88u);
    if (mode >= 21u)
        return r_s16(0x80116B58u);
    count = r_u8(0x8010C6FCu + mode);
    row = 0x8010C714u + 14u * mode;
    for (index = 0u; index < count; ++index)
    {
        boundary = r_s16(row + 2u * index);
        if (boundary - 128 < height)
            return boundary - 96;
    }
    return height;
}

sint32 sub_800CFC08(void)
{
    FUNCTION_MARKER(0x800CFC08, "SCUS_942.40");
    uint32 descriptor = 0x8012EE58;
    for (uint32 index = 0; index < 24; ++index)
    {
        w_u32(descriptor, 8);
        uint32 allocation = sub_800DE414(1024);
        w_u32(descriptor + 4, allocation);
        sub_800E9C44(0, 0, descriptor);
        descriptor += 20;
    }
    return 24576;
}

sint32 sub_800198CC(sint32 mode, uint32 source, sint8 writable, uint32 output)
{
    uint32 first, second, third, fourth;
    FUNCTION_MARKER(0x800198CCu, "SCUS_942.40");
    if (mode == 0)
    {
        first = r_u32(source);
        second = r_u32(source + 4u);
        third = r_u32(source + 8u);
        fourth = r_u32(source + 12u);
        w_u32(output + 8u, first);
        w_u32(output + 12u, second);
        w_u32(output + 16u, third);
        w_u32(output + 20u, fourth);
        w_u32(output + 24u, source);
        return 1;
    }
    if (mode != 1 || writable != 1)
        return 0;
    first = r_u32(output + 8u);
    second = r_u32(output + 12u);
    third = r_u32(output + 16u);
    fourth = r_u32(output + 20u);
    w_u32(source, first);
    w_u32(source + 4u, second);
    w_u32(source + 8u, third);
    w_u32(source + 12u, fourth);
    return 1;
}

sint32 sub_8007FFD0(uint32 first, uint32 second)
{
    FUNCTION_MARKER(0x8007FFD0u, "SCUS_942.40");
    sint32 difference[3];
    sint32 temporary;
    uint32 index;
    for (index = 0u; index < 3u; ++index)
    {
        uint32 a = r_u32(first + 4u * index);
        uint32 b = r_u32(second + 4u * index);
        difference[index] = (sint32)(a - b);
        if (difference[index] < 0)
            difference[index] = (sint32)(b - a);
    }
    if (difference[0] < difference[1])
    {
        temporary = difference[0];
        difference[0] = difference[1];
        difference[1] = temporary;
    }
    if (difference[0] < difference[2])
    {
        temporary = difference[0];
        difference[0] = difference[2];
        difference[2] = temporary;
    }
    temporary = (sint32)((uint32)difference[1] + (uint32)difference[2]);
    return (sint32)((uint32)difference[0] + (uint32)(temporary >> 2));
}

sint32 sf_six_word_coefficients_native_guest(const uint32 input[6], uint32 output)
{
    uint32 word1 = input[1];
    uint32 word3 = input[3];
    uint32 word0 = input[0];
    uint32 word4 = input[4];
    uint32 word5 = input[5];
    uint32 word2 = input[2];
    uint32 common = word1 * word3 - word4 * word0;
    uint32 middle = word5 * word1 - word2 * word4;
    uint32 last = word2 * word3 - word5 * word0;
    w_u32(output + 8, common);
    w_u32(output, common);
    w_u32(output + 4, middle);
    sint32 zero = r_u32(output) == 0;
    w_u32(output + 12, last);
    return zero;
}

sint32 sub_800DA52C(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800DA52C, "SCUS_942.40");
    uint32 words[6];
    words[1] = r_u32(input + 4);
    words[3] = r_u32(input + 12);
    words[0] = r_u32(input);
    words[4] = r_u32(input + 16);
    words[5] = r_u32(input + 20);
    words[2] = r_u32(input + 8);
    return sf_six_word_coefficients_native_guest(words, output);
}

sint32 sub_80025B90(sint16 identity, sint32 event)
{
    uint32 active, adjusted;
    FUNCTION_MARKER(0x80025B90, "SCUS_942.40");
    if (identity < 0)
        return 0;
    active = r_u32(0x801169D4);
    if ((uint32)identity != active)
        return (sint32)active;
    adjusted = (uint32)event - 27;
    if (adjusted >= 68)
        return (sint32)(adjusted << 2);
    switch (event)
    {
        case 27:
        case 28:
        case 31:
        case 94:
            return sub_8001CA84(1, 0, 0);
        case 32:
        case 33:
        case 63:
        case 69:
            return sub_8001CA84(0, 0, 0);
        default:
            return (sint32)0x80025BF4;
    }
}

uint32 sub_80028A98(sint32 identity)
{
    FUNCTION_MARKER(0x80028A98u, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * (uint32)identity + 52u);
    uint32 controller = r_u32(actor + 16u);
    uint32 state = r_u32(controller + 12u);
    uint32 index;
    uint32 result;
    w_u32(state + 8u, 0xFFFFFFFFu);
    w_u16(state + 108u, 0u);
    for (index = 0u; index < 3u; ++index)
    {
        w_u32(state + 12u + 4u * index, 255u);
        w_u32(state + 24u + 4u * index, 0u);
    }
    w_u8(controller + 8u, 1u);
    w_u8(controller + 9u, 2u);
    result = r_u32(actor + 16u);
    w_u32(result, 0u);
    result = r_u32(actor + 16u);
    w_u32(result + 4u, 0u);
    return result;
}

sint32 sub_800196E4(uint32 owner, uint32 flags)
{
    uint32 offset, value;
    FUNCTION_MARKER(0x800196E4u, "SCUS_942.40");
    if (r_u32(owner + 4u) == 0u)
    {
        value = r_u32(owner + 60u);
        w_u32(owner + 76u, value);
        return 1;
    }
    if (flags == 0u)
        return 0;
    for (offset = 0u; offset < 12u; offset += 4u)
    {
        if (r_u32(flags + offset) == 1u)
        {
            value = r_u32(owner + 60u + offset);
            w_u32(owner + 76u + offset, value);
        }
    }
    return 1;
}

sint32 sub_8008BB2C(void)
{
    uint32 offset, text, mode, format;
    FUNCTION_MARKER(0x8008BB2C, "SCUS_942.40");
    for (offset = 0; offset < 16; offset += 8)
    {
        w_u16(0x80130CF8 + offset, 0xFFFF);
        w_u32(0x80130CFC + offset, 0);
    }
    text = 0x80116140;
    mode = r_u32(0x80116B2C);
    format = r_u32(0x801161D0);
    if (mode != 1)
        text = 0x80116378;
    sub_800EC924(0x80130130, format, r_u32(0x8010DE84), text);
    format = r_u32(0x801161CC);
    return sub_800EC924(0x80127D70, format, r_u32(0x80116348));
}

sint32 sub_800CCC08(uint32 object, sint32 ticks)
{
    FUNCTION_MARKER(0x800CCC08, "SCUS_942.40");
    uint32 slot = r_u32(object + 28);
    uint32 result = r_u32(slot);
    if (!result)
    {
        w_u32(slot, 0x8010E0E0);
        uint8 flags = r_u8(object + 10);
        w_u8(object + 10, flags | 0x10);
        if (ticks != 666)
            sub_800C8A9C(0x800CCBE8, ticks, object);
        result = r_u32(object + 16);
        w_u32(result + 28, 0x00304050);
    }
    return result;
}

sint32 sub_80016A64(uint32 output_slot)
{
    FUNCTION_MARKER(0x80016A64, "SCUS_942.40");
    uint32 allocation = sub_800DE414(424);
    w_u32(output_slot, allocation);
    if (allocation == 0)
        return 0;
    w_u32(allocation + 356, 0);
    w_u32(r_u32(output_slot) + 364, 0);
    w_u32(r_u32(output_slot) + 384, 0);
    w_u32(r_u32(output_slot) + 388, 0);
    w_u32(r_u32(output_slot) + 392, 0);
    w_u32(r_u32(output_slot) + 396, 0);
    return 1;
}

sint32 sub_8003E908(sint32 delta)
{
    uint32 current, next;
    FUNCTION_MARKER(0x8003E908u, "SCUS_942.40");
    if (delta < 0)
    {
        current = r_u32(0x80116674u);
        if (current == 0u)
            return 0;
        next = current + (uint32)delta;
        w_u32(0x80116674u, next);
        if ((sint32)next <= 0)
            sub_8003E87C();
    }
    else
    {
        current = r_u32(0x80116674u);
        if ((sint32)current < 4)
        {
            next = current + (uint32)delta;
            w_u32(0x80116674u, next);
            if ((sint32)next >= 5)
                w_u32(0x80116674u, 4u);
        }
    }
    return r_s32(0x80116674u);
}

sint32 sub_80018E78(sint32 owner, uint32 output)
{
    uint32 format;
    FUNCTION_MARKER(0x80018E78u, "SCUS_942.40");
    format = r_u32((uint32)owner + 4u);
    switch (format)
    {
        case 0:
            sub_80018FB8((uint32)owner, (sint32)output);
            break;
        case 1:
            sub_8001902C((uint32)owner, (sint32)output);
            break;
        case 2:
            sub_800191F0((uint32)owner, (sint32)output);
            break;
        default:
            return 0;
    }
    return 1;
}

sint32 sub_8006E0D8(sint32 actor_address, sint32 flags, sint32 first_start, sint32 first_end, sint32 second_start, sint32 second_end)
{
    uint32 pose;
    FUNCTION_MARKER(0x8006E0D8u, "SCUS_942.40");
    if (actor_address == 0)
        return 0;
    pose = r_u32((uint32)actor_address + 12u);
    if (pose == 0u)
        return 0;
    w_u8(pose + 265u, 2u);
    w_u32(pose + 300u, (uint32)flags);
    if (first_start < 0)
        first_start = 0;
    if (first_end < 0)
        first_end = 4096;
    if (second_start < 0)
        second_start = 0;
    if (second_end < 0)
        second_end = 4096;
    w_u32(pose + 304u, (uint32)first_start);
    w_u32(pose + 308u, (uint32)first_end);
    w_u32(pose + 312u, (uint32)second_start);
    w_u32(pose + 316u, (uint32)second_end);
    w_u32(pose + 404u, 0u);
    return 1;
}

uint32 sub_800DE504(void)
{
    FUNCTION_MARKER(0x800DE504, "SCUS_942.40");
    w_u16(0x801165FC, 0);
    for (uint32 offset = 0; offset < 0x27D8; offset += 12)
    {
        uint32 next = offset < 0x27CC ? 0x80122A94 + offset : 0;
        w_u32(0x80122A90 + offset, next);
        uint32 previous = offset ? 0x80122A7C + offset : 0;
        w_u32(0x80122A8C + offset, previous);
        w_u32(0x80122A88 + offset, 0);
    }
    w_u32(0x801165F8, 0x80122A88);
    return 0x80122A88;
}

sint32 sub_80020100(uint8 enabled, uint32 object)
{
    FUNCTION_MARKER(0x80020100u, "SCUS_942.40");
    if (enabled)
    {
        if (object)
            w_u32(0x80119194u, object);
        else if (!r_u32(0x80119194u))
            return 0;
        if (r_s32(0x801191ECu) == -1)
            sub_8001C9F0(1, object, 1);
    }
    return sub_800182C0(r_u32(0x80115D84u), enabled);
}

sint32 sub_8008B82C(uint32 output, sint32 count, sint16 item)
{
    uint32 format = r_u32(0x8011614C);
    uint32 ending = 0x80116140;
    uint32 suffix, name;
    FUNCTION_MARKER(0x8008B82C, "SCUS_942.40");
    if ((uint16)(item - 18) < 2 && count != 1)
        ending = 0x80116378;
    suffix = r_u32(0x80116170);
    name = r_u32(0x8010DE20 + (uint32)(sint32)item * 4);
    return sub_800EC924(output, format, name, ending, suffix);
}

uint32 sub_800489F8(sint32 entity)
{
    uint32 record = (uint32)entity;
    uint32 cursor, body, head;
    FUNCTION_MARKER(0x800489F8, "SCUS_942.40");
    if (!record || !r_u32(record + 12))
        return 0;
    cursor = r_u32(0x80115FD4);
    if (!cursor)
    {
        w_u32(0x80115FD4, record);
        return 1;
    }
    do
    {
        if (cursor == record)
            return 0;
        cursor = r_u32(r_u32(cursor + 12) + 420);
    } while (cursor);
    body = r_u32(record + 12);
    head = r_u32(0x80115FD4);
    w_u32(0x80115FD4, record);
    w_u32(body + 420, head);
    return 1;
}

sint32 sub_80018FB8(uint32 owner, sint32 output)
{
    sint32 value, selected;
    FUNCTION_MARKER(0x80018FB8u, "SCUS_942.40");
    value = r_s32((uint32)output + 8u);
    selected = r_s32(owner + 156u);
    if (value >= selected)
    {
        selected = r_s32(owner + 172u);
        if (selected >= value)
            selected = value;
    }
    w_u32(owner + 60u, (uint32)selected);
    w_u32(owner + 140u, 1u);
    if (r_u8((uint32)output + 44u) == 1u)
        return (uint8)sub_800196E4(owner, 0u);
    return 1;
}

void sf_native_cd_set_stream_owner(uint32 enabled);

void sub_800F0764(void)
{
    FUNCTION_MARKER(0x800F0764u, "SCUS_942.40");
    sub_800E3F34();
    sf_native_cd_set_stream_owner(0u);
    if (r_u32(0x80114CE0u) == 1u)
    {
        /* TODO Alternate callback services retain their explicit native boundaries */
        sub_800FF410(0u);
        sub_800FF3E8(0);
    }
    else
    {
        sub_800ED9DC(0u);
        sub_800ED5AC(0u);
    }
    /* Native FIFO cursor reset replaces fixed CD index and request port writes */
    sf_native_cd_reset_data_fifo();
    sub_800E3F44();
}

uint32 sub_800862DC(uint16 item, sint32 include_chain)
{
    FUNCTION_MARKER(0x800862DC, "SCUS_942.40");
    uint32 object = sub_80083584(item);
    uint32 total = 0;
    if (!include_chain)
        return object ? r_u16(object + 12) : 0;
    while (object)
    {
        uint32 count = r_u16(object + 12);
        object = r_u32(object + 24);
        total += count;
    }
    return total;
}

void sub_8008B44C(uint32 actor)
{
    FUNCTION_MARKER(0x8008B44C, "SCUS_942.40");
    sub_80088154(actor);
    sub_80088770(actor);
    sub_8008AD28();
    sub_80087E64();
}

sint32 sub_8003B2A4(sint32 count)
{
    sint32 divisor, positive_step, negative_step;
    FUNCTION_MARKER(0x8003B2A4u, "SCUS_942.40");
    divisor = (sint32)((uint32)count << 5);
    if (divisor == 0)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Original sub_8003B2A4 BREAK7 division by zero\n"));
        abort();
    }
    positive_step = 98304 / divisor;
    negative_step = -81920 / divisor;
    w_u16(0x80116678u, (uint16)positive_step);
    w_u16(0x8011667Cu, (uint16)negative_step);
    return negative_step;
}

uint32 sub_80082724(void)
{
    uint16 flags;
    uint32 mode, head;
    FUNCTION_MARKER(0x80082724, "SCUS_942.40");
    flags = r_u16(0x8012D97A);
    mode = r_u32(0x80115C78);
    w_u16(0x8012D97A, flags & 65534);
    for (;;)
    {
        head = r_u32(mode ? 0x80116B3C : 0x80116A08);
        if (head == 0)
            return 0;
        sub_8008294C(0);
        sub_8008294C(0);
        mode = r_u32(0x80115C78);
    }
}

void sub_80016020(uint32 mode)
{
    FUNCTION_MARKER(0x80016020, "SCUS_942.40");
    uint32 index = r_u32(0x80115C74);
    uint32 next;
    if (index >= 10u)
    {
        sub_800DDC34(1, 0, 0x8001009C, 1530);
        SF_DEBUG_OUTPUT(fputs("SF: Invalid mode stack push index\n", stderr));
        abort();
    }
    next = index + 1;
    w_u32(0x80115C74, next);
    w_u32(0x80102AA4 + 4 * next, mode);
    sub_80015E80(mode, 1);
}

static sint32 sf_archive_close_core_native(uint32 descriptor, uint32 *native_descriptor)
{
    uint32 bundle, data;
    if (!native_descriptor && !descriptor)
        return 1;
    bundle = native_descriptor ? *native_descriptor : r_u32(descriptor);
    if (!bundle)
        return 1;
    data = r_u32(bundle);
    if (!data)
        return 1;
    sub_800DE4A4((sint32)data);
    bundle = native_descriptor ? *native_descriptor : r_u32(descriptor);
    sub_800DE4A4((sint32)bundle);
    if (native_descriptor)
        *native_descriptor = 0;
    else
        w_u32(descriptor, 0);
    return 0;
}

sint32 sub_800DFC64(uint32 descriptor)
{
    FUNCTION_MARKER(0x800DFC64, "SCUS_942.40");
    return sf_archive_close_core_native(descriptor, NULL);
}

sint32 sf_archive_close_native(uint32 *archive)
{
    return sf_archive_close_core_native(0, archive);
}

sint32 sub_8003CCD8(sint32 identity)
{
    uint32 actor, state, slot;
    sint32 index;
    FUNCTION_MARKER(0x8003CCD8u, "SCUS_942.40");
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    state = r_u32(actor + 28u);
    if (state == 0u)
        return 0;
    index = r_s8(state + 77u);
    slot = 0x8011BA00u + 2u * (uint32)index;
    if (r_s16(slot) != -1)
        w_u16(slot, 0xFFFFu);
    w_u32(0x8011BB2Cu + 4u * (uint32)index, 0u);
    return 4 * index;
}

sint32 sub_800C2D4C(void)
{
    FUNCTION_MARKER(0x800C2D4C, "SCUS_942.40");
    uint32 task = sub_800C484C(11, 0, 100);
    sub_800C4978((sint32)task);
    sub_800F5C64(0, 0, 1);
    sub_800F74F4(0, 127, 127);
    sub_800F5C64(0, 1, 0);
    w_u16(0x801163C2, 127);
    return 127;
}

sint32 sub_80044780(uint8 enabled)
{
    FUNCTION_MARKER(0x80044780, "SCUS_942.40");
    if ((uint8)sub_80040B50(enabled, 0x8010C37C) == 0)
        return 0;
    return (uint8)sub_8014E1B8(enabled, r_s32(0x8010C37C));
}

sint32 sub_800DE31C(uint32 packet, sint32 mode)
{
    FUNCTION_MARKER(0x800DE31C, "SCUS_942.40");
    if (!packet)
        return 22;
    uint32 flags = r_u32(packet) & 0x8FFFFFFF;
    w_u32(packet, flags);
    if (mode != 4)
        w_u32(packet, flags | 0x40000000 | (((uint32)mode & 3) << 28));
    return 0;
}

static void sf_inverse_matrix_to_native(uint32 input, const MATRIX *native_input, MATRIX *output)
{
    uint32 x, y, z;
    MATRIX rotation;
    VECTOR translation;
    /* the SDK source parameter is mutable in its public ABI but only read */
    MATRIX *source = native_input ? (MATRIX *)native_input : psx_addr(input, 18);
    if (!source)
        abort();
    TransposeMatrix(source, output);
    output->t[0] = native_input ? native_input->t[0] : r_u32(input + 20);
    output->t[1] = native_input ? native_input->t[1] : r_u32(input + 24);
    output->t[2] = native_input ? native_input->t[2] : r_u32(input + 28);
    x = native_input ? (uint32)native_input->t[0] : r_u32(input + 20);
    y = native_input ? (uint32)native_input->t[1] : r_u32(input + 24);
    z = native_input ? (uint32)native_input->t[2] : r_u32(input + 28);
    translation.vx = 0 - x;
    translation.vy = 0 - y;
    translation.vz = 0 - z;
    memcpy(rotation.m, output->m, sizeof(rotation.m));
    /* only the low half of GTE rotation control four is consumed */
    ((uint8 *)&rotation)[18] = 0;
    ((uint8 *)&rotation)[19] = 0;
    ApplyMatrixLV(&rotation, &translation, &translation);
    output->t[0] = translation.vx;
    output->t[1] = translation.vy;
    output->t[2] = translation.vz;
}

void sf_inverse_matrix_guest_native(uint32 input, MATRIX *output)
{
    sf_inverse_matrix_to_native(input, NULL, output);
}

sint32 sf_inverse_matrix_native(const MATRIX *input, MATRIX *output)
{
    sf_inverse_matrix_to_native(0, input, output);
    return 0;
}
