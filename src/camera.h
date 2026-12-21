#ifndef CAMERA_H
#define CAMERA_H

#include "common.h"
#include "xport.h"
#include "runtime.h"

typedef struct GAME_OBJECT GAME_OBJECT;
#include "animation.h"
#include "render.h"

enum
{
    CAMERA_EVENT_CAPACITY = 4
};

typedef struct
{
    uint32 mode;
    VEC4 coords;
} CAMERA_EVENT;

typedef struct
{
    LIST_NODE *head;
    CAMERA_EVENT slots[CAMERA_EVENT_CAPACITY];
} CAMERA_EVENTS;

typedef struct
{
    ANIMATION *anim;
    uint32 scroll;
    uint8 state;
} CAMERA_SCRIM;

enum
{
    CAMERA_SHAKE_CAPACITY = 5
};

typedef struct
{
    uint8 active;
    uint32 duration;
    VEC4 amplitude;
    FRAME *source;
    FRAME origin;
} CAMERA_SHAKE;

typedef struct
{
    LIST_NODE *head;
    CAMERA_SHAKE slots[CAMERA_SHAKE_CAPACITY];
} CAMERA_SHAKES;

extern CAMERA_SHAKES camera_shakes;
extern CAMERA_SHAKE cave_camera_shakes[2];
extern CAMERA_SHAKE subway_camera_shake;
extern CAMERA_SHAKE subway3_camera_shake;
extern CAMERA_SHAKE whouse_camera_shake;
extern const VEC4 camera_train_shake_amplitude;
extern const VEC4 camera_explosion_shake_amplitude;

void camera_shake_module_reset(GAME_MODULE_ID module);
intptr GameCameraShakeStart(CAMERA_SHAKE *slot, sint32 duration, sint32 kind, const VEC4 *amplitude, FRAME *source, const VEC3 *pos, intptr prior_reply);
uint32 CameraSetLeadFrameOffset(CAMERA_SHAKE *slot, const VEC4 *amplitude);
void GameCameraShakeStop(CAMERA_SHAKE *slot);

enum
{
    CAMERA_SCROLL_PRIMITIVE_COUNT = 13
};

extern RENDER_PRIMITIVE camera_scroll_primitives[CAMERA_SCROLL_PRIMITIVE_COUNT];

extern CAMERA_SCRIM camera_scrim;

sint32 scrim_create(ANIMATION_RESOURCE *res);

extern CAMERA_EVENTS camera_events;
extern CAMERA_EVENT camera_door_event;
extern CAMERA_EVENT camera_actor_position_event;
extern CAMERA_EVENT camera_death_event;

typedef struct
{
    GAME_OBJECT *subject[2];
    sint32 mode;
    uint32 death_mode;
    sint32 action;
    uint32 view_mask;
    uint32 input_mode;
    uint32 input_mask;
    uint8 collision;
    uint8 collision_hit;
    uint8 cut;
    VEC3 motion;
    uint8 shake_polarity[3];
} CAMERA_CONTROL;

extern CAMERA_CONTROL camera_control;
extern uint32 script_camera_active;

void camera_subjects_release(void);

sint32 GameCameraSetModeFixed(uint8 enabled, GAME_OBJECT *actor, const VEC4 *pos, CAMERA_EVENT *event, uint8 cut);
uint32 camera_set_fixed_xyz(uint8 enabled, GAME_OBJECT *actor, const VEC3 *pos, CAMERA_EVENT *event, uint8 cut);

sint32 GameCameraSetModeDeath(uint8 enabled, uint32 transition, GAME_OBJECT *actor, GAME_OBJECT *other, const VEC4 *lead, const VEC4 *watch, CAMERA_EVENT *event, uint8 basis_cut);

uint32 GameCameraSetModeInteraction(uint8 enabled, GAME_OBJECT *actor, const VEC4 *pos, CAMERA_EVENT *event, uint8 cut);

sint32 SysPauseSound(uint8 enabled, GAME_OBJECT *actor);

sint32 GameCameraSetModeGetBehind(uint8 enabled, GAME_OBJECT *actor, uint8 cut);
uint32 GameCameraSetModeScripted(uint8 enabled, GAME_OBJECT *actor, GAME_OBJECT *other, uint8 cut);
sint32 GameCameraRequestGetBehind(void);
uint32 GameCameraSetCollision(uint8 enabled);
void camera_endpoints(GAME_OBJECT *path_actor);

void PlayerCameraModeCAS(sint16 id, sint32 action);
sint32 GameCameraRequestCutToBehind(void);
sint32 GameCameraGetAction(void);
void GameCameraSetTransitionTime(sint32 action);
sint32 GameCameraCheckMode(sint32 mode);
GAME_OBJECT *GameCameraGetPrimaryGobj(void);
sint32 camera_action(void);

sint32 GameCameraSetModeTarget(uint8 enabled, GAME_OBJECT *actor, GAME_OBJECT *other, uint8 cut);
sint32 GameCameraSetModeHead(uint8 enabled, GAME_OBJECT *actor, uint8 cut);
sint32 GameCameraSetModeStrafe(uint8 enabled, GAME_OBJECT *actor, uint8 cut);

