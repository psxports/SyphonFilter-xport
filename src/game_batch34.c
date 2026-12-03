#include "game_draft.h"
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

void sf_draft_missing_gte_800D1910_1(sint32 input1, sint32 input2, sint32 input3);
/* TODO Resolve external dependency signatures */
uint32 sub_800E4184(void);

sint32 sub_800F1624(sint32 mode);

uint32 sub_800F6AC4(sint16 sequence, sint16 separation);
sint32 sub_800F9AA4(sint16 left, sint16 right);
sint32 sub_800F9BE4(sint32 enabled);

uint32 sub_80082DE0(void)
{
    FUNCTION_MARKER(0x80082DE0u, "SCUS_942.40");
    uint32 result = r_u8(0x801160A0);
    uint32 initial = r_u32(0x8011609C);
    if (!result)
    {
        result = 0xCACACACAu;
        if (initial != result)
        {
            result = 1u;
            if (initial)
            {
                do
                {
                    sub_8008294C(1u);
                    result = 1u;
                } while (r_u32(0x8011609C) == initial);
            }
            w_u8(0x801160A0, (uint8)result);
        }
    }
    return result;
}

static sint32 sf_vector_distance_core_native(uint32 first, uint32 second, const sint32 *native_first, const sint32 *native_second, uint32 output, sint32 *native_output)
{
    uint32 direction[3];
    uint32 left = native_first ? (uint32)native_first[0] : r_u32(first);
    uint32 right = native_second ? (uint32)native_second[0] : r_u32(second);
    direction[0] = left - right;
    left = native_first ? (uint32)native_first[1] : r_u32(first + 4u);
    right = native_second ? (uint32)native_second[1] : r_u32(second + 4u);
    direction[1] = left - right;
    left = native_first ? (uint32)native_first[2] : r_u32(first + 8u);
    right = native_second ? (uint32)native_second[2] : r_u32(second + 8u);
    direction[2] = left - right;
    sint32 length;
    sf_vector_length_native(direction, &length);
    if (native_output)
        *native_output = length;
    else
        w_u32(output, length);
    return 0;
}

sint32 sub_800E0220(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800E0220, "SCUS_942.40");
    return sf_vector_distance_core_native(first, second, NULL, NULL, output, NULL);
}

void sf_vector_distance_native(const sint32 first[3], const sint32 second[3], sint32 *distance)
{
    sf_vector_distance_core_native(0, 0, first, second, 0, distance);
}

void sf_vector_distance_guest_native(uint32 first, uint32 second, sint32 *distance)
{
    sf_vector_distance_core_native(first, second, NULL, NULL, 0, distance);
}

sint32 sub_80081E20(uint32 element)
{
    uint32 primary, secondary;
    FUNCTION_MARKER(0x80081E20u, "SCUS_942.40");
    primary = r_u32(r_u32(0x80115D84u));
    secondary = r_u32(0x8013C730u);
    sub_800C8218((sint32)primary, element);
    if (r_u32(element))
        return sub_800C8218((sint32)secondary, element);
    return 0;
}

sint32 sub_8004C5F0(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8004C5F0u, "SCUS_942.40");
    uint32 active = r_u32(0x80115E80u);
    sint32 result = 12;
    w_u32(0x801166D0u, (uint32)a1);
    if (active)
    {
        result = (sint32)(a2 >> 16);
        if (r_u32(0x80115FB8u) == 12u)
        {
            result = (sint32)(((a2 >> 16) & 255u) + ((a2 >> 8) & 255u) + (a2 & 255u));
            result = (result >> 2) << 8;
            w_u32(0x801166D4u, (uint32)result);
        }
        else
        {
            w_u32(0x801166D4u, a2);
        }
    }
    else
    {
        w_u32(0x801166D4u, a2);
    }
    w_u32(0x801166D8u, 0);
    return result;
}

static sint32 sf_model_primitives_output(uint32 object, uint32 count, uint32 entries, uint32 *native_count, uint32 *native_entries)
{
    uint32 metadata = r_u32(object + 16);
    uint32 data = r_u32(metadata + 32);
    uint32 table = 0;
    uint32 result = 0xFFFFFFFF;
    if (data != 0xFFFFFFFF)
        table = r_u32(data + 132);
    if (table)
        result = r_u32(object);
    if (table && result)
    {
        uint32 value = r_u32(table);
        if (native_count)
            *native_count = value;
        else
            w_u32(count, value);
        result = table + 4;
        if (native_entries)
            *native_entries = result;
        else
            w_u32(entries, result);
    }
    else
    {
        if (native_count)
            *native_count = 0;
        else
            w_u32(count, 0);
        if (native_entries)
            *native_entries = 0;
        else
            w_u32(entries, 0);
    }
    return result;
}

