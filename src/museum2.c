#include "level.h"
#include "voice.h"
#include "camera.h"
#include "object.h"
#include "target.h"
#include "movie.h"
#include "events.h"

static const MOVIE_RESUME_CALLBACK continuation;
static const OBJECT_RESULT_CALLBACK museum2_key_callback;
static const OBJECT_RESULT_CALLBACK museum2_movie_callback;
#include "damage.h"
#include "weapon.h"
#include "game.h"
#include "save.h"
#include "museum2.h"
#include "npc.h"
#include "player.h"
#include "common.h"

MUSEUM2_LEVEL_STATE museum2_level;

static const NPC_IDENTITY_CALLBACK museum2_deactivate_callback;
static const NPC_IDENTITY_CALLBACK museum2_combat_callback;

static const INTERACTION_TEXT_CALLBACK locked_text;
static const INTERACTION_TEXT_CALLBACK description_text;

static const TEXTURE_POINT museum2_texture_destinations[6] = {
    {448, 32 },
    {448, 64 },
    {448, 96 },
    {448, 128},
    {448, 160},
    {448, 192},
};

static const TEXTURE_POINT museum2_texture_frames0[9] = {
    {464, 0  },
    {464, 32 },
    {464, 64 },
    {464, 96 },
    {464, 128},
    {464, 160},
    {464, 192},
    {464, 224},
    {480, 0  },
};

static const TEXTURE_POINT museum2_texture_frames1[9] = {
    {464, 0  },
    {464, 32 },
    {464, 64 },
    {464, 96 },
    {464, 128},
    {464, 160},
    {464, 192},
    {464, 224},
    {480, 0  },
};

static const TEXTURE_POINT museum2_texture_frames2[9] = {
    {464, 0  },
    {464, 32 },
    {464, 64 },
    {464, 96 },
    {464, 128},
    {464, 160},
    {464, 192},
    {464, 224},
    {480, 0  },
};

static const TEXTURE_POINT museum2_texture_frames3[9] = {
    {464, 0  },
    {464, 32 },
    {464, 64 },
    {464, 96 },
    {464, 128},
    {464, 160},
    {464, 192},
    {464, 224},
    {480, 0  },
};

static const TEXTURE_POINT museum2_texture_frames4[9] = {
    {464, 0  },
    {464, 32 },
    {464, 64 },
    {464, 96 },
    {464, 128},
    {464, 160},
    {464, 192},
    {464, 224},
    {480, 0  },
};

static const TEXTURE_POINT museum2_texture_frames5[9] = {
    {464, 0  },
    {464, 32 },
    {464, 64 },
    {464, 96 },
    {464, 128},
    {464, 160},
    {464, 192},
    {464, 224},
    {480, 0  },
};

uint32 TGTMUSEUM2ObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);

static TEXTURE_ANIMATION *texture0(void);
static TEXTURE_ANIMATION *texture5(void);
static TEXTURE_ANIMATION *texture1(void);
static TEXTURE_ANIMATION *texture3(void);
static TEXTURE_ANIMATION *texture2(void);
static uint32 radio(uint32 voice);
static void killed(sint16 victim, sint16 source_id);
static uint32 fail(uint32 actor_id, uint32 pending);
static intptr respond(void);
static intptr retaliate(uint32 pending);
static uint32 released(sint16 id);
static uint32 music(void);
static uint32 progress(void);
static uint32 report(uint32 blocked);
static uintptr combat(sint16 id);
static uint32 threatened(void);
static intptr trigger(sint16 id);
static uint32 teleport(sint16 id);
static const char *locked(void);
static const char *describe(sint16 id, sint16 mode);
static uint32 checkpoint(void);
static uint32 save(uint32 total, uint32 recovered);
static intptr capture(void);
static intptr restrain(sint32 hostage_id, sint32 taker_id);
static uint32 surrender(void);
static uint32 disarm(sint32 id);
static intptr struck(sint16 id, uint16 flags);
static intptr noticed(sint16 id);
static uint32 eligible(sint16 id);
static uint32 iMuseum2Init(uint32 mode);

