#include "batch.h"

sint32 sub_800DE058(uint32 object)
{
    FUNCTION_MARKER(0x800DE058, "SCUS_942.40");
    if (object + 12 == 0)
        return 19;
    uint32 loaded = r_u8(object + 9);
    if (loaded != 1)
        return 25;
    uint32 slot = r_u32(object + 4);
    if (slot && r_u8(slot + 4) == loaded)
        return 0;
    slot = r_u32(object + 4);
    w_u8(slot + 4, 1);
    PSX_RECT rectangle;
    rectangle.x = (sint16)r_u16(object + 16);
    rectangle.y = (sint16)r_u16(object + 18);
    rectangle.w = (sint16)r_u16(object + 20);
    rectangle.h = (sint16)r_u16(object + 22);
    slot = r_u32(object + 4);
    sint32 x = r_s16(slot);
    sint32 y = r_s16(slot + 2);
    MoveImage(&rectangle, x, y);
    return 0;
}
