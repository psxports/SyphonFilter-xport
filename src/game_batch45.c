#include "game_draft.h"
#include "batch.h"
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_800183D4(uint32 context, uint8 mode);
extern uint32 sub_8002FF6C(sint32 actor);

void sub_800E9494(sint16 x0, sint16 y0, sint16 x1, sint16 y1);

uint32 sub_800EC68C(uint32 matrix, uint32 input, uint32 output);
sint32 sub_800ED558(sint32 mode, uint32 result);

sint32 sub_800F0654(uint32 mode);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x80058FC0u 0x80058fc0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80058FC0(sint32 a1)
{
    uint32 actor = (uint32)a1, control, state, flags, record, type;
    sint32 identity;
    FUNCTION_MARKER(0x80058FC0u, "SCUS_942.40");
    control = r_u32(actor + 16u);
    flags = r_u32(control);
    state = r_u32(actor + 28u);
    if (flags & 0x80u)
        return 0;
    if (r_u8(state + 83u) || r_u8(state + 65u) || r_u8(control + 8u) == 2u || r_u8(state + 71u) < 11u)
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
    if (r_u8(0x8011691Cu) || (r_u32(state + 32u) & 0x10000u) || r_s16(r_u32(actor + 20u)) < 0)
        return 0;
    sub_80028F3C(identity, 10);
    flags = r_u32(state + 32u);
    w_u8(state + 83u, 100u);
    w_u32(state + 32u, flags | 0x10000u);
    return 1;
}

// FUNCTION_MARKER 0x8006E150u 0x8006e150
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_actor_pose_initialize_values(sint32 actor_address, uint32 input, const uint32 *native_input)
{
    uint32 pose;
    uint32 state;
    uint32 offset;
    if (actor_address == 0)
        return 0;
    if (r_u32((uint32)actor_address + 12u) == 0u)
        return 0;
    sub_8006E0D8(actor_address, (sint32)0x80000001u, -1, -1, -1, -1);
    pose = r_u32((uint32)actor_address + 12u);
    state = sub_800DE414(68);
    w_u32(pose + 416u, state);
    if (state == 0u)
        return 0;
    w_u32(state + 8u, 0u);
    for (offset = 12u; offset <= 20u; offset += 4u)
        w_u32(r_u32(pose + 416u) + offset, 0u);
    w_u8(r_u32(pose + 416u) + 28u, 1u);
    for (offset = 29u; offset <= 31u; ++offset)
        w_u8(r_u32(pose + 416u) + offset, 0u);
    w_u32(r_u32(pose + 416u) + 36u, 0u);
    w_u32(r_u32(pose + 416u) + 40u, 0u);
    w_u32(r_u32(pose + 416u) + 44u, 0u);
    w_u32(r_u32(pose + 416u) + 52u, 0u);
    w_u32(r_u32(pose + 416u) + 56u, 0u);
    w_u32(r_u32(pose + 416u) + 60u, 0u);
    w_u8(r_u32(pose + 416u) + 64u, 0u);
    if (native_input)
        sf_actor_animation_mode_native(actor_address, native_input);
    else
        sub_8006E0B8(actor_address, input);
    return 1;
}

sint32 sub_8006E150(sint32 actor_address, uint32 input)
{
    FUNCTION_MARKER(0x8006E150u, "SCUS_942.40");
    return sf_actor_pose_initialize_values(actor_address, input, NULL);
}

sint32 sf_actor_pose_initialize_native(uint32 actor, uint32 mode)
{
    return sf_actor_pose_initialize_values((sint32)actor, 0, &mode);
}

// FUNCTION_MARKER 0x80030DA8u 0x80030da8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80030DA8(uint32 actor)
{
    uint32 control, target, state;
    sint32 distance, result;
    FUNCTION_MARKER(0x80030DA8u, "SCUS_942.40");
    control = r_u32(actor + 20u);
    target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)r_s16(control) + 52u);
    if (r_u8(actor + 34u) == 2 && (uint32)r_s16(target + 2u) == r_u32(0x80116AB0u))
        state = r_u32(actor + 28u);
    else if (r_u8(target + 34u) == 2 && (uint32)r_s16(actor + 2u) == r_u32(0x80116AB0u))
        state = r_u32(target + 28u);
    else
    {
        uint32 position[3];
        position[0] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 20u);
        position[1] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 24u);
        position[2] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 28u);
        position[1] = 0u - position[1];
        distance = sf_planar_distance_value_native_guest(position, r_u32(actor + 12u));
        goto distance_score;
    }
    distance = r_s16(state + 44u);
distance_score:
    result = (sint32)((uint32)r_s16(r_u32(control + 48u)) - (uint32)distance) >> 5;
    w_u16(control + 52u, (uint16)result);
    return result;
}

// FUNCTION_MARKER 0x80039E38u 0x80039e38
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_texture_groups_values(uint32 archive, uint32 data, sint16 count, uint32 groups)
{
    uint32 row, index, offset, name, names, output, result;
    sint32 entries;
    result = 1u;
    if (count <= 0)
        return 1;
    row = groups;
    do
    {
        entries = r_s16(row);
        index = 0u;
        offset = 0u;
        if (entries > 0)
        {
            do
            {
                names = r_u32(row + 4u);
                name = r_u32(names + 4u * index);
                if (r_u8(name) != 0u)
                {
                    output = r_u32(row + 8u) + offset;
                    result = data ? sf_texture_find_data_guest(data, name, output) : sub_80039718(archive, name, output);
                    if ((uint8)result != 0u)
                    {
                        output = r_u32(row + 8u) + offset;
                        if (sub_800DDF84(output) != 0)
                            result = 0u;
                    }
                }
                ++index;
                offset += 44u;
            } while ((sint32)index < entries);
        }
        row += 12u;
    } while ((sint32)row < (sint32)(groups + 12u * (uint32)(sint32)count));
    return (uint8)result;
}

sint32 sub_80039E38(uint32 archive, sint16 count, uint32 groups)
{
    FUNCTION_MARKER(0x80039E38u, "SCUS_942.40");
    return sf_texture_groups_values(archive, 0, count, groups);
}

sint32 sf_texture_groups_data_native(uint32 archive_data, sint16 count, uint32 groups)
{
    return sf_texture_groups_values(0, archive_data, count, groups);
}

