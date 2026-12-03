#include "batch.h"

uint32 sub_800C2B18(sint32 identity)
{
    FUNCTION_MARKER(0x800C2B18, "SCUS_942.40");
    uint32 resource = sub_800C2EE0(identity);
    if (!resource)
        return resource;
    return sf_resource_stop_all_result_native(resource, resource);
}
