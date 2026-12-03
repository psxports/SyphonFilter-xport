#include "game_draft.h"

static uint32 sf_triangle_add_71(uint32 left, uint32 right, uint32 site);

#include "batch.h"

uint32 sub_800D57A4(uint32 fourth_sxy, uint32 triangle)
{
    uint32 first, second, third, flags = 0;
    FUNCTION_MARKER(0x800D57A4, "SCUS_942.40");
    first = sf_gte_read_data(12);
    second = sf_gte_read_data(13);
    third = sf_gte_read_data(14);
    if (((first ^ second) & 0x8000) || ((first ^ third) & 0x8000)
        || (!triangle && ((first ^ fourth_sxy) & 0x8000)))
        flags |= 1;
    if (((first ^ second) & 0x80000000) || ((first ^ third) & 0x80000000)
        || (!triangle && ((first ^ fourth_sxy) & 0x80000000)))
        flags |= 2;
    return flags;
}

uint32 sub_8004008C(uint32 enabled)
{
    sint32 count, limit;
    uint16 handle;
    FUNCTION_MARKER(0x8004008C, "SCUS_942.40");
    if (enabled == 0)
        return 0;
    limit = r_s32(0x80116694);
    count = r_s32(0x80116690);
    if (count < limit)
    {
        sf_delayed_callback_native(r_u32(0x80116698));
        w_u32(0x80116690, 0x7FFFFFFF);
        w_u32(0x80116694, 0x7FFFFFFF);
        return 0x7FFFFFFF;
    }
    handle = r_u16(0x80115F22);
    w_u32(0x80116690, (uint32)count - 1);
    if (handle == 0xFFFF)
        return 0xFFFF;
    sub_8003FE58();
    return sub_80015364(15, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

uint32 sub_80040088(void)
{
    FUNCTION_MARKER(0x80040088u, "SCUS_942.40");
    return sub_8004008C(r_u32(SF_DRAFT_GP + 0x2C0u));
}

uint32 sub_8003FB14(uint32 skip_actor_updates)
{
    uint32 phase;
    FUNCTION_MARKER(0x8003FB14, "SCUS_942.40");
    if (skip_actor_updates == 0)
    {
        sub_80063B5C();
        sub_80062218();
    }
    sub_80030574();
    if (r_u32(0x80115F3C) == 1)
        sub_8003F634();
    if (r_u8(0x80115F17) != 0 && r_u32(0x8011BB44) != 0)
        sub_8003D100();
    sub_80045138();
    if (r_u8(0x801166A8) != 0)
        sub_8003B1FC();
    else
    {
        phase = r_u32(0x80115F3C);
        if (phase == 2 || phase == 3)
            sub_80044870();
        else if (phase == 5)
        {
            sub_80044E68();
            sub_80044900();
        }
        sub_8003DB64();
    }
    return sub_80015364(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

uint32 sub_8003FB0C(void)
{
    FUNCTION_MARKER(0x8003FB0Cu, "SCUS_942.40");
    return sub_8003FB14(r_u8(0x801168D8u));
}

static void sf_matrix_columns_71(uint32 matrix, uint32 words[5])
{
    uint32 rows[3][3], i, j;
    for (i = 0u; i < 3u; ++i)
    {
        uint32 xy, z;
        if (i == 0u)
        {
            xy = (*SF_DRAFT_PTR(uint16, matrix)) | ((*SF_DRAFT_PTR(uint32, matrix + 4u)) & 0xFFFF0000u);
            z = (*SF_DRAFT_PTR(uint32, matrix + 12u));
        }
        else if (i == 1u)
        {
            xy = (*SF_DRAFT_PTR(uint16, matrix + 2u)) | ((*SF_DRAFT_PTR(uint32, matrix + 8u)) << 16);
            z = (uint32)(sint32)(*SF_DRAFT_PTR(sint16, matrix + 14u));
        }
        else
        {
            xy = (*SF_DRAFT_PTR(uint16, matrix + 4u)) | ((*SF_DRAFT_PTR(uint32, matrix + 8u)) & 0xFFFF0000u);
            z = (*SF_DRAFT_PTR(uint32, matrix + 16u));
        }
        sf_gte_write_data(0u, xy);
        sf_gte_write_data(1u, z);
        sf_gte_execute(0x486012u);
        for (j = 0u; j < 3u; ++j)
            rows[i][j] = sf_gte_read_data(9u + j);
    }
    words[0] = (rows[0][0] & 0xFFFFu) | (rows[1][0] << 16);
    words[1] = (rows[2][0] & 0xFFFFu) | (rows[0][1] << 16);
    words[2] = (rows[1][1] & 0xFFFFu) | (rows[2][1] << 16);
    words[3] = (rows[0][2] & 0xFFFFu) | (rows[1][2] << 16);
    words[4] = rows[2][2];
}

static void sf_render_matrix_setup_values(uint32 matrix, const uint32 *native_matrix)
{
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
                uint32 value = native_matrix ? native_matrix[5 + index] : r_u32(matrix + 20 + 4 * index);
                sf_gte_write_data(9 + index, value);
            }
            sf_gte_execute(0x49E012);
            for (uint32 index = 0; index < 3; ++index)
                translation[index] = sf_gte_read_data(25 + index);
        }

        uint32 x = native_matrix ? (uint16)native_matrix[0] : r_u16(matrix);
        uint32 y = native_matrix ? native_matrix[1] : r_u32(matrix + 4);
        uint32 z = native_matrix ? native_matrix[3] : r_u32(matrix + 12);
        sf_gte_write_data(0, x | (y & 0xFFFF0000));
        sf_gte_write_data(1, z);
        sf_gte_execute(0x486012);

        x = native_matrix ? native_matrix[0] >> 16 : r_u16(matrix + 2);
        y = native_matrix ? native_matrix[2] : r_u32(matrix + 8);
        z = native_matrix ? (uint32)(sint32)(sint16)(native_matrix[3] >> 16) : (uint32)r_s16(matrix + 14);
        for (uint32 index = 0; index < 3; ++index)
            columns[0][index] = sf_gte_read_data(9 + index);
        sf_gte_write_data(0, x | (y << 16));
        sf_gte_write_data(1, z);
        sf_gte_execute(0x486012);

        x = native_matrix ? (uint16)native_matrix[1] : r_u16(matrix + 4);
        y = native_matrix ? native_matrix[2] : r_u32(matrix + 8);
        z = native_matrix ? native_matrix[4] : r_u32(matrix + 16);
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
                    sf_native_arithmetic_exception(0x800C6F44, 0x800C71B0 + 4 * index);
                translation[index] = sum;
            }
            for (uint32 index = 0; index < 5; ++index)
                xport_gte_write_control(index, words[index]);
            for (uint32 index = 0; index < 3; ++index)
                xport_gte_write_control(5 + index, translation[index]);
        }
    }
}

