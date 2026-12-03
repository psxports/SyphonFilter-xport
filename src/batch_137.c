#include "game_draft.h"

sint32 sub_800827FC(uint32 name, uint32 destination, uint32 capacity, uint32 payload, uint32 callback)
{
    uint32 archive, offset, length, source;
    FUNCTION_MARKER(0x800827FC, "SCUS_942.40");
    archive = r_u32(0x80116B78);
    if ((uint8)sf_archive_range_native(archive, name, &offset, &length) == 0)
        return 5;
    if (capacity < length)
        return 31;
    source = r_u32(0x801169F4) + (offset >> 11);
    sub_80082568(destination, source, (sint32)(length >> 11), payload, callback);
    return 0;
}
