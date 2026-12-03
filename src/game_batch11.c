#include "game_draft.h"

static uint32 sf_marker_offset(uint32 coordinate, sint32 dx, sint32 dy)
{
    return ((coordinate + (uint32)dx) & 0xFFFFu) | ((((coordinate >> 16) + (uint32)dy) & 0xFFFFu) << 16);
}

sint32 sub_8003D100(void)
{
    MATRIX scale = {0}, rotation = {0};
    VECTOR position;
    uint32 camera, word, row, actor, player, actor_position, player_position;
    uint32 index, packet, member, flags, colour, old_colour, component, previous, channel;
    uint32 value, next, progress_bits;
    sint32 identity, kind, progress, weighted;
    FUNCTION_MARKER(0x8003D100u, "SCUS_942.40");
    /* native matrix padding is ignored by the reviewed consumers */
    scale.m[0][0] = (sint16)r_u16(0x80116678u);
    scale.m[1][2] = (sint16)r_u16(0x8011667Cu);
    word = r_u32(0x80115F68u);
    scale.m[2][0] = (sint16)word;
    scale.m[2][1] = (sint16)(word >> 16);
    scale.m[2][2] = r_s16(0x80115F6Cu);
    scale.t[0] = r_s32(0x80011CB8u);
    scale.t[1] = r_s32(0x80011CBCu);
    scale.t[2] = r_s32(0x80011CC0u);
    camera = r_u32(0x80115D84u);
    rotation.m[0][0] = r_s16(r_u32(r_u32(camera)));
    rotation.m[0][1] = (sint16)(uint16)(0u - r_u16(r_u32(r_u32(camera)) + 2u));
    rotation.m[0][2] = r_s16(r_u32(r_u32(camera)) + 4u);
    rotation.m[1][0] = (sint16)(uint16)(0u - r_u16(r_u32(r_u32(camera)) + 6u));
    rotation.m[1][1] = r_s16(r_u32(r_u32(camera)) + 8u);
    rotation.m[1][2] = (sint16)(uint16)(0u - r_u16(r_u32(r_u32(camera)) + 10u));
    rotation.m[2][0] = r_s16(r_u32(r_u32(camera)) + 12u);
    rotation.m[2][1] = (sint16)(uint16)(0u - r_u16(r_u32(r_u32(camera)) + 14u));
    rotation.m[2][2] = r_s16(r_u32(r_u32(camera)) + 16u);
    rotation.t[0] = r_s32(r_u32(r_u32(camera)) + 20u);
    rotation.t[1] = (sint32)(0u - r_u32(r_u32(r_u32(camera)) + 24u));
    rotation.t[2] = r_s32(r_u32(r_u32(camera)) + 28u);
    rotation.m[2][1] = 0;
    rotation.m[1][2] = 0;
    rotation.m[1][0] = 0;
    rotation.m[0][1] = 0;
    rotation.m[1][1] = 4096;
    MatrixNormal(&rotation, &rotation);
    TransposeMatrix(&rotation, &rotation);
    sf_interface_orientation_native(&rotation);
    MulMatrix0(&scale, &rotation, &rotation);
    for (index = 0u; index < 6u; ++index)
    {
        packet = 0x8011B904u + 36u * index;
        identity = r_s16(0x8011BA00u + 2u * index);
        if (identity == -1)
        {
            if (r_u32(packet) != 0u)
            {
                old_colour = r_u32(packet + 12u);
                if (old_colour == 0x28503028u)
                {
                    sub_800C7BF8(r_s32(0x80116998u), packet);
                    continue;
                }
                colour = 0x503028u;
                for (channel = 0u; channel < 3u; ++channel)
                {
                    component = (colour >> (8u * channel)) & 0xFFu;
                    previous = (old_colour >> (8u * channel)) & 0xFFu;
                    if (component < previous)
                    {
                        if ((sint32)component < (sint32)previous - 10)
                            component = previous - 10u;
                    }
                    else if (component > previous + 10u)
                        component = previous + 10u;
                    colour = (colour & ~(0xFFu << (8u * channel))) | (component << (8u * channel));
                }
                w_u32(packet + 12u, colour | 0x28000000u);
            }
            continue;
        }
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        actor = r_u32(row + 52u);
        kind = 666;
        if (identity != 666)
        {
            word = r_u32(row);
            kind = r_s16(r_u32(0x80116B98u) + 20u * word);
        }
        member = 1u;
        if ((kind == 53 && r_u8(0x80116976u) == 0u) || kind == 76 || kind == 92)
            member = 0u;
        else if (kind == 101)
        {
            identity = r_s16(actor + 2u);
            row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
            if (r_u8(row + 36u) == 0u)
            {
                flags = r_u32(row + 36u) & 0x3000u;
                if (flags != 0x1000u && flags != 0x2000u)
                    member = 0u;
            }
        }
        progress = -1;
        if (member != 0u)
        {
            progress_bits = r_u32(r_u32(actor + 20u) + 212u) & 0xFFFF3FFFu;
            progress = (sint32)progress_bits;
            if (progress_bits >= 4097u)
                progress = progress >= 4097 ? 4096 : 0;
            if (r_u8(r_u32(actor + 28u) + 82u) == 9u && progress < 2744)
                progress = 2744;
            identity = r_s16(r_u32(actor + 20u));
            if (identity != r_s32(0x80116AB0u))
                progress = 0;
        }
        player = r_u32(0x80116B9Cu);
        actor_position = r_u32(actor + 12u);
        player_position = r_u32(player + 12u);
        value = r_u32(actor_position);
        word = r_u32(player_position);
        position.vx = (sint32)(value - word);
        actor_position = r_u32(actor + 12u);
        player_position = r_u32(player + 12u);
        value = r_u32(actor_position + 4u);
        word = r_u32(player_position + 4u);
        position.vy = (sint32)(value - word);
        actor_position = r_u32(actor + 12u);
        player_position = r_u32(player + 12u);
        value = r_u32(actor_position + 8u);
        word = r_u32(player_position + 8u);
        position.vz = (sint32)(value - word);
        ApplyMatrixLV(&rotation, &position, &position);
        sf_marker_shape_native(index, &position);
        if (kind == 53 || kind == 101)
        {
            sub_8003BE84(index, -1);
            w_u32(0x8011BB2Cu + 4u * index, (uint32)progress);
        }
        else
            sub_8003BE84(index, progress);
        word = r_u32(0x8011668Cu);
        weighted = sub_800C6D4C((sint32)word, (sint32)(4096u - (uint32)progress));
        member = r_u32(packet);
        w_u32(0x8011668Cu, (uint32)weighted);
        if (member == 0u)
        {
            sub_800C7BB0(r_s32(0x80116998u), packet);
            value = r_u32(packet + 16u);
            w_u32(packet + 12u, 0x28FFFFFFu);
            next = r_u32(packet + 20u);
            w_u32(packet + 16u, sf_marker_offset(value, -2, -2));
            value = r_u32(packet + 24u);
            w_u32(packet + 20u, sf_marker_offset(next, 2, -2));
            w_u32(packet + 24u, sf_marker_offset(value, -2, 2));
            value = r_u32(packet + 28u);
            w_u32(packet + 28u, sf_marker_offset(value, 2, 2));
        }
    }
    if (r_u8(0x80116B7Cu) != 0u && r_s16(r_u32(r_u32(0x80116B9Cu) + 20u)) >= 0)
    {
        if (r_u32(0x8011B9DCu) == 0u)
            sub_800C7BB0(r_s32(0x80116998u), 0x8011B9DCu);
    }
    else if (r_u32(0x8011B9DCu) != 0u)
        sub_800C7BF8(r_s32(0x80116998u), 0x8011B9DCu);
    if (r_u32(0x80115F1Cu) != 0u)
    {
        if (r_u32(0x80130D28u) != 0u || r_u32(0x80130D2Cu) != 0u || r_u32(0x80130D30u) != 0u)
        {
            player = r_u32(0x80116B9Cu);
            player_position = r_u32(player + 12u);
            value = r_u32(0x80130D28u);
            word = r_u32(player_position);
            position.vx = (sint32)(value - word);
            player_position = r_u32(player + 12u);
            value = r_u32(0x80130D2Cu);
            word = r_u32(player_position + 4u);
            position.vy = (sint32)(value - word);
            player_position = r_u32(player + 12u);
            value = r_u32(0x80130D30u);
            word = r_u32(player_position + 8u);
            position.vz = (sint32)(value - word);
            ApplyMatrixLV(&rotation, &position, &position);
            sf_marker_indicator_native(&position);
        }
        else
            sf_marker_indicator_native(NULL);
    }
    return sub_8003BD80();
}

