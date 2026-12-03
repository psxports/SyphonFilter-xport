#include "batch.h"

/* original SCUS_942.40 800E03F8, full MIPS and pseudocode reviewed */
sint32 sub_800E03F8(uint32 point, uint32 line, uint32 output)
{
    FUNCTION_MARKER(0x800E03F8u, "SCUS_942.40");
    uint32 difference[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 left = r_u32(point + axis * 4u);
        uint32 right = r_u32(line + axis * 4u);
        difference[axis] = left - right;
    }
    sint32 normal[3];
    sf_vector_normalize_guest_output_native(line + 16u, normal);
    uint32 first_product = sub_800C6D4C((sint32)difference[0], normal[0]);
    uint32 second_product = sub_800C6D4C((sint32)difference[1], normal[1]);
    uint32 third_product = sub_800C6D4C((sint32)difference[2], normal[2]);
    uint32 projection = first_product + second_product + third_product;
    uint32 displacement[3];
    for (uint32 axis = 0; axis < 3; ++axis)
        displacement[axis] = sub_800C6D4C(normal[axis], (sint32)projection);
    uint32 nearest[3];
    for (uint32 axis = 0; axis < 3; ++axis)
        nearest[axis] = r_u32(line + axis * 4u) + displacement[axis];
    uint32 residual[3];
    for (uint32 axis = 0; axis < 3; ++axis)
        residual[axis] = r_u32(point + axis * 4u) - nearest[axis];
    sint32 length;
    sf_vector_length_native(residual, &length);
    w_u32(output, length);
    return 0;
}
