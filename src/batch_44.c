#include "game_draft.h"

uint32 sub_8006B7EC(uint32 mode)
{
    uint32 result;
    FUNCTION_MARKER(0x8006B7EC, "SCUS_942.40");
    result = sub_800C3A8C(mode);
    w_u8(0x80116023, mode);
    return result;
}

static uint32 sub_80141A98(uint32 delta)
{
    uint32 selected, entry, enabled;
    FUNCTION_MARKER(0x80141A98, "FULL.MENU.OVL");
    selected = r_u32(0x80145DA4);
    entry = 0x80146028 + 12 * selected;
    switch (selected)
    {
    case 4:
        sub_801419F4(delta);
        sub_80141858();
        return 1;
    case 5:
        sub_801419F4(delta);
        sf_menu_batch_43.sub_8014191C();
        return 1;
    case 6:
        sub_801419F4(delta);
        sf_menu_batch_43.sub_80141964();
        return 1;
    case 7:
        sub_8006BC98(5, 2, 0, 0);
        enabled = delta >> 31;
        sub_8006B7EC(enabled);
        sf_menu_batch_41.sub_8013F298(entry, enabled, 1);
        return 1;
    default:
        return 0;
    }
}

static uint32 sub_80141DE0(void)
{
    uint32 candidate, index;
    uint8 input, expected;
    FUNCTION_MARKER(0x80141DE0, "FULL.MENU.OVL");
    for (candidate = 0; candidate < 2; ++candidate)
    {
        for (index = 0; index < 9; ++index)
        {
            input = r_u8(0x801463D4 + index);
            expected = r_u8(0x801463E0 + 9 * candidate + index);
            if (input != expected)
                break;
        }
        if (index == 9)
            break;
    }
    return candidate;
}

static uint32 sub_80141E44(void)
{
    uint32 index, expected;
    uint8 input;
    FUNCTION_MARKER(0x80141E44, "FULL.MENU.OVL");
    for (index = 0; index < 9; ++index)
    {
        input = r_u8(0x801463D4 + index);
        expected = r_u32(0x8010BAF4 + 4 * index);
        if (input != expected)
            return 1;
    }
    return 0;
}

const SF_MENU_BATCH_44 sf_menu_batch_44 =
{
    sub_80141A98, sub_80141DE0, sub_80141E44
};
