#include "batch.h"

sint32 sub_800DBDF8(uint32 model, uint32 reference, uint32 input)
{
    MATRIX relative, rotation;
    uint32 x, y, z;
    sint32 result;
    FUNCTION_MARKER(0x800DBDF8u, "SCUS_942.40");
    result = sf_relative_transform_guest_native(model, reference, &relative);
    x = r_u32(input);
    y = r_u32(input + 4u);
    z = r_u32(input + 8u);
    sf_inverse_orientation_matrix_native(x, y, z, &rotation);
    /* only the low halves reach GTE control four and vector Z */
    ((uint8 *)&rotation)[18] = 0u;
    ((uint8 *)&rotation)[19] = 0u;
    ((uint8 *)&relative)[18] = 0u;
    ((uint8 *)&relative)[19] = 0u;
    /* authorized sf-relative-angle-private-translation repair */
    rotation.t[0] = 0;
    rotation.t[1] = 0;
    rotation.t[2] = 0;
    CompMatrixLV(&rotation, &relative, &relative);
    if (!result)
        result = sf_model_matrix_set_native(model, reference, &relative);
    sub_800DC678(model);
    return result;
}
