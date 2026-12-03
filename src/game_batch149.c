#include "game_draft.h"
#include "batch.h"

static uint32 sf_clip_horizontal_values(uint32 first, uint32 second, uint32 slope, uint32 flags,
    uint32 *native_first, uint32 *native_second, const uint32 *native_slope, const uint32 *native_flags);
static uint32 sf_clip_vertical_values(uint32 first, uint32 second, uint32 slope, uint32 flags,
    uint32 *native_first, uint32 *native_second, const uint32 *native_slope, const uint32 *native_flags);

static sint32 sf_volume_transition_divide(sint32 numerator, sint32 denominator, uint32 site)
{
    if (!denominator)
        sf_native_arithmetic_exception(0x800C2234u, site);
    if (denominator == -1 && (uint32)numerator == 0x80000000u)
        sf_native_arithmetic_exception(0x800C2234u, site + 24u);
    return numerator / denominator;
}

static void sf_sound_pitch_values(uint32 resource, sint16 index, sint16 target, sint16 duration, sint16 mode, sint32 *raw_result)
{
    if (index == -1)
        return;
    if (r_u8(resource + 12) - 1 < index)
    {
        if (raw_result)
            *raw_result = 2 * index;
        return;
    }
    uint32 records = r_u32(resource + 4);
    uint32 row = records + index * 24;
    uint16 kind = r_u16(row) & 31;
    if (kind == 11)
    {
        for (sint32 ordinal = 0; ordinal < r_u8(row + 5); ++ordinal)
        {
            uint32 child = records + (index + ordinal) * 24;
            if (r_s8(child + 40) == -1)
                sub_800C2234(resource, (sint16)(index + ordinal + 1), target, 0, 2);
        }
        if (raw_result)
            *raw_result = 0;
        return;
    }
    if (target == -1)
        target = r_u8(row + 3);
    if (target >= 128)
        target = 127;
    if (kind == 0 || kind == 14)
    {
        w_u8(row + 7, target);
        if (raw_result)
            *raw_result = (sint32)row;
        return;
    }
    if (kind != 1)
    {
        if (raw_result)
            *raw_result = 14;
        return;
    }
    if (r_s8(row + 16) == -1)
    {
        w_u8(row + 7, target);
        if (raw_result)
            *raw_result = -1;
        return;
    }
    uint32 task = sub_800C484C(0, (sint32)resource, index);
    if (!duration)
    {
        sub_800C4978((sint32)task);
        sint8 count = r_s8(row + 16);
        w_u8(row + 7, target);
        for (sint32 ordinal = 0; ordinal < count; ++ordinal)
        {
            sint32 voice = sub_800C3470(r_s32(row + 20), ordinal);
            uint8 bank = r_u8(row + 2);
            uint8 program = r_u8(row + 5);
            uint8 original_note = r_u8(row + 17);
            uint8 note = r_u8(row + 7);
            uint8 fine = r_u8(row + 8);
            sub_800F8864(voice, bank, program, original_note, 0, note, fine);
            count = r_s8(row + 16);
        }
        if (raw_result)
            *raw_result = 0;
        return;
    }
    sint32 scaled_target = target * 127;
    uint8 note = r_u8(row + 7);
    uint8 fine = r_u8(row + 8);
    sint32 delta = scaled_target - (note * 127 + fine);
    if (!delta)
    {
        sub_800C4978((sint32)task);
        return;
    }
    if (mode == 3 && task)
    {
        uint16 packed = r_u16(task + 16);
        sint32 previous = (sint8)(packed >> 8) * 127 + (packed & 255);
        sint32 remaining = scaled_target - previous;
        if (!remaining)
            duration = 1;
        else
        {
            sint32 product = (sint32)((uint32)delta * (uint32)(sint32)duration);
            sint32 quotient = sf_volume_transition_divide(product, remaining, 0x800C2504);
            uint32 adjusted = quotient < 0 ? 0 - (uint32)quotient : (uint32)quotient;
            duration = (sint16)adjusted;
            if (duration <= 0)
                duration = 1;
        }
    }
    if (!task)
        task = sub_800C46F0(0, (sint32)resource, index);
    sint32 magnitude = delta < 0 ? -delta : delta;
    if (magnitude < duration)
    {
        sint32 interval = duration / delta;
        if (interval < 0)
            interval = -interval;
        w_u16(task + 8, interval);
        uint16 saved_interval = r_u16(task + 8);
        w_u16(task + 14, 1);
        w_u16(task + 12, saved_interval);
        uint8 current = r_u8(records + index * 24 + 7);
        w_u16(task + 10, target < current ? -1 : 1);
    }
    else
    {
        sint32 step = delta / duration;
        w_u16(task + 14, 0);
        w_u16(task + 10, step);
    }
    fine = r_u8(records + index * 24 + 8);
    uint32 packed = fine | ((uint32)(sint32)target << 8);
    w_u16(task + 16, packed);
}

void sub_800C2234(uint32 resource, sint16 index, sint16 target, sint16 duration, sint16 mode)
{
    FUNCTION_MARKER(0x800C2234u, "SCUS_942.40");
    sf_sound_pitch_values(resource, index, target, duration, mode, NULL);
}

sint32 sf_sound_pitch_restore_native(uint32 resource, sint16 index, sint32 previous_result)
{
    sf_sound_pitch_values(resource, index, -1, 0, 0, &previous_result);
    return previous_result;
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
    sf_effect_trail_native(-1, position, 4096, 0);
    position[0] = origin[0] - delta[0];
    position[1] = origin[1] - delta[1];
    position[2] = origin[2] - delta[2];
    sf_effect_trail_native(-1, position, 4096, 0);
    sf_explosion_native(source, origin, 0);
    sub_800489F8((sint32)first);
    w_u8(first, r_u8(first) | 8u);
    sub_8002A404(first);
    sub_8002A404(second);
    identity = r_s16(first + 2u);
    table = r_u32(0x80115CCCu);
    linked = r_s16(table + 76u * (uint32)identity + 48u);
    if (linked != -1)
        sub_8002A404(r_u32(table + 76u * (uint32)linked + 52u));
    sample = (randPSX() & 7u) << 3;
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

uint32 sub_80066B08(sint16 identity, sint16 partner, sint32 entity_index, uint32 event, uint32 mode)
{
    sint32 player;
    uint32 state, mask, count, table, record, entity, type, types, flags;
    FUNCTION_MARKER(0x80066B08u, "SCUS_942.40");
    player = r_s32(0x80116AB0u);
    if (partner == player)
    {
        state = r_u32(0x8011699Cu);
        if (state)
        {
            flags = r_u32(state + 32u);
            mask = 1u << (event & 31u);
            if (flags & mask)
                return mask;
        }
        count = r_u32(0x8011698Cu) + 1u;
        w_u32(0x8011698Cu, count);
        if (count != 1u)
            return 0xFFFFFFFFu;
        if (entity_index != -1)
        {
            table = r_u32(0x80115CCCu);
            record = table + 76u * (uint32)entity_index;
            entity = r_u32(record + 52u);
            if (!(r_u8(entity + 1u) & 0x80u) && entity_index != 666)
            {
                type = r_u32(record);
                types = r_u32(0x80116B98u);
                if (r_s16(types + 20u * type) == 46)
                {
                    sub_800669F4(identity, partner);
                    state = r_u32(0x8011699Cu);
                    if (state)
                    {
                        flags = r_u32(state + 20u);
                        w_u32(state + 20u, flags | (count << (mode & 31u)));
                    }
                }
            }
        }
        if ((uint8)sub_8006C180())
            sub_8006C7CC();
        return sub_80017970((sint16)event, 105, 0);
    }
    if (entity_index == -1)
        return (uint32)entity_index << 2;
    table = r_u32(0x80115CCCu);
    record = table + 76u * (uint32)entity_index;
    entity = r_u32(record + 52u);
    if ((r_u8(entity + 1u) & 0x80u) || entity_index == 666)
        return 666u;
    type = r_u32(record);
    types = r_u32(0x80116B98u);
    if (r_s16(types + 20u * type) != 46)
        return 46u;
    state = r_u32(0x8011699Cu);
    if (state)
    {
        flags = r_u32(state + 20u);
        mask = 1u << (mode & 31u);
        if (flags & mask)
            return mask;
    }
    if ((uint8)sub_8006C180())
        sub_8006C7CC();
    sub_800669F4(identity, partner);
    return sub_80017970((sint16)mode, 100, 1);
}

static uint32 sf_effect_grid_particle_values(uint32 packet, uint32 start, uint32 delta, uint32 end, sint32 kind, uint32 textured, const uint32 *native_start, const uint32 *native_delta, const uint32 *native_end)
{
    uint32 d0, s0, e0, s1, e1, d2, s2, e2, d1, value, random, index, horizontal;
    uint32 middle[3], centre[3], first[3], second[3], third[3], x, y, z, result = 6u;
    d0 = (native_delta ? native_delta[0] : r_u32(delta));
    s0 = (native_start ? native_start[0] : r_u32(start));
    e0 = (native_end ? native_end[0] : r_u32(end));
    s1 = (native_start ? native_start[1] : r_u32(start + 4u));
    e1 = (native_end ? native_end[1] : r_u32(end + 4u));
    d2 = (native_delta ? native_delta[2] : r_u32(delta + 8u));
    s2 = (native_start ? native_start[2] : r_u32(start + 8u));
    e2 = (native_end ? native_end[2] : r_u32(end + 8u));
    value = s0 + (uint32)((sint32)d0 >> 1);
    middle[0] = (uint32)((sint32)(value + e0) >> 1);
    centre[0] = (uint32)((sint32)(value + middle[0]) >> 1);
    middle[2] = (uint32)((sint32)(s2 + (uint32)((sint32)d2 >> 1) + e2) >> 1);
    d1 = (native_delta ? native_delta[1] : r_u32(delta + 4u));
    w_u32(packet, centre[0]);
    value = (native_delta ? native_delta[1] : r_u32(delta + 4u));
    middle[1] = (uint32)((sint32)(s1 + (uint32)((sint32)d1 >> 1) + e1) >> 1);
    s1 = (native_start ? native_start[1] : r_u32(start + 4u));
    centre[1] = (uint32)((sint32)(s1 + (uint32)((sint32)value >> 1) + middle[1]) >> 1);
    w_u32(packet + 4u, centre[1]);
    d2 = (native_delta ? native_delta[2] : r_u32(delta + 8u));
    s2 = (native_start ? native_start[2] : r_u32(start + 8u));
    centre[2] = (uint32)((sint32)(s2 + (uint32)((sint32)d2 >> 1) + middle[2]) >> 1);
    w_u32(packet + 8u, centre[2]);
    s0 = (native_start ? native_start[0] : r_u32(start));
    s1 = (native_start ? native_start[1] : r_u32(start + 4u));
    first[0] = s0 - centre[0];
    first[1] = s1 - centre[1];
    s2 = (native_start ? native_start[2] : r_u32(start + 8u));
    d0 = (native_delta ? native_delta[0] : r_u32(delta));
    first[2] = s2 - centre[2];
    second[0] = first[0] + d0;
    d1 = (native_delta ? native_delta[1] : r_u32(delta + 4u));
    d2 = (native_delta ? native_delta[2] : r_u32(delta + 8u));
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
            result = (uint32)ratan2((sint32)y, (sint32)x);
            w_u16(packet + 80u + 6u * index, result);
            result = SquareRoot0((sint32)(y * y + x * x));
            w_u16(packet + 82u + 6u * index, result);
            w_u16(packet + 84u + 6u * index, z);
        }
    }
    w_u16(packet + 98u, 0u);
    return result;
}

