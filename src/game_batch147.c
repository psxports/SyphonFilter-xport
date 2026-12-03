#include "game_draft.h"
#include "batch.h"

static uint32 sf_character_effect_tick_native(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore);

uint32 sub_8014F344(uint32 entity, sint32 type)
{
    uint32 model, value, table;
    sint16 identity;
    FUNCTION_MARKER(0x8014F344, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 0);
    sub_8014C94C(identity, 0);
    model = r_u32(entity + 8);
    w_u8(model + 8, r_u8(model + 8) | 8);
    if (type == 117)
    {
        identity = r_s16(entity + 2);
        table = r_u32(0x80115CCC);
        value = r_u32(table + 76 * (uint32)identity + 40);
        if (!value)
            value = 1;
        w_u8(entity + 1, value);
        return value;
    }
    if (type == 54)
        return sub_8015389C(entity, 1);
    return 54;
}

static void sf_event_8002AB34_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8u));
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * owner + 52u);
    sint32 identity = r_s16(actor + 2u);
    sint32 type = 666;
    uint32 kind;
    if (identity != 666)
    {
        uint32 definition = r_u32(objects + 76u * (uint32)identity);
        uint32 types = r_u32(0x80116B98u);
        type = r_s16(types + 20u * definition);
    }
    kind = (local_event ? local_event->kind : r_u16(event_address));
    switch (kind)
    {
        case 2:
            sub_8014F344(actor, type);
            break;
        case 5:
            w_u8(actor, r_u8(actor) & 0xBFu);
            if (type == 117)
            {
                uint32 count = r_u32(0x80116640u) - 1u;
                w_u32(0x80116640u, count);
                if ((sint32)count <= 0)
                {
                    sub_800220D4(0u);
                    w_u32(0x80116640u, 0u);
                }
            }
            else
                sub_80050078(r_s16(actor + 2u));
            break;
        case 6:
            w_u8(actor, r_u8(actor) | 0x40u);
            if (type == 117)
            {
                uint32 count = r_u32(0x80116640u);
                if (!count)
                {
                    sub_800220D4(r_u8(actor + 1u));
                    count = r_u32(0x80116640u);
                }
                w_u32(0x80116640u, count + 1u);
            }
            else
            {
                uint32 position[3];
                uint32 node = r_u32(r_u32(actor + 8u) + 12u);
                position[0] = r_u32(node + 20u);
                node = r_u32(r_u32(actor + 8u) + 12u);
                position[1] = r_u32(node + 24u);
                node = r_u32(r_u32(actor + 8u) + 12u);
                position[2] = r_u32(node + 28u);
                position[1] = 0u - position[1];
                if (type == 54)
                    sf_effect_impact_native(r_s16(actor + 2u), position, 3072, 1);
                else if (type == 83)
                    sf_effect_impact_native(r_s16(actor + 2u), position, 4096, 2);
            }
            break;
        default:
            break;
    }
}

void sub_8002AB34(uint32 event_address)
{
    FUNCTION_MARKER(0x8002AB34, "SCUS_942.40");
    sf_event_8002AB34_values(event_address, NULL, NULL);
}

void sf_event_8002AB34_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_event_8002AB34_values(0, event, restore);
}

uint32 sub_8014F400(uint32 entity)
{
    sint16 identity;
    uint32 flags;
    FUNCTION_MARKER(0x8014F400, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 0);
    sub_8014C94C(identity, 0);
    flags = r_u8(entity) & 0xBF;
    w_u8(entity, flags);
    return flags;
}

static void sf_character_effect_event_core(uint32 event_address, uint32 *queued_result, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8u));
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * owner + 52u);
    sint32 identity = r_s16(actor + 2u);
    sint32 type = 666;
    uint32 kind;
    if (identity != 666)
    {
        uint32 definition = r_u32(objects + 76u * (uint32)identity);
        uint32 types = r_u32(0x80116B98u);
        type = r_s16(types + 20u * definition);
    }
    kind = (local_event ? local_event->kind : r_u16(event_address));
    if (queued_result && kind != 10)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: effect tick result requested for event %u\n", kind));
        abort();
    }
    switch (kind)
    {
        case 2:
            sub_8014F400(actor);
            break;
        case 5:
            w_u8(actor, r_u8(actor) & 0xBFu);
            sub_80029F34(1, actor);
            break;
        case 6:
            w_u8(actor, r_u8(actor) | 0x40u);
            sub_80029EF4(1, type == 47 ? 38u : 24u, actor);
            goto notify;
        case 10:
            if (!(r_u8(actor) & 0x40u))
            {
                if (queued_result)
                    *queued_result = 0;
                break;
            }
            {
                uint32 position[3];
                uint32 node = r_u32(r_u32(actor + 8u) + 12u);
                position[0] = r_u32(node + 20u);
                node = r_u32(r_u32(actor + 8u) + 12u);
                position[1] = r_u32(node + 24u);
                node = r_u32(r_u32(actor + 8u) + 12u);
                position[2] = r_u32(node + 28u);
                position[1] = 0u - position[1];
                if ((uint32)randPSX() & 1u)
                {
                    uint32 phase = r_u32(0x80116A88u);
                    sint32 effect = r_s32(0x8010B754u + 4u * ((phase ^ 1u) & 1u));
                    sf_impact_particle_native(position, 16, effect);
                }
            }
        notify:
            identity = r_s16(actor + 2u);
            {
                uint32 queued = sub_80015364(10u, 4u, identity, identity, 0, 0, 0, 0);
                if (queued_result)
                    *queued_result = queued;
            }
            break;
        case 41:
        {
            uint32 output = (local_event ? (uint32)local_event->payload[0] : r_u32(event_address + 12u));
            uint32 value = r_u32(actor + 4u);
            w_u32(output, value);
        }
        break;
        case 42:
        {
            uint32 input = (local_event ? (uint32)local_event->payload[0] : r_u32(event_address + 12u));
            uint32 value = restore ? sf_event_restore_read_native(restore, 0, 4) : r_u32(input);
            w_u32(actor + 4u, value);
        }
        break;
        default:
            break;
    }
}

void sub_8002AD54(uint32 event_address)
{
    FUNCTION_MARKER(0x8002AD54u, "SCUS_942.40");
    sf_character_effect_event_core(event_address, NULL, NULL, NULL);
}

static uint32 sf_character_effect_tick_native(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 queued;
    sf_character_effect_event_core(event_address, &queued, local_event, restore);
    return queued;
}

uint32 sub_8015037C(uint32 entity, sint32 type)
{
    uint32 model, flags, state;
    sint16 identity;
    FUNCTION_MARKER(0x8015037C, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 14);
    sub_8014C94C(identity, 0);
    if ((uint32)type - 121 < 2 || (uint32)type - 123 < 2)
    {
        model = r_u32(entity + 8);
        w_u32(model + 24, 0);
        model = r_u32(entity + 8);
        w_u8(model + 9, 16);
    }
    else
    {
        model = r_u32(entity + 8);
        w_u8(model + 9, 64);
    }
    model = r_u32(entity + 8);
    w_u8(model + 11, r_u8(model + 11) | 1);
    flags = r_u8(entity);
    w_u8(entity, flags & 0x9F);
    if (type == 28 || type == 122)
        w_u8(entity, r_u8(entity) | 0x10);
    else
        w_u8(entity, flags & 0x8F);
    if (type != 58)
    {
        flags = r_u8(entity + 32);
        state = r_u32(entity + 24);
        w_u8(entity + 32, flags | 0x80);
        w_u16(state + 6, 0x7FFF);
        w_u16(state + 8, 0x7FFF);
    }
    if (!(type == 28 || type == 122 || type == 36 || type == 123 || type == 121 || type == 124 || type == 106))
        sub_80032784(entity, 0x8012C8B0, 0, 0);
    sub_8014E748(entity, 32, 32, 16);
    if (type == 65 || type == 106 || type == 58)
    {
        w_u32(entity + 4, 0xFFFFFFFF);
        return 0xFFFFFFFF;
    }
    return sub_8014EB54(entity);
}

