#include "game_draft.h"
#include "batch.h"

static uint32 sub_80148544(void)
{
    FUNCTION_MARKER(0x80148544, "FULL.CAVE.OVL");
    uint32 result = sub_80016834(0x801481F4u, 1200, 0, 0);
    return sub_80016834(0x8006C2E4u, 960, 0x80149DA8u, result);
}

static uint32 sub_80148588(uint32 actor)
{
    FUNCTION_MARKER(0x80148588, "FULL.CAVE.OVL");
    uint32 position[3];
    uint32 state;
    uint32 increment;
    sint16 identity;

    position[0] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 20u);
    position[1] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
    position[2] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 28u);
    position[1] = 0u - position[1];
    if (!(r_u32(0x80116A88u) & 3u))
    {
        position[1] -= 1952u;
        sf_effect_trail_native(r_s16(actor + 2u), position, 4096, 0);
        position[1] -= 288u;
        sf_effect_trail_native(r_s16(actor + 2u), position, 2048, 0);
    }
    if ((sint32)position[1] < r_s32(actor + 4u))
    {
        state = r_u32(actor + 12u);
        increment = r_u32(0x80146F70u);
        w_u32(state + 112u, r_u32(state + 112u) + increment);
        state = r_u32(actor + 12u);
        increment = r_u32(0x80146F74u);
        w_u32(state + 116u, r_u32(state + 116u) + increment);
        state = r_u32(actor + 12u);
        increment = r_u32(0x80146F78u);
        w_u32(state + 120u, r_u32(state + 120u) + increment);
        identity = r_s16(actor + 2u);
        return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
    }
    else
    {
        uint8 motion_flags = r_u8(actor + 35u);
        uint8 flags = r_u8(actor);
        uint32 result;

        w_u8(actor + 35u, (motion_flags & 0xFBu) | 2u);
        w_u8(actor, flags & 0xF7u);
        sub_80048A70(actor);
        result = sub_8006BE10(0, 24);
        w_u8(0x8011692Cu, 0);
        return result;
    }
}

static uint32 sub_80148730(uint32 object_word, sint16 level)
{
    FUNCTION_MARKER(0x80148730, "FULL.CAVE.OVL");
    uint32 current_level = r_u32(0x80116AB0u);
    sint16 index;
    uint32 type;

    if ((sint32)level != (sint32)current_level)
        return current_level;
    if (r_u8(0x80149E64u))
        return object_word << 16;
    index = object_word;
    if (index == 666)
        return (uint32)(sint32)index << 2;
    type = r_u32(r_u32(0x80115CCCu) + (uint32)(sint32)index * 76u);
    if (r_s16(r_u32(0x80116B98u) + type * 20u) != 108)
        return 1;
    w_u8(0x80149E64u, 1);
    return sub_8006C620(39, 0, 1);
}

static uint32 sub_80148964(void)
{
    FUNCTION_MARKER(0x80148964, "FULL.CAVE.OVL");
    return sub_8006BC98(0, 12, 0, 0);
}

static uint32 sub_80148990(void)
{
    FUNCTION_MARKER(0x80148990, "FULL.CAVE.OVL");
    sub_8006BE10(0, 9);
    return sub_8006BE10(0, 12);
}

const SF_CAVE_BATCH_25 sf_cave_batch_25 = {
    sub_80148544,
    sub_80148588,
    sub_80148730,
    sub_80148964,
    sub_80148990
};
