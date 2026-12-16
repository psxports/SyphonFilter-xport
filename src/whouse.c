#include "hmd.h"
#include "particle.h"
#include "damage.h"
#include "voice.h"
#include "camera.h"
#include "psx_spu.h"
#include "object.h"
#include "whouse.h"
#include "collision.h"
#include "target.h"
#include "movie.h"
#include "events.h"

static const MOVIE_RESUME_CALLBACK continuation;
#include "level.h"
static const OBJECT_RESULT_CALLBACK whouse_bomb_action;
static const OBJECT_RESULT_CALLBACK whouse_movie_callback;
static const OBJECT_AMBIENT_CALLBACK whouse_ambient_callback;
#include "game.h"
#include "save.h"
#include "npc.h"
#include "runtime.h"

static const char carrier_remaining_message[] = "Viral carrier tagged. %d remaining";

static const INTERACTION_TEXT_CALLBACK blank_text;
static const INTERACTION_TEXT_CALLBACK description_text;
static const INTERACTION_TEXT_CALLBACK prompt_text;

static const char whouse_erikson_name[] = "Erikson";

static const VEC4 whouse_shake_amplitude = {
    .u = {0, 6, 0, 0}
};

typedef struct
{
    uint16 total;
    uint16 completed;
} OBJECTIVE_PROGRESS;

static OBJECTIVE_PROGRESS viral_carriers;

typedef struct
{
    uint32 active_count;
    uint32 sound;
} WHOUSE_PLATFORM_CONTROL;

static WHOUSE_PLATFORM_CONTROL whouse_platform;

typedef struct
{
    uint16 extraction_identity;
    uint8 intro_voice_played;
} WHOUSE_MISSION_CONTROL;

static WHOUSE_MISSION_CONTROL whouse_mission;

void whouse_objectives_reset(void)
{
    viral_carriers = (OBJECTIVE_PROGRESS){0};
    whouse_platform = (WHOUSE_PLATFORM_CONTROL){0};
    whouse_mission = (WHOUSE_MISSION_CONTROL){0};
}

static uint32 detonate(void);
static uint32 music(void);
static sint32 silence(void);
static uint32 escape(uint32 phase);
static sint32 instructions(void);
static void damaged(sint16 victim, sint16 other);
static void killed(sint16 object_index, sint16 context);
static uint32 progress(void);
static uint32 report(uint32 blocked);
static uint32 tag(sint16 object_index);
static uint32 unlock(sint16 object_index);
static intptr trigger(sint16 object_index);
static uint32 extract(void);
static uint32 teleport(sint16 identity, sint16 sector);
static sint32 locked(void);
static const char *EGSDisplayGetDefaultCamera(void);
static const char *describe(sint16 event);
static uint32 iWhouseInit(void);
static uint32 PLATFORMObjDispatch(void);
static uint32 completion(MISSION_OBJECTIVE_STATE *objectives);
static const char *prompt(sint16 event);
static uint32 containment(void);

static uint32 detonate(void)
{
    uint32 reply;
    FUNCTION_MARKER(0x80146EB0, "FULL.WHOUSE.OVL");
    if ((sint16)player_actor->parameters->health > 0)
        level_mission.failure_voice = 273;
    reply = level_mission.failure_pending;
    if (reply == 0)
        reply = LevelMissionFailed(0, -1, 0);
    GameCameraShakeStart(0, 5, 1, &camera_explosion_shake_amplitude, 0, NULL, reply);
    EGSDisplaySetFlashTime(10);
    ParticleFireWaveDeath();
    return DamageKillAllPeople(((sint32)player_actor_index), 17);
}

static uint32 music(void)
{
    FUNCTION_MARKER(0x80146F54, "FULL.WHOUSE.OVL");
    SysPlaySong(0, 7, 0, 0);
    return SysSoundPlayPeriodicSong(0, 24);
}

static const MOVIE_RESUME_CALLBACK continuation = {.kind = MOVIE_RESUME_UNSIGNED, .invoke.unsigned_function = music};

