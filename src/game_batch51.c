#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_80019550(uint32 object, uint32 output);
#include "batch.h"

/* TODO Integrate guest pointer and missing SDK adapters before use */

sint32 sub_800164AC(void)
{
    FUNCTION_MARKER(0x800164AC, "SCUS_942.40");
    uint32 end, object;
    sint16 width, height;
    sub_800D85BC(2, 0, 0);
    end = r_u32(0x8013D554) + 69632;
    sub_800CADE4(0x8014C0A8, end);
    if (r_u32(0x80115C78) != 4)
    {
        sub_80016020(3);
        sub_8006CF48(1);
    }
    w_u8(0x8013D558, 1);
    sub_800CA618();
    width = r_s16(0x8013D540);
    height = r_s16(0x8013D542);
    sub_800D7A28(width, height);
    sub_800CA750();
    object = r_u32(r_u32(0x80115D84));
    sub_800C7A58(object);
    return sub_800C2D4C();
}

// FUNCTION_MARKER 0x80049FDCu 0x80049fdc
sint32 sub_80049FDC(void)
{
    FUNCTION_MARKER(0x80049FDCu, "SCUS_942.40");
    sub_80049774();
    sub_8007E314(1u);
    sub_80049854();
    sub_800498B4();
    sub_80049ACC();
    sub_80049B24();
    sub_80049D20();
    sub_80049DCC();
    sub_8007E314(0u);
    return 1;
}

// FUNCTION_MARKER 0x8004B7C4u 0x8004b7c4
sint32 sub_8004B7C4(sint16 a1)
{
    FUNCTION_MARKER(0x8004B7C4u, "SCUS_942.40");
    uint32 table = r_u32(0x80115CCCu);
    uint32 actor = r_u32(table + 76u * (uint32)(sint32)a1 + 52u);
    uint32 definition = r_u32(actor + 16u);
    uint32 result;
    if (r_u8(definition + 8u) == 8u)
        return (sint32)sub_8004AC64(a1);
    result = r_u32(definition) & 0x80000u;
    if (!result)
        return sub_8004B57C(a1);
    return (sint32)result;
}

// FUNCTION_MARKER 0x80087660u 0x80087660
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80087660(uint32 object)
{
    FUNCTION_MARKER(0x80087660, "SCUS_942.40");
    if (object)
    {
        uint32 count = r_u16(object + 12);
        uint32 next = r_u32(object + 24);
        uint32 packet = r_u32(object);
        if (next)
            sub_80087660(next);
        while (count)
        {
            uint32 removed = packet;
            uint32 ordering;
            w_u8(packet + 22, 0);
            w_u8(packet + 21, 0);
            w_u8(packet + 20, 0);
            packet += 44;
            ordering = r_u32(0x80116964);
            --count;
            sub_800C7B68(ordering, removed);
        }
        w_u32(object, 0);
        w_u8(object + 20, 0);
        w_u32(object + 24, 0);
        w_u16(object + 12, 0);
    }
}

// FUNCTION_MARKER 0x80049D20u 0x80049d20
void sub_80049D20(void)
{
    FUNCTION_MARKER(0x80049D20u, "SCUS_942.40");
    uint32 actor = r_u32(0x80115FD4u);
    while (actor)
    {
        uint32 body = r_u32(actor + 12u);
        uint32 active = r_u32(body + 416u);
        if (active)
        {
            uint32 model = r_u32(actor + 8u);
            model = r_u32(model + 12u);
            sub_800C777C(model);
            sub_80048B0C((sint32)actor);
            sub_8008B44C((sint32)actor);
        }
        actor = r_u32(body + 420u);
    }
}

// FUNCTION_MARKER 0x800DD8C0u 0x800dd8c0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_position_components(uint32 first, uint32 second, VECTOR *input, MATRIX *matrix, VECTOR *output)
{
    sint32 result = sf_relative_transform_guest_native(first, second, matrix);
    /* padding is discarded by the GTE rotation register */
    ((uint8 *)matrix)[18] = 0;
    ((uint8 *)matrix)[19] = 0;
    ApplyMatrixLV(matrix, input, output);
    return result;
}

