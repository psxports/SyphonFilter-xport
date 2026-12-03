#include "game_draft.h"
#include "batch.h"

sint32 sub_80016CEC(uint32 position, uint32 angle)
{
    sint32 x, z, value;
    FUNCTION_MARKER(0x80016CECu, "SCUS_942.40");
    x = r_s32(position);
    z = r_s32(position + 8u);
    value = sub_800EC124(x, z);
    w_u32(angle, (uint32)value);
    return 0;
}
