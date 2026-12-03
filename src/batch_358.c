#include "batch.h"

uint32 sub_800C2A28(sint32 identity, sint16 voice)
{
    uint32 resource;
    FUNCTION_MARKER(0x800C2A28, "SCUS_942.40");
    resource = sub_800C2EE0(identity);
    if (!resource || voice == -1)
        return resource;
    return (uint32)sub_800C2900((sint32)resource, voice);
}

uint32 sub_800C2A64(uint32 slot, sint16 voice)
{
    uint32 offset, resource;
    FUNCTION_MARKER(0x800C2A64, "SCUS_942.40");
    if (slot >= 16)
        return 0;
    offset = slot * 4;
    resource = r_u32(0x801311B0 + offset);
    if (!resource || voice == -1)
        return offset;
    return (uint32)sub_800C2900((sint32)resource, voice);
}