sint32 sub_80034C30(sint32 entity_index)
{
    FUNCTION_MARKER(0x80034C30, "SCUS_942.40");
    uint32 result = r_u32(0x80115CCC) + 76 * (uint32)entity_index;
    uint32 active = r_u8(0x8010BB3C);
    uint32 actor = r_u32(result + 52);
    uint32 pad, record, cursor, index, offset, count, delay, old;
    uint16 buttons, previous, timer;
    sint32 value, group;
    if (!active)
        return (sint32)result;
    result = r_u32(0x801169A4) < 4;
    if (result || !actor)
        return (sint32)result;
    sub_800D84E8(&pad, 0);
    if (r_u8(0x80116AF0))
    {
        result = r_u32(0x801169C4);
        if (!result)
            return 0;
        if (r_u32(0x80115EB4) == 0xFFFFFFFF)
        {
            w_u32(0x80115EB4, 0);
            sub_800EC904(1);
            sub_80016F90(2);
            sub_80016F90(0);
        }
        cursor = r_u32(0x80115EB4);
        record = r_u32(0x801169C4) + 6 * cursor;
        value = r_s16(record + 4);
        if (value == -1 || r_u16(pad + 4) || r_s16(r_u32(r_u32(0x80116B9C) + 24) + 6) < 6)
        {
            w_u32(0x80115EB4, 0xFFFFFFFF);
            w_u8(0x80116AF0, 0);
            w_u32(0x801169C4, 0);
            sub_8003B030();
            sub_80084698(0);
            return sub_80015CF0(0, 7, 0x80034C00);
        }
        w_u16(pad + 4, (uint16)value);
        w_u32(pad + 12, (uint32)r_s8(record));
        value = r_s8(record + 1);
        w_u32(0x80115EB4, cursor + 1);
        w_u32(pad + 16, (uint32)value);
        value = r_s8(record + 2);
        w_u8(pad + 2, 0);
        w_u32(pad + 20, (uint32)value);
    }
    group = r_s32(0x80115C78);
    buttons = r_u16(pad + 4);
    if (group == 3)
    {
        timer = r_u16(0x80115EDC);
        result = timer < 41;
        w_u16(0x80115EDC, (uint16)(timer + 1));
        /* preserve the authorized Cross timer bypass */
        if (!result || (buttons & PADRdown))
        {
            if ((buttons & 0x40) || (result = 2048, buttons == 2048))
            {
                w_u16(0x80115EDC, 0);
                return (sint32)sub_8001629C();
            }
        }
        return (sint32)result;
    }
    if (r_u8(0x80116944))
    {
        timer = r_u16(0x80115EDC);
        result = timer < 41;
        w_u16(0x80115EDC, (uint16)(timer + 1));
        if (!result || buttons < r_u16(0x8010BB4E) || ((buttons & PADRdown) && !(r_u16(0x8010BB4E) & PADRdown)))
        {
            previous = r_u16(0x8010BB4E);
            result = previous < buttons;
            if (previous != buttons)
            {
                if (previous < buttons && (buttons & 0x40))
                {
                    w_u16(0x80115EDC, 0);
                    return sub_80027D3C();
                }
                result = buttons < r_u16(0x8010BB4E);
                if (result)
                    w_u16(0x8010BB4E, buttons);
            }
        }
        return (sint32)result;
    }
    if (r_u32(0x8010BB40) == 5 && sub_8001C950() == 11 && !r_u8(0x80116944))
    {
        timer = r_u16(0x80115EDC);
        w_u16(0x80115EDC, (uint16)(timer + 1));
        if (timer >= 41 || ((buttons & PADRdown) && !(r_u16(0x8010BB4E) & PADRdown)))
        {
            if (buttons)
            {
                previous = r_u16(0x8010BB4E);
                if (buttons != previous)
                {
                    if (previous < buttons && (buttons & 0x40))
                    {
                        group = r_s16((uint32)sub_80020714() + 2);
                        sub_80015364(0x13, 4, group, group, 0, 0, 0, 0);
                        w_u16(0x80115EDC, 0);
                    }
                    else if (buttons < r_u16(0x8010BB4E))
                        w_u16(0x8010BB4E, buttons);
                }
            }
        }
    }
    sub_80038AB4(0x8010BB3C, pad);
    result = 5;
    if (r_u32(0x8010BB40) == 5)
        return (sint32)result;
    result = r_u8(0x8010BB4C);
    if (result)
        return (sint32)result;
    offset = 0;
    for (index = 0; index < 16; ++index, offset += 24)
    {
        record = r_u32(0x8010BB48) + offset;
        if (buttons & (1 << index))
        {
            if (r_u8(record + 8) && (r_u32(0x8010BB4C) & ((uint32)1 << (index + 16))))
            {
                delay = r_u32(record + 12);
                count = r_u32(record + 16);
                if (delay < count)
                    continue;
            }
            delay = r_u32(record + 12);
            count = delay ? r_u32(record + 16) : 0;
            if (delay && count < delay)
            {
                if (count != 666)
                    w_u32(record + 16, count + 1);
            }
            else if (!delay || count != 666)
            {
                old = r_u32(record);
                value = r_s16(record + 20);
                w_u32(record + 16, 666);
                if (value < 0)
                    value = -value;
                w_u16(record + 20, (uint16)(0 - (uint32)value));
                sub_80028F3C(r_s16(actor + 2), old);
            }
        }
        else if (r_u32(0x8010BB4C) & ((uint32)1 << (index + 16)))
        {
            delay = r_u32(record + 12);
            if (!delay || r_u32(record + 16) >= delay)
            {
                value = r_s16(record + 20);
                if (value)
                {
                    if (value < 0)
                        value = -value;
                    w_u16(record + 20, (uint16)value);
                    sub_800C8A9C(0x800346D0, (sint16)value, r_u32(0x8010BB48) + offset);
                }
                else
                {
                    group = r_s16(actor + 2);
                    old = r_u32(record + 4);
                    sub_80028F3C(group, old);
                }
            }
            w_u32(record + 16, 0);
        }
    }
    result = r_u32(0x8010BB40);
    if (result == 6)
    {
        sub_80039410(0x8010BB3C);
        result = r_u32(0x8010BB40);
    }
    if (result != 5)
    {
        if (((buttons & 0x800) && !(r_u32(0x8010BB4C) & 0x08000000) && !r_u32(0x80115E80)) || (r_u8(pad) == 255 && r_u32(0x80115C78) != 3))
        {
            if (!r_u8(0x80116AF0) && !r_u8(0x8010BB4D) && r_u32(0x80116A88) >= 11)
            {
                w_u16(0x8010BB4E, r_u16(0x8010BB4E) | 0x800);
                sub_80016020(7);
                goto publish_mode;
            }
        }
        w_u16(0x8010BB4E, buttons);
    }
publish_mode:
    result = r_u32(0x8010BB40);
    w_u32(0x8010BB44, result);
    return (sint32)result;
}

