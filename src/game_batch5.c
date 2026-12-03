#include <stdio.h>
#include "game_draft.h"
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

static void sf_actor_impact_values(sint32 source, uint32 actor, sint32 effect, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction)
{
    uint32 table, player, source_actor, row, type, types, health, flags, model, transform;
    uint32 source_point[3], target_point[3], delta[4], picked[4], axes[4][3], vertices[8][4], bounds[8];
    uint32 selection, mode, choice, part, point_offset, value, first, second;
    sint32 count, index, mask, identity, voice, voice_mode, scale, reference_health;
    uint32 component, point_count;
    switch (effect)
    {
        case 1:
            if (!actor)
            {
                delta[0] = 0u - (native_direction ? native_direction[0] : r_u32(direction));
                delta[1] = 0u - (native_direction ? native_direction[1] : r_u32(direction + 4u));
                delta[2] = 0u - (native_direction ? native_direction[2] : r_u32(direction + 8u));
                {
                    if (native_position)
                        sf_directed_impact_mixed_native(source, -1, position, 0, native_position, delta);
                    else
                        sf_directed_impact_direction_native(source, -1, position, delta);
                }
                return;
            }
            if (!r_u32(0x80115E80u))
            {
                if (source < 0)
                    return;
                table = r_u32(0x80115CCCu);
                player = r_u32(0x80116AB0u);
                source_actor = r_u32(table + 76u * (uint32)source + 52u);
                if ((uint32)source == player)
                    mode = r_u16(0x80115FB8u);
                else
                {
                    identity = r_s16(source_actor + 2u);
                    row = table + 76u * (uint32)identity;
                    mode = r_u8(row + 36u);
                    if (!mode)
                    {
                        flags = r_u32(row + 36u) & 0x3000u;
                        mode = flags == 0x1000u ? 19u : flags == 0x2000u ? 20u : 0u;
                    }
                }
                source_point[0] = r_u32(r_u32(r_u32(source_actor + 8u) + 12u) + 20u);
                source_point[1] = r_u32(r_u32(r_u32(source_actor + 8u) + 12u) + 24u);
                source_point[2] = r_u32(r_u32(r_u32(source_actor + 8u) + 12u) + 28u);
                source_point[1] = 0u - source_point[1];
                target_point[0] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 20u);
                target_point[1] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
                target_point[2] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 28u);
                target_point[1] = 0u - target_point[1];
                delta[0] = target_point[0] - source_point[0];
                delta[1] = target_point[1] - source_point[1];
                delta[2] = target_point[2] - source_point[2];
                model = r_u32(actor + 8u);
                choice = sf_actor_reaction_part_native(model, delta, &selection, &count);
                point_offset = 4u * choice;
                model = r_u32(actor + 8u);
                table = r_u32(model + 24u);
                transform = r_u32(table + point_offset);
                picked[0] = r_u32(transform + 20u);
                model = r_u32(actor + 8u);
                table = r_u32(model + 24u);
                transform = r_u32(table + point_offset);
                picked[1] = r_u32(transform + 24u);
                model = r_u32(actor + 8u);
                table = r_u32(model + 24u);
                transform = r_u32(table + point_offset);
                picked[2] = r_u32(transform + 28u);
                picked[1] = 0u - picked[1];
                picked[3] = 0u;
                if (((mode - 6u) & 0xFFFFu) < 2u)
                {
                    for (index = 0; index < count; ++index)
                    {
                        model = r_u32(actor + 8u);
                        part = r_u32(selection + 4u * (uint32)index);
                        sf_model_part_hit_vectors_native(model, part, delta, picked, 0u);
                    }
                }
                else
                {
                    model = r_u32(actor + 8u);
                    sf_model_part_hit_vectors_native(model, choice, delta, picked, 0u);
                }
                identity = r_s16(actor + 2u);
                {
                    if (native_direction)
                        sf_directed_impact_mixed_native(source, identity, 0, direction, picked, native_direction);
                    else
                        sf_directed_impact_position_native(source, identity, picked, direction);
                }
                return;
            }
            if (source < 0)
                return;
            table = r_u32(0x80115CCCu);
            source_actor = r_u32(table + 76u * (uint32)source + 52u);
            source_point[0] = r_u32(r_u32(r_u32(source_actor + 8u) + 12u) + 20u);
            source_point[1] = r_u32(r_u32(r_u32(source_actor + 8u) + 12u) + 24u);
            source_point[2] = r_u32(r_u32(r_u32(source_actor + 8u) + 12u) + 28u);
            source_point[1] = 0u - source_point[1];
            target_point[0] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 20u);
            target_point[1] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
            model = r_u32(actor + 8u);
            mask = r_s32(0x80115E90u);
            transform = r_u32(model + 12u);
            target_point[2] = r_u32(transform + 28u);
            target_point[1] = 0u - target_point[1];
            delta[0] = target_point[0] - source_point[0];
            delta[1] = target_point[1] - source_point[1];
            delta[2] = target_point[2] - source_point[2];
            for (index = 0; index < 15; ++index)
            {
                if (mask & 1)
                {
                    model = r_u32(actor + 8u);
                    {
                        if (native_position)
                            sf_model_part_hit_vectors_native(model, index, delta, (uint32 *)native_position, 1u);
                        else
                            sf_model_part_hit_direction_native(model, index, delta, position, 1u);
                    }
                }
                mask >>= 1;
            }
            {
                if (native_position || native_direction)
                    sf_directed_impact_mixed_native(source, r_s16(actor + 2u), position, direction, native_position, native_direction);
                else
                    sub_8004EC5C(source, r_s16(actor + 2u), position, direction);
            }
            return;
        case 23:
        {
            if (native_position)
                sf_actor_alert_position_native(1, source, native_position, 1600);
            else
                sub_80057EF0(1, source, position, 1600);
        }
            identity = r_s16(actor + 2u);
            player = r_u32(0x80116AB0u);
            if ((uint32)identity != player || !r_u8(0x801169C0u))
            {
                if (native_position)
                    sf_sound_play_position_native(2, randPSX() % 4 + 19, 0, native_position);
                else
                    sub_8006BC98(2, randPSX() % 4 + 19, 0, position);
            }
            {
                if (native_position || native_direction)
                    sf_impact_spray_native(source, r_s16(actor + 2u), position, direction, native_position, native_direction);
                else
                    sub_8004F048(source, r_s16(actor + 2u), position, direction);
            }
            return;
        case 4:
            if (source == -1)
                return;
            if (actor && r_s16(r_u32(actor + 24u) + 8u) <= 0)
                goto generic_impact;
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 480);
                else
                    sub_80057EF0(1, source, position, 480);
            }
            value = randPSX();
            {
                if (native_position)
                    sf_impact_repeat_native(native_position, 64, 0xFFFF, (value & 7u) + 4u);
                else
                    sub_800513AC(position, 64, 0xFFFF, (value & 7u) + 4u);
            }
            voice_mode = 2;
            voice = randPSX() % 4;
            goto positioned_voice;
        case 11:
        case 14:
            if (source == -1)
                return;
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 480);
                else
                    sub_80057EF0(1, source, position, 480);
            }
            {
                if (native_position || native_direction)
                    sf_impact_pairs_native(position, direction, 0x003C3232u, native_position, native_direction);
                else
                    sub_80051530(source, position, direction, 0x003C3232u);
            }
            if ((uint32)source != r_u32(0x80116AB0u) && !(randPSX() & 1))
                return;
            goto random_voice;
        case 13:
        case 20:
            if (source == -1)
                return;
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 480);
                else
                    sub_80057EF0(1, source, position, 480);
            }
            {
                if (native_position || native_direction)
                    sf_impact_pairs_native(position, direction, 0x0020303Cu, native_position, native_direction);
                else
                    sub_80051530(source, position, direction, 0x0020303Cu);
            }
            if (randPSX() & 3)
                return;
            goto random_voice;
        case 3:
        case 19:
            if (source == -1)
                return;
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 480);
                else
                    sub_80057EF0(1, source, position, 480);
            }
            {
                if (native_position)
                    sf_impact_smoke_native(source, native_position);
                else
                    sub_80050ED8(source, position);
            }
            if (randPSX() & 3)
                return;
            goto random_voice;
        case 9:
            if (source == -1)
                return;
            if (actor)
            {
                type = r_u8(actor + 34u);
                if (type - 7u < 2u)
                {
                    if (type == 8u)
                    {
                        {
                            if (native_position || native_direction)
                                sf_impact_burst_native(position, direction, native_position, native_direction);
                            else
                                sub_80051104(source, position, direction);
                        }
                        scale = 6400;
                    }
                    else
                    {
                        {
                            if (native_position || native_direction)
                                sf_effect_ray_mixed_native(source, position, direction, 0x00C0FFFFu, native_position, native_direction);
                            else
                                sub_80050D1C(source, position, direction, 0x00C0FFFFu);
                        }
                        scale = 1600;
                    }
                    {
                        if (native_position)
                            sf_actor_alert_position_native(1, source, native_position, scale);
                        else
                            sub_80057EF0(1, source, position, scale);
                    }
                    voice_mode = 2;
                    voice = randPSX() % 4 + 12;
                    goto positioned_voice;
                }
            }
            {
                if (native_position)
                    sf_impact_smoke_native(source, native_position);
                else
                    sub_800510E4(source, position);
            }
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 16000);
                else
                    sub_80057EF0(1, source, position, 16000);
            }
            voice_mode = 2;
            voice = randPSX() % 4;
            goto positioned_voice;
        case 5:
        case 17:
            if (!actor)
                return;
            health = r_u32(actor + 24u);
            reference_health = r_s16(health + 6u);
            if (reference_health == 32767)
            {
                {
                    if (native_position || native_direction)
                        sf_effect_ray_mixed_native(source, position, direction, 0x00C0FFFFu, native_position, native_direction);
                    else
                        sub_80050D1C(source, position, direction, 0x00C0FFFFu);
                }
                voice_mode = 1;
                voice = 17;
                goto positioned_voice;
            }
            if (r_s16(health + 8u) <= 0 || (r_u8(actor + 1u) & 0x80u) || r_s16(health + 12u) < reference_health)
                goto invalid_health;
            if (source != -1)
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 3200);
                else
                    sub_80057EF0(1, source, position, 3200);
            }
            model = r_u32(actor + 8u);
            sf_model_box_axes_native(model, axes);
            point_count = 4u;
            goto construct_bounds;
        case 6:
        case 22:
            if (!actor)
                return;
            health = r_u32(actor + 24u);
            if (r_s16(health + 8u) <= 0 || (r_u8(actor + 1u) & 0x80u))
                goto invalid_health;
            first = r_s16(health + 12u);
            second = r_s16(health + 6u);
            if ((sint32)first < (sint32)second)
                goto invalid_health;
            identity = source;
            if (source == -1)
                identity = r_s32(0x80116AB0u);
            {
                if (native_position)
                    sf_actor_alert_position_native(1, identity, native_position, 3200);
                else
                    sub_80057EF0(1, identity, position, 3200);
            }
            model = r_u32(actor + 8u);
            sf_model_box_axes_native(model, axes);
            point_count = 8u;
        construct_bounds:
            for (component = 0; component < 3u; ++component)
            {
                vertices[0][component] = axes[0][component];
                vertices[1][component] = axes[0][component] + axes[1][component];
                vertices[2][component] = axes[0][component] + axes[3][component];
                vertices[3][component] = axes[1][component] + vertices[2][component];
                if (point_count == 8u)
                {
                    vertices[4][component] = axes[0][component] + axes[2][component];
                    vertices[5][component] = vertices[1][component] + axes[2][component];
                    vertices[6][component] = vertices[2][component] + axes[2][component];
                    vertices[7][component] = vertices[3][component] + axes[2][component];
                }
            }
            vertices[0][3] = 0u;
            sf_vertex_bounds_native(vertices, point_count, bounds);
            if (point_count == 4u)
            {
                identity = r_s16(actor + 2u);
                sf_paired_effect_grid_native(source, identity, bounds, bounds + 4);
                voice = effect == 5 ? 3 : 4;
            }
            else
            {
                {
                    if (native_direction)
                        sf_effect_grid_bounds_vectors_native(source, actor, bounds, bounds + 4, native_direction);
                    else
                        sf_effect_grid_bounds_native(source, actor, bounds, bounds + 4, direction);
                }
                voice = 4;
            }
            goto actor_voice;
        invalid_health:
            identity = r_s16(actor + 2u);
            if (identity == 666)
                return;
            table = r_u32(0x80115CCCu);
            type = r_u32(table + 76u * (uint32)identity);
            types = r_u32(0x80116B98u);
            if (r_s16(types + 20u * type) != 52)
                return;
            sub_8006BC98(0, 3, actor, 0);
            {
                if (native_position || native_direction)
                    sf_impact_message_native(source, position, direction, native_position, native_direction);
                else
                    sub_800677E4(source, position, direction);
            }
            return;
        case 10:
            if (!actor)
                return;
            health = r_u32(actor + 24u);
            if (r_s16(health + 8u) <= 0 || (r_u8(actor + 1u) & 0x80u))
                return;
            first = r_s16(health + 12u);
            second = r_s16(health + 6u);
            if ((sint32)first < (sint32)second)
                return;
            picked[0] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 20u);
            picked[1] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
            picked[2] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 28u);
            picked[1] = 0u - picked[1];
            picked[3] = 0u;
            if (source != -1)
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 640);
                else
                    sub_80057EF0(1, source, position, 640);
            }
            identity = r_s16(actor + 2u);
            sf_actor_class_effect_native(source, identity, picked);
            identity = r_s16(actor + 2u);
            voice = 3;
            if (identity != 666)
            {
                table = r_u32(0x80115CCCu);
                type = r_u32(table + 76u * (uint32)identity);
                types = r_u32(0x80116B98u);
                if (r_s16(types + 20u * type) == 114)
                    voice = 28;
            }
        actor_voice:
            sub_8006BC98(0, voice, actor, 0);
            value = r_u8(actor + 1u);
            w_u8(actor + 1u, value | 0x80u);
            return;
        case 21:
            if (source == -1)
                return;
            {
                if (native_position || native_direction)
                    sf_impact_message_native(source, position, direction, native_position, native_direction);
                else
                    sub_800677E4(source, position, direction);
            }
            if (actor)
                sub_8006BC98(0, 3, actor, 0);
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 480);
                else
                    sub_80057EF0(1, source, position, 480);
            }
            return;
        case 12:
        case 16:
        case 24:
        {
            if (native_position)
                sf_impact_fire_native(native_position, 0x3214);
            else
                sub_80051430(position, 0x3214);
        }
            if (source != -1)
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 480);
                else
                    sub_80057EF0(1, source, position, 480);
            }
            return;
        case 8:
            if (r_s16(r_u32(actor + 24u) + 8u) > 0)
            {
                if (source != -1)
                {
                    if (native_position)
                        sf_actor_alert_position_native(1, source, native_position, 32000);
                    else
                        sub_80057EF0(1, source, position, 32000);
                }
                {
                    if (native_position)
                        sf_effect_trail_native(source, native_position, 4096, 1);
                    else
                        sub_8004F6DC(source, position, direction, 4096, 1);
                }
            }
            return;
        case 18:
            return;
        default:
        generic_impact:
            if (source == -1)
                return;
            {
                if (native_position)
                    sf_actor_alert_position_native(1, source, native_position, 480);
                else
                    sub_80057EF0(1, source, position, 480);
            }
            {
                if (native_position || native_direction)
                    sf_effect_ray_mixed_native(source, position, direction, 0x00C0FFFFu, native_position, native_direction);
                else
                    sub_80050D1C(source, position, direction, 0x00C0FFFFu);
            }
        random_voice:
            voice_mode = 2;
            voice = randPSX() % 4;
        positioned_voice:
        {
            if (native_position)
                sf_sound_play_position_native(voice_mode, voice, 0, native_position);
            else
                sub_8006BC98(voice_mode, voice, 0, position);
        }
            return;
    }
}

