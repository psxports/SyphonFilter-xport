#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

/* TODO Resolve exact missing SDK declarations and adapters */

uint32 sub_80014FF8(void)
{
    uint32 mode, timer, object, count, index, record, code, target, table, entity;
    uint32 word;
    uint8 fourth, fifth, sixth;
    FUNCTION_MARKER(0x80014FF8, "SCUS_942.40");
    w_u32(0x80116A88, r_u32(0x80116A88) + 1);
    sub_8008B4E0(1);
    sub_8001D5AC();
    sub_8001B040();
    sub_80015364(4, 5, 65534, 65534, 0, 0, 0, 0);
    sub_80049FDC();
    sub_80016E68();
    sub_80016EDC();
    sub_8008B564();
    sub_80029D88();
    mode = r_u32(0x80115C78);
    if (mode == 0 || mode == 5)
    {
        timer = r_u32(0x80115C94);
        if (timer != 0)
        {
            w_u32(0x80115C94, timer + 1);
            if ((sint32)timer < 61)
            {
                word = r_u32(0x80115C98);
                fourth = r_u8(0x80115C9C);
                w_u32(0x8010D024, word);
                w_u8(0x8010D028, fourth);
                fifth = r_u8(0x80115C9D);
                sixth = r_u8(0x80115C9E);
                w_u8(0x8010D029, fifth);
                w_u8(0x8010D02A, sixth);
            }
            else
                w_u32(0x80115C94, 0);
        }
        object = r_u32(r_u32(0x80116B9C) + 8);
        if (object != 0 && r_u32(object) == 0 && r_u32(0x80115E80) == 0)
        {
            sub_800C818C(0x8012D698, object);
            w_u32(0x80115C94, 1);
        }
        sub_80016994();
        sub_800156DC(0x80116C68, 0x8011775C);
        count = r_u32(0x8011775C);
        for (index = 0; (sint32)index < (sint32)count; ++index)
        {
            record = 0x80117760 + 28 * index;
            word = r_u32(0x8011775C);
            code = r_u32(record + 8);
            if (word == 0)
                break;
            if (code == 65535)
            {
                target = r_u32(0x80102AE0 + 12 * r_u16(record));
                sf_event_packet_callback_native(target, record);
            }
            else if (code - 65533 < 2)
            {
                entity = r_u16(record);
                table = r_u32(0x80130C8C);
                target = r_u32(table + 12 * entity + 4);
                sf_event_packet_callback_native(target, record);
            }
            else
            {
                if (code == 666)
                    table = 0x8010330C;
                else
                {
                    entity = r_u32(r_u32(0x80115CCC) + 76 * code);
                    table = r_u32(0x80116B98) + 20 * entity;
                    table = 0x801028A4 + 4 * (uint32)(sint32)r_s16(table);
                }
                target = r_u32(table);
                if (target != 0)
                    sf_event_packet_callback_native(target, record);
            }
        }
        sub_80014B3C();
    }
    sub_8004A0B4();
    sub_80094888();
    return sub_8001AF64();
}

