#include "common.h"
#include "particle.h"
#include "level.h"
#include "voice.h"
#include "geometry.h"
#include "mission.h"
#include "park2.h"
#include "target.h"
#include "player.h"
#include "damage.h"
#include "weapon.h"
#include "game.h"
#include "npc.h"
#include "object.h"
#include "events.h"

enum
{
    PARK2_PROJECTILE_COUNT = 72,
    PARK2_FIRE_LIGHT_COUNT = 9,
    PARK2_FLASH_LIGHT_COUNT = 5,
    PARK2_BOSS_LIGHT = PARK2_FLASH_LIGHT_COUNT - 1
};

typedef struct
{
    FRAME *frame;
    VEC3S vel;
    VEC4 target;
    VEC3 n;
    RENDER_PRIMITIVE quad;
} PARK2_PROJECTILE;

static PARK2_PROJECTILE park2_projectiles[PARK2_PROJECTILE_COUNT];

typedef struct
{
    uint32 attachment_bound;
    uint32 taunt_ticks;
    uint32 startup_delay;
    uint32 voice_mode;
    uint8 kind46_notified;
} PARK2_BOSS_STATE;

static PARK2_BOSS_STATE park2_boss_state;
static GAME_OBJECT *park2_boss;
static uint32 park2_previous_hit_streak;
static uint8 park2_fire_actor_cursor;
static uint32 park2_projectile_cursor;

void park2_module_reset(void)
{
    for (uint32 idx = 0; idx < PARK2_PROJECTILE_COUNT; ++idx)
    {
        for (uint32 axis = 0; axis < 4; ++axis)
        {
            park2_projectiles[idx].target.u[axis] = 0;
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            park2_projectiles[idx].n.u[axis] = 0;
        }
    }
    park2_boss_state = (PARK2_BOSS_STATE){0};
    park2_boss = NULL;
    park2_projectile_cursor = 0;
    park2_previous_hit_streak = 0;
    park2_fire_actor_cursor = 0;
}

static PARTICLE_POINT_SOURCE park2_fire_lights[PARK2_FIRE_LIGHT_COUNT];
static POINT_SOURCE park2_flash_lights[PARK2_FLASH_LIGHT_COUNT];
static uint32 park2_fire_handles[PARK2_FIRE_LIGHT_COUNT];

static sint32 park2_projectile_hit(sint32 idx, const VEC3 *pos, VIEW *view);
static sint32 park2_half_extent(uint16 value);
static uint32 park2_magnitude(uint32 value);
static void projectile_pos(const PARK2_PROJECTILE *projectile, VEC3 *pos);
static uint32 park2_pack(uint32 x, uint32 y);
static uint32 park2_quarter(uint32 value);
static void park2_reflect_velocity(VEC3 *vel, const VEC3 *n);
static VIEW *required_view(CAMERA *camera, uint32 site);
static sint32 park2_shift(uint32 value, uint32 amount);
static void park2_launch_matrix(GAME_OBJECT *actor, uint16 coeffs[9]);
static uint32 root_coord(GAME_OBJECT *actor, uint32 axis);
static void warn(sint16 id, sint16 source_id);
static void killed(sint16 id, sint16 source_id);
static uint32 fired(sint16 weapon);

static const WEAPON_FIRED_CALLBACK park2_fired_callback = {.kind = WEAPON_FIRED_SIGNED_KIND, .invoke.signed_kind = fired};
static uint32 InwhouseTimerEndCallback(sint16 weapon, uint32 pending);
static uint32 iPark2Init(void);
static void configure(void);
static void BossCASInit(GAME_OBJECT *actor, uint32 mode);
static uint32 ready(void);
static uint32 aiming(GAME_OBJECT *player);
static void prepare(void);
static void update(void);
static void simulate(CAMERA *camera);
static sint32 launch(const uint32 target[4]);

static sint32 park2_projectile_hit(sint32 idx, const VEC3 *pos, VIEW *view)
{
    FUNCTION_MARKER(0x801477E0, "FULL.PARK2.OVL");
    sint32 grp;
    uint32 handle, x, next_actor;
    uint32 *handle_slot;
    FRAME *frame;
    POINT_SOURCE *light;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    uint32 actor_id;
    if ((idx & 7) == 0)
    {
        grp = idx >> 3;
        handle_slot = &park2_fire_handles[grp];
        handle = *handle_slot;
        if (handle != 0)
            ParticleFireFade((sint16)handle);
        handle = (uint16)game_update_clock;
        *handle_slot = handle | 0x7FFF0000;
        if (ParticleFireShow((sint16)handle, pos, 2048, 0) != 0)
        {
            frame = park2_fire_lights[grp].source.frame;
            if (frame->node == 0)
            {
                frame->world.t[0] = pos->u[0];
                frame = park2_fire_lights[grp].source.frame;
                frame->world.t[1] = 0 - pos->u[1];
                frame = park2_fire_lights[grp].source.frame;
                frame->world.t[2] = pos->u[2];
            }
            else
                frame_set_position(frame, 0, pos);
            light = &park2_fire_lights[grp].source;
            if (light->node == 0)
                EGSDisplayPointSourceOn(light);
            next_actor = park2_fire_actor_cursor + 1;
            park2_fire_actor_cursor = (uint8)next_actor;
            if ((uint8)next_actor >= 3)
                park2_fire_actor_cursor = 0;
            actor_id = (uint32)park2_fire_actor_cursor + ((sint16)npc_population.spawn_base);
            objects = level_object_table();
            actor = level_object_from(objects, actor_id)->actor;
            if (actor->mode != 0)
                LevelGameOver(actor);
            objects = level_object_table();
            actor->animation = NULL;
            x = pos->u[0];
            desc = level_object_from(objects, actor_id);
            desc->frame.world.t[0] = x;
            desc->frame.world.t[1] = pos->u[1] + 96;
            desc->frame.world.t[2] = pos->u[2];
            actor->mode = 1;
            actor->flags[0] = (uint8)(actor->flags[0] | 0x40);
            object_sound_queue_loop(actor);
        }
        else
            *handle_slot = 0;
    }
    if ((idx & 15) == 3)
    {
        grp = idx >> 4;
        light = &park2_flash_lights[grp];
        if (light->node != 0)
            EGSDisplayPointSourceOff(light);
    }
    return EGSDisplayDeletePoly(view, &park2_projectiles[idx].quad);
}

