#include "game_draft.h"
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

static uint32 sf_roll_truncate_ae84(uint32 value, uint32 shift)
{
    if ((sint32)value < 0)
        return 0u - (uint32)((sint32)(0u - value) >> shift);
    return value >> shift;
}

static uint32 sf_roll_wrap_ae84(uint32 value)
{
    if ((sint32)value > 2048)
        return value - 4096u;
    if ((sint32)value < -2048)
        return value + 4096u;
    return value;
}

sint32 sub_8004AE84(sint32 a1)
{
    FUNCTION_MARKER(0x8004AE84u, "SCUS_942.40");
    uint32 actor = (uint32)a1;
    uint32 increments[4], steps[3], angles[3], vector[4];
    uint32 index, body, definition, roll, target, delta, result;
    sint32 length;

    for (index = 0u; index < 4u; ++index)
        increments[index] = r_u32(0x80011F30u + index * 4u);
    for (index = 0u; index < 3u; ++index)
    {
        body = r_u32(actor + 12u);
        steps[index] = sf_roll_truncate_ae84(r_u32(body + 208u + index * 4u), 12u);
    }
    for (index = 0u; index < 3u; ++index)
    {
        body = r_u32(actor + 12u);
        angles[index] = sf_roll_wrap_ae84(r_u32(body + 192u + index * 4u) + steps[index]);
    }
    roll = angles[2] << 12u;
    definition = r_u32(actor + 16u);
    if (!(r_u32(definition) & 8u) || r_u8(definition + 8u) != 1u)
        goto damp;
    body = r_u32(actor + 12u);
    if (r_u32(body + 404u) & 0x100u)
        goto damp;
    for (index = 0u; index < 4u; ++index)
        vector[index] = r_u32(body + 32u + index * 4u);
    vector[1] = 0u;
    sf_vector_length_native(vector, &length);
    if ((sint32)roll > 326223)
    {
        if (length < 13089)
            goto damp;
    }
    else if (length <= 45856)
        goto damp;
    body = r_u32(actor + 12u);
    for (index = 0u; index < 4u; ++index)
        vector[index] = r_u32(body + 160u + index * 4u);
    target = (0u - vector[1]) << 2u;
    if ((sint32)target > 792257)
        target = 792257u;
    else if ((sint32)target < -792257)
        target = 0u - 792257u;
    delta = sf_roll_truncate_ae84(target - roll, 3u);
    goto apply;

damp:
    if ((sint32)roll < 0)
        delta = (uint32)((sint32)(0u - roll) >> 1u);
    else
        delta = 0u - (roll >> 1u);
apply:
    body = r_u32(actor + 12u);
    result = r_u32(body + 208u);
    w_u32(body + 208u, result + increments[0]);
    body = r_u32(actor + 12u);
    result = r_u32(body + 212u);
    w_u32(body + 212u, result + increments[1]);
    body = r_u32(actor + 12u);
    result = r_u32(body + 216u) + delta;
    w_u32(body + 216u, result);
    return (sint32)result;
}

sint32 sub_8005A2B0(sint32 a1)
{
    uint32 actor = (uint32)a1, state, control, player, value, limit;
    uint32 record, position, reference[4];
    sint32 result = 0, distance, target, range, angle;
    sint32 direction[3];
    sint32 native_reference = 0;
    FUNCTION_MARKER(0x8005A2B0u, "SCUS_942.40");
    state = r_u32(actor + 28u);
    sub_8003320C(a1, 0);
    limit = r_u32(0x801169D0u);
    distance = r_s16(state + 44u);
    if (distance >= (sint32)(limit - 160u))
    {
        if (!(r_u32(state + 32u) & 1u))
            goto finish;
        target = r_s16(r_u32(actor + 20u));
        player = r_u32(0x80116AB0u);
        if ((uint32)target == player)
            goto finish;
    }
    control = r_u32(actor + 20u);
    player = r_u32(0x80116AB0u);
    target = r_s16(control);
    if ((uint32)target == player && r_u32(0x8012F9B8u) && distance < 2560)
    {
        value = r_u32(control + 4u);
        result = 1;
        if (value & 2u)
            goto finish;
    }
    if (r_u8(state + 72u))
    {
        range = (sint32)(r_u32(0x801169D0u) - 160u);
        angle = 1934;
    }
    else
    {
        angle = 682;
        if (r_s16(0x80130C88u) == 18)
            range = 1184;
        else
        {
            limit = r_u32(0x801169D0u);
            value = (limit - 160u) * 6u;
            range = (sint32)(limit - ((uint32)((sint32)value >> 4) + 160u));
        }
    }
    if (r_u8(state + 72u) != 2u)
    {
        direction[0] = r_s16(r_u32(r_u32(actor + 8u) + 12u) + 4u);
        direction[1] = r_s16(r_u32(r_u32(actor + 8u) + 12u) + 10u);
        direction[2] = r_s16(r_u32(r_u32(actor + 8u) + 12u) + 16u);
        direction[1] = 0;
    }
    else
    {
        target = r_s16(r_u32(actor + 20u));
        player = r_u32(0x80116AB0u);
        if ((uint32)target == player)
        {
            value = r_u32(state + 16u);
            direction[0] = (sint32)(value - r_u32(0x8011E660u));
            value = r_u32(state + 20u);
            direction[1] = (sint32)(value - r_u32(0x8011E664u));
            value = r_u32(state + 24u);
            direction[2] = (sint32)(value - r_u32(0x8011E668u));
        }
        else if (target < 0)
        {
            direction[0] = r_s16(r_u32(r_u32(r_u32(actor + 8u) + 24u)) + 4u);
            direction[1] = r_s16(r_u32(r_u32(r_u32(actor + 8u) + 24u)) + 10u);
            direction[2] = r_s16(r_u32(r_u32(r_u32(actor + 8u) + 24u)) + 16u);
            direction[0] = -direction[0];
            direction[1] = -direction[1];
            direction[2] = -direction[2];
        }
        else
        {
            record = r_u32(0x80115CCCu) + 76u * (uint32)target;
            position = r_u32(r_u32(record + 52u) + 12u);
            value = r_u32(0x8011E660u);
            direction[0] = (sint32)(r_u32(position) - value);
            position = r_u32(r_u32(record + 52u) + 12u);
            value = r_u32(0x8011E664u);
            direction[1] = (sint32)(r_u32(position + 4u) - value);
            position = r_u32(r_u32(record + 52u) + 12u);
            value = r_u32(0x8011E668u);
            direction[2] = (sint32)(r_u32(position + 8u) - value);
            position = r_u32(r_u32(record + 52u) + 12u);
            reference[0] = r_u32(position);
            reference[1] = r_u32(position + 4u);
            reference[2] = r_u32(position + 8u);
            reference[3] = r_u32(position + 12u);
            native_reference = 1;
        }
    }
    sf_vector_normalize_native(direction);
    target = r_s16(actor + 2u);
    if (native_reference)
        result = sf_actor_view_native(target, 0x8011E660u, direction, range, angle, reference);
    else
        result = sf_actor_view_guest_native(target, 0x8011E660u, direction, range, angle, 0x8011E650u);
finish:
    if (result)
    {
        if (!(r_u32(r_u32(actor + 20u) + 4u) & 2u))
            return 0;
        sub_80059F4C(actor);
    }
    return result;
}

