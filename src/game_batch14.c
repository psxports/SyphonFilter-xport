#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>
#include "batch.h"

sint32 sub_8001A0A4(sint32 record)
{
    static const uint32 field_offsets[9] = {12u, 28u, 44u, 92u, 108u, 124u, 220u, 236u, 252u};
    uint32 owner, mode, group, source, destination, first, second, third, fourth;
    uint32 axis, axis_start, axis_limit, index, value, next;
    FUNCTION_MARKER(0x8001A0A4u, "SCUS_942.40");
    owner = (uint32)record;
    if (r_u8(owner) != 1u)
        return 1;
    if (r_u32(owner + 4u) == 0u)
    {
        axis_start = 0u;
        axis_limit = 4u;
    }
    else
    {
        mode = r_u32(owner + 8u);
        if (mode == 0u || mode == 1u)
        {
            for (group = 0u; group < 6u; ++group)
            {
                source = owner + field_offsets[group];
                destination = 0x801183CCu + 16u * group;
                first = r_u32(source);
                second = r_u32(source + 4u);
                third = r_u32(source + 8u);
                if (group == 0u)
                    fourth = r_u32(source + 12u);
                w_u32(destination, first);
                w_u32(destination + 4u, second);
                w_u32(destination + 8u, third);
                if (group != 0u)
                    fourth = r_u32(source + 12u);
                w_u32(destination + 12u, fourth);
            }
            for (index = 6u; index < 9u; ++index)
            {
                value = r_u32(owner + field_offsets[index]);
                w_u32(0x801183CCu + 96u + 4u * (index - 6u), value);
            }
            if (mode == 0u)
                sub_8001ABE4(0x801183CCu);
            else
                sub_8001A924(0x801183CCu);
            for (group = 0u; group < 3u; ++group)
            {
                source = 0x801183CCu + 16u * group;
                destination = owner + field_offsets[group];
                first = r_u32(source);
                second = r_u32(source + 4u);
                third = r_u32(source + 8u);
                if (group == 0u)
                    fourth = r_u32(source + 12u);
                w_u32(destination, first);
                w_u32(destination + 4u, second);
                w_u32(destination + 8u, third);
                if (group != 0u)
                    fourth = r_u32(source + 12u);
                w_u32(destination + 12u, fourth);
            }
            if (mode == 0u)
                return 1;
            axis_start = 4u;
            axis_limit = 8u;
        }
        else if (mode == 2u)
        {
            axis_start = 0u;
            axis_limit = 12u;
        }
        else
            return 0;
    }
    value = r_u32(owner + 12u + axis_start);
    w_u32(0x801183A8u, value);
    for (axis = axis_start; axis < axis_limit; axis += 4u)
    {
        for (index = 1u; index < 9u; ++index)
        {
            value = r_u32(owner + field_offsets[index] + axis);
            w_u32(0x801183A8u + 4u * index, value);
        }
        sub_8001A7AC(0x801183A8u);
        value = r_u32(0x801183A8u);
        if (axis + 4u < axis_limit)
            next = r_u32(owner + 16u + axis);
        w_u32(owner + 12u + axis, value);
        value = r_u32(0x801183ACu);
        w_u32(owner + 28u + axis, value);
        value = r_u32(0x801183B0u);
        w_u32(owner + 44u + axis, value);
        if (axis + 4u < axis_limit)
            w_u32(0x801183A8u, next);
    }
    return 1;
}

