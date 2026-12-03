#include "game_draft.h"
#include "batch.h"

void sub_8005FCC8(void);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
#include <stdio.h>
#include <stdlib.h>

static sint32 sf_sound_play_position_values(sint32 channel, uint32 program, sint32 actor_address, uint32 position, const uint32 *native_position)
{
    sint16 volume, angle;
    uint32 bank_slot, slot, count, index;
    sint32 voice;
    if (channel == 3)
    {
        sub_800C087C(r_s32(0x8011E8AC), (sint16)program, -2, -2);
        return -1;
    }
    if (native_position)
        sf_sound_spatial_position_native(channel, program, (uint32)actor_address, native_position, &volume, &angle);
    else
        sf_sound_spatial_native(channel, program, (uint32)actor_address, position, &volume, &angle);
    bank_slot = 0x8011E8A0 + 4 * (uint32)channel;
    voice = sub_800BFC68(r_s32(bank_slot), (sint16)program, volume, angle);
    if ((sint16)voice == -1)
        voice = (sint32)program;
    if (actor_address && sub_800C2B84(r_s32(bank_slot), (sint16)voice))
    {
        for (index = 0; index < 10; ++index)
        {
            slot = 0x8011E8C8 + 12 * index;
            if (r_s32(slot) == -1)
            {
                count = r_u32(0x80116804);
                w_u32(slot, channel);
                w_u32(slot + 4, (sint32)(sint16)voice);
                w_u32(slot + 8, actor_address);
                w_u32(0x80116804, count + 1);
                break;
            }
        }
    }
    return (sint16)voice;
}

sint32 sub_8006BC98(sint32 channel, uint32 program, sint32 actor_address, uint32 position)
{
    FUNCTION_MARKER(0x8006BC98u, "SCUS_942.40");
    return sf_sound_play_position_values(channel, program, actor_address, position, NULL);
}

sint32 sf_sound_play_position_native(sint32 channel, uint32 sound, uint32 actor, const uint32 position[3])
{
    return sf_sound_play_position_values(channel, sound, (sint32)actor, 0, position);
}

sint32 sub_800C7628(uint32 target, uint32 flags)
{
    FUNCTION_MARKER(0x800C7628, "SCUS_942.40");
    if (!target)
        return 43;
    uint32 matrix = r_u32(target + 32);
    if (!matrix)
        return 43;
    uint32 first_child = r_u32(matrix + 36);
    uint32 second_child = r_u32(matrix + 40);
    uint32 combined = r_u32(matrix + 44);
    if (first_child)
        sub_800C7628(first_child, flags);
    combined |= flags;
    uint32 source = r_u32(matrix + 32);
    if (combined && source)
        sub_800C733C(source, matrix, target);
    else if (!source && (combined || !second_child))
    {
        uint32 words[8];
        for (uint32 index = 0; index < 8; ++index)
            words[index] = r_u32(matrix + 4 * index);
        for (uint32 index = 0; index < 8; ++index)
            w_u32(target + 4 * index, words[index]);
    }
    if (second_child)
        sub_800C7628(second_child, combined);
    w_u32(matrix + 44, 0);
    return 0;
}

static sint32 sf_archive_load_output(uint32 descriptor, uint32 output, uint32 *native_output, uint32 supplied, uint32 capacity)
{
    uint32 handle = descriptor, record, data, length, transferred;
    sint32 result;
    record = sub_800DE414(8);
    if (native_output)
        *native_output = record;
    else
        w_u32(output, record);
    if (!record)
        return 3;
    result = sf_file_length_native(handle, &length);
    if (result)
    {
        sf_file_close_native(&handle);
        goto release_record;
    }
    if (supplied)
    {
        if (capacity < length)
        {
            sub_800DDC34(1, 0, 0x800139E0, 216);
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800DF83C: supplied file buffer is too small\n"));
            abort();
        }
        w_u32(native_output ? *native_output : r_u32(output), supplied);
    }
    else
    {
        data = sub_800DE414(length);
        w_u32(native_output ? *native_output : r_u32(output), data);
        if (!r_u32(native_output ? *native_output : r_u32(output)))
            return 3;
    }
    data = r_u32(native_output ? *native_output : r_u32(output));
    result = sf_file_read_guest_native(handle, data, length, &transferred);
    if (result)
        sf_file_close_native(&handle);
    else
    {
        result = sf_file_close_native(&handle);
        if (!result)
            return 0;
    }
    sub_800DE4A4(r_u32(native_output ? *native_output : r_u32(output)));
release_record:
    sub_800DE4A4(native_output ? *native_output : r_u32(output));
    return result;
}

sint32 sub_800DF83C(uint32 descriptor, sint32 unused, uint32 output, uint32 supplied, uint32 capacity)
{
    FUNCTION_MARKER(0x800DF83C, "SCUS_942.40");
    return sf_archive_load_output(descriptor, output, NULL, supplied, capacity);
}

sint32 sf_archive_load_native(uint32 descriptor, uint32 *output, uint32 supplied, uint32 capacity)
{
    return sf_archive_load_output(descriptor, 0, output, supplied, capacity);
}

sint32 sf_file_load_descriptor_native(uint32 descriptor, sint32 unused, uint32 *output, uint32 supplied, uint32 capacity)
{
    return sf_archive_load_output(descriptor, 0, output, supplied, capacity);
}

uint32 sub_800D837C(void)
{
    FUNCTION_MARKER(0x800D837C, "SCUS_942.40");
    sf_native_pad_enable_analog();
    for (sint32 port = 0; port < 2; ++port)
    {
        uint32 input_offset = 34 * port;
        uint32 output_offset = 240 * port;
        uint32 output = 0x80122478 + output_offset;
        if (r_u8(0x80122659 + input_offset) == 128)
        {
            sub_800D7AEC(output, 0x8012265A + input_offset, port);
            sub_800D7AEC(output + 60, 0x80122662 + input_offset, port);
            sub_800D7AEC(output + 120, 0x8012266A + input_offset, port);
            sub_800D7AEC(output + 180, 0x80122672 + input_offset, port);
        }
        else
        {
            sub_800D7AEC(output, 0x80122658 + input_offset, port);
            w_u8(0x801224B5 + output_offset, 0);
            w_u8(0x801224F1 + output_offset, 0);
            w_u8(0x8012252D + output_offset, 0);
        }
    }
    return 0;
}

