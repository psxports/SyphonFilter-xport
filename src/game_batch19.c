#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

sint32 sub_8013D830(void);
sint32 sub_8013D8A0(void);
sint32 sub_8013E01C(void);
sint32 sub_8013E154(void);
sint32 sub_8013E4E0(void);
sint32 sub_8013E7BC(void);
sint32 sub_8013E83C(void);

void sf_draft_missing_gte_800C733C_1(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800C733C_2(sint32 input1, sint32 input2);
void sf_draft_missing_gte_800C733C_3(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800C733C_4(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800C733C_5(sint32 *output1, sint32 *output2, sint32 *output3);
void sf_draft_missing_gte_800C733C_6(sint32 input1, sint32 input2, sint32 input3, sint32 *output4, sint32 *output5, sint32 *output6, sint32 input7, sint32 input8, sint32 input9, sint32 *output10, sint32 *output11, sint32 *output12);
void sf_draft_missing_gte_800D2168_1(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_10(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_11(sint32 *output1, sint32 *output2);
void sf_draft_missing_gte_800D2168_12(sint32 *output1);
void sf_draft_missing_gte_800D2168_13(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, sint32 input6, sint32 input7, sint32 input8);
void sf_draft_missing_gte_800D2168_2(sint32 input1, sint32 input2);
void sf_draft_missing_gte_800D2168_3(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_4(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_5(sint32 *output1, sint32 *output2);
void sf_draft_missing_gte_800D2168_6(sint32 *output1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_7(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, uint32 memory6, uint32 memory7, uint32 memory8, sint32 *output9, sint32 *output10, sint32 *output11);
void sf_draft_missing_gte_800D2168_8(sint32 input1, sint32 input2);
void sf_draft_missing_gte_800D2168_9(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
/* TODO Resolve external dependency signatures */
uint32 sub_80087E74(uint32 object, uint32 input, uint8 flag);
sint32 sub_800FDF94(uint32 header, sint16 bank, uint32 spu_base);
sint32 sub_800FE3E4(uint32 source, uint16 bank);
sint32 sub_800FE594(uint32 source, uint32 bytes, sint16 bank);

void sub_80088770(sint32 actor_value)
{
    uint32 actor = actor_value;
    uint32 body, state, flags, model, polygon, unused_height, route, index;
    uint8 found, model_flags;
    sint32 distance, classification, position[4], direction[4];
    FUNCTION_MARKER(0x80088770, "SCUS_942.40");
    if (!actor)
        return;
    body = r_u32(actor + 12);
    if (!body)
        return;
    state = r_u32(body + 416);
    if (!state)
        return;
    if (r_u32(state) == 1)
    {
        flags = r_u32(body + 404);
        w_u32(body + 404, flags & 0xFFFFFEFF);
        body = r_u32(actor + 12);
        flags = r_u32(body + 404);
        w_u32(body + 404, flags & 0xFFF7FFFF);
    }
    else
    {
        flags = r_u32(body + 404);
        if (flags & 4)
            w_u32(body + 404, flags & 0xFFFFFEFF);
        body = r_u32(actor + 12);
        flags = r_u32(body + 404);
        if (flags & 0x100000)
            w_u32(body + 404, flags & 0xFFF7FFFF);
    }
    sf_actor_ground_contact_native(actor, &found, &polygon, &unused_height, &distance);
    body = r_u32(actor + 12);
    state = r_u32(body + 416);
    w_u32(state + 60, polygon);
    if (polygon && r_u32(polygon) == 3)
    {
        model = r_u32(actor + 8);
        model_flags = r_u8(model + 11) | 0x80;
    }
    else
    {
        model = r_u32(actor + 8);
        model_flags = r_u8(model + 11) & 0x7F;
    }
    w_u8(model + 11, model_flags);
    if (polygon)
    {
        position[0] = r_s16(r_u32(polygon + 20));
        position[1] = r_s16(r_u32(polygon + 20) + 2);
        position[2] = r_s16(r_u32(polygon + 20) + 4);
        direction[0] = r_s16(r_u32(polygon + 8));
        direction[1] = r_s16(r_u32(polygon + 8) + 2);
        direction[2] = r_s16(r_u32(polygon + 8) + 4);
        body = r_u32(actor + 12);
        position[3] = 0;
        direction[3] = 0;
        for (index = 0; index < 4; ++index)
            w_u32(body + 320 + 4 * index, position[index]);
        for (index = 0; index < 4; ++index)
            w_u32(body + 336 + 4 * index, direction[index]);
        route = r_u32(r_u32(actor + 12) + 408);
        classification = sf_plane_aligned_matrix_native(direction, route + 312);
        route = r_u32(r_u32(actor + 12) + 408);
        w_u8(route + 308, classification);
    }
    else
        w_u8(r_u32(r_u32(actor + 12) + 408) + 308, 0);
    if ((found && distance < 65 && r_s16(polygon + 14) < 2896) || (r_u32(r_u32(actor + 12) + 404) & 4))
    {
        body = r_u32(actor + 12);
        if (r_u32(r_u32(body + 416)) != 1)
        {
            flags = r_u32(body + 404);
            if (!(flags & 0x100000))
            {
                w_u32(body + 404, flags & 0xFFFFFEFF);
                body = r_u32(actor + 12);
                flags = r_u32(body + 404);
                w_u32(body + 404, flags | 0x80000);
                return;
            }
        }
    }
    if (!found || distance >= 65)
    {
        body = r_u32(actor + 12);
        if (r_u32(r_u32(body + 416)) != 1)
        {
            flags = r_u32(body + 404);
            if (!(flags & 4))
            {
                w_u32(body + 404, flags | 0x100);
                body = r_u32(actor + 12);
                flags = r_u32(body + 404);
                w_u32(body + 404, flags & 0xFFF7FFFF);
            }
        }
    }
}

static void sf_sound_bank_load_values(sint32 a1, sint32 a2, const char *native_filename)
{
    char name[32];
    uint32 bundle, data, header, record, part, part_name, length;
    uint32 index, spins, prior, bank = 0u, result;
    sint32 count;
    if (!a1 && !native_filename)
        return;
    for (;;)
    {
        while ((native_filename ? sf_archive_open_text_native(native_filename, a2, &bundle) : sf_archive_open_native((uint32)a1, a2, &bundle)) != 0)
        {
        }
        data = r_u32(bundle);
        w_u32(0x801167E8u, data + 4u * r_u32(data));
        for (index = 0u; index < 4u; ++index)
            w_u32(0x8011E8ACu - 4u * index, 0u);
        count = sub_800DFCD0(bundle);
        if (count >= 10)
            sub_800DDC34(1, 0, 0x80012174u, 449);
        if (count <= 0)
            break;
        index = 0u;
        do
        {
            if (sf_archive_entry_native(bundle, (sint32)index, &part) != 0 || sf_archive_name_native(bundle, (sint32)index, &part_name) != 0)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "invalid required sound bundle entry: %u\n", index));
                abort();
            }
            length = 0u;
            while (length < sizeof(name) && r_u8(part_name + length))
                ++length;
            if (!length || length == sizeof(name))
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "invalid required sound asset name at %08X\n", part_name));
                abort();
            }
            memcpy(name, psx_addr(part_name, length + 1u), length + 1u);
            name[length - 1u] = 'H';
            if (sf_archive_find_text_native(r_u32(0x8011601Cu), name, &record) != 0)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "required sound header could not be found: %s\n", name));
                abort();
            }
            if (strcmp((const char *)psx_addr(part_name, length + 1u), (const char *)psx_addr(0x80116028u, 6u)) == 0)
                bank = 1u;
            else if (strcmp((const char *)psx_addr(part_name, length + 1u), (const char *)psx_addr(0x80116030u, 6u)) == 0)
                bank = 0u;
            else if (strcmp((const char *)psx_addr(part_name, length + 1u), (const char *)psx_addr(0x80116038u, 6u)) == 0)
                bank = 2u;
            else if (strcmp((const char *)psx_addr(part_name, length + 1u), (const char *)psx_addr(0x80012180u, 9u)) == 0)
                bank = 3u;
            result = sub_800BED04(record, part);
            w_u32(0x8011E8A0u + 4u * bank, result);
            spins = 0u;
            for (;;)
            {
                if ((uint16)sub_800BF02C() != 0u)
                    break;
                prior = spins++;
                if (prior >= 25000u)
                    break;
            }
            ++index;
            if (spins >= 25000u)
                break;
        } while ((sint32)index < count);
        if (spins < 25000u)
            break;
    }
    sub_800DE4A4(r_u32(0x801167E8u));
    if (sub_800DFD64((sint32)r_u32(0x8011601Cu), 0x80116040u, 0x801167F4u) == 0)
        sub_800BF158(r_u32(0x801167F4u));
    header = r_u32(0x801167E8u);
    data = r_u32(header);
    if (data)
    {
        data = header + 4u * data;
        w_u32(0x801167F0u, data);
        sub_800BF158(data);
    }
    else
        w_u32(0x801167F0u, 0u);
    sub_800BF2A0(3, 5);
    sub_800C2C38();
    w_u8(0x80116024u, 1u);
    w_u8(0x801167FCu, 0u);
    w_u32(0x80116800u, 0u);
    w_u32(0x80116804u, 0u);
    w_u32(0x80116808u, 0u);
    w_u32(0x8011680Cu, 0xFFFFFFFFu);
    for (index = 0u; index < 10u; ++index)
    {
        w_u32(0x8011E8C8u + 12u * index, 0xFFFFFFFFu);
        w_u32(0x8011E8CCu + 12u * index, 0xFFFFFFFFu);
        w_u32(0x8011E8D0u + 12u * index, 0u);
    }
    sub_8006AFD8();
    sub_800C3814(0, r_s8(0x80116020u));
    sub_800C3814(1, r_s8(0x80116021u));
    sub_800C3814(2, r_s8(0x80116022u));
    sub_800C3A8C(r_u8(0x80116023u));
    sub_8006CF48(1);
    sub_8006C824();
}

