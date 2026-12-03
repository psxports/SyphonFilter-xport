#include "batch.h"

void sub_800C0EB0(uint32 resource, sint16 index, sint16 target, sint16 duration, sint16 mode)
{
    FUNCTION_MARKER(0x800C0EB0, "SCUS_942.40");
    if (index == -1 || !resource)
        return;
    uint32 records = r_u32(resource + 4);
    uint32 row = records + index * 24;
    if (target == -1)
        target = r_u8(row + 12);
    sint32 stop = target == -3;
    if (stop)
        target = 0;
    if (!r_u32(0x801163C4))
    {
        w_u8(row + 9, target);
        return;
    }
    if (!duration)
    {
        uint32 task = sub_800C484C(10, (sint32)resource, index);
        sub_800C4978((sint32)task);
        w_u8(row + 9, target);
        sub_800C0D4C();
        if (stop)
            sub_800C0C74();
        return;
    }
    sint16 delta = (sint16)(target - r_u8(row + 9));
    if (!delta)
        return;
    uint32 task = sub_800C484C(10, (sint32)resource, index);
    if (mode == 3 && task)
    {
        sint16 remaining = (sint16)(target - r_u16(task + 16));
        if (!remaining)
        {
            w_u8(row + 9, target);
            sub_800C0D4C();
            if (stop)
                sub_800C0C74();
            sub_800C4978((sint32)task);
            return;
        }
        sint32 adjusted = delta * duration / remaining;
        if (adjusted < 0)
            adjusted = -adjusted;
        duration = (sint16)adjusted;
        if (duration <= 0)
            duration = 1;
    }
    if (!task)
        task = sub_800C46F0(10, (sint32)resource, index);
    sint32 magnitude = delta;
    if (magnitude < 0)
        magnitude = -magnitude;
    if (magnitude < duration)
    {
        sint32 interval = duration / delta;
        if (interval < 0)
            interval = -interval;
        w_u16(task + 8, interval);
        uint16 saved_interval = r_u16(task + 8);
        w_u16(task + 14, 1);
        w_u16(task + 12, saved_interval);
        uint8 current = r_u8(records + index * 24 + 9);
        w_u16(task + 10, target < current ? -1 : 1);
    }
    else
    {
        sint32 step = delta / duration;
        w_u16(task + 14, 0);
        w_u16(task + 10, step);
    }
    w_u16(task + 16, target);
    w_u16(task + 20, stop);
}