void sub_800C6F44(uint32 matrix)
{
    FUNCTION_MARKER(0x800C6F44, "SCUS_942.40");
    sf_render_matrix_setup_values(matrix, NULL);
}

void sf_render_matrix_setup_native(const uint32 matrix[8])
{
    sf_render_matrix_setup_values(0, matrix);
}

void sub_800D1924(uint32 matrix)
{
    FUNCTION_MARKER(0x800D1924, "SCUS_942.40");
    // original sha256: 7b37f9440be0f787ed987f11ca7b3e38d4026a56f3e7e307af82fe7e0a49e877
    uint32 controls[5], columns[3][3], words[5];
    sint32 translation[3], offset[3];
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        uint32 base = pass ? 0x1F800120 : 0x1F800100;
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
                offset[index] = r_s32(0x1F800134 + 4 * index);
            for (uint32 index = 0; index < 3; ++index)
            {
                sint64 sum = (sint64)translation[index] + offset[index];
                if (sum < (-2147483647 - 1) || sum > 2147483647)
                    xport_mips_overflow_exception(0x800D1B84 + 4 * index);
                translation[index] = sum;
            }
            for (uint32 index = 0; index < 5; ++index)
                xport_gte_write_control(index, words[index]);
            for (uint32 index = 0; index < 3; ++index)
                xport_gte_write_control(5 + index, translation[index]);
        }
    }
}

