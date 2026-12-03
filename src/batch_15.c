#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146978(uint32 mode, uint32 previous_result)
{
    uint32 first, second, controller, flags, next_flags, context, task;
    sint32 selected, first_index, second_index;
    FUNCTION_MARKER(0x80146978, "FULL.CATACOMB.OVL");
    if (!mode)
    {
        first = r_u32(0x80147CB8);
        if (!first)
            return previous_result;
        second = r_u32(0x80147CBC);
        if (!second)
            return 0;
        first_index = r_s16(first + 2);
        second_index = r_s16(second + 2);
        sub_80015364(20, 4, first_index, second_index, 0, 0, 0, 0);
        context = r_u32(0x80116AB0);
        task = r_u32(0x80147CC4);
        return sub_80015364(18, 3, context, task, 0, 0, 0, 0);
    }
    controller = r_u32(0x8011699C);
    if (controller)
    {
        if (!(r_u32(controller + 24) & 1))
            sub_80017ED8(0, -1, 0);
        controller = r_u32(0x8011699C);
        w_u32(controller + 16, r_u32(controller + 16) | 1);
        if (controller)
        {
            flags = r_u32(controller + 24);
            next_flags = r_u32(controller + 28);
            w_u32(controller + 24, flags | 2);
            w_u32(controller + 28, next_flags | 2);
        }
    }
    selected = r_s16(0x80116AAE);
    if (selected == -1)
        return 0xFFFFFFFF;
    second = r_u32(0x80147CC0);
    if (!second)
        return 0;
    second_index = r_s16(second + 2);
    sub_80015364(20, 4, selected, second_index, 0, 0, 0, 0);
    context = r_u32(0x80116AB0);
    task = r_u32(0x80147CC8);
    return sub_80015364(18, 3, context, task, 0, 0, 0, 0);
}

static uint32 sub_80146AD4(uint32 enabled)
{
    uint32 text;
    uint16 item;
    FUNCTION_MARKER(0x80146AD4, "FULL.CATACOMB.OVL");
    if (enabled)
        return enabled;
    text = r_u32(0x801162F0);
    w_u8(0x80116A95, 1);
    item = sub_80085D04(text, 0);
    if (item != 0xFFFF)
        sub_800861AC(item, 1);
    sub_8005A17C();
    return sub_80046A54(0);
}

static uint32 sub_80146ACC(void)
{
    FUNCTION_MARKER(0x80146ACC, "FULL.CATACOMB.OVL");
    return sub_80146AD4(r_u8(0x80116A95));
}

static uint32 sub_80146B34(sint16 object_index, sint16 context_index)
{
    uint32 objects, context, actor, text;
    FUNCTION_MARKER(0x80146B34, "FULL.CATACOMB.OVL");
    if (object_index == r_s16(0x80116AAE))
    {
        context = r_u32(0x80116AB0);
        if ((uint32)context_index != context)
            return 4 * (uint32)object_index;
        objects = r_u32(0x80115CCC);
        actor = r_u32(objects + 76 * (uint32)object_index + 52);
        text = 0x80147B88;
    }
    else
    {
        if (object_index != r_s16(0x80116B00))
            return 4 * (uint32)object_index;
        objects = r_u32(0x80115CCC);
        context = r_u32(0x80116AB0);
        actor = r_u32(objects + 76 * (uint32)object_index + 52);
        if ((uint32)context_index == context)
            text = 0x80147C20;
        else
        {
            if (!(sub_800EC8F4() & 3))
                return 0;
            text = 0x80147C6C;
        }
    }
    return sub_8006CC94(text, actor);
}

static uint32 sub_80146C38(uint32 controller)
{
    FUNCTION_MARKER(0x80146C38, "FULL.CATACOMB.OVL");
    if (controller)
    {
        if (r_u32(controller + 16) & 1)
            return 1;
        if (r_u32(controller + 32) & 1)
            return 1;
        w_u32(controller + 20, r_u32(controller + 20) | 1);
    }
    return sub_80017970(0, -2, 0);
}

static uint32 sub_80146C30(void)
{
    FUNCTION_MARKER(0x80146C30, "FULL.CATACOMB.OVL");
    return sub_80146C38(r_u32(0x8011699C));
}

const SF_CATACOMB_BATCH_15 sf_catacomb_batch_15 =
{
    sub_80146978, sub_80146ACC, sub_80146AD4,
    sub_80146B34, sub_80146C30, sub_80146C38
};
