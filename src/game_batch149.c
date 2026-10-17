#include "game_draft.h"

static sint32 sf_volume_transition_divide(sint32 numerator, sint32 denominator, uint32 site)
{
    if (!denominator)
        sf_native_arithmetic_exception(0x800C2234u, site);
    if (denominator == -1 && (uint32)numerator == 0x80000000u)
        sf_native_arithmetic_exception(0x800C2234u, site + 24u);
    return numerator / denominator;
}

void sub_800C2234(uint32 owner, sint16 channel, sint16 desired, sint16 duration, sint16 mode)
{
    uint32 table, record, kind, index, child, task, packed, args[7], count;
    sint32 target, current, delta, effective_duration, remaining, magnitude, quotient, voices;
    FUNCTION_MARKER(0x800C2234u, "SCUS_942.40");
    if (channel == -1 || (sint32)r_u8(owner + 12u) - 1 < channel)
        return;
    table = r_u32(owner + 4u);
    record = table + 24u * (uint32)(sint32)channel;
    kind = r_u16(record) & 31u;
    if (kind == 11u)
    {
        if (!r_u8(record + 5u))
            return;
        index = 0u;
        do
        {
            child = table + 24u * ((uint32)(sint32)channel + index);
            if (r_s8(child + 40u) == -1)
                sub_800C2234(owner, (sint16)((uint32)(sint32)channel + index + 1u), desired, 0, 2);
            count = r_u8(record + 5u);
            index += 1u;
        } while ((sint32)index < (sint32)count);
        return;
    }
    if (desired == -1)
        desired = (sint16)r_u8(record + 3u);
    if (desired >= 128)
        desired = 127;
    if (kind == 0u || kind == 14u)
    {
        w_u8(record + 7u, (uint8)desired);
        return;
    }
    if (kind != 1u)
        return;
    if (r_s8(record + 16u) == -1)
    {
        w_u8(record + 7u, (uint8)desired);
        return;
    }
    task = sub_800C484C(0, (sint32)owner, channel);
    if (!duration)
    {
        sub_800C4978((sint32)task);
        voices = r_s8(record + 16u);
        w_u8(record + 7u, (uint8)desired);
        if (voices <= 0)
            return;
        index = 0u;
        do
        {
            args[0] = (uint32)(sint32)(sint16)sub_800C3470((sint32)r_u32(record + 20u), (uint32)(sint32)(sint16)index);
            args[1] = r_u8(record + 2u);
            args[2] = r_u8(record + 5u);
            args[3] = r_u8(record + 17u);
            args[4] = 0u;
            args[5] = r_u8(record + 7u);
            args[6] = r_u8(record + 8u);
            sf_draft_call(0x800F8864u, 7u, args);
            voices = r_s8(record + 16u);
            index += 1u;
        } while ((sint32)index < voices);
        return;
    }
    target = 127 * (sint32)desired;
    current = 127 * (sint32)r_u8(record + 7u);
    current += r_u8(record + 8u);
    delta = (sint32)((uint32)target - (uint32)current);
    if (!delta)
    {
        sub_800C4978((sint32)task);
        return;
    }
    effective_duration = duration;
    if (mode == 3 && task)
    {
        packed = r_u16(task + 16u);
        current = 127 * (sint32)(sint8)(packed >> 8) + (sint32)(packed & 255u);
        remaining = (sint32)((uint32)target - (uint32)current);
        if (!remaining)
            effective_duration = 1;
        else
        {
            quotient = sf_volume_transition_divide((sint32)((uint32)delta * (uint32)(sint32)duration), remaining, 0x800C2504u);
            if (quotient < 0)
                quotient = (sint32)(0u - (uint32)quotient);
            effective_duration = (sint16)quotient > 0 ? quotient : 1;
        }
    }
    if (!task)
        task = sub_800C46F0(0, (sint32)owner, channel);
    effective_duration = (sint16)effective_duration;
    magnitude = delta < 0 ? (sint32)(0u - (uint32)delta) : delta;
    if (magnitude < effective_duration)
    {
        quotient = sf_volume_transition_divide(effective_duration, delta, 0x800C2594u);
        if (quotient < 0)
            quotient = (sint32)(0u - (uint32)quotient);
        w_u16(task + 8u, (uint16)quotient);
        count = r_u16(task + 8u);
        w_u16(task + 14u, 1u);
        w_u16(task + 12u, (uint16)count);
        current = r_u8(record + 7u);
        w_u16(task + 10u, desired >= current ? 1u : 0xFFFFu);
    }
    else
    {
        quotient = sf_volume_transition_divide(delta, effective_duration, 0x800C2614u);
        w_u16(task + 14u, 0u);
        w_u16(task + 10u, (uint16)quotient);
    }
    packed = r_u8(record + 8u);
    packed |= (uint32)(uint16)desired << 8;
    w_u16(task + 16u, (uint16)packed);
}

void sub_8002E6F4(uint32 entity, sint16 type, sint32 source)
{
    uint32 origin[3], position[3], delta[3], first, second, table, value;
    uint32 source_health, target_health, state, sample, impulse, spin;
    sint32 axes[3], identity, linked;
    FUNCTION_MARKER(0x8002E6F4u, "SCUS_942.40");
    origin[0] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
    origin[1] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
    origin[2] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
    origin[1] = 0u - origin[1];
    if (type == 44)
    {
        first = entity;
        second = (uint32)sub_8002A634(r_s16(first + 2u), 56);
        source_health = r_u32(first + 24u);
        target_health = r_u32(second + 24u);
        value = r_u16(source_health + 8u);
        w_u16(target_health + 8u, (uint16)value);
        w_u8(second, r_u8(second) | 0x80u);
    }
    else
    {
        second = entity;
        identity = r_s16(second + 2u);
        table = r_u32(0x80115CCCu);
        linked = r_s32(table + 76u * (uint32)identity + 48u);
        first = r_u32(table + 76u * (uint32)linked + 52u);
        source_health = r_u32(second + 24u);
        target_health = r_u32(first + 24u);
        value = r_u16(source_health + 8u);
        w_u16(target_health + 8u, (uint16)value);
        w_u8(first, r_u8(first) | 0x80u);
    }
    if (r_u32(first + 4u))
        sub_80050078(r_s16(first + 2u));
    w_u32(second + 4u, 3u);
    sub_8002E390(first, 3u);
    axes[0] = r_s16(r_u32(r_u32(first + 8u) + 12u) + 4u);
    axes[1] = r_s16(r_u32(r_u32(first + 8u) + 12u) + 10u);
    axes[2] = r_s16(r_u32(r_u32(first + 8u) + 12u) + 16u);
    axes[1] = -axes[1];
    delta[0] = (uint32)sub_800C6D4C(axes[0], 192);
    delta[1] = (uint32)sub_800C6D4C(axes[1], 192);
    delta[2] = (uint32)sub_800C6D4C(axes[2], 192);
    position[0] = origin[0] + delta[0];
    position[1] = origin[1] + delta[1];
    position[2] = origin[2] + delta[2];
    sub_8004F6DC(-1, sf_draft_guest_address(position), (sint32)0x8010B780u, 4096, 0);
    position[0] = origin[0] - delta[0];
    position[1] = origin[1] - delta[1];
    position[2] = origin[2] - delta[2];
    sub_8004F6DC(-1, sf_draft_guest_address(position), (sint32)0x8010B780u, 4096, 0);
    sub_8006AAF0(source, sf_draft_guest_address(origin), 0u);
    sub_800489F8((sint32)first);
    w_u8(first, r_u8(first) | 8u);
    sub_8002A404(first);
    sub_8002A404(second);
    identity = r_s16(first + 2u);
    table = r_u32(0x80115CCCu);
    linked = r_s16(table + 76u * (uint32)identity + 48u);
    if (linked != -1)
        sub_8002A404(r_u32(table + 76u * (uint32)linked + 52u));
    sample = (sub_800EC8F4() & 7u) << 3;
    impulse = r_u32(0x80010F34u + sample);
    state = r_u32(first + 12u);
    w_u32(state + 112u, r_u32(state + 112u));
    state = r_u32(first + 12u);
    w_u32(state + 116u, r_u32(state + 116u) + impulse);
    state = r_u32(first + 12u);
    value = r_u32(state + 120u);
    spin = r_u32(0x80010F38u + sample);
    w_u32(state + 120u, value);
    state = r_u32(first + 12u);
    w_u32(state + 240u, r_u32(state + 240u));
    state = r_u32(first + 12u);
    w_u32(state + 244u, r_u32(state + 244u));
    state = r_u32(first + 12u);
    w_u32(state + 248u, r_u32(state + 248u) + spin);
    identity = r_s16(first + 2u);
    sub_80015364(10u, 4u, identity, identity, 0, 0, 0, 0);
}

void sub_80066B10(sint32 identity, sint16 partner, sint32 entity_index, sint32 first_flag, sint16 second_flag, sint32 selector)
{
    uint32 state, count, table, record, entity, type_index, types, flags, args[3];
    FUNCTION_MARKER(0x80066B10u, "SCUS_942.40");
    /* TODO Bind the semantic selector input at integration dispatch */
    if (partner == selector)
    {
        state = r_u32(0x8011699Cu);
        if (state && (r_u32(state + 32u) & (1u << ((uint32)first_flag & 31u))))
            return;
        count = r_u32(0x8011698Cu) + 1u;
        w_u32(0x8011698Cu, count);
        if (count != 1u)
            return;
        if (entity_index != -1)
        {
            table = r_u32(0x80115CCCu);
            record = table + 76u * (uint32)entity_index;
            entity = r_u32(record + 52u);
            if (!(r_u8(entity + 1u) & 128u) && entity_index != 666)
            {
                type_index = r_u32(record);
                types = r_u32(0x80116B98u);
                if (r_s16(types + 20u * type_index) == 46)
                {
                    args[0] = (uint32)(sint32)(sint16)identity;
                    args[1] = (uint32)(sint32)partner;
                    sf_draft_call(0x800669F4u, 2u, args);
                    state = r_u32(0x8011699Cu);
                    if (state)
                    {
                        flags = r_u32(state + 20u);
                        w_u32(state + 20u, flags | (1u << ((uint32)(sint32)second_flag & 31u)));
                    }
                }
            }
        }
        if ((uint8)sub_8006C180())
            sub_8006C7CC();
        args[0] = (uint32)(sint32)(sint16)first_flag;
        args[1] = 105u;
        args[2] = 0u;
        sf_draft_call(0x80017970u, 3u, args);
        return;
    }
    if (entity_index == -1)
        return;
    table = r_u32(0x80115CCCu);
    record = table + 76u * (uint32)entity_index;
    entity = r_u32(record + 52u);
    if ((r_u8(entity + 1u) & 128u) || entity_index == 666)
        return;
    type_index = r_u32(record);
    types = r_u32(0x80116B98u);
    if (r_s16(types + 20u * type_index) != 46)
        return;
    state = r_u32(0x8011699Cu);
    if (state && (r_u32(state + 20u) & (1u << ((uint32)(sint32)second_flag & 31u))))
        return;
    if ((uint8)sub_8006C180())
        sub_8006C7CC();
    args[0] = (uint32)(sint32)(sint16)identity;
    args[1] = (uint32)(sint32)partner;
    sf_draft_call(0x800669F4u, 2u, args);
    args[0] = (uint32)(sint32)second_flag;
    args[1] = 100u;
    args[2] = 1u;
    sf_draft_call(0x80017970u, 3u, args);
}

uint32 sub_80017D7C(uint32 callback)
{
    uint32 result = 0u;
    uint16 item;
    FUNCTION_MARKER(0x80017D7Cu, "SCUS_942.40");
    /* TODO Bind the entry callback input at integration dispatch */
    if (callback)
        result = sf_draft_call(callback, 0u, NULL);
    if (!result)
        return result;
    item = (uint16)sub_80085D04(result, 100);
    if (item == 65535u)
        return 65535u;
    return sub_800861AC(item, 1);
}

uint32 sub_80080584(sint32 initial_count)
{
    uint32 iteration = 0u, offset = 0u, record, object, kind, index, state, table, value, count;
    FUNCTION_MARKER(0x80080584u, "SCUS_942.40");
    /* TODO Bind the entry count input at integration dispatch */
    if (initial_count > 0)
    {
        do
        {
            record = r_u32(SF_DRAFT_GP + 3620u) + offset;
            object = r_u32(record + 4u);
            kind = r_u32(record + 16u);
            index = r_u32(record + 12u);
            if (!kind)
            {
                state = r_u32(object + 16u);
                if (!r_u32(state + 32u))
                    sub_80080494((sint32)index);
            }
            if ((sint32)kind >= 2)
            {
                state = r_u32(object + 16u);
                if (!r_u32(state + 32u))
                {
                    table = r_u32(SF_DRAFT_GP + 3372u);
                    value = r_u32(table + 60u * index + 4u);
                    w_u32(state + 32u, value & 0x7FFFFFFFu);
                }
            }
            count = r_u32(SF_DRAFT_GP + 3304u);
            iteration += 1u;
            offset += 20u;
        } while ((sint32)iteration < (sint32)count);
    }
    return (uint32)sub_800818D8();
}

uint32 sub_800520B0(uint32 packet, uint32 start, uint32 delta, uint32 end, sint32 kind, uint32 textured)
{
    uint32 d0, s0, e0, s1, e1, d2, s2, e2, d1, value, random, index, horizontal;
    uint32 middle[3], centre[3], first[3], second[3], third[3], x, y, z, result = 6u;
    FUNCTION_MARKER(0x800520B0u, "SCUS_942.40");
    d0 = sf_character_event_read(delta, 4);
    s0 = sf_character_event_read(start, 4);
    e0 = sf_character_event_read(end, 4);
    s1 = sf_character_event_read(start + 4u, 4);
    e1 = sf_character_event_read(end + 4u, 4);
    d2 = sf_character_event_read(delta + 8u, 4);
    s2 = sf_character_event_read(start + 8u, 4);
    e2 = sf_character_event_read(end + 8u, 4);
    value = s0 + (uint32)((sint32)d0 >> 1);
    middle[0] = (uint32)((sint32)(value + e0) >> 1);
    centre[0] = (uint32)((sint32)(value + middle[0]) >> 1);
    middle[2] = (uint32)((sint32)(s2 + (uint32)((sint32)d2 >> 1) + e2) >> 1);
    d1 = sf_character_event_read(delta + 4u, 4);
    sf_character_event_write(packet, centre[0], 4);
    value = sf_character_event_read(delta + 4u, 4);
    middle[1] = (uint32)((sint32)(s1 + (uint32)((sint32)d1 >> 1) + e1) >> 1);
    s1 = sf_character_event_read(start + 4u, 4);
    centre[1] = (uint32)((sint32)(s1 + (uint32)((sint32)value >> 1) + middle[1]) >> 1);
    sf_character_event_write(packet + 4u, centre[1], 4);
    d2 = sf_character_event_read(delta + 8u, 4);
    s2 = sf_character_event_read(start + 8u, 4);
    centre[2] = (uint32)((sint32)(s2 + (uint32)((sint32)d2 >> 1) + middle[2]) >> 1);
    sf_character_event_write(packet + 8u, centre[2], 4);
    s0 = sf_character_event_read(start, 4);
    s1 = sf_character_event_read(start + 4u, 4);
    first[0] = s0 - centre[0];
    first[1] = s1 - centre[1];
    s2 = sf_character_event_read(start + 8u, 4);
    d0 = sf_character_event_read(delta, 4);
    first[2] = s2 - centre[2];
    second[0] = first[0] + d0;
    d1 = sf_character_event_read(delta + 4u, 4);
    d2 = sf_character_event_read(delta + 8u, 4);
    second[1] = first[1] + d1;
    second[2] = first[2] + d2;
    random = (sub_800EC8F4() & 15u) + 8u;
    for (index = 0u; index < 3u; ++index)
    {
        value = (middle[index] - centre[index]) * random;
        third[index] = (uint32)((sint32)value >> 3);
    }
    if (kind == 3 || kind == 6)
    {
        horizontal = kind == 3 ? 0u : 2u;
        if (textured)
            sub_80051E08(packet + 40u,
                (sint32)(centre[horizontal] + first[horizontal]), (sint32)(centre[1] + first[1]),
                (sint32)(centre[horizontal] + second[horizontal]), (sint32)(centre[1] + second[1]),
                (sint32)(centre[horizontal] + third[horizontal]), (sint32)(centre[1] + third[1]));
        for (index = 0u; index < 3u; ++index)
        {
            x = index == 0u ? first[horizontal] : index == 1u ? second[horizontal] : third[horizontal];
            y = index == 0u ? first[1] : index == 1u ? second[1] : third[1];
            z = index == 0u ? first[2u - horizontal] : index == 1u ? second[2u - horizontal] : third[2u - horizontal];
            result = (uint32)sub_800EC124((sint32)y, (sint32)x);
            sf_character_event_write(packet + 80u + 6u * index, result, 2);
            result = sub_800EA904((sint32)(y * y + x * x));
            sf_character_event_write(packet + 82u + 6u * index, result, 2);
            sf_character_event_write(packet + 84u + 6u * index, z, 2);
        }
    }
    sf_character_event_write(packet + 98u, 0u, 2);
    return result;
}

