#include "game_draft.h"
#include "batch.h"

static uint32 sub_80148E5C(sint16 object_index, sint16 context_index)
{
    uint32 context, record, type_index;
    FUNCTION_MARKER(0x80148E5C, "FULL.BASEEXT.OVL");
    context = r_u32(0x80116AB0);
    if ((uint32)context_index != context)
        return context;
    if (r_u8(0x8014BACC))
        return (uint32)object_index << 16;
    if (object_index == 666)
        return 4 * (uint32)object_index;
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    type_index = r_u32(record);
    if (r_s16(r_u32(0x80116B98) + 20 * type_index) != 100)
        return 1;
    w_u8(0x8014BACC, 1);
    return sub_8006C620(39, 0, 1);
}

static uint32 sub_80148F10(sint16 object_index)
{
    uint32 record, type_index, position[3];
    FUNCTION_MARKER(0x80148F10, "FULL.BASEEXT.OVL");
    if (object_index == 666)
        return 666;
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    type_index = r_u32(record);
    if (r_s16(r_u32(0x80116B98) + 20 * type_index) != 100)
        return 100;
    if ((uint8)sub_8006C180())
        sub_8006C7CC();
    w_u8(0x80116960, 1);
    sub_80017970(0, -1, 0);
    sub_80050AB0();
    sub_8002A9A8(object_index, position, 4096, 5, 10);
    return sub_8006A398(r_u32(0x80116AB0), 17);
}

static uint32 sub_80148FFC(sint16 object_index)
{
    uint32 record, type_index, completed, total;
    FUNCTION_MARKER(0x80148FFC, "FULL.BASEEXT.OVL");
    if (object_index == 666)
        return 666;
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    type_index = r_u32(record);
    if (r_s16(r_u32(0x80116B98) + 20 * type_index) != 100)
        return 100;
    completed = r_u32(0x8014BAB8);
    total = r_u32(0x8014BAB4);
    ++completed;
    w_u32(0x8014BAB8, completed);
    if ((sint32)completed < (sint32)total)
    {
        sub_8008B9B4(r_u32(0x8014AED4), total - completed);
        sf_baseext_batch_1.sub_80148D1C();
        if (r_u32(0x8014BAB8) == 1)
        {
            sub_8006C9D4(-1, 34);
            return sub_8008BBCC();
        }
        return 1;
    }
    sf_baseext_batch_1.sub_80148D1C();
    sub_8006C620(35, 0, 1);
    return sf_baseext_batch_8.sub_80148D70(0);
}

static uint32 sub_80149100(sint16 object_index)
{
    uint32 objects, record, linked_index, type_index, actor;
    sint32 kind;
    FUNCTION_MARKER(0x80149100, "FULL.BASEEXT.OVL");
    objects = r_u32(0x80115CCC);
    record = objects + 76 * (uint32)object_index;
    linked_index = r_u32(record + 48);
    if (linked_index == 0xFFFFFFFF)
        return 3;
    if (linked_index == 666)
        kind = 666;
    else
    {
        type_index = r_u32(objects + 76 * linked_index);
        kind = r_s16(r_u32(0x80116B98) + 20 * type_index);
    }
    if (kind == 18)
    {
        objects = r_u32(0x80115CCC);
        actor = r_u32(objects + 76 * (uint32)object_index + 52);
        sf_baseext_batch_6.sub_80147D50(actor);
        return 1;
    }
    if (kind != 100)
        return 3;
    objects = r_u32(0x80115CCC);
    actor = r_u32(objects + 76 * linked_index + 52);
    sf_baseext_batch_8.sub_80148B58(actor);
    sub_80085D04(r_u32(0x8014AECC), 0);
    return 0;
}

const SF_BASEEXT_BATCH_9 sf_baseext_batch_9 =
{
    sub_80148E5C, sub_80148F10, sub_80148FFC, sub_80149100
};