static sint32 sf_bounds_mesh_values(uint32 output, uint32 a2, sint32 a3, sint8 a4, uint8 *native_output)
{
    uint32 minimum[4];
    uint32 maximum[4];
    sint32 extent[3];
    sint32 chosen;
    uint32 amount;
    uint32 face;
    uint32 corner;
    uint32 vertex;
    uint32 radius;
    minimum[0] = r_u32(a2);
    minimum[1] = r_u32(a2 + 4u);
    minimum[2] = r_u32(a2 + 8u);
    minimum[3] = r_u32(a2 + 12u);
    maximum[0] = r_u32(a2 + 16u);
    maximum[1] = r_u32(a2 + 20u);
    maximum[2] = r_u32(a2 + 24u);
    maximum[3] = r_u32(a2 + 28u);
    if (!a3 || a3 == 666)
    {
        extent[0] = (sint32)(maximum[0] - minimum[0]);
        extent[1] = (sint32)(maximum[1] - minimum[1]);
        extent[2] = (sint32)(maximum[2] - minimum[2]);
        chosen = extent[0];
        if (chosen < extent[1])
            chosen = extent[1];
        if (chosen < extent[2])
            chosen = extent[2];
        radius = a3 ? (uint32)chosen : (uint32)(chosen >> 1);
        if (native_output)
        {
            uint16 value = (uint16)(radius + 160u);
            memcpy(native_output + 10u, &value, sizeof(value));
        }
        else
            w_u16(output + 10u, (uint16)(radius + 160u));
    }
    else
    {
        amount = (uint32)a3;
        if (a3 < 0)
        {
            extent[0] = (sint32)(maximum[0] - minimum[0]);
            extent[1] = (sint32)(maximum[1] - minimum[1]);
            extent[2] = (sint32)(maximum[2] - minimum[2]);
            amount = 0u - amount;
            if (a4)
                maximum[1] += 160u;
            if (maximum[1] == 166u)
                chosen = extent[1];
            else
            {
                chosen = extent[0];
                if (extent[1] < chosen)
                    chosen = extent[1];
                if (extent[2] < chosen)
                    chosen = extent[2];
            }
        }
        if (a3 > 0 || chosen == extent[0])
        {
            maximum[0] += amount;
            minimum[0] -= amount;
        }
        if (a3 > 0 || chosen == extent[1])
        {
            maximum[1] += amount;
            minimum[1] -= amount;
        }
        if (a3 > 0 || chosen == extent[2])
        {
            maximum[2] += amount;
            minimum[2] -= amount;
        }
    }
    if (native_output)
    {
        uint32 value = 128u;
        memcpy(native_output, &value, sizeof(value));
        value = 0u;
        memcpy(native_output + 68u, &value, sizeof(value));
    }
    else
    {
        w_u32(output, 128u);
        w_u32(output + 68u, 0u);
    }
    for (face = 0u; face < 2u; ++face)
    {
        for (corner = 0u; corner < 4u; ++corner)
        {
            vertex = output + 4u + 8u * ((face ? 0u : 4u) + corner);
            if (native_output)
            {
                uint16 xyz[3];
                xyz[0] = (uint16)((corner & 1u) ? maximum[0] : minimum[0]);
                xyz[1] = (uint16)(face ? maximum[1] : minimum[1]);
                xyz[2] = (uint16)((corner & 2u) ? maximum[2] : minimum[2]);
                memcpy(native_output + vertex, xyz, sizeof(xyz));
            }
            else
            {
                w_u16(vertex, (uint16)((corner & 1u) ? maximum[0] : minimum[0]));
                w_u16(vertex + 2u, (uint16)(face ? maximum[1] : minimum[1]));
                w_u16(vertex + 4u, (uint16)((corner & 2u) ? maximum[2] : minimum[2]));
            }
        }
    }
    return (sint32)maximum[2];
}

sint32 sub_80076630(sint32 a1, uint32 a2, sint32 a3, sint8 a4)
{
    FUNCTION_MARKER(0x80076630u, "SCUS_942.40");
    return sf_bounds_mesh_values((uint32)a1, a2, a3, a4, NULL);
}

void sf_bounds_mesh_guest_native(uint8 geometry[72], uint32 bounds, sint32 amount, sint8 option)
{
    sf_bounds_mesh_values(0, bounds, amount, option, geometry);
}

sint32 sub_80088ACC(uint32 entity, uint8 current_position)
{
    FUNCTION_MARKER(0x80088ACC, "SCUS_942.40");
    uint32 state = 0;
    uint32 body;
    uint32 descriptor;
    uint32 kind;
    uint32 owner;
    uint32 table;
    uint32 record;
    uint32 flags;
    uint32 value;
    uint32 first_y;
    uint32 second_y;
    if (entity)
    {
        body = r_u32(entity + 12);
        if (body)
            state = r_u32(body + 416);
    }
    descriptor = r_u32(entity + 16);
    kind = r_u8(descriptor + 8);
    if (kind == 8)
    {
        value = r_u8(entity + 34);
        if (value - 1 < 2)
        {
            owner = r_u32(entity + 8);
            record = r_u32(owner + 16);
            flags = r_u32(record + 40);
            if (flags & 0x400000)
            {
                flags = r_u8(owner + 8);
                if (!(flags & 0x10))
                {
                    body = r_u32(entity + 12);
                    if (body && state && r_u32(state) == 1)
                    {
                        record = r_u32(state + 8);
                        if (record)
                        {
                            uint32 route = r_u32(record + 60);
                            if (route == 8 || route == 2)
                            {
                                table = r_u32(owner + 24);
                                record = r_u32(table + 4 * route);
                                r_u32(record + 20);
                                record = r_u32(state + 8);
                                owner = r_u32(entity + 8);
                                route = r_u32(record + 60);
                                table = r_u32(owner + 24);
                                record = r_u32(table + 4 * route);
                                first_y = r_u32(record + 24);
                                record = r_u32(state + 8);
                                owner = r_u32(entity + 8);
                                route = r_u32(record + 60);
                                table = r_u32(owner + 24);
                                record = r_u32(table + 4 * route);
                                r_u32(record + 28);
                                return 0 - first_y - 212;
                            }
                        }
                    }
                }
            }
        }
        record = r_u32(r_u32(r_u32(entity + 8) + 24) + 32);
        r_u32(record + 20);
        record = r_u32(r_u32(r_u32(entity + 8) + 24) + 32);
        first_y = r_u32(record + 24);
        record = r_u32(r_u32(r_u32(entity + 8) + 24) + 32);
        r_u32(record + 28);
        first_y = 0 - first_y;
        record = r_u32(r_u32(r_u32(entity + 8) + 24) + 32);
        r_u32(record + 20);
        record = r_u32(r_u32(r_u32(entity + 8) + 24) + 32);
        second_y = r_u32(record + 24);
        record = r_u32(r_u32(r_u32(entity + 8) + 24) + 32);
        r_u32(record + 28);
        second_y = 0 - second_y;
        value = (sint32)first_y < (sint32)second_y ? second_y : first_y;
        return value - 212;
    }
    body = r_u32(entity + 12);
    {
        uint32 ground = r_u32(body + 300);
        uint32 y;
        r_u32(body + 268);
        y = r_u32(body + 272);
        r_u32(body + 276);
        r_u32(body + 280);
        y -= 9;
        descriptor = r_u32(entity + 16);
        flags = r_u32(descriptor);
        if (!(flags & 0x9000))
        {
            kind = r_u8(descriptor + 8);
            if (kind != 4 && kind != 10 && !(flags & 0x800000))
            {
                body = r_u32(entity + 12);
                value = r_u32(body + 404);
                if (!(value & 0x100) && ground != 0x80000001 && (sint32)(y - ground) < 65)
                {
                    if (!state)
                        return ground;
                    if (r_u32(state) != 1)
                        return ground;
                }
            }
        }
        if (current_position)
            return y;
    }
    body = r_u32(entity + 12);
    r_u32(body);
    value = r_u32(body + 4);
    r_u32(body + 8);
    r_u32(body + 12);
    return value - 105;
}

