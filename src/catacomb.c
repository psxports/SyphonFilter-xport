#include "damage.h"
#include "level.h"
#include "camera.h"
#include "object.h"
#include "target.h"
#include "text.h"
#include "movie.h"
#include "events.h"

static const MOVIE_RESUME_CALLBACK music_callback;
static const OBJECT_RESULT_CALLBACK movie_callback;
#include "weapon.h"
#include "game.h"
#include "catacomb.h"
#include "npc.h"
#include "common.h"

CATACOMB_LEVEL_STATE catacomb;

static const NPC_IDENTITY_CALLBACK combat_callback;
static const NPC_IDENTITY_CALLBACK dismiss_secondary_callback;
static const NPC_IDENTITY_CALLBACK dismiss_primary_callback;

static uint32 assign(uint32 mode, uint32 prev_reply);
static intptr alert(void);
static intptr alarm(uint32 enabled);
static void damage(sint16 id, sint16 context);
static uint32 BaseextAlert(void);
static uint32 fail(MISSION_OBJECTIVE_STATE *objectives);
static void killed(sint16 id, sint16 context);
static uintptr catacomb_check_actor_distance(GAME_OBJECT *actor);
static const TIMER_CALLBACK distance_timer;
static void dismiss_primary(sint16 id);
static void dismiss_secondary(sint16 id);
static INTERFACE_NPC_RESULT recruit(sint16 id);
static uint32 music(void);
static uint32 progress(void);
static uint32 report(uint32 pending);
static uint32 combat(sint16 id);
static uint32 control(uint32 task);
static uint32 escort(uint32 task);
static uint32 arrive(sint16 id);
static uint32 trigger(sint16 id);
static uint32 activate(sint16 id, uint32 pending);
static uint32 transition(sint16 id);
static uint32 fired(uint32 unused, sint16 weapon_id);

static const WEAPON_FIRED_CALLBACK fired_callback = {.kind = WEAPON_FIRED_UNSIGNED_SIGNED_PAIR, .invoke.unsigned_signed_pair = fired};
static uint32 catacomb_level_init(uint32 phase);

static uint32 assign(uint32 mode, uint32 prev_reply)
{
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *control_actor, *control_link, *escort_link;
    uint32 new_flags;
    sint32 npc_id;
    FUNCTION_MARKER(0x80146978, "FULL.CATACOMB.OVL");
    if (!mode)
    {
        control_actor = catacomb.control_actor;
        if (!control_actor)
            return prev_reply;
        control_link = catacomb.control_link;
        if (!control_link)
            return 0;
        SysPostMessage(20, 4, control_actor->identity, control_link->identity, 0, 0, 0, 0);
        return SysPostMessage(18, 3, player_actor_index, catacomb.control_task, 0, 0, 0, 0);
    }
    objectives = mission_objectives_active;
    if (objectives)
    {
        if (!(objectives->objectives_active & 1))
            LevelObjectiveAdd(0, -1, 0);
        objectives = mission_objectives_active;
        objectives->objectives_completed |= 1;
        if (objectives)
        {
            new_flags = objectives->objectives_new;
            objectives->objectives_active |= 2;
            objectives->objectives_new = new_flags | 2;
        }
    }
    npc_id = npc_population.scripted[0];
    if (npc_id == -1)
        return 0xFFFFFFFF;
    escort_link = catacomb.escort_link;
    if (!escort_link)
        return 0;
    SysPostMessage(20, 4, npc_id, escort_link->identity, 0, 0, 0, 0);
    return SysPostMessage(18, 3, player_actor_index, catacomb.escort_task, 0, 0, 0, 0);
}

static intptr alert(void)
{
    FUNCTION_MARKER(0x80146ACC, "FULL.CATACOMB.OVL");
    return alarm(npc_population.script_alerted);
}

static intptr alarm(uint32 enabled)
{
    const char *text;
    uint16 message;
    FUNCTION_MARKER(0x80146AD4, "FULL.CATACOMB.OVL");
    if (enabled)
        return enabled;
    text = mission_level_alerted_text;
    npc_population.script_alerted = 1;
    message = TextStatusMessage(text, 0);
    if (message != 0xFFFF)
        TextStringMakeNoise(message, 1);
    npcSetLevelAlert();
    return (intptr)WeaponSetTaserHitNpcCallback(NULL);
}

