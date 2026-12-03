#include "game_draft.h"
#include "batch.h"
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_80024190(uint8 enabled);


/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800258B4u 0x800258b4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800258B4(sint16 identity, sint32 mode)
{
    uint32 table, actor, player, control, row, state, offset, category, flags;
    sint16 actor_identity;
    FUNCTION_MARKER(0x800258B4, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)identity + 52);
    player = r_u32(0x80116AB0);
    actor_identity = r_s16(actor + 2);
    if ((uint32)actor_identity == player)
        state = r_u32(0x80115FB8);
    else
        state = r_u8(table + 76 * (uint32)actor_identity + 36);
    if (state == 14 && (uint32)identity == r_u32(0x80116AB0))
    {
        if (r_s16(0x80116AE6))
            sub_80046A74(actor, 0);
    }
    if (mode == 37)
    {
        if ((uint32)identity == r_u32(0x80116AB0))
        {
            sub_800405F4(0, 0);
            if (r_u32(0x8012F9B8))
                sub_80024190(0);
        }
        sub_80045C04(actor);
        actor_identity = r_s16(actor + 2);
        table = r_u32(0x80115CCC);
        row = table + 76 * (uint32)actor_identity;
        state = r_u8(row + 36);
        offset = state << 5;
        if (!state)
        {
            flags = r_u32(row + 36) & 0x3000;
            if (flags == 0x1000)
                offset = 0x260;
            else
                offset = flags == 0x2000 ? 0x280 : 0;
        }
        category = (r_u32(0x8010C390 + offset) >> 3) & 7;
        switch (category)
        {
            case 0:
                return sub_80028F3C(identity, 38);
            case 1:
                actor_identity = r_s16(actor + 2);
                table = r_u32(0x80115CCC);
                state = r_u8(table + 76 * (uint32)actor_identity + 36);
                if (state == 21)
                {
                    sub_80028F3C(actor_identity, 43);
                    sub_80024190(1);
                }
                return sub_80028F3C(identity, 40);
            case 2:
                return sub_80028F3C(identity, 41);
            case 4:
                return sub_80028F3C(identity, 39);
            default:
                return 4;
        }
    }
    if (mode != 52)
        return 52;
    control = r_u32(actor + 16);
    flags = r_u32(control);
    if ((flags & 0x01000200) == 0x01000200)
        return flags & 0x200;
    if (flags & 0x200)
        sub_8002FA48(0);
    w_u32(0x80127DA0, 0);
    return sub_800405F4(1, 0);
}

// FUNCTION_MARKER 0x80076380u 0x80076380
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80076380(void)
{
    FUNCTION_MARKER(0x80076380u, "SCUS_942.40");
    sint32 reference = r_s16(0x80116A04u) - 16;
    sint32 lower_raw = -1;
    sint32 upper_raw = -1;
    sint16 lower = 0;
    sint16 upper = 0;
    uint32 index = 0u;
    uint32 cursor;
    uint32 actor_table;
    uint32 info_table;
    uint32 entry;
    uint32 actor;
    uint32 actor_index;
    sint32 distance;
    sint32 identity;
    sint32 eligible;
    uint8 category;
    sint32 span;
    sint32 shift;
    sint32 above;
    sint32 below;
    sint32 difference;
    sint32 step;
    if (r_u32(0x80116B74u))
    {
        cursor = 0x80130F10u;
        actor_table = r_u32(0x80115CCCu);
        info_table = r_u32(0x80116B98u);
        do
        {
            entry = r_u32(cursor);
            distance = r_s32(entry + 4u);
            if (reference < distance)
            {
                if (r_s32(entry + 0x14u) < 500)
                {
                    upper_raw = distance;
                    break;
                }
            }
            else if (distance < reference)
            {
                eligible = 1;
                if (r_u32(entry + 8u) == 1u)
                {
                    actor_index = r_u16(r_u32(entry + 0x48u) + 0x14u) & 0x3FFu;
                    actor = r_u32(actor_table + 76u * actor_index + 0x34u);
                    identity = r_s16(actor + 2u);
                    if (identity != 666)
                    {
                        actor_index = r_u32(actor_table + 76u * (uint32)identity);
                        identity = r_s16(info_table + 20u * actor_index);
                    }
                    category = r_u8(actor + 0x22u);
                    eligible = identity == 44 || identity == 98 || identity == 56 || identity == 30 || identity == 108 || identity == 32 || category == 9u;
                }
                if (eligible)
                    lower_raw = r_s32(entry + 4u);
            }
            ++index;
            cursor += 4u;
        } while (index < r_u32(0x80116B74u));
    }
    if (lower_raw >= 0 && (sint32)((uint32)reference - (uint32)lower_raw) < 500)
        lower = (sint16)lower_raw;
    if (upper_raw >= 0 && (sint32)((uint32)upper_raw - (uint32)reference) < 500)
        upper = (sint16)upper_raw;
    if (upper && lower)
    {
        span = upper - lower;
        if (span < 90)
            return 0;
        if (span < 150)
            shift = 3;
        else if (span < 500)
            shift = 2;
        else
            shift = span < 800;
        above = upper - reference;
        below = reference - lower;
        difference = above - below;
        if (difference < 0)
        {
            if (-difference < 10)
                return 0;
        }
        else if (difference < 10)
            return 0;
        step = 16 >> shift;
        if (shift == 3 && below >= above)
            return -3;
        return below < above ? step : -step;
    }
    if (lower && reference - lower < 125)
        return 16;
    return -16;
}

