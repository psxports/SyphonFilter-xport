#include "game_draft.h"
#include "batch.h"

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
static uint32 sub_80146A78(uint32 identity, uint32 pending)
{
    uint32 controller, flags;
    sint32 index = (sint16)identity;
    FUNCTION_MARKER(0x80146A78u, "FULL.MUSEUM2.OVL");
    if (pending)
        return pending;
    if (index == r_s16(0x80116AAEu))
    {
        sf_museum2_batch_55.sub_80146A24(51u);
        controller = r_u32(0x8011699Cu);
        if (controller)
        {
            flags = r_u32(controller + 20u);
            w_u32(controller + 20u, flags | 2u);
        }
        sub_80017970(0, -1, 0);
    }
    if (r_u8(0x80116B24u))
        return identity << 16;
    if (index != r_s16(0x80116B00u))
        return (uint32)index;
    sf_museum2_batch_55.sub_80146A24(50u);
    controller = r_u32(0x8011699Cu);
    if (controller)
    {
        flags = r_u32(controller + 20u);
        w_u32(controller + 20u, flags | 2u);
    }
    return sub_80017970(1, -1, 0);
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
uint32 sub_80146A70(uint32 identity)
{
    FUNCTION_MARKER(0x80146A70u, "FULL.MUSEUM2.OVL");
    return sub_80146A78(identity, r_u8(0x80116B24u));
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
static uint32 sub_80146B58(uint32 pending)
{
    uint32 controller, flags, table, actor, result;
    sint32 index;
    FUNCTION_MARKER(0x80146B58u, "FULL.MUSEUM2.OVL");
    if (pending)
        return pending;
    controller = r_u32(0x8011699Cu);
    if (controller)
    {
        flags = r_u32(controller + 16u) & 2u;
        if (flags)
            return flags;
    }
    index = r_s16(0x80116B00u);
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)index + 52u);
    w_u8(0x80147D2Cu, 1u);
    sub_80059FCC((sint32)actor, 2, 1, 0);
    sub_80056F0C(r_s16(actor + 2u));
    w_u32(0x80116B0Cu, 0u);
    result = (uint8)sub_8006C180();
    if (result)
        result = sub_8006C7CC();
    return sub_80016834(0x80146B50u, 0, 0u, result);
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
uint32 sub_80146B50(void)
{
    FUNCTION_MARKER(0x80146B50u, "FULL.MUSEUM2.OVL");
    return sub_80146B58(r_u8(0x80147D2Cu));
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
static uint32 sub_80146CCC(uint32 blocked)
{
    uint32 controller;
    FUNCTION_MARKER(0x80146CCCu, "FULL.MUSEUM2.OVL");
    if (!blocked)
    {
        controller = r_u32(0x8011699Cu);
        if (controller && (r_u32(controller + 16u) & 2u))
        {
            sub_8006C620(52, 0, 1);
            return 1u;
        }
    }
    sub_80017BB0();
    return 0u;
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
uint32 sub_80146CC4(void)
{
    FUNCTION_MARKER(0x80146CC4u, "FULL.MUSEUM2.OVL");
    return sub_80146CCC(r_u8(0x80116B24u));
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
static uint32 sub_80146FF8(uint32 current, uint32 previous)
{
    uint32 pending, actor, health, model, text, length;
    sint32 hit_points;
    FUNCTION_MARKER(0x80146FF8u, "FULL.MUSEUM2.OVL");
    if (current == previous)
        return sub_80017C24(0u);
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

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
uint32 sub_80146FE8(void)
{
    uint32 current, previous;
    FUNCTION_MARKER(0x80146FE8u, "FULL.MUSEUM2.OVL");
    current = r_u32(0x80116B2Cu);
    previous = r_u32(0x80116B20u);
    return sub_80146FF8(current, previous);
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
static uint32 sub_801470B0(sint32 linked_index, sint32 current_index)
{
    uint32 table, actor, state, result;
    uint8 flags;
    FUNCTION_MARKER(0x801470B0u, "FULL.MUSEUM2.OVL");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)linked_index + 52u);
    sub_80056994(current_index);
    state = r_u32(actor + 28u);
    w_u8(state + 71u, 9u);
    flags = r_u8(actor + 35u);
    w_u8(actor + 35u, flags & 0xFEu);
    result = sub_80066F50(0x80146C30u);
    result = sub_80016834(0x80146B50u, 0, 0u, result);
    w_u32(0x80116B0Cu, 0u);
    return result;
}

/* original source: FULL.MUSEUM2.OVL, complete MIPS and pseudocode */
uint32 sub_801470A0(void)
{
    sint32 linked_index, current_index;
    FUNCTION_MARKER(0x801470A0u, "FULL.MUSEUM2.OVL");
    linked_index = r_s16(0x80116AAEu);
    current_index = r_s16(0x80116B00u);
    return sub_801470B0(linked_index, current_index);
}

const SF_MUSEUM2_BATCH_251 sf_museum2_batch_251 =
{
    sub_80146A78, sub_80146B58, sub_80146CCC, sub_80146FF8, sub_801470B0
};
