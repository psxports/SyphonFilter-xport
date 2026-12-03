#include "game_draft.h"

static uint32 sub_80146FF8(void)
{
    uint32 actor, source, flags, target_y, objects, cursor;
    uint32 best_actor = 0, best_distance = 0x7FFFFFFF, index = 0;
    FUNCTION_MARKER(0x80146FF8, "FULL.SUBWAY.OVL");
    actor = r_u32(0x80116B9C);
    source = r_u32(actor + 12);
    flags = r_u8(0x80149B00);
    r_u32(source);
    target_y = r_u32(source + 4);
    r_u32(source + 8);
    r_u32(source + 12);
    if (flags & 3)
    {
        objects = r_u32(0x80115CCC);
        cursor = 0x80149AF8;
        do
        {
            uint32 id = r_u16(cursor);
            uint32 candidate = r_u32(objects + 76 * id + 52);
            uint32 candidate_y, delta;
            r_u32(r_u32(r_u32(candidate + 8) + 12) + 20);
            candidate_y = r_u32(r_u32(r_u32(candidate + 8) + 12) + 24);
            r_u32(r_u32(r_u32(candidate + 8) + 12) + 28);
            candidate_y = 0 - candidate_y;
            delta = target_y - candidate_y;
            if ((sint32)delta < 0)
                delta = 0 - delta;
            if ((sint32)delta < (sint32)best_distance)
            {
                best_distance = delta;
                best_actor = candidate;
            }
            flags = r_u8(0x80149B00);
            ++index;
            cursor += 2;
        } while (index < (flags & 3));
    }
    return r_u8(best_actor + 1);
}

static uint32 sub_80147A18(uint32 group, uint8 emit_event)
{
    uint32 count, cursor, index = 0;
    FUNCTION_MARKER(0x80147A18, "FULL.SUBWAY.OVL");
    count = r_u8(0x80149AFC + group);
    if (count == 0)
        return 0;
    cursor = 0x80149AE4 + 10 * group;
    do
    {
        uint32 id = r_u16(cursor);
        uint32 objects = r_u32(0x80115CCC);
        uint32 actor = r_u32(objects + 76 * id + 52);
        uint32 flags = r_u8(actor);
        uint32 model = r_u32(actor + 8);
        uint32 state;
        w_u8(actor, flags | 8);
        model = r_u32(model + 12);
        sub_800DC8AC(model, 0, 0x801499B4 + 80 * group + 16 * index);
        state = r_u32(actor + 12);
        w_u32(state + 356, 0);
        state = r_u32(actor + 12);
        w_u32(state + 364, 0);
        state = r_u32(actor + 12);
        w_u32(state + 360, 0);
        if (emit_event)
            sub_80015364(10, 4, id, id, 0, 0, 0, 0);
        count = r_u8(0x80149AFC + group);
        ++index;
        cursor += 2;
    } while (index < count);
    return 0;
}

static uint32 sub_80147B68(uint8 force)
{
    uint32 flags, result, second, group = 0, cursor;
    FUNCTION_MARKER(0x80147B68, "FULL.SUBWAY.OVL");
    flags = r_u8(0x80149B00);
    result = flags & 0x3F;
    if (flags & 0x10)
        return result;
    w_u8(0x80149B00, result);
    second = r_u8(0x80149B01);
    flags = result | 0x10;
    w_u8(0x80149B00, flags);
    result = flags & 3;
    w_u8(0x80149B01, second & 0xFE);
    if (result == 0)
        return 0;
    cursor = 0x80149AE4;
    do
    {
        uint8 emit_event = 0;
        if (force)
            emit_event = 1;
        else
        {
            uint32 id = r_u16(cursor);
            uint32 objects = r_u32(0x80115CCC);
            uint32 actor = r_u32(objects + 76 * id + 52);
            if ((r_u8(actor) & 8) == 0)
                emit_event = 1;
        }
        sub_80147A18(group, emit_event);
        flags = r_u8(0x80149B00);
        ++group;
        cursor += 10;
    } while (group < (flags & 3));
    return 0;
}

const SF_SUBWAY_BATCH_65 sf_subway_batch_65 =
{
    sub_80146FF8, sub_80147A18, sub_80147B68
};
