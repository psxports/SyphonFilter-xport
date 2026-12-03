#include "game_draft.h"
#include "batch.h"

uint32 sub_8006A080(sint16 identity, sint16 source_identity)
{
    uint32 table, actor, offset;
    sint16 linked;
    sint32 damage;
    FUNCTION_MARKER(0x8006A080, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    offset = 76 * (uint32)(sint32)identity;
    linked = (sint16)r_u32(table + offset + 48);
    actor = r_u32(table + offset + 52);
    while (linked != -1)
    {
        offset = 76 * (uint32)(sint32)linked;
        if (r_u32(table + offset + 52))
        {
            damage = r_s16(r_u32(actor + 24) + 12);
            sub_80069CB0(-1, source_identity, linked, damage, 15);
        }
        table = r_u32(0x80115CCC);
        linked = (sint16)r_u32(table + offset + 48);
    }
    return 0xFFFF0000;
}

uint32 sub_8006A330(uint32 actor, uint32 target, uint32 event)
{
    uint32 health, first, second;
    FUNCTION_MARKER(0x8006A330, "SCUS_942.40");
    health = r_u32(actor + 24);
    w_u16(health + 14, event);
    health = r_u32(actor + 24);
    w_u16(health + 4, 0xFFFF);
    health = r_u32(actor + 24);
    w_u16(health + 10, r_u16(target + 2));
    health = r_u32(actor + 24);
    first = r_u16(health + 6);
    second = r_u16(health + 8);
    w_u16(health + 12, first + second);
    return sub_80069224(r_s16(actor + 2));
}

uint32 sub_8006A398(sint32 context_index, sint16 mode)
{
    sint32 count, index = 0;
    uint32 context_offset, offset = 0, table, actor, actor_class, target;
    FUNCTION_MARKER(0x8006A398, "SCUS_942.40");
    count = r_s32(0x80116A5C);
    context_offset = 76 * (uint32)context_index;
    while (index < count)
    {
        table = r_u32(0x80115CCC);
        actor = r_u32(table + offset + 52);
        if (actor)
        {
            actor_class = r_u8(actor + 34);
            if (actor_class - 1 < 2)
            {
                if (actor_class == 2 && r_s8(r_u32(actor + 28) + 77) == -1)
                    sub_8006A2B8((sint16)context_index, index);
                else
                {
                    table = r_u32(0x80115CCC);
                    target = r_u32(table + context_offset + 52);
                    sub_8006A330(actor, target, (uint32)(sint32)mode);
                }
            }
        }
        count = r_s32(0x80116A5C);
        ++index;
        offset += 76;
    }
    w_u8(0x80116B1C, 1);
    return 1;
}