uint32 sub_80083B1C(uint32 first, uint32 second)
{
    uint32 flags[2] = {0u, 0u}, delta[3], point, index, shared, a, b, result, delta_token, flags_token;
    FUNCTION_MARKER(0x80083B1Cu, "SCUS_942.40");
    for (index = 0u; index < 2u; ++index)
    {
        point = index ? second : first;
        if ((sint32)sf_character_event_read(point, 4) >= 135) flags[index] |= 2u;
        if ((sint32)sf_character_event_read(point, 4) < -150) flags[index] |= 1u;
        if ((sint32)sf_character_event_read(point + 4u, 4) >= 73) flags[index] |= 8u;
        if ((sint32)sf_character_event_read(point + 4u, 4) < -88) flags[index] |= 4u;
    }
    if (!flags[0] && !flags[1])
        return 0u;
    for (index = 0u; index < 3u; ++index)
    {
        a = sf_character_event_read(first + 4u * index, 4);
        b = sf_character_event_read(second + 4u * index, 4);
        delta[index] = a - b;
    }
    shared = flags[0] & flags[1];
    delta_token = sf_draft_guest_address(delta);
    flags_token = sf_draft_guest_address(flags);
    if (shared == 1u || shared == 2u)
    {
        sub_8008398C(first, second, delta_token, flags_token);
        a = sf_character_event_read(first, 4);
        b = sf_character_event_read(second, 4);
        if (shared == 1u ? (sint32)a < (sint32)b : (sint32)b < (sint32)a)
        {
            result = sf_character_event_read(second + 4u, 4);
            sf_character_event_write(first + 4u, result, 4);
            goto copy_first_x;
        }
        result = shared == 1u ? (uint32)((sint32)b < (sint32)a) : (uint32)((sint32)a < (sint32)b);
        if (!result)
            return result;
        result = sf_character_event_read(first + 4u, 4);
        sf_character_event_write(second + 4u, result, 4);
        goto copy_second_x;
    }
    if (shared == 4u || shared == 8u)
    {
        sub_80083800(first, second, delta_token, flags_token);
        a = sf_character_event_read(first + 4u, 4);
        b = sf_character_event_read(second + 4u, 4);
        if (shared == 4u ? (sint32)a < (sint32)b : (sint32)b < (sint32)a)
        {
            sf_character_event_write(first + 4u, b, 4);
            goto copy_first_x;
        }
        result = shared == 4u ? (uint32)((sint32)b < (sint32)a) : (uint32)((sint32)a < (sint32)b);
        if (!result)
            return result;
        sf_character_event_write(second + 4u, a, 4);
        goto copy_second_x;
    }
    sub_80083800(first, second, delta_token, flags_token);
    return sub_8008398C(first, second, delta_token, flags_token);
copy_first_x:
    result = sf_character_event_read(second, 4);
    sf_character_event_write(first, result, 4);
    return result;
copy_second_x:
    result = sf_character_event_read(first, 4);
    sf_character_event_write(second, result, 4);
    return result;
}

static sint32 sf_native_pan_divide(sint32 numerator, sint32 denominator, uint32 site)
{
    if (!denominator)
        sf_native_arithmetic_exception(0x800C1CE0u, site);
    if (denominator == -1 && (uint32)numerator == 0x80000000u)
        sf_native_arithmetic_exception(0x800C1CE0u, site + 24u);
    return numerator / denominator;
}

void sub_800C1CE0(uint32 owner, sint16 channel, sint16 desired, sint16 duration, sint16 steps)
{
    uint32 table, record, kind, index, child, task, args[3], delta, magnitude, volume, bank, program;
    sint16 left, right, output_left, output_right;
    sint32 current, signed_delta, quotient, voice;
    FUNCTION_MARKER(0x800C1CE0u, "SCUS_942.40");
    if (channel == -1 || (sint32)r_u8(owner + 12u) - 1 < channel)
        return;
    table = r_u32(owner + 4u);
    record = table + 24u * (uint32)(sint32)channel;
    if (desired == -1)
        desired = (sint16)r_u16(record + 14u);
    kind = r_u16(record) & 31u;
    if (kind == 11u)
    {
        if (!r_u8(record + 5u))
            return;
        index = 0u;
        do
        {
            child = table + 24u * ((uint32)(sint32)(sint16)index + (uint32)(sint32)channel);
            if (r_s8(child + 40u) == -1)
                sub_800C1CE0(owner, (sint16)((uint32)(uint16)channel + index + 1u), desired, 1, 0);
            index += 1u;
        } while ((sint16)index < (sint32)r_u8(record + 5u));
        return;
    }
    if (kind == 0u || kind == 14u)
    {
        w_u16(record + 10u, (uint16)desired);
        return;
    }
    if (kind == 1u)
    {
        if (r_s8(record + 16u) == -1)
        {
            w_u16(record + 10u, (uint16)desired);
            return;
        }
        if (!steps)
        {
            volume = r_u8(record + 9u);
            bank = r_u8(record + 18u);
            w_u16(record + 10u, (uint16)desired);
            sub_800C34C0((sint16)volume, desired, sf_draft_guest_address(&left), sf_draft_guest_address(&right), (sint16)bank);
            if (r_s8(record + 16u) <= 0)
                return;
            index = 0u;
            do
            {
                voice = sub_800C3470((sint32)r_u32(record + 20u), (uint32)(sint32)(sint16)index);
                bank = r_u8(record + 2u);
                program = r_u8(record + 5u);
                bank = r_u32(0x801311B0u + 4u * bank);
                sub_800C31E8((sint32)bank, (sint32)program, (sint16)index, left, right,
                    sf_draft_guest_address(&output_left), sf_draft_guest_address(&output_right));
                sub_800F9F40((uint32)(sint32)(sint16)voice, output_left, output_right);
                index += 1u;
            } while ((sint16)index < r_s8(record + 16u));
            return;
        }
        current = r_s16(record + 10u);
        args[0] = (uint32)(sint32)duration;
        args[1] = (uint32)current;
        args[2] = (uint32)(sint32)desired;
        delta = sf_draft_call(0x800C3754u, 3u, args);
        signed_delta = (sint16)delta;
        if (!signed_delta)
            return;
        task = sub_800C46F0(3, (sint32)owner, channel);
        magnitude = (uint32)(signed_delta < 0 ? -signed_delta : signed_delta);
        if ((sint32)magnitude < steps)
        {
            quotient = sf_native_pan_divide(steps, signed_delta, 0x800C1FB8u);
            w_u16(task + 10u, (uint16)duration);
            goto interval;
        }
        quotient = sf_native_pan_divide(signed_delta, steps, 0x800C1FECu);
        w_u16(task + 14u, 0);
        w_u16(task + 10u, (uint16)quotient);
        goto destination;
    }
    if (kind != 2u || r_u8(record + 3u) == 99u)
        return;
    current = r_s16(record + 10u);
    if (desired == current)
        return;
    args[0] = (uint32)(sint32)duration;
    args[1] = (uint32)current;
    args[2] = (uint32)(sint32)desired;
    delta = sf_draft_call(0x800C3754u, 3u, args);
    task = sub_800C46F0(2, (sint32)owner, channel);
    signed_delta = (sint16)delta;
    magnitude = (uint32)(signed_delta < 0 ? -signed_delta : signed_delta);
    if ((sint32)magnitude < steps)
    {
        quotient = sf_native_pan_divide(steps, signed_delta, 0x800C2088u);
        w_u16(task + 10u, (uint16)duration);
interval:
        if (quotient < 0)
            quotient = (sint32)(0u - (uint32)quotient);
        w_u16(task + 8u, (uint16)quotient);
        magnitude = r_u16(task + 8u);
        w_u16(task + 14u, 1);
        w_u16(task + 12u, (uint16)magnitude);
    }
    else if (steps)
    {
        quotient = sf_native_pan_divide(signed_delta, steps, 0x800C20E4u);
        w_u16(task + 14u, 0);
        w_u16(task + 10u, (uint16)quotient);
    }
destination:
    w_u16(task + 16u, (uint16)desired);
    w_u16(task + 18u, (uint16)(0u - delta));
}

static uint32 sf_native_motion_integer(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - (uint32)((sint32)(0u - value) >> 12);
    return (uint32)((sint32)value >> 12);
}

sint32 sub_8003A8BC(sint32 request)
{
    uint32 object = (uint32)request, direction[4], endpoint[4], index, rotation, scale, origin;
    FUNCTION_MARKER(0x8003A8BCu, "SCUS_942.40");
    for (index = 0u; index < 4u; ++index)
        direction[index] = r_u32(0x80011B18u + 4u * index);
    rotation = sf_character_event_read(object + 20u, 4);
    sub_800E098C(sf_draft_guest_address(direction), (sint32)rotation, sf_draft_guest_address(direction));
    for (index = 0u; index < 3u; ++index)
    {
        scale = sf_character_event_read(object + 24u, 4);
        direction[index] = (uint32)sub_800C6D4C((sint32)direction[index], (sint32)scale);
    }
    for (index = 0u; index < 3u; ++index)
    {
        origin = sf_character_event_read(object, 4);
        endpoint[index] = sf_character_event_read(origin + 4u * index, 4) + direction[index];
    }
    endpoint[3] = sf_native_object_endpoint_padding(object);
    /* TODO Review stored endpoint token lifetime during integration */
    sf_character_event_write(object + 4u, sf_draft_guest_address(endpoint), 4);
    sf_character_event_write(object + 12u, 0xFFFFFFFFu, 4);
    return (uint8)sub_8003A3C8(request);
}

uint32 sub_8007ED18(uint32 object, uint32 input, uint32 output)
{
    uint32 source, matrix[8], translation[3], prior[3], destination[3], index, equal;
    FUNCTION_MARKER(0x8007ED18u, "SCUS_942.40");
    source = r_u32(object + 32u);
    for (index = 0u; index < 8u; ++index)
        matrix[index] = r_u32(source + 4u * index);
    for (index = 0u; index < 4u; ++index)
        matrix[index] = (matrix[index] & 65535u) | ((0u - (matrix[index] >> 16)) << 16);
    matrix[6] = 0u - matrix[6];
    equal = 1u;
    for (index = 0u; index < 4u; ++index)
    {
        if (matrix[index] != sf_character_event_read(input + 4u * index, 4))
        {
            equal = 0u;
            break;
        }
    }
    if (equal && (uint16)matrix[4] != (uint16)sf_character_event_read(input + 16u, 2))
        equal = 0u;
    if (equal)
        sub_800DC07C((sint32)object, output);
    else
    {
        for (index = 0u; index < 8u; ++index)
            sf_character_event_write(output + 2u * index,
                matrix[index >> 1] >> ((index & 1u) * 16u), 2);
        sf_character_event_write(output + 16u, matrix[4], 2);
    }
    translation[0] = matrix[5];
    translation[1] = matrix[6];
    translation[2] = matrix[7];
    for (index = 0u; index < 3u; ++index)
        prior[index] = sf_character_event_read(input + 20u + 4u * index, 4);
    for (index = 0u; index < 3u; ++index)
        destination[index] = sf_character_event_read(output + 20u + 4u * index, 4);
    if (translation[0] == prior[0])
        translation[0] = destination[0];
    else if (translation[1] != prior[1] && translation[2] != prior[2])
        goto write_translation;
    if (translation[1] == prior[1])
        translation[1] = destination[1];
    if (translation[2] == prior[2])
        translation[2] = destination[2];
    sub_800DC99C(object, sf_draft_guest_address(translation));
write_translation:
    sf_character_event_write(output + 20u, translation[0], 4);
    sf_character_event_write(output + 24u, translation[1], 4);
    sf_character_event_write(output + 28u, translation[2], 4);
    return translation[2];
}

uint32 sub_800546F0(uint32 effect)
{
    uint32 extent[4], position[4], projection[3], index, record, y, threshold, velocity;
    uint32 spawned, nested, random, result, half_a, half_b, fade, x, dx, z, dz, acceleration;
    sint32 node, previous = 0, next, child;
    FUNCTION_MARKER(0x800546F0u, "SCUS_942.40");
    for (index = 0u; index < 4u; ++index)
        extent[index] = r_u32(0x80011FB0u + 4u * index);
    result = extent[3];
    node = r_s16(effect + 30u);
    while (node >= 0)
    {
        record = 0x80137740u + 104u * (uint32)node;
        threshold = (uint32)(sint32)r_s16(effect + 28u);
        y = r_u32(record + 4u);
        next = r_s16(record + 38u);
        if ((sint32)y < (sint32)threshold)
        {
            if (!(node & 1) && (sint32)r_s16(SF_DRAFT_GP + 3708u) + 12 < 120)
            {
                velocity = r_u32(record + 20u);
                x = r_u32(record);
                w_u32(record + 20u, (uint32)((sint32)~velocity >> 3));
                position[0] = x;
                position[1] = (uint32)(sint32)r_s16(effect + 28u);
                position[2] = r_u32(record + 8u);
                position[3] = sf_native_particle_impact_padding(effect, node);
                sub_8004C38C(sf_draft_guest_address(position), sf_draft_guest_address(extent));
                sub_8004C5C8(1365, 3, 0);
                sub_8004C5F0(8, 0xEF9F9Fu);
                w_u32(SF_DRAFT_GP + 3348u, 802u);
                sub_8004C70C(record + 16u, 2047, 0);
                spawned = (uint32)sub_8004C0E8(6, 0);
                if (spawned)
                {
                    w_u8(spawned + 35u, 4);
                    w_u16(spawned + 26u, 0xD6EAu);
                    w_u16(spawned + 28u, 0);
                    w_u32(spawned + 44u, 9u);
                    w_u32(spawned + 48u, 0u);
                    sub_8004C7B0((sint32)spawned, 6);
                    w_u16(spawned + 26u, 0);
                    half_a = r_u8(effect + 38u);
                    child = r_s16(spawned + 30u);
                    w_u8(spawned + 38u, (uint8)half_a);
                    while (child >= 0)
                    {
                        random = sub_800EC8F4();
                        nested = 0x80137740u + 104u * (uint32)child;
                        velocity = (uint32)sub_800EA474((sint32)random);
                        w_u32(nested + 16u, (uint32)((sint32)velocity >> 8));
                        w_u32(nested + 20u, 0);
                        velocity = (uint32)sub_800EA3A4((sint32)random);
                        w_u32(nested + 24u, (uint32)((sint32)velocity >> 8));
                        sub_800C6EAC(nested, sf_draft_guest_address(projection));
                        fade = (uint32)(sint32)r_s8(effect + 38u);
                        fade = (uint32)((sint32)projection[2] >> 2) -
                            (uint32)((sint32)projection[2] >> 4) + fade - 16u;
                        w_u32(nested + 44u, (sint32)fade < 0 ? 0u : fade);
                        child = r_s16(nested + 38u);
                    }
                }
            }
            sub_8004BEDC((sint32)effect, (sint32)record, previous, node);
        }
        else
        {
            velocity = r_u32(record + 20u);
            previous = node;
            w_u32(record + 4u, y + sf_native_motion_integer(velocity));
            half_a = r_u16(record + 98u);
            half_b = r_u16(record + 100u);
            fade = r_u16(record + 94u);
            dz = r_u32(record + 24u);
            w_u16(record + 98u, (uint16)(half_a + half_b));
            x = r_u32(record);
            dx = r_u32(record + 16u);
            w_u16(record + 94u, (uint16)(fade - 3u));
            z = r_u32(record + 8u);
            w_u32(record, x + dx);
            w_u32(record + 8u, z + dz);
            acceleration = (uint32)(sint32)r_s16(effect + 26u);
            velocity = r_u32(record + 20u);
            w_u32(record + 20u, velocity + acceleration);
        }
        node = next;
        result = (uint32)node * 2u;
    }
    return result;
}

