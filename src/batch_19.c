#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147060(uint32 actor)
{
    uint32 original_actor, stamp, objects, record, linked_index, count;
    sint32 index, original_index, final_count;
    FUNCTION_MARKER(0x80147060, "FULL.CAVE.OVL");
    stamp = r_u32(0x80116A88);
    w_u32(actor + 4, stamp);
    sub_8006BC98(0, 24, actor, 0);
    index = r_s16(actor + 2);
    sub_80015364(10, 4, index, index, 0, 0, 0, 0);
    original_actor = actor;
    for (;;)
    {
        index = r_s16(actor + 2);
        objects = r_u32(0x80115CCC);
        record = objects + 76 * (uint32)index;
        linked_index = r_u32(record + 48);
        if (linked_index == 0xFFFFFFFF)
            break;
        actor = r_u32(objects + 76 * linked_index + 52);
        if (r_u8(actor + 1) & 0x80)
            stamp += sub_80022940(actor);
        else
            stamp += 10;
        count = r_u16(0x80149E38);
        w_u32(actor + 4, stamp);
        original_index = r_s16(original_actor + 2);
        w_u16(0x80149E38, count + 1);
        sub_80015364(10, 4, original_index, linked_index, 0, 0, 0, 0);
    }
    count = r_u32(0x80116A88);
    final_count = r_s16(0x80149E38);
    return sub_80020724(0, (sint32)(stamp - count + (uint32)final_count), 1,
        0x80149D78, 0, 0, final_count);
}

static uint32 sub_801471D0(void)
{
    FUNCTION_MARKER(0x801471D0, "FULL.CAVE.OVL");
    return sub_8006BC98(0, 12, 0, 0);
}

static uint32 sub_801471FC(void)
{
    FUNCTION_MARKER(0x801471FC, "FULL.CAVE.OVL");
    sub_8006BE10(0, 24);
    sub_8006BE10(0, 9);
    return sub_8006BE10(0, 12);
}

static uint32 sub_80147238(uint32 actor, uint8 mode)
{
    uint32 linked;
    FUNCTION_MARKER(0x80147238, "FULL.CAVE.OVL");
    linked = sub_8002BF74(actor, 111);
    if (linked)
        sub_8002C2E8(linked, actor, mode);
    return linked;
}

static uint32 sub_80147294(sint16 object_index)
{
    uint32 record, count, actor;
    FUNCTION_MARKER(0x80147294, "FULL.CAVE.OVL");
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    count = r_u8(0x80149E44);
    actor = r_u32(record + 52);
    w_u8(0x80149E44, count + 1);
    sub_80147238(actor, 0);
    count = r_u8(0x80149E44);
    if (count == 1)
    {
        sub_80085D04(r_u32(0x80149CDC), 0);
        sub_80020724(0x80149DB0, -1, 1, 0x80149D58, 0, 0, 0);
        sub_8006BC98(0, 24, 0, 0);
    }
    else if (count == 2)
    {
        sub_80085D04(r_u32(0x80149CDC), 0);
        sub_800208A4(0x80149DB0, 0x80149D68);
    }
    else if (count == 3)
        sub_80017698(0);
    return 0;
}

const SF_CAVE_BATCH_19 sf_cave_batch_19 =
{
    sub_80147060, sub_801471D0, sub_801471FC, sub_80147238, sub_80147294
};