static sint32 sf_model_position_output(uint32 first, uint32 second, uint32 output, sint32 *position)
{
    if (first == second)
    {
        if (position)
            position[0] = 0;
        else
            w_u32(output, 0);
        if (position)
            position[1] = 0;
        else
            w_u32(output + 4, 0);
        if (position)
            position[2] = 0;
        else
            w_u32(output + 8, 0);
    }
    else if (!second)
    {
        if (position)
            position[0] = (sint32)(r_u32(first + 20));
        else
            w_u32(output, r_u32(first + 20));
        if (position)
            position[1] = (sint32)(r_u32(first + 24));
        else
            w_u32(output + 4, r_u32(first + 24));
        if (position)
            position[2] = (sint32)(r_u32(first + 28));
        else
            w_u32(output + 8, r_u32(first + 28));
    }
    else if (!first)
    {
        MATRIX inverse;
        sf_inverse_matrix_guest_native(second, &inverse);
        if (position)
            position[0] = inverse.t[0];
        else
            w_u32(output, inverse.t[0]);
        if (position)
            position[1] = inverse.t[1];
        else
            w_u32(output + 4, inverse.t[1]);
        if (position)
            position[2] = inverse.t[2];
        else
            w_u32(output + 8, inverse.t[2]);
    }
    else
    {
        if (position)
            position[0] = (sint32)(r_u32(first + 20));
        else
            w_u32(output, r_u32(first + 20));
        if (position)
            position[1] = (sint32)(r_u32(first + 24));
        else
            w_u32(output + 4, r_u32(first + 24));
        if (position)
            position[2] = (sint32)(r_u32(first + 28));
        else
            w_u32(output + 8, r_u32(first + 28));
        MATRIX inverse;
        sf_inverse_matrix_guest_native(second, &inverse);
        /* padding is discarded by the GTE rotation register */
        ((uint8 *)&inverse)[18] = 0;
        ((uint8 *)&inverse)[19] = 0;
        VECTOR native_vector;
        VECTOR *vector;
        if (position)
        {
            native_vector.vx = position[0];
            native_vector.vy = position[1];
            native_vector.vz = position[2];
            vector = &native_vector;
        }
        else
            vector = (VECTOR *)psx_addr(output, 12);
        VECTOR transformed;
        if (!vector)
            abort();
        ApplyMatrixLV(&inverse, vector, &transformed);
        if (position)
            position[0] = transformed.vx;
        else
            w_u32(output, transformed.vx);
        if (position)
            position[1] = transformed.vy;
        else
            w_u32(output + 4, transformed.vy);
        if (position)
            position[2] = transformed.vz;
        else
            w_u32(output + 8, transformed.vz);
        if (position)
            position[0] = (sint32)((uint32)position[0] + (uint32)inverse.t[0]);
        else
            w_u32(output, r_u32(output) + (uint32)inverse.t[0]);
        if (position)
            position[1] = (sint32)((uint32)position[1] + (uint32)inverse.t[1]);
        else
            w_u32(output + 4, r_u32(output + 4) + (uint32)inverse.t[1]);
        if (position)
            position[2] = (sint32)((uint32)position[2] + (uint32)inverse.t[2]);
        else
            w_u32(output + 8, r_u32(output + 8) + (uint32)inverse.t[2]);
    }
    if (position)
        position[1] = (sint32)(0u - (uint32)position[1]);
    else
        w_u32(output + 4, 0u - r_u32(output + 4));
    return 0;
}

sint32 sub_800DC780(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DC780, "SCUS_942.40");
    return sf_model_position_output(first, second, output, NULL);
}

sint32 sf_model_position_native(uint32 model, uint32 relative, sint32 position[3])
{
    if (!position)
        abort();
    return sf_model_position_output(model, relative, 0, position);
}

// FUNCTION_MARKER 0x80019768u 0x80019768
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80019768(sint32 mode, uint32 source, sint32 property, uint32 output)
{
    uint32 first, second, target;
    FUNCTION_MARKER(0x80019768u, "SCUS_942.40");
    first = r_u32(source);
    if (first == 0u && property != 0)
        return 0;
    switch (property)
    {
        case 0:
            sub_8001987C(mode, source, 0, output);
            return 1;
        case 1:
            target = source + 4u;
            break;
        case 2:
            target = source + 20u;
            break;
        case 3:
            target = source + 36u;
            break;
        case 7:
            target = source + 100u;
            break;
        case 9:
            sub_8001987C(mode, source + 132u, 1, output);
            return 1;
        default:
            first = r_u32(source);
            second = r_u32(output);
            if (first == second)
            {
                if (property == 5)
                    target = source + 68u;
                else if (property >= 6)
                {
                    if (property != 6)
                        return 0;
                    target = source + 84u;
                }
                else
                {
                    if (property != 4)
                        return 0;
                    target = source + 52u;
                }
            }
            else
            {
                if (property != 8)
                    return 0;
                target = source + 116u;
            }
            break;
    }
    sub_800198CC(mode, target, 0, output);
    return 1;
}

sint32 sub_800C2900(uint32 resource, sint16 voice)
{
    uint32 record, kind, packed_voice, packed_tone;
    sint32 active, track;
    FUNCTION_MARKER(0x800C2900, "SCUS_942.40");
    if (voice == -1)
        return 0;
    if (r_u8(resource + 12) - 1 < voice)
        return 2 * voice;
    record = 24 * (uint32)voice + r_u32(resource + 4);
    kind = r_u16(record) & 31;
    if (kind == 1)
    {
        active = r_s8(record + 16);
        if (active == -1)
            return active;
        packed_voice = (uint32)r_u8(record + 2) << 8;
        packed_voice |= r_u8(record + 5);
        packed_tone = (uint32)r_u8(record + 17) << 8;
        packed_tone |= r_u8(record + 8);
        SsVoKeyOff(packed_voice, packed_tone);
        w_u8(record + 16, 255);
        return (sint32)sub_800C49DC(resource, voice);
    }
    if (!kind)
        return 2;
    if (kind != 2)
        return 99;
    active = r_u8(record + 3);
    if (active == 99)
        return 99;
    track = r_s8(record + 4);
    if (track == -1)
        return (sint32)sub_800F7494(active);
    return sub_800F74BC(active, track);
}

