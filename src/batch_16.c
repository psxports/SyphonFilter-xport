#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146CA4(sint16 object_index)
{
    uint32 pending, record, type_index;
    sint32 other;
    FUNCTION_MARKER(0x80146CA4, "FULL.CATACOMB.OVL");
    pending = r_u8(0x80116B24);
    if (pending)
        return pending;
    if (object_index != 666)
    {
        record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
        type_index = r_u32(record);
        if (r_s16(r_u32(0x80116B98) + 20 * type_index) == 101)
            return sf_catacomb_batch_15.sub_80146C30();
    }
    if (object_index == r_s16(0x80116AAE))
        return sub_80017970(1, -2, 0);
    other = r_s16(0x80116B00);
    if (object_index != other)
        return other;
    return sub_80017970(2, -2, 0);
}

static uint32 sub_80146D7C(uint32 actor)
{
    uint32 player_position[4], actor_position[4], source, distance, previous_result, text;
    sint32 health, index, selected;
    FUNCTION_MARKER(0x80146D7C, "FULL.CATACOMB.OVL");
    health = r_s16(r_u32(actor + 24) + 8);
    if (health <= 0)
        return health;
    source = r_u32(r_u32(0x80116B9C) + 12);
    player_position[0] = r_u32(source);
    player_position[1] = r_u32(source + 4);
    player_position[2] = r_u32(source + 8);
    player_position[3] = r_u32(source + 12);
    source = r_u32(actor + 12);
    actor_position[0] = r_u32(source);
    actor_position[1] = r_u32(source + 4);
    actor_position[2] = r_u32(source + 8);
    actor_position[3] = r_u32(source + 12);
    sf_vector_planar_distance_native(actor_position, player_position, &distance);
    previous_result = 1;
    if (distance >= 0x5A1)
    {
        index = r_s16(actor + 2);
        selected = r_s16(0x80116AAE);
        text = index == selected ? 0x80147B3C : 0x80147BD4;
        previous_result = sub_8006CC94(text, actor);
    }
    return sub_80016834(0x80146D7C, 2, actor, previous_result);
}

static uint32 sub_80146E70(sint16 object_index)
{
    sint32 selected;
    FUNCTION_MARKER(0x80146E70, "FULL.CATACOMB.OVL");
    selected = r_s16(0x80116AAE);
    if (object_index == selected)
        return sub_8006A2B8(-1, object_index);
    return selected;
}

static uint32 sub_80146EA4(sint16 object_index)
{
    sint32 selected;
    FUNCTION_MARKER(0x80146EA4, "FULL.CATACOMB.OVL");
    selected = r_s16(0x80116B00);
    if (object_index == selected)
        return sub_8006A2B8(-1, object_index);
    return selected;
}

static uint32 sub_80146ED8(sint16 object_index)
{
    uint32 actor, record, callback, event;
    FUNCTION_MARKER(0x80146ED8, "FULL.CATACOMB.OVL");
    if (object_index == r_s16(0x80116AAE))
    {
        callback = 0x80146E70;
        event = 292;
    }
    else
    {
        if (object_index != r_s16(0x80116B00))
            return 4 * (uint32)object_index;
        callback = 0x80146EA4;
        event = 3;
    }
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    actor = r_u32(record + 52);
    sub_80066F50(callback);
    sub_80016834(0x80146D7C, 2, actor, 0);
    sub_8006C620(event, actor, 0);
    return sub_8003B020(0);
}

static uint32 sub_80146FCC(void)
{
    FUNCTION_MARKER(0x80146FCC, "FULL.CATACOMB.OVL");
    return sub_8006BC98(0, 12, 0, 0);
}

const SF_CATACOMB_BATCH_16 sf_catacomb_batch_16 =
{
    sub_80146CA4, sub_80146D7C, sub_80146E70,
    sub_80146EA4, sub_80146ED8, sub_80146FCC
};
