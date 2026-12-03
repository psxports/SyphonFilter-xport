#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147200(sint16 object_index)
{
    uint32 objects, first_link, current_link, first_state, second_state;
    uint32 result, object, descriptor, text, length;
    sint16 current_index;
    sint32 health;
    FUNCTION_MARKER(0x80147200, "FULL.MUSEUM.OVL");
    objects = r_u32(0x80115CCC);
    current_index = r_s16(0x80116B00);
    first_link = r_u32(objects + 76 * (uint32)(sint32)object_index + 48);
    current_link = r_u32(objects + 76 * (uint32)(sint32)current_index + 48);
    if (first_link == current_link)
    {
        sub_8006C9D4(-1, 46);
        sub_8008BBCC();
        w_u8(0x80147D34, 1);
        sub_80017ED8(1, -1, 1);
    }
    first_state = r_u32(0x80116B2C);
    second_state = r_u32(0x80116B20);
    if (first_state == second_state)
        return sub_80017C24(1);
    result = r_u8(0x80116B24);
    if (result != 0)
        return result;
    object = r_u32(0x80116B9C);
    descriptor = r_u32(object + 24);
    health = r_s16(descriptor + 8);
    if (health <= 0)
        return health;
    descriptor = r_u32(object + 16);
    if (r_u8(descriptor + 8) == 6)
        return 6;
    text = r_u32(0x801162E0);
    length = sub_800EC8A4(text);
    text = r_u32(0x801162E0);
    sub_80017530(text, 2 * length + 24);
    return sub_80092808();
}

const SF_MUSEUM_BATCH_53 sf_museum_batch_53 = {sub_80147200};
