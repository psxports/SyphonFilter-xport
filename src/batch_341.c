#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

uint32 sub_8008F964(uint32 actor, sint32 type)
{
    FUNCTION_MARKER(0x8008F964, "SCUS_942.40");
    uint32 flags, value, deadline, frame, player, body, result;
    sint32 identity, first, last;
    uint8 changed, finish = 1;
    flags = r_u8(actor);
    if (!(flags & 8))
    {
        if (!(flags & 4) || type != 13)
            return 13;
        value = r_u8(actor + 1);
        value = (value & 0x80) | (((value & 0x7F) - 1) & 0x7F);
        w_u8(actor + 1, value);
        identity = r_s16(actor + 2);
        return sub_80015364((value & 0x7F) ? 10 : 35, 4, identity, identity, 0, 0, 0, 0);
    }
    first = -1;
    last = -1;
    if (type == 64)
    {
        first = 0;
        flags = r_u8(actor);
        last = flags & 0x80 ? (r_u8(actor + 1) & 0x7F) - 1 : 1;
    }
    result = sub_80022D10(actor, 0x8010B760, 1, 1, first, last, &changed);
    if ((uint8)result != 1)
    {
        sub_800DDC34(1, 0, 0x80012D48, 2361);
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8008F964: motion failed without producing changed\n"));
        abort();
    }
    if (!changed)
    {
        identity = r_s16(actor + 2);
        sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
        deadline = r_u32(actor + 4);
        frame = r_u32(0x80116A88);
        if (deadline < frame)
        {
            value = r_u8(actor) & 2;
            if (!value)
                return value;
            identity = r_s16(actor + 2);
            player = r_u32(0x80116AB0);
            sub_80015364(38, 5, identity, (sint32)player, 0, 0, 0, 0);
            value = r_u8(actor) & 0xFD;
            w_u8(actor, value);
            return value;
        }
        flags = r_u8(actor);
        if (flags & 2)
            return flags & 1;
        if (!(flags & 1))
            return 0;
        identity = r_s16(actor + 2);
        player = r_u32(0x80116AB0);
        sub_80015364(37, 5, identity, (sint32)player, 0, 0, 0, 0);
        value = r_u8(actor) | 2;
        w_u8(actor, value);
        return value;
    }
    identity = r_s16(actor + 2);
    player = r_u32(0x80116AB0);
    sub_80015364(38, 5, identity, (sint32)player, 0, 0, 0, 0);
    flags = (r_u8(actor) & 0xF5) | 1;
    w_u8(actor, flags);
    if ((flags & 0x80) && type == 64)
    {
        body = r_u32(actor + 12);
        w_u8(actor, flags & 0x7F);
        w_u32(body + 356, 0);
    }
    else if (type == 13)
    {
        value = r_u8(actor) ^ 4;
        w_u8(actor, value);
        if (value & 4)
        {
            identity = r_s16(actor + 2);
            value = (r_u8(actor + 1) & 0x80) | 60;
            w_u8(actor + 1, value);
            sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
        }
        else
        {
            deadline = r_u32(actor + 4);
            frame = r_u32(0x80116A88);
            if (deadline >= frame)
            {
                player = r_u32(0x80116B9C);
                if (r_s16(r_u32(player + 24) + 8) > 0)
                {
                    finish = 0;
                    sub_80017698(0);
                }
            }
        }
        frame = r_u32(0x80116A88);
        w_u32(actor + 4, frame);
    }
    else if (r_s16(0x80130C88) == 8)
    {
        deadline = r_u32(actor + 4);
        frame = r_u32(0x80116A88);
        if (deadline >= frame)
        {
            player = r_u32(0x80116B9C);
            if (r_s16(r_u32(player + 24) + 8) > 0)
            {
                finish = 0;
                sub_80017698(0);
            }
        }
    }
    if (!finish)
        return 0;
    sub_8006BE10(0, 21);
    return sub_8006BC98(0, 18, (sint32)actor, 0);
}
