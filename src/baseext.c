#include "weapon.h"
#include "particle.h"
#include "damage.h"
#include "level.h"
#include "voice.h"
#include "collision.h"
#include "pickup.h"
#include "baseext.h"
#include "text.h"
#include "target.h"
#include "movie.h"
#include "events.h"

static const MOVIE_RESUME_CALLBACK music_resume;
static const OBJECT_RESULT_CALLBACK key_callback;
static const OBJECT_AMBIENT_CALLBACK ambient_callback;
#include "fog.h"
#include "player.h"
#include "game.h"
#include "save.h"
#include "npc.h"
#include "object.h"

static const INTERACTION_TEXT_CALLBACK locked_text;
static const INTERACTION_TEXT_CALLBACK incomplete_text;
static const INTERACTION_TEXT_CALLBACK description_text;
static const INTERACTION_TEXT_CALLBACK missile_text;

static const char gabrek[] = "Gabrek";

static const char access_text[] = "Missile Access Initiated";
static const char fuel_remaining[] = "%d more explosive%s to plant";
static const char missile_remaining[] = "Missile indexed.\n%d remaining";
static uint8 light_seen;
static sint16 depth_step;
static PARTICLE_WEATHER_PHASE weather;

void baseext_particles_reset(void)
{
    depth_step = 0;
    weather = (PARTICLE_WEATHER_PHASE){0};
}

void baseext_lighting_reset(void)
{
    light_seen = 0;
}

static const TEXTURE_POINT tex_dst[1] = {
    {752, 64},
};

static const TEXTURE_POINT tex_frames[6] = {
    {752, 80 },
    {752, 96 },
    {752, 112},
    {752, 128},
    {752, 144},
    {760, 144},
};

typedef struct
{
    uint32 total;
    uint32 done;
} OBJECTIVE_PROGRESS;

static OBJECTIVE_PROGRESS tanks, missiles;

typedef struct
{
    uint32 control_id;
    uint8 snow_enabled;
    uint8 explosives_warned;
    uint8 missile_warned;
    uint8 music_now;
} BASEEXT_LEVEL_STATE;

static BASEEXT_LEVEL_STATE baseext_level;

void baseext_objectives_reset(void)
{
    baseext_level = (BASEEXT_LEVEL_STATE){0};
    tanks = (OBJECTIVE_PROGRESS){0};
    missiles = (OBJECTIVE_PROGRESS){0};
}

static uint32 alert_deadline;

static sint32 seq_hans_death(void);
static void explosives_hit(sint16 id, sint16 context);
static sint32 iBaseextDetonateExplosives(GAME_OBJECT *actor);
static uint32 iBaseextExplosivesDeath(sint16 reason);
static uint32 detonate(sint16 id, sint16 reason);
static uint32 linked_death(sint16 id, sint16 context, sint16 reason);
static void killed(sint16 id, sint16 context);
static uintptr baseext_wait_for_light(ANIMATION *anim);
static const TIMER_CALLBACK light_timer;
static const TIMER_CALLBACK alert_timer;
static sint32 music(void);
static sint32 alert(uint32 mode);
static uint32 launch(void);
static uint32 SiloMissileStart(uint32 deadline);
static uint32 fired(sint16 id, sint16 weapon_idx);

static const WEAPON_FIRED_CALLBACK fired_callback = {.kind = WEAPON_FIRED_SIGNED_PAIR, .invoke.signed_pair = fired};
static uint32 MovieRewind(void);
static uint32 report(uint32 failure);
static sint32 baseext_iElectronicStopShockSnd(void);
static uint32 plant(sint16 id);
static uint32 illuminate(GAME_OBJECT *actor);
static uint32 interact(sint16 id);
static uint32 blocked(sint16 id);
static void notify(sint16 id);
static uint32 ambience(void);
static void compass(uint8 flag);
static const char *locked(void);
static const char *describe(sint16 id);
static uint32 complete(void);
static uint32 finish(uint32 failure);
static uint32 infiltration(uint32 mode);
static uint32 expire(void);
static uint32 explode(uint32 disabled);
static void explosives_death(sint16 id, sint16 context);
static uint32 iBaseext2Init(uint32 mode);
static sint32 catalogue(void);
static uint32 objective(sint16 objective_idx);
static uint32 accomplish(sint16 objective_idx, MISSION_OBJECTIVE_STATE *objectives);
static void missile_hit(sint16 id, sint16 context);
static void missile_destroyed(sint16 id, sint16 context);
static uint32 scan(sint16 id);
static uint32 access(sint16 id);
static const char *incomplete(uint32 unused, sint16 event);
static const char *missile_description(sint16 id);
static uint32 iBunkerInit(uint32 mode);
static uint32 configure_light(FLASHLIGHT *light);
static uint32 sweep(GAME_OBJECT *actor);
static uint32 stop(GAME_OBJECT *actor);
static sint32 wind(void);
static sint32 ParticleGroupUpdateWind(sint32 angle);
static sint32 ParticleGroupUpdateRain(PARTICLE_EFFECT *effect);
static void LevelLoadCallback(void);
static void ParticleStartSnow(PARTICLE_EFFECT *existing);
static uint32 stop_snow(uint32 prior_reply);
static uint32 release_snow(PARTICLE_EFFECT *effect, uint32 prior_reply);

static sint32 seq_hans_death(void)
{
    uint32 completed, total;
    const char *fmt, *suffix;
    FUNCTION_MARKER(0x801470A0, "FULL.BASEEXT.OVL");
    completed = tanks.done;
    total = tanks.total;
    fmt = "Plant C4 charges at %d%s fuel tank%s";
    suffix = " more";
    return objective_remaining_text(baseext_fuel_objective_text, fmt, suffix, "", completed, total);
}

static void explosives_hit(sint16 id, sint16 context)
{
    uint32 reply;
    LEVEL_OBJECT_TABLE objects;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    sint32 kind;
    FUNCTION_MARKER(0x801470F4, "FULL.BASEEXT.OVL");
    if ((uint32)context != player_actor_index)
    {
        (void)player_actor_index;
        return;
    }
    reply = (uint32)(uint16)id << 16;
    if (baseext_level.explosives_warned)
    {
        (void)reply;
        return;
    }
    reply = 4 * id;
    if (id == 666)
    {
        (void)reply;
        return;
    }
    objects = level_object_table();
    type_idx = level_object_from(objects, id)->definition_index;
    defs = level_definition_table();
    kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
    if (kind != 103 && kind != 88)
    {
        (void)88;
        return;
    }
    baseext_level.explosives_warned = 1;
    {
        SysPlayXA(38, 0, 1);
        return;
    }
}

static sint32 iBaseextDetonateExplosives(GAME_OBJECT *actor)
{
    VEC3 pos;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x801471B4, "FULL.BASEEXT.OVL");
    ObjectBigExplosionFX(actor->identity, &pos, 4096, 5, 10);
    params = actor->parameters;
    if ((sint16)params->health > 0)
        params->health = (uint16)0xFFFF;
    return -1;
}

static uint32 iBaseextExplosivesDeath(sint16 reason)
{
    uint8 pending;
    FUNCTION_MARKER(0x80147210, "FULL.BASEEXT.OVL");
    if ((uint8)SysSoundIsXAPlaying())
        SysStopXA();
    pending = level_mission.failure_pending;
    level_mission.failure_started = 1;
    if (!pending)
    {
        level_mission.failure_pending = 1;
        if (reason != -1)
            LevelMissionFailed(reason, -1, 0);
    }
    ParticleFireWaveDeath();
    return DamageKillAllPeople(((sint32)player_actor_index), 17);
}

static uint32 detonate(sint16 id, sint16 reason)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x801472A0, "FULL.BASEEXT.OVL");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    iBaseextDetonateExplosives(actor);
    iBaseextExplosivesDeath(reason);
    if (((sint16)level_metadata.selected_level) == 10)
        InterfaceCountdownReset(0);
    return 10;
}

