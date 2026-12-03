#include "game_draft.h"
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */
#include "batch.h"
extern uint32 sub_80024190(uint8 enabled);
extern uint32 sub_80030684();

extern uint32 sub_8008D634();
extern uint32 sub_80090490();

/* TODO Integrate guest pointer and missing SDK adapters before use */

sint32 sub_8003B320(void)
{
    uint32 offset[4], words[4];
    uint32 index, item, count, record, source, destination, slot, pair;
    uint32 color, x, y, top, bottom, first_record;
    uint16 screen_x, screen_y, text;
    FUNCTION_MARKER(0x8003B320u, "SCUS_942.40");
    offset[0] = r_u32(0x80011CA8u);
    offset[1] = r_u32(0x80011CACu);
    offset[2] = r_u32(0x80011CB0u);
    offset[3] = r_u32(0x80011CB4u);
    w_u32(0x80115F1Cu, 0u);
    w_u32(0x8011B308u, 0u);
    w_u32(0x8011B30Cu, 0u);
    w_u32(0x8011B310u, 0u);
    w_u32(0x80130D28u, 0u);
    w_u32(0x80130D2Cu, 0u);
    w_u32(0x80130D30u, 0u);
    sf_screen_dimensions_native(&screen_x, &screen_y);
    sf_view_create_position_native(0, offset, 1, 0x80115F58u, 3u, 3u, 300, 0x80116998u);
    record = r_u32(0x80116998u);
    w_u16(record + 6u, r_u16(record + 6u) | 1u);
    for (index = 1u; index < 23u; ++index)
    {
        record = sub_80039F60(r_u8(0x80011B38u + 2u * index));
        count = r_u8(0x80011B39u + 2u * index);
        sub_80039B44(record, count, 400, 400);
        sub_80039778(0x8011B38Cu + 12u * index, count, (sint32)record);
        for (item = 0u; item < count; ++item)
        {
            w_u32(record + 44u * item + 36u, 0u);
            w_u32(record + 44u * item + 40u, 0u);
        }
    }
    source = sub_80039F60(0);
    destination = 0x8011B360u;
    for (index = 0u; index < 2u; ++index)
    {
        words[0] = r_u32(source);
        words[1] = r_u32(source + 4u);
        words[2] = r_u32(source + 8u);
        words[3] = r_u32(source + 12u);
        w_u32(destination, words[0]);
        w_u32(destination + 4u, words[1]);
        w_u32(destination + 8u, words[2]);
        w_u32(destination + 12u, words[3]);
        source += 16u;
        destination += 16u;
    }
    words[0] = r_u32(source);
    words[1] = r_u32(source + 4u);
    words[2] = r_u32(source + 8u);
    w_u32(destination, words[0]);
    w_u32(destination + 4u, words[1]);
    w_u32(destination + 8u, words[2]);
    w_u32(0x8011B384u, 7u);
    sub_800DE31C(0x8011B360u, 1);
    sub_800C7B20(r_s32(0x80116998u), (sint32)0x8011B360u);
    w_u16(0x8011B36Au, 1u);
    w_u16(0x8011B368u, 1u);
    for (index = 0u; index < 2u; ++index)
    {
        record = 0x8011BB44u + 36u * index;
        sub_800C7CEC(record, 0x503028, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        w_u32(record + 4u, 3u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
        w_u32(record, 0u);
    }
    sub_800C7CB0(0x8011BBD4u, 0, 0x50FF67, 0x04000400, 0x04000400, 0x503028, 0x503028);
    color = r_u8(0x8011BBE3u);
    w_u32(0x8011BBD8u, 4u);
    w_u32(0x8011BBD4u, 0u);
    w_u8(0x8011BBE3u, color | 2u);
    for (index = 0u; index < 5u; ++index)
    {
        record = 0x8011BBF8u + 24u * index;
        sub_800C8148(record, 0xE77E6B, 0x04000400, 0x04000400);
        w_u32(record + 4u, 2u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
        w_u32(record, 0u);
    }
    for (index = 0u; index < 2u; ++index)
    {
        record = 0x8011BB8Cu + 36u * index;
        sub_800C7CEC(record, 0xE77E6B, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        w_u32(record, 0u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
    }
    w_u32(0x80116918u, 0xE77E6Bu);
    w_u32(0x801168E8u, 0x503028u);
    for (index = 0u; index < 4u; ++index)
    {
        record = 0x8011BC70u + 24u * index;
        sub_800C8148(record, 0xE77E6B, 0x04000400, 0x04000400);
        w_u32(record + 4u, 2u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
        w_u32(record, 0u);
    }
    for (index = 0u; index < 6u; ++index)
    {
        record = 0x8011B904u + 36u * index;
        sub_800C7CEC(record, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        w_u32(record, 0u);
        w_u16(0x8011BA00u + 2u * index, 0xFFFFu);
        record = 0x8011BA0Cu + 48u * index;
        sub_800C7EE0(record, 0x400040, 0, 0, 0, 0, 255, 255, 255);
        w_u32(record + 4u, 3u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
        w_u32(record, 0u);
        w_u32(0x8011BB2Cu + 4u * index, 0u);
    }
    sub_800C7CEC(0x8011B9DCu, 0xFFFFFF, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
    w_u32(0x8011B9E0u, 1u);
    w_u32(0x8011B9DCu, 0u);
    sub_800C7CB0(0x8011B318u, 0xFEC4C4, 0x50FF67, 0, 0, 0x75583E, 0x75583E);
    w_u32(0x8011B318u, 0u);
    sub_800C7CB0(0x8011B33Cu, 0xFEC4C4, 0, 0, 0, 0x75583E, 0x75583E);
    w_u32(0x8011B33Cu, 0u);
    w_u32(0x80116674u, 0u);
    sub_8002F568();
    sub_8003A050();
    w_u32(0x80116690u, 0x7FFFFFFFu);
    w_u32(0x80116694u, 0x7FFFFFFFu);
    w_u32(0x80116688u, 0u);
    sub_800848D4(0x8011BED0u, 6);
    text = (uint16)sub_80085E04(0x80115F60u, (sint32)0x8011BED0u, 400, 400);
    w_u16(0x80115F20u, text);
    text = (uint16)sub_80086EA0(text, 0x80115F04u);
    w_u16(0x80115F20u, text);
    sub_80086E44(text, 208, 208, 208);
    w_u16(0x80115F22u, 0xFFFFu);
    sub_800848D4(0x8011BFD8u, 8);
    sub_800848D4(0x8011B530u, 19);
    w_u16(0x80115F10u, 0xFFFFu);
    w_u16(0x80115F12u, 0xFFFFu);
    w_u16(0x80115F14u, 0xFFFFu);
    for (index = 0u; index < 4u; ++index)
    {
        record = 0x8011B4A0u + 36u * index;
        color = r_u32(0x80011B68u + 4u * index);
        y = (uint32)(sint32)r_s16(0x80011B7Au + 4u * index);
        x = r_u16(0x80011B78u + 4u * index);
        top = x | (y << 16);
        bottom = x | ((y + 4u) << 16);
        sub_800C7CEC(record, color, top, top, bottom, bottom);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
        first_record = r_u32(0x80116998u);
        w_u32(record + 4u, 1u);
        w_u32(record, 0u);
        sub_800C7BB0((sint32)first_record, record);
        if (index > 0u)
        {
            for (pair = 0u; pair < 2u; ++pair)
            {
                slot = 0x8011B874u + 24u * (2u * index - 2u + pair);
                sub_800C8148(slot, 0xE77E6B, 0x04000400, 0x04000400);
                first_record = r_u32(0x80116998u);
                w_u32(0x8011B874u + 24u * index, 0u);
                sub_800C7BB0((sint32)first_record, slot);
                w_u8(slot + 15u, r_u8(slot + 15u) | 2u);
                w_u32(slot + 4u, 0u);
            }
        }
    }
    for (index = 0u; index < 36u; ++index)
    {
        record = 0x8011C138u + 24u * index;
        sub_800C8148(record, 0x106010, 0x04000400, 0x04000400);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
        w_u32(record, 0u);
    }
    for (index = 0u; index < 26u; ++index)
    {
        record = 0x8011C498u + 36u * index;
        sub_800C7CEC(record, 0x40FF40, 0, 0, 0, 0);
        w_u32(record, 0u);
    }
    for (index = 0u; index < 2u; ++index)
    {
        record = 0x8011C840u + 28u * index;
        sub_800C7C40(record, 0x106010, 0, 0, 0);
        w_u32(record, 0u);
    }
    for (index = 45u; index < 59u; ++index)
    {
        record = sub_80039F60(index);
        source = sub_80039F60(index);
        sub_800DE31C(source, 1);
        w_u8(record + 22u, 64u);
        w_u8(record + 21u, 64u);
        w_u8(record + 20u, 64u);
        w_u32(record + 40u, 0u);
    }
    w_u32(0x80115F48u, 0u);
    record = sub_80039F60(51);
    w_u32(0x80115F4Cu, record);
    sub_80044848(0);
    w_u8(0x801166A8u, 1u);
    for (index = 0u; index < 8u; ++index)
        w_u32(0x8010C380u - 4u * index, 0xFFFFFFFFu);
    sub_8003CA74(0x503028, 0xE77E6B, 0xD0D0D0);
    w_u32(0x80115F50u, 0xFFFFFFFBu);
    sub_8003B020(0u);
    sub_8003B2A4(60);
    sub_80015364(14, 4, 65534, 65534, 0, 0, 0, 0);
    return sub_800E52AC(0x80116680u, (sint32)0x8011BCD0u);
}

// FUNCTION_MARKER 0x800382B0u 0x800382b0
static uint32 sf_382b0_mode(uint32 entity)
{
    uint32 body = r_u32(entity + 12u);
    uint32 state = r_u32(body + 408u);
    return r_u32(state + 60u);
}

static void sf_382b0_publish_direction(uint32 state, const uint32 vector[4])
{
    w_u32(state + 44u, vector[0]);
    w_u32(state + 48u, vector[1]);
    w_u32(state + 52u, vector[2]);
    w_u32(state + 56u, vector[3]);
}

void sub_800382B0(uint32 a1)
{
    uint32 first = a1 + 100u, second = a1 + 160u, third = a1 + 220u;
    uint32 owner_index, owner_root, entity, body, state, flags_address, flags;
    uint32 link, camera, event_camera, type, mode, side, moving, value;
    uint32 snapshot[4], forward[4], lateral[4];
    MATRIX matrix;
    SVECTOR angles;
    sint32 selection, axis, distance, half_distance;
    uint32 active;
    FUNCTION_MARKER(0x800382B0u, "SCUS_942.40");
    owner_index = r_u32(0x801169D4u);
    owner_root = r_u32(0x80115CCCu);
    entity = r_u32(owner_root + 76u * owner_index + 52u);
    if (!entity)
        return;
    body = r_u32(entity + 12u);
    if (!body)
        return;
    state = r_u32(body + 408u);
    if (!state)
        return;
    active = sub_8001C960(0);
    selection = sub_8001C9A0();
    camera = r_u32(0x80115D84u);
    value = r_u32(camera + 0x94Cu);
    r_u32(camera + 0x984u);
    if (value)
    {
        axis = (sint32)r_u32(camera + 0x988u);
        r_u32(camera + 0x98Cu);
        r_u32(camera + 0x990u);
    }
    else
    {
        /* sf-controller-direction-required-yaw repair */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 800382B0: camera orientation has no yaw\n"));
        abort();
    }
    angles.vx = 0;
    angles.vy = (sint16)axis;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &matrix);
    forward[0] = (uint32)(sint32)matrix.m[0][2];
    matrix.m[0][1] = (sint16)(0u - (uint32)matrix.m[0][1]);
    matrix.m[1][2] = (sint16)(0u - (uint32)matrix.m[1][2]);
    matrix.m[1][0] = (sint16)(0u - (uint32)matrix.m[1][0]);
    matrix.m[2][1] = (sint16)(0u - (uint32)matrix.m[2][1]);
    forward[1] = (uint32)(sint32)matrix.m[1][2];
    forward[2] = (uint32)(sint32)matrix.m[2][2];
    lateral[0] = forward[2];
    lateral[1] = 0u;
    lateral[2] = 0u - forward[0];
    /* sf-controller-direction-fourth-words repair */
    forward[3] = 0;
    lateral[3] = 0;
    if ((selection == 7 || selection == 5) && (r_u32(first + 16u) || r_u32(first + 20u) || r_u32(first + 24u) || r_u32(second + 16u) || r_u32(second + 20u) || r_u32(second + 24u) || r_u32(third + 16u) || r_u32(third + 20u) || r_u32(third + 24u)))
        selection = 0;
    flags_address = r_u32(entity + 16u);
    if (r_u8(flags_address + 8u) == 4u)
        goto finish;
    if (r_u32(flags_address) & 0x1000u)
        goto finish;
    body = r_u32(entity + 12u);
    if (body)
    {
        link = r_u32(body + 416u);
        if (link && r_u32(link) == 1u)
            goto finish;
    }
    if (selection == 5)
        goto clear_direction;
    if (selection == 7)
        goto finish;
    flags_address = r_u32(entity + 16u);
    type = r_u8(flags_address + 8u);
    if ((type - 1u) >= 2u && type != 9u)
    {
        if ((uint8)active)
            goto set_forward;
        goto clear_direction;
    }
    if ((uint8)active && r_u32(state + 60u) == 5u)
    {
        flags = r_u32(flags_address);
        if ((flags & 2u) && type != 9u && !(flags & 0x400u))
        {
            value = r_u32(second);
            if (value)
                w_u32(state + 60u, (sint32)value > 0 ? 9u : 8u);
        }
    }
    if (r_u32(a1 + 348u) >= 2u && (uint8)sub_8001C960(2))
    {
        snapshot[0] = r_u32(state + 24u);
        snapshot[2] = r_u32(state + 32u);
        w_u32(state + 44u, 0u - snapshot[0]);
        snapshot[1] = r_u32(state + 28u);
        w_u32(state + 52u, 0u - snapshot[2]);
        w_u32(state + 48u, 0u - snapshot[1]);
        goto finish;
    }
    if ((uint8)sub_8001C960(6) || (uint8)sub_8001C960(7) || (uint8)sub_8001C960(8) || (uint8)sub_8001C960(9))
    {
        mode = sf_382b0_mode(entity);
        moving = mode == 5u || (mode - 8u) < 2u;
        if (!moving)
            moving = (r_u32(r_u32(entity + 16u)) >> 1) & 1u;
        if (moving && !r_u32(first) && !r_u32(first + 4u) && !r_u32(first + 8u))
            goto set_forward;
    }
    if ((uint8)sub_8001C9D8(1))
        goto copy_or_keep;
    value = sub_80020714();
    owner_index = r_u32(0x801169D4u);
    owner_root = r_u32(0x80115CCCu);
    if (value != r_u32(owner_root + 76u * owner_index + 52u))
        goto copy_or_keep;
    if (!(uint8)active || r_u32(a1 + 360u) == 3u)
        goto clear_direction;
    side = r_u32(a1 + 356u);
    if (side)
    {
        flags_address = r_u32(entity + 16u);
        if (r_u8(flags_address + 8u) == 9u || (r_u32(flags_address) & 0x400u))
        {
            if (side == 2u)
            {
                w_u32(state + 44u, 0u - lateral[0]);
                w_u32(state + 48u, 0u - lateral[1]);
                w_u32(state + 52u, 0u - lateral[2]);
                goto finish;
            }
            if (side == 3u)
            {
                sf_382b0_publish_direction(state, lateral);
                goto finish;
            }
            goto copy_direction;
        }
        mode = sf_382b0_mode(entity);
        if (mode != 5u && (mode - 8u) >= 2u)
            goto copy_direction;
    }
    else
    {
        mode = sf_382b0_mode(entity);
        moving = mode == 5u || (mode - 8u) < 2u;
        if (!moving)
            moving = (r_u32(r_u32(entity + 16u)) >> 1) & 1u;
        if (moving)
        {
            flags_address = r_u32(entity + 16u);
            if (r_u8(flags_address + 8u) != 9u && !(r_u32(flags_address) & 0x400u))
                goto set_forward;
        }
        if (!r_u32(third) && !r_u32(third + 4u) && !r_u32(third + 8u))
            goto finish;
    }
set_forward:
    sf_382b0_publish_direction(state, forward);
    goto finish;
copy_or_keep:
    if (!r_u32(state + 24u) && !r_u32(state + 28u) && !r_u32(state + 32u))
        goto finish;
copy_direction:
    snapshot[0] = r_u32(state + 24u);
    snapshot[1] = r_u32(state + 28u);
    snapshot[2] = r_u32(state + 32u);
    snapshot[3] = r_u32(state + 36u);
    w_u32(state + 44u, snapshot[0]);
    w_u32(state + 48u, snapshot[1]);
    w_u32(state + 52u, snapshot[2]);
    w_u32(state + 56u, snapshot[3]);
    goto finish;
clear_direction:
    w_u32(state + 44u, 0u);
    w_u32(state + 48u, 0u);
    w_u32(state + 52u, 0u);
finish:
    if (r_u32(a1 + 348u) == 3u)
    {
        selection = 7;
        sf_382b0_publish_direction(state, forward);
    }
    if (r_u32(a1 + 348u) >= 2u && ((uint8)active || (uint8)sub_8001C960(2)))
    {
        distance = (sint32)sf_camera_profile_value_native();
        half_distance = distance >> 1;
        if (distance < 0)
            half_distance = (sint32)(0u - (uint32)((sint32)(0u - (uint32)distance) >> 1));
        camera = r_u32(0x80115D84u);
        w_u8(camera + 0xD40u, 0u);
        event_camera = r_u32(0x80115D84u);
        w_u32(camera + 0xD1Cu, (uint32)half_distance);
        sub_80018994((sint32)event_camera, 1, 5, 1);
    }
    sub_8001C9C8(selection);
}

// FUNCTION_MARKER 0x8005805Cu 0x8005805c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint32 sf_5805c_profile_offset(uint32 row)
{
    uint32 kind = r_u8(row + 36), flags;
    if (kind)
        return 32 * kind;
    flags = r_u32(row + 36) & 0x3000;
    return flags == 0x1000 ? 608 : flags == 0x2000 ? 640 : 0;
}

sint32 sub_8005805C(sint32 input_actor)
{
    uint32 actor = (uint32)input_actor, state, lookup, auxiliary, graph, table, row;
    uint32 offset, flags, value, type_index, types, model, transform, parent, result;
    uint32 position[3], action;
    sint32 identity, type, parent_index;
    uint16 health, level;
    FUNCTION_MARKER(0x8005805Cu, "SCUS_942.40");
    state = r_u32(actor + 28);
    w_u8(actor + 34, 2);
    w_u8(state + 67, 255);
    w_u8(state + 73, 255);
    w_u8(state + 76, 20);
    w_u16(state + 44, 2400);
    w_u32(state + 32, 0);
    w_u8(state + 68, 0);
    w_u32(state + 8, 0);
    w_u32(state + 4, 0);
    w_u32(state, 0);
    w_u8(state + 70, 5);
    identity = r_s16(actor + 2);
    lookup = sf_path_record_native_guest(identity, &auxiliary, 0x80116798);
    graph = r_u32(0x80116798);
    action = 99;
    if (graph)
    {
        /* sf-actor-init-required-path-auxiliary repair */
        if (!lookup)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8005805C: path auxiliary missing for %d\n", identity));
            abort();
        }
        action = (sint32)auxiliary < 0 ? 2 : (sint32)auxiliary >= 99 ? 98 : auxiliary;
    }
    w_u8(state + 72, 0);
    w_u16(state + 52, 100);
    w_u16(state + 54, 0);
    w_u8(state + 74, 0);
    w_u8(state + 83, 0);
    w_u8(state + 84, 0);
    w_u8(state + 71, action);
    w_u8(state + 82, r_s16(0x80130C88) >= 7);
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    offset = sf_5805c_profile_offset(table + 76u * (uint32)identity);
    value = r_u8(0x8010C38D + offset);
    w_u8(state + 65, 0);
    w_u32(state + 36, 0);
    w_u16(state + 56, value);
    identity = r_s16(actor + 2);
    value = r_u32(0x80116AB0);
    if ((uint32)identity != value)
    {
        table = r_u32(0x80115CCC);
        value = r_u32(table + 76u * (uint32)identity + 36) & 0x4000;
    }
    else
        value = 1;
    if (value)
    {
        health = 600;
        if (identity != 666)
        {
            table = r_u32(0x80115CCC);
            type_index = r_u32(table + 76u * (uint32)identity);
            types = r_u32(0x80116B98);
            if (r_s16(types + 20u * type_index) == 2)
                health = 2400;
        }
        w_u16(r_u32(actor + 24) + 6, health);
    }
    flags = r_u32(state + 32);
    w_u8(state + 69, 0);
    w_u16(state + 48, 0);
    w_u8(state + 66, 0);
    w_u32(state + 32, flags | 0x800);
    sub_800658F4(input_actor);
    graph = r_u32(0x80116798);
    position[0] = (uint32)(sint32)r_s16(graph);
    position[1] = (uint32)(sint32)r_s16(graph + 2);
    position[2] = (uint32)(sint32)r_s16(graph + 4);
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    w_u32(table + 76u * (uint32)identity + 24, position[0]);
    identity = r_s16(actor + 2);
    w_u32(table + 76u * (uint32)identity + 28, 0u - position[1]);
    identity = r_s16(actor + 2);
    w_u32(table + 76u * (uint32)identity + 32, position[2]);
    transform = r_u32(r_u32(actor + 8) + 12);
    if (r_u32(transform + 32))
        sf_model_set_position_native(transform, 0, position);
    else
    {
        w_u32(transform + 20, position[0]);
        transform = r_u32(r_u32(actor + 8) + 12);
        w_u32(transform + 24, 0u - position[1]);
        transform = r_u32(r_u32(actor + 8) + 12);
        w_u32(transform + 28, position[2]);
    }
    sub_800C777C(r_u32(r_u32(actor + 8) + 12));
    graph = r_u32(0x80116798);
    w_u16(state + 50, position[1]);
    w_u8(state + 75, r_u8(graph + 6) >> 4);
    model = r_u32(actor + 8);
    value = r_u8(model + 11);
    w_u8(model + 11, value & 0xDF);
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    row = table + 76u * (uint32)identity;
    value = r_u32(row + 36) & 0x8000;
    if (value && identity != 666)
    {
        type_index = r_u32(row);
        types = r_u32(0x80116B98);
        if (r_s16(types + 20u * type_index) == 92)
            value = 0;
    }
    flags = r_u8(actor + 35);
    w_u8(actor + 35, value ? flags | 2 : flags & 0xFD);
    w_u8(state + 80, randPSX() | 0xC0);
    identity = r_s16(actor + 2);
    type = 666;
    if (identity != 666)
    {
        table = r_u32(0x80115CCC);
        type_index = r_u32(table + 76u * (uint32)identity);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20u * type_index);
    }
    if (type != 60)
    {
        table = r_u32(0x80115CCC);
        offset = sf_5805c_profile_offset(table + 76u * (uint32)identity);
        sub_80023214(input_actor, (r_u32(0x8010C390 + offset) >> 3) & 7);
    }
    w_u32(state + 60, 0);
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    parent_index = r_s32(table + 76u * (uint32)identity + 48);
    if (parent_index >= 0)
    {
        parent = r_u32(table + 76u * (uint32)parent_index + 52);
        if (parent)
        {
            identity = r_s16(parent + 2);
            type = 666;
            if (identity != 666)
            {
                type_index = r_u32(table + 76u * (uint32)identity);
                types = r_u32(0x80116B98);
                type = r_s16(types + 20u * type_index);
            }
            if (type == 46)
            {
                flags = r_u32(state + 32);
                w_u8(state + 71, 0);
                w_u8(state + 82, 12);
                w_u32(state + 32, flags | 8);
            }
            else if (r_u8(r_u32(actor + 28) + 71) != 2 && (type == 55 || type == 44 || type == 61 || type == 33))
                w_u32(state + 32, r_u32(state + 32) | 0x1000000);
        }
    }
    action = r_u8(state + 71);
    if (action < 2)
    {
        flags = r_u32(state + 32);
        w_u8(state + 71, action + 98);
        w_u32(state + 32, flags | 1);
        sub_80059FCC(input_actor, 2, 1, 0);
        if (!(r_u8(r_u32(actor + 28) + 71) & 1) && !r_s16(0x80130C88) && !(r_u32(state + 32) & 8))
            w_u8(state + 82, 2);
    }
    else
    {
        if (action == 3)
        {
            w_u8(state + 71, 90);
            sub_80017FE4(r_s16(actor + 2));
        }
        if (r_u8(state + 71) == 4)
        {
            w_u8(state + 71, 91);
            sub_80017FF0(r_s16(actor + 2));
        }
        identity = r_s16(actor + 2);
        table = r_u32(0x80115CCC);
        value = (r_u32(table + 76u * (uint32)identity + 36) & 0x300) >> 8;
        if (value >= 2)
            sub_80059FCC(input_actor, value - 1, 1, 0);
    }
    level = r_u16(0x80130C88);
    if ((uint32)level - 11u < 2u)
    {
        identity = r_s16(actor + 2);
        result = 4u * (uint32)identity;
        if (identity == 666)
            return (sint32)result;
        table = r_u32(0x80115CCC);
        type_index = r_u32(table + 76u * (uint32)identity);
        types = r_u32(0x80116B98);
        if (r_s16(types + 20u * type_index) == 92)
            w_u8(state + 82, 10);
    }
    identity = r_s16(actor + 2);
    result = 4u * (uint32)identity;
    if (identity != 666)
    {
        table = r_u32(0x80115CCC);
        type_index = r_u32(table + 76u * (uint32)identity);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20u * type_index);
        result = 11;
        if (type == 101)
        {
            w_u8(state + 82, 11);
            result = 13;
            if (r_s16(0x80130C88) != 13)
            {
                result = r_u32(state + 32) | 0x28000000;
                w_u32(state + 32, result);
            }
        }
    }
    return (sint32)result;
}

static sint32 sf_362c4_shift(uint32 value)
{
    if ((sint32)value < 0)
        return (sint32)(0u - (uint32)((sint32)(0u - value) >> 12));
    return (sint32)value >> 12;
}

static sint32 sf_362c4_angle(uint32 value)
{
    if ((sint32)value >= 2049)
        return (sint32)(value - 4096u);
    if ((sint32)value < -2048)
        return (sint32)(value + 4096u);
    return (sint32)value;
}

sint32 sub_800362C4(uint32 a1)
{
    uint32 owner_index, entity, body, state, old_mode, mode, speed;
    uint32 value, kind, action, input_mode, transform, index, stop, gate;
    sint32 direction[4], basis[3], movement[4], angular_velocity[3], angle[3];
    sint32 first, second, third, dot, timer;
    SVECTOR rotation;
    MATRIX matrix;

    FUNCTION_MARKER(0x800362C4u, "SCUS_942.40");
    owner_index = r_u32(0x801169D4u);
    for (index = 0u; index < 4u; ++index)
        direction[index] = (sint32)r_u32(0x80011450u + 4u * index);
    entity = r_u32(r_u32(0x80115CCCu) + 76u * owner_index + 52u);
    if (!entity)
        return 0;
    body = r_u32(entity + 12u);
    if (!body)
        return 0;
    state = r_u32(body + 408u);
    if (!state)
        return 0;
    value = r_u32(body + 208u);
    old_mode = r_u32(state + 60u);
    angular_velocity[0] = sf_362c4_shift(value);
    angular_velocity[1] = sf_362c4_shift(r_u32(r_u32(entity + 12u) + 212u));
    angular_velocity[2] = sf_362c4_shift(r_u32(r_u32(entity + 12u) + 216u));
    for (index = 0u; index < 3u; ++index)
        angle[index] = sf_362c4_angle(r_u32(r_u32(entity + 12u) + 192u + 4u * index) + (uint32)angular_velocity[index]);
    rotation.vx = (sint16)(0u - (uint32)angle[0]);
    rotation.vy = (sint16)angle[1];
    rotation.vz = (sint16)(0u - (uint32)angle[2]);
    rotation.pad = 0;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.m[0][1] = (sint16)(0 - (uint16)matrix.m[0][1]);
    matrix.m[1][2] = (sint16)(0 - (uint16)matrix.m[1][2]);
    matrix.m[1][0] = (sint16)(0 - (uint16)matrix.m[1][0]);
    matrix.m[2][1] = (sint16)(0 - (uint16)matrix.m[2][1]);
    basis[0] = matrix.m[0][2];
    basis[1] = matrix.m[1][2];
    basis[2] = matrix.m[2][2];
    input_mode = (uint32)sub_8001C960(0);
    stop = (uint8)sub_80035524();
    if (stop)
    {
        direction[0] = direction[1] = direction[2] = 0;
        sf_actor_motion_mode_native(entity, direction, 5);
        /* define only the originally unproduced stopped-motion word */
        w_u32(state + 8u, 0u);
        w_u32(state + 12u, 0u);
        w_u32(state + 16u, 0u);
        w_u32(state + 20u, 0u);
        sub_80028F3C(r_s16(entity + 2u), 4);
        return 1;
    }
    for (index = 0u; index < 4u; ++index)
        movement[index] = (sint32)r_u32(a1 + 116u + 4u * index);
    if (r_u32(a1 + 116u) || r_u32(a1 + 120u) || r_u32(a1 + 124u))
    {
        sf_controller_vector_guest_native(a1 + 116u, direction, 1);
        speed = r_u32(a1 + 132u);
    }
    else
    {
        speed = 0u;
        direction[0] = direction[1] = direction[2] = 0;
    }
    action = r_u32(a1 + 360u);
    mode = 5u;
    if (action == 3u || (action == 4u && !movement[0] && !movement[1] && !movement[2]))
    {
        if (old_mode == 5u || old_mode - 8u < 2u)
        {
            speed = 0u;
            direction[0] = direction[1] = direction[2] = 0;
            movement[0] = movement[1] = movement[2] = 0;
        }
        else
        {
            speed = 4096u;
            direction[0] = r_s16(r_u32(r_u32(entity + 8u) + 12u) + 4u);
            direction[1] = r_s16(r_u32(r_u32(entity + 8u) + 12u) + 10u);
            direction[2] = r_s16(r_u32(r_u32(entity + 8u) + 12u) + 16u);
            direction[1] = -direction[1];
            sf_controller_vector_native(movement, direction, 0);
        }
        mode = old_mode;
        goto publish;
    }
    if ((uint8)sub_8001C960(8))
        goto publish;
    value = r_u32(r_u32(r_u32(entity + 12u) + 416u));
    if (value == 1u && r_u8(r_u32(entity + 16u) + 8u) != 8u)
        goto publish;
    kind = r_u8(r_u32(entity + 16u) + 8u);
    if (kind == 4u || kind == 10u || kind == 12u || (!direction[0] && !direction[1] && !direction[2]))
        goto publish;
    kind = r_u8(r_u32(entity + 16u) + 8u);
    if (kind == 8u)
    {
        value = (uint32)movement[2];
        if ((sint32)value < 0)
            value = 0u - value;
        mode = (sint32)value < 3850 ? 6u : 5u;
        goto publish;
    }
    if (kind - 1u >= 2u && kind != 9u)
        goto publish;
    first = sub_800C6D4C(basis[0], direction[0]);
    second = sub_800C6D4C(basis[1], direction[1]);
    third = sub_800C6D4C(basis[2], direction[2]);
    dot = (sint32)((uint32)first + (uint32)second + (uint32)third);
    if (r_u32(a1 + 348u) >= 2u)
        dot = (sint32)(0u - (uint32)dot);
    gate = dot < 3548;
    if (old_mode == 5u || old_mode - 8u < 2u)
    {
        if ((uint8)input_mode)
        {
            if (r_u32(a1 + 356u))
                goto select_mode;
            gate = (uint32)movement[2] + 2633u < 0x1493u;
        }
        if (gate)
            goto publish;
    }
select_mode:
    if (r_u32(a1 + 344u) >= 2u)
    {
        if (r_u32(a1 + 348u) < 2u)
            goto publish;
    }
    else if (r_u32(a1 + 348u) >= 2u)
        goto publish;
    mode = r_u32(a1 + 348u) < 2u ? 7u : 6u;
publish:
    gate = mode == 6u && r_u32(a1 + 348u) < 2u;
    if (!gate && mode == 7u)
    {
        transform = r_u32(entity + 16u);
        gate = r_u8(transform + 8u) == 2u;
        if (!gate)
            gate = (r_u32(transform) & 0x100000u) != 0u;
    }
    if (gate && (r_u32(r_u32(entity + 12u) + 404u) & 8u))
        mode = 5u;
    sf_actor_motion_mode_native(entity, direction, (sint32)mode);
    sub_80028F3C(r_s16(entity + 2u), 4);
    w_u32(state + 40u, speed);
    w_u32(state + 8u, (uint32)movement[0]);
    w_u32(state + 12u, (uint32)movement[1]);
    w_u32(state + 16u, (uint32)movement[2]);
    w_u32(state + 20u, (uint32)movement[3]);
    if (mode == 7u)
        w_u32(a1 + 380u, 10u);
    else
    {
        timer = (sint32)r_u32(a1 + 380u);
        w_u32(a1 + 380u, timer > 0 ? (uint32)timer - 1u : 0u);
    }
    return 1;
}

// FUNCTION_MARKER 0x80025DFCu 0x80025dfc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80025DFC(uint32 entity, uint32 event)
{
    FUNCTION_MARKER(0x80025DFCu, "SCUS_942.40");
    sint16 identity = r_s16(entity + 2u);
    uint32 current = r_u32(0x80116AB0u);
    uint32 profile;
    uint32 controller;
    uint32 flags;
    uint32 available;
    uint32 reserve;
    uint32 offset;
    uint32 mode;
    uint32 value;
    if ((uint32)(sint32)identity == current)
        profile = r_u32(0x80115FB8u);
    else
    {
        uint32 row = r_u32(0x80115CCCu) + 76u * (uint32)(sint32)identity;
        profile = r_u8(row + 36u);
        if (!profile)
        {
            value = r_u32(row + 36u) & 0x3000u;
            profile = value == 0x1000u ? 19u : value == 0x2000u ? 20u : 0u;
        }
    }
    controller = r_u32(entity + 16u);
    if (!(r_u32(controller + 4u) & 0x10u))
    {
        flags = r_u32(controller);
        if ((flags & 0x01080000u) || (r_u8(controller + 8u) == 8u && (!(flags & 0x200000u) || profile - 19u < 2u)))
        {
            if (event == 8u)
                sub_80046A74((sint32)entity, 0u);
            return;
        }
    }
    sf_profile_counts_native(profile, &available, &reserve);
    if (event == 8u)
    {
        w_u8(0x80127D98u, 1u);
        if (profile == 21u)
        {
            uint8 enabled;
            if (r_u32(0x8012F9B8u))
            {
                sub_80028F3C(r_s16(entity + 2u), 44);
                enabled = 0u;
            }
            else
            {
                sub_80028F3C(r_s16(entity + 2u), 43);
                enabled = 1u;
            }
            sub_80024190(enabled);
        }
        if (profile == 14u)
        {
            sub_80046A74((sint32)entity, 0u);
            return;
        }
        if (profile == 18u)
        {
            sub_80028F3C(r_s16(entity + 2u), 13);
            return;
        }
        flags = r_u32(r_u32(entity + 16u));
        if (flags & 0x01001400u)
            goto clear_count;
        if (profile - 19u < 2u)
        {
            uint32 buffer = r_u32(0x801169D8u);
            if (r_u8(buffer) && available && !(flags & 0x800u))
            {
                w_u32(buffer + 4u, profile);
                sub_80028F3C(r_s16(entity + 2u), 59);
                sub_80046584((sint32)entity);
                return;
            }
        }
        mode = (r_u32(0x8010C390u + 32u * profile) >> 8) & 7u;
        if (mode != 1u || !available)
            goto clear_count;
        value = r_u32(0x80127D9Cu);
        if ((sint32)value >= 3)
            goto clear_count;
        w_u32(0x80127D9Cu, value + 100u);
        goto send_action;
    }
    if (event != 7u)
        return;
    if (profile - 19u < 2u)
    {
        if (available && r_u8(0x80127D98u) && r_u8(r_u32(0x801169D8u)))
        {
            value = r_u32(0x80116A88u);
            w_u8(0x80127D98u, 0u);
            w_u32(0x80127DA0u, value);
        }
        if (r_u32(0x80116938u))
            w_u32(0x80116938u, 0u);
        return;
    }
    if (profile == 21u)
        return;
    if (profile == 18u && r_u32(0x80115E80u) != 4u)
    {
        sub_80028F3C(r_s16(entity + 2u), 61);
        return;
    }
    if (profile - 24u < 2u)
    {
        sub_80090490();
        return;
    }
    if (profile == 23u)
    {
        sub_8008D634();
        return;
    }
    if (!r_u32(0x80115E80u))
    {
        controller = r_u32(entity + 16u);
        flags = r_u32(controller);
        if (!(flags & 0x100u))
        {
            sub_80028F3C(r_s16(entity + 2u), 43);
            controller = r_u32(entity + 16u);
            w_u8(0x80116A94u, 1u);
            if (r_u8(controller + 8u) == 8u)
                sub_80025D04(r_s16(entity + 2u));
            return;
        }
        if ((flags & 0x120u) == 0x100u && !(r_u32(controller + 4u) & 0x10u))
        {
            if (r_u8(controller + 8u) == 8u)
                sub_80025D04(r_s16(entity + 2u));
            return;
        }
    }
    if (profile == 14u && r_s16(0x80116AE6u) != 3)
    {
        sub_80046A74((sint32)entity, 1u);
        return;
    }
    offset = profile << 5;
    flags = r_u32(0x8010C390u + offset);
    mode = (flags >> 8) & 7u;
    if (mode - 1u < 2u)
    {
        value = (flags >> 3) & 7u;
        if (value == 1u)
            sub_80028F3C(r_s16(entity + 2u), 59);
        else if (value == 2u)
            sub_80028F3C(r_s16(entity + 2u), 60);
    }
    value = r_u32(0x8010C398u + offset);
    if ((uint8)sub_80016AE0(r_s32(0x80127DA0u), (value >> 26) & 31u))
    {
        mode = (r_u32(0x8010C390u + offset) >> 8) & 7u;
        if ((!mode && r_u8(0x80127D98u)) || mode - 1u < 2u)
        {
            value = r_u32(0x80116A88u);
            w_u8(0x80127D98u, 0u);
            w_u32(0x80127DA0u, value);
            if (available)
            {
                uint32 model;
                uint32 colour;
                w_u32(0x80127D9Cu, r_u32(0x80127D9Cu) + 1u);
                sub_80046584((sint32)entity);
                current = r_u32(0x80115FB8u);
                model = r_u32(entity + 8u);
                colour = r_u32(0x8010C3A0u + 32u * current);
                sub_800CCC8C(model, 3, colour);
                if (r_u32(0x80115E80u))
                    sub_80030684();
                else if (sub_8003352C((sint32)entity, 1u))
                {
                    sint16 selected = r_s16(r_u32(entity + 20u));
                    uint32 objects = r_u32(0x80115CCCu);
                    uint32 callback = r_u32(0x80116B0Cu);
                    uint32 target = r_u32(objects + 76u * (uint32)(sint32)selected + 52u);
                    uint32 auxiliary;
                    uint32 distance;
                    sint16 reason;
                    sint16 sender;
                    sint16 receiver;
                    if (callback)
                        sf_actor_pair_callback_native(callback, r_s16(target + 2u), 0u);
                    auxiliary = r_u32(target + 28u);
                    if (auxiliary)
                        distance = (uint32)(sint32)r_s16(auxiliary + 44u);
                    else
                    {
                        uint32 position[3];
                        uint32 body;
                        position[0] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 20u);
                        position[1] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 24u);
                        position[2] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 28u);
                        position[1] = 0u - position[1];
                        body = r_u32(entity + 12u);
                        sf_spatial_distance_native_guest(position, body, &distance);
                    }
                    reason = (sint16)sub_80046A3C((sint32)profile);
                    sender = r_s16(entity + 2u);
                    receiver = r_s16(target + 2u);
                    if ((sint32)distance < 961)
                        value = r_u32(0x8010C398u + offset) >> 6;
                    else
                        value = r_u16(0x8010C39Au + offset);
                    sub_80069CB0(sender, sender, receiver, (sint16)(value & 1023u), (uint16)reason);
                    w_u32(0x80116938u, r_u32(0x80116938u) + 1u);
                }
                else
                    w_u32(0x80116938u, 0u);
                if (profile - 19u >= 2u)
                    sub_80046550((sint16)r_u32(0x80116AB0u), (sint16)profile);
            }
            else if (r_s32(0x80127D9Cu) >= 101)
                w_u32(0x80127D9Cu, 0u);
            else if (reserve && r_u8(r_u32(entity + 16u) + 8u) != 8u)
                sub_80046584((sint32)entity);
            else
                sub_8006BC98(1, 18u, 0, 0u);
        }
    }
    value = r_u32(0x80127D9Cu);
    if (value - 101u < 2u)
        goto send_action;
    if ((sint32)value >= 103)
        goto clear_count;
    return;

send_action:
    identity = r_s16(entity + 2u);
    sub_80015364(7u, 4u, identity, identity, 0, 0, 0, 0);
    return;

clear_count:
    w_u32(0x80127D9Cu, 0u);
}

// FUNCTION_MARKER 0x8014D7ACu 0x8014d7ac
static void sf_init_upload_words_native(uint32 first, uint32 second, uint32 pixels)
{
    PSX_RECT rectangle;
    uint32 bytes;
    rectangle.x = (sint16)first;
    rectangle.y = (sint16)(first >> 16);
    rectangle.w = (sint16)second;
    rectangle.h = (sint16)(second >> 16);
    bytes = rectangle.w > 0 && rectangle.h > 0 ? 2u * (uint32)rectangle.w * (uint32)rectangle.h : 0;
    LoadImagePSX(&rectangle, psx_addr(pixels, bytes));
}

sint32 sub_8014D7AC(sint32 phase)
{
    uint32 callback = 0, bundle, data, cursor, mask, index, slot, rectangle, dimensions;
    uint32 source, destination, first, second, stage_config, count, packets, result;
    sint32 stage, depth, width;
    char path[32], scratch[80];
    FUNCTION_MARKER(0x8014D7AC, "FULL.INIT.OVL");
    sub_8001FCC4();
    sub_80084698(1);
    sub_8003B320();
    sub_800CAED0(0x8012D78C, 400);
    sub_80016020(1);
    sub_800CA750();
    stage = r_s16(0x80130C88);
    result = r_u32(0x80154648 + 4u * (uint32)stage);
    w_u32(0x80115C80, 0);
    w_u32(0x801168D4, result);
    if (phase == 1)
    {
        sub_8014D270(0x8014C290);
        sub_8014D270(0x8014C2A4);
        w_u32(0x80116900, 0x800982FC);
        w_u32(0x80116910, 0x80116900);
        sub_801539A0(1);
        sub_800BEB64(1);
        sub_8006B618();
        w_u32(0x80115CD0, sub_800DE4F8());
    }
    else if (phase == 3)
    {
        if (!r_u32(0x80115CD4))
            sub_800DDC34(1, 0, 0x8014C284, 1133);
        sub_8014C834();
        sub_8006BC98(3, 0, 0, 0);
        sub_800DE4EC(r_u32(0x80115CD4));
        sub_80082358();
        w_u8(0x80116962, 1);
    }
    else
    {
        source = r_u32(0x80102D1C + 4u * (uint32)stage);
        sf_sprintf_one_string_native(scratch, 0x8014C2C0, source);
        sf_fog_load_text_native(scratch);
        source = r_u32(0x801545F4 + 4u * (uint32)r_s16(0x80130C88));
        sf_sprintf_one_string_native(scratch, 0x8014C22C, source);
        sub_80015A00(scratch, 0x80146630, 1);
        sub_8014D5A0();
        sub_800DE4EC(r_u32(0x80115CD0));
        sub_8014D744(r_u32(0x80115CD0));
        source = r_u32(0x80102D1C + 4u * (uint32)r_s16(0x80130C88));
        sf_sprintf_one_string_native(path, 0x8014C2D0, source);
        sf_sound_bank_load_text_native(path, 0);
        sub_8006BC98(3, 0, 0, 0);
        sf_periodic_callback_native(0x8014D3A8, 3, &callback);
        sub_80152D6C();
        source = r_u32(0x80102D1C + 4u * (uint32)r_s16(0x80130C88));
        sf_sprintf_one_string_native(path, 0x8014C2E0, source);
        /* sf-init-level-archive-output-errors repair */
        if (sf_archive_open_text_native(path, 0, &bundle))
        {
            sub_800DDC34(1, 0, 0x8014C284, 1224);
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8014D7AC: required archive did not load: %s\n", path));
            abort();
        }
        cursor = r_u32(bundle);
        mask = r_u32(cursor);
        for (index = 0; index < 32; ++index)
        {
            rectangle = r_u32(0x8014C2F0);
            dimensions = r_u32(0x8014C2F4);
            if (mask & 1)
            {
                slot = (index & 15) < 6 ? index + 6 : index;
                rectangle = ((slot & 15) << 6) | (slot < 16 ? 0u : 256u << 16);
                sf_init_upload_words_native(rectangle, dimensions, cursor);
                DrawSync(0);
                cursor += 0x8000;
                w_u8(0x80127CA8 + index, 1);
            }
            mask >>= 1;
        }
        rectangle = r_u32(0x8014C2F8);
        dimensions = r_u32(0x8014C2FC);
        sf_init_upload_words_native(rectangle, dimensions, cursor);
        DrawSync(0);
        sf_archive_close_native(&bundle);
        source = r_u32(0x80102D1C + 4u * (uint32)r_s16(0x80130C88));
        sf_sprintf_one_string_native(path, 0x8014C300, source);
        if (sf_archive_open_text_native(path, 0, &bundle))
        {
            sub_800DDC34(1, 0, 0x8014C284, 1269);
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8014D7AC: required archive did not load: %s\n", path));
            abort();
        }
        data = r_u32(bundle);
        destination = data + r_u32(data + 44);
        w_u32(0x80116B94, destination);
        sub_800C6E48(destination, data, 46);
        destination = r_u32(0x80116B94);
        w_u32(destination + 48, data);
        source = r_u32(data + 16);
        w_u32(0x80116AF4, data + r_u32(destination + 104));
        sub_800C6E48(0x8012F148, data + source, 512);
        first = (uint32)r_s16(0x8012F196);
        second = (uint32)r_s16(0x8012F198);
        w_u32(0x80116A60, 0x8012F148);
        sub_800CD808((sint32)first, (sint32)second);
        stage = r_s16(0x80130C88);
        width = 392;
        if (stage == 6 || (uint16)(stage - 11) < 2 || stage == 13)
            width = 456;
        sub_800CD818((sint16)width);
        w_u32(0x80116958, data + r_u32(data));
        first = r_u32(data + 4);
        second = r_u32(data + 8);
        w_u32(0x801169C8, 0x80116958);
        if (first != second)
        {
            w_u32(0x80116A68, data + first);
            w_u32(0x80116AD0, 0x80116A68);
            sub_801539A0(0);
        }
        destination = r_u32(0x80116B94);
        first = r_u32(destination + 48);
        second = r_u32(destination);
        result = first + second;
        w_u32(0x80115CD4, result);
        sub_800DE4A4((sint32)result);
    }
    stage_config = r_u32(0x80116A60);
    depth = r_s16(stage_config + 2);
    if (!depth)
        depth = 2047;
    sub_800CB5B8((sint16)depth, r_u8(stage_config + 1));
    if (phase != 1)
    {
        if (phase == 3)
            sub_8014D744(r_u32(0x80115CD4));
        sub_8014C500(phase != 3);
        sub_800DE4A4((sint32)r_u32(0x80116B18));
        sub_8014D744(r_u32(0x80116B18));
        sub_8004BBB0();
        sub_80150FBC();
        sub_80056588();
        sub_80032730();
        sub_80152EEC(r_u8(r_u32(0x80116A60) + 11), phase != 3);
        sub_8015421C();
        sub_80068704();
        sub_80056548();
        sub_8008BD14();
        if (phase == 3)
            sub_80080580();
        w_u16(0x80116946, r_u32(r_u32(0x80116A60) + 140));
        sub_80073E48();
        w_u32(0x80116A88, 0);
        sub_800167EC();
        sub_8014D118();
        sub_8014CC70();
        sub_80017390();
        sub_8006E064();
        w_u8(0x80116B25, 0);
        w_u8(0x801168D8, 0);
        sub_8007E6A8();
        sub_8008BB2C();
        index = r_u32(0x80116AB0);
        source = r_u32(0x80115CCC);
        sub_800201A8(1, r_u32(source + 76u * index + 52));
        sub_800201F0();
        w_u8(0x80116A95, 0);
        w_u8(0x80116B24, 0);
        w_u32(0x80116B4C, 0xFFFFFFFF);
        sub_80015364(1, 5, 65534, 65534, 0, 0, 0, 0);
    }
    if (callback)
    {
        sub_8014D4F4(100);
        sub_800D89D8(callback);
        callback = 0;
    }
    sub_80016094();
    if (phase == 1)
        goto restore_memory;
    sub_8014E0CC(phase);
    sub_80016F90(3);
    first = r_u8(0x80116AF0);
    if (phase != 3 && !first)
    {
        sub_800C8A9C(0x800173EC, 2, 0);
        goto after_movie;
    }
    if (first)
        w_u8(0x80116962, 1);
    sub_800CA718();
    sub_800CA780(-1, 15, 0);
after_movie:
    if (phase == 3)
        goto restore_memory;
    source = r_u32(0x80116350);
    packets = r_u32(0x801164B0);
    count = (uint32)sub_800EC8A4(source);
    sub_800848D4(packets, (sint32)count);
    result = (uint32)sub_80085E04(r_u32(0x80116350), packets, 170, 98);
    w_u16(0x8015469C, result);
    sub_80086254((uint16)result, 1);
    result = sub_800862DC(r_u16(0x8015469C), 1);
    packets += 44u * result;
    index = r_u16(0x8015469C);
    w_u32(0x801164B0, packets);
    sub_80086E44((uint16)index, 0, 0, 0);
    sub_80016020(8);
    goto finish;
restore_memory:
    result = sub_800DE3FC();
    sub_800CB000((sint32)result);
    w_u16(0x8015469C, 0xFFFF);
finish:
    result = (uint32)sub_80044848(phase == 3);
    sub_800C7940(r_s16(0x80130C88));
    return (sint32)result;
}
