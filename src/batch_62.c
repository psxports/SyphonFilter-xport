#include "game_draft.h"
#include "batch.h"

static uint32 sub_80148804(uint32 variant)
{
    uint32 velocity[4], bounds[4], position[3];
    uint32 actor, model, source, slot, color, effect, flags, height;
    sint32 light, intensity;
    sint16 axis_x, axis_y, axis_z;
    FUNCTION_MARKER(0x80148804, "FULL.PARK.OVL");
    velocity[0] = r_u32(0x801469C8);
    velocity[1] = r_u32(0x801469CC);
    velocity[2] = r_u32(0x801469D0);
    velocity[3] = r_u32(0x801469D4);
    bounds[0] = r_u32(0x801469D8);
    bounds[1] = r_u32(0x801469DC);
    bounds[2] = r_u32(0x801469E0);
    bounds[3] = r_u32(0x801469E4);
    if (r_s16(0x80116AE4) + 16 >= 120)
        return 0;
    actor = r_u32(0x80116B9C);
    model = r_u32(actor + 8);
    source = r_u32(model + 28);
    axis_x = r_s16(source + 4);
    axis_y = r_s16(source + 6);
    axis_z = r_s16(source + 8);
    light = (axis_x + axis_y + axis_z) >> 1;
    if (light > 4096)
        light = 4096;
    intensity = (light >> 6) + 64;
    color = ((uint32)(intensity + (intensity >> 2)) << 16)
        + ((uint32)intensity << 8) + (uint32)intensity;
    slot = variant != 0 ? 28 : 4;
    source = r_u32(r_u32(model + 24) + slot);
    position[0] = r_u32(source + 20);
    model = r_u32(actor + 8);
    source = r_u32(r_u32(model + 24) + slot);
    position[1] = r_u32(source + 24);
    model = r_u32(actor + 8);
    source = r_u32(r_u32(model + 24) + slot);
    position[2] = r_u32(source + 28);
    position[1] = r_s16(0x80116B58);
    sub_8004C5C8(0x555, 0, 255);
    sub_8004C654(8, color);
    actor = r_u32(0x80116B9C);
    model = r_u32(actor + 8);
    source = r_u32(model + 12);
    axis_x = r_s16(source + 4);
    velocity[0] = (sint32)axis_x;
    model = r_u32(actor + 8);
    source = r_u32(model + 12);
    axis_y = r_s16(source + 10);
    velocity[1] = (sint32)axis_y;
    model = r_u32(actor + 8);
    source = r_u32(model + 12);
    axis_z = r_s16(source + 16);
    velocity[0] = (sint32)axis_z;
    velocity[2] = 0 - (uint32)(sint32)axis_x;
    source = r_u32(actor + 16);
    flags = r_u32(source);
    w_u32(0x8011697C, 0x688);
    velocity[1] = (flags & 8) != 0 ? 512 : 256;
    position[0] += axis_z >> 9;
    position[2] += (sint32)velocity[2] >> 9;
    sf_effect_bounds_native(position, bounds);
    sf_effect_velocity_native(velocity, 2047, 3);
    effect = sub_8004C0E8(8, 0);
    if (effect != 0)
    {
        w_u8(effect + 35, 2);
        height = r_u16(0x80116B58);
        w_u16(effect + 26, 0xD6EA);
        w_u32(effect + 44, 7);
        w_u32(effect + 48, 3);
        w_u16(effect + 28, height);
        sub_8004C7B0(effect, 8);
        w_u8(effect + 38, 0xF6);
    }
    velocity[2] = 0 - velocity[2];
    position[0] += (sint32)velocity[2] >> 8;
    velocity[0] = 0 - velocity[0];
    position[2] += (sint32)velocity[0] >> 8;
    sf_effect_bounds_native(position, bounds);
    sf_effect_velocity_native(velocity, 2047, 3);
    effect = sub_8004C0E8(8, 0);
    if (effect == 0)
        return effect;
    w_u8(effect + 35, 2);
    height = r_u16(0x80116B58);
    w_u16(effect + 26, 0xD6EA);
    w_u32(effect + 44, 7);
    w_u32(effect + 48, 3);
    w_u16(effect + 28, height);
    sub_8004C7B0(effect, 8);
    w_u8(effect + 38, 0xF6);
    return 0xFFFFFFF6;
}

const SF_PARK_BATCH_62 sf_park_batch_62 = {sub_80148804};
