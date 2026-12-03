#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

void sf_draft_missing_gte_800CDE88_1(sint32 input1, sint32 input2, sint32 input3);
void sf_draft_missing_gte_800CDE88_2(sint32 input1, sint32 input2, sint32 input3);
void sf_draft_missing_gte_800CDE88_3(sint32 input1, sint32 input2, sint32 input3);
void sf_draft_missing_gte_800CDE88_4(sint32 input1, sint32 input2, sint32 input3);
void sf_draft_missing_gte_800CDE88_5(sint32 input1, sint32 input2, sint32 input3);

/* TODO Resolve external dependency signatures */

static uint32 sf_collision_flag_word(uint32 address, uint32 bit)
{
    uint32 shift = 8 * (address & 3) + bit;
    return r_u32((address & ~3u) + 4 * (shift >> 5)) & (1u << (shift & 31));
}

static uint32 sf_collision_motion_shift12(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - (uint32)((sint32)(0u - value) >> 12);
    return (uint32)((sint32)value >> 12);
}

static uint8 sf_collision_node_overlap(uint32 node, const uint32 lower[3], const uint32 upper[3])
{
    uint32 vertices[4];
    sint32 count, first_y, plane, index;
    vertices[0] = r_u32(node + 28);
    vertices[1] = r_u32(node + 32);
    count = r_s32(node + 8);
    vertices[2] = r_u32(node + 36);
    if (count != 3 && count != 4)
        return 0;
    first_y = r_s16(vertices[0] + 2);
    if (count == 4)
        vertices[3] = r_u32(node + 40);
    for (plane = 0; plane < 6; ++plane)
    {
        sint32 axis = plane < 2 ? 1 : (plane < 4 ? 0 : 2);
        sint32 bound = (sint32)((plane & 1) ? upper[axis] : lower[axis]);
        for (index = 0; index < count; ++index)
        {
            sint32 coordinate = plane == 0 && index == 0 ? first_y : r_s16(vertices[index] + 2 * axis);
            if ((plane & 1) ? coordinate <= bound : coordinate >= bound)
                break;
        }
        if (index == count)
            return 0;
    }
    return 1;
}

