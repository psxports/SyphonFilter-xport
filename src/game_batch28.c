#include "game_draft.h"
#include "psx_spu.h"
#include "batch.h"
uint32 sf_gte_read_data(uint32 index);

void sub_800C78C8(void);
void sub_800D85A8(uint32 index);

void sf_draft_missing_gte_800D5680_1(sint32 *output1, sint32 *output2, sint32 *output3);
/* TODO Resolve external dependency signatures */
uint32 sub_80017EA4(void);
uint32 sub_8002D224(sint32 entity);
sint32 sub_800E4C84(sint32 mode);

sint32 sub_800F9F40(uint32 voice, sint32 left, sint32 right);

static sint32 sf_archive_header_output(uint32 filename, uint32 output, uint32 *native_output)
{
    uint32 buffer, handle, transferred, header_size;
    sint32 size;
    buffer = sub_800DE414(2048);
    if (!buffer)
    {
        sub_800DDC34(1, 0, 0x800139E0, 254);
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800DF99C: required archive header allocation failed\n"));
        abort();
    }
    if (!filename)
        return 1;
    if (sf_file_open_native(filename, &handle))
        return 4;
    if (sf_file_read_guest_native(handle, buffer, 2048, &transferred))
    {
        sf_file_close_native(&handle);
        return 4;
    }
    header_size = r_u32(buffer + 16);
    size = (sint32)header_size;
    if (header_size < 2048)
        size = 2048;
    if (size > 2048)
    {
        sub_800DE4A4(buffer);
        buffer = sub_800DE414(size);
        if (!buffer)
        {
            sub_800DDC34(1, 0, 0x800139E0, 280);
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800DF99C: required expanded archive header allocation failed\n"));
            abort();
        }
        if (sub_800DF32C(handle) || sf_file_read_guest_native(handle, buffer, (uint32)size, &transferred))
        {
            sf_file_close_native(&handle);
            return 4;
        }
    }
    if (native_output)
        *native_output = buffer;
    else
        w_u32(output, buffer);
    sf_file_close_native(&handle);
    return 0;
}

sint32 sub_800DF99C(uint32 filename, sint32 unused, uint32 output)
{
    FUNCTION_MARKER(0x800DF99C, "SCUS_942.40");
    return sf_archive_header_output(filename, output, NULL);
}

sint32 sf_archive_header_load_native(uint32 filename, uint32 *output)
{
    return sf_archive_header_output(filename, 0, output);
}

static uint32 sf_interface_textures_values(uint32 archive, uint32 data)
{
    uint32 index, result = 0;
    SF_TEXTURE_RESOURCE texture;
    for (index = 0; index < 64; ++index)
    {
        uint32 name = r_u32(0x8010C058 + index * 4);
        uint32 sprite = 0x801195D8 + index * 44;
        result = data ? sf_texture_find_data_native(data, name, &texture) : sf_texture_find_native(archive, name, &texture);
        if ((uint8)result)
        {
            uint32 colour;
            if (sf_texture_upload_native(&texture) != 0)
                result = 0;
            if (sf_sprite_texture_native(&texture, sprite, 128, 128, 0, 0) != 0)
                result = 0;
            colour = r_u32(0x80115EFC);
            w_u8(sprite + 20, colour);
            w_u8(sprite + 21, colour >> 8);
            w_u8(sprite + 22, colour >> 16);
            if (index == 0)
                sf_interface_palette_native(&texture);
            sub_800DE31C(sprite, index - 44u < 15 ? 0 : 4);
        }
    }
    return (uint8)result;
}

uint32 sub_80039CF4(sint32 archive)
{
    FUNCTION_MARKER(0x80039CF4, "SCUS_942.40");
    return sf_interface_textures_values((uint32)archive, 0);
}

uint32 sf_interface_textures_data_native(uint32 archive_data)
{
    return sf_interface_textures_values(0, archive_data);
}

uint32 sub_800823B0(uint32 destination, uint32 source, sint32 length, uint8 immediate, uint32 callback, uint32 payload)
{
    uint32 node;
    uint32 predecessor = 0;
    uint32 request = 0;
    uint32 index;
    FUNCTION_MARKER(0x800823B0, "SCUS_942.40");
    node = r_u32(r_u32(0x80115C78) != 0 ? 0x80116B3C : 0x80116A08);
    while (node != 0)
    {
        uint32 queued_request = r_u32(node);
        predecessor = node;
        if (r_u32(queued_request) == destination && r_u32(queued_request + 24) == payload)
            return 0;
        node = r_u32(predecessor + 8);
    }
    for (index = 0; index < 30; ++index)
    {
        if (r_u32(0x8012BD44 + 36 * index) != 0)
        {
            request = 0x8012BD28 + 36 * index;
            w_u32(request, destination);
            w_u32(request + 4, source);
            w_u32(request + 8, (uint32)length);
            w_u32(request + 24, payload);
            w_u32(request + 16, callback);
            w_u32(request + 20, 0);
            w_u32(request + 28, 0);
            w_u8(request + 12, immediate);
            break;
        }
    }
    if (request == 0)
        sub_800DDC34(1, 0, 0x8001236C, 108);
    {
        uint32 head = r_u32(0x80115C78) != 0 ? 0x80116B3C : 0x80116A08;
        sub_800DE644(head, predecessor, request);
    }
    if (r_u8(request + 12) != 0)
        sub_8008294C(0);
    return request;
}

sint32 sub_800D2850(uint32 records, uint32 output)
{
    FUNCTION_MARKER(0x800D2850, "SCUS_942.40");
    // original sha256: 10e7994ca2bca2063a2a23fd4c8942d5a54a3013527bec12e124c897f3aa5425
    sint32 min_x = 100000, min_z = 100000, min_y = 100000;
    sint32 max_x = -100000, max_z = -100000, max_y = -100000;
    uint32 cursor = records + 4;
    for (;;)
    {
        uint32 geometry = r_u32(cursor);
        if (geometry == 0xFFFFFFFF)
            break;
        sint32 x = r_s16(geometry + 8);
        sint32 z = r_s16(geometry + 10);
        sint32 lower_y = r_s16(geometry + 16);
        if (x < min_x)
            min_x = x;
        if (z < min_z)
            min_z = z;
        x = r_s16(geometry + 12);
        z = r_s16(geometry + 14);
        sint32 upper_y = r_s16(geometry + 18);
        if (x > max_x)
            max_x = x;
        if (z > max_z)
            max_z = z;
        if (lower_y < min_y)
            min_y = lower_y;
        if (upper_y > max_y)
            max_y = upper_y;
        cursor += 4;
    }
    w_u32(output, min_x);
    w_u32(output + 4, min_y);
    w_u32(output + 8, min_z);
    w_u32(output + 16, max_x);
    w_u32(output + 20, max_y);
    w_u32(output + 24, max_z);
    return 0;
}

