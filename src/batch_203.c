#include "batch.h"

/* original SCUS_942.40 800E055C, full MIPS and pseudocode reviewed */
static uint32 sf_plane_signed_distance_value(uint32 point, uint32 plane)
{
    uint32 difference[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 left = r_u32(point + axis * 4u);
        uint32 right = r_u32(plane + axis * 4u);
        difference[axis] = left - right;
    }
    uint32 sum = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 normal = r_s32(plane + 16u + axis * 4u);
        sum += sub_800C6D4C((sint32)difference[axis], normal);
    }
    return sum;
}

sint32 sub_800E055C(uint32 point, uint32 plane, uint32 output)
{
    FUNCTION_MARKER(0x800E055Cu, "SCUS_942.40");
    w_u32(output, sf_plane_signed_distance_value(point, plane));
    return 0;
}

void sf_plane_signed_distance_guest_native(uint32 point, uint32 plane, uint32 *distance)
{
    *distance = sf_plane_signed_distance_value(point, plane);
}

/* original SCUS_942.40 800E060C, full MIPS and pseudocode reviewed */
sint32 sub_800E060C(uint32 point, uint32 origin, uint32 normal, uint32 output)
{
    FUNCTION_MARKER(0x800E060Cu, "SCUS_942.40");
    uint32 difference[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 left = r_u32(point + axis * 4u);
        uint32 right = r_u32(origin + axis * 4u);
        difference[axis] = left - right;
    }
    uint32 sum = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 component = r_s32(normal + axis * 4u);
        sum += sub_800C6D4C((sint32)difference[axis], component);
    }
    w_u32(output, sum);
    return 0;
}

/* original SCUS_942.40 800E06B8, full MIPS and pseudocode reviewed */
sint32 sub_800E06B8(uint32 point, uint32 plane, uint32 output)
{
    FUNCTION_MARKER(0x800E06B8u, "SCUS_942.40");
    uint32 difference[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 left = r_u32(point + axis * 4u);
        uint32 right = r_u32(plane + axis * 4u);
        difference[axis] = left - right;
    }
    sint32 fitted_difference[3];
    sf_vector_fit_native(difference, fitted_difference);
    sint32 fitted_normal[3];
    sf_vector_fit_guest_native(plane + 16u, fitted_normal);
    uint32 sum = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
        sum += sub_800C6D4C(fitted_difference[axis], fitted_normal[axis]);
    w_u32(output, sum);
    sint32 sign = sum ? ((sint32)sum < 0 ? -1 : 1) : 0;
    w_u32(output, sign);
    return 0;
}

/* original SCUS_942.40 800E0798, full MIPS and pseudocode reviewed */
sint32 sub_800E0798(uint32 vector, uint32 normal, uint32 output)
{
    FUNCTION_MARKER(0x800E0798u, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 left = r_s32(vector + axis * 4u);
        sint32 right = r_s32(normal + axis * 4u);
        dot += sub_800C6D4C(left, right);
    }
    uint32 displacement[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 component = r_s32(normal + axis * 4u);
        displacement[axis] = sub_800C6D4C(component, (sint32)(dot << 1));
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 value = r_u32(vector + axis * 4u);
        w_u32(output + axis * 4u, value - displacement[axis]);
    }
    return 0;
}

/* original SCUS_942.40 800E0890, full MIPS and pseudocode reviewed */
sint32 sub_800E0890(uint32 vector, uint32 normal, uint32 output)
{
    FUNCTION_MARKER(0x800E0890u, "SCUS_942.40");
    sint32 normalized[3];
    sf_vector_normalize_guest_output_native(normal, normalized);
    uint32 dot = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
        dot += sub_800C6D4C(r_s32(vector + axis * 4u), normalized[axis]);
    uint32 displacement[3];
    for (uint32 axis = 0; axis < 3; ++axis)
        displacement[axis] = sub_800C6D4C(normalized[axis], (sint32)(dot << 1));
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 value = r_u32(vector + axis * 4u);
        w_u32(output + axis * 4u, value - displacement[axis]);
    }
    return 0;
}