sint32 sub_8005F834(void)
{
    uint32 frame, previous_frame, seen = 0u, neighbors, scan, count = 0u;
    uint32 group_table, settings, index, stop, step, neighbor, group, entries;
    uint32 position, entry, record, bit, flags, remaining, value;
    sint32 group_limit, current_group, identity;
    FUNCTION_MARKER(0x8005F834u, "SCUS_942.40");
    if (r_s16(0x801167A4u) >= 0)
    {
        frame = r_u32(0x80116A88u);
        previous_frame = r_u32(0x801167A8u);
        if (frame - previous_frame < 21u)
            return 0;
    }
    group_limit = r_s32(0x801169B0u);
    current_group = r_s16(0x80116946u);
    group_table = r_u32(0x80116994u);
    settings = r_u32(0x80116A60u);
    neighbors = settings + 15u * (uint32)current_group + 144u;
    scan = neighbors;
    for (;;)
    {
        value = r_u8(scan);
        if ((sint32)value >= group_limit)
            break;
        ++scan;
        if (group_table + 60u * value == 0u)
            break;
        ++count;
    }
    if (r_u8(0x80116B64u) & 1u)
    {
        index = count - 1u;
        stop = 0xFFFFFFFEu;
        step = 0xFFFFFFFFu;
    }
    else
    {
        index = 0xFFFFFFFFu;
        stop = count;
        step = 1u;
    }
    if (index == stop)
        return 0;
    neighbor = neighbors + index;
    do
    {
        if (index == 0xFFFFFFFFu)
        {
            current_group = r_s16(0x80116946u);
            group_limit = r_s32(0x801169B0u);
            group = 0u;
            if (current_group < group_limit && current_group >= 0)
                group = r_u32(0x80116994u) + 60u * (uint32)current_group;
            identity = r_s16(0x80116946u);
        }
        else
        {
            value = r_u8(neighbor);
            group_limit = r_s32(0x801169B0u);
            group = 0u;
            if ((sint32)value < group_limit)
                group = r_u32(0x80116994u) + 60u * value;
            identity = r_u8(neighbor);
        }
        if (group == 0u)
            return 0;
        entries = r_u32(0x80116B10u) + 8u * (uint32)identity;
        position = 0u;
        if (r_s32(entries) > 0)
        {
            do
            {
                if (r_u8(0x80116B64u) & 1u)
                {
                    value = r_u32(entries);
                    entry = r_u32(entries + 4u);
                    identity = r_u8(entry + value - position - 1u);
                }
                else
                {
                    entry = r_u32(entries + 4u);
                    identity = r_u8(entry + position);
                }
                bit = 1u << ((uint32)identity & 31u);
                if (!(seen & bit))
                {
                    record = r_u32(0x80116ADCu) + 16u * (uint32)identity;
                    flags = r_u16(record);
                    seen |= bit;
                    if (flags & 0x8000u)
                    {
                        if (!(flags & 0x4000u))
                            goto next_entry;
                    }
                    else
                    {
                        if (!r_u8(0x801169FCu) || !(flags & 0x7FFu))
                            goto next_entry;
                        if (r_u8(0x80116B90u))
                            goto next_entry;
                    }
                    if (!sub_8005F58C(identity))
                        goto next_entry;
                    flags = r_u16(record);
                    remaining = (flags - 1u) & 0x7FFu;
                    flags = (flags & 0xF800u) | remaining;
                    w_u16(record, flags);
                    if (remaining == 0u)
                    {
                        if (flags & 0x8000u)
                            sub_8005FCD0(identity);
                        else
                            w_u16(record, flags & 0xBFFFu);
                    }
                    value = r_u8(0x80116B64u);
                    w_u8(0x80116B64u, value + 1u);
                    return 1;
                }
            next_entry:
                ++position;
            } while ((sint32)position < r_s32(entries));
        }
        index += step;
        neighbor += step;
    } while (index != stop);
    return 0;
}

sint32 sub_800184BC(uint32 object, uint32 descriptor, uint32 defaults)
{
    uint8 success = 1, set_result, get_result;
    uint32 previous, record, field, initial, slot, form, mode, value;
    uint32 old_value, current_value, fallback, selector, source;
    FUNCTION_MARKER(0x800184BC, "SCUS_942.40");
    if (defaults)
        w_u32(object + 3396, defaults);
    else
        success = r_u32(object + 3396) != 0;
    if (!success)
        return 0;
    previous = r_u32(object + 8);
    w_u32(object + 8, descriptor);
    for (slot = 0; slot < 9; ++slot)
    {
        record = object + 432 + 324 * slot;
        field = r_u32(object + 8) + 12 + 28 * slot;
        initial = r_u32(object + 3396) + 8 + 48 * slot;
        if (!record || !initial || !field)
        {
            success = 0;
            continue;
        }
        w_u8(record, r_u8(field));
        w_u32(record + 4, r_u32(field + 4));
        mode = r_u32(field + 8);
        form = r_u32(record + 4);
        w_u32(record + 8, mode);
        w_u32(record + 188, 0x80000001);
        w_u32(record + 156, 0x80000001);
        if (form)
        {
            w_u32(record + 192, 0x80000001);
            w_u32(record + 160, 0x80000001);
            w_u32(record + 196, 0x80000001);
            w_u32(record + 164, 0x80000001);
        }
        w_u32(record + 204, 0x7FFFFFFF);
        w_u32(record + 172, 0x7FFFFFFF);
        if (form)
        {
            w_u32(record + 208, 0x7FFFFFFF);
            w_u32(record + 176, 0x7FFFFFFF);
            w_u32(record + 212, 0x7FFFFFFF);
            w_u32(record + 180, 0x7FFFFFFF);
        }
        sub_800C6E48(record + 220, initial, 12);
        sub_800C6E48(record + 268, initial, 12);
        if (r_u32(record + 4))
        {
            w_u32(record + 140, 0);
            w_u32(record + 144, 0);
            w_u32(record + 148, 0);
        }
        else
            w_u32(record + 140, 0);
    }
    if (!success)
        return 0;
    if (r_u8(object + 2052) == 1)
    {
        value = r_u32(r_u32(object + 3396));
        w_u8(object + 3392, 1);
        w_u32(object + 3356, value);
        sub_80018994(object, 1, 5, 1);
    }
    for (slot = 0; slot < 9; ++slot)
    {
        field = r_u32(object + 8) + 12 + 28 * slot;
        selector = r_u32(field + 16);
        record = object + 432 + 324 * slot;
        if (selector < 2)
            set_result = sub_80018994(object, 0, r_u32(field + 12), selector);
        else
            set_result = 0;
        source = r_u32(field + 20);
        old_value = r_u32(object + 3372);
        get_result = 0;
        if (source != 0xFFFFFFFF)
        {
            selector = r_u32(field + 24);
            if (selector != 0xFFFFFFFF)
                get_result = sub_800189FC(object, 0, source, selector);
        }
        current_value = r_u32(object + 3372);
        fallback = r_u32(object + 3352);
        if (set_result == 1)
            w_u32(record + 316, old_value);
        else if (get_result == 1 && r_u32(field + 24))
            w_u32(record + 316, current_value);
        else
            w_u32(record + 316, 0);
        if (get_result == 1 && r_u32(field + 24) == 0)
            w_u32(record + 320, fallback);
        else
            w_u32(record + 320, 0);
    }
    descriptor = r_u32(object + 8);
    if (descriptor != previous)
        return (uint8)sf_motion_setup_callback_native(r_u32(descriptor), object);
    return 1;
}

