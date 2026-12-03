#include "game_draft.h"
#include "batch.h"
void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void sf_draft_missing_gte_800770F8_1(sint32 *output1, sint32 *output2);
void sf_draft_missing_gte_800770F8_2(sint32 *output1);
void sf_draft_missing_gte_800770F8_3(sint32 *output1, sint32 *output2, sint32 *output3);
void sf_draft_missing_gte_800D39D8_1(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, uint32 memory6, uint32 memory7, uint32 memory8, sint32 *output9, sint32 *output10, sint32 *output11);
void sf_draft_missing_gte_800D39D8_2(sint32 input1, sint32 input2);
void sf_draft_missing_gte_800D39D8_3(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D39D8_4(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D39D8_5(sint32 *output1, sint32 *output2);
void sf_draft_missing_gte_800D39D8_6(sint32 *output1);
void sf_draft_missing_gte_800D39D8_7(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, sint32 input6, sint32 input7, sint32 input8);
void sf_draft_missing_gte_800D5824_1(sint32 *output1, sint32 *output2, sint32 *output3);
void sf_draft_missing_gte_800D5824_2(sint32 *output1, sint32 *output2, sint32 *output3);
/* TODO Resolve external dependency signatures */
uint32 sub_80086540(uint16 item, uint32 delay);
uint32 sub_800CD630(uint32 slot);
uint32 sub_800CD68C(uint32 slot);

static void sf_animation_workspace_allocation_failed(sint32 line)
{
    sub_800DDC34(1, 0, 0x80115E44, line);
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800288BC: mandatory allocation failed at s/cas.c:%d\n", line));
    abort();
}

sint32 sub_800288BC(sint32 identity, sint32 profiles, sint32 resources, sint32 capacity)
{
    FUNCTION_MARKER(0x800288BC, "SCUS_942.40");
    uint32 actor, profile, list, count, index, state, object, slots, result;
    actor = r_u32(r_u32(0x80115CCC) + 76 * (uint32)identity + 52);
    profile = profiles;
    for (index = 0; index < 108; ++index)
    {
        count = 0;
        list = r_u32(profile + 24);
        while (r_s16(list) >= 0)
        {
            list += 24;
            ++count;
        }
        w_u16(profile + 42, (uint16)count);
        profile += 44;
    }
    object = sub_800DE414(24);
    if (!object)
        sf_animation_workspace_allocation_failed(615);
    state = sub_800DE414(172);
    if (!state)
        sf_animation_workspace_allocation_failed(619);
    slots = sub_800DE414((uint32)capacity * 4);
    w_u32(state + 4, slots);
    if (!slots)
        sf_animation_workspace_allocation_failed(622);
    w_u8(state, 0);
    w_u8(state + 1, (uint8)capacity);
    w_u32(state + 8, 0xFFFFFFFF);
    w_u16(state + 108, 0);
    for (index = 0; index < 3; ++index)
    {
        w_u32(state + 12 + index * 4, 255);
        w_u32(state + 24 + index * 4, 0);
    }
    w_u8(object + 8, 1);
    w_u8(object + 9, 1);
    w_u32(object + 12, state);
    w_u32(object + 16, profiles);
    w_u32(object + 20, resources);
    w_u32(actor + 16, object);
    w_u32(object, 0);
    w_u32(r_u32(actor + 16) + 4, 0);
    result = 20;
    if (!r_u32(0x8010B5D4))
    {
        w_u8(0x8010B5D0, 0);
        w_u8(0x8010B5D1, 20);
        result = sub_800DE414(172);
        w_u32(0x8010B5D4, result);
        if (!result)
            sf_animation_workspace_allocation_failed(663);
    }
    return (sint32)result;
}

uint32 sub_8003129C(uint32 actor)
{
    uint32 control, table, target, result, player;
    sint32 identity, target_id;
    FUNCTION_MARKER(0x8003129Cu, "SCUS_942.40");
    control = r_u32(actor + 20u);
    target_id = r_s16(control);
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    player = r_u32(0x80116AB0u);
    target = r_u32(table + 76u * (uint32)target_id + 52u);
    if ((uint32)identity == player)
    {
        uint32 flags = r_u32(r_u32(actor + 16u));
        uint32 mode = (flags >> 20) & 1u;
        uint32 elapsed;
        sint32 maximum;
        if (!(flags & 2u) || mode != r_u32(0x80116668u) || (flags & 0x01001400u))
        {
            uint32 now = r_u32(0x80116A88u);
            w_u32(0x80116668u, mode);
            w_u32(control + 204u, now);
        }
        elapsed = (r_u32(0x80116A88u) - r_u32(control + 204u)) >> 2;
        if (elapsed >= 101u)
            elapsed = 100u;
        result = (uint32)r_s16(r_u32(control + 48u) + 20u) * elapsed;
        table = r_u32(control + 48u);
        w_u16(control + 64u, (uint16)result);
        result = (uint32)(sint32)(sint16)result;
        maximum = r_s16(table + 22u);
        if (maximum < (sint32)result)
            w_u16(control + 64u, (uint16)maximum);
        return result;
    }
    result = r_u32(target + 16u);
    if (!result)
    {
        w_u16(control + 68u, 0);
        return result;
    }
    {
        uint32 flags = r_u32(result);
        if (flags & 0x400u)
        {
            uint32 now = r_u32(0x80116A88u);
            table = r_u32(control + 48u);
            w_u32(control + 204u, 0u - now);
            result = r_u16(table + 34u);
            w_u16(control + 68u, (uint16)result);
        }
        else if (flags & 8u)
        {
            uint32 now = r_u32(0x80116A88u);
            table = r_u32(control + 48u);
            w_u32(control + 204u, now);
            result = r_u16(table + 32u);
            w_u16(control + 68u, (uint16)result);
        }
        else
        {
            uint32 timestamp, elapsed;
            sint32 base, decline;
            table = r_u32(control + 48u);
            timestamp = r_u32(control + 204u);
            base = r_s16(table + 32u);
            if ((sint32)timestamp < 0)
            {
                timestamp = 0u - timestamp;
                base = r_s16(table + 34u);
            }
            elapsed = (r_u32(0x80116A88u) - timestamp) >> 2;
            if (elapsed >= 101u)
                elapsed = 100u;
            decline = (sint32)((0u - elapsed) * (uint32)r_s16(r_u32(0x80116A60u) + 76u));
            result = (uint32)base - (uint32)decline;
            if (base < decline)
                w_u16(control + 68u, (uint16)result);
        }
    }
    return result;
}

sint32 sub_80059CF4(sint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x80059CF4u, "SCUS_942.40");
    uint32 actor = (uint32)a1, graph = (uint32)a2;
    uint32 state = r_u32(actor + 28u);
    sint32 candidate = -1, identity, excluded, link;
    uint32 kind, current;
    sint32 dynamic = 0;

    if (r_u8(state + 72u))
    {
        identity = r_s16(actor + 2u);
        if (identity == 666)
            dynamic = 1;
        else
        {
            uint32 type = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
            uint32 types = r_u32(0x80116B98u);
            dynamic = r_s16(types + 20u * type) != 2;
        }
    }
    if (dynamic)
    {
        if (r_u32(state + 32u) & 0x20000000u)
        {
            kind = (r_u16(graph + 12u * (uint32)a3 + 6u) & 0xF00u) >> 8;
            sint32 change = 0;
            if (kind == 6u)
            {
                uint32 time = r_u32(r_u32(actor + 20u) + 212u);
                sint32 limit = r_s16(0x80116A22u) - 409;
                change = (sint32)(time & 0xFFFF3FFFu) < limit;
            }
            if (change)
            {
                current = r_u32(actor + 28u);
                w_u32(current + 32u, r_u32(current + 32u) | 0x80000u);
                w_u8(state + 65u, 0);
                excluded = -1;
            }
            else
                excluded = r_u8(state + 68u);
            candidate = (sint32)sub_80059488(graph, a3, excluded);
        }
        else
            candidate = sub_80059574(a1, a2);
    }
    else
    {
        link = r_s8(graph + 12u * (uint32)a3 + 8u);
        kind = (r_u16(graph + 12u * (uint32)link + 6u) & 0xF00u) >> 8;
        if (link >= 0 && kind != 1u && kind != 7u)
            candidate = link;
    }
    if (candidate < 0)
        return 0;
    current = r_u8(state + 67u);
    if ((sint32)current == candidate)
        return 0;
    w_u8(state + 68u, current);
    w_u8(state + 67u, candidate);
    w_u8(state + 73u, 255u);
    return 1;
}

static void sf_copy_common_sound_path(uint32 source)
{
    uint32 first = r_u32(source);
    uint32 second = r_u32(source + 4u);
    uint32 third = r_u32(source + 8u);
    w_u32(0x8001218Cu, first);
    w_u32(0x80012190u, second);
    w_u32(0x80012194u, third);
    first = r_u32(source + 12u);
    second = r_u32(source + 16u);
    w_u32(0x80012198u, first);
    w_u32(0x8001219Cu, second);
}

void sub_8006B618(void)
{
    uint32 instruments, header, samples, result;
    sint32 allocation_state;
    FUNCTION_MARKER(0x8006B618u, "SCUS_942.40");
    sf_copy_common_sound_path(0x800121A0u);
    if (!sf_file_load_native(0x8001218Cu, &instruments, 0))
    {
        SF_DEBUG_OUTPUT(fputs("required sound asset could not be loaded: COMMON/INGAME.XH\n", stderr));
        abort();
    }
    result = sub_800BF09C(instruments);
    sf_copy_common_sound_path(0x800121B4u);
    w_u32(0x801167F8u, result);
    if (!sf_file_load_native(0x8001218Cu, &header, 0))
    {
        SF_DEBUG_OUTPUT(fputs("required sound asset could not be loaded: COMMON/BEEPSX.VH\n", stderr));
        abort();
    }
    allocation_state = sub_800DE4F8();
    sf_copy_common_sound_path(0x800121C8u);
    if (!sf_file_load_native(0x8001218Cu, &samples, 0))
    {
        SF_DEBUG_OUTPUT(fputs("required sound asset could not be loaded: COMMON/BEEPSX.VB\n", stderr));
        abort();
    }
    if (samples && header)
    {
        w_u32(0x8011E8B4u, sub_800BED04(header, samples));
        while ((uint16)sub_800BF02C() == 0u)
        {
        }
    }
    sub_800BF2A0(3, 5);
    sub_800DE4EC(allocation_state);
}

void sub_800D39D8(uint32 matrix)
{
    uint32 rotation[5], translated[3], offsets[3];
    uint32 first[3], second[3], final[3], xy, z, index;
    sint64 sum;
    FUNCTION_MARKER(0x800D39D8, "SCUS_942.40");
    for (index = 0; index < 5; ++index)
        rotation[index] = r_u32(0x80130CD8 + 4 * index);
    for (index = 0; index < 5; ++index)
        xport_gte_write_control(index, rotation[index]);
    sf_gte_write_data(9, r_u32(matrix + 20));
    sf_gte_write_data(10, r_u32(matrix + 24));
    sf_gte_write_data(11, r_u32(matrix + 28));
    sf_gte_execute(0x49E012);
    translated[0] = sf_gte_read_data(25);
    translated[1] = sf_gte_read_data(26);
    translated[2] = sf_gte_read_data(27);
    xy = r_u16(matrix);
    xy |= r_u32(matrix + 4) & 0xFFFF0000;
    z = r_u32(matrix + 12);
    sf_gte_write_data(0, xy);
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);
    xy = r_u16(matrix + 2);
    xy |= r_u32(matrix + 8) << 16;
    z = r_s16(matrix + 14);
    first[0] = sf_gte_read_data(9);
    first[1] = sf_gte_read_data(10);
    first[2] = sf_gte_read_data(11);
    sf_gte_write_data(0, xy);
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);
    xy = r_u16(matrix + 4);
    xy |= r_u32(matrix + 8) & 0xFFFF0000;
    z = r_u32(matrix + 16);
    second[0] = sf_gte_read_data(9);
    second[1] = sf_gte_read_data(10);
    second[2] = sf_gte_read_data(11);
    sf_gte_write_data(0, xy);
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);
    rotation[0] = (second[0] << 16) | (first[0] & 0xFFFF);
    rotation[3] = (second[2] << 16) | (first[2] & 0xFFFF);
    final[0] = sf_gte_read_data(9);
    final[1] = sf_gte_read_data(10);
    rotation[1] = (first[1] << 16) | (final[0] & 0xFFFF);
    rotation[2] = (final[1] << 16) | (second[1] & 0xFFFF);
    final[2] = sf_gte_read_data(11);
    rotation[4] = final[2];
    for (index = 0; index < 3; ++index)
        offsets[index] = r_u32(0x80130CEC + 4 * index);
    for (index = 0; index < 3; ++index)
    {
        sum = (sint64)(sint32)translated[index] + (sint32)offsets[index];
        if (sum < -2147483648LL || sum > 2147483647LL)
            xport_mips_overflow_exception(0x800D3B30 + 4 * index);
        translated[index] = sum;
    }
    for (index = 0; index < 5; ++index)
        xport_gte_write_control(index, rotation[index]);
    for (index = 0; index < 3; ++index)
        xport_gte_write_control(5 + index, translated[index]);
}