sint32 sub_8005C9E4(sint32 a1, sint32 a2, sint32 a3)
{
    uint32 graph = (uint32)a1, actor = (uint32)a2;
    uint32 state, initial_flags, flags, current, action, table, player, row, other_row;
    uint32 type, types, category, control, parent, entity, sequence, value, second;
    sint32 identity;
    FUNCTION_MARKER(0x8005C9E4u, "SCUS_942.40");
    state = r_u32(actor + 28u);
    initial_flags = r_u32(state + 32u);
    current = r_u8(state + 67u);
    w_u32(state + 32u, initial_flags | 0x800u);
    action = r_u16(graph + 12u * current + 6u) & 15u;
    if (!action)
        action = (uint32)a3;
    if (!action)
        goto clear_current;
    player = r_u32(0x80116AB0u);
    table = r_u32(0x80115CCCu);
    entity = r_u32(table + 76u * player + 52u);
    if (r_s16(r_u32(entity + 24u) + 8u) <= 0)
        goto clear_current;
    current = r_u8(state + 72u);
    w_u32(state + 32u, initial_flags | 0xC00u);
    if (current && action != (uint32)a3)
    {
        switch (action)
        {
            case 1:
                identity = r_s16(actor + 2u);
                if (identity != 666)
                {
                    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
                    type = r_u32(row);
                    types = r_u32(0x80116B98u);
                    if (r_s16(types + 20u * type) == 101 && !r_u8(row + 36u))
                    {
                        flags = r_u32(row + 36u) & 0x3000u;
                        if (flags != 0x1000u && flags != 0x2000u)
                        {
                            control = r_u32(r_u32(0x80116B9Cu) + 20u);
                            if (r_s16(control) == identity && r_s16(control + 88u) >= 51)
                            {
                                sub_800588A8(a2);
                                goto cancel;
                            }
                        }
                    }
                }
                w_u32(state + 40u, 0x8010C9C0u);
                goto finish;
            case 2:
                if (!r_u8(state + 72u) || (r_u32(state + 32u) & 0x100u))
                    goto cancel;
                current = r_u8(state + 67u);
                w_u32(state + 40u, 0x8010C9F4u);
                w_u8(state + 73u, (uint8)current);
                goto finish;
            case 3:
                if (r_u8(state + 72u) != 2u || !r_u8(r_u32(0x801169DCu)) || sub_8005BA6C(a2) < 0)
                    goto cancel;
                w_u16(0x80116B02u, r_u16(actor + 2u));
                w_u8(state + 65u, 0);
                identity = r_s16(actor + 2u);
                row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
                category = r_u8(row + 36u);
                if (category)
                {
                    if (category == 19u)
                        goto interaction_sequence;
                }
                else if ((r_u32(row + 36u) & 0x3000u) == 0x1000u)
                    goto interaction_sequence;
                identity = r_s16(actor + 2u);
                row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
                category = r_u8(row + 36u);
                if (category)
                {
                    if (category == 20u)
                        goto interaction_sequence;
                }
                else
                {
                    flags = r_u32(row + 36u) & 0x3000u;
                    if (flags != 0x1000u && flags == 0x2000u)
                        goto interaction_sequence;
                }
                identity = r_s16(actor + 2u);
                table = r_u32(0x80115CCCu);
                current = (uint32)r_s16(actor + 2u);
                row = table + 76u * (uint32)identity;
                other_row = table + 76u * current;
                category = r_u8(row + 36u);
                flags = r_u32(other_row + 36u) & 0x3000u;
                w_u16(0x80116926u, (uint16)category);
                w_u8(other_row + 36u, flags == 0x2000u ? 20 : 19);
            interaction_sequence:
                w_u32(state + 40u, 0x8010CAF4u);
                goto finish;
            case 4:
                if (r_s16(0x80130C88u) != 13)
                    goto default_sequence;
                identity = r_s16(actor + 2u);
                if (identity == 666)
                    goto default_sequence;
                type = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
                types = r_u32(0x80116B98u);
                if (r_s16(types + 20u * type) != 101)
                    goto default_sequence;
                w_u32(state + 32u, r_u32(state + 32u) & 0xFFFFFBFFu);
                entity = r_u32(actor + 28u);
                w_u32(entity + 32u, r_u32(entity + 32u) | 0x80000u);
                goto finish;
            case 5:
                w_u32(state + 40u, 0x8010CA8Cu);
                goto finish;
            case 7:
                if (!r_u8(state + 72u) || (r_u32(state + 32u) & 0x100u) || r_s16(0x801167A0u) >= 0)
                    goto cancel;
                current = r_u8(state + 67u);
                w_u32(state + 40u, 0x8010CA44u);
                w_u8(state + 73u, (uint8)current);
                sub_80059108(a2);
                value = r_u16(actor + 2u);
                second = r_u16(actor + 2u);
                w_u16(0x8011679Cu, (uint16)value);
                w_u16(0x801167A0u, (uint16)second);
                goto finish;
            default:
                goto clear_current;
        }
    }
    if (action == 4u)
    {
        if (initial_flags & 8u)
        {
            identity = r_s16(actor + 2u);
            parent = r_u32(table + 76u * (uint32)identity + 48u);
            entity = r_u32(table + 76u * parent + 52u);
            if (!entity || (r_u8(entity + 1u) & 0x80u))
                goto cancel;
            w_u32(state + 40u, 0x8010CAD4u);
            sub_80015364(20, 3, r_s16(actor + 2u), (sint32)parent, 0, 0, 0, 0);
            w_u8(actor + 35u, r_u8(actor + 35u) & 0xFEu);
            w_u32(state + 32u, r_u32(state + 32u) & 0xFFFFFFF7u);
            sub_8006C620((r_u16(actor + 2u) & 3u) + 378u, a2, 0);
            if (!(r_u32(state + 32u) & 0x20000u))
            {
                sub_80073D88(a2, 1, 0, 1, 1);
                w_u32(state + 32u, r_u32(state + 32u) | 0x20000u);
            }
            goto finish;
        }
    default_sequence:
        w_u32(state + 40u, 0x8010CAB4u);
        goto finish;
    }
    if (action != 6u)
    {
        flags = (initial_flags | 0xC00u) & 0xFFFFFBFFu;
        w_u32(state + 32u, flags);
        return (sint32)flags;
    }
    w_u32(state + 40u, 0x8010CA78u);
    goto finish;
cancel:
    w_u32(state + 32u, r_u32(state + 32u) & 0xFFFFFBFFu);
    goto finish;
clear_current:
    flags = r_u32(state + 32u) & 0xFFFFFBFFu;
    w_u32(state + 32u, flags);
    return (sint32)flags;
finish:
    flags = r_u32(state + 32u);
    if (!(flags & 0x400u))
        return -2049;
    sequence = r_u32(state + 40u);
    w_u32(state + 32u, flags & 0xFFFFF7FFu);
    w_u8(state + 66u, 0);
    value = r_u16(sequence + 2u);
    sequence = r_u32(state + 40u);
    w_u16(state + 48u, (uint16)value);
    value = r_u16(sequence + 6u);
    sequence = r_u32(state + 40u);
    w_u8(state + 70u, (uint8)value);
    current = r_s16(sequence + 8u) != 0;
    flags = r_u32(state + 32u);
    flags = current ? flags | 0x8000u : flags & 0xFFFF7FFFu;
    w_u32(state + 32u, flags);
    sequence = r_u32(state + 40u);
    return (sint32)sub_8005C96C(a2, r_s16(sequence));
}

