#include "game_draft.h"
#include "batch.h"

static uint32 sf_event_8002B2C0_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8u));
    uint32 kind = (local_event ? local_event->kind : r_u16(event_address));
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * owner + 52u);
    if (kind == 5u)
    {
        sub_80073DF8((sint32)actor);
        return (uint32)sub_80073DD8((sint32)actor);
    }
    if (kind >= 6u)
    {
        if (kind != 6u)
            return 6u;
        sub_80073CD8((sint32)actor, 1, 0, 0);
        return (uint32)sub_80073D88((sint32)actor, 1, 0, 1, 0);
    }
    if (kind == 2u)
        return sub_8014F6D0(actor);
    return 2u;
}

uint32 sub_8002B2C0(uint32 event_address)
{
    FUNCTION_MARKER(0x8002B2C0, "SCUS_942.40");
    return sf_event_8002B2C0_values(event_address, NULL, NULL);
}

uint32 sf_event_8002B2C0_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_8002B2C0_values(0, event, restore);
}

sint32 sub_80022994(uint32 entity)
{
    uint32 auxiliary, path = 0;
    FUNCTION_MARKER(0x80022994u, "SCUS_942.40");
    if ((uint8)sf_path_record_native(r_s16(entity + 2u), &auxiliary, &path) != 1)
        sub_800DDC34(1, 0, 0x8001026Cu, 307);
    return r_s32(path);
}

sint32 sub_800229F0(uint32 entity, sint32 index, uint32 output)
{
    uint32 auxiliary, path = 0, offset;
    sint32 value;
    FUNCTION_MARKER(0x800229F0u, "SCUS_942.40");
    if ((uint8)sf_path_record_native(r_s16(entity + 2u), &auxiliary, &path) != 1)
        sub_800DDC34(1, 0, 0x8001026Cu, 329);
    offset = (uint32)index << 3;
    value = r_s16(r_u32(path + 4u) + offset);
    w_u32(output, (uint32)value);
    value = r_s16(r_u32(path + 4u) + offset + 2u);
    w_u32(output + 4u, (uint32)value);
    value = r_s16(r_u32(path + 4u) + offset + 4u);
    w_u32(output + 8u, (uint32)value);
    return value;
}

sint32 sub_80022AA8(uint32 entity, sint32 index)
{
    sint32 position[3];
    uint32 model;
    FUNCTION_MARKER(0x80022AA8u, "SCUS_942.40");
    sf_path_position_native(entity, (uint32)index, position);
    model = r_u32(r_u32(entity + 8u) + 12u);
    return sf_model_set_position_native(model, 0, (const uint32 *)position);
}

uint32 sub_8014F444(uint32 entity, sint32 type)
{
    uint32 model, node, flags, value, high;
    sint16 identity;
    FUNCTION_MARKER(0x8014F444, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 13);
    sub_8014C94C(identity, 0);
    w_u8(r_u32(entity + 8) + 9, 64);
    model = r_u32(entity + 8);
    w_u8(model + 11, r_u8(model + 11) | 1);
    node = r_u32(r_u32(entity + 8) + 16);
    w_u32(node + 20, 166);
    sub_8015389C(entity, 1);
    if (r_u32(entity + 12))
    {
        w_u8(entity + 1, r_u8(entity + 1) | 0x80);
        if (type == 64)
        {
            value = sub_80022994(entity);
            sub_80022AA8(entity, value - 1);
            w_u32(r_u32(entity + 12) + 356, 0);
            w_u32(r_u32(entity + 12) + 364, 1);
        }
        else
            sub_80022AA8(entity, 0);
        high = r_u8(entity + 1) & 0x80;
        w_u8(entity + 1, high);
        if (high)
            value = (sub_80022994(entity) & 0x7F) | high;
        else
            value = 1;
    }
    else
        value = r_u8(entity + 1) & 0x7F;
    w_u8(entity + 1, value);
    flags = (r_u8(entity) & 0xF5) | 1;
    value = flags & 0x7F;
    w_u8(entity, value);
    if (type == 12)
        w_u8(entity, value | 16);
    else
    {
        w_u8(entity, flags & 0x6F);
        if (type == 13)
            w_u8(entity, flags & 0x6B);
    }
    flags = r_u8(entity + 35);
    w_u32(entity + 4, 0);
    value = flags | 4;
    w_u8(entity + 35, value);
    return value;
}

uint32 sub_80150C64(uint32 entity, sint32 type)
{
    uint32 model, flags, secondary_flags, node, result;
    FUNCTION_MARKER(0x80150C64, "FULL.INIT.OVL");
    sub_8014C94C(r_s16(entity + 2), 0);
    w_u8(entity + 34, 3);
    sub_80032784(entity, 0x8012C8B0, 0, 0);
    flags = r_u8(entity);
    w_u32(entity + 16, 0);
    w_u8(entity, flags & 0x37);
    sub_8014E748(entity, 16, 16, 16);
    switch (type)
    {
        case 103:
            model = r_u32(entity + 8);
            result = r_u8(model + 8) | 8;
            w_u8(model + 8, result);
            return result;
        case 61:
        case 102:
            sub_80048884(entity, 0, 0, 0, 0);
            sub_800223E0(entity, 0x3000, 1);
            sub_8006E0D8(entity, r_u32(r_u32(entity + 12) + 4), 0x666, 0x1000, 0x800, 0);
            break;
        case 44:
            secondary_flags = r_u8(entity + 1);
            w_u8(entity + 33, 0x8C);
            flags = r_u8(entity);
            model = r_u32(entity + 8);
            w_u32(entity + 4, 0);
            w_u8(entity, flags & 0xDD);
            w_u8(entity + 1, secondary_flags & 0x80);
            w_u32(model + 24, 0);
            w_u8(r_u32(entity + 8) + 9, 24);
            model = r_u32(entity + 8);
            w_u8(model + 10, r_u8(model + 10) | 0x20);
            node = r_u32(r_u32(entity + 8) + 16);
            w_u32(node + 40, r_u32(node + 40) | 0x8000);
            sub_80048884(entity, 0, 0, 0, 0);
            sub_800223E0(entity, 0x10000, 1);
            sub_8006E0D8(entity, r_u32(r_u32(entity + 12) + 4), 0x666, 0x800, -1, 0xC00);
            result = r_u8(entity + 32) | 0x80;
            w_u8(entity + 32, result);
            return result;
        case 56:
            model = r_u32(entity + 8);
            w_u32(entity + 4, 0);
            w_u8(entity + 33, 0x8C);
            w_u8(model + 8, r_u8(model + 8) | 8);
            result = r_u8(entity + 32) | 0x80;
            w_u8(entity + 32, result);
            return result;
        case 68:
            w_u8(r_u32(entity + 8) + 9, 64);
            result = r_u8(entity + 32) | 0x20;
            w_u8(entity + 32, result);
            return result;
        case 66:
            w_u8(r_u32(entity + 8) + 9, 64);
            return 64;
        default:
            break;
    }
    w_u8(r_u32(entity + 8) + 9, 64);
    result = r_u8(entity + 32) | 0x80;
    w_u8(entity + 32, result);
    return result;
}

sint32 sub_801469E8(void)
{
    uint32 count, format, completed, unit;
    FUNCTION_MARKER(0x801469E8u, "FULL.PARK.OVL");
    count = r_u8(0x80149E04u);
    format = r_u32(0x80148BC8u);
    completed = r_u8(0x80149E08u);
    unit = r_u32(0x80116318u);
    return sf_park_batch_254.sub_80146A08(count, completed, format, unit);
}

uint32 sub_8014F6D0(uint32 entity)
{
    sint16 identity, type;
    uint32 row, model, value;
    FUNCTION_MARKER(0x8014F6D0, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    if (identity == 666)
        type = 666;
    else
    {
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        row = r_u32(0x80116B98) + 20 * r_u32(row);
        type = r_s16(row);
    }
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 0);
    sub_8014C94C(identity, 0);
    if (type == 17)
    {
        if (r_s16(0x80130C88) != 8)
        {
            model = r_u32(entity + 8);
            w_u8(model + 11, r_u8(model + 11) | 1);
        }
        model = r_u32(entity + 8);
        w_u8(model + 9, 64);
        value = r_u8(entity + 32) | 0x80;
    }
    else if (type == 25)
    {
        model = r_u32(entity + 8);
        w_u32(model + 24, 0);
        model = r_u32(entity + 8);
        w_u8(model + 9, 24);
        value = r_u8(entity + 32) | 0x80;
    }
    else if (type == 78)
    {
        model = r_u32(entity + 8);
        w_u8(model + 9, 64);
        value = r_u8(entity + 32) | 0x20;
    }
    else
        return type < 26 ? 8 : 64;
    w_u8(entity + 32, value);
    return value;
}

uint32 sub_8014F5CC(uint32 entity, sint32 type)
{
    uint32 model, flags, secondary_flags;
    sint16 identity;
    FUNCTION_MARKER(0x8014F5CC, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 0);
    sub_8014C94C(identity, 0);
    flags = r_u8(entity);
    model = r_u32(entity + 8);
    w_u8(entity, flags & 0x7F);
    w_u8(model + 11, r_u8(model + 11) | 0x80);
    if (type == 48 || type == 37 || type == 39 || type == 90)
    {
        model = r_u32(entity + 8);
        w_u8(model + 11, r_u8(model + 11) | 0x10);
        model = r_u32(entity + 8);
        w_u8(model + 8, r_u8(model + 8) | 8);
        model = r_u32(entity + 8);
        w_u8(model + 11, r_u8(model + 11) | 8);
    }
    secondary_flags = r_u8(entity + 1);
    flags = r_u8(entity);
    w_u8(entity, flags & 0xBF);
    w_u8(entity + 1, secondary_flags & 0x80);
    return sub_8015389C(entity, 1);
}

