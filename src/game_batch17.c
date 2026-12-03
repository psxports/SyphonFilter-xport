#include <string.h>
#include "game_draft.h"
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

static sint32 sf_reticle_trail_values(uint32 position, sint32 changed, const uint32 *native_position)
{
    uint32 cursor, index, x, y, kind_word, camera, count, factor, twice_reach;
    sint32 depth, product, span, half_span, reach, third, result;
    cursor = 0x8011C480u;
    for (index = 0u; index < 16u; ++index)
    {
        x = r_u32(cursor - 176u);
        kind_word = r_u32(cursor - 188u) + 4u;
        y = r_u32(cursor - 172u);
        w_u32(cursor + 16u, x);
        w_u32(cursor + 20u, y);
        w_u32(cursor + 4u, kind_word);
        cursor -= 24u;
    }
    cursor = 0x8011C318u;
    if (changed != 0)
    {
        for (index = 0u; index < 9u; ++index)
        {
            x = r_u32(cursor - 176u);
            kind_word = r_u32(cursor - 188u) + 4u;
            y = r_u32(cursor - 172u);
            w_u32(cursor + 16u, x);
            w_u32(cursor + 20u, y);
            w_u32(cursor + 4u, kind_word);
            cursor -= 24u;
        }
    }
    else
    {
        for (index = 0u; index < 9u; ++index)
        {
            w_u32(cursor + 20u, 0x04000400u);
            w_u32(cursor + 16u, 0x04000400u);
            cursor -= 24u;
        }
    }
    depth = (native_position ? (sint32)native_position[2] : r_s32(position + 8u));
    if (depth <= 0)
    {
        for (index = 0u; index < 12u; ++index)
        {
            cursor = 0x8011C138u + 24u * index;
            w_u32(cursor + 20u, 0x04000400u);
            w_u32(cursor + 16u, 0x04000400u);
        }
        return 0;
    }
    camera = r_u32(r_u32(0x80115D84u));
    factor = 60u * r_u16(camera + 4u) / (uint32)depth;
    if (factor < 4u)
        factor = 4u;
    count = r_u32(0x80116674u);
    product = (sint32)(factor * count);
    span = product / 4;
    half_span = span / 2;
    product = (sint32)((uint32)span * count);
    reach = product / 4;
    twice_reach = (uint32)reach << 1;
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C148u, ((x - twice_reach) & 0xFFFFu) | (y << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C14Cu, ((x - (uint32)reach) & 0xFFFFu) | (y << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C160u, ((x + (uint32)reach) & 0xFFFFu) | (y << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C164u, ((x + twice_reach) & 0xFFFFu) | (y << 16));
    third = reach / 3;
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C178u, x | ((y - (uint32)span) << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C17Cu, x | ((y - (uint32)half_span) << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C190u, x | ((y + (uint32)half_span) << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C194u, x | ((y + (uint32)span) << 16));
    {
        const uint32 destinations[16] = {0x70u, 0x74u, 0x88u, 0x8Cu, 0xA0u, 0xA4u, 0xB8u, 0xBCu, 0xD0u, 0xD4u, 0xE8u, 0xECu, 0x100u, 0x104u, 0x118u, 0x11Cu};
        uint32 remainder = (uint32)reach - (uint32)third;
        const uint32 x_offsets[16] = {0u - (uint32)third, (uint32)third, 0u - (uint32)third, (uint32)third, 0u - (uint32)reach, 0u - (uint32)reach, (uint32)reach, (uint32)reach, 0u - (uint32)reach, 0u - remainder, 0u - (uint32)reach, 0u - remainder, (uint32)reach, remainder, (uint32)reach, remainder};
        const uint32 y_offsets[16] = {0u - (uint32)half_span, 0u - (uint32)half_span, (uint32)half_span, (uint32)half_span, 0u - (uint32)half_span, (uint32)half_span, 0u - (uint32)half_span, (uint32)half_span, 0u - (uint32)half_span, 0u - (uint32)half_span, (uint32)half_span, (uint32)half_span, 0u - (uint32)half_span, 0u - (uint32)half_span, (uint32)half_span, (uint32)half_span};
        for (index = 0u; index < 16u; ++index)
        {
            if (index == 0u)
            {
                y = (native_position ? native_position[1] : r_u32(position + 4u));
                x = (native_position ? native_position[0] : r_u32(position));
            }
            else
            {
                x = (native_position ? native_position[0] : r_u32(position));
                y = (native_position ? native_position[1] : r_u32(position + 4u));
            }
            w_u32(0x8011C138u + destinations[index], ((x + x_offsets[index]) & 0xFFFFu) | ((y + y_offsets[index]) << 16));
        }
    }
    result = ((native_position ? (sint32)native_position[2] : r_s32(position + 8u)) >> 3) - 10;
    if (result <= 0)
        result = 1;
    for (index = 0u; index < 12u; ++index)
        w_u32(0x8011C244u - 24u * index, (uint32)result);
    return result;
}

sint32 sub_8003E984(uint32 position, sint32 changed)
{
    FUNCTION_MARKER(0x8003E984u, "SCUS_942.40");
    return sf_reticle_trail_values(position, changed, NULL);
}

sint32 sf_reticle_trail_native(const sint32 position[3], sint32 changed)
{
    return sf_reticle_trail_values(0, changed, (const uint32 *)position);
}

void sub_80088FB4(uint32 object)
{
    sint32 count = r_s32(object + 3456);
    uint32 base = object + 640;
    uint32 left, right, index, other, record;
    FUNCTION_MARKER(0x80088FB4, "SCUS_942.40");
    if (count <= 0)
        return;
    record = base;
    for (index = 0; (sint32)index < count; ++index, record += 88)
    {
        w_u32(record + 80, record);
        w_u32(record + 84, 0);
    }
    left = base;
    for (index = 0; (sint32)index < count; ++index, left += 88)
    {
        right = base + 88 * (index + 1);
        for (other = index + 1; (sint32)other < count; ++other, right += 88)
        {
            uint32 left_value, right_value, pair, axis, close;
            uint32 segment, first_distance, second_distance, dot;
            uint32 head, next, cursor;
            left_value = r_u32(left + 80);
            right_value = r_u32(right + 80);
            if (left_value == right_value)
                continue;
            left_value = r_u32(left + 76);
            right_value = r_u32(right + 76);
            if (left_value != right_value)
                continue;
            close = 0;
            for (pair = 0; pair < 4; ++pair)
            {
                uint32 first = left + (pair >> 1) * 16;
                uint32 second = right + (pair & 1) * 16;
                for (axis = 0; axis < 12; axis += 4)
                {
                    left_value = r_u32(first + axis);
                    right_value = r_u32(second + axis);
                    if (left_value - right_value + 8 >= 17)
                        break;
                }
                if (axis == 12)
                {
                    close = 1;
                    break;
                }
            }
            if (!close)
            {
                segment = sub_80088EFC(right, right + 16);
                first_distance = sub_80088EFC(left, right);
                second_distance = sub_80088EFC(left, right + 16);
                if ((sint32)(segment + 40) < (sint32)(first_distance + second_distance))
                {
                    first_distance = sub_80088EFC(left + 16, right);
                    second_distance = sub_80088EFC(left + 16, right + 16);
                    if ((sint32)(segment + 40) < (sint32)(first_distance + second_distance))
                        continue;
                }
                sf_spatial_distance_guest_native(right, right + 16, &segment);
                sf_spatial_distance_guest_native(left, right, &first_distance);
                sf_spatial_distance_guest_native(left, right + 16, &second_distance);
                if ((sint32)(segment + 8) < (sint32)(first_distance + second_distance))
                {
                    sf_spatial_distance_guest_native(left + 16, right, &first_distance);
                    sf_spatial_distance_guest_native(left + 16, right + 16, &second_distance);
                    if ((sint32)(segment + 8) < (sint32)(first_distance + second_distance))
                        continue;
                }
            }
            left_value = r_u32(left + 48);
            right_value = r_u32(right + 48);
            dot = sub_800C6D4C(left_value, right_value);
            left_value = r_u32(left + 52);
            right_value = r_u32(right + 52);
            first_distance = sub_800C6D4C(left_value, right_value);
            left_value = r_u32(left + 56);
            right_value = r_u32(right + 56);
            second_distance = sub_800C6D4C(left_value, right_value);
            dot += first_distance;
            dot += second_distance;
            if ((sint32)dot < 3974)
                continue;
            head = r_u32(left + 80);
            next = r_u32(head + 84);
            while (next)
            {
                head = r_u32(head + 84);
                next = r_u32(head + 84);
            }
            right_value = r_u32(right + 80);
            w_u32(head + 84, right_value);
            cursor = r_u32(right + 80);
            while (cursor)
            {
                left_value = r_u32(left + 80);
                w_u32(cursor + 80, left_value);
                cursor = r_u32(cursor + 84);
            }
        }
    }
}

static sint32 sf_3a3c8_half(uint32 value)
{
    if ((sint32)value < 0)
        return (sint32)(0u - (uint32)((sint32)(0u - value) >> 1));
    return (sint32)value >> 1;
}

static void sf_3a3c8_copy(uint32 destination, const uint32 *source)
{
    uint32 first = source[0], second = source[1], third = source[2], fourth = source[3];
    w_u32(destination, first);
    w_u32(destination + 4u, second);
    w_u32(destination + 8u, third);
    w_u32(destination + 12u, fourth);
}

static sint32 sf_segment_query_core(uint32 request, const uint32 *origin_input, const uint32 *endpoint_input, const SF_ACTOR_COLLISION_QUERY *native_request, const SF_TARGET_RAY *target_request, uint32 *native_point, uint32 origin_address)
{
    uint32 start, end, index, destination, value, field;
    uint32 origin[4], displacement[3], midpoint[3], result[4];
    uint32 endpoint_value, origin_value;
    sint32 length, half_length;

    union
    {
        uint32 words[73];
        uint16 halves[146];
        uint8 bytes[292];
    } query = {0}; /* sf-segment-query-private-initialization repair */

    start = (native_request || target_request ? origin_address : r_u32(request));
    for (index = 0u; index < 4u; ++index)
        origin[index] = origin_input ? origin_input[index] : r_u32(start + 4u * index);
    for (index = 0u; index < 3u; ++index)
    {
        end = (native_request || target_request ? 0 : r_u32(request + 4u));
        start = (native_request || target_request ? origin_address : r_u32(request));
        endpoint_value = endpoint_input ? endpoint_input[index] : r_u32(end + 4u * index);
        origin_value = origin_input ? origin_input[index] : r_u32(start + 4u * index);
        displacement[index] = endpoint_value - origin_value;
    }
    sf_vector_length_native(displacement, &length);
    half_length = sf_3a3c8_half((uint32)length);
    for (index = 0u; index < 3u; ++index)
        midpoint[index] = origin[index] + (uint32)sf_3a3c8_half(displacement[index]);
    query.words[1] = 0u;
    query.halves[0] = r_u16(0x80116946u);
    query.bytes[8] = !native_point && (native_request ? native_request->point : target_request ? target_request->point : r_u32(request + 32u)) == 0u;
    for (index = 0u; index < 4u; ++index)
        query.words[43u + index] = origin[index];
    for (index = 0u; index < 3u; ++index)
        query.words[47u + index] = displacement[index];
    for (index = 0u; index < 3u; ++index)
        query.words[51u + index] = midpoint[index];
    query.words[40] = (native_request ? native_request->actor : target_request ? target_request->actor : r_u32(request + 8u));
    field = (native_request ? native_request->excluded : target_request ? target_request->excluded : r_u32(request + 12u));
    query.words[55] = (uint32)half_length + 3840u;
    query.words[56] = (uint32)length;
    query.words[57] = (uint32)half_length;
    query.bytes[168] = 1u;
    query.words[58] = 0x7FFFFFFFu;
    query.bytes[236] = 0u;
    query.words[41] = field;
    end = (native_request || target_request ? 0 : r_u32(request + 4u));
    for (index = 0u; index < 4u; ++index)
        query.words[60u + index] = endpoint_input ? endpoint_input[index] : r_u32(end + 4u * index);
    field = (native_request ? native_request->excluded : target_request ? target_request->excluded : r_u32(request + 12u));
    query.words[68] = field;
    query.words[69] = field ? 2u : 0u;
    query.words[71] = 0u;
    query.bytes[280] = 0u;
    query.words[72] = 0u;
    sf_collision_segment_query_native(query.bytes, 0, (native_request ? native_request->actor : target_request ? target_request->actor : r_u32(request + 8u)) == 0x29Au);
    if (native_request)
    {
        if (native_request->status)
            *native_request->status = query.bytes[236] != 1u;
    }
    else
    {
        destination = target_request ? target_request->status : r_u32(request + 28u);
        if (destination)
            w_u8(destination, query.bytes[236] != 1u);
    }
    destination = (native_request ? native_request->point : target_request ? target_request->point : r_u32(request + 32u));
    if (native_point || destination)
    {
        if (native_point)
        {
            uint32 first = query.words[60], second = query.words[61];
            uint32 third = query.words[62], fourth = query.words[63];
            native_point[0] = first;
            native_point[1] = second;
            native_point[2] = third;
            native_point[3] = fourth;
        }
        else
            sf_3a3c8_copy(destination, query.words + 60u);
        destination = (native_request ? native_request->normal : target_request ? target_request->normal : r_u32(request + 36u));
        if (destination && query.bytes[236] == 1u)
            sf_3a3c8_copy(destination, query.words + 64u);
        destination = (native_request ? native_request->metadata : target_request ? target_request->metadata : r_u32(request + 40u));
        if (destination)
        {
            sf_3a3c8_copy(destination, query.words + 68u);
            w_u32(destination + 16u, query.words[72]);
        }
    }
    if (native_request ? native_request->collection_status && native_request->collection : target_request ? target_request->collection_status && target_request->collection : r_u32(request + 44u) && r_u32(request + 48u))
    {
        query.bytes[236] = 0u;
        query.words[68] = 0u;
        query.words[69] = 0u;
        query.words[71] = 0u;
        query.bytes[280] = 0u;
        query.words[72] = 0u;
        sf_collision_segment_collect_native(query.bytes);
        value = r_u32(0x80116B84u);
        if (native_request)
            *native_request->collection_status = value != 0u;
        else
        {
            destination = target_request ? target_request->collection_status : r_u32(request + 44u);
            w_u8(destination, value != 0u);
        }
        w_u8(0x80130CC4u, 2u);
        value = r_u32(0x8013C5B8u);
        w_u32(0x80130CC0u, value);
        if (!native_request)
            destination = target_request ? target_request->collection : r_u32(request + 48u);
        for (index = 0u; index < 4u; ++index)
            result[index] = r_u32(0x80130CC0u + 4u * index);
        if (native_request)
        {
            for (index = 0u; index < 4u; ++index)
                native_request->collection[index] = result[index];
        }
        else
            sf_3a3c8_copy(destination, result);
        value = r_u32(0x80130CD0u);
        if (native_request)
            native_request->collection[4] = value;
        else
            w_u32(destination + 16u, value);
    }
    return 0;
}

sint32 sub_8003A3C8(sint32 request)
{
    FUNCTION_MARKER(0x8003A3C8u, "SCUS_942.40");
    return sf_segment_query_core((uint32)request, NULL, NULL, NULL, NULL, NULL, 0);
}

sint32 sf_segment_vectors_query_native(uint32 request, const uint32 origin[4], const uint32 endpoint[4])
{
    return sf_segment_query_core(request, origin, endpoint, NULL, NULL, NULL, 0);
}

uint32 sf_actor_collision_segment_native(const SF_ACTOR_COLLISION_QUERY *query)
{
    return (uint32)sf_segment_query_core(0, (const uint32 *)query->origin, (const uint32 *)query->vector, query, NULL, NULL, 0);
}

void sf_radial_segment_query_native(const uint32 origin[4], const uint32 endpoint[4])
{
    uint8 status;
    SF_ACTOR_COLLISION_QUERY query = {0};
    query.origin = (const sint32 *)origin;
    query.vector = (const sint32 *)endpoint;
    query.status = &status;
    sf_actor_collision_segment_native(&query);
}

uint8 sf_target_segment_endpoint_native(const SF_TARGET_RAY *request, const uint32 endpoint[4])
{
    return (uint8)sf_segment_query_core(0, request->origin, endpoint, NULL, request, NULL, 0);
}

uint32 sf_segment_hit_native(uint32 origin, const uint32 endpoint[4], uint32 actor, uint32 excluded, uint8 *status, uint32 point[4], uint32 normal)
{
    SF_ACTOR_COLLISION_QUERY query = {0};
    query.actor = actor;
    query.excluded = excluded;
    query.status = status;
    query.normal = normal;
    return (uint32)sf_segment_query_core(0, NULL, endpoint, &query, NULL, point, origin);
}

static sint32 sf_collision_sector_values(uint32 a1, sint8 a2, uint8 a3, uint32 *native_query)
{
    sint32 normal[3];
    uint32 excluded_first = (native_query ? native_query[40] : r_u32(a1 + 160u));
    uint32 excluded_second = (native_query ? native_query[41] : r_u32(a1 + 164u));
    uint32 segment = a1 + 172u;
    uint32 values[3];
    uint32 sums[3];
    uint32 old;
    sint32 change;
    sint32 magnitude;
    sint32 depth;
    uint8 load_option = 0u;
    sint16 start_x;
    sint16 start_z;
    sint16 end_x;
    sint16 end_z;
    sint16 initial_sector;
    sint32 sector;
    sint32 sector_index;
    uint32 neighbour_base;
    uint32 neighbours;
    uint32 record;
    uint32 bounds;
    uint32 pool;
    sint32 hit;
    w_u32(0x80116A38u, 0u);
    w_u8(0x80116B88u, 0u);
    if (native_query)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
            normal[axis] = (sint32)native_query[47u + axis];
        sf_vector_normalize_native(normal);
    }
    else
        sf_vector_normalize_guest_output_native(a1 + 188u, normal);
    depth = 100;
    if (excluded_first && excluded_first != 666u && !a2)
    {
        old = (native_query ? native_query[43] : r_u32(segment));
        change = (sint32)((uint32)(normal[0] >> 6) + (uint32)(normal[0] >> 8));
        if (native_query)
            native_query[43] = old - (uint32)change;
        else
            w_u32(segment, old - (uint32)change);
        old = (native_query ? native_query[44] : r_u32(segment + 4u));
        change = (sint32)((uint32)(normal[1] >> 6) + (uint32)(normal[1] >> 8));
        if (native_query)
            native_query[44] = old - (uint32)change;
        else
            w_u32(segment + 4u, old - (uint32)change);
        w_u8(0x80116B88u, 1u);
        old = (native_query ? native_query[45] : r_u32(segment + 8u));
        change = (sint32)((uint32)(normal[2] >> 6) + (uint32)(normal[2] >> 8));
        if (native_query)
            native_query[45] = old - (uint32)change;
        else
            w_u32(segment + 8u, old - (uint32)change);
        depth = 500;
    }
    sub_800E95B4(depth);
    if (native_query)
    {
        sf_model_set_position_native(0x80130C98u, 0, native_query + 43);
        sf_model_direction_native(0x80130C98u, 0, native_query + 47, 0);
    }
    else
    {
        sub_800DC8AC(0x80130C98u, 0, (sint32)segment);
        sub_800DD0DC((sint32)0x80130C98u, 0u, segment + 16u, 0);
    }
    sub_800CD35C(0x80130C98u);
    old = (native_query ? native_query[43] : r_u32(segment));
    sums[0] = (native_query ? native_query[47] : r_u32(segment + 16u));
    w_u32(0x80116A34u, 0x8012DB60u);
    sums[0] += old;
    w_u32(0x8012C160u, sums[0]);
    old = (native_query ? native_query[44] : r_u32(segment + 4u));
    sums[1] = (native_query ? native_query[48] : r_u32(segment + 20u));
    sums[1] += old;
    w_u32(0x8012C164u, sums[1]);
    old = (native_query ? native_query[45] : r_u32(segment + 8u));
    sums[2] = (native_query ? native_query[49] : r_u32(segment + 24u));
    sums[2] += old;
    w_u32(0x8012C168u, sums[2]);
    depth = sub_800C6F08((uint16)sums[0], (sint16)sums[1], (sint16)sums[2]);
    w_u16(0x80116A04u, (uint16)depth);
    w_u32(0x801169ACu, 0u);
    w_u16(0x80116B38u, 0u);
    values[0] = (native_query ? native_query[43] : r_u32(segment));
    values[1] = (native_query ? native_query[44] : r_u32(segment + 4u));
    values[2] = (native_query ? native_query[45] : r_u32(segment + 8u));
    w_u32(0x8012C7B8u, values[0]);
    w_u32(0x8012C7BCu, values[1]);
    w_u32(0x8012C7C0u, values[2]);
    values[0] = (native_query ? native_query[46] : r_u32(segment + 12u));
    values[1] = (native_query ? native_query[47] : r_u32(segment + 16u));
    values[2] = (native_query ? native_query[48] : r_u32(segment + 20u));
    w_u32(0x8012C7C4u, values[0]);
    w_u32(0x8012C7C8u, values[1]);
    w_u32(0x8012C7CCu, values[2]);
    values[0] = (native_query ? native_query[49] : r_u32(segment + 24u));
    values[1] = (native_query ? native_query[50] : r_u32(segment + 28u));
    w_u32(0x8012C7D0u, values[0]);
    w_u32(0x8012C7D4u, values[1]);
    w_u32(0x801168F0u, 0u);
    magnitude = normal[1] < 0 ? (sint32)(0u - (uint32)normal[1]) : normal[1];
    if (magnitude >= 2601 || (!excluded_second && r_s16(0x80116A04u) < 192))
        load_option = 1u;
    sums[0] = r_u32(0x8012C160u);
    sums[2] = r_u32(0x8012C168u);
    values[0] = (native_query ? native_query[43] : r_u32(segment));
    depth = r_s16(0x80116A04u);
    values[2] = (native_query ? native_query[45] : r_u32(segment + 8u));
    if (!depth)
        return 0;
    start_x = (sint16)values[0];
    start_z = (sint16)values[2];
    end_x = (sint16)sums[0];
    if (native_query)
        memcpy(&initial_sector, native_query, sizeof(initial_sector));
    else
        initial_sector = r_s16(a1);
    neighbour_base = r_u32(0x80116A60u);
    end_z = (sint16)sums[2];
    w_u32(0x80128040u, 0u);
    w_u8(0x80128044u, 1u);
    w_u8(0x80128045u, 1u);
    w_u8(0x80128046u, 0u);
    w_u8(0x80128047u, 0u);
    w_u32(0x8012804Cu, 0u);
    w_u8(0x80128048u, 0u);
    w_u32(0x80128050u, 0u);
    neighbours = neighbour_base + 15u * (uint32)(sint32)initial_sector + 143u;
    sector_index = -1;
    for (;;)
    {
        if (sector_index < 0 && native_query)
        {
            sint16 fresh_sector;
            memcpy(&fresh_sector, native_query, sizeof(fresh_sector));
            sector = fresh_sector;
        }
        else
            sector = sector_index < 0 ? r_s16(a1) : r_u8(neighbours);
        if (r_s32(0x801169B0u) < sector)
            break;
        record = r_u32(r_u32(0x80116994u) + 60u * (uint32)sector);
        if (r_u32(record))
        {
            bounds = r_u32(record + 16u);
            hit = r_s32(bounds) < start_x && start_x < r_s32(bounds + 16u) && r_s32(bounds + 8u) < start_z && start_z < r_s32(bounds + 24u);
            if (!hit)
                hit = r_s32(bounds) < end_x && end_x < r_s32(bounds + 16u) && r_s32(bounds + 8u) < end_z && end_z < r_s32(bounds + 24u);
            if (!hit)
            {
                pool = 0x8012C170u + 80u * r_u32(0x801169ACu);
                w_u32(pool + 72u, record);
                bounds = r_u32(record + 16u);
                depth = r_s16(0x80116A04u);
                hit = (native_query ? sf_box_projection_segment_native(bounds + 48u, depth, pool, native_query + 43) : sub_80077278(bounds + 48u, depth, pool, segment)) != 0;
            }
            if (hit)
            {
                bounds = r_u32(record + 16u);
                sub_800D6C14((sint32)r_u32(bounds + 32u), load_option, a3);
            }
        }
        ++neighbours;
        sector_index = (sint32)((uint32)sector_index + 1u);
    }
    return native_query ? sf_collision_finish_native(native_query, (uint8)a2) : sub_800769CC((sint32)a1, (uint8)a2, 0u);
}

sint32 sub_80076C58(uint32 a1, sint8 a2, uint8 a3)
{
    FUNCTION_MARKER(0x80076C58u, "SCUS_942.40");
    return sf_collision_sector_values(a1, a2, a3, NULL);
}

sint32 sf_collision_segment_query_native(uint8 query[292], sint8 mode, uint8 player)
{
    return sf_collision_sector_values(0, mode, player, (uint32 *)query);
}

static uint32 sf_render_overlay_shift12(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - (uint32)((sint32)(0u - value) >> 12);
    return (uint32)((sint32)value >> 12);
}

uint32 sub_800C9140(sint32 x, sint32 y, sint32 shape, sint32 depth, uint32 ordering, uint8 unscaled)
{
    uint32 matrix[8], source, first, second, third, descriptor;
    uint32 translation_x, translation_y, translation_z, packets, packet, head, result;
    uint32 depth_offset = 4 * (uint32)depth;
    sint32 index;
    uint8 green_only, red, green, blue, brightest;
    uint16 page, screen;
    DR_MODE draw_page, draw_mode;
    uint32 tile[4];
    FUNCTION_MARKER(0x800C9140, "SCUS_942.40");
    for (index = 0; index < 8; ++index)
        matrix[index] = r_u32(0x8010E1EC + 4 * index);
    green_only = r_u8(0x8012D69E) & 0x10;
    screen = r_u16(0x8012D69C);
    sub_800E95B4(screen);
    source = r_u32(0x8012D698);
    w_u32(0x8012D6B0, 0);
    first = r_u32(source);
    second = r_u32(source + 4);
    third = r_u32(source + 8);
    w_u32(0x8012D6B4, first);
    w_u32(0x8012D6B8, second);
    w_u32(0x8012D6BC, third);
    first = r_u32(source + 12);
    second = r_u32(source + 16);
    third = r_u32(source + 20);
    w_u32(0x8012D6C0, first);
    w_u32(0x8012D6C4, second);
    w_u32(0x8012D6C8, third);
    first = r_u32(source + 24);
    second = r_u32(source + 28);
    w_u32(0x8012D6CC, first);
    w_u32(0x8012D6D0, second);
    sub_800E9F84(0x8012D700);
    source = r_u32(0x8012D698);
    translation_x = r_u32(source + 20);
    translation_y = r_u32(source + 24);
    translation_z = r_u32(source + 28);
    translation_y = 0u - translation_y;
    if (!unscaled)
    {
        uint32 origin, scale;
        descriptor = r_u32(0x80116A78);
        origin = r_u32(descriptor + 64);
        translation_y -= origin;
        scale = r_u32(descriptor + 68);
        translation_y = sf_render_overlay_shift12(translation_y * scale);
        descriptor = r_u32(0x80116A78);
        translation_y += r_u32(descriptor + 64);
    }
    descriptor = r_u32(0x80116A78);
    matrix[5] = translation_x;
    matrix[6] = 0u - translation_y;
    matrix[7] = translation_z;
    w_u32(descriptor, (uint32)x);
    w_u32(descriptor + 4, (uint32)y);
    w_u32(descriptor + 16, (uint32)depth);
    for (index = 0; index < 4; ++index)
        matrix[index] = (matrix[index] & 0xFFFF) | ((0u - (matrix[index] >> 16)) << 16);
    sf_render_matrix_setup_native(matrix);
    head = r_u32(ordering + 4) + depth_offset;
    descriptor = r_u32(0x80116A78);
    sub_800D6F50(descriptor, head);
    packets = r_u32(0x8012C8A0);
    page = GetTPage(2, 1, 0, 0);
    draw_page.tag = 0;
    setDrawMode1(&draw_page, 0, 1, page);
    w_u32(packets, draw_page.tag);
    w_u32(packets + 4, draw_page.code[0]);
    packet = packets;
    packets += 8;
    head = r_u32(ordering + 4) + depth_offset;
    sub_800C84B4(head, packet);
    result = 4;
    if (shape != 4)
    {
        descriptor = r_u32(0x80116A78);
        green = r_u8(descriptor + 25);
        blue = r_u8(descriptor + 26);
        red = r_u8(descriptor + 24);
        if (red < (green < blue ? blue : green))
        {
            descriptor = r_u32(0x80116A78);
            blue = r_u8(descriptor + 26);
            green = r_u8(descriptor + 25);
            brightest = green < blue ? blue : green;
        }
        else
        {
            descriptor = r_u32(0x80116A78);
            brightest = r_u8(descriptor + 24);
        }
        tile[0] = 0x03000000;
        tile[2] = (uint32)(uint16)-208 | ((uint32)(uint16)-136 << 16);
        tile[3] = 416 | (272u << 16);
        if (green_only)
            red = 0;
        else
        {
            descriptor = r_u32(0x80116A78);
            red = r_u8(descriptor + 24);
        }
        if (green_only)
            green = brightest;
        else
        {
            descriptor = r_u32(0x80116A78);
            green = r_u8(descriptor + 25);
        }
        if (green_only)
            blue = 0;
        else
        {
            descriptor = r_u32(0x80116A78);
            blue = r_u8(descriptor + 26);
        }
        tile[1] = red | ((uint32)green << 8) | ((uint32)blue << 16) | 0x62000000;
        for (index = 0; index < 4; ++index)
            w_u32(packets + 4 * index, tile[index]);
        packet = packets;
        packets += 16;
        head = r_u32(ordering + 4) + depth_offset;
        sub_800C84B4(head, packet);
        descriptor = r_u32(0x80116A78);
        page = GetTPage(2, r_s32(descriptor + 20), 0, 0);
        draw_mode.tag = 0;
        setDrawMode(&draw_mode, 0, 1, page, (PSX_RECT *)NULL);
        w_u32(packets, draw_mode.tag);
        w_u32(packets + 4, draw_mode.code[0]);
        w_u32(packets + 8, draw_mode.code[1]);
        packet = packets;
        packets += 12;
        head = r_u32(ordering + 4) + depth_offset;
        result = sub_800C84B4(head, packet);
    }
    w_u32(0x8012C8A0, packets);
    return result;
}

uint32 sub_800869EC(sint32 group_value)
{
    uint32 group = group_value;
    uint32 minimum = 0xFFFFFFFF, accepted = 0, scroll = 0;
    uint32 node, record, chain, count, packet, index, value, expiry, frame;
    uint32 height, lines, next, old_node, denominator, numerator, threshold;
    uint32 camera, colour, last_colour;
    sint32 elapsed;
    uint8 flags, byte;
    FUNCTION_MARKER(0x800869EC, "SCUS_942.40");
    node = group ? r_u32(group + 16) : r_u32(0x801160D8);
    while (node)
    {
        record = r_u32(node);
        flags = r_u8(record + 20);
        if (flags & 0x10)
        {
            expiry = r_u32(record + 8);
            if (expiry < 0xFFFFFFFF)
                w_u32(record + 8, expiry + 1);
        }
        else
        {
            if (group && scroll)
            {
                chain = record;
                while (chain)
                {
                    count = r_u16(chain + 12);
                    packet = r_u32(chain);
                    for (index = 0; index < count; ++index)
                    {
                        value = r_u16(packet + 6);
                        value = group == 0x80120F70 ? value + scroll : value - scroll;
                        w_u16(packet + 6, value);
                        count = r_u16(chain + 12);
                        packet += 44;
                    }
                    chain = r_u32(chain + 24);
                }
                record = r_u32(node);
            }
            if (r_u8(record + 20) & 2)
            {
                if (!accepted)
                {
                    camera = r_u32(0x80115D84);
                    if (!camera)
                    {
                        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800869EC: required camera is missing\n"));
                        abort();
                    }
                    value = r_u32(camera);
                    sub_800C8D98(value);
                }
                if (sub_80083DF8(record, (sint32)accepted))
                    ++accepted;
                else
                    sub_80084620(accepted);
                minimum = 0;
            }
            expiry = r_u32(record + 8);
            frame = r_u32(0x801169A4);
            if (frame < expiry)
            {
                while (record)
                {
                    flags = r_u8(record + 20);
                    denominator = flags & 2 ? 1 : r_u16(record + 22);
                    count = r_u16(record + 12);
                    numerator = count << 12;
                    if (!denominator)
                    {
                        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800869EC: text timing division by zero\n"));
                        abort();
                    }
                    value = numerator / denominator;
                    frame = r_u32(0x801169A4);
                    threshold = r_u32(record + 4) + value + 8;
                    if (threshold < frame)
                    {
                        packet = r_u32(record);
                        colour = r_u32(record + 16);
                        last_colour = r_u32(packet + 44 * count - 24);
                        if ((colour & 0xFFFFFF) == (last_colour & 0xFFFFFF))
                        {
                            expiry = r_u32(record + 8);
                            if (expiry < minimum)
                                minimum = expiry;
                        }
                        else
                        {
                            sub_80087528(record);
                            minimum = 0;
                        }
                    }
                    else if ((uint8)sub_80087208(record))
                        minimum = 0;
                    record = r_u32(record + 24);
                }
            }
            else
            {
                height = r_u8(record + 20) & 0x80 ? 6 : 8;
                elapsed = (sint32)(frame - expiry);
                lines = r_u8(record + 19);
                if ((sint32)(8 - height) < elapsed)
                    scroll += lines;
                if (elapsed >= 8)
                {
                    sub_80087660(record);
                    old_node = node;
                    next = r_u32(node + 8);
                    if (group)
                    {
                        byte = r_u8(group + 7);
                        w_u8(group + 7, byte - height * lines);
                        sub_800DE6E0(group + 16, old_node);
                        if (!r_u32(group + 16))
                            sub_80084B58(group);
                    }
                    else
                        sub_800DE6E0(0x801160D8, old_node);
                    node = next;
                    continue;
                }
                sub_80087194(record);
                minimum = 0;
            }
        }
        node = r_u32(node + 8);
    }
    if (group)
    {
        byte = r_u8(group + 7) + scroll;
        w_u8(group + 7, byte);
        if (byte & 0x80)
            w_u8(group + 7, 0);
        if (!r_u32(group + 16) && r_s8(group + 7))
            w_u8(group + 7, 0);
    }
    return minimum;
}

static sint32 sf_trigger_record_values(uint32 request, const uint32 *native_item, uint32 record, uint32 direct)
{
    uint32 player_id, table, row, actor, event, flags, kind, value, offset;
    uint32 position[4];
    sint32 first_bone, second_bone, payload;
    uint8 enabled, action;
    player_id = r_u32(0x80116AB0);
    table = r_u32(0x80115CCC);
    row = table + 76 * player_id;
    enabled = r_u8(0x80116962);
    actor = r_u32(row + 52);
    if (!enabled)
        return 0;
    if (r_s16(r_u32(actor + 24) + 8) <= 0)
        return 0;
    event = direct ? record : native_item ? native_item[0] : r_u32(request);
    flags = r_u32(event);
    kind = flags & 255;
    if (kind == 20)
    {
        if ((uint32)(r_u16(0x80130C88) - 14) >= 2)
        {
            value = r_u32(0x80116B9C);
            if (r_s16(r_u32(value + 24) + 8) > 0 && !r_u8(0x801169C0))
                sub_80015364(13, 4, 666, (sint32)player_id, 0, 0, 0, 0);
            return 1;
        }
        if (!r_u8(0x80116A3C) || (r_u32(0x801169A4) & 3))
            return 1;
        first_bone = (sint32)sub_800EC8F4() % 15;
        offset = (uint32)first_bone << 2;
        value = r_u32(r_u32(r_u32(actor + 8) + 24) + offset);
        position[0] = r_u32(value + 20);
        value = r_u32(r_u32(r_u32(actor + 8) + 24) + offset);
        position[1] = r_u32(value + 24);
        value = r_u32(r_u32(r_u32(actor + 8) + 24) + offset);
        position[2] = r_u32(value + 28);
        position[1] = 0 - position[1];
        position[3] = 0;
        sf_effect_player_spark_native(position);
        second_bone = (sint32)sub_800EC8F4() % 15;
        if (first_bone != second_bone)
        {
            offset = (uint32)second_bone << 2;
            value = r_u32(r_u32(r_u32(actor + 8) + 24) + offset);
            position[0] = r_u32(value + 20);
            value = r_u32(r_u32(r_u32(actor + 8) + 24) + offset);
            position[1] = r_u32(value + 24);
            value = r_u32(r_u32(r_u32(actor + 8) + 24) + offset);
            position[2] = r_u32(value + 28);
            position[1] = 0 - position[1];
            sf_effect_player_spark_native(position);
        }
        payload = r_s16(actor + 2);
        value = r_u8(event + 68);
        sub_80069CB0(-1, -1, payload, value, 16);
        return 1;
    }
    if (kind == 17 || kind == 24)
    {
        if (flags & 0x200)
        {
            w_u32(event, flags & 0xFFFFFDFF);
            action = kind == 17 ? 55 : 56;
        }
        else
        {
            w_u32(event, flags | 0x200);
            action = kind == 17 ? 53 : 54;
        }
        sub_80028F3C(r_s16(actor + 2), action);
        return 1;
    }
    if (kind == 18)
    {
        enabled = (flags & 0x200) == 0;
        w_u32(event, enabled ? flags | 0x200 : flags & 0xFFFFFDFF);
        value = r_u32(event + 68);
        sub_8001CC64(enabled, 0, value, 0, 1);
        return 1;
    }
    if (kind != 16)
        return 1;
    payload = r_s32(event + 68);
    if (flags & 0x200)
    {
        w_u32(event, flags & 0xFFFFFDFF);
        if (payload < 0)
            return 1;
        action = 19;
    }
    else
    {
        w_u32(event, flags | 0x200);
        if (payload < 0)
        {
            sub_8005FD04((uint32)payload & 0x7FFFFFFF);
            return 1;
        }
        action = 18;
    }
    payload = r_s32(event + 68);
    sub_80015364(action, 4, 65534, payload, (sint32)event, 0, 0, 0);
    return 1;
}

sint32 sub_800830AC(uint32 request)
{
    FUNCTION_MARKER(0x800830ACu, "SCUS_942.40");
    return sf_trigger_record_values(request, NULL, 0, 0);
}

sint32 sf_trigger_record_native(uint32 record)
{
    return sf_trigger_record_values(0, NULL, record, 1);
}

void sf_trigger_action_native(uint32 callback, uint32 guest_item, uint32 *native_item, uint32 mode, uint32 payload)
{
    uint32 arguments[3];
    if (callback == 0x800830ACu)
    {
        sf_trigger_record_values(guest_item, native_item, 0, 0);
        return;
    }
    if (native_item)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: unbound native trigger action %08X\n", callback));
        abort();
    }
    arguments[0] = guest_item;
    arguments[1] = mode;
    arguments[2] = payload;
    sf_draft_call(callback, 3, arguments);
}

static sint32 sf_actor_ground_contact_values(sint32 actor_value, uint32 found, uint32 output_polygon, uint32 output_height, uint32 output_distance, uint8 *native_found, uint32 *native_polygon, uint32 *native_height, sint32 *native_distance)
{
    uint32 actor = actor_value;
    uint32 node, body, transform, polygon, vertex, index, value;
    uint32 point[4];
    sint32 vertices[5][3];
    sint32 count, limit, height, difference;
    uint8 candidate, inside, hit;
    node = r_u32(r_u32(actor + 8) + 40);
    body = r_u32(actor + 12);
    point[0] = r_u32(body + 268);
    point[1] = r_u32(body + 272);
    point[2] = r_u32(body + 276);
    point[3] = r_u32(body + 280);
    point[1] -= 9;
    body = r_u32(actor + 12);
    point[0] = r_u32(body);
    point[1] = r_u32(body + 4);
    point[2] = r_u32(body + 8);
    point[3] = r_u32(body + 12);
    transform = r_u32(r_u32(r_u32(actor + 12) + 416) + 44);
    point[0] += r_u32(transform + 60);
    transform = r_u32(r_u32(r_u32(actor + 12) + 416) + 44);
    point[1] += r_u32(transform + 64);
    transform = r_u32(r_u32(r_u32(actor + 12) + 416) + 44);
    point[2] += r_u32(transform + 68);
    transform = r_u32(r_u32(r_u32(actor + 12) + 416) + 44);
    point[1] -= r_u32(transform + 20);
    w_u32(r_u32(actor + 12) + 300, 0x80000001);
    if (native_found)
        *native_found = 0;
    else
        w_u8(found, 0);
    if (native_polygon)
        *native_polygon = 0;
    else
        w_u32(output_polygon, 0);
    if (native_distance)
        *native_distance = 0x7FFFFFFF;
    else
        w_u32(output_distance, 0x7FFFFFFF);
    limit = (sint32)(point[1] + 64);
    while (node)
    {
        polygon = node + 8;
        if (r_s16(r_u32(node + 16) + 2) >= 2049)
        {
            count = r_s32(node + 8);
            candidate = 0;
            if (count != 3 && count != 4)
                count = r_s32(polygon);
            for (index = 0; (sint32)index < count; ++index)
            {
                vertex = r_u32(polygon + 20 + 4 * index);
                if (limit >= r_s16(vertex + 2))
                {
                    candidate = 1;
                    break;
                }
            }
            if (candidate)
            {
                count = r_s32(polygon);
                if (count < 3 || count > 5)
                {
                    SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8008836C: invalid candidate polygon vertex count %d\n", count));
                    abort();
                }
                for (index = 0; (sint32)index < count; ++index)
                {
                    value = polygon + 20 + 4 * index;
                    vertex = r_u32(value);
                    vertices[index][0] = r_s16(vertex);
                    vertex = r_u32(value);
                    vertices[index][1] = r_s16(vertex + 2);
                    vertex = r_u32(value);
                    vertices[index][2] = r_s16(vertex + 4);
                }
                sf_polygon_contains_xz_native(point, count, vertices, &inside);
                if (inside)
                {
                    sf_polygon_height_native(point, vertices, &hit, &height);
                    if (hit)
                    {
                        difference = (sint32)(point[1] - (uint32)height);
                        if (difference >= -63 && difference < (native_distance ? *native_distance : r_s32(output_distance)))
                        {
                            w_u32(r_u32(actor + 12) + 300, height);
                            if (native_found)
                                *native_found = 1;
                            else
                                w_u8(found, 1);
                            if (native_polygon)
                                *native_polygon = polygon;
                            else
                                w_u32(output_polygon, polygon);
                            if (native_height)
                                *native_height = (uint32)height;
                            else
                                w_u32(output_height, height);
                            if (native_distance)
                                *native_distance = difference;
                            else
                                w_u32(output_distance, difference);
                        }
                    }
                }
            }
        }
        node = r_u32(node + 4);
    }
    return 1;
}

sint32 sub_8008836C(sint32 actor_value, uint32 found, uint32 output_polygon, uint32 output_height, uint32 output_distance)
{
    FUNCTION_MARKER(0x8008836C, "SCUS_942.40");
    return sf_actor_ground_contact_values(actor_value, found, output_polygon, output_height, output_distance, NULL, NULL, NULL, NULL);
}

sint32 sf_actor_ground_contact_native(uint32 actor, uint8 *found, uint32 *polygon, uint32 *height, sint32 *distance)
{
    return sf_actor_ground_contact_values((sint32)actor, 0, 0, 0, 0, found, polygon, height, distance);
}

static sint32 sf_compass_shift12(sint32 product)
{
    if (product < 0)
        return (sint32)(0u - (uint32)((sint32)(0u - (uint32)product) >> 12));
    return product >> 12;
}

static uint32 sf_compass_point(sint32 x, sint32 y)
{
    return (((uint32)x + 0xFF67u) & 0xFFFFu) | ((((uint32)y + 0x50u) & 0xFFFFu) << 16);
}

static sint32 sf_interface_orientation_values(uint32 matrix_address, const MATRIX *native_matrix)
{
    MATRIX matrix = {0};
    VECTOR direction;
    sint32 normalized[3];
    uint32 player, transform, matrix_words[5], table, packet, count, index;
    uint32 first_point, second_point, third_point, x, y;
    sint32 sign_x, sign_z, horizontal, vertical, diagonal_y, diagonal_x;
    sint32 value, angle, sector, width, height, signed_x, signed_y;
    player = r_u32(0x80116B9Cu);
    transform = r_u32(r_u32(player + 8u) + 12u);
    normalized[0] = r_s16(transform + 4u);
    transform = r_u32(r_u32(player + 8u) + 12u);
    normalized[1] = r_s16(transform + 10u);
    transform = r_u32(r_u32(player + 8u) + 12u);
    normalized[2] = r_s16(transform + 16u);
    normalized[1] = 0;
    sf_vector_normalize_native(normalized);
    for (index = 0u; index < 5u; ++index)
    {
        if (native_matrix)
        {
            if (index < 4u)
                memcpy(&matrix_words[index], (const uint8 *)native_matrix + 4u * index, 4);
            else
                matrix_words[index] = (uint16)native_matrix->m[2][2];
        }
        else
            matrix_words[index] = r_u32(matrix_address + 4u * index);
    }
    matrix.m[0][0] = (sint16)matrix_words[0];
    matrix.m[0][1] = (sint16)(matrix_words[0] >> 16);
    matrix.m[0][2] = (sint16)matrix_words[1];
    matrix.m[1][0] = (sint16)(matrix_words[1] >> 16);
    matrix.m[1][1] = (sint16)matrix_words[2];
    matrix.m[1][2] = (sint16)(matrix_words[2] >> 16);
    matrix.m[2][0] = (sint16)matrix_words[3];
    matrix.m[2][1] = (sint16)(matrix_words[3] >> 16);
    matrix.m[2][2] = (sint16)matrix_words[4];
    direction.vx = normalized[0];
    direction.vy = normalized[1];
    direction.vz = normalized[2];
    ApplyMatrixLV(&matrix, &direction, &direction);
    sign_x = direction.vx < 0 ? -1 : 1;
    sign_z = direction.vz < 0 ? -1 : 1;
    value = sf_compass_shift12((sint32)(24u * (uint32)direction.vx));
    horizontal = (value - sign_x) / 8;
    value = sf_compass_shift12((sint32)(20u * (0u - (uint32)direction.vz)));
    vertical = (value - sign_z) / 8;
    value = sf_compass_shift12((sint32)(20u * (uint32)direction.vx));
    diagonal_y = (value - sign_x) / 6;
    value = sf_compass_shift12((sint32)(24u * (0u - (uint32)direction.vz)));
    diagonal_x = (value - sign_z) / 6;
    first_point = sf_compass_point(horizontal, vertical);
    second_point = sf_compass_point(diagonal_x - horizontal, -diagonal_y - vertical);
    third_point = sf_compass_point(-diagonal_x - horizontal, diagonal_y - vertical);
    w_u32(0x8011B328u, first_point);
    w_u32(0x8011B330u, second_point);
    w_u32(0x8011B338u, third_point);
    signed_x = (native_matrix ? native_matrix->m[0][2] : r_s16(matrix_address + 4u));
    direction.vy = (native_matrix ? native_matrix->m[1][2] : r_s16(matrix_address + 10u));
    signed_y = (native_matrix ? native_matrix->m[2][2] : r_s16(matrix_address + 16u));
    angle = (sint32)((uint32)ratan2(signed_y, signed_x) + 256u);
    if (angle < 0)
        angle = (sint32)((uint32)angle + 4096u);
    sector = sf_compass_shift12((sint32)((uint32)angle << 3));
    table = 0x8010C2E4u + 16u * (uint32)sector;
    packet = 0x8011BB8Cu;
    count = 0u;
    while (count < 2u)
    {
        signed_x = r_s16(table);
        if (signed_x == 0)
            break;
        x = (uint16)signed_x;
        y = r_u16(table + 2u);
        w_u32(packet + 16u, x | (y << 16));
        signed_x = r_s16(table);
        width = r_s16(table + 4u);
        x = (uint32)(signed_x + width) & 0xFFFFu;
        y = r_u16(table + 2u);
        w_u32(packet + 20u, x | (y << 16));
        signed_y = r_s16(table + 2u);
        height = r_s16(table + 6u);
        x = r_u16(table);
        w_u32(packet + 24u, x | ((uint32)(signed_y + height) << 16));
        width = r_s16(table + 4u);
        signed_y = r_s16(table + 2u);
        height = r_s16(table + 6u);
        signed_x = r_s16(table);
        x = (uint32)(signed_x + width) & 0xFFFFu;
        w_u32(packet + 28u, x | ((uint32)(signed_y + height) << 16));
        table += 8u;
        packet += 36u;
        ++count;
    }
    while (count < 2u)
    {
        w_u32(packet + 28u, 0x04000400u);
        w_u32(packet + 24u, 0x04000400u);
        w_u32(packet + 20u, 0x04000400u);
        w_u32(packet + 16u, 0x04000400u);
        ++count;
        packet += 36u;
    }
    return 0;
}

sint32 sub_8003E2D4(uint32 matrix_address)
{
    FUNCTION_MARKER(0x8003E2D4u, "SCUS_942.40");
    return sf_interface_orientation_values(matrix_address, NULL);
}

void sf_interface_orientation_native(const MATRIX *rotation)
{
    sf_interface_orientation_values(0, rotation);
}

sint32 sub_80031F2C(uint32 actor, sint32 target_index, uint8 mode)
{
    uint32 target, control, source, camera, transform, i, flags;
    uint32 position[4], target_position[4], direction[3];
    uint16 matrix[9], coefficient;
    sint32 heading, health, aperture, result;
    uint8 special;
    FUNCTION_MARKER(0x80031F2Cu, "SCUS_942.40");
    target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)target_index + 52u);
    control = r_u32(target + 20u);
    if (!(r_u32(control + 4u) & 1u))
        return 0;
    if (r_u8(target + 35u) & 2u)
        return 0;
    source = r_u32(actor + 12u);
    for (i = 0; i < 4; ++i)
        position[i] = r_u32(source + 4u * i);
    source = r_u32(target + 12u);
    for (i = 0; i < 4; ++i)
        target_position[i] = r_u32(source + 4u * i);
    if (!r_u32(r_u32(target + 8u)))
        return 0;
    if ((uint32)r_s16(actor + 2u) == r_u32(0x80116AB0u))
    {
        camera = r_u32(0x80115D84u);
        for (i = 0; i < 9; ++i)
        {
            coefficient = r_u16(r_u32(r_u32(camera)) + 2u * i);
            matrix[i] = (i & 1u) ? (uint16)(0u - coefficient) : coefficient;
        }
        direction[0] = 0u - (uint32)(sint32)(sint16)matrix[6];
        direction[1] = 0;
        direction[2] = (uint32)(sint32)(sint16)matrix[0];
    }
    else if (r_u32(r_u32(actor + 16u)) & 0x100000u)
    {
        direction[0] = (uint32)(sint32)r_s16(r_u32(r_u32(actor + 8u) + 12u) + 4u);
        direction[1] = (uint32)(sint32)r_s16(r_u32(r_u32(actor + 8u) + 12u) + 10u);
        direction[2] = (uint32)(sint32)r_s16(r_u32(r_u32(actor + 8u) + 12u) + 16u);
        direction[1] = 0u - direction[1];
    }
    else
    {
        transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 56u);
        sf_transform_axis_native(transform, 0, direction);
        direction[0] = 0u - direction[0];
        direction[2] = 0u - direction[2];
        direction[1] = 0u - direction[1];
    }
    direction[1] = 0;
    sf_vector_heading_native(direction, &heading);
    if ((uint32)r_s16(actor + 2u) != r_u32(0x80116AB0u))
        return 0;
    health = r_s16(r_u32(target + 24u) + 8u);
    special = r_u8(0x80116B7Cu);
    if (health <= 0)
    {
        if (!special)
        {
            control = r_u32(target + 20u);
            flags = r_u32(control + 4u);
            w_u32(control + 4u, flags & 0xFFFFFFFEu);
            return 0;
        }
    }
    else if (!special)
    {
        if (!(r_u32(r_u32(target + 20u) + 4u) & 0x10u))
            return 0;
        special = r_u8(0x80116B7Cu);
    }
    aperture = mode ? (special ? 2048 : 625) : 4096;
    result = sf_target_range_native(r_s32(0x80116AB0u), position, direction, 32000, aperture, target_position);
    special = r_u8(0x80116B7Cu);
    result = (uint8)result;
    return special && !result ? 3 : result;
}

