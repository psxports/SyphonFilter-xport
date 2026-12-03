#include "game_draft.h"
#include "batch.h"

uint32 sub_80022AE8(uint32 object, uint32 state)
{
    uint32 height;
    sint32 point[3];
    FUNCTION_MARKER(0x80022AE8u, "SCUS_942.40");
    (void)r_u32(r_u32(r_u32(object + 8u) + 12u) + 20u);
    height = r_u32(r_u32(r_u32(object + 8u) + 12u) + 24u);
    (void)r_u32(r_u32(r_u32(object + 8u) + 12u) + 28u);
    height = 0u - height;
    sf_path_position_native(object, state, point);
    return height == (uint32)point[1];
}

uint32 sub_80022B6C(uint32 actor, uint32 other, sint16 first, sint16 last, uint8 fallback)
{
    uint32 height, other_height;
    sint32 first_point[3], last_point[3];
    sint32 actor_first, actor_last, other_first, other_last;
    FUNCTION_MARKER(0x80022B6Cu, "SCUS_942.40");
    (void)r_u32(r_u32(r_u32(actor + 8u) + 12u) + 20u);
    height = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
    (void)r_u32(r_u32(r_u32(actor + 8u) + 12u) + 28u);
    height = 0u - height;
    sf_path_position_native(actor, (uint32)(sint32)first, first_point);
    sf_path_position_native(actor, (uint32)(sint32)last, last_point);
    if (height != (uint32)first_point[1] && height != (uint32)last_point[1])
        return fallback;
    (void)r_u32(r_u32(r_u32(other + 8u) + 12u) + 20u);
    other_height = r_u32(r_u32(r_u32(other + 8u) + 12u) + 24u);
    (void)r_u32(r_u32(r_u32(other + 8u) + 12u) + 28u);
    other_height = 0u - other_height;
    actor_first = (sint32)height < first_point[1] ?
        (sint32)((uint32)first_point[1] - height) : (sint32)(height - (uint32)first_point[1]);
    actor_last = (sint32)height < last_point[1] ?
        (sint32)((uint32)last_point[1] - height) : (sint32)(height - (uint32)last_point[1]);
    other_first = (sint32)other_height < first_point[1] ?
        (sint32)((uint32)first_point[1] - other_height) : (sint32)(other_height - (uint32)first_point[1]);
    other_last = (sint32)other_height < last_point[1] ?
        (sint32)((uint32)last_point[1] - other_height) : (sint32)(other_height - (uint32)last_point[1]);
    return (actor_first >= actor_last) ^ (other_first < other_last);
}