static uint32 sf_part_light_local_values(uint32 model, sint32 index, uint32 output, uint32 descriptor, uint32 *native_output)
{
    // original sha256: fe60659658e109ef104dd57af0802f5c71edb76c6cf9bdd3575adedde7e6e634
    uint32 winner = 0;
    if (index >= 0 && index < 15)
    {
        {
            if (native_output)
                native_output[3] = 255;
            else
                w_u32(output + 12, 255);
        }
        if (native_output)
        {
            GsF_LIGHT light;
            memcpy(&light, native_output, sizeof(light));
            sf_set_flat_light_native(2, &light);
        }
        else
            sub_800E95D4(2, output);
        uint32 colour = xport_gte_read_control(17) & 0xFFFF;
        for (uint32 control = 13; control <= 20; ++control)
            xport_gte_write_control(control, control == 17 ? colour : 0);
        uint32 offset = r_u32(model + 8) << 2;
        uint32 section = sf_triangle_add_71(model + 36, offset, 0x800D2C9C);
        uint32 table = r_u32(descriptor + 24);
        (void)r_u32(model + 4);
        while (index)
        {
            uint32 next = r_u32(section);
            table += 4;
            --index;
            section += next;
        }
        sub_800C6F44(r_u32(table));
        uint32 normals = r_u32(section + 52);
        uint32 vertices = section + 68;
        if (normals)
        {
            uint32 projected = r_u32(section + 8);
            uint32 normal_start = vertices;
            do
            {
                --projected;
                normal_start += 24;
            } while (projected);
            uint32 normal = normal_start;
            sint32 count = r_s16(section + 52);
            sf_gte_write_data(6, 0x34FFFFFF);
            sf_gte_write_data(8, 0);
            uint32 best = 0;
            do
            {
                sf_gte_write_data(0, r_u32(normal));
                sf_gte_write_data(1, r_u32(normal + 4));
                sf_gte_execute(0xE80413);
                uint32 intensity = sf_gte_read_data(22) & 0xFF;
                (void)sf_gte_read_data(21);
                (void)sf_gte_read_data(20);
                uint32 better = best < intensity;
                if (count == (-2147483647 - 1))
                    xport_mips_overflow_exception(0x800D2D40);
                --count;
                if (better)
                {
                    winner = normal;
                    best = intensity;
                }
                normal += 8;
            } while (count);
            if (winner)
            {
                sint64 difference = (sint64)(sint32)winner - (sint32)normal_start;
                if (difference < (-2147483647 - 1) || difference > 2147483647)
                    xport_mips_overflow_exception(0x800D2D64);
                uint32 vertex = sf_triangle_add_71((uint32)difference, vertices, 0x800D2D68);
                sint32 x = r_s16(vertex);
                sint32 y = r_s16(vertex + 2);
                sint32 z = r_s16(vertex + 4);
                {
                    if (native_output)
                        native_output[0] = x;
                    else
                        w_u32(output, x);
                }
                {
                    if (native_output)
                        native_output[1] = y;
                    else
                        w_u32(output + 4, y);
                }
                {
                    if (native_output)
                        native_output[2] = z;
                    else
                        w_u32(output + 8, z);
                }
                {
                    if (native_output)
                        native_output[3] = winner;
                    else
                        w_u32(output + 12, winner);
                }
            }
        }
    }
    sub_800E95D4(2, 0x800D2BD4);
    return winner;
}

