#include "game_draft.h"
#include "batch.h"

static uint32 sf_event_baseext_80149790_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 object_index, opcode, record, actor, flags, body, state, item, value;
    sint32 health, index;
    object_index = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    opcode = (local_event ? local_event->kind : r_u16(event));
    record = r_u32(0x80115CCC) + 76 * object_index;
    actor = r_u32(record + 52);
    if (opcode - 2 >= 41)
        return (opcode - 2) * 4;
    switch (opcode)
    {
        case 2:
            sf_init_shared.sub_8014C94C(r_s16(actor + 2), 0);
            w_u8(actor + 34, 12);
            sub_80032784(actor, 0x8014B9D4, 0, 0);
            state = r_u32(actor + 8);
            w_u32(actor + 16, 0);
            w_u8(actor + 33, 160);
            w_u32(state + 24, 0);
            state = r_u32(actor + 8);
            w_u8(state + 9, 23);
            w_u8(actor, (r_u8(actor) | 2) & 0x3F);
            sub_80048884(actor, 0, 0, 0, 0);
            sub_800223E0(actor, 0x2000, 1);
            body = r_u32(actor + 12);
            sub_8006E0D8(actor, r_u32(body + 4), 1638, 4096, 2048, 0);
            item = sub_800DE414(64);
            index = r_s16(actor + 2);
            record = r_u32(0x80115CCC) + 76 * (uint32)index;
            w_u32(record + 48, item);
            sf_baseext_batch_10.sub_80149658(actor, item);
            state = r_u32(actor + 8);
            sub_800CD710(item, r_u32(state + 12), 0);
            return state;
        case 5:
            flags = r_u8(actor);
            body = r_u32(actor + 24);
            w_u8(actor, flags & 0xBF);
            if (r_s16(body + 8) > 0 && (flags & 2))
                sf_baseext_batch_11.sub_80149734(actor);
            return sub_80073DF8(actor);
        case 6:
            flags = r_u8(actor);
            body = r_u32(actor + 24);
            flags |= 0x40;
            w_u8(actor, flags);
            if (r_s16(body + 8) > 0 && (flags & 2))
                sf_baseext_pending.sub_801496A0(actor);
            return sub_80073CD8(actor, 1, 0, 0);
        case 13:
        case 42:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health > 0)
                return health;
            flags = r_u8(actor + 35);
            value = r_u8(actor);
            w_u8(actor + 35, flags | 2);
            w_u8(actor, value & 0xFD);
            return sf_baseext_batch_11.sub_80149734(actor);
        case 20:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health <= 0)
                return health;
            flags = r_u8(actor) ^ 2;
            w_u8(actor, flags);
            if (flags & 2)
            {
                sub_800D8FD4(r_u32(actor + 8));
                value = r_u8(actor) & 0x40;
                if (value)
                    return sf_baseext_pending.sub_801496A0(actor);
                return 0;
            }
            sub_800D8F60(r_u32(actor + 8));
            value = r_u8(actor) & 0x40;
            if (value)
                return sf_baseext_batch_11.sub_80149734(actor);
            return 0;
        default:
            return 0x80149A4C;
    }
}

static uint32 sub_80149790(uint32 event)
{
    FUNCTION_MARKER(0x80149790, "FULL.BASEEXT.OVL");
    return sf_event_baseext_80149790_values(event, NULL, NULL);
}

uint32 sf_event_baseext_80149790_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_baseext_80149790_values(0, event, restore);
}

static uint32 sf_event_baseext_8014A098_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 object_index, opcode, record, actor, controller, state, body, value;
    sint32 health, index;
    object_index = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    opcode = (local_event ? local_event->kind : r_u16(event));
    record = r_u32(0x80115CCC) + 76 * object_index;
    actor = r_u32(record + 52);
    if (opcode - 2 >= 41)
        return (opcode - 2) * 4;
    switch (opcode)
    {
        case 2:
            index = r_s16(actor + 2);
            w_u8(actor + 34, 0);
            sf_init_shared.sub_8014C94C(index, 0);
            body = r_u32(actor + 24);
            w_u16(body + 6, 0x7FFF);
            w_u16(body + 8, 0x7FFF);
            w_u32(r_u32(actor + 8) + 24, 0);
            w_u8(r_u32(actor + 8) + 9, 23);
            state = r_u32(actor + 8);
            w_u8(state + 10, r_u8(state + 10) | 0x20);
            state = r_u32(actor + 8);
            body = r_u32(state + 16);
            w_u32(body + 40, r_u32(body + 40) | 0x8000);
            state = r_u32(actor + 8);
            value = r_u8(state + 11) | 8;
            w_u8(state + 11, value);
            return value;
        case 5:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health > 0)
                return sub_80073DD8(actor);
            return health;
        case 6:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health > 0)
                return sub_80073D88(actor, 1, 0, 0, 1);
            return 1;
        case 26:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health <= 0)
                return health;
            controller = r_u32(0x8011699C);
            if (controller)
            {
                value = r_u32(controller + 16) & 4;
                if (value)
                    return value;
            }
            sf_baseext_batch_4.sub_80147A10();
            value = r_u8(0x80116B24);
            if (value)
                return value;
            return sub_80017970(2, 28, 1);
        case 42:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health > 0)
                return health;
        case 20:
        case 21:
            state = r_u32(actor + 8);
            if (r_u8(state + 10) & 8)
                sub_800D8F60(state);
            else
                w_u8(actor + 35, r_u8(actor + 35) | 2);
            body = r_u32(actor + 24);
            w_u16(body + 8, 0xFFFF);
            return 0xFFFFFFFF;
        default:
            return 0x8014A2B0;
    }
}

static uint32 sub_8014A098(uint32 event)
{
    FUNCTION_MARKER(0x8014A098, "FULL.BASEEXT.OVL");
    return sf_event_baseext_8014A098_values(event, NULL, NULL);
}

uint32 sf_event_baseext_8014A098_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_baseext_8014A098_values(0, event, restore);
}

const SF_BASEEXT_BATCH_13 sf_baseext_batch_13 = {sub_80149790, sub_8014A098};