sint32 sf_transform_position_guest_native(uint32 position, uint32 first, uint32 second, uint32 output[3])
{
    MATRIX matrix;
    VECTOR transformed;
    VECTOR *input = (VECTOR *)psx_addr(position, 12);
    if (!input)
        abort();
    sint32 result = sf_position_components(first, second, input, &matrix, &transformed);
    output[0] = (uint32)transformed.vx + (uint32)matrix.t[0];
    output[1] = (uint32)transformed.vy + (uint32)matrix.t[1];
    output[2] = (uint32)transformed.vz + (uint32)matrix.t[2];
    return result;
}

sint32 sf_transform_position_native(uint32 first, uint32 second, const uint32 position[3], uint32 output[3])
{
    VECTOR input;
    input.vx = position[0];
    input.vy = position[1];
    input.vz = position[2];
    MATRIX matrix;
    VECTOR transformed;
    sint32 result = sf_position_components(first, second, &input, &matrix, &transformed);
    output[0] = (uint32)transformed.vx + (uint32)matrix.t[0];
    output[1] = (uint32)transformed.vy + (uint32)matrix.t[1];
    output[2] = (uint32)transformed.vz + (uint32)matrix.t[2];
    return result;
}

sint32 sf_transform_position_local_native(const uint32 transform[9], const uint32 position[3], uint32 output[3])
{
    MATRIX matrix;
    uint32 words[8];
    sint32 result = sf_relative_transform_local_native(transform, 0, &matrix);
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    memcpy(words, &matrix, sizeof(words));
    sf_transform_position_matrix_native(position, words, output);
    return result;
}

sint32 sub_800DD8C0(uint32 position, uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DD8C0, "SCUS_942.40");
    MATRIX matrix;
    VECTOR transformed;
    VECTOR *input = (VECTOR *)psx_addr(position, 12);
    if (!input)
        abort();
    sint32 result = sf_position_components(first, second, input, &matrix, &transformed);
    w_u32(output, transformed.vx);
    w_u32(output + 4, transformed.vy);
    w_u32(output + 8, transformed.vz);
    w_u32(output, r_u32(output) + (uint32)matrix.t[0]);
    uint32 y = r_u32(output + 4) + (uint32)matrix.t[1];
    uint32 z = r_u32(output + 8);
    w_u32(output + 4, y);
    w_u32(output + 8, z + (uint32)matrix.t[2]);
    return result;
}

// FUNCTION_MARKER 0x800DE644u 0x800de644
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800DE644(uint32 head, uint32 after, uint32 payload)
{
    FUNCTION_MARKER(0x800DE644, "SCUS_942.40");
    uint32 node = r_u32(0x801165F8);
    if (!node)
        return 0;
    uint32 next = r_u32(node + 8);
    w_u32(0x801165F8, next);
    w_u32(next + 4, 0);
    w_u32(node, payload);
    w_u32(node + 8, 0);
    w_u32(node + 4, 0);
    uint32 first = r_u32(head);
    if (!first)
        w_u32(head, node);
    else
    {
        if (!after)
        {
            after = first;
            while (r_u32(after + 8))
                after = r_u32(after + 8);
        }
        w_u32(after + 8, node);
        w_u32(node + 4, after);
    }
    uint32 count = r_u16(0x801165FC);
    w_u16(0x801165FC, (uint16)(count + 1));
    return r_u32(head);
}

// FUNCTION_MARKER 0x800C8D98u 0x800c8d98
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800C8D98(uint32 view)
{
    FUNCTION_MARKER(0x800C8D98, "SCUS_942.40");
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
    sub_800C6F44(0x8010E1EC);
}

// FUNCTION_MARKER 0x800E0364u 0x800e0364
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint32 sf_spatial_distance_components(uint32 dx, uint32 dy, uint32 dz)
{
    if ((sint32)dx < 0)
        dx = 0u - dx;
    if ((sint32)dy < 0)
        dy = 0u - dy;
    if ((sint32)dz < 0)
        dz = 0u - dz;
    if ((sint32)dx < (sint32)dy)
    {
        uint32 previous = dx;
        dx = dy;
        dy = previous;
    }
    if ((sint32)dx < (sint32)dz)
    {
        uint32 previous = dx;
        dx = dz;
        dz = previous;
    }
    uint32 remainder = dy + dz;
    return dx + (uint32)((sint32)remainder >> 2);
}

