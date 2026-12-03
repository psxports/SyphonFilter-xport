#include "game_draft.h"
#include "batch.h"

uint32 sub_80147A8C(void)
{
    FUNCTION_MARKER(0x80147A8C, "FULL.PARK2.OVL");
    return sf_park2_pending.sub_80147A94(r_u32(0x80115D84));
}