uint32 sub_800520B0(uint32 packet, uint32 start, uint32 delta, uint32 end, sint32 kind, uint32 textured)
{
    FUNCTION_MARKER(0x800520B0u, "SCUS_942.40");
    return sf_effect_grid_particle_values(packet, start, delta, end, kind, textured, NULL, NULL, NULL);
}

uint32 sf_effect_grid_particle_native(uint32 particle, const uint32 position[3], const uint32 delta[3], const uint32 center[3], sint32 kind, uint32 textured)
{
    return sf_effect_grid_particle_values(particle, 0, 0, 0, kind, textured, position, delta, center);
}

static uint32 sf_label_segment_clip_values(uint32 first, uint32 second, uint32 *native_first, uint32 *native_second)
{
    uint32 flags[2] = {0, 0}, delta[3], point, index, shared, a, b, result;
    uint32 *native_point;
    for (index = 0; index < 2; ++index)
    {
        point = index ? second : first;
        native_point = index ? native_second : native_first;
        if ((sint32)(native_point ? native_point[0] : r_u32(point)) >= 135) flags[index] |= 2;
        if ((sint32)(native_point ? native_point[0] : r_u32(point)) < -150) flags[index] |= 1;
        if ((sint32)(native_point ? native_point[1] : r_u32(point + 4)) >= 73) flags[index] |= 8;
        if ((sint32)(native_point ? native_point[1] : r_u32(point + 4)) < -88) flags[index] |= 4;
    }
    if (!flags[0] && !flags[1])
        return 0;
    for (index = 0; index < 3; ++index)
    {
        a = (native_first ? native_first[index] : r_u32(first + 4 * index));
        b = (native_second ? native_second[index] : r_u32(second + 4 * index));
        delta[index] = a - b;
    }
    shared = flags[0] & flags[1];
    if (shared == 1 || shared == 2)
    {
        sf_clip_vertical_values(first, second, 0, 0, native_first, native_second, delta, flags);
        a = (native_first ? native_first[0] : r_u32(first));
        b = (native_second ? native_second[0] : r_u32(second));
        if (shared == 1 ? (sint32)a < (sint32)b : (sint32)b < (sint32)a)
        {
            result = (native_second ? native_second[1] : r_u32(second + 4));
            if (native_first)
                native_first[1] = result;
            else
                w_u32(first + 4, result);
            goto copy_first_x;
        }
        result = shared == 1 ? (uint32)((sint32)b < (sint32)a) : (uint32)((sint32)a < (sint32)b);
        if (!result)
            return result;
        result = (native_first ? native_first[1] : r_u32(first + 4));
        if (native_second)
            native_second[1] = result;
        else
            w_u32(second + 4, result);
        goto copy_second_x;
    }
    if (shared == 4 || shared == 8)
    {
        sf_clip_horizontal_values(first, second, 0, 0, native_first, native_second, delta, flags);
        a = (native_first ? native_first[1] : r_u32(first + 4));
        b = (native_second ? native_second[1] : r_u32(second + 4));
        if (shared == 4 ? (sint32)a < (sint32)b : (sint32)b < (sint32)a)
        {
            if (native_first)
                native_first[1] = b;
            else
                w_u32(first + 4, b);
            goto copy_first_x;
        }
        result = shared == 4 ? (uint32)((sint32)b < (sint32)a) : (uint32)((sint32)a < (sint32)b);
        if (!result)
            return result;
        if (native_second)
            native_second[1] = a;
        else
            w_u32(second + 4, a);
        goto copy_second_x;
    }
    sf_clip_horizontal_values(first, second, 0, 0, native_first, native_second, delta, flags);
    return sf_clip_vertical_values(first, second, 0, 0, native_first, native_second, delta, flags);
copy_first_x:
    result = (native_second ? native_second[0] : r_u32(second));
    if (native_first)
        native_first[0] = result;
    else
        w_u32(first, result);
    return result;
copy_second_x:
    result = (native_first ? native_first[0] : r_u32(first));
    if (native_second)
        native_second[0] = result;
    else
        w_u32(second, result);
    return result;
}

uint32 sub_80083B1C(uint32 first, uint32 second)
{
    FUNCTION_MARKER(0x80083B1Cu, "SCUS_942.40");
    return sf_label_segment_clip_values(first, second, NULL, NULL);
}

uint32 sf_label_segment_clip_native(uint32 first[3], uint32 second[3])
{
    return sf_label_segment_clip_values(0, 0, first, second);
}

static sint32 sf_native_pan_divide(sint32 numerator, sint32 denominator, uint32 site)
{
    if (!denominator)
        sf_native_arithmetic_exception(0x800C1CE0u, site);
    if (denominator == -1 && (uint32)numerator == 0x80000000u)
        sf_native_arithmetic_exception(0x800C1CE0u, site + 24u);
    return numerator / denominator;
}

void sub_800C1CE0(uint32 resource, sint16 index, sint16 target, sint16 direction, sint16 steps)
{
    FUNCTION_MARKER(0x800C1CE0, "SCUS_942.40");
    if (index == -1 || r_u8(resource + 12) - 1 < index)
        return;
    uint32 records = r_u32(resource + 4);
    uint32 row = records + index * 24;
    if (target == -1)
        target = r_u16(row + 14);
    uint16 kind = r_u16(row) & 31;
    if (kind == 11)
    {
        for (sint32 ordinal = 0; ordinal < r_u8(row + 5); ++ordinal)
        {
            uint32 child = records + (index + ordinal) * 24;
            if (r_s8(child + 40) == -1)
                sub_800C1CE0(resource, (sint16)(index + ordinal + 1), target, 1, 0);
        }
        return;
    }
    if (kind == 0 || kind == 14)
    {
        w_u16(row + 10, target);
        return;
    }
    sint32 delta;
    uint32 task;
    if (kind == 1)
    {
        if (r_s8(row + 16) == -1)
        {
            w_u16(row + 10, target);
            return;
        }
        if (!steps)
        {
            uint8 volume = r_u8(row + 9);
            uint8 bus = r_u8(row + 18);
            w_u16(row + 10, target);
            sint16 left, right;
            sf_audio_mix_native(volume, target, &left, &right, bus);
            sint8 count = r_s8(row + 16);
            for (sint32 ordinal = 0; ordinal < count; ++ordinal)
            {
                sint32 voice = sub_800C3470(r_s32(row + 20), ordinal);
                uint8 bank = r_u8(row + 2);
                uint8 program = r_u8(row + 5);
                uint32 bank_resource = r_u32(0x801311B0 + bank * 4);
                sint16 output_left, output_right;
                sf_voice_mix_native(bank_resource, program, ordinal, left, right,
                    &output_left, &output_right);
                sub_800F9F40(voice, output_left, output_right);
                count = r_s8(row + 16);
            }
            return;
        }
        sint16 current = r_s16(row + 10);
        delta = sub_800C3754(direction, current, target);
        if (!delta)
            return;
        task = sub_800C46F0(3, (sint32)resource, index);
        sint32 magnitude = delta < 0 ? -delta : delta;
        if (magnitude < steps)
        {
            sint32 interval = steps / delta;
            w_u16(task + 10, direction);
            if (interval < 0)
                interval = -interval;
            w_u16(task + 8, interval);
            uint16 saved_interval = r_u16(task + 8);
            w_u16(task + 14, 1);
            w_u16(task + 12, saved_interval);
        }
        else
        {
            sint32 step = delta / steps;
            w_u16(task + 14, 0);
            w_u16(task + 10, step);
        }
    }
    else
    {
        if (kind != 2 || r_u8(row + 3) == 99)
            return;
        sint16 current = r_s16(row + 10);
        if (target == current)
            return;
        delta = sub_800C3754(direction, current, target);
        task = sub_800C46F0(2, (sint32)resource, index);
        sint32 magnitude = delta < 0 ? -delta : delta;
        if (magnitude < steps)
        {
            sint32 interval = sf_native_pan_divide(steps, delta, 0x800C2088);
            w_u16(task + 10, direction);
            if (interval < 0)
                interval = -interval;
            w_u16(task + 8, interval);
            uint16 saved_interval = r_u16(task + 8);
            w_u16(task + 14, 1);
            w_u16(task + 12, saved_interval);
        }
        else if (steps)
        {
            sint32 step = delta / steps;
            w_u16(task + 14, 0);
            w_u16(task + 10, step);
        }
    }
    w_u16(task + 16, target);
    w_u16(task + 18, -delta);
}

static uint32 sf_native_motion_integer(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - (uint32)((sint32)(0u - value) >> 12);
    return (uint32)((sint32)value >> 12);
}

static sint32 sf_target_angle_ray_values(uint32 request, const SF_TARGET_RAY *native_request)
{
    uint32 direction[4], endpoint[4], index, angles, origin;
    sint32 scale;
    for (index = 0; index < 4; ++index)
        direction[index] = r_u32(0x80011B18 + 4 * index);
    if (native_request)
        sf_vector_orient_native((const sint32 *)direction, native_request->vector, (sint32 *)direction);
    else
    {
        angles = r_u32(request + 20);
        sf_vector_rotate_angles_guest_native(direction, angles);
    }
    for (index = 0; index < 3; ++index)
    {
        scale = native_request ? native_request->length : r_s32(request + 24);
        direction[index] = (uint32)sub_800C6D4C((sint32)direction[index], scale);
    }
    for (index = 0; index < 3; ++index)
    {
        origin = native_request ? 0 : r_u32(request);
        endpoint[index] = (native_request ? native_request->origin[index] : r_u32(origin + 4 * index)) + direction[index];
    }
    /* sf-segment-wrapper-private-fourths repair */
    endpoint[3] = 0;
    if (native_request)
    {
        SF_TARGET_RAY segment = *native_request;
        segment.excluded = 0xFFFFFFFF;
        return sf_target_segment_endpoint_native(&segment, endpoint);
    }
    /* sf-segment-wrapper-dangling-pointers repair */
    w_u32(request + 4, 0);
    w_u32(request + 12, 0xFFFFFFFF);
    return (uint8)sf_segment_vectors_query_native(request, NULL, endpoint);
}

sint32 sub_8003A8BC(sint32 input)
{
    FUNCTION_MARKER(0x8003A8BCu, "SCUS_942.40");
    return sf_target_angle_ray_values((uint32)input, NULL);
}

uint8 sf_target_angle_ray_native(const SF_TARGET_RAY *request)
{
    return (uint8)sf_target_angle_ray_values(0, request);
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
        if (matrix[index] != r_u32(input + 4u * index))
        {
            equal = 0u;
            break;
        }
    }
    if (equal && (uint16)matrix[4] != r_u16(input + 16u))
        equal = 0u;
    if (equal)
        sub_800DC07C((sint32)object, output);
    else
    {
        for (index = 0u; index < 8u; ++index)
            w_u16(output + 2u * index,
                (uint16)(matrix[index >> 1] >> ((index & 1u) * 16u)));
        w_u16(output + 16u, (uint16)matrix[4]);
    }
    translation[0] = matrix[5];
    translation[1] = matrix[6];
    translation[2] = matrix[7];
    for (index = 0u; index < 3u; ++index)
        prior[index] = r_u32(input + 20u + 4u * index);
    for (index = 0u; index < 3u; ++index)
        destination[index] = r_u32(output + 20u + 4u * index);
    if (translation[0] == prior[0])
        translation[0] = destination[0];
    else if (translation[1] != prior[1] && translation[2] != prior[2])
        goto write_translation;
    if (translation[1] == prior[1])
        translation[1] = destination[1];
    if (translation[2] == prior[2])
        translation[2] = destination[2];
    sf_model_parent_translation_native(object, translation);