uint32 sub_8005C55C(uint32 entity)
{
    uint32 state, table, selected, index, body, output, flags;
    uint32 start[3], finish[3], padding[2];
    FUNCTION_MARKER(0x8005C55Cu, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        table = r_u32(0x80115C68u + 2864u);
        selected = (uint32)sub_8005B3A4(table, entity);
        table = r_u32(0x80115C68u + 2864u);
        start[0] = (uint32)(sint32)r_s16(table + 12u * selected);
        start[1] = (uint32)(sint32)r_s16(table + 12u * selected + 2u);
        start[2] = (uint32)(sint32)r_s16(table + 12u * selected + 4u);
        sub_8005B438(table, entity, sf_draft_guest_address(start), state);
        index = r_u8(state + 67u);
        table = r_u32(0x80115C68u + 2864u);
        finish[0] = (uint32)(sint32)r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        finish[1] = (uint32)(sint32)r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        finish[2] = (uint32)(sint32)r_s16(table + 12u * index + 4u);
        sf_native_path_endpoint_padding(entity, padding);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u8(output + 68u, 1);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 72u, finish[0]);
        w_u32(output + 76u, finish[1]);
        w_u32(output + 80u, finish[2]);
        w_u32(output + 84u, padding[1]);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 88u, start[0]);
        w_u32(output + 92u, start[1]);
        w_u32(output + 96u, start[2]);
        w_u32(output + 100u, padding[0]);
        w_u16(state + 48u, 32767);
        flags = r_u32(state + 32u);
        w_u8(state + 73u, (uint8)selected);
        w_u16(0x80115C68u + 3816u, 5);
        w_u32(state + 32u, flags | 0x1000u);
    }
    else if (!(r_u32(state + 32u) & 0x1000u))
    {
        w_u16(0x80115C68u + 3816u, 7);
        sub_8005C2AC(entity);
    }
    w_u16(0x80115C68u + 2868u, r_u16(entity + 2u));
    w_u8(state + 65u, 127);
    w_u8(state + 76u, 0);
    return 127u;
}

uint32 sub_8005BEB4(uint32 entity)
{
    uint32 state, table, selected, index, body, output, flags;
    uint32 start[3], finish[3], padding[2];
    FUNCTION_MARKER(0x8005BEB4u, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        table = r_u32(0x80115C68u + 2864u);
        selected = (uint32)sub_8005B3A4(table, entity);
        table = r_u32(0x80115C68u + 2864u);
        start[0] = (uint32)(sint32)r_s16(table + 12u * selected);
        start[1] = (uint32)(sint32)r_s16(table + 12u * selected + 2u);
        start[2] = (uint32)(sint32)r_s16(table + 12u * selected + 4u);
        sub_8005B438(table, entity, sf_draft_guest_address(start), state);
        index = r_u8(state + 67u);
        table = r_u32(0x80115C68u + 2864u);
        finish[0] = (uint32)(sint32)r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        finish[1] = (uint32)(sint32)r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        finish[2] = (uint32)(sint32)r_s16(table + 12u * index + 4u);
        sf_native_path_endpoint_padding(entity, padding);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u8(output + 68u, 1);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 72u, finish[0]);
        w_u32(output + 76u, finish[1]);
        w_u32(output + 80u, finish[2]);
        w_u32(output + 84u, padding[1]);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 88u, start[0]);
        w_u32(output + 92u, start[1]);
        w_u32(output + 96u, start[2]);
        w_u32(output + 100u, padding[0]);
        flags = r_u32(state + 32u);
        w_u16(state + 48u, 32767);
        w_u8(state + 73u, (uint8)(selected | 0x80u));
        w_u16(0x80115C68u + 3816u, 5);
        w_u8(state + 65u, 0);
        w_u32(state + 32u, flags | 0x1000u);
        return 5u;
    }
    flags = r_u32(state + 32u) & 0x1000u;
    if (flags)
        return flags;
    flags = r_u8(state + 73u) & 0x80u;
    if (flags)
    {
        sub_80028F3C(r_s16(entity + 2u), 46);
        flags = r_u8(state + 73u) & 0x7Fu;
        w_u8(state + 73u, (uint8)flags);
    }
    else
        w_u16(state + 48u, 0);
    return flags;
}

uint32 sub_8005C09C(uint32 entity)
{
    uint32 state, table, index, body, output, flags;
    uint32 start[3], finish[3], padding[2];
    FUNCTION_MARKER(0x8005C09Cu, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        index = r_u8(state + 67u);
        table = r_u32(0x80115C68u + 2864u);
        start[0] = (uint32)(sint32)r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        start[1] = (uint32)(sint32)r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        start[2] = (uint32)(sint32)r_s16(table + 12u * index + 4u);
        sub_8005B438(table, entity, sf_draft_guest_address(start), state);
        index = r_u8(state + 73u);
        table = r_u32(0x80115C68u + 2864u);
        finish[0] = (uint32)(sint32)r_s16(table + 12u * index);
        index = r_u8(state + 73u);
        finish[1] = (uint32)(sint32)r_s16(table + 12u * index + 2u);
        index = r_u8(state + 73u);
        finish[2] = (uint32)(sint32)r_s16(table + 12u * index + 4u);
        sf_native_path_endpoint_padding(entity, padding);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u8(output + 68u, 1);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 72u, finish[0]);
        w_u32(output + 76u, finish[1]);
        w_u32(output + 80u, finish[2]);
        w_u32(output + 84u, padding[1]);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 88u, start[0]);
        w_u32(output + 92u, start[1]);
        w_u32(output + 96u, start[2]);
        w_u32(output + 100u, padding[0]);
        flags = r_u32(state + 32u);
        w_u16(state + 48u, 32767);
        w_u16(0x80115C68u + 3816u, 5);
        w_u8(state + 65u, 0);
        w_u32(state + 32u, flags | 0x1000u);
        return 5u;
    }
    flags = r_u32(state + 32u) & 0x1000u;
    if (flags)
        return flags;
    body = r_u32(entity + 16u);
    flags = r_u32(body);
    w_u16(0x80115C68u + 3816u, 5);
    flags &= 0x400u;
    if (flags)
        return flags;
    index = r_u8(state + 67u);
    flags = r_u8(state + 73u);
    if (flags == index)
        w_u16(state + 48u, 0);
    else
    {
        w_u8(state + 73u, (uint8)index);
        return (uint32)sub_80028F3C(r_s16(entity + 2u), 46);
    }
    return flags;
}

uint32 sub_8005C728(uint32 entity)
{
    uint32 state, table, index, body, output, flags, result, x, z;
    uint32 start[3], finish[3], padding[2];
    FUNCTION_MARKER(0x8005C728u, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        index = r_u8(state + 67u);
        table = r_u32(0x80115C68u + 2864u);
        start[0] = (uint32)(sint32)r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        start[1] = (uint32)(sint32)r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        start[2] = (uint32)(sint32)r_s16(table + 12u * index + 4u);
        sub_8005B438(table, entity, sf_draft_guest_address(start), state);
        index = r_u8(state + 73u);
        table = r_u32(0x80115C68u + 2864u);
        finish[0] = (uint32)(sint32)r_s16(table + 12u * index);
        index = r_u8(state + 73u);
        finish[1] = (uint32)(sint32)r_s16(table + 12u * index + 2u);
        index = r_u8(state + 73u);
        finish[2] = (uint32)(sint32)r_s16(table + 12u * index + 4u);
        sf_native_path_endpoint_padding(entity, padding);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u8(output + 68u, 1);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 72u, finish[0]);
        w_u32(output + 76u, finish[1]);
        w_u32(output + 80u, finish[2]);
        w_u32(output + 84u, padding[1]);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 88u, start[0]);
        w_u32(output + 92u, start[1]);
        w_u32(output + 96u, start[2]);
        w_u32(output + 100u, padding[0]);
        w_u16(state + 48u, 32767);
        flags = r_u32(state + 32u);
        index = r_u8(state + 67u);
        w_u8(state + 73u, (uint8)index);
        w_u16(SF_DRAFT_GP + 3816u, 7);
        w_u32(state + 32u, flags | 0x1000u);
        w_u8(state + 65u, 127);
        w_u8(state + 76u, 0);
        result = r_u16(entity + 2u);
        w_u16(SF_DRAFT_GP + 2868u, (uint16)result);
        return result;
    }
    result = r_u32(state + 32u) & 0x1000u;
    if (result)
        return result;
    w_u8(state + 65u, 127);
    w_u8(state + 76u, 0);
    index = r_u16(entity + 2u);
    w_u16(SF_DRAFT_GP + 3816u, 7);
    w_u16(SF_DRAFT_GP + 2868u, (uint16)index);
    sub_8005C2AC(entity);
    result = (uint32)(sint32)r_s16(state + 48u);
    if ((sint32)result <= 0)
    {
        x = r_u32(state);
        w_u8(state + 65u, 0);
        w_u16(SF_DRAFT_GP + 2872u, 65535);
        flags = r_u32(state + 32u);
        w_u32(state, 0u - x);
        z = r_u32(state + 8u);
        w_u32(state + 32u, flags | 0x1000u);
        result = 0u - z;
        w_u32(state + 8u, result);
    }
    return result;
}

uint32 sub_8005C2AC(uint32 entity)
{
    uint32 state, table, index, body, step_x, step_z, current_x, current_z;
    uint32 direction[3], token, first, second, result;
    sint32 point_x, point_z;
    FUNCTION_MARKER(0x8005C2ACu, "SCUS_942.40");
    state = r_u32(entity + 28u);
    index = r_u8(state + 73u);
    table = r_u32(0x80115C68u + 2864u);
    point_x = r_s16(table + 12u * index);
    index = r_u8(state + 73u);
    r_s16(table + 12u * index + 2u);
    index = r_u8(state + 73u);
    point_z = r_s16(table + 12u * index + 4u);
    body = r_u32(entity + 12u);
    step_x = sf_native_motion_integer(r_u32(body + 80u));
    body = r_u32(entity + 12u);
    sf_native_motion_integer(r_u32(body + 84u));
    body = r_u32(entity + 12u);
    step_z = sf_native_motion_integer(r_u32(body + 88u));
    body = r_u32(entity + 12u);
    current_x = r_u32(body + 64u) + step_x;
    body = r_u32(entity + 12u);
    r_u32(body + 68u);
    body = r_u32(entity + 12u);
    current_z = r_u32(body + 72u) + step_z;
    direction[0] = (uint32)point_x - current_x;
    direction[1] = 0u;
    direction[2] = (uint32)point_z - current_z;
    token = sf_draft_guest_address(direction);
    sub_800C720C(token, token);
    first = r_u32(state) * direction[0];
    second = r_u32(state + 8u) * direction[2];
    result = first + second;
    if ((sint32)result <= 0)
        w_u16(state + 48u, 0);
    return result;
}

uint32 sub_80050584(sint16 identity, uint32 position)
{
    uint32 effect, active, record, input, delta, old, table, entity, model, x, y, z;
    sint32 node, previous;
    FUNCTION_MARKER(0x80050584u, "SCUS_942.40");
    effect = sub_8004FCB4((sint16)((uint16)identity | 0x4000u));
    if (!effect)
        return 1u;
    active = r_u32(0x80115C68u + 2712u);
    node = r_s16(effect + 30u);
    if (effect == active)
    {
        x = sf_character_event_read(position, 4);
        y = sf_character_event_read(position + 4u, 4);
        z = sf_character_event_read(position + 8u, 4);
        w_u32(0x8011CE38u, x);
        w_u32(0x8011CE3Cu, y);
        w_u32(0x8011CE40u, z);
        input = sf_character_event_read(position + 12u, 4);
        w_u32(0x8011CE44u, input);
    }
    while (node >= 0)
    {
        record = 0x80137740u + 104u * (uint32)node;
        previous = r_s16(effect + 8u);
        input = sf_character_event_read(position, 4);
        delta = input - (uint32)previous;
        old = r_u32(record);
        w_u32(record, old + (uint32)((sint32)delta >> 2));
        previous = r_s16(effect + 10u);
        input = sf_character_event_read(position + 4u, 4);
        delta = input - (uint32)previous;
        old = r_u32(record + 4u);
        w_u32(record + 4u, old + (uint32)((sint32)delta >> 2));
        previous = r_s16(effect + 12u);
        input = sf_character_event_read(position + 8u, 4);
        node = r_s16(record + 38u);
        delta = input - (uint32)previous;
        old = r_u32(record + 8u);
        w_u32(record + 8u, old + (uint32)((sint32)delta >> 2));
    }
    table = r_u32(0x80115CCCu);
    entity = r_u32(table + 76u * ((uint16)identity & 0xFFFu) + 52u);
    model = r_u32(entity + 8u);
    if (model)
        w_u8(effect + 38u, (uint8)((uint32)sub_800D0028((sint32)model) + 15u));
    input = sf_character_event_read(position, 4);
    w_u16(effect + 8u, (uint16)input);
    input = sf_character_event_read(position + 4u, 4);
    w_u16(effect + 10u, (uint16)input);
    input = sf_character_event_read(position + 8u, 4);
    w_u16(effect + 12u, (uint16)input);
    return 0u;
}

uint32 sub_8002FD18(sint32 phase)
{
    uint32 count, index = 0u, entry, kind, link, table, entity, state, flags, result, message;
    sint32 identity, health;
    FUNCTION_MARKER(0x8002FD18u, "SCUS_942.40");
    count = r_u32(0x80116B74u);
    w_u32(SF_DRAFT_GP + 552u, 0);
    w_u16(SF_DRAFT_GP + 556u, 65535);
    w_u16(SF_DRAFT_GP + 558u, 65535);
    if ((sint32)count <= 0)
        return 0xFFFFFFFFu;
    for (;;)
    {
        entry = r_u32(0x80130F10u + 4u * index);
        identity = -1;
        if (entry)
        {
            kind = r_u32(entry + 8u);
            if (kind == 1u)
            {
                link = r_u32(entry + 72u);
                identity = r_u16(link + 20u) & 1023u;
                kind = r_u32(entry + 8u);
            }
        }
        else
            kind = r_u32(entry + 8u);
        if (kind != 2u)
            w_u32(0x801168F0u, entry);
        if (identity == -1)
        {
            result = r_u32(entry + 8u);
            index += 1u;
            if (result != 2u)
                return result;
        }
        else
        {
            table = r_u32(0x80115CCCu);
            entity = r_u32(table + 76u * (uint32)identity + 52u);
            result = r_u8(entity + 34u);
            if (result != 2u)
                return result;
            state = r_u32(entity + 20u);
            flags = r_u32(state + 212u);
            w_u32(state + 212u, flags & 0xFFFF3FFFu);
            result = (uint32)sub_80075F98((sint32)r_u32(entity + 8u));
            if (result)
            {
                w_u32(SF_DRAFT_GP + 552u, result);
                w_u16(SF_DRAFT_GP + 556u, (uint16)identity);
                if (result & 1u)
                {
                    state = r_u32(entity + 24u);
                    health = r_s16(state + 8u);
                    if (health > 0 && r_u32(SF_DRAFT_GP + 536u) == 1u &&
                        r_u8(0x8010C38Du + ((uint32)phase << 5)) && health != 32767)
                    {
                        message = r_u16(SF_DRAFT_GP + 560u);
                        if (message == 65535u)
                        {
                            result = (uint32)sub_80085EB0((uint16)identity, r_u32(0x8011628Cu), 8, 0);
                            w_u16(SF_DRAFT_GP + 560u, (uint16)result);
                        }
                        else
                            sub_80086540((uint16)message, 8u);
                        state = r_u32(entity + 20u);
                        flags = r_u32(state + 212u);
                        w_u32(state + 212u, flags | 0x8000u);
                    }
                }
                state = r_u32(entity + 20u);
                result = r_u32(state + 212u) | 0x4000u;
                w_u32(state + 212u, result);
                return result;
            }
            state = r_u32(entity + 20u);
            flags = r_u32(state + 212u);
            w_u16(SF_DRAFT_GP + 558u, (uint16)identity);
            w_u32(state + 212u, flags & 0xFFFF3FFFu);
            index += 1u;
        }
        if ((sint32)index >= (sint32)count)
            return index * 4u;
    }
}

