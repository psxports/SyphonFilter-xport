#include "batch.h"

static sint32 sf_3aca0_half(uint32 value)
{
    if ((sint32)value < 0)
        return (sint32)(0u - (uint32)((sint32)(0u - value) >> 1));
    return (sint32)value >> 1;
}

static void sf_3aca0_copy(uint32 destination, const uint32 source[4], uint32 *native_output)
{
    uint32 x = source[0], y = source[1], z = source[2], fourth = source[3];
    if (native_output)
    {
        native_output[0] = x;
        native_output[1] = y;
        native_output[2] = z;
        native_output[3] = fourth;
    }
    else
    {
        w_u32(destination, x);
        w_u32(destination + 4, y);
        w_u32(destination + 8, z);
        w_u32(destination + 12, fourth);
    }
}

static sint32 sf_projectile_collision_values(uint32 request, const uint32 *native_origin,
    const uint32 *native_endpoint, uint32 native_actor, uint8 *native_status,
    uint32 *native_point, uint32 *native_normal)
{
    uint32 start, end, index, destination, excluded;
    uint32 origin[4], displacement[3], midpoint[3], endpoint_word, origin_word;
    sint32 length, half_length;
    union
    {
        uint32 words[73];
        uint16 halves[146];
        uint8 bytes[292];
    } query = {0}; /* sf-segment-mode1-private-initialization repair */
    start = native_origin ? 0 : r_u32(request);
    for (index = 0; index < 4; ++index)
        origin[index] = native_origin ? native_origin[index] : r_u32(start + 4 * index);
    for (index = 0; index < 3; ++index)
    {
        end = native_origin ? 0 : r_u32(request + 4);
        start = native_origin ? 0 : r_u32(request);
        endpoint_word = native_endpoint ? native_endpoint[index] : r_u32(end + 4 * index);
        origin_word = native_origin ? native_origin[index] : r_u32(start + 4 * index);
        displacement[index] = endpoint_word - origin_word;
    }
    sf_vector_length_native(displacement, &length);
    half_length = sf_3aca0_half((uint32)length);
    for (index = 0; index < 3; ++index)
        midpoint[index] = origin[index] + (uint32)sf_3aca0_half(displacement[index]);
    query.words[1] = 0;
    query.halves[0] = r_u16(0x80116946);
    query.bytes[8] = native_origin ? !native_point && !native_normal : !r_u32(request + 32) && !r_u32(request + 36) && !r_u32(request + 40);
    for (index = 0; index < 4; ++index)
        query.words[43 + index] = origin[index];
    for (index = 0; index < 3; ++index)
        query.words[47 + index] = displacement[index];
    for (index = 0; index < 3; ++index)
        query.words[51 + index] = midpoint[index];
    query.words[40] = native_origin ? native_actor : r_u32(request + 8);
    excluded = native_origin ? 0 : r_u32(request + 12);
    query.words[55] = (uint32)half_length + 3840;
    query.words[56] = (uint32)length;
    query.words[57] = (uint32)half_length;
    query.bytes[168] = 1;
    query.words[58] = 0x7FFFFFFF;
    query.bytes[236] = 0;
    query.words[41] = excluded;
    end = native_origin ? 0 : r_u32(request + 4);
    for (index = 0; index < 4; ++index)
        query.words[60 + index] = native_endpoint ? native_endpoint[index] : r_u32(end + 4 * index);
    excluded = native_origin ? 0 : r_u32(request + 12);
    query.words[68] = excluded;
    query.words[69] = excluded ? 2 : 0;
    query.words[71] = 0;
    query.bytes[280] = 0;
    query.words[72] = 0;
    sf_collision_segment_query_native(query.bytes, 1, 0);
    if (native_origin)
    {
        if (native_status)
            *native_status = query.bytes[236] != 1;
        if (native_point)
            sf_3aca0_copy(0, query.words + 60, native_point);
        if (native_normal && query.bytes[236] == 1)
        {
            uint32 x = query.words[64], y = query.words[65], z = query.words[66];
            native_normal[0] = x;
            native_normal[1] = y;
            native_normal[2] = z;
        }
    }
    else
    {
        destination = r_u32(request + 28);
        if (destination)
            w_u8(destination, query.bytes[236] != 1);
        destination = r_u32(request + 32);
        if (destination)
            sf_3aca0_copy(destination, query.words + 60, NULL);
        destination = r_u32(request + 36);
        if (destination && query.bytes[236] == 1)
            sf_3aca0_copy(destination, query.words + 64, NULL);
        destination = r_u32(request + 40);
        if (destination)
        {
            sf_3aca0_copy(destination, query.words + 68, NULL);
            w_u32(destination + 16, query.words[72]);
        }
    }
    return 0;
}

sint32 sub_8003ACA0(sint32 input)
{
    FUNCTION_MARKER(0x8003ACA0u, "SCUS_942.40");
    return sf_projectile_collision_values((uint32)input, NULL, NULL, 0, NULL, NULL, NULL);
}

uint32 sf_projectile_collision_native(const uint32 origin[4], const uint32 endpoint[4],
    uint32 actor, uint8 *status, uint32 point[4], uint32 normal[3])
{
    return (uint32)sf_projectile_collision_values(0, origin, endpoint, actor, status, point, normal);
}