static void damage(sint16 id, sint16 context)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 player_id;
    GAME_OBJECT *actor;
    XA_RANDOM_VOICE *voice;
    FUNCTION_MARKER(0x80146B34, "FULL.CATACOMB.OVL");
    if (id == npc_population.scripted[0])
    {
        if ((uint32)context != player_actor_index)
        {
            (void)(4 * id);
            return;
        }
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        voice = &catacomb_random_voices[1];
    }
    else
    {
        if (id != npc_population.scripted[1])
        {
            (void)(4 * id);
            return;
        }
        objects = level_object_table();
        player_id = player_actor_index;
        actor = level_object_from(objects, id)->actor;
        if ((uint32)context == player_id)
            voice = &catacomb_random_voices[3];
        else
        {
            if (!(((uint32)randPSX()) & 3))
            {
                (void)0;
                return;
            }
            voice = &catacomb_random_voices[4];
        }
    }
    {
        random_voice_poll(voice, actor);
        return;
    }
}

static uint32 BaseextAlert(void)
{
    FUNCTION_MARKER(0x80146C30, "FULL.CATACOMB.OVL");
    return fail(mission_objectives_active);
}

static uint32 fail(MISSION_OBJECTIVE_STATE *objectives)
{
    FUNCTION_MARKER(0x80146C38, "FULL.CATACOMB.OVL");
    if (objectives)
    {
        if (objectives->objectives_completed & 1 || objectives->conditions_failed & 1)
            return 1;
        objectives->objectives_failed |= 1;
    }
    return LevelMissionFailed(0, -2, 0);
}

static void killed(sint16 id, sint16 context)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 definition;
    FUNCTION_MARKER(0x80146CA4, "FULL.CATACOMB.OVL");
    if (level_mission.failure_pending)
    {
        (void)(uint32)level_mission.failure_pending;
        return;
    }
    if (id != 666)
    {
        object = level_object_at(id);
        definition = object->definition_index;
        if (((sint16)(uint16)level_definition_read(definition).classification) == 101)
        {
            BaseextAlert();
            return;
        }
    }
    if (id == npc_population.scripted[0])
    {
        LevelMissionFailed(1, -2, 0);
        return;
    }
    if (id != npc_population.scripted[1])
    {
        (void)(sint32)npc_population.scripted[1];
        return;
    }
    {
        LevelMissionFailed(2, -2, 0);
        return;
    }
}

static uintptr catacomb_check_actor_distance(GAME_OBJECT *actor)
{
    VEC4 player_pos, actor_pos;
    uint32 distance, reply;
    ACTOR_MOVEMENT *motion;
    XA_RANDOM_VOICE *voice;
    sint32 health, id, npc_id;
    FUNCTION_MARKER(0x80146D7C, "FULL.CATACOMB.OVL");
    health = (sint16)actor->parameters->health;
    if (health <= 0)
        return (uint32)health;
    motion = player_actor->movement;
    player_pos.u[0] = motion->translation.cur[0].u[0];
    player_pos.u[1] = motion->translation.cur[0].u[1];
    player_pos.u[2] = motion->translation.cur[0].u[2];
    player_pos.u[3] = motion->translation.cur[0].u[3];
    motion = actor->movement;
    actor_pos.u[0] = motion->translation.cur[0].u[0];
    actor_pos.u[1] = motion->translation.cur[0].u[1];
    actor_pos.u[2] = motion->translation.cur[0].u[2];
    actor_pos.u[3] = motion->translation.cur[0].u[3];
    EGSGeometry_GetFuzzyXZDistancePoint2Point(&actor_pos.xyz, &player_pos.xyz, &distance);
    reply = 1;
    if (distance >= 0x5A1)
    {
        id = actor->identity;
        npc_id = npc_population.scripted[0];
        voice = id == npc_id ? &catacomb_random_voices[0] : &catacomb_random_voices[2];
        reply = random_voice_poll(voice, actor);
    }
    return SysExeTickQueueTimer(&distance_timer, 2, (uintptr)actor, reply);
}

