#include "xport.h"
static uint32 sub_80147F8C(void);
#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147EFC(uint32 object)
{
    sint32 first_sine, second_sine;
    uint32 rotation, first_angle, second_angle;
    FUNCTION_MARKER(0x80147EFC, "FULL.PARK.OVL");
    first_sine = rsin(r_s32(0x80149D98));
    second_sine = rsin(r_s32(0x80149D9C));
    rotation = (uint32)(first_sine >> 3) + (uint32)(second_sine >> 3) - 24576;
    first_angle = r_u32(0x80149D98);
    second_angle = r_u32(0x80149D9C);
    w_u16(object + 26, rotation);
    w_u32(0x80149D98, first_angle + 192);
    w_u32(0x80149D9C, second_angle + 256);
    return sub_80147E2C();
}

static uint32 sub_80147F8C(void)
{
    uint32 bounds[4], velocity[4], position[4];
    uint32 index, objects, actor, source, effect;
    FUNCTION_MARKER(0x80147F8C, "FULL.PARK.OVL");
    bounds[0] = r_u32(0x801469A8);
    bounds[1] = r_u32(0x801469AC);
    bounds[2] = r_u32(0x801469B0);
    bounds[3] = r_u32(0x801469B4);
    index = r_u32(0x80116AB0);
    velocity[0] = r_u32(0x801469B8);
    velocity[1] = r_u32(0x801469BC);
    velocity[2] = r_u32(0x801469C0);
    velocity[3] = r_u32(0x801469C4);
    objects = r_u32(0x80115CCC);
    actor = r_u32(objects + 76 * index + 52);
    source = r_u32(actor + 12);
    position[0] = r_u32(source);
    position[1] = r_u32(source + 4);
    position[2] = r_u32(source + 8);
    position[3] = r_u32(source + 12);
    position[1] += 255;
    sf_effect_bounds_native(position, bounds);
    sub_8004C5F0(1, 0x202020);
    w_u32(0x8011697C, 512);
    sf_effect_velocity_native(velocity, 0, 0);
    effect = sub_8004C0E8(80, 0);
    if (effect != 0)
    {
        w_u16(effect + 26, 0xD6EA);
        w_u32(effect + 44, 1);
        w_u8(effect + 35, 0);
        w_u16(effect + 28, 0);
        w_u32(effect + 48, 3);
        sub_8004C7B0(effect, 80);
    }
    w_u32(effect + 48, 5);
    return 5;
}

const SF_PARK_BATCH_60 sf_park_batch_60 = {sub_80147EFC, sub_80147F8C};