sint32 sub_8006DAE0(sint32 actor_address)
{
    uint32 actor = (uint32)actor_address;
    uint32 offset[3], pose[3], transformed[3], translated[4], delta[3];
    uint32 root, state, node, source;
    sint32 length;
    volatile uint32 unused_fourth;
    FUNCTION_MARKER(0x8006DAE0, "SCUS_942.40");
    offset[0] = r_u32(0x800122B4);
    offset[1] = r_u32(0x800122B8);
    offset[2] = r_u32(0x800122BC);
    unused_fourth = r_u32(0x800122C0);
    root = r_u32(actor + 12);
    state = r_u32(root + 416);
    pose[0] = r_u32(root);
    pose[1] = r_u32(root + 4);
    pose[2] = r_u32(root + 8);
    unused_fourth = r_u32(root + 12);
    translated[3] = 0; /* sf-animation-follow-private-position-fourth repair */
    node = r_u32(state + 36);
    if (node)
    {
        source = r_u32(node);
        sf_transform_position_guest_native(node + 4, source, 0, transformed);
        translated[0] = transformed[0] - pose[0] + offset[0];
        translated[1] = transformed[1] - pose[1] + offset[1];
        translated[2] = transformed[2] - pose[2] + offset[2];
        sub_80048420(node + 60);
        sf_motion_state_update_native(node + 60, translated);
        if (r_u32(r_u32(r_u32(actor + 12) + 416)) == 3)
        {
            source = r_u32(node + 124);
            delta[0] = source - r_u32(node + 60);
            source = r_u32(node + 128);
            delta[1] = source - r_u32(node + 64);
            source = r_u32(node + 132);
            delta[2] = source - r_u32(node + 68);
            sf_vector_length_native(delta, &length);
            if (length >= 17)
                sf_vector_rescale_guest_native(node + 140, 16, delta);
            translated[0] = r_u32(node + 60) + delta[0];
            translated[1] = r_u32(node + 64) + delta[1];
            translated[2] = r_u32(node + 68) + delta[2];
            sf_motion_state_update_native(node + 60, translated);
        }
    }
    node = r_u32(state + 52);
    if (node)
    {
        source = r_u32(r_u32(actor + 8) + 12);
        sf_transform_position_guest_native(node + 4, source, 0, transformed);
        translated[0] = transformed[0] - pose[0];
        translated[1] = transformed[1] - pose[1];
        translated[2] = transformed[2] - pose[2];
        sub_80048420(node + 60);
        sf_motion_state_update_native(node + 60, translated);
    }
    node = r_u32(state + 56);
    while (node)
    {
        if (node != r_u32(state + 36))
        {
            source = r_u32(node);
            sf_transform_position_guest_native(node + 4, source, 0, transformed);
            translated[0] = transformed[0] - pose[0] + offset[0];
            translated[1] = transformed[1] - pose[1] + offset[1];
            translated[2] = transformed[2] - pose[2] + offset[2];
            sub_80048420(node + 60);
            sf_motion_state_update_native(node + 60, translated);
        }
        node = r_u32(node + 372);
    }
    return 1;
}

sint32 sub_8006D708(sint32 actor_address)
{
    uint32 actor = (uint32)actor_address;
    uint32 state;
    uint32 node;
    uint32 active;
    uint32 selected;
    uint32 pose;
    uint32 position[4];
    uint32 rotation[4];
    uint32 index;
    FUNCTION_MARKER(0x8006D708u, "SCUS_942.40");
    state = r_u32(r_u32(actor + 12u) + 416u);
    sub_8006DAE0(actor_address);
    sub_8006DDEC(actor_address, 1u);
    node = r_u32(state + 36u);
    if (node != 0u && r_u32(r_u32(r_u32(actor + 12u) + 416u)) == 3u)
    {
        sint32 progress = r_s32(node + 364u);
        sint32 duration = r_s32(node + 368u);
        sub_800734E4(actor_address, 0, node, duration, progress, state + 64u);
    }
    node = r_u32(state + 52u);
    if (node != 0u)
    {
        sint32 progress = r_s32(node + 364u);
        sint32 duration = r_s32(node + 368u);
        sub_800734E4(actor_address, 0, node, duration, progress, state + 64u);
    }
    sub_800493F0(actor_address, 1, 0);
    if ((r_u8(r_u32(actor + 8u) + 10u) & 2u) != 0u)
        sub_80049690(actor_address, 1, 0);
    if (r_u32(r_u32(r_u32(actor + 12u) + 416u)) == 3u)
    {
        node = r_u32(state + 40u);
        if (node == 0u)
        {
            sub_8006DA20(actor_address, -1);
            node = r_u32(state + 40u);
        }
        w_u32(state + 36u, node);
        sub_8006DA20(actor_address, 0);
    }
    sub_8006DDEC(actor_address, 0u);
    pose = r_u32(actor + 12u);
    for (index = 0u; index < 4u; ++index)
        position[index] = r_u32(pose + 4u * index);
    pose = r_u32(actor + 12u);
    for (index = 0u; index < 4u; ++index)
        rotation[index] = r_u32(pose + 80u + 4u * index);
    selected = r_u32(state + 44u);
    if (selected == 0u)
        selected = r_u32(state + 36u);
    active = r_u32(state + 36u);
    if (selected == 0u)
        return 1;
    for (index = 0u; index < 3u; ++index)
        w_u32(selected + 316u + 4u * index, position[index] + r_u32(selected + 60u + 4u * index));
    w_u32(selected + 332u, rotation[0] + r_u32(selected + 140u));
    w_u32(selected + 336u, rotation[1] + r_u32(selected + 144u));
    {
        uint32 z = r_u32(selected + 148u);
        w_u32(selected + 348u, 0u);
        w_u32(selected + 352u, 0u);
        w_u32(selected + 356u, 0u);
        w_u32(selected + 340u, rotation[2] + z);
    }
    if (selected != r_u32(state + 44u))
    {
        w_u32(selected + 364u, 0u);
        w_u32(active + 364u, 0u);
    }
    else
    {
        sint32 duration = r_s32(active + 368u);
        sub_80096A90(actor_address, selected, 0x7FFFFFFF, duration, active + 364u);
    }
    if (r_u32(active + 364u) != 0u)
    {
        rotation[0] += r_u32(selected + 348u);
        rotation[1] += r_u32(selected + 352u);
        rotation[2] += r_u32(selected + 356u);
        pose = r_u32(actor + 12u);
        for (index = 0u; index < 4u; ++index)
            w_u32(pose + 80u + 4u * index, rotation[index]);
    }
    return 1;
}

