#include "game_draft.h"

static uint32 sf_camera_event_find_values(uint32 kind, uint32 coordinates, uint32 payload, const uint32 *native_coordinates);
static uint32 sf_camera_event_insert_values(uint32 kind, uint32 coordinates, uint32 payload, const uint32 *native_coordinates);
static sint32 sf_camera_event_remove_values(uint32 kind, uint32 coordinates, uint32 payload, const uint32 *native_coordinates);

uint32 sub_8001D0AC(uint8 enabled, uint32 property, uint32 position, uint32 payload, uint8 flag)
{
    uint8 active = enabled;
    uint32 result, camera, selected;
    uint32 local_position[3];
    FUNCTION_MARKER(0x8001D0AC, "SCUS_942.40");
    result = sf_camera_event_gate_native(&active, 10, position, payload);
    if (!result)
        return result;
    if (property)
        w_u32(0x80119194, property);
    if (position)
        sub_800DC8AC(0x801191C8, 0, position);
    else
    {
        camera = r_u32(0x80115D84);
        local_position[0] = r_u32(r_u32(r_u32(camera)) + 20);
        local_position[1] = r_u32(r_u32(r_u32(camera)) + 24);
        local_position[2] = r_u32(r_u32(r_u32(camera)) + 28);
        local_position[1] = 0 - local_position[1];
        sf_model_set_position_native(0x801191C8, 0, local_position);
    }
    w_u32(0x801191A0, 0x801191C8);
    if (sub_8001C780(10, active, &selected) == 1)
        sub_8001B584((sint32)selected, active, flag);
    return sub_8001C838(10, active);
}

/* the original gate borrows one private byte and never retains its address */
static uint32 sf_camera_event_gate_values(uint8 *enabled, uint32 kind, uint32 coordinates, uint32 payload, const uint32 *native_coordinates)
{
    uint32 node;
    if (*enabled)
    {
        if ((uint8)(native_coordinates ? sf_camera_event_insert_values(kind, coordinates, payload, native_coordinates) : sub_80020A8C(kind, coordinates, payload)))
            goto inserted;
        if (*enabled)
            return 0;
    }
    if (!(uint8)(native_coordinates ? sf_camera_event_remove_values(kind, coordinates, payload, native_coordinates) : sub_80020B70(kind, coordinates, payload)))
        return 0;
inserted:
    if (!*enabled)
    {
        node = r_u32(0x80119398);
        while (node)
        {
            if (r_u32(r_u32(node)) == kind)
            {
                *enabled = 1;
                break;
            }
            node = r_u32(node + 8);
        }
    }
    return 1;
}

uint32 sf_camera_event_gate_native(uint8 *enabled, uint32 kind, uint32 coordinates, uint32 payload)
{
    return sf_camera_event_gate_values(enabled, kind, coordinates, payload, NULL);
}

uint32 sf_camera_event_gate_coordinates_native(uint8 *enabled, uint32 kind, const uint32 coordinates[4], uint32 payload)
{
    return sf_camera_event_gate_values(enabled, kind, 0, payload, coordinates);
}

uint32 sub_800CDBC8(uint32 primitive, sint32 depth)
{
    FUNCTION_MARKER(0x800CDBC8, "SCUS_942.40");
    uint32 configuration = r_u32(0x80116458);
    uint32 minimum = configuration & 0xFFFF;
    uint32 shift = ((configuration >> 16) - 1) & 31;
    sint32 span = (sint32)(4096 - minimum) >> shift;
    uint32 maximum = minimum + span;
    uint32 enabled = r_u32(0x80116450);
    if (!enabled)
        return 0;
    uint32 below_maximum = depth < (sint32)maximum;
    if ((sint32)minimum >= depth)
        return below_maximum;
    if (!below_maximum)
    {
        w_u8(primitive + 22, 0);
        w_u8(primitive + 21, 0);
        w_u8(primitive + 20, 0);
        return 0;
    }
    uint32 remaining = maximum - (uint32)depth;
    uint32 denominator = span;
    uint32 red = r_u8(primitive + 20) * remaining / denominator;
    uint32 green = r_u8(primitive + 21) * remaining / denominator;
    uint32 blue = r_u8(primitive + 22) * remaining / denominator;
    w_u8(primitive + 20, red);
    w_u8(primitive + 21, green);
    w_u8(primitive + 22, blue);
    return blue;
}

uint32 sub_8004D134(uint32 entity, uint32 output)
{
    uint32 model, models, offset, x, y, z, fourth, result, property;
    sint32 auxiliary;
    FUNCTION_MARKER(0x8004D134u, "SCUS_942.40");
    if (entity && (model = r_u32(entity + 8u)) && (models = r_u32(model + 24u)))
    {
        offset = 4u * r_u8(0x80116744u);
        x = r_u32(r_u32(models + offset) + 20u);
        w_u32(output, x);
        models = r_u32(r_u32(entity + 8u) + 24u);
        y = r_u32(r_u32(models + offset) + 24u);
        w_u32(output + 4u, y);
        models = r_u32(r_u32(entity + 8u) + 24u);
        z = r_u32(r_u32(models + offset) + 28u);
        y = r_u32(output + 4u);
        property = r_u8(0x8011674Cu);
        result = 0u - y;
        w_u32(output + 4u, result);
        w_u32(output + 8u, z);
        if (!property)
        {
            result -= 8u;
            w_u32(output + 4u, result);
        }
        return result;
    }
    if (r_u8(0x8011674Cu))
    {
        result = sub_8002FC5C(&auxiliary);
        x = r_u32(result);
        y = r_u32(result + 4u);
        z = r_u32(result + 8u);
        fourth = r_u32(result + 12u);
    }
    else
    {
        result = r_u32(r_u32(0x80116740u) + 20u);
        x = r_u32(result + 116u);
        y = r_u32(result + 120u);
        z = r_u32(result + 124u);
        fourth = r_u32(result + 128u);
    }
    w_u32(output, x);
    w_u32(output + 4u, y);
    w_u32(output + 8u, z);
    w_u32(output + 12u, fourth);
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
    uint32 index, entry, length, count, next, slot, value, result;
    FUNCTION_MARKER(0x8003A1A8u, "SCUS_942.40");
    index = (uint32)((sint32)(0xBA2E8BA3u * (block - 0x8011AB28u)) >> 2);
    if (index >= 42u)
        return 2u;
    entry = 0x8011B260u + 4u * index;
    length = r_u32(entry);
    if ((sint32)length <= 0)
        return 3u;
    count = 1u;
    next = index + count;
    result = 0u;
    if ((sint32)length > 1)
    {
        do
        {
            slot = 0x8011B260u + 4u * next;
            value = r_u32(slot);
            ++count;
            if (value != 0u)
            {
                result = 3u;
                goto released;
            }
            w_u32(slot, 0xFFFFFFFFu);
            length = r_u32(entry);
            next = index + count;
        } while ((sint32)count < (sint32)length);
    }
    if (r_u32(0x8011B260u + 4u * next) != 0u)
        result = 3u;
released:
    w_u32(entry, 0xFFFFFFFFu);
    return result;
}