uint32 TGTMUSEUM2ObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    uint32 owner_id;
    uint32 code;
    uint32 dispatch_idx;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    uint32 flags;
    sint16 actor_id;
    sint32 health;
    uint8 changed;
    FUNCTION_MARKER(0x801478C8, "FULL.MUSEUM2.OVL");
    owner_id = event->owner;
    code = event->kind;
    objects = level_object_table();
    dispatch_idx = code - 2;
    actor = level_object_from(objects, owner_id)->actor;
    if (dispatch_idx >= 41)
        return dispatch_idx << 2;
    switch (code)
    {
        case 2:
            LevelCreateGOBJ(actor->identity, 0);
            actor->runtime_flags[2] = (uint8)10;
            TargetInitGobj(actor, &museum2_target_control, 0);
            anim = actor->animation;
            actor->flags[0] = (uint8)(actor->flags[0] & 0x3D);
            actor->character_animation = NULL;
            actor->flags[1] = (uint8)(actor->flags[1] & 0x7F);
            anim->parts = NULL;
            anim = actor->animation;
            anim->flags[1] = 23;
            actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x20);
            ObjectMakeMinimumBox(actor, 32, 16, 32);
            return PathSetupEX(actor, 1);
        case 5:
            actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
            return CobjRemoveWindowGobj(actor);
        case 6:
            actor->flags[0] = (uint8)(actor->flags[0] | 0x40);
            CobjAddWindowGobj(actor, 1, 0, 0);
            if (!actor->movement)
                return 0;
            goto send_event;
        case 10:
            if (!actor->movement)
                return 0;
            flags = actor->flags[0] & 0x40;
            if (flags == 0)
                return flags;
            PathHandleEx(actor, 1, 1, -1, -1, &changed);
        send_event:
            actor_id = actor->identity;
            return SysPostMessage(10, 4, actor_id, actor_id, 0, 0, 0, 0);
        case 42:
            health = (sint16)actor->parameters->health;
            if (health > 0)
                return health;
            actor->flags[1] = (uint8)(actor->flags[1] | 0x80);
        case 13:
            health = (sint16)actor->parameters->health;
            if (health > 0)
                return health;
            flags = actor->flags[0] & 0x80;
            if (flags != 0)
                return flags;
            actor->flags[0] = (uint8)(actor->flags[0] | 0x80);
            flags = actor->runtime_flags[3] | 2;
            actor->runtime_flags[3] = (uint8)flags;
            return flags;
        default:
            return 0x80147AE0;
    }
}

static TEXTURE_ANIMATION *texture0(void)
{
    TEXTURE_ANIMATION *tex;
    FUNCTION_MARKER(0x801468E8, "FULL.MUSEUM2.OVL");
    tex = EGSDisplayInitTextureAnimation(&museum2_texture_destinations[0], museum2_texture_frames0, 9, 60, 0);
    tex->height = 32;
    return tex;
}

static TEXTURE_ANIMATION *texture5(void)
{
    TEXTURE_ANIMATION *tex;
    FUNCTION_MARKER(0x80146924, "FULL.MUSEUM2.OVL");
    tex = EGSDisplayInitTextureAnimation(&museum2_texture_destinations[5], museum2_texture_frames5, 9, 60, 5);
    tex->height = 32;
    return tex;
}

static TEXTURE_ANIMATION *texture1(void)
{
    TEXTURE_ANIMATION *tex;
    FUNCTION_MARKER(0x80146964, "FULL.MUSEUM2.OVL");
    tex = EGSDisplayInitTextureAnimation(&museum2_texture_destinations[1], museum2_texture_frames1, 9, 60, 1);
    tex->height = 32;
    return tex;
}

static TEXTURE_ANIMATION *texture3(void)
{
    TEXTURE_ANIMATION *tex;
    FUNCTION_MARKER(0x801469A4, "FULL.MUSEUM2.OVL");
    tex = EGSDisplayInitTextureAnimation(&museum2_texture_destinations[3], museum2_texture_frames3, 9, 60, 3);
    tex->height = 32;
    return tex;
}

static TEXTURE_ANIMATION *texture2(void)
{
    TEXTURE_ANIMATION *tex;
    FUNCTION_MARKER(0x801469E4, "FULL.MUSEUM2.OVL");
    tex = EGSDisplayInitTextureAnimation(&museum2_texture_destinations[2], museum2_texture_frames2, 9, 60, 2);
    tex->height = 32;
    return tex;
}

static uint32 radio(uint32 voice)
{
    FUNCTION_MARKER(0x80146A24, "FULL.MUSEUM2.OVL");
    if ((uint8)SysSoundIsXAPlaying() != 0)
        SysStopXA();
    return SysPlayXA(voice, 0, 1);
}

