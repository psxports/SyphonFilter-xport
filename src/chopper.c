#include "common.h"
#include "level.h"
#include "voice.h"
#include "geometry.h"
#include "target.h"
#include "chopper.h"
#include "text.h"
#include "events.h"
#include "collision.h"
#include "damage.h"
#include "timer.h"

static const OBJECT_RESULT_CALLBACK chopper_bomb_callback;
#include "fog.h"
#include "player.h"
#include "weapon.h"
#include "game.h"
#include "object.h"

static const INTERACTION_TEXT_CALLBACK description_text;

static GAME_OBJECT *chopper_actor;
static NPC_STATE npc;

typedef struct
{
    FRAME *rotor;
    FRAME *tail;
    FRAME *light;
    FRAME *gun;
} CHOPPER_FRAMES;

static CHOPPER_FRAMES frames;
static VEC4 chopper_dir;
static const VEC4 zero = {
    .u = {0, 0, 0, 0}
};

enum
{
    CHOPPER_WAYPOINT_COUNT = 4,
    CHOPPER_HEALTH_THRESHOLD_COUNT = 4
};

typedef struct
{
    uint8 firing;
    uint8 deployed;
    uint8 lit;
    uint8 heavy_attack_seen;
    uint8 attack_seen;
    uint8 retry;
    uint8 ahead;
    uint8 orbit_started;
    uint8 waypoint_active;
    uint8 acquired;
    uint8 waiting;
    uint8 departing;
    uint8 tracking;
    uint8 close;
    uint8 objective_complete;
    uint8 shot;
    uint32 damage;
    uint32 phase;
    uint32 prev_phase;
    uint32 orbit_radius;
    uint32 base_height;
    uint32 firing_min_height;
    uint32 waypoint_height;
    uint32 patrol_height;
    uint32 climb_height;
    uint32 lower_mid_height;
    uint32 upper_height;
    uint32 far_distance;
    uint32 speed;
    uint32 depart_speed;
    uint32 turn_speed;
    uint32 min_speed;
    uint32 forward_speed;
    uint32 vertical_speed;
    uint32 max_health;
    uint32 activated;
    uint32 radar_slot;
    uint32 waypoint_count;
    uint32 waypoint;
    uint32 wait;
    uint32 song;
    uint32 mode;
    uint8 clockwise;
    uint8 restored;
    uint32 waypoints[CHOPPER_WAYPOINT_COUNT];
    sint32 health_thresholds[CHOPPER_HEALTH_THRESHOLD_COUNT];
} CHOPPER_CONTROLLER;

static CHOPPER_CONTROLLER chopper;

static const TIMER_CALLBACK tick_timer;
static const TIMER_CALLBACK briefing_timer;
static const TIMER_CALLBACK voice_timer;

void chopper_controller_reset(void)
{
    chopper = (CHOPPER_CONTROLLER){0};
}

typedef struct
{
    sint32 min_x, min_z;
    sint32 max_x, max_z;
} CHOPPER_ZONE;

typedef struct
{
    VEC4 pos;
    VEC4 player_pos;
    VEC4 saved_pos;
    CHOPPER_ZONE inner_zone, outer_zone;
} CHOPPER_MOTION;

static CHOPPER_MOTION chopper_motion;

uint32 chopper_generator_height(void)
{
    return chopper_motion.pos.u[1];
}

void chopper_motion_reset(void)
{
    chopper_motion = (CHOPPER_MOTION){0};
}

typedef struct
{
    VEC4 light_target;
    VEC4 gun_origin;
    VEC4 gun_target;
    VEC4 dir;
    VEC4 angles;
    VEC3 rotor_angles;
    VEC4 waypoint;
    VEC4 waypoint_dir;
    VEC3 tail_rotor_angles;
} CHOPPER_AIM;

static CHOPPER_AIM aiming;

void chopper_aim_reset(void)
{
    aiming = (CHOPPER_AIM){0};
}

static const TEXTURE_POINT tex_dst[1] = {
    {576, 256},
};

static const TEXTURE_POINT tex_frames[4] = {
    {592, 256},
    {608, 256},
    {624, 256},
    {576, 320},
};

static uint8 chopper_point_in_zone(const VEC3 *pos, const CHOPPER_ZONE *bounds);
static void chopper_rotate_direction(VEC3 *dir, const VEC3 *angles);
static sint32 chopper_shift_toward_zero(uint32 val, uint32 shift);
static uint32 chopper_wrap_angle(uint32 angle);
static uint32 orient(const VEC3 *target);
static uint32 intensify(void);
static uint32 calm(void);
static uint32 silence(void);
static uint32 deploy(void);
static uint32 tick(void);
static uint32 resume(void);
static uint32 restore(MISSION_OBJECTIVE_STATE *objectives);
static uint32 briefing(void);
static uint32 await_voice(void);
static uint32 hide(void);
static uint32 conceal(GAME_OBJECT *actor);
static uint32 generators(uint32 id);
static uint32 construct(uint32 id);
static uint32 configure(void);
static uint32 initialize(GAME_OBJECT *player);
static uint32 fly(uint8 *facing);
static uint32 aim(uint8 ahead);
static uint32 track(uint8 ahead, uint32 deployed);
static uint32 fire(void);
static uint32 shoot(uint32 enabled);
uintptr chopper_target(uint32 *phase_ret, uint8 *deployed_ret);
static uint32 retaliate(void);
static uint32 attack(uint32 activated);
static intptr effects(void);
static intptr emit(uint32 active);
static void override(sint16 id, sint16 context);
static uint32 mute(void);
static uint32 kill(sint16 id);
static const char *describe(void);
static uint32 iChopperLevelInit(void);

static uint8 chopper_point_in_zone(const VEC3 *pos, const CHOPPER_ZONE *bounds)
{
    if ((sint32)pos->u[0] < bounds->min_x || bounds->max_x < (sint32)pos->u[0] || (sint32)pos->u[2] < bounds->min_z || bounds->max_z < (sint32)pos->u[2])
        return 0;
    return 1;
}

static void chopper_rotate_direction(VEC3 *dir, const VEC3 *angles)
{
    MATRIX matrix;
    VECTOR src, dst;
    if (!dir->v[0] && !dir->v[1] && !dir->v[2])
        return;
    inverse_orientation_matrix(angles->u[0], angles->u[1], angles->u[2], &matrix);
    src.vx = dir->v[0];
    src.vy = dir->v[1];
    src.vz = dir->v[2];
    ApplyMatrixLV(&matrix, &src, &dst);
    dir->v[0] = dst.vx;
    dir->v[1] = dst.vy;
    dir->v[2] = dst.vz;
}

static sint32 chopper_shift_toward_zero(uint32 val, uint32 shift)
{
    if ((sint32)val >= 0)
        return (sint32)val >> shift;
    return (sint32)(0u - ((sint32)(0 - val) >> shift));
}

static uint32 chopper_wrap_angle(uint32 angle)
{
    if ((sint32)angle > 2048)
        return angle - 4096;
    if ((sint32)angle < -2048)
        return angle + 4096;
    return angle;
}

