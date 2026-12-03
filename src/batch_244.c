#include "batch.h"

static void sf_event_8002B820_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8u));
    uint32 kind = (local_event ? local_event->kind : r_u16(event_address));
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * owner + 52u);
    switch (kind)
    {
        case 2:
            sub_8014FCA0(actor);
            break;
        case 5:
            sub_80029FD4(0x8010B6D4u, 0, 31, actor);
            if (r_s16(r_u32(actor + 24u) + 8u) > 0)
            {
                sub_80073DD8((sint32)actor);
                w_u8(actor, r_u8(actor) & 0xBFu);
            }
            break;
        case 6:
            if (r_s16(r_u32(actor + 24u) + 8u) > 0)
            {
                sub_80073D88((sint32)actor, 1, 0, 0, 1);
                w_u8(actor, (r_u8(actor) & 0x7Fu) | 0x40u);
                sub_80029F74(0x8010B6D4u, 0u, 31u, actor);
            }
            break;
        case 26:
            if (r_s16(r_u32(actor + 24u) + 8u) > 0)
            {
                uint32 player = r_u32(0x80116B9Cu);
                if (r_s16(r_u32(player + 24u) + 8u) > 0)
                {
                    sub_8002DDBC(player);
                    player = r_u32(0x80116B9Cu);
                    sub_8006A330(player, actor, 89u);
                }
            }
            break;
        case 42:
            if (r_s16(r_u32(actor + 24u) + 8u) > 0)
                break;
        case 20:
        case 21:
        {
            uint32 model = r_u32(actor + 8u);
            uint32 state;
            if (r_u8(model + 10u) & 8u)
                sub_800D8F60(model);
            else
                w_u8(actor + 35u, r_u8(actor + 35u) | 2u);
            state = r_u32(actor + 24u);
            w_u16(state + 8u, 0xFFFFu);
        }
        break;
        default:
            break;
    }
}

void sub_8002B820(uint32 event_address)
{
    FUNCTION_MARKER(0x8002B820, "SCUS_942.40");
    sf_event_8002B820_values(event_address, NULL, NULL);
}

void sf_event_8002B820_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_event_8002B820_values(0, event, restore);
}
