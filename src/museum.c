#include "level.h"
#include "voice.h"
#include "collision.h"
#include "camera.h"
#include "object.h"
#include "target.h"
#include "movie.h"
#include "events.h"

static const MOVIE_RESUME_CALLBACK continuation;
static const OBJECT_RESULT_CALLBACK museum_key_callback;
static const OBJECT_RESULT_CALLBACK museum_movie_callback;
static const OBJECT_AMBIENT_CALLBACK museum_ambient_callback;
#include "damage.h"
#include "weapon.h"
#include "runtime.h"
#include "game.h"
#include "save.h"
#include "museum.h"
#include "npc.h"
#include "common.h"

static const NPC_IDENTITY_CALLBACK museum_combat_callback;

static const INTERACTION_TEXT_CALLBACK locked_text;
static const INTERACTION_TEXT_CALLBACK description_text;

MUSEUM_LEVEL_STATE museum_level;

static const char museum_benton_name[] = "Benton";

intptr museum_object_event(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);

static uint32 alert(void);
static uint32 alarm(sint32 id, LEVEL_OBJECT_TABLE objects);
static uint32 museum_fail_objective(uint32 condition);
static const TIMER_CALLBACK museum_fail_objective_timer;
static void damage(sint16 victim, sint16 source_id);
static void killed(sint16 victim, sint16 source_id);
static uint32 music(void);
static uint32 progress(void);
static uint32 report(uint32 pending);
static uintptr combat(uint32 id);
static uintptr engage(uint32 actor_id, uint32 pending);
static uint32 signal(sint16 id);
static uint32 available(sint16 id);
static uint32 trigger(uint32 id);
static uint32 movie(uint32 actor_id, uint32 pending);
static uint32 transition(uint32 id);
static uint32 teleport(uint32 id, sint32 subject_id);
static sint32 action(sint16 id);
static const char *locked(sint16 id);
static const char *describe(sint16 id, sint16 mode);
static uint32 checkpoint(sint16 id);
static uint32 fired(uint32 weapon);

static const WEAPON_FIRED_CALLBACK museum_fired_callback = {.kind = WEAPON_FIRED_UNSIGNED_KIND, .invoke.unsigned_kind = fired};
static uint32 iCave2Init(uint32 weapon, uint32 pending);
static uint32 museum_level_init(uint32 mode);
static uint32 identity(uint32 reply);

intptr museum_object_event(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    uint32 id;
    uint32 code;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 flags;
    uint32 height;
    uint32 dispatch_idx;
    VEC3 pos;
    FUNCTION_MARKER(0x8014797C, "FULL.MUSEUM.OVL");
    id = event->owner;
    code = event->kind;
    objects = level_object_table();
    dispatch_idx = code - 2;
    actor = level_object_from(objects, id)->actor;
    if (dispatch_idx >= 41)
        return dispatch_idx << 2;
    switch (code)
    {
        case 2:
            LevelCreateGOBJ(actor->identity, 0);
            actor->runtime_flags[2] = (uint8)3;
            TargetInitGobj(actor, &museum_target_control, 0);
            actor->character_animation = NULL;
            actor->flags[0] = (uint8)(actor->flags[0] & 0x77);
            actor->flags[1] = (uint8)(actor->flags[1] & 0xF8);
            MovementGobjInit(actor, 0, NULL, NULL, 0);
            PhysicsGobjBasicInit(actor, 0x10000, 1);
            CollisionGobjBasicInit(actor, (sint32)actor->movement->translation.cur[0].u[1], 0x666, 0x1000, 0x800, 0xC00);
            anim = actor->animation;
            anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
            master = actor->animation->master;
            flags = master->flags | 0x8000;
            master->flags = flags;
            return flags;
        case 5:
            CobjRemoveBulletCollisionBoxGobj(actor);
            return (uint32)CobjRemoveCollisionBoxGobj(actor);
        case 6:
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            return (uint32)CobjAddCollisionBoxGobj(actor, 1, 0, 1, 0);
        case 41:
            pos.v[0] = actor->animation->frame->world.t[0];
            height = actor->animation->frame->world.t[1];
            pos.v[2] = actor->animation->frame->world.t[2];
            height = 0 - height;
            XASSERT(snapshot);
            snapshot->height = height;
            return (intptr)snapshot;
        case 42:
            pos.v[0] = actor->animation->frame->world.t[0];
            pos.v[1] = actor->animation->frame->world.t[1];
            pos.v[2] = actor->animation->frame->world.t[2];
            XASSERT(snapshot);
            pos.v[1] = snapshot->height;
            return (uint32)frame_set_position(actor->animation->frame, 0, &pos);
        default:
            return 0x80147BE8;
    }
}