// FUNCTION_MARKER 0x8006AFD8u 0x8006afd8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_8006AFD8(void)
{
    sint32 level, index;
    uint32 value;
    FUNCTION_MARKER(0x8006AFD8, "SCUS_942.40");
    level = r_s16(0x80130C88);
    if ((uint32)level >= 21)
        return;
    switch (level)
    {
        case 3: value = 52; break;
        case 7: case 9: case 10: value = 55; break;
        case 14: case 15: case 17: case 18: value = 40; break;
        default: value = 43; break;
    }
    for (index = 25; index >= 0; --index)
        w_u8(0x8013C590 + (uint32)index, value);
    switch (level)
    {
        case 0: case 1: case 2: case 20:
            w_u8(0x8013C59E, 40);
            w_u8(0x8013C592, 46);
            w_u8(0x8013C59F, 46);
            break;
        case 3:
            w_u8(0x8013C59C, 52);
            w_u8(0x8013C59B, 43);
            w_u8(0x8013C59E, 43);
            break;
        case 5: case 6:
            w_u8(0x8013C5A4, 58);
            w_u8(0x8013C59D, 58);
            w_u8(0x8013C592, 61);
            w_u8(0x8013C593, 40);
            w_u8(0x8013C5A3, 40);
            w_u8(0x8013C59E, 40);
            w_u8(0x8013C59F, 46);
            break;
        case 7: case 9: case 10:
            w_u8(0x8013C59B, 43);
            w_u8(0x8013C59F, 61);
            break;
        case 11: case 12: case 13:
            w_u8(0x8013C5A4, 58);
            w_u8(0x8013C59D, 58);
            w_u8(0x8013C59C, 40);
            break;
        case 14: case 15:
            w_u8(0x8013C5A4, 58);
            w_u8(0x8013C59D, 58);
            w_u8(0x8013C592, 61);
            break;
        case 16:
            w_u8(0x8013C5A4, 58);
            w_u8(0x8013C59D, 58);
            w_u8(0x8013C592, 61);
            w_u8(0x8013C59F, 46);
            break;
        case 17: case 18:
            w_u8(0x8013C592, 46);
            w_u8(0x8013C59F, 46);
            w_u8(0x8013C5A4, 58);
            w_u8(0x8013C59D, 58);
            break;
        case 19:
            w_u8(0x8013C59F, 46);
            break;
    }
}

// FUNCTION_MARKER 0x80055298u 0x80055298
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80055298(sint32 a1)
{
    uint32 effect = (uint32)a1, particle, flags, source, index, velocity, value, colour;
    uint32 projected[3];
    sint32 current, next, previous = 0, depth;
    FUNCTION_MARKER(0x80055298u, "SCUS_942.40");
    current = r_s16(effect + 30u);
    while (current >= 0)
    {
        particle = 0x80137740u + 104u * (uint32)current;
        flags = r_u32(effect + 4u);
        next = r_s16(particle + 38u);
        if (flags & 0x10000u)
        {
            index = (uint32)r_s16(effect + 20u);
            source = r_u32(0x80115CCCu);
            source = r_u32(source + 76u * index + 52u);
            source = r_u32(source + 12u);
            for (index = 0u; index < 3u; ++index)
            {
                velocity = r_u32(source + 16u + 4u * index);
                value = r_u32(particle + 4u * index);
                w_u32(particle + 4u * index, value + (uint32)((sint32)velocity >> 13));
            }
        }
        sf_project_world_guest_native(particle, projected);
        if ((sint32)projected[2] <= 0 || !sub_80054FBC(a1, (sint32)particle))
            goto remove_particle;
        w_u32(particle + 64u, (uint16)projected[0] - (projected[1] << 16));
        depth = (sint32)projected[2];
        value = (uint32)(depth >> 2) - (uint32)(depth >> 4);
        value += (uint32)r_s8(effect + 38u) - 16u;
        w_u32(particle + 44u, (sint32)value < 0 ? 0u : value);
        sf_project_world_guest_native(particle, projected);
        if ((sint32)projected[2] <= 0)
            goto remove_particle;
        flags = r_u32(effect + 4u);
        colour = r_u32(particle + 32u);
        if ((flags & 2u) && !((r_u32(0x801169A4u) + (uint32)current) & 15u))
            colour = 0xFFFFFFu;
        w_u32(particle + 56u, (uint16)projected[0] - (projected[1] << 16));
        if (colour & 0xFF000000u)
            colour &= 0xFFFFFFu;
        w_u32(particle + 52u, colour | 0x50000000u);
        flags = r_u32(effect + 4u);
        value = r_u32(particle + 32u);
        if (flags & 0x400u)
            value = (value & 0xFEFEFEu) >> 1;
        w_u32(particle + 60u, value);
        flags = r_u32(effect + 4u);
        previous = current;
        if (flags & 0x200u)
            w_u8(particle + 55u, r_u8(particle + 55u) | 2u);
        current = next;
        continue;
remove_particle:
        sub_8004BEDC(a1, (sint32)particle, previous, current);
        current = next;
    }
}

