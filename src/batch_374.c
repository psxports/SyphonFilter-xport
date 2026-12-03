#include "batch.h"

void sub_8006D3BC(uint32 kind)
{
    FUNCTION_MARKER(0x8006D3BC, "SCUS_942.40");
    w_u32(0x80116800, kind);
}

uint32 sub_800D9008(uint32 model, uint32 unused, uint32 matrix)
{
    uint32 output, first, second, third, fourth;
    FUNCTION_MARKER(0x800D9008, "SCUS_942.40");
    output = r_u32(model + 16);
    first = r_u32(matrix);
    second = r_u32(matrix + 4);
    third = r_u32(matrix + 8);
    fourth = r_u32(matrix + 12);
    w_u32(output, first);
    w_u32(output + 4, second);
    w_u32(output + 8, third);
    w_u32(output + 12, fourth);
    first = r_u32(matrix + 16);
    second = r_u32(matrix + 20);
    third = r_u32(matrix + 24);
    fourth = r_u32(matrix + 28);
    w_u32(output + 16, first);
    w_u32(output + 20, second);
    w_u32(output + 24, third);
    w_u32(output + 28, fourth);
    return 0;
}

static uint32 sf_vector_shift_component(uint32 value, uint32 shift)
{
    shift &= 31;
    if ((sint32)value < 0)
    {
        value = 0u - value;
        return 0u - (uint32)((sint32)value >> shift);
    }
    return (sint32)value >> shift;
}

uint32 sub_800D9C10(uint32 input, uint32 shift, uint32 output)
{
    uint32 offset, value;
    FUNCTION_MARKER(0x800D9C10, "SCUS_942.40");
    for (offset = 0; offset < 12; offset += 4)
    {
        value = r_u32(input + offset);
        w_u32(output + offset, sf_vector_shift_component(value, shift));
    }
    return 0;
}

void sf_vector_shift_native(const sint32 input[3], uint32 shift, sint32 output[3])
{
    uint32 axis;
    for (axis = 0; axis < 3; ++axis)
        output[axis] = sf_vector_shift_component(input[axis], shift);
}

uint32 sub_80102460(void)
{
    FUNCTION_MARKER(0x80102460, "SCUS_942.40");
    return r_u32(0x80115C58);
}