uint32 sub_8002E230(uint32 entity)
{
    uint32 flags, model, x, y, z, dx, dy, dz, position[3];
    sint32 axis_x, axis_y, axis_z;
    FUNCTION_MARKER(0x8002E230u, "SCUS_942.40");
    flags = r_u8(entity);
    if (flags & 2u)
        return 2;
    model = r_u32(r_u32(entity + 8u) + 12u);
    w_u8(entity, flags | 2u);
    x = r_u32(model + 20u);
    y = r_u32(model + 24u);
    z = r_u32(model + 28u);
    y = 0u - y;
    axis_x = r_s16(model + 4u);
    axis_y = r_s16(model + 10u);
    axis_z = r_s16(model + 16u);
    axis_y = -axis_y;
    dx = sub_800C6D4C(axis_x, 192);
    dy = sub_800C6D4C(axis_y, 192);
    dz = sub_800C6D4C(axis_z, 192);
    position[0] = x - dx;
    position[1] = y - dy - 48u;
    position[2] = z - dz;
    sf_effect_impact_native(r_s16(entity + 2u), position, 1024, 0);
    return sub_8002AF78((sint32)entity);
}

uint32 sub_8002E13C(uint32 entity)
{
    uint32 model, x, y, z, dx, dy, dz, position[3];
    sint32 axis_x, axis_y, axis_z;
    FUNCTION_MARKER(0x8002E13Cu, "SCUS_942.40");
    model = r_u32(r_u32(entity + 8u) + 12u);
    x = r_u32(model + 20u);
    y = r_u32(model + 24u);
    z = r_u32(model + 28u);
    y = 0u - y;
    axis_x = r_s16(model + 4u);
    axis_y = r_s16(model + 10u);
    axis_z = r_s16(model + 16u);
    axis_y = -axis_y;
    dx = sub_800C6D4C(axis_x, 192);
    dy = sub_800C6D4C(axis_y, 192);
    dz = sub_800C6D4C(axis_z, 192);
    position[0] = x - dx;
    position[1] = y - dy - 48u;
    position[2] = z - dz;
    return sf_effect_impact_native(r_s16(entity + 2u), position, 1024, 1);
}

static uint32 sf_camera_vectors_store_values(uint32 index, uint32 value, uint32 optional_a, uint32 optional_b, uint32 first, uint32 second, uint8 flag, const uint32 *native_first, const uint32 *native_second)
{
    uint32 offset = 60 * index, record, a, b, c, d;
    record = r_u32(0x80119208) + offset;
    w_u32(record + 12, value);
    if (optional_a)
        w_u32(r_u32(0x80119208) + offset + 16, optional_a);
    if (optional_b)
        w_u32(r_u32(0x80119208) + offset + 20, optional_b);
    if (first || native_first)
    {
        record = r_u32(0x80119208) + offset;
        a = (native_first ? native_first[0] : r_u32(first));
        b = (native_first ? native_first[1] : r_u32(first + 4));
        c = (native_first ? native_first[2] : r_u32(first + 8));
        d = (native_first ? native_first[3] : r_u32(first + 12));
        w_u32(record + 24, a);
        w_u32(record + 28, b);
        w_u32(record + 32, c);
        w_u32(record + 36, d);
    }
    if (second || native_second)
    {
        record = r_u32(0x80119208) + offset;
        a = (native_second ? native_second[0] : r_u32(second));
        b = (native_second ? native_second[1] : r_u32(second + 4));
        c = (native_second ? native_second[2] : r_u32(second + 8));
        d = (native_second ? native_second[3] : r_u32(second + 12));
        w_u32(record + 40, a);
        w_u32(record + 44, b);
        w_u32(record + 48, c);
        w_u32(record + 52, d);
    }
    record = r_u32(0x80119208) + offset;
    w_u8(record + 56, flag);
    return record;
}

uint32 sub_8001D29C(uint32 index, uint32 value, uint32 optional_a, uint32 optional_b, uint32 first, uint32 second, uint8 flag)
{
    FUNCTION_MARKER(0x8001D29C, "SCUS_942.40");
    return sf_camera_vectors_store_values(index, value, optional_a, optional_b, first, second, flag, NULL, NULL);
}

uint32 sf_camera_vectors_store_native(uint32 index, uint32 value, uint32 optional_a, uint32 optional_b, const uint32 first[4], const uint32 second[4], uint8 flag)
{
    return sf_camera_vectors_store_values(index, value, optional_a, optional_b, 0, 0, flag, first, second);
}

