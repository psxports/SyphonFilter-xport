#include "batch.h"

uint32 sub_800175C8(void)
{
    FUNCTION_MARKER(0x800175C8, "SCUS_942.40");
    if ((uint8)sub_8006C180())
        return sub_800C8A9C(0x800175C8, 1, 0xE0C00000);
    if (r_s16(0x80130C88) == 19)
        sub_8006BE10(3, 0);
    return sub_8001748C();
}

sint32 sub_80017630(void)
{
    FUNCTION_MARKER(0x80017630, "SCUS_942.40");
    uint32 player = r_u32(0x80116B9C);
    uint32 state = r_u32(player + 24);
    if (r_s16(state + 8) <= 0)
        return sub_80017778();
    w_u8(0x801168D8, 1);
    sub_80016020(5);
    return sub_800C8A9C(0x800175C8, 1, 0xE0C00000);
}

uint32 sub_800177CC(uint32 mode)
{
    FUNCTION_MARKER(0x800177CC, "SCUS_942.40");
    uint32 position = r_u32(0x80116A60) + (mode << 4) + 12;
    if (!r_u32(position) && !r_u32(position + 4) && !r_u32(position + 8))
        return 0;
    sub_800C8A9C(0x800177A8, 1, position);
    sub_800201F0();
    return 1;
}