void sf_spatial_distance_native_guest(const uint32 first[3], uint32 second, uint32 *distance)
{
    uint32 left = first[0];
    uint32 right = r_u32(second);
    uint32 dx = left - right;
    left = first[1];
    right = r_u32(second + 4u);
    uint32 dy = left - right;
    left = first[2];
    right = r_u32(second + 8u);
    *distance = sf_spatial_distance_components(dx, dy, left - right);
}

sint32 sub_800E0364(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800E0364u, "SCUS_942.40");
    uint32 left = r_u32(first);
    uint32 right = r_u32(second);
    uint32 dx = left - right;
    left = r_u32(first + 4u);
    right = r_u32(second + 4u);
    uint32 dy = left - right;
    left = r_u32(first + 8u);
    right = r_u32(second + 8u);
    w_u32(output, sf_spatial_distance_components(dx, dy, left - right));
    return 0;
}

// FUNCTION_MARKER 0x800D8ED0u 0x800d8ed0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800D8ED0(uint32 object, uint32 records)
{
    FUNCTION_MARKER(0x800D8ED0, "SCUS_942.40");
    uint32 flags = r_u32(object + 40);
    if (flags & 0x04000000)
    {
        w_u32(object, r_s16(records + 10));
        w_u32(object + 4, r_s16(records + 12));
        w_u32(object + 8, r_s16(records + 14));
        w_u32(object + 16, r_s16(records + 16));
        w_u32(object + 20, r_s16(records + 18));
        w_u32(object + 24, r_s16(records + 20));
    }
    else if (flags & 0x01000000)
        sub_800D2850(records, object);
    return 0;
}

// FUNCTION_MARKER 0x80059EC0u 0x80059ec0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80059EC0(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x80059EC0u, "SCUS_942.40");
    uint32 state = r_u32((uint32)a1 + 28u);
    uint32 flags = r_u32(state + 32u), result = flags & 0x800u;
    uint32 previous, current, x, z;
    sint32 selected;
    if (flags & 0x408u)
        return (sint32)result;
    if (result)
    {
        w_u8(state + 69u, 0);
        return (sint32)result;
    }
    selected = sub_80059574(a1, a2);
    previous = r_u8(state + 68u);
    if ((uint32)selected != previous)
        return 255;
    current = r_u8(state + 67u);
    w_u8(state + 73u, 255);
    x = r_u32(state);
    w_u8(state + 67u, (uint8)previous);
    w_u8(state + 68u, (uint8)current);
    z = r_u32(state + 8u);
    result = 0u - x;
    w_u32(state, result);
    w_u32(state + 8u, 0u - z);
    return (sint32)result;
}

// FUNCTION_MARKER 0x80084C30u 0x80084c30
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80084C30(uint8 a1)
{
    FUNCTION_MARKER(0x80084C30u, "SCUS_942.40");
    uint32 channel, node;
    if (a1 >= 7u)
        return 0u;
    channel = 0x80120EF8u + 20u * a1;
    for (;;)
    {
        node = r_u32(channel + 16u);
        if (node == 0u)
            break;
        sub_80087660(r_u32(node));
        node = r_u32(channel + 16u);
        sub_800DE6E0(channel + 16u, node);
    }
    w_u32(channel, 0u);
    sub_800834D8();
    return 1u;
}

// FUNCTION_MARKER 0x8003477Cu 0x8003477c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8003477C(void)
{
    uint32 index, source, destination, first, second, third, fourth;
    FUNCTION_MARKER(0x8003477Cu, "SCUS_942.40");
    for (index = 0u; index < 9u; ++index)
    {
        source = 0x8010BCC0u + 24u * r_u32(0x8010BAF4u + 4u * index);
        destination = 0x80128E90u + 24u * index;
        first = r_u32(source);
        second = r_u32(source + 4u);
        third = r_u32(source + 8u);
        fourth = r_u32(source + 12u);
        w_u32(destination, first);
        w_u32(destination + 4u, second);
        w_u32(destination + 8u, third);
        w_u32(destination + 12u, fourth);
        first = r_u32(source + 16u);
        second = r_u32(source + 20u);
        w_u32(destination + 16u, first);
        w_u32(destination + 20u, second);
    }
    return sub_80034734(0);
}

