#include "game_draft.h"
#include "batch.h"

uint32 sub_800D8548(uint32 slot, uint32 output)
{
    FUNCTION_MARKER(0x800D8548, "SCUS_942.40");
    if (slot >= 8)
    {
        sub_800DDC34(1, 0, 0x800138DC, 718);
        return 1;
    }
    uint8 status = r_u8(0x80122478 + slot * 60);
    w_u8(output, status);
    return 0;
}

uint32 sub_800D86A4(void)
{
    FUNCTION_MARKER(0x800D86A4, "SCUS_942.40");
    PadStopCom();
    return 0;
}