sint32 sub_80084998(sint16 x, sint16 y, sint16 width, sint16 height)
{
    FUNCTION_MARKER(0x80084998, "SCUS_942.40");
    uint32 record = 0x80120EF8;
    uint32 index;
    uint32 flags;

    for (index = 0; index < 6; ++index)
    {
        if (r_s16(record + 8) == x && r_s16(record + 10) == y && r_s16(record + 12) == width && r_s16(record + 14) == height)
        {
            uint32 node;
            flags = r_u32(record);
            w_u32(record, flags | 3);
            node = r_u32(record + 16);
            while (node)
            {
                uint32 request = r_u32(node);
                uint32 frame = r_u32(0x801169A4);
                uint32 expiry = r_u32(request + 8);
                if (frame < expiry)
                    node = r_u32(node + 8);
                else
                {
                    uint32 next = r_u32(node + 8);
                    sub_80087660(request);
                    sub_800DE6E0(record + 16, node);
                    node = next;
                }
            }
            w_u8(record + 7, 0);
            return index;
        }
        record += 20;
    }
    record = 0x80120EF8;
    index = 0;
    flags = r_u32(record);
    if (flags & 1)
    {
        do
        {
            uint32 within_range = index < 6;
            record += 20;
            if (!within_range)
                return 255;
            flags = r_u32(record);
            ++index;
        } while (flags & 1);
    }
    if (index >= 6)
        return 255;
    w_u8(record + 6, 0x80);
    w_u8(record + 5, 0x80);
    w_u8(record + 4, 0x80);
    w_u16(record + 8, x);
    w_u16(record + 10, y);
    w_u16(record + 12, width);
    w_u16(record + 14, height);
    w_u8(record + 7, 0);
    w_u32(record, 3);
    return index;
}

sint32 sub_80055D90(void)
{
    FUNCTION_MARKER(0x80055D90u, "SCUS_942.40");
    uint32 current = r_u32(0x80116700u);
    uint32 previous = r_u32(0x80116704u);
    uint32 result;
    if (current != previous)
    {
        w_u8(0x801166CCu, 0);
        if (!current)
            w_u8(0x801166C8u, 16);
        else if (!previous)
        {
            if (!r_u32(0x8011CE08u))
                sub_800CD630(0x8011CE08u);
            w_u8(0x801166C8u, 4);
        }
        w_u32(0x80116704u, r_u32(0x80116700u));
    }
    if (r_u32(0x80116700u))
    {
        uint32 fade = r_u8(0x801166C8u);
        uint32 random, amplitude, packed, object, flags, parameter;
        if (fade)
            w_u8(0x801166C8u, (uint8)(fade - 1u));
        random = (uint32)sub_800EC8F4();
        fade = r_u8(0x801166C8u);
        amplitude = ((4u - fade) << 5) + (random & 31u);
        random = (uint32)sub_800EC8F4();
        packed = (((uint32)((sint32)amplitude / 2) + (random & 31u)) << 8) + amplitude;
        object = r_u32(0x80116700u);
        w_u8(0x801166C8u, 4);
        flags = r_u32(object + 4u);
        if (flags & 0x80000u)
        {
            packed |= 0x80000000u;
            w_u32(object + 4u, flags & 0xfff7ffffu);
            w_u8(0x801166CCu, 1);
        }
        parameter = 2u * (uint32)r_s16(0x80116708u) + 100u;
        sub_800CD624((sint32)0x8011CE08u, (sint16)parameter, (sint32)packed);
        return sub_800DC8AC(r_u32(0x8011CE34u), 0, (sint32)0x8011CE38u);
    }
    result = r_u8(0x801166C8u);
    if (result)
    {
        uint32 amplitude = (result << 3) + 15u;
        uint32 packed = ((amplitude >> 1) << 8) + amplitude;
        uint32 parameter = 2u * (uint32)r_s16(0x80116708u) + 100u;
        w_u8(0x801166C8u, (uint8)(result - 1u));
        sub_800CD624((sint32)0x8011CE08u, (sint16)parameter, (sint32)packed);
        result = r_u8(0x801166C8u);
        if (result)
            return (sint32)result;
    }
    result = r_u32(0x8011CE08u);
    if (result)
    {
        result = sub_800CD68C(0x8011CE08u);
        w_u32(0x80116704u, 0);
    }
    return (sint32)result;
}

