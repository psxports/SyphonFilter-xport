#include "game_draft.h"

static sint32 sub_80148548(void)
{
    FUNCTION_MARKER(0x80148548, "FULL.SUBWAY.OVL");
    sub_8006BE10(0, 24);
    sub_8006BE10(1, 25);
    sub_8006BE10(1, 26);
    return sub_8006BE10(1, 27);
}

static uint32 sub_8014860C(sint16 object_index)
{
    uint32 objects, linked, flags;
    sint32 type;
    FUNCTION_MARKER(0x8014860C, "FULL.SUBWAY.OVL");
    objects = r_u32(0x80115CCC);
    linked = r_u32(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked != 666)
    {
        uint32 record = r_u32(objects + 76 * linked);
        uint32 types = r_u32(0x80116B98);
        type = r_s16(types + 20 * record);
        if (type == 11)
            return 3;
    }
    sub_8006C620(102, 0, 1);
    flags = r_u8(0x80149910);
    w_u8(0x80149910, flags | 4);
    sub_80017C24(2);
    return 1;
}

const SF_SUBWAY_BATCH_66 sf_subway_batch_66 =
{
    sub_80148548, sub_8014860C
};
