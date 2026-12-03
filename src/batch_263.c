#include "batch.h"

/* full SUBWAY originals and audit: subway-transition-mode-audit.json */
static uint32 sub_801488C8(sint16 entity_index)
{
    FUNCTION_MARKER(0x801488C8, "FULL.SUBWAY.OVL");
    uint32 table = r_u32(0x80115CCC);
    uint32 row = table + 76 * (uint32)(sint32)entity_index;
    sint32 linked = r_s32(row + 48);
    sint32 kind;
    uint32 flags;
    if (linked == -1)
    {
        uint32 source;
        flags = r_u16(row + 36);
        w_u16(row + 36, flags & 0xFFDF);
        source = r_u32(0x80149858);
        w_u32(0x801499B0, 0);
        sub_800EC894(0x80149914, source);
        w_u16(0x8014999A, 40);
        w_u16(0x80149994, 320);
        w_u16(0x80149996, 240);
        w_u16(0x80149998, 0);
        w_u8(0x8014999D, 0);
        w_u32(0x801499A0, entity_index);
        w_u32(0x801499A4, entity_index);
        w_u8(0x8014999C, 1);
        sub_80015CF0(0x80146C10, 14, 0x80148B5C);
        return sub_8006CF48(1);
    }
    if (linked == 666)
        kind = 666;
    else
    {
        uint32 type = r_u32(table + 76 * (uint32)linked);
        uint32 kinds = r_u32(0x80116B98);
        kind = r_s16(kinds + 20 * type);
    }
    if (kind == 46)
    {
        sint32 mode = sub_80147D88(linked);
        uint32 controller = r_u32(0x8011699C);
        uint32 previous_result = (uint32)mode << 16;
        if (controller != 0)
        {
            uint32 enabled = r_u32(controller + 24);
            previous_result = 1 << mode;
            if ((enabled & previous_result) != 0)
                return previous_result;
        }
        return sub_80017ED8(mode, entity_index, previous_result);
    }
    flags = r_u8(0x80149910);
    if ((flags & 4) == 0)
    {
        flags |= 4;
        w_u8(0x80149910, flags);
        return sub_80017ED8(2, entity_index, flags);
    }
    if (kind == 84)
        return 84;
    return sub_8002D224(entity_index);
}

const SF_SUBWAY_BATCH_263 sf_subway_batch_263 =
{
    sub_801488C8
};