static uint32 sf_character_action_event_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner, table, entity, definition, kind, flags, state, model, node, output, callback;
    uint32 position[3], decisions, other, keep, result, player;
    sint32 sibling;
    sint16 identity, type;
    owner = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8));
    table = r_u32(0x80115CCC);
    entity = r_u32(table + 76 * owner + 52);
    identity = r_s16(entity + 2);
    type = 666;
    if (identity != 666)
    {
        definition = r_u32(table + 76 * (uint32)identity);
        type = (sint16)r_u16(r_u32(0x80116B98) + 20 * definition);
    }
    kind = (local_event ? local_event->kind : r_u16(event_address));
    if (kind < 2 || kind > 42)
        return (kind - 2) << 2;
    switch (kind)
    {
        case 2:
            return sub_8015037C(entity, type);
        case 5:
            sub_80073DF8(entity);
            sub_80073DD8(entity);
            goto CHECK_TYPE_65;
        case 6:
            sub_80073CD8(entity, 1, 0, 1);
            sub_80073D88(entity, 1, 0, 1, 0);
            goto CHECK_TYPE_65;
        case 10:
        CHECK_TYPE_65:
            if (type == 65)
                return sf_character_effect_tick_native(event_address, local_event, restore);
            return (uint32)type;
        case 18:
            if (type == 65)
                return 65;
            flags = r_u8(entity) | 0x40;
            w_u8(entity, flags);
            if (flags & 0x20)
                return 0x20;
            identity = r_s16(entity + 2);
            player = r_u32(0x80116AB0);
            sub_80015364(20, 3, identity, player, 0, 0, 0, 0);
            return sub_8008C358(r_s16(entity + 2), 4);
        case 19:
            if (type == 65)
                return 65;
            flags = r_u8(entity);
            w_u8(entity, flags & 0xBF);
            if (flags & 0x20)
                return 0x20;
            identity = r_s16(entity + 2);
            player = r_u32(0x80116AB0);
            sub_80015364(25, 3, identity, player, 0, 0, 0, 0);
            return sub_8008C464(r_s16(entity + 2));
        case 21:
        case 27:
            flags = r_u8(entity);
            result = flags & 0xEF;
            if (flags & 0x10)
                w_u8(entity, result);
            return result;
        case 13:
            if (type == 28)
                return 122;
            if (type == 122)
                return 36;
            if (type == 36)
                return 123;
            if (type == 123)
                return 121;
            if (type == 121)
                return 124;
            if (type == 124)
                return 106;
            if (type == 106)
                return 58;
            if (type != 58)
                goto STATE_EVENT;
            other = (local_event ? (uint32)local_event->subject : r_u32(event_address + 4));
            player = r_u32(0x80116AB0);
            if (other != player)
                return player;
            sibling = r_s16(entity + 2);
            keep = 1;
            do
            {
                table = r_u32(0x80115CCC);
                sibling = r_s32(table + 76 * (uint32)sibling + 48);
                if (sibling == -1)
                    break;
                other = r_u32(table + 76 * (uint32)sibling + 52);
                if (other)
                {
                    state = r_u8(other + 34);
                    if (state == 4)
                        keep = 0;
                    else if (state == 9)
                    {
                        model = r_u32(other + 8);
                        if (r_u8(model + 10) & 8)
                            sub_800D8F60(model);
                    }
                }
                sub_80015364(20, 3, r_s16(entity + 2), sibling, 0, 0, 0, 0);
            } while (keep);
            model = r_u32(entity + 8);
            if (r_u8(model + 10) & 8)
                return sub_800D8F60(model);
            result = r_u8(entity + 35) | 2;
            w_u8(entity + 35, result);
            return result;
        case 20:
        case 39:
        STATE_EVENT:
            flags = r_u8(entity);
            if (flags & 0x10)
                return sub_8008D56C(r_s16(entity + 2), type);
            if (flags & 0x20)
                return 0x20;
            w_u8(entity, flags | 0x20);
            if (type == 58)
                return 58;
            if (type < 59)
            {
                if (type < 27)
                    return 1;
                if (type >= 30 && type != 36)
                    return 36;
            }
            else if (type == 106)
            {
                other = (local_event ? (uint32)local_event->subject : r_u32(event_address + 4));
                player = r_u32(0x80116AB0);
                if (other == player)
                {
                    result = (flags | 0x20) & 0xDF;
                    w_u8(entity, result);
                    return result;
                }
            }
            else if (type >= 107)
            {
                if (type >= 125)
                    return 0;
                if (type < 121)
                    return 1;
            }
            else if (type != 65)
                return 65;
            other = sub_8002A634(r_s16(entity + 2), 99);
            identity = r_s16(other + 2);
            if (identity != r_s16(entity + 2) && (r_u32(0x80115FBC) & 0x00800000))
                sub_800453A4(23);
            node = r_u32(r_u32(entity + 8) + 12);
            position[0] = r_u32(node + 20);
            node = r_u32(r_u32(entity + 8) + 12);
            position[1] = r_u32(node + 24);
            node = r_u32(r_u32(entity + 8) + 12);
            position[2] = r_u32(node + 28);
            position[1] = 0 - position[1];
            state = r_u32(entity + 24);
            if (r_s16(state + 2) != 4)
                sub_8006BC98(0, 20, entity, 0);
            else if ((local_event ? local_event->kind : r_u16(event_address)) != 13)
            {
                result = sub_800EC8F4();
                sub_8006BC98(2, (result & 1) ? 33 : 34, entity, 0);
            }
            else
            {
                other = (local_event ? (uint32)local_event->subject : r_u32(event_address + 4));
                sub_8002DE00(entity);
            }
            decisions = type == 29 || type == 106 ? 1 : 3;
            callback = r_u32(0x8011639C);
            if (callback)
            {
                uint32 args[1];
                args[0] = r_s16(entity + 2);
                decisions = sf_draft_call(callback, 1, args);
            }
            if (r_u8(entity) & 0x40)
                sub_8008CA44(r_s16(entity + 2));
            if (decisions & 1)
                sub_8002A890(r_s16(entity + 2), 20, 3);
            if (decisions & 2)
            {
                if ((r_u8(entity) & 0x40) && type != 65)
                    sub_80016834(0x80091230, 20, entity, (uint32)type);
                if ((local_event ? local_event->kind : r_u16(event_address)) == 13)
                {
                    state = r_u32(entity + 24);
                    w_u16(state + 8, r_u16(state + 6));
                }
                w_u8(entity, r_u8(entity) & 0xDF);
            }
            model = r_u32(entity + 8);
            flags = r_u8(model + 10);
            result = flags ^ 4;
            if (flags & 8)
                w_u8(model + 10, result);
            return result;
        case 41:
            flags = (r_u8(entity + 35) >> 1) & 1;
            output = (local_event ? (uint32)local_event->payload[0] : r_u32(event_address + 12));
            w_u32(output, flags);
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event_address + 16));
            result = r_u8(entity);
            w_u16(output, result);
            return result;
        case 42:
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event_address + 16));
            flags = restore ? sf_event_restore_read_native(restore, 0, 2) : r_u16(output);
            w_u8(entity, flags);
            if (flags & 0x20)
            {
                model = r_u32(entity + 8);
                if (r_u8(model + 10) & 8)
                    sub_800D8F60(model);
            }
            output = (local_event ? (uint32)local_event->payload[0] : r_u32(event_address + 12));
            if (!(restore ? sf_event_restore_read_native(restore, 0, 4) : r_u32(output)))
                return 0;
            w_u8(entity + 35, r_u8(entity + 35) | 2);
            if (type != 58)
                return (uint32)type;
            sibling = r_s16(entity + 2);
            for (;;)
            {
                table = r_u32(0x80115CCC);
                sibling = r_s32(table + 76 * (uint32)sibling + 48);
                if (sibling == -1)
                    return (uint32)sibling << 2;
                other = r_u32(table + 76 * (uint32)sibling + 52);
                if (other)
                {
                    state = r_u8(other + 34);
                    if (state == 4)
                        return (uint32)sibling << 2;
                    if (state == 9)
                    {
                        model = r_u32(other + 8);
                        if (r_u8(model + 10) & 8)
                            sub_800D8F60(model);
                    }
                }
            }
        default:
            return 0x80091ACC;
    }
}

uint32 sub_800912A4(uint32 event_address)
{
    FUNCTION_MARKER(0x800912A4, "SCUS_942.40");
    return sf_character_action_event_values(event_address, NULL, NULL);
}

uint32 sf_character_action_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_character_action_event_values(0, event, restore);
}

uint32 sub_8014EED8(uint32 entity)
{
    uint32 table, type_table, sibling_word, row, other, definition;
    sint32 identity, sibling, type, count = 1;
    FUNCTION_MARKER(0x8014EED8, "FULL.INIT.OVL");
    table = r_u32(0x80115CCC);
    identity = r_s16(entity + 2);
    w_u32(entity + 4, 0xFFFFFFFF);
    sibling_word = r_u32(table + 76 * (uint32)identity + 48);
    sibling = (sint16)sibling_word;
    if (sibling == -1)
        return sibling;
    type_table = r_u32(0x80116B98);
    for (;;)
    {
        row = table + 76 * (uint32)sibling;
        other = r_u32(row + 52);
        type = 666;
        if (sibling != 666)
        {
            definition = r_u32(row);
            type = r_s16(type_table + 20 * definition);
        }
        if (type == 34)
        {
            w_u32(entity + 4, sibling);
            return sibling;
        }
        if (other && type != 6 && type != 73 && type != 113 && type != 118 && type != 62 && type != 10 && (uint32)type - 96 >= 2 && type != 84 && type != 7 && type != 59 && type != 126)
            return 126;
        ++count;
        if (count >= 3)
            return 0;
        table = r_u32(0x80115CCC);
        sibling_word = r_u32(table + 76 * (uint32)sibling + 48);
        sibling = (sint16)sibling_word;
        if (sibling == -1)
            return sibling_word << 16;
    }
}