static sint32 sf_relative_transform_outputs(uint32 first, const uint32 *native_first, uint32 second, uint32 output, MATRIX *native_output)
{
    if (!native_first && first == second)
    {
        uint32 word0 = r_u32(0x8010E1EC);
        uint32 word1 = r_u32(0x8010E1F0);
        uint32 word2 = r_u32(0x8010E1F4);
        if (native_output)
            memcpy(native_output, &word0, sizeof(word0));
        else
            w_u32(output, word0);
        if (native_output)
            memcpy((uint8 *)native_output + 4, &word1, sizeof(word1));
        else
            w_u32(output + 4, word1);
        if (native_output)
            memcpy((uint8 *)native_output + 8, &word2, sizeof(word2));
        else
            w_u32(output + 8, word2);
        word0 = r_u32(0x8010E1F8);
        word1 = r_u32(0x8010E1FC);
        word2 = r_u32(0x8010E200);
        if (native_output)
            memcpy((uint8 *)native_output + 12, &word0, sizeof(word0));
        else
            w_u32(output + 12, word0);
        if (native_output)
            memcpy((uint8 *)native_output + 16, &word1, sizeof(word1));
        else
            w_u32(output + 16, word1);
        if (native_output)
            memcpy((uint8 *)native_output + 20, &word2, sizeof(word2));
        else
            w_u32(output + 20, word2);
        word0 = r_u32(0x8010E204);
        word1 = r_u32(0x8010E208);
        if (native_output)
            memcpy((uint8 *)native_output + 24, &word0, sizeof(word0));
        else
            w_u32(output + 24, word0);
        if (native_output)
            memcpy((uint8 *)native_output + 28, &word1, sizeof(word1));
        else
            w_u32(output + 28, word1);
    }
    else if (!second)
    {
        for (uint32 offset = 0; offset < 32; offset += 16)
        {
            uint32 word0 = native_first ? native_first[offset / 4] : r_u32(first + offset);
            uint32 word1 = native_first ? native_first[offset / 4 + 1] : r_u32(first + offset + 4);
            uint32 word2 = native_first ? native_first[offset / 4 + 2] : r_u32(first + offset + 8);
            uint32 word3 = native_first ? native_first[offset / 4 + 3] : r_u32(first + offset + 12);
            if (native_output)
                memcpy((uint8 *)native_output + offset, &word0, sizeof(word0));
            else
                w_u32(output + offset, word0);
            if (native_output)
                memcpy((uint8 *)native_output + offset + 4, &word1, sizeof(word1));
            else
                w_u32(output + offset + 4, word1);
            if (native_output)
                memcpy((uint8 *)native_output + offset + 8, &word2, sizeof(word2));
            else
                w_u32(output + offset + 8, word2);
            if (native_output)
                memcpy((uint8 *)native_output + offset + 12, &word3, sizeof(word3));
            else
                w_u32(output + offset + 12, word3);
        }
    }
    else if (!first && !native_first)
    {
        if (native_output)
            sf_inverse_matrix_guest_native(second, native_output);
        else
            sub_800DA474(second, output);
    }
    else
    {
        MATRIX inverse, right_value;
        sf_inverse_matrix_guest_native(second, &inverse);
        /* padding is discarded by the GTE rotation register */
        ((uint8 *)&inverse)[18] = 0;
        ((uint8 *)&inverse)[19] = 0;
        MATRIX *right;
        if (native_first)
        {
            memcpy(&right_value, native_first, sizeof(right_value));
            right = &right_value;
        }
        else
            right = (MATRIX *)psx_addr(first, 32);
        MATRIX *destination = native_output ? native_output : (MATRIX *)psx_addr(output, 32);
        if (!right || !destination)
            abort();
        CompMatrixLV(&inverse, right, destination);
    }
    if (native_output)
    {
        uint16 xy = (uint16)native_output->m[0][1];
        uint16 yz = (uint16)native_output->m[1][2];
        native_output->m[0][1] = (sint16)(0u - xy);
        uint16 yx = (uint16)native_output->m[1][0];
        native_output->m[1][2] = (sint16)(0u - yz);
        uint32 y = (uint32)native_output->t[1];
        native_output->m[1][0] = (sint16)(0u - yx);
        uint16 zy = (uint16)native_output->m[2][1];
        native_output->t[1] = (sint32)(0u - y);
        native_output->m[2][1] = (sint16)(0u - zy);
    }
    else
    {
        uint32 xy = r_u16(output + 2);
        uint32 yz = r_u16(output + 10);
        w_u16(output + 2, (uint16)(0 - xy));
        uint32 yx = r_u16(output + 6);
        w_u16(output + 10, (uint16)(0 - yz));
        uint32 y = r_u32(output + 24);
        w_u16(output + 6, (uint16)(0 - yx));
        uint32 zy = r_u16(output + 14);
        w_u32(output + 24, 0 - y);
        w_u16(output + 14, (uint16)(0 - zy));
    }
    return 0;
}

sint32 sub_800DBBD4(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DBBD4, "SCUS_942.40");
    return sf_relative_transform_outputs(first, NULL, second, output, NULL);
}

sint32 sf_relative_transform_guest_native(uint32 first, uint32 second, MATRIX *output)
{
    if (!output)
        abort();
    return sf_relative_transform_outputs(first, NULL, second, 0, output);
}

sint32 sf_relative_transform_local_native(const uint32 first[9], uint32 second, MATRIX *output)
{
    return sf_relative_transform_outputs(0, first, second, 0, output);
}

sint32 sub_8005F090(void)
{
    uint32 frame, table = 0, player = 0, entity, health_node, count;
    sint32 recent, cursor, candidate, health;
    FUNCTION_MARKER(0x8005F090u, "SCUS_942.40");
    frame = r_u32(0x80116A88u);
    if (frame - r_u32(0x801168CCu) < 2u)
        return 1;
    recent = r_s16(0x801167A4u);
    w_u8(0x80116988u, 0);
    if (recent >= 0 && frame - r_u32(0x801167A8u) < 20u)
        w_u8(0x80116988u, 1);
    w_u8(0x801168E4u, 0);
    w_u16(0x8011690Eu, 0);
    for (cursor = 0; cursor < 6; ++cursor)
    {
        candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
        if (candidate >= 0)
        {
            w_u16(0x8011690Eu, (uint16)(cursor + 1));
            break;
        }
    }
    if (candidate >= 0)
    {
        table = r_u32(0x80115CCCu);
        player = r_u32(0x80116AB0u);
    }
    while (candidate >= 0)
    {
        entity = r_u32(table + 76u * (uint32)candidate + 52u);
        health_node = r_u32(entity + 24u);
        count = r_u8(0x80116988u);
        health = r_s16(health_node + 8u);
        w_u8(0x80116988u, (uint8)(count + 1u));
        if (health > 0 && (uint32)r_s16(r_u32(entity + 20u)) == player)
            w_u8(0x801168E4u, (uint8)(r_u8(0x801168E4u) + 1u));
        cursor = r_s16(0x8011690Eu);
        candidate = -1;
        for (; cursor < 6; ++cursor)
        {
            candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
            if (candidate >= 0)
            {
                w_u16(0x8011690Eu, (uint16)(cursor + 1));
                break;
            }
        }
    }
    frame = r_u32(0x80116A88u);
    w_u32(0x801168CCu, frame);
    return (sint32)frame;
}

uint32 sub_800D8B9C(uint32 records, uint32 owner, uint32 flags)
{
    FUNCTION_MARKER(0x800D8B9C, "SCUS_942.40");
    sint32 initialized = r_s16(0x801165CA);
    sint32 slot = -1;
    if (initialized == -1)
        sub_800D9054();
    if (records != 0xFFFFFFFF)
    {
        sint32 count = r_s16(0x801165C8);
        if (count > 0)
        {
            uint32 entry = r_u32(0x801168A8);
            for (sint32 index = 0; index < count; ++index)
            {
                uint32 identity = r_u32(entry);
                if (!identity)
                    break;
                if (identity == records)
                {
                    slot = index;
                    break;
                }
                entry += 4;
            }
        }
    }
    if (slot == -1)
    {
        slot = r_s16(0x801165CA);
        uint32 allocation = sub_800DE414(120);
        sint32 current = r_s16(0x801165CA);
        uint32 objects = r_u32(0x801168AC);
        uint32 offset = (uint32)current << 2;
        w_u32(objects + offset, allocation);
        uint32 identities = r_u32(0x801168A8);
        w_u16(0x801165CA, current + 1);
        w_u32(identities + offset, records);
        w_u32(allocation + 40, flags);
        w_u32(allocation + 116, 0xFFFFFFFF);
        if (flags & 0x00400000)
            sub_800CBBD8(records);
    }
    uint32 objects = r_u32(0x801168AC);
    uint32 object = r_u32(objects + ((uint32)slot << 2));
    w_u32(object + 32, 0);
    w_u32(object + 36, 0);
    w_u32(object + 44, 0);
    if (owner)
        w_u32(owner + 16, object);
    return object;
}

