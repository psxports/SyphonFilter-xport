#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
sint32 sub_80031858(uint32 actor);

sint32 sub_80045C04(sint32 entity)
{
    uint32 record = (uint32)entity;
    uint32 row, kind, flags, descriptor, object, model, parameter, root, count, context;
    sint32 index, identity;
    FUNCTION_MARKER(0x80045C04, "SCUS_942.40");
    identity = r_s16(record + 2);
    row = r_u32(0x80115CCC) + 76 * (uint32)identity;
    kind = r_u8(row + 36);
    if (kind)
        descriptor = 0x8010C384 + 32 * kind;
    else
    {
        flags = r_u32(row + 36) & 0x3000;
        descriptor = flags == 0x1000 ? 0x8010C5E4 : flags == 0x2000 ? 0x8010C604 : 0x8010C384;
    }
    for (index = 30; index >= 0; --index)
        if (r_u32(0x8012B828 + 4 * (uint32)index) == record)
            break;
    if (index < 0)
        object = (uint32)sub_80045B10(entity, 0);
    else
        object = r_u32(0x80127CE8 + 4 * (uint32)index);
    if (r_u32(descriptor + 4))
    {
        w_u32(object + 24, 0);
        w_u8(object + 9, 17);
        w_u32(object + 24, r_u32(record + 8));
        model = r_u32(record + 8);
        kind = r_u8(record + 34);
        parameter = r_u32(model + 24);
        w_u32(object + 12, r_u32(parameter + (kind == 8 ? 16 : 32)));
        w_u32(object + 16, r_u32(descriptor + 4));
        identity = r_s16(record + 2);
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        kind = r_u8(row + 36);
        if (!kind)
        {
            flags = r_u32(row + 36) & 0x3000;
            kind = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
        }
        root = r_u32(0x80115D84);
        w_u16(object + 22, (uint16)kind);
        return sub_800C818C(r_s32(root), (sint32)object);
    }
    count = r_u32(0x80115FC0);
    root = r_u32(0x80115D84);
    w_u32(object + 12, 0);
    w_u32(0x8012B828 + 4 * count, 0xFFFFFFFF);
    context = r_u32(root);
    w_u32(0x80115FC0, count - 1);
    return sub_800C8218((sint32)context, object);
}

sint32 sub_80032784(uint32 actor, uint32 control, sint32 kind, uint8 initial)
{
    uint32 flags, now;
    sint32 offset;
    FUNCTION_MARKER(0x80032784u, "SCUS_942.40");
    if (!control)
    {
        control = sub_800DE414(216);
        if (!control)
            sub_800DDC34(1, 0, 0x80011434u, 1345);
    }
    w_u32(actor + 20u, control);
    for (offset = 80; offset >= 52; offset -= 2)
        w_u16(control + (uint32)offset, 0);
    w_u32(control + 48u, 0x8010BA1Au + 54u * (uint32)kind);
    switch (kind)
    {
        case 1:
        case 2:
            w_u32(control + 8u, 0x80030DA8u);
            w_u32(control + 12u, 0x80030EECu);
            w_u32(control + 16u, 0x80030FA4u);
            w_u32(control + 20u, 0x8003129Cu);
            w_u32(control + 24u, 0x80031488u);
            w_u32(control + 28u, 0);
            break;
        case 3:
            w_u32(control + 8u, 0x80030DA8u);
            w_u32(control + 12u, 0x80030FA4u);
            w_u32(control + 16u, 0x8003129Cu);
            w_u32(control + 20u, 0x80031488u);
            w_u32(control + 24u, 0x80031858u);
            w_u32(control + 28u, 0);
            break;
        case 0:
            w_u32(control + 8u, 0);
            break;
    }
    w_u32(control + 172u, initial);
    w_u32(control + 176u, initial);
    w_u32(control + 168u, 0x80000000u);
    flags = r_u32(control + 4u);
    now = r_u32(0x80116A88u);
    w_u16(control + 82u, 0);
    w_u16(control + 84u, 0);
    w_u16(control + 86u, 0);
    w_u32(control + 164u, 0);
    w_u16(control + 96u, 0);
    w_u16(control + 2u, 0);
    w_u32(control + 212u, 0);
    w_u32(control + 192u, 0);
    w_u32(control + 4u, flags & 0xFFFFFFF5u);
    flags = r_u32(control + 4u);
    w_u16(control, 0xFFFF);
    w_u16(control + 188u, 0xFFFF);
    w_u16(control + 90u, 0xFFFF);
    w_u16(control + 94u, 0xFFFF);
    w_u16(control + 92u, 0xFFFF);
    w_u32(control + 204u, now);
    w_u32(control + 208u, now);
    w_u32(control + 4u, flags | 1u);
    return -1;
}

static uint32 sf_39410_button_mask(uint32 address, uint32 bit)
{
    uint32 adjusted = bit + 8u * (address & 3u);
    uint32 word = (address & ~3u) + 4u * (uint32)((sint32)adjusted >> 5);
    return r_u32(word) & (1u << (adjusted & 31u));
}

sint32 sub_80039410(uint32 state)
{
    uint32 pad, previous, buttons, first, second, index, active;
    sint32 direction;
    FUNCTION_MARKER(0x80039410u, "SCUS_942.40");
    sub_800D84E8(&pad, 0u);
    previous = r_u16(0x80115EDEu);
    buttons = r_u16(pad + 4u);
    direction = 0;
    if (previous != buttons)
    {
        first = sf_39410_button_mask(pad + 4u, r_u32(state + 40u));
        second = sf_39410_button_mask(pad + 4u, r_u32(state + 44u));
        if ((uint8)first != 0u)
        {
            if ((uint8)second == 0u)
                direction = -1;
        }
        else if ((uint8)second != 0u)
            direction = 1;
        w_u16(0x80115EDEu, r_u16(pad + 4u));
    }
    for (index = 0u; index < 9u; ++index)
    {
        if (r_u32(0x8010BAF4u + 4u * index) == 8u)
            break;
    }
    active = 0u;
    if (index < 9u && sf_39410_button_mask(pad + 4u, index) != 0u && sf_39410_button_mask(pad + 4u, 11u) == 0u && r_u8(pad) != 255u)
        active = 1u;
    sub_800405F4(active, direction);
    return 1;
}

static sint32 sf_model_direction_basis_values(uint32 model, uint32 *native_model, uint32 reference, const sint32 forward[3], const sint32 right[3], uint32 twist)
{
    VECTOR forward_vector;
    forward_vector.vx = forward[0];
    forward_vector.vy = forward[1];
    forward_vector.vz = forward[2];
    VECTOR right_vector;
    right_vector.vx = right[0];
    right_vector.vy = right[1];
    right_vector.vz = right[2];
    VECTOR up;
    OuterProduct12(&forward_vector, &right_vector, &up);
    MATRIX basis;
    basis.m[0][0] = (sint16)(uint16)right[0];
    basis.m[1][0] = (sint16)(uint16)right[1];
    basis.m[2][0] = (sint16)(uint16)right[2];
    basis.m[0][1] = (sint16)(uint16)up.vx;
    basis.m[1][1] = (sint16)(uint16)up.vy;
    basis.m[2][1] = (sint16)(uint16)up.vz;
    basis.m[0][2] = (sint16)(uint16)forward[0];
    basis.m[1][2] = (sint16)(uint16)forward[1];
    basis.m[2][2] = (sint16)(uint16)forward[2];
    if (twist)
    {
        SVECTOR angles;
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = (sint16)(uint16)(0 - twist);
        MATRIX rotation;
        RotMatrixYXZ(&angles, &rotation);
        rotation.m[0][1] = (sint16)(uint16)(0 - (uint32)(uint16)rotation.m[0][1]);
        rotation.m[1][0] = (sint16)(uint16)(0 - (uint32)(uint16)rotation.m[1][0]);
        rotation.m[1][2] = (sint16)(uint16)(0 - (uint32)(uint16)rotation.m[1][2]);
        rotation.m[2][1] = (sint16)(uint16)(0 - (uint32)(uint16)rotation.m[2][1]);
        /* padding is discarded by the GTE rotation and vertex registers */
        ((uint8 *)&basis)[18] = 0;
        ((uint8 *)&basis)[19] = 0;
        ((uint8 *)&rotation)[18] = 0;
        ((uint8 *)&rotation)[19] = 0;
        MulMatrix0(&basis, &rotation, &basis);
    }
    uint16 coefficients[9];
    for (uint32 row = 0; row < 3; ++row)
        for (uint32 column = 0; column < 3; ++column)
            coefficients[3 * row + column] = (uint16)basis.m[row][column];
    return native_model ? sf_local_model_rotation_native(native_model, reference, coefficients) : sf_model_rotation_native(model, reference, coefficients);
}

