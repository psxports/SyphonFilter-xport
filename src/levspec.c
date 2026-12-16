#include "level.h"
#include "damage.h"
#include "camera.h"
#include "pickup.h"
#include "object.h"
#include "target.h"
#include "text.h"
#include "movie.h"
#include "events.h"

static const OBJECT_RESULT_CALLBACK levspec_key_callback;
static const OBJECT_RESULT_CALLBACK levspec_movie_callback;
#include "game.h"
#include "save.h"
#include "player.h"

static const INTERACTION_TEXT_CALLBACK locked_text;
static const INTERACTION_TEXT_CALLBACK description_text;

static const char levspec_door_unlocked_text[] = "Door unlocked";
static const char scientist_remaining_message[] = "%d scientist%s left to kill";
static const char subject_remaining_message[] = "Antigen administered\n%d subject%s remaining";

typedef struct
{
    uint32 total;
    uint32 completed;
} OBJECTIVE_PROGRESS;

static OBJECTIVE_PROGRESS scientists, test_subjects;

void levspec_objectives_reset(void)
{
    scientists = (OBJECTIVE_PROGRESS){0};
    test_subjects = (OBJECTIVE_PROGRESS){0};
}

static sint32 elimination(void);
static sint32 antigen(void);
static void killed(sint16 id, sint16 source_id);
static uint32 progress(void);
static uint32 report(uint32 blocked);
static uint32 inoculate(sint16 id);
static uint32 unlock(sint16 id);
static const char *locked(uint32 unused, sint16 event);
static const char *describe(uint32 unused, sint16 event);
static uint32 checkpoint(void);
static uint32 save(uint32 total, uint32 recovered);
static uint32 trigger(sint16 id);
static uint32 teleport(sint16 id);
static uint32 iChurchInit(void);

static sint32 elimination(void)
{
    uint32 completed, total;
    const char *format, *unit;
    FUNCTION_MARKER(0x80146B68, "FULL.LEVSPEC.OVL");
    completed = scientists.completed;
    total = scientists.total;
    format = "Eliminate Rhoemer's %d%s scientist%s";
    unit = " remaining";
    return objective_remaining_text(levspec_scientist_objective_text, format, unit, "", completed, total);
}

static sint32 antigen(void)
{
    uint32 completed, total;
    const char *format, *unit;
    FUNCTION_MARKER(0x80146BBC, "FULL.LEVSPEC.OVL");
    completed = test_subjects.completed;
    total = test_subjects.total;
    format = "Administer antigen to %d%s test subject%s";
    unit = " remaining";
    return objective_remaining_text(levspec_subject_objective_text, format, unit, "", completed, total);
}

static void killed(sint16 id, sint16 source_id)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    uint32 completed;
    uint32 total;
    MISSION_OBJECTIVE_STATE *objectives;
    sint32 kind;
    FUNCTION_MARKER(0x80146C10, "FULL.LEVSPEC.OVL");
    if (id == 666)
        kind = 666;
    else
    {
        desc = level_object_at(id);
        def_idx = desc->definition_index;
        kind = ((sint16)(uint16)level_definition_read(def_idx).classification);
    }
    if (kind == 101)
    {
        completed = scientists.completed;
        total = scientists.total;
        ++completed;
        scientists.completed = completed;
        if ((sint32)completed < (sint32)total)
        {
            objective_interaction_message(scientist_remaining_message, total - completed);
            elimination();
            return;
        }
        elimination();
        LevelObjectiveComplete(0);
        return;
    }
    if (kind != 92)
        return;
    PickupRemoveUseMsg(id);
    SysPostMessage(25, 3, id, ((sint32)player_actor_index), 0, 0, 0, 0);
    if (level_mission.failure_pending)
        return;
    if (source_id == ((sint32)player_actor_index))
    {
        objectives = mission_objectives_active;
        uint32 condition_failed = 0;
        if (objectives)
            condition_failed = objectives->conditions_failed & 1;
        if (!condition_failed)
            LevelMissionFailed(0, -2, 0);
        objectives = mission_objectives_active;
        if (objectives)
        {
            objectives->objectives_failed |= 2;
        }
        return;
    }
    objectives = mission_objectives_active;
    if (!objectives)
    {
        LevelMissionFailed(1, -2, 1);
        return;
    }
    if (!(objectives->objectives_failed & 2))
    {
        LevelMissionFailed(1, -2, 1);
        return;
    }
    return;
}

