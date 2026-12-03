#include "game_draft.h"

sint32 sub_8003352C(sint32 actor_address, uint8 enabled)
{
    uint32 actor = (uint32)actor_address;
    uint32 state, linked = 0, table, row, matrix, position;
    uint32 origin[4], target[4], axis[3], current[3], delta[3], distance;
    uint32 value, other, flags, texture, previous, now, chance;
    sint32 probability, kind, candidate, identity, type, material;
    sint16 sender, receiver, reason, saved;
    uint16 material_word;
    uint8 angle_valid = 1, step;
    FUNCTION_MARKER(0x8003352C, "SCUS_942.40");
    state = r_u32(actor + 20);
    identity = r_s16(actor + 2);
    value = r_u32(0x80116AB0);
    probability = r_s16(state + 88);
    sub_8007EAA8(actor, identity != (sint32)value);
    material = r_s16(state + 96);
    material_word = r_u16(state + 96);
    if (!material)
        material_word = r_u16(0x80116A20);
    identity = r_s16(actor + 2);
    if (identity == r_s32(0x80116AB0))
        kind = r_u16(0x80115FB8);
    else
    {
        table = r_u32(0x80115CCC);
        row = table + 76 * (uint32)identity;
        value = r_u8(row + 36);
        kind = value;
        if (!value)
        {
            flags = r_u32(row + 36) & 0x3000;
            kind = flags == 4096 ? 19 : flags == 8192 ? 20 : 0;
        }
    }
    axis[0] = (uint32)r_s16(r_u32(r_u32(actor + 8) + 12) + 4);
    axis[1] = (uint32)r_s16(r_u32(r_u32(actor + 8) + 12) + 10);
    value = (uint32)r_s16(r_u32(r_u32(actor + 8) + 12) + 16);
    axis[1] = 0 - axis[1];
    axis[2] = value;
    position = r_u32(actor + 12);
    origin[0] = r_u32(position);
    origin[1] = r_u32(position + 4);
    origin[2] = r_u32(position + 8);
    origin[3] = r_u32(position + 12);
    identity = r_s16(r_u32(actor + 20));
    if (identity < 0)
        sub_80028F3C(r_s16(actor + 2), 43);
    else
    {
        linked = r_u32(r_u32(0x80115CCC) + 76 * (uint32)identity + 52);
        (void)r_s16(r_u32(r_u32(linked + 8) + 12) + 4);
        (void)r_s16(r_u32(r_u32(linked + 8) + 12) + 10);
        (void)r_s16(r_u32(r_u32(linked + 8) + 12) + 16);
        position = r_u32(linked + 12);
        target[0] = r_u32(position);
        target[1] = r_u32(position + 4);
        target[2] = r_u32(position + 8);
        target[3] = r_u32(position + 12);
        if (((r_u32(0x8010C390 + 32 * (uint32)(sint16)kind) >> 3) & 7) == 2)
            angle_valid = (uint8)sf_target_range_native(r_s16(actor + 2), origin, axis, 32000, 2048, target);
    }
    value = r_u32(0x80116A88);
    receiver = r_s16(state + 94);
    w_u32(state + 208, value);
    if (receiver >= 0)
    {
        sender = r_s16(actor + 2);
        value = r_u16(0x8010C39A + 32 * (uint32)(sint16)kind);
        sub_80069CB0(sender, sender, receiver, value & 1023, 2194);
    }
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    candidate = r_s32(table + 76 * (uint32)identity + 48);
    if (candidate >= 0 && r_u8(actor + 34) == 2 && candidate != r_s16(state + 94)
        && (r_u32(r_u32(actor + 28) + 32) & 0x1000000))
    {
        other = r_u32(table + 76 * (uint32)candidate + 52);
        if (r_s16(r_u32(other + 24) + 8) > 0)
        {
            identity = r_s16(other + 2);
            type = 666;
            if (identity != 666)
            {
                value = r_u32(table + 76 * (uint32)identity);
                matrix = r_u32(0x80116B98);
                type = r_s16(matrix + 20 * value);
            }
            if (type != 55)
            {
                reason = (sint16)sub_80046A3C((sint16)kind);
                sender = r_s16(actor + 2);
                value = r_u32(0x8010C398 + 32 * (uint32)(sint16)kind);
                sub_80069CB0(sender, sender, (sint16)candidate, (value >> 6) & 1023, (uint16)reason);
                return 1;
            }
            sender = r_s16(actor + 2);
            value = r_u32(0x8010C398 + 32 * (uint32)(sint16)kind);
            sub_80069CB0(sender, sender, (sint16)candidate, (value >> 6) & 1023, 2194);
        }
    }
    position = r_u32(actor + 20);
    if (r_s16(position) < 0 || !angle_valid)
    {
        current[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
        current[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
        value = r_u32(r_u32(r_u32(actor + 8) + 12) + 28);
        current[1] = 0 - current[1];
        current[2] = value;
        sf_spatial_distance_native_guest(current, state + 116, &distance);
        if ((sint32)distance < 961)
            value = r_u32(0x8010C398 + 32 * (uint32)(sint16)kind) >> 6;
        else
            value = r_u16(0x8010C39A + 32 * (uint32)(sint16)kind);
        value &= 1023;
        identity = r_s16(state + 92);
        if (identity >= 0)
        {
            if (identity != r_s32(0x80116AB0))
            {
                reason = (sint16)sub_80046A3C((sint16)kind);
                sender = r_s16(actor + 2);
                receiver = r_s16(state + 92);
                sub_80069CB0(sender, sender, receiver, (sint16)value, (uint16)reason);
            }
            return 0;
        }
        material = (sint16)material_word;
        identity = r_s16(actor + 2);
        if ((sint16)kind != 16)
        {
            texture = sub_80039F84((uint32)material);
            if (texture)
                sf_facing_quad_guest_native(state + 116, state + 148, axis, texture, 0);
        }
        sf_actor_impact_queue_native(identity, state + 116, axis, material);
        identity = r_s16(actor + 2);
        if (identity != r_s32(0x80116AB0))
            return 0;
        goto decrease_counter;
    }
    identity = r_s16(state);
    if (r_s16(state + 188) != identity)
    {
        now = r_u32(0x80116A88);
        w_u16(state + 188, (uint16)identity);
        w_u8(state + 200, 0);
        w_u32(state + 196, now);
        w_u32(state + 192, now);
    }
    else if (r_u32(position + 4) & 2)
    {
        previous = r_u32(state + 192);
        step = r_u8(state + 200);
        now = r_u32(0x80116A88);
        step += 1;
        w_u8(state + 200, step);
        w_u32(state + 196, previous);
        w_u32(state + 192, now);
        if ((sint8)step >= 101)
            w_u8(state + 200, 100);
    }
    if (r_u8(actor + 34) == 2)
    {
        identity = r_s16(linked + 2);
        if (identity == r_s32(0x80116AB0))
        {
            (void)r_s16(actor + 2);
            if (sub_8005ABC0())
                probability = 0;
        }
        if (probability >= 120)
            return probability;
    }
    else if (probability >= 100 || (sint16)kind == 16)
        return 100;
    if (enabled && probability > 0)
    {
        chance = randPSX() % 100;
        if (probability >= (sint32)chance)
        {
            value = r_u32(0x80116938);
            w_u32(0x80116938, (sint32)value < 0 ? 1 : value + 1);
            return probability;
        }
    }
    if (r_u8(actor + 34) == 2)
    {
        other = 0;
        if (r_s16(state + 92) >= 0)
        {
            identity = r_s16(r_u32(actor + 20) + 92);
            other = r_u32(r_u32(0x80115CCC) + 76 * (uint32)identity + 52);
        }
        if (other && r_u8(other + 34) - 1U >= 2)
        {
            if (r_s16(r_u32(other + 24) + 8) > 0)
            {
                saved = r_s16(state);
                w_u16(state, 65535);
                reason = (sint16)sub_80046A3C((sint16)kind);
                sender = r_s16(actor + 2);
                receiver = r_s16(state + 92);
                value = r_u16(0x8010C39A + 32 * (uint32)(sint16)kind);
                sub_80069CB0(sender, sender, receiver, value & 1023, (uint16)reason);
                w_u16(state, (uint16)saved);
                return 0;
            }
        }
        flags = r_u32(r_u32(actor + 20) + 4);
        value = 0;
        if (flags & 2)
        {
            identity = r_s16(state);
            value = identity == r_s32(0x80116AB0);
        }
        if (value)
        {
            if ((uint8)sf_actor_polygon_point_native(linked, origin, origin, delta) == 1)
            {
                material = r_s16(0x80116A20);
                identity = r_s16(actor + 2);
                texture = sub_80039F84((uint32)material);
                if (texture)
                    sf_facing_quad_vectors_native(origin, delta, delta, texture, 0);
                sf_actor_impact_queue_vectors_native(identity, origin, delta, material);
            }
            return 0;
        }
        if (!other)
            sub_80069A40(r_s16(actor + 2), state + 116, state + 148, state + 148, (sint16)material_word);
        return 0;
    }
    if (r_u32(r_u32(actor + 20) + 4) & 2)
    {
        delta[0] = origin[0] - r_u32(state + 116);
        delta[1] = origin[1] - r_u32(state + 120);
        delta[2] = origin[2] - r_u32(state + 124);
        value = randPSX() & 255;
        w_u32(state + 116, r_u32(state + 116) - 127 + (uint32)((sint32)delta[0] >> 4) + value);
        value = randPSX() & 255;
        w_u32(state + 120, r_u32(state + 120) - 127 + (uint32)((sint32)delta[1] >> 4) + value);
        value = randPSX() & 255;
        w_u32(state + 124, r_u32(state + 124) - 127 + (uint32)((sint32)delta[2] >> 4) + value);
        sf_actor_impact_queue_native(r_s16(actor + 2), state + 116, delta, (sint16)material_word);
    }
    else
    {
        identity = r_s16(state + 92);
        if (identity >= 0)
        {
            if (identity != r_s32(0x80116AB0))
            {
                current[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
                current[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
                value = r_u32(r_u32(r_u32(actor + 8) + 12) + 28);
                current[1] = 0 - current[1];
                current[2] = value;
                sf_spatial_distance_native_guest(current, state + 116, &distance);
                reason = (sint16)sub_80046A3C((sint16)kind);
                sender = r_s16(actor + 2);
                receiver = r_s16(state + 92);
                if ((sint32)distance < 961)
                    value = r_u32(0x8010C398 + 32 * (uint32)(sint16)kind) >> 6;
                else
                    value = r_u16(0x8010C39A + 32 * (uint32)(sint16)kind);
                sub_80069CB0(sender, sender, receiver, value & 1023, (uint16)reason);
            }
            goto decrease_counter;
        }
        sub_80069A40(r_s16(actor + 2), state + 116, state + 148, state + 148, (sint16)material_word);
    }
decrease_counter:
    value = r_u32(0x80116938);
    w_u32(0x80116938, (sint32)value > 0 ? 0xFFFFFFFF : value - 1);
    return 0;
}

static uint32 sf_route_profile_offset(uint32 row)
{
    uint32 kind = r_u8(row + 36), flags;
    if (kind)
        return 32 * kind;
    flags = r_u32(row + 36) & 0x3000;
    return flags == 0x1000 ? 608 : flags == 0x2000 ? 640 : 0;
}

static void sf_route_publish(uint32 actor, const uint32 origin[3], uint32 target[3], uint32 output, uint32 *native_output)
{
    uint32 motion = r_u32(r_u32(actor + 12) + 408);
    w_u8(motion + 68, 1);
    motion = r_u32(r_u32(actor + 12) + 408);
    w_u32(motion + 72, origin[0]);
    w_u32(motion + 76, origin[1]);
    w_u32(motion + 80, origin[2]);
    /* sf-route-transition-private-fourth-words repair */
    w_u32(motion + 84, 0);
    motion = r_u32(r_u32(actor + 12) + 408);
    w_u32(motion + 88, target[0]);
    w_u32(motion + 92, target[1]);
    w_u32(motion + 96, target[2]);
    w_u32(motion + 100, 0);
    target[1] += 64;
    if (native_output)
        sf_ballistic_output_native(r_u32(actor + 12), target, 1351, 170, native_output);
    else
        sf_ballistic_target_native(r_u32(actor + 12), target, 1351, 170, output);
    target[1] -= 64;
}

static sint32 sf_route_parent_mode(uint32 actor, uint32 state, sint32 mode)
{
    sint32 identity = r_s16(actor + 2), parent_index, parent_identity, type;
    uint32 table = r_u32(0x80115CCC), parent, type_index, types, row, offset, strength;
    parent_index = r_s32(table + 76u * (uint32)identity + 48);
    if (parent_index < 0)
        return mode;
    parent = r_u32(table + 76u * (uint32)parent_index + 52);
    if (!parent)
        return mode;
    parent_identity = r_s16(parent + 2);
    type = 666;
    if (parent_identity != 666)
    {
        type_index = r_u32(table + 76u * (uint32)parent_identity);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20u * type_index);
    }
    if (type != 55 || (r_u32(state + 32) & 0x1000000))
        return mode;
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    parent_identity = r_s16(parent + 2);
    row = table + 76u * (uint32)identity;
    offset = sf_route_profile_offset(row);
    strength = (r_u32(0x8010C398 + offset) >> 6) & 0x3FF;
    sub_80069CB0((sint16)identity, identity, parent_identity, (sint16)strength, 0x892);
    return 17;
}

static sint32 sf_actor_death_route_values(sint32 identity, sint32 other_identity, sint32 output, uint32 *native_output)
{
    uint32 table, actor, state, auxiliary, row, offset, flags, graph, node, node_index;
    uint32 target_actor, model, transform, origin[3], target[3], candidate[3], node_flags;
    uint32 distance, motion;
    sint32 mode = 0, selected = -1, neighbor, slot, actor_identity, maximum;
    sint32 direction[3];
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76u * (uint32)identity + 52);
    actor_identity = r_s16(actor + 2);
    state = r_u32(actor + 28);
    sf_path_record_native_guest(actor_identity, &auxiliary, 0x80116798);
    sub_80057EF0(4, identity, 0, 640);
    sub_8005AD04((sint32)actor, 0);
    flags = r_u8(actor + 35);
    actor_identity = r_s16(actor + 2);
    w_u8(actor + 35, flags & 0xFE);
    sub_80028F3C(actor_identity, 45);
    if (r_u8(state + 65))
    {
        actor_identity = r_s16(actor + 2);
        row = r_u32(0x80115CCC) + 76u * (uint32)actor_identity;
        offset = sf_route_profile_offset(row);
        if (((r_u32(0x8010C390 + offset) >> 8) & 7) && !(randPSX() & 1))
            w_u16(r_u32(actor + 20), 0xFFFF);
        else
            w_u8(state + 65, 0);
    }
    if (!(r_u32(r_u32(actor + 12) + 404) & 0x100000))
        goto finish;
    node_index = r_u8(state + 67);
    graph = r_u32(0x80116798);
    node = graph + 12 * node_index;
    if (((r_u16(node + 6) & 0xF00) >> 8) == 7)
    {
        for (slot = 0; slot < 3; ++slot)
        {
            neighbor = r_s8(node + (uint32)slot + 8);
            if (neighbor != slot && neighbor >= 0 && ((r_u16(graph + 12u * (uint32)neighbor + 6) & 0xF00) >> 8) == 7)
            {
                selected = neighbor;
                break;
            }
        }
        if (selected < 0)
            goto finish;
        graph = r_u32(0x80116798);
        node = graph + 12u * (uint32)selected;
        target[0] = (uint32)(sint32)r_s16(node);
        target[1] = (uint32)(sint32)r_s16(node + 2);
        target[2] = (uint32)(sint32)r_s16(node + 4);
        origin[0] = (uint32)(sint32)r_s16(graph + 12u * r_u8(state + 67));
        origin[1] = (uint32)(sint32)r_s16(graph + 12u * r_u8(state + 67) + 2);
        origin[2] = (uint32)(sint32)r_s16(graph + 12u * r_u8(state + 67) + 4);
        sf_route_publish(actor, origin, target, (uint32)output, native_output);
        w_u16(state + 50, target[1]);
        motion = r_u32(actor + 12);
        w_u32(motion + 300, target[1]);
        mode = sf_route_parent_mode(actor, state, 15);
        if (mode == 15)
        {
            actor_identity = r_s16(actor + 2);
            if (actor_identity != r_s16(0x801169A0) && (sint32)(origin[1] - target[1]) >= 1281)
                sub_80056698(actor_identity);
        }
    }
    else
    {
        if (other_identity < 0)
            goto finish;
        table = r_u32(0x80115CCC);
        target_actor = r_u32(table + 76u * (uint32)other_identity + 52);
        model = r_u32(target_actor + 8);
        if (!model)
            goto finish;
        transform = r_u32(model + 12);
        origin[0] = r_u32(transform + 20);
        transform = r_u32(r_u32(target_actor + 8) + 12);
        origin[1] = r_u32(transform + 24);
        transform = r_u32(r_u32(target_actor + 8) + 12);
        origin[2] = r_u32(transform + 28);
        origin[1] = 0u - origin[1];
        transform = r_u32(r_u32(actor + 8) + 12);
        target[0] = r_u32(transform + 20);
        transform = r_u32(r_u32(actor + 8) + 12);
        target[1] = r_u32(transform + 24);
        transform = r_u32(r_u32(actor + 8) + 12);
        target[2] = r_u32(transform + 28);
        target[1] = 0u - target[1];
        direction[0] = (sint32)(origin[0] - target[0]);
        direction[1] = 0;
        direction[2] = (sint32)(origin[2] - target[2]);
        sf_vector_normalize_native(direction);
        origin[0] += (uint32)direction[0];
        origin[1] += (uint32)direction[1];
        origin[2] += (uint32)direction[2];
        maximum = 0;
        for (slot = 0; slot < 3; ++slot)
        {
            node_index = r_u8(state + 67);
            graph = r_u32(0x80116798);
            neighbor = r_s8(graph + 12 * node_index + (uint32)slot + 8);
            if (neighbor == slot || neighbor < 0)
                continue;
            node = graph + 12u * (uint32)neighbor;
            node_flags = r_u16(node + 6);
            if (((node_flags & 0xF00) >> 8) != 1 || (node_flags & 15) != 1)
                continue;
            candidate[0] = (uint32)(sint32)r_s16(node);
            candidate[1] = (uint32)(sint32)r_s16(node + 2);
            candidate[2] = (uint32)(sint32)r_s16(node + 4);
            candidate[1] = origin[1];
            sf_spatial_distance_native(origin, candidate, &distance);
            if (maximum < (sint32)distance)
            {
                selected = neighbor;
                maximum = (sint32)distance;
            }
        }
        if (selected < 0)
            goto finish;
        graph = r_u32(0x80116798);
        node = graph + 12u * (uint32)selected;
        target[0] = (uint32)(sint32)r_s16(node);
        target[1] = (uint32)(sint32)r_s16(node + 2);
        target[2] = (uint32)(sint32)r_s16(node + 4);
        origin[0] = (uint32)(sint32)r_s16(graph + 12u * r_u8(state + 67));
        origin[1] = (uint32)(sint32)r_s16(graph + 12u * r_u8(state + 67) + 2);
        origin[2] = (uint32)(sint32)r_s16(graph + 12u * r_u8(state + 67) + 4);
        sf_route_publish(actor, origin, target, (uint32)output, native_output);
        mode = sf_route_parent_mode(actor, state, 17);
    }
finish:
    if (r_u32(state + 32) & 0x20000)
    {
        sub_80073DD8(actor);
        w_u32(state + 32, r_u32(state + 32) & 0xFFFDFFFF);
    }
    return mode;
}

sint32 sub_8006090C(sint32 identity, sint32 other_identity, sint32 output)
{
    FUNCTION_MARKER(0x8006090Cu, "SCUS_942.40");
    return sf_actor_death_route_values(identity, other_identity, output, NULL);
}

sint32 sf_actor_death_route_native(sint16 victim, sint16 source, sint32 impulse[3])
{
    return sf_actor_death_route_values(victim, source, 0, (uint32 *)impulse);
}

static uint32 sf_actor_emission_point_values(sint32 a1, uint32 a2, const uint32 *native_point)
{
    uint32 entity = (uint32)a1, row, kind, flags, scene, matrix, model, models;
    uint32 value, x, y, z, fourth, result, distance, effect, node, offset, mode;
    uint32 velocity_x, product_x, product_y, product_z, colour, current_effect;
    uint16 basis[9];
    sint32 identity, segment, phase, divisor, brightness, limit, height, index;
    sint32 along_x, along_y, along_z, turn_x, turn_z;
    identity = r_s16(entity + 2u);
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    kind = r_u8(row + 36u);
    if (!kind)
    {
        flags = r_u32(row + 36u) & 0x3000u;
        kind = flags == 0x1000u ? 19u : (flags == 0x2000u ? 20u : 0u);
    }
    if (r_u32(0x80115E80u) && (uint32)identity == r_u32(0x80116AB0u))
    {
        if (kind - 12u < 2u) return 18u;
        if (kind == 18u) return kind - 6u;
    }
    if (kind - 6u < 2u) return 1u;
    sf_model_object_native(r_u32(0x80115D84u), &scene);
    if (r_u8(entity + 34u) - 1u < 2u && r_u32(r_u32(entity + 8u)) &&
        (r_u32(r_u32(entity + 28u) + 32u) & 0x200u))
        sub_800456D0(a1, 0x8011CDC8u);
    else
    {
        if (identity == 666) return (uint32)identity * 4u;
        value = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
        if (r_s16(r_u32(0x80116B98u) + 20u * value) != 3) return 3u;
        matrix = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 16u);
        w_u32(0x8011CDC8u, r_u32(matrix + 20u));
        y = r_u32(matrix + 24u);
        w_u32(0x8011CDCCu, y);
        z = r_u32(matrix + 28u);
        w_u32(0x8011CDCCu, 0u - y);
        w_u32(0x8011CDD0u, z);
        along_x = r_s16(matrix + 4u);
        along_y = r_s16(matrix + 10u);
        along_z = r_s16(matrix + 16u);
        along_y = -along_y;
        along_x = sub_800C6D4C(along_x, 256);
        along_y = sub_800C6D4C(along_y, 256);
        along_z = sub_800C6D4C(along_z, 256);
        w_u32(0x8011CDC8u, r_u32(0x8011CDC8u) + (uint32)along_x);
        y = r_u32(0x8011CDCCu);
        z = r_u32(0x8011CDD0u);
        w_u32(0x8011CDCCu, y + (uint32)along_y);
        w_u32(0x8011CDD0u, z + (uint32)along_z);
    }
    x = r_u32(0x8011CDC8u);
    value = (native_point ? native_point[0] : r_u32(a2));
    w_u32(0x8011CDB8u, x - value);
    y = r_u32(0x8011CDCCu);
    value = (native_point ? native_point[1] : r_u32(a2 + 4u));
    w_u32(0x8011CDBCu, y - value);
    z = r_u32(0x8011CDD0u);
    value = (native_point ? native_point[2] : r_u32(a2 + 8u));
    w_u32(0x8011CDC0u, z - value);
    sub_800C720C(0x8011CDB8u, 0x8011CDB8u);
    if (native_point)
        sf_spatial_distance_guest_vector_native(0x8011CDC8u, native_point, &distance);
    else
        sf_spatial_distance_guest_native(0x8011CDC8u, a2, &distance);
    x = r_u32(0x8011CDB8u);
    y = r_u32(0x8011CDBCu);
    w_u32(0x8011CDB8u, (uint32)((sint32)(0u - x) >> 3));
    z = r_u32(0x8011CDC0u);
    w_u32(0x8011CDBCu, (uint32)((sint32)(0u - y) >> 3));
    w_u32(0x8011CDC0u, (uint32)((sint32)(0u - z) >> 3));
    model = r_u32(entity + 28u);
    segment = (sint32)(distance - 512u) >> 9;
    if (model)
    {
        index = r_s16(entity + 2u);
        row = r_u32(0x80115CCCu) + 76u * (uint32)index;
        phase = r_s16(model + 56u);
        kind = r_u8(row + 36u);
        if (phase < 0) phase = -phase;
        offset = kind << 5;
        if (!kind)
        {
            flags = r_u32(row + 36u) & 0x3000u;
            offset = flags == 0x1000u ? 608u : (flags == 0x2000u ? 640u : 0u);
        }
        value = r_u32(0x8010C390u + offset);
    }
    else
    {
        value = r_u32(0x8010C390u + (r_u32(0x80115FB8u) << 5));
        phase = r_s16(0x38u);
    }
    divisor = (value >> 11) & 7u;
    if (segment < 0) goto reload_player;
    result = r_u32(0x80116AB0u);
    if ((uint32)identity == result) goto player_effect;
    if (divisor <= 0) return result;
    if (phase % divisor) goto reload_player;
    effect = sub_8004C0E8(1, r_s32(0x801166E4u));
    if (!effect) goto reload_player;
    w_u32(effect + 44u, 4u);
    index = r_s16(effect + 30u);
    w_u32(effect + 48u, 3u);
    node = 0x80137740u + 104u * (uint32)index;
    w_u32(node + 16u, r_u32(0x8011CDB8u));
    w_u32(node + 20u, r_u32(0x8011CDBCu) << 12);
    value = r_u32(0x8011CDC0u);
    w_u32(0x801166E4u, effect);
    w_u32(node + 24u, value);
    w_u8(effect + 38u, 0u);
    velocity_x = r_u32(0x8011CDB8u);
    product_x = (uint32)segment * velocity_x;
    product_y = (uint32)segment * r_u32(0x8011CDBCu);
    product_z = (uint32)segment * r_u32(0x8011CDC0u);
    x = (native_point ? native_point[0] : r_u32(a2)) - product_x;
    w_u32(0x8011CDC8u, x);
    y = (native_point ? native_point[1] : r_u32(a2 + 4u)) - product_y;
    w_u32(0x8011CDCCu, y);
    z = (native_point ? native_point[2] : r_u32(a2 + 8u)) - product_z;
    w_u32(0x8011CDD0u, z);
    w_u16(node + 80u, x - velocity_x);
    y = r_u32(0x8011CDCCu);
    value = r_u32(0x8011CDBCu);
    w_u16(node + 82u, y - value);
    z = r_u32(0x8011CDD0u);
    value = r_u32(0x8011CDC0u);
    w_u16(node + 36u, (uint32)segment + 2u);
    w_u16(node + 84u, z - value);
    x = r_u32(0x8011CDC8u);
    y = r_u32(0x8011CDCCu);
    z = r_u32(0x8011CDD0u);
    fourth = r_u32(0x8011CDD4u);
    w_u32(node, x);
    w_u32(node + 4u, y);
    w_u32(node + 8u, z);
    w_u32(node + 12u, fourth);
    w_u32(node + 32u, 0x96C8u);
    if (r_u32(0x80115E80u) && r_u32(0x80115FB8u) == 12u)
        w_u32(node + 32u, 0x9600u);
    sub_800C811C(node + 40u, 0, 400, 400, r_s32(node + 32u));
    sub_800C7BB0((sint32)scene, node + 40u);
reload_player:
    result = r_u32(0x80116AB0u);
    if ((uint32)identity != result) return result;
player_effect:
    result = r_s16(0x80116AE4u) + 24 < 120;
    if (!result) return result;
    mode = r_u32(0x80115E80u);
    if (mode && r_u32(0x80115FB8u) == 12u) return 12u;
    model = r_u32(entity + 8u);
    matrix = r_u32(model + 28u);
    along_x = r_s16(matrix + 4u);
    along_y = r_s16(matrix + 6u);
    along_z = r_s16(matrix + 8u);
    brightness = (along_x + along_y + along_z) >> 1;
    if (brightness >= 4097) brightness = 4096;
    matrix = r_u32(r_u32(model + 24u) + 32u);
    w_u32(0x8011CDC8u, r_u32(matrix + 20u));
    matrix = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 32u);
    y = r_u32(matrix + 24u);
    w_u32(0x8011CDCCu, y);
    matrix = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 32u);
    z = r_u32(matrix + 28u);
    w_u32(0x8011CDCCu, 8u - y);
    w_u32(0x8011CDD0u, z);
    for (offset = 0u; offset < 9u; ++offset)
    {
        matrix = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 32u);
        value = r_u16(matrix + 2u * offset);
        basis[offset] = offset & 1u ? (uint16)(0u - value) : (uint16)value;
    }
    turn_x = (sint16)basis[1];
    turn_z = (sint16)basis[7];
    w_u32(0x8011CDB8u, (uint32)turn_x);
    w_u32(0x8011CDBCu, (uint32)(sint32)(sint16)basis[4]);
    w_u32(0x8011CDC0u, (uint32)turn_z);
    w_u32(0x8011CDC0u, 0u - (uint32)turn_z);
    w_u32(0x8011CDB8u, 0u - (uint32)turn_x);
    w_u32(0x8011CDBCu, 0u - (uint32)(sint32)(sint16)basis[4]);
    colour = (uint32)brightness * 9u;
    w_u32(0x8011CDBCu, ((uint32)sub_800EC8F4() & 0x1FFFu) | 0x8000u);
    value = (uint32)sub_800EC8F4() & 0x1FFFu;
    w_u32(0x8011CDC0u, value - (r_u32(0x8011CDB8u) << 3));
    value = (uint32)sub_800EC8F4() & 0x1FFFu;
    current_effect = r_u32(0x801166E0u);
    w_u32(0x8011CDB8u, (0u - (uint32)turn_z) * 8u + value);
    result = sub_8004C0E8(1, (sint32)current_effect);
    effect = result;
    if (!effect) return result;
    matrix = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 28u);
    index = r_s16(effect + 30u);
    x = r_u32(matrix + 20u);
    matrix = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 28u);
    y = r_u32(matrix + 24u);
    model = r_u32(entity + 8u);
    models = r_u32(model + 24u);
    limit = r_s16(0x80116B58u);
    matrix = r_u32(models + 28u);
    w_u32(0x801166E0u, effect);
    z = r_u32(matrix + 28u);
    height = (sint32)(32u - y);
    node = 0x80137740u + 104u * (uint32)index;
    if (height < limit) limit = height;
    w_u16(effect + 26u, 0xE000u);
    w_u32(effect + 44u, 6u);
    w_u16(effect + 28u, (uint32)limit);
    w_u32(effect + 48u, 2u);
    x = r_u32(0x8011CDC8u);
    y = r_u32(0x8011CDCCu);
    z = r_u32(0x8011CDD0u);
    fourth = r_u32(0x8011CDD4u);
    w_u32(node, x);
    w_u32(node + 4u, y);
    w_u32(node + 8u, z);
    w_u32(node + 12u, fourth);
    w_u16(node + 36u, 60u);
    w_u32(node + 16u, (uint32)(r_s32(0x8011CDB8u) >> 12));
    w_u32(node + 20u, r_u32(0x8011CDBCu));
    w_u32(node + 24u, (uint32)(r_s32(0x8011CDC0u) >> 12));
    value = (uint32)sub_800EC8F4() & 0x7FFu;
    w_u16(node + 98u, value);
    w_u16(node + 100u, 256u);
    w_u16(node + 96u, 7u);
    x = (uint32)((sint32)colour >> 10);
    y = (uint32)((sint32)colour >> 8);
    colour = (x << 16) + ((y - x) << 8) + y;
    sub_800C8148(node + 40u, (sint32)colour, 400, 400);
    return (uint32)sub_800C7BB0((sint32)scene, node + 40u);
}