uint32 sub_8014FA84(uint32 entity, sint32 type)
{
    uint32 model, node, result;
    sint16 identity;
    FUNCTION_MARKER(0x8014FA84, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 0);
    sub_8014C94C(identity, 0);
    sub_8014EB54(entity);
    sub_8015389C(entity, 1);
    w_u8(entity, r_u8(entity) & 0x87);
    switch (type)
    {
        case 87:
            sub_8014E8C0(entity, 48);
            w_u32(r_u32(entity + 8) + 24, 0);
            w_u8(r_u32(entity + 8) + 9, 16);
            node = r_u32(entity + 24);
            w_u16(node + 6, 0x7FFF);
            w_u16(node + 8, 0x7FFF);
            return 0x7FFF;
        case 88:
            model = r_u32(entity + 8);
            w_u8(model + 8, r_u8(model + 8) | 8);
            return sub_80032784(entity, 0x8012C8B0, 0, 0);
        case 100:
            sub_80032784(entity, 0x8012C8B0, 0, 0);
            if (!r_u32(entity + 12))
            {
                model = r_u32(entity + 8);
                result = r_u8(model + 8) | 8;
                w_u8(model + 8, result);
                return result;
            }
            model = r_u32(entity + 8);
            w_u8(model + 10, r_u8(model + 10) | 0x20);
            node = r_u32(r_u32(entity + 8) + 16);
            w_u32(node + 40, r_u32(node + 40) | 0x8000);
            result = r_u8(entity) | 0x10;
            w_u8(entity, result);
            return result;
        case 108:
            sub_8014E804(entity, 386, 3783, 389);
            sub_80032784(entity, 0x8012C8B0, 0, 0);
            model = r_u32(entity + 8);
            w_u8(model + 10, r_u8(model + 10) | 0x20);
            node = r_u32(r_u32(entity + 8) + 16);
            w_u32(node + 40, r_u32(node + 40) | 0x8000);
            model = r_u32(entity + 8);
            result = r_u16(model + 20) | 0x1000;
            w_u16(model + 20, result);
            return result;
        default:
            w_u8(r_u32(entity + 8) + 9, 64);
            node = r_u32(entity + 24);
            w_u16(node + 6, 0x7FFF);
            w_u16(node + 8, 0x7FFF);
            return 0x7FFF;
    }
}

uint32 sub_8014F818(uint32 entity, sint32 type)
{
    uint32 flags, secondary_flags, model, node;
    FUNCTION_MARKER(0x8014F818, "FULL.INIT.OVL");
    sub_8014C94C(r_s16(entity + 2), 0);
    w_u8(entity + 34, 10);
    flags = r_u8(entity);
    secondary_flags = r_u8(entity + 1);
    w_u32(entity + 16, 0);
    w_u8(entity, flags & 0x7D);
    w_u8(entity + 1, secondary_flags & 0x7F);
    if (type == 32 || type == 55 || type == 45)
    {
        sub_80076990(r_u32(r_u32(entity + 8) + 16));
        node = r_u32(r_u32(entity + 8) + 16);
        w_u16(node + 58, 384);
        model = r_u32(entity + 8);
        w_u8(model + 10, r_u8(model + 10) | 0x20);
        node = r_u32(r_u32(entity + 8) + 16);
        w_u32(node + 40, r_u32(node + 40) | 0x8000);
        model = r_u32(entity + 8);
        w_u8(model + 11, r_u8(model + 11) | 8);
    }
    else if (type == 86)
    {
        model = r_u32(entity + 8);
        w_u8(entity + 33, 0xA0);
        w_u8(model + 10, r_u8(model + 10) | 0x20);
        node = r_u32(r_u32(entity + 8) + 16);
        w_u32(node + 40, r_u32(node + 40) | 0x8000);
    }
    if (type == 77 || type == 112)
    {
        flags = r_u8(entity);
        model = r_u32(entity + 8);
        w_u8(entity, flags | 1);
        w_u32(model + 24, 0);
        model = r_u32(entity + 8);
        w_u8(model + 9, 23);
        w_u8(entity + 32, r_u8(entity + 32) | 0x20);
    }
    else
    {
        flags = r_u8(entity);
        w_u8(entity, (uint32)type - 81 < 2 ? flags | 1 : flags & 0xFE);
        w_u32(r_u32(entity + 8) + 24, 0);
        w_u8(r_u32(entity + 8) + 9, 21);
    }
    flags = r_u8(r_u32(entity + 8) + 10) & 8;
    secondary_flags = r_u8(entity + 32);
    w_u8(entity + 32, flags != 0 ? secondary_flags | 0x80 : secondary_flags & 0x7F);
    if (type != 86)
        sub_80032784(entity, 0x8012C8B0, 0, 0);
    else
    {
        if (r_s16(0x80130C88) != 6)
            w_u8(entity + 32, r_u8(entity + 32) | 0x80);
        node = r_u32(entity + 24);
        w_u16(node + 6, 0x7FFF);
        w_u16(node + 8, 0x7FFF);
    }
    return sub_8014E748(entity, 32, 16, 32);
}

static uint32 sf_entity_event_read(uint32 address, uint32 width)
{
    uint32 value = 0u;
    memcpy(&value, sf_draft_guest_ptr(address), width);
    return value;
}

uint32 sf_character_event_read(uint32 address, uint32 width)
{
    XportMemoryRegion region;
    uint32 offset, value = 0u;
    void *pointer = sf_draft_guest_ptr(address);
    if (pointer != NULL && !xport_memory_pointer_identity(pointer, width, &region, &offset))
        memcpy(&value, pointer, width);
    else
        value = width == 1u ? r_u8(address) : width == 2u ? r_u16(address) : r_u32(address);
    return value;
}

void sf_character_event_write(uint32 address, uint32 value, uint32 width)
{
    XportMemoryRegion region;
    uint32 offset;
    void *pointer = sf_draft_guest_ptr(address);
    if (pointer != NULL && !xport_memory_pointer_identity(pointer, width, &region, &offset))
        memcpy(pointer, &value, width);
    else if (width == 1u)
        w_u8(address, (uint8)value);
    else if (width == 2u)
        w_u16(address, (uint16)value);
    else
        w_u32(address, value);
}

static uint32 sf_event_8008FD64_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner, table, actor, row, types, code, flags, result, state, model, other, output, value;
    sint32 identity, type, position[3], other_position[3];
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
            return sub_8014F444(actor, type);
        case 5:
            return sub_80073DD8(actor);
        case 6:
            return sub_80073D88(actor, 1, 0, 1, 1);
        case 10:
            result = r_u32(actor + 12);
            if (!result)
                return result;
            result = r_s16(r_u32(r_u32(0x80116B9C) + 24) + 8);
            if ((sint32)result <= 0)
                return result;
            return sub_8008F964(actor, type);
        case 18:
            other = r_u32(0x80116B9C);
            result = sub_80022B6C(actor, other, 0, 1, 1) & 0xFF;
            if (!result)
                return result;
            sub_8008C358(r_s16(actor + 2), 2);
            identity = r_s16(actor + 2);
            owner = r_u32(0x80116AB0);
            return sub_80015364(35, 3, identity, owner, 0, 0, 0, 0);
        case 19:
            identity = r_s16(actor + 2);
            owner = r_u32(0x80116AB0);
            sub_80015364(25, 3, identity, owner, 0, 0, 0, 0);
            return sub_8008C464(r_s16(actor + 2));
        case 20:
            if (type == 13)
            {
                result = r_u32(actor) & 12;
                if (result)
                    return result;
                return sub_8008F8B0(actor, 13);
            }
            result = r_u32(actor) & 24;
            if (result)
                return result;
            owner = (local_event ? (uint32)local_event->subject : r_u32(event + 4));
            table = r_u32(0x80115CCC);
            other = r_u32(table + 76 * owner + 52);
            result = sub_80022B6C(actor, other, 0, 1, 0) & 0xFF;
            if (result)
                return result;
            return sub_8008F8B0(actor, type);
        case 26:
            w_u32(actor + 4, r_u32(0x80116A88));
            if (type == 13)
                return 13;
            flags = r_u8(actor);
            if (!(flags & 8))
                return 0;
            owner = (local_event ? (uint32)local_event->subject : r_u32(event + 4));
            table = r_u32(0x80115CCC);
            row = table + 76 * owner;
            other = r_u32(row + 52);
            if (!(flags & 1))
                return row;
            position[0] = r_s32(r_u32(r_u32(actor + 8) + 12) + 20);
            position[1] = r_s32(r_u32(r_u32(actor + 8) + 12) + 24);
            position[2] = r_s32(r_u32(r_u32(actor + 8) + 12) + 28);
            position[1] = 0 - (uint32)position[1];
            other_position[0] = r_s32(r_u32(r_u32(other + 8) + 12) + 20);
            other_position[1] = r_s32(r_u32(r_u32(other + 8) + 12) + 24);
            other_position[2] = r_s32(r_u32(r_u32(other + 8) + 12) + 28);
            other_position[1] = 0 - (uint32)other_position[1];
            if (other_position[1] >= position[1])
                return 0;
            flags = r_u8(actor);
            state = r_u32(actor + 12);
            w_u32(actor + 4, 0);
            w_u8(actor, flags & 0xFE);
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
            return 1;
        case 27:
            flags = r_u8(actor);
            result = flags & 0xEF;
            if (flags & 16)
                w_u8(actor, result);
            return result;
        case 35:
        case 39:
            flags = r_u8(actor);
            if (flags & 16)
                return sub_8008D56C(r_s16(actor + 2), type);
            if (flags & 8)
                return 8;
            sub_8008CA44(r_s16(actor + 2));
            if (type == 64)
            {
                owner = (local_event ? (uint32)local_event->subject : r_u32(event + 4));
                if (owner != 666)
                {
                    table = r_u32(0x80115CCC);
                    row = r_u32(table + 76 * owner);
                    types = r_u32(0x80116B98);
                    if (r_s16(types + 20 * row) == 65)
                    {
                        flags = r_u8(actor);
                        state = r_u32(actor + 12);
                        w_u8(actor, flags | 128);
                        w_u32(state + 364, 0);
                        flags = r_u8(actor + 1);
                        state = r_u32(actor + 12);
                        w_u32(state + 356, (flags & 0x7F) - 1);
                    }
                }
            }
            value = r_u32(actor + 4);
            if (value >= r_u32(0x80116A88))
            {
                if (type == 13)
                    sub_8006C620(136, 0, 1);
                identity = r_s16(actor + 2);
                owner = r_u32(0x80116AB0);
                sub_80015364(37, 5, identity, owner, 0, 0, 0, 0);
                w_u8(actor, r_u8(actor) | 2);
            }
            return sub_8008F8B0(actor, type);
        case 41:
        case 42:
            position[0] = r_s32(r_u32(r_u32(actor + 8) + 12) + 20);
            position[1] = r_s32(r_u32(r_u32(actor + 8) + 12) + 24);
            position[2] = r_s32(r_u32(r_u32(actor + 8) + 12) + 28);
            position[1] = 0 - (uint32)position[1];
            if (code == 41)
            {
                output = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
                w_u32(output, position[1]);
                state = r_u32(actor + 12);
                output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
                value = r_u32(state + 356);
                flags = r_u8(actor);
                result = flags | (value << 8);
                w_u16(output, result);
                return result;
            }
            output = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            position[1] = restore ? (sint32)sf_event_restore_read_native(restore, 0, 4) : r_s32(output);
            model = r_u32(r_u32(actor + 8) + 12);
            sf_model_translation_native(model, 0, position);
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            w_u8(actor, (restore ? sf_event_restore_read_native(restore, 0, 1) : r_u8(output)));
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            state = r_u32(actor + 12);
            value = (restore ? sf_event_restore_read_native(restore, 1, 1) : r_u8(output + 1));
            w_u32(state + 356, value);
            state = r_u32(actor + 12);
            w_u32(state + 364, r_u32(state + 356) != 0);
            if (type == 64)
            {
                value = sub_80022994(actor);
                value = sub_80022AE8(actor, value - 1);
                if (value & 0xFF)
                    w_u32(r_u32(actor + 12) + 364, 1);
            }
            result = r_u8(actor) & 8;
            if (!result)
                return result;
            identity = r_s16(actor + 2);
            return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
        default:
            return 0x80090474;
    }
}

