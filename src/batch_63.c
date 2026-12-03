#include "game_draft.h"
#include "batch.h"

static uint32 sub_801468D8(uint32 actor)
{
    uint32 position[3], model;
    FUNCTION_MARKER(0x801468D8, "FULL.PARK2.OVL");
    model = r_u32(r_u32(actor + 8) + 12);
    position[0] = r_u32(model + 20);
    model = r_u32(r_u32(actor + 8) + 12);
    position[1] = r_u32(model + 24);
    model = r_u32(r_u32(actor + 8) + 12);
    position[2] = r_u32(model + 28);
    position[1] = 0 - position[1];
    return sf_effect_trail_native(-1, position, 0x599, 1);
}

static uint32 sub_80146E1C(void)
{
    FUNCTION_MARKER(0x80146E1C, "FULL.PARK2.OVL");
    w_u8(0x8012ADB0, 1);
    w_u32(0x8012ADBC, 2);
    w_u32(0x8012ADC0, 2);
    return 2;
}

static uint32 sub_80146E44(uint32 actor, uint32 mode)
{
    uint32 state;
    FUNCTION_MARKER(0x80146E44, "FULL.PARK2.OVL");
    sub_80146E1C();
    state = r_u32(actor + 16);
    if (state == 0)
        sub_800288BC(r_s16(actor + 2), 0x80149154, 0x80129A90, 5);
    else
        sub_80028A98(r_s16(actor + 2));
    state = r_u32(actor + 16);
    w_u8(state + 8, 1);
    if (mode == 2)
    {
        state = r_u32(actor + 16);
        w_u8(state + 9, 3);
        return 3;
    }
    if (mode == 1)
    {
        state = r_u32(actor + 16);
        w_u8(state + 9, 2);
        return 2;
    }
    if (mode == 0)
    {
        state = r_u32(actor + 16);
        w_u8(state + 9, 1);
        return state;
    }
    if (mode == 4)
    {
        state = r_u32(actor + 16);
        w_u8(state + 9, 4);
    }
    return 4;
}

static uint32 sub_80147630(void)
{
    uint32 index, packet, texture, resource, object, group, model;
    FUNCTION_MARKER(0x80147630, "FULL.PARK2.OVL");
    packet = 0x8014AB20;
    for (index = 0; index < 72; ++index)
    {
        texture = r_u32(0x8010C260) + 88 + 44 * (index & 3);
        sub_800C7D8C(packet, 0, 0, 0, 0, 0, texture, 1);
        w_u32(packet, 0);
        packet += 48;
    }
    for (index = 0; index < 72; ++index)
    {
        resource = 0x8014BD48 + 12 * index;
        sub_800DB558(resource);
        if ((index & 15) == 3)
        {
            group = index >> 4;
            object = 0x8014A598 + 44 * group;
            w_u32(0x8014B8A0 + 4 * group, 0);
            sub_800CD608(object);
            model = r_u32(resource);
            sub_800CD61C(object, model);
        }
    }
    for (index = 0; index < 9; ++index)
    {
        resource = 0x8014A678 + 4 * index;
        sub_800DB558(resource);
        model = r_u32(resource);
        w_u32(0x8014A410 + 44 * index, model);
        sub_800CD608(0x8014A40C + 44 * index);
    }
    sub_800CD608(0x8014A648);
    object = r_u32(0x8014A3FC);
    model = r_u32(r_u32(object + 8) + 12);
    w_u32(0x8014A64C, model);
    return model;
}

const SF_PARK2_BATCH_63 sf_park2_batch_63 =
{
    sub_801468D8, sub_80146E1C, sub_80146E44, sub_80147630
};
