#include "weapon.h"
#include "player.h"
#include "level.h"
#include "mission.h"
#include "object.h"
#include "text.h"
#include "npc.h"
#include "target.h"
#include "movie.h"

static const MOVIE_RESUME_CALLBACK continuation;
static const OBJECT_RESULT_CALLBACK subway2_bomb_action;
#include "damage.h"
#include "game.h"
#include "interface.h"

static const INTERACTION_TEXT_CALLBACK requirement_text;
static const INTERACTION_TEXT_CALLBACK description_text;

static const char subway2_bomb_detonated_text[] = "Bomb Detonated";
static const char subway2_c4_taken_text[] = "C4 taken";
static const char subway2_gas_mains_closed_text[] = "Gas Mains Closed";

typedef struct
{
    GAME_OBJECT *linked_npc;
    uint16 bomb_object_index;
    uint16 blast_target_index;
    uint8 bomb_armed;
    uint8 bomb_effect_pending;
    uint8 gas_closed;
    uint8 gas_hint_seen;
} SUBWAY2_LEVEL_STATE;

static SUBWAY2_LEVEL_STATE subway2_level;

static uint32 detonate(void);
static void bomb_hit(sint16 object_index, sint16 other);
static void hit(sint16 object_index, sint16 other_index);
static sint32 start(void);
static sint32 stop(void);
static uint32 progress(void);
static uint32 report(uint32 pending);
static uint32 complete(void);
static uint32 explosives(sint16 object_index);
static uint32 seal(sint16 object_index);
static uint32 eligible(sint16 object_index);
static void trigger(sint16 object_index);
static const char *requirement(void);
static const char *describe(sint16 object_index, sint16 event);

void subway2_module_reset(void)
{
    subway2_level = (SUBWAY2_LEVEL_STATE){0};
}

void subway2_actor_reset(void)
{
    subway2_level.linked_npc = NULL;
}

static uint32 iSubway2Init(uint32 phase);

static uint32 detonate(void)
{
    FUNCTION_MARKER(0x80146930, "FULL.SUBWAY2.OVL");
    sint16 bomb_idx = (sint16)subway2_level.bomb_object_index;
    LEVEL_OBJECT_TABLE table = level_object_table();
    sint16 target_idx = (sint16)subway2_level.blast_target_index;
    GAME_OBJECT *bomb = level_object_from(table, bomb_idx)->actor;
    GAME_OBJECT *blast_target = level_object_from(table, target_idx)->actor;
    OBJECT_PARAMETERS *bomb_params = bomb->parameters;
    VEC3 pos;
    GAME_OBJECT *npc;
    bomb_params->capacity = 0xFFFF;
    bomb_params->health = 0xFFFF;
    bomb->runtime_flags[3] = (uint8)(bomb->runtime_flags[3] | 2);
    bomb_idx = (sint16)subway2_level.bomb_object_index;
    OBJECT_PARAMETERS *target_params = blast_target->parameters;
    target_params->capacity = 1;
    target_params->health = 1;
    ObjectBigExplosionFX(bomb_idx, &pos, 6144, 5, 10);
    DamageExplosion(bomb_idx, &pos, 0);
    npc = subway2_level.linked_npc;
    /* sf-subway2-absent-linked-npc repair */
    if (npc)
        NPCHazmatStart(npc->identity);
    SysPlayXA(115, 0, 1);
    InterfaceCountdownAbort();
    subway2_level.bomb_armed = (uint8)0;
    subway2_level.bomb_effect_pending = (uint8)1;
    return 1;
}

static void bomb_hit(sint16 object_index, sint16 other)
{
    FUNCTION_MARKER(0x80146A44, "FULL.SUBWAY2.OVL");
    if ((uint32)other != player_actor_index)
    {
        (void)player_actor_index;
        return;
    }
    ObjectBombDamagedCallback(object_index);
    {
        mission_warning(object_index);
        return;
    }
}