sint32 sub_800D3100(uint32 view, uint32 node, sint32 ordering_index)
{
    uint32 config, minimum, maximum, expanded_maximum, shift;
    uint32 player, camera, camera_x, camera_z, player_mask, region, region_mask;
    uint32 position[3], visibility, observer, fade, frame, head_slot, saved_head;
    uint32 base_mode, palettes[24], palette_count = 0, first_special = 1;
    uint32 object, metadata, matrix, mode, special, geometry, ordering, prepared;
    uint32 counter, draw_with_ordering, restore_config, result, index;
    sint32 camera_y, vertical_magnitude;
    FUNCTION_MARKER(0x800D3100, "SCUS_942.40");
    config = r_u32(0x80116458);
    minimum = config & 0xFFFF;
    if (r_u8(view + 9))
        minimum += minimum >> 3;
    shift = ((uint32)((sint32)config >> 16) - 1) & 31;
    maximum = minimum + ((sint32)(4096 - minimum) >> shift);
    player = r_u32(0x80116070);
    camera = r_u32(view);
    player_mask = r_u32(r_u32(player + 16) + 40) & 0x20000;
    camera_z = r_u32(camera + 28);
    camera_x = r_u32(camera + 20);
    head_slot = 0x8013D564 + 20 * (uint32)ordering_index;
    saved_head = r_u32(head_slot);
    w_u32(0x1F8003FC, camera_x + (camera_z << 16));
    position[0] = camera_x;
    position[1] = r_u32(r_u32(view) + 24);
    position[2] = r_u32(r_u32(view) + 28);
    position[1] = 0 - position[1];
    region = sf_region_at_native(position);
    region_mask = 666;
    if (region)
        region_mask = r_u32(r_u32(region + 16) + 40) & 0x20000;
    visibility = 0;
    if (!r_u8(view + 9))
    {
        observer = r_u32(view + 156);
        if ((!observer || r_u32(observer)) && !(r_u16(view + 6) & 0x10) && !(r_u16(0x8012D97A) & 1))
            visibility = 1;
    }
    w_u8(0x80116A14, visibility);
    fade = r_u32(0x80116450) ? maximum : 8192;
    (void)r_s16(r_u32(view) + 4);
    camera = r_u32(view);
    w_u32(0x80116454, fade);
    camera_y = r_s16(camera + 10);
    camera = r_u32(view);
    expanded_maximum = maximum + ((sint32)maximum >> 1);
    (void)r_s16(camera + 16);
    vertical_magnitude = -camera_y;
    if (vertical_magnitude < 0)
        vertical_magnitude = -vertical_magnitude;
    base_mode = vertical_magnitude >= 2501 ? 2048 : vertical_magnitude >= 1801 ? 768 : 256;
    if (!r_u8(view + 9))
    {
        frame = r_u32(0x80116560);
        counter = r_u32(0x80116470);
        w_u32(0x80116AE0, 0);
        w_u32(0x80116928, 0);
        w_u32(0x80116560, frame + 1);
        if ((sint32)counter > 0)
            w_u32(0x80116470, counter - 1);
    }
    while (node)
    {
        object = r_u32(node);
        metadata = r_u32(object + 16);
        if (!(r_u32(metadata + 40) & 0x1000000) || (r_u8(object + 8) & 8))
            goto next_object;
        mode = base_mode;
        counter = r_u16(view + 162);
        matrix = r_u32(object + 12);
        w_u8(0x8011655D, 0);
        w_u16(view + 162, counter + 1);
        special = matrix == 0x8010E1EC;
        prepared = 1;
        if (special && !r_u32(0x80116464) && !first_special && r_s32(0x80116470) <= 0)
            prepared = 0;
        if (prepared)
        {
            if (first_special)
            {
                sub_800C6F44(0x8010E1EC);
                sub_800D3050(ordering_index);
                first_special = 0;
            }
            sub_800D39D8(r_u32(object + 12));
            if (r_u32(0x80116464))
                mode |= 0x80000000;
            if (r_s32(0x80116470) > 0)
                mode |= 0x40000000;
        }
        if (r_u16(view + 6) & 0x10)
            mode = 0x200000C8;
        if (r_u32(metadata + 40) & 0x200000)
        {
            w_u32(0x80116450, 0x3FFF);
            w_u32(0x80116454, 0x2000);
        }
        if (r_u16(view + 6) & 0x80)
        {
            if (r_s16(r_u32(metadata + 32) + 2) == 240)
                goto next_object;
            mode |= 0x10000000;
            w_u32(0x80116450, 0x00050800);
            w_u32(0x80116454, 1000);
        }
        if (!r_u8(view + 9) && (r_u16(0x8012D97A) & 1))
        {
            mode |= 0x10000000;
            w_u32(0x80116450, 0x00040100);
            w_u32(0x80116454, 730);
        }
        sub_800D39D8(r_u32(object + 12));
        if (!special)
        {
            mode = (mode & 0xFFFF0000) | ((mode & 0xFFFF) << 1);
            if (!(r_u8(object + 10) & 0x20) && !sub_800D1898(8000, 200))
                goto next_object;
        }
        else if (region_mask == player_mask && region_mask != 666 && region_mask != (r_u32(metadata + 40) & 0x20000))
        {
            w_u32(head_slot, saved_head + 72);
            w_u8(0x8011655D, 18);
        }
        if (palette_count < 24)
        {
            geometry = r_u32(metadata + 32);
            palettes[palette_count++] = geometry;
        }
        draw_with_ordering = 0;
        if (r_s32(0x80116448) >= 9)
            draw_with_ordering = sub_800D6B04(metadata) != 0;
        geometry = r_u8(object + 10) & 4 ? r_u32(metadata + 36) : r_u32(metadata + 32);
        ordering = draw_with_ordering ? r_u32(head_slot) : 0;
        sub_800D40A4(geometry, mode, ordering, object);
        w_u32(head_slot, saved_head);
        if (r_u32(metadata + 40) & 0x200000)
        {
            restore_config = r_u32(0x80116458);
            w_u32(0x80116454, expanded_maximum);
            w_u32(0x80116450, restore_config);
        }
        if (!special)
            sub_800D39D8(0x8010E1EC);
    next_object:
        node = r_u32(node + 8);
    }
    result = r_u8(view + 9);
    if (result)
        return result;
    result = r_u32(0x80116560) & 1;
    if (result && palette_count)
    {
        for (index = 0; index < palette_count; ++index)
            sub_800C6510(palettes[index], object, special);
        result = 0;
    }
    return result;
}