static sint32 park2_half_extent(uint16 value)
{
    sint32 half = (sint16)value / 2;
    return half < 0 ? -half : half;
}

static uint32 park2_magnitude(uint32 value)
{
    return (sint32)value < 0 ? 0 - value : value;
}

static void projectile_pos(const PARK2_PROJECTILE *projectile, VEC3 *pos)
{
    pos->u[0] = projectile->frame->world.t[0];
    uint32 y = projectile->frame->world.t[1];
    pos->u[2] = projectile->frame->world.t[2];
    pos->u[1] = 0 - y;
}

static uint32 park2_pack(uint32 x, uint32 y)
{
    return x & 0xFFFF | y << 16;
}

static uint32 park2_quarter(uint32 value)
{
    if ((sint32)value < 0)
        value += 3;
    return park2_shift(value, 2);
}

static void park2_reflect_velocity(VEC3 *vel, const VEC3 *n)
{
    uint32 dot = EGSMathFIXMul((sint32)vel->u[0], (sint32)n->u[0]);
    uint32 dot_y = EGSMathFIXMul((sint32)vel->u[1], (sint32)n->u[1]);
    uint32 dot_z = EGSMathFIXMul((sint32)vel->u[2], (sint32)n->u[2]);
    dot += dot_y;
    dot += dot_z;
    uint32 dx = EGSMathFIXMul((sint32)n->u[0], (sint32)(dot << 1));
    uint32 dy = EGSMathFIXMul((sint32)n->u[1], (sint32)(dot << 1));
    uint32 dz = EGSMathFIXMul((sint32)n->u[2], (sint32)(dot << 1));
    vel->u[0] -= dx;
    vel->u[1] -= dy;
    vel->u[2] -= dz;
}

static VIEW *required_view(CAMERA *camera, uint32 site)
{
    VIEW *view;
    if (!CameraGetDisplay(camera, &view))
    {
        /* authorized repair: reject missing or stale required model output */
        DEBUG_OUTPUT(fprintf(stderr, "SF PARK2 80147A94: missing required model at %08X\n", site));
        abort();
    }
    return view;
}

static sint32 park2_shift(uint32 value, uint32 amount)
{
    return (sint32)(value >> amount | ((value & 0x80000000) ? (~0u << (32 - amount)) : 0u));
}

static void park2_launch_matrix(GAME_OBJECT *actor, uint16 coeffs[9])
{
    uint32 idx;
    for (idx = 0; idx < 9; ++idx)
    {
        uint16 coefficient = actor->animation->parts[8]->world.m[idx / 3][idx % 3];
        coeffs[idx] = idx & 1 ? (uint16)-coefficient : coefficient;
    }
}

static uint32 root_coord(GAME_OBJECT *actor, uint32 axis)
{
    return actor->animation->parts[0]->world.t[axis];
}

PARTICLE_EFFECT *park2_actor_explosion(GAME_OBJECT *actor)
{
    VEC3 pos;
    FUNCTION_MARKER(0x801468D8, "FULL.PARK2.OVL");
    pos.u[0] = actor->animation->frame->world.t[0];
    pos.u[1] = actor->animation->frame->world.t[1];
    pos.u[2] = actor->animation->frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    return ParticleExplosion(-1, &pos, 0x599, 1);
}

uint32 park2_damage(GAME_OBJECT *actor, uint16 source_id)
{
    sint16 linked_id;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 reference_id;
    GAME_OBJECT *linked;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x80146958, "FULL.PARK2.OVL");
    desc = level_object_at(actor->identity);
    reference_id = desc->reference_id;
    actor_delay_health_restore(actor, 40);
    park2_actor_explosion(actor);
    objects = level_object_table();
    linked_id = reference_id;
    desc = level_object_from(objects, linked_id);
    linked = desc->actor;
    params = linked->parameters;
    params->damage_source = source_id;
    params = linked->parameters;
    params->damage_context = source_id;
    params = linked->parameters;
    params->damage = 0;
    params = linked->parameters;
    params->effect = 89;
    CASRequestAction(linked_id, 14);
    if (level_mission.failure_pending == 0)
        SysStopXA();
    return SysSoundPlayRandXA(&park2_random_voices[1], linked);
}

