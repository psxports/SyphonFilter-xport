#include "game_draft.h"

static uint32 sub_80147C48(uint32 group)
{
    uint32 flags, count, cursor, index = 0;
    FUNCTION_MARKER(0x80147C48, "FULL.SUBWAY3.OVL");
    flags = r_u8(0x80148CD0);
    if (flags & 0x40)
    {
        flags &= 0xBF;
        w_u8(0x80148CD0, flags);
        sf_subway3_batch_71.sub_801479AC(group, (flags >> 5) & 1);
    }
    flags = r_u8(0x80148CD0);
    if (flags & 0x80)
    {
        w_u8(0x80148CD0, flags & 0x7F);
        sub_800208CC(0x80148C64);
    }
    flags = r_u8(0x80148CD1);
    if (flags & 1)
    {
        w_u8(0x80148CD1, flags & 0xFE);
        sub_8006BE10(0, 24);
    }
    count = r_u8(0x80148CCC + group);
    if (count == 0)
        return 0;
    cursor = 0x80148CB4 + 10 * group;
    do
    {
        uint32 id = r_u16(cursor);
        uint32 objects = r_u32(0x80115CCC);
        uint32 actor = r_u32(objects + 76 * id + 52);
        uint32 model;
        flags = r_u8(actor);
        model = r_u32(actor + 8);
        w_u8(actor, flags & 0xF7);
        model = r_u32(model + 12);
        sub_800DC8AC(model, 0, 0x80148B84 + 80 * group + 16 * index);
        flags = r_u8(actor + 35);
        w_u8(actor + 35, flags | 2);
        count = r_u8(0x80148CCC + group);
        ++index;
        cursor += 2;
    } while (index < count);
    return 0;
}

static uint32 sub_80147DC0(uint32 group)
{
    uint32 count, objects, cursor, index = 0;
    FUNCTION_MARKER(0x80147DC0, "FULL.SUBWAY3.OVL");
    count = r_u8(0x80148CCC + group);
    if (count == 0)
        return 1;
    objects = r_u32(0x80115CCC);
    cursor = 0x80148CB4 + 10 * group;
    do
    {
        uint32 id = r_u16(cursor);
        uint32 actor = r_u32(objects + 76 * id + 52);
        if (r_u8(actor) & 0x40)
            return 0;
        ++index;
        cursor += 2;
    } while (index < count);
    return 1;
}

const SF_SUBWAY3_BATCH_72 sf_subway3_batch_72 =
{
    sub_80147C48, sub_80147DC0
};