static sint32 sf_camera_offset_position_core(uint32 output_address, uint32 *native_output)
{
    uint32 camera = r_u32(0x80115D84u);
    uint32 orientation[4], rotation[3], base[3], published[4];
    sint32 displacement[3] = {0, 0, 704};
    uint32 active, index, z;
    for (index = 0u; index < 4u; ++index)
        orientation[index] = r_u32(0x800101C0u + 4u * index);
    active = r_u32(camera + 0x94Cu);
    rotation[0] = r_u32(camera + 0x954u);
    if (active)
    {
        rotation[1] = r_u32(camera + 0x958u);
        rotation[2] = r_u32(camera + 0x95Cu);
        (void)r_u32(camera + 0x960u);
    }
    else
    {
        /* authorized repair: scalar rotation leaves y and z unproduced */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001E710: camera rotation requires a vector record\n"));
        abort();
    }
    sf_vector_orient_native(displacement, rotation, displacement);
    camera = r_u32(0x80115D84u);
    active = r_u32(camera + 0x1B4u);
    base[0] = r_u32(camera + 0x1ECu);
    if (active)
    {
        base[1] = r_u32(camera + 0x1F0u);
        base[2] = r_u32(camera + 0x1F4u);
        (void)r_u32(camera + 0x1F8u);
    }
    else
    {
        /* authorized repair: scalar position leaves y and z unproduced */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001E710: camera position requires a vector record\n"));
        abort();
    }
    if (native_output)
        native_output[0] = base[0] + (uint32)displacement[0];
    else
        w_u32(output_address, base[0] + (uint32)displacement[0]);
    if (native_output)
        native_output[1] = base[1] + (uint32)displacement[1];
    else
        w_u32(output_address + 4u, base[1] + (uint32)displacement[1]);
    z = base[2] + (uint32)displacement[2];
    camera = r_u32(0x80115D84u);
    if (native_output)
        native_output[2] = z;
    else
        w_u32(output_address + 8u, z);
    for (index = 0u; index < 4u; ++index)
        published[index] = native_output ? native_output[index] : r_u32(output_address + 4u * index);
    for (index = 0u; index < 4u; ++index)
        w_u32(camera + 0xD1Cu + 4u * index, published[index]);
    camera = r_u32(0x80115D84u);
    for (index = 0u; index < 4u; ++index)
        w_u32(camera + 0xD30u + 4u * index, orientation[index]);
    w_u8(r_u32(0x80115D84u) + 0xD40u, 0u);
    sub_80018994(r_u32(0x80115D84u), 1, 2, 1);
    return 1;
}

sint32 sub_8001E710(uint32 output_address)
{
    FUNCTION_MARKER(0x8001E710u, "SCUS_942.40");
    return sf_camera_offset_position_core(output_address, NULL);
}

sint32 sf_camera_offset_position_native(uint32 position[4])
{
    return sf_camera_offset_position_core(0u, position);
}

sint32 sub_800C087C(uint32 resource, sint16 index, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C087C, "SCUS_942.40");
    if (r_u32(0x801163C4))
        sub_800C0C74();
    uint32 records = r_u32(resource + 4);
    uint32 row = records + index * 24;
    if (volume != -2)
    {
        if (volume == -1)
            w_u8(row + 9, r_u8(row + 12));
        else
            w_u8(row + 9, volume);
    }
    if (pan != -2)
    {
        if (pan == -1)
            w_u16(row + 10, r_u16(row + 14));
        else
            w_u16(row + 10, pan);
    }
    sub_800C5D68();
    uint8 current_volume = r_u8(row + 9);
    sint16 current_pan = r_s16(row + 10);
    sub_800C5D58(current_volume, current_pan);
    w_u32(0x801163C4, records);
    w_u32(0x801163C8, resource);
    w_u16(0x801163CC, index);
    w_u32(0x801163D0, 0);
    w_u32(0x801163D4, 0);
    current_volume = r_u8(row + 9);
    current_pan = r_s16(row + 10);
    if (sub_800BFC68(resource, index, current_volume, current_pan) == -1)
        w_u32(0x801163D0, 1);
    return 1;
}

sint32 sub_80059FCC(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    uint32 actor = (uint32)a1;
    uint32 health, state, flags, callback, result;
    sint32 hit_points;
    FUNCTION_MARKER(0x80059FCCu, "SCUS_942.40");
    health = r_u32(actor + 24u);
    state = r_u32(actor + 28u);
    hit_points = r_s16(health + 8u);
    flags = r_u32(state + 32u);
    if (hit_points > 0 && (flags & 8u))
        return 8;
    if (r_u8(0x80115FF0u))
        return 5;
    if (r_s16(0x80130C88u) == 5 && r_u8(state + 82u) == 4u)
        a2 = 2;
    sub_80059F4C(actor);
    result = r_u8(state + 72u);
    if ((uint32)a2 == result)
        return (sint32)result;
    if (a4 && a2 == 2)
    {
        callback = r_u32(0x80115FE0u);
        if (callback)
            sf_actor_identity_callback_native(callback, r_s16(actor + 2u));
    }
    if ((uint32)a2 == r_u8(state + 72u))
        return 2;
    if (a2 != 2 && !(flags & 1u))
    {
        w_u8(state + 72u, 1u);
        return sub_80058FC0(a1);
    }
    w_u8(state + 72u, 2u);
    sub_80059108(a1);
    if (r_u8(0x80116988u) < 2u || (randPSX() & 3) != 0)
    {
        health = r_u32(actor + 28u);
        if (r_u8(health + 82u) < 3u)
            return 1;
    }
    if (r_u32(state + 32u) & 0x100u)
    {
        if (r_u8(state + 82u) == 9u)
            return 9;
        return sub_80056740(a1, 4);
    }
    return sub_80056740(a1, 3);
}

sint32 sub_800DB730(sint32 object_argument, sint32 parent_argument)
{
    uint32 object = object_argument, parent = parent_argument;
    uint32 local, parent_local, child;
    sint32 result;
    MATRIX matrix;
    FUNCTION_MARKER(0x800DB730, "SCUS_942.40");
    if (!object && !parent)
        return 24;
    if (parent && !r_u32(parent + 32))
    {
        result = sub_800DB648(parent, 0);
        if (result)
            return result;
    }
    if (!object)
        return 0;
    local = r_u32(object + 32);
    if (!local)
        return sub_800DB648(object, parent);
    if (r_u32(local + 32))
        sub_800DB8D4(object);
    local = r_u32(object + 32);
    w_u32(local + 32, parent);
    if (parent)
    {
        parent_local = r_u32(parent + 32);
        local = r_u32(object + 32);
        child = r_u32(parent_local + 40);
        w_u32(local + 36, child);
        parent_local = r_u32(parent + 32);
        w_u32(parent_local + 40, object);
    }
    local = r_u32(object + 32);
    if (r_u8(local + 44))
        return 0;
    matrix.m[0][0] = r_u16(object);
    matrix.m[0][1] = (uint16)(0 - r_u16(object + 2));
    matrix.m[0][2] = r_u16(object + 4);
    matrix.m[1][0] = (uint16)(0 - r_u16(object + 6));
    matrix.m[1][1] = r_u16(object + 8);
    matrix.m[1][2] = (uint16)(0 - r_u16(object + 10));
    matrix.m[2][0] = r_u16(object + 12);
    matrix.m[2][1] = (uint16)(0 - r_u16(object + 14));
    matrix.m[2][2] = r_u16(object + 16);
    /* authorized initialization of the unproduced matrix halfword */
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    matrix.t[0] = r_u32(object + 20);
    matrix.t[1] = 0 - r_u32(object + 24);
    matrix.t[2] = r_u32(object + 28);
    sf_model_matrix_set_native(object, 0, &matrix);
    return 0;
}