uint32 sub_8002F5D8(sint32 mode)
{
    uint32 phase, camera, state, first, second, setting, saved, model, flags, result;
    uint32 args[3] = {1u, 0u, 0u};
    FUNCTION_MARKER(0x8002F5D8u, "SCUS_942.40");
    if (sub_8002F598() < mode)
    {
        if (!mode)
        {
            /* TODO Link the unrecorded state-reset handler */
            sf_draft_call(0x8001D018u, 3u, args);
            w_u32(SF_DRAFT_GP + 536u, 1u);
        }
        else
        {
            if (mode <= 0)
                return 1u;
            if (mode == 1)
            {
                sub_8001CEF0(1, 0u, 0);
                phase = r_u32(0x80115FB8u);
                setting = r_u8(0x8010C38Du + (phase << 5)) ? 1u : 5u;
                camera = r_u32(0x80115D84u);
                state = r_u32(0x80116B9Cu);
                first = r_u32(camera);
                second = r_u32(state + 8u);
                w_u32(SF_DRAFT_GP + 536u, setting);
            }
            else if (mode == 2)
            {
                sub_8001CF84(1, 0u, 0);
                phase = r_u32(0x80115FB8u);
                if (phase == 12u)
                {
                    w_u32(SF_DRAFT_GP + 536u, 3u);
                    sub_80044848(3);
                    camera = r_u32(0x80115D84u);
                    saved = r_u32(SF_DRAFT_GP + 568u);
                    w_u8(camera + 3392u, 1);
                    first = r_u32(0x80115D84u);
                    w_u32(camera + 3356u, saved);
                    sub_80018994(first, 1, 8, 1);
                }
                else if (phase == 13u)
                {
                    w_u32(SF_DRAFT_GP + 536u, 2u);
                    sub_80015B68(0, 0);
                    sub_80044848(2);
                    saved = r_u32(SF_DRAFT_GP + 564u);
                    w_u8(0x8013D470u, 1);
                    w_u32(0x8013D44Cu, saved);
                    sub_80018994(0x8013C730u, 1, 8, 1);
                }
                else if (phase == 18u)
                {
                    w_u32(SF_DRAFT_GP + 536u, 4u);
                    sub_80044848(5);
                }
                camera = r_u32(0x80115D84u);
                state = r_u32(0x80116B9Cu);
                first = r_u32(camera);
                second = r_u32(state + 8u);
            }
            else
                return 2u;
            sub_800C8218((sint32)first, (sint32)second);
        }
    }
    if ((uint32)mode < 3u)
    {
        flags = r_u32(SF_DRAFT_GP + 2540u);
        result = 1u << ((uint32)mode & 31u);
        w_u32(SF_DRAFT_GP + 2540u, flags | result);
        return result;
    }
    camera = r_u32(0x80115D84u);
    state = r_u32(0x80116B9Cu);
    first = r_u32(camera);
    second = r_u32(state + 8u);
    sub_800C818C((sint32)first, (sint32)second);
    state = r_u32(0x80116B9Cu);
    model = r_u32(state + 8u);
    result = r_u8(model + 8u) & 0xEFu;
    w_u8(model + 8u, (uint8)result);
    return result;
}

sint32 sub_8002F804(void)
{
    sint32 mode, next;
    uint32 changed = 0u, state, camera, model, position, phase, first, second, third, fourth, flags;
    uint32 args[3] = {0u, 0u, 0u};
    FUNCTION_MARKER(0x8002F804u, "SCUS_942.40");
    mode = sub_8002F598();
    if (mode == 0)
    {
        /* TODO Link the unrecorded state-reset handler */
        sf_draft_call(0x8001D018u, 3u, args);
        changed = 1u;
    }
    else if (mode == 1)
    {
        sub_8001CEF0(0, 0u, 0);
        changed = 1u;
    }
    else if (mode == 2)
    {
        if ((uint8)sub_8001C960(8))
        {
            phase = r_u32(0x80115FB8u);
            if (phase == 12u)
            {
                state = r_u32(0x80115D84u);
                if (!r_u32(state + 3028u))
                    w_u32(SF_DRAFT_GP + 568u, r_u32(state + 3084u));
                else
                {
                    first = r_u32(state + 3084u);
                    second = r_u32(state + 3088u);
                    third = r_u32(state + 3092u);
                    w_u32(0x80115EA0u, first);
                    w_u32(0x80115EA4u, second);
                    w_u32(0x80115EA8u, third);
                    fourth = r_u32(state + 3096u);
                    w_u32(0x80115EACu, fourth);
                }
            }
            else if (phase == 13u)
            {
                if (!r_u32(0x8013D304u))
                    w_u32(SF_DRAFT_GP + 564u, r_u32(0x8013D33Cu));
                else
                {
                    first = r_u32(0x8013D33Cu);
                    second = r_u32(0x8013D340u);
                    w_u32(0x80115E9Cu, first);
                    w_u32(0x80115EA0u, second);
                    third = r_u32(0x8013D344u);
                    fourth = r_u32(0x8013D348u);
                    w_u32(0x80115EA4u, third);
                    w_u32(0x80115EA8u, fourth);
                }
            }
        }
        sub_8001CF84(0, 0u, 0);
        changed = 1u;
    }
    camera = r_u32(0x80115D84u);
    state = r_u32(0x80116B9Cu);
    first = r_u32(camera);
    model = r_u32(state + 8u);
    w_u32(SF_DRAFT_GP + 536u, 0);
    sub_800C818C((sint32)first, (sint32)model);
    state = r_u32(0x80116B9Cu);
    position = r_u32(state + 8u);
    flags = r_u8(position + 8u);
    w_u8(position + 8u, (uint8)(flags & 0xEFu));
    if (r_u32(0x80116984u))
        sub_80044848(1);
    if (changed)
    {
        flags = r_u32(SF_DRAFT_GP + 2540u);
        w_u32(SF_DRAFT_GP + 2540u, flags & ~(1u << ((uint32)mode & 31u)));
    }
    next = sub_8002F598();
    if (next >= 0)
    {
        flags = r_u32(SF_DRAFT_GP + 2540u);
        w_u32(SF_DRAFT_GP + 2540u, flags & ~(1u << ((uint32)next & 31u)));
        return (sint32)sub_8002F5D8(next);
    }
    return next;
}

static uint32 sf_native_texture_uv_divide(uint32 product, sint32 denominator, uint32 site)
{
    if (!denominator)
        sf_native_arithmetic_exception(0x80051E08u, site);
    if (denominator == -1 && product == 0x80000000u)
        sf_native_arithmetic_exception(0x80051E08u, site + 24u);
    return (uint32)((sint32)product / denominator);
}

uint32 sub_80051E08(uint32 packet, sint32 x0, sint32 y0, sint32 x1, sint32 y1, sint32 x2, sint32 y2)
{
    static const uint32 divide_sites[3][2] = {
        {0x80051E30u, 0x80051E78u},
        {0x80051F1Cu, 0x80051F64u},
        {0x80051FF8u, 0x80052040u}
    };
    uint32 xs[3] = {(uint32)x0, (uint32)x1, (uint32)x2};
    uint32 ys[3] = {(uint32)y0, (uint32)y1, (uint32)y2};
    uint32 index, delta, scale, product, u, v, base_u, base_v, page = 0u, offset, result = 0u;
    sint32 denominator;
    FUNCTION_MARKER(0x80051E08u, "SCUS_942.40");
    for (index = 0u; index < 3u; ++index)
    {
        delta = (uint32)(sint32)r_s16(SF_DRAFT_GP + 2816u);
        scale = (uint32)(sint32)r_s16(SF_DRAFT_GP + 2808u);
        product = (xs[index] - delta) * scale;
        denominator = r_s16(SF_DRAFT_GP + 2824u);
        u = sf_native_texture_uv_divide(product, denominator, divide_sites[index][0]);
        delta = (uint32)(sint32)r_s16(SF_DRAFT_GP + 2820u);
        scale = (uint32)(sint32)r_s16(SF_DRAFT_GP + 2812u);
        product = (ys[index] - delta) * scale;
        denominator = r_s16(SF_DRAFT_GP + 2828u);
        v = sf_native_texture_uv_divide(product, denominator, divide_sites[index][1]);
        base_u = (uint32)(sint32)r_s16(SF_DRAFT_GP + 2800u);
        if (index == 1u)
            sf_character_event_write(packet + 22u, r_u16(SF_DRAFT_GP + 2796u), 2);
        else if (index == 2u)
            sf_character_event_write(packet + 30u, r_u16(SF_DRAFT_GP + 2792u), 2);
        base_v = (uint32)(sint32)r_s16(SF_DRAFT_GP + 2804u);
        v = base_v + scale - v;
        if (!index)
            page = r_u16(SF_DRAFT_GP + 2792u) & 31u;
        offset = (page >= 16u ? page - 16u : page) << 6;
        result = (base_u + u - offset) << 1;
        sf_character_event_write(packet + 20u + 8u * index, result, 1);
        sf_character_event_write(packet + 21u + 8u * index, v, 1);
    }
    return result;
}

