#include "game_draft.h"
#include "batch.h"

static void sf_vector_fit_outputs(uint32 input, const uint32 *native_input,
    uint32 output, sint32 *native_output)
{
    sint32 x = native_input ? (sint32)native_input[0] : r_s32(input);
    sint32 z = native_input ? (sint32)native_input[2] : r_s32(input + 8);
    if (x < 0)
        x = 0 - (uint32)x;
    sint32 y = native_input ? (sint32)native_input[1] : r_s32(input + 4);
    if (z < 0)
        z = 0 - (uint32)z;
    if (y < 0)
        y = 0 - (uint32)y;
    sint32 maximum = x;
    if (maximum < y)
        maximum = y;
    if (maximum < z)
        maximum = z;
    sint32 shift;
    if (maximum <= 4096)
        shift = 8;
    else if (maximum <= 0x40000)
        shift = 2;
    else if (maximum <= 0x1000000)
        shift = -4;
    else
        shift = -11;
    for (uint32 index = 0; index != 3; ++index)
    {
        uint32 value = native_input ? native_input[index] : r_u32(input + index * 4);
        if (shift >= 0)
            value <<= shift;
        else
            value = (sint32)value >> -shift;
        if (native_output)
            native_output[index] = value;
        else
            w_u32(output + index * 4, value);
    }
}

sint32 sub_800D9C90(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800D9C90, "SCUS_942.40");
    sf_vector_fit_outputs(input, NULL, output, NULL);
    return 0;
}

void sf_vector_fit_native(const uint32 input[3], sint32 output[3])
{
    sf_vector_fit_outputs(0, input, 0, output);
}

void sf_vector_fit_guest_native(uint32 input, sint32 output[3])
{
    sf_vector_fit_outputs(input, NULL, 0, output);
}

sint32 sub_800D9E64(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800D9E64, "SCUS_942.40");
    for (uint32 index = 0; index != 3; ++index)
    {
        uint32 value = r_u32(input + index * 4);
        w_u32(output + index * 4, 0 - value);
    }
    return 0;
}
