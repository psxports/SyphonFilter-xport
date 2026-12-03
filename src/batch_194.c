#include "batch.h"

sint32 sub_800DC9D8(uint32 object, uint32 reference, uint32 input)
{
    FUNCTION_MARKER(0x800DC9D8, "SCUS_942.40");
    sint32 position[3];
    sint32 result = sf_model_position_native(object, reference, position);
    uint32 adjusted[3];
    adjusted[0] = (uint32)position[0] + r_u32(input);
    adjusted[1] = (uint32)position[1] + r_u32(input + 4);
    adjusted[2] = (uint32)position[2] + r_u32(input + 8);
    if (!result)
        result = sf_model_set_position_native(object, reference, adjusted);
    return result;
}

sint32 sub_800DCACC(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DCACC, "SCUS_942.40");
    MATRIX matrix;
    sf_relative_rotation_guest_native(first, second, &matrix);
    w_u32(output, (sint32)matrix.m[0][0]);
    w_u32(output + 4, (sint32)matrix.m[1][0]);
    w_u32(output + 8, (sint32)matrix.m[2][0]);
    return 0;
}
