#include "batch.h"

sint32 sub_800C37C4(sint16 angle, sint16 delta)
{
    FUNCTION_MARKER(0x800C37C4, "SCUS_942.40");
    sint16 result = (sint16)(angle + delta);
    if (result < 0)
        return result + 360;
    if (result >= 361)
        return result - 360;
    return result;
}