sint32 sub_800630C0(sint32 a1, sint32 range)
{
    uint32 actor = (uint32)a1, state, tracking, original_tracking, row, table;
    uint32 mode, offset, flags, value, result, random_value, descriptor, shift;
    uint32 target_actor, distance, model, body, amount, voice, control;
    sint32 identity, player, target, saved_target = -1, hit, level, slot, effect;
    FUNCTION_MARKER(0x800630C0u, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    player = r_s32(0x80116AB0u);
    state = r_u32(actor + 28u);
    if (identity == player)
        mode = r_u32(0x80115FB8u);
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        mode = r_u8(row + 36u);
        if (mode == 0u)
        {
            flags = r_u32(row + 36u) & 0x3000u;
            mode = flags == 0x1000u ? 19u : flags == 0x2000u ? 20u : 0u;
        }
    }
    tracking = r_u32(actor + 20u);
    if (r_s16(tracking + 88u) <= 0)
    {
        flags = r_u32(r_u32(actor + 28u) + 32u);
        if (!(flags & 0x10000000u))
        {
            value = r_u32(0x80116A88u);
            flags = r_u32(tracking + 164u);
            if (value - flags >= 40u)
                return 0;
        }
    }
    value = r_u8(state + 76u);
    if (value != 0u)
        return (sint32)value;
    offset = mode << 5;
    if (r_u8(0x80116B32u) || r_u8(0x80116944u))
    {
        target = r_s16(r_u32(actor + 20u));
        player = r_s32(0x80116AB0u);
        if (target == player)
            return (sint32)offset;
    }
    descriptor = r_u32(0x8010C398u + offset);
    value = r_u32(state + 36u);
    result = (uint32)sub_80016AE0((sint32)value, (descriptor >> 26) & 31u) & 255u;
    if (result == 0u)
        return 0;
    control = r_u32(actor + 16u);
    flags = r_u32(control);
    if (!(flags & 0x100u) && control != 0u)
    {
        sub_80028F3C(r_s16(actor + 2u), 43);
        w_u8(state + 76u, 10u);
        return 10;
    }
    original_tracking = r_u32(actor + 20u);
    value = r_u32(0x80116A88u);
    w_u32(state + 36u, value);
    sub_80057EF0(0, r_s16(actor + 2u), 0, 32000);
    if (!(r_u32(original_tracking + 4u) & 8u))
    {
        value = r_u32(actor + 24u);
        if (r_s16(value + 8u) > 0)
            sub_8005AD04(a1, 1);
    }
    value = (r_u8(state + 65u) - 1u) & 255u;
    w_u8(state + 65u, value);
    if (value == 0u)
    {
        random_value = (uint32)randPSX();
        identity = r_s16(actor + 2u);
        player = r_s32(0x80116AB0u);
        if (identity == player)
            offset = r_u32(0x80115FB8u) << 5;
        else
        {
            row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
            offset = (uint32)r_u8(row + 36u) << 5;
            if (offset == 0u)
            {
                flags = r_u32(row + 36u) & 0x3000u;
                offset = flags == 0x1000u ? 608u : flags == 0x2000u ? 640u : 0u;
            }
        }
        descriptor = r_u32(0x8010C398u + offset);
        flags = r_u32(state + 32u);
        level = r_s16(0x80130C88u);
        shift = r_u8(0x8010C8C4u + (uint32)level);
        w_u32(state + 32u, flags & 0xEFFFFFFFu);
        value = ((random_value & 31u) + 20u) >> (shift & 31u);
        w_u8(state + 76u, ((descriptor >> 26) & 31u) + value);
    }
    sub_80046584(a1);
    if (mode - 19u >= 2u)
        sub_80046550(r_s16(actor + 2u), (sint16)mode);
    if (r_u8(state + 78u))
    {
        target = r_s16(r_u32(actor + 20u));
        if (target >= 0)
        {
            row = r_u32(0x80115CCCu) + 76u * (uint32)target;
            target_actor = r_u32(row + 52u);
            body = r_u32(target_actor + 12u);
            sf_spatial_distance_guest_native(0x8011E660u, body, &distance);
            if ((sint32)distance >= 321)
            {
                saved_target = r_s16(r_u32(actor + 20u));
                w_u16(original_tracking, 0xFFFFu);
            }
        }
    }
    hit = sub_8003352C(a1, 0u);
    if (!(r_u32(state + 32u) & 0x04000000u) && r_u8(state + 82u) == 5u)
    {
        if (!(randPSX() & 1u))
        {
            voice = (randPSX() & 1u) ? 267u : 259u;
            sub_8006C620(voice, a1, 0);
        }
    }
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags | 0x04000000u);
    sub_80028F3C(r_s16(actor + 2u), 21);
    body = r_u32(actor + 12u);
    /* the original copies these words into an otherwise unused local */
    (void)r_u32(body);
    (void)r_u32(body + 4u);
    (void)r_u32(body + 8u);
    (void)r_u32(body + 12u);
    identity = r_s16(actor + 2u);
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    offset = (uint32)r_u8(row + 36u) << 5;
    if (offset == 0u)
    {
        flags = r_u32(row + 36u) & 0x3000u;
        offset = flags == 0x1000u ? 608u : flags == 0x2000u ? 640u : 0u;
    }
    model = r_u32(actor + 8u);
    descriptor = r_u32(0x8010C3A0u + offset);
    sub_800CCC8C((sint32)model, 2, (sint32)descriptor);
    result = (uint32)sub_8006D388();
    if (saved_target >= 0)
    {
        w_u16(original_tracking, saved_target);
        return (sint32)result;
    }
    if (hit != 0)
    {
        target = r_s16(r_u32(actor + 20u));
        table = r_u32(0x80115CCCu);
        target_actor = r_u32(table + 76u * (uint32)target + 52u);
        if (range >= 1921)
            range = 1920;
        identity = r_s16(actor + 2u);
        player = r_s32(0x80116AB0u);
        if (identity == player)
            offset = r_u32(0x80115FB8u) << 5;
        else
        {
            row = table + 76u * (uint32)identity;
            offset = (uint32)r_u8(row + 36u) << 5;
            if (offset == 0u)
            {
                flags = r_u32(row + 36u) & 0x3000u;
                offset = flags == 0x1000u ? 608u : flags == 0x2000u ? 640u : 0u;
            }
        }
        if (range < 961)
            amount = r_u32(0x8010C398u + offset) >> 6;
        else
            amount = r_u16(0x8010C39Au + offset);
        identity = r_s16(actor + 2u);
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        value = r_u8(row + 36u);
        amount &= 0x3FFu;
        if (value == 0u)
        {
            flags = r_u32(row + 36u) & 0x3000u;
            value = flags == 0x1000u ? 19u : flags == 0x2000u ? 20u : 0u;
        }
        effect = (sint16)sub_80046A3C((sint32)value);
        identity = r_s16(actor + 2u);
        target = r_s16(target_actor + 2u);
        sub_80069CB0(identity, identity, target, (sint16)amount, (uint16)effect);
        slot = r_s8(state + 77u);
        value = r_u32(0x80116A88u);
        w_u32(0x8011E638u + 4u * (uint32)slot, value + 60u);
        if (r_u8(state + 82u) == 1u && r_s16(0x80130C88u) != 9)
            return 9;
        return sub_80056740(a1, 2);
    }
    if (r_u8(r_u32(actor + 28u) + 82u) >= 3u)
        return sub_80056740(a1, 2);
    flags = r_u32(state + 80u) & 0xFF00FFu;
    if (flags != 0x20000u)
        return 0x20000;
    target = r_s16(r_u32(actor + 20u));
    player = r_s32(0x80116AB0u);
    if (target != player)
        sub_80056740(a1, 4);
    else
    {
        control = r_u32(0x80116B9Cu);
        control = r_u32(control + 16u);
        result = r_u32(control) & 2u;
        if (result == 0u)
            return 0;
        value = r_u16(actor + 2u);
        sub_8006C620((value & 3u) + 330u, a1, 0);
    }
    w_u8(state + 80u, 255u);
    return 255;
}

