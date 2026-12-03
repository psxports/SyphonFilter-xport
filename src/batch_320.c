#include "game_draft.h"
#include "batch.h"

static uint32 sf_event_chopper_8014A738_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 kind, actor, value, prior, next, state, controller, result, row;
    uint32 x, y, z, a, b, c, d, first, second, third, target;
    uint32 position[3];
    sint32 identity, health, threshold;
    uint8 facing;
    kind = (local_event ? local_event->kind : r_u16(event));
    value = kind - 2;
    if (value >= 41)
        return value << 2;
    switch (kind)
    {
        case 2:
            value = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
            w_u8(0x8014AFD3, 0);
            w_u8(0x8014BBFC, 0);
            return sf_chopper_batch_31.sub_80146FEC(value);
        case 10:
            /* sf-chopper-event-unproduced-facing repair */
            facing = 255;
            sub_80147858(&facing);
            sf_chopper_batch_32.sub_80149968();
            result = r_u8(r_u32(0x8014BA80) + 35) & 2;
            if (result)
                return result;
            if (facing == 255)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8014A738: movement did not produce required facing\n"));
                abort();
            }
            sf_chopper_batch_32.sub_8014923C(facing);
            prior = r_u32(0x8014BB88);
            next = r_u32(0x8014BB84);
            if (prior != next)
            {
                if (next == 1 && (prior == 2744 || prior == 4096))
                    sf_chopper_batch_33.sub_80149F20();
                w_u32(0x8014BB88, r_u32(0x8014BB84));
            }
            sf_chopper_batch_33.sub_8014A0AC();
            if (r_u32(r_u32(0x8014BA80) + 4) < 3)
                sub_80060334();
            value = r_u32(0x8014BBF0);
            if (value != 0xFFFFFFFFu)
                sub_8006BFF0(0, value, (sint32)r_u32(0x8014BA80), 127, -1);
            identity = r_s16(r_u32(0x8014BA80) + 2);
            return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
        case 13:
            actor = r_u32(0x8014BA80);
            health = r_s16(r_u32(actor + 24) + 8);
            state = 0;
            if (health > 0)
            {
                threshold = 3;
                row = 0x8014BBD8;
                do
                {
                    if (health < r_s32(row))
                    {
                        state = (uint32)threshold;
                        break;
                    }
                    --threshold;
                    row -= 4;
                } while (threshold > 0);
                actor = r_u32(0x8014BA80);
                value = r_u32(actor + 4);
                result = state < 3;
                if (value >= state)
                    return result;
                w_u32(actor + 4, state);
                if (state >= 3)
                    sub_800CD790(0x8014BA84);
                sub_8004FB1C(-1, 0x8014BC00, (sint32)0x8010B780u, 4096, 1);
                first = (uint32)sub_800C6D4C(r_s32(0x8014BAE4), 192);
                second = (uint32)sub_800C6D4C(r_s32(0x8014BAE8), 192);
                third = (uint32)sub_800C6D4C(r_s32(0x8014BAEC), 192);
                position[0] = r_u32(0x8014BC00) - first;
                a = r_u32(0x8014BC04);
                b = r_u32(0x8014BC08);
                position[1] = a - second;
                position[2] = b - third;
                return sf_effect_burst_native(-1, position, 4096, 1);
            }
            value = r_u8(actor);
            if (value & 0x80)
                return value | 0x80;
            w_u8(actor, value | 0x80);
            actor = r_u32(0x8014BA80);
            controller = r_u32(0x8011699C);
            w_u32(actor + 4, 4);
            if (controller)
            {
                if (!(r_u32(controller + 24) & 2))
                    sub_80017ED8(1, -1, 0);
                controller = r_u32(0x8011699C);
                w_u32(controller + 16, r_u32(controller + 16) | 2);
            }
            return sub_80017698(0);
        case 41:
            y = r_u32(0x8014BC04);
            z = r_u32(0x8014BC08);
            x = r_u32(0x8014BC00);
            a = r_u32(0x8014BC00);
            b = r_u32(0x8014BC04);
            c = r_u32(0x8014BC08);
            w_u32(0x8014BAC4, a);
            w_u32(0x8014BAC8, b);
            w_u32(0x8014BACC, c);
            d = r_u32(0x8014BC0C);
            w_u32(0x8014BAD0, d);
            target = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            w_u32(target, (x & 0xFFFF) | ((y & 0xFFFF) << 16));
            target = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            w_u16(target, z);
            return z & 0xFFFF;
        case 42:
            value = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            x = (uint32)(sint32)(restore ? (sint16)(uint16)sf_event_restore_read_native(restore, 0, 2) : r_s16(value));
            value = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            y = (uint32)(sint32)(restore ? (sint16)(uint16)sf_event_restore_read_native(restore, 2, 2) : r_s16(value + 2));
            z = restore ? sf_event_restore_read_native(restore, 0, 2) : r_u16((local_event ? (uint32)local_event->payload[1] : r_u32(event + 16)));
            w_u32(0x8014BC00, x);
            w_u32(0x8014BC04, y);
            w_u32(0x8014BC08, (sint32)(sint16)z);
            actor = r_u32(0x8014BA80);
            a = r_u32(0x8014BC00);
            b = r_u32(0x8014BC04);
            c = r_u32(0x8014BC08);
            w_u32(0x8014BAC4, a);
            w_u32(0x8014BAC8, b);
            w_u32(0x8014BACC, c);
            d = r_u32(0x8014BC0C);
            w_u32(0x8014BAD0, d);
            value = r_u32(actor + 12);
            a = r_u32(0x8014BC00);
            b = r_u32(0x8014BC04);
            c = r_u32(0x8014BC08);
            d = r_u32(0x8014BC0C);
            w_u32(value + 64, a);
            w_u32(value + 68, b);
            w_u32(value + 72, c);
            w_u32(value + 76, d);
            actor = r_u32(0x80116B9C);
            x = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
            w_u32(0x8014BAD4, x);
            y = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
            w_u32(0x8014BAD8, y);
            value = r_u32(actor + 8);
            a = r_u32(0x8014BC04);
            value = r_u32(value + 12);
            z = r_u32(value + 28);
            w_u32(0x8014BAD8, 0u - y);
            position[0] = x;
            w_u32(0x8014BADC, z);
            position[1] = a;
            position[2] = z;
            sf_chopper_batch_30.sub_80146A78(position);
            w_u32(0x8014BBF4, 2);
            w_u8(0x8014AFD3, 1);
            w_u8(0x8014BBFC, 1);
            return 1;
        default:
            return 0x8014AC54;
    }
}

uint32 sub_8014A738(uint32 event)
{
    FUNCTION_MARKER(0x8014A738, "FULL.CHOPPER.OVL");
    return sf_event_chopper_8014A738_values(event, NULL, NULL);
}

uint32 sf_event_chopper_8014A738_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_chopper_8014A738_values(0, event, restore);
}