// FUNCTION_MARKER 0x800348D0u 0x800348d0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800348D0(void)
{
    uint32 index, source, destination, first, second, third, fourth;
    FUNCTION_MARKER(0x800348D0u, "SCUS_942.40");
    for (index = 0u; index < 9u; ++index)
    {
        source = 0x8010BD98u + 24u * r_u32(0x8010BAF4u + 4u * index);
        destination = 0x80129190u + 24u * index;
        first = r_u32(source);
        second = r_u32(source + 4u);
        third = r_u32(source + 8u);
        fourth = r_u32(source + 12u);
        w_u32(destination, first);
        w_u32(destination + 4u, second);
        w_u32(destination + 8u, third);
        w_u32(destination + 12u, fourth);
        first = r_u32(source + 16u);
        second = r_u32(source + 20u);
        w_u32(destination + 16u, first);
        w_u32(destination + 20u, second);
    }
    return sub_80034734(2);
}

// FUNCTION_MARKER 0x800DCEDCu 0x800dcedc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DCEDC(uint32 object, uint32 reference, uint32 x_axis, uint32 y_axis, uint32 z_axis)
{
    FUNCTION_MARKER(0x800DCEDC, "SCUS_942.40");
    uint16 rotation[9];
    rotation[0] = (uint16)r_u32(x_axis);
    rotation[3] = (uint16)r_u32(x_axis + 4);
    rotation[6] = (uint16)r_u32(x_axis + 8);
    rotation[1] = (uint16)r_u32(y_axis);
    rotation[4] = (uint16)r_u32(y_axis + 4);
    rotation[7] = (uint16)r_u32(y_axis + 8);
    rotation[2] = (uint16)r_u32(z_axis);
    rotation[5] = (uint16)r_u32(z_axis + 4);
    rotation[8] = (uint16)r_u32(z_axis + 8);
    return sf_model_rotation_native(object, reference, rotation);
}

// FUNCTION_MARKER 0x80079A70u 0x80079a70
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_contact_distance_values(uint32 first, uint32 second, const uint32 *native_first, const uint32 *native_second)
{
    sint32 difference[3];
    sint32 temporary;
    uint32 index;
    for (index = 0u; index < 3u; ++index)
    {
        uint32 a = (native_first ? native_first[index] : r_u32(first + 4u * index));
        uint32 b = (native_second ? native_second[index] : r_u32(second + 4u * index));
        difference[index] = (sint32)(a - b);
        if (difference[index] < 0)
            difference[index] = (sint32)(b - a);
    }
    if (difference[0] < difference[1])
    {
        temporary = difference[0];
        difference[0] = difference[1];
        difference[1] = temporary;
    }
    if (difference[0] < difference[2])
    {
        temporary = difference[0];
        difference[0] = difference[2];
        difference[2] = temporary;
    }
    temporary = (sint32)((uint32)difference[1] + (uint32)difference[2]);
    return (sint32)((uint32)difference[0] + (uint32)(temporary >> 2));
}

sint32 sub_80079A70(uint32 first, uint32 second)
{
    FUNCTION_MARKER(0x80079A70u, "SCUS_942.40");
    return sf_contact_distance_values(first, second, NULL, NULL);
}

sint32 sf_contact_distance_native(const uint32 first[3], const uint32 second[3])
{
    return sf_contact_distance_values(0, 0, first, second);
}