static void killed(sint16 victim, sint16 source_id)
{
    uint32 id = victim;
    FUNCTION_MARKER(0x80146A70, "FULL.MUSEUM2.OVL");
    {
        fail(id, level_mission.failure_pending);
        return;
    }
}

static uint32 fail(uint32 actor_id, uint32 pending)
{
    MISSION_OBJECTIVE_STATE *objectives;
    sint32 id = (sint16)actor_id;
    FUNCTION_MARKER(0x80146A78, "FULL.MUSEUM2.OVL");
    if (pending)
        return pending;
    if (id == npc_population.scripted[0])
    {
        radio(51);
        objectives = mission_objectives_active;
        if (objectives)
        {
            objectives->objectives_failed |= 2;
        }
        LevelMissionFailed(0, -1, 0);
    }
    if (level_mission.failure_pending)
        return actor_id << 16;
    if (id != npc_population.scripted[1])
        return id;
    radio(50);
    objectives = mission_objectives_active;
    if (objectives)
    {
        objectives->objectives_failed |= 2;
    }
    return LevelMissionFailed(1, -1, 0);
}

static intptr respond(void)
{
    FUNCTION_MARKER(0x80146B50, "FULL.MUSEUM2.OVL");
    return retaliate(museum2_level.hostage_response_started);
}

static const TIMER_CALLBACK response_timer = {.kind = TIMER_CALLBACK_INTPTR, .function.intptr_function = respond};

static intptr retaliate(uint32 pending)
{
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 flags;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 reply;
    sint32 taker_id;
    FUNCTION_MARKER(0x80146B58, "FULL.MUSEUM2.OVL");
    if (pending)
        return pending;
    objectives = mission_objectives_active;
    if (objectives)
    {
        flags = objectives->objectives_completed & 2;
        if (flags)
            return flags;
    }
    taker_id = npc_population.scripted[1];
    objects = level_object_table();
    actor = level_object_from(objects, taker_id)->actor;
    museum2_level.hostage_response_started = 1;
    NPCSetAwarenessLevel(actor, 2, 1, 0);
    NPCShootHostage(actor->identity);
    weapon_callbacks.hit = NULL;
    reply = (uint8)SysSoundIsXAPlaying();
    if (reply)
        reply = SysStopXA();
    return SysExeTickQueueTimer(&response_timer, 0, 0, reply);
}

static uint32 released(sint16 id)
{
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 reply;
    FUNCTION_MARKER(0x80146C30, "FULL.MUSEUM2.OVL");
    reply = npc_population.scripted[0];
    if (id == (sint32)reply)
    {
        objectives = mission_objectives_active;
        if (objectives != 0)
        {
            reply = objectives->conditions_active & 0xFFFFFFFE;
            objectives->conditions_active = reply;
        }
    }
    return reply;
}

static const NPC_IDENTITY_CALLBACK museum2_deactivate_callback = {NPC_IDENTITY_SHORT, {.short_identity = released}};

static uint32 music(void)
{
    FUNCTION_MARKER(0x80146C74, "FULL.MUSEUM2.OVL");
    return SysPlaySong(0, 12, 0, 0);
}

static const MOVIE_RESUME_CALLBACK continuation = {.kind = MOVIE_RESUME_UNSIGNED, .invoke.unsigned_function = music};