// FUNCTION_MARKER 0x800876F0u 0x800876f0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800876F0(uint8 character, uint32 packet, uint8 small)
{
    FUNCTION_MARKER(0x800876F0, "SCUS_942.40");
    uint32 glyph = 0;
    uint32 height = small ? 6 : 8;
    if (character >= 'a' && character <= 'z')
        glyph = (small ? 0x80012325 : 0x800122B5) + 3 * character;
    else if (character >= 'A' && character <= 'Z')
        glyph = (small ? 0x80012385 : 0x800122C5) + 3 * character;
    else if (character >= '0' && character <= '9')
        glyph = (small ? 0x80012408 : 0x80012398) + 3 * character;
    else if (small)
    {
        switch (character)
        {
            case '!': glyph = 0x80116114; break;
            case '"': glyph = 0x8011611C; break;
            case 39: glyph = 0x80116118; break;
            case ',': glyph = 0x80116120; break;
            case '-': glyph = 0x80116124; break;
            case '.': glyph = 0x8011610C; break;
            case ':': glyph = 0x80116108; break;
            case '?': glyph = 0x80116110; break;
        }
    }
    else
    {
        switch (character)
        {
            case '!': glyph = 0x801160EC; break;
            case '"': glyph = 0x801160F4; break;
            case 39: glyph = 0x801160F0; break;
            case '(': glyph = 0x80116100; break;
            case ')': glyph = 0x80116104; break;
            case ',': glyph = 0x801160F8; break;
            case '-': glyph = 0x801160FC; break;
            case '.': glyph = 0x801160E4; break;
            case '/': glyph = 0x801160E0; break;
            case ':': glyph = 0x801160DC; break;
            case '?': glyph = 0x801160E8; break;
        }
    }
    w_u16(packet + 10, height);
    if (glyph)
    {
        uint32 u = r_u8(glyph);
        uint32 v = r_u8(glyph + 1);
        uint32 width = r_u8(glyph + 2);
        w_u8(packet + 14, u);
        w_u16(packet + 8, width);
        w_u8(packet + 15, v);
        return (uint8)(width + (small ? 1 : 2));
    }
    w_u16(packet + 8, 0);
    return 0;
}

// FUNCTION_MARKER 0x80062918u 0x80062918
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80062918(sint32 input_identity)
{
    uint32 table, actor, row, flags, selector, value, state, type_index;
    sint32 identity, parent;
    FUNCTION_MARKER(0x80062918u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)input_identity + 52u);
    identity = r_s16(actor + 2u);
    row = table + 76u * (uint32)identity;
    if (r_u8(row + 36u) != 0u)
        goto byte_selector;
    flags = r_u32(row + 36u);
    selector = flags & 0x3000u;
    if (selector != 0x1000u && selector != 0x2000u)
    {
        if ((uint32)identity != r_u32(0x80116AB0u) && !(flags & 0x4000u))
            goto parent_action;
    }
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    row = table + 76u * (uint32)identity;
    if (r_u8(row + 36u) != 0u)
        goto byte_selector;
    selector = r_u32(row + 36u) & 0x3000u;
    if (selector == 0x1000u)
        goto clear_selector;
    goto secondary_selector;
byte_selector:
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    row = table + 76u * (uint32)identity;
    if (r_u8(row + 36u) == 19u)
        goto clear_selector;
secondary_selector:
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    row = table + 76u * (uint32)identity;
    value = r_u8(row + 36u);
    if (value != 0u)
    {
        if (value == 20u)
            goto clear_selector;
        goto reset_action;
    }
    selector = r_u32(row + 36u) & 0x3000u;
    if (selector == 0x1000u)
        goto reset_action;
    if (selector != 0x2000u)
        goto reset_action;
clear_selector:
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    row = table + 76u * (uint32)identity;
    flags = r_u32(row + 36u);
    w_u32(row + 36u, flags & 0xFFFFCFFFu);
    identity = r_s16(actor + 2u);
    value = r_u16(0x80116926u);
    w_u8(table + 76u * (uint32)identity + 36u, value);
    sub_80045C04((sint32)actor);