static sint32 silence(void)
{
    FUNCTION_MARKER(0x80146F8C, "FULL.WHOUSE.OVL");
    SysStopSong(0, 7);
    return SysStopSong(0, 24);
}

static uint32 escape(uint32 phase)
{
    MISSION_OBJECTIVE_STATE *objectives;
    sint16 delay;
    FUNCTION_MARKER(0x80146FBC, "FULL.WHOUSE.OVL");
    npc_population.script_alerted = 1;
    npcSetLevelAlert();
    mission_objectives_restore(&whouse_objective_states[0], 0);
    objectives = mission_objectives_active;
    if (objectives->objectives_active == 0)
    {
        LevelObjectiveAdd(0, -1, 0);
        objectives = mission_objectives_active;
        if (objectives)
        {
            sint32 count = objectives->conditions.count;
            uint32 condition_idx = 0;
            if (count > 0)
            {
                do
                {
                    objectives->conditions_active |= (uint32)1 << (condition_idx & 31);
                    ++condition_idx;
                } while ((sint32)condition_idx < count);
            }
        }
        delay = 900;
    }
    else
        delay = GetStereoMode() / 20;
    InterfaceStartCountdownAfterGameCam(delay, 0, detonate);
    if (phase == 3)
        music();
    else
        movie_resume_callback = &continuation;
    object_loop_sound_suppressed = 1;
    LevelSetObjectiveInstructionsCallback(&whouse_completion_callback);
    default_hit_material = 20;
    return 20;
}

const LEVEL_INITIALIZER inwhouse_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = escape};

static sint32 instructions(void)
{
    sint32 completed, total;
    const char *format, *unit;
    FUNCTION_MARKER(0x80147128, "FULL.WHOUSE.OVL");
    completed = (sint16)viral_carriers.completed;
    total = (sint16)viral_carriers.total;
    format = "Locate and tag %d%s viral carrier%s";
    unit = " remaining";
    return objective_remaining_text(whouse_carrier_objective_text, format, unit, "", completed, total);
}

static void damaged(sint16 victim, sint16 other)
{
    uint32 victim_id = victim;
    uint32 offset;
    GAME_OBJECT *actor;
    LEVEL_OBJECT_TABLE objects;
    sint16 object_idx;
    FUNCTION_MARKER(0x8014717C, "FULL.WHOUSE.OVL");
    if ((uint32)other != player_actor_index)
    {
        (void)player_actor_index;
        return;
    }
    if (whouse_mission.intro_voice_played)
    {
        (void)(victim_id << 16);
        return;
    }
    object_idx = (sint16)victim_id;
    offset = (uint32)object_idx << 2;
    if (object_idx != npc_population.scripted[0])
    {
        (void)offset;
        return;
    }
    objects = level_object_table();
    actor = level_object_from(objects, object_idx)->actor;
    if (actor->flags[0] & 0x20)
    {
        (void)1;
        return;
    }
    whouse_mission.intro_voice_played = (uint8)1;
    {
        SysPlayXA(128, 0, 1);
        return;
    }
}

static void killed(sint16 object_index, sint16 context)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 tagged;
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x80147220, "FULL.WHOUSE.OVL");
    if (object_index != npc_population.scripted[0])
    {
        (void)(sint32)npc_population.scripted[0];
        return;
    }
    objects = level_object_table();
    actor = level_object_from(objects, object_index)->actor;
    tagged = actor->flags[0] & 0x20;
    if (tagged)
    {
        (void)tagged;
        return;
    }
    if (SysSoundIsXAPlaying() & 0xFF)
        SysStopXA();
    objectives = mission_objectives_active;
    if (objectives)
    {
        objectives->objectives_failed |= 1;
    }
    {
        LevelMissionFailed(0, 129, 0);
        return;
    }
}

