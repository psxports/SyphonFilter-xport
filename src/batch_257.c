#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146C60(sint16 context, uint32 pending)
{
    FUNCTION_MARKER(0x80146C60, "FULL.PARK2.OVL");
    if (pending != 0)
        return pending;
    if (context == 19 || context == 16)
        return sub_80091B9C(0, 107, 0);
    return 16;
}

static uint32 sub_80146C58(sint16 context)
{
    FUNCTION_MARKER(0x80146C58, "FULL.PARK2.OVL");
    return sub_80146C60(context, r_u8(0x80116B24));
}

static uint32 sub_80146F20(uint32 player)
{
    uint32 model, actor, state, timer;
    sint32 health;
    FUNCTION_MARKER(0x80146F20, "FULL.PARK2.OVL");
    model = r_u32(player + 24);
    actor = r_u32(0x8014A3FC);
    health = r_s16(model + 8);
    state = r_u32(actor + 28);
    if (health > 0 && (r_u32(state + 32) & 0x100) != 0)
    {
        timer = r_u8(state + 65);
        if (timer != 0)
            return 1;
        model = r_u32(actor + 20);
        if (r_s16(model + 88) >= 101)
        {
            timer = randPSX() & 31;
            w_u8(state + 65, timer);
            sub_8006BC98(0, 17, r_u32(0x8014A3FC), 0);
            sub_8006BC98(0, 18, r_u32(0x8014A3FC), 0);
        }
    }
    else
    {
        timer = r_u8(state + 65);
        if (timer != 0)
            w_u8(state + 65, timer - 1);
    }
    return r_u8(state + 65) != 0;
}

static uint32 sub_80146F18(void)
{
    FUNCTION_MARKER(0x80146F18, "FULL.PARK2.OVL");
    return sub_80146F20(r_u32(0x80116B9C));
}

const SF_PARK2_BATCH_257 sf_park2_batch_257 =
{
    sub_80146C58,
    sub_80146C60,
    sub_80146F18,
    sub_80146F20
};
