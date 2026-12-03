#include "batch.h"

sint32 sub_8001D4DC(uint8 flag)
{
    sint32 kind;
    FUNCTION_MARKER(0x8001D4DC, "SCUS_942.40");
    for (kind = 1; kind < 13; ++kind)
        sub_8001D384(kind, 0, 0, 0, 0, 0, 0, 0, flag);
    sub_800DE784(0x80119398);
    sub_8001D384(0, 0, 0, 0, 0, 0, 0, 1, flag);
    w_u32(0x801191F4, 0);
    w_u8(0x80119218, 1);
    return 1;
}
