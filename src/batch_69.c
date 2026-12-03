#include "game_draft.h"

static sint32 sub_80146BF8(void)
{
    FUNCTION_MARKER(0x80146BF8, "FULL.SUBWAY2.OVL");
    sub_8006BC98(0, 7, 0, 0);
    return sub_8006BC98(0, 13, 0, 0);
}

static sint32 sub_80146C38(void)
{
    FUNCTION_MARKER(0x80146C38, "FULL.SUBWAY2.OVL");
    sub_8006BE10(0, 7);
    return sub_8006BE10(0, 13);
}

static uint32 sub_80146D20(void)
{
    FUNCTION_MARKER(0x80146D20, "FULL.SUBWAY2.OVL");
    w_u8(0x801478C4, 0);
    return sub_80017C24(1);
}

static uint32 sub_80146D48(sint16 object_index)
{
    sint32 kind = 666;
    FUNCTION_MARKER(0x80146D48, "FULL.SUBWAY2.OVL");
    if (object_index != 666)
    {
        uint32 objects = r_u32(0x80115CCC);
        uint32 record = r_u32(objects + 76 * (uint32)(sint32)object_index);
        uint32 types = r_u32(0x80116B98);
        kind = r_s16(types + 20 * record);
    }
    if (kind == 87)
    {
        sint32 index = r_s16(0x801478B8);
        uint32 objects = r_u32(0x80115CCC);
        uint32 actor = r_u32(objects + 76 * (uint32)index + 52);
        uint32 flags = r_u8(actor);
        w_u8(actor, flags & 0xEF);
        sub_8004532C(24, 1);
        sub_80085D04(r_u32(0x80147874), 0);
        sub_8006C620(123, 0, 1);
        return sub_80017C24(0);
    }
    if (kind == 88)
    {
        uint32 state = r_u32(0x8011699C);
        uint32 flags;
        if (state == 0)
            return 0;
        flags = r_u32(state + 16) & 1;
        if (flags == 0)
            return flags;
        sub_800453A4(24);
        w_u8(0x801478C0, 1);
        return sub_800401A0(5, 0, 0x80146930);
    }
    return 88;
}

static uint32 sub_80146E9C(sint16 object_index)
{
    uint32 objects, object, record, types, linked;
    uint16 handle;
    FUNCTION_MARKER(0x80146E9C, "FULL.SUBWAY2.OVL");
    if (object_index == 666)
        return 3;
    objects = r_u32(0x80115CCC);
    object = objects + 76 * (uint32)(sint32)object_index;
    record = r_u32(object);
    types = r_u32(0x80116B98);
    if (r_s16(types + 20 * record) != 123)
        return 3;
    linked = r_u32(object + 48);
    if (linked != 0xFFFFFFFF)
    {
        sint32 found = sub_8002A528((sint16)linked, 93);
        if ((uint32)found != linked)
        {
            sint16 found_index = (sint16)found;
            uint32 flags;
            objects = r_u32(0x80115CCC);
            flags = r_u16(objects + 76 * (uint32)(sint32)found_index + 36);
            if ((flags & 0x20) || r_u8(0x801478CC) == 0)
                sub_8006C620(118, 0, 1);
        }
    }
    handle = sub_80085D04(r_u32(0x80147884), 0);
    if (handle != 0xFFFF)
        sub_800861AC(handle, 1);
    w_u8(0x801478C8, 1);
    return 1;
}