void sub_8006B2D4(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x8006B2D4u, "SCUS_942.40");
    sf_sound_bank_load_values(a1, a2, NULL);
}

void sf_sound_bank_load_text_native(const char *filename, sint32 bank)
{
    sf_sound_bank_load_values(0, bank, filename);
}

sint32 sub_80087208(uint32 object)
{
    FUNCTION_MARKER(0x80087208, "SCUS_942.40");
    uint32 frame = r_u32(0x801169A4);
    uint32 start = r_u32(object + 4);
    uint32 flags = r_u8(object + 20);
    uint32 elapsed = frame - start;
    uint16 count;
    uint16 rate;
    sint32 active;
    sint32 rate_step;
    uint32 packet;
    sint32 index;
    if (!(flags & 2))
    {
        uint32 product;
        rate = r_u16(object + 22);
        product = elapsed * rate;
        if ((sint32)product < 0)
            elapsed = 0 - (uint32)((sint32)(0 - product) >> 12);
        else
            elapsed = (sint32)product >> 12;
    }
    count = r_u16(object + 12);
    active = count;
    if (count >= (sint32)elapsed)
    {
        active = (sint32)elapsed;
        if (count)
        {
            uint32 cached;
            frame = r_u32(0x801169A4);
            cached = r_u32(0x80116134);
            if (frame != cached)
            {
                uint32 emit;
                flags = r_u8(object + 20);
                emit = flags & 4;
                if (!emit)
                    emit = r_u32(0x80115C78) == 4;
                if (emit)
                {
                    uint32 mode = r_u32(0x80115C78);
                    w_u32(0x80116134, frame);
                    sub_8006BC98(5, mode == 7 ? 3 : 4, 0, 0);
                }
            }
        }
    }
    rate = r_u16(object + 22);
    rate_step = rate >> 12;
    if (active + rate_step >= 0)
    {
        count = r_u16(object + 12);
        if (active < count)
        {
            sint32 amount;
            flags = r_u8(object + 20);
            amount = flags & 2 ? 1 : rate_step;
            for (index = 0; index < amount; ++index)
            {
                sint32 glyph = active + index;
                count = r_u16(object + 12);
                if (glyph >= count)
                    break;
                if (glyph >= 0)
                {
                    uint32 base = r_u32(object);
                    uint32 highlighted = base + 44 * glyph;
                    w_u8(highlighted + 20, 0xFF);
                    w_u8(highlighted + 21, 0xFF);
                    w_u8(highlighted + 22, 0xFF);
                }
            }
        }
    }
    packet = r_u32(object);
    for (index = 0; index < active; ++index)
    {
        uint8 red = r_u8(packet + 20);
        uint8 target_red = r_u8(object + 16);
        sint32 red_step = (target_red - red) / 4;
        uint8 target_green = r_u8(object + 17);
        uint8 green = r_u8(packet + 21);
        sint32 green_difference = target_green - green;
        uint8 target_blue = r_u8(object + 18);
        uint8 blue = r_u8(packet + 22);
        sint32 blue_difference = target_blue - blue;
        uint32 green_step;
        uint32 blue_step;
        if (green_difference < 0)
            green_difference += 3;
        if (blue_difference < 0)
            blue_difference += 3;
        green_step = (uint32)green_difference >> 2;
        blue_step = (uint32)blue_difference >> 2;
        if (red_step)
            w_u8(packet + 20, red + red_step);
        else if (red < target_red)
            w_u8(packet + 20, red + 1);
        else if (target_red < red)
            w_u8(packet + 20, red - 1);
        if (green_step & 0xFF)
        {
            green = r_u8(packet + 21);
            w_u8(packet + 21, green + green_step);
        }
        else
        {
            green = r_u8(packet + 21);
            target_green = r_u8(object + 17);
            if (green < target_green)
                w_u8(packet + 21, green + 1);
            else if (target_green < green)
                w_u8(packet + 21, green - 1);
        }
        if (blue_step & 0xFF)
        {
            blue = r_u8(packet + 22);
            w_u8(packet + 22, blue + blue_step);
        }
        else
        {
            blue = r_u8(packet + 22);
            target_blue = r_u8(object + 18);
            if (blue < target_blue)
                w_u8(packet + 22, blue + 1);
            else if (target_blue < blue)
                w_u8(packet + 22, blue - 1);
        }
        packet += 44;
    }
    count = r_u16(object + 12);
    packet -= 44;
    if (active != count)
        return 1;
    {
        uint32 color = r_u8(packet + 20);
        uint32 target = r_u8(object + 16);
        if (color != target)
            return 1;
        color = r_u8(packet + 22);
        target = r_u8(object + 17);
        if (color != target)
            return 1;
        color = r_u8(packet + 21);
        target = r_u8(object + 18);
        return color != target;
    }
}