sint32 sub_800DB41C(uint32 object)
{
    FUNCTION_MARKER(0x800DB41C, "SCUS_942.40");
    if (!object)
        return 24;
    uint32 local = r_u32(object + 32);
    if (!local)
        return 43;
    uint32 parent = r_u32(local + 32);
    if (parent)
    {
        sint32 result = sub_800DB41C(parent);
        if (result)
            return result;
        local = r_u32(object + 32);
        if (r_u8(local + 44) == 1)
        {
            MATRIX *left = (MATRIX *)psx_addr(parent, 32);
            MATRIX *right = (MATRIX *)psx_addr(local, 32);
            MATRIX *destination = (MATRIX *)psx_addr(object, 32);
            if (!left || !right || !destination)
                abort();
            CompMatrixLV(left, right, destination);
        }
    }
    else if (r_u8(local + 44) == 1)
    {
        for (uint32 offset = 0; offset < 32; offset += 16)
        {
            uint32 word0 = r_u32(local + offset);
            uint32 word1 = r_u32(local + offset + 4);
            uint32 word2 = r_u32(local + offset + 8);
            uint32 word3 = r_u32(local + offset + 12);
            w_u32(object + offset, word0);
            w_u32(object + offset + 4, word1);
            w_u32(object + offset + 8, word2);
            w_u32(object + offset + 12, word3);
        }
    }
    local = r_u32(object + 32);
    w_u8(local + 44, 0);
    local = r_u32(object + 32);
    uint32 child = r_u32(local + 40);
    while (child)
    {
        uint32 child_local = r_u32(child + 32);
        if (!child_local)
            return 43;
        w_u8(child_local + 44, 1);
        child_local = r_u32(child + 32);
        child = r_u32(child_local + 36);
    }
    return 0;
}

sint32 sub_800CD230(uint32 object, sint32 identity, sint32 target)
{
    FUNCTION_MARKER(0x800CD230, "SCUS_942.40");
    uint32 record = sub_800CB6DC(object, identity);
    uint32 metadata = r_u32(object + 16);
    uint32 context = r_u32(metadata + 32);
    if (!record)
        return 45;
    uint32 cursor = r_u32(record + 12);
    for (;;)
    {
        if ((r_u8(cursor) >> 4) != 15)
            return 0;
        uint8 tag = r_u8(cursor + 1);
        if (tag == target)
        {
            w_u32(record + 16, cursor);
            w_u32(record + 20, tag);
            return 0;
        }
        cursor += 2;
        if (tag == 252)
            return 46;
        uint32 high = r_u8(cursor);
        uint32 low = r_u8(cursor + 1);
        cursor += 2;
        sint32 count = r_s32(context + 4);
        uint32 mask = (high << 8) | low;
        for (sint32 component = 0; component < count; ++component)
        {
            uint8 format = r_u8(cursor);
            if (mask & 1)
            {
                if (!(format & 0x80))
                    cursor += 2;
                else if (format & 0x40)
                    cursor += 4;
                else if (format & 0x20)
                    cursor += 6;
                else
                    cursor += 3;
                if (tag == 1 || component == 0)
                    cursor += 3;
            }
            mask >>= 1;
        }
    }
}

sint32 sub_8003C8F0(void)
{
    uint32 index, record, result;
    FUNCTION_MARKER(0x8003C8F0u, "SCUS_942.40");
    sub_800C7BB0(r_s32(0x80116998u), 0x8011BB44u);
    sub_800C7BB0(r_s32(0x80116998u), 0x8011BB68u);
    sub_800C7BB0(r_s32(0x80116998u), 0x8011BBD4u);
    for (index = 0u; index < 5u; ++index)
        sub_800C7BB0(r_s32(0x80116998u), 0x8011BBF8u + 24u * index);
    if (r_u32(0x8011B318u) == 0u)
        sub_800C7BB0(r_s32(0x80116998u), 0x8011B318u);
    for (index = 0u; index < 2u; ++index)
    {
        record = 0x8011BB8Cu + 36u * index;
        if (r_u32(record) == 0u)
            sub_800C7BB0(r_s32(0x80116998u), record);
    }
    if (r_u32(0x8011B308u) != 0u || r_u32(0x8011B30Cu) != 0u || r_u32(0x8011B310u) != 0u)
    {
        result = r_u32(0x8011B33Cu);
        if (result == 0u)
            return sub_800C7BB0(r_s32(0x80116998u), 0x8011B33Cu);
        return (sint32)result;
    }
    return 0;
}

sint32 sub_80039778(uint32 group, sint32 count, sint32 records)
{
    FUNCTION_MARKER(0x80039778, "SCUS_942.40");
    uint16 position[2];
    uint32 sprite, cursor = records, remaining = count, relative, sum;
    sint32 average_x, average_y;
    int produced = 0;
    w_u16(group + 2, 0);
    w_u16(group, 0);
    w_u32(group + 8, cursor);
    w_u32(group + 4, count);
    if (remaining)
    {
        do
        {
            sprite = cursor;
            cursor += 44;
            sf_sprite_position_native(sprite, position);
            --remaining;
            if (sprite)
                produced = 1;
            if (!produced)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80039778: missing initial sprite position\n"));
                abort();
            }
            relative = (uint32)position[0] - r_u16(0x8012C7B0);
            sum = r_u16(group) + relative;
            w_u16(group, (uint16)sum);
            relative = (uint32)position[1] - r_u16(0x8012C7B2);
            sum = r_u16(group + 2) + relative;
            w_u16(group + 2, (uint16)sum);
        } while (remaining);
    }
    average_x = r_s16(group);
    if (!count)
        xport_mips_break(7);
    average_x /= count;
    average_y = r_s16(group + 2);
    average_y /= count;
    w_u16(group, (uint16)average_x);
    w_u16(group + 2, (uint16)average_y);
    return average_y;
}

sint32 sub_800BF158(uint32 descriptor)
{
    FUNCTION_MARKER(0x800BF158, "SCUS_942.40");
    uint32 bank = sub_800C2EE0(r_s32(descriptor + 8));
    if (!bank)
        return 0;
    sint16 bank_id = (sint16)r_u32(bank + 8);
    sint32 sequence = (sint16)sub_800C2FF4();
    if (sequence == -1)
        return 0;
    uint32 slot = 0x8012FF98 + sequence * 4;
    w_u32(slot, descriptor);
    if (!r_s16(descriptor + 4))
    {
        uint32 opened = sub_800F5204(descriptor + 16, bank_id);
        w_u16(r_u32(slot) + 12, opened);
        sint32 handle = r_s16(r_u32(slot) + 12);
        sub_800F2C64(handle, 0, 0x800C4B1C);
        return 1;
    }
    sint32 count = r_s16(descriptor + 6);
    uint32 opened = sub_800F2C94(descriptor + 16, bank_id, count);
    w_u16(r_u32(slot) + 12, opened);
    count = r_s16(descriptor + 6);
    sint32 track = 0;
    while (track < count)
    {
        sint32 handle = r_s16(r_u32(slot) + 12);
        sub_800F2C64(handle, track, 0x800C4B1C);
        count = r_s16(descriptor + 6);
        ++track;
    }
    return 1;
}