static void sf_dc0b8_flip(uint32 matrix)
{
    uint32 xy = r_u16(matrix + 2);
    uint32 yz = r_u16(matrix + 10);
    w_u16(matrix + 2, (uint16)(0 - xy));
    uint32 yx = r_u16(matrix + 6);
    w_u16(matrix + 10, (uint16)(0 - yz));
    uint32 y = r_u32(matrix + 24);
    w_u16(matrix + 6, (uint16)(0 - yx));
    uint32 zy = r_u16(matrix + 14);
    w_u32(matrix + 24, 0 - y);
    w_u16(matrix + 14, (uint16)(0 - zy));
}

static sint32 sf_model_rotation_set_values(uint32 object, uint32 *native_object, uint32 reference, const sint16 rotation[3][3])
{
    /* private rotation cannot alias guest models or their parent links */
    MATRIX input;
    uint32 local, parent, row, column;
    if (!object && !native_object)
        return 24;
    for (row = 0u; row < 3u; ++row)
        for (column = 0u; column < 3u; ++column)
            input.m[row][column] = rotation[row][column];
    input.m[0][1] = (sint16)(0u - (uint16)input.m[0][1]);
    input.m[1][2] = (sint16)(0u - (uint16)input.m[1][2]);
    input.m[1][0] = (sint16)(0u - (uint16)input.m[1][0]);
    input.m[2][1] = (sint16)(0u - (uint16)input.m[2][1]);
    /* upper half of the packed SDK Z load is discarded by GTE */
    ((uint8 *)&input)[18] = 0;
    ((uint8 *)&input)[19] = 0;
    local = native_object ? native_object[8] : r_u32(object + 32u);
    if (local)
    {
        parent = r_u32(local + 32u);
        if (reference == parent)
        {
            w_u16(local, input.m[0][0]);
            for (uint32 index = 1u; index < 9u; ++index)
            {
                local = native_object ? native_object[8] : r_u32(object + 32u);
                w_u16(local + 2u * index, input.m[index / 3u][index % 3u]);
            }
        }
        else if (!parent)
        {
            MATRIX *left = (MATRIX *)psx_addr(reference, 20);
            MATRIX *destination = (MATRIX *)psx_addr(local, 20);
            if (!left || !destination)
                abort();
            MulMatrix0(left, &input, destination);
        }
        else
        {
            MATRIX product, transpose;
            if (reference)
            {
                MATRIX *left = (MATRIX *)psx_addr(reference, 20);
                if (!left)
                    abort();
                MulMatrix0(left, &input, &product);
                local = native_object ? native_object[8] : r_u32(object + 32u);
                parent = r_u32(local + 32u);
            }
            MATRIX *source = (MATRIX *)psx_addr(parent, 18);
            if (!source)
                abort();
            TransposeMatrix(source, &transpose);
            local = native_object ? native_object[8] : r_u32(object + 32u);
            parent = r_u32(local + 32u);
            transpose.t[0] = r_u32(parent + 20u);
            local = native_object ? native_object[8] : r_u32(object + 32u);
            parent = r_u32(local + 32u);
            transpose.t[1] = r_u32(parent + 24u);
            local = native_object ? native_object[8] : r_u32(object + 32u);
            parent = r_u32(local + 32u);
            transpose.t[2] = r_u32(parent + 28u);
            ((uint8 *)&transpose)[18] = 0;
            ((uint8 *)&transpose)[19] = 0;
            local = native_object ? native_object[8] : r_u32(object + 32u);
            MATRIX *destination = (MATRIX *)psx_addr(local, 20);
            if (!destination)
                abort();
            MulMatrix0(&transpose, reference ? &product : &input, destination);
        }
        local = native_object ? native_object[8] : r_u32(object + 32u);
        w_u8(local + 44u, 1u);
    }
    else if (reference)
    {
        MATRIX *left = (MATRIX *)psx_addr(reference, 20);
        MATRIX native_destination;
        MATRIX *destination = native_object ? &native_destination : (MATRIX *)psx_addr(object, 20);
        if (!left || !destination)
            abort();
        MulMatrix0(left, &input, destination);
        if (native_object)
            memcpy(native_object, &native_destination, 20);
    }
    else
    {
        for (uint32 index = 0u; index < 9u; ++index)
        {
            if (native_object)
                memcpy((uint8 *)native_object + 2u * index, &input.m[index / 3u][index % 3u], 2);
            else
                w_u16(object + 2u * index, input.m[index / 3u][index % 3u]);
        }
    }
    return 0;
}

sint32 sf_model_rotation_set_native(uint32 object, uint32 reference, const sint16 rotation[3][3])
{
    return sf_model_rotation_set_values(object, NULL, reference, rotation);
}

sint32 sf_local_model_rotation_native(uint32 transform[9], uint32 reference, const uint16 rotation[9])
{
    sint16 coefficients[3][3];
    for (uint32 index = 0; index < 9; ++index)
        coefficients[index / 3][index % 3] = (sint16)rotation[index];
    return sf_model_rotation_set_values(0, transform, reference, coefficients);
}

