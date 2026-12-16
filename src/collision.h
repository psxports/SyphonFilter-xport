#ifndef COLLISION_H
#define COLLISION_H

#include "animation.h"

enum
{
    COLLISION_BOX_COUNT = 10
};

void FriendlyInit(void);

uint32 iCobjHandleCollisionBox_RegisterBox(GAME_OBJECT *actor, GAME_OBJECT *receiver, sint32 slot, uint8 notify);

sint32 FriendlyGobjCollectGameObjectBoxFaces(GAME_OBJECT *actor);

sint32 InitBxv(ANIMATION_MASTER *master);

sint32 InitBxv2(ANIMATION_BOX *box, const ANIMATION_BONE_BOUNDS *bounds, sint32 padding, sint8 extend_y);

#include "object.h"

enum
{
    COLLISION_MEMBER_COUNT = 114,
    COLLISION_MEMBER_HEAD_COUNT = 5
};

typedef struct
{
    uint8 kind;
    uint8 trigger_flags;

    union
    {
        COLLISION_HOTBOX *box;
        GAME_OBJECT *actor;
        ANIMATION *anim;
    } target;
} COLLISION_ITEM;

typedef sint32 (*COLLISION_ACTION)(const COLLISION_ITEM *item, uint32 mode, GAME_OBJECT *context);
typedef struct LEVEL_TERRAIN_SECTOR LEVEL_TERRAIN_SECTOR;

typedef struct COLLISION_MEMBER
{
    COLLISION_ITEM item;
    uint8 category;
    uint8 pooled;
    uint8 active;
    COLLISION_ACTION action;
    struct COLLISION_MEMBER *next;
} COLLISION_MEMBER;

typedef struct COLLISION_GROUP
{
    COLLISION_ITEM bounds;
    COLLISION_MEMBER *heads[COLLISION_MEMBER_HEAD_COUNT];
    LEVEL_TERRAIN_SECTOR *sector;
} COLLISION_GROUP;

extern COLLISION_GROUP collision_actor_group;
extern COLLISION_GROUP collision_secondary_group;

void collision_member_pool_reset(void);

sint32 CobjAddBulletCollisionBoxGobj(GAME_OBJECT *actor, sint8 category, COLLISION_ACTION action, sint8 notify);
sint32 CobjAddWindowGobj(GAME_OBJECT *actor, sint8 category, COLLISION_ACTION action, sint8 notify);
sint32 CobjAddCollisionBoxGobj(GAME_OBJECT *actor, sint32 unused_category, sint32 unused_context, sint8 bounds, sint8 rotated);
sint32 CobjRemoveCollisionBoxGobj(GAME_OBJECT *actor);
sint32 CobjRemoveBulletCollisionBoxGobj(GAME_OBJECT *actor);
sint32 CobjRemoveWindowGobj(GAME_OBJECT *actor);

#include "common.h"

#include "motion.h"

typedef struct COLLISION_DETECTOR COLLISION_DETECTOR;
typedef struct COLLISION_GRAB_REQUEST COLLISION_GRAB_REQUEST;
typedef struct COLLISION_FACE COLLISION_FACE;
typedef struct COLLISION_CONTACT COLLISION_CONTACT;

enum
{
    COLLISION_NORMAL_OUTSIDE_RANGE,
    COLLISION_NORMAL_INSIDE_RANGE,
    COLLISION_NORMAL_RANGE_COUNT
};

enum
{
    COLLISION_RESISTANCE_LOW_SPEED,
    COLLISION_RESISTANCE_HIGH_SPEED,
    COLLISION_RESISTANCE_SPEED_COUNT
};

enum
{
    COLLISION_CONTACT_CAPACITY = 15,
    COLLISION_CONTACT_VERTEX_LIMIT = 4
};

