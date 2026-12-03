#include "game_draft.h"
#include "batch.h"
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_8006E6A8(uint32 object, sint32 count, sint32 stride, uint32 data, uint32 first, uint32 second, uint32 flag1, uint32 flag2, uint32 optional);
extern sint32 sub_80089624(sint32, sint32, sint32, sint32, sint32);
extern uint32 sub_800DB3C4(uint32 input, uint32 output);
extern uint32 sub_800EA904(sint32 value);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8007159Cu 0x8007159c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_contact_projection_values(uint32 input, uint32 output, uint32 direction, uint32 length_output, uint32 contacts, uint32 count_output, const uint32 *native_input, uint32 *native_output, uint32 *native_direction, sint32 *native_length, sint32 *native_count)
{
    uint32 scan[4], candidate[4], normals[3][4], projected[4], residual[4] = {0};
    uint32 cursor = contacts, slot, descriptor, value, other, dot, absolute, index, component;
    uint32 row, row_address, row_values[4], coefficient, products[3], saved_x, result;
    sint32 selected = 0, selected_index, scan_index, best, magnitude, result_count;
    projected[3] = 0; /* sf-contact-projection-private-outputs repair */
    do
    {
        if (!selected)
            for (component = 0; component < 4; ++component)
                scan[component] = (native_input ? native_input[component] : r_u32(input + 4 * component));
        else
            for (component = 0; component < 4; ++component)
                scan[component] = residual[component];
        selected_index = -1;
        best = 0x7FFFFFFF;
        scan_index = selected;
        if (scan_index < (native_count ? *native_count : r_s32(count_output)))
        {
            slot = contacts + 4 * (uint32)scan_index;
            do
            {
                descriptor = r_u32(slot);
                for (component = 0; component < 4; ++component)
                    candidate[component] = r_u32(descriptor + 68 + 4 * component);
                dot = 0;
                for (component = 0; component < 3; ++component)
                    dot += (uint32)sub_800C6D4C((sint32)scan[component], (sint32)candidate[component]);
                if (((!selected && (sint32)dot < 0) || (sint32)dot < -13088) && (sint32)dot < best)
                {
                    uint32 compatible = 1;
                    for (index = 0; index < (uint32)selected; ++index)
                    {
                        absolute = 0;
                        for (component = 0; component < 3; ++component)
                            absolute += (uint32)sub_800C6D4C((sint32)normals[index][component], (sint32)candidate[component]);
                        if ((sint32)absolute < 0)
                            absolute = 0 - absolute;
                        if ((sint32)absolute >= 3851)
                        {
                            compatible = 0;
                            break;
                        }
                    }
                    if (compatible)
                    {
                        selected_index = scan_index;
                        best = (sint32)dot;
                    }
                }
                value = (native_count ? (uint32)*native_count : r_u32(count_output));
                scan_index = (sint32)((uint32)scan_index + 1);
                slot += 4;
            } while (scan_index < (sint32)value);
        }
        if (selected_index < 0)
            break;
        descriptor = r_u32(contacts + 4 * (uint32)selected_index);
        for (component = 0; component < 4; ++component)
            normals[selected][component] = r_u32(descriptor + 68 + 4 * component);
        if (!selected)
        {
            for (component = 0; component < 3; ++component)
                projected[component] = sub_800C6D4C((sint32)normals[0][component], best);
            for (component = 0; component < 3; ++component)
                residual[component] = (native_input ? native_input[component] : r_u32(input + 4 * component)) - projected[component];
        }
        else if (selected == 1)
        {
            if (native_direction)
            {
                sint32 normalized[3];
                sf_outer_product12_native(normals[1], normals[0], native_direction);
                for (component = 0; component < 3; ++component)
                    normalized[component] = (sint32)native_direction[component];
                sf_vector_normalize_native(normalized);
                for (component = 0; component < 3; ++component)
                    native_direction[component] = (uint32)normalized[component];
            }
            else
            {
                sf_outer_product12_native_guest(normals[1], normals[0], direction);
                sub_800C720C(direction, direction);
            }
            dot = 0;
            for (component = 0; component < 3; ++component)
            {
                value = (native_input ? native_input[component] : r_u32(input + 4 * component));
                other = (native_direction ? native_direction[component] : r_u32(direction + 4 * component));
                dot += (uint32)sub_800C6D4C((sint32)value, (sint32)other);
            }
            {
                if (native_length)
                    *native_length = (sint32)dot;
                else
                    w_u32(length_output, dot);
            }
            value = (native_direction ? native_direction[0] : r_u32(direction));
            residual[0] = sub_800C6D4C((sint32)value, (sint32)dot);
            for (component = 1; component < 3; ++component)
            {
                value = (native_direction ? native_direction[component] : r_u32(direction + 4 * component));
                other = (native_length ? (uint32)*native_length : r_u32(length_output));
                residual[component] = sub_800C6D4C((sint32)value, (sint32)other);
            }
            for (component = 0; component < 3; ++component)
                projected[component] = (native_input ? native_input[component] : r_u32(input + 4 * component)) - residual[component];
        }
        else
        {
            for (component = 0; component < 4; ++component)
                projected[component] = (native_input ? native_input[component] : r_u32(input + 4 * component));
            residual[0] = 0;
            residual[1] = 0;
            residual[2] = 0;
        }
        slot = contacts + 4 * (uint32)selected_index;
        descriptor = r_u32(slot);
        value = r_u32(cursor);
        selected += 1;
        w_u32(slot, value);
        w_u32(cursor, descriptor);
        cursor += 4;
    } while (selected < 3);
    if (selected == 1)
    {
        sf_vector_length_native(residual, &magnitude);
        {
            if (native_length)
                *native_length = magnitude;
            else
                w_u32(length_output, (uint32)magnitude);
        }
        other = (native_length ? (uint32)*native_length : r_u32(length_output));
        if (other)
        {
            value = sub_800C6D90((sint32)residual[0], (sint32)other);
            {
                if (native_direction)
                    native_direction[0] = value;
                else
                    w_u32(direction, value);
            }
            for (component = 1; component < 3; ++component)
            {
                other = (native_length ? (uint32)*native_length : r_u32(length_output));
                value = sub_800C6D90((sint32)residual[component], (sint32)other);
                {
                    if (native_direction)
                        native_direction[component] = value;
                    else
                        w_u32(direction + 4 * component, value);
                }
            }
        }
        else
        {
            {
                if (native_direction)
                    native_direction[0] = 0;
                else
                    w_u32(direction, 0);
            }
            {
                if (native_direction)
                    native_direction[1] = 0;
                else
                    w_u32(direction + 4, 0);
            }
            {
                if (native_direction)
                    native_direction[2] = 0;
                else
                    w_u32(direction + 8, 0);
            }
        }
    }
    else if (selected == 3)
    {
        {
            if (native_length)
                *native_length = 0;
            else
                w_u32(length_output, 0);
        }
        {
            if (native_direction)
                native_direction[0] = 0;
            else
                w_u32(direction, 0);
        }
        {
            if (native_direction)
                native_direction[1] = 0;
            else
                w_u32(direction + 4, 0);
        }
        {
            if (native_direction)
                native_direction[2] = 0;
            else
                w_u32(direction + 8, 0);
        }
    }
    {
        if (native_count)
            *native_count = selected;
        else
            w_u32(count_output, (uint32)selected);
    }
    for (component = 0; component < 4; ++component)
    {
        if (native_output)
            native_output[component] = residual[component];
        else
            w_u32(output + 4 * component, residual[component]);
    }
    result_count = (native_count ? *native_count : r_s32(count_output));
    if (result_count == 1)
    {
        descriptor = r_u32(contacts);
        for (component = 0; component < 4; ++component)
            w_u32(descriptor + 104 + 4 * component, projected[component]);
        descriptor = r_u32(contacts);
        w_u32(descriptor + 120, 4096);
    }
    else if (result_count == 2 || result_count == 3)
    {
        for (row = 0; row < (uint32)result_count; ++row)
        {
            descriptor = r_u32(contacts + 4 * row);
            row_address = 0x8011E940 + 16 * row;
            for (component = 0; component < (row ? 3u : 4u); ++component)
                row_values[component] = r_u32(descriptor + 68 + 4 * component);
            for (component = 0; component < (row ? 3u : 4u); ++component)
                w_u32(row_address + 4 * component, row_values[component]);
            if (row)
            {
                value = r_u32(descriptor + 80);
                w_u32(row_address + 12, value);
            }
        }
        sf_vector_length_native(projected, &magnitude);
        for (component = 0; component < 3; ++component)
        {
            value = sub_800C6D90((sint32)projected[component], magnitude);
            w_u32(0x8011E940 + 16 * (uint32)result_count + 4 * component, value);
        }
        if (result_count == 2)
            sub_800DB244(0x8011E940, 0x8011E980);
        else
            sub_800DB3C4(0x8011E940, 0x8011E980);
        for (row = 0; row < (uint32)result_count; ++row)
        {
            value = r_u32(0x8011E984 + 8 * row);
            other = r_u32(0x8011E980 + 8 * row);
            coefficient = sub_800C6D90((sint32)value, (sint32)other);
            descriptor = r_u32(contacts + 4 * row);
            w_u32(descriptor + 120, coefficient);
            row_address = 0x8011E940 + 16 * row;
            value = r_u32(row_address);
            products[0] = sub_800C6D4C((sint32)value, magnitude);
            value = r_u32(row_address + 4);
            w_u32(row_address, products[0]);
            products[1] = sub_800C6D4C((sint32)value, magnitude);
            value = r_u32(row_address + 8);
            w_u32(row_address + 4, products[1]);
            products[2] = sub_800C6D4C((sint32)value, magnitude);
            saved_x = r_u32(row_address);
            w_u32(row_address + 8, products[2]);
            result = sub_800C6D4C((sint32)saved_x, (sint32)coefficient);
            descriptor = r_u32(contacts + 4 * row);
            w_u32(descriptor + 104, result);
            for (component = 1; component < 3; ++component)
            {
                value = r_u32(row_address + 4 * component);
                result = sub_800C6D4C((sint32)value, (sint32)coefficient);
                descriptor = r_u32(contacts + 4 * row);
                w_u32(descriptor + 104 + 4 * component, result);
            }
        }
    }
    return 1;
}

