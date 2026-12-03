#include "batch.h"

uint32 sub_8008616C(uint16 item, uint16 value)
{
    FUNCTION_MARKER(0x8008616C, "SCUS_942.40");
    uint32 object = sub_80083584(item);
    uint32 previous = 0;
    if (object)
    {
        previous = r_u16(object + 22);
        w_u16(object + 22, value);
    }
    return previous;
}