static uint32 progress(void)
{
    FUNCTION_MARKER(0x80146E00, "FULL.LEVSPEC.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 blocked)
{
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x80146E08, "FULL.LEVSPEC.OVL");
    if (!blocked)
    {
        objectives = mission_objectives_active;
        if (objectives)
        {
            if (objectives->objectives_completed & 1 && objectives->objectives_completed & 2)
                return 1;
        }
    }
    objectives_report();
    return 0;
}

static uint32 inoculate(sint16 id)
{
    GAME_OBJECT *actor;
    uint32 completed, total, flags;
    sint32 health;
    FUNCTION_MARKER(0x80146E60, "FULL.LEVSPEC.OVL");
    actor = level_object_at(id)->actor;
    health = (sint16)actor->parameters->health;
    if (health <= 0)
        return health;
    test_subjects.completed += 1;
    SysPlaySong(0, 23, actor, 0);
    completed = test_subjects.completed;
    total = test_subjects.total;
    if ((sint32)completed < (sint32)total)
    {
        objective_interaction_message(subject_remaining_message, total - completed);
        antigen();
    }
    else
    {
        antigen();
        LevelObjectiveComplete(1);
    }
    CASRequestAction(id, 10);
    actor = level_object_at(id)->actor;
    flags = actor->runtime_flags[3] | 8;
    actor->runtime_flags[3] = (uint8)flags;
    return flags;
}

static uint32 unlock(sint16 id)
{
    FUNCTION_MARKER(0x80146F88, "FULL.LEVSPEC.OVL");
    TextStatusMessage(levspec_door_unlocked_text, 0);
    ObjectRefMultiSYSPOSTMSG0(id, 27, 3);
    return 0;
}

static const char *locked(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80146FD4, "FULL.LEVSPEC.OVL");
    if (event == 10)
        return "Electronically Locked";
    return "Lock Code Required";
}

static const INTERACTION_TEXT_CALLBACK locked_text = {INTERACTION_TEXT_WORD_EVENT, {.word_event = locked}};

static const char *describe(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80147008, "FULL.LEVSPEC.OVL");
    if (event == 3)
        return "Test Subject";
    return "Door lock";
}

static const INTERACTION_TEXT_CALLBACK description_text = {INTERACTION_TEXT_WORD_EVENT, {.word_event = describe}};

static uint32 checkpoint(void)
{
    FUNCTION_MARKER(0x8014703C, "FULL.LEVSPEC.OVL");
    return save(level_pickup_progress.total, level_pickup_progress.recovered);
}

static uint32 save(uint32 total, uint32 recovered)
{
    uint32 pending, len;
    GAME_OBJECT *actor;
    sint32 health;
    FUNCTION_MARKER(0x8014704C, "FULL.LEVSPEC.OVL");
    if (total == recovered)
        return LevelObjectiveComplete(2);
    pending = level_mission.failure_pending;
    if (pending)
        return pending;
    actor = player_actor;
    health = (sint16)actor->parameters->health;
    if (health <= 0)
        return health;
    if (actor->character_animation->mode.kind == 6)
        return 6;
    len = (uint32)strlen(mission_checkpoint_text);
    LevelMissionCtrMsg(mission_checkpoint_text, 2 * len + 24);
    return SaveCreateContinue();
}

static uint32 trigger(sint16 id)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    FUNCTION_MARKER(0x801470F4, "FULL.LEVSPEC.OVL");
    if (id == 666)
        return 666;
    desc = level_object_at(id);
    def_idx = desc->definition_index;
    if (((sint16)(uint16)level_definition_read(def_idx).classification) == 34)
        return ObjectDoMovieEx("CHURCH2", 45, id, id);
    return 34;
}