sint32 sf_model_direction_basis_native(uint32 model, uint32 reference, const sint32 forward[3], const sint32 right[3], uint32 twist)
{
    return sf_model_direction_basis_values(model, NULL, reference, forward, right, twist);
}

static sint32 sf_model_direction_normalized(uint32 model, uint32 *native_model, uint32 reference, const sint32 forward[3], uint32 twist)
{
    sint32 right[3];
    right[0] = forward[2];
    right[1] = 0;
    right[2] = 0 - (uint32)forward[0];
    if (!right[0] && !right[2])
        right[2] = 4096;
    sf_vector_normalize_native(right);
    return sf_model_direction_basis_values(model, native_model, reference, forward, right, twist);
}

uint32 sf_model_direction_native(uint32 model, uint32 relative, const uint32 direction[3], uint32 twist)
{
    if (!model || !direction)
        return 1;
    if (!direction[0] && !direction[1] && !direction[2])
        return 1;
    sint32 forward[3];
    forward[0] = direction[0];
    forward[1] = direction[1];
    forward[2] = direction[2];
    sf_vector_normalize_native(forward);
    return sf_model_direction_normalized(model, NULL, relative, forward, twist);
}

sint32 sf_local_transform_set_direction_native(uint32 transform[9], uint32 reference, const uint32 direction[3], sint32 twist)
{
    sint32 forward[3];
    if (!transform || !direction || (!direction[0] && !direction[1] && !direction[2]))
        return 1;
    forward[0] = (sint32)direction[0];
    forward[1] = (sint32)direction[1];
    forward[2] = (sint32)direction[2];
    sf_vector_normalize_native(forward);
    return sf_model_direction_normalized(0, transform, reference, forward, (uint32)twist);
}

sint32 sub_800DD0DC(uint32 model, uint32 reference, uint32 direction, uint32 twist)
{
    FUNCTION_MARKER(0x800DD0DC, "SCUS_942.40");
    if (!model || !direction)
        return 1;
    if (!r_u32(direction) && !r_u32(direction + 4) && !r_u32(direction + 8))
        return 1;
    sint32 forward[3];
    sf_vector_normalize_guest_output_native(direction, forward);
    return sf_model_direction_normalized(model, NULL, reference, forward, twist);
}

sint32 sub_8001FB0C(uint32 a1)
{
    uint32 entity, transform, base_x, base_y, base_z;
    uint32 target_x, target_y, target_z;
    uint32 rotation[3], delta[3];
    uint32 has_base_vector, has_rotation, has_target, facing;
    FUNCTION_MARKER(0x8001FB0Cu, "SCUS_942.40");
    if (r_u32(a1 + 0xBD4u))
    {
        facing = r_u32(a1 + 0xBDCu);
        /* retain reads without the original saved-register overwrite */
        (void)r_u32(a1 + 0xBE0u);
        (void)r_u32(a1 + 0xBE4u);
        (void)r_u32(a1 + 0xBE8u);
    }
    else
        facing = r_u32(a1 + 0xBDCu);
    entity = r_u32(a1);
    sub_800CAD98(entity, facing);
    entity = r_u32(a1);
    has_base_vector = r_u32(a1 + 0x1B4u);
    transform = r_u32(entity);
    base_x = r_u32(a1 + 0x1BCu);
    if (has_base_vector)
    {
        base_y = r_u32(a1 + 0x1C0u);
        base_z = r_u32(a1 + 0x1C4u);
        (void)r_u32(a1 + 0x1C8u);
    }
    has_rotation = r_u32(a1 + 0x580u);
    rotation[0] = r_u32(a1 + 0x588u);
    if (has_rotation)
    {
        rotation[1] = r_u32(a1 + 0x58Cu);
        rotation[2] = r_u32(a1 + 0x590u);
        (void)r_u32(a1 + 0x594u);
    }
    else
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001FB0C: model position requires a vector record\n"));
        abort();
    }
    sf_model_set_position_native(transform, 0u, rotation);
    has_target = r_u32(a1 + 0x43Cu);
    target_x = r_u32(a1 + 0x444u);
    if (has_target)
    {
        target_y = r_u32(a1 + 0x448u);
        target_z = r_u32(a1 + 0x44Cu);
        (void)r_u32(a1 + 0x450u);
    }
    else
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001FB0C: target requires a vector record\n"));
        abort();
    }
    delta[0] = target_x - base_x;
    if (!has_base_vector)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001FB0C: base position requires a vector record\n"));
        abort();
    }
    delta[1] = target_y - base_y;
    delta[2] = target_z - base_z;
    sf_model_direction_native(transform, 0u, delta, 0u);
    sub_8001F1B8();
    sub_80022120();
    return 1;
}

sint32 sub_800DB9E0(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DB9E0, "SCUS_942.40");
    if (first == second)
    {
        for (uint32 offset = 0; offset < 18; offset += 2)
            w_u16(output + offset, r_u16(0x8010E1EC + offset));
    }
    else if (!second)
    {
        for (uint32 offset = 0; offset < 18; offset += 2)
            w_u16(output + offset, r_u16(first + offset));
    }
    else if (!first)
    {
        MATRIX *source = (MATRIX *)psx_addr(second, 18);
        MATRIX *destination = (MATRIX *)psx_addr(output, 18);
        if (!source || !destination)
            abort();
        TransposeMatrix(source, destination);
        w_u32(output + 20, r_u32(second + 20));
        w_u32(output + 24, r_u32(second + 24));
        w_u32(output + 28, r_u32(second + 28));
    }
    else
    {
        MATRIX transpose;
        MATRIX *source = (MATRIX *)psx_addr(second, 18);
        if (!source)
            abort();
        TransposeMatrix(source, &transpose);
        transpose.t[0] = r_u32(second + 20);
        transpose.t[1] = r_u32(second + 24);
        transpose.t[2] = r_u32(second + 28);
        /* padding is discarded by the GTE rotation register */
        ((uint8 *)&transpose)[18] = 0;
        ((uint8 *)&transpose)[19] = 0;
        MATRIX *right = (MATRIX *)psx_addr(first, 20);
        MATRIX *destination = (MATRIX *)psx_addr(output, 20);
        if (!right || !destination)
            abort();
        MulMatrix0(&transpose, right, destination);
    }
    uint32 xy = r_u16(output + 2);
    uint32 yz = r_u16(output + 10);
    w_u32(output + 20, 0);
    w_u32(output + 24, 0);
    w_u32(output + 28, 0);
    w_u16(output + 2, (uint16)(0 - xy));
    uint32 yx = r_u16(output + 6);
    w_u16(output + 10, (uint16)(0 - yz));
    uint32 y = r_u32(output + 24);
    w_u16(output + 6, (uint16)(0 - yx));
    uint32 zy = r_u16(output + 14);
    w_u32(output + 24, 0 - y);
    w_u16(output + 14, (uint16)(0 - zy));
    return 0;
}

