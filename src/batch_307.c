#include "game_draft.h"
#include "batch.h"

void sub_800828F8(void)
{
    uint32 head;
    FUNCTION_MARKER(0x800828F8, "SCUS_942.40");
    sub_800ED6FC(9, 0);
    head = r_u32(0x80115C78) ? 0x80116B3C : 0x80116A08;
    sub_800828A4(head);
    w_u32(0x8011609C, 0);
    w_u8(0x801160A0, 0);
}