sint32 sub_800CCA38(uint32 object, uint32 count, uint32 entries)
{
    FUNCTION_MARKER(0x800CCA38, "SCUS_942.40");
    return sf_model_primitives_output(object, count, entries, NULL, NULL);
}

void sf_model_primitives_native(uint32 object, uint32 *count, uint32 *records)
{
    sf_model_primitives_output(object, 0, 0, count, records);
}

uint32 sub_800C6058(void)
{
    FUNCTION_MARKER(0x800C6058, "SCUS_942.40");
    uint32 result = r_u32(0x8011642C);
    if (!result)
        result = r_u32(0x80116430);
    if (!result)
        return 0;
    w_u32(0x80116430, 0);
    w_u32(0x8011642C, 0);
    sub_800ED6FC(9, 0);
    sub_800F74F4(0, 0, 0);
    return sub_800C6264();
}

uint32 sub_80020514(sint32 mode, uint32 output)
{
    uint32 table, index, profile, x, y, z, extra;
    FUNCTION_MARKER(0x80020514u, "SCUS_942.40");
    table = r_u32(0x80119208u);
    index = r_u32(table + 60u * (uint32)mode);
    profile = r_u32(0x80119204u) + 168u * index;
    x = r_u32(profile);
    y = r_u32(profile + 4u);
    z = r_u32(profile + 8u);
    extra = r_u32(profile + 12u);
    w_u32(output, x);
    w_u32(output + 4u, y);
    w_u32(output + 8u, z);
    w_u32(output + 12u, extra);
    return profile;
}

sint32 sub_8008CF34(void)
{
    uint32 actor, position_source, position[4];
    FUNCTION_MARKER(0x8008CF34, "SCUS_942.40");
    actor = r_u32(0x80116B9C);
    position_source = r_u32(actor + 12);
    position[0] = r_u32(position_source);
    position[1] = r_u32(position_source + 4);
    position[2] = r_u32(position_source + 8);
    position[3] = r_u32(position_source + 12);
    return sf_sound_play_position_native(1, 20, 0, position);
}

sint32 sub_800C7EE0(uint32 packet, uint32 colour0, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour1, uint32 colour2, uint32 colour3)
{
    FUNCTION_MARKER(0x800C7EE0, "SCUS_942.40");
    w_u32(packet + 8, 0x08000000);
    w_u32(packet + 4, 0);
    w_u32(packet + 12, colour0 | 0x38000000);
    w_u32(packet + 16, xy0);
    w_u32(packet + 24, xy1);
    w_u32(packet + 44, 4);
    w_u32(packet + 32, xy2);
    w_u32(packet + 40, xy3);
    w_u32(packet + 20, colour1);
    w_u32(packet + 28, colour2);
    w_u32(packet + 36, colour3);
    return 4;
}

void sub_80016094(void)
{
    FUNCTION_MARKER(0x80016094, "SCUS_942.40");
    uint32 index = r_u32(0x80115C74);
    uint32 next, mode;
    if (!index || index > 10u)
    {
        sub_800DDC34(1, 0, 0x8001009C, 1547);
        SF_DEBUG_OUTPUT(fputs("SF: Invalid mode stack pop index\n", stderr));
        abort();
    }
    next = index - 1;
    mode = r_u32(0x80102AA4 + 4 * next);
    w_u32(0x80115C74, next);
    sub_80015E80(mode, 0);
}

sint32 sub_80035524(void)
{
    uint32 mode;
    FUNCTION_MARKER(0x80035524u, "SCUS_942.40");
    if (r_u32(0x8010BCA8u) != 0u)
        return 1;
    if (r_u8(0x8010BCACu) == 1u)
        return 1;
    mode = r_u32(0x8010BB40u);
    if (mode == 5u || mode == 7u)
        return 1;
    return r_u8(0x8010BB4Cu) == 1u;
}

void sub_80049ACC(void)
{
    uint32 node, body;
    FUNCTION_MARKER(0x80049ACCu, "SCUS_942.40");
    node = r_u32(0x80115FD4u);
    while (node)
    {
        body = r_u32(node + 12u);
        if (r_u32(body + 416u))
            sub_8008B410(node);
        node = r_u32(body + 420u);
    }
}