sint32 sub_800CAED0(uint32 view, sint32 packet_count)
{
    FUNCTION_MARKER(0x800CAED0, "SCUS_942.40");
    uint8 index = r_u8(view + 9);
    uint32 descriptor = 0x8013D560 + 40 * index;
    uint32 existing = r_u32(descriptor);
    uint8 exponent = r_u8(view + 10);
    if (existing)
        return 0;
    uint32 size = (uint32)4 << (exponent & 31);
    for (uint32 offset = 0; offset < 40; offset += 20)
    {
        w_u32(descriptor + offset, exponent);
        uint32 allocation = sub_800DE414(size);
        w_u32(descriptor + offset + 4, allocation);
        sub_800E9C44(0, 0, descriptor + offset);
    }
    if (packet_count > 0)
    {
        uint32 bytes = (uint32)packet_count << 6;
        w_u32(0x801168BC, 0x801550E0);
        w_u32(0x801168B8, 0x801550E0 + bytes);
        w_u32(0x801164A4, bytes);
        w_u32(0x801164A8, bytes);
        w_u32(0x801164B0, 0x801550E0 + bytes + bytes);
    }
    return size << 1;
}

sint32 sub_800D5680(uint32 scratch, uint32 triangle, uint32 *fourth_vertex)
{
    uint32 first, second, third, descriptor;
    sint16 depths[4];
    sint32 minimum, maximum, coordinate;
    uint32 index, count;
    FUNCTION_MARKER(0x800D5680, "SCUS_942.40");
    if (!triangle)
        (void)r_u32(*fourth_vertex);
    first = sf_gte_read_data(12);
    second = sf_gte_read_data(13);
    third = sf_gte_read_data(14);
    minimum = maximum = (sint32)first >> 16;
    coordinate = (sint32)second >> 16;
    if (maximum < coordinate)
        maximum = coordinate;
    if (coordinate < minimum)
        minimum = coordinate;
    coordinate = (sint32)third >> 16;
    if (maximum < coordinate)
        maximum = coordinate;
    if (coordinate < minimum)
        minimum = coordinate;
    if (maximum < -24 || minimum >= 25)
        return 0;
    sub_800D5624(scratch, depths, &descriptor, fourth_vertex);
    minimum = maximum = depths[0];
    count = (sint32)descriptor < 0 ? 4 : 3;
    for (index = 1; index < count; ++index)
    {
        if (maximum < depths[index])
            maximum = depths[index];
        if (depths[index] < minimum)
            minimum = depths[index];
    }
    return maximum - minimum >= 206;
}

sint32 sub_80019E18(uint32 object)
{
    uint32 position[4], angles[4], y;
    sint32 pitch, heading, side[3];
    FUNCTION_MARKER(0x80019E18, "SCUS_942.40");
    position[0] = r_u32(r_u32(object + 12) + 20);
    y = r_u32(r_u32(object + 12) + 24);
    position[2] = r_u32(r_u32(object + 12) + 28);
    position[1] = 0 - y;
    /* authorized initialization of both unproduced fourth words */
    position[3] = 0;
    sf_motion_component_update_native(object + 16, position);
    sub_800DCB6C(r_u32(object + 12), 0, object + 112);
    sf_vector_fixed_pitch_guest_native(object + 112, &pitch);
    sf_vector_heading_guest_native(object + 112, &heading);
    angles[0] = pitch;
    angles[1] = heading;
    angles[2] = 0;
    sf_model_column1_native(r_u32(object + 12), 0, side);
    if (side[1] < 0)
    {
        angles[0] = (uint32)(pitch < 0 ? -2048 : 2048) - angles[0];
        angles[1] += heading < 0 ? 2048 : (uint32)-2048;
    }
    angles[3] = 0;
    return sf_motion_component_update_native(object + 64, angles);
}

void sf_native_cancel_request(void);

sint32 sub_800D87E0(void)
{
    uint32 tick, start, callback, timer, period, remaining, next;
    sint32 result;
    struct SF_NATIVE_CONTINUATION *continuation;
    FUNCTION_MARKER(0x800D87E0, "SCUS_942.40");
    tick = r_u32(0x80116598);
    start = r_u32(0x801165A8);
    r_u32(0x00000110);
    ++tick;
    w_u32(0x80116598, tick);
    if (start && !r_u8(0x801165BA) && start + 1 < tick)
    {
        callback = r_u32(0x801165B4);
        if (callback)
            sf_delayed_callback_native(callback);
        continuation = sf_native_continuation_current();
        w_u8(0x801165BA, 1);
        sf_native_cancel_selected(continuation);
    }
    result = r_u8(0x80116570);
    if (result == 1)
    {
        result = (sint32)(r_u32(0x8011689C) + 1);
        w_u32(0x8011689C, (uint32)result);
    }
    timer = r_u32(0x801168A0);
    if (timer)
    {
        result = 1;
        if (r_u8(0x801168A4) != 1)
        {
            w_u8(0x801168A4, 1);
            do
            {
                remaining = r_u32(timer + 8);
                next = r_u32(timer + 12);
                if (remaining == 1)
                {
                    period = r_u32(timer + 4);
                    callback = r_u32(timer);
                    w_u32(timer + 8, period);
                    result = (sint32)sf_actor_sequence_callback_native(callback, timer);
                }
                else
                {
                    result = (sint32)(remaining - 1);
                    w_u32(timer + 8, (uint32)result);
                }
                timer = next;
            } while (timer);
            w_u8(0x801168A4, 0);
        }
    }
    return result;
}

sint32 sub_800D8CDC(uint32 records, uint32 link, uint32 flags, uint32 output)
{
    FUNCTION_MARKER(0x800D8CDC, "SCUS_942.40");
    if (!records)
        return 1;
    uint32 owner = sub_800DE414(28);
    w_u32(output, owner);
    uint32 object = sub_800D8B9C(records, owner, flags);
    w_u32(r_u32(output) + 16, object);
    if (!(flags & 0x01000000))
        sub_800D8ED0(object, records);
    w_u32(object + 32, records);
    w_u8(r_u32(output) + 8, 0);
    w_u8(r_u32(output) + 9, 64);
    w_u8(r_u32(output) + 10, 0);
    w_u8(r_u32(output) + 11, 0);
    w_u32(r_u32(output) + 12, link);
    w_u32(r_u32(output), 0);
    w_u32(r_u32(output) + 4, 0);
    w_u16(r_u32(output) + 20, 0);
    w_u32(r_u32(output) + 24, 0);
    return 0;
}

