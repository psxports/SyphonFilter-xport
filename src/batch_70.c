#include "game_draft.h"

static uint32 sub_80146948(uint32 near_range, uint32 far_range, sint32 duration, sint32 mode, sint32 rate)
{
    uint32 flags;
    FUNCTION_MARKER(0x80146948, "FULL.SUBWAY3.OVL");
    sub_800CD6D8(0x80148C24);
    sub_800CD724(0x80148C24, duration, mode, rate);
    flags = r_u8(0x80148CD0);
    w_u32(0x80148C3C, 40);
    w_u32(0x80148CAC, near_range);
    w_u32(0x80148CB0, far_range);
    w_u8(0x80148CD0, flags & 0xEC);
    return 40;
}

static uint32 sub_801469F8(uint32 actor)
{
    uint32 flags, group, index = 0, value, row, candidate, objects, scan, found;
    sint32 count, candidate_index, linked;
    FUNCTION_MARKER(0x801469F8, "FULL.SUBWAY3.OVL");
    flags = r_u8(0x80148CD0) & 0xF3;
    w_u8(0x80148CD0, flags);
    value = r_u16(actor + 2);
    w_u16(0x80148CC8 + 2 * (flags & 3), value);
    w_u8(actor + 1, r_u8(0x80148CD0) & 3);
    do
    {
        group = r_u8(0x80148CD0) & 3;
        value = r_u16(actor + 2);
        w_u16(0x80148CB4 + 10 * group + 2 * index, value);
        group = r_u8(0x80148CD0) & 3;
        value = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
        w_u32(0x80148B84 + 80 * group + 16 * index, value);
        group = r_u8(0x80148CD0) & 3;
        value = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
        w_u32(0x80148B88 + 80 * group + 16 * index, value);
        group = r_u8(0x80148CD0) & 3;
        value = r_u32(r_u32(r_u32(actor + 8) + 12) + 28);
        w_u32(0x80148B8C + 80 * group + 16 * index, value);
        group = r_u8(0x80148CD0) & 3;
        objects = r_u32(0x80115CCC);
        row = 0x80148B84 + 80 * group + 16 * index;
        value = r_u32(row + 4);
        count = r_s32(0x80116A5C);
        w_u32(row + 4, 0 - value);
        found = 0;
        scan = 0;
        row = objects;
        if (count > 0)
        {
            do
            {
                candidate = r_u32(row + 52);
                if (candidate && r_u8(candidate + 34) == 7)
                {
                    candidate_index = r_s16(candidate + 2);
                    objects = r_u32(0x80115CCC);
                    linked = r_s16(objects + 76 * (uint32)candidate_index + 48);
                    if (linked != -1 && r_u32(objects + 76 * (uint32)linked + 52) == actor)
                    {
                        actor = candidate;
                        found = 1;
                        w_u8(actor + 1, r_u8(0x80148CD0) & 3);
                        break;
                    }
                }
                ++scan;
                count = r_s32(0x80116A5C);
                row += 76;
            } while ((sint32)scan < count);
        }
        ++index;
    } while (found);
    group = r_u8(0x80148CD0) & 3;
    w_u8(0x80148CCC + group, index);
    flags = r_u8(0x80148CD0);
    group = ((flags & 3) + 1) & 3;
    w_u8(0x80148CD0, (flags & 0xFC) | group);
    return group;
}

static uint32 sub_80146DC4(void)
{
    uint32 actor, source, flags, target_y, objects, cursor;
    uint32 best_actor = 0, best_distance = 0x7FFFFFFF, index = 0;
    FUNCTION_MARKER(0x80146DC4, "FULL.SUBWAY3.OVL");
    actor = r_u32(0x80116B9C);
    source = r_u32(actor + 12);
    flags = r_u8(0x80148CD0);
    r_u32(source);
    target_y = r_u32(source + 4);
    r_u32(source + 8);
    r_u32(source + 12);
    if (flags & 3)
    {
        objects = r_u32(0x80115CCC);
        cursor = 0x80148CC8;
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
            flags = r_u8(0x80148CD0);
            ++index;
            cursor += 2;
        } while (index < (flags & 3));
    }
    return r_u8(best_actor + 1);
}

static sint32 sub_801486F8(void)
{
    sint32 subject;
    FUNCTION_MARKER(0x801486F8, "FULL.SUBWAY3.OVL");
    subject = r_s32(0x80148B7C);
    return sub_8006C620(225, subject, 0);
}

static uint32 sub_80148724(void)
{
    FUNCTION_MARKER(0x80148724, "FULL.SUBWAY3.OVL");
    /* positive ticks define every returned carrier before it is read */
    return sub_80016834(0x801486F8, 20, 0, 0);
}

static sint32 sub_80148750(void)
{
    FUNCTION_MARKER(0x80148750, "FULL.SUBWAY3.OVL");
    return sub_8006BE10(0, 24);
}

const SF_SUBWAY3_BATCH_70 sf_subway3_batch_70 =
{
    sub_80146948, sub_801469F8, sub_80146DC4,
    sub_801486F8, sub_80148724, sub_80148750
};
