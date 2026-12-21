#include "level.h"
#include "particle.h"
#include "mission.h"
#include "park.h"
#include "target.h"
#include "text.h"

static const OBJECT_RESULT_CALLBACK park_bomb_action;
static const OBJECT_RESULT_CALLBACK park_bomb_callback;
#include "damage.h"
#include "fog.h"
#include "runtime.h"
#include "game.h"
#include "save.h"
#include "npc.h"
#include "interface.h"
#include "player.h"
#include "object.h"

static const NPC_IDENTITY_CALLBACK park_combat_callback;

static const INTERACTION_TEXT_CALLBACK description_text;

static const char park_marcos_name[] = "Marcos";

static const char park_array_damaged_text[] = "Communications array damaged";
static const char bomb_remaining_message[] = "%d Bomb%s Remaining";

typedef struct
{
    uint8 total;
    uint8 completed;
} OBJECTIVE_PROGRESS;

typedef struct
{
    uint8 bomb_damage_warning_played;
    uint8 hostage_lost;
} PARK_MISSION_STATE;

static PARK_MISSION_STATE park_mission;
static OBJECTIVE_PROGRESS viral_bombs;
static GAME_OBJECT *park_hostage_actor;
static PARTICLE_WEATHER_PHASE park_weather;

void park_particles_reset(void)
{
    park_weather = (PARTICLE_WEATHER_PHASE){0};
}

void park_actor_reset(void)
{
    park_hostage_actor = NULL;
}

void park_objectives_reset(void)
{
    park_mission = (PARK_MISSION_STATE){0};
    viral_bombs = (OBJECTIVE_PROGRESS){0};
    park_actor_reset();
}

static sint32 park_particle_divide(uint32 dividend, sint32 divisor, uint32 site);
static void park_particle_fade(PARTICLE *particle, PARTICLE_EFFECT *request, uint32 depth);
static void park_particle_hide(PARTICLE *particle);
static sint32 park_particle_shift(uint32 value, uint32 amount);
static sint32 instructions(void);
static sint32 wording(uint32 total, uint32 completed, const char *format, const char *unit);
static uint32 expire(void);
static uint32 detonate(MISSION_OBJECTIVE_STATE *objectives);
static void damaged(sint16 id, sint16 source_id);
static uint32 rescue(void);
static uint32 rescued(GAME_OBJECT *actor);
static uint32 capture(void);
static void killed(sint16 victim, sint16 source_id);
static uint32 progress(void);
static uint32 report(uint32 pending);
static uint32 silence(void);
static uint32 music(void);
static uint32 combat(uint32 id);
static uint32 retaliate(uint32 id, uint32 pending);
static uint32 disarm(sint16 id, sint16 source_id);
static uint32 interact(void);
static uint32 activate(MISSION_OBJECTIVE_STATE *objectives);
static uint32 radio(sint16 id);
static uint32 iMuseumInit(sint16 id);
static void compass(uint8 enabled);
static const char *describe(sint16 mode);
static uint32 iParkInit(void);
static uint32 wind(void);
static sint32 ParticleGroupUpdateWind(sint32 angle);
static uint32 ParticleGroupUpdateRain(PARTICLE_EFFECT *rain);
static uint32 ParticleStartRain(void);
uint32 ParticleDisplayRain(PARTICLE_EFFECT *rain);
static const VEC4 park_splash_velocity_seed = {
    .u = {
          0, 4096,
          0, 0,
          }
};
static const VEC4 park_splash_bounds_seed = {
    .u = {
          15, 0,
          15, 0,
          }
};

static sint32 park_particle_divide(uint32 dividend, sint32 divisor, uint32 site)
{
    if (!divisor || divisor == -1 && dividend == 0x80000000)
    {
        arithmetic_fault(0x801480E4, site);
        abort();
    }
    return (sint32)dividend / divisor;
}

static void park_particle_fade(PARTICLE *particle, PARTICLE_EFFECT *request, uint32 depth)
{
    sint32 fade = (sint32)(depth >> 2) - (sint32)(depth >> 4) + ((sint8)request->depth_bias) - 16;
    particle->visual.primitive.depth = (fade < 0 ? 0 : (uint32)fade);
}

static void park_particle_hide(PARTICLE *particle)
{
    particle->visual.primitive.packet.line_g.p[1].xy.xy = 0x04000400;
    particle->visual.primitive.packet.line_g.p[0].xy.xy = 0x04000400;
}

static sint32 park_particle_shift(uint32 value, uint32 amount)
{
    amount &= 31;
    if (!amount)
        return (sint32)value;
    return (sint32)(value >> amount | ((value & 0x80000000) ? (~0u << (32 - amount)) : 0u));
}

static sint32 instructions(void)
{
    uint32 total, completed;
    const char *format, *unit;
    FUNCTION_MARKER(0x801469E8, "FULL.PARK.OVL");
    total = viral_bombs.total;
    format = "Locate and disarm %d%s viral bomb%s";
    completed = viral_bombs.completed;
    unit = " remaining";
    return wording(total, completed, format, unit);
}