uint32 sub_8008E22C(uint32 entity)
{
    uint32 node, maximum, minimum;
    FUNCTION_MARKER(0x8008E22C, "SCUS_942.40");
    node = r_u32(r_u32(entity + 8) + 16);
    maximum = r_u32(node + 16);
    minimum = r_u32(node);
    if ((sint32)(maximum - minimum) >= 225)
        return 1;
    maximum = r_u32(node + 24);
    minimum = r_u32(node + 8);
    return (sint32)(maximum - minimum) >= 225;
}

uint32 sub_8014F04C(uint32 entity, sint32 type)
{
    uint32 model, node, flags, secondary, cached_secondary, result;
    sint16 identity;
    FUNCTION_MARKER(0x8014F04C, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 9);
    sub_8014C94C(identity, 0);
    model = r_u32(entity + 8);
    w_u8(model + 9, 64);
    sub_8015389C(entity, 1);
    if (r_u32(entity + 12) != 0)
    {
        sub_80022AA8(entity, 0);
        w_u8(entity, r_u8(entity) | 0x40);
    }
    else
        w_u8(entity, r_u8(entity) & 0xBF);
    secondary = r_u8(entity + 1);
    flags = r_u8(entity);
    w_u8(entity + 1, secondary & 0xF8);
    w_u8(entity, flags & 0xD4);
    flags = r_u8(entity);
    w_u8(entity, type == 10 || (uint32)type - 96 < 2 || type == 84 ? flags | 0x10 : flags & 0xEF);
    if (type == 73 || type == 96 || type == 59 || type == 118 || type == 84 || type == 62)
    {
        w_u8(entity + 1, r_u8(entity + 1) | 0x80);
        if (type == 62)
        {
            secondary = r_u8(entity + 1);
            flags = r_u8(entity);
            w_u8(entity, flags & 0xFB);
            w_u8(entity + 1, secondary & 0xF8);
            sub_80048884(entity, 0, 0, 0, 0);
            sub_800223E0(entity, 0x2000, 1);
            sub_8006E0D8(entity, r_u32(r_u32(entity + 12) + 4), 0x666, 0x800, 1, 0xC00);
        }
    }
    else
    {
        flags = r_u8(entity + 32);
        secondary = r_u8(entity + 1);
        w_u8(entity + 32, flags | 0x80);
        w_u8(entity + 1, secondary & 0x7F);
        if (type == 126)
        {
            flags = r_u8(entity);
            model = r_u32(entity + 8);
            w_u8(entity, flags | 5);
            w_u8(model + 8, r_u8(model + 8) | 8);
        }
    }
    if (type == 113 || type == 118)
    {
        sub_80032784(entity, 0x8012C8B0, 0, 0);
        w_u8(entity + 32, r_u8(entity + 32) | 0x10);
    }
    model = r_u32(entity + 8);
    w_u8(model + 10, r_u8(model + 10) | 0x20);
    node = r_u32(r_u32(entity + 8) + 16);
    w_u32(node + 40, r_u32(node + 40) | 0x8000);
    cached_secondary = r_u8(entity + 1) & 0x80;
    w_u8(entity + 1, cached_secondary);
    if (type == 59 || type == 7)
        w_u8(entity + 1, cached_secondary);
    else
    {
        result = sub_8008E22C(entity);
        w_u8(entity + 1, cached_secondary | ((result & 0xFF) ? 15 : 6));
    }
    w_u32(entity + 4, 0xFFFFFFFF);
    if (type != 62)
        sub_8014EED8(entity);
    result = r_u32(entity) & 0x8040;
    if (result == 0x40)
    {
        flags = r_u8(entity);
        model = r_u32(entity + 8);
        w_u8(entity, flags | 0x80);
        result = r_u8(model + 11) | 8;
        w_u8(model + 11, result);
    }
    return result;
}

