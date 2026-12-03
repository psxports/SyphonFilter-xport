#include "game_draft.h"

/* original sha256: 711638c061e0853acdd2a959c6cb3ed3d62310ac931a07404aeaae3de896965b */
static uint32 sub_80146AA0(sint16 object_index, sint16 other_index)
{
    FUNCTION_MARKER(0x80146AA0, "FULL.SUBWAY2.OVL");
    uint32 row = r_u32(0x80115CCC) + (uint32)object_index * 76u;
    uint32 actor = r_u32(row + 52);
    sint16 kind = 666;
    uint32 result;

    if (object_index != 666)
    {
        uint32 type_index = r_u32(row);
        uint32 types = r_u32(0x80116B98);
        kind = r_s16(types + type_index * 20u);
    }
    if (kind == 53)
    {
        result = r_u8(0x80116960);
        if (result != 0)
            return result;
        row = r_u32(0x80115CCC) + (uint32)object_index * 76u;
        return sub_80066B08(object_index, other_index, r_s16(row + 48), 0, 1);
    }
    if (kind == 46)
    {
        result = r_u8(actor + 1) & 0x80;
        if (result != 0)
            return result;
        return sub_80091B9C(1, 107, 0);
    }
    if (kind != 88)
        return 88;
    result = r_u8(actor) & 0x20;
    if (result == 0)
        return result;
    result = r_u8(0x801478C0);
    if (result == 0)
        return result;
    return sf_subway2_batch_265.sub_80146930();
}

/* original sha256: 356d5801a4f548b5fe4abbee6aebaa12a6e95a8f8130e5dc1b4536a71e29ac59 */
static uint32 sub_80146A88(sint16 object_index, sint16 other_index)
{
    FUNCTION_MARKER(0x80146A88, "FULL.PARK2.OVL");
    uint32 expected = r_u32(0x80116AB0);
    if ((uint32)other_index == expected)
        return sub_80091AEC(object_index);
    return expected;
}

/* original sha256: 10a3e6ffcd5abcba590d8f15ec2391291bac02db32c1acab8402eaa41cc3ce57 */
static uint32 sub_80146AC0(sint16 object_index)
{
    FUNCTION_MARKER(0x80146AC0, "FULL.PARK2.OVL");
    uint32 expected = r_u32(0x80116AB0);
    uint32 result;
    uint32 row;
    uint32 type_index;
    uint32 types;
    sint16 kind;

    if ((uint32)object_index == expected)
    {
        result = r_u8(0x80116B24);
        if (result == 0)
            return sub_8006C620(77, 0, 1);
        return result;
    }
    if (object_index == 666)
        return (uint32)object_index << 2;
    row = r_u32(0x80115CCC) + (uint32)object_index * 76u;
    type_index = r_u32(row);
    types = r_u32(0x80116B98);
    kind = r_s16(types + type_index * 20u);
    if (kind == 46)
    {
        uint8 active = r_u8(0x80116B24);
        if (active != 0)
            return 1;
        w_u8(0x8014A404, 1);
        return sub_80091B9C(0, 107, 0);
    }
    if (kind != 60)
        return 60;
    if (r_u8(0x80116B24) == 0)
    {
        uint8 available = sub_8006C180();
        if (available != 0)
            sub_8006C7CC();
    }
    {
        sint32 parameter = r_s32(0x8014A3FC);
        sub_8006CB74(0x80148DB8, parameter);
    }
    result = r_u8(0x80116B24);
    if (result != 0)
        return result;
    {
        uint32 state = r_u32(0x8011699C);
        if (state != 0)
        {
            uint32 flags = r_u32(state + 24);
            if ((flags & 1) == 0)
                sub_80017ED8(0, -1, 0);
            state = r_u32(0x8011699C);
            flags = r_u32(state + 16);
            w_u32(state + 16, flags | 1);
        }
    }
    return sub_80017698(0);
}

const SF_SUBWAY2_BATCH_78 sf_subway2_batch_78 = { sub_80146AA0 };
const SF_PARK2_BATCH_78 sf_park2_batch_78 = { sub_80146A88, sub_80146AC0 };