uint32 sub_80046584(sint32 entity)
{
    uint32 record = (uint32)entity;
    uint32 row, kind, flags, callback, control, counters, value, ready, packet;
    sint32 identity, event, player;
    sint16 strength;
    FUNCTION_MARKER(0x80046584, "SCUS_942.40");
    identity = r_s16(record + 2);
    if ((uint32)identity != r_u32(0x80116AB0))
    {
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        kind = r_u8(row + 36);
        if (!kind)
        {
            flags = r_u32(row + 36) & 0x3000;
            kind = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
        }
        event = r_s8(0x8010C393 + 32 * kind);
        if (event == -2)
            sub_8006BC98(1, (uint32)r_s8(0x8010C392 + 32 * kind), entity, 0);
        else if (event >= 0)
            sub_8006CE48(1, event, entity, r_s8(r_u32(record + 28) + 77));
        callback = r_u32(0x80115F90);
        identity = r_s16(record + 2);
        if (callback)
            sf_draft_call(callback, 2, (const uint32[]){(uint32)identity, kind});
        ready = 1;
        if (r_u32(0x8010C390 + 32 * kind) & 7)
        {
            control = r_u32(record + 28);
            value = r_u16(control + 56);
            w_u16(control + 56, (uint16)(value - 1));
            ready = 0;
            if (r_u32(0x8010C390 + 32 * kind) & 7)
            {
                control = r_u32(record + 28);
                if (!r_s16(control + 56))
                {
                    value = r_u8(0x8010C38D + 32 * kind);
                    ready = 1;
                    w_u16(control + 56, (uint16)value);
                }
            }
        }
        packet = r_u32(record + 16);
        if (!packet)
            return ready;
        if (!ready)
            return kind - 6;
        control = r_u32(record + 28);
        w_u32(control + 60, kind - 6 < 2 || kind == 16 ? 85 : 62);
        control = r_u32(record + 28);
        w_u8(control + 85, 20);
        if (r_u32(r_u32(r_u32(record + 12) + 408) + 60) == 5)
            sub_80028F3C(r_s16(record + 2), 5);
        control = r_u32(record + 28);
        identity = r_s16(record + 2);
        return (uint32)sub_80028F3C(identity, r_s32(control + 60));
    }
    kind = r_u32(0x80115FB8);
    counters = 0x8012F0B0 + 4 * kind;
    value = r_u16(counters + 2);
    if (value)
    {
        if (kind != 14)
            w_u16(counters + 2, (uint16)(value - 1));
        kind = r_u32(0x80115FB8);
        event = r_s8(0x8010C392 + 32 * kind);
        if (event >= 0)
        {
            sub_8006BC98(1, (uint32)event, entity, 0);
            kind = r_u32(0x80115FB8);
            if (kind - 19 >= 2)
            {
                player = r_s32(0x80116AB0);
                strength = r_s16(0x8010C394 + 32 * kind);
                sub_80057EF0(0, player, 0, strength);
                player = r_s32(0x80116AB0);
                callback = r_u32(0x80115F90);
                value = r_u32(0x80115FB8);
                if (callback)
                    sf_draft_call(callback, 2, (const uint32[]){(uint32)(sint32)(sint16)player, (uint32)(sint32)(sint16)value});
            }
        }
    }
    if (r_u8(r_u32(record + 16) + 8) == 8)
        goto update;
    kind = r_u32(0x80115FB8);
    if (r_u32(0x8010C390 + 32 * kind) & 7)
    {
        if (r_u16(counters + 2))
            goto update;
        if (!r_u16(counters))
            goto update;
    }
    if (kind - 6 < 2 || kind == 16)
    {
        if (r_u32(r_u32(record + 16)) & 12)
        {
            if (r_u32(0x80115FB8) != 16)
                sub_80046468(r_s16(record + 2), 85, 0);
        }
        else
        {
            if (r_u32(r_u32(r_u32(record + 12) + 408) + 60) == 5)
                sub_80028F3C(r_s16(record + 2), 5);
            sub_80028F3C(r_s16(record + 2), 85);
        }
    }
    else if ((uint8)sub_800463D0((sint32)kind))
    {
        if (r_u32(r_u32(r_u32(record + 12) + 408) + 60) == 5)
            sub_80028F3C(r_s16(record + 2), 5);
        sub_80028F3C(r_s16(record + 2), 62);
    }
update:
    return (uint32)sub_8003FDD0();
}

