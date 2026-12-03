#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146A78(uint32 event, uint32 context)
{
    uint32 result, player, objects, object, descriptor;
    sint16 object_index, related_index, event_index = event;
    FUNCTION_MARKER(0x80146A78, "FULL.MUSEUM.OVL");
    sub_801469F0(event, context);
    result = r_u8(0x80116B24);
    if (result != 0)
        return result;
    player = r_u32(0x8011699C);
    if (player != 0)
    {
        result = r_u32(player + 16) & 1;
        if (result != 0)
            return result;
    }
    object_index = r_s16(0x80116AAE);
    objects = r_u32(0x80115CCC);
    object = r_u32(objects + 76 * (uint32)(sint32)object_index + 52);
    descriptor = r_u32(object + 24);
    if (r_s16(descriptor + 8) > 0)
    {
        related_index = r_s16(object + 2);
        w_u8(objects + 76 * (uint32)(sint32)related_index + 36, 4);
        related_index = r_s16(object + 2);
        sub_80028F3C(related_index, 37);
        descriptor = r_u32(object + 28);
        w_u8(descriptor + 71, 80);
        sub_80059FCC(object, 2, 1, 0);
    }
    player = r_u32(0x8011699C);
    if (player != 0)
        w_u32(player + 20, r_u32(player + 20) | 1);
    return sub_80017970(event_index, 55, 0);
}

static uint32 sub_80146BB4(uint32 object, sint16 context)
{
    uint32 result;
    sint16 object_index = object;
    FUNCTION_MARKER(0x80146BB4, "FULL.MUSEUM.OVL");
    result = r_u32(0x80116AB0);
    if ((sint32)context != (sint32)result)
        return result;
    if (r_u8(0x80116B24) != 0)
        return object << 16;
    if (object_index != r_s16(0x80116AAE))
        return (sint32)object_index;
    return sub_80146A78(0, (sint32)context);
}

static uint32 sub_80146C10(uint32 object)
{
    sint16 object_index = object;
    FUNCTION_MARKER(0x80146C10, "FULL.MUSEUM.OVL");
    if (r_u8(0x80116B24) == 0 && object_index == r_s16(0x80116AAE))
        return sub_80146A78(0, object);
    if (object_index != r_s16(0x80116B00))
        return (sint32)object_index;
    if ((uint8)sub_8006C180() != 0)
        sub_8006C7CC();
    sub_8006C9D4(-1, 44);
    sub_80016F90(1);
    sub_800354E8();
    sub_80028F3C(r_s32(0x80116AB0), 92);
    w_u8(0x80116944, 1);
    return 1;
}

static uint32 sub_80146CCC(void)
{
    FUNCTION_MARKER(0x80146CCC, "FULL.MUSEUM.OVL");
    return sub_8006BC98(0, 12, 0, 0);
}

static uint32 sub_80146CF8(void)
{
    FUNCTION_MARKER(0x80146CF8, "FULL.MUSEUM.OVL");
    return sub_8006BE10(0, 12);
}

static uint32 sub_80146DA0(sint16 object_index)
{
    uint32 objects, record, types, descriptor;
    sint32 type_index, related_index, linked_index;
    FUNCTION_MARKER(0x80146DA0, "FULL.MUSEUM.OVL");
    if (object_index == 666)
        return 3;
    objects = r_u32(0x80115CCC);
    record = objects + 76 * (uint32)(sint32)object_index;
    type_index = r_s32(record);
    types = r_u32(0x80116B98);
    if (r_s16(types + 20 * (uint32)type_index) != 65)
        return 3;
    descriptor = r_u32(record + 52);
    related_index = r_s16(descriptor + 2);
    linked_index = r_s32(objects + 76 * (uint32)related_index + 48);
    if (linked_index != -1)
    {
        descriptor = r_u32(objects + 76 * (uint32)linked_index + 52);
        if ((r_u8(descriptor) & 8) != 0)
            return 2;
        sub_80015364(35, 3, object_index, linked_index, 0, 0, 0, 0);
    }
    return 2;
}

const SF_MUSEUM_BATCH_50 sf_museum_batch_50 =
{
    sub_80146A78,
    sub_80146BB4,
    sub_80146C10,
    sub_80146CCC,
    sub_80146CF8,
    sub_80146DA0
};