void sub_8006784C(sint32 source, uint32 actor, sint32 effect, uint32 position, uint32 direction)
{
    FUNCTION_MARKER(0x8006784Cu, "SCUS_942.40");
    sf_actor_impact_values(source, actor, effect, position, direction, NULL, NULL);
}

void sf_actor_impact_vectors_native(sint32 source, uint32 actor, sint32 effect, const uint32 position[4], const uint32 direction[3])
{
    sf_actor_impact_values(source, actor, effect, 0, 0, position, direction);
}

void sf_actor_impact_direction_native(sint32 source, uint32 actor, sint32 effect, uint32 position, const uint32 direction[3])
{
    sf_actor_impact_values(source, actor, effect, position, 0, NULL, direction);
}

static uint32 sf_actor_profile_offset(sint32 identity, uint32 player)
{
    uint32 row, tag, flags;
    if ((uint32)identity == player)
        return r_u32(0x80115FB8u) << 5;
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    tag = r_u8(row + 36u);
    if (tag)
        return tag << 5;
    flags = r_u32(row + 36u) & 0x3000u;
    if (flags == 0x1000u)
        return 608;
    return flags == 0x2000u ? 640 : 0;
}

static void sf_event_8002337C_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 entity, object, model, body, kind, index, player, row, offset, flags;
    uint32 source, other, camera, target_camera, value, first[4], second[4];
    sint32 identity, mode, random, strength;
    uint8 tag;
    char diagnostic[24];
    index = (local_event ? (uint32)local_event->owner : r_u32(event + 8u));
    entity = r_u32(r_u32(0x80115CCCu) + 76u * index + 52u);
    object = r_u32(entity + 8u);
    kind = (local_event ? local_event->kind : r_u16(event));
    model = r_u32(object + 12u);
    body = r_u32(entity + 12u);
    switch (kind)
    {
        case 2:
            sf_init_player_native(entity, &model);
            sub_80032784(entity, 0, r_s16(0x80130C88u) == 9 ? 3 : 1, 1);
            w_u16(r_u32(entity + 20u) + 2u, 2);
            w_u32(r_u32(entity + 20u) + 180u, 4);
            w_u32(r_u32(entity + 20u) + 184u, 0);
            identity = r_s16(entity + 2u);
            player = r_u32(0x80116AB0u);
            w_u8(0x80116B7Cu, 0);
            w_u32(0x80115E28u, 0);
            offset = sf_actor_profile_offset(identity, player);
            sub_80023214(entity, (r_u32(0x8010C390u + offset) >> 3) & 7);
            w_u32(0x801169D4u, (uint32)r_s16(entity + 2u));
            sub_8002FB1C();
            sub_80028F3C(r_s16(entity + 2u), 1);
            identity = r_s16(entity + 2u);
            sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
            value = r_u32(0x8011659Cu);
            if (value)
            {
                snprintf(diagnostic, sizeof(diagnostic), "Hung at 0x%8lX", (unsigned long)value);
                sf_actor_text_native(r_u16(entity + 2u), diagnostic, 200, 0);
                sub_800D86C4();
            }
            return;
        case 7:
        case 8:
            sub_80025DFC(entity, kind);
            return;
        case 10:
            sub_8006D610(entity);
            sub_80028F3C(r_s16(entity + 2u), 2);
            if (r_u32(0x80115E28u))
            {
                if (r_s16(0x80116AE6u))
                    sub_80046A74(entity, 0);
                w_u32(0x80115E28u, 1);
                sub_800D85BC(1, 80, 3);
            }
            if (r_u32(0x80115E80u))
            {
                identity = r_s16(entity + 2u);
                if ((uint32)identity == r_u32(0x80116AB0u))
                {
                    if (r_u32(0x80115FB8u) == 19)
                        goto update_actor_visibility;
                }
                else
                {
                    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
                    tag = r_u8(row + 36u);
                    if (tag)
                    {
                        if (tag == 19)
                            goto update_actor_visibility;
                    }
                    else if ((r_u32(row + 36u) & 0x3000u) == 0x1000u)
                        goto update_actor_visibility;
                }
                identity = r_s16(entity + 2u);
                if ((uint32)identity == r_u32(0x80116AB0u))
                {
                    if (r_u32(0x80115FB8u) == 20)
                        goto update_actor_visibility;
                }
                else
                {
                    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
                    tag = r_u8(row + 36u);
                    if (tag)
                    {
                        if (tag == 20)
                            goto update_actor_visibility;
                    }
                    else if ((r_u32(row + 36u) & 0x3000u) == 0x2000u)
                        goto update_actor_visibility;
                }
                sub_800D0DA8(r_u32(entity + 8u));
            }
        update_actor_visibility:
            sub_8007EC08(entity, 1, 0);
            flags = r_u32(r_u32(entity + 16u));
            object = r_u32(entity + 8u);
            tag = r_u8(object + 11u);
            if ((flags & 0x100002u) == 0x100002u)
                tag |= 1;
            else
                tag &= 0xFE;
            w_u8(object + 11u, tag);
            flags = r_u32(r_u32(entity + 16u) + 4u);
            if (!(flags & 0x100u))
                goto clear_actor_marker;
            identity = r_s16(entity + 2u);
            player = r_u32(0x80116AB0u);
            offset = sf_actor_profile_offset(identity, player);
            if (((r_u32(0x8010C390u + offset) >> 3) & 7) == 2 && sub_8001C950())
                goto clear_actor_marker;
            object = (uint32)sub_800456AC(entity);
            tag = r_u8(object + 8u) | 8;
            goto publish_actor_marker;
        clear_actor_marker:
            object = (uint32)sub_800456AC(entity);
            tag = r_u8(object + 8u) & 0xF7;
        publish_actor_marker:
            w_u8(object + 8u, tag);
            if (!r_u8(0x80115E24u))
            {
                body = r_u32(entity + 12u);
                flags = r_u32(body + 404u);
                if (flags & 0x40000u)
                    w_u32(body + 404u, flags & 0xFFFBFFFFu);
            }
            identity = r_s16(entity + 2u);
            w_u8(0x80115E24u, 0);
            sub_80015364(10, 2, identity, identity, 0, 0, 0, 0);
            return;
        case 11:
            if (!(r_u32(r_u32(entity + 16u)) & 0x10u))
                goto stop_actor_action;
            if (!r_s16(0x80116AE6u) && !r_u32(0x80115C78u) && r_u8(0x80116925u))
            {
                identity = r_s16(entity + 2u);
                w_u8(0x80116B7Cu, 0);
                sub_80028F3C(identity, 12);
                sub_80028F3C(r_s16(entity + 2u), 43);
                sub_8001CB20(0, 0, 0, 0);
                sub_8002FA48(1);
                return;
            }
            if (!(r_u32(r_u32(entity + 16u)) & 0x10u))
            {
            stop_actor_action:
                sub_8002FA48(0);
                sub_80028F3C(r_s16(entity + 2u), 45);
            }
            return;
        case 13:
            random = (sint32)sub_800EC8F4() % 5;
            strength = r_s16(r_u32(entity + 24u) + 12u) < 50 ? 127 : 225;
            sub_800D85BC(0, 1, (uint8)(random + 5));
            sub_800D85BC(1, (uint32)strength, (uint8)(random + 10));
            source = (local_event ? (uint32)local_event->subject : r_u32(event + 4u));
            if (source != 65534 && source == 666)
            {
                if (r_u8(0x801169C0u) == 2)
                {
                    sub_80058BC0(r_u32(0x80116AB0u));
                    if (r_u32(r_u32(entity + 16u)) & 0x400u)
                    {
                        identity = r_s16(entity + 2u);
                        source = (local_event ? (uint32)local_event->subject : r_u32(event + 4u));
                        sub_80015364(13, 4, source, identity, 0, 0, 0, 0);
                        mode = r_s16(r_u32(entity + 24u) + 6u) ? 77 : 16;
                        sub_80069CB0(-1, -1, r_s16(entity + 2u), 30, (uint16)mode);
                    }
                    else
                        w_u8(0x801169C0u, 0);
                }
                else
                {
                    identity = r_s16(entity + 2u);
                    source = (local_event ? (uint32)local_event->subject : r_u32(event + 4u));
                    sub_80015364(13, 4, source, identity, 0, 0, 0, 0);
                    if (!r_u8(0x801169C0u))
                    {
                        sub_8005898C(r_u32(0x80116AB0u));
                        w_u8(0x801169C0u, 1);
                    }
                    if (r_u8(0x80116B70u))
                    {
                        if (r_u32(r_u32(entity + 16u)) & 0x400u)
                            w_u8(0x801169C0u, 2);
                        else
                            sub_80069CB0(-1, -1, r_s16(entity + 2u), 60, 77);
                    }
                    sub_80058BC0(r_u32(0x80116AB0u));
                }
            }
            if (r_s16(r_u32(entity + 24u) + 8u) <= 0)
            {
                sub_8003558C(1);
                sub_800405F4(0, 0);
                sub_80046A74(entity, 0);
            }
            return;
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 35:
        case 36:
            w_u16(0x80116A98u, (local_event ? local_event->kind : r_u16(event)));
            w_u16(0x80116A9Au, (local_event ? (uint32)local_event->subject : r_u32(event + 4u)));
            return;
        case 25:
            w_u16(0x80116A98u, 0);
            w_u16(0x80116A9Au, 0xFFFF);
            return;
        case 26:
            source = (local_event ? (uint32)local_event->subject : r_u32(event + 4u));
            if (source != 666)
            {
                index = r_u32(r_u32(0x80115CCCu) + 76u * source);
                if (r_s16(r_u32(0x80116B98u) + 20u * index) == 32)
                    goto mark_actor_contact;
            }
            other = r_u32(r_u32(0x80115CCCu) + 76u * source + 52u);
            if (r_u8(other + 34u) != 9)
                return;
        mark_actor_contact:
            body = r_u32(entity + 12u);
            w_u8(0x80115E24u, 1);
            w_u32(body + 404u, r_u32(body + 404u) | 0x40000u);
            return;
        case 30:
            if (!(r_u32(r_u32(entity + 16u)) & 0x02000000u))
                return;
            identity = r_s16(entity + 2u);
            tag = r_u8(r_u32(0x80115CCCu) + 76u * (uint32)identity + 36u);
            if (tag == 18 || (tag == 21 && !r_u32(0x8012F9B8u)))
                return;
            sub_80028F3C(r_s16(entity + 2u), 43);
            return;
        case 32:
            sub_80017904();
            return;
        case 37:
            source = (local_event ? (uint32)local_event->subject : r_u32(event + 4u));
            other = r_u32(r_u32(0x80115CCCu) + 76u * source + 52u);
            value = r_u32(0x80115E80u);
            object = r_u32(other + 8u);
            w_u16(object + 22u, 16);
            if (value)
                sub_80028F3C(r_s16(entity + 2u), 13);
            sub_80028F3C(r_s16(entity + 2u), 5);
            sub_800354E8();
            sub_8001CBD0(1, 0, 0);
            sub_800D85BC(0, 1, 3);
            w_u32(0x80115E28u, 1);
            w_u8(0x80116B32u, 1);
            return;
        case 38:
            source = (local_event ? (uint32)local_event->subject : r_u32(event + 4u));
            other = r_u32(r_u32(0x80115CCCu) + 76u * source + 52u);
            w_u16(r_u32(other + 8u) + 22u, 0);
            sub_8001CBD0(0, 0, 0);
            sub_800D85BC(1, 1, 3);
            sub_800354FC();
            w_u32(0x80115E28u, 0);
            w_u8(0x80116B32u, 0);
            return;
        case 40:
            if (!r_u32(0x80115E80u))
            {
                if (r_s16(0x80116AE6u))
                    sub_80046A74(entity, 0);
                sub_80028F3C(r_s16(entity + 2u), 46);
            }
            return;
        case 43:
            if (r_u8(0x801169C0u))
                return;
            if (sub_8001C950() != 11)
            {
                if (r_u32(0x80115E80u))
                    sub_80028F3C(r_s16(entity + 2u), 13);
                w_u8(0x80116B7Cu, 0);
                sub_8001CB20(0, 0, 0, 0);
                sub_8001D494(1, 9, entity, 0, 0, 0, 0, 0);
                first[0] = r_u32(0x80010B24u);
                first[1] = r_u32(0x80010B28u);
                first[2] = r_u32(0x80010B2Cu);
                first[3] = r_u32(0x80010B30u);
                second[0] = r_u32(0x80010B34u);
                second[1] = r_u32(0x80010B38u);
                second[2] = r_u32(0x80010B3Cu);
                second[3] = r_u32(0x80010B40u);
                camera = r_u32(0x80115D84u);
                for (index = 0; index < 4; ++index)
                    w_u32(camera + 0xD1Cu + 4u * index, first[index]);
                camera = r_u32(0x80115D84u);
                for (index = 0; index < 4; ++index)
                    w_u32(camera + 0xD30u + 4u * index, second[index]);
                w_u8(r_u32(0x80115D84u) + 0xD40u, 1);
                sub_80018994(r_u32(0x80115D84u), 1, 7, 1);
                camera = r_u32(0x80115D84u);
                w_u8(camera + 0xD40u, 1);
                target_camera = r_u32(0x80115D84u);
                w_u32(camera + 0xD1Cu, 288);
                sub_80018994(target_camera, 1, 5, 1);
            }
            sub_8006CA74(44, r_s16(entity + 2u));
            w_u8(0x80116944u, 1);
            w_u8(0x80127D98u, 1);
            return;
        case 44:
            if (sub_8001C950() == 11)
            {
                other = (uint32)sub_80020714();
                identity = r_s16(other + 2u);
                sub_80015364(19, 4, identity, identity, 0, 0, 0, 0);
            }
            else
            {
                sub_8001D494(0, 9, entity, 0, 0, 0, 0, 1);
                sub_80020210();
                sub_80016F90(0);
                sub_800354FC();
            }
            flags = r_u32(r_u32(entity + 16u));
            sub_80028F3C(r_s16(entity + 2u), (sint32)flags < 0 ? 99 : 93);
            w_u8(0x80116944u, 0);
            return;
        default:
            return;
    }
}