intptr CHOPPERObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8014A738, "FULL.CHOPPER.OVL");
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *motion;
    uint32 event_idx, owner_id, song, flags, damage_stage, disabled, stage_valid;
    const sint32 *thresholds;
    uint32 snapshot_x, snapshot_y, snapshot_z, saved_y, saved_z, restore_y, restore_z;
    uint32 pos_x, pos_y, pos_z, pos_w, flight_y, player_z, smoke_origin_z, smoke_x, smoke_y, smoke_z;
    VEC3 pos;
    sint32 identity, health, stage_idx;
    uint8 facing;
    event_idx = event->kind - 2;
    if (event_idx >= 41)
        return event_idx << 2;
    switch ((uint32)event->kind)
    {
        case 2:
            owner_id = event->owner;
            chopper.orbit_started = 0;
            chopper.restored = 0;
            return construct(owner_id);
        case 10:
            /* sf-chopper-event-unproduced-facing repair */
            facing = 255;
            fly(&facing);
            fire();
            disabled = chopper_actor->runtime_flags[3] & 2;
            if (disabled)
                return disabled;
            if (facing == 255)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: 8014A738: movement did not produce required facing\n"));
                abort();
            }
            aim(facing);
            if (chopper.prev_phase != chopper.phase)
            {
                if (chopper.phase == 1 && (chopper.prev_phase == 2744 || chopper.prev_phase == 4096))
                    retaliate();
                chopper.prev_phase = chopper.phase;
            }
            effects();
            if (chopper_actor->mode < 3)
                NPCRemoveDead();
            song = chopper.song;
            if (song != 0xFFFFFFFF)
                SysSetSongVolPan(0, song, chopper_actor, 127, -1);
            identity = chopper_actor->identity;
            return SysPostMessage(10, 4, identity, identity, 0, 0, 0, 0);
        case 13:
            actor = chopper_actor;
            health = (sint16)actor->parameters->health;
            damage_stage = 0;
            if (health > 0)
            {
                stage_idx = 3;
                thresholds = &chopper.health_thresholds[3];
                do
                {
                    if (health < *thresholds)
                    {
                        damage_stage = stage_idx;
                        break;
                    }
                    --stage_idx;
                    --thresholds;
                } while (stage_idx > 0);
                actor = chopper_actor;
                stage_valid = damage_stage < 3;
                if (actor->mode >= damage_stage)
                    return stage_valid;
                actor->mode = damage_stage;
                if (damage_stage >= 3)
                    flashlight_off(&chopper_flashlight);
                ParticleSmoke(&chopper_motion.pos.xyz, 4096, 1);
                smoke_x = EGSMathFIXMul((sint32)chopper_dir.u[0], 192);
                smoke_y = EGSMathFIXMul((sint32)chopper_dir.u[1], 192);
                smoke_z = EGSMathFIXMul((sint32)chopper_dir.u[2], 192);
                pos.u[0] = chopper_motion.pos.u[0] - smoke_x;
                smoke_origin_z = chopper_motion.pos.u[2];
                pos.u[1] = chopper_motion.pos.u[1] - smoke_y;
                pos.u[2] = smoke_origin_z - smoke_z;
                return (intptr)ParticleSmoke(&pos, 4096, 1);
            }
            flags = actor->flags[0];
            if (flags & 0x80)
                return flags | 0x80;
            actor->flags[0] = flags | 0x80;
            actor = chopper_actor;
            objectives = mission_objectives_active;
            actor->mode = 4;
            if (objectives)
            {
                if (!(objectives->objectives_active & 2))
                    LevelObjectiveAdd(1, -1, 0);
                objectives = mission_objectives_active;
                objectives->objectives_completed |= 2;
            }
            return LevelDoEOL(0);
        case 41:
            snapshot_y = chopper_motion.pos.u[1];
            snapshot_z = chopper_motion.pos.u[2];
            snapshot_x = chopper_motion.pos.u[0];
            saved_y = chopper_motion.pos.u[1];
            saved_z = chopper_motion.pos.u[2];
            chopper_motion.saved_pos.u[0] = chopper_motion.pos.u[0];
            chopper_motion.saved_pos.u[1] = saved_y;
            chopper_motion.saved_pos.u[2] = saved_z;
            chopper_motion.saved_pos.u[3] = chopper_motion.pos.u[3];
            XASSERT(snapshot);
            snapshot->pos.u[0] = (uint16)snapshot_x;
            snapshot->pos.u[1] = (uint16)snapshot_y;
            snapshot->pos.u[2] = (uint16)snapshot_z;
            return snapshot_z & 0xFFFF;
        case 42:
            XASSERT(snapshot);
            restore_y = (sint32)(sint16)snapshot->pos.u[1];
            restore_z = snapshot->pos.u[2];
            chopper_motion.pos.u[0] = ((sint32)(sint16)snapshot->pos.u[0]);
            chopper_motion.pos.u[1] = restore_y;
            chopper_motion.pos.u[2] = (sint32)(sint16)restore_z;
            actor = chopper_actor;
            saved_y = chopper_motion.pos.u[1];
            saved_z = chopper_motion.pos.u[2];
            chopper_motion.saved_pos.u[0] = chopper_motion.pos.u[0];
            chopper_motion.saved_pos.u[1] = saved_y;
            chopper_motion.saved_pos.u[2] = saved_z;
            chopper_motion.saved_pos.u[3] = chopper_motion.pos.u[3];
            motion = actor->movement;
            pos_x = chopper_motion.pos.u[0];
            pos_y = chopper_motion.pos.u[1];
            pos_z = chopper_motion.pos.u[2];
            pos_w = chopper_motion.pos.u[3];
            motion->translation.next[0].u[0] = pos_x;
            motion->translation.next[0].u[1] = pos_y;
            motion->translation.next[0].u[2] = pos_z;
            motion->translation.next[0].u[3] = pos_w;
            actor = player_actor;
            chopper_motion.player_pos.u[0] = actor->animation->frame->world.t[0];
            chopper_motion.player_pos.u[1] = actor->animation->frame->world.t[1];
            flight_y = chopper_motion.pos.u[1];
            player_z = actor->animation->frame->world.t[2];
            chopper_motion.player_pos.u[1] = 0 - chopper_motion.player_pos.u[1];
            pos.u[0] = chopper_motion.player_pos.u[0];
            chopper_motion.player_pos.u[2] = player_z;
            pos.u[1] = flight_y;
            pos.u[2] = player_z;
            orient(&pos);
            chopper.mode = 2;
            chopper.orbit_started = 1;
            chopper.restored = 1;
            return 1;
        default:
            return 0x8014AC54;
    }
}

static uint32 orient(const VEC3 *target)
{
    FUNCTION_MARKER(0x80146A78, "FULL.CHOPPER.OVL");
    MovementGobjLookAtPoint(chopper_actor, target, 0);
    chopper_dir.u[0] = target->u[0] - chopper_motion.pos.u[0];
    chopper_dir.u[1] = target->u[1] - chopper_motion.pos.u[1];
    chopper_dir.u[2] = target->u[2] - chopper_motion.pos.u[2];
    return GTEMath_VectorNormal(&chopper_dir.xyz, &chopper_dir.xyz);
}

static uint32 intensify(void)
{
    FUNCTION_MARKER(0x80146B0C, "FULL.CHOPPER.OVL");
    uint32 channel = chopper.song;
    if (channel == 19)
        return channel;
    chopper.song = 19;
    return SysPlaySong(0, 19, 0, 0);
}

static uint32 calm(void)
{
    FUNCTION_MARKER(0x80146B50, "FULL.CHOPPER.OVL");
    if (chopper.song != 19)
        return 19;
    chopper.song = 0xFFFFFFFF;
    return SysStopSong(0, 19);
}

static uint32 silence(void)
{
    FUNCTION_MARKER(0x80146B90, "FULL.CHOPPER.OVL");
    SysStopSong(0, 18);
    return calm();
}

static uint32 deploy(void)
{
    FUNCTION_MARKER(0x80146BBC, "FULL.CHOPPER.OVL");
    GAME_OBJECT *actor;
    ANIMATION *anim;
    ACTOR_MOVEMENT *motion;
    uint32 saved_y, saved_z, pos_x, pos_y, pos_z, pos_w, player_y, player_z, player_w;
    VEC3 target;
    flashlight_on(&chopper_flashlight);
    anim = chopper_actor->animation;
    anim->flags[0] &= 0xF7;
    actor = chopper_actor;
    saved_y = chopper_motion.saved_pos.u[1];
    saved_z = chopper_motion.saved_pos.u[2];
    chopper_motion.pos.u[0] = chopper_motion.saved_pos.u[0];
    chopper_motion.pos.u[1] = saved_y;
    chopper_motion.pos.u[2] = saved_z;
    chopper_motion.pos.u[3] = chopper_motion.saved_pos.u[3];
    motion = actor->movement;
    chopper.deployed = 1;
    pos_x = chopper_motion.pos.u[0];
    pos_y = chopper_motion.pos.u[1];
    pos_z = chopper_motion.pos.u[2];
    pos_w = chopper_motion.pos.u[3];
    motion->translation.next[0].u[0] = pos_x;
    motion->translation.next[0].u[1] = pos_y;
    motion->translation.next[0].u[2] = pos_z;
    motion->translation.next[0].u[3] = pos_w;
    motion = player_actor->movement;
    player_y = motion->translation.cur[0].u[1];
    player_z = motion->translation.cur[0].u[2];
    player_w = motion->translation.cur[0].u[3];
    chopper_motion.player_pos.u[0] = motion->translation.cur[0].u[0];
    chopper_motion.player_pos.u[1] = player_y;
    chopper_motion.player_pos.u[2] = player_z;
    chopper_motion.player_pos.u[3] = player_w;
    target.u[0] = chopper_motion.player_pos.u[0];
    target.u[1] = chopper_motion.pos.u[1];
    target.u[2] = chopper_motion.player_pos.u[2];
    orient(&target);
    chopper.mode = 2;
    chopper.orbit_started = 1;
    return 2;
}

static uint32 tick(void)
{
    FUNCTION_MARKER(0x80146CEC, "FULL.CHOPPER.OVL");
    sint16 id = chopper_actor->identity;
    return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

static const TIMER_CALLBACK tick_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = tick};

static uint32 resume(void)
{
    FUNCTION_MARKER(0x80146D30, "FULL.CHOPPER.OVL");
    return restore(mission_objectives_active);
}

static uint32 restore(MISSION_OBJECTIVE_STATE *objectives)
{
    FUNCTION_MARKER(0x80146D38, "FULL.CHOPPER.OVL");
    GAME_OBJECT *actor;
    uint32 reply;
    if (objectives && objectives->objectives_completed & 1)
    {
        deploy();
        SysPlaySong(0, 18, 0, 0);
    }
    else
        flashlight_off(&chopper_flashlight);
    actor = chopper_actor;
    actor->runtime_flags[3] &= 0xFD;
    actor = chopper_actor;
    actor->runtime_flags[3] |= 1;
    reply = CobjAddBulletCollisionBoxGobj(chopper_actor, 1, 0, 0);
    return SysExeTickQueueTimer(&tick_timer, 1, 0, reply);
}

static uint32 briefing(void)
{
    FUNCTION_MARKER(0x80146DF8, "FULL.CHOPPER.OVL");
    const MISSION_BRIEFING *cur;
    SysExeTickQueueTimer(&voice_timer, 0, 0, 0);
    cur = mission_briefing_active;
    chopper.objective_complete = 0;
    if (cur != &chopper_updated_briefing)
    {
        const char *text = mission_briefing_updated_text;
        uint16 message;
        mission_briefing_active = &chopper_updated_briefing;
        message = TextStatusMessage(text, 0);
        if (message != 0xFFFF)
            TextStringMakeNoise(message, 1);
    }
    return resume();
}

static const TIMER_CALLBACK briefing_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = briefing};

static uint32 await_voice(void)
{
    FUNCTION_MARKER(0x80146E7C, "FULL.CHOPPER.OVL");
    uint32 playing = (uint8)SysSoundIsXAPlaying();
    const MISSION_BRIEFING *cur;
    if (playing)
        return SysExeTickQueueTimer(&voice_timer, 20, 0, playing);
    SysExeTickQueueTimer(&briefing_timer, 0, 0, playing);
    cur = mission_briefing_active;
    chopper.objective_complete = 0;
    if (cur != &chopper_updated_briefing)
    {
        const char *text = mission_briefing_updated_text;
        uint16 message;
        mission_briefing_active = &chopper_updated_briefing;
        message = TextStatusMessage(text, 0);
        if (message != 0xFFFF)
            TextStringMakeNoise(message, 1);
    }
    return resume();
}

static const TIMER_CALLBACK voice_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = await_voice};

static uint32 hide(void)
{
    FUNCTION_MARKER(0x80146F2C, "FULL.CHOPPER.OVL");
    return conceal(chopper_actor);
}

static uint32 conceal(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80146F34, "FULL.CHOPPER.OVL");
    actor->runtime_flags[3] |= 2;
    actor = chopper_actor;
    actor->runtime_flags[3] &= 0xFE;
    return CobjRemoveBulletCollisionBoxGobj(chopper_actor);
}

