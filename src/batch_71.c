#include "game_draft.h"

static uint32 sub_80147800(uint32 group)
{
    uint32 count, cursor, index = 0, position_offset, first_offset;
    sint32 first[3];
    FUNCTION_MARKER(0x80147800, "FULL.SUBWAY3.OVL");
    count = r_u8(0x80148CCC + group);
    if (count == 0)
        return 0;
    position_offset = 80 * group;
    first_offset = position_offset;
    cursor = 0x80148CB4 + 10 * group;
    do
    {
        uint32 id = r_u16(cursor);
        uint32 objects = r_u32(0x80115CCC);
        uint32 actor = r_u32(objects + 76 * id + 52);
        uint32 state = r_u32(actor + 12);
        uint32 speed = r_u32(actor + 4);
        w_u32(state + 384, speed);
        if (index)
        {
            sint32 position[3];
            uint32 base_x = r_u32(0x80148B84 + first_offset);
            uint32 current_x = r_u32(0x80148B84 + position_offset);
            uint32 base_z, current_z, model;
            position[0] = (uint32)first[0] - base_x + current_x;
            position[1] = first[1];
            base_z = r_u32(0x80148B8C + first_offset);
            current_z = r_u32(0x80148B8C + position_offset);
            position[2] = (uint32)first[2] - base_z + current_z;
            model = r_u32(r_u32(actor + 8) + 12);
            sf_model_translation_native(model, 0, position);
        }
        else
        {
            uint32 y;
            first[0] = r_s32(r_u32(r_u32(actor + 8) + 12) + 20);
            y = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
            first[2] = r_s32(r_u32(r_u32(actor + 8) + 12) + 28);
            first[1] = 0 - y;
        }
        position_offset += 16;
        count = r_u8(0x80148CCC + group);
        ++index;
        cursor += 2;
    } while (index < count);
    return 0;
}

static uint32 sub_801479AC(uint32 group, uint8 fast)
{
    uint32 count, objects, cursor, index = 0;
    FUNCTION_MARKER(0x801479AC, "FULL.SUBWAY3.OVL");
    count = r_u8(0x80148CCC + group);
    if (count == 0)
        return 0;
    objects = r_u32(0x80115CCC);
    cursor = 0x80148CB4 + 10 * group;
    do
    {
        uint32 id = r_u16(cursor);
        uint32 actor = r_u32(objects + 76 * id + 52);
        uint32 state = r_u32(actor + 12);
        w_u32(state + 384, fast ? 7500 : 5000);
        count = r_u8(0x80148CCC + group);
        ++index;
        cursor += 2;
    } while (index < count);
    return 0;
}

const SF_SUBWAY3_BATCH_71 sf_subway3_batch_71 =
{
    sub_80147800, sub_801479AC
};