uint32 sub_80066848(sint16 identity)
{
    uint32 table, row, linked, type, types, result;
    FUNCTION_MARKER(0x80066848, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    row = table + 76 * (uint32)(sint32)identity;
    linked = r_u32(row + 48);
    if (linked == 0xFFFFFFFF || identity == 666)
        return 0xFFFFFFFF;
    type = r_u32(row);
    types = r_u32(0x80116B98);
    if (r_s16(types + 20 * type) != 53)
        return 53;
    result = linked << 2;
    if (linked == 666)
        return result;
    row = table + 76 * linked;
    type = r_u32(row);
    if (r_s16(types + 20 * type) != 46)
        return 46;
    result = r_u8(r_u32(row + 52) + 1) & 0x80;
    if (!result)
        return sub_8006A2B8(-1, identity);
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
        table = r_u32(0x80116798u);
        position[0] = r_s16(table + 12u * point);
        point = r_u8(state + 67u);
        position[1] = r_s16(table + 12u * point + 2u);
        point = r_u8(state + 67u);
        position[2] = r_s16(table + 12u * point + 4u);
        sf_actor_point_direction_native(entity, position, state);
        w_u16(state + 48u, 0x7FFFu);
        flags = r_u32(state + 32u);
        w_u16(0x80116B50u, 5u);
        flags |= 0x1000u;
        w_u32(state + 32u, flags);
        return flags;
    }
    if (!(r_u32(state + 32u) & 0x1000u))
    {
        w_u8(state + 70u, 6u);
        return sub_8005C2AC(entity);
    }
    return 6u;
}

static uint32 sf_camera_event_insert_values(uint32 kind, uint32 coordinates, uint32 payload, const uint32 *native_coordinates)
{
    uint32 slot = payload, index, first, second, third, fourth, node;
    if (!coordinates && !native_coordinates)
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
    if (!slot || (native_coordinates ? sf_camera_event_find_values(kind, coordinates, payload, native_coordinates) : sub_800208F4(kind, coordinates, payload)))
        return 0u;
    w_u32(slot, kind);
    first = (native_coordinates ? native_coordinates[0] : r_u32(coordinates));
    second = (native_coordinates ? native_coordinates[1] : r_u32(coordinates + 4u));
    third = (native_coordinates ? native_coordinates[2] : r_u32(coordinates + 8u));
    fourth = (native_coordinates ? native_coordinates[3] : r_u32(coordinates + 12u));
    w_u32(slot + 4u, first);
    w_u32(slot + 8u, second);
    w_u32(slot + 12u, third);
    w_u32(slot + 16u, fourth);
    node = (uint32)sub_800DE5E0(0x80119398u, (sint32)slot);
    w_u32(0x80119398u, node);
    return 1u;
}

uint32 sub_80020A8C(uint32 kind, uint32 coordinates, uint32 payload)
{
    FUNCTION_MARKER(0x80020A8Cu, "SCUS_942.40");
    return sf_camera_event_insert_values(kind, coordinates, payload, NULL);
}

uint32 sub_80020990(uint32 enabled, uint32 kind, uint32 coordinates, uint32 payload)
{
    uint32 result, node;
    FUNCTION_MARKER(0x80020990u, "SCUS_942.40");
    if (r_u8(enabled))
    {
        result = sub_80020A8C(kind, coordinates, payload);
        if ((uint8)result)
            goto inserted;
        if (r_u8(enabled))
            return 0u;
    }
    if (!(uint8)sub_80020B70(kind, coordinates, payload))
        return 0u;
inserted:
    if (!r_u8(enabled))
    {
        node = r_u32(0x80119398u);
        while (node)
        {
            if (r_u32(r_u32(node)) == kind)
            {
                w_u8(enabled, 1);
                break;
            }
            node = r_u32(node + 8u);
        }
    }
    return 1u;
}

uint32 sub_8008BF10(sint32 index)
{
    uint32 count, current = index, source, destination, value, offset;
    FUNCTION_MARKER(0x8008BF10, "SCUS_942.40");
    count = r_u32(0x8011683C) - 1;
    w_u32(0x8011683C, count);
    if ((sint32)current < (sint32)count)
    {
        source = 0x80121758 + 6 * (current + 1);
        destination = 0x80121758 + 6 * current;
        do
        {
            value = r_u16(source);
            w_u16(destination, value);
            value = r_u16(source + 4);
            ++current;
            w_u16(destination + 4, value);
            value = r_u16(source + 2);
            source += 6;
            w_u16(destination + 2, value);
            destination += 6;
        } while ((sint32)current < (sint32)count);
    }
    offset = 6 * r_u32(0x8011683C);
    w_u16(0x80121758 + offset, 0xFFFF);
    w_u16(0x8012175C + offset, 0xFFFF);
    w_u16(0x8012175A + offset, 0xFFFF);
    return offset;
}

uint32 sub_8008BBCC(void)
{
    uint32 index, name = 0, level, format, value;
    uint16 item;
    FUNCTION_MARKER(0x8008BBCC, "SCUS_942.40");
    for (index = 0; index < 9; ++index)
    {
        if (r_u32(0x8010BAF4 + 4 * index) == 1)
        {
            name = r_u32(0x8010BB18 + 4 * index);
            break;
        }
    }
    level = r_u16(0x80130C88);
    format = r_u32(0x801161C8);
    if (level - 10 < 2 || level - 12 < 2)
        value = r_u32(0x801161C4);
    else
        value = r_u32(0x80116324);
    sub_800EC924(0x801216D8, format, name, value);
    item = sub_80085D04(0x801216D8, 100);
    w_u16(0x80116374, item);
    sub_80016834(0x80017EA4, 99, 0xE0C00000, item);
    item = r_u16(0x80116374);
    sub_800861AC(item, 1);
    return r_u16(0x80116374);
}