uint32 sub_800D2BF0(uint32 model, sint32 index, uint32 output, uint32 descriptor)
{
    FUNCTION_MARKER(0x800D2BF0, "SCUS_942.40");
    return sf_part_light_local_values(model, index, output, descriptor, NULL);
}

uint32 sf_part_light_local_native(uint32 model, sint32 index, uint32 output[4], uint32 descriptor)
{
    return sf_part_light_local_values(model, index, 0, descriptor, output);
}

sint32 sub_800CD9F4(uint32 callback)
{
    FUNCTION_MARKER(0x800CD9F4, "SCUS_942.40");
    sub_800C8A9C(0x800CD90C, 0, callback);
    return sub_800CD824(callback);
}

uint32 sub_800401A0(sint16 start, sint16 limit, uint32 callback)
{
    uint32 handle, font;
    FUNCTION_MARKER(0x800401A0, "SCUS_942.40");
    w_u32(0x80116698, callback);
    w_u32(0x80116690, (uint32)(start * 20));
    font = r_u32(0x80116284);
    w_u32(0x80116694, (uint32)(limit * 20));
    handle = (uint32)sub_80085E04(font, (sint32)0x8011BFD8, -153, 50);
    w_u16(0x80115F22, (uint16)handle);
    sub_80086254(handle & 0xFFFF, 0);
    sub_80015364(15, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    sub_8003FE58();
    w_u32(0x80115F24, 5);
    return 5;
}

static sint32 sf_triangle_normalize_values(uint32 input, uint32 output, uint32 *native_vector)
{
    sint32 x = (native_vector ? (sint32)native_vector[0] : r_s32(input));
    sint32 y = (native_vector ? (sint32)native_vector[1] : r_s32(input + 4u));
    sint32 z = (native_vector ? (sint32)native_vector[2] : r_s32(input + 8u));
    uint32 ax;
    uint32 ay;
    uint32 az;
    uint32 leading;
    uint32 table_index;
    uint32 scaled[3];
    sint32 shift;
    sint32 normalization;
    sint32 sum;
    sint16 reciprocal;
    if (x == (sint32)0x80000000u)
        sf_native_arithmetic_exception(0x80077A18u, 0x80077A2Cu);
    ax = x < 0 ? 0u - (uint32)x : (uint32)x;
    if (y == (sint32)0x80000000u)
        sf_native_arithmetic_exception(0x80077A18u, 0x80077A38u);
    ay = y < 0 ? 0u - (uint32)y : (uint32)y;
    if (z == (sint32)0x80000000u)
        sf_native_arithmetic_exception(0x80077A18u, 0x80077A44u);
    az = z < 0 ? 0u - (uint32)z : (uint32)z;
    sf_gte_write_data(30u, ax | ay | az);
    shift = 18 - (sint32)sf_gte_read_data(31u);
    if (shift > 0)
    {
        x >>= (uint32)shift & 31u;
        y >>= (uint32)shift & 31u;
        z >>= (uint32)shift & 31u;
    }
    sf_gte_write_data(9u, (uint32)x);
    sf_gte_write_data(10u, (uint32)y);
    sf_gte_write_data(11u, (uint32)z);
    sf_gte_execute(0xA00428u);
    scaled[0] = sf_gte_read_data(25u);
    scaled[1] = sf_gte_read_data(26u);
    scaled[2] = sf_gte_read_data(27u);
    sum = (sint32)(scaled[0] + scaled[1] + scaled[2]);
    sf_gte_write_data(30u, (uint32)sum);
    leading = sf_gte_read_data(31u) & 0xFFFFFFFEu;
    normalization = (31 - (sint32)leading) >> 1;
    if ((sint32)leading < 24)
        table_index = (uint32)(sum >> ((24u - leading) & 31u));
    else
        table_index = (uint32)sum << ((leading - 24u) & 31u);
    reciprocal = r_s16(0x8010FF5Cu + 2u * (table_index - 64u));
    sf_gte_write_data(8u, (uint32)(sint32)reciprocal);
    sf_gte_write_data(9u, (uint32)x);
    sf_gte_write_data(10u, (uint32)y);
    sf_gte_write_data(11u, (uint32)z);
    sf_gte_execute(0x190003Du);
    scaled[0] = sf_gte_read_data(25u);
    scaled[1] = sf_gte_read_data(26u);
    scaled[2] = sf_gte_read_data(27u);
    if (native_vector)
    {
        native_vector[0] = (uint32)((sint32)scaled[0] >> ((uint32)normalization & 31u));
        native_vector[1] = (uint32)((sint32)scaled[1] >> ((uint32)normalization & 31u));
        native_vector[2] = (uint32)((sint32)scaled[2] >> ((uint32)normalization & 31u));
    }
    else
    {
    w_u32(output, (uint32)((sint32)scaled[0] >> ((uint32)normalization & 31u)));
    w_u32(output + 4u, (uint32)((sint32)scaled[1] >> ((uint32)normalization & 31u)));
    w_u32(output + 8u, (uint32)((sint32)scaled[2] >> ((uint32)normalization & 31u)));
    }
    return sum;
}

sint32 sub_80077A18(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x80077A18u, "SCUS_942.40");
    return sf_triangle_normalize_values(input, output, NULL);
}