static uint32 generators(uint32 id)
{
    FUNCTION_MARKER(0x80146F88, "FULL.CHOPPER.OVL");
    LEVEL_OBJECT_DESCRIPTOR *object = level_object_at(id);
    uint32 link_id = object->reference_id;
    uint32 spawned;
    NPCEnableGenerator(link_id);
    spawned = NPCCheckGenerators();
    NPCDisableGenerator(link_id);
    return (uint8)spawned;
}

static uint32 construct(uint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    TARGET_CONTROL *control;
    FRAME *tail, *rotor, *gun, *light;
    uint8 *points = NULL;
    uint32 radar_slot, speed, weapon_flags, rounds, tick;
    ANIMATION_MASTER *bounds_master;
    FUNCTION_MARKER(0x80146FEC, "FULL.CHOPPER.OVL");
    actor = level_object_at(id)->actor;
    chopper_actor = actor;
    actor->runtime_flags[2] = 8;
    LevelCreateGOBJ(chopper_actor->identity, 0);
    objects = level_object_table();
    actor = chopper_actor;
    actor->character_animation = NULL;
    actor = level_object_from(objects, id)->actor;
    chopper_actor = actor;
    actor->flags[1] &= 0x80;
    actor = chopper_actor;
    actor->flags[1] = actor->flags[1];
    anim = chopper_actor->animation;
    anim->flags[2] |= 0x20;
    actor = chopper_actor;
    master = actor->animation->master;
    master->flags |= 0x8000;
    actor->runtime_flags[1] = 255;
    anim = chopper_actor->animation;
    anim->flags[2] |= 0x40;
    actor = chopper_actor;
    points = 0;
    if (LevelGetPathInfo(actor->identity, &speed, &points))
        chopper.speed = speed;
    radar_slot = NPCAddGobjToRadar(chopper_actor->identity);
    actor = chopper_actor;
    chopper.radar_slot = radar_slot;
    TargetInitGobj(actor, npc_target_controls + radar_slot, 3);
    actor = chopper_actor;
    control = actor->target;
    control->enabled = 1;
    MovementGobjInit(actor, NULL, &chopper_motion.pos.xyz, &chopper_dir.xyz, 0);
    MovementAddGobj(chopper_actor);
    actor = chopper_actor;
    tail = (actor->animation)->parts[2];
    rotor = (actor->animation)->parts[1];
    gun = (actor->animation)->parts[4];
    light = (actor->animation)->parts[3];
    aiming.tail_rotor_angles.u[1] = 489;
    aiming.rotor_angles.u[0] = 0;
    aiming.rotor_angles.u[1] = 0;
    aiming.rotor_angles.u[2] = 0;
    aiming.tail_rotor_angles.u[0] = 0;
    aiming.tail_rotor_angles.u[2] = 0;
    actor->state = &npc;
    weapon_flags = weapon_profile(22)->flags;
    rounds = weapon_profile(22)->capacity;
    rounds *= (weapon_flags & 7) + 1;
    tick = game_update_clock;
    frames.tail = tail;
    frames.rotor = rotor;
    frames.gun = gun;
    frames.light = light;
    npc.shot_tick = tick;
    npc.rounds = rounds;
    bounds_master = actor->animation->master;
    /* sf-chopper-setup-bounds-part4-words repair */
    bounds_master->bounds[0].vx = (uint32)-224;
    bounds_master->bounds[0].vy = (uint32)-416;
    bounds_master->bounds[0].vz = (uint32)-1760;
    bounds_master->bounds[0].pad = 0;
    bounds_master->bounds[1].vx = 224;
    bounds_master->bounds[1].vy = 96;
    bounds_master->bounds[1].vz = 768;
    bounds_master->bounds[1].pad = 0;
    return 0;
}

static uint32 configure(void)
{
    FUNCTION_MARKER(0x801472E4, "FULL.CHOPPER.OVL");
    return initialize(player_actor);
}

static uint32 initialize(GAME_OBJECT *player)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *motion;
    ANIMATION *anim;
    OBJECT_PARAMETERS *params;
    uint32 spawn_y, spawn_z, player_z, player_y, speed, move_x, move_y, move_z, pos_w, light_y, gun_y, gun_z;
    uint32 dir_x, gun_dx, gun_dy, gun_dz, yaw;
    sint32 health, i, distance;
    FUNCTION_MARKER(0x801472EC, "FULL.CHOPPER.OVL");
    chopper_motion.player_pos.u[0] = player->animation->frame->world.t[0];
    chopper_motion.player_pos.u[1] = player->animation->frame->world.t[1];
    actor = chopper_actor;
    player_z = player->animation->frame->world.t[2];
    chopper_motion.player_pos.u[1] = 0 - chopper_motion.player_pos.u[1];
    chopper_motion.player_pos.u[2] = player_z;
    object = level_object_at(actor->identity);
    spawn_y = object->frame.world.t[1];
    spawn_z = object->frame.world.t[2];
    if (!chopper.restored)
    {
        actor = chopper_actor;
        chopper_motion.pos.u[0] = object->frame.world.t[0];
        chopper_motion.pos.u[1] = spawn_y;
        chopper_motion.pos.u[2] = spawn_z;
        /* sf-chopper-setup-position-w repair */
        chopper_motion.pos.u[3] = 0;
        object = level_object_at(actor->identity);
        chopper_dir.u[0] = object->frame.world.m[0][2];
        chopper_dir.u[1] = object->frame.world.m[1][2];
        chopper_dir.u[2] = object->frame.world.m[2][2];
    }
    actor = chopper_actor;
    actor->mode = 0;
    params = actor->parameters;
    params->capacity = 4000;
    health = (sint16)params->capacity;
    params->health = 4000;
    chopper.max_health = health;
    chopper.health_thresholds[0] = health;
    for (i = 3; i > 0; --i)
    {
        chopper.health_thresholds[(uint32)i] = health * (4 - i) / 4;
    }
    speed = chopper.speed;
    chopper.far_distance = 7488;
    chopper.patrol_height = spawn_y - 2880;
    chopper.upper_height = spawn_y - 720;
    chopper.climb_height = spawn_y - 1440;
    chopper.lower_mid_height = spawn_y - 2160;
    chopper.base_height = spawn_y;
    chopper.firing_min_height = spawn_y - 1664;
    chopper.min_speed = (sint32)speed >> 4;
    chopper.waypoint_height = spawn_y + 60;
    actor = chopper_actor;
    chopper.turn_speed = (sint32)speed >> 1;
    motion = actor->movement;
    chopper.depart_speed = (uint32)((sint32)speed >> 1) - (uint32)((sint32)speed >> 3);
    motion->path_speed = speed;
    InterfaceSetRadarWorldRadius(335);
    if (!chopper.restored)
    {
        if (chopper.mode == 2)
        {
            actor = chopper_actor;
            chopper_motion.pos.u[1] = chopper.patrol_height;
            anim = actor->animation;
            anim->flags[0] |= 8;
        }
        else
        {
            EGSGeometryINT_GetDistancePointToPoint(&chopper_motion.pos.xyz, &chopper_motion.player_pos.xyz, &distance);
            chopper_motion.pos.u[1] = chopper.base_height + distance / 5;
        }
        motion = chopper_actor->movement;
        move_x = chopper_motion.pos.u[0];
        move_y = chopper_motion.pos.u[1];
        move_z = chopper_motion.pos.u[2];
        motion->translation.next[0].u[0] = move_x;
        motion->translation.next[0].u[1] = move_y;
        motion->translation.next[0].u[2] = move_z;
        pos_w = chopper_motion.pos.u[3];
        motion->translation.next[0].u[3] = pos_w;
    }
    motion = chopper_actor->movement;
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&chopper_dir.xyz, &motion->rotation.next[0].u[0]);
    yaw = ratan2((sint32)chopper_dir.u[0], (sint32)chopper_dir.u[2]);
    actor = chopper_actor;
    motion = actor->movement;
    motion->rotation.next[0].u[1] = yaw;
    motion = actor->movement;
    motion->rotation.next[0].u[2] = 0;
    dir_x = aiming.dir.u[0];
    player_y = chopper_motion.player_pos.u[1];
    light_y = chopper_motion.pos.u[1];
    aiming.light_target.u[0] = chopper_motion.pos.u[0];
    aiming.light_target.u[1] = light_y;
    pos_w = chopper_motion.pos.u[3];
    aiming.light_target.u[2] = chopper_motion.pos.u[2];
    aiming.light_target.u[3] = pos_w;
    aiming.light_target.u[1] = player_y;
    gun_dx = EGSMathFIXMul((sint32)dir_x, 6400);
    gun_dy = EGSMathFIXMul((sint32)aiming.dir.u[1], 6400);
    gun_dz = EGSMathFIXMul((sint32)aiming.dir.u[2], 6400);
    gun_y = aiming.gun_origin.u[1];
    aiming.gun_target.u[0] = aiming.gun_origin.u[0] + gun_dx;
    gun_z = aiming.gun_origin.u[2];
    aiming.gun_target.u[1] = gun_y + gun_dy;
    actor = chopper_actor;
    aiming.gun_target.u[2] = gun_z + gun_dz;
    level_object_set_flags(level_object_at(actor->identity), 22, 0xFF);
    WeaponReplace(chopper_actor);
    frame_update_hierarchy(chopper_actor->animation->frame);
    flashlight_init(&chopper_flashlight);
    flashlight_set_params(&chopper_flashlight, 150, 12, 6);
    FRAME *light_frame = frames.light;
    chopper_flashlight.threshold = 40;
    flashlight_set_matrix(&chopper_flashlight, &light_frame->world, 0);
    if (!mission_objectives_active || !(mission_objectives_active->objectives_completed & 1))
        return resume();
    SysExeTickQueueTimer(&briefing_timer, 120, 0, 0);
    chopper.objective_complete = 1;
    return 1;
}

