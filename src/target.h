#ifndef TARGET_H
#define TARGET_H

#include "common.h"
#include "object.h"
#include "runtime.h"

enum
{
    TARGET_PROFILE_COUNT = 3,
    TARGET_SCORE_COUNT = 15,
    TARGET_SCORER_COUNT = 10
};

typedef struct
{
    uint16 distance;
    uint16 burst_weight;
    uint16 burst_cap;
    uint16 burst_window;
    uint16 player_aim_gain;
    uint16 player_aim_cap;
    uint16 aim_rate;
    uint16 tracking_cap;
    uint16 movement_weight;
    uint16 jumping_weight;
    uint16 untracked_weight;
    uint16 stance_weight;
} TARGET_SCORE_PROFILE;

typedef enum
{
    TARGET_SCORER_SIGNED,
    TARGET_SCORER_UNSIGNED,
    TARGET_SCORER_POINTER
} TARGET_SCORER_KIND;

typedef struct
{
    TARGET_SCORER_KIND kind;

    union
    {
        sint32 (*signed_word)(GAME_OBJECT *actor);
        uint32 (*unsigned_word)(GAME_OBJECT *actor);
        uintptr (*pointer_word)(GAME_OBJECT *actor);
    } function;
} TARGET_SCORER;

struct TARGET_CONTROL
{
    sint16 target_identity;
    uint16 enabled;
    uint32 flags;
    const TARGET_SCORER *scorers[TARGET_SCORER_COUNT];
    TARGET_SCORE_PROFILE *profile;
    uint16 scores[TARGET_SCORE_COUNT];
    uint16 probability;
    sint16 previous_identity;
    sint16 hit_identity;
    sint16 secondary_identity;
    uint16 material;
    VEC4 hit_position;
    VEC4 collision_position;
    VEC4 hit_normal;
    VEC4 collision_normal;
    uint32 tracking_stamp;
    uint32 tracking_progress;
    sint16 burst_identity;
    uint32 burst_stamp;
    uint32 previous_burst_stamp;
    sint8 burst_count;
    uint32 aim_stamp;
    uint32 shot_stamp;
    uint32 threat;
};

extern TARGET_SCORE_PROFILE target_score_profiles[TARGET_PROFILE_COUNT];
extern uint16 default_hit_material;

extern TARGET_CONTROL common_target_control;
extern TARGET_CONTROL npc_target_controls[];
extern TARGET_CONTROL baseext_target_control;
extern TARGET_CONTROL museum_target_control;
extern TARGET_CONTROL museum2_target_control;

typedef uint32 (*TARGET_FILTER_CALLBACK)(sint16 identity);
extern TARGET_FILTER_CALLBACK target_filter;

uint32 TargetAcquire(GAME_OBJECT *actor, sint32 mode);
sint32 TargetSetThreatLevel(sint32 idx);
sint32 TargetShoot(GAME_OBJECT *actor, uint8 enabled);
intptr aimpoint(VEC4 *output);

uint32 retarget(GAME_OBJECT *actor);

sint32 TargetInitGobj(GAME_OBJECT *actor, TARGET_CONTROL *control, sint32 kind);
void target_control_module_reset(GAME_MODULE_ID module);

sint32 TargetViewConeCheck(sint32 identity, const VEC3 *origin, const VEC3 *dir, sint32 range, sint32 angle_limit, const VEC3 *target);

void TargetCalcProb(sint32 idx);

#include "xport.h"

enum
{
    TARGET_ACQUIRE_EVENT_COUNT = 8
};

typedef struct
{
    sint16 identity;
    uint32 stamp;
} TARGET_ACQUIRE_EVENT;

typedef struct
{
    TARGET_ACQUIRE_EVENT events[TARGET_ACQUIRE_EVENT_COUNT];
    uint8 locked;
    uint16 message;
    uint8 interrupt_pending;
    uint8 reacquire_pending;
    uint32 player_aim_mode;
} TARGET_TRACKING;

extern TARGET_TRACKING target_tracking;

sint32 TargetSetCAS(sint16 identity, sint32 event);
sint32 TargetAcquireCAS(sint16 identity, sint32 mode);
uint32 TargetInit(void);
intptr TargetAcquireNoneCAS(sint16 identity, sint32 event);

#endif