static void sf_facing_quad_cross(uint32 first, const uint32 *native_first, uint32 second, const uint32 *native_second, VECTOR *output)
{
    VECTOR first_value, second_value;
    VECTOR *first_view, *second_view;
    if (native_first)
    {
        first_value.vx = (sint32)native_first[0];
        first_value.vy = (sint32)native_first[1];
        first_value.vz = (sint32)native_first[2];
        first_view = &first_value;
    }
    else
        first_view = psx_addr(first, 12);
    if (native_second)
    {
        second_value.vx = (sint32)native_second[0];
        second_value.vy = (sint32)native_second[1];
        second_value.vz = (sint32)native_second[2];
        second_view = &second_value;
    }
    else
        second_view = psx_addr(second, 12);
    OuterProduct12(first_view, second_view, output);
}

static sint32 sf_facing_quad_values(uint32 position, uint32 axis, uint32 normal, uint32 texture, sint32 mode, const uint32 *native_position, const uint32 *native_axis, const uint32 *native_normal)
{
    uint32 index = r_u32(0x801164D4);
    w_u32(0x801164D4, index + 1);
    uint32 record = 0x8012E130 + 56 * index;
    uint32 u = r_u16(texture + 16) & 63;
    uint32 width = r_u16(texture + 20);
    uint32 height = r_u16(texture + 22);
    uint32 v = r_u16(texture + 18);
    uint32 shift = mode == 666 ? 8 : 9;
    if (r_u8(0x80116514))
    {
        sub_800CCDA8();
        w_u8(0x80116514, 0);
    }
    if (r_u32(0x801164D4) == 60)
        w_u32(0x801164D4, 0);
    w_u32(record + 32, 1);
    w_u32(record + 36, mode);
    sint32 palette_y = r_s16(texture + 30);
    uint32 palette_x = r_u16(texture + 28);
    uint32 uv = (v & 255) << 8;
    uint32 u_offset = u << 1;
    uint32 palette = ((uint32)palette_y << 6) | ((palette_x >> 4) & 63);
    w_u32(record + 40, (palette << 16) + uv + u_offset);
    uint32 lower = ((uint32)((sint32)(v & 255) + (sint16)(height - 1)) << 8) + u_offset;
    uint32 page_x = r_u16(texture + 16);
    w_u32(record + 48, lower);
    sint32 width_offset = (sint16)(2 * width - 1);
    w_u32(record + 52, lower + width_offset);
    uint32 page = ((v >> 4) & 0x10) | ((page_x & 0x3FF) >> 6) | 0x80 | ((v & 0x200) << 2);
    w_u32(record + 44, (page << 16) + uv + u_offset + width_offset);
    VECTOR right, up;
    sf_facing_quad_cross(axis, native_axis, normal, native_normal, &right);
    if (!right.vx && !right.vy && !right.vz)
        sf_facing_quad_cross(axis, native_axis, position, native_position, &right);
    sint32 right_axis[3];
    right_axis[0] = right.vx;
    right_axis[1] = right.vy;
    right_axis[2] = right.vz;
    sf_vector_normalize_native(right_axis);
    right.vx = right_axis[0];
    right.vy = right_axis[1];
    right.vz = right_axis[2];
    const uint32 normalized_right[3] = {(uint32)right.vx, (uint32)right.vy, (uint32)right.vz};
    sf_facing_quad_cross(0, normalized_right, axis, native_axis, &up);
    sint32 up_axis[3];
    up_axis[0] = up.vx;
    up_axis[1] = up.vy;
    up_axis[2] = up.vz;
    sf_vector_normalize_native(up_axis);
    uint32 rx = right_axis[0] >> shift;
    uint32 ry = right_axis[1] >> shift;
    uint32 rz = right_axis[2] >> shift;
    uint32 ux = up_axis[0] >> shift;
    uint32 uy = up_axis[1] >> shift;
    uint32 uz = up_axis[2] >> shift;
    w_u16(record, (native_position ? native_position[0] : r_u32(position)) - rx + ux);
    w_u16(record + 2, 0 - ((native_position ? native_position[1] : r_u32(position + 4)) - ry + uy));
    w_u16(record + 4, (native_position ? native_position[2] : r_u32(position + 8)) - rz + uz);
    w_u16(record + 8, (native_position ? native_position[0] : r_u32(position)) + rx + ux);
    w_u16(record + 10, 0 - ((native_position ? native_position[1] : r_u32(position + 4)) + ry + uy));
    w_u16(record + 12, (native_position ? native_position[2] : r_u32(position + 8)) + rz + uz);
    w_u16(record + 16, (native_position ? native_position[0] : r_u32(position)) + rx - ux);
    w_u16(record + 18, uy - ((native_position ? native_position[1] : r_u32(position + 4)) + ry));
    w_u16(record + 20, (native_position ? native_position[2] : r_u32(position + 8)) + rz - uz);
    w_u16(record + 24, (native_position ? native_position[0] : r_u32(position)) - rx - ux);
    w_u16(record + 26, uy - ((native_position ? native_position[1] : r_u32(position + 4)) - ry));
    uint32 result = (native_position ? native_position[2] : r_u32(position + 8)) - rz - uz;
    w_u16(record + 28, result);
    return result;
}