write_translation:
    w_u32(output + 20u, translation[0]);
    w_u32(output + 24u, translation[1]);
    w_u32(output + 28u, translation[2]);
    return translation[2];
}

uint32 sub_800546F0(uint32 effect)
{
    uint32 extent[4], position[3], projection[3], index, record, y, threshold, velocity;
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
            if (!(node & 1) && (sint32)r_s16(0x80116AE4u) + 12 < 120)
            {
                velocity = r_u32(record + 20u);
                x = r_u32(record);
                w_u32(record + 20u, (uint32)((sint32)~velocity >> 3));
                position[0] = x;
                position[1] = (uint32)(sint32)r_s16(effect + 28u);
                position[2] = r_u32(record + 8u);
                sf_effect_bounds_native(position, extent);
                sub_8004C5C8(1365, 3, 0);
                sub_8004C5F0(8, 0xEF9F9Fu);
                w_u32(0x8011697Cu, 802u);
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
                        velocity = (uint32)rcos((sint32)random);
                        w_u32(nested + 16u, (uint32)((sint32)velocity >> 8));
                        w_u32(nested + 20u, 0);
                        velocity = (uint32)rsin((sint32)random);
                        w_u32(nested + 24u, (uint32)((sint32)velocity >> 8));
                        sf_project_world_guest_native(nested, projection);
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
            w_u32(record + 4u, y + ((sint32)velocity < 0 ?
                0u - (uint32)((sint32)(0u - velocity) >> 12) : (uint32)((sint32)velocity >> 12)));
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
    sint32 start[3], finish[3];
    FUNCTION_MARKER(0x8005C55Cu, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        table = r_u32(0x80116798u);
        selected = sub_8005B3A4(table, entity);
        table = r_u32(0x80116798u);
        start[0] = r_s16(table + 12u * selected);
        start[1] = r_s16(table + 12u * selected + 2u);
        start[2] = r_s16(table + 12u * selected + 4u);
        sf_actor_point_direction_native(entity, start, state);
        index = r_u8(state + 67u);
        table = r_u32(0x80116798u);
        finish[0] = r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        finish[1] = r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        finish[2] = r_s16(table + 12u * index + 4u);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u8(output + 68u, 1);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 72u, finish[0]);
        w_u32(output + 76u, finish[1]);
        w_u32(output + 80u, finish[2]);
        w_u32(output + 84u, 0u);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 88u, start[0]);
        w_u32(output + 92u, start[1]);
        w_u32(output + 96u, start[2]);
        w_u32(output + 100u, 0u);
        w_u16(state + 48u, 32767);
        flags = r_u32(state + 32u);
        w_u8(state + 73u, selected);
        w_u16(0x80116B50u, 5);
        w_u32(state + 32u, flags | 0x1000u);
    }
    else if (!(r_u32(state + 32u) & 0x1000u))
    {
        w_u16(0x80116B50u, 7);
        sub_8005C2AC(entity);
    }
    w_u16(0x8011679Cu, r_u16(entity + 2u));
    w_u8(state + 65u, 127);
    w_u8(state + 76u, 0);
    return 127u;
}

uint32 sub_8005BEB4(uint32 entity)
{
    uint32 state, table, selected, index, body, output, flags;
    sint32 start[3], finish[3];
    FUNCTION_MARKER(0x8005BEB4u, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        table = r_u32(0x80116798u);
        selected = sub_8005B3A4(table, entity);
        table = r_u32(0x80116798u);
        start[0] = r_s16(table + 12u * selected);
        start[1] = r_s16(table + 12u * selected + 2u);
        start[2] = r_s16(table + 12u * selected + 4u);
        sf_actor_point_direction_native(entity, start, state);
        index = r_u8(state + 67u);
        table = r_u32(0x80116798u);
        finish[0] = r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        finish[1] = r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        finish[2] = r_s16(table + 12u * index + 4u);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u8(output + 68u, 1);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 72u, finish[0]);
        w_u32(output + 76u, finish[1]);
        w_u32(output + 80u, finish[2]);
        w_u32(output + 84u, 0u);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 88u, start[0]);
        w_u32(output + 92u, start[1]);
        w_u32(output + 96u, start[2]);
        w_u32(output + 100u, 0u);
        flags = r_u32(state + 32u);
        w_u16(state + 48u, 32767);
        w_u8(state + 73u, selected | 0x80u);
        w_u16(0x80116B50u, 5);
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
        w_u8(state + 73u, flags);
    }
    else
        w_u16(state + 48u, 0);
    return flags;
}

uint32 sub_8005C09C(uint32 entity)
{
    uint32 state, table, index, body, output, flags;
    sint32 start[3], finish[3];
    FUNCTION_MARKER(0x8005C09Cu, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        index = r_u8(state + 67u);
        table = r_u32(0x80116798u);
        start[0] = r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        start[1] = r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        start[2] = r_s16(table + 12u * index + 4u);
        sf_actor_point_direction_native(entity, start, state);
        index = r_u8(state + 73u);
        table = r_u32(0x80116798u);
        finish[0] = r_s16(table + 12u * index);
        index = r_u8(state + 73u);
        finish[1] = r_s16(table + 12u * index + 2u);
        index = r_u8(state + 73u);
        finish[2] = r_s16(table + 12u * index + 4u);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u8(output + 68u, 1);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 72u, finish[0]);
        w_u32(output + 76u, finish[1]);
        w_u32(output + 80u, finish[2]);
        w_u32(output + 84u, 0u);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 88u, start[0]);
        w_u32(output + 92u, start[1]);
        w_u32(output + 96u, start[2]);
        w_u32(output + 100u, 0u);
        flags = r_u32(state + 32u);
        w_u16(state + 48u, 32767);
        w_u16(0x80116B50u, 5);
        w_u8(state + 65u, 0);
        w_u32(state + 32u, flags | 0x1000u);
        return 5u;
    }
    flags = r_u32(state + 32u) & 0x1000u;
    if (flags)
        return flags;
    body = r_u32(entity + 16u);
    flags = r_u32(body);
    w_u16(0x80116B50u, 5);
    flags &= 0x400u;
    if (flags)
        return flags;
    index = r_u8(state + 67u);
    flags = r_u8(state + 73u);
    if (flags == index)
        w_u16(state + 48u, 0);
    else
    {
        w_u8(state + 73u, index);
        return (uint32)sub_80028F3C(r_s16(entity + 2u), 46);
    }
    return flags;
}

uint32 sub_8005C728(uint32 entity)
{
    uint32 state, table, index, body, output, flags, result, x, z;
    sint32 start[3], finish[3];
    FUNCTION_MARKER(0x8005C728u, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        index = r_u8(state + 67u);
        table = r_u32(0x80116798u);
        start[0] = r_s16(table + 12u * index);
        index = r_u8(state + 67u);
        start[1] = r_s16(table + 12u * index + 2u);
        index = r_u8(state + 67u);
        start[2] = r_s16(table + 12u * index + 4u);
        sf_actor_point_direction_native(entity, start, state);
        index = r_u8(state + 73u);
        table = r_u32(0x80116798u);
        finish[0] = r_s16(table + 12u * index);
        index = r_u8(state + 73u);
        finish[1] = r_s16(table + 12u * index + 2u);
        index = r_u8(state + 73u);
        finish[2] = r_s16(table + 12u * index + 4u);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u8(output + 68u, 1);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 72u, finish[0]);
        w_u32(output + 76u, finish[1]);
        w_u32(output + 80u, finish[2]);
        w_u32(output + 84u, 0u);
        body = r_u32(entity + 12u);
        output = r_u32(body + 408u);
        w_u32(output + 88u, start[0]);
        w_u32(output + 92u, start[1]);
        w_u32(output + 96u, start[2]);
        w_u32(output + 100u, 0u);
        w_u16(state + 48u, 32767);
        flags = r_u32(state + 32u);
        index = r_u8(state + 67u);
        w_u8(state + 73u, index);
        w_u16(0x80116B50u, 7);
        w_u32(state + 32u, flags | 0x1000u);
        w_u8(state + 65u, 127);
        w_u8(state + 76u, 0);
        result = r_u16(entity + 2u);
        w_u16(0x8011679Cu, result);
        return result;
    }
    result = r_u32(state + 32u) & 0x1000u;
    if (result)
        return result;
    w_u8(state + 65u, 127);
    w_u8(state + 76u, 0);
    index = r_u16(entity + 2u);
    w_u16(0x80116B50u, 7);
    w_u16(0x8011679Cu, index);
    sub_8005C2AC(entity);
    result = r_s16(state + 48u);
    if ((sint32)result <= 0)
    {
        x = r_u32(state);
        w_u8(state + 65u, 0);
        w_u16(0x801167A0u, 65535);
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
    sint32 direction[3];
    uint32 first, second, result;
    sint32 point_x, point_z;
    FUNCTION_MARKER(0x8005C2ACu, "SCUS_942.40");
    state = r_u32(entity + 28u);
    index = r_u8(state + 73u);
    table = r_u32(0x80116798u);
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
    direction[0] = (sint32)((uint32)point_x - current_x);
    direction[1] = 0u;
    direction[2] = (sint32)((uint32)point_z - current_z);
    sf_vector_normalize_native(direction);
    first = r_u32(state) * (uint32)direction[0];
    second = r_u32(state + 8u) * (uint32)direction[2];
    result = first + second;
    if ((sint32)result <= 0)
        w_u16(state + 48u, 0);
    return result;
}