uint32 sub_8008C10C(sint32 identity, sint16 message, sint32 slot)
{
    uint32 table, record, entity, type_index, types, kind, text = 0u, callback, args[2], result;
    sint32 type;
    FUNCTION_MARKER(0x8008C10Cu, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    record = table + 76u * (uint32)identity;
    entity = r_u32(record + 52u);
    type = 666;
    if (identity != 666)
    {
        type_index = r_u32(record);
        types = r_u32(0x80116B98u);
        type = r_s16(types + 20u * type_index);
    }
    kind = r_u8(entity + 34u);
    if (kind == 11u)
    {
        if (!r_u32(0x8012F9B8u) && type == 79)
            text = 0x80116380u;
    }
    else if ((kind == 13u && (r_u32(entity) & 10u) == 10u) ||
        (!r_u32(0x8012F9B8u) && (type == 120 || type == 87 ||
        (uint32)type - 121u < 2u || (uint32)type - 123u < 2u)))
        text = 0x80116380u;
    else if (kind == 9u && (r_u8(entity) & 16u))
    {
        callback = r_u32(0x80115C68u + 1828u);
        if (callback)
        {
            args[0] = (uint32)(sint32)(sint16)identity;
            args[1] = 666u;
            if (identity != 666)
            {
                table = r_u32(0x80115CCCu);
                type_index = r_u32(table + 76u * (uint32)identity);
                types = r_u32(0x80116B98u);
                args[1] = (uint32)(sint32)r_s16(types + 20u * type_index);
            }
            callback = r_u32(0x80115C68u + 1828u);
            text = sf_draft_call(callback, 2u, args);
        }
    }
    else
    {
        callback = r_u32(0x80115C68u + 1832u);
        if (callback)
        {
            args[0] = (uint32)(sint32)(sint16)identity;
            args[1] = (uint32)(sint32)message;
            text = sf_draft_call(callback, 2u, args);
        }
    }
    if (!text)
        text = sub_8008B5BC(message);
    result = 65535u;
    if (sub_800EC8A4(text))
        result = sub_80085EB0((uint16)identity, text, -1, 0);
    w_u16(0x80121758u + 6u * (uint32)slot, (uint16)result);
    return result;
}

uint32 sub_800CF5AC(uint32 texture, uint32 output)
{
    uint32 count, cursor, word, next, page = 0u, row = 0u, candidate, value;
    uint32 minimum = 65535u, maximum = 0u;
    FUNCTION_MARKER(0x800CF5ACu, "SCUS_942.40");
    count = r_u16(texture + 4u);
    cursor = texture + 24u;
    do
    {
        word = r_u32(cursor);
        candidate = (word >> 16) & 31u;
        if ((candidate & 15u) < 6u)
            candidate += 6u;
        if (page && page != candidate)
            return 1u;
        page = candidate;
        candidate = ((word >> 24) & 127u) + 480u;
        if (row && row != candidate)
            return 2u;
        row = candidate;
        value = word & 65535u;
        if (maximum < value) maximum = value;
        if (minimum >= value) minimum = value;
        next = r_u32(cursor + 4u);
        value = next & 65535u;
        if (maximum < value) maximum = value;
        if (minimum >= value) minimum = value;
        value = next >> 16;
        if (maximum < value) maximum = value;
        if (minimum >= value) minimum = value;
        count -= 1u;
        cursor += 16u;
    } while ((sint32)count > 0);
    sf_character_event_write(output, (page << 6) + ((minimum & 255u) >> 1), 2);
    sf_character_event_write(output + 2u, (minimum >> 8) + (page >= 16u ? 256u : 0u), 2);
    sf_character_event_write(output + 4u, ((maximum & 255u) - (minimum & 255u) + 1u) >> 1, 2);
    sf_character_event_write(output + 6u, (maximum >> 8) - (minimum >> 8) + 1u, 2);
    sf_character_event_write(output + 8u, 768u, 2);
    sf_character_event_write(output + 10u, row, 2);
    return 0u;
}

static uint32 sf_native_transform_translation_add(uint32 first, uint32 second, uint32 site)
{
    uint32 result = first + second;
    if ((~(first ^ second) & (first ^ result)) & 0x80000000u)
        sf_native_arithmetic_exception(0x80077DB0u, site);
    return result;
}

void sub_80077DB0(uint32 input, uint32 output)
{
    uint32 matrix = 0x8012DB60u, pass, control[5], translated[3], columns[3][3], packed[8];
    uint32 xy, z, first, second, third, index;
    FUNCTION_MARKER(0x80077DB0u, "SCUS_942.40");
    for (pass = 0u; pass < 2u; ++pass)
    {
        for (index = 0u; index < 5u; ++index)
            control[index] = r_u32(matrix + 4u * index);
        for (index = 0u; index < 5u; ++index)
            xport_gte_write_control(index, control[index]);
        for (index = 0u; index < 3u; ++index)
            sf_gte_write_data(9u + index, r_u32(input + 20u + 4u * index));
        sf_gte_execute(0x49E012u);
        for (index = 0u; index < 3u; ++index)
            translated[index] = sf_gte_read_data(25u + index);
        first = r_u16(input);
        second = r_u32(input + 4u);
        third = r_u32(input + 12u);
        xy = first | (second & 0xFFFF0000u);
        sf_gte_write_data(0u, xy);
        sf_gte_write_data(1u, third);
        sf_gte_execute(0x486012u);
        first = r_u16(input + 2u);
        second = r_u32(input + 8u);
        third = (uint32)(sint32)r_s16(input + 14u);
        xy = first | (second << 16);
        for (index = 0u; index < 3u; ++index)
            columns[0][index] = sf_gte_read_data(9u + index);
        sf_gte_write_data(0u, xy);
        sf_gte_write_data(1u, third);
        sf_gte_execute(0x486012u);
        first = r_u16(input + 4u);
        second = r_u32(input + 8u);
        z = r_u32(input + 16u);
        xy = first | (second & 0xFFFF0000u);
        for (index = 0u; index < 3u; ++index)
            columns[1][index] = sf_gte_read_data(9u + index);
        sf_gte_write_data(0u, xy);
        sf_gte_write_data(1u, z);
        sf_gte_execute(0x486012u);
        for (index = 0u; index < 3u; ++index)
            columns[2][index] = sf_gte_read_data(9u + index);
        packed[0] = (columns[0][0] & 65535u) | (columns[1][0] << 16);
        packed[1] = (columns[2][0] & 65535u) | (columns[0][1] << 16);
        packed[2] = (columns[1][1] & 65535u) | (columns[2][1] << 16);
        packed[3] = (columns[0][2] & 65535u) | (columns[1][2] << 16);
        packed[4] = columns[2][2];
        first = r_u32(matrix + 20u);
        second = r_u32(matrix + 24u);
        third = r_u32(matrix + 28u);
        packed[5] = sf_native_transform_translation_add(translated[0], first, 0x80077F0Cu);
        packed[6] = sf_native_transform_translation_add(translated[1], second, 0x80077F10u);
        packed[7] = sf_native_transform_translation_add(translated[2], third, 0x80077F14u);
        if (!pass)
        {
            for (index = 0u; index < 8u; ++index)
                sf_character_event_write(output + 4u * index, packed[index], 4);
            matrix = 0x80130CD8u;
        }
        else
        {
            for (index = 0u; index < 8u; ++index)
                xport_gte_write_control(index, packed[index]);
        }
    }
}

uint32 sub_80050258(sint16 identity, uint32 position, sint32 size)
{
    uint32 index, player, effect, table, entity, model, result, count, cursor, base, record, tried;
    sint32 node;
    FUNCTION_MARKER(0x80050258u, "SCUS_942.40");
    index = (uint16)identity & 0xFFFu;
    player = index == (uint32)(sint32)r_s16(0x801169A0u);
    sub_8004C5DC(16u, 0x808080u);
    w_u32(0x80115C68u + 3348u, 16u);
    effect = sub_8004F378(-1, position, 2, (sint32)player,
        (sint16)((uint16)identity | 0x4000u), size, 0);
    if (effect)
    {
        table = r_u32(0x80115CCCu);
        entity = r_u32(table + 76u * index + 52u);
        w_u32(effect, player ? 0x80FF0000u : 0x8000FF00u);
        result = sub_800EC8F4() & 15u;
        w_u8(effect + 39u, (uint8)result);
        model = r_u32(entity + 8u);
        if (model)
        {
            result = (uint32)sub_800D0028((sint32)model) + 15u;
            w_u8(effect + 38u, (uint8)result);
        }
        return result;
    }
    result = r_u32(0x80116AB0u);
    if (index != result)
        return result;
    count = r_u32(0x80115C68u + 2676u);
    cursor = (uint32)(sint32)r_s16(0x80115C68u + 2708u);
    if ((sint32)count <= 0)
        return result;
    base = r_u32(0x80115C68u + 3256u);
    record = base + 52u * cursor;
    cursor += 1u;
    tried = 0u;
    for (;;)
    {
        record += 52u;
        if ((sint32)cursor >= (sint32)count)
        {
            record = base + 52u;
            cursor = 1u;
        }
        node = r_s16(record + 30u);
        if (node >= 0 && r_s16(0x80137764u + 104u * (uint32)node) != -32768)
        {
            /* TODO Link the unrecorded effect-chain cleanup dependency */
            return sf_draft_call(0x8004C06Cu, 1u, &record);
        }
        count = r_u32(0x80115C68u + 2676u);
        tried += 1u;
        result = (uint32)((sint32)tried < (sint32)count);
        cursor += 1u;
        if (!result)
            return result;
    }
}

uint32 sub_8002E390(uint32 entity, uint32 value)
{
    uint32 identity, model, table, linked, related, type, types, state, flags, other;
    sint32 source_id, related_id, health;
    FUNCTION_MARKER(0x8002E390u, "SCUS_942.40");
    identity = (uint32)(sint32)r_s16(entity + 2u);
    model = r_u32(entity + 8u);
    table = r_u32(0x80115CCCu);
    linked = r_u32(table + 76u * identity + 48u);
    w_u32(entity + 4u, value);
    if (r_u8(model + 10u) & 8u)
        sub_800D8F60((sint32)model);
    if (linked == 0xFFFFFFFFu)
        return linked * 4u;
    table = r_u32(0x80115CCCu);
    related = r_u32(table + 76u * linked + 52u);
    if (r_u8(related) & 2u)
        sub_80015364(20u, 5u, r_s16(entity + 2u), (sint32)linked, 0, 0, 0, 0);
    if (r_u32(related + 4u) >= value)
        return 666u;
    w_u32(related + 4u, value);
    if (linked != 666u)
    {
        table = r_u32(0x80115CCCu);
        type = r_u32(table + 76u * linked);
        types = r_u32(0x80116B98u);
        if (r_s16(types + 20u * type) == 52 && !value)
        {
            model = r_u32(related + 8u);
            if (r_u8(model + 10u) & 8u)
                sub_800D8F60((sint32)model);
            flags = r_u8(related);
            state = r_u32(related + 24u);
            w_u8(related, (uint8)(flags | 0x80u));
            w_u16(state + 8u, 0);
        }
    }
    state = r_u32(related + 24u);
    w_u16(state + 12u, 0);
    state = r_u32(related + 24u);
    other = r_u16(entity + 2u);
    w_u16(state + 4u, (uint16)other);
    source_id = r_s16(entity + 2u);
    state = r_u32(related + 24u);
    related_id = r_s16(related + 2u);
    health = r_s16(state + 8u);
    return (uint32)sub_80069CB0(-1, source_id, related_id, (sint16)health, 15);
}

uint32 sub_8002E55C(uint32 entity, sint16 type)
{
    uint32 health, related, counterpart = entity, table, linked, source, destination, previous, model, result;
    sint32 maximum, current, state;
    FUNCTION_MARKER(0x8002E55Cu, "SCUS_942.40");
    health = r_u32(entity + 24u);
    maximum = r_s16(health + 6u);
    current = r_s16(health + 8u);
    state = current < maximum / 3 ? 2 : current < (2 * maximum) / 3;
    if (type == 44)
    {
        related = entity;
        counterpart = (uint32)sub_8002A634(r_s16(entity + 2u), 56);
        source = r_u32(related + 24u);
        destination = r_u32(counterpart + 24u);
    }
    else
    {
        linked = (uint32)(sint32)r_s16(entity + 2u);
        table = r_u32(0x80115CCCu);
        linked = r_u32(table + 76u * linked + 48u);
        related = r_u32(table + 76u * linked + 52u);
        source = r_u32(counterpart + 24u);
        destination = r_u32(related + 24u);
    }
    result = r_u16(source + 8u);
    w_u16(destination + 8u, (uint16)result);
    previous = r_u32(related + 4u);
    if ((uint32)state != previous)
    {
        model = r_u32(r_u32(related + 8u) + 12u);
        w_u32(counterpart + 4u, (uint32)state);
        w_u32(related + 4u, (uint32)state);
        /* Retain the original reads without reproducing guest local storage */
        r_u32(model + 20u);
        r_u32(model + 24u);
        r_u32(model + 28u);
        r_s16(model + 4u);
        result = 0u - (uint32)(sint32)r_s16(model + 10u);
        r_s16(model + 16u);
        if (!previous)
            return sub_8002E13C(related);
    }
    return result;
}

static uint32 sf_native_clip_quotient(uint32 product, uint32 divisor)
{
    if (!divisor)
        _break(7u, 0u);
    if (divisor == 0xFFFFFFFFu && product == 0x80000000u)
        _break(6u, 0u);
    return (uint32)((sint32)product / (sint32)divisor);
}

sint32 sub_8004C414(uint32 first, uint32 second, uint32 extent)
{
    uint32 first_x, second_x, first_z, second_z, dx, dz, a, b, c, d, quotient;
    uint32 midpoint[3], size[4];
    FUNCTION_MARKER(0x8004C414u, "SCUS_942.40");
    second_x = sf_character_event_read(second, 4u);
    first_x = sf_character_event_read(first, 4u);
    second_z = sf_character_event_read(second + 8u, 4u);
    first_z = sf_character_event_read(first + 8u, 4u);
    dx = second_x - first_x;
    dz = second_z - first_z;
    if (!dx)
    {
        size[0] = 0u;
        size[1] = sf_character_event_read(extent + 4u, 4u);
        size[2] = sf_character_event_read(extent + 8u, 4u);
        midpoint[0] = sf_character_event_read(first, 4u);
        a = sf_character_event_read(first + 4u, 4u);
        b = sf_character_event_read(second + 4u, 4u);
        midpoint[1] = (uint32)((sint32)(a + b) >> 1);
        a = sf_character_event_read(first + 8u, 4u);
        b = sf_character_event_read(second + 8u, 4u);
        midpoint[2] = (uint32)((sint32)(a + b) >> 1);
        size[3] = sf_native_segment_extent_padding(first, second, extent);
        return sub_8004C38C(sf_draft_guest_address(midpoint), sf_draft_guest_address(size));
    }
    if (!dz)
    {
        size[0] = sf_character_event_read(extent, 4u);
        size[1] = sf_character_event_read(extent + 4u, 4u);
        size[2] = 0u;
        a = sf_character_event_read(first, 4u);
        b = sf_character_event_read(second, 4u);
        midpoint[0] = (uint32)((sint32)(a + b) >> 1);
        a = sf_character_event_read(first + 4u, 4u);
        b = sf_character_event_read(second + 4u, 4u);
        midpoint[1] = (uint32)((sint32)(a + b) >> 1);
        midpoint[2] = sf_character_event_read(first + 8u, 4u);
        size[3] = sf_native_segment_extent_padding(first, second, extent);
        return sub_8004C38C(sf_draft_guest_address(midpoint), sf_draft_guest_address(size));
    }
    quotient = sf_native_clip_quotient(dz << 8, dx);
    w_u32(SF_DRAFT_GP + 2732u, 3u);
    a = sf_character_event_read(first, 4u);
    b = sf_character_event_read(first + 4u, 4u);
    c = sf_character_event_read(first + 8u, 4u);
    w_u32(0x8011CE48u, a);
    w_u32(0x8011CE4Cu, b);
    w_u32(0x8011CE50u, c);
    d = sf_character_event_read(first + 12u, 4u);
    w_u32(0x8011CE54u, d);
    a = sf_character_event_read(second, 4u);
    b = sf_character_event_read(second + 4u, 4u);
    c = sf_character_event_read(second + 8u, 4u);
    w_u32(0x8011CE58u, a);
    w_u32(0x8011CE5Cu, b);
    w_u32(0x8011CE60u, c);
    d = sf_character_event_read(second + 12u, 4u);
    w_u32(0x8011CE64u, d);
    w_u32(0x8011CE68u, 127u);
    a = sf_character_event_read(extent + 4u, 4u);
    w_u32(0x8011CE6Cu, a);
    w_u32(SF_DRAFT_GP + 2728u, quotient);
    return (sint32)a;
}

uint32 sub_80083800(uint32 first, uint32 second, uint32 slope, uint32 flags)
{
    uint32 cursor = flags, point, other, denominator, x, y, product;
    uint32 dx = 0u, dy = 0u;
    FUNCTION_MARKER(0x80083800u, "SCUS_942.40");
    do
    {
        point = cursor == flags ? first : second;
        denominator = sf_character_event_read(slope, 4u);
        other = cursor < flags + 4u;
        if (denominator)
        {
            if ((sf_character_event_read(cursor, 4u) & 2u) && !(sf_character_event_read(flags + 4u * other, 4u) & 2u))
            {
                x = sf_character_event_read(point, 4u);
                product = sf_character_event_read(slope + 4u, 4u);
                dx = x - 134u;
                product *= dx;
                dy = sf_native_clip_quotient(product, denominator);
                y = sf_character_event_read(point + 4u, 4u);
                sf_character_event_write(point, x - dx, 4u);
                sf_character_event_write(point + 4u, y - dy, 4u);
            }
            if ((sf_character_event_read(cursor, 4u) & 1u) && !(sf_character_event_read(flags + 4u * other, 4u) & 1u))
            {
                x = sf_character_event_read(point, 4u);
                product = sf_character_event_read(slope + 4u, 4u);
                dx = x + 150u;
                product *= dx;
                denominator = sf_character_event_read(slope, 4u);
                dy = sf_native_clip_quotient(product, denominator);
                y = sf_character_event_read(point + 4u, 4u);
                sf_character_event_write(point, x - dx, 4u);
                sf_character_event_write(point + 4u, y - dy, 4u);
            }
            if (sf_character_event_read(point + 4u, 4u) + 88u >= 161u)
            {
                x = sf_character_event_read(point, 4u);
                y = sf_character_event_read(point + 4u, 4u);
                sf_character_event_write(point, x + dx, 4u);
                sf_character_event_write(point + 4u, y + dy, 4u);
                return 0u;
            }
        }
        cursor += 4u;
    } while ((sint32)cursor < (sint32)(flags + 8u));
    return 1u;
}

uint32 sub_8008398C(uint32 first, uint32 second, uint32 slope, uint32 flags)
{
    uint32 cursor = flags, point, other, denominator, x, y, product;
    uint32 dy = 0u, dx = 0u;
    FUNCTION_MARKER(0x8008398Cu, "SCUS_942.40");
    do
    {
        point = cursor == flags ? first : second;
        denominator = sf_character_event_read(slope + 4u, 4u);
        other = cursor < flags + 4u;
        if (denominator)
        {
            if ((sf_character_event_read(cursor, 4u) & 8u) && !(sf_character_event_read(flags + 4u * other, 4u) & 8u))
            {
                y = sf_character_event_read(point + 4u, 4u);
                product = sf_character_event_read(slope, 4u);
                dy = y - 72u;
                product *= dy;
                dx = sf_native_clip_quotient(product, denominator);
                y = sf_character_event_read(point + 4u, 4u);
                x = sf_character_event_read(point, 4u);
                sf_character_event_write(point + 4u, y - dy, 4u);
                sf_character_event_write(point, x - dx, 4u);
            }
            if ((sf_character_event_read(cursor, 4u) & 4u) && !(sf_character_event_read(flags + 4u * other, 4u) & 4u))
            {
                y = sf_character_event_read(point + 4u, 4u);
                product = sf_character_event_read(slope, 4u);
                dy = y + 88u;
                product *= dy;
                denominator = sf_character_event_read(slope + 4u, 4u);
                dx = sf_native_clip_quotient(product, denominator);
                y = sf_character_event_read(point + 4u, 4u);
                x = sf_character_event_read(point, 4u);
                sf_character_event_write(point + 4u, y - dy, 4u);
                sf_character_event_write(point, x - dx, 4u);
            }
            x = sf_character_event_read(point, 4u);
            if (x + 150u >= 285u)
            {
                y = sf_character_event_read(point + 4u, 4u);
                sf_character_event_write(point, x + dx, 4u);
                sf_character_event_write(point + 4u, y + dy, 4u);
                return 0u;
            }
        }
        cursor += 4u;
    } while ((sint32)cursor < (sint32)(flags + 8u));
    return 1u;
}

uint32 sub_8005123C(uint32 position, sint32 size, sint32 mode)
{
    uint32 direction[4], extent[4], height, random, effect;
    sint16 selected_height;
    FUNCTION_MARKER(0x8005123Cu, "SCUS_942.40");
    direction[0] = r_u32(0x80011F80u);
    direction[1] = r_u32(0x80011F84u);
    direction[2] = r_u32(0x80011F88u);
    direction[3] = r_u32(0x80011F8Cu);
    extent[0] = (uint32)size - 1u;
    extent[1] = extent[0];
    extent[2] = extent[0];
    if (r_s16(SF_DRAFT_GP + 3708u) + 16 >= 120)
        return 0u;
    if (r_s16(0x80130C88u) == 8)
        height = sf_character_event_read(position + 4u, 4u) - 96u;
    else
        height = sf_character_event_read(position + 4u, 4u);
    selected_height = (sint16)sub_800511A0((sint32)height);
    extent[3] = sf_native_effect_size_padding(position, size, mode);
    sub_8004C38C(position, sf_draft_guest_address(extent));
    random = sub_800EC8F4();
    sub_8004C654((sint32)((random & 31u) + 4u), mode);
    w_u32(SF_DRAFT_GP + 3348u, 1104u);
    random = sub_800EC8F4();
    sub_8004C70C(sf_draft_guest_address(direction), (sint32)(((random & 3u) << 15) | 32767u), 0);
    random = sub_800EC8F4();
    effect = (uint32)sub_8004C0E8((sint32)((random & 7u) + 1u), 0);
    if (effect)
    {
        w_u8(effect + 35u, 2u);
        w_u16(effect + 26u, 0xD6EAu);
        w_u32(effect + 44u, 7u);
        w_u16(effect + 28u, (uint16)selected_height);
        w_u32(effect + 48u, 3u);
        random = sub_800EC8F4();
        sub_8004C7B0((sint32)effect, (sint32)((random & 7u) + 1u));
        w_u8(effect + 38u, 236u);
    }
    return effect;
}

sint32 sub_800DE958(uint32 bounds, uint32 matrix, uint32 output)
{
    sint32 components[9], result;
    uint32 column, row, end, start;
    FUNCTION_MARKER(0x800DE958u, "SCUS_942.40");
    for (column = 0u; column < 3u; ++column)
        for (row = 0u; row < 3u; ++row)
            components[3u * column + row] = (sint16)sf_character_event_read(matrix + 2u * column + 6u * row, 2u);
    for (column = 0u; column < 3u; ++column)
    {
        for (row = 0u; row < 3u; ++row)
        {
            end = sf_character_event_read(bounds + 16u + 4u * column, 4u);
            start = sf_character_event_read(bounds + 4u * column, 4u);
            result = sub_800C6D4C(components[3u * column + row], (sint32)(end - start));
            sf_character_event_write(output + 16u + 16u * column + 4u * row, (uint32)result, 4u);
        }
    }
    sub_800E2274(bounds, matrix, output);
    return 0;
}

void sub_800549DC(uint32 effect)
{
    uint32 point[3], projected[3], packed[3], record, colour, mode, vertex, parameter, value, code;
    sint32 current, previous, life, angle, trig, radius, product, depth;
    uint32 failed;
    FUNCTION_MARKER(0x800549DCu, "SCUS_942.40");
    previous = 0;
    current = r_s16(effect + 30u);
    packed[2] = 0x7FFFFFFFu;
    while (current >= 0)
    {
        record = 0x80137740u + 104u * (uint32)current;
        life = r_s16(record + 36u);
        angle = r_s16(record + 98u);
        if (life <= 0)
            goto next_particle;
        if (life < (sint32)r_u8(effect + 34u))
        {
            colour = r_u32(record + 32u);
            value = r_u32(effect);
            w_u32(record + 32u, colour - value);
        }
        colour = r_u32(record + 32u);
        mode = r_u8(effect + 37u);
        if (mode == 3u || mode == 6u)
        {
            failed = 0u;
            for (vertex = 0u; vertex < 3u; ++vertex)
            {
                parameter = 80u + 6u * vertex;
                trig = sub_800EA474(angle + r_s16(record + parameter));
                radius = r_s16(record + parameter + 2u);
                product = (sint32)((uint32)radius * (uint32)trig);
                value = r_u32(record + (mode == 3u ? 0u : 8u));
                point[mode == 3u ? 0u : 2u] = value + (uint32)(product >> 12);
                trig = sub_800EA3A4(angle + r_s16(record + parameter));
                radius = r_s16(record + parameter + 2u);
                product = (sint32)((uint32)radius * (uint32)trig);
                value = r_u32(record + 4u);
                point[1] = value + (uint32)(product >> 12);
                radius = r_s16(record + parameter + 4u);
                value = r_u32(record + (mode == 3u ? 8u : 0u));
                point[mode == 3u ? 2u : 0u] = value + (uint32)radius;
                sub_800C6EAC(sf_draft_guest_address(point), sf_draft_guest_address(projected));
                depth = (sint32)projected[2];
                if (mode == 6u && vertex == 0u)
                    packed[0] = (uint16)projected[0] - (projected[1] << 16);
                if (depth <= 0)
                {
                    failed = 1u;
                    break;
                }
                if (vertex < 2u)
                    packed[vertex] = (uint16)projected[0] - (projected[1] << 16);
                else
                {
                    previous = current;
                    packed[2] = (uint16)projected[0] - (projected[1] << 16);
                }
            }
            if (failed)
                sub_8004BEDC((sint32)effect, (sint32)record, previous, current);
        }
        if (packed[2] != 0x7FFFFFFFu)
        {
            code = r_u32(effect + 4u) & 0x8000u ? 0x24000000u : 0x20000000u;
            if (colour & 0xFF000000u)
                colour &= 0xFFFFFFu;
            w_u32(record + 52u, colour | code);
            if (r_u32(effect + 4u) & 0x200u)
                w_u8(record + 55u, r_u8(record + 55u) | 2u);
            w_u32(record + 56u, packed[0]);
            if (code == 0x24000000u)
            {
                w_u32(record + 64u, packed[1]);
                w_u32(record + 72u, packed[2]);
            }
            else
            {
                w_u32(record + 60u, packed[1]);
                w_u32(record + 64u, packed[2]);
            }
            depth = (sint32)projected[2];
            value = (uint32)(depth >> 2) - (uint32)(depth >> 4);
            value += (uint32)(sint32)r_s8(effect + 38u) - 16u;
            w_u32(record + 44u, (sint32)value < 0 ? 0u : value);
        }
next_particle:
        current = r_s16(record + 38u);
    }
}

uint32 sub_800540DC(uint32 effect)
{
    uint32 camera, camera_node, detached_node, projected[3], point[3], record, primitive;
    uint32 value, phase, sample, colour[3], grey, index, enabled, result;
    uint16 basis[9];
    sint32 current, previous, size, prior_y, difference, scale, product, dimension, adjusted, depth;
    FUNCTION_MARKER(0x800540DCu, "SCUS_942.40");
    camera = r_u32(0x80115D84u);
    sub_80018430(camera, sf_draft_guest_address(&camera_node));
    camera = r_u32(0x80115D84u);
    current = r_s16(effect + 30u);
    scale = (sint32)r_u8(effect + 35u) * 16;
    if (!camera)
        camera_node = sf_native_particle_camera_input(effect);
    grey = r_u8(camera_node + 6u) & 16u;
    for (index = 0u; index < 9u; ++index)
    {
        value = r_u16(r_u32(r_u32(camera)) + 2u * index);
        basis[index] = (uint16)(index & 1u ? 0u - value : value);
    }
    previous = 0;
    enabled = 0u;
    record = 0x80137740u + 104u * (uint32)current;
    for (index = 0u; index < 3u; ++index)
    {
        product = (sint32)((uint32)(sint32)(sint16)basis[1u + 3u * index] * (uint32)scale);
        point[index] = r_u32(record + 4u * index) + (uint32)(product >> 12);
    }
    sub_800C6EAC(sf_draft_guest_address(point), sf_draft_guest_address(projected));
    size = 0;
    if ((sint32)projected[2] > 0 && projected[0] + 255u < 511u)
    {
        prior_y = (sint32)projected[1];
        sub_800C6EAC(record, sf_draft_guest_address(projected));
        difference = (sint32)((uint32)prior_y - projected[1]);
        if ((sint32)projected[1] < prior_y)
        {
            size = (sint32)((uint32)difference << 6);
            if ((sint32)r_u32(effect) >= 0 && r_s16(effect + 28u) == 3)
                size = (sint32)((uint32)difference << 7);
            if (size > 32767)
                size = 32767;
        }
    }
    if (r_u8(effect + 37u))
    {
        if (!size)
        {
            camera = r_u32(0x80115D84u);
            result = (uint32)sub_80018430(camera, sf_draft_guest_address(&detached_node));
            current = r_s16(effect + 30u);
            while (current >= 0)
            {
                record = 0x80137740u + 104u * (uint32)current;
                if (!camera)
                    detached_node = sf_native_particle_camera_input(effect);
                result = (uint32)sub_800C7B68((sint32)detached_node, (sint32)(record + 40u));
                current = r_s16(record + 38u);
            }
            w_u8(effect + 37u, 0u);
            return result;
        }
    }
    else if (size)
    {
        enabled = 1u;
        w_u8(effect + 37u, 1u);
    }
    result = (uint32)current << 1;
    while (current >= 0)
    {
        record = 0x80137740u + 104u * (uint32)current;
        primitive = record + 40u;
        if (current != r_s16(effect + 30u))
            sub_800C6EAC(record, sf_draft_guest_address(projected));
        depth = (sint32)projected[2];
        if (depth <= 0)
        {
            if (r_s16(effect + 32u) >= 0)
                previous = current;
            else
                sub_8004BEDC((sint32)effect, (sint32)record, previous, current);
            goto next_sprite;
        }
        if (r_s16(effect + 28u) == 1)
        {
            value = r_u32(SF_DRAFT_GP + 2648u);
            sample = r_u32(0x801169A4u);
            w_u32(SF_DRAFT_GP + 2648u, value + 1u);
            product = (sint32)((uint32)sub_800EA474((sint32)sample) + 8192u);
            phase = r_u32(SF_DRAFT_GP + 2644u);
            value = r_u32(SF_DRAFT_GP + 2648u);
            phase += (uint32)(product >> 6);
            sample = phase * ((value + 1u) & 1u);
            w_u32(SF_DRAFT_GP + 2644u, phase);
            product = (sint32)((uint32)size * (uint32)sub_800EA474((sint32)sample));
            value = r_u32(SF_DRAFT_GP + 2648u);
            phase = r_u32(SF_DRAFT_GP + 2644u);
            sample = phase * ((value + 1u) & 3u);
            w_u16(record + 68u, (uint16)((uint32)size + (uint32)(product >> 14)));
            product = (sint32)((uint32)size * (uint32)sub_800EA474((sint32)sample));
            scale = r_s16(SF_DRAFT_GP + 2724u);
            dimension = (sint32)((uint32)size + (uint32)(product >> 15)) >> 1;
            product = (sint32)((uint32)(sint32)(sint16)dimension * (uint32)(4096 - scale));
            w_u16(record + 70u, (uint16)dimension);
            adjusted = (sint32)((uint32)dimension + (uint32)(product >> 12));
            w_u16(record + 70u, (uint16)adjusted);
            adjusted = ((sint16)adjusted >> 8) - 120;
            value = r_u16(0x8012C7B0u);
            w_u16(record + 44u, (uint16)(projected[0] - (value - 192u)));
            value = r_u16(0x8012C7B2u);
            w_u16(record + 46u, (uint16)(0u - projected[1] - (uint32)adjusted - value));
        }
        else
        {
            dimension = size;
            if ((sint32)r_u32(effect) < 0 && r_s16(record + 98u) == 3 && dimension < 16384)
                dimension = (sint32)((uint32)dimension << 1);
            value = r_u16(0x8012C7B0u);
            w_u16(record + 44u, (uint16)(projected[0] - (value - 192u)));
            value = r_u16(0x8012C7B2u);
            w_u16(record + 68u, (uint16)dimension);
            w_u16(record + 70u, (uint16)dimension);
            w_u16(record + 46u, (uint16)(0u - projected[1] - (value - 120u)));
        }
        value = (uint32)(depth >> 2) - (uint32)(depth >> 4);
        value += (uint32)(sint32)r_s8(effect + 38u) - 16u;
        w_u32(record + 76u, (sint32)value < 0 ? 0u : value);
        w_u32(primitive, r_u32(primitive) & 0x7FFFFFFFu);
        if (grey)
        {
            w_u8(record + 60u, 0u);
            colour[0] = r_u8(record + 34u);
            colour[1] = r_u8(record + 33u);
            colour[2] = r_u8(record + 32u);
            w_u8(record + 62u, 0u);
            w_u8(record + 61u, (uint8)((colour[0] + colour[1] + colour[2]) >> 2));
        }
        else
        {
            w_u8(record + 60u, (uint8)r_u32(record + 32u));
            w_u8(record + 61u, (uint8)(r_u32(record + 32u) >> 8));
            w_u8(record + 62u, (uint8)r_u16(record + 34u));
        }
        previous = current;
        if (r_u32(effect + 4u) & 0x200000u)
            sub_800CDBC8(primitive, (sint32)projected[2]);
next_sprite:
        current = r_s16(record + 38u);
        result = (uint32)current << 1;
    }
    if (enabled)
    {
        current = r_s16(effect + 30u);
        while (current >= 0)
        {
            record = 0x80137740u + 104u * (uint32)current;
            result = (uint32)sub_800C7B20((sint32)camera_node, (sint32)(record + 40u));
            current = r_s16(record + 38u);
        }
    }
    return result;
}

void sub_80025204(sint32 actor, sint32 event)
{
    sint16 identity = (sint16)actor;
    sint32 action, target, linked, type;
    uint32 object, state, handled, finish, args[4], value, offset, target_object;
    FUNCTION_MARKER(0x80025204u, "SCUS_942.40");
    object = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)identity + 52u);
    handled = 0u;
    finish = 0u;
    switch (event)
    {
    case 34:
        if (!(r_u32(r_u32(object + 16u)) & 0x200u) && !r_s16(0x80116AE6u))
        {
            value = sf_draft_call(0x8006CB3Cu, 0u, NULL) & 255u;
            if (value && !(r_u32(r_u32(object + 12u) + 404u) & 0x100u))
            {
                sf_draft_call(0x8006CA48u, 0u, NULL);
                sf_draft_call(0x80017E60u, 0u, NULL);
                sub_80016F90(1);
                sub_800354E8();
                sub_80028F3C(identity, 35);
                sub_80028F3C(identity, 92);
                handled = 1u;
            }
            else
            {
                action = -1;
                type = r_u16(SF_DRAFT_GP + 3632u);
                switch (type)
                {
                case 20:
                case 21:
                case 24:
                    state = r_u32(object + 16u);
                    if (!(r_u32(state) & 0x100000u) && r_u8(state + 8u) != 2u)
                        action = type == 20 ? 47 : type == 21 ? 50 : 48;
                    break;
                case 22:
                case 23:
                    args[0] = (uint32)(sint32)r_s16(0x80116A9Au);
                    if (sf_draft_call(0x8008CDE4u, 1u, args) & 255u)
                    {
                        action = 36;
                        if (type == 23)
                        {
                            state = r_u32(object + 16u);
                            if (!(r_u32(state) & 0x100000u) && r_u8(state + 8u) != 2u)
                                action = 65;
                        }
                    }
                    break;
                case 35:
                    sub_80028F3C(identity, 35);
                    target = r_s16(0x80116A9Au);
                    if (target != -1)
                        sub_80015364(r_u8(SF_DRAFT_GP + 3632u), 4u, identity, target, 0, 0, 0, 0);
                    handled = 1u;
                    break;
                case 36:
                    action = 64;
                    break;
                }
                if (action >= 0)
                {
                    sub_80028F3C(identity, action);
                    handled = 1u;
                    finish = 1u;
                }
            }
        }
        if (!handled && r_u32(0x80115E80u) - 2u >= 2u)
        {
            sub_80028F3C(identity, 35);
            if (!r_s16(0x80116AE6u))
            {
                value = (uint8)sub_8008B164((sint32)object, 5, 0);
                if (!value)
                    value = (uint8)sub_8008B164((sint32)object, 6, 0);
                if (!value)
                    value = (uint8)sub_8008B164((sint32)object, 7, 0);
                if (value && !r_u32(0x80115E80u))
                    sub_80028F3C(identity, 23);
                else
                {
                    if (r_u32(r_u32(r_u32(object + 12u) + 408u) + 60u) == 5u)
                        sub_80028F3C(identity, 5);
                    sub_80028F3C(identity, 79);
                }
            }
        }
        else if (r_u32(0x80115E80u))
            sub_80028F3C(identity, 35);
        break;
    case 35:
        finish = 1u;
        break;
    case 36:
    case 65:
        finish = 1u;
        if ((uint8)sub_8008CF8C(1))
        {
            args[0] = (uint32)event;
            sf_draft_call(0x80090CDCu, 1u, args);
        }
        sub_80028F3C(identity, 35);
        break;
    case 47:
    case 50:
    case 64:
        value = r_u16(SF_DRAFT_GP + 3632u);
        finish = 1u;
        if (value)
        {
            target = r_s16(0x80116A9Au);
            if (target != -1)
                sub_80015364(value & 255u, 4u, identity, target, 0, 0, 0, 0);
        }
        sub_80028F3C(identity, 35);
        break;
    case 49:
        finish = 1u;
        sub_80028F3C(identity, 35);
        break;
    default:
        sub_80028F3C(identity, 35);
        break;
    }
    if (!finish || identity < 0 || identity != (sint32)r_u32(0x801169D4u))
        return;
    if (event == 34)
    {
        target = r_s16(0x80116A9Au);
        if (target != -1)
        {
            target_object = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)target + 52u);
            linked = (sint32)r_u32(target_object + 4u);
            if (linked == -1)
            {
                if (r_u8(target_object + 34u) != 2u)
                    goto end_target;
                linked = sub_8002A528(r_s16(target_object + 2u), 119);
            }
            else
            {
                if (linked == 666)
                    goto end_target;
                offset = 76u * (uint32)linked;
                value = r_u32(r_u32(0x80115CCCu) + offset);
                type = r_s16(r_u32(0x80116B98u) + 20u * value);
                if (type == 34)
                {
                    args[0] = (uint32)(sint32)(sint16)linked;
                    args[1] = r_u8(target_object + 34u) == 9u ? 0xFFFFFFFFu : 0xFFFFFFFEu;
                    sf_draft_call(0x8002CFACu, 2u, args);
                    linked = (sint32)r_u32(r_u32(0x80115CCCu) + offset + 48u);
                }
                if (linked == 666)
                    goto end_target;
                value = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)linked);
                if (r_s16(r_u32(0x80116B98u) + 20u * value) != 119)
                    goto end_target;
            }
            args[0] = object;
            args[1] = target_object;
            args[2] = 0x801193F0u;
            args[3] = (uint32)linked;
            sf_draft_call(0x80024FFCu, 4u, args);