sint32 sub_800CCDD0(uint32 position, uint32 axis, uint32 normal, uint32 texture, sint32 mode)
{
    FUNCTION_MARKER(0x800CCDD0, "SCUS_942.40");
    return sf_facing_quad_values(position, axis, normal, texture, mode, NULL, NULL, NULL);
}

sint32 sf_facing_quad_native(const uint32 position[3], uint32 axis, const uint32 normal[3], uint32 texture, sint32 mode)
{
    return sf_facing_quad_values(0, axis, 0, texture, mode, position, NULL, normal);
}

sint32 sf_facing_quad_guest_native(uint32 position, uint32 axis, const uint32 normal[3], uint32 texture, sint32 mode)
{
    return sf_facing_quad_values(position, axis, 0, texture, mode, NULL, NULL, normal);
}

sint32 sf_facing_quad_vectors_native(const uint32 position[3], const uint32 axis[3], const uint32 normal[3], uint32 texture, sint32 mode)
{
    return sf_facing_quad_values(0, 0, 0, texture, mode, position, axis, normal);
}

sint32 sf_facing_quad_inputs_native(uint32 position, uint32 axis, uint32 normal, uint32 texture, sint32 mode, const uint32 *native_position, const uint32 *native_axis)
{
    return sf_facing_quad_values(position, axis, normal, texture, mode, native_position, native_axis, NULL);
}