sint32 sf_static_model_create_native(uint32 records, uint32 link, uint32 flags, uint32 *output)
{
    uint32 owner, model;
    if (!records)
        return 1;
    owner = sub_800DE414(28u);
    *output = owner;
    model = sub_800D8B9C(records, owner, flags);
    w_u32(*output + 16u, model);
    if (!(flags & 0x01000000u))
        sub_800D8ED0(model, records);
    w_u32(model + 32u, records);
    w_u8(*output + 8u, 0u);
    w_u8(*output + 9u, 64u);
    w_u8(*output + 10u, 0u);
    w_u8(*output + 11u, 0u);
    w_u32(*output + 12u, link);
    w_u32(*output, 0u);
    w_u32(*output + 4u, 0u);
    w_u16(*output + 20u, 0u);
    w_u32(*output + 24u, 0u);
    return 0;
}

sint32 sub_800357CC(uint32 state, uint32 pad)
{
    uint32 first_before, second_before, pad_word, bit, word, first_word, second_bit;
    sint32 gate;
    FUNCTION_MARKER(0x800357CCu, "SCUS_942.40");
    first_before = r_u8(state + 21u);
    gate = r_s32(0x80115F50u);
    second_before = r_u8(state + 22u);
    pad_word = pad + 4u;
    if (gate >= 0)
    {
        w_u8(state + 21u, 0u);
        w_u8(state + 22u, 0u);
    }
    else
    {
        bit = r_u32(state + 44u) + 8u * (pad_word & 3u);
        word = (pad_word & ~3u) + 4u * (uint32)((sint32)bit >> 5);
        first_word = r_u32(word);
        second_bit = r_u32(state + 40u);
        w_u8(state + 21u, (first_word & (1u << (bit & 31u))) != 0u);
        second_bit += 8u * (pad_word & 3u);
        word = (pad_word & ~3u) + 4u * (uint32)((sint32)second_bit >> 5);
        w_u8(state + 22u, (r_u32(word) & (1u << (second_bit & 31u))) != 0u);
    }
    if (r_u8(state + 21u) != 0u)
    {
        if (r_u8(state + 22u) == 0u || first_before == 0u)
        {
            w_u32(state + 24u, 1u);
            return 1;
        }
        if (second_before != 0u)
            return 2;
        w_u32(state + 24u, 2u);
        return 2;
    }
    if (r_u8(state + 22u) != 0u)
        w_u32(state + 24u, 2u);
    else
        w_u32(state + 24u, 0u);
    return 2;
}

static sint32 sf_actor_query_origin_values(uint32 actor, uint32 output, uint32 *native_output)
{
    uint32 object, transform, link, y, z, result;
    if ((uint32)r_u8(actor + 34u) - 1u < 2u && (object = r_u32(actor + 8u), (r_u32(r_u32(object + 16u) + 40u) & 0x400000u) != 0u) && (r_u8(object + 8u) & 0x10u) == 0u && r_u32(actor + 12u) != 0u)
    {
        transform = r_u32(r_u32(object + 24u));
        if (native_output)
            native_output[0] = r_u32(transform + 20u);
        else
            w_u32(output, r_u32(transform + 20u));
        object = r_u32(actor + 8u);
        transform = r_u32(r_u32(object + 24u));
        if (native_output)
            native_output[1] = r_u32(transform + 24u);
        else
            w_u32(output + 4u, r_u32(transform + 24u));
        object = r_u32(actor + 8u);
        link = r_u32(object + 24u);
        y = native_output ? native_output[1] : r_u32(output + 4u);
        transform = r_u32(link);
        result = 0u - y;
        z = r_u32(transform + 28u);
        result -= 8u;
    }
    else
    {
        object = r_u32(actor + 8u);
        transform = r_u32(object + 12u);
        if (native_output)
            native_output[0] = r_u32(transform + 20u);
        else
            w_u32(output, r_u32(transform + 20u));
        object = r_u32(actor + 8u);
        transform = r_u32(object + 12u);
        if (native_output)
            native_output[1] = r_u32(transform + 24u);
        else
            w_u32(output + 4u, r_u32(transform + 24u));
        object = r_u32(actor + 8u);
        transform = r_u32(object + 12u);
        y = native_output ? native_output[1] : r_u32(output + 4u);
        z = r_u32(transform + 28u);
        result = 0u - y;
    }
    if (native_output)
    {
        native_output[1] = result;
        native_output[2] = z;
    }
    else
    {
        w_u32(output + 4u, result);
        w_u32(output + 8u, z);
    }
    return (sint32)result;
}

sint32 sub_8003A2A8(uint32 actor, uint32 output)
{
    FUNCTION_MARKER(0x8003A2A8u, "SCUS_942.40");
    return sf_actor_query_origin_values(actor, output, NULL);
}

uint32 sf_actor_query_origin_native(uint32 actor, uint32 position[3])
{
    return (uint32)sf_actor_query_origin_values(actor, 0, position);
}

static sint32 sf_find_data_file_core(uint32 filename_guest, const char *path, uint32 metadata_guest, CdlFILE *metadata_native)
{
    CdlFILE metadata;
    const char *separator, *tail;
    char name[16], *version;
    size_t length;
    uint32 archive, entry, offset, sectors, sector;
    sint32 index;
    if (r_u32(0x8011661C))
    {
        if (!path)
            path = sf_file_string_native(filename_guest);
        separator = strrchr(path, '\\');
        tail = separator ? separator + 1 : path;
        length = strlen(tail);
        if (length >= sizeof(name))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800DEB50: archive filename exceeds the private 16-byte buffer\n"));
            abort();
        }
        memcpy(name, tail, length + 1);
        version = strchr(name, ';');
        if (version)
            *version = 0;
        offset = 16;
        for (index = 0; index < 16; ++index)
        {
            entry = r_u32(0x8011661C) + offset;
            if (!strcmp(sf_file_string_native(entry), name))
            {
                archive = r_u32(0x8011661C);
                sector = r_u32(entry + 16);
                sector += r_u32(archive + 8);
                if (metadata_native)
                    CdIntToPos((sint32)sector, &metadata_native->pos);
                else
                    sub_800EDA20((sint32)sector, metadata_guest);
                sectors = r_u32(entry + 20);
                if (!sectors)
                    return 0;
                if (metadata_native)
                    metadata_native->size = sectors << 11;
                else
                    w_u32(metadata_guest + 4, sectors << 11);
                return 1;
            }
            offset += 24;
        }
    }
    if ((!metadata_native && !metadata_guest) || (!path && !filename_guest))
        return 0;
    if (!path)
        path = sf_file_string_native(filename_guest);
    if (!sf_data_file_info_native(path, metadata_native ? metadata_native : &metadata))
        return 0;
    if (!metadata_native)
    {
        const uint8 *bytes = (const uint8 *)&metadata;
        uint32 index;
        for (index = 0; index < sizeof(metadata); ++index)
            w_u8(metadata_guest + index, bytes[index]);
    }
    return 1;
}