reset_action:
    sub_80045F84((sint32)actor, 1u);
    state = r_u32(actor + 28u);
    w_u8(state + 65u, 0u);
parent_action:
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    parent = r_s32(table + 76u * (uint32)identity + 48u);
    if (parent != -1 && parent != 666)
    {
        type_index = r_u32(table + 76u * (uint32)parent);
        row = r_u32(0x80116B98u) + 20u * type_index;
        if (r_s16(row) == 28)
            return (sint32)sub_8008D6E8(actor);
    }
    return 0;
}

sint32 sub_80081A30(sint32 terrain_id, uint8 immediate)
{
    FUNCTION_MARKER(0x80081A30, "SCUS_942.40");
    uint32 records[4];
    uint16 lengths[4], initial_length;
    uint32 terrain, object, descriptor, state, step, sector, callback, previous, current;
    sint32 count, last, index;
    uint8 byte_source;
    terrain = r_u32(0x80116994) + 60 * (uint32)terrain_id;
    object = r_u32(terrain);
    if (r_s8(r_u32(object + 16) + 35) == -128)
        return sub_80080494(terrain_id);
    descriptor = r_u32(0x80116BA4) + 16 * (uint32)terrain_id;
    count = sf_terrain_pages_native(object, descriptor, records);
    if (!count)
        return 0;
    last = (sint32)((uint32)count - 1);
    if (count < 0)
    {
        state = r_u32(object + 16);
        w_u32(state + 32, r_u32(state + 32) | 0x80000000);
        return sub_80080494(terrain_id);
    }
    initial_length = (uint16)r_u32(0x8011696C);
    for (index = 0; index < 4; ++index)
        lengths[index] = initial_length;
    sector = (uint32)sub_800EDB24(descriptor + 4);
    for (index = 0; index < count; ++index)
        w_u32(terrain + 4 + 4 * (uint32)index, r_u32(records[index]));
    if (last > 0)
    {
        step = r_u32(0x8011696C) << 11;
        for (index = last; index > 0; --index)
        {
            previous = r_u32(records[index - 1]);
            current = r_u32(records[index]);
            if (previous + step == current)
            {
                lengths[index - 1] = (uint16)(lengths[index - 1] + lengths[index]);
                lengths[index] = 0;
                if (index == last)
                {
                    last = index - 1;
                    --count;
                }
            }
        }
    }
    for (index = 0; index < count; ++index)
    {
        sint16 length = (sint16)lengths[index];
        if (length)
        {
            callback = index < last ? 0x80080748 : 0x80080758;
            sub_800823B0(r_u32(records[index]), sector, length, immediate, callback, terrain_id);
        }
        byte_source = r_u8(0x80115C88);
        step = r_u32(0x8011696C);
        if (byte_source)
            step <<= 11;
        sector += step;
    }
    return 0;
}

// FUNCTION_MARKER 0x80034450u 0x80034450
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_actor_view_values(sint32 identity, uint32 origin, uint32 direction, sint32 range,
    sint32 angle_limit, uint32 target, const uint32 *native_direction, const uint32 *native_target, const uint32 *native_origin)
{
    uint32 distance, delta[3], word, target_word;
    sint32 facing_yaw, target_yaw, yaw, pitch, facing_pitch, target_pitch;
    sint32 magnitude, result = 0;
    uint8 pitch_valid = 1;
    if (native_origin)
        sf_spatial_distance_native(native_origin, native_target, &distance);
    else if (native_target)
        sf_spatial_distance_guest_vector_native(origin, native_target, &distance);
    else
        sf_spatial_distance_guest_native(origin, target, &distance);
    if ((sint32)distance < range)
    {
        word = (native_direction ? native_direction[0] : r_u32(direction));
        target_word = (native_direction ? native_direction[2] : r_u32(direction + 8));
        facing_yaw = sub_800EC124((sint32)word, (sint32)target_word);
        target_word = (native_target ? native_target[0] : r_u32(target));
        word = (native_origin ? native_origin[0] : r_u32(origin));
        delta[0] = target_word - word;
        target_word = (native_target ? native_target[1] : r_u32(target + 4));
        word = (native_origin ? native_origin[1] : r_u32(origin + 4));
        delta[1] = target_word - word;
        target_word = (native_target ? native_target[2] : r_u32(target + 8));
        word = (native_origin ? native_origin[2] : r_u32(origin + 8));
        delta[2] = target_word - word;
        target_yaw = sub_800EC124((sint32)delta[0], (sint32)delta[2]);
        yaw = (sint32)((uint32)target_yaw - (uint32)facing_yaw);
        if (yaw >= 2049)
            yaw = (sint32)((uint32)yaw - 4096);
        else if (yaw < -2048)
            yaw = (sint32)((uint32)yaw + 4096);
        if (identity == r_s32(0x80116AB0))
        {
            word = r_u32(0x80115FB8);
            if (((r_u32(0x8010C390 + (word << 5)) >> 3) & 7) == 2 && !r_u8(0x80116B7C))
            {
                if (native_direction)
                    sf_vector_integer_pitch_native(native_direction, &facing_pitch);
                else
                    sf_vector_integer_pitch_guest_native(direction, &facing_pitch);
                sf_vector_integer_pitch_native(delta, &target_pitch);
                pitch = (sint32)((uint32)target_pitch - (uint32)facing_pitch);
                if (pitch >= 2049)
                    pitch = (sint32)((uint32)pitch - 4096);
                else if (pitch < -2048)
                    pitch = (sint32)((uint32)pitch + 4096);
                magnitude = pitch < 0 ? (sint32)(0 - (uint32)pitch) : pitch;
                if ((angle_limit >> 1) < magnitude)
                    pitch_valid = 0;
            }
        }
        magnitude = yaw < 0 ? (sint32)(0 - (uint32)yaw) : yaw;
        if ((angle_limit >> 1) < magnitude)
        {
            if (identity == r_s32(0x80116AB0))
            {
                word = r_u32(0x80115FB8);
                if (((r_u32(0x8010C390 + (word << 5)) >> 3) & 7) == 1 || (sint32)distance < 641)
                {
                    if (magnitude < 1025)
                        result = 2;
                }
            }
        }
        else
            result = 1;
    }
    return pitch_valid ? result : 0;
}

