#include "batch.h"

uint32 sub_800864F8(uint16 item, sint32 include_chain)
{
    FUNCTION_MARKER(0x800864F8, "SCUS_942.40");
    uint32 object = sub_80083584(item);
    if (!object)
        return 0;
    return sub_8008634C(object, include_chain);
}
