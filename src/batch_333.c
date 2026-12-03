#include "batch.h"

sint32 sub_8003A9B4(sint32 input)
{
    uint32 request = (uint32)input, first, second, origin[4], endpoint[4];
    FUNCTION_MARKER(0x8003A9B4u, "SCUS_942.40");
    first = r_u32(request + 8);
    if (!first)
        return 0;
    second = r_u32(request + 12);
    if (!second || !r_u32(first + 8) || !r_u32(second + 8))
        return 0;
    sf_actor_query_origin_native(first, origin);
    second = r_u32(request + 12);
    sf_actor_query_origin_native(second, endpoint);
    /* sf-segment-wrapper-private-fourths repair */
    origin[3] = 0;
    endpoint[3] = 0;
    /* sf-segment-wrapper-dangling-pointers repair */
    w_u32(request, 0);
    w_u32(request + 4, 0);
    return (uint8)sf_segment_vectors_query_native(request, origin, endpoint);
}

sint32 sub_8003AA50(sint32 input)
{
    uint32 request = (uint32)input, actor, origin[4];
    FUNCTION_MARKER(0x8003AA50u, "SCUS_942.40");
    actor = r_u32(request + 8);
    if (!actor || !r_u32(actor + 8))
        return 0;
    sf_actor_query_origin_native(actor, origin);
    /* sf-segment-wrapper-private-fourths repair */
    origin[3] = 0;
    /* sf-segment-wrapper-dangling-pointers repair */
    w_u32(request, 0);
    return (uint8)sf_segment_vectors_query_native(request, origin, NULL);
}

sint32 sub_8003AAB0(sint32 input)
{
    uint32 request = (uint32)input, actor, origin[4], endpoint[4], scaled[3], direction, index;
    sint32 scale, coordinate;
    FUNCTION_MARKER(0x8003AAB0u, "SCUS_942.40");
    actor = r_u32(request + 8);
    if (!actor || !r_u32(actor + 8))
        return 0;
    sf_actor_query_origin_native(actor, origin);
    for (index = 0; index < 3; ++index)
    {
        direction = r_u32(request + 16);
        scale = r_s32(request + 24);
        coordinate = r_s32(direction + 4 * index);
        scaled[index] = (uint32)sub_800C6D4C(coordinate, scale);
    }
    endpoint[0] = origin[0] + scaled[0];
    endpoint[1] = origin[1] + scaled[1];
    endpoint[2] = origin[2] + scaled[2];
    /* sf-segment-wrapper-private-fourths repair */
    origin[3] = 0;
    endpoint[3] = 0;
    /* sf-segment-wrapper-dangling-pointers repair */
    w_u32(request, 0);
    w_u32(request + 4, 0);
    return (uint8)sf_segment_vectors_query_native(request, origin, endpoint);
}

sint32 sub_8003AB88(sint32 input)
{
    uint32 request = (uint32)input, direction[4], actor, origin[4], endpoint[4], index, angles;
    sint32 scale;
    FUNCTION_MARKER(0x8003AB88u, "SCUS_942.40");
    for (index = 0; index < 4; ++index)
        direction[index] = r_u32(0x80011B18 + 4 * index);
    actor = r_u32(request + 8);
    if (!actor || !r_u32(actor + 8))
        return 0;
    sf_actor_query_origin_native(actor, origin);
    angles = r_u32(request + 20);
    sf_vector_rotate_angles_guest_native(direction, angles);
    for (index = 0; index < 3; ++index)
    {
        scale = r_s32(request + 24);
        direction[index] = (uint32)sub_800C6D4C((sint32)direction[index], scale);
    }
    endpoint[0] = origin[0] + direction[0];
    endpoint[1] = origin[1] + direction[1];
    endpoint[2] = origin[2] + direction[2];
    /* sf-segment-wrapper-private-fourths repair */
    origin[3] = 0;
    endpoint[3] = 0;
    /* sf-segment-wrapper-dangling-pointers repair */
    w_u32(request, 0);
    w_u32(request + 4, 0);
    return (uint8)sf_segment_vectors_query_native(request, origin, endpoint);
}