sint32 sub_80034450(sint32 identity, uint32 origin, uint32 direction, sint32 range, sint32 angle_limit, uint32 target)
{
    FUNCTION_MARKER(0x80034450, "SCUS_942.40");
    return sf_actor_view_values(identity, origin, direction, range, angle_limit, target, NULL, NULL, NULL);
}

sint32 sf_actor_view_native(sint32 identity, uint32 origin, const sint32 direction[3],
    sint32 range, sint32 angle, const uint32 reference[3])
{
    return sf_actor_view_values(identity, origin, 0, range, angle, 0, (const uint32 *)direction, reference, NULL);
}

sint32 sf_actor_view_guest_native(sint32 identity, uint32 origin, const sint32 direction[3],
    sint32 range, sint32 angle, uint32 reference)
{
    return sf_actor_view_values(identity, origin, 0, range, angle, reference, (const uint32 *)direction, NULL, NULL);
}

sint32 sf_target_range_native(sint32 identity, const uint32 origin[3], const uint32 direction[3],
    sint32 range, sint32 angle_limit, const uint32 target[3])
{
    return sf_actor_view_values(identity, 0, 0, range, angle_limit, 0, direction, target, origin);
}

void sub_80087B10(void)
{
    uint32 group, face, side, row, base, p0, p1, p2, p3;
    FUNCTION_MARKER(0x80087B10u, "SCUS_942.40");
    for (group = 0u; group < 10u; ++group)
    {
        base = 0x8012CA90u + 64u * group;
        for (face = 0u; face < 3u; ++face)
        {
            for (side = 0u; side < 2u; ++side)
            {
                if (face == 0u)
                {
                    p0 = base + 32u * side;
                    p1 = p0 + 8u;
                    p2 = p0 + 24u;
                    p3 = p0 + 16u;
                }
                else if (face == 1u)
                {
                    p0 = base + 16u * side;
                    p1 = base + 32u + 16u * side;
                    p2 = p1 + 8u;
                    p3 = p0 + 8u;
                }
                else
                {
                    p0 = base + 8u * side;
                    p1 = base + 16u + 8u * side;
                    p2 = base + 48u + 8u * side;
                    p3 = base + 32u + 8u * side;
                }
                row = 0x80130238u + 264u * group + 88u * face + 44u * side;
                w_u32(row + 8u, 4u);
                w_u32(row + 28u, p0);
                w_u32(row + 32u, side ? p3 : p1);
                w_u32(row + 36u, p2);
                w_u32(row + 40u, side ? p1 : p3);
                w_u32(row + 12u, 0x8012D648u + 2u * face + 6u * group + side);
                w_u32(row + 16u, row + 20u);
            }
        }
    }
    sub_80087DA0();
}

