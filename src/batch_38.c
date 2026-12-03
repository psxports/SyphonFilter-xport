#include "game_draft.h"

static uint32 sub_80146C10(sint16 object_index, sint16 context_index)
{
    uint32 row, definition, completed, total, state, result;
    sint32 type;
    FUNCTION_MARKER(0x80146C10, "FULL.LEVSPEC.OVL");
    if (object_index == 666)
        type = 666;
    else
    {
        row = r_u32(0x80115CCC) + 76 * (uint32)object_index;
        definition = r_u32(row);
        type = r_s16(r_u32(0x80116B98) + 20 * definition);
    }
    if (type == 101)
    {
        completed = r_u32(0x801476B4);
        total = r_u32(0x801476B0);
        ++completed;
        w_u32(0x801476B4, completed);
        if ((sint32)completed < (sint32)total)
        {
            sub_8008B9B4(r_u32(0x801475F4), total - completed);
            return sf_levspec_batch_1.sub_80146B68();
        }
        sf_levspec_batch_1.sub_80146B68();
        return sub_80017C24(0);
    }
    if (type != 92)
        return 92;
    sub_8008C464(object_index);
    sub_80015364(25, 3, object_index, r_s32(0x80116AB0), 0, 0, 0, 0);
    result = (uint32)context_index << 16;
    if (r_u8(0x80116B24))
        return result;
    if (context_index == r_s32(0x80116AB0))
    {
        state = r_u32(0x8011699C);
        result = state;
        if (state)
            result = r_u32(state + 32) & 1;
        if (!result)
            result = sub_80017970(0, -2, 0);
        state = r_u32(0x8011699C);
        if (state)
        {
            result = r_u32(state + 20) | 2;
            w_u32(state + 20, result);
        }
        return result;
    }
    state = r_u32(0x8011699C);
    if (!state)
        return sub_80017970(1, -2, 1);
    result = r_u32(state + 20) & 2;
    if (!result)
        return sub_80017970(1, -2, 1);
    return result;
}

static uint32 sub_80146E60(sint16 object_index)
{
    uint32 object, completed, total, result;
    sint32 remaining;
    FUNCTION_MARKER(0x80146E60, "FULL.LEVSPEC.OVL");
    object = r_u32(r_u32(0x80115CCC) + 76 * (uint32)object_index + 52);
    remaining = r_s16(r_u32(object + 24) + 8);
    if (remaining <= 0)
        return remaining;
    completed = r_u32(0x801476BC);
    w_u32(0x801476BC, completed + 1);
    sub_8006BC98(0, 23, object, 0);
    completed = r_u32(0x801476BC);
    total = r_u32(0x801476B8);
    if ((sint32)completed < (sint32)total)
    {
        sub_8008B9B4(r_u32(0x801475F8), total - completed);
        sf_levspec_batch_1.sub_80146BBC();
    }
    else
    {
        sf_levspec_batch_1.sub_80146BBC();
        sub_80017C24(1);
    }
    sub_80028F3C(object_index, 10);
    object = r_u32(r_u32(0x80115CCC) + 76 * (uint32)object_index + 52);
    result = r_u8(object + 35) | 8;
    w_u8(object + 35, result);
    return result;
}

static uint32 sub_80146F88(sint16 object_index)
{
    FUNCTION_MARKER(0x80146F88, "FULL.LEVSPEC.OVL");
    sub_80085D04(r_u32(0x80147604), 0);
    sub_8002A890(object_index, 27, 3);
    return 0;
}

static uint32 sub_80146FD4(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80146FD4, "FULL.LEVSPEC.OVL");
    if (event == 10)
        return r_u32(0x80116300);
    return r_u32(0x80116304);
}

static uint32 sub_80147008(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80147008, "FULL.LEVSPEC.OVL");
    if (event == 3)
        return r_u32(0x801475FC);
    return r_u32(0x80147600);
}

const SF_LEVSPEC_BATCH_38 sf_levspec_batch_38 = {sub_80146C10, sub_80146E60, sub_80146F88, sub_80146FD4, sub_80147008};