uint32 sub_80029048(uint32 actor, uint32 data, uint32 state, sint32 parameter)
{
    FUNCTION_MARKER(0x80029048u, "SCUS_942.40");
    uint32 controller = r_u32(actor + 16u);
    uint32 actions = r_u32(controller + 20u);
    uint32 state_data = r_u32(controller + 12u);
    uint8 state_kind = r_u8(state);
    uint8 state_selector = r_u8(state + 1u);
    uint8 selector = r_u8(state + 1u);
    uint32 property = sub_800282C4(data, selector, parameter);
    uint32 slots = state_data + 8u;
    uint32 mode = r_u8(property + 13u);
    sint32 upper = 255;
    uint16 lower = 255u;
    sint32 channel = 0;
    sint32 play_flags = 0;
    uint32 restoring = 0u;
    uint32 changed = 0u;
    uint32 result;
    if (mode)
    {
        controller = r_u32(actor + 16u);
        w_u8(controller + 8u, mode);
        controller = r_u32(actor + 16u);
        mode = r_u8(property + 14u);
        w_u8(controller + 9u, mode);
    }
    result = 255u;
    if ((r_u32(property + 4u) & 0xFFFF0000u) == 0xFFFF0000u && r_u8(property + 8u) == 255u)
    {
        uint32 event = r_u8(property + 15u);
        if (event)
        {
            sint32 identity = r_s16(actor + 2u);
            sub_80028F3C(identity, (sint32)event);
        }
        result = r_u32(property + 16u);
        if (!result)
        {
            result = r_u8(property + 20u);
            if (!result)
                return result;
        }
        {
            sint32 count = r_s16(state_data + 108u);
            uint32 entry = slots + 20u * (uint32)count;
            sint32 identity = r_s16(actor + 2u);
            w_u32(entry + 104u, (uint32)identity);
            w_u8(entry + 112u, state_kind);
            w_u32(entry + 116u, (uint32)parameter);
            w_u32(entry + 120u, data);
            w_u8(entry + 113u, state_selector);
            result = r_u16(state_data + 108u) + 1u;
            w_u16(state_data + 108u, result);
        }
        return result;
    }
    if (!actions)
        return result;
    result = (uint8)sf_action_condition_native(actor, data, state_selector, parameter);
    if (!result)
        return result;
    {
        uint32 model = r_u32(actor + 8u);
        if (!r_u32(model))
        {
            sint32 identity = r_s16(actor + 2u);
            result = r_u32(0x80116AB0u);
            if ((uint32)identity != result)
                return result;
        }
    }
    do
    {
        uint32 mask = 0u;
        uint32 selected;
        uint32 queue_index;
        sint32 animation;
        uint32 record;
        if (channel == 0)
        {
            queue_index = 0u;
            selected = r_u8(property + 8u);
            play_flags = r_s8(property + 11u);
        }
        else if (channel == 0x4000)
        {
            if ((sint16)upper == 255 || (sint16)upper == -666)
            {
                selected = r_u8(property + 7u);
                play_flags = r_s8(property + 10u);
            }
            else
            {
                selected = (uint32)upper;
                restoring = 1u;
            }
            queue_index = 1u;
        }
        else
        {
            if ((sint16)lower == 255 || (sint16)lower == -666)
            {
                selected = r_u8(property + 6u);
                play_flags = r_s8(property + 9u);
            }
            else
            {
                selected = lower;
                restoring = 1u;
            }
            queue_index = 0u;
        }
        if (channel == 0 || channel == 0x8000)
        {
            uint32 blocked;
            controller = r_u32(actor + 16u);
            blocked = r_u8(property + 4u);
            if (r_u32(controller + 4u) & blocked)
                selected = 255u;
        }
        else if (channel == 0x4000)
        {
            uint32 blocked;
            controller = r_u32(actor + 16u);
            blocked = r_u8(property + 5u);
            if (r_u32(controller + 4u) & blocked)
                selected = 255u;
        }
        animation = (sint16)selected;
        if (animation == 255)
            goto next_channel;
        record = (uint32)sub_800CB720(r_u32(actor + 8u), channel);
        if (record && r_s16(record + 4u) == animation && play_flags != -2 && (sint16)lower == 255 && (sint16)upper == 255 && play_flags != -3)
            goto next_channel;
        if (play_flags == -3)
            play_flags = 0;
        if (record)
        {
            uint32 model;
            sint32 previous;
            if (restoring)
                play_flags = r_s32(record + 44u);
            model = r_u32(actor + 8u);
            previous = r_s16(record + 4u);
            sub_800CB994(model, previous);
        }
        if (play_flags == -2)
            goto next_channel;
        {
            uint32 model = r_u32(actor + 8u);
            changed = 1u;
            sub_800CB7B0(model, animation, (uint32)play_flags, (uint32)channel, 20);
        }
        if (channel == 0x8000 && (sint16)lower == 255)
        {
            if (r_u8(property + 7u) == 255u)
            {
                uint32 previous = (uint32)sub_800CB720(r_u32(actor + 8u), 0x4000);
                if (previous)
                    upper = r_u16(previous + 4u);
            }
            else
                upper = -666;
        }
        else if (channel == 0x4000 && (sint16)upper == 255)
        {
            if (r_u8(property + 6u) == 255u)
            {
                uint32 previous = (uint32)sub_800CB720(r_u32(actor + 8u), 0x8000);
                if (previous)
                    lower = r_u16(previous + 4u);
            }
            else
                lower = (uint16)-666;
        }
        {
            uint32 action = actions + ((uint32)animation << 5);
            if (r_u8(action))
            {
                uint32 event;
                sub_80028720((sint32)actor, -1, animation);
                if (r_u32(action + 24u))
                {
                    uint32 chosen = r_u32(slots);
                    if (chosen == 0xFFFFFFFFu)
                    {
                        uint32 index;
                        for (index = 0u; index < 3u; ++index)
                        {
                            if (!r_u32(slots + 16u + (index << 2)))
                            {
                                w_u32(slots, index);
                                break;
                            }
                        }
                    }
                    chosen = r_u32(slots);
                    w_u32(slots + (chosen << 2) + 16u, 1u);
                    chosen = r_u32(slots);
                    w_u32(slots + (chosen << 2) + 4u, (uint32)animation);
                    mask |= r_u32(actions + ((uint32)animation << 5) + 24u);
                }
                event = r_u32(actions + ((uint32)animation << 5) + 28u);
                if (event)
                    mask |= 0x4000000u | r_u8(event);
            }
        }
        mask |= 0x80000000u;
        if (!restoring)
        {
            sint32 identity = r_s16(actor + 2u);
            uint32 entry = slots + 20u * queue_index;
            w_u32(entry + 64u, (uint32)animation);
            w_u32(entry + 60u, (uint32)identity);
            w_u32(entry + 76u, data);
            w_u8(entry + 68u, state_kind);
            w_u32(entry + 72u, (uint32)parameter);
            w_u8(entry + 69u, state_selector);
        }
        record = (uint32)sub_800CB720(r_u32(actor + 8u), channel);
        w_u32(record + 28u, 0x80027E50u);
        w_u32(record + 32u, mask);
        w_u32(record + 36u, slots + 20u * queue_index + 60u);
    next_channel:
        if (restoring || (channel == 0x8000 && (sint16)lower == -666) || (channel == 0x4000 && (sint16)upper == -666))
            channel = -1;
        else if (channel == 0)
            channel = 0x4000;
        else if (channel == 0x4000 || (sint16)lower != 255)
            channel = 0x8000;
        else if ((sint16)upper != 255)
            channel = 0x4000;
        else
            channel = -1;
    } while (channel != -1);
    result = changed;
    if (changed)
    {
        uint32 model = r_u32(actor + 8u);
        result = r_u8(model + 8u) & 0x10u;
        if (result)
        {
            sub_800D0DA8(model);
            model = r_u32(actor + 8u);
            sub_800C777C(r_u32(model + 12u));
            model = r_u32(actor + 8u);
            result = r_u8(model + 8u) | 4u;
            w_u8(model + 8u, result);
            model = r_u32(actor + 8u);
            result = r_u8(model + 8u) & 0xEFu;
            w_u8(model + 8u, result);
        }
    }
    return result;
}