static const TIMER_CALLBACK distance_timer = {.kind = TIMER_CALLBACK_GAME_OBJECT_UINTPTR, .function.game_object_uintptr = catacomb_check_actor_distance};

static void dismiss_primary(sint16 id)
{
    FUNCTION_MARKER(0x80146E70, "FULL.CATACOMB.OVL");
    if (id == npc_population.scripted[0])
        DamageDestroyImmediately(-1, id);
}

static const NPC_IDENTITY_CALLBACK dismiss_primary_callback = {NPC_IDENTITY_SHORT_VOID, {.void_short_identity = dismiss_primary}};

static void dismiss_secondary(sint16 id)
{
    FUNCTION_MARKER(0x80146EA4, "FULL.CATACOMB.OVL");
    if (id == npc_population.scripted[1])
        DamageDestroyImmediately(-1, id);
}

static const NPC_IDENTITY_CALLBACK dismiss_secondary_callback = {NPC_IDENTITY_SHORT_VOID, {.void_short_identity = dismiss_secondary}};

static INTERFACE_NPC_RESULT recruit(sint16 id)
{
    GAME_OBJECT *actor;
    LEVEL_OBJECT_DESCRIPTOR *object;
    const NPC_IDENTITY_CALLBACK *callback;
    uint32 voice;
    FUNCTION_MARKER(0x80146ED8, "FULL.CATACOMB.OVL");
    if (id == npc_population.scripted[0])
    {
        callback = &dismiss_primary_callback;
        voice = 292;
    }
    else
    {
        if (id != npc_population.scripted[1])
            return (INTERFACE_NPC_RESULT){INTERFACE_NPC_RESULT_SCALAR, {.scalar = (sint32)(4 * (uint32)id)}};
        callback = &dismiss_secondary_callback;
        voice = 3;
    }
    object = level_object_at(id);
    actor = object->actor;
    npc_on_deactivated(callback);
    SysExeTickQueueTimer(&distance_timer, 2, (uintptr)actor, 0);
    SysPlayXA(voice, actor, 0);
    return (INTERFACE_NPC_RESULT){INTERFACE_NPC_RESULT_CALLBACK, {.callback = InterfaceSetAddLevelSpecificNPCCallback(NULL)}};
}

static uint32 music(void)
{
    FUNCTION_MARKER(0x80146FCC, "FULL.CATACOMB.OVL");
    return SysPlaySong(0, 12, 0, 0);
}

static const MOVIE_RESUME_CALLBACK music_callback = {.kind = MOVIE_RESUME_UNSIGNED, .invoke.unsigned_function = music};

static uint32 progress(void)
{
    FUNCTION_MARKER(0x8014701C, "FULL.CATACOMB.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 pending)
{
    MISSION_OBJECTIVE_STATE *objectives;
    LEVEL_OBJECT_DESCRIPTOR *object;
    FUNCTION_MARKER(0x80147024, "FULL.CATACOMB.OVL");
    if (!pending)
    {
        objectives = mission_objectives_active;
        if (objectives)
        {
            if ((objectives->objectives_completed & 3) == 3)
            {
                object = level_object_at(npc_population.scripted[1]);
                SysPlayXA(4, object->actor, 0);
                return 1;
            }
        }
    }
    objectives_report();
    return 0;
}

static uint32 combat(sint16 id)
{
    sint32 control_id;
    FUNCTION_MARKER(0x801470BC, "FULL.CATACOMB.OVL");
    control_id = catacomb.control_actor->identity;
    if (id != control_id)
        return control_id;
    alert();
    return BaseextAlert();
}

static const NPC_IDENTITY_CALLBACK combat_callback = {NPC_IDENTITY_SHORT, {.short_identity = combat}};

static uint32 control(uint32 task)
{
    FUNCTION_MARKER(0x80147100, "FULL.CATACOMB.OVL");
    return ObjectDoMovieEx("CATACOMB", 45, task, task);
}

static uint32 escort(uint32 task)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x80147130, "FULL.CATACOMB.OVL");
    npc_on_deactivated(0);
    object = level_object_at(npc_population.scripted[0]);
    actor = object->actor;
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
    return ObjectDoMovieEx("CAT2", 45, task, task);
}

