#include "game.h"
#include "text.h"
#include "player.h"
#include "weapon.h"
#include "sniper.h"
#include "damage.h"

SNIPER_AIM sniper_aim = {.headshot_message = 0xFFFF};

static void target_ray_vector_required(uint32 format, uint32 property)
{
    if (!format)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 8002FF6C: scalar camera property %03X used as vector\n", property));
        abort();
    }
}

sint32 SniperInit(void)
{
    FUNCTION_MARKER(0x8002F568, "SCUS_942.40");
    sniper_aim.headshot_message = 0xFFFF;
    player_aim.requests = 0;
    player_aim.mode = 0;
    player_aim.allowed = 1;
    return 1;
}

const VEC4 *SniperGetTarget(sint32 *out_idx)
{
    sint32 target_idx = -1, idx;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x8002FC5C, "SCUS_942.40");
    if (!out_idx)
        return &sniper_aim.point;
    if (sniper_aim.hit.category == 1)
    {
        idx = (uint16)sniper_aim.hit.proj.anim->sort_mode & 0x3FF;
        if (idx < ((sint32)level_metadata.object_count))
        {
            objects = level_object_table();
            actor = level_object_from(objects, idx)->actor;
            if (actor->runtime_flags[2] == 2 && sniper_aim.hit_mask)
                target_idx = idx;
        }
    }
    *out_idx = target_idx;
    return &sniper_aim.point;
}

static void SniperCheckHits(sint32 weapon)
{
    COLLISION_CANDIDATE *hit;
    uint32 category;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    CHARACTER_ANIMATION *anim;
    uint32 flags;
    uint32 hit_mask, message_id;
    uint16 message;
    sint32 count, idx = 0, id, health;
    FUNCTION_MARKER(0x8002FD18, "SCUS_942.40");
    count = collision_results.sorted_count;
    sniper_aim.hit_mask = 0;
    sniper_aim.hit_identity = 65535;
    sniper_aim.rejected_identity = 65535;
    if (count <= 0)
        return;
    for (;;)
    {
        hit = collision_results.sorted[(uint32)idx];
        id = -1;
        if (hit)
        {
            category = hit->category;
            if (category == 1)
            {
                id = (uint16)hit->proj.anim->sort_mode & 1023;
                category = hit->category;
            }
        }
        else
            category = hit->category;
        if (category != 2)
            collision_results.sel = hit;
        if (id == -1)
        {
            category = hit->category;
            ++idx;
            if (category != 2)
                return;
        }
        else
        {
            objects = level_object_table();
            actor = level_object_from(objects, id)->actor;
            if ((uint32)actor->runtime_flags[2] != 2)
                return;
            anim = actor->character_animation;
            anim->flags[0] &= 0xFFFF3FFF;
            hit_mask = HMDLOSLoop(actor->animation);
            if (hit_mask)
            {
                sniper_aim.hit_mask = hit_mask;
                sniper_aim.hit_identity = (uint16)id;
                if (hit_mask & 1)
                {
                    health = (sint16)actor->parameters->health;
                    if (health > 0 && player_aim.mode == 1 && weapon_profile(((uint32)weapon << 5) >> 5)->capacity && health != 32767)
                    {
                        message = sniper_aim.headshot_message;
                        if (message == 65535)
                        {
                            message_id = TextAddMarker((uint16)id, "Head Shot", 8, (TEXT_GLYPH_BUFFER){0});
                            sniper_aim.headshot_message = (uint16)message_id;
                        }
                        else
                            TextChangeStringDuration(message, 8);
                        anim = actor->character_animation;
                        anim->flags[0] |= 0x8000;
                    }
                }
                anim = actor->character_animation;
                anim->flags[0] |= 0x4000;
                return;
            }
            anim = actor->character_animation;
            flags = anim->flags[0];
            sniper_aim.rejected_identity = (uint16)id;
            anim->flags[0] = flags & 0xFFFF3FFF;
            ++idx;
        }
        if (idx >= count)
            return;
    }
}