static sint32 sf_actor_projection_scale(uint32 product)
{
    if ((sint32)product < 0)
        return (sint32)(0 - (uint32)((sint32)(0 - product) >> 12));
    return (sint32)product >> 12;
}

static sint32 sf_actor_reaction_part_values(sint32 actor_address, uint32 input, uint32 selection, uint32 count, const uint32 *native_direction, uint32 *native_selection, sint32 *native_count)
{
    uint32 actor = (uint32)actor_address;
    uint32 random, model, product, flags;
    sint32 facing[3], direction[3], perpendicular[3], projection, threshold;
    random = randPSX() & 3;
    model = r_u32(actor + 12);
    facing[0] = r_s16(model + 4);
    model = r_u32(actor + 12);
    facing[1] = r_s16(model + 10);
    model = r_u32(actor + 12);
    facing[2] = r_s16(model + 16);
    facing[1] = (sint32)(0 - (uint32)facing[1]);
    if (r_u8(0x80116014))
    {
        w_u32(0x801167D0, rcos(455));
        w_u32(0x801167D4, rcos(455));
        w_u32(0x801167D8, rcos(739));
        w_u32(0x801167DC, rcos(739));
        w_u8(0x80116014, 0);
    }
    direction[0] = (native_direction ? (sint32)native_direction[0] : r_s32(input));
    direction[1] = (native_direction ? (sint32)native_direction[1] : r_s32(input + 4));
    direction[2] = (native_direction ? (sint32)native_direction[2] : r_s32(input + 8));
    if (!native_direction)
        (void)r_u32(input + 12);
    direction[1] = 0;
    sf_vector_normalize_native(direction);
    facing[1] = 0;
    sf_vector_normalize_native(facing);
    perpendicular[0] = facing[2];
    perpendicular[1] = 0;
    perpendicular[2] = (sint32)(0 - (uint32)facing[0]);
    {
        if (native_count)
            *native_count = (sint32)(4);
        else
            w_u32(count, 4);
    }
    product = (uint32)direction[0] * (uint32)perpendicular[0];
    product += (uint32)direction[1] * (uint32)perpendicular[1];
    product += (uint32)direction[2] * (uint32)perpendicular[2];
    projection = sf_actor_projection_scale(product);
    flags = 0;
    if (projection >= r_s32(0x801167D4))
        flags = 2;
    else
    {
        threshold = (sint32)(0 - r_u32(0x801167D0));
        if (threshold >= projection)
            flags = 1;
    }
    product = (uint32)direction[0] * (uint32)facing[0];
    product += (uint32)direction[1] * (uint32)facing[1];
    product += (uint32)direction[2] * (uint32)facing[2];
    projection = sf_actor_projection_scale(product);
    if (projection >= r_s32(0x801167DC))
        flags |= 8;
    else
    {
        threshold = (sint32)(0 - r_u32(0x801167D8));
        if (threshold >= projection)
            flags |= 4;
    }
    if (flags & 2)
    {
        {
            if (native_selection)
                *native_selection = 0x8010CE58;
            else
                w_u32(selection, 0x8010CE58);
        }
        return (random & 1) ? 5 : 6;
    }
    if (flags & 1)
    {
        {
            if (native_selection)
                *native_selection = 0x8010CE68;
            else
                w_u32(selection, 0x8010CE68);
        }
        return (random & 1) ? 11 : 12;
    }
    if (flags & 12)
    {
        {
            if (native_selection)
                *native_selection = 0x8010CE78;
            else
                w_u32(selection, 0x8010CE78);
        }
        {
            if (native_count)
                *native_count = (sint32)(2);
            else
                w_u32(count, 2);
        }
        return (random & 1) ? 14 : 13;
    }
    {
        if (native_selection)
            *native_selection = 0x8010CE48;
        else
            w_u32(selection, 0x8010CE48);
    }
    return r_s32(0x8010CE48 + 4 * random);
}

sint32 sub_800674E4(sint32 actor_address, uint32 input, uint32 selection, uint32 count)
{
    FUNCTION_MARKER(0x800674E4, "SCUS_942.40");
    return sf_actor_reaction_part_values(actor_address, input, selection, count, NULL, NULL, NULL);
}

sint32 sf_actor_reaction_part_native(uint32 model, const uint32 direction[3], uint32 *selection, sint32 *count)
{
    return sf_actor_reaction_part_values((sint32)model, 0, 0, 0, direction, selection, count);
}