static sint32 sf_animation_descriptor_values(uint32 destination, uint32 input, sint32 reference_address, const uint32 *native_input)
{
    uint32 position[4], reference[4], defaults[4], copied[4];
    uint32 source, value, offset;
    defaults[0] = r_u32(0x800122B4);
    defaults[1] = r_u32(0x800122B8);
    defaults[2] = r_u32(0x800122BC);
    defaults[3] = r_u32(0x800122C0);
    if (!destination)
        return 0;
    value = (native_input ? native_input[0] : r_u32(input));
    w_u32(destination, value);
    copied[0] = (native_input ? native_input[1] : r_u32(input + 4));
    copied[1] = (native_input ? native_input[2] : r_u32(input + 8));
    copied[2] = (native_input ? native_input[3] : r_u32(input + 12));
    copied[3] = (native_input ? native_input[4] : r_u32(input + 16));
    w_u32(destination + 4, copied[0]);
    w_u32(destination + 8, copied[1]);
    w_u32(destination + 12, copied[2]);
    w_u32(destination + 16, copied[3]);
    value = (native_input ? native_input[5] : r_u32(input + 20));
    source = r_u32(destination);
    w_u32(destination + 20, value);
    for (offset = 24; offset <= 52; offset += 4)
    {
        value = (native_input ? native_input[offset / 4] : r_u32(input + offset));
        w_u32(destination + offset + 4, value);
    }
    sf_transform_position_guest_native(destination + 4, source, 0, position);
    position[3] = 0; /* sf-animation-select-create-private-fourths repair */
    if (reference_address)
    {
        sf_actor_pose_native((uint32)reference_address, reference);
        position[0] -= reference[0];
        position[1] -= reference[1];
        position[2] -= reference[2];
    }
    sf_motion_state_init_native(destination + 60, position);
    sf_motion_state_init_native(destination + 188, defaults);
    w_u32(destination + 316, 0);
    w_u32(destination + 320, 0);
    w_u32(destination + 324, 0);
    w_u32(destination + 332, 0);
    w_u32(destination + 336, 0);
    w_u32(destination + 340, 0);
    w_u32(destination + 348, 0);
    w_u32(destination + 352, 0);
    w_u32(destination + 356, 0);
    w_u32(destination + 364, 0);
    value = (native_input ? native_input[14] : r_u32(input + 56));
    w_u32(destination + 372, 0);
    w_u32(destination + 368, value);
    return 1;
}

sint32 sub_8006E28C(uint32 destination, uint32 input, sint32 reference_address)
{
    FUNCTION_MARKER(0x8006E28C, "SCUS_942.40");
    return sf_animation_descriptor_values(destination, input, reference_address, NULL);
}

sint32 sf_animation_descriptor_native(uint32 destination, const uint32 request[15], sint32 reference)
{
    return sf_animation_descriptor_values(destination, 0, reference, request);
}

sint32 sub_8001902C(uint32 owner, sint32 settings)
{
    uint32 input, view, matrix[8], offset, reference, value, displacement;
    sint32 coordinate, selected;
    FUNCTION_MARKER(0x8001902Cu, "SCUS_942.40");
    input = (uint32)settings;
    view = r_u32(owner + 320u);
    if (view != 0u)
    {
        sf_camera_matrix_native(r_u32(view), matrix);
        sf_apply_transpose_matrix_lv_native_guest(matrix, input + 8u, input + 8u);
    }
    for (offset = 0u; offset < 12u; offset += 4u)
    {
        if (r_u32(input + 28u + offset) == 1u)
        {
            coordinate = r_s32(input + 8u + offset);
            selected = r_s32(owner + 156u + offset);
            if (coordinate >= selected)
            {
                selected = r_s32(owner + 172u + offset);
                if (selected >= coordinate)
                    selected = coordinate;
            }
            w_u32(owner + 60u + offset, (uint32)selected);
            w_u32(owner + 140u + offset, 1u);
        }
    }
    reference = r_u32(owner + 316u);
    if (reference != 0u)
    {
        value = r_u32(input + 8u);
        displacement = r_u32(reference);
        w_u32(input + 8u, value - displacement);
        reference = r_u32(owner + 316u);
        value = r_u32(input + 12u);
        displacement = r_u32(reference + 4u);
        w_u32(input + 12u, value - displacement);
        reference = r_u32(owner + 316u);
        value = r_u32(input + 16u);
        displacement = r_u32(reference + 8u);
        w_u32(input + 16u, value - displacement);
    }
    if (r_u8(input + 44u) == 1u)
        return (uint8)sub_800196E4(owner, input + 28u);
    return 1;
}

static sint32 sf_collision_polygon_2d_values(uint32 point, uint32 polygon, sint32 radius, const uint32 *native_point, sint32 native_count, const uint32 (*native_vertices)[2])
{
    uint32 scaled_radius;
    if (radius < 0)
        scaled_radius = 0 - (uint32)((sint32)(0 - (uint32)radius) >> 12);
    else
        scaled_radius = radius >> 12;

    sint32 count = (native_vertices ? native_count : r_s32(polygon));
    uint32 index = 0;
    uint32 vertex = polygon;
    while ((sint32)index < count)
    {
        uint32 next_index = index + 1;
        if (next_index == (uint32)count)
            next_index = 0;
        uint32 next = polygon + (next_index << 4);
        uint32 current_z = (native_vertices ? native_vertices[index][1] : r_u32(vertex + 12));
        uint32 next_z = (native_vertices ? native_vertices[next_index][1] : r_u32(next + 12));
        uint32 edge_z = current_z - next_z;
        uint32 next_x = (native_vertices ? native_vertices[next_index][0] : r_u32(next + 4));
        uint32 current_x = (native_vertices ? native_vertices[index][0] : r_u32(vertex + 4));
        uint32 edge_x = next_x - current_x;
        uint32 absolute_z = (sint32)edge_z < 0 ? 0 - edge_z : edge_z;
        uint32 absolute_x = (sint32)edge_x < 0 ? 0 - edge_x : edge_x;
        uint32 length = absolute_z + absolute_x;
        uint32 difference = absolute_z - absolute_x;
        if ((sint32)difference < 0)
            difference = absolute_x - absolute_z;
        sint32 half = (sint32)length >> 1;
        sint32 quarter = (sint32)length >> 2;
        if ((sint32)difference < half)
            length -= (uint32)quarter;
        else if ((sint32)((uint32)half + (uint32)quarter) >= (sint32)difference)
            length -= (uint32)((sint32)length >> 3);

        // both original scalar-only length passes have identical inputs and wrapping
        if ((sint32)length < 2)
            length = 1;
        uint32 point_x = (native_point ? native_point[0] : r_u32(point));
        current_x = (native_vertices ? native_vertices[index][0] : r_u32(vertex + 4));
        uint32 product_x = (point_x - current_x) * edge_z;
        uint32 point_z = (native_point ? native_point[1] : r_u32(point + 8));
        current_z = (native_vertices ? native_vertices[index][1] : r_u32(vertex + 12));
        uint32 product_z = (point_z - current_z) * edge_x;
        uint32 limit = scaled_radius * length;
        uint32 projection = product_x + product_z;
        ++index;
        if ((sint32)limit < (sint32)projection)
            return 0;
        count = (native_vertices ? native_count : r_s32(polygon));
        vertex += 16;
    }
    return 1;
}

