#include "batch.h"

sint32 sub_800DC610(uint32 object)
{
    FUNCTION_MARKER(0x800DC610, "SCUS_942.40");
    if (!object)
        return 24;
    uint32 local = r_u32(object + 32);
    if (local)
    {
        sub_800DA330(local, local);
        local = r_u32(object + 32);
        w_u8(local + 44, 1);
    }
    else
        sub_800DA330(object, object);
    return 0;
}

sint32 sub_800DC978(uint32 object, uint32 position)
{
    FUNCTION_MARKER(0x800DC978, "SCUS_942.40");
    return sub_800DC8AC(object, object, position);
}

sint32 sub_800DCA6C(uint32 object, uint32 position)
{
    FUNCTION_MARKER(0x800DCA6C, "SCUS_942.40");
    return sub_800DC9D8(object, object, position);
}