static const char *sf_archive_name_view_native(uint32 address)
{
    const char *text = sf_file_string_native(address);
    if (!text)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Archive name exceeds a contiguous guest string span\n"));
        abort();
    }
    return text;
}

uint32 sf_archive_names_match_native(uint32 first, uint32 second)
{
    const char *left = sf_archive_name_view_native(first);
    const char *right = sf_archive_name_view_native(second);
    return strcmp(left, right) == 0;
}

static sint32 sf_archive_find_core_native(uint32 archive, uint32 archive_data, uint32 name, const char *text, uint32 output_valid, uint32 *output)
{
    uint32 header, offset = 0u, index = 0u, names, candidate, table, data, entry;
    uint8 character;
    if (!archive && !archive_data)
        return 1;
    header = archive_data ? archive_data : r_u32(archive);
    if (!header)
        return 1;
    if (!name && !text)
        return 1;
    if (!output_valid)
        return 1;
    if (r_s32(header + 4u) <= 0)
        return 5;
    do
    {
        header = archive_data ? archive_data : r_u32(archive);
        names = r_u32(header + 12u);
        candidate = header + names + offset;
        if (text ? strcmp(text, sf_archive_name_view_native(candidate)) == 0 : sf_archive_names_match_native(name, candidate))
            break;
        header = archive_data ? archive_data : r_u32(archive);
        names = header + r_u32(header + 12u);
        do
        {
            character = r_u8(names + offset);
            ++offset;
        } while (character);
        header = archive_data ? archive_data : r_u32(archive);
        ++index;
    } while ((sint32)index < r_s32(header + 4u));
    header = archive_data ? archive_data : r_u32(archive);
    if ((sint32)index >= r_s32(header + 4u))
        return 5;
    table = header + r_u32(header + 8u) + 4u * index;
    data = r_u32(header + 16u);
    entry = r_u32(table);
    *output = header + data + entry;
    return 0;
}

sint32 sub_800DFD64(sint32 a1, sint32 a2, uint32 a3)
{
    uint32 value;
    sint32 result;
    FUNCTION_MARKER(0x800DFD64u, "SCUS_942.40");
    result = sf_archive_find_core_native((uint32)a1, 0, (uint32)a2, NULL, a3 != 0u, &value);
    if (!result)
        w_u32(a3, value);
    return result;
}

uint32 sf_archive_find_native(uint32 archive, uint32 name, uint32 *result)
{
    return (uint32)sf_archive_find_core_native(archive, 0, name, NULL, result != NULL, result);
}

uint32 sf_archive_find_text_native(uint32 archive, const char *name, uint32 *result)
{
    return (uint32)sf_archive_find_core_native(archive, 0, 0u, name, result != NULL, result);
}

uint32 sf_archive_find_data_native(uint32 data, uint32 name, uint32 *result)
{
    return sf_archive_find_core_native(0, data, name, NULL, result != NULL, result);
}

sint32 sub_80045554(sint32 index, sint32 count)
{
    uint32 descriptor, entry, capacity, flags, first, second, limit, overflow;
    uint32 accepted = (uint32)count;
    FUNCTION_MARKER(0x80045554, "SCUS_942.40");
    descriptor = 0x8010C38D + 32 * (uint32)index;
    entry = 0x8012F0B0 + 4 * (uint32)index;
    capacity = r_u8(descriptor);
    if (capacity)
    {
        flags = r_u32(descriptor + 3) & 7;
        if (flags)
        {
            first = r_u16(entry);
            second = r_u16(entry + 2);
            if (first >= capacity * (flags + 1))
                return 0;
            first += accepted;
            limit = capacity * flags;
            overflow = first - limit;
            if ((sint32)limit < (sint32)first)
            {
                first = limit;
                if (overflow)
                {
                    second += overflow;
                    if ((sint32)capacity < (sint32)second)
                    {
                        accepted -= second - capacity;
                        second = capacity;
                    }
                    w_u16(entry + 2, (uint16)second);
                }
            }
            second = r_u16(entry + 2);
            w_u16(entry, (uint16)first);
            if (!second)
                sub_800463D0(index);
        }
        else
        {
            first = r_u16(entry + 2) + accepted;
            w_u16(entry + 2, (uint16)first);
            capacity = r_u8(descriptor);
            first = (uint16)first;
            if (first > capacity)
            {
                accepted -= first - capacity;
                w_u16(entry + 2, (uint16)capacity);
            }
        }
    }
    else
    {
        first = r_u16(entry + 2) + accepted;
        w_u16(entry + 2, (uint16)first);
    }
    if ((uint32)index == r_u32(0x80115FB8))
        sub_8003FDD0();
    return (sint32)accepted;
}

sint32 sub_80087528(uint32 object)
{
    FUNCTION_MARKER(0x80087528, "SCUS_942.40");
    uint32 count = r_u16(object + 12);
    uint32 packet = r_u32(object);
    uint32 index = 0;
    if (count)
    {
        do
        {
            uint8 red = r_u8(packet + 20);
            uint8 target_red = r_u8(object + 16);
            uint8 target_green = r_u8(object + 17);
            uint8 green = r_u8(packet + 21);
            sint32 red_step = (target_red - red) / 8;
            sint32 green_step = (target_green - green) / 8;
            uint8 target_blue = r_u8(object + 18);
            uint8 blue = r_u8(packet + 22);
            sint32 blue_step = (target_blue - blue) / 8;
            if (red_step)
                w_u8(packet + 20, red + red_step);
            else if (red < target_red)
                w_u8(packet + 20, red + 1);
            else if (target_red < red)
                w_u8(packet + 20, red - 1);
            if (green_step)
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
            if (blue_step)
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
            ++index;
            count = r_u16(object + 12);
            packet += 44;
        } while (index < count);
    }
    return 0;
}

uint32 sub_8002A634(sint16 object_index, sint16 expected_type)
{
    sint32 count;
    uint32 objects, types, row, index = 0;
    FUNCTION_MARKER(0x8002A634u, "SCUS_942.40");
    count = r_s32(0x80116A5C);
    if (count > 0)
    {
        objects = r_u32(0x80115CCC);
        types = r_u32(0x80116B98);
        row = objects;
        do
        {
            uint32 actor = r_u32(objects + 76u * (uint32)(sint16)index + 52);
            if (actor != 0 && r_u32(actor + 8) != 0)
            {
                sint32 matches;
                if (index == 666)
                    matches = expected_type == 666;
                else
                {
                    uint32 type_index = r_u32(row);
                    matches = expected_type == r_s16(types + 20u * type_index);
                }
                if (matches && r_u32(row + 48) == (uint32)object_index)
                {
                    uint32 candidate = r_u32(row + 52);
                    if (candidate != 0 && r_u8(candidate + 34) != 4)
                        return candidate;
                }
            }
            count = r_s32(0x80116A5C);
            index += 1;
            row += 76;
        } while ((sint32)index < count);
    }
    objects = r_u32(0x80115CCC);
    return r_u32(objects + 76u * (uint32)object_index + 52);
}

void sub_800156DC(uint32 source, uint32 destination)
{
    uint32 selected = 0, priority, index, row, output;
    uint16 event;
    sint32 count;
    FUNCTION_MARKER(0x800156DC, "SCUS_942.40");
    count = r_s32(source);
    if (count)
    {
        for (priority = 0; priority < 5; ++priority)
        {
            row = source + 4;
            output = destination + 28 * selected + 4;
            for (index = 0; (sint32)index < count; ++index, row += 28)
            {
                if (r_u16(row + 2) != priority)
                    continue;
                event = r_u16(row);
                if (!event)
                    continue;
                if (r_u8(0x801168D8))
                {
                    if (event == 10 || event == 17)
                        continue;
                }
                ++selected;
                sub_800C6E48(output, row, 7);
                output += 28;
                w_u16(row, 0);
            }
        }
    }
    w_u32(source, 0);
    w_u32(destination, selected);
}