static uint32 progress(void)
{
    FUNCTION_MARKER(0x80146CC4, "FULL.MUSEUM2.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 blocked)
{
    FUNCTION_MARKER(0x80146CCC, "FULL.MUSEUM2.OVL");
    if (!blocked)
    {
        if (mission_objectives_active && mission_objectives_active->objectives_completed & 2)
        {
            SysPlayXA(52, 0, 1);
            return 1;
        }
    }
    objectives_report();
    return 0;
}

static uintptr combat(sint16 id)
{
    sint16 taker_id;
    FUNCTION_MARKER(0x80146D30, "FULL.MUSEUM2.OVL");
    taker_id = npc_population.scripted[1];
    if (id == taker_id)
        return respond();
    return (uint32)(sint32)taker_id;
}

static const NPC_IDENTITY_CALLBACK museum2_combat_callback = {NPC_IDENTITY_SHORT_POINTER_RESULT, {.pointer_short_identity = combat}};

static uint32 threatened(void)
{
    FUNCTION_MARKER(0x80146D64, "FULL.MUSEUM2.OVL");
    if (level_mission.failure_pending != 0 || mission_objectives_active != 0 && (mission_objectives_active->objectives_completed & 2) != 0)
        return 0;
    return 1;
}

static const uint32 museum2_xa_sequence_tracks[10] = {227, 283, 228, 282, 284, 230, 287, 286, 225, 285};

static const XA_SEQUENCE_CONFIG museum2_xa_sequence_config = {.gate = threatened, .tracks = museum2_xa_sequence_tracks, .count = 10};

XA_SEQUENCE museum2_xa_sequence = {.cfg = &museum2_xa_sequence_config};

static intptr trigger(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    uintptr movie_reply, sequence_reply;
    sint32 def_idx;
    FUNCTION_MARKER(0x80146DAC, "FULL.MUSEUM2.OVL");
    if (id != 666)
    {
        objects = level_object_table();
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 34)
        {
            movie_reply = ObjectDoMovieEx("MUSEUM2", 45, id, id);
            point_lighting_set_vertical_radius(392);
            return movie_reply;
        }
    }
    sequence_reply = xa_sequence_start(&museum2_xa_sequence);
    return SysExeTickQueueTimer(&response_timer, 380, 0, sequence_reply);
}

static uint32 teleport(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *linked;
    sint32 linked_id;
    FUNCTION_MARKER(0x80146E68, "FULL.MUSEUM2.OVL");
    ObjectTeleportPlayer(id, TerrainGetSectorIdByName("ULOBBY01"));
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    if (linked_id != -1)
    {
        linked = level_object_from(objects, linked_id)->actor;
        linked->parameters->health = 0xFFFF;
        linked->runtime_flags[3] = (uint8)(linked->runtime_flags[3] | 2);
    }
    return GameCameraRequestCutToBehind();
}

static const char *locked(void)
{
    FUNCTION_MARKER(0x80146F1C, "FULL.MUSEUM2.OVL");
    return "Lock Code Required";
}

static const INTERACTION_TEXT_CALLBACK locked_text = {INTERACTION_TEXT_VOID, {.no_args = locked}};

static const char *describe(sint16 id, sint16 mode)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    sint32 linked_id, def_idx, kind;
    FUNCTION_MARKER(0x80146F2C, "FULL.MUSEUM2.OVL");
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
    if (mode == 4 && kind == 59)
        return "Gate Control Panel";
    return NULL;
}

static const INTERACTION_TEXT_CALLBACK description_text = {INTERACTION_TEXT_IDENTITY_EVENT, {.identity_event = describe}};

static uint32 checkpoint(void)
{
    FUNCTION_MARKER(0x80146FE8, "FULL.MUSEUM2.OVL");
    return save(level_pickup_progress.total, level_pickup_progress.recovered);
}

static uint32 save(uint32 total, uint32 recovered)
{
    uint32 pending, len;
    GAME_OBJECT *actor;
    sint32 damage_context;
    FUNCTION_MARKER(0x80146FF8, "FULL.MUSEUM2.OVL");
    if (total == recovered)
        return LevelObjectiveComplete(0);
    pending = level_mission.failure_pending;
    if (pending)
        return pending;
    actor = player_actor;
    damage_context = (sint16)actor->parameters->damage_context;
    if (damage_context <= 0)
        return damage_context;
    if (actor->character_animation->mode.kind == 6)
        return 6;
    len = (uint32)strlen(mission_checkpoint_text);
    LevelMissionCtrMsg(mission_checkpoint_text, 2 * len + 24);
    return SaveCreateContinue();
}

static intptr capture(void)
{
    FUNCTION_MARKER(0x801470A0, "FULL.MUSEUM2.OVL");
    return restrain(npc_population.scripted[0], npc_population.scripted[1]);
}

static intptr restrain(sint32 hostage_id, sint32 taker_id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *hostage;
    NPC_STATE *npc;
    const NPC_IDENTITY_CALLBACK *prev;
    intptr timer_reply;
    FUNCTION_MARKER(0x801470B0, "FULL.MUSEUM2.OVL");
    objects = level_object_table();
    hostage = level_object_from(objects, hostage_id)->actor;
    NPCInitHostageTaker(taker_id);
    npc = hostage->state;
    npc->policy = 9;
    hostage->runtime_flags[3] &= 0xFE;
    prev = npc_on_deactivated(&museum2_deactivate_callback);
    timer_reply = (intptr)SysExeTickQueueTimer(&response_timer, 0, 0, (uintptr)prev);
    weapon_callbacks.hit = NULL;
    return timer_reply;
}

