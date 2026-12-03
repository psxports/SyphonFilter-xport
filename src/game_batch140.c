#include "game_draft.h"

sint32 sub_8014EE38(uint32 record, sint32 kind)
{
    uint8 flags;
    sint16 index;
    FUNCTION_MARKER(0x8014EE38, "FULL.INIT.OVL");
    index = r_s16(record + 2);
    w_u8(record + 34, 0);
    sub_8014C94C(index, 0);
    w_u8(r_u32(record + 8) + 9, 64);
    flags = r_u8(record);
    w_u8(record, flags & 0x16);
    w_u8(record, kind == 5 ? (flags & 0x16) | 0x10 : flags & 6);
    w_u8(record + 32, r_u8(record + 32) | 0x80);
    sub_80032784(record, 0x8012C8B0, 0, 0);
    w_u32(record + 16, 0);
    return sub_8014EB54(record);
}