void sub_800C12E4(uint32 resource, sint16 index, sint16 target, sint16 duration, sint16 mode)
{
    FUNCTION_MARKER(0x800C12E4, "SCUS_942.40");
    if (index == -1 || r_u8(resource + 12) - 1 < index)
        return;
    uint32 records = r_u32(resource + 4);
    uint32 row = records + index * 24;
    if (target == -1)
        target = r_u8(row + 12);
    sint32 stop = target == -3;
    if (stop)
        target = 0;
    uint16 kind = r_u16(row) & 31;
    if (kind == 11)
    {
        for (sint32 ordinal = 0; ordinal < r_u8(row + 5); ++ordinal)
        {
            uint32 child = records + (index + ordinal) * 24;
            if (r_s8(child + 40) == -1)
                sub_800C12E4(resource, (sint16)(index + ordinal + 1), target, 0, 2);
        }
        return;
    }
    if (kind == 0 || kind == 14)
    {
        w_u8(row + 9, target);
        return;
    }
    if (kind == 1)
    {
        w_u16(0x801163D8, 0);
        if (r_s8(row + 16) == -1)
        {
            w_u8(row + 9, target);
            return;
        }
        if (!duration)
        {
            uint32 task = sub_800C484C(4, (sint32)resource, index);
            sub_800C4978((sint32)task);
            sint16 pan = r_s16(row + 10);
            uint8 bus = r_u8(row + 18);
            w_u8(row + 9, target);
            sint16 left, right;
            sf_audio_mix_native((uint8)target, pan, &left, &right, bus);
            sub_800C30EC((sint32)row, left, right);
            if (stop)
                sub_800C2900(resource, index);
            return;
        }
        sint16 delta = (sint16)(target - r_u8(row + 9));
        if (!delta)
            return;
        uint32 task = sub_800C484C(4, (sint32)resource, index);
        if (mode == 3 && task)
        {
            sint16 remaining = (sint16)(target - r_u16(task + 16));
            if (!remaining)
            {
                sint16 pan = r_s16(row + 10);
                uint8 bus = r_u8(row + 18);
                w_u8(row + 9, target);
                sint16 left, right;
                sf_audio_mix_native((uint8)target, pan, &left, &right, bus);
                sub_800C30EC((sint32)row, left, right);
                sub_800C4978((sint32)task);
                if (stop)
                    sub_800C2900(resource, index);
                return;
            }
            sint32 adjusted = delta * duration / remaining;
            if (adjusted < 0)
                adjusted = -adjusted;
            duration = (sint16)adjusted;
            if (duration <= 0)
                duration = 1;
        }
        if (!task)
            task = sub_800C46F0(4, (sint32)resource, index);
        sint32 magnitude = delta;
        if (magnitude < 0)
            magnitude = -magnitude;
        if (magnitude < duration)
        {
            sint32 interval = duration / delta;
            if (interval < 0)
                interval = -interval;
            w_u16(task + 8, interval);
            uint16 saved_interval = r_u16(task + 8);
            w_u16(task + 14, 1);
            w_u16(task + 12, saved_interval);
            uint8 current = r_u8(records + index * 24 + 9);
            w_u16(task + 10, target < current ? -1 : 1);
        }
        else
        {
            sint32 step = delta / duration;
            w_u16(task + 14, 0);
            w_u16(task + 10, step);
        }
        w_u16(task + 16, target);
        w_u16(task + 20, stop);
        return;
    }
    if (kind != 2)
        return;
    uint8 sequence = r_u8(row + 3);
    if (sequence == 99)
        return;
    uint8 bus = r_u8(row + 18);
    sint16 coefficient = r_s16(0x80116858 + bus * 2);
    sint32 new_volume = target * coefficient / 127;
    uint8 current = r_u8(row + 9);
    sint32 old_volume = current * coefficient / 127;
    if (new_volume == old_volume)
        return;
    sint8 track = r_s8(row + 4);
    sint16 change = (sint16)(new_volume - old_volume);
    if (track == -1)
        sub_800F28C4(sequence, change, duration);
    else
        sub_800F2940(sequence, track, change, duration);
    w_u8(records + index * 24 + 9, target);
    if (stop)
    {
        uint32 task = sub_800C46F0(9, (sint32)resource, index);
        w_u16(task + 14, 1);
        w_u16(task + 12, duration);
    }
}

sint32 sub_800659B8(sint32 input_identity)
{
    uint32 actor, state, table, row, flags, model, type_index, parent_actor;
    uint32 x, y, z, fourth, value, control;
    sint32 identity, type, parent, level;
    FUNCTION_MARKER(0x800659B8u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)input_identity + 52u);
    state = r_u32(actor + 28u);
    flags = r_u32(state + 32u);
    if ((flags & 0x200u) || state == 0u)
        return sub_8005F090();
    if (r_u8(state + 67u) == 255u)
        w_u8(state + 67u, 0u);
    sub_800CBA34(r_u32(actor + 8u), 1);
    sub_8006590C((sint32)actor);
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags | 0x200u);
    sub_800489F8((sint32)actor);
    sub_80073CD8((sint32)actor, 1, 0, 0);
    sub_80045C04((sint32)actor);
    if (r_u32(state + 32u) & 2u)
    {
        w_u8(state + 72u, 2u);
        sub_8005898C(input_identity);
        sub_8006C620(469u, (sint32)actor, 0);
        w_u8(state + 82u, 12u);
    }
    if (!(r_u32(state + 32u) & 0x20008u))
    {
        sub_80073D88((sint32)actor, 1, 0, 1, 1);
        flags = r_u32(state + 32u);
        w_u32(state + 32u, flags | 0x20000u);
    }
    if (r_u8(0x801169FCu))
    {
        identity = r_s16(actor + 2u);
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        if (!(r_u32(row + 36u) & 0x300u))
            sub_80059FCC((sint32)actor, 1, 0, 0);
    }
    model = r_u32(actor + 8u);
    w_u8(model + 11u, r_u8(model + 11u) & 0xBFu);
    sub_8005AD04((sint32)actor, 0);
    x = r_u32(0x8011E650u);
    y = r_u32(0x8011E654u);
    z = r_u32(0x8011E658u);
    w_u32(state + 16u, x);
    w_u32(state + 20u, y);
    w_u32(state + 24u, z);
    fourth = r_u32(0x8011E65Cu);
    w_u32(state + 28u, fourth);
    flags = r_u32(state + 32u);
    w_u8(state + 79u, 0u);
    w_u8(state + 78u, 0u);
    w_u16(state + 54u, 0u);
    if (flags & 0x400000u)
    {
        identity = r_s16(actor + 2u);
        type = 666;
        if (identity != 666)
        {
            row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
            type_index = r_u32(row);
            row = r_u32(0x80116B98u) + 20u * type_index;
            type = r_s16(row);
        }
        if (type == 101)
        {
            sub_80028F3C(input_identity, 87);
            flags = r_u32(state + 32u);
            w_u32(state + 32u, flags & 0xFFBFFFFFu);
        }
        else
            sub_80028F3C(input_identity, 86);
    }
    else
    {
        identity = r_s16(actor + 2u);
        type = 666;
        if (identity != 666)
        {
            row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
            type_index = r_u32(row);
            row = r_u32(0x80116B98u) + 20u * type_index;
            type = r_s16(row);
        }
        if (type == 92 && (uint32)r_u16(0x80130C88u) - 11u < 2u && (r_u8(actor) & 0x20u))
            sub_80028F3C(identity, 10);
        else
        {
            identity = r_s16(actor + 2u);
            table = r_u32(0x80115CCCu);
            parent = r_s32(table + 76u * (uint32)identity + 48u);
            parent_actor = r_u32(table + 76u * (uint32)parent + 52u);
            if (parent >= 0 && parent_actor != 0u && r_u32(parent_actor + 28u) != 0u)
            {
                sub_80056C3C((sint32)actor, 1);
                control = r_u32(actor + 16u);
                if (!(r_u32(control) & 0x100u))
                    sub_80028F3C(r_s16(actor + 2u), 43);
            }
            else
            {
                control = r_u32(actor + 16u);
                if (r_u32(control) & 0x100u)
                    sub_80028F3C(input_identity, 45);
            }
        }
    }
    if (input_identity == r_s16(0x80116AAEu))
    {
        w_u8(state + 80u, 0u);
        level = r_s16(0x80130C88u);
        if (level == 0)
        {
            w_u8(state + 82u, 3u);
            w_u16(0x80116A22u, 1228u);
            flags = r_u32(state + 32u);
            w_u32(state + 32u, flags | 0x28000000u);
        }
        else if (level == 3)
        {
            w_u8(state + 82u, 7u);
            flags = r_u32(state + 32u);
            w_u32(state + 32u, flags | 0x28000000u);
        }
        else if (level == 2)
        {
            w_u8(state + 82u, 8u);
            flags = r_u32(state + 32u);
            w_u32(state + 32u, flags | 0x08000000u);
        }
        else
        {
            w_u8(state + 82u, 4u);
            if (r_s16(0x80130C88u) != 13)
                goto finish;
            value = (uint32)sub_800CDAB0();
            w_u8(actor + 33u, value << 1);
        }
    }
    else if (input_identity == r_s16(0x80116B00u))
    {
        w_u8(state + 80u, 0u);
        level = r_s16(0x80130C88u);
        if (level == 5)
        {
            w_u8(state + 82u, 6u);
            value = r_u32(actor + 24u);
            w_u16(value + 6u, 2400u);
            flags = r_u32(state + 32u);
            w_u32(state + 32u, flags | 0x28000000u);
        }
        else if (level == 6)
            w_u8(state + 82u, 8u);
        else if (level == 19)
        {
            w_u8(state + 82u, 9u);
            w_u8(state + 71u, 99u);
        }
        else
            w_u8(state + 82u, 5u);
    }
    else
    {
        identity = r_s16(actor + 2u);
        if ((uint32)identity == r_u32(0x80116AB0u))
        {
            flags = r_u32(state + 32u);
            w_u32(state + 32u, flags | 0x02000000u);
        }
        else
        {
            row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
            if (r_u32(row + 36u) & 0x4000u)
            {
                flags = r_u32(state + 32u);
                w_u32(state + 32u, flags | 0x02000000u);
            }
        }
    }
    if (r_s16(0x80130C88u) == 13 && r_u8(r_u32(actor + 28u) + 82u) >= 3u)
        sub_8005AD04((sint32)actor, 1);