struct COLLISION_CONTACT
{
    VEC4 n;
    VEC4 slip;
    VEC4 blocked;
    uint32 resistance[COLLISION_RESISTANCE_SPEED_COUNT];
    uint32 friction;
    uint32 distance;
    uint16 face_flags;
};

typedef struct
{
    const MATRIX *matrix;
    VEC4 offset;
    uint32 radius;
    sint32 ny_range[2];
    uint32 resistance[COLLISION_NORMAL_RANGE_COUNT][COLLISION_RESISTANCE_SPEED_COUNT];
    COLLISION_CONTACT **contacts;
} COLLISION_DETECTOR_SETTINGS;

struct COLLISION_DETECTOR
{
    const MATRIX *matrix;
    VEC4 offset;
    uint32 radius;
    uint32 height;
    sint32 ny_range[2];
    uint32 resistance[COLLISION_NORMAL_RANGE_COUNT][COLLISION_RESISTANCE_SPEED_COUNT];
    MOTION_STATE translation;
    MOTION_STATE rotation;
    VEC4 pos;
    VEC4 vel;
    VEC4 response;
    uint32 contact_count;
    COLLISION_CONTACT **contacts;
    COLLISION_DETECTOR *next;
};

enum
{
    PLAYER_DETECTOR_HIP,
    PLAYER_DETECTOR_PART14,
    PLAYER_DETECTOR_PART7,
    PLAYER_DETECTOR_PART1,
    PLAYER_DETECTOR_COUNT
};

enum
{
    PLAYER_CONTACT_HIP,
    PLAYER_CONTACT_PART14,
    PLAYER_CONTACT_SHARED_PARTS,
    PLAYER_CONTACT_POOL_COUNT
};

typedef struct
{
    COLLISION_DETECTOR *detectors[PLAYER_DETECTOR_COUNT];
    COLLISION_CONTACT contacts[PLAYER_CONTACT_POOL_COUNT][COLLISION_CONTACT_CAPACITY];
    COLLISION_CONTACT *lists[PLAYER_CONTACT_POOL_COUNT][COLLISION_CONTACT_CAPACITY];
} PLAYER_COLLISION_STATE;

extern PLAYER_COLLISION_STATE player_collision;
extern uint8 electric_fence_enabled;
extern uint8 hotbox_actions_enabled;

typedef void (*COLLISION_GRAB_CALLBACK)(GAME_OBJECT *actor, COLLISION_GRAB_REQUEST *request);

struct COLLISION_GRAB_REQUEST
{
    uint32 requested_part;
    uint8 retain_part;
    VEC4 offset;
    sint32 duration;
    uint8 constrain_edge;
    COLLISION_GRAB_CALLBACK callback;
    COLLISION_GRAB_REQUEST *callback_request;
    uint8 anchor_valid;
    VEC4 anchor;
    uint32 part;
    VEC4 pos;
    uint32 elapsed;
    VEC4 edge_offset;
    uint8 align_edge;
    uint32 edge_facing;
};

typedef struct COLLISION_STATE
{
    uint32 mode;
    uint32 prev_mode;
    COLLISION_GRAB_REQUEST *grab;
    VEC4 impulse;
    uint8 impulse_enabled;
    uint8 impulse_axes[4];
    COLLISION_DETECTOR *contact;
    COLLISION_DETECTOR *push;
    COLLISION_DETECTOR *hip;
    COLLISION_DETECTOR *suspended;
    COLLISION_DETECTOR *secondary;
    COLLISION_DETECTOR *detectors;
    COLLISION_FACE *ground;
    uint8 sliding;
} COLLISION_STATE;

sint32 CollisionGobjInit(GAME_OBJECT *actor, const uint32 mode[1]);

sint32 CollisionGobjSetPushDetectorList(GAME_OBJECT *actor, COLLISION_DETECTOR *head);
void CollisionGobjSetPushDetector(GAME_OBJECT *actor, sint32 ordinal);