sint32 sub_80069CB0(sint16 source, sint16 context, sint16 victim, sint16 damage, uint16 effect)
{
    uint32 table, source_actor, actor, row, type, types, health, flags, point, tracking, player, overlay;
    sint32 identity, source_mode, product, stored_damage;
    FUNCTION_MARKER(0x80069CB0u, "SCUS_942.40");
    if (source == -1)
        source_mode = -1;
    else
    {
        table = r_u32(0x80115CCCu);
        source_actor = r_u32(table + 76u * (uint32)source + 52u);
        identity = r_s16(source_actor + 2u);
        player = r_u32(0x80116AB0u);
        if ((uint32)identity == player)
            source_mode = r_s32(0x80115FB8u);
        else
        {
            row = table + 76u * (uint32)identity;
            source_mode = r_u8(row + 36u);
            if (!source_mode)
            {
                flags = r_u32(row + 36u) & 0x3000u;
                source_mode = flags == 0x1000u ? 19 : flags == 0x2000u ? 20 : 0;
            }
        }
    }
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)victim + 52u);
    if (source == -1)
        source_actor = 0u;
    else
        source_actor = r_u32(table + 76u * (uint32)source + 52u);
    player = r_u32(0x80116AB0u);
    stored_damage = damage;
    if ((uint32)source == player && r_u8(0x801168D1u))
    {
        if (victim == source)
            return victim;
        product = 10 * damage;
        stored_damage = (sint16)product > damage ? product : 32767;
    }
    if (r_u8(actor + 34u) == 2u)
    {
        health = r_u32(actor + 28u);
        if (health && !(r_u32(health + 32u) & 0x200u))
            return 0;
    }
    if ((sint16)effect != 2194 && source_mode == 16)
    {
        tracking = r_u32(source_actor + 20u);
        if (victim == r_s16(tracking))
        {
            player = r_u32(0x80116AB0u);
            if ((uint32)victim == player && r_u32(0x8012F144u))
                point = 0x8012F138u;
            else
                point = r_u32(source_actor + 20u) + 100u;
        }
        else
            point = tracking + 116u;
        return sub_80050724(source, point);
    }
    player = r_u32(0x80116AB0u);
    if ((uint32)context != player && victim != 666)
    {
        table = r_u32(0x80115CCCu);
        type = r_u32(table + 76u * (uint32)victim);
        types = r_u32(0x80116B98u);
        if (r_s16(types + 20u * type) == 46)
            return 46;
    }
    overlay = 0u;
    if (r_s16(0x80130C88u) == 4)
    {
        health = r_u32(actor + 24u);
        if (r_s16(health + 8u) == 32767)
            overlay = r_u32(actor + 16u) != 0u;
    }
    health = r_u32(actor + 24u);
    w_u16(health + 4u, source);
    health = r_u32(actor + 24u);
    w_u16(health + 10u, context);
    health = r_u32(actor + 24u);
    if (source != -1 && (r_u8(actor + 32u) & 0x10u))
        stored_damage = 0;
    w_u16(health + 12u, stored_damage);
    health = r_u32(actor + 24u);
    w_u16(health + 14u, effect);
    if (r_u32(actor + 16u))
    {
        health = r_u32(actor + 24u);
        if (r_s16(health + 8u) > 0 && !overlay)
            return sub_80028F3C(victim, 14);
    }
    sub_80069224(victim);
    if (overlay)
        return (sint32)sf_park2_batch_64.sub_80146A5C(actor, 1u);
    return 0;
}
