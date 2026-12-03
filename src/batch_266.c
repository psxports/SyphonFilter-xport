#define SF_SUBWAY3_LOCAL_801486A8
#include "batch.h"

/* full SUBWAY3 originals and audit: subway3-controller-entry-audit.json */
static uint32 sub_80148620(sint16 identity, uint32 pending)
{
    FUNCTION_MARKER(0x80148620, "FULL.SUBWAY3.OVL");
    uint32 controller, flags;
    if (pending != 0)
        return pending;
    if (r_s16(0x80116AAE) != identity)
        return identity;
    controller = r_u32(0x8011699C);
    if (controller != 0)
    {
        if ((r_u32(controller + 24) & 1) == 0)
            sub_80017ED8(0, -1, 0);
        controller = r_u32(0x8011699C);
        flags = r_u32(controller + 16);
        w_u32(controller + 16, flags | 1);
    }
    return sub_80017698(0);
}

static uint32 sub_80148618(sint16 identity)
{
    FUNCTION_MARKER(0x80148618, "FULL.SUBWAY3.OVL");
    return sub_80148620(identity, r_u8(0x80116B24));
}

static uint32 sub_801486B0(sint16 context, uint32 pending)
{
    FUNCTION_MARKER(0x801486B0, "FULL.SUBWAY3.OVL");
    if (pending != 0)
        return pending;
    if (context == 19 || context == 16)
        return sub_80017970(0, -2, 0);
    return 16;
}

static uint32 sub_801486A8(sint16 context)
{
    FUNCTION_MARKER(0x801486A8, "FULL.SUBWAY3.OVL");
    return sub_801486B0(context, r_u8(0x80116B24));
}

const SF_SUBWAY3_BATCH_266 sf_subway3_batch_266 =
{
    sub_80148618, sub_80148620, sub_801486A8, sub_801486B0
};
