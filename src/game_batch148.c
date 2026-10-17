#include "game_draft.h"

uint32 sub_8001D0AC(uint8 enabled, uint32 property, uint32 position, uint32 payload, uint8 flag)
{
    uint8 active = enabled, local_flag = flag;
    uint32 result, camera, selected;
    sint32 local_position[3];
    FUNCTION_MARKER(0x8001D0ACu, "SCUS_942.40");
    result = sub_80020990(sf_draft_guest_address(&active), 10u, position, payload);
    result &= 255u;
    if (!result)
        return result;
    if (property)
        w_u32(0x80119194u, property);
    if (!position)
    {
        camera = r_u32(SF_DRAFT_GP + 284u);
        local_position[0] = (sint32)r_u32(r_u32(r_u32(camera)) + 20u);
        local_position[1] = (sint32)r_u32(r_u32(r_u32(camera)) + 24u);
        local_position[2] = (sint32)r_u32(r_u32(r_u32(camera)) + 28u);
        local_position[1] = (sint32)(0u - (uint32)local_position[1]);
        position = sf_draft_guest_address(local_position);
    }
    sub_800DC8AC(0x801191C8u, 0, (sint32)position);
    w_u32(0x801191A0u, 0x801191C8u);
    result = (uint32)sub_8001C780(10, (sint8)active, (sint32)sf_draft_guest_address(&local_flag), sf_draft_guest_address(&selected));
    if ((uint8)result == 1u)
        sub_8001B584((sint32)selected, active, (sint8)local_flag);
    return (uint32)sub_8001C838(10, (sint8)active);
}

uint32 sub_800CDBC8(uint32 primitive, sint32 depth)
{
    uint32 configuration, minimum, maximum, width, remaining, result, product, red, green, blue;
    uint32 shift;
    FUNCTION_MARKER(0x800CDBC8u, "SCUS_942.40");
    configuration = r_u32(SF_DRAFT_GP + 2032u);
    minimum = configuration & 65535u;
    shift = ((uint32)((sint32)configuration >> 16) - 1u) & 31u;
    width = (uint32)((sint32)(4096u - minimum) >> shift);
    maximum = minimum + width;
    result = r_u32(SF_DRAFT_GP + 2024u);
    width = maximum - minimum;
    if (!result)
        return result;
    result = depth < (sint32)maximum;
    if ((sint32)minimum >= depth)
        return result;
    remaining = maximum - (uint32)depth;
    if (!result)
    {
        w_u8(primitive + 22u, 0u);
        w_u8(primitive + 21u, 0u);
        w_u8(primitive + 20u, 0u);
        return result;
    }
    product = r_u8(primitive + 20u) * remaining;
    if (!width)
        _break(7u, 0u);
    if (width == 0xFFFFFFFFu && product == 0x80000000u)
        _break(6u, 0u);
    red = (uint32)((sint32)product / (sint32)width);
    product = r_u8(primitive + 21u) * remaining;
    if (!width)
        _break(7u, 0u);
    if (width == 0xFFFFFFFFu && product == 0x80000000u)
        _break(6u, 0u);
    green = (uint32)((sint32)product / (sint32)width);
    product = r_u8(primitive + 22u) * remaining;
    if (!width)
        _break(7u, 0u);
    if (width == 0xFFFFFFFFu && product == 0x80000000u)
        _break(6u, 0u);
    blue = (uint32)((sint32)product / (sint32)width);
    w_u8(primitive + 20u, red);
    w_u8(primitive + 21u, green);
    w_u8(primitive + 22u, blue);
    return blue;
}

uint32 sub_8004D134(uint32 entity, uint32 output)
{
    uint32 model, models, offset, x, y, z, fourth, result, property, auxiliary;
    FUNCTION_MARKER(0x8004D134u, "SCUS_942.40");
    if (entity && (model = r_u32(entity + 8u)) && (models = r_u32(model + 24u)))
    {
        offset = 4u * r_u8(SF_DRAFT_GP + 2780u);
        x = r_u32(r_u32(models + offset) + 20u);
        sf_character_event_write(output, x, 4u);
        models = r_u32(r_u32(entity + 8u) + 24u);
        y = r_u32(r_u32(models + offset) + 24u);
        sf_character_event_write(output + 4u, y, 4u);
        models = r_u32(r_u32(entity + 8u) + 24u);
        z = r_u32(r_u32(models + offset) + 28u);
        y = sf_character_event_read(output + 4u, 4u);
        property = r_u8(SF_DRAFT_GP + 2788u);
        result = 0u - y;
        sf_character_event_write(output + 4u, result, 4u);
        sf_character_event_write(output + 8u, z, 4u);
        if (!property)
        {
            result -= 8u;
            sf_character_event_write(output + 4u, result, 4u);
        }
        return result;
    }
    if (r_u8(SF_DRAFT_GP + 2788u))
    {
        result = sub_8002FC5C(sf_draft_guest_address(&auxiliary));
        x = r_u32(result);
        y = r_u32(result + 4u);
        z = r_u32(result + 8u);
        fourth = r_u32(result + 12u);
    }
    else
    {
        result = r_u32(r_u32(SF_DRAFT_GP + 2776u) + 20u);
        x = r_u32(result + 116u);
        y = r_u32(result + 120u);
        z = r_u32(result + 124u);
        fourth = r_u32(result + 128u);
    }
    sf_character_event_write(output, x, 4u);
    sf_character_event_write(output + 4u, y, 4u);
    sf_character_event_write(output + 8u, z, 4u);
    sf_character_event_write(output + 12u, fourth, 4u);
    return result;
}

uint32 sub_8003A090(sint32 count)
{
    uint32 index = 0u, scan, limit, slot, end;
    sint32 value;
    FUNCTION_MARKER(0x8003A090u, "SCUS_942.40");
    if (count < 42)
    {
        do
        {
            value = r_s32(0x8011B260u + 4u * index);
            if (value <= 0)
            {
                scan = index;
                if (value < 0)
                {
                    limit = index + (uint32)count;
                    slot = 0x8011B260u + 4u * index;
                    while ((sint32)scan < (sint32)limit)
                    {
                        slot += 4u;
                        value = r_s32(slot);
                        ++scan;
                        if (value >= 0)
                            break;
                    }
                }
                if (scan == index + (uint32)count)
                    break;
                index = scan;
            }
            index += r_u32(0x8011B260u + 4u * index);
        } while ((sint32)(index + (uint32)count) < 42);
    }
    end = index + (uint32)count;
    if ((sint32)end >= 43)
        return 0u;
    w_u32(0x8011B260u + 4u * index, (uint32)count);
    scan = index + 1u;
    while ((sint32)scan < (sint32)end)
    {
        w_u32(0x8011B260u + 4u * scan, 0u);
        ++scan;
    }
    return 0x8011AB28u + 44u * index;
}

uint32 sub_8003A1A8(uint32 block)
{
    uint32 index, entry, count = 1u, next, result = 0u;
    FUNCTION_MARKER(0x8003A1A8u, "SCUS_942.40");
    index = (uint32)((sint32)((uint32)-1171354717 * (block - 0x8011AB28u)) >> 2);
    if (index >= 42u)
        return 2u;
    entry = 0x8011B260u + 4u * index;
    if (r_s32(entry) <= 0)
        return 3u;
    next = index + 1u;
    if (r_s32(entry) > 1)
    {
        do
        {
            uint32 slot = 0x8011B260u + 4u * next;
            if (r_u32(slot))
            {
                result = 3u;
                goto released;
            }
            ++count;
            w_u32(slot, 0xFFFFFFFFu);
            next = index + count;
        } while ((sint32)count < r_s32(entry));
    }
    if (r_u32(0x8011B260u + 4u * next))
        result = 3u;
released:
    w_u32(entry, 0xFFFFFFFFu);
    return result;
}