sint32 CollisionDetectorCreate(COLLISION_DETECTOR **detector_ret, const COLLISION_DETECTOR_SETTINGS *cfg, GAME_OBJECT *actor);
sint32 CollisionDetectorAddToList(COLLISION_DETECTOR *node, sint32 ordinal, COLLISION_DETECTOR **head);

sint32 collision_grab_edge_begin(GAME_OBJECT *actor, COLLISION_GRAB_REQUEST *request);
sint32 CollisionGobjReleaseModeGrabCAS(sint16 id);

uint32 col_axis_limits(GAME_OBJECT *actor, sint32 radius, sint32 alt_radius, const VEC3 *offset, const VEC3 *origin, const VEC3 *axis, uint8 *hit0_ret, uint8 *hit1_ret, VEC3 *correction);

struct COLLISION_HOTBOX
{
    uint32 flags;
    VEC4 center;
    MATRIX matrix;
    VEC4 extent;
    uint32 payload;
    const ANIMATION_RESOURCE *res;
    uint32 file_offset;
    uint32 camera_offset;
    VEC4 camera_pos;
    uint8 camera_offset_valid;
};

sint32 CobjInit(void);

sint32 collision_update_sector_hotboxes(void);

uint32 HotboxInit(ANIMATION *anim);

void CollisionGobjBasicUpdate_Human(GAME_OBJECT *actor);
uint32 CollisionGobjBasicUpdate_NonHuman(GAME_OBJECT *actor);
sint32 CollisionGobjUpdate(GAME_OBJECT *actor);

void FriendlyGobjUpdateAfterCollision(GAME_OBJECT *actor);

sint32 CollisionGobjBasicInit(GAME_OBJECT *actor, sint32 floor_height, sint32 bounce, sint32 friction, sint32 rot_bounce, sint32 rot_friction);
sint32 CollisionInit(void);

sint32 FriendlyGobjGetReferenceY(GAME_OBJECT *actor, uint8 use_bounds);

#include "emd.h"

enum
{
    COLLISION_CANDIDATE_COUNT = 20,
    COLLISION_TERRAIN_FACE_COUNT = 20
};

typedef enum
{
    COLLISION_METADATA_EXCLUSION,
    COLLISION_METADATA_MEMBER,
    COLLISION_METADATA_PRIMITIVE
} COLLISION_METADATA_KIND;

typedef struct
{
    COLLISION_METADATA_KIND kind;

    union
    {
        struct
        {
            GAME_OBJECT *actor;
            uint8 present;
        } exclusion;

        COLLISION_MEMBER member;
        uint32 prim_words[5];
    };
} COLLISION_METADATA;

typedef struct ACTOR_COLLISION_QUERY
{
    const VEC4 *origin;
    const VEC4 *vector;
    GAME_OBJECT *actor, *excluded;
    uint8 include_marked, exclusion_present;
    sint32 len;
    const VEC3 *dir;
    const VEC3 *angles;
    uint8 *miss;
    VEC4 *pos, *n;
    COLLISION_METADATA *metadata;
    uint8 *has_window;
    COLLISION_MEMBER *window;
} ACTOR_COLLISION_QUERY;

typedef struct
{
    const VEC4 *origin;
    const VEC3 *vector;
    GAME_OBJECT *actor;
    GAME_OBJECT *excluded;
    uint8 include_marked;
    uint8 exclusion_present;
    sint32 len;
    uint8 *miss;
    VEC4 *pos;
    VEC4 *n;
    COLLISION_METADATA *metadata;
    uint8 *has_window;
    COLLISION_MEMBER *window;
} TARGET_RAY;

typedef struct
{
    uint32 inside;
    uint32 depth;
    VEC4 n;
    VEC4 pos;
    SVECTOR vertices[3];
    ANIMATION *anim;
} COLLISION_PROJECTION;

typedef struct
{
    ANIMATION_RESOURCE *res;
    uint32 offset;
} COLLISION_PRIMITIVE_REF;