static uint32 sf_event_8008EDEC_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner, table, actor, row, types, code, flags, secondary, result, model, state, other;
    uint32 value, output, position[4], other_position[3], angles[3];
    sint32 identity, type, sibling, sibling_type, first_path[3], second_path[3];
    owner = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * owner + 52);
    identity = r_s16(actor + 2);
    type = 666;
    if (identity != 666)
    {
        row = r_u32(table + 76 * (uint32)identity);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * row);
    }
    code = (local_event ? local_event->kind : r_u16(event));
    if (code - 2 >= 41)
        return (code - 2) << 2;
    switch (code)
    {
        case 2:
            return sub_8014F04C(actor, type);
        case 5:
            if (!(r_u8(actor + 1) & 128))
                sub_80073DF8(actor);
            return sub_80073DD8(actor);
        case 6:
            if (!(r_u8(actor + 1) & 128))
                sub_80073CD8(actor, 1, 0, (r_u8(actor + 32) >> 4) & 1);
            return sub_80073D88(actor, 1, 0, 1, 1);
        case 10:
            result = r_u8(actor) & 16;
            if (result)
                return result;
            goto apply_type;
        case 13:
            result = r_s16(r_u32(actor + 24) + 8);
            if ((sint32)result > 0)
                return result;
            result = r_u8(actor + 32) & 16;
            if (!result)
                return result;
            model = r_u32(actor + 8);
            if (r_u8(model + 10) & 8)
            {
                sub_800D8F60(model);
                return sub_800CD1EC(actor);
            }
            w_u8(actor + 35, r_u8(actor + 35) | 2);
            return sub_8002A404(actor);
        case 18:
            flags = r_u8(actor);
            if (flags & 16)
                return sub_8008C358(r_s16(actor + 2), 3);
            if (flags & 32)
                return 97;
            if (type == 97 || type == 84)
                return 84;
            identity = r_s16(actor + 2);
            owner = r_u32(0x80116AB0);
            return sub_80015364(24, 3, identity, owner, 0, 0, 0, 0);
        case 19:
            flags = r_u8(actor);
            if (flags & 32)
                return flags & 16;
            if (flags & 16)
                return sub_8008C464(r_s16(actor + 2));
            if (type == 97 || type == 84)
                return 84;
            identity = r_s16(actor + 2);
            owner = r_u32(0x80116AB0);
            return sub_80015364(25, 3, identity, owner, 0, 0, 0, 0);
        case 20:
            flags = r_u8(actor);
            if ((flags & 8) && (type == 7 || type == 59))
                return 59;
            if (type == 97 || type == 84)
            {
                value = r_u8(actor + 35);
                w_u8(actor, flags & 0xEF);
                state = r_u32(actor + 24);
                w_u8(actor + 35, value | 2);
                w_u16(state + 8, 0xFFFF);
                return 0xFFFFFFFF;
            }
            goto activate;
        case 21:
        activate:
            flags = r_u8(actor);
            secondary = r_u8(actor + 1);
            w_u8(actor, flags | 8);
            if (!(secondary & 128))
                sub_8002A404(actor);
            if (type == 62)
                goto activate_group;
            sub_8008E3F0(actor);
            if (type == 126)
                sub_8008E3BC(actor);
            goto apply_type;
        case 24:
        activate_group:
            result = r_u8(actor) & 16;
            if (result)
                return result;
            sub_8008E3F0(actor);
            switch (type)
            {
                case 6:
                case 10:
                case 73:
                case 96:
                case 113:
                case 118:
                case 126:
                    sub_8008E280(actor, (local_event ? (uint32)local_event->subject : r_u32(event + 4)));
                    identity = r_s16(actor + 2);
                    table = r_u32(0x80115CCC);
                    sibling = r_s32(table + 76 * (uint32)identity + 48);
                    while (sibling != -1)
                    {
                        row = 76 * (uint32)sibling;
                        other = r_u32(table + row + 52);
                        if (other && r_u8(other + 34) == 9)
                        {
                            w_u8(other, r_u8(other) | 0x28);
                            sub_8008E280(other, (local_event ? (uint32)local_event->subject : r_u32(event + 4)));
                            if (!(r_u8(other + 1) & 128))
                                sub_8002A404(other);
                            if (type == 126)
                                sub_8008E3BC(actor);
                            sibling_type = 666;
                            if (sibling != 666)
                            {
                                value = r_u32(0x80115CCC);
                                value = r_u32(value + row);
                                types = r_u32(0x80116B98);
                                sibling_type = r_s16(types + 20 * value);
                            }
                            sub_8008E764(other, sibling_type);
                        }
                        table = r_u32(0x80115CCC);
                        sibling = r_s32(table + 76 * (uint32)sibling + 48);
                    }
                    break;
                case 62:
                    result = r_u8(actor) & 32;
                    if (result)
                        return result;
                    w_u8(actor + 1, (r_u8(actor + 1) & 0xF8) | 2);
                    sub_800489F8(actor);
                    state = r_u32(actor + 12);
                    w_u32(state + 240, r_u32(state + 240) + 279620);
                    state = r_u32(actor + 12);
                    w_u32(state + 244, r_u32(state + 244));
                    state = r_u32(actor + 12);
                    w_u32(state + 248, r_u32(state + 248));
                    sub_8006BC98(0, 27, actor, 0);
                    break;
                default:
                    break;
            }
            flags = r_u8(actor);
            secondary = r_u8(actor + 1);
            w_u8(actor, flags | 0x28);
            if (!(secondary & 128))
                sub_8002A404(actor);
            if ((local_event ? local_event->kind : r_u16(event)) == 24)
            {
                identity = r_s16(actor + 2);
                owner = r_u32(0x80116AB0);
                sub_80015364(25, 3, identity, owner, 0, 0, 0, 0);
            }
        apply_type:
            return sub_8008E764(actor, type);
        case 26:
            if ((r_u8(actor + 1) & 7) != 4)
            {
                identity = r_s16(actor + 2);
                owner = r_u32(0x80116AB0);
                sub_80015364(26, 4, identity, owner, 0, 0, 0, 0);
            }
            if (type == 126)
                return 126;
            result = r_u32(actor) & 0x8048;
            if (result != 0x48)
                return result;
            owner = (local_event ? (uint32)local_event->subject : r_u32(event + 4));
            table = r_u32(0x80115CCC);
            row = table + 76 * owner;
            flags = r_u8(actor);
            other = r_u32(row + 52);
            if (!(flags & 128))
                return row;
            state = r_u32(actor + 12);
            sf_path_position_native(actor, 0, first_path);
            sf_path_position_native(actor, 1, second_path);
            if (first_path[1] < second_path[1] && r_u32(state + 364) == 1)
                goto compare_height;
            if (second_path[1] >= first_path[1])
                return 0;
            result = r_u32(state + 364);
            if (result)
                return result;
        compare_height:
            position[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
            position[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
            position[2] = r_u32(r_u32(r_u32(actor + 8) + 12) + 28);
            position[1] = 0 - position[1];
            other_position[0] = r_u32(r_u32(r_u32(other + 8) + 12) + 20);
            other_position[1] = r_u32(r_u32(r_u32(other + 8) + 12) + 24);
            other_position[2] = r_u32(r_u32(r_u32(other + 8) + 12) + 28);
            other_position[1] = 0 - other_position[1];
            if ((sint32)other_position[1] >= (sint32)position[1])
                return 0;
            w_u8(actor, r_u8(actor) & 0x7F);
            if (r_u32(state + 364))
            {
                w_u32(state + 356, 1);
                w_u32(state + 364, 0);
            }
            else
            {
                w_u32(state + 356, 0);
                w_u32(state + 364, 1);
            }
            if (type != 7)
                return 7;
            result = r_u8(actor) ^ 5;
            w_u8(actor, result);
            return result;
        case 27:
            flags = r_u8(actor);
            result = flags & 0xEF;
            if (flags & 16)
                w_u8(actor, result);
            return result;
        case 41:
            value = r_u8(actor + 35);
            flags = r_u8(actor);
            output = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            value = (value >> 1) & 1;
            if (flags & 64)
                value |= r_u32(r_u32(actor + 12) + 356) << 16;
            w_u32(output, value);
            flags = r_u8(actor);
            if ((flags & 1) && type != 62)
                w_u8(actor, flags ^ 2);
            secondary = r_u8(actor + 1);
            flags = r_u8(actor);
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            w_u16(output, flags | (secondary << 8));
            flags = r_u8(actor);
            if (!(flags & 1))
                return 62;
            result = flags ^ 2;
            if (type != 62)
                w_u8(actor, result);
            return result;
        case 42:
            output = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            if ((restore ? (sint16)(uint16)sf_event_restore_read_native(restore, 0, 2) : r_s16(output)))
                w_u8(actor + 35, r_u8(actor + 35) | 2);
            else if (r_s16(r_u32(actor + 24) + 8) <= 0)
            {
                model = r_u32(actor + 8);
                if (r_u8(model + 10) & 8)
                    sub_800D8F60(model);
            }
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            w_u8(actor, (restore ? sf_event_restore_read_native(restore, 0, 1) : r_u8(output)));
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            secondary = (restore ? sf_event_restore_read_native(restore, 1, 1) : r_u8(output + 1));
            w_u8(actor + 1, secondary);
            if (type == 62)
            {
                if (!(r_u8(actor) & 1))
                    return secondary & 0xF8;
                state = r_u32(actor + 12);
                w_u8(actor + 1, (secondary & 0xF8) | 4);
                position[0] = r_u32(state + 128);
                position[1] = r_u32(state + 132);
                position[2] = r_u32(state + 136);
                position[3] = r_u32(state + 140);
                value = position[0];
                position[0] += 1012;
                if ((sint32)position[0] >= 2049)
                    position[0] = value - 3084;
                else if ((sint32)position[0] < -2048)
                    position[0] = value + 5108;
                model = r_u32(r_u32(actor + 8) + 12);
                return sf_model_set_angles_native(model, 0, position);
            }
            flags = r_u8(actor);
            if (flags & 8)
            {
                w_u8(actor, (flags & 0xF7) ^ 1);
                flags = r_u8(actor);
            }
            if (flags & 64)
            {
                output = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
                state = r_u32(actor + 12);
                value = (restore ? (sint16)(uint16)sf_event_restore_read_native(restore, 2, 2) : r_s16(output + 2));
                w_u32(state + 356, value);
                state = r_u32(actor + 12);
                w_u32(state + 364, r_u32(state + 356) != 0);
                state = r_u32(actor + 12);
                return sub_80022AA8(actor, r_u32(state + 356));
            }
            if (!(flags & 1))
                return 0;
            angles[0] = 0;
            angles[1] = (r_u8(actor) & 2) ? 1024 : -1024;
            angles[2] = 0;
            model = r_u32(r_u32(actor + 8) + 12);
            sf_model_rotate_native(model, angles);
            result = r_u8(actor) ^ 2;
            w_u8(actor, result);
            return result;
        default:
            return 0x8008F888;
    }
}

uint32 sub_8008EDEC(uint32 event)
{
    FUNCTION_MARKER(0x8008EDEC, "SCUS_942.40");
    return sf_event_8008EDEC_values(event, NULL, NULL);
}

uint32 sf_event_8008EDEC_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_8008EDEC_values(0, event, restore);
}