static sint32 sf_text_layout_values(uint32 region, uint32 text, const char *native_text, uint32 lifetime, uint32 supplied_packets, uint32 x_address, uint32 y_address, uint16 *native_x, uint16 *native_y)
{
    uint32 word_start = 0;
    uint32 lines = 1;
    uint32 checksum = 0;
    sint32 initial_x = (native_x ? (sint16)*native_x : r_s16(x_address));
    uint32 first_slot;
    uint32 record;
    uint32 start;
    uint32 wrapped = 0;
    uint32 requested;
    uint32 frame;
    uint32 expiry;
    uint32 packet;
    uint32 count = 0;
    uint32 character;
    uint32 flags;

    if (region)
    {
        if (!r_s16(region + 12))
            return 0xFFFF;
        if (!r_s16(region + 14))
            return 0xFFFF;
    }
    if (supplied_packets && r_u32(supplied_packets + 40))
        return 0xFFFF;
    first_slot = r_u16(0x801160D4);
    record = 0x80120A98 + 28 * first_slot;
    while (r_u8(record + 20) & 1)
    {
        uint32 next = r_u16(0x801160D4) + 1;
        w_u16(0x801160D4, next);
        if ((uint16)next >= 40)
            w_u16(0x801160D4, 0);
        next = r_u16(0x801160D4);
        if (next == first_slot)
            return 0xFFFF;
        record = 0x80120A98 + 28 * next;
    }
    requested = native_text ? sf_text_packet_count_native(native_text + text) : sub_80085024(text);
    start = r_u32(0x801160D0);
    w_u32(record, supplied_packets);
    if (!supplied_packets)
    {
        uint32 original_start = start;
        uint32 early_wrap = (sint32)start < (sint32)requested;
        do
        {
            uint32 remaining;
            uint32 offset;
            if ((sint32)(requested + start) >= 120)
            {
                uint32 already_wrapped = wrapped;
                wrapped = 1;
                if (already_wrapped)
                    return 0xFFFF;
                start = 0;
            }
            remaining = requested - 1;
            w_u32(record, 0x8011F5F8 + 44 * start);
            offset = 44 * remaining;
            while ((sint32)remaining >= 0)
            {
                uint32 base = r_u32(record);
                if (r_u32(base + offset + 40))
                {
                    uint32 next = start + remaining + 1;
                    if ((sint32)start < (sint32)original_start && (sint32)next >= (sint32)original_start)
                        return 0xFFFF;
                    start = next;
                    if ((sint32)(next + requested) >= 120 && early_wrap)
                        return 0xFFFF;
                    w_u32(record, 0);
                    break;
                }
                --remaining;
                offset -= 44;
            }
        } while (!r_u32(record));
    }
    w_u32(0x801160D0, start);
    if (region)
    {
        flags = r_u32(region);
        w_u32(region, flags | 3);
    }
    flags = r_u32(0x80116828);
    frame = r_u32(0x801169A4);
    w_u32(record + 4, frame + (flags != frame));
    flags = (native_x ? *native_x : r_u16(x_address));
    expiry = frame + lifetime;
    w_u32(record + 8, expiry);
    w_u16(record + 14, flags);
    if (expiry < frame)
        w_u32(record + 8, 0xFFFFFFFF);
    character = (native_text ? (uint8)native_text[text] : r_u8(text));
    packet = r_u32(record);
    while (character)
    {
        checksum += character;
        if (character == 10)
        {
            sint32 y;
            uint32 step = 8;
            {
                if (native_x)
                    *native_x = (uint16)(initial_x);
                else
                    w_u16(x_address, initial_x);
            }
            y = (native_y ? (sint16)*native_y : r_s16(y_address));
            if (region && (r_u32(region) & 0x10))
                step = 6;
            word_start = 0;
            ++lines;
            {
                if (native_y)
                    *native_y = (uint16)((uint32)y + step);
                else
                    w_u16(y_address, (uint32)y + step);
            }
        }
        else if (character == 9)
        {
            sint32 x = (native_x ? (sint16)*native_x : r_s16(x_address));
            sint32 origin = region ? r_s16(region + 8) : r_s16(supplied_packets + 4);
            sint32 stop = (x - origin) / 25 + 1;
            {
                if (native_x)
                    *native_x = (uint16)(origin + 25 * stop);
                else
                    w_u16(x_address, origin + 25 * stop);
            }
            word_start = 0;
        }
        else if (character == 32)
        {
            uint32 x = (native_x ? *native_x : r_u16(x_address));
            word_start = 0;
            {
                if (native_x)
                    *native_x = (uint16)(x + 4);
                else
                    w_u16(x_address, x + 4);
            }
        }
        else if (character != 13)
        {
            if (region)
            {
                sint32 top = r_s16(region + 10);
                sint32 height = r_s16(region + 14);
                sint32 y = (native_y ? (sint16)*native_y : r_s16(y_address));
                sint32 left;
                sint32 width;
                sint32 x;
                if (top + height < y)
                {
                    w_u16(record + 12, count);
                    sub_80087660(record);
                    return 0xFFFF;
                }
                left = r_s16(region + 8);
                width = r_s16(region + 12);
                x = (native_x ? (sint16)*native_x : r_s16(x_address));
                if (x >= left + width)
                {
                    sint32 y;
                    uint32 step = 8;
                    if (word_start)
                    {
                        sint32 delta = r_s16(word_start + 4) - initial_x;
                        uint32 cursor = word_start;
                        while (cursor != packet)
                        {
                            uint32 old_x = r_u16(cursor + 4);
                            sint32 old_y = r_s16(cursor + 6);
                            uint32 advance = 8;
                            w_u16(cursor + 4, old_x - (uint32)delta);
                            if (region && (r_u32(region) & 0x10))
                                advance = 6;
                            w_u16(cursor + 6, (uint32)old_y + advance);
                            cursor += 44;
                        }
                        x = (native_x ? *native_x : r_u16(x_address));
                        word_start = 0;
                        {
                            if (native_x)
                                *native_x = (uint16)((uint32)x - (uint32)delta);
                            else
                                w_u16(x_address, (uint32)x - (uint32)delta);
                        }
                    }
                    else
                    {
                        if (native_x)
                            *native_x = (uint16)(initial_x);
                        else
                            w_u16(x_address, initial_x);
                    }
                    y = (native_y ? (sint16)*native_y : r_s16(y_address));
                    if (region && (r_u32(region) & 0x10))
                        step = 6;
                    ++lines;
                    --text;
                    {
                        if (native_y)
                            *native_y = (uint16)((uint32)y + step);
                        else
                            w_u16(y_address, (uint32)y + step);
                    }
                    goto next_character;
                }
            }
            if (!word_start)
                word_start = packet;
            flags = (native_x ? *native_x : r_u16(x_address));
            w_u16(packet + 4, flags);
            flags = r_u32(packet + 40);
            {
                uint32 y = (native_y ? *native_y : r_u16(y_address));
                w_u8(packet + 22, 0);
                w_u8(packet + 21, 0);
                w_u8(packet + 20, 0);
                w_u16(packet + 12, 13);
                w_u16(packet + 6, y);
            }
            if (!flags)
            {
                uint32 ordering = r_u32(0x80116964);
                uint32 node = sub_800DE5E0(ordering + 144, packet);
                w_u32(packet + 40, node);
            }
            character = (native_text ? (uint8)native_text[text] : r_u8(text));
            if (character == 37)
            {
                uint32 advance;
                uint32 x;
                ++text;
                advance = native_text ? sf_text_icon_native(native_text + text, packet) : sub_8008798C(text, packet);
                x = (native_x ? *native_x : r_u16(x_address));
                {
                    if (native_x)
                        *native_x = (uint16)(x + advance);
                    else
                        w_u16(x_address, x + advance);
                }
                character = (native_text ? (uint8)native_text[text] : r_u8(text));
                if (character == 114 || character == 108 || character == 115)
                    ++text;
            }
            else
            {
                sint8 small = 0;
                uint32 advance;
                uint32 x;
                if (region)
                    small = (r_u32(region) & 0x10) != 0;
                advance = (uint8)sub_800876F0(character, packet, small);
                x = (native_x ? *native_x : r_u16(x_address));
                {
                    if (native_x)
                        *native_x = (uint16)(x + advance);
                    else
                        w_u16(x_address, x + advance);
                }
            }
            packet += 44;
            ++count;
        }
    next_character:
        ++text;
        character = (native_text ? (uint8)native_text[text] : r_u8(text));
    }
    w_u16(record + 12, count);
    flags = r_u16(record + 12);
    checksum &= 0xFF;
    w_u8(record + 19, lines);
    w_u8(record + 21, checksum);
    if (flags)
    {
        uint32 base = r_u32(record);
        sint32 last_y = r_s16(base + 44 * count - 38);
        sint32 first_y = r_s16(base + 6);
        sint32 rows = last_y - first_y;
        if (region && (r_u32(region) & 0x10))
            rows /= 6;
        else
            rows /= 8;
        flags = rows >= 15 ? 0xFFFF : ((uint32)rows + 1) << 12;
    }
    else
        flags = 0x1000;
    w_u16(record + 22, flags);
    flags = r_u8(region + 4);
    w_u8(record + 16, flags);
    flags = r_u8(region + 5);
    w_u8(record + 17, flags);
    flags = r_u8(region + 6);
    w_u8(record + 18, flags);
    if (region && (r_u32(region) & 0x10))
    {
        flags = r_u8(record + 20);
        w_u8(record + 20, flags | 0x80);
    }
    if (!supplied_packets)
    {
        start = r_u32(0x801160D0);
        w_u32(0x801160D0, start + count);
    }
    flags = r_u8(record + 20);
    w_u8(record + 20, flags | 1);
    flags = r_u16(0x801160D4);
    return (flags | (checksum << 8)) & 0xFFFF;
}

