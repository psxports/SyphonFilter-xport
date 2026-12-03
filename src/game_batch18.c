#include "game_draft.h"
#include "batch.h"
#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_80084CC0(uint8 window, sint32 mode);
extern uint32 sub_80084D70(uint8 index, uint8 enabled);

/* TODO Integrate guest pointer and missing SDK adapters before use */

static void sf_d0f08_publish(uint32 node, const uint32 *matrix)
{
    uint32 destination = r_u32(node + 32u);
    uint32 first = matrix[0], second = matrix[1], third = matrix[2], fourth = matrix[3];
    w_u32(destination, first);
    w_u32(destination + 4u, second);
    w_u32(destination + 8u, third);
    w_u32(destination + 12u, fourth);
    first = matrix[4];
    second = matrix[5];
    third = matrix[6];
    fourth = matrix[7];
    w_u32(destination + 16, first);
    w_u32(destination + 20, second);
    w_u32(destination + 24, third);
    w_u32(destination + 28, fourth);
    w_u8(r_u32(node + 32u) + 44u, 1u);
}

static void sf_d0f08_add_angle(uint32 address, sint32 delta)
{
    uint32 value = r_u16(address);
    w_u16(address, (uint16)(value + (uint32)delta));
}

sint32 sub_800D0F08(uint32 owner, uint32 sequence, uint8 publish)
{
    uint32 flags, cursor, descriptor, nodes, definition, tag, callback, payload, old_base;
    uint32 control, angles, node, old_transform, parameters, auxiliary;
    uint32 index, first_byte, second_byte, third_byte, size, value;
    uint32 current, next, x, y, z;
    uint16 selected, blend_mask = 0x7FFFu;
    uint32 blending;

    union
    {
        uint32 words[8];
        uint16 halves[16];
    } matrix;

    FUNCTION_MARKER(0x800D0F08u, "SCUS_942.40");
    flags = r_u32(sequence + 8u);
    cursor = r_u32(sequence + 16u);
    blending = (flags >> 29) & 1u;
    value = r_u8(cursor);
    descriptor = r_u32(owner + 16u);
    nodes = r_u32(owner + 24u);
    definition = r_u32(descriptor + 32u);
    value &= 0xF0u;
    if (value != 0xF0u)
        return (sint32)value;
    tag = r_u8(cursor + 1u);
    w_u32(sequence + 20u, tag);
    if (blending)
    {
        value = r_u8(sequence + 8u);
        if (tag == 252u)
        {
            cursor = r_u32(sequence + 12u);
            w_u32(sequence + 16u, cursor);
            tag = r_u8(cursor + 1u);
        }
        flags = r_u32(sequence + 40u);
        if (flags == 0x8000u)
            blend_mask = 11053u;
        else if (flags == 0x4000u)
            blend_mask = 21714u;
        value -= 1u;
        flags = r_u32(sequence + 8u);
        w_u32(sequence + 8u, value ? (flags & 0xFFFFFF00u) | value : flags & 0xDFFFFF00u);
    }
    else
    {
        if (tag == 252u && (r_u32(sequence + 8u) & 0x10000000u))
        {
            cursor = r_u32(sequence + 12u);
            w_u32(sequence + 16u, cursor);
            tag = r_u8(cursor + 1u);
            w_u32(sequence + 20u, tag);
        }
        flags = r_u32(sequence + 32u);
        if ((flags & 0x04000000u) && (flags & 0xFFu) == tag)
        {
            callback = r_u32(sequence + 28u);
            if (callback)
            {
                payload = r_u32(sequence + 36u);
                old_base = r_u32(sequence + 12u);
                sf_draft_call(callback, 3u, (const uint32[]){owner, tag | 0x04000000u, payload});
                value = r_u32(sequence + 12u);
                if (value != old_base)
                    return (sint32)value;
            }
        }
    }
    cursor += 2u;
    first_byte = r_u8(cursor);
    second_byte = r_u8(cursor + 1u);
    selected = (uint16)((first_byte << 8) | second_byte);
    cursor += 2u;
    index = 0u;
    parameters = sequence;
    auxiliary = cursor + 2u;
    if ((sint32)r_u32(definition + 4u) > 0)
    {
        do
        {
            control = r_u8(cursor);
            angles = r_u32(owner + 36u) + 8u * index;
            node = r_u32(nodes);
            if (blending)
            {
                old_transform = r_u32(node + 32u);
                if (blend_mask & 1u)
                {
                    current = (uint32)r_s16(angles);
                    value = (uint32)r_s16(parameters + 52);
                    x = sub_800D0E94(current, value);
                    current = (uint32)r_s16(angles + 2u);
                    w_u16(angles, (uint16)x);
                    value = (uint32)r_s16(parameters + 54);
                    y = sub_800D0E94(current, value);
                    next = (uint32)r_s16(angles + 4u);
                    w_u16(angles + 2u, (uint16)y);
                    value = (uint32)r_s16(parameters + 56);
                    z = sub_800D0E94(next, value);
                    w_u16(angles + 4u, (uint16)z);
                    sf_animation_rotation_native(angles, matrix.halves);
                    matrix.halves[9] = 0;
                    matrix.words[5] = r_u32(old_transform + 20u);
                    matrix.words[6] = r_u32(old_transform + 24u);
                    matrix.words[7] = r_u32(old_transform + 28u);
                    sf_d0f08_publish(node, matrix.words);
                }
                blend_mask >>= 1;
            }
            if (selected & 1u)
            {
                if (blending)
                {
                    size = !(control & 0x80u) ? 2u : (control & 0x40u) ? 4u : (control & 0x20u) ? 6u : 3u;
                    auxiliary += size;
                    cursor += size;
                    if (tag == 1u || !index)
                    {
                        auxiliary += 3u;
                        cursor += 3u;
                    }
                }
                else
                {
                    if (!(control & 0x80u))
                    {
                        first_byte = r_u8(auxiliary - 1u);
                        auxiliary += 2u;
                        cursor += 2u;
                        sf_d0f08_add_angle(angles, (sint32)(control << 25) >> 27);
                        sf_d0f08_add_angle(angles + 2u, (sint32)((control << 30) | ((first_byte & 0xE0u) << 22)) >> 27);
                        sf_d0f08_add_angle(angles + 4u, (sint32)(first_byte << 27) >> 27);
                    }
                    else if (control & 0x40u)
                    {
                        first_byte = r_u8(auxiliary - 1u);
                        second_byte = r_u8(auxiliary);
                        third_byte = r_u8(auxiliary + 1u);
                        auxiliary += 4u;
                        cursor += 4u;
                        sf_d0f08_add_angle(angles, (sint32)((control << 26) | ((first_byte & 0xF0u) << 18)) >> 22);
                        sf_d0f08_add_angle(angles + 2u, (sint32)((first_byte << 28) | ((second_byte & 0xFCu) << 20)) >> 22);
                        sf_d0f08_add_angle(angles + 4u, ((sint32)(second_byte << 30) >> 22) | (sint32)third_byte);
                    }
                    else if (!(control & 0x20u))
                    {
                        first_byte = r_u8(auxiliary - 1u);
                        second_byte = r_u8(auxiliary);
                        auxiliary += 3u;
                        cursor += 3u;
                        sf_d0f08_add_angle(angles, (sint32)((control << 27) | ((first_byte & 0xC0u) << 19)) >> 25);
                        sf_d0f08_add_angle(angles + 2u, (sint32)((first_byte << 26) | ((second_byte & 0x80u) << 18)) >> 25);
                        sf_d0f08_add_angle(angles + 4u, (sint32)(second_byte << 25) >> 25);
                    }
                    else
                    {
                        control = (control & 0x10u) ? control | 0xE0u : control & 0x1Fu;
                        cursor += 6u;
                        value = (control << 8) + r_u8(auxiliary - 1u);
                        w_u16(angles, (uint16)value);
                        first_byte = r_u8(auxiliary);
                        second_byte = r_u8(auxiliary + 1u);
                        w_u16(angles + 2u, (uint16)((first_byte << 8) + second_byte));
                        first_byte = r_u8(auxiliary + 2u);
                        second_byte = r_u8(auxiliary + 3u);
                        auxiliary += 6u;
                        w_u16(angles + 4u, (uint16)((first_byte << 8) + second_byte));
                    }
                    if (tag == 1u)
                    {
                        matrix.words[5] = (uint32)(sint32)(sint8)r_u8(cursor);
                        first_byte = r_u8(auxiliary - 1u);
                        cursor += 3u;
                        matrix.words[6] = (uint32)(sint32)(sint8)(0u - first_byte);
                        matrix.words[7] = (uint32)(sint32)(sint8)r_u8(auxiliary);
                        auxiliary += 3u;
                    }
                    else
                    {
                        old_transform = r_u32(node + 32u);
                        if (!index)
                        {
                            auxiliary += 3u;
                            cursor += 3u;
                        }
                        matrix.words[5] = r_u32(old_transform + 20u);
                        matrix.words[6] = r_u32(old_transform + 24u);
                        matrix.words[7] = r_u32(old_transform + 28u);
                    }
                    if (publish)
                    {
                        sf_animation_rotation_native(angles, matrix.halves);
                        matrix.halves[9] = 0;
                        sf_d0f08_publish(node, matrix.words);
                    }
                }
            }
            parameters += 8u;
            index += 1u;
            nodes += 4u;
            value = r_u32(definition + 4u);
            selected >>= 1;
        } while ((sint32)index < (sint32)value);
    }
    w_u32(sequence + 16u, cursor);
    if (blending || r_u8(cursor + 1u) != 252u)
        return 252;
    if (!(r_u32(sequence + 8u) & 0x10000000u))
        return sub_800CB994(owner, r_s16(sequence + 4));
    value = r_u32(sequence + 44u) - 1u;
    w_u32(sequence + 44u, value);
    if (!value)
        return sub_800CB994(owner, r_s16(sequence + 4));
    value = r_u32(sequence + 32u) & 0x10000000u;
    if (!value)
        return 0;
    callback = r_u32(sequence + 28u);
    if (!callback)
        return 0;
    return (sint32)sf_draft_call(callback, 3u, (const uint32[]){owner, 0x10000000u, r_u32(sequence + 36u)});
}

