#include "game_draft.h"
#include "batch.h"
/* TODO Resolve exact missing SDK declarations and adapters */

extern sint32 sub_800454C4(uint32 index);

/* TODO Integrate guest pointer and missing SDK adapters before use */

static void sf_pickup_existing_text(char output[64], sint16 item, uint8 first_flag, uint8 second_flag)
{
    uint32 category, format, arguments[2];
    category = sub_8008B668(item, first_flag, second_flag);
    format = r_u32(0x80116154);
    arguments[0] = r_u32(0x8010DE20 + 4 * (uint32)(sint32)item);
    arguments[1] = category;
    sf_format_words_bounded_native(output, 64, format, arguments, 2);
}

static void sf_pickup_quantity_text(char output[64], sint16 count, sint16 item, uint8 first_flag, uint8 second_flag)
{
    uint32 category, format, arguments[4];
    category = sub_8008B668(item, first_flag, second_flag);
    format = r_u32(0x80116150);
    arguments[2] = count == 1 ? 0x80116140 : 0x80116378;
    arguments[3] = r_u32(0x80116170);
    arguments[0] = r_u32(0x8010DE20 + 4 * (uint32)(sint32)item);
    arguments[1] = category;
    sf_format_words_bounded_native(output, 64, format, arguments, 4);
}

static void sf_pickup_added_text(char output[64], sint32 count, sint16 item)
{
    uint32 format, arguments[3];
    format = r_u32(0x8011614C);
    arguments[1] = (uint16)(item - 18) < 2 && count != 1 ? 0x80116378 : 0x80116140;
    arguments[2] = r_u32(0x80116170);
    arguments[0] = r_u32(0x8010DE20 + 4 * (uint32)(sint32)item);
    sf_format_words_bounded_native(output, 64, format, arguments, 3);
}