static uint32 fly(uint8 *facing)
{
    VEC4 angles, angular_accel, forward, prev_pos;
    VEC3 waypoint_pos, center, orbit_angles;
    VEC3 dir;
    VEC3 rot_step, orbit_pos, light_pos, delta;
    GAME_OBJECT *actor;
    GAME_OBJECT *player;
    ACTOR_MOVEMENT *motion;
    FRAME *frame;
    ANIMATION *anim;
    LEVEL_OBJECT_DESCRIPTOR *object;
    LEVEL_OBJECT_TABLE objects;
    const uint32 *waypoints;
    uint32 selected_id;
    uint32 player_x, player_y, player_z, pos_x, pos_y, pos_z, pos_w;
    uint32 dir_y, dir_z, forward_y, gun_y, gun_z, light_y;
    uint32 object_id, waypoint_count, waypoint_x, waypoint_y, waypoint_z;
    uint32 waypoint_dir_y, waypoint_dir_z, waypoint_dir_w;
    uint32 orbit_roll, activated, yaw, yaw_error, wait_ticks;
    uint32 next_speed, speed_limit, altitude, height, height_limit, climb_speed, center_y;
    uint32 dx, dy, dz;
    sint32 wait_roll;
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 candidate_id, raw_distance;
    sint32 distance, nearest, runner_up, idx, speed, target_pitch;
    uint8 ahead, far, acquiring, departing, was_deployed, was_lit, deployed, lit;
    /* sf-chopper-motion-private-output-initialization repair */
    uint8 inner = 0, outer = 0, delta_produced = 0;
    FUNCTION_MARKER(0x80147858, "FULL.CHOPPER.OVL");
    angles.u[0] = zero.u[0];
    angles.u[1] = zero.u[1];
    angles.u[2] = zero.u[2];
    angles.u[3] = zero.u[3];
    angular_accel.u[0] = zero.u[0];
    angular_accel.u[1] = zero.u[1];
    angular_accel.u[2] = zero.u[2];
    angular_accel.u[3] = zero.u[3];
    player = player_actor;
    npc.awareness = 0;
    chopper.phase = 1;
    motion = player->movement;
    actor = chopper_actor;
    player_y = motion->translation.cur[0].u[1];
    player_z = motion->translation.cur[0].u[2];
    chopper_motion.player_pos.u[0] = motion->translation.cur[0].u[0];
    chopper_motion.player_pos.u[1] = player_y;
    chopper_motion.player_pos.u[2] = player_z;
    chopper_motion.player_pos.u[3] = motion->translation.cur[0].u[3];
    motion = actor->movement;
    actor = chopper_actor;
    pos_y = motion->translation.cur[0].u[1];
    pos_z = motion->translation.cur[0].u[2];
    chopper_motion.pos.u[0] = motion->translation.cur[0].u[0];
    chopper_motion.pos.u[1] = pos_y;
    chopper_motion.pos.u[2] = pos_z;
    chopper_motion.pos.u[3] = motion->translation.cur[0].u[3];
    chopper_dir.u[0] = actor->animation->frame->world.m[0][2];
    dir_y = actor->animation->frame->world.m[1][2];
    chopper_dir.u[1] = dir_y;
    dir_z = actor->animation->frame->world.m[2][2];
    chopper_dir.u[1] = 0 - dir_y;
    chopper_dir.u[2] = dir_z;
    rot_step.u[0] = chopper_shift_toward_zero(actor->movement->rotation.next[1].u[0], 12);
    rot_step.u[1] = chopper_shift_toward_zero(chopper_actor->movement->rotation.next[1].u[1], 12);
    rot_step.u[2] = chopper_shift_toward_zero(chopper_actor->movement->rotation.next[1].u[2], 12);
    for (idx = 0; idx < 3; ++idx)
    {
        motion = chopper_actor->movement;
        angles.u[idx] = chopper_wrap_angle(motion->rotation.next[0].u[(uint32)idx] + rot_step.u[idx]);
    }
    frame = frames.gun;
    aiming.gun_origin.u[0] = frame->world.t[0];
    gun_y = frame->world.t[1];
    aiming.gun_origin.u[1] = gun_y;
    gun_z = frame->world.t[2];
    aiming.gun_origin.u[1] = 0 - gun_y;
    aiming.gun_origin.u[2] = gun_z;
    EGSGeometry_GetFuzzyXZDistancePoint2Point(&chopper_motion.pos.xyz, &chopper_motion.player_pos.xyz, &raw_distance);
    distance = raw_distance;
    far = (sint32)chopper.far_distance < distance;
    ahead = (sint32)((chopper_motion.player_pos.u[0] - chopper_motion.pos.u[0]) * chopper_dir.u[0] + (chopper_motion.player_pos.u[2] - chopper_motion.pos.u[2]) * chopper_dir.u[2]) >= 0;
    if (chopper.ahead != ahead)
    {
        if (ahead)
        {
            if (!chopper.waypoint_active && chopper.mode == 1)
            {
                runner_up = 0x7FFFFFFF;
                nearest = 0x7FFFFFFF;
                selected_id = chopper.waypoints[0];
                waypoint_count = chopper.waypoint_count;
                chopper.waypoint_active = 1;
                chopper.acquired = 0;
                chopper.waiting = 0;
                chopper.departing = 0;
                chopper.wait = 0;
                idx = 0;
                waypoints = chopper.waypoints;
                if ((sint32)waypoint_count > 0)
                {
                    do
                    {
                        object_id = (sint32)(sint16)(uint16)*waypoints;
                        candidate_id = *waypoints;
                        object = level_object_at(object_id);
                        waypoint_pos.u[0] = object->frame.world.t[0];
                        waypoint_pos.u[1] = object->frame.world.t[1];
                        waypoint_pos.u[2] = object->frame.world.t[2];
                        EGSGeometry_GetFuzzyXZDistancePoint2Point(&waypoint_pos, &chopper_motion.pos.xyz, &raw_distance);
                        distance = raw_distance;
                        if (distance < nearest)
                        {
                            selected_id = candidate_id;
                            runner_up = nearest;
                            nearest = distance;
                        }
                        else if (distance < runner_up)
                            runner_up = distance;
                        waypoint_count = chopper.waypoint_count;
                        idx = (uint32)idx + 1;
                        ++waypoints;
                    } while (idx < (sint32)waypoint_count);
                }
                object = level_object_at((uint32)(sint32)(sint16)selected_id);
                aiming.waypoint.u[0] = object->frame.world.t[0];
                aiming.waypoint.u[1] = object->frame.world.t[1];
                aiming.waypoint.u[2] = object->frame.world.t[2];
                aiming.waypoint_dir.u[0] = object->frame.world.m[0][2];
                aiming.waypoint_dir.u[1] = object->frame.world.m[1][2];
                waypoint_dir_z = object->frame.world.m[2][2];
                aiming.waypoint.u[1] = chopper.patrol_height;
                aiming.waypoint_dir.u[2] = waypoint_dir_z;
                orient(&aiming.waypoint.xyz);
                objects = level_object_table();
                chopper.waypoint = level_object_from(objects, selected_id)->reference_id;
            }
            else if (!chopper.orbit_started && chopper.mode == 2)
            {
                actor = chopper_actor;
                actor->flags[1] &= 0x80;
                actor = chopper_actor;
                actor->flags[1] |= 0x5A;
                chopper.orbit_started = 1;
                orbit_roll = randPSX();
                activated = chopper.activated;
                chopper.clockwise = orbit_roll & 1;
                chopper.orbit_radius = distance;
                chopper.tracking = activated != 0;
            }
        }
        chopper.ahead = ahead;
    }
    acquiring = 0;
    if (chopper.waypoint_active)
        acquiring = !chopper.acquired;
    departing = 0;
    if (chopper.tracking)
        departing = chopper.mode == 1;
    if (!(chopper_actor->flags[1] & 0x7F))
    {
        angular_accel.u[1] = 0;
        if (!ahead && !far || acquiring)
            goto bank_rate;
        npc.awareness = 1;
        chopper.phase = ahead && !far ? 2744 : 1351;
        if (chopper.waypoint_active)
            goto bank_rate;
        if (chopper.song == 19)
        {
            if (chopper.phase == 1351)
                calm();
        }
        else if (chopper.deployed && chopper.phase == 2744 && !chopper.mode)
            intensify();
        player_z = chopper_motion.player_pos.u[2];
        pos_z = chopper_motion.pos.u[2];
        pos_y = chopper_motion.pos.u[1];
        player_y = chopper_motion.player_pos.u[1];
        dir.v[0] = chopper_motion.player_pos.u[0] - chopper_motion.pos.u[0];
        dir.v[2] = player_z - pos_z;
        dir.v[1] = player_y - pos_y;
        yaw = ratan2(dir.v[0], dir.v[2]);
        yaw_error = chopper_wrap_angle(yaw - angles.u[1]);
        angular_accel.u[1] = chopper_shift_toward_zero(yaw_error << 12, 3);
        if ((sint32)angular_accel.u[1] > 233016)
            angular_accel.u[1] = 233016;
        else if ((sint32)angular_accel.u[1] < -233016)
            angular_accel.u[1] = -233016;
    bank_rate:;
        angular_accel.u[2] = chopper_shift_toward_zero(((0 - angular_accel.u[1]) << 3) - (angles.u[2] << 12), 3);
    }
    prev_pos.u[0] = chopper_motion.pos.u[0];
    prev_pos.u[1] = chopper_motion.pos.u[1];
    prev_pos.u[2] = chopper_motion.pos.u[2];
    prev_pos.u[3] = chopper_motion.pos.u[3];
    forward_y = chopper_dir.u[1];
    forward.u[0] = chopper_dir.u[0];
    forward.u[1] = chopper_dir.u[1];
    forward.u[2] = chopper_dir.u[2];
    forward.u[3] = chopper_dir.u[3];
    if (forward_y)
    {
        chopper_dir.u[1] = 0;
        GTEMath_VectorNormal(&chopper_dir.xyz, &chopper_dir.xyz);
    }
    if (!chopper.mode)
    {
        delta.u[0] = EGSMathFIXMul((sint32)chopper_dir.u[0], (sint32)chopper.speed);
        delta.u[1] = EGSMathFIXMul((sint32)chopper_dir.u[1], (sint32)chopper.speed);
        delta.u[2] = EGSMathFIXMul((sint32)chopper_dir.u[2], (sint32)chopper.speed);
        delta_produced = 1;
        goto integrate;
    }
    if (far)
    {
        speed = chopper.speed;
        outer = 0;
        inner = 0;
        chopper.forward_speed = chopper.min_speed;
        goto move;
    }
    if (acquiring)
        goto full_speed;
    inner = chopper_point_in_zone(&chopper_motion.pos.xyz, &chopper_motion.inner_zone);
    if (!ahead)
    {
        next_speed = chopper.speed;
        outer = 0;
        goto publish_speed;
    }
    if (inner)
    {
        outer = 0;
        if (!departing)
            goto full_speed;
        if (chopper.waiting && !chopper.wait)
        {
            next_speed = chopper.forward_speed;
            if ((sint32)next_speed >= 3)
            {
                next_speed -= 2;
                chopper.forward_speed = next_speed;
                if ((sint32)next_speed < 2)
                    chopper.forward_speed = 2;
            }
        }
        else if (chopper.departing)
        {
            next_speed = chopper.forward_speed;
            speed_limit = chopper.depart_speed;
            next_speed += 10;
            chopper.forward_speed = next_speed;
            if ((sint32)next_speed >= (sint32)speed_limit)
                chopper.tracking = 0;
            speed_limit = chopper.speed;
            if ((sint32)next_speed >= (sint32)speed_limit)
                chopper.forward_speed = speed_limit;
        }
        goto cached_speed;
    }
    outer = departing ? 1 : chopper_point_in_zone(&chopper_motion.pos.xyz, &chopper_motion.outer_zone);
    if (!outer)
    {
        speed = chopper.speed;
        chopper.forward_speed = 0;
        goto move;
    }
    if ((sint32)chopper.upper_height < (sint32)chopper_motion.pos.u[1])
    {
        speed_limit = departing ? chopper.turn_speed : chopper.speed;
        next_speed = chopper.forward_speed + 2;
        chopper.forward_speed = next_speed;
        if ((sint32)speed_limit < (sint32)next_speed)
            chopper.forward_speed = speed_limit;
    }
cached_speed:
    speed = chopper.forward_speed;
    goto move;
full_speed:
    next_speed = chopper.speed;
publish_speed:
    speed = next_speed;
    chopper.forward_speed = next_speed;
move:
    if (chopper_actor->flags[1] & 0x7F)
        goto orbit;
    if (!acquiring && (!chopper.waiting || !inner))
    {
        delta.u[0] = EGSMathFIXMul((sint32)chopper_dir.u[0], speed);
        delta.u[1] = EGSMathFIXMul((sint32)chopper_dir.u[1], speed);
        delta.u[2] = EGSMathFIXMul((sint32)chopper_dir.u[2], speed);
        delta_produced = 1;
        goto integrate;
    }
    if (speed)
    {
        orient(&aiming.waypoint.xyz);
        EGSGeometry_GetFuzzyXZDistancePoint2Point(&aiming.waypoint.xyz, &chopper_motion.pos.xyz, &raw_distance);
        distance = raw_distance;
    }
    else
        distance = 0;
    if (speed < distance)
    {
        delta.u[0] = EGSMathFIXMul((sint32)chopper_dir.u[0], speed);
        delta.u[1] = EGSMathFIXMul((sint32)chopper_dir.u[1], speed);
        delta.u[2] = EGSMathFIXMul((sint32)chopper_dir.u[2], speed);
        delta_produced = 1;
        goto restore_heading;
    }
    if (acquiring)
    {
        waypoint_dir_y = aiming.waypoint_dir.u[1];
        waypoint_dir_z = aiming.waypoint_dir.u[2];
        chopper_dir.u[0] = aiming.waypoint_dir.u[0];
        chopper_dir.u[1] = waypoint_dir_y;
        chopper_dir.u[2] = waypoint_dir_z;
        chopper_dir.u[3] = aiming.waypoint_dir.u[3];
        waypoint_x = aiming.waypoint.u[0];
        pos_x = chopper_motion.pos.u[0];
        waypoint_y = aiming.waypoint.u[1];
        pos_y = chopper_motion.pos.u[1];
        chopper.forward_speed = 0;
        chopper.departing = 0;
        chopper.wait = 0;
        delta.u[0] = waypoint_x - pos_x;
        waypoint_z = aiming.waypoint.u[2];
        pos_z = chopper_motion.pos.u[2];
        actor = chopper_actor;
        delta.u[1] = waypoint_y - pos_y;
        delta.u[2] = waypoint_z - pos_z;
        delta_produced = 1;
        motion = actor->movement;
        chopper.acquired = 1;
        chopper.waiting = 1;
        chopper.tracking = 1;
        EGSGeometryFIX_VectorGetAngleFromXZPlane(&chopper_dir.xyz, &motion->rotation.next[0].u[0]);
        yaw = ratan2((sint32)chopper_dir.u[0], (sint32)chopper_dir.u[2]);
        actor = chopper_actor;
        motion = actor->movement;
        motion->rotation.next[0].u[1] = yaw;
        motion = actor->movement;
        object_id = (uint32)(sint16)(uint16)chopper.waypoint;
        motion->rotation.next[0].u[2] = 0;
        object = level_object_at(object_id);
        aiming.waypoint.u[0] = object->frame.world.t[0];
        aiming.waypoint.u[1] = object->frame.world.t[1];
        waypoint_z = object->frame.world.t[2];
        aiming.waypoint.u[1] = chopper.waypoint_height;
        aiming.waypoint.u[2] = waypoint_z;
        orient(&aiming.waypoint.xyz);
        goto restore_heading;
    }
    if (!chopper.waiting)
        goto restore_heading;
    if (chopper.forward_speed)
    {
        object_id = chopper.waypoint;
        chopper.forward_speed = 0;
        if ((uint8)generators(object_id))
        {
            wait_roll = randPSX();
            chopper.wait = 40 * (wait_roll % 2 + 1);
            chopper.retry = 1;
        }
        else
            chopper.wait = 1;
        pos_y = chopper_motion.pos.u[1];
        pos_z = chopper_motion.pos.u[2];
        delta.u[0] = aiming.waypoint.u[0] - chopper_motion.pos.u[0];
        delta.u[2] = aiming.waypoint.u[2] - pos_z;
        delta.u[1] = aiming.waypoint.u[1] - pos_y;
        delta_produced = 1;
    }
    else
    {
        wait_ticks = chopper.wait;
        delta.u[0] = 0;
        delta.u[1] = 0;
        delta.u[2] = 0;
        delta_produced = 1;
        wait_ticks -= 1;
        chopper.wait = wait_ticks;
        if (wait_ticks)
        {
            if ((sint32)wait_ticks % 40 == 0 && !(uint8)generators(chopper.waypoint))
                chopper.wait = 1;
            goto restore_heading;
        }
        chopper.waiting = 0;
        chopper.departing = 1;
        intensify();
    }
restore_heading:
    if (acquiring)
        angular_accel.u[1] = 0;
    else if (chopper.waiting || chopper.departing)
    {
        actor = chopper_actor;
        waypoint_dir_y = aiming.waypoint_dir.u[1];
        chopper_dir.u[0] = aiming.waypoint_dir.u[0];
        chopper_dir.u[1] = waypoint_dir_y;
        waypoint_dir_w = aiming.waypoint_dir.u[3];
        chopper_dir.u[2] = aiming.waypoint_dir.u[2];
        chopper_dir.u[3] = waypoint_dir_w;
        motion = actor->movement;
        EGSGeometryFIX_VectorGetAngleFromXZPlane(&forward.xyz, &motion->rotation.next[0].u[0]);
        yaw = ratan2((sint32)forward.u[0], (sint32)forward.u[2]);
        actor = chopper_actor;
        motion = actor->movement;
        motion->rotation.next[0].u[1] = yaw;
        motion = actor->movement;
        motion->rotation.next[0].u[2] = 0;
    }
    goto integrate;
orbit:
    orbit_angles.u[0] = 0;
    orbit_angles.u[1] = chopper.clockwise ? (uint32)-11 : 11;
    orbit_angles.u[2] = 0;
    actor = chopper_actor;
    chopper.phase = 1351;
    actor->flags[1] = actor->flags[1] & 0x80 | actor->flags[1] - 1 & 0x7F;
    player_x = chopper_motion.player_pos.u[0];
    center_y = chopper.patrol_height;
    player_z = chopper_motion.player_pos.u[2];
    dir.v[0] = chopper_motion.pos.u[0] - player_x;
    (void)chopper_motion.pos.u[1];
    pos_z = chopper_motion.pos.u[2];
    center.u[0] = player_x;
    center.u[1] = center_y;
    center.u[2] = player_z;
    dir.v[1] = 0;
    dir.v[2] = pos_z - player_z;
    GTEMath_VectorNormal(&dir, &dir);
    chopper_rotate_direction(&dir, &orbit_angles);
    orbit_pos.u[0] = EGSMathFIXMul(dir.v[0], (sint32)chopper.orbit_radius);
    orbit_pos.u[1] = EGSMathFIXMul(dir.v[1], (sint32)chopper.orbit_radius);
    orbit_pos.u[2] = EGSMathFIXMul(dir.v[2], (sint32)chopper.orbit_radius);
    actor = chopper_actor;
    angular_accel.u[1] = 0;
    orbit_pos.u[0] += center.u[0];
    orbit_pos.u[1] += center.u[1];
    orbit_pos.u[2] += center.u[2];
    delta.u[0] = orbit_pos.u[0] - chopper_motion.pos.u[0];
    pos_z = chopper_motion.pos.u[2];
    delta.u[1] = orbit_pos.u[1] - chopper_motion.pos.u[1];
    delta.u[2] = orbit_pos.u[2] - pos_z;
    delta_produced = 1;
    MovementGobjLookAtPoint(actor, &center, 0);
integrate:
    if (!delta_produced)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: 80147858: movement branch did not produce displacement\n"));
        abort();
    }
    chopper_motion.pos.u[0] += delta.u[0];
    chopper_motion.pos.u[1] += delta.u[1];
    chopper_motion.pos.u[2] += delta.u[2];
    EGSGeometryINT_GetXZDistancePoint2Point(&chopper_motion.pos.xyz, &chopper_motion.player_pos.xyz, &distance);
    if (!chopper.mode)
    {
        chopper_motion.pos.u[1] = chopper.base_height + distance / 5;
        target_pitch = ahead ? 1864135 : -466033;
        goto pitch_rate;
    }
    target_pitch = 0;
    if (inner)
    {
        if (ahead)
        {
            if ((sint32)chopper.patrol_height < (sint32)chopper_motion.pos.u[1] && !chopper.deployed)
            {
                anim = chopper_actor->animation;
                chopper.deployed = 1;
                anim->flags[0] &= 0xF7;
            }
            altitude = chopper_motion.pos.u[1];
            height_limit = chopper.waypoint_height;
            if ((sint32)altitude < (sint32)height_limit)
            {
                altitude += chopper.vertical_speed;
                chopper_motion.pos.u[1] = altitude;
                if ((sint32)altitude <= (sint32)height_limit)
                    goto inner_pitch;
            }
            chopper_motion.pos.u[1] = height_limit;
            chopper.vertical_speed = 0;
        inner_pitch:
            if (departing && chopper.forward_speed)
                target_pitch = chopper.waiting ? 233016 : 1864135;
        }
        else
        {
            altitude = chopper_motion.pos.u[1];
            chopper.vertical_speed = 0;
            chopper_motion.pos.u[1] = altitude - 10;
        }
        goto pitch_rate;
    }
    was_lit = chopper.lit;
    was_deployed = chopper.deployed;
    if (far)
        goto reset_height;
    if (!ahead)
    {
        if (chopper.activated)
            goto descend;
        goto reset_height;
    }
    if (!outer)
        goto descend;
    height = chopper_motion.pos.u[1];
    height_limit = chopper.climb_height;
    if ((sint32)height_limit >= (sint32)height)
    {
        chopper.vertical_speed += 2;
        chopper_motion.pos.u[1] = height + ((sint32)chopper.vertical_speed < 21 ? chopper.vertical_speed : 20);
    }
    else
    {
        if ((sint32)chopper.upper_height < (sint32)height)
        {
            target_pitch = 466033;
            if (chopper.mode != 1)
            {
                target_pitch = 1864135;
                intensify();
            }
        }
        climb_speed = chopper.vertical_speed - 2;
        chopper.vertical_speed = climb_speed;
        if ((sint32)climb_speed < 2)
            chopper.vertical_speed = 2;
        height = chopper_motion.pos.u[1];
        height_limit = chopper.waypoint_height;
        height += (sint32)chopper.vertical_speed < 21 ? chopper.vertical_speed : 20;
        chopper_motion.pos.u[1] = height;
        if ((sint32)height_limit < (sint32)height)
            chopper_motion.pos.u[1] = height_limit;
    }
    goto height_change;
