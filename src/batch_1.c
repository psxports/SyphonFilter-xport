#define SF_BASEEXT_LOCAL_801470A0
#include "game_draft.h"
#include "batch.h"

static sint32 sub_801470A0(void)
{
    uint32 completed, total, format, unit;
    FUNCTION_MARKER(0x801470A0, "FULL.BASEEXT.OVL");
    completed = r_u32(0x8014BAC0);
    total = r_u32(0x8014BABC);
    format = r_u32(0x8014AEAC);
    unit = r_u32(0x8014AEB4);
    return sub_8008BAB8(0x8014B954, format, unit, 0x80146634, completed, total);
}

static uint32 sub_801470F4(sint16 object_index, sint16 context_index)
{
    uint32 current_context, latch, result, objects, type_index, types;
    sint32 type;
    FUNCTION_MARKER(0x801470F4, "FULL.BASEEXT.OVL");
    current_context = r_u32(0x80116AB0);
    if ((uint32)(sint32)context_index != current_context)
        return current_context;
    latch = r_u8(0x8014BAC8);
    result = (uint32)(uint16)object_index << 16;
    if (latch)
        return result;
    result = 4 * (uint32)(sint32)object_index;
    if (object_index == 666)
        return result;
    objects = r_u32(0x80115CCC);
    type_index = r_u32(objects + 76 * (uint32)(sint32)object_index);
    types = r_u32(0x80116B98);
    type = r_s16(types + 20 * type_index);
    if (type != 103 && type != 88)
        return 88;
    w_u8(0x8014BAC8, 1);
    return sub_8006C620(38, 0, 1);
}

static sint32 sub_80148D1C(void)
{
    uint32 completed, total, format, unit;
    FUNCTION_MARKER(0x80148D1C, "FULL.BASEEXT.OVL");
    completed = r_u32(0x8014BAB8);
    total = r_u32(0x8014BAB4);
    format = r_u32(0x8014AEB0);
    unit = r_u32(0x8014AEB4);
    return sub_8008BAB8(0x8014B994, format, unit, 0x80146634, completed, total);
}

static sint32 sub_80146B68(void)
{
    uint32 completed, total, format, unit;
    FUNCTION_MARKER(0x80146B68, "FULL.LEVSPEC.OVL");
    completed = r_u32(0x801476B4);
    total = r_u32(0x801476B0);
    format = r_u32(0x801475EC);
    unit = r_u32(0x80116318);
    return sub_8008BAB8(0x80147630, format, unit, 0x80146634, completed, total);
}

static sint32 sub_80146BBC(void)
{
    uint32 completed, total, format, unit;
    FUNCTION_MARKER(0x80146BBC, "FULL.LEVSPEC.OVL");
    completed = r_u32(0x801476BC);
    total = r_u32(0x801476B8);
    format = r_u32(0x801475F0);
    unit = r_u32(0x80116318);
    return sub_8008BAB8(0x80147670, format, unit, 0x80146634, completed, total);
}

const SF_BASEEXT_BATCH_1 sf_baseext_batch_1 =
{
    sub_801470A0,
    sub_801470F4,
    sub_80148D1C
};

const SF_LEVSPEC_BATCH_1 sf_levspec_batch_1 =
{
    sub_80146B68,
    sub_80146BBC
};
