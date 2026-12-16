#include "sniper.h"
#include "geometry.h"
#include "psx.h"
#include "game.h"
#include "grenade.h"
#include "camera.h"
#include "graphics.h"
#include "weapon.h"
#include "player.h"
#include "npc.h"
#include "collision.h"
#include "damage.h"

GRENADE_OBJECTS grenade_objects;

static uint32 projectile_fixed(uint32 value)
{
    if ((sint32)value < 0)
        return 0 - (uint32)((sint32)(0 - value) >> 12);
    return (uint32)((sint32)value >> 12);
}

static uint32 projectile_metric(const uint32 vector[3])
{
    uint32 x = vector[0], y = vector[1], z = vector[2], swap;
    if ((sint32)x < 0)
        x = 0 - x;
    if ((sint32)y < 0)
        y = 0 - y;
    if ((sint32)z < 0)
        z = 0 - z;
    if ((sint32)x < (sint32)y)
    {
        swap = x;
        x = y;
        y = swap;
    }
    if ((sint32)x < (sint32)z)
    {
        swap = x;
        x = z;
        z = swap;
    }
    return x + ((sint32)(y + z) >> 2);
}

static void projectile_body_add(GAME_OBJECT *actor, uint32 group, uint32 axis, uint32 delta)
{
    ACTOR_MOVEMENT *body = actor->movement;
    uint32 prev = body->translation.next[group].u[axis];
    body->translation.next[group].u[axis] = prev + delta;
}

