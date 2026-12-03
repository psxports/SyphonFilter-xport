#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146FF8(void)
{
    FUNCTION_MARKER(0x80146FF8, "FULL.CATACOMB.OVL");
    return sub_8006BE10(0, 12);
}

static uint32 sub_80147024(uint32 pending)
{
    uint32 controller, flags, record;
    sint32 index;
    FUNCTION_MARKER(0x80147024, "FULL.CATACOMB.OVL");
    if (!pending)
    {
        controller = r_u32(0x8011699C);
        if (controller)
        {
            flags = r_u32(controller + 16);
            if ((flags & 3) == 3)
            {
                index = r_s16(0x80116B00);
                record = r_u32(0x80115CCC) + 76 * (uint32)index;
                sub_8006C620(4, r_u32(record + 52), 0);
                return 1;
            }
        }
    }
    sub_80017BB0();
    return 0;
}

static uint32 sub_8014701C(void)
{
    FUNCTION_MARKER(0x8014701C, "FULL.CATACOMB.OVL");
    return sub_80147024(r_u8(0x80116B24));
}

static uint32 sub_801470BC(sint16 object_index)
{
    sint32 index;
    FUNCTION_MARKER(0x801470BC, "FULL.CATACOMB.OVL");
    index = r_s16(r_u32(0x80147CB8) + 2);
    if (object_index != index)
        return index;
    sf_catacomb_batch_15.sub_80146ACC();
    return sf_catacomb_batch_15.sub_80146C30();
}

static uint32 sub_80147100(uint32 value)
{
    FUNCTION_MARKER(0x80147100, "FULL.CATACOMB.OVL");
    return sub_8002A2A0(0x80146958, 45, value, value);
}

static uint32 sub_80147130(uint32 value)
{
    sint32 index;
    uint32 record, actor;
    FUNCTION_MARKER(0x80147130, "FULL.CATACOMB.OVL");
    sub_80066F50(0);
    index = r_s16(0x80116AAE);
    record = r_u32(0x80115CCC) + 76 * (uint32)index;
    actor = r_u32(record + 52);
    w_u8(actor + 35, r_u8(actor + 35) | 2);
    return sub_8002A2A0(0x80146964, 45, value, value);
}

static uint32 sub_801471AC(sint16 object_index)
{
    uint32 second, record, actor;
    sint32 index;
    FUNCTION_MARKER(0x801471AC, "FULL.CATACOMB.OVL");
    second = r_u32(0x80147CBC);
    if (object_index == r_s16(second + 2))
    {
        if (r_u8(0x80147CCC))
            sub_80147100(r_u32(0x80147CC4));
    }
    else
    {
        second = r_u32(0x80147CC0);
        if (object_index == r_s16(second + 2))
        {
            index = r_s16(0x80116AAE);
            record = r_u32(0x80115CCC) + 76 * (uint32)index;
            actor = r_u32(record + 52);
            sub_80016834(0x80146D7C, 0, actor, 0);
            if (r_u8(0x80147CD0))
                sub_80147130(r_u32(0x80147CC8));
        }
    }
    return 1;
}

static uint32 sub_80147290(sint16 object_index, uint32 pending)
{
    uint32 objects, record, mode, second, flags, actor;
    sint32 index;
    FUNCTION_MARKER(0x80147290, "FULL.CATACOMB.OVL");
    if (pending)
        return pending;
    objects = r_u32(0x80115CCC);
    record = objects + 76 * (uint32)object_index;
    mode = r_u32(record + 40);
    if (mode == 1)
    {
        second = r_u32(0x80147CBC);
        w_u8(0x80147CCC, 1);
        flags = r_u8(second) & 0x20;
        if (!flags)
            return 0;
        return sub_80147100(r_u32(0x80147CC4));
    }
    if (mode != 2)
        return 2;
    index = r_s16(0x80116AAE);
    record = objects + 76 * (uint32)index;
    actor = r_u32(record + 52);
    sub_80016834(0x80146D7C, 0, actor, 0);
    second = r_u32(0x80147CC0);
    w_u8(0x80147CD0, 1);
    flags = r_u8(second) & 0x20;
    if (!flags)
        return 0;
    return sub_80147130(r_u32(0x80147CC8));
}

static uint32 sub_80147288(sint16 object_index)
{
    FUNCTION_MARKER(0x80147288, "FULL.CATACOMB.OVL");
    return sub_80147290(object_index, r_u8(0x80116B24));
}

const SF_CATACOMB_BATCH_17 sf_catacomb_batch_17 =
{
    sub_80146FF8, sub_8014701C, sub_80147024, sub_801470BC,
    sub_80147100, sub_80147130, sub_801471AC, sub_80147288, sub_80147290
};