static uint32 surrender(void)
{
    FUNCTION_MARKER(0x8014713C, "FULL.MUSEUM2.OVL");
    return disarm(npc_population.scripted[1]);
}

static uint32 disarm(sint32 id)
{
    sint32 taker_id, target_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    FUNCTION_MARKER(0x80147144, "FULL.MUSEUM2.OVL");
    NPCDropGun(id);
    if ((uint8)SysSoundIsXAPlaying())
        SysStopXA();
    SysPlayXA(53, 0, 1);
    taker_id = npc_population.scripted[1];
    objects = level_object_table();
    actor = level_object_from(objects, taker_id)->actor;
    npc = actor->state;
    npc->flags |= 0x80000;
    CASRequestAction(taker_id, 97);
    LevelObjectiveComplete(1);
    actor = player_actor;
    target_id = actor->target->target_identity;
    if (target_id < 0)
        return target_id;
    return TargetAcquire(actor, 0);
}

static intptr struck(sint16 id, uint16 flags)
{
    uint32 taker_id, completed;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *hostage;
    MISSION_OBJECTIVE_STATE *objectives;
    sint16 hostage_id;
    sint32 health;
    FUNCTION_MARKER(0x80147210, "FULL.MUSEUM2.OVL");
    taker_id = npc_population.scripted[1];
    if (id != (sint32)taker_id)
        return taker_id;
    if ((flags & 0x8100) != 0 || player_weapon_kind == 14)
    {
        hostage_id = npc_population.scripted[0];
        objects = level_object_table();
        hostage = level_object_from(objects, hostage_id)->actor;
        health = (sint16)hostage->parameters->health;
        if (health <= 0)
            return health;
        objectives = mission_objectives_active;
        if (objectives != 0)
        {
            completed = objectives->objectives_completed & 2;
            if (completed != 0)
                return completed;
        }
        surrender();
        return capture();
    }
    if ((flags & 1) != 0)
    {
        hostage_id = npc_population.scripted[0];
        objects = level_object_table();
        hostage = level_object_from(objects, hostage_id)->actor;
        health = (sint16)hostage->parameters->health;
        if (health <= 0)
            return health;
        return capture();
    }
    return respond();
}

static intptr noticed(sint16 id)
{
    uint32 taker_id, completed;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *hostage;
    MISSION_OBJECTIVE_STATE *objectives;
    sint16 hostage_id;
    sint32 health;
    FUNCTION_MARKER(0x80147354, "FULL.MUSEUM2.OVL");
    taker_id = npc_population.scripted[1];
    if (id != (sint32)taker_id)
        return taker_id;
    hostage_id = npc_population.scripted[0];
    objects = level_object_table();
    hostage = level_object_from(objects, hostage_id)->actor;
    health = (sint16)hostage->parameters->health;
    if (health <= 0)
        return health;
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        completed = objectives->objectives_completed & 2;
        if (completed != 0)
            return completed;
    }
    surrender();
    return capture();
}

static uint32 eligible(sint16 id)
{
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x80147404, "FULL.MUSEUM2.OVL");
    if (id != npc_population.scripted[1])
        return 1;
    objectives = mission_objectives_active;
    if (objectives == 0)
        return 1;
    return (objectives->objectives_completed & 2) == 0;
}

static const TIMER_CALLBACK museum2_texture_timers[5] = {
    {.kind = TIMER_CALLBACK_TEXTURE, .function.texture = texture0},
    {.kind = TIMER_CALLBACK_TEXTURE, .function.texture = texture5},
    {.kind = TIMER_CALLBACK_TEXTURE, .function.texture = texture1},
    {.kind = TIMER_CALLBACK_TEXTURE, .function.texture = texture3},
    {.kind = TIMER_CALLBACK_TEXTURE, .function.texture = texture2},
};

