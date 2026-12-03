#include "batch.h"

sint32 sub_800C0A14(sint32 identity, sint16 index, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800C0A14, "SCUS_942.40");
    uint32 resource = sub_800C2EE0(identity);
    if (!resource)
        return 0;
    return sub_800C087C(resource, index, volume, pan);
}