static uint32 arrive(sint16 id)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    FUNCTION_MARKER(0x801471AC, "FULL.CATACOMB.OVL");
    if (id == catacomb.control_link->identity)
    {
        if (catacomb.control_ready)
            control(catacomb.control_task);
    }
    else
    {
        if (id == catacomb.escort_link->identity)
        {
            object = level_object_at(npc_population.scripted[0]);
            SysExeTickQueueTimer(&distance_timer, 0, (uintptr)object->actor, 0);
            if (catacomb.escort_ready)
                escort(catacomb.escort_task);
        }
    }
    return 1;
}

static uint32 trigger(sint16 id)
{
    FUNCTION_MARKER(0x80147288, "FULL.CATACOMB.OVL");
    return activate(id, level_mission.failure_pending);
}

static uint32 activate(sint16 id, uint32 pending)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *control_link, *escort_link;
    FUNCTION_MARKER(0x80147290, "FULL.CATACOMB.OVL");
    if (pending)
        return pending;
    objects = level_object_table();
    object = level_object_from(objects, id);
    if (object->setting == 1)
    {
        control_link = catacomb.control_link;
        catacomb.control_ready = 1;
        if (!(control_link->flags[0] & 0x20))
            return 0;
        return control(catacomb.control_task);
    }
    if (object->setting != 2)
        return 2;
    object = level_object_from(objects, npc_population.scripted[0]);
    SysExeTickQueueTimer(&distance_timer, 0, (uintptr)object->actor, 0);
    escort_link = catacomb.escort_link;
    catacomb.escort_ready = 1;
    if (!(escort_link->flags[0] & 0x20))
        return 0;
    return escort(catacomb.escort_task);
}

static uint32 transition(sint16 id)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    uint32 flags;
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x80147398, "FULL.CATACOMB.OVL");
    object = level_object_at(id);
    if (object->setting == 1)
    {
        if (!npc_population.script_alerted)
            alert();
        ObjectTeleportPlayer(id, TerrainGetSectorIdByName("BD5"));
        GameCameraRequestCutToBehind();
        InterfaceSetAddLevelSpecificNPCCallback(recruit);
        object = level_object_at(npc_population.scripted[0]);
        actor = object->actor;
        flags = actor->runtime_flags[3] & 0xFD;
        actor->runtime_flags[3] = (uint8)flags;
        LevelObjectiveAdd(2, -1, LevelObjectiveAdd(1, -1, flags));
        objectives = mission_objectives_active;
        if (objectives)
            objectives->conditions_active = (objectives->conditions_active | 4) & 0xFFFFFFFE;
        return LevelObjectiveComplete(0);
    }
    if (object->setting != 2)
        return 2;
    ObjectTeleportPlayer(id, TerrainGetSectorIdByName("AROOM3"));
    GameCameraRequestCutToBehind();
    InterfaceSetAddLevelSpecificNPCCallback(recruit);
    object = level_object_at(npc_population.scripted[1]);
    actor = object->actor;
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFD);
    objectives = mission_objectives_active;
    if (objectives)
        objectives->conditions_active &= 0xFFFFFFFD;
    return LevelObjectiveComplete(1);
}

static uint32 fired(uint32 unused, sint16 weapon_id)
{
    FUNCTION_MARKER(0x80147574, "FULL.CATACOMB.OVL");
    if (weapon_profile((32 * (uint32)weapon_id) >> 5)->flags >> 14 & 1)
        return 1;
    alert();
    return BaseextAlert();
}