static uint32 iMuseum2Init(uint32 mode)
{
    const char *label;
    TEXTURE_ANIMATION *tex;
    MISSION_OBJECTIVE_STATE *objectives;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE defs;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *hostage;
    GAME_OBJECT *taker;
    NPC_STATE *npc;
    sint32 condition_count, object_count, condition_idx, id, kind, def_idx;
    sint16 hostage_id, taker_id;
    FUNCTION_MARKER(0x80147450, "FULL.MUSEUM2.OVL");
    tex = EGSDisplayInitTextureAnimation(&museum2_texture_destinations[4], museum2_texture_frames4, 9, 60, 4);
    tex->height = 32;
    EGSDisplayQueueInterrupt(&museum2_texture_timers[0], 10, 0);
    EGSDisplayQueueInterrupt(&museum2_texture_timers[1], 20, 0);
    EGSDisplayQueueInterrupt(&museum2_texture_timers[2], 30, 0);
    EGSDisplayQueueInterrupt(&museum2_texture_timers[3], 40, 0);
    EGSDisplayQueueInterrupt(&museum2_texture_timers[4], 50, 0);
    museum2_level.hostage_response_started = 0;
    museum2_objective_states[0].objectives.names[0] = objective_cardkey_text;
    mission_objectives_restore(&museum2_objective_states[0], 0);
    objectives = mission_objectives_active;
    if (objectives->objectives_active == 0)
    {
        LevelObjectiveAdd(1, -1, LevelObjectiveAdd(0, -1, 3));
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
    LevelSetEOLCallback(progress);
    level_object_notification_set(&museum2_object_notification);
    ObjectSetMovieDoneCallback(&museum2_movie_callback);
    SetLockedStringCallback(&locked_text);
    interaction_on_use(&description_text);
    PickupSetKeyCallback(&museum2_key_callback);
    objectives = mission_objectives_active;
    target_filter = eligible;
    if (objectives == 0 || (objectives->objectives_completed & 2) == 0)
    {
        NPCCombatModeCallback(&museum2_combat_callback);
        weapon_callbacks.hit = struck;
        weapon_on_taser(noticed);
    }
    object_count = level_metadata.object_count;
    if (object_count > 0)
    {
        defs = level_definition_table();
        objects = level_object_table();
        for (id = 0; id < object_count; ++id)
        {
            if (id == 666)
                kind = 666;
            else
            {
                def_idx = level_object_from(objects, id)->definition_index;
                kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
            }
            if (kind == 76 && npc_population.scripted[0] == -1)
                npc_population.scripted[0] = (sint16)(uint16)id;
        }
    }
    hostage_id = npc_population.scripted[0];
    if (hostage_id == -1)
        goto finished;
    objects = level_object_table();
    desc = level_object_from(objects, hostage_id);
    label = interface_character_names[INTERFACE_CHARACTER_PHAGAN];
    hostage = desc->actor;
    interface_radar.primary_label = label;
    hostage->runtime_flags[3] = (uint8)(hostage->runtime_flags[3] | 1);
    taker = ObjectMatchToRefID(hostage->identity, 1);
    taker_id = taker->identity;
    if (taker_id == hostage->identity)
        goto finished;
    label = interface_character_names[INTERFACE_CHARACTER_ARAMOV];
    npc_population.scripted[1] = taker_id;
    interface_radar.secondary_label = label;
    taker->runtime_flags[3] = (uint8)(taker->runtime_flags[3] | 1);
    if (mission_objectives_active == 0 || (mission_objectives_active->objectives_completed & 2) == 0)
    {
        NPCInitHostageTaker(npc_population.scripted[1]);
        goto finished;
    }
    if ((sint16)taker->parameters->health <= 0)
        goto finished;
    CASRequestAction(npc_population.scripted[1], 97);
    npc = taker->state;
    npc->flags |= 0x80000;
    WeaponDrop(taker, 0);
    taker_id = taker->identity;
    objects = level_object_table();
    level_object_set_flags(level_object_from(objects, taker_id), 0, 0xFF);
finished:
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER museum2_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = iMuseum2Init};

const LEVEL_OBJECT_NOTIFICATION museum2_object_notification = {
    LEVEL_NOTIFICATION_INDEX_INTPTR,
    {.index_intptr = trigger},
};

static const OBJECT_RESULT_CALLBACK museum2_movie_callback = {OBJECT_RESULT_INDEX, {.index = teleport}};

static const OBJECT_RESULT_CALLBACK museum2_key_callback = {OBJECT_RESULT_NO_ARGUMENT, {.no_argument = checkpoint}};