sint32 sub_800DC0B8(uint32 object, uint32 reference, uint32 input)
{
    FUNCTION_MARKER(0x800DC0B8, "SCUS_942.40");
    if (!object)
        return 24;
    sf_dc0b8_flip(input);
    uint32 local = r_u32(object + 32);
    if (local)
    {
        uint32 parent = r_u32(local + 32);
        if (reference == parent)
        {
            w_u16(local, r_u16(input));
            for (uint32 offset = 2; offset < 18; offset += 2)
            {
                local = r_u32(object + 32);
                w_u16(local + offset, r_u16(input + offset));
            }
        }
        else if (!parent)
        {
            MATRIX *left = (MATRIX *)psx_addr(reference, 20);
            MATRIX *right = (MATRIX *)psx_addr(input, 20);
            MATRIX *destination = (MATRIX *)psx_addr(local, 20);
            if (!left || !right || !destination)
                abort();
            MulMatrix0(left, right, destination);
        }
        else
        {
            MATRIX product;
            if (reference)
            {
                MATRIX *left = (MATRIX *)psx_addr(reference, 20);
                MATRIX *right = (MATRIX *)psx_addr(input, 20);
                if (!left || !right)
                    abort();
                MulMatrix0(left, right, &product);
                local = r_u32(object + 32);
                parent = r_u32(local + 32);
            }
            MATRIX transpose;
            MATRIX *source = (MATRIX *)psx_addr(parent, 18);
            if (!source)
                abort();
            TransposeMatrix(source, &transpose);
            local = r_u32(object + 32);
            parent = r_u32(local + 32);
            transpose.t[0] = r_u32(parent + 20);
            local = r_u32(object + 32);
            parent = r_u32(local + 32);
            transpose.t[1] = r_u32(parent + 24);
            local = r_u32(object + 32);
            parent = r_u32(local + 32);
            transpose.t[2] = r_u32(parent + 28);
            /* padding is discarded by the GTE rotation register */
            ((uint8 *)&transpose)[18] = 0;
            ((uint8 *)&transpose)[19] = 0;
            local = r_u32(object + 32);
            MATRIX *destination = (MATRIX *)psx_addr(local, 20);
            if (!destination)
                abort();
            if (reference)
                MulMatrix0(&transpose, &product, destination);
            else
            {
                MATRIX *right = (MATRIX *)psx_addr(input, 20);
                if (!right)
                    abort();
                MulMatrix0(&transpose, right, destination);
            }
        }
        local = r_u32(object + 32);
        w_u8(local + 44, 1);
    }
    else if (reference)
    {
        MATRIX *left = (MATRIX *)psx_addr(reference, 20);
        MATRIX *right = (MATRIX *)psx_addr(input, 20);
        MATRIX *destination = (MATRIX *)psx_addr(object, 20);
        if (!left || !right || !destination)
            abort();
        MulMatrix0(left, right, destination);
    }
    else
    {
        for (uint32 offset = 0; offset < 18; offset += 2)
            w_u16(object + offset, r_u16(input + offset));
    }
    sf_dc0b8_flip(input);
    return 0;
}

sint32 sub_8004A240(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10)
{
    uint32 object = (uint32)a1, body, binding, allocated, index;
    const uint16 initial_zero[] = {8, 12, 16, 24, 28, 32, 40, 44, 48, 52};
    const uint16 remaining_zero[] = {72, 76, 80, 88, 92, 96, 104, 108, 112, 116, 124, 128, 132, 140, 144, 148, 156, 160, 164, 172, 176, 180, 184, 188, 196, 200, 204, 240, 244, 248, 256, 260, 264, 272, 276, 280, 288, 292, 296};
    FUNCTION_MARKER(0x8004A240u, "SCUS_942.40");
    if (!object)
        return 0;
    body = r_u32(object + 12u);
    if (!body)
        return 0;
    binding = body + 408u;
    if (!r_u32(binding))
    {
        allocated = (uint32)sub_800DE414(344);
        w_u32(binding, allocated);
        if (!allocated)
            return 0;
    }
    w_u32(r_u32(binding), (uint32)a9);
    w_u32(r_u32(binding) + 4u, (uint32)a10);
    for (index = 0u; index < sizeof(initial_zero) / sizeof(initial_zero[0]); ++index)
        w_u32(r_u32(binding) + initial_zero[index], 0u);
    w_u32(r_u32(binding) + 60u, 5u);
    w_u32(r_u32(binding) + 64u, 5u);
    w_u8(r_u32(binding) + 68u, 1u);
    for (index = 0u; index < sizeof(remaining_zero) / sizeof(remaining_zero[0]); ++index)
        w_u32(r_u32(binding) + remaining_zero[index], 0u);
    w_u32(r_u32(binding) + 304u, 0x80000001u);
    w_u8(r_u32(binding) + 308u, 0u);
    return 1;
}

uint32 sub_80097F98(uint32 actor)
{
    uint32 definition, kind, state, offset, row, vertex, coordinate;
    uint32 x, y, z, fourth, height, normal;
    sint32 index;
    FUNCTION_MARKER(0x80097F98, "SCUS_942.40");
    definition = r_u32(actor + 16);
    kind = r_u8(definition + 8);
    if (kind != 4 && (r_u32(definition) & 0x810000) != 0x800000)
        return r_u32(r_u32(actor + 8) + 40);
    if (kind == 6 || actor == 0)
        return r_u32(r_u32(actor + 8) + 40);
    state = r_u32(actor + 12);
    if (!state || !r_u32(state + 408))
        return r_u32(r_u32(actor + 8) + 40);

    index = 0;
    offset = 0;
    row = 0x80121FA0;
    do
    {
        w_u32(0x80121FA0 + offset, 4);
        for (vertex = 0; vertex < 4; ++vertex)
            w_u32(0x80121FB4 + offset + vertex * 4, 0x80121FC4 + (uint32)index * 32 + vertex * 8);
        w_u32(0x80121FA8 + offset, row + 12);
        normal = r_u32(0x80121FA8 + offset);
        w_u32(0x80121FA4 + offset, 0x80116850 + (uint32)index);
        w_u16(normal + 6, 0);
        w_u8(r_u32(0x80121FA4 + offset), 0);
        w_u32(0x80121F98 + offset, index - 1 < 0 ? 0 : 0x80121F6C + offset);
        w_u32(0x80121F9C + offset, index + 1 > 0 ? 0 : 0x80121FC4 + offset);
        offset += 44;
        row += 44;
        ++index;
    } while (index <= 0);

    state = r_u32(actor + 12);
    x = r_u32(state);
    y = r_u32(state + 4);
    z = r_u32(state + 8);
    fourth = r_u32(state + 12);
    (void)y;
    (void)fourth;
    state = r_u32(r_u32(actor + 12) + 408);
    coordinate = r_u32(0x80121FB4);
    height = r_u32(state + 184);
    // reload each vertex pointer in the original store order
    w_u16(coordinate, x - 256);
    w_u16(r_u32(0x80121FB4) + 2, height);
    w_u16(r_u32(0x80121FB4) + 4, z - 256);
    w_u16(r_u32(0x80121FB8), x - 256);
    w_u16(r_u32(0x80121FB8) + 2, height);
    w_u16(r_u32(0x80121FB8) + 4, z + 256);
    w_u16(r_u32(0x80121FBC), x + 256);
    w_u16(r_u32(0x80121FBC) + 2, height);
    w_u16(r_u32(0x80121FBC) + 4, z + 256);
    w_u16(r_u32(0x80121FC0), x + 256);
    w_u16(r_u32(0x80121FC0) + 2, height);
    w_u16(r_u32(0x80121FC0) + 4, z - 256);
    w_u16(r_u32(0x80121FA8), 0);
    w_u16(r_u32(0x80121FA8) + 2, 4096);
    w_u16(r_u32(0x80121FA8) + 4, 0);
    return 0x80121F98;
}