static uint32 alert(void)
{
    sint32 id;
    LEVEL_OBJECT_TABLE objects;
    FUNCTION_MARKER(0x801469F0, "FULL.MUSEUM.OVL");
    id = museum_level.gate_identity;
    objects = level_object_table();
    return alarm(id, objects);
}

static uint32 alarm(sint32 id, LEVEL_OBJECT_TABLE objects)
{
    sint32 linked_id;
    FUNCTION_MARKER(0x80146A00, "FULL.MUSEUM.OVL");
    linked_id = level_object_from(objects, id)->reference_id;
    if (linked_id != -1)
        SysPostMessage(20, 1, id, linked_id, 0, 0, 0, 0);
    DamageSetDamagedCallback(NULL);
    NPCCombatModeCallback(0);
    WeaponSetTaserHitNpcCallback(NULL);
    return npcSetLevelAlert();
}

static uint32 museum_fail_objective(uint32 condition)
{
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 pending, completed;
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    LEVEL_OBJECT_TABLE objects;
    sint16 actor_id, owner_id, id = condition;
    FUNCTION_MARKER(0x80146A78, "FULL.MUSEUM.OVL");
    alert();
    pending = level_mission.failure_pending;
    if (pending != 0)
        return pending;
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        completed = objectives->objectives_completed & 1;
        if (completed != 0)
            return completed;
    }
    actor_id = npc_population.scripted[0];
    objects = level_object_table();
    actor = level_object_from(objects, actor_id)->actor;
    if ((sint16)actor->parameters->damage_context > 0)
    {
        owner_id = actor->identity;
        level_object_set_flags(level_object_from(objects, owner_id), 4, 0xFF);
        CASRequestAction(actor->identity, 37);
        npc = actor->state;
        npc->policy = 80;
        NPCSetAwarenessLevel(actor, 2, 1, 0);
    }
    objectives = mission_objectives_active;
    if (objectives != 0)
        objectives->objectives_failed |= 1;
    return LevelMissionFailed(id, 55, 0);
}

static const TIMER_CALLBACK museum_fail_objective_timer = {.kind = TIMER_CALLBACK_UINT32_RESULT, .function.uint32_result = museum_fail_objective};

static void damage(sint16 victim, sint16 source_id)
{
    uint32 victim_id = victim;
    sint16 id = victim_id;
    FUNCTION_MARKER(0x80146BB4, "FULL.MUSEUM.OVL");
    if (source_id != (sint32)player_actor_index)
    {
        (void)player_actor_index;
        return;
    }
    if (level_mission.failure_pending != 0)
    {
        (void)(victim_id << 16);
        return;
    }
    if (id != npc_population.scripted[0])
    {
        (void)id;
        return;
    }
    {
        museum_fail_objective(0);
        return;
    }
}

static void killed(sint16 victim, sint16 source_id)
{
    sint16 id = (uint32)victim;
    FUNCTION_MARKER(0x80146C10, "FULL.MUSEUM.OVL");
    if (level_mission.failure_pending == 0 && id == npc_population.scripted[0])
    {
        museum_fail_objective(0);
        return;
    }
    if (id != npc_population.scripted[1])
    {
        (void)id;
        return;
    }
    if ((uint8)SysSoundIsXAPlaying() != 0)
        SysStopXA();
    SysSoundQueueXA(-1, 44);
    GameSysSetLetterBoxMode(1);
    JoystickDeactivate();
    CASRequestAction(((sint32)player_actor_index), 92);
    game_session.scripted = 1;
    {
        (void)1;
        return;
    }
}

static uint32 music(void)
{
    FUNCTION_MARKER(0x80146CCC, "FULL.MUSEUM.OVL");
    return SysPlaySong(0, 12, 0, 0);
}

static const MOVIE_RESUME_CALLBACK continuation = {.kind = MOVIE_RESUME_UNSIGNED, .invoke.unsigned_function = music};

