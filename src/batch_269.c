#include "batch.h"

/* full WHOUSE original and audit: whouse-motion-event-audit.json */
static uint32 sf_event_whouse_80147E68_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 identity = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    uint32 code = (local_event ? local_event->kind : r_u16(event));
    uint32 row = r_u32(0x80115CCC) + 76 * identity;
    uint32 actor = r_u32(row + 52);
    uint32 body, flags, value, pointer, other, count, transform;
    sint16 actor_index;
    switch (code)
    {
        case 2:
            actor_index = r_s16(actor + 2);
            w_u8(actor + 34, 0);
            sf_init_shared.sub_8014C94C(actor_index, 0);
            sf_init_shared.sub_8015389C(actor, 1);
            body = r_u32(actor + 12);
            flags = r_u8(actor + 1);
            w_u8(actor + 1, body != 0 ? flags | 128 : flags & 127);
            flags = r_u8(actor + 1);
            pointer = r_u32(actor + 8);
            w_u8(actor, 0);
            w_u8(actor + 1, flags & 0xF8);
            w_u8(pointer + 9, 64);
            sub_80048884(actor, 0, 0, 0, 0);
            sub_800223E0(actor, 8192, 1);
            body = r_u32(actor + 12);
            sub_8006E0D8(actor, r_s32(body + 4), 1638, 2048, 1, 3072);
            w_u32(0x801485FC, 0);
            w_u32(0x80148600, 31);
            return 31;
        case 5:
            return sub_80073DD8(actor);
        case 6:
            if ((r_u8(actor + 1) & 7) < 2)
            {
                w_u8(actor, 0);
                w_u32(actor + 4, r_u32(0x80116A88));
            }
            return sub_80073D88(actor, 1, 0, 1, 1);
        case 10:
            body = r_u32(actor + 12);
            if (body == 0)
                return 0x80147ECC;
            flags = r_u8(actor + 1) & 7;
            if (flags == 1)
            {
                uint32 tick = r_u8(actor);
                uint32 mode = r_u8(actor + 1);
                sint32 duration = 13;
                w_u8(actor, tick + 1);
                if ((mode & 128) != 0)
                {
                    sint32 length = sub_80022940(actor);
                    uint64 converted = sub_800FEFE4(length);
                    duration = __fixdfsi(psx_double_value(converted));
                }
                tick = r_u8(actor);
                if ((sint32)tick >= duration)
                {
                    sint32 position[3];
                    flags = r_u8(actor + 1);
                    w_u8(actor + 1, (flags & 0xF8) | 2);
                    body = r_u32(actor + 12);
                    value = r_u32(body + 240);
                    w_u32(body + 240, value);
                    body = r_u32(actor + 12);
                    value = r_u32(body + 244);
                    w_u32(body + 244, value);
                    body = r_u32(actor + 12);
                    value = r_u32(body + 248);
                    w_u32(body + 248, value + 93206);
                    sf_path_position_native(actor, 1, position);
                    body = r_u32(actor + 12);
                    w_u32(actor + 4, position[1]);
                    w_u32(body + 300, position[1]);
                }
                else if ((tick & 1) != 0)
                {
                    uint32 impulse = (tick & 2) != 0 ? 0xFFFB05B1 : 326223;
                    body = r_u32(actor + 12);
                    value = r_u32(body + 240);
                    w_u32(body + 240, value);
                    body = r_u32(actor + 12);
                    value = r_u32(body + 244);
                    w_u32(body + 244, value);
                    body = r_u32(actor + 12);
                    value = r_u32(body + 248);
                    w_u32(body + 248, value + impulse);
                }
            }
            else
            {
                uint32 in_second_phase = 0;
                if (flags == 2)
                {
                    uint32 limit = r_u32(body + 300);
                    sint32 current = r_s32(body + 4);
                    in_second_phase = current < (sint32)(limit + 75);
                }
                if (in_second_phase != 0)
                {
                    uint32 position[4], movement[4];
                    position[0] = r_u32(body + 48);
                    position[1] = r_u32(body + 52);
                    position[2] = r_u32(body + 56);
                    position[3] = r_u32(body + 60);
                    body = r_u32(actor + 12);
                    movement[0] = r_u32(body + 176);
                    movement[1] = r_u32(body + 180);
                    movement[2] = r_u32(body + 184);
                    movement[3] = r_u32(body + 188);
                    if (position[1] < 10001 && movement[2] == 0)
                    {
                        flags = r_u8(actor + 1);
                        w_u8(actor + 1, (flags & 0xF8) | 3);
                        body = r_u32(actor + 12);
                        value = r_u32(body + 240);
                        w_u32(body + 240, value);
                        body = r_u32(actor + 12);
                        value = r_u32(body + 244);
                        w_u32(body + 244, value);
                        body = r_u32(actor + 12);
                        count = r_u32(0x801485FC) - 1;
                        value = r_u32(body + 248);
                        w_u32(0x801485FC, count);
                        w_u32(body + 248, value + 0xFFF1C71D);
                        if ((sint32)count <= 0)
                            w_u32(0x801485FC, 0);
                        sub_8006BC98(0, 1, actor, 0);
                    }
                }
                else if ((r_u8(actor + 1) & 7) == 3)
                {
                    uint32 ready = 0;
                    body = r_u32(actor + 12);
                    if ((r_u8(body + 264) != 0 && (r_u32(body + 404) & 0x100000) != 0) || r_u8(body + 257) == 0)
                    {
                        if (r_u32(body + 32) + 8192 < 16385 && r_u32(body + 36) + 8192 < 16385 && r_u32(body + 40) + 8192 < 16385)
                            ready = 1;
                    }
                    if (ready != 0)
                    {
                        pointer = r_u32(r_u32(actor + 8) + 12);
                        w_u16(pointer + 2, 0);
                        w_u16(pointer + 14, 0);
                        w_u16(pointer + 6, 0);
                        w_u16(pointer + 10, 0);
                        sub_800EA514(pointer, pointer);
                        flags = r_u8(actor + 1);
                        w_u8(actor + 1, (flags & 0xF8) | 4);
                        sub_80048A70(actor);
                        return 1;
                    }
                }
            }
            actor_index = r_s16(actor + 2);
            return sub_80015364(10, 4, actor_index, actor_index, 0, 0, 0, 0);
        case 26:
            flags = r_u8(actor + 1) & 7;
            if (flags != 0)
                return flags;
            flags = r_u8(actor + 1);
            w_u8(actor, 0);
            w_u8(actor + 1, (flags & 0xF8) | 1);
            sub_800489F8(actor);
            actor_index = r_s16(actor + 2);
            sub_80015364(10, 4, actor_index, actor_index, 0, 0, 0, 0);
            sub_8006BC98(0, r_u32(0x80148600), actor, 0);
            value = r_u32(0x80148600);
            w_u32(0x80148600, (sint32)value < 37 ? value + 1 : 31);
            transform = r_u32(r_u32(actor + 8) + 12);
            sub_80020724(0x801485B8, 20, 1, 0x80148568, transform, 0, transform);
            count = r_u32(0x801485FC) + 1;
            w_u32(0x801485FC, count);
            return count;
        default:
            other = code - 2;
            if (other < 25)
                return 0x80148484;
            return other << 2;
    }
}

static uint32 sub_80147E68(uint32 event)
{
    FUNCTION_MARKER(0x80147E68, "FULL.WHOUSE.OVL");
    return sf_event_whouse_80147E68_values(event, NULL, NULL);
}

uint32 sf_event_whouse_80147E68_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_whouse_80147E68_values(0, event, restore);
}

const SF_WHOUSE_BATCH_269 sf_whouse_batch_269 = {sub_80147E68};
