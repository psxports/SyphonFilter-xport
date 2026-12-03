#include "game_draft.h"
#include "batch.h"

static uint32 sf_persistent_explosion_values(sint32 identity, uint32 position, uint8 enabled, const uint32 *native_position)
{
    uint32 damage, x, y, z;
    (void)r_u32(0x800120B4);
    (void)r_u32(0x800120B8);
    (void)r_u32(0x800120BC);
    (void)r_u32(0x800120C0);
    damage = (r_u32(0x8010C618) >> 6) & 0x3FF;
    if (native_position)
    {
        sf_area_damage_native((sint16)identity, native_position, damage, 384, 384, 18, 1);
        sf_sound_play_position_native(1, 29, 0, native_position);
        sf_actor_alert_position_native(1, identity, native_position, 960);
        sf_effect_trail_native(-1, native_position, 1024, 0);
        sf_effect_colour_native(-1, native_position, 5120, 0x203C5A14, 100, 0, 100);
    }
    else
    {
        sub_8006A4B8((sint16)identity, position, damage, 384, 384, 18, 1);
        sub_8006BC98(1, 29, 0, position);
        sub_80057EF0(1, identity, position, 960);
        sub_8004F6DC(-1, position, 0, 1024, 0);
        sub_8004FBA0(-1, position, 5120, 0x203C5A14, 100, 0, 100);
    }
    x = (native_position ? native_position[0] : r_u32(position));
    w_u32(0x8011E880, x);
    y = (native_position ? native_position[1] : r_u32(position + 4));
    w_u32(0x8011E884, y);
    z = (native_position ? native_position[2] : r_u32(position + 8));
    w_u32(0x8011E890, identity);
    w_u32(0x8011E894, 195);
    w_u8(0x8011E898, enabled);
    w_u32(0x8011E888, z);
    return sub_80016834(0x8006ACEC, 5, 0x8011E880, 195);
}

uint32 sub_8006AE14(sint32 identity, uint32 position, uint8 enabled)
{
    FUNCTION_MARKER(0x8006AE14u, "SCUS_942.40");
    return sf_persistent_explosion_values(identity, position, enabled, NULL);
}

uint32 sf_persistent_explosion_native(sint32 identity, const uint32 position[3], uint8 enabled)
{
    return sf_persistent_explosion_values(identity, 0, enabled, position);
}