static uint32 sf_event_subway_80147144_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    /* complete event handler with typed private outputs */
    uint32 entity, table, row, model, transform, other, value, flags, index, link;
    uint32 position[3], current[3], sibling[3], args[7];
    uint8 changed = 0;
    sint32 identity, vertical, distance;
    uint32 type = 666, event;

    index = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8));
    table = r_u32(0x80115CCC);
    entity = r_u32(table + 76 * index + 52);
    identity = r_s16(entity + 2);
    if (identity != 666)
    {
        value = r_u32(table + 76 * (uint32)identity);
        type = r_u16(r_u32(0x80116B98) + 20 * value);
    }
    event = (local_event ? local_event->kind : r_u16(event_address));
    switch (event)
    {
        case 2:
            identity = r_s16(entity + 2);
            w_u8(entity + 34, 7);
            sub_8014C94C((sint16)identity, 0);
            sub_8015389C(entity, 1);
            model = r_u32(entity + 8);
            w_u8(model + 10, r_u8(model + 10) | 0x20);
            model = r_u32(entity + 8);
            transform = r_u32(model + 16);
            w_u32(transform + 40, r_u32(transform + 40) | 0x8000);
            flags = r_u8(entity);
            model = r_u32(entity + 8);
            w_u8(entity, flags & 0xB7);
            w_u8(model + 9, 0x80);
            w_u8(entity + 33, 150);
            return 150;
        case 5:
            sub_80073DF8((sint32)entity);
            sub_80073DD8((sint32)entity);
            flags = r_u8(entity) & 0xBF;
            w_u8(entity, flags);
            return flags;
        case 6:
            sub_80073CD8((sint32)entity, 1, 0, 0);
            identity = r_s16(entity + 2);
            table = r_u32(0x80115CCC);
            value = r_u32(table + 76 * (uint32)identity + 48);
            sub_80073D88((sint32)entity, 1, 0, 1, value != 0xFFFFFFFF);
            flags = r_u8(entity) | 0x40;
            w_u8(entity, flags);
            return flags;
        case 18:
            if (r_u8(entity) & 8)
                return type << 16;
            if ((sint16)type != 30)
                return (sint32)(sint16)type;
            args[0] = 0;
            return sf_draft_call(0x80147B68, 1, args);
        case 26:
            other = r_u32(0x80116B9C);
            identity = r_s16(r_u32(other + 24) + 8);
            if (identity <= 0)
                return identity;
            value = r_u32(0x80116AB0);
            index = (local_event ? (uint32)local_event->subject : r_u32(event_address + 4));
            if (value != index)
                return index;
            args[0] = other;
            args[1] = entity;
            args[2] = 96;
            return sf_draft_call(0x8006A330, 3, args);
        case 41:
            value = (local_event ? (uint32)local_event->payload[1] : r_u32(event_address + 16));
            flags = r_u8(entity);
            w_u16(value, flags);
            return flags;
        case 42:
            value = (local_event ? (uint32)local_event->payload[1] : r_u32(event_address + 16));
            flags = restore ? sf_event_restore_read_native(restore, 0, 2) : r_u16(value);
            w_u8(entity, flags);
            return flags;
        case 10:
            break;
        default:
            return event - 2 < 41 ? 0x801479F4 : (event - 2) << 2;
    }
    if (!r_u32(entity + 12) || !(r_u8(entity) & 8))
        return 0;
    index = r_u8(entity + 1);
    value = sf_draft_call(0x80146FF8, 0, NULL);
    if (index != value)
        goto update_animation;
    identity = r_s16(entity + 2);
    table = r_u32(0x80115CCC);
    row = table + 76 * (uint32)identity;
    if (r_u32(row + 48) == 0xFFFFFFFF)
    {
        other = r_u32(0x80116B9C);
        position[0] = r_u32(r_u32(r_u32(other + 8) + 12) + 20);
        position[1] = r_u32(r_u32(r_u32(other + 8) + 12) + 24);
        position[2] = r_u32(r_u32(r_u32(other + 8) + 12) + 28);
        flags = r_u8(0x80149B00);
        position[1] = 0 - position[1];
        if (flags & 0x40)
            goto update_animation;
        index = r_u8(entity + 1);
        link = r_u8(0x80149AFC + index);
        value = r_u16(0x80149AE4 + 10 * index + 2 * link - 2);
        transform = r_u32(r_u32(entity + 8) + 12);
        other = r_u32(table + 76 * value + 52);
        current[0] = r_u32(transform + 20);
        current[1] = r_u32(transform + 24);
        current[2] = r_u32(transform + 28);
        current[1] = 0 - current[1];
        sibling[0] = r_u32(r_u32(r_u32(other + 8) + 12) + 20);
        sibling[1] = r_u32(r_u32(r_u32(other + 8) + 12) + 24);
        sibling[2] = r_u32(r_u32(r_u32(other + 8) + 12) + 28);
        vertical = (sint32)(position[1] - current[1]);
        sibling[1] = 0 - sibling[1];
        if (vertical < 0)
            vertical = (sint32)(0 - (uint32)vertical);
        if (vertical >= 1120)
            goto update_animation;
        distance = sf_planar_distance_value_native(position, current);
        if (distance >= r_s32(0x80149ADC))
            goto update_animation;
        if (distance >= sf_planar_distance_value_native(position, sibling))
            goto update_animation;
        flags = r_u8(0x80149B00);
        w_u8(0x80149B00, flags | 0x40);
        if (!((flags | 0x40) & 0x80) && (r_u8(0x80149910) & 8))
        {
            w_u8(0x80149B00, flags | 0xC0);
            index = r_u8(entity + 1);
            value = r_u16(0x80149AE8 + 10 * index);
            table = r_u32(0x80115CCC);
            other = r_u32(table + 76 * value + 52);
            model = r_u32(other + 8);
            model = r_u32(model + 12);
            sub_80020724(0x80149A94, -1, 1, 0x801498DC, model, 0, model);
        }
        flags = r_u8(0x80149B01);
        w_u8(0x80149B01, flags | 1);
        sub_8006BC98(0, 24, 0, 0);
        w_u32(0x80149AD8, transform);
        sub_800CD710((sint32)0x80149A54, (sint32)transform, 0);
        args[0] = 0x80149A54;
        sf_draft_call(0x800CD734, 1, args);
    }
    else
    {
        if (!(r_u8(0x80149B00) & 0x40))
            goto update_animation;
        index = r_u8(entity + 1);
        link = r_u8(0x80149AFC + index);
        value = r_u16(0x80149AE4 + 10 * index + 2 * link - 2);
        other = r_u32(table + 76 * value + 52);
        if (other != entity)
            goto update_animation;
        value = r_u16(0x80149AE4 + 10 * index);
        other = r_u32(table + 76 * value + 52);
        transform = r_u32(r_u32(other + 8) + 12);
        sibling[0] = r_u32(transform + 20);
        sibling[1] = r_u32(transform + 24);
        sibling[2] = r_u32(transform + 28);
        sibling[1] = 0 - sibling[1];
        current[0] = r_u32(r_u32(r_u32(entity + 8) + 12) + 20);
        current[1] = r_u32(r_u32(r_u32(entity + 8) + 12) + 24);
        current[2] = r_u32(r_u32(r_u32(entity + 8) + 12) + 28);
        current[1] = 0 - current[1];
        other = r_u32(0x80116B9C);
        position[0] = r_u32(r_u32(r_u32(other + 8) + 12) + 20);
        position[1] = r_u32(r_u32(r_u32(other + 8) + 12) + 24);
        position[2] = r_u32(r_u32(r_u32(other + 8) + 12) + 28);
        vertical = (sint32)((0 - position[1]) - current[1]);
        position[1] = 0 - position[1];
        if (vertical < 0)
            vertical = (sint32)(0 - (uint32)vertical);
        if (vertical < 1120)
        {
            distance = sf_planar_distance_value_native(position, current);
        }
        else
            distance = (sint32)(r_u32(0x80149ADC) + 1);
        if (vertical < 1120)
        {
            if (distance < r_s32(0x80149AE0))
                goto update_animation;
            if (distance >= sf_planar_distance_value_native(position, sibling))
                goto update_animation;
        }
        flags = r_u8(0x80149B00);
        w_u8(0x80149B00, flags & 0xBF);
        if (flags & 0x80)
        {
            w_u8(0x80149B00, flags & 0x3F);
            args[0] = 0x80149A94;
            sf_draft_call(0x800208CC, 1, args);
        }
        w_u8(0x80149B01, r_u8(0x80149B01) & 0xFE);
        sub_8006BE10(0, 24);
        args[0] = 0x80149A54;
        sf_draft_call(0x800CD790, 1, args);
    }
update_animation:
    sub_80022D10(entity, 0x8010B760, 2, 0, -1, -1, &changed);
    identity = r_s16(entity + 2);
    table = r_u32(0x80115CCC);
    if (r_u32(table + 76 * (uint32)identity + 48) == 0xFFFFFFFF && changed)
    {
        args[0] = r_u8(entity + 1);
        args[1] = 0;
        sf_draft_call(0x80147A18, 2, args);
    }
    if (r_u8(entity) & 8)
    {
        identity = r_s16(entity + 2);
        return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
    }
    return 0;
}

uint32 sf_subway_80147144(uint32 event_address)
{
    FUNCTION_MARKER(0x80147144, "FULL.SUBWAY.OVL");
    return sf_event_subway_80147144_values(event_address, NULL, NULL);
}

uint32 sf_event_subway_80147144_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_subway_80147144_values(0, event, restore);
}

sint32 sub_80092590(void)
{
    FUNCTION_MARKER(0x80092590, "SCUS_942.40");
    uint32 player, parameters, value, energy, saved_a, saved_b, index;
    sint16 level;
    player = r_u32(0x80116B9C);
    parameters = r_u32(player + 24);
    if (r_s16(parameters + 8) < 10)
        w_u16(parameters + 8, 10);
    player = r_u32(0x80116B9C);
    parameters = r_u32(player + 24);
    w_u16(0x80121974, r_u16(parameters + 8));
    parameters = r_u32(player + 24);
    saved_a = r_u32(0x80115FBC);
    energy = r_u16(parameters + 6);
    saved_b = r_u32(0x80115FB8);
    w_u32(0x801218C4, saved_a);
    w_u32(0x801218C0, saved_b);
    w_u16(0x80121976, energy);
    for (index = 0; index < 26; ++index)
    {
        value = r_u32(0x8012F0B0 + 4 * index);
        w_u32(0x801218C8 + 4 * index, value);
    }
    value = r_u32(0x80116A88);
    level = r_s16(0x80130C88);
    w_u32(0x80121950, value);
    if (r_u8(0x801217BC) != level)
    {
        w_u8(0x801217BC, level);
        sub_800924D0();
    }
    return 1;
}