// FUNCTION_MARKER 0x8001D924u 0x8001d924
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_camera_angle_adjust_values(uint32 a1, uint32 *native_angles)
{
    uint32 camera, active, value;
    camera = r_u32(0x80115D84);
    (void)(native_angles ? native_angles[0] : r_u32(a1));
    (void)(native_angles ? native_angles[1] : r_u32(a1 + 4));
    (void)(native_angles ? native_angles[2] : r_u32(a1 + 8));
    (void)(native_angles ? native_angles[3] : r_u32(a1 + 12));
    active = r_u32(camera + 0xA90);
    value = r_u32(camera + 0xA98);
    if (active)
    {
        (void)r_u32(camera + 0xA9C);
        (void)r_u32(camera + 0xAA0);
        (void)r_u32(camera + 0xAA4);
    }
    {
        if (native_angles)
            native_angles[0] = value;
        else
            w_u32(a1, value);
    }
    return (sint32)value;
}

sint32 sub_8001D924(uint32 a1)
{
    FUNCTION_MARKER(0x8001D924, "SCUS_942.40");
    return sf_camera_angle_adjust_values(a1, NULL);
}

sint32 sf_camera_angle_adjust_native(uint32 angles[4])
{
    return sf_camera_angle_adjust_values(0, angles);
}

// FUNCTION_MARKER 0x8003E87Cu 0x8003e87c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_8003E87C(void)
{
    uint32 camera, object, slot, index, result;
    sint32 mode;
    FUNCTION_MARKER(0x8003E87Cu, "SCUS_942.40");
    camera = r_u32(0x80115D84u);
    mode = r_s16(0x801169EEu);
    object = r_u32(camera);
    result = camera;
    if (mode)
    {
        slot = 0x8011C138u;
        for (index = 0u; index < 36u; ++index)
        {
            if (r_u32(slot))
                sub_800C7BF8(object, slot);
            slot += 24u;
        }
        result = 0u;
        w_u16(0x801169EEu, 0u);
    }
    w_u32(0x80116674u, 0u);
    return result;
}

// FUNCTION_MARKER 0x80019630u 0x80019630
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80019630(sint32 angle, uint32 output)
{
    sint32 magnitude, remainder;
    FUNCTION_MARKER(0x80019630u, "SCUS_942.40");
    magnitude = angle < 0 ? (sint32)(0u - (uint32)angle) : angle;
    remainder = angle;
    if (magnitude >= 4097)
        sf_remainder_native(angle, 4096, &remainder);
    if (remainder >= 2049)
        remainder = (sint32)((uint32)remainder - 4096u);
    else if (remainder < -2048)
        remainder = (sint32)((uint32)remainder + 4096u);
    w_u32(output, (uint32)remainder);
    return remainder;
}

static sint32 sf_file_close_core_native(uint32 handle, uint32 *native_handle)
{
    uint32 descriptor;
    if (!handle && !native_handle)
        return 1;
    descriptor = native_handle ? *native_handle : r_u32(handle);
    if (!descriptor)
        return 1;
    if (r_u8(0x80116604) == 1)
    {
        uint32 active = r_u32(0x80116600);
        if (descriptor == active)
            sub_800DF6EC(1);
    }
    descriptor = native_handle ? *native_handle : r_u32(handle);
    sf_file_release_stream_native(descriptor);
    w_u32(descriptor + 4, 0xCACACACA);
    if (native_handle)
        *native_handle = 0;
    else
        w_u32(handle, 0);
    return 0;
}

sint32 sub_800DF3B0(uint32 handle)
{
    FUNCTION_MARKER(0x800DF3B0, "SCUS_942.40");
    return sf_file_close_core_native(handle, NULL);
}

sint32 sf_file_close_native(uint32 *handle)
{
    return sf_file_close_core_native(0, handle);
}

// FUNCTION_MARKER 0x80016994u 0x80016994
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80016994(void)
{
    FUNCTION_MARKER(0x80016994u, "SCUS_942.40");
    uint32 node = r_u32(0x80116990u);
    while (node)
    {
        uint32 timer = r_u32(node);
        uint32 remaining = r_u32(timer + 4u);
        uint32 next = r_u32(node + 8u);
        remaining -= 1u;
        w_u32(timer + 4u, remaining);
        if (!remaining)
        {
            uint32 callback = r_u32(timer);
            uint32 argument;
            w_u32(timer, 0);
            sub_800DE6E0(0x80116990u, node);
            argument = r_u32(timer + 8u);
            sf_timer_callback_native(callback, argument, node);
        }
        node = next;
    }
}