sint32 sub_8007159C(uint32 input, uint32 output, uint32 direction, uint32 length_output, uint32 contacts, uint32 count_output)
{
    FUNCTION_MARKER(0x8007159C, "SCUS_942.40");
    return sf_contact_projection_values(input, output, direction, length_output, contacts, count_output, NULL, NULL, NULL, NULL, NULL);
}

sint32 sf_contact_projection_native(const uint32 input[4], uint32 residual[4], uint32 direction[3], sint32 *length, uint32 contacts, sint32 *count)
{
    return sf_contact_projection_values(0, 0, 0, 0, contacts, 0, input, residual, direction, length, count);
}

sint32 sub_80089684(uint32 actor, uint32 state, uint32 request)
{
    uint32 index = 0, selected = 0, slot = request;
    uint32 record, value, other, sum, scaled, body, bit, result;
    uint32 position[4], normal[4], delta[3], direction[4];
    uint32 point_w, end_w, phase, attempt, axis, found;
    uint32 numerator, denominator, negative_x, negative_z;
    uint32 first[4], second[4], absolute_x, absolute_y, absolute_z;
    uint32 cursor, low, high, endpoint0, endpoint1, offset, endpoint;
    uint32 origin, component, divisor, slope, distance, flag_word;
    uint8 first_flag, second_flag;
    sint32 alternate, radius;
    FUNCTION_MARKER(0x80089684, "SCUS_942.40");
    if (r_s32(request + 36) > 0)
    {
        do
        {
            record = r_u32(slot + 40);
            value = r_u32(state + 560);
            other = r_u32(record + 48);
            sum = value * other;
            value = r_u32(state + 564);
            other = r_u32(record + 52);
            sum += value * other;
            value = r_u32(state + 568);
            other = r_u32(record + 56);
            sum += value * other;
            if ((sint32)sum < 0)
                scaled = 0 - (uint32)((sint32)(0 - sum) >> 12);
            else
                scaled = (sint32)sum >> 12;
            if ((sint32)scaled < r_s32(request + 12))
                goto discard;
            if (r_s32(request + 16) < (sint32)scaled)
                goto discard;
            w_u32(record + 68, scaled);
            for (axis = 0; axis < 4; ++axis)
                position[axis] = r_u32(record + 4 * axis);
            for (axis = 0; axis < 4; ++axis)
                normal[axis] = r_u32(record + 48 + 4 * axis);
            for (axis = 0; axis < 3; ++axis)
                delta[axis] = r_u32(state + 544 + 4 * axis) - position[axis];
            sum = sub_800C6D4C(delta[0], normal[0]);
            value = sub_800C6D4C(delta[1], normal[1]);
            other = sub_800C6D4C(delta[2], normal[2]);
            sum += value;
            sum += other;
            if ((sint32)sum < r_s32(request + 20))
                goto discard;
            if (r_s32(request + 24) < (sint32)sum)
                goto discard;
            slot += 4;
            ++index;
            goto next_record;
        discard:
            value = r_u32(request + 36);
            other = r_u32(slot + 40);
            value = r_u32(request + value * 4 + 36);
            w_u32(slot + 40, value);
            value = r_u32(request + 36);
            w_u32(request + value * 4 + 36, other);
            value = r_u32(request + 36) - 1;
            w_u32(request + 36, value);
        next_record:
            value = r_u32(request + 36);
        } while ((sint32)index < (sint32)value);
    }
    for (phase = 0; phase < 2 && !selected; ++phase)
    {
        index = 0;
        if (r_s32(request + 36) <= 0)
            continue;
        do
        {
            record = r_u32(request + index * 4 + 40);
            for (axis = 0; axis < 4; ++axis)
                position[axis] = r_u32(record + 4 * axis);
            for (axis = 0; axis < 4; ++axis)
                direction[axis] = r_u32(record + 32 + 4 * axis);
            if (!phase)
            {
                for (axis = 0; axis < 4; ++axis)
                    first[axis] = r_u32(state + 544 + 4 * axis);
                point_w = first[3];
            }
            else
            {
                value = r_u32(record + 56);
                other = 0 - r_u32(record + 48);
                delta[0] = sub_800C6D4C(value, 40);
                delta[1] = sub_800C6D4C(0, 40);
                delta[2] = sub_800C6D4C(other, 40);
                for (axis = 0; axis < 3; ++axis)
                    first[axis] = r_u32(state + 544 + 4 * axis) - delta[axis];
            }
            for (axis = 0; axis < 4; ++axis)
                normal[axis] = r_u32(record + 48 + 4 * axis);
            end_w = normal[3];
            found = 0;
            for (attempt = 0; attempt < (phase ? 2u : 1u); ++attempt)
            {
                if (attempt)
                {
                    for (axis = 0; axis < 3; ++axis)
                        first[axis] = r_u32(state + 544 + 4 * axis) + delta[axis];
                }
                negative_x = 0 - normal[0];
                negative_z = 0 - normal[2];
                denominator = negative_x * direction[2] - negative_z * direction[0];
                numerator = (first[2] - position[2]) * negative_x - (first[0] - position[0]) * negative_z;
                if ((sint32)denominator > 0)
                    found = (sint32)numerator >= 0 && (sint32)numerator <= (sint32)denominator;
                else if ((sint32)denominator < 0)
                    found = (sint32)numerator <= 0 && (sint32)numerator >= (sint32)denominator;
                if (found)
                    break;
            }
            if (found && (!selected || r_s32(record + 68) < 2147483647))
                selected = record;
            value = r_u32(request + 36);
            ++index;
        } while ((sint32)index < (sint32)value);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        bit = r_u32(request + 4 * axis);
        body = r_u32(actor + 12);
        result = r_u32(body + 404) & ~((uint32)1 << (bit & 31));
        w_u32(body + 404, result);
    }
    w_u32(request + 104, selected);
    if (!selected)
        return result;
    absolute_x = r_u32(selected + 32);
    if ((sint32)absolute_x < 0)
        absolute_x = 0 - absolute_x;
    absolute_y = r_u32(selected + 36);
    if ((sint32)absolute_y < 0)
        absolute_y = 0 - absolute_y;
    absolute_z = r_u32(selected + 40);
    if ((sint32)absolute_z < 0)
        absolute_z = 0 - absolute_z;
    cursor = r_u32(selected + 80);
    low = 2147483647;
    high = 0x80000001;
    offset = (sint32)absolute_z < (sint32)absolute_x ? 0 : 8;
    while (cursor)
    {
        endpoint0 = r_u32(cursor + offset);
        endpoint1 = r_u32(cursor + offset + 16);
        if ((sint32)endpoint0 < (sint32)low)
            low = endpoint0;
        if ((sint32)endpoint1 < (sint32)low)
            low = endpoint1;
        if ((sint32)high < (sint32)endpoint0)
            high = endpoint0;
        if ((sint32)high < (sint32)endpoint1)
            high = endpoint1;
        cursor = r_u32(cursor + 84);
    }
    value = r_u32(selected + offset + 32);
    if ((sint32)value < 0)
    {
        value = low;
        low = high;
        high = value;
    }
    for (endpoint = 0; endpoint < 2; ++endpoint)
    {
        uint32 *output = endpoint ? second : first;
        distance = endpoint ? high : low;
        if (!offset)
        {
            output[0] = distance;
            origin = r_u32(selected);
            component = r_u32(selected + 4);
            divisor = r_u32(selected + 32);
            slope = r_u32(selected + 36);
            output[1] = sub_80089624(origin, component, divisor, slope, distance);
            origin = r_u32(selected);
            component = r_u32(selected + 8);
            divisor = r_u32(selected + 32);
            slope = r_u32(selected + 40);
            output[2] = sub_80089624(origin, component, divisor, slope, distance);
        }
        else
        {
            origin = r_u32(selected + 8);
            component = r_u32(selected);
            divisor = r_u32(selected + 40);
            slope = r_u32(selected + 32);
            output[0] = sub_80089624(origin, component, divisor, slope, distance);
            origin = r_u32(selected + 8);
            component = r_u32(selected + 4);
            divisor = r_u32(selected + 40);
            slope = r_u32(selected + 36);
            output[1] = sub_80089624(origin, component, divisor, slope, distance);
            output[2] = distance;
        }
    }
    first[3] = point_w;
    second[3] = end_w;
    for (axis = 0; axis < 4; ++axis)
        w_u32(selected + 4 * axis, first[axis]);
    for (axis = 0; axis < 4; ++axis)
        w_u32(selected + 16 + 4 * axis, second[axis]);
    for (axis = 0; axis < 3; ++axis)
        w_u32(selected + 32 + 4 * axis, second[axis] - first[axis]);
    body = r_u32(actor + 12);
    bit = r_u32(request);
    flag_word = r_u32(body + 404) | ((uint32)1 << (bit & 31));
    w_u32(body + 404, flag_word);
    value = r_u32(actor + 16);
    value = r_u32(value);
    alternate = value & 2 ? 24 : 12;
    radius = r_s32(request + 28);
    sf_axis_limits_guest_native(actor, radius, alternate, 0x8010DDBC, selected, selected + 32, &first_flag, &second_flag, 0);
    if (first_flag)
        w_u8(selected + 72, 0);
    else
    {
        w_u8(selected + 72, 1);
        body = r_u32(actor + 12);
        bit = r_u32(request + 4);
        flag_word = r_u32(body + 404) | ((uint32)1 << (bit & 31));
        w_u32(body + 404, flag_word);
    }
    result = 1;
    if (second_flag)
        w_u8(selected + 73, 0);
    else
    {
        w_u8(selected + 73, 1);
        body = r_u32(actor + 12);
        bit = r_u32(request + 8);
        result = r_u32(body + 404) | ((uint32)1 << (bit & 31));
        w_u32(body + 404, result);
    }
    return result;
}