static sint32 iWeaponGrenadeCB(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *body;
    CAMERA *camera;
    VIEW *view;
    VEC4 pos, vel, end;
    VEC3 predicted;
    VEC4 point;
    VEC3 n, total, proj, tangent, correction, nudge;
    uint32 age, kind, axis, vel_coord, accel_coord, normal_speed, total_speed, dot, damping, ratio, drag_scale, bounce_scale;
    GAME_OBJECT *other, *player_grenade;
    COLLISION_CANDIDATE *hit;
    VEC3 dir;
    sint32 thrower_id, hit_id;
    sint16 source_id;
    uint8 collision_status;
    FUNCTION_MARKER(0x80026808, "SCUS_942.40");
    camera = &game_camera;
    body = actor->movement;
    view = camera->view;
    for (axis = 0; axis < 4; ++axis)
    {
        pos.u[axis] = body->translation.cur[0].u[axis];
    }
    age = actor->flags[1];
    kind = actor->mode;
    actor->flags[1] = (uint8)(age + 1);
    if (age >= 61)
    {
        EGSDisplayDeleteAnim(view, actor->animation);
        body = actor->movement;
        player_grenade = grenade_objects.actors[0];
        for (axis = 0; axis < 4; ++axis)
        {
            pos.u[axis] = body->translation.cur[0].u[axis];
        }
        if (actor == player_grenade)
            thrower_id = player_actor_index;
        else
            thrower_id = grenade_objects.npc_thrower_identity;
        if (kind == 20)
            DamageGasCloud(thrower_id, &pos.xyz, 1);
        else
            DamageExplosion(thrower_id, &pos.xyz, 1);
        MovementRemoveGobj(actor);
        actor->flags[0] = 1;
        return 1;
    }
    body = actor->movement;
    for (axis = 0; axis < 4; ++axis)
    {
        vel.u[axis] = body->translation.next[1].u[axis];
    }
    for (axis = 0; axis < 3; ++axis)
    {
        predicted.u[axis] = pos.u[axis] + projectile_fixed(vel.u[axis]);
        dir.v[axis] = vel.u[axis];
    }
    GTEMath_VectorNormal(&dir, &dir);
    for (axis = 0; axis < 3; ++axis)
    {
        end.u[axis] = predicted.u[axis] + projectile_fixed(19 * (uint32)dir.v[axis]);
    }
    end.u[3] = 0;
    projectile_collision(&pos, &end, actor, &collision_status, &point, &n);
    if (pos.u[0] == end.u[0] && pos.u[1] == end.u[1] && pos.u[2] == end.u[2])
        goto finish;
    if (collision_results.window_count)
    {
        source_id = ((sint16)(uint16)player_actor_index);
        DamageGOBJ(source_id, source_id, collision_results.windows[0]->identity, 100, 0);
        goto finish;
    }
    if (collision_status)
        goto finish;
    hit = collision_results.sorted[0];
    other = NULL;
    hit_id = -1;
    if (hit && hit->category == 1)
        hit_id = (uint16)hit->proj.anim->sort_mode & 0x3FF;
    if (hit_id >= 0)
        other = level_object_at(hit_id)->actor;
    if (other && (uint32)other->runtime_flags[2] - 1 < 2 && (sint16)other->parameters->health != -1)
        goto finish;
    npcGrenadeLanded(actor != grenade_objects.actors[0]);
    for (axis = 0; axis < 3; ++axis)
    {
        correction.u[axis] = (point.u[axis] - predicted.u[axis]) << 12;
    }
    for (axis = 0; axis < 3; ++axis)
    {
        projectile_body_add(actor, 1, axis, correction.u[axis]);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        nudge.u[axis] = n.u[axis] << 4;
    }
    for (axis = 0; axis < 3; ++axis)
    {
        projectile_body_add(actor, 1, axis, nudge.u[axis]);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        body = actor->movement;
        vel_coord = body->translation.next[2].u[axis];
        accel_coord = body->translation.next[3].u[axis];
        total.u[axis] = vel_coord + accel_coord;
    }
    dot = EGSMathFIXMul((sint32)total.u[0], (sint32)n.u[0]);
    dot += EGSMathFIXMul((sint32)total.u[1], (sint32)n.u[1]);
    dot += EGSMathFIXMul((sint32)total.u[2], (sint32)n.u[2]);
    for (axis = 0; axis < 3; ++axis)
    {
        proj.u[axis] = EGSMathFIXMul((sint32)n.u[axis], (sint32)dot);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        tangent.u[axis] = total.u[axis] - proj.u[axis];
    }
    damping = actor->movement->collision_response.u[1];
    normal_speed = projectile_metric(proj.u);
    total_speed = projectile_metric(total.u);
    ratio = EGSMathFIXDiv((sint32)normal_speed, (sint32)(total_speed + 1));
    drag_scale = 0 - projectile_fixed(damping * ratio);
    for (axis = 0; axis < 3; ++axis)
    {
        tangent.u[axis] = EGSMathFIXMul((sint32)tangent.u[axis], (sint32)drag_scale);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        projectile_body_add(actor, 3, axis, tangent.u[axis]);
    }
    bounce_scale = 0 - actor->movement->collision_response.u[0] - 4096;
    for (axis = 0; axis < 3; ++axis)
    {
        proj.u[axis] = EGSMathFIXMul((sint32)proj.u[axis], (sint32)bounce_scale);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        projectile_body_add(actor, 3, axis, proj.u[axis]);
    }
    if (proj.u[0] + 52416 > 0x19980 || proj.u[1] + 52416 > 0x19980 || proj.u[2] + 52416 > 0x19980)
        SysPlaySong(1, 11, actor, 0);
    if (kind == 20)
        actor->flags[1] = 61;
finish:
    ParticleFuse(&pos);
    return EGSDisplayQueueInterrupt(&iWeaponGrenadeCB_timer, 1, (uintptr)actor);
}

const TIMER_CALLBACK iWeaponGrenadeCB_timer = {.kind = TIMER_CALLBACK_GAME_OBJECT, .function.game_object = iWeaponGrenadeCB};

