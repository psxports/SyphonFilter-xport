#ifndef OBJECT_H
#define OBJECT_H

typedef struct GAME_OBJECT GAME_OBJECT;

typedef struct ANIMATION ANIMATION;
typedef struct FRAME FRAME;
#include "xport.h"

typedef struct OBJECT_PARAMETERS
{
    uint16 impact_class;
    uint16 damage_source;
    uint16 capacity;
    uint16 health;
    uint16 damage_context;
    uint16 damage;
    uint16 effect;
} OBJECT_PARAMETERS;

typedef struct ACTOR_MOVEMENT ACTOR_MOVEMENT;
typedef struct CHARACTER_ANIMATION CHARACTER_ANIMATION;
typedef struct TARGET_CONTROL TARGET_CONTROL;
typedef struct NPC_STATE NPC_STATE;

struct GAME_OBJECT
{
    uint8 flags[2];
    sint16 identity;
    uint32 mode;
    ANIMATION *animation;
    ACTOR_MOVEMENT *movement;
    CHARACTER_ANIMATION *character_animation;
    TARGET_CONTROL *target;
    OBJECT_PARAMETERS *parameters;
    NPC_STATE *state;
    uint8 runtime_flags[4];
};

extern GAME_OBJECT *player_actor;

typedef struct
{
    GAME_OBJECT *actors[2];
    FRAME *frames[2];
    sint16 npc_thrower_identity;
} GRENADE_OBJECTS;

extern GRENADE_OBJECTS grenade_objects;

#include "common.h"

typedef struct OBJECT_SNAPSHOT
{
    uint32 flags, mode, height, npc_flags;
    VEC3S pos;
    uint16 persistent;
    sint16 path_point;
    uint8 actor_flags, secondary_flags, path_index, awareness, path_node;
} OBJECT_SNAPSHOT;

enum
{
    CHECKPOINT_OBJECT_COUNT = 640,
    CHECKPOINT_GENERATOR_COUNT = 100
};

#include "texture.h"

uint32 radio_group_uses_track(uint32 track, uint32 group);

enum
{
    OBJECT_SOUND_GENERAL,
    OBJECT_SOUND_LASER,
    OBJECT_SOUND_ROTATING,
    OBJECT_SOUND_QUEUE_COUNT,
    OBJECT_SOUND_QUEUE_CAPACITY = 12,
    OBJECT_SOUND_FOLLOW_COUNT = 10,
    FOOTSTEP_MATERIAL_COUNT = 26
};

typedef struct
{
    sint32 channel, sound;
    GAME_OBJECT *actor;
} OBJECT_SOUND_FOLLOW;

typedef struct
{
    uint32 count;
    OBJECT_SOUND_FOLLOW sounds[OBJECT_SOUND_FOLLOW_COUNT];
} OBJECT_SOUND_TRACKING;

typedef struct
{
    uint32 bias, start_tick, interval, channel, sound;
    uint8 shooting, stop_next;
} SOUND_EXCITEMENT_STATE;

extern OBJECT_SOUND_TRACKING object_sound_tracking;
extern SOUND_EXCITEMENT_STATE sound_excitement;
extern uint32 footstep_effect_mode;

sint32 EGSDisplayRegisterFootprint(const MATRIX *matrix, const TEXTURE_RESOURCE *tex, const VEC3 *axis);

uint32 PlayerLandCASAnimCB(sint16 actor_id);
void SoundSetupFootsteps(void);

uintptr object_shock_sound_start(GAME_OBJECT *actor);

typedef struct OBJECT_SOUND_QUEUE
{
    uint32 count;
    uint32 actor_ids[OBJECT_SOUND_QUEUE_CAPACITY];
    uint32 channel;
    uint32 sound;
} OBJECT_SOUND_QUEUE;

extern OBJECT_SOUND_QUEUE object_sound_queues[OBJECT_SOUND_QUEUE_COUNT];
extern uint8 object_loop_sound_suppressed;

sint32 iSndCalcVolPan(sint32 channel, uint32 sound, GAME_OBJECT *actor, const VEC3 *pos, sint16 *out_volume, sint16 *out_pan);
sint32 SysPlayXA(uint32 track, GAME_OBJECT *actor, sint32 allow_wait);
sint32 SysPlaySong(sint32 channel, uint32 sound, GAME_OBJECT *actor, const VEC3 *pos);
void SysSetSongVolPan(sint32 channel, uint32 sound, GAME_OBJECT *actor, sint32 volume_override, sint16 pan_override);
intptr SysPlayWpnSnd(sint32 channel, sint32 sound, GAME_OBJECT *actor, sint32 variant);