sint32 sub_8008CF8C(sint8 collect_value)
{
    FUNCTION_MARKER(0x8008CF8C, "SCUS_942.40");
    char item_text[64], extra_text[64];
    uint32 player, body, index, row, table, actor, type_index, definitions;
    uint32 kind, check_kind, bits, format, arguments[1];
    sint32 identity, type, amount, target;
    sint16 item, quantity;
    uint8 collect = collect_value;
    uint8 any_changed = 0, any_removed = 0, remove, item_changed, extra_changed;
    uint8 first_flag, second_flag, variant;
    player = r_u32(0x80116B9C);
    if (r_s16(r_u32(player + 24) + 8) <= 0)
        return 0;
    index = r_u32(0x80116840) - 1;
    row = 0x80121738 + 8 * index;
    while ((sint32)index >= 0)
    {
        if (!collect)
        {
            if (r_s16(row + 6))
                goto next_item;
        }
        else
        {
            identity = r_s16(row);
            if (identity != -1)
            {
                table = r_u32(0x80115CCC);
                actor = r_u32(table + 76 * (uint32)identity + 52);
                if (r_u8(actor) & 0x20)
                    goto next_item;
            }
        }
        extra_changed = 0;
        identity = r_s16(row);
        item_changed = 0;
        if (identity == -1)
            type = -1;
        else if (identity == 666)
            type = 666;
        else
        {
            table = r_u32(0x80115CCC);
            type_index = r_u32(table + 76 * (uint32)identity);
            definitions = r_u32(0x80116B98);
            type = r_s16(definitions + 20 * type_index);
        }
        remove = 0;
        if (type == -1)
            remove = 1;
        else
        {
            identity = r_s16(row);
            table = r_u32(0x80115CCC);
            actor = r_u32(table + 76 * (uint32)identity + 52);
            if (r_u8(actor + 34) == 2 || type == 99)
                remove = 1;
        }
        kind = r_u8(row + 3);
        check_kind = kind == 2 ? 1 : kind;
        if (check_kind)
        {
            bits = r_u32(0x80115FBC + 4 * (check_kind >> 5));
            if (bits & (1u << (check_kind & 31)))
            {
                first_flag = check_kind - 19 >= 2;
                second_flag = check_kind - 6 >= 2;
                if (!(uint8)sub_800454C4(check_kind))
                {
                    amount = r_s16(row + 4);
                    item_changed = 1;
                    quantity = (sint16)sub_80045554(check_kind, amount);
                    item = r_s16(0x8010C39C + 32 * kind);
                    sf_pickup_quantity_text(item_text, quantity, item, first_flag, second_flag);
                }
                else
                {
                    item = r_s16(0x8010C39C + 32 * kind);
                    sf_pickup_existing_text(item_text, item, first_flag, second_flag);
                }
            }
            else
            {
                item_changed = 1;
                amount = r_s16(row + 4);
                sub_8004532C(check_kind, amount);
                amount = r_s16(row + 4);
                item = r_s16(0x8010C39C + 32 * kind);
                sf_pickup_added_text(item_text, amount, item);
                if (check_kind == 18)
                    sub_8006C620(130, 0, 1);
            }
            sf_item_message_native(item_text, kind);
        }
        variant = r_u8(row + 2);
        if (variant == 1)
        {
            player = r_u32(0x80116B9C);
            if (r_s16(r_u32(player + 24) + 6) < 600)
            {
                extra_changed = 1;
                sf_pickup_added_text(extra_text, 1, 24);
                player = r_u32(0x80116B9C);
                body = r_u32(player + 24);
                if (remove)
                {
                    amount = r_s16(body + 6) + 250;
                    if (amount >= 601)
                        amount = 600;
                    w_u16(body + 6, amount);
                }
                else
                    w_u16(body + 6, 600);
            }
            else
            {
                format = r_u32(0x80116158);
                arguments[0] = r_u32(0x8010DE80);
                sf_format_words_bounded_native(extra_text, sizeof(extra_text), format, arguments, 1);
            }
            sf_item_message_native(extra_text, 26);
        }
        else if (variant == 2)
        {
            if (r_s16(row) == -1)
                sub_800DDC34(1, 0, 0x80012D48, 883);
            identity = r_s16(row);
            table = r_u32(0x80115CCC);
            actor = r_u32(table + 76 * (uint32)identity + 52);
            identity = r_s16(actor + 2);
            target = r_s16(table + 76 * (uint32)identity + 48);
            extra_changed = 1;
            if (target == -1)
                sub_800DDC34(1, 0, 0x80012D48, 886);
            sf_pickup_added_text(extra_text, 1, 25);
            sub_8004532C(23, 0);
            if (target != -1)
            {
                identity = r_s16(row);
                sub_80015364(27, 5, identity, target, 0, 0, 0, 0);
            }
            sf_timed_text_native(extra_text, 0);
        }
        if (item_changed || extra_changed)
        {
            if (collect)
            {
                identity = r_s16(row);
                if (identity != -1)
                    sub_8008CB5C(identity);
            }
            any_changed = 1;
            if (!remove)
                goto next_item;
            any_removed = 1;
        }
        if (remove)
            sub_8008BFEC((sint32)index);
    next_item:
        row -= 8;
        --index;
    }
    if (any_removed)
        sub_8008CF34();
    return any_changed;
}

