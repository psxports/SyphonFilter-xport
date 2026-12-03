#include "game_draft.h"
#include "batch.h"

sint32 sub_800177A8(uint32 owner)
{
    FUNCTION_MARKER(0x800177A8u, "SCUS_942.40");
    return sub_80082178(owner, r_s32(owner + 12u));
}

sint32 sub_8001793C(void)
{
    FUNCTION_MARKER(0x8001793Cu, "SCUS_942.40");
    sub_8003558C(1);
    return sub_80017844();
}