sint32 sub_80096A90(uint32 actor, uint32 state, sint32 maximum, uint32 contacts, uint32 output_count)
{
    uint32 metadata, list, node, position[3], lower_center[3], upper_center[3];
    uint32 velocity[3], lower[3], upper[3], largest[3], smallest[3];
    uint32 radius, product, lower_y, upper_y, height, absolute;
    sint32 step, upper_limit, lower_limit, cutoff, previous_owner = -1;
    uint8 special, collect, ground = 0, steep = 0, wall = 0;
    sint32 axis, pass;
    FUNCTION_MARKER(0x80096A90u, "SCUS_942.40");

    metadata = r_u32(actor + 16);
    special = r_u8(metadata + 8) == 9;
    if (!special)
        special = (r_u32(metadata) & 0x400) != 0;
    for (axis = 0; axis < 3; ++axis)
        largest[axis] = r_u32(0x800135C4 + 4 * axis);
    (void)r_u32(0x800135D0);
    for (axis = 0; axis < 3; ++axis)
        smallest[axis] = r_u32(0x800135C4 + 4 * axis);
    (void)r_u32(0x800135D0);
    collect = output_count != 0 && contacts != 0;
    if (collect)
        w_u32(output_count, 0);
    list = sub_80097F98(actor);
    for (axis = 0; axis < 3; ++axis)
        position[axis] = r_u32(state + 316 + 4 * axis);
    (void)r_u32(state + 328);
    lower_y = position[1] - r_u32(state + 20);
    radius = r_u32(state + 20);
    height = r_u32(state + 24);
    upper_y = position[1] + (radius + height);
    for (axis = 0; axis < 3; ++axis)
        velocity[axis] = r_u32(state + 332 + 4 * axis);
    (void)r_u32(state + 344);
    radius = r_u32(state + 20);
    for (axis = 0; axis < 3; ++axis)
    {
        lower_center[axis] = position[axis];
        upper_center[axis] = position[axis];
    }
    lower_center[1] = lower_y + radius;
    upper_center[1] = upper_y - radius;
    product = 1228 * radius;
    absolute = (sint32)product < 0 ? 0u - product : product;
    step = (sint32)absolute < 26208 ? 26208 : (sint32)absolute;
    upper_limit = (sint32)(lower_center[1] + sf_collision_motion_shift12(((sint32)velocity[1] < 0 ? 0 : velocity[1]) + (uint32)step));
    lower_limit = (sint32)(upper_center[1] + sf_collision_motion_shift12(((sint32)velocity[1] > 0 ? 0 : velocity[1]) - (uint32)step));
    sf_swept_bounds_native(position, (sint32)radius, (sint32)lower_y, (sint32)upper_y, velocity, step, step, lower, upper);

    for (node = list; node; node = r_u32(node + 4))
    {
        uint32 polygon = node + 8;
        if (!sf_collision_flag_word(node + 26, 0) && sf_collision_node_overlap(node, lower, upper))
        {
            uint16 flags = r_u16(node + 26);
            sint32 count = r_s32(polygon);
            w_u16(node + 26, flags | 2);
            if (r_s16(r_u32(polygon + 20) + 2) <= upper_limit || r_s16(r_u32(polygon + 24) + 2) <= upper_limit || r_s16(r_u32(polygon + 28) + 2) <= upper_limit || (count == 4 && r_s16(r_u32(polygon + 32) + 2) <= upper_limit))
                w_u16(node + 26, r_u16(node + 26) | 8);
            if (r_s16(r_u32(polygon + 20) + 2) >= lower_limit || r_s16(r_u32(polygon + 24) + 2) >= lower_limit || r_s16(r_u32(polygon + 28) + 2) >= lower_limit || (count == 4 && r_s16(r_u32(polygon + 32) + 2) >= lower_limit))
                w_u16(node + 26, r_u16(node + 26) | 4);
        }
    }
    cutoff = (sint32)((uint32)upper_limit - 20);
    for (pass = 0; pass < 2; ++pass)
    {
        for (node = list; node; node = r_u32(node + 4))
        {
            uint32 polygon = node + 8, response[3], residual[3];
            sint32 count, normal_y, owner, distance;
            uint8 valid = 0;
            if (!(r_u16(node + 26) & 2))
                continue;
            count = r_s32(node + 8);
            normal_y = r_s16(node + 22);
            if (pass == 1)
            {
                if ((r_u16(node + 26) & 8) && normal_y >= -2047 && (normal_y >= 2896 || r_s16(r_u32(node + 28) + 2) >= cutoff || r_s16(r_u32(node + 32) + 2) >= cutoff || r_s16(r_u32(node + 36) + 2) >= cutoff || (count == 4 && r_s16(r_u32(node + 40) + 2) >= cutoff)))
                {
                    for (axis = 0; axis < 3; ++axis)
                        velocity[axis] = r_u32(state + 332 + 4 * axis);
                    (void)r_u32(state + 344);
                    valid = sf_contact_response_native(lower_center, (sint32)radius, velocity, polygon, maximum, (sint32)product, 26208, 19648, &distance, response, residual);
                }
            }
            else if ((r_u16(node + 26) & 4) && normal_y < 2048)
            {
                for (axis = 0; axis < 3; ++axis)
                    velocity[axis] = r_u32(state + 332 + 4 * axis);
                (void)r_u32(state + 344);
                valid = sf_contact_response_native(upper_center, (sint32)radius, velocity, polygon, maximum, (sint32)product, special ? 26208 : (sint32)(radius << 11), 19648, &distance, response, residual);
            }
            if (!valid)
                continue;
            owner = (sint32)((r_u16(node + 26) >> 4) & 1023) - 1;
            if (owner >= 0 && owner != previous_owner && sf_collision_flag_word(node + 26, 14))
            {
                uint32 row = r_u32(0x80115CCC) + 76 * (uint32)owner;
                uint32 object = r_u32(row + 52);
                if (r_u8(object + 34) != 7)
                {
                    uint8 notify = owner == 666;
                    if (!notify)
                    {
                        uint32 kind = r_u32(row);
                        uint32 definitions = r_u32(0x80116B98);
                        sint32 type = r_s16(definitions + 20 * kind);
                        notify = type != 32 && type != 55;
                    }
                    if (notify)
                    {
                        sint32 id = r_s16(actor + 2);
                        sub_80015364(26, 1, id, owner, 0, 0, 0, 0);
                    }
                }
            }
            previous_owner = owner;
            if (valid != 1)
                continue;
            if (normal_y >= 2897)
            {
                sint32 edge;
                for (edge = 0; edge < count; ++edge)
                {
                    sint32 next = edge == count - 1 ? 0 : edge + 1;
                    sint32 lengths[3], largest_length, remainder, swap;
                    for (axis = 0; axis < 3; ++axis)
                    {
                        uint32 end = r_u32(node + 28 + 4 * (uint32)next);
                        uint32 start = r_u32(node + 28 + 4 * (uint32)edge);
                        sint32 end_value = r_s16(end + 2 * axis);
                        sint32 start_value = r_s16(start + 2 * axis);
                        sint32 delta = end_value - start_value;
                        lengths[axis] = delta < 0 ? -delta : delta;
                    }
                    if (lengths[0] < lengths[1])
                    {
                        swap = lengths[0];
                        lengths[0] = lengths[1];
                        lengths[1] = swap;
                    }
                    if (lengths[0] < lengths[2])
                    {
                        swap = lengths[0];
                        lengths[0] = lengths[2];
                        lengths[2] = swap;
                    }
                    largest_length = lengths[0];
                    remainder = (lengths[1] + lengths[2]) >> 2;
                    if ((uint32)(largest_length + remainder - 1) < 10)
                        valid = 0;
                }
            }
            if (valid != 1)
                continue;
            if (owner >= 0 && owner != 666)
            {
                uint32 rows = r_u32(0x80115CCC);
                uint32 kind = r_u32(rows + 76 * (uint32)owner);
                uint32 definitions = r_u32(0x80116B98);
                if (r_s16(definitions + 20 * kind) == 55)
                {
                    uint32 properties = r_u32(actor + 16);
                    uint32 flags = r_u32(properties);
                    if ((flags & 8) || r_u8(properties + 8) == 8 || (flags & 0x400))
                        valid = 0;
                }
            }
            if (valid != 1)
                continue;
            if (!sf_collision_flag_word(node + 26, 15) && r_s32(output_count) > 0)
            {
                uint32 slot = contacts;
                sint32 index = 0;
                do
                {
                    if (distance < 20960 || r_s32(r_u32(slot) + 136) < 20960)
                    {
                        uint32 prior = r_u32(slot);
                        uint32 prior_polygon = r_u32(prior + 140);
                        if (!sf_collision_flag_word(prior_polygon + 18, 15))
                        {
                            uint32 normal = r_u32(polygon + 8);
                            uint32 component = r_u32(prior + 68);
                            sint32 coefficient = r_s16(normal);
                            uint32 dot = (uint32)sub_800C6D4C(coefficient, (sint32)component);
                            normal = r_u32(polygon + 8);
                            prior = r_u32(slot);
                            coefficient = r_s16(normal + 2);
                            component = r_u32(prior + 72);
                            dot += (uint32)sub_800C6D4C(coefficient, (sint32)component);
                            normal = r_u32(polygon + 8);
                            prior = r_u32(slot);
                            coefficient = r_s16(normal + 4);
                            component = r_u32(prior + 76);
                            dot += (uint32)sub_800C6D4C(coefficient, (sint32)component);
                            if ((sint32)dot < -4014)
                            {
                                valid = 0;
                                break;
                            }
                        }
                    }
                    ++index;
                    slot += 4;
                    if (index >= r_s32(output_count))
                        break;
                } while (1);
            }
            if (valid != 1)
                continue;
            for (axis = 0; axis < 3; ++axis)
                w_u32(state + 332 + 4 * axis, r_u32(state + 332 + 4 * axis) + response[axis]);
            for (axis = 0; axis < 3; ++axis)
                w_u32(state + 348 + 4 * axis, r_u32(state + 348 + 4 * axis) + response[axis]);
            for (axis = 0; axis < 3; ++axis)
            {
                if ((sint32)largest[axis] < (sint32)residual[axis])
                    largest[axis] = residual[axis];
                if ((sint32)residual[axis] < (sint32)smallest[axis])
                    smallest[axis] = residual[axis];
            }
            if (normal_y < 2048)
            {
                if (normal_y >= -2048)
                    wall = 1;
            }
            else if (pass == 1)
            {
                ground = 1;
                if (normal_y >= 2896)
                    steep = 1;
            }
            if (collect && r_s32(output_count) < 15)
            {
                uint32 count_bits = r_u32(output_count);
                uint32 record = r_u32(contacts + 4 * count_bits);
                uint8 smooth = 0;
                sub_80097ED8(polygon, record);
                if (owner >= 0 && owner != 666)
                {
                    uint32 rows = r_u32(0x80115CCC);
                    uint32 kind = r_u32(rows + 76 * (uint32)owner);
                    uint32 definitions = r_u32(0x80116B98);
                    sint32 type = r_s16(definitions + 20 * kind);
                    smooth = type == 15 || type == 67;
                }
                count_bits = r_u32(output_count);
                record = r_u32(contacts + 4 * count_bits);
                w_u32(record + 124, smooth ? 0 : 6195);
                count_bits = r_u32(output_count);
                record = r_u32(contacts + 4 * count_bits);
                w_u32(record + 128, smooth ? 0 : 2162);
                count_bits = r_u32(output_count);
                record = r_u32(contacts + 4 * count_bits);
                w_u32(record + 136, (uint32)distance);
                count_bits = r_u32(output_count);
                record = r_u32(contacts + 4 * count_bits);
                w_u32(record + 140, polygon);
                w_u32(output_count, r_u32(output_count) + 1);
            }
        }
    }
    for (axis = 0; axis < 3; ++axis)
        velocity[axis] = (uint32)((sint32)(largest[axis] + smallest[axis]) / 3);
    for (axis = 0; axis < 3; ++axis)
        w_u32(state + 348 + 4 * axis, r_u32(state + 348 + 4 * axis) + velocity[axis]);
    for (node = list; node; node = r_u32(node + 4))
        w_u16(node + 26, r_u16(node + 26) & 0xFFF1);
    if (steep)
    {
        uint32 body = r_u32(actor + 12);
        w_u32(body + 404, r_u32(body + 404) | 0x100000);
    }
    if (ground)
    {
        uint32 body = r_u32(actor + 12);
        w_u32(body + 404, r_u32(body + 404) | 4);
    }
    if (wall)
    {
        uint32 body = r_u32(actor + 12);
        uint32 flags = r_u32(body + 404) | 2;
        w_u32(body + 404, flags);
        return (sint32)flags;
    }
    return 0;
}