uint32 sub_800DEB50(uint32 metadata, uint32 filename)
{
    FUNCTION_MARKER(0x800DEB50, "SCUS_942.40");
    return sf_find_data_file_core(filename, NULL, metadata, NULL) ? metadata : 0;
}

sint32 sf_find_data_file_native(uint32 filename, CdlFILE *metadata)
{
    return sf_find_data_file_core(filename, NULL, 0, metadata);
}

sint32 sf_find_data_file_text_native(const char *filename, CdlFILE *metadata)
{
    return sf_find_data_file_core(0, filename, 0, metadata);
}

sint32 sub_800C30EC(uint32 row, sint16 left, sint16 right)
{
    FUNCTION_MARKER(0x800C30EC, "SCUS_942.40");
    sint8 count = r_s8(row + 16);
    if (count <= 0)
        return count;
    for (sint32 ordinal = 0; ordinal < count; ++ordinal)
    {
        sint32 voice = sub_800C3470(r_s32(row + 20), ordinal);
        uint8 bank = r_u8(row + 2);
        uint8 program = r_u8(row + 5);
        uint8 first_tone = r_u8(row + 6);
        uint32 resource = r_u32(0x801311B0 + bank * 4);
        sint16 output_left, output_right;
        sf_voice_mix_native(resource, program, first_tone + ordinal, left, right, &output_left, &output_right);
        sub_800F9F40(voice, output_left, output_right);
        count = r_s8(row + 16);
    }
    return 0;
}

sint32 sub_80094888(void)
{
    PSX_RECT rectangle = {768, 160, 16, 32};
    uint32 node, next, count = 0, packet = 0x8012B8A8, object;
    FUNCTION_MARKER(0x80094888, "SCUS_942.40");
    sf_load_image_native(&rectangle, 0x8013C190);
    node = r_u32(0x80116AE8);
    while (node)
    {
        next = r_u32(node + 8);
        if (count < 6)
        {
            object = r_u32(node);
            if (sub_80094668(object, packet, 4) & 0xFF)
            {
                packet += 192;
                ++count;
            }
        }
        sub_800DE6E0(0x80116AE8, node);
        node = next;
    }
    if (count >= 6)
        return count << 1;
    packet = 0x8012B8A8 + 192 * count;
    do
    {
        sub_80094820(packet);
        ++count;
        packet += 192;
    } while (count < 6);
    return 0;
}

uint32 sub_80017ED8(uint32 event, sint16 object_index, uint32 previous_result)
{
    uint32 object, flags, bit, result, previous_stamp, stamp, callback;
    uint16 item;
    FUNCTION_MARKER(0x80017ED8u, "SCUS_942.40");
    object = r_u32(0x8011699C);
    if (!object)
        return previous_result;
    flags = r_u32(object + 24u);
    bit = 1u << (event & 31);
    result = flags | bit;
    if (flags & bit)
        return result;
    w_u32(object + 24u, result);
    flags = r_u32(object + 28u);
    previous_stamp = r_u32(0x80116B08);
    stamp = r_u32(0x80116A88u);
    result = flags | bit;
    w_u32(object + 28u, result);
    if (previous_stamp == stamp)
        return result;
    if (r_u8(0x80116A91))
        sub_80017EA4();
    w_u8(0x80116A91, 0);
    item = object_index == -1 ? 0xFFFF : sub_8002D224(object_index);
    if (item == 0xFFFFu)
    {
        if (r_u8(0x80116944u))
        {
            w_u8(0x80116A91, 1);
            callback = 0x80017E18u;
        }
        else
            callback = 0x80017DD4u;
        sub_80016834(callback, 1, 0, 1);
    }
    else
        w_u8(0x80116A91, 1);
    stamp = r_u32(0x80116A88u);
    w_u32(0x80116B08, stamp);
    return stamp;
}

static sint32 sf_timed_text_finish_native(uint16 handle, sint32 duration)
{
    uint32 object, tick, scale, index, offset;
    if (handle == 0xFFFFu)
        return handle;
    object = sub_80083584(handle);
    tick = r_u32(0x801169A4u);
    if (duration)
        w_u32(object + 8u, tick + (uint32)duration);
    else
        w_u32(object + 8u, tick + 24u + 2u * r_u16(object + 12u));
    scale = r_u8(object + 19u);
    if (scale >= 2u && r_u16(object + 12u))
    {
        index = 0u;
        offset = 0u;
        do
        {
            uint32 packet = r_u32(object) + offset;
            uint16 y = r_u16(packet + 6u);
            ++index;
            w_u16(packet + 6u, y - 8u * (scale - 1u));
            offset += 44u;
        } while (index < r_u16(object + 12u));
    }
    return handle;
}

sint32 sub_80085D04(uint32 text, sint32 duration)
{
    uint16 handle;
    FUNCTION_MARKER(0x80085D04u, "SCUS_942.40");
    handle = (uint16)sub_8008582C(6, text, -1, 0);
    return sf_timed_text_finish_native(handle, duration);
}

sint32 sf_timed_text_native(const char *text, sint32 duration)
{
    uint16 handle = (uint16)sf_text_add_native(6, text, -1, 0);
    return sf_timed_text_finish_native(handle, duration);
}

uint32 sub_8003BD80(void)
{
    uint32 selected, previous, index, record;
    FUNCTION_MARKER(0x8003BD80u, "SCUS_942.40");
    selected = r_u32(0x801169A4u) % 6u;
    previous = selected == 0u ? 5u : selected - 1u;
    for (index = 0u; index < 6u; ++index)
    {
        record = 0x8011BA0Cu + 48u * index;
        if (selected == index && r_s32(0x8011BB2Cu + 4u * index) >= 3686)
        {
            if (r_u32(record) == 0u)
                sub_800C7BB0(r_s32(0x80116998u), record);
        }
        else if (index != previous)
        {
            if (r_u32(record) != 0u)
                sub_800C7BF8(r_s32(0x80116998u), record);
        }
    }
    return 0u;
}

sint32 sub_80040FDC(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    uint32 primitive, flags;
    sint32 index, colour;
    FUNCTION_MARKER(0x80040FDC, "SCUS_942.40");
    primitive = (uint32)a1;
    colour = (a3 & 0xFFFFFF) | 0x40000000;
    for (index = 0; index < a2; ++index)
    {
        sub_800C8148(primitive, colour, 0x04000400, 0x04000400);
        flags = r_u8(primitive + 15);
        w_u8(primitive + 15, (uint8)(a4 ? flags | 2 : flags & 0xFD));
        if (!r_u32(primitive))
            sub_800C7BB0(r_s32(0x80116998), primitive);
        primitive += 24;
    }
    return a1;
}

