#include "game_draft.h"

static uint32 sub_80146EB0(void)
{
    uint32 result;
    sint32 context;
    FUNCTION_MARKER(0x80146EB0, "FULL.WHOUSE.OVL");
    uint32 actor = r_u32(0x80116B9C);
    if (r_s16(r_u32(actor + 24) + 8) > 0)
        w_u32(0x80116B4C, 273);
    result = r_u8(0x80116B24);
    if (result == 0)
        result = sub_80017970(0, -1, 0);
    sub_80020724(0, 5, 1, 0x8011B770, 0, 0, result);
    sub_800CC790(10);
    sub_80050AB0();
    context = r_s32(0x80116AB0);
    return sub_8006A398(context, 17);
}

static uint32 sub_80146F54(void)
{
    FUNCTION_MARKER(0x80146F54, "FULL.WHOUSE.OVL");
    sub_8006BC98(0, 7, 0, 0);
    return sub_8006D6E0(0, 24);
}

static sint32 sub_80146F8C(void)
{
    FUNCTION_MARKER(0x80146F8C, "FULL.WHOUSE.OVL");
    sub_8006BE10(0, 7);
    return sub_8006BE10(0, 24);
}

static sint32 sub_80147128(void)
{
    sint32 completed, total;
    uint32 format, unit;
    FUNCTION_MARKER(0x80147128, "FULL.WHOUSE.OVL");
    completed = r_s16(0x80148610);
    total = r_s16(0x8014860C);
    format = r_u32(0x8014850C);
    unit = r_u32(0x80116318);
    return sub_8008BAB8(0x80148578, format, unit, 0x80146634, completed, total);
}

static uint32 sub_8014717C(uint32 object, sint16 other)
{
    uint32 expected, result, actor, objects;
    sint32 active_index;
    sint16 index;
    FUNCTION_MARKER(0x8014717C, "FULL.WHOUSE.OVL");
    expected = r_u32(0x80116AB0);
    if ((uint32)(sint32)other != expected)
        return expected;
    result = r_u8(0x80148614);
    if (result)
        return object << 16;
    active_index = r_s16(0x80116AAE);
    index = (sint16)object;
    result = (uint32)(sint32)index << 2;
    if (index != active_index)
        return result;
    objects = r_u32(0x80115CCC);
    actor = r_u32(objects + 76 * (uint32)(sint32)index + 52);
    if (r_u8(actor) & 0x20)
        return 1;
    w_u8(0x80148614, 1);
    return sub_8006C620(128, 0, 1);
}

static uint32 sub_80147220(sint16 object_index)
{
    sint32 active_index;
    uint32 objects, actor, result, state;
    FUNCTION_MARKER(0x80147220, "FULL.WHOUSE.OVL");
    active_index = r_s16(0x80116AAE);
    if (object_index != active_index)
        return active_index;
    objects = r_u32(0x80115CCC);
    actor = r_u32(objects + 76 * (uint32)(sint32)object_index + 52);
    result = r_u8(actor) & 0x20;
    if (result)
        return result;
    if (sub_8006C180() & 0xFF)
        sub_8006C7CC();
    state = r_u32(0x8011699C);
    if (state)
    {
        uint32 flags = r_u32(state + 20);
        w_u32(state + 20, flags | 1);
    }
    return sub_80017970(0, 129, 0);
}

const SF_WHOUSE_BATCH_73 sf_whouse_batch_73 =
{
    sub_80146EB0, sub_80146F54, sub_80146F8C,
    sub_80147128, sub_8014717C, sub_80147220
};
