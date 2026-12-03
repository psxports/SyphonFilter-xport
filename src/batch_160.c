#include "batch.h"

// original SCUS_942.40 800C03CC; full MIPS and pseudocode reviewed
sint32 sub_800C03CC(sint32 identity, sint16 index, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C03CC, "SCUS_942.40");
    uint32 resource = sub_800C2EE0(identity);
    if (!resource)
        return -1;
    return sub_800BFC68(resource, index, volume, pan);
}

// original SCUS_942.40 800C0440; full MIPS and pseudocode reviewed
sint32 sub_800C0440(uint32 bank, sint16 index, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C0440, "SCUS_942.40");
    if (bank >= 16)
        return -1;
    uint32 resource = r_u32(0x801311B0 + bank * 4);
    if (!resource)
        return -1;
    return sub_800BFC68(resource, index, volume, pan);
}