sint32 sub_800952A4(uint32 point, uint32 polygon, sint32 radius)
{
    FUNCTION_MARKER(0x800952A4, "SCUS_942.40");
    return sf_collision_polygon_2d_values(point, polygon, radius, NULL, 0, NULL);
}

sint32 sf_collision_polygon_2d_native(const uint32 point[2], sint32 count, const uint32 vertices[][2], sint32 radius)
{
    return sf_collision_polygon_2d_values(0, 0, radius, point, count, vertices);
}

static uint32 sf_file_load_result_native(const char *filename, uint32 destination_slot_guest, uint32 *native_output, uint32 size)
{
    char path[56];
    uint32 attempt, handle, requested, destination, transferred;
    sint32 status;
    for (attempt = 0; attempt < 6; ++attempt)
    {
        sf_file_path_native(path, filename, 0);
        status = sf_file_open_text_output_native(path, &handle);
        if (status)
        {
            sf_file_path_native(path, filename, 1);
            status = sf_file_open_text_output_native(path, &handle);
            if (status)
            {
                sf_file_path_native(path, filename, 2);
                status = sf_file_open_text_output_native(path, &handle);
            }
        }
        if (status)
        {
            sub_80016160();
            continue;
        }
        requested = size;
        if ((sint32)size <= 0)
        {
            if (sf_file_length_native(handle, &requested))
            {
                sf_file_close_native(&handle);
                continue;
            }
            if ((sint32)size < 0 && requested < 0u - size)
                requested = 0u - size;
            destination = sub_800DE414(requested);
            if (native_output)
                *native_output = destination;
            else
                w_u32(destination_slot_guest, destination);
        }
        destination = native_output ? *native_output : r_u32(destination_slot_guest);
        if (!destination)
        {
            sf_file_close_native(&handle);
            continue;
        }
        status = sf_file_read_guest_native(handle, destination, requested, &transferred);
        sf_file_close_native(&handle);
        if (status)
        {
            if (native_output)
                *native_output = 0;
            else
                w_u32(destination_slot_guest, 0);
            continue;
        }
        return requested;
    }
    return 0;
}

uint32 sub_80015850(const char *filename, uint32 destination_slot_guest, uint32 size)
{
    FUNCTION_MARKER(0x80015850, "SCUS_942.40");
    return sf_file_load_result_native(filename, destination_slot_guest, NULL, size);
}

uint32 sf_file_load_native(uint32 filename, uint32 *output, sint32 limit)
{
    const char *path;
    if (!output)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Native file load requires an output object\n"));
        abort();
    }
    path = sf_file_string_native(filename);
    return sf_file_load_result_native(path, 0, output, limit);
}

static void sf_actor_impact_queue_values(sint32 identity, uint32 position, uint32 direction, sint32 mode, const uint32 *native_position, const uint32 *native_direction)
{
    uint32 table, actor, player, row, node, delay;
    sint32 actor_identity;
    uint32 actor_mode;
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)identity + 52);
    player = r_u32(0x80116AB0);
    actor_identity = r_s16(actor + 2);
    if (actor_identity == (sint32)player)
        actor_mode = r_u32(0x80115FB8);
    else
    {
        row = table + 76 * (uint32)actor_identity;
        actor_mode = r_u8(row + 36);
    }
    if (actor_mode == 16)
    {
        if (native_position)
            sf_actor_missile_target_native(r_s16(actor + 2), native_position);
        else
            sub_80050724(r_s16(actor + 2), position);
        return;
    }
    if (mode == 25)
    {
        if (native_position)
            sf_actor_emission_point_native(actor, native_position);
        else
            sub_8004E1F0(actor, position);
        return;
    }
    node = sub_800671AC();
    if (node && identity >= 0)
    {
        delay = (uint32)(native_position ? sf_actor_impact_delay_native(identity, native_position) : sub_8004CD24(identity, position)) + 1;
        w_u8(node + 28, delay);
        w_u32(node + 24, mode);
        w_u8(node + 30, 0);
        w_u16(node + 16, 0xFFFF);
        w_u16(node + 20, identity);
        w_u32(node, (native_position ? native_position[0] : r_u32(position)));
        w_u16(node + 8, (native_position ? native_position[1] : r_u32(position + 4)));
        w_u32(node + 4, (native_position ? native_position[2] : r_u32(position + 8)));
        w_u16(node + 10, (native_direction ? native_direction[0] : r_u32(direction)));
        w_u16(node + 12, (native_direction ? native_direction[1] : r_u32(direction + 4)));
        w_u16(node + 14, (native_direction ? native_direction[2] : r_u32(direction + 8)));
        if (native_position)
            sf_actor_emission_point_native(actor, native_position);
        else
            sub_8004E1F0(actor, position);
    }
    else if (native_position)
        sf_actor_impact_vectors_native(identity, 0, mode, native_position, native_direction);
    else if (native_direction)
        sf_actor_impact_direction_native(identity, 0, mode, position, native_direction);
    else
        sub_8006784C(identity, 0, mode, position, direction);
}

void sub_80069A40(sint32 identity, uint32 position, sint32 unused, uint32 direction, sint32 mode)
{
    FUNCTION_MARKER(0x80069A40u, "SCUS_942.40");
    sf_actor_impact_queue_values(identity, position, direction, mode, NULL, NULL);
}

void sf_actor_impact_queue_native(sint32 identity, uint32 position, const uint32 direction[3], sint32 mode)
{
    sf_actor_impact_queue_values(identity, position, 0, mode, NULL, direction);
}

void sf_actor_impact_queue_vectors_native(sint32 identity, const uint32 position[4], const uint32 direction[3], sint32 mode)
{
    sf_actor_impact_queue_values(identity, 0, 0, mode, position, direction);
}

sint32 sub_800E9F84(uint32 a1)
{
    uint32 *coordinate = SF_DRAFT_PTR(uint32, a1);
    uint32 parent_matrix[8];
    uint32 inverse_matrix[8];
    uint32 transformed[3];
    uint32 parent;
    uint32 first[4];
    uint32 index;
    FUNCTION_MARKER(0x800E9F84u, "SCUS_942.40");
    for (index = 0u; index < 4u; ++index)
        first[index] = coordinate[index];
    for (index = 0u; index < 4u; ++index)
        w_u32(0x80130CD8u + index * 4u, first[index]);
    for (index = 0u; index < 4u; ++index)
        first[index] = coordinate[index + 4u];
    for (index = 0u; index < 4u; ++index)
        w_u32(0x80130CE8u + index * 4u, first[index]);
    parent = coordinate[8];
    if (parent)
    {
        sf_coordinate_world_native(parent, parent_matrix);
        TransposeMatrix((MATRIX *)parent_matrix, (MATRIX *)inverse_matrix);
        sf_apply_matrix_lv_native(inverse_matrix, (const sint32 *)(parent_matrix + 5), transformed);
        inverse_matrix[5] = 0u - transformed[0];
        inverse_matrix[7] = 0u - transformed[2];
        inverse_matrix[6] = 0u - transformed[1];
        sf_matrix_compose_right_native(psx_addr(0x80130CD8u, 32u), inverse_matrix);
        for (index = 0u; index < 4u; ++index)
            first[index] = inverse_matrix[index];
        for (index = 0u; index < 4u; ++index)
            w_u32(0x80130CD8u + index * 4u, first[index]);
        for (index = 0u; index < 4u; ++index)
            first[index] = inverse_matrix[index + 4u];
        for (index = 0u; index < 4u; ++index)
            w_u32(0x80130CE8u + index * 4u, first[index]);
    }
    for (index = 0u; index < 8u;)
    {
        uint32 count = index < 6u ? 3u : 2u;
        uint32 group;
        for (group = 0u; group < count; ++group)
            first[group] = r_u32(0x80130CD8u + (index + group) * 4u);
        for (group = 0u; group < count; ++group)
            w_u32(0x8012C9C8u + (index + group) * 4u, first[group]);
        index += count;
    }
    return 0;
}

