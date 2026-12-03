#include "batch.h"

/* original SCUS_942.40 vector and polygon normals, complete MIPS and pseudocode reviewed */
sint32 sub_800E1B60(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E1B60u, "SCUS_942.40");
    sint32 y = r_s32(vector + 4u);
    uint32 square = sub_800C6D4C(y, y);
    sub_800D9374((sint32)(4096u - square), output + 4u);
    if (!r_u32(output + 4u))
    {
        w_u32(output, 0);
        w_u32(output + 8u, 0);
        return 0;
    }
    uint32 x = r_u32(vector);
    y = r_s32(vector + 4u);
    sint32 product = sub_800C6D4C((sint32)(0u - x), y);
    sint32 denominator = r_s32(output + 4u);
    w_u32(output, sub_800C6D90(product, denominator));
    uint32 z = r_u32(vector + 8u);
    y = r_s32(vector + 4u);
    product = sub_800C6D4C((sint32)(0u - z), y);
    denominator = r_s32(output + 4u);
    w_u32(output + 8u, sub_800C6D90(product, denominator));
    return 0;
}

sint32 sub_800E1D18(uint32 polygon)
{
    FUNCTION_MARKER(0x800E1D18u, "SCUS_942.40");
    sint32 result = sub_800E1D6C(polygon);
    if (!result)
    {
        sub_800C720C(polygon + 0x44u, polygon + 0x44u);
        w_u8(polygon + 0x54u, 1);
    }
    return result;
}

sint32 sub_800E1D6C(uint32 polygon)
{
    FUNCTION_MARKER(0x800E1D6Cu, "SCUS_942.40");
    if (r_u32(polygon) - 3u >= 2u)
        return 1;
    uint32 first[3];
    uint32 second[3];
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 vertex = r_u32(polygon + 36u + component * 4u);
        uint32 origin = r_u32(polygon + 20u + component * 4u);
        first[component] = vertex - origin;
    }
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 vertex = r_u32(polygon + 4u + component * 4u);
        uint32 origin = r_u32(polygon + 20u + component * 4u);
        second[component] = vertex - origin;
    }
    sint32 fitted_first[3];
    sint32 fitted_second[3];
    sf_vector_fit_native(first, fitted_first);
    sf_vector_fit_native(second, fitted_second);
    VECTOR left = {fitted_first[0], fitted_first[1], fitted_first[2], 0};
    VECTOR right = {fitted_second[0], fitted_second[1], fitted_second[2], 0};
    VECTOR normal;
    OuterProduct12(&left, &right, &normal);
    w_u32(polygon + 0x44u, normal.vx);
    w_u32(polygon + 0x48u, normal.vy);
    w_u32(polygon + 0x4Cu, normal.vz);
    w_u8(polygon + 0x54u, 0);
    return 0;
}
