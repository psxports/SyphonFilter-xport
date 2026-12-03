#include "batch.h"

/* original source: FULL.LEVSPEC.OVL, complete MIPS and pseudocode */
uint32 sub_8014704C(uint32 current, uint32 previous)
{
    uint32 pending, actor, health, model, text, length;
    sint32 hit_points;
    FUNCTION_MARKER(0x8014704Cu, "FULL.LEVSPEC.OVL");
    if (current == previous)
        return sub_80017C24(2u);
    pending = r_u8(0x80116B24u);
    if (pending)
        return pending;
    actor = r_u32(0x80116B9Cu);
    health = r_u32(actor + 24u);
    hit_points = r_s16(health + 8u);
    if (hit_points <= 0)
        return (uint32)hit_points;
    model = r_u32(actor + 16u);
    if (r_u8(model + 8u) == 6u)
        return 6u;
    text = r_u32(0x801162E0u);
    length = sub_800EC8A4(text);
    text = r_u32(0x801162E0u);
    sub_80017530(text, 2u * length + 24u);
    return sub_80092808();
}

/* original source: FULL.LEVSPEC.OVL, complete MIPS and pseudocode */
uint32 sub_8014703C(void)
{
    uint32 current, previous;
    FUNCTION_MARKER(0x8014703Cu, "FULL.LEVSPEC.OVL");
    current = r_u32(0x80116B2Cu);
    previous = r_u32(0x80116B20u);
    return sub_8014704C(current, previous);
}