static uint32 progress(void)
{
    FUNCTION_MARKER(0x801472D4, "FULL.WHOUSE.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 blocked)
{
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x801472DC, "FULL.WHOUSE.OVL");
    if (!blocked)
    {
        objectives = mission_objectives_active;
        if (objectives)
        {
            if (objectives->objectives_completed & 4 && objectives->objectives_completed & 1)
                return 1;
        }
    }
    objectives_report();
    return 0;
}

static uint32 tag(sint16 object_index)
{
    sint32 kind = 666, total;
    sint16 completed;
    uint16 next;
    uint32 failure;
    GAME_OBJECT *player;
    FUNCTION_MARKER(0x80147334, "FULL.WHOUSE.OVL");
    if (object_index != 666)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        uint32 definition_idx = level_object_from(objects, object_index)->definition_index;
        LEVEL_DEFINITION_TABLE types = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
    }
    if (kind != 89)
        return 89;
    next = viral_carriers.completed + 1;
    total = (sint16)viral_carriers.total;
    viral_carriers.completed = next;
    completed = (sint16)next;
    if (completed < total)
    {
        objective_interaction_message(carrier_remaining_message, total - completed);
        instructions();
        if ((sint16)viral_carriers.completed == 1 && ((sint16)level_metadata.selected_level) == 14)
        {
            SysSoundQueueXA(-1, 126);
            GameSysSetLetterBoxMode(1);
            JoystickDeactivate();
            CASRequestAction(((sint32)player_actor_index), 92);
            game_session.scripted = 1;
        }
        failure = level_mission.failure_pending;
        if (failure)
            return failure;
        player = player_actor;
        {
            sint32 health = (sint16)player->parameters->health;
            if (health <= 0)
                return health;
        }
        if (player->character_animation->mode.kind == 6)
            return 6;
        {
            uint32 length = (uint32)strlen(mission_checkpoint_text);
            LevelMissionCtrMsg(mission_checkpoint_text, (length << 1) + 24);
        }
        return SaveCreateContinue();
    }
    instructions();
    if (((sint16)level_metadata.selected_level) == 15)
    {
        SysSoundQueueXA(-1, 131);
        GameSysSetLetterBoxMode(1);
        JoystickDeactivate();
        CASRequestAction(((sint32)player_actor_index), 92);
        game_session.scripted = 1;
    }
    return LevelObjectiveComplete(2);
}

static uint32 unlock(sint16 object_index)
{
    sint32 kind = 666, count;
    uint32 object_idx = 0;
    FUNCTION_MARKER(0x80147538, "FULL.WHOUSE.OVL");
    if (object_index != 666)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        uint32 definition_idx = level_object_from(objects, object_index)->definition_index;
        LEVEL_DEFINITION_TABLE types = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
    }
    if (kind != 36 && kind != 123)
        return 3;
    count = level_metadata.object_count;
    electric_fence_enabled = 0;
    if (count > 0)
    {
        do
        {
            if (object_idx != 666)
            {
                LEVEL_OBJECT_TABLE objects = level_object_table();
                uint32 definition_idx = level_object_from(objects, object_idx)->definition_index;
                LEVEL_DEFINITION_TABLE types = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(types, definition_idx).classification) == 96)
                    SysPostMessage(27, 4, object_index, object_idx, 0, 0, 0, 0);
            }
            count = level_metadata.object_count;
            ++object_idx;
        } while ((sint32)object_idx < count);
    }
    LevelObjectiveComplete(1);
    return 0;
}

static intptr trigger(sint16 object_index)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    sint32 npc_id;
    FUNCTION_MARKER(0x80147690, "FULL.WHOUSE.OVL");
    objects = level_object_table();
    desc = level_object_from(objects, object_index);
    if (level_mission.failure_pending)
        return (intptr)desc;
    npc_id = npc_population.scripted[0];
    if (desc->reference_id != (uint32)npc_id)
        return (uint32)npc_id;
    return ObjectDoMovieEx("WHOUSE", 45, object_index, object_index);
}

static uint32 extract(void)
{
    FUNCTION_MARKER(0x80147708, "FULL.WHOUSE.OVL");
    return teleport(((sint16)whouse_mission.extraction_identity), ((sint16)level_current_sector));
}