uint32 sub_80030CC8(uint32 object)
{
    uint32 first, second, third, fourth, target, source, transform, group;
    FUNCTION_MARKER(0x80030CC8u, "SCUS_942.40");
    group = r_u32(object + 3028u);
    transform = r_u32(object + 3036u);
    if (group)
    {
        /* keep field reads without overwriting the saved return address */
        (void)r_u32(object + 3040u);
        (void)r_u32(object + 3044u);
        (void)r_u32(object + 3048u);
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

sint32 sub_800C277C(uint32 resource, sint16 index, sint16 field)
{
    FUNCTION_MARKER(0x800C277C, "SCUS_942.40");
    if (index == -1)
        return -1;
    if (r_u8(resource + 12) - 1 < index)
        return 0;
    uint32 records = r_u32(resource + 4);
    if ((r_u16(records + index * 24) & 31) == 11)
    {
        ++index;
        field = -1;
    }
    if (field == -2)
        return r_u8(records + index * 24 + 7);
    if (field == -1)
        return r_u8(records + index * 24 + 3);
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
    left = r_u32(first);
    right = r_u32(second);
    x = left - right;
    left = r_u32(first + 4u);
    right = r_u32(second + 4u);
    if ((sint32)x < 0)
        x = 0u - x;
    y = left - right;
    left = r_u32(first + 8u);
    right = r_u32(second + 8u);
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
    return x + ((sint32)sum >> 2);
}

uint32 sub_8002FC5C(sint32 *output)
{
    sint32 selected = -1, index, count;
    uint32 pointer, table, object;
    FUNCTION_MARKER(0x8002FC5Cu, "SCUS_942.40");
    if (!output)
        return 0x80119550u;
    if (r_u32(0x80119578u) == 1)
    {
        pointer = r_u32(0x801195B8u);
        index = r_u16(pointer + 20u) & 0x3FF;
        count = r_s32(0x80116A5Cu);
        if (index < count)
        {
            table = r_u32(0x80115CCCu);
            object = r_u32(table + 76u * (uint32)index + 52u);
            if (r_u8(object + 34u) == 2 && r_u32(0x80115E90u))
                selected = index;
        }
    }
    *output = selected;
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
    w_u32(output, first);
    w_u32(output + 4u, second);
    w_u32(output + 8u, third);
    w_u32(output + 12u, fourth);
    first = r_u32(source + 16u);
    second = r_u32(source + 20u);
    third = r_u32(source + 24u);
    fourth = r_u32(source + 28u);
    w_u32(output + 16u, first);
    w_u32(output + 20u, second);
    w_u32(output + 24u, third);
    w_u32(output + 28u, fourth);
    first = r_u16(output);
    second = r_u16(output + 4u);
    translation_x = r_u32(output + 20u);
    w_u16(output, (uint16)(first));
    first = r_u16(output + 2u);
    w_u16(output + 4u, (uint16)(second));
    second = r_u16(output + 8u);
    w_u16(output + 2u, (uint16)(0u - first));
    first = r_u16(output + 6u);
    w_u16(output + 8u, (uint16)(second));
    second = r_u16(output + 12u);
    w_u16(output + 6u, (uint16)(0u - first));
    first = r_u16(output + 10u);
    w_u16(output + 12u, (uint16)(second));
    second = r_u16(output + 16u);
    w_u16(output + 10u, (uint16)(0u - first));
    first = r_u16(output + 14u);
    w_u16(output + 16u, (uint16)(second));
    translation_z = r_u32(output + 28u);
    w_u16(output + 14u, (uint16)(0u - first));
    result = r_u32(output + 24u);
    w_u32(output + 20u, translation_x);
    w_u32(output + 28u, translation_z);
    result = 0u - result;
    w_u32(output + 24u, result);
    return (sint32)result;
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
        midpoint = (sint32)midpoint >> 1;
        midpoint = 0u - midpoint;
    }
    else
        midpoint = (sint32)midpoint >> 1;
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
    cursor = r_u8(0x80116778u) & 3u;
    animation = r_s16(0x8010CB1Cu + (cursor << 1));
    sub_8006C620((uint32)animation, (sint32)object, 0);
    cursor = r_u8(0x80116778u);
    state = r_u32(object + 28u);
    w_u8(0x80116778u, (uint8)(cursor + 1u));
    result = r_u32(state + 32u) | 0x80000000u;
    w_u32(state + 32u, result);
    return result;
}

uint32 sub_8008B5BC(sint16 item)
{
    uint32 name, flag, suffix, format;
    FUNCTION_MARKER(0x8008B5BC, "SCUS_942.40");
    name = r_u32(0x8010DE20 + 4 * (uint32)(sint32)item);
    if (item == 18)
        flag = r_u8(0x8010C5EE);
    else if (item == 19)
        flag = r_u8(0x8010C60E);
    else
        return name;
    format = r_u32(0x80116164);
    suffix = flag == 1 ? 0x80116140 : 0x80116378;
    sub_800EC924(0x80121718, format, name, suffix);
    return 0x80121718;
}

sint32 sub_8001CDAC(uint8 enabled, uint32 entity, uint32 other, uint8 flag)
{
    uint32 payload;
    FUNCTION_MARKER(0x8001CDACu, "SCUS_942.40");
    if (sub_8001C780(5, enabled, &payload) == 1)
    {
        if (entity)
            w_u32(0x80119194u, entity);
        if (other)
            w_u32(0x80119198u, other);
        sub_8001B584((sint32)payload, enabled, flag);
    }
    sub_8001C838(5, enabled);
    return 1;
}

uint32 sub_80044870(void)
{
    sint32 count, random;
    uint32 mode, result;
    FUNCTION_MARKER(0x80044870, "SCUS_942.40");
    mode = r_u32(0x80115F3C);
    if (mode != 2 && mode != 3)
        return 3;
    if ((sub_800EC8F4() & 15) == 15)
    {
        random = (sint32)sub_800EC8F4();
        result = (uint32)(random % 6);
    }
    else
    {
        count = r_s32(0x80116670);
        result = (uint32)count - 1;
        if (count <= 0)
            return result;
    }
    w_u32(0x80116670, result);
    return result;
}

sint32 sub_8001CEF0(uint8 enabled, uint32 context, uint8 mode)
{
    uint32 payload;
    FUNCTION_MARKER(0x8001CEF0u, "SCUS_942.40");
    if (sub_8001C780(7, enabled, &payload) == 1)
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
    if (sub_8001C780(8, enabled, &payload) == 1)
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
        candidate = r_s8(entry + 8u + index);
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
    FUNCTION_MARKER(0x800C8328, "SCUS_942.40");
    uint32 model = r_u32(object + 16);
    uint32 resource = r_u32(model + 32);
    if ((resource >> 24) != 0x80)
        return 25;
    uint32 table = sub_800C6A94(resource);
    if (!table)
        return 9;
    for (uint32 index = 0; index < 16; ++index)
    {
        uint16 entry = r_u16(table);
        if ((entry & 0x7FFF) == identity)
            return 0;
        if (entry == 0xFFFF)
            return 9;
        table += 4;
    }
    return 9;
}

sint32 sub_80048A70(uint32 target)
{
    uint32 node, previous = 0u, body, previous_body, next;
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

static uint32 sf_camera_event_find_values(uint32 kind, uint32 coordinates, uint32 payload, const uint32 *native_coordinates)
{
    uint32 node, object, left, right;
    node = r_u32(0x80119398u);
    if (!coordinates && !native_coordinates && !payload)
        return 0u;
    while (node)
    {
        object = r_u32(node);
        if (object == payload)
            return node;
        if (!payload && r_u32(object) == kind)
        {
            left = r_u32(object + 4u);
            right = (native_coordinates ? native_coordinates[0] : r_u32(coordinates));
            if (left == right)
            {
                left = r_u32(object + 8u);
                right = (native_coordinates ? native_coordinates[1] : r_u32(coordinates + 4u));
                if (left == right)
                {
                    left = r_u32(object + 12u);
                    right = (native_coordinates ? native_coordinates[2] : r_u32(coordinates + 8u));
                    if (left == right)
                        return node;
                }
            }
        }
        node = r_u32(node + 8u);
    }
    return 0u;
}

uint32 sub_800208F4(uint32 kind, uint32 coordinates, uint32 payload)
{
    FUNCTION_MARKER(0x800208F4u, "SCUS_942.40");
    return sf_camera_event_find_values(kind, coordinates, payload, NULL);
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
        sub_8006C9D4(mode, value - 100);
        argument = r_u32(0x80116AB0u);
        sub_8006CA74(-1, (sint32)argument);
        return 0xFFFFu;
    }
    if (value <= 0)
        return 0xFFFFu;
    mode = r_s16(0x80130C88u);
    sub_8006C9D4(mode, value);
    return (uint16)sub_8008BBCC();
}

uint32 sub_8005C96C(uint32 owner, sint32 index)
{
    uint32 offset, target;
    sint32 event;
    FUNCTION_MARKER(0x8005C96Cu, "SCUS_942.40");
    offset = 12u * (uint32)index;
    event = r_s16(0x8010C8DCu + offset);
    if (event)
        sub_80028F3C(r_s16(owner + 2u), event);
    target = r_u32(0x8010C8E0u + offset);
    if (!target)
        return 0u;
    return sf_actor_sequence_callback_native(target, owner);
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
            ordering = r_u32(0x80116964);
            sub_800C7BF8((sint32)ordering, packet);
        }
        ++index;
        packet += 24u;
    }
    return 0;
}

