#include "batch.h"

/* full SUBWAY2 original and audit: subway2-transition-position-audit.json */
static uint32 sub_80146930(void)
{
    FUNCTION_MARKER(0x80146930, "FULL.SUBWAY2.OVL");
    sint16 first_index = r_s16(0x801478B8);
    uint32 table = r_u32(0x80115CCC);
    sint16 second_index = r_s16(0x801478BC);
    uint32 first = r_u32(table + 76 * (uint32)(sint32)first_index + 52);
    uint32 second = r_u32(table + 76 * (uint32)(sint32)second_index + 52);
    uint32 state = r_u32(first + 24);
    uint32 flags, position[3], owner;
    w_u16(state + 6, 0xFFFF);
    w_u16(state + 8, 0xFFFF);
    flags = r_u8(first + 35);
    w_u8(first + 35, flags | 2);
    first_index = r_s16(0x801478B8);
    state = r_u32(second + 24);
    w_u16(state + 6, 1);
    w_u16(state + 8, 1);
    sub_8002A9A8(first_index, position, 6144, 5, 10);
    sf_explosion_native(first_index, position, 0);
    owner = r_u32(0x801478B4);
    sub_80066934(r_s16(owner + 2));
    sub_8006C620(115, 0, 1);
    sub_8004024C();
    w_u8(0x801478C0, 0);
    w_u8(0x801478C4, 1);
    return 1;
}

const SF_SUBWAY2_BATCH_265 sf_subway2_batch_265 =
{
    sub_80146930
};
