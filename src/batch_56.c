#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146F1C(void)
{
    FUNCTION_MARKER(0x80146F1C, "FULL.MUSEUM2.OVL");
    return r_u32(0x80116304);
}

static uint32 sub_80146F2C(sint16 object_index, sint16 mode)
{
    uint32 objects, types;
    sint32 linked_index, type_index, type;
    FUNCTION_MARKER(0x80146F2C, "FULL.MUSEUM2.OVL");
    objects = r_u32(0x80115CCC);
    linked_index = r_s32(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked_index == -1)
        type = 59;
    else if (linked_index == 666)
        type = 666;
    else
    {
        type_index = r_s32(objects + 76 * (uint32)linked_index);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * (uint32)type_index);
    }
    if (mode == 4 && type == 59)
        return r_u32(0x80147B20);
    return 0;
}

static uint32 sub_80147210(sint16 object_index, uint16 flags)
{
    uint32 result, objects, descriptor, player;
    sint16 current_index;
    sint32 health;
    FUNCTION_MARKER(0x80147210, "FULL.MUSEUM2.OVL");
    result = r_s16(0x80116B00);
    if (object_index != (sint32)result)
        return result;
    if ((flags & 0x8100) != 0 || r_u32(0x80115FB8) == 14)
    {
        current_index = r_s16(0x80116AAE);
        objects = r_u32(0x80115CCC);
        descriptor = r_u32(objects + 76 * (uint32)(sint32)current_index + 52);
        descriptor = r_u32(descriptor + 24);
        health = r_s16(descriptor + 8);
        if (health <= 0)
            return health;
        player = r_u32(0x8011699C);
        if (player != 0)
        {
            result = r_u32(player + 16) & 2;
            if (result != 0)
                return result;
        }
        sub_8014713C();
        return sub_801470A0();
    }
    if ((flags & 1) != 0)
    {
        current_index = r_s16(0x80116AAE);
        objects = r_u32(0x80115CCC);
        descriptor = r_u32(objects + 76 * (uint32)(sint32)current_index + 52);
        descriptor = r_u32(descriptor + 24);
        health = r_s16(descriptor + 8);
        if (health <= 0)
            return health;
        return sub_801470A0();
    }
    return sub_80146B50();
}

static uint32 sub_80147354(sint16 object_index)
{
    uint32 result, objects, descriptor, player;
    sint16 current_index;
    sint32 health;
    FUNCTION_MARKER(0x80147354, "FULL.MUSEUM2.OVL");
    result = r_s16(0x80116B00);
    if (object_index != (sint32)result)
        return result;
    current_index = r_s16(0x80116AAE);
    objects = r_u32(0x80115CCC);
    descriptor = r_u32(objects + 76 * (uint32)(sint32)current_index + 52);
    descriptor = r_u32(descriptor + 24);
    health = r_s16(descriptor + 8);
    if (health <= 0)
        return health;
    player = r_u32(0x8011699C);
    if (player != 0)
    {
        result = r_u32(player + 16) & 2;
        if (result != 0)
            return result;
    }
    sub_8014713C();
    return sub_801470A0();
}

static uint32 sub_80147404(sint16 object_index)
{
    sint16 current_index;
    uint32 player;
    FUNCTION_MARKER(0x80147404, "FULL.MUSEUM2.OVL");
    current_index = r_s16(0x80116B00);
    if (object_index != current_index)
        return 1;
    player = r_u32(0x8011699C);
    if (player == 0)
        return 1;
    return (r_u32(player + 16) & 2) == 0;
}

const SF_MUSEUM2_BATCH_56 sf_museum2_batch_56 =
{
    sub_80146F1C, sub_80146F2C, sub_80147210, sub_80147354, sub_80147404
};
