#include "game_draft.h"
#include "batch.h"

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
static uint32 sub_80147144(sint32 identity)
{
    sint32 index, link;
    uint32 table, actor, state, flags, record;
    FUNCTION_MARKER(0x80147144u, "FULL.MUSEUM2.OVL");
    sub_80061328(identity);
    if ((uint8)sub_8006C180())
        sub_8006C7CC();
    sub_8006C620(53, 0, 1);
    index = r_s16(0x80116B00u);
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)index + 52u);
    state = r_u32(actor + 28u);
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags | 0x80000u);
    sub_80028F3C(index, 97);
    sub_80017C24(1u);
    actor = r_u32(0x80116B9Cu);
    record = r_u32(actor + 20u);
    link = r_s16(record);
    if (link < 0)
        return (uint32)link;
    return sub_8003320C(actor, 0);
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
uint32 sub_8014713C(void)
{
    FUNCTION_MARKER(0x8014713Cu, "FULL.MUSEUM2.OVL");
    return sub_80147144(r_s16(0x80116B00u));
}

const SF_MUSEUM2_BATCH_252 sf_museum2_batch_252 =
{
    sub_80147144
};