static uint32 teleport(sint16 id)
{
    LEVEL_OBJECT_TABLE table;
    uint32 reference_id;
    GAME_OBJECT *linked;
    FUNCTION_MARKER(0x8014717C, "FULL.LEVSPEC.OVL");
    ObjectTeleportPlayer(id, TerrainGetSectorIdByName("AGRAV6"));
    table = level_object_table();
    reference_id = level_object_from(table, id)->reference_id;
    if (reference_id != 0xFFFFFFFF)
    {
        linked = level_object_from(table, reference_id)->actor;
        linked->parameters->health = 0xFFFF;
        ObjectRemoveAndIgnoreBulletHoles(linked);
        linked->runtime_flags[3] = (uint8)(linked->runtime_flags[3] | 2);
    }
    return GameCameraRequestCutToBehind();
}

static uint32 iChurchInit(void)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *actor;
    uint32 def_idx;
    sint32 count, idx, kind, health;
    FUNCTION_MARKER(0x80147234, "FULL.LEVSPEC.OVL");
    scientists.total = 0;
    scientists.completed = 0;
    test_subjects.total = 0;
    test_subjects.completed = 0;
    levspec_objective_states[0].objectives.names[0] = levspec_scientist_objective_text;
    levspec_objective_states[0].objectives.names[1] = levspec_subject_objective_text;
    levspec_objective_states[0].objectives.names[2] = objective_cardkey_text;
    mission_objectives_restore(&levspec_objective_states[0], 0);
    objectives = mission_objectives_active;
    if (!objectives->objectives_active)
    {
        LevelObjectiveAdd(0, -1, 0);
        LevelObjectiveAdd(1, -1, 0);
        LevelObjectiveAdd(2, -1, 0);
        LevelObjectiveAdd(3, -1, 0);
        objectives = mission_objectives_active;
        if (objectives)
        {
            count = objectives->conditions.count;
            for (idx = 0; idx < count; ++idx)
            {
                objectives->conditions_active |= 1u << (idx & 31);
            }
        }
    }
    damage_on_death(killed);
    LevelSetEOLCallback(progress);
    UseSetLevSpecObjCallback(inoculate);
    switch_on_decision(unlock);
    SetLockedStringCallback(&locked_text);
    interaction_on_use(&description_text);
    PickupSetKeyCallback(&levspec_key_callback);
    if (((sint16)level_metadata.selected_level) == 12)
    {
        level_object_notification_set(&levspec_object_notification);
        ObjectSetMovieDoneCallback(&levspec_movie_callback);
    }
    idx = 0;
    count = level_metadata.object_count;
    while (idx < count)
    {
        desc = level_object_at(idx);
        actor = desc->actor;
        if (idx == 666)
            kind = 666;
        else
        {
            def_idx = desc->definition_index;
            kind = ((sint16)(uint16)level_definition_read(def_idx).classification);
        }
        if (kind == 101)
        {
            health = (sint16)actor->parameters->health;
            scientists.total += 1;
            if (health <= 0)
            {
                scientists.completed += 1;
            }
        }
        else if (kind == 92)
        {
            test_subjects.total += 1;
            CASRequestAction(idx, 88);
            if (actor->flags[0] & 0x20)
            {
                test_subjects.completed += 1;
            }
        }
        count = level_metadata.object_count;
        ++idx;
    }
    if (!(player_weapon_mask & 0x02000000))
        WeaponAdd(25, 1);
    elimination();
    antigen();
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER church_level_initializer = {.kind = LEVEL_INITIALIZER_NO_PHASE, .invoke.no_phase = iChurchInit};

const LEVEL_OBJECT_NOTIFICATION levspec_object_notification = {
    LEVEL_NOTIFICATION_INDEX_RESULT,
    {.index_result = trigger},
};

static const OBJECT_RESULT_CALLBACK levspec_movie_callback = {OBJECT_RESULT_INDEX, {.index = teleport}};

static const OBJECT_RESULT_CALLBACK levspec_key_callback = {OBJECT_RESULT_NO_ARGUMENT, {.no_argument = checkpoint}};
