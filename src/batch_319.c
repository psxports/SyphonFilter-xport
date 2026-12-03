#include "game_draft.h"
#include "batch.h"

static sint32 sf_chopper_shift_toward_zero(uint32 value, uint32 shift)
{
    if ((sint32)value >= 0)
        return (sint32)value >> shift;
    return (sint32)(0u - (uint32)((sint32)(0u - value) >> shift));
}

static uint32 sf_chopper_wrap_angle(uint32 angle)
{
    if ((sint32)angle > 2048)
        return angle - 4096;
    if ((sint32)angle < -2048)
        return angle + 4096;
    return angle;
}

static uint8 sf_chopper_point_in_zone(uint32 point, uint32 bounds)
{
    sint32 limit = r_s32(bounds);
    sint32 value = r_s32(point);
    if (value < limit)
        return 0;
    if (r_s32(bounds + 16) < value)
        return 0;
    limit = r_s32(bounds + 8);
    value = r_s32(point + 8);
    if (value < limit || r_s32(bounds + 24) < value)
        return 0;
    return 1;
}

static uint32 sf_chopper_target_guest(uint32 target)
{
    uint32 left, right;
    sub_80048108(r_u32(0x8014BA80), target, 0);
    left = r_u32(target);
    right = r_u32(0x8014BC00);
    w_u32(0x8014BAE4, left - right);
    left = r_u32(target + 4);
    right = r_u32(0x8014BC04);
    w_u32(0x8014BAE8, left - right);
    left = r_u32(target + 8);
    right = r_u32(0x8014BC08);
    w_u32(0x8014BAEC, left - right);
    return sub_800C720C(0x8014BAE4, 0x8014BAE4);
}

static void sf_chopper_rotate_direction(sint32 vector[3], const uint32 angles[3])
{
    MATRIX rotation;
    VECTOR input, output;
    if (!vector[0] && !vector[1] && !vector[2])
        return;
    sf_inverse_orientation_matrix_native(angles[0], angles[1], angles[2], &rotation);
    input.vx = vector[0];
    input.vy = vector[1];
    input.vz = vector[2];
    ApplyMatrixLV(&rotation, &input, &output);
    vector[0] = output.vx;
    vector[1] = output.vy;
    vector[2] = output.vz;
}

