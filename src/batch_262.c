#include "game_draft.h"
#include "batch.h"

static uint32 sub_80148168(sint16 entity_index, sint16 context)
{
    uint32 objects, record, actor, types, type_index, result, flags;
    uint32 other_actor, other_record, category, properties, position[3];
    sint32 kind, linked_index, mode;
    FUNCTION_MARKER(0x80148168, "FULL.SUBWAY.OVL");
    objects = r_u32(0x80115CCC);
    record = objects + 76u * (uint32)(sint32)entity_index;
    actor = r_u32(record + 52);
    if (entity_index == 666)
        kind = 666;
    else
    {
        type_index = r_u32(record);
        types = r_u32(0x80116B98);
        kind = r_s16(types + 20u * type_index);
    }
    switch (kind)
    {
    case 1:
        if (entity_index != r_s16(0x80116AAE))
            return (uint32)(sint32)entity_index;
        result = r_u8(0x80116960);
        if (result != 0)
            return result;
        flags = r_u8(0x80149910) | 1;
        w_u8(0x80149910, flags);
        result = flags & 2;
        break;
    case 53:
        result = r_u8(0x80116960);
        if (result != 0)
            return result;
        objects = r_u32(0x80115CCC);
        record = objects + 76u * (uint32)(sint32)entity_index;
        linked_index = r_s16(record + 48);
        mode = sub_80147D88((uint32)linked_index);
        return sub_80066B08(entity_index, context, linked_index, 0, mode);
    case 77:
        if (context == -1)
            return 0xFFFFFFFFu;
        if ((uint32)(sint32)context == r_u32(0x80116AB0))
            category = r_u16(0x80115FB8);
        else
        {
            objects = r_u32(0x80115CCC);
            flags = r_u8(actor + 34);
            other_actor = r_u32(objects + 76u * (uint32)(sint32)context + 52);
            category = 0;
            if (flags == 2)
            {
                linked_index = r_s16(other_actor + 2);
                other_record = objects + 76u * (uint32)linked_index;
                category = r_u8(other_record + 36);
                if (category == 0)
                {
                    flags = r_u32(other_record + 36) & 0x3000;
                    if (flags == 0x1000)
                        category = 19;
                    else if (flags == 0x2000)
                        category = 20;
                }
            }
        }
        properties = r_u32(0x8010C390u + 32u * (uint32)(sint32)(sint16)category);
        if (((properties >> 8) & 7) == 1 || (uint16)(category - 6u) < 2)
            return sf_subway_pending.sub_80147F5C(actor, context);
        return 0;
    case 46:
        result = r_u8(actor + 1) & 0x80;
        if (result != 0)
            return result;
        return sub_80091B9C(1, 107, 0);
    case 88:
        w_u8(0x80116B24, 1);
        w_u8(0x80116960, 1);
        sub_8002A9A8(entity_index, position, 4096, 5, 10);
        sub_80050AB0();
        return sub_8006A398(r_s32(0x80116AB0), 17);
    case 5:
        flags = r_u8(0x80149910) | 2;
        w_u8(0x80149910, flags);
        result = flags & 1;
        break;
    default:
        return 5;
    }
    if (result == 0)
        return result;
    sub_8006C620(98, 0, 1);
    return sub_80017C24(0);
}

const SF_SUBWAY_BATCH_262 sf_subway_batch_262 = {sub_80148168};