sint32 sub_80040B50(uint32 enabled, uint32 counter)
{
    sint32 value;
    FUNCTION_MARKER(0x80040B50, "SCUS_942.40");
    value = r_s32(counter);
    if ((uint8)enabled)
    {
        if (value >= 13)
            return 0;
        ++value;
        w_u32(counter, (uint32)value);
        return value < 13;
    }
    if (value < 0)
        return 0;
    w_u32(counter, (uint32)(value - 1));
    return 1;
}

sint32 sub_8006E4FC(sint32 actor, sint32 head)
{
    uint32 state;
    FUNCTION_MARKER(0x8006E4FCu, "SCUS_942.40");
    if ((uint8)sf_actor_animation_state_native(actor, &state) == 0u)
        return 0;
    if (state == 0u)
        return 0;
    w_u32(state + 56u, (uint32)head);
    return 1;
}

sint32 sub_800DCB6C(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DCB6C, "SCUS_942.40");
    MATRIX matrix;
    sf_relative_rotation_guest_native(first, second, &matrix);
    w_u32(output, (sint32)matrix.m[0][2]);
    w_u32(output + 4, (sint32)matrix.m[1][2]);
    w_u32(output + 8, (sint32)matrix.m[2][2]);
    return 0;
}

static sint32 sf_transform_axis_output(uint32 first, uint32 second, uint32 output, uint32 *native_output)
{
    MATRIX matrix;
    sint32 result = sf_relative_rotation_guest_native(first, second, &matrix);
    if (native_output)
    {
        native_output[0] = (uint32)(sint32)matrix.m[0][2];
        native_output[1] = (uint32)(sint32)matrix.m[1][2];
        native_output[2] = (uint32)(sint32)matrix.m[2][2];
    }
    else
    {
        w_u32(output, (sint32)matrix.m[0][2]);
        w_u32(output + 4, (sint32)matrix.m[1][2]);
        w_u32(output + 8, (sint32)matrix.m[2][2]);
    }
    return result;
}

sint32 sub_800DC730(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DC730, "SCUS_942.40");
    return sf_transform_axis_output(first, second, output, NULL);
}

void sf_transform_axis_native(uint32 transform, uint32 reference, uint32 axis[3])
{
    sf_transform_axis_output(transform, reference, 0, axis);
}

sint32 sub_800C3470(uint32 mask, sint16 ordinal)
{
    FUNCTION_MARKER(0x800C3470, "SCUS_942.40");
    sint32 selected = -1;
    for (sint32 bit = 0; bit < 24; ++bit)
    {
        if (mask & (1 << bit))
        {
            ++selected;
            if (selected == ordinal)
                return bit;
        }
    }
    return -1;
}

uint32 sub_80086208(uint16 item, uint32 target, uint32 depth)
{
    FUNCTION_MARKER(0x80086208, "SCUS_942.40");
    uint32 object = sub_80083584(item);
    if (!object)
        return 0;
    return sub_80083750(object, target, depth);
}

uint32 sub_80039F84(uint32 kind)
{
    uint32 index;
    FUNCTION_MARKER(0x80039F84u, "SCUS_942.40");
    index = kind < 26u ? r_u32(0x8010C27Cu + 4u * kind) : 2u;
    return index ? 0x8011A9C8u + 44u * index : 0;
}

sint32 sub_80073B28(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x80073B28u, "SCUS_942.40");
    uint32 node = (uint32)a1;
    uint32 current = r_u32(a2);
    while (current)
    {
        if (current == node)
            return 0;
        current = r_u32(current + 16u);
    }
    if (current == node)
        return 0;
    current = r_u32(a2);
    w_u32(node + 16u, current);
    w_u32(a2, node);
    return 1;
}

sint32 sub_80018388(uint32 context, uint8 mode)
{
    uint32 object;
    uint16 flags;
    FUNCTION_MARKER(0x80018388u, "SCUS_942.40");
    if (!context)
        return 0;
    object = r_u32(context);
    if (!object)
        return 0;
    flags = r_u16(object + 6u);
    if (mode == 1)
        flags |= 1;
    else
        flags &= 0xFFFE;
    w_u16(object + 6u, flags);
    return 1;
}

sint32 sub_800C7BF8(uint32 owner, uint32 object)
{
    FUNCTION_MARKER(0x800C7BF8, "SCUS_942.40");
    if (object)
    {
        uint32 node = r_u32(object);
        if (node)
        {
            sub_800DE6E0(owner + 152, node);
            w_u32(object, 0);
        }
    }
    return 0;
}

void sub_800DE4A4(uint32 address)
{
    FUNCTION_MARKER(0x800DE4A4, "SCUS_942.40");
    if (!r_u32(0x801165EC))
        sub_800DDC34(1, 0, 0x800139C8, 108);
    w_u32(0x801165EC, address);
}

