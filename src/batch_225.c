#include "game_draft.h"
#include "batch.h"

void sub_800160F4(uint32 mode)
{
    uint32 index;
    FUNCTION_MARKER(0x800160F4u, "SCUS_942.40");
    index = r_u32(0x80115C74u);
    if (index > 10u)
    {
        SF_DEBUG_OUTPUT(fputs("SF: Invalid mode stack replacement index\n", stderr));
        abort();
    }
    w_u32(0x80102AA4u + (index << 2), mode);
    sub_80015E80(mode, 1);
}

void sub_80016220(void)
{
    FUNCTION_MARKER(0x80016220u, "SCUS_942.40");
    sub_80082EC0();
    sub_80016094();
    w_u8(0x80115C7Cu, 0u);
}
