#include "game_draft.h"

static uint32 sub_80146FBC(uint32 phase)
{
    uint32 state;
    sint16 delay;
    FUNCTION_MARKER(0x80146FBC, "FULL.WHOUSE.OVL");
    w_u8(0x80116A95, 1);
    sub_8005A17C();
    sub_80092308(0x80148518, 0);
    state = r_u32(0x8011699C);
    if (r_u32(state + 24) == 0)
    {
        sub_80017ED8(0, -1, 0);
        state = r_u32(0x8011699C);
        if (state)
        {
            sint32 count = r_s32(state + 8);
            uint32 index = 0;
            if (count > 0)
            {
                do
                {
                    uint32 flags = r_u32(state + 36);
                    w_u32(state + 36, flags | ((uint32)1 << (index & 31)));
                    ++index;
                } while ((sint32)index < count);
            }
        }
        delay = 900;
    }
    else
        delay = sub_80040288() / 20;
    sub_80040154(delay, 0, (sint32)0x80146EB0);
    if (phase == 3)
        sf_whouse_batch_73.sub_80146F54();
    else
        w_u32(0x80115C80, 0x80146F54);
    w_u8(0x8011692C, 1);
    sub_8001746C(0x80146F8C);
    w_u16(0x80116A20, 20);
    return 20;
}

static uint32 sub_80146A44(sint16 object_index, sint16 other)
{
    uint32 expected;
    FUNCTION_MARKER(0x80146A44, "FULL.SUBWAY2.OVL");
    expected = r_u32(0x80116AB0);
    if ((uint32)(sint32)other != expected)
        return expected;
    sub_80066A74(object_index);
    return sub_80091AEC(object_index);
}

static uint32 sub_80147E48(sint16 object_index, sint16 other)
{
    uint32 expected, flags;
    FUNCTION_MARKER(0x80147E48, "FULL.SUBWAY.OVL");
    expected = r_u32(0x80116AB0);
    if ((uint32)(sint32)other != expected)
        return expected;
    flags = r_u8(0x80149910);
    if ((flags & 0x10) == 0 && r_s16(0x80130C88) == 0 && object_index != 666)
    {
        uint32 objects = r_u32(0x80115CCC);
        uint32 record = r_u32(objects + 76 * (uint32)(sint32)object_index);
        uint32 types = r_u32(0x80116B98);
        if (r_s16(types + 20 * record) == 53)
        {
            uint32 message = r_u32(0x80116320);
            w_u8(0x80149910, flags | 0x10);
            sub_80085EB0((uint16)object_index, message, 40, 0);
        }
    }
    sub_80066A74(object_index);
    return sub_80091AEC(object_index);
}

const SF_DEPENDENCY_OWNERS_BATCH_77 sf_dependency_owners_batch_77 =
{
    sub_80146FBC, sub_80146A44, sub_80147E48
};