uint32 sub_8004E1F0(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8004E1F0u, "SCUS_942.40");
    return sf_actor_emission_point_values(a1, a2, NULL);
}

uint32 sf_actor_emission_point_native(uint32 actor, const uint32 point[3])
{
    return sf_actor_emission_point_values((sint32)actor, 0, point);
}

static sint32 sf_actor_axis_offsets_values(sint32 a1, sint32 a2, uint32 a3, uint32 a4, uint32 *native_first, uint32 *native_second)
{
    uint32 v5;
    sint32 v7;
    uint32 v8;
    sint32 v10;
    sint32 v11;
    sint32 v12;
    sint32 v13;
    sint32 v14;
    sint32 v15;
    sint32 v16;
    sint32 v17;
    sint32 v18;
    sint32 v19;
    sint32 v20;
    sint32 v21;
    uint32 v22;
    sint32 v23;
    sint32 v24;
    sint32 v25;
    sint32 v26;
    sint32 v27;
    sint32 v28;
    sint32 v29;
    sint32 v30;
    sint32 v31;
    sint32 v32;
    sint32 v33;
    sint32 v34;
    uint32 v35;
    sint32 v36;
    sint32 v37;
    sint32 v38;
    sint32 v39;
    sint32 v40;
    sint32 v41;
    sint32 v42;
    sint32 v43;
    bool v44;
    sint32 result;
    sint32 v46;
    sint32 v47;
    sint32 v48;
    sint32 v49;
    sint32 v50;
    sint32 v51;
    sint32 v52;
    sint32 v53;
    sint32 v54;
    sint32 v55;
    sint32 v56;
    sint32 v57;
    sint32 v58;
    sint32 v59;
    sint32 v60;
    sint32 v61;
    sint32 v62;
    sint32 v63;
    sint32 v64;
    sint32 v65;
    sint32 v66;
    sint32 v67;
    sint32 v68;
    sint32 v69;
    sint32 v70;
    sint32 v71;
    sint32 v72;
    bool v73;
    bool v74;
    bool v75;
    sint32 v76;
    sint32 v77;
    sint32 v78;
    sint32 v79;
    sint32 v80;
    sint32 v81;
    sint32 v82;
    sint32 v83;
    sint32 v84;
    sint32 v85;
    sint32 v86;
    sint32 v87;
    sint32 v88;
    uint32 camera_cell, camera_matrix, camera_index;
    sint16 camera_basis[9];
    uint32 output_value, operand;
    v5 = r_u32(((uint32)a1 + 12u));
    v7 = r_s32(v5 + 260u);
    v8 = r_u32((v5 + 416u));
    {
        if (native_first)
            native_first[0] = 0u;
        else
            w_u32(a3, 0u);
    }
    {
        if (native_first)
            native_first[1] = 0u;
        else
            w_u32(a3 + 4u, 0u);
    }
    {
        if (native_first)
            native_first[2] = 0u;
        else
            w_u32(a3 + 8u, 0u);
    }
    {
        if (native_second)
            native_second[0] = 0u;
        else
            w_u32(a4, 0u);
    }
    {
        if (native_second)
            native_second[1] = 0u;
        else
            w_u32(a4 + 4u, 0u);
    }
    {
        if (native_second)
            native_second[2] = 0u;
        else
            w_u32(a4 + 8u, 0u);
    }
    if (a2 == r_u32((v8 + 36u)))
    {
        v51 = (sint16)r_u16((r_u32((r_u32(((uint32)a1 + 8u)) + 12u)) + 4u));
        v52 = -(sint16)r_u16((r_u32((r_u32(((uint32)a1 + 8u)) + 12u)) + 10u));
        v54 = -v51;
        v53 = (sint16)r_u16((r_u32((r_u32(((uint32)a1 + 8u)) + 12u)) + 16u));
        if (r_u8((v8 + 28u)))
        {
            v10 = r_u32((v8 + 12u));
            if (v10)
            {
                v55 = sub_800C6D4C(v53, v10);
                v59 = sub_800C6D4C(0, r_u32((v8 + 12u)));
                v63 = sub_800C6D4C(v54, r_u32((v8 + 12u)));
                {
                    output_value = (native_second ? native_second[0] : r_u32(a4));
                    operand = (uint32)(v55);
                    {
                        if (native_second)
                            native_second[0] = output_value + operand;
                        else
                            w_u32(a4, output_value + operand);
                    }
                }
                {
                    output_value = (native_second ? native_second[1] : r_u32(a4 + 4u));
                    operand = (uint32)(v59);
                    {
                        if (native_second)
                            native_second[1] = output_value + operand;
                        else
                            w_u32(a4 + 4u, output_value + operand);
                    }
                }
                {
                    output_value = (native_second ? native_second[2] : r_u32(a4 + 8u));
                    operand = (uint32)(v63);
                    {
                        if (native_second)
                            native_second[2] = output_value + operand;
                        else
                            w_u32(a4 + 8u, output_value + operand);
                    }
                }
            }
            v11 = r_u32((v8 + 20u));
            if (v11)
            {
                v56 = sub_800C6D4C(v51, v11);
                v60 = sub_800C6D4C(v52, r_u32((v8 + 20u)));
                v64 = sub_800C6D4C(v53, r_u32((v8 + 20u)));
                {
                    output_value = (native_second ? native_second[0] : r_u32(a4));
                    operand = (uint32)(v56);
                    {
                        if (native_second)
                            native_second[0] = output_value + operand;
                        else
                            w_u32(a4, output_value + operand);
                    }
                }
                {
                    output_value = (native_second ? native_second[1] : r_u32(a4 + 4u));
                    operand = (uint32)(v60);
                    {
                        if (native_second)
                            native_second[1] = output_value + operand;
                        else
                            w_u32(a4 + 4u, output_value + operand);
                    }
                }
                {
                    output_value = (native_second ? native_second[2] : r_u32(a4 + 8u));
                    operand = (uint32)(v64);
                    {
                        if (native_second)
                            native_second[2] = output_value + operand;
                        else
                            w_u32(a4 + 8u, output_value + operand);
                    }
                }
            }
            {
                output_value = (native_second ? native_second[1] : r_u32(a4 + 4u));
                operand = (uint32)(r_u32((v8 + 16u)));
                {
                    if (native_second)
                        native_second[1] = output_value + operand;
                    else
                        w_u32(a4 + 4u, output_value + operand);
                }
            }
        }
        else
        {
            v18 = r_u32((v8 + 12u));
            v12 = r_u32((v8 + 16u));
            v13 = r_u32((v8 + 20u));
            v14 = r_u32((v8 + 24u));
            {
                if (native_second)
                    native_second[0] = (uint32)(v18);
                else
                    w_u32(a4, (uint32)(v18));
            }
            {
                if (native_second)
                    native_second[1] = (uint32)(v12);
                else
                    w_u32(a4 + 4u, (uint32)(v12));
            }
            {
                if (native_second)
                    native_second[2] = (uint32)(v13);
                else
                    w_u32(a4 + 8u, (uint32)(v13));
            }
            {
                if (native_second)
                    native_second[3] = (uint32)(v14);
                else
                    w_u32(a4 + 12u, (uint32)(v14));
            }
        }
        v18 = (native_second ? (sint32)native_second[0] : r_s32(a4));
        v15 = (native_second ? (sint32)native_second[1] : r_s32(a4 + 4u));
        v16 = (native_second ? (sint32)native_second[2] : r_s32(a4 + 8u));
        v17 = (native_second ? (sint32)native_second[3] : r_s32(a4 + 12u));
        {
            if (native_first)
                native_first[0] = (uint32)(v18);
            else
                w_u32(a3, (uint32)(v18));
        }
        {
            if (native_first)
                native_first[1] = (uint32)(v15);
            else
                w_u32(a3 + 4u, (uint32)(v15));
        }
        {
            if (native_first)
                native_first[2] = (uint32)(v16);
            else
                w_u32(a3 + 8u, (uint32)(v16));
        }
        {
            if (native_first)
                native_first[3] = (uint32)(v17);
            else
                w_u32(a3 + 12u, (uint32)(v17));
        }
        if (v7 != 4096 && v7)
        {
            v18 = sub_800C6D90((native_first ? (sint32)native_first[0] : r_s32(a3)), v7);
            v19 = (native_first ? (sint32)native_first[1] : r_s32(a3 + 4u));
            {
                if (native_first)
                    native_first[0] = (uint32)(v18);
                else
                    w_u32(a3, (uint32)(v18));
            }
            v20 = sub_800C6D90(v19, v7);
            v21 = (native_first ? (sint32)native_first[2] : r_s32(a3 + 8u));
            {
                if (native_first)
                    native_first[1] = (uint32)(v20);
                else
                    w_u32(a3 + 4u, (uint32)(v20));
            }
            {
                if (native_first)
                    native_first[2] = (uint32)(sub_800C6D90(v21, v7));
                else
                    w_u32(a3 + 8u, (uint32)(sub_800C6D90(v21, v7)));
            }
        }
        v73 = r_u8((v8 + 29u)) == 0;
        v74 = r_u8((v8 + 30u)) == 0;
        v75 = r_u8((v8 + 31u)) == 0;
        if (v73 || v74 || v75)
        {
            v22 = r_u32((v8 + 36u));
            v67 = r_u32(v22 + 156u);
            v69 = r_u32(v22 + 160u);
            v71 = r_u32(v22 + 164u);
            v17 = r_u32(v22 + 168u);
            if (!v73)
            {
                v29 = sub_800C6D4C(v67, v51);
                v30 = sub_800C6D4C(v69, v52);
                v77 = (sint32)((uint32)v29 + (uint32)v30 + (uint32)sub_800C6D4C(v71, v53));
                v57 = sub_800C6D4C(v51, v77);
                v26 = sub_800C6D4C(v52, v77);
                v27 = v53;
                v28 = v77;
            }
            else
            {
                if (v75)
                {
                    {
                        output_value = (native_second ? native_second[0] : r_u32(a4));
                        operand = (uint32)(v67);
                        {
                            if (native_second)
                                native_second[0] = output_value + operand;
                            else
                                w_u32(a4, output_value + operand);
                        }
                    }
                    v23 = (sint32)((native_second ? native_second[2] : r_u32(a4 + 8u)) + (uint32)v71);
                    goto LABEL_21;
                }
                v24 = sub_800C6D4C(v67, v53);
                v25 = sub_800C6D4C(v69, 0);
                v76 = (sint32)((uint32)v24 + (uint32)v25 + (uint32)sub_800C6D4C(v71, v54));
                v57 = sub_800C6D4C(v53, v76);
                v26 = sub_800C6D4C(0, v76);
                v27 = -v51;
                v28 = v76;
            }
            v61 = v26;
            v65 = sub_800C6D4C(v27, v28);
            {
                output_value = (native_second ? native_second[0] : r_u32(a4));
                operand = (uint32)(v57);
                {
                    if (native_second)
                        native_second[0] = output_value + operand;
                    else
                        w_u32(a4, output_value + operand);
                }
            }
            {
                output_value = (native_second ? native_second[1] : r_u32(a4 + 4u));
                operand = (uint32)(v61);
                {
                    if (native_second)
                        native_second[1] = output_value + operand;
                    else
                        w_u32(a4 + 4u, output_value + operand);
                }
            }
            v23 = (sint32)((native_second ? native_second[2] : r_u32(a4 + 8u)) + (uint32)v65);
        LABEL_21:
            {
                if (native_second)
                    native_second[2] = (uint32)(v23);
                else
                    w_u32(a4 + 8u, (uint32)(v23));
            }
            if (v74)
            {
                output_value = (native_second ? native_second[1] : r_u32(a4 + 4u));
                operand = (uint32)(v69);
                {
                    if (native_second)
                        native_second[1] = output_value + operand;
                    else
                        w_u32(a4 + 4u, output_value + operand);
                }
            }
            if (v7 != 4096 && v7)
            {
                v31 = sub_800C6D4C((native_second ? (sint32)native_second[0] : r_s32(a4)), v7);
                v32 = (native_second ? (sint32)native_second[1] : r_s32(a4 + 4u));
                {
                    if (native_second)
                        native_second[0] = (uint32)(v31);
                    else
                        w_u32(a4, (uint32)(v31));
                }
                v33 = sub_800C6D4C(v32, v7);
                v34 = (native_second ? (sint32)native_second[2] : r_s32(a4 + 8u));
                {
                    if (native_second)
                        native_second[1] = (uint32)(v33);
                    else
                        w_u32(a4 + 4u, (uint32)(v33));
                }
                {
                    if (native_second)
                        native_second[2] = (uint32)(sub_800C6D4C(v34, v7));
                    else
                        w_u32(a4 + 8u, (uint32)(sub_800C6D4C(v34, v7)));
                }
            }
            if ((native_second ? (sint32)native_second[1] : r_s32(a4 + 4u)) <= 0)
                {
                    if (native_second)
                        native_second[1] = 0u;
                    else
                        w_u32(a4 + 4u, 0u);
                }
            v35 = r_u32((v8 + 36u));
            v68 = r_u32(v35 + 92u);
            v70 = r_u32(v35 + 96u);
            v72 = r_u32(v35 + 100u);
            v17 = r_u32(v35 + 104u);
            if (v73)
            {
                if (v75)
                {
                    {
                        output_value = (native_first ? native_first[0] : r_u32(a3));
                        operand = (uint32)(v68);
                        {
                            if (native_first)
                                native_first[0] = output_value + operand;
                            else
                                w_u32(a3, output_value + operand);
                        }
                    }
                    v36 = (sint32)((native_first ? native_first[2] : r_u32(a3 + 8u)) + (uint32)v72);
                LABEL_34:
                    {
                        if (native_first)
                            native_first[2] = (uint32)(v36);
                        else
                            w_u32(a3 + 8u, (uint32)(v36));
                    }
                    if (v74)
                    {
                        output_value = (native_first ? native_first[1] : r_u32(a3 + 4u));
                        operand = (uint32)(v70);
                        {
                            if (native_first)
                                native_first[1] = output_value + operand;
                            else
                                w_u32(a3 + 4u, output_value + operand);
                        }
                    }
                    if ((native_first ? (sint32)native_first[1] : r_s32(a3 + 4u)) <= 0)
                        {
                            if (native_first)
                                native_first[1] = 0u;
                            else
                                w_u32(a3 + 4u, 0u);
                        }
                    goto LABEL_38;
                }
                v37 = sub_800C6D4C(v68, v53);
                v38 = sub_800C6D4C(v70, 0);
                v78 = (sint32)((uint32)v37 + (uint32)v38 + (uint32)sub_800C6D4C(v72, v54));
                v58 = sub_800C6D4C(v53, v78);
                v39 = sub_800C6D4C(0, v78);
                v40 = -v51;
                v41 = v78;
            }
            else
            {
                v42 = sub_800C6D4C(v68, v51);
                v43 = sub_800C6D4C(v70, v52);
                v79 = (sint32)((uint32)v42 + (uint32)v43 + (uint32)sub_800C6D4C(v72, v53));
                v58 = sub_800C6D4C(v51, v79);
                v39 = sub_800C6D4C(v52, v79);
                v40 = v53;
                v41 = v79;
            }
            v62 = v39;
            v66 = sub_800C6D4C(v40, v41);
            {
                output_value = (native_first ? native_first[0] : r_u32(a3));
                operand = (uint32)(v58);
                {
                    if (native_first)
                        native_first[0] = output_value + operand;
                    else
                        w_u32(a3, output_value + operand);
                }
            }
            {
                output_value = (native_first ? native_first[1] : r_u32(a3 + 4u));
                operand = (uint32)(v62);
                {
                    if (native_first)
                        native_first[1] = output_value + operand;
                    else
                        w_u32(a3 + 4u, output_value + operand);
                }
            }
            v36 = (sint32)((native_first ? native_first[2] : r_u32(a3 + 8u)) + (uint32)v66);
            goto LABEL_34;
        }
    }
LABEL_38:
    v44 = !(uint8)sub_8003559C(a1);
    result = 1;
    if (!v44)
    {
        camera_cell = r_u32(0x80115D84u);
        for (camera_index = 0u; camera_index < 9u; ++camera_index)
        {
            camera_matrix = r_u32(r_u32(camera_cell));
            camera_basis[camera_index] = (sint16)r_u16(camera_matrix + 2u * camera_index);
            if (camera_index & 1u)
                camera_basis[camera_index] = (sint16)(0u - (uint16)camera_basis[camera_index]);
        }
        v80 = -(sint32)camera_basis[6];
        v81 = camera_basis[0];
        v46 = sub_800C6D4C((native_second ? (sint32)native_second[0] : r_s32(a4)), v80);
        v47 = sub_800C6D4C((native_second ? (sint32)native_second[1] : r_s32(a4 + 4u)), 0);
        v87 = (sint32)((uint32)v46 + (uint32)v47 + (uint32)sub_800C6D4C((native_second ? (sint32)native_second[2] : r_s32(a4 + 8u)), v81));
        v82 = sub_800C6D4C(v80, v87);
        v84 = sub_800C6D4C(0, v87);
        v86 = sub_800C6D4C(v81, v87);
        {
            output_value = (native_second ? native_second[0] : r_u32(a4));
            operand = (uint32)(v82);
            {
                if (native_second)
                    native_second[0] = output_value - operand;
                else
                    w_u32(a4, output_value - operand);
            }
        }
        {
            output_value = (native_second ? native_second[1] : r_u32(a4 + 4u));
            operand = (uint32)(v84);
            {
                if (native_second)
                    native_second[1] = output_value - operand;
                else
                    w_u32(a4 + 4u, output_value - operand);
            }
        }
        {
            output_value = (native_second ? native_second[2] : r_u32(a4 + 8u));
            operand = (uint32)(v86);
            {
                if (native_second)
                    native_second[2] = output_value - operand;
                else
                    w_u32(a4 + 8u, output_value - operand);
            }
        }
        v48 = sub_800C6D4C((native_first ? (sint32)native_first[0] : r_s32(a3)), v80);
        v49 = sub_800C6D4C((native_first ? (sint32)native_first[1] : r_s32(a3 + 4u)), 0);
        v88 = (sint32)((uint32)v48 + (uint32)v49 + (uint32)sub_800C6D4C((native_first ? (sint32)native_first[2] : r_s32(a3 + 8u)), v81));
        v83 = sub_800C6D4C(v80, v88);
        v85 = sub_800C6D4C(0, v88);
        v50 = sub_800C6D4C(v81, v88);
        {
            output_value = (native_first ? native_first[0] : r_u32(a3));
            operand = (uint32)(v83);
            {
                if (native_first)
                    native_first[0] = output_value - operand;
                else
                    w_u32(a3, output_value - operand);
            }
        }
        {
            output_value = (native_first ? native_first[1] : r_u32(a3 + 4u));
            operand = (uint32)(v85);
            {
                if (native_first)
                    native_first[1] = output_value - operand;
                else
                    w_u32(a3 + 4u, output_value - operand);
            }
        }
        {
            output_value = (native_first ? native_first[2] : r_u32(a3 + 8u));
            operand = (uint32)(v50);
            {
                if (native_first)
                    native_first[2] = output_value - operand;
                else
                    w_u32(a3 + 8u, output_value - operand);
            }
        }
        return 1;
    }
    return result;
}

