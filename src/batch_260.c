#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146C20(uint32 active)
{
    uint32 result;
    FUNCTION_MARKER(0x80146C20, "FULL.SUBWAY.OVL");
    if (active == 0)
    {
        sub_800CC878(r_u32(0x801498EC));
        w_u8(0x801498F4, 1);
    }
    result = r_u8(0x801498F8);
    if (result == 0)
    {
        sub_800CC878(r_u32(0x801498F0));
        result = 1;
        w_u8(0x801498F8, result);
    }
    return result;
}

static uint32 sub_80146C90(uint32 active)
{
    uint32 result;
    FUNCTION_MARKER(0x80146C90, "FULL.SUBWAY.OVL");
    if (active != 0)
    {
        sub_800CC8C0(r_u32(0x801498EC));
        w_u8(0x801498F4, 0);
    }
    result = r_u8(0x801498F8);
    if (result != 0)
    {
        result = sub_800CC8C0(r_u32(0x801498F0));
        w_u8(0x801498F8, 0);
    }
    return result;
}

static uint32 sub_80146C88(void)
{
    FUNCTION_MARKER(0x80146C88, "FULL.SUBWAY.OVL");
    return sub_80146C90(r_u8(0x801498F4));
}

static uint32 sub_801484D4(uint32 pending)
{
    uint32 controller, flags;
    FUNCTION_MARKER(0x801484D4, "FULL.SUBWAY.OVL");
    if (pending == 0)
    {
        controller = r_u32(0x8011699C);
        if (controller != 0)
        {
            flags = r_u32(controller + 16);
            if ((flags & 2) != 0 && (flags & 1) != 0 && (flags & 8) != 0)
            {
                sub_8006C620(271, 0, 1);
                return 1;
            }
        }
    }
    sub_80017BB0();
    return 0;
}

static uint32 sub_801484CC(void)
{
    FUNCTION_MARKER(0x801484CC, "FULL.SUBWAY.OVL");
    return sub_801484D4(r_u8(0x80116B24));
}

const SF_SUBWAY_BATCH_260 sf_subway_batch_260 =
{
    sub_80146C18,
    sub_80146C20,
    sub_80146C88,
    sub_80146C90,
    sub_801484CC,
    sub_801484D4
};