static sint32 sf_motion_accumulate_values(uint32 entity, uint32 vector, const uint32 *native_vector)
{
    uint32 body, delta[3], index, addend, value;
    sint32 scale;
    if (!entity)
        return 0;
    body = r_u32(entity + 12u);
    if (!body)
        return 0;
    scale = r_s32(body + 260u);
    if (scale > 0 && scale != 4096)
    {
        delta[0] = (uint32)sub_800C6D90((native_vector ? (sint32)native_vector[0] : r_s32(vector)), scale);
        delta[1] = (uint32)sub_800C6D90((native_vector ? (sint32)native_vector[1] : r_s32(vector + 4u)), scale);
        delta[2] = (uint32)sub_800C6D90((native_vector ? (sint32)native_vector[2] : r_s32(vector + 8u)), scale);
        for (index = 0; index < 3; ++index)
        {
            body = r_u32(entity + 12u);
            value = r_u32(body + 112u + 4u * index);
            w_u32(body + 112u + 4u * index, value + delta[index]);
        }
    }
    else
    {
        for (index = 0; index < 3; ++index)
        {
            body = r_u32(entity + 12u);
            addend = (native_vector ? native_vector[index] : r_u32(vector + 4u * index));
            value = r_u32(body + 112u + 4u * index);
            w_u32(body + 112u + 4u * index, value + addend);
        }
    }
    return 1;
}

sint32 sub_8002254C(uint32 entity, uint32 vector)
{
    FUNCTION_MARKER(0x8002254Cu, "SCUS_942.40");
    return sf_motion_accumulate_values(entity, vector, NULL);
}

sint32 sf_motion_accumulate_native(uint32 actor, const uint32 response[3])
{
    return sf_motion_accumulate_values(actor, 0, response);
}

sint32 sub_800D97D4(uint32 vector, sint32 scale, uint32 output)
{
    FUNCTION_MARKER(0x800D97D4, "SCUS_942.40");
    sint32 length;
    sf_vector_length_guest_native(vector, &length);
    if (!length)
        return 7;
    for (uint32 index = 0; index != 3; ++index)
    {
        uint32 component = r_u32(vector + index * 4);
        sint32 numerator = component * (uint32)scale;
        if (length == -1 && numerator == (sint32)0x80000000)
            xport_mips_break(6);
        w_u32(output + index * 4, numerator / length);
    }
    return 0;
}

static sint32 sf_project_position_values(uint32 position, uint32 view, uint32 output, const uint32 *native_position, uint32 *native_output)
{
    uint16 width, height;
    uint32 matrix[8];
    MATRIX camera_matrix, inverse = {0};
    sf_display_dimensions_native(&width, &height);
    sf_camera_matrix_native(r_u32(view), matrix);
    memcpy(&camera_matrix, matrix, sizeof(camera_matrix));
    sf_inverse_matrix_native(&camera_matrix, &inverse);
    memcpy(matrix, &inverse, sizeof(inverse));
    if (native_output)
    {
        uint32 input[3];
        input[0] = native_position ? native_position[0] : r_u32(position);
        input[1] = native_position ? native_position[1] : r_u32(position + 4);
        input[2] = native_position ? native_position[2] : r_u32(position + 8);
        sf_transform_position_matrix_native(input, matrix, native_output);
    }
    else
        sf_transform_matrix_native_guest(position, matrix, output);
    if ((sint16)width == 0)
        return 7;
    sint32 depth = (native_output ? (sint32)native_output[2] : r_s32(output + 8));
    if (!depth)
        return 7;
    sint32 ratio = sub_800C6D90((native_output ? (sint32)native_output[0] : r_s32(output)), depth);
    uint16 projection = r_u16(view + 4);
    sint32 x = sub_800C6D4C(ratio, projection);
    sint32 y = (native_output ? (sint32)native_output[1] : r_s32(output + 4));
    depth = (native_output ? (sint32)native_output[2] : r_s32(output + 8));
    if (native_output)
        native_output[0] = x;
    else
        w_u32(output, x);
    ratio = sub_800C6D90(y, depth);
    uint32 vertical_scale = (uint32)(sint32)(sint16)height << 2;
    sint32 numerator = (uint32)ratio * vertical_scale;
    sint32 denominator = 3 * (sint16)width;
    sint32 quotient = numerator / denominator;
    projection = r_u16(view + 4);
    if (native_output)
        native_output[1] = sub_800C6D4C(quotient, projection);
    else
        w_u32(output + 4, sub_800C6D4C(quotient, projection));
    return 1;
}

sint32 sub_800CB424(uint32 position, uint32 view, uint32 output)
{
    FUNCTION_MARKER(0x800CB424u, "SCUS_942.40");
    return sf_project_position_values(position, view, output, NULL, NULL);
}

sint32 sf_project_position_native(uint32 position, uint32 camera, sint32 output[3])
{
    return sf_project_position_values(position, camera, 0, NULL, (uint32 *)output);
}

sint32 sf_project_position_inplace_native(sint32 position[3], uint32 camera)
{
    return sf_project_position_values(0, camera, 0, (const uint32 *)position, (uint32 *)position);
}

static sint32 sf_marker_indicator_values(uint32 position, const VECTOR *native_position)
{
    sint32 magnitude;
    uint32 phase, shade, colour, x, y, packed, radius, result;
    if (position == 0u && !native_position)
        goto inactive;
    magnitude = (native_position ? native_position->vx : r_s32(position));
    if (magnitude < 0)
        magnitude = (sint32)(0u - (uint32)magnitude);
    if (magnitude >= 24)
        goto inactive;
    magnitude = (native_position ? native_position->vy : r_s32(position + 4u));
    if (magnitude < 0)
        magnitude = (sint32)(0u - (uint32)magnitude);
    if (magnitude >= 20)
        goto inactive;
    phase = ~r_u32(0x801169A4u) & 7u;
    shade = phase << 5;
    colour = ((shade | 31u) << 16) | (shade << 8) | shade | 0x28000000u;
    w_u32(0x80135E04u, colour);
    radius = phase >> 1;
    y = (native_position ? (uint16)native_position->vy : r_u16(position + 4u));
    x = (native_position ? (uint16)native_position->vx : r_u16(position));
    packed = ((x + 0xFF67u) & 0xFFFFu) | (((y + 0x50u) & 0xFFFFu) << 16);
    sub_8003B138(0x80135DF8u, (sint32)packed, (sint16)radius, radius);
    result = r_u8(0x80135E07u) | 2u;
    w_u8(0x80135E07u, result);
    return result;
inactive:
    w_u32(0x80135E08u, 0x04000400u);
    w_u32(0x80135E0Cu, 0x04000400u);
    w_u32(0x80135E10u, 0x04000400u);
    return 0x04000400;
}

sint32 sub_8003CED0(uint32 position)
{
    FUNCTION_MARKER(0x8003CED0u, "SCUS_942.40");
    return sf_marker_indicator_values(position, NULL);
}

sint32 sf_marker_indicator_native(const VECTOR *position)
{
    return sf_marker_indicator_values(0, position);
}

