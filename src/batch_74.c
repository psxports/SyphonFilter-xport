#include "game_draft.h"

static uint32 sub_80147334(sint16 object_index)
{
    sint32 kind = 666, total;
    sint16 completed;
    uint16 next;
    uint32 result, player, format;
    FUNCTION_MARKER(0x80147334, "FULL.WHOUSE.OVL");
    if (object_index != 666)
    {
        uint32 objects = r_u32(0x80115CCC);
        uint32 record = r_u32(objects + 76 * (uint32)(sint32)object_index);
        uint32 types = r_u32(0x80116B98);
        kind = r_s16(types + 20 * record);
    }
    if (kind != 89)
        return 89;
    next = r_u16(0x80148610) + 1;
    total = r_s16(0x8014860C);
    w_u16(0x80148610, next);
    completed = (sint16)next;
    if (completed < total)
    {
        format = r_u32(0x80148510);
        sub_8008B9B4(format, total - completed);
        sf_whouse_batch_73.sub_80147128();
        if (r_s16(0x80148610) == 1 && r_s16(0x80130C88) == 14)
        {
            sub_8006C9D4(-1, 126);
            sub_80016F90(1);
            sub_800354E8();
            sub_80028F3C(r_s32(0x80116AB0), 92);
            w_u8(0x80116944, 1);
        }
        result = r_u8(0x80116B24);
        if (result)
            return result;
        player = r_u32(0x80116B9C);
        {
            sint32 health = r_s16(r_u32(player + 24) + 8);
            if (health <= 0)
                return health;
        }
        if (r_u8(r_u32(player + 16) + 8) == 6)
            return 6;
        {
            uint32 text = r_u32(0x801162E0);
            uint32 length = sub_800EC8A4(text);
            uint32 duration = (length << 1) + 24;
            text = r_u32(0x801162E0);
            sub_80017530(text, duration);
        }
        return sub_80092808();
    }
    sf_whouse_batch_73.sub_80147128();
    if (r_s16(0x80130C88) == 15)
    {
        sub_8006C9D4(-1, 131);
        sub_80016F90(1);
        sub_800354E8();
        sub_80028F3C(r_s32(0x80116AB0), 92);
        w_u8(0x80116944, 1);
    }
    return sub_80017C24(2);
}

static uint32 sub_80147538(sint16 object_index)
{
    sint32 kind = 666, count;
    uint32 index = 0, offset = 0;
    FUNCTION_MARKER(0x80147538, "FULL.WHOUSE.OVL");
    if (object_index != 666)
    {
        uint32 objects = r_u32(0x80115CCC);
        uint32 record = r_u32(objects + 76 * (uint32)(sint32)object_index);
        uint32 types = r_u32(0x80116B98);
        kind = r_s16(types + 20 * record);
    }
    if (kind != 36 && kind != 123)
        return 3;
    count = r_s32(0x80116A5C);
    w_u8(0x80116A3C, 0);
    if (count > 0)
    {
        do
        {
            if (index != 666)
            {
                uint32 objects = r_u32(0x80115CCC);
                uint32 record = r_u32(objects + offset);
                uint32 types = r_u32(0x80116B98);
                if (r_s16(types + 20 * record) == 96)
                    sub_80015364(27, 4, object_index, index, 0, 0, 0, 0);
            }
            count = r_s32(0x80116A5C);
            ++index;
            offset += 76;
        } while ((sint32)index < count);
    }
    sub_80017C24(1);
    return 0;
}

static uint32 sub_80147690(sint16 object_index)
{
    uint32 objects, object, flags, linked;
    sint32 active_index;
    FUNCTION_MARKER(0x80147690, "FULL.WHOUSE.OVL");
    objects = r_u32(0x80115CCC);
    object = objects + 76 * (uint32)(sint32)object_index;
    flags = r_u8(0x80116B24);
    linked = r_u32(object + 48);
    if (flags)
        return object;
    active_index = r_s16(0x80116AAE);
    if (linked != (uint32)active_index)
        return active_index;
    return sub_8002A2A0(0x80146E44, 45, object_index, object_index);
}

static sint32 sub_801477C8(void)
{
    FUNCTION_MARKER(0x801477C8, "FULL.WHOUSE.OVL");
    return r_u8(0x80116A3C) ? 33 : -1;
}

static uint32 sub_801477E8(void)
{
    FUNCTION_MARKER(0x801477E8, "FULL.WHOUSE.OVL");
    return 0x80146634;
}

static uint32 sub_801477F8(sint16 event)
{
    FUNCTION_MARKER(0x801477F8, "FULL.WHOUSE.OVL");
    if (event == 0)
        return 0x80146634;
    if (event == 3)
        return r_u32(0x80148514);
    if (event == 4)
        return r_u32(0x8011630C);
    return 0;
}

const SF_WHOUSE_BATCH_74 sf_whouse_batch_74 =
{
    sub_80147334, sub_80147538, sub_80147690,
    sub_801477C8, sub_801477E8, sub_801477F8
};
