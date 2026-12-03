#include "game_draft.h"
#include "batch.h"

static uint32 sf_event_cave_8014960C_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 index = (local_event ? (uint32)local_event->owner : r_u32(event + 8u));
    uint16 kind = (local_event ? local_event->kind : r_u16(event));
    uint32 record = r_u32(0x80115CCCu) + index * 76u;
    uint32 actor = r_u32(record + 52u);
    uint32 selector = (uint32)kind - 2u;
    sint32 position[3];

    if (selector >= 41u)
        return selector << 2;
    switch (kind)
    {
        case 2:
        {
            sint16 identity = r_s16(actor + 2u);
            uint8 flags;
            uint32 model;

            w_u8(actor + 34u, 0);
            sf_init_shared.sub_8014C94C(identity, 0);
            sf_init_shared.sub_8015389C(actor, 1);
            if (r_u32(actor + 12u))
                flags = r_u8(actor + 1u) | 0x80u;
            else
                flags = r_u8(actor + 1u) & 0x7Fu;
            w_u8(actor + 1u, flags);
            model = r_u32(actor + 8u);
            w_u8(actor + 34u, 6);
            w_u8(model + 9u, 64);
            flags = r_u8(actor + 1u);
            w_u32(actor + 4u, 0);
            w_u8(actor + 1u, flags & 0xF8u);
            sf_path_position_native(actor, 0, position);
            sf_actor_position_setup_native(actor, position);
            sub_800223E0(actor, 8192, 1);
            return sub_8006E0D8(actor, r_s32(r_u32(actor + 12u) + 4u), 819, 2048, 2048, 819);
        }
        case 5:
            sub_80073DF8(actor);
            return sub_80073DD8(actor);
        case 6:
            sub_80073CD8(actor, 1, 0, 0);
            return sub_80073D88(actor, 1, 0, 1, 1);
        case 10:
        {
            uint32 state = r_u32(actor + 12u);
            uint32 finished = 0;
            uint32 tick;

            if (!state)
                return 0x80149670u;
            tick = r_u32(0x80116A88u);
            if (r_u32(actor + 4u) < tick)
            {
                uint8 flags = r_u8(actor + 1u);
                uint32 phase = flags & 7u;
                if (!phase)
                {
                    w_u8(actor + 1u, (flags & 0xF8u) | 2u);
                    sf_path_position_native(actor, 1, position);
                    sub_800489F8(actor);
                    w_u32(r_u32(actor + 12u) + 300u, position[1]);
                }
                else if (phase == 2)
                {
                    uint32 ready = 0;
                    if ((r_u8(state + 264u) && (r_u32(state + 404u) & 0x100000u)) || !r_u8(state + 257u))
                    {
                        ready = r_u32(state + 32u) + 8192u < 16385u && r_u32(state + 36u) + 8192u < 16385u && r_u32(state + 40u) + 8192u < 16385u;
                    }
                    if (!ready)
                        sub_8006BFF0(0, 24, actor, -1, -1);
                    else
                    {
                        uint16 counter;
                        uint32 effect_position[3];

                        w_u8(actor + 1u, (r_u8(actor + 1u) & 0xF8u) | 4u);
                        sub_80048A70(actor);
                        sub_80022AA8(actor, 1);
                        counter = r_u16(0x80149E3Cu) + 1u;
                        w_u16(0x80149E3Cu, counter);
                        finished = 1;
                        if (counter & 2u)
                        {
                            sub_8006BC98(0, 0, actor, 0);
                            effect_position[0] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 20u);
                            effect_position[1] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
                            effect_position[2] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 28u);
                            effect_position[1] = 0u - effect_position[1];
                            sf_effect_burst_native(-1, effect_position, 4096, 1);
                        }
                        else
                            sub_8006BC98(0, 1, actor, 0);
                        if (r_s16(0x80149E38u) == r_s16(0x80149E3Cu))
                        {
                            uint32 model;
                            effect_position[0] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 20u);
                            effect_position[1] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
                            model = r_u32(actor + 8u);
                            w_u16(0x80149E3Cu, 0);
                            model = r_u32(model + 12u);
                            w_u16(0x80149E38u, 1);
                            effect_position[2] = r_u32(model + 28u);
                            effect_position[1] = 0u - effect_position[1];
                            sf_effect_burst_native(-1, effect_position, 4096, 1);
                            sub_800208CC(0x80149DF4u);
                            sub_8006BE10(0, 24);
                        }
                    }
                }
            }
            if (!finished)
            {
                sint16 identity = r_s16(actor + 2u);
                return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
            }
            return finished;
        }
        case 18:
        case 20:
        {
            uint32 health = r_u32(actor + 24u);
            uint32 objects;
            uint32 link;
            uint32 delay = 10;

            if (r_s16(health + 8u) <= 0)
                return 0xFFFFFFFFu;
            w_u16(health + 8u, 0xFFFF);
            index = (sint32)r_s16(actor + 2u);
            objects = r_u32(0x80115CCCu);
            link = r_u32(objects + index * 76u + 48u);
            while (link != 0xFFFFFFFFu)
            {
                uint32 linked_actor = r_u32(objects + link * 76u + 52u);
                w_u16(r_u32(linked_actor + 24u) + 8u, 0xFFFF);
                index = (sint32)r_s16(linked_actor + 2u);
                link = r_u32(objects + index * 76u + 48u);
            }
            sub_80020724(0x80149DF4u, -1, 1, 0x80149D68u, 0, 0, 0);
            if (r_u8(actor + 1u) & 0x80u)
                delay = sub_80022940(actor);
            return sub_80016834(0x80147060u, delay, actor, delay);
        }
        case 26:
        {
            uint32 result = r_u8(actor + 1u) & 7u;
            uint32 player;
            sint32 health;
            if (result != 2)
                return result;
            player = r_u32(0x80116B9Cu);
            health = r_s16(r_u32(player + 24u) + 8u);
            if (health <= 0)
                return health;
            return sub_8006A330(player, actor, 15);
        }
        case 42:
        {
            sint32 health = r_s16(r_u32(actor + 24u) + 8u);
            uint32 last;
            uint32 model;
            if (health > 0)
                return health;
            last = sub_80022994(actor);
            sf_path_position_native(actor, last - 1u, position);
            model = r_u32(r_u32(actor + 8u) + 12u);
            return sf_model_translation_native(model, 0, position);
        }
        default:
            return 0x80149C1Cu;
    }
}

static uint32 sub_8014960C(uint32 event)
{
    FUNCTION_MARKER(0x8014960C, "FULL.CAVE.OVL");
    return sf_event_cave_8014960C_values(event, NULL, NULL);
}

uint32 sf_event_cave_8014960C_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_cave_8014960C_values(0, event, restore);
}

const SF_CAVE_BATCH_29 sf_cave_batch_29 = {sub_8014960C};