sint32 sub_8008BD14(void)
{
    uint32 index, offset, clock;
    FUNCTION_MARKER(0x8008BD14, "SCUS_942.40");
    for (offset = 0; offset < 12; offset += 6)
    {
        w_u16(0x80121758 + offset, 0xFFFF);
        w_u16(0x8012175C + offset, 0xFFFF);
        w_u16(0x8012175A + offset, 0xFFFF);
    }
    for (offset = 0; offset < 32; offset += 8)
    {
        w_u16(0x80121738 + offset, 0xFFFF);
        w_u8(0x8012173A + offset, 0);
        w_u8(0x8012173B + offset, 0);
        w_u16(0x8012173C + offset, 0);
        w_u16(0x8012173E + offset, 0);
    }
    clock = r_u32(0x80116A88);
    w_u32(0x8011683C, 0);
    w_u32(0x80116840, 0);
    w_u32(0x80116B2C, 0);
    w_u32(0x80116B20, 0);
    w_u32(0x801168C8, clock);
    for (index = 0; index < 27; ++index)
    {
        w_u16(0x80121764 + 2 * index, 0xFFFF);
        w_u8(0x8012179C + index, 0);
    }
    w_u16(0x80116834, 0xFFFF);
    w_u8(0x80116838, 0);
    w_u8(0x80116844, 0);
    w_u8(0x80116848, 0);
    w_u8(0x80116960, 0);
    sub_8008BE80(0);
    sub_8008BE90(0);
    sub_8008D624(0);
    sub_80091CF8(0);
    sub_8008DE18(0);
    sub_80090614(0);
    return sub_80091220(0);
}

static sint32 sf_view_matrix_values(uint32 view, uint32 matrix, uint32 *native_matrix)
{
    uint32 source = r_u32(view);
    w_u32(view + 24, 0);
    uint32 words[4];
    for (uint32 group = 0; group < 2; ++group)
    {
        for (uint32 index = 0; index < 4; ++index)
            words[index] = r_u32(source + 16 * group + 4 * index);
        for (uint32 index = 0; index < 4; ++index)
            w_u32(view + 28 + 16 * group + 4 * index, words[index]);
    }
    uint16 screen = r_u16(view + 4);
    sub_800E95B4(screen);
    sub_800E9F84(view + 104);
    uint32 pass = 0;
    for (;;)
    {
        sint32 last;
        if (native_matrix)
        {
            last = -(sint32)(native_matrix[3] >> 16);
            for (uint32 index = 0; index < 4; ++index)
                native_matrix[index] = (native_matrix[index] & 0xFFFFu) | ((0u - (native_matrix[index] >> 16)) << 16);
            native_matrix[6] = 0u - native_matrix[6];
        }
        else
        {
            uint32 row0 = r_u16(matrix + 2);
            uint32 row2 = r_u16(matrix + 10);
            w_u16(matrix + 2, 0 - row0);
            uint32 row1 = r_u16(matrix + 6);
            w_u16(matrix + 10, 0 - row2);
            uint32 translation_y = r_u32(matrix + 24);
            w_u16(matrix + 6, 0 - row1);
            last = r_u16(matrix + 14);
            w_u32(matrix + 24, 0 - translation_y);
            last = -last;
            w_u16(matrix + 14, last);
        }
        if (pass)
            return last;
        if (native_matrix)
            sf_render_matrix_setup_native(native_matrix);
        else
            sub_800C6F44(matrix);
        pass = 1;
    }
}

sint32 sub_800C8C8C(uint32 view, uint32 matrix)
{
    FUNCTION_MARKER(0x800C8C8C, "SCUS_942.40");
    return sf_view_matrix_values(view, matrix, NULL);
}

sint32 sf_view_matrix_native(uint32 view, const sint16 rotation[9], const uint32 translation[3])
{
    uint32 matrix[8];
    for (uint32 index = 0; index < 4; ++index)
        matrix[index] = (uint16)rotation[2 * index] | ((uint32)(uint16)rotation[2 * index + 1] << 16);
    matrix[4] = (uint16)rotation[8];
    matrix[5] = translation[0];
    matrix[6] = translation[1];
    matrix[7] = translation[2];
    return sf_view_matrix_values(view, 0, matrix);
}

sint32 sub_8005AD04(sint32 a1, sint32 a2)
{
    uint32 actor = (uint32)a1;
    uint32 control;
    sint32 identity;
    FUNCTION_MARKER(0x8005AD04u, "SCUS_942.40");
    if ((sint32)((r_u32(r_u32(actor + 20u) + 4u) >> 3) & 1u) == a2)
        return 666;
    identity = r_s16(actor + 2u);
    if (identity != 666)
    {
        uint32 type = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
        uint32 types = r_u32(0x80116B98u);
        if (r_s16(types + 20u * type) == 3)
            return 3;
    }
    if (!r_u32(0x80115FE8u))
    {
        if (a2)
        {
            if (r_s16(r_u32(actor + 24u) + 8u) > 0)
            {
                sub_8003D000(identity);
                sub_80059F4C(actor);
            }
        }
        else
            sub_8003CCD8(identity);
    }
    control = r_u32(actor + 20u);
    w_u32(control + 4u, (r_u32(control + 4u) & 0xFFFFFFF7u) | (((uint32)a2 & 1u) << 3));
    return (sint32)(((uint32)a2 & 1u) << 3);
}

static sint32 sf_vector_orient_values(uint32 vector, uint32 angles, uint32 output, const sint32 *native_vector, const uint32 *native_angles, sint32 *native_output)
{
    if ((native_vector ? native_vector[0] : r_u32(vector)) || (native_vector ? native_vector[1] : r_u32(vector + 4u)) || (native_vector ? native_vector[2] : r_u32(vector + 8u)))
    {
        SVECTOR rotation_angles;
        rotation_angles.vx = (sint16)(0u - (native_angles ? native_angles[0] : r_u32(angles)));
        rotation_angles.vy = (sint16)(native_angles ? native_angles[1] : r_u32(angles + 4u));
        rotation_angles.vz = (sint16)(0u - (native_angles ? native_angles[2] : r_u32(angles + 8u)));
        rotation_angles.pad = 0;
        /* private matrix pad is ignored by GTE control register 4 */
        MATRIX rotation = {0};
        RotMatrixYXZ(&rotation_angles, &rotation);
        rotation.m[0][1] = (sint16)(0u - (uint16)rotation.m[0][1]);
        rotation.m[1][0] = (sint16)(0u - (uint16)rotation.m[1][0]);
        rotation.m[1][2] = (sint16)(0u - (uint16)rotation.m[1][2]);
        rotation.m[2][1] = (sint16)(0u - (uint16)rotation.m[2][1]);
        VECTOR native_input;
        VECTOR *input;
        if (native_vector)
        {
            native_input.vx = native_vector[0];
            native_input.vy = native_vector[1];
            native_input.vz = native_vector[2];
            input = &native_input;
        }
        else
        {
            input = (VECTOR *)psx_addr(vector, 12);
            if (!input)
                abort();
        }
        VECTOR result;
        ApplyMatrixLV(&rotation, input, &result);
        if (native_output)
        {
            native_output[0] = result.vx;
            native_output[1] = result.vy;
            native_output[2] = result.vz;
        }
        else
        {
            w_u32(output, result.vx);
            w_u32(output + 4u, result.vy);
            w_u32(output + 8u, result.vz);
        }
    }
    else
    {
        uint32 x = (native_vector ? native_vector[0] : r_u32(vector));
        uint32 y = (native_vector ? native_vector[1] : r_u32(vector + 4u));
        uint32 z = (native_vector ? native_vector[2] : r_u32(vector + 8u));
        if (native_output)
        {
            native_output[0] = (sint32)x;
            native_output[1] = (sint32)y;
            native_output[2] = (sint32)z;
        }
        else
        {
            uint32 pad = r_u32(vector + 12u);
            w_u32(output, x);
            w_u32(output + 4u, y);
            w_u32(output + 8u, z);
            w_u32(output + 12u, pad);
        }
    }
    return 0;
}

