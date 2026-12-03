#include "game_draft.h"
#include "batch.h"

static uint32 sub_801473BC(sint16 object_index)
{
    uint32 record, objects, type_index, linked_index, linked_record, actor, linked, body;
    uint32 flags, text, pending;
    sint32 kind, linked_actor_index;
    FUNCTION_MARKER(0x801473BC, "FULL.CAVE.OVL");
    kind = 666;
    if (object_index != 666)
    {
        record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
        type_index = r_u32(record);
        kind = r_s16(r_u32(0x80116B98) + 20 * type_index);
    }
    objects = r_u32(0x80115CCC);
    record = objects + 76 * (uint32)object_index;
    linked_index = r_u32(record + 48);
    linked_record = objects + 76 * linked_index;
    if (kind == 29 || kind == 124)
    {
        actor = r_u32(linked_record + 52);
        linked_actor_index = r_s16(actor + 2);
        sub_80015364(27, 3, object_index, linked_actor_index, 0, 0, 0, 0);
        w_u8(0x80149E48, 1);
        linked = sf_cave_batch_19.sub_80147238(actor, 1);
        if (linked)
        {
            flags = r_u8(linked + 35);
            body = r_u32(linked + 24);
            w_u8(linked + 35, flags & 0xFD);
            w_u16(body + 8, r_u16(body + 6));
        }
        sub_80017C24(0);
        return 0;
    }
    pending = r_u8(0x80149E4C);
    actor = r_u32(linked_record + 52);
    if (pending || linked_index == 666)
        return 3;
    type_index = r_u32(linked_record);
    if (r_s16(r_u32(0x80116B98) + 20 * type_index) != 12)
        return 3;
    text = r_u32(0x80149CD4);
    w_u8(0x80149E4C, 1);
    sub_80085D04(text, 0);
    linked_actor_index = r_s16(actor + 2);
    sub_80015364(27, 3, object_index, linked_actor_index, 0, 0, 0, 0);
    return 3;
}

static uint32 sub_801475F0(sint16 object_index)
{
    uint32 objects, record, linked_index, actor;
    FUNCTION_MARKER(0x801475F0, "FULL.CAVE.OVL");
    objects = r_u32(0x80115CCC);
    record = objects + 76 * (uint32)object_index;
    linked_index = r_u32(record + 48);
    if (linked_index == 0xFFFFFFFF)
        return 1;
    actor = r_u32(objects + 76 * linked_index + 52);
    return r_s16(r_u32(actor + 24) + 8) > 0;
}

static uint32 sub_80147668(sint16 object_index)
{
    uint32 record, linked_index;
    FUNCTION_MARKER(0x80147668, "FULL.CAVE.OVL");
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    linked_index = r_u32(record + 48);
    return sub_80017ED8(linked_index == 0xFFFFFFFF, object_index, 0xFFFFFFFF);
}

static sint32 sub_801476C4(void)
{
    FUNCTION_MARKER(0x801476C4, "FULL.CAVE.OVL");
    return -1;
}

static uint32 sub_801476CC(void)
{
    FUNCTION_MARKER(0x801476CC, "FULL.CAVE.OVL");
    return r_u32(0x80149CC8);
}

static uint32 sub_801476DC(sint16 object_index, sint16 event)
{
    uint32 record, type_index;
    sint32 kind;
    FUNCTION_MARKER(0x801476DC, "FULL.CAVE.OVL");
    if (event == 1)
        return r_u32(0x80149CD8);
    if (event != 4)
        return 0;
    kind = 666;
    if (object_index != 666)
    {
        record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
        type_index = r_u32(record);
        kind = r_s16(r_u32(0x80116B98) + 20 * type_index);
    }
    if (kind == 36 || kind == 123)
        return r_u32(0x80116308);
    if (kind == 28 || kind == 122)
        return r_u32(0x80149CD0);
    return r_u32(0x80149CCC);
}

static uint32 sub_801477BC(uint32 mode)
{
    uint32 object, controller, index, offset, record, actor, type_index, count;
    uint32 flags, value;
    sint32 kind;
    FUNCTION_MARKER(0x801477BC, "FULL.CAVE.OVL");
    object = sub_800CC7C4(0x80149CEC, 0x80149CF0, 6, 3, 0);
    w_u8(object + 9, 16);
    w_u8(object + 8, 16);
    w_u8(0x80149E40, 0);
    w_u8(0x80149E44, 0);
    w_u16(0x80149E38, 1);
    w_u16(0x80149E3C, 0);
    w_u8(0x80149E48, 0);
    w_u8(0x80149E4C, 0);
    sub_80092308(0x80149D08, 0);
    controller = r_u32(0x8011699C);
    if (!r_u32(controller + 24))
        sub_80017ED8(2, -1, 3);
    if (mode == 3)
        sf_cave_batch_19.sub_801471D0();
    else
        w_u32(0x80115C80, 0x801471D0);
    sub_8001746C(0x801471FC);
    sub_8008DE18(0x80147294);
    sub_80091220(0x801473BC);
    sub_8002D2C8(0x801475F0);
    sub_8002D2D8(0x80147668);
    sub_8002D56C(0x801476C4);
    sub_8008BE80(0x801476CC);
    sub_8008BE90(0x801476DC);
    index = 0;
    offset = 0;
    if (r_s32(0x80116A5C) > 0)
    {
        do
        {
            record = r_u32(0x80115CCC) + offset;
            actor = r_u32(record + 52);
            kind = 666;
            if (index != 666)
            {
                type_index = r_u32(record);
                kind = r_s16(r_u32(0x80116B98) + 20 * type_index);
            }
            if (kind == 4)
            {
                w_u8(0x80149E40, r_u8(0x80149E40) + 1);
                flags = r_u8(actor);
                sf_cave_batch_19.sub_80147238(actor, ((flags >> 5) ^ 1) & 1);
                if (r_u8(actor) & 0x20)
                    w_u8(0x80149E44, r_u8(0x80149E44) + 1);
            }
            else if (kind == 28)
            {
                flags = r_u8(actor);
                sf_cave_batch_19.sub_80147238(actor, ((flags >> 4) ^ 1) & 1);
                value = ((r_u8(actor) >> 4) ^ 1) & 1;
                w_u8(0x80149E48, value);
            }
            else if (kind == 12)
                w_u8(0x80149E4C, ((r_u8(actor) >> 4) ^ 1) & 1);
            count = r_u32(0x80116A5C);
            ++index;
            offset += 76;
        } while ((sint32)index < (sint32)count);
    }
    w_u16(0x80116A20, 11);
    return 11;
}

const SF_CAVE_BATCH_20 sf_cave_batch_20 =
{
    sub_801473BC, sub_801475F0, sub_80147668, sub_801476C4,
    sub_801476CC, sub_801476DC, sub_801477BC
};