sint32 sub_8007E314(uint8 enabled)
{
    FUNCTION_MARKER(0x8007E314u, "SCUS_942.40");
    uint32 record = 0x8011F358u;
    uint32 timer_address = record + 12u;
    do
    {
        uint8 active = r_u8(record + 1u);
        uint32 entity = r_u32(record + 4u);
        uint32 descriptor, value;
        uint8 type;
        if (!active)
            goto next;
        if (r_u32(timer_address))
        {
            if ((r_u8(entity + 34u) - 1u) >= 2u)
                goto after_effect;
            descriptor = r_u32(entity + 8u);
            if (!(r_u32(r_u32(descriptor + 16u) + 40u) & 0x400000u) || (r_u8(descriptor + 8u) & 0x10u) || !r_u32(entity + 12u))
                goto after_effect;
            if (r_u32(record + 20u) == 1u)
                sub_8003A2A8(r_u32(record + 24u), record + 24u);
            if ((uint8)sub_8007DFD4(record) != 1u)
                goto after_effect;
            if (r_u8(record + 8u))
                goto emit;
            if (enabled)
            {
                if (!(r_u32(r_u32(r_u32(record + 4u) + 16u)) & 0x20000u))
                {
                    sub_8007A49C((sint32)record);
                    if (r_u8(r_u32(entity + 16u) + 8u) == 8u)
                        sub_80024C8C(r_u32(record + 4u));
                }
                goto after_effect;
            }
        }
        else
        {
            type = r_u8(r_u32(entity + 16u) + 8u);
            if ((type - 5u) < 2u || type == 9u)
                goto after_effect;
            if (r_u8(record + 8u))
            {
            emit:
                w_u8(record, enabled);
                sub_8007F650(record);
                goto after_effect;
            }
            if (enabled)
            {
                sub_8007A49C((sint32)record);
                goto after_effect;
            }
        }
    after_effect:
        if (enabled)
            goto next;
        value = r_u32(timer_address);
        if ((sint32)value > 0)
            w_u32(record + 12u, value - 1u);
        value = r_u32(record + 68u);
        if ((sint32)value > 0)
            w_u32(record + 68u, value - 1u);
        value = r_u32(record + 76u);
        if ((sint32)value > 0)
            w_u32(record + 76u, value - 1u);
        value = r_u32(record + 12u);
        w_u8(record + 64u, 0);
        w_u8(record + 72u, 0);
        if (!value && (!r_u8(record + 8u) || (!r_u32(record + 68u) && !r_u32(record + 76u))))
            w_u8(record + 1u, 0);
    next:
        timer_address += 96u;
        record += 96u;
    } while ((sint32)timer_address < (sint32)0x8011F604u);
    return 0;
}

sint32 sub_800493F0(sint32 a1, sint8 a2, uint8 a3)
{
    FUNCTION_MARKER(0x800493F0u, "SCUS_942.40");
    uint32 body = r_u32((uint32)a1 + 12u);
    uint32 reset[4], value[4], delta[4];
    uint32 index, channel, offset;

    for (index = 0u; index < 4u; ++index)
        reset[index] = r_u32(0x80011F30u + index * 4u);
    for (channel = 0u; channel < 2u; ++channel)
    {
        if (!(channel ? a3 : (uint8)a2))
            continue;
        offset = channel * 128u;
        for (index = 0u; index < 4u; ++index)
            value[index] = r_u32(body + offset + 96u + index * 4u);
        for (index = 0u; index < 4u; ++index)
            delta[index] = r_u32(body + offset + 112u + index * 4u);
        if (delta[0] || delta[1] || delta[2])
        {
            for (index = 0u; index < 3u; ++index)
                value[index] += delta[index];
            for (index = 0u; index < 4u; ++index)
                w_u32(body + offset + 96u + index * 4u, value[index]);
        }
        for (index = 0u; index < 4u; ++index)
            w_u32(body + offset + 32u + index * 4u, value[index]);
        for (index = 0u; index < 4u; ++index)
            w_u32(body + offset + 48u + index * 4u, delta[index]);
        for (index = 0u; index < 4u; ++index)
            w_u32(body + offset + 112u + index * 4u, reset[index]);
    }
    return 1;
}