void sub_800DE3B4(uint32 address)
{
    FUNCTION_MARKER(0x800DE3B4, "SCUS_942.40");
    if (address & 3)
        sub_800DDC34(1, 0, 0x800139C8, 71);
    w_u32(0x801165E8, address);
}

sint32 sub_80017270(sint32 name, uint32 output)
{
    sint32 result;
    FUNCTION_MARKER(0x80017270u, "SCUS_942.40");
    result = sub_800DFD64(r_s32(0x801169C8u), name, output);
    if (result != 0)
        w_u32(output, 0u);
    return result;
}

sint32 sub_80100F64(uint32 owner)
{
    FUNCTION_MARKER(0x80100F64u, "SCUS_942.40");
    uint32 result = sf_draft_call(r_u32(0x80115BC8u), 0u, NULL);
    uint32 output = r_u32(owner + 60u);
    w_u32(0x80115C30u, result);
    w_u8(output, 0u);
    return sub_8010011C(owner, -2);
}

sint32 sub_80014D24(uint32 level)
{
    sint32 result;
    FUNCTION_MARKER(0x80014D24u, "SCUS_942.40");
    if (level >= 21u)
        level = 0u;
    w_u8(0x801163B1u, 0u);
    result = sub_80016184(4);
    w_u16(0x80130C88u, (uint16)level);
    return result;
}

sint32 sub_800CB720(uint32 object, sint32 channel)
{
    FUNCTION_MARKER(0x800CB720, "SCUS_942.40");
    uint32 node = r_u32(object + 32);
    while (node)
    {
        uint32 payload = r_u32(node);
        if (channel < 0 || r_s32(payload + 40) == channel)
            return payload;
        node = r_u32(node + 8);
    }
    return 0;
}

sint32 sub_800C6D4C(sint32 left, sint32 right)
{
    sint64 product = (sint64)left * right;
    uint32 scaled;
    FUNCTION_MARKER(0x800C6D4Cu, "SCUS_942.40");
    if (product >= 0)
        return (uint32)((uint64)product >> 12);
    scaled = (uint32)((0ull - (uint64)product) >> 12);
    if (scaled == 0x80000000u)
        sf_native_arithmetic_exception(0x800C6D4Cu, 0x800C6D8Cu);
    return 0u - scaled;
}

uint32 sub_80083584(uint16 handle)
{
    uint32 index, record;
    uint8 generation;
    FUNCTION_MARKER(0x80083584, "SCUS_942.40");
    index = (uint8)handle;
    record = 0x80120A98 + 28 * index;
    generation = r_u8(record + 21);
    if ((handle >> 8) != generation)
        return 0;
    return index < 40 ? record : 0;
}

sint32 sub_80056548(void)
{
    FUNCTION_MARKER(0x80056548u, "SCUS_942.40");
    sub_80066F40(0);
    sub_80066F50(0);
    sub_80066F60(0);
    sub_80066F70(0);
    return sub_80066F80(0);
}

sint32 sub_80088244(uint32 entity)
{
    FUNCTION_MARKER(0x80088244, "SCUS_942.40");
    sub_80079AFC(entity);
    return 0;
}

sint32 sub_800C7CB0(uint32 packet, uint32 colour0, uint32 xy0, uint32 xy1, uint32 xy2, uint32 colour1, uint32 colour2)
{
    FUNCTION_MARKER(0x800C7CB0, "SCUS_942.40");
    w_u32(packet + 8, 0x06000000);
    w_u32(packet + 4, 0);
    w_u32(packet + 12, colour0 | 0x30000000);
    w_u32(packet + 16, xy0);
    w_u32(packet + 24, xy1);
    w_u32(packet + 32, xy2);
    w_u32(packet + 20, colour1);
    w_u32(packet + 28, colour2);
    return 0x30000000;
}

sint32 sub_800C7CEC(uint32 packet, sint32 colour, sint32 first, sint32 second, sint32 third, sint32 fourth)
{
    FUNCTION_MARKER(0x800C7CEC, "SCUS_942.40");
    w_u32(packet + 8, 0x05000000);
    w_u32(packet + 4, 0);
    w_u32(packet + 12, colour | 0x28000000);
    w_u32(packet + 16, first);
    w_u32(packet + 20, second);
    w_u32(packet + 32, 4);
    w_u32(packet + 24, third);
    w_u32(packet + 28, fourth);
    return 4;
}

sint32 sub_80076990(uint32 a1)
{
    FUNCTION_MARKER(0x80076990u, "SCUS_942.40");
    sint32 amount = (r_u32(a1 + 40u) & 0x8000u) ? 666 : 0;
    return sub_80076630((sint32)(a1 + 48u), a1, amount, 0);
}

