#include "game_draft.h"
#include "batch.h"

/* TODO Resolve exact missing SDK declarations and adapters */

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8006C12Cu 0x8006c12c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8006C12C(uint8 enabled)
{
    FUNCTION_MARKER(0x8006C12Cu, "SCUS_942.40");
    if (r_u32(0x8011680Cu) != 0xFFFFFFFFu)
    {
        sint32 channel = r_s32(0x80116810u);
        sint32 voice = r_s32(0x80116814u);
        sub_8006BE10(channel, voice);
    }
    sub_800C0A78(enabled);
    return sub_800C1B54(enabled);
}

static void sf_project_world_core_native(uint32 input, const uint32 *native_input, uint32 output, uint32 *native_output)
{
    sint32 y = native_input ? (sint32)native_input[1] : r_s32(input + 4);
    uint32 x = native_input ? native_input[0] : r_u32(input);
    if (y == (-2147483647 - 1))
        sf_native_arithmetic_exception(0x800C6EAC, 0x800C6EB4);
    uint32 xy = ((0u - (uint32)y) << 16) | (x & 0xFFFF);
    sf_gte_write_data(0, xy);
    uint32 z = native_input ? native_input[2] : r_u32(input + 8);
    sf_gte_write_data(1, z);
    sf_gte_execute(0x180001);
    sint32 screen = sf_gte_read_data(14);
    uint32 depth = sf_gte_read_data(19);
    if (native_output)
    {
        native_output[2] = depth;
        native_output[1] = (uint32) - (screen >> 16);
        native_output[0] = (uint32)(sint32)(sint16)screen;
    }
    else
    {
        w_u32(output + 8, depth);
        w_u32(output + 4, -(screen >> 16));
        w_u32(output, (sint16)screen);
    }
}

void sub_800C6EAC(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800C6EAC, "SCUS_942.40");
    sf_project_world_core_native(input, NULL, output, NULL);
}

void sf_project_world_native(const uint32 position[3], uint32 output[3])
{
    sf_project_world_core_native(0, position, 0, output);
}

void sf_project_world_guest_native(uint32 position, uint32 output[3])
{
    sf_project_world_core_native(position, NULL, 0, output);
}

sint32 sub_800C64C0(uint8 command, sint32 sector)
{
    FUNCTION_MARKER(0x800C64C0, "SCUS_942.40");
    uint8 position[4];
    sf_sector_position_native((uint32)sector, position);
    // define the original command's unproduced fourth position byte
    position[3] = 0;
    w_u32(0x80116424, 0);
    w_u16(0x80116438, 0);
    sf_audio_transport_command_native(command, position);
    w_u32(0x80116430, 0);
    w_u32(0x8011642C, 1);
    return 1;
}

// FUNCTION_MARKER 0x800CB1FCu 0x800cb1fc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sf_graphics_buffer_commit_native(uint32 idle_result)
{
    uint32 pending, first, second, base;
    pending = r_u32(0x801164AC);
    if (!pending)
        return idle_result;
    first = r_u32(0x801164A4);
    second = r_u32(0x801164A8);
    base = r_u32(0x801168B8);
    w_u32(0x801164AC, 0);
    first += pending;
    second += pending;
    w_u32(0x801168BC, base + first);
    w_u32(0x801164A4, first);
    w_u32(0x801164A8, second);
    return sub_800E5000(0);
}

uint32 sub_800CB1FC(void)
{
    FUNCTION_MARKER(0x800CB1FC, "SCUS_942.40");
    return sf_graphics_buffer_commit_native(0);
}

// FUNCTION_MARKER 0x800DCB1Cu 0x800dcb1c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DCB1C(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DCB1C, "SCUS_942.40");
    MATRIX matrix;
    sf_relative_rotation_guest_native(first, second, &matrix);
    w_u32(output, (sint32)matrix.m[0][1]);
    w_u32(output + 4, (sint32)matrix.m[1][1]);
    w_u32(output + 8, (sint32)matrix.m[2][1]);
    return 0;
}

// FUNCTION_MARKER 0x80049DCCu 0x80049dcc
void sub_80049DCC(void)
{
    uint32 node, body, descriptor;
    FUNCTION_MARKER(0x80049DCCu, "SCUS_942.40");
    node = r_u32(0x80115FD4u);
    while (node)
    {
        descriptor = r_u32(node + 16u);
        body = r_u32(node + 12u);
        if (descriptor)
            sub_8004A55C(node, body);
        node = r_u32(body + 420u);
    }
}