static uint32 linked_death(sint16 id, sint16 context, sint16 reason)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    uint32 type_idx;
    GAME_OBJECT *actor;
    GAME_OBJECT *linked;
    sint16 linked_id, matched_id;
    sint32 kind;
    FUNCTION_MARKER(0x8014731C, "FULL.BASEEXT.OVL");
    if (id == 666)
        kind = 666;
    else
    {
        objects = level_object_table();
        type_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
    }
    if (kind == 88)
    {
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        if (actor->flags[0] & 0x20)
        {
            linked = ObjectMatchToRefID(id, 103);
            matched_id = linked->identity;
            if (matched_id != id)
                detonate(matched_id, reason);
        }
        return 1;
    }
    if (kind != 103)
        return 0;
    objects = level_object_table();
    linked_id = (sint16)(uint16)level_object_from(objects, id)->reference_id;
    if (linked_id == -1)
        return 0;
    if (linked_id == 666)
        return 1;
    type_idx = level_object_from(objects, linked_id)->definition_index;
    defs = level_definition_table();
    if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 88)
    {
        detonate(id, reason);
        objects = level_object_table();
        linked = level_object_from(objects, linked_id)->actor;
        DamageGOBJ(-1, context, linked_id, (sint16)linked->parameters->health, 17);
    }
    return 1;
}

static void killed(sint16 id, sint16 context)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    uint32 type_idx;
    uint32 deadline;
    uint32 tick;
    GAME_OBJECT *actor;
    sint32 kind;
    FUNCTION_MARKER(0x80147524, "FULL.BASEEXT.OVL");
    if ((uint8)linked_death(id, context, 0))
    {
        (void)666;
        return;
    }
    if (id == 666)
        kind = 666;
    else
    {
        objects = level_object_table();
        type_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
    }
    if (kind == 33 || kind == 61)
    {
        launch();
        return;
    }
    deadline = alert_deadline;
    if (deadline)
    {
        if (deadline < game_update_clock)
        {
            (void)1;
            return;
        }
    }
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    if (actor->runtime_flags[2] != 2 && kind != 22)
    {
        (void)22;
        return;
    }
    if (deadline == 1)
        deadline = game_update_clock + 12000;
    else
        deadline -= 1200;
    alert_deadline = deadline;
    deadline = alert_deadline;
    tick = game_update_clock;
    if (tick < deadline)
    {
        SysExeTickQueueTimer(&alert_timer, deadline - tick, 0, 1);
        return;
    }
    {
        alert(0);
        return;
    }
}

static uintptr baseext_wait_for_light(ANIMATION *anim)
{
    uintptr reply;
    FUNCTION_MARKER(0x801476CC, "FULL.BASEEXT.OVL");
    if (anim->lighting->color.r + anim->lighting->color.g + anim->lighting->color.b < 4001)
        reply = EGSDisplayQueueInterrupt(&light_timer, 5, (uintptr)anim);
    else
    {
        if (!light_seen)
        {
            EGSDisplayQueueInterrupt(&light_timer, 2, (uintptr)anim);
            light_seen = 1;
            return 1;
        }
        alert_deadline = 1;
        SysExeTickQueueTimer(&alert_timer, 0, 0, 1);
        if ((uint8)SysSoundIsXAPlaying())
            SysStopXA();
        SysPlayXA(177, 0, 1);
        reply = (uint32)alert(0);
    }
    light_seen = 0;
    return reply;
}

static const TIMER_CALLBACK light_timer = {.kind = TIMER_CALLBACK_ANIMATION_UINTPTR, .function.animation_uintptr = baseext_wait_for_light};

static sint32 music(void)
{
    FUNCTION_MARKER(0x801477B8, "FULL.BASEEXT.OVL");
    return SysPlaySong(0, 15, 0, 0);
}

static const MOVIE_RESUME_CALLBACK music_resume = {.kind = MOVIE_RESUME_SIGNED, .invoke.signed_function = music};

static sint32 alert(uint32 mode)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    const OBJECT_PARAMETERS *params;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 player_id;
    sint32 idx = 0, count, kind;
    uint16 text_id;
    FUNCTION_MARKER(0x801477E4, "FULL.BASEEXT.OVL");
    if (!mode)
    {
        text_id = TextStatusMessage(mission_level_alerted_text, 0);
        if (text_id != 0xFFFF)
            TextStringMakeNoise(text_id, 1);
    }
    if (baseext_level.music_now)
        music();
    else
        movie_resume_callback = &music_resume;
    count = level_metadata.object_count;
    if (count > 0)
    {
        do
        {
            objects = level_object_table();
            desc = level_object_from(objects, idx);
            actor = desc->actor;
            if (idx == 666)
                kind = 666;
            else
            {
                type_idx = desc->definition_index;
                defs = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
            }
            if (actor)
            {
                params = actor->parameters;
                if ((sint16)params->health > 0)
                {
                    if (kind == 22)
                    {
                        if (!mode && actor->flags[0] & 0x40)
                            SysPlaySong(0, 20, 0, 0);
                        SysPostMessage(20, 2, 0xFFFE, idx, 0, 0, 0, 0);
                    }
                    else if (kind == 110 && !(actor->flags[0] & 2))
                        SysPostMessage(20, 2, 0xFFFE, idx, 0, 0, 0, 0);
                }
            }
            count = level_metadata.object_count;
            ++idx;
        } while (idx < count);
    }
    SysExeTickQueueTimer(&alert_timer, 0, 0, 0);
    player_id = player_actor_index;
    objects = level_object_table();
    actor = level_object_from(objects, player_id)->actor;
    EGSDisplayQueueInterrupt(&light_timer, 0, (uintptr)actor->animation);
    npc_population.script_alerted = 1;
    alert_deadline = 1;
    return npcSetLevelAlert();
}

static const TIMER_CALLBACK alert_timer = {.kind = TIMER_CALLBACK_UINT32_SINT32, .function.uint32_sint32 = alert};

static uint32 launch(void)
{
    FUNCTION_MARKER(0x80147A10, "FULL.BASEEXT.OVL");
    return SiloMissileStart(alert_deadline);
}

static uint32 SiloMissileStart(uint32 deadline)
{
    FUNCTION_MARKER(0x80147A18, "FULL.BASEEXT.OVL");
    if (!deadline)
        return alert(0);
    if (deadline < game_update_clock)
        return 1;
    return alert(0);
}

static uint32 fired(sint16 id, sint16 weapon_idx)
{
    uint32 flags;
    FUNCTION_MARKER(0x80147A54, "FULL.BASEEXT.OVL");
    flags = weapon_profile((32 * (uint32)weapon_idx) >> 5)->flags;
    if (flags >> 14 & 1)
        return 1;
    if (npc_population.script_alerted)
        return (uint32)(uint16)id << 16;
    if ((uint32)id != player_actor_index)
    {
        if ((uint8)SysSoundIsXAPlaying())
            SysStopXA();
        SysPlayXA(177, 0, 1);
    }
    return launch();
}

static uint32 MovieRewind(void)
{
    FUNCTION_MARKER(0x80147AF0, "FULL.BASEEXT.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 failure)
{
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x80147AF8, "FULL.BASEEXT.OVL");
    if (!failure)
    {
        objectives = mission_objectives_active;
        if (objectives)
        {
            if ((objectives->objectives_completed & 7) == 7)
                return 1;
        }
    }
    objectives_report();
    return 0;
}

static sint32 baseext_iElectronicStopShockSnd(void)
{
    FUNCTION_MARKER(0x80147B58, "FULL.BASEEXT.OVL");
    return SysStopSong(0, 15);
}

static uint32 plant(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    uint32 type_idx;
    uint32 completed;
    uint32 failure;
    GAME_OBJECT *player;
    uint32 len;
    sint32 total, health;
    FUNCTION_MARKER(0x80147B7C, "FULL.BASEEXT.OVL");
    if (id == 666)
        return 666;
    objects = level_object_table();
    type_idx = level_object_from(objects, id)->definition_index;
    defs = level_definition_table();
    if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) != 88)
        return 88;
    completed = tanks.done;
    total = tanks.total;
    completed += 1;
    tanks.done = completed;
    if ((sint32)completed < total)
    {
        objective_interaction_message(fuel_remaining, total - completed);
        seq_hans_death();
        if (tanks.done == 1)
            SysPlayXA(32, 0, 1);
        WeaponSpecialUse(24);
        failure = level_mission.failure_pending;
        if (failure)
            return failure;
        SaveInternalTimer(alert_deadline);
        failure = level_mission.failure_pending;
        if (failure)
            return failure;
        player = player_actor;
        health = (sint16)player->parameters->health;
        if (health <= 0)
            return health;
        if (player->character_animation->mode.kind == 6)
            return 6;
        len = (uint32)strlen(mission_checkpoint_text);
        LevelMissionCtrMsg(mission_checkpoint_text, 2 * len + 24);
        return SaveCreateContinue();
    }
    seq_hans_death();
    WeaponRemove(24);
    SysPlayXA(33, 0, 1);
    if (!level_mission.failure_pending)
        SaveInternalTimer(alert_deadline);
    return LevelObjectiveComplete(0);
}

