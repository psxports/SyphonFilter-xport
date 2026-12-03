#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

static uint32 sf_event_park2_80147004_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 event = (local_event ? local_event->kind : r_u16(event_address));
    uint32 actor, state, model, value, previous, current;
    switch (event)
    {
        case 2:
        {
            uint32 definition[8];
            sub_8014C94C((sint16)(local_event ? (uint16)(uint32)local_event->owner : r_u16(event_address + 8)), 0x80127DC0);
            value = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8));
            actor = r_u32(r_u32(0x80115CCC) + 76 * value + 52);
            model = r_u32(actor + 8);
            w_u32(0x8014A3FC, actor);
            sub_800CBA34(model, 151);
            state = sub_800DE414(88);
            actor = r_u32(0x8014A3FC);
            w_u32(actor + 28, state);
            if (!state)
            {
                sub_800DDC34(1, 0, 0x80146824, 671);
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF: PARK2 event requires actor state\n"));
                abort();
            }
            sub_8005805C(r_u32(0x8014A3FC));
            sf_park2_batch_63.sub_80146E44(r_u32(0x8014A3FC), 2);
            actor = r_u32(0x8014A3FC);
            if (!sf_level_transform_native(r_s16(actor + 2), definition))
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF: PARK2 event requires actor definition\n"));
                abort();
            }
            actor = r_u32(0x8014A3FC);
            state = r_u32(actor + 28);
            w_u16(state + 50, definition[6]);
            w_u8(actor + 32, r_u8(actor + 32) | 0x40);
            w_u32(0x8014A3F0, 0);
            w_u32(0x8014A3F4, 180);
            w_u32(0x8014A3F8, 0);
            sf_park2_batch_63.sub_80147630();
            actor = r_u32(0x8014A3FC);
            w_u16(r_u32(actor + 24) + 8, 0x7FFF);
            value = (sint32)r_s16(actor + 2);
            w_u32(0x8014A3E4, 0);
            sub_80028F3C(value, 5);
            value = r_u16(r_u32(0x8014A3FC) + 2);
            w_u32(0x8014A400, 0);
            w_u16(0x80116AAE, value);
            break;
        }
        case 5:
            sub_80065FA0(r_u16(r_u32(0x8014A3FC) + 2));
            break;
        case 6:
        {
            sub_800659B8(r_u16(r_u32(0x8014A3FC) + 2));
            if (!r_u32(0x8014A3E4))
            {
                uint32 index = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8));
                sint32 scan = (sint32)(index - 1);
                if (scan >= 0)
                {
                    uint32 table = r_u32(0x80115CCC);
                    uint32 row = table + 76 * (uint32)scan;
                    do
                    {
                        uint32 other = r_u32(row + 52);
                        sint32 identity = r_s16(other + 2);
                        uint32 parent = r_u32(table + 76 * (uint32)identity + 48);
                        --scan;
                        if (parent == index)
                        {
                            uint32 source = r_u32(r_u32(r_u32(0x8014A3FC) + 8) + 24);
                            model = r_u32(other + 8);
                            value = r_u32(source + 52);
                            w_u32(model + 12, value);
                            w_u32(r_u32(other + 8) + 24, 0);
                            w_u8(r_u32(other + 8) + 9, 17);
                            actor = r_u32(0x8014A3FC);
                            model = r_u32(other + 8);
                            value = r_u32(actor + 8);
                            w_u32(model + 24, value);
                            break;
                        }
                        row -= 76;
                    } while (scan >= 0);
                }
                w_u32(0x8014A3E4, 1);
            }
            break;
        }
        case 10:
            actor = r_u32(0x8014A3FC);
            if (!(r_u8(actor + 35) & 2))
                sub_8006075C(actor);
            state = r_u32(actor + 28);
            w_u32(state + 32, r_u32(state + 32) & 0xFFFEFFFF);
            sub_80147A8C();
            if ((uint8)sf_park2_batch_257.sub_80146F18())
            {
                state = r_u32(r_u32(0x8014A3FC) + 28);
                sf_park2_8014844C(state + 16);
                if (r_u32(0x8014A400) == 2)
                    sub_8006CD10(0x80148F24, r_u32(0x8014A3FC), 2);
                else
                {
                    previous = (uint8)sub_8006C180();
                    if (previous != 0)
                        previous = sub_8006C7CC();
                    sub_8006CD10(0x80148ED8, r_u32(0x8014A3FC), previous);
                    value = r_u32(0x80116A88);
                    value += r_u32(0x80148F6C);
                    w_u32(0x80148F68, value);
                }
                state = r_u32(r_u32(0x8014A3FC) + 28);
                w_u32(0x8014A400, 2);
                w_u32(state + 32, r_u32(state + 32) | 0x80000);
            }
            else
            {
                actor = r_u32(0x8014A3FC);
                state = r_u32(actor + 28);
                w_u32(state + 32, r_u32(state + 32) & 0xFFF7FFFF);
                model = r_u32(actor + 20);
                value = r_u32(0x80116AB0);
                if (r_s16(model) == value && r_s16(r_u32(r_u32(0x80116B9C) + 24) + 8) > 0)
                {
                    if (r_u32(model + 4) & 2)
                    {
                        w_u32(0x8014A3F0, 0);
                        sub_8006CD10(0x80148F24, actor, 2);
                        w_u32(0x8014A400, 1);
                        value = r_u32(0x80148F20) >> 1;
                        value += r_u32(0x80116A88);
                        w_u32(0x80148F1C, value);
                    }
                    else
                    {
                        value = r_u32(0x8014A3F0) + 1;
                        w_u32(0x8014A3F0, value);
                        if ((sint32)value >= 101)
                        {
                            w_u32(0x8014A3F0, 0);
                            sub_8006CD10(0x80148F70, actor, 0);
                        }
                        w_u32(0x8014A400, 0);
                    }
                }
                if (r_u32(0x8014A648))
                {
                    sub_800CD68C(0x8014A648);
                    sub_8006BE10(0, 18);
                    sub_8006BC98(0, 19, r_u32(0x8014A3FC), 0);
                }
            }
            break;
        case 13:
        case 32:
            sub_80061410(r_u32(0x8014A3FC));
            break;
        case 41:
        case 42:
            return 0x80147614;
    }
    current = r_u32(0x80116938);
    previous = r_u32(0x8014A3F8);
    if (current != previous)
        w_u32(0x8014A3F8, current);
    return previous;
}

uint32 sf_park2_80147004(uint32 event_address)
{
    FUNCTION_MARKER(0x80147004, "FULL.PARK2.OVL");
    return sf_event_park2_80147004_values(event_address, NULL, NULL);
}

uint32 sf_event_park2_80147004_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_park2_80147004_values(0, event, restore);
}