finish:
    model = r_u32(actor + 8u);
    control = r_u32(0x80115FE8u);
    w_u16(model + 22u, 0u);
    if (control != 0u)
        sub_8003D000(input_identity);
    return sub_8005F090();
}

sint32 sub_8004A55C(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x8004A55Cu, "SCUS_942.40");
    uint32 actor = (uint32)a1;
    uint32 body = r_u32(actor + 12u);
    uint32 flags = r_u32(body + 404u);
    uint32 motion = r_u32(body + 408u);
    uint32 definition, properties, model, inactive;
    uint32 x, y, z, fourth, threshold;
    sint32 identity, event, player, target, factor;
    sint32 applied, remaining;

    if (flags & 0x400u)
    {
        identity = r_s16(actor + 2u);
        sub_80028F3C(identity, 20);
        body = r_u32(actor + 12u);
        flags = r_u32(body + 404u);
        w_u32(body + 404u, flags & ~0x400u);
        goto player_event;
    }
    if (flags & 0x200u)
    {
        event = 19;
        goto emit_event;
    }
    if (!(flags & 0x100u))
    {
        definition = r_u32(actor + 16u);
        properties = r_u32(definition);
        if (properties & 0x801000u)
            goto special_event;
        if (r_u8(definition + 8u) != 4u)
            goto falling_event;
    }
    definition = r_u32(actor + 16u);
special_event:
    properties = r_u32(definition);
    if (properties & 0x10000u)
    {
        body = r_u32(actor + 12u);
        if (r_s32(body + 36u) > -73626)
            goto falling_event;
    }
    if (r_u8(definition + 8u) == 8u || sub_800354D8() == 6)
        goto falling_event;
    body = r_u32(actor + 12u);
    if (r_u32(body + 404u) & 0x40000u)
        goto falling_event;
    if (!(uint8)sub_8008B164(a1, 6, 0))
        goto falling_event;
    body = r_u32(actor + 12u);
    if ((r_u32(body + 404u) & 0xC000u) != 0xC000u)
        goto falling_event;
    if ((uint8)sub_8008B164(a1, 6, 1))
    {
        event = 28;
        goto emit_event;
    }

falling_event:
    body = r_u32(actor + 12u);
    if (r_s32(body + 36u) > 0)
        goto reload_definition;
    flags = r_u32(body + 404u);
    if (!(flags & 0x100u))
    {
        definition = r_u32(actor + 16u);
        if (!(r_u32(definition) & 0x800000u) && !(flags & 0x80000u))
            goto reload_definition;
    }
    definition = r_u32(actor + 16u);
    if (r_u32(definition) & 0x1000u)
        goto surface_event;
    if (r_u8(definition + 8u) == 8u)
        goto reload_definition;
    body = r_u32(actor + 12u);
    identity = r_s16(actor + 2u);
    threshold = r_u32(body + 272u);
    player = (sint32)r_u32(0x80116AB0u);
    threshold -= 192u;
    if (identity == player && (sint32)r_u32(body + 300u) >= (sint32)threshold)
    {
        model = r_u32(actor + 8u);
        inactive = 0u;
        if (r_u32(r_u32(model + 16u) + 40u) & 0x400000u)
        {
            if ((r_u8(model + 8u) & 0x10u) || !body)
                inactive = 1u;
        }
        if (!inactive && r_u8((uint32)a2 + 256u))
            inactive = 1u;
        if (!inactive)
        {
            body = r_u32(actor + 12u);
            if (!(r_u32(body + 404u) & 0x80000u))
            {
                identity = r_s16(actor + 2u);
                sub_80028F3C(identity, 107);
                goto reload_definition;
            }
        }
        identity = r_s16(actor + 2u);
    }
    sub_80028F3C(identity, 51);
reload_definition:
    definition = r_u32(actor + 16u);