static uint32 illuminate(GAME_OBJECT *actor)
{
    GAME_OBJECT *light;
    const OBJECT_PARAMETERS *params;
    sint32 health;
    FUNCTION_MARKER(0x80147D50, "FULL.BASEEXT.OVL");
    light = iObjectFindNearbyLight(actor, 107);
    if (!light)
        return 0;
    params = light->parameters;
    health = (sint16)params->health;
    if (health <= 0)
        return health;
    if (!(light->flags[0] & 8))
        return 0;
    return object_light_set_link(light, actor, 0);
}

static uint32 interact(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 linked_id;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    GAME_OBJECT *actor;
    sint32 kind;
    FUNCTION_MARKER(0x80147DBC, "FULL.BASEEXT.OVL");
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    if (linked_id == 0xFFFFFFFF)
        return 3;
    if (linked_id == 666)
        kind = 666;
    else
    {
        type_idx = level_object_from(objects, linked_id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
    }
    if (kind == 125)
    {
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        illuminate(actor);
        SysPlayXA(29, 0, 1);
        if (!level_mission.failure_pending)
            SaveInternalTimer(alert_deadline);
        LevelObjectiveComplete(2);
        return level_mission.failure_pending == 0;
    }
    objects = level_object_table();
    actor = level_object_from(objects, linked_id)->actor;
    return actor->runtime_flags[2] == 9 ? 1 : 3;
}

static uint32 blocked(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 linked_id;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x80147F28, "FULL.BASEEXT.OVL");
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    if (linked_id == 0xFFFFFFFF)
        return 1;
    actor = level_object_from(objects, linked_id)->actor;
    return actor->flags[0] >> 5 & 1;
}

static void notify(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 linked_id;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 active;
    sint32 kind;
    uint32 setting;
    FUNCTION_MARKER(0x80147F98, "FULL.BASEEXT.OVL");
    objects = level_object_table();
    desc = level_object_from(objects, id);
    linked_id = desc->reference_id;
    if (linked_id != 0xFFFFFFFF)
    {
        if (linked_id == 666)
            kind = 666;
        else
        {
            type_idx = level_object_from(objects, linked_id)->definition_index;
            defs = level_definition_table();
            kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
        }
        if (kind == 29)
        {
            LevelObjectiveAdd(2, id, 29);
            return;
        }
        return;
    }
    setting = desc->setting;
    ObjectUpdateAmbientObjectSetting(id, 95);
    active = baseext_level.snow_enabled;
    if (setting == 2)
    {
        if (active)
            return;
        baseext_level.snow_enabled = 1;
        LevelLoadCallback();
        return;
    }
    if (!active)
        return;
    baseext_level.snow_enabled = 0;
    stop_snow(active);
}

static uint32 ambience(void)
{
    FUNCTION_MARKER(0x801480C8, "FULL.BASEEXT.OVL");
    return 28;
}

static void compass(uint8 flag)
{
    FUNCTION_MARKER(0x801480D0, "FULL.BASEEXT.OVL");
    LevelSetDirectionPointerFlag(flag);
}

static const char *locked(void)
{
    FUNCTION_MARKER(0x801480F0, "FULL.BASEEXT.OVL");
    SysPlayXA(26, 0, 1);
    return "Lock Code Required";
}

static const INTERACTION_TEXT_CALLBACK locked_text = {INTERACTION_TEXT_VOID, {.no_args = locked}};

static const char *describe(sint16 id)
{
    sint32 kind;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 type_idx;
    FUNCTION_MARKER(0x80148120, "FULL.BASEEXT.OVL");
    if (id == 666)
        kind = 666;
    else
    {
        desc = level_object_at(id);
        type_idx = desc->definition_index;
        kind = ((sint16)(uint16)level_definition_read(type_idx).classification);
    }
    if (kind == 88)
        return "Place explosive here";
    if (kind == 29 || kind == 124)
        return "Motion Sensor Power";
    return NULL;
}

static const INTERACTION_TEXT_CALLBACK description_text = {INTERACTION_TEXT_IDENTITY, {.identity = describe}};

static uint32 complete(void)
{
    FUNCTION_MARKER(0x801481BC, "FULL.BASEEXT.OVL");
    return finish(level_mission.failure_pending);
}

static uint32 finish(uint32 failure)
{
    FUNCTION_MARKER(0x801481C4, "FULL.BASEEXT.OVL");
    if (!failure)
        SaveInternalTimer(alert_deadline);
    return LevelObjectiveComplete(1);
}