void sub_8002337C(uint32 event)
{
    FUNCTION_MARKER(0x8002337C, "SCUS_942.40");
    sf_event_8002337C_values(event, NULL, NULL);
}

void sf_event_8002337C_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_event_8002337C_values(0, event, restore);
}

static sint32 sf_camera_collision_values(uint32 position, uint32 displacement, uint32 direction, uint32 output, const uint32 *native_position, const uint32 *native_displacement, const uint32 *native_direction, uint32 *native_output)
{
    uint8 collided = 0;
    uint32 actor = sub_80020714();
    sint32 mode = sub_8001C950();
    sint32 phase = sub_8001C978();
    sint32 normalized[3];
    if (native_displacement)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
            normalized[axis] = (sint32)native_displacement[axis];
        sf_vector_normalize_native(normalized);
    }
    else
        sf_vector_normalize_guest_output_native(displacement, normalized);
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        uint32 sum[3], maximum_correction[3], minimum_correction[3];
        for (uint32 group = 0; group < 3; ++group)
        {
            uint32 *destination = group == 0 ? sum : group == 1 ? maximum_correction : minimum_correction;
            for (uint32 axis = 0; axis < 3; ++axis)
                destination[axis] = r_u32(0x800135C4 + axis * 4);
            (void)r_u32(0x800135D0);
        }
        uint32 center[3], velocity[3];
        sint32 radius, maximum, tolerance, step;
        if (!pass)
        {
            for (uint32 axis = 0; axis < 3; ++axis)
                center[axis] = (native_position ? native_position[axis] : r_u32(position + axis * 4));
            (void)(native_position ? native_position[3] : r_u32(position + 12));
            radius = 0;
            for (uint32 axis = 0; axis < 3; ++axis)
                velocity[axis] = (native_displacement ? native_displacement[axis] : r_u32(displacement + axis * 4)) << 12;
            maximum = 0;
            tolerance = 0;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                uint32 start = (native_position ? native_position[axis] : r_u32(position + axis * 4));
                uint32 delta = (native_displacement ? native_displacement[axis] : r_u32(displacement + axis * 4));
                if (native_output)
                    native_output[axis] = start + delta;
                else
                    w_u32(output + axis * 4, start + delta);
            }
            step = 0x10000;
        }
        else
        {
            for (uint32 axis = 0; axis < 3; ++axis)
                center[axis] = (native_output ? native_output[axis] : r_u32(output + axis * 4));
            (void)(native_output ? native_output[3] : r_u32(output + 12));
            radius = 80;
            maximum = 0x8000;
            tolerance = 0x20000;
            velocity[0] = 0;
            velocity[1] = 0;
            velocity[2] = 0;
            step = 0x20000;
        }
        uint32 lower[3], upper[3];
        sf_swept_bounds_native(center, radius, (sint32)(center[1] - (uint32)radius), (sint32)(center[1] + (uint32)radius), velocity, step, step, lower, upper);
        for (uint32 list = 0; list < 2; ++list)
        {
            uint32 node;
            if (!list)
                node = r_u32(0x80128DE8);
            else
            {
                node = 0;
                if (actor)
                {
                    sint32 actor_id = r_s16(actor + 2);
                    uint32 current_id = r_u32(0x801169D4);
                    if ((uint32)actor_id == current_id)
                        node = r_u32(r_u32(actor + 8) + 40);
                }
            }
            if ((sint32)node >= 0)
                continue;
            do
            {
                uint32 polygon = node + 8;
                uint32 flags = r_u16(node + 26);
                uint32 table = r_u32(0x80115CCC);
                uint32 index = ((flags << 18) >> 22) - 1;
                uint32 object = r_u32(table + index * 76 + 52);
                if ((sint32)index >= 0)
                {
                    uint32 type = r_u8(object + 34);
                    if (type - 1 < 2 && !(mode == 12 && phase == 2))
                        goto next_polygon;
                }
                uint32 vertices[4];
                vertices[0] = r_u32(polygon + 20);
                vertices[1] = r_u32(polygon + 24);
                uint32 count = r_u32(polygon);
                vertices[2] = r_u32(polygon + 28);
                sint32 first_y;
                if (count == 3)
                    first_y = r_s16(vertices[0] + 2);
                else if (count == 4)
                {
                    first_y = r_s16(vertices[0] + 2);
                    vertices[3] = r_u32(polygon + 32);
                }
                else
                    goto next_polygon;
                for (uint32 plane = 0; plane < 6; ++plane)
                {
                    uint32 axis = plane < 2 ? 1 : plane < 4 ? 0 : 2;
                    sint32 limit = (sint32)((plane & 1) ? upper[axis] : lower[axis]);
                    uint32 vertex = 0;
                    for (; vertex < count; ++vertex)
                    {
                        sint32 coordinate = plane == 0 && vertex == 0 ? first_y : r_s16(vertices[vertex] + axis * 2);
                        if ((plane & 1) ? limit >= coordinate : coordinate >= limit)
                            break;
                    }
                    if (vertex == count)
                        goto next_polygon;
                }
                if (pass == 1)
                {
                    uint32 normal = r_u32(polygon + 8);
                    uint32 direction_x = (native_direction ? native_direction[0] : r_u32(direction));
                    sint32 nx = r_s16(normal);
                    sint32 ny = r_s16(normal + 2);
                    uint32 direction_y = (native_direction ? native_direction[1] : r_u32(direction + 4));
                    sint32 nz = r_s16(normal + 4);
                    uint32 direction_z = (native_direction ? native_direction[2] : r_u32(direction + 8));
                    uint32 dot = (uint32)nx * direction_x + (uint32)ny * direction_y + (uint32)nz * direction_z;
                    uint32 scaled = (sint32)dot < 0 ? 0 - (uint32)((sint32)(0 - dot) >> 12) : (uint32)((sint32)dot >> 12);
                    sint32 clamped = (sint32)scaled < -4096 ? -4096 : (sint32)scaled;
                    uint32 distance = 4096 - (uint32)clamped;
                    radius = 120;
                    if ((sint32)distance < 6145)
                    {
                        uint32 product = distance * 80;
                        radius = (sint32)((sint32)product < 0 ? 0 - (uint32)((sint32)(0 - product) >> 12) : (uint32)((sint32)product >> 12));
                    }
                    normal = r_u32(polygon + 8);
                    nx = r_s16(normal);
                    ny = r_s16(normal + 2);
                    nz = r_s16(normal + 4);
                    dot = (uint32)nx * (uint32)normalized[0] + (uint32)ny * (uint32)normalized[1] + (uint32)nz * (uint32)normalized[2];
                    scaled = (sint32)dot < 0 ? 0 - (uint32)((sint32)(0 - dot) >> 12) : (uint32)((sint32)dot >> 12);
                    scaled = 0 - scaled;
                    clamped = (sint32)scaled < -4096 ? -4096 : (sint32)scaled;
                    uint32 product = ((uint32)clamped + 409) * 3723;
                    uint32 scaled_tolerance = (sint32)product < 0 ? 0 - (uint32)((sint32)(0 - product) >> 12) : (uint32)((sint32)product >> 12);
                    tolerance = (sint32)(scaled_tolerance << 5);
                }
                uint32 correction[3];
                uint8 valid = sf_contact_query_native(center, radius, velocity, polygon, maximum, tolerance, 0x10000, 0, correction);
                if (valid == 1)
                {
                    uint32 edge = 0;
                    sint32 edge_count = r_s32(polygon);
                    if (edge_count > 0)
                    {
                        do
                        {
                            uint32 current_count = r_u32(polygon);
                            uint32 next = edge == current_count - 1 ? 0 : edge + 1;
                            uint32 edge_vector[3];
                            for (uint32 axis = 0; axis < 3; ++axis)
                            {
                                uint32 endpoint = r_u32(polygon + next * 4 + 20);
                                uint32 start = r_u32(polygon + edge * 4 + 20);
                                sint32 end_component = r_s16(endpoint + axis * 2);
                                sint32 start_component = r_s16(start + axis * 2);
                                edge_vector[axis] = (uint32)end_component - (uint32)start_component;
                            }
                            uint32 metric;
                            sf_vector_metric_native(edge_vector, &metric);
                            ++edge;
                            if (metric - 1 < 23)
                            {
                                valid = 0;
                                break;
                            }
                            edge_count = r_s32(polygon);
                        } while ((sint32)edge < edge_count);
                    }
                }
                if (valid)
                {
                    collided = 1;
                    for (uint32 axis = 0; axis < 3; ++axis)
                    {
                        if (!pass)
                        {
                            velocity[axis] += correction[axis];
                            sum[axis] += correction[axis];
                        }
                        else
                        {
                            if ((sint32)maximum_correction[axis] < (sint32)correction[axis])
                                maximum_correction[axis] = correction[axis];
                            if ((sint32)correction[axis] < (sint32)minimum_correction[axis])
                                minimum_correction[axis] = correction[axis];
                        }
                    }
                }
            next_polygon:
                node = r_u32(node + 4);
            } while (node);
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            if (pass == 1)
                sum[axis] = maximum_correction[axis] + minimum_correction[axis];
            sum[axis] = (sint32)sum[axis] < 0 ? 0 - (uint32)((sint32)(0 - sum[axis]) >> 12) : (uint32)((sint32)sum[axis] >> 12);
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            uint32 value = (native_output ? native_output[axis] : r_u32(output + axis * 4)) + sum[axis];
            if (native_output)
                native_output[axis] = value;
            else
                w_u32(output + axis * 4, value);
        }
    }
    return collided;
}