static sint32 WeaponThrowGrenade(GAME_OBJECT *actor, GAME_OBJECT *target, sint32 loft, sint32 jitter, const VEC3 *point)
{
    FUNCTION_MARKER(0x80027584, "SCUS_942.40");
    VEC4 pos, dst, vel, actor_vel;
    MOVEMENT_RESET reset;
    GAME_OBJECT **slot = &grenade_objects.actors[0];
    GAME_OBJECT *grenade;
    FRAME *frame;
    ACTOR_MOVEMENT *body;
    const VEC4 *bounds;
    CAMERA *camera;
    VIEW *view;
    uint32 tilt_fixed, axis;
    VEC3 dir;
    sint32 tilt, yaw, status, random;
    SVECTOR euler;
    MATRIX matrix;
    if ((uint32)actor->identity != player_actor_index)
        slot = &grenade_objects.actors[1];
    frame = actor->animation->parts[8];
    grenade = *slot;
    pos.u[0] = frame->world.t[0];
    pos.u[1] = actor->animation->parts[8]->world.t[1];
    pos.u[2] = actor->animation->parts[8]->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    // define only the originally unproduced publication words
    pos.u[3] = 0;
    vel.u[3] = 0;
    if (target || point)
    {
        if (point)
        {
            dst.u[0] = point->u[0];
            dst.u[1] = point->u[1];
            dst.u[2] = point->u[2];
        }
        else
        {
            body = target->movement;
            bounds = body ? &body->bounds[0] : NULL;
            for (axis = 0; axis < 4; ++axis)
            {
                dst.u[axis] = bounds->u[axis];
            }
            if (jitter)
            {
                // shared randPSX yields 0..32767, excluding signed division overflow
                random = randPSX();
                dst.u[0] += (uint32)(random % jitter) - (uint32)(jitter >> 1);
                random = randPSX();
                dst.u[2] += (uint32)(random % jitter) - (uint32)(jitter >> 1);
            }
        }
        motion_ballistic_velocity(&pos.xyz, &dst.xyz, loft, -1024, &vel.xyz);
    }
    else
    {
        if (actor->character_animation->flags[0] & 0x02000000)
        {
            dir.v[0] = actor->animation->parts[0]->world.m[0][2];
            dir.v[1] = actor->animation->parts[0]->world.m[1][2];
            dir.v[2] = actor->animation->parts[0]->world.m[2][2];
            dir.v[0] = -dir.v[0];
            dir.v[2] = -dir.v[2];
        }
        else
        {
            dir.v[0] = actor->animation->frame->world.m[0][2];
            dir.v[1] = actor->animation->frame->world.m[1][2];
            dir.v[2] = actor->animation->frame->world.m[2][2];
            dir.v[1] = -dir.v[1];
        }
        yaw = ratan2(dir.v[0], dir.v[2]);
        tilt_fixed = (uint32)loft << 10;
        if ((sint32)tilt_fixed < 0)
            tilt = 0 - (uint32)((sint32)(0 - tilt_fixed) >> 12);
        else
            tilt = (sint32)tilt_fixed >> 12;
        euler.vx = (sint16)tilt;
        euler.vy = (sint16)yaw;
        euler.vz = 0;
        euler.pad = 0;
        RotMatrixYXZ(&euler, &matrix);
        matrix.m[0][1] = (sint16) - ((uint16)matrix.m[0][1]);
        matrix.m[1][0] = (sint16) - ((uint16)matrix.m[1][0]);
        matrix.m[1][2] = (sint16) - ((uint16)matrix.m[1][2]);
        matrix.m[2][1] = (sint16) - ((uint16)matrix.m[2][1]);
        dir.v[0] = matrix.m[0][2];
        dir.v[1] = matrix.m[1][2];
        dir.v[2] = matrix.m[2][2];
        vel.u[0] = EGSMathFIXMul(dir.v[0], 0x40000);
        vel.u[1] = EGSMathFIXMul(dir.v[1], 0x40000);
        vel.u[2] = EGSMathFIXMul(dir.v[2], 0x40000);
        body = actor->movement;
        for (axis = 0; axis < 4; ++axis)
        {
            actor_vel.u[axis] = body->translation.cur[2].u[axis];
        }
        for (axis = 0; axis < 3; ++axis)
        {
            vel.u[axis] += actor_vel.u[axis];
        }
    }
    reset.mode = 0;
    reset.matrix = NULL;
    MovementGobjReset(grenade, &reset);
    body = grenade->movement;
    for (axis = 0; axis < 4; ++axis)
    {
        body->translation.next[0].u[axis] = pos.u[axis];
    }
    body = grenade->movement;
    for (axis = 0; axis < 4; ++axis)
    {
        body->translation.next[2].u[axis] = vel.u[axis];
    }
    MovementAddGobj(grenade);
    camera = &game_camera;
    view = camera->view;
    grenade->flags[1] = 0;
    EGSDisplayAddAnim(view, grenade->animation);
    status = EGSDisplayQueueInterrupt(&iWeaponGrenadeCB_timer, 1, (uintptr)grenade);
    grenade->flags[0] = 0;
    return status;
}