sint32 sub_8006C0E8(sint32 channel, uint32 program, uint32 volume, uint32 angle)
{
    FUNCTION_MARKER(0x8006C0E8u, "SCUS_942.40");
    return sub_800BFC68(r_s32(0x8011E8A0u + 4u * (uint32)channel), (sint16)program, (uint32)(sint32)(sint16)volume, (uint32)(sint32)(sint16)angle);
}

sint32 sub_800196AC(sint32 angle, sint32 reference, uint32 output)
{
    sint32 difference;
    uint32 result;
    FUNCTION_MARKER(0x800196ACu, "SCUS_942.40");
    difference = (sint32)((uint32)angle - (uint32)reference);
    if (difference >= 2049)
    {
        result = (uint32)angle - 4096u;
        w_u32(output, result);
    }
    else
    {
        result = (uint32)angle + 4096u;
        if (difference < -2048)
            w_u32(output, result);
        else
            w_u32(output, (uint32)angle);
    }
    return (sint32)result;
}

uint32 sub_800C84B4(uint32 head, uint32 packet)
{
    FUNCTION_MARKER(0x800C84B4, "SCUS_942.40");
    uint32 packet_tag = r_u32(packet);
    uint32 head_tag = r_u32(head);
    w_u32(packet, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(head);
    uint32 result = (head_tag & 0xFF000000) | (packet & 0x00FFFFFF);
    w_u32(head, result);
    return result;
}

static sint32 sf_sprite_position_values(uint32 object, uint32 output, uint16 *native_output)
{
    if (!object)
        return 22;
    uint32 x = r_u16(object + 4);
    uint32 base_x = r_u16(0x8012C7B0);
    if (native_output)
        native_output[0] = (uint16)(x + base_x);
    else
        w_u16(output, (uint16)(x + base_x));
    uint32 y = r_u16(object + 6);
    uint32 base_y = r_u16(0x8012C7B2);
    if (native_output)
        native_output[1] = (uint16)(y + base_y);
    else
        w_u16(output + 2, (uint16)(y + base_y));
    return 0;
}

sint32 sub_800DE2DC(uint32 object, uint32 output)
{
    FUNCTION_MARKER(0x800DE2DC, "SCUS_942.40");
    return sf_sprite_position_values(object, output, NULL);
}

sint32 sf_sprite_position_native(uint32 sprite, uint16 position[2])
{
    return sf_sprite_position_values(sprite, 0, position);
}

uint32 sub_8003A050(void)
{
    uint32 index;
    FUNCTION_MARKER(0x8003A050u, "SCUS_942.40");
    for (index = 0u; index < 42u; ++index)
    {
        w_u32(0x8011AB50u + 44u * index, 0u);
        w_u32(0x8011B260u + 4u * index, 0xFFFFFFFFu);
    }
    return 0u;
}

sint32 sub_800CD6D8(uint32 object)
{
    FUNCTION_MARKER(0x800CD6D8, "SCUS_942.40");
    w_u32(object + 12, 80);
    w_u32(object + 16, 14);
    w_u32(object, 0);
    w_u32(object + 8, 0);
    w_u32(object + 4, 0);
    w_u32(object + 20, 6);
    w_u32(object + 24, 0);
    w_u32(object + 28, 0xFFFFFF);
    return 6;
}

uint32 sub_800F2B84(void)
{
    FUNCTION_MARKER(0x800F2B84u, "SCUS_942.40");
    sub_800E4184();
    sub_800F2BC4();
    sub_800F1624(7);
    return sub_800F2A94();
}

uint32 sub_80031918(uint32 control)
{
    uint32 now;
    FUNCTION_MARKER(0x80031918u, "SCUS_942.40");
    now = r_u32(0x80116A88u);
    w_u16(control + 188u, 0xFFFF);
    w_u8(control + 200u, 0);
    w_u32(control + 196u, 0);
    w_u32(control + 192u, 0);
    w_u16(control + 88u, 0);
    w_u32(control + 164u, 0);
    w_u32(control + 168u, 0x80000000u);
    w_u32(control + 204u, now);
    return 0x80000000u;
}

sint32 sub_800C3074(void)
{
    FUNCTION_MARKER(0x800C3074, "SCUS_942.40");
    for (sint32 index = 0; index < 6; ++index)
    {
        if (!r_u32(0x8012FBF0 + index * 4))
            return index;
    }
    return -1;
}

sint32 sub_800329E8(void)
{
    uint32 enabled, result;
    FUNCTION_MARKER(0x800329E8u, "SCUS_942.40");
    enabled = r_u8(0x80115EACu);
    result = enabled;
    if (enabled)
        result = sub_8003320C(r_u32(0x80116B9Cu), 2);
    w_u8(0x80115EACu, 0);
    return (sint32)result;
}

sint32 sub_800C2C38(void)
{
    FUNCTION_MARKER(0x800C2C38, "SCUS_942.40");
    sint16 volume = r_s16(0x801163F6);
    w_u16(0x801163F8, 1);
    w_u16(0x80116400, 0);
    return sub_800F9AA4(volume, volume);
}

sint32 sub_800CBC7C(void)
{
    FUNCTION_MARKER(0x800CBC7C, "SCUS_942.40");
    uint32 object = r_u32(0x8012D734);
    w_u32(0x8011650C, 1);
    w_u32(0x80116510, 0x8013B948);
    w_u32(0x8013B954, 0);
    uint32 binding = r_u32(object + 24);
    w_u32(0x8013B948, object);
    w_u32(0x8013B94C, binding);
    return binding;
}

sint32 sub_8004A0B4(void)
{
    FUNCTION_MARKER(0x8004A0B4u, "SCUS_942.40");
    sub_80049E1C();
    return 1;
}

static sint32 sf_text_checksum_values(uint32 text, const char *native_text)
{
    uint32 index = 0;
    uint32 character = native_text ? (uint8)native_text[index] : r_u8(text);
    uint32 sum = 0;
    while (character)
    {
        sum += character;
        if (native_text)
            ++index;
        else
            ++text;
        character = native_text ? (uint8)native_text[index] : r_u8(text);
    }
    return sum & 0xFF;
}

sint32 sub_800865BC(uint32 text)
{
    FUNCTION_MARKER(0x800865BCu, "SCUS_942.40");
    return sf_text_checksum_values(text, NULL);
}

sint32 sf_text_checksum_native(const char *text)
{
    return sf_text_checksum_values(0, text);
}

sint32 sub_800C7C40(uint32 packet, uint32 colour, uint32 xy0, uint32 xy1, uint32 xy2)
{
    FUNCTION_MARKER(0x800C7C40, "SCUS_942.40");
    w_u32(packet + 8, 0x04000000);
    w_u32(packet + 4, 0);
    w_u32(packet + 12, colour | 0x20000000);
    w_u32(packet + 16, xy0);
    w_u32(packet + 20, xy1);
    w_u32(packet + 24, xy2);
    return 0x20000000;
}

sint32 sub_8003FDD0(void)
{
    sint32 result;
    FUNCTION_MARKER(0x8003FDD0u, "SCUS_942.40");
    result = sub_80047D34(r_u16(0x80115F20u), r_u32(0x80115FB8u));
    w_u16(0x80115F20u, (uint16)result);
    return result;
}

sint32 sub_800D79E8(uint32 mode)
{
    FUNCTION_MARKER(0x800D79E8, "SCUS_942.40");
    sint32 width = r_s16(0x80116890);
    sint32 height = r_s16(0x80116894);
    return sub_800D7854(width, height, mode);
}

sint32 sub_800F6A94(uint32 sequence, uint32 track)
{
    FUNCTION_MARKER(0x800F6A94u, "SCUS_942.40");
    return (sint32)sub_800F6AC4((sint16)sequence, (sint16)track);
}

uint32 sub_800C6A94(uint32 object)
{
    FUNCTION_MARKER(0x800C6A94u, "SCUS_942.40");
    if (object == 0xFFFFFFFF)
        return 0;
    return r_u32(object + 128);
}

sint32 sub_8006B824(sint32 channel, uint32 volume)
{
    FUNCTION_MARKER(0x8006B824, "SCUS_942.40");
    w_u8(0x80116020 + (uint32)channel, volume);
    return sub_800C3814(channel, (sint16)volume);
}

static sint32 sf_decode_inventory_flags_values(uint32 flags, uint32 variant, uint32 kind, sint16 *native_variant, sint16 *native_kind)
{
    uint32 result;
    if (native_variant)
        *native_variant = (flags & 0x80) != 0;
    else
        w_u16(variant, (flags & 0x80) != 0);
    result = flags & 0x3F;
    if (native_kind)
        *native_kind = (sint16)result;
    else
        w_u16(kind, result);
    return result;
}

sint32 sub_8008C900(uint32 flags, uint32 variant, uint32 kind)
{
    FUNCTION_MARKER(0x8008C900u, "SCUS_942.40");
    return sf_decode_inventory_flags_values(flags, variant, kind, NULL, NULL);
}

void sf_decode_inventory_flags_native(uint32 flags, sint16 *variant, sint16 *kind)
{
    sf_decode_inventory_flags_values(flags, 0, 0, variant, kind);
}

sint32 sub_80029E48(uint32 state)
{
    FUNCTION_MARKER(0x80029E48u, "SCUS_942.40");
    sint32 index;
    w_u32(state + 4u, 0u);
    for (index = 11; index >= 0; --index)
        w_u32(state + 8u + 4u * (uint32)index, 0xFFFFFFFFu);
    return -1;
}

sint32 sub_80044848(sint32 mode)
{
    sint32 previous;
    FUNCTION_MARKER(0x80044848, "SCUS_942.40");
    previous = r_s32(0x80115F3C);
    if (mode != previous)
    {
        w_u8(0x801166A8, 1);
        w_u32(0x80115F3C, (uint32)mode);
        w_u32(0x80116984, 9);
    }
    return previous;
}

sint32 sub_800FB064(sint32 state)
{
    FUNCTION_MARKER(0x800FB064u, "SCUS_942.40");
    w_u32(0x8011512Cu, state != 1);
    return 1;
}

sint32 sub_800D7A28(sint32 width, sint32 height)
{
    FUNCTION_MARKER(0x800D7A28, "SCUS_942.40");
    uint32 mode = r_u32(0x8011656C);
    return sub_800D7854(width, height, mode);
}

uint32 sub_80016160(void)
{
    uint32 mode;
    FUNCTION_MARKER(0x80016160u, "SCUS_942.40");
    mode = r_u32(0x80115C78u);
    if (mode == 0u)
        return 0u;
    return mode - 5u >= 2u;
}

sint32 sub_800D0000(void)
{
    FUNCTION_MARKER(0x800D0000, "SCUS_942.40");
    sint32 offset;
    for (offset = 272; offset >= 0; offset -= 68)
        w_u32(0x8012DFDC + (uint32)offset, 0);
    w_u32(0x80116538, 0);
    return offset;
}

sint32 sub_800F9CF4(void)
{
    FUNCTION_MARKER(0x800F9CF4u, "SCUS_942.40");
    return SpuSetReverb(0);
}

sint32 sub_800E22F0(uint32 vector, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E22F0u, "SCUS_942.40");
    sub_800DA080(vector, matrix, output);
    return 0;
}