static void sf_camera_interpolation_vector_required(uint32 active, uint32 property)
{
    if (!active)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001D9A4: scalar camera property %03X used as vector\n", property));
        abort();
    }
}

sint32 sub_8001D9A4(void)
{
    FUNCTION_MARKER(0x8001D9A4, "SCUS_942.40");
    uint32 angles[4], orientation[4], direction[4];
    uint32 target[4], reference[4], desired[4], current[4], error[3];
    uint32 camera, old_mode, new_mode, mode, selection, active, lens;
    uint32 actor, control, other, index, step, position;
    sint32 pitch, yaw_limit, pitch_upper, pitch_lower;
    uint8 use_current;
    int disable_limit;

    for (index = 0; index < 4; ++index)
        angles[index] = r_u32(0x800101D0 + index * 4);
    for (index = 0; index < 4; ++index)
        orientation[index] = r_u32(0x800101D0 + index * 4);
    sub_800189FC(r_u32(0x80115D84), 0, 1, 0);
    camera = r_u32(0x80115D84);
    old_mode = r_u32(camera + 0xD14);
    sub_800189FC(camera, 0, 2, 0);
    camera = r_u32(0x80115D84);
    new_mode = r_u32(camera + 0xD14);
    if (!new_mode)
    {
        selection = r_u32(0x801191F0);
        if (selection != 3 && selection != 9)
            return 1;
        active = r_u32(camera + 0x94C);
        angles[0] = r_u32(camera + 0x984);
        if (active)
        {
            angles[1] = r_u32(camera + 0x988);
            angles[2] = r_u32(camera + 0x98C);
            angles[3] = r_u32(camera + 0x990);
        }
        if (selection == 9)
        {
            angles[1] += 34;
            camera = r_u32(0x80115D84);
            active = r_u32(camera + 0xA90);
            position = r_u32(camera + 0xA98);
            if (active)
            {
                (void)r_u32(camera + 0xA9C);
                (void)r_u32(camera + 0xAA0);
                (void)r_u32(camera + 0xAA4);
            }
            angles[0] = position;
        }
        goto publish;
    }
    if ((uint8)sub_8001C960(0) && r_u32(0x801191F4) == 5)
        goto heading;
    mode = r_u32(0x801191EC);
    if (!mode)
        goto configured_angles;
    selection = r_u32(0x801191F0);
    if (selection == 3 || selection == 1)
        goto configured_angles;
    if (old_mode == new_mode)
        goto heading;

    sub_800189FC(r_u32(0x80115D84), 0, 2, 1);
    camera = r_u32(0x80115D84);
    use_current = r_u8(0x8011921A);
    for (index = 0; index < 4; ++index)
        target[index] = r_u32(camera + 0xD1C + index * 4);
    if (use_current)
    {
        sub_800189FC(r_u32(0x80115D84), 0, 1, 1);
        camera = r_u32(0x80115D84);
        for (index = 0; index < 4; ++index)
            reference[index] = r_u32(camera + 0xD1C + index * 4);
    }
    else
    {
        camera = r_u32(0x80115D84);
        active = r_u32(camera + 0x580);
        reference[0] = r_u32(camera + 0x5B8);
        // reject unproduced interpolation coordinates
        sf_camera_interpolation_vector_required(active, 0x580);
        reference[1] = r_u32(camera + 0x5BC);
        reference[2] = r_u32(camera + 0x5C0);
        reference[3] = r_u32(camera + 0x5C4);
    }
    direction[0] = target[0] - reference[0];
    direction[2] = target[2] - reference[2];
    direction[1] = target[1] - reference[1];
    angles[1] = ratan2((sint32)direction[0], (sint32)direction[2]);
    sf_vector_integer_pitch_native(direction, &pitch);
    angles[0] = pitch;
    camera = r_u32(0x80115D84);
    angles[2] = 0;
    active = r_u32(camera + 0x94C);
    desired[0] = r_u32(camera + 0x984);
    sf_camera_interpolation_vector_required(active, 0x94C);
    desired[1] = r_u32(camera + 0x988);
    desired[2] = r_u32(camera + 0x98C);
    desired[3] = r_u32(camera + 0x990);
    camera = r_u32(0x80115D84);
    active = r_u32(camera + 0x94C);
    current[0] = r_u32(camera + 0x954);
    sf_camera_interpolation_vector_required(active, 0x94C);
    current[1] = r_u32(camera + 0x958);
    current[2] = r_u32(camera + 0x95C);
    current[3] = r_u32(camera + 0x960);
    for (index = 0; index < 3; ++index)
    {
        step = (sint32)(desired[index] - current[index]) / 256;
        desired[index] = current[index] + step;
    }
    for (index = 0; index < 3; ++index)
    {
        error[index] = angles[index] - desired[index];
        if ((sint32)error[index] >= 2049)
            error[index] -= 4096;
        else if ((sint32)error[index] < -2048)
            error[index] += 4096;
    }
    camera = r_u32(0x80115D84);
    active = r_u32(camera + 0xBD4);
    lens = r_u32(camera + 0xC0C);
    if (active)
    {
        // keep the lens reads without overwriting saved registers
        (void)r_u32(camera + 0xC10);
        (void)r_u32(camera + 0xC14);
        (void)r_u32(camera + 0xC18);
    }
    mode = r_u32(0x801191EC);
    yaw_limit = 0;
    if (mode == 12)
        yaw_limit = (sint32)(lens * 7) / 50;
    else if (mode == 2 || mode == 5)
    {
        disable_limit = 0;
        actor = r_u32(0x80119194);
        if (actor)
        {
            control = r_u32(actor + 20);
            if (control && r_s16(control) >= 0 && (r_u32(control + 4) & 2))
            {
                other = r_u32(0x80119198);
                if (other && r_u8(other + 34) == 2)
                    disable_limit = !(r_u32(r_u32(other + 20) + 4) & 0x20);
            }
        }
        if (!disable_limit)
            yaw_limit = (sint32)(lens * 3) / 8;
    }
    if ((sint32)error[1] < yaw_limit)
    {
        if ((sint32)(0 - (uint32)yaw_limit) < (sint32)error[1])
            angles[1] = desired[1];
        else
            angles[1] = desired[1] + error[1] + (uint32)yaw_limit;
    }
    else
        angles[1] = desired[1] + error[1] - (uint32)yaw_limit;
    mode = r_u32(0x801191EC);
    if (mode - 11 < 2)
    {
        pitch_upper = 0;
        pitch_lower = 0;
    }
    else if (mode == 5)
    {
        pitch_upper = (sint32)lens / 4;
        pitch_lower = (sint32)(0 - lens) / 4;
    }
    else
    {
        pitch_upper = (sint32)((0 - lens) * 3) / 64;
        pitch_lower = (sint32)(0 - lens) / 8;
    }
    if ((sint32)error[0] < pitch_upper)
    {
        if (pitch_lower < (sint32)error[0])
            angles[0] = desired[0];
        else
            angles[0] = desired[0] + error[0] - (uint32)pitch_lower;
    }
    else
        angles[0] = desired[0] + error[0] - (uint32)pitch_upper;
    goto publish;

configured_angles:
    camera = r_u32(0x80115D84);
    active = r_u32(camera + 0x94C);
    angles[0] = r_u32(camera + 0x984);
    if (active)
    {
        angles[1] = r_u32(camera + 0x988);
        angles[2] = r_u32(camera + 0x98C);
        angles[3] = r_u32(camera + 0x990);
    }
    goto adjust;

heading:
    sub_800189FC(r_u32(0x80115D84), 0, 1, 7);
    camera = r_u32(0x80115D84);
    for (index = 0; index < 4; ++index)
        direction[index] = r_u32(camera + 0xD1C + index * 4);
    angles[1] = ratan2((sint32)direction[0], (sint32)direction[2]);
    sf_vector_integer_pitch_native(direction, &pitch);
    angles[0] = pitch;
    angles[2] = 0;
adjust:
    sf_camera_angle_adjust_native(angles);
publish:
    orientation[0] = 1;
    orientation[1] = 1;
    orientation[2] = 0;
    camera = r_u32(0x80115D84);
    for (index = 0; index < 4; ++index)
        w_u32(camera + 0xD1C + index * 4, angles[index]);
    camera = r_u32(0x80115D84);
    for (index = 0; index < 4; ++index)
        w_u32(camera + 0xD30 + index * 4, orientation[index]);
    camera = r_u32(0x80115D84);
    w_u8(camera + 0xD40, 0);
    sub_80018994(r_u32(0x80115D84), 1, 6, 1);
    return 1;
}