uint32 sub_80148ED0(void)
{
    FUNCTION_MARKER(0x80148ED0, "FULL.SUBWAY.OVL");
    uint32 object, saved, flags, row, entity, model, value, table, index = 0;
    uint32 once = 0, sibling, previous_result;
    sint32 type, identity, first = -1, second = -1;
    object = sub_800CC7C4(0x80149808, 0x8014980C, 4, 2, 0);
    w_u32(0x801498EC, object);
    w_u8(object + 9, 32);
    w_u8(0x801498F4, 1);
    object = sub_800CC7C4(0x8014981C, 0x80149820, 4, 2, 0);
    w_u32(0x801498F0, object);
    w_u8(object + 9, 32);
    flags = r_u8(0x80149910);
    w_u8(0x801498F8, 1);
    w_u32(0x8014990C, 0);
    w_u32(0x80149B04, 0xFFFFFFFF);
    w_u8(0x80149910, flags & 0xE8);
    sub_8005A17C();
    sub_8003CD50();
    sf_subway_saved.sub_80146CF0(5760, 5760, 120, 13, 6);
    sub_80092308(0x80149830, 0);
    saved = r_u32(0x8011699C);
    if (r_u32(saved + 24) == 0)
    {
        previous_result = sub_80017ED8(0, -1, 0);
        sub_80017ED8(4, -1, previous_result);
        saved = r_u32(0x8011699C);
        if (saved)
        {
            value = r_u32(saved + 8);
            for (index = 0; (sint32)index < (sint32)value; ++index)
                w_u32(saved + 36, r_u32(saved + 36) | (1u << (index & 31)));
            saved = r_u32(0x8011699C);
            if (saved)
                w_u32(saved + 28, r_u32(saved + 28) & ~16);
        }
        sub_80016834(0x800212E4, 20, 0x80017D78, 0);
    }
    saved = r_u32(0x80149834);
    w_u32(saved + 16, 0x80127D70);
    sub_8006BE10(0, 24);
    sub_800686E4(0x80147E48);
    sub_800686F4(0x80148168);
    sub_8001745C(0x801484CC);
    sub_8001746C(0x80148548);
    saved = r_u32(0x8011699C);
    value = 0x80148590;
    if (saved && (r_u32(saved + 24) & 10))
        value = 0;
    sub_8001747C(value);
    sub_80066F50(0x80066848);
    sub_80091CF8(0x801485B8);
    sub_80091220(0x8014860C);
    sub_8002D2C8(0x801487C4);
    sub_8002D2D8(0x801488C8);
    sub_8002D2E8(0x80148BAC);
    sub_8008BE80(0x80148C98);
    sub_8008BE90(0x80148DB4);
    index = 0;
    while ((sint32)index < r_s32(0x80116A5C))
    {
        table = r_u32(0x80115CCC);
        row = table + 76 * index;
        entity = r_u32(row + 52);
        type = 666;
        if (index != 666)
        {
            value = r_u32(row);
            type = r_s16(r_u32(0x80116B98) + 20 * value);
        }
        if (type == 1)
        {
            identity = r_s16(entity + 2);
            if (identity == r_s16(0x80116AAE) && r_s16(r_u32(entity + 24) + 8) <= 0)
                w_u8(0x80149910, r_u8(0x80149910) | 1);
            goto next_entity;
        }
        if (type == 56)
        {
            sub_8015050C((sint16)index);
            goto next_entity;
        }
        if (type == 44 && !once)
        {
            model = r_u32(entity + 8);
            model = r_u32(model + 16);
            once = 1;
            w_u32(model + 20, r_u32(model + 20) + 32);
            goto next_entity;
        }
        if (r_u8(entity + 34) == 7)
        {
            row = r_u32(0x80115CCC) + 76 * index;
            if (r_u32(row + 48) == 0xFFFFFFFF)
            {
                sf_subway_saved.sub_80146DA0(entity);
                goto next_entity;
            }
        }
        if (type == 29 || type == 124)
        {
            if (r_u8(entity) & 0x20)
                w_u8(0x80149910, r_u8(0x80149910) | 4);
        }
        else if (type == 93)
        {
            (void)r_s16(0x80130C88);
            if (!sub_8006C9A0(97, index))
                goto next_entity;
            row = r_u32(0x80115CCC) + 76 * (uint32)(sint32)(sint16)index;
            if (!(r_u16(row + 36) & 32))
                goto next_entity;
            saved = r_u32(0x8011699C);
            if (saved && (r_u32(saved + 16) & 1))
                goto next_entity;
            sub_80016834(0x801486DC, 5, r_u32(0x8014990C), 0);
        }
        else if (type == 95)
        {
            table = r_u32(0x80115CCC);
            row = table + 76 * index;
            sibling = r_u32(row + 48);
            if (sibling != 0xFFFFFFFF)
            {
                if (sibling != 666)
                {
                    value = r_u32(table + 76 * sibling);
                    identity = r_s16(r_u32(0x80116B98) + 20 * value);
                    if (identity == 46)
                        goto special_entity;
                }
                row = table + 76 * (uint32)(sint32)(sint16)index;
                if (r_u16(row + 36) & 32)
                {
                    w_u8(0x80149910, r_u8(0x80149910) | 4);
                    goto next_entity;
                }
            }
        special_entity:
            row = r_u32(0x80115CCC) + 76 * index;
            if (r_u32(row + 40) == 5)
                w_u32(0x80149B04, index);
        }
        else if (type == 88)
        {
            model = r_u32(entity + 8);
            w_u8(model + 8, r_u8(model + 8) & 0xF7);
            w_u8(entity, r_u8(entity) | 32);
        }
        else if (type == 5)
        {
            w_u32(0x8014990C, entity);
            w_u8(entity, r_u8(entity) | 8);
            entity = r_u32(0x8014990C);
            w_u32(0x801498FC, r_u32(r_u32(r_u32(entity + 8) + 12) + 20));
            value = r_u32(r_u32(r_u32(entity + 8) + 12) + 24);
            w_u32(0x80149900, value);
            saved = r_u32(r_u32(r_u32(entity + 8) + 12) + 28);
            w_u32(0x80149900, 0 - value);
            w_u32(0x80149904, saved);
            if (r_s16(r_u32(entity + 24) + 8) <= 0)
                w_u8(0x80149910, r_u8(0x80149910) | 2);
        }
        else if (type == 46)
        {
            if (sub_80147D88(index) == 1)
            {
                saved = sub_8002A634((sint16)index, 53);
                if (r_s16(r_u32(saved + 24) + 8) <= 0)
                    w_u32(0x8011698C, r_u32(0x8011698C) + 1);
            }
        }
        else if (type == 115)
        {
            row = r_u32(0x80115CCC) + 76 * index;
            if (r_u32(row + 40) == 1)
                first = (sint32)index;
            else
                second = (sint32)index;
        }
    next_entity:
        index += 1;
    }
    value = r_u16(0x80149AE4);
    table = r_u32(0x80115CCC);
    entity = r_u32(table + 76 * value + 52);
    if (entity && (r_u8(entity) & 8))
    {
        sf_subway_batch_65.sub_80147B68(1);
    }
    if (first != -1 && second != -1)
    {
        row = r_u32(0x80115CCC) + 76 * (uint32)(sint16)second;
        identity = (r_u16(row + 36) & 32) ? second : first;
        sub_8002D2F8(identity, 115);
        sub_80148BAC((sint16)identity);
    }
    identity = r_s16(0x80116AAE);
    if (identity != -1)
    {
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        entity = r_u32(row + 52);
        if (r_u8(entity + 34) == 2)
        {
            entity = r_u32(row + 52);
            value = r_u32(0x80149804);
            saved = r_u32(entity + 28);
            w_u32(0x80116934, value);
            w_u8(saved + 71, 90);
        }
    }
    w_u16(0x80116A20, 11);
    return 11;
}

uint32 sub_800CC7C4(uint32 first_field, uint32 second_field, uint8 mode, uint8 kind, sint32 priority)
{
    FUNCTION_MARKER(0x800CC7C4, "SCUS_942.40");
    uint32 object = sub_800DE414(24);
    w_u8(object + 8, 16);
    w_u32(object + 16, first_field);
    w_u32(object + 20, second_field);
    w_u8(object + 4, mode);
    w_u8(object + 9, 64);
    w_u16(object + 6, priority < 0 ? 0 : (uint16)priority);
    w_u8(object + 5, kind);
    w_u32(object + 12, 0);
    uint32 node = sub_800DE5E0(0x8011647C, object);
    w_u32(object, node);
    return object;
}

sint32 sub_8005A17C(void)
{
    FUNCTION_MARKER(0x8005A17Cu, "SCUS_942.40");
    sint32 cursor = 0, identity;
    uint32 entity, state;
    w_u16(0x8011690Eu, 0u);
    do
    {
        identity = r_s32(0x8012F120u + 4u * (uint32)cursor);
        if (identity >= 0)
        {
            w_u16(0x8011690Eu, (uint16)(cursor + 1));
            break;
        }
        ++cursor;
    } while (cursor < 6);
    while (identity >= 0)
    {
        entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
        state = r_u32(entity + 28u);
        if (state && r_u8(state + 72u) == 0u)
        {
            sub_80059F4C(entity);
            sub_80059FCC((sint32)entity, 1, 0, 1);
        }
        cursor = r_s16(0x8011690Eu);
        identity = -1;
        if (cursor < 6)
        {
            do
            {
                identity = r_s32(0x8012F120u + 4u * (uint32)cursor);
                if (identity >= 0)
                {
                    w_u16(0x8011690Eu, (uint16)(cursor + 1));
                    break;
                }
                ++cursor;
            } while (cursor < 6);
        }
    }
    w_u8(0x801169FCu, 1u);
    return 1;
}