uint32 ShadowRequestDraw(GAME_OBJECT *actor, uint32 fallback)
{
    FUNCTION_MARKER(0x80146A5C, "FULL.PARK2.OVL");
    return random_voice_play_once(&park2_random_voices[2], actor, fallback);
}

static void warn(sint16 id, sint16 source_id)
{
    FUNCTION_MARKER(0x80146A88, "FULL.PARK2.OVL");
    if ((uint32)source_id == player_actor_index)
    {
        mission_warning(id);
        return;
    }
    {
        (void)player_actor_index;
        return;
    }
}

static void killed(sint16 id, sint16 source_id)
{
    FUNCTION_MARKER(0x80146AC0, "FULL.PARK2.OVL");
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    sint16 kind;
    if ((uint32)id == player_actor_index)
    {
        if ((uint32)level_mission.failure_pending == 0)
        {
            SysPlayXA(77, 0, 1);
            return;
        }
        {
            (void)(uint32)level_mission.failure_pending;
            return;
        }
    }
    if (id == 666)
    {
        (void)((uint32)id << 2);
        return;
    }
    desc = level_object_at(id);
    def_idx = desc->definition_index;
    defs = level_definition_table();
    kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    if (kind == 46)
    {
        if (level_mission.failure_pending != 0)
        {
            (void)1;
            return;
        }
        park2_boss_state.kind46_notified = 1;
        {
            mission_fail(0, 107, 0);
            return;
        }
    }
    if (kind != 60)
    {
        (void)60;
        return;
    }
    if (level_mission.failure_pending == 0)
    {
        if ((uint8)SysSoundIsXAPlaying() != 0)
            SysStopXA();
    }
    {
        SysSoundPlayRandXA(&park2_random_voices[0], park2_boss);
    }
    if ((uint32)level_mission.failure_pending != 0)
    {
        (void)(uint32)level_mission.failure_pending;
        return;
    }
    {
        MISSION_OBJECTIVE_STATE *objectives = mission_objectives_active;
        if (objectives != 0)
        {
            if ((objectives->objectives_active & 1) == 0)
                LevelObjectiveAdd(0, -1, 0);
            objectives = mission_objectives_active;
            objectives->objectives_completed |= 1;
        }
    }
    {
        LevelDoEOL(0);
        return;
    }
}

static uint32 fired(sint16 weapon)
{
    FUNCTION_MARKER(0x80146C58, "FULL.PARK2.OVL");
    return InwhouseTimerEndCallback(weapon, level_mission.failure_pending);
}

static uint32 InwhouseTimerEndCallback(sint16 weapon, uint32 pending)
{
    FUNCTION_MARKER(0x80146C60, "FULL.PARK2.OVL");
    if (pending != 0)
        return pending;
    if (weapon == 19 || weapon == 16)
        return mission_fail(0, 107, 0);
    return 16;
}

static uint32 iPark2Init(void)
{
    MISSION_OBJECTIVE_STATE *objectives;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    ANIMATION_MASTER *master;
    sint32 condition_count, object_count, condition_idx, id, def_idx;
    FUNCTION_MARKER(0x80146CA8, "FULL.PARK2.OVL");
    park2_boss_state.kind46_notified = 0;
    LevelObjectiveAdd(0, -1, mission_objectives_restore(&park2_objective_states[0], 0));
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        condition_count = objectives->conditions.count;
        for (condition_idx = 0; condition_idx < condition_count; ++condition_idx)
        {
            objectives->conditions_active |= 1U << (condition_idx & 31);
        }
    }
    DamageSetDamagedCallback(warn);
    damage_on_death(killed);
    WeaponSetTaserHitNpcCallback(&park2_fired_callback);
    object_count = level_metadata.object_count;
    if (object_count > 0)
    {
        defs = level_definition_table();
        objects = level_object_table();
        for (id = 0; id < object_count; ++id)
        {
            if (id != 666)
            {
                desc = level_object_from(objects, id);
                def_idx = desc->definition_index;
                if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 66)
                {
                    master = desc->actor->animation->master;
                    master->flags |= 0x10000;
                    break;
                }
            }
        }
    }
    default_hit_material = 11;
    park2_fire_actor_cursor = 0;
    return 11;
}

const LEVEL_INITIALIZER park2_level_initializer = {.kind = LEVEL_INITIALIZER_NO_PHASE, .invoke.no_phase = iPark2Init};

static void configure(void)
{
    FUNCTION_MARKER(0x80146E1C, "FULL.PARK2.OVL");
    cas_clips[153].enabled = 1;
    cas_clips[153].set_blocked = 2;
    cas_clips[153].clear_blocked = 2;
}

