#include "game_draft.h"
#include "batch.h"

static sint32 sub_80147D90(void)
{
    FUNCTION_MARKER(0x80147D90, "FULL.SUBWAY.OVL");
    /* the 7d9c block is reached by 7d88 and lives in that native body */
    return 0;
}

static uint32 sub_801485B8(sint16 entity_index)
{
    sint32 mode;
    FUNCTION_MARKER(0x801485B8, "FULL.SUBWAY.OVL");
    mode = sub_80147D88((uint32)(sint32)entity_index);
    if (mode != 1)
        sub_8006C620(110, 0, 1);
    return sub_80017C24(mode);
}

static uint32 sub_80148AC0(void)
{
    uint32 pad, count, source;
    FUNCTION_MARKER(0x80148AC0, "FULL.SUBWAY.OVL");
    sub_800D84E8(&pad, 0);
    if (r_u16(pad + 4) == 2048)
        return 2048;
    count = r_u32(0x801499B0) + 1u;
    w_u32(0x801499B0, count);
    if ((sint32)count >= 33)
        return count * 4u;
    source = r_u32(0x80149858u + count * 4u);
    sub_800EC894(0x80149914, source);
    sub_80016568(0x80149914);
    w_u32(0x80115C80, 0x80148AC0);
    return 0x80148AC0;
}

const SF_SUBWAY_BATCH_261 sf_subway_batch_261 =
{
    sub_80147D88,
    sub_80147D90,
    sub_801485B8,
    sub_80148AC0
};