sint32 sub_8006C620(uint32 track, sint32 actor_address, sint32 queue)
{
    uint32 actor = (uint32)actor_address;
    sint32 result;
    FUNCTION_MARKER(0x8006C620u, "SCUS_942.40");
    if ((uint8)sub_800826C0() == 0)
    {
        result = sub_800C60B4();
        if (result == 0)
        {
            if (queue == 0)
                return -2;
            w_u32(0x80128DA0u, 0xFFFFFFFEu);
            w_u16(0x80128DA8u, (uint16)track);
            w_u16(0x80128DA4u, 0xFFFFu);
            w_u16(0x80128DA6u, 0xFFFFu);
            if (actor != 0u)
                w_u16(0x80128DA6u, r_u16(actor + 2u));
            return sub_800C8A9C(0x8006C440u, 5, 0xE0C00000u);
        }
        if (queue == 0)
            return result;
    }
    {
        sint16 volume;
        sint16 angle;
        sint32 mode = 1;
        sint32 bank;
        uint16 identity = 0xFFFFu;
        sf_sound_spatial_native(4, 0xFFFFFFFFu, actor, 0u, &volume, &angle);
        if (actor != 0u)
        {
            sint32 actor_identity = r_s16(actor + 2u);
            sint32 player_identity = r_s32(0x80116AB0u);
            mode = actor_identity == player_identity;
        }
        bank = r_s32(0x801167F8u);
        if (sub_800C04A4(bank, (sint16)track, volume, angle, 1, 1, mode) == 0)
            return -1;
        w_u32(0x80128DA0u, 0xFFFFFFFFu);
        w_u16(0x80128DA8u, (uint16)track);
        w_u16(0x80128DA4u, 0xFFFFu);
        if (actor != 0u)
            identity = r_u16(actor + 2u);
        w_u16(0x80128DA6u, identity);
        if (r_s32(0x80128DACu) == -4)
        {
            uint16 event;
            uint16 saved_identity;
            w_u32(0x80128DACu, 0xFFFFFFFFu);
            event = r_u16(0x80128DB0u);
            saved_identity = r_u16(0x80128DB2u);
            w_u16(0x80128DB4u, 0xFFFFu);
            w_u16(0x80128DB0u, 0xFFFFu);
            w_u16(0x80128DB2u, 0xFFFFu);
            w_u16(0x80128DA4u, event);
            w_u16(0x80128DA6u, saved_identity);
        }
    }
    return sub_800C8A9C(0x8006C440u, 5, 0xE0C00000u);
}

sint32 sub_8002BDC0(sint32 index)
{
    FUNCTION_MARKER(0x8002BDC0u, "SCUS_942.40");
    sint32 profile_count = r_s32(0x801169B0u);
    uint32 profile = 0u;
    uint32 object;
    if (index < profile_count && index >= 0)
        profile = r_u32(0x80116994u) + 60u * (uint32)index;
    object = r_u32(r_u32(r_u32(profile) + 16u) + 32u);
    if (sub_800C6A94(object))
    {
        sint32 count = r_s32(0x80116A5Cu);
        if (count > 0)
        {
            sint32 actor_index = 0;
            uint32 offset = 0u;
            do
            {
                uint32 row = r_u32(0x80115CCCu) + offset;
                uint32 actor = r_u32(row + 52u);
                if (actor && r_u8(actor + 34u) == 4u && !(r_u8(actor) & 2u))
                {
                    sint32 type = 666;
                    sint32 identity;
                    uint32 objects;
                    sint32 linked;
                    if (actor_index != 666)
                    {
                        uint32 definition = r_u32(row);
                        uint32 types = r_u32(0x80116B98u);
                        type = r_s16(types + 20u * definition);
                    }
                    identity = r_s16(actor + 2u);
                    objects = r_u32(0x80115CCCu);
                    linked = (sint16)r_u32(objects + 76u * (uint32)identity + 48u);
                    if (type == 20 || type == 40 || type == 109 || type == 52)
                        sub_800C67CC(object, linked, object, 0);
                    else
                        sub_800C6AC0(object, linked, 0u, object);
                }
                count = r_s32(0x80116A5Cu);
                ++actor_index;
                offset += 76u;
            } while (actor_index < count);
        }
    }
    return 9;
}