static sint32 sf_camera_move_core_native(uint32 guest_input, const uint32 *input, uint32 output)
{
    sint32 forward[3], sideways[3], vertical, value;
    uint32 camera, form, angles[3], first, second, result, axis;
    sint16 rotation[9];
    if (r_u8(0x8011921Au))
    {
        MATRIX matrix;
        camera = r_u32(0x80115D84u);
        form = r_u32(camera + 0x94Cu);
        angles[0] = r_u32(camera + 0x984u);
        /* sf-camera-scalar-form-vector-use repair */
        if (!form)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8001B224 requires vector-form camera angles\n"));
            abort();
        }
        angles[1] = r_u32(camera + 0x988u);
        angles[2] = r_u32(camera + 0x98Cu);
        (void)r_u32(camera + 0x990u);
        sf_inverse_orientation_matrix_native(angles[0], angles[1], angles[2], &matrix);
        forward[0] = matrix.m[0][2];
        forward[1] = matrix.m[1][2];
        forward[2] = matrix.m[2][2];
    }
    else
    {
        camera = r_u32(0x80115D84u);
        for (axis = 0u; axis < 9u; ++axis)
        {
            uint16 component = r_u16(r_u32(r_u32(camera)) + 2u * axis);
            rotation[axis] = (sint16)((axis & 1u) ? 0u - (uint32)component : component);
        }
        forward[0] = (sint32)(0u - (uint32)(sint32)rotation[6]);
        forward[1] = 0;
        forward[2] = rotation[0];
    }
    if (forward[1])
    {
        forward[1] = 0;
        sf_vector_normalize_native(forward);
    }
    sideways[0] = forward[2];
    sideways[1] = 0;
    sideways[2] = (sint32)(0u - (uint32)forward[0]);
    value = input ? (sint32)input[0] : r_s32(guest_input);
    sideways[0] = sub_800C6D4C(sideways[0], value);
    value = input ? (sint32)input[0] : r_s32(guest_input);
    sideways[1] = sub_800C6D4C(sideways[1], value);
    value = input ? (sint32)input[0] : r_s32(guest_input);
    sideways[2] = sub_800C6D4C(sideways[2], value);
    value = input ? (sint32)input[2] : r_s32(guest_input + 8u);
    vertical = input ? (sint32)input[1] : r_s32(guest_input + 4u);
    forward[0] = sub_800C6D4C(forward[0], value);
    value = input ? (sint32)input[2] : r_s32(guest_input + 8u);
    forward[1] = sub_800C6D4C(forward[1], value);
    value = input ? (sint32)input[2] : r_s32(guest_input + 8u);
    forward[2] = sub_800C6D4C(forward[2], value);
    w_u32(output, 0u);
    first = r_u32(output);
    w_u32(output + 4u, 0u);
    w_u32(output + 8u, 0u);
    w_u32(output, first + (uint32)sideways[0]);
    first = r_u32(output + 4u);
    w_u32(output + 4u, first + (uint32)sideways[1]);
    first = r_u32(output + 8u);
    second = r_u32(output + 4u);
    w_u32(output + 8u, first + (uint32)sideways[2]);
    first = r_u32(output);
    w_u32(output + 4u, second + (uint32)vertical);
    w_u32(output, first + (uint32)forward[0]);
    first = r_u32(output + 4u);
    w_u32(output + 4u, first + (uint32)forward[1]);
    result = r_u32(output + 8u) + (uint32)forward[2];
    w_u32(output + 8u, result);
    return (sint32)result;
}

sint32 sub_8001B224(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x8001B224u, "SCUS_942.40");
    return sf_camera_move_core_native(input, NULL, output);
}

sint32 sf_camera_move_native(const uint32 input[3], uint32 output)
{
    return sf_camera_move_core_native(0u, input, output);
}

