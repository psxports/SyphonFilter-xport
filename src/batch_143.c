#include "game_draft.h"

uint32 sub_8008BE60(uint32 deadline)
{
    uint32 extend;
    FUNCTION_MARKER(0x8008BE60, "SCUS_942.40");
    extend = r_u32(0x801168C8) < deadline;
    if (extend)
        w_u32(0x801168C8, deadline);
    return extend;
}