surface_event:
    if (!(r_u32(definition) & 0x8000u) || r_u8(definition + 8u) == 12u)
        goto player_event;
    body = r_u32(actor + 12u);
    flags = r_u32(body + 404u);
    if (flags & 0x800u)
        event = 33;
    else if (flags & 0x100000u)
        event = 63;
    else
        goto player_event;
emit_event:
    identity = r_s16(actor + 2u);
    sub_80028F3C(identity, event);

player_event:
    identity = r_s16(actor + 2u);
    player = (sint32)r_u32(0x801169D4u);
    if (identity == player)
    {
        definition = r_u32(actor + 16u);
        if (r_u8(definition + 8u) == 2u && (r_u32(definition) & 12u) && sub_800354D8() != 6 && (uint8)sub_8008B164(a1, 3, 1))
        {
            identity = r_s16(actor + 2u);
            sub_80028F3C(identity, 94);
        }
    }
    sub_8004AE84(a1);
    identity = r_s16(actor + 2u);
    player = (sint32)r_u32(0x801169D4u);
    if (identity != player)
        goto finish;
    definition = r_u32(actor + 16u);
    if (!(r_u32(definition) & 0x1000u) && r_u8(definition + 8u) != 4u)
    {
        if (!actor)
            goto finish;
        body = r_u32(actor + 12u);
        if (!body)
            goto finish;
        model = r_u32(body + 416u);
        if (!model || r_u32(model) != 1u)
            goto finish;
    }
    if (!actor)
        goto finish;
    body = r_u32(actor + 12u);
    if (!body || !r_u32(body + 408u))
        goto finish;
    definition = r_u32(actor + 16u);
    if ((r_u32(definition) & 0x1000u) || r_u8(definition + 8u) == 4u)
    {
        x = r_u32(motion + 156u);
        z = r_u32(motion + 164u);
        w_u32(motion + 44u, 0u - x);
        y = r_u32(motion + 160u);
        w_u32(motion + 52u, 0u - z);
        w_u32(motion + 48u, 0u - y);
    }
    x = r_u32(motion + 44u);
    y = r_u32(motion + 48u);
    z = r_u32(motion + 52u);
    fourth = r_u32(motion + 56u);
    if (x || y || z)
    {
        definition = r_u32(actor + 16u);
        factor = r_u8(definition + 8u) == 8u ? 284 : 113;
        target = ratan2((sint32)x, (sint32)z);
        body = r_u32(actor + 12u);
        sf_angle_step_native(r_s32(body + 132u), target, factor, 0u, &applied, &remaining);
        body = r_u32(actor + 12u);
        w_u32(body + 212u, (uint32)applied << 12u);
    }
finish:
    if (r_u8(motion + 308u))
        sub_80094DC0(a1);
    return 1;
}

sint32 sub_800C84F4(sint32 object, sint8 update)
{
    uint32 view = object;
    uint32 sprites, primitives, lines, scene, packet, end, limit;
    uint32 primitive, depth, ordering, count, flags, kind, words, first, second;
    sint32 selected, phase;
    uint8 skip = 0;
    FUNCTION_MARKER(0x800C84F4, "SCUS_942.40");
    sprites = r_u32(view + 144);
    primitives = r_u32(view + 152);
    lines = r_u32(view + 148);
    selected = r_s16(0x80116460);
    w_u16(view + 160, 0);
    w_u16(view + 162, 0);
    first = r_u32(0x801168B8 + 4 * (uint32)selected);
    second = r_u32(0x801164A4);
    count = r_u8(view + 10);
    end = first + second;
    limit = 1u << (count & 31);
    phase = r_s32(0x80116448);
    scene = r_u32(view + 140);
    w_u32(0x80116A70, 0);
    w_u32(0x801169F8, 0);
    w_u32(0x801164A0, end);
    if (phase < 2 || (!r_u8(view + 9) && (r_u16(0x8012D97A) & 1)))
        skip = 1;
    while (sprites && !skip)
    {
        packet = r_u32(0x8012C8A0);
        primitive = r_u32(sprites);
        if (end < packet + 64)
        {
            w_u32(0x8011649C, 1);
            break;
        }
        if (r_u32(primitive + 36) >= limit)
            w_u32(primitive + 36, limit - 1);
        if (r_u16(primitive + 12) < 32)
        {
            if (r_u8(view + 9) == 1)
            {
                selected = r_s16(0x80116462);
                depth = r_u16(primitive + 36);
                sub_800E87B4(primitive, 0x8013D560 + 20 * (uint32)selected, depth);
            }
            else
            {
                w_u8(packet + 3, 1);
                selected = r_s16(0x80116462);
                w_u32(packet + 4, 0xE1000200);
                depth = r_u32(primitive + 36);
                ordering = r_u32(0x8013D564 + 20 * (uint32)selected);
                sub_800C84B4(ordering + 4 * depth, packet);
                depth = r_u16(primitive + 36);
                selected = r_s16(0x80116462);
                w_u32(0x8012C8A0, packet + 8);
                sub_800E82B4(primitive, 0x8013D560 + 20 * (uint32)selected, depth);
            }
        }
        sprites = r_u32(sprites + 8);
    }
    if (!(r_u16(view + 6) & 2) && scene)
    {
        if (!r_u8(view + 9))
            sub_800CC214(r_u32(view + 156));
        if ((uint8)update)
            sub_800D0058(object, scene, r_s16(0x80116462));
        if (!r_u8(view + 9))
            sub_800CC47C();
        sub_800D3100(view, scene, r_s16(0x80116462));
        selected = r_u16(0x80116462);
        /* native call frames replace the original scratchpad stack switch */
        sub_800CDE88(object, scene, selected);
    }
    first = r_u32(0x801169F8);
    second = r_u16(view + 160);
    w_u16(view + 160, second + first);
    while (lines)
    {
        packet = r_u32(0x8012C8A0);
        primitive = r_u32(lines);
        if (end < packet + 32)
        {
            w_u32(0x8011649C, 1);
            break;
        }
        selected = r_s16(0x80116462);
        sub_800E8024(primitive, 0x8013D560 + 20 * (uint32)selected, 1);
        lines = r_u32(lines + 8);
    }
    packet = r_u32(0x8012C8A0);
    while (primitives && !skip)
    {
        primitive = r_u32(primitives);
        count = r_u8(primitive + 11);
        flags = r_u32(primitive + 12);
        kind = (flags >> 24) & 0xFD;
        words = count + 1;
        if (end < packet + 40)
        {
            w_u32(0x8011649C, 1);
            break;
        }
        if ((count != 2 || kind == 104) && (count != 3 || kind == 64) && (count != 6 || kind == 48) && (count != 4 || kind == 32 || kind == 80) && kind && count && !(kind & 128))
        {
            sub_800C6E48(packet, primitive + 8, words);
            if (r_u32(primitive + 4) >= limit)
                w_u32(primitive + 4, limit - 1);
            selected = r_s16(0x80116462);
            depth = r_u32(primitive + 4);
            ordering = r_u32(0x8013D564 + 20 * (uint32)selected);
            sub_800C84B4(ordering + 4 * depth, packet);
            packet += 4 * words;
            if ((flags & 0x06000000) == 0x02000000)
            {
                sint32 blend = 0, candidate;
                uint16 page;
                uint32 draw_packet;
                if (kind == 40)
                {
                    candidate = r_s32(primitive + 32);
                    if (candidate != 4)
                        blend = candidate;
                }
                else if (kind == 56)
                {
                    candidate = r_s32(primitive + 44);
                    if (candidate != 4)
                        blend = candidate;
                }
                page = GetTPage(2, blend, 0, 0);
                sub_800E7F94(packet, 0, 1, page);
                draw_packet = packet;
                packet += 8;
                selected = r_s16(0x80116462);
                depth = r_u32(primitive + 4);
                ordering = r_u32(0x8013D564 + 20 * (uint32)selected);
                sub_800C84B4(ordering + 4 * depth, draw_packet);
            }
        }
        else
        {
            first = r_u32(0x801164E4);
            second = r_u32(0x801164E8);
            w_u32(0x80116A28, first);
            w_u32(0x80116A2C, second);
        }
        primitives = r_u32(primitives + 8);
    }
    w_u32(0x8012C8A0, packet);
    return 0;
}