static sint32 sf_aim_record_admit_values(uint32 actor, uint32 mode, uint8 *native_mode)
{
    uint32 index;
    uint32 record;
    uint8 value;
    if (!actor)
        return -1;
    for (index = 0u; index < 7u; ++index)
    {
        record = 0x8011F358u + 96u * index;
        if (r_u32(record + 4u) == actor && r_u8(record + 1u))
        {
            value = r_u8(record + 8u);
            if (value != 1u)
            {
                if (native_mode)
                    *native_mode = value;
                else
                    w_u8(mode, value);
            }
            else if (!(native_mode ? *native_mode : r_u8(mode)))
            {
                w_u8(record + 8u, 0u);
                w_u32(record + 68u, 0u);
                w_u32(record + 76u, 0u);
            }
            return (sint32)index;
        }
    }
    for (index = 0u; index < 7u; ++index)
    {
        record = 0x8011F358u + 96u * index;
        if (!r_u8(record + 1u))
        {
            w_u8(record + 1u, 1u);
            w_u32(record + 4u, actor);
            value = (native_mode ? *native_mode : r_u8(mode));
            w_u32(record + 12u, 0u);
            w_u8(record + 16u, 1u);
            w_u8(record + 64u, 0u);
            w_u32(record + 68u, 0u);
            w_u8(record + 72u, 0u);
            w_u32(record + 76u, 0u);
            w_u8(record + 8u, value);
            return (sint32)index;
        }
    }
    return -1;
}

sint32 sub_8007E6CC(uint32 actor, uint32 mode)
{
    FUNCTION_MARKER(0x8007E6CCu, "SCUS_942.40");
    return sf_aim_record_admit_values(actor, mode, NULL);
}

sint32 sf_aim_record_admit_native(uint32 actor, uint8 *mode)
{
    if (actor && !mode)
        abort();
    return sf_aim_record_admit_values(actor, 0, mode);
}

sint32 sub_800DF464(void)
{
    uint8 status = 0;
    uint32 timer, descriptor;
    FUNCTION_MARKER(0x800DF464, "SCUS_942.40");
    sf_file_stream_poll_native(&status);
    if (status != 2)
        return 2;
    timer = r_u32(0x80116610);
    if (timer)
        sub_800D89D8(timer);
    w_u32(0x80116610, 0);
    descriptor = r_u32(0x80116600);
    if (sf_file_stream_begin_native(descriptor, 0x80116605) != 0)
    {
        sub_800DF43C(37);
        return sub_800DF6EC(1);
    }
    if (r_u8(0x80116605) != 1)
        return 1;
    timer = r_u32(0x8011660C);
    if (timer)
        return (sint32)timer;
    return sub_800D8930(0x800DF588, 3, 0x8011660C);
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800C720C_stage1(sint32 input1, sint32 *output2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800C720C_stage2(sint32 input1, sint32 input2, sint32 input3, sint32 *output4, sint32 *output5, sint32 *output6);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800C720C_stage3(sint32 input1, sint32 *output2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800C720C_stage4(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 *output5, sint32 *output6, sint32 *output7);

// FUNCTION_MARKER 0x800C720Cu 0x800c720c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_normalize_components(sint32 x, sint32 y, sint32 z, sint32 output[3])
{
    if (x == (-2147483647 - 1))
        sf_native_arithmetic_exception(0x800C720C, 0x800C7220);
    uint32 ax = x < 0 ? -x : x;
    if (y == (-2147483647 - 1))
        sf_native_arithmetic_exception(0x800C720C, 0x800C722C);
    uint32 ay = y < 0 ? -y : y;
    if (z == (-2147483647 - 1))
        sf_native_arithmetic_exception(0x800C720C, 0x800C7238);
    uint32 az = z < 0 ? -z : z;
    sf_gte_write_data(30, ax | ay | az);
    sint32 leading = sf_gte_read_data(31);
    sint32 shift = 18 - leading;
    if (shift > 0)
    {
        x >>= shift;
        y >>= shift;
        z >>= shift;
    }
    sf_gte_write_data(9, x);
    sf_gte_write_data(10, y);
    sf_gte_write_data(11, z);
    sf_gte_execute(0xA00428);
    sint32 square_x = sf_gte_read_data(25);
    sint32 square_y = sf_gte_read_data(26);
    sint32 square_z = sf_gte_read_data(27);
    sint32 sum = square_x + square_y + square_z;
    sf_gte_write_data(30, sum);
    leading = sf_gte_read_data(31) & 0xFFFFFFFE;
    sint32 normalization = (31 - leading) >> 1;
    uint32 table_index;
    if (leading < 24)
        table_index = sum >> (24 - leading);
    else
        table_index = (uint32)sum << (leading - 24);
    sint16 reciprocal = r_s16(0x8010FF5C + 2 * (table_index - 64));
    sf_gte_write_data(8, reciprocal);
    sf_gte_write_data(9, x);
    sf_gte_write_data(10, y);
    sf_gte_write_data(11, z);
    sf_gte_execute(0x190003D);
    sint32 scaled_x = sf_gte_read_data(25);
    sint32 scaled_y = sf_gte_read_data(26);
    sint32 scaled_z = sf_gte_read_data(27);
    uint32 final_shift = (uint32)normalization & 31;
    output[0] = scaled_x >> final_shift;
    output[1] = scaled_y >> final_shift;
    output[2] = scaled_z >> final_shift;
    return sum;
}

sint32 sub_800C720C(uint32 input, uint32 output)
{
    sint32 x, y, z, normalized[3], result;
    FUNCTION_MARKER(0x800C720C, "SCUS_942.40");
    x = r_s32(input);
    y = r_s32(input + 4);
    z = r_s32(input + 8);
    result = sf_normalize_components(x, y, z, normalized);
    w_u32(output, normalized[0]);
    w_u32(output + 4, normalized[1]);
    w_u32(output + 8, normalized[2]);
    return result;
}

void sf_vector_normalize_native(sint32 vector[3])
{
    sf_normalize_components(vector[0], vector[1], vector[2], vector);
}

void sf_vector_normalize_guest_output_native(uint32 input, sint32 output[3])
{
    sint32 x, y, z;
    x = r_s32(input);
    y = r_s32(input + 4);
    z = r_s32(input + 8);
    sf_normalize_components(x, y, z, output);
}

sint32 sf_vector_normalize_guest_native(const uint32 vector[3], uint32 output)
{
    sint32 normalized[3];
    sint32 x = (sint32)vector[0];
    sint32 y = (sint32)vector[1];
    sint32 z = (sint32)vector[2];
    sint32 result = sf_normalize_components(x, y, z, normalized);
    w_u32(output, (uint32)normalized[0]);
    w_u32(output + 4u, (uint32)normalized[1]);
    w_u32(output + 8u, (uint32)normalized[2]);
    return result;
}

/* relative-zero rotation columns, with private outputs disjoint from guest memory */
static void sf_camera_columns_native(uint32 model, sint32 column0[3], sint32 column1[3], sint32 column2[3])
{
    uint16 rotation[9];
    uint32 source = model ? model : 0x8010E1EC;
    sint32 index;
    for (index = 0; index < 9; ++index)
        rotation[index] = r_u16(source + 2 * index);
    rotation[1] = (uint16)(0 - rotation[1]);
    rotation[5] = (uint16)(0 - rotation[5]);
    rotation[3] = (uint16)(0 - rotation[3]);
    rotation[7] = (uint16)(0 - rotation[7]);
    column0[0] = (sint16)rotation[0];
    column0[1] = (sint16)rotation[3];
    column0[2] = (sint16)rotation[6];
    column1[0] = (sint16)rotation[1];
    column1[1] = (sint16)rotation[4];
    column1[2] = (sint16)rotation[7];
    column2[0] = (sint16)rotation[2];
    column2[1] = (sint16)rotation[5];
    column2[2] = (sint16)rotation[8];
}

// FUNCTION_MARKER 0x8001B120 0x8001b120
sint32 sub_8001B120(uint32 context)
{
    uint32 object, model, value;
    uint64 product;
    uint16 rotation[9];
    sint32 column0[3], column1[3], column2[3];
    FUNCTION_MARKER(0x8001B120, "SCUS_942.40");
    object = r_u32(context);
    model = r_u32(object);
    sf_camera_columns_native(model, column0, column1, column2);
    column0[0] = sub_800C6D4C(column0[0], 27648);
    column0[1] = sub_800C6D4C(column0[1], 27648);
    column0[2] = sub_800C6D4C(column0[2], 27648);
    column1[0] = sub_800C6D4C(column1[0], 27648);
    column1[1] = sub_800C6D4C(column1[1], 27648);
    column1[2] = sub_800C6D4C(column1[2], 27648);
    rotation[0] = (uint16)column0[0];
    rotation[3] = (uint16)column0[1];
    rotation[6] = (uint16)column0[2];
    rotation[1] = (uint16)column1[0];
    rotation[4] = (uint16)column1[1];
    rotation[7] = (uint16)column1[2];
    rotation[2] = (uint16)column2[0];
    rotation[5] = (uint16)column2[1];
    rotation[8] = (uint16)column2[2];
    sf_model_rotation_native(model, 0, rotation);
    object = r_u32(context);
    value = r_u16(object + 4) << 12;
    product = (uint64)value * 0x4BDA12F7;
    w_u16(object + 4, (sint32)(product >> 32) >> 13);
    return 1;
}

// FUNCTION_MARKER 0x80016834u 0x80016834
/* callback and subject retain their guest address identity */
uint32 sub_80016834(uint32 callback, sint32 ticks, uint32 subject, uint32 previous_result)
{
    FUNCTION_MARKER(0x80016834u, "SCUS_942.40");
    uint32 node, record = 0, result = previous_result;
    sint32 index;
    node = r_u32(0x80116990);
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
                    result = sub_800DE6E0(0x80116990, node);
                    w_u32(record, 0);
                }
                return result;
            }
        }
        node = r_u32(node + 8);
    }
    if (!ticks)
        return result;
    for (index = 0; index < 16; ++index)
    {
        record = 0x80116BA8 + 12 * (uint32)index;
        if (!r_u32(record))
            break;
    }
    if (index == 16)
        sub_800DDC34(1, 0, 0x8001009C, 1967);
    w_u32(record, callback);
    w_u32(record + 4, ticks);
    w_u32(record + 8, subject);
    return sub_800DE5E0(0x80116990, record);
}

