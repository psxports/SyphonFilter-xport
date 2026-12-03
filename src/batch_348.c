#include "batch.h"

uint32 sub_800E8934(uint16 width, uint16 height, uint16 flags, uint16 dither, uint16 rgb24)
{
    FUNCTION_MARKER(0x800E8934, "SCUS_942.40");
    sub_800E89A8(width, height, flags, (uint8)dither, rgb24);
    sub_800E9D64();
    w_u16(0x8013C5B4, 0);
    sub_800E8B2C(width, height);
    sub_800E8FA4();
    return sub_800E8E94();
}

uint32 sub_800E89A8(uint16 width, uint16 height, uint32 flags, uint8 dither, uint16 rgb24)
{
    FUNCTION_MARKER(0x800E89A8, "SCUS_942.40");
    sub_800E4C84(((flags >> 4) & 3) == 3 ? 3 : 0);
    w_u16(0x8012F042, 0);
    w_u16(0x8012F040, 0);
    w_u16(0x8012F04A, 0);
    w_u16(0x8012F048, 0);
    w_u16(0x8012F046, 0);
    w_u16(0x8012F044, 0);
    w_u16(0x8012F04C, 0);
    w_u8(0x8012F04E, dither);
    w_u8(0x8012F04F, 0);
    w_u8(0x8012F050, 0);
    sub_800E5664(0x8012F038);
    w_u16(0x8012F098, 0);
    w_u16(0x8012F09A, 0);
    w_u16(0x8012F09C, width);
    w_u16(0x8012F09E, height);
    w_u16(0x8012F0A0, 0);
    w_u16(0x8012F0A2, 0);
    w_u16(0x8012F0A4, 0);
    w_u16(0x8012F0A6, 0);
    if (sub_800E4C68() == 1)
    {
        w_u16(0x8012F0A2, 24);
        w_u8(0x8012F0AA, 1);
    }
    w_u8(0x8012F0A8, flags & 1);
    w_u16(0x8013C638, flags & 4);
    w_u8(0x8012F0A9, rgb24);
    return sub_800E5830(0x8012F098);
}