sint32 sub_80062BC0(sint32 identity)
{
    uint32 player, root, actor, body, state, flags, range, counter, result;
    uint32 position[4], reference[4], point[3], vertices, auxiliary, distance;
    sint32 selected, path_identity, level;
    FUNCTION_MARKER(0x80062BC0u, "SCUS_942.40");
    player = r_u32(0x80116AB0);
    root = r_u32(0x80115CCC);
    actor = r_u32(root + 76u * player + 52);
    body = r_u32(actor + 12);
    player = r_u32(0x80116AB0);
    position[0] = r_u32(body);
    position[1] = r_u32(body + 4);
    position[2] = r_u32(body + 8);
    position[3] = r_u32(body + 12);
    w_u32(0x8011E650, position[0]);
    w_u32(0x8011E654, position[1]);
    w_u32(0x8011E658, position[2]);
    w_u32(0x8011E65C, position[3]);
    if ((uint32)identity == player)
    {
        range = sub_800CDAB0();
        level = r_s16(0x80130C88);
        w_u32(0x80116B54, range);
        w_u32(0x801169D0, range);
        if (level == 3)
        {
            w_u32(0x801169D0, 2560);
            w_u32(0x80116B54, range + 960);
        }
        else if (level == 7 || level == 10)
        {
            w_u32(0x801169D0, 2560);
            w_u32(0x80116B54, range + 256);
        }
        sub_8005F090();
        if (r_s16(0x80130C88) != 9)
            sub_8005F834();
        selected = r_s16(0x8011679C);
        if (selected >= 0)
        {
            root = r_u32(0x80115CCC);
            actor = r_u32(root + 76u * (uint32)selected + 52);
            if (r_s16(r_u32(actor + 24) + 8) <= 0)
                w_u16(0x8011679C, 0xFFFF);
            else
            {
                state = r_u32(actor + 28);
                if (r_u8(state + 72) != 2 && !(r_u32(state + 32) & 0x10))
                    w_u16(0x8011679C, 0xFFFF);
            }
        }
        goto finish;
    }
    root = r_u32(0x80115CCC);
    actor = r_u32(root + 76u * (uint32)identity + 52);
    body = r_u32(actor + 12);
    state = r_u32(actor + 28);
    position[0] = r_u32(body);
    position[1] = r_u32(body + 4);
    position[2] = r_u32(body + 8);
    position[3] = r_u32(body + 12);
    w_u32(0x8011E660, position[0]);
    w_u32(0x8011E664, position[1]);
    w_u32(0x8011E668, position[2]);
    w_u32(0x8011E66C, position[3]);
    if (r_s16(r_u32(actor + 24) + 8) > 0)
    {
        path_identity = r_s16(actor + 2);
        /* sf-actor-update-required-path repair */
        if (!sf_path_record_native(path_identity, &auxiliary, &vertices))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 80062BC0: path lookup failed for %d\n", path_identity));
            abort();
        }
        point[0] = (uint32)(sint32)r_s16(vertices + 12u * r_u8(state + 67));
        point[1] = (uint32)(sint32)r_s16(vertices + 12u * r_u8(state + 67) + 2);
        point[2] = (uint32)(sint32)r_s16(vertices + 12u * r_u8(state + 67) + 4);
        sf_spatial_distance_native_guest(point, 0x8011E650, &distance);
        w_u16(state + 46, distance);
        sf_spatial_distance_guest_native(0x8011E660, 0x8011E650, &distance);
        w_u16(state + 44, distance);
        result = sub_8005A2B0(actor);
        flags = r_u32(state + 32);
        w_u32(state + 32, result ? flags | 0x100u : flags & 0xFFFFFEFFu);
        if (r_u8(0x80115FF0))
            w_u32(state + 32, r_u32(state + 32) & 0xFFFFFEFFu);
        sub_8005D5B0(actor);
    }
    else
    {
        sub_80058E58(actor);
        player = r_u32(0x80116AB0);
        root = r_u32(0x80115CCC);
        body = r_u32(r_u32(root + 76u * player + 52) + 12);
        reference[0] = r_u32(body + 268);
        reference[1] = r_u32(body + 272);
        reference[2] = r_u32(body + 276);
        reference[3] = r_u32(body + 280);
        body = r_u32(r_u32(actor + 8) + 12);
        point[0] = r_u32(body + 20);
        body = r_u32(r_u32(actor + 8) + 12);
        point[1] = r_u32(body + 24);
        body = r_u32(r_u32(actor + 8) + 12);
        point[2] = r_u32(body + 28);
        point[1] = 0u - point[1];
        sf_spatial_distance_native(point, reference, &distance);
        w_u16(state + 44, distance);
        result = (sint32)distance < 160;
        if (r_s16(r_u32(actor + 24) + 8))
            result = r_u32(r_u32(actor + 12) + 404) & 0x100000;
        if (result)
        {
            sub_80062918(r_s16(actor + 2));
            if (r_s32(r_u32(actor + 28) + 32) < 0)
            {
                sub_8006C328(r_u8(state + 82));
                state = r_u32(actor + 28);
                flags = r_u32(state + 32);
                w_u32(state + 32, flags & 0x7FFFFFFF);
            }
        }
    }