static uint32 sf_scene_add_25(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left + (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

void sub_800D3D50(uint32 record, uint32 rgbflags, uint32 index, uint32 polygon, uint32 primitive, uint32 mode, uint32 buffer_base, uint32 channel_mask, uint32 *vertex_buffer, sint16 coords[4])
{
    uint32 owner, accumulate, count, increment, color, rgb, red, green, blue;
    uint32 geometry_end, change, value;
    FUNCTION_MARKER(0x800D3D50, "SCUS_942.40");
    value = r_u32(rgbflags);
    w_u32(rgbflags, value | (0x40000000 >> (index & 31)));
    owner = r_u32(record);
    accumulate = r_u32(owner + 40);
    count = r_u32(owner + 24);
    if (accumulate)
    {
        w_u32(owner + 24, sf_scene_add_25(count, 1, 0x800D3D84));
        rgb = r_u32(rgbflags + 4);
        value = r_u32(owner + 28);
        w_u32(owner + 28, sf_scene_add_25(value, rgb & 0xFF, 0x800D3D98));
        value = r_u32(owner + 32);
        w_u32(owner + 32, sf_scene_add_25(value, (rgb >> 8) & 0xFF, 0x800D3DAC));
        value = r_u32(owner + 36);
        w_u32(owner + 36, sf_scene_add_25(value, (rgb >> 16) & 0xFF, 0x800D3DC0));
    }
    increment = r_u32(owner + 12);
    if (!increment)
        return;
    color = sub_800D3CB4(r_u32(rgbflags + 4), increment, channel_mask);
    w_u32(rgbflags + 4, color);
    if ((sint32)increment < 0)
    {
        if (mode == 0x80000000)
            xport_mips_overflow_exception(0x800D3E18);
        change = mode != 1;
        if (!change)
        {
            geometry_end = (uint32)(sint32)r_s16(polygon + 6) << 3;
            geometry_end = sf_scene_add_25(geometry_end, buffer_base, 0x800D3E34);
            *vertex_buffer = geometry_end & 0xFFFFFF;
            change = (primitive & 0xFFFFFF) < *vertex_buffer;
        }
        if (change)
        {
            rgb = r_u16(primitive + 6);
            red = (rgb >> 7) & 0xF8;
            if (red >= 7)
                red = 7;
            color = ((red + 4) >> 3) << 10;
            green = (rgb >> 2) & 0xF8;
            if (green >= 13)
                green = 13;
            color |= ((green + 4) >> 3) << 5;
            blue = (rgb << 3) & 0xF8;
            if (blue >= 18)
                blue = 18;
            w_u16(primitive + 6, color | ((blue + 4) >> 3) | 0x8000);
        }
    }
    coords[0] = r_s16(record + 4);
    coords[1] = r_s16(record + 6);
    coords[2] = r_s16(record + 8);
    coords[3] = r_s16(record + 10);
}

sint32 sub_800D5824(uint32 fourth_sxy, uint32 triangle)
{
    sint32 coordinates[4], minimum, maximum, result;
    uint32 index, count;
    FUNCTION_MARKER(0x800D5824, "SCUS_942.40");
    coordinates[0] = (sint32)sf_gte_read_data(12) >> 16;
    coordinates[1] = (sint32)sf_gte_read_data(13) >> 16;
    coordinates[2] = (sint32)sf_gte_read_data(14) >> 16;
    coordinates[3] = (sint32)fourth_sxy >> 16;
    count = triangle ? 3 : 4;
    minimum = maximum = coordinates[0];
    for (index = 1; index < count; ++index)
    {
        if (coordinates[index] >= maximum)
            maximum = coordinates[index];
        if (minimum >= coordinates[index])
            minimum = coordinates[index];
    }
    if (minimum > 120 || maximum < -120)
        return 0;
    result = maximum - minimum >= 351;
    coordinates[0] = (sint16)sf_gte_read_data(12);
    coordinates[1] = (sint16)sf_gte_read_data(13);
    coordinates[2] = (sint16)sf_gte_read_data(14);
    coordinates[3] = (sint16)fourth_sxy;
    minimum = maximum = coordinates[0];
    for (index = 1; index < count; ++index)
    {
        if (coordinates[index] >= maximum)
            maximum = coordinates[index];
        if (minimum >= coordinates[index])
            minimum = coordinates[index];
    }
    if (minimum > 192 || maximum < -192)
        return 0;
    if (maximum - minimum >= 501)
        return 1;
    return result;
}

static uint32 sf_actor_model_create_core_native(uint32 a1, sint32 a2, uint32 a4, sint32 a10)
{
    uint32 object, auxiliary, model, first, second, third;
    object = sub_800DE414(44);
    auxiliary = sub_800DE414(20);
    model = sub_800D8B9C(a1, object, 0x00400000u);
    if ((uint8)a4 == 0u)
        w_u32(model + 40u, r_u32(model + 40u) | 0x02000000u);
    first = r_u32(0x8010E1CCu);
    second = r_u32(0x8010E1D0u);
    third = r_u32(0x8010E1D4u);
    w_u32(model, first);
    w_u32(model + 4u, second);
    w_u32(model + 8u, third);
    w_u32(model + 12u, r_u32(0x8010E1D8u));
    first = r_u32(0x8010E1DCu);
    second = r_u32(0x8010E1E0u);
    third = r_u32(0x8010E1E4u);
    w_u32(model + 16u, first);
    w_u32(model + 20u, second);
    w_u32(model + 24u, third);
    w_u32(model + 28u, r_u32(0x8010E1E8u));
    sub_800DB5EC((sint32)(object + 12u), 0);
    w_u8(object + 9u, 128u);
    w_u32(object, 0u);
    w_u32(object + 4u, 0u);
    w_u8(object + 8u, 0u);
    w_u8(object + 10u, 0u);
    w_u8(object + 11u, 0u);
    w_u32(object + 16u, model);
    w_u16(object + 20u, 0u);
    w_u16(object + 22u, 0u);
    w_u32(object + 40u, 0u);
    w_u16(auxiliary + 8u, 500u);
    w_u16(auxiliary + 6u, 500u);
    w_u16(auxiliary + 4u, 500u);
    w_u16(auxiliary + 16u, 0u);
    w_u16(auxiliary + 14u, 0u);
    w_u16(auxiliary + 12u, 0u);
    w_u32(auxiliary, 0u);
    w_u32(object + 28u, auxiliary);
    sub_800CBF44(object, a1, a2, a10);
    return object;
}

sint32 sub_800D9110(uint32 a1, sint32 a2, sint32 a3, uint32 a4, uint32 a9, sint32 a10)
{
    uint32 object;
    FUNCTION_MARKER(0x800D9110u, "SCUS_942.40");
    object = sf_actor_model_create_core_native(a1, a2, a4, a10);
    w_u32(a9, object);
    return 0;
}

sint32 sf_actor_model_create_native(uint32 records, sint32 request, uint32 mode, uint32 *output, sint32 trailing)
{
    uint32 object = sf_actor_model_create_core_native(records, request, mode, trailing);
    *output = object;
    return 0;
}

uint32 sub_800297A8(uint32 actor)
{
    FUNCTION_MARKER(0x800297A8u, "SCUS_942.40");
    uint32 controller = r_u32(actor + 16u);
    uint32 slots = r_u32(controller + 12u) + 8u;
    uint32 index;
    for (index = 0u; index < 3u; ++index)
    {
        uint32 slot = slots + (index << 2);
        if (r_u32(slot + 16u) == 2u)
        {
            uint32 state = slots + 40u + 2u * index;
            uint32 data_index = r_u32(slot + 28u);
            sint32 parameter;
            uint32 animation;
            uint32 table;
            uint32 actions;
            uint32 data;
            uint32 action;
            controller = r_u32(actor + 16u);
            parameter = r_s32(slot + 48u);
            animation = r_u32(slot + 4u);
            table = r_u32(controller + 16u);
            actions = r_u32(controller + 20u);
            w_u32(slots, index);
            data = table + 44u * data_index;
            action = actions + (animation << 5);
            sub_800284C8(actor, data, state, parameter);
            if (r_u8(action + 20u))
            {
                uint32 callback = r_u32(data + 28u);
                if (callback)
                {
                    sint16 identity = r_s16(actor + 2u);
                    sf_actor_pair_callback_native(callback, identity, data_index);
                }
            }
            if (r_u8(action + 21u))
            {
                uint32 effect = r_u32(data + 32u);
                if (effect)
                {
                    sint32 identity = r_s16(actor + 2u);
                    sub_80015364(effect & 255u, 5u, identity, identity, 0, 0, 0, 0);
                }
            }
            w_u32(slot + 16u, 0u);
            w_u32(slot + 4u, 255u);
            w_u32(slot + 28u, 0u);
            w_u8(state, 0u);
            w_u8(state + 1u, 0u);
            w_u32(slot + 48u, 0u);
        }
    }
    return 0u;
}

static sint32 sf_file_open_core_native(uint32 filename, const char *native_filename, uint32 output_slot, uint32 *native_output)
{
    CdlFILE file;
    uint32 descriptor, position, sector;
    sint32 result, found = 0, attempt;
    if ((!filename && !native_filename) || (!output_slot && !native_output))
        return 1;
    if (r_u8(0x80116604) == 1)
    {
        result = sub_800DF6EC(0);
        if (result)
            return result;
    }
    descriptor = sub_800DED2C();
    if (native_output)
        *native_output = descriptor;
    else
        w_u32(output_slot, descriptor);
    if (!descriptor)
        return 3;
    file.pos.track = 0;
    for (attempt = 0; attempt < 5; ++attempt)
    {
        found = native_filename ? sf_find_data_file_text_native(native_filename, &file) : sf_find_data_file_native(filename, &file);
        if (found)
            break;
    }
    if (!found || !file.size)
    {
        uint32 error = found ? 4 : 5;
        w_u32((native_output ? *native_output : r_u32(output_slot)) + 4, 0xCACACACA);
        if (native_output)
            *native_output = 0;
        else
            w_u32(output_slot, 0);
        sub_800DF43C(error);
        return (sint32)error;
    }
    sector = (uint32)CdPosToInt(&file.pos);
    position = file.pos.minute | ((uint32)file.pos.second << 8) | ((uint32)file.pos.sector << 16) | ((uint32)file.pos.track << 24);
    w_u32((native_output ? *native_output : r_u32(output_slot)), position);
    w_u32((native_output ? *native_output : r_u32(output_slot)) + 4, file.size);
    w_u32((native_output ? *native_output : r_u32(output_slot)) + 8, sector + ((file.size + 2047) >> 11) - 1);
    w_u32((native_output ? *native_output : r_u32(output_slot)) + 12, position);
    w_u32((native_output ? *native_output : r_u32(output_slot)) + 16, file.size);
    return sub_800DEDB4((native_output ? *native_output : r_u32(output_slot)));
}

sint32 sub_800DEEF4(uint32 filename, uint32 output_slot)
{
    FUNCTION_MARKER(0x800DEEF4, "SCUS_942.40");
    return sf_file_open_core_native(filename, NULL, output_slot, NULL);
}

sint32 sf_file_open_text_native(const char *filename, uint32 output_slot)
{
    return sf_file_open_core_native(0, filename, output_slot, NULL);
}

sint32 sf_file_open_text_output_native(const char *filename, uint32 *output)
{
    return sf_file_open_core_native(0, filename, 0, output);
}

sint32 sf_file_open_native(uint32 filename, uint32 *output)
{
    return sf_file_open_core_native(filename, NULL, 0, output);
}

sint32 sub_80066D74(sint32 identity)
{
    uint32 table, row, actor, state, type_index, flags;
    sint32 level, type, voice;
    FUNCTION_MARKER(0x80066D74, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    row = table + 76 * (uint32)identity;
    level = r_s16(0x80130C88);
    actor = r_u32(row + 52);
    if (level == 14)
        return sub_80059FCC(actor, 2, 0, 1);
    state = r_u32(actor + 28);
    flags = r_u32(state + 32);
    if (!(flags & 1))
        return sub_80059FCC(actor, 2, 0, 1);
    type = 666;
    if (identity != 666)
    {
        type_index = r_u32(row);
        type = r_s16(r_u32(0x80116B98) + 20 * type_index);
    }
    if (type != 53)
    {
        if (type != 76 && type != 92)
            w_u8(0x801167C4, 1);
        return sub_80059FCC(actor, 2, 0, 1);
    }
    if (r_s16(r_u32(actor + 24) + 8) <= 0)
        w_u8(0x80116976, 1);
    else if (!(sub_8006C180() & 0xFF))
    {
        state = r_u32(actor + 28);
        if (r_u8(state + 82) != 5)
        {
            voice = (randPSX() & 1) ? 346 : 342;
            voice += r_u16(actor + 2) & 3;
            sub_8006C620(voice, actor, 0);
            flags = randPSX() & 0x3F;
            state = r_u32(actor + 28);
            w_u8(state + 80, flags - 128);
        }
    }
    return sub_80059FCC(actor, 2, 0, 1);
}

sint32 sub_8003D99C(sint32 index, uint32 enabled)
{
    uint32 offset = 48u * (uint32)index;
    uint32 table = 0x80011B7Cu + 4u * (uint32)index;
    uint32 first, second, x, packed;
    sint32 start_x, end_x, width, y, result;
    FUNCTION_MARKER(0x8003D99Cu, "SCUS_942.40");
    enabled &= 0xFFu;
    if (enabled == 0u)
    {
        first = r_u32(0x8011B884u + offset);
        second = r_u32(0x8011B888u + offset);
        if (first == second)
        {
            w_u32(0x8011B8A0u + offset, 0x04000400u);
            w_u32(0x8011B89Cu + offset, 0x04000400u);
            w_u32(0x8011B888u + offset, 0x04000400u);
            w_u32(0x8011B884u + offset, 0x04000400u);
            return 1;
        }
    }
    end_x = r_s16(0x8011B888u + offset);
    start_x = r_s16(0x8011B884u + offset);
    width = end_x - start_x;
    second = r_u32(0x8011B888u + offset);
    first = r_u32(0x8011B884u + offset);
    result = 0;
    if (enabled != 0u)
    {
        if (first == second)
        {
            start_x = r_s16(table);
            y = r_s16(table + 2u);
            x = (uint32)(start_x - 3) & 0xFFFFu;
            packed = x | ((uint32)y << 16);
            w_u32(0x8011B89Cu + offset, packed);
            packed = x | ((uint32)(y + 4) << 16);
            w_u32(0x8011B8A0u + offset, packed);
            packed = x | ((uint32)(y + 5) << 16);
            w_u32(0x8011B884u + offset, packed);
        }
        width += 8;
        if (width >= 53)
        {
            width = 53;
            result = 1;
        }
    }
    else
    {
        width -= 8;
        if (width < 0)
            width = 0;
    }
    start_x = r_s16(table);
    x = (uint32)(start_x + width - 3) & 0xFFFFu;
    y = r_s16(table + 2u);
    packed = x | ((uint32)(y + 5) << 16);
    w_u32(0x8011B888u + offset, packed);
    return result;
}

sint32 sub_8001A7AC(uint32 state)
{
    uint32 position, target, coefficient, product_bits, velocity, result, step;
    sint32 acceleration, candidate, product, limit, negative_limit, rounded;
    FUNCTION_MARKER(0x8001A7ACu, "SCUS_942.40");
    position = r_u32(state);
    target = r_u32(state + 12u);
    if (position == target)
    {
        if (r_u32(state + 4u) == 0u && r_u32(state + 8u) == 0u)
            return 0;
        target = r_u32(state + 12u);
        position = r_u32(state);
    }
    coefficient = r_u32(state + 32u);
    product_bits = (target - position) * coefficient;
    product = (sint32)product_bits;
    velocity = r_u32(state + 4u);
    limit = r_s32(state + 28u);
    acceleration = (sint32)(product_bits - velocity);
    if (limit >= 0)
    {
        if (acceleration > limit)
            acceleration = limit;
        else
        {
            negative_limit = (sint32)(0u - (uint32)limit);
            if (acceleration < negative_limit)
                acceleration = negative_limit;
        }
    }
    velocity = r_u32(state + 4u);
    candidate = (sint32)(velocity + (uint32)acceleration);
    if ((candidate > 0 && product <= 0) || (candidate < 0 && product >= 0))
        candidate = 0;
    else if ((candidate > 0 && candidate >= product) || (candidate < 0 && product >= candidate))
        candidate = product;
    limit = r_s32(state + 24u);
    if (limit >= 0)
    {
        if (candidate > limit)
            candidate = limit;
        else
        {
            negative_limit = (sint32)(0u - (uint32)limit);
            if (candidate < negative_limit)
                candidate = negative_limit;
        }
    }
    velocity = r_u32(state + 4u);
    w_u32(state + 8u, (uint32)candidate - velocity);
    w_u32(state + 4u, (uint32)candidate);
    if (candidate < 0)
        rounded = (sint32)((uint32)candidate - 4095u);
    else
        rounded = (sint32)((uint32)candidate + 4095u);
    if (rounded < 0)
        step = 0u - (uint32)((sint32)(0u - (uint32)rounded) >> 12);
    else
        step = (uint32)(rounded >> 12);
    result = r_u32(state) + step;
    w_u32(state, result);
    return (sint32)result;
}

static sint32 sf_terrain_page_relocate_values(uint32 terrain)
{
    uint32 descriptor, table, geometry, index, divisor, offset, page;
    descriptor = r_u32(0x80116994u) + 60u * terrain;
    table = r_u32(descriptor + 4u);
    geometry = r_u32(descriptor);
    for (index = 0u; index < 4u; ++index)
        w_u32(table + 140u + 4u * index, r_u32(descriptor + 4u + 4u * index));
    for (index = 0u; index < 33u; ++index)
    {
        divisor = r_u32(0x8011696Cu);
        offset = r_u32(table + 4u + 4u * index);
        divisor <<= 11;
        if (divisor == 0u)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "Original BREAK7 terrain division at sub_80080758\n"));
            abort();
        }
        page = offset / divisor;
        if (offset != 0xFFFFFFFFu && offset != 0u)
        {
            if ((sint32)page >= 4)
                sub_800DDC34(1, 0, 0x80012350u, 486);
            divisor = r_u32(0x8011696Cu) << 11;
            if (divisor == 0u)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "Original BREAK7 terrain remainder at sub_80080758\n"));
                abort();
            }
            offset = r_u32(table + 140u + 4u * page) + offset % divisor;
            w_u32(table + 4u + 4u * index, offset);
        }
    }
    sub_80080494(terrain);
    sub_80082FD8((sint32)geometry);
    sub_800D2850((sint32)table, r_u32(geometry + 16u));
    sub_80076990(r_u32(geometry + 16u));
    sub_8002BDC0((sint32)terrain);
    return sub_80080674(terrain);
}

