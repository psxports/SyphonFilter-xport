#include "batch.h"

static void sf_matrix_vector_to_guest(MATRIX *matrix, uint32 vector, uint32 output)
{
    VECTOR *input = (VECTOR *)psx_addr(vector, 12);
    if (!input)
        abort();
    VECTOR result;
    ApplyMatrixLV(matrix, input, &result);
    w_u32(output, result.vx);
    w_u32(output + 4u, result.vy);
    w_u32(output + 8u, result.vz);
}

/* original SCUS_942.40 matrix transforms, complete MIPS and pseudocode reviewed */
sint32 sub_800E2310(uint32 vector, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2310u, "SCUS_942.40");
    MATRIX *rotation = (MATRIX *)psx_addr(matrix, 20);
    if (!rotation)
        abort();
    sf_matrix_vector_to_guest(rotation, vector, output);
    return 0;
}

sint32 sub_800E2360(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2360u, "SCUS_942.40");
    MATRIX *rotation = (MATRIX *)psx_addr(matrix, 20);
    if (!rotation)
        abort();
    sf_matrix_vector_to_guest(rotation, input, output);
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = r_u32(output + component * 4u);
        uint32 translation = r_u32(matrix + 20u + component * 4u);
        w_u32(output + component * 4u, value + translation);
    }
    sf_matrix_vector_to_guest(rotation, input + 16u, output + 16u);
    return 0;
}

sint32 sub_800E247C(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E247Cu, "SCUS_942.40");
    MATRIX *rotation = (MATRIX *)psx_addr(matrix, 20);
    if (!rotation)
        abort();
    sf_matrix_vector_to_guest(rotation, input, output);
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = r_u32(output + component * 4u);
        uint32 translation = r_u32(matrix + 20u + component * 4u);
        w_u32(output + component * 4u, value + translation);
    }
    sf_matrix_vector_to_guest(rotation, input + 16u, output + 16u);
    return 0;
}

static sint32 sf_transform_segment_values(uint32 input, uint32 matrix, uint32 output, uint32 *native_segment, const MATRIX *native_matrix)
{
    MATRIX *rotation = native_matrix ? (MATRIX *)native_matrix : (MATRIX *)psx_addr(matrix, 20);
    if (!rotation)
        abort();
    if (native_segment)
        sf_rotate_matrix_native(rotation, native_segment);
    else
        sf_matrix_vector_to_guest(rotation, input, output);
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = native_segment ? native_segment[component] : r_u32(output + component * 4u);
        uint32 translation = native_matrix ? (uint32)native_matrix->t[component] : r_u32(matrix + 20u + component * 4u);
        if (native_segment)
            native_segment[component] = value + translation;
        else
            w_u32(output + component * 4u, value + translation);
    }
    if (native_segment)
        sf_rotate_matrix_native(rotation, native_segment + 4);
    else
        sf_matrix_vector_to_guest(rotation, input + 16u, output + 16u);
    return 0;
}

sint32 sub_800E2528(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2528u, "SCUS_942.40");
    return sf_transform_segment_values(input, matrix, output, NULL, NULL);
}

void sf_transform_segment_guest_matrix_native(uint32 segment[8], uint32 matrix)
{
    sf_transform_segment_values(0, matrix, 0, segment, NULL);
}

void sf_transform_segment_matrix_native(uint32 segment[8], const MATRIX *matrix)
{
    sf_transform_segment_values(0, 0, 0, segment, matrix);
}

sint32 sub_800E23EC(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E23ECu, "SCUS_942.40");
    /* inverse matrix pad is ignored by GTE control register 4 */
    MATRIX inverse = {0};
    sf_inverse_matrix_guest_native(matrix, &inverse);
    sf_matrix_vector_to_guest(&inverse, input, output);
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = r_u32(output + component * 4u);
        w_u32(output + component * 4u, value + inverse.t[component]);
    }
    sf_matrix_vector_to_guest(&inverse, input + 16u, output + 16u);
    return 1;
}

sint32 sub_800E2508(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2508u, "SCUS_942.40");
    sub_800E23EC(input, matrix, output);
    return 0;
}

sint32 sub_800E25B4(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E25B4u, "SCUS_942.40");
    sub_800E23EC(input, matrix, output);
    return 0;
}