// FUNCTION_MARKER 0x8004BBB0u 0x8004bbb0
void sub_8004BBB0(void)
{
    FUNCTION_MARKER(0x8004BBB0u, "SCUS_942.40");
    sint32 mode = r_s16(0x80130C88u);
    uint32 count, allocation, index, offset, slot, fresh, list, value;
    sint32 clear_offset;
    w_u32(0x801166DCu, 40u);
    if (mode == 16)
        w_u32(0x801166DCu, 80u);
    else if (mode == 1)
        w_u32(0x801166DCu, 88u);
    count = r_u32(0x801166DCu);
    allocation = sub_800DE414((sint32)(count * 52u));
    w_u32(0x80116920u, allocation);
    if (!allocation)
        sub_800DDC34(1, 0u, 0x80011F50u, 242);
    count = r_u32(0x801166DCu);
    allocation = sub_800DE414((sint32)(count + 1u));
    w_u32(0x80116930u, allocation);
    if (!allocation)
        sub_800DDC34(1, 0u, 0x80011F50u, 244);
    count = r_u32(0x801166DCu);
    index = 0u;
    offset = 0u;
    if ((sint32)count > 0)
    {
        do
        {
            slot = r_u32(0x80116920u) + offset;
            w_u8(slot + 36u, 255u);
            fresh = r_u32(0x80116920u);
            w_u16(slot + 30u, 65535u);
            w_u8(fresh + offset + 39u, 0u);
            fresh = r_u32(0x80116920u);
            w_u8(fresh + offset + 37u, 0u);
            fresh = r_u32(0x80116920u);
            w_u8(fresh + offset + 38u, 0u);
            slot = r_u32(0x80116920u) + offset;
            w_u8(slot + 40u, (uint8)index);
            list = r_u32(0x80116930u);
            w_u16(slot + 32u, 65535u);
            w_u16(slot + 22u, 0u);
            w_u8(list + index, 255u);
            count = r_u32(0x801166DCu);
            ++index;
            offset += 52u;
        } while ((sint32)index < (sint32)count);
    }
    list = r_u32(0x80116930u);
    count = r_u32(0x801166DCu);
    w_u8(list + count, 255u);
    w_u16(0x801166E8u, 0u);
    w_u16(0x801166ECu, 0u);
    clear_offset = 16536;
    do
    {
        w_u16(0x80137764u + (uint32)clear_offset, 0x8000u);
        clear_offset -= 104;
    } while (clear_offset >= 0);
    w_u16(0x801166FCu, 0u);
    w_u16(0x801166F0u, 0u);
    w_u16(0x80116AE4u, 0u);
    w_u16(0x80116B58u, 0u);
    w_u16(0x80116A9Cu, 0u);
    w_u8(0x80116BA0u, 0u);
    w_u32(0x80116700u, 0u);
    w_u32(0x80116704u, 0u);
    w_u16(0x80116AE6u, 0u);
    w_u32(0x801166E4u, 0u);
    w_u32(0x801166E0u, 0u);
    w_u32(0x80116B80u, 0u);
    w_u8(0x80116ACEu, 0u);
    for (index = 0u; index < 2u; ++index)
    {
        slot = 0x8011CDD8u + index * 48u;
        sub_800CD608((sint32)slot);
        sub_800DB558((sint32)(slot + 44u));
        value = r_u32(0x8011CE04u + index * 48u);
        sub_800CD61C((sint32)slot, (sint32)value);
        sub_800CD624((sint32)slot, 100, 0x20FFFFFF);
    }
    sub_80015364(16u, 4u, 65534, 65534, 0, 0, 0, 0);
}

// FUNCTION_MARKER 0x800284C8u 0x800284c8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800284C8(uint32 entity, uint32 data, uint32 state, sint32 parameter)
{
    FUNCTION_MARKER(0x800284C8u, "SCUS_942.40");
    uint32 controller = r_u32(entity + 16u);
    uint32 slots = r_u32(controller + 12u) + 8u;
    uint32 actions = r_u32(controller + 20u);
    uint32 changed = 0u;
    uint32 source;
    if (actions)
    {
        uint32 selected = r_u32(slots);
        if (selected != 0xFFFFFFFFu && r_u32(slots + (selected << 2) + 16u) == 2u)
        {
            uint8 selector = r_u8(state + 1u);
            uint32 property = sub_800282C4(data, selector, parameter);
            uint32 index;
            for (index = 6u; index < 9u; ++index)
            {
                uint32 action = r_u8(property + index);
                if (action != 255u)
                {
                    uint32 entry;
                    uint32 flags;
                    uint32 mask;
                    controller = r_u32(entity + 16u);
                    entry = r_u32(controller + 20u) + (action << 5);
                    flags = r_u32(controller);
                    mask = r_u32(entry + 4u);
                    changed = 1u;
                    w_u32(controller, flags | mask);
                    controller = r_u32(entity + 16u);
                    mask = r_u32(entry + 8u);
                    flags = r_u32(controller);
                    w_u32(controller, flags & ~mask);
                }
            }
        }
    }
    if (!changed)
    {
        uint32 mask;
        uint32 flags;
        controller = r_u32(entity + 16u);
        mask = r_u32(data + 16u);
        flags = r_u32(controller);
        w_u32(controller, flags | mask);
        controller = r_u32(entity + 16u);
        mask = r_u32(data + 20u);
        flags = r_u32(controller);
        w_u32(controller, flags & ~mask);
    }
    source = r_u32(data + 36u);
    if (source)
    {
        uint32 destination = r_u32(r_u32(entity + 8u) + 16u);
        uint32 block;
        for (block = 0u; block < 32u; block += 16u)
        {
            uint32 words[4];
            uint32 index;
            for (index = 0u; index < 4u; ++index)
                words[index] = r_u32(source + block + 4u * index);
            for (index = 0u; index < 4u; ++index)
                w_u32(destination + block + 4u * index, words[index]);
        }
    }
    if (r_u8(state) != 1u)
        return 0x100000u;
    controller = r_u32(entity + 16u);
    actions = r_u32(controller);
    if (!(actions & 0x100000u))
        return 0xFFEF0000u;
    actions &= 0xFFEFFFFFu;
    w_u32(controller, actions);
    return actions;
}