// FUNCTION_MARKER 0x800E0E88u 0x800e0e88
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_matrix_angles_values(uint32 a1, const uint16 *rotation, uint32 a2, uint32 *native_angles)
{
    sint32 first_column[3];
    uint32 third_column[3], angles[3];
    first_column[0] = rotation ? (sint16)rotation[0] : r_s16(a1);
    first_column[1] = rotation ? (sint16)rotation[3] : r_s16(a1 + 6);
    first_column[2] = rotation ? (sint16)rotation[6] : r_s16(a1 + 12);
    if (!rotation)
    {
        (void)r_s16(a1 + 2);
        (void)r_s16(a1 + 8);
        (void)r_s16(a1 + 14);
    }
    third_column[0] = rotation ? (uint32)(sint32)(sint16)rotation[2] : (uint32)r_s16(a1 + 4);
    third_column[1] = rotation ? (uint32)(sint32)(sint16)rotation[5] : (uint32)r_s16(a1 + 10);
    third_column[2] = rotation ? (uint32)(sint32)(sint16)rotation[8] : (uint32)r_s16(a1 + 16);
    if (native_angles)
        native_angles[0] = sf_vector_fixed_pitch_native(third_column);
    else
        sf_vector_fixed_pitch_native_guest(third_column, a2);
    uint32 yaw;
    if (third_column[0] || third_column[2])
        yaw = (uint32)sub_800EC124((sint32)third_column[0], (sint32)third_column[2]);
    else
        yaw = 0;
    if (native_angles)
        native_angles[1] = yaw;
    else
        w_u32(a2 + 4, yaw);
    angles[0] = native_angles ? native_angles[0] : r_u32(a2);
    angles[1] = native_angles ? native_angles[1] : r_u32(a2 + 4);
    angles[2] = 0;
    sf_vector_unorient_native(first_column, angles, first_column);
    uint32 roll = (uint32)sub_800EC124(first_column[1], first_column[0]);
    if (native_angles)
        native_angles[2] = roll;
    else
        w_u32(a2 + 8, roll);
    return 0;
}

sint32 sub_800E0E88(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x800E0E88, "SCUS_942.40");
    return sf_matrix_angles_values(a1, NULL, a2, NULL);
}

sint32 sf_matrix_angles_native(const uint16 rotation[9], uint32 angles[3])
{
    return sf_matrix_angles_values(0, rotation, 0, angles);
}