uint32 sub_8008634C(uint32 object, sint32 include_chain)
{
    FUNCTION_MARKER(0x8008634C, "SCUS_942.40");
    uint32 packet;
    uint32 value;
    uint32 index = 0;
    sint32 height = 8;
    if (!object)
        return 0;
    if (r_u8(object + 20) & 0x80)
        height = 6;
    packet = r_u32(object);
    value = r_u16(packet + 4);
    w_u16(0x80116820, value);
    value = r_u16(packet + 6);
    w_u16(0x80116822, value);
    value = r_u16(packet + 8);
    w_u16(0x80116826, height);
    w_u16(0x80116824, value);
    if (include_chain)
    {
        uint32 next = r_u32(object + 24);
        if (next)
            sub_8008634C(next, 1);
    }
    if (r_u16(object + 12))
    {
        do
        {
            sint32 minimum = r_s16(0x80116820);
            sint32 position = r_s16(packet + 4);
            sint32 extent;
            uint32 width;
            if (position < minimum)
            {
                value = r_u16(0x80116824);
                w_u16(0x80116824, value + (minimum - position));
                value = r_u16(packet + 4);
                w_u16(0x80116820, value);
            }
            minimum = r_s16(0x80116822);
            position = r_s16(packet + 6);
            if (position < minimum)
            {
                value = r_u16(0x80116826);
                w_u16(0x80116826, value + (minimum - position));
                value = r_u16(packet + 6);
                w_u16(0x80116822, value);
            }
            minimum = r_s16(0x80116820);
            extent = r_s16(0x80116824);
            position = r_s16(packet + 4);
            width = r_u16(packet + 8);
            if (minimum + extent < position + (sint32)width)
                w_u16(0x80116824, position + (sint32)width - minimum);
            minimum = r_s16(0x80116822);
            extent = r_s16(0x80116826);
            position = r_s16(packet + 6);
            if (minimum + extent < position + height)
                w_u16(0x80116826, position + height - minimum);
            ++index;
            value = r_u16(object + 12);
            packet += 44;
        } while (index < value);
    }
    return 0x80116820;
}

static sint32 sf_reticle_position_values(uint32 output, uint32 *native_output)
{
    uint32 player, actor, transform, first[3], second[3], fourth, index, sum;
    sint32 identity, result;
    player = r_u32(0x80116B9Cu);
    identity = r_s16(r_u32(player + 20u));
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    if ((uint32)r_u8(actor + 34u) - 1u >= 2u)
    {
        transform = r_u32(actor + 12u);
        first[0] = r_u32(transform);
        first[1] = r_u32(transform + 4u);
        first[2] = r_u32(transform + 8u);
        fourth = r_u32(transform + 12u);
        if (native_output)
            native_output[0] = first[0];
        else
            w_u32(output, first[0]);
        if (native_output)
            native_output[1] = first[1];
        else
            w_u32(output + 4u, first[1]);
        if (native_output)
            native_output[2] = first[2];
        else
            w_u32(output + 8u, first[2]);
        if (native_output)
            native_output[3] = fourth;
        else
            w_u32(output + 12u, fourth);
        return (sint32)transform;
    }
    transform = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    first[0] = r_u32(transform + 20u);
    transform = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    first[1] = r_u32(transform + 24u);
    transform = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    first[2] = r_u32(transform + 28u);
    first[1] = 0u - first[1];
    transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 52u);
    second[0] = r_u32(transform + 20u);
    transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 52u);
    second[1] = r_u32(transform + 24u);
    transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 52u);
    second[2] = r_u32(transform + 28u);
    second[1] = 0u - second[1];
    for (index = 0u; index < 3u; ++index)
    {
        sum = 3u * first[index] + second[index];
        result = (sint32)sum >> 2;
        if (native_output)
            native_output[index] = (uint32)result;
        else
            w_u32(output + 4u * index, (uint32)result);
    }
    return result;
}

sint32 sub_8003F2F0(uint32 output)
{
    FUNCTION_MARKER(0x8003F2F0u, "SCUS_942.40");
    return sf_reticle_position_values(output, NULL);
}

sint32 sf_reticle_position_native(sint32 position[4])
{
    return sf_reticle_position_values(0, (uint32 *)position);
}

void sub_800D3EF4(sint32 record_count, sint32 vertical_radius, uint32 packed_xy0, uint32 packed_xy1, uint32 packed_xy2, uint32 polygon, uint32 rgb_base, uint32 mode, uint32 buffer_base, uint32 channel_mask, uint32 *vertex_buffer)
{
    uint32 record = 0x1F8003C0, index = 0, vertex;
    uint32 packed_xy[3] = {packed_xy0, packed_xy1, packed_xy2};
    sint16 coords[4];
    sint32 distance_x, distance_z, distance_y;
    sint64 vertical_test;
    FUNCTION_MARKER(0x800D3EF4, "SCUS_942.40");
    do
    {
        coords[0] = r_s16(record + 4);
        coords[1] = r_s16(record + 6);
        coords[2] = r_s16(record + 8);
        coords[3] = r_s16(record + 10);
        for (vertex = 0; vertex < 3; ++vertex)
        {
            distance_x = (sint16)packed_xy[vertex] - coords[0];
            if (distance_x < 0)
                distance_x = -distance_x;
            if (distance_x > coords[3])
                continue;
            distance_z = r_s16(*vertex_buffer + 8 * vertex + 4) - coords[2];
            if (distance_z < 0)
                distance_z = -distance_z;
            if (distance_z > coords[3])
                continue;
            distance_y = ((sint32)packed_xy[vertex] >> 16) - coords[1];
            if (distance_y < 0)
                distance_y = -distance_y;
            vertical_test = (sint64)distance_y - vertical_radius;
            if (vertical_test < -2147483648LL || vertical_test > 2147483647LL)
                xport_mips_overflow_exception(0x800D3F68 + 128 * vertex);
            if (vertical_test > 0)
                continue;
            sub_800D3D50(record, rgb_base + 4 + 12 * vertex, index, polygon, *vertex_buffer + 8 * vertex, mode, buffer_base, channel_mask, vertex_buffer, coords);
        }
        if (index == 0x7FFFFFFF)
            xport_mips_overflow_exception(0x800D4090);
        ++index;
        record += 16;
    } while (index != (uint32)record_count);
}

sint32 sub_800CBA34(uint32 a1, sint32 a2)
{
    uint32 queue, index, offset, slot, occupant, binding, target;
    sint32 count;
    FUNCTION_MARKER(0x800CBA34u, "SCUS_942.40");
    queue = r_u32(r_u32(r_u32(a1 + 16u) + 32u) + 16u);
    if (queue == 0u)
    {
        sub_800DDC34(1, 0, 0x800138A4u, 2485);
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800CBA34: required render binding queue is missing\n"));
        abort();
    }
    count = r_s32(queue);
    if (count > 0)
    {
        index = 0u;
        offset = 0u;
        do
        {
            occupant = r_u32(r_u32(queue + 4u) + offset);
            if (occupant != 0u)
            {
                uint32 identity = r_u16(occupant + 20u) & 0x3ffu;
                if (((uint32)sub_80016A14(identity) & 0xffu) == 0u)
                    w_u32(r_u32(queue + 4u) + offset, 0u);
            }
            ++index;
            count = r_s32(queue);
            offset += 60u;
        } while ((sint32)index < count);
        count = r_s32(queue);
    }
    if (count > 0)
    {
        index = 0u;
        offset = 0u;
        do
        {
            slot = r_u32(queue + 4u) + offset;
            occupant = r_u32(slot);
            if (a2 != 0)
            {
                if (occupant == 0u)
                {
                    binding = r_u32(slot + 4u);
                    w_u32(slot, a1);
                    w_u32(a1 + 24u, binding);
                    target = r_u32(slot + 8u);
                    w_u32(a1 + 36u, target);
                    binding = r_u32(slot + 4u);
                    w_u32(slot + 12u, 0u);
                    target = r_u32(a1 + 12u);
                    return sub_800DB730((sint32)r_u32(binding + 56u), (sint32)target);
                }
            }
            else if (occupant == a1)
            {
                w_u32(slot, 0u);
                w_u32(a1 + 24u, 0u);
                w_u32(a1 + 36u, 0u);
                return (sint32)occupant;
            }
            count = r_s32(queue);
            ++index;
            offset += 60u;
        } while ((sint32)index < count);
    }
    sub_800DDC34(1, 0, 0x800138A4u, 2518);
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800CBA34: required render binding or free slot is missing\n"));
    abort();
}

