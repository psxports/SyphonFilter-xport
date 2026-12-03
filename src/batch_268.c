#include "batch.h"

/* full WHOUSE originals and audit: whouse-final-transition-audit.json */
static uint32 sub_80147718(sint16 identity, sint16 resource)
{
    FUNCTION_MARKER(0x80147718, "FULL.WHOUSE.OVL");
    uint32 table, actor, flags, properties, controller;
    sub_8002CFAC(identity, resource);
    sub_800201F0();
    sub_80028F3C(r_s16(0x80116AAE), 86);
    identity = r_s16(0x80116AAE);
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)(sint32)identity + 52);
    flags = r_u8(actor);
    properties = r_u8(actor + 35);
    w_u8(actor, flags | 32);
    w_u8(actor + 35, properties | 8);
    controller = r_u32(0x8011699C);
    if (controller != 0)
    {
        flags = r_u32(controller + 36);
        w_u32(controller + 36, flags & ~1);
    }
    return sub_80017C24(0);
}

static uint32 sub_80147708(void)
{
    FUNCTION_MARKER(0x80147708, "FULL.WHOUSE.OVL");
    sint16 identity = r_s16(0x80148608);
    sint16 resource = r_s16(0x80116946);
    return sub_80147718(identity, resource);
}

static uint32 sub_80147C20(uint32 controller)
{
    FUNCTION_MARKER(0x80147C20, "FULL.WHOUSE.OVL");
    if (controller != 0 && (r_u32(controller + 16) & 4) != 0)
    {
        sub_8006C620(132, 0, 1);
        return 1;
    }
    sub_80017BB0();
    return 0;
}

static uint32 sub_80147C18(void)
{
    FUNCTION_MARKER(0x80147C18, "FULL.WHOUSE.OVL");
    return sub_80147C20(r_u32(0x8011699C));
}

const SF_WHOUSE_BATCH_268 sf_whouse_batch_268 =
{
    sub_80147708, sub_80147718, sub_80147C18, sub_80147C20
};
