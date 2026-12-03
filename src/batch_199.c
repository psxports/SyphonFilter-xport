#include "batch.h"

static sint32 sf_scaled_coefficient_clamp(sint32 value)
{
    if (value > 32767)
        return 32767;
    if (value < -32767)
        return -32767;
    return value;
}

sint32 sub_800DD5BC(uint32 matrix, uint32 scale)
{
    FUNCTION_MARKER(0x800DD5BC, "SCUS_942.40");
    static const uint8 offsets[9] = {0, 6, 12, 2, 8, 14, 4, 10, 16};
    sint32 coefficient = r_s16(matrix);
    for (uint32 i = 0; i < 9; ++i)
    {
        sint32 factor = r_s32(scale + 4 * (i / 3));
        sint32 product = sub_800C6D4C(coefficient, factor);
        uint16 value = (uint16)sf_scaled_coefficient_clamp(product);
        if (i < 8)
        {
            sint32 next = r_s16(matrix + offsets[i + 1]);
            w_u16(matrix + offsets[i], value);
            coefficient = next;
        }
        else
            w_u16(matrix + offsets[i], value);
    }
    return 0;
}

sint32 sub_800DD9A8(uint32 pair, uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DD9A8, "SCUS_942.40");
    MATRIX matrix;
    sint32 result = sf_relative_transform_guest_native(first, second, &matrix);
    /* padding is discarded by the GTE rotation register */
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    VECTOR *input = (VECTOR *)psx_addr(pair, 12);
    VECTOR transformed;
    if (!input)
        abort();
    ApplyMatrixLV(&matrix, input, &transformed);
    w_u32(output, transformed.vx);
    w_u32(output + 4, transformed.vy);
    w_u32(output + 8, transformed.vz);
    w_u32(output, r_u32(output) + (uint32)matrix.t[0]);
    w_u32(output + 4, r_u32(output + 4) + (uint32)matrix.t[1]);
    w_u32(output + 8, r_u32(output + 8) + (uint32)matrix.t[2]);
    input = (VECTOR *)psx_addr(pair + 16, 12);
    if (!input)
        abort();
    ApplyMatrixLV(&matrix, input, &transformed);
    w_u32(output + 16, transformed.vx);
    w_u32(output + 20, transformed.vy);
    w_u32(output + 24, transformed.vz);
    return result;
}

sint32 sub_800DDA48(uint32 pair, uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DDA48, "SCUS_942.40");
    MATRIX matrix;
    sint32 result = sf_relative_transform_guest_native(first, second, &matrix);
    /* padding is discarded by the GTE rotation register */
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    VECTOR *input = (VECTOR *)psx_addr(pair, 12);
    VECTOR transformed;
    if (!input)
        abort();
    ApplyMatrixLV(&matrix, input, &transformed);
    w_u32(output, transformed.vx);
    w_u32(output + 4, transformed.vy);
    w_u32(output + 8, transformed.vz);
    w_u32(output, r_u32(output) + (uint32)matrix.t[0]);
    w_u32(output + 4, r_u32(output + 4) + (uint32)matrix.t[1]);
    w_u32(output + 8, r_u32(output + 8) + (uint32)matrix.t[2]);
    input = (VECTOR *)psx_addr(pair + 16, 12);
    if (!input)
        abort();
    ApplyMatrixLV(&matrix, input, &transformed);
    w_u32(output + 16, transformed.vx);
    w_u32(output + 20, transformed.vy);
    w_u32(output + 24, transformed.vz);
    return result;
}

sint32 sub_800DDAE8(uint32 pair, uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DDAE8, "SCUS_942.40");
    MATRIX matrix;
    sint32 result = sf_relative_transform_guest_native(first, second, &matrix);
    /* padding is discarded by the GTE rotation register */
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    VECTOR *input = (VECTOR *)psx_addr(pair, 12);
    VECTOR transformed;
    if (!input)
        abort();
    ApplyMatrixLV(&matrix, input, &transformed);
    w_u32(output, transformed.vx);
    w_u32(output + 4, transformed.vy);
    w_u32(output + 8, transformed.vz);
    w_u32(output, r_u32(output) + (uint32)matrix.t[0]);
    w_u32(output + 4, r_u32(output + 4) + (uint32)matrix.t[1]);
    w_u32(output + 8, r_u32(output + 8) + (uint32)matrix.t[2]);
    input = (VECTOR *)psx_addr(pair + 16, 12);
    if (!input)
        abort();
    ApplyMatrixLV(&matrix, input, &transformed);
    w_u32(output + 16, transformed.vx);
    w_u32(output + 20, transformed.vy);
    w_u32(output + 24, transformed.vz);
    return result;
}
