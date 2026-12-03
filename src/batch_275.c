#include "batch.h"

sint32 sub_800DC678(uint32 object)
{
    FUNCTION_MARKER(0x800DC678, "SCUS_942.40");
    uint32 local;
    if (!object)
        return 24;
    local = r_u32(object + 32);
    if (local)
    {
        sub_800EA514(local, local);
        local = r_u32(object + 32);
        w_u8(local + 44, 1);
    }
    else
        sub_800EA514(object, object);
    return 0;
}