// FUNCTION_MARKER 0x800E1244u 0x800e1244
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800E1244(uint32 a1, sint32 a2, uint32 a3)
{
    sint32 normalized[3];
    FUNCTION_MARKER(0x800E1244, "SCUS_942.40");
    sf_vector_normalize_guest_output_native(a1, normalized);
    sf_direction_twisted_basis_native(normalized, a2, a3);
    return 1;
}

// FUNCTION_MARKER 0x8008B564u 0x8008b564
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8008B564(void)
{
    FUNCTION_MARKER(0x8008B564, "SCUS_942.40");
    uint32 actor = r_u32(0x80116B9C);
    uint32 enabled;
    if (actor)
        sub_8008B3B4(actor);
    enabled = r_u32(0x80128DE8) > 0x80000000;
    if (enabled)
        return sf_geometry_flip_model(0x80128DC0, 1);
    return enabled;
}

// FUNCTION_MARKER 0x80063B10u 0x80063b10
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80063B10(sint32 a1)
{
    uint32 value;
    FUNCTION_MARKER(0x80063B10u, "SCUS_942.40");
    value = (uint32)sub_80076380();
    if (r_u8((uint32)a1 + 11u) & 0x20u)
        value <<= 1;
    return (sint16)value;
}

// FUNCTION_MARKER 0x800173A0u 0x800173a0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800173A0(uint32 flag_address, uint32 context_slot)
{
    FUNCTION_MARKER(0x800173A0u, "SCUS_942.40");
    uint32 flag = r_u8(flag_address);
    uint32 context = r_u32(context_slot);
    if (flag)
    {
        sub_800CB570(context);
        sub_800CB580(context, r_u32(0x80116A60u) + 4u);
    }
}

// FUNCTION_MARKER 0x80073D88u 0x80073d88
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80073D88(sint32 a1, sint32 a2, sint32 a3, sint8 a4, sint8 a9)
{
    FUNCTION_MARKER(0x80073D88u, "SCUS_942.40");
    uint32 model;
    uint8 flags;
    if (a4)
    {
        model = r_u32((uint32)a1 + 8u);
        flags = r_u8(model + 11u);
        w_u8(model + 11u, flags | 2u);
    }
    if (a9)
    {
        model = r_u32((uint32)a1 + 8u);
        flags = r_u8(model + 11u);
        w_u8(model + 11u, flags | 4u);
    }
    return 1;
}

// FUNCTION_MARKER 0x800C7B20u 0x800c7b20
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C7B20(uint32 owner, uint32 object)
{
    FUNCTION_MARKER(0x800C7B20, "SCUS_942.40");
    if (r_s32(owner + 20) > 0)
        w_u32(object + 40, 0);
    else
    {
        uint32 node = sub_800DE5E0(owner + 144, object);
        w_u32(object + 40, node);
    }
    return 0;
}

// FUNCTION_MARKER 0x8006C7CCu 0x8006c7cc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8006C7CC(void)
{
    FUNCTION_MARKER(0x8006C7CCu, "SCUS_942.40");
    sub_800C6058();
    sub_800C5ED4();
    sub_80082EC0();
    w_u32(0x80128DA0u, 0xFFFFFFFFu);
    w_u16(0x80128DA8u, 0xFFFFu);
    w_u16(0x80128DA4u, 0xFFFFu);
    w_u16(0x80128DA6u, 0xFFFFu);
    return -1;
}

// FUNCTION_MARKER 0x800CCC8Cu 0x800ccc8c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CCC8C(uint32 object, sint32 ticks, uint32 colour)
{
    FUNCTION_MARKER(0x800CCC8C, "SCUS_942.40");
    sub_800CCC08(object, ticks);
    uint32 metadata = r_u32(object + 16);
    w_u32(metadata + 28, colour & 0xFFFFFF);
    return metadata;
}

