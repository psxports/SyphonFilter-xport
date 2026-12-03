#include "game_draft.h"
#include "batch.h"

static uint32 sub_80149234(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80149234, "FULL.BASEEXT.OVL");
    if (event != 12)
        return 0;
    sub_8006C620(76, 0, 1);
    return r_u32(0x801162EC);
}

static uint32 sub_8014927C(sint16 object_index)
{
    uint32 objects, record, actor, linked_index, type_index;
    sint32 kind;
    FUNCTION_MARKER(0x8014927C, "FULL.BASEEXT.OVL");
    if (object_index != 666)
    {
        record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
        type_index = r_u32(record);
        if (r_s16(r_u32(0x80116B98) + 20 * type_index) == 100)
            return r_u32(0x8014AED0);
    }
    objects = r_u32(0x80115CCC);
    record = objects + 76 * (uint32)object_index;
    actor = r_u32(record + 52);
    if (r_u8(actor + 34) != 14)
        return 0;
    linked_index = r_u32(record + 48);
    if (linked_index == 0xFFFFFFFF)
        return 0;
    if (linked_index == 666)
        kind = 666;
    else
    {
        type_index = r_u32(objects + 76 * linked_index);
        kind = r_s16(r_u32(0x80116B98) + 20 * type_index);
    }
    if (kind == 100)
        return r_u32(0x8014AEC8);
    if (kind == 12)
        return r_u32(0x80116308);
    return 0;
}

static uint32 sub_801493CC(uint32 mode)
{
    uint32 object, field, actor, controller, result, index, types, record;
    uint32 type_index, count, flags;
    sint32 kind;
    FUNCTION_MARKER(0x801493CC, "FULL.BASEEXT.OVL");
    object = sub_800CC7C4(0x8014AED8, 0x8014AEDC, 6, 3, 0);
    w_u8(object + 9, 16);
    w_u8(object + 8, 16);
    field = r_u32(0x8014AF20);
    w_u32(0x8014BAB0, 0xFFFFFFFF);
    w_u32(0x8014BAB4, 0);
    w_u32(0x8014BAB8, 0);
    w_u8(0x8014BACC, 0);
    w_u32(field, 0x8014B994);
    sub_80092308(0x8014AF1C, 0);
    sub_8006BE10(0, 28);
    sub_8006BE10(0, 15);
    actor = r_u32(0x80116B9C);
    w_u8(0x8014BAD0, mode == 3);
    sf_baseext_batch_4.sub_801477E4(actor);
    controller = r_u32(0x8011699C);
    if (!r_u32(controller + 24))
    {
        result = sub_80017ED8(0, -1, 0);
        sub_80017ED8(1, -1, result);
        controller = r_u32(0x8011699C);
        if (controller)
            w_u32(controller + 36, r_u32(controller + 36) | 1);
    }
    sub_800686E4(0x80148E5C);
    sub_800686F4(0x80148F10);
    sub_8001746C(0x80147B58);
    sub_80090614(0x80148FFC);
    sub_80091220(0x80149100);
    sub_8008BE80(0x80149234);
    sub_8008BE90(0x8014927C);
    index = 0;
    if (r_s32(0x80116A5C) > 0)
    {
        types = r_u32(0x80116B98);
        record = r_u32(0x80115CCC);
        do
        {
            actor = r_u32(record + 52);
            kind = 666;
            if (index != 666)
            {
                type_index = r_u32(record);
                kind = r_s16(types + 20 * type_index);
            }
            if (kind == 100)
            {
                count = r_u32(0x8014BAB4);
                flags = r_u32(actor) & 0x28;
                w_u32(0x8014BAB4, count + 1);
                if (flags == 0x20)
                    w_u32(0x8014BAB8, r_u32(0x8014BAB8) + 1);
            }
            else if (kind == 12)
                w_u32(0x8014BAB0, index);
            count = r_u32(0x80116A5C);
            ++index;
            record += 76;
        } while ((sint32)index < (sint32)count);
    }
    sf_baseext_batch_1.sub_80148D1C();
    w_u16(0x80116A20, 2);
    sub_8006D3BC(100);
    return 2;
}

static uint32 sub_80149658(uint32 unused, uint32 object)
{
    FUNCTION_MARKER(0x80149658, "FULL.BASEEXT.OVL");
    sub_800CD6D8(object);
    sub_800CD724(object, 120, 14, 4);
    w_u32(object + 28, 255);
    return 255;
}

const SF_BASEEXT_BATCH_10 sf_baseext_batch_10 = {sub_80149234, sub_8014927C, sub_801493CC, sub_80149658};
