#include "game_draft.h"
#include "batch.h"

sint32 sub_800D9374(sint32 value, uint32 output)
{
    FUNCTION_MARKER(0x800D9374, "SCUS_942.40");
    uint32 result = SquareRoot12(value);
    w_u32(output, result);
    return 0;
}

sint32 sub_800D93A4(sint32 value, uint32 output)
{
    FUNCTION_MARKER(0x800D93A4, "SCUS_942.40");
    uint32 result = SquareRoot0(value);
    w_u32(output, result);
    return 0;
}

sint32 sub_800D93D4(sint32 y, sint32 x, uint32 output)
{
    FUNCTION_MARKER(0x800D93D4, "SCUS_942.40");
    sint32 result = ratan2(y, x);
    w_u32(output, result);
    return 0;
}

sint32 sub_800D9404(sint32 angle, uint32 output)
{
    FUNCTION_MARKER(0x800D9404, "SCUS_942.40");
    sint32 result = rsin(angle);
    w_u32(output, result);
    return 0;
}

sint32 sub_800D9434(sint32 angle, uint32 output)
{
    FUNCTION_MARKER(0x800D9434, "SCUS_942.40");
    sint32 result = rcos(angle);
    w_u32(output, result);
    return 0;
}
