#include "batch.h"

sint32 sub_800C2844(sint32 identity, sint16 index, sint16 field)
{
    FUNCTION_MARKER(0x800C2844, "SCUS_942.40");
    uint32 resource = sub_800C2EE0(identity);
    if (!resource)
        return 0;
    return sub_800C277C(resource, index, field);
}

sint32 sub_800C28A4(uint32 bank, sint16 index, sint16 field)
{
    FUNCTION_MARKER(0x800C28A4, "SCUS_942.40");
    if (bank >= 16)
        return -1;
    uint32 resource = r_u32(0x801311B0 + bank * 4);
    if (!resource)
        return -1;
    return sub_800C277C(resource, index, field);
}