static uint32 SniperCheckLOS(GAME_OBJECT *actor)
{
    VEC4 origin, dir, angles, angle_offset, hit_point, hit_normal;
    uint32 mode, weapon, format, message, i, count;
    COLLISION_CANDIDATE *hit;
    CAMERA *camera;
    sint32 hit_id;
    TARGET_RAY request;
    FUNCTION_MARKER(0x8002FF6C, "SCUS_942.40");
    mode = player_aim.mode;
    weapon = player_weapon_kind;
    request.origin = &origin;
    request.vector = &dir.xyz;
    request.actor = actor;
    request.excluded = NULL;
    request.include_marked = 0;
    request.exclusion_present = 0;
    request.len = 6400;
    request.miss = &sniper_aim.clear;
    request.pos = &sniper_aim.point;
    request.n = &sniper_aim.normal;
    request.metadata = 0;
    request.has_window = &sniper_aim.collection_hit;
    request.window = &sniper_aim.collection;
    if (mode - 2 < 2 || mode == 4)
    {
        camera = &game_camera;
        origin.u[0] = camera->view->frame->world.t[0];
        origin.u[1] = camera->view->frame->world.t[1];
        origin.u[2] = camera->view->frame->world.t[2];
        origin.u[1] = 0 - origin.u[1];
        dir.u[0] = camera->view->frame->world.m[0][2];
        dir.u[1] = camera->view->frame->world.m[1][2];
        dir.u[2] = camera->view->frame->world.m[2][2];
        dir.u[1] = 0 - dir.u[1];
        // define only the originally missing model-origin word
        origin.u[3] = 0;
        _LOSPointAlongDirection(&request);
    }
    else
    {
        camera = &game_camera;
        format = camera->channels[6].format;
        angles.u[0] = camera->channels[6].value.u[0];
        target_ray_vector_required(format, 0x94C);
        angles.u[1] = camera->channels[6].value.u[1];
        angles.u[2] = camera->channels[6].value.u[2];
        angles.u[3] = camera->channels[6].value.u[3];
        if (weapon - 19 < 2)
        {
            for (i = 0; i < 4; ++i)
            {
                dir.u[i] = angles.u[i];
            }
            CameraAccessFrameInfo(&game_camera, 0, 1, 1);
            camera = &game_camera;
            for (i = 0; i < 4; ++i)
            {
                origin.u[i] = camera->property.value.u[i];
            }
        }
        else
        {
            camera = &game_camera;
            format = camera->channels[7].format;
            angle_offset.u[0] = camera->channels[7].value.u[0];
            target_ray_vector_required(format, 0xA90);
            angle_offset.u[1] = camera->channels[7].value.u[1];
            angle_offset.u[2] = camera->channels[7].value.u[2];
            angle_offset.u[3] = camera->channels[7].value.u[3];
            dir.u[0] = angles.u[0] - angle_offset.u[0];
            dir.u[1] = angles.u[1] - angle_offset.u[1];
            camera = &game_camera;
            dir.u[2] = angles.u[2] - angle_offset.u[2];
            origin.u[0] = camera->view->frame->world.t[0];
            origin.u[1] = camera->view->frame->world.t[1];
            origin.u[2] = camera->view->frame->world.t[2];
            origin.u[1] = 0 - origin.u[1];
            origin.u[3] = 0;
        }
        _LOSPointAlongAngleDirectionYXZ(&request);
        AnimateGobjRequestAim(actor, &sniper_aim.point, 0, 0);
    }
    SniperCheckHits((sint32)weapon);
    message = sniper_aim.headshot_message;
    if (message != 65535)
    {
        if (!TextIsStringShowing(message))
            sniper_aim.headshot_message = 65535;
        else if ((sint16)sniper_aim.hit_identity == -1 || !(sniper_aim.hit_mask & 1))
        {
            TextRemoveString(sniper_aim.headshot_message);
            sniper_aim.headshot_message = 65535;
        }
    }
    hit = collision_results.sel;
    if (!hit)
        sniper_aim.clear = 1;
    else
    {
        hit_point.u[0] = hit->proj.pos.u[0];
        hit_point.u[1] = hit->proj.pos.u[1];
        hit_point.u[2] = hit->proj.pos.u[2];
        sniper_aim.point.u[0] = hit_point.u[0];
        sniper_aim.point.u[1] = hit_point.u[1];
        sniper_aim.point.u[2] = hit_point.u[2];
        sniper_aim.point.u[3] = hit->proj.pos.u[3];
        hit_normal.u[0] = hit->proj.n.u[0];
        hit_normal.u[1] = hit->proj.n.u[1];
        hit_normal.u[2] = hit->proj.n.u[2];
        sniper_aim.normal.u[0] = hit_normal.u[0];
        sniper_aim.normal.u[1] = hit_normal.u[1];
        sniper_aim.normal.u[2] = hit_normal.u[2];
        sniper_aim.normal.u[3] = hit->proj.n.u[3];
        if (sniper_aim.headshot_message != 65535 && sniper_aim.hit.category == 1)
        {
            hit_id = -1;
            if (hit->category == 1)
                hit_id = (uint16)hit->proj.anim->sort_mode & 1023;
            /* the original presence branch tests constant address 80119570 */
            if (sniper_aim.hit.category == 1)
            {
                if (hit_id != ((uint16)sniper_aim.hit.proj.anim->sort_mode & 1023))
                {
                    TextRemoveString(sniper_aim.headshot_message);
                    sniper_aim.headshot_message = 65535;
                }
            }
            else if (hit_id != -1)
            {
                TextRemoveString(sniper_aim.headshot_message);
                sniper_aim.headshot_message = 65535;
            }
        }
        sniper_aim.hit = *hit;
        /* actor membership has no polygon material */
        uint16 material = 0;
        if (collision_results.sel->category == 0)
            animation_res_file_read(collision_results.sel->src.prim.res, collision_results.sel->src.prim.offset + 2, &material, sizeof(material));
        sniper_aim.material = material & 63;
    }
    count = collision_results.window_count;
    for (i = 0; i < count; ++i)
    {
        sniper_aim.windows[i] = collision_results.windows[i];
    }
    count = collision_results.window_count;
    sniper_aim.window_count = count;
    return count;
}