void sub_800F6324(void)
{
    FUNCTION_MARKER(0x800F6324u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    sub_800F60F4(1);
}

sint32 sub_8006E064(void)
{
    FUNCTION_MARKER(0x8006E064u, "SCUS_942.40");
    sub_80087B10();
    return 1;
}

uint32 sub_800C5D34(void)
{
    FUNCTION_MARKER(0x800C5D34, "SCUS_942.40");
    uint32 address = 0x8010DF48;
    for (sint32 item = 15; item >= 0; --item)
    {
        w_u32(address, 0);
        address -= 4;
    }
    return address;
}

uint32 sub_800D7A4C(uint32 screen_x, uint32 screen_y)
{
    FUNCTION_MARKER(0x800D7A4C, "SCUS_942.40");
    w_u16(screen_x, r_u16(0x80116890));
    w_u16(screen_y, r_u16(0x80116894));
    return 0;
}

void sf_display_dimensions_native(uint16 *width, uint16 *height)
{
    *width = r_u16(0x80116890);
    *height = r_u16(0x80116894);
}

sint32 sub_800CCBE8(uint32 object)
{
    FUNCTION_MARKER(0x800CCBE8, "SCUS_942.40");
    uint32 slot = r_u32(object + 28);
    w_u32(slot, 0);
    uint8 flags = r_u8(object + 10) & 0xEF;
    w_u8(object + 10, flags);
    return flags;
}

sint32 sub_80055530(sint32 a1)
{
    sint32 count;
    FUNCTION_MARKER(0x80055530u, "SCUS_942.40");
    for (count = 0; a1 > 0; ++count)
        a1 >>= 1;
    return count - 1;
}

sint32 sub_800201F0(void)
{
    FUNCTION_MARKER(0x800201F0u, "SCUS_942.40");
    w_u8(0x8011921Au, 1);
    w_u32(0x801191F4u, 5);
    return 5;
}

sint32 sub_800C7A8C(uint32 object)
{
    FUNCTION_MARKER(0x800C7A8C, "SCUS_942.40");
    uint16 flags = r_u16(object + 6);
    w_u16(object + 6, flags & 0xFFFD);
    return 0;
}

void sub_800CD608(uint32 object)
{
    FUNCTION_MARKER(0x800CD608, "SCUS_942.40");
    w_u32(object, 0);
    w_u32(object + 8, 0);
    w_u32(object + 12, 0);
    w_u16(object + 22, 0);
}

uint32 sub_800FB08C(void)
{
    FUNCTION_MARKER(0x800FB08Cu, "SCUS_942.40");
    return r_u32(0x8011512Cu) != 1u;
}

void sub_800D1910(sint32 red, sint32 green, sint32 blue)
{
    FUNCTION_MARKER(0x800D1910, "SCUS_942.40");
    // original sha256: 853f70f29b1e0f8664d05fe0d00a0c5f9ddc439d3b009c760a02f599b6d588fb
    xport_gte_write_control(13, red);
    xport_gte_write_control(14, green);
    xport_gte_write_control(15, blue);
}

void sub_80082EC0(void)
{
    FUNCTION_MARKER(0x80082EC0, "SCUS_942.40");
    w_u8(0x801160A0, 0);
    w_u8(0x8010D024, 0);
}

void sub_800C5D58(sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C5D58, "SCUS_942.40");
    w_u16(0x8011641C, volume);
    w_u16(0x8011641E, pan);
}

