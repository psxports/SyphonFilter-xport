#include "batch.h"

uint32 sf_chopper_80149AC0(uint32 scalar_output, uint8 *mode_output)
{
    FUNCTION_MARKER(0x80149AC0, "FULL.CHOPPER.OVL");
    uint32 actor, control, value, active, mode, flags, hit_record, target_actor;
    uint32 offset[3], endpoint[4], intersection[4], player_point[4];
    uint32 first_distance, second_distance, damage, result, model;
    uint8 query_status;
    sint32 identity = -1;
    *mode_output = r_u8(0x8014AFCD);
    value = r_u32(0x8014BB84);
    w_u8(0x8014AFDB, 0);
    w_u32(scalar_output, value);
    actor = r_u32(0x8014BA80);
    value = r_u32(0x80116AB0);
    active = r_u8(0x8014AFCC);
    control = r_u32(actor + 20);
    w_u16(control, value);
    if (!active)
    {
        control = r_u32(actor + 20);
        w_u16(control + 88, 0);
        return control;
    }
    control = r_u32(actor + 20);
    mode = r_u8(0x8014AFD8);
    w_u8(0x8014AFDB, 1);
    w_u32(0x8014AFDC, 0);
    w_u16(control + 88, 100);
    if (!mode)
    {
        w_u32(0x8014BB34, r_u32(0x8014BB34) + 56);
        sub_800E0FE8(0x8014BB34, 0x8014BB24);
        sub_800C720C(0x8014BB24, 0x8014BB24);
    }
    offset[0] = sub_800C6D4C(r_s32(0x8014BB24), 6400);
    offset[1] = sub_800C6D4C(r_s32(0x8014BB28), 6400);
    offset[2] = sub_800C6D4C(r_s32(0x8014BB2C), 6400);
    if (r_u8(0x8014AFD9))
    {
        endpoint[0] = r_u32(0x8014BAD4);
        endpoint[1] = r_u32(0x8014BAD8);
        endpoint[2] = r_u32(0x8014BADC);
        endpoint[3] = r_u32(0x8014BAE0);
    }
    else
    {
        endpoint[0] = r_u32(0x8014BB04) + offset[0];
        endpoint[1] = r_u32(0x8014BB08) + offset[1];
        endpoint[2] = r_u32(0x8014BB0C) + offset[2];
        endpoint[3] = 0;
    }
    sf_segment_hit_native(0x8014BB04, endpoint, r_u32(0x8014BA80), 0,
        &query_status, intersection, control + 132);
    flags = r_u32(control + 4);
    hit_record = r_u32(0x801168F0);
    w_u32(control + 4, (flags & 0xFFFFFFFD) | ((query_status & 1) << 1));
    w_u32(control + 100, intersection[0]);
    w_u32(control + 104, intersection[1]);
    w_u32(control + 108, intersection[2]);
    w_u32(control + 112, intersection[3]);
    if (hit_record)
    {
        if (r_u32(hit_record + 8) == 1)
            identity = r_u16(r_u32(hit_record + 72) + 20) & 0x3FF;
        value = r_s16(r_u32(r_u32(0x801168F0) + 76) + 2) & 0x3F;
        w_u16(control + 96, value);
    }
    if (identity >= 0)
    {
        target_actor = r_u32(r_u32(0x80115CCC) + 76 * (uint32)identity + 52);
        if (r_u8(target_actor + 34) != 2 || r_s16(r_u32(target_actor + 24) + 8) <= 0)
        {
            damage = (r_u32(0x8010C658) >> 6) & 0x3FF;
            w_u32(0x8014AFDC, damage);
        }
        else
            w_u8(0x8014AFDB, 0);
    }
    else
    {
        model = r_u32(r_u32(0x80116B9C) + 12);
        player_point[0] = r_u32(model + 268);
        player_point[1] = r_u32(model + 272);
        player_point[2] = r_u32(model + 276);
        player_point[3] = r_u32(model + 280);
        sf_spatial_distance_native(intersection, player_point, &first_distance);
        sf_spatial_distance_native_guest(intersection, 0x8014BAD4, &second_distance);
        mode = r_u8(0x8014AFD8);
        if (!mode && ((sint32)first_distance < 140 || (sint32)second_distance < 140))
        {
            damage = r_u32(0x8010C658);
            target_actor = r_u32(0x80116B9C);
            damage = (damage >> 6) & 0x3FF;
            damage >>= ((sint32)first_distance < 70 || (sint32)second_distance < 70) ? 1 : 2;
            w_u32(0x8014AFDC, damage);
        }
        else
        {
            value = (sint32)first_distance < 1300 || (sint32)second_distance < 1300;
            w_u8(0x8014AFDB, value);
            target_actor = 0;
        }
    }
    actor = r_u32(0x8014BA80);
    active = r_u8(0x8014AFDB);
    result = r_u32(actor + 20);
    w_u16(result + 90, 0xFFFF);
    if (active && target_actor)
    {
        control = r_u32(actor + 20);
        result = r_u16(target_actor + 2);
        w_u16(control + 90, result);
    }
    return result;
}
