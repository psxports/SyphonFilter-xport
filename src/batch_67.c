#include "game_draft.h"

static uint32 sub_801487C4(sint16 object_index)
{
    uint32 objects, object, group, match;
    FUNCTION_MARKER(0x801487C4, "FULL.SUBWAY.OVL");
    objects = r_u32(0x80115CCC);
    object = objects + 76 * (uint32)(sint32)object_index;
    if (r_u32(object + 48) != 0xFFFFFFFF)
        return 1;
    group = r_u32(object + 40);
    if ((sint32)group >= 100)
        group -= 100;
    r_s16(0x80130C88);
    match = sub_8006C9A0(97, group) & 0xFF;
    if (match)
    {
        uint32 subject = r_u32(0x8014990C);
        sub_80016834(0x801486DC, 5, subject, match);
        return 1;
    }
    r_s16(0x80130C88);
    match = sub_8006C9A0(111, group) & 0xFF;
    if (match)
    {
        uint32 state = r_u32(0x8011699C);
        if (state)
        {
            uint32 flags = r_u32(state + 28);
            w_u32(state + 28, flags | 0x10);
        }
    }
    return 1;
}

static uint32 sub_80148B5C(void)
{
    FUNCTION_MARKER(0x80148B5C, "FULL.SUBWAY.OVL");
    sub_8003B030();
    sub_800CA750();
    sub_80016094();
    sub_80016568(0x80149914);
    w_u32(0x80115C80, 0x80148AC0);
    return 0x80148AC0;
}

static uint32 sub_80148C98(sint16 event)
{
    FUNCTION_MARKER(0x80148C98, "FULL.SUBWAY.OVL");
    return event == 84 ? r_u32(0x801162FC) : 0;
}

const SF_SUBWAY_BATCH_67 sf_subway_batch_67 =
{
    sub_801487C4, sub_80148B5C, sub_80148C98
};