static uint32 progress(void)
{
    FUNCTION_MARKER(0x80146D1C, "FULL.MUSEUM.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 pending)
{
    FUNCTION_MARKER(0x80146D24, "FULL.MUSEUM.OVL");
    if (pending == 0)
        return 1;
    objectives_report();
    return 0;
}

static uintptr combat(uint32 id)
{
    FUNCTION_MARKER(0x80146D54, "FULL.MUSEUM.OVL");
    return engage(id, level_mission.failure_pending);
}

static const NPC_IDENTITY_CALLBACK museum_combat_callback = {NPC_IDENTITY_POINTER_RESULT, {.pointer_identity = combat}};

static uintptr engage(uint32 actor_id, uint32 pending)
{
    sint16 id;
    FUNCTION_MARKER(0x80146D5C, "FULL.MUSEUM.OVL");
    if (pending != 0)
        return pending;
    id = actor_id;
    if (id != npc_population.scripted[0])
        return (uint32)(sint32)id;
    return SysExeTickQueueTimer(&museum_fail_objective_timer, 2, 0, (uint32)(sint32)id);
}

static uint32 signal(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    LEVEL_DEFINITION_TABLE defs;
    GAME_OBJECT *linked;
    sint32 def_idx, owner_id, linked_id;
    FUNCTION_MARKER(0x80146DA0, "FULL.MUSEUM.OVL");
    if (id == 666)
        return 3;
    objects = level_object_table();
    desc = level_object_from(objects, id);
    def_idx = desc->definition_index;
    defs = level_definition_table();
    if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) != 65)
        return 3;
    owner_id = desc->actor->identity;
    linked_id = level_object_from(objects, owner_id)->reference_id;
    if (linked_id != -1)
    {
        linked = level_object_from(objects, linked_id)->actor;
        if ((linked->flags[0] & 8) != 0)
            return 2;
        SysPostMessage(35, 3, id, linked_id, 0, 0, 0, 0);
    }
    return 2;
}

static uint32 available(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *linked;
    sint32 linked_id;
    FUNCTION_MARKER(0x80146EA8, "FULL.MUSEUM.OVL");
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    if (linked_id == -1)
        return 1;
    linked = level_object_from(objects, linked_id)->actor;
    return (linked->flags[0] & 0x22) != 0x20;
}

static uint32 trigger(uint32 id)
{
    FUNCTION_MARKER(0x80146F20, "FULL.MUSEUM.OVL");
    return movie(id, level_mission.failure_pending);
}

static uint32 movie(uint32 actor_id, uint32 pending)
{
    sint16 id;
    sint32 subject_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x80146F28, "FULL.MUSEUM.OVL");
    if (pending != 0)
        return pending;
    id = actor_id;
    subject_id = npc_population.scripted[0];
    objects = level_object_table();
    actor = level_object_from(objects, subject_id)->actor;
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
    return ObjectDoMovieEx("MUSEUM", 45, id, id);
}

static uint32 transition(uint32 id)
{
    FUNCTION_MARKER(0x80146F98, "FULL.MUSEUM.OVL");
    return teleport(id, npc_population.scripted[1]);
}

static uint32 teleport(uint32 id, sint32 subject_id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x80146FA0, "FULL.MUSEUM.OVL");
    objects = level_object_table();
    actor = level_object_from(objects, subject_id)->actor;
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFD);
    ObjectTeleportPlayer((sint16)id, TerrainGetSectorIdByName("ANCIV13"));
    GameCameraRequestCutToBehind();
    alert();
    LevelObjectiveAdd(2, -1, SysPlayXA(57, 0, 1));
    objectives = mission_objectives_active;
    if (objectives != 0)
        objectives->conditions_active &= 0xFFFFFFFE;
    return LevelObjectiveComplete(0);
}

static sint32 action(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    FUNCTION_MARKER(0x80147068, "FULL.MUSEUM.OVL");
    objects = level_object_table();
    return level_object_from(objects, id)->setting == 1 ? -1 : 13;
}

static const char *locked(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 linked_id;
    sint16 subject_id;
    FUNCTION_MARKER(0x801470AC, "FULL.MUSEUM.OVL");
    subject_id = npc_population.scripted[1];
    objects = level_object_table();
    linked_id = level_object_from(objects, subject_id)->reference_id;
    if ((uint32)id == linked_id && museum_level.lock_prompt_suppressed == 0)
    {
        museum_level.lock_prompt_suppressed = 1;
        SysPlayXA(45, 0, 1);
    }
    return "Lock Code Required";
}