// FUNCTION_MARKER 0x8001F1B8u 0x8001f1b8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint16 sf_1f1b8_matrix_half(uint32 chain, uint32 offset)
{
    return r_u16(r_u32(r_u32(chain)) + offset);
}

static sint32 sf_1f1b8_half_negative(sint32 value)
{
    sint32 magnitude = (sint32)(0u - (uint32)value);
    return (sint32)(0u - (uint32)(magnitude >> 1));
}

sint32 sub_8001F1B8(void)
{
    FUNCTION_MARKER(0x8001F1B8, "SCUS_942.40");
    uint32 camera = r_u32(0x80115D84);
    uint32 offset[3], position[3], model, node, had_nodes, axis;
    uint8 sign_y, sign_z;
    sint32 result;
    offset[0] = r_u32(0x800101D0);
    offset[1] = r_u32(0x800101D4);
    offset[2] = r_u32(0x800101D8);
    (void)r_u32(0x800101DC);
    position[0] = r_u32(r_u32(r_u32(camera)) + 20);
    position[1] = r_u32(r_u32(r_u32(camera)) + 24);
    model = r_u32(r_u32(camera));
    node = r_u32(0x80119238);
    position[2] = r_u32(model + 28);
    position[1] = 0 - position[1];
    had_nodes = node != 0;
    while (node)
    {
        uint32 effect = r_u32(node);
        uint32 duration = r_u32(effect + 4);
        uint32 next = r_u32(node + 8);
        uint16 rotation[9];
        sint32 basis[3], sideways[3], projected[3], lateral[3];
        uint32 amplitude[3], original_amplitude[3], target, factor;
        uint32 value, following, random_value;
        if (!duration)
        {
            value = sub_800C6D4C(r_s32(effect + 12), 3481);
            following = r_u32(effect + 16);
            w_u32(effect + 12, value);
            value = sub_800C6D4C((sint32)following, 3481);
            following = r_u32(effect + 20);
            w_u32(effect + 16, value);
            w_u32(effect + 20, sub_800C6D4C((sint32)following, 3481));
        }
        camera = r_u32(0x80115D84);
        for (axis = 0; axis < 9; ++axis)
            rotation[axis] = sf_1f1b8_matrix_half(camera, 2 * axis);
        basis[0] = (sint16)rotation[0];
        basis[1] = (sint16)(uint16)(0 - rotation[3]);
        basis[2] = (sint16)rotation[6];
        sideways[0] = -basis[2];
        sideways[1] = 0;
        sideways[2] = basis[0];
        random_value = randPSX();
        value = (uint32)r_s8(0x80119390) * r_u32(effect + 12);
        amplitude[0] = (sint32)(value * (random_value % 4096)) / 4096;
        amplitude[1] = (uint32)r_s8(0x80119391) * r_u32(effect + 16);
        random_value = randPSX();
        value = (uint32)r_s8(0x80119392) * r_u32(effect + 20);
        amplitude[2] = (sint32)(value * (random_value % 4096)) / 4096;
        for (axis = 0; axis < 3; ++axis)
            original_amplitude[axis] = amplitude[axis];
        target = r_u32(effect + 28);
        if (target)
        {
            uint32 target_x = r_u32(target + 20);
            uint32 target_y = r_u32(r_u32(effect + 28) + 24);
            uint32 dx = target_x - position[0];
            uint32 target_z = r_u32(r_u32(effect + 28) + 28);
            uint32 dy = (0 - target_y) - position[1];
            uint32 dz = target_z - position[2];
            uint32 largest, second, third, temporary, distance;
            largest = (sint32)dx < 0 ? 0 - dx : dx;
            second = (sint32)dy < 0 ? 0 - dy : dy;
            third = (sint32)dz < 0 ? 0 - dz : dz;
            if ((sint32)largest < (sint32)second)
            {
                temporary = largest;
                largest = second;
                second = temporary;
            }
            if ((sint32)largest < (sint32)third)
            {
                temporary = largest;
                largest = third;
                third = temporary;
            }
            distance = largest + (uint32)((sint32)(second + third) >> 2);
            factor = (sint32)(distance + 256) < 4097 ? 3840 - distance : 0;
            for (axis = 0; axis < 3; ++axis)
                amplitude[axis] = sub_800C6D4C((sint32)amplitude[axis], (sint32)factor);
        }
        for (axis = 0; axis < 3; ++axis)
            projected[axis] = sub_800C6D4C(basis[axis], (sint32)amplitude[0]);
        for (axis = 0; axis < 3; ++axis)
            projected[axis] = projected[axis] < 0 ? sf_1f1b8_half_negative(projected[axis]) : projected[axis] >> 1;
        if (!projected[0] && (sint32)original_amplitude[0] > 0)
        {
            sint32 product = (uint32)basis[0] * original_amplitude[0];
            projected[0] = product > 0 ? 1 : product >> 31;
        }
        if (!projected[2] && (sint32)original_amplitude[0] < 0)
        {
            sint32 product = (uint32)basis[2] * original_amplitude[0];
            projected[2] = product > 0 ? 1 : product >> 31;
        }
        for (axis = 0; axis < 3; ++axis)
            lateral[axis] = sub_800C6D4C(sideways[axis], (sint32)amplitude[2]);
        for (axis = 0; axis < 3; ++axis)
            lateral[axis] = lateral[axis] < 0 ? sf_1f1b8_half_negative(lateral[axis]) : lateral[axis] >> 1;
        if (!lateral[0] && (sint32)original_amplitude[2] < 0)
        {
            sint32 product = (uint32)basis[0] * original_amplitude[2];
            lateral[0] = product > 0 ? 1 : product >> 31;
        }
        if (!lateral[2] && (sint32)original_amplitude[2] > 0)
        {
            sint32 product = (uint32)basis[2] * original_amplitude[2];
            lateral[2] = product > 0 ? 1 : product >> 31;
        }
        value = (sint32)amplitude[1] < 0 ? sf_1f1b8_half_negative((sint32)amplitude[1]) : (sint32)amplitude[1] >> 1;
        if (!value)
            value = (sint32)original_amplitude[1] > 0;
        offset[0] += (uint32)projected[0] + (uint32)lateral[0];
        offset[1] += value;
        offset[2] += (uint32)projected[2] + (uint32)lateral[2];
        duration = r_u32(effect + 4);
        if ((sint32)duration > 0)
            w_u32(effect + 4, duration - 1);
        if (!r_u32(effect + 4) && !r_u32(effect + 12) && !r_u32(effect + 16) && !r_u32(effect + 20))
        {
            w_u8(effect, 0);
            sub_800DE6E0(0x80119238, node);
        }
        node = next;
    }
    position[0] += offset[0];
    position[1] += offset[1];
    camera = r_u32(0x80115D84);
    position[2] += offset[2];
    model = r_u32(r_u32(camera));
    if (!r_u32(model + 32))
    {
        w_u32(model + 20, position[0]);
        w_u32(r_u32(r_u32(camera)) + 24, 0 - position[1]);
        w_u32(r_u32(r_u32(camera)) + 28, position[2]);
    }
    else
        sf_model_set_position_native(model, 0, position);
    if (had_nodes)
    {
        sint32 length, intensity;
        for (axis = 0; axis < 3; ++axis)
            offset[axis] *= 2816;
        sf_vector_length_native(offset, &length);
        intensity = sub_800EA904(length);
        if (intensity < 57)
            intensity = 56;
        else if (intensity >= 256)
            intensity = 255;
        sub_800D85BC(1, (uint8)intensity, 2);
    }
    w_u8(0x80119390, 0 - r_u8(0x80119390));
    sign_y = r_u8(0x80119391);
    sign_z = r_u8(0x80119392);
    result = -(sint32)sign_y;
    w_u8(0x80119391, result);
    w_u8(0x80119392, 0 - sign_z);
    return result;
}