// FUNCTION_MARKER 0x8001C838 0x8001c838
sint32 sub_8001C838(sint32 a1, sint8 a2)
{
    uint32 mapping, mask, flags, offset, target;
    sint32 priority;
    FUNCTION_MARKER(0x8001C838, "SCUS_942.40");
    mapping = r_u32(r_u32(0x80119210) + 4 * (uint32)a1);
    mask = 1u << (mapping & 31);
    flags = r_u32(0x80119200);
    if (a2 != 0)
        w_u32(0x80119200, flags | mask);
    else
    {
        if ((flags & mask) == 0)
            return 0;
        w_u32(0x80119200, flags & ~mask);
    }
    flags = r_u32(0x80119200);
    for (priority = 12; priority >= 0; --priority)
    {
        if ((flags & (1 << priority)) != 0)
        {
            offset = 4 * priority;
            target = r_u32(r_u32(0x80119214) + offset);
            sub_8003545C((sint32)target);
            target = r_u32(r_u32(0x80119214) + offset);
            w_u32(0x801191FC, target);
            return 1;
        }
    }
    sub_8003545C(5);
    w_u32(0x801191FC, 5);
    return 1;
}

// FUNCTION_MARKER 0x800E0A8Cu 0x800e0a8c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sf_inverse_orientation_matrix_native(uint32 x, uint32 y, uint32 z, MATRIX *matrix)
{
    SVECTOR angles;
    angles.vx = (sint16)(0 - x);
    angles.vy = (sint16)y;
    angles.vz = (sint16)(0 - z);
    angles.pad = 0;
    RotMatrixYXZ(&angles, matrix);
    matrix->m[0][1] = (sint16)(0 - (uint16)matrix->m[0][1]);
    matrix->m[1][0] = (sint16)(0 - (uint16)matrix->m[1][0]);
    matrix->m[1][2] = (sint16)(0 - (uint16)matrix->m[1][2]);
    matrix->m[2][1] = (sint16)(0 - (uint16)matrix->m[2][1]);
}

void sf_vector_unorient_native(const sint32 vector[3], const uint32 orientation[3], sint32 output[3])
{
    uint32 x_angle, y_angle, z_angle;
    sint32 x, y, z;
    MATRIX rotation;
    if (vector[0] || vector[1] || vector[2])
    {
        x_angle = orientation[0];
        y_angle = orientation[1];
        z_angle = orientation[2];
        sf_inverse_orientation_matrix_native(x_angle, y_angle, z_angle, &rotation);
        sf_apply_transpose_rotation_native(&rotation, vector, output);
    }
    else
    {
        x = vector[0];
        y = vector[1];
        z = vector[2];
        output[0] = x;
        output[1] = y;
        output[2] = z;
    }
}

void sf_vector_rotate_angles_guest_native(uint32 vector[4], uint32 angles)
{
    uint32 orientation[3];
    sint32 input[3], output[3];
    if (!vector[0] && !vector[1] && !vector[2])
        return;
    orientation[0] = r_u32(angles);
    orientation[1] = r_u32(angles + 4);
    orientation[2] = r_u32(angles + 8);
    input[0] = (sint32)vector[0];
    input[1] = (sint32)vector[1];
    input[2] = (sint32)vector[2];
    sf_vector_orient_native(input, orientation, output);
    vector[0] = (uint32)output[0];
    vector[1] = (uint32)output[1];
    vector[2] = (uint32)output[2];
}

sint32 sub_800E0A8C(uint32 vector, uint32 orientation, uint32 output)
{
    uint32 x, y, z, pad;
    MATRIX rotation;
    FUNCTION_MARKER(0x800E0A8C, "SCUS_942.40");
    if (r_u32(vector) || r_u32(vector + 4) || r_u32(vector + 8))
    {
        x = r_u32(orientation);
        y = r_u32(orientation + 4);
        z = r_u32(orientation + 8);
        sf_inverse_orientation_matrix_native(x, y, z, &rotation);
        sf_apply_transpose_rotation_native_guest(&rotation, vector, output);
    }
    else
    {
        x = r_u32(vector);
        y = r_u32(vector + 4);
        z = r_u32(vector + 8);
        pad = r_u32(vector + 12);
        w_u32(output, x);
        w_u32(output + 4, y);
        w_u32(output + 8, z);
        w_u32(output + 12, pad);
    }
    return 0;
}

// FUNCTION_MARKER 0x80057DD4u 0x80057dd4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80057DD4(sint8 a1, sint32 a2)
{
    uint32 entity, state;
    sint32 cursor = 0, candidate = -1;
    FUNCTION_MARKER(0x80057DD4u, "SCUS_942.40");
    if (a2 > 35000)
        a2 = 35000;
    w_u16(0x8011690Eu, 0u);
    while (cursor < 6)
    {
        candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
        if (candidate >= 0)
        {
            w_u16(0x8011690Eu, (uint16)(cursor + 1));
            break;
        }
        ++cursor;
    }
    while (candidate >= 0)
    {
        entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)candidate + 52u);
        state = r_u32(entity + 28u);
        if (state && r_s16(state + 54u) < a2 && r_s16(state + 44u) < a2)
        {
            w_u16(state + 54u, (uint16)a2);
            w_u8(state + 64u, (uint8)a1);
        }
        cursor = r_s16(0x8011690Eu);
        candidate = -1;
        while (cursor < 6)
        {
            candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
            if (candidate >= 0)
            {
                w_u16(0x8011690Eu, (uint16)(cursor + 1));
                break;
            }
            ++cursor;
        }
    }
    return (sint32)(4u * (uint32)candidate);
}

sint32 sub_80088154(uint32 actor)
{
    FUNCTION_MARKER(0x80088154, "SCUS_942.40");
    uint32 body = r_u32(actor + 12);
    uint32 position[4];
    uint16 sector;
    SF_TRIGGER_QUERY query;
    position[0] = r_u32(body);
    position[1] = r_u32(body + 4);
    position[2] = r_u32(body + 8);
    position[3] = r_u32(body + 12);
    position[1] = sub_80088ACC(actor, 1);
    sector = r_u16(0x80116946);
    position[1] += 105;
    query.mode = 4;
    query.stop_on_accept = 0;
    query.prefilter.callback = 0x80074D08;
    query.sector = sector;
    query.prefilter.position[0] = position[0];
    query.prefilter.position[1] = position[1];
    query.prefilter.position[2] = position[2];
    query.prefilter.position[3] = position[3];
    query.prefilter.radius = 9600;
    query.prefilter.actor = actor;
    query.test.callback = 0x80074D54;
    query.test.position[0] = position[0];
    query.test.position[1] = position[1];
    query.test.position[2] = position[2];
    query.test.position[3] = position[3];
    query.test.actor = actor;
    query.test.radius = 2560;
    // the prefilter ignores context; the test writes it before any action
    sf_trigger_query_native(&query);
    return 0;
}