sint32 sub_800E098C(uint32 vector, uint32 angles, uint32 output)
{
    FUNCTION_MARKER(0x800E098Cu, "SCUS_942.40");
    return sf_vector_orient_values(vector, angles, output, NULL, NULL, NULL);
}

void sf_vector_orient_native(const sint32 vector[3], const uint32 orientation[3], sint32 output[3])
{
    sf_vector_orient_values(0, 0, 0, vector, orientation, output);
}

sint32 sub_80081CB4(sint32 identity)
{
    uint32 object, record, frame, index, free_count, available, flags, state;
    sint32 count;
    FUNCTION_MARKER(0x80081CB4u, "SCUS_942.40");
    record = r_u32(0x80116994u) + 60u * (uint32)identity;
    count = r_s32(0x80116950u);
    object = r_u32(record);
    if (count > 0)
    {
        frame = r_u32(0x80116084u);
        record = r_u32(0x80116A8Cu);
        for (index = 0u; (sint32)index < count; ++index, record += 20u)
        {
            if (r_u32(record + 4u) != object)
                continue;
            state = r_u32(record + 16u);
            if (state == 0u)
            {
                free_count = r_u32(0x801169E4u);
                w_u32(record + 16u, frame);
                w_u32(0x801169E4u, free_count + 1u);
            }
            else if ((sint32)state < 0)
            {
                free_count = r_u32(0x801169E4u);
                available = r_u32(0x80116A50u);
                w_u32(record + 4u, 0u);
                w_u32(record + 12u, 0xFFFFFFFFu);
                w_u32(record + 16u, 1u);
                w_u32(0x801169E4u, free_count + 1u);
                w_u32(0x80116A50u, available + 1u);
            }
        }
    }
    sub_80082ED4(identity);
    state = r_u32(object + 16u);
    flags = r_u32(state + 32u);
    if ((flags >> 24) == 128u)
        w_u32(state + 32u, flags & 0x7FFFFFFFu);
    return sub_80081E20(object);
}

sint32 sub_800287AC(uint32 entity, uint32 data, uint32 state)
{
    FUNCTION_MARKER(0x800287ACu, "SCUS_942.40");
    uint32 best_priority = 255u;
    sint32 best_kind = -1;
    sint32 count = r_s16(data + 42u);
    if (count > 0)
    {
        uint32 controller = r_u32(entity + 16u);
        uint32 row = r_u32(data + 24u);
        uint32 flags = r_u32(controller);
        sint32 index;
        for (index = 0; index < count; ++index, row += 24u)
        {
            sint32 kind = r_s16(row + 2u);
            sint32 selector;
            if (!(flags & (1u << ((uint32)kind & 31u))))
                continue;
            if (best_priority < r_u8(row + 12u))
                continue;
            selector = r_s16(row);
            if (selector > 0 && selector != r_u8(state + 1u))
                continue;
            if ((r_u32(row + 4u) & 0xFFFF0000u) != 0xFFFF0000u || r_u8(row + 8u) != 255u || (r_u32(row + 12u) & 0xFFFFFF00u) != 0u || r_u32(row + 16u) != 0u || r_u8(row + 20u) != 0u)
            {
                best_priority = r_u8(row + 12u);
                best_kind = r_s16(row + 2u);
            }
        }
    }
    return best_kind != -1 ? best_kind : 0;
}

sint32 sub_800356CC(uint32 actor)
{
    sint32 identity;
    uint32 player, state, kind, flags, body;
    FUNCTION_MARKER(0x800356CCu, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    player = r_u32(0x801169D4u);
    if ((uint32)identity != player)
        return 0;
    state = r_u32(actor + 16u);
    kind = r_u8(state + 8u);
    if (kind != 4u)
    {
        flags = r_u32(state);
        if ((flags & 0x1000u) == 0u && kind != 10u && (flags & 0x8000u) == 0u && kind != 12u && kind != 2u)
            return 0;
    }
    if ((uint8)sub_8003566C(actor) != 0u)
        return 0;
    body = r_u32(actor + 12u);
    flags = r_u32(body + 404u);
    if ((flags & 0x100u) != 0u && r_s32(body + 36u) > -94662)
        return 0;
    if ((flags & 0x80000u) != 0u)
        return 0;
    state = r_u32(actor + 16u);
    kind = r_u8(state + 8u);
    return kind != 9u && kind != 6u;
}

sint32 sub_800C8A9C(uint32 callback, sint32 ticks, uint32 subject)
{
    FUNCTION_MARKER(0x800C8A9Cu, "SCUS_942.40");
    uint32 result, node, record;
    sint32 offset, index;
    result = r_u8(0x801164EC);
    node = r_u32(0x801164CC);
    if (result)
    {
        for (offset = 132; offset >= 0; offset -= 12)
            w_u32(0x80130078 + (uint32)offset, 0);
        result = offset;
        w_u8(0x801164EC, 0);
    }
    while (node)
    {
        record = r_u32(node);
        result = r_u32(record);
        if (result == callback)
        {
            result = r_u32(record + 8);
            if (result == subject)
            {
                if (ticks)
                    w_u32(record + 4, ticks);
                else
                {
                    result = sub_800DE6E0(0x801164CC, node);
                    w_u32(record, 0);
                }
                return result;
            }
        }
        node = r_u32(node + 8);
    }
    if (!ticks)
        return result;
    for (index = 0; index < 12; ++index)
    {
        record = 0x80130078 + 12 * (uint32)index;
        if (!r_u32(record))
        {
            w_u32(record, callback);
            w_u32(record + 4, ticks);
            w_u32(record + 8, subject);
            return sub_800DE5E0(0x801164CC, record);
        }
    }
    return 0;
}

sint32 sub_800DB648(uint32 object, uint32 parent)
{
    FUNCTION_MARKER(0x800DB648, "SCUS_942.40");
    if (!object)
        return 24;
    if (r_u32(object + 32))
        return 1;
    uint32 local = sub_800DE414(48);
    w_u32(object + 32, local);
    if (!local)
        return 3;
    uint32 first = r_u32(0x8010E1EC);
    uint32 second = r_u32(0x8010E1F0);
    uint32 third = r_u32(0x8010E1F4);
    w_u32(local, first);
    w_u32(local + 4, second);
    w_u32(local + 8, third);
    first = r_u32(0x8010E1F8);
    second = r_u32(0x8010E1FC);
    third = r_u32(0x8010E200);
    w_u32(local + 12, first);
    w_u32(local + 16, second);
    w_u32(local + 20, third);
    first = r_u32(0x8010E204);
    second = r_u32(0x8010E208);
    w_u32(local + 24, first);
    w_u32(local + 28, second);
    local = r_u32(object + 32);
    w_u32(local + 32, 0);
    local = r_u32(object + 32);
    w_u32(local + 36, 0);
    local = r_u32(object + 32);
    w_u32(local + 40, 0);
    local = r_u32(object + 32);
    w_u8(local + 44, 0);
    sub_800DB730(object, parent);
    return 0;
}

uint32 sub_8002A784(sint16 original, sint16 kind)
{
    FUNCTION_MARKER(0x8002A784u, "SCUS_942.40");
    sint32 count = r_s32(0x80116A5Cu);
    if (count > 0)
    {
        uint32 objects = r_u32(0x80115CCCu);
        uint32 row = objects;
        sint32 index;
        for (index = 0; index < count; ++index, row += 76u)
        {
            uint32 candidate = r_u32(objects + 76u * (uint32)(sint32)(sint16)index + 52u);
            if (candidate && r_u32(candidate + 8u))
            {
                uint32 actor = r_u32(row + 52u);
                if (actor && r_u8(actor + 34u) == kind && r_u32(row + 48u) == (uint32)(sint32)original)
                    return actor;
            }
        }
    }
    return r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)original + 52u);
}