descend:
    height = chopper_motion.pos.u[1];
    height_limit = chopper.patrol_height;
    height -= 30;
    chopper_motion.pos.u[1] = height;
    target_pitch = 932067;
    if ((sint32)height < (sint32)height_limit)
        chopper_motion.pos.u[1] = height_limit;
    goto height_change;
reset_height:
    altitude = chopper.patrol_height;
    chopper.vertical_speed = 0;
    chopper_motion.pos.u[1] = altitude;
height_change:
    height = chopper_motion.pos.u[1];
    height_limit = chopper.patrol_height;
    deployed = (sint32)height_limit < (sint32)height;
    chopper.deployed = deployed;
    if (was_deployed != deployed)
    {
        if (chopper.activated)
        {
            anim = chopper_actor->animation;
            if (deployed)
                anim->flags[0] &= 0xF7;
            else
            {
                anim->flags[0] |= 8;
                calm();
            }
        }
        else
        {
            objectives = NULL;
            if (!chopper.objective_complete)
                objectives = mission_objectives_active;
            if (!objectives || !(objectives->objectives_completed & 1))
            {
                chopper.deployed = 0;
                return hide();
            }
            if (height == height_limit)
            {
                actor = chopper_actor;
                chopper_motion.pos.u[1] = height + 1;
                motion = actor->movement;
                chopper.deployed = 1;
                pos_x = chopper_motion.pos.u[0];
                pos_y = chopper_motion.pos.u[1];
                pos_z = chopper_motion.pos.u[2];
                motion->translation.next[0].u[0] = pos_x;
                motion->translation.next[0].u[1] = pos_y;
                motion->translation.next[0].u[2] = pos_z;
                pos_w = chopper_motion.pos.u[3];
                motion->translation.next[0].u[3] = pos_w;
            }
        }
    }
    if (!chopper.deployed)
    {
        if ((sint32)chopper.patrol_height < (sint32)chopper_motion.pos.u[1])
        {
            anim = chopper_actor->animation;
            chopper.deployed = 1;
            anim->flags[0] &= 0xF7;
        }
    }
    frame = frames.light;
    actor = chopper_actor;
    light_pos.u[0] = frame->world.t[0];
    light_y = frame->world.t[1];
    light_pos.u[1] = light_y;
    light_pos.u[2] = frame->world.t[2];
    light_pos.u[1] = 0 - light_y;
    lit = 0;
    if (actor->mode < 3)
        lit = (sint32)light_pos.u[1] >= (sint32)chopper.firing_min_height;
    chopper.lit = lit;
    if (was_lit != lit)
    {
        if (chopper.deployed)
            flashlight_on(&chopper_flashlight);
        else
            flashlight_off(&chopper_flashlight);
    }
