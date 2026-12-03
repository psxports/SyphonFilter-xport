#include "game_draft.h"
#include "batch.h"

sint32 sub_800D90CC(uint32 object)
{
    FUNCTION_MARKER(0x800D90CC, "SCUS_942.40");
    if (!object)
        return -1;
    uint32 records = r_u32(object + 12);
    sub_800C6F44(records);
    return sub_800C6F08(0, 0, 0);
}