sint32 sub_8002A528(sint16 original, sint16 kind)
{
    FUNCTION_MARKER(0x8002A528u, "SCUS_942.40");
    sint32 count = r_s32(0x80116A5Cu);
    if (count > 0)
    {
        uint32 objects = r_u32(0x80115CCCu);
        uint32 kinds = r_u32(0x80116B98u);
        uint32 row = objects;
        sint32 index = 0;
        do
        {
            uint32 actor = r_u32(objects + 76u * (uint32)(sint32)(sint16)index + 52u);
            if (!actor || !r_u32(actor + 8u))
            {
                sint32 candidate_kind;
                if (index == 666)
                    candidate_kind = 666;
                else
                {
                    uint32 type = r_u32(row);
                    candidate_kind = r_s16(kinds + 20u * type);
                }
                if (candidate_kind == kind && r_u32(row + 48u) == (uint32)(sint32)original)
                    return index;
            }
            count = r_s32(0x80116A5Cu);
            ++index;
            row += 76u;
        } while (index < count);
    }
    return original;
}

sint32 sub_8007FEC8(uint32 object)
{
    uint32 initial[2];
    PSX_RECT rectangle;
    sint32 packed;
    uint32 column;
    sint32 row;
    uint32 adjacent;
    FUNCTION_MARKER(0x8007FEC8u, "SCUS_942.40");
    initial[0] = r_u32(0x80116078u);
    initial[1] = r_u32(0x8011607Cu);
    memcpy(&rectangle, initial, sizeof(rectangle));
    packed = r_s32(object + 24u);
    column = (uint32)packed & 31u;
    row = packed >> 5;
    adjacent = (column & 15u) < 6u ? column + 6u : column - 6u;
    w_u8(0x80127CA8u + ((uint32)row << 5) + column, 1u);
    w_u8((row != 0 ? 0x80127CA8u : 0x80127CC8u) + column, 0u);
    w_u8(0x80127CA8u + adjacent, 0u);
    w_u8(0x80127CC8u + adjacent, 0u);
    if ((column & 15u) < 6u)
        column += 6u;
    if (column >= 28u)
        rectangle.h = (sint16)((uint16)rectangle.h - 32u);
    rectangle.x = (sint16)((column & 15u) << 6);
    rectangle.y = column < 16u ? 0 : 256;
    return sf_load_image_native(&rectangle, r_u32(0x80116AA4u));
}

sint32 sub_8006BE10(sint32 channel, sint32 voice)
{
    uint32 bank_slot, slot, count, index;
    FUNCTION_MARKER(0x8006BE10, "SCUS_942.40");
    if (channel == 3)
        return (sint32)sf_native_clear_sequence(3);
    bank_slot = 0x8011E8A0 + 4 * (uint32)channel;
    sub_800C2900(r_s32(bank_slot), (sint16)voice);
    if (!sub_800C2B84(r_s32(bank_slot), (sint16)voice))
        return 0;
    for (index = 0; index < 10; ++index)
    {
        slot = 0x8011E8C8 + 12 * index;
        if (r_s32(slot) == channel && r_s32(slot + 4) == voice)
        {
            count = r_u32(0x80116804);
            w_u32(slot, 0xFFFFFFFF);
            w_u32(slot + 4, 0xFFFFFFFF);
            w_u32(slot + 8, 0);
            w_u32(0x80116804, count - 1);
            return -1;
        }
    }
    return 0;
}

static void sf_motion_accumulate_49690(uint32 body)
{
    uint32 x = r_u32(body + 80u);
    uint32 dx = r_u32(body + 96u);
    uint32 y = r_u32(body + 84u);
    uint32 dy = r_u32(body + 100u);
    uint32 z, dz;
    w_u32(body + 80u, x + dx);
    z = r_u32(body + 88u);
    dz = r_u32(body + 104u);
    w_u32(body + 84u, y + dy);
    x = r_u32(body + 80u);
    dx = r_u32(body + 112u);
    w_u32(body + 88u, z + dz);
    y = r_u32(body + 84u);
    dy = r_u32(body + 116u);
    w_u32(body + 80u, x + dx);
    z = r_u32(body + 88u);
    dz = r_u32(body + 120u);
    w_u32(body + 84u, y + dy);
    w_u32(body + 88u, z + dz);
}

sint32 sub_80049690(sint32 a1, sint8 a2, uint8 a3)
{
    FUNCTION_MARKER(0x80049690u, "SCUS_942.40");
    uint32 body = r_u32((uint32)a1 + 12u);
    if ((uint8)a2)
        sf_motion_accumulate_49690(body);
    if (a3)
        sf_motion_accumulate_49690(body + 128u);
    return 1;
}

uint32 sub_800C49DC(uint32 resource, sint16 index)
{
    FUNCTION_MARKER(0x800C49DC, "SCUS_942.40");
    uint32 row = r_u32(resource + 4) + index * 24;
    uint16 kind = r_u16(row) & 31;
    if (kind != 1)
        return kind;
    uint32 task = sub_800C484C(4, resource, index);
    if (task)
    {
        w_u8(row + 9, r_u16(task + 16));
        sub_800C4978(task);
    }
    task = sub_800C484C(3, resource, index);
    if (task)
    {
        w_u16(row + 10, r_u16(task + 16));
        sub_800C4978(task);
    }
    task = sub_800C484C(0, resource, index);
    if (!task)
        return 0;
    uint16 packed = r_u16(task + 16);
    w_u8(row + 7, packed >> 8);
    packed = r_u16(task + 16);
    w_u8(row + 8, packed);
    return sub_800C4978(task);
}

sint32 sub_800283E0(uint32 entity, uint32 property, uint32 state)
{
    FUNCTION_MARKER(0x800283E0u, "SCUS_942.40");
    uint32 slots = r_u32(r_u32(entity + 16u) + 12u) + 8u;
    uint32 selected = r_u32(slots);
    uint32 allowed;
    uint32 excluded;
    uint32 flags;
    uint32 required;
    uint32 contained;
    uint32 controller;
    if (selected != 0xFFFFFFFFu && r_u32(slots + (selected << 2) + 16u) == 2u)
        return 1;
    allowed = r_u32(property);
    if (allowed && !(allowed & (1u << (r_u8(state) & 31u))))
        return 0;
    excluded = r_u32(property + 12u);
    if (excluded == 0xFFFFFFFFu && r_u32(r_u32(entity + 16u)))
        return 0;
    flags = r_u32(r_u32(entity + 16u));
    required = r_u32(property + 8u);
    contained = flags & required;
    if (contained != required)
        return 0;
    excluded = r_u32(property + 12u);
    if (excluded == 0xFFFFFFFFu && flags != contained)
        return 0;
    controller = r_u32(entity + 16u);
    excluded = r_u32(property + 12u);
    return (r_u32(controller) & excluded) == 0u;
}