static void BossCASInit(GAME_OBJECT *actor, uint32 mode)
{
    CHARACTER_ANIMATION *cas;
    FUNCTION_MARKER(0x80146E44, "FULL.PARK2.OVL");
    configure();
    if (actor->character_animation == 0)
        CASInit(actor->identity, cas_boss_profiles, cas_clips, 5);
    else
        CASReset(actor->identity);
    cas = actor->character_animation;
    cas->mode.kind = 1;
    if (mode == 2)
    {
        cas = actor->character_animation;
        cas->mode.selector = 3;
        return;
    }
    if (mode == 1)
    {
        cas = actor->character_animation;
        cas->mode.selector = 2;
        return;
    }
    if (mode == 0)
    {
        cas = actor->character_animation;
        cas->mode.selector = 1;
        return;
    }
    if (mode == 4)
    {
        cas = actor->character_animation;
        cas->mode.selector = 4;
    }
}

static uint32 ready(void)
{
    FUNCTION_MARKER(0x80146F18, "FULL.PARK2.OVL");
    return aiming(player_actor);
}

static uint32 aiming(GAME_OBJECT *player)
{
    GAME_OBJECT *boss;
    NPC_STATE *npc;
    uint32 hold;
    FUNCTION_MARKER(0x80146F20, "FULL.PARK2.OVL");
    boss = park2_boss;
    npc = boss->state;
    if (((sint16)player->parameters->health) > 0 && (npc->flags & 0x100) != 0)
    {
        if ((uint32)npc->attack_hold != 0)
            return 1;
        if ((sint16)boss->target->probability >= 101)
        {
            hold = randPSX() & 31;
            npc->attack_hold = hold;
            SysPlaySong(0, 17, park2_boss, 0);
            SysPlaySong(0, 18, park2_boss, 0);
        }
    }
    else
    {
        hold = npc->attack_hold;
        if (hold != 0)
            npc->attack_hold = hold - 1;
    }
    return npc->attack_hold != 0;
}

void BOSSObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80147004, "FULL.PARK2.OVL");
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    ANIMATION *anim;
    TARGET_CONTROL *target;
    uint32 owner_id, actor_id, voice_deadline, taunt_ticks, voice_reply;
    switch ((uint32)event->kind)
    {
        case 2:
        {
            MATRIX matrix;
            LevelCreateGOBJ((sint16)(uint16)(uint32)event->owner, &player_animation_clips);
            owner_id = event->owner;
            actor = level_object_at(owner_id)->actor;
            anim = actor->animation;
            park2_boss = actor;
            EGSDisplayHMDCache(anim, 151);
            npc = memory_alloc(sizeof(NPC_STATE));
            actor = park2_boss;
            actor->state = npc;
            if (!npc)
            {
                EGSDebugAssert(1, NULL, diagnostic_file_park2, 671);
                DEBUG_OUTPUT(fprintf(stderr, "SF: PARK2 event requires actor state\n"));
                abort();
            }
            NPCGobjInit(park2_boss);
            BossCASInit(park2_boss, 2);
            if (!LevelGetGameObjectMatrix(park2_boss->identity, &matrix))
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: PARK2 event requires actor definition\n"));
                abort();
            }
            actor = park2_boss;
            npc = actor->state;
            actor->runtime_flags[0] |= 0x40;
            park2_boss_state.taunt_ticks = 0;
            park2_boss_state.startup_delay = 180;
            park2_previous_hit_streak = 0;
            prepare();
            actor = park2_boss;
            actor->parameters->health = 0x7FFF;
            actor_id = actor->identity;
            park2_boss_state.attachment_bound = 0;
            CASRequestAction(actor_id, 5);
            actor_id = (uint16)park2_boss->identity;
            park2_boss_state.voice_mode = 0;
            npc_population.scripted[0] = (sint16)(uint16)actor_id;
            break;
        }
        case 5:
            NPCDeactivate((uint16)park2_boss->identity);
            break;
        case 6:
        {
            NPCActivate((uint16)park2_boss->identity);
            if (!park2_boss_state.attachment_bound)
            {
                uint32 boss_id = event->owner;
                sint32 scan_id = boss_id - 1;
                if (scan_id >= 0)
                {
                    LEVEL_OBJECT_TABLE objects = level_object_table();
                    do
                    {
                        GAME_OBJECT *attachment = level_object_from(objects, scan_id)->actor;
                        sint32 id = attachment->identity;
                        uint32 reference_id = level_object_from(objects, id)->reference_id;
                        --scan_id;
                        if (reference_id == boss_id)
                        {
                            anim = attachment->animation;
                            anim->frame = park2_boss->animation->parts[13];
                            attachment->animation->parts = NULL;
                            attachment->animation->flags[1] = 17;
                            anim = attachment->animation;
                            anim->attachment = park2_boss->animation;
                            break;
                        }
                    } while (scan_id >= 0);
                }
                park2_boss_state.attachment_bound = 1;
            }
            break;
        }
        case 10:
            actor = park2_boss;
            if (!(actor->runtime_flags[3] & 2))
                NPCDoAction(actor);
            npc = actor->state;
            npc->flags &= 0xFFFEFFFF;
            update();
            if ((uint8)ready())
            {
                launch(park2_boss->state->sighting.u);
                if (park2_boss_state.voice_mode == 2)
                    random_voice_play_once(&park2_random_voices[5], park2_boss, 2);
                else
                {
                    voice_reply = (uint8)SysSoundIsXAPlaying();
                    if (voice_reply != 0)
                        voice_reply = SysStopXA();
                    random_voice_play_once(&park2_random_voices[4], park2_boss, voice_reply);
                    voice_deadline = scene_update_clock;
                    voice_deadline += park2_random_voices[5].config->interval;
                    park2_random_voices[5].deadline = voice_deadline;
                }
                npc = park2_boss->state;
                park2_boss_state.voice_mode = 2;
                npc->flags |= 0x80000;
            }
            else
            {
                actor = park2_boss;
                npc = actor->state;
                npc->flags &= 0xFFF7FFFF;
                target = actor->target;
                if (target->target_identity == player_actor_index && (sint16)player_actor->parameters->health > 0)
                {
                    if (target->flags & 2)
                    {
                        park2_boss_state.taunt_ticks = 0;
                        random_voice_play_once(&park2_random_voices[5], actor, 2);
                        park2_boss_state.voice_mode = 1;
                        voice_deadline = park2_random_voices[4].config->interval >> 1;
                        voice_deadline += scene_update_clock;
                        park2_random_voices[4].deadline = voice_deadline;
                    }
                    else
                    {
                        taunt_ticks = park2_boss_state.taunt_ticks + 1;
                        park2_boss_state.taunt_ticks = taunt_ticks;
                        if ((sint32)taunt_ticks >= 101)
                        {
                            park2_boss_state.taunt_ticks = 0;
                            random_voice_play_once(&park2_random_voices[6], actor, 0);
                        }
                        park2_boss_state.voice_mode = 0;
                    }
                }
                if (park2_flash_lights[PARK2_BOSS_LIGHT].node)
                {
                    EGSDisplayPointSourceOff(&park2_flash_lights[PARK2_BOSS_LIGHT]);
                    SysStopSong(0, 18);
                    SysPlaySong(0, 19, park2_boss, 0);
                }
            }
            break;
        case 13:
        case 32:
            NPCDoDamage(park2_boss);
            break;
        case 41:
        case 42:
            return;
    }
    if (player_fire.streak != park2_previous_hit_streak)
        park2_previous_hit_streak = player_fire.streak;
    return;
}

