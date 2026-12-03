#include "game_draft.h"
#include "batch.h"

uint32 sub_80092808(void)
{
    FUNCTION_MARKER(0x80092808, "SCUS_942.40");
    sub_800C8A9C(0x80092834, 2, 0xE0C00000);
    return 1;
}

static uint32 sub_80147B7C(sint16 object_index)
{
    uint32 objects, types, type_index, completed, format, pending;
    uint32 player, descriptor, state, text, length;
    sint32 total, health;
    FUNCTION_MARKER(0x80147B7C, "FULL.BASEEXT.OVL");
    if (object_index == 666)
        return 666;
    objects = r_u32(0x80115CCC);
    type_index = r_u32(objects + 76 * (uint32)(sint32)object_index);
    types = r_u32(0x80116B98);
    if (r_s16(types + 20 * type_index) != 88)
        return 88;
    completed = r_u32(0x8014BAC0);
    total = r_s32(0x8014BABC);
    completed += 1;
    w_u32(0x8014BAC0, completed);
    if ((sint32)completed < total)
    {
        format = r_u32(0x8014AEC0);
        sub_8008B9B4(format, (uint32)total - completed);
        sf_baseext_batch_1.sub_801470A0();
        if (r_u32(0x8014BAC0) == 1)
            sub_8006C620(32, 0, 1);
        sub_80045458(24);
        pending = r_u8(0x80116B24);
        if (pending)
            return pending;
        sub_800923E8(r_u32(0x8014BAAC));
        pending = r_u8(0x80116B24);
        if (pending)
            return pending;
        player = r_u32(0x80116B9C);
        descriptor = r_u32(player + 24);
        health = r_s16(descriptor + 8);
        if (health <= 0)
            return health;
        state = r_u32(player + 16);
        if (r_u8(state + 8) == 6)
            return 6;
        text = r_u32(0x801162E0);
        length = sub_800EC8A4(text);
        text = r_u32(0x801162E0);
        sub_80017530(text, 2 * length + 24);
        return sub_80092808();
    }
    sf_baseext_batch_1.sub_801470A0();
    sub_800453A4(24);
    sub_8006C620(33, 0, 1);
    if (!r_u8(0x80116B24))
        sub_800923E8(r_u32(0x8014BAAC));
    return sub_80017C24(0);
}

static uint32 sub_80147D50(uint32 object)
{
    uint32 linked_object, descriptor, flags;
    sint32 health;
    FUNCTION_MARKER(0x80147D50, "FULL.BASEEXT.OVL");
    linked_object = sub_8002BF74(object, 107);
    if (!linked_object)
        return 0;
    descriptor = r_u32(linked_object + 24);
    health = r_s16(descriptor + 8);
    if (health <= 0)
        return health;
    flags = r_u8(linked_object) & 8;
    if (!flags)
        return 0;
    return sub_8002C2E8(linked_object, object, 0);
}

static uint32 sub_80147DBC(sint16 object_index)
{
    uint32 objects, linked_index, type_index, types, object;
    sint32 type;
    FUNCTION_MARKER(0x80147DBC, "FULL.BASEEXT.OVL");
    objects = r_u32(0x80115CCC);
    linked_index = r_u32(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked_index == 0xFFFFFFFF)
        return 3;
    if (linked_index == 666)
        type = 666;
    else
    {
        type_index = r_u32(objects + 76 * linked_index);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * type_index);
    }
    if (type == 125)
    {
        objects = r_u32(0x80115CCC);
        object = r_u32(objects + 76 * (uint32)(sint32)object_index + 52);
        sub_80147D50(object);
        sub_8006C620(29, 0, 1);
        if (!r_u8(0x80116B24))
            sub_800923E8(r_u32(0x8014BAAC));
        sub_80017C24(2);
        return r_u8(0x80116B24) == 0;
    }
    objects = r_u32(0x80115CCC);
    object = r_u32(objects + 76 * linked_index + 52);
    return r_u8(object + 34) == 9 ? 1 : 3;
}

static uint32 sub_80147F28(sint16 object_index)
{
    uint32 objects, linked_index, object;
    FUNCTION_MARKER(0x80147F28, "FULL.BASEEXT.OVL");
    objects = r_u32(0x80115CCC);
    linked_index = r_u32(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked_index == 0xFFFFFFFF)
        return 1;
    object = r_u32(objects + 76 * linked_index + 52);
    return (r_u8(object) >> 5) & 1;
}

static uint32 sub_80147F98(sint16 object_index)
{
    uint32 objects, record, linked_index, type_index, types, pending;
    sint32 type;
    uint32 state;
    FUNCTION_MARKER(0x80147F98, "FULL.BASEEXT.OVL");
    objects = r_u32(0x80115CCC);
    record = objects + 76 * (uint32)(sint32)object_index;
    linked_index = r_u32(record + 48);
    if (linked_index != 0xFFFFFFFF)
    {
        if (linked_index == 666)
            type = 666;
        else
        {
            type_index = r_u32(objects + 76 * linked_index);
            types = r_u32(0x80116B98);
            type = r_s16(types + 20 * type_index);
        }
        if (type == 29)
            return sub_80017ED8(2, object_index, 29);
        return 29;
    }
    state = r_u32(record + 40);
    sub_8002D2F8(object_index, 95);
    pending = r_u8(0x8014BAC4);
    if (state == 2)
    {
        if (pending)
            return 1;
        w_u8(0x8014BAC4, 1);
        return sf_baseext_switches.sub_8014A424();
    }
    if (!pending)
        return 0;
    w_u8(0x8014BAC4, 0);
    return sf_baseext_switches.sub_8014A59C(pending);
}

const SF_BASEEXT_BATCH_6 sf_baseext_batch_6 =
{
    sub_80147B7C,
    sub_80147D50,
    sub_80147DBC,
    sub_80147F28,
    sub_80147F98
};
