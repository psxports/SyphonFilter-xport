#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146A00(sint32 object_index, uint32 objects)
{
    sint32 linked_index;
    FUNCTION_MARKER(0x80146A00, "FULL.MUSEUM.OVL");
    linked_index = r_s32(objects + 76u * (uint32)object_index + 48);
    if (linked_index != -1)
        sub_80015364(20, 1, object_index, linked_index, 0, 0, 0, 0);
    sub_800686E4(0);
    sub_80066F40(0);
    sub_80046A54(0);
    return sub_8005A17C();
}

uint32 sub_801469F0(uint32 event, uint32 context)
{
    sint32 object_index;
    uint32 objects;
    FUNCTION_MARKER(0x801469F0, "FULL.MUSEUM.OVL");
    object_index = r_s16(0x80147D30);
    objects = r_u32(0x80115CCC);
    return sub_80146A00(object_index, objects);
}

static uint32 sub_80146D24(uint32 pending)
{
    FUNCTION_MARKER(0x80146D24, "FULL.MUSEUM.OVL");
    if (pending == 0)
        return 1;
    sub_80017BB0();
    return 0;
}

static uint32 sub_80146D1C(void)
{
    FUNCTION_MARKER(0x80146D1C, "FULL.MUSEUM.OVL");
    return sub_80146D24(r_u8(0x80116B24));
}

static uint32 sub_80146D5C(uint32 identity, uint32 pending)
{
    sint16 identity_index;
    FUNCTION_MARKER(0x80146D5C, "FULL.MUSEUM.OVL");
    if (pending != 0)
        return pending;
    identity_index = identity;
    if (identity_index != r_s16(0x80116AAE))
        return (uint32)(sint32)identity_index;
    return sub_80016834(0x80146A78, 2, 0, (uint32)(sint32)identity_index);
}

static uint32 sub_80146D54(uint32 identity)
{
    FUNCTION_MARKER(0x80146D54, "FULL.MUSEUM.OVL");
    return sub_80146D5C(identity, r_u8(0x80116B24));
}

static uint32 sub_80146F28(uint32 identity, uint32 pending)
{
    sint16 identity_index;
    sint32 linked_index;
    uint32 objects, actor;
    FUNCTION_MARKER(0x80146F28, "FULL.MUSEUM.OVL");
    if (pending != 0)
        return pending;
    identity_index = identity;
    linked_index = r_s16(0x80116AAE);
    objects = r_u32(0x80115CCC);
    actor = r_u32(objects + 76u * (uint32)linked_index + 52);
    w_u8(actor + 35, r_u8(actor + 35) | 2);
    return sub_8002A2A0(0x8014693C, 45, (uint32)(sint32)identity_index, (uint32)(sint32)identity_index);
}

static uint32 sub_80146F20(uint32 identity)
{
    FUNCTION_MARKER(0x80146F20, "FULL.MUSEUM.OVL");
    return sub_80146F28(identity, r_u8(0x80116B24));
}

static uint32 sub_80146FA0(uint32 identity, sint32 object_index)
{
    uint32 objects, actor, resource, previous_result, controller;
    sint16 identity_index;
    FUNCTION_MARKER(0x80146FA0, "FULL.MUSEUM.OVL");
    objects = r_u32(0x80115CCC);
    actor = r_u32(objects + 76u * (uint32)object_index + 52);
    w_u8(actor + 35, r_u8(actor + 35) & 0xFD);
    resource = sub_80082044(0x80146944);
    identity_index = identity;
    sub_8002CFAC(identity_index, resource);
    sub_800201F0();
    /* legacy arguments of 69f0 are unused */
    sub_801469F0(0, 0);
    previous_result = sub_8006C620(57, 0, 1);
    sub_80017ED8(2, -1, previous_result);
    controller = r_u32(0x8011699C);
    if (controller != 0)
        w_u32(controller + 36, r_u32(controller + 36) & 0xFFFFFFFEu);
    return sub_80017C24(0);
}

static uint32 sub_80146F98(uint32 identity)
{
    sint32 object_index;
    FUNCTION_MARKER(0x80146F98, "FULL.MUSEUM.OVL");
    object_index = r_s16(0x80116B00);
    return sub_80146FA0(identity, object_index);
}

static uint32 sub_8014734C(uint32 context, uint32 pending)
{
    sint16 context_index;
    uint32 flag;
    FUNCTION_MARKER(0x8014734C, "FULL.MUSEUM.OVL");
    if (pending != 0)
        return pending;
    context_index = context;
    flag = (r_u32(0x8010C390u + 32u * (uint32)(sint32)context_index) >> 14) & 1;
    if (flag != 0)
        return flag;
    return sf_museum_batch_50.sub_80146A78(0, context);
}

static uint32 sub_80147344(uint32 context)
{
    FUNCTION_MARKER(0x80147344, "FULL.MUSEUM.OVL");
    return sub_8014734C(context, r_u8(0x80116B24));
}

const SF_MUSEUM_BATCH_253 sf_museum_batch_253 = {sub_801469F0, sub_80146A00, sub_80146D1C, sub_80146D24, sub_80146D54, sub_80146D5C, sub_80146F20, sub_80146F28, sub_80146F98, sub_80146FA0, sub_80147344, sub_8014734C};