static uint32 sub_80146CF0(uint32 near_range, uint32 far_range, sint32 duration, sint32 mode, sint32 rate)
{
    FUNCTION_MARKER(0x80146CF0, "FULL.SUBWAY.OVL");
    uint32 flags;
    sub_800CD6D8(0x80149A54);
    sub_800CD724(0x80149A54, duration, mode, rate);
    flags = r_u8(0x80149B00);
    w_u32(0x80149A6C, 40);
    w_u32(0x80149ADC, near_range);
    w_u32(0x80149AE0, far_range);
    w_u8(0x80149B00, flags & 0xEC);
    return 40;
}

sint32 sub_80147D88(uint32 entity_index)
{
    uint32 row, height;
    FUNCTION_MARKER(0x80147D88, "FULL.SUBWAY.OVL");
    if (entity_index == 0xFFFFFFFFu)
        return 0;
    row = r_u32(0x80115CCCu) + 76u * entity_index;
    /* preserve all three original coordinate reads */
    r_u32(r_u32(r_u32(r_u32(row + 52u) + 8u) + 12u) + 20u);
    height = r_u32(r_u32(r_u32(r_u32(row + 52u) + 8u) + 12u) + 24u);
    r_u32(r_u32(r_u32(r_u32(row + 52u) + 8u) + 12u) + 28u);
    height = 0u - height;
    return (sint32)height < 1210 ? 3 : 1;
}

static uint32 sf_init_relink_model(uint32 entity, uint32 reference)
{
    MATRIX matrix;
    uint32 model, field, reference_model, parent, i;
    model = r_u32(entity + 8u);
    if (model + 12u == 0u)
        return 0u;
    field = r_u32(model + 12u);
    if (field == 0u)
        return 0u;
    /* authorized sf-init-relink-matrix-padding repair */
    ((uint8 *)&matrix)[18] = 0u;
    ((uint8 *)&matrix)[19] = 0u;
    matrix.m[0][0] = (sint16)r_u16(field);
    for (i = 1u; i < 9u; ++i)
    {
        field = r_u32(r_u32(entity + 8u) + 12u);
        matrix.m[i / 3u][i % 3u] = (sint16)(uint16)(i & 1u ? 0u - r_u16(field + 2u * i) : r_u16(field + 2u * i));
    }
    matrix.t[0] = (sint32)r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
    matrix.t[1] = (sint32)(0u - r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u));
    matrix.t[2] = (sint32)r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
    if (reference == 0u)
    {
        field = r_u32(entity + 8u) + 12u;
        parent = 0u;
    }
    else
    {
        reference_model = r_u32(reference + 8u);
        field = r_u32(entity + 8u) + 12u;
        parent = r_u32(reference_model + 12u);
    }
    sub_800DB5EC(field, (sint32)parent);
    sf_model_matrix_set_native(r_u32(r_u32(entity + 8u) + 12u), 0u, &matrix);
    return (uint32)sub_800C777C(r_u32(r_u32(entity + 8u) + 12u));
}

uint32 sub_8015050C(sint16 entity_index)
{
    FUNCTION_MARKER(0x8015050Cu, "FULL.INIT.OVL");
    uint32 table, entity, linked_entity, link_value, type, linked_model, entity_model, height, other_height;
    sint16 link, owner;
    table = r_u32(0x80115CCCu);
    entity = r_u32(table + 76u * (uint32)(sint32)entity_index + 52u);
    owner = r_s16(entity + 2u);
    link_value = r_u32(table + 76u * (uint32)(sint32)owner + 48u);
    link = (sint16)(uint16)link_value;
    if (link == -1)
        return 666u;
    if (link == 666)
        type = 666u;
    else
    {
        type = r_u32(table + 76u * (uint32)(sint32)link);
        type = r_u16(r_u32(0x80116B98u) + 20u * type);
    }
    if ((sint16)(uint16)type != 44)
        return (uint32)(sint32)(sint16)(uint16)type;
    linked_entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)link + 52u);
    r_u32(r_u32(r_u32(linked_entity + 8u) + 12u) + 20u);
    height = 0u - r_u32(r_u32(r_u32(linked_entity + 8u) + 12u) + 24u);
    r_u32(r_u32(r_u32(linked_entity + 8u) + 12u) + 28u);
    r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
    other_height = 0u - r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
    r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
    entity_model = r_u32(entity + 8u);
    entity_model = r_u32(entity_model + 16u);
    linked_model = r_u32(linked_entity + 8u);
    height = height - other_height + r_u32(entity_model + 20u);
    linked_model = r_u32(linked_model + 16u);
    w_u32(linked_model + 4u, height);
    sf_init_relink_model(linked_entity, 0u);
    sf_init_relink_model(entity, linked_entity);
    owner = r_s16(linked_entity + 2u);
    table = r_u32(0x80115CCCu);
    link = r_s16(table + 76u * (uint32)(sint32)owner + 48u);
    if (link != -1)
    {
        entity = r_u32(table + 76u * (uint32)(sint32)link + 52u);
        return sf_init_relink_model(entity, linked_entity);
    }
    return 0xFFFFFFFCu;
}

sint32 sub_8006C874(uint32 entity_index)
{
    FUNCTION_MARKER(0x8006C874u, "SCUS_942.40");
    uint32 table;
    switch (r_s16(0x80130C88u))
    {
        case 0:
        case 1:
        case 2:
            table = 0x8010CE8Eu;
            break;
        case 3:
        case 4:
            table = 0x8010CEDAu;
            break;
        case 5:
        case 6:
            table = 0x8010CF0Eu;
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            table = 0x8010CF3Au;
            break;
        case 11:
        case 12:
            table = 0x8010CF5Eu;
            break;
        case 13:
            table = 0x8010CF6Au;
            break;
        case 14:
        case 15:
            table = 0x8010CF7Au;
            break;
        case 16:
            table = 0x8010CF8Eu;
            break;
        case 17:
        case 18:
            table = 0x8010CF96u;
            break;
        case 19:
            table = 0x8010CFAEu;
            break;
        default:
            return 177;
    }
    return r_s16(table + 2u * entity_index);
}

uint32 sub_8006C9A0(uint32 expected_type, uint32 entity_index)
{
    FUNCTION_MARKER(0x8006C9A0, "SCUS_942.40");
    return sub_8006C874(entity_index) == expected_type;
}

uint32 sub_8002D2F8(uint32 entity_index, sint32 expected_type)
{
    FUNCTION_MARKER(0x8002D2F8u, "SCUS_942.40");
    uint32 base = r_u32(0x80115CCCu);
    uint32 selected = base + 76u * entity_index;
    sint32 count = r_s32(0x80116A5Cu);
    uint32 group = r_u32(selected + 40u);
    uint32 index = 0;
    uint32 row = base;
    uint32 types;
    if (count <= 0)
        return selected;
    types = r_u32(0x80116B98u);
    do
    {
        sint32 matches;
        if (index == 666u)
            matches = expected_type == 666;
        else
            matches = expected_type == r_s16(types + 20u * r_u32(row));
        if (matches)
        {
            uint32 destination = base + 76u * (uint32)(sint16)index;
            uint32 candidate_group = r_u32(row + 40u);
            uint16 flags = r_u16(destination + 36u);
            if (candidate_group == group)
                flags |= 0x20u;
            else
                flags &= 0xFFDFu;
            w_u16(destination + 36u, flags);
        }
        count = r_s32(0x80116A5Cu);
        ++index;
        row += 76u;
    } while ((sint32)index < count);
    return 0;
}

uint32 sub_80021FC4(void)
{
    FUNCTION_MARKER(0x80021FC4u, "SCUS_942.40");
    uint32 camera = r_u32(0x80115D84u);
    uint32 model, index;
    if (!sf_model_object_native(camera, &model))
    {
        /* authorized repair: reject an unproduced required model pointer */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80021FC4: missing required camera model\n"));
        abort();
    }
    for (index = 0; index < 13u; ++index)
        sub_800C7BF8(model, 0x80130D38u + 32u * index);
    return 0;
}

uint32 sub_80022024(uint8 enabled)
{
    FUNCTION_MARKER(0x80022024u, "SCUS_942.40");
    uint32 result = enabled;
    if (r_s8(0x80119234u) == -1)
        return result;
    w_u8(0x80119234u, enabled);
    if (enabled)
    {
        sub_80081DBC(r_u32(0x8011922Cu));
        result = (uint32)r_s16(r_u32(0x80116A60u) + 84u);
        if (result != 0)
            w_u32(0x80119230u, 0xFFFFFFFFu);
    }
    else
    {
        sub_80081E20(r_u32(0x8011922Cu));
        result = r_u32(0x80119230u);
        if ((sint32)result > 0)
            result = sub_80021FC4();
        w_u32(0x80119230u, 0);
    }
    return result;
}

