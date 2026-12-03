#include "game_draft.h"
#include "batch.h"

static uint32 sub_80149F28(uint32 initialized)
{
    FUNCTION_MARKER(0x80149F28, "FULL.CHOPPER.OVL");
    uint32 result;
    if (!initialized)
        w_u32(0x8014BBDCu, 1);
    if (!r_u32(r_u32(0x8014BA80u) + 4u))
        w_u32(0x8014BBF4u, 0);
    else
    {
        uint32 mask;
        uint32 previous;
        sf_chopper_batch_30.sub_80146B0C();
        if (r_u32(r_u32(0x8014BA80u) + 4u) < 3u)
        {
            mask = 1;
            previous = r_u8(0x8014AFD0u) && r_u8(0x8014AFD1u);
        }
        else
        {
            mask = 3;
            previous = r_u8(0x8014AFCFu);
        }
        if (!previous || (sub_800EC8F4() & mask) == mask)
        {
            if (r_u32(r_u32(0x8014BA80u) + 4u) < 3u)
            {
                w_u32(0x8014BBF4u, 1);
                w_u8(0x8014AFD0u, 1);
            }
            else
            {
                w_u32(0x8014BBF4u, 2);
                w_u8(0x8014AFCFu, 1);
            }
        }
        else
            w_u32(0x8014BBF4u, 0);
    }
    result = r_u8(0x8014AFD6u);
    if (result)
        w_u8(0x8014AFD6u, 0);
    w_u8(0x8014AFD3u, 0);
    w_u8(0x8014AFD4u, 0);
    w_u8(0x8014AFD5u, 0);
    w_u8(0x8014AFD6u, 0);
    w_u8(0x8014AFD7u, 0);
    w_u8(0x8014AFD8u, 0);
    w_u32(0x8014BBECu, 0);
    return result;
}

static uint32 sub_80149F20(void)
{
    FUNCTION_MARKER(0x80149F20, "FULL.CHOPPER.OVL");
    return sub_80149F28(r_u32(0x8014BBDCu));
}

static uint32 sub_8014A0B4(uint32 active)
{
    FUNCTION_MARKER(0x8014A0B4, "FULL.CHOPPER.OVL");
    uint32 state;
    if (!active)
        return active;
    if (!(r_u32(0x80116A88u) & 4u))
        return 0;
    state = r_u32(r_u32(0x8014BA80u) + 4u);
    if (!state)
        return 1;
    if (state < 3u)
        return sf_effect_burst_native(-1, psx_addr(0x8014BC00u, 12u), 4096, 1);
    return sf_effect_trail_native(-1, psx_addr(0x8014BC00u, 12u), 4096, 0);
}

static uint32 sub_8014A0AC(void)
{
    FUNCTION_MARKER(0x8014A0AC, "FULL.CHOPPER.OVL");
    return sub_8014A0B4(r_u8(0x8014AFCDu));
}

static uint32 sub_8014A154(sint16 object_index)
{
    FUNCTION_MARKER(0x8014A154, "FULL.CHOPPER.OVL");
    uint32 record;
    uint32 type;
    uint32 controller;
    uint32 actor;
    uint32 result;

    if (object_index == 666)
        return 666;
    record = r_u32(0x80115CCCu) + (uint32)(sint32)object_index * 76u;
    type = r_u32(record);
    if (r_s16(r_u32(0x80116B98u) + type * 20u) != 4)
        return 4;
    controller = r_u32(0x8011699Cu);
    actor = r_u32(record + 52u);
    if (controller && (r_u32(controller + 16u) & 1u))
        return 1;
    w_u8(actor, r_u8(actor) | 0x20u);
    result = sub_8006C620(37, 0, 1);
    result = sub_80016834(0x80146DF8u, 460, 0, result);
    sub_80016834(0x80146E7Cu, 20, 0, result);
    controller = r_u32(0x8011699Cu);
    result = 1;
    w_u8(0x8014AFDAu, 1);
    if (controller)
    {
        if (!(r_u32(controller + 24u) & 1u))
            sub_80017ED8(0, -1, 0);
        controller = r_u32(0x8011699Cu);
        result = r_u32(controller + 16u) | 1u;
        w_u32(controller + 16u, result);
    }
    sub_80017ED8(1, -1, result);
    return sub_80017C24(0);
}

static uint32 sub_8014A2A4(void)
{
    FUNCTION_MARKER(0x8014A2A4, "FULL.CHOPPER.OVL");
    return sf_chopper_batch_30.sub_80146B90();
}

static uint32 sub_8014A2C4(sint16 object_index)
{
    FUNCTION_MARKER(0x8014A2C4, "FULL.CHOPPER.OVL");
    uint32 actor = r_u32(r_u32(0x80115CCCu) + (uint32)(sint32)object_index * 76u + 52u);
    sint16 health = r_s16(r_u32(actor + 24u) + 8u);
    if (health > 0)
        sub_80069CB0(-1, r_s16(0x80116AB0u), object_index, health, 15);
    return 0;
}

static uint32 sub_8014A338(void)
{
    FUNCTION_MARKER(0x8014A338, "FULL.CHOPPER.OVL");
    return r_u32(0x8014AF78u);
}

const SF_CHOPPER_BATCH_33 sf_chopper_batch_33 = {
    sub_80149F20, sub_80149F28, sub_8014A0AC, sub_8014A0B4,
    sub_8014A154, sub_8014A2A4, sub_8014A2C4, sub_8014A338
};
