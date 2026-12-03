#include "batch.h"

sint32 sub_800C2DB4(sint32 duration)
{
    FUNCTION_MARKER(0x800C2DB4, "SCUS_942.40");
    uint32 task = sub_800C484C(11, 0, 100);
    if (!duration)
    {
        sub_800C4978((sint32)task);
        return sub_800F74F4(0, 0, 0);
    }
    if (!task)
        task = sub_800C46F0(11, 0, 100);
    if (duration > 127)
    {
        sint32 interval = duration / 127;
        w_u16(task + 14, 1);
        w_u16(task + 8, interval);
        uint16 saved_interval = r_u16(task + 8);
        w_u16(task + 10, -1);
        w_u16(task + 12, saved_interval);
        w_u16(task + 16, 0);
        return -1;
    }
    sint32 step = -127 / duration;
    w_u16(task + 14, 0);
    w_u16(task + 10, step);
    w_u16(task + 16, 0);
    return step;
}
