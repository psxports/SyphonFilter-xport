#include "psx.h"
#include "xport.h"
#include "batch.h"

static uint32 sf_actor_health_event_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    uint16 kind = (local_event ? local_event->kind : r_u16(event));
    uint32 table = r_u32(0x80115CCC);
    uint32 actor = r_u32(table + 76 * owner + 52);
    uint32 body, flags;
    switch (kind)
    {
        case 2:
            return sub_801502F0(actor);
        case 5:
            sub_80073DF8(actor);
            sub_80048A70(actor);
            sub_80029FD4(0x8010B714, 0, 15, actor);
            flags = r_u8(actor) & 0xBF;
            w_u8(actor, (uint8)flags);
            return flags;
        case 6:
            sub_80073CD8(actor, 1, 0, 0);
            flags = r_u8(actor) & 0x7F;
            w_u8(actor, (uint8)flags);
            sub_800489F8(actor);
            body = r_u32(actor + 12);
            w_u32(body + 224, 0);
            w_u32(body + 228, 0);
            w_u32(body + 232, 0x2AAAAA);
            // define the originally unproduced fourth word
            w_u32(body + 236, 0);
            sub_80029F74(0x8010B714, 0, 15, actor);
            flags = r_u8(actor) | 0x40;
            w_u8(actor, (uint8)flags);
            return flags;
        default:
            return kind < 6 ? 2 : 6;
    }
}

uint32 sub_8002CE64(uint32 event)
{
    FUNCTION_MARKER(0x8002CE64, "SCUS_942.40");
    return sf_actor_health_event_values(event, NULL, NULL);
}

uint32 sf_actor_health_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_actor_health_event_values(0, event, restore);
}