end_target:
            sub_8003550C(0xFFFFFFFFu, 0);
            return;
        }
    }
    sub_8003550C(0u, 0);
    if ((uint8)sub_8001C960(4))
        sub_80020210();
    sub_8001CC64(0u, 0, 0u, (sint32)0x801193F0u, 1);
}

static void sf_536c0_publish(uint32 particle)
{
    uint32 x = r_u32(particle), y = r_u32(particle + 4u), z = r_u32(particle + 8u);
    w_u32(0x8011CE38u, x);
    w_u32(0x8011CE3Cu, y);
    w_u32(0x8011CE40u, z);
    w_u32(0x8011CE44u, r_u32(particle + 12u));
}

static sint32 sf_536c0_divide(sint32 numerator, sint32 denominator)
{
    if (!denominator) _break(7u, 0);
    if (denominator == -1 && numerator == (sint32)0x80000000u) _break(6u, 0);
    return numerator / denominator;
}

sint32 sub_800536C0(uint32 effect)
{
    sint32 current = r_s16(effect + 30u), previous = 0, mode = 0, next, chosen, minimum, cursor;
    sint32 velocity, level, amount, life, lifetime, quotient;
    uint32 state = r_u32(effect), flags, particle, candidate, value, amplitude, spread, halfspread;
    uint32 model, anchor, x, y, z, axis_x, axis_y, axis_z, frame, kind, page, shift, offset;
    FUNCTION_MARKER(0x800536C0u, "SCUS_942.40");
    if ((sint32)state < 0)
    {
        mode = 3;
        if (state & 0xFF0000u)
            w_u32(effect, state - 0x10000u);
        else if (state & 0xFF00u)
        {
            mode = 2;
            if ((state & 0xFF00u) != 0xFF00u) w_u32(effect, state - 256u);
            if (!(r_u32(effect + 4u) & 0x800u))
            {
                if ((r_u16(effect + 32u) & 0x3FFFu) < 4095u)
                {
                    model = r_u32(SF_DRAFT_GP + 2712u);
                    if (model != effect && (!model || !(r_u32(model + 4u) & 0x80000u)))
                    {
                        w_u32(SF_DRAFT_GP + 2712u, effect);
                        w_u16(SF_DRAFT_GP + 2720u, r_u8(effect + 35u));
                        sf_536c0_publish(0x80137740u + 104u * (uint32)current);
                    }
                }
                if (!r_s16(effect + 32u)) sf_536c0_publish(0x80137740u + 104u * (uint32)current);
            }
        }
        else
        {
            if ((uint8)state != 255u && state != 0x80000000u) w_u32(effect, state - 1u);
            if (r_u32(SF_DRAFT_GP + 2712u) == effect) w_u32(SF_DRAFT_GP + 2712u, 0u);
        }
    }
    if ((r_u32(effect + 4u) & 0x800u) && r_s16(effect + 28u) != 1)
    {
        velocity = r_s16(effect + 14u);
        w_u16(effect + 8u, (uint16)(r_s16(effect + 8u) + velocity / 64));
        velocity = r_s16(effect + 16u);
        w_u16(effect + 10u, (uint16)(r_s16(effect + 10u) + velocity / 64));
        velocity = r_s16(effect + 18u);
        w_u16(effect + 12u, (uint16)(r_s16(effect + 12u) + velocity / 64));
        w_u16(effect + 16u, (uint16)(r_u16(effect + 16u) + (r_s16(effect + 26u) >> 7)));
        level = r_s16(SF_DRAFT_GP + 3824u);
        if (r_s16(effect + 10u) < level)
        {
            w_u32(effect, 0x80000000u);
            w_u16(effect + 10u, (uint16)level);
        }
        chosen = r_s16(effect + 30u); cursor = chosen; minimum = 100;
        while (cursor >= 0)
        {
            candidate = 0x80137740u + 104u * (uint32)cursor;
            value = r_u16(candidate + 36u) - 1u;
            w_u16(candidate + 36u, (uint16)value);
            if ((sint16)value < minimum) { chosen = cursor; minimum = (sint16)value; }
            cursor = r_s16(candidate + 38u);
        }
        candidate = 0x80137740u + 104u * (uint32)chosen;
        w_u16(candidate + 36u, 0u);
        amount = (r_s16(effect + 10u) - r_s16(SF_DRAFT_GP + 3824u)) >> 1;
        if (amount >= 256) amount = 255;
        value = (uint32)amount;
        w_u32(candidate + 32u, (value << 16) | (value << 8) | value);
    }
    while (current >= 0)
    {
        particle = 0x80137740u + 104u * (uint32)current;
        value = r_u16(particle + 36u) - 1u;
        w_u16(particle + 36u, (uint16)value);
        next = r_s16(particle + 38u);
        if ((sint16)value <= 0)
        {
            if (r_s16(effect + 32u) < 0 || r_u32(effect) == 0x80000000u)
            {
                sub_8004BEDC((sint32)effect, (sint32)particle, previous, current);
                current = next;
                continue;
            }
            if (r_s32(effect) < 0)
            {
                w_u16(particle + 98u, (uint16)mode);
                if (mode == 3)
                {
                    sub_800DE31C(particle + 40u, 3);
                    value = r_u16(0x8010C264u) - 1u;
                }
                else
                {
                    sub_800DE31C(particle + 40u, (r_u32(effect + 4u) & 0x800u) ? 3 : 1);
                    value = r_u16(0x8010C240u + 12u * (uint32)mode) - 5u;
                }
                w_u16(particle + 100u, (uint16)value);
                if (!(r_u32(effect) & 0xFFFF00u))
                {
                    value = r_u8(effect + 35u);
                    w_u8(effect + 35u, (uint8)(value - (value >> 4)));
                }
            }
            value = r_u16(particle + 100u) + (sub_800EC8F4() & 7);
            w_u16(particle + 96u, (uint16)value);
            w_u16(particle + 36u, (uint16)value);
            amplitude = 127u * r_u8(effect + 35u); spread = amplitude >> 7; halfspread = amplitude >> 8;
            value = (spread & sub_800EC8F4()) - halfspread + (uint32)r_s16(effect + 8u);
            w_u32(particle, value);
            value = (spread & sub_800EC8F4()) - halfspread + (uint32)r_s16(effect + 12u);
            w_u32(particle + 8u, value);
            flags = r_u32(effect + 4u);
            if (flags & 0x2000u)
            {
                anchor = r_u32(SF_DRAFT_GP + 2704u);
                x = r_u32(r_u32(anchor) + 20u);
                y = 0u - r_u32(r_u32(anchor) + 24u);
                z = r_u32(r_u32(anchor) + 28u);
                axis_x = (uint32)r_s16(r_u32(anchor) + 4u);
                axis_y = 0u - (uint32)r_s16(r_u32(anchor) + 10u);
                axis_z = (uint32)r_s16(r_u32(anchor) + 16u);
                w_u32(particle, x + (uint32)((sint32)axis_x >> 4));
                w_u32(particle + 8u, z + (uint32)((sint32)axis_z >> 4));
                w_u32(particle + 4u, y + (uint32)((sint32)axis_y >> 4));
                if (r_s16(effect + 8u) < 0)
                {
                    w_u32(particle, r_u32(particle) - (uint32)((sint32)axis_z >> 5));
                    w_u32(particle + 8u, r_u32(particle + 8u) + (uint32)((sint32)axis_x >> 5));
                }
                if (r_s16(effect + 8u) > 0)
                {
                    w_u32(particle, r_u32(particle) + (uint32)((sint32)axis_z >> 5));
                    w_u32(particle + 8u, r_u32(particle + 8u) - (uint32)((sint32)axis_x >> 5));
                }
                w_u32(particle + 16u, (sub_800EC8F4() & 15) - 7u);
                w_u32(particle + 20u, ((sub_800EC8F4() & 15) - 7u) << 12);
                w_u32(particle + 24u, (sub_800EC8F4() & 15) - 7u);
            }
            else if (flags & 0x40000u)
            {
                if (r_s16(effect + 28u) != 1)
                {
                    w_u32(particle + 4u, (spread & sub_800EC8F4()) - halfspread + (uint32)r_s16(effect + 10u));
                    spread = amplitude >> 9; halfspread = amplitude >> 10;
                    w_u32(particle + 16u, (uint32)r_s16(effect + 14u) + (spread & sub_800EC8F4()) - halfspread);
                    w_u32(particle + 20u, ((uint32)r_s16(effect + 16u) + (spread & sub_800EC8F4()) - halfspread) << 12);
                    w_u32(particle + 24u, (uint32)r_s16(effect + 18u) + (spread & sub_800EC8F4()) - halfspread);
                }
            }
            else
            {
                w_u32(particle + 4u, (spread & sub_800EC8F4()) + (uint32)r_s16(effect + 10u));
                spread = amplitude >> 9;
                w_u32(particle + 16u, (halfspread & sub_800EC8F4()) - spread);
                w_u32(particle + 20u, (halfspread & sub_800EC8F4()) << 10);
                w_u32(particle + 24u, (halfspread & sub_800EC8F4()) - spread);
            }
        }
        amount = r_s16(particle + 100u); life = r_s16(particle + 36u); lifetime = r_s16(particle + 96u);
        quotient = sf_536c0_divide(amount * life, lifetime);
        mode = r_s32(effect) < 0 ? r_s16(particle + 98u) : r_s16(effect + 28u);
        frame = r_u32(0x8010C248u + 12u * (uint32)mode) + 44u * ((uint32)amount - (uint32)quotient);
        kind = r_u32(frame + 12u) & 3u;
        shift = (2u - kind) & 31u;
        page = (uint32)sub_800E7F14((sint32)kind, 0, r_s16(frame + 16u), r_s16(frame + 18u)) & 31u;
        offset = (page >= 16u ? page - 16u : page) << 6;
        w_u8(particle + 54u, (uint8)(((uint32)r_s16(frame + 16u) - offset) << shift));
        value = r_u16(frame + 18u);
        w_u16(particle + 52u, (uint16)page);
        w_u8(particle + 55u, (uint8)value);
        w_u16(particle + 48u, (uint16)((uint32)r_u16(frame + 20u) << shift));
        w_u16(particle + 50u, r_u16(frame + 22u));
        value = r_u16(particle + 48u); flags = r_u16(particle + 50u);
        w_u16(particle + 64u, (uint16)(value >> 1));
        w_u16(particle + 66u, (uint16)(flags >> 1));
        value = r_u16(frame + 28u); flags = r_u32(particle + 40u);
        w_u16(particle + 56u, (uint16)value);
        value = r_u16(frame + 30u);
        w_u32(particle + 40u, flags | 0x80000000u | (kind << 24));
        w_u16(particle + 58u, (uint16)value);
        if (!(r_u32(effect + 4u) & 0x800u) && r_s16(effect + 28u) != 1)
        {
            w_u32(particle, r_u32(particle) + r_u32(particle + 16u));
            value = r_u32(particle + 20u) + (uint32)r_s16(effect + 26u);
            amount = (sint32)value;
            value = amount < 0 ? 0u - (uint32)((sint32)(0u - value) >> 12) : (uint32)(amount >> 12);
            w_u32(particle + 4u, r_u32(particle + 4u) + value);
            w_u32(particle + 8u, r_u32(particle + 8u) + r_u32(particle + 24u));
            flags = r_u32(effect + 4u);
            if (flags & 16u)
            {
                shift = (flags & 0x1000u) ? 4u : 2u;
                x = r_u32(particle + 16u); y = r_u32(particle + 20u);
                w_u32(particle + 16u, x - (uint32)((sint32)(x + 1u) >> shift));
                z = r_u32(particle + 24u);
                w_u32(particle + 20u, y - (uint32)((sint32)(y + 1u) >> shift));
                w_u32(particle + 24u, z - (uint32)((sint32)(z + 1u) >> shift));
            }
        }
        previous = current;
        current = next;
    }
    return (sint32)(2u * (uint32)current);
}