pitch_rate:
    angular_accel.u[0] = chopper_shift_toward_zero(target_pitch - (angles.u[0] << 12), 4);
    dx = (chopper_motion.pos.u[0] - prev_pos.u[0]) << 12;
    dz = (chopper_motion.pos.u[2] - prev_pos.u[2]) << 12;
    dy = (chopper_motion.pos.u[1] - prev_pos.u[1]) << 12;
    actor = chopper_actor;
    motion = actor->movement;
    motion->translation.next[1].u[0] += dx;
    motion = actor->movement;
    motion->translation.next[1].u[1] += dy;
    motion = actor->movement;
    motion->translation.next[1].u[2] += dz;
    motion = actor->movement;
    motion->rotation.next[2].u[0] = angular_accel.u[0];
    motion->rotation.next[2].u[1] = angular_accel.u[1];
    motion->rotation.next[2].u[2] = angular_accel.u[2];
    motion->rotation.next[2].u[3] = angular_accel.u[3];
    aiming.dir.u[0] = forward.u[0];
    aiming.dir.u[1] = forward.u[1];
    aiming.dir.u[2] = forward.u[2];
    aiming.dir.u[3] = forward.u[3];
    aiming.angles.u[0] = angles.u[0];
    aiming.angles.u[1] = angles.u[1];
    aiming.angles.u[2] = angles.u[2];
    aiming.angles.u[3] = angles.u[3];
    *facing = ahead;
    return angles.u[3];
}

static uint32 aim(uint8 ahead)
{
    FUNCTION_MARKER(0x8014923C, "FULL.CHOPPER.OVL");
    return track(ahead, chopper.deployed);
}

