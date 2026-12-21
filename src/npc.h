#ifndef NPC_H
#define NPC_H

typedef struct NPC_PATH_POINT NPC_PATH_POINT;

#include "common.h"
#include "xport.h"
#include "object.h"

typedef struct
{
    uint16 aimer;
    uint16 point_action_actor;
    uint16 nearest_hostile;
    uint16 nearest_friendly;
    uint16 proximity_voice_actor;
    uint8 friendly_count, hostile_count;
} NPC_SELECTION_STATE;

extern NPC_SELECTION_STATE npc_selection;
extern uint16 npc_saved_weapon_kind;

void NPCActionDoneCAS(sint16 id, sint32 event);

typedef struct
{
    uint32 all_on_radar;
    uint32 invisible;
} NPC_DEBUG_OPTIONS;

extern NPC_DEBUG_OPTIONS npc_debug_options;

typedef enum
{
    NPC_IDENTITY_SHORT,
    NPC_IDENTITY_WORD,
    NPC_IDENTITY_POINTER_RESULT,
    NPC_IDENTITY_SHORT_POINTER_RESULT,
    NPC_IDENTITY_SHORT_VOID
} NPC_IDENTITY_CALLBACK_KIND;

typedef struct
{
    NPC_IDENTITY_CALLBACK_KIND kind;

    union
    {
        uint32 (*short_identity)(sint16 id);
        uint32 (*word_identity)(uint32 id);
        uintptr (*pointer_identity)(uint32 id);
        uintptr (*pointer_short_identity)(sint16 id);
        void (*void_short_identity)(sint16 id);
    } invoke;
} NPC_IDENTITY_CALLBACK;

extern const NPC_IDENTITY_CALLBACK npc_washington_deactivate_callback;

typedef struct
{
    sint16 action;
    uint16 duration, random_mask, move_mode;
    sint16 hold_fire;
} NPC_POINT_ACTION;

typedef struct
{
    const NPC_POINT_ACTION *actions;
    uint32 count;
} NPC_POINT_PROGRAM;

enum
{
    NPC_POINT_PROGRAM_COUNT = 8
};

extern const NPC_POINT_PROGRAM npc_point_programs[NPC_POINT_PROGRAM_COUNT];

typedef struct
{
    VEC4 player;
    VEC4 actor;
} NPC_POSITION_CACHE;

extern NPC_POSITION_CACHE npc_position_cache;

typedef struct
{
    uint32 count_clock, recent_clock, deactivation_clock;
    uint32 activation_distance, view_distance;
    uint32 linked_death_count;
    uint16 recent_id, spawn_base, spawn_slot;
    uint16 deferred_id, fallback_id;
    uint16 damage_source, los_schedule_phase;
    uint16 path_threat_threshold;
    /* level-script npc reference channels */
    sint16 scripted[2];
    uint8 active_count;
    uint8 player_target_count;
    uint8 cop_killed;
    uint8 level_alert;
    uint8 script_alerted;
    uint8 generation_cooldown;
    uint8 generation_order;
    uint8 bomb_damage_notified;
    uint8 grenade_target_ticks, activation_suppressed;
} NPC_POPULATION_STATE;

extern NPC_POPULATION_STATE npc_population;

enum
{
    NPC_VOICE_CATEGORY_COUNT = 12,
    NPC_VOICE_EVENT_COUNT = 6
};

extern uint16 npc_voice_played[NPC_VOICE_CATEGORY_COUNT][NPC_VOICE_EVENT_COUNT];

struct NPC_STATE
{
    VEC4 action_dir;
    VEC4 sighting;
    uint32 flags, shot_tick;
    const NPC_POINT_PROGRAM *program;
    uint16 player_distance;
    uint16 action_ticks;
    uint16 memory_ticks, sound_radius, rounds;
    uint32 queued_action;
    /* shared by burst firing and the park2 aim countdown */
    uint8 attack_hold;
    uint8 step;
    uint8 node, prev_node;
    uint8 path_wait, move_mode, policy, awareness;
    uint8 node_request, idle_ticks, attack_mode, fire_ticks;
    uint8 movement_slot, hit_ticks, sighting_age, voice_ticks;
    uint8 role, kneel_ticks, reaction_ticks, reload_ticks;
    sint16 target_request;
    uint8 target_pending;
};

sint32 npcSetLevelAlert(void);
sint32 NPCCheckGenerators(void);
sint32 NPCInit(void);

sint32 NPCKill(sint32 id, sint32 source_id, VEC3 *vel);

void NPCSoundGobj(sint32 mode, sint32 id, const VEC3 *pos, sint32 radius);