static void sf_render_back_colour(sint32 red, sint32 green, sint32 blue)
{
    xport_gte_write_control(13, (uint32)red);
    xport_gte_write_control(14, (uint32)green);
    xport_gte_write_control(15, (uint32)blue);
}

static sint32 sf_render_faded_component(sint32 colour, sint32 distance, sint32 span)
{
    sint32 product = (sint32)((uint32)(sint32)(sint16)colour * (uint32)distance);
    if (!span)
        xport_mips_break(7);
    if (span == -1 && product == (-2147483647 - 1))
        xport_mips_break(6);
    return product / span;
}

sint32 sub_800CDE88(uint32 view, uint32 node, sint32 index)
{
    uint32 scale, view_mode, view_flags, fade, phase_flag, fallback, tint = 0, shadow = 0;
    uint32 context, model, definition, context_flags, region, region_flags, same_region = 0;
    uint32 ordering, ordering_slot, first, second, matrix, colour_words[3];
    sint32 minimum, maximum, span, result, direction[3], up[3];
    sint16 rotation[3][3] = {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}};
    FUNCTION_MARKER(0x800CDE88, "SCUS_942.40");
    scale = r_u32(0x80116458);
    minimum = (uint16)scale;
    view_mode = r_u8(view + 9);
    ordering_slot = 0x8013D564 + 20 * (uint32)index;
    ordering = r_u32(ordering_slot);
    if (view_mode)
        minimum += minimum >> 3;
    maximum = (sint32)((uint32)minimum + (uint32)((sint32)(4096 - (uint32)minimum) >> (((scale >> 16) - 1) & 31)));
    span = (sint32)((uint32)maximum - (uint32)minimum);
    view_flags = r_u16(view + 6);
    fade = r_u32(0x80116450);
    phase_flag = r_u8(0x80116A90);
    fallback = r_u32(0x8012FA40);
    if (view_flags & 0x10)
    {
        first = r_u32(0x80116B28);
        second = r_u32(0x80116540);
        tint = first == second;
    }
    if (!view_mode && !(view_flags & 0x10))
    {
        if (view_flags & 0x80)
            shadow = 1;
        else if (r_u8(0x8012D97A) & 1)
            shadow = 1;
    }
    context = r_u32(0x80116070);
    model = r_u32(view);
    definition = r_u32(context + 16);
    colour_words[0] = r_u32(model + 20);
    context_flags = r_u32(definition + 40) & 0x20000;
    model = r_u32(view);
    colour_words[1] = r_u32(model + 24);
    model = r_u32(view);
    colour_words[2] = r_u32(model + 28);
    colour_words[1] = 0 - colour_words[1];
    region = sf_region_at_native(colour_words);
    if (region)
    {
        definition = r_u32(region + 16);
        region_flags = r_u32(definition + 40) & 0x20000;
    }
    else
        region_flags = 666;
    if (region_flags == context_flags && region_flags != 666)
        same_region = 1;
    result = r_s32(0x80116448) < 9;
    if (result)
        return result;
    matrix = r_u32(view + 140);
    w_u32(0x80116518, ordering);
    if (matrix)
    {
        uint16 coefficients[9];
        matrix = r_u32(0x8012D698);
        for (uint32 component = 0; component < 9; ++component)
            coefficients[component] = r_u16(matrix + 2 * component);
        r_u32(matrix + 20);
        r_u32(matrix + 24);
        r_u32(matrix + 28);
        direction[0] = -(sint32)(sint16)coefficients[0];
        direction[1] = 0;
        direction[2] = -(sint32)(sint16)coefficients[6];
        sf_vector_normalize_native(direction);
        up[0] = (sint32)(0 - (uint32)direction[2]);
        up[1] = 4096;
        up[2] = direction[0];
        sf_vector_normalize_native(up);
        sf_direction_basis_native(up, rotation);
    }
    result = (sint32)((uint32)index << 2);
    while (node)
    {
        uint32 entity = r_u32(node);
        uint32 metadata = r_u32(entity + 16);
        uint32 flags = r_u32(metadata + 40);
        uint32 counterpart = 0, style, value, other, packet, render_model, adjust;
        sint32 red_light = 0, green_light = 0, blue_light = 0;
        sint32 object_maximum = maximum, object_span = span, far_limit, distance, radius;
        sint32 red, green, blue, depth;
        result = flags & 0x06000000;
        if (!result)
            goto next_node;
        result = r_u8(entity + 8) & 8;
        if (result)
            goto next_node;
        style = r_u8(entity + 9);
        if ((flags & 0x400000) && (r_u8(entity + 10) & 0x40))
            far_limit = 20000;
        else if (shadow)
            far_limit = 900;
        else
        {
            far_limit = 2000;
            if (!(flags & 0x10000))
                far_limit = 4500;
            else
            {
                counterpart = r_u32(entity + 24);
                if (counterpart)
                    far_limit = 4500;
                else if (r_u32(metadata + 36))
                {
                    model = r_u32(entity + 12);
                    if (r_u32(model + 32))
                        sf_model_rotation_set_native(model, 0, rotation);
                    else
                    {
                        w_u16(model, (uint16)rotation[0][0]);
                        for (uint32 component = 1; component < 9; ++component)
                        {
                            uint16 coefficient = (uint16)rotation[component / 3][component % 3];
                            model = r_u32(entity + 12);
                            if (component == 1 || component == 3 || component == 5 || component == 7)
                                coefficient = (uint16)(0 - coefficient);
                            w_u16(model + 2 * component, coefficient);
                        }
                    }
                }
            }
        }
        if (!(flags & 0x100000))
        {
            sint32 light_count = r_s32(0x80116A58);
            uint32 light_index = 0;
            if (light_count > 0)
            {
                do
                {
                    uint32 light = 0x8012FD08 + 16 * light_index;
                    sint16 heading = r_s16(light + 12);
                    uint32 light_flags = r_u32(light + 12);
                    sint32 position[3], angle, amount, shift;
                    model = r_u32(entity + 12);
                    position[0] = r_s32(model + 20);
                    model = r_u32(entity + 12);
                    position[1] = r_s32(model + 24);
                    model = r_u32(entity + 12);
                    position[2] = r_s32(model + 28);
                    position[1] = (sint32)(0 - (uint32)position[1]);
                    distance = (sint32)sf_render_planar_distance_native_guest(position, light);
                    other = r_u32(entity + 4);
                    if (other && r_s16(0x80116974) != (sint32)light_index)
                    {
                        definition = r_u32(other + 16);
                        if (r_u32(definition + 40) & 0x100000)
                            goto next_light;
                    }
                    if (distance >= ((light_flags >> 31) ? 1281 : 2081))
                        goto next_light;
                    position[0] = (sint32)((uint32)position[0] - r_u32(light));
                    position[1] = (sint32)((uint32)position[1] - r_u32(light + 4));
                    position[2] = (sint32)((uint32)position[2] - r_u32(light + 8));
                    angle = (sint32)((uint32)sub_800EC124(position[2], position[0]) - (uint32)(sint32)heading);
                    if (angle < 0)
                        angle = (sint32)((uint32)angle + 4096);
                    if (angle >= 2049)
                        angle = (sint32)(4096 - (uint32)angle);
                    if (angle < 600)
                    {
                        amount = (sint32)(600 - (uint32)angle);
                        shift = distance >> 9;
                        if (shift < 2)
                            shift = 2;
                        amount >>= (uint32)shift & 31;
                        red_light = (sint32)((uint32)red_light + (uint32)amount);
                        if (light_flags >> 31)
                        {
                            red_light = amount >> 2;
                            green_light = (sint32)((uint32)green_light + (uint32)(amount >> 4));
                            blue_light = (sint32)((uint32)blue_light + (uint32)(amount >> 4));
                        }
                        else
                        {
                            green_light = (sint32)((uint32)green_light + (uint32)amount);
                            blue_light = (sint32)((uint32)blue_light + (uint32)amount);
                        }
                    }
                next_light:
                    light_count = r_s32(0x80116A58);
                    ++light_index;
                } while ((sint32)light_index < light_count);
            }
        }
        if (r_u8(entity + 9) & 0x80)
        {
            object_maximum = (sint32)((uint32)object_maximum + (uint32)(object_maximum >> 1));
            object_span = (sint32)((uint32)object_maximum - (uint32)minimum);
        }
        sub_800CEDA4(r_u32(entity + 12));
        value = r_u8(entity + 10);
        radius = (value & 0x20) ? 1024 : view_mode ? 140 : 400;
        distance = sub_800CF06C(far_limit, radius);
        result = r_u8(entity + 10) & 0x40;
        if (!result)
        {
            if (!distance)
                goto next_node;
            if (fade)
            {
                result = object_maximum < distance;
                if (result)
                    goto next_node;
            }
        }
        value = r_u8(entity + 9);
        red = (value & 0x10) ? (sint32)((value & 15) << 8) : 3072;
        red = (sint32)((uint32)red + ((uint32)red_light << 4));
        if (red >= 4096)
            red = 4095;
        if (view_flags & 0x10)
        {
            red = 0;
            green = 1023;
            blue = (sint32)((0 - (r_u8(entity + 11) >> 7)) & 400);
        }
        else if (r_u8(entity + 9) & 0x40)
        {
            sint32 packed = r_s32(entity + 24);
            if (!packed)
            {
                uint16 colour[3];
                sf_region_colour_native(r_u32(0x8012D724), entity, colour);
                red = (sint16)colour[0] >> 4;
                green = (sint16)colour[1] >> 4;
                blue = (sint16)colour[2] >> 4;
                packed = (sint32)(((uint32)red << 16) + ((uint32)green << 8) + (uint32)blue);
                w_u32(entity + 24, (uint32)packed);
                if (!packed)
                    w_u32(entity + 24, 1);
            }
            red = packed >> 16;
            green = ((uint32)packed >> 8) & 255;
            blue = (uint8)packed;
            if (red_light)
            {
                red = (sint32)((uint32)red + (uint32)red_light);
                if (red >= 256)
                    red = 255;
                green = (sint32)((uint32)green + (uint32)green_light);
                if (green >= 256)
                    green = 255;
                blue = (sint32)((uint32)blue + (uint32)blue_light);
                if (blue >= 256)
                    blue = 255;
            }
            red = (sint32)((uint32)red << 4);
            green = (sint32)((uint32)green << 4);
            blue = (sint32)((uint32)blue << 4);
        }
        else
        {
            green = blue = red;
            if (red_light >= 31 && blue_light < red_light)
            {
                sint32 shade = red >> 6;
                if (red_light < 256)
                    red = (sint32)((uint32)(shade < red_light ? red_light : shade) << 4);
                else
                    red = shade < 255 ? 4080 : (sint32)((uint32)shade << 4);
                green = blue = 0;
            }
        }
        if (fade && minimum < distance)
        {
            sint32 remaining = (sint32)((uint32)object_maximum - (uint32)distance);
            red = sf_render_faded_component(red, remaining, object_span);
            green = sf_render_faded_component(green, remaining, object_span);
            blue = sf_render_faded_component(blue, remaining, object_span);
        }
        sf_render_back_colour(red, green, blue);
        result = r_u8(entity + 10) & 0x7F;
        w_u8(entity + 10, (uint8)result);
        if (counterpart)
        {
            packet = r_u32(counterpart + 28);
            if (!phase_flag)
                goto next_node;
            result = r_s32(counterpart);
            if (!result)
                goto next_node;
            if (counterpart == fallback)
            {
                result = r_s32(0x80116528) < 37;
                if (result)
                    goto next_node;
            }
            result = view_flags & 0x10;
            if (!result)
            {
                result = r_u16(0x8012D97A) & 1;
                if (!result)
                    goto copy_counterpart;
            }
            if (counterpart == fallback)
                goto next_node;
        copy_counterpart:
            value = r_u8(entity + 10);
            other = r_u8(counterpart + 10);
            result = (value & 15) | (other & 0xF0) | 0x80;
            w_u8(entity + 10, (uint8)result);
            if (r_u8(counterpart + 9) & 0x20)
                style |= 0x20;
            if (!(view_flags & 0x10))
            {
                red = r_u16(packet + 4);
                green = r_u16(packet + 6);
                blue = r_u16(packet + 8);
                sf_render_back_colour(red, green, blue);
            }
            depth = -48;
            if (!(r_u8(counterpart + 11) & 0x10))
                depth = sub_800D0028(counterpart);
            if (distance < 60 && (sint16)depth < 0)
                depth = 0;
        }
        else if (r_s16(entity + 22) == 1)
            depth = r_u16(fallback + 22);
        else
        {
            depth = -10;
            if ((flags & 0x04000000) && (r_u8(entity + 11) & 1))
                depth = -24;
        }
        adjust = 0;
        if (same_region)
        {
            other = r_u32(entity + 4);
            if (other)
            {
                definition = r_u32(other + 16);
                value = r_u32(definition + 40) & 0x20000;
                if (region_flags != value)
                    adjust = 1;
            }
        }
        if (!adjust && r_u32(0x80116474) == 8)
        {
            other = r_u32(entity + 4);
            if (other == context && distance >= 1251)
                adjust = 1;
        }
        if (adjust)
            depth = (sint32)((uint32)depth + 24);
        result = (sint32)((uint32)depth << 16);
        w_u32(ordering_slot, ordering + (uint32)(result >> 14));
        if (flags & 0x10000000)
            sub_800CDD04(entity);
        else if (flags & 0x10000)
        {
            if (r_u8(entity + 8) & 0x20)
                sub_800C777C(r_u32(entity + 12));
        }
        else
            w_u16(entity + 22, 0);
        if (flags & 0x400000)
        {
            sub_800D0DA8(entity);
            render_model = r_u32(metadata + 32);
            value = r_u16(view + 6);
            packet = r_u32(ordering_slot);
            sub_800CFE64(render_model, (sint32)(value << 16), packet, entity);
        }
        else
        {
            value = r_u8(entity + 10);
            render_model = r_u32(metadata + ((value & 4) ? 36 : 32));
            if ((flags & 0x10000) && !counterpart && r_u32(metadata + 36))
            {
                uint32 phase = r_u32(0x80116488) & 15;
                sint32 pulse = 4095 - 250 * (sint32)(phase < 8 ? phase : 15 - phase);
                if (!(view_flags & 0x10))
                    sf_render_back_colour(pulse, pulse, pulse);
                render_model = r_u32(metadata + 36);
            }
            if (shadow)
                sf_render_back_colour(300, 300, 300);
            if (tint)
                style |= 0x20;
            value = r_u8(entity + 10);
            packet = r_u32(ordering_slot);
            sub_800CF0E4(render_model, value, packet, (sint8)style);
        }
        result = (sint32)((uint32)depth << 16);
        if (result)
            w_u32(ordering_slot, ordering);
    next_node:
        node = r_u32(node + 8);
    }
    return result;
}