static sint32 wording(uint32 total, uint32 completed, const char *format, const char *unit)
{
    const char *detail;
    FUNCTION_MARKER(0x80146A08, "FULL.PARK.OVL");
    detail = completed == total - 1 ? "it" : "them";
    return objective_remaining_text(park_bomb_objective_text, format, unit, detail, viral_bombs.completed, viral_bombs.total);
}

static uint32 expire(void)
{
    FUNCTION_MARKER(0x80146A64, "FULL.PARK.OVL");
    return detonate(mission_objectives_active);
}

static uint32 detonate(MISSION_OBJECTIVE_STATE *objectives)
{
    uint32 flags;
    ANIMATION *anim;
    LIST_NODE *node;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    LEVEL_DEFINITION_TABLE defs;
    uint32 def_idx;
    GAME_OBJECT *actor;
    uint16 id;
    FUNCTION_MARKER(0x80146A6C, "FULL.PARK.OVL");
    if (objectives != 0)
    {
        flags = objectives->conditions_failed & 2;
        if (flags != 0)
            return flags;
    }
    node = game_camera.view->scene;
    while (node != 0)
    {
        anim = node->value;
        id = anim->sort_mode & 0x3FF;
        if (((uint16)anim->sort_mode & 0x2000) != 0 && id != 666)
        {
            desc = level_object_at(id);
            def_idx = desc->definition_index;
            defs = level_definition_table();
            if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 46)
            {
                actor = desc->actor;
                if ((actor->flags[1] & 0x80) == 0)
                {
                    if ((sint16)actor->parameters->health > 0)
                        ObjectDetonateBomb(actor);
                }
            }
        }
        node = node->next;
    }
    return mission_fail(2, 63, 0);
}

static void damaged(sint16 id, sint16 source_id)
{
    uint32 completed;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x80146B94, "FULL.PARK.OVL");
    if ((uint32)source_id != player_actor_index)
    {
        (void)player_actor_index;
        return;
    }
    if (id != 666)
    {
        desc = level_object_at(id);
        def_idx = desc->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 4)
        {
            if ((uint32)park_mission.bomb_damage_warning_played != 0)
            {
                (void)(uint32)park_mission.bomb_damage_warning_played;
                return;
            }
            objectives = mission_objectives_active;
            if (objectives != 0)
            {
                completed = objectives->objectives_completed & 4;
                if (completed != 0)
                {
                    (void)completed;
                    return;
                }
            }
            park_mission.bomb_damage_warning_played = 1;
            {
                SysPlayXA(71, 0, 1);
                return;
            }
        }
    }
    ObjectBombDamagedCallback(id);
    {
        mission_warning(id);
        return;
    }
}

static uint32 rescue(void)
{
    FUNCTION_MARKER(0x80146CC0, "FULL.PARK.OVL");
    return rescued(park_hostage_actor);
}

static uint32 rescued(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80146CC8, "FULL.PARK.OVL");
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 8);
    return LevelObjectiveComplete(1);
}

static uint32 capture(void)
{
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 blocked;
    sint16 taker_id;
    FUNCTION_MARKER(0x80146CF4, "FULL.PARK.OVL");
    NPCCombatModeCallback(0);
    taker_id = park_hostage_actor->identity;
    weapon_callbacks.hit = NULL;
    NPCInitHostageTaker(taker_id);
    blocked = park_mission.hostage_lost;
    if (blocked != 0)
        return blocked;
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        blocked = objectives->objectives_completed & 2;
        if (blocked != 0)
            return blocked;
    }
    SysSoundQueueXA(-1, 65);
    GameSysSetLetterBoxMode(1);
    JoystickDeactivate();
    CASRequestAction(((sint32)player_actor_index), 92);
    game_session.scripted = 1;
    return rescue();
}

static void killed(sint16 victim, sint16 source_id)
{
    uint32 victim_id = victim;
    sint16 id;
    sint32 kind, linked_id;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    GAME_OBJECT *actor;
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 mask;
    FUNCTION_MARKER(0x80146DAC, "FULL.PARK.OVL");
    id = victim_id;
    if (id == 666)
        kind = 666;
    else
    {
        objects = level_object_table();
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    if (kind == 1)
    {
        if (level_mission.failure_started != 0)
        {
            (void)(victim_id << 16);
            return;
        }
        if (id == npc_population.scripted[0])
        {
            SysSoundQueueXA(-1, 74);
            StringContactMeiXingMsg();
            {
                LevelObjectiveComplete(3);
                return;
            }
        }
        linked_id = park_hostage_actor->identity;
        if (id != linked_id)
        {
            (void)linked_id;
            return;
        }
        {
            capture();
            return;
        }
    }
    if (kind == 53)
    {
        if (level_mission.failure_started != 0)
        {
            (void)(victim_id << 16);
            return;
        }
        objects = level_object_table();
        desc = level_object_from(objects, id);
        linked_id = desc->reference_id;
        if (linked_id != -1 && linked_id != 666)
        {
            def_idx = level_object_from(objects, linked_id)->definition_index;
            defs = level_definition_table();
            if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 46)
            {
                NPCCopKilledWashington(id, source_id, linked_id, 0, 0);
                return;
            }
        }
        if ((uint32)park_mission.hostage_lost != 0)
        {
            (void)1;
            return;
        }
        park_mission.hostage_lost = 1;
        {
            LevelMissionFailed(1, 66, 1);
            return;
        }
    }
    if (kind == 46)
    {
        objectives = mission_objectives_active;
        if (objectives != 0)
        {
            mask = objectives->conditions_failed & 4;
            /* the bit2 branch returns the bit4 delay-slot result */
            if ((objectives->conditions_failed & 2) != 0 || mask != 0)
            {
                (void)mask;
                return;
            }
        }
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        mask = actor->flags[1] & 0x80;
        if (mask != 0)
        {
            (void)mask;
            return;
        }
        InterfaceCountdownReset(0);
        {
            mission_fail(1, 107, 0);
            return;
        }
    }
    if (kind != 4)
    {
        (void)4;
        return;
    }
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        mask = objectives->objectives_completed & 4;
        if (mask != 0)
        {
            (void)mask;
            return;
        }
        mask = objectives->conditions_failed & 8;
        if (mask != 0)
        {
            (void)mask;
            return;
        }
    }
    SysSoundQueueXA(-1, 72);
    StringContactMeiXingMsg();
    {
        LevelMissionFailed(3, -1, 0);
        return;
    }
}

