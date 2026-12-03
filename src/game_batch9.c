#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */

extern uint32 sub_8005DC08(uint32 entity, uint32 direction);

extern sint32 sub_800E95D4(sint32 light, uint32 descriptor);

extern uint32 sub_800E9CA4(uint32 source_ot, uint32 destination_ot);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x80080930u 0x80080930
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80080930(uint8 force)
{
    sint32 selected = -1, second = -1, highest = 0, runner_up = 0;
    sint32 count, current, identity, first_x, threshold, distance;
    uint32 camera, player, matrix, counter, value, index, table, record;
    uint32 first_bounds, second_bounds, second_object, old_list, new_list;
    uint32 item, list_index, actor_list, actor, entity, geometry, separator;
    uint32 player_position[3], position[3], end_list, node, flags, entry;
    uint32 camera_slot, result;
    sint16 camera_rotation[9];
    uint16 full_rotation[9], horizontal_rotation[9];
    sint32 direction[3];
    uint8 vote, radius, enabled;
    bool inside_first, inside_second;
    const uint16 *rotation;
    FUNCTION_MARKER(0x80080930u, "SCUS_942.40");
    camera = r_u32(r_u32(0x80115D84u));
    if (force)
        w_u8(0x80116088u, 1u);
    value = r_u32(0x80116AB0u);
    player = r_u32(r_u32(0x80115CCCu) + 76u * value + 52u);
    player_position[0] = r_u32(r_u32(r_u32(player + 8u) + 12u) + 20u);
    player_position[1] = r_u32(r_u32(r_u32(player + 8u) + 12u) + 24u);
    matrix = r_u32(r_u32(player + 8u) + 12u);
    counter = r_u32(0x80116084u);
    w_u32(0x80116084u, counter + 1u);
    player_position[2] = r_u32(matrix + 28u);
    enabled = r_u8(0x80116088u);
    player_position[1] = 0u - player_position[1];
    if (enabled)
    {
        index = 0u;
        while ((sint32)index < r_s32(0x801169B0u))
            w_u8(0x8012C7D8u + index++, 0u);
        sub_800C831C(0x8012C7D8u);
        selected = r_s16(0x80116946u);
        enabled = r_u8(0x80116088u);
        sub_80081A30(selected, enabled);
        w_u16(0x80116946u, 65535u);
    }
    else
    {
        count = r_s32(0x801169B0u);
        for (index = 0u; (sint32)index < count; ++index)
        {
            vote = r_u8(0x8012C7D8u + index);
            if (highest < vote)
            {
                runner_up = highest;
                second = selected;
                highest = vote;
                selected = (sint32)index;
            }
            else if (runner_up < vote && second != selected)
            {
                runner_up = vote;
                second = (sint32)index;
            }
        }
        if (runner_up >= 2 && second >= 0)
        {
            table = r_u32(0x80116994u);
            record = r_u32(table + 60u * (uint32)selected);
            first_bounds = r_u32(record + 16u);
            second_object = r_u32(table + 60u * (uint32)second);
            first_x = r_s32(first_bounds);
            second_bounds = r_u32(second_object + 16u);
            inside_first = (sint32)player_position[0] >= first_x &&
                (sint32)player_position[0] < r_s32(first_bounds + 16u) &&
                (sint32)player_position[2] >= r_s32(first_bounds + 8u) &&
                (sint32)player_position[2] < r_s32(first_bounds + 24u);
            inside_second = (sint32)player_position[0] >= r_s32(second_bounds) &&
                (sint32)player_position[0] < r_s32(second_bounds + 16u) &&
                (sint32)player_position[2] >= r_s32(second_bounds + 8u) &&
                (sint32)player_position[2] < r_s32(second_bounds + 24u);
            if (!inside_first)
            {
                current = r_s16(0x80116946u);
                if (r_u8(0x8012C7D8u + (uint32)current))
                    selected = current;
                else if (inside_second || second == current)
                    selected = second;
            }
        }
    }
    if (selected < 0)
        return force;
    separator = 0u;
    if (force || selected != r_s16(0x80116946u))
    {
        current = r_s16(0x80116946u);
        table = r_u32(0x80116A60u);
        old_list = table + 15u * (uint32)current + 144u;
        new_list = table + 15u * (uint32)selected + 144u;
        if (current >= 0)
        {
            list_index = 0u;
            sub_8008005C();
            do
            {
                item = r_u8(old_list);
                if (item == 255u || list_index == 14u)
                    item = r_u16(0x80116946u);
                identity = (sint16)item;
                if (identity != 254)
                {
                    if ((uint8)sub_800808C4((sint16)identity, new_list, 0u) == 0u && identity != selected)
                    {
                        actor_list = r_u32(0x80116A30u) + 8u * (uint32)identity;
                        sub_80081CB4(identity);
                        for (index = 0u; (sint32)index < r_s32(actor_list); ++index)
                        {
                            record = r_u32(r_u32(actor_list + 4u) + 4u * index);
                            actor = r_u32(record + 52u);
                            value = r_u32(0x80116AB0u);
                            identity = r_s16(actor + 2u);
                            if ((uint32)identity != value && r_u32(r_u32(actor + 8u)) != 0u)
                                sub_80081790(identity, 0);
                        }
                    }
                    w_u8(0x8012C7D8u + (uint32)(sint16)item, 0u);
                }
                ++old_list;
                current = r_s16(0x80116946u);
                ++list_index;
            } while ((sint16)item != current);
        }
        enabled = r_u8(0x80116088u);
        sub_80081A30(selected, enabled);
        for (index = 0u; index < 14u; ++index, ++new_list)
        {
            item = r_u8(new_list);
            if (item == 255u)
                break;
            if (item == 254u)
                separator = 1u;
            else
            {
                geometry = r_u32(r_u32(0x80116994u) + 60u * item);
                if (r_u32(geometry) == 0u)
                {
                    enabled = r_u8(0x80116088u);
                    sub_80081A30((sint32)item, enabled);
                }
                if (separator && r_u32(geometry) != 0u)
                    sub_80081CB4((sint32)item);
            }
        }
        geometry = r_u32(r_u32(0x80116994u) + 60u * (uint32)selected);
        w_u16(0x80116946u, (uint16)selected);
        w_u32(0x80116070u, geometry);
    }
    table = r_u32(0x80116A60u);
    counter = r_u32(0x80116084u);
    new_list = table + 15u * (uint32)selected + 144u;
    list_index = 0u;
    end_list = 0u;
    for (;;)
    {
        item = r_u8(new_list);
        if (item - 254u < 2u || list_index == 14u)
        {
            end_list = 1u;
            item = (uint32)selected;
        }
        identity = (sint16)item;
        geometry = r_u32(r_u32(0x80116994u) + 60u * (uint32)identity);
        table = r_u32(0x80116A30u);
        value = r_u32(geometry);
        actor_list = table + 8u * (uint32)identity;
        if (value != 0u)
        {
            for (index = 0u; (sint32)index < r_s32(actor_list); ++index)
            {
                record = r_u32(r_u32(actor_list + 4u) + 4u * index);
                actor = r_u32(record + 52u);
                if (actor == 0u)
                    continue;
                if ((r_u8(actor + 35u) & 4u) == 0u && r_u8(actor + 34u) != 2u &&
                    (index & 1u) == (counter & 1u))
                    continue;
                entity = r_u32(actor + 8u);
                if (entity == 0u)
                    continue;
                position[0] = r_u32(r_u32(entity + 12u) + 20u);
                position[1] = r_u32(r_u32(entity + 12u) + 24u);
                matrix = r_u32(entity + 12u);
                position[2] = r_u32(matrix + 28u);
                position[1] = 0u - position[1];
                distance = sf_contact_distance_native(player_position, position);
                radius = r_u8(actor + 33u);
                threshold = radius ? (sint32)radius * 32 : r_s32(0x80116B54u);
                value = r_u32(entity + 4u);
                if (value == 0u)
                    w_u32(entity + 4u, geometry);
                if (threshold < distance || (r_u8(actor + 35u) & 2u) != 0u)
                {
                    identity = r_s16(actor + 2u);
                    if ((uint32)identity == r_u32(0x80116AB0u) || r_u32(entity) == 0u)
                        continue;
                    sub_80081790(identity, 0);
                }
                else
                    sub_80081790(r_s16(actor + 2u), 1);
            }
        }
        if (end_list)
            break;
        ++new_list;
        ++list_index;
    }
    node = r_u32(camera + 140u);
    if (node)
    {
        camera_slot = r_u32(0x80115D84u);
        for (index = 0u; index < 9u; ++index)
        {
            value = r_u16(r_u32(r_u32(camera_slot)) + 2u * index);
            if (index & 1u)
                value = 0u - value;
            camera_rotation[index] = (sint16)value;
        }
        r_u32(r_u32(r_u32(camera_slot)) + 20u);
        r_u32(r_u32(r_u32(camera_slot)) + 24u);
        r_u32(r_u32(r_u32(camera_slot)) + 28u);
        for (index = 0u; index < 9u; ++index)
            full_rotation[index] = (uint16)((index % 3u == 1u) ? (uint32)camera_rotation[index] : 0u - (uint32)camera_rotation[index]);
        direction[0] = -camera_rotation[0];
        direction[1] = -camera_rotation[3];
        direction[2] = -camera_rotation[6];
        if (direction[1])
        {
            direction[1] = 0;
            sf_vector_normalize_native(direction);
        }
        horizontal_rotation[0] = (uint16)direction[0];
        horizontal_rotation[1] = 0u;
        horizontal_rotation[2] = (uint16)(0u - (uint32)direction[2]);
        horizontal_rotation[3] = (uint16)direction[1];
        horizontal_rotation[4] = 4096u;
        horizontal_rotation[5] = 0u;
        horizontal_rotation[6] = (uint16)direction[2];
        horizontal_rotation[7] = 0u;
        horizontal_rotation[8] = (uint16)direction[0];
        do
        {
            flags = r_s16(r_u32(node) + 20u);
            if (flags & 0x2000u)
            {
                actor = r_u32(r_u32(0x80115CCCu) + 76u * (flags & 1023u) + 52u);
                if (r_u8(actor + 32u) & 64u)
                    sub_80015364(10u, 2u, 65534, r_s16(actor + 2u), 0, 0, 0, 0);
                flags = r_u8(actor + 32u);
                if (flags & 8u)
                    rotation = full_rotation;
                else if (flags & 32u)
                    rotation = horizontal_rotation;
                else
                    goto next_billboard;
                matrix = r_u32(r_u32(actor + 8u) + 12u);
                if (r_u32(matrix + 32u))
                    sf_model_rotation_native(matrix, 0u, rotation);
                else
                {
                    w_u16(matrix, rotation[0]);
                    for (index = 1u; index < 9u; ++index)
                    {
                        matrix = r_u32(r_u32(actor + 8u) + 12u);
                        value = rotation[index];
                        if (index & 1u)
                            value = 0u - value;
                        w_u16(matrix + 2u * index, (uint16)value);
                    }
                }
            }
        next_billboard:
            node = r_u32(node + 8u);
        } while (node);
    }
    index = 0u;
    while ((sint32)index < r_s32(0x8011606Cu))
    {
        entry = 0x8012FD70u + 4u * index;
        identity = r_s16(entry);
        actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
        enabled = r_u8(entry + 2u);
        entity = r_u32(actor + 8u);
        if (enabled)
        {
            if (r_u32(entity) == 0u && (uint32)identity != r_u32(0x80116AB0u) &&
                identity >= 0 && identity < r_s32(0x80116A5Cu))
            {
                enabled = 0u;
                if (r_u8(actor + 34u) == 2u)
                    enabled = (uint8)sub_80060500(r_s16(actor + 2u));
                identity = r_s16(actor + 2u);
                if ((uint32)identity != r_u32(0x80116AB0u) &&
                    (r_u8(actor + 34u) != 2u || enabled))
                {
                    if (r_u8(actor + 32u) & 2u)
                        sub_80015364(6u, 1u, 65534, r_s16(entry), 0, 0, 0, 0);
                    sub_800C818C((sint32)camera, (sint32)entity);
                }
            }
        }
        else if (r_u32(entity))
        {
            if (r_u8(actor + 32u) & 4u)
                sub_80015364(5u, 4u, 65534, identity, 0, 0, 0, 0);
            identity = r_s16(entry);
            if ((uint32)identity != r_u32(0x80116AB0u) && identity >= 0 && identity < r_s32(0x80116A5Cu))
            {
                sub_800C8218((sint32)camera, entity);
                flags = r_u8(actor + 35u);
                if (flags & 8u)
                    w_u8(actor + 35u, (uint8)((flags & 247u) | 2u));
            }
        }
        ++index;
    }
    result = r_u8(0x80116088u);
    w_u32(0x8011606Cu, 0u);
    if (result)
    {
        result = (uint32)sub_80082724();
        w_u8(0x80116088u, 0u);
    }
    return result;
}