static uint32 track(uint8 ahead, uint32 deployed)
{
    FUNCTION_MARKER(0x80149244, "FULL.CHOPPER.OVL");
    VEC4 target;
    VEC3 dir;
    VEC3 step;
    uint32 raw_distance;
    sint32 distance;
    uint32 fallback = 1;
    target.u[0] = aiming.gun_target.u[0];
    target.u[1] = aiming.gun_target.u[1];
    target.u[2] = aiming.gun_target.u[2];
    target.u[3] = aiming.gun_target.u[3];
    chopper.close = 0;
    if (deployed)
    {
        uint32 angle = aiming.rotor_angles.u[1] + 284;
        uint8 firing = 0;
        aiming.rotor_angles.u[1] = angle;
        if ((sint32)angle > 2048)
            aiming.rotor_angles.u[1] = angle - 4096;
        else if ((sint32)angle < -2048)
            aiming.rotor_angles.u[1] = angle + 4096;
        angle = aiming.tail_rotor_angles.u[1] - 284;
        aiming.tail_rotor_angles.u[1] = angle;
        if ((sint32)angle > 2048)
            aiming.tail_rotor_angles.u[1] = angle - 4096;
        else if ((sint32)angle < -2048)
            aiming.tail_rotor_angles.u[1] = angle + 4096;
        frame_set_rotation_parent_yxz(frames.rotor, &aiming.rotor_angles);
        frame_set_rotation_parent_yxz(frames.tail, &aiming.tail_rotor_angles);
        EGSGeometry_GetFuzzyXZDistancePoint2Point(&target.xyz, &chopper_motion.player_pos.xyz, &raw_distance);
        distance = raw_distance;
        if (chopper.tracking && ahead)
        {
            dir.v[0] = chopper_motion.player_pos.u[0] - target.u[0];
            dir.v[1] = chopper_motion.player_pos.u[1] - target.u[1];
            dir.v[2] = chopper_motion.player_pos.u[2] - target.u[2];
            if (distance < 225)
            {
                sint32 limit = distance < 23 ? distance : 23;
                GTEMath_VectorNormal(&dir, &dir);
                step.v[0] = EGSMathFIXMul(dir.v[0], limit);
                step.v[1] = EGSMathFIXMul(dir.v[1], limit);
                step.v[2] = EGSMathFIXMul(dir.v[2], limit);
                chopper.close = distance < 32;
            }
            else
                EGSMath_VectorScaleDownByPowerOf2(&dir, 5, &step);
            aiming.gun_target.u[0] = target.u[0] + step.v[0];
            aiming.gun_target.u[1] = target.u[1] + step.v[1];
            aiming.gun_target.u[2] = target.u[2] + step.v[2];
            aiming.dir.u[0] = target.u[0] + step.v[0] - aiming.gun_origin.u[0];
            aiming.dir.u[1] = target.u[1] + step.v[1] - aiming.gun_origin.u[1];
            aiming.dir.u[2] = target.u[2] + step.v[2] - aiming.gun_origin.u[2];
            GTEMath_VectorNormal(&aiming.dir.xyz, &aiming.dir.xyz);
        }
        else
        {
            step.v[0] = EGSMathFIXMul((sint32)aiming.dir.u[0], 6400);
            step.v[1] = EGSMathFIXMul((sint32)aiming.dir.u[1], 6400);
            step.v[2] = EGSMathFIXMul((sint32)aiming.dir.u[2], 6400);
            aiming.gun_target.u[0] = aiming.gun_origin.u[0] + step.v[0];
            aiming.gun_target.u[1] = aiming.gun_origin.u[1] + step.v[1];
            aiming.gun_target.u[2] = aiming.gun_origin.u[2] + step.v[2];
        }
        if (ahead && (sint16)chopper_actor->parameters->health > 0 && (sint32)aiming.gun_origin.u[1] >= (sint32)chopper.firing_min_height && (distance < 6401 || chopper.mode))
            firing = 1;
        chopper.firing = firing;
        if (firing)
        {
            npc.awareness = 2;
            chopper.phase = 4096;
        }
    }
    else
    {
        chopper.firing = 0;
        step.v[0] = EGSMathFIXMul((sint32)aiming.dir.u[0], 6400);
        step.v[1] = EGSMathFIXMul((sint32)aiming.dir.u[1], 6400);
        step.v[2] = EGSMathFIXMul((sint32)aiming.dir.u[2], 6400);
        aiming.gun_target.u[0] = aiming.gun_origin.u[0] + step.v[0];
        aiming.gun_target.u[1] = aiming.gun_origin.u[1] + step.v[1];
        aiming.gun_target.u[2] = aiming.gun_origin.u[2] + step.v[2];
    }
    frame_look_at_point(frames.gun, NULL, &aiming.gun_target.xyz, 0);
    if (chopper.lit && ahead)
    {
        target.u[0] = aiming.light_target.u[0];
        target.u[1] = aiming.light_target.u[1];
        target.u[2] = aiming.light_target.u[2];
        target.u[3] = aiming.light_target.u[3];
        EGSGeometry_GetFuzzyXZDistancePoint2Point(&target.xyz, &chopper_motion.player_pos.xyz, &raw_distance);
        distance = raw_distance;
        if (distance < 1601 || chopper.mode)
        {
            dir.v[0] = chopper_motion.player_pos.u[0] - target.u[0];
            dir.v[1] = chopper_motion.player_pos.u[1] - target.u[1];
            dir.v[2] = chopper_motion.player_pos.u[2] - target.u[2];
            if (distance < 161)
            {
                sint32 limit = distance < 64 ? distance : 64;
                GTEMath_VectorNormal(&dir, &dir);
                step.v[0] = EGSMathFIXMul(dir.v[0], limit);
                step.v[1] = EGSMathFIXMul(dir.v[1], limit);
                step.v[2] = EGSMathFIXMul(dir.v[2], limit);
            }
            else
                EGSMath_VectorScaleDownByPowerOf2(&dir, 2, &step);
            aiming.light_target.u[0] = target.u[0] + step.v[0];
            aiming.light_target.u[1] = target.u[1] + step.v[1];
            aiming.light_target.u[2] = target.u[2] + step.v[2];
        }
        else
        {
            step.v[0] = EGSMathFIXMul((sint32)chopper_dir.u[0], 3200);
            step.v[1] = EGSMathFIXMul((sint32)chopper_dir.u[1], 3200);
            step.v[2] = EGSMathFIXMul((sint32)chopper_dir.u[2], 3200);
            aiming.light_target.u[0] = chopper_motion.pos.u[0] + step.v[0];
            aiming.light_target.u[1] = chopper_motion.pos.u[1] + step.v[1];
            aiming.light_target.u[2] = chopper_motion.pos.u[2] + step.v[2];
            aiming.light_target.u[1] = chopper_motion.player_pos.u[1];
        }
        fallback = 0;
    }
    if (fallback)
    {
        uint32 player_y = chopper_motion.player_pos.u[1];
        uint32 pos_y = chopper_motion.pos.u[1], pos_w;
        aiming.light_target.u[0] = chopper_motion.pos.u[0];
        aiming.light_target.u[1] = pos_y;
        pos_w = chopper_motion.pos.u[3];
        aiming.light_target.u[2] = chopper_motion.pos.u[2];
        aiming.light_target.u[3] = pos_w;
        aiming.light_target.u[1] = player_y;
    }
    return frame_look_at_point(frames.light, NULL, &aiming.light_target.xyz, 0);
}

static uint32 fire(void)
{
    FUNCTION_MARKER(0x80149968, "FULL.CHOPPER.OVL");
    return shoot(chopper.shot);
}

static uint32 shoot(uint32 enabled)
{
    FUNCTION_MARKER(0x80149970, "FULL.CHOPPER.OVL");
    uint32 damage_flags;
    uint32 ready;
    GAME_OBJECT *actor;
    TARGET_CONTROL *target;
    if (!enabled)
        return enabled;
    damage_flags = weapon_profile(22)->damage_flags;
    ready = (uint8)GameSysIsTime(npc.shot_tick, damage_flags >> 26 & 31);
    if (!ready)
        return ready;
    actor = chopper_actor;
    npc.shot_tick = scene_update_clock;
    EGSAnimGunFlash(actor->animation, 3);
    actor = chopper_actor;
    target = actor->target;
    if (target->previous_identity >= 0)
    {
        uint16 category = GetMasterVolume(22);
        sint16 id;
        actor = chopper_actor;
        id = actor->identity;
        DamageGOBJ(id, id, actor->target->previous_identity, ((sint16)(uint16)chopper.damage), category);
    }
    else
    {
        sint16 id = actor->identity;
        const VEC4 *origin = &target->hit_position;
        const VEC3 *normal = &target->hit_normal.xyz;
        const TEXTURE_RESOURCE *tex = BulletTextureGet(9);
        if (tex)
            EGSDisplayRegisterDamage((origin ? &origin->xyz : NULL), normal, &chopper_dir.xyz, tex, NULL, 0);
        DamageTerrain(id, origin, 0, &chopper_dir.xyz, 9);
    }
    return SysPlaySong(1, 9, 0, 0);
}

uintptr chopper_target(uint32 *phase_ret, uint8 *deployed_ret)
{
    FUNCTION_MARKER(0x80149AC0, "FULL.CHOPPER.OVL");
    GAME_OBJECT *actor, *target_actor;
    TARGET_CONTROL *target, *updated_target;
    ACTOR_MOVEMENT *motion;
    uint32 phase, firing, tracking, enabled;
    COLLISION_CANDIDATE *hit;
    VEC3 offset;
    VEC4 endpoint, hit_pos, player_bounds;
    uint32 bounds_distance, player_distance, damage;
    uintptr reply;
    uint8 query_status;
    sint32 hit_id = -1;
    *deployed_ret = chopper.deployed;
    phase = chopper.phase;
    chopper.shot = 0;
    *phase_ret = phase;
    actor = chopper_actor;
    firing = chopper.firing;
    target = actor->target;
    target->target_identity = player_actor_index;
    if (!firing)
    {
        target = actor->target;
        target->probability = 0;
        return (uintptr)target;
    }
    target = actor->target;
    tracking = chopper.tracking;
    chopper.shot = 1;
    chopper.damage = 0;
    target->probability = 100;
    if (!tracking)
    {
        aiming.angles.u[0] += 56;
        EGSGeometry_AngleToVectorYX(&aiming.angles.xyz, &aiming.dir.xyz);
        GTEMath_VectorNormal(&aiming.dir.xyz, &aiming.dir.xyz);
    }
    offset.u[0] = EGSMathFIXMul((sint32)aiming.dir.u[0], 6400);
    offset.u[1] = EGSMathFIXMul((sint32)aiming.dir.u[1], 6400);
    offset.u[2] = EGSMathFIXMul((sint32)aiming.dir.u[2], 6400);
    if (chopper.close)
    {
        endpoint.u[0] = chopper_motion.player_pos.u[0];
        endpoint.u[1] = chopper_motion.player_pos.u[1];
        endpoint.u[2] = chopper_motion.player_pos.u[2];
        endpoint.u[3] = chopper_motion.player_pos.u[3];
    }
    else
    {
        endpoint.u[0] = aiming.gun_origin.u[0] + offset.u[0];
        endpoint.u[1] = aiming.gun_origin.u[1] + offset.u[1];
        endpoint.u[2] = aiming.gun_origin.u[2] + offset.u[2];
        endpoint.u[3] = 0;
    }
    segment_hit(&aiming.gun_origin, &endpoint, chopper_actor, 0, &query_status, &hit_pos, &target->hit_normal);
    hit = collision_results.sel;
    target->flags = target->flags & 0xFFFFFFFD | (query_status & 1) << 1;
    target->hit_position.u[0] = hit_pos.u[0];
    target->hit_position.u[1] = hit_pos.u[1];
    target->hit_position.u[2] = hit_pos.u[2];
    target->hit_position.u[3] = hit_pos.u[3];
    if (hit)
    {
        if (hit->category == 1)
            hit_id = (uint16)hit->proj.anim->sort_mode & 0x3FF;
        /* actor membership has no polygon material */
        uint16 material = 0;
        if (collision_results.sel->category == 0)
            animation_res_file_read(collision_results.sel->src.prim.res, collision_results.sel->src.prim.offset + 2, &material, sizeof(material));
        target->material = material & 0x3F;
    }
    if (hit_id >= 0)
    {
        target_actor = level_object_at(hit_id)->actor;
        if (target_actor->runtime_flags[2] != 2 || (sint16)target_actor->parameters->health <= 0)
        {
            damage = weapon_profile(22)->damage_flags >> 6 & 0x3FF;
            chopper.damage = damage;
        }
        else
            chopper.shot = 0;
    }
    else
    {
        motion = player_actor->movement;
        player_bounds.u[0] = motion->bounds[0].u[0];
        player_bounds.u[1] = motion->bounds[0].u[1];
        player_bounds.u[2] = motion->bounds[0].u[2];
        player_bounds.u[3] = motion->bounds[0].u[3];
        EGSGeometry_GetFuzzyDistancePoint2Point(&hit_pos.xyz, &player_bounds.xyz, &bounds_distance);
        EGSGeometry_GetFuzzyDistancePoint2Point(&hit_pos.xyz, &chopper_motion.player_pos.xyz, &player_distance);
        if (!chopper.tracking && ((sint32)bounds_distance < 140 || (sint32)player_distance < 140))
        {
            damage = weapon_profile(22)->damage_flags;
            target_actor = player_actor;
            damage = damage >> 6 & 0x3FF;
            damage >>= ((sint32)bounds_distance < 70 || (sint32)player_distance < 70) ? 1 : 2;
            chopper.damage = damage;
        }
        else
        {
            chopper.shot = (uint32)((sint32)bounds_distance < 1300 || (sint32)player_distance < 1300);
            target_actor = 0;
        }
    }
    actor = chopper_actor;
    enabled = chopper.shot;
    updated_target = actor->target;
    reply = (uintptr)updated_target;
    updated_target->previous_identity = -1;
    if (enabled && target_actor)
    {
        target = actor->target;
        reply = (uint16)target_actor->identity;
        target->previous_identity = reply;
    }
    return reply;
}

