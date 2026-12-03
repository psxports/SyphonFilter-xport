#include "game_draft.h"
#include "batch.h"

static void sf_apply_matrix_lv_result(uint32 matrix, uint32 vector, uint32 output)
{
    MATRIX *native_matrix = (MATRIX *)psx_addr(matrix, 20);
    VECTOR *native_vector = (VECTOR *)psx_addr(vector, 12);
    VECTOR result;
    if (!native_matrix || !native_vector)
        abort();
    ApplyMatrixLV(native_matrix, native_vector, &result);
    w_u32(output, result.vx);
    w_u32(output + 4, result.vy);
    w_u32(output + 8, result.vz);
}

sint32 sub_800D9EA8(uint32 matrix, uint32 reference, uint32 output, uint32 vector)
{
    FUNCTION_MARKER(0x800D9EA8, "SCUS_942.40");
    bool equal = true;
    for (uint32 offset = 0; offset != 16; offset += 4)
    {
        uint32 first = r_u32(matrix + offset);
        uint32 second = r_u32(reference + offset);
        if (first != second)
        {
            equal = false;
            break;
        }
    }
    if (equal)
    {
        sint32 first = r_s16(matrix + 16);
        sint32 second = r_s16(reference + 16);
        equal = first == second;
    }
    if (equal)
    {
        uint32 first = r_u32(vector);
        uint32 second = r_u32(vector + 4);
        uint32 third = r_u32(vector + 8);
        uint32 fourth = r_u32(vector + 12);
        w_u32(output, first);
        w_u32(output + 4, second);
        w_u32(output + 8, third);
        w_u32(output + 12, fourth);
    }
    else
        sf_apply_matrix_lv_result(matrix, vector, output);
    return 0;
}

sint32 sub_800D9F5C(uint32 matrix, uint32 reference, uint32 output, uint32 vector)
{
    FUNCTION_MARKER(0x800D9F5C, "SCUS_942.40");
    bool equal = true;
    for (uint32 offset = 0; offset != 16; offset += 4)
    {
        uint32 first = r_u32(matrix + offset);
        uint32 second = r_u32(reference + offset);
        if (first != second)
        {
            equal = false;
            break;
        }
    }
    if (equal)
    {
        sint32 first = r_s16(matrix + 16);
        sint32 second = r_s16(reference + 16);
        equal = first == second;
    }
    if (equal)
    {
        uint32 first = r_u32(vector);
        uint32 second = r_u32(vector + 4);
        uint32 third = r_u32(vector + 8);
        uint32 fourth = r_u32(vector + 12);
        w_u32(output, first);
        w_u32(output + 4, second);
        w_u32(output + 8, third);
        w_u32(output + 12, fourth);
    }
    else
    {
        uint32 result[3];
        sf_apply_transpose_matrix_lv_guest_native(matrix, vector, result);
        w_u32(output, result[0]);
        w_u32(output + 4, result[1]);
        w_u32(output + 8, result[2]);
    }
    return 0;
}

sint32 sub_800DA004(uint32 vector, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800DA004, "SCUS_942.40");
    sf_apply_matrix_lv_result(matrix, vector, output);
    uint32 x = r_u32(output);
    uint32 translation_x = r_u32(matrix + 20);
    w_u32(output, x + translation_x);
    uint32 y = r_u32(output + 4);
    uint32 translation_y = r_u32(matrix + 24);
    uint32 z = r_u32(output + 8);
    w_u32(output + 4, y + translation_y);
    uint32 translation_z = r_u32(matrix + 28);
    w_u32(output + 8, z + translation_z);
    return 0;
}
