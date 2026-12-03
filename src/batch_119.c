#include "game_draft.h"
#include "batch.h"

uint32 sub_80066934(sint32 identity)
{
    uint32 table, actor, result, root;
    FUNCTION_MARKER(0x80066934, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)identity + 52);
    w_u8(actor + 35, r_u8(actor + 35) & 0xFD);
    root = r_u32(0x80115D84);
    (void)r_u32(root);
    sub_8008187C(actor);
    result = r_u8(actor + 35) | 1;
    w_u8(actor + 35, result);
    return result;
}

uint32 sub_800669F4(sint32 identity, sint32 target_identity)
{
    uint32 table, actor;
    sint32 health;
    FUNCTION_MARKER(0x800669F4, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)identity + 52);
    sub_800669B4(identity);
    health = r_s16(r_u32(actor + 24) + 8);
    if (health > 0)
        return sub_8006A2B8((sint16)identity, target_identity);
    return (uint32)health;
}