static uint32 retaliate(void)
{
    FUNCTION_MARKER(0x80149F20, "FULL.CHOPPER.OVL");
    return attack(chopper.activated);
}

static uint32 attack(uint32 activated)
{
    FUNCTION_MARKER(0x80149F28, "FULL.CHOPPER.OVL");
    uint32 waiting;
    if (!activated)
        chopper.activated = 1;
    if (!chopper_actor->mode)
        chopper.mode = 0;
    else
    {
        uint32 mask;
        uint32 seen;
        intensify();
        if (chopper_actor->mode < 3)
        {
            mask = 1;
            seen = chopper.attack_seen && chopper.retry;
        }
        else
        {
            mask = 3;
            seen = chopper.heavy_attack_seen;
        }
        if (!seen || (randPSX() & mask) == mask)
        {
            if (chopper_actor->mode < 3)
            {
                chopper.mode = 1;
                chopper.attack_seen = 1;
            }
            else
            {
                chopper.mode = 2;
                chopper.heavy_attack_seen = 1;
            }
        }
        else
            chopper.mode = 0;
    }
    waiting = chopper.waiting;
    if (waiting)
        chopper.waiting = 0;
    chopper.orbit_started = 0;
    chopper.waypoint_active = 0;
    chopper.acquired = 0;
    chopper.waiting = 0;
    chopper.departing = 0;
    chopper.tracking = 0;
    chopper.wait = 0;
    return waiting;
}

static intptr effects(void)
{
    FUNCTION_MARKER(0x8014A0AC, "FULL.CHOPPER.OVL");
    return emit(chopper.deployed);
}

static intptr emit(uint32 active)
{
    FUNCTION_MARKER(0x8014A0B4, "FULL.CHOPPER.OVL");
    if (!active)
        return active;
    if (!(scene_update_clock & 4))
        return 0;
    if (!chopper_actor->mode)
        return 1;
    if (chopper_actor->mode < 3)
        return (intptr)ParticleSmoke(&chopper_motion.pos.xyz, 4096, 1);
    return (intptr)ParticleExplosion(-1, &chopper_motion.pos.xyz, 4096, 0);
}

static void override(sint16 id, sint16 context)
{
    FUNCTION_MARKER(0x8014A154, "FULL.CHOPPER.OVL");
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 definition;
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *actor;
    uint32 reply;
    if (id == 666)
    {
        (void)666;
        return;
    }
    object = level_object_at(id);
    definition = object->definition_index;
    if (((sint16)(uint16)level_definition_read(definition).classification) != 4)
    {
        (void)4;
        return;
    }
    actor = object->actor;
    if (mission_objectives_active && mission_objectives_active->objectives_completed & 1)
    {
        (void)1;
        return;
    }
    actor->flags[0] |= 0x20;
    reply = SysPlayXA(37, 0, 1);
    reply = SysExeTickQueueTimer(&briefing_timer, 460, 0, reply);
    SysExeTickQueueTimer(&voice_timer, 20, 0, reply);
    objectives = mission_objectives_active;
    reply = 1;
    chopper.objective_complete = 1;
    if (objectives)
    {
        if (!(objectives->objectives_active & 1))
            LevelObjectiveAdd(0, -1, 0);
        objectives = mission_objectives_active;
        reply = objectives->objectives_completed | 1;
        objectives->objectives_completed = reply;
    }
    LevelObjectiveAdd(1, -1, reply);
    {
        LevelObjectiveComplete(0);
        return;
    }
}

static uint32 mute(void)
{
    FUNCTION_MARKER(0x8014A2A4, "FULL.CHOPPER.OVL");
    return silence();
}

static uint32 kill(sint16 id)
{
    FUNCTION_MARKER(0x8014A2C4, "FULL.CHOPPER.OVL");
    GAME_OBJECT *actor = level_object_at(id)->actor;
    sint16 health = (sint16)actor->parameters->health;
    if (health > 0)
        DamageGOBJ(-1, ((sint16)(uint16)player_actor_index), id, health, 15);
    return 0;
}

static const char *describe(void)
{
    FUNCTION_MARKER(0x8014A338, "FULL.CHOPPER.OVL");
    return "Radar Tracking Override.";
}

static const INTERACTION_TEXT_CALLBACK description_text = {INTERACTION_TEXT_VOID, {.no_args = describe}};

static uint32 iChopperLevelInit(void)
{
    FUNCTION_MARKER(0x8014A348, "FULL.CHOPPER.OVL");
    static uint32 *const zero_words[] = {
        &chopper.orbit_radius,
        &chopper.upper_height,
        &chopper.lower_mid_height,
        &chopper.climb_height,
        &chopper.patrol_height,
        &chopper.base_height,
        &chopper.far_distance,
        &chopper.vertical_speed,
        &chopper.forward_speed,
        &chopper.min_speed,
        &chopper.max_health,
        &chopper.activated,
        &chopper.radar_slot,
        &chopper.waypoint_count,
        &chopper.wait,
    };
    static uint8 *const zero_bytes[] = {
        &chopper.firing,
        &chopper.deployed,
        &chopper.lit,
        &chopper.heavy_attack_seen,
        &chopper.attack_seen,
        &chopper.retry,
        &chopper.ahead,
        &chopper.clockwise,
        &chopper.waypoint_active,
        &chopper.acquired,
        &chopper.waiting,
        &chopper.departing,
        &chopper.tracking,
        &chopper.close,
        &chopper.objective_complete,
    };
    uint32 waypoint_id = 0xFFFFFFFF;
    uint32 idx;
    uint32 count;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE definitions;
    LEVEL_OBJECT_DESCRIPTOR *object;
    EGSDisplayRegisterFogScrim(&fog_scrim_chopper);
    fog_scrim.origin_y = 768;
    EGSDisplayInitTextureAnimation(tex_dst, tex_frames, 4, 4, 0);
    chopper_motion.inner_zone.min_x = 1345;
    chopper_motion.outer_zone.min_x = -55;
    chopper_motion.inner_zone.min_z = -5896;
    chopper_motion.outer_zone.min_z = -7296;
    chopper_motion.inner_zone.max_x = 5449;
    chopper_motion.outer_zone.max_x = 6849;
    chopper_motion.inner_zone.max_z = -3199;
    chopper_motion.outer_zone.max_z = -1799;
    chopper.phase = 1;
    chopper.prev_phase = 1;
    chopper.song = 0xFFFFFFFF;
    chopper.mode = 2;
    for (idx = 0; idx < 15; ++idx)
    {
        *zero_words[idx] = 0;
    }
    for (idx = 0; idx < 15; ++idx)
    {
        *zero_bytes[idx] = 0;
    }
    particle_system.breath_enabled = ((uint16)1);
    mission_objectives_restore(&chopper_objective_states[0], 0);
    if (!mission_objectives_active->objectives_active)
        LevelObjectiveAdd(0, -1, 0);
    if (mission_objectives_active && mission_objectives_active->objectives_completed & 1)
        mission_briefing_active = &chopper_updated_briefing;
    damage_on_death(override);
    LevelSetObjectiveInstructionsCallback(&chopper_completion_callback);
    UseSetBombCallback(&chopper_bomb_callback);
    interaction_on_use(&description_text);
    count = level_metadata.object_count;
    if ((sint32)count > 0)
    {
        objects = level_object_table();
        definitions = level_definition_table();
        idx = 0;
        do
        {
            object = level_object_from(objects, idx);
            sint32 kind = 666;
            if (idx != 666)
                kind = ((sint16)(uint16)level_definition_read_from(definitions, object->definition_index).classification);
            if (kind == 34)
            {
                uint32 link_id = object->reference_id;
                if (link_id != 666 && ((sint16)(uint16)level_definition_read_from(definitions, level_object_from(objects, link_id)->definition_index).classification) == 95)
                {
                    uint32 waypoint_idx = chopper.waypoint_count;
                    if ((sint32)waypoint_idx < CHOPPER_WAYPOINT_COUNT)
                    {
                        chopper.waypoints[waypoint_idx] = idx;
                        chopper.waypoint_count = waypoint_idx + 1;
                    }
                }
            }
            else if (kind == 3)
                waypoint_id = idx;
            count = level_metadata.object_count;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    chopper.waypoint = waypoint_id;
    if (waypoint_id != 0xFFFFFFFF)
        configure();
    default_hit_material = 3;
    return 3;
}

const LEVEL_INITIALIZER chopper_level_initializer = {.kind = LEVEL_INITIALIZER_NO_PHASE, .invoke.no_phase = iChopperLevelInit};

const LEVEL_COMPLETION_CALLBACK chopper_completion_callback = {LEVEL_COMPLETION_UNSIGNED, {.unsigned_call = mute}};

static const OBJECT_RESULT_CALLBACK chopper_bomb_callback = {OBJECT_RESULT_INDEX, {.index = kill}};