static const INTERACTION_TEXT_CALLBACK locked_text = {INTERACTION_TEXT_IDENTITY, {.identity = locked}};

static const char *describe(sint16 id, sint16 mode)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    sint32 linked_id, def_idx, kind;
    FUNCTION_MARKER(0x80147134, "FULL.MUSEUM.OVL");
    if (mode != 4)
        return NULL;
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    if (linked_id == -1)
        kind = 59;
    else if (linked_id == 666)
        kind = 666;
    else
    {
        def_idx = level_object_from(objects, linked_id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    return kind == 59 ? "Gate Control Panel" : "Elevator Call Switch";
}

static const INTERACTION_TEXT_CALLBACK description_text = {INTERACTION_TEXT_IDENTITY_EVENT, {.identity_event = describe}};

static uint32 checkpoint(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 pickup_link;
    uint32 subject_link;
    uint32 pending, len;
    GAME_OBJECT *player;
    sint16 subject_id;
    sint32 health;
    FUNCTION_MARKER(0x80147200, "FULL.MUSEUM.OVL");
    objects = level_object_table();
    subject_id = npc_population.scripted[1];
    pickup_link = level_object_from(objects, id)->reference_id;
    subject_link = level_object_from(objects, subject_id)->reference_id;
    if (pickup_link == subject_link)
    {
        SysSoundQueueXA(-1, 46);
        StringContactMeiXingMsg();
        museum_level.lock_prompt_suppressed = 1;
        LevelObjectiveAdd(1, -1, 1);
    }
    if (level_pickup_progress.total == level_pickup_progress.recovered)
        return LevelObjectiveComplete(1);
    pending = level_mission.failure_pending;
    if (pending != 0)
        return pending;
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

static uint32 fired(uint32 weapon)
{
    FUNCTION_MARKER(0x80147344, "FULL.MUSEUM.OVL");
    return iCave2Init(weapon, level_mission.failure_pending);
}

static uint32 iCave2Init(uint32 weapon, uint32 pending)
{
    sint16 kind;
    uint32 allowed;
    FUNCTION_MARKER(0x8014734C, "FULL.MUSEUM.OVL");
    if (pending != 0)
        return pending;
    kind = weapon;
    allowed = weapon_profile((32u * kind) >> 5)->flags >> 14 & 1;
    if (allowed != 0)
        return allowed;
    return museum_fail_objective(0);
}

static uint32 museum_level_init(uint32 mode)
{
    const char *label;
    LEVEL_DEFINITION_TABLE defs;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *motion;
    NPC_STATE *npc;
    uint32 path_point;
    sint32 condition_count, object_count, condition_idx, id, kind, def_idx;
    sint16 linked_id, subject_id;
    sint32 eligible;
    FUNCTION_MARKER(0x80147398, "FULL.MUSEUM.OVL");
    museum_level.gate_identity = -1;
    museum_level.lock_prompt_suppressed = 0;
    museum_objective_states[0].objectives.names[1] = objective_cardkey_text;
    mission_objectives_restore(&museum_objective_states[0], 0);
    objectives = mission_objectives_active;
    if (objectives->objectives_active == 0)
    {
        LevelObjectiveAdd(0, -1, 3);
        objectives = mission_objectives_active;
        if (objectives != 0)
        {
            condition_count = objectives->conditions.count;
            for (condition_idx = 0; condition_idx < condition_count; ++condition_idx)
            {
                objectives->conditions_active |= 1U << (condition_idx & 31);
            }
        }
    }
    if (mode == 3)
        music();
    else
        movie_resume_callback = &continuation;
    damage_on_death(killed);
    LevelSetObjectiveInstructionsCallback(&shock_completion);
    if (mission_objectives_active == 0 || (mission_objectives_active->objectives_completed & 1) == 0)
    {
        DamageSetDamagedCallback(damage);
        NPCCombatModeCallback(&museum_combat_callback);
        WeaponSetTaserHitNpcCallback(&museum_fired_callback);
    }
    else
        npcSetLevelAlert();
    LevelSetEOLCallback(progress);
    switch_on_decision(signal);
    ObjectSetQuipObjectCallback(available);
    level_object_notification_set(&museum_object_notification);
    ObjectSetMovieDoneCallback(&museum_movie_callback);
    ObjectSetAmbientSndIdxCallback(&museum_ambient_callback);
    SetLockedStringCallback(&locked_text);
    interaction_on_use(&description_text);
    PickupSetKeyCallback(&museum_key_callback);
    id = 0;
    if (((sint32)level_metadata.object_count) > 0)
    {
        do
        {
            if (id == 666)
                kind = 666;
            else
            {
                objects = level_object_table();
                def_idx = level_object_from(objects, id)->definition_index;
                defs = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
            }
            if (kind == 34)
            {
                objects = level_object_table();
                linked_id = (sint16)(uint16)level_object_from(objects, id)->reference_id;
                eligible = linked_id != -1;
                if (eligible && linked_id != 666)
                {
                    desc = level_object_from(objects, linked_id);
                    def_idx = desc->definition_index;
                    defs = level_definition_table();
                    eligible = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) != 119;
                }
                if (eligible)
                {
                    actor = level_object_from(objects, linked_id)->actor;
                    if (actor != 0 && actor->runtime_flags[2] == 9)
                    {
                        if (mission_objectives_active == 0 || (mission_objectives_active->objectives_completed & 1) == 0)
                        {
                            actor->flags[0] = (uint8)(actor->flags[0] | 5);
                            path_point = PathGetNumPoints(actor);
                            motion = actor->movement;
                            path_point -= 1;
                            if (motion != 0)
                            {
                                motion->path_reverse = 1;
                                motion = actor->movement;
                                motion->path_point = path_point;
                            }
                        }
                        else
                        {
                            motion = actor->movement;
                            actor->flags[0] = (uint8)(actor->flags[0] & 0xFA);
                            if (motion != 0)
                            {
                                motion->path_reverse = 0;
                                motion = actor->movement;
                                motion->path_point = 0;
                            }
                            path_point = 0;
                        }
                        PathSetPositionToPoint(actor, path_point);
                        museum_level.gate_identity = (sint16)(uint16)id;
                        goto next_object;
                    }
                }
            }
            else if (kind == 99 && museum_level.lock_prompt_suppressed == 0)
            {
                objects = level_object_table();
                actor = level_object_from(objects, id)->actor;
                if ((actor->flags[0] & 0x20) != 0)
                    museum_level.lock_prompt_suppressed = 1;
            }
        next_object:
            object_count = level_metadata.object_count;
            ++id;
        } while (id < object_count);
    }
    subject_id = npc_population.scripted[0];
    if (subject_id != -1)
    {
        objects = level_object_table();
        desc = level_object_from(objects, subject_id);
        label = interface_character_names[INTERFACE_CHARACTER_PHAGAN];
        actor = desc->actor;
        interface_radar.primary_label = label;
        npc = actor->state;
        npc->policy = 9;
        if (mission_objectives_active != 0 && (mission_objectives_active->objectives_completed & 1) != 0)
        {
            subject_id = npc_population.scripted[0];
            objects = level_object_table();
            actor = level_object_from(objects, subject_id)->actor;
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
        }
    }
    subject_id = npc_population.scripted[1];
    if (subject_id != -1)
    {
        objects = level_object_table();
        desc = level_object_from(objects, subject_id);
        label = museum_benton_name;
        actor = desc->actor;
        interface_radar.secondary_label = label;
        npc = actor->state;
        npc->policy = 50;
        if (mission_objectives_active == 0 || (mission_objectives_active->objectives_completed & 1) == 0)
        {
            subject_id = npc_population.scripted[1];
            objects = level_object_table();
            actor = level_object_from(objects, subject_id)->actor;
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
        }
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER museum_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = museum_level_init};

static uint32 identity(uint32 reply)
{
    FUNCTION_MARKER(0x80147974, "FULL.MUSEUM.OVL");
    return reply;
}

const LEVEL_OBJECT_NOTIFICATION museum_object_notification = {
    LEVEL_NOTIFICATION_WORD_RESULT,
    {.word_result = trigger},
};

static const OBJECT_RESULT_CALLBACK museum_movie_callback = {OBJECT_RESULT_WORD, {.word = transition}};

static const OBJECT_AMBIENT_CALLBACK museum_ambient_callback = {OBJECT_AMBIENT_INDEX, {.index = action}};

static const OBJECT_RESULT_CALLBACK museum_key_callback = {OBJECT_RESULT_INDEX, {.index = checkpoint}};