static uint32 infiltration(uint32 mode)
{
    const char *label;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    NPC_STATE *npc;
    uint32 player_id, deadline, reply;
    ANIMATION *player_anim;
    uint32 idx, type_idx, point_count, count, indexed;
    sint32 kind, id;
    FUNCTION_MARKER(0x801481F8, "FULL.BASEEXT.OVL");
    player_id = player_actor_index;
    objects = level_object_table();
    player_anim = level_object_from(objects, player_id)->actor->animation;
    EGSDisplayRegisterFogScrim(&fog_scrim_baseext);
    alert_deadline = 0;
    tanks.total = 0;
    tanks.done = 0;
    baseext_level.explosives_warned = 0;
    baseext_level.snow_enabled = 1;
    LevelLoadCallback();
    particle_system.breath_enabled = ((uint16)1);
    baseext_objective_states[0].objectives.names[0] = baseext_fuel_objective_text;
    mission_objectives_restore(&baseext_objective_states[0], &alert_deadline);
    objectives = mission_objectives_active;
    if (!objectives->objectives_active)
    {
        reply = LevelObjectiveAdd(0, -1, 0);
        reply = LevelObjectiveAdd(1, -1, reply);
        LevelObjectiveAdd(3, -1, reply);
        objectives = mission_objectives_active;
        if (objectives)
            objectives->conditions_active |= 1;
    }
    DamageSetDamagedCallback(explosives_hit);
    damage_on_death(killed);
    LevelSetEOLCallback(MovieRewind);
    LevelSetObjectiveInstructionsCallback(&baseext_completion_callback);
    UseSetLevSpecObjCallback(plant);
    switch_on_decision(interact);
    ObjectSetQuipObjectCallback(blocked);
    level_object_notification_set(&baseext_object_notification);
    ObjectSetAmbientSndIdxCallback(&ambient_callback);
    object_on_trigger(compass);
    SetLockedStringCallback(&locked_text);
    interaction_on_use(&description_text);
    PickupSetKeyCallback(&key_callback);
    WeaponSetTaserHitNpcCallback(&fired_callback);
    EGSDisplayQueueInterrupt(&light_timer, 40, (uintptr)player_anim);
    SysStopSong(0, 28);
    SysStopSong(0, 15);
    deadline = alert_deadline;
    baseext_level.music_now = mode == 3;
    if (deadline)
    {
        if (deadline == 1)
            alert(player_actor != NULL);
        else
            SysExeTickQueueTimer(&alert_timer, (sint32)(deadline - game_update_clock), 0, 1);
    }
    count = level_metadata.object_count;
    baseext_level.music_now = 1;
    idx = 0;
    if ((sint32)count > 0)
    {
        do
        {
            objects = level_object_table();
            desc = level_object_from(objects, idx);
            actor = desc->actor;
            kind = 666;
            if (idx != 666)
            {
                type_idx = desc->definition_index;
                kind = ((sint16)(uint16)level_definition_read(type_idx).classification);
            }
            if (!npc_population.script_alerted && idx != 666)
            {
                objects = level_object_table();
                type_idx = level_object_from(objects, idx)->definition_index;
                if (((sint16)(uint16)level_definition_read(type_idx).classification) == 110)
                {
                    SysPostMessage(20, 2, 65534, idx, 0, 0, 0, 0);
                    goto next_object;
                }
            }
            if (kind == 88)
            {
                tanks.total += 1;
                if (actor->flags[0] & 0x20)
                {
                    anim = actor->animation;
                    tanks.done += 1;
                    anim->flags[0] = (uint8)(anim->flags[0] & 0xF7);
                }
            }
            else if (kind == 100)
            {
                indexed = ((uint32)actor->flags[0] & 0x28) == 0x20;
                missiles.total += 1;
                if (indexed)
                {
                    if (actor->movement != NULL)
                    {
                        point_count = PathGetNumPoints(actor);
                        indexed = (uint8)PathObjectIsAtPoint(actor, point_count - 1) != 0;
                    }
                    if (indexed)
                        missiles.done += 1;
                }
            }
            else if (kind == 95)
            {
                objects = level_object_table();
                if (level_object_from(objects, idx)->reference_id == 0xFFFFFFFF)
                {
                    id = (sint16)idx;
                    if ((uint16)level_object_from(objects, id)->flags & 0x20)
                        notify(id);
                }
            }
        next_object:
            count = level_metadata.object_count;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    if (!mission_objectives_active || !(mission_objectives_active->objectives_completed & 1))
    {
        if (!(player_weapon_mask & 0x01000000))
            WeaponAdd(24, tanks.total);
    }
    seq_hans_death();
    id = npc_population.scripted[0];
    if (id != -1 && id != 666)
    {
        objects = level_object_table();
        desc = level_object_from(objects, id);
        type_idx = desc->definition_index;
        if (((sint16)(uint16)level_definition_read(type_idx).classification) == 1)
        {
            label = gabrek;
            npc = desc->actor->state;
            interface_radar.primary_label = label;
            npc->policy = 11;
        }
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER baseext_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = infiltration};

static uint32 expire(void)
{
    FUNCTION_MARKER(0x80148824, "FULL.BASEEXT.OVL");
    return explode(level_mission.failure_started);
}

static uint32 explode(uint32 disabled)
{
    CAMERA *camera;
    LIST_NODE *node;
    ANIMATION *anim;
    uint32 tag;
    uint32 id;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 type_idx;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x8014882C, "FULL.BASEEXT.OVL");
    if (disabled)
        return disabled;
    camera = &game_camera;
    node = camera->view->scene;
    while (node)
    {
        anim = node->value;
        tag = (uint16)anim->sort_mode;
        id = tag & 0x3FF;
        if (tag & 0x2000 && id != 666)
        {
            desc = level_object_at(id);
            type_idx = desc->definition_index;
            if (((sint16)(uint16)level_definition_read(type_idx).classification) == 88)
            {
                actor = desc->actor;
                if ((sint16)actor->parameters->health > 0)
                    iBaseextDetonateExplosives(actor);
                break;
            }
        }
        node = node->next;
    }
    return iBaseextExplosivesDeath(1);
}

static void explosives_death(sint16 id, sint16 context)
{
    FUNCTION_MARKER(0x80148928, "FULL.BASEEXT.OVL");
    {
        linked_death(id, context, 0);
        return;
    }
}

static uint32 iBaseext2Init(uint32 mode)
{
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    uint32 idx, type_idx;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    sint32 id;
    FUNCTION_MARKER(0x80148958, "FULL.BASEEXT.OVL");
    EGSDisplayRegisterFogScrim(&fog_scrim_baseext);
    baseext_level.explosives_warned = 0;
    InterfaceStartCountdownAfterGameCam(180, 0, expire);
    LevelLoadCallback();
    particle_system.breath_enabled = ((uint16)1);
    mission_objectives_restore(&baseext_objective_states[0], 0);
    SysStopSong(0, 28);
    SysStopSong(0, 15);
    actor = player_actor;
    baseext_level.music_now = mode == 3;
    LevelObjectiveAdd(4, -1, (uint32)alert(actor != 0));
    objectives = mission_objectives_active;
    if (objectives)
        objectives->conditions_active |= 3;
    DamageSetDamagedCallback(explosives_hit);
    damage_on_death(explosives_death);
    LevelSetObjectiveInstructionsCallback(&baseext_completion_callback);
    ObjectSetAmbientSndIdxCallback(&ambient_callback);
    object_on_trigger(compass);
    idx = 0;
    if (((sint32)level_metadata.object_count) > 0)
    {
        do
        {
            id = (sint16)idx;
            if (id != 666)
            {
                objects = level_object_table();
                desc = level_object_from(objects, id);
                type_idx = desc->definition_index;
                if (((sint16)(uint16)level_definition_read(type_idx).classification) == 88)
                {
                    actor = desc->actor;
                    anim = actor->animation;
                    anim->flags[0] = (uint8)(anim->flags[0] & 0xF7);
                    actor->flags[0] = (uint8)(actor->flags[0] | 0x20);
                }
            }
            ++idx;
        } while ((sint16)idx < ((sint32)level_metadata.object_count));
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER baseext2_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = iBaseext2Init};

uint32 baseext_missile_start(GAME_OBJECT *actor)
{
    sint32 id;
    FUNCTION_MARKER(0x80148B58, "FULL.BASEEXT.OVL");
    actor->flags[0] = (uint8)(actor->flags[0] | 8);
    SysPlaySong(0, 13, actor, 0);
    SysPlaySong(0, 11, actor, 0);
    id = actor->identity;
    return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

uint32 BunkerMissileAction(GAME_OBJECT *actor)
{
    uint8 changed = 255;
    uint8 flags;
    sint32 id;
    LEVEL_OBJECT_TABLE objects;
    uint32 linked_id;
    FUNCTION_MARKER(0x80148BD4, "FULL.BASEEXT.OVL");
    PathHandleEx(actor, 1, 1, -1, -1, &changed);
    /* sf-baseext-path-unproduced-change repair */
    if (changed == 255)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: 80148BD4: path update did not produce change status\n"));
        abort();
    }
    if (!changed)
    {
        id = actor->identity;
        return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
    }
    flags = actor->flags[0];
    actor->flags[0] = (uint8)(flags & 0xE7);
    if (flags & 0x40 && !(uint8)UseObjectAlreadyInList(actor->identity))
    {
        id = actor->identity;
        SysPostMessage(18, 5, id, id, 0, 0, 0, 0);
    }
    SysStopSong(0, 11);
    SysPlaySong(0, 12, actor, 0);
    id = actor->identity;
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    if (linked_id == 0xFFFFFFFF)
        return linked_id << 2;
    return baseext_missile_start(level_object_from(objects, linked_id)->actor);
}

static sint32 catalogue(void)
{
    uint32 completed, total;
    const char *fmt, *suffix;
    FUNCTION_MARKER(0x80148D1C, "FULL.BASEEXT.OVL");
    completed = missiles.done;
    total = missiles.total;
    fmt = "Catalog %d%s enemy missile%s";
    suffix = " more";
    return objective_remaining_text(baseext_missile_objective_text, fmt, suffix, "", completed, total);
}

static uint32 objective(sint16 objective_idx)
{
    FUNCTION_MARKER(0x80148D70, "FULL.BASEEXT.OVL");
    return accomplish(objective_idx, mission_objectives_active);
}

static uint32 accomplish(sint16 objective_idx, MISSION_OBJECTIVE_STATE *objectives)
{
    uint32 bit;
    FUNCTION_MARKER(0x80148D78, "FULL.BASEEXT.OVL");
    if (objectives)
    {
        bit = 1u << (objective_idx & 31);
        if (!(objectives->objectives_active & bit))
            LevelObjectiveAdd(objective_idx, -1, 0);
        objectives = mission_objectives_active;
        objectives->objectives_completed |= bit;
    }
    if (!level_mission.failure_pending)
    {
        objectives = mission_objectives_active;
        if (objectives && objectives->objectives_completed & 1)
        {
            SysPostMessage(27, 5, player_actor_index, baseext_level.control_id, 0, 0, 0, 0);
        }
    }
    return LevelObjectiveComplete(objective_idx);
}

static void missile_hit(sint16 id, sint16 context)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 type_idx;
    FUNCTION_MARKER(0x80148E5C, "FULL.BASEEXT.OVL");
    if ((uint32)context != player_actor_index)
    {
        (void)player_actor_index;
        return;
    }
    if (baseext_level.missile_warned)
    {
        (void)((uint32)id << 16);
        return;
    }
    if (id == 666)
    {
        (void)(4 * id);
        return;
    }
    desc = level_object_at(id);
    type_idx = desc->definition_index;
    if (((sint16)(uint16)level_definition_read(type_idx).classification) != 100)
    {
        (void)1;
        return;
    }
    baseext_level.missile_warned = 1;
    {
        SysPlayXA(39, 0, 1);
        return;
    }
}

static void missile_destroyed(sint16 id, sint16 context)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 type_idx;
    VEC3 pos;
    FUNCTION_MARKER(0x80148F10, "FULL.BASEEXT.OVL");
    if (id == 666)
    {
        (void)666;
        return;
    }
    desc = level_object_at(id);
    type_idx = desc->definition_index;
    if (((sint16)(uint16)level_definition_read(type_idx).classification) != 100)
    {
        (void)100;
        return;
    }
    if ((uint8)SysSoundIsXAPlaying())
        SysStopXA();
    level_mission.failure_started = 1;
    LevelMissionFailed(0, -1, 0);
    ParticleFireWaveDeath();
    ObjectBigExplosionFX(id, &pos, 4096, 5, 10);
    {
        DamageKillAllPeople(player_actor_index, 17);
        return;
    }
}

static uint32 scan(sint16 id)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 type_idx;
    uint32 completed;
    uint32 total;
    FUNCTION_MARKER(0x80148FFC, "FULL.BASEEXT.OVL");
    if (id == 666)
        return 666;
    desc = level_object_at(id);
    type_idx = desc->definition_index;
    if (((sint16)(uint16)level_definition_read(type_idx).classification) != 100)
        return 100;
    completed = missiles.done;
    total = missiles.total;
    ++completed;
    missiles.done = completed;
    if ((sint32)completed < (sint32)total)
    {
        objective_interaction_message(missile_remaining, total - completed);
        catalogue();
        if (missiles.done == 1)
        {
            SysSoundQueueXA(-1, 34);
            return StringContactMeiXingMsg();
        }
        return 1;
    }
    catalogue();
    SysPlayXA(35, 0, 1);
    return objective(0);
}