// FUNCTION_MARKER 0x80015B68u 0x80015b68
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80015B68(const char *filename, uint32 buffered)
{
    FUNCTION_MARKER(0x80015B68, "SCUS_942.40");
    if (filename != NULL)
    {
        if (sf_strcmp_cstr_guest_native(filename, 0x80102ACC) != 0)
        {
            sub_80015A00(filename, 0x8013D630, (uint8)buffered);
            sf_strcpy_cstr_guest_native(0x80102ACC, filename);
        }
    }
    else
        w_u8(0x80102ACC, 0);
}

// FUNCTION_MARKER 0x800D8DE8u 0x800d8de8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800D8DE8(uint32 records, uint32 flags)
{
    FUNCTION_MARKER(0x800D8DE8, "SCUS_942.40");
    if (!records)
        return 0;
    uint32 object = sub_800D8B9C(records, 0, flags);
    if (!(flags & 0x01000000))
        sub_800D8ED0(object, records);
    w_u32(object + 32, records);
    return object;
}

// FUNCTION_MARKER 0x800C610Cu 0x800c610c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C610C(uint32 position)
{
    FUNCTION_MARKER(0x800C610C, "SCUS_942.40");
    sint32 minute = r_u8(position);
    sint32 second = r_u8(position + 1);
    minute = 10 * (minute >> 4) + (minute & 15);
    second = 10 * (second >> 4) + (second & 15);
    sint32 frame = r_u8(position + 2);
    frame = 10 * (frame >> 4) + (frame & 15);
    return 75 * (60 * minute + second) + frame - 150;
}

sint32 sub_800DF32C(uint32 a1)
{
    uint32 location;
    FUNCTION_MARKER(0x800DF32Cu, "SCUS_942.40");
    if (a1 == 0u)
        return 1;
    if ((sint32)r_u32(a1 + 8u) < 0)
        return 4;
    if (r_u8(0x80116604) == 1u)
        (void)sub_800DF6EC(0);
    // snapshot all four location bytes before overwriting the current position
    location = (uint32)r_u8(a1) | ((uint32)r_u8(a1 + 1u) << 8) | ((uint32)r_u8(a1 + 2u) << 16) | ((uint32)r_u8(a1 + 3u) << 24);
    w_u8(a1 + 12u, (uint8)location);
    w_u8(a1 + 13u, (uint8)(location >> 8));
    w_u8(a1 + 14u, (uint8)(location >> 16));
    w_u8(a1 + 15u, (uint8)(location >> 24));
    location = r_u32(a1 + 4u);
    w_u32(a1 + 16u, location);
    return sub_800DEDB4(a1);
}

// FUNCTION_MARKER 0x80018F3Cu 0x80018f3c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80018F3C(sint32 owner, uint32 output)
{
    uint32 format;
    FUNCTION_MARKER(0x80018F3Cu, "SCUS_942.40");
    format = r_u32((uint32)owner + 4u);
    switch (format)
    {
        case 0:
            sub_80019550((uint32)owner, output);
            break;
        case 1:
            sub_80019580((uint32)owner, output);
            break;
        case 2:
            sub_800195D8((uint32)owner, output);
            break;
        default:
            return 0;
    }
    return 1;
}

static sint32 sf_archive_open_output(uint32 filename, const char *native_filename, sint32 mode, uint32 output, uint32 *native_output)
{
    uint32 handle;
    sint32 result;
    if ((!native_filename && (!filename || filename == 0x80116624)) || (!output && !native_output))
        return 1;
    result = native_filename ? sf_file_open_text_output_native(native_filename, &handle)
                             : sf_file_open_native(filename, &handle);
    if (result)
        return result;
    return native_output ? sf_archive_load_native(handle, native_output, 0, 0)
                         : sub_800DF83C(handle, mode, output, 0, 0);
}

sint32 sub_800DFB74(uint32 filename, sint32 unused, uint32 output)
{
    FUNCTION_MARKER(0x800DFB74, "SCUS_942.40");
    return sf_archive_open_output(filename, NULL, unused, output, NULL);
}

