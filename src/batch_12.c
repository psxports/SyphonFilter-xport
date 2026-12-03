#include "game_draft.h"
#include "batch.h"

static uint32 sf_event_baseext_80149A64_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 object_index, opcode, actor, state, body, model, flags, value;
    uint32 old_x, old_y, old_z, item, record, context;
    sint32 health, index;
    uint8 changed;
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
            w_u8(actor + 33, 200);
            w_u32(state + 24, 0);
            state = r_u32(actor + 8);
            w_u8(state + 9, 28);
            state = r_u32(actor + 8);
            w_u8(state + 11, r_u8(state + 11) | 1);
            flags = r_u8(actor);
            state = r_u32(actor + 8);
            w_u8(actor, (flags | 2) & 0x3F);
            if (r_u8(state + 10) & 8)
                w_u8(actor + 32, r_u8(actor + 32) | 0x80);
            sf_init_shared.sub_8015389C(actor, 1);
            body = r_u32(actor + 12);
            if (body)
            {
                sub_800229F0(actor, 0, body);
                body = r_u32(actor + 12);
                w_u32(body + 4, 0u - r_u32(body + 4));
            }
            item = sub_800DE414(64);
            index = r_s16(actor + 2);
            record = r_u32(0x80115CCC) + 76 * (uint32)index;
            w_u32(record + 48, item);
            sub_800CD6D8(item);
            state = r_u32(actor + 8);
            sub_800CD710(item, r_u32(state + 12), 0);
            sub_800CD724(item, 150, 12, 6);
            value = (r_u8(actor + 1) & 0x80) | 12;
            w_u8(actor + 1, value);
            return value;
        case 5:
            flags = r_u8(actor);
            body = r_u32(actor + 24);
            w_u8(actor, flags & 0xBF);
            if (r_s16(body + 8) > 0 && (flags & 2))
            {
                index = r_s16(actor + 2);
                record = r_u32(0x80115CCC) + 76 * (uint32)index;
                sub_800CD790(r_u32(record + 48));
            }
            return sub_80073DF8(actor);
        case 6:
            flags = r_u8(actor);
            body = r_u32(actor + 24);
            flags |= 0x40;
            w_u8(actor, flags);
            if (r_s16(body + 8) > 0 && (flags & 2))
            {
                index = r_s16(actor + 2);
                record = r_u32(0x80115CCC) + 76 * (uint32)index;
                sub_800CD734(r_u32(record + 48));
                index = r_s16(actor + 2);
                sub_80015364(10, 4, index, index, 0, 0, 0, 0);
            }
            return sub_80073CD8(actor, 1, 0, 0);
        case 10:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health <= 0 || !(r_u8(actor) & 2))
            {
                flags = r_u8(actor + 1);
                value = (flags & 0x80) | (((flags & 0x7F) - 1) & 0x7F);
                w_u8(actor + 1, value);
                if (!(value & 0x7F))
                    return 0;
            }
            state = r_u32(actor + 8);
            model = r_u32(state + 12);
            body = r_u32(actor + 12);
            old_x = r_u32(model + 20);
            old_y = r_u32(model + 24);
            old_z = r_u32(model + 28);
            w_u32(model + 20, r_u32(body));
            w_u32(model + 24, r_u32(body + 4));
            w_u32(model + 28, r_u32(body + 8));
            sub_80022D10(actor, 0x8010B760, 1, 0, -1, -1, &changed);
            context = r_u32(actor + 12);
            value = r_u32(model + 20);
            value += r_u32(context + 388);
            w_u32(model + 20, value);
            context = r_u32(actor + 12);
            value = r_u32(model + 24);
            value += r_u32(context + 392);
            w_u32(model + 24, value);
            context = r_u32(actor + 12);
            value = r_u32(model + 28);
            value += r_u32(context + 396);
            w_u32(model + 28, value);
            w_u32(r_u32(actor + 12) + 388, 0);
            w_u32(r_u32(actor + 12) + 392, 0);
            w_u32(r_u32(actor + 12) + 396, 0);
            context = r_u32(actor + 12);
            w_u32(context, r_u32(model + 20));
            context = r_u32(actor + 12);
            w_u32(context + 4, r_u32(model + 24));
            context = r_u32(actor + 12);
            w_u32(context + 8, r_u32(model + 28));
            w_u32(model + 20, old_x);
            w_u32(model + 24, old_y);
            w_u32(model + 28, old_z);
            sub_800DD464(model, 0, body, 0);
            value = r_u8(actor) & 0x40;
            if (!value)
                return 0;
            index = r_s16(actor + 2);
            return sub_80015364(10, 4, index, index, 0, 0, 0, 0);
        case 13:
        case 42:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health > 0)
                return health;
            sub_800D8F60(r_u32(actor + 8));
            w_u32(r_u32(actor + 8) + 24, 0);
            w_u8(r_u32(actor + 8) + 9, 20);
            flags = r_u8(actor);
            value = flags & 0xFD;
            if (!(flags & 2))
                return value;
            index = r_s16(actor + 2);
            w_u8(actor, value);
            record = r_u32(0x80115CCC) + 76 * (uint32)index;
            return sub_800CD790(r_u32(record + 48));
        case 20:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health <= 0)
                return health;
            flags = r_u8(actor) ^ 2;
            w_u8(actor, flags);
            if (flags & 2)
            {
                w_u32(r_u32(actor + 8) + 24, 0);
                w_u8(r_u32(actor + 8) + 9, 28);
                value = r_u8(actor) & 0x40;
                if (!value)
                    return 0;
                index = r_s16(actor + 2);
                record = r_u32(0x80115CCC) + 76 * (uint32)index;
                return sub_800CD734(r_u32(record + 48));
            }
            w_u32(r_u32(actor + 8) + 24, 0);
            w_u8(r_u32(actor + 8) + 9, 20);
            value = r_u8(actor) & 0x40;
            if (!value)
                return 0;
            index = r_s16(actor + 2);
            record = r_u32(0x80115CCC) + 76 * (uint32)index;
            return sub_800CD790(r_u32(record + 48));
        default:
            return 0x8014A07C;
    }
}

static uint32 sub_80149A64(uint32 event)
{
    FUNCTION_MARKER(0x80149A64, "FULL.BASEEXT.OVL");
    return sf_event_baseext_80149A64_values(event, NULL, NULL);
}

uint32 sf_event_baseext_80149A64_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_baseext_80149A64_values(0, event, restore);
}

const SF_BASEEXT_BATCH_12 sf_baseext_batch_12 = {sub_80149A64};