static uint32 access(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 linked_id, type_idx;
    GAME_OBJECT *actor;
    sint32 kind;
    FUNCTION_MARKER(0x80149100, "FULL.BASEEXT.OVL");
    objects = level_object_table();
    desc = level_object_from(objects, id);
    linked_id = desc->reference_id;
    if (linked_id == 0xFFFFFFFF)
        return 3;
    if (linked_id == 666)
        kind = 666;
    else
    {
        type_idx = level_object_from(objects, linked_id)->definition_index;
        kind = ((sint16)(uint16)level_definition_read(type_idx).classification);
    }
    if (kind == 18)
    {
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        illuminate(actor);
        return 1;
    }
    if (kind != 100)
        return 3;
    objects = level_object_table();
    GAME_OBJECT *missile = level_object_from(objects, linked_id)->actor;
    baseext_missile_start(missile);
    TextStatusMessage(access_text, 0);
    return 0;
}

static const char *incomplete(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80149234, "FULL.BASEEXT.OVL");
    if (event != 12)
        return NULL;
    SysPlayXA(76, 0, 1);
    return "Objectives Incomplete";
}

static const INTERACTION_TEXT_CALLBACK incomplete_text = {INTERACTION_TEXT_WORD_EVENT, {.word_event = incomplete}};

static const char *missile_description(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 linked_id, type_idx;
    sint32 kind;
    FUNCTION_MARKER(0x8014927C, "FULL.BASEEXT.OVL");
    if (id != 666)
    {
        desc = level_object_at(id);
        type_idx = desc->definition_index;
        if (((sint16)(uint16)level_definition_read(type_idx).classification) == 100)
            return "SS-23 Missile";
    }
    objects = level_object_table();
    desc = level_object_from(objects, id);
    if (desc->actor->runtime_flags[2] != 14)
        return NULL;
    linked_id = desc->reference_id;
    if (linked_id == 0xFFFFFFFF)
        return NULL;
    if (linked_id == 666)
        kind = 666;
    else
    {
        type_idx = level_object_from(objects, linked_id)->definition_index;
        kind = ((sint16)(uint16)level_definition_read(type_idx).classification);
    }
    if (kind == 100)
        return "Missile Access Control";
    if (kind == 12)
        return "Elevator Call Switch";
    return NULL;
}

static const INTERACTION_TEXT_CALLBACK missile_text = {INTERACTION_TEXT_IDENTITY, {.identity = missile_description}};