sint32 sub_80082ED4(sint32 a1)
{
    FUNCTION_MARKER(0x80082ED4u, "SCUS_942.40");
    uint32 node = r_u32(r_u32(0x80115C78u) ? 0x80116B3Cu : 0x80116A08u);
    uint32 result = r_u32(0x8011609Cu);
    if (result)
    {
        uint32 object = r_u32(result);
        result = r_u32(object + 24u);
        if (result == (uint32)a1)
        {
            result = 0x80152D58u;
            if (r_u32(object + 16u) != result)
            {
                w_u32(object + 16u, 0x80080750u);
                result = 0xFFFFFFFFu;
                w_u32(object + 28u, result);
                w_u32(0x8011609Cu, 0);
            }
        }
    }
    while (node)
    {
        uint32 object = r_u32(node);
        result = r_u32(object + 24u);
        uint32 next = r_u32(node + 8u);
        if (result == (uint32)a1)
        {
            uint32 head = r_u32(0x80115C78u) ? 0x80116B3Cu : 0x80116A08u;
            result = sub_800DE6E0(head, node);
            w_u32(object + 28u, 0xFFFFFFFFu);
        }
        node = next;
    }
    return (sint32)result;
}

sint32 sub_80059108(sint32 a1)
{
    uint32 actor = (uint32)a1, control, category, state, record, type, flags;
    sint32 identity;
    FUNCTION_MARKER(0x80059108u, "SCUS_942.40");
    control = r_u32(actor + 16u);
    category = r_u8(control + 8u);
    state = r_u32(actor + 28u);
    if (category != 2u)
        return 0;
    if (r_u8(state + 83u) || r_u8(state + 65u))
        return 0;
    identity = r_s16(actor + 2u);
    if (identity != 666)
    {
        record = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        type = r_u32(record);
        record = r_u32(0x80116B98u);
        if (r_s16(record + 20u * type) == 92)
            return 0;
    }
    if (r_u32(state + 32u) & 0x10000u)
        return 0;
    sub_80028F3C(identity, 11);
    flags = r_u32(state + 32u);
    w_u8(state + 83u, 100u);
    w_u32(state + 32u, flags | 0x10000u);
    return 1;
}

sint32 sub_80025C04(void)
{
    FUNCTION_MARKER(0x80025C04u, "SCUS_942.40");
    uint32 current = r_u32(0x80116AB0u);
    uint32 objects = r_u32(0x80115CCCu);
    uint32 entity = r_u32(objects + 76u * current + 52u);
    sint32 result = (sint32)(r_u32(r_u32(entity + 16u)) & 0x100u);
    if (result)
    {
        sub_80028F3C(r_s16(entity + 2u), 70);
        result = 2;
        if (r_u8(0x80116A94u) == 2u)
        {
            sint16 identity = r_s16(entity + 2u);
            uint32 mode;
            current = r_u32(0x80116AB0u);
            if ((uint32)(sint32)identity == current)
                mode = r_u32(0x80115FB8u);
            else
            {
                objects = r_u32(0x80115CCCu);
                mode = r_u8(objects + 76u * (uint32)(sint32)identity + 36u);
            }
            result = 14;
            if (mode != 14u)
                result = sub_80028F3C(r_s16(entity + 2u), 21);
        }
    }
    w_u8(0x80116A94u, 0u);
    return result;
}

static sint32 sf_shadow_colour_values(uint32 object, uint32 output, uint8 *native_colour)
{
    uint32 model, lighting, selected;
    sint16 x, y, z, fresh_y;
    sint32 intensity;
    model = r_u32(object + 8);
    if (!(r_u32(r_u32(model + 16) + 40) & 0x00400000))
        return 0;
    lighting = r_u32(model + 28);
    y = r_s16(lighting + 6);
    z = r_s16(lighting + 8);
    x = r_s16(lighting + 4);
    if ((y < z && x < z) || (y >= z && x < y))
    {
        selected = r_u16(lighting + 6);
        z = r_s16(lighting + 8);
        fresh_y = r_s16(lighting + 6);
        if (fresh_y < z)
            selected = z;
        intensity = (sint16)selected;
    }
    else
        intensity = r_s16(lighting + 4);
    intensity /= 16;
    if (intensity <= 0)
        intensity = 0;
    else if (intensity >= 256)
        intensity = 255;
    if (native_colour)
    {
        native_colour[2] = (uint8)intensity;
        native_colour[1] = (uint8)intensity;
        native_colour[0] = (uint8)intensity;
    }
    else
    {
        w_u8(output + 2, intensity);
        w_u8(output + 1, intensity);
        w_u8(output, intensity);
    }
    return 1;
}

sint32 sub_800937DC(uint32 object, uint32 output)
{
    FUNCTION_MARKER(0x800937DC, "SCUS_942.40");
    return sf_shadow_colour_values(object, output, NULL);
}

sint32 sf_shadow_colour_native(uint32 actor, uint8 colour[3])
{
    return sf_shadow_colour_values(actor, 0, colour);
}

sint32 sub_8002FB1C(void)
{
    uint32 camera;
    FUNCTION_MARKER(0x8002FB1Cu, "SCUS_942.40");
    sub_80018014(0x8013C730u, 0, 0, 0, 827, 0x80115E84u, 2, 1000, 0x8010B790u, 0x8010B898u, 0, 0);
    camera = r_u32(0x80115D84u);
    sub_80018964(0x8013C730u, camera);
    w_u32(0x8013D44Cu, 137);
    w_u8(0x8013D470u, 1);
    sub_80018994(0x8013C730u, 1, 8, 2);
    w_u32(0x8013D44Cu, 827);
    w_u8(0x8013D470u, 1);
    sub_80018994(0x8013C730u, 1, 8, 3);
    w_u32(0x80115E9Cu, 827);
    w_u32(0x80115EA0u, 827);
    return 1;
}

sint32 sub_80025D04(sint16 identity)
{
    FUNCTION_MARKER(0x80025D04u, "SCUS_942.40");
    uint32 current = r_u32(0x80116AB0u);
    uint32 entity;
    uint32 flags;
    uint8 phase;
    sint32 ticks = 20;
    sint32 result;
    if ((uint32)(sint32)identity != current)
        return (sint32)current;
    entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)identity + 52u);
    flags = r_u32(r_u32(entity + 16u));
    if (flags & 2u)
        ticks = 5;
    else if (!(flags & 4u) && (flags & 8u))
        ticks = 10;
    if (r_u32(r_u32(entity + 16u)) & 0x100000u)
        ticks += 3;
    phase = r_u8(0x80116A94u);
    if (phase == 1u)
    {
        sub_800C8A9C(0x80025C04u, ticks, 0u);
        result = 2;
    }
    else if (!phase)
    {
        sub_800C8A9C(0x80025C04u, ticks, 0u);
        result = 3;
    }
    else
        return 1;
    w_u8(0x80116A94u, (uint8)result);
    return result;
}