sint32 sub_8007265C(sint32 a1, sint32 a2, uint32 a3, uint32 a4)
{
    FUNCTION_MARKER(0x8007265Cu, "SCUS_942.40");
    return sf_actor_axis_offsets_values(a1, a2, a3, a4, NULL, NULL);
}

sint32 sf_actor_axis_offsets_native(uint32 actor, uint32 properties, uint32 first[4], uint32 second[4])
{
    return sf_actor_axis_offsets_values((sint32)actor, (sint32)properties, 0, 0, first, second);
}

static uint32 sf_pad_button_word_800D7AEC(uint32 buttons, uint32 bit)
{
    return (buttons & 0xFFFFFFFC) + (((buttons & 3) * 8 + bit) >> 5) * 4;
}

static uint32 sf_pad_button_test_800D7AEC(uint32 buttons, uint32 bit)
{
    uint32 shift = ((buttons & 3) * 8 + bit) & 31;
    return r_u32(sf_pad_button_word_800D7AEC(buttons, bit)) & ((uint32)1 << shift);
}

static void sf_pad_button_clear_800D7AEC(uint32 buttons, uint32 bit)
{
    uint32 address = sf_pad_button_word_800D7AEC(buttons, bit);
    uint32 shift = ((buttons & 3) * 8 + bit) & 31;
    uint32 value = r_u32(address);
    w_u32(address, value & ~((uint32)1 << shift));
}

