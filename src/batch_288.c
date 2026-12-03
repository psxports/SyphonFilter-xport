#include "batch.h"

uint32 sub_800E9A8C(uint32 matrix)
{
    uint32 first, second, third;
    FUNCTION_MARKER(0x800E9A8C, "SCUS_942.40");
    first = r_u32(matrix);
    second = r_u32(matrix + 4);
    third = r_u32(matrix + 8);
    w_u32(0x8012FA00, first);
    w_u32(0x8012FA04, second);
    w_u32(0x8012FA08, third);
    first = r_u32(matrix + 12);
    second = r_u32(matrix + 16);
    third = r_u32(matrix + 20);
    w_u32(0x8012FA0C, first);
    w_u32(0x8012FA10, second);
    w_u32(0x8012FA14, third);
    first = r_u32(matrix + 24);
    second = r_u32(matrix + 28);
    w_u32(0x8012FA18, first);
    w_u32(0x8012FA1C, second);
    sub_800EB774(matrix);
    return first;
}
