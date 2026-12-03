#include "game_draft.h"

uint32 sub_8004B87C(sint16 identity)
{
    FUNCTION_MARKER(0x8004B87Cu, "SCUS_942.40");
    uint32 table = r_u32(0x80115CCCu);
    uint32 row = table + 76u * (uint32)(sint32)identity;
    uint32 actor = r_u32(row + 52u);
    uint32 body, motion, flags, result, event = 0u;
    uint32 height, floor, x, y, z, fourth;
    sint32 actor_identity;
    if (!actor)
        return row;
    body = r_u32(actor + 12u);
    if (!body)
        return row;
    motion = r_u32(body + 408u);
    if (!motion)
        return 0u;
    flags = r_u32(body + 404u);
    if (flags & 0x40000u)
        goto clear_flag;
    sub_8008B164((sint32)actor, 5, 0);
    sub_8008B164((sint32)actor, 6, 0);
    sub_8008B164((sint32)actor, 7, 0);
    body = r_u32(actor + 12u);
    flags = r_u32(body + 404u);
    if ((flags & 0x3000u) == 0x3000u)
        event = 25u;
    else if ((flags & 0xC000u) == 0xC000u)
        event = 26u;
    else if ((flags & 0x30000u) == 0x30000u)
        event = 24u;
    else if (flags & 0x20u)
        event = 25u;
    else if (flags & 0x40u)
        event = 26u;
    else if (flags & 0x80u)
        event = 24u;
    if (event == 25u)
        sub_8008B164((sint32)actor, 5, 1);
    else if (event == 26u)
        sub_8008B164((sint32)actor, 6, 1);
    else if (event == 24u)
    {
        sub_8008B164((sint32)actor, 7, 1);
        body = r_u32(actor + 12u);
        floor = r_u32(body + 300u);
        height = r_u32(body + 272u);
        x = r_u32(body);
        y = r_u32(body + 4u);
        z = r_u32(body + 8u);
        fourth = r_u32(body + 12u);
        if ((sint32)(height - 41u) < (sint32)floor)
            y = floor;
        else
            y = height - 9u;
        body = r_u32(actor + 12u);
        motion = r_u32(body + 408u);
        w_u32(motion + 180u, x);
        w_u32(motion + 184u, y);
        w_u32(motion + 188u, z);
        w_u32(motion + 192u, fourth);
    }
    if (event)
    {
        actor_identity = r_s16(actor + 2u);
        sub_80028F3C(actor_identity, (sint32)event);
    }
clear_flag:
    body = r_u32(actor + 12u);
    result = r_u32(body + 404u) & 0xFFFBFFFFu;
    w_u32(body + 404u, result);
    return result;
}