static uint32 catacomb_level_init(uint32 phase)
{
    const char *label;
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 completed;
    const NPC_IDENTITY_CALLBACK *callback;
    uint32 idx;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE definitions;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 definition;
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    uint32 link_id, escort_ready, count;
    sint32 kind, npc_id;
    FUNCTION_MARKER(0x801475C4, "FULL.CATACOMB.OVL");
    catacomb.control_actor = NULL;
    catacomb.control_link = NULL;
    catacomb.escort_link = NULL;
    catacomb.control_task = 0xFFFFFFFF;
    catacomb.escort_task = 0xFFFFFFFF;
    mission_objectives_restore(&catacomb_objective_states[0], 0);
    objectives = mission_objectives_active;
    if (!objectives->objectives_active)
    {
        LevelObjectiveAdd(0, -1, 3);
        objectives = mission_objectives_active;
        if (objectives)
            objectives->conditions_active |= 3;
    }
    if (phase == 3)
        music();
    else
        movie_resume_callback = &music_callback;
    DamageSetDamagedCallback(damage);
    damage_on_death(killed);
    LevelSetEOLCallback(progress);
    LevelSetObjectiveInstructionsCallback(&shock_completion);
    switch_on_decision(arrive);
    level_object_notification_set(&catacomb_object_notification);
    ObjectSetMovieDoneCallback(&movie_callback);
    objectives = mission_objectives_active;
    catacomb.control_ready = (mission_objectives_active ? mission_objectives_active->objectives_completed & 1 : 0);
    escort_ready = objectives ? objectives->objectives_completed & 2 : 0;
    objectives = mission_objectives_active;
    catacomb.escort_ready = escort_ready;
    if (objectives && objectives->objectives_completed & 1)
    {
        npc_population.script_alerted = 1;
        npcSetLevelAlert();
        InterfaceSetAddLevelSpecificNPCCallback(recruit);
        objectives = mission_objectives_active;
        callback = objectives && objectives->objectives_completed & 2 ? &dismiss_secondary_callback : &dismiss_primary_callback;
        npc_on_deactivated(callback);
    }
    else
    {
        NPCCombatModeCallback(&combat_callback);
        WeaponSetTaserHitNpcCallback(&fired_callback);
    }
    idx = 0;
    if (((sint32)level_metadata.object_count) > 0)
    {
        objects = level_object_table();
        definitions = level_definition_table();
        do
        {
            object = level_object_from(objects, idx);
            kind = 666;
            if (idx != 666)
            {
                definition = object->definition_index;
                kind = ((sint16)(uint16)level_definition_read_from(definitions, definition).classification);
            }
            if (kind == 34)
            {
                if (object->reference_id == 0xFFFFFFFF)
                {
                    if (object->setting == 1)
                        catacomb.control_task = idx;
                    else if (object->setting == 2)
                        catacomb.escort_task = idx;
                }
            }
            else if (kind == 101)
            {
                link_id = object->reference_id;
                catacomb.control_actor = object->actor;
                if (link_id != 0xFFFFFFFF)
                    catacomb.control_link = level_object_from(objects, link_id)->actor;
            }
            count = level_metadata.object_count;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    npc_id = npc_population.scripted[0];
    if (npc_id != -1)
    {
        object = level_object_at(npc_id);
        label = interface_character_names[INTERFACE_CHARACTER_PHAGAN];
        actor = object->actor;
        interface_radar.primary_label = label;
        npc = actor->state;
        npc->policy = 85;
        objectives = mission_objectives_active;
        completed = objectives ? objectives->objectives_completed : 0;
        if (!objectives || !(completed & 1) || completed & 2)
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
        npc = actor->state;
        npc->flags |= 1;
        actor->state->awareness = 2;
        npc_id = npc_population.scripted[0];
        objects = level_object_table();
        object = level_object_from(objects, npc_id);
        link_id = object->reference_id;
        if (link_id != 0xFFFFFFFF)
            catacomb.escort_link = level_object_from(objects, link_id)->actor;
    }
    npc_id = npc_population.scripted[1];
    if (npc_id != -1)
    {
        object = level_object_at(npc_id);
        label = interface_character_names[INTERFACE_CHARACTER_LIAN_XING];
        actor = object->actor;
        interface_radar.secondary_label = label;
        npc = actor->state;
        npc->policy = 84;
        if (!mission_objectives_active || !(mission_objectives_active->objectives_completed & 2))
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
        npc = actor->state;
        npc->flags |= 1;
        actor->state->awareness = 2;
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER catacomb_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = catacomb_level_init};

const LEVEL_OBJECT_NOTIFICATION catacomb_object_notification = {
    LEVEL_NOTIFICATION_INDEX_RESULT,
    {.index_result = trigger},
};

static const OBJECT_RESULT_CALLBACK movie_callback = {OBJECT_RESULT_INDEX, {.index = transition}};
