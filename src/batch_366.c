#include "batch.h"
#include "../../xport/src/psx_stream.h"

uint32 sub_800F0A14(uint32 start, uint32 count)
{
    FUNCTION_MARKER(0x800F0A14u, "SCUS_942.40");
    return StClearRingRangeNative(start, count);
}

uint32 sub_800F1450(uint32 destination, uint32 source, uint32 count)
{
    uint32 i, value;
    FUNCTION_MARKER(0x800F1450u, "SCUS_942.40");
    for (i = 0; i < count; ++i)
    {
        value = r_u32(source);
        source += 4u;
        w_u32(destination, value);
        destination += 4u;
    }
    return 0;
}

uint32 sub_800F2494(uint32 callback)
{
    FUNCTION_MARKER(0x800F2494u, "SCUS_942.40");
    return sub_800E41E4(4u, callback);
}