sint32 sub_80035B24(uint32 state)
{
    uint32 active, table, row, record, countdown, result;
    FUNCTION_MARKER(0x80035B24u, "SCUS_942.40");
    active = r_u8(state + 368u);
    table = r_u32(state + 96u);
    if (active == 1u)
    {
        w_u8(state + 368u, 0u);
        record = table;
        for (row = 0u; row < 4u; ++row, record += 28u)
        {
            if (r_u32(record + 8u) != 0u || r_u32(record + 12u) != 0u || r_u32(record + 16u) != 0u)
            {
                w_u8(state + 368u, 1u);
                break;
            }
        }
    }
    if ((uint8)sub_80035524() != 0u)
    {
        record = table;
        for (row = 0u; row < 4u; ++row, record += 28u)
        {
            w_u32(record + 8u, 0u);
            w_u32(record + 12u, 0u);
            w_u32(record + 16u, 0u);
        }
        w_u32(state + 24u, 0u);
    }
    countdown = r_u32(state + 364u);
    result = countdown - 1u;
    if ((sint32)countdown > 0)
        w_u32(state + 364u, result);
    return (sint32)result;
}

sint32 sub_800D85BC(sint32 mode, uint32 payload, uint32 ticks)
{
    FUNCTION_MARKER(0x800D85BC, "SCUS_942.40");
    switch (mode)
    {
        case 0:
            if (r_u8(0x8011688C) == 0)
                break;
            w_u8(0x80116888, (uint8)payload != 0);
            sub_800C8A9C(0x800D85A8, (uint8)ticks, 0);
            break;
        case 1:
            if (r_u8(0x8011688C) == 0)
                return 6;
            w_u8(0x80116889, payload);
            sub_800C8A9C(0x800D85A8, (uint8)ticks, 1);
            break;
        case 2:
            w_u8(0x80116888, 0);
            w_u8(0x80116889, 0);
            break;
        case 3:
            w_u8(0x8011688C, 1);
            break;
        case 4:
            w_u8(0x8011688C, 0);
            w_u8(0x80116888, 0);
            w_u8(0x80116889, 0);
            break;
        default:
            break;
    }
    return r_u8(0x8011688C) != 0 ? 7 : 6;
}

sint32 sub_80046468(sint16 index, sint32 unused, sint32 suppressed)
{
    uint32 base, actor, player, row, kind, flags;
    sint32 owner;
    FUNCTION_MARKER(0x80046468, "SCUS_942.40");
    base = r_u32(0x80115CCC);
    actor = r_u32(base + 76 * (uint32)(sint32)index + 52);
    player = r_u32(0x80116AB0);
    owner = r_s16(actor + 2);
    if ((uint32)owner == player)
        kind = r_u32(0x80115FB8);
    else
    {
        row = base + 76 * (uint32)owner;
        kind = r_u8(row + 36);
        if (!kind)
        {
            flags = r_u32(row + 36) & 0x3000;
            kind = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
        }
    }
    if (kind - 6 < 2)
    {
        if (suppressed)
            return 1;
        return sub_8006BC98(1, 14, (sint32)actor, 0);
    }
    return sub_8006BC98(1, 19, (sint32)actor, 0);
}

uint32 sub_80028F3C(sint32 identity, sint32 event)
{
    FUNCTION_MARKER(0x80028F3Cu, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * (uint32)identity + 52u);
    uint32 controller = r_u32(actor + 16u);
    uint32 state = r_u32(controller + 12u);
    uint32 result = controller;
    if (event)
    {
        uint32 duration = r_u32(0x80116634u);
        if (duration)
        {
            sint32 owner = r_s16(0x80116630u);
            sint32 actor_identity = r_s16(actor + 2u);
            if (owner == actor_identity)
            {
                uint32 now = r_u32(0x801169A4u);
                uint32 start = r_u32(0x80116638u);
                result = duration < now - start;
                if (result)
                {
                    w_u32(0x80116634u, 0u);
                    w_u32(0x80116638u, 0u);
                }
                return result;
            }
        }
        result = (uint8)sub_80028F04(state, event);
        if (result)
        {
            result = (uint8)sub_800DE5A0(0x80115E40u, 0u, (sint32)actor);
            if (!result)
                return sub_800DE5E0(0x80115E40u, actor);
        }
    }
    return result;
}

sint32 sub_800DDF84(uint32 object)
{
    FUNCTION_MARKER(0x800DDF84, "SCUS_942.40");
    DrawSync(0);
    if (object + 12 == 0)
        return 19;
    PSX_RECT image;
    image.x = (sint16)r_u16(object + 16);
    image.y = (sint16)r_u16(object + 18);
    image.w = (sint16)r_u16(object + 20);
    image.h = (sint16)r_u16(object + 22);
    uint32 pixels = r_u32(object + 24);
    sf_load_image_native(&image, pixels);
    if (r_u32(object + 12) & 8)
    {
        PSX_RECT palette;
        palette.x = (sint16)r_u16(object + 28);
        palette.y = (sint16)r_u16(object + 30);
        palette.w = (sint16)r_u16(object + 32);
        palette.h = (sint16)r_u16(object + 34);
        pixels = r_u32(object + 36);
        sf_load_image_native(&palette, pixels);
    }
    w_u8(object + 9, 1);
    return 0;
}

sint32 sf_texture_upload_native(SF_TEXTURE_RESOURCE *texture)
{
    PSX_RECT rectangle;
    DrawSync(0);
    if (!texture)
        abort();
    rectangle = texture->pixels;
    sf_load_image_native(&rectangle, texture->pixel_data);
    if (texture->mode & 8u)
    {
        rectangle = texture->palette;
        sf_load_image_native(&rectangle, texture->palette_data);
    }
    texture->uploaded = 1u;
    return 0;
}

static sint32 sf_angle_step_outputs(sint32 current, sint32 target, sint32 rate, uint32 mode, uint32 step, uint32 remaining, sint32 *native_step, sint32 *native_remaining)
{
    uint32 difference = (uint32)target - (uint32)current;
    if ((sint32)difference > 2048)
        difference -= 4096u;
    else if ((sint32)difference < -2048)
        difference += 4096u;
    uint32 applied;
    if ((mode & 0xFFu) == 1)
        applied = sub_800C6D4C((sint32)difference, rate);
    else
    {
        uint32 limit = rate;
        if (rate < 0)
            limit = 0u - limit;
        if ((sint32)difference >= 0)
            applied = (sint32)difference < (sint32)limit ? difference : limit;
        else
        {
            uint32 magnitude = 0u - difference;
            applied = (sint32)magnitude < (sint32)limit ? difference : 0u - limit;
        }
    }
    if (native_step)
        *native_step = applied;
    else
        w_u32(step, applied);
    uint32 stored_step = native_step ? *native_step : r_u32(step);
    if (native_remaining)
        *native_remaining = difference - stored_step;
    else
        w_u32(remaining, difference - stored_step);
    return 0;
}