// FUNCTION_MARKER 0x800734E4u 0x800734e4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800734E4(sint32 actor_address, sint32 other_address, uint32 properties, sint32 list_address, sint32 count, uint32 hysteresis)
{
    uint32 actor = (uint32)actor_address, other = (uint32)other_address;
    uint32 contacts = (uint32)list_address;
    uint32 relative[4], velocity[4], first[4], second[4], residual[4], axis[3];
    uint32 projected[3], request[4], response[3], accumulated[3];
    uint32 state, slot, descriptor, component, coefficient_offset, factor, coefficient, value;
    uint32 previous_mode, mode, sum;
    sint32 index, threshold, normal_y, length, request_length, magnitude;
    FUNCTION_MARKER(0x800734E4, "SCUS_942.40");
    previous_mode = r_u8(hysteresis);
    w_u8(hysteresis, 0);
    state = r_u32(r_u32(actor + 12) + 416);
    if (!count)
        return 1;
    velocity[3] = 0; /* sf-contact-response-private-fourths repair */
    sf_paired_motion_native(actor, other, relative, velocity);
    second[3] = 0; /* sf-contact-response-private-fourths repair */
    sf_actor_axis_offsets_native(actor, properties, first, second);
    if (r_u32(state + 44))
    {
        relative[1] += first[1];
        velocity[1] += second[1];
    }
    else
    {
        for (component = 0; component < 3; ++component)
            relative[component] += first[component];
        for (component = 0; component < 3; ++component)
            velocity[component] += second[component];
    }
    sf_contact_projection_native(velocity, residual, axis, &length, contacts, &count);
    for (component = 0; component < 3; ++component)
        projected[component] = velocity[component] - residual[component];
    if (!count)
        return 1;
    if (r_u32(state + 44) && count != 3)
    {
        first[1] = 0;
        second[1] = 0;
        sf_contact_vector_projection_native(first, contacts, count, axis, first, NULL);
        sf_contact_vector_projection_native(second, contacts, count, axis, second, NULL);
        for (component = 0; component < 3; ++component)
            relative[component] += first[component];
        for (component = 0; component < 3; ++component)
            velocity[component] += second[component];
    }
    response[0] = 0;
    response[1] = 0;
    response[2] = 0;
    request[3] = 0; /* sf-contact-response-private-fourths repair */
    sf_contact_vector_projection_native(relative, contacts, count, axis, request, &request_length);
    slot = contacts;
    for (index = 0; index < count; ++index)
    {
        descriptor = r_u32(slot);
        for (component = 0; component < 4; ++component)
            w_u32(descriptor + 88 + 4 * component, request[component]);
        slot += 4;
    }
    mode = request_length >= (previous_mode ? 6529 : 13089);
    accumulated[0] = 0;
    accumulated[1] = 0;
    accumulated[2] = 0;
    sum = 0;
    slot = contacts;
    for (index = 0; index < count; ++index)
    {
        descriptor = r_u32(slot);
        threshold = r_s32(properties + 36);
        normal_y = r_s32(descriptor + 72);
        if (normal_y < threshold || r_s32(properties + 40) < normal_y)
        {
            descriptor = r_u32(slot);
            coefficient_offset = mode ? 48 : 44;
        }
        else
            coefficient_offset = mode ? 56 : 52;
        factor = r_u32(descriptor + (mode ? 128 : 124));
        coefficient = r_u32(properties + coefficient_offset);
        if (factor == 4096)
            w_u32(descriptor + 132, coefficient);
        else if (coefficient == 4096)
            w_u32(descriptor + 132, factor);
        else
        {
            value = sub_800C6D4C((sint32)factor, (sint32)coefficient);
            descriptor = r_u32(slot);
            w_u32(descriptor + 132, value);
        }
        sf_contact_magnitude_native(r_u32(slot), &magnitude);
        if (mode)
        {
            sf_contact_resistance_native(r_u32(slot) + 88, magnitude, response);
            for (component = 0; component < 3; ++component)
                accumulated[component] += response[component];
        }
        else
            sum += (uint32)magnitude;
        slot += 4;
    }
    if (mode)
        for (component = 0; component < 3; ++component)
            response[component] = accumulated[component] - projected[component];
    else if (length >= (sint32)sum)
    {
        mode = 1;
        response[0] = 0 - projected[0];
        response[2] = 0 - projected[2];
        response[1] = 0 - projected[1];
    }
    else
    {
        response[0] = 0 - velocity[0];
        response[2] = 0 - velocity[2];
        response[1] = 0 - velocity[1];
    }
    if (!r_u32(state + 16))
        sf_contact_separation_native(properties, contacts, count, response);
    sf_motion_accumulate_native(actor, response);
    if (other)
    {
        response[0] = 0 - response[0];
        response[2] = 0 - response[2];
        response[1] = 0 - response[1];
        sf_motion_accumulate_native(other, response);
    }
    w_u8(hysteresis, (uint8)mode);
    return 1;
}