sint32 sub_800CBF44(uint32 a1, uint32 a2, sint32 a3, sint32 a4)
{
    uint32 parent, model, directory, groups, group_index, nodes, chunk, index, slot;
    uint32 linked, result, local, reference;
    sint16 parent_index;
    MATRIX matrix;
    FUNCTION_MARKER(0x800CBF44u, "SCUS_942.40");
    parent = r_u32(a1 + 12u);
    w_u32(r_u32(a1 + 16u) + 32u, a2);
    model = r_u32(a1 + 16u);
    w_u32(model + 40u, r_u32(model + 40u) | 0x00400000u);
    w_u32(a1 + 24u, 0u);
    w_u32(a1 + 36u, 0u);
    if (a4 == 0 || r_u32(a2 + 16u) == 0u)
    {
        directory = sub_800DE414(8u);
        groups = sub_800DE414(60u * (uint32)a4);
        if (a4 != 0)
        {
            w_u32(directory, (uint32)a4);
            w_u32(directory + 4u, groups);
            w_u32(a2 + 16u, directory);
        }
        group_index = 0u;
        while ((a4 != 0 && (sint32)group_index < a4) || (a4 == 0 && group_index == 0u))
        {
            nodes = sub_800DE414(4u * r_u32(a2 + 4u));
            if (a4 != 0)
            {
                slot = groups + 60u * group_index;
                w_u32(slot, 0u);
                w_u32(slot + 4u, nodes);
                linked = sub_800DE414(8u * r_u32(a2 + 4u));
                w_u32(slot + 8u, linked);
            }
            else
            {
                w_u32(a1 + 24u, nodes);
                linked = sub_800DE414(8u * r_u32(a2 + 4u));
                w_u32(a1 + 36u, linked);
            }
            index = 0u;
            chunk = a2 + 4u * r_u32(a2 + 8u) + 36u;
            slot = nodes;
            if (r_s32(a2 + 4u) > 0)
            {
                do
                {
                    matrix.m[0][0] = (sint16)r_u16(chunk + 16u);
                    matrix.m[1][0] = (sint16)r_u16(chunk + 18u);
                    matrix.m[2][0] = (sint16)r_u16(chunk + 20u);
                    matrix.m[0][1] = (sint16)r_u16(chunk + 22u);
                    matrix.m[1][1] = (sint16)r_u16(chunk + 24u);
                    matrix.m[2][1] = (sint16)r_u16(chunk + 26u);
                    matrix.m[0][2] = (sint16)r_u16(chunk + 28u);
                    matrix.m[1][2] = (sint16)r_u16(chunk + 30u);
                    matrix.m[2][2] = (sint16)r_u16(chunk + 32u);
                    matrix.t[0] = r_s16(chunk + 34u);
                    matrix.t[1] = r_s16(chunk + 36u);
                    ++index;
                    matrix.t[2] = r_s16(chunk + 38u);
                    /* authorized sf-model-bind-private-matrix-halfword repair */
                    ((uint8 *)&matrix)[18] = 0u;
                    ((uint8 *)&matrix)[19] = 0u;
                    sub_800DB5EC(slot, 0);
                    w_u32(chunk + 60u, r_u32(slot));
                    linked = r_u32(slot);
                    slot += 4u;
                    local = r_u32(linked + 32u);
                    reference = local ? r_u32(local + 32u) : 0u;
                    sf_model_matrix_set_native(linked, reference, &matrix);
                    chunk += r_u32(chunk);
                } while ((sint32)index < r_s32(a2 + 4u));
            }
            index = 0u;
            chunk = a2 + 4u * r_u32(a2 + 8u) + 36u;
            slot = nodes;
            if (r_s32(a2 + 4u) > 0)
            {
                do
                {
                    parent_index = r_s16(chunk + 56u);
                    linked = parent_index < 0 ? parent : r_u32(nodes + 4u * (uint32)(sint32)parent_index);
                    result = r_u32(slot);
                    slot += 4u;
                    ++index;
                    sub_800CBF10((sint32)result, (sint32)linked);
                    chunk += r_u32(chunk);
                } while ((sint32)index < r_s32(a2 + 4u));
            }
            ++group_index;
        }
    }
    else
    {
        w_u32(a1 + 24u, 0u);
        w_u32(a1 + 36u, 0u);
    }
    result = r_u32(a1 + 16u);
    w_u32(result + 44u, (uint32)a3);
    w_u32(a1 + 32u, 0u);
    return (sint32)result;
}

static sint32 sf_terrain_page_allocate(uint32 identity, uint32 descriptor, uint32 output, uint32 *native_output)
{
    uint32 numerator, count, index, record, pool, free_count, available, allocated, age;
    sint32 divisor, needed, minimum, state, remaining;
    uint8 reset;
    numerator = r_u8(descriptor + 8u);
    divisor = r_s32(0x8011696Cu);
    count = r_u32(0x80116950u);
    if (divisor == 0)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Original sub_8008012C BREAK7 zero terrain divisor\n"));
        abort();
    }
    needed = (sint32)numerator / divisor;
    reset = 0u;
    if ((sint32)count > 0)
    {
        pool = r_u32(0x80116A8Cu);
        for (index = 0u; (sint32)index < (sint32)count; ++index)
        {
            record = pool + 20u * index;
            if (r_u32(record + 4u) == identity)
            {
                state = r_s32(record + 16u);
                if (state <= 0)
                    return 0;
                if (state >= 2)
                {
                    free_count = r_u32(0x801169E4u);
                    reset = 1u;
                    w_u32(record + 16u, 0u);
                    w_u32(0x801169E4u, free_count - 1u);
                }
            }
        }
    }
    if (reset != 0u)
        return -1;
    if (r_s32(0x801169E4u) < needed)
    {
        sub_8008005C();
        if (r_s32(0x801169E4u) < needed)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "Original sub_8008012C BREAK0/FF terrain pool exhaustion\n"));
            abort();
        }
    }
    while (r_s32(0x80116A50u) < needed)
    {
        minimum = 2147483647;
        count = r_u32(0x80116950u);
        if ((sint32)count > 0)
        {
            pool = r_u32(0x80116A8Cu);
            for (index = 0u; (sint32)index < (sint32)count; ++index)
            {
                state = r_s32(pool + 20u * index + 16u);
                if (state >= 2 && state < minimum)
                    minimum = state;
            }
            count = r_u32(0x80116950u);
        }
        if ((sint32)count > 0)
        {
            index = 0u;
            do
            {
                record = r_u32(0x80116A8Cu) + 20u * index;
                state = r_s32(record + 16u);
                if (state == minimum)
                {
                    /* the original assertion state -1 cannot equal minimum >= 2 */
                    available = r_u32(0x80116A50u);
                    w_u32(record + 16u, 1u);
                    w_u32(record + 4u, 0u);
                    w_u32(record + 12u, 0xffffffffu);
                    w_u32(0x80116A50u, available + 1u);
                }
                count = r_u32(0x80116950u);
                ++index;
            } while ((sint32)index < (sint32)count);
        }
    }
    allocated = 0u;
    remaining = needed;
    if (remaining <= 0)
        return 0;
    count = r_u32(0x80116950u);
    pool = r_u32(0x80116A8Cu);
    for (index = 0u; (sint32)index < (sint32)count && remaining > 0; ++index)
    {
        record = pool + 20u * index;
        if (r_u32(record + 16u) == 1u)
        {
            if (native_output && allocated >= 4)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Terrain allocation exceeds four native page records\n"));
                abort();
            }
            --remaining;
            w_u32(record + 4u, identity);
            w_u32(record + 8u, descriptor);
            age = r_u8(descriptor + 9u);
            free_count = r_u32(0x801169E4u);
            w_u32(record + 16u, 0xffffffffu);
            w_u32(record + 12u, age);
            if (native_output)
                native_output[allocated] = record;
            else
                w_u32(output + 4u * allocated, record);
            ++allocated;
            available = r_u32(0x80116A50u);
            w_u32(0x801169E4u, free_count - 1u);
            w_u32(0x80116A50u, available - 1u);
        }
    }
    return (sint32)allocated;
}

sint32 sub_8008012C(uint32 identity, uint32 descriptor, uint32 output)
{
    FUNCTION_MARKER(0x8008012C, "SCUS_942.40");
    return sf_terrain_page_allocate(identity, descriptor, output, NULL);
}