sint32 camera_transition(void);

sint32 GameCameraUpdateLeadAndWatchOffsets(void);

sint32 camera_target_lock(uint8 enabled, GAME_OBJECT *actor, GAME_OBJECT *target, uint8 cut);

sint32 TargetCameraUpdate(void);

uint32 GameCameraSetModeAim(uint8 enabled, GAME_OBJECT *actor, uint8 cut);

sint32 GameCameraInit(void);

sint32 GameCameraCheckAction(sint32 mode);

void GameCamDeathViewCASAnimCB(sint16 id, uint32 event, sint32 unused_variant);

sint32 camera_scrim_update(void);
sint32 camera_shakes_update(void);
void JoystickDeactivateMenu(uint32 state);
void scrim_scroll(uint32 rate);
uint32 GameCameraSetScrimOnFlag(uint8 enabled);
uint32 GameCameraSetScrimScrollRate(uint32 rate);

#include "frame.h"
#include "motion.h"

typedef struct CAMERA CAMERA;

typedef struct
{
    const MATRIX *matrix;
    FRAME *frame;
} CAMERA_FRAME_REFERENCE;

typedef struct
{
    CAMERA_FRAME_REFERENCE reference;
    MOTION_COMPONENT motion[2];
    VEC4 orientation;
    VEC4 offset;
    CAMERA_FRAME_REFERENCE parent;
} CAMERA_FRAME_RECORD;

typedef enum
{
    CAMERA_SOURCE_VECTOR,
    CAMERA_SOURCE_FLAGS,
} CAMERA_SOURCE_KIND;

typedef struct
{
    CAMERA_SOURCE_KIND kind;

    union
    {
        const VEC4 *vector;
        const uint32 (*flags)[4];
    };
} CAMERA_SOURCE;

typedef struct
{
    CAMERA_FRAME_REFERENCE reference;
    CAMERA_FRAME_REFERENCE *reference_source;
    VEC4 value;
    CAMERA_SOURCE source;
    uint32 axis_enabled[4];
    uint8 copy_related;
} CAMERA_PROPERTY;

sint32 camera_property_reference_access(sint32 mode, CAMERA_FRAME_REFERENCE *binding, sint8 writable, CAMERA_PROPERTY *request);
sint32 camera_property_vector_access(sint32 mode, VEC4 *vector, sint8 writable, CAMERA_PROPERTY *request);
sint32 camera_property_value_read(CAMERA_SOURCE source, sint32 unused, uint32 format, CAMERA_PROPERTY *request);

sint32 camera_property_value_access(sint32 mode, VEC4 *source, VEC4 *related, sint32 format, CAMERA_PROPERTY *request);
uint32 camera_property_value_readonly(uint32 mode, const uint32 (*source)[4], sint32 unused, uint32 format, CAMERA_PROPERTY *request);

const MATRIX *camera_frame_matrix(CAMERA_FRAME_REFERENCE reference);
void camera_frame_offset_position(const VEC3 *offset, CAMERA_FRAME_REFERENCE reference, VEC3 *pos_ret);

void camera_frames_clear(void);
void camera_frame_store_position(const VEC3 *pos);
void camera_frame_set_position(const VEC3 *pos);
CAMERA_FRAME_REFERENCE camera_frame_selected_reference(void);
CAMERA_FRAME_REFERENCE camera_frame_interaction_reference(void);
void camera_frame_select(void);
void CameraSetLeadFrame(CAMERA *camera, CAMERA_FRAME_REFERENCE binding, const VEC4 *offset);
void CameraSetWatchFrame(CAMERA *camera, CAMERA_FRAME_REFERENCE binding, const VEC4 *offset);

#include "psx.h"

#include "graphics.h"

typedef struct CAMERA CAMERA;

enum
{
    CAMERA_DEFAULT_LAYER = 2
};

typedef struct
{
    CAMERA *camera;
    MATRIX matrix;
    uint16 proj;
} CAMERA_SLOT;

typedef struct
{
    CAMERA_SLOT slots[2];
    uint16 next_ordinal;
} CAMERA_MANAGER;

enum
{
    CAMERA_CHANNEL_COUNT = 9
};

typedef struct
{
    VEC4 min;
    VEC4 max;
} CAMERA_CHANNEL_BOUNDS;

typedef struct
{
    uint8 enabled;
    uint32 format;
    uint32 integration;
    MOTION_COMPONENT input;
    VEC4 value;
    VEC4 committed;
    MOTION_COMPONENT history;
    uint32 axis_locked[4];
    CAMERA_CHANNEL_BOUNDS bounds[2];
    MOTION_COMPONENT rate[2];
    CAMERA_SOURCE source;
    CAMERA_FRAME_REFERENCE *binding;
} CAMERA_CHANNEL;

typedef uint32 (*CAMERA_CALLBACK)(CAMERA *camera);

typedef struct
{
    uint8 enabled;
    uint32 format;
    uint32 integration;
    uint32 value_channel;
    uint32 value_property;
    uint32 frame_channel;
    uint32 frame_property;
} CAMERA_CHANNEL_CONFIGURATION;