uint32 sub_800220D4(uint32 mode)
{
    FUNCTION_MARKER(0x800220D4u, "SCUS_942.40");
    if (r_s32(0x80119230u) > 0 || mode == 0)
        sub_80021FC4();
    mode = 0u - mode;
    w_u32(0x80119230u, mode);
    return mode;
}

uint32 sub_80146C18(void)
{
    FUNCTION_MARKER(0x80146C18, "FULL.SUBWAY.OVL");
    return sf_subway_batch_260.sub_80146C20(r_u8(0x801498F4));
}

static uint32 sub_80147C68(void)
{
    FUNCTION_MARKER(0x80147C68, "FULL.SUBWAY.OVL");
    uint32 flags = r_u8(0x80149B00);
    uint32 route, entry, count, result = flags & 0x40;
    if ((flags & 0x10) == 0)
        return result;
    if (result)
    {
        w_u8(0x80149B00, flags & 0xBF);
        flags = r_u8(0x80149B00);
    }
    if (flags & 0x80)
    {
        w_u8(0x80149B00, flags & 0x7F);
        sub_800208CC(0x80149A94);
    }
    flags = r_u8(0x80149B00) & 0xEF;
    w_u8(0x80149B00, flags);
    count = flags & 3;
    route = 0;
    if (count == 0)
        return 0;
    do
    {
        uint32 count_address = 0x80149AFC + route;
        uint32 list_address = 0x80149AE4 + 10 * route;
        count = r_u8(count_address);
        entry = 0;
        if (count > 0)
        {
            do
            {
                uint32 index = r_u16(list_address + 2 * entry);
                uint32 entity = r_u32(r_u32(0x80115CCC) + 76 * index + 52);
                w_u8(entity, r_u8(entity) & 0xF7);
                count = r_u8(count_address);
                ++entry;
            } while ((sint32)entry < count);
        }
        count = r_u8(0x80149B00) & 3;
        ++route;
    } while ((sint32)route < count);
    return 0;
}

uint32 sub_80148BAC(sint16 entity_index)
{
    FUNCTION_MARKER(0x80148BAC, "FULL.SUBWAY.OVL");
    uint32 group = r_u32(r_u32(0x80115CCC) + 76 * (uint32)(sint32)entity_index + 40);
    uint32 flags, actor;
    if (group == 1)
    {
        sint16 depth;
        uint8 config;
        flags = r_u8(0x80149910);
        actor = r_u32(0x80116A60);
        w_u8(0x80149910, flags & 0xF7);
        depth = r_s16(actor + 2);
        config = r_u8(actor + 1);
        sub_800CB5B8(depth, config);
        sub_80022024(1);
        sub_800220D4(0);
        sub_80146C18();
        return sf_subway_saved.sub_80147C68();
    }
    flags = r_u8(0x80149910);
    actor = r_u32(0x80116A60);
    w_u8(0x80149910, flags | 8);
    sub_800CB5B8(900, r_u8(actor + 1));
    sub_80022024(0);
    sub_800220D4(1);
    sf_subway_batch_260.sub_80146C88();
    return sf_subway_batch_65.sub_80147B68(0);
}

static uint32 sub_80146DA0(uint32 entity)
{
    FUNCTION_MARKER(0x80146DA0, "FULL.SUBWAY.OVL");
    uint32 flags, slot, index = 0, value, row, candidate, table, scan, found;
    sint32 count, owner, link;
    flags = r_u8(0x80149B00) & 0xF3;
    w_u8(0x80149B00, flags);
    value = r_u16(entity + 2);
    w_u16(0x80149AF8 + 2 * (flags & 3), value);
    w_u8(entity + 1, r_u8(0x80149B00) & 3);
    do
    {
        slot = r_u8(0x80149B00) & 3;
        value = r_u16(entity + 2);
        w_u16(0x80149AE4 + 10 * slot + 2 * index, value);
        slot = r_u8(0x80149B00) & 3;
        value = r_u32(r_u32(r_u32(entity + 8) + 12) + 20);
        w_u32(0x801499B4 + 80 * slot + 16 * index, value);
        slot = r_u8(0x80149B00) & 3;
        value = r_u32(r_u32(r_u32(entity + 8) + 12) + 24);
        w_u32(0x801499B8 + 80 * slot + 16 * index, value);
        slot = r_u8(0x80149B00) & 3;
        value = r_u32(r_u32(r_u32(entity + 8) + 12) + 28);
        w_u32(0x801499BC + 80 * slot + 16 * index, value);
        slot = r_u8(0x80149B00) & 3;
        table = r_u32(0x80115CCC);
        row = 0x801499B4 + 80 * slot + 16 * index;
        value = r_u32(row + 4);
        count = r_s32(0x80116A5C);
        w_u32(row + 4, 0 - value);
        found = 0;
        scan = 0;
        row = table;
        if (count > 0)
        {
            do
            {
                candidate = r_u32(row + 52);
                if (candidate && r_u8(candidate + 34) == 7)
                {
                    owner = r_s16(candidate + 2);
                    table = r_u32(0x80115CCC);
                    link = r_s16(table + 76 * (uint32)owner + 48);
                    if (link != -1 && r_u32(table + 76 * (uint32)link + 52) == entity)
                    {
                        entity = candidate;
                        found = 1;
                        w_u8(entity + 1, r_u8(0x80149B00) & 3);
                        break;
                    }
                }
                scan += 1;
                count = r_s32(0x80116A5C);
                row += 76;
            } while ((sint32)scan < count);
        }
        index += 1;
    } while (found);
    slot = r_u8(0x80149B00) & 3;
    w_u8(0x80149AFC + slot, index);
    flags = r_u8(0x80149B00);
    slot = ((flags & 3) + 1) & 3;
    w_u8(0x80149B00, (flags & 0xFC) | slot);
    return slot;
}

uint32 sub_800861AC(uint16 item, uint8 enabled);

uint32 sub_80017D78(void)
{
    uint32 callback, text;
    uint16 item;
    FUNCTION_MARKER(0x80017D78u, "SCUS_942.40");
    callback = r_u32(0x80115CC4u);
    text = callback ? sf_scene_callback_native(callback) : 0;
    if (!text)
        return 0;
    item = (uint16)sub_80085D04(text, 100);
    if (item == 65535)
        return 65535;
    return sub_800861AC(item, 1);
}

static uint32 sub_80148590(void)
{
    FUNCTION_MARKER(0x80148590, "FULL.SUBWAY.OVL");
    sub_8001747C(0);
    return r_u32(0x80116250);
}

uint32 sub_80060334(void)
{
    uint32 selected = 0u, table = 0u, entity, state, flags, result;
    sint32 index = 0, identity = -1, best = 0, score;
    FUNCTION_MARKER(0x80060334u, "SCUS_942.40");
    w_u16(0x8011690Eu, 0u);
    do
    {
        identity = r_s32(0x8012F120u + 4u * (uint32)index);
        if (identity >= 0)
        {
            w_u16(0x8011690Eu, index + 1);
            break;
        }
        ++index;
    } while (index < 6);
    result = (uint32)identity << 2;
    if (identity >= 0)
    {
        table = r_u32(0x80115CCCu);
        do
        {
            entity = r_u32(table + 76u * (uint32)identity + 52u);
            if (r_s16(r_u32(entity + 24u) + 8u) == -1 && r_u8(entity + 34u) != 8u && !(r_u8(r_u32(entity + 8u) + 8u) & 64u) && identity != r_s16(r_u32(r_u32(0x80116B9Cu) + 20u)))
            {
                state = r_u32(entity + 28u);
                flags = r_u32(state + 32u);
                score = r_s16(state + 44u);
                if (flags & 32u)
                    score += 100;
                if (best < score)
                {
                    best = score;
                    selected = entity;
                }
            }
            index = r_s16(0x8011690Eu);
            identity = -1;
            while (index < 6)
            {
                identity = r_s32(0x8012F120u + 4u * (uint32)index);
                if (identity >= 0)
                {
                    w_u16(0x8011690Eu, index + 1);
                    break;
                }
                ++index;
            }
            result = (uint32)identity << 2;
        } while (identity >= 0);
    }
    if (selected)
    {
        w_u8(r_u32(selected + 28u) + 65u, 0u);
        if (r_u32(r_u32(selected + 28u) + 32u) & 32u)
            return sub_8005FBCC(selected);
        result = r_u8(selected + 35u) | 2u;
        w_u8(selected + 35u, result);
    }
    return result;
}

uint32 sub_800818A0(uint32 actor)
{
    uint32 result;
    FUNCTION_MARKER(0x800818A0u, "SCUS_942.40");
    result = r_u8(actor + 35u) & 1u;
    if (!result)
        return (uint32)sub_80081790(r_s16(actor + 2u), 0);
    return result;
}

const SF_SUBWAY_SAVED sf_subway_saved = {sub_80146CF0, sub_80146DA0, sub_80147C68};

const SF_SUBWAY_SAVED_2 sf_subway_saved_2 = {sub_80148590};

void sf_character_effect_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_character_effect_event_core(0, NULL, event, restore);
}