uint32 sub_80086830(void)
{
    FUNCTION_MARKER(0x80086830, "SCUS_942.40");
    uint32 frame = r_u32(0x801169A4);
    uint32 minimum = 0xFFFFFFFF;
    uint32 index;
    uint32 group = 0x80120EF8;
    uint32 value;
    uint32 head = 0;
    if (frame)
    {
        uint32 cached_frame = r_u32(0x80116130);
        if (cached_frame == frame)
            return cached_frame;
    }
    w_u32(0x80116130, frame);
    for (index = 0; index < 7; ++index)
    {
        value = r_u32(group);
        if (value)
        {
            value = sub_800869EC(group);
            if (value < minimum)
                minimum = value;
        }
        group += 20;
    }
    value = sub_800869EC(0);
    if (value < minimum)
        minimum = value;
    value = r_u32(0x80120F70);
    if (value & 2)
        head = r_u32(0x80120F80);
    if (head)
        sub_800865EC(head);
    else
    {
        value = r_u32(0x80121074);
        if (value)
        {
            uint32 ordering = r_u32(0x80116964);
            sub_800C7BF8(ordering, 0x80121074);
        }
    }
    value = sub_80016160() & 0xFF;
    if (value)
    {
        value = r_u32(0x80116828) + 1;
        w_u32(0x80116828, value);
        return value;
    }
    if (!minimum)
    {
        sub_80015364(0x1F, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
        value = r_u32(0x801169A4) + 1;
        w_u32(0x80116828, value);
        return value;
    }
    value = r_u32(0x80116828);
    if (minimum == value)
        return 0xFFFFFFFF;
    value = 0xFFFFFFFF;
    if (minimum != 0xFFFFFFFF)
    {
        uint32 delay;
        frame = r_u32(0x801169A4);
        delay = minimum - frame + 1;
        value = sub_800C8A9C(0x80086830, (sint32)delay, 0);
    }
    w_u32(0x80116828, minimum);
    return value;
}

BOOL sub_8004BEDC(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    FUNCTION_MARKER(0x8004BEDCu, "SCUS_942.40");
    uint32 object = (uint32)a1;
    uint32 node = (uint32)a2;
    uint32 source = r_u32(0x80115D84u);
    uint32 scene, count, next, table, product, scaled, high, selected;
    sint32 head, lowest;
    BOOL result;
    sf_model_object_native(source, &scene);
    if (r_u32(object + 44u) != 8u)
    {
        if (r_u32(object + 48u) != 4u)
            sub_800C7BF8((sint32)scene, (sint32)(node + 40u));
        else if (r_u8(object + 37u))
            sub_800C7B68((sint32)scene, (sint32)(node + 40u));
    }
    w_u16(node + 36u, 0x8000u);
    count = r_u16(0x80116AE4u);
    head = r_s16(object + 30u);
    w_u16(0x80116AE4u, (uint16)(count - 1u));
    if (a4 == head)
    {
        next = r_u16(node + 38u);
        w_u16(object + 30u, (uint16)next);
        if (next & 0x8000u)
        {
            table = r_u32(0x80116920u);
            product = (object - table) * 0xC4EC4EC5u;
            scaled = (uint32)((sint32)product >> 2u);
            high = (uint32)(((uint64)scaled * 0x4EC4EC4Fu) >> 32u);
            w_u16(object + 22u, 0u);
            w_u16(0x801166FCu, (uint16)(high >> 4u));
            w_u8(object + 39u, 0u);
            w_u8(object + 37u, 0u);
            w_u8(object + 38u, 0u);
            selected = r_u32(0x80116700u);
            w_u32(object + 48u, 5u);
            if (selected == object)
                w_u32(0x80116700u, 0u);
            w_u16(object + 32u, 65535u);
            w_u8(object + 36u, 255u);
            w_u32(object + 4u, 0u);
            sub_8004BE50(a1);
        }
    }
    else
    {
        next = r_u16(node + 38u);
        w_u16(0x80137766u + 104u * (uint32)a3, (uint16)next);
    }
    lowest = r_s16(0x801166ECu);
    result = a4 < lowest;
    w_u16(node + 38u, 65535u);
    if (result)
        w_u16(0x801166ECu, (uint16)a4);
    return result;
}

sint32 sub_800DB244(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800DB244, "SCUS_942.40");
    VECTOR *first = (VECTOR *)psx_addr(input, 12);
    VECTOR *second = (VECTOR *)psx_addr(input + 16, 12);
    VECTOR normal;
    if (!first || !second)
        abort();
    OuterProduct0(first, second, &normal);
    sint32 x = normal.vx < 0 ? (sint32)(0 - (uint32)normal.vx) : normal.vx;
    sint32 z = normal.vz < 0 ? (sint32)(0 - (uint32)normal.vz) : normal.vz;
    sint32 y = normal.vy < 0 ? (sint32)(0 - (uint32)normal.vy) : normal.vy;
    sint32 maximum = x;
    if (y > maximum)
        maximum = y;
    if (z > maximum)
        maximum = z;
    uint32 first_offset;
    uint32 second_offset;
    if (maximum == z)
    {
        first_offset = 0;
        second_offset = 4;
    }
    else if (maximum == x)
    {
        first_offset = 4;
        second_offset = 8;
    }
    else
    {
        first_offset = 8;
        second_offset = 0;
    }
    uint32 projected[6];
    for (uint32 i = 0; i < 3; ++i)
    {
        projected[i] = r_u32(input + first_offset);
        projected[i + 3] = r_u32(input + second_offset);
        input += 16;
    }
    return sf_six_word_coefficients_native_guest(projected, output);
}

sint32 sub_800C1B54(sint32 paused)
{
    FUNCTION_MARKER(0x800C1B54, "SCUS_942.40");
    sint16 previous = r_s16(0x801163D8);
    if (paused == previous)
        return previous;
    uint16 saved[3];
    if (paused)
    {
        for (uint32 bus = 0; bus < 3; ++bus)
        {
            saved[bus] = r_u16(0x80116858 + bus * 2);
            w_u16(0x80116858 + bus * 2, 0);
        }
    }
    for (uint32 bank = 0; bank < 16; ++bank)
    {
        uint32 slot = 0x801311B0 + bank * 4;
        uint32 resource = r_u32(slot);
        if (!resource)
            continue;
        uint8 count = r_u8(resource + 12);
        uint32 row = r_u32(resource + 4);
        for (sint32 index = 0; index < count; ++index, row += 24)
        {
            uint16 kind = r_u16(row) & 31;
            if (((kind == 1 || kind == 3) && r_s8(row + 16) != -1) || kind == 2)
            {
                uint8 volume = r_u8(row + 9);
                resource = r_u32(slot);
                sub_800C12E4(resource, index, volume, 0, 2);
            }
        }
    }
    if (paused)
    {
        for (uint32 bus = 0; bus < 3; ++bus)
            w_u16(0x80116858 + bus * 2, saved[bus]);
    }
    w_u16(0x801163D8, paused);
    return 0;
}

