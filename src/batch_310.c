#include "game_draft.h"
#include "batch.h"

sint32 sub_800E0CC4(uint32 vector, uint32 output)
{
    sint32 length, x, angle;
    FUNCTION_MARKER(0x800E0CC4, "SCUS_942.40");
    sf_vector_yz_fixed_length_guest_native(vector, &length);
    x = r_s32(vector);
    angle = sub_800EC124(x, length);
    w_u32(output, angle);
    return 0;
}

sint32 sub_800E1290(uint32 object, sint32 twist, uint32 output)
{
    sint32 normalized[3];
    uint32 coordinate;
    FUNCTION_MARKER(0x800E1290, "SCUS_942.40");
    sf_vector_normalize_guest_output_native(object + 16, normalized);
    sf_direction_twisted_basis_native(normalized, twist, output);
    coordinate = r_u32(object);
    w_u32(output + 20, coordinate);
    coordinate = r_u32(object + 4);
    w_u32(output + 24, coordinate);
    coordinate = r_u32(object + 8);
    w_u32(output + 28, coordinate);
    return 1;
}
