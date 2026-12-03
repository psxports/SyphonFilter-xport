#include "game_draft.h"
#include "batch.h"

void sub_8006ACEC(uint32 state)
{
    uint32 remaining, radius, damage, random, step, difference, owner, player, flags;
    sint16 identity;
    FUNCTION_MARKER(0x8006ACEC, "SCUS_942.40");
    remaining = r_u32(state + 20);
    if (remaining)
    {
        radius = 384 - ((3 * (200 - remaining)) >> 1);
        identity = r_s16(state + 16);
        damage = (r_u32(0x8010C618) >> 6) & 0x3FF;
        sub_8006A4B8(identity, state, damage, (sint32)radius, (sint32)radius, 18, 1);
        random = randPSX();
        remaining = r_u32(state + 20);
        step = (sint32)random % 3 + 2;
        difference = remaining - step;
        if (remaining < step)
        {
            step = remaining;
            w_u32(state + 20, 0);
        }
        else
            w_u32(state + 20, difference);
        sub_80016834(0x8006ACEC, step, state, difference);
    }
    else if (r_u8(state + 24))
    {
        owner = r_u32(state + 16);
        player = r_u32(0x80116AB0);
        flags = r_u8(0x8011691C);
        flags &= owner == player ? 0xFE : 0xFD;
        w_u8(0x8011691C, flags);
    }
}