uint32 sub_80066F60(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x80066F60, "SCUS_942.40");
    previous = r_u32(0x80116780);
    w_u32(0x80116780, value);
    return previous;
}

uint32 sub_8008BE80(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x8008BE80, "SCUS_942.40");
    previous = r_u32(0x8011638C);
    w_u32(0x8011638C, value);
    return previous;
}

uint32 sub_80091CF8(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x80091CF8, "SCUS_942.40");
    previous = r_u32(0x801163A0);
    w_u32(0x801163A0, value);
    return previous;
}

uint32 sub_80091220(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x80091220, "SCUS_942.40");
    previous = r_u32(0x8011639C);
    w_u32(0x8011639C, value);
    return previous;
}

uint32 sub_8002D2D8(uint32 callback)
{
    uint32 previous;
    FUNCTION_MARKER(0x8002D2D8u, "SCUS_942.40");
    previous = r_u32(0x80115E58);
    w_u32(0x80115E58, callback);
    return previous;
}

uint32 sub_8002D57C(uint32 callback)
{
    uint32 previous;
    FUNCTION_MARKER(0x8002D57Cu, "SCUS_942.40");
    previous = r_u32(0x80115E64);
    w_u32(0x80115E64, callback);
    return previous;
}

void sub_800FA304(void)
{
    FUNCTION_MARKER(0x800FA304u, "SCUS_942.40");
    w_u16(0x8012CA48u, 0u);
}