typedef struct
{
    CAMERA_CALLBACK setup;
    CAMERA_CALLBACK before_update;
    CAMERA_CALLBACK after_update;
    CAMERA_CHANNEL_CONFIGURATION channels[CAMERA_CHANNEL_COUNT];
} CAMERA_DESCRIPTOR;

typedef struct
{
    uint32 distance;
    MOTION_COMPONENT channels[CAMERA_CHANNEL_COUNT];
} CAMERA_DEFAULTS;

struct CAMERA
{
    VIEW *view;
    const CAMERA_DESCRIPTOR *desc;
    CAMERA_FRAME_RECORD frame;
    CAMERA_FRAME_RECORD lead;
    CAMERA_FRAME_RECORD watch;
    CAMERA_CHANNEL channels[CAMERA_CHANNEL_COUNT];
    CAMERA_PROPERTY property;
    const CAMERA_DEFAULTS *defaults;
};

typedef struct
{
    uint32 pos;
    uint32 vel;
    uint32 acc;
    uint32 target_pos;
    uint32 target_vel;
    uint32 target_acc;
    uint32 rate[3];
} CAMERA_SCALAR_INTEGRATION;

typedef struct
{
    MOTION_COMPONENT state;
    MOTION_COMPONENT target;
    uint32 rate[3];
} CAMERA_VECTOR_INTEGRATION;

extern CAMERA game_camera;
extern CAMERA sniper_camera;
extern PSX_RECT game_camera_rect;
extern PSX_RECT sniper_camera_rect;
extern const CAMERA_DESCRIPTOR game_camera_desc;
extern const CAMERA_DESCRIPTOR sniper_camera_desc;
extern const CAMERA_DEFAULTS game_camera_defaults;
extern const CAMERA_DEFAULTS sniper_camera_defaults;

extern CAMERA_MANAGER camera_manager;

uint8 camera_render_pose(const FRAME *frame, MATRIXF *matrix, VECTORF *velocity);

sint32 CameraGetDisplay(CAMERA *camera, VIEW **view_ret);

void SYSCameraInit(void);

sint32 CameraInit(CAMERA *camera, VIEW *view, const VEC4 *pos, const VEC4 *angles, sint32 proj, PSX_RECT *rect, uint8 layer, uint32 reserved, const CAMERA_DESCRIPTOR *desc, const CAMERA_DEFAULTS *defaults, uint8 active, uint8 visible);

void CameraSetLeadFrame(CAMERA *camera, CAMERA_FRAME_REFERENCE binding, const VEC4 *offset);

void CameraSetWatchFrame(CAMERA *camera, CAMERA_FRAME_REFERENCE binding, const VEC4 *offset);

sint32 CameraSetParent(CAMERA *camera, CAMERA *parent);

sint32 CameraDisplay(CAMERA *camera, uint8 mode);

sint32 CameraAccessFrameInfo(CAMERA *camera, sint32 mode, sint32 channel, sint32 property);

sint32 CameraAccessMoveInfo(CAMERA *camera, sint32 mode, sint32 idx, sint32 property);

uint32 CameraActivateAndDisplay(CAMERA *camera, uint8 mode);

sint32 CameraActivate(CAMERA *camera, uint8 mode);

sint32 camera_collide(const VEC4 *pos, const VEC3 *delta, const VEC3 *look_dir, VEC4 *pos_ret);

sint32 EGSCameraView(void);

sint32 CameraUpdateBeforeDisplay(void);
sint32 CameraUpdateAfterDisplay(void);

typedef struct GAME_OBJECT GAME_OBJECT;

typedef struct
{
    uint32 profile;
    CAMERA_FRAME_REFERENCE frame[2];
    uint32 transition;
    GAME_OBJECT *subject[2];
    VEC4 lead;
    VEC4 watch;
    uint8 cut;
} CAMERA_MODE;

CAMERA_MODE *camera_mode_get(uint32 mode);
void camera_modes_clear(void);
CAMERA_MODE *camera_mode_store(uint32 idx, uint32 transition, GAME_OBJECT *subject, GAME_OBJECT *other, const VEC4 *lead, const VEC4 *watch, uint8 cut);

typedef struct
{
    VEC4 lead;
    VEC4 watch;
    VEC4 offset;
    VEC4 angles;
    uint32 distance;
    uint32 proj;
    VEC4 turn_speed;
    VEC4 speed;
    VEC4 accel;
    VEC4 gain;
    VEC4 angle_min;
    VEC4 angle_max;
} CAMERA_PROFILE;

CAMERA_PROFILE *camera_profile_get(uint32 idx);
CAMERA_PROFILE *camera_profile_for_mode(uint32 mode);

uint32 camera_profile_distance(void);
uint32 GameCameraCurrentModeGetDefaultDistance(uint32 *distance_ret);

sint32 camera_angle_nearest(sint32 angle, sint32 reference, uint32 *angle_ret);
sint32 camera_angle_wrap(sint32 angle, uint32 *angle_ret);

#endif