void NPCThrowGrenade(GAME_OBJECT *actor)
{
    GAME_OBJECT *target;
    NPC_STATE *state;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 kind;
    uint32 weapon_flags;
    uint32 profile_offset;
    uint32 roll;
    sint32 id;
    FUNCTION_MARKER(0x8005BB74, "SCUS_942.40");
    state = actor->state;
    if (!grenade_objects.actors[1]->flags[0])
        return;
    if (state->fire_ticks)
        return;
    if (actor->character_animation->flags[0] & 0x01000000)
        return;
    if (NPCGetGrenadeLink(actor) < 0)
    {
        desc = level_object_at(actor->identity);
        kind = (uint8)desc->flags;
        if (kind)
        {
            if (kind == 19)
                goto restore;
        }
        else if ((desc->flags & 0x3000) == 0x1000)
            goto restore;
        desc = level_object_at(actor->identity);
        kind = (uint8)desc->flags;
        if (kind)
        {
            if (kind == 20)
                goto restore;
        }
        else
        {
            if ((desc->flags & 0x3000) == 0x2000)
                goto restore;
        }
        state->action_ticks = 0;
        return;
    restore:;
        uint32 weapon_kind = npc_saved_weapon_kind;
        level_object_set_flags(level_object_at(actor->identity), (uint8)weapon_kind, 0xFF);
        state->action_ticks = 0;
        return;
    }
    grenade_objects.npc_thrower_identity = actor->identity;
    state->attack_hold = 0;
    if ((sint32)(npc_grenade_target.u[1] - npc_position_cache.actor.u[1]) >= 640)
        npc_grenade_target.u[1] += 128;
    else
    {
        roll = randPSX();
        npc_grenade_target.u[0] = npc_position_cache.player.u[0] + (roll & 63) - 31;
        roll = randPSX();
        npc_grenade_target.u[2] = npc_position_cache.player.u[2] + (roll & 63) - 31;
    }
    target = grenade_objects.actors[1];
    desc = level_object_at(actor->identity);
    target->mode = (desc->flags & 0x3000) == 0x2000 ? 20 : 19;
    NPCPathDeltaToAction(actor, &npc_grenade_target, &state->action_dir.xyz);
    CASRequestAction(actor->identity, 59);
    state->shot_tick = scene_update_clock;
    NPCSetLOSFirstSeen(actor, 1);
    roll = randPSX();
    id = actor->identity;
    if ((uint32)id == player_actor_index)
        profile_offset = player_weapon_kind << 5;
    else
    {
        desc = level_object_at(id);
        kind = (uint8)desc->flags;
        profile_offset = kind << 5;
        if (!kind)
        {
            weapon_flags = desc->flags & 0x3000;
            profile_offset = weapon_flags == 0x1000 ? 608 : weapon_flags == 0x2000 ? 640 : 0;
        }
    }
    uint32 damage_flags = weapon_profile(profile_offset >> 5)->damage_flags;
    state->attack_hold = 0;
    state->fire_ticks = (uint8)((damage_flags >> 26 & 31) + ((roll & 31) + 20));
    return;
}

sint32 PlayerGrenadeCASAnimCB(sint16 id)
{
    FUNCTION_MARKER(0x80026608, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    uint32 now = scene_update_clock;
    GAME_OBJECT *target = NULL;
    const VEC3 *point = NULL;
    sint32 jitter = 0;
    sint32 loft = 1351;
    if ((uint32)id == player_actor_index)
    {
        TARGET_CONTROL *state;
        sint16 target_id;
        if (!grenade_objects.actors[0]->flags[0])
            return 0;
        state = actor->target;
        target_id = state->target_identity;
        if (target_id >= 0)
        {
            sint32 probability = (sint16)state->probability;
            if (probability > 100)
                probability = 100;
            target = level_object_from(objects, target_id)->actor;
            jitter = (100 - probability) / 10 * 32;
        }
        else
        {
            uint32 held = now - player_fire.fire_tick;
            if (held < 20)
                held = 20;
            if (held > 80)
                held = 80;
            jitter = held << 5;
        }
        if (player_aim.mode)
        {
            sint32 candidate;
            point = &SniperGetTarget(&candidate)->xyz;
        }
        loft = ((sint32)((now - player_fire.fire_tick) << 12)) / 120;
        if (loft < 655)
            loft = 655;
        if (loft > 3276)
            loft = 3276;
    }
    else
        point = &npc_grenade_target;
    return WeaponThrowGrenade(actor, target, loft, jitter, point);
}