// FUNCTION_MARKER 0x800D7110u 0x800d7110
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800D7110(uint32 polygon, uint32 *cursor, uint32 ordering_table, uint32 depth_flags)
{
    uint32 budget, packet, uv[4], xy[4], rgb[4], uv02, uv13, xy02, xy13, rgb02, rgb13;
    uint32 uv_word0, uv_word1, children[2], child_uv[2][4], child_xy[2][4], child_rgb[2][4];
    uint32 index, vertex, head, old_head;
    FUNCTION_MARKER(0x800D7110, "SCUS_942.40");
    budget = sf_polygon_checked_add(depth_flags, -1, 0x800D715C);
    if (!(r_u8(polygon + 7) & 8))
        return;
    packet = *cursor;
    w_u8(polygon + 3, 0);
    uv[0] = r_u16(polygon + 12);
    uv[1] = r_u16(polygon + 24);
    uv[2] = r_u16(polygon + 36);
    uv[3] = r_u16(polygon + 48);
    uv02 = sf_polygon_midpoint_uv(uv[2], uv[0]);
    uv13 = sf_polygon_midpoint_uv(uv[1], uv[3]);
    uv_word0 = r_u32(polygon + 12);
    uv_word1 = r_u32(polygon + 24);
    children[0] = packet;
    children[1] = packet + 52;
    child_uv[0][0] = (uv_word0 & 0xFFFF0000) | uv[0];
    child_uv[0][1] = (uv_word1 & 0xFFFF0000) | uv[1];
    child_uv[0][2] = uv02;
    child_uv[0][3] = uv13;
    child_uv[1][0] = (uv_word0 & 0xFFFF0000) | uv02;
    child_uv[1][1] = (uv_word1 & 0xFFFF0000) | uv13;
    child_uv[1][2] = uv[2];
    child_uv[1][3] = uv[3];
    for (index = 0; index < 2; ++index)
        for (vertex = 0; vertex < 4; ++vertex)
            w_u32(children[index] + 12 + 12 * vertex, child_uv[index][vertex]);
    xy[0] = r_u32(polygon + 8);
    xy[1] = r_u32(polygon + 20);
    xy[2] = r_u32(polygon + 32);
    xy[3] = r_u32(polygon + 44);
    xy02 = sf_polygon_midpoint_xy(xy[2], xy[0]);
    xy13 = sf_polygon_midpoint_xy(xy[1], xy[3]);
    rgb[0] = r_u32(polygon + 4);
    rgb[1] = r_u32(polygon + 16);
    rgb[2] = r_u32(polygon + 28);
    rgb[3] = r_u32(polygon + 40);
    rgb02 = sf_polygon_midpoint_rgb(rgb[0], rgb[2]);
    rgb13 = sf_polygon_midpoint_rgb(rgb[1], rgb[3]);
    child_xy[0][0] = xy[0];
    child_xy[0][1] = xy[1];
    child_xy[0][2] = xy02;
    child_xy[0][3] = xy13;
    child_xy[1][0] = xy02;
    child_xy[1][1] = xy13;
    child_xy[1][2] = xy[2];
    child_xy[1][3] = xy[3];
    child_rgb[0][0] = (rgb[0] & 0xF7FFFFFF) | 0x08000000;
    child_rgb[0][1] = rgb[1];
    child_rgb[0][2] = rgb02;
    child_rgb[0][3] = rgb13;
    child_rgb[1][0] = (rgb02 & 0xF7FFFFFF) | 0x08000000;
    child_rgb[1][1] = rgb13;
    child_rgb[1][2] = rgb[2];
    child_rgb[1][3] = rgb[3];
    for (index = 0; index < 2; ++index)
    {
        for (vertex = 0; vertex < 4; ++vertex)
        {
            w_u32(packet + 4 + 12 * vertex, child_rgb[index][vertex]);
            w_u32(packet + 8 + 12 * vertex, child_xy[index][vertex]);
        }
        head = ordering_table + (r_u32(0x1F800010 + 4 * index) & 0xFFFC);
        old_head = r_u32(head);
        w_u32(packet, old_head);
        w_u8(packet + 3, 12);
        w_u32(head, packet);
        w_u8(head + 3, 0);
        packet += 52;
    }
    *cursor = packet;
    if (budget & 0xFF)
        for (index = 0; index < 2; ++index)
            sub_800D7110(children[index], cursor, ordering_table, budget);
}

static uint32 sf_motion_step_48f3c(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - (uint32)((sint32)(0u - value) >> 12u);
    return value >> 12u;
}

static uint32 sf_motion_angle_48f3c(uint32 value)
{
    if ((sint32)value > 2048)
        return value - 4096u;
    if ((sint32)value < -2048)
        return value + 4096u;
    return value;
}