sint32 sf_archive_open_native(uint32 filename, sint32 mode, uint32 *output)
{
    return sf_archive_open_output(filename, NULL, mode, 0, output);
}

sint32 sf_archive_open_text_native(const char *filename, sint32 mode, uint32 *output)
{
    return sf_archive_open_output(0, filename, mode, 0, output);
}

// FUNCTION_MARKER 0x800DED2Cu 0x800ded2c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800DED2C(void)
{
    FUNCTION_MARKER(0x800DED2Cu, "SCUS_942.40");
    if (!r_u8(0x80116620u))
    {
        w_u8(0x80116620u, 1);
        for (sint32 offset = 0x50; offset >= 0; offset -= 0x14)
            w_u32(0x80125264u + (uint32)offset, 0xCACACACAu);
    }
    for (uint32 index = 0; index < 5; ++index)
    {
        uint32 slot = 0x80125260u + index * 0x14u;
        if (r_u32(slot + 4u) == 0xCACACACAu)
        {
            w_u32(slot + 4u, 0);
            return slot;
        }
    }
    return 0;
}

// FUNCTION_MARKER 0x80029E70u 0x80029e70
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80029E70(void)
{
    FUNCTION_MARKER(0x80029E70u, "SCUS_942.40");
    sub_8002A3F4(0u);
    sub_8002D2C8(0u);
    sub_8002D2D8(0u);
    sub_8002D2E8(0u);
    sub_8002D56C(0u);
    sub_8002D57C(0u);
    w_u8(0x80116B70u, 1u);
    w_u32(0x80116640u, 0u);
    sub_80029E48(0x8010B694u);
    sub_80029E48(0x8010B6D4u);
    return sub_80029E48(0x8010B714u);
}

// FUNCTION_MARKER 0x800398A8u 0x800398a8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800398A8(uint32 state, sint16 x, sint16 y)
{
    uint32 dx, dy, index, offset, record, first, second;
    sint32 result, count;
    FUNCTION_MARKER(0x800398A8u, "SCUS_942.40");
    dx = (uint32)(sint32)x - (uint32)(sint32)r_s16(state);
    result = r_s16(state + 2u);
    count = r_s32(state + 4u);
    dy = (uint32)(sint32)y - (uint32)result;
    if (count > 0)
    {
        index = 0u;
        offset = 0u;
        do
        {
            record = r_u32(state + 8u) + offset;
            ++index;
            first = r_u16(record + 4u);
            second = r_u16(record + 6u);
            w_u16(record + 4u, first + dx);
            w_u16(record + 6u, second + dy);
            count = r_s32(state + 4u);
            result = (sint32)index < count;
            offset += 44u;
        } while (result != 0);
    }
    w_u16(state, (uint16)x);
    w_u16(state + 2u, (uint16)y);
    return result;
}

void sf_spatial_distance_native(const uint32 first[3], const uint32 second[3], uint32 *distance)
{
    uint32 left = first[0];
    uint32 right = second[0];
    uint32 dx = left - right;
    left = first[1];
    right = second[1];
    uint32 dy = left - right;
    left = first[2];
    right = second[2];
    *distance = sf_spatial_distance_components(dx, dy, left - right);
}

void sf_spatial_distance_guest_native(uint32 first, uint32 second, uint32 *distance)
{
    uint32 left = r_u32(first);
    uint32 right = r_u32(second);
    uint32 dx = left - right;
    left = r_u32(first + 4u);
    right = r_u32(second + 4u);
    uint32 dy = left - right;
    left = r_u32(first + 8u);
    right = r_u32(second + 8u);
    *distance = sf_spatial_distance_components(dx, dy, left - right);
}

void sf_spatial_distance_guest_vector_native(uint32 first, const uint32 second[3], uint32 *distance)
{
    uint32 left = r_u32(first);
    uint32 right = second[0];
    uint32 dx = left - right;
    left = r_u32(first + 4u);
    right = second[1];
    uint32 dy = left - right;
    left = r_u32(first + 8u);
    right = second[2];
    *distance = sf_spatial_distance_components(dx, dy, left - right);
}