sint32 sub_8006075C(sint32 a1)
{
    uint32 actor = (uint32)a1, state, auxiliary, model, matrix, x, y, z;
    uint32 result, value, type_index, row;
    sint32 identity, protected_actor;
    FUNCTION_MARKER(0x8006075Cu, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    state = r_u32(actor + 28u);
    sf_path_record_native_guest(identity, &auxiliary, 0x80116798u);
    model = r_u32(actor + 8u);
    matrix = r_u32(model + 12u);
    x = r_u32(matrix + 20u);
    w_u32(0x8011E660u, x);
    model = r_u32(actor + 8u);
    matrix = r_u32(model + 12u);
    y = r_u32(matrix + 24u);
    w_u32(0x8011E664u, y);
    model = r_u32(actor + 8u);
    matrix = r_u32(model + 12u);
    z = r_u32(matrix + 28u);
    w_u32(0x8011E664u, 0u - y);
    w_u32(0x8011E668u, z);
    result = z;
    if (state != 0u)
    {
        result = r_u32(state + 32u) & 0x200u;
        if (result != 0u)
        {
            value = r_u32(actor + 24u);
            if (r_s16(value + 8u) > 0)
            {
                identity = r_s16(actor + 2u);
                protected_actor = r_s16(0x801169A0u);
                if (identity != protected_actor)
                {
                    sub_8005DE18(a1);
                    sub_80062220(a1);
                    identity = r_s16(actor + 2u);
                    if (identity != 666)
                    {
                        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
                        type_index = r_u32(row);
                        row = r_u32(0x80116B98u) + 20u * type_index;
                        if (r_s16(row) == 92)
                            sub_80066F90(a1);
                    }
                }
            }
            if (r_u32(state + 32u) & 4u)
                sub_80058BC0(r_s16(actor + 2u));
            value = r_u8(state + 79u);
            if (value < 255u)
                w_u8(state + 79u, value + 1u);
            value = r_u8(state + 78u);
            result = value - 1u;
            if (value != 0u)
                w_u8(state + 78u, result);
        }
    }
    return (sint32)result;
}

sint32 sub_80027AB8(sint16 identity, sint32 event)
{
    FUNCTION_MARKER(0x80027AB8u, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 entity = r_u32(objects + 76u * (uint32)(sint32)identity + 52u);
    uint32 current = r_u32(0x80116AB0u);
    sint16 actual = r_s16(entity + 2u);
    uint32 profile;
    sint32 special;
    uint8 transferred;
    if ((uint32)(sint32)actual == current)
        profile = r_u32(0x80115FB8u);
    else
    {
        uint32 row = objects + 76u * (uint32)(sint32)actual;
        profile = r_u8(row + 36u);
        if (!profile)
        {
            uint32 flags = r_u32(row + 36u) & 0x3000u;
            profile = flags == 0x1000u ? 19u : flags == 0x2000u ? 20u : 0u;
        }
    }
    if (event == 100)
        return sub_80046468(identity, 100, 1);
    if (r_u32(0x80115E80u) - 2u < 2u)
        return 16;
    special = profile == 16u || profile - 6u < 2u;
    transferred = (uint8)sub_800463D0((sint32)profile);
    if (!transferred && !special)
        return 0;
    if (r_u32(r_u32(r_u32(entity + 12u) + 408u) + 60u) == 5u)
        sub_80028F3C(r_s16(entity + 2u), 5);
    return sub_80028F3C(r_s16(entity + 2u), special ? 85 : 62);
}

sint32 sub_8003E6E0(sint8 a1)
{
    uint32 camera, first, object, slot, index, total;
    FUNCTION_MARKER(0x8003E6E0u, "SCUS_942.40");
    camera = r_u32(0x80115D84u);
    first = r_u32(0x8011C138u);
    object = r_u32(camera);
    if (first)
        return 0;
    total = (uint8)a1 ? 36u : 30u;
    slot = 0x8011C138u;
    for (index = 0u; index < total; ++index)
    {
        if (!r_u32(slot))
            sub_800C7BB0(object, slot);
        slot += 24u;
    }
    sub_80040FDC(0x8011C138u, 12, 0x40FF40u, 0);
    if ((uint8)a1)
    {
        sub_80040FDC(0x8011C258u, 8, 0x1EC01Eu, 0);
        sub_80040FDC(0x8011C318u, 8, 0x19A019u, 0);
        sub_80040FDC(0x8011C3D8u, 8, 0x148014u, 0);
        w_u16(0x801169EEu, 1u);
    }
    else
    {
        sub_80040FDC(0x8011C258u, 6, 0x1EC01Eu, 0);
        sub_80040FDC(0x8011C2E8u, 6, 0x19A019u, 0);
        sub_80040FDC(0x8011C378u, 6, 0x148014u, 0);
        w_u16(0x801169EEu, 2u);
    }
    return 1;
}

sint32 sub_80047D34(uint16 handle, sint32 kind)
{
    uint32 total, current, flags, capacity, cursor, display;
    uint32 index = (uint32)kind;
    char text[7];
    FUNCTION_MARKER(0x80047D34, "SCUS_942.40");
    total = r_u16(0x8012F0B0 + 4 * index);
    current = r_u16(0x8012F0B2 + 4 * index);
    if (handle == 0xFFFF)
        return 0xFFFF;
    display = kind == 24;
    if (!display)
    {
        flags = r_u32(0x8010C390 + 32 * index);
        capacity = r_u8(0x8010C38D + 32 * index);
        display = capacity * ((flags & 7) + 1) != 0;
    }
    if (!display || kind == 14)
        return (uint16)sub_80086EA0(handle, 0x80115FCC);
    if (current >= 100)
        current = 99;
    text[0] = (char)(current / 10 + '0');
    text[1] = (char)(current % 10 + '0');
    if (!total)
        text[2] = 0;
    else
    {
        text[2] = '/';
        cursor = 3;
        if (total >= 100)
        {
            text[3] = (char)(uint8)(total / 100 + '0');
            total %= 100;
            cursor = 4;
        }
        text[cursor + 2] = 0;
        text[cursor] = (char)(total / 10 + '0');
        text[cursor + 1] = (char)(total % 10 + '0');
    }
    return (uint16)sf_text_update_native(handle, text);
}

static sint32 sf_actor_position_setup_values(sint32 entity, uint32 transform, uint32 position, uint32 rotation, uint8 reset, const sint32 *native_position, uint32 *native_matrix)
{
    uint32 record = (uint32)entity;
    uint32 body, offset, request[3];
    if (!record)
        return 0;
    body = r_u32(record + 12);
    if (!body)
    {
        body = sub_800DE414(424);
        w_u32(record + 12, body);
        if (!body)
            return 0;
    }
    sub_800223E0(entity, -1, 0);
    body = r_u32(record + 12);
    w_u8(body + 265, 0);
    body = r_u32(record + 12);
    w_u8(body + 352, 0);
    body = r_u32(record + 12);
    w_u8(body + 353, 0);
    body = r_u32(record + 12);
    for (offset = 356; offset <= 376; offset += 4)
        w_u32(body + offset, 0);
    for (offset = 384; offset <= 396; offset += 4)
        w_u32(body + offset, 0);
    body = r_u32(record + 12);
    w_u32(body + 408, 0);
    body = r_u32(record + 12);
    w_u32(body + 412, 0);
    body = r_u32(record + 12);
    w_u32(body + 416, 0);
    body = r_u32(record + 12);
    w_u32(body + 420, 0);
    if (reset == 1)
        sub_800489F8(entity);
    if (native_matrix || transform)
    {
        request[0] = 0;
        request[1] = transform;
    }
    else
    {
        request[0] = 2;
        request[1] = position;
        request[2] = rotation;
    }
    if (native_matrix)
        sf_actor_motion_matrix_native(record, native_matrix);
    else if (native_position && !transform)
    {
        uint32 xyz[3];
        xyz[0] = (uint32)native_position[0];
        xyz[1] = (uint32)native_position[1];
        xyz[2] = (uint32)native_position[2];
        sf_actor_motion_buffers_native(record, request, xyz, NULL);
    }
    else
        sf_actor_motion_request_native(record, request);
    return 1;
}

sint32 sub_80048884(sint32 entity, uint32 transform, uint32 position, uint32 rotation, uint8 reset)
{
    FUNCTION_MARKER(0x80048884, "SCUS_942.40");
    return sf_actor_position_setup_values(entity, transform, position, rotation, reset, NULL, NULL);
}

uint32 sf_actor_position_setup_native(uint32 actor, const sint32 position[3])
{
    return (uint32)sf_actor_position_setup_values((sint32)actor, 0, 0, 0, 0, position, NULL);
}

uint32 sf_actor_matrix_setup_native(uint32 actor, uint32 matrix[8], uint8 properties)
{
    return (uint32)sf_actor_position_setup_values((sint32)actor, 0, 0, 0, properties, NULL, matrix);
}

static sint32 sf_event_8005EC90_values(uint32 source, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    sint32 result;
    uint32 identity, spawn, offset, row, actor, state, first, second, third;
    uint8 flags;
    result = r_s16(0x801168C4u);
    identity = (local_event ? (uint32)local_event->owner : r_u32(source + 8u));
    if (result < 0)
        w_u16(0x801168C4u, identity);
    spawn = r_u32(0x80116ADCu);
    if (spawn)
    {
        offset = 76u * identity;
        row = r_u32(0x80115CCCu) + offset;
        w_u32(row + 44u, 0u);
        first = r_u8(r_u32(spawn + 12u));
        w_u32(row, first);
        first = r_u32(0x8001390Cu);
        second = r_u32(0x80013910u);
        third = r_u32(0x80013914u);
        w_u32(row + 4u, first);
        w_u32(row + 8u, second);
        w_u32(row + 12u, third);
        first = r_u32(0x80013918u);
        second = r_u32(0x8001391Cu);
        third = r_u32(0x80013920u);
        w_u32(row + 16u, first);
        w_u32(row + 20u, second);
        w_u32(row + 24u, third);
        first = r_u32(0x80013924u);
        second = r_u32(0x80013928u);
        w_u32(row + 28u, first);
        w_u32(row + 32u, second);
        sf_init_shared.sub_8014C94C((sint16)identity, 0x80127DC0u);
        actor = r_u32(r_u32(0x80115CCCu) + offset + 52u);
        if (!r_u32(actor + 8u))
            sub_800DDC34(1, 0, 0x80116000u, 4443);
        state = sub_800DE414(88);
        if (!state)
            sub_800DDC34(1, 0, 0x80116000u, 4445);
        flags = r_u8(actor + 32u);
        w_u8(actor + 33u, 0u);
        w_u32(actor + 28u, state);
        w_u8(actor + 32u, flags | 0x40u);
        sub_80023214((sint32)actor, 0);
        result = 32;
        w_u32(state + 32u, 32u);
    }
    w_u32(0x801167CCu, 0u);
    return result;
}

sint32 sub_8005EC90(uint32 source)
{
    FUNCTION_MARKER(0x8005EC90, "SCUS_942.40");
    return sf_event_8005EC90_values(source, NULL, NULL);
}

sint32 sf_event_8005EC90_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_8005EC90_values(0, event, restore);
}

sint32 sub_800638E4(void)
{
    uint32 attempt, row, type_index, actor = 0u, state, flags, ready, result;
    uint16 next_cursor;
    sint32 cursor, identity, selected;
    FUNCTION_MARKER(0x800638E4u, "SCUS_942.40");
    for (attempt = 0u; attempt < 6u; ++attempt)
    {
        next_cursor = (uint16)(r_u16(0x80116A4Au) + 1u);
        w_u16(0x80116A4Au, next_cursor);
        if ((sint16)next_cursor >= 6)
            w_u16(0x80116A4Au, 0u);
        cursor = r_s16(0x80116A4Au);
        identity = r_s32(0x8012F120u + 4u * (uint32)cursor);
        result = 666u;
        if (identity < 0)
            continue;
        if (identity != 666)
        {
            row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
            type_index = r_u32(row);
            row = r_u32(0x80116B98u) + 20u * type_index;
            result = 3u;
            if (r_s16(row) == 3)
                continue;
        }
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        actor = r_u32(row + 52u);
        row = r_u32(actor + 24u);
        result = (uint32)r_s16(row + 8u);
        if (result != 0xFFFFFFFFu)
            break;
    }
    if (attempt == 6u)
        return (sint32)result;
    state = r_u32(actor + 28u);
    ready = r_u8(state + 65u);
    flags = r_u32(state + 32u);
    result = flags & 0x2000u;
    if (ready == 0u)
        return (sint32)result;
    result = flags & 0x1000u;
    if (!(flags & 0x2000u))
        return (sint32)result;
    if (result != 0u)
    {
        identity = r_s16(actor + 2u);
        selected = r_s16(0x8011679Cu);
        if (identity != selected)
            return selected;
    }
    row = r_u32(actor + 12u);
    result = r_u32(row + 404u) & 0x100000u;
    if (result == 0u)
        return 0;
    result = r_u32(state + 60u);
    if (result != 0u)
        return (sint32)result;
    return sub_800630C0((sint32)actor, r_s16(state + 44u));
}

sint32 sf_relative_rotation_guest_native(uint32 first, uint32 second, MATRIX *output)
{
    uint32 row, column, source;
    MATRIX transpose;
    sint16 xy, yz, yx, zy;
    uint32 y;
    if (first == second || !second)
    {
        source = first == second ? 0x8010E1EC : first;
        for (row = 0; row < 3; ++row)
            for (column = 0; column < 3; ++column)
                output->m[row][column] = r_u16(source + 2 * (3 * row + column));
    }
    else if (!first)
    {
        TransposeMatrix(psx_addr(second, 18), output);
        output->t[0] = r_u32(second + 20);
        output->t[1] = r_u32(second + 24);
        output->t[2] = r_u32(second + 28);
    }
    else
    {
        TransposeMatrix(psx_addr(second, 18), &transpose);
        transpose.t[0] = r_u32(second + 20);
        transpose.t[1] = r_u32(second + 24);
        transpose.t[2] = r_u32(second + 28);
        /* only the low half of GTE rotation control four is consumed */
        ((uint8 *)&transpose)[18] = 0;
        ((uint8 *)&transpose)[19] = 0;
        MulMatrix0(&transpose, psx_addr(first, 20), output);
    }
    xy = output->m[0][1];
    yz = output->m[1][2];
    output->t[0] = 0;
    output->t[1] = 0;
    output->t[2] = 0;
    output->m[0][1] = -xy;
    yx = output->m[1][0];
    output->m[1][2] = -yz;
    y = output->t[1];
    output->m[1][0] = -yx;
    zy = output->m[2][1];
    output->t[1] = 0 - y;
    output->m[2][1] = -zy;
    return 0;
}
