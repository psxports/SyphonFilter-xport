#ifndef ACTOR_H
#define ACTOR_H

#include "object.h"
#include "hd.h"

intptr actor_delay_health_restore(GAME_OBJECT *actor, sint32 ticks);

#include "common.h"

enum
{
    ACTOR_AIM_REQUEST_COUNT = 7
};

typedef enum
{
    AIM_TARGET_POINT,
    AIM_TARGET_ACTOR
} AIM_TARGET_KIND;

typedef struct
{
    AIM_TARGET_KIND kind;

    union
    {
        GAME_OBJECT *actor;
        VEC4 point;
    } value;
} AIM_TARGET;

typedef struct
{
    uint8 calculate, active;
    GAME_OBJECT *actor;
    uint8 solver;
    uint32 aim_ticks;
    uint8 adaptive_pitch;
    uint32 target_mode;
    AIM_TARGET target;
    uint32 pose_mode;
    uint8 pose_enabled;
    VEC4 orientation;
    uint8 recoil;
    uint32 recoil_ticks;
    uint8 hit;
    uint32 hit_ticks;
    VEC4 hit_direction;
} ACTOR_AIM_REQUEST;

extern ACTOR_AIM_REQUEST actor_aim_requests[ACTOR_AIM_REQUEST_COUNT];

sint32 AnimateProcess(uint8 calculate);

sint32 TargetAimCAS(sint16 id);

sint32 AnimateGobjRequestAim(GAME_OBJECT *actor, const VEC4 *pos, uint8 adaptive_pitch, uint8 solver);
sint32 AnimateGobjRequestShotRecoil(GAME_OBJECT *actor, uint8 solver);
sint32 AnimateGobj(GAME_OBJECT *actor, uint8 active, uint8 solver);
sint32 AnimateGobjRequestHit(GAME_OBJECT *actor, const VEC4 *dir, uint8 solver);
sint32 AnimateInit(void);

void actor_edges_collect(GAME_OBJECT *actor);

sint32 FriendlyGobjGetFoundEdge(GAME_OBJECT *actor, uint32 bit, uint8 publish);

#include "motion.h"
#include "collision.h"

typedef struct CHARACTER_MOVEMENT CHARACTER_MOVEMENT;

enum
{
    CHARACTER_AIM_STAMP_COUNT = 3,
    CHARACTER_AIM_POSE_COUNT = 2,
    CHARACTER_AIM_FILTER_COUNT = 4
};

struct CHARACTER_MOVEMENT
{
    uint32 turn_rate[2];
    VEC4 relative_move;
    VEC4 dir;
    VEC4 facing;
    uint32 mode;
    uint32 prev_mode;
    uint8 route_dirty;
    VEC4 route_start;
    VEC4 route_end;
    uint32 route_len;
    VEC4 route_tangent;
    VEC4 edge_origin;
    VEC4 edge_dir;
    VEC4 edge_normal;
    uint32 launch_response[2];
    uint32 aim_stamp[CHARACTER_AIM_STAMP_COUNT];
    VEC4 aim_pose[CHARACTER_AIM_POSE_COUNT];
    VEC4 aim_filter[CHARACTER_AIM_FILTER_COUNT];
    uint32 ground_height;
    uint8 shadow_valid;
    MATRIX shadow_matrix;
    HD_EFFECT_HISTORY shadow_render;
};

struct ACTOR_MOVEMENT
{
    MOTION_STATE translation;
    MOTION_STATE rotation;
    uint8 reset_requested;
    uint8 physics_enabled;
    uint32 physics_scale;
    uint8 contact_updated;
    uint8 collision_mode;
    VEC4 bounds[2];
    uint32 floor_height;
    VEC4 collision_response;
    VEC4 contact_position;
    VEC4 contact_normal;
    uint8 sleep_limit;
    uint8 sleep_count;
    uint32 path_point;
    uint32 path_ticks;
    uint32 path_reverse;
    uint32 path_speed;
    VEC4 move_request;
    uint32 flags;
    CHARACTER_MOVEMENT *character;
    uint8 physics_attached;
    COLLISION_STATE *collision;
    GAME_OBJECT *next;
};