// FUNCTION_MARKER 0x80020258u 0x80020258
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80020258(void)
{
    FUNCTION_MARKER(0x80020258u, "SCUS_942.40");
    uint32 camera = r_u32(0x80115D84u);
    uint32 position[4];
    uint32 have_position = r_u32(camera + 0x1B4u);
    position[0] = r_u32(camera + 0x1ECu);
    if (have_position)
    {
        position[1] = r_u32(camera + 0x1F0u);
        position[2] = r_u32(camera + 0x1F4u);
        position[3] = r_u32(camera + 0x1F8u);
    }
    uint32 enabled = r_u8(0x80119218u);
    w_u8(0x80119219u, 0u);
    if (!have_position)
    {
        /* authorized repair: scalar position leaves vector words unproduced */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80020258: camera position requires a vector record\n"));
        abort();
    }
    uint32 mode = 0u;
    if (enabled)
    {
        uint32 phase = r_u32(0x801191ECu);
        if (phase != 4u && phase != 11u)
        {
            uint32 transition = r_u32(0x801191F0u);
            if (transition != 3u)
                mode = phase == 10u || transition == 2u ? 2u : 1u;
        }
    }
    /* authorized repair: the disabled path never produces this word */
    uint32 orientation_fourth = 0u;
    if (mode)
    {
        sub_800189FC(r_u32(0x80115D84u), 0, mode, 1);
        camera = r_u32(0x80115D84u);
        uint32 origin[4];
        for (uint32 index = 0u; index < 4u; ++index)
            origin[index] = r_u32(camera + 0xD1Cu + 4u * index);
        if (r_u8(r_u32(r_u32(0x80119194u) + 16u) + 8u) == 8u)
            origin[1] += 64u;
        uint32 displacement[3];
        displacement[0] = position[0] - origin[0];
        displacement[1] = position[1] - origin[1];
        camera = r_u32(0x80115D84u);
        displacement[2] = position[2] - origin[2];
        uint32 have_rotation = r_u32(camera + 0x94Cu);
        uint32 rotation_x = r_u32(camera + 0x984u);
        if (!have_rotation)
        {
            /* authorized repair: scalar rotation leaves y and z unproduced */
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80020258: camera rotation requires a vector record\n"));
            abort();
        }
        uint32 rotation_y = r_u32(camera + 0x988u);
        uint32 rotation_z = r_u32(camera + 0x98Cu);
        (void)r_u32(camera + 0x990u);
        SVECTOR angles;
        angles.vx = (sint16)(0u - rotation_x);
        angles.vy = (sint16)rotation_y;
        angles.vz = (sint16)(0u - rotation_z);
        MATRIX matrix;
        RotMatrixYXZ(&angles, &matrix);
        sint16 first_basis = matrix.m[0][2];
        matrix.m[0][1] = (sint16)(0u - (uint32)(uint16)matrix.m[0][1]);
        matrix.m[1][2] = (sint16)(0u - (uint32)(uint16)matrix.m[1][2]);
        matrix.m[1][0] = (sint16)(0u - (uint32)(uint16)matrix.m[1][0]);
        matrix.m[2][1] = (sint16)(0u - (uint32)(uint16)matrix.m[2][1]);
        uint32 normal[3];
        normal[0] = (uint32)(sint32)first_basis;
        normal[1] = (uint32)(sint32)matrix.m[1][2];
        normal[2] = (uint32)(sint32)matrix.m[2][2];
        memcpy(&orientation_fourth, (const uint8 *)&matrix + 12u, sizeof(orientation_fourth));
        if ((uint8)sf_camera_collision_native(origin, displacement, normal, position))
            w_u8(0x80119219u, 1u);
    }
    camera = r_u32(0x80115D84u);
    for (uint32 index = 0u; index < 4u; ++index)
        w_u32(camera + 0xD1Cu + 4u * index, position[index]);
    camera = r_u32(0x80115D84u);
    w_u32(camera + 0xD30u, 1u);
    w_u32(camera + 0xD34u, 1u);
    w_u32(camera + 0xD38u, 1u);
    w_u32(camera + 0xD3Cu, orientation_fourth);
    w_u8(r_u32(0x80115D84u) + 0xD40u, 0u);
    sub_80018994(r_u32(0x80115D84u), 1, 3, 1);
    return 1;
}

