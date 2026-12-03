#include "game_draft.h"
#include "batch.h"

static uint32 sf_actor_reposition_values(uint32 actor, uint32 position, uint32 direction, uint32 payload, const uint32 *native_position, const uint32 *native_direction, uint32 no_actor_result)
{
    uint32 body, request[4];
    if (!actor)
        return no_actor_result;
    body = r_u32(actor + 12u);
    if (!body || !r_u32(body + 408u))
        return 0;
    request[0] = 3u;
    request[1] = position;
    request[2] = direction;
    request[3] = payload;
    if (native_position || native_direction)
        sf_actor_motion_buffers_native(actor, request, native_position, native_direction);
    else
        sf_actor_motion_request4_native(actor, request);
    sub_8004A240((sint32)actor, 0, 0, 0, 0, 0);
    return (uint32)sub_8006E0D8((sint32)actor, (sint32)0x80000001u, -1, -1, -1, -1);
}

void sub_8004AB0C(uint32 actor, uint32 position, uint32 direction, uint32 payload)
{
    FUNCTION_MARKER(0x8004AB0Cu, "SCUS_942.40");
    sf_actor_reposition_values(actor, position, direction, payload, NULL, NULL, 0);
}

void sf_actor_reposition_native(uint32 actor, const uint32 position[3], const uint32 direction[3], uint32 payload)
{
    sf_actor_reposition_values(actor, 0, 0, payload, position, direction, 0);
}

void sf_actor_reposition_guest_native(uint32 actor, uint32 position, const uint32 direction[3], uint32 payload)
{
    sf_actor_reposition_values(actor, position, 0, payload, NULL, direction, 0);
}

static uint32 sf_actor_target_from_position_values(uint32 actor, uint32 position, uint32 target, uint32 payload, const uint32 *native_target)
{
    uint32 body, origin[4], direction[3], target_value, origin_value;
    if (!target && !native_target)
    {
        sub_8004AB0C(actor, position, 0u, payload);
        return 0;
    }
    if (!position)
    {
        body = r_u32(actor + 12u);
        origin[0] = r_u32(body);
        origin[1] = r_u32(body + 4u);
        origin[2] = r_u32(body + 8u);
        origin[3] = r_u32(body + 12u);
        target_value = native_target ? native_target[0] : r_u32(target);
        direction[0] = target_value - origin[0];
        target_value = native_target ? native_target[1] : r_u32(target + 4u);
        direction[1] = target_value - origin[1];
        target_value = native_target ? native_target[2] : r_u32(target + 8u);
        direction[1] = 0u;
        direction[2] = target_value - origin[2];
        return sf_actor_reposition_values(actor, 0, 0, payload, origin, direction, direction[2]);
    }
    target_value = native_target ? native_target[0] : r_u32(target);
    origin_value = r_u32(position);
    direction[0] = target_value - origin_value;
    target_value = native_target ? native_target[1] : r_u32(target + 4u);
    origin_value = r_u32(position + 4u);
    direction[1] = target_value - origin_value;
    target_value = native_target ? native_target[2] : r_u32(target + 8u);
    origin_value = r_u32(position + 8u);
    direction[1] = 0u;
    direction[2] = target_value - origin_value;
    return sf_actor_reposition_values(actor, position, 0, payload, NULL, direction, direction[2]);
}

void sub_8004ABB4(uint32 actor, uint32 position, uint32 target, uint32 payload)
{
    FUNCTION_MARKER(0x8004ABB4u, "SCUS_942.40");
    sf_actor_target_from_position_values(actor, position, target, payload, NULL);
}

uint32 sf_actor_target_from_position_native(uint32 actor, uint32 position, const uint32 target[3], uint32 payload)
{
    return sf_actor_target_from_position_values(actor, position, 0, payload, target);
}