static uint32 sub_80146FD8(sint16 object_index)
{
    uint32 objects, linked;
    sint32 kind = 666;
    FUNCTION_MARKER(0x80146FD8, "FULL.SUBWAY2.OVL");
    objects = r_u32(0x80115CCC);
    linked = r_u32(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked == 0xFFFFFFFF)
        return 1;
    if (linked != 666)
    {
        uint32 record = r_u32(objects + 76 * linked);
        uint32 types = r_u32(0x80116B98);
        kind = r_s16(types + 20 * record);
    }
    if (kind == 93)
    {
        sint16 linked_index = (sint16)linked;
        objects = r_u32(0x80115CCC);
        if (r_u16(objects + 76 * (uint32)(sint32)linked_index + 36) & 0x20)
            return 0;
        if (r_u8(0x801478C8))
            return 0;
        if (r_u32(0x8012F9B8) == 0)
            return 0;
        w_u8(0x801478CC, 1);
        return 1;
    }
    if (kind == 46)
    {
        uint32 actor;
        objects = r_u32(0x80115CCC);
        actor = r_u32(objects + 76 * linked + 52);
        return (r_u8(actor + 1) & 0x80) == 0;
    }
    if (r_u8(0x801478C0))
        return 0;
    if (r_u8(0x801478C4))
        return 0;
    {
        uint32 actor;
        sint32 found;
        objects = r_u32(0x80115CCC);
        actor = r_u32(objects + 76 * linked + 52);
        if (r_s16(r_u32(actor + 24) + 8) == -1)
            return 0;
        found = sub_8002A528((sint16)linked, 93);
        if ((uint32)found != linked)
        {
            sint16 found_index = (sint16)found;
            objects = r_u32(0x80115CCC);
            return (r_u16(objects + 76 * (uint32)(sint32)found_index + 36) & 0x20) == 0;
        }
    }
    return 1;
}

static uint32 sub_801471F8(sint16 object_index)
{
    uint32 objects, result, state, index;
    sint32 count;
    FUNCTION_MARKER(0x801471F8, "FULL.SUBWAY2.OVL");
    objects = r_u32(0x80115CCC);
    if (r_s16(objects + 76 * (uint32)(sint32)object_index + 48) == -1)
        return 0xFFFFFFFF;
    result = sub_80017ED8(0, object_index, 0xFFFFFFFF);
    sub_80017ED8(1, -1, result);
    state = r_u32(0x8011699C);
    if (state == 0)
        return 0;
    count = r_s32(state + 8);
    if (count <= 0)
        return state;
    index = 0;
    do
    {
        uint32 flags = r_u32(state + 36);
        w_u32(state + 36, flags | ((uint32)1 << (index & 31)));
        ++index;
    } while ((sint32)index < count);
    return 0;
}

static uint32 sub_801472B0(void)
{
    FUNCTION_MARKER(0x801472B0, "FULL.SUBWAY2.OVL");
    return r_u32(0x80147878);
}

static uint32 sub_801472C0(sint16 object_index, sint16 event)
{
    FUNCTION_MARKER(0x801472C0, "FULL.SUBWAY2.OVL");
    if (event == 3)
    {
        if (object_index != 666)
        {
            uint32 objects = r_u32(0x80115CCC);
            uint32 record = r_u32(objects + 76 * (uint32)(sint32)object_index);
            uint32 types = r_u32(0x80116B98);
            if (r_s16(types + 20 * record) == 87)
                return r_u32(0x8010DE88);
        }
        return r_u32(0x8014787C);
    }
    if (event == 4)
        return r_u32(0x80147880);
    return 0;
}