typedef struct
{
    EMD_GEOMETRY_VIEW geometry;
    uint32 prim_offset;
} COLLISION_TERRAIN_FACE;

typedef struct
{
    COLLISION_PROJECTION proj;
    uint32 category;
    const ANIMATION_BOX *box;

    union
    {
        COLLISION_MEMBER *member;
        COLLISION_PRIMITIVE_REF prim;
    } src;
} COLLISION_CANDIDATE;

typedef struct
{
    COLLISION_CANDIDATE candidates[COLLISION_CANDIDATE_COUNT];
    COLLISION_CANDIDATE *sorted[COLLISION_CANDIDATE_COUNT];
    COLLISION_CANDIDATE *sel;
    GAME_OBJECT *windows[COLLISION_CANDIDATE_COUNT];
    uint32 candidate_count;
    uint32 sorted_count;
    uint32 window_count;
    uint8 near_filter;
    COLLISION_MEMBER window;
    COLLISION_TERRAIN_FACE terrain_faces[COLLISION_TERRAIN_FACE_COUNT];
    uint32 terrain_face_count;
    VEC4 ray[2];
    VEC3 end;
    uint16 end_depth;
    uint16 tested_actor_count;
    uint32 tested_geometry;
    uint32 accepted_geometry;
} COLLISION_RESULTS;

extern COLLISION_RESULTS collision_results;

sint32 LOSGetSortOrder(void);
sint32 HMDLOSLoop(ANIMATION *anim);

void LOSSetupGTE(const MATRIX *matrix);
void LOSSetupGTEBoth(const MATRIX *matrix, MATRIX *matrix_ret);

sint32 LOSGetGobjLOSTestPoint(GAME_OBJECT *actor, VEC3 *pos_ret);
uint32 actor_collision_direction(const ACTOR_COLLISION_QUERY *query);

uint32 projectile_collision(const VEC4 *origin, const VEC4 *end, GAME_OBJECT *actor, uint8 *miss_ret, VEC4 *pos_ret, VEC3 *n_ret);

uint32 actor_segment(const ACTOR_COLLISION_QUERY *query);

void radial_segment(const VEC4 *origin, const VEC4 *end);

uint32 segment_hit(const VEC4 *origin, const VEC4 *end, GAME_OBJECT *actor, GAME_OBJECT *excluded, uint8 *miss_ret, VEC4 *pos_ret, VEC4 *n_ret);

sint32 _LOSPointAlongDirection(const TARGET_RAY *request);
sint32 LOSRotBoxV(const ANIMATION_BOX *box, sint32 depth_limit, COLLISION_PROJECTION *hit, const VEC4 segment[2], const MATRIX *matrix, uint8 use_matrix);
sint32 _LOSPointAlongAngleDirectionYXZ(const TARGET_RAY *request);

uint8 contact_response(const VEC3 *center, sint32 radius, const VEC3 *vel, COLLISION_FACE *face, sint32 approach_limit, sint32 tolerance, sint32 proj_radius, sint32 max_gap, sint32 *distance_ret, VEC3 *reaction_ret, VEC3 *residual_ret);
uint8 contact_query(const VEC3 *center, sint32 radius, const VEC3 *vel, COLLISION_FACE *face, sint32 approach_limit, sint32 tolerance, sint32 proj_radius, sint32 max_gap, VEC3 *correction_ret);

sint32 polygon_contains_xz(const VEC3 *point, sint32 vertex_count, const VEC3 *vertices, uint8 *inside_ret);
sint32 collision_polygon_2d(const VEC2 *point, sint32 vertex_count, const VEC2 *vertices, sint32 radius);
sint32 swept_bounds(const VEC3 *center, sint32 radius, sint32 lower_y, sint32 upper_y, const VEC3 *velocity, sint32 xz_step, sint32 y_step, VEC3 *lower, VEC3 *upper);

#endif
