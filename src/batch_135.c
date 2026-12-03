#include "game_draft.h"

static sint32 sf_player_relocate_position_values(uint32 position, sint32 identity, const uint32 *native_position)
{
    uint32 actor;
    sint32 current;
    actor = r_u32(0x80116B9Cu);
    if (native_position)
        sf_player_actor_relocate_native(actor, native_position, NULL, 0u);
    else
        sub_80039600(actor, position, 0u, 0u);
    current = r_s16(0x80116946u);
    if (current != identity)
        return sub_800820D4(identity);
    return current;
}

sint32 sub_80082178(uint32 position, sint32 identity)
{
    FUNCTION_MARKER(0x80082178u, "SCUS_942.40");
    return sf_player_relocate_position_values(position, identity, NULL);
}

sint32 sf_player_relocate_position_native(const uint32 position[3], sint32 identity)
{
    return sf_player_relocate_position_values(0, identity, position);
}

static sint32 sf_player_relocate_values(uint32 position, uint32 direction, sint32 identity, const uint32 *native_position, const uint32 *native_direction)
{
    uint32 actor;
    sint32 current;
    actor = r_u32(0x80116B9Cu);
    if (native_position || native_direction)
        sf_player_actor_relocate_native(actor, native_position, native_direction, 0u);
    else
        sub_80039600(actor, position, direction, 0u);
    current = r_s16(0x80116946u);
    if (current != identity)
        return sub_800820D4(identity);
    return current;
}

sint32 sub_800821D4(uint32 position, uint32 direction, sint32 identity)
{
    FUNCTION_MARKER(0x800821D4u, "SCUS_942.40");
    return sf_player_relocate_values(position, direction, identity, NULL, NULL);
}

sint32 sf_player_relocate_native(const uint32 position[3], const uint32 direction[3], sint32 identity)
{
    return sf_player_relocate_values(0, 0, identity, position, direction);
}