static sint32 sf_transform_matrix_to_guest(uint32 vector, uint32 matrix, const uint32 *native_matrix, uint32 output)
{
    MATRIX native_rotation;
    MATRIX *rotation;
    if (native_matrix)
    {
        memcpy(&native_rotation, native_matrix, sizeof(native_rotation));
        rotation = &native_rotation;
    }
    else
        rotation = (MATRIX *)psx_addr(matrix, 20);
    VECTOR *input = (VECTOR *)psx_addr(vector, 12);
    VECTOR transformed;
    if (!rotation || !input)
        abort();
    ApplyMatrixLV(rotation, input, &transformed);
    w_u32(output, transformed.vx);
    w_u32(output + 4, transformed.vy);
    w_u32(output + 8, transformed.vz);
    uint32 value = r_u32(output);
    uint32 translation = native_matrix ? native_matrix[5] : r_u32(matrix + 20);
    w_u32(output, value + translation);
    value = r_u32(output + 4);
    translation = native_matrix ? native_matrix[6] : r_u32(matrix + 24);
    uint32 y = value + translation;
    uint32 z = r_u32(output + 8);
    w_u32(output + 4, y);
    translation = native_matrix ? native_matrix[7] : r_u32(matrix + 28);
    w_u32(output + 8, z + translation);
    return 0;
}

sint32 sub_800E2274(uint32 vector, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2274, "SCUS_942.40");
    return sf_transform_matrix_to_guest(vector, matrix, NULL, output);
}

void sf_transform_matrix_native_guest(uint32 position, const uint32 matrix[8], uint32 output)
{
    sf_transform_matrix_to_guest(position, 0, matrix, output);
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
    blocked = r_u8(0x801160A0);
    node = r_u32(0x8011609C);
    if (blocked)
        return;
    sub_80016020(6u);
    if (!node)
        return;
    descriptor = r_u32(node);
    if (r_u32(descriptor + 16u) != 0x8007FEC8u)
        return;
    if (r_u32(0x8011609C) != node)
        return;
    do
        sub_8008294C(1u);
    while (r_u32(0x8011609C) == node);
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
        packet = r_u32(0x80115F48);
        ordering = r_u32(0x80116998);
        sub_800C7B68((sint32)ordering, (sint32)(packet + 44u * index));
    }
    for (index = 0u; index < 8u; ++index)
    {
        packet = r_u32(0x80115F4C);
        ordering = r_u32(0x80116998);
        sub_800C7B68((sint32)ordering, (sint32)(packet + 44u * index));
    }
    packet = r_u32(0x80115F48);
    result = sub_8003A1A8(packet);
    w_u32(0x80115F48, 0u);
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

