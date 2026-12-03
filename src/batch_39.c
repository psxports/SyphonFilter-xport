#include "game_draft.h"

static uint32 sub_801470F4(sint16 object_index)
{
    uint32 row, definition;
    FUNCTION_MARKER(0x801470F4, "FULL.LEVSPEC.OVL");
    if (object_index == 666)
        return 666;
    row = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    definition = r_u32(row);
    if (r_s16(r_u32(0x80116B98) + 20 * definition) == 34)
        return sub_8002A2A0(0x80146B58, 45, object_index, object_index);
    return 34;
}

static uint32 sub_8014717C(sint16 object_index)
{
    uint32 resource, table, parent, object;
    FUNCTION_MARKER(0x8014717C, "FULL.LEVSPEC.OVL");
    resource = sub_80082044(0x80146B60);
    sub_8002CFAC(object_index, resource);
    table = r_u32(0x80115CCC);
    parent = r_u32(table + 76 * (uint32)object_index + 48);
    if (parent != 0xFFFFFFFF)
    {
        object = r_u32(table + 76 * parent + 52);
        w_u16(r_u32(object + 24) + 8, 0xFFFF);
        sub_8002A404(object);
        w_u8(object + 35, r_u8(object + 35) | 2);
    }
    return sub_800201F0();
}

static uint32 sub_80147234(void)
{
    uint32 target, state, row, object, definition, completed, total, offset = 0;
    sint32 count, index, type, remaining;
    FUNCTION_MARKER(0x80147234, "FULL.LEVSPEC.OVL");
    target = r_u32(0x8014760C);
    w_u32(0x801476B0, 0);
    w_u32(0x801476B4, 0);
    w_u32(0x801476B8, 0);
    w_u32(0x801476BC, 0);
    w_u32(target, 0x80147630);
    target = r_u32(0x8014760C);
    w_u32(target + 4, 0x80147670);
    target = r_u32(0x8014760C);
    w_u32(target + 8, 0x80130130);
    sub_80092308(0x80147608, 0);
    state = r_u32(0x8011699C);
    if (!r_u32(state + 24))
    {
        sub_80017ED8(0, -1, 0);
        sub_80017ED8(1, -1, 0);
        sub_80017ED8(2, -1, 0);
        sub_80017ED8(3, -1, 0);
        state = r_u32(0x8011699C);
        if (state)
        {
            count = r_s32(state + 8);
            for (index = 0; index < count; ++index)
                w_u32(state + 36, r_u32(state + 36) | (1u << (index & 31)));
        }
    }
    sub_800686F4(0x80146C10);
    sub_8001745C(0x80146E00);
    sub_80090614(0x80146E60);
    sub_80091220(0x80146F88);
    sub_8008BE80(0x80146FD4);
    sub_8008BE90(0x80147008);
    sub_8008D624(0x8014703C);
    if (r_s16(0x80130C88) == 12)
    {
        sub_8002D2D8(0x801470F4);
        sub_8002A3F4(0x8014717C);
    }
    index = 0;
    count = r_s32(0x80116A5C);
    while (index < count)
    {
        row = r_u32(0x80115CCC) + offset;
        object = r_u32(row + 52);
        if (index == 666)
            type = 666;
        else
        {
            definition = r_u32(row);
            type = r_s16(r_u32(0x80116B98) + 20 * definition);
        }
        if (type == 101)
        {
            target = r_u32(object + 24);
            total = r_u32(0x801476B0);
            remaining = r_s16(target + 8);
            w_u32(0x801476B0, total + 1);
            if (remaining <= 0)
            {
                completed = r_u32(0x801476B4);
                w_u32(0x801476B4, completed + 1);
            }
        }
        else if (type == 92)
        {
            total = r_u32(0x801476B8);
            w_u32(0x801476B8, total + 1);
            sub_80028F3C(index, 88);
            if (r_u8(object) & 0x20)
            {
                completed = r_u32(0x801476BC);
                w_u32(0x801476BC, completed + 1);
            }
        }
        count = r_s32(0x80116A5C);
        ++index;
        offset += 76;
    }
    if (!(r_u32(0x80115FBC) & 0x02000000))
        sub_8004532C(25, 1);
    sf_levspec_batch_1.sub_80146B68();
    sf_levspec_batch_1.sub_80146BBC();
    w_u16(0x80116A20, 11);
    return 11;
}

const SF_LEVSPEC_BATCH_39 sf_levspec_batch_39 =
{
    sub_801470F4,
    sub_8014717C,
    sub_80147234
};