sint32 sub_800CADE4(uint32 size, uint32 extra)
{
    FUNCTION_MARKER(0x800CADE4, "SCUS_942.40");
    uint32 aligned = (size + extra + 7) & 0xFFFFFFF8;
    uint32 current = r_u32(0x801168BC);
    uint32 available = r_u32(0x801164A4);
    uint32 end = current + available + 0x3FF8;
    uint32 remaining = (end - aligned - 8) >> 1;
    if (!size)
    {
        uint32 saved_available = r_u32(0x80116508);
        if (!saved_available)
            return 0;
        uint32 saved_first = r_u32(0x80116500);
        uint32 saved_current = r_u32(0x80116504);
        w_u32(0x801164A4, saved_available);
        w_u32(0x80116508, 0);
        w_u32(0x801168B8, saved_first);
        w_u32(0x801168BC, saved_current);
        return 1;
    }
    if (end < aligned)
        sub_800EC914(psx_addr(0x800138C0, 15));
    uint32 next = (aligned + remaining + 3) & 0xFFFFFFFC;
    uint32 first = r_u32(0x801168B8);
    available = r_u32(0x801164A4);
    current = r_u32(0x801168BC);
    w_u32(0x801164A4, remaining);
    w_u32(0x801168B8, aligned);
    w_u32(0x801168BC, next);
    w_u32(0x80116500, first);
    w_u32(0x80116504, current);
    w_u32(0x80116508, available);
    return remaining;
}

sint32 sub_8003D000(sint32 a1)
{
    uint32 actor, state, message, callback;
    sint32 result;
    FUNCTION_MARKER(0x8003D000u, "SCUS_942.40");
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a1 + 52u);
    state = r_u32(actor + 28u);
    result = 2 * (sint32)r_s8(state + 77u);
    message = r_u32(0x80116934u);
    w_u16(0x8011BA00u + (uint32)result, (uint16)a1);
    if (message)
    {
        result = r_s16(0x80116AAEu);
        if (a1 == result)
        {
            sub_80085EB0((uint16)a1, message, 60, 0);
            callback = r_u32(0x80115F54u);
            result = (sint32)callback;
            if (callback)
                result = (sint32)sf_draft_call(callback, 1u, (const uint32[]){(uint32)(sint32)(sint16)a1});
        }
    }
    message = r_u32(0x80116970u);
    if (message)
    {
        result = r_s16(0x80116B00u);
        if (a1 == result)
        {
            sub_80085EB0((uint16)a1, message, 60, 0);
            callback = r_u32(0x80115F54u);
            result = (sint32)callback;
            if (callback)
                result = (sint32)sf_draft_call(callback, 1u, (const uint32[]){(uint32)(sint32)(sint16)a1});
        }
    }
    return result;
}

void sub_80049774(void)
{
    FUNCTION_MARKER(0x80049774u, "SCUS_942.40");
    uint32 entity = r_u32(0x80115FD4u);
    while (entity)
    {
        uint32 model = r_u32(entity + 8u);
        uint32 data = r_u32(model + 16u);
        uint32 body = r_u32(entity + 12u);
        uint32 flags = r_u32(data + 40u);
        uint32 reset = 0u;
        if (flags & 0x400000u)
        {
            if ((r_u8(model + 8u) & 0x10u) || !body)
                reset = 1u;
        }
        if (!reset && r_u8(body + 256u))
            reset = 1u;
        if (reset)
            sub_800482B8(body + 128u, 0u);
        else
        {
            sub_80048F3C((sint32)entity, 0, 1);
            sub_800493F0((sint32)entity, 0, 1u);
            sub_80049690((sint32)entity, 0, 1u);
        }
        entity = r_u32(body + 420u);
    }
}

sint32 sub_80081790(sint32 identity, sint8 mode)
{
    uint32 object, slot, count, index, fresh_count;
    sint32 stored_identity;
    FUNCTION_MARKER(0x80081790, "SCUS_942.40");
    object = r_u32(r_u32(0x80115CCC) + 76 * (uint32)identity + 52);
    if ((uint8)mode == 0 && (r_u8(object + 35) & 1) != 0)
        return 1;
    count = r_u32(0x8011606C);
    if ((sint32)count > 0)
    {
        index = 0;
        do
        {
            slot = 0x8012FD70 + 4 * index;
            stored_identity = r_s16(slot);
            ++index;
            if (stored_identity == identity)
            {
                w_u8(slot + 2, (uint8)mode);
                return stored_identity;
            }
        } while ((sint32)index < r_s32(0x8011606C));
        count = r_u32(0x8011606C);
    }
    slot = 0x8012FD70 + 4 * count;
    w_u32(0x8011606C, count + 1);
    w_u8(slot + 2, (uint8)mode);
    fresh_count = r_u32(0x8011606C);
    w_u16(slot, (uint16)identity);
    if (fresh_count == 125)
        sub_800DDC34(1, 0, 0x80012350, 919);
    return 125;
}

static sint32 sf_inventory_slot_values(sint32 entity, uint32 output_index, uint32 *native_index)
{
    uint32 previous, candidate, fallback, address, value, offset, object;
    previous = r_u32(0x80115FC0);
    candidate = previous + 1;
    if ((sint32)candidate >= 30)
        candidate = 0;
    fallback = 0xFFFFFFFF;
    if (candidate != previous)
    {
        address = 0x8012B828 + 4 * candidate;
        do
        {
            value = r_u32(address);
            if (value == 0xFFFFFFFF)
                break;
            if (!(value & 0x80000000) && (sint32)fallback < 0)
                fallback = candidate;
            ++candidate;
            address += 4;
            if ((sint32)candidate >= 30)
            {
                address = 0x8012B828;
                candidate = 0;
            }
        } while (candidate != previous);
        if (candidate != r_u32(0x80115FC0))
            goto store;
    }
    object = r_u32(0x80127CE8 + 4 * candidate);
    if (r_u32(object + 12))
    {
        ++candidate;
        if ((sint32)fallback >= 0)
            candidate = fallback;
    }
store:
    offset = 4 * candidate;
    w_u32(0x8012B828 + offset, (uint32)entity);
    w_u32(0x80115FC0, candidate);
    if (native_index)
        *native_index = candidate;
    else if (output_index)
        w_u32(output_index, candidate);
    return r_s32(0x80127CE8 + offset);
}

sint32 sub_80045B10(sint32 entity, uint32 output_index)
{
    FUNCTION_MARKER(0x80045B10u, "SCUS_942.40");
    return sf_inventory_slot_values(entity, output_index, NULL);
}

uint32 sf_inventory_slot_native(sint32 entity, uint32 *index)
{
    return (uint32)sf_inventory_slot_values(entity, 0, index);
}

uint32 sub_80082FD8(uint32 object)
{
    uint32 count, records, index, offset, record, kind, value;
    FUNCTION_MARKER(0x80082FD8, "SCUS_942.40");
    sf_model_primitives_native(object, &count, &records);
    if (count == 0)
        return 0;
    index = 0;
    offset = 0;
    do
    {
        record = records + offset;
        kind = r_u8(record);
        if (kind == 16)
        {
            value = r_u32(record + 68);
            if ((sint32)value < 0)
                sub_8005FCC8();
        }
        if (kind == 18)
        {
            value = r_u32(record + 68);
            w_u32(record + 68, value + 68 + record);
        }
        ++index;
        offset += 72;
    } while (index < count);
    return 0;
}

void sf_camera_matrix_native(uint32 model, uint32 matrix[8])
{
    uint32 source, index;
    source = model != 0u ? model : 0x8010E1ECu;
    for (index = 0u; index < 8u; ++index)
        matrix[index] = r_u32(source + 4u * index);
    matrix[0] = (matrix[0] & 0xFFFFu) | ((0u - (matrix[0] >> 16)) << 16);
    matrix[2] = (matrix[2] & 0xFFFFu) | ((0u - (matrix[2] >> 16)) << 16);
    matrix[1] = (matrix[1] & 0xFFFFu) | ((0u - (matrix[1] >> 16)) << 16);
    matrix[6] = 0u - matrix[6];
    matrix[3] = (matrix[3] & 0xFFFFu) | ((0u - (matrix[3] >> 16)) << 16);
}
