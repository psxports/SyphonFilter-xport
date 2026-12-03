#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

uint32 sub_8008E764(uint32 actor, sint32 type)
{
    FUNCTION_MARKER(0x8008E764, "SCUS_942.40");
    uint32 body, model, flags, value, result, state, index;
    uint32 motion[4], pose[4], constant_x, constant_y, constant_z;
    sint32 identity;
    uint8 changed, stopped;
    if (type == 62)
    {
        body = r_u32(actor + 12);
        for (index = 0; index < 4; ++index)
            motion[index] = r_u32(body + 128 + 4 * index);
        state = r_u8(actor + 1) & 7;
        if (state == 2)
        {
            motion[1] = 0;
            motion[2] = 0;
            if ((sint32)motion[0] > 0)
                motion[0] = 699050;
            else
            {
                motion[0] = -279620;
                w_u32(r_u32(actor + 12) + 316, 2662);
                body = r_u32(actor + 12);
                constant_x = r_u32(0x8010DEBC);
                constant_y = r_u32(0x8010DEC0);
                constant_z = r_u32(0x8010DEC4);
                w_u32(body + 224, constant_x);
                w_u32(body + 228, constant_y);
                w_u32(body + 232, constant_z);
                value = r_u32(0x8010DEC8);
                w_u32(body + 236, value);
                value = (r_u8(actor + 1) & 0xF8) | 3;
                w_u8(actor + 1, value);
            }
            body = r_u32(actor + 12);
            w_u32(body + 240, r_u32(body + 240) + motion[0]);
            body = r_u32(actor + 12);
            w_u32(body + 244, r_u32(body + 244) + motion[1]);
            body = r_u32(actor + 12);
            w_u32(body + 248, r_u32(body + 248) + motion[2]);
        }
        else if (state == 3)
        {
            if ((sint32)motion[0] >= 228)
            {
                body = r_u32(actor + 12);
                for (index = 0; index < 4; ++index)
                    pose[index] = r_u32(body + 160 + 4 * index);
                pose[0] = 0 - pose[0];
                body = r_u32(actor + 12);
                for (index = 0; index < 4; ++index)
                    w_u32(body + 224 + 4 * index, pose[index]);
                value = (r_u8(actor + 1) & 0xF8) | 4;
                w_u8(actor + 1, value);
            }
        }
        else
        {
            if ((sint32)motion[0] <= 0)
            {
                body = r_u32(actor + 12);
                for (index = 0; index < 4; ++index)
                    pose[index] = r_u32(body + 160 + 4 * index);
                pose[0] = 0 - pose[0];
                body = r_u32(actor + 12);
                for (index = 0; index < 4; ++index)
                    w_u32(body + 224 + 4 * index, pose[index]);
                w_u32(r_u32(actor + 12) + 316, 4096);
            }
            body = r_u32(actor + 12);
            for (index = 0; index < 4; ++index)
                pose[index] = r_u32(body + 160 + 4 * index);
            if ((sint32)pose[0] > 0 && (sint32)motion[0] > 0)
            {
                value = r_u8(actor) ^ 1;
                w_u8(actor, value);
                sub_80048A70(actor);
                sub_8008E5D4(actor);
                return 1;
            }
        }
        goto retry;
    }
    if (type == 7 || type == 59)
    {
        body = r_u32(actor + 12);
        if (!body)
            return 0;
        value = r_u8(actor + 1);
        if (value & 0x7F)
        {
            value = (value & 0x80) | (((value & 0x7F) - 1) & 0x7F);
            w_u8(actor + 1, value);
            if (!(value & 0x7F))
                sub_8008E3F0(actor);
            changed = 0;
        }
        else
        {
            result = sub_80022D10(actor, 0, 1, 1, -1, -1, &changed);
            if ((uint8)result != 1)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8008E764: countdown motion did not produce changed\n"));
                abort();
            }
            if (!changed)
                goto retry;
            if (!(r_u8(actor + 1) & 0x80))
            {
                value = r_u8(actor) | 0x80;
                w_u8(actor, value);
            }
            flags = r_u8(actor) ^ 5;
            w_u8(actor, flags);
            if (flags & 1)
            {
                changed = 0;
                value = (r_u8(actor + 1) & 0x80) | 72;
                w_u8(actor + 1, value);
            }
            else
            {
                value = r_u8(actor + 1) & 0x80;
                w_u8(actor, flags & 0xF7);
                if (!value)
                {
                    value = r_u8(actor + 32) | 0x80;
                    w_u8(actor + 32, value);
                }
                sub_8008E5D4(actor);
            }
            sub_8008E51C(actor);
        }
        if (changed)
            return changed;
        goto retry;
    }
    if (type != 6 && type != 10 && type != 73 && type != 96 && type != 113 && type != 118 && type != 126)
        return type < 63 ? (type < 8 ? 6 : 59) : (type < 114 ? 96 : 126);
    body = r_u32(actor + 12);
    if (body)
    {
        result = sub_80022D10(actor, 0, 1, 1, -1, -1, &changed);
        if ((uint8)result != 1)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8008E764: motion did not produce changed\n"));
            abort();
        }
        if (!changed)
            goto retry;
        flags = r_u8(actor);
        value = r_u8(actor + 1) & 0x80;
        flags = (flags ^ 1) & 0xF7;
        w_u8(actor, flags);
        if (!value)
        {
            value = r_u8(actor + 32);
            w_u8(actor, flags | 0x80);
            w_u8(actor + 32, value | 0x80);
            if (type == 126)
            {
                value = r_u8(actor) ^ 4;
                w_u8(actor, value);
                if (value & 1)
                {
                    model = r_u32(actor + 8);
                    value = r_u8(model + 8) | 8;
                    w_u8(model + 8, value);
                }
            }
        }
    }
    else
    {
        uint32 rotation[4] = {0};
        rotation[1] = r_u8(actor) & 2 ? 170 : -170;
        stopped = (uint8)sub_8008E22C(actor);
        if (stopped)
            rotation[1] = r_u8(actor) & 2 ? 68 : -68;
        model = r_u32(r_u32(actor + 8) + 12);
        sf_model_rotate_native(model, rotation);
        value = r_u8(actor + 1);
        value = (value & 0x80) | (((value & 0x7F) - 1) & 0x7F);
        w_u8(actor + 1, value);
        if (value & 0x7F)
            goto retry;
        flags = r_u8(actor);
        value = r_u8(actor + 1) & 0x80;
        w_u8(actor, (flags ^ 3) & 0xF7);
        w_u8(actor + 1, value);
        w_u8(actor + 1, value | (stopped ? 15 : 6));
        if (!(r_u8(actor + 1) & 0x80))
        {
            value = r_u8(actor + 32) | 0x80;
            w_u8(actor + 32, value);
        }
    }
    sub_8008E51C(actor);
    return sub_8008E5D4(actor);
retry:
    identity = r_s16(actor + 2);
    return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
}