static sint32 sf_da628_magnitude(uint32 value)
{
    return (sint32)((sint32)value < 0 ? 0u - value : value);
}

static sint32 sf_da628_maximum(const uint32 *values, uint32 count)
{
    sint32 maximum = sf_da628_magnitude(values[0]);
    uint32 index;
    for (index = 1u; index < count; ++index)
    {
        sint32 magnitude = sf_da628_magnitude(values[index]);
        if (magnitude > maximum) maximum = magnitude;
    }
    return maximum;
}

static uint32 sf_da628_shift(uint32 value, uint32 shift)
{
    shift &= 31u;
    if ((sint32)value < 0)
        return 0u - (uint32)((sint32)(0u - value) >> shift);
    return (uint32)((sint32)value >> shift);
}

sint32 sub_800DA628(uint32 matrix, uint32 output)
{
    uint32 row, permutation, second = 0u, third = 0u, chosen = 0u, next, after_next;
    uint32 first_row, second_row, third_row, first[4], other[4], last[4], minors[6];
    uint32 reduced[2], products[3], shift, index, result0, result1, result2;
    FUNCTION_MARKER(0x800DA628u, "SCUS_942.40");
    for (row = 0u; row < 3u; ++row)
    {
        chosen = row;
        next = row + 1u < 3u ? row + 1u : 0u;
        after_next = next + 1u < 3u ? next + 1u : 0u;
        for (permutation = 0u; permutation < 2u; ++permutation)
        {
            second = permutation ? after_next : next;
            third = permutation ? next : after_next;
            if (sf_character_event_read(matrix + 16u * row, 4u) &&
                sf_character_event_read(matrix + 16u * second + 4u, 4u) &&
                sf_character_event_read(matrix + 16u * third + 8u, 4u))
                break;
        }
        if (sf_character_event_read(matrix + 16u * chosen, 4u) &&
            sf_character_event_read(matrix + 16u * second + 4u, 4u) &&
            sf_character_event_read(matrix + 16u * third + 8u, 4u))
            break;
    }
    first_row = matrix + 16u * chosen;
    second_row = matrix + 16u * second;
    third_row = matrix + 16u * third;
    other[0] = sf_character_event_read(second_row, 4u);
    first[1] = sf_character_event_read(first_row + 4u, 4u);
    other[1] = sf_character_event_read(second_row + 4u, 4u);
    first[0] = sf_character_event_read(first_row, 4u);
    first[2] = sf_character_event_read(first_row + 8u, 4u);
    other[2] = sf_character_event_read(second_row + 8u, 4u);
    first[3] = sf_character_event_read(first_row + 12u, 4u);
    other[3] = sf_character_event_read(second_row + 12u, 4u);
    last[0] = sf_character_event_read(third_row, 4u);
    last[1] = sf_character_event_read(third_row + 4u, 4u);
    last[2] = sf_character_event_read(third_row + 8u, 4u);
    last[3] = sf_character_event_read(third_row + 12u, 4u);
    minors[0] = first[1] * other[0] - first[0] * other[1];
    minors[1] = first[2] * other[0] - first[0] * other[2];
    minors[2] = first[3] * other[0] - first[0] * other[3];
    minors[3] = first[1] * last[0] - first[0] * last[1];
    minors[4] = first[2] * last[0] - first[0] * last[2];
    minors[5] = first[3] * last[0] - first[0] * last[3];
    sub_800DA5C0(sf_da628_maximum(minors, 6u), sf_draft_guest_address(&shift));
    if (shift)
        for (index = 0u; index < 6u; ++index) minors[index] = sf_da628_shift(minors[index], shift);
    reduced[0] = minors[1] * minors[3] - minors[0] * minors[4];
    reduced[1] = minors[2] * minors[3] - minors[0] * minors[5];
    sub_800DA5C0(sf_da628_maximum(reduced, 2u), sf_draft_guest_address(&shift));
    if (shift)
    {
        reduced[0] = sf_da628_shift(reduced[0], shift);
        reduced[1] = sf_da628_shift(reduced[1], shift);
    }
    products[0] = minors[0] * reduced[0];
    products[1] = minors[2] * reduced[0] - minors[1] * reduced[1];
    products[2] = minors[0] * reduced[1];
    sub_800DA5C0(sf_da628_maximum(products, 3u), sf_draft_guest_address(&shift));
    if (shift)
        for (index = 0u; index < 3u; ++index) products[index] = sf_da628_shift(products[index], shift);
    result0 = sf_character_event_read(first_row, 4u) * products[0];
    sf_character_event_write(output, result0, 4u);
    result1 = sf_character_event_read(first_row + 12u, 4u) * products[0];
    result2 = sf_character_event_read(first_row + 8u, 4u) * products[2];
    index = sf_character_event_read(first_row + 4u, 4u) * products[1];
    result0 = sf_character_event_read(output, 4u);
    sf_character_event_write(output + 8u, products[0], 4u);
    sf_character_event_write(output + 12u, products[1], 4u);
    sf_character_event_write(output + 16u, reduced[0], 4u);
    sf_character_event_write(output + 20u, reduced[1], 4u);
    sf_character_event_write(output + 4u, result1 - result2 - index, 4u);
    if (!result0) return 1;
    if (!sf_character_event_read(output + 8u, 4u)) return 1;
    return sf_character_event_read(output + 16u, 4u) == 0u;
}