uint32 sub_80147858(uint8 *facing)
{
    uint32 angles[4], rates[4], basis[4], previous[4], point[3], rotation[3];
    sint32 direction[3];
    uint32 increment[3], delta[3];
    uint32 actor, player, body, source, row, table, entry, selected;
    uint32 a, b, c, d, y, z, value, product, current, limit;
    uint32 candidate, controller, mode;
    sint32 distance, nearest, runner_up, index, speed, target_pitch;
    uint8 ahead, far, acquiring, departing, old_height, old_sound, changed;
    /* sf-chopper-motion-private-output-initialization repair */
    uint8 inner = 0, outer = 0, delta_produced = 0;
    FUNCTION_MARKER(0x80147858, "FULL.CHOPPER.OVL");
    angles[0] = r_u32(0x801469C0);
    angles[1] = r_u32(0x801469C4);
    angles[2] = r_u32(0x801469C8);
    angles[3] = r_u32(0x801469CC);
    rates[0] = r_u32(0x801469C0);
    rates[1] = r_u32(0x801469C4);
    rates[2] = r_u32(0x801469C8);
    rates[3] = r_u32(0x801469CC);
    player = r_u32(0x80116B9C);
    w_u8(0x8014BA20, 0);
    w_u32(0x8014BB84, 1);
    body = r_u32(player + 12);
    actor = r_u32(0x8014BA80);
    a = r_u32(body);
    b = r_u32(body + 4);
    c = r_u32(body + 8);
    w_u32(0x8014BAD4, a);
    w_u32(0x8014BAD8, b);
    w_u32(0x8014BADC, c);
    d = r_u32(body + 12);
    w_u32(0x8014BAE0, d);
    body = r_u32(actor + 12);
    actor = r_u32(0x8014BA80);
    a = r_u32(body);
    b = r_u32(body + 4);
    c = r_u32(body + 8);
    w_u32(0x8014BC00, a);
    w_u32(0x8014BC04, b);
    w_u32(0x8014BC08, c);
    d = r_u32(body + 12);
    w_u32(0x8014BC0C, d);
    value = (uint32)r_s16(r_u32(r_u32(actor + 8) + 12) + 4);
    w_u32(0x8014BAE4, value);
    b = (uint32)r_s16(r_u32(r_u32(actor + 8) + 12) + 10);
    w_u32(0x8014BAE8, b);
    value = (uint32)r_s16(r_u32(r_u32(actor + 8) + 12) + 16);
    w_u32(0x8014BAE8, 0u - b);
    w_u32(0x8014BAEC, value);
    increment[0] = (uint32)sf_chopper_shift_toward_zero(r_u32(r_u32(actor + 12) + 208), 12);
    increment[1] = (uint32)sf_chopper_shift_toward_zero(r_u32(r_u32(r_u32(0x8014BA80) + 12) + 212), 12);
    increment[2] = (uint32)sf_chopper_shift_toward_zero(r_u32(r_u32(r_u32(0x8014BA80) + 12) + 216), 12);
    for (index = 0; index < 3; ++index)
    {
        body = r_u32(r_u32(0x8014BA80) + 12);
        angles[index] = sf_chopper_wrap_angle(r_u32(body + 192 + 4u * (uint32)index) + increment[index]);
    }
    source = r_u32(0x8014AFC0);
    w_u32(0x8014BB04, r_u32(source + 20));
    b = r_u32(source + 24);
    w_u32(0x8014BB08, b);
    c = r_u32(source + 28);
    w_u32(0x8014BB08, 0u - b);
    w_u32(0x8014BB0C, c);
    distance = sf_vector_flat_distance_guest_native(0x8014BC00, 0x8014BAD4);
    a = r_u32(0x8014BAD4);
    b = r_u32(0x8014BC00);
    c = r_u32(0x8014BAE4);
    product = (a - b) * c;
    a = r_u32(0x8014BADC);
    b = r_u32(0x8014BC08);
    c = r_u32(0x8014BAEC);
    far = r_s32(0x8014BBAC) < distance;
    changed = r_u8(0x8014AFD2);
    ahead = (sint32)(product + (a - b) * c) >= 0;
    if (changed != ahead)
    {
        if (ahead)
        {
            if (!r_u8(0x8014AFD4) && r_u32(0x8014BBF4) == 1)
            {
                runner_up = 0x7FFFFFFF;
                nearest = 0x7FFFFFFF;
                selected = r_u32(0x8014BA70);
                value = r_u32(0x8014BBE4);
                w_u8(0x8014AFD4, 1);
                w_u8(0x8014AFD5, 0);
                w_u8(0x8014AFD6, 0);
                w_u8(0x8014AFD7, 0);
                w_u32(0x8014BBEC, 0);
                index = 0;
                entry = 0x8014BA70;
                if ((sint32)value > 0)
                {
                    do
                    {
                        a = (uint32)r_s16(entry);
                        candidate = r_u32(entry);
                        row = r_u32(0x80115CCC) + 76u * a;
                        point[0] = r_u32(row + 24);
                        point[1] = r_u32(row + 28);
                        point[2] = r_u32(row + 32);
                        distance = sf_vector_flat_distance_native_guest(point, 0x8014BC00);
                        if (distance < nearest)
                        {
                            selected = candidate;
                            runner_up = nearest;
                            nearest = distance;
                        }
                        else if (distance < runner_up)
                            runner_up = distance;
                        value = r_u32(0x8014BBE4);
                        index = (sint32)((uint32)index + 1);
                        entry += 4;
                    } while (index < (sint32)value);
                }
                row = r_u32(0x80115CCC) + 76u * (uint32)(sint32)(sint16)selected;
                w_u32(0x8014BB54, r_u32(row + 24));
                w_u32(0x8014BB58, r_u32(row + 28));
                w_u32(0x8014BB5C, r_u32(row + 32));
                w_u32(0x8014BB64, r_s16(row + 8));
                w_u32(0x8014BB68, r_s16(row + 14));
                value = (uint32)r_s16(row + 20);
                w_u32(0x8014BB58, r_u32(0x8014BB9C));
                w_u32(0x8014BB6C, value);
                sf_chopper_target_guest(0x8014BB54);
                table = r_u32(0x80115CCC);
                w_u32(0x8014BBE8, r_u32(table + 76u * selected + 48));
            }
            else if (!r_u8(0x8014AFD3) && r_u32(0x8014BBF4) == 2)
            {
                actor = r_u32(0x8014BA80);
                w_u8(actor + 1, r_u8(actor + 1) & 0x80);
                actor = r_u32(0x8014BA80);
                w_u8(actor + 1, r_u8(actor + 1) | 0x5A);
                w_u8(0x8014AFD3, 1);
                value = (uint32)randPSX();
                a = r_u32(0x8014BBDC);
                w_u8(0x8014BBF8, value & 1);
                w_u32(0x8014BB8C, distance);
                w_u8(0x8014AFD8, a != 0);
            }
        }
        w_u8(0x8014AFD2, ahead);
    }
    acquiring = 0;
    if (r_u8(0x8014AFD4))
        acquiring = !r_u8(0x8014AFD5);
    departing = 0;
    if (r_u8(0x8014AFD8))
        departing = r_u32(0x8014BBF4) == 1;
    if (!(r_u8(r_u32(0x8014BA80) + 1) & 0x7F))
    {
        rates[1] = 0;
        if ((!ahead && !far) || acquiring)
            goto bank_rate;
        w_u8(0x8014BA20, 1);
        w_u32(0x8014BB84, ahead && !far ? 2744 : 1351);
        if (r_u8(0x8014AFD4))
            goto bank_rate;
        if (r_u32(0x8014BBF0) == 19)
        {
            if (r_u32(0x8014BB84) == 1351)
                sf_chopper_batch_30.sub_80146B50();
        }
        else if (r_u8(0x8014AFCD) && r_u32(0x8014BB84) == 2744 && !r_u32(0x8014BBF4))
            sf_chopper_batch_30.sub_80146B0C();
        a = r_u32(0x8014BAD4);
        b = r_u32(0x8014BC00);
        c = r_u32(0x8014BADC);
        d = r_u32(0x8014BC08);
        y = r_u32(0x8014BC04);
        z = r_u32(0x8014BAD8);
        direction[0] = (sint32)(a - b);
        direction[2] = (sint32)(c - d);
        direction[1] = (sint32)(z - y);
        value = (uint32)sub_800EC124(direction[0], direction[2]);
        value = sf_chopper_wrap_angle(value - angles[1]);
        rates[1] = (uint32)sf_chopper_shift_toward_zero(value << 12, 3);
        if ((sint32)rates[1] > 233016)
            rates[1] = 233016;
        else if ((sint32)rates[1] < -233016)
            rates[1] = (uint32)-233016;
    bank_rate:
        value = (0u - rates[1]) << 3;
        rates[2] = (uint32)sf_chopper_shift_toward_zero(value - (angles[2] << 12), 3);
    }
    previous[0] = r_u32(0x8014BC00);
    previous[1] = r_u32(0x8014BC04);
    previous[2] = r_u32(0x8014BC08);
    previous[3] = r_u32(0x8014BC0C);
    value = r_u32(0x8014BAE8);
    basis[0] = r_u32(0x8014BAE4);
    basis[1] = r_u32(0x8014BAE8);
    basis[2] = r_u32(0x8014BAEC);
    basis[3] = r_u32(0x8014BAF0);
    if (value)
    {
        w_u32(0x8014BAE8, 0);
        sub_800C720C(0x8014BAE4, 0x8014BAE4);
    }
    if (!r_u32(0x8014BBF4))
    {
        delta[0] = (uint32)sub_800C6D4C(r_s32(0x8014BAE4), r_s32(0x8014BBB0));
        delta[1] = (uint32)sub_800C6D4C(r_s32(0x8014BAE8), r_s32(0x8014BBB0));
        delta[2] = (uint32)sub_800C6D4C(r_s32(0x8014BAEC), r_s32(0x8014BBB0));
        delta_produced = 1;
        goto integrate;
    }
    if (far)
    {
        speed = r_s32(0x8014BBB0);
        value = r_u32(0x8014BBBC);
        outer = 0;
        inner = 0;
        w_u32(0x8014BBC0, value);
        goto move;
    }
    if (acquiring)
        goto full_speed;
    inner = sf_chopper_point_in_zone(0x8014BC00, 0x8014BA30);
    if (!ahead)
    {
        value = r_u32(0x8014BBB0);
        outer = 0;
        goto publish_speed;
    }
    if (inner)
    {
        outer = 0;
        if (!departing)
            goto full_speed;
        if (r_u8(0x8014AFD6) && !r_u32(0x8014BBEC))
        {
            value = r_u32(0x8014BBC0);
            if ((sint32)value >= 3)
            {
                value -= 2;
                w_u32(0x8014BBC0, value);
                if ((sint32)value < 2)
                    w_u32(0x8014BBC0, 2);
            }
        }
        else if (r_u8(0x8014AFD7))
        {
            value = r_u32(0x8014BBC0);
            limit = r_u32(0x8014BBB4);
            value += 10;
            w_u32(0x8014BBC0, value);
            if ((sint32)value >= (sint32)limit)
                w_u8(0x8014AFD8, 0);
            limit = r_u32(0x8014BBB0);
            if ((sint32)value >= (sint32)limit)
                w_u32(0x8014BBC0, limit);
        }
        goto cached_speed;
    }
    outer = departing ? 1 : sf_chopper_point_in_zone(0x8014BC00, 0x8014BA50);
    if (!outer)
    {
        speed = r_s32(0x8014BBB0);
        w_u32(0x8014BBC0, 0);
        goto move;
    }
    value = r_u32(0x8014BC04);
    limit = r_u32(0x8014BBA8);
    if ((sint32)limit < (sint32)value)
    {
        limit = r_u32(departing ? 0x8014BBB8 : 0x8014BBB0);
        value = r_u32(0x8014BBC0) + 2;
        w_u32(0x8014BBC0, value);
        if ((sint32)limit < (sint32)value)
            w_u32(0x8014BBC0, limit);
    }
cached_speed:
    speed = r_s32(0x8014BBC0);
    goto move;
full_speed:
    value = r_u32(0x8014BBB0);
publish_speed:
    speed = (sint32)value;
    w_u32(0x8014BBC0, value);
move:
    if (r_u8(r_u32(0x8014BA80) + 1) & 0x7F)
        goto orbit;
    if (!acquiring && (!r_u8(0x8014AFD6) || !inner))
    {
        delta[0] = (uint32)sub_800C6D4C(r_s32(0x8014BAE4), speed);
        delta[1] = (uint32)sub_800C6D4C(r_s32(0x8014BAE8), speed);
        delta[2] = (uint32)sub_800C6D4C(r_s32(0x8014BAEC), speed);
        delta_produced = 1;
        goto integrate;
    }
    if (speed)
    {
        sf_chopper_target_guest(0x8014BB54);
        distance = sf_vector_flat_distance_guest_native(0x8014BB54, 0x8014BC00);
    }
    else
        distance = 0;
    if (speed < distance)
    {
        delta[0] = (uint32)sub_800C6D4C(r_s32(0x8014BAE4), speed);
        delta[1] = (uint32)sub_800C6D4C(r_s32(0x8014BAE8), speed);
        delta[2] = (uint32)sub_800C6D4C(r_s32(0x8014BAEC), speed);
        delta_produced = 1;
        goto restore_heading;
    }
    if (acquiring)
    {
        a = r_u32(0x8014BB64);
        b = r_u32(0x8014BB68);
        c = r_u32(0x8014BB6C);
        w_u32(0x8014BAE4, a);
        w_u32(0x8014BAE8, b);
        w_u32(0x8014BAEC, c);
        d = r_u32(0x8014BB70);
        w_u32(0x8014BAF0, d);
        a = r_u32(0x8014BB54);
        b = r_u32(0x8014BC00);
        c = r_u32(0x8014BB58);
        d = r_u32(0x8014BC04);
        w_u32(0x8014BBC0, 0);
        w_u8(0x8014AFD7, 0);
        w_u32(0x8014BBEC, 0);
        delta[0] = a - b;
        a = r_u32(0x8014BB5C);
        b = r_u32(0x8014BC08);
        actor = r_u32(0x8014BA80);
        delta[1] = c - d;
        delta[2] = a - b;
        delta_produced = 1;
        body = r_u32(actor + 12);
        w_u8(0x8014AFD5, 1);
        w_u8(0x8014AFD6, 1);
        w_u8(0x8014AFD8, 1);
        sub_800E0C00(0x8014BAE4, body + 192);
        a = r_u32(0x8014BAE4);
        b = r_u32(0x8014BAEC);
        value = (uint32)sub_800EC124((sint32)a, (sint32)b);
        actor = r_u32(0x8014BA80);
        body = r_u32(actor + 12);
        w_u32(body + 196, value);
        body = r_u32(actor + 12);
        a = (uint32)r_s16(0x8014BBE8);
        w_u32(body + 200, 0);
        row = r_u32(0x80115CCC) + 76u * a;
        w_u32(0x8014BB54, r_u32(row + 24));
        w_u32(0x8014BB58, r_u32(row + 28));
        value = r_u32(row + 32);
        w_u32(0x8014BB58, r_u32(0x8014BB98));
        w_u32(0x8014BB5C, value);
        sf_chopper_target_guest(0x8014BB54);
        goto restore_heading;
    }
    if (!r_u8(0x8014AFD6))
        goto restore_heading;
    if (r_u32(0x8014BBC0))
    {
        value = r_u32(0x8014BBE8);
        w_u32(0x8014BBC0, 0);
        if ((uint8)sf_chopper_batch_31.sub_80146F88(value))
        {
            index = randPSX();
            w_u32(0x8014BBEC, 40u * (uint32)(index % 2 + 1));
            w_u8(0x8014AFD1, 1);
        }
        else
            w_u32(0x8014BBEC, 1);
        a = r_u32(0x8014BB54);
        b = r_u32(0x8014BC00);
        c = r_u32(0x8014BC04);
        d = r_u32(0x8014BC08);
        delta[0] = a - b;
        a = r_u32(0x8014BB58);
        b = r_u32(0x8014BB5C);
        delta[1] = a - c;
        delta[2] = b - d;
        delta_produced = 1;
    }
    else
    {
        value = r_u32(0x8014BBEC);
        delta[0] = 0;
        delta[1] = 0;
        delta[2] = 0;
        delta_produced = 1;
        value -= 1;
        w_u32(0x8014BBEC, value);
        if (value)
        {
            if ((sint32)value % 40 == 0 && !(uint8)sf_chopper_batch_31.sub_80146F88(r_u32(0x8014BBE8)))
                w_u32(0x8014BBEC, 1);
            goto restore_heading;
        }
        w_u8(0x8014AFD6, 0);
        w_u8(0x8014AFD7, 1);
        sf_chopper_batch_30.sub_80146B0C();
    }
restore_heading:
    if (acquiring)
        rates[1] = 0;
    else if (r_u8(0x8014AFD6) || r_u8(0x8014AFD7))
    {
        actor = r_u32(0x8014BA80);
        a = r_u32(0x8014BB64);
        b = r_u32(0x8014BB68);
        w_u32(0x8014BAE4, a);
        w_u32(0x8014BAE8, b);
        c = r_u32(0x8014BB6C);
        d = r_u32(0x8014BB70);
        w_u32(0x8014BAEC, c);
        w_u32(0x8014BAF0, d);
        body = r_u32(actor + 12);
        sf_vector_fixed_pitch_native_guest(basis, body + 192);
        value = (uint32)sub_800EC124((sint32)basis[0], (sint32)basis[2]);
        actor = r_u32(0x8014BA80);
        body = r_u32(actor + 12);
        w_u32(body + 196, value);
        body = r_u32(actor + 12);
        w_u32(body + 200, 0);
    }
    goto integrate;
orbit:
    rotation[0] = 0;
    rotation[1] = r_u8(0x8014BBF8) ? (uint32)-11 : 11;
    rotation[2] = 0;
    actor = r_u32(0x8014BA80);
    w_u32(0x8014BB84, 1351);
    value = r_u8(actor + 1);
    w_u8(actor + 1, (value & 0x80) | ((value - 1) & 0x7F));
    a = r_u32(0x8014BAD4);
    b = r_u32(0x8014BB9C);
    c = r_u32(0x8014BC00);
    d = r_u32(0x8014BADC);
    direction[0] = (sint32)(c - a);
    (void)r_u32(0x8014BC04);
    c = r_u32(0x8014BC08);
    point[0] = a;
    point[1] = b;
    point[2] = d;
    direction[1] = 0;
    direction[2] = (sint32)(c - d);
    sf_vector_normalize_native(direction);
    sf_chopper_rotate_direction(direction, rotation);
    increment[0] = (uint32)sub_800C6D4C(direction[0], r_s32(0x8014BB8C));
    increment[1] = (uint32)sub_800C6D4C(direction[1], r_s32(0x8014BB8C));
    increment[2] = (uint32)sub_800C6D4C(direction[2], r_s32(0x8014BB8C));
    actor = r_u32(0x8014BA80);
    rates[1] = 0;
    increment[0] += point[0];
    increment[1] += point[1];
    increment[2] += point[2];
    delta[0] = increment[0] - r_u32(0x8014BC00);
    a = r_u32(0x8014BC04);
    b = r_u32(0x8014BC08);
    delta[1] = increment[1] - a;
    delta[2] = increment[2] - b;
    delta_produced = 1;
    sf_actor_target_native(actor, point, 0);
integrate:
    if (!delta_produced)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 80147858: movement branch did not produce displacement\n"));
        abort();
    }
    w_u32(0x8014BC00, r_u32(0x8014BC00) + delta[0]);
    a = r_u32(0x8014BC04);
    b = r_u32(0x8014BC08);
    w_u32(0x8014BC04, a + delta[1]);
    w_u32(0x8014BC08, b + delta[2]);
    sf_vector_planar_length_guest_native(0x8014BC00, 0x8014BAD4, &distance);
    mode = r_u32(0x8014BBF4);
    if (!mode)
    {
        value = r_u32(0x8014BB90);
        w_u32(0x8014BC04, value + (uint32)(distance / 5));
        target_pitch = ahead ? 1864135 : -466033;
        goto pitch_rate;
    }
    target_pitch = 0;
    if (inner)
    {
        if (ahead)
        {
            value = r_u32(0x8014BC04);
            limit = r_u32(0x8014BB9C);
            if ((sint32)limit < (sint32)value && !r_u8(0x8014AFCD))
            {
                source = r_u32(r_u32(0x8014BA80) + 8);
                w_u8(0x8014AFCD, 1);
                w_u8(source + 8, r_u8(source + 8) & 0xF7);
            }
            value = r_u32(0x8014BC04);
            limit = r_u32(0x8014BB98);
            if ((sint32)value < (sint32)limit)
            {
                value += r_u32(0x8014BBC4);
                w_u32(0x8014BC04, value);
                if ((sint32)value <= (sint32)limit)
                    goto inner_pitch;
            }
            w_u32(0x8014BC04, limit);
            w_u32(0x8014BBC4, 0);
        inner_pitch:
            if (departing && r_u32(0x8014BBC0))
                target_pitch = r_u8(0x8014AFD6) ? 233016 : 1864135;
        }
        else
        {
            value = r_u32(0x8014BC04);
            w_u32(0x8014BBC4, 0);
            w_u32(0x8014BC04, value - 10);
        }
        goto pitch_rate;
    }
    old_sound = r_u8(0x8014AFCE);
    old_height = r_u8(0x8014AFCD);
    if (far)
        goto reset_height;
    if (!ahead)
    {
        if (r_u32(0x8014BBDC))
            goto descend;
        goto reset_height;
    }
    if (!outer)
        goto descend;
    current = r_u32(0x8014BC04);
    limit = r_u32(0x8014BBA0);
    if ((sint32)limit >= (sint32)current)
    {
        value = r_u32(0x8014BBC4) + 2;
        w_u32(0x8014BBC4, value);
        w_u32(0x8014BC04, current + ((sint32)value < 21 ? value : 20));
    }
    else
    {
        limit = r_u32(0x8014BBA8);
        if ((sint32)limit < (sint32)current)
        {
            target_pitch = 466033;
            if (mode != 1)
            {
                target_pitch = 1864135;
                sf_chopper_batch_30.sub_80146B0C();
            }
        }
        value = r_u32(0x8014BBC4) - 2;
        w_u32(0x8014BBC4, value);
        if ((sint32)value < 2)
            w_u32(0x8014BBC4, 2);
        value = r_u32(0x8014BBC4);
        current = r_u32(0x8014BC04);
        limit = r_u32(0x8014BB98);
        current += (sint32)value < 21 ? value : 20;
        w_u32(0x8014BC04, current);
        if ((sint32)limit < (sint32)current)
            w_u32(0x8014BC04, limit);
    }
    goto height_change;
