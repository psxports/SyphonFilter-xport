#include "game_draft.h"
#include "batch.h"

uint32 sub_800CB664(uint32 object, sint32 identity, uint8 flags)
{
    FUNCTION_MARKER(0x800CB664, "SCUS_942.40");
    uint32 node = r_u32(object + 32);
    if (node)
    {
        uint32 payload = r_u32(node);
        sub_800CB994(object, r_s16(payload + 4));
    }
    return sub_800CB7B0(object, identity, flags, 0, 30);
}