sint32 sf_terrain_pages_native(uint32 identity, uint32 descriptor, uint32 records[4])
{
    if (!records)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Missing native terrain page output\n"));
        abort();
    }
    return sf_terrain_page_allocate(identity, descriptor, 0, records);
}

sint32 sub_8001A924(uint32 state)
{
    uint32 position, target, direction[3], motion[9], velocity[3], step[3];
    uint32 first, second, current, vertical, index, rounded, result;
    sint32 normalized[3];
    FUNCTION_MARKER(0x8001A924u, "SCUS_942.40");
    position = r_u32(state);
    target = r_u32(state + 48u);
    if (position == target && r_u32(state + 16u) == 0u && r_u32(state + 32u) == 0u)
    {
        position = r_u32(state + 8u);
        target = r_u32(state + 56u);
        if (position == target && r_u32(state + 24u) == 0u && r_u32(state + 40u) == 0u)
            return 0;
    }
    target = r_u32(state + 48u);
    position = r_u32(state);
    direction[0] = target - position;
    direction[1] = 0u;
    target = r_u32(state + 56u);
    position = r_u32(state + 8u);
    direction[2] = target - position;
    if (direction[0] != 0u || direction[2] != 0u)
    {
        normalized[0] = (sint32)direction[0];
        normalized[1] = 0;
        normalized[2] = (sint32)direction[2];
        sf_vector_normalize_native(normalized);
        motion[0] = 0u;
        first = (uint32)sub_800C6D4C((sint32)direction[0], normalized[0]);
        second = (uint32)sub_800C6D4C((sint32)direction[2], normalized[2]);
        motion[3] = first + second;
        first = (uint32)sub_800C6D4C(r_s32(state + 16u), normalized[0]);
        second = (uint32)sub_800C6D4C(r_s32(state + 24u), normalized[2]);
        motion[1] = first + second;
        first = (uint32)sub_800C6D4C(r_s32(state + 32u), normalized[0]);
        second = (uint32)sub_800C6D4C(r_s32(state + 40u), normalized[2]);
        motion[2] = first + second;
        motion[6] = r_u32(state + 96u);
        motion[7] = r_u32(state + 100u);
        motion[8] = r_u32(state + 104u);
        sf_scalar_integrator_native(motion);
        velocity[0] = (uint32)sub_800C6D4C(normalized[0], (sint32)motion[1]);
        velocity[1] = (uint32)normalized[1];
        velocity[2] = (uint32)sub_800C6D4C(normalized[2], (sint32)motion[1]);
    }
    else
    {
        velocity[0] = 0u;
        velocity[1] = 0u;
        velocity[2] = 0u;
    }
    current = r_u32(state + 16u);
    vertical = r_u32(state + 36u);
    w_u32(state + 32u, velocity[0] - current);
    w_u32(state + 36u, vertical);
    current = r_u32(state + 24u);
    w_u32(state + 40u, velocity[2] - current);
    vertical = r_u32(state + 20u);
    w_u32(state + 20u, vertical);
    w_u32(state + 16u, velocity[0]);
    w_u32(state + 24u, velocity[2]);
    for (index = 0u; index < 3u; ++index)
    {
        rounded = (sint32)velocity[index] < 0 ? velocity[index] - 4095u : velocity[index] + 4095u;
        if ((sint32)rounded < 0)
            step[index] = 0u - (uint32)((sint32)(0u - rounded) >> 12);
        else
            step[index] = (uint32)((sint32)rounded >> 12);
    }
    current = r_u32(state);
    vertical = r_u32(state + 4u);
    w_u32(state, current + step[0]);
    current = r_u32(state + 8u);
    w_u32(state + 4u, vertical);
    result = current + step[2];
    w_u32(state + 8u, result);
    return (sint32)result;
}

void sub_800C733C(uint32 left, uint32 right, uint32 output)
{
    FUNCTION_MARKER(0x800C733C, "SCUS_942.40");
    uint32 rotation[5], high[3], low[3], high_mac[3], low_mac[3], offset[3];
    sint32 first[3], second[3], final[3];
    uint32 translation[3];
    for (uint32 index = 0; index < 5; ++index)
        rotation[index] = r_u32(left + 4 * index);
    for (uint32 index = 0; index < 5; ++index)
        xport_gte_write_control(index, (rotation[index] << 2) & 0xFFFCFFFC);

    uint32 x = r_u16(right);
    uint32 y = r_u32(right + 4);
    uint32 z = r_u32(right + 12);
    sf_gte_write_data(0, x | (y & 0xFFFF0000));
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);
    x = r_u16(right + 2);
    y = r_u32(right + 8);
    z = r_s16(right + 14);
    for (uint32 index = 0; index < 3; ++index)
        first[index] = sf_gte_read_data(9 + index);
    sf_gte_write_data(0, x | (y << 16));
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);
    x = r_u16(right + 4);
    y = r_u32(right + 8);
    z = r_u32(right + 16);
    for (uint32 index = 0; index < 3; ++index)
        second[index] = sf_gte_read_data(9 + index);
    sf_gte_write_data(0, x | (y & 0xFFFF0000));
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);

    w_u32(output, ((uint32)(second[0] >> 2) << 16) | ((first[0] >> 2) & 0xFFFF));
    w_u32(output + 12, ((uint32)(second[2] >> 2) << 16) | ((first[2] >> 2) & 0xFFFF));
    for (uint32 index = 0; index < 3; ++index)
        final[index] = sf_gte_read_data(9 + index);
    w_u32(output + 16, final[2] >> 2);
    w_u32(output + 4, ((uint32)(first[1] >> 2) << 16) | ((final[0] >> 2) & 0xFFFF));
    w_u32(output + 8, ((uint32)(final[1] >> 2) << 16) | ((second[1] >> 2) & 0xFFFF));

    for (uint32 index = 0; index < 3; ++index)
        translation[index] = r_u32(right + 20 + 4 * index);
    for (uint32 index = 0; index < 3; ++index)
    {
        uint32 value = translation[index];
        if ((sint32)value >= 0)
        {
            high[index] = value >> 15;
            low[index] = value & 0x7FFF;
        }
        else
        {
            uint32 magnitude = 0 - value;
            high[index] = 0 - (uint32)((sint32)magnitude >> 15);
            low[index] = 0 - (magnitude & 0x7FFF);
        }
    }
    for (uint32 index = 0; index < 3; ++index)
        sf_gte_write_data(9 + index, high[index]);
    sf_gte_execute(0x41E012);
    for (uint32 index = 0; index < 3; ++index)
        high_mac[index] = sf_gte_read_data(25 + index);
    for (uint32 index = 0; index < 3; ++index)
        sf_gte_write_data(9 + index, low[index]);
    sf_gte_execute(0x49E012);
    for (uint32 index = 0; index < 3; ++index)
        high_mac[index] <<= 3;
    for (uint32 index = 0; index < 3; ++index)
        low_mac[index] = sf_gte_read_data(25 + index);
    for (uint32 index = 0; index < 3; ++index)
        translation[index] = low_mac[index] + high_mac[index];
    for (uint32 index = 0; index < 3; ++index)
        offset[index] = r_u32(left + 20 + 4 * index);
    for (uint32 index = 0; index < 3; ++index)
        translation[index] = (sint32)(translation[index] + (offset[index] << 2)) >> 2;
    for (uint32 index = 0; index < 3; ++index)
        w_u32(output + 20 + 4 * index, translation[index]);
}