uint32 sub_8008FD64(uint32 event)
{
    FUNCTION_MARKER(0x8008FD64, "SCUS_942.40");
    return sf_event_8008FD64_values(event, NULL, NULL);
}

uint32 sf_event_8008FD64_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_8008FD64_values(0, event, restore);
}

static void sf_event_8002EB38_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner, table, entity, type_word, kind, state, model, flags, secondary_flags;
    uint32 position[3], other_position[4], effect_position[3], distance, replacement, parent;
    sint32 identity, type, parent_identity, source_identity;
    uint32 source;
    sint16 left, right;
    uint8 dispose[1];
    int finished, in_range;
    owner = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8u));
    table = r_u32(0x80115CCCu);
    entity = r_u32(table + 76u * owner + 52u);
    identity = r_s16(entity + 2u);
    type_word = 666u;
    if (identity != 666)
    {
        state = r_u32(table + 76u * (uint32)identity);
        model = r_u32(0x80116B98u);
        type_word = r_u16(model + 20u * state);
    }
    type = (sint16)type_word;
    kind = (local_event ? local_event->kind : r_u16(event_address));
    switch (kind)
    {
        case 2:
            sub_80150C64(entity, type);
            return;
        case 5:
            w_u8(entity, r_u8(entity) & 0xBFu);
            if ((r_u32(entity) & 0x88u) == 0x80u && type == 44)
                sub_8002E344(entity);
            sub_80073DF8((sint32)entity);
            sub_80073DD8((sint32)entity);
            return;
        case 6:
            w_u8(entity, r_u8(entity) | 0x40u);
            if ((r_u32(entity) & 0x88u) == 0x80u && type == 44)
            {
                sub_8002E230(entity);
                identity = r_s16(entity + 2u);
                sub_80015364(10u, 4u, identity, identity, 0, 0, 0, 0);
            }
            sub_80073CD8((sint32)entity, 1, 0, 0);
            sub_80073D88((sint32)entity, 1, 0, 1, type == 44);
            return;
        case 10:
            if (r_u32(entity + 12u) == 0u || (r_u8(entity) & 8u) == 0u)
                return;
            finished = 0;
            if (type == 61 || type == 102)
            {
                if ((r_u32(0x80116A88u) & 3u) == (r_u16(entity + 2u) & 3u))
                {
                    position[0] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
                    position[1] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
                    position[2] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
                    position[1] = 0u - position[1];
                    sf_effect_trail_native(-1, position, 2048, 0);
                }
                state = r_u32(entity + 12u);
                other_position[0] = r_u32(state + 32u);
                other_position[1] = r_u32(state + 36u);
                other_position[2] = r_u32(state + 40u);
                other_position[3] = r_u32(state + 44u);
                if ((sint32)other_position[1] <= 0)
                {
                    effect_position[0] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
                    effect_position[1] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
                    effect_position[2] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
                    effect_position[1] = 0u - effect_position[1];
                    sf_effect_trail_native(-1, effect_position, 4096, 0);
                    sub_80048A70((sint32)entity);
                    secondary_flags = r_u8(entity + 35u);
                    flags = r_u8(entity);
                    w_u8(entity + 35u, secondary_flags | 2u);
                    w_u8(entity, flags & 0xF7u);
                    finished = 1;
                }
            }
            else if (type == 44)
            {
                position[0] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
                position[1] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
                position[2] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
                position[1] = 0u - position[1];
                if ((r_u32(0x80116A88u) & 3u) == (r_u16(entity + 2u) & 3u))
                    sf_effect_trail_native(-1, position, 4096, 0);
                state = r_u32(entity + 12u);
                if ((r_u32(state + 404u) & 4u) != 0u)
                {
                    sint32 scale = r_s32(state + 36u);
                    sf_sound_spatial_native(0, 1, entity, 0, &left, &right);
                    left = (sint16)((sint32)((uint32)(sint32)left * (uint32)(scale >> 9)) >> 7);
                    sub_8006C0E8(0, 1u, (uint32)(sint32)left, (uint32)(sint32)right);
                }
                if (r_u8(0x80116B70u) != 0u)
                {
                    state = r_u32(r_u32(0x80116B9Cu) + 12u);
                    other_position[0] = r_u32(state);
                    other_position[1] = r_u32(state + 4u);
                    other_position[2] = r_u32(state + 8u);
                    other_position[3] = r_u32(state + 12u);
                    sf_vector_planar_distance_native(position, other_position, &distance);
                    if (distance < 256u && r_s16(r_u32(r_u32(0x80116B9Cu) + 24u) + 8u) > 0 && r_u8(0x801169C0u) == 0u)
                        sub_80015364(13u, 4u, 666, (sint32)r_u32(0x80116AB0u), 0, 0, 0, 0);
                }
                state = r_u32(entity + 12u);
                in_range = 0;
                if ((r_u8(state + 264u) != 0u && (r_u32(state + 404u) & 0x100000u) != 0u) || r_u8(state + 257u) == 0u)
                {
                    in_range = r_u32(state + 32u) + 0x2000u < 0x4001u && r_u32(state + 36u) + 0x2000u < 0x4001u && r_u32(state + 40u) + 0x2000u < 0x4001u && r_u32(state + 160u) + 0x2000u < 0x4001u && r_u32(state + 164u) + 0x2000u < 0x4001u && r_u32(state + 168u) + 0x2000u < 0x4001u;
                }
                if (in_range)
                {
                    replacement = sub_8002A634(r_s16(entity + 2u), 56);
                    flags = r_u8(entity);
                    secondary_flags = r_u8(entity + 32u);
                    w_u8(entity, flags & 0xF7u);
                    w_u8(entity + 32u, secondary_flags | 0x80u);
                    w_u8(replacement + 32u, r_u8(replacement + 32u) | 0x80u);
                    identity = r_s16(entity + 2u);
                    table = r_u32(0x80115CCCu);
                    parent_identity = r_s16(table + 76u * (uint32)identity + 48u);
                    parent = 0u;
                    if (parent_identity != -1)
                    {
                        parent = r_u32(table + 76u * (uint32)parent_identity + 52u);
                        w_u8(parent + 32u, r_u8(parent + 32u) | 0x80u);
                    }
                    sub_80048A70((sint32)entity);
                    w_u8(entity, r_u8(entity) & 0xF7u);
                    sub_8002E230(entity);
                    sub_8002EAF8(entity);
                    parent_identity = r_s16(replacement + 2u);
                    identity = r_s16(entity + 2u);
                    if (parent_identity != identity)
                        sub_8002EAF8(replacement);
                    if (parent != 0u)
                        sub_8002EAF8(parent);
                    finished = 1;
                }
            }
            if (!finished)
            {
                identity = r_s16(entity + 2u);
                sub_80015364(10u, 4u, identity, identity, 0, 0, 0, 0);
            }
            return;
        case 13:
            if (r_s16(r_u32(entity + 24u) + 8u) > 0)
            {
                if (type == 44 || type == 56)
                    sub_8002E55C(entity, (sint16)type);
                else if (type != 33 && type_word - 102u >= 2u)
                {
                    identity = r_s16(entity + 2u);
                    source_identity = (local_event ? (sint16)(uint16)(uint32)local_event->subject : r_s16(event_address + 4u));
                    sub_8006A080((sint16)identity, (sint16)source_identity);
                }
                if (type == 66 && r_s16(r_u32(entity + 24u) + 8u) != 0x7FFF)
                    sf_park2_batch_80.sub_80146958(entity, (uint16)(local_event ? (uint32)local_event->subject : r_u32(event_address + 4u)));
                return;
            }
            if ((r_u8(entity) & 0x80u) != 0u)
                return;
            dispose[0] = 1u;
            w_u8(entity, r_u8(entity) | 0x80u);
            if (type == 69)
            {
                dispose[0] = 0u;
                source = (local_event ? (uint32)local_event->subject : r_u32(event_address + 4u));
                sub_8002DE00(entity);
            }
            else if (type == 33 || type == 61 || type_word - 102u < 2u)
            {
                source = (local_event ? (uint32)local_event->subject : r_u32(event_address + 4u));
                sf_actor_random_impulse_native(entity, (sint16)type, (sint32)source, dispose);
            }
            else if (type == 44 || type == 56)
            {
                dispose[0] = 0u;
                source = (local_event ? (uint32)local_event->subject : r_u32(event_address + 4u));
                sub_8002E6F4(entity, (sint16)type, (sint32)source);
            }
            else
            {
                if (type == 66)
                {
                    identity = r_s16(entity + 2u);
                    table = r_u32(0x80115CCCu);
                    parent_identity = r_s16(table + 76u * (uint32)identity + 48u);
                    parent = r_u32(table + 76u * (uint32)parent_identity + 52u);
                    w_u16(r_u32(parent + 24u) + 8u, 1u);
                    sub_80015364(13u, 4u, r_s16(entity + 2u), parent_identity, 0, 0, 0, 0);
                    sf_park2_batch_63.sub_801468D8(entity);
                }
                identity = r_s16(entity + 2u);
                source_identity = (local_event ? (sint16)(uint16)(uint32)local_event->subject : r_s16(event_address + 4u));
                sub_8006A080((sint16)identity, (sint16)source_identity);
            }
            if (dispose[0] == 0u)
                return;
            model = r_u32(entity + 8u);
            break;
        case 26:
            if ((r_u8(entity) & 8u) != 0u && type == 44 && r_u8(0x80116B70u) != 0u)
            {
                flags = r_u8(0x801169C0u);
                w_u8(0x80116B70u, 0u);
                if (flags != 0u)
                    w_u8(0x801169C0u, 2u);
                sub_8006A330(r_u32(0x80116B9Cu), entity, 17);
            }
            return;
        case 42:
            if (r_s16(r_u32(entity + 24u) + 8u) > 0)
                return;
            flags = r_u8(entity);
            model = r_u32(entity + 8u);
            w_u8(entity, flags | 0x80u);
            break;
        default:
            return;
    }
    if ((r_u8(model + 10u) & 8u) != 0u)
        sub_800D8F60(model);
    else
    {
        w_u8(entity + 35u, r_u8(entity + 35u) | 2u);
        sub_8002A404(entity);
    }
}