static uint32 sf_dialog_animation_point(uint32 x, uint32 y)
{
    return (x & 0xFFFF) | (y << 16);
}

sint32 sub_80044008(uint8 active)
{
    uint32 phase, window, text, index, packet, five, point, negative_y, next_y;
    uint32 left, right, outer_x, inner_x, negative_x, negative_inner_x;
    uint32 negative_inner_y, upper, lower, edge_upper;
    sint32 span, width, height, edge, cap, outer_y, inner_y;
    FUNCTION_MARKER(0x80044008, "SCUS_942.40");
    if (r_s32(0x8010C378) < 0 && r_u32(0x8011C138))
        return r_u32(0x80115F3C) == 5;
    if (!(uint8)sub_80040B50(active, 0x8010C378))
        return 0;
    phase = r_u32(0x8010C378);
    if (active)
    {
        if ((sint32)phase >= 9 && r_u8(0x80115F16) == 255)
        {
            window = (uint8)sub_80084998(-132, 36, 100, 100);
            w_u8(0x80115F16, (uint8)window);
            sub_80084D70((uint8)window, 1);
            window = r_u8(0x80115F16);
            sub_80084DD0((uint8)window, 127, 82, 39);
            window = r_u8(0x80115F16);
            sub_80084CC0((uint8)window, 1);
            window = r_u8(0x80115F16);
            text = r_u32(0x8010DEB0);
            sub_8008582C((uint8)window, text, 45, 0);
            window = r_u8(0x80115F16);
            text = r_u32(0x8010DEB4);
            sub_8008582C((uint8)window, text, 45, 0);
            window = r_u8(0x80115F16);
            text = r_u32(0x8010DEB8);
            sub_8008582C((uint8)window, text, 30, 0);
        }
    }
    else if (r_u8(0x80115F16) != 255)
    {
        sub_8006BC98(2, 36, 0, 0);
        window = r_u8(0x80115F16);
        sub_80084C30((uint8)window);
        w_u8(0x80115F16, 255);
    }
    if (!phase && active)
    {
        sub_800CFC9C(r_u32(r_u32(0x80115D84)), 1);
        sub_8003CA74(0x1E5080, 0x4DAEFF, 0x20D0D0);
        sub_8006BC98(2, 35, 0, 0);
        for (index = 0; index < 28; ++index)
        {
            packet = 0x8011C138 + 24 * index;
            sub_800C8148(packet, 0x4DAEFF, 0, 0);
            sub_800C7BB0(r_s32(0x80116998), packet);
        }
        w_u32(0x8011C148, 0x00780000);
        w_u32(0x8011C160, 0xFF880000);
        w_u32(0x8011C1D8, 192);
        w_u32(0x8011C1F0, 0xFF40);
    }
    else if ((sint32)phase < 0 && !active)
    {
        sub_800CFD84(r_u32(r_u32(0x80115D84)));
        sub_8003CA74(0x503028, 0xE77E6B, 0xD0D0D0);
        for (index = 0; index < 28; ++index)
            sub_800C7BF8(r_s32(0x80116998), 0x8011C138 + 24 * index);
    }
    five = 5 * phase;
    span = (sint32)(120 - 2 * five);
    if (span < 26)
        span = 26;
    point = (uint32)span << 16;
    negative_y = (0 - (uint32)span) << 16;
    next_y = ((uint32)span + 8) << 16;
    w_u32(0x8011C14C, point);
    w_u32(0x8011C17C, point | 42);
    w_u32(0x8011C164, negative_y);
    w_u32(0x8011C194, negative_y | 42);
    w_u32(0x8011C190, negative_y | 0xFFD6);
    w_u32(0x8011C1AC, next_y | 0xFFD6);
    w_u32(0x8011C1C0, next_y | 0xFFD6);
    w_u32(0x8011C1C4, next_y | 0xFFE0);
    w_u32(0x8011C178, point | 0xFFD6);
    w_u32(0x8011C1A8, point | 0xFFD6);
    span = (sint32)(192 - (phase << 4));
    if (span < 36)
        span = 36;
    right = (uint16)span;
    left = (0 - right) & 0xFFFF;
    w_u32(0x8011C208, right | 0x000A0000);
    w_u32(0x8011C1DC, right);
    w_u32(0x8011C1F4, left);
    w_u32(0x8011C20C, right | 0xFFF60000);
    w_u32(0x8011C220, left | 0x000A0000);
    w_u32(0x8011C224, left | 0xFFF60000);
    width = (sint32)(58 * phase) / 12 - 29;
    if (width < 0)
        width = 0;
    height = (sint32)(8 * five) / 12 - 20;
    if (height < 0)
        height = 0;
    edge = height - 7;
    if (width || height)
    {
        left = (0 - (uint32)width) & 0xFFFF;
        right = (uint32)width & 0xFFFF;
        upper = (0 - (uint32)height) << 16;
        lower = (uint32)height << 16;
        edge_upper = (0 - (uint32)edge) << 16;
        point = (uint32)edge << 16;
        w_u32(0x8011C238, left | edge_upper);
        w_u32(0x8011C250, left | upper);
        w_u32(0x8011C23C, left | upper);
        w_u32(0x8011C268, right | upper);
        w_u32(0x8011C254, right | upper);
        w_u32(0x8011C280, right | lower);
        w_u32(0x8011C26C, right | lower);
        w_u32(0x8011C298, left | lower);
        w_u32(0x8011C284, left | lower);
        w_u32(0x8011C29C, left | point);
        w_u32(0x8011C2B0, right | edge_upper);
        w_u32(0x8011C2C8, right | upper);
        w_u32(0x8011C2B4, right | upper);
        w_u32(0x8011C2E0, left | upper);
        w_u32(0x8011C2CC, left | upper);
        w_u32(0x8011C2F8, left | lower);
        w_u32(0x8011C2E4, left | lower);
        w_u32(0x8011C310, right | lower);
        w_u32(0x8011C2FC, right | lower);
        w_u32(0x8011C314, right | point);
    }
    else
        for (index = 0; index < 10; ++index)
        {
            w_u32(0x8011C314 - 24 * index, 0x04000400);
            w_u32(0x8011C310 - 24 * index, 0x04000400);
        }
    outer_x = 11 * phase;
    cap = (sint32)(32 * phase) / 12;
    if (cap >= 17)
        cap = 16;
    inner_x = outer_x - (uint32)cap;
    if ((sint32)inner_x < 0)
        inner_x = 0;
    outer_y = (sint32)(41 * phase) / 12;
    cap = (sint32)(16 * phase) / 12;
    if (cap >= 9)
        cap = 8;
    inner_y = (sint32)((uint32)outer_y - (uint32)cap);
    if (inner_y < 0)
        inner_y = 0;
    negative_x = 0 - outer_x;
    negative_inner_x = 0 - inner_x;
    negative_y = 0 - (uint32)outer_y;
    negative_inner_y = 0 - (uint32)inner_y;
    point = sf_dialog_animation_point(negative_x, negative_y);
    w_u32(0x8011C340, point);
    w_u32(0x8011C328, point);
    w_u32(0x8011C32C, sf_dialog_animation_point(negative_x, negative_inner_y));
    w_u32(0x8011C344, sf_dialog_animation_point(negative_inner_x, negative_y));
    w_u32(0x8011C35C, sf_dialog_animation_point(outer_x, negative_inner_y));
    w_u32(0x8011C374, sf_dialog_animation_point(inner_x, negative_y));
    point = sf_dialog_animation_point(outer_x, negative_y);
    w_u32(0x8011C370, point);
    w_u32(0x8011C358, point);
    point = sf_dialog_animation_point(outer_x, (uint32)outer_y);
    w_u32(0x8011C3A0, point);
    w_u32(0x8011C388, point);
    w_u32(0x8011C38C, sf_dialog_animation_point(outer_x, (uint32)inner_y));
    w_u32(0x8011C3A4, sf_dialog_animation_point(inner_x, (uint32)outer_y));
    point = sf_dialog_animation_point(negative_x, (uint32)outer_y);
    w_u32(0x8011C3D0, point);
    w_u32(0x8011C3B8, point);
    w_u32(0x8011C3BC, sf_dialog_animation_point(negative_x, (uint32)inner_y));
    w_u32(0x8011C3D4, sf_dialog_animation_point(negative_inner_x, (uint32)outer_y));
    return 1;
}