sint32 sub_800959EC(uint32 position, uint32 displacement, uint32 direction, uint32 output)
{
    FUNCTION_MARKER(0x800959EC, "SCUS_942.40");
    return sf_camera_collision_values(position, displacement, direction, output, NULL, NULL, NULL, NULL);
}

uint32 sf_camera_collision_native(const uint32 origin[4], const uint32 displacement[3], const uint32 normal[3], uint32 target[4])
{
    return (uint32)sf_camera_collision_values(0, 0, 0, 0, origin, displacement, normal, target);
}

static void sf_event_8002C3E8_values(sint32 a1, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 event = a1;
    uint32 owner, table, actor, definition, types, model, body, flags;
    uint32 origin[4], position[3], explosive[4], distance;
    uint32 group, index, candidate, frame, damage_bits, output;
    sint32 identity, type, count, damage, health, path_index;
    sint32 path_position[3];
    uint16 kind;
    uint8 timer;
    int stationary;

    owner = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * owner + 52);
    identity = r_s16(actor + 2);
    type = 666;
    if (identity != 666)
    {
        definition = r_u32(table + 76 * (uint32)identity);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * definition);
    }
    kind = (local_event ? local_event->kind : r_u16(event));
    switch (kind)
    {
        case 2:
            sub_8014FD78(actor, type);
            return;
        case 5:
            w_u8(actor, r_u8(actor) & 0xBF);
            if (type != 111)
            {
                if (type == 52)
                    sub_80073DF8(actor);
                else
                    sub_80073E20(actor);
                if (type == 94)
                    sub_80073DD8(actor);
            }
            return;
        case 6:
            w_u8(actor, r_u8(actor) | 0x40);
            if (type != 111)
            {
                if (type == 52)
                    sub_80073CD8(actor, 1, 0, 0);
                else
                    sub_80073D30(actor, 1, 0, 0);
                if (type == 94)
                    sub_80073D88(actor, 1, 0, 1, 1);
            }
            if (type == 107 || type == 111)
            {
                sub_8002C264(actor);
                if ((r_u32(actor) & 0xC8) == 0x48 && r_s16(r_u32(actor + 24) + 8) > 0)
                    goto schedule;
            }
            return;
        case 10:
            if (type == 107 || type == 111)
            {
                if ((r_u32(actor) & 0xC8) != 0x48 || r_s16(r_u32(actor + 24) + 8) <= 0)
                    return;
                timer = (uint8)(r_u8(actor + 1) - 1);
                w_u8(actor + 1, timer);
                if (!timer)
                {
                    flags = ((r_u8(actor) >> 1) ^ 1) & 1;
                    w_u8(actor + 1, (uint8)r_u32(actor + 4));
                    sub_8002BA08(actor, flags);
                    model = r_u32(actor + 8);
                    if (r_u8(model + 10) & 8)
                    {
                        if (r_u8(actor) & 2)
                            sub_800D8FD4(model);
                        else
                            sub_800D8F60(model);
                    }
                }
                goto schedule;
            }
            if (type != 109)
                return;
            body = r_u32(actor + 12);
            stationary = 0;
            if ((r_u8(body + 264) && (r_u32(body + 404) & 0x100000)) || !r_u8(body + 257))
            {
                if (r_u32(body + 32) + 0x2000 < 0x4001 && r_u32(body + 36) + 0x2000 < 0x4001 && r_u32(body + 40) + 0x2000 < 0x4001)
                    stationary = 1;
            }
            body = r_u32(actor + 12);
            for (index = 0; index < 4; ++index)
                origin[index] = r_u32(body + 4 * index);
            definition = r_u32(actor + 4);
            table = r_u32(0x80116A30);
            group = table + 8 * definition;
            count = r_s32(group);
            index = 0;
            if (count > 0)
            {
                do
                {
                    table = r_u32(group + 4);
                    candidate = r_u32(r_u32(table + 4 * index) + 52);
                    if (r_s16(r_u32(candidate + 24) + 8) > 0)
                    {
                        position[0] = r_u32(r_u32(r_u32(candidate + 8) + 12) + 20);
                        position[1] = r_u32(r_u32(r_u32(candidate + 8) + 12) + 24);
                        position[2] = r_u32(r_u32(r_u32(candidate + 8) + 12) + 28);
                        position[1] = 0 - position[1];
                        sf_spatial_distance_native(origin, position, &distance);
                        if ((sint32)distance < 96)
                        {
                            damage = (local_event ? (sint16)(uint16)(uint32)local_event->subject : r_s16(event + 4));
                            body = r_u32(candidate + 24);
                            identity = r_s16(candidate + 2);
                            health = r_s16(body + 8);
                            sub_80069CB0(-1, damage, identity, health, 17);
                        }
                    }
                    count = r_s32(group);
                    ++index;
                } while ((sint32)index < count);
            }
            frame = r_u32(0x80116A88);
            identity = r_u16(actor + 2);
            if ((frame & 3) == ((uint32)identity & 3) || stationary)
            {
                for (index = 0; index < 4; ++index)
                    (void)r_u32(0x80010F24 + 4 * index);
                position[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
                position[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
                position[2] = r_u32(r_u32(r_u32(actor + 8) + 12) + 28);
                position[1] = 0 - position[1];
                sf_effect_trail_native(-1, position, 2048, stationary);
                if (stationary)
                {
                    if (r_u8(actor) & 2)
                        sub_8002BA08(actor, 0);
                    w_u8(actor, r_u8(actor) & 0xF7);
                    sub_80048A70(actor);
                    explosive[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
                    explosive[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
                    explosive[2] = r_u32(r_u32(r_u32(actor + 8) + 12) + 28);
                    explosive[1] = 0 - explosive[1];
                    // define the fourth word consumed by effect snapshots
                    explosive[3] = 0;
                    sf_actor_class_effect_native(-1, r_s16(actor + 2), explosive);
                    sf_effect_colour_native(-1, explosive, 4096, -1, 0, 10, 30);
                    damage_bits = (r_u32(0x8010C5F8) >> 6) & 0x3FF;
                    sf_area_damage_native(-1, explosive, damage_bits, 320, 320, 17, 1);
                    sf_task_enqueue_position_native(0, 5, 1, 0x8010B770, 0, explosive);
                    w_u8(actor + 35, r_u8(actor + 35) | 2);
                    sub_8006BC98(0, 1, actor, 0);
                    sub_8006BC98(0, 4, actor, 0);
                    sub_8002AFB4(actor);
                    return;
                }
            }
            goto schedule;
        case 20:
        case 21:
            if (r_s16(r_u32(actor + 24) + 8) <= 0)
                return;
            if (r_u8(actor) & 2)
                sub_8002BA08(actor, 0);
            if (type == 111)
            {
                flags = r_u8(actor) & 0xF7;
                model = r_u32(actor + 8);
                goto model_flags;
            }
            if (r_u8(actor) & 2)
                return;
            damage = (local_event ? (sint16)(uint16)(uint32)local_event->subject : r_s16(event + 4));
            body = r_u32(actor + 24);
            identity = r_s16(actor + 2);
            health = r_s16(body + 8);
            goto damage_actor;
        case 26:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health <= 0 || type != 94)
                return;
            damage = (local_event ? (sint16)(uint16)(uint32)local_event->subject : r_s16(event + 4));
            identity = r_s16(actor + 2);
            goto damage_actor;
        case 41:
            if (r_s16(r_u32(actor + 24) + 8) > 0 && type == 107)
            {
                flags = r_u8(actor) & 8;
                output = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
                w_u32(output, flags);
            }
            return;
        case 42:
            if (r_s16(r_u32(actor + 24) + 8) > 0)
            {
                if (type == 107)
                {
                    if ((restore ? sf_event_restore_read_native(restore, 0, 4) : r_u32((local_event ? (uint32)local_event->payload[0] : r_u32(event + 12)))))
                        w_u8(actor, r_u8(actor) | 8);
                    else if (r_u8(r_u32(actor + 8) + 10) & 8)
                    {
                        sub_8002BA08(actor, 0);
                        sub_800D8F60(r_u32(actor + 8));
                    }
                }
                return;
            }
            w_u8(actor + 1, r_u8(actor + 1) | 0x80);
            // fall through to the death-state update
        case 13:
            if (r_s16(r_u32(actor + 24) + 8) > 0)
                goto destroyed;
            flags = r_u8(actor);
            if (flags & 0x80)
                goto destroyed;
            if (type == 52)
            {
                if ((local_event ? local_event->kind : r_u16(event)) == 42)
                {
                    if (flags & 2)
                        sub_8002BA08(actor, 0);
                    flags = r_u8(actor) | 0x80;
                    model = r_u32(actor + 8);
                    goto model_flags;
                }
                if (flags & 2)
                    sub_8002BA08(actor, 0);
                if (!r_u32(actor + 4))
                {
                    model = r_u32(actor + 8);
                    w_u32(actor + 4, 1);
                    if (r_u8(model + 10) & 8)
                        sub_800D8F60(model);
                    if (r_u32(actor + 4))
                        w_u8(actor, r_u8(actor) | 0x80);
                    else
                    {
                        body = r_u32(actor + 24);
                        w_u16(body + 8, r_u16(body + 6));
                    }
                }
                return;
            }
            flags |= 0x80;
            w_u8(actor, (uint8)flags);
            if ((type != 109 || (local_event ? local_event->kind : r_u16(event)) != 13) && (flags & 2))
                sub_8002BA08(actor, 0);
            if (type == 107)
                w_u8(actor, r_u8(actor) & 0xF7);
            if (type != 109 || (local_event ? local_event->kind : r_u16(event)) == 42)
                goto destroyed;
            flags = r_u8(actor);
            if (flags & 8)
                return;
            w_u8(actor, (uint8)(flags | 8));
            sub_800489F8(actor);
            path_index = sub_80022994(actor);
            sf_path_position_native(actor, (uint32)path_index - 1, path_position);
            body = r_u32(actor + 12);
            w_u32(body + 300, path_position[1]);
            model = r_u32(actor + 8);
            flags = sub_800CFA20(model);
            w_u32(actor + 4, flags);
            sub_8006BC98(0, 0, actor, 0);
            sub_8006BC98(0, 4, actor, 0);
            sub_8002AF78(actor);
            goto schedule;
        default:
            return;
    }

damage_actor:
    sub_80069CB0(-1, damage, identity, health, 15);
    return;
model_flags:
    w_u8(actor, (uint8)flags);
    if (r_u8(model + 10) & 8)
        sub_800D8F60(model);
    return;
destroyed:
    w_u8(actor + 35, r_u8(actor + 35) | 2);
    return;
schedule:
    identity = r_s16(actor + 2);
    sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
}

void sub_8002C3E8(sint32 a1)
{
    FUNCTION_MARKER(0x8002C3E8, "SCUS_942.40");
    sf_event_8002C3E8_values(a1, NULL, NULL);
}

void sf_event_8002C3E8_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_event_8002C3E8_values(0, event, restore);
}