sint32 sub_8002FA48(uint8 mode)
{
    uint32 state, selector, body;
    FUNCTION_MARKER(0x8002FA48u, "SCUS_942.40");
    if (mode == 1u)
    {
        state = r_u32(0x80115FB8u);
        selector = 0u;
        if (state - 12u < 2u || state == 18u)
        {
            body = r_u32(r_u32(0x80116B9Cu) + 16u);
            if (r_u8(body + 8u) != 8u)
            {
                sub_80082E40();
                selector = 2u;
            }
        }
        if (selector != 2u)
        {
            state = r_u32(0x80115FB8u);
            selector = state - 19u >= 2u;
        }
        sub_8002F5D8((sint32)selector);
    }
    else
        sub_8002F804();
    return r_u32(0x80115E80u) != 0u;
}

uint32 sub_8004FCB4(sint32 identity)
{
    sint32 count, index = 0;
    uint32 record;
    FUNCTION_MARKER(0x8004FCB4u, "SCUS_942.40");
    count = r_s32(0x801166DC);
    if (count <= 0)
        return 0u;
    record = r_u32(0x80116920);
    do
    {
        if (r_s16(record + 30u) >= 0 && r_s16(record + 32u) == identity)
            return record;
        ++index;
        record += 52u;
    } while (index < count);
    return 0u;
}

sint32 sub_800D8F60(uint32 object)
{
    FUNCTION_MARKER(0x800D8F60, "SCUS_942.40");
    uint32 descriptor = r_u32(object + 16);
    if (!r_u32(descriptor + 36))
        sub_800DDC34(1, 0, 0x80013900, 419);
    uint8 flags = r_u8(object + 10);
    w_u8(object + 10, flags | 4);
    uint32 records = r_u32(descriptor + 36);
    return sub_800D8ED0(descriptor, records);
}

uint32 sub_800DB3C4(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800DB3C4, "SCUS_942.40");
    uint32 transposed[12];
    for (uint32 index = 0; index != 4; ++index)
    {
        transposed[index] = r_u32(input);
        transposed[index + 4] = r_u32(input + 4);
        transposed[index + 8] = r_u32(input + 8);
        input += 16;
    }
    return sf_solve_three_rows_native_guest(transposed, output);
}

uint32 sub_800183D4(uint32 context, uint8 mode)
{
    uint32 result;
    FUNCTION_MARKER(0x800183D4u, "SCUS_942.40");
    result = (uint8)sub_800182C0(context, mode);
    if (result == 1u)
        result = (uint8)sub_80018388(context, mode);
    return result;
}

uint32 sub_800CD630(uint32 slot)
{
    FUNCTION_MARKER(0x800CD630, "SCUS_942.40");
    if (r_u32(slot))
        return 0;
    if (!r_u32(slot + 4))
        return 0;
    uint32 node = sub_800DE5E0(0x80116478, slot);
    w_u32(slot, node);
    return 1;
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

static sint32 sf_vector_planar_length_core_native(uint32 first, uint32 second, uint32 output, sint32 *native_output)
{
    uint32 direction[3];
    uint32 left = r_u32(first);
    uint32 right = r_u32(second);
    direction[0] = left - right;
    left = r_u32(first + 4u);
    right = r_u32(second + 4u);
    direction[1] = left - right;
    left = r_u32(first + 8u);
    right = r_u32(second + 8u);
    direction[1] = 0;
    direction[2] = left - right;
    sint32 length;
    sf_vector_length_native(direction, &length);
    if (native_output)
        *native_output = length;
    else
        w_u32(output, length);
    return 0;
}

sint32 sub_800E027C(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800E027C, "SCUS_942.40");
    return sf_vector_planar_length_core_native(first, second, output, NULL);
}

