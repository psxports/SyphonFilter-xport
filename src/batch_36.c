#include "game_draft.h"

uint32 sub_8014EDBC(uint32 record)
{
    sint16 index;
    uint32 object, parameter, flags, count;
    FUNCTION_MARKER(0x8014EDBC, "FULL.INIT.OVL");
    index = r_s16(record + 2);
    w_u8(record + 34, 0);
    sub_8014EBD4(index);
    object = r_u32(record + 8);
    w_u8(record + 1, 64);
    w_u8(object + 8, r_u8(object + 8) | 8);
    flags = r_u8(record);
    parameter = r_u32(record + 24);
    w_u8(record, flags & 0x9D);
    count = r_u32(0x80116B2C);
    w_u16(parameter + 6, 0x7FFF);
    w_u16(parameter + 8, 0x7FFF);
    ++count;
    w_u32(0x80116B2C, count);
    return count;
}

uint32 sub_80152D58(void)
{
    FUNCTION_MARKER(0x80152D58, "FULL.INIT.OVL");
    w_u8(0x80116074, 1);
    return 1;
}