void sub_8002EB38(uint32 event_address)
{
    FUNCTION_MARKER(0x8002EB38, "SCUS_942.40");
    sf_event_8002EB38_values(event_address, NULL, NULL);
}

void sf_event_8002EB38_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_event_8002EB38_values(0, event, restore);
}

static void sf_event_8002AFF0_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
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
            sub_8014F5CC(actor, type);
            break;
        case 5:
            sub_80073DD8((sint32)actor);
            w_u8(actor, r_u8(actor) & 0xBFu);
            if (type == 48 || type == 37 || type == 39 || type == 90)
            {
                sub_80050078(r_s16(actor + 2u));
                sub_8002AFB4((sint32)actor);
            }
            break;
        case 6:
        {
            uint32 position[3];
            uint32 node;
            sint32 magnitude;
            sint32 mode = 0;
            sub_80073D88((sint32)actor, 1, 0, 0, 1);
            node = r_u32(r_u32(actor + 8u) + 12u);
            position[0] = r_u32(node + 20u);
            node = r_u32(r_u32(actor + 8u) + 12u);
            position[1] = r_u32(node + 24u);
            node = r_u32(r_u32(actor + 8u) + 12u);
            position[2] = r_u32(node + 28u);
            position[1] = 0u - position[1];
            w_u8(actor, (r_u8(actor) & 0x7Fu) | 0x40u);
            if (type == 48)
                magnitude = 2457;
            else if (type == 37)
                magnitude = 2048;
            else if (type == 39)
                magnitude = 1228;
            else if (type == 90)
            {
                magnitude = 300;
                mode = 3;
            }
            else
                break;
            sf_effect_impact_native(r_s16(actor + 2u), position, magnitude, mode);
            sub_8002AF78((sint32)actor);
        }
        break;
        case 26:
            if (r_s16(r_u32(r_u32(0x80116B9Cu) + 24u) + 8u) > 0 && !r_u8(0x801169C0u))
            {
                sint32 player = r_s32(0x80116AB0u);
                sub_80015364(13u, 4u, 666, player, 0, 0, 0, 0);
            }
            break;
        case 42:
            if (r_s16(r_u32(actor + 24u) + 8u) > 0)
                break;
        case 20:
        {
            uint32 flags = r_u8(actor + 35u);
            uint32 state = r_u32(actor + 24u);
            w_u8(actor + 35u, flags | 2u);
            w_u16(state + 8u, 0xFFFFu);
        }
        break;
        default:
            break;
    }
}

void sub_8002AFF0(uint32 event_address)
{
    FUNCTION_MARKER(0x8002AFF0, "SCUS_942.40");
    sf_event_8002AFF0_values(event_address, NULL, NULL);
}

void sf_event_8002AFF0_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_event_8002AFF0_values(0, event, restore);
}

