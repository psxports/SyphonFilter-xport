#include "game_draft.h"
#include "batch.h"

uint32 sub_800CC790(uint32 duration)
{
    FUNCTION_MARKER(0x800CC790, "SCUS_942.40");
    w_u32(0x80116470, duration);
    w_u32(0x800D37F0, 120);
    return 120;
}