static uint32 iBunkerInit(uint32 mode)
{
    TEXTURE_ANIMATION *tex;
    GAME_OBJECT *actor;
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 idx;
    LEVEL_DEFINITION_TABLE defs;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 type_idx, count, flags;
    sint32 kind;
    FUNCTION_MARKER(0x801493CC, "FULL.BASEEXT.OVL");
    tex = EGSDisplayInitTextureAnimation(tex_dst, tex_frames, 6, 3, 0);
    tex->height = 16;
    tex->width = 16;
    baseext_level.control_id = 0xFFFFFFFF;
    missiles.total = 0;
    missiles.done = 0;
    baseext_level.missile_warned = 0;
    baseext_objective_states[1].objectives.names[0] = baseext_missile_objective_text;
    mission_objectives_restore(&baseext_objective_states[1], 0);
    SysStopSong(0, 28);
    SysStopSong(0, 15);
    actor = player_actor;
    baseext_level.music_now = mode == 3;
    alert(actor != 0);
    objectives = mission_objectives_active;
    if (!objectives->objectives_active)
    {
        LevelObjectiveAdd(1, -1, LevelObjectiveAdd(0, -1, 0));
        objectives = mission_objectives_active;
        if (objectives)
            objectives->conditions_active |= 1;
    }
    DamageSetDamagedCallback(missile_hit);
    damage_on_death(missile_destroyed);
    LevelSetObjectiveInstructionsCallback(&baseext_completion_callback);
    UseSetLevSpecObjCallback(scan);
    switch_on_decision(access);
    SetLockedStringCallback(&incomplete_text);
    interaction_on_use(&missile_text);
    idx = 0;
    if (((sint32)level_metadata.object_count) > 0)
    {
        defs = level_definition_table();
        objects = level_object_table();
        do
        {
            desc = level_object_from(objects, idx);
            actor = desc->actor;
            kind = 666;
            if (idx != 666)
            {
                type_idx = desc->definition_index;
                kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
            }
            if (kind == 100)
            {
                flags = actor->flags[0] & 0x28;
                missiles.total += 1;
                if (flags == 0x20)
                    missiles.done += 1;
            }
            else if (kind == 12)
                baseext_level.control_id = idx;
            count = level_metadata.object_count;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    catalogue();
    default_hit_material = 2;
    sound_set_offset(100);
    return 2;
}

const LEVEL_INITIALIZER bunker_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = iBunkerInit};

static uint32 configure_light(FLASHLIGHT *light)
{
    FUNCTION_MARKER(0x80149658, "FULL.BASEEXT.OVL");
    flashlight_init(light);
    flashlight_set_params(light, 120, 14, 4);
    light->mask = 255;
    return 255;
}

static uint32 sweep(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *motion;
    LEVEL_OBJECT_TABLE objects;
    FLASHLIGHT *light;
    sint16 id;
    FUNCTION_MARKER(0x801496A0, "FULL.BASEEXT.OVL");
    MovementAddGobj(actor);
    motion = actor->movement;
    motion->rotation.next[2].u[0] = 0;
    motion->rotation.next[2].u[1] = 0x000E38E3;
    motion->rotation.next[2].u[2] = 0;
    /* sf-baseext-private-vector-fourth repair */
    motion->rotation.next[2].u[3] = 0;
    id = actor->identity;
    objects = level_object_table();
    light = level_object_from(objects, id)->flashlight;
    return flashlight_on(light);
}

static uint32 stop(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    FUNCTION_MARKER(0x80149734, "FULL.BASEEXT.OVL");
    MovementRemoveGobj(actor);
    desc = level_object_at(actor->identity);
    return flashlight_off(desc->flashlight);
}

intptr ALERTLIGHTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80149790, "FULL.BASEEXT.OVL");
    uint32 opcode;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    uint32 flags;
    ANIMATION *anim;
    FLASHLIGHT *light;
    sint32 health;
    opcode = event->kind;
    desc = level_object_at(event->owner);
    actor = desc->actor;
    if (opcode - 2 >= 41)
        return (opcode - 2) * 4;
    switch (opcode)
    {
        case 2:
            LevelCreateGOBJ(actor->identity, 0);
            actor->runtime_flags[2] = (uint8)12;
            TargetInitGobj(actor, &baseext_target_control, 0);
            anim = actor->animation;
            actor->character_animation = NULL;
            actor->runtime_flags[1] = (uint8)160;
            anim->parts = NULL;
            anim = actor->animation;
            anim->flags[1] = 23;
            actor->flags[0] = (uint8)((actor->flags[0] | 2) & 0x3F);
            MovementGobjInit(actor, 0, NULL, NULL, 0);
            PhysicsGobjBasicInit(actor, 0x2000, 1);
            CollisionGobjBasicInit(actor, (sint32)actor->movement->translation.cur[0].u[1], 1638, 4096, 2048, 0);
            light = memory_alloc(sizeof(*light));
            desc = level_object_at(actor->identity);
            desc->flashlight = light;
            configure_light(light);
            anim = actor->animation;
            flashlight_set_matrix(light, &anim->frame->world, 0);
            return (intptr)anim;
        case 5:
            flags = actor->flags[0];
            actor->flags[0] = (uint8)(flags & 0xBF);
            if ((sint16)actor->parameters->health > 0 && flags & 2)
                stop(actor);
            return (uint32)CobjRemoveBulletCollisionBoxGobj(actor);
        case 6:
            flags = actor->flags[0];
            flags |= 0x40;
            actor->flags[0] = (uint8)flags;
            if ((sint16)actor->parameters->health > 0 && flags & 2)
                sweep(actor);
            return (uint32)CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
        case 13:
        case 42:
            health = (sint16)actor->parameters->health;
            if (health > 0)
                return (uint32)health;
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            actor->flags[0] = (uint8)(actor->flags[0] & 0xFD);
            return stop(actor);
        case 20:
            health = (sint16)actor->parameters->health;
            if (health <= 0)
                return (uint32)health;
            flags = actor->flags[0] ^ 2;
            actor->flags[0] = (uint8)flags;
            if (flags & 2)
            {
                animation_hide_detail(actor->animation);
                if (actor->flags[0] & 0x40)
                    return sweep(actor);
                return (uint32)0;
            }
            animation_show_detail(actor->animation);
            if (actor->flags[0] & 0x40)
                return stop(actor);
            return (uint32)0;
        default:
            return 0x80149A4C;
    }
}

uint32 SPOTLIGHTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80149A64, "FULL.BASEEXT.OVL");
    GAME_OBJECT *actor;
    uint32 opcode, flags, pos_coord, phase_flags, active_flags;
    ANIMATION *anim;
    ACTOR_MOVEMENT *motion;
    FRAME *frame;
    uint32 old_x;
    uint32 old_y;
    uint32 old_z;
    FLASHLIGHT *light;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    ACTOR_MOVEMENT *current_motion;
    sint32 health, id;
    uint8 changed;
    opcode = event->kind;
    desc = level_object_at(event->owner);
    actor = desc->actor;
    if (opcode - 2 >= 41)
        return (opcode - 2) * 4;
    switch (opcode)
    {
        case 2:
            LevelCreateGOBJ(actor->identity, 0);
            actor->runtime_flags[2] = (uint8)12;
            TargetInitGobj(actor, &baseext_target_control, 0);
            anim = actor->animation;
            actor->character_animation = NULL;
            actor->runtime_flags[1] = (uint8)200;
            anim->parts = NULL;
            anim = actor->animation;
            anim->flags[1] = (uint8)28;
            anim = actor->animation;
            anim->flags[3] = (uint8)(anim->flags[3] | 1);
            actor->flags[0] = (uint8)((actor->flags[0] | 2) & 0x3F);
            if (actor->animation->flags[2] & 8)
                actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
            PathSetupEX(actor, 1);
            motion = actor->movement;
            if (motion)
            {
                PathGetPoint(actor, 0, &motion->translation.cur[0].xyz);
                motion = actor->movement;
                motion->translation.cur[0].u[1] = 0 - motion->translation.cur[0].u[1];
            }
            light = memory_alloc(sizeof(*light));
            desc = level_object_at(actor->identity);
            desc->flashlight = light;
            flashlight_init(light);
            anim = actor->animation;
            flashlight_set_matrix(light, &anim->frame->world, 0);
            flashlight_set_params(light, 150, 12, 6);
            phase_flags = actor->flags[1] & 0x80 | 12;
            actor->flags[1] = (uint8)phase_flags;
            return phase_flags;
        case 5:
            flags = actor->flags[0];
            actor->flags[0] = (uint8)(flags & 0xBF);
            if ((sint16)actor->parameters->health > 0 && flags & 2)
            {
                desc = level_object_at(actor->identity);
                flashlight_off(desc->flashlight);
            }
            return CobjRemoveBulletCollisionBoxGobj(actor);
        case 6:
            flags = actor->flags[0];
            flags |= 0x40;
            actor->flags[0] = (uint8)flags;
            if ((sint16)actor->parameters->health > 0 && flags & 2)
            {
                desc = level_object_at(actor->identity);
                flashlight_on(desc->flashlight);
                id = actor->identity;
                SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
            }
            return CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
        case 10:
            if (((sint16)actor->parameters->health) <= 0 || !(actor->flags[0] & 2))
            {
                phase_flags = actor->flags[1] & 0x80 | (actor->flags[1] & 0x7F) - 1 & 0x7F;
                actor->flags[1] = (uint8)phase_flags;
                if (!(phase_flags & 0x7F))
                    return 0;
            }
            frame = actor->animation->frame;
            motion = actor->movement;
            old_x = frame->world.t[0];
            old_y = frame->world.t[1];
            old_z = frame->world.t[2];
            frame->world.t[0] = motion->translation.cur[0].u[0];
            frame->world.t[1] = motion->translation.cur[0].u[1];
            frame->world.t[2] = motion->translation.cur[0].u[2];
            PathHandleEx(actor, 1, 0, -1, -1, &changed);
            pos_coord = frame->world.t[0];
            pos_coord += actor->movement->move_request.u[0];
            frame->world.t[0] = pos_coord;
            pos_coord = frame->world.t[1];
            pos_coord += actor->movement->move_request.u[1];
            frame->world.t[1] = pos_coord;
            pos_coord = frame->world.t[2];
            pos_coord += actor->movement->move_request.u[2];
            frame->world.t[2] = pos_coord;
            actor->movement->move_request.u[0] = 0;
            actor->movement->move_request.u[1] = 0;
            actor->movement->move_request.u[2] = 0;
            current_motion = actor->movement;
            current_motion->translation.cur[0].u[0] = frame->world.t[0];
            current_motion = actor->movement;
            current_motion->translation.cur[0].u[1] = frame->world.t[1];
            current_motion = actor->movement;
            current_motion->translation.cur[0].u[2] = frame->world.t[2];
            frame->world.t[0] = old_x;
            frame->world.t[1] = old_y;
            frame->world.t[2] = old_z;
            frame_look_at_point(frame, NULL, &motion->translation.cur[0].xyz, 0);
            if (!(actor->flags[0] & 0x40))
                return 0;
            id = actor->identity;
            return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
        case 13:
        case 42:
            health = (sint16)actor->parameters->health;
            if (health > 0)
                return health;
            animation_show_detail(actor->animation);
            actor->animation->parts = NULL;
            actor->animation->flags[1] = (uint8)20;
            flags = actor->flags[0];
            active_flags = flags & 0xFD;
            if (!(flags & 2))
                return active_flags;
            actor->flags[0] = (uint8)active_flags;
            desc = level_object_at(actor->identity);
            return flashlight_off(desc->flashlight);
        case 20:
            health = (sint16)actor->parameters->health;
            if (health <= 0)
                return health;
            flags = actor->flags[0] ^ 2;
            actor->flags[0] = (uint8)flags;
            if (flags & 2)
            {
                actor->animation->parts = NULL;
                actor->animation->flags[1] = (uint8)28;
                if (!(actor->flags[0] & 0x40))
                    return 0;
                desc = level_object_at(actor->identity);
                return flashlight_on(desc->flashlight);
            }
            actor->animation->parts = NULL;
            actor->animation->flags[1] = (uint8)20;
            if (!(actor->flags[0] & 0x40))
                return 0;
            desc = level_object_at(actor->identity);
            return flashlight_off(desc->flashlight);
        default:
            return 0x8014A07C;
    }
}

