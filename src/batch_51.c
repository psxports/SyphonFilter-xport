#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146EA8(sint16 object_index)
{
    uint32 objects, descriptor;
    sint32 linked_index;
    FUNCTION_MARKER(0x80146EA8, "FULL.MUSEUM.OVL");
    objects = r_u32(0x80115CCC);
    linked_index = r_s32(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked_index == -1)
        return 1;
    descriptor = r_u32(objects + 76 * (uint32)linked_index + 52);
    return (r_u32(descriptor) & 0x22) != 0x20;
}

static sint32 sub_80147068(sint16 object_index)
{
    uint32 objects;
    FUNCTION_MARKER(0x80147068, "FULL.MUSEUM.OVL");
    objects = r_u32(0x80115CCC);
    return r_u32(objects + 76 * (uint32)(sint32)object_index + 40) == 1 ? -1 : 13;
}

static uint32 sub_801470AC(sint16 object_index)
{
    uint32 objects, linked_index;
    sint16 current_index;
    FUNCTION_MARKER(0x801470AC, "FULL.MUSEUM.OVL");
    current_index = r_s16(0x80116B00);
    objects = r_u32(0x80115CCC);
    linked_index = r_u32(objects + 76 * (uint32)(sint32)current_index + 48);
    if ((uint32)(sint32)object_index == linked_index && r_u8(0x80147D34) == 0)
    {
        w_u8(0x80147D34, 1);
        sub_8006C620(45, 0, 1);
    }
    return r_u32(0x80116304);
}

static uint32 sub_80147134(sint16 object_index, sint16 mode)
{
    uint32 objects, types;
    sint32 linked_index, type_index, type;
    FUNCTION_MARKER(0x80147134, "FULL.MUSEUM.OVL");
    if (mode != 4)
        return 0;
    objects = r_u32(0x80115CCC);
    linked_index = r_s32(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked_index == -1)
        type = 59;
    else if (linked_index == 666)
        type = 666;
    else
    {
        type_index = r_s32(objects + 76 * (uint32)linked_index);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * (uint32)type_index);
    }
    return type == 59 ? r_u32(0x80147C2C) : r_u32(0x80116308);
}

static uint32 sub_80147974(uint32 previous_result)
{
    FUNCTION_MARKER(0x80147974, "FULL.MUSEUM.OVL");
    return previous_result;
}

const SF_MUSEUM_BATCH_51 sf_museum_batch_51 =
{
    sub_80146EA8,
    sub_80147068,
    sub_801470AC,
    sub_80147134,
    sub_80147974
};
