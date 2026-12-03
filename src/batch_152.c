#include "batch.h"

uint32 sub_80091B9C(sint16 event, uint32 context, uint8 mode)
{
    uint32 flag, player;
    FUNCTION_MARKER(0x80091B9C, "SCUS_942.40");
    flag = r_u8(0x80116848);
    if (!flag)
    {
        w_u32(0x80116B4C, context);
        w_u8(0x80116848, 1);
    }
    flag = r_u8(0x80116B24);
    w_u8(0x80116960, 1);
    if (!flag)
    {
        w_u8(0x80116B24, 1);
        sub_80017970(event, -1, mode);
    }
    player = r_u32(0x80116AB0);
    return sub_8006A398(player, 18);
}