void baseext_object_event(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8014A098, "FULL.BASEEXT.OVL");
    uint32 opcode;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    OBJECT_PARAMETERS *params;
    MISSION_OBJECTIVE_STATE *objectives;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    opcode = event->kind;
    desc = level_object_at(event->owner);
    actor = desc->actor;
    if (opcode - 2 >= 41)
        return;
    switch (opcode)
    {
        case 2:
            actor->runtime_flags[2] = (uint8)0;
            LevelCreateGOBJ(actor->identity, 0);
            params = actor->parameters;
            params->capacity = (uint16)0x7FFF;
            params->health = (uint16)0x7FFF;
            actor->animation->parts = NULL;
            actor->animation->flags[1] = (uint8)23;
            anim = actor->animation;
            anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
            master = actor->animation->master;
            master->flags |= 0x8000;
            anim = actor->animation;
            anim->flags[3] = (uint8)(anim->flags[3] | 8);
            return;
        case 5:
            if (((sint16)actor->parameters->health) > 0)
                CobjRemoveCollisionBoxGobj(actor);
            return;
        case 6:
            if (((sint16)actor->parameters->health) > 0)
                CobjAddCollisionBoxGobj(actor, 1, 0, 0, 1);
            return;
        case 26:
            if (((sint16)actor->parameters->health) <= 0)
                return;
            objectives = mission_objectives_active;
            if (objectives)
            {
                if (objectives->objectives_completed & 4)
                    return;
            }
            launch();
            if (level_mission.failure_pending)
                return;
            LevelMissionFailed(2, 28, 1);
            return;
        case 42:
            if (((sint16)actor->parameters->health) > 0)
                return;
        case 20:
        case 21:
            anim = actor->animation;
            if (anim->flags[2] & 8)
                animation_show_detail(anim);
            else
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            params = actor->parameters;
            params->health = (uint16)0xFFFF;
            return;
        default:
            return;
    }
}

static sint32 wind(void)
{
    FUNCTION_MARKER(0x8014A2C4, "FULL.BASEEXT.OVL");
    return ParticleGroupUpdateWind((sint32)weather.wind_angle);
}

static sint32 ParticleGroupUpdateWind(sint32 angle)
{
    sint32 angle_cos, variation_sin, phase, amplitude, phase_cos;
    uint32 wind_angle;
    sint32 z;
    FUNCTION_MARKER(0x8014A2CC, "FULL.BASEEXT.OVL");
    angle_cos = rcos(angle);
    variation_sin = rsin((sint32)weather.wind_variation);
    phase = (variation_sin >> 5) + 512;
    amplitude = (sint32)((uint32)variation_sin + (uint32)angle_cos + 0x4000) >> 6;
    phase_cos = rcos(phase);
    z = (sint32)((uint32)amplitude * (uint32)rsin(phase)) >> 12;
    wind_angle = weather.wind_angle;
    weather.wind_variation += 4;
    weather.wind_angle = wind_angle + 3;
    particle_system.wind_x = (sint32)((uint32)amplitude * (uint32)phase_cos) >> 12;
    particle_system.wind_z = z;
    return z;
}

static sint32 ParticleGroupUpdateRain(PARTICLE_EFFECT *effect)
{
    sint32 phase_sin;
    uint32 accel, phase, variation;
    FUNCTION_MARKER(0x8014A394, "FULL.BASEEXT.OVL");
    phase_sin = rsin((sint32)weather.rain_phase);
    accel = (phase_sin >> 3) + (rsin((sint32)weather.rain_variation) >> 3) - 24576;
    phase = weather.rain_phase;
    variation = weather.rain_variation;
    effect->acceleration = (sint16)accel;
    weather.rain_phase = phase + 192;
    weather.rain_variation = variation + 256;
    return wind();
}

static void LevelLoadCallback(void)
{
    FUNCTION_MARKER(0x8014A424, "FULL.BASEEXT.OVL");
    ParticleStartSnow(particle_system.snow_effect);
}

static void ParticleStartSnow(PARTICLE_EFFECT *existing)
{
    VEC4 velocity;
    VEC4 bounds, pos;
    uint32 player_id;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *motion;
    PARTICLE_EFFECT *effect;
    FUNCTION_MARKER(0x8014A42C, "FULL.BASEEXT.OVL");
    if (existing)
        return;
    bounds.u[0] = particle_weather_extent.u[0];
    bounds.u[1] = particle_weather_extent.u[1];
    bounds.u[2] = particle_weather_extent.u[2];
    bounds.u[3] = particle_weather_extent.u[3];
    player_id = player_actor_index;
    velocity.u[0] = particle_weather_velocity.u[0];
    velocity.u[1] = particle_weather_velocity.u[1];
    velocity.u[2] = particle_weather_velocity.u[2];
    velocity.u[3] = particle_weather_velocity.u[3];
    actor = level_object_at(player_id)->actor;
    motion = actor->movement;
    pos.u[0] = motion->translation.cur[0].u[0];
    pos.u[1] = motion->translation.cur[0].u[1];
    pos.u[2] = motion->translation.cur[0].u[2];
    pos.u[3] = motion->translation.cur[0].u[3];
    pos.u[1] = 755;
    particle_emitter.flags = 512;
    ParticleInitEmitterMask(&pos.xyz, &bounds);
    SetXACallbackFunction(1365, 1023, 255);
    ParticleInitLifeColor(3, 0xFFFFFF);
    ParticleInitDirection(&velocity.xyz, 0, 0);
    effect = ParticlePoolAllocate(80, 0);
    if (!effect)
        return;
    effect->scale = (uint8)8;
    effect->acceleration = (sint16)-2630;
    effect->parameter = (sint16)0;
    effect->update = 2;
    effect->geometry = 0;
    ParticleStart(effect, 80);
    effect->geometry = 5;
    particle_system.snow_effect = effect;
}

static uint32 stop_snow(uint32 prior_reply)
{
    FUNCTION_MARKER(0x8014A59C, "FULL.BASEEXT.OVL");
    return release_snow(particle_system.snow_effect, prior_reply);
}