static void prepare(void)
{
    uint32 idx, grp;
    const TEXTURE_RESOURCE *tex;
    RENDER_PRIMITIVE *prim;
    FRAME *frame;
    FUNCTION_MARKER(0x80147630, "FULL.PARK2.OVL");
    for (idx = 0; idx < PARK2_PROJECTILE_COUNT; ++idx)
    {
        prim = &park2_projectiles[idx].quad;
        tex = common_texture_groups[COMMON_TEXTURE_EXPLOSION].textures + 2 + (idx & 3);
        EGSDisplayBuildPoly4FT(prim, 0, 0, 0, 0, 0, tex, 1);
        prim->node = NULL;
    }
    for (idx = 0; idx < PARK2_PROJECTILE_COUNT; ++idx)
    {
        frame_create(&park2_projectiles[idx].frame);
        if ((idx & 15) == 3)
        {
            grp = idx >> 4;
            POINT_SOURCE *flash = &park2_flash_lights[grp];
            park2_fire_handles[grp] = 0;
            EGSDisplayPointSourceInit(flash);
            EGSDisplayPointSourceFrame(flash, park2_projectiles[idx].frame);
        }
    }
    for (idx = 0; idx < PARK2_FIRE_LIGHT_COUNT; ++idx)
    {
        PARTICLE_POINT_SOURCE *light = &park2_fire_lights[idx];
        frame_create(&light->frame);
        light->source.frame = light->frame;
        EGSDisplayPointSourceInit(&light->source);
    }
    EGSDisplayPointSourceInit(&park2_flash_lights[PARK2_BOSS_LIGHT]);
    frame = park2_boss->animation->frame;
    park2_flash_lights[PARK2_BOSS_LIGHT].frame = frame;
}

static void update(void)
{
    FUNCTION_MARKER(0x80147A8C, "FULL.PARK2.OVL");
    simulate(&game_camera);
}