sint32 sub_80080758(uint32 object)
{
    FUNCTION_MARKER(0x80080758u, "SCUS_942.40");
    return sf_terrain_page_relocate_values(r_u32(object + 24u));
}

sint32 sf_terrain_page_relocate_native(sint32 terrain)
{
    return sf_terrain_page_relocate_values((uint32)terrain);
}

sint32 sub_80032A1C(sint16 identity, sint32 mode)
{
    uint32 actor, control, special, result;
    sint32 target;
    FUNCTION_MARKER(0x80032A1Cu, "SCUS_942.40");
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    if (mode == 2)
    {
        if (r_u8(0x80115EADu))
        {
            w_u8(0x80116B7Cu, 1);
            result = sub_8003320C(actor, 1);
            w_u8(0x80115EADu, 0);
            return (sint32)result;
        }
        special = r_u8(0x80116B7Cu);
        result = sub_8003320C(actor, 0);
        if (!special)
            return (sint32)result;
        if (sub_80086104(r_u16(0x80115EAAu)))
        {
            target = r_s16(r_u32(actor + 20u));
            if (target < 0)
                return (sint32)sub_80086540(r_u16(0x80115EAAu), 40);
            return (sint32)sub_80086018(r_u16(0x80115EAAu));
        }
        target = r_s16(r_u32(actor + 20u));
        if (target >= 0)
            return target;
        result = (uint32)sub_80085D04(r_u32(0x80116314u), 0);
        w_u16(0x80115EAAu, (uint16)result);
        return (sint32)result;
    }
    if (mode != 3)
        return 3;
    special = r_u8(0x80116B7Cu);
    w_u8(0x80115EACu, 0);
    if (special)
    {
        w_u8(0x80115EADu, 1);
        return 1;
    }
    if (r_u32(0x80115E80u))
        sub_80028F3C(identity, 13);
    control = r_u32(actor + 20u);
    w_u8(0x80116B7Cu, 1);
    w_u16(control, 0xFFFF);
    return -1;
}

sint32 sub_80033090(sint16 identity, sint32 event)
{
    sint32 slot, available = -1, stored;
    uint32 row, elapsed, now;
    FUNCTION_MARKER(0x80033090u, "SCUS_942.40");
    for (slot = 0; slot < 8; ++slot)
    {
        row = 0x8012C860u + 8u * (uint32)slot;
        stored = r_s16(row);
        if (stored == identity)
        {
            if (event == 43)
                w_u32(row + 4u, r_u32(0x80116A88u));
            else if (event == 44)
                w_u16(row, 0xFFFF);
            else if (event == 45)
            {
                now = r_u32(0x80116A88u);
                elapsed = now - r_u32(row + 4u);
                if (elapsed >= 61u && ((uint32)stored != r_u32(0x80116AB0u) || !r_u32(0x8012F9B8u)))
                    sub_80028F3C(stored, 44);
            }
            return -1;
        }
        if (stored == -1)
            available = slot;
    }
    if (available != -1 && event == 43)
    {
        now = r_u32(0x80116A88u);
        row = 0x8012C860u + 8u * (uint32)available;
        w_u16(row, (uint16)identity);
        w_u32(row + 4u, now);
    }
    if (event == 45 && (uint32)identity != r_u32(0x80116AB0u))
        return sub_80028F3C(identity, 44);
    return (sint32)((uint32)identity << 16);
}

