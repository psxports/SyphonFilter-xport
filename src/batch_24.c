#include "game_draft.h"
#include "batch.h"

static uint32 sub_801481FC(uint32 already_started)
{
    FUNCTION_MARKER(0x801481FC, "FULL.CAVE.OVL");
    uint32 result;
    uint32 objects;
    uint32 record;
    uint32 actor;
    uint32 link;
    uint32 controller;
    sint32 health;
    sint32 position[3];

    if (already_started)
        return already_started;
    result = r_u8(0x80149E6Cu);
    if (result)
        return result;

    objects = r_u32(0x80115CCCu);
    record = objects + r_u32(0x80149E60u) * 76u;
    actor = r_u32(record + 52u);
    health = r_s16(r_u32(actor + 24u) + 8u);
    if (health <= 0)
        return health;
    link = r_u32(record + 48u);
    if (link != 0xFFFFFFFFu)
        sf_cave_batch_22.sub_80147E14(r_u32(objects + link * 76u + 52u));

    record = r_u32(0x80115CCCu) + r_u32(0x80149E50u) * 76u;
    link = r_u32(record + 48u);
    if (link != 0xFFFFFFFFu)
    {
        do
        {
            uint32 offset = link * 76u;
            uint32 state;
            uint8 flags;

            actor = r_u32(r_u32(0x80115CCCu) + offset + 52u);
            flags = r_u8(actor);
            state = r_u32(actor + 12u);
            w_u8(actor, (flags & 0xF7u) | 5u);
            w_u32(state + 356u, 0);
            w_u32(r_u32(actor + 12u) + 364u, 0);
            sub_80022AA8(actor, 0);
            link = r_u32(r_u32(0x80115CCCu) + offset + 48u);
        } while (link != 0xFFFFFFFFu);
        sub_8002A890(r_s16(0x80149E50u), 20, 3);
    }

    record = r_u32(0x80115CCCu) + r_u32(0x80149E60u) * 76u;
    actor = r_u32(record + 52u);
    w_u8(actor, r_u8(actor) | 0x18u);
    sub_800489F8(actor);
    result = sub_80022994(actor);
    sf_path_position_native(actor, result - 1u, position);
    w_u32(actor + 4u, position[1]);
    sub_8006BC98(0, 24, actor, 0);
    w_u8(0x8011692Cu, 1);
    sf_cave_batch_23.sub_80147F58();
    sf_cave_batch_23.sub_801480D0();
    link = r_u32(0x80149E60u);
    sub_80015364(10, 4, link, link, 0, 0, 0, 0);
    controller = r_u32(0x8011699Cu);
    w_u8(0x80149E68u, 1);
    if (controller && (r_u32(controller + 16u) & 1u))
    {
        sub_80016834(0x80147EE4u, 320, 0, 1);
        result = sub_800401A0(180, 0, 0x80147F10u);
    }
    else
    {
        if ((uint8)sub_8008BEA0(r_s16(actor + 2u)))
        {
            sub_8008C464(r_s16(actor + 2u));
            sub_80015364(25, 5, r_s16(actor + 2u), r_s32(0x80116AB0u), 0, 0, 0, 0);
        }
        result = sub_80017970(1, 83, 0);
    }
    return sub_80016834(0x80147E68u, 150, 0, result);
}

static uint32 sub_801481F4(void)
{
    FUNCTION_MARKER(0x801481F4, "FULL.CAVE.OVL");
    return sub_801481FC(r_u8(0x80149E68u));
}

static uint32 sub_801484FC(void)
{
    FUNCTION_MARKER(0x801484FC, "FULL.CAVE.OVL");
    uint32 controller;

    if (r_u8(0x80116B24u))
        return 0;
    controller = r_u32(0x8011699Cu);
    if (controller && (r_u32(controller + 16u) & 1u))
        return 0;
    return 1;
}

const SF_CAVE_BATCH_24 sf_cave_batch_24 = {
    sub_801481F4,
    sub_801481FC,
    sub_801484FC
};
