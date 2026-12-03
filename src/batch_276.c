#include "batch.h"

sint32 sub_800DE878(uint32 object, uint32 output)
{
    uint32 bounds[8], matrix[8], position[3];
    uint32 difference, half_x, half_z;
    FUNCTION_MARKER(0x800DE878, "SCUS_942.40");
    sf_object_bounds_native(object, bounds);
    difference = bounds[4] - bounds[0];
    if ((sint32)difference >= 0)
        half_x = (sint32)difference >> 1;
    else
        half_x = 0 - (uint32)((sint32)(bounds[0] - bounds[4]) >> 1);
    difference = bounds[6] - bounds[2];
    if ((sint32)difference >= 0)
        half_z = (sint32)difference >> 1;
    else
        half_z = 0 - (uint32)((sint32)(bounds[2] - bounds[6]) >> 1);
    position[0] = bounds[0] + half_x;
    position[1] = bounds[1];
    position[2] = bounds[2] + half_z;
    sf_camera_matrix_native(r_u32(object + 12), matrix);
    sf_transform_position_matrix_native_guest(position, matrix, output);
    return 0;
}