// FUNCTION_MARKER 0x80048F3Cu 0x80048f3c
sint32 sub_80048F3C(sint32 a1, sint8 a2, sint8 a3)
{
    FUNCTION_MARKER(0x80048F3Cu, "SCUS_942.40");
    uint32 entity = (uint32)a1;
    uint32 body = r_u32(entity + 12u);
    uint32 reset[4];
    uint32 pose[4];
    uint32 delta[4];
    uint32 index;
    uint32 model;

    for (index = 0u; index < 4u; ++index)
        reset[index] = r_u32(0x80011F30u + index * 4u);
    if ((uint8)a2)
    {
        for (index = 0u; index < 4u; ++index)
            pose[index] = r_u32(body + 64u + index * 4u);
        for (index = 0u; index < 4u; ++index)
            delta[index] = r_u32(body + 80u + index * 4u);
        for (index = 0u; index < 4u; ++index)
            w_u32(body + 16u + index * 4u, delta[index]);
        if (delta[0] || delta[1] || delta[2])
        {
            for (index = 0u; index < 3u; ++index)
                pose[index] += sf_motion_step_48f3c(delta[index]);
            for (index = 0u; index < 4u; ++index)
                w_u32(body + 64u + index * 4u, pose[index]);
        }
        if (pose[0] != r_u32(body) || pose[1] != r_u32(body + 4u) || pose[2] != r_u32(body + 8u))
        {
            model = r_u32(entity + 8u);
            model = r_u32(model + 12u);
            sf_model_set_position_native(model, 0u, pose);
            for (index = 0u; index < 4u; ++index)
                w_u32(body + index * 4u, pose[index]);
        }
        for (index = 0u; index < 4u; ++index)
            w_u32(body + 80u + index * 4u, reset[index]);
    }
    if (!(uint8)a3)
        return 1;

    for (index = 0u; index < 4u; ++index)
        pose[index] = r_u32(body + 192u + index * 4u);
    for (index = 0u; index < 4u; ++index)
        delta[index] = r_u32(body + 208u + index * 4u);
    for (index = 0u; index < 4u; ++index)
        w_u32(body + 144u + index * 4u, delta[index]);
    if (delta[0] || delta[1] || delta[2])
    {
        for (index = 0u; index < 3u; ++index)
            pose[index] = sf_motion_angle_48f3c(pose[index] + sf_motion_step_48f3c(delta[index]));
        for (index = 0u; index < 4u; ++index)
            w_u32(body + 192u + index * 4u, pose[index]);
    }
    for (index = 0u; index < 4u; ++index)
        pose[index] = r_u32(body + 192u + index * 4u);
    if (pose[0] != r_u32(body + 128u) || pose[1] != r_u32(body + 132u) || pose[2] != r_u32(body + 136u))
    {
        model = r_u32(entity + 8u);
        model = r_u32(model + 12u);
        sf_model_set_angles_native(model, 0u, pose);
        for (index = 0u; index < 4u; ++index)
            w_u32(body + 128u + index * 4u, pose[index]);
    }
    for (index = 0u; index < 4u; ++index)
        w_u32(body + 208u + index * 4u, reset[index]);
    return 1;
}