static uint32 teleport(sint16 identity, sint16 sector)
{
    FUNCTION_MARKER(0x80147718, "FULL.WHOUSE.OVL");
    LEVEL_OBJECT_TABLE table;
    GAME_OBJECT *actor;
    MISSION_OBJECTIVE_STATE *objectives;
    ObjectTeleportPlayer(identity, sector);
    GameCameraRequestCutToBehind();
    CASRequestAction(npc_population.scripted[0], 86);
    identity = npc_population.scripted[0];
    table = level_object_table();
    actor = level_object_from(table, identity)->actor;
    actor->flags[0] = (uint8)(actor->flags[0] | 32);
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 8);
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        objectives->conditions_active &= ~1;
    }
    return LevelObjectiveComplete(0);
}

static sint32 locked(void)
{
    FUNCTION_MARKER(0x801477C8, "FULL.WHOUSE.OVL");
    return electric_fence_enabled ? 33 : -1;
}

static const char *EGSDisplayGetDefaultCamera(void)
{
    FUNCTION_MARKER(0x801477E8, "FULL.WHOUSE.OVL");
    return "";
}

static const INTERACTION_TEXT_CALLBACK blank_text = {INTERACTION_TEXT_VOID, {.no_args = EGSDisplayGetDefaultCamera}};

static const char *describe(sint16 event)
{
    FUNCTION_MARKER(0x801477F8, "FULL.WHOUSE.OVL");
    if (event == 0)
        return "";
    if (event == 3)
        return "Erikson";
    if (event == 4)
        return "Power Switch";
    return NULL;
}

static const INTERACTION_TEXT_CALLBACK description_text = {INTERACTION_TEXT_EVENT, {.event = describe}};