// FUNCTION_MARKER 0x80054FBCu 0x80054fbc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80054FBC(sint32 a1, sint32 a2)
{
    uint32 effect = (uint32)a1, particle = (uint32)a2;
    uint32 flags, value, x, y, z, dx, dz, velocity, source, index, random, shift;
    sint32 life, threshold, half, quarter, motion;
    FUNCTION_MARKER(0x80054FBCu, "SCUS_942.40");
    flags = r_u32(effect + 4u);
    if (!(flags & 0x80u))
        w_u16(particle + 36u, (uint16)(r_u16(particle + 36u) - 1u));
    life = r_s16(particle + 36u);
    if (!life)
        return 0;
    if (life < r_u8(effect + 34u))
    {
        value = r_u32(particle + 32u);
        x = r_u32(effect);
        w_u32(particle + 32u, value - x);
    }
    if (r_u32(effect + 4u) & 0x20000u)
    {
        index = (uint32)r_s16(effect + 20u);
        source = r_u32(0x80115CCCu);
        source = r_u32(source + 76u * index + 52u);
        source = r_u32(source + 12u);
        for (index = 0u; index < 3u; ++index)
        {
            velocity = r_u32(source + 16u + 4u * index);
            value = r_u32(particle + 4u * index);
            w_u32(particle + 4u * index, value + (uint32)((sint32)velocity >> 12));
        }
    }
    velocity = r_u32(particle + 20u);
    y = r_u32(particle + 4u);
    value = (sint32)velocity < 0 ? 0u - (uint32)((sint32)(0u - velocity) >> 12) : (uint32)((sint32)velocity >> 12);
    w_u32(particle + 4u, y + value);
    x = r_u32(particle);
    dx = r_u32(particle + 16u);
    z = r_u32(particle + 8u);
    dz = r_u32(particle + 24u);
    w_u32(particle, x + dx);
    w_u32(particle + 8u, z + dz);
    if (flags & 0x4000u)
    {
        velocity = r_u32(0x8012FA20u);
        x = r_u32(particle);
        w_u32(particle, x + (uint32)((sint32)velocity >> 5));
        velocity = r_u32(0x8012FA28u);
        z = r_u32(particle + 8u);
        w_u32(particle + 8u, z + (uint32)((sint32)velocity >> 5));
    }
    motion = r_s16(effect + 26u);
    velocity = r_u32(particle + 20u);
    w_u32(particle + 20u, velocity + (uint32)motion);
    if (flags & 0x10u)
    {
        dx = r_u32(particle + 16u);
        dz = r_u32(particle + 24u);
        dx -= (uint32)((sint32)(dx + 1u) >> 4);
        dz -= (uint32)((sint32)(dz + 1u) >> 4);
        w_u32(particle + 16u, dx);
        w_u32(particle + 24u, dz);
    }
    if (flags & 0x20u)
        return 1;
    threshold = r_s16(effect + 28u);
    y = r_u32(particle + 4u);
    if ((sint32)y >= threshold)
        return 1;
    if (flags & 0x80u)
        return 0;
    if (flags & 0x40u)
    {
        life = r_s16(particle + 36u);
        random = (uint32)sub_800EC8F4();
        dx = r_u32(particle + 16u);
        half = life >> 1;
        dx = (uint32)((sint32)dx >> 1) + (random & (uint32)life) - (uint32)half;
        w_u32(particle + 16u, dx);
        random = (uint32)sub_800EC8F4();
        dz = r_u32(particle + 24u);
        dz = (uint32)((sint32)dz >> 1) + (random & (uint32)life) - (uint32)half;
        w_u32(particle + 24u, dz);
        random = (uint32)sub_800EC8F4();
        shift = (random & 1u) + 1u;
        random = (uint32)sub_800EC8F4();
        velocity = r_u32(particle + 20u);
        quarter = life >> 2;
        value = (uint32)((sint32)velocity >> shift);
        if ((sint32)value < 0)
            value = 0u - value;
        value += (random & (uint32)half) - (uint32)quarter;
        w_u32(particle + 20u, value);
        threshold = r_s16(effect + 28u);
        w_u32(particle + 4u, (uint32)threshold);
    }
    else
    {
        w_u32(particle + 4u, (uint32)threshold);
        w_u32(particle + 16u, 0u);
        w_u32(particle + 20u, 0u);
        w_u32(particle + 24u, 0u);
    }
    return 1;
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage1(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage2(sint32 input1, sint32 input2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage3(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage4(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage5(sint32 *output1, sint32 *output2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage6(sint32 *output1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage7(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, uint32 memory6, uint32 memory7, uint32 memory8, sint32 *output9, sint32 *output10, sint32 *output11);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage8(sint32 input1, sint32 input2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage9(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage10(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage11(sint32 *output1, sint32 *output2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage12(sint32 *output1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800CEDA4_stage13(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, sint32 input6, sint32 input7, sint32 input8);

// FUNCTION_MARKER 0x800CEDA4u 0x800ceda4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800CEDA4(uint32 matrix)
{
    FUNCTION_MARKER(0x800CEDA4, "SCUS_942.40");
    uint32 controls[5], columns[3][3], words[5];
    sint32 translation[3], offset[3];
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        uint32 base = pass ? 0x80130CD8 : 0x8012DB98;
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
                offset[index] = r_s32(0x80130CEC + 4 * index);
            for (uint32 index = 0; index < 3; ++index)
            {
                sint64 sum = (sint64)translation[index] + offset[index];
                if (sum < (-2147483647 - 1) || sum > 2147483647)
                    sf_native_arithmetic_exception(0x800CEDA4, 0x800CF010 + 4 * index);
                translation[index] = sum;
            }
            for (uint32 index = 0; index < 5; ++index)
                xport_gte_write_control(index, words[index]);
            for (uint32 index = 0; index < 3; ++index)
                xport_gte_write_control(5 + index, translation[index]);
        }
    }
}

uint32 sub_8003320C(uint32 actor, sint32 mode)
{
    uint32 control, table, row, peer, flags, result, special, phase;
    sint32 previous, selected, identity;
    FUNCTION_MARKER(0x8003320Cu, "SCUS_942.40");
    control = r_u32(actor + 20u);
    special = r_u8(actor + 34u);
    previous = r_s16(control);
    if (special == 2)
    {
        selected = -1;
        if (r_u32(r_u32(actor + 28u) + 32u) & 0x01000000u)
        {
            identity = r_s16(actor + 2u);
            table = r_u32(0x80115CCCu);
            selected = r_s32(table + 76u * (uint32)identity + 48u);
            peer = r_u32(table + 76u * (uint32)selected + 52u);
            if (r_s16(r_u32(peer + 24u) + 8u) > 0)
            {
                identity = r_s16(peer + 2u);
                if (identity != 666)
                {
                    row = table + 76u * (uint32)identity;
                    if (r_s16(r_u32(0x80116B98u) + 20u * r_u32(row)) == 55)
                        selected = -1;
                }
            }
            else
                selected = -1;
        }
        if (selected < 0)
            selected = sub_80032340(actor);
        w_u16(control, (uint16)selected);
    }
    else
    {
        special = r_u8(0x80116B7Cu);
        if (mode && (previous >= 0 || mode == 2))
        {
            if (mode == 1)
            {
                result = sub_800329A4(actor);
                flags = r_u32(control + 4u);
                w_u16(control, (uint16)result);
                w_u32(control + 4u, flags | 8u);
            }
            else if (mode == 2)
            {
                w_u16(control, 0xFFFF);
                w_u8(0x80116B7Cu, 0);
            }
        }
        else if (special && previous >= 0)
        {
            if (!(uint8)sub_80031F2C(actor, previous, 0))
                w_u16(control, 0xFFFF);
        }
        else
            w_u16(control, (uint16)sub_80032340(actor));
        phase = r_u32(0x80115FB8u);
        if (phase == 18 || (phase == 21 && !r_u32(0x8012F9B8u)))
            sub_80028F3C(r_s16(actor + 2u), 45);
        else if (!(r_u32(r_u32(actor + 16u)) & 0x02000000u) && !r_u32(0x8012F9B8u))
        {
            if (r_s16(r_u32(actor + 20u)) >= 0 && (uint8)sub_80031F2C(actor, r_s16(control), 0))
                sub_80028F3C(r_s16(actor + 2u), 43);
            else
            {
                w_u16(control, 0xFFFF);
                if (mode != 2)
                    sub_80028F3C(r_s16(actor + 2u), 45);
                w_u8(0x80116B7Cu, 0);
            }
        }
        sub_80031E7C();
    }
    selected = r_s16(control);
    if (selected != previous)
        return sub_80031918(control);
    return (uint32)selected;
}

// FUNCTION_MARKER 0x8006F8C0u 0x8006f8c0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8006F8C0(sint32 actor_address)
{
    uint32 actor = (uint32)actor_address;
    uint32 pose;
    uint32 flags;
    uint32 original_flags;
    uint32 velocity[4];
    uint32 position[4];
    uint32 surface;
    uint32 property;
    uint32 index;
    sint32 difference = 0;
    uint32 mode;
    sint32 animation = 0;
    FUNCTION_MARKER(0x8006F8C0u, "SCUS_942.40");
    pose = r_u32(actor + 12u);
    original_flags = r_u32(pose + 404u);
    w_u32(pose + 404u, original_flags & 0xFFFFFDFFu);
    pose = r_u32(actor + 12u);
    w_u32(pose + 404u, r_u32(pose + 404u) & 0xFFFFFBFFu);
    pose = r_u32(actor + 12u);
    w_u32(pose + 404u, r_u32(pose + 404u) & 0xFFFFF7FFu);
    pose = r_u32(actor + 12u);
    w_u32(pose + 404u, r_u32(pose + 404u) & 0xFFDFFFFFu);
    pose = r_u32(actor + 12u);
    for (index = 0u; index < 4u; ++index)
        velocity[index] = r_u32(pose + 32u + 4u * index);
    pose = r_u32(actor + 12u);
    property = r_u32(pose + 408u);
    surface = r_u32(property + 304u);
    for (index = 0u; index < 4u; ++index)
        position[index] = r_u32(pose + 268u + 4u * index);
    if (actor != 0u)
    {
        pose = r_u32(actor + 12u);
        if (pose != 0u)
        {
            uint32 state = r_u32(pose + 416u);
            if (state != 0u)
                animation = r_u32(state) == 1u;
        }
    }
    if (!animation && surface != 0x80000001u)
        difference = (sint32)(surface - position[1]);
    if ((original_flags & 0x200u) != 0u || (difference >= 705 && (original_flags & 0x200000u) != 0u && (original_flags & 0x80000u) == 0u))
    {
        pose = r_u32(actor + 12u);
        flags = r_u32(pose + 404u);
        if ((flags & 0x100000u) != 0u)
            w_u32(pose + 404u, flags | 0x400u);
        else
        {
            w_u32(pose + 404u, flags | 0x200000u);
            if (difference >= 1297)
            {
                pose = r_u32(actor + 12u);
                w_u32(pose + 404u, r_u32(pose + 404u) | 0x200u);
            }
        }
    }
    else if ((original_flags & 0x200000u) != 0u || (sint32)velocity[1] < -73626)
    {
        pose = r_u32(actor + 12u);
        flags = r_u32(pose + 404u);
        animation = 0;
        if ((flags & 0x100000u) == 0u && actor != 0u && pose != 0u)
        {
            uint32 state = r_u32(pose + 416u);
            if (state != 0u)
                animation = r_u32(state) == 1u;
        }
        if ((flags & 0x100000u) != 0u || animation)
        {
            if (difference >= 289)
                w_u32(pose + 404u, flags | 0x800u);
        }
        else
        {
            pose = r_u32(actor + 12u);
            w_u32(pose + 404u, r_u32(pose + 404u) | 0x200000u);
        }
    }
    pose = r_u32(actor + 12u);
    flags = r_u32(pose + 404u);
    animation = 0;
    if ((flags & 0x100000u) == 0u && actor != 0u && pose != 0u)
    {
        uint32 state = r_u32(pose + 416u);
        if (state != 0u)
            animation = r_u32(state) == 1u;
    }
    mode = (flags & 0x100000u) != 0u || animation || surface == 0x80000001u;
    if (mode != 0u)
    {
        pose = r_u32(actor + 12u);
        property = r_u32(pose + 408u);
        w_u32(property + 304u, position[1]);
    }
    return 1;
}
