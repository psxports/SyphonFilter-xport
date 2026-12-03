#include "game_draft.h"
#include "batch.h"

sint32 sub_80022418(uint32 entity, sint32 scale, uint8 enabled)
{
    uint32 body, storage;
    FUNCTION_MARKER(0x80022418u, "SCUS_942.40");
    if (!entity)
        return 0;
    body = r_u32(entity + 12u);
    if (!body)
        return 0;
    if (!r_u32(body + 412u))
    {
        storage = (uint32)sub_800DE414(8);
        w_u32(body + 412u, storage);
        if (!storage)
            return 0;
    }
    sub_800223E0(entity, scale, enabled);
    return 1;
}
