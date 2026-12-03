#include "game_draft.h"
#include "batch.h"

static uint32 sub_801487E4(sint16 object_index)
{
    FUNCTION_MARKER(0x801487E4, "FULL.CAVE.OVL");
    uint32 type;
    uint32 index;
    uint32 objects;
    uint32 link;
    uint32 result;
    uint32 position[3];

    if (object_index == r_s16(0x80116B00u) && !r_u8(0x80116960u))
        return sub_80017698(0);
    if (object_index == 666)
        return (uint32)(sint32)object_index << 2;
    type = r_u32(r_u32(0x80115CCCu) + (uint32)(sint32)object_index * 76u);
    if (r_s16(r_u32(0x80116B98u) + type * 20u) != 108)
        return 108;

    w_u8(0x80116960u, 1);
    sub_80017970(0, -1, 0);
    index = r_u32(0x80149E60u);
    objects = r_u32(0x80115CCCu);
    link = r_u32(objects + index * 76u + 48u);
    if (link != 0xFFFFFFFFu)
        sf_cave_batch_22.sub_80147E14(r_u32(objects + link * 76u + 52u));
    if ((uint8)sub_8006C180())
        sub_8006C7CC();
    sub_8002A9A8(object_index, position, 4096, 5, 10);
    result = sf_cave_batch_22.sub_80147E68();
    return sub_80016834(0x801481F4u, 0, 0, result);
}

static uint32 sub_801489C8(sint16 object_index, uint32 disabled)
{
    FUNCTION_MARKER(0x801489C8, "FULL.CAVE.OVL");
    if (!disabled)
    {
        sub_8004024C();
        sub_8002A2A0(0x80146FA8u, 45, object_index, object_index);
    }
    return 0;
}

static uint32 sub_801489C0(sint16 object_index)
{
    FUNCTION_MARKER(0x801489C0, "FULL.CAVE.OVL");
    return sub_801489C8(object_index, r_u8(0x80116B24u));
}

static uint32 sub_80148A18(sint16 object_index)
{
    FUNCTION_MARKER(0x80148A18, "FULL.CAVE.OVL");
    uint32 result = r_u8(0x80116B24u);
    uint32 controller;

    if (result)
        return result;
    sub_80015364(27, 5, object_index, r_s32(0x80149E5Cu), 0, 0, 0, 0);
    controller = r_u32(0x8011699Cu);
    if (controller)
    {
        if (!(r_u32(controller + 24u) & 1u))
            sub_80017ED8(0, -1, 0);
        controller = r_u32(0x8011699Cu);
        w_u32(controller + 16u, r_u32(controller + 16u) | 1u);
    }
    result = sub_80015364(18, 5, object_index, r_s32(0x80149E50u), 0, 0, 0, 0);
    result = sub_80016834(0x801481F4u, 0, 0, result);
    sub_80016834(0x8006C2E4u, 0, 0, result);
    return sub_8006C7CC();
}

static uint32 sub_80148B20(sint16 object_index)
{
    FUNCTION_MARKER(0x80148B20, "FULL.CAVE.OVL");
    uint32 record = r_u32(0x80115CCCu) + (uint32)(sint32)object_index * 76u;
    uint32 controller;

    if (r_u32(record + 48u) == 0xFFFFFFFFu)
        return 1;
    controller = r_u32(0x8011699Cu);
    if (controller && (r_u32(controller + 16u) & 1u))
        return 1;
    return 0;
}

const SF_CAVE_BATCH_26 sf_cave_batch_26 = {
    sub_801487E4,
    sub_801489C0,
    sub_801489C8,
    sub_80148A18,
    sub_80148B20
};
