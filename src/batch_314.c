#include "batch.h"

static sint32 sf_model_rotate_values(uint32 model, uint32 reference, uint32 input, const uint32 *angles)
{
    MATRIX relative, rotation;
    uint16 coefficients[9];
    uint32 x, y, z, row, column;
    sint32 result;
    result = sf_relative_rotation_guest_native(model, reference, &relative);
    x = angles ? angles[0] : r_u32(input);
    y = angles ? angles[1] : r_u32(input + 4u);
    z = angles ? angles[2] : r_u32(input + 8u);
    sf_inverse_orientation_matrix_native(x, y, z, &rotation);
    /* only the low halves reach GTE control four and vector Z */
    ((uint8 *)&rotation)[18] = 0u;
    ((uint8 *)&rotation)[19] = 0u;
    ((uint8 *)&relative)[18] = 0u;
    ((uint8 *)&relative)[19] = 0u;
    MulMatrix0(&rotation, &relative, &relative);
    if (!result)
    {
        for (row = 0u; row < 3u; ++row)
            for (column = 0u; column < 3u; ++column)
                coefficients[3u * row + column] = (uint16)relative.m[row][column];
        result = sf_model_rotation_native(model, reference, coefficients);
    }
    sub_800DC678(model);
    return result;
}

sint32 sub_800DBD18(uint32 model, uint32 reference, uint32 input)
{
    FUNCTION_MARKER(0x800DBD18u, "SCUS_942.40");
    return sf_model_rotate_values(model, reference, input, NULL);
}

uint32 sf_model_rotate_native(uint32 model, const uint32 angles[3])
{
    return (uint32)sf_model_rotate_values(model, model, 0, angles);
}