// FUNCTION_MARKER 0x80040154u 0x80040154
void sub_80040154(sint16 a1, sint16 a2, sint32 a3)
{
    FUNCTION_MARKER(0x80040154, "SCUS_942.40");
    w_u32(0x8011669C, (uint32)(sint32)a1);
    w_u32(0x801166A0, (uint32)(sint32)a2);
    w_u32(0x801166A4, (uint32)a3);
    sub_80016834(0x800212E4, 20, 0x80040128, 0);
}

// FUNCTION_MARKER 0x80034734u 0x80034734
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80034734(sint32 mode)
{
    uint32 index, record;
    FUNCTION_MARKER(0x80034734u, "SCUS_942.40");
    record = 0x80128F68u + 384u * (uint32)mode;
    for (index = 9u; index < 16u; ++index)
    {
        w_u32(record, 0u);
        w_u32(record + 4u, 0u);
        w_u8(record + 8u, 0u);
        w_u32(record + 12u, 0u);
        w_u16(record + 20u, 0u);
        record += 24u;
    }
    return 0;
}

uint32 sub_80084DD0(uint8 window, uint8 red, uint8 green, uint8 blue)
{
    uint32 result;
    FUNCTION_MARKER(0x80084DD0, "SCUS_942.40");
    result = window < 7 ? 0x80120EF8 + 20 * window : 0;
    if (result != 0)
    {
        w_u8(result + 4, red);
        w_u8(result + 5, green);
        w_u8(result + 6, blue);
    }
    return result;
}

// FUNCTION_MARKER 0x800CB6DCu 0x800cb6dc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CB6DC(uint32 object, sint32 identity)
{
    FUNCTION_MARKER(0x800CB6DC, "SCUS_942.40");
    uint32 node = r_u32(object + 32);
    while (node)
    {
        uint32 payload = r_u32(node);
        if (identity < 0 || r_s16(payload + 4) == identity)
            return payload;
        node = r_u32(node + 8);
    }
    return 0;
}

// FUNCTION_MARKER 0x800C3A8Cu 0x800c3a8c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C3A8C(sint16 stereo)
{
    FUNCTION_MARKER(0x800C3A8C, "SCUS_942.40");
    w_u16(0x801163C0, stereo);
    if (stereo == 1)
        sub_800FDB84();
    else
        sub_800FDB74();
    return 1;
}

// FUNCTION_MARKER 0x800C2EE0u 0x800c2ee0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800C2EE0(sint32 identity)
{
    FUNCTION_MARKER(0x800C2EE0, "SCUS_942.40");
    for (uint32 index = 0; index < 16; ++index)
    {
        uint32 resource = r_u32(0x801311B0 + index * 4);
        if (resource && r_s32(resource) == identity)
            return resource;
    }
    return 0;
}

// FUNCTION_MARKER 0x800E0D14u 0x800e0d14
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800E0D14(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0D14u, "SCUS_942.40");
    sint32 x = r_s32(vector);
    sint32 z = r_s32(vector + 8u);
    w_u32(output, ratan2(x, z));
    return 0;
}

static sint32 sf_effect_velocity_values(uint32 a1, const uint32 *velocity, sint32 a2, sint32 a3)
{
    uint32 coordinate, result;
    sint32 half = a2 >> 1;
    coordinate = (velocity ? velocity[0] : r_u32(a1));
    w_u32(0x8011CE78, coordinate - (uint32)half);
    coordinate = (velocity ? velocity[1] : r_u32(a1 + 4));
    w_u32(0x8011CE7C, coordinate - (uint32)half);
    coordinate = (velocity ? velocity[2] : r_u32(a1 + 8));
    w_u32(0x80116724, a2 >> 8);
    w_u32(0x80116728, a3);
    result = coordinate - (uint32)half;
    w_u32(0x8011CE80, result);
    return (sint32)result;
}

sint32 sub_8004C70C(uint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x8004C70Cu, "SCUS_942.40");
    return sf_effect_velocity_values(a1, NULL, a2, a3);
}

void sf_effect_velocity_native(const uint32 velocity[4], sint32 spread, sint32 mode)
{
    sf_effect_velocity_values(0, velocity, spread, mode);
}

sint32 sub_80016A14(sint32 identity)
{
    uint32 actor;
    FUNCTION_MARKER(0x80016A14u, "SCUS_942.40");
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    if (actor == 0u)
        return 0;
    return r_u32(actor + 12u) != 0u;
}

