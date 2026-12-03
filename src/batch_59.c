#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146CF4(void)
{
    uint32 descriptor, result, player;
    sint16 object_index;
    FUNCTION_MARKER(0x80146CF4, "FULL.PARK.OVL");
    sub_80066F40(0);
    descriptor = r_u32(0x80149E00);
    object_index = r_s16(descriptor + 2);
    w_u32(0x80116B0C, 0);
    sub_80056994(object_index);
    result = r_u8(0x80149E14);
    if (result != 0)
        return result;
    player = r_u32(0x8011699C);
    if (player != 0)
    {
        result = r_u32(player + 16) & 2;
        if (result != 0)
            return result;
    }
    sub_8006C9D4(-1, 65);
    sub_80016F90(1);
    sub_800354E8();
    sub_80028F3C(r_s32(0x80116AB0), 92);
    w_u8(0x80116944, 1);
    return sub_80146CC0();
}

static uint32 sub_80147108(void)
{
    FUNCTION_MARKER(0x80147108, "FULL.PARK.OVL");
    sub_8006BE10(0, 22);
    return sub_8006BE10(0, 23);
}

static uint32 sub_80147138(void)
{
    FUNCTION_MARKER(0x80147138, "FULL.PARK.OVL");
    sub_8006BC98(0, 22, 0, 0);
    return sub_8006D6E0(0, 23);
}

static uint32 sub_801474F8(sint16 object_index)
{
    uint32 objects, group, player;
    FUNCTION_MARKER(0x801474F8, "FULL.PARK.OVL");
    objects = r_u32(0x80115CCC);
    group = r_u32(objects + 76 * (uint32)(sint32)object_index + 40);
    if ((sint32)group >= 100)
        group -= 100;
    (void)r_s16(0x80130C88);
    if (sub_8006C9A0(70, group) != 0)
    {
        player = r_u32(0x8011699C);
        if (player != 0)
            w_u32(player + 28, r_u32(player + 28) | 4);
    }
    return 1;
}

static uint32 sub_80147590(sint16 object_index)
{
    uint32 objects, types, result, player;
    sint16 linked_index;
    sint32 type_index, type;
    FUNCTION_MARKER(0x80147590, "FULL.PARK.OVL");
    objects = r_u32(0x80115CCC);
    linked_index = r_s16(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked_index == -1)
        return sub_80017ED8(1, object_index, 666);
    if (linked_index == 666)
        type = 666;
    else
    {
        type_index = r_s32(objects + 76 * (uint32)(sint32)linked_index);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * (uint32)type_index);
    }
    if (type != 4)
        return type;
    result = sub_80017ED8(2, object_index, 4);
    player = r_u32(0x8011699C);
    if (player != 0)
    {
        w_u32(player + 36, r_u32(player + 36) | 8);
        result = r_u32(player + 28) & 0xFFFFFFFB;
        w_u32(player + 28, result);
    }
    return result;
}

static uint32 sub_801476B0(sint16 mode)
{
    FUNCTION_MARKER(0x801476B0, "FULL.PARK.OVL");
    if (mode == 1)
        return r_u32(0x80116310);
    return 0;
}

const SF_PARK_BATCH_59 sf_park_batch_59 =
{
    sub_80146CF4, sub_80147108, sub_80147138,
    sub_801474F8, sub_80147590, sub_801476B0
};