sint32 pickup_play_delayed_sound(void);
uintptr pickup_play_sound_and_schedule(uint32 event);
sint32 sound_tick(GAME_OBJECT *actor);
sint32 door_audio_start(GAME_OBJECT *actor);
sint32 door_audio_stop(GAME_OBJECT *actor);
sint32 WeaponPlayReloadSndCASAnimCB(sint16 actor_id, sint32 unused, sint32 suppressed);

sint32 object_sound_queue_reset(OBJECT_SOUND_QUEUE *queue);
uintptr object_sound_queue_add(OBJECT_SOUND_QUEUE *queue, uint32 channel, uint32 sound, GAME_OBJECT *actor);
sint32 object_sound_queue_remove(OBJECT_SOUND_QUEUE *queue, sint32 channel, sint32 unused, GAME_OBJECT *actor);
sint32 object_sound_start(sint32 channel, uint32 sound, GAME_OBJECT *actor);
sint32 object_sound_stop(sint32 channel, GAME_OBJECT *actor);
uintptr object_sound_queue_loop(GAME_OBJECT *actor);
sint32 LevelGameOver(GAME_OBJECT *actor);

sint32 PlayerRightFootCASAnimCB(sint16 actor_id);

uint32 ObjectDoQuip(sint32 actor_id);

sint32 voice_reset(void);

sint32 voice_cancel(sint32 group);

uint32 SysSoundPlayPeriodicSong(uint32 channel, uint32 sound);

sint32 sound_pause(uint8 paused);

sint32 PlayerLeftFootCASAnimCB(sint16 actor_id);

sint32 SysSoundPlayQueuedXA(sint32 event, sint32 actor_id);
sint32 SysStopSong(sint32 channel, sint32 sound_idx);
sint32 SysStopXA(void);
sint32 SysSoundSetShootingExciteLevel(void);
sint32 SysStopAllSongs(void);
uint32 SysSoundQueueXA(sint32 mapping_mode, sint32 group_or_track);
void sound_set_offset(uint32 bias);
uint32 SysSoundIsXAQueued(void);

#include "particle.h"

typedef uint32 (*SWITCH_DECISION_CALLBACK)(sint16 id);
SWITCH_DECISION_CALLBACK switch_on_decision(SWITCH_DECISION_CALLBACK callback);

typedef uint32 (*OBJECT_USE_CALLBACK)(sint16 id);

extern uint8 object_fire_contact_enabled;
OBJECT_USE_CALLBACK UseSetLevSpecObjCallback(OBJECT_USE_CALLBACK callback);
void object_use_notification_send(sint16 id);

typedef struct LOCAL_EVENT
{
    uint16 kind, mode;
    sint32 subject, owner;
    sint32 payload[4];
} LOCAL_EVENT;

intptr ELEVATORObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void DOORObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
intptr CHOPPERObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void CAMERAObjDispatch(const LOCAL_EVENT *event);

uint32 AUTOPICKUPObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
uint32 COMPUTERObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
uint32 BOMBObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
uint32 ROTATINGObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);

void LASERObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void PLAYERObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
sint32 NPCGenDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
intptr PICKUPObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
uint32 ObjectDetonateBomb(GAME_OBJECT *actor);
uintptr ObjectElectronicDestruction(GAME_OBJECT *actor);

void LIGHTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void SPECIALObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void FIREObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
uint32 GENObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void GLASSObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);

void TGTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void INTERACTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);

extern uint32 character_effect_scrim_count;
void EFFECTSObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void EFFECTS2ObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
intptr SWITCHObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);

uint32 ObjectBigExplosionFX(sint16 id, VEC3 *pos, sint32 scale, sint32 priority, uint32 duration);

uint32 ObjectTeleportPlayer(sint16 id, sint32 sector);

sint32 ObjectInitData(void);

uint32 ObjectRefMultiSYSPOSTMSG0(sint16 id, sint32 event, sint32 mode);

uint32 IsWideDoor(GAME_OBJECT *actor);

#include "timer.h"

GAME_OBJECT *iObjectFindNearbyLight(GAME_OBJECT *actor, sint32 kind);
void ObjectSetLightState(GAME_OBJECT *actor, sint32 mode);
uint32 object_light_apply(GAME_OBJECT *actor);
uint32 object_light_set_link(GAME_OBJECT *actor, GAME_OBJECT *src, uint8 enabled);
uint32 UseBeaconUpdate(GAME_OBJECT *actor);
extern const TIMER_CALLBACK object_light_link_timer;

void ObjectSetSectorLighting(sint32 sector_id);

#endif
