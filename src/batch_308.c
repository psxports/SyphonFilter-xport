#include "game_draft.h"
#include "batch.h"

uint32 sub_800C5FF4(void)
{
    uint32 active;
    FUNCTION_MARKER(0x800C5FF4, "SCUS_942.40");
    active = r_u32(0x8011642C);
    if (!active)
        return 0;
    sub_800ED6FC(9, 0);
    w_u32(0x80116430, 1);
    w_u32(0x8011642C, 0);
    return 1;
}

sint32 sub_800C602C(void)
{
    uint32 paused;
    FUNCTION_MARKER(0x800C602C, "SCUS_942.40");
    paused = r_u32(0x80116430);
    if (!paused)
        return 0;
    return sub_800C64C0(6, r_s32(0x80116424));
}