sint32 sub_800405F4(uint8 active, sint32 direction)
{
    sint32 phase, saved_mode, result, step, offset, pending, entity, owner;
    uint32 selected, group, handle, index;
    uint8 first_flags, second_flags;
    FUNCTION_MARKER(0x800405F4, "SCUS_942.40");
    if (active)
    {
        if (r_s32(0x80115F50) == -5)
            w_u32(0x80115F78, (uint32)sub_8003545C(6));
        else if (sub_800354D8() != 6)
        {
            result = sub_800354D8();
            w_u32(0x80115F78, (uint32)result);
            sub_8003545C(6);
        }
    }
    if (r_u32(0x80115F3C) != 1 || r_u32(0x80116984) != 1)
    {
        phase = r_s32(0x80115F50);
        if (active)
        {
            result = (sint32)((uint32)phase + 1);
            if (phase >= 0)
                return result;
            goto store_phase;
        }
        if (phase < -4)
            return 1;
        sub_80045E24(r_s32(0x80116B9C), 27, 0);
        selected = r_u32(0x80115FB8);
        w_u32(0x80116688, selected);
        sub_8003FDD0();
        saved_mode = r_s32(0x80115F78);
        w_u32(0x80115F50, (uint32)-5);
        goto restore_mode;
    }
    if (direction && !r_u8(0x80115F74))
    {
        if (r_s32(0x80115F50) < 0)
            goto advance;
        w_u8(0x80115F74, 1);
    }
    phase = r_s32(0x80115F50);
    if (phase < 0)
        goto advance;
    if (!active)
    {
        if (phase <= 0)
            goto advance;
        selected = r_u32(0x80115FB8);
        group = r_u8(0x8010C38C + (selected << 5));
        sub_800404D0();
        sub_800C7BF8(r_s32(0x80116998), 0x8011C878);
        sub_800C7BF8(r_s32(0x80116998), 0x8011C89C);
        sub_800C7BF8(r_s32(0x80116998), 0x8011C8C0);
        sub_800C7BF8(r_s32(0x80116998), 0x8011C8D8);
        sub_80039920(r_u32(0x80116998), 0x8011B38C + 12 * group);
        goto advance;
    }
    if (!phase)
    {
        sub_800C8148(0x8011C8C0, 0x808080, (sint32)0xFFA4FF38, (sint32)0xFFA400C8);
        sub_800C8148(0x8011C8D8, 0x808080, (sint32)0xFFBCFF38, (sint32)0xFFBC00C8);
        sub_800C7CEC(0x8011C878, 0x503028, (sint32)0xFFA6FF38, (sint32)0xFFA600C8, (sint32)0xFFBBFF38, (sint32)0xFFBB00C8);
        sub_800C7CEC(0x8011C89C, 0x503028, (sint32)0xFFA3FFCF, (sint32)0xFFA30031, (sint32)0xFFBEFFCF, (sint32)0xFFBE0031);
        owner = r_s32(0x80116998);
        first_flags = r_u8(0x8011C887);
        second_flags = r_u8(0x8011C8AB);
        w_u8(0x8011C887, first_flags | 2);
        w_u8(0x8011C8AB, second_flags | 2);
        sub_800C7BB0(owner, 0x8011C878);
        sub_800C7BB0(r_s32(0x80116998), 0x8011C89C);
        sub_800C7BB0(r_s32(0x80116998), 0x8011C8C0);
        sub_800C7BB0(r_s32(0x80116998), 0x8011C8D8);
        selected = r_u32(0x80115FB8);
        group = r_u8(0x8010C38C + (selected << 5));
        sub_800399AC(r_u32(0x80116998), 0x8011B38C + 12 * group);
        sub_80040328(selected);
        handle = r_u16(0x80115F20);
        handle = sub_80086EA0(handle, 0x80115F7C);
        w_u16(0x80115F20, (uint16)handle);
    }
    offset = (sint16)r_u16(0x8011C914);
    if (offset)
    {
        step = offset >> 1;
        if ((uint32)(offset + 32) >= 65)
            step = offset >> 2;
        if (!step)
            step = r_s16(0x8011C914) > 0 ? 1 : -1;
        for (index = 0; index < 7; ++index)
        {
            group = 0x8011C8F0 + 12 * index;
            offset = r_s16(group);
            sub_800398A8(group, (sint16)((uint32)offset - (uint32)step), -80);
        }
    }
    if (direction)
    {
        selected = r_u32(0x80115FB8);
        sub_80040548(selected, direction);
        pending = direction;
        while (pending > 0)
        {
            entity = r_s32(0x80116B9C);
            --pending;
            sub_80045E24(entity, 27, 1);
        }
        while (pending < 0)
        {
            entity = r_s32(0x80116B9C);
            ++pending;
            sub_80045E24(entity, 28, 1);
        }
    }
advance:
    if (active)
    {
        result = (sint32)(r_u32(0x80115F50) + 1);
    store_phase:
        w_u32(0x80115F50, (uint32)result);
        return result;
    }
    phase = r_s32(0x80115F50);
    if (phase < -4)
        return 1;
    if (r_u8(0x80115F74))
    {
        sub_800463D0(r_s32(0x80115FB8));
        sub_80028F3C(r_s32(0x80116AB0), 37);
    }
    else if (phase < 2)
        sub_80045E24(r_s32(0x80116B9C), 27, 0);
    selected = r_u32(0x80115FB8);
    w_u32(0x80115F50, (uint32)-5);
    w_u8(0x80115F74, 0);
    w_u32(0x80116688, selected);
    sub_8003FDD0();
    saved_mode = r_s32(0x80115F78);
restore_mode:
    if (saved_mode == 6)
        return 6;
    result = sub_8003545C(saved_mode);
    w_u32(0x80115F78, (uint32)result);
    return result;
}