enum
{
    NPC_MOVEMENT_SLOT_COUNT = 6
};

typedef struct
{
    sint32 identity;
    uint8 in_interaction_range;
    ACTOR_MOVEMENT movement;
    CHARACTER_MOVEMENT character;
} NPC_MOVEMENT_SLOT;

typedef struct
{
    uint16 next;
    uint16 start;
    uint16 shooting;
} NPC_SLOT_CURSOR;

extern NPC_MOVEMENT_SLOT npc_movement_slots[NPC_MOVEMENT_SLOT_COUNT];
extern NPC_SLOT_CURSOR npc_slot_cursor;

typedef struct
{
    uint32 mode;
    MATRIX *matrix;
    const VEC3 *pos;

    union
    {
        MATRIX *matrix;
        const VEC3 *angles;
        const VEC3 *dir;
    } rot;

    uint32 twist;
} MOVEMENT_RESET;

sint32 MovementGobjGetPosition(GAME_OBJECT *actor, VEC4 *pos);
sint32 MovementGobjInit(GAME_OBJECT *actor, MATRIX *matrix, const VEC3 *pos, const VEC3 *angles, uint8 link);
void MovementGobjReset(GAME_OBJECT *actor, const MOVEMENT_RESET *request);

extern const VEC4 movement_zero;
extern GAME_OBJECT *movement_head;

void movement_requests_reset(void);
uint32 GameSysRequestMove(GAME_OBJECT *actor);

sint32 GameSysProcessMoveRequests(void);
sint32 GameSysClearMoveRequests(void);

void SYSMovementInit(void);
uint32 MovementAddGobj(GAME_OBJECT *actor);
sint32 MovementRemoveGobj(GAME_OBJECT *actor);
sint32 GameSysInitMoveInfo(ACTOR_MOVEMENT **output);
sint32 PhysicsGobjBasicInit(GAME_OBJECT *actor, sint32 scale, uint8 enabled);

sint32 PhysicsGobjRegisterForce(GAME_OBJECT *actor, const VEC3 *force);
sint32 collision_pair_motion(GAME_OBJECT *actor, GAME_OBJECT *other, VEC4 *relative, VEC4 *force);
sint32 collision_actor_axis_offsets(GAME_OBJECT *actor, const COLLISION_DETECTOR *detector, VEC4 *relative, VEC4 *force);

uint32 PlayerJumpCASAnimCB(sint16 id, uint32 kind);

uint32 MovementGobjLookAtPoint(GAME_OBJECT *actor, const VEC3 *target, uint32 twist);

sint32 MovementGobjCrouchCAS(sint16 id, sint32 event);
sint32 MovementGobjMoveCAS(sint16 id);

sint32 MovementUpdateBeforeDisplay(void);
void SYSGameInit(void);

void movement_jump(sint16 id);

sint32 MovementUpdateAfterDisplay(void);

sint32 MovementGobjRegisterCharacterMovement(GAME_OBJECT *actor, const VEC4 *dir, sint32 mode);
sint32 MovementGobjInitCAS(GAME_OBJECT *actor, sint32 turn_rate0, sint32 turn_rate1);
sint32 MovementGobjUpdateVelocity(GAME_OBJECT *actor, sint8 translate, uint8 rotate);
sint32 MovementGobjUpdateMovement(GAME_OBJECT *actor, sint8 translate, uint8 rotate);
sint32 MovementGobjUpdatePosition(GAME_OBJECT *actor, sint8 translate, sint8 rotate);
uint32 NPCAddGobjToRadar(sint32 id);
void MovementGobjTeleport(GAME_OBJECT *actor, const VEC3 *pos, const VEC3 *dir, uint32 twist);
uint32 movement_teleport_toward(GAME_OBJECT *actor, const VEC3 *pos, const VEC3 *target, uint32 twist);

uint32 ShadowInit(void);
sint32 ShadowProcess(void);
sint32 ShadowCalculateProjectionMatrix(const VEC4 *normal, MATRIX *matrix);
LIST_NODE *shadow_request(GAME_OBJECT *actor);
const HD_EFFECT_HISTORY *actor_shadow_render(const void *visual);

#endif