void sub_8002E230(uint32 entity)
{
    uint32 flags, model, x, y, z, dx, dy, dz;
    sint32 axis_x, axis_y, axis_z, position[3];
    FUNCTION_MARKER(0x8002E230u, "SCUS_942.40");
    flags = r_u8(entity);
    if (flags & 2u)
        return;
    model = r_u32(r_u32(entity + 8u) + 12u);
    w_u8(entity, flags | 2u);
    x = r_u32(model + 20u);
    y = r_u32(model + 24u);
    z = r_u32(model + 28u);
    y = 0u - y;
    axis_x = r_s16(model + 4u);
    axis_y = r_s16(model + 10u);
    axis_z = r_s16(model + 16u);
    axis_y = (sint32)(0u - (uint32)axis_y);
    dx = (uint32)sub_800C6D4C(axis_x, 192);
    dy = (uint32)sub_800C6D4C(axis_y, 192);
    dz = (uint32)sub_800C6D4C(axis_z, 192);
    position[0] = (sint32)(x - dx);
    position[1] = (sint32)(y - dy - 48u);
    position[2] = (sint32)(z - dz);
    sub_8004FD20(r_s16(entity + 2u), sf_draft_guest_address(position), 1024, 0);
    sub_8002AF78((sint32)entity);
}

uint32 sub_8002E13C(uint32 entity)
{
    uint32 model, x, y, z, dx, dy, dz;
    sint32 axis_x, axis_y, axis_z, position[3];
    FUNCTION_MARKER(0x8002E13Cu, "SCUS_942.40");
    model = r_u32(r_u32(entity + 8u) + 12u);
    x = r_u32(model + 20u);
    y = r_u32(model + 24u);
    z = r_u32(model + 28u);
    y = 0u - y;
    axis_x = r_s16(model + 4u);
    axis_y = r_s16(model + 10u);
    axis_z = r_s16(model + 16u);
    axis_y = (sint32)(0u - (uint32)axis_y);
    dx = (uint32)sub_800C6D4C(axis_x, 192);
    dy = (uint32)sub_800C6D4C(axis_y, 192);
    dz = (uint32)sub_800C6D4C(axis_z, 192);
    position[0] = (sint32)(x - dx);
    position[1] = (sint32)(y - dy - 48u);
    position[2] = (sint32)(z - dz);
    return sub_8004FD20(r_s16(entity + 2u), sf_draft_guest_address(position), 1024, 1);
}

uint32 sub_8001D29C(uint32 index, uint32 value, uint32 optional_a, uint32 optional_b, uint32 first, uint32 second, uint8 flag)
{
    uint32 offset = 60u * index, record, a, b, c, d;
    FUNCTION_MARKER(0x8001D29Cu, "SCUS_942.40");
    record = r_u32(0x80119208u) + offset;
    w_u32(record + 12u, value);
    if (optional_a)
        w_u32(r_u32(0x80119208u) + offset + 16u, optional_a);
    if (optional_b)
        w_u32(r_u32(0x80119208u) + offset + 20u, optional_b);
    if (first)
    {
        record = r_u32(0x80119208u) + offset;
        a = sf_character_event_read(first, 4u);
        b = sf_character_event_read(first + 4u, 4u);
        c = sf_character_event_read(first + 8u, 4u);
        d = sf_character_event_read(first + 12u, 4u);
        w_u32(record + 24u, a);
        w_u32(record + 28u, b);
        w_u32(record + 32u, c);
        w_u32(record + 36u, d);
    }
    if (second)
    {
        record = r_u32(0x80119208u) + offset;
        a = sf_character_event_read(second, 4u);
        b = sf_character_event_read(second + 4u, 4u);
        c = sf_character_event_read(second + 8u, 4u);
        d = sf_character_event_read(second + 12u, 4u);
        w_u32(record + 40u, a);
        w_u32(record + 44u, b);
        w_u32(record + 48u, c);
        w_u32(record + 52u, d);
    }
    record = r_u32(0x80119208u) + offset;
    w_u8(record + 56u, flag);
    return record;
}

