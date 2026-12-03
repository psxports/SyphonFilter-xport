#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147F18(uint32 controller)
{
    uint32 result;
    FUNCTION_MARKER(0x80147F18, "FULL.CAVE.OVL");
    if (controller)
    {
        result = r_u32(controller + 16) & 2;
        if (result)
            return result;
    }
    return sub_80017970(2, 84, 0);
}

static uint32 sub_80147F10(void)
{
    FUNCTION_MARKER(0x80147F10, "FULL.CAVE.OVL");
    return sub_80147F18(r_u32(0x8011699C));
}

static uint32 sub_80147F60(sint32 initial_count)
{
    uint32 index, offset, record, actor, type_index, objects, camera, previous_result;
    sint32 kind, count;
    FUNCTION_MARKER(0x80147F60, "FULL.CAVE.OVL");
    index = 0;
    offset = 0;
    previous_result = initial_count;
    if (initial_count > 0)
    {
        do
        {
            kind = 666;
            if (index != 666)
            {
                record = r_u32(0x80115CCC) + offset;
                type_index = r_u32(record);
                kind = r_s16(r_u32(0x80116B98) + 20 * type_index);
            }
            if (kind == 48)
            {
                record = r_u32(0x80115CCC) + offset;
                actor = r_u32(record + 52);
                w_u8(actor + 35, r_u8(actor + 35) & 0xFD);
                record = r_u32(0x80115CCC) + offset;
                actor = r_u32(record + 52);
                w_u8(actor + 35, r_u8(actor + 35) | 1);
                objects = r_u32(0x80115CCC);
                camera = r_u32(0x80115D84);
                actor = r_u32(objects + offset + 52);
                (void)r_u32(camera);
                sub_8008187C(actor);
            }
            if (kind == 54)
            {
                record = r_u32(0x80115CCC) + offset;
                actor = r_u32(record + 52);
                w_u8(actor + 35, r_u8(actor + 35) | 2);
            }
            count = r_s32(0x80116A5C);
            ++index;
            previous_result = (sint32)index < count;
            offset += 76;
        } while (previous_result);
    }
    return sub_80020724(0, 320, 1, 0x80149D88, 0, 0, previous_result);
}

static uint32 sub_80147F58(void)
{
    FUNCTION_MARKER(0x80147F58, "FULL.CAVE.OVL");
    return sub_80147F60(r_s32(0x80116A5C));
}

static uint32 sub_801480D0(void)
{
    FUNCTION_MARKER(0x801480D0, "FULL.CAVE.OVL");
    return sf_cave_pending.sub_801480D8(r_s32(0x80116A5C));
}

const SF_CAVE_BATCH_23 sf_cave_batch_23 =
{
    sub_80147F10, sub_80147F18, sub_80147F58, sub_80147F60, sub_801480D0
};