// FUNCTION_MARKER 0x800DE5A0u 0x800de5a0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DE5A0(uint32 head, uint32 target, sint32 value)
{
    FUNCTION_MARKER(0x800DE5A0, "SCUS_942.40");
    uint32 node = r_u32(head);
    while (node)
    {
        if (node == target)
            return 1;
        if (r_u32(node) == (uint32)value)
            return 1;
        node = r_u32(node + 8);
    }
    return 0;
}

// FUNCTION_MARKER 0x800CDA34u 0x800cda34
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CDA34(uint32 callback)
{
    FUNCTION_MARKER(0x800CDA34, "SCUS_942.40");
    sub_800C8A9C(0x800CD824, 0, callback);
    return sub_800CD90C(callback);
}

// FUNCTION_MARKER 0x8004C354u 0x8004c354
static uint32 sf_effect_origin_values(uint32 a1, const uint32 *position)
{
    uint32 x, y, z, fourth;
    w_u32(0x80116714u, 0u);
    x = (position ? position[0] : r_u32(a1));
    y = (position ? position[1] : r_u32(a1 + 4u));
    z = (position ? position[2] : r_u32(a1 + 8u));
    w_u32(0x8011CE48u, x);
    w_u32(0x8011CE4Cu, y);
    w_u32(0x8011CE50u, z);
    fourth = (position ? position[3] : r_u32(a1 + 12u));
    w_u32(0x8011CE54u, fourth);
    return fourth;
}

sint32 sub_8004C354(uint32 a1)
{
    FUNCTION_MARKER(0x8004C354u, "SCUS_942.40");
    return (sint32)sf_effect_origin_values(a1, NULL);
}

uint32 sf_effect_origin_native(const uint32 position[4])
{
    return sf_effect_origin_values(0, position);
}

// FUNCTION_MARKER 0x800DC3D0u 0x800dc3d0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DC3D0(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x800DC3D0u, "SCUS_942.40");
    uint32 parent = r_u32((uint32)a1 + 32u);
    uint32 reference = 0u;
    if (parent)
        reference = r_u32(parent + 32u);
    return sub_800DC40C((uint32)a1, reference, a2);
}

// FUNCTION_MARKER 0x800EFC84u 0x800efc84
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800EFC84(void)
{
    FUNCTION_MARKER(0x800EFC84u, "SCUS_942.40");
    int result;

    result = sub_800ED598((*SF_DRAFT_PTR(uint32, 0x80115010u)));
    (*SF_DRAFT_PTR(uint32, 0x8011500Cu)) = 0;
    return result;
}

// FUNCTION_MARKER 0x80028F04u 0x80028f04
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80028F04(uint32 state, sint32 value)
{
    FUNCTION_MARKER(0x80028F04u, "SCUS_942.40");
    uint32 count = r_u8(state);
    uint32 capacity = r_u8(state + 1u);
    if (count < capacity)
    {
        uint32 storage = r_u32(state + 4u);
        w_u8(state, count + 1u);
        w_u32(storage + (count << 2), (uint32)value);
    }
    return 1;
}

// FUNCTION_MARKER 0x800223E0u 0x800223e0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800223E0(uint32 entity, sint32 scale, uint8 enabled)
{
    uint32 body;
    FUNCTION_MARKER(0x800223E0u, "SCUS_942.40");
    if (!entity)
        return 0;
    body = r_u32(entity + 12u);
    if (!body)
        return 0;
    w_u32(body + 260u, (uint32)scale);
    body = r_u32(entity + 12u);
    w_u8(body + 257u, enabled);
    return 1;
}

void sf_vector_heading_native(const uint32 vector[3], sint32 *heading)
{
    sint32 x, z;
    x = (sint32)vector[0];
    z = (sint32)vector[2];
    *heading = sub_800EC124(x, z);
}

void sf_vector_heading_guest_native(uint32 vector, sint32 *heading)
{
    sint32 x = r_s32(vector);
    sint32 z = r_s32(vector + 8);
    *heading = ratan2(x, z);
}

void sf_model_column1_native(uint32 first, uint32 second, sint32 output[3])
{
    MATRIX matrix;
    sf_relative_rotation_guest_native(first, second, &matrix);
    output[0] = matrix.m[0][1];
    output[1] = matrix.m[1][1];
    output[2] = matrix.m[2][1];
}