static sint32 sf_motion_object_create_core_native(uint32 object, uint32 model, uint32 position, uint32 angles, const uint32 *native_position, const uint32 *native_angles, sint32 projection, uint32 ordering, uint8 layer, uint32 distance, uint32 descriptor, uint32 defaults, uint8 register_object, uint8 visible)
{
    uint32 current, index, values[4];
    uint16 counter, flags;
    sint32 scale;
    if (!object || !ordering)
        return 0;
    memset(psx_addr(object, 3400), 0, 3400);
    if (!position && !native_position)
        position = 0x80102D70;
    if (projection < 0)
        projection = 682;
    if (layer >= 5)
        layer = r_u8(0x80115D7C);
    if (!angles && !native_angles)
        angles = 0x80102D80;
    if (!defaults)
        defaults = 0x80102D90;
    sf_projection_scale_native(projection, &scale);
    if (model)
        w_u32(object, model);
    else
    {
        if (native_position)
            sf_view_create_position_native(0, native_position, (uint16)scale, ordering, layer, 11, distance, object);
        else
            sub_800CB250(0, position, (uint16)scale, ordering, layer, 11, distance, object);
        counter = r_u16(0x80115D7E);
        current = r_u32(object);
        w_u32(current + 20, (sint16)counter);
        current = r_u32(object);
        flags = r_u16(current + 6);
        w_u16(current + 6, flags | 8);
        current = r_u32(r_u32(object));
        w_u16(0x80115D7E, counter + 1);
        if (native_angles)
            sf_model_set_angles_native(current, 0, native_angles);
        else
            sub_800DBFD4(current, 0, angles);
    }
    current = r_u32(r_u32(object));
    w_u32(object + 12, current);
    for (index = 0; index < 4; ++index)
        values[index] = native_position ? native_position[index] : r_u32(position + 4 * index);
    for (index = 0; index < 4; ++index)
        w_u32(object + 16 + 4 * index, values[index]);
    w_u32(object + 32, 0);
    w_u32(object + 36, 0);
    w_u32(object + 40, 0);
    w_u32(object + 48, 0);
    w_u32(object + 52, 0);
    w_u32(object + 56, 0);
    for (index = 0; index < 4; ++index)
        values[index] = native_angles ? native_angles[index] : r_u32(angles + 4 * index);
    for (index = 0; index < 4; ++index)
        w_u32(object + 64 + 4 * index, values[index]);
    w_u32(object + 80, 0);
    w_u32(object + 84, 0);
    w_u32(object + 88, 0);
    w_u32(object + 96, 0);
    w_u32(object + 100, 0);
    w_u32(object + 104, 0);
    sub_80018804(object, 0, 0);
    sub_8001888C(object, 0, 0);
    sub_800184BC(object, descriptor, defaults);
    w_u32(object + 3356, projection);
    sub_80018994(object, 1, 8, 0);
    w_u32(object + 3356, projection);
    w_u8(object + 3392, 1);
    sub_80018994(object, 1, 8, 1);
    if (register_object == 1)
        sub_800182C0(object, 1);
    sub_80018388(object, visible);
    return 1;
}

sint32 sub_80018014(uint32 object, uint32 model, uint32 position, uint32 angles, sint32 projection, uint32 ordering, uint8 layer, uint32 distance, uint32 descriptor, uint32 defaults, uint8 register_object, uint8 visible)
{
    FUNCTION_MARKER(0x80018014, "SCUS_942.40");
    return sf_motion_object_create_core_native(object, model, position, angles, NULL, NULL, projection, ordering, layer, distance, descriptor, defaults, register_object, visible);
}

sint32 sf_motion_object_create_native(uint32 object, uint32 model, const uint32 position[4], const uint32 angles[4], sint32 projection, uint32 ordering, uint8 layer, uint32 distance, uint32 descriptor, uint32 defaults, uint8 register_object, uint8 visible)
{
    return sf_motion_object_create_core_native(object, model, 0, 0, position, angles, projection, ordering, layer, distance, descriptor, defaults, register_object, visible);
}

static sint32 sf_inventory_world_position_values(sint32 entity, uint32 output, uint32 *native_output)
{
    uint32 table, row, flags, source, value, index, first, second;
    sint32 identity;
    identity = r_s16((uint32)entity + 2);
    row = r_u32(0x80115CCC) + 76 * (uint32)identity;
    value = r_u8(row + 36);
    if (value >= 26)
        return 0;
    if (value)
        table = 0x8010C384 + 32 * value;
    else
    {
        identity = r_s16((uint32)entity + 2);
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        flags = r_u32(row + 36) & 0x3000;
        table = flags == 0x1000 ? 0x8010C5E4 : flags == 0x2000 ? 0x8010C604 : 0x8010C384;
    }
    if (native_output)
        native_output[0] = 0;
    else
        w_u32(output, 0);
    if (native_output)
        native_output[1] = (uint32)r_s8(table + 26);
    else
        w_u32(output + 4, (uint32)r_s8(table + 26));
    if (native_output)
        native_output[2] = (uint32)r_s8(table + 27);
    else
        w_u32(output + 8, (uint32)r_s8(table + 27));
    for (index = 0; index < 9; ++index)
    {
        source = r_u32(r_u32(r_u32((uint32)entity + 8) + 24) + 32);
        value = r_u16(source + 2 * index);
        if (index & 1)
            value = 0 - value;
        w_u16(0x8011C948 + 2 * index, (uint16)value);
    }
    for (index = 20; index <= 28; index += 4)
    {
        source = r_u32(r_u32(r_u32((uint32)entity + 8) + 24) + 32);
        value = r_u32(source + index);
        if (index == 24)
            value = 0 - value;
        w_u32(0x8011C948 + index, value);
    }
    if (native_output)
        sf_rotate_guest_matrix_native(0x8011C948, native_output);
    else
        sub_800EADF4(0x8011C948, output, output);
    first = (native_output ? native_output[0] : r_u32(output));
    second = r_u32(0x8011C95C);
    if (native_output)
        native_output[0] = first + second;
    else
        w_u32(output, first + second);
    first = (native_output ? native_output[1] : r_u32(output + 4));
    second = r_u32(0x8011C960);
    value = (native_output ? native_output[2] : r_u32(output + 8));
    if (native_output)
        native_output[1] = first + second;
    else
        w_u32(output + 4, first + second);
    second = r_u32(0x8011C964);
    if (native_output)
        native_output[2] = value + second;
    else
        w_u32(output + 8, value + second);
    return 1;
}