// FUNCTION_MARKER 0x80062220u 0x80062220
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static void sf_target_position_80062220(uint32 target, sint32 identity, uint32 position[4])
{
    uint32 transform, x, y, z;
    if ((uint32)identity == r_u32(0x80116AB0u) && r_u32(0x8012F144u))
    {
        position[0] = r_u32(0x8012F138u);
        position[1] = r_u32(0x8012F13Cu);
        position[2] = r_u32(0x8012F140u);
        return;
    }
    if ((uint32)r_u8(target + 34u) - 1u < 2u)
    {
        transform = r_u32(r_u32(r_u32(target + 8u) + 24u));
        x = r_u32(transform + 20u);
        transform = r_u32(r_u32(r_u32(target + 8u) + 24u));
        y = r_u32(transform + 24u);
        transform = r_u32(r_u32(r_u32(target + 8u) + 24u));
        z = r_u32(transform + 28u);
        y = 0u - y - 8u;
    }
    else
    {
        transform = r_u32(r_u32(target + 8u) + 12u);
        x = r_u32(transform + 20u);
        transform = r_u32(r_u32(target + 8u) + 12u);
        y = r_u32(transform + 24u);
        transform = r_u32(r_u32(target + 8u) + 12u);
        z = r_u32(transform + 28u);
        y = 0u - y;
    }
    position[0] = x;
    position[1] = y;
    position[2] = z;
}