static uint32 sf_actor_effect_position_values(sint16 identity, uint32 position, const uint32 *native_position)
{
    uint32 effect, active, record, input, delta, old, table, entity, model, x, y, z;
    sint32 node, previous;
    effect = sub_8004FCB4((sint16)((uint16)identity | 0x4000u));
    if (!effect)
        return 1u;
    active = r_u32(0x80116700u);
    node = r_s16(effect + 30u);
    if (effect == active)
    {
        x = (native_position ? native_position[0] : r_u32(position));
        y = (native_position ? native_position[1] : r_u32(position + 4u));
        z = (native_position ? native_position[2] : r_u32(position + 8u));
        w_u32(0x8011CE38u, x);
        w_u32(0x8011CE3Cu, y);
        w_u32(0x8011CE40u, z);
        input = (native_position ? native_position[3] : r_u32(position + 12u));
        w_u32(0x8011CE44u, input);
    }
    while (node >= 0)
    {
        record = 0x80137740u + 104u * (uint32)node;
        previous = r_s16(effect + 8u);
        input = (native_position ? native_position[0] : r_u32(position));
        delta = input - (uint32)previous;
        old = r_u32(record);
        w_u32(record, old + (uint32)((sint32)delta >> 2));
        previous = r_s16(effect + 10u);
        input = (native_position ? native_position[1] : r_u32(position + 4u));
        delta = input - (uint32)previous;
        old = r_u32(record + 4u);
        w_u32(record + 4u, old + (uint32)((sint32)delta >> 2));
        previous = r_s16(effect + 12u);
        input = (native_position ? native_position[2] : r_u32(position + 8u));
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
    input = (native_position ? native_position[0] : r_u32(position));
    w_u16(effect + 8u, (uint16)input);
    input = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u16(effect + 10u, (uint16)input);
    input = (native_position ? native_position[2] : r_u32(position + 8u));
    w_u16(effect + 12u, (uint16)input);
    return 0u;
}

uint32 sub_80050584(sint16 identity, uint32 position)
{
    FUNCTION_MARKER(0x80050584u, "SCUS_942.40");
    return sf_actor_effect_position_values(identity, position, NULL);
}

uint32 sf_actor_effect_position_native(sint16 identity, const uint32 position[4])
{
    return sf_actor_effect_position_values(identity, 0, position);
}

uint32 sub_8002FD18(sint32 phase)
{
    uint32 entry, kind, link, table, entity, state, flags, result;
    uint16 message;
    sint32 count, index = 0, identity, health;
    FUNCTION_MARKER(0x8002FD18u, "SCUS_942.40");
    count = r_s32(0x80116B74u);
    w_u32(0x80115E90u, 0);
    w_u16(0x80115E94u, 65535);
    w_u16(0x80115E96u, 65535);
    if (count <= 0)
        return 0xFFFFFFFFu;
    for (;;)
    {
        entry = r_u32(0x80130F10u + 4u * (uint32)index);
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
            ++index;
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
                w_u32(0x80115E90u, result);
                w_u16(0x80115E94u, (uint16)identity);
                if (result & 1u)
                {
                    state = r_u32(entity + 24u);
                    health = r_s16(state + 8u);
                    if (health > 0 && r_u32(0x80115E80u) == 1u &&
                        r_u8(0x8010C38Du + ((uint32)phase << 5)) && health != 32767)
                    {
                        message = r_u16(0x80115E98u);
                        if (message == 65535u)
                        {
                            result = (uint32)sub_80085EB0((uint16)identity, r_u32(0x8011628Cu), 8, 0);
                            w_u16(0x80115E98u, (uint16)result);
                        }
                        else
                            sub_80086540(message, 8u);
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
            w_u16(0x80115E96u, (uint16)identity);
            w_u32(state + 212u, flags & 0xFFFF3FFFu);
            ++index;
        }
        if (index >= count)
            return (uint32)index * 4u;
    }
}

uint32 sub_8002F5D8(sint32 mode)
{
    uint32 phase, camera, state, first, second, setting, saved, model, flags, result;
    FUNCTION_MARKER(0x8002F5D8u, "SCUS_942.40");
    if (sub_8002F598() < mode)
    {
        if (!mode)
        {
            sub_8001D018(1, 0, 0);
            w_u32(0x80115E80, 1);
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
                w_u32(0x80115E80, setting);
            }
            else if (mode == 2)
            {
                sub_8001CF84(1, 0u, 0);
                phase = r_u32(0x80115FB8u);
                if (phase == 12u)
                {
                    w_u32(0x80115E80, 3);
                    sub_80044848(3);
                    camera = r_u32(0x80115D84u);
                    saved = r_u32(0x80115EA0);
                    w_u8(camera + 3392u, 1);
                    first = r_u32(0x80115D84u);
                    w_u32(camera + 3356u, saved);
                    sub_80018994(first, 1, 8, 1);
                }
                else if (phase == 13u)
                {
                    w_u32(0x80115E80, 2);
                    sub_80015B68(0, 0);
                    sub_80044848(2);
                    saved = r_u32(0x80115E9C);
                    w_u8(0x8013D470u, 1);
                    w_u32(0x8013D44Cu, saved);
                    sub_80018994(0x8013C730u, 1, 8, 1);
                }
                else if (phase == 18u)
                {
                    w_u32(0x80115E80, 4);
                    sub_80044848(5);
                }
                camera = r_u32(0x80115D84u);
                state = r_u32(0x80116B9Cu);
                first = r_u32(camera);
                second = r_u32(state + 8u);
            }
            else
                return 2u;
            sub_800C8218((sint32)first, second);
        }
    }
    if ((uint32)mode < 3u)
    {
        flags = r_u32(0x80116654);
        result = 1u << mode;
        w_u32(0x80116654, flags | result);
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
    FUNCTION_MARKER(0x8002F804u, "SCUS_942.40");
    mode = sub_8002F598();
    if (mode == 0)
    {
        sub_8001D018(0, 0, 0);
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
                    w_u32(0x80115EA0u, r_u32(state + 3084u));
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
                    w_u32(0x80115E9Cu, r_u32(0x8013D33Cu));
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
    w_u32(0x80115E80u, 0);
    sub_800C818C((sint32)first, (sint32)model);
    state = r_u32(0x80116B9Cu);
    position = r_u32(state + 8u);
    flags = r_u8(position + 8u);
    w_u8(position + 8u, (uint8)(flags & 0xEFu));
    if (r_u32(0x80116984u))
        sub_80044848(1);
    if (changed)
    {
        flags = r_u32(0x80116654u);
        w_u32(0x80116654u, flags & ~(1u << ((uint32)mode & 31u)));
    }
    next = sub_8002F598();
    if (next >= 0)
    {
        flags = r_u32(0x80116654u);
        w_u32(0x80116654u, flags & ~(1u << ((uint32)next & 31u)));
        return (sint32)sub_8002F5D8(next);
    }
    return next;
}

static uint32 sf_texture_uv_divide(uint32 product, sint32 denominator)
{
    if (!denominator) _break(7u, 0u);
    if (denominator == -1 && product == 0x80000000u) _break(6u, 0u);
    return (uint32)((sint32)product / denominator);
}

uint32 sub_80051E08(uint32 packet, sint32 x0, sint32 y0, sint32 x1, sint32 y1, sint32 x2, sint32 y2)
{
    uint32 xs[3] = {(uint32)x0, (uint32)x1, (uint32)x2};
    uint32 ys[3] = {(uint32)y0, (uint32)y1, (uint32)y2};
    uint32 index, delta, scale, product, u, v, base_u, base_v, page = 0u, offset, result = 0u;
    sint32 denominator;
    FUNCTION_MARKER(0x80051E08u, "SCUS_942.40");
    for (index = 0u; index < 3u; ++index)
    {
        delta = (uint32)r_s16(0x80116768u);
        scale = (uint32)r_s16(0x80116760u);
        product = (xs[index] - delta) * scale;
        denominator = r_s16(0x80116770u);
        u = sf_texture_uv_divide(product, denominator);
        delta = (uint32)r_s16(0x8011676Cu);
        scale = (uint32)r_s16(0x80116764u);
        product = (ys[index] - delta) * scale;
        denominator = r_s16(0x80116774u);
        v = sf_texture_uv_divide(product, denominator);
        base_u = (uint32)r_s16(0x80116758u);
        if (index == 1u)
            w_u16(packet + 22u, r_u16(0x80116754u));
        else if (index == 2u)
            w_u16(packet + 30u, r_u16(0x80116750u));
        base_v = (uint32)r_s16(0x8011675Cu);
        v = base_v + scale - v;
        if (!index)
            page = r_u16(0x80116750u) & 31u;
        offset = (page >= 16u ? page - 16u : page) << 6;
        result = (base_u + u - offset) << 1;
        w_u8(packet + 20u + 8u * index, result);
        w_u8(packet + 21u + 8u * index, v);
    }
    return result;
}

uint32 sub_8008C10C(sint32 identity, sint16 message, sint32 slot)
{
    uint32 table, record, entity, type_index, types, kind, text = 0, callback, args[2], result;
    sint32 type;
    FUNCTION_MARKER(0x8008C10C, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    record = table + 76 * (uint32)identity;
    entity = r_u32(record + 52);
    type = 666;
    if (identity != 666)
    {
        type_index = r_u32(record);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * type_index);
    }
    kind = r_u8(entity + 34);
    if (kind == 11)
    {
        if (!r_u32(0x8012F9B8) && type == 79)
            text = 0x80116380;
    }
    else if ((kind == 13 && (r_u32(entity) & 10) == 10) ||
        (!r_u32(0x8012F9B8) && (type == 120 || type == 87 ||
        (uint32)type - 121 < 2 || (uint32)type - 123 < 2)))
        text = 0x80116380;
    else if (kind == 9 && (r_u8(entity) & 16))
    {
        callback = r_u32(0x8011638C);
        if (callback)
        {
            args[0] = (sint16)identity;
            args[1] = 666;
            if (identity != 666)
            {
                table = r_u32(0x80115CCC);
                type_index = r_u32(table + 76 * (uint32)identity);
                types = r_u32(0x80116B98);
                args[1] = r_s16(types + 20 * type_index);
            }
            callback = r_u32(0x8011638C);
            text = sf_draft_call(callback, 2, args);
        }
    }
    else
    {
        callback = r_u32(0x80116390);
        if (callback)
        {
            args[0] = (sint16)identity;
            args[1] = message;
            text = sf_draft_call(callback, 2, args);
        }
    }
    if (!text)
        text = sub_8008B5BC(message);
    result = 65535;
    if (sub_800EC8A4(text))
        result = sub_80085EB0(identity, text, -1, 0);
    w_u16(0x80121758 + 6 * (uint32)slot, result);
    return result;
}

static uint32 sf_texture_metrics_values(uint32 texture, uint32 output, uint16 *native_output)
{
    uint32 count, cursor, word, next, page = 0, row = 0, candidate, value;
    uint32 minimum = 65535, maximum = 0;
    uint16 fields[6];
    uint32 index;
    count = r_u16(texture + 4);
    cursor = texture + 24;
    do
    {
        word = r_u32(cursor);
        candidate = (word >> 16) & 31;
        if ((candidate & 15) < 6)
            candidate += 6;
        if (page && page != candidate)
            return 1;
        page = candidate;
        candidate = ((word >> 24) & 127) + 480;
        if (row && row != candidate)
            return 2;
        row = candidate;
        value = word & 65535;
        if (maximum < value) maximum = value;
        if (minimum >= value) minimum = value;
        next = r_u32(cursor + 4);
        value = next & 65535;
        if (maximum < value) maximum = value;
        if (minimum >= value) minimum = value;
        value = next >> 16;
        if (maximum < value) maximum = value;
        if (minimum >= value) minimum = value;
        count -= 1;
        cursor += 16;
    } while ((sint32)count > 0);
    fields[0] = (uint16)((page << 6) + ((minimum & 255) >> 1));
    fields[1] = (uint16)((minimum >> 8) + (page >= 16 ? 256 : 0));
    fields[2] = (uint16)(((maximum & 255) - (minimum & 255) + 1) >> 1);
    fields[3] = (uint16)((maximum >> 8) - (minimum >> 8) + 1);
    fields[4] = 768;
    fields[5] = (uint16)row;
    for (index = 0; index < 6; ++index)
    {
        if (native_output)
            native_output[index] = fields[index];
        else
            w_u16(output + 2 * index, fields[index]);
    }
    return 0;
}

uint32 sub_800CF5AC(uint32 texture, uint32 output)
{
    FUNCTION_MARKER(0x800CF5AC, "SCUS_942.40");
    // original sha256: eebc2fb968a4a750a226d361ea5c156d6dcdf8935bf48ece3da84ceaed3c112a
    return sf_texture_metrics_values(texture, output, NULL);
}

sint32 sf_texture_metrics_native(uint32 geometry, uint16 output[6])
{
    return (sint32)sf_texture_metrics_values(geometry, 0, output);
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
        third = (uint32)r_s16(input + 14u);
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
                w_u32(output + 4u * index, packed[index]);
            matrix = 0x80130CD8u;
        }
        else
        {
            for (index = 0u; index < 8u; ++index)
                xport_gte_write_control(index, packed[index]);
        }
    }
}

static uint32 sf_effect_marker_values(sint16 identity, uint32 position, sint32 size, const uint32 *native_position)
{
    uint32 index, player, effect, table, entity, model, result, count, cursor, base, record, tried;
    sint32 node, life;
    index = (uint16)identity & 0xFFFu;
    player = index == (uint32)(sint32)r_s16(0x801169A0u);
    sub_8004C5DC(16u, 0x808080u);
    w_u32(0x8011697Cu, 16u);
    if (native_position)
        effect = sf_effect_spawn_native(-1, native_position, 2, (sint32)player,
            (sint16)((uint16)identity | 0x4000u), size, 0);
    else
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
    count = r_u32(0x801166DCu);
    cursor = (uint32)(sint32)r_s16(0x801166FCu);
    if ((sint32)count <= 0)
        return result;
    base = r_u32(0x80116920u);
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
        if (node >= 0)
        {
            life = r_s16(0x80137764u + 104u * (uint32)node);
            if (life != -32768)
                return sub_8004C06C(record, (uint32)life);
        }
        count = r_u32(0x801166DCu);
        tried += 1u;
        result = (uint32)((sint32)tried < (sint32)count);
        cursor += 1u;
        if (!result)
            return result;
    }
}

