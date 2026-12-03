#include "game_draft.h"

/* original source: SCUS_942.40, complete MIPS and pseudocode */
static uint32 sf_player_actor_relocate_values(uint32 actor, uint32 position, uint32 direction, uint32 payload, const uint32 *native_position, const uint32 *native_direction)
{
    uint32 player, table, current;
    player = r_u32(0x801169D4u);
    table = r_u32(0x80115CCCu);
    current = r_u32(table + 76u * player + 52u);
    if (actor != current)
        return current;
    if (native_position)
        sf_actor_reposition_native(actor, native_position, native_direction, payload);
    else if (native_direction)
        sf_actor_reposition_guest_native(actor, position, native_direction, payload);
    else
        sub_8004AB0C(actor, position, direction, payload);
    sub_80020210();
    sub_8003550C(5u, 0);
    return 5u;
}

uint32 sub_80039600(uint32 actor, uint32 position, uint32 direction, uint32 payload)
{
    FUNCTION_MARKER(0x80039600u, "SCUS_942.40");
    return sf_player_actor_relocate_values(actor, position, direction, payload, NULL, NULL);
}

uint32 sf_player_actor_relocate_native(uint32 actor, const uint32 position[3], const uint32 direction[3], uint32 payload)
{
    return sf_player_actor_relocate_values(actor, 0, 0, payload, position, direction);
}

/* reviewed prefix 3966C supplies the player index to frozen occurrence 39674 */
uint32 sub_8003966C(uint32 actor, uint32 position, uint32 target, uint32 payload)
{
    uint32 player, table, current;
    FUNCTION_MARKER(0x8003966Cu, "SCUS_942.40");
    player = r_u32(0x801169D4u);
    table = r_u32(0x80115CCCu);
    current = r_u32(table + 76u * player + 52u);
    if (actor != current)
        return current;
    sub_8004ABB4(actor, position, target, payload);
    sub_80020210();
    sub_8003550C(5u, 0);
    return 5u;
}