sint32 sub_80062220(sint32 a1)
{
    uint32 actor = (uint32)a1, metadata, tracking, flags, row, selector, state, target_actor, target_state;
    uint32 result, position[4], frame, previous_frame;
    sint32 target, identity, selected;
    FUNCTION_MARKER(0x80062220u, "SCUS_942.40");
    metadata = r_u32(actor + 16u);
    tracking = r_u32(actor + 20u);
    result = r_u32(metadata) & 0x100u;
    target = r_s16(tracking);
    if (!result || !metadata)
        return (sint32)result;
    flags = r_u32(r_u32(actor + 28u) + 32u);
    if (!(flags & 0x10u))
    {
        if (r_s16(tracking + 88u) <= 0 && !(flags & 0x10000000u))
        {
            frame = r_u32(0x80116A88u);
            previous_frame = r_u32(tracking + 164u);
            if (frame - previous_frame >= 40u)
                goto stop_tracking;
        }
        identity = r_s16(actor + 2u);
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        selector = 32u * r_u8(row + 36u);
        if (!selector)
        {
            flags = r_u32(row + 36u) & 0x3000u;
            selector = flags == 0x1000u ? 608u : flags == 0x2000u ? 640u : 0u;
        }
        if (((r_u32(0x8010C390u + selector) >> 3) & 7u) == 2u && !(r_u32(r_u32(actor + 28u) + 32u) & 0x2000u))
            goto stop_tracking;
    }
    selected = r_s16(0x8011679Cu);
    identity = r_s16(actor + 2u);
    if (selected == identity)
    {
        result = r_u32(r_u32(actor + 16u)) & 0x400u;
        if (result)
            return (sint32)result;
        if ((uint32)identity == r_u32(0x80116AB0u))
        {
            result = r_u32(0x80115FB8u);
            if (!result)
                return 0;
        }
        else
        {
            row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
            if (!r_u8(row + 36u))
            {
                flags = r_u32(row + 36u) & 0x3000u;
                if (flags != 0x1000u && flags != 0x2000u)
                    return 0x2000;
            }
        }
        if (r_u32(r_u32(actor + 28u) + 32u) & 0x10u)
        {
            selected = (sint32)sub_80056D40(r_s16(0x8011679Cu), 0);
            if (selected >= 0)
            {
                target = selected;
                w_u16(r_u32(actor + 20u), (uint16)selected);
            }
        }
        result = 4u * (uint32)target;
        if (target < 0)
            return (sint32)result;
        target_actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)target + 52u);
        result = r_u32(target_actor + 8u);
        if (!result)
            return 0;
        target_state = r_u32(target_actor + 28u);
        if (target_state)
        {
            result = r_u32(target_state + 32u) & 0x200u;
            if (!result)
                return 0;
        }
        sf_target_position_80062220(target_actor, target, position);
        /* sf-tracking-target-private-fourth-word repair */
        position[3] = 0u;
        return sf_aim_position_native(actor, position, 1, 0);
    }
    state = r_u32(actor + 28u);
    if (r_u8(state + 72u) != 2u || target < 0)
        return 2;
    if ((uint32)identity == r_u32(0x80116AB0u))
    {
        result = r_u32(0x80115FB8u);
        if (!result)
            return 0;
    }
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        if (!r_u8(row + 36u))
        {
            flags = r_u32(row + 36u) & 0x3000u;
            if (flags != 0x1000u && flags != 0x2000u)
                return (sint32)(4u * (uint32)target);
        }
    }
    target_actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)target + 52u);
    result = r_u32(target_actor + 8u);
    if (!result)
        return 0;
    target_state = r_u32(target_actor + 28u);
    if (target_state)
    {
        result = r_u32(target_state + 32u) & 0x200u;
        if (!result)
            return 0;
    }
    sf_target_position_80062220(target_actor, target, position);
    if (!(r_u32(r_u32(actor + 20u) + 4u) & 2u) && (uint32)target == r_u32(0x80116AB0u))
        return sub_8007E848(a1, r_u32(actor + 28u) + 16u, 1u, 1u);
    /* sf-tracking-target-private-fourth-word repair */
    position[3] = 0u;
    return sf_aim_position_native(actor, position, 1, 1);