static void hit(sint16 object_index, sint16 other_index)
{
    FUNCTION_MARKER(0x80146AA0, "FULL.SUBWAY2.OVL");
    LEVEL_OBJECT_DESCRIPTOR *desc = level_object_at(object_index);
    GAME_OBJECT *actor = desc->actor;
    sint16 kind = 666;
    uint32 result;
    if (object_index != 666)
    {
        uint32 definition_idx = desc->definition_index;
        LEVEL_DEFINITION_TABLE types = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
    }
    if (kind == 53)
    {
        result = level_mission.failure_started;
        if (result != 0)
        {
            (void)result;
            return;
        }
        desc = level_object_at(object_index);
        {
            NPCCopKilledWashington(object_index, other_index, (sint16)(uint16)desc->reference_id, 0, 1);
            return;
        }
    }
    if (kind == 46)
    {
        result = actor->flags[1] & 0x80;
        if (result != 0)
        {
            (void)result;
            return;
        }
        {
            mission_fail(1, 107, 0);
            return;
        }
    }
    if (kind != 88)
    {
        (void)88;
        return;
    }
    result = actor->flags[0] & 0x20;
    if (result == 0)
    {
        (void)result;
        return;
    }
    result = subway2_level.bomb_armed;
    if (result == 0)
    {
        (void)result;
        return;
    }
    {
        detonate();
        return;
    }
}

static sint32 start(void)
{
    FUNCTION_MARKER(0x80146BF8, "FULL.SUBWAY2.OVL");
    SysPlaySong(0, 7, 0, 0);
    return SysPlaySong(0, 13, 0, 0);
}

static const MOVIE_RESUME_CALLBACK continuation = {.kind = MOVIE_RESUME_SIGNED, .invoke.signed_function = start};

static sint32 stop(void)
{
    FUNCTION_MARKER(0x80146C38, "FULL.SUBWAY2.OVL");
    SysStopSong(0, 7);
    return SysStopSong(0, 13);
}

static uint32 progress(void)
{
    FUNCTION_MARKER(0x80146C68, "FULL.SUBWAY2.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 pending)
{
    FUNCTION_MARKER(0x80146C70, "FULL.SUBWAY2.OVL");
    if (pending == 0)
    {
        if (mission_objectives_active != 0 && (mission_objectives_active->objectives_completed & 2) != 0)
        {
            SysPlayXA(231, 0, 1);
            return 1;
        }
    }
    if (level_mission.failure_pending != 0)
        StringMissionCompletedMsg();
    else
    {
        TextStatusMessage(subway2_bomb_detonated_text, 0);
        mission_fail(1, 122, 1);
    }
    return 0;
}

static uint32 complete(void)
{
    FUNCTION_MARKER(0x80146D20, "FULL.SUBWAY2.OVL");
    subway2_level.bomb_effect_pending = (uint8)0;
    return LevelObjectiveComplete(1);
}

static uint32 explosives(sint16 object_index)
{
    sint32 kind = 666;
    FUNCTION_MARKER(0x80146D48, "FULL.SUBWAY2.OVL");
    if (object_index != 666)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        uint32 definition_idx = level_object_from(objects, object_index)->definition_index;
        LEVEL_DEFINITION_TABLE types = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
    }
    if (kind == 87)
    {
        sint32 bomb_idx = (sint16)subway2_level.bomb_object_index;
        LEVEL_OBJECT_TABLE objects = level_object_table();
        GAME_OBJECT *bomb = level_object_from(objects, bomb_idx)->actor;
        bomb->flags[0] = (uint8)(bomb->flags[0] & 0xEF);
        WeaponAdd(24, 1);
        TextStatusMessage(subway2_c4_taken_text, 0);
        SysPlayXA(123, 0, 1);
        return LevelObjectiveComplete(0);
    }
    if (kind == 88)
    {
        MISSION_OBJECTIVE_STATE *objectives = mission_objectives_active;
        uint32 flags;
        if (objectives == 0)
            return 0;
        flags = objectives->objectives_completed & 1;
        if (flags == 0)
            return flags;
        WeaponRemove(24);
        subway2_level.bomb_armed = (uint8)1;
        return InterfaceStartCountdown(5, 0, detonate);
    }
    return 88;
}

static uint32 seal(sint16 object_index)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 definition_idx;
    LEVEL_DEFINITION_TABLE types;
    uint32 linked;
    uint16 handle;
    FUNCTION_MARKER(0x80146E9C, "FULL.SUBWAY2.OVL");
    if (object_index == 666)
        return 3;
    objects = level_object_table();
    desc = level_object_from(objects, object_index);
    definition_idx = desc->definition_index;
    types = level_definition_table();
    if (((sint16)(uint16)level_definition_read_from(types, definition_idx).classification) != 123)
        return 3;
    linked = desc->reference_id;
    if (linked != 0xFFFFFFFF)
    {
        sint32 found = ObjectInvisibleMatchToRefID((sint16)linked, 93);
        if ((uint32)found != linked)
        {
            sint16 found_index = (sint16)found;
            uint32 flags;
            objects = level_object_table();
            flags = (uint16)level_object_from(objects, found_index)->flags;
            if (flags & 0x20 || subway2_level.gas_hint_seen == 0)
                SysPlayXA(118, 0, 1);
        }
    }
    handle = TextStatusMessage(subway2_gas_mains_closed_text, 0);
    if (handle != 0xFFFF)
        TextStringMakeNoise(handle, 1);
    subway2_level.gas_closed = (uint8)1;
    return 1;
}