// FUNCTION_MARKER 0x800D298Cu 0x800d298c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_region_colour_values(uint32 records, uint32 accumulation, const sint16 *coordinates, uint32 *native_totals)
{
    // original sha256: c7d2c102ebba76b88bf8a2c72cfa4a82b1a04dbeaedab7d6b027390805da9d97
    uint32 totals[4] = { 0, 0, 0, 0 };
    sint32 x = coordinates ? coordinates[0] : r_s16(accumulation + 16);
    sint32 z = coordinates ? coordinates[2] : r_s16(accumulation + 20);
    if (!coordinates)
        (void)r_s16(accumulation + 18);
    uint32 cursor = records + 4;
    for (;;)
    {
        uint32 geometry = r_u32(cursor);
        if (geometry == 0xFFFFFFFF)
            break;
        sint32 groups = (r_s16(geometry + 6) + 2) / 3;
        uint32 offset = r_u32(geometry + 36);
        sint64 address = (sint64)(sint32)offset + (sint32)geometry;
        if (address < (-2147483647 - 1) || address > 2147483647)
            xport_mips_overflow_exception(0x800D2A14);
        uint32 group = (uint32)address;
        do
        {
            for (uint32 vertex = 0; vertex < 3; ++vertex)
            {
                uint32 point = group + 8 * vertex;
                sint32 point_x = r_s16(point);
                sint32 point_z = r_s16(point + 4);
                sint32 difference_x = point_x - x;
                sint32 difference_z = point_z - z;
                if (difference_x < 0)
                    difference_x = -difference_x;
                if (difference_x <= 350)
                {
                    if (difference_z < 0)
                        difference_z = -difference_z;
                    if (difference_z <= 350)
                    {
                        uint32 colour = r_u16(point + 6);
                        ++totals[0];
                        totals[1] += (colour << 3) & 0xF8;
                        totals[2] += (colour >> 2) & 0xF8;
                        totals[3] += (colour >> 7) & 0xF8;
                    }
                }
            }
            if (groups == (-2147483647 - 1))
                xport_mips_overflow_exception(0x800D2B58);
            --groups;
            group += 24;
        } while (groups);
        cursor += 4;
    }

    uint32 previous[4];
    for (uint32 channel = 0; channel < 4; ++channel)
        previous[channel] = native_totals ? native_totals[channel] : r_u32(accumulation + 24 + 4 * channel);
    for (uint32 channel = 0; channel < 4; ++channel)
    {
        if (native_totals)
            native_totals[channel] = previous[channel] + totals[channel];
        else
            w_u32(accumulation + 24 + 4 * channel, previous[channel] + totals[channel]);
    }
    return 0;
}

sint32 sub_800D298C(uint32 records, uint32 accumulation)
{
    FUNCTION_MARKER(0x800D298C, "SCUS_942.40");
    return sf_region_colour_values(records, accumulation, NULL, NULL);
}

void sf_region_colour_accumulate_native(uint32 colours, const sint16 coordinates[3], uint32 totals[4])
{
    sf_region_colour_values(colours, 0, coordinates, totals);
}