sint32 sub_800456D0(sint32 entity, uint32 output)
{
    FUNCTION_MARKER(0x800456D0u, "SCUS_942.40");
    return sf_inventory_world_position_values(entity, output, NULL);
}

sint32 sf_inventory_world_position_native(uint32 actor, uint32 position[3])
{
    return sf_inventory_world_position_values((sint32)actor, 0, position);
}

sint32 sub_8008A0AC(uint32 actor, uint32 list, uint8 tall)
{
    uint32 result = (uint8)sub_800356CC(actor);
    uint32 count, index, slot, record, axis;
    uint32 first[4], second[4], normal[4], displacement[3], packet[20];
    FUNCTION_MARKER(0x8008A0AC, "SCUS_942.40");
    if (!result)
        return result;
    count = r_u32(list + 36);
    packet[0] = 4;
    result = list + 40;
    if ((sint32)count <= 0)
        return result;
    slot = result;
    index = 0;
    do
    {
        record = r_u32(slot);
        for (axis = 0; axis < 4; ++axis)
            first[axis] = r_u32(record + axis * 4);
        record = r_u32(slot);
        for (axis = 0; axis < 4; ++axis)
            second[axis] = r_u32(record + 16 + axis * 4);
        record = r_u32(slot);
        for (axis = 0; axis < 4; ++axis)
            normal[axis] = r_u32(record + 48 + axis * 4);
        for (axis = 0; axis < 3; ++axis)
            displacement[axis] = sub_800C6D4C(normal[axis], 8);
        for (axis = 0; axis < 3; ++axis)
        {
            first[axis] += displacement[axis];
            second[axis] += displacement[axis];
        }
        for (axis = 0; axis < 4; ++axis)
        {
            packet[1 + axis] = second[axis];
            packet[5 + axis] = first[axis];
            packet[9 + axis] = first[axis];
            packet[13 + axis] = second[axis];
        }
        packet[10] += tall ? 384 : 64;
        packet[14] += tall ? 384 : 64;
        slot += 4;
        ++index;
        packet[17] = 0 - normal[0];
        packet[19] = 0 - normal[2];
        packet[18] = 0 - normal[1];
        sf_geometry_packet_guest_native(actor, packet, 0);
        result = (sint32)index < (sint32)count;
    } while (result);
    return result;
}

void sub_800D2168(uint32 matrix)
{
    FUNCTION_MARKER(0x800D2168, "SCUS_942.40");
    // original sha256: b9a28387065628e7b47b8f47cc90dbc3e5af26b3cf6c6db48d84f60b095b7d01
    uint32 controls[5], columns[3][3], words[5];
    sint32 translation[3], offset[3];
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        uint32 base = pass ? 0x1F8003D0 : 0x1F8003B0;
        for (uint32 index = 0; index < 5; ++index)
            controls[index] = r_u32(base + 4 * index);
        for (uint32 index = 0; index < 5; ++index)
            xport_gte_write_control(index, controls[index]);
        if (pass)
        {
            for (uint32 index = 0; index < 3; ++index)
            {
                uint32 value = r_u32(matrix + 20 + 4 * index);
                sf_gte_write_data(9 + index, value);
            }
            sf_gte_execute(0x49E012);
            for (uint32 index = 0; index < 3; ++index)
                translation[index] = sf_gte_read_data(25 + index);
        }

        uint32 x = r_u16(matrix);
        uint32 y = r_u32(matrix + 4);
        uint32 z = r_u32(matrix + 12);
        sf_gte_write_data(0, x | (y & 0xFFFF0000));
        sf_gte_write_data(1, z);
        sf_gte_execute(0x486012);

        x = r_u16(matrix + 2);
        y = r_u32(matrix + 8);
        z = r_s16(matrix + 14);
        for (uint32 index = 0; index < 3; ++index)
            columns[0][index] = sf_gte_read_data(9 + index);
        sf_gte_write_data(0, x | (y << 16));
        sf_gte_write_data(1, z);
        sf_gte_execute(0x486012);

        x = r_u16(matrix + 4);
        y = r_u32(matrix + 8);
        z = r_u32(matrix + 16);
        for (uint32 index = 0; index < 3; ++index)
            columns[1][index] = sf_gte_read_data(9 + index);
        sf_gte_write_data(0, x | (y & 0xFFFF0000));
        sf_gte_write_data(1, z);
        sf_gte_execute(0x486012);
        for (uint32 index = 0; index < 3; ++index)
            columns[2][index] = sf_gte_read_data(9 + index);

        words[0] = (columns[0][0] & 0xFFFF) | (columns[1][0] << 16);
        words[1] = (columns[2][0] & 0xFFFF) | (columns[0][1] << 16);
        words[2] = (columns[1][1] & 0xFFFF) | (columns[2][1] << 16);
        words[3] = (columns[0][2] & 0xFFFF) | (columns[1][2] << 16);
        words[4] = columns[2][2];
        if (!pass)
        {
            for (uint32 index = 0; index < 5; ++index)
                xport_gte_write_control(8 + index, words[index]);
        }
        else
        {
            for (uint32 index = 0; index < 3; ++index)
                offset[index] = r_s32(0x1F8003E4 + 4 * index);
            for (uint32 index = 0; index < 3; ++index)
            {
                sint64 sum = (sint64)translation[index] + offset[index];
                if (sum < (-2147483647 - 1) || sum > 2147483647)
                    xport_mips_overflow_exception(0x800D23C8 + 4 * index);
                translation[index] = sum;
            }
            for (uint32 index = 0; index < 5; ++index)
                xport_gte_write_control(index, words[index]);
            for (uint32 index = 0; index < 3; ++index)
                xport_gte_write_control(5 + index, translation[index]);
        }
    }
}

uint32 sub_80093540(void)
{
    sint32 row, column, group, slot, x, y, length, numerator, scale, maximum, shade;
    uint32 vector[3], colour, product;
    FUNCTION_MARKER(0x80093540, "SCUS_942.40");
    w_u32(0x80116AE8, 0);
    for (group = 0; group < 6; ++group)
        for (slot = 3; slot >= 0; --slot)
            w_u32(0x8012B8A8 + group * 192 + slot * 48, 0);
    for (row = 0; row < 32; ++row)
    {
        for (column = 0; column < 16; ++column)
        {
            x = (column - 7) * 512;
            y = (row - 15) * 256;
            vector[0] = x;
            vector[1] = y;
            vector[2] = 0;
            sf_vector_length_native(vector, &length);
            numerator = (sint32)((4096 - (uint32)length) * 155) / 3;
            scale = numerator / 4096;
            if (x < 0)
                x = -x;
            if (y < 0)
                y = -y;
            maximum = x >= y ? x : y;
            product = (uint32)scale * (4096 - maximum / 4);
            if ((sint32)product < 0)
                shade = (sint32)(0 - (uint32)((sint32)(0 - product) >> 12));
            else
                shade = (sint32)product >> 12;
            if (shade < 0)
                shade = 0;
            else if (shade >= 32)
                shade = 31;
            colour = 0x8000 | shade | (shade << 5) | (shade << 10);
            w_u16(0x8013C190 + row * 32 + column * 2, colour);
        }
    }
    return 0;
}

