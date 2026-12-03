#include "batch.h"

/* original SCUS_942.40 vector projection functions, complete MIPS and pseudocode reviewed */
sint32 sub_800E17C0(uint32 vector, uint32 axis, uint32 output)
{
    FUNCTION_MARKER(0x800E17C0u, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 component = 0; component < 3; ++component)
    {
        sint32 left = r_s32(vector + component * 4u);
        sint32 right = r_s32(axis + component * 4u);
        dot += sub_800C6D4C(left, right);
    }
    uint32 projection[3];
    for (uint32 component = 0; component < 3; ++component)
        projection[component] = sub_800C6D4C(r_s32(axis + component * 4u), (sint32)dot);
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = r_u32(vector + component * 4u);
        w_u32(output + component * 4u, value - projection[component]);
    }
    return 0;
}

sint32 sub_800E18B4(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800E18B4u, "SCUS_942.40");
    VECTOR reference;
    reference.vx = r_s32(0x800139ECu);
    reference.vy = r_s32(0x800139F0u);
    reference.vz = r_s32(0x800139F4u);
    reference.pad = r_s32(0x800139F8u);
    VECTOR *first_vector = (VECTOR *)psx_addr(first, 12);
    if (!first_vector)
        abort();
    VECTOR cross;
    OuterProduct12(&reference, first_vector, &cross);
    VECTOR *second_vector = (VECTOR *)psx_addr(second, 12);
    if (!second_vector)
        abort();
    VECTOR plane;
    OuterProduct12(&cross, second_vector, &plane);
    uint32 x = r_u32(first);
    w_u32(output, x);
    uint32 z = r_u32(first + 8u);
    w_u32(output + 8u, z);
    uint32 plane_x = plane.vx;
    uint32 plane_z = plane.vz;
    if (!plane_x && !plane_z)
    {
        w_u32(output + 4u, 0);
        return 0;
    }
    uint32 absolute_x = (sint32)plane_x < 0 ? 0u - plane_x : plane_x;
    uint32 absolute_z = (sint32)plane_z < 0 ? 0u - plane_z : plane_z;
    sint32 numerator;
    sint32 denominator;
    if ((sint32)absolute_x < (sint32)absolute_z)
    {
        numerator = sub_800C6D4C((sint32)z, plane.vy);
        denominator = plane.vz;
    }
    else
    {
        numerator = sub_800C6D4C(r_s32(output), plane.vy);
        denominator = plane.vx;
    }
    w_u32(output + 4u, sub_800C6D90(numerator, denominator));
    return 0;
}

sint32 sub_800E19F0(uint32 vector, uint32 axis, uint32 output)
{
    FUNCTION_MARKER(0x800E19F0u, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 component = 0; component < 3; ++component)
    {
        sint32 left = r_s32(vector + component * 4u);
        sint32 right = r_s32(axis + component * 4u);
        dot += sub_800C6D4C(left, right);
    }
    uint32 projection[3];
    for (uint32 component = 0; component < 3; ++component)
        projection[component] = sub_800C6D4C(r_s32(axis + component * 4u), (sint32)dot);
    sint32 residual[3];
    for (uint32 component = 0; component < 3; ++component)
        residual[component] = (sint32)(r_u32(vector + component * 4u) - projection[component]);
    if (!residual[0] && !residual[1] && !residual[2])
    {
        w_u32(output, 0);
        w_u32(output + 4u, 0);
        w_u32(output + 8u, 0);
        return 1;
    }
    sf_vector_normalize_native(residual);
    sint32 length;
    sf_vector_length_guest_native(vector, &length);
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = sub_800C6D4C(residual[component], length);
        w_u32(output + component * 4u, value);
    }
    return 0;
}