sint32 sub_800D7AEC(uint32 output, uint32 packet, sint32 port)
{
    FUNCTION_MARKER(0x800D7AEC, "SCUS_942.40");
    uint8 status = r_u8(packet);
    if (status == 255)
    {
        w_u8(output, 255);
        w_u8(output + 1, 0);
        w_u16(output + 4, 0);
        return 255;
    }
    w_u8(output, status);
    uint8 identifier = r_u8(packet + 1);
    w_u8(output + 2, 0);
    w_u8(output + 1, identifier >> 4);
    uint32 high_buttons = r_u8(packet + 2);
    uint32 low_buttons = r_u8(packet + 3);
    w_u16(output + 4, ~((high_buttons << 8) | low_buttons));
    w_u8(output + 6, r_u8(packet + 4));
    w_u8(output + 7, r_u8(packet + 5));
    w_u8(output + 8, r_u8(packet + 6));
    w_u8(output + 9, r_u8(packet + 7));
    sint32 state = PadGetState(port);
    sint32 mode = PadInfoMode(port, 2, 0);
    if (mode && r_u8(0x8011688C) && state == 6)
    {
        if (PadSetActAlign(port, (uint8 *)psx_addr(0x80116564, 6)))
            PadSetAct(port, (uint8 *)psx_addr(0x80116888, 2), 2);
    }

    uint32 buttons = output + 4;
    w_u32(output + 12, 0);
    w_u32(output + 16, 0);
    w_u32(output + 20, 0);
    if (sf_pad_button_test_800D7AEC(buttons, 12))
        w_u32(output + 20, 127);
    if (sf_pad_button_test_800D7AEC(buttons, 14))
        w_u32(output + 20, r_u32(output + 20) - 127);
    if (sf_pad_button_test_800D7AEC(buttons, 13))
        w_u32(output + 12, r_u32(output + 12) + 127);
    if (sf_pad_button_test_800D7AEC(buttons, 15))
        w_u32(output + 12, r_u32(output + 12) - 127);
    if (sf_pad_button_test_800D7AEC(buttons, 12) && sf_pad_button_test_800D7AEC(buttons, 14))
    {
        sf_pad_button_clear_800D7AEC(buttons, 12);
        sf_pad_button_clear_800D7AEC(buttons, 14);
    }
    if (sf_pad_button_test_800D7AEC(buttons, 13) && sf_pad_button_test_800D7AEC(buttons, 15))
    {
        sf_pad_button_clear_800D7AEC(buttons, 13);
        sf_pad_button_clear_800D7AEC(buttons, 15);
    }
    if (sf_pad_button_test_800D7AEC(buttons, 12) || sf_pad_button_test_800D7AEC(buttons, 14))
    {
        sf_pad_button_clear_800D7AEC(buttons, 13);
        sf_pad_button_clear_800D7AEC(buttons, 15);
    }
    else if (sf_pad_button_test_800D7AEC(buttons, 13) || sf_pad_button_test_800D7AEC(buttons, 15))
    {
        sf_pad_button_clear_800D7AEC(buttons, 12);
        sf_pad_button_clear_800D7AEC(buttons, 14);
    }

    uint8 kind = r_u8(output + 1);
    if (kind != 2 && kind != 5 && kind != 7)
        return 7;
    sint32 right_x = r_u8(output + 8);
    w_u8(output + 2, 1);
    right_x -= 127;
    if (right_x >= 128)
        right_x = 127;
    sint32 right_y = r_u8(output + 9);
    w_u32(output + 28, right_x);
    w_u32(output + 32, 0);
    sint32 right_z = right_y - 127 >= 128 ? -127 : 127 - right_y;
    sint32 left_x = r_u8(output + 6);
    w_u32(output + 36, right_z);
    left_x -= 127;
    if (left_x >= 128)
        left_x = 127;
    sint32 left_y = r_u8(output + 7);
    w_u32(output + 44, left_x);
    w_u32(output + 48, 0);
    sint32 left_z = left_y - 127 >= 128 ? -127 : 127 - left_y;
    uint32 result = r_u32(output + 12);
    w_u32(output + 52, left_z);
    if (result)
        return result;
    result = r_u32(output + 16);
    if (result)
        return result;
    result = r_u32(output + 20);
    if (result)
        return result;

    sint32 z = r_s32(output + 36);
    sint32 absolute_z = z < 0 ? (uint32)0 - (uint32)z : z;
    if (absolute_z < 97)
    {
        sint32 x = r_s32(output + 28);
        sint32 absolute_x = x < 0 ? (uint32)0 - (uint32)x : x;
        if (absolute_x < 97)
            return 0;
    }
    sint32 x = r_s32(output + 28);
    sint32 absolute_x = x < 0 ? (uint32)0 - (uint32)x : x;
    uint32 direction;
    if (absolute_x < absolute_z)
    {
        if (z >= 97)
            direction = 12;
        else if (z < -96)
            direction = 14;
        else
            return 0;
    }
    else
    {
        if (x >= 97)
            direction = 13;
        else if (x < -96)
            direction = 15;
        else
            return buttons & 3;
    }
    uint32 address = sf_pad_button_word_800D7AEC(buttons, direction);
    uint32 value = r_u32(address);
    uint32 shift = ((buttons & 3) * 8 + direction) & 31;
    w_u32(address, value | ((uint32)1 << shift));
    return address;
}