static void simulate(CAMERA *camera)
{
    FUNCTION_MARKER(0x80147A94, "FULL.PARK2.OVL");
    uint32 hit = player_burning_phase;
    VIEW *view = required_view(camera, 0x80147AC8);
    view_set_world_matrix(view);
    ACTOR_MOVEMENT *player_motion = player_actor->movement;
    VEC4 player_pos;
    player_pos.u[0] = player_motion->translation.cur[0].u[0];
    player_pos.u[1] = player_motion->translation.cur[0].u[1];
    player_pos.u[2] = player_motion->translation.cur[0].u[2];
    player_pos.u[3] = player_motion->translation.cur[0].u[3];
    for (uint32 idx = 0; idx < PARK2_PROJECTILE_COUNT; ++idx)
    {
        RENDER_PRIMITIVE *prim = &park2_projectiles[idx].quad;
        RENDER_PRIMITIVE *next_prim = &park2_projectiles[idx == 71 ? 0 : idx + 1].quad;
        if (!prim->node)
            continue;
        PARK2_PROJECTILE *projectile = &park2_projectiles[idx];
        FRAME *frame = projectile->frame;
        projectile->vel.v[1] = (sint16)(uint16)(((uint16)projectile->vel.v[1]) - 2u);
        VEC3 pos;
        pos.u[0] = frame->world.t[0];
        uint32 y = projectile->frame->world.t[1];
        pos.u[2] = projectile->frame->world.t[2];
        pos.u[1] = 0 - y;
        uint32 target_y = park2_projectiles[idx].target.u[1];
        sint32 half = park2_half_extent(projectile->vel.v[1]);
        if ((sint32)park2_magnitude(pos.u[1] - target_y) < half)
        {
            park2_projectile_hit((sint32)idx, &pos, view);
            continue;
        }
        uint32 target_x = park2_projectiles[idx].target.u[0];
        half = park2_half_extent(projectile->vel.v[0]);
        uint32 reflect = (sint32)park2_magnitude(projectile->frame->world.t[0] - target_x) < half;
        if (!reflect)
        {
            uint32 target_z = park2_projectiles[idx].target.u[2];
            half = park2_half_extent(projectile->vel.v[2]);
            reflect = (sint32)park2_magnitude(projectile->frame->world.t[2] - target_z) < half;
        }
        if (reflect)
        {
            VEC3 vel;
            vel.u[0] = projectile->vel.v[0];
            vel.u[1] = projectile->vel.v[1];
            vel.u[2] = projectile->vel.v[2];
            VEC3 *n = &park2_projectiles[idx].n;
            park2_reflect_velocity(&vel, n);
            n->u[0] = 0;
            n->u[1] = 0;
            n->u[2] = 0;
            projectile->vel.v[0] = (sint16)(uint16)park2_shift(vel.u[0], 2);
            projectile->vel.v[2] = (sint16)(uint16)park2_shift(vel.u[2], 2);
        }
        projectile_pos(projectile, &pos);
        VEC3 endpoint;
        if (next_prim->node)
        {
            if (idx == 71)
            {
                frame = park2_projectiles[0].frame;
                endpoint.u[0] = frame->world.t[0];
                y = frame->world.t[1];
                endpoint.u[2] = frame->world.t[2];
                endpoint.u[0] += park2_projectiles[0].vel.v[0];
                sint32 vz = park2_projectiles[0].vel.v[2];
                endpoint.u[1] = 0 - y - 2 + park2_projectiles[0].vel.v[1];
                endpoint.u[2] += vz;
            }
            else
                projectile_pos(projectile + 1, &endpoint);
            sint32 gap_x = park2_shift(park2_magnitude(endpoint.u[0] - pos.u[0]), 3);
            sint32 gap_y = park2_shift(park2_magnitude(endpoint.u[1] - pos.u[1]), 3);
            sint32 gap_z = park2_shift(park2_magnitude(endpoint.u[2] - pos.u[2]), 3);
            uint32 interpolate = (projectile->vel.v[0] < 0 ? -projectile->vel.v[0] : (sint32)projectile->vel.v[0]) < gap_x;
            if (!interpolate)
            {
                interpolate = (projectile->vel.v[1] < 0 ? -projectile->vel.v[1] : (sint32)projectile->vel.v[1]) < gap_y;
            }
            if (!interpolate)
            {
                interpolate = (projectile->vel.v[2] < 0 ? -projectile->vel.v[2] : (sint32)projectile->vel.v[2]) < gap_z;
            }
            if (interpolate)
            {
                endpoint.u[0] = pos.u[0] + park2_quarter(endpoint.u[0] - pos.u[0]);
                endpoint.u[1] = pos.u[1] + park2_quarter(endpoint.u[1] - pos.u[1]);
                endpoint.u[2] = pos.u[2] + park2_quarter(endpoint.u[2] - pos.u[2]);
            }
        }
        else
        {
            endpoint.u[0] = pos.u[0];
            endpoint.u[1] = pos.u[1];
            endpoint.u[2] = pos.u[2];
        }
        EGSDisplayTransformWorldToScreen(&endpoint, &endpoint);
        pos.u[0] += projectile->vel.v[0];
        pos.u[1] += projectile->vel.v[1];
        pos.u[2] += projectile->vel.v[2];
        frame = projectile->frame;
        if (frame->node)
            frame_set_position(frame, 0, &pos);
        else
        {
            frame->world.t[0] = pos.u[0];
            projectile->frame->world.t[1] = 0 - pos.u[1];
            projectile->frame->world.t[2] = pos.u[2];
        }
        if ((sint32)endpoint.u[2] <= 0)
        {
            prim->packet.ft4.p[3].xy.xy = 0x04000400;
            prim->packet.ft4.p[2].xy.xy = 0x04000400;
            prim->packet.ft4.p[1].xy.xy = 0x04000400;
            prim->packet.ft4.p[0].xy.xy = 0x04000400;
            continue;
        }
        pos.u[0] += park2_shift((uint32)(sint32)(sint16)(uint16)projectile->vel.v[0], 1);
        pos.u[1] += park2_shift((uint32)(sint32)(sint16)(uint16)projectile->vel.v[1], 1);
        pos.u[2] += park2_shift((uint32)(sint32)(sint16)(uint16)projectile->vel.v[2], 1);
        if (!hit)
        {
            uint32 dist;
            EGSGeometry_GetFuzzyXZDistancePoint2Point(&pos, &player_pos.xyz, &dist);
            if ((sint32)dist < 48)
            {
                hit = 1;
                SysPostMessage(13, 5, 666, ((sint32)player_actor_index), 0, 0, 0, 0);
                random_voice_play_once(&park2_random_voices[3], park2_boss, 0);
            }
        }
        EGSDisplayTransformWorldToScreen(&pos, &pos);
        uint32 dx = pos.u[0] - endpoint.u[0];
        uint32 dy = pos.u[1] - endpoint.u[1];
        uint32 width_shift = 1;
        if (park2_projectiles[idx].n.u[0] || park2_projectiles[idx].n.u[1] || park2_projectiles[idx].n.u[2])
            width_shift = 2;
        uint32 width_x = (sint32)(sint16)park2_shift(dy << 16, 16 + width_shift);
        uint32 width_y = (sint32)(sint16)park2_shift(dx << 16, 16 + width_shift);
        sint32 depth = park2_shift(endpoint.u[2], 2);
        if ((sint32)pos.u[2] < (sint32)endpoint.u[2])
            depth = park2_shift(pos.u[2], 2);
        if (depth < 0)
            depth = 0;
        prim->depth = (3u * depth) >> 2;
        prim->packet.ft4.p[0].xy.xy = park2_pack(endpoint.u[0] - width_x, 0 - endpoint.u[1] - width_y);
        prim->packet.ft4.p[1].xy.xy = park2_pack(endpoint.u[0] + width_x, width_y - endpoint.u[1]);
        prim->packet.ft4.p[2].xy.xy = park2_pack(pos.u[0] - width_x, 0 - pos.u[1] - width_y);
        prim->packet.ft4.p[3].xy.xy = park2_pack(pos.u[0] + width_x, width_y - pos.u[1]);
        uint32 r = randPSX() & 0x7F;
        uint32 g = randPSX() & 0xCF;
        view = required_view(&game_camera, 0x80148280);
        uint32 rgb;
        if (view->flags & 16)
            rgb = (g + 48) << 8;
        else
            rgb = ((randPSX() & 0xFFu) << 16) + ((g + 48) << 8) + 128 + r;
        prim->packet.ft4.rgbc.rgbc = rgb | 0x2C000000;
        prim->packet.ft4.rgbc.code |= 2;
    }
    for (uint32 idx = 0; idx < PARK2_FIRE_LIGHT_COUNT; ++idx)
    {
        if (park2_fire_handles[idx])
        {
            uint32 r = (randPSX() & 31) + 128;
            uint32 g = randPSX() & 31;
            EGSDisplayPointSourceParams(&park2_fire_lights[idx].source, 100, (((r >> 1) + g) << 8) + r);
        }
    }
    if (!hit)
    {
        for (uint32 idx = 0; idx < PARK2_FIRE_LIGHT_COUNT; ++idx)
        {
            if (park2_fire_handles[idx])
            {
                FRAME *light_frame = park2_fire_lights[idx].frame;
                VEC3 fire_pos;
                fire_pos.u[0] = light_frame->world.t[0];
                fire_pos.u[2] = light_frame->world.t[2];
                uint32 dist;
                EGSGeometry_GetFuzzyXZDistancePoint2Point(&fire_pos, &player_pos.xyz, &dist);
                if ((sint32)dist < 48)
                {
                    SysPostMessage(13, 5, 666, ((sint32)player_actor_index), 0, 0, 0, 0);
                    random_voice_play_once(&park2_random_voices[3], park2_boss, 0);
                    return;
                }
            }
        }
    }
    return;
}