void sf_triangle_normalize_native(uint32 vector[3])
{
    sf_triangle_normalize_values(0, 0, vector);
}

void sub_800D69D8(uint32 geometry, uint32 mode, uint32 ordering_table, uint32 uv)
{
    uint32 packet, color, first_depth, second_depth, sum, head, index;
    sint32 depth;
    FUNCTION_MARKER(0x800D69D8, "SCUS_942.40");
    color = mode ? 0x2E002800 : 0x2E282828;
    packet = r_u32(0x8012C8A0);
    sf_gte_write_data(0, r_u32(geometry));
    sf_gte_write_data(1, r_u32(geometry + 4));
    sf_gte_write_data(2, r_u32(geometry + 8));
    sf_gte_write_data(3, r_u32(geometry + 12));
    sf_gte_write_data(4, r_u32(geometry + 24));
    sf_gte_write_data(5, r_u32(geometry + 28));
    sf_gte_execute(0x280030);
    first_depth = sf_gte_read_data(16);
    second_depth = sf_gte_read_data(17);
    sum = sf_triangle_add_71(first_depth, second_depth, 0x800D6A2C);
    second_depth = sf_gte_read_data(18);
    sum = sf_triangle_add_71(sum, second_depth, 0x800D6A38);
    depth = (sint32)(sum >> 2) - 50;
    if (depth < 50 || depth >= 4097)
        return;
    sf_gte_execute(0x1400006);
    if ((sint32)sf_gte_read_data(24) < 0)
        return;
    w_u32(packet + 4, color);
    for (index = 0; index < 3; ++index)
    {
        w_u32(packet + 8 + 8 * index, sf_gte_read_data(12 + index));
        color = r_u32(uv + 4 * index);
        w_u32(packet + 12 + 8 * index, color);
    }
    sf_gte_write_data(0, r_u32(geometry + 16));
    sf_gte_write_data(1, r_u32(geometry + 20));
    sf_gte_execute(0x180001);
    w_u32(packet + 32, sf_gte_read_data(14));
    color = r_u32(uv + 12);
    w_u32(packet + 36, color);
    head = ordering_table + ((uint32)depth & 0xFFFC);
    color = r_u32(head);
    w_u32(packet, color);
    w_u8(packet + 3, 9);
    w_u32(head, packet);
    w_u8(head + 3, 0);
    w_u32(0x8012C8A0, packet + 40);
}