sint32 sub_800D59CC(uint32 descriptor, uint32 ordering_table)
{
    uint32 polygon, mode, packet, packed, corners[4], midpoint[4], center, value, twice;
    uint32 output[4];
    FUNCTION_MARKER(0x800D59CC, "SCUS_942.40");
    polygon = r_u32(descriptor);
    packed = r_u32(descriptor + 4);
    packet = r_u32(0x8012C8A0);
    mode = packed & 0xFFFF;
    value = packed >> 16;
    w_u32(0x1F800010, value);
    w_u32(0x1F800014, value);
    w_u32(0x1F800018, value);
    w_u32(0x1F80001C, value);
    packed = r_u32(descriptor + 8);
    if (packed)
    {
        corners[0] = packed & 0xFFFF;
        corners[1] = packed >> 16;
        corners[2] = r_s16(descriptor + 12);
        corners[3] = r_s16(descriptor + 14);
        midpoint[0] = sf_polygon_checked_add(corners[0], corners[1], 0x800D5A34) >> 1;
        midpoint[1] = sf_polygon_checked_add(corners[0], corners[2], 0x800D5A3C) >> 1;
        midpoint[2] = sf_polygon_checked_add(corners[1], corners[3], 0x800D5A44) >> 1;
        midpoint[3] = sf_polygon_checked_add(corners[2], corners[3], 0x800D5A4C) >> 1;
        center = sf_polygon_checked_add(midpoint[0], midpoint[1], 0x800D5A54);
        center = sf_polygon_checked_add(center, midpoint[2], 0x800D5A58);
        center = sf_polygon_checked_add(center, midpoint[3], 0x800D5A5C) >> 2;
        value = sf_polygon_checked_add(corners[0], midpoint[0], 0x800D5A64);
        value = sf_polygon_checked_add(value, corners[2], 0x800D5A68);
        value = sf_polygon_checked_add(value, center, 0x800D5A6C);
        twice = sf_polygon_checked_add(value, value, 0x800D5A70);
        output[0] = sf_polygon_checked_add(value, twice, 0x800D5A74) >> 4;
        value = sf_polygon_checked_add(midpoint[0], corners[1], 0x800D5A7C);
        value = sf_polygon_checked_add(value, midpoint[2], 0x800D5A80);
        value = sf_polygon_checked_add(value, center, 0x800D5A84);
        twice = sf_polygon_checked_add(value, value, 0x800D5A88);
        output[1] = sf_polygon_checked_add(value, twice, 0x800D5A8C) >> 4;
        value = sf_polygon_checked_add(corners[2], midpoint[3], 0x800D5A94);
        value = sf_polygon_checked_add(value, midpoint[1], 0x800D5A98);
        value = sf_polygon_checked_add(value, center, 0x800D5A9C);
        twice = sf_polygon_checked_add(value, value, 0x800D5AA0);
        output[2] = sf_polygon_checked_add(value, twice, 0x800D5AA4) >> 4;
        value = sf_polygon_checked_add(midpoint[3], corners[3], 0x800D5AAC);
        value = sf_polygon_checked_add(value, midpoint[2], 0x800D5AB0);
        value = sf_polygon_checked_add(value, center, 0x800D5AB4);
        twice = sf_polygon_checked_add(value, value, 0x800D5AB8);
        output[3] = sf_polygon_checked_add(value, twice, 0x800D5ABC) >> 4;
        w_u32(0x1F800010, output[0]);
        w_u32(0x1F800014, output[1]);
        w_u32(0x1F800018, output[2]);
        w_u32(0x1F80001C, output[3]);
    }
    if ((r_s8(polygon + 7) & 8) && mode == 0x2002)
        sub_800D7110(polygon, &packet, ordering_table, mode);
    else
        sub_800D5B50(polygon, &packet, ordering_table, mode);
    w_u32(0x8012C8A0, packet);
    return 1;
}

static sint32 sf_quad_build_values(uint32 packet, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour, uint32 texture, const SF_QUAD_TEXTURE *native_texture, uint32 blend)
{
    w_u32(packet + 4, 0);
    w_u32(packet + 8, 0x09000000);
    w_u32(packet + 16, xy0);
    w_u32(packet + 24, xy1);
    w_u32(packet + 32, xy2);
    w_u32(packet + 12, colour | 0x2C000000);
    w_u32(packet + 40, xy3);
    uint32 mode = (native_texture ? native_texture->flags : r_u32(texture + 12)) & 3;
    uint32 shift = mode == 0 ? 2 : (mode == 1 ? 1 : 0);
    sint16 texture_x = native_texture ? native_texture->x : r_s16(texture + 16);
    sint16 texture_y = native_texture ? native_texture->y : r_s16(texture + 18);
    uint16 page = sub_800E7F14(mode, blend, texture_x, texture_y);
    uint32 cell = page < 16 ? page : page - 16;
    uint32 u = ((uint32)(native_texture ? native_texture->x : r_s16(texture + 16)) - (cell << 6)) << shift;
    sint32 v = native_texture ? native_texture->y : r_s16(texture + 18);
    if (v >= 256)
        v -= 256;
    uint32 width = native_texture ? native_texture->width : r_u16(texture + 20);
    sint32 height = native_texture ? native_texture->height : r_u16(texture + 22);
    w_u8(packet + 20, u);
    w_u8(packet + 21, v);
    uint32 clut_y = native_texture ? native_texture->clut_y : r_u16(texture + 30);
    uint32 clut_x = native_texture ? native_texture->clut_x : r_u16(texture + 28);
    w_u8(packet + 29, v);
    w_u16(packet + 30, page);
    w_u8(packet + 36, u);
    clut_x = (clut_x >> 4) & 63;
    uint32 last_u = u + (width << shift) - 1;
    sint32 last_v = v + height - 1;
    w_u16(packet + 22, (clut_y << 6) | clut_x);
    w_u8(packet + 28, last_u);
    w_u8(packet + 37, last_v);
    w_u8(packet + 44, last_u);
    w_u8(packet + 45, last_v);
    return clut_x;
}

sint32 sub_800C7D8C(uint32 packet, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour, uint32 texture, uint32 blend)
{
    FUNCTION_MARKER(0x800C7D8C, "SCUS_942.40");
    return sf_quad_build_values(packet, xy0, xy1, xy2, xy3, colour, texture, NULL, blend);
}

void sf_quad_build_native(uint32 primitive, uint32 xy0, uint32 xy1, uint32 xy3, uint32 xy2, uint32 colour, const SF_QUAD_TEXTURE *texture, sint32 blend)
{
    sf_quad_build_values(primitive, xy0, xy1, xy3, xy2, colour, 0, texture, (uint32)blend);
}

static sint32 sf_projected_triangle_values(uint32 output, uint32 source, uint32 index1, uint32 index2, uint32 index3, const uint8 *native_geometry, uint32 *native_output, uint32 native_matrix, uint8 explicit_matrix, const uint32 *native_ray)
{
    uint32 xy0, xy1, xy2, swap, vertices[3], i, context, transform;
    if (r_s32(0x1F80000Cu) <= 0)
    {
        xy0 = sf_gte_read_data(12u);
        xy2 = sf_gte_read_data(14u);
        sf_gte_write_data(14u, xy0);
        sf_gte_write_data(12u, xy2);
        swap = index1;
        index1 = index3;
        index3 = swap;
    }
    sf_gte_execute(0x1400006u);
    if ((sint32)sf_gte_read_data(24u) <= 0)
        return 0;
    xy0 = sf_gte_read_data(12u);
    xy1 = sf_gte_read_data(13u);
    xy2 = sf_gte_read_data(14u);
    if (!((xy0 ^ xy1) & 0x80000000u) && !((xy0 ^ xy2) & 0x80000000u))
        return 0;
    if (!((xy0 ^ xy1) & 0x8000u) && !((xy0 ^ xy2) & 0x8000u))
        return 0;
    vertices[0] = index1;
    vertices[1] = index2;
    vertices[2] = index3;
    for (i = 0; i < 3u; ++i)
    {
        static const uint32 sites[3] = {0x8007718Cu, 0x800771A4u, 0x800771BCu};
        uint32 shifted = vertices[i] << 3;
        uint32 address = source + shifted;
        uint32 first;
        uint32 second;
        if (~(source ^ shifted) & (source ^ address) & 0x80000000u)
            sf_native_arithmetic_exception(0x800770F8u, sites[i]);
        if (native_geometry)
            memcpy((uint8 *)native_output + 48u + i * 8u, native_geometry + 4u + shifted, 6u);
        else
        {
            first = r_u32(address + 4u);
            second = r_u32(address + 8u);
            w_u32(output + 48u + i * 8u, first);
            w_u32(output + 52u + i * 8u, second);
        }
    }
    if (native_output)
    {
        transform = explicit_matrix ? native_matrix : native_output[18];
        if (explicit_matrix || transform)
        {
            if (!explicit_matrix)
                transform = r_u32(transform + 12u);
            if (transform != 0x8010E1ECu)
                sf_triangle_transform_native((uint8 *)native_output + 48u, transform);
        }
        transform = r_u32(0x80077274u);
        return sf_triangle_contact_native(transform, (uint8 *)native_output + 48u, native_output + 8u, native_output + 4u) == 0;
    }
    w_u32(0x80128E34u, output + 48u);
    w_u32(0x80128E38u, output + 56u);
    w_u32(0x80128E3Cu, output + 64u);
    context = r_u32(0x80077270u);
    transform = r_u32(context + 72u);
    if (transform)
    {
        transform = r_u32(transform + 12u);
        if (transform != 0x8010E1ECu)
            sub_80078BD0(0x80128E20u, transform);
    }
    if (native_ray)
    {
        context = r_u32(0x80077270u);
        return sf_triangle_contact_ray_native(native_ray, 0x80128E20u, context + 32u, context + 16u) == 0;
    }
    transform = r_u32(0x80077274u);
    context = r_u32(0x80077270u);
    return sub_80078724(transform, (sint32)0x80128E20u, context + 32u, context + 16u) == 0;
}