finish:
    sub_8003194C(identity);
    if ((uint32)identity != r_u32(0x80116AB0))
    {
        root = r_u32(0x80115CCC);
        actor = r_u32(root + 76u * (uint32)identity + 52);
        if ((r_u32(r_u32(actor + 28) + 32) & 0x8010) == 0x10)
            w_u16(r_u32(actor + 20) + 88, 200);
    }
    sub_80031D00(identity);
    result = r_u8(0x801169FC);
    if (result)
    {
        counter = r_u8(0x80116B90);
        result = counter - 1;
        if (counter)
            w_u8(0x80116B90, result);
    }
    return (sint32)result;
}

sint32 sub_8005D088(sint32 a1)
{
    uint32 actor = (uint32)a1, state, row, type, types, flags, control, result;
    uint32 counter, random, current, player, offset, multiplier;
    sint32 identity;
    FUNCTION_MARKER(0x8005D088u, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    state = r_u32(actor + 28u);
    if (identity != 666)
    {
        type = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
        types = r_u32(0x80116B98u);
        if (r_s16(types + 20u * type) == 92)
            return 92;
    }
    result = (uint32)sub_800CF9E8(r_u32(actor + 8u)) & 255u;
    if (!result)
        return 0;
    if (!(r_u32(r_u32(actor + 20u) + 4u) & 8u))
        return 13;
    if (r_s16(0x80130C88u) == 13 && r_u8(r_u32(actor + 28u) + 82u) >= 3u)
        return 0;
    counter = (r_u8(state + 74u) + 1u) & 255u;
    w_u8(state + 74u, (uint8)counter);
    if (counter < 21u)
        return 1;
    identity = r_s16(actor + 2u);
    if (identity != 666)
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        type = r_u32(row);
        types = r_u32(0x80116B98u);
        if (r_s16(types + 20u * type) == 101)
        {
            result = r_u32(state + 32u) & 0x100u;
            if (!result)
                return 0;
            result = r_u8(row + 36u);
            if (result)
                return (sint32)result;
            flags = r_u32(row + 36u) & 0x3000u;
            if (flags == 0x1000u || flags == 0x2000u)
                return 0x2000;
            control = r_u32(r_u32(0x80116B9Cu) + 20u);
            result = (uint32)r_s16(control);
            if ((sint32)result != identity)
                return (sint32)result;
            if (r_s16(control + 88u) < 51)
                return 1;
            return (sint32)sub_800588A8(a1);
        }
    }
    identity = r_s16(actor + 2u);
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    if (!r_u8(row + 36u))
    {
        flags = r_u32(row + 36u) & 0x3000u;
        if (flags != 0x1000u && flags != 0x2000u && r_u8(state + 71u) < 2u)
        {
            current = r_u32(actor + 28u);
            flags = r_u32(current + 32u);
            result = flags | 0x80000u;
            if (flags & 0x80000u)
                return (sint32)result;
            w_u32(current + 32u, result);
            return (sint32)sub_800588A8(a1);
        }
    }
    if (r_u8(state + 74u) < 61u)
        return 1;
    result = r_u32(r_u32(actor + 28u) + 32u) & 0x80000u;
    if (result)
        return (sint32)result;
    result = r_u32(state + 32u) & 0x400u;
    if (result)
        return (sint32)result;
    result = r_u8(state + 65u);
    if (result)
        return (sint32)result;
    random = (uint32)randPSX() & 7u;
    if (random < 4u)
    {
        if (r_u8(r_u32(actor + 16u) + 8u) == 2u)
            sub_80059108(a1);
        else
            sub_80058FC0(a1);
    }
    if (random < 6u)
    {
        if (r_s16(0x80130C88u) == 14)
        {
            control = r_u32(actor + 20u);
            player = r_u32(0x80116AB0u);
            if ((uint32)r_s16(control) != player && r_s16(control + 88u) <= 0 && !(r_u32(r_u32(r_u32(0x80116B9Cu) + 16u)) & 0x200000u))
            {
                w_u16(control, (uint16)player);
                w_u32(state + 32u, r_u32(state + 32u) | 0x100000u);
            }
        }
        result = sub_80056740(a1, 5);
        w_u8(state + 74u, 0);
        return (sint32)result;
    }
    identity = r_s16(actor + 2u);
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    current = r_u8(row + 36u);
    if (!current)
    {
        flags = r_u32(row + 36u) & 0x3000u;
        if (flags != 0x1000u && flags != 0x2000u)
        {
            result = 0x2000u;
            goto reset_counter;
        }
    }
    result = 1;
    if (!(r_u32(r_u32(actor + 20u) + 4u) & 8u) || r_u8(state + 75u) == 1u)
        goto reset_counter;
    result = r_u32(state + 32u) & 0x2001u;
    if (result != 0x2000u)
        goto reset_counter;
    identity = r_s16(actor + 2u);
    player = r_u32(0x80116AB0u);
    if ((uint32)identity == player)
        offset = r_u32(0x80115FB8u) << 5;
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        current = r_u8(row + 36u);
        offset = current << 5;
        if (!current)
        {
            flags = r_u32(row + 36u) & 0x3000u;
            offset = flags == 0x1000u ? 608u : flags == 0x2000u ? 640u : 0;
        }
    }
    multiplier = ((r_u32(0x8010C390u + offset) >> 8) & 7u) ? 3u : 1u;
    flags = r_u32(state + 32u);
    w_u8(state + 65u, (uint8)multiplier);
    w_u8(state + 76u, 0);
    result = flags | 0x10000000u;
    w_u32(state + 32u, result);
reset_counter:
    w_u8(state + 74u, 0);
    return (sint32)result;
}
