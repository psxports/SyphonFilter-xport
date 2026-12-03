#include "game_draft.h"
#include "batch.h"

static uint32 sub_8014731C(sint16 object_index, sint16 context_index, sint16 event)
{
    uint32 objects, types, type_index, object, linked_object, state;
    sint16 linked_index, found_index;
    sint32 type;
    FUNCTION_MARKER(0x8014731C, "FULL.BASEEXT.OVL");
    if (object_index == 666)
        type = 666;
    else
    {
        objects = r_u32(0x80115CCC);
        type_index = r_u32(objects + 76 * (uint32)(sint32)object_index);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * type_index);
    }
    if (type == 88)
    {
        objects = r_u32(0x80115CCC);
        object = r_u32(objects + 76 * (uint32)(sint32)object_index + 52);
        if (r_u8(object) & 0x20)
        {
            linked_object = sub_8002A634(object_index, 103);
            found_index = r_s16(linked_object + 2);
            if (found_index != object_index)
                sf_baseext_batch_3.sub_801472A0(found_index, event);
        }
        return 1;
    }
    if (type != 103)
        return 0;
    objects = r_u32(0x80115CCC);
    linked_index = r_s16(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked_index == -1)
        return 0;
    if (linked_index == 666)
        return 1;
    type_index = r_u32(objects + 76 * (uint32)(sint32)linked_index);
    types = r_u32(0x80116B98);
    if (r_s16(types + 20 * type_index) == 88)
    {
        sf_baseext_batch_3.sub_801472A0(object_index, event);
        objects = r_u32(0x80115CCC);
        linked_object = r_u32(objects + 76 * (uint32)(sint32)linked_index + 52);
        state = r_u32(linked_object + 24);
        sub_80069CB0(-1, context_index, linked_index, r_s16(state + 8), 17);
    }
    return 1;
}

static sint32 sub_801477B8(void)
{
    FUNCTION_MARKER(0x801477B8, "FULL.BASEEXT.OVL");
    return sub_8006BC98(0, 15, 0, 0);
}

static sint32 sub_801477E4(uint32 mode)
{
    uint32 objects, record, object, descriptor, type_index, types, offset = 0;
    sint32 index = 0, count, type;
    uint16 item;
    FUNCTION_MARKER(0x801477E4, "FULL.BASEEXT.OVL");
    if (!mode)
    {
        item = sub_80085D04(r_u32(0x801162F0), 0);
        if (item != 0xFFFF)
            sub_800861AC(item, 1);
    }
    if (r_u8(0x8014BAD0))
        sub_801477B8();
    else
        w_u32(0x80115C80, 0x801477B8);
    count = r_s32(0x80116A5C);
    if (count > 0)
    {
        do
        {
            objects = r_u32(0x80115CCC);
            record = objects + offset;
            object = r_u32(record + 52);
            if (index == 666)
                type = 666;
            else
            {
                type_index = r_u32(record);
                types = r_u32(0x80116B98);
                type = r_s16(types + 20 * type_index);
            }
            if (object)
            {
                descriptor = r_u32(object + 24);
                if (r_s16(descriptor + 8) > 0)
                {
                    if (type == 22)
                    {
                        if (!mode && (r_u8(object) & 0x40))
                            sub_8006BC98(0, 20, 0, 0);
                        sub_80015364(20, 2, 0xFFFE, index, 0, 0, 0, 0);
                    }
                    else if (type == 110 && !(r_u8(object) & 2))
                        sub_80015364(20, 2, 0xFFFE, index, 0, 0, 0, 0);
                }
            }
            count = r_s32(0x80116A5C);
            ++index;
            offset += 76;
        } while (index < count);
    }
    sub_80016834(0x801477E4, 0, 0, 0);
    objects = r_u32(0x80116AB0);
    offset = 76 * objects;
    objects = r_u32(0x80115CCC);
    object = r_u32(objects + offset + 52);
    descriptor = r_u32(object + 8);
    sub_800C8A9C(0x801476CC, 0, descriptor);
    w_u8(0x80116A95, 1);
    w_u32(0x8014BAAC, 1);
    return sub_8005A17C();
}

/* the original tail receives its deadline in v1 from the preceding entry */
static uint32 sub_80147A18(uint32 deadline)
{
    uint32 now;
    FUNCTION_MARKER(0x80147A18, "FULL.BASEEXT.OVL");
    if (!deadline)
        return sub_801477E4(0);
    now = r_u32(0x801169A4);
    if (deadline < now)
        return 1;
    return sub_801477E4(0);
}

static uint32 sub_80147A10(void)
{
    FUNCTION_MARKER(0x80147A10, "FULL.BASEEXT.OVL");
    return sub_80147A18(r_u32(0x8014BAAC));
}

static uint32 sub_80147524(sint16 object_index, sint16 context_index)
{
    uint32 objects, types, type_index, deadline, now, object;
    sint32 type;
    FUNCTION_MARKER(0x80147524, "FULL.BASEEXT.OVL");
    if ((uint8)sub_8014731C(object_index, context_index, 0))
        return 666;
    if (object_index == 666)
        type = 666;
    else
    {
        objects = r_u32(0x80115CCC);
        type_index = r_u32(objects + 76 * (uint32)(sint32)object_index);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * type_index);
    }
    if (type == 33 || type == 61)
        return sub_80147A10();
    deadline = r_u32(0x8014BAAC);
    if (deadline)
    {
        now = r_u32(0x801169A4);
        if (deadline < now)
            return 1;
    }
    objects = r_u32(0x80115CCC);
    object = r_u32(objects + 76 * (uint32)(sint32)object_index + 52);
    if (r_u8(object + 34) != 2 && type != 22)
        return 22;
    if (deadline == 1)
        deadline = r_u32(0x801169A4) + 12000;
    else
        deadline -= 1200;
    w_u32(0x8014BAAC, deadline);
    deadline = r_u32(0x8014BAAC);
    now = r_u32(0x801169A4);
    if (now < deadline)
        return sub_80016834(0x801477E4, deadline - now, 0, 1);
    return sub_801477E4(0);
}

static uint32 sub_801476CC(uint32 object)
{
    uint32 components, result;
    sint32 x, y, z;
    FUNCTION_MARKER(0x801476CC, "FULL.BASEEXT.OVL");
    components = r_u32(object + 28);
    x = r_s16(components + 4);
    y = r_s16(components + 6);
    z = r_s16(components + 8);
    if (x + y + z < 4001)
        result = sub_800C8A9C(0x801476CC, 5, object);
    else
    {
        if (!r_u8(0x8014AF44))
        {
            sub_800C8A9C(0x801476CC, 2, object);
            w_u8(0x8014AF44, 1);
            return 1;
        }
        w_u32(0x8014BAAC, 1);
        sub_80016834(0x801477E4, 0, 0, 1);
        if ((uint8)sub_8006C180())
            sub_8006C7CC();
        sub_8006C620(177, 0, 1);
        result = sub_801477E4(0);
    }
    w_u8(0x8014AF44, 0);
    return result;
}

const SF_BASEEXT_BATCH_4 sf_baseext_batch_4 =
{
    sub_8014731C,
    sub_80147524,
    sub_801476CC,
    sub_801477B8,
    sub_801477E4,
    sub_80147A10,
    sub_80147A18
};