static uint32 sf_point_contact_half(uint32 value)
{
    if ((sint32)value < 0)
        return 0 - (uint32)((sint32)(0 - value) >> 1);
    return (uint32)((sint32)value >> 1);
}

static sint32 sf_trigger_point_test_values(uint32 request, uint32 params, uint32 output, const uint32 *native_item, SF_TRIGGER_VOLUME *native_params, uint8 *native_output)
{
    uint32 kind, point[4], center[4], extent[4], absolute[3], bounds[8];
    uint32 source, value, other, index, sum, maximum, pair;
    sint32 bound, first_identity, second_identity;
    MATRIX matrix;
    value = (native_params ? native_params->actor : r_u32(params + 24));
    if (native_params)
        native_params->context = value;
    else
        w_u32(params + 4, value);
    if (native_output)
        *native_output = 0;
    else
        w_u8(output, 0);
    kind = (native_item ? ((const uint8 *)native_item)[4] : r_u8(request + 4));
    bound = (native_params ? native_params->radius : r_s32(params + 28));
    for (index = 0; index < 4; ++index)
        point[index] = (native_params ? native_params->position[index] : r_u32(params + 8 + 4 * index));
    if (kind < 1 || kind > 3)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Invalid collision request kind %u in 80074D54\n", kind));
        abort();
    }
    if (kind == 1)
    {
        source = (native_item ? native_item[0] : r_u32(request));
        for (index = 0; index < 4; ++index)
            center[index] = r_u32(source + 4 + 4 * index);
    }
    else if (kind == 2)
    {
        center[0] = r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 20);
        value = r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 24);
        center[2] = r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 28);
        center[1] = 0 - value;
    }
    else
    {
        source = r_u32((native_item ? native_item[0] : r_u32(request)) + 16);
        for (index = 0; index < 3; ++index)
        {
            value = r_u32(source + 16 + 4 * index);
            other = r_u32(source + 4 * index);
            center[index] = value + other;
        }
        for (index = 0; index < 3; ++index)
            center[index] = sf_point_contact_half(center[index]);
    }
    for (index = 0; index < 3; ++index)
    {
        absolute[index] = center[index] - point[index];
        if ((sint32)absolute[index] < 0)
            absolute[index] = 0 - absolute[index];
        if (bound < (sint32)absolute[index])
            return 1;
    }
    if (kind == 1)
    {
        source = (native_item ? native_item[0] : r_u32(request));
        for (index = 0; index < 4; ++index)
            extent[index] = r_u32(source + 52 + 4 * index);
        for (index = 0; index < 3; ++index)
            extent[index] = (uint32)((sint32)extent[index] >> 1);
    }
    else
    {
        source = (native_item ? native_item[0] : r_u32(request));
        if (kind == 2)
            source = r_u32(r_u32(source + 8) + 16);
        else
            source = r_u32(source + 16);
        for (index = 0; index < 3; ++index)
        {
            value = r_u32(source + 16 + 4 * index);
            other = r_u32(source + 4 * index);
            extent[index] = value - other;
            if (kind == 3)
                extent[index] = (uint32)((sint32)extent[index] >> 1);
        }
    }
    sum = extent[0] + extent[1] + extent[2];
    for (index = 0; index < 3; ++index)
        if ((sint32)sum < (sint32)absolute[index])
            return 1;
    maximum = absolute[2];
    if ((sint32)absolute[1] < (sint32)absolute[0])
    {
        if ((sint32)maximum < (sint32)absolute[0])
            maximum = absolute[0];
    }
    else if ((sint32)maximum < (sint32)absolute[1])
        maximum = absolute[1];
    if ((sint32)extent[1] < (sint32)extent[0])
        pair = (sint32)extent[1] < (sint32)extent[2] ? extent[0] + extent[2] : extent[1] + extent[0];
    else
        pair = (sint32)extent[0] < (sint32)extent[2] ? extent[1] + extent[2] : extent[1] + extent[0];
    if ((sint32)pair < (sint32)maximum)
        return 1;
    if (kind == 2)
    {
        value = (native_item ? native_item[0] : r_u32(request));
        other = (native_params ? native_params->actor : r_u32(params + 24));
        if (value == other)
            return 1;
    }
    if (kind == 1)
    {
        source = (native_item ? native_item[0] : r_u32(request)) + 20;
        sf_rotate_guest_matrix_native(source, point);
        point[0] += r_u32(source + 20);
        point[1] += r_u32(source + 24);
        point[2] += r_u32(source + 28);
    }
    else if (kind == 2)
    {
        ((uint8 *)&matrix)[18] = 0; /* sf-point-collision-private-matrix-padding repair */
        ((uint8 *)&matrix)[19] = 0;
        for (index = 0; index < 9; ++index)
        {
            source = r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12);
            value = r_u16(source + 2 * index);
            if (index & 1)
                value = 0 - value;
            matrix.m[index / 3][index % 3] = (sint16)(uint16)value;
        }
        matrix.t[0] = (sint32)r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 20);
        matrix.t[1] = (sint32)(0 - r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 24));
        matrix.t[2] = (sint32)r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 28);
        sf_inverse_matrix_native(&matrix, &matrix);
        sf_rotate_matrix_native(&matrix, point);
        point[0] += (uint32)matrix.t[0];
        point[1] += (uint32)matrix.t[1];
        point[2] += (uint32)matrix.t[2];
    }
    else
    {
        source = r_u32((native_item ? native_item[0] : r_u32(request)) + 16);
        for (index = 0; index < 3; ++index)
        {
            value = r_u32(source + 16 + 4 * index);
            other = r_u32(source + 4 * index);
            center[index] = value + other;
        }
        for (index = 0; index < 3; ++index)
            center[index] = sf_point_contact_half(center[index]);
        for (index = 0; index < 3; ++index)
            point[index] -= center[index];
    }
    if (kind == 1)
    {
        bounds[0] = 0;
        bounds[1] = 0;
        bounds[2] = 0;
        source = (native_item ? native_item[0] : r_u32(request));
        for (index = 0; index < 4; ++index)
            bounds[4 + index] = r_u32(source + 52 + 4 * index);
    }
    else
    {
        source = (native_item ? native_item[0] : r_u32(request));
        if (kind == 2)
            source = r_u32(r_u32(source + 8) + 16);
        else
            source = r_u32(source + 16);
        for (index = 0; index < 8; ++index)
            bounds[index] = r_u32(source + 4 * index);
        value = bounds[5];
        other = bounds[1];
        bounds[1] = 0 - value;
        bounds[5] = 0 - other;
        if (kind == 3)
        {
            for (index = 0; index < 3; ++index)
                center[index] = sf_point_contact_half(bounds[4 + index] + bounds[index]);
            for (index = 0; index < 3; ++index)
                bounds[index] -= center[index];
            for (index = 0; index < 3; ++index)
                bounds[4 + index] -= center[index];
        }
    }
    for (index = 0; index < 3; ++index)
        if ((sint32)point[index] < (sint32)bounds[index] || (sint32)bounds[4 + index] < (sint32)point[index])
            return 1;
    if (native_output)
        *native_output = 1;
    else
        w_u8(output, 1);
    if (kind == 2 && ((native_item ? ((const uint8 *)native_item)[6] : r_u8(request + 6)) & 2))
    {
        value = (native_params ? native_params->actor : r_u32(params + 24));
        other = (native_item ? native_item[0] : r_u32(request));
        first_identity = r_s16(value + 2);
        second_identity = r_s16(other + 2);
        sub_80015364(26, 1, first_identity, second_identity, 0, 0, 0, 0);
    }
    return 1;
}

sint32 sub_80074D54(uint32 request, uint32 params, uint32 output)
{
    FUNCTION_MARKER(0x80074D54u, "SCUS_942.40");
    return sf_trigger_point_test_values(request, params, output, NULL, NULL, NULL);
}

sint32 sf_trigger_point_test_native(uint32 item, uint32 *native_item, uint32 params, SF_TRIGGER_VOLUME *native_params, uint8 *accepted)
{
    return sf_trigger_point_test_values(item, params, 0, native_item, native_params, accepted);
}