// FUNCTION_MARKER 0x80048B0Cu 0x80048b0c
sint32 sub_80048B0C(sint32 a1)
{
    FUNCTION_MARKER(0x80048B0Cu, "SCUS_942.40");
    uint32 entity = (uint32)a1;
    uint32 model;
    uint32 body;
    uint32 point;
    uint32 x, y, z, fourth;
    uint32 minimum, maximum;
    uint32 index;

    if ((uint32)(r_u8(entity + 34u) - 1u) >= 2u)
        goto fallback;
    model = r_u32(entity + 8u);
    if (!(r_u32(r_u32(model + 16u) + 40u) & 0x400000u))
        goto fallback;
    if (r_u8(model + 8u) & 0x10u)
        goto fallback;
    body = r_u32(entity + 12u);
    if (!body)
        goto copy_position;

    point = r_u32(r_u32(model + 24u));
    x = r_u32(point + 20u);
    y = r_u32(point + 24u);
    z = r_u32(point + 28u);
    minimum = maximum = 0u - y;
    for (index = 1u; index < 15u; ++index)
    {
        model = r_u32(entity + 8u);
        point = r_u32(r_u32(model + 24u) + index * 4u);
        x = r_u32(point + 20u);
        y = r_u32(point + 24u);
        z = r_u32(point + 28u);
        y = 0u - y;
        if ((sint32)y < (sint32)minimum)
            minimum = y;
        else if ((sint32)y > (sint32)maximum &&
                 index != 8u && index != 2u && index != 9u && index != 3u &&
                 index != 7u && index != 1u && index != 10u && index != 4u)
            maximum = y;
    }
    body = r_u32(entity + 12u);
    x = r_u32(body);
    w_u32(body + 268u, x);
    body = r_u32(entity + 12u);
    w_u32(body + 272u, minimum);
    body = r_u32(entity + 12u);
    z = r_u32(body + 8u);
    w_u32(body + 276u, z);
    body = r_u32(entity + 12u);
    x = r_u32(body);
    w_u32(body + 284u, x);
    body = r_u32(entity + 12u);
    w_u32(body + 288u, maximum);
    body = r_u32(entity + 12u);
    z = r_u32(body + 8u);
    w_u32(body + 292u, z);
    return 1;

fallback:
    body = r_u32(entity + 12u);
copy_position:
    x = r_u32(body);
    y = r_u32(body + 4u);
    z = r_u32(body + 8u);
    fourth = r_u32(body + 12u);
    body = r_u32(entity + 12u);
    w_u32(body + 268u, x);
    w_u32(body + 272u, y);
    w_u32(body + 276u, z);
    w_u32(body + 280u, fourth);
    body = r_u32(entity + 12u);
    w_u32(body + 284u, x);
    w_u32(body + 288u, y);
    w_u32(body + 292u, z);
    w_u32(body + 296u, fourth);
    return 1;
}

// FUNCTION_MARKER 0x80056740u 0x80056740
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80056740(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x80056740u, "SCUS_942.40");
    uint32 actor = (uint32)a1;
    uint32 state = r_u32(actor + 28u);
    uint32 type;
    uint32 row;
    uint32 result = (uint32)sub_8006C180() & 255u;
    uint32 count;
    uint32 offset;
    uint32 adjustment = 0u;
    sint32 random_value;
    sint32 index;
    sint32 selected;

    if (result)
        return (sint32)result;
    result = r_u8(state + 80u);
    if (result && a2 >= 2)
        return 0;
    type = r_u8(state + 82u);
    if (type == 12u)
        return 12;
    row = 0x8010CBE8u + ((type + (type << 1u)) << 4u) + ((uint32)a2 << 3u);
    result = r_u32(row);
    if (!result)
        return 0;

    random_value = sub_800EC8F4();
    count = r_u8(row + 4u);
    type = r_u8(state + 82u);
    if (!count)
        _break(7u, 0);
    index = random_value % (sint32)count;
    result = a2 < 2;
    if (type == 10u)
    {
        uint32 owner = r_u32(0x80116B9Cu);
        uint32 flags = r_u32(owner + 16u);
        result = r_u32(flags) & 2u;
        if (!result)
            return 0;
        selected = r_s16(state + 44u);
        result = a2 < 2;
        if (selected >= 257)
            return (sint32)result;
    }
    offset = (uint32)index << 1u;
    if (!result)
    {
        uint32 choices = r_u32(row);
        selected = r_s16(choices + offset);
        result = r_u32(0x80115FF4u);
        if (result == (uint32)selected)
            return (sint32)result;
        result = (uint32)(r_s16(row + 6u) >> ((uint32)index & 31u)) & 1u;
        if (result)
            return (sint32)result;
    }
    if (!type)
        adjustment = r_u16(actor + 2u) & 1u;
    else if (type == 2u)
    {
        uint32 owner = r_u32(0x80116B9Cu);
        uint32 flags = r_u32(owner + 16u);
        result = r_u32(flags) & 2u;
        if (!result)
            return 0;
        adjustment = r_u16(actor + 2u) & 3u;
    }
    selected = r_s16(r_u32(row) + offset);
    sub_8006C620((uint32)selected + adjustment, a1, 0);
    selected = r_s16(r_u32(row) + offset);
    w_u32(0x80115FF4u, (uint32)selected);
    result = (uint32)sub_800EC8F4();
    type = r_u8(state + 82u);
    result |= 0xC0u;
    w_u8(state + 80u, (uint8)result);
    if (type < 2u)
        return (sint32)result;
    result = 1u << ((uint32)index & 31u);
    w_u16(row + 6u, (uint16)(r_u16(row + 6u) | result));
    type = r_u8(state + 82u);
    result = type < 3u;
    if (!result)
    {
        result = r_u8(state + 80u) >> 1u;
        w_u8(state + 80u, (uint8)result);
    }
    return (sint32)result;
}