static sint32 launch(const uint32 target[4])
{
    FUNCTION_MARKER(0x8014844C, "FULL.PARK2.OVL");
    uint32 idx, floor_y;
    GAME_OBJECT *actor, *player;
    CAMERA *camera;
    VIEW *view;
    RENDER_PRIMITIVE *prim;
    LIST_NODE *packet_node;
    PARK2_PROJECTILE *projectile;
    POINT_SOURCE *light;
    VEC4 origin, target_xz, point;
    uint32 dist, player_y, actor_y;
    uint32 *normal;
    uint32 intensity, r, g, b, radius;
    uint16 coeffs[9];
    VEC3 target_dir, ray_dir, vel;
    sint32 steps, divisor, vy;
    TARGET_RAY ray;
    if (!target)
        return -1;
    idx = park2_projectile_cursor;
    prim = &park2_projectiles[idx].quad;
    packet_node = prim->node;
    projectile = &park2_projectiles[idx];
    if (!packet_node)
    {
        camera = &game_camera;
        if (!CameraGetDisplay(camera, &view))
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: PARK2 launch requires a scene resource\n"));
            abort();
        }
        EGSDisplayAddPoly(view, prim);
    }
    if (!WeaponGetTip(park2_boss, &origin.xyz))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: PARK2 launch requires an actor origin\n"));
        abort();
    }
    origin.u[3] = 0;
    target_dir.v[0] = target[0] - origin.u[0];
    target_dir.v[1] = target[1] - origin.u[1];
    target_dir.v[2] = target[2] - origin.u[2];
    target_xz.u[0] = target[0];
    target_xz.u[2] = target[2];
    EGSGeometry_GetFuzzyXZDistancePoint2Point(&target_xz.xyz, &origin.xyz, &dist);
    actor = park2_boss;
    park2_launch_matrix(actor, coeffs);
    point.u[3] = coeffs[6] | (uint32)coeffs[7] << 16;
    ray_dir.v[0] = -((sint16)coeffs[1]);
    ray_dir.v[2] = -((sint16)coeffs[7]);
    player = player_actor;
    root_coord(player, 0);
    player_y = root_coord(player, 1);
    root_coord(player, 2);
    root_coord(actor, 0);
    actor_y = root_coord(actor, 1);
    root_coord(actor, 2);
    ray_dir.v[1] = player_y - actor_y;
    idx = park2_projectile_cursor;
    ray.origin = &origin;
    ray.vector = &ray_dir;
    ray.actor = 0;
    ray.excluded = NULL;
    ray.include_marked = 0;
    ray.exclusion_present = 0;
    ray.len = 6400;
    ray.miss = 0;
    ray.pos = &park2_projectiles[idx].target;
    ray.n = &actor->target->hit_normal;
    ray.metadata = 0;
    ray.has_window = 0;
    ray.window = 0;
    _LOSPointAlongDirection(&ray);
    idx = park2_projectile_cursor;
    actor = park2_boss;
    floor_y = player_actor->movement->floor_height;
    park2_projectiles[idx].target.u[1] = floor_y;
    normal = park2_projectiles[idx].n.u;
    normal[0] = actor->target->hit_normal.u[0];
    normal[1] = actor->target->hit_normal.u[1];
    normal[2] = actor->target->hit_normal.u[2];
    steps = (sint32)dist / 48;
    divisor = steps + 1;
    if (divisor == 0)
        xport_mips_break(7);
    if (divisor == -1 && target_dir.v[1] == -2147483647 - 1)
        xport_mips_break(6);
    vy = (uint32)(target_dir.v[1] / divisor) + (uint32)steps;
    target_dir.v[1] = 0;
    GTEMath_VectorNormal(&target_dir, &target_dir);
    actor = park2_boss;
    point.u[0] = origin.u[0] + target_dir.v[0];
    point.u[2] = origin.u[2] + target_dir.v[2];
    point.u[1] = origin.u[1] + vy * (uint32)steps;
    AnimateGobjRequestAim(actor, &point, 1, 0);
    park2_launch_matrix(park2_boss, coeffs);
    vel.v[0] = -((sint16)coeffs[1]);
    vel.v[1] = 0;
    vel.v[2] = -((sint16)coeffs[7]);
    GTEMath_VectorNormal(&vel, &vel);
    vel.v[1] = vy;
    vel.v[0] /= 85;
    vel.v[2] /= 85;
    projectile->vel.v[0] = (sint16)(uint16)vel.v[0];
    FRAME *projectile_frame = projectile->frame;
    projectile->vel.v[1] = (sint16)(uint16)vel.v[1];
    projectile->vel.v[2] = (sint16)(uint16)vel.v[2];
    if (projectile_frame->node)
        frame_set_position(projectile_frame, 0, &origin.xyz);
    else
    {
        projectile_frame->world.t[0] = origin.u[0];
        projectile_frame = projectile->frame;
        projectile_frame->world.t[1] = 0 - origin.u[1];
        projectile_frame = projectile->frame;
        projectile_frame->world.t[2] = origin.u[2];
    }
    idx = park2_projectile_cursor;
    prim->packet.ft4.p[3].xy.xy = 0x04000400;
    prim->packet.ft4.p[2].xy.xy = 0x04000400;
    prim->packet.ft4.p[1].xy.xy = 0x04000400;
    prim->packet.ft4.p[0].xy.xy = 0x04000400;
    if ((idx & 15) == 3)
    {
        light = &park2_flash_lights[(sint32)idx >> 4];
        intensity = randPSX() & 0xFFF;
        r = (220 * intensity) >> 12;
        g = (200 * intensity) >> 12;
        b = (160 * intensity) >> 12;
        EGSDisplayPointSourceOn(light);
        radius = randPSX() & 0xFF | 0x100;
        EGSDisplayPointSourceParams(light, radius, (b << 16) + (g << 8) + r);
    }
    if (park2_flash_lights[PARK2_BOSS_LIGHT].node)
    {
        intensity = randPSX() & 0xFFF;
        r = (180 * intensity) >> 12;
        g = (160 * intensity) >> 12;
        b = (120 * intensity) >> 12;
        EGSDisplayPointSourceParams(&park2_flash_lights[PARK2_BOSS_LIGHT], 128, (b << 16) + (g << 8) + r);
    }
    else
        EGSDisplayPointSourceOn(&park2_flash_lights[PARK2_BOSS_LIGHT]);
    idx = park2_projectile_cursor + 1;
    park2_projectile_cursor = idx;
    if ((sint32)idx >= 72)
        park2_projectile_cursor = 0;
    return steps;
}
