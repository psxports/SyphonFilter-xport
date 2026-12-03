#include "batch.h"

static void sf_subway3_finish_group_change(uint32 actor)
{
    uint8 flags;
    uint32 group;
    sf_subway3_batch_72.sub_80147C48(r_u8(actor + 1));
    flags = r_u8(0x80148CD0);
    group = r_u8(actor + 1);
    if (flags & 0x20)
        sf_subway3_batch_76.sub_80147A5C(group ^ 1, 1);
    else
        sf_subway3_batch_76.sub_80147A5C(group, 0);
}

static uint32 sf_event_subway3_80146F10_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 index = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8));
    uint32 event = (local_event ? local_event->kind : r_u16(event_address));
    uint32 table = r_u32(0x80115CCC);
    uint32 actor = r_u32(table + 76 * index + 52);
    uint32 value, other, model, transform, flags, link, args[3];
    uint32 position[3], current[3], sibling[3];
    sint32 identity, distance;
    uint8 changed = 0;
    switch (event)
    {
        case 2:
            identity = r_s16(actor + 2);
            w_u8(actor + 34, 7);
            sub_8014C94C(identity, 0);
            sub_8015389C(actor, 1);
            model = r_u32(actor + 8);
            w_u8(model + 10, r_u8(model + 10) | 0x20);
            model = r_u32(actor + 8);
            transform = r_u32(model + 16);
            w_u32(transform + 40, r_u32(transform + 40) | 0x8000);
            flags = r_u8(actor);
            model = r_u32(actor + 8);
            w_u8(actor, flags & 0xB7);
            w_u8(model + 9, 0x80);
            model = r_u32(actor + 12);
            w_u8(actor + 33, 160);
            value = r_u32(model + 384);
            w_u32(actor + 4, value);
            return value;
        case 5:
            sub_80073DF8(actor);
            sub_80073DD8(actor);
            value = r_u8(actor) & 0xBF;
            w_u8(actor, value);
            return value;
        case 6:
            sub_80073CD8(actor, 1, 0, 0);
            identity = r_s16(actor + 2);
            table = r_u32(0x80115CCC);
            value = r_u32(table + 76 * (uint32)identity + 48);
            sub_80073D88(actor, 1, 0, 1, value != 0xFFFFFFFF);
            value = r_u8(actor) | 0x40;
            w_u8(actor, value);
            return value;
        case 26:
            other = r_u32(0x80116B9C);
            identity = r_s16(r_u32(other + 24) + 8);
            if (identity <= 0)
                return identity;
            value = r_u32(0x80116AB0);
            index = (local_event ? (uint32)local_event->subject : r_u32(event_address + 4));
            if (value != index)
                return index;
            args[0] = other;
            args[1] = actor;
            args[2] = 96;
            return sf_draft_call(0x8006A330, 3, args);
        case 41:
            value = (local_event ? (uint32)local_event->payload[1] : r_u32(event_address + 16));
            flags = r_u8(actor);
            w_u16(value, flags);
            return flags;
        case 42:
            value = (local_event ? (uint32)local_event->payload[1] : r_u32(event_address + 16));
            flags = restore ? sf_event_restore_read_native(restore, 0, 2) : r_u16(value);
            w_u8(actor, flags);
            return flags;
        case 10:
            break;
        default:
            return event - 2 < 41 ? 0x801477E0 : (event - 2) << 2;
    }
    if (!r_u32(actor + 12) || !(r_u8(actor) & 8))
        return 0;
    index = r_u8(actor + 1);
    value = sf_subway3_batch_70.sub_80146DC4();
    if (index != value)
    {
        flags = r_u8(0x80148CD0);
        index = r_u8(actor + 1);
        if (index != ((flags >> 2) & 3))
            goto update_animation;
    }
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    if (r_u32(table + 76 * (uint32)identity + 48) == 0xFFFFFFFF)
    {
        other = r_u32(0x80116B9C);
        position[0] = r_u32(r_u32(r_u32(other + 8) + 12) + 20);
        position[1] = r_u32(r_u32(r_u32(other + 8) + 12) + 24);
        position[2] = r_u32(r_u32(r_u32(other + 8) + 12) + 28);
        flags = r_u8(0x80148CD0);
        position[1] = 0 - position[1];
        if (flags & 0x40)
            goto update_animation;
        index = r_u8(actor + 1);
        link = r_u8(0x80148CCC + index);
        model = r_u32(actor + 8);
        value = r_u16(0x80148CB4 + 10 * index + 2 * link - 2);
        transform = r_u32(model + 12);
        other = r_u32(table + 76 * value + 52);
        current[0] = r_u32(transform + 20);
        current[1] = r_u32(transform + 24);
        current[2] = r_u32(transform + 28);
        current[1] = 0 - current[1];
        sibling[0] = r_u32(r_u32(r_u32(other + 8) + 12) + 20);
        sibling[1] = r_u32(r_u32(r_u32(other + 8) + 12) + 24);
        sibling[2] = r_u32(r_u32(r_u32(other + 8) + 12) + 28);
        sibling[1] = 0 - sibling[1];
        distance = sf_planar_distance_value_native(position, current);
        if (distance >= r_s32(0x80148CAC))
        {
            flags = r_u8(0x80148CD0);
            if ((flags & 0x20) && r_s32(r_u32(actor + 12) + 384) >= 5001 && distance < 17920)
                sf_subway3_batch_71.sub_801479AC(r_u8(actor + 1), (flags >> 5) & 1);
            goto update_animation;
        }
        sf_subway3_batch_71.sub_80147800(r_u8(actor + 1));
        if (distance >= sf_planar_distance_value_native(position, sibling))
            goto update_animation;
        flags = r_u8(0x80148CD0);
        w_u8(0x80148CD0, flags | 0x40);
        if (!(flags & 0x80))
        {
            w_u8(0x80148CD0, flags | 0xC0);
            index = r_u8(actor + 1);
            value = r_u16(0x80148CB8 + 10 * index);
            table = r_u32(0x80115CCC);
            other = r_u32(table + 76 * value + 52);
            model = r_u32(r_u32(other + 8) + 12);
            sub_80020724(0x80148C64, -1, 1, 0x80148B5C, model, 0, model);
        }
        w_u8(0x80148CD1, r_u8(0x80148CD1) | 1);
        sub_8006BC98(0, 24, 0, 0);
        w_u32(0x80148CA8, transform);
        sub_800CD710(0x80148C24, transform, 0);
        args[0] = 0x80148C24;
        sf_draft_call(0x800CD734, 1, args);
    }
    else
    {
        if (!(r_u8(0x80148CD0) & 0x40))
            goto update_animation;
        index = r_u8(actor + 1);
        link = r_u8(0x80148CCC + index);
        value = r_u16(0x80148CB4 + 10 * index + 2 * link - 2);
        other = r_u32(table + 76 * value + 52);
        if (other != actor)
            goto update_animation;
        value = r_u16(0x80148CB4 + 10 * index);
        other = r_u32(table + 76 * value + 52);
        transform = r_u32(r_u32(other + 8) + 12);
        sibling[0] = r_u32(transform + 20);
        sibling[1] = r_u32(transform + 24);
        sibling[2] = r_u32(transform + 28);
        sibling[1] = 0 - sibling[1];
        current[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
        current[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
        model = r_u32(r_u32(actor + 8) + 12);
        other = r_u32(0x80116B9C);
        current[2] = r_u32(model + 28);
        current[1] = 0 - current[1];
        position[0] = r_u32(r_u32(r_u32(other + 8) + 12) + 20);
        position[1] = r_u32(r_u32(r_u32(other + 8) + 12) + 24);
        position[2] = r_u32(r_u32(r_u32(other + 8) + 12) + 28);
        position[1] = 0 - position[1];
        distance = sf_planar_distance_value_native(position, current);
        if (distance < r_s32(0x80148CB0))
            goto update_animation;
        if (distance >= sf_planar_distance_value_native(position, sibling))
            goto update_animation;
        flags = r_u8(0x80148CD0);
        w_u8(0x80148CD0, flags & 0xBF);
        if (flags & 0x80)
        {
            w_u8(0x80148CD0, flags & 0x3F);
            args[0] = 0x80148C64;
            sf_draft_call(0x800208CC, 1, args);
        }
        w_u8(0x80148CD1, r_u8(0x80148CD1) & 0xFE);
        sub_8006BE10(0, 24);
        args[0] = 0x80148C24;
        sf_draft_call(0x800CD790, 1, args);
        sf_subway3_finish_group_change(actor);
    }
update_animation:
    sub_80022D10(actor, 0x8010B760, 2, 0, -1, -1, &changed);
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    if (r_u32(table + 76 * (uint32)identity + 48) == 0xFFFFFFFF)
    {
        flags = r_u8(0x80148CD0);
        index = r_u8(actor + 1);
        if (index == ((flags >> 2) & 3))
        {
            sf_subway3_batch_267.sub_801480AC();
            if (changed)
                sf_subway3_finish_group_change(actor);
        }
    }
    if (!(r_u8(actor) & 8))
        return 0;
    identity = r_s16(actor + 2);
    return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
}

uint32 sf_subway3_80146F10(uint32 event_address)
{
    FUNCTION_MARKER(0x80146F10, "FULL.SUBWAY3.OVL");
    return sf_event_subway3_80146F10_values(event_address, NULL, NULL);
}

uint32 sf_event_subway3_80146F10_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_subway3_80146F10_values(0, event, restore);
}