uint32 sub_8002BF74(uint32 actor, sint32 kind)
{
    FUNCTION_MARKER(0x8002BF74, "SCUS_942.40");
    uint32 origin[3], position[3], distance;
    uint32 model, camera, scene, node, record, transform, identity, target;
    uint32 row, type_index, offset;
    uint16 flags;
    sint32 count;

    origin[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
    origin[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
    model = r_u32(r_u32(actor + 8) + 12);
    camera = r_u32(0x80115D84);
    origin[2] = r_u32(model + 28);
    origin[1] = 0 - origin[1];
    if (!sf_model_object_native(camera, &scene))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8002BF74: missing required camera source\n"));
        abort();
    }
    node = r_u32(scene + 140);
    while (node)
    {
        record = r_u32(node);
        flags = r_u16(record + 20);
        transform = r_u32(record + 12);
        if (!(flags & 0x2000))
            goto next_visible;
        identity = flags & 0x3FF;
        if (r_s16(actor + 2) == (sint32)identity)
            goto next_visible;
        if (identity == 666)
        {
            if (kind != 666)
                goto next_visible;
        }
        else
        {
            row = r_u32(0x80115CCC) + 76 * identity;
            type_index = r_u32(row);
            model = r_u32(0x80116B98);
            if (r_s16(model + 20 * type_index) != kind)
                goto next_visible;
        }
        row = r_u32(0x80115CCC) + 76 * identity;
        target = r_u32(row + 52);
        position[0] = r_u32(transform + 20);
        position[1] = r_u32(transform + 24);
        position[2] = r_u32(transform + 28);
        position[1] = 0 - position[1];
        sf_spatial_distance_native(position, origin, &distance);
        if ((sint32)distance < 128)
            return target;
    next_visible:
        node = r_u32(node + 8);
    }
    count = r_s32(0x80116A5C);
    identity = 0;
    offset = 0;
    if (count > 0)
    {
        do
        {
            row = r_u32(0x80115CCC) + offset;
            target = r_u32(row + 52);
            if (!target || (sint32)identity == r_s16(actor + 2))
                goto next_actor;
            if (identity == 666)
            {
                if (kind != 666)
                    goto next_actor;
            }
            else
            {
                type_index = r_u32(row);
                model = r_u32(0x80116B98);
                if (r_s16(model + 20 * type_index) != kind)
                    goto next_actor;
            }
            position[0] = r_u32(r_u32(r_u32(target + 8) + 12) + 20);
            position[1] = r_u32(r_u32(r_u32(target + 8) + 12) + 24);
            position[2] = r_u32(r_u32(r_u32(target + 8) + 12) + 28);
            position[1] = 0 - position[1];
            sf_spatial_distance_native(position, origin, &distance);
            if ((sint32)distance < 128)
                return target;
        next_actor:
            count = r_s32(0x80116A5C);
            ++identity;
            offset += 76;
        } while ((sint32)identity < count);
    }
    return 0;
}

static sint32 sf_swept_bounds_values(uint32 center, sint32 radius, sint32 lower_y, sint32 upper_y, uint32 velocity, sint32 horizontal_step, sint32 vertical_step, uint32 output, const uint32 *native_center, const uint32 *native_velocity, uint32 *native_lower, uint32 *native_upper)
{
    uint32 axis, initial, current, step, base, test, delta, value, margin;
    for (axis = 0; axis < 3; ++axis)
    {
        initial = (native_velocity ? native_velocity[axis] : r_u32(velocity + 4 * axis));
        base = axis == 1 ? (uint32)lower_y : (native_center ? native_center[axis] : r_u32(center + 4 * axis));
        step = axis == 1 ? (uint32)vertical_step : (uint32)horizontal_step;
        margin = axis == 1 ? 0 : (uint32)radius;
        test = (sint32)initial > 0 ? 0 - step : initial - step;
        current = (native_velocity ? native_velocity[axis] : r_u32(velocity + 4 * axis));
        if ((sint32)test >= 0)
        {
            delta = (sint32)current > 0 ? 0 - step : current - step;
            value = base + (uint32)((sint32)delta >> 12);
        }
        else
        {
            delta = (sint32)current > 0 ? step : step - current;
            value = base - (uint32)((sint32)delta >> 12);
        }
        if (native_lower)
            native_lower[axis] = value - margin;
        else
            w_u32(output + 4 * axis, value - margin);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        initial = (native_velocity ? native_velocity[axis] : r_u32(velocity + 4 * axis));
        base = axis == 1 ? (uint32)upper_y : (native_center ? native_center[axis] : r_u32(center + 4 * axis));
        step = axis == 1 ? (uint32)vertical_step : (uint32)horizontal_step;
        margin = axis == 1 ? 0 : (uint32)radius;
        test = (sint32)initial < 0 ? step : initial + step;
        current = (native_velocity ? native_velocity[axis] : r_u32(velocity + 4 * axis));
        delta = (sint32)current < 0 ? step : current + step;
        if ((sint32)test < 0)
            value = base - (uint32)((sint32)(0 - delta) >> 12);
        else
            value = base + (uint32)((sint32)delta >> 12);
        value += margin;
        if (native_upper)
            native_upper[axis] = value;
        else
            w_u32(output + 16 + 4 * axis, value);
    }
    return (sint32)value;
}

sint32 sub_80094DEC(uint32 center, sint32 radius, sint32 lower_y, sint32 upper_y, uint32 velocity, sint32 horizontal_step, sint32 vertical_step, uint32 output)
{
    FUNCTION_MARKER(0x80094DEC, "SCUS_942.40");
    return sf_swept_bounds_values(center, radius, lower_y, upper_y, velocity, horizontal_step, vertical_step, output, NULL, NULL, NULL, NULL);
}

void sf_swept_bounds_native(const uint32 center[3], sint32 radius, sint32 lower_y, sint32 upper_y, const uint32 velocity[3], sint32 horizontal_step, sint32 vertical_step, uint32 lower[3], uint32 upper[3])
{
    sf_swept_bounds_values(0, radius, lower_y, upper_y, 0, horizontal_step, vertical_step, 0, center, velocity, lower, upper);
}

static uint32 sf_c6510_add(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left + (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

static sint32 sf_c6510_subtract(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left - (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

void sub_800C6510(uint32 object, uint32 initial_palette, sint32 accumulator)
{
    uint32 table, palette = initial_palette, remaining = 16;
    uint32 entry, script, cursor, command, colour, packed, output;
    uint32 selector, slot, resource, count, target, value;
    sint32 direction, delta, base, red, green, blue, difference;
    FUNCTION_MARKER(0x800C6510, "SCUS_942.40");
    table = r_u32(object + 128);
    if (!table)
        return;
    for (;;)
    {
        entry = r_u16(table);
        if (!remaining)
            return;
        table += 4;
        --remaining;
        if (entry == 0xFFF)
            continue;
        if (entry == 0xFFFF)
            return;
        if (!(entry & 0x8000))
            continue;
        script = r_u32(object + 128);
        script += r_u16(table - 2);
        cursor = r_u32(script + 8);
        if (!cursor)
        {
            cursor = script + 16;
            do
            {
                command = r_u32(cursor);
                cursor += 4;
            } while (command != 0xFF00C001);
            cursor = sf_c6510_add(cursor, -4, 0x800C65B8);
            w_u32(script + 8, cursor);
        }
        direction = r_s32(script + 12);
        w_u32(script + 4, r_u32(cursor) & 0xFF);
        cursor += 4;
        for (;;)
        {
            command = r_u32(cursor);
            if ((sint32)command >= 0)
            {
                colour = sf_c6510_add((command >> 24) << 3, palette, 0x800C65EC);
                packed = r_u16(colour + 6);
                delta = (sint8)(command >> 16);
                base = (packed >> 7) & 0xF8;
                red = direction < 0 ? base - delta : base + delta;
                if (!((uint32)red & 0x100))
                {
                    output = ((uint32)(red + 4) >> 3) << 10;
                    delta = (sint8)(command >> 8);
                    base = (packed >> 2) & 0xF8;
                    green = direction < 0 ? base - delta : base + delta;
                    accumulator = sf_c6510_add(accumulator, green, 0x800C6654);
                    if (!((uint32)green & 0x100))
                    {
                        output |= ((uint32)(green + 4) >> 3) << 5;
                        delta = (sint8)command;
                        base = (packed << 3) & 0xF8;
                        blue = direction < 0 ? base - delta : base + delta;
                        if (!((uint32)blue & 0x100))
                            w_u16(colour + 6, output | ((uint32)(blue + 4) >> 3));
                    }
                }
                cursor += 4;
                continue;
            }
            if (!(command & 0xFF00))
            {
                selector = command & 0xFF;
                if (selector == 255)
                    break;
                slot = sf_c6510_add(object + 4, selector << 2, 0x800C6778);
                resource = r_u32(slot);
                palette = sf_c6510_add(r_u32(resource + 36), resource, 0x800C678C);
                cursor += 4;
                continue;
            }
            if (!(command & 0xA800))
                xport_mips_break(0x80);
            count = sf_c6510_add(r_u32(script + 4), -1, 0x800C66D4);
            if (command & 0x800)
            {
                direction = r_s32(script + 12);
                if (direction >= 0)
                {
                    w_u32(script + 12, -direction);
                    ++count;
                }
            }
            if (r_s32(script + 12) <= 0)
            {
                if (count)
                {
                    cursor = sf_c6510_add(cursor, -4, 0x800C670C);
                    target = count | 0xC000;
                }
                else
                {
                    target = 0xC001;
                    w_u32(script + 12, target);
                    cursor = sf_c6510_add(cursor, -4, 0x800C6754);
                }
                target |= 0xFF000000;
                do
                {
                    value = r_u32(cursor) & 0xFFFFDFFF;
                    difference = sf_c6510_subtract(value, target, 0x800C6730);
                    cursor = sf_c6510_add(cursor, -4, 0x800C6738);
                } while (difference);
                cursor = sf_c6510_add(cursor, 4, 0x800C673C);
            }
            w_u32(script + 8, cursor);
            break;
        }
    }
}