struct LOCAL_EVENT;
struct OBJECT_SNAPSHOT;
sint32 NPCObjDispatch(const struct LOCAL_EVENT *message, struct OBJECT_SNAPSHOT *snapshot);

uint32 NPCCopKilledWashington(sint16 id, sint16 killer, sint32 link_id, uint32 condition, uint32 objective);
uint32 ObjectBombDamagedCallback(sint16 id);

uint32 npc_handle_radio_event(sint16 id, sint32 event);

uint32 NPCHazmatDone(GAME_OBJECT *actor);

uint32 npc_voice(sint32 id);

intptr NPCDropGun(sint32 id);

void NPCAim(void);

uint32 NPCInitTerrainGenerator(uint32 idx);

void NPCInitHotBoxGenerator(void);

sint32 NPCPickAimer(sint32 id, sint32 angle);
sint32 NPCSetAwarenessLevel(GAME_OBJECT *actor, sint32 awareness, sint32 ignored, sint32 notify);
sint32 NPCDamagedByPC(sint32 id);
sint32 npcRequestKneelRelease(GAME_OBJECT *actor);
sint32 NPCRegPCSound(uint32 id);
const NPC_IDENTITY_CALLBACK *NPCInitData(void);
uint32 NPCDebugGetNoDamageFlag(void);
sint32 NPCActivate(sint32 id);
void NPCInitHostageTaker(sint32 id);
sint32 NPCActivationOK(sint32 id);
sint32 NPCDoAction(GAME_OBJECT *actor);
uint32 NPCDeactivate(sint32 id);
sint32 NPCSetLOSFirstSeen(GAME_OBJECT *actor, sint32 seen);
const NPC_IDENTITY_CALLBACK *npc_on_deactivated(const NPC_IDENTITY_CALLBACK *callback);
sint32 NPCLosCheck(void);
sint32 NPCGobjInit(GAME_OBJECT *actor);
sint32 NPCDoDamage(GAME_OBJECT *actor);
const NPC_IDENTITY_CALLBACK *NPCCombatModeCallback(const NPC_IDENTITY_CALLBACK *callback);
sint32 npcHostageSetActivation(GAME_OBJECT *actor, sint32 active);
sint32 NPCRequestAction86(GAME_OBJECT *actor);
intptr NPCPutFireOnNPCShow(sint32 id);
uint32 NPCPutFireOnNPCMove(sint32 id);
sint32 NPCGenerate(sint32 idx);
sint32 NPCDisableGenerator(sint32 idx);
sint32 NPCEnableGenerator(sint32 idx);
sint32 NPCTryToDeactivate(sint32 force, sint32 fallback);
sint32 NPCPickNPCTarget(sint32 id);
uint32 NPCRemoveDead(void);
uint32 NPCDeactivateGenerated(GAME_OBJECT *actor);
sint32 NPCStand(GAME_OBJECT *actor);
sint32 npc_release_kneel(GAME_OBJECT *actor);
intptr NPCShoot(GAME_OBJECT *actor);
uint32 NPCFaceDirection(GAME_OBJECT *actor, const VEC4 *dir);
sint32 NPCPickHostageTarget(sint32 id, sint32 activate);
void NPCDamaged(sint32 id, sint32 target_id);
sint32 npcGrenadeLanded(sint32 slot);
sint32 NPCSetChaseStopFlag(sint32 id, sint32 enabled);
uint32 NPCSwitch(GAME_OBJECT *actor);
uintptr NPCOpenDoor(GAME_OBJECT *actor);
uint32 NPCOpenDoorMessage(GAME_OBJECT *actor);
uint32 NPCHazmatStart(sint32 id);
uint32 NPCHazmatStop(sint32 id);
uint32 NPCShootHostage(sint32 id);
void NPCSetShooting(uint32 enabled);
uint32 NPCPutAllOnRadar(uint32 enabled);
uint32 NPCRestore(sint32 id, uint8 awareness, uint32 saved, uint8 node);

#include "level.h"

extern VEC3 npc_grenade_target;
extern uint16 npc_point_move_mode;

void doPointAction(GAME_OBJECT *actor, sint32 action);

NPC_PATH_POINT *npc_path_node(uint8 *graph, uint32 idx);

sint32 NPCPointIQ(GAME_OBJECT *actor, uint8 *graph);
sint32 NPCPickNextPoint(GAME_OBJECT *actor, uint8 *graph, sint32 node);
sint32 NPCRethinkNextPoint(GAME_OBJECT *actor, uint8 *graph);

sint32 NPCGetGrenadeLink(GAME_OBJECT *actor);
void initPointAction(uint8 *graph, GAME_OBJECT *actor, sint32 default_action);

sint32 NPCPathDeltaToAction(GAME_OBJECT *actor, const VEC3 *point, VEC3 *action);

#endif