static uint32 eligible(sint16 object_index)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 linked;
    sint32 kind = 666;
    FUNCTION_MARKER(0x80146FD8, "FULL.SUBWAY2.OVL");
    objects = level_object_table();
    linked = level_object_from(objects, object_index)->reference_id;
    if (linked == 0xFFFFFFFF)
        return 1;
    if (linked != 666)
    {
        uint32 definition_idx = level_object_from(objects, linked)->definition_index;
        LEVEL_DEFINITION_TABLE types = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
    }
    if (kind == 93)
    {
        sint16 linked_index = (sint16)linked;
        objects = level_object_table();
        if ((uint16)level_object_from(objects, linked_index)->flags & 0x20 || subway2_level.gas_closed || player_flashlight.node == 0)
            return 0;
        subway2_level.gas_hint_seen = (uint8)1;
        return 1;
    }
    if (kind == 46)
    {
        GAME_OBJECT *actor;
        objects = level_object_table();
        actor = level_object_from(objects, linked)->actor;
        return (actor->flags[1] & 0x80) == 0;
    }
    if (subway2_level.bomb_armed || subway2_level.bomb_effect_pending)
        return 0;
    {
        GAME_OBJECT *actor;
        sint32 found;
        objects = level_object_table();
        actor = level_object_from(objects, linked)->actor;
        if ((sint16)actor->parameters->health == -1)
            return 0;
        found = ObjectInvisibleMatchToRefID((sint16)linked, 93);
        if ((uint32)found != linked)
        {
            sint16 found_index = (sint16)found;
            objects = level_object_table();
            return ((uint16)level_object_from(objects, found_index)->flags & 0x20) == 0;
        }
    }
    return 1;
}

static void trigger(sint16 object_index)
{
    LEVEL_OBJECT_TABLE objects;
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 condition_idx;
    sint32 count;
    FUNCTION_MARKER(0x801471F8, "FULL.SUBWAY2.OVL");
    objects = level_object_table();
    if ((sint16)(uint16)level_object_from(objects, object_index)->reference_id == -1)
        return;
    LevelObjectiveAdd(1, -1, LevelObjectiveAdd(0, object_index, 0xFFFFFFFF));
    objectives = mission_objectives_active;
    if (objectives == NULL)
        return;
    count = objectives->conditions.count;
    if (count <= 0)
        return;
    condition_idx = 0;
    do
    {
        objectives->conditions_active |= (uint32)1 << (condition_idx & 31);
        ++condition_idx;
    } while ((sint32)condition_idx < count);
    return;
}

static const char *requirement(void)
{
    FUNCTION_MARKER(0x801472B0, "FULL.SUBWAY2.OVL");
    return "Need Explosives";
}

static const INTERACTION_TEXT_CALLBACK requirement_text = {INTERACTION_TEXT_VOID, {.no_args = requirement}};

static const char *describe(sint16 object_index, sint16 event)
{
    FUNCTION_MARKER(0x801472C0, "FULL.SUBWAY2.OVL");
    if (event == 3)
    {
        if (object_index != 666)
        {
            LEVEL_OBJECT_TABLE objects = level_object_table();
            uint32 definition_idx = level_object_from(objects, object_index)->definition_index;
            LEVEL_DEFINITION_TABLE types = level_definition_table();
            if (((sint16)(uint16)level_definition_read_from(types, definition_idx).classification) == 87)
                return "C4 Explosives";
        }
        return "Blocked Passage";
    }
    if (event == 4)
        return "Gas Mains";
    return NULL;
}

static const INTERACTION_TEXT_CALLBACK description_text = {INTERACTION_TEXT_IDENTITY_EVENT, {.identity_event = describe}};