static uint32 progress(void)
{
    FUNCTION_MARKER(0x8014708C, "FULL.PARK.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 pending)
{
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x80147094, "FULL.PARK.OVL");
    if (pending == 0)
    {
        objectives = mission_objectives_active;
        if (objectives != 0)
        {
            if ((objectives->objectives_completed & 1) != 0 && (objectives->objectives_completed & 2) != 0 && (objectives->objectives_completed & 8) != 0)
            {
                SysPlayXA(75, 0, 1);
                return 1;
            }
        }
    }
    objectives_report();
    return 0;
}

static uint32 silence(void)
{
    FUNCTION_MARKER(0x80147108, "FULL.PARK.OVL");
    SysStopSong(0, 22);
    return SysStopSong(0, 23);
}

static uint32 music(void)
{
    FUNCTION_MARKER(0x80147138, "FULL.PARK.OVL");
    SysPlaySong(0, 22, 0, 0);
    return SysSoundPlayPeriodicSong(0, 23);
}

static uint32 combat(uint32 id)
{
    FUNCTION_MARKER(0x80147170, "FULL.PARK.OVL");
    return retaliate(id, park_mission.hostage_lost);
}

static const NPC_IDENTITY_CALLBACK park_combat_callback = {NPC_IDENTITY_WORD, {.word_identity = combat}};

static uint32 retaliate(uint32 id, uint32 pending)
{
    sint32 taker_id;
    FUNCTION_MARKER(0x80147178, "FULL.PARK.OVL");
    if (pending != 0)
        return pending;
    taker_id = park_hostage_actor->identity;
    if ((sint16)id != taker_id)
        return taker_id;
    NPCCombatModeCallback(0);
    return NPCShootHostage(park_hostage_actor->identity);
}

static uint32 disarm(sint16 id, sint16 source_id)
{
    GAME_OBJECT *linked;
    LEVEL_OBJECT_TABLE objects;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 completed, total, blocked, duration;
    GAME_OBJECT *actor;
    sint32 linked_id, health;
    FUNCTION_MARKER(0x801471D0, "FULL.PARK.OVL");
    linked = ObjectMatchToRefID(id, 53);
    if ((uint32)source_id == player_actor_index)
    {
        linked_id = linked->identity;
        if (linked_id != id && linked_id != 666)
        {
            objects = level_object_table();
            def_idx = level_object_from(objects, linked_id)->definition_index;
            defs = level_definition_table();
            if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 53)
            {
                SysPlayXA(67, 0, 1);
                return NPCHazmatStart(linked->identity);
            }
        }
    }
    objectives = mission_objectives_active;
    completed = (uint8)(viral_bombs.completed + 1);
    viral_bombs.completed = completed;
    if (objectives != 0)
    {
        blocked = objectives->conditions_failed & 4;
        if (blocked != 0)
            return blocked;
    }
    total = viral_bombs.total;
    if (completed < total)
    {
        objective_interaction_message(bomb_remaining_message, total - completed);
        instructions();
        blocked = level_mission.failure_pending;
        if (blocked != 0)
            return blocked;
        actor = player_actor;
        health = (sint16)actor->parameters->health;
        if (health <= 0)
            return health;
        if (actor->character_animation->mode.kind == 6)
            return 6;
        duration = (uint32)strlen(mission_checkpoint_text) * 2u + 24u;
        LevelMissionCtrMsg(mission_checkpoint_text, duration);
        return SaveCreateContinue();
    }
    InterfaceCountdownAbort();
    instructions();
    SysSoundQueueXA(-1, 78);
    StringContactMeiXingMsg();
    objectives = mission_objectives_active;
    if (objectives != 0)
        objectives->conditions_active &= 0xFFFFFFFB;
    return LevelObjectiveComplete(0);
}

