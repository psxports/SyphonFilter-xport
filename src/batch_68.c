#include "game_draft.h"

static uint32 sub_80148CBC(uint32 actor, const uint32 position[3])
{
    uint32 flags, player, target_x, target_z, delta_x, delta_z, dot;
    sint32 axis_x, axis_z;
    FUNCTION_MARKER(0x80148CBC, "FULL.SUBWAY.OVL");
    flags = r_u8(actor) & 0x20;
    if (flags)
        return flags;
    player = r_u32(0x80116B9C);
    axis_x = r_s16(r_u32(r_u32(player + 8) + 12) + 4);
    r_s16(r_u32(r_u32(player + 8) + 12) + 10);
    axis_z = r_s16(r_u32(r_u32(player + 8) + 12) + 16);
    target_x = r_u32(0x801498FC);
    delta_x = target_x - position[0];
    target_z = r_u32(0x80149904);
    delta_z = target_z - position[2];
    dot = delta_x * (uint32)axis_x + delta_z * (uint32)axis_z;
    if ((sint32)dot < 0)
        return dot;
    flags = r_u8(actor);
    {
        uint16 id = r_u16(actor + 2);
        uint32 message;
        w_u8(actor, flags | 0x20);
        message = r_u32(0x80116310);
        return sub_80085EB0(id, message, 60, 0);
    }
}

static uint32 sub_80148DB4(sint16 object_index, sint16 event)
{
    FUNCTION_MARKER(0x80148DB4, "FULL.SUBWAY.OVL");
    if (event == 4)
    {
        uint32 objects = r_u32(0x80115CCC);
        uint32 linked = r_u32(objects + 76 * (uint32)(sint32)object_index + 48);
        if (linked != 666)
        {
            uint32 record = r_u32(objects + 76 * linked);
            uint32 types = r_u32(0x80116B98);
            if (r_s16(types + 20 * record) == 11)
                return r_u32(0x80116308);
        }
        return r_u32(0x8011630C);
    }
    if (event == 1)
    {
        uint32 player = r_u32(0x80116B9C);
        uint32 source = r_u32(player + 12);
        uint32 position[4], actor;
        position[0] = r_u32(source);
        position[1] = r_u32(source + 4);
        position[2] = r_u32(source + 8);
        position[3] = r_u32(source + 12);
        actor = r_u32(0x8014990C);
        sub_80148CBC(actor, position);
        return 0x80146634;
    }
    return 0;
}

static uint32 sub_801486DC(uint32 actor)
{
    uint32 flags;
    FUNCTION_MARKER(0x801486DC, "FULL.SUBWAY.OVL");
    flags = r_u8(actor);
    if (flags & 0x20)
        return 0x20;
    if (r_s16(r_u32(actor + 24) + 8) <= 0)
        return flags & 0x40;
    if (flags & 0x40)
    {
        uint32 player = r_u32(0x80116B9C);
        uint32 source = r_u32(player + 12);
        uint32 position[4], distance;
        position[0] = r_u32(source);
        position[1] = r_u32(source + 4);
        position[2] = r_u32(source + 8);
        position[3] = r_u32(source + 12);
        sf_planar_distance_native_guest(position, 0x801498FC, &distance);
        if ((sint32)distance < 160)
            sub_80148CBC(actor, position);
    }
    flags = r_u8(actor) & 0x20;
    if (flags)
        return flags;
    return sub_80016834(0x801486DC, 5, actor, flags);
}

const SF_SUBWAY_BATCH_68 sf_subway_batch_68 =
{
    sub_801486DC, sub_80148CBC, sub_80148DB4
};