static sint32 sf_4d5c4_divide(sint32 numerator, sint32 denominator)
{
    if (!denominator) _break(7u, 0);
    if (denominator == -1 && numerator == (sint32)0x80000000u) _break(6u, 0);
    return numerator / denominator;
}

static uint32 sf_4d5c4_product_shift(uint32 left, uint32 right)
{
    return (uint32)((sint32)(left * right) >> 12);
}

sint32 sub_8004D5C4(void)
{
    uint32 target = 0u, point[4], previous_point[4], projection[3], direction[3], colours[4];
    uint32 axis, particle, secondary, value, a, b, interpolated[3], accumulated_colour = 100u;
    uint32 phase = 512u, phase_step = 32u, wave_phase, second_wave_phase, wave_step;
    uint32 amplitude_x, amplitude_y, local_x, local_y, strength, wave_x, wave_y, colour;
    sint32 current, next, previous = 0, ordinal = 0, remaining, denominator, width, scale, height, count, result;
    FUNCTION_MARKER(0x8004D5C4u, "SCUS_942.40");
    if (r_s16(SF_DRAFT_GP + 3710u) != 3 && r_s16(r_u32(r_u32(SF_DRAFT_GP + 2776u) + 24u) + 8u) <= 0)
        w_u16(SF_DRAFT_GP + 3710u, 3u);
    current = r_s16(0x801169A0u);
    if (current >= 0) target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)current + 52u);
    if (r_s16(SF_DRAFT_GP + 3710u) != 3) sub_8004D134(target, 0x8011CE98u);
    for (axis = 0u; axis < 3u; ++axis)
        direction[axis] = r_u32(0x8011CE88u + 4u * axis) - r_u32(0x8011CE98u + 4u * axis);
    sub_800C720C(sf_draft_guest_address(direction), sf_draft_guest_address(direction));
    for (axis = 0u; axis < 3u; ++axis)
        w_u32(0x8011CEA8u + 4u * axis, (uint32)((sint32)(0u - direction[axis]) >> 4));
    scale = sub_800EC8F4() % 64 + 90;
    value = (uint32)sub_800EC8F4();
    sub_800CD624((sint32)0x8011CDD8u, (sint16)scale, (sint32)(((value & 127u) + 127u) << 16));
    current = r_s16(r_u32(SF_DRAFT_GP + 2772u) + 30u);
    remaining = r_s16(SF_DRAFT_GP + 2760u);
    for (axis = 0u; axis < 4u; ++axis) point[axis] = r_u32(0x8011CE88u + 4u * axis);
    if (remaining > 0)
    {
        remaining = (sint16)(remaining - 1);
        denominator = r_s16(SF_DRAFT_GP + 2756u);
        value = (uint32)denominator - (uint32)remaining;
        for (axis = 0u; axis < 3u; ++axis)
        {
            a = (uint32)sf_4d5c4_divide((sint32)((uint32)remaining * r_u32(0x8011CE88u + 4u * axis)), denominator);
            b = (uint32)sf_4d5c4_divide((sint32)(value * r_u32(0x8011CE98u + 4u * axis)), denominator);
            interpolated[axis] = a + b;
        }
        phase_step = (uint32)sf_4d5c4_divide((sint32)(32u * value), denominator);
        width = r_s16(SF_DRAFT_GP + 2764u);
        w_u16(SF_DRAFT_GP + 2760u, (uint16)remaining);
        w_u32(SF_DRAFT_GP + 2636u, 0u);
        w_u32(SF_DRAFT_GP + 2640u, 0u);
        amplitude_y = 0u;
        amplitude_x = 2u * (uint32)width;
        w_u32(SF_DRAFT_GP + 2632u, amplitude_x);
        w_u16(SF_DRAFT_GP + 2768u, (uint16)amplitude_x);
        for (axis = 0u; axis < 3u; ++axis) w_u32(0x8011CE98u + 4u * axis, interpolated[axis]);
        if (r_s16(SF_DRAFT_GP + 3710u) == 3)
            w_u16(SF_DRAFT_GP + 2760u, 0u);
        else if (remaining <= 0)
        {
            w_u32(SF_DRAFT_GP + 2636u, (uint32)width);
            if (!(sub_800EC8F4() & 1)) w_u32(SF_DRAFT_GP + 2636u, 0u - r_u32(SF_DRAFT_GP + 2636u));
            w_u16(SF_DRAFT_GP + 3710u, 2u);
            sub_80057EF0(1, r_s32(0x80116AB0u), (sint32)0x8011CE98u, 480);
        }
    }
    else
    {
        if (r_s16(SF_DRAFT_GP + 3710u) == 1)
        {
            w_u16(SF_DRAFT_GP + 3710u, 2u);
            sub_80057EF0(1, r_s32(0x80116AB0u), (sint32)0x8011CE98u, 480);
        }
        value = r_u32(SF_DRAFT_GP + 2632u);
        if ((sint32)value > 0) w_u32(SF_DRAFT_GP + 2632u, value - (uint32)((sint32)value >> 4));
        value = r_u32(SF_DRAFT_GP + 2636u);
        if ((sint32)value > 0) w_u32(SF_DRAFT_GP + 2636u, value - (uint32)(r_s32(SF_DRAFT_GP + 2632u) >> 4));
        a = (uint32)sub_800EA3A4(r_s32(SF_DRAFT_GP + 2640u));
        amplitude_x = sf_4d5c4_product_shift(r_u32(SF_DRAFT_GP + 2632u), a);
        a = (uint32)sub_800EA3A4(r_s32(SF_DRAFT_GP + 2640u));
        amplitude_y = sf_4d5c4_product_shift(r_u32(SF_DRAFT_GP + 2636u), a);
        value = (uint32)(r_s16(SF_DRAFT_GP + 2764u) >> 1) << 12;
        w_u32(SF_DRAFT_GP + 2640u, r_u32(SF_DRAFT_GP + 2640u) + (uint32)((sint32)value / 360));
    }
    width = r_s16(SF_DRAFT_GP + 2764u);
    wave_phase = (r_u32(0x801169A4u) & 127u) * (uint32)(128 - width / 2);
    second_wave_phase = wave_phase;
    wave_step = (uint32)((sint32)((uint32)(width >> 2) << 12) / 360);
    while (current >= 0)
    {
        particle = 0x80137740u + 104u * (uint32)current;
        next = r_s16(particle + 38u);
        if (r_s16(SF_DRAFT_GP + 3710u) == 3)
        {
            value = r_u16(particle + 36u) - 1u;
            w_u16(particle + 36u, (uint16)value);
            if ((uint16)value) previous = current;
            else
            {
                sub_8004BEDC(r_s32(SF_DRAFT_GP + 2772u), (sint32)particle, previous, current);
                w_u32(SF_DRAFT_GP + 2636u, 256u);
            }
        }
        if (r_s16(particle + 36u) != -32768)
        {
            local_x = amplitude_x;
            if (ordinal < 8)
                local_y = (uint32)sf_4d5c4_divide((sint32)amplitude_y, 8 - ordinal);
            else if (ordinal >= 30 && r_s16(SF_DRAFT_GP + 3710u) == 2)
            {
                value = 2u * ((uint32)ordinal - 29u);
                local_x = (uint32)((sint32)amplitude_x >> (value & 31u));
                local_y = (uint32)((sint32)amplitude_y >> (value & 31u));
            }
            else local_y = amplitude_y;
            for (axis = 0u; axis < 3u; ++axis)
            {
                a = ((31u - (uint32)ordinal) * r_u32(0x8011CE88u + 4u * axis));
                b = (uint32)ordinal * r_u32(0x8011CE98u + 4u * axis);
                interpolated[axis] = (uint32)((sint32)a / 31) + (uint32)((sint32)b / 31);
            }
            for (axis = 0u; axis < 4u; ++axis) previous_point[axis] = point[axis];
            phase += phase_step;
            strength = (uint32)((sint32)local_y / 16);
            a = (uint32)sub_800EA3A4((sint32)second_wave_phase);
            point[0] = interpolated[0] + sf_4d5c4_product_shift(strength, a);
            a = (uint32)sub_800EA474((sint32)second_wave_phase);
            point[2] = interpolated[2] + sf_4d5c4_product_shift(strength, a);
            a = (uint32)sub_800EA3A4((sint32)phase);
            b = (uint32)sub_800EA3A4(512);
            wave_x = sf_4d5c4_product_shift(local_x, a - b);
            a = (uint32)sub_800EA3A4((sint32)wave_phase);
            wave_y = sf_4d5c4_product_shift(local_y, a);
            point[1] = interpolated[1] + wave_x + (uint32)((sint32)wave_y / 16);
            wave_phase += wave_step;
            second_wave_phase += 2u * wave_step;
            colour = 65793u * accumulated_colour;
            w_u32(particle + 52u, ((colour & 0xFF000000u) ? colour & 0xFFFFFFu : colour) | 0x50000000u);
            value = wave_x + wave_y;
            if ((sint32)value > 0)
            {
                accumulated_colour = value + 100u;
                if ((sint32)accumulated_colour >= 201) accumulated_colour = 255u;
            }
            else accumulated_colour = (uint32)((sint32)value >> 1) + 100u;
            if ((sint32)accumulated_colour < 0) accumulated_colour = 0u;
            w_u32(particle + 60u, 65793u * accumulated_colour);
            sub_800C6EAC(sf_draft_guest_address(previous_point), sf_draft_guest_address(projection));
            if ((sint32)projection[2] > 0)
            {
                w_u32(particle + 56u, (uint16)projection[0] - (projection[1] << 16));
                sub_800C6EAC(sf_draft_guest_address(point), sf_draft_guest_address(projection));
                if ((sint32)projection[2] > 0)
                {
                    w_u32(particle + 64u, (uint16)projection[0] - (projection[1] << 16));
                    height = ((sint32)projection[2] >> 2) - ((sint32)projection[2] >> 4) + r_s8(r_u32(SF_DRAFT_GP + 2772u) + 38u) - 16;
                    w_u32(particle + 44u, height < 0 ? 0u : (uint32)height);
                    goto ribbon_projected;
                }
            }
            w_u32(particle + 64u, 0x04000400u);
            w_u32(particle + 56u, 0x04000400u);
ribbon_projected:
            previous = current;
        }
        current = next;
        ++ordinal;
    }
    result = 2;
    if (r_s16(r_u32(SF_DRAFT_GP + 2772u) + 30u) < 0)
    {
        w_u16(SF_DRAFT_GP + 3710u, 0u);
        return result;
    }
    if (r_s16(SF_DRAFT_GP + 3710u) != 2) return result;
    value = target ? r_u32(0x801169A4u) & 1u : r_s16(SF_DRAFT_GP + 2764u) >= 65;
    if (r_u8(SF_DRAFT_GP + 2784u) == 25u) return 25;
    if (!value)
    {
        secondary = (uint32)sub_80050D1C(-1, sf_draft_guest_address(point), (sint32)0x8011CEA8u, 0xFFC8C8);
        result = -5;
    }
    else
    {
        for (axis = 0u; axis < 4u; ++axis) colours[axis] = r_u32(0x80011F60u + 4u * axis);
        if (target)
        {
            height = (sint32)(r_u32(0x8011CE9Cu) - 96u);
            if (r_s16(SF_DRAFT_GP + 3824u) < height) height = r_s16(SF_DRAFT_GP + 3824u);
            count = (sub_800EC8F4() & 1) + 1;
        }
        else
        {
            height = r_s16(SF_DRAFT_GP + 3824u);
            count = (sub_800EC8F4() & 3) + 3;
        }
        w_u32(SF_DRAFT_GP + 3348u, 64u);
        sub_8004C354(0x8011CE98u);
        sub_8004C654(24, 0xFFC8C8);
        sub_8004C70C(sf_draft_guest_address(colours), 2047, 0);
        secondary = (uint32)sub_8004C0E8(count, 0);
        if (!secondary) return 0;
        w_u8(secondary + 35u, 3u);
        w_u16(secondary + 26u, (uint16)-10518);
        w_u16(secondary + 28u, (uint16)height);
        w_u32(secondary + 44u, 9u);
        w_u32(secondary + 48u, 0u);
        sub_8004C7B0((sint32)secondary, count);
        result = -5;
    }
    if (secondary)
    {
        w_u8(secondary + 38u, (uint8)-5);
        w_u8(secondary + 36u, 3u);
        result = 3;
    }
    return result;
}