static void sf_item_event_core(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint32 *height, uint16 *saved_flags, uint8 *restore)
{
    uint32 table, owner, entity, flags, model, callback, other, kind, event_kind;
    uint32 position[3], player_position[4], index, y, result;
    sint32 identity, type;
    owner = local_event ? (uint32)local_event->owner : r_u32(event_address + 8);
    table = r_u32(0x80115CCC);
    entity = r_u32(table + 76 * owner + 52);
    identity = r_s16(entity + 2);
    type = 666;
    if (identity != 666)
    {
        result = r_u32(table + 76 * (uint32)identity);
        other = r_u32(0x80116B98);
        type = r_s16(other + 20 * result);
    }
    kind = local_event ? local_event->kind : r_u16(event_address);
    switch (kind)
    {
        case 2:
            sub_8014FA84(entity, type);
            return;
        case 5:
            if (type == 88 && (r_u8(entity) & 0x20) == 0)
                return;
            sub_80073DF8((sint32)entity);
            sub_80073DD8((sint32)entity);
            return;
        case 6:
            if (type == 88 && (r_u8(entity) & 0x20) == 0)
                return;
            sub_80073CD8((sint32)entity, 1, 0, type == 88 || type == 100 ? 1 : 0);
            sub_80073D88((sint32)entity, 1, 0, 1, 0);
            return;
        case 10:
            if (r_u32(entity + 12) != 0)
                sf_actor_sequence_callback_native(type == 100 ? 0x80148BD4 : 0x80148588, entity);
            return;
        case 18:
            flags = r_u8(entity);
            w_u8(entity, flags | 0x40);
            if ((flags & 0x20) != 0)
                return;
            if ((flags & 0x10) == 0 || (type != 100 && type != 108))
                sub_8008C358(r_s16(entity + 2), 3);
            if ((r_u8(entity) & 0x10) == 0)
            {
                position[0] = r_u32(r_u32(r_u32(entity + 8) + 12) + 20);
                y = r_u32(r_u32(r_u32(entity + 8) + 12) + 24);
                model = r_u32(r_u32(entity + 8) + 12);
                other = r_u32(0x80116B9C);
                position[2] = r_u32(model + 28);
                position[1] = 0 - y;
                model = r_u32(other + 12);
                for (index = 0; index < 4; ++index)
                    player_position[index] = r_u32(model + 268 + 4 * index);
                event_kind = (sint32)position[1] < (sint32)(player_position[1] + 105) && type != 108 ? 36 : 20;
                sub_80015364(event_kind, 4, r_s16(entity + 2), (sint32)r_u32(0x80116AB0), 0, 0, 0, 0);
            }
            else
            {
                callback = r_u32(0x8011638C);
                if (callback != 0 && type == 88)
                {
                    result = sf_item_lookup_callback_native(callback, r_s16(entity + 2), 88);
                    if (result != 0)
                        sub_80085D04(result, 0);
                }
            }
            return;
        case 19:
            flags = r_u8(entity);
            w_u8(entity, flags & 0xBF);
            if ((flags & 0x20) != 0)
                return;
            if ((flags & 0x10) == 0 || (type != 100 && type != 108))
                sub_8008C464(r_s16(entity + 2));
            if ((r_u8(entity) & 0x10) == 0)
                sub_80015364(25, 3, r_s16(entity + 2), (sint32)r_u32(0x80116AB0), 0, 0, 0, 0);
            return;
        case 20:
        case 36:
        case 39:
            if ((r_u32(entity) & 0x30) != 0)
                return;
            flags = r_u8(entity);
            identity = r_s16(entity + 2);
            w_u8(entity, flags | 0x20);
            sf_actor_identity_callback_native(r_u32(0x801163AC), (sint16)identity);
            position[0] = r_u32(r_u32(r_u32(entity + 8) + 12) + 20);
            y = r_u32(r_u32(r_u32(entity + 8) + 12) + 24);
            position[2] = r_u32(r_u32(r_u32(entity + 8) + 12) + 28);
            position[1] = 0 - y;
            sf_sound_play_position_native(1, 20, 0, position);
            if (type == 88)
            {
                model = r_u32(entity + 8);
                w_u8(model + 8, r_u8(model + 8) & 0xF7);
                sub_80073CD8((sint32)entity, 1, 0, 1);
                sub_80073D88((sint32)entity, 1, 0, 1, 0);
            }
            else
            {
                model = r_u32(entity + 8);
                if ((r_u8(model + 10) & 8) != 0)
                    sub_800D8F60(model);
                sub_800CD1EC(entity);
            }
            sub_8008CA44(r_s16(entity + 2));
            return;
        case 41:
            y = 0;
            if (r_u32(entity + 12) != 0 && (type == 100 || type == 108))
            {
                position[0] = r_u32(r_u32(r_u32(entity + 8) + 12) + 20);
                y = r_u32(r_u32(r_u32(entity + 8) + 12) + 24);
                position[2] = r_u32(r_u32(r_u32(entity + 8) + 12) + 28);
                y = 0 - y;
            }
            if (height)
                *height = y;
            else
            {
                other = local_event ? (uint32)local_event->payload[0] : r_u32(event_address + 12);
                w_u32(other, y);
            }
            other = saved_flags ? 0 : local_event ? (uint32)local_event->payload[1] : r_u32(event_address + 16);
            flags = r_u8(entity);
            if (saved_flags)
                *saved_flags = (uint16)flags;
            else
                w_u16(other, (uint16)flags);
            return;
        case 42:
            if (restore)
                flags = sf_event_restore_read_native(restore, 0, 2);
            else if (saved_flags)
                flags = *saved_flags;
            else
            {
                other = local_event ? (uint32)local_event->payload[1] : r_u32(event_address + 16);
                flags = r_u16(other);
            }
            model = r_u32(entity + 12);
            w_u8(entity, flags);
            if (model != 0)
            {
                if (type == 100)
                {
                    if ((flags & 8) != 0)
                    {
                        result = (uint32)sub_80022994((sint32)entity);
                        w_u32(r_u32(entity + 12) + 356, result - 1);
                        w_u32(r_u32(entity + 12) + 364, 0);
                        sf_actor_sequence_callback_native(0x80148B58, entity);
                    }
                }
                else if (type == 108)
                {
                    y = r_u32(entity + 4);
                    if (restore)
                        result = sf_event_restore_read_native(restore, 0, 4);
                    else if (height)
                        result = *height;
                    else
                    {
                        other = local_event ? (uint32)local_event->payload[0] : r_u32(event_address + 12);
                        result = r_u32(other);
                    }
                    if ((sint32)result >= (sint32)y)
                        w_u8(entity + 35, (r_u8(entity + 35) & 0xFB) | 2);
                }
                else
                    return;
                position[0] = r_u32(r_u32(r_u32(entity + 8) + 12) + 20);
                y = r_u32(r_u32(r_u32(entity + 8) + 12) + 24);
                position[2] = r_u32(r_u32(r_u32(entity + 8) + 12) + 28);
                position[1] = 0 - y;
                if (restore)
                    position[1] = sf_event_restore_read_native(restore, 0, 4);
                else if (height)
                    position[1] = *height;
                else
                {
                    other = local_event ? (uint32)local_event->payload[0] : r_u32(event_address + 12);
                    position[1] = r_u32(other);
                }
                sf_model_set_position_native(r_u32(r_u32(entity + 8) + 12), 0, position);
            }
            if (type != 88)
            {
                model = r_u32(entity + 8);
                if ((r_u8(model + 10) & 8) != 0 && (r_u32(entity) & 0x28) == 0x20)
                    sub_800D8F60(model);
            }
            return;
    }
}

void sub_80090624(uint32 event_address)
{
    FUNCTION_MARKER(0x80090624, "SCUS_942.40");
    sf_item_event_core(event_address, NULL, NULL, NULL, NULL);
}

void sf_item_event_native(const SF_LOCAL_EVENT *event, uint32 *height, uint16 *flags)
{
    sf_item_event_core(0, event, height, flags, NULL);
}

static void sf_event_8002B38C_values(uint32 event_address, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 table, entity, owner, model, player, node, flags, position[3], type_index, types;
    uint32 kind, entity_y, player_y;
    sint32 identity, type, damage, health;
    owner = (local_event ? (uint32)local_event->owner : r_u32(event_address + 8u));
    table = r_u32(0x80115CCCu);
    entity = r_u32(table + 76u * owner + 52u);
    identity = r_s16(entity + 2u);
    if (identity == 666)
        type = 666;
    else
    {
        type_index = r_u32(table + 76u * (uint32)identity);
        types = r_u32(0x80116B98u);
        type = r_s16(types + 20u * type_index);
    }
    kind = (local_event ? local_event->kind : r_u16(event_address));
    switch (kind)
    {
        case 2:
            sub_8014F818(entity, type);
            return;
        case 5:
            if (type == 86)
                return;
            if ((r_u8(r_u32(entity + 8u) + 10u) & 8u) != 0u)
                sub_80073DF8((sint32)entity);
            else
                sub_80073E20((sint32)entity);
            if ((r_u8(entity) & 1u) == 0u)
                sub_80073DD8((sint32)entity);
            return;
        case 6:
            if (type == 86)
                return;
            if ((r_u8(r_u32(entity + 8u) + 10u) & 8u) != 0u)
                sub_80073CD8((sint32)entity, 1, 0, 0);
            else
                sub_80073D30((sint32)entity, 1, 0, 0);
            if ((r_u8(entity) & 1u) == 0u)
                sub_80073D88((sint32)entity, 1, 0, type == 86 && r_s16(0x80130C88u) == 6 ? 0 : 1, 1);
            return;
        case 26:
            if (r_s16(r_u32(entity + 24u) + 8u) <= 0)
                return;
            if (type == 32)
            {
                identity = r_s16(entity + 2u);
                player = r_u32(0x80116AB0u);
                sub_80015364(26u, 4u, identity, (sint32)player, 0, 0, 0, 0);
                return;
            }
            if (type == 85)
                return;
            /* retain all three coordinate reads in original order */
            position[0] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
            entity_y = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
            model = r_u32(r_u32(entity + 8u) + 12u);
            player = r_u32(0x80116B9Cu);
            position[2] = r_u32(model + 28u);
            entity_y = 0u - entity_y;
            position[0] = r_u32(r_u32(r_u32(player + 8u) + 12u) + 20u);
            player_y = r_u32(r_u32(r_u32(player + 8u) + 12u) + 24u);
            position[2] = r_u32(r_u32(r_u32(player + 8u) + 12u) + 28u);
            player_y = 0u - player_y;
            if (type != 45)
            {
                if (type != 55 && (sint32)entity_y >= (sint32)(player_y + 105u))
                    return;
                node = r_u32(player + 16u);
                flags = r_u32(node);
                if ((flags & 8u) == 0u && r_u8(node + 8u) != 8u && (flags & 0x400u) == 0u)
                    return;
            }
            damage = (local_event ? (sint16)(uint16)(uint32)local_event->subject : r_s16(event_address + 4u));
            node = r_u32(entity + 24u);
            identity = r_s16(entity + 2u);
            health = r_s16(node + 8u);
            sub_80069CB0(-1, damage, identity, health, 15u);
            return;
        case 42:
            if (r_s16(r_u32(entity + 24u) + 8u) > 0)
                return;
            w_u8(entity + 1u, r_u8(entity + 1u) | 0x80u);
            /* fall through to the death-state update */
        case 13:
            if (r_s16(r_u32(entity + 24u) + 8u) > 0)
                return;
            flags = r_u8(entity);
            if ((flags & 0x80u) != 0u)
                return;
            model = r_u32(entity + 8u);
            w_u8(entity, flags | 0x80u);
            if ((r_u8(model + 10u) & 8u) != 0u)
                sub_800D8F60((sint32)model);
            else
                w_u8(entity + 35u, r_u8(entity + 35u) | 2u);
            if (type == 112 && (local_event ? local_event->kind : r_u16(event_address)) == 13u)
            {
                position[0] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
                position[1] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
                position[2] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
                position[1] = 0u - position[1];
                sf_persistent_explosion_native((local_event ? (sint32)(uint32)local_event->subject : r_s32(event_address + 4u)), position, 0);
            }
            return;
    }
}

void sub_8002B38C(uint32 event_address)
{
    FUNCTION_MARKER(0x8002B38C, "SCUS_942.40");
    sf_event_8002B38C_values(event_address, NULL, NULL);
}

void sf_event_8002B38C_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_event_8002B38C_values(0, event, restore);
}

sint32 sub_8002234C(uint32 resource)
{
    uint32 transform;
    FUNCTION_MARKER(0x8002234Cu, "SCUS_942.40");
    sf_transform_allocate_native(&transform);
    sub_800D8CDC(resource, transform, 0x01300000u, 0x8011922Cu);
    sub_80082234(resource, r_u32(0x8011922Cu));
    w_u16(resource + 2u, 240);
    return sub_80081DBC(r_u32(0x8011922Cu));
}