sint32 sub_8008507C(uint32 region, uint32 text, uint32 lifetime, uint32 supplied_packets, uint32 x_address, uint32 y_address)
{
    FUNCTION_MARKER(0x8008507C, "SCUS_942.40");
    return sf_text_layout_values(region, text, NULL, lifetime, supplied_packets, x_address, y_address, NULL, NULL);
}

sint32 sf_text_layout_native(uint32 region, uint32 text, uint32 lifetime, uint32 supplied_packets, uint16 *x, uint16 *y)
{
    if (!x || !y)
        abort();
    return sf_text_layout_values(region, text, NULL, lifetime, supplied_packets, 0, 0, x, y);
}

sint32 sf_text_layout_string_native(uint32 region, const char *text, uint32 lifetime, uint32 supplied_packets, uint16 *x, uint16 *y)
{
    if (!text || !x || !y)
        abort();
    return sf_text_layout_values(region, 0, text, lifetime, supplied_packets, 0, 0, x, y);
}

sint32 sub_8003DB64(void)
{
    uint32 player, data, text = 0u, colour, word, flag, weight, left, right;
    uint16 handle;
    uint8 red, green, blue;
    sint32 first = 0, second = 0, current, outer, step, maximum;
    sint32 target, end, base, product;
    FUNCTION_MARKER(0x8003DB64u, "SCUS_942.40");
    if (r_u8(0x80011BA8u + r_u32(0x80115F3Cu)) == 0u)
    {
        player = r_u32(0x80116B9Cu);
        if (player != 0u)
        {
            data = r_u32(player + 24u);
            first = (sint16)r_u16(data + 6u);
            second = (sint16)r_u16(data + 8u);
            first /= 12;
            second /= 3;
            if (first == 0)
            {
                weight = (uint32)((rcos((sint32)(r_u32(0x801169A4u) << 8)) + 4096) >> 5);
                colour = (weight * 255u) >> 8;
                text = r_u32(0x8011625Cu);
                w_u32(0x8011B4D0u, colour | 0x28000000u);
            }
            else
            {
                word = r_u32(0x80011B6Cu);
                w_u32(0x8011B4D0u, word | 0x28000000u);
                flag = r_u8(0x8011B4D3u);
                text = r_u32(0x80116268u);
                w_u8(0x8011B4D3u, flag | 2u);
            }
        }
    }
    end = r_s16(0x8011B4B4u);
    base = r_s16(0x8011B4B0u);
    outer = r_s16(0x8011B4D8u) - base;
    current = end - base;
    if (text != 0u)
    {
        handle = r_u16(0x80115F10u);
        if (handle == 0xFFFFu)
        {
            handle = (uint16)sub_80085E04(text, (sint32)0x8011B530u, -172, -102);
            w_u16(0x80115F10u, handle);
            if (handle != 0xFFFFu)
            {
                red = r_u8(0x80115F40u);
                green = r_u8(0x80115F41u);
                blue = r_u8(0x80115F42u);
                sub_80086E44(handle, red, green, blue);
            }
        }
        else if (current > 0 && first == 0)
        {
            handle = (uint16)sub_80086EA0(handle, text);
            w_u16(0x80115F10u, handle);
        }
        else if (current == 0 && first > 0)
        {
            handle = r_u16(0x80115F10u);
            handle = (uint16)sub_80086EA0(handle, text);
            w_u16(0x80115F10u, handle);
        }
    }
    else
    {
        handle = r_u16(0x80115F10u);
        if (handle != 0xFFFFu)
        {
            sub_80086018(handle);
            w_u16(0x80115F10u, 0xFFFFu);
        }
    }
    sub_8003D99C(0, r_u8(0x80011BA8u + r_u32(0x80115F3Cu)) == 0u);
    if (first != current)
    {
        step = current - 5;
        if (first >= step)
            step = first;
        if (current + 5 < step)
            step = current + 5;
        left = r_u16(0x8011B4B0u);
        right = r_u16(0x8011B4B8u);
        w_u16(0x8011B4D4u, (uint16)(left + (uint32)step));
        w_u16(0x8011B4B4u, (uint16)(left + (uint32)step));
        w_u16(0x8011B4DCu, (uint16)(right + (uint32)step));
        w_u16(0x8011B4BCu, (uint16)(right + (uint32)step));
        maximum = second >= step ? second : step;
    }
    else
        maximum = second >= first ? second : first;
    if (maximum != outer)
    {
        step = outer - 5;
        if (maximum >= step)
            step = maximum;
        if (outer + 5 < step)
            step = outer + 5;
        left = r_u16(0x8011B4B0u);
        right = r_u16(0x8011B4B8u);
        w_u16(0x8011B4D8u, (uint16)(left + (uint32)step));
        w_u16(0x8011B4E0u, (uint16)(right + (uint32)step));
    }
    target = -1;
    if (r_u8(0x80011BA8u + r_u32(0x80115F3Cu)) == 0u)
    {
        player = r_u32(0x80116B9Cu);
        if (player != 0u)
        {
            data = r_u32(player + 20u);
            if (r_s16(data) >= 0 && r_u8(0x80116B7Cu) != 0u)
            {
                target = r_s16(data + 88u);
                if (target >= 101)
                    target = 100;
                target /= 2;
            }
        }
    }
    word = r_u32(0x80011B70u);
    end = r_s16(0x8011B4FCu);
    handle = r_u16(0x80115F12u);
    w_u32(0x8011B4F4u, word | 0x28000000u);
    flag = r_u8(0x8011B4F7u);
    base = r_s16(0x8011B4F8u);
    w_u8(0x8011B4F7u, flag | 2u);
    current = end - base;
    if (handle == 0xFFFFu)
    {
        if (target >= 0)
        {
            text = r_u32(0x80116274u);
            handle = (uint16)sub_80085E04(text, (sint32)0x8011B638u, -172, -72);
            w_u16(0x80115F12u, handle);
            if (handle != 0xFFFFu)
            {
                red = r_u8(0x80115F40u);
                green = r_u8(0x80115F41u);
                blue = r_u8(0x80115F42u);
                sub_80086E44(handle, red, green, blue);
            }
        }
    }
    else if (target < 0)
    {
        sub_80086018(handle);
        w_u16(0x80115F12u, 0xFFFFu);
    }
    sub_8003D99C(1, target != -1);
    if (target < 0)
        target = 0;
    if (target != current)
    {
        step = current - 5;
        if (target >= step)
            step = target;
        if (current + 5 < step)
            step = current + 5;
        left = r_u16(0x8011B4F8u);
        right = r_u16(0x8011B500u);
        w_u16(0x8011B4FCu, (uint16)(left + (uint32)step));
        w_u16(0x8011B504u, (uint16)(right + (uint32)step));
    }
    target = 0;
    if (r_u8(0x80011BA8u + r_u32(0x80115F3Cu)) == 0u)
    {
        product = (sint32)(50u * r_u32(0x8011668Cu));
        if (product < 0)
            target = ((sint32)(0u - (uint32)product) >> 12) + 50;
        else
            target = 50 - (product >> 12);
        if (target < 3)
            target = 0;
        else if (target >= 51)
            target = 50;
    }
    if (target >= 49)
    {
        weight = (uint32)((rcos((sint32)(r_u32(0x801169A4u) << 8)) + 4096) >> 5);
        colour = ((256u - weight) * 255u) >> 8;
        w_u32(0x8011B518u, colour | 0x28000000u);
    }
    else
    {
        word = r_u32(0x80011B74u);
        w_u32(0x8011B518u, word | 0x28000000u);
        flag = r_u8(0x8011B51Bu);
        w_u8(0x8011B51Bu, flag | 2u);
    }
    end = r_s16(0x8011B520u);
    base = r_s16(0x8011B51Cu);
    handle = r_u16(0x80115F14u);
    current = end - base;
    if (handle == 0xFFFFu)
    {
        if (target > 0)
        {
            text = r_u32(0x80116280u);
            handle = (uint16)sub_80085E04(text, (sint32)0x8011B740u, -172, -87);
            w_u16(0x80115F14u, handle);
            if (handle != 0xFFFFu)
            {
                red = r_u8(0x80115F40u);
                green = r_u8(0x80115F41u);
                blue = r_u8(0x80115F42u);
                sub_80086E44(handle, red, green, blue);
            }
        }
    }
    else if (target == 0)
    {
        sub_80086018(handle);
        w_u16(0x80115F14u, 0xFFFFu);
    }
    sub_8003D99C(2, target);
    if (target != current)
    {
        step = current - 5;
        if (target >= step)
            step = target;
        if (current + 5 < step)
            step = current + 5;
        left = r_u16(0x8011B51Cu);
        right = r_u16(0x8011B524u);
        w_u16(0x8011B520u, (uint16)(left + (uint32)step));
        w_u16(0x8011B528u, (uint16)(right + (uint32)step));
    }
    w_u32(0x8011668Cu, 4096u);
    return 4096;
}
