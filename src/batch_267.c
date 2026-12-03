#include "batch.h"

/* full SUBWAY3 originals and audit: subway3-update-initializer-audit.json */
static uint32 sub_801480AC(void)
{
    FUNCTION_MARKER(0x801480AC, "FULL.SUBWAY3.OVL");
    return sf_subway3_pending.sub_801480B4(r_u32(0x80148B7C));
}

static uint32 sub_80148774(uint32 phase)
{
    FUNCTION_MARKER(0x80148774, "FULL.SUBWAY3.OVL");
    uint32 flags, previous_result, controller, index = 0;
    uint32 table, row, actor, kind, value, state;
    w_u32(0x80148B7C, 0);
    flags = r_u8(0x80148B80);
    w_u8(0x80148B80, (flags | 2) & 0xF2);
    sf_subway3_batch_70.sub_80146948(12800, 6400, 120, 13, 7);
    flags = r_u8(0x80148CD0);
    w_u8(0x80148CD0, (flags | 16) & 0xDF);
    sub_8006BE10(0, 24);
    w_u32(0x80148B6C, 0xFFFF29AF);
    w_u32(0x80148B70, 0);
    w_u32(0x80148B74, 31884);
    sub_800C720C(0x80148B6C, 0x80148B6C);
    previous_result = sub_80092308(0x80148A78, 0);
    sub_80017ED8(0, -1, previous_result);
    controller = r_u32(0x8011699C);
    if (controller != 0)
    {
        value = r_u32(controller + 36);
        w_u32(controller + 36, value | 1);
    }
    if (phase == 3)
        sf_subway3_batch_70.sub_80148724();
    else
        w_u32(0x80115C80, 0x80148724);
    sub_800686F4(0x80148618);
    sub_8001746C(0x80148750);
    sub_80046A54(0x801486A8);
    while ((sint32)index < r_s32(0x80116A5C))
    {
        table = r_u32(0x80115CCC);
        row = table + 76 * index;
        actor = r_u32(row + 52);
        kind = 666;
        if (index != 666)
        {
            value = r_u32(row);
            kind = r_u16(r_u32(0x80116B98) + 20 * value);
        }
        if (actor != 0 && r_u8(actor + 34) == 7)
        {
            sint16 identity = r_s16(actor + 2);
            row = r_u32(0x80115CCC) + 76 * (uint32)(sint32)identity;
            if (r_u32(row + 48) == 0xFFFFFFFF)
                sf_subway3_batch_70.sub_801469F8(actor);
            else
                sub_8014E748(actor, 430, 32, 32);
        }
        else if ((sint16)kind == 2)
            w_u32(0x80148B7C, actor);
        index += 1;
    }
    sf_subway3_batch_76.sub_80147A5C(0, 1);
    actor = r_u32(0x80148B7C);
    if (actor != 0)
    {
        uint16 identity = r_u16(actor + 2);
        value = r_u32(0x8011633C);
        w_u32(0x80116934, value);
        state = r_u32(actor + 28);
        w_u16(0x80116AAE, identity);
        w_u8(state + 71, 9);
        sub_80059FCC(r_u32(0x80148B7C), 2, 1, 0);
        actor = r_u32(0x80148B7C);
        flags = r_u8(actor + 35);
        w_u8(actor + 35, flags | 1);
    }
    w_u16(0x80116A20, 11);
    return 11;
}

const SF_SUBWAY3_BATCH_267 sf_subway3_batch_267 =
{
    sub_801480AC, sub_80148774
};
