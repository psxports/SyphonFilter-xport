#include "game_draft.h"
#include "batch.h"

/* full static MIPS/pseudocode audit: render-descriptors-list-packets-audit.json */

sint32 sub_800C7AA4(uint32 owner, uint32 object)
{
    FUNCTION_MARKER(0x800C7AA4, "SCUS_942.40");
    uint32 node = sub_800DE5E0(owner + 148, object);
    w_u32(object + 20, node);
    return 0;
}

sint32 sub_800C7AD8(uint32 owner, uint32 object)
{
    FUNCTION_MARKER(0x800C7AD8, "SCUS_942.40");
    if (object)
    {
        uint32 node = r_u32(object + 20);
        if (node)
        {
            sub_800DE6E0(owner + 148, node);
            w_u32(object + 20, 0);
        }
    }
    return 0;
}