static sint32 sf_5de18_negative_shift12(sint32 value)
{
    sint32 magnitude = (sint32)(0u - (uint32)value);
    return (sint32)(0u - (uint32)(magnitude >> 12));
}

sint32 sub_8005DE18(uint32 entity)
{
    uint32 state, counter, frame, flags, table, row, type, types;
    uint32 index, offset, first_index, second_index, first_kind, second_kind;
    uint32 value, x, y, z, fourth, mask, duration, random_bits, byte;
    uint32 start[3], finish[3], motion, step_x, step_y, step_z;
    uint32 predicted_x, current_z, delta_x, delta_z, dot;
    uint32 target, target_flags, target_direction, position, base, argument;
    sint32 mode, identity, countdown, sequence, link, level, angle_x, angle_z;
    sint32 velocity;
    volatile uint32 unused_prediction_y;
    volatile sint16 unused_matrix_x, unused_matrix_y, unused_matrix_z;
    FUNCTION_MARKER(0x8005DE18u, "SCUS_942.40");
    state = r_u32(entity + 28u);
    counter = r_u8(state + 83u);
    mode = r_u8(state + 70u);
    if (counter)
        w_u8(state + 83u, counter - 1u);
    counter = r_u8(state + 84u);
    if (counter)
        w_u8(state + 84u, counter - 1u);
    counter = r_u8(state + 76u);
    if (counter)
        w_u8(state + 76u, counter - 1u);
    if (r_u32(state + 60u) == 62u)
    {
        counter = r_u8(state + 85u);
        if (counter)
            w_u8(state + 85u, counter - 1u);
        else
            w_u32(state + 60u, 0u);
    }
    counter = r_u8(state + 80u);
    if (counter)
    {
        frame = r_u32(0x80116A88u);
        index = r_u16(entity + 2u);
        if ((frame & 1u) == (index & 1u))
            w_u8(state + 80u, counter - 1u);
    }
    else if (r_u8(r_u32(entity + 28u) + 82u) >= 3u &&
             r_u8(state + 72u) == 2u &&
             (r_u8(state + 82u) != 9u || !(r_u32(state + 32u) & 0x100u)))
        sub_80056740(entity, 5);
    if (r_u8(state + 72u))
    {
        identity = r_s16(entity + 2u);
        frame = r_u32(0x80116A88u);
        if (!((frame + (uint32)identity) & 31u))
        {
            type = 666u;
            if (identity != 666)
            {
                table = r_u32(0x80115CCCu);
                type = r_u32(table + 76u * (uint32)identity);
                types = r_u32(0x80116B98u);
                type = r_s16(types + 20u * type);
            }
            if (type != 92u)
                sub_80057BB4(5, r_u32(entity + 12u), 960, identity);
        }
    }
    if (r_u32(state + 32u) & 0x400u)
    {
        index = r_u8(state + 66u);
        table = r_u32(state + 40u);
        countdown = r_s16(state + 48u);
        row = table + 10u * index;
        value = r_u16(row + 6u);
        sequence = r_s16(row);
        w_u16(0x80116B50u, value);
        if (countdown == 32767)
        {
            table = r_u32(state + 40u);
            sub_8005C96C(entity, r_s16(table + 10u * index));
        }
        else
            w_u16(state + 48u, countdown - 1);
        if (r_s16(state + 48u) <= 0)
        {
            ++index;
            if (sequence)
            {
                offset = 10u * index;
                table = r_u32(state + 40u);
                base = r_u32(state + 40u);
                duration = r_u16(table + offset + 2u);
                w_u16(state + 48u, duration);
                if (r_s16(base + offset + 4u))
                {
                    random_bits = randPSX();
                    table = r_u32(state + 40u);
                    mask = r_u16(table + offset + 4u);
                    duration = r_u16(state + 48u);
                    w_u16(state + 48u, duration + (mask & random_bits));
                }
                table = r_u32(state + 40u);
                sequence = r_s16(table + offset + 8u);
                flags = r_u32(state + 32u);
                if (sequence)
                    flags |= 0x8000u;
                else
                    flags &= ~0x8000u;
                w_u32(state + 32u, flags);
                if (r_u32(state + 32u) & 0x8000u)
                    w_u8(state + 65u, 0u);
                table = r_u32(state + 40u);
                sub_8005C96C(entity, r_s16(table + offset));
                w_u8(state + 66u, index);
            }
            else
            {
                flags = r_u32(state + 32u);
                w_u32(state + 32u, flags & ~0x400u);
                flags = r_u32(state + 32u);
                w_u16(state + 48u, 0u);
                w_u8(state + 66u, 0u);
                w_u32(state + 32u, (flags | 0x800u) & ~0x8000u);
            }
        }
        x = r_u32(state);
        y = r_u32(state + 4u);
        z = r_u32(state + 8u);
        w_u32(0x8011CEF8u, x);
        w_u32(0x8011CEFCu, y);
        w_u32(0x8011CF00u, z);
        fourth = r_u32(state + 12u);
        w_u32(0x8011CF04u, fourth);
        mode = r_s16(0x80116B50u);
    }
    flags = r_u32(state + 32u);
    if (flags & 0x400u)
        goto movement;
    table = r_u32(0x80116798u);
    if (!table)
    {
        mode = 5;
        goto movement;
    }
    if ((flags & 0x40000u) ||
        (r_u32(r_u32(entity + 28u) + 32u) & 0x80000u) ||
        (flags & 0x1000u))
        mode = 5;
    else if (!(flags & 0x800u))
    {
        index = r_u8(state + 67u);
        start[0] = r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        start[1] = r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        start[2] = r_s16(table + 12u * index + 4u);
        velocity = r_s32(r_u32(entity + 12u) + 80u);
        step_x = velocity < 0 ? sf_5de18_negative_shift12(velocity) : velocity >> 12;
        velocity = r_s32(r_u32(entity + 12u) + 84u);
        step_y = velocity < 0 ? sf_5de18_negative_shift12(velocity) : velocity >> 12;
        velocity = r_s32(r_u32(entity + 12u) + 88u);
        step_z = velocity < 0 ? sf_5de18_negative_shift12(velocity) : velocity >> 12;
        predicted_x = r_u32(r_u32(entity + 12u) + 64u) + step_x;
        unused_prediction_y = r_u32(r_u32(entity + 12u) + 68u) + step_y;
        current_z = r_u32(r_u32(entity + 12u) + 72u);
        delta_x = start[0] - predicted_x;
        w_u32(0x8011CEF8u, delta_x);
        w_u32(0x8011CEFCu, 0u);
        delta_z = start[2] - (current_z + step_z);
        w_u32(0x8011CF00u, delta_z);
        x = r_u32(state);
        dot = x * delta_x;
        z = r_u32(state + 8u);
        dot += z * delta_z;
        if ((sint32)dot > 0)
        {
            if (flags & 0x200000u)
            {
                sub_80059EC0(entity, r_u32(0x80116798u));
                value = r_u32(state + 32u);
                w_u32(state + 32u, value & ~0x200000u);
            }
            first_index = r_u8(state + 67u);
            table = r_u32(0x80116798u);
            second_index = r_u8(state + 68u);
            first_kind = (r_u16(table + 12u * first_index + 6u) & 0xF00u) >> 8;
            second_kind = (r_u16(table + 12u * second_index + 6u) & 0xF00u) >> 8;
            if (first_kind == second_kind)
            {
                if (r_u8(state + 72u))
                {
                    if (first_kind == 2u)
                    {
                        sub_80059108(entity);
                        mode = 6;
                    }
                }
                else if (first_kind == 3u)
                    mode = 7;
            }
        }
        else
        {
            value = r_u32(state + 32u);
            w_u32(state + 32u, value & ~0x200000u);
            if ((value & 0x4000u) || r_u8(state + 72u) == 1u)
                sub_8005C9E4(r_u32(0x80116798u), entity, 6);
            else
                sub_8005C9E4(r_u32(0x80116798u), entity, 0);
        }
    }
    flags = r_u32(state + 32u);
    if (mode == 5 || !(flags & 0x800u))
        goto movement;
    counter = r_u8(state + 69u);
    if (counter & 31u)
    {
        mode = 5;
        w_u8(state + 69u, counter + 1u);
    }
    else
    {
        index = r_u8(state + 67u);
        table = r_u32(0x80116798u);
        start[0] = r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        start[1] = r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        start[2] = r_s16(table + 12u * index + 4u);
        index = r_u8(state + 67u);
        value = r_u8(table + 12u * index + 6u);
        argument = r_u8(state + 67u);
        w_u8(state + 75u, value >> 4);
        table = r_u32(0x80116798u);
        if (sub_80059CF4(entity, table, argument))
        {
            index = r_u8(state + 67u);
            table = r_u32(0x80116798u);
            finish[0] = r_s16(table + 12u * index);
            index = r_u8(state + 67u);
            finish[1] = r_s16(table + 12u * index + 2u);
            index = r_u8(state + 67u);
            finish[2] = r_s16(table + 12u * index + 4u);
            motion = r_u32(r_u32(entity + 12u) + 408u);
            w_u8(motion + 68u, 1u);
            motion = r_u32(r_u32(entity + 12u) + 408u);
            w_u32(motion + 72u, start[0]);
            w_u32(motion + 76u, start[1]);
            w_u32(motion + 80u, start[2]);
            w_u32(motion + 84u, 0u);
            motion = r_u32(r_u32(entity + 12u) + 408u);
            w_u32(motion + 88u, finish[0]);
            w_u32(motion + 92u, finish[1]);
            w_u32(motion + 96u, finish[2]);
            w_u32(motion + 100u, 0u);
            x = r_u32(0x8011E660u);
            w_u32(state + 4u, 0u);
            w_u32(state, finish[0] - x);
            z = r_u32(0x8011E668u);
            w_u32(state + 8u, finish[2] - z);
            w_u16(state + 50u, start[1]);
            position = r_u32(entity + 12u);
            w_u32(position + 300u, start[1]);
            sub_800C720C(state, state);
            x = r_u32(state);
            y = r_u32(state + 4u);
            z = r_u32(state + 8u);
            w_u32(0x8011CEF8u, x);
            w_u32(0x8011CEFCu, y);
            w_u32(0x8011CF00u, z);
            fourth = r_u32(state + 12u);
            w_u32(0x8011CF04u, fourth);
            value = r_u32(state + 32u);
            byte = r_u8(state + 72u);
            w_u32(state + 32u, value & ~0x800u);
            if (byte)
            {
                first_index = r_u8(state + 67u);
                table = r_u32(0x80116798u);
                second_index = r_u8(state + 68u);
                first_kind = (r_u16(table + 12u * first_index + 6u) & 0xF00u) >> 8;
                second_kind = (r_u16(table + 12u * second_index + 6u) & 0xF00u) >> 8;
                if (first_kind == second_kind)
                {
                    w_u8(state + 65u, 0u);
                    if (first_kind == 4u)
                        sub_80058FC0(entity);
                    else if (first_kind == 5u)
                    {
                        position = r_u32(entity + 12u);
                        sub_800E0C00(state, position + 192u);
                        angle_x = r_s32(state);
                        angle_z = r_s32(state + 8u);
                        mode = 7;
                        value = ratan2(angle_x, angle_z);
                        position = r_u32(entity + 12u);
                        w_u32(position + 196u, value);
                        position = r_u32(entity + 12u);
                        w_u32(position + 200u, 0u);
                        sub_80028F3C(r_s16(entity + 2u), 46);
                    }
                }
            }
        }
        else
        {
            sub_8005C9E4(r_u32(0x80116798u), entity, 0);
            counter = r_u8(state + 69u);
            mode = 5;
            w_u8(state + 69u, counter + 1u);
        }
    }
    flags = r_u32(state + 32u);
movement:
    if (flags & 0x1000u)
    {
        sub_8005DC08(entity, state);
        goto finish_update;
    }
    if (mode == 5)
    {
        target = 0u;
        if (r_u8(state + 72u) == 2u &&
            !(r_u32(r_u32(entity + 16u)) & 0x20000000u))
        {
            row = r_u32(entity + 20u);
            target_flags = r_u32(row + 4u);
            target_direction = 0u;
            if (target_flags & 8u)
            {
                link = r_s16(row);
                if (link >= 0)
                {
                    table = r_u32(0x80115CCCu);
                    target = r_u32(table + 76u * (uint32)link + 52u);
                }
                if (target && (target_flags & 10u))
                {
                    value = r_u32(0x80116AB0u);
                    if ((uint32)link == value)
                        target_direction = 1u;
                    else
                    {
                        position = r_u32(target + 12u);
                        base = r_u32(0x8011E660u);
                        x = r_u32(position);
                        w_u32(0x8011CEF8u, x - base);
                        position = r_u32(target + 12u);
                        base = r_u32(0x8011E664u);
                        y = r_u32(position + 4u);
                        w_u32(0x8011CEFCu, y - base);
                        position = r_u32(target + 12u);
                        base = r_u32(0x8011E668u);
                        z = r_u32(position + 8u);
                        w_u32(0x8011CEFCu, 0u);
                        w_u32(0x8011CF00u, z - base);
                        sub_800C720C(0x8011CEF8u, 0x8011CEF8u);
                    }
                }
                else
                {
                    identity = r_s16(entity + 2u);
                    type = 666u;
                    if (identity != 666)
                    {
                        table = r_u32(0x80115CCCu);
                        type = r_u32(table + 76u * (uint32)identity);
                        types = r_u32(0x80116B98u);
                        type = r_s16(types + 20u * type);
                    }
                    if (type == 53u)
                    {
                        identity = r_s16(target + 2u);
                        value = r_u32(0x80116AB0u);
                        if ((uint32)identity == value)
                            target_direction = 1u;
                        else
                        {
                            level = r_s16(0x80130C88u);
                            if (level == 0 || level == 3)
                            {
                                x = r_u32(0x8011E660u);
                                z = r_u32(0x8011E668u);
                                if (level == 0)
                                {
                                    w_u32(0x8011CEF8u, 3559u - x);
                                    w_u32(0x8011CF00u, 7143u - z);
                                }
                                else
                                {
                                    w_u32(0x8011CEF8u, 712u - x);
                                    w_u32(0x8011CF00u, 0u - 8796u - z);
                                }
                            }
                            else
                            {
                                w_u32(0x8011CEF8u, 0u);
                                w_u32(0x8011CF00u, 0u);
                            }
                        }
                    }
                    else
                    {
                        w_u32(0x8011CEF8u, 0u);
                        w_u32(0x8011CF00u, 0u);
                    }
                }
                if (target_direction)
                {
                    x = r_u32(state + 16u);
                    base = r_u32(0x8011E660u);
                    w_u32(0x8011CEF8u, x - base);
                    y = r_u32(state + 20u);
                    base = r_u32(0x8011E664u);
                    w_u32(0x8011CEFCu, y - base);
                    z = r_u32(state + 24u);
                    base = r_u32(0x8011E668u);
                    w_u32(0x8011CEFCu, 0u);
                    w_u32(0x8011CF00u, z - base);
                    sub_800C720C(0x8011CEF8u, 0x8011CEF8u);
                }
                w_u32(0x8011CEFCu, 0u);
                target = 0x8011CEF8u;
            }
        }
        sub_8004A18C(entity, target, 5);
        if (r_u8(state + 72u) == 2u && !(flags & 0x400u) && !r_u32(state + 60u))
            sub_8005D088(entity);
        goto finish_update;
    }
    w_u8(state + 74u, 0u);
    unused_matrix_x = r_s16(r_u32(r_u32(entity + 8u) + 12u) + 4u);
    unused_matrix_y = r_s16(r_u32(r_u32(entity + 8u) + 12u) + 10u);
    unused_matrix_z = r_s16(r_u32(r_u32(entity + 8u) + 12u) + 16u);
    if (mode == 7 && (r_u32(r_u32(entity + 16u)) & 2u) &&
        !(flags & 0x400u) && !r_u32(r_u32(entity + 28u) + 60u))
    {
        sub_80028F3C(r_s16(entity + 2u), 72);
        w_u32(state + 60u, 72u);
    }
    w_u32(0x8011CEFCu, 0u);
    sub_800C720C(0x8011CEF8u, 0x8011CEF8u);
    if (r_u8(state + 82u) == 9u)
        mode = 7;
    sub_8004A18C(entity, 0x8011CEF8u, mode);
    if ((r_u32(state + 80u) & 0xFF00FFu) == 0x20000u)
    {
        identity = r_s16(r_u32(entity + 20u));
        value = r_u32(0x80116AB0u);
        if ((uint32)identity != value)
        {
            sub_80056740(entity, 3);
            w_u8(state + 80u, 255u);
        }
    }
finish_update:
    sub_80028F3C(r_s16(entity + 2u), 4);
    countdown = r_s16(0x80116A9Cu);
    if (!countdown)
        return 0;
    identity = r_s16(entity + 2u);
    frame = r_u32(0x80116A88u);
    if ((frame + 4u * (uint32)identity) & 31u)
        return 9;
    if (r_s16(0x80130C88u) == 9)
        return (sint32)sf_chopper_batch_34.sub_8014AC70(identity);
    return (sint32)sf_baseext_batch_14.sub_8014AB64(identity);
}