static uint32 interact(void)
{
    FUNCTION_MARKER(0x801473F4, "FULL.PARK.OVL");
    return activate(mission_objectives_active);
}

static uint32 activate(MISSION_OBJECTIVE_STATE *objectives)
{
    GAME_OBJECT *actor;
    LEVEL_OBJECT_TABLE objects;
    sint32 id;
    FUNCTION_MARKER(0x801473FC, "FULL.PARK.OVL");
    if (objectives != 0 && (objectives->conditions_failed & 8) != 0)
        TextStatusMessage(park_array_damaged_text, 0);
    else
    {
        SysSoundQueueXA(-1, 73);
        GameSysSetLetterBoxMode(1);
        JoystickDeactivate();
        CASRequestAction(((sint32)player_actor_index), 92);
        game_session.scripted = 1;
        LevelObjectiveAdd(3, -1, 1);
        id = npc_population.scripted[0];
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFD);
        objectives = mission_objectives_active;
        if (objectives != 0)
            objectives->conditions_active &= 0xFFFFFFF7;
        LevelObjectiveComplete(2);
    }
    return 1;
}

static uint32 radio(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 grp;
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x801474F8, "FULL.PARK.OVL");
    objects = level_object_table();
    grp = level_object_from(objects, id)->setting;
    if ((sint32)grp >= 100)
        grp -= 100;
    (void)((sint16)level_metadata.selected_level);
    if (radio_group_uses_track(70, grp) != 0)
    {
        objectives = mission_objectives_active;
        if (objectives != 0)
            objectives->objectives_new |= 4;
    }
    return 1;
}