sint32 SniperUpdate(void)
{
    uint32 idx;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint8 displayed;
    sint32 width;
    FUNCTION_MARKER(0x80030574, "SCUS_942.40");
    if (player_aim.mode)
    {
        idx = player_actor_index;
        objects = level_object_table();
        actor = level_object_from(objects, idx)->actor;
        SniperCheckLOS(actor);
    }
    displayed = player_aim.displayed;
    if (!displayed)
    {
        if (sniper_camera_rect.h && sniper_camera_rect.w)
        {
            player_aim.displayed = 1;
            return (sint32)CameraActivateAndDisplay(&sniper_camera, 1);
        }
        displayed = player_aim.displayed;
        if (!displayed)
            return displayed;
    }
    if (sniper_camera_rect.h)
    {
        width = sniper_camera_rect.w;
        if (width)
            return width;
    }
    sniper_camera.property.value.u[0] = 827;
    CameraAccessMoveInfo(&sniper_camera, 1, 8, 0);
    player_aim.displayed = 0;
    return (sint32)CameraActivateAndDisplay(&sniper_camera, 0);
}

uint32 SniperShoot(void)
{
    const TEXTURE_RESOURCE *tex;
    VEC4 origin;
    VEC3 target_pos, delta, hit_point, hit_normal;
    uint32 range;
    GAME_OBJECT *player;
    ACTOR_MOVEMENT *motion;
    GAME_OBJECT *target;
    WEAPON_HIT_CALLBACK on_hit;
    uint32 idx, count, damage_flags, target_z, base_damage, hit_mask;
    GAME_OBJECT **windows;
    GAME_OBJECT *window, *missed;
    GAME_OBJECT *source;
    TARGET_CONTROL *control;
    sint32 weapon, damage, source_id, target_id, hit_id, player_id, weapon_key, streak, material;
    sint16 sender, receiver, reason;
    FUNCTION_MARKER(0x80030684, "SCUS_942.40");
    motion = player_actor->movement;
    source = player_actor;
    origin.u[0] = motion->translation.cur[0].u[0];
    origin.u[1] = motion->translation.cur[0].u[1];
    origin.u[2] = motion->translation.cur[0].u[2];
    origin.u[3] = motion->translation.cur[0].u[3];
    control = source->target;
    weapon = player_weapon_kind;
    hit_point.u[0] = sniper_aim.point.u[0];
    hit_point.u[1] = sniper_aim.point.u[1];
    hit_point.u[2] = sniper_aim.point.u[2];
    control->hit_position.u[0] = hit_point.u[0];
    control->hit_position.u[1] = hit_point.u[1];
    control->hit_position.u[2] = hit_point.u[2];
    control->hit_position.u[3] = sniper_aim.point.u[3];
    control = player_actor->target;
    hit_normal.u[0] = sniper_aim.normal.u[0];
    hit_normal.u[1] = sniper_aim.normal.u[1];
    hit_normal.u[2] = sniper_aim.normal.u[2];
    control->hit_normal.u[0] = hit_normal.u[0];
    control->hit_normal.u[1] = hit_normal.u[1];
    control->hit_normal.u[2] = hit_normal.u[2];
    control->hit_normal.u[3] = sniper_aim.normal.u[3];
    damage = 0;
    count = sniper_aim.window_count;
    idx = 0;
    windows = sniper_aim.windows;
    while (idx < count)
    {
        window = *windows;
        ++windows;
        sender = ((sint16)(uint16)player_actor_index);
        damage_flags = weapon_profile((32 * (uint32)weapon) >> 5)->damage_flags;
        DamageGOBJ(sender, sender, window->identity, (sint16)(damage_flags >> 6 & 1023), 2194);
        count = sniper_aim.window_count;
        idx += 1;
    }
    if (weapon == 16)
        return ParticleGrenadeLauncher((sint32)player_actor_index, &sniper_aim.point.xyz);
    if (sniper_aim.clear)
    {
        player = player_actor;
        player->target->material = 25;
        ParticleTracer(player, &sniper_aim.point.xyz);
        goto miss;
    }
    if (weapon == 19)
        return DamageExplosion((sint32)player_actor_index, &sniper_aim.point.xyz, 1);
    if (weapon == 20)
        return DamageGasCloud(((sint32)player_actor_index), &sniper_aim.point.xyz, 1);
    if (sniper_aim.hit.category != 1)
    {
        delta.u[0] = origin.u[0] - sniper_aim.point.u[0];
        delta.u[1] = origin.u[1] - sniper_aim.point.u[1];
        material = sniper_aim.material;
        delta.u[2] = origin.u[2] - sniper_aim.point.u[2];
        if (!material)
            sniper_aim.material = (sint32)(sint16)default_hit_material;
        player = player_actor;
        material = sniper_aim.material;
        source_id = player_actor_index;
        player->target->material = (uint16)material;
        tex = BulletTextureGet(material);
        if (tex)
            EGSDisplayRegisterDamage(&sniper_aim.point.xyz, &sniper_aim.normal.xyz, &delta, tex, NULL, 0);
        DamageTerrain(source_id, &sniper_aim.point, 0, &delta, material);
        goto miss;
    }
    /* the original branch tests constant address 80119570 */
    hit_id = (uint16)sniper_aim.hit.proj.anim->sort_mode & 1023;
    target = level_object_at(hit_id)->actor;
    if (target->runtime_flags[2] == 2)
    {
        hit_mask = sniper_aim.hit_mask;
        if (hit_mask)
        {
            if ((sint16)target->parameters->health == 32767)
                damage = -(sint32)(weapon_profile((32 * (uint32)weapon) >> 5)->damage_flags >> 6 & 1023);
            else
            {
                on_hit = weapon_callbacks.hit;
                if (on_hit)
                {
                    on_hit(target->identity, (uint16)hit_mask);
                }
                hit_mask = sniper_aim.hit_mask;
                if (hit_mask & 1)
                    damage = weapon_profile((32 * (uint32)weapon) >> 5)->damage_flags >> 1 & 0x7FE0;
                else if (hit_mask & 0x6000)
                {
                    damage_flags = weapon_profile((32 * (uint32)weapon) >> 5)->damage_flags;
                    target_id = target->identity;
                    player_id = player_actor_index;
                    damage = damage_flags >> 6 & 1023;
                    if (target_id == player_id || level_object_at(target_id)->flags & 0x4000)
                        damage = -damage;
                }
                else if (hit_mask & 0x8000)
                    ParticleHitWall((sint32)player_actor_index, &sniper_aim.point, &sniper_aim.normal.xyz, 0xC0FFFF);
                else
                    damage = ((uint16)(weapon_profile((32 * (uint32)weapon) >> 5)->damage_flags >> 16)) & 1023;
            }
        }
        else
        {
            hit_id = (sint16)sniper_aim.hit_identity;
            if (hit_id >= 0)
            {
                missed = level_object_at(hit_id)->actor;
                source_id = player_actor_index;
                const VEC3 *sound_pos = &missed->movement->translation.cur[0].xyz;
                NPCSoundGobj(1, source_id, sound_pos, 480);
            }
        }
    }
    else
    {
        target_pos.u[0] = target->animation->frame->world.t[0];
        target_pos.u[1] = target->animation->frame->world.t[1];
        target_z = target->animation->frame->world.t[2];
        target_pos.u[1] = 0 - target_pos.u[1];
        target_pos.u[2] = target_z;
        EGSGeometry_GetFuzzyDistancePoint2Point(&origin.xyz, &target_pos, &range);
        if ((sint32)range < 961)
            damage = weapon_profile((32 * (uint32)weapon) >> 5)->damage_flags >> 6 & 1023;
        else
            damage = ((uint16)(weapon_profile((32 * (uint32)weapon) >> 5)->damage_flags >> 16)) & 1023;
    }
    weapon_key = (uint32)weapon << 5;
    if (!damage)
        return weapon_key;
    base_damage = weapon_profile((32 * (uint32)weapon) >> 5)->damage_flags >> 6 & 1023;
    if ((sint32)base_damage < damage)
    {
        sender = ((sint16)(uint16)player_actor_index);
        receiver = target->identity;
        reason = 89;
        damage = 32767;
    }
    else
    {
        reason = (sint16)GetMasterVolume(weapon);
        damage = (sint16)damage;
        sender = ((sint16)(uint16)player_actor_index);
        receiver = target->identity;
    }
    DamageGOBJ(sender, sender, receiver, (sint16)damage, reason);
    if (target->runtime_flags[2] != 2)
        return 2;
    streak = (sint32)player_fire.streak < 0 ? 1 : (sint32)(player_fire.streak + 1);
    player_fire.streak = streak;
    return streak;
miss:;
    streak = (sint32)player_fire.streak > 0 ? -1 : (sint32)(player_fire.streak - 1);
    player_fire.streak = streak;
    return streak;
}

static sint32 SniperToggleMode(uint32 disabled)
{
    FUNCTION_MARKER(0x8002FAFC, "SCUS_942.40");
    return SniperSetMode(disabled == 0);
}