// FUNCTION_MARKER 0x80018D68u 0x80018d68
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80018D68(uint32 primary, uint32 secondary, uint32 format, sint32 settings)
{
    uint32 input, offset, value;
    FUNCTION_MARKER(0x80018D68u, "SCUS_942.40");
    input = (uint32)settings;
    if (format == 0u)
    {
        value = r_u32(input + 8u);
        w_u32(primary, value);
        if (r_u8(input + 44u) == 1u && secondary != 0u)
        {
            value = r_u32(input + 8u);
            w_u32(secondary, value);
        }
        return 1;
    }
    if (format >= 3u)
        return 0;
    for (offset = 0u; offset < 12u; offset += 4u)
    {
        if (r_u32(input + 28u + offset) == 1u)
        {
            value = r_u32(input + 8u + offset);
            w_u32(primary + offset, value);
        }
    }
    if (r_u8(input + 44u) == 1u && secondary != 0u)
    {
        for (offset = 0u; offset < 12u; offset += 4u)
        {
            if (r_u32(input + 28u + offset) == 1u)
            {
                value = r_u32(input + 8u + offset);
                w_u32(secondary + offset, value);
            }
        }
    }
    return 1;
}

// FUNCTION_MARKER 0x80030574u 0x80030574
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80030574(void)
{
    uint32 index, table, actor;
    uint8 active;
    sint32 input;
    FUNCTION_MARKER(0x80030574u, "SCUS_942.40");
    if (r_u32(0x80115E80u))
    {
        index = r_u32(0x80116AB0u);
        table = r_u32(0x80115CCCu);
        actor = r_u32(table + 76u * index + 52u);
        sub_8002FF6C((sint32)actor);
    }
    active = r_u8(0x80115E8Cu);
    if (!active)
    {
        if (r_s16(0x80115E8Au) && r_s16(0x80115E88u))
        {
            w_u8(0x80115E8Cu, 1);
            return (sint32)sub_800183D4(0x8013C730u, 1);
        }
        active = r_u8(0x80115E8Cu);
        if (!active)
            return active;
    }
    if (r_s16(0x80115E8Au))
    {
        input = r_s16(0x80115E88u);
        if (input)
            return input;
    }
    w_u32(0x8013D44Cu, 827);
    sub_80018994(0x8013C730u, 1, 8, 0);
    w_u8(0x80115E8Cu, 0);
    return (sint32)sub_800183D4(0x8013C730u, 0);
}