static uint32 sub_8014736C(uint32 phase)
{
    uint32 state, row, actor, objects, record, types, flags, index = 0, offset = 0;
    sint32 kind, count;
    FUNCTION_MARKER(0x8014736C, "FULL.SUBWAY2.OVL");
    w_u32(0x801478B4, 0);
    w_u16(0x801478B8, 0xFFFF);
    w_u16(0x801478BC, 0xFFFF);
    w_u8(0x801478C0, 0);
    w_u8(0x801478C4, 0);
    w_u8(0x801478C8, 0);
    sub_8003CD50();
    sub_80092308(0x8014788C, 0);
    state = r_u32(0x8011699C);
    if (r_u32(state + 24) == 0)
        sub_80017ED8(2, -1, 0);
    row = r_u32(0x80147890);
    w_u32(row + 8, 0x80127D70);
    if (phase == 3 || r_u8(0x80116AF0))
        sub_80146BF8();
    else
        w_u32(0x80115C80, 0x80146BF8);
    w_u8(0x8011692C, 1);
    sub_800686E4(0x80146A44);
    sub_800686F4(0x80146AA0);
    sub_8001746C(0x80146C38);
    sub_8001745C(0x80146C68);
    sub_80066F50((sint32)0x80066848);
    sub_80091CF8((sint32)0x80146D20);
    sub_80090614((sint32)0x80146D48);
    sub_80091220((sint32)0x80146E9C);
    sub_8002D2C8((sint32)0x80146FD8);
    sub_8002D2D8((sint32)0x801471F8);
    sub_8008BE80((sint32)0x801472B0);
    sub_8008BE90((sint32)0x801472C0);
    count = r_s32(0x80116A5C);
    if (count > 0)
    {
        do
        {
            objects = r_u32(0x80115CCC);
            row = objects + offset;
            actor = r_u32(row + 52);
            kind = 666;
            if (index != 666)
            {
                record = r_u32(row);
                types = r_u32(0x80116B98);
                kind = r_s16(types + 20 * record);
            }
            if (kind == 88)
            {
                state = r_u32(0x8011699C);
                w_u16(0x801478B8, index);
                if (state == 0 || (r_u32(state + 16) & 1) == 0)
                {
                    flags = r_u8(actor);
                    w_u8(actor, flags | 0x10);
                }
            }
            else if (kind == 118)
            {
                state = r_u32(0x8011699C);
                w_u16(0x801478BC, index);
                if (state == 0 || (r_u32(state + 16) & 2) == 0)
                {
                    uint32 health = r_u32(actor + 24);
                    w_u16(health + 6, 0x7FFF);
                    w_u16(health + 8, 0x7FFF);
                }
            }
            else if (kind == 46)
            {
                uint32 found = sub_8002A634((sint16)index, 53);
                sint32 linked_index = r_s16(found + 2);
                sint32 linked_kind = 666;
                w_u32(0x801478B4, found);
                if (linked_index != 666)
                {
                    objects = r_u32(0x80115CCC);
                    record = r_u32(objects + 76 * (uint32)linked_index);
                    types = r_u32(0x80116B98);
                    linked_kind = r_s16(types + 20 * record);
                }
                flags = r_u8(actor);
                w_u8(actor, flags | 0x20);
                found = r_u32(0x801478B4);
                if (r_s16(found + 2) != (sint32)index && linked_kind == 53)
                {
                    flags = r_u8(found + 35);
                    w_u8(found + 35, flags | 2);
                }
                else
                    w_u32(0x801478B4, 0);
                found = r_u32(0x801478B4);
                if (r_s16(r_u32(found + 24) + 8) <= 0)
                {
                    uint32 total = r_u32(0x8011698C);
                    w_u32(0x8011698C, total + 1);
                }
            }
            else if (kind == 123)
            {
                flags = r_u8(actor);
                w_u8(0x801478C8, flags & 0x20);
            }
            else if (kind == 93)
            {
                uint32 linked;
                objects = r_u32(0x80115CCC);
                linked = r_u32(objects + offset + 48);
                if (linked != 0xFFFFFFFF)
                {
                    sint32 linked_kind = 666;
                    if (linked != 666)
                    {
                        record = r_u32(objects + 76 * linked);
                        types = r_u32(0x80116B98);
                        linked_kind = r_s16(types + 20 * record);
                    }
                    if (linked_kind == 93)
                    {
                        sint16 linked_index = (sint16)linked;
                        objects = r_u32(0x80115CCC);
                        if (r_u16(objects + 76 * (uint32)(sint32)linked_index + 36) & 0x20)
                            w_u8(0x801478CC, 1);
                    }
                }
            }
            count = r_s32(0x80116A5C);
            ++index;
            offset += 76;
        } while ((sint32)index < count);
    }
    w_u16(0x80116A20, 11);
    return 11;
}

const SF_SUBWAY2_BATCH_69 sf_subway2_batch_69 =
{
    sub_80146BF8, sub_80146C38, sub_80146D20, sub_80146D48,
    sub_80146E9C, sub_80146FD8, sub_801471F8, sub_801472B0,
    sub_801472C0, sub_8014736C
};