sint32 sub_80082234(uint32 resource, uint32 object)
{
    uint32 index, slot, offset, page;
    FUNCTION_MARKER(0x80082234u, "SCUS_942.40");
    if (r_u16(resource + 2u) != 0xFFFFu)
    {
        w_u16(resource + 2u, 0xFFFFu);
        for (index = 4u; index != 0u; --index)
            w_u32(resource + 140u + 4u * (index - 1u), resource + ((index - 1u) << 16));
        for (index = 0u; index < 33u; ++index)
        {
            slot = resource + 4u + 4u * index;
            offset = r_u32(slot);
            page = offset >> 14;
            if ((sint32)offset > 0)
            {
                if (page >= 4u)
                    sub_800DDC34(1, 0u, 0x80012350u, 1285);
                w_u32(slot, r_u32(resource + 140u + (page << 2)) + (offset & 0x3FFFu));
            }
        }
    }
    return sub_800D2850(resource, r_u32(object + 16u));
}

void sub_80148740(uint32 enabled)
{
    FUNCTION_MARKER(0x80148740u, "FULL.TITLE.OVL");
    if (enabled != 0u)
    {
        sub_80147A70();
        w_u32(0x8014A8B0u, 8u);
    }
}

uint32 sub_80148770(void)
{
    uint32 started, selection;
    sint32 status;
    FUNCTION_MARKER(0x80148770u, "FULL.TITLE.OVL");
    sub_8006BC98(5, 1u, 0, 0u);
    sub_801486A8();
    sub_800848D4(r_u32(0x8014B5A0u), 210);
    if (r_u32(0x8014A8F0u) != 2u)
        sub_80044848(7);
    selection = r_u32(0x8014A8F0u);
    if (selection == 1u)
    {
        status = sf_load_game_payload_native();
        if (status == 1)
        {
            sub_80147A70();
            w_u32(0x8014A8B0u, 9u);
            return 9u;
        }
        SF_DEBUG_OUTPUT(fprintf(stderr, status == 0 ? "SF: No native save found\n" : "SF: Native save is invalid or unavailable\n"));
        w_u32(0x8014B468u, 1u);
        return status;
    }
    if (selection == 2u)
        return sub_8014775C(6u);
    if (selection != 0u)
        return (sint32)selection < 2;
    if (r_u8(0x801168D0u))
    {
        started = VSync(-1);
        sub_8006C620(177, 0, 1);
        while (((uint32)sub_8006C180() & 0xFFu) != 0u)
        {
            if ((sint32)((uint32)VSync(-1) - started) >= 2000)
                break;
        }
    }
    sub_80148740(1u);
    return 8u;
}

uint32 sub_800686E4(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x800686E4u, "SCUS_942.40");
    previous = r_u32(0x8011600Cu);
    w_u32(0x8011600Cu, value);
    return previous;
}

uint32 sub_800686F4(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x800686F4u, "SCUS_942.40");
    previous = r_u32(0x80116010u);
    w_u32(0x80116010u, value);
    return previous;
}

uint32 sub_8006D6E0(uint32 first, uint32 second)
{
    uint32 timestamp;
    FUNCTION_MARKER(0x8006D6E0u, "SCUS_942.40");
    timestamp = r_u32(0x801169A4u);
    w_u32(0x80116810u, first);
    w_u32(0x80116814u, second);
    w_u8(0x80116818u, 0u);
    w_u32(0x8011680Cu, 60u);
    w_u32(0x80116808u, timestamp);
    return 60u;
}

uint32 sub_80147F8C(void)
{
    uint32 first[4], second[4], position[4];
    uint32 index, object, source;
    FUNCTION_MARKER(0x80147F8Cu, "PARK.OVL");
    first[0] = r_u32(0x801469A8u);
    first[1] = r_u32(0x801469ACu);
    first[2] = r_u32(0x801469B0u);
    first[3] = r_u32(0x801469B4u);
    index = r_u32(0x80116AB0u);
    second[0] = r_u32(0x801469B8u);
    second[1] = r_u32(0x801469BCu);
    second[2] = r_u32(0x801469C0u);
    second[3] = r_u32(0x801469C4u);
    object = r_u32(r_u32(0x80115CCCu) + 76u * index + 52u);
    source = r_u32(object + 12u);
    position[0] = r_u32(source);
    position[1] = r_u32(source + 4u);
    position[2] = r_u32(source + 8u);
    position[3] = r_u32(source + 12u);
    position[1] += 255u;
    sub_8004C38C(sf_draft_guest_address(position), sf_draft_guest_address(first));
    sub_8004C5F0(1, 0x00202020u);
    w_u32(0x8011697Cu, 512u);
    sub_8004C70C(sf_draft_guest_address(second), 0, 0);
    object = (uint32)sub_8004C0E8(80, 0);
    if (object != 0u)
    {
        w_u16(object + 26u, 0xD6EAu);
        w_u32(object + 44u, 1u);
        w_u8(object + 35u, 0u);
        w_u16(object + 28u, 0u);
        w_u32(object + 48u, 3u);
        sub_8004C7B0((sint32)object, 80);
    }
    w_u32(object + 48u, 5u);
    return 5u;
}

uint32 sub_800CDB34(uint32 callback)
{
    FUNCTION_MARKER(0x800CDB34u, "SCUS_942.40");
    w_u32(0x80116A78u, callback);
    w_u8(0x8011646Eu, 1u);
    return 1u;
}

uint32 sub_801476D4(void)
{
    uint32 controller, result, objects, record, type_index, types, actor, state;
    uint32 index, offset, count, selected, text, flags;
    sint32 kind, linked_index, related_index, limit, timer;
    FUNCTION_MARKER(0x801476D4, "FULL.PARK.OVL");
    sub_800CDB34(0x80149D48);
    w_u32(0x80149E00, 0);
    w_u8(0x80149E04, 0);
    w_u8(0x80149E08, 0);
    w_u8(0x80149E0C, 0);
    w_u8(0x80149E10, 0);
    w_u8(0x80149E14, 0);
    sub_8003CD50();
    sf_park_batch_60.sub_80147F8C();
    record = r_u32(0x80148BE4);
    w_u32(record, 0x80149DA0);
    sub_80092308(0x80148BE0, 0);
    controller = r_u32(0x8011699C);
    result = r_u32(controller + 24);
    if (result == 0)
    {
        result = sub_80017ED8(0, -1, result);
        sub_80017ED8(4, -1, result);
        controller = r_u32(0x8011699C);
        if (controller != 0)
            w_u32(controller + 36, r_u32(controller + 36) | 7);
        sub_80040154(1200, 0, 0x80146A64);
    }
    else if (controller == 0 || (r_u32(controller + 16) & 1) == 0)
    {
        timer = sub_80040288();
        sub_80040154((sint16)(timer / 20), 0, 0x80146A64);
    }
    sf_park_batch_59.sub_80147138();
    sub_800686E4(0x80146B94);
    sub_800686F4(0x80146DAC);
    sub_8001745C(0x8014708C);
    sub_8001746C(0x80147108);
    controller = r_u32(0x8011699C);
    if (controller == 0 || (r_u32(controller + 16) & 2) == 0)
        sub_80066F40(0x80147170);
    sub_80066F50(0x80066848);
    sub_80091CF8(0x801471D0);
    sub_8008DE18(0x801473F4);
    sub_8002D2C8(0x801474F8);
    sub_8002D2D8(0x80147590);
    sub_8002D57C(0x80147690);
    sub_8008BE90(0x801476B0);
    index = 0;
    offset = 0;
    limit = r_s32(0x80116A5C);
    if (limit > 0)
    {
        do
        {
            kind = 666;
            if (index != 666)
            {
                objects = r_u32(0x80115CCC);
                type_index = r_u32(objects + offset);
                types = r_u32(0x80116B98);
                kind = r_s16(types + 20u * type_index);
            }
            if (kind == 1)
            {
                objects = r_u32(0x80115CCC);
                record = objects + offset;
                linked_index = r_s32(record + 48);
                if (linked_index != -1 && linked_index != 666)
                {
                    type_index = r_u32(objects + 76u * (uint32)linked_index);
                    types = r_u32(0x80116B98);
                    if (r_s16(types + 20u * type_index) == 53)
                    {
                        actor = r_u32(record + 52);
                        controller = r_u32(0x8011699C);
                        w_u32(0x80149E00, actor);
                        if (controller == 0 || (r_u32(controller + 16) & 2) == 0)
                            sub_80056994(r_s16(actor + 2));
                        else
                        {
                            do
                            {
                                kind = 666;
                                if (linked_index != 666)
                                {
                                    objects = r_u32(0x80115CCC);
                                    type_index = r_u32(objects + 76u * (uint32)linked_index);
                                    types = r_u32(0x80116B98);
                                    kind = r_s16(types + 20u * type_index);
                                }
                                if (kind == 53)
                                {
                                    objects = r_u32(0x80115CCC);
                                    actor = r_u32(objects + 76u * (uint32)linked_index + 52);
                                    w_u8(actor + 35, r_u8(actor + 35) | 2);
                                }
                                objects = r_u32(0x80115CCC);
                                linked_index = r_s32(objects + 76u * (uint32)linked_index + 48);
                            } while (linked_index != -1);
                        }
                    }
                }
            }
            else if (kind == 53)
            {
                objects = r_u32(0x80115CCC);
                linked_index = r_s32(objects + offset + 48);
                result = linked_index == -1;
                if (linked_index != -1 && linked_index != 666)
                {
                    type_index = r_u32(objects + 76u * (uint32)linked_index);
                    types = r_u32(0x80116B98);
                    result = r_s16(types + 20u * type_index) == 53;
                }
                if (result != 0)
                {
                    selected = sub_8002A784((sint16)index, 2);
                    state = r_u32(selected + 24);
                    if (r_s16(state + 8) <= 0)
                        w_u8(0x80149E14, 1);
                }
            }
            else if (kind == 46)
            {
                objects = r_u32(0x80115CCC);
                count = r_u8(0x80149E04);
                actor = r_u32(objects + offset + 52);
                w_u8(0x80149E04, count + 1);
                if ((r_u8(actor + 1) & 0x80) != 0)
                    w_u8(0x80149E08, r_u8(0x80149E08) + 1);
                selected = sub_8002A634((sint16)index, 53);
                related_index = r_s16(selected + 2);
                kind = 666;
                if (related_index != 666)
                {
                    objects = r_u32(0x80115CCC);
                    type_index = r_u32(objects + 76u * (uint32)related_index);
                    types = r_u32(0x80116B98);
                    kind = r_s16(types + 20u * type_index);
                }
                if ((uint32)(sint32)r_s16(selected + 2) != index && kind == 53)
                {
                    flags = r_u32(actor) & 0x8020;
                    if (flags != 0x20)
                        w_u8(selected + 35, r_u8(selected + 35) | 2);
                }
                state = r_u32(selected + 24);
                if (r_s16(state + 8) <= 0)
                    w_u32(0x8011698C, r_u32(0x8011698C) + 1u);
            }
            offset += 76u;
            limit = r_s32(0x80116A5C);
            index += 1u;
        } while ((sint32)index < limit);
    }
    w_u8(0x80149E04, r_u8(0x80149E04) - 1u);
    sub_801469E8();
    related_index = r_s16(0x80116AAE);
    if (related_index != -1)
    {
        objects = r_u32(0x80115CCC);
        record = objects + 76u * (uint32)related_index;
        actor = r_u32(record + 52);
        if (r_u8(actor + 34) == 2)
        {
            actor = r_u32(record + 52);
            text = r_u32(0x80148BDC);
            state = r_u32(actor + 28);
            w_u32(0x80116934, text);
            w_u8(state + 71, 11);
            controller = r_u32(0x8011699C);
            if (controller == 0 || (r_u32(controller + 16) & 4) == 0)
            {
                related_index = r_s16(0x80116AAE);
                objects = r_u32(0x80115CCC);
                actor = r_u32(objects + 76u * (uint32)related_index + 52);
                w_u8(actor + 35, r_u8(actor + 35) | 2);
            }
        }
    }
    w_u16(0x80116A20, 11);
    return 11;
}