sint32 sub_800E1480(sint32 current, sint32 target, sint32 rate, uint32 mode, uint32 step, uint32 remaining)
{
    FUNCTION_MARKER(0x800E1480u, "SCUS_942.40");
    return sf_angle_step_outputs(current, target, rate, mode, step, remaining, NULL, NULL);
}

void sf_angle_step_native(sint32 from, sint32 target, sint32 factor, uint8 mode, sint32 *applied, sint32 *remaining)
{
    sf_angle_step_outputs(from, target, factor, mode, 0, 0, applied, remaining);
}

void sub_800848D4(uint32 packet, uint32 count)
{
    FUNCTION_MARKER(0x800848D4, "SCUS_942.40");
    while (count)
    {
        w_u32(packet, 0x01000000);
        w_u16(packet + 10, 8);
        w_u16(packet + 12, 13);
        w_u16(packet + 16, 768);
        w_u16(packet + 24, 0);
        w_u16(packet + 26, 0);
        w_u16(packet + 18, 483);
        w_u8(packet + 20, 0);
        w_u8(packet + 21, 0);
        w_u8(packet + 22, 0);
        w_u32(packet + 32, 0);
        w_u16(packet + 28, 4096);
        w_u16(packet + 30, 4096);
        w_u32(packet + 36, 0);
        w_u32(packet + 40, 0);
        sub_800DE31C(packet, 1);
        --count;
        packet += 44;
    }
}

uint32 sub_8003B030(void)
{
    uint32 index, first, second, offset;
    FUNCTION_MARKER(0x8003B030u, "SCUS_942.40");
    for (index = 0u; index < 7u; ++index)
        if (r_s32(0x8010C368u + 4u * index) > 0)
            w_u32(0x8010C368u + 4u * index, 1u);
    sub_80044848(0);
    sub_8003B1FC();
    sub_8003B1FC();
    for (index = 0u; index < 6u; ++index)
    {
        w_u32(0x8011B888u + 24u * index, 0x04000400u);
        w_u32(0x8011B884u + 24u * index, 0x04000400u);
    }
    first = r_u32(0x8011B4B0u);
    second = r_u32(0x8011B4B8u);
    w_u32(0x8011B4D4u, first);
    w_u32(0x8011B4DCu, second);
    for (index = 0u; index < 4u; ++index)
    {
        offset = 36u * index;
        first = r_u32(0x8011B4B0u + offset);
        second = r_u32(0x8011B4B8u + offset);
        w_u32(0x8011B4B4u + offset, first);
        w_u32(0x8011B4BCu + offset, second);
    }
    return 0u;
}

sint32 sub_8001AF64(void)
{
    FUNCTION_MARKER(0x8001AF64u, "SCUS_942.40");
    uint32 index;
    for (index = 0; index < 2u; ++index)
    {
        uint32 slot = 0x80115D74u + 4u * index;
        uint32 camera = r_u32(slot);
        if (camera)
        {
            uint32 object = r_u32(camera);
            uint32 matrix = r_u32(object);
            sub_800DBBD4(matrix, 0u, 0x80130158u + 32u * index);
            camera = r_u32(slot);
            object = r_u32(camera);
            w_u32(0x8012C9E8u + 4u * index, r_u16(object + 4u));
        }
    }
    for (index = 0; index < 2u; ++index)
    {
        uint32 camera = r_u32(0x80115D74u + 4u * index);
        if (camera)
            sub_8001B120(camera);
    }
    return 1;
}

sint32 sub_800CA618(void)
{
    FUNCTION_MARKER(0x800CA618, "SCUS_942.40");
    sub_800E5000(0);
    sub_800E4C84(1);
    sub_800C82B8();
    sub_800E9024();
    sub_800E4C84(1);
    sub_800C82B8();
    sub_800E9024();
    for (uint32 offset = 0; offset < 40; offset += 20)
    {
        sub_800E9C44(0, 0, 0x8012CD10 + offset);
        if (r_u32(0x8013D560 + offset))
            sub_800E9C44(0, 0, 0x8013D560 + offset);
    }
    return sub_800E5000(0);
}

sint32 sub_800C19D0(uint32 resource, sint16 index, sint16 field)
{
    FUNCTION_MARKER(0x800C19D0, "SCUS_942.40");
    if (index == -1)
        return -1;
    if (r_u8(resource + 12) - 1 < index)
        return 0;
    uint32 records = r_u32(resource + 4);
    if ((r_u16(records + index * 24) & 31) == 11)
    {
        ++index;
        field = -1;
    }
    if (field == -2)
        return r_u8(records + index * 24 + 9);
    if (field == -1)
        return r_u8(records + index * 24 + 12);
    return 0;
}

static sint32 sf_target_direction_ray_values(uint32 request, const SF_TARGET_RAY *native_request)
{
    uint32 direction, origin, scaled[3], endpoint[4], index;
    sint32 scale, coordinate;
    for (index = 0; index < 3; ++index)
    {
        direction = native_request ? 0 : r_u32(request + 16);
        scale = native_request ? native_request->length : r_s32(request + 24);
        coordinate = native_request ? (sint32)native_request->vector[index] : r_s32(direction + 4 * index);
        scaled[index] = (uint32)sub_800C6D4C(coordinate, scale);
    }
    for (index = 0; index < 3; ++index)
    {
        origin = native_request ? 0 : r_u32(request);
        endpoint[index] = (native_request ? native_request->origin[index] : r_u32(origin + 4 * index)) + scaled[index];
    }
    /* sf-segment-wrapper-private-fourths repair */
    endpoint[3] = 0;
    if (native_request)
        return sf_target_segment_endpoint_native(native_request, endpoint);
    /* sf-segment-wrapper-dangling-pointers repair */
    w_u32(request + 4, 0);
    return (uint8)sf_segment_vectors_query_native(request, NULL, endpoint);
}

sint32 sub_8003A7FC(sint32 input)
{
    FUNCTION_MARKER(0x8003A7FCu, "SCUS_942.40");
    return sf_target_direction_ray_values((uint32)input, NULL);
}

uint8 sf_target_direction_ray_native(const SF_TARGET_RAY *request)
{
    return (uint8)sf_target_direction_ray_values(0, request);
}

uint32 sf_actor_collision_direction_native(const SF_ACTOR_COLLISION_QUERY *query)
{
    uint32 scaled[3];
    sint32 endpoint[4];
    SF_ACTOR_COLLISION_QUERY segment = *query;
    for (uint32 index = 0; index < 3; ++index)
        scaled[index] = (uint32)sub_800C6D4C(query->vector[index], query->length);
    for (uint32 index = 0; index < 3; ++index)
        endpoint[index] = (sint32)((uint32)query->origin[index] + scaled[index]);
    endpoint[3] = 0; /* sf-segment-wrapper-private-fourths repair */
    segment.vector = endpoint;
    return (uint8)sf_actor_collision_segment_native(&segment);
}