uint32 sub_80066848(sint16 identity)
{
    uint32 table, row, linked, type, types, result;
    FUNCTION_MARKER(0x80066848u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    row = table + 76u * (uint32)(sint32)identity;
    linked = r_u32(row + 48u);
    if (linked == 0xFFFFFFFFu || identity == 666)
        return 0xFFFFFFFFu;
    type = r_u32(row);
    types = r_u32(0x80116B98u);
    if (r_s16(types + 20u * type) != 53)
        return 53u;
    result = linked << 2;
    if (linked == 666u)
        return result;
    row = table + 76u * linked;
    type = r_u32(row);
    if (r_s16(types + 20u * type) != 46)
        return 46u;
    result = r_u8(r_u32(row + 52u) + 1u) & 128u;
    if (!result)
        return sf_draft_call(0x8006A2B8u, 2u, (uint32[]){0xFFFFFFFFu, (uint32)(sint32)identity});
    return result;
}

uint32 sub_8005C470(uint32 entity)
{
    uint32 state, table, point, flags;
    sint32 position[3];
    FUNCTION_MARKER(0x8005C470u, "SCUS_942.40");
    state = r_u32(entity + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        point = r_u8(state + 67u);
        table = r_u32(SF_DRAFT_GP + 2864u);
        position[0] = r_s16(table + 12u * point);
        point = r_u8(state + 67u);
        position[1] = r_s16(table + 12u * point + 2u);
        point = r_u8(state + 67u);
        position[2] = r_s16(table + 12u * point + 4u);
        sub_8005B438(table, entity, sf_draft_guest_address(position), state);
        w_u16(state + 48u, 0x7FFFu);
        flags = r_u32(state + 32u);
        w_u16(SF_DRAFT_GP + 3816u, 5u);
        flags |= 0x1000u;
        w_u32(state + 32u, flags);
        return flags;
    }
    if (!(r_u32(state + 32u) & 0x1000u))
    {
        w_u8(state + 70u, 6u);
        return sf_draft_call(0x8005C2ACu, 1u, &entity);
    }
    return 6u;
}

uint32 sub_80020A8C(uint32 kind, uint32 coordinates, uint32 payload)
{
    uint32 slot = payload, index, first, second, third, fourth, node;
    FUNCTION_MARKER(0x80020A8Cu, "SCUS_942.40");
    if (!coordinates)
        return 0u;
    if (!slot)
    {
        for (index = 0u; index < 4u; ++index)
        {
            uint32 candidate = 0x8011939Cu + 20u * index;
            if (r_u32(candidate) == 0xFFFFFFFFu)
            {
                slot = candidate;
                break;
            }
        }
    }
    if (!slot || sub_800208F4(kind, coordinates, payload))
        return 0u;
    w_u32(slot, kind);
    first = sf_character_event_read(coordinates, 4u);
    second = sf_character_event_read(coordinates + 4u, 4u);
    third = sf_character_event_read(coordinates + 8u, 4u);
    fourth = sf_character_event_read(coordinates + 12u, 4u);
    w_u32(slot + 4u, first);
    w_u32(slot + 8u, second);
    w_u32(slot + 12u, third);
    w_u32(slot + 16u, fourth);
    node = (uint32)sub_800DE5E0(0x80119398u, (sint32)slot);
    w_u32(0x80119398u, node);
    return 1u;
}

uint32 sub_80020990(uint32 enabled, uint32 kind, uint32 coordinates, uint32 payload)
{
    uint32 result, node;
    FUNCTION_MARKER(0x80020990u, "SCUS_942.40");
    if (sf_character_event_read(enabled, 1u))
    {
        result = sub_80020A8C(kind, coordinates, payload);
        if ((uint8)result)
            goto inserted;
        if (sf_character_event_read(enabled, 1u))
            return 0u;
    }
    if (!(uint8)sub_80020B70(kind, coordinates, payload))
        return 0u;
inserted:
    if (!sf_character_event_read(enabled, 1u))
    {
        node = r_u32(0x80119398u);
        while (node)
        {
            if (r_u32(r_u32(node)) == kind)
            {
                sf_character_event_write(enabled, 1u, 1u);
                break;
            }
            node = r_u32(node + 8u);
        }
    }
    return 1u;
}

uint32 sub_8008BF10(sint32 index)
{
    uint32 count, current = (uint32)index, source, destination, value, offset;
    FUNCTION_MARKER(0x8008BF10u, "SCUS_942.40");
    count = r_u32(SF_DRAFT_GP + 3028u) - 1u;
    w_u32(SF_DRAFT_GP + 3028u, count);
    if ((sint32)current < (sint32)count)
    {
        source = 0x80121758u + 6u * (current + 1u);
        destination = 0x80121758u + 6u * current;
        do
        {
            value = r_u16(source);
            w_u16(destination, (uint16)value);
            value = r_u16(source + 4u);
            ++current;
            w_u16(destination + 4u, (uint16)value);
            value = r_u16(source + 2u);
            source += 6u;
            w_u16(destination + 2u, (uint16)value);
            destination += 6u;
        } while ((sint32)current < (sint32)count);
    }
    offset = 6u * r_u32(SF_DRAFT_GP + 3028u);
    w_u16(0x80121758u + offset, 0xFFFFu);
    w_u16(0x8012175Cu + offset, 0xFFFFu);
    w_u16(0x8012175Au + offset, 0xFFFFu);
    return offset;
}

uint32 sub_8008BBCC(void)
{
    uint32 index, name = 0u, level, format, value;
    uint16 item;
    FUNCTION_MARKER(0x8008BBCCu, "SCUS_942.40");
    for (index = 0u; index < 9u; ++index)
    {
        if (r_u32(0x8010BAF4u + 4u * index) == 1u)
        {
            name = r_u32(0x8010BB18u + 4u * index);
            break;
        }
    }
    level = r_u16(0x80130C88u);
    format = r_u32(SF_DRAFT_GP + 1376u);
    if (level - 10u < 2u || level - 12u < 2u)
        value = r_u32(SF_DRAFT_GP + 1372u);
    else
        value = r_u32(SF_DRAFT_GP + 1724u);
    sub_800EC924(0x801216D8u, format, name, value);
    item = (uint16)sub_80085D04(0x801216D8u, 100);
    w_u16(SF_DRAFT_GP + 1804u, item);
    sub_80016834((sint32)0x80017EA4u, 99, (sint32)0xE0C00000u);
    item = r_u16(SF_DRAFT_GP + 1804u);
    sub_800861AC(item, 1u);
    return r_u16(SF_DRAFT_GP + 1804u);
}

uint32 sub_80030CC8(uint32 object)
{
    uint32 first, second, third, fourth, target, source, transform, group;
    FUNCTION_MARKER(0x80030CC8u, "SCUS_942.40");
    group = r_u32(object + 3028u);
    transform = r_u32(object + 3036u);
    if (group)
    {
        /* Preserve local input reads without reproducing saved-register writes */
        second = r_u32(object + 3040u);
        third = r_u32(object + 3044u);
        fourth = r_u32(object + 3048u);
    }
    target = r_u32(object);
    sub_800CAD98((sint32)target, (sint32)transform);
    sub_800189FC((sint32)object, 0, 0, 9);
    source = r_u32(object + 3348u);
    if (source)
    {
        target = r_u32(r_u32(object));
        for (group = 0u; group < 2u; ++group)
        {
            first = r_u32(source);
            second = r_u32(source + 4u);
            third = r_u32(source + 8u);
            fourth = r_u32(source + 12u);
            w_u32(target, first);
            w_u32(target + 4u, second);
            w_u32(target + 8u, third);
            w_u32(target + 12u, fourth);
            source += 16u;
            target += 16u;
        }
        w_u32(target, r_u32(source));
    }
    return 1u;
}

sint32 sub_800C277C(uint32 resource, sint16 index, sint32 selector)
{
    uint32 base, entry;
    sint16 effective_index = index;
    FUNCTION_MARKER(0x800C277Cu, "SCUS_942.40");
    if (index == -1)
        return -1;
    if ((sint32)r_u8(resource + 12u) - 1 < (sint32)index)
        return 0;
    base = r_u32(resource + 4u);
    entry = base + 24u * (uint32)(sint32)index;
    if ((r_u16(entry) & 31u) == 11u)
    {
        effective_index = (sint16)((uint32)(sint32)index + 1u);
        selector = -1;
    }
    selector = (sint16)selector;
    entry = base + 24u * (uint32)(sint32)effective_index;
    if (selector == -2)
        return r_u8(entry + 7u);
    if (selector == -1)
        return r_u8(entry + 3u);
    return 0;
}

sint32 sub_80029FD4(uint32 queue, sint32 channel, sint32 unused, uint32 entity)
{
    uint32 count, index = 0u, scan, source, destination, value;
    sint32 identity;
    FUNCTION_MARKER(0x80029FD4u, "SCUS_942.40");
    count = r_u32(queue + 4u) - 1u;
    w_u32(queue + 4u, count);
    if ((sint32)count < 0)
        w_u32(queue + 4u, 0u);
    count = r_u32(queue + 4u);
    if ((sint32)count > 0)
    {
        identity = r_s16(entity + 2u);
        scan = queue;
        while ((sint32)index < (sint32)count)
        {
            if (r_u32(scan + 8u) == (uint32)identity)
                break;
            ++index;
            scan += 4u;
        }
    }
    if ((sint32)index < (sint32)count)
    {
        source = queue + 4u * (index + 1u);
        destination = queue + 4u * index;
        do
        {
            ++index;
            value = r_u32(source + 8u);
            source += 4u;
            w_u32(destination + 8u, value);
            destination += 4u;
        } while ((sint32)index < (sint32)count);
    }
    w_u32(queue + 4u * count + 8u, 0xFFFFFFFFu);
    if ((r_u8(entity + 1u) & 127u) != 0u)
        return sub_80029F34(channel, entity);
    return 0;
}

sint32 sub_80088EFC(uint32 first, uint32 second)
{
    uint32 left, right, x, y, z, temporary, sum;
    FUNCTION_MARKER(0x80088EFCu, "SCUS_942.40");
    left = sf_character_event_read(first, 4u);
    right = sf_character_event_read(second, 4u);
    x = left - right;
    left = sf_character_event_read(first + 4u, 4u);
    right = sf_character_event_read(second + 4u, 4u);
    if ((sint32)x < 0)
        x = 0u - x;
    y = left - right;
    left = sf_character_event_read(first + 8u, 4u);
    right = sf_character_event_read(second + 8u, 4u);
    if ((sint32)y < 0)
        y = 0u - y;
    z = left - right;
    if ((sint32)z < 0)
        z = 0u - z;
    if ((sint32)x < (sint32)y)
    {
        temporary = x;
        x = y;
        y = temporary;
    }
    if ((sint32)x < (sint32)z)
    {
        temporary = x;
        x = z;
        z = temporary;
    }
    sum = y + z;
    return (sint32)(x + (uint32)((sint32)sum >> 2));
}

uint32 sub_8002FC5C(uint32 output)
{
    uint32 result = 0xFFFFFFFFu, pointer, table, object;
    sint32 index, count;
    FUNCTION_MARKER(0x8002FC5Cu, "SCUS_942.40");
    if (!output)
        return 0x80119550u;
    if (r_u32(0x80119578u) == 1u)
    {
        pointer = r_u32(0x801195B8u);
        index = r_u16(pointer + 20u) & 0x3FFu;
        count = r_s32(0x80116A5Cu);
        if (index < count)
        {
            table = r_u32(0x80115CCCu);
            object = r_u32(table + 76u * (uint32)index + 52u);
            if (r_u8(object + 34u) == 2u && r_u32(SF_DRAFT_GP + 552u))
                result = (uint32)index;
        }
    }
    sf_character_event_write(output, result, 4u);
    return 0x80119550u;
}

sint32 sub_8007EC58(uint32 object, uint32 output)
{
    uint32 source, first, second, third, fourth, translation_x, translation_z, result;
    FUNCTION_MARKER(0x8007EC58u, "SCUS_942.40");
    source = r_u32(object + 32u);
    first = r_u32(source);
    second = r_u32(source + 4u);
    third = r_u32(source + 8u);
    fourth = r_u32(source + 12u);
    sf_character_event_write(output, first, 4u);
    sf_character_event_write(output + 4u, second, 4u);
    sf_character_event_write(output + 8u, third, 4u);
    sf_character_event_write(output + 12u, fourth, 4u);
    first = r_u32(source + 16u);
    second = r_u32(source + 20u);
    third = r_u32(source + 24u);
    fourth = r_u32(source + 28u);
    sf_character_event_write(output + 16u, first, 4u);
    sf_character_event_write(output + 20u, second, 4u);
    sf_character_event_write(output + 24u, third, 4u);
    sf_character_event_write(output + 28u, fourth, 4u);
    first = sf_character_event_read(output, 2u);
    second = sf_character_event_read(output + 4u, 2u);
    translation_x = sf_character_event_read(output + 20u, 4u);
    sf_character_event_write(output, first, 2u);
    first = sf_character_event_read(output + 2u, 2u);
    sf_character_event_write(output + 4u, second, 2u);
    second = sf_character_event_read(output + 8u, 2u);
    sf_character_event_write(output + 2u, 0u - first, 2u);
    first = sf_character_event_read(output + 6u, 2u);
    sf_character_event_write(output + 8u, second, 2u);
    second = sf_character_event_read(output + 12u, 2u);
    sf_character_event_write(output + 6u, 0u - first, 2u);
    first = sf_character_event_read(output + 10u, 2u);
    sf_character_event_write(output + 12u, second, 2u);
    second = sf_character_event_read(output + 16u, 2u);
    sf_character_event_write(output + 10u, 0u - first, 2u);
    first = sf_character_event_read(output + 14u, 2u);
    sf_character_event_write(output + 16u, second, 2u);
    translation_z = sf_character_event_read(output + 28u, 4u);
    sf_character_event_write(output + 14u, 0u - first, 2u);
    result = sf_character_event_read(output + 24u, 4u);
    sf_character_event_write(output + 20u, translation_x, 4u);
    sf_character_event_write(output + 28u, translation_z, 4u);
    result = 0u - result;
    sf_character_event_write(output + 24u, result, 4u);
    return (sint32)result;
}

sint32 sub_80050D1C(sint32 unused, uint32 point, sint32 direction, sint32 colour)
{
    uint32 normalized[3], mode, object;
    FUNCTION_MARKER(0x80050D1Cu, "SCUS_942.40");
    sub_800C720C((uint32)direction, sf_draft_guest_address(normalized));
    sub_8004C354(point);
    mode = (r_u32(0x801169A4u) & 1u) | 4u;
    sub_8004C654((sint32)mode, colour);
    w_u32(SF_DRAFT_GP + 3348u, 32u);
    sub_8004C758(sf_draft_guest_address(normalized), 0x7FFF, 0);
    object = (uint32)sub_8004C0E8(8, 0);
    if (object)
    {
        w_u8(object + 35u, 3u);
        w_u32(object + 44u, 7u);
        w_u16(object + 28u, 0u);
        w_u16(object + 26u, 0u);
        w_u32(object + 48u, 3u);
        sub_8004C7B0((sint32)object, 8);
    }
    return (sint32)object;
}

uint32 sub_800504CC(sint16 identity)
{
    uint32 object, flags, result, player, first_random, second_random, value;
    sint32 lookup;
    FUNCTION_MARKER(0x800504CCu, "SCUS_942.40");
    lookup = (sint16)((uint16)identity | 0x4000u);
    object = sub_8004FCB4(lookup);
    if (!object)
        return 0u;
    flags = r_u32(object);
    if ((sint32)flags < 0)
    {
        result = 0xFF00u;
        if ((flags & 0xFF00u) != result)
            return result;
    }
    player = r_u32(0x80116AB0u);
    result = 0x80000000u;
    if (((uint32)(sint32)identity & 0xFFFu) == player)
    {
        result |= 31u;
        w_u32(object, result);
        return result;
    }
    first_random = (uint32)sub_800EC8F4();
    second_random = (uint32)sub_800EC8F4();
    value = (((first_random & 31u) + 10u) << 8) | ((second_random & 31u) + 10u);
    w_u32(object, value | 0x80000000u);
    return result;
}

uint32 sub_80088E58(uint32 unused, uint32 owner, uint32 bounds, uint8 force)
{
    uint32 first, second, camera_y, midpoint, offset, low, high, result, count;
    FUNCTION_MARKER(0x80088E58u, "SCUS_942.40");
    first = r_u32(bounds + 4u);
    second = r_u32(bounds + 20u);
    camera_y = r_u32(owner + 596u);
    midpoint = first + second;
    if ((sint32)midpoint < 0)
    {
        midpoint = 0u - midpoint;
        midpoint = (uint32)((sint32)midpoint >> 1);
        midpoint = 0u - midpoint;
    }
    else
        midpoint = (uint32)((sint32)midpoint >> 1);
    offset = midpoint - camera_y;
    first = r_u32(bounds + 4u);
    second = r_u32(bounds + 20u);
    if ((sint32)first < (sint32)second)
    {
        low = first - camera_y;
        high = second - camera_y;
    }
    else
    {
        low = second - camera_y;
        high = first - camera_y;
    }
    result = (sint32)high < -48;
    if ((sint32)low >= 33)
        return result;
    result = force;
    if ((sint32)high < -48 && !force)
        return result;
    count = r_u32(owner + 36u);
    result = count + 1u;
    if ((sint32)count < 16)
    {
        w_u32(owner + 36u, result);
        result = owner + (count << 2);
        w_u32(result + 40u, bounds);
        w_u32(bounds + 64u, offset);
    }
    return result;
}

uint32 sub_80056698(sint32 entity)
{
    uint32 table, object, state, result, cursor;
    sint32 animation;
    FUNCTION_MARKER(0x80056698u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    object = r_u32(table + 76u * (uint32)entity + 52u);
    state = r_u32(object + 28u);
    result = r_u8(state + 82u) < 2u;
    if (!result)
        return result;
    cursor = r_u8(SF_DRAFT_GP + 2832u) & 3u;
    animation = r_s16(0x8010CB1Cu + (cursor << 1));
    sub_8006C620((uint32)animation, (sint32)object, 0);
    cursor = r_u8(SF_DRAFT_GP + 2832u);
    state = r_u32(object + 28u);
    w_u8(SF_DRAFT_GP + 2832u, (uint8)(cursor + 1u));
    result = r_u32(state + 32u) | 0x80000000u;
    w_u32(state + 32u, result);
    return result;
}

uint32 sub_8008B5BC(sint16 item)
{
    uint32 name, flag, suffix, format;
    FUNCTION_MARKER(0x8008B5BCu, "SCUS_942.40");
    name = r_u32(0x8010DE20u + 4u * (uint32)(sint32)item);
    if (item == 18)
        flag = r_u8(0x8010C5EEu);
    else if (item == 19)
        flag = r_u8(0x8010C60Eu);
    else
        return name;
    format = r_u32(SF_DRAFT_GP + 1276u);
    suffix = flag == 1u ? 0x80116140u : 0x80116378u;
    sub_800EC924(0x80121718u, format, name, suffix);
    return 0x80121718u;
}

sint32 sub_8001CDAC(uint8 enabled, uint32 entity, uint32 other, uint8 flag)
{
    uint32 payload;
    FUNCTION_MARKER(0x8001CDACu, "SCUS_942.40");
    if ((uint8)sub_8001C780(5, (sint8)enabled, (sint32)sf_draft_guest_address(&flag), sf_draft_guest_address(&payload)) == 1u)
    {
        if (entity)
            w_u32(0x80119194u, entity);
        if (other)
            w_u32(0x80119198u, other);
        sub_8001B584((sint32)payload, enabled, (sint8)flag);
    }
    sub_8001C838(5, (sint8)enabled);
    return 1;
}

uint32 sub_80044870(void)
{
    sint32 count, random;
    uint32 mode, result;
    FUNCTION_MARKER(0x80044870u, "SCUS_942.40");
    mode = r_u32(SF_DRAFT_GP + 724u);
    if (mode != 2u && mode != 3u)
        return 3u;
    if (((uint32)sub_800EC8F4() & 15u) == 15u)
    {
        random = (sint32)sub_800EC8F4();
        result = (uint32)(random % 6);
    }
    else
    {
        count = r_s32(SF_DRAFT_GP + 2568u);
        result = (uint32)count - 1u;
        if (count <= 0)
            return result;
    }
    w_u32(SF_DRAFT_GP + 2568u, result);
    return result;
}

sint32 sub_8001CEF0(uint8 enabled, uint32 context, uint8 mode)
{
    uint32 payload;
    FUNCTION_MARKER(0x8001CEF0u, "SCUS_942.40");
    if ((uint8)sub_8001C780(7, (sint8)enabled, (sint32)sf_draft_guest_address(&mode), sf_draft_guest_address(&payload)) == 1u)
    {
        if (context)
            w_u32(0x80119194u, context);
        sub_8001B584((sint32)payload, enabled, (sint8)mode);
    }
    sub_8001C838(7, (sint8)enabled);
    return 1;
}

sint32 sub_8001CF84(uint8 enabled, uint32 context, uint8 mode)
{
    uint32 payload;
    FUNCTION_MARKER(0x8001CF84u, "SCUS_942.40");
    if ((uint8)sub_8001C780(8, (sint8)enabled, (sint32)sf_draft_guest_address(&mode), sf_draft_guest_address(&payload)) == 1u)
    {
        if (context)
            w_u32(0x80119194u, context);
        sub_8001B584((sint32)payload, enabled, (sint8)mode);
    }
    sub_8001C838(8, (sint8)enabled);
    return 1;
}

sint32 sub_8005B3A4(uint32 table, uint32 object)
{
    uint32 state, entry, index, flags;
    sint32 candidate, last = -1;
    FUNCTION_MARKER(0x8005B3A4u, "SCUS_942.40");
    state = r_u32(object + 28u);
    entry = table + 12u * r_u8(state + 67u);
    for (index = 0u; index < 3u; ++index)
    {
        candidate = (sint8)r_u8(entry + 8u + index);
        if (candidate >= 0)
        {
            last = candidate;
            flags = r_u16(table + 12u * (uint32)candidate + 6u);
            if (((flags & 0xF00u) >> 8) == 1u)
                return candidate;
        }
    }
    return last;
}

sint32 sub_800C8328(uint32 object, sint32 identity)
{
    uint32 resource, table, index, entry;
    FUNCTION_MARKER(0x800C8328u, "SCUS_942.40");
    resource = r_u32(r_u32(object + 16u) + 32u);
    if ((resource >> 24) != 0x80u)
        return 25;
    table = (uint32)sub_800C6A94((sint32)resource);
    if (!table)
        return 9;
    for (index = 0u; index < 16u; ++index)
    {
        entry = r_u16(table);
        if ((entry & 0x7FFFu) == (uint32)identity)
            return 0;
        if (entry == 0xFFFFu)
            return 9;
        table += 4u;
    }
    return 9;
}

sint32 sub_80048A70(sint32 object)
{
    uint32 target = (uint32)object, node, previous = 0u, body, previous_body, next;
    FUNCTION_MARKER(0x80048A70u, "SCUS_942.40");
    if (!target || !r_u32(target + 12u))
        return 0;
    node = r_u32(SF_DRAFT_GP + 876u);
    while (node != target)
    {
        if (!node)
            return 0;
        previous = node;
        body = r_u32(previous + 12u);
        node = r_u32(body + 420u);
    }
    if (previous)
    {
        body = r_u32(target + 12u);
        previous_body = r_u32(previous + 12u);
        next = r_u32(body + 420u);
        w_u32(previous_body + 420u, next);
    }
    else
    {
        body = r_u32(target + 12u);
        next = r_u32(body + 420u);
        w_u32(SF_DRAFT_GP + 876u, next);
    }
    return 1;
}

uint32 sub_800208F4(uint32 kind, uint32 coordinates, uint32 payload)
{
    uint32 node, object, left, right;
    FUNCTION_MARKER(0x800208F4u, "SCUS_942.40");
    node = r_u32(0x80119398u);
    if (!coordinates && !payload)
        return 0u;
    while (node)
    {
        object = r_u32(node);
        if (object == payload)
            return node;
        if (!payload && r_u32(object) == kind)
        {
            left = r_u32(object + 4u);
            right = sf_character_event_read(coordinates, 4u);
            if (left == right)
            {
                left = r_u32(object + 8u);
                right = sf_character_event_read(coordinates + 4u, 4u);
                if (left == right)
                {
                    left = r_u32(object + 12u);
                    right = sf_character_event_read(coordinates + 8u, 4u);
                    if (left == right)
                        return node;
                }
            }
        }
        node = r_u32(node + 8u);
    }
    return 0u;
}

sint32 sub_80050078(sint16 identity)
{
    uint32 record, node;
    sint32 index, next;
    FUNCTION_MARKER(0x80050078u, "SCUS_942.40");
    record = sub_8004FCB4(identity);
    if (!record)
        return 0;
    index = r_s16(record + 30u);
    while (index >= 0)
    {
        node = 0x80137740u + 104u * (uint32)index;
        next = r_s16(node + 38u);
        sub_8004BEDC((sint32)record, (sint32)node, 0, index);
        index = next;
    }
    w_u16(record + 32u, 0xFFFFu);
    return -1;
}

uint32 sub_8002D224(sint32 entity)
{
    uint32 table, argument;
    sint32 value, mode;
    FUNCTION_MARKER(0x8002D224u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    value = r_s32(table + 76u * (uint32)entity + 40u);
    if (value >= 101)
    {
        mode = r_s16(0x80130C88u);
        sub_8006C9D4(mode, (sint32)((uint32)value - 100u));
        argument = r_u32(0x80116AB0u);
        sub_8006CA74(-1, (sint32)argument);
        return 0xFFFFu;
    }
    if (value <= 0)
        return 0xFFFFu;
    mode = r_s16(0x80130C88u);
    sub_8006C9D4(mode, value);
    return (uint16)sf_draft_call(0x8008BBCCu, 0u, NULL);
}

uint32 sub_8005C96C(sint32 owner, sint32 index)
{
    uint32 offset, target, argument;
    sint32 event, identity;
    FUNCTION_MARKER(0x8005C96Cu, "SCUS_942.40");
    offset = 12u * (uint32)index;
    event = r_s16(0x8010C8DCu + offset);
    if (event)
    {
        identity = r_s16((uint32)owner + 2u);
        sub_80028F3C(identity, event);
    }
    target = r_u32(0x8010C8E0u + offset);
    if (!target)
        return 0u;
    argument = (uint32)owner;
    return sf_draft_call(target, 1u, &argument);
}

sint32 sub_80084620(sint32 first)
{
    uint32 index, packet, ordering;
    FUNCTION_MARKER(0x80084620u, "SCUS_942.40");
    index = (uint32)first << 1;
    packet = 0x80120F84u + 48u * (uint32)first;
    while ((sint32)index < 10)
    {
        if (r_u32(packet))
        {
            ordering = r_u32(SF_DRAFT_GP + 3324u);
            sub_800C7BF8((sint32)ordering, packet);
        }
        ++index;
        packet += 24u;
    }
    return 0;
}

sint32 sub_800E2274(uint32 vector, uint32 matrix, uint32 output)
{
    uint32 value, translation, y, z;
    FUNCTION_MARKER(0x800E2274u, "SCUS_942.40");
    sub_800EADF4(matrix, vector, output);
    value = sf_character_event_read(output, 4u);
    translation = sf_character_event_read(matrix + 20u, 4u);
    sf_character_event_write(output, value + translation, 4u);
    value = sf_character_event_read(output + 4u, 4u);
    translation = sf_character_event_read(matrix + 24u, 4u);
    y = value + translation;
    z = sf_character_event_read(output + 8u, 4u);
    sf_character_event_write(output + 4u, y, 4u);
    translation = sf_character_event_read(matrix + 28u, 4u);
    sf_character_event_write(output + 8u, z + translation, 4u);
    return 0;
}

uint32 sub_80086540(uint16 item, uint32 delay)
{
    uint32 object, clock, deadline, sum;
    FUNCTION_MARKER(0x80086540u, "SCUS_942.40");
    object = sub_80083584(item);
    if (!object)
        return 0u;
    clock = r_u32(0x801169A4u);
    deadline = r_u32(object + 8u);
    sum = clock + delay;
    if (sum >= deadline)
    {
        w_u32(object + 8u, sum < clock ? 0xFFFFFFFFu : sum);
        sub_800834D8();
    }
    return r_u32(object + 8u);
}

void sub_80082E40(void)
{
    uint32 blocked, node, descriptor;
    FUNCTION_MARKER(0x80082E40u, "SCUS_942.40");
    blocked = r_u8(SF_DRAFT_GP + 1080u);
    node = r_u32(SF_DRAFT_GP + 1076u);
    if (blocked)
        return;
    sub_80016020(6u);
    if (!node)
        return;
    descriptor = r_u32(node);
    if (r_u32(descriptor + 16u) != 0x8007FEC8u)
        return;
    if (r_u32(SF_DRAFT_GP + 1076u) != node)
        return;
    do
        sub_8008294C(1u);
    while (r_u32(SF_DRAFT_GP + 1076u) == node);
}

sint32 sub_80084B58(uint32 record)
{
    uint32 node, item, flags;
    FUNCTION_MARKER(0x80084B58u, "SCUS_942.40");
    if (record >= 0x80120F70u)
        return 0;
    node = r_u32(record + 16u);
    if (node)
    {
        do
        {
            item = r_u32(node);
            sub_80086050(item);
            node = r_u32(node + 8u);
        } while (node);
    }
    else
    {
        flags = r_u32(record) & 0xFFFFFFFEu;
        w_u32(record, flags);
    }
    return 1;
}

sint32 sub_8004D044(void)
{
    uint32 index, object, identity, random;
    FUNCTION_MARKER(0x8004D044u, "SCUS_942.40");
    for (index = 0u; index < 4u; ++index)
    {
        identity = (uint32)(sint32)r_s16(0x801169A0u);
        identity |= (index << 12) | 0x4000u;
        object = sub_8004FCB4((sint32)identity);
        if (object)
        {
            random = (uint32)sub_800EC8F4();
            w_u32(object, ((random & 31u) << 16) | 0x8000FF00u);
        }
    }
    return 0;
}

uint32 sub_80040E7C(void)
{
    uint32 index, packet, ordering, result;
    FUNCTION_MARKER(0x80040E7Cu, "SCUS_942.40");
    for (index = 0u; index < 5u; ++index)
    {
        packet = r_u32(SF_DRAFT_GP + 736u);
        ordering = r_u32(SF_DRAFT_GP + 3376u);
        sub_800C7B68((sint32)ordering, (sint32)(packet + 44u * index));
    }
    for (index = 0u; index < 8u; ++index)
    {
        packet = r_u32(SF_DRAFT_GP + 740u);
        ordering = r_u32(SF_DRAFT_GP + 3376u);
        sub_800C7B68((sint32)ordering, (sint32)(packet + 44u * index));
    }
    packet = r_u32(SF_DRAFT_GP + 736u);
    result = sf_draft_call(0x8003A1A8u, 1u, &packet);
    w_u32(SF_DRAFT_GP + 736u, 0u);
    return result;
}

sint32 sub_800454C4(uint32 index)
{
    uint32 count, flags, counters, first, second;
    FUNCTION_MARKER(0x800454C4u, "SCUS_942.40");
    count = r_u8(0x8010C38Du + (index << 5));
    counters = 0x8012F0B0u + (index << 2);
    if (!count)
        return 0;
    flags = r_u32(0x8010C390u + (index << 5)) & 7u;
    if (flags)
    {
        second = r_u16(counters + 2u);
        first = r_u16(counters);
        return first + second >= count * (flags + 1u);
    }
    return r_u16(counters + 2u) >= count;
}

sint32 sub_80027A4C(sint16 identity)
{
    uint32 table, object, flags;
    FUNCTION_MARKER(0x80027A4Cu, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    object = r_u32(table + 76u * (uint32)(sint32)identity + 52u);
    flags = r_u32(r_u32(object + 16u)) & 0x200u;
    if (flags)
        return sub_8002FA48(1);
    return (sint32)flags;
}

sint32 sub_8002FA48(sint8 mode)
{
    uint32 state, selector, body;
    FUNCTION_MARKER(0x8002FA48u, "SCUS_942.40");
    if ((uint8)mode == 1u)
    {
        state = r_u32(0x80115FB8u);
        selector = 0u;
        if (state - 12u < 2u || state == 18u)
        {
            body = r_u32(r_u32(0x80116B9Cu) + 16u);
            if (r_u8(body + 8u) != 8u)
            {
                sf_draft_call(0x80082E40u, 0u, NULL);
                selector = 2u;
            }
        }
        if (selector != 2u)
        {
            state = r_u32(0x80115FB8u);
            selector = state - 19u >= 2u;
        }
        sf_draft_call(0x8002F5D8u, 1u, &selector);
    }
    else
        sf_draft_call(0x8002F804u, 0u, NULL);
    return r_u32(SF_DRAFT_GP + 536u) != 0u;
}

uint32 sub_8004FCB4(sint32 identity)
{
    sint32 count, index = 0;
    uint32 record;
    FUNCTION_MARKER(0x8004FCB4u, "SCUS_942.40");
    count = r_s32(SF_DRAFT_GP + 2676u);
    if (count <= 0)
        return 0u;
    record = r_u32(SF_DRAFT_GP + 3256u);
    do
    {
        if (r_s16(record + 30u) >= 0 && r_s16(record + 32u) == identity)
            return record;
        ++index;
        record += 52u;
    } while (index < count);
    return 0u;
}

sint32 sub_800D8F60(sint32 object)
{
    uint32 descriptor, flags;
    FUNCTION_MARKER(0x800D8F60u, "SCUS_942.40");
    descriptor = r_u32((uint32)object + 16u);
    if (!r_u32(descriptor + 36u))
        sub_800DDC34(1, 0u, 0x80013900u, 419);
    flags = r_u8((uint32)object + 10u) | 4u;
    w_u8((uint32)object + 10u, (uint8)flags);
    return sub_800D8ED0(descriptor, r_u32(descriptor + 36u));
}

uint32 sub_800DB3C4(uint32 input, uint32 output)
{
    uint32 transposed[12], index;
    FUNCTION_MARKER(0x800DB3C4u, "SCUS_942.40");
    for (index = 0u; index < 4u; ++index)
    {
        transposed[index] = sf_character_event_read(input, 4u);
        transposed[index + 4u] = sf_character_event_read(input + 4u, 4u);
        transposed[index + 8u] = sf_character_event_read(input + 8u, 4u);
        input += 16u;
    }
    return (uint32)sub_800DA628(sf_draft_guest_address(transposed), output);
}

uint32 sub_800183D4(uint32 context, uint8 mode)
{
    uint32 result;
    FUNCTION_MARKER(0x800183D4u, "SCUS_942.40");
    result = (uint8)sub_800182C0((sint32)context, mode);
    if (result == 1u)
        result = (uint8)sub_80018388(context, mode);
    return result;
}

uint32 sub_800CD630(uint32 slot)
{
    uint32 node;
    FUNCTION_MARKER(0x800CD630u, "SCUS_942.40");
    if (sf_character_event_read(slot, 4u))
        return 0u;
    if (!sf_character_event_read(slot + 4u, 4u))
        return 0u;
    node = (uint32)sub_800DE5E0(0x80116478u, (sint32)slot);
    sf_character_event_write(slot, node, 4u);
    return 1u;
}

sint32 sub_800501F8(sint16 identity)
{
    uint32 object, value;
    uint32 argument = (uint32)(sint32)(sint16)((uint16)identity | 0x4000u);
    FUNCTION_MARKER(0x800501F8u, "SCUS_942.40");
    object = sub_8004FCB4((sint32)argument);
    if (!object)
        return 0;
    value = (r_u32(object) & 0x00FFFF00u) - 1u;
    return value <= 0xFEFFu;
}

sint32 sub_800E027C(uint32 first, uint32 second, uint32 output)
{
    uint32 direction[3], left, right;
    FUNCTION_MARKER(0x800E027Cu, "SCUS_942.40");
    left = sf_character_event_read(first, 4u);
    right = sf_character_event_read(second, 4u);
    direction[0] = left - right;
    left = sf_character_event_read(first + 4u, 4u);
    right = sf_character_event_read(second + 4u, 4u);
    direction[1] = left - right;
    left = sf_character_event_read(first + 8u, 4u);
    right = sf_character_event_read(second + 8u, 4u);
    direction[1] = 0u;
    direction[2] = left - right;
    sub_800D9580(sf_draft_guest_address(direction), output);
    return 0;
}

uint32 sub_80084D70(uint8 index, uint8 enabled)
{
    uint32 record, result = enabled;
    FUNCTION_MARKER(0x80084D70u, "SCUS_942.40");
    if (index >= 7u)
        return result;
    record = 0x80120EF8u + 20u * index;
    result = r_u32(record);
    if (enabled)
        result |= 0x10u;
    else
        result &= 0xFFFFFFEFu;
    w_u32(record, result);
    return result;
}

sint32 sub_800677E4(sint32 object, uint32 point, sint32 parameter)
{
    FUNCTION_MARKER(0x800677E4u, "SCUS_942.40");
    sub_80057EF0(1, object, (sint32)point, 480);
    return sub_80050D1C(object, point, parameter, 0x00C0FFFF);
}

sint32 sub_800DEAE8(sint32 object, sint32 unused, uint32 output)
{
    uint32 transform, bounds[8], matrix[8];
    FUNCTION_MARKER(0x800DEAE8u, "SCUS_942.40");
    transform = r_u32((uint32)object + 12u);
    sub_800DE824((uint32)object, sf_draft_guest_address(bounds));
    sub_800DBBD4(transform, 0u, (sint32)sf_draft_guest_address(matrix));
    sf_draft_call(0x800DE958u, 3u, (uint32[]){sf_draft_guest_address(bounds), sf_draft_guest_address(matrix), output});
    return 0;
}

sint32 sub_800DA5C0(sint32 value, uint32 output)
{
    uint32 magnitude = (uint32)value, scale;
    FUNCTION_MARKER(0x800DA5C0u, "SCUS_942.40");
    if (value < 0)
        magnitude = 0u - magnitude;
    if ((sint32)magnitude < 16385)
        scale = 0u;
    else
    {
        scale = 4u;
        if (magnitude > 0x40000u)
        {
            scale = 8u;
            if (magnitude > 0x400000u)
                scale = magnitude > 0x4000000u ? 17u : 12u;
        }
    }
    sf_character_event_write(output, scale, 4u);
    return 0;
}

sint32 sub_8005B1FC(sint32 object)
{
    uint32 result;
    FUNCTION_MARKER(0x8005B1FCu, "SCUS_942.40");
    result = r_u32(r_u32((uint32)object + 28u) + 32u) & 0x100u;
    if (result)
        return sub_8005AE20(object);
    return (sint32)result;
}

sint32 sub_800FEDD4(uint32 low1, uint32 high1, uint32 low2, uint32 high2)
{
    FUNCTION_MARKER(0x800FEDD4u, "SCUS_942.40");
    if (high1 == high2 && low1 == low2)
        return 0;
    if (high1 & 0x7FFFFFFFu)
        return 1;
    if (low1)
        return 1;
    if (high2 & 0x7FFFFFFFu)
        return 1;
    if (low2)
        return 1;
    return 0;
}

sint32 sub_8004D0CC(void)
{
    uint32 head;
    FUNCTION_MARKER(0x8004D0CCu, "SCUS_942.40");
    if (r_s16(SF_DRAFT_GP + 3710u) == 3)
        return 3;
    head = r_u32(0x8011CDD8u);
    w_u16(SF_DRAFT_GP + 3710u, 3u);
    if (head)
        return (sint32)sub_800CD68C(0x8011CDD8u);
    return 3;
}

uint32 sub_800CD68C(uint32 slot)
{
    uint32 node;
    FUNCTION_MARKER(0x800CD68Cu, "SCUS_942.40");
    node = sf_character_event_read(slot, 4u);
    if (!node)
        return 0u;
    sub_800DE6E0(0x80116478u, node);
    sf_character_event_write(slot, 0u, 4u);
    return 1u;
}

sint32 sub_8002E344(uint32 object)
{
    uint32 flags, result, identity;
    FUNCTION_MARKER(0x8002E344u, "SCUS_942.40");
    flags = r_u8(object);
    result = flags & 0xFDu;
    if (flags & 2u)
    {
        identity = (uint32)(sint32)r_s16(object + 2u);
        w_u8(object, (uint8)result);
        sub_80050078((sint16)identity);
        result = (uint32)sub_8002AFB4((sint32)object);
    }
    return (sint32)result;
}

sint32 sub_8005B438(uint32 unused, uint32 context, uint32 point, uint32 output)
{
    uint32 reference, point_x, reference_x, point_z, reference_z;
    uint32 direction[3];
    FUNCTION_MARKER(0x8005B438u, "SCUS_942.40");
    reference = r_u32(context + 12u);
    point_x = sf_character_event_read(point, 4u);
    reference_x = r_u32(reference);
    direction[1] = 0u;
    direction[0] = point_x - reference_x;
    point_z = sf_character_event_read(point + 8u, 4u);
    reference_z = r_u32(reference + 8u);
    direction[2] = point_z - reference_z;
    return sub_800C720C(sf_draft_guest_address(direction), output);
}

sint32 sub_80020B70(uint32 first, uint32 second, uint32 third)
{
    uint32 node;
    FUNCTION_MARKER(0x80020B70u, "SCUS_942.40");
    node = sub_800208F4(first, second, third);
    if (!node)
        return 0;
    sub_800DE6E0(0x80119398u, node);
    w_u32(r_u32(node), 0xFFFFFFFFu);
    return 1;
}

uint32 sub_800DE824(uint32 object, uint32 output)
{
    uint32 result, maximum_y, minimum_y;
    FUNCTION_MARKER(0x800DE824u, "SCUS_942.40");
    result = sub_800D8E60(object, output);
    if (!result)
    {
        maximum_y = sf_character_event_read(output + 20u, 4u);
        minimum_y = sf_character_event_read(output + 4u, 4u);
        sf_character_event_write(output + 4u, 0u - maximum_y, 4u);
        sf_character_event_write(output + 20u, 0u - minimum_y, 4u);
    }
    return result;
}

uint32 sub_8002062C(uint32 output)
{
    uint32 mode, table, index, objects, result;
    FUNCTION_MARKER(0x8002062Cu, "SCUS_942.40");
    mode = r_u32(0x801191ECu);
    table = r_u32(0x80119208u);
    index = r_u32(table + 60u * mode);
    objects = r_u32(0x80119204u);
    result = r_u32(objects + 168u * index + 64u);
    sf_character_event_write(output, result, 4u);
    return result;
}

sint32 sub_80052448(sint32 value)
{
    uint32 magnitude = (uint32)value;
    FUNCTION_MARKER(0x80052448u, "SCUS_942.40");
    if (value < 0)
        magnitude = 0u - magnitude;
    if ((sint32)magnitude <= 0)
        return 0;
    sf_gte_write_data(30u, magnitude);
    sf_gte_read_data(31u);
    return 0x7FFFFFFF;
}

sint32 sub_800DC07C(sint32 object, uint32 vector)
{
    uint32 parent, transform = 0u;
    FUNCTION_MARKER(0x800DC07Cu, "SCUS_942.40");
    parent = r_u32((uint32)object + 32u);
    if (parent)
        transform = r_u32(parent + 32u);
    return sub_800DC0B8(object, transform, vector);
}

sint32 sub_800DC99C(uint32 object, uint32 vector)
{
    uint32 parent, transform = 0u;
    FUNCTION_MARKER(0x800DC99Cu, "SCUS_942.40");
    parent = r_u32(object + 32u);
    if (parent)
        transform = r_u32(parent + 32u);
    return sub_800DC8AC(object, (sint32)transform, (sint32)vector);
}

sint32 sub_80065978(uint32 object)
{
    sint32 index;
    FUNCTION_MARKER(0x80065978u, "SCUS_942.40");
    index = (sint8)r_u8(r_u32(object + 28u) + 77u);
    w_u32(0x8012F120u + ((uint32)index << 2), 0xFFFFFFFFu);
    return sub_800658F4(object);
}

sint32 sub_80029EF4(sint32 channel, uint32 event, uint32 object)
{
    uint32 result, flags;
    FUNCTION_MARKER(0x80029EF4u, "SCUS_942.40");
    result = (uint32)sub_8006BC98(channel, event, (sint32)object, 0u);
    flags = r_u8(object + 1u);
    result &= 0x7Fu;
    w_u8(object + 1u, (uint8)((flags & 0x80u) | result));
    return (sint32)result;
}

sint32 sub_80029F34(sint32 channel, uint32 object)
{
    uint32 result;
    FUNCTION_MARKER(0x80029F34u, "SCUS_942.40");
    sub_8006BE10(channel, r_u8(object + 1u) & 0x7Fu);
    result = r_u8(object + 1u) & 0x80u;
    w_u8(object + 1u, (uint8)result);
    return (sint32)result;
}

sint32 sub_8002EAF8(uint32 entity)
{
    uint32 matrix;
    FUNCTION_MARKER(0x8002EAF8u, "SCUS_942.40");
    matrix = r_u32(r_u32(entity + 8u) + 12u);
    w_u16(matrix + 2u, 0u);
    w_u16(matrix + 14u, 0u);
    w_u16(matrix + 6u, 0u);
    w_u16(matrix + 10u, 0u);
    return sub_800EA514(matrix, matrix);
}

sint32 sub_800791E8(uint32 object, uint32 node)
{
    uint32 head;
    FUNCTION_MARKER(0x800791E8u, "SCUS_942.40");
    w_u32(node, 0u);
    head = r_u32(r_u32(object + 8u) + 40u);
    w_u32(node + 4u, head);
    w_u32(r_u32(object + 8u) + 40u, node);
    head = r_u32(node + 4u);
    if (head)
        w_u32(head, node);
    return 1;
}

sint32 sub_8002F598(void)
{
    uint32 flags;
    sint32 index = 2;
    FUNCTION_MARKER(0x8002F598u, "SCUS_942.40");
    flags = r_u32(SF_DRAFT_GP + 2540u);
    while (index >= 0)
    {
        if ((flags >> (uint32)index) & 1u)
            return index;
        --index;
    }
    return index;
}

uint32 sub_800329A4(sint32 object)
{
    sint32 result;
    FUNCTION_MARKER(0x800329A4u, "SCUS_942.40");
    result = sub_80032340(object);
    if (result == -1)
        result = r_s16(r_u32((uint32)object + 20u));
    return (uint32)result;
}

uint32 sub_8002FC18(void)
{
    uint32 mode;
    FUNCTION_MARKER(0x8002FC18u, "SCUS_942.40");
    mode = r_u32(SF_DRAFT_GP + 536u);
    if (mode == 2u)
        return 0x8013C730u;
    if (mode >= 2u && mode < 5u)
        return r_u32(0x80115D84u);
    return 0u;
}

sint32 sub_800CD1EC(uint32 object)
{
    uint32 index = 0u, offset = 0u;
    FUNCTION_MARKER(0x800CD1ECu, "SCUS_942.40");
    do
    {
        if (r_u32(0x8012E154u + offset) == object)
            w_u32(0x8012E150u + offset, 0u);
        ++index;
        offset += 56u;
    } while (index < 60u);
    return 0;
}

uint32 sub_800C7C6C(uint32 packet, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2)
{
    FUNCTION_MARKER(0x800C7C6Cu, "SCUS_942.40");
    w_u32(packet + 8u, 0x07000000u);
    w_u32(packet + 4u, 0u);
    w_u32(packet + 12u, colour | 0x24000000u);
    w_u32(packet + 16u, xy0);
    w_u32(packet + 20u, uv0);
    w_u32(packet + 24u, xy1);
    w_u32(packet + 28u, uv1);
    w_u32(packet + 32u, xy2);
    w_u32(packet + 36u, uv2);
    return 0x24000000u;
}

uint32 sub_80019550(uint32 object, uint32 output)
{
    uint32 value, displacement;
    FUNCTION_MARKER(0x80019550u, "SCUS_942.40");
    value = sf_character_event_read(output + 8u, 4u);
    displacement = r_u32(object + 60u);
    sf_character_event_write(output + 8u, value + displacement, 4u);
    return (uint8)sub_80018FB8(object, (sint32)output);
}

uint32 sub_80017EA4(void)
{
    uint32 result, queue;
    FUNCTION_MARKER(0x80017EA4u, "SCUS_942.40");
    result = r_u8(SF_DRAFT_GP + 3625u);
    if (!result)
        return result;
    queue = r_u32(0x801162E8u);
    w_u8(SF_DRAFT_GP + 3625u, 0u);
    return sf_draft_call(0x8008BCACu, 1u, &queue);
}

sint32 sub_8002AFB4(sint32 entity)
{
    uint32 result;
    FUNCTION_MARKER(0x8002AFB4u, "SCUS_942.40");
    result = r_u8(0x8011692Cu);
    if (!result)
        result = (uint32)sub_80029FD4(0x8010B694u, 2, 29, (uint32)entity);
    return (sint32)result;
}

sint32 sub_8002A404(uint32 object)
{
    uint32 flags, result;
    FUNCTION_MARKER(0x8002A404u, "SCUS_942.40");
    flags = r_u8(object + 32u);
    result = flags & 0x7Fu;
    if (flags & 0x80u)
    {
        w_u8(object + 32u, (uint8)result);
        result = (uint32)sub_800CD1EC(object);
    }
    return (sint32)result;
}

sint32 sub_8005B484(sint32 object)
{
    uint32 state;
    sint32 result;
    FUNCTION_MARKER(0x8005B484u, "SCUS_942.40");
    state = r_u32((uint32)object + 28u);
    result = sub_80058FC0(object);
    if (!result)
        w_u16(state + 48u, 0u);
    return result;
}

sint32 sub_8005B4BC(sint32 object)
{
    uint32 state;
    sint32 result;
    FUNCTION_MARKER(0x8005B4BCu, "SCUS_942.40");
    state = r_u32((uint32)object + 28u);
    result = sub_80059108(object);
    if (!result)
        w_u16(state + 48u, 0u);
    return result;
}

sint32 sub_80030CC0(void)
{
    FUNCTION_MARKER(0x80030CC0u, "SCUS_942.40");
    return 1;
}

void sub_80080748(uint32 object)
{
    FUNCTION_MARKER(0x80080748u, "SCUS_942.40");
    w_u32(object + 24u, 0u);
}

void sub_800354FC(void)
{
    FUNCTION_MARKER(0x800354FCu, "SCUS_942.40");
    w_u8(0x8010BB4Cu, 0u);
}

void sub_8003558C(sint8 value)
{
    FUNCTION_MARKER(0x8003558Cu, "SCUS_942.40");
    w_u8(0x8010BB4Du, (uint8)value);
}

void sub_800D85A8(uint32 index)
{
    FUNCTION_MARKER(0x800D85A8u, "SCUS_942.40");
    w_u8(0x80116888u + index, 0u);
}

void sub_8003550C(uint32 value, sint8 flag)
{
    FUNCTION_MARKER(0x8003550Cu, "SCUS_942.40");
    w_u32(0x8010BCA8u, value);
    w_u8(0x8010BCACu, (uint8)flag);
}

uint32 sub_8008A3BC(sint32 owner, uint32 state)
{
    FUNCTION_MARKER(0x8008A3BCu, "SCUS_942.40");
    return (uint32)sub_80089684(owner, state, state + 216u);
}

uint32 sub_8008A3FC(sint32 owner, uint32 state)
{
    FUNCTION_MARKER(0x8008A3FCu, "SCUS_942.40");
    return (uint32)sub_80089684(owner, state, state + 432u);
}

void sub_8004D114(uint32 unused, sint32 value)
{
    FUNCTION_MARKER(0x8004D114u, "SCUS_942.40");
    w_u8(SF_DRAFT_GP + 2780u, value < 0 ? 0u : (uint8)value);
}

sint32 sub_80073C44(sint32 object, uint32 head)
{
    uint32 node, previous = 0u, next;
    FUNCTION_MARKER(0x80073C44u, "SCUS_942.40");
    node = r_u32(head);
    while (node)
    {
        if (r_u32(node) == (uint32)object)
            break;
        previous = node;
        node = r_u32(node + 16u);
    }
    if (!node)
        return 0;
    next = r_u32(node + 16u);
    if (previous)
        w_u32(previous + 16u, next);
    else
        w_u32(head, next);
    if (r_u8(node + 7u) == 1u)
    {
        next = r_u32(SF_DRAFT_GP + 1008u);
        w_u32(SF_DRAFT_GP + 1008u, node);
        w_u32(node + 16u, next);
    }
    else
        w_u32(node + 16u, 0u);
    return 1;
}

sint32 sub_80073DF8(sint32 object)
{
    FUNCTION_MARKER(0x80073DF8u, "SCUS_942.40");
    sub_80073C44(object, 0x80128E7Cu);
    return 1;
}

sint32 sub_80073E20(sint32 object)
{
    FUNCTION_MARKER(0x80073E20u, "SCUS_942.40");
    sub_80073C44(object, 0x80128E80u);
    return 1;
}

sint32 sub_80027DCC(void)
{
    FUNCTION_MARKER(0x80027DCCu, "SCUS_942.40");
    return sub_8006BC98(0, 2u, 0, 0u);
}

uint32 sub_800D8E60(uint32 object, uint32 output)
{
    uint32 source, first, second, third, fourth;
    FUNCTION_MARKER(0x800D8E60u, "SCUS_942.40");
    source = r_u32(object + 16u);
    first = r_u32(source);
    second = r_u32(source + 4u);
    third = r_u32(source + 8u);
    fourth = r_u32(source + 12u);
    sf_character_event_write(output, first, 4u);
    sf_character_event_write(output + 4u, second, 4u);
    sf_character_event_write(output + 8u, third, 4u);
    sf_character_event_write(output + 12u, fourth, 4u);
    first = r_u32(source + 16u);
    second = r_u32(source + 20u);
    third = r_u32(source + 24u);
    fourth = r_u32(source + 28u);
    sf_character_event_write(output + 16u, first, 4u);
    sf_character_event_write(output + 20u, second, 4u);
    sf_character_event_write(output + 24u, third, 4u);
    sf_character_event_write(output + 28u, fourth, 4u);
    return 0u;
}