// FUNCTION_MARKER 0x8004BAA8u 0x8004baa8
sint32 sub_8004BAA8(sint16 identity, sint32 event)
{
    FUNCTION_MARKER(0x8004BAA8u, "SCUS_942.40");
    uint32 table = r_u32(0x80115CCCu);
    uint32 actor = r_u32(table + 76u * (uint32)(sint32)identity + 52u);
    uint32 definition, flags, body, motion, mode;
    sint32 result;
    if (event == 78)
    {
        definition = r_u32(actor + 16u);
        flags = r_u32(definition);
        if (!(flags & 2u))
        {
            result = (sint32)(flags & 0x100000u);
            if (result)
                return result;
            return sub_80028F3C(identity, 11);
        }
        result = sub_800354D8();
        if (result == 6)
            return result;
        result = (uint8)sub_8008B164((sint32)actor, 3, 1);
        if (!result)
            return result;
        return sub_80028F3C(identity, 27);
    }
    body = r_u32(actor + 12u);
    motion = r_u32(body + 408u);
    mode = r_u32(motion + 60u);
    if (mode == 5u || mode - 8u < 2u)
        return sub_80028F3C(identity, 78);
    return 0;
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6B04_stage1(sint32 input1, sint32 input2, sint32 input3, sint32 input4);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6B04_stage2(sint32 input1, sint32 input2, sint32 *output3, sint32 *output4, sint32 *output5);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6B04_stage3(sint32 input1, sint32 input2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6B04_stage4(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 *output5, sint32 *output6, sint32 *output7);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6B04_stage5(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 *output5, sint32 *output6);

// FUNCTION_MARKER 0x800D6B04u 0x800d6b04
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint32 sf_geometry_depth_add_45(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left + (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

sint32 sub_800D6B04(uint32 bounds)
{
    uint32 x0, z0, x1, z1, y0, y1, first, second;
    uint32 depth0, depth1, depth2, sum;
    FUNCTION_MARKER(0x800D6B04, "SCUS_942.40");
    x0 = r_u32(bounds) & 0xFFFF;
    z0 = r_u32(bounds + 8) & 0xFFFF;
    x1 = r_u32(bounds + 16) & 0xFFFF;
    z1 = r_u32(bounds + 24) & 0xFFFF;
    y0 = r_u32(bounds + 4);
    y1 = r_u32(bounds + 20);
    first = x0 | (y0 << 16);
    sf_gte_write_data(0, first);
    sf_gte_write_data(1, z0);
    sf_gte_write_data(2, first);
    sf_gte_write_data(3, z1);
    second = x1 | (y0 << 16);
    sf_gte_write_data(4, second);
    sf_gte_write_data(5, z0);
    sf_gte_execute(0x280030);
    depth0 = sf_gte_read_data(17);
    depth1 = sf_gte_read_data(18);
    depth2 = sf_gte_read_data(19);
    sum = sf_geometry_depth_add_45(depth0, depth1, 0x800D6B6C);
    sum = sf_geometry_depth_add_45(sum, depth2, 0x800D6B70);
    if (sum)
        return 1;
    sf_gte_write_data(0, second);
    sf_gte_write_data(1, z1);
    second &= 0xFFFF;
    y1 <<= 16;
    second |= y1;
    sf_gte_write_data(2, second);
    sf_gte_write_data(3, z1);
    sf_gte_write_data(4, second);
    sf_gte_write_data(5, z0);
    sf_gte_execute(0x280030);
    depth0 = sf_gte_read_data(17);
    depth1 = sf_gte_read_data(18);
    depth2 = sf_gte_read_data(19);
    sum = sf_geometry_depth_add_45(depth0, depth1, 0x800D6BBC);
    sum = sf_geometry_depth_add_45(sum, depth2, 0x800D6BC0);
    if (sum)
        return 1;
    first = (y1 << 16) | x0;
    sf_gte_write_data(0, first);
    sf_gte_write_data(1, z1);
    sf_gte_write_data(2, first);
    sf_gte_write_data(3, z0);
    sf_gte_execute(0x280030);
    depth1 = sf_gte_read_data(18);
    depth2 = sf_gte_read_data(19);
    return sf_geometry_depth_add_45(depth1, depth2, 0x800D6C00);
}

// FUNCTION_MARKER 0x800731E4u 0x800731e4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_contact_resistance_values(uint32 a1, sint32 a2, uint32 a3, uint32 *native_output)
{
    sint32 length;
    sint32 negative;
    sint32 value;
    sint32 next;
    sint32 first;
    sf_vector_length_guest_native(a1, &length);
    negative = (sint32)(0u - (uint32)a2);
    if (a2 >= length)
    {
        {
            if (native_output)
                native_output[0] = 0u - r_u32(a1);
            else
                w_u32(a3, 0u - r_u32(a1));
        }
        {
            if (native_output)
                native_output[1] = 0u - r_u32(a1 + 4u);
            else
                w_u32(a3 + 4u, 0u - r_u32(a1 + 4u));
        }
        {
            if (native_output)
                native_output[2] = 0u - r_u32(a1 + 8u);
            else
                w_u32(a3 + 8u, 0u - r_u32(a1 + 8u));
        }
    }
    else
    {
        {
            if (native_output)
                native_output[0] = (uint32)sub_800C6D4C(r_s32(a1), negative);
            else
                w_u32(a3, (uint32)sub_800C6D4C(r_s32(a1), negative));
        }
        {
            if (native_output)
                native_output[1] = (uint32)sub_800C6D4C(r_s32(a1 + 4u), negative);
            else
                w_u32(a3 + 4u, (uint32)sub_800C6D4C(r_s32(a1 + 4u), negative));
        }
        value = sub_800C6D4C(r_s32(a1 + 8u), negative);
        first = (native_output ? (sint32)native_output[0] : r_s32(a3));
        {
            if (native_output)
                native_output[2] = (uint32)value;
            else
                w_u32(a3 + 8u, (uint32)value);
        }
        value = sub_800C6D90(first, length);
        next = (native_output ? (sint32)native_output[1] : r_s32(a3 + 4u));
        {
            if (native_output)
                native_output[0] = (uint32)value;
            else
                w_u32(a3, (uint32)value);
        }
        value = sub_800C6D90(next, length);
        next = (native_output ? (sint32)native_output[2] : r_s32(a3 + 8u));
        {
            if (native_output)
                native_output[1] = (uint32)value;
            else
                w_u32(a3 + 4u, (uint32)value);
        }
        {
            if (native_output)
                native_output[2] = (uint32)sub_800C6D90(next, length);
            else
                w_u32(a3 + 8u, (uint32)sub_800C6D90(next, length));
        }
    }
    return 1;
}

sint32 sub_800731E4(uint32 a1, sint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800731E4u, "SCUS_942.40");
    return sf_contact_resistance_values(a1, a2, a3, NULL);
}

sint32 sf_contact_resistance_native(uint32 input, sint32 amount, uint32 output[3])
{
    return sf_contact_resistance_values(input, amount, 0, output);
}

// FUNCTION_MARKER 0x800C794Cu 0x800c794c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800C794C(void)
{
    FUNCTION_MARKER(0x800C794C, "SCUS_942.40");
    sub_800DE504();
    sub_800CB5F8();
    sint16 selected = r_s16(0x8011645E);
    uint32 ordering_table = 0x8013D560 + 20 * selected;
    sub_800E8D4C(0, 0, 0, ordering_table);
    sub_800D769C();
    sub_800D769C();
    w_u16(0x8011644C, 0);
    for (sint32 offset = 180; offset >= 0; offset -= 20)
        w_u32(0x8013D560 + offset, 0);
    for (uint32 offset = 0; offset < 40; offset += 20)
    {
        uint32 descriptor = 0x8012CD10 + offset;
        w_u32(descriptor, 2);
        uint32 buffer = sub_800DE414(16);
        w_u32(descriptor + 4, buffer);
        sub_800E9C44(0, 0, descriptor);
    }
    w_u16(0x80116942, 0);
    w_u16(0x80128DD4, 0);
    w_u32(0x80128DE8, 0);
    return 0;
}

// FUNCTION_MARKER 0x80080494u 0x80080494
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80080494(uint32 index)
{
    uint32 record, element, descriptor, controller, mask, bank, column;
    sint16 bank_limit;
    FUNCTION_MARKER(0x80080494u, "SCUS_942.40");
    record = r_u32(0x80116994u) + 60u * index;
    element = r_u32(record);
    descriptor = r_u32(record + 4u);
    controller = r_u32(element + 16u);
    mask = r_u32(descriptor + 136u);
    w_u32(controller + 32u, descriptor);
    bank = r_u8(descriptor) >> 4;
    bank_limit = r_s16(0x8011606Au);
    w_u16(descriptor + 2u, (uint16)index);
    if ((sint32)bank >= bank_limit)
        sub_800DDC34(1, 0u, 0x80012350u, 345);
    for (column = 0u; column < 32u; ++column)
    {
        if ((mask & 1u) != 0u && r_u8(0x80127CA8u + 32u * bank + column) == 0u)
            sub_8008040C(column, bank);
        mask >>= 1;
    }
    return sub_80081DBC(element);
}

// FUNCTION_MARKER 0x800D0DA8u 0x800d0da8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800D0DA8(uint32 object)
{
    FUNCTION_MARKER(0x800D0DA8, "SCUS_942.40");
    // original sha256: 0b390b7476d035031f55b50fb2341dff9dcab2b90fbdaf03fdd51b4c0335a53d
    uint32 vertices = r_u32(object + 24);
    uint32 node = r_u32(object + 32);
    if (!vertices)
        return 0;
    if (!r_u32(object + 36))
        return 0;
    while (node)
    {
        uint32 animation = r_u32(node);
        uint32 kind = r_u32(animation + 40);
        node = r_u32(node + 8);
        if (!kind || kind == 0x4000)
            sub_800D0F08(object, animation, 1);
    }
    node = r_u32(object + 32);
    while (node)
    {
        uint32 animation = r_u32(node);
        uint32 kind = r_u32(animation + 40);
        node = r_u32(node + 8);
        if (kind == 0x8000)
            sub_800D0F08(object, animation, 1);
    }
    uint32 callback = r_u32(0x80116534);
    if (callback)
    {
        uint32 arguments[1] = {object};
        return sf_draft_call(callback, 1, arguments);
    }
    return 0;
}

// FUNCTION_MARKER 0x80057EF0u 0x80057ef0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static void sf_actor_alert_position_values(sint32 a1, sint32 a2, sint32 a3, sint32 a4, const uint32 *native_position)
{
    uint32 table, entity, state, flags, position = (uint32)a3;
    sint32 player;
    if (a2 < 0)
        return;
    table = r_u32(0x80115CCCu);
    player = r_s32(0x80116AB0u);
    entity = r_u32(table + 76u * (uint32)a2 + 52u);
    if (a2 == player)
    {
        if (a1 != 1)
        {
            sub_80057DD4(3, a4);
            return;
        }
        a1 = 3;
    }
    else
    {
        if (a1 == 4)
        {
            state = r_u32(entity + 28u);
            w_u16(state + 54u, (uint16)a4);
            state = r_u32(entity + 28u);
            w_u8(state + 64u, 4u);
        }
        player = r_s32(0x80116AB0u);
    }
    if (a2 != player)
    {
        state = r_u32(entity + 28u);
        if (!state)
            return;
        flags = r_u32(state + 32u);
        if ((flags & 1u) && r_s16(r_u32(entity + 20u)) != player)
            return;
    }
    if (!position && !native_position)
        position = r_u32(entity + 12u);
    if (native_position)
        sf_actor_alert_distribute_native(a1, native_position, a4, a2);
    else
        sub_80057BB4(a1, (sint32)position, a4, a2);
}

void sub_80057EF0(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    FUNCTION_MARKER(0x80057EF0u, "SCUS_942.40");
    sf_actor_alert_position_values(a1, a2, a3, a4, NULL);
}

void sf_actor_alert_position_native(sint32 mode, sint32 identity, const uint32 position[3], sint32 radius)
{
    sf_actor_alert_position_values(mode, identity, 0, radius, position);
}

// FUNCTION_MARKER 0x800DB8D4u 0x800db8d4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DB8D4(uint32 object)
{
    FUNCTION_MARKER(0x800DB8D4, "SCUS_942.40");
    if (!object)
        return 0;
    uint32 local = r_u32(object + 32);
    if (!local)
        return 43;
    uint32 parent = r_u32(local + 32);
    if (!parent)
        return 0;
    uint32 parent_local = r_u32(parent + 32);
    if (!parent_local)
        return 43;
    uint32 child = r_u32(parent_local + 40);
    if (!child)
        return 43;
    if (child == object)
    {
        uint32 next = r_u32(local + 36);
        w_u32(parent_local + 40, next);
    }
    else
    {
        uint32 previous;
        for (;;)
        {
            previous = child;
            uint32 child_local = r_u32(child + 32);
            if (!child_local)
                return 43;
            child = r_u32(child_local + 36);
            if (!child || child == object)
                break;
        }
        uint32 previous_local = r_u32(previous + 32);
        if (!previous_local)
            return 43;
        if (!r_u32(previous_local + 36))
            return 43;
        local = r_u32(object + 32);
        uint32 next = r_u32(local + 36);
        w_u32(previous_local + 36, next);
    }
    local = r_u32(object + 32);
    w_u32(local + 32, 0);
    local = r_u32(object + 32);
    w_u8(local + 44, 1);
    return 0;
}

sint32 sub_800DF600(uint32 descriptor, uint8 mode, uint32 callback)
{
    uint32 pending;
    sint32 result;
    FUNCTION_MARKER(0x800DF600, "SCUS_942.40");
    if (!descriptor)
        return 1;
    if (r_s32(descriptor + 8) < 0)
        sub_800DDC34(1, 0, 0x800139D4, 540);
    if (r_u8(0x80116604) == 1)
    {
        result = sub_800DF6EC(0);
        if (result)
            return result;
    }
    pending = r_u32(0x80116610);
    w_u32(0x80116600, descriptor);
    w_u32(0x80116608, callback);
    w_u8(0x80116605, mode);
    w_u8(0x80116604, 1);
    if (pending)
        sub_800DDC34(1, 0, 0x800139D4, 555);
    return sub_800D8930(0x800DF464, 1, 0x80116610);
}

// FUNCTION_MARKER 0x800CB118u 0x800cb118
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CB118(uint32 bytes)
{
    FUNCTION_MARKER(0x800CB118, "SCUS_942.40");
    sub_800E5000(0);
    sint32 aligned = (bytes + 8) & 0xFFFFFFF8;
    sint32 half = aligned >> 1;
    if (r_s32(0x801164A4) < half)
        sub_800DDC34(1, 0, 0x800138A4, 2107);
    if (r_u32(0x801164AC))
        sub_800DDC34(1, 0, 0x800138A4, 2108);
    uint32 available = r_u32(0x801164A4);
    uint32 first = r_u32(0x801168B8);
    uint32 other_available = r_u32(0x801164A8);
    w_u32(0x801164AC, half);
    uint32 remaining = available - half;
    uint32 current = first + remaining;
    uint32 output = current + remaining;
    w_u32(0x801164A8, other_available - half);
    w_u32(0x801164A4, remaining);
    w_u32(0x801168BC, current);
    sint32 words = aligned >> 2;
    uint32 destination = output;
    for (sint32 index = 0; index < words; ++index)
    {
        w_u32(destination, 0);
        destination += 4;
    }
    return output;
}

// FUNCTION_MARKER 0x800D7854u 0x800d7854
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800D7854(sint32 width, sint32 height, uint32 mode)
{
    FUNCTION_MARKER(0x800D7854, "SCUS_942.40");
    if (width <= 0)
        width = r_s16(0x80116890);
    if (height <= 0)
        height = r_s16(0x80116894);
    if (mode >= 2)
        mode = r_u32(0x8011656C);
    sub_800E8AC4((uint16)width, (uint16)height, 4, 1, mode == 1);
    sf_native_define_display(0, 0, 0, (uint16)height);
    uint32 center = r_u16(0x8011658C);
    w_u16(0x80116890, width);
    w_u16(0x80116894, height);
    w_u32(0x8011656C, mode);
    w_u16(0x8012C7B0, center + (uint32)(width >> 1));
    center = r_u16(0x8011658E);
    w_u16(0x8012C7B2, center + (uint32)(height >> 1));
    sub_800D7930(0);
    return 0;
}