void sub_80077BFC(uint32 matrix)
{
    FUNCTION_MARKER(0x80077BFCu, "SCUS_942.40");
    uint32 rows[3][3];
    uint32 translation[3];
    uint32 origin[3];
    uint32 words[5];
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 packed;
    uint32 result;
    uint32 index;
    for (index = 0u; index < 5u; ++index)
        words[index] = r_u32(0x80130CD8u + 4u * index);
    for (index = 0u; index < 5u; ++index)
        xport_gte_write_control(index, words[index]);
    sf_gte_write_data(9u, r_u32(matrix + 20u));
    sf_gte_write_data(10u, r_u32(matrix + 24u));
    sf_gte_write_data(11u, r_u32(matrix + 28u));
    sf_gte_execute(0x49E012u);
    for (index = 0u; index < 3u; ++index)
        translation[index] = sf_gte_read_data(25u + index);
    first = r_u16(matrix);
    second = r_u32(matrix + 4u);
    third = r_u32(matrix + 12u);
    packed = first | (second & 0xFFFF0000u);
    sf_gte_write_data(0u, packed);
    sf_gte_write_data(1u, third);
    sf_gte_execute(0x486012u);
    first = r_u16(matrix + 2u);
    second = r_u32(matrix + 8u);
    third = (uint32)r_s16(matrix + 14u);
    packed = first | (second << 16);
    for (index = 0u; index < 3u; ++index)
        rows[0][index] = sf_gte_read_data(9u + index);
    sf_gte_write_data(0u, packed);
    sf_gte_write_data(1u, third);
    sf_gte_execute(0x486012u);
    first = r_u16(matrix + 4u);
    second = r_u32(matrix + 8u);
    third = r_u32(matrix + 16u);
    packed = first | (second & 0xFFFF0000u);
    for (index = 0u; index < 3u; ++index)
        rows[1][index] = sf_gte_read_data(9u + index);
    sf_gte_write_data(0u, packed);
    sf_gte_write_data(1u, third);
    sf_gte_execute(0x486012u);
    for (index = 0u; index < 3u; ++index)
        rows[2][index] = sf_gte_read_data(9u + index);
    words[0] = (rows[0][0] & 0xFFFFu) | (rows[1][0] << 16);
    words[1] = (rows[2][0] & 0xFFFFu) | (rows[0][1] << 16);
    words[2] = (rows[1][1] & 0xFFFFu) | (rows[2][1] << 16);
    words[3] = (rows[0][2] & 0xFFFFu) | (rows[1][2] << 16);
    words[4] = rows[2][2];
    origin[0] = r_u32(0x80130CECu);
    origin[1] = r_u32(0x80130CF0u);
    origin[2] = r_u32(0x80130CF4u);
    for (index = 0u; index < 3u; ++index)
    {
        static const uint32 sites[3] = {0x80077D54u, 0x80077D58u, 0x80077D5Cu};
        result = translation[index] + origin[index];
        if (~(translation[index] ^ origin[index]) & (translation[index] ^ result) & 0x80000000u)
            sf_native_arithmetic_exception(0x80077BFCu, sites[index]);
        translation[index] = result;
    }
    for (index = 0u; index < 5u; ++index)
        xport_gte_write_control(index, words[index]);
    for (index = 0u; index < 3u; ++index)
        xport_gte_write_control(5u + index, translation[index]);
}

static uint32 sf_triangle_add_71(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < (-2147483647 - 1) || sum > 2147483647)
        xport_mips_overflow_exception(site);
    return (uint32)sum;
}