sint32 sub_8006B854(sint32 a1)
{
    FUNCTION_MARKER(0x8006B854, "SCUS_942.40");
    return r_s8(0x80116020 + (uint32)a1);
}

uint32 sub_8005A688(void)
{
    FUNCTION_MARKER(0x8005A688, "SCUS_942.40");
    return r_u32(0x80115FEC) == 0;
}

sint32 sub_8001C950(void)
{
    FUNCTION_MARKER(0x8001C950, "SCUS_942.40");
    return r_s32(0x801191EC);
}

void sub_8001C9C8(sint32 value)
{
    FUNCTION_MARKER(0x8001C9C8, "SCUS_942.40");
    w_u32(0x801191F4, value);
}

void sub_80018008(void)
{
    FUNCTION_MARKER(0x80018008u, "SCUS_942.40");
    w_u16(0x80115D7Eu, 0u);
}

void sub_80016A58(void)
{
    FUNCTION_MARKER(0x80016A58u, "SCUS_942.40");
    w_u16(0x80115CB2u, 0u);
}

void sub_80017FE4(uint32 value)
{
    FUNCTION_MARKER(0x80017FE4u, "SCUS_942.40");
    w_u16(0x80116AAEu, (uint16)value);
}

sint32 sub_800C60B4(void)
{
    FUNCTION_MARKER(0x800C60B4, "SCUS_942.40");
    return r_s32(0x8011642C);
}

void sub_80035F44(uint32 state)
{
    FUNCTION_MARKER(0x80035F44u, "SCUS_942.40");
    w_u32(state + 360u, 0u);
}

sint32 sub_8001D5A4(void)
{
    FUNCTION_MARKER(0x8001D5A4u, "SCUS_942.40");
    return 1;
}

sint32 sub_8006AFD0(void)
{
    FUNCTION_MARKER(0x8006AFD0u, "SCUS_942.40");
    return 1;
}