uint32 sub_800BED9C(uint32 header, uint32 source, uint32 bytes)
{
    FUNCTION_MARKER(0x800BED9C, "SCUS_942.40");
    uint32 snapshot[70][6];
    uint32 bank, slot, offset, count, magic, records, index, word, record, kind;
    uint32 resource, current_bank, value;
    sint16 requested_bank, loaded_bank, transferred;
    if (r_u32(header + 8) == 0xFFFFFFFF)
    {
        slot = 8;
        while (slot < 16)
        {
            if (!r_u32(0x801311D0 + 4 * (slot - 8)))
                break;
            ++slot;
        }
        if (slot == 16)
            return 0;
        w_u32(header + 8, slot);
    }
    bank = r_u32(header + 8);
    if (!r_u32(0x8010DECC + 4 * bank))
        return 0;
    offset = r_u32(header + 4);
    count = r_u8(header + 12);
    magic = r_u32(header);
    records = header + offset;
    if (count > 70)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800BED9C: program count exceeds snapshot capacity: %u\n", count));
        abort();
    }
    for (index = 0; index < count; ++index)
        for (word = 0; word < 6; ++word)
            snapshot[index][word] = r_u32(records + 24 * index + 4 * word);
    requested_bank = r_s16(header + 8);
    w_u32(header, 0x56414270);
    current_bank = r_u32(header + 8);
    w_u32(header + 4, 7);
    resource = r_u32(0x8010DECC + 4 * current_bank);
    loaded_bank = (sint16)sub_800FDF94(header, requested_bank, resource);
    if (loaded_bank == -1)
        return 0;
    w_u32(header + 8, loaded_bank);
    if (bytes)
        transferred = (sint16)sub_800FE594(source, bytes, loaded_bank);
    else
        transferred = (sint16)sub_800FE3E4(source, loaded_bank);
    current_bank = r_u32(header + 8);
    w_u32(0x801163EC, header);
    w_u32(header, magic);
    w_u32(header + 4, records);
    w_u32(0x801163E8, current_bank);
    for (index = 0; index < count; ++index)
    {
        record = records + 24 * index;
        for (word = 0; word < 6; ++word)
            w_u32(record + 4 * word, snapshot[index][word]);
        kind = r_u16(record) & 31;
        if (kind - 7 >= 2 && kind - 9 >= 2)
        {
            w_u8(record + 2, bank);
            if (kind != 2)
            {
                value = r_u8(record + 7);
                w_u8(record + 3, value);
            }
        }
    }
    if (transferred == -1)
    {
        w_u32(header + 4, offset);
        w_u32(0x801163E8, 0xFFFFFFFF);
        w_u32(0x801163EC, 0);
        return 0;
    }
    if (bytes && transferred < 0)
        return 0;
    return header;
}

sint32 sub_8006DDEC(sint32 actor_address, uint32 mode_word)
{
    uint32 actor = (uint32)actor_address;
    uint32 root, state, record, selected, previous, source, destination, value;
    uint32 flags, index, vector[4];
    sint16 identity;
    sint32 count;
    uint8 mode = (uint8)mode_word;
    FUNCTION_MARKER(0x8006DDEC, "SCUS_942.40");
    root = r_u32(actor + 12);
    identity = r_s16(actor + 2);
    state = r_u32(root + 416);
    record = sub_80028C7C(identity);
    if (record)
    {
        if (mode != 1)
            return 1;
        if (!r_u32(state + 44))
        {
            value = r_u32(state + 48);
            w_u32(state + 48, 0);
            w_u32(state + 44, value);
        }
        selected = r_u32(state + 44);
        if (!selected)
            return 1;
        vector[0] = 0;
        value = (uint32)r_s8(record + 1);
        vector[1] = r_u32(selected + 20) - value;
        vector[2] = 0;
        vector[3] = 0; /* sf-animation-select-create-private-fourths repair */
        source = r_u32(r_u32(actor + 8) + 12);
        sf_transform_direction_native(source, 0, vector, vector);
        sub_80048420(selected + 60);
        sf_motion_state_update_native(selected + 60, vector);
        value = (uint32)r_s8(record);
        w_u32(state + 16, 0);
        w_u32(state + 12, 0 - (value << 12));
        value = (uint32)r_s8(record + 2);
        w_u32(state + 20, 0 - (value << 12));
        if ((uint8)sub_80035638(actor))
        {
            flags = r_u32(r_u32(actor + 16));
            if (flags & 0x100000)
                w_u32(state + 20, 0 - r_u32(state + 20));
            else if (flags & 4)
                w_u32(state + 20, 0 - (r_u32(state + 20) << 1));
        }
        previous = r_u32(state + 36);
        if (previous)
        {
            count = r_s32(previous + 364);
            w_u32(selected + 364, (uint32)count);
            if (count > 0)
            {
                index = 0;
                do
                {
                    source = r_u32(r_u32(state + 36) + 368);
                    destination = r_u32(selected + 368);
                    value = r_u32(source + 4 * index);
                    w_u32(destination + 4 * index, value);
                    count = r_s32(selected + 364);
                    index += 1;
                } while ((sint32)index < count);
            }
        }
        else
            w_u32(selected + 364, 0);
        w_u32(state + 36, selected);
        w_u8(state + 29, 1);
        w_u8(state + 30, 1);
        w_u8(state + 31, 1);
    }
    else
    {
        if (mode)
            return 1;
        if (!r_u32(state + 48))
        {
            value = r_u32(state + 44);
            w_u32(state + 44, 0);
            w_u32(state + 48, value);
        }
        selected = r_u32(state + 44);
        if (!selected || !r_u32(state + 36))
            return 1;
        vector[0] = 0;
        vector[1] = 0;
        vector[2] = 0;
        vector[3] = 0; /* sf-animation-select-create-private-fourths repair */
        previous = r_u32(state + 36);
        value = r_u32(previous + 128);
        source = r_u32(previous + 20);
        destination = r_u32(selected + 20);
        vector[1] = value - source + destination;
        sub_80048420(selected + 60);
        sf_motion_state_update_native(selected + 60, vector);
    }
    root = r_u32(actor + 12);
    value = r_u32(root + 288);
    source = r_u32(root + 272);
    w_u32(selected + 24, value - source);
    return 1;
}
