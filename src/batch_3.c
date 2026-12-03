#include "game_draft.h"
#include "batch.h"

static sint32 sub_801471B4(uint32 object)
{
    uint32 position[3], descriptor;
    sint16 object_index;
    FUNCTION_MARKER(0x801471B4, "FULL.BASEEXT.OVL");
    object_index = r_s16(object + 2);
    sub_8002A9A8(object_index, position, 4096, 5, 10);
    descriptor = r_u32(object + 24);
    if (r_s16(descriptor + 8) > 0)
        w_u16(descriptor + 8, 0xFFFF);
    return -1;
}

static uint32 sub_80147210(sint16 event)
{
    uint8 pending;
    FUNCTION_MARKER(0x80147210, "FULL.BASEEXT.OVL");
    if ((uint8)sub_8006C180())
        sub_8006C7CC();
    pending = r_u8(0x80116B24);
    w_u8(0x80116960, 1);
    if (!pending)
    {
        w_u8(0x80116B24, 1);
        if (event != -1)
            sub_80017970(event, -1, 0);
    }
    sub_80050AB0();
    return sub_8006A398(r_s32(0x80116AB0), 17);
}

static uint32 sub_801472A0(sint16 object_index, sint16 event)
{
    uint32 objects, object;
    FUNCTION_MARKER(0x801472A0, "FULL.BASEEXT.OVL");
    objects = r_u32(0x80115CCC);
    object = r_u32(objects + 76 * (uint32)(sint32)object_index + 52);
    sub_801471B4(object);
    sub_80147210(event);
    if (r_s16(0x80130C88) == 10)
        sub_8004027C(0);
    return 10;
}

const SF_BASEEXT_BATCH_3 sf_baseext_batch_3 =
{
    sub_801471B4,
    sub_80147210,
    sub_801472A0
};
