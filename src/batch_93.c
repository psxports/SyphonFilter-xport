#include "game_draft.h"

sint32 sub_8003FC44(uint32 direction)
{
    uint32 x, y, z;
    sint32 result;
    FUNCTION_MARKER(0x8003FC44, "SCUS_942.40");
    x = r_u32(direction);
    w_u32(0x8011B308, x);
    y = r_u32(direction + 4);
    w_u32(0x8011B30C, y);
    z = r_u32(direction + 8);
    w_u32(0x8011B310, z);
    if (!x && !y && !z)
        w_u32(0x8011B30C, 1);
    result = r_s32(0x8011B33C);
    if (result)
        return result;
    result = r_u8(0x80115F17);
    if (result)
        return sub_800C7BB0(r_s32(0x80116998), 0x8011B33C);
    return result;
}

sint32 sub_8003FCD4(void)
{
    sint32 result;
    FUNCTION_MARKER(0x8003FCD4, "SCUS_942.40");
    result = r_s32(0x8011B33C);
    w_u32(0x8011B308, 0);
    w_u32(0x8011B30C, 0);
    w_u32(0x8011B310, 0);
    if (result)
        return sub_800C7BF8(r_s32(0x80116998), 0x8011B33C);
    return result;
}
