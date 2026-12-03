#include "game_draft.h"
#include "batch.h"

sint32 sub_800D99C8(uint32 vector, sint32 scale, uint32 output)
{
    FUNCTION_MARKER(0x800D99C8, "SCUS_942.40");
    if (!scale)
    {
        w_u32(output + 8, 0);
        w_u32(output + 4, 0);
        w_u32(output, 0);
        return 0;
    }
    sint32 length;
    sf_vector_length_guest_native(vector, &length);
    if (scale < 0)
        scale = 0 - (uint32)scale;
    if (scale < length)
    {
        sint32 first = r_s32(vector);
        sint32 value = sub_800C6D90(first, length);
        w_u32(output, value);
        sint32 second = r_s32(vector + 4);
        value = sub_800C6D90(second, length);
        w_u32(output + 4, value);
        sint32 third = r_s32(vector + 8);
        value = sub_800C6D90(third, length);
        first = r_s32(output);
        w_u32(output + 8, value);
        value = sub_800C6D4C(first, scale);
        second = r_s32(output + 4);
        w_u32(output, value);
        value = sub_800C6D4C(second, scale);
        third = r_s32(output + 8);
        w_u32(output + 4, value);
        value = sub_800C6D4C(third, scale);
        w_u32(output + 8, value);
    }
    else
    {
        uint32 first = r_u32(vector);
        uint32 second = r_u32(vector + 4);
        uint32 third = r_u32(vector + 8);
        uint32 fourth = r_u32(vector + 12);
        w_u32(output, first);
        w_u32(output + 4, second);
        w_u32(output + 8, third);
        w_u32(output + 12, fourth);
    }
    return 0;
}

static sint32 sf_vector_clamp_outputs(uint32 vector, const uint32 *native_vector,
    sint32 scale, uint32 output, uint32 *native_output)
{
    if (!scale)
    {
        if (native_output)
        {
            native_output[2] = 0;
            native_output[1] = 0;
            native_output[0] = 0;
        }
        else
        {
            w_u32(output + 8, 0);
            w_u32(output + 4, 0);
            w_u32(output, 0);
        }
        return 0;
    }
    sint32 length;
    if (native_vector)
        sf_vector_length_native(native_vector, &length);
    else
        sf_vector_length_guest_native(vector, &length);
    if (scale < 0)
        scale = 0 - (uint32)scale;
    if (scale < length)
    {
        sint32 first = native_vector ? (sint32)native_vector[0] : r_s32(vector);
        sint32 value = sub_800C6D90(first, length);
        if (native_output)
            native_output[0] = value;
        else
            w_u32(output, value);
        sint32 second = native_vector ? (sint32)native_vector[1] : r_s32(vector + 4);
        value = sub_800C6D90(second, length);
        if (native_output)
            native_output[1] = value;
        else
            w_u32(output + 4, value);
        sint32 third = native_vector ? (sint32)native_vector[2] : r_s32(vector + 8);
        value = sub_800C6D90(third, length);
        first = native_output ? (sint32)native_output[0] : r_s32(output);
        if (native_output)
            native_output[2] = value;
        else
            w_u32(output + 8, value);
        value = sub_800C6D4C(first, scale);
        second = native_output ? (sint32)native_output[1] : r_s32(output + 4);
        if (native_output)
            native_output[0] = value;
        else
            w_u32(output, value);
        value = sub_800C6D4C(second, scale);
        third = native_output ? (sint32)native_output[2] : r_s32(output + 8);
        if (native_output)
            native_output[1] = value;
        else
            w_u32(output + 4, value);
        value = sub_800C6D4C(third, scale);
        if (native_output)
            native_output[2] = value;
        else
            w_u32(output + 8, value);
    }
    else
    {
        uint32 first = native_vector ? native_vector[0] : r_u32(vector);
        uint32 second = native_vector ? native_vector[1] : r_u32(vector + 4);
        uint32 third = native_vector ? native_vector[2] : r_u32(vector + 8);
        uint32 fourth = native_vector ? native_vector[3] : r_u32(vector + 12);
        if (native_output)
        {
            native_output[0] = first;
            native_output[1] = second;
            native_output[2] = third;
            native_output[3] = fourth;
        }
        else
        {
            w_u32(output, first);
            w_u32(output + 4, second);
            w_u32(output + 8, third);
            w_u32(output + 12, fourth);
        }
    }
    return 0;
}

sint32 sub_800D9AD0(uint32 vector, sint32 scale, uint32 output)
{
    FUNCTION_MARKER(0x800D9AD0, "SCUS_942.40");
    return sf_vector_clamp_outputs(vector, NULL, scale, output, NULL);
}

sint32 sf_vector_clamp_native(const uint32 input[4], sint32 limit, uint32 output[4])
{
    return sf_vector_clamp_outputs(0, input, limit, 0, output);
}
