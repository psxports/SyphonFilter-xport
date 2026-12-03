#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

uint32 sf_subway3_801480B4(uint32 entry_actor)
{
    FUNCTION_MARKER(0x801480B4, "FULL.SUBWAY3.OVL");
    uint32 actor, model, point[4], value, flags, region_flags, result;
    uint32 x, z, dx, dz, factor_x, factor_z, dot, group, other_group;
    uint8 inside, have_position = 0;
    sint32 old_side, new_side;
    if (r_s16(r_u32(entry_actor + 24) + 8) > 0 && (uint8)sub_800EC8F4() == 0)
        sub_8006CD10(0x80148AA0, r_u32(0x80148B7C), 0);
    result = r_u8(0x80148B80) & 8;
    if (result != 0)
        return result;
    actor = r_u32(0x80148B7C);
    if (r_s16(r_u32(actor + 24) + 8) <= 0)
        inside = 1;
    else
    {
        model = r_u32(actor + 12);
        if (model)
        {
            point[0] = r_u32(model);
            point[1] = r_u32(model + 4);
            point[2] = r_u32(model + 8);
            point[3] = r_u32(model + 12);
            have_position = 1;
            sf_point_inside_xz_native(point, 0x80148AEC, 0, &inside);
        }
        else
            inside = 0;
    }
    region_flags = r_u8(0x80148CD0);
    flags = r_u8(0x80148B80);
    flags = (flags & 0xF7) | ((inside & 1) << 3);
    w_u8(0x80148B80, flags);
    result = flags & 8;
    w_u8(0x80148CD0, (region_flags & 0xDF) | ((inside & 1) << 5));
    if (result != 0)
        return result;
    model = r_u32(r_u32(0x80116B9C) + 12);
    actor = r_u32(0x80148B7C);
    (void)r_u32(model);
    (void)r_u32(model + 4);
    (void)r_u32(model + 8);
    (void)r_u32(model + 12);
    w_u16(r_u32(actor + 28) + 52, 0x7FFF);
    if (!have_position)
    {
        /* inactive NPCs retain their position in the model transform */
        uint32 object = r_u32(actor + 8);
        uint32 transform = object ? r_u32(object + 12) : 0;
        if (!transform)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: SUBWAY3 side classification requires actor position\n"));
            abort();
        }
        point[0] = r_u32(transform + 20);
        point[2] = r_u32(transform + 28);
    }
    x = point[0];
    dx = x - r_u32(0x80148B0C);
    factor_x = r_u32(0x80148B6C);
    z = point[2];
    dz = z - r_u32(0x80148B14);
    factor_z = r_u32(0x80148B74);
    dot = dx * factor_x + dz * factor_z;
    flags = r_u8(0x80148B80);
    old_side = (sint32)((uint32)flags << 30) >> 30;
    flags = (flags & 0xFC) | (dot >> 31);
    w_u8(0x80148B80, flags);
    if (flags & 1)
    {
        dx = x - r_u32(0x80148B1C);
        factor_x = r_u32(0x80148B6C);
        dz = z - r_u32(0x80148B24);
        dot = dx * factor_x + dz * factor_z;
        if ((sint32)dot > 0)
            inside = 1;
        else
        {
            dx = x - r_u32(0x80148B2C);
            dz = z - r_u32(0x80148B34);
            dot = dx * factor_x + dz * factor_z;
            inside = (sint32)dot <= 0;
        }
    }
    else
    {
        dx = x - r_u32(0x80148B3C);
        factor_x = r_u32(0x80148B6C);
        dz = z - r_u32(0x80148B44);
        dot = dx * factor_x + dz * factor_z;
        if ((sint32)dot < 0)
            inside = 1;
        else
        {
            dx = x - r_u32(0x80148B4C);
            dz = z - r_u32(0x80148B54);
            dot = dx * factor_x + dz * factor_z;
            inside = (sint32)dot >= 0;
        }
    }
    region_flags = r_u8(0x80148CD0);
    w_u8(0x80148CD0, inside ? region_flags | 0x20 : region_flags & 0xDF);
    flags = r_u8(0x80148B80);
    new_side = (sint32)(flags << 30) >> 30;
    if ((uint8)old_side != new_side || (flags & 4))
    {
        group = (flags & 3) != 0;
        other_group = group == 0;
        if ((uint8)sf_subway3_batch_72.sub_80147DC0(group))
        {
            sf_subway3_batch_72.sub_80147C48(group);
            value = r_u16(0x80148CB4 + 10 * other_group);
            actor = r_u32(r_u32(0x80115CCC) + 76 * value + 52);
            if (!(r_u8(actor) & 8))
                sf_subway3_batch_76.sub_80147A5C(other_group, 1);
            flags = r_u8(0x80148B80);
            result = flags & 0xFB;
            if (flags & 4)
            {
                actor = r_u32(0x80148B7C);
                w_u8(0x80148B80, result);
                return sub_8005AB10(r_s16(actor + 2), 0);
            }
            return result;
        }
        value = (uint8)sf_subway3_group_near_native(group, point);
        flags = r_u8(0x80148B80);
        flags = (flags & 0xF8) | ((uint32)old_side & 3) | ((value & 1) << 2);
        actor = r_u32(0x80148B7C);
        w_u8(0x80148B80, flags);
        return sub_8005AB10(r_s16(actor + 2), value);
    }
    result = flags & 3;
    region_flags = r_u8(0x80148CD0);
    if (!(region_flags & 0x20))
    {
        value = r_u32(r_u32(r_u32(0x80148B7C) + 28) + 32);
        if (!(value & 0x80000))
            return result;
    }
    group = result == 0;
    if ((uint8)sf_subway3_batch_72.sub_80147DC0(group) == 0)
    {
        result = (uint8)sf_subway3_group_near_native(group, point);
        if (result != 0)
            return result;
    }
    if (r_u32(0x80115E80))
        value = 0;
    else
        value = r_s16(r_u32(r_u32(0x80148B7C) + 28) + 44) >= 3201;
    if (value == 0)
        w_u8(0x80148CD0, r_u8(0x80148CD0) & 0xDF);
    actor = r_u32(0x80148B7C);
    return sub_8005AB10(r_s16(actor + 2), value);
}

const SF_SUBWAY3_PENDING sf_subway3_pending = {sf_subway3_801480B4};