static uint32 iWhouseInit(void)
{
    const char *label;
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 objective_reply, extraction_id;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    uint32 definition_idx;
    LEVEL_DEFINITION_TABLE types;
    uint32 object_idx = 0;
    sint32 object_count, npc_id;
    FUNCTION_MARKER(0x80147848, "FULL.WHOUSE.OVL");
    whouse_mission.extraction_identity = (uint16)0xFFFF;
    viral_carriers.total = 0;
    viral_carriers.completed = 0;
    whouse_mission.intro_voice_played = (uint8)0;
    npc_population.script_alerted = 1;
    npcSetLevelAlert();
    whouse_objective_states[1].objectives.names[2] = whouse_carrier_objective_text;
    mission_objectives_restore(&whouse_objective_states[1], 0);
    objectives = mission_objectives_active;
    if (objectives->objectives_active == 0)
    {
        objective_reply = LevelObjectiveAdd(0, -1, 0);
        objective_reply = LevelObjectiveAdd(1, -1, objective_reply);
        objective_reply = LevelObjectiveAdd(2, -1, objective_reply);
        LevelObjectiveAdd(3, -1, objective_reply);
        objectives = mission_objectives_active;
        if (objectives)
        {
            sint32 condition_count = objectives->conditions.count;
            uint32 condition_idx = 0;
            if (condition_count > 0)
            {
                do
                {
                    objectives->conditions_active |= (uint32)1 << (condition_idx & 31);
                    ++condition_idx;
                } while ((sint32)condition_idx < condition_count);
            }
        }
    }
    DamageSetDamagedCallback(damaged);
    damage_on_death(killed);
    LevelSetEOLCallback(progress);
    object_on_bomb(&whouse_bomb_action);
    switch_on_decision(unlock);
    level_object_notification_set(&whouse_object_notification);
    ObjectSetMovieDoneCallback(&whouse_movie_callback);
    ObjectSetAmbientSndIdxCallback(&whouse_ambient_callback);
    SetLockedStringCallback(&blank_text);
    interaction_on_use(&description_text);
    object_count = level_metadata.object_count;
    if (object_count > 0)
    {
        do
        {
            sint32 kind = 666;
            objects = level_object_table();
            desc = level_object_from(objects, object_idx);
            actor = desc->actor;
            if (object_idx != 666)
            {
                definition_idx = desc->definition_index;
                types = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
            }
            if (kind == 89)
            {
                uint16 total = viral_carriers.total + 1;
                viral_carriers.total = total;
                if ((sint16)total == 1)
                    hmd_select(actor->animation);
                if (actor->flags[0] & 0x20)
                {
                    viral_carriers.completed = (uint16)(viral_carriers.completed + 1);
                }
            }
            else if ((kind == 36 || kind == 123) && actor->flags[0] & 0x20)
                electric_fence_enabled = 0;
            object_count = level_metadata.object_count;
            ++object_idx;
        } while ((sint32)object_idx < object_count);
    }
    instructions();
    npc_id = npc_population.scripted[0];
    if (npc_id != -1)
    {
        objects = level_object_table();
        actor = level_object_from(objects, npc_id)->actor;
        if (actor->runtime_flags[2] == 2)
        {
            if (mission_objectives_active && mission_objectives_active->objectives_completed & 1)
            {
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            }
            else
            {
                label = whouse_erikson_name;
                interface_radar.primary_label = label;
            }
            npc_id = npc_population.scripted[0];
            objects = level_object_table();
            extraction_id = level_object_from(objects, npc_id)->reference_id;
            whouse_mission.extraction_identity = (uint16)extraction_id;
        }
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER whouse_level_initializer = {.kind = LEVEL_INITIALIZER_NO_PHASE, .invoke.no_phase = iWhouseInit};

static uint32 PLATFORMObjDispatch(void)
{
    FUNCTION_MARKER(0x80147C18, "FULL.WHOUSE.OVL");
    return completion(mission_objectives_active);
}

static uint32 completion(MISSION_OBJECTIVE_STATE *objectives)
{
    FUNCTION_MARKER(0x80147C20, "FULL.WHOUSE.OVL");
    if (objectives != 0 && (objectives->objectives_completed & 4) != 0)
    {
        SysPlayXA(132, 0, 1);
        return 1;
    }
    objectives_report();
    return 0;
}

static const char *prompt(sint16 event)
{
    FUNCTION_MARKER(0x80147C70, "FULL.WHOUSE.OVL");
    return event == 0 ? "" : NULL;
}

static const INTERACTION_TEXT_CALLBACK prompt_text = {INTERACTION_TEXT_EVENT, {.event = prompt}};

static uint32 containment(void)
{
    uint32 object_idx = 0;
    sint32 object_count;
    FUNCTION_MARKER(0x80147C90, "FULL.WHOUSE.OVL");
    viral_carriers.total = 0;
    viral_carriers.completed = 0;
    npc_population.script_alerted = 1;
    npcSetLevelAlert();
    whouse_objective_states[1].objectives.names[2] = whouse_carrier_objective_text;
    mission_objectives_restore(&whouse_objective_states[1], 0);
    if (mission_objectives_active->objectives_active == 0)
    {
        LevelObjectiveAdd(3, -1, LevelObjectiveAdd(2, -1, 0));
    }
    LevelSetEOLCallback(PLATFORMObjDispatch);
    object_on_bomb(&whouse_bomb_action);
    interaction_on_use(&prompt_text);
    object_count = level_metadata.object_count;
    electric_fence_enabled = 0;
    if (object_count > 0)
    {
        do
        {
            LEVEL_OBJECT_TABLE objects = level_object_table();
            LEVEL_OBJECT_DESCRIPTOR *desc = level_object_from(objects, object_idx);
            GAME_OBJECT *actor = desc->actor;
            sint32 kind = 666;
            if (object_idx != 666)
            {
                uint32 definition_idx = desc->definition_index;
                LEVEL_DEFINITION_TABLE types = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
            }
            if (kind == 89)
            {
                uint16 total = viral_carriers.total + 1;
                viral_carriers.total = total;
                if ((sint16)total == 1)
                    hmd_select(actor->animation);
                if (actor->flags[0] & 0x20)
                {
                    viral_carriers.completed = (uint16)(viral_carriers.completed + 1);
                }
            }
            object_count = level_metadata.object_count;
            ++object_idx;
        } while ((sint32)object_idx < object_count);
    }
    instructions();
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER whouse2_level_initializer = {.kind = LEVEL_INITIALIZER_NO_PHASE, .invoke.no_phase = containment};

uint32 whouse_platform_event(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80147E68, "FULL.WHOUSE.OVL");
    uint32 object_idx = event->owner;
    uint32 kind = event->kind;
    LEVEL_OBJECT_DESCRIPTOR *desc = level_object_at(object_idx);
    GAME_OBJECT *actor = desc->actor;
    ACTOR_MOVEMENT *movement;
    ANIMATION *anim;
    FRAME *frame;
    uint32 phase, component, event_offset, active_count;
    sint16 actor_id;
    switch (kind)
    {
        case 2:
            actor->runtime_flags[2] = (uint8)0;
            LevelCreateGOBJ(actor->identity, 0);
            PathSetupEX(actor, 1);
            actor->flags[1] = (uint8)(actor->movement != 0 ? (uint32)actor->flags[1] | 128 : (uint32)actor->flags[1] & 127);
            anim = actor->animation;
            actor->flags[0] = (uint8)0;
            actor->flags[1] = (uint8)(actor->flags[1] & 0xF8);
            anim->flags[1] = 64;
            MovementGobjInit(actor, 0, NULL, NULL, 0);
            PhysicsGobjBasicInit(actor, 8192, 1);
            CollisionGobjBasicInit(actor, (sint32)actor->movement->translation.cur[0].u[1], 1638, 2048, 1, 3072);
            whouse_platform.active_count = 0;
            whouse_platform.sound = 31;
            return 31;
        case 5:
            return CobjRemoveCollisionBoxGobj(actor);
        case 6:
            if ((actor->flags[1] & 7) < 2)
            {
                actor->flags[0] = (uint8)0;
                actor->mode = scene_update_clock;
            }
            return CobjAddCollisionBoxGobj(actor, 1, 0, 1, 1);
        case 10:
            movement = actor->movement;
            if (movement == 0)
                return 0x80147ECC;
            phase = actor->flags[1] & 7;
            if (phase == 1)
            {
                sint32 duration = 13;
                actor->flags[0] = (uint8)(actor->flags[0] + 1);
                if (((uint32)actor->flags[1] & 128) != 0)
                {
                    sint32 path_duration = PathGetVelocity(actor);
                    uint64 converted = psx_double_bits(__floatsidf(path_duration));
                    duration = __fixdfsi(psx_double_value(converted));
                }
                if (actor->flags[0] >= duration)
                {
                    VEC3 pos;
                    actor->flags[1] = (uint8)(actor->flags[1] & 0xF8 | 2);
                    movement = actor->movement;
                    component = movement->rotation.next[3].u[0];
                    movement->rotation.next[3].u[0] = component;
                    movement = actor->movement;
                    component = movement->rotation.next[3].u[1];
                    movement->rotation.next[3].u[1] = component;
                    movement = actor->movement;
                    component = movement->rotation.next[3].u[2];
                    movement->rotation.next[3].u[2] = component + 93206;
                    PathGetPoint(actor, 1, &pos);
                    movement = actor->movement;
                    actor->mode = pos.v[1];
                    movement->floor_height = pos.v[1];
                }
                else if (((uint32)actor->flags[0] & 1) != 0)
                {
                    uint32 impulse = ((uint32)actor->flags[0] & 2) != 0 ? 0xFFFB05B1 : 326223;
                    movement = actor->movement;
                    component = movement->rotation.next[3].u[0];
                    movement->rotation.next[3].u[0] = component;
                    movement = actor->movement;
                    component = movement->rotation.next[3].u[1];
                    movement->rotation.next[3].u[1] = component;
                    movement = actor->movement;
                    component = movement->rotation.next[3].u[2];
                    movement->rotation.next[3].u[2] = component + impulse;
                }
            }
            else
            {
                uint32 in_second_phase = 0;
                if (phase == 2)
                {
                    in_second_phase = ((sint32)movement->translation.cur[0].u[1]) < (sint32)(movement->floor_height + 75);
                }
                if (in_second_phase != 0)
                {
                    VEC4 linear, angular;
                    linear.u[0] = movement->translation.cur[3].u[0];
                    linear.u[1] = movement->translation.cur[3].u[1];
                    linear.u[2] = movement->translation.cur[3].u[2];
                    linear.u[3] = movement->translation.cur[3].u[3];
                    movement = actor->movement;
                    angular.u[0] = movement->rotation.cur[3].u[0];
                    angular.u[1] = movement->rotation.cur[3].u[1];
                    angular.u[2] = movement->rotation.cur[3].u[2];
                    angular.u[3] = movement->rotation.cur[3].u[3];
                    if (linear.u[1] < 10001 && angular.u[2] == 0)
                    {
                        actor->flags[1] = (uint8)(actor->flags[1] & 0xF8 | 3);
                        movement = actor->movement;
                        component = movement->rotation.next[3].u[0];
                        movement->rotation.next[3].u[0] = component;
                        movement = actor->movement;
                        component = movement->rotation.next[3].u[1];
                        movement->rotation.next[3].u[1] = component;
                        movement = actor->movement;
                        active_count = whouse_platform.active_count - 1;
                        component = movement->rotation.next[3].u[2];
                        whouse_platform.active_count = active_count;
                        movement->rotation.next[3].u[2] = component + 0xFFF1C71D;
                        if ((sint32)active_count <= 0)
                            whouse_platform.active_count = 0;
                        SysPlaySong(0, 1, actor, 0);
                    }
                }
                else if ((actor->flags[1] & 7) == 3)
                {
                    uint32 ready = 0;
                    movement = actor->movement;
                    if (movement->contact_updated != 0 && (movement->flags & 0x100000) != 0 || movement->physics_enabled == 0)
                    {
                        if (movement->translation.cur[2].u[0] + 8192 < 16385 && movement->translation.cur[2].u[1] + 8192 < 16385 && movement->translation.cur[2].u[2] + 8192 < 16385)
                            ready = 1;
                    }
                    if (ready != 0)
                    {
                        frame = actor->animation->frame;
                        frame->world.m[0][1] = 0;
                        frame->world.m[2][1] = 0;
                        frame->world.m[1][0] = 0;
                        frame->world.m[1][2] = 0;
                        MatrixNormal(&frame->world, &frame->world);
                        (void)(uint16)frame->world.m[2][2];
                        actor->flags[1] = (uint8)(actor->flags[1] & 0xF8 | 4);
                        MovementRemoveGobj(actor);
                        return 1;
                    }
                }
            }
            actor_id = actor->identity;
            return SysPostMessage(10, 4, actor_id, actor_id, 0, 0, 0, 0);
        case 26:
            phase = actor->flags[1] & 7;
            if (phase != 0)
                return phase;
            actor->flags[0] = (uint8)0;
            actor->flags[1] = (uint8)(actor->flags[1] & 0xF8 | 1);
            MovementAddGobj(actor);
            actor_id = actor->identity;
            SysPostMessage(10, 4, actor_id, actor_id, 0, 0, 0, 0);
            SysPlaySong(0, whouse_platform.sound, actor, 0);
            whouse_platform.sound = ((sint32)whouse_platform.sound < 37 ? whouse_platform.sound + 1 : 31);
            frame = actor->animation->frame;
            GameCameraShakeStart(&whouse_camera_shake, 20, 1, &whouse_shake_amplitude, frame, NULL, (intptr)frame);
            active_count = whouse_platform.active_count + 1;
            whouse_platform.active_count = active_count;
            return active_count;
        default:
            event_offset = kind - 2;
            if (event_offset < 25)
                return 0x80148484;
            return event_offset << 2;
    }
}

const LEVEL_OBJECT_NOTIFICATION whouse_object_notification = {
    LEVEL_NOTIFICATION_INDEX_INTPTR,
    {.index_intptr = trigger},
};

const LEVEL_COMPLETION_CALLBACK whouse_completion_callback = {LEVEL_COMPLETION_SIGNED, {.signed_call = silence}};

static const OBJECT_RESULT_CALLBACK whouse_movie_callback = {OBJECT_RESULT_NO_ARGUMENT, {.no_argument = extract}};

static const OBJECT_AMBIENT_CALLBACK whouse_ambient_callback = {OBJECT_AMBIENT_SIGNED, {.signed_call = locked}};

static const OBJECT_RESULT_CALLBACK whouse_bomb_action = {OBJECT_RESULT_INDEX, {.index = tag}};
