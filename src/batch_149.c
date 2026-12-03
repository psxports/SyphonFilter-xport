#include "batch.h"

static uint32 sf_event_8008D990_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 identity, code, table, actor, record, model, source, flags, result, callback;
    uint32 position[4], target[3], distance, args[2], up[3] = {0, 4096, 0};
    sint32 current, related_identity;
    sint32 translation[3];
    uint16 x, y, z;
    identity = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    code = (local_event ? local_event->kind : r_u16(event));
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * identity + 52);
    if (code - 2 >= 41)
        return (code - 2) << 2;
    switch (code)
    {
    case 2:
        args[0] = actor;
        return sf_draft_call(0x8014EDBC, 1, args);
    case 5:
        result = r_u8(actor) & 0xBF;
        w_u8(actor, result);
        return result;
    case 6:
        goto enable;
    case 10:
        flags = r_u32(actor) & 0x62;
        if (flags != 0x42)
            return flags;
        source = r_u32(0x80116B9C);
        source = r_u32(source + 12);
        position[0] = r_u32(source);
        position[1] = r_u32(source + 4);
        position[2] = r_u32(source + 8);
        position[3] = r_u32(source + 12);
        source = r_u32(r_u32(actor + 8) + 12);
        target[0] = r_u32(source + 20);
        source = r_u32(r_u32(actor + 8) + 12);
        target[1] = r_u32(source + 24);
        source = r_u32(r_u32(actor + 8) + 12);
        target[2] = r_u32(source + 28);
        target[1] = 0 - target[1];
        sf_spatial_distance_native(position, target, &distance);
        if ((sint32)distance >= 193)
            goto retry;
        flags = r_u8(actor);
        model = r_u32(actor + 8);
        w_u8(actor, (flags & 0xFD) | 32);
        w_u8(model + 8, r_u8(model + 8) | 8);
        sub_8008CC68(r_s16(actor + 2), 2, 0, 0, 0);
        sub_8008CF8C(0);
        result = r_u32(0x80116B20);
        callback = r_u32(0x80116394);
        ++result;
        w_u32(0x80116B20, result);
        if (callback)
        {
            args[0] = r_s16(actor + 2);
            result = sf_draft_call(callback, 1, args);
        }
        return result;
    case 41:
        current = r_s16(actor + 2);
        table = r_u32(0x80115CCC);
        identity = r_u32(table + 76 * (uint32)current + 48);
        if (identity != 0xFFFFFFFF)
        {
            record = sub_8002A784(identity, 2);
            current = r_s16(actor + 2);
            related_identity = r_s16(record + 2);
            if (current != related_identity && !(r_u32(actor) & 0x22) &&
                r_s16(r_u32(record + 24) + 8) <= 0)
                sub_8008D6E8(record);
        }
        if ((r_u32(actor) & 0x22) == 2)
        {
            model = r_u32(r_u32(actor + 8) + 12);
            source = r_u32(model + 20);
            model = r_u32(r_u32(actor + 8) + 12);
            flags = r_u32(model + 24);
            model = r_u32(r_u32(actor + 8) + 12);
            result = r_u32(model + 28);
            flags = 0 - flags;
            x = source;
            y = flags;
            z = result;
        }
        else
            x = y = z = 0x7FFF;
        w_u32((local_event ? (uint32)local_event->payload[0] : r_u32(event + 12)), x | ((uint32)y << 16));
        w_u16((local_event ? (uint32)local_event->payload[1] : r_u32(event + 16)), z);
        return z;
    case 42:
        x = restore ? sf_event_restore_read_native(restore, 0, 2) : r_u16((local_event ? (uint32)local_event->payload[0] : r_u32(event + 12)));
        y = restore ? sf_event_restore_read_native(restore, 2, 2) : r_u16((local_event ? (uint32)local_event->payload[0] : r_u32(event + 12)) + 2);
        z = restore ? sf_event_restore_read_native(restore, 0, 2) : r_u16((local_event ? (uint32)local_event->payload[1] : r_u32(event + 16)));
        if (x == 0x7FFF && y == 0x7FFF && z == 0x7FFF)
        {
            flags = r_u8(actor);
            current = r_s16(actor + 2);
            w_u8(actor, flags & 0xFD);
            table = r_u32(0x80115CCC);
            identity = r_u32(table + 76 * (uint32)current + 48);
            if (identity != 0xFFFFFFFF)
                sub_80016834(0x8008D8F0, 1, actor, 0xFFFFFFFF);
            model = r_u32(actor + 8);
            result = r_u8(model + 8) | 8;
            w_u8(model + 8, result);
            return result;
        }
        model = r_u32(actor + 8);
        sf_model_direction_native(r_u32(model + 12), 0, up, 0);
        translation[0] = (sint16)x;
        translation[1] = (sint16)y;
        translation[2] = (sint16)z;
        model = r_u32(actor + 8);
        sf_model_translation_native(r_u32(model + 12), 0, translation);
        flags = r_u8(actor);
        model = r_u32(actor + 8);
        w_u8(actor, (flags | 2) & 0xDF);
        w_u8(model + 8, r_u8(model + 8) & 0xF7);
    enable:
        w_u8(actor, r_u8(actor) | 64);
        result = r_u32(actor) & 0x22;
        if (result != 2)
            return result;
    retry:
        current = r_s16(actor + 2);
        return sub_80015364(10, 4, current, current, 0, 0, 0, 0);
    default:
        return 0x8008DE00;
    }
}

uint32 sub_8008D990(uint32 event)
{
    FUNCTION_MARKER(0x8008D990, "SCUS_942.40");
    return sf_event_8008D990_values(event, NULL, NULL);
}

uint32 sf_event_8008D990_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_8008D990_values(0, event, restore);
}
