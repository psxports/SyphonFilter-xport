#include "game_draft.h"
#include "batch.h"

static uint32 sf_event_museum2_801478C8_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 index, code, adjusted, objects, actor, model, value, flags, result;
    sint16 object_index;
    sint32 health;
    uint8 changed;
    index = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    code = (local_event ? local_event->kind : r_u16(event));
    objects = r_u32(0x80115CCC);
    adjusted = code - 2;
    actor = r_u32(objects + 76 * index + 52);
    if (adjusted >= 41)
        return adjusted << 2;
    switch (code)
    {
        case 2:
            sub_8014C94C(r_s16(actor + 2), 0);
            w_u8(actor + 34, 10);
            sub_80032784(actor, 0x80147C54, 0, 0);
            value = r_u8(actor);
            model = r_u32(actor + 8);
            w_u8(actor, value & 0x3D);
            value = r_u8(actor + 1);
            w_u32(actor + 16, 0);
            w_u8(actor + 1, value & 0x7F);
            w_u32(model + 24, 0);
            model = r_u32(actor + 8);
            w_u8(model + 9, 23);
            w_u8(actor + 32, r_u8(actor + 32) | 0x20);
            sub_8014E748(actor, 32, 16, 32);
            return sub_8015389C(actor, 1);
        case 5:
            w_u8(actor, r_u8(actor) & 0xBF);
            return sub_80073E20(actor);
        case 6:
            w_u8(actor, r_u8(actor) | 0x40);
            sub_80073D30(actor, 1, 0, 0);
            result = r_u32(actor + 12);
            if (result == 0)
                return result;
            goto send_event;
        case 10:
            result = r_u32(actor + 12);
            if (result == 0)
                return result;
            result = r_u8(actor) & 0x40;
            if (result == 0)
                return result;
            sub_80022D10(actor, 0x8010B760, 1, 1, -1, -1, &changed);
        send_event:
            object_index = r_s16(actor + 2);
            return sub_80015364(10, 4, object_index, object_index, 0, 0, 0, 0);
        case 42:
            model = r_u32(actor + 24);
            health = r_s16(model + 8);
            if (health > 0)
                return health;
            w_u8(actor + 1, r_u8(actor + 1) | 0x80);
        case 13:
            model = r_u32(actor + 24);
            health = r_s16(model + 8);
            if (health > 0)
                return health;
            flags = r_u8(actor);
            result = flags & 0x80;
            if (result != 0)
                return result;
            value = r_u8(actor + 35);
            w_u8(actor, flags | 0x80);
            result = value | 2;
            w_u8(actor + 35, result);
            return result;
        default:
            return 0x80147AE0;
    }
}

static uint32 sub_801478C8(uint32 event)
{
    FUNCTION_MARKER(0x801478C8, "FULL.MUSEUM2.OVL");
    return sf_event_museum2_801478C8_values(event, NULL, NULL);
}

uint32 sf_event_museum2_801478C8_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_museum2_801478C8_values(0, event, restore);
}

const SF_MUSEUM2_BATCH_58 sf_museum2_batch_58 = {sub_801478C8};