uint32 sub_8001745C(uint32 value)
{
    uint32 previous = r_u32(0x80115CBCu);
    FUNCTION_MARKER(0x8001745Cu, "SCUS_942.40");
    w_u32(0x80115CBCu, value);
    return previous;
}

uint32 sub_8001746C(uint32 value)
{
    uint32 previous = r_u32(0x80115CC0u);
    FUNCTION_MARKER(0x8001746Cu, "SCUS_942.40");
    w_u32(0x80115CC0u, value);
    return previous;
}

uint32 sub_8001747C(uint32 value)
{
    uint32 previous = r_u32(0x80115CC4u);
    FUNCTION_MARKER(0x8001747Cu, "SCUS_942.40");
    w_u32(0x80115CC4u, value);
    return previous;
}

uint32 sub_80046A54(uint32 value)
{
    uint32 previous = r_u32(0x80115F90u);
    FUNCTION_MARKER(0x80046A54u, "SCUS_942.40");
    w_u32(0x80115F90u, value);
    return previous;
}

uint32 sub_80046A64(uint32 value)
{
    uint32 previous = r_u32(0x80115F94u);
    FUNCTION_MARKER(0x80046A64u, "SCUS_942.40");
    w_u32(0x80115F94u, value);
    return previous;
}

sint32 sub_8014E0CC(sint32 phase)
{
    uint32 tick, target;
    sint32 level;
    FUNCTION_MARKER(0x8014E0CC, "FULL.INIT.OVL");
    sub_8001745C(0u);
    sub_8001746C(0u);
    sub_8001747C(0u);
    sub_80029E70();
    sub_80046A54(0u);
    sub_80046A64(0u);
    level = r_s16(0x80130C88u);
    tick = r_u32(0x80116A88u);
    w_u16(0x80116A20u, 2u);
    target = r_u32(0x8014C128u + 4u * (uint32)level);
    w_u8(0x80116A91u, 0u);
    w_u32(0x80116B0Cu, 0u);
    w_u32(0x80116B34u, 0u);
    w_u32(0x8011698Cu, 0u);
    w_u8(0x80115CC8u, 0u);
    w_u8(0x80115CC9u, 0u);
    w_u8(0x80115CCAu, 0u);
    w_u8(0x80116A3Cu, 1u);
    w_u8(0x8011692Cu, 0u);
    w_u32(0x801168C0u, tick);
    w_u32(0x80116A40u, tick);
    w_u32(0x80116B08u, tick);
    return (sint32)sf_draft_call(target, 1u, (uint32[]){(uint32)phase});
}

sint32 sub_80027C4C(void)
{
    FUNCTION_MARKER(0x80027C4Cu, "SCUS_942.40");
    return sub_80027C54(r_u32(0x80116B9Cu));
}

uint32 sub_800922B8(void)
{
    FUNCTION_MARKER(0x800922B8u, "SCUS_942.40");
    w_u32(0x80121930u, 0u);
    w_u32(0x80121934u, 0u);
    w_u32(0x80121938u, 0u);
    w_u32(0x8012193Cu, 0u);
    w_u32(0x80121940u, 0u);
    w_u32(0x80121944u, 0u);
    w_u32(0x80121948u, 0x7FFFFFFFu);
    w_u32(0x8012194Cu, 0u);
    return 0x7FFFFFFF;
}

uint32 sub_80093530(void)
{
    FUNCTION_MARKER(0x80093530u, "SCUS_942.40");
    return r_u32(0x801218C0u) == 0u;
}

uint32 sub_80153578(void)
{
    uint32 index, name, slot, resource = 0, object;
    char alternate_name[16];
    FUNCTION_MARKER(0x80153578, "FULL.INIT.OVL");
    w_u32(0x80115FBC, 0);
    for (index = 0; index < 26; ++index)
    {
        w_u16(0x8012F0B2 + 4 * index, 0);
        name = r_u32(0x8010C384 + 32 * index);
        w_u16(0x8012F0B0 + 4 * index, 0);
        slot = 0x8010C388 + 32 * index;
        if (!name || !r_u8(name) || sf_archive_find_native(r_u32(0x801169C8), name, &resource))
        {
            w_u32(slot, 0);
            continue;
        }
        object = sub_800D8DE8(resource, 0x04010000);
        w_u32(slot, object);
        sf_strcpy_guest_native(alternate_name, r_u32(0x8010C384 + 32 * index));
        alternate_name[0] = 'X';
        if (!sf_archive_find_text_native(r_u32(0x801169C8), alternate_name, &resource))
            w_u32(r_u32(slot) + 36, resource);
    }
    sf_named_resource_native(0x8014C488, &resource);
    if (!resource)
        sub_800DDC34(1, 0, 0x8014C284, 0x907);
    w_u32(0x801168E0, sub_800D8DE8(resource, 0x04010000));
    sf_named_resource_native(0x8014C494, &resource);
    if (!resource)
        sub_800DDC34(1, 0, 0x8014C284, 0x90A);
    w_u32(r_u32(0x801168E0) + 36, resource);
    for (index = 0; index < 31; ++index)
    {
        slot = 0x80127CE8 + 4 * index;
        if (resource)
        {
            sub_800D8CDC(resource, 0, 0x04010000, slot);
            w_u32(r_u32(slot) + 24, 0);
            w_u8(r_u32(slot) + 9, 17);
        }
        w_u32(0x8012B828 + 4 * index, 0xFFFFFFFF);
    }
    w_u16(0x801169A0, 0xFFFF);
    w_u8(0x80116A74, 1);
    return 1;
}

sint32 sub_801537AC(void)
{
    uint8 ready;
    sint32 level;
    FUNCTION_MARKER(0x801537AC, "FULL.INIT.OVL");
    sub_80034A58();
    sub_80153578();
    ready = sub_80093530();
    if (ready || r_u8(0x80116AF0) == 1)
    {
        sub_800922B8();
        sub_80027C4C();
    }
    else if (r_u8(0x801163B1))
        sub_80092D3C();
    else
    {
        sub_800922B8();
        level = r_s16(0x80130C88);
        if (level == 0 || level == 5 || level == 7 || level == 11 || level == 14)
            sub_80027C4C();
        else
            sub_8009268C();
    }
    return sub_80015364(17, 0, 65534, 65534, 0, 0, 0, 0);
}

sint32 sub_8007E6A8(void)
{
    sint32 offset;
    FUNCTION_MARKER(0x8007E6A8u, "SCUS_942.40.DEP");
    for (offset = 576; offset >= 0; offset -= 96)
        w_u8(0x8011F359u + (uint32)offset, 0u);
    return offset;
}

sint32 sub_80017390(void)
{
    uint32 flag_address, context_slot, context, value;
    /* original occurrences
     * SCUS_942.40:0x800173A0
     * SCUS_942.40.DEP:0x80017390
     */
    flag_address = r_u32(0x80116A60u);
    context_slot = r_u32(0x80115D84u);
    value = r_u8(flag_address);
    context = r_u32(context_slot);
    if (!value)
        return 0;
    sub_800CB570(context);
    return sub_800CB580(context, r_u32(0x80116A60u) + 4u);
}

