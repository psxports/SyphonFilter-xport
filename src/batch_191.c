#include "game_draft.h"
#include "batch.h"

sint32 sub_800DA330(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800DA330, "SCUS_942.40");
    VECTOR first, second, third;
    first.vx = r_s16(input);
    first.vy = r_s16(input + 6);
    first.vz = r_s16(input + 12);
    second.vx = r_s16(input + 2);
    second.vy = r_s16(input + 8);
    second.vz = r_s16(input + 14);
    third.vx = r_s16(input + 4);
    third.vy = r_s16(input + 10);
    third.vz = r_s16(input + 16);
    sint32 normalized[3] = {second.vx, second.vy, second.vz};
    sf_vector_normalize_native(normalized);
    second.vx = normalized[0];
    second.vy = normalized[1];
    second.vz = normalized[2];
    OuterProduct12(&first, &second, &third);
    normalized[0] = third.vx;
    normalized[1] = third.vy;
    normalized[2] = third.vz;
    sf_vector_normalize_native(normalized);
    third.vx = normalized[0];
    third.vy = normalized[1];
    third.vz = normalized[2];
    OuterProduct12(&second, &third, &first);
    w_u16(output, first.vx);
    w_u16(output + 6, first.vy);
    w_u16(output + 12, first.vz);
    w_u16(output + 2, second.vx);
    w_u16(output + 8, second.vy);
    w_u16(output + 14, second.vz);
    w_u16(output + 4, third.vx);
    w_u16(output + 10, third.vy);
    w_u16(output + 16, third.vz);
    return 0;
}