static uint32 iMuseumInit(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    uint32 reply;
    MISSION_OBJECTIVE_STATE *objectives;
    sint16 linked_id;
    sint32 def_idx, kind;
    FUNCTION_MARKER(0x80147590, "FULL.PARK.OVL");
    objects = level_object_table();
    linked_id = (sint16)(uint16)level_object_from(objects, id)->reference_id;
    if (linked_id == -1)
        return LevelObjectiveAdd(1, id, 666);
    if (linked_id == 666)
        kind = 666;
    else
    {
        def_idx = level_object_from(objects, linked_id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    if (kind != 4)
        return kind;
    reply = LevelObjectiveAdd(2, id, 4);
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        objectives->conditions_active |= 8;
        reply = objectives->objectives_new & 0xFFFFFFFB;
        objectives->objectives_new = reply;
    }
    return reply;
}

static void compass(uint8 enabled)
{
    FUNCTION_MARKER(0x80147690, "FULL.PARK.OVL");
    LevelSetDirectionPointerFlag(enabled);
}

static const char *describe(sint16 mode)
{
    FUNCTION_MARKER(0x801476B0, "FULL.PARK.OVL");
    if (mode == 1)
        return "Communications array";
    return NULL;
}

static const INTERACTION_TEXT_CALLBACK description_text = {INTERACTION_TEXT_EVENT, {.event = describe}};

static uint32 iParkInit(void)
{
    const char *label;
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 active_flags, has_guard_chain;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    uint32 id, bomb_count;
    GAME_OBJECT *linked;
    sint32 kind, linked_id, subject_id, object_count, timer;
    FUNCTION_MARKER(0x801476D4, "FULL.PARK.OVL");
    EGSDisplayRegisterFogScrim(&fog_scrim_park);
    park_hostage_actor = NULL;
    viral_bombs.total = 0;
    viral_bombs.completed = 0;
    park_mission.bomb_damage_warning_played = 0;
    park_mission.hostage_lost = 0;
    InterfaceViralRadarInit();
    ParticleStartRain();
    park_objective_states[0].objectives.names[0] = park_bomb_objective_text;
    mission_objectives_restore(&park_objective_states[0], 0);
    objectives = mission_objectives_active;
    active_flags = objectives->objectives_active;
    if (active_flags == 0)
    {
        LevelObjectiveAdd(4, -1, LevelObjectiveAdd(0, -1, active_flags));
        objectives = mission_objectives_active;
        if (objectives != 0)
            objectives->conditions_active |= 7;
        InterfaceStartCountdownAfterGameCam(1200, 0, expire);
    }
    else if (objectives == 0 || (objectives->objectives_completed & 1) == 0)
    {
        timer = GetStereoMode();
        InterfaceStartCountdownAfterGameCam((sint16)(timer / 20), 0, expire);
    }
    music();
    DamageSetDamagedCallback(damaged);
    damage_on_death(killed);
    LevelSetEOLCallback(progress);
    LevelSetObjectiveInstructionsCallback(&park_completion_callback);
    if (mission_objectives_active == 0 || (mission_objectives_active->objectives_completed & 2) == 0)
        NPCCombatModeCallback(&park_combat_callback);
    npc_on_deactivated(&npc_washington_deactivate_callback);
    object_on_bomb(&park_bomb_action);
    UseSetBombCallback(&park_bomb_callback);
    ObjectSetQuipObjectCallback(radio);
    level_object_notification_set(&park_object_notification);
    object_on_trigger(compass);
    interaction_on_use(&description_text);
    id = 0;
    object_count = level_metadata.object_count;
    if (object_count > 0)
    {
        do
        {
            kind = 666;
            if (id != 666)
            {
                objects = level_object_table();
                def_idx = level_object_from(objects, id)->definition_index;
                defs = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
            }
            if (kind == 1)
            {
                objects = level_object_table();
                desc = level_object_from(objects, id);
                linked_id = desc->reference_id;
                if (linked_id != -1 && linked_id != 666)
                {
                    def_idx = level_object_from(objects, linked_id)->definition_index;
                    defs = level_definition_table();
                    if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 53)
                    {
                        actor = desc->actor;
                        objectives = mission_objectives_active;
                        park_hostage_actor = actor;
                        if (objectives == 0 || (objectives->objectives_completed & 2) == 0)
                            NPCInitHostageTaker(actor->identity);
                        else
                        {
                            do
                            {
                                kind = 666;
                                if (linked_id != 666)
                                {
                                    objects = level_object_table();
                                    def_idx = level_object_from(objects, linked_id)->definition_index;
                                    defs = level_definition_table();
                                    kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
                                }
                                if (kind == 53)
                                {
                                    objects = level_object_table();
                                    actor = level_object_from(objects, linked_id)->actor;
                                    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
                                }
                                objects = level_object_table();
                                linked_id = level_object_from(objects, linked_id)->reference_id;
                            } while (linked_id != -1);
                        }
                    }
                }
            }
            else if (kind == 53)
            {
                objects = level_object_table();
                linked_id = level_object_from(objects, id)->reference_id;
                has_guard_chain = linked_id == -1;
                if (linked_id != -1 && linked_id != 666)
                {
                    def_idx = level_object_from(objects, linked_id)->definition_index;
                    defs = level_definition_table();
                    has_guard_chain = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 53;
                }
                if (has_guard_chain != 0)
                {
                    linked = ObjectMatchToRefIDByCatID((sint16)id, 2);
                    if ((sint16)linked->parameters->health <= 0)
                        park_mission.hostage_lost = 1;
                }
            }
            else if (kind == 46)
            {
                objects = level_object_table();
                bomb_count = viral_bombs.total;
                actor = level_object_from(objects, id)->actor;
                viral_bombs.total = bomb_count + 1;
                if ((actor->flags[1] & 0x80) != 0)
                    viral_bombs.completed += 1;
                linked = ObjectMatchToRefID((sint16)id, 53);
                subject_id = linked->identity;
                kind = 666;
                if (subject_id != 666)
                {
                    objects = level_object_table();
                    def_idx = level_object_from(objects, subject_id)->definition_index;
                    defs = level_definition_table();
                    kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
                }
                if ((uint32)linked->identity != id && kind == 53)
                {
                    if (((actor->flags[0] | (uint32)actor->flags[1] << 8) & 0x8020) != 0x20)
                        linked->runtime_flags[3] = (uint8)(linked->runtime_flags[3] | 2);
                }
                if ((sint16)linked->parameters->health <= 0)
                    npc_population.linked_death_count += 1;
            }
            object_count = level_metadata.object_count;
            id += 1;
        } while ((sint32)id < object_count);
    }
    viral_bombs.total -= 1u;
    instructions();
    subject_id = npc_population.scripted[0];
    if (subject_id != -1)
    {
        objects = level_object_table();
        desc = level_object_from(objects, subject_id);
        actor = desc->actor;
        if (actor->runtime_flags[2] == 2)
        {
            label = park_marcos_name;
            npc = desc->actor->state;
            interface_radar.primary_label = label;
            npc->policy = 11;
            if (mission_objectives_active == 0 || (mission_objectives_active->objectives_completed & 4) == 0)
            {
                subject_id = npc_population.scripted[0];
                objects = level_object_table();
                actor = level_object_from(objects, subject_id)->actor;
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            }
        }
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER park_level_initializer = {.kind = LEVEL_INITIALIZER_NO_PHASE, .invoke.no_phase = iParkInit};

static uint32 wind(void)
{
    FUNCTION_MARKER(0x80147E2C, "FULL.PARK.OVL");
    return ParticleGroupUpdateWind((sint32)park_weather.wind_angle);
}

static sint32 ParticleGroupUpdateWind(sint32 angle)
{
    sint32 c_angle, s_variation, phase, amplitude, c_phase;
    sint32 wind_z;
    uint32 wind_angle;
    FUNCTION_MARKER(0x80147E34, "FULL.PARK.OVL");
    c_angle = rcos(angle);
    s_variation = rsin((sint32)park_weather.wind_variation);
    phase = (s_variation >> 5) + 512;
    amplitude = (s_variation + c_angle + 16384) >> 6;
    c_phase = rcos(phase);
    wind_z = (amplitude * rsin(phase)) >> 12;
    wind_angle = park_weather.wind_angle;
    park_weather.wind_variation += 4;
    park_weather.wind_angle = wind_angle + 3;
    particle_system.wind_x = (amplitude * c_phase) >> 12;
    particle_system.wind_z = wind_z;
    return wind_z;
}

static uint32 ParticleGroupUpdateRain(PARTICLE_EFFECT *rain)
{
    sint32 s_phase;
    uint32 fall_bits, phase, variation;
    FUNCTION_MARKER(0x80147EFC, "FULL.PARK.OVL");
    s_phase = rsin((sint32)park_weather.rain_phase);
    fall_bits = (s_phase >> 3) + (rsin((sint32)park_weather.rain_variation) >> 3) - 24576;
    phase = park_weather.rain_phase;
    variation = park_weather.rain_variation;
    rain->acceleration = (sint16)fall_bits;
    park_weather.rain_phase = phase + 192;
    park_weather.rain_variation = variation + 256;
    return wind();
}

static uint32 ParticleStartRain(void)
{
    VEC4 vel;
    VEC4 bounds, pos;
    uint32 player_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *motion;
    PARTICLE_EFFECT *rain;
    FUNCTION_MARKER(0x80147F8C, "FULL.PARK.OVL");
    bounds.u[0] = particle_weather_extent.u[0];
    bounds.u[1] = particle_weather_extent.u[1];
    bounds.u[2] = particle_weather_extent.u[2];
    bounds.u[3] = particle_weather_extent.u[3];
    player_id = player_actor_index;
    vel.u[0] = particle_weather_velocity.u[0];
    vel.u[1] = particle_weather_velocity.u[1];
    vel.u[2] = particle_weather_velocity.u[2];
    vel.u[3] = particle_weather_velocity.u[3];
    objects = level_object_table();
    actor = level_object_from(objects, player_id)->actor;
    motion = actor->movement;
    pos.u[0] = motion->translation.cur[0].u[0];
    pos.u[1] = motion->translation.cur[0].u[1];
    pos.u[2] = motion->translation.cur[0].u[2];
    pos.u[3] = motion->translation.cur[0].u[3];
    pos.u[1] += 255;
    ParticleInitEmitterMask(&pos.xyz, &bounds);
    ParticleInitLifeColor(1, 0x202020);
    particle_emitter.flags = 512;
    ParticleInitDirection(&vel.xyz, 0, 0);
    rain = ParticlePoolAllocate(80, 0);
    if (!rain)
    {
        /* authorized sf-rain-effect-allocation-null repair */
        DEBUG_OUTPUT(fprintf(stderr, "SF: rain effect allocation failed\n"));
        abort();
    }
    if (rain != 0)
    {
        rain->acceleration = (sint16)0xD6EA;
        rain->update = 1;
        rain->scale = (uint8)0;
        rain->parameter = (sint16)0;
        rain->geometry = 3;
        ParticleStart(rain, 80);
    }
    rain->geometry = 5;
    return 5;
}

uint32 ParticleDisplayRain(PARTICLE_EFFECT *rain)
{
    FUNCTION_MARKER(0x801480E4, "FULL.PARK.OVL");
    uint32 player_id = player_actor_index;
    CAMERA *camera = &game_camera;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, player_id)->actor;
    VIEW *view;
    uint32 view_ready = CameraGetDisplay(camera, &view);
    sint32 idx = rain->head;
    ParticleGroupUpdateRain(rain);
    ANIMATION_LIGHTING *lighting = actor->animation->lighting;
    sint32 light = park_particle_shift(lighting->color.r + lighting->color.g + lighting->color.b, 1);
    uint16 fall_bits = rain->acceleration;
    sint32 wind_x = park_particle_shift(particle_system.wind_x, 3);
    sint32 fall_speed = (sint8)(fall_bits >> 8);
    sint32 wind_z = park_particle_shift(particle_system.wind_z, 3);
    if (light >= 4097)
        light = 4096;
    sint32 tint = park_particle_shift(light, 6) + 16;
    uint32 rgb = tint * 0x00010101u;
    uint32 bright = (rgb & 0xFF000000) ? (rgb & 0x00FFFFFF | 0x50000000) : (rgb | 0x50000000);
    uint32 dim = park_particle_shift(tint, 1) * 0x00010101u;
    if (player_aim.mode && player_weapon_kind == 12)
    {
        bright &= 0xFF00FF00;
        dim &= 0x0000FF00;
    }
    (void)actor->animation->parts[13]->world.t[0];
    uint32 actor_y = actor->animation->parts[13]->world.t[1];
    FRAME *frame = actor->animation->parts[13];
    sint32 floor_height = particle_system.floor_height;
    (void)frame->world.t[2];
    uint32 floor_y = ParticleFindFloor(floor_height);
    if (!view_ready)
    {
        /* authorized repair: reject an unproduced required model pointer */
        DEBUG_OUTPUT(fprintf(stderr, "SF PARK 801480E4: missing required particle camera resource\n"));
        abort();
    }
    uint32 anchor_x = view->frame->world.t[0];
    uint32 camera_y = 0u - view->frame->world.t[1];
    uint32 anchor_z = view->frame->world.t[2];
    uint16 forward_x = view->frame->world.m[0][2];
    (void)view->frame->world.m[1][2];
    uint16 forward_z = view->frame->world.m[2][2];
    anchor_x += park_particle_shift((uint32)(sint32)(sint16)forward_x, 3);
    anchor_z += park_particle_shift((uint32)(sint32)(sint16)forward_z, 3);
    if (idx < 0)
        return floor_y;
    uint32 reply;
    do
    {
        PARTICLE *particle = &particle_system.particles[idx];
        sint32 life;
        uint32 parity = idx & 1;
        if ((sint32)parity >= particle->life)
        {
            hd_effect_reset(&particle->render);
            uint32 rand_x = randPSX();
            particle->position.u[1] = 0 - actor_y - ((idx & 31) - 260);
            particle->position.u[0] = anchor_x + (rand_x & 1023) - 511;
            uint32 rand_z = randPSX();
            particle->life = (sint16)3;
            particle->visual.primitive.packet.line_g.p[0].rgbc.rgbc = bright;
            particle->visual.primitive.packet.line_g.p[1].rgbc.rgbc = dim;
            particle->position.u[2] = anchor_z + (rand_z & 1023) - 511;
        }
        uint32 x = particle->position.u[0];
        if ((sint32)x < (sint32)(anchor_x - 511))
        {
            hd_effect_reset(&particle->render);
            particle->position.u[0] = x + 1023;
        }
        x = particle->position.u[0];
        if ((sint32)(anchor_x + 511) < (sint32)x)
        {
            hd_effect_reset(&particle->render);
            particle->position.u[0] = x - 1023;
        }
        uint32 z = particle->position.u[2];
        if ((sint32)z < (sint32)(anchor_z - 511))
        {
            hd_effect_reset(&particle->render);
            particle->position.u[2] = z + 1023;
        }
        z = particle->position.u[2];
        if ((sint32)(anchor_z + 511) < (sint32)z)
        {
            hd_effect_reset(&particle->render);
            particle->position.u[2] = z - 1023;
        }
        VEC3 prev_pos;
        prev_pos.u[0] = particle->position.u[0];
        prev_pos.u[1] = particle->position.u[1];
        prev_pos.u[2] = particle->position.u[2];
        (void)particle->position.u[3];
        uint32 new_y = particle->position.u[1] + fall_speed;
        particle->position.u[1] = new_y;
        VEC3 proj;
        if ((sint32)floor_y < (sint32)new_y)
        {
            x = particle->position.u[0];
            z = particle->position.u[2];
            particle->position.u[0] = x + wind_x;
            particle->position.u[2] = z + wind_z;
            EGSDisplayTransformWorldToScreen(&prev_pos, &proj);
            if ((sint32)proj.u[2] <= 0)
                park_particle_hide(particle);
            else
            {
                uint32 prev_x = proj.u[0];
                particle->visual.primitive.packet.line_g.p[1].xy.xy = (proj.u[0] & 0xFFFF) - (proj.u[1] << 16);
                EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
                if ((sint32)proj.u[2] <= 0)
                    park_particle_hide(particle);
                else
                {
                    uint32 dx = proj.u[0] - prev_x;
                    if ((sint32)dx < 0)
                        dx = 0 - dx;
                    if ((sint32)dx >= 64)
                        park_particle_hide(particle);
                    else
                    {
                        particle->visual.primitive.packet.line_g.p[0].xy.xy = (proj.u[0] & 0xFFFF) - (proj.u[1] << 16);
                        park_particle_fade(particle, rain, proj.u[2]);
                        particle_line_capture(particle, &particle->position.xyz, &prev_pos, NULL);
                    }
                }
            }
        }
        else
        {
            if (particle_system.direction_pointer_flag)
            {
                park_particle_hide(particle);
                particle->life = (sint16)1;
            }
            else
            {
                life = particle->life;
                if (life == 3)
                {
                    sint32 offset = park_particle_divide(wind_x * (floor_y - prev_pos.u[1]), fall_speed, 0x80148538);
                    particle->position.u[0] = prev_pos.u[0] + offset;
                    offset = park_particle_divide(wind_z * (floor_y - prev_pos.u[1]), fall_speed, 0x80148590);
                    particle->position.u[2] = prev_pos.u[2] + offset;
                    if (!parity)
                    {
                        particle->visual.primitive.packet.line_g.p[1].rgbc.rgbc = bright & 0x00FFFFFF;
                        particle->visual.primitive.packet.line_g.p[0].rgbc.rgbc = ((dim & 0xFF000000) ? (dim & 0x00FFFFFF | 0x50000000) : (dim | 0x50000000));
                    }
                }
                particle->position.u[1] = floor_y;
                EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
                if ((sint32)proj.u[2] <= 0)
                    park_particle_hide(particle);
                else
                {
                    uint32 shift = park_particle_shift(camera_y - floor_y, 8);
                    uint32 half_width = park_particle_shift((uint32)(2 * (4 - life)), shift);
                    particle->visual.primitive.packet.line_g.p[0].xy.xy = (proj.u[0] - half_width & 0xFFFF) - (proj.u[1] << 16);
                    particle->visual.primitive.packet.line_g.p[1].xy.xy = (proj.u[0] + half_width & 0xFFFF) - (proj.u[1] << 16);
                    park_particle_fade(particle, rain, proj.u[2]);
                    const float render_offsets[2][2] = {
                        {-(float)half_width, 0},
                        {(float)half_width,  0}
                    };
                    particle_line_capture(particle, &particle->position.xyz, &particle->position.xyz, render_offsets);
                }
            }
            particle->life = (sint16)((uint16)(((uint16)particle->life) - 1u));
        }
        uint8 flags = particle->visual.primitive.packet.line_g.p[0].rgbc.code;
        particle->visual.primitive.packet.line_g.p[0].rgbc.code = (uint8)(flags | 2);
        idx = particle->next;
        reply = (uint32)idx << 1;
    } while (idx >= 0);
    return reply;
}

uint32 ParticleFootSplash(uint32 foot)
{
    VEC4 vel;
    VEC4 bounds;
    VEC3 pos;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    uint32 part_idx, rgb, flags, floor_y;
    PARTICLE_EFFECT *effect;
    sint32 light, intensity;
    sint16 forward_x, forward_z;
    FUNCTION_MARKER(0x80148804, "FULL.PARK.OVL");
    vel.u[0] = park_splash_velocity_seed.u[0];
    vel.u[1] = park_splash_velocity_seed.u[1];
    vel.u[2] = park_splash_velocity_seed.u[2];
    vel.u[3] = park_splash_velocity_seed.u[3];
    bounds.u[0] = park_splash_bounds_seed.u[0];
    bounds.u[1] = park_splash_bounds_seed.u[1];
    bounds.u[2] = park_splash_bounds_seed.u[2];
    bounds.u[3] = park_splash_bounds_seed.u[3];
    if (((sint16)particle_system.particle_count) + 16 >= 120)
        return 0;
    actor = player_actor;
    anim = actor->animation;
    light = (anim->lighting->color.r + anim->lighting->color.g + anim->lighting->color.b) >> 1;
    if (light > 4096)
        light = 4096;
    intensity = (light >> 6) + 64;
    rgb = ((uint32)(intensity + (intensity >> 2)) << 16) + ((uint32)intensity << 8) + (uint32)intensity;
    part_idx = foot != 0 ? 7 : 1;
    pos.u[0] = anim->parts[part_idx]->world.t[0];
    pos.u[1] = (actor->animation)->parts[part_idx]->world.t[1];
    pos.u[2] = (actor->animation)->parts[part_idx]->world.t[2];
    pos.u[1] = particle_system.floor_height;
    SetXACallbackFunction(0x555, 0, 255);
    ParticleInitLifeColorFade(8, rgb);
    actor = player_actor;
    forward_x = actor->animation->frame->world.m[0][2];
    vel.u[0] = forward_x;
    vel.u[1] = actor->animation->frame->world.m[1][2];
    forward_z = actor->animation->frame->world.m[2][2];
    vel.u[0] = forward_z;
    vel.u[2] = -forward_x;
    flags = actor->character_animation->flags[0];
    particle_emitter.flags = 0x688;
    vel.u[1] = (flags & 8) != 0 ? 512 : 256;
    pos.u[0] += forward_z >> 9;
    pos.u[2] += (sint32)vel.u[2] >> 9;
    ParticleInitEmitterMask(&pos, &bounds);
    ParticleInitDirection(&vel.xyz, 2047, 3);
    effect = ParticlePoolAllocate(8, 0);
    if (effect != 0)
    {
        effect->scale = (uint8)2;
        floor_y = (uint16)particle_system.floor_height;
        effect->acceleration = (sint16)0xD6EA;
        effect->update = 7;
        effect->geometry = 3;
        effect->parameter = (sint16)floor_y;
        ParticleStart(effect, 8);
        effect->depth_bias = (uint8)0xF6;
    }
    vel.u[2] = 0 - vel.u[2];
    pos.u[0] += (sint32)vel.u[2] >> 8;
    vel.u[0] = 0 - vel.u[0];
    pos.u[2] += (sint32)vel.u[0] >> 8;
    ParticleInitEmitterMask(&pos, &bounds);
    ParticleInitDirection(&vel.xyz, 2047, 3);
    effect = ParticlePoolAllocate(8, 0);
    if (effect == 0)
        return 0;
    effect->scale = (uint8)2;
    floor_y = (uint16)particle_system.floor_height;
    effect->acceleration = (sint16)0xD6EA;
    effect->update = 7;
    effect->geometry = 3;
    effect->parameter = (sint16)floor_y;
    ParticleStart(effect, 8);
    effect->depth_bias = (uint8)0xF6;
    return 0xFFFFFFF6;
}

const LEVEL_OBJECT_NOTIFICATION park_object_notification = {
    LEVEL_NOTIFICATION_INDEX_RESULT,
    {.index_result = iMuseumInit},
};

const LEVEL_COMPLETION_CALLBACK park_completion_callback = {LEVEL_COMPLETION_UNSIGNED, {.unsigned_call = silence}};

static const OBJECT_RESULT_CALLBACK park_bomb_callback = {OBJECT_RESULT_NO_ARGUMENT, {.no_argument = interact}};

static const OBJECT_RESULT_CALLBACK park_bomb_action = {OBJECT_RESULT_PAIR, {.pair = disarm}};