uint32 sub_80050258(sint16 identity, uint32 position, sint32 size)
{
    FUNCTION_MARKER(0x80050258u, "SCUS_942.40");
    return sf_effect_marker_values(identity, position, size, NULL);
}

void sf_effect_marker_native(sint16 identity, const uint32 position[3], sint32 scale)
{
    sf_effect_marker_values(identity, 0, scale, position);
}

uint32 sub_8002E390(uint32 entity, uint32 value)
{
    uint32 model, table, linked, related, type, types, state, flags;
    sint16 identity, source_id, related_id, health;
    uint16 other;
    FUNCTION_MARKER(0x8002E390u, "SCUS_942.40");
    identity = r_s16(entity + 2u);
    model = r_u32(entity + 8u);
    table = r_u32(0x80115CCCu);
    linked = r_u32(table + 76u * (uint32)identity + 48u);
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
    w_u16(state + 4u, other);
    source_id = r_s16(entity + 2u);
    state = r_u32(related + 24u);
    related_id = r_s16(related + 2u);
    health = r_s16(state + 8u);
    return sub_80069CB0(-1, source_id, related_id, health, 15);
}

uint32 sub_8002E55C(uint32 entity, sint16 type)
{
    uint32 health, related, counterpart = entity, table, linked, source, destination, previous, model, result, state;
    uint16 maximum_bits;
    sint16 maximum, current;
    FUNCTION_MARKER(0x8002E55Cu, "SCUS_942.40");
    health = r_u32(entity + 24u);
    maximum_bits = r_u16(health + 6u);
    maximum = maximum_bits;
    current = r_s16(health + 8u);
    state = current < maximum / 3 ? 2 : current < (2 * maximum) / 3;
    if (type == 44)
    {
        related = entity;
        counterpart = sub_8002A634(r_s16(entity + 2u), 56);
        source = r_u32(related + 24u);
        destination = r_u32(counterpart + 24u);
    }
    else
    {
        sint16 object_index = r_s16(entity + 2u);
        table = r_u32(0x80115CCCu);
        linked = r_u32(table + 76u * (uint32)object_index + 48u);
        related = r_u32(table + 76u * linked + 52u);
        source = r_u32(counterpart + 24u);
        destination = r_u32(related + 24u);
    }
    result = r_u16(source + 8u);
    w_u16(destination + 8u, result);
    previous = r_u32(related + 4u);
    if (state != previous)
    {
        model = r_u32(r_u32(related + 8u) + 12u);
        w_u32(counterpart + 4u, state);
        w_u32(related + 4u, state);
        /* retain the original reads without reproducing guest local storage */
        r_u32(model + 20u);
        r_u32(model + 24u);
        r_u32(model + 28u);
        r_s16(model + 4u);
        result = 0u - (uint32)r_s16(model + 10u);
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

static sint32 sf_segment_extent_values(uint32 first, uint32 second, uint32 extent, const uint32 *native_first, const uint32 *native_second, const uint32 *native_extent)
{
    uint32 first_x, second_x, first_z, second_z, dx, dz, a, b, c, d, quotient;
    uint32 midpoint[3], size[4];
    second_x = (native_second ? native_second[0] : r_u32(second));
    first_x = (native_first ? native_first[0] : r_u32(first));
    second_z = (native_second ? native_second[2] : r_u32(second + 8u));
    first_z = (native_first ? native_first[2] : r_u32(first + 8u));
    dx = second_x - first_x;
    dz = second_z - first_z;
    if (!dx)
    {
        size[0] = 0u;
        size[1] = (native_extent ? native_extent[1] : r_u32(extent + 4u));
        size[2] = (native_extent ? native_extent[2] : r_u32(extent + 8u));
        midpoint[0] = (native_first ? native_first[0] : r_u32(first));
        a = (native_first ? native_first[1] : r_u32(first + 4u));
        b = (native_second ? native_second[1] : r_u32(second + 4u));
        midpoint[1] = (uint32)((sint32)(a + b) >> 1);
        a = (native_first ? native_first[2] : r_u32(first + 8u));
        b = (native_second ? native_second[2] : r_u32(second + 8u));
        midpoint[2] = (uint32)((sint32)(a + b) >> 1);
        size[3] = 0u;
        return sf_segment_bounds_native(midpoint, size);
    }
    if (!dz)
    {
        size[0] = (native_extent ? native_extent[0] : r_u32(extent));
        size[1] = (native_extent ? native_extent[1] : r_u32(extent + 4u));
        size[2] = 0u;
        a = (native_first ? native_first[0] : r_u32(first));
        b = (native_second ? native_second[0] : r_u32(second));
        midpoint[0] = (uint32)((sint32)(a + b) >> 1);
        a = (native_first ? native_first[1] : r_u32(first + 4u));
        b = (native_second ? native_second[1] : r_u32(second + 4u));
        midpoint[1] = (uint32)((sint32)(a + b) >> 1);
        midpoint[2] = (native_first ? native_first[2] : r_u32(first + 8u));
        size[3] = 0u;
        return sf_segment_bounds_native(midpoint, size);
    }
    if (dx == 0xFFFFFFFFu && (dz << 8) == 0x80000000u)
        sf_native_arithmetic_exception(0x8004C414u, 0x8004C534u);
    quotient = (sint32)(dz << 8) / (sint32)dx;
    w_u32(0x80116714u, 3u);
    a = (native_first ? native_first[0] : r_u32(first));
    b = (native_first ? native_first[1] : r_u32(first + 4u));
    c = (native_first ? native_first[2] : r_u32(first + 8u));
    w_u32(0x8011CE48u, a);
    w_u32(0x8011CE4Cu, b);
    w_u32(0x8011CE50u, c);
    d = (native_first ? native_first[3] : r_u32(first + 12u));
    w_u32(0x8011CE54u, d);
    a = (native_second ? native_second[0] : r_u32(second));
    b = (native_second ? native_second[1] : r_u32(second + 4u));
    c = (native_second ? native_second[2] : r_u32(second + 8u));
    w_u32(0x8011CE58u, a);
    w_u32(0x8011CE5Cu, b);
    w_u32(0x8011CE60u, c);
    d = (native_second ? native_second[3] : r_u32(second + 12u));
    w_u32(0x8011CE64u, d);
    w_u32(0x8011CE68u, 127u);
    a = (native_extent ? native_extent[1] : r_u32(extent + 4u));
    w_u32(0x8011CE6Cu, a);
    w_u32(0x80116710u, quotient);
    return (sint32)a;
}

sint32 sub_8004C414(uint32 first, uint32 second, uint32 extent)
{
    FUNCTION_MARKER(0x8004C414u, "SCUS_942.40");
    return sf_segment_extent_values(first, second, extent, NULL, NULL, NULL);
}

sint32 sf_segment_extent_guest_native(uint32 first, uint32 second, const uint32 extent[4])
{
    return sf_segment_extent_values(first, second, 0, NULL, NULL, extent);
}

sint32 sf_segment_extent_native(const uint32 first[4], const uint32 second[4], const uint32 extent[4])
{
    return sf_segment_extent_values(0, 0, 0, first, second, extent);
}

static uint32 sf_clip_horizontal_values(uint32 first, uint32 second, uint32 slope, uint32 flags,
    uint32 *native_first, uint32 *native_second, const uint32 *native_slope, const uint32 *native_flags)
{
    uint32 cursor = flags, point, other, denominator, x, y, product;
    uint32 dx = 0, dy = 0;
    uint32 native_index = 0;
    uint32 *native_point;
    do
    {
        point = (native_flags ? native_index == 0 : cursor == flags) ? first : second;
        native_point = (native_flags ? native_index == 0 : cursor == flags) ? native_first : native_second;
        denominator = (native_slope ? native_slope[0] : r_u32(slope));
        other = native_flags ? native_index == 0 : cursor < flags + 4;
        if (denominator)
        {
            if (((native_flags ? native_flags[native_index] : r_u32(cursor)) & 2) && !((native_flags ? native_flags[other] : r_u32(flags + 4 * other)) & 2))
            {
                x = (native_point ? native_point[0] : r_u32(point));
                product = (native_slope ? native_slope[1] : r_u32(slope + 4));
                dx = x - 134;
                product *= dx;
                dy = sf_native_clip_quotient(product, denominator);
                y = (native_point ? native_point[1] : r_u32(point + 4));
                if (native_point)
                    native_point[0] = x - dx;
                else
                    w_u32(point, x - dx);
                if (native_point)
                    native_point[1] = y - dy;
                else
                    w_u32(point + 4, y - dy);
            }
            if (((native_flags ? native_flags[native_index] : r_u32(cursor)) & 1) && !((native_flags ? native_flags[other] : r_u32(flags + 4 * other)) & 1))
            {
                x = (native_point ? native_point[0] : r_u32(point));
                product = (native_slope ? native_slope[1] : r_u32(slope + 4));
                dx = x + 150;
                product *= dx;
                denominator = (native_slope ? native_slope[0] : r_u32(slope));
                dy = sf_native_clip_quotient(product, denominator);
                y = (native_point ? native_point[1] : r_u32(point + 4));
                if (native_point)
                    native_point[0] = x - dx;
                else
                    w_u32(point, x - dx);
                if (native_point)
                    native_point[1] = y - dy;
                else
                    w_u32(point + 4, y - dy);
            }
            if ((native_point ? native_point[1] : r_u32(point + 4)) + 88 >= 161)
            {
                x = (native_point ? native_point[0] : r_u32(point));
                y = (native_point ? native_point[1] : r_u32(point + 4));
                if (native_point)
                    native_point[0] = x + dx;
                else
                    w_u32(point, x + dx);
                if (native_point)
                    native_point[1] = y + dy;
                else
                    w_u32(point + 4, y + dy);
                return 0;
            }
        }
        if (native_flags)
        {
            ++native_index;
            if (native_index == 2)
                break;
        }
        else
        {
            cursor += 4;
            if ((sint32)cursor >= (sint32)(flags + 8))
                break;
        }
    } while (1);
    return 1;
}

uint32 sub_80083800(uint32 first, uint32 second, uint32 slope, uint32 flags)
{
    FUNCTION_MARKER(0x80083800u, "SCUS_942.40");
    return sf_clip_horizontal_values(first, second, slope, flags, NULL, NULL, NULL, NULL);
}

uint32 sf_clip_horizontal_native(uint32 first, uint32 second, const uint32 slope[2], const uint32 flags[2])
{
    return sf_clip_horizontal_values(first, second, 0, 0, NULL, NULL, slope, flags);
}

static uint32 sf_clip_vertical_values(uint32 first, uint32 second, uint32 slope, uint32 flags,
    uint32 *native_first, uint32 *native_second, const uint32 *native_slope, const uint32 *native_flags)
{
    uint32 cursor = flags, point, other, denominator, x, y, product;
    uint32 dy = 0, dx = 0;
    uint32 native_index = 0;
    uint32 *native_point;
    do
    {
        point = (native_flags ? native_index == 0 : cursor == flags) ? first : second;
        native_point = (native_flags ? native_index == 0 : cursor == flags) ? native_first : native_second;
        denominator = (native_slope ? native_slope[1] : r_u32(slope + 4));
        other = native_flags ? native_index == 0 : cursor < flags + 4;
        if (denominator)
        {
            if (((native_flags ? native_flags[native_index] : r_u32(cursor)) & 8) && !((native_flags ? native_flags[other] : r_u32(flags + 4 * other)) & 8))
            {
                y = (native_point ? native_point[1] : r_u32(point + 4));
                product = (native_slope ? native_slope[0] : r_u32(slope));
                dy = y - 72;
                product *= dy;
                dx = sf_native_clip_quotient(product, denominator);
                y = (native_point ? native_point[1] : r_u32(point + 4));
                x = (native_point ? native_point[0] : r_u32(point));
                if (native_point)
                    native_point[1] = y - dy;
                else
                    w_u32(point + 4, y - dy);
                if (native_point)
                    native_point[0] = x - dx;
                else
                    w_u32(point, x - dx);
            }
            if (((native_flags ? native_flags[native_index] : r_u32(cursor)) & 4) && !((native_flags ? native_flags[other] : r_u32(flags + 4 * other)) & 4))
            {
                y = (native_point ? native_point[1] : r_u32(point + 4));
                product = (native_slope ? native_slope[0] : r_u32(slope));
                dy = y + 88;
                product *= dy;
                denominator = (native_slope ? native_slope[1] : r_u32(slope + 4));
                dx = sf_native_clip_quotient(product, denominator);
                y = (native_point ? native_point[1] : r_u32(point + 4));
                x = (native_point ? native_point[0] : r_u32(point));
                if (native_point)
                    native_point[1] = y - dy;
                else
                    w_u32(point + 4, y - dy);
                if (native_point)
                    native_point[0] = x - dx;
                else
                    w_u32(point, x - dx);
            }
            x = (native_point ? native_point[0] : r_u32(point));
            if (x + 150 >= 285)
            {
                y = (native_point ? native_point[1] : r_u32(point + 4));
                if (native_point)
                    native_point[0] = x + dx;
                else
                    w_u32(point, x + dx);
                if (native_point)
                    native_point[1] = y + dy;
                else
                    w_u32(point + 4, y + dy);
                return 0;
            }
        }
        if (native_flags)
        {
            ++native_index;
            if (native_index == 2)
                break;
        }
        else
        {
            cursor += 4;
            if ((sint32)cursor >= (sint32)(flags + 8))
                break;
        }
    } while (1);
    return 1;
}

uint32 sub_8008398C(uint32 first, uint32 second, uint32 slope, uint32 flags)
{
    FUNCTION_MARKER(0x8008398Cu, "SCUS_942.40");
    return sf_clip_vertical_values(first, second, slope, flags, NULL, NULL, NULL, NULL);
}

uint32 sf_clip_vertical_native(uint32 first, uint32 second, const uint32 slope[2], const uint32 flags[2])
{
    return sf_clip_vertical_values(first, second, 0, 0, NULL, NULL, slope, flags);
}

static uint32 sf_impact_particle_values(uint32 position, sint32 size, sint32 mode, const uint32 *native_position)
{
    uint32 direction[4], extent[4], height, random, effect;
    uint32 selected_height;
    direction[0] = r_u32(0x80011F80u);
    direction[1] = r_u32(0x80011F84u);
    direction[2] = r_u32(0x80011F88u);
    direction[3] = r_u32(0x80011F8Cu);
    extent[0] = (uint32)size - 1u;
    extent[1] = extent[0];
    extent[2] = extent[0];
    if (r_s16(0x80116AE4u) + 16 >= 120)
        return 0u;
    if (r_s16(0x80130C88u) == 8)
        height = (native_position ? native_position[1] : r_u32(position + 4u)) - 96u;
    else
        height = (native_position ? native_position[1] : r_u32(position + 4u));
    selected_height = sub_800511A0((sint32)height);
    extent[3] = 0u;
    if (native_position)
        sf_effect_bounds_native(native_position, extent);
    else
        sf_effect_bounds_guest_native(position, extent);
    random = randPSX();
    sub_8004C654((random & 31u) + 4u, mode);
    w_u32(0x8011697Cu, 1104u);
    random = randPSX();
    sf_effect_velocity_native(direction, ((random & 3u) << 15) | 32767u, 0);
    random = randPSX();
    effect = sub_8004C0E8((random & 7u) + 1u, 0);
    if (effect)
    {
        w_u8(effect + 35u, 2u);
        w_u16(effect + 26u, 0xD6EAu);
        w_u32(effect + 44u, 7u);
        w_u16(effect + 28u, selected_height);
        w_u32(effect + 48u, 3u);
        random = randPSX();
        sub_8004C7B0(effect, (random & 7u) + 1u);
        w_u8(effect + 38u, 236u);
    }
    return effect;
}

uint32 sub_8005123C(uint32 position, sint32 size, sint32 mode)
{
    FUNCTION_MARKER(0x8005123Cu, "SCUS_942.40");
    return sf_impact_particle_values(position, size, mode, NULL);
}

uint32 sf_impact_particle_native(const uint32 position[3], sint32 size, sint32 colour)
{
    return sf_impact_particle_values(0, size, colour, position);
}

sint32 sub_800DE958(uint32 bounds, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800DE958, "SCUS_942.40");
    sint32 coefficients[9];
    for (uint32 column = 0; column < 3; ++column)
        for (uint32 row = 0; row < 3; ++row)
            coefficients[3 * column + row] = r_s16(matrix + 2 * column + 6 * row);
    for (uint32 column = 0; column < 3; ++column)
    {
        for (uint32 row = 0; row < 3; ++row)
        {
            uint32 end = r_u32(bounds + 16 + 4 * column);
            uint32 start = r_u32(bounds + 4 * column);
            sint32 value = sub_800C6D4C(coefficients[3 * column + row], (sint32)(end - start));
            w_u32(output + 16 + 16 * column + 4 * row, value);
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
                trig = rcos(angle + r_s16(record + parameter));
                radius = r_s16(record + parameter + 2u);
                product = (sint32)((uint32)radius * (uint32)trig);
                value = r_u32(record + (mode == 3u ? 0u : 8u));
                point[mode == 3u ? 0u : 2u] = value + (uint32)(product >> 12);
                trig = rsin(angle + r_s16(record + parameter));
                radius = r_s16(record + parameter + 2u);
                product = (sint32)((uint32)radius * (uint32)trig);
                value = r_u32(record + 4u);
                point[1] = value + (uint32)(product >> 12);
                radius = r_s16(record + parameter + 4u);
                value = r_u32(record + (mode == 3u ? 8u : 0u));
                point[mode == 3u ? 2u : 0u] = value + (uint32)radius;
                sf_project_world_native(point, projected);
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
    sf_model_object_native(camera, &camera_node);
    camera = r_u32(0x80115D84u);
    current = r_s16(effect + 30u);
    value = r_u32(camera);
    scale = (sint32)r_u8(effect + 35u) * 16;
    value = r_u32(value);
    grey = r_u8(camera_node + 6u) & 16u;
    basis[0] = r_u16(value);
    for (index = 1u; index < 9u; ++index)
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
    sf_project_world_native(point, projected);
    size = 0;
    if ((sint32)projected[2] > 0 && projected[0] + 255u < 511u)
    {
        prior_y = (sint32)projected[1];
        sf_project_world_guest_native(record, projected);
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
            result = (uint32)sf_model_object_native(camera, &detached_node);
            current = r_s16(effect + 30u);
            while (current >= 0)
            {
                record = 0x80137740u + 104u * (uint32)current;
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
            sf_project_world_guest_native(record, projected);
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
            value = r_u32(0x801166C0u);
            sample = r_u32(0x801169A4u);
            w_u32(0x801166C0u, value + 1u);
            product = (sint32)((uint32)rcos((sint32)sample) + 8192u);
            phase = r_u32(0x801166BCu);
            value = r_u32(0x801166C0u);
            phase += (uint32)(product >> 6);
            sample = phase * ((value + 1u) & 1u);
            w_u32(0x801166BCu, phase);
            product = (sint32)((uint32)size * (uint32)rcos((sint32)sample));
            value = r_u32(0x801166C0u);
            phase = r_u32(0x801166BCu);
            sample = phase * ((value + 1u) & 3u);
            w_u16(record + 68u, (uint16)((uint32)size + (uint32)(product >> 14)));
            product = (sint32)((uint32)size * (uint32)rcos((sint32)sample));
            scale = r_s16(0x8011670Cu);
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
        value = r_u32(effect + 4u);
        previous = current;
        if (value & 0x200000u)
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

uint32 sub_80025204(sint32 actor, sint32 event)
{
    sint16 identity = (sint16)actor;
    sint32 action, target, linked, type;
    uint32 object, state, handled, finish, value, offset, target_object, objects, result;
    FUNCTION_MARKER(0x80025204u, "SCUS_942.40");
    object = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)identity + 52u);
    handled = 0u;
    finish = 0u;
    switch (event)
    {
    case 34:
        if (!(r_u32(r_u32(object + 16u)) & 0x200u) && !r_s16(0x80116AE6u))
        {
            value = sub_8006CB3C() & 255u;
            if (value && !(r_u32(r_u32(object + 12u) + 404u) & 0x100u))
            {
                sub_8006CA48();
                sub_80017E60();
                sub_80016F90(1);
                sub_800354E8();
                sub_80028F3C(identity, 35);
                sub_80028F3C(identity, 92);
                handled = 1u;
            }
            else
            {
                action = -1;
                type = r_u16(0x80116A98u);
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
                    if ((uint8)sub_8008CDE4(r_s16(0x80116A9Au)))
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
                        sub_80015364(r_u8(0x80116A98u), 4u, identity, target, 0, 0, 0, 0);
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
                value = (uint8)sub_8008B164(object, 5, 0);
                if (!value)
                    value = (uint8)sub_8008B164(object, 6, 0);
                if (!value)
                    value = (uint8)sub_8008B164(object, 7, 0);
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
            sub_80090CDC((uint32)event);
        }
        sub_80028F3C(identity, 35);
        break;
    case 47:
    case 50:
    case 64:
        value = r_u16(0x80116A98u);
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
    if (!finish || identity < 0)
        return (uint32)actor << 16;
    if (identity != r_s32(0x801169D4u))
        return 34u;
    if (event == 34)
    {
        target = r_s16(0x80116A9Au);
        if (target != -1)
        {
            objects = r_u32(0x80115CCCu);
            target_object = r_u32(objects + 76u * (uint32)target + 52u);
            linked = (sint32)r_u32(target_object + 4u);
            if (linked == -1)
            {
                result = 2u;
                if (r_u8(target_object + 34u) != 2u)
                    goto end_target;
                linked = sub_8002A528(r_s16(target_object + 2u), 119);
            }
            else
            {
                result = (uint32)linked << 2;
                if (linked == 666)
                    goto end_target;
                offset = 76u * (uint32)linked;
                value = r_u32(objects + offset);
                type = r_s16(r_u32(0x80116B98u) + 20u * value);
                if (type == 34)
                {
                    uint32 resource = r_u8(target_object + 34u) == 9u ? 0xFFFFFFFFu : 0xFFFFFFFEu;
                    sub_8002CFAC((sint16)linked, resource);
                    linked = (sint32)r_u32(r_u32(0x80115CCCu) + offset + 48u);
                }
                result = (uint32)linked << 2;
                if (linked == 666)
                    goto end_target;
                value = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)linked);
                result = 119u;
                if (r_s16(r_u32(0x80116B98u) + 20u * value) != 119)
                    goto end_target;
            }
            result = sub_80024FFC(object, target_object, 0x801193F0u, linked);
end_target:
            sub_8003550C(0xFFFFFFFFu, 0);
            return result;
        }
    }
    sub_8003550C(0u, 0);
    if ((uint8)sub_8001C960(4))
        sub_80020210();
    return (uint32)sub_8001CC64(0u, 0u, 0u, 0x801193F0u, 1u);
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
    sint32 current, previous = 0, mode = 0, next, chosen, minimum, cursor, moving = 0, effect_identity;
    sint32 velocity, level, amount, life, lifetime, quotient;
    uint32 state, flags, particle, candidate, value, amplitude, spread, halfspread;
    uint32 model, anchor, x, y, z, axis_x, axis_y, axis_z, frame, kind, page, shift, offset;
    FUNCTION_MARKER(0x800536C0u, "SCUS_942.40");
    state = r_u32(effect);
    current = r_s16(effect + 30u);
    if ((sint32)state < 0)
    {
        mode = 3;
        if (state & 0xFF0000u)
            w_u32(effect, state - 0x10000u);
        else if (state & 0xFF00u)
        {
            mode = 2;
            if ((state & 0xFF00u) != 0xFF00u) w_u32(effect, state - 256u);
            if (r_u32(effect + 4u) & 0x800u) moving = 1;
            else
            {
                if ((r_u16(effect + 32u) & 0x3FFFu) < 4095u)
                {
                    model = r_u32(0x80116700u);
                    if (model != effect && (!model || !(r_u32(model + 4u) & 0x80000u)))
                    {
                        w_u32(0x80116700u, effect);
                        w_u16(0x80116708u, r_u8(effect + 35u));
                        sf_536c0_publish(0x80137740u + 104u * (uint32)current);
                    }
                }
                if (!r_s16(effect + 32u)) sf_536c0_publish(0x80137740u + 104u * (uint32)current);
            }
        }
        else
        {
            if ((uint8)state != 255u && state != 0x80000000u) w_u32(effect, state - 1u);
            if (r_u32(0x80116700u) == effect) w_u32(0x80116700u, 0u);
        }
    }
    if ((moving || (r_u32(effect + 4u) & 0x800u)) && r_s16(effect + 28u) != 1)
    {
        velocity = r_s16(effect + 14u);
        x = (uint32)(r_s16(effect + 8u) + velocity / 64);
        velocity = r_s16(effect + 16u);
        y = (uint32)(r_s16(effect + 10u) + velocity / 64);
        w_u16(effect + 8u, (uint16)x);
        velocity = r_s16(effect + 18u);
        z = (uint32)(r_s16(effect + 12u) + velocity / 64);
        w_u16(effect + 10u, (uint16)y);
        amount = r_s16(effect + 26u);
        w_u16(effect + 12u, (uint16)z);
        value = r_u16(effect + 16u) + (uint32)(amount >> 7);
        level = r_s16(0x80116B58u);
        w_u16(effect + 16u, (uint16)value);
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
        amount = (r_s16(effect + 10u) - r_s16(0x80116B58u)) >> 1;
        if (amount >= 256) amount = 255;
        value = (uint32)amount;
        w_u32(candidate + 32u, (value << 16) | (value << 8) | value);
    }
    while (current >= 0)
    {
        particle = 0x80137740u + 104u * (uint32)current;
        value = r_u16(particle + 36u) - 1u;
        w_u16(particle + 36u, (uint16)value);
        effect_identity = r_s16(effect + 32u);
        next = r_s16(particle + 38u);
        if ((sint16)value <= 0)
        {
            if (effect_identity < 0 || (state = r_u32(effect)) == 0x80000000u)
            {
                sub_8004BEDC((sint32)effect, (sint32)particle, previous, current);
                current = next;
                continue;
            }
            if ((sint32)state < 0)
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
            value = (uint32)sub_800EC8F4();
            value = r_u16(particle + 100u) + (value & 7u);
            w_u16(particle + 96u, (uint16)value);
            w_u16(particle + 36u, (uint16)value);
            amplitude = 127u * r_u8(effect + 35u); spread = amplitude >> 7; halfspread = amplitude >> 8;
            value = (uint32)sub_800EC8F4();
            value = (spread & value) - halfspread + (uint32)r_s16(effect + 8u);
            w_u32(particle, value);
            value = (uint32)sub_800EC8F4();
            value = (spread & value) - halfspread + (uint32)r_s16(effect + 12u);
            w_u32(particle + 8u, value);
            flags = r_u32(effect + 4u);
            if (flags & 0x2000u)
            {
                anchor = r_u32(0x801166F8u);
                x = r_u32(r_u32(anchor) + 20u);
                y = 0u - r_u32(r_u32(anchor) + 24u);
                z = r_u32(r_u32(anchor) + 28u);
                axis_x = (uint32)r_s16(r_u32(anchor) + 4u);
                axis_y = 0u - (uint32)r_s16(r_u32(anchor) + 10u);
                axis_z = (uint32)r_s16(r_u32(anchor) + 16u);
                w_u32(particle, x + (uint32)((sint32)axis_x >> 4));
                w_u32(particle + 8u, z + (uint32)((sint32)axis_z >> 4));
                w_u32(particle + 4u, y + (uint32)((sint32)axis_y >> 4));
                level = r_s16(effect + 8u);
                if (level < 0)
                {
                    w_u32(particle, r_u32(particle) - (uint32)((sint32)axis_z >> 5));
                    w_u32(particle + 8u, r_u32(particle + 8u) + (uint32)((sint32)axis_x >> 5));
                    level = r_s16(effect + 8u);
                }
                if (level > 0)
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
                    value = (uint32)sub_800EC8F4();
                    w_u32(particle + 4u, (spread & value) - halfspread + (uint32)r_s16(effect + 10u));
                    spread = amplitude >> 9; halfspread = amplitude >> 10;
                    value = (uint32)sub_800EC8F4();
                    w_u32(particle + 16u, (uint32)r_s16(effect + 14u) + (spread & value) - halfspread);
                    value = (uint32)sub_800EC8F4();
                    w_u32(particle + 20u, ((uint32)r_s16(effect + 16u) + (spread & value) - halfspread) << 12);
                    value = (uint32)sub_800EC8F4();
                    w_u32(particle + 24u, (uint32)r_s16(effect + 18u) + (spread & value) - halfspread);
                }
            }
            else
            {
                value = (uint32)sub_800EC8F4();
                w_u32(particle + 4u, (spread & value) + (uint32)r_s16(effect + 10u));
                spread = amplitude >> 9;
                w_u32(particle + 16u, (halfspread & sub_800EC8F4()) - spread);
                w_u32(particle + 20u, (halfspread & sub_800EC8F4()) << 10);
                w_u32(particle + 24u, (halfspread & sub_800EC8F4()) - spread);
            }
        }
        amount = r_s16(particle + 100u); life = r_s16(particle + 36u); lifetime = r_s16(particle + 96u);
        state = r_u32(effect);
        quotient = sf_536c0_divide(amount * life, lifetime);
        mode = (sint32)state < 0 ? r_s16(particle + 98u) : r_s16(effect + 28u);
        amount = r_s16(particle + 100u);
        frame = r_u32(0x8010C248u + 12u * (uint32)mode) + 44u * ((uint32)amount - (uint32)quotient);
        level = r_s16(frame + 16u);
        value = r_u32(frame + 12u);
        velocity = r_s16(frame + 18u);
        kind = value & 3u;
        page = GetTPage((sint32)kind, 0, level, velocity) & 31u;
        shift = (2u - kind) & 31u;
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
            x = r_u32(particle); value = r_u32(particle + 16u);
            w_u32(particle, x + value);
            amount = r_s16(effect + 26u);
            value = r_u32(particle + 20u) + (uint32)amount;
            amount = (sint32)value;
            y = r_u32(particle + 4u);
            value = amount < 0 ? 0u - (uint32)((sint32)(0u - value) >> 12) : (uint32)(amount >> 12);
            z = r_u32(particle + 8u); x = r_u32(particle + 24u);
            w_u32(particle + 4u, y + value);
            w_u32(particle + 8u, z + x);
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

static sint32 sf_solve_three_rows_values(uint32 matrix, uint32 output, const uint32 *native_matrix)
{
    uint32 row, permutation, second = 0, third = 0, chosen = 0, next, after_next;
    uint32 first_row, second_row, third_row, first[4], other[4], last[4], minors[6];
    uint32 reduced[2], products[3], shift, index, result0, result1, result2;
    for (row = 0; row < 3; ++row)
    {
        chosen = row;
        next = row + 1 < 3 ? row + 1 : 0;
        after_next = next + 1 < 3 ? next + 1 : 0;
        for (permutation = 0; permutation < 2; ++permutation)
        {
            second = permutation ? after_next : next;
            third = permutation ? next : after_next;
            if ((native_matrix ? native_matrix[4 * row] : r_u32(matrix + 16 * row)) &&
                (native_matrix ? native_matrix[4 * second + 1] : r_u32(matrix + 16 * second + 4)) &&
                (native_matrix ? native_matrix[4 * third + 2] : r_u32(matrix + 16 * third + 8)))
                break;
        }
        if ((native_matrix ? native_matrix[4 * chosen] : r_u32(matrix + 16 * chosen)) &&
            (native_matrix ? native_matrix[4 * second + 1] : r_u32(matrix + 16 * second + 4)) &&
            (native_matrix ? native_matrix[4 * third + 2] : r_u32(matrix + 16 * third + 8)))
            break;
    }
    first_row = matrix + 16 * chosen;
    second_row = matrix + 16 * second;
    third_row = matrix + 16 * third;
    const uint32 *native_first = native_matrix ? native_matrix + 4 * chosen : NULL;
    const uint32 *native_other = native_matrix ? native_matrix + 4 * second : NULL;
    const uint32 *native_last = native_matrix ? native_matrix + 4 * third : NULL;
    other[0] = (native_other ? native_other[0] : r_u32(second_row));
    first[1] = (native_first ? native_first[1] : r_u32(first_row + 4));
    other[1] = (native_other ? native_other[1] : r_u32(second_row + 4));
    first[0] = (native_first ? native_first[0] : r_u32(first_row));
    first[2] = (native_first ? native_first[2] : r_u32(first_row + 8));
    other[2] = (native_other ? native_other[2] : r_u32(second_row + 8));
    first[3] = (native_first ? native_first[3] : r_u32(first_row + 12));
    other[3] = (native_other ? native_other[3] : r_u32(second_row + 12));
    last[0] = (native_last ? native_last[0] : r_u32(third_row));
    last[1] = (native_last ? native_last[1] : r_u32(third_row + 4));
    last[2] = (native_last ? native_last[2] : r_u32(third_row + 8));
    last[3] = (native_last ? native_last[3] : r_u32(third_row + 12));
    minors[0] = first[1] * other[0] - first[0] * other[1];
    minors[1] = first[2] * other[0] - first[0] * other[2];
    minors[2] = first[3] * other[0] - first[0] * other[3];
    minors[3] = first[1] * last[0] - first[0] * last[1];
    minors[4] = first[2] * last[0] - first[0] * last[2];
    minors[5] = first[3] * last[0] - first[0] * last[3];
    shift = sf_scalar_reduction_shift(sf_da628_maximum(minors, 6));
    if (shift)
        for (index = 0; index < 6; ++index) minors[index] = sf_da628_shift(minors[index], shift);
    reduced[0] = minors[1] * minors[3] - minors[0] * minors[4];
    reduced[1] = minors[2] * minors[3] - minors[0] * minors[5];
    shift = sf_scalar_reduction_shift(sf_da628_maximum(reduced, 2));
    if (shift)
    {
        reduced[0] = sf_da628_shift(reduced[0], shift);
        reduced[1] = sf_da628_shift(reduced[1], shift);
    }
    products[0] = minors[0] * reduced[0];
    products[1] = minors[2] * reduced[0] - minors[1] * reduced[1];
    products[2] = minors[0] * reduced[1];
    shift = sf_scalar_reduction_shift(sf_da628_maximum(products, 3));
    if (shift)
        for (index = 0; index < 3; ++index) products[index] = sf_da628_shift(products[index], shift);
    result0 = (native_first ? native_first[0] : r_u32(first_row)) * products[0];
    w_u32(output, result0);
    result1 = (native_first ? native_first[3] : r_u32(first_row + 12)) * products[0];
    result2 = (native_first ? native_first[2] : r_u32(first_row + 8)) * products[2];
    index = (native_first ? native_first[1] : r_u32(first_row + 4)) * products[1];
    result0 = r_u32(output);
    w_u32(output + 8, products[0]);
    w_u32(output + 12, products[1]);
    w_u32(output + 16, reduced[0]);
    w_u32(output + 20, reduced[1]);
    w_u32(output + 4, result1 - result2 - index);
    if (!result0) return 1;
    if (!r_u32(output + 8)) return 1;
    return r_u32(output + 16) == 0;
}

sint32 sub_800DA628(uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800DA628, "SCUS_942.40");
    return sf_solve_three_rows_values(matrix, output, NULL);
}

sint32 sf_solve_three_rows_native_guest(const uint32 matrix[12], uint32 output)
{
    return sf_solve_three_rows_values(0, output, matrix);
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
    uint32 target = 0u, point[4], previous_point[4], projection[3], colours[4];
    sint32 direction[3], state;
    uint32 ordinal = 0u;
    uint32 axis, particle, secondary, value, a, b, interpolated[3], accumulated_colour = 100u;
    uint32 phase = 512u, phase_step = 32u, wave_phase, second_wave_phase, wave_step;
    uint32 amplitude_x, amplitude_y, local_x, local_y, strength, wave_x, wave_y, colour;
    sint32 current, next, previous = 0, remaining, denominator, width, scale, height, count, result;
    FUNCTION_MARKER(0x8004D5C4u, "SCUS_942.40");
    if (r_s16(0x80116AE6u) != 3 && r_s16(r_u32(r_u32(0x80116740u) + 24u) + 8u) <= 0)
        w_u16(0x80116AE6u, 3u);
    current = r_s16(0x801169A0u);
    if (current >= 0) target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)current + 52u);
    if (r_s16(0x80116AE6u) != 3) sub_8004D134(target, 0x8011CE98u);
    for (axis = 0u; axis < 3u; ++axis)
        direction[axis] = (sint32)(r_u32(0x8011CE88u + 4u * axis) - r_u32(0x8011CE98u + 4u * axis));
    sf_vector_normalize_native(direction);
    for (axis = 0u; axis < 3u; ++axis)
        w_u32(0x8011CEA8u + 4u * axis, (uint32)((sint32)(0u - (uint32)direction[axis]) >> 4));
    scale = sub_800EC8F4() % 64 + 90;
    value = (uint32)sub_800EC8F4();
    sub_800CD624((sint32)0x8011CDD8u, (sint16)scale, (sint32)(((value & 127u) + 127u) << 16));
    current = r_s16(r_u32(0x8011673Cu) + 30u);
    remaining = r_s16(0x80116730u);
    for (axis = 0u; axis < 4u; ++axis) point[axis] = r_u32(0x8011CE88u + 4u * axis);
    if (remaining > 0)
    {
        remaining = (sint16)(remaining - 1);
        a = r_u32(0x8011CE88u);
        denominator = r_s16(0x8011672Cu);
        value = (uint32)denominator - (uint32)remaining;
        for (axis = 0u; axis < 3u; ++axis)
        {
            a = (uint32)sf_4d5c4_divide((sint32)((uint32)remaining * (axis ? r_u32(0x8011CE88u + 4u * axis) : a)), denominator);
            b = (uint32)sf_4d5c4_divide((sint32)(value * r_u32(0x8011CE98u + 4u * axis)), denominator);
            interpolated[axis] = a + b;
        }
        phase_step = (uint32)sf_4d5c4_divide((sint32)(32u * value), denominator);
        width = r_s16(0x80116734u);
        w_u16(0x80116730u, (uint16)remaining);
        w_u32(0x801166B4u, 0u);
        w_u32(0x801166B8u, 0u);
        amplitude_y = 0u;
        amplitude_x = 2u * (uint32)width;
        state = r_s16(0x80116AE6u);
        w_u32(0x801166B0u, amplitude_x);
        w_u16(0x80116738u, (uint16)amplitude_x);
        for (axis = 0u; axis < 3u; ++axis) w_u32(0x8011CE98u + 4u * axis, interpolated[axis]);
        if (state == 3)
            w_u16(0x80116730u, 0u);
        else if (remaining <= 0)
        {
            w_u32(0x801166B4u, (uint32)width);
            if (!(sub_800EC8F4() & 1)) w_u32(0x801166B4u, 0u - r_u32(0x801166B4u));
            state = r_s32(0x80116AB0u);
            w_u16(0x80116AE6u, 2u);
            sub_80057EF0(1, state, (sint32)0x8011CE98u, 480);
        }
    }
    else
    {
        if (r_s16(0x80116AE6u) == 1)
        {
            state = r_s32(0x80116AB0u);
            w_u16(0x80116AE6u, 2u);
            sub_80057EF0(1, state, (sint32)0x8011CE98u, 480);
        }
        value = r_u32(0x801166B0u);
        if ((sint32)value > 0) w_u32(0x801166B0u, value - (uint32)((sint32)value >> 4));
        value = r_u32(0x801166B4u);
        if ((sint32)value > 0) w_u32(0x801166B4u, value - (uint32)(r_s32(0x801166B0u) >> 4));
        a = (uint32)rsin(r_s32(0x801166B8u));
        amplitude_x = sf_4d5c4_product_shift(r_u32(0x801166B0u), a);
        a = (uint32)rsin(r_s32(0x801166B8u));
        amplitude_y = sf_4d5c4_product_shift(r_u32(0x801166B4u), a);
        value = (uint32)(r_s16(0x80116734u) >> 1) << 12;
        w_u32(0x801166B8u, r_u32(0x801166B8u) + (uint32)((sint32)value / 360));
    }
    value = r_u32(0x801169A4u) & 127u;
    width = r_s16(0x80116734u);
    wave_phase = value * (uint32)(128 - width / 2);
    second_wave_phase = wave_phase;
    wave_step = (uint32)((sint32)((uint32)(width >> 2) << 12) / 360);
    while (current >= 0)
    {
        particle = 0x80137740u + 104u * (uint32)current;
        state = r_s16(0x80116AE6u);
        next = r_s16(particle + 38u);
        if (state == 3)
        {
            value = r_u16(particle + 36u) - 1u;
            w_u16(particle + 36u, (uint16)value);
            if ((uint16)value) previous = current;
            else
            {
                sub_8004BEDC(r_s32(0x8011673Cu), (sint32)particle, previous, current);
                w_u32(0x801166B4u, 256u);
            }
        }
        if (r_s16(particle + 36u) != -32768)
        {
            local_x = amplitude_x;
            if ((sint32)ordinal < 8)
                local_y = (uint32)sf_4d5c4_divide((sint32)amplitude_y, (sint32)(8u - ordinal));
            else if ((sint32)ordinal >= 30 && r_s16(0x80116AE6u) == 2)
            {
                value = 2u * (ordinal - 29u);
                local_x = (uint32)((sint32)amplitude_x >> (value & 31u));
                local_y = (uint32)((sint32)amplitude_y >> (value & 31u));
            }
            else local_y = amplitude_y;
            for (axis = 0u; axis < 3u; ++axis)
            {
                a = ((31u - ordinal) * r_u32(0x8011CE88u + 4u * axis));
                b = ordinal * r_u32(0x8011CE98u + 4u * axis);
                interpolated[axis] = (uint32)((sint32)a / 31) + (uint32)((sint32)b / 31);
            }
            for (axis = 0u; axis < 4u; ++axis) previous_point[axis] = point[axis];
            phase += phase_step;
            strength = (uint32)((sint32)local_y / 16);
            a = (uint32)rsin((sint32)second_wave_phase);
            point[0] = interpolated[0] + sf_4d5c4_product_shift(strength, a);
            a = (uint32)rcos((sint32)second_wave_phase);
            point[2] = interpolated[2] + sf_4d5c4_product_shift(strength, a);
            a = (uint32)rsin((sint32)phase);
            b = (uint32)rsin(512);
            wave_x = sf_4d5c4_product_shift(local_x, a - b);
            a = (uint32)rsin((sint32)wave_phase);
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
            sf_project_world_native(previous_point, projection);
            if ((sint32)projection[2] > 0)
            {
                w_u32(particle + 56u, (uint16)projection[0] - (projection[1] << 16));
                sf_project_world_native(point, projection);
                if ((sint32)projection[2] > 0)
                {
                    w_u32(particle + 64u, (uint16)projection[0] - (projection[1] << 16));
                    height = ((sint32)projection[2] >> 2) - ((sint32)projection[2] >> 4) + r_s8(r_u32(0x8011673Cu) + 38u) - 16;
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
    if (r_s16(r_u32(0x8011673Cu) + 30u) < 0)
    {
        w_u16(0x80116AE6u, 0u);
        return result;
    }
    if (r_s16(0x80116AE6u) != 2) return result;
    value = target ? r_u32(0x801169A4u) & 1u : r_s16(0x80116734u) >= 65;
    if (r_u8(0x80116748u) == 25u) return 25;
    if (!value)
    {
        secondary = sf_effect_ray_native(-1, point, 0x8011CEA8u, 0xFFC8C8u);
        result = -5;
    }
    else
    {
        for (axis = 0u; axis < 4u; ++axis) colours[axis] = r_u32(0x80011F60u + 4u * axis);
        if (target)
        {
            height = (sint32)(r_u32(0x8011CE9Cu) - 96u);
            state = r_s16(0x80116B58u);
            if (state < height) height = state;
            count = (sub_800EC8F4() & 1) + 1;
        }
        else
        {
            height = r_s16(0x80116B58u);
            count = (sub_800EC8F4() & 3) + 3;
        }
        w_u32(0x8011697Cu, 64u);
        sub_8004C354(0x8011CE98u);
        sub_8004C654(24, 0xFFC8C8);
        sf_effect_velocity_native(colours, 2047, 0);
        secondary = sub_8004C0E8(count, 0);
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
