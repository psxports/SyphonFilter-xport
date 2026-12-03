#include "batch.h"

void sub_800C18E8(sint32 identity, sint16 index, sint16 target, sint16 duration, sint16 mode)
{
    FUNCTION_MARKER(0x800C18E8, "SCUS_942.40");
    uint32 resource = sub_800C2EE0(identity);
    if (resource)
        sub_800C12E4(resource, index, target, duration, mode);
}

void sub_800C1964(uint32 bank, sint16 index, sint16 target, sint16 duration, sint16 mode)
{
    FUNCTION_MARKER(0x800C1964, "SCUS_942.40");
    if (bank >= 16)
        return;
    uint32 slot = 0x801311B0 + bank * 4;
    uint32 resource = r_u32(slot);
    if (resource)
        sub_800C12E4(r_u32(slot), index, target, duration, mode);
}

sint32 sub_800C1A98(sint32 identity, sint16 index, sint16 field)
{
    FUNCTION_MARKER(0x800C1A98, "SCUS_942.40");
    uint32 resource = sub_800C2EE0(identity);
    if (!resource)
        return 0;
    return sub_800C19D0(resource, index, field);
}

sint32 sub_800C1AF8(uint32 bank, sint16 index, sint16 field)
{
    FUNCTION_MARKER(0x800C1AF8, "SCUS_942.40");
    if (bank >= 16)
        return -1;
    uint32 resource = r_u32(0x801311B0 + bank * 4);
    if (!resource)
        return -1;
    return sub_800C19D0(resource, index, field);
}
