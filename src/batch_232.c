#include "game_draft.h"
#include "batch.h"

sint32 sub_80022674(sint32 amount, uint32 vector, sint32 mode, uint32 normal, uint32 output)
{
    sint32 length, factor, negative, value, input;
    uint32 axis;
    FUNCTION_MARKER(0x80022674u, "SCUS_942.40");
    if (amount <= 0 ||
        (normal && !r_u32(normal) && !r_u32(normal + 4u) && !r_u32(normal + 8u)) ||
        (vector && !r_u32(vector) && !r_u32(vector + 4u) && !r_u32(vector + 8u)))
    {
        w_u32(output, 0);
        w_u32(output + 4u, 0);
        w_u32(output + 8u, 0);
        return 1;
    }
    if (mode == 0)
    {
        sf_vector_length_guest_native(vector, &length);
        if (amount < length)
        {
            negative = (sint32)(0u - (uint32)amount);
            value = sub_800C6D4C(r_s32(vector), negative);
            w_u32(output, (uint32)value);
            value = sub_800C6D4C(r_s32(vector + 4u), negative);
            w_u32(output + 4u, (uint32)value);
            value = sub_800C6D4C(r_s32(vector + 8u), negative);
            input = r_s32(output);
            w_u32(output + 8u, (uint32)value);
            value = sub_800C6D90(input, length);
            input = r_s32(output + 4u);
            w_u32(output, (uint32)value);
            value = sub_800C6D90(input, length);
            input = r_s32(output + 8u);
            w_u32(output + 4u, (uint32)value);
            value = sub_800C6D90(input, length);
            w_u32(output + 8u, (uint32)value);
        }
        else
            sub_800D9E64(vector, output);
    }
    else if (mode == 1 || mode == 2)
    {
        factor = amount;
        if (mode == 2)
        {
            sf_vector_length_guest_native(vector, &length);
            factor = sub_800C6D4C(amount, length);
        }
        if (factor < 4096)
        {
            negative = (sint32)(0u - (uint32)factor);
            for (axis = 0; axis < 3; ++axis)
            {
                value = sub_800C6D4C(r_s32(vector + 4u * axis), negative);
                w_u32(output + 4u * axis, (uint32)value);
            }
        }
        else
            sub_800D9E64(vector, output);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        if (!r_u32(output + 4u * axis))
        {
            value = r_s32(vector + 4u * axis);
            w_u32(output + 4u * axis, value > 0 ? 0xFFFFFFFFu : (uint32)value >> 31);
        }
    }
    if (normal)
        sub_800E17C0(output, normal, output);
    return 1;
}