/* Geometry operation preserves canonical SDK state */
/* Geometry operation preserves canonical SDK state */
/* Geometry operation preserves canonical SDK state */
/* Geometry operation preserves canonical SDK state */
/* Geometry operation preserves canonical SDK state */

// FUNCTION_MARKER 0x800D0058u 0x800d0058
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_model_render_divide(sint32 numerator, sint32 denominator)
{
    if (!denominator)
        xport_mips_break(7);
    if (denominator == -1 && numerator == (-2147483647 - 1))
        xport_mips_break(6);
    return numerator / denominator;
}

static void sf_model_render_colour(sint32 red, sint32 green, sint32 blue)
{
    xport_gte_write_control(13, (uint32)red);
    xport_gte_write_control(14, (uint32)green);
    xport_gte_write_control(15, (uint32)blue);
}

sint32 sub_800D0058(uint32 view, uint32 node, sint32 ordering_index)
{
    struct { uint32 object; uint16 depth; } candidates[6];
    uint32 scale, fallback, mode, fade, target, target_definition;
    uint32 alternate = 0, target_light = 0, ring = 0, count = 0, saved_cursor = 0;
    uint32 first, second, entity, definition, flags, selected, far_limit, slot, value;
    sint32 minimum, maximum, span, result, raw_depth;
    FUNCTION_MARKER(0x800D0058, "SCUS_942.40");
    scale = r_u32(0x80116458);
    minimum = (uint16)scale;
    fallback = r_u32(0x8012FA40);
    mode = r_u8(view + 9);
    if (mode)
        minimum += minimum >> 3;
    fade = r_u32(0x80116450);
    span = (sint32)(4096 - (uint32)minimum) >> (((scale >> 16) - 1) & 31);
    maximum = (sint32)((uint32)minimum + (uint32)span);
    target = r_u32(0x80116524);
    target_definition = r_u32(target + 16);
    if (!mode)
    {
        result = r_u16(0x8012D97A) & 1;
        if (result)
            return result;
    }
    value = r_u16(view + 6);
    w_u32(0x8011654C, 0);
    w_u32(0x8011651C, 0x8010E02C);
    if (value & 0x10)
    {
        first = r_u32(0x80116B28);
        second = r_u32(0x80116540);
        if (first == second)
            target_light = 1;
        else
            alternate = 1;
    }
    if (node && r_u8(view + 9))
        node = r_u32(0x8012D724);
    if (r_u8(0x80116550))
    {
        w_u8(0x80116550, 0);
        sub_800D0000();
    }
    if (r_u16(view + 6) & 0x10)
    {
        first = r_u32(0x80116538);
        second = first + 1;
        w_u32(0x80116538, second);
        if (second == 5)
            w_u32(0x80116538, 0);
        ring = 0x8012DFD8 + 68 * first;
        w_u32(ring + 64, 0);
    }
    result = 0;
    while (node)
    {
        entity = r_u32(node);
        selected = 0;
        if (target_light)
            selected = r_u32(entity + 16) == target_definition;
        definition = r_u32(entity + 16);
        flags = r_u32(definition + 40);
        if ((flags & 0x400000) && r_u32(entity + 24) && r_u32(entity + 36) &&
            (!(r_u8(entity + 8) & 8) || selected) && (!(flags & 0x02000000) || selected))
        {
            far_limit = (r_u8(entity + 10) & 0x40) ? 20000 : 4500;
            sub_800C6F44(r_u32(entity + 12));
            if (!selected)
                sub_800D0DA8(entity);
            raw_depth = (sint32)sub_800D1898((sint32)far_limit, 240);
            if ((sint16)raw_depth >= 1001 && !mode)
                raw_depth = (sint32)sub_800D1898((sint32)far_limit, 205);
            if (entity == fallback)
            {
                w_u32(0x80116528, (uint32)(sint32)(sint16)raw_depth);
                if (mode || (r_u16(view + 6) & 0x10) || (r_u16(0x8012D97A) & 1))
                    goto clear_candidate_flags;
            }
            if ((sint16)raw_depth)
            {
                slot = count < 6 ? count : 5;
                candidates[slot].object = entity;
                candidates[slot].depth = selected ? 200 : (uint16)raw_depth;
                if (count < 6)
                    ++count;
            }
            else
                w_u16(r_u32(entity + 28) + 18, 100);
        }
    clear_candidate_flags:
        first = r_u8(entity + 8);
        second = r_u8(entity + 9);
        result = first & 0xBF;
        w_u8(entity + 8, (uint8)result);
        w_u8(entity + 9, (uint8)(second & 0xDF));
        node = r_u32(node + 8);
    }
    for (uint32 candidate = 0; candidate < count; ++candidate)
    {
        uint32 row, packet, render_model, is_fallback, view_flags;
        uint32 current, start, ring_count, ordering, message, byte4, byte5, byte6;
        uint16 red, depth;
        sint16 depth_offset;
        sint32 green, blue, channel, remaining, alpha, weight, red_fade, green_fade, blue_fade;
        sint32 row_index = r_s16(0x80116460);
        entity = candidates[candidate].object;
        definition = r_u32(entity + 16);
        packet = r_u32(entity + 28);
        row_index = (sint32)((uint32)row_index + 4 * candidate + (mode ? 2 : 0));
        row = 0x8012EE58 + 20 * (uint32)row_index;
        render_model = r_u32(definition + 32);
        depth = candidates[candidate].depth;
        selected = target_light && definition == target_definition;
        view_flags = r_u16(view + 6);
        is_fallback = entity == fallback;
        channel = r_s16(packet + 4);
        if (channel >= 4096)
            channel = 4095;
        red = (uint16)channel;
        green = r_s16(packet + 6);
        if (green >= 4096)
            green = 4095;
        blue = r_s16(packet + 8);
        if (blue >= 4096)
            blue = 4095;
        depth_offset = (sint16)sub_800D0028(entity);
        w_u16(packet + 18, 0);
        w_u32(0x80116530, 1536);
        if (alternate)
            sf_model_render_colour(0, 3000, 0);
        else if (fade && minimum < (sint16)depth)
        {
            if (maximum < (sint16)depth && !mode && !(r_u8(entity + 10) & 0x10))
            {
                w_u16(packet + 18, 100);
                goto next_candidate;
            }
            remaining = (sint32)((uint32)maximum - (uint32)(sint32)(sint16)depth);
            alpha = sf_model_render_divide((sint32)(100 * (uint32)remaining), span);
            weight = sf_model_render_divide((sint32)(1536 * (uint32)remaining), span);
            red_fade = sf_model_render_divide((sint32)((uint32)(sint32)(sint16)red * (uint32)remaining), span);
            green_fade = sf_model_render_divide((sint32)((uint32)(sint32)(sint16)green * (uint32)remaining), span);
            w_u16(packet + 18, (uint16)(100 - (uint32)alpha));
            w_u32(0x80116530, (uint32)weight);
            blue_fade = sf_model_render_divide((sint32)((uint32)(sint32)(sint16)blue * (uint32)remaining), span);
            sf_model_render_colour(red_fade, green_fade, blue_fade);
        }
        else
        {
            if (fade && maximum < (sint16)depth && !mode && !(r_u8(entity + 10) & 0x10))
            {
                w_u16(packet + 18, 100);
                goto next_candidate;
            }
            if ((sint16)depth >= 512 && r_u32(definition + 36))
            {
                remaining = 1024 - (sint16)depth;
                if (remaining < 0)
                    remaining = 0;
                weight = 3 * remaining;
                w_u32(0x80116530, (uint32)weight);
                remaining = 1536 - weight;
                if (remaining > 0)
                {
                    channel = (sint16)red + remaining;
                    red = channel >= 4096 ? 4095 : (uint16)(red + remaining);
                    channel = (sint16)green + remaining;
                    green = channel >= 4096 ? 4095 : (sint32)((uint32)green + (uint32)remaining);
                    channel = (sint16)blue + remaining;
                    blue = channel >= 4096 ? 4095 : (sint32)((uint32)blue + (uint32)remaining);
                }
            }
            sf_model_render_colour(red, green, blue);
        }
        sub_800E9C44(0, 0, row);
        value = r_u32(definition + 36);
        if (value && !mode && (sint16)depth >= 1024)
            render_model = value;
        if (view_flags & 0x10)
        {
            if (!alternate && !selected)
                view_flags = (view_flags & 0xFFEF) | 0x8000;
            else
            {
                saved_cursor = r_u32(0x8012C8A0);
                first = r_u32(ring + 12);
                ring_count = r_u32(ring + 64);
                w_u32(0x8011652C, first + 8000);
                if (ring_count)
                    w_u32(0x8012C8A0, r_u32(ring + 8));
                else
                {
                    first = r_u32(ring + 12);
                    second = r_u32(ring + 12);
                    w_u32(ring + 4, first);
                    w_u32(0x8012C8A0, second);
                }
                ring_count = r_u32(ring + 64);
                current = r_u32(0x8012C8A0);
                w_u32(ring + 16 + 4 * ring_count, current);
                ring_count = r_u32(ring + 64);
                w_u32(ring + 64, ring_count + 1);
                w_u32(ring + 40 + 4 * ring_count, (uint32)((sint32)(sint16)depth >> 2));
                if (definition != target_definition)
                {
                    render_model = r_u32(0x80116520);
                    if (!render_model)
                        sub_800DDC34(1, 0, 0x800138D0, 638);
                }
            }
        }
        if ((sint16)depth < 70 && is_fallback && !(r_u8(entity + 11) & 0x20))
        {
            if ((sint16)depth < 37)
                goto next_candidate;
            view_flags |= 0x8000;
            value = r_u8(entity + 9);
            w_u8(entity + 9, (uint8)(value | 0x20));
        }
        sub_800E95D4(1, is_fallback ? 0x8013C628 : 0x8010E01C);
        if (selected)
        {
            sf_model_render_colour(0, 0, 3072);
            ordering = r_u32(0x8013D564 + 20 * (uint32)ordering_index);
            sub_800CFE64(render_model, 0x100000, ordering, entity);
        }
        else
        {
            r_u32(render_model);
            ordering = r_u32(row + 4) + 512;
            sub_800CFE64(render_model, (sint32)((view_flags << 16) + (uint32)(sint32)(sint16)depth), ordering, entity);
        }
        if (alternate || selected)
        {
            current = r_u32(0x8012C8A0);
            start = r_u32(ring + 4);
            w_u32(ring + 8, current);
            if ((sint32)(current - start) >= 8001)
            {
                message = r_u32(0x80116554);
                byte4 = r_u8(0x80116558);
                w_u32(0x80116A28, message);
                w_u8(0x80116A2C, (uint8)byte4);
                byte5 = r_u8(0x80116559);
                byte6 = r_u8(0x8011655A);
                w_u8(0x80116A2D, (uint8)byte5);
                w_u8(0x80116A2E, (uint8)byte6);
            }
            w_u32(0x8012C8A0, saved_cursor);
            if (selected)
                goto next_candidate;
        }
        if (!mode && !is_fallback)
        {
            value = r_u32(0x8011654C);
            w_u32(0x8011654C, value + 1);
            w_u32(0x8012FCA8 + 4 * value, entity);
        }
        raw_depth = ((sint32)(sint16)depth >> 2) + depth_offset;
        if (raw_depth <= 0)
            raw_depth = 1;
        w_u32(row + 12, (uint32)raw_depth);
        sub_800E9CA4(row, 0x8013D560 + 20 * (uint32)ordering_index);
    next_candidate:
        result = candidate + 1 < count;
    }
    raw_depth = r_s32(0x8011654C);
    if (raw_depth > 0)
    {
        uint32 pending = 0, cursor = 0x8012FCA8;
        do
        {
            sint32 used = r_s32(0x801164C4);
            result = (sint32)((uint32)used << 1);
            if (used >= 10)
                break;
            slot = 44 * (uint32)used;
            w_u32(0x8012FA40 + slot, 0);
            entity = r_u32(cursor);
            w_u32(0x801164C4, (uint32)used + 1);
            ++pending;
            w_u32(0x8012FA60 + slot, entity);
            result = (sint32)pending < raw_depth;
            cursor += 4;
        } while (result);
    }
    return result;
}
