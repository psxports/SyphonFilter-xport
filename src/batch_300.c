#include "batch.h"

uint32 sub_80141858(void)
{
    uint32 deadline, frame, position_address, position[4], delay, result;
    FUNCTION_MARKER(0x80141858, "FULL.MENU.OVL");
    sub_8006C12C(0);
    deadline = r_u32(0x801464B0);
    frame = r_u32(0x801169A4);
    if (frame >= deadline)
    {
        position_address = r_u32(r_u32(0x80116B9C) + 12u);
        position[0] = r_u32(position_address);
        position[1] = r_u32(position_address + 4u);
        position[2] = r_u32(position_address + 8u);
        position[3] = r_u32(position_address + 12u);
        sf_sound_play_position_native(1, 0, 0, position);
        delay = r_u32(0x8010C3B8);
        frame = r_u32(0x801169A4);
        w_u32(0x801464B0, frame + ((delay >> 26) & 31u));
    }
    result = (uint8)sub_8006C180();
    if (result)
        return sub_8006C7CC();
    return 0;
}

uint32 sub_80142790(sint32 action)
{
    uint32 track, selected, actor, address, player, target[3], position[4], distance, result;
    FUNCTION_MARKER(0x80142790, "FULL.MENU.OVL");
    if (action == 1)
    {
        sub_80047C0C();
        w_u16(0x80145DA8, 65535);
        return sub_8013EC60(6);
    }
    if (action < 2)
    {
        if (!action)
            w_u8(0x801462AA, 20);
        return 20;
    }
    if (action == 2)
    {
        if (r_u8(0x801168D1))
        {
            result = sub_8006C620(175, 0, 0);
            w_u8(0x801168D1, 0);
            return result;
        }
        sub_8006C620(171, 0, 0);
        w_u8(0x801168D1, 1);
        return 1;
    }
    if (action != 3)
        return 3;
    track = 184;
    if (!r_s16(0x80130C88))
    {
        selected = r_u32(0x80149B04);
        if (selected == 0xFFFFFFFFu)
            distance = 0;
        else
        {
            actor = 76u * (uint32)(sint32)(sint16)selected;
            actor += r_u32(0x80115CCC);
            target[0] = r_u32(actor + 24u);
            target[1] = r_u32(actor + 28u);
            target[2] = r_u32(actor + 32u);
            player = r_u32(0x80116B9C);
            address = r_u32(player + 12u);
            position[0] = r_u32(address);
            position[1] = r_u32(address + 4u);
            position[2] = r_u32(address + 8u);
            position[3] = r_u32(address + 12u);
            sf_spatial_distance_native(position, target, &distance);
        }
        if ((sint32)distance < 160)
        {
            sub_800177CC(0);
            track = 169;
        }
    }
    return sub_8006C620(track, 0, 0);
}
