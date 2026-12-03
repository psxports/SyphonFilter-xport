#include "batch.h"

sint32 sub_800C3754(sint16 direction, sint16 current, sint16 target)
{
    FUNCTION_MARKER(0x800C3754, "SCUS_942.40");
    sint32 delta = target - current;
    if (direction < 0)
    {
        if (current < target)
            delta -= 360;
    }
    else if (target < current)
        delta += 360;
    return (sint16)delta;
}
