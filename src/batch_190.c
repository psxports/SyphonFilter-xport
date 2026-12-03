#include "game_draft.h"
#include "batch.h"

sint32 sub_800DA108(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800DA108, "SCUS_942.40");
    uint32 first = r_u32(vector + 0);
    uint32 square_first = first * first;
    uint32 second = r_u32(vector + 8);
    uint32 square_second = second * second;
    uint32 result = SquareRoot0(square_first + square_second);
    w_u32(output, result);
    return 0;
}

sint32 sub_800DA1C0(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800DA1C0, "SCUS_942.40");
    uint32 first = r_u32(vector + 0);
    uint32 square_first = first * first;
    uint32 second = r_u32(vector + 4);
    uint32 square_second = second * second;
    uint32 result = SquareRoot0(square_first + square_second);
    w_u32(output, result);
    return 0;
}

sint32 sub_800DA214(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800DA214, "SCUS_942.40");
    sint32 first = r_s32(vector + 0);
    uint32 square_first = sub_800C6D4C(first, first);
    sint32 second = r_s32(vector + 4);
    uint32 square_second = sub_800C6D4C(second, second);
    uint32 result = SquareRoot12(square_first + square_second);
    w_u32(output, result);
    return 0;
}

sint32 sub_800DA278(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800DA278, "SCUS_942.40");
    uint32 first = r_u32(vector + 4);
    uint32 square_first = first * first;
    uint32 second = r_u32(vector + 8);
    uint32 square_second = second * second;
    uint32 result = SquareRoot0(square_first + square_second);
    w_u32(output, result);
    return 0;
}

static uint32 sf_vector_yz_fixed_length_value(uint32 vector)
{
    sint32 first = r_s32(vector + 4);
    uint32 square_first = sub_800C6D4C(first, first);
    sint32 second = r_s32(vector + 8);
    uint32 square_second = sub_800C6D4C(second, second);
    return SquareRoot12(square_first + square_second);
}

sint32 sub_800DA2CC(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800DA2CC, "SCUS_942.40");
    w_u32(output, sf_vector_yz_fixed_length_value(vector));
    return 0;
}

void sf_vector_yz_fixed_length_guest_native(uint32 vector, sint32 *length)
{
    *length = sf_vector_yz_fixed_length_value(vector);
}