stop_tracking:
    flags = r_u32(r_u32(actor + 28u) + 32u);
    result = flags & 1u;
    if (flags & 0x20000000u)
        return (sint32)result;
    if (result)
    {
        selected = r_s16(r_u32(actor + 20u));
        if (selected >= 0)
            return selected;
    }
    return sub_80028F3C(r_s16(actor + 2u), 45);
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage1(uint32 memory1, uint32 memory2, uint32 memory3, uint32 memory4, uint32 memory5, uint32 memory6, sint32 *output7, uint32 memory8, sint32 *output9, uint32 memory10, sint32 *output11, uint32 memory12);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage2(uint32 memory1, uint32 memory2, uint32 memory3, uint32 memory4, uint32 memory5, uint32 memory6);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage3(sint32 *output1, uint32 memory2, sint32 *output3, uint32 memory4, sint32 *output5, uint32 memory6, uint32 memory7, uint32 memory8, uint32 memory9, uint32 memory10);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage4(sint32 *output1, uint32 memory2, sint32 *output3, uint32 memory4);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage5(sint32 *output1, sint32 *output2, sint32 *output3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage6(sint32 *output1, sint32 *output2, sint32 *output3, sint32 *output4, sint32 *output5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage7(sint32 input1, sint32 input2, sint32 input3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage8(sint32 input1, sint32 input2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage9(sint32 input1, sint32 input2, sint32 input3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage10(uint32 memory1, uint32 memory2, sint32 *output3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage11(sint32 *output1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage12(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage13(sint32 input1, sint32 input2, sint32 input3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage14(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage15(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage16(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage17(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage18(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage19(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage20(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage21(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage22(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage23(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage24(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077278_stage25(uint32 memory1, uint32 memory2, uint32 memory3);

// FUNCTION_MARKER 0x80077278u 0x80077278
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint32 sf_box_geometry_word(const uint8 geometry[72], uint32 offset)
{
    if ((offset - 4u) & 4u)
    {
        sint16 z;
        memcpy(&z, geometry + offset, sizeof(z));
        return (uint32)(sint32)z;
    }
    else
    {
        uint32 xy;
        memcpy(&xy, geometry + offset, sizeof(xy));
        return xy;
    }
}

static sint32 sf_box_projection_values(uint32 geometry, sint32 threshold, uint32 output, uint32 segment, const uint8 *native_geometry, uint32 *native_output, uint32 native_matrix, uint8 explicit_matrix, const uint32 *native_segment)
{
    static const uint8 triangles[12][3] = {{5u, 1u, 0u}, {7u, 3u, 1u}, {7u, 5u, 4u}, {4u, 0u, 2u}, {6u, 2u, 3u}, {3u, 2u, 0u}, {0u, 4u, 5u}, {1u, 5u, 7u}, {4u, 6u, 7u}, {2u, 6u, 4u}, {3u, 7u, 6u}, {0u, 1u, 3u}};
    uint32 projected_depth[3];
    uint32 saved_control[8];
    uint32 alternate[8];
    uint32 matrix;
    uint32 slot;
    uint32 address;
    uint32 offset;
    uint32 value;
    uint32 difference;
    uint32 result_depth;
    uint32 visible = 0u;
    uint32 selected = 0u;
    uint32 index;
    uint32 face;
    sint32 first_x;
    sint32 next_x;
    sint32 same_side;
    uint16 tag;
    w_u32(0x1F80000Cu, (uint32)threshold);
    if (!native_output)
        w_u32(0x80077270u, output);
    if (!native_segment)
        w_u32(0x80077274u, segment);
    for (index = 0u; index < 6u; ++index)
        sf_gte_write_data(index, (native_geometry ? sf_box_geometry_word(native_geometry, 4u + index * 4u) : r_u32(geometry + 4u + index * 4u)));
    sf_gte_execute(0x280030u);
    projected_depth[0] = sf_gte_read_data(17u);
    w_u32(0x1F800010u, sf_gte_read_data(12u));
    projected_depth[1] = sf_gte_read_data(18u);
    w_u32(0x1F800018u, sf_gte_read_data(13u));
    projected_depth[2] = sf_gte_read_data(19u);
    w_u32(0x1F800020u, sf_gte_read_data(14u));
    if (native_geometry)
        memcpy(&tag, native_geometry + 2u, sizeof(tag));
    else
        tag = r_u16(geometry + 2u);
    if (threshold >= 0 && tag == 0xFFFFu && !projected_depth[0])
        return 0;
    for (index = 0u; index < 6u; ++index)
        sf_gte_write_data(index, (native_geometry ? sf_box_geometry_word(native_geometry, 28u + index * 4u) : r_u32(geometry + 28u + index * 4u)));
    sf_gte_execute(0x280030u);
    for (index = 0u; index < 3u; ++index)
    {
        w_u32(0x1F800014u + index * 8u, projected_depth[index]);
        if (projected_depth[index])
            ++visible;
    }
    projected_depth[0] = sf_gte_read_data(17u);
    w_u32(0x1F800028u, sf_gte_read_data(12u));
    projected_depth[1] = sf_gte_read_data(18u);
    w_u32(0x1F800030u, sf_gte_read_data(13u));
    projected_depth[2] = sf_gte_read_data(19u);
    w_u32(0x1F800038u, sf_gte_read_data(14u));
    for (index = 0u; index < 4u; ++index)
        sf_gte_write_data(index, (native_geometry ? sf_box_geometry_word(native_geometry, 52u + index * 4u) : r_u32(geometry + 52u + index * 4u)));
    sf_gte_execute(0x280030u);
    for (index = 0u; index < 3u; ++index)
    {
        w_u32(0x1F80002Cu + index * 8u, projected_depth[index]);
        if (projected_depth[index])
            ++visible;
    }
    if (!visible)
        return 0;
    result_depth = projected_depth[2];
    projected_depth[0] = sf_gte_read_data(17u);
    w_u32(0x1F800040u, sf_gte_read_data(12u));
    projected_depth[1] = sf_gte_read_data(18u);
    w_u32(0x1F800048u, sf_gte_read_data(13u));
    for (index = 0u; index < 2u; ++index)
    {
        w_u32(0x1F800044u + index * 8u, projected_depth[index]);
        if (projected_depth[index])
            ++visible;
    }
    if (threshold >= 0 && visible < 3u)
        return 0;
    if (visible != 8u)
    {
        saved_control[5] = xport_gte_read_control(5u);
        saved_control[6] = xport_gte_read_control(6u);
        saved_control[7] = xport_gte_read_control(7u);
        for (index = 0u; index < 5u; ++index)
            saved_control[index] = xport_gte_read_control(index);
        matrix = r_u32(0x80116A34u);
        alternate[0] = r_u32(matrix);
        alternate[1] = r_u32(matrix + 4u);
        alternate[2] = r_u32(matrix + 8u);
        for (index = 0u; index < 3u; ++index)
            xport_gte_write_control(index, alternate[index]);
        alternate[3] = r_u32(matrix + 12u);
        alternate[4] = r_u32(matrix + 16u);
        xport_gte_write_control(3u, alternate[3]);
        xport_gte_write_control(4u, alternate[4]);
        alternate[5] = r_u32(matrix + 20u);
        alternate[6] = r_u32(matrix + 24u);
        alternate[7] = r_u32(matrix + 28u);
        for (index = 5u; index < 8u; ++index)
            xport_gte_write_control(index, alternate[index]);
        result_depth = alternate[7];
        for (index = 0u; index < 8u; ++index)
        {
            slot = 0x1F800010u + index * 8u;
            if (!r_u32(slot + 4u))
            {
                offset = index * 8u;
                address = geometry + offset;
                if (~(geometry ^ offset) & (geometry ^ address) & 0x80000000u)
                    sf_native_arithmetic_exception(0x80077278u, 0x800774A0u);
                sf_gte_write_data(0u, (native_geometry ? sf_box_geometry_word(native_geometry, offset + 4u) : r_u32(address + 4u)));
                sf_gte_write_data(1u, (native_geometry ? sf_box_geometry_word(native_geometry, offset + 8u) : r_u32(address + 8u)));
                sf_gte_execute(0x180001u);
                if (sf_gte_read_data(19u))
                    w_u32(slot, sf_gte_read_data(14u) ^ 0xFFFFu);
            }
        }
        for (index = 0u; index < 8u; ++index)
            xport_gte_write_control(index, saved_control[index]);
    }
    first_x = r_s16(0x1F800010u);
    if (first_x)
    {
        same_side = 1;
        for (index = 1u; index < 8u; ++index)
        {
            next_x = r_s16(0x1F800010u + index * 8u);
            if (!next_x || (next_x ^ first_x) < 0)
            {
                same_side = 0;
                break;
            }
        }
        if (same_side)
            return 0;
    }
    value = r_u32(0x1F800010u);
    if (value >> 16)
    {
        same_side = 1;
        for (index = 1u; index < 8u; ++index)
        {
            difference = r_u32(0x1F800010u + index * 8u);
            if (!(difference >> 16) || ((difference ^ value) & 0x80000000u))
            {
                same_side = 0;
                break;
            }
        }
        if (same_side)
            return 0;
    }
    for (index = 0u; index < 8u; ++index)
    {
        value = r_u32(0x1F800014u + index * 8u);
        difference = value - (uint32)threshold;
        if ((value ^ (uint32)threshold) & (value ^ difference) & 0x80000000u)
            sf_native_arithmetic_exception(0x80077278u, 0x800775B4u);
        if ((sint32)difference <= 0)
        {
            result_depth = value;
            ++selected;
        }
    }
    if (native_output)
    {
        native_output[1] = result_depth;
        native_output[0] = selected >= 3u;
    }
    else
    {
        w_u32(output + 4u, result_depth);
        w_u32(output, selected >= 3u);
    }
    for (face = 0u; face < 12u; ++face)
    {
        w_u32(0x800770F4u, face);
        sf_gte_write_data(12u, r_u32(0x1F800010u + 8u * triangles[face][0]));
        sf_gte_write_data(13u, r_u32(0x1F800010u + 8u * triangles[face][1]));
        sf_gte_write_data(14u, r_u32(0x1F800010u + 8u * triangles[face][2]));
        if (native_output ? sf_projected_triangle_native(native_geometry, native_output, triangles[face][0], triangles[face][1], triangles[face][2], native_matrix, explicit_matrix) : native_segment ? sf_projected_triangle_ray_native(output, geometry, triangles[face][0], triangles[face][1], triangles[face][2], native_segment) : sub_800770F8(output, geometry, triangles[face][0], triangles[face][1], triangles[face][2]))
            return 1;
    }
    return 0;
}

sint32 sub_80077278(uint32 geometry, sint32 threshold, uint32 output, uint32 segment)
{
    FUNCTION_MARKER(0x80077278u, "SCUS_942.40");
    return sf_box_projection_values(geometry, threshold, output, segment, NULL, NULL, 0, 0, NULL);
}

sint32 sf_box_projection_native(const uint8 geometry[72], sint32 threshold, uint32 output[20], uint32 segment)
{
    return sf_box_projection_values(0, threshold, 0, segment, geometry, output, 0, 0, NULL);
}

sint32 sf_box_projection_matrix_native(const uint8 geometry[72], sint32 threshold, uint32 output[20], uint32 segment, uint32 matrix)
{
    return sf_box_projection_values(0, threshold, 0, segment, geometry, output, matrix, 1, NULL);
}

sint32 sf_box_projection_segment_native(uint32 geometry, sint32 threshold, uint32 output, const uint32 segment[8])
{
    return sf_box_projection_values(geometry, threshold, output, 0, NULL, NULL, 0, 0, segment);
}

// FUNCTION_MARKER 0x80095464u 0x80095464
static uint32 sf_collision_project_shift12(uint32 value)
{
    if ((sint32)value < 0)
        return 0 - (uint32)((sint32)(0 - value) >> 12);
    return (sint32)value >> 12;
}

static sint32 sf_collision_polygon_point_values(uint32 point, uint32 polygon, sint32 radius, const uint32 *native_point)
{
    uint32 normal, point_offset, first_offset, second_offset, index;
    uint32 first_vertex, second_vertex, projected[2], vertices[6][2];
    sint32 normal_x, normal_y, normal_z, largest, count, first, second;
    uint8 reverse;
    normal = r_u32(polygon + 8);
    normal_x = r_s16(normal);
    if (normal_x < 0)
        normal_x = -normal_x;
    normal_y = r_s16(normal + 2);
    normal_z = r_s16(normal + 4);
    if (normal_y < 0)
        normal_y = -normal_y;
    if (normal_z < 0)
        normal_z = -normal_z;
    largest = normal_x;
    if (normal_y > largest)
        largest = normal_y;
    if (normal_z > largest)
        largest = normal_z;
    count = r_s32(polygon);
    if (count > 6)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80095464: polygon exceeds six projected vertices\n"));
        abort();
    }
    normal = r_u32(polygon + 8);
    if (largest == normal_x)
    {
        reverse = r_s16(normal) >= 0;
        point_offset = 4;
        first_offset = 2;
        second_offset = 4;
    }
    else if (largest == normal_y)
    {
        reverse = r_s16(normal + 2) < 0;
        point_offset = 0;
        first_offset = 0;
        second_offset = 4;
    }
    else
    {
        reverse = r_s16(normal + 4) >= 0;
        point_offset = 0;
        first_offset = 0;
        second_offset = 2;
    }
    projected[0] = sf_collision_project_shift12((native_point ? native_point[point_offset / 4] : r_u32(point + point_offset)));
    if (reverse)
        projected[0] = 0 - projected[0];
    projected[1] = sf_collision_project_shift12((native_point ? native_point[second_offset / 2] : r_u32(point + 2 * second_offset)));
    vertices[0][0] = 0;
    vertices[0][1] = 0;
    for (index = 1; (sint32)index < r_s32(polygon); ++index)
    {
        if (index >= 6)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80095464: projected vertex destination is out of bounds\n"));
            abort();
        }
        if (reverse)
        {
            first_vertex = r_u32(polygon + 20);
            second_vertex = r_u32(polygon + 20 + 4 * index);
        }
        else
        {
            first_vertex = r_u32(polygon + 20 + 4 * index);
            second_vertex = r_u32(polygon + 20);
        }
        first = r_s16(first_vertex + first_offset);
        second = r_s16(second_vertex + first_offset);
        vertices[index][0] = (uint32)first - (uint32)second;
        first_vertex = r_u32(polygon + 20 + 4 * index);
        second_vertex = r_u32(polygon + 20);
        first = r_s16(first_vertex + second_offset);
        second = r_s16(second_vertex + second_offset);
        vertices[index][1] = (uint32)first - (uint32)second;
    }
    return (uint8)sf_collision_polygon_2d_native(projected, count, vertices, radius);
}

sint32 sub_80095464(uint32 point, uint32 polygon, sint32 radius)
{
    FUNCTION_MARKER(0x80095464, "SCUS_942.40");
    return sf_collision_polygon_point_values(point, polygon, radius, NULL);
}

sint32 sf_collision_polygon_point_native(const uint32 point[3], uint32 polygon, sint32 radius)
{
    return sf_collision_polygon_point_values(0, polygon, radius, point);
}
