#include "batch.h"

void sub_800C214C(sint32 identity, sint16 index, sint16 target, sint16 direction, sint16 steps)
{
    FUNCTION_MARKER(0x800C214C, "SCUS_942.40");
    uint32 resource = sub_800C2EE0(identity);
    if (resource)
        sub_800C1CE0(resource, index, target, direction, steps);
}

void sub_800C21C8(uint32 bank, sint16 index, sint16 target, sint16 direction, sint16 steps)
{
    FUNCTION_MARKER(0x800C21C8, "SCUS_942.40");
    if (bank >= 16)
        return;
    uint32 slot = 0x801311B0 + bank * 4;
    uint32 resource = r_u32(slot);
    if (resource)
        sub_800C1CE0(r_u32(slot), index, target, direction, steps);
}

void sub_800C2694(sint32 identity, sint16 index, sint16 target, sint16 duration, sint16 mode)
{
    FUNCTION_MARKER(0x800C2694, "SCUS_942.40");
    uint32 resource = sub_800C2EE0(identity);
    if (resource)
        sub_800C2234(resource, index, target, duration, mode);
}

void sub_800C2710(uint32 bank, sint16 index, sint16 target, sint16 duration, sint16 mode)
{
    FUNCTION_MARKER(0x800C2710, "SCUS_942.40");
    if (bank >= 16)
        return;
    uint32 slot = 0x801311B0 + bank * 4;
    uint32 resource = r_u32(slot);
    if (resource)
        sub_800C2234(r_u32(slot), index, target, duration, mode);
}