descend:
    current = r_u32(0x8014BC04);
    limit = r_u32(0x8014BB9C);
    current -= 30;
    w_u32(0x8014BC04, current);
    target_pitch = 932067;
    if ((sint32)current < (sint32)limit)
        w_u32(0x8014BC04, limit);
    goto height_change;
reset_height:
    value = r_u32(0x8014BB9C);
    w_u32(0x8014BBC4, 0);
    w_u32(0x8014BC04, value);
height_change:
    current = r_u32(0x8014BC04);
    limit = r_u32(0x8014BB9C);
    changed = (sint32)limit < (sint32)current;
    w_u8(0x8014AFCD, changed);
    if (old_height != changed)
    {
        if (r_u32(0x8014BBDC))
        {
            source = r_u32(r_u32(0x8014BA80) + 8);
            if (changed)
                w_u8(source + 8, r_u8(source + 8) & 0xF7);
            else
            {
                w_u8(source + 8, r_u8(source + 8) | 8);
                sf_chopper_batch_30.sub_80146B50();
            }
        }
        else
        {
            controller = 0;
            if (!r_u8(0x8014AFDA))
                controller = r_u32(0x8011699C);
            if (!controller || !(r_u32(controller + 16) & 1))
            {
                w_u8(0x8014AFCD, 0);
                return sf_chopper_batch_30.sub_80146F2C();
            }
            if (current == limit)
            {
                actor = r_u32(0x8014BA80);
                w_u32(0x8014BC04, current + 1);
                body = r_u32(actor + 12);
                w_u8(0x8014AFCD, 1);
                a = r_u32(0x8014BC00);
                b = r_u32(0x8014BC04);
                c = r_u32(0x8014BC08);
                w_u32(body + 64, a);
                w_u32(body + 68, b);
                w_u32(body + 72, c);
                d = r_u32(0x8014BC0C);
                w_u32(body + 76, d);
            }
        }
    }
    if (!r_u8(0x8014AFCD))
    {
        value = r_u32(0x8014BC04);
        limit = r_u32(0x8014BB9C);
        if ((sint32)limit < (sint32)value)
        {
            source = r_u32(r_u32(0x8014BA80) + 8);
            w_u8(0x8014AFCD, 1);
            w_u8(source + 8, r_u8(source + 8) & 0xF7);
        }
    }
    source = r_u32(0x8014AFBC);
    actor = r_u32(0x8014BA80);
    increment[0] = r_u32(source + 20);
    value = r_u32(source + 24);
    increment[1] = value;
    increment[2] = r_u32(source + 28);
    increment[1] = 0u - value;
    changed = 0;
    if (r_u32(actor + 4) < 3)
        changed = (sint32)increment[1] >= r_s32(0x8014BB94);
    w_u8(0x8014AFCE, changed);
    if (old_sound != changed)
    {
        if (r_u8(0x8014AFCD))
            sub_800CD734(0x8014BA84);
        else
            sub_800CD790(0x8014BA84);
    }