static uint32 release_snow(PARTICLE_EFFECT *effect, uint32 prior_reply)
{
    uint32 reply;
    FUNCTION_MARKER(0x8014A5A4, "FULL.BASEEXT.OVL");
    if (!effect)
        return prior_reply;
    reply = ParticleGroupFree(effect, prior_reply);
    particle_system.snow_effect = NULL;
    return reply;
}

uint32 ParticleUpdateSnow(PARTICLE_EFFECT *effect)
{
    PARTICLE *particle;
    VIEW *view;
    ANIMATION_LIGHTING *lighting;
    uint32 trig, center_x, center_z, player_id, camera_y, jitter, pos_coord, order_depth;
    VEC3 scr;
    uint32 x, y, color, wind_z;
    sint32 idx, brightness, fall_step, floor_y, forward_z, transition, depth, z_shift, shade, angle, look_y;
    FUNCTION_MARKER(0x8014A5D0, "FULL.BASEEXT.OVL");
    /* sf-baseext-camera-output-error repair */
    if (!CameraGetDisplay(&game_camera, &view))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: 8014A5D0: camera object was not produced\n"));
        abort();
    }
    idx = effect->head;
    ParticleGroupUpdateRain(effect);
    player_id = player_actor_index;
    lighting = level_object_at(player_id)->actor->animation->lighting;
    brightness = lighting->color.r;
    brightness += lighting->color.g;
    brightness += lighting->color.b;
    brightness >>= 1;
    fall_step = (effect->acceleration >> 12) + (effect->acceleration >> 13);
    if (brightness >= 4097)
        brightness = 4096;
    brightness = (brightness >> 7) + 16;
    floor_y = particle_system.floor_height < 0 ? 0 : particle_floor_levels[(uint32)((sint16)level_metadata.selected_level)].heights[0];
    center_x = view->frame->world.t[0];
    camera_y = view->frame->world.t[1];
    center_z = view->frame->world.t[2];
    camera_y = 0 - camera_y;
    look_y = view->frame->world.m[1][2];
    look_y = 0u - look_y;
    center_x += (view->frame->world.m[0][2] >> 2) - (view->frame->world.m[0][2] >> 4);
    forward_z = (sint16)(uint32)((uint16)view->frame->world.m[2][2]);
    z_shift = (forward_z >> 2) - (forward_z >> 4);
    center_z += z_shift;
    if (idx < 0)
        return z_shift;
    do
    {
        particle = &particle_system.particles[idx];
        if (((sint32)particle->position.u[1]) < floor_y)
        {
            hd_effect_reset(&particle->render);
            jitter = randPSX();
            particle->position.u[1] = floor_y + 4u * idx + 500;
            particle->position.u[0] = center_x + (jitter & 1023) - 511;
            jitter = randPSX();
            particle->position.u[2] = center_z + (jitter & 1023) - 511;
        }
        pos_coord = particle->position.u[0];
        if ((sint32)pos_coord < (sint32)(center_x - 511))
        {
            hd_effect_reset(&particle->render);
            particle->position.u[0] = pos_coord + 1023;
        }
        pos_coord = particle->position.u[0];
        if ((sint32)(center_x + 511) < (sint32)pos_coord)
        {
            hd_effect_reset(&particle->render);
            particle->position.u[0] = pos_coord - 1023;
        }
        pos_coord = particle->position.u[2];
        if ((sint32)pos_coord < (sint32)(center_z - 511))
        {
            hd_effect_reset(&particle->render);
            particle->position.u[2] = pos_coord + 1023;
        }
        pos_coord = particle->position.u[2];
        if ((sint32)(center_z + 511) < (sint32)pos_coord)
        {
            hd_effect_reset(&particle->render);
            particle->position.u[2] = pos_coord - 1023;
        }
        angle = particle->phase;
        particle->position.u[0] += (uint32)((sint32)(particle_system.wind_x - idx + 40) >> 4);
        particle->position.u[1] = particle->position.u[1] + fall_step - ((idx - 40) >> 4);
        angle += particle->step;
        wind_z = particle_system.wind_z;
        particle->phase = (uint16)angle;
        angle = (sint16)angle;
        particle->position.u[2] += (uint32)((sint32)(wind_z - idx + 40) >> 4);
        EGSDisplayTransformWorldToScreen(&particle->position.xyz, &scr);
        depth = scr.u[2];
        if (particle_system.direction_pointer_flag)
        {
            transition = depth_step;
            depth = 2048;
            if (transition < 16)
            {
                ++transition;
                depth_step = (sint16)(uint16)transition;
                depth = (sint32)((uint32)transition << 16) >> 9;
                depth = (uint32)depth + 2048;
            }
        }
        else
        {
            transition = depth_step;
            if (transition > 0)
            {
                --transition;
                depth_step = (sint16)(uint16)transition;
                depth = (uint32)depth + (uint32)((sint32)((uint32)transition << 16) >> 9);
            }
            depth_step = 0;
        }
        order_depth = (depth >> 2) - (depth >> 4);
        order_depth += (uint32)((sint8)effect->depth_bias) - 16;
        particle->visual.primitive.depth = ((sint32)order_depth < 0 ? 0 : order_depth);
        if (depth >= 2049)
            depth = 2048;
        shade = ((uint32)((sint32)((uint32)brightness * (uint32)((sint32)(2048u - depth) >> 3)) >> 6)) + 16;
        if (shade >= 256)
            shade = 255;
        color = ((uint32)shade << 16) + ((uint32)shade << 8) + shade;
        trig = rcos(angle);
        x = scr.u[0] + ((sint32)trig >> 11);
        trig = rsin(angle);
        y = scr.u[1] + ((sint32)trig >> 11);
        particle->visual.primitive.packet.f3.p[0].xy = (x & 0xFFFF) - (y << 16);
        trig = rcos((sint32)(angle + ((uint32)particle->vertices[1].polar.angle)));
        x = scr.u[0] + ((sint32)trig >> 11);
        trig = rsin((sint32)(angle + ((uint32)particle->vertices[1].polar.angle)));
        y = scr.u[1] + ((sint32)trig >> 11);
        particle->visual.primitive.packet.f3.p[1].xy = (x & 0xFFFF) - (y << 16);
        trig = rcos((sint32)(angle + ((uint32)particle->vertices[2].polar.angle)));
        x = scr.u[0] + ((sint32)trig >> 11);
        trig = rsin((sint32)(angle + ((uint32)particle->vertices[2].polar.angle)));
        y = scr.u[1] + ((sint32)trig >> 11);
        particle->visual.primitive.packet.f3.p[2].xy = (x & 0xFFFF) - (y << 16);
        particle->visual.primitive.packet.f3.rgbc.rgbc = color & 0xFFFFFF | 0x20000000;
        particle->visual.primitive.packet.f3.rgbc.code = (uint8)(particle->visual.primitive.packet.f3.rgbc.code | 2);
        VECTORF render_center = {(sint32)particle->position.u[0], -(float)(sint32)particle->position.u[1], (sint32)particle->position.u[2]};
        sint32 render_angles[3] = {angle, angle + particle->vertices[1].polar.angle, angle + particle->vertices[2].polar.angle};
        hd_billboard_capture(&particle->render, &render_center, 2, render_angles, color);
        idx = particle->next;
    } while (idx >= 0);
    return (uint32)idx << 1;
}

const LEVEL_OBJECT_NOTIFICATION baseext_object_notification = {
    LEVEL_NOTIFICATION_INDEX,
    {.index = notify},
};

const LEVEL_COMPLETION_CALLBACK baseext_completion_callback = {LEVEL_COMPLETION_SIGNED, {.signed_call = baseext_iElectronicStopShockSnd}};

static const OBJECT_AMBIENT_CALLBACK ambient_callback = {OBJECT_AMBIENT_UNSIGNED, {.unsigned_call = ambience}};

static const OBJECT_RESULT_CALLBACK key_callback = {OBJECT_RESULT_NO_ARGUMENT, {.no_argument = complete}};
