#include "batch.h"

uint32 sub_800C2B48(uint32 slot)
{
    uint32 resource;
    FUNCTION_MARKER(0x800C2B48, "SCUS_942.40");
    resource = r_u32(0x801311B0 + slot * 4);
    if (!resource)
        return 0;
    return sf_resource_stop_all_result_native(resource, 0);
}