sint32 sub_800770F8(uint32 output, uint32 source, uint32 index1, uint32 index2, uint32 index3)
{
    FUNCTION_MARKER(0x800770F8u, "SCUS_942.40");
    return sf_projected_triangle_values(output, source, index1, index2, index3, NULL, NULL, 0, 0, NULL);
}

sint32 sf_projected_triangle_native(const uint8 geometry[72], uint32 output[20], uint32 first, uint32 second, uint32 third, uint32 matrix, uint8 explicit_matrix)
{
    return sf_projected_triangle_values(0, 0, first, second, third, geometry, output, matrix, explicit_matrix, NULL);
}

sint32 sf_projected_triangle_ray_native(uint32 output, uint32 geometry, uint32 first, uint32 second, uint32 third, const uint32 ray[8])
{
    return sf_projected_triangle_values(output, geometry, first, second, third, NULL, NULL, 0, 0, ray);
}

static sint32 sf_impact_pairs_values(sint32 unused, uint32 position, sint32 direction, sint32 colour, const uint32 *native_position, const uint32 *native_direction)
{
    sint32 normalized[3];
    uint32 effect, value;
    if (native_position)
        sf_effect_origin_native(native_position);
    else
        sub_8004C354(position);
    normalized[0] = (native_direction ? (sint32)native_direction[0] : r_s32((uint32)direction));
    normalized[1] = (native_direction ? (sint32)native_direction[1] : r_s32((uint32)direction + 4u));
    normalized[2] = (native_direction ? (sint32)native_direction[2] : r_s32((uint32)direction + 8u));
    sf_vector_normalize_native(normalized);
    if (native_position)
        sf_effect_origin_native(native_position);
    else
        sub_8004C354(position);
    sub_8004C654(5, colour);
    w_u32(0x8011697Cu, 32u);
    sf_effect_inward_velocity_native(normalized, 0x7FFF, 0);
    effect = sub_8004C0E8(8, 0);
    if (!effect)
        return 0;
    w_u32(effect + 44u, 7u);
    w_u8(effect + 35u, 3u);
    w_u16(effect + 28u, 0u);
    w_u16(effect + 26u, 0u);
    w_u32(effect + 48u, 3u);
    sub_8004C7B0((sint32)effect, 8);
    sub_8004C5C8(0x555, 0, 255);
    sub_8004C654(10, colour);
    value = ((uint32)sub_800EC8F4() & 3u) << 16;
    sf_effect_inward_velocity_native(normalized, (sint32)(value | 0xFFFu), 0);
    value = ((uint32)sub_800EC8F4() & 3u) + 1u;
    effect = sub_8004C0E8((sint32)value, 0);
    if (!effect)
        return 0;
    w_u8(effect + 35u, 10u);
    w_u16(effect + 26u, 0xD6EAu);
    w_u16(effect + 28u, 0u);
    w_u32(effect + 44u, 9u);
    w_u32(effect + 48u, 0u);
    value = ((uint32)sub_800EC8F4() & 3u) + 1u;
    sub_8004C7B0((sint32)effect, (sint32)value);
    w_u8(effect + 36u, 3u);
    return (sint32)effect;
}

sint32 sub_80051530(sint32 unused, uint32 position, sint32 direction, sint32 colour)
{
    FUNCTION_MARKER(0x80051530u, "SCUS_942.40");
    return sf_impact_pairs_values(unused, position, direction, colour, NULL, NULL);
}

sint32 sf_impact_pairs_native(uint32 position, uint32 direction, sint32 colour, const uint32 *native_position, const uint32 *native_direction)
{
    return sf_impact_pairs_values(0, position, (sint32)direction, colour, native_position, native_direction);
}

uint32 sub_80035C04(uint32 state)
{
    uint32 records, group, table, index, record, entry, bit, flag_address;
    sint32 mode;
    FUNCTION_MARKER(0x80035C04u, "SCUS_942.40");
    records = r_u32(state + 96u);
    mode = sub_8001C950();
    switch (mode)
    {
        case 1:
        case 4:
            group = 2u;
            break;
        case 2:
            group = 3u;
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            group = 4u;
            break;
        default:
            group = r_u32(state + 24u) != 0u;
            break;
    }
    table = r_u32(state + 340u) + 32u * group;
    record = records;
    for (index = 0u; index < 4u; ++index, record += 28u)
    {
        entry = table + 8u * r_u32(record + 24u);
        bit = 5u + 8u * (record & 3u);
        flag_address = (record & ~3u) + 4u * (bit >> 5);
        if ((r_u32(flag_address) & (1u << (bit & 31u))) == 0u)
            w_u32(record, r_u32(entry));
        flag_address = record + 4u;
        bit = 5u + 8u * (flag_address & 3u);
        flag_address = (flag_address & ~3u) + 4u * (bit >> 5);
        if ((r_u32(flag_address) & (1u << (bit & 31u))) == 0u)
            w_u32(record + 4u, r_u32(entry + 4u));
    }
    return 0u;
}

sint32 sf_scalar_integrator_native(uint32 state[9])
{
    uint32 position, target, coefficient, product_bits, velocity, result, step;
    sint32 acceleration, candidate, product, limit, negative_limit, rounded;
    position = state[0];
    target = state[3];
    if (position == target)
    {
        if (state[1] == 0u && state[2] == 0u)
            return 0;
        target = state[3];
        position = state[0];
    }
    coefficient = state[8];
    product_bits = (target - position) * coefficient;
    product = (sint32)product_bits;
    velocity = state[1];
    limit = (sint32)state[7];
    acceleration = (sint32)(product_bits - velocity);
    if (limit >= 0)
    {
        if (acceleration > limit)
            acceleration = limit;
        else
        {
            negative_limit = (sint32)(0u - (uint32)limit);
            if (acceleration < negative_limit)
                acceleration = negative_limit;
        }
    }
    velocity = state[1];
    candidate = (sint32)(velocity + (uint32)acceleration);
    if ((candidate > 0 && product <= 0) || (candidate < 0 && product >= 0))
        candidate = 0;
    else if ((candidate > 0 && candidate >= product) || (candidate < 0 && product >= candidate))
        candidate = product;
    limit = (sint32)state[6];
    if (limit >= 0)
    {
        if (candidate > limit)
            candidate = limit;
        else
        {
            negative_limit = (sint32)(0u - (uint32)limit);
            if (candidate < negative_limit)
                candidate = negative_limit;
        }
    }
    velocity = state[1];
    state[2] = (uint32)candidate - velocity;
    state[1] = (uint32)candidate;
    if (candidate < 0)
        rounded = (sint32)((uint32)candidate - 4095u);
    else
        rounded = (sint32)((uint32)candidate + 4095u);
    if (rounded < 0)
        step = 0u - (uint32)((sint32)(0u - (uint32)rounded) >> 12);
    else
        step = (uint32)(rounded >> 12);
    result = state[0] + step;
    state[0] = result;
    return (sint32)result;
}
