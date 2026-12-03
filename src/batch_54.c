#include "game_draft.h"
#include "batch.h"

static uint32 sf_event_museum_8014797C_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 index, code, objects, actor, model, parameter, value, first, second;
    uint32 adjusted;
    sint32 position[3];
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
        w_u8(actor + 34, 3);
        sub_80032784(actor, 0x80147C58, 0, 0);
        first = r_u8(actor + 1);
        second = r_u8(actor);
        w_u32(actor + 16, 0);
        w_u8(actor, second & 0x77);
        w_u8(actor + 1, first & 0xF8);
        sub_80048884(actor, 0, 0, 0, 0);
        sub_800223E0(actor, 0x10000, 1);
        parameter = r_u32(actor + 12);
        sub_8006E0D8(actor, r_u32(parameter + 4), 0x666, 0x1000, 0x800, 0xC00);
        model = r_u32(actor + 8);
        w_u8(model + 10, r_u8(model + 10) | 0x20);
        model = r_u32(actor + 8);
        parameter = r_u32(model + 16);
        value = r_u32(parameter + 40) | 0x8000;
        w_u32(parameter + 40, value);
        return value;
    case 5:
        sub_80073DF8(actor);
        return sub_80073DD8(actor);
    case 6:
        sub_80073CD8(actor, 1, 0, 0);
        return sub_80073D88(actor, 1, 0, 1, 0);
    case 41:
        model = r_u32(r_u32(actor + 8) + 12);
        position[0] = r_s32(model + 20);
        model = r_u32(r_u32(actor + 8) + 12);
        value = r_u32(model + 24);
        model = r_u32(r_u32(actor + 8) + 12);
        position[2] = r_s32(model + 28);
        value = 0 - value;
        parameter = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
        w_u32(parameter, value);
        return parameter;
    case 42:
        model = r_u32(r_u32(actor + 8) + 12);
        position[0] = r_s32(model + 20);
        model = r_u32(r_u32(actor + 8) + 12);
        position[1] = r_s32(model + 24);
        model = r_u32(r_u32(actor + 8) + 12);
        position[2] = r_s32(model + 28);
        parameter = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
        position[1] = restore ? (sint32)sf_event_restore_read_native(restore, 0, 4) : r_s32(parameter);
        model = r_u32(r_u32(actor + 8) + 12);
        return sf_model_translation_native(model, 0, position);
    default:
        return 0x80147BE8;
    }
}

static uint32 sub_8014797C(uint32 event)
{
    FUNCTION_MARKER(0x8014797C, "FULL.MUSEUM.OVL");
    return sf_event_museum_8014797C_values(event, NULL, NULL);
}

uint32 sf_event_museum_8014797C_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_museum_8014797C_values(0, event, restore);
}

const SF_MUSEUM_BATCH_54 sf_museum_batch_54 = {sub_8014797C};