static uint32 iSubway2Init(uint32 phase)
{
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *actor;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 definition_idx;
    LEVEL_DEFINITION_TABLE types;
    uint32 object_idx = 0;
    sint32 kind, object_count;
    FUNCTION_MARKER(0x8014736C, "FULL.SUBWAY2.OVL");
    subway2_level.linked_npc = NULL;
    subway2_level.bomb_object_index = (uint16)0xFFFF;
    subway2_level.blast_target_index = (uint16)0xFFFF;
    subway2_level.bomb_armed = (uint8)0;
    subway2_level.bomb_effect_pending = (uint8)0;
    subway2_level.gas_closed = (uint8)0;
    InterfaceViralRadarInit();
    mission_objectives_restore(&subway2_objective_states[0], 0);
    if (mission_objectives_active->objectives_active == 0)
        LevelObjectiveAdd(2, -1, 0);
    subway2_objective_states[0].objectives.names[2] = objective_target_text;
    if (phase == 3 || player_demo.active)
        start();
    else
        movie_resume_callback = &continuation;
    object_loop_sound_suppressed = 1;
    DamageSetDamagedCallback(bomb_hit);
    damage_on_death(hit);
    LevelSetObjectiveInstructionsCallback(&subway2_completion_callback);
    LevelSetEOLCallback(progress);
    npc_on_deactivated(&npc_washington_deactivate_callback);
    object_on_bomb(&subway2_bomb_action);
    UseSetLevSpecObjCallback(explosives);
    switch_on_decision(seal);
    ObjectSetQuipObjectCallback(eligible);
    level_object_notification_set(&subway2_object_notification);
    SetLockedStringCallback(&requirement_text);
    interaction_on_use(&description_text);
    object_count = level_metadata.object_count;
    if (object_count > 0)
    {
        do
        {
            objects = level_object_table();
            desc = level_object_from(objects, object_idx);
            actor = desc->actor;
            kind = 666;
            if (object_idx != 666)
            {
                definition_idx = desc->definition_index;
                types = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
            }
            if (kind == 88)
            {
                objectives = mission_objectives_active;
                subway2_level.bomb_object_index = (uint16)object_idx;
                if (objectives == 0 || (objectives->objectives_completed & 1) == 0)
                {
                    actor->flags[0] = (uint8)(actor->flags[0] | 0x10);
                }
            }
            else if (kind == 118)
            {
                objectives = mission_objectives_active;
                subway2_level.blast_target_index = (uint16)object_idx;
                if (objectives == 0 || (objectives->objectives_completed & 2) == 0)
                {
                    OBJECT_PARAMETERS *params = actor->parameters;
                    params->capacity = 0x7FFF;
                    params->health = 0x7FFF;
                }
            }
            else if (kind == 46)
            {
                GAME_OBJECT *found = ObjectMatchToRefID((sint16)object_idx, 53);
                sint32 linked_index = found->identity;
                sint32 linked_kind = 666;
                subway2_level.linked_npc = found;
                if (linked_index != 666)
                {
                    objects = level_object_table();
                    definition_idx = level_object_from(objects, linked_index)->definition_index;
                    types = level_definition_table();
                    linked_kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
                }
                actor->flags[0] = (uint8)(actor->flags[0] | 0x20);
                found = subway2_level.linked_npc;
                if (found->identity != (sint32)object_idx && linked_kind == 53)
                {
                    found->runtime_flags[3] = (uint8)(found->runtime_flags[3] | 2);
                }
                else
                    subway2_level.linked_npc = NULL;
                found = subway2_level.linked_npc;
                /* sf-subway2-absent-linked-npc repair */
                if (found && (sint16)found->parameters->health <= 0)
                {
                    npc_population.linked_death_count += 1;
                }
            }
            else if (kind == 123)
            {
                subway2_level.gas_closed = (uint8)(actor->flags[0] & 0x20);
            }
            else if (kind == 93)
            {
                uint32 linked;
                objects = level_object_table();
                linked = level_object_from(objects, object_idx)->reference_id;
                if (linked != 0xFFFFFFFF)
                {
                    sint32 linked_kind = 666;
                    if (linked != 666)
                    {
                        definition_idx = level_object_from(objects, linked)->definition_index;
                        types = level_definition_table();
                        linked_kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
                    }
                    if (linked_kind == 93)
                    {
                        sint16 linked_index = (sint16)linked;
                        objects = level_object_table();
                        if ((uint16)level_object_from(objects, linked_index)->flags & 0x20)
                            subway2_level.gas_hint_seen = (uint8)1;
                    }
                }
            }
            object_count = level_metadata.object_count;
            ++object_idx;
        } while ((sint32)object_idx < object_count);
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER subway2_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = iSubway2Init};

const LEVEL_OBJECT_NOTIFICATION subway2_object_notification = {
    LEVEL_NOTIFICATION_INDEX,
    {.index = trigger},
};

const LEVEL_COMPLETION_CALLBACK subway2_completion_callback = {LEVEL_COMPLETION_SIGNED, {.signed_call = stop}};

static const OBJECT_RESULT_CALLBACK subway2_bomb_action = {OBJECT_RESULT_NO_ARGUMENT, {.no_argument = complete}};
