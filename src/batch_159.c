#include "batch.h"

// original SCUS_942.40 800BFBFC; full MIPS and pseudocode reviewed
void sub_800BFBFC(void)
{
    FUNCTION_MARKER(0x800BFBFC, "SCUS_942.40");
    w_u16(0x801163F8, 0);
    w_u16(0x801163F4, 0);
    w_u16(0x801163F6, 0);
    sub_800F9CF4();
    sub_800F9B34(0);
    sub_800F9AA4(0, 0);
    sub_800F1624(r_s16(0x801163F4));
    sub_800BF814();
    sub_800C5ED4();
    sub_800F29E4();
    sub_800F5994();
}