void sub_8014E8C0(uint32 record, sint32 span)
{
    uint32 object, model, matrix_address, axis, low, high, extension;
    sint32 matrix[9], direction[3], magnitude[3];
    FUNCTION_MARKER(0x8014E8C0, "FULL.INIT.OVL");
    object = r_u32(record + 8);
    if (!object)
        return;
    matrix_address = r_u32(object + 12);
    model = r_u32(object + 16);
    for (axis = 0; axis < 9; ++axis)
    {
        uint32 value;
        if (axis)
            matrix_address = r_u32(r_u32(record + 8) + 12);
        value = r_u16(matrix_address + 2 * axis);
        if (axis % 3 == 1)
            value = 0 - value;
        matrix[axis] = (sint16)value;
    }
    for (axis = 0; axis < 3; ++axis)
    {
        direction[axis] = matrix[axis + 3];
        magnitude[axis] = direction[axis] < 0 ? -direction[axis] : direction[axis];
    }
    if (magnitude[0] >= magnitude[1] && magnitude[0] >= magnitude[2])
        axis = 0;
    else if (magnitude[1] >= magnitude[2])
        axis = 1;
    else
        axis = 2;
    high = r_u32(model + 16 + axis * 4);
    low = r_u32(model + axis * 4);
    extension = (uint32)span - (high - low);
    if ((sint32)extension < 0)
        extension = 0;
    if ((direction[axis] < 0) != (axis == 1))
        w_u32(model + axis * 4, low - extension);
    else
        w_u32(model + 16 + axis * 4, high + extension);
}

uint32 sub_8008C844(uint32 record)
{
    sint32 index;
    uint32 row, value, flags;
    FUNCTION_MARKER(0x8008C844u, "SCUS_942.40");
    index = r_s16(record + 2u);
    row = r_u32(0x80115CCCu) + 76u * (uint32)index;
    value = r_u8(row + 36u);
    if (!value)
    {
        flags = r_u32(row + 36u) & 0x3000u;
        value = flags == 0x1000u ? 19u : (flags == 0x2000u ? 20u : 0u);
    }
    index = r_s16(record + 2u);
    if ((uint32)index == r_u32(0x80116AB0u))
        value |= 0x80u;
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)index;
        if (r_u32(row + 36u) & 0x4000u)
            value |= 0x80u;
    }
    return value & 0xFFu;
}

sint32 sub_80150148(uint32 record)
{
    sint32 index;
    uint32 row, descriptor, object, kind, color, flags, parameter;
    FUNCTION_MARKER(0x80150148, "FULL.INIT.OVL");
    index = r_s16(record + 2);
    w_u8(record + 34, 11);
    row = r_u32(0x80115CCC) + 76 * (uint32)index;
    if (r_u32(row + 36))
    {
        color = sub_8008C844(record);
        index = r_s16(record + 2);
        w_u8(record + 1, color);
        row = r_u32(0x80115CCC) + 76 * (uint32)index;
        w_u32(row + 36, 0);
    }
    index = r_s16(record + 2);
    row = r_u32(0x80115CCC) + 76 * (uint32)index;
    descriptor = r_u32(0x80116B98) + 20 * r_u32(row);
    if (r_u8(r_u32(descriptor + 4)))
    {
        sub_8014C94C(index, 0);
        index = r_s16(record + 2);
        kind = 64;
        if (index != 666)
        {
            row = r_u32(0x80115CCC) + 76 * (uint32)index;
            descriptor = r_u32(0x80116B98) + 20 * r_u32(row);
            if (r_s16(descriptor) == 79)
            {
                w_u32(r_u32(record + 8) + 24, 0);
                kind = 16;
            }
        }
        object = r_u32(record + 8);
        w_u8(object + 9, kind);
        sub_8014E8C0(record, 48);
    }
    flags = r_u8(record);
    parameter = r_u32(record + 24);
    w_u8(record, flags & 0xDF);
    w_u16(parameter + 6, 0x7FFF);
    w_u16(parameter + 8, 0x7FFF);
    return sub_8014EB54(record);
}

uint32 sub_8014E748(uint32 record, sint32 x, sint32 y, sint32 z)
{
    uint32 object, model, axis, low, high, extent, adjustment, result;
    sint32 limits[3] = {x, y, z};
    FUNCTION_MARKER(0x8014E748, "FULL.INIT.OVL");
    object = r_u32(record + 8);
    if (!object)
        return object;
    model = r_u32(object + 16);
    for (axis = 0; axis < 3; ++axis)
    {
        high = r_u32(model + 16 + axis * 4);
        low = r_u32(model + axis * 4);
        extent = high - low;
        result = (uint32)limits[axis] - extent;
        if ((sint32)extent < limits[axis])
        {
            adjustment = (sint32)result >> 1;
            high = r_u32(model + 16 + axis * 4);
            w_u32(model + axis * 4, low - adjustment);
            result = high + adjustment;
            w_u32(model + 16 + axis * 4, result);
        }
    }
    return result;
}

uint32 sub_8014E804(uint32 record, sint32 x, sint32 y, sint32 z)
{
    uint32 object, model, axis, low, high, extent, adjustment, result;
    sint32 limits[3] = {x, y, z};
    FUNCTION_MARKER(0x8014E804, "FULL.INIT.OVL");
    object = r_u32(record + 8);
    if (!object)
        return object;
    model = r_u32(object + 16);
    for (axis = 0; axis < 3; ++axis)
    {
        high = r_u32(model + 16 + axis * 4);
        low = r_u32(model + axis * 4);
        extent = high - low;
        result = extent - (uint32)limits[axis];
        if (limits[axis] < (sint32)extent)
        {
            adjustment = (sint32)result >> 1;
            high = r_u32(model + 16 + axis * 4);
            w_u32(model + axis * 4, low + adjustment);
            result = high - adjustment;
            w_u32(model + 16 + axis * 4, result);
        }
    }
    return result;
}

static void sf_init_large_object(uint32 record)
{
    uint32 object, model, high, low;
    sint32 large;
    object = r_u32(record + 8);
    model = r_u32(object + 16);
    high = r_u32(model + 16);
    low = r_u32(model);
    large = (sint32)(high - low) >= 97;
    if (!large)
    {
        high = r_u32(model + 24);
        low = r_u32(model + 8);
        large = (sint32)(high - low) >= 97;
    }
    if (large)
    {
        w_u8(object + 10, r_u8(object + 10) | 0x20);
        model = r_u32(r_u32(record + 8) + 16);
        w_u32(model + 40, r_u32(model + 40) | 0x8000);
    }
}

sint32 sub_8014FD78(uint32 record, sint32 kind)
{
    uint32 object, model, value, flags, parameter;
    uint16 level;
    FUNCTION_MARKER(0x8014FD78, "FULL.INIT.OVL");
    sub_8014C94C(r_s16(record + 2), 0);
    object = r_u32(record + 8);
    w_u8(record + 34, 4);
    w_u32(record + 16, 0);
    w_u8(record + 33, 0xFF);
    model = r_u32(object + 16);
    w_u32(model + 40, r_u32(model + 40) | 0x100000);
    w_u32(r_u32(record + 8) + 24, 0);
    w_u8(r_u32(record + 8) + 9, 23);
    object = r_u32(record + 8);
    w_u8(object + 11, r_u8(object + 11) | 0x80);
    flags = r_u8(record);
    value = r_u8(record + 1);
    w_u8(record, (flags | 2) & 0x37);
    w_u8(record + 1, value & 0x7F);
    sub_8015389C(record, kind == 109);
    if (kind == 52)
    {
        sf_init_large_object(record);
        value = r_u8(record + 32) | 0x80;
    }
    else
        value = r_u8(record + 32) & 0x7F;
    w_u8(record + 32, value);
    sub_8014E748(record, 32, 32, 32);
    switch (kind)
    {
        case 21:
        case 35:
        case 107:
        case 111:
        case 40:
            flags = r_u8(record + 32);
            object = r_u32(record + 8);
            w_u8(record + 32, flags | 8);
            w_u8(object + 11, r_u8(object + 11) | 1);
            sub_8014E804(record, 64, 64, 32);
            if (kind == 107 || kind == 111)
            {
                value = sub_80022940(record);
                flags = r_u8(record);
                w_u32(record + 4, value);
                w_u8(record + 1, value);
                w_u8(record, flags | 8);
            }
            break;
        case 19:
        case 70:
            sf_init_large_object(record);
            level = r_u16(0x80130C88);
            if ((uint32)level - 4 < 2 || (sint16)level == 6)
            {
                object = r_u32(record + 8);
                w_u8(object + 11, r_u8(object + 11) | 1);
            }
            break;
        case 49:
        case 72:
            object = r_u32(record + 8);
            w_u8(object + 10, r_u8(object + 10) | 0x20);
            model = r_u32(r_u32(record + 8) + 16);
            w_u32(model + 40, r_u32(model + 40) | 0x8000);
            break;
        case 109:
            w_u8(record + 1, r_u8(record + 1) & 0x80);
            sub_80048884(record, 0, 0, 0, 0);
            sub_800223E0(record, 0x10000, 1);
            parameter = r_u32(r_u32(record + 12) + 4);
            sub_8006E0D8(record, parameter, 0, 4096, 0, 4096);
            break;
        case 52:
            w_u32(record + 4, 0);
            w_u8(record + 33, 0xA0);
            break;
    }
    if (kind != 111)
        return sub_80032784(record, 0x8012C8B0, 0, 0);
    parameter = r_u32(record + 24);
    w_u16(parameter + 6, 0x7FFF);
    w_u16(parameter + 8, 0x7FFF);
    return 0x7FFF;
}

sint32 sf_path_position_native(uint32 actor, uint32 point, sint32 position[3])
{
    uint32 auxiliary, path = 0, offset;
    sint32 value;
    if ((uint8)sf_path_record_native(r_s16(actor + 2u), &auxiliary, &path) != 1)
        sub_800DDC34(1, 0, 0x8001026Cu, 329);
    offset = point << 3;
    position[0] = r_s16(r_u32(path + 4u) + offset);
    position[1] = r_s16(r_u32(path + 4u) + offset + 2u);
    value = r_s16(r_u32(path + 4u) + offset + 4u);
    position[2] = value;
    return value;
}

void sf_item_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_item_event_core(0, event, NULL, NULL, restore);
}
