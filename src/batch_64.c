#include "game_draft.h"
#include "batch.h"

uint32 sub_8006CD10(uint32 data, uint32 actor, uint32 previous_result)
{
    uint32 initial, result;
    FUNCTION_MARKER(0x8006CD10, "SCUS_942.40");
    initial = r_u32(data);
    if (initial == 0xFFFFFFFF)
        return previous_result;
    sub_8006CC94(data, actor);
    result = r_u32(data);
    if (result == 0 && initial != 0)
        w_u32(data, 0xFFFFFFFF);
    return result;
}

static uint32 sub_80146A5C(uint32 actor, uint32 previous_result)
{
    FUNCTION_MARKER(0x80146A5C, "FULL.PARK2.OVL");
    return sub_8006CD10(0x80148E40, actor, previous_result);
}

static uint32 sub_80146CA8(void)
{
    uint32 result, player, objects, types, record, model;
    sint32 count, index, type_index;
    FUNCTION_MARKER(0x80146CA8, "FULL.PARK2.OVL");
    w_u8(0x8014A404, 0);
    result = sub_80092308(0x80148D80, 0);
    sub_80017ED8(0, -1, result);
    player = r_u32(0x8011699C);
    if (player != 0)
    {
        count = r_s32(player + 8);
        for (index = 0; index < count; ++index)
            w_u32(player + 36, r_u32(player + 36) | (1U << (index & 31)));
    }
    sub_800686E4(0x80146A88);
    sub_800686F4(0x80146AC0);
    sub_80046A54(0x80146C58);
    count = r_s32(0x80116A5C);
    if (count > 0)
    {
        types = r_u32(0x80116B98);
        objects = r_u32(0x80115CCC);
        record = objects;
        for (index = 0; index < count; ++index)
        {
            if (index != 666)
            {
                type_index = r_s32(record);
                if (r_s16(types + 20 * (uint32)type_index) == 66)
                {
                    model = r_u32(r_u32(r_u32(record + 52) + 8) + 16);
                    w_u32(model + 40, r_u32(model + 40) | 0x10000);
                    break;
                }
            }
            record += 76;
        }
    }
    w_u16(0x80116A20, 11);
    w_u8(0x8014A408, 0);
    return 11;
}

const SF_PARK2_BATCH_64 sf_park2_batch_64 = {sub_80146A5C, sub_80146CA8};