void sub_800D1BE0(uint32 model, sint32 packed_mode, uint32 ordering_table, uint32 descriptor)
{
    uint32 section, polygons, matrix_table, staging, colors, packet, groups, i;
    uint32 words[8];
    sint32 mode = packed_mode >> 16;
    uint32 depth_bias = (uint16)packed_mode;
    FUNCTION_MARKER(0x800D1BE0, "SCUS_942.40");
    // original sha256: a2b5a42767712a0710e8b67a5c980e193b17e5a6c1a7b0635e7b36421e90ed28
    uint32 limit = r_u32(0x8011652C);
    uint32 tint = r_u32(0x80116530);
    w_u32(0x1F8000BC, 0x1F8000C0);
    w_u32(0x1F8000B0, limit);
    w_u32(0x1F8000AC, tint);
    (void)r_s16(0x8011644E);
    colors = r_u32(0x8011651C);
    for (i = 0; i < 5; ++i)
        words[i] = r_u32(0x8012DB98 + 4 * i);
    for (i = 0; i < 5; ++i)
        w_u32(0x1F800100 + 4 * i, words[i]);
    for (i = 0; i < 8; ++i)
        words[i] = r_u32(0x80130CD8 + 4 * i);
    for (i = 0; i < 8; ++i)
        w_u32(0x1F800120 + 4 * i, words[i]);
    polygons = model + 36;
    packet = r_u32(0x8012C8A0);
    uint32 section_offset = r_u32(model + 8) << 2;
    section = sf_triangle_add_71(polygons, section_offset, 0x800D1D08);
    matrix_table = r_u32(descriptor + 24);
    groups = r_u32(model + 4);
    staging = r_u32(0x800D304C);
    do
    {
        uint32 far_color, repeated, vertices, destination, count;
        sub_800D1924(r_u32(matrix_table));
        far_color = r_u32(0x1F8000AC);
        repeated = (far_color << 16) | far_color;
        uint32 light0 = r_u32(colors);
        uint32 light1 = r_u32(colors + 4);
        uint32 light2 = r_u32(colors + 8);
        xport_gte_write_control(16, light0 | (far_color << 16));
        xport_gte_write_control(17, light1 | far_color);
        xport_gte_write_control(18, repeated);
        xport_gte_write_control(19, light2 | (far_color << 16));
        xport_gte_write_control(20, repeated);
        colors += 12;
        vertices = section + 68;
        destination = staging;
        count = r_u32(section + 8);
        do
        {
            for (i = 0; i < 6; ++i)
                sf_gte_write_data(i, r_u32(vertices + 4 * i));
            sf_gte_execute(0x280030);
            --count;
            vertices += 24;
            for (i = 0; i < 3; ++i)
            {
                w_u32(destination + 12 * i, sf_gte_read_data(12 + i));
                w_u32(destination + 12 * i + 4, sf_gte_read_data(17 + i));
            }
            destination += 36;
        } while (count != 0);
        count = r_u32(section + 12);
        sf_gte_write_data(6, 0x34FFFFFF);
        sf_gte_write_data(8, 0);
        destination = staging;
        do
        {
            uint32 mask_cursor, masked_vertex;
            for (i = 0; i < 6; ++i)
                sf_gte_write_data(i, r_u32(vertices + 4 * i));
            sf_gte_execute(0xF80416);
            mask_cursor = r_u32(0x1F8000BC);
            masked_vertex = r_u32(mask_cursor);
            if (masked_vertex != 0)
            {
                for (i = 0; i < 3; ++i)
                {
                    if (vertices + 8 * i == masked_vertex)
                    {
                        sf_gte_write_data(20 + i, sf_gte_read_data(20 + i) & 0xFF0000FF);
                        mask_cursor += 4;
                        if (i != 2)
                            masked_vertex = r_u32(mask_cursor);
                        w_u32(0x1F8000BC, mask_cursor);
                    }
                }
            }
            vertices += 24;
            for (i = 0; i < 3; ++i)
                w_u32(destination + 12 * i + 8, sf_gte_read_data(20 + i));
            if (count == 0x80000000)
                xport_mips_overflow_exception(0x800D1EB0);
            --count;
            destination += 36;
        } while (count != 0);
        --groups;
        uint32 next_section = r_u32(section);
        if (groups != 0)
        {
            matrix_table += 4;
            uint32 cache_stride = 12 * r_u16(section + 52);
            staging = sf_triangle_add_71(staging, cache_stride, 0x800D1EE8);
            section += next_section;
        }
    } while (groups != 0);
    {
        uint32 remaining = r_u32(section + 4) - 1;
        uint32 base = r_u32(0x800D304C);
        do
        {
            uint32 indices0 = r_u32(polygons + 8);
            uint32 indices1 = r_u32(polygons + 12);
            uint32 first = sf_triangle_add_71(indices0 >> 16, base, 0x800D1F30);
            uint32 third = sf_triangle_add_71(indices1 >> 16, base, 0x800D1F38);
            uint32 second = sf_triangle_add_71(indices1 & 0xFFFF, base, 0x800D1F40);
            uint32 depth, tag, color0;
            sint32 area;
            sf_gte_write_data(12, r_u32(first));
            uint32 depth0 = r_u32(first + 4);
            sf_gte_write_data(13, r_u32(second));
            uint32 depth1 = r_u32(second + 4);
            sf_gte_write_data(14, r_u32(third));
            uint32 depth2 = r_u32(third + 4);
            uint32 depth_sum = sf_triangle_add_71(depth0, depth1, 0x800D1F5C);
            sf_gte_execute(0x1400006);
            depth = sf_triangle_add_71(depth_sum, depth2, 0x800D1F64) >> 2;
            if (depth != 0)
            {
                uint32 screen;
                sint32 x, y;
                if (depth >= 8185)
                    depth = 8184;
                tag = sf_triangle_add_71((depth - depth_bias) & 0xFFFFFFFC, ordering_table, 0x800D1F94);
                area = (sint32)sf_gte_read_data(24);
                uint32 texture0 = r_u32(polygons);
                uint32 texture1 = r_u32(polygons + 4);
                uint32 visible = area > 0;
                if (visible && area < 65)
                {
                    screen = sf_gte_read_data(12);
                    x = (sint16)screen;
                    y = (sint32)screen >> 16;
                    if (x <= 0)
                        x = -x;
                    if (y <= 0)
                        y = -y;
                    visible = x < 195 && y < 123;
                }
                if (visible)
                {
                    color0 = r_u32(first + 8);
                    uint32 link = r_u32(tag) & 0xFFFFFF;
                    if ((color0 >> 24) != 0)
                    {
                        if ((mode & 16) != 0)
                        {
                            if ((sint32)packet < (sint32)r_u32(0x1F8000B0))
                            {
                                w_u32(packet, link | 0x04000000);
                                w_u32(packet + 4, 0x2200FF48);
                                for (i = 0; i < 3; ++i)
                                    w_u32(packet + 8 + 4 * i, sf_gte_read_data(12 + i));
                                w_u32(tag, packet);
                                w_u8(tag + 3, 0);
                                packet += 20;
                            }
                        }
                        else
                        {
                            uint32 color1 = r_u32(second + 8), color2 = r_u32(third + 8);
                            w_u32(packet, link | 0x09000000);
                            if (mode <= 0)
                                color0 |= 0x02000000;
                            w_u32(packet + 4, color0);
                            w_u32(packet + 8, sf_gte_read_data(12));
                            w_u32(packet + 12, texture0);
                            w_u32(packet + 16, color1);
                            w_u32(packet + 20, sf_gte_read_data(13));
                            w_u32(packet + 24, texture1);
                            w_u32(packet + 28, color2);
                            w_u32(packet + 32, sf_gte_read_data(14));
                            w_u16(packet + 36, indices0);
                            w_u32(tag, packet);
                            w_u8(tag + 3, 0);
                            packet += 40;
                        }
                    }
                }
            }
            polygons += 16;
        } while (remaining-- != 0);
    }
    w_u32(0x8012C8A0, packet);
    for (i = 16; i <= 20; ++i)
        xport_gte_write_control(i, 0);
}
