#ifndef MOTION_H
#define MOTION_H

#include "common.h"

typedef struct
{
    VEC4 cur[4];
    VEC4 next[4];
} MOTION_STATE;

typedef struct
{
    VEC4 pos;
    VEC4 vel;
    VEC4 acc;
} MOTION_COMPONENT;

sint32 camera_motion_component_update(MOTION_COMPONENT *motion, const VEC4 *pose, sint8 vector);

sint32 MovementBasicInfoReset(MOTION_STATE *motion, const VEC4 *pose);
sint32 MovementBasicInfoUpdate(MOTION_STATE *motion, const VEC4 *pose);
sint32 MovementBasicInfoUpdateCurrent(MOTION_STATE *motion);

sint32 motion_ballistic_velocity(const VEC3 *origin, const VEC3 *target, sint32 loft, sint32 min_pitch, VEC3 *vel);

#endif
