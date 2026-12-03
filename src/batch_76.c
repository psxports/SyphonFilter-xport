#include "game_draft.h"

static uint32 sub_80146C50(uint32 group, uint32 actor)
{
    uint32 source, count, cursor, position[4], index = 0, best_actor = 0;
    sint32 best_distance = 0x7FFFFFFF;
    FUNCTION_MARKER(0x80146C50, "FULL.SUBWAY3.OVL");
    source = r_u32(actor + 12);
    count = r_u8(0x80148CCC + group);
    position[0] = r_u32(source);
    position[1] = r_u32(source + 4);
    position[2] = r_u32(source + 8);
    position[3] = r_u32(source + 12);
    if (count == 0)
        return 0;
    cursor = 0x80148CB4 + 10 * group;
    do
    {
        uint32 id = r_u16(cursor);
        uint32 objects = r_u32(0x80115CCC);
        uint32 candidate = r_u32(objects + 76 * id + 52);
        if (r_u8(candidate) & 0x40)
        {
            uint32 target[3];
            sint32 distance;
            target[0] = r_u32(r_u32(r_u32(candidate + 8) + 12) + 20);
            target[1] = r_u32(r_u32(r_u32(candidate + 8) + 12) + 24);
            target[2] = r_u32(r_u32(r_u32(candidate + 8) + 12) + 28);
            target[1] = 0 - target[1];
            distance = sf_planar_distance_value_native(position, target);
            if (distance < best_distance)
            {
                best_distance = distance;
                best_actor = candidate;
            }
        }
        ++index;
        cursor += 2;
    } while (index < count);
    return best_actor;
}

static uint32 sub_80147A5C(uint32 group, uint8 emit_event)
{
    uint32 flags, count, cursor, index = 0, player, source, position[4];
    sint32 distance, near_range;
    FUNCTION_MARKER(0x80147A5C, "FULL.SUBWAY3.OVL");
    flags = r_u8(0x80148CD0);
    w_u8(0x80148CD0, (flags & 0xF3) | ((group & 3) << 2));
    count = r_u8(0x80148CCC + group);
    if (count)
    {
        cursor = 0x80148CB4 + 10 * group;
        do
        {
            uint32 id = r_u16(cursor);
            uint32 objects = r_u32(0x80115CCC);
            uint32 actor = r_u32(objects + 76 * id + 52);
            uint32 model, state;
            flags = r_u8(actor);
            model = r_u32(actor + 8);
            w_u8(actor, flags | 8);
            model = r_u32(model + 12);
            sub_800DC8AC(model, 0, 0x80148B84 + 80 * group + 16 * index);
            state = r_u32(actor + 12);
            w_u32(state + 356, 0);
            state = r_u32(actor + 12);
            w_u32(state + 364, 0);
            state = r_u32(actor + 12);
            w_u32(state + 360, 0);
            flags = r_u8(actor + 35);
            w_u8(actor + 35, flags & 0xFD);
            if (emit_event)
                sub_80015364(10, 4, id, id, 0, 0, 0, 0);
            count = r_u8(0x80148CCC + group);
            ++index;
            cursor += 2;
        } while (index < count);
    }
    player = r_u32(0x80116B9C);
    source = r_u32(player + 12);
    position[0] = r_u32(source);
    position[1] = r_u32(source + 4);
    position[2] = r_u32(source + 8);
    position[3] = r_u32(source + 12);
    distance = sf_planar_distance_value_native_guest(position, 0x80148B84 + 80 * group);
    near_range = r_s32(0x80148CAC);
    if (near_range < distance)
        return sf_subway3_batch_71.sub_801479AC(group, 0);
    return distance;
}

const SF_SUBWAY3_BATCH_76 sf_subway3_batch_76 =
{
    sub_80146C50, sub_80147A5C
};