pitch_rate:
    rates[0] = (uint32)sf_chopper_shift_toward_zero((uint32)target_pitch - (angles[0] << 12), 4);
    a = r_u32(0x8014BC00);
    c = r_u32(0x8014BC08);
    a = (a - previous[0]) << 12;
    c = (c - previous[2]) << 12;
    b = (r_u32(0x8014BC04) - previous[1]) << 12;
    actor = r_u32(0x8014BA80);
    body = r_u32(actor + 12);
    w_u32(body + 80, r_u32(body + 80) + a);
    body = r_u32(actor + 12);
    w_u32(body + 84, r_u32(body + 84) + b);
    body = r_u32(actor + 12);
    w_u32(body + 88, r_u32(body + 88) + c);
    body = r_u32(actor + 12);
    w_u32(body + 224, rates[0]);
    w_u32(body + 228, rates[1]);
    w_u32(body + 232, rates[2]);
    w_u32(body + 236, rates[3]);
    w_u32(0x8014BB24, basis[0]);
    w_u32(0x8014BB28, basis[1]);
    w_u32(0x8014BB2C, basis[2]);
    w_u32(0x8014BB30, basis[3]);
    w_u32(0x8014BB34, angles[0]);
    w_u32(0x8014BB38, angles[1]);
    w_u32(0x8014BB3C, angles[2]);
    w_u32(0x8014BB40, angles[3]);
    *facing = ahead;
    return angles[3];
}