void sf_vector_planar_length_guest_native(uint32 first, uint32 second, sint32 *length)
{
    sf_vector_planar_length_core_native(first, second, 0, length);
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

static sint32 sf_impact_message_values(sint32 object, uint32 point, sint32 parameter, const uint32 *native_position, const uint32 *native_direction)
{
    if (native_position)
        sf_actor_alert_position_native(1, object, native_position, 480);
    else
        sub_80057EF0(1, object, (sint32)point, 480);
    if (native_position || native_direction)
        return (sint32)sf_effect_ray_mixed_native(object, point, (uint32)parameter, 0x00C0FFFF, native_position, native_direction);
    return sub_80050D1C(object, point, parameter, 0x00C0FFFF);
}

sint32 sub_800677E4(sint32 object, uint32 point, sint32 parameter)
{
    FUNCTION_MARKER(0x800677E4u, "SCUS_942.40");
    return sf_impact_message_values(object, point, parameter, NULL, NULL);
}

sint32 sf_impact_message_native(sint32 source, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction)
{
    return sf_impact_message_values(source, position, (sint32)direction, native_position, native_direction);
}

static sint32 sf_model_box_axes_output(uint32 object, uint32 output, uint32 (*native_output)[3])
{
    uint32 transform, bounds[8], matrix[8];
    sint16 rotation[9];
    uint32 axis, component;
    transform = r_u32(object + 12);
    sf_object_bounds_native(object, bounds);
    sf_camera_matrix_native(transform, matrix);
    /* native private inputs adapt the reviewed DE958 boundary */
    memcpy(rotation, matrix, sizeof(rotation));
    for (axis = 0; axis < 3; ++axis)
    {
        for (component = 0; component < 3; ++component)
        {
            sint32 extent = bounds[axis + 4] - bounds[axis];
            sint32 value = sub_800C6D4C(rotation[axis + 3 * component], extent);
            if (native_output)
                native_output[axis + 1][component] = (uint32)value;
            else
                w_u32(output + 16 * (axis + 1) + 4 * component, value);
        }
    }
    if (native_output)
        sf_transform_position_matrix_native(bounds, matrix, native_output[0]);
    else
        sf_transform_position_matrix_native_guest(bounds, matrix, output);
    return 0;
}

sint32 sub_800DEAE8(sint32 object, sint32 unused, uint32 output)
{
    FUNCTION_MARKER(0x800DEAE8, "SCUS_942.40");
    return sf_model_box_axes_output((uint32)object, output, NULL);
}

void sf_model_box_axes_native(uint32 model, uint32 axes[4][3])
{
    sf_model_box_axes_output(model, 0, axes);
}

uint32 sf_scalar_reduction_shift(sint32 value)
{
    if (value < 0)
        value = 0 - (uint32)value;
    if (value <= 0x4000)
        return 0;
    if (value <= 0x40000)
        return 4;
    if (value <= 0x400000)
        return 8;
    if (value <= 0x4000000)
        return 12;
    return 17;
}

sint32 sub_800DA5C0(sint32 value, uint32 output)
{
    FUNCTION_MARKER(0x800DA5C0, "SCUS_942.40");
    w_u32(output, sf_scalar_reduction_shift(value));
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
    if (r_s16(0x80116AE6u) == 3)
        return 3;
    head = r_u32(0x8011CDD8u);
    w_u16(0x80116AE6u, 3u);
    if (head)
        return (sint32)sub_800CD68C(0x8011CDD8u);
    return 3;
}

uint32 sub_800CD68C(uint32 slot)
{
    FUNCTION_MARKER(0x800CD68C, "SCUS_942.40");
    uint32 node = r_u32(slot);
    if (!node)
        return 0;
    sub_800DE6E0(0x80116478, node);
    w_u32(slot, 0);
    return 1;
}

uint32 sub_8002E344(uint32 object)
{
    uint32 flags, result;
    FUNCTION_MARKER(0x8002E344u, "SCUS_942.40");
    flags = r_u8(object);
    result = flags & 0xFDu;
    if (flags & 2u)
    {
        sint16 identity = r_s16(object + 2u);
        w_u8(object, result);
        sub_80050078(identity);
        return sub_8002AFB4((sint32)object);
    }
    return result;
}

static sint32 sf_actor_point_direction_values(uint32 context, uint32 point, uint32 output, const sint32 *native_point)
{
    uint32 reference, point_x, reference_x, point_z, reference_z;
    uint32 direction[3];
    reference = r_u32(context + 12u);
    point_x = native_point ? native_point[0] : r_u32(point);
    reference_x = r_u32(reference);
    direction[1] = 0u;
    direction[0] = point_x - reference_x;
    point_z = native_point ? native_point[2] : r_u32(point + 8u);
    reference_z = r_u32(reference + 8u);
    direction[2] = point_z - reference_z;
    return sf_vector_normalize_guest_native(direction, output);
}

sint32 sub_8005B438(uint32 unused, uint32 context, uint32 point, uint32 output)
{
    FUNCTION_MARKER(0x8005B438u, "SCUS_942.40");
    return sf_actor_point_direction_values(context, point, output, NULL);
}

sint32 sf_actor_point_direction_native(uint32 context, const sint32 point[3], uint32 output)
{
    return sf_actor_point_direction_values(context, 0, output, point);
}

static sint32 sf_camera_event_remove_values(uint32 kind, uint32 coordinates, uint32 payload, const uint32 *native_coordinates)
{
    uint32 node;
    node = (native_coordinates ? sf_camera_event_find_values(kind, coordinates, payload, native_coordinates) : sub_800208F4(kind, coordinates, payload));
    if (!node)
        return 0;
    sub_800DE6E0(0x80119398u, node);
    w_u32(r_u32(node), 0xFFFFFFFFu);
    return 1;
}

sint32 sub_80020B70(uint32 first, uint32 second, uint32 third)
{
    FUNCTION_MARKER(0x80020B70u, "SCUS_942.40");
    return sf_camera_event_remove_values(first, second, third, NULL);
}

uint32 sub_800DE824(uint32 object, uint32 output)
{
    uint32 result, maximum_y, minimum_y;
    FUNCTION_MARKER(0x800DE824, "SCUS_942.40");
    result = sub_800D8E60(object, output);
    if (!result)
    {
        maximum_y = r_u32(output + 20);
        minimum_y = r_u32(output + 4);
        w_u32(output + 4, 0 - maximum_y);
        w_u32(output + 20, 0 - minimum_y);
    }
    return result;
}

uint32 sf_camera_profile_value_native(void)
{
    uint32 mode, table, index, objects, result;
    mode = r_u32(0x801191ECu);
    table = r_u32(0x80119208u);
    index = r_u32(table + 60u * mode);
    objects = r_u32(0x80119204u);
    result = r_u32(objects + 168u * index + 64u);
    return result;
}

uint32 sub_8002062C(uint32 output)
{
    uint32 result;
    FUNCTION_MARKER(0x8002062Cu, "SCUS_942.40");
    result = sf_camera_profile_value_native();
    w_u32(output, result);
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
    xport_gte_write_data(30u, magnitude);
    xport_gte_read_data(31u);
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

sint32 sf_model_parent_translation_native(uint32 object, const uint32 position[3])
{
    uint32 parent = r_u32(object + 32u);
    uint32 reference = parent ? r_u32(parent + 32u) : 0u;
    return sf_model_set_position_native(object, reference, position);
}

sint32 sub_80065978(uint32 object)
{
    sint32 index;
    FUNCTION_MARKER(0x80065978u, "SCUS_942.40");
    index = r_s8(r_u32(object + 28u) + 77u);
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
    flags = r_u32(0x80116654);
    while (index >= 0)
    {
        if ((flags >> (uint32)index) & 1u)
            return index;
        --index;
    }
    return index;
}

uint32 sub_800329A4(uint32 object)
{
    sint32 result;
    FUNCTION_MARKER(0x800329A4u, "SCUS_942.40");
    result = sub_80032340(object);
    if (result == -1)
        result = r_s16(r_u32(object + 20u));
    return (uint32)result;
}

uint32 sub_8002FC18(void)
{
    uint32 mode;
    FUNCTION_MARKER(0x8002FC18u, "SCUS_942.40");
    mode = r_u32(0x80115E80u);
    if (mode == 2u)
        return 0x8013C730u;
    if (mode >= 2u && mode < 5u)
        return r_u32(0x80115D84u);
    return 0u;
}

sint32 sub_800CD1EC(uint32 object)
{
    FUNCTION_MARKER(0x800CD1EC, "SCUS_942.40");
    uint32 offset = 0;
    for (uint32 index = 0; index < 60; ++index)
    {
        if (r_u32(0x8012E154 + offset) == object)
            w_u32(0x8012E150 + offset, 0);
        offset += 56;
    }
    return 0;
}

uint32 sub_800C7C6C(uint32 packet, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2)
{
    FUNCTION_MARKER(0x800C7C6C, "SCUS_942.40");
    w_u32(packet + 8, 0x07000000);
    w_u32(packet + 4, 0);
    w_u32(packet + 12, colour | 0x24000000);
    w_u32(packet + 16, xy0);
    w_u32(packet + 20, uv0);
    w_u32(packet + 24, xy1);
    w_u32(packet + 28, uv1);
    w_u32(packet + 32, xy2);
    w_u32(packet + 36, uv2);
    return 0x24000000;
}

uint32 sub_80019550(uint32 object, uint32 output)
{
    FUNCTION_MARKER(0x80019550, "SCUS_942.40");
    uint32 value = r_u32(output + 8);
    uint32 displacement = r_u32(object + 60);
    w_u32(output + 8, value + displacement);
    return (uint8)sub_80018FB8(object, (sint32)output);
}

uint32 sub_80017EA4(void)
{
    uint32 flag, text;
    FUNCTION_MARKER(0x80017EA4u, "SCUS_942.40");
    flag = r_u8(0x80116A91u);
    if (flag == 0u)
        return 0u;
    text = r_u32(0x801162E8u);
    w_u8(0x80116A91u, 0u);
    return sub_8008BCAC(text);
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

uint32 sub_8008A3BC(uint32 actor, uint32 state)
{
    FUNCTION_MARKER(0x8008A3BC, "SCUS_942.40");
    return sub_80089684(actor, state, state + 216);
}

uint32 sub_8008A3FC(uint32 actor, uint32 state)
{
    FUNCTION_MARKER(0x8008A3FC, "SCUS_942.40");
    return sub_80089684(actor, state, state + 432);
}

void sub_8004D114(uint32 unused, sint32 value)
{
    FUNCTION_MARKER(0x8004D114u, "SCUS_942.40");
    w_u8(0x80116744u, value < 0 ? 0u : (uint8)value);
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
        next = r_u32(0x80116058u);
        w_u32(0x80116058u, node);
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

static uint32 sf_model_bounds_output(uint32 object, uint32 output, uint32 *native_output)
{
    uint32 source = r_u32(object + 16);
    uint32 first, second, third, fourth;
    first = r_u32(source);
    second = r_u32(source + 4);
    third = r_u32(source + 8);
    fourth = r_u32(source + 12);
    if (native_output)
    {
        native_output[0] = first;
        native_output[1] = second;
        native_output[2] = third;
        native_output[3] = fourth;
    }
    else
    {
        w_u32(output, first);
        w_u32(output + 4, second);
        w_u32(output + 8, third);
        w_u32(output + 12, fourth);
    }
    first = r_u32(source + 16);
    second = r_u32(source + 20);
    third = r_u32(source + 24);
    fourth = r_u32(source + 28);
    if (native_output)
    {
        native_output[4] = first;
        native_output[5] = second;
        native_output[6] = third;
        native_output[7] = fourth;
    }
    else
    {
        w_u32(output + 16, first);
        w_u32(output + 20, second);
        w_u32(output + 24, third);
        w_u32(output + 28, fourth);
    }
    return 0;
}

uint32 sub_800D8E60(uint32 object, uint32 output)
{
    FUNCTION_MARKER(0x800D8E60, "SCUS_942.40");
    return sf_model_bounds_output(object, output, NULL);
}

sint32 sf_model_bounds_native(uint32 model, uint32 bounds[8])
{
    return (sint32)sf_model_bounds_output(model, 0, bounds);
}

void sf_object_bounds_native(uint32 object, uint32 bounds[8])
{
    uint32 first, second;
    sf_model_bounds_native(object, bounds);
    first = bounds[5];
    second = bounds[1];
    bounds[1] = 0 - first;
    bounds[5] = 0 - second;
}

static void sf_transform_position_matrix_output(const uint32 position[3], const uint32 matrix[8], uint32 output, uint32 *native_output)
{
    MATRIX rotation;
    VECTOR input, result;
    uint32 x, y, z;
    memcpy(&rotation, matrix, sizeof(rotation));
    input.vx = position[0];
    input.vy = position[1];
    input.vz = position[2];
    ApplyMatrixLV(&rotation, &input, &result);
    if (native_output)
    {
        native_output[0] = (uint32)result.vx;
        native_output[1] = (uint32)result.vy;
        native_output[2] = (uint32)result.vz;
    }
    else
    {
        w_u32(output, result.vx);
        w_u32(output + 4, result.vy);
        w_u32(output + 8, result.vz);
    }
    x = native_output ? native_output[0] : r_u32(output);
    x += matrix[5];
    if (native_output)
        native_output[0] = x;
    else
        w_u32(output, x);
    y = native_output ? native_output[1] : r_u32(output + 4);
    y += matrix[6];
    z = native_output ? native_output[2] : r_u32(output + 8);
    if (native_output)
        native_output[1] = y;
    else
        w_u32(output + 4, y);
    z += matrix[7];
    if (native_output)
        native_output[2] = z;
    else
        w_u32(output + 8, z);
}

void sf_transform_position_matrix_native_guest(const uint32 position[3], const uint32 matrix[8], uint32 output)
{
    sf_transform_position_matrix_output(position, matrix, output, NULL);
}

void sf_transform_position_matrix_native(const uint32 position[3], const uint32 matrix[8], uint32 output[3])
{
    sf_transform_position_matrix_output(position, matrix, 0, output);
}
