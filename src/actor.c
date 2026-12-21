#include "game.h"

#include "actor.h"

static OBJECT_PARAMETERS *actor_restore_health(uint32 payload);

static const TIMER_CALLBACK actor_health_timer = {.kind = TIMER_CALLBACK_UINT32_PARAMETERS, .function.uint32_parameters = actor_restore_health};

static OBJECT_PARAMETERS *actor_restore_health(uint32 payload)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x8002AAB4, "SCUS_942.40");
    object = level_object_at((uint32)((sint32)payload >> 16));
    params = object->actor->parameters;
    params->health = (uint16)payload;
    return params;
}

intptr actor_delay_health_restore(GAME_OBJECT *actor, sint32 ticks)
{
    OBJECT_PARAMETERS *params;
    sint16 id;
    uint16 health;
    FUNCTION_MARKER(0x8002AAEC, "SCUS_942.40");
    params = actor->parameters;
    id = actor->identity;
    health = params->health;
    params->health = 0x7FFF;
    return EGSDisplayQueueInterrupt(&actor_health_timer, ticks, health | (uint32)(uint16)id << 16);
}

#include "collision.h"
#include "geometry.h"

#include "voice.h"
#include "camera.h"
#include "player.h"

static void actor_aim_update_pose(ACTOR_AIM_REQUEST *request);
ACTOR_AIM_REQUEST actor_aim_requests[ACTOR_AIM_REQUEST_COUNT];

static sint32 acquire(GAME_OBJECT *actor, uint8 *solver);
static sint32 pose(ACTOR_AIM_REQUEST *request);

static sint32 select_pose(ACTOR_AIM_REQUEST *request);

static sint32 acquire(GAME_OBJECT *actor, uint8 *solver)
{
    FUNCTION_MARKER(0x8007E6CC, "SCUS_942.40");
    uint32 idx;
    ACTOR_AIM_REQUEST *request;
    uint8 request_solver;
    if (!actor)
        return -1;
    if (!solver)
        abort();
    for (idx = 0; idx < ACTOR_AIM_REQUEST_COUNT; ++idx)
    {
        request = &actor_aim_requests[idx];
        if (request->actor == actor && request->active)
        {
            request_solver = request->solver;
            if (request_solver != 1)
            {
                *solver = request_solver;
            }
            else if (!*solver)
            {
                request->solver = 0;
                request->recoil_ticks = 0;
                request->hit_ticks = 0;
            }
            return (sint32)idx;
        }
    }
    for (idx = 0; idx < ACTOR_AIM_REQUEST_COUNT; ++idx)
    {
        request = &actor_aim_requests[idx];
        if (!request->active)
        {
            request->active = 1;
            request->actor = actor;
            request_solver = *solver;
            request->aim_ticks = 0;
            request->adaptive_pitch = 1;
            request->recoil = 0;
            request->recoil_ticks = 0;
            request->hit = 0;
            request->hit_ticks = 0;
            request->solver = request_solver;
            return (sint32)idx;
        }
    }
    return -1;
}

sint32 AnimateInit(void)
{
    sint32 idx;
    FUNCTION_MARKER(0x8007E6A8, "SCUS_942.40.DEP");
    for (idx = ACTOR_AIM_REQUEST_COUNT - 1; idx >= 0; --idx)
    {
        actor_aim_requests[idx].active = 0;
    }
    return -96;
}

sint32 AnimateGobjRequestShotRecoil(GAME_OBJECT *actor, uint8 solver)
{
    FUNCTION_MARKER(0x8007EAA8, "SCUS_942.40");
    sint32 idx = acquire(actor, &solver);
    ACTOR_AIM_REQUEST *request;
    if (idx < 0)
        return idx;
    request = &actor_aim_requests[idx];
    request->recoil_ticks = solver ? 10 : 0;
    request->recoil = 1;
    return (sint32)(96u * idx);
}

sint32 AnimateGobj(GAME_OBJECT *actor, uint8 active, uint8 solver)
{
    FUNCTION_MARKER(0x8007EC08, "SCUS_942.40");
    sint32 idx = acquire(actor, &solver);
    if (idx < 0)
        return (sint32)(2u * idx);
    actor_aim_requests[idx].active = active;
    return (sint32)(96u * idx);
}

sint32 AnimateGobjRequestHit(GAME_OBJECT *actor, const VEC4 *dir, uint8 solver)
{
    FUNCTION_MARKER(0x8007EB38, "SCUS_942.40");
    sint32 idx = acquire(actor, &solver);
    VEC4 hit;
    if (idx < 0)
        return idx;
    ACTOR_AIM_REQUEST *request = &actor_aim_requests[idx];
    request->hit_ticks = solver ? 10 : 0;
    request->hit = 1;
    for (uint32 i = 0; i < 4; ++i)
    {
        hit.u[i] = dir->v[i];
    }
    for (uint32 i = 0; i < 4; ++i)
    {
        request->hit_direction.u[i] = hit.u[i];
    }
    return GTEMath_VectorNormal(&request->hit_direction.xyz, &request->hit_direction.xyz);
}

sint32 AnimateGobjRequestAim(GAME_OBJECT *actor, const VEC4 *pos, uint8 adaptive_pitch, uint8 solver)
{
    FUNCTION_MARKER(0x8007E848, "SCUS_942.40");
    VEC4 point;
    VEC3 origin;
    ACTOR_AIM_REQUEST *request;
    GAME_OBJECT *target;
    sint32 idx, target_id;
    VEC3 dir, offset;
    uint8 request_solver = solver;
    idx = acquire(actor, &request_solver);
    if (idx < 0)
        return (sint32)(2u * idx);
    request = &actor_aim_requests[idx];
    request->aim_ticks = 1;
    request->adaptive_pitch = adaptive_pitch;
    request->target_mode = 2;
    request->target.kind = AIM_TARGET_POINT;
    if (pos)
    {
        point.u[0] = pos->u[0];
        point.u[1] = pos->u[1];
        point.u[2] = pos->u[2];
        point.u[3] = pos->u[3];
    }
    else
    {
        target_id = actor->target ? actor->target->target_identity : -1;
        if (target_id >= 0)
        {
            target = level_object_at(target_id)->actor;
            LOSGetGobjLOSTestPoint(target, &point.xyz);
        }
        else
        {
            origin.u[0] = actor->animation->frame->world.t[0];
            origin.u[1] = actor->animation->frame->world.t[1];
            origin.u[2] = actor->animation->frame->world.t[2];
            origin.u[1] = 0 - origin.u[1];
            dir.v[0] = actor->animation->frame->world.m[0][2];
            dir.v[1] = actor->animation->frame->world.m[1][2];
            dir.v[2] = actor->animation->frame->world.m[2][2];
            dir.v[1] = -dir.v[1];
            offset.v[0] = EGSMathFIXMul(dir.v[0], 1600);
            offset.v[1] = EGSMathFIXMul(dir.v[1], 1600);
            offset.v[2] = EGSMathFIXMul(dir.v[2], 1600);
            point.u[0] = origin.u[0] + offset.v[0];
            point.u[1] = origin.u[1] + offset.v[1];
            point.u[2] = origin.u[2] + offset.v[2];
        }
        /* sf-aim-target-private-fourth-word repair */
        point.u[3] = 0;
    }
    request->target.value.point.u[0] = point.u[0];
    request->target.value.point.u[1] = point.u[1];
    request->target.value.point.u[2] = point.u[2];
    request->target.value.point.u[3] = point.u[3];
    return (sint32)(96u * idx);
}

static sint32 pose(ACTOR_AIM_REQUEST *request)
{
    FUNCTION_MARKER(0x8007F650, "SCUS_942.40");
    GAME_OBJECT *actor = request->actor;
    uint8 calculate = request->calculate;
    uint32 eligible = (uint32)actor->runtime_flags[2] - 1 < 2;
    uint32 blocked;
    ANIMATION *anim;
    FRAME *frame, *parent;
    FRAME_NODE *binding;
    uint32 mode, aiming, i, recoil_ticks, hit_ticks, recoil_scale, hit_scale;
    static const VEC4 neutral = {
        .u = {0, 0, 0, 0}
    };
    VEC4 offset[2], facing, orientation;
    VEC3 angles;
    sint32 forward_x, forward_z;
    VEC3 pos, delta;
    VEC3 dir;
    if (!eligible)
        return 0;
    anim = actor->animation;
    if (!(anim->master->flags & 0x400000))
        return 0;
    blocked = anim->flags[0] & 16;
    if (blocked)
        return blocked;
    if (!actor->movement)
        return 0;
    for (i = 0; i < 4; ++i)
    {
        offset[0].u[i] = neutral.u[i];
    }
    for (i = 0; i < 4; ++i)
    {
        offset[1].u[i] = neutral.u[i];
    }
    mode = request->pose_mode;
    aiming = request->aim_ticks && mode - 1 < 2;
    forward_x = actor->animation->frame->world.m[0][2];
    (void)actor->animation->frame->world.m[1][2];
    forward_z = actor->animation->frame->world.m[2][2];
    if (calculate)
    {
        recoil_ticks = request->recoil_ticks;
        if (recoil_ticks && aiming)
        {
            recoil_scale = mode == 1 ? 56 : 79;
            offset[0].u[0] += (sint32)(recoil_scale * recoil_ticks) / 10;
            if (mode == 1)
                offset[1].u[0] += (sint32)(79 * request->recoil_ticks) / 10;
        }
        if (request->hit_ticks)
        {
            hit_scale = (sint32)(request->hit_direction.u[0] * forward_x + request->hit_direction.u[2] * forward_z) > 0 ? -170 : 170;
            hit_ticks = request->hit_ticks;
            offset[0].u[0] += (sint32)(hit_scale * hit_ticks) / 10;
        }
        if (aiming)
        {
            if (request->target_mode != 2)
                aiming = 0;
            else
            {
                for (i = 0; i < 4; ++i)
                {
                    facing.u[i] = neutral.u[i];
                }
                frame = actor->animation->parts[mode == 1 ? 11 : 8];
                pos.v[0] = frame->world.t[0];
                pos.v[1] = frame->world.t[1];
                pos.v[2] = frame->world.t[2];
                pos.v[1] = 0 - (uint32)pos.v[1];
                for (i = 0; i < 3; ++i)
                {
                    dir.v[i] = request->target.value.point.u[i] - pos.v[i];
                }
                orientation.u[1] = ratan2(dir.v[0], dir.v[2]);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&dir, &orientation.v[0]);
                orientation.u[2] = 0;
                orientation.u[3] = 0;
                facing.u[1] = ratan2(forward_x, forward_z);
                for (i = 0; i < 3; ++i)
                {
                    delta.v[i] = orientation.u[i] - facing.u[i];
                    if (delta.v[i] >= 2049)
                        delta.v[i] = (uint32)delta.v[i] - 4096;
                    else if (delta.v[i] < -2048)
                        delta.v[i] = (uint32)delta.v[i] + 4096;
                }
                if (delta.v[1] < -512)
                    delta.v[1] = -512;
                else if (delta.v[1] > 512)
                    delta.v[1] = 512;
                if (mode == 2)
                {
                    uint32 neg_pitch = 0 - (uint32)delta.v[0];
                    offset[0].u[0] += (uint32)((sint32)(neg_pitch + (neg_pitch >> 31)) >> 1);
                }
                orientation.u[0] = facing.u[0] + delta.v[0];
                orientation.u[1] = facing.u[1] + delta.v[1];
                orientation.u[2] = facing.u[2] + delta.v[2] - 1024;
                if (mode == 1)
                    orientation.u[0] += 56;
                for (i = 0; i < 4; ++i)
                {
                    request->orientation.u[i] = orientation.u[i];
                }
            }
        }
        if (offset[0].u[0] || offset[0].u[1] || offset[0].u[2])
        {
            angles.u[0] = -actor->animation->rot[13].vx;
            angles.u[1] = actor->animation->rot[13].vy;
            angles.u[2] = -actor->animation->rot[13].vz;
            angles.u[0] += offset[0].u[0];
            angles.u[1] += offset[0].u[1];
            angles.u[2] += offset[0].u[2];
            frame = actor->animation->parts[13];
            binding = frame->node;
            parent = binding ? binding->parent : NULL;
            frame_set_rotation_yxz(frame, parent ? &parent->world : NULL, &angles);
        }
        if (offset[1].u[0] || offset[1].u[1] || offset[1].u[2] || aiming && mode == 1)
        {
            angles.u[0] = offset[1].u[0] + 113;
            angles.u[1] = offset[1].u[1];
            angles.u[2] = offset[1].u[2];
            frame = actor->animation->parts[9];
            binding = frame->node;
            parent = binding ? binding->parent : NULL;
            return frame_set_rotation_yxz(frame, parent ? &parent->world : NULL, &angles);
        }
        return aiming ? 113 : 1;
    }
    if (aiming)
    {
        SVECTOR rot;
        MATRIX matrix;
        sint16 coeffs[9];
        for (i = 0; i < 4; ++i)
        {
            orientation.u[i] = request->orientation.u[i];
        }
        frame = actor->animation->parts[mode == 1 ? 11 : 8];
        rot.vx = (sint16)(0 - orientation.u[0]);
        rot.vy = (sint16)orientation.u[1];
        rot.vz = (sint16)(0 - orientation.u[2]);
        RotMatrixYXZ(&rot, &matrix);
        for (i = 0; i < 9; ++i)
        {
            coeffs[i] = matrix.m[i / 3][i % 3];
        }
        matrix.m[0][0] = coeffs[1];
        matrix.m[0][1] = (sint16)-coeffs[2];
        matrix.m[0][2] = coeffs[0];
        matrix.m[1][0] = (sint16)-coeffs[4];
        matrix.m[1][1] = coeffs[5];
        matrix.m[1][2] = (sint16)-coeffs[3];
        matrix.m[2][0] = coeffs[7];
        matrix.m[2][1] = (sint16)-coeffs[8];
        matrix.m[2][2] = coeffs[6];
        if (frame->node)
        {
            frame_set_rotation_coefficients(frame, NULL, matrix.m);
        }
        else
        {
            for (i = 0; i < 9; ++i)
            {
                uint32 coeff = (uint16)matrix.m[i / 3][i % 3];
                if (i & 1)
                    coeff = 0 - coeff;
                frame->world.m[i / 3][i % 3] = (sint16)coeff;
            }
        }
    }
    return frame_update_hierarchy(actor->animation->frame);
}

sint32 AnimateProcess(uint8 calculate)
{
    FUNCTION_MARKER(0x8007E314, "SCUS_942.40");
    uint32 idx = 0;
    ACTOR_AIM_REQUEST *request = actor_aim_requests;
    do
    {
        GAME_OBJECT *actor = request->actor;
        uint32 aim_ticks;
        if (!request->active)
            goto next;
        if (request->aim_ticks)
        {
            if (actor->runtime_flags[2] - 1u >= 2)
                goto after_effect;
            if (!(actor->animation->master->flags & 0x400000) || actor->animation->flags[0] & 0x10 || !actor->movement)
                goto after_effect;
            if (request->target_mode == 1 && request->target.kind == AIM_TARGET_ACTOR)
            {
                LOSGetGobjLOSTestPoint(request->target.value.actor, &request->target.value.point.xyz);
                request->target.kind = AIM_TARGET_POINT; /* sf-aim-request-resolved-target-pointer repair */
            }
            if ((uint8)select_pose(request) != 1)
                goto after_effect;
            if (request->solver)
                goto emit;
            if (calculate)
            {
                if (!(request->actor->character_animation->flags[0] & 0x20000))
                {
                    actor_aim_update_pose(request);
                    if (actor->character_animation->mode.kind == 8)
                        actor_grab_edge(request->actor);
                }
                goto after_effect;
            }
        }
        else
        {
            if (actor->character_animation->mode.kind - 5u < 2 || actor->character_animation->mode.kind == 9)
                goto after_effect;
            if (request->solver)
            {
            emit:
                request->calculate = calculate;
                pose(request);
                goto after_effect;
            }
            if (calculate)
            {
                actor_aim_update_pose(request);
                goto after_effect;
            }
        }
    after_effect:
        if (calculate)
            goto next;
        aim_ticks = request->aim_ticks;
        if ((sint32)aim_ticks > 0)
            request->aim_ticks = aim_ticks - 1;
        if ((sint32)request->recoil_ticks > 0)
            request->recoil_ticks -= 1;
        if ((sint32)request->hit_ticks > 0)
            request->hit_ticks -= 1;
        aim_ticks = request->aim_ticks;
        request->recoil = 0;
        request->hit = 0;
        if (!aim_ticks && (!request->solver || !request->recoil_ticks && !request->hit_ticks))
            request->active = 0;
    next:
        ++idx;
        ++request;
    } while (idx < ACTOR_AIM_REQUEST_COUNT);
    return 0;
}

static sint32 aim_wrap_angle(sint32 angle)
{
    if (angle >= 2049)
        return (sint32)((uint32)angle - 4096);
    if (angle < -2048)
        return (sint32)((uint32)angle + 4096);
    return angle;
}

static void actor_aim_update_pose(ACTOR_AIM_REQUEST *request)
{
    FUNCTION_MARKER(0x8007A49C, "SCUS_942.40");
    GAME_OBJECT *actor;
    uint8 aim_enabled;
    CHARACTER_ANIMATION *anim;
    const VEC4 *target;
    ACTOR_MOVEMENT *movement;
    CHARACTER_MOVEMENT *pose;
    ANIMATION *model;
    FRAME *root_frame;
    FRAME **bones;
    FRAME *joint14;
    FRAME *joint13;
    FRAME *joint11;
    FRAME *joint8_initial;
    sint32 root_forward_y;
    sint32 joint13_pitch;
    sint32 joint13_roll;
    sint32 joint11_z;
    sint32 target_pitch_delta;
    sint32 target_pitch_wrap;
    sint32 target_yaw_delta;
    sint32 target_yaw_wrap;
    sint32 target_roll_delta;
    sint32 target_roll_wrap;
    sint32 weighted_yaw;
    sint32 basis_pitch_delta;
    sint32 basis_pitch_wrap;
    sint32 basis_yaw_delta;
    sint32 basis_yaw_wrap;
    sint32 basis_roll_delta;
    sint32 basis_roll_wrap;
    sint32 filter0_pitch;
    sint32 filter0_yaw;
    sint32 recoil_pitch;
    sint32 filter0_roll;
    sint32 hit_forward_y;
    sint32 hit_forward_dot;
    sint32 hit_forward_proj;
    sint32 hit_side_dot;
    sint32 hit_side_proj;
    CHARACTER_ANIMATION *hit_anim;
    sint32 hit_yaw;
    sint32 filter0_pitch_limit;
    sint32 filter0_yaw_limit;
    sint32 target_pitch_limit;
    sint32 target_yaw_limit;
    sint32 pitch_step;
    sint32 yaw_step;
    sint32 filter0_local_pitch;
    sint32 filter0_world_pitch;
    sint32 filter0_wrapped_pitch;
    sint32 filter0_world_yaw;
    sint32 filter0_wrapped_yaw;
    sint32 filter0_world_roll;
    sint32 filter0_wrapped_roll;
    sint32 joint13_yaw;
    sint32 joint14_pitch;
    sint32 joint14_roll;
    sint32 joint13_up_x;
    sint32 joint13_forward_x;
    sint32 joint13_side_y;
    sint32 joint13_forward_y;
    sint32 joint13_up_z;
    sint32 joint13_z;
    sint32 joint13_forward_z;
    sint32 joint0_z;
    sint32 goal_roll_wrap;
    sint32 root_z;
    sint32 root_yaw_delta;
    sint32 root_yaw_wrap;
    sint32 filter1_recoil_pitch;
    sint32 filter1_pitch_limit;
    sint32 filter1_yaw_limit;
    sint32 filter1_target_pitch_limit;
    sint32 filter1_target_yaw_limit;
    sint32 filter1_pitch_step;
    sint32 filter1_yaw_step;
    sint32 filter1_world_pitch;
    bool below_wrap_limit;
    sint32 filter1_wrapped_pitch;
    sint32 filter1_world_yaw;
    sint32 filter1_wrapped_yaw;
    sint32 filter1_world_roll;
    sint32 filter1_wrapped_roll;
    sint32 filter1_pitch;
    sint32 mode1_root_z;
    sint32 mode1_target_z;
    sint32 root_target_pitch;
    sint32 root_target_pitch_wrap;
    sint32 root_target_yaw;
    sint32 root_target_yaw_wrap;
    sint32 root_target_roll;
    sint32 root_target_roll_wrap;
    sint32 mode1_joint11_z;
    sint32 sight_joint11_z;
    sint32 sight_target_z;
    sint32 yaw_product;
    sint32 pitch_bias;
    sint32 pitch_numerator;
    sint32 pitch_offset;
    sint32 pitch_floor;
    sint32 filter2_pitch_limit;
    sint32 filter2_yaw_limit;
    sint32 filter2_target_pitch_limit;
    sint32 filter2_target_yaw_limit;
    sint32 filter2_world_pitch;
    sint32 filter2_wrapped_pitch;
    sint32 filter2_world_yaw;
    sint32 filter2_wrapped_yaw;
    sint32 filter2_world_roll;
    sint32 filter2_wrapped_roll;
    sint32 filter2_pitch;
    sint32 joint11_up_x;
    sint32 joint11_side_y;
    sint32 joint11_forward_y;
    sint32 joint11_up_z;
    sint32 joint11_world_z;
    sint32 joint11_neg_side_x;
    sint32 joint11_neg_side_z;
    sint32 joint9_z;
    sint32 joint_drift_pitch;
    sint32 joint_drift_pitch_wrap;
    sint32 joint_drift_yaw;
    sint32 joint_drift_yaw_wrap;
    sint32 joint_drift_roll;
    sint32 joint_drift_roll_wrap;
    sint32 joint_target_pitch;
    sint32 joint_target_pitch_wrap;
    sint32 joint_target_yaw;
    sint32 joint_target_yaw_wrap;
    sint32 joint_target_roll;
    sint32 joint_target_roll_wrap;
    sint32 anchor_z;
    sint32 filter3_world_pitch;
    sint32 filter3_wrapped_pitch;
    sint32 filter3_world_yaw;
    sint32 filter3_wrapped_yaw;
    sint32 filter3_world_roll;
    sint32 filter3_wrapped_roll;
    sint32 filter3_pitch;
    sint32 filter3_yaw;
    sint32 filter3_w;
    sint32 neg_up_x;
    sint32 neg_up_y;
    sint32 neg_up_z;
    sint32 joint8_z;
    sint32 mode2_pitch_delta;
    sint32 mode2_pitch_wrap;
    sint32 mode2_yaw_delta;
    sint32 mode2_yaw_wrap;
    sint32 mode2_roll_delta;
    sint32 mode2_roll_wrap;
    sint32 continuous_yaw;
    sint32 mode2_pitch_limit;
    sint32 mode2_yaw_limit;
    sint32 mode2_target_pitch_limit;
    sint32 mode2_target_yaw_limit;
    sint32 mode2_world_pitch;
    sint32 mode2_wrapped_pitch;
    sint32 mode2_world_yaw;
    sint32 mode2_wrapped_yaw;
    sint32 mode2_world_roll;
    sint32 mode2_wrapped_roll;
    sint32 mode2_pitch;
    FRAME *joint3;
    sint32 joint3_z;
    sint32 joint8_world_z;
    sint32 mode;
    bool has_target;
    uint8 recoil;
    uint8 hit_enabled;
    FRAME *joint0;
    FRAME *joint9;
    FRAME *joint8;
    bool absolute;
    bool biased;
    VEC3 rot;
    MATRIX root_basis;
    MATRIX joint14_matrix;
    MATRIX reference_matrix;
    MATRIX joint13_world;
    MATRIX joint11_matrix;
    VEC3 pos;
    VEC3 delta;
    VEC4 basis_angles;
    MATRIX correction_matrix;
    MATRIX matrix;
    MATRIX joint13_matrix;
    VEC3 root_forward;
    VEC3 reference_side;
    VEC3 filter0;
    SVECTOR joint13_rot;
    VEC3 reference_forward;
    VEC3 joint13_forward;
    VEC3 filter1;
    VEC3 hit_euler;
    VEC3 basis_side;
    VEC3 joint13_up;
    VEC3 filter1_goal;
    VEC3 hit_forward;
    VEC3 basis_forward;
    VEC3 joint13_axis;
    VEC3 basis_drift;
    VEC3 hit_side;
    MATRIX joint14_rotation;
    SVECTOR correction_rot;
    SVECTOR joint14_rot;
    VEC3 matrix_up, root_pos;
    SVECTOR joint0_rot;
    MATRIX hit_matrix;
    SVECTOR pose_rot;
    SVECTOR hit_rot;
    sint32 hit_proj[2];
    sint32 target_range;
    sint32 joint0_range;
    sint32 reach;
    sint32 gap;
    VEC3 aim;
    VEC3 step;
    VEC4 root_angles;
    VEC3 joint11_angles;
    VEC3 bias;
    VEC3 correction;
    VEC4 target_offset;
    VEC3 reference_up;
    VEC4 desired;
    VEC3 up;
    VEC3 side;
    VEC3 lag;
    VEC4 impact;
    VEC3 forward;
    VEC3 relative_aim;
    VEC4 saved_angles;
    VEC4 filtered;
    VEC3 goal;
    VEC3 drift;
    VEC3 shifted;
    VEC3 tilt;
    VEC3 look;
    VEC3 extension;
    VEC3 sight;
    VEC3 tracked;
    VEC3 origin;
    VEC3 endpoint;
    VEC3 anchor;
    VEC4 angles;
    ((uint8 *)&root_basis)[18] = 0;
    ((uint8 *)&root_basis)[19] = 0;
    ((uint8 *)&joint14_matrix)[18] = 0;
    ((uint8 *)&joint14_matrix)[19] = 0;
    ((uint8 *)&joint13_matrix)[18] = 0;
    ((uint8 *)&joint13_matrix)[19] = 0;
    ((uint8 *)&correction_matrix)[18] = 0;
    ((uint8 *)&correction_matrix)[19] = 0;
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    ((uint8 *)&joint14_rotation)[18] = 0;
    ((uint8 *)&joint14_rotation)[19] = 0;
    root_angles.v[3] = 0;
    basis_angles.v[3] = 0;
    biased = 0;
    has_target = request->aim_ticks != 0;
    mode = request->pose_mode;
    actor = request->actor;
    aim_enabled = request->pose_enabled;
    anim = actor->character_animation;
    target = &request->target.value.point;
    recoil = request->recoil;
    hit_enabled = request->hit;
    if (anim->mode.kind == 1)
        biased = (anim->flags[0] & 8) != 0;
    static const VEC4 neutral = {
        .v = {0, 0, 0, 0}
    };
    target_offset.v[0] = neutral.v[0];
    target_offset.v[1] = neutral.v[1];
    target_offset.v[2] = neutral.v[2];
    target_offset.v[3] = neutral.v[3];
    if (actor)
    {
        movement = actor->movement;
        if (movement)
        {
            pose = movement->character;
            if (pose)
            {
                frame_update_hierarchy(actor->animation->frame);
                model = actor->animation;
                root_frame = model->frame;
                bones = model->parts;
                joint0 = bones[0];
                joint14 = bones[14];
                joint13 = bones[13];
                joint9 = bones[9];
                joint11 = bones[11];
                joint8_initial = bones[8];
                root_basis.m[0][0] = (sint16)((uint16)root_frame->world.m[0][0]);
                joint8 = joint8_initial;
                root_basis.m[0][1] = (sint32)(0 - (uint32)((uint16)root_frame->world.m[0][1]));
                root_basis.m[0][2] = (uint16)root_frame->world.m[0][2];
                root_basis.m[1][0] = (sint32)(0 - (uint32)((uint16)root_frame->world.m[1][0]));
                root_basis.m[1][1] = (uint16)root_frame->world.m[1][1];
                root_forward_y = 0 - (uint32)((uint16)root_frame->world.m[1][2]);
                root_basis.m[1][2] = root_forward_y;
                root_basis.m[2][0] = (uint16)root_frame->world.m[2][0];
                root_basis.m[2][1] = (sint32)(0 - (uint32)((uint16)root_frame->world.m[2][1]));
                root_basis.m[2][2] = (uint16)root_frame->world.m[2][2];
                root_basis.t[0] = (uint32)root_frame->world.t[0];
                root_basis.t[1] = 0 - ((uint32)root_frame->world.t[1]);
                root_basis.t[2] = (uint32)root_frame->world.t[2];
                root_forward.v[0] = root_basis.m[0][2];
                root_forward.v[1] = (sint16)root_forward_y;
                root_forward.v[2] = root_basis.m[2][2];
                root_angles.v[1] = ratan2(root_basis.m[0][2], root_basis.m[2][2]);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&root_forward, &root_angles.v[0]);
                root_angles.v[2] = 0;
                joint13_pitch = actor->animation->rot[13].vx;
                rot.v[0] = 0 - (uint32)joint13_pitch;
                rot.v[1] = actor->animation->rot[13].vy;
                joint13_roll = actor->animation->rot[13].vz;
                joint13_rot.vx = joint13_pitch;
                joint13_rot.vy = rot.v[1];
                rot.v[2] = 0 - (uint32)joint13_roll;
                joint13_rot.vz = joint13_roll;
                RotMatrixYXZ(&joint13_rot, &joint13_matrix);
                joint13_matrix.m[0][1] = (sint32)(0 - (uint32)joint13_matrix.m[0][1]);
                joint13_matrix.m[1][0] = (sint32)(0 - (uint32)joint13_matrix.m[1][0]);
                joint13_matrix.m[1][2] = (sint32)(0 - (uint32)joint13_matrix.m[1][2]);
                joint13_matrix.m[2][1] = (sint32)(0 - (uint32)joint13_matrix.m[2][1]);
                if (game_update_clock != pose->aim_stamp[0] + 1)
                {
                    pose->aim_filter[0] = root_angles;
                }
                if (game_update_clock != pose->aim_stamp[1] + 1)
                {
                    pose->aim_filter[1] = root_angles;
                }
                if (game_update_clock != pose->aim_stamp[2] + 1)
                {
                    pose->aim_filter[2] = root_angles;
                    pose->aim_filter[3] = root_angles;
                }
                absolute = 0;
                if (aim_enabled && mode != 2)
                    absolute = mode == 2;
                joint14_matrix.m[0][0] = (uint16)joint14->world.m[0][0];
                joint14_matrix.m[0][1] = (sint32)(0 - (uint32)((uint16)joint14->world.m[0][1]));
                joint14_matrix.m[0][2] = (uint16)joint14->world.m[0][2];
                joint14_matrix.m[1][0] = (sint32)(0 - (uint32)((uint16)joint14->world.m[1][0]));
                joint14_matrix.m[1][1] = (uint16)joint14->world.m[1][1];
                joint14_matrix.m[1][2] = (sint32)(0 - (uint32)((uint16)joint14->world.m[1][2]));
                joint14_matrix.m[2][0] = (uint16)joint14->world.m[2][0];
                joint14_matrix.m[2][1] = (sint32)(0 - (uint32)((uint16)joint14->world.m[2][1]));
                joint14_matrix.m[2][2] = (uint16)joint14->world.m[2][2];
                joint14_matrix.t[0] = (uint32)joint14->world.t[0];
                joint14_matrix.t[1] = 0 - ((uint32)joint14->world.t[1]);
                joint14_matrix.t[2] = (uint32)joint14->world.t[2];
                MulMatrix0(&joint14_matrix, &joint13_matrix, &reference_matrix);
                joint14_matrix.m[0][0] = (sint32)(0 - (uint32)joint14_matrix.m[0][0]);
                joint14_matrix.m[1][0] = (sint32)(0 - (uint32)joint14_matrix.m[1][0]);
                joint14_matrix.m[2][0] = (sint32)(0 - (uint32)joint14_matrix.m[2][0]);
                joint14_matrix.m[0][2] = (sint32)(0 - (uint32)joint14_matrix.m[0][2]);
                joint14_matrix.m[1][2] = (sint32)(0 - (uint32)joint14_matrix.m[1][2]);
                joint14_matrix.m[2][2] = (sint32)(0 - (uint32)joint14_matrix.m[2][2]);
                reference_side.v[0] = 0 - (uint32)reference_matrix.m[0][0];
                reference_matrix.m[0][0] = (sint32)(0 - (uint32)reference_matrix.m[0][0]);
                reference_up.v[0] = reference_matrix.m[0][1];
                reference_up.v[1] = reference_matrix.m[1][1];
                reference_up.v[2] = reference_matrix.m[2][1];
                reference_side.v[1] = 0 - (uint32)reference_matrix.m[1][0];
                reference_side.v[2] = 0 - (uint32)reference_matrix.m[2][0];
                reference_forward.v[0] = 0 - (uint32)reference_matrix.m[0][2];
                reference_forward.v[1] = 0 - (uint32)reference_matrix.m[1][2];
                reference_forward.v[2] = 0 - (uint32)reference_matrix.m[2][2];
                reference_matrix.m[1][0] = (sint32)(0 - (uint32)reference_matrix.m[1][0]);
                reference_matrix.m[2][0] = (sint32)(0 - (uint32)reference_matrix.m[2][0]);
                reference_matrix.m[0][2] = (sint32)(0 - (uint32)reference_matrix.m[0][2]);
                reference_matrix.m[1][2] = (sint32)(0 - (uint32)reference_matrix.m[1][2]);
                reference_matrix.m[2][2] = (sint32)(0 - (uint32)reference_matrix.m[2][2]);
                pose->aim_stamp[0] = game_update_clock;
                basis_side.v[0] = reference_matrix.m[0][0];
                basis_side.v[1] = reference_matrix.m[1][0];
                basis_side.v[2] = reference_matrix.m[2][0];
                up.v[0] = reference_matrix.m[0][1];
                up.v[1] = reference_matrix.m[1][1];
                up.v[2] = reference_matrix.m[2][1];
                basis_forward.v[0] = reference_matrix.m[0][2];
                basis_forward.v[1] = reference_matrix.m[1][2];
                basis_forward.v[2] = reference_matrix.m[2][2];
                basis_angles.v[1] = ratan2(reference_matrix.m[0][2], reference_matrix.m[2][2]);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&basis_forward, &basis_angles.v[0]);
                basis_angles.v[2] = 0;
                unorient(&basis_side, &basis_angles.xyz, &basis_side);
                basis_angles.v[2] = ratan2(basis_side.v[1], basis_side.v[0]);
                pos.v[0] = (uint32)joint11->world.t[0];
                pos.v[1] = (uint32)joint11->world.t[1];
                joint11_z = (uint32)joint11->world.t[2];
                pos.v[1] = 0 - (uint32)pos.v[1];
                pos.v[2] = joint11_z;
                delta.v[0] = target->u[0] - pos.v[0];
                delta.v[1] = request->target.value.point.u[1] - pos.v[1];
                delta.v[2] = request->target.value.point.u[2] - joint11_z;
                aim.v[1] = ratan2(delta.v[0], delta.v[2]);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &aim.v[0]);
                aim.v[2] = 0;
                aim.v[0] = 0;
                filter0.v[0] = pose->aim_filter[0].u[0] - root_angles.v[0];
                filter0.v[0] = aim_wrap_angle(filter0.v[0]);
                filter0.v[1] = pose->aim_filter[0].u[1] - root_angles.v[1];
                filter0.v[1] = aim_wrap_angle(filter0.v[1]);
                filter0.v[2] = pose->aim_filter[0].u[2] - root_angles.v[2];
                filter0.v[2] = aim_wrap_angle(filter0.v[2]);
                target_pitch_delta = (uint32)aim.v[0] - (uint32)root_angles.v[0];
                desired.v[0] = (uint32)aim.v[0] - (uint32)root_angles.v[0];
                if (((sint32)((uint32)aim.v[0] - (uint32)root_angles.v[0])) < 2049)
                {
                    target_pitch_wrap = (uint32)target_pitch_delta + (uint32)4096;
                    if (target_pitch_delta >= ((sint32)(0 - (uint32)2048)))
                        goto target_yaw;
                }
                else
                {
                    target_pitch_wrap = (uint32)target_pitch_delta - (uint32)4096;
                }
                desired.v[0] = target_pitch_wrap;
            target_yaw:
                target_yaw_delta = (uint32)aim.v[1] - (uint32)root_angles.v[1];
                desired.v[1] = (uint32)aim.v[1] - (uint32)root_angles.v[1];
                if (((sint32)((uint32)aim.v[1] - (uint32)root_angles.v[1])) < 2049)
                {
                    target_yaw_wrap = (uint32)target_yaw_delta + (uint32)4096;
                    if (target_yaw_delta >= ((sint32)(0 - (uint32)2048)))
                        goto target_roll;
                }
                else
                {
                    target_yaw_wrap = (uint32)target_yaw_delta - (uint32)4096;
                }
                desired.v[1] = target_yaw_wrap;
            target_roll:
                target_roll_delta = (uint32)aim.v[2] - (uint32)root_angles.v[2];
                desired.v[2] = (uint32)aim.v[2] - (uint32)root_angles.v[2];
                if (((sint32)((uint32)aim.v[2] - (uint32)root_angles.v[2])) < 2049)
                {
                    target_roll_wrap = (uint32)target_roll_delta + (uint32)4096;
                    if (target_roll_delta >= ((sint32)(0 - (uint32)2048)))
                    {
                    weight_target:
                        if (aim_enabled && has_target)
                        {
                            if (biased)
                            {
                                if (desired.v[1] < 0)
                                {
                                    weighted_yaw = (uint32)desired.v[1] + (uint32)739;
                                    if (((sint32)((uint32)desired.v[1] + (uint32)739)) > 0)
                                        weighted_yaw = 0;
                                }
                                else
                                {
                                    weighted_yaw = (uint32)desired.v[1] - (uint32)739;
                                    if (((sint32)((uint32)desired.v[1] - (uint32)739)) < 0)
                                        weighted_yaw = 0;
                                }
                                goto store_target_yaw;
                            }
                            if (mode != 1)
                                goto capture_target;
                            if (desired.v[1] > 0)
                            {
                                weighted_yaw = desired.v[1] / 3;
                            store_target_yaw:
                                desired.v[1] = weighted_yaw;
                                goto capture_target;
                            }
                            if (desired.v[1] < 0)
                                desired.v[1] = ((sint32)((uint32)120 * (uint32)desired.v[1])) / 180;
                        }
                    capture_target:
                        target_offset.v[0] = desired.v[0];
                        target_offset.v[1] = desired.v[1];
                        target_offset.v[2] = desired.v[2];
                        basis_pitch_delta = (uint32)basis_angles.v[0] - (uint32)root_angles.v[0];
                        bias.v[0] = (uint32)basis_angles.v[0] - (uint32)root_angles.v[0];
                        if (((sint32)((uint32)basis_angles.v[0] - (uint32)root_angles.v[0])) < 2049)
                        {
                            basis_pitch_wrap = (uint32)basis_pitch_delta + (uint32)4096;
                            if (basis_pitch_delta >= ((sint32)(0 - (uint32)2048)))
                                goto basis_yaw;
                        }
                        else
                        {
                            basis_pitch_wrap = (uint32)basis_pitch_delta - (uint32)4096;
                        }
                        bias.v[0] = basis_pitch_wrap;
                    basis_yaw:
                        basis_yaw_delta = (uint32)basis_angles.v[1] - (uint32)root_angles.v[1];
                        bias.v[1] = (uint32)basis_angles.v[1] - (uint32)root_angles.v[1];
                        if (((sint32)((uint32)basis_angles.v[1] - (uint32)root_angles.v[1])) < 2049)
                        {
                            basis_yaw_wrap = (uint32)basis_yaw_delta + (uint32)4096;
                            if (basis_yaw_delta >= ((sint32)(0 - (uint32)2048)))
                                goto basis_roll;
                        }
                        else
                        {
                            basis_yaw_wrap = (uint32)basis_yaw_delta - (uint32)4096;
                        }
                        bias.v[1] = basis_yaw_wrap;
                    basis_roll:
                        basis_roll_delta = (uint32)basis_angles.v[2] - (uint32)root_angles.v[2];
                        bias.v[2] = (uint32)basis_angles.v[2] - (uint32)root_angles.v[2];
                        if (((sint32)((uint32)basis_angles.v[2] - (uint32)root_angles.v[2])) < 2049)
                        {
                            basis_roll_wrap = (uint32)basis_roll_delta + (uint32)4096;
                            if (basis_roll_delta >= ((sint32)(0 - (uint32)2048)))
                                goto blend_filter0;
                        }
                        else
                        {
                            basis_roll_wrap = (uint32)basis_roll_delta - (uint32)4096;
                        }
                        bias.v[2] = basis_roll_wrap;
                    blend_filter0:
                        filter0_pitch = (uint32)filter0.v[0] + (uint32)bias.v[0];
                        filter0_yaw = (uint32)filter0.v[1] + (uint32)bias.v[1];
                        filter0.v[0] = (uint32)filter0.v[0] + (uint32)bias.v[0];
                        filter0.v[1] = (uint32)filter0.v[1] + (uint32)bias.v[1];
                        filter0.v[2] = (uint32)filter0.v[2] + (uint32)bias.v[2];
                        desired.v[0] = (uint32)desired.v[0] + (uint32)bias.v[0];
                        desired.v[1] = (uint32)desired.v[1] + (uint32)bias.v[1];
                        desired.v[2] = (uint32)desired.v[2] + (uint32)bias.v[2];
                        if (recoil)
                        {
                            recoil_pitch = (uint32)filter0_pitch - (uint32)56;
                            if (mode == 2)
                                recoil_pitch = (uint32)filter0_pitch - (uint32)64;
                            filter0.v[0] = recoil_pitch;
                            filter0.v[1] = (uint32)filter0_yaw + (uint32)99;
                        }
                        if (!aim_enabled || !has_target)
                        {
                            desired.v[0] = bias.v[0];
                            desired.v[1] = bias.v[1];
                            desired.v[2] = bias.v[2];
                            desired.v[3] = 0;
                        }
                        if (!hit_enabled)
                        {
                        clamp_filter0:
                            filter0_pitch_limit = 0 - (uint32)682;
                            if (filter0.v[0] < ((sint32)(0 - (uint32)682)) || (filter0_pitch_limit = 682, filter0.v[0] >= 683))
                                filter0.v[0] = filter0_pitch_limit;
                            filter0_yaw_limit = 0 - (uint32)625;
                            if (filter0.v[1] < ((sint32)(0 - (uint32)625)) || (filter0_yaw_limit = 625, filter0.v[1] >= 626))
                                filter0.v[1] = filter0_yaw_limit;
                            target_pitch_limit = 0 - (uint32)682;
                            if (desired.v[0] < ((sint32)(0 - (uint32)682)) || (target_pitch_limit = 682, desired.v[0] >= 683))
                                desired.v[0] = target_pitch_limit;
                            target_yaw_limit = 0 - (uint32)625;
                            if (desired.v[1] < ((sint32)(0 - (uint32)625)) || (target_yaw_limit = 625, desired.v[1] >= 626))
                                desired.v[1] = target_yaw_limit;
                            step.v[0] = (uint32)desired.v[0] - (uint32)filter0.v[0];
                            step.v[1] = (uint32)desired.v[1] - (uint32)filter0.v[1];
                            step.v[2] = (uint32)desired.v[2] - (uint32)filter0.v[2];
                            if (((sint32)((uint32)desired.v[0] - (uint32)filter0.v[0])) < 0)
                                pitch_step = 0 - (uint32)(((sint32)((uint32)filter0.v[0] - (uint32)desired.v[0])) >> 2);
                            else
                                pitch_step = ((sint32)((uint32)desired.v[0] - (uint32)filter0.v[0])) >> 2;
                            step.v[0] = pitch_step;
                            if (step.v[1] < 0)
                                yaw_step = 0 - (uint32)(((sint32)(0 - (uint32)step.v[1])) >> 2);
                            else
                                yaw_step = step.v[1] >> 2;
                            step.v[1] = yaw_step;
                            filter0.v[1] = (uint32)filter0.v[1] + (uint32)yaw_step;
                            filter0.v[0] = (uint32)filter0.v[0] + (uint32)step.v[0];
                            filter0.v[2] = (uint32)filter0.v[2] + (uint32)step.v[2];
                            pose->aim_filter[0].u[0] = (sint32)((uint32)filter0.v[0] - (uint32)bias.v[0]);
                            pose->aim_filter[0].u[1] = (sint32)((uint32)filter0.v[1] - (uint32)bias.v[1]);
                            filter0_local_pitch = pose->aim_filter[0].u[0];
                            pose->aim_filter[0].u[2] = (sint32)((uint32)filter0.v[2] - (uint32)bias.v[2]);
                            filter0_world_pitch = (uint32)filter0_local_pitch + (uint32)root_angles.v[0];
                            pose->aim_filter[0].u[0] = filter0_world_pitch;
                            if (filter0_world_pitch < 2049)
                            {
                                filter0_wrapped_pitch = (uint32)filter0_world_pitch + (uint32)4096;
                                if (filter0_world_pitch >= ((sint32)(0 - (uint32)2048)))
                                    goto filter0_yaw_ready;
                            }
                            else
                            {
                                filter0_wrapped_pitch = (uint32)filter0_world_pitch - (uint32)4096;
                            }
                            pose->aim_filter[0].u[0] = filter0_wrapped_pitch;
                        filter0_yaw_ready:
                            filter0_world_yaw = pose->aim_filter[0].u[1] + root_angles.v[1];
                            pose->aim_filter[0].u[1] = filter0_world_yaw;
                            if (filter0_world_yaw < 2049)
                            {
                                filter0_wrapped_yaw = (uint32)filter0_world_yaw + (uint32)4096;
                                if (filter0_world_yaw >= ((sint32)(0 - (uint32)2048)))
                                    goto filter0_roll_ready;
                            }
                            else
                            {
                                filter0_wrapped_yaw = (uint32)filter0_world_yaw - (uint32)4096;
                            }
                            pose->aim_filter[0].u[1] = filter0_wrapped_yaw;
                        filter0_roll_ready:
                            filter0_world_roll = pose->aim_filter[0].u[2] + root_angles.v[2];
                            pose->aim_filter[0].u[2] = filter0_world_roll;
                            if (filter0_world_roll < 2049)
                            {
                                filter0_wrapped_roll = (uint32)filter0_world_roll + (uint32)4096;
                                if (filter0_world_roll >= ((sint32)(0 - (uint32)2048)))
                                    goto rotate_joint13;
                            }
                            else
                            {
                                filter0_wrapped_roll = (uint32)filter0_world_roll - (uint32)4096;
                            }
                            pose->aim_filter[0].u[2] = filter0_wrapped_roll;
                        rotate_joint13:
                            pose->aim_filter[0].u[2] = 0;
                            correction.v[2] = 0;
                            joint13_yaw = (uint32)filter0.v[1] - (uint32)bias.v[1];
                            correction.v[0] = (uint32)filter0.v[0] - (uint32)bias.v[0];
                            correction.v[1] = (uint32)filter0.v[1] - (uint32)bias.v[1];
                            correction_rot.vx = (sint32)((uint32)bias.v[0] - (uint32)filter0.v[0]);
                            if (absolute)
                            {
                                correction_rot.vz = 0;
                                correction.v[1] = (uint32)joint13_yaw + (uint32)root_angles.v[1];
                                correction_rot.vy = (sint32)((uint32)joint13_yaw + (uint32)root_angles.v[1]);
                                RotMatrixYXZ(&correction_rot, &matrix);
                                matrix.m[0][1] = (sint32)(0 - (uint32)matrix.m[0][1]);
                                matrix.m[1][0] = (sint32)(0 - (uint32)matrix.m[1][0]);
                                matrix.m[1][2] = (sint32)(0 - (uint32)matrix.m[1][2]);
                                matrix.m[2][1] = (sint32)(0 - (uint32)matrix.m[2][1]);
                            }
                            else
                            {
                                correction_rot.vy = (sint32)((uint32)filter0.v[1] - (uint32)bias.v[1]);
                                correction_rot.vz = 0;
                                RotMatrixYXZ(&correction_rot, &correction_matrix);
                                correction_matrix.m[0][1] = (sint32)(0 - (uint32)correction_matrix.m[0][1]);
                                correction_matrix.m[1][0] = (sint32)(0 - (uint32)correction_matrix.m[1][0]);
                                correction_matrix.m[1][2] = (sint32)(0 - (uint32)correction_matrix.m[1][2]);
                                correction_matrix.m[2][1] = (sint32)(0 - (uint32)correction_matrix.m[2][1]);
                                MulMatrix0(&root_basis, &correction_matrix, &matrix);
                            }
                            joint14_pitch = actor->animation->rot[14].vx;
                            rot.v[0] = 0 - (uint32)joint14_pitch;
                            rot.v[1] = actor->animation->rot[14].vy;
                            joint14_roll = actor->animation->rot[14].vz;
                            joint14_rot.vx = joint14_pitch;
                            joint14_rot.vy = rot.v[1];
                            rot.v[2] = 0 - (uint32)joint14_roll;
                            joint14_rot.vz = joint14_roll;
                            RotMatrixYXZ(&joint14_rot, &joint14_rotation);
                            joint14_rotation.m[0][1] = (sint16)(0 - (uint32)(uint16)joint14_rotation.m[0][1]);
                            joint14_rotation.m[1][0] = (sint16)(0 - (uint32)(uint16)joint14_rotation.m[1][0]);
                            joint14_rotation.m[1][2] = (sint16)(0 - (uint32)(uint16)joint14_rotation.m[1][2]);
                            joint14_rotation.m[2][1] = (sint32)(0 - (uint32)joint14_rotation.m[2][1]);
                            MulMatrix0(&matrix, &joint14_rotation, &matrix);
                            MulMatrix0(&matrix, &joint13_matrix, &matrix);
                            matrix_up.v[0] = matrix.m[0][1];
                            matrix_up.v[1] = matrix.m[1][1];
                            matrix_up.v[2] = matrix.m[2][1];
                            side.v[0] = matrix.m[0][0];
                            side.v[1] = matrix.m[1][0];
                            side.v[2] = matrix.m[2][0];
                            forward.v[0] = matrix.m[0][2];
                            forward.v[1] = matrix.m[1][2];
                            forward.v[2] = matrix.m[2][2];
                            frame_set_rotation_coefficients(joint13, NULL, matrix.m);
                            matrix_up.v[0] = matrix.m[0][1];
                            matrix_up.v[1] = matrix.m[1][1];
                            matrix_up.v[2] = matrix.m[2][1];
                            side.v[0] = 0 - (uint32)matrix.m[0][0];
                            side.v[1] = 0 - (uint32)matrix.m[1][0];
                            side.v[2] = 0 - (uint32)matrix.m[2][0];
                            forward.v[0] = 0 - (uint32)matrix.m[0][2];
                            forward.v[1] = 0 - (uint32)matrix.m[1][2];
                            forward.v[2] = 0 - (uint32)matrix.m[2][2];
                            matrix.m[0][0] = (sint32)(0 - (uint32)matrix.m[0][0]);
                            matrix.m[1][0] = (sint32)(0 - (uint32)matrix.m[1][0]);
                            matrix.m[2][0] = (sint32)(0 - (uint32)matrix.m[2][0]);
                            matrix.m[0][2] = (sint32)(0 - (uint32)matrix.m[0][2]);
                            matrix.m[1][2] = (sint32)(0 - (uint32)matrix.m[1][2]);
                            matrix.m[2][2] = (sint32)(0 - (uint32)matrix.m[2][2]);
                            frame_update_node(joint13);
                            joint13_world.m[0][0] = (uint16)joint13->world.m[0][0];
                            joint13_up_x = 0 - (uint32)((uint16)joint13->world.m[0][1]);
                            joint13_world.m[0][1] = joint13_up_x;
                            joint13_world.m[0][2] = (uint16)joint13->world.m[0][2];
                            joint13_forward_x = (sint16) - ((uint16)joint13_world.m[0][2]);
                            joint13_side_y = 0 - (uint32)((uint16)joint13->world.m[1][0]);
                            joint13_world.m[1][0] = joint13_side_y;
                            joint13_world.m[1][1] = (uint16)joint13->world.m[1][1];
                            joint13_forward_y = 0 - (uint32)((uint16)joint13->world.m[1][2]);
                            joint13_world.m[1][2] = joint13_forward_y;
                            joint13_world.m[2][0] = (uint16)joint13->world.m[2][0];
                            joint13_up_z = 0 - (uint32)((uint16)joint13->world.m[2][1]);
                            joint13_world.m[2][1] = joint13_up_z;
                            joint13_world.m[2][2] = (uint16)joint13->world.m[2][2];
                            joint13_world.t[0] = (uint32)joint13->world.t[0];
                            joint13_world.t[1] = 0 - ((uint32)joint13->world.t[1]);
                            joint13_z = (uint32)joint13->world.t[2];
                            joint13_forward_z = (sint16) - ((uint16)joint13_world.m[2][2]);
                            joint13_up.v[0] = (sint16)joint13_up_x;
                            joint13_up.v[1] = joint13_world.m[1][1];
                            joint13_up.v[2] = (sint16)joint13_up_z;
                            joint13_world.t[2] = joint13_z;
                            joint13_axis.v[1] = (sint16) - ((uint16)joint13_forward_y);
                            joint13_world.m[1][2] = (sint32)(0 - (uint32)((sint16)joint13_forward_y));
                            joint13_axis.v[0] = joint13_forward_x;
                            joint13_axis.v[2] = joint13_forward_z;
                            joint13_world.m[0][0] = (sint32)(0 - (uint32)joint13_world.m[0][0]);
                            joint13_world.m[1][0] = (sint32)(0 - (uint32)((sint16)joint13_side_y));
                            joint13_world.m[2][0] = (sint32)(0 - (uint32)joint13_world.m[2][0]);
                            joint13_world.m[0][1] = joint13_up_x;
                            joint13_world.m[2][1] = joint13_up_z;
                            joint13_world.m[0][2] = (sint32)(0 - (uint32)joint13_world.m[0][2]);
                            joint13_world.m[2][2] = (sint32)(0 - (uint32)joint13_world.m[2][2]);
                            joint13_forward.v[0] = joint13_forward_x;
                            joint13_forward.v[1] = joint13_axis.v[1];
                            joint13_forward.v[2] = joint13_forward_z;
                            basis_angles.v[1] = ratan2(joint13_forward_x, joint13_forward_z);
                            EGSGeometryINT_VectorGetAngleFromXZPlane(&joint13_forward, &basis_angles.v[0]);
                            basis_angles.v[2] = 0;
                            if (!has_target)
                                goto publish_pose;
                            pose->aim_stamp[1] = game_update_clock;
                            frame_update_node(joint0);
                            pos.v[0] = (uint32)joint0->world.t[0];
                            pos.v[1] = (uint32)joint0->world.t[1];
                            joint0_z = (uint32)joint0->world.t[2];
                            pos.v[1] = 0 - (uint32)pos.v[1];
                            pos.v[2] = joint0_z;
                            delta.v[0] = target->u[0] - pos.v[0];
                            delta.v[1] = request->target.value.point.u[1] - pos.v[1];
                            delta.v[2] = request->target.value.point.u[2] - joint0_z;
                            aim.v[1] = ratan2(delta.v[0], delta.v[2]);
                            EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &aim.v[0]);
                            aim.v[2] = 0;
                            basis_drift.v[0] = basis_angles.v[0] - pose->aim_pose[1].u[0];
                            basis_drift.v[0] = aim_wrap_angle(basis_drift.v[0]);
                            basis_drift.v[1] = basis_angles.v[1] - pose->aim_pose[1].u[1];
                            basis_drift.v[1] = aim_wrap_angle(basis_drift.v[1]);
                            basis_drift.v[2] = basis_angles.v[2] - pose->aim_pose[1].u[2];
                            basis_drift.v[2] = aim_wrap_angle(basis_drift.v[2]);
                            filter1.v[0] = pose->aim_filter[1].u[0] - pose->aim_pose[1].u[0];
                            filter1.v[0] = aim_wrap_angle(filter1.v[0]);
                            filter1.v[1] = pose->aim_filter[1].u[1] - pose->aim_pose[1].u[1];
                            filter1.v[1] = aim_wrap_angle(filter1.v[1]);
                            filter1.v[2] = pose->aim_filter[1].u[2] - pose->aim_pose[1].u[2];
                            filter1.v[2] = aim_wrap_angle(filter1.v[2]);
                            filter1.v[0] = (uint32)filter1.v[0] - (uint32)basis_drift.v[0];
                            filter1.v[2] = (uint32)filter1.v[2] - (uint32)basis_drift.v[2];
                            filter1.v[1] = (uint32)filter1.v[1] - (uint32)basis_drift.v[1];
                            lag.v[0] = basis_angles.v[0] - pose->aim_filter[0].u[0];
                            lag.v[0] = aim_wrap_angle(lag.v[0]);
                            lag.v[1] = basis_angles.v[1] - pose->aim_filter[0].u[1];
                            lag.v[1] = aim_wrap_angle(lag.v[1]);
                            lag.v[2] = basis_angles.v[2] - pose->aim_filter[0].u[2];
                            lag.v[2] = aim_wrap_angle(lag.v[2]);
                            filter1_goal.v[0] = aim.v[0] - pose->aim_filter[0].u[0];
                            filter1_goal.v[0] = aim_wrap_angle(filter1_goal.v[0]);
                            filter1_goal.v[1] = aim.v[1] - pose->aim_filter[0].u[1];
                            filter1_goal.v[1] = aim_wrap_angle(filter1_goal.v[1]);
                            filter1_goal.v[2] = aim.v[2] - pose->aim_filter[0].u[2];
                            if (filter1_goal.v[2] < 2049)
                            {
                                goal_roll_wrap = (uint32)filter1_goal.v[2] + (uint32)4096;
                                if (filter1_goal.v[2] >= ((sint32)(0 - (uint32)2048)))
                                {
                                aim_joint0:
                                    filter1_goal.v[0] = (uint32)filter1_goal.v[0] - (uint32)lag.v[0];
                                    filter1_goal.v[1] = (uint32)filter1_goal.v[1] - (uint32)lag.v[1];
                                    filter1_goal.v[2] = (uint32)filter1_goal.v[2] - (uint32)lag.v[2];
                                    if (absolute && basis_angles.v[0] > 0)
                                    {
                                        root_pos.v[0] = (uint32)root_frame->world.t[0];
                                        root_pos.v[1] = (uint32)root_frame->world.t[1];
                                        root_z = (uint32)root_frame->world.t[2];
                                        root_pos.v[1] = 0 - (uint32)root_pos.v[1];
                                        root_pos.v[2] = root_z;
                                        EGSGeometryINT_GetXZDistancePoint2Point(&root_pos, &request->target.value.point.xyz, &target_range);
                                        EGSGeometryINT_GetXZDistancePoint2Point(&root_pos, &pos, &joint0_range);
                                        if (target_range < ((sint32)((uint32)joint0_range + (uint32)32)))
                                        {
                                            filter1_goal.v[0] = 0;
                                            filter1_goal.v[2] = 0;
                                            root_yaw_delta = (uint32)root_angles.v[1] - (uint32)basis_angles.v[1];
                                            filter1_goal.v[1] = (uint32)root_angles.v[1] - (uint32)basis_angles.v[1];
                                            if (((sint32)((uint32)root_angles.v[1] - (uint32)basis_angles.v[1])) >= 2049)
                                            {
                                                root_yaw_wrap = (uint32)root_yaw_delta - (uint32)4096;
                                            store_root_yaw:
                                                filter1_goal.v[1] = root_yaw_wrap;
                                                goto clamp_filter1;
                                            }
                                            root_yaw_wrap = (uint32)root_yaw_delta + (uint32)4096;
                                            if (root_yaw_delta < ((sint32)(0 - (uint32)2048)))
                                                goto store_root_yaw;
                                        }
                                    }
                                clamp_filter1:
                                    if (!request->adaptive_pitch && request->pose_mode)
                                        filter1.v[0] = (uint32)filter1.v[0] + (uint32)56;
                                    if (recoil)
                                    {
                                        if (mode == 2)
                                            filter1_recoil_pitch = (uint32)filter1.v[0] + (uint32)64;
                                        else
                                            filter1_recoil_pitch = (uint32)filter1.v[0] + (uint32)28;
                                        filter1.v[0] = filter1_recoil_pitch;
                                        filter1.v[1] = (uint32)filter1.v[1] + (uint32)49;
                                    }
                                    filter1_pitch_limit = 0 - (uint32)682;
                                    if (filter1.v[0] < ((sint32)(0 - (uint32)682)) || (filter1_pitch_limit = 682, filter1.v[0] >= 683))
                                        filter1.v[0] = filter1_pitch_limit;
                                    filter1_yaw_limit = 0 - (uint32)796;
                                    if (filter1.v[1] < ((sint32)(0 - (uint32)796)) || (filter1_yaw_limit = 796, filter1.v[1] >= 797))
                                        filter1.v[1] = filter1_yaw_limit;
                                    filter1_target_pitch_limit = 0 - (uint32)682;
                                    if (filter1_goal.v[0] < ((sint32)(0 - (uint32)682)) || (filter1_target_pitch_limit = 682, filter1_goal.v[0] >= 683))
                                        filter1_goal.v[0] = filter1_target_pitch_limit;
                                    filter1_target_yaw_limit = 0 - (uint32)796;
                                    if (filter1_goal.v[1] < ((sint32)(0 - (uint32)796)) || (filter1_target_yaw_limit = 796, filter1_goal.v[1] >= 797))
                                        filter1_goal.v[1] = filter1_target_yaw_limit;
                                    step.v[0] = (uint32)filter1_goal.v[0] - (uint32)filter1.v[0];
                                    step.v[1] = (uint32)filter1_goal.v[1] - (uint32)filter1.v[1];
                                    step.v[2] = (uint32)filter1_goal.v[2] - (uint32)filter1.v[2];
                                    if (((sint32)((uint32)filter1_goal.v[0] - (uint32)filter1.v[0])) < 0)
                                        filter1_pitch_step = 0 - (uint32)(((sint32)((uint32)filter1.v[0] - (uint32)filter1_goal.v[0])) >> 2);
                                    else
                                        filter1_pitch_step = ((sint32)((uint32)filter1_goal.v[0] - (uint32)filter1.v[0])) >> 2;
                                    step.v[0] = filter1_pitch_step;
                                    if (step.v[1] < 0)
                                        filter1_yaw_step = 0 - (uint32)(((sint32)(0 - (uint32)step.v[1])) >> 2);
                                    else
                                        filter1_yaw_step = step.v[1] >> 2;
                                    step.v[1] = filter1_yaw_step;
                                    filter1.v[1] = (uint32)filter1.v[1] + (uint32)filter1_yaw_step;
                                    filter1.v[0] = (uint32)filter1.v[0] + (uint32)step.v[0];
                                    filter1_world_pitch = (uint32)filter1.v[0] + (uint32)basis_angles.v[0];
                                    filter1.v[2] = (uint32)filter1.v[2] + (uint32)step.v[2];
                                    below_wrap_limit = ((sint32)((uint32)filter1.v[0] + (uint32)basis_angles.v[0])) < 2049;
                                    pose->aim_filter[1].u[0] = (sint32)((uint32)filter1.v[0] + (uint32)basis_angles.v[0]);
                                    if (below_wrap_limit)
                                    {
                                        filter1_wrapped_pitch = (uint32)filter1_world_pitch + (uint32)4096;
                                        if (filter1_world_pitch >= ((sint32)(0 - (uint32)2048)))
                                            goto filter1_yaw_ready;
                                    }
                                    else
                                    {
                                        filter1_wrapped_pitch = (uint32)filter1_world_pitch - (uint32)4096;
                                    }
                                    pose->aim_filter[1].u[0] = filter1_wrapped_pitch;
                                filter1_yaw_ready:
                                    filter1_world_yaw = (uint32)filter1.v[1] + (uint32)basis_angles.v[1];
                                    below_wrap_limit = ((sint32)((uint32)filter1.v[1] + (uint32)basis_angles.v[1])) < 2049;
                                    pose->aim_filter[1].u[1] = (sint32)((uint32)filter1.v[1] + (uint32)basis_angles.v[1]);
                                    if (below_wrap_limit)
                                    {
                                        filter1_wrapped_yaw = (uint32)filter1_world_yaw + (uint32)4096;
                                        if (filter1_world_yaw >= ((sint32)(0 - (uint32)2048)))
                                            goto filter1_roll_ready;
                                    }
                                    else
                                    {
                                        filter1_wrapped_yaw = (uint32)filter1_world_yaw - (uint32)4096;
                                    }
                                    pose->aim_filter[1].u[1] = filter1_wrapped_yaw;
                                filter1_roll_ready:
                                    filter1_world_roll = (uint32)filter1.v[2] + (uint32)basis_angles.v[2];
                                    below_wrap_limit = ((sint32)((uint32)filter1.v[2] + (uint32)basis_angles.v[2])) < 2049;
                                    pose->aim_filter[1].u[2] = (sint32)((uint32)filter1.v[2] + (uint32)basis_angles.v[2]);
                                    if (below_wrap_limit)
                                    {
                                        filter1_wrapped_roll = (uint32)filter1_world_roll + (uint32)4096;
                                        if (filter1_world_roll >= ((sint32)(0 - (uint32)2048)))
                                            goto rotate_joint0;
                                    }
                                    else
                                    {
                                        filter1_wrapped_roll = (uint32)filter1_world_roll - (uint32)4096;
                                    }
                                    pose->aim_filter[1].u[2] = filter1_wrapped_roll;
                                rotate_joint0:
                                    filter1_pitch = pose->aim_filter[1].u[0];
                                    pose->aim_filter[1].u[2] = 0;
                                    joint0_rot.vx = (sint32)(0 - (uint32)((sint16)filter1_pitch));
                                    joint0_rot.vy = pose->aim_filter[1].u[1];
                                    joint0_rot.vz = 0 - pose->aim_filter[1].u[2];
                                    RotMatrixYXZ(&joint0_rot, &matrix);
                                    up.v[0] = 0 - (uint32)matrix.m[0][1];
                                    up.v[1] = matrix.m[1][1];
                                    up.v[2] = 0 - (uint32)matrix.m[2][1];
                                    side.v[0] = 0 - (uint32)matrix.m[0][0];
                                    side.v[1] = matrix.m[1][0];
                                    side.v[2] = 0 - (uint32)matrix.m[2][0];
                                    forward.v[0] = 0 - (uint32)matrix.m[0][2];
                                    forward.v[1] = matrix.m[1][2];
                                    forward.v[2] = 0 - (uint32)matrix.m[2][2];
                                    matrix.m[0][0] = (sint32)(0 - (uint32)matrix.m[0][0]);
                                    matrix.m[2][0] = (sint32)(0 - (uint32)matrix.m[2][0]);
                                    matrix.m[0][1] = (sint32)(0 - (uint32)matrix.m[0][1]);
                                    matrix.m[2][1] = (sint32)(0 - (uint32)matrix.m[2][1]);
                                    matrix.m[0][2] = (sint32)(0 - (uint32)matrix.m[0][2]);
                                    matrix.m[2][2] = (sint32)(0 - (uint32)matrix.m[2][2]);
                                    frame_set_rotation_coefficients(joint0, NULL, matrix.m);
                                    side.v[0] = 0 - (uint32)matrix.m[0][0];
                                    matrix.m[0][0] = (sint32)(0 - (uint32)matrix.m[0][0]);
                                    up.v[0] = matrix.m[0][1];
                                    up.v[1] = matrix.m[1][1];
                                    up.v[2] = matrix.m[2][1];
                                    side.v[1] = 0 - (uint32)matrix.m[1][0];
                                    side.v[2] = 0 - (uint32)matrix.m[2][0];
                                    forward.v[0] = 0 - (uint32)matrix.m[0][2];
                                    forward.v[1] = 0 - (uint32)matrix.m[1][2];
                                    forward.v[2] = 0 - (uint32)matrix.m[2][2];
                                    matrix.m[1][0] = (sint32)(0 - (uint32)matrix.m[1][0]);
                                    matrix.m[2][0] = (sint32)(0 - (uint32)matrix.m[2][0]);
                                    matrix.m[0][2] = (sint32)(0 - (uint32)matrix.m[0][2]);
                                    matrix.m[1][2] = (sint32)(0 - (uint32)matrix.m[1][2]);
                                    matrix.m[2][2] = (sint32)(0 - (uint32)matrix.m[2][2]);
                                    if (!has_target)
                                    {
                                    publish_pose:
                                        frame_update_hierarchy(actor->animation->frame);
                                        pose->aim_pose[0] = root_angles;
                                        pose->aim_pose[1] = basis_angles;
                                        return;
                                    }
                                    if (mode == 1)
                                    {
                                        saved_angles = pose->aim_filter[2];
                                        pos.v[0] = (uint32)root_frame->world.t[0];
                                        pos.v[1] = (uint32)root_frame->world.t[1];
                                        mode1_root_z = (uint32)root_frame->world.t[2];
                                        pos.v[1] = 0 - (uint32)pos.v[1];
                                        pos.v[2] = mode1_root_z;
                                        delta.v[0] = target->u[0] - pos.v[0];
                                        delta.v[1] = request->target.value.point.u[1] - pos.v[1];
                                        mode1_target_z = request->target.value.point.u[2];
                                        delta.v[1] = (uint32)delta.v[1] - (uint32)192;
                                        delta.v[2] = (uint32)mode1_target_z - (uint32)mode1_root_z;
                                        aim.v[1] = ratan2(delta.v[0], (sint32)((uint32)mode1_target_z - (uint32)mode1_root_z));
                                        EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &aim.v[0]);
                                        aim.v[2] = 0;
                                        root_target_pitch = (uint32)aim.v[0] - (uint32)root_angles.v[0];
                                        relative_aim.v[0] = (uint32)aim.v[0] - (uint32)root_angles.v[0];
                                        if (((sint32)((uint32)aim.v[0] - (uint32)root_angles.v[0])) < 2049)
                                        {
                                            root_target_pitch_wrap = (uint32)root_target_pitch + (uint32)4096;
                                            if (root_target_pitch >= ((sint32)(0 - (uint32)2048)))
                                                goto root_target_yaw_ready;
                                        }
                                        else
                                        {
                                            root_target_pitch_wrap = (uint32)root_target_pitch - (uint32)4096;
                                        }
                                        relative_aim.v[0] = root_target_pitch_wrap;
                                    root_target_yaw_ready:
                                        root_target_yaw = (uint32)aim.v[1] - (uint32)root_angles.v[1];
                                        relative_aim.v[1] = (uint32)aim.v[1] - (uint32)root_angles.v[1];
                                        if (((sint32)((uint32)aim.v[1] - (uint32)root_angles.v[1])) < 2049)
                                        {
                                            root_target_yaw_wrap = (uint32)root_target_yaw + (uint32)4096;
                                            if (root_target_yaw >= ((sint32)(0 - (uint32)2048)))
                                                goto root_target_roll_ready;
                                        }
                                        else
                                        {
                                            root_target_yaw_wrap = (uint32)root_target_yaw - (uint32)4096;
                                        }
                                        relative_aim.v[1] = root_target_yaw_wrap;
                                    root_target_roll_ready:
                                        root_target_roll = (uint32)aim.v[2] - (uint32)root_angles.v[2];
                                        relative_aim.v[2] = (uint32)aim.v[2] - (uint32)root_angles.v[2];
                                        if (((sint32)((uint32)aim.v[2] - (uint32)root_angles.v[2])) < 2049)
                                        {
                                            root_target_roll_wrap = (uint32)root_target_roll + (uint32)4096;
                                            if (root_target_roll >= ((sint32)(0 - (uint32)2048)))
                                                goto aim_joint11;
                                        }
                                        else
                                        {
                                            root_target_roll_wrap = (uint32)root_target_roll - (uint32)4096;
                                        }
                                        relative_aim.v[2] = root_target_roll_wrap;
                                    aim_joint11:
                                        pose->aim_stamp[2] = game_update_clock;
                                        frame_update_node(joint11);
                                        pos.v[0] = (uint32)joint11->world.t[0];
                                        pos.v[1] = (uint32)joint11->world.t[1];
                                        mode1_joint11_z = (uint32)joint11->world.t[2];
                                        pos.v[1] = 0 - (uint32)pos.v[1];
                                        pos.v[2] = mode1_joint11_z;
                                        delta.v[0] = target->u[0] - pos.v[0];
                                        delta.v[1] = request->target.value.point.u[1] - pos.v[1];
                                        delta.v[2] = request->target.value.point.u[2] - mode1_joint11_z;
                                        aim.v[1] = ratan2(delta.v[0], delta.v[2]);
                                        EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &aim.v[0]);
                                        aim.v[2] = 0;
                                        drift.v[0] = basis_angles.v[0] - pose->aim_pose[1].u[0];
                                        drift.v[0] = aim_wrap_angle(drift.v[0]);
                                        drift.v[1] = basis_angles.v[1] - pose->aim_pose[1].u[1];
                                        drift.v[1] = aim_wrap_angle(drift.v[1]);
                                        drift.v[2] = basis_angles.v[2] - pose->aim_pose[1].u[2];
                                        drift.v[2] = aim_wrap_angle(drift.v[2]);
                                        filtered.v[0] = pose->aim_filter[2].u[0] - pose->aim_pose[1].u[0];
                                        filtered.v[0] = aim_wrap_angle(filtered.v[0]);
                                        filtered.v[1] = pose->aim_filter[2].u[1] - pose->aim_pose[1].u[1];
                                        filtered.v[1] = aim_wrap_angle(filtered.v[1]);
                                        filtered.v[2] = pose->aim_filter[2].u[2] - pose->aim_pose[1].u[2];
                                        filtered.v[2] = aim_wrap_angle(filtered.v[2]);
                                        filtered.v[0] = (uint32)filtered.v[0] - (uint32)drift.v[0];
                                        filtered.v[2] = (uint32)filtered.v[2] - (uint32)drift.v[2];
                                        filtered.v[1] = (uint32)filtered.v[1] - (uint32)drift.v[1];
                                        lag.v[0] = basis_angles.v[0] - pose->aim_filter[0].u[0];
                                        lag.v[0] = aim_wrap_angle(lag.v[0]);
                                        lag.v[1] = basis_angles.v[1] - pose->aim_filter[0].u[1];
                                        lag.v[1] = aim_wrap_angle(lag.v[1]);
                                        lag.v[2] = basis_angles.v[2] - pose->aim_filter[0].u[2];
                                        lag.v[2] = aim_wrap_angle(lag.v[2]);
                                        goal.v[0] = aim.v[0] - pose->aim_filter[0].u[0];
                                        goal.v[0] = aim_wrap_angle(goal.v[0]);
                                        goal.v[1] = aim.v[1] - pose->aim_filter[0].u[1];
                                        goal.v[1] = aim_wrap_angle(goal.v[1]);
                                        goal.v[2] = aim.v[2] - pose->aim_filter[0].u[2];
                                        goal.v[2] = aim_wrap_angle(goal.v[2]);
                                        goal.v[0] = (uint32)goal.v[0] - (uint32)lag.v[0];
                                        goal.v[1] = (uint32)goal.v[1] - (uint32)lag.v[1];
                                        goal.v[2] = (uint32)goal.v[2] - (uint32)lag.v[2];
                                        pos.v[0] = (uint32)joint11->world.t[0];
                                        pos.v[1] = (uint32)joint11->world.t[1];
                                        sight_joint11_z = (uint32)joint11->world.t[2];
                                        pos.v[1] = 0 - (uint32)pos.v[1];
                                        pos.v[2] = sight_joint11_z;
                                        sight.v[0] = target->u[0] - pos.v[0];
                                        sight.v[1] = request->target.value.point.u[1] - pos.v[1];
                                        sight_target_z = request->target.value.point.u[2];
                                        sight.v[1] = (uint32)sight.v[1] - (uint32)64;
                                        sight.v[2] = (uint32)sight_target_z - (uint32)sight_joint11_z;
                                        tilt.v[1] = ratan2(sight.v[0], (sint32)((uint32)sight_target_z - (uint32)sight_joint11_z));
                                        EGSGeometryINT_VectorGetAngleFromXZPlane(&sight, &tilt.v[0]);
                                        tilt.v[2] = 0;
                                        shifted.v[0] = tilt.v[0] - pose->aim_filter[0].u[0];
                                        shifted.v[0] = aim_wrap_angle(shifted.v[0]);
                                        shifted.v[1] = tilt.v[1] - pose->aim_filter[0].u[1];
                                        shifted.v[1] = aim_wrap_angle(shifted.v[1]);
                                        shifted.v[2] = tilt.v[2] - pose->aim_filter[0].u[2];
                                        shifted.v[2] = aim_wrap_angle(shifted.v[2]);
                                        yaw_product = (uint32)360 * (uint32)(shifted.v[1] / 5);
                                        if (yaw_product < 0)
                                        {
                                            if (((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)360)) * (uint32)(shifted.v[1] / 5))) >> 12) + (uint32)30)) < 21)
                                                goto bound_pitch_bias;
                                        }
                                        else if (((sint32)((uint32)30 - (uint32)(yaw_product >> 12))) < 21)
                                        {
                                            goto bound_pitch_bias;
                                        }
                                        yaw_product = (uint32)360 * (uint32)(shifted.v[1] / 5);
                                        if (yaw_product < 0)
                                        {
                                            pitch_bias = 455;
                                            if (((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)360)) * (uint32)(shifted.v[1] / 5))) >> 12) + (uint32)30)) >= 41)
                                                goto choose_pitch_bias;
                                        }
                                        else if (((sint32)((uint32)30 - (uint32)(yaw_product >> 12))) >= 41)
                                        {
                                            pitch_bias = 455;
                                            goto choose_pitch_bias;
                                        }
                                    bound_pitch_bias:
                                        yaw_product = (uint32)360 * (uint32)(shifted.v[1] / 5);
                                        if (yaw_product < 0)
                                        {
                                            pitch_bias = 227;
                                            if (((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)360)) * (uint32)(shifted.v[1] / 5))) >> 12) + (uint32)30)) < 21)
                                                goto choose_pitch_bias;
                                        }
                                        else if (((sint32)((uint32)30 - (uint32)(yaw_product >> 12))) < 21)
                                        {
                                            pitch_bias = 227;
                                            goto choose_pitch_bias;
                                        }
                                        yaw_product = (uint32)360 * (uint32)(shifted.v[1] / 5);
                                        if (yaw_product < 0)
                                            pitch_numerator = (uint32)((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)360)) * (uint32)(shifted.v[1] / 5))) >> 12) + (uint32)30)) << (uint32)12;
                                        else
                                            pitch_numerator = (uint32)((sint32)((uint32)30 - (uint32)(yaw_product >> 12))) << (uint32)12;
                                        pitch_bias = pitch_numerator / 360;
                                    choose_pitch_bias:
                                        if (request->adaptive_pitch)
                                        {
                                            pitch_offset = pitch_bias;
                                        }
                                        else
                                        {
                                            pitch_offset = 113;
                                            if (shifted.v[0] >= 0)
                                            {
                                            clamp_filter2:
                                                if (shifted.v[0] < 0 && shifted.v[1] < 0)
                                                {
                                                    pitch_floor = 113;
                                                    if (((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)80)) * (uint32)shifted.v[1])) / 90) - (uint32)796)) < 114)
                                                        pitch_floor = (uint32)(((sint32)((uint32)((sint32)(0 - (uint32)80)) * (uint32)shifted.v[1])) / 90) - (uint32)796;
                                                    if (((sint32)((uint32)goal.v[0] + (uint32)pitch_offset)) < pitch_floor)
                                                        pitch_offset = (uint32)pitch_floor - (uint32)goal.v[0];
                                                }
                                                goal.v[0] = (uint32)goal.v[0] + (uint32)pitch_offset;
                                                goal.v[1] = (uint32)goal.v[1] + (uint32)170;
                                                if (recoil)
                                                {
                                                    filtered.v[0] = (uint32)filtered.v[0] + (uint32)14;
                                                    filtered.v[1] = (uint32)filtered.v[1] + (uint32)26;
                                                }
                                                filter2_pitch_limit = 0 - (uint32)796;
                                                if (filtered.v[0] < ((sint32)(0 - (uint32)796)) || (filter2_pitch_limit = 796, filtered.v[0] >= 797))
                                                    filtered.v[0] = filter2_pitch_limit;
                                                filter2_yaw_limit = 0 - (uint32)568;
                                                if (filtered.v[1] < ((sint32)(0 - (uint32)568)) || (filter2_yaw_limit = 1592, filtered.v[1] >= 1593))
                                                    filtered.v[1] = filter2_yaw_limit;
                                                filter2_target_pitch_limit = 0 - (uint32)796;
                                                if (goal.v[0] < ((sint32)(0 - (uint32)796)) || (filter2_target_pitch_limit = 796, goal.v[0] >= 797))
                                                    goal.v[0] = filter2_target_pitch_limit;
                                                filter2_target_yaw_limit = 0 - (uint32)568;
                                                if (goal.v[1] < ((sint32)(0 - (uint32)568)) || (filter2_target_yaw_limit = 1592, goal.v[1] >= 1593))
                                                    goal.v[1] = filter2_target_yaw_limit;
                                                step.v[2] = (uint32)goal.v[2] - (uint32)filtered.v[2];
                                                step.v[0] = 7 * (goal.v[0] - filtered.v[0]) / 16;
                                                step.v[1] = 7 * (goal.v[1] - filtered.v[1]) / 16;
                                                filtered.v[1] = (uint32)filtered.v[1] + (uint32)step.v[1];
                                                filtered.v[0] = (uint32)filtered.v[0] + (uint32)step.v[0];
                                                filtered.v[2] = goal.v[2];
                                                filter2_world_pitch = (uint32)filtered.v[0] + (uint32)basis_angles.v[0];
                                                pose->aim_filter[2].u[0] = (sint32)((uint32)filtered.v[0] + (uint32)basis_angles.v[0]);
                                                if (filter2_world_pitch < 2049)
                                                {
                                                    filter2_wrapped_pitch = (uint32)filter2_world_pitch + (uint32)4096;
                                                    if (filter2_world_pitch >= ((sint32)(0 - (uint32)2048)))
                                                        goto filter2_yaw_ready;
                                                }
                                                else
                                                {
                                                    filter2_wrapped_pitch = (uint32)filter2_world_pitch - (uint32)4096;
                                                }
                                                pose->aim_filter[2].u[0] = filter2_wrapped_pitch;
                                            filter2_yaw_ready:
                                                filter2_world_yaw = (uint32)filtered.v[1] + (uint32)basis_angles.v[1];
                                                below_wrap_limit = ((sint32)((uint32)filtered.v[1] + (uint32)basis_angles.v[1])) < 2049;
                                                pose->aim_filter[2].u[1] = (sint32)((uint32)filtered.v[1] + (uint32)basis_angles.v[1]);
                                                if (below_wrap_limit)
                                                {
                                                    filter2_wrapped_yaw = (uint32)filter2_world_yaw + (uint32)4096;
                                                    if (filter2_world_yaw >= ((sint32)(0 - (uint32)2048)))
                                                        goto filter2_roll_ready;
                                                }
                                                else
                                                {
                                                    filter2_wrapped_yaw = (uint32)filter2_world_yaw - (uint32)4096;
                                                }
                                                pose->aim_filter[2].u[1] = filter2_wrapped_yaw;
                                            filter2_roll_ready:
                                                filter2_world_roll = (uint32)filtered.v[2] + (uint32)basis_angles.v[2];
                                                below_wrap_limit = ((sint32)((uint32)filtered.v[2] + (uint32)basis_angles.v[2])) < 2049;
                                                pose->aim_filter[2].u[2] = (sint32)((uint32)filtered.v[2] + (uint32)basis_angles.v[2]);
                                                if (below_wrap_limit)
                                                {
                                                    filter2_wrapped_roll = (uint32)filter2_world_roll + (uint32)4096;
                                                    if (filter2_world_roll >= ((sint32)(0 - (uint32)2048)))
                                                        goto rotate_joint11;
                                                }
                                                else
                                                {
                                                    filter2_wrapped_roll = (uint32)filter2_world_roll - (uint32)4096;
                                                }
                                                pose->aim_filter[2].u[2] = filter2_wrapped_roll;
                                            rotate_joint11:
                                                filter2_pitch = pose->aim_filter[2].u[0];
                                                pose->aim_filter[2].u[2] = (sint32)(0 - (uint32)341);
                                                pose_rot.vx = (sint32)(0 - (uint32)((sint16)filter2_pitch));
                                                pose_rot.vy = pose->aim_filter[2].u[1];
                                                pose_rot.vz = 0 - pose->aim_filter[2].u[2];
                                                RotMatrixYXZ(&pose_rot, &matrix);
                                                side.v[0] = matrix.m[0][0];
                                                side.v[1] = 0 - (uint32)matrix.m[1][0];
                                                side.v[2] = matrix.m[2][0];
                                                up.v[0] = matrix.m[0][1];
                                                up.v[1] = 0 - (uint32)matrix.m[1][1];
                                                up.v[2] = matrix.m[2][1];
                                                forward.v[0] = 0 - (uint32)matrix.m[0][2];
                                                forward.v[1] = matrix.m[1][2];
                                                forward.v[2] = 0 - (uint32)matrix.m[2][2];
                                                matrix.m[0][0] = matrix.m[0][1];
                                                matrix.m[1][0] = (sint32)(0 - (uint32)matrix.m[1][1]);
                                                matrix.m[2][0] = matrix.m[2][1];
                                                matrix.m[0][1] = (sint32)(0 - (uint32)matrix.m[0][2]);
                                                matrix.m[1][1] = matrix.m[1][2];
                                                matrix.m[2][1] = (sint32)(0 - (uint32)matrix.m[2][2]);
                                                matrix.m[0][2] = side.v[0];
                                                matrix.m[1][2] = side.v[1];
                                                matrix.m[2][2] = side.v[2];
                                                frame_set_rotation_coefficients(joint11, NULL, matrix.m);
                                                forward.v[0] = matrix.m[0][2];
                                                forward.v[1] = matrix.m[1][2];
                                                forward.v[2] = matrix.m[2][2];
                                                side.v[0] = 0 - (uint32)matrix.m[0][0];
                                                side.v[1] = 0 - (uint32)matrix.m[1][0];
                                                side.v[2] = 0 - (uint32)matrix.m[2][0];
                                                up.v[0] = 0 - (uint32)matrix.m[0][1];
                                                up.v[1] = 0 - (uint32)matrix.m[1][1];
                                                up.v[2] = 0 - (uint32)matrix.m[2][1];
                                                matrix.m[0][0] = matrix.m[0][2];
                                                matrix.m[1][0] = matrix.m[1][2];
                                                matrix.m[2][0] = matrix.m[2][2];
                                                matrix.m[0][1] = side.v[0];
                                                matrix.m[1][1] = side.v[1];
                                                matrix.m[2][1] = side.v[2];
                                                matrix.m[0][2] = up.v[0];
                                                matrix.m[1][2] = up.v[1];
                                                matrix.m[2][2] = up.v[2];
                                                frame_update_node(joint11);
                                                joint11_matrix.m[0][0] = (uint16)joint11->world.m[0][0];
                                                joint11_up_x = 0 - (uint32)((uint16)joint11->world.m[0][1]);
                                                joint11_matrix.m[0][1] = joint11_up_x;
                                                joint11_matrix.m[0][2] = (uint16)joint11->world.m[0][2];
                                                joint11_side_y = 0 - (uint32)((uint16)joint11->world.m[1][0]);
                                                joint11_matrix.m[1][0] = joint11_side_y;
                                                joint11_matrix.m[1][1] = (uint16)joint11->world.m[1][1];
                                                joint11_forward_y = 0 - (uint32)((uint16)joint11->world.m[1][2]);
                                                joint11_matrix.m[1][2] = joint11_forward_y;
                                                joint11_matrix.m[2][0] = (uint16)joint11->world.m[2][0];
                                                joint11_up_z = 0 - (uint32)((uint16)joint11->world.m[2][1]);
                                                joint11_matrix.m[2][1] = joint11_up_z;
                                                joint11_matrix.m[2][2] = (uint16)joint11->world.m[2][2];
                                                joint11_matrix.t[0] = (uint32)joint11->world.t[0];
                                                joint11_matrix.t[1] = 0 - ((uint32)joint11->world.t[1]);
                                                joint11_world_z = (uint32)joint11->world.t[2];
                                                joint11_neg_side_x = 0 - (uint32)joint11_matrix.m[0][0];
                                                joint11_neg_side_z = 0 - (uint32)joint11_matrix.m[2][0];
                                                forward.v[0] = joint11_matrix.m[0][2];
                                                forward.v[1] = (sint16)joint11_forward_y;
                                                forward.v[2] = joint11_matrix.m[2][2];
                                                joint11_matrix.t[2] = joint11_world_z;
                                                up.v[1] = (sint16) - ((uint16)joint11_matrix.m[1][1]);
                                                joint11_matrix.m[1][2] = (sint32)(0 - (uint32)joint11_matrix.m[1][1]);
                                                up.v[0] = (sint16) - ((uint16)joint11_up_x);
                                                up.v[2] = (sint16) - ((uint16)joint11_up_z);
                                                joint11_matrix.m[0][0] = joint11_matrix.m[0][2];
                                                joint11_matrix.m[1][0] = joint11_forward_y;
                                                joint11_matrix.m[2][0] = joint11_matrix.m[2][2];
                                                joint11_matrix.m[0][1] = joint11_neg_side_x;
                                                joint11_matrix.m[1][1] = (sint32)(0 - (uint32)((sint16)joint11_side_y));
                                                joint11_matrix.m[2][1] = joint11_neg_side_z;
                                                joint11_matrix.m[0][2] = (sint32)(0 - (uint32)((sint16)joint11_up_x));
                                                joint11_matrix.m[2][2] = (sint32)(0 - (uint32)((sint16)joint11_up_z));
                                                forward.v[0] = up.v[0];
                                                forward.v[1] = up.v[1];
                                                forward.v[2] = up.v[2];
                                                joint11_angles.v[1] = ratan2(up.v[0], up.v[2]);
                                                EGSGeometryINT_VectorGetAngleFromXZPlane(&forward, &joint11_angles.v[0]);
                                                joint11_angles.v[2] = 0;
                                                frame_update_node(joint9);
                                                pos.v[0] = (uint32)joint9->world.t[0];
                                                pos.v[1] = (uint32)joint9->world.t[1];
                                                joint9_z = (uint32)joint9->world.t[2];
                                                pos.v[1] = 0 - (uint32)pos.v[1];
                                                pos.v[2] = joint9_z;
                                                delta.v[0] = target->u[0] - pos.v[0];
                                                delta.v[1] = request->target.value.point.u[1] - pos.v[1];
                                                delta.v[2] = request->target.value.point.u[2] - joint9_z;
                                                aim.v[1] = ratan2(delta.v[0], delta.v[2]);
                                                EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &aim.v[0]);
                                                aim.v[2] = 0;
                                                joint_drift_pitch = (uint32)joint11_angles.v[0] - (uint32)saved_angles.v[0];
                                                drift.v[0] = (uint32)joint11_angles.v[0] - (uint32)saved_angles.v[0];
                                                if (((sint32)((uint32)joint11_angles.v[0] - (uint32)saved_angles.v[0])) < 2049)
                                                {
                                                    joint_drift_pitch_wrap = (uint32)joint_drift_pitch + (uint32)4096;
                                                    if (joint_drift_pitch >= ((sint32)(0 - (uint32)2048)))
                                                        goto joint_drift_yaw_ready;
                                                }
                                                else
                                                {
                                                    joint_drift_pitch_wrap = (uint32)joint_drift_pitch - (uint32)4096;
                                                }
                                                drift.v[0] = joint_drift_pitch_wrap;
                                            joint_drift_yaw_ready:
                                                joint_drift_yaw = (uint32)joint11_angles.v[1] - (uint32)saved_angles.v[1];
                                                drift.v[1] = (uint32)joint11_angles.v[1] - (uint32)saved_angles.v[1];
                                                if (((sint32)((uint32)joint11_angles.v[1] - (uint32)saved_angles.v[1])) < 2049)
                                                {
                                                    joint_drift_yaw_wrap = (uint32)joint_drift_yaw + (uint32)4096;
                                                    if (joint_drift_yaw >= ((sint32)(0 - (uint32)2048)))
                                                        goto joint_drift_roll_ready;
                                                }
                                                else
                                                {
                                                    joint_drift_yaw_wrap = (uint32)joint_drift_yaw - (uint32)4096;
                                                }
                                                drift.v[1] = joint_drift_yaw_wrap;
                                            joint_drift_roll_ready:
                                                joint_drift_roll = (uint32)joint11_angles.v[2] - (uint32)saved_angles.v[2];
                                                drift.v[2] = (uint32)joint11_angles.v[2] - (uint32)saved_angles.v[2];
                                                if (((sint32)((uint32)joint11_angles.v[2] - (uint32)saved_angles.v[2])) < 2049)
                                                {
                                                    joint_drift_roll_wrap = (uint32)joint_drift_roll + (uint32)4096;
                                                    if (joint_drift_roll >= ((sint32)(0 - (uint32)2048)))
                                                        goto aim_joint9;
                                                }
                                                else
                                                {
                                                    joint_drift_roll_wrap = (uint32)joint_drift_roll - (uint32)4096;
                                                }
                                                drift.v[2] = joint_drift_roll_wrap;
                                            aim_joint9:
                                                tracked.v[0] = pose->aim_filter[3].u[0] - saved_angles.v[0];
                                                tracked.v[0] = aim_wrap_angle(tracked.v[0]);
                                                tracked.v[1] = pose->aim_filter[3].u[1] - saved_angles.v[1];
                                                tracked.v[1] = aim_wrap_angle(tracked.v[1]);
                                                tracked.v[2] = pose->aim_filter[3].u[2] - saved_angles.v[2];
                                                tracked.v[2] = aim_wrap_angle(tracked.v[2]);
                                                tracked.v[0] = (uint32)tracked.v[0] - (uint32)drift.v[0];
                                                tracked.v[1] = (uint32)tracked.v[1] - (uint32)drift.v[1];
                                                joint_target_pitch = (uint32)aim.v[0] - (uint32)joint11_angles.v[0];
                                                tracked.v[2] = (uint32)tracked.v[2] - (uint32)drift.v[2];
                                                goal.v[0] = (uint32)aim.v[0] - (uint32)joint11_angles.v[0];
                                                if (((sint32)((uint32)aim.v[0] - (uint32)joint11_angles.v[0])) < 2049)
                                                {
                                                    joint_target_pitch_wrap = (uint32)joint_target_pitch + (uint32)4096;
                                                    if (joint_target_pitch >= ((sint32)(0 - (uint32)2048)))
                                                        goto joint_target_yaw_ready;
                                                }
                                                else
                                                {
                                                    joint_target_pitch_wrap = (uint32)joint_target_pitch - (uint32)4096;
                                                }
                                                goal.v[0] = joint_target_pitch_wrap;
                                            joint_target_yaw_ready:
                                                joint_target_yaw = (uint32)aim.v[1] - (uint32)joint11_angles.v[1];
                                                goal.v[1] = (uint32)aim.v[1] - (uint32)joint11_angles.v[1];
                                                if (((sint32)((uint32)aim.v[1] - (uint32)joint11_angles.v[1])) < 2049)
                                                {
                                                    joint_target_yaw_wrap = (uint32)joint_target_yaw + (uint32)4096;
                                                    if (joint_target_yaw >= ((sint32)(0 - (uint32)2048)))
                                                        goto joint_target_roll_ready;
                                                }
                                                else
                                                {
                                                    joint_target_yaw_wrap = (uint32)joint_target_yaw - (uint32)4096;
                                                }
                                                goal.v[1] = joint_target_yaw_wrap;
                                            joint_target_roll_ready:
                                                joint_target_roll = (uint32)aim.v[2] - (uint32)joint11_angles.v[2];
                                                goal.v[2] = (uint32)aim.v[2] - (uint32)joint11_angles.v[2];
                                                if (((sint32)((uint32)aim.v[2] - (uint32)joint11_angles.v[2])) < 2049)
                                                {
                                                    joint_target_roll_wrap = (uint32)joint_target_roll + (uint32)4096;
                                                    if (joint_target_roll >= ((sint32)(0 - (uint32)2048)))
                                                        goto clamp_filter3;
                                                }
                                                else
                                                {
                                                    joint_target_roll_wrap = (uint32)joint_target_roll - (uint32)4096;
                                                }
                                                goal.v[2] = joint_target_roll_wrap;
                                            clamp_filter3:
                                                anchor.v[0] = (uint32)joint11->world.t[0];
                                                anchor.v[1] = (uint32)joint11->world.t[1];
                                                anchor_z = (uint32)joint11->world.t[2];
                                                anchor.v[1] = 0 - (uint32)anchor.v[1];
                                                anchor.v[2] = anchor_z;
                                                EGSGeometry_GetFuzzyDistancePoint2Point(&request->target.value.point.xyz, &anchor, (uint32 *)&reach);
                                                if (reach < 97)
                                                {
                                                    goal.v[0] = 0 - (uint32)pitch_offset;
                                                    goal.v[1] = 0 - (uint32)170;
                                                }
                                                if (recoil)
                                                {
                                                    tracked.v[0] = (uint32)tracked.v[0] - (uint32)85;
                                                    tracked.v[1] = (uint32)tracked.v[1] + (uint32)26;
                                                }
                                                if (tracked.v[0] >= ((sint32)(0 - (uint32)1706)))
                                                {
                                                    if (tracked.v[0] > 0)
                                                        tracked.v[0] = 0;
                                                }
                                                else
                                                {
                                                    tracked.v[0] = 0 - (uint32)1706;
                                                }
                                                if (tracked.v[1] >= ((sint32)(0 - (uint32)1024)))
                                                {
                                                    if (tracked.v[1] > 0)
                                                        tracked.v[1] = 0;
                                                }
                                                else
                                                {
                                                    tracked.v[1] = 0 - (uint32)1024;
                                                }
                                                if (goal.v[0] >= ((sint32)(0 - (uint32)1706)))
                                                {
                                                    if (goal.v[0] > 0)
                                                        goal.v[0] = 0;
                                                }
                                                else
                                                {
                                                    goal.v[0] = 0 - (uint32)1706;
                                                }
                                                if (goal.v[1] >= ((sint32)(0 - (uint32)1024)))
                                                {
                                                    if (goal.v[1] > 0)
                                                        goal.v[1] = 0;
                                                }
                                                else
                                                {
                                                    goal.v[1] = 0 - (uint32)1024;
                                                }
                                                step.v[2] = (uint32)goal.v[2] - (uint32)tracked.v[2];
                                                step.v[0] = 7 * (goal.v[0] - tracked.v[0]) / 16;
                                                step.v[1] = 7 * (goal.v[1] - tracked.v[1]) / 16;
                                                tracked.v[1] = (uint32)tracked.v[1] + (uint32)step.v[1];
                                                tracked.v[0] = (uint32)tracked.v[0] + (uint32)step.v[0];
                                                tracked.v[2] = goal.v[2];
                                                filter3_world_pitch = (uint32)tracked.v[0] + (uint32)joint11_angles.v[0];
                                                pose->aim_filter[3].u[0] = (sint32)((uint32)tracked.v[0] + (uint32)joint11_angles.v[0]);
                                                if (filter3_world_pitch < 2049)
                                                {
                                                    filter3_wrapped_pitch = (uint32)filter3_world_pitch + (uint32)4096;
                                                    if (filter3_world_pitch >= ((sint32)(0 - (uint32)2048)))
                                                        goto filter3_yaw_ready;
                                                }
                                                else
                                                {
                                                    filter3_wrapped_pitch = (uint32)filter3_world_pitch - (uint32)4096;
                                                }
                                                pose->aim_filter[3].u[0] = filter3_wrapped_pitch;
                                            filter3_yaw_ready:
                                                filter3_world_yaw = (uint32)tracked.v[1] + (uint32)joint11_angles.v[1];
                                                below_wrap_limit = ((sint32)((uint32)tracked.v[1] + (uint32)joint11_angles.v[1])) < 2049;
                                                pose->aim_filter[3].u[1] = (sint32)((uint32)tracked.v[1] + (uint32)joint11_angles.v[1]);
                                                if (below_wrap_limit)
                                                {
                                                    filter3_wrapped_yaw = (uint32)filter3_world_yaw + (uint32)4096;
                                                    if (filter3_world_yaw >= ((sint32)(0 - (uint32)2048)))
                                                        goto filter3_roll_ready;
                                                }
                                                else
                                                {
                                                    filter3_wrapped_yaw = (uint32)filter3_world_yaw - (uint32)4096;
                                                }
                                                pose->aim_filter[3].u[1] = filter3_wrapped_yaw;
                                            filter3_roll_ready:
                                                filter3_world_roll = (uint32)tracked.v[2] + (uint32)joint11_angles.v[2];
                                                below_wrap_limit = ((sint32)((uint32)tracked.v[2] + (uint32)joint11_angles.v[2])) < 2049;
                                                pose->aim_filter[3].u[2] = (sint32)((uint32)tracked.v[2] + (uint32)joint11_angles.v[2]);
                                                if (below_wrap_limit)
                                                {
                                                    filter3_wrapped_roll = (uint32)filter3_world_roll + (uint32)4096;
                                                    if (filter3_world_roll >= ((sint32)(0 - (uint32)2048)))
                                                    {
                                                    rotate_joint9:
                                                        filter3_pitch = pose->aim_filter[3].u[0];
                                                        pose->aim_filter[3].u[2] = (sint32)(0 - (uint32)682);
                                                        pose_rot.vx = (sint32)(0 - (uint32)((sint16)filter3_pitch));
                                                        pose_rot.vy = pose->aim_filter[3].u[1];
                                                        pose_rot.vz = 0 - pose->aim_filter[3].u[2];
                                                        RotMatrixYXZ(&pose_rot, &matrix);
                                                        side.v[0] = matrix.m[0][0];
                                                        side.v[1] = 0 - (uint32)matrix.m[1][0];
                                                        side.v[2] = matrix.m[2][0];
                                                        up.v[0] = matrix.m[0][1];
                                                        up.v[1] = 0 - (uint32)matrix.m[1][1];
                                                        up.v[2] = matrix.m[2][1];
                                                        forward.v[0] = 0 - (uint32)matrix.m[0][2];
                                                        forward.v[1] = matrix.m[1][2];
                                                        forward.v[2] = 0 - (uint32)matrix.m[2][2];
                                                        matrix.m[0][0] = matrix.m[0][1];
                                                        matrix.m[1][0] = (sint32)(0 - (uint32)matrix.m[1][1]);
                                                        matrix.m[2][0] = matrix.m[2][1];
                                                        matrix.m[0][1] = (sint32)(0 - (uint32)matrix.m[0][2]);
                                                        matrix.m[1][1] = matrix.m[1][2];
                                                        matrix.m[2][1] = (sint32)(0 - (uint32)matrix.m[2][2]);
                                                        matrix.m[0][2] = side.v[0];
                                                        matrix.m[1][2] = side.v[1];
                                                        matrix.m[2][2] = side.v[2];
                                                        frame_set_rotation_coefficients(joint9, NULL, matrix.m);
                                                        forward.v[0] = matrix.m[0][2];
                                                        forward.v[1] = matrix.m[1][2];
                                                        forward.v[2] = matrix.m[2][2];
                                                        side.v[0] = 0 - (uint32)matrix.m[0][0];
                                                        side.v[1] = 0 - (uint32)matrix.m[1][0];
                                                        side.v[2] = 0 - (uint32)matrix.m[2][0];
                                                        up.v[0] = 0 - (uint32)matrix.m[0][1];
                                                        up.v[1] = 0 - (uint32)matrix.m[1][1];
                                                        up.v[2] = 0 - (uint32)matrix.m[2][1];
                                                        matrix.m[0][0] = matrix.m[0][2];
                                                        matrix.m[1][0] = matrix.m[1][2];
                                                        matrix.m[2][0] = matrix.m[2][2];
                                                        matrix.m[0][1] = side.v[0];
                                                        matrix.m[1][1] = side.v[1];
                                                        matrix.m[2][1] = side.v[2];
                                                        matrix.m[0][2] = up.v[0];
                                                        matrix.m[1][2] = up.v[1];
                                                        matrix.m[2][2] = up.v[2];
                                                        frame_update_node(joint8);
                                                        angles.v[0] = pose->aim_filter[3].u[0];
                                                        filter3_yaw = pose->aim_filter[3].u[1];
                                                        (void)pose->aim_filter[3].u[2];
                                                        filter3_w = pose->aim_filter[3].u[3];
                                                        angles.v[1] = filter3_yaw;
                                                        angles.v[3] = filter3_w;
                                                        angles.v[2] = 0 - (uint32)1024;
                                                        pose_rot.vz = 1024;
                                                        pose_rot.vx = (sint32)(0 - (uint32)((sint16)angles.v[0]));
                                                        pose_rot.vy = filter3_yaw;
                                                        RotMatrixYXZ(&pose_rot, &matrix);
                                                        side.v[0] = matrix.m[0][0];
                                                        side.v[1] = 0 - (uint32)matrix.m[1][0];
                                                        side.v[2] = matrix.m[2][0];
                                                        up.v[0] = matrix.m[0][1];
                                                        up.v[1] = 0 - (uint32)matrix.m[1][1];
                                                        up.v[2] = matrix.m[2][1];
                                                        forward.v[0] = 0 - (uint32)matrix.m[0][2];
                                                        forward.v[1] = matrix.m[1][2];
                                                        forward.v[2] = 0 - (uint32)matrix.m[2][2];
                                                        matrix.m[0][0] = matrix.m[0][1];
                                                        matrix.m[1][0] = (sint32)(0 - (uint32)matrix.m[1][1]);
                                                        matrix.m[2][0] = matrix.m[2][1];
                                                        matrix.m[0][1] = (sint32)(0 - (uint32)matrix.m[0][2]);
                                                        matrix.m[1][1] = matrix.m[1][2];
                                                        matrix.m[2][1] = (sint32)(0 - (uint32)matrix.m[2][2]);
                                                        matrix.m[0][2] = side.v[0];
                                                        matrix.m[1][2] = side.v[1];
                                                        matrix.m[2][2] = side.v[2];
                                                        frame_set_rotation_coefficients(joint8, NULL, matrix.m);
                                                        neg_up_x = 0 - (uint32)matrix.m[0][1];
                                                        neg_up_y = 0 - (uint32)matrix.m[1][1];
                                                        neg_up_z = 0 - (uint32)matrix.m[2][1];
                                                        forward.v[0] = matrix.m[0][2];
                                                        forward.v[1] = matrix.m[1][2];
                                                        forward.v[2] = matrix.m[2][2];
                                                        side.v[0] = 0 - (uint32)matrix.m[0][0];
                                                        side.v[1] = 0 - (uint32)matrix.m[1][0];
                                                        side.v[2] = 0 - (uint32)matrix.m[2][0];
                                                        up.v[0] = neg_up_x;
                                                        up.v[1] = neg_up_y;
                                                        up.v[2] = neg_up_z;
                                                        matrix.m[0][0] = matrix.m[0][2];
                                                        matrix.m[1][0] = matrix.m[1][2];
                                                        matrix.m[2][0] = matrix.m[2][2];
                                                        matrix.m[0][1] = side.v[0];
                                                        matrix.m[1][1] = side.v[1];
                                                        matrix.m[2][1] = side.v[2];
                                                    store_up:
                                                        matrix.m[0][2] = neg_up_x;
                                                        matrix.m[1][2] = neg_up_y;
                                                        matrix.m[2][2] = neg_up_z;
                                                        goto publish_pose;
                                                    }
                                                }
                                                else
                                                {
                                                    filter3_wrapped_roll = (uint32)filter3_world_roll - (uint32)4096;
                                                }
                                                pose->aim_filter[3].u[2] = filter3_wrapped_roll;
                                                goto rotate_joint9;
                                            }
                                            if (biased)
                                                pitch_offset = 227;
                                        }
                                        goto clamp_filter2;
                                    }
                                    if (mode != 2)
                                    {
                                        rot.v[0] = 0 - (uint32)actor->animation->rot[11].vx;
                                        rot.v[1] = actor->animation->rot[11].vy;
                                        rot.v[2] = 0 - (uint32)actor->animation->rot[11].vz;
                                        {
                                            FRAME *frame = joint11;
                                            FRAME_NODE *binding = frame->node;
                                            FRAME *parent = binding ? binding->parent : NULL;
                                            frame_set_rotation_yxz(frame, parent ? &parent->world : NULL, &rot);
                                        }
                                        rot.v[0] = 0 - (uint32)actor->animation->rot[9].vx;
                                        rot.v[1] = actor->animation->rot[9].vy;
                                        rot.v[2] = 0 - (uint32)actor->animation->rot[9].vz;
                                        {
                                            FRAME *frame = joint9;
                                            FRAME_NODE *binding = frame->node;
                                            FRAME *parent = binding ? binding->parent : NULL;
                                            frame_set_rotation_yxz(frame, parent ? &parent->world : NULL, &rot);
                                        }
                                        rot.v[0] = 0 - (uint32)actor->animation->rot[8].vx;
                                        rot.v[1] = actor->animation->rot[8].vy;
                                        rot.v[2] = 0 - (uint32)actor->animation->rot[8].vz;
                                        {
                                            FRAME *frame = joint8;
                                            FRAME_NODE *binding = frame->node;
                                            FRAME *parent = binding ? binding->parent : NULL;
                                            frame_set_rotation_yxz(frame, parent ? &parent->world : NULL, &rot);
                                        }
                                        goto publish_pose;
                                    }
                                    pose->aim_stamp[2] = game_update_clock;
                                    frame_update_node(joint8);
                                    pos.v[0] = (uint32)joint8->world.t[0];
                                    pos.v[1] = (uint32)joint8->world.t[1];
                                    joint8_z = (uint32)joint8->world.t[2];
                                    pos.v[1] = 0 - (uint32)pos.v[1];
                                    pos.v[2] = joint8_z;
                                    delta.v[0] = target->u[0] - pos.v[0];
                                    delta.v[1] = request->target.value.point.u[1] - pos.v[1];
                                    delta.v[2] = request->target.value.point.u[2] - joint8_z;
                                    aim.v[1] = ratan2(delta.v[0], delta.v[2]);
                                    EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &aim.v[0]);
                                    aim.v[2] = 0;
                                    drift.v[0] = root_angles.v[0] - pose->aim_pose[0].u[0];
                                    drift.v[0] = aim_wrap_angle(drift.v[0]);
                                    drift.v[1] = root_angles.v[1] - pose->aim_pose[0].u[1];
                                    drift.v[1] = aim_wrap_angle(drift.v[1]);
                                    drift.v[2] = root_angles.v[2] - pose->aim_pose[0].u[2];
                                    drift.v[2] = aim_wrap_angle(drift.v[2]);
                                    filtered.v[0] = pose->aim_filter[2].u[0] - pose->aim_pose[0].u[0];
                                    filtered.v[0] = aim_wrap_angle(filtered.v[0]);
                                    filtered.v[1] = pose->aim_filter[2].u[1] - pose->aim_pose[0].u[1];
                                    filtered.v[1] = aim_wrap_angle(filtered.v[1]);
                                    filtered.v[2] = pose->aim_filter[2].u[2] - pose->aim_pose[0].u[2];
                                    filtered.v[2] = aim_wrap_angle(filtered.v[2]);
                                    filtered.v[0] = (uint32)filtered.v[0] - (uint32)drift.v[0];
                                    filtered.v[1] = (uint32)filtered.v[1] - (uint32)drift.v[1];
                                    mode2_pitch_delta = (uint32)aim.v[0] - (uint32)root_angles.v[0];
                                    filtered.v[2] = (uint32)filtered.v[2] - (uint32)drift.v[2];
                                    goal.v[0] = (uint32)aim.v[0] - (uint32)root_angles.v[0];
                                    if (((sint32)((uint32)aim.v[0] - (uint32)root_angles.v[0])) < 2049)
                                    {
                                        mode2_pitch_wrap = (uint32)mode2_pitch_delta + (uint32)4096;
                                        if (mode2_pitch_delta >= ((sint32)(0 - (uint32)2048)))
                                            goto mode2_yaw_ready;
                                    }
                                    else
                                    {
                                        mode2_pitch_wrap = (uint32)mode2_pitch_delta - (uint32)4096;
                                    }
                                    goal.v[0] = mode2_pitch_wrap;
                                mode2_yaw_ready:
                                    mode2_yaw_delta = (uint32)aim.v[1] - (uint32)root_angles.v[1];
                                    goal.v[1] = (uint32)aim.v[1] - (uint32)root_angles.v[1];
                                    if (((sint32)((uint32)aim.v[1] - (uint32)root_angles.v[1])) < 2049)
                                    {
                                        mode2_yaw_wrap = (uint32)mode2_yaw_delta + (uint32)4096;
                                        if (mode2_yaw_delta >= ((sint32)(0 - (uint32)2048)))
                                            goto mode2_roll_ready;
                                    }
                                    else
                                    {
                                        mode2_yaw_wrap = (uint32)mode2_yaw_delta - (uint32)4096;
                                    }
                                    goal.v[1] = mode2_yaw_wrap;
                                mode2_roll_ready:
                                    mode2_roll_delta = (uint32)aim.v[2] - (uint32)root_angles.v[2];
                                    goal.v[2] = (uint32)aim.v[2] - (uint32)root_angles.v[2];
                                    if (((sint32)((uint32)aim.v[2] - (uint32)root_angles.v[2])) < 2049)
                                    {
                                        mode2_roll_wrap = (uint32)mode2_roll_delta + (uint32)4096;
                                        if (mode2_roll_delta >= ((sint32)(0 - (uint32)2048)))
                                            goto clamp_mode2;
                                    }
                                    else
                                    {
                                        mode2_roll_wrap = (uint32)mode2_roll_delta - (uint32)4096;
                                    }
                                    goal.v[2] = mode2_roll_wrap;
                                clamp_mode2:
                                    if (goal.v[1] < 0 && (continuous_yaw = (uint32)goal.v[1] + (uint32)4096, target_offset.v[1] >= 114) || goal.v[1] > 0 && (continuous_yaw = (uint32)goal.v[1] - (uint32)4096, target_offset.v[1] < ((sint32)(0 - (uint32)113))))
                                        goal.v[1] = continuous_yaw;
                                    mode2_pitch_limit = 0 - (uint32)796;
                                    if (filtered.v[0] < ((sint32)(0 - (uint32)796)) || (mode2_pitch_limit = 796, filtered.v[0] >= 797))
                                        filtered.v[0] = mode2_pitch_limit;
                                    mode2_yaw_limit = 0 - (uint32)1024;
                                    if (filtered.v[1] < ((sint32)(0 - (uint32)1024)) || (mode2_yaw_limit = 1024, filtered.v[1] >= 1025))
                                        filtered.v[1] = mode2_yaw_limit;
                                    mode2_target_pitch_limit = 0 - (uint32)796;
                                    if (goal.v[0] < ((sint32)(0 - (uint32)796)) || (mode2_target_pitch_limit = 796, goal.v[0] >= 797))
                                        goal.v[0] = mode2_target_pitch_limit;
                                    mode2_target_yaw_limit = 0 - (uint32)1024;
                                    if (goal.v[1] < ((sint32)(0 - (uint32)1024)) || (mode2_target_yaw_limit = 1024, goal.v[1] >= 1025))
                                        goal.v[1] = mode2_target_yaw_limit;
                                    step.v[2] = (uint32)goal.v[2] - (uint32)filtered.v[2];
                                    step.v[0] = 7 * (goal.v[0] - filtered.v[0]) / 16;
                                    step.v[1] = 7 * (goal.v[1] - filtered.v[1]) / 16;
                                    filtered.v[1] = (uint32)filtered.v[1] + (uint32)step.v[1];
                                    filtered.v[0] = (uint32)filtered.v[0] + (uint32)step.v[0];
                                    filtered.v[2] = goal.v[2];
                                    mode2_world_pitch = (uint32)filtered.v[0] + (uint32)root_angles.v[0];
                                    pose->aim_filter[2].u[0] = (sint32)((uint32)filtered.v[0] + (uint32)root_angles.v[0]);
                                    if (mode2_world_pitch < 2049)
                                    {
                                        mode2_wrapped_pitch = (uint32)mode2_world_pitch + (uint32)4096;
                                        if (mode2_world_pitch >= ((sint32)(0 - (uint32)2048)))
                                            goto mode2_filter_yaw;
                                    }
                                    else
                                    {
                                        mode2_wrapped_pitch = (uint32)mode2_world_pitch - (uint32)4096;
                                    }
                                    pose->aim_filter[2].u[0] = mode2_wrapped_pitch;
                                mode2_filter_yaw:
                                    mode2_world_yaw = (uint32)filtered.v[1] + (uint32)root_angles.v[1];
                                    below_wrap_limit = ((sint32)((uint32)filtered.v[1] + (uint32)root_angles.v[1])) < 2049;
                                    pose->aim_filter[2].u[1] = (sint32)((uint32)filtered.v[1] + (uint32)root_angles.v[1]);
                                    if (below_wrap_limit)
                                    {
                                        mode2_wrapped_yaw = (uint32)mode2_world_yaw + (uint32)4096;
                                        if (mode2_world_yaw >= ((sint32)(0 - (uint32)2048)))
                                            goto mode2_filter_roll;
                                    }
                                    else
                                    {
                                        mode2_wrapped_yaw = (uint32)mode2_world_yaw - (uint32)4096;
                                    }
                                    pose->aim_filter[2].u[1] = mode2_wrapped_yaw;
                                mode2_filter_roll:
                                    mode2_world_roll = (uint32)filtered.v[2] + (uint32)root_angles.v[2];
                                    below_wrap_limit = ((sint32)((uint32)filtered.v[2] + (uint32)root_angles.v[2])) < 2049;
                                    pose->aim_filter[2].u[2] = (sint32)((uint32)filtered.v[2] + (uint32)root_angles.v[2]);
                                    if (below_wrap_limit)
                                    {
                                        mode2_wrapped_roll = (uint32)mode2_world_roll + (uint32)4096;
                                        if (mode2_world_roll >= ((sint32)(0 - (uint32)2048)))
                                        {
                                        rotate_joint8:
                                            mode2_pitch = pose->aim_filter[2].u[0];
                                            pose->aim_filter[2].u[2] = (sint32)(0 - (uint32)1024);
                                            pose_rot.vx = (sint32)(0 - (uint32)((sint16)mode2_pitch));
                                            pose_rot.vy = pose->aim_filter[2].u[1];
                                            pose_rot.vz = 0 - pose->aim_filter[2].u[2];
                                            RotMatrixYXZ(&pose_rot, &matrix);
                                            side.v[0] = matrix.m[0][0];
                                            side.v[1] = 0 - (uint32)matrix.m[1][0];
                                            side.v[2] = matrix.m[2][0];
                                            up.v[0] = matrix.m[0][1];
                                            up.v[1] = 0 - (uint32)matrix.m[1][1];
                                            up.v[2] = matrix.m[2][1];
                                            look.v[0] = 0 - (uint32)matrix.m[0][2];
                                            look.v[1] = matrix.m[1][2];
                                            look.v[2] = 0 - (uint32)matrix.m[2][2];
                                            matrix.m[0][0] = matrix.m[0][1];
                                            matrix.m[1][0] = (sint32)(0 - (uint32)matrix.m[1][1]);
                                            matrix.m[2][0] = matrix.m[2][1];
                                            matrix.m[0][1] = (sint32)(0 - (uint32)matrix.m[0][2]);
                                            matrix.m[1][1] = matrix.m[1][2];
                                            matrix.m[2][1] = (sint32)(0 - (uint32)matrix.m[2][2]);
                                            matrix.m[0][2] = side.v[0];
                                            matrix.m[1][2] = side.v[1];
                                            matrix.m[2][2] = side.v[2];
                                            frame_set_rotation_coefficients(joint8, NULL, matrix.m);
                                            look.v[0] = matrix.m[0][2];
                                            look.v[1] = matrix.m[1][2];
                                            look.v[2] = matrix.m[2][2];
                                            side.v[0] = 0 - (uint32)matrix.m[0][0];
                                            side.v[1] = 0 - (uint32)matrix.m[1][0];
                                            side.v[2] = 0 - (uint32)matrix.m[2][0];
                                            up.v[0] = 0 - (uint32)matrix.m[0][1];
                                            up.v[1] = 0 - (uint32)matrix.m[1][1];
                                            up.v[2] = 0 - (uint32)matrix.m[2][1];
                                            matrix.m[0][0] = matrix.m[0][2];
                                            matrix.m[1][0] = matrix.m[1][2];
                                            matrix.m[2][0] = matrix.m[2][2];
                                            matrix.m[0][1] = side.v[0];
                                            matrix.m[1][1] = side.v[1];
                                            matrix.m[2][1] = side.v[2];
                                            matrix.m[0][2] = up.v[0];
                                            matrix.m[1][2] = up.v[1];
                                            matrix.m[2][2] = up.v[2];
                                            joint3 = actor->animation->parts[3];
                                            frame_update_node(joint3);
                                            origin.v[0] = (uint32)joint3->world.t[0];
                                            origin.v[1] = (uint32)joint3->world.t[1];
                                            joint3_z = (uint32)joint3->world.t[2];
                                            origin.v[1] = 0 - (uint32)origin.v[1];
                                            origin.v[2] = joint3_z;
                                            endpoint.v[0] = (uint32)joint8->world.t[0];
                                            endpoint.v[1] = (uint32)joint8->world.t[1];
                                            joint8_world_z = (uint32)joint8->world.t[2];
                                            endpoint.v[1] = 0 - (uint32)endpoint.v[1];
                                            extension.v[0] = matrix.m[0][2];
                                            extension.v[1] = matrix.m[1][2];
                                            extension.v[2] = matrix.m[2][2];
                                            endpoint.v[2] = joint8_world_z;
                                            extension.v[0] = EGSMathFIXMul(matrix.m[0][2], 38);
                                            extension.v[1] = EGSMathFIXMul(extension.v[1], 38);
                                            extension.v[2] = EGSMathFIXMul(extension.v[2], 38);
                                            endpoint.v[0] = (uint32)endpoint.v[0] + (uint32)extension.v[0];
                                            endpoint.v[1] = (uint32)endpoint.v[1] + (uint32)extension.v[1];
                                            endpoint.v[2] = (uint32)endpoint.v[2] + (uint32)extension.v[2];
                                            EGSGeometry_GetFuzzyDistancePoint2Point(&origin, &endpoint, (uint32 *)&gap);
                                            if (gap < 3)
                                            {
                                                endpoint.v[0] = (uint32)endpoint.v[0] - (uint32)extension.v[0];
                                                endpoint.v[1] = (uint32)endpoint.v[1] - (uint32)extension.v[1];
                                                endpoint.v[2] = (uint32)endpoint.v[2] - (uint32)extension.v[2];
                                            }
                                            look.v[0] = (uint32)endpoint.v[0] - (uint32)origin.v[0];
                                            look.v[1] = (uint32)endpoint.v[1] - (uint32)origin.v[1];
                                            look.v[2] = (uint32)endpoint.v[2] - (uint32)origin.v[2];
                                            {
                                                VEC3 forward = {
                                                    .v = {look.v[0], look.v[1], look.v[2]}
                                                };
                                                GTEMath_VectorNormal(&forward, &forward);
                                                basis(&forward, matrix.m);
                                            }
                                            up.v[0] = matrix.m[0][1];
                                            up.v[1] = matrix.m[1][1];
                                            up.v[2] = matrix.m[2][1];
                                            side.v[0] = 0 - (uint32)matrix.m[0][0];
                                            side.v[1] = 0 - (uint32)matrix.m[1][0];
                                            side.v[2] = 0 - (uint32)matrix.m[2][0];
                                            forward.v[0] = 0 - (uint32)matrix.m[0][2];
                                            forward.v[1] = 0 - (uint32)matrix.m[1][2];
                                            forward.v[2] = 0 - (uint32)matrix.m[2][2];
                                            matrix.m[0][0] = matrix.m[0][1];
                                            matrix.m[1][0] = matrix.m[1][1];
                                            matrix.m[2][0] = matrix.m[2][1];
                                            matrix.m[0][1] = (sint32)(0 - (uint32)matrix.m[0][2]);
                                            matrix.m[1][1] = (sint32)(0 - (uint32)matrix.m[1][2]);
                                            matrix.m[2][1] = (sint32)(0 - (uint32)matrix.m[2][2]);
                                            matrix.m[0][2] = side.v[0];
                                            matrix.m[1][2] = side.v[1];
                                            matrix.m[2][2] = side.v[2];
                                            frame_set_rotation_coefficients(joint3, NULL, matrix.m);
                                            neg_up_x = 0 - (uint32)matrix.m[0][1];
                                            neg_up_y = 0 - (uint32)matrix.m[1][1];
                                            neg_up_z = 0 - (uint32)matrix.m[2][1];
                                            side.v[0] = matrix.m[0][0];
                                            side.v[1] = matrix.m[1][0];
                                            side.v[2] = matrix.m[2][0];
                                            up.v[0] = neg_up_x;
                                            up.v[1] = neg_up_y;
                                            up.v[2] = neg_up_z;
                                            forward.v[0] = 0 - (uint32)matrix.m[0][2];
                                            forward.v[1] = 0 - (uint32)matrix.m[1][2];
                                            forward.v[2] = 0 - (uint32)matrix.m[2][2];
                                            matrix.m[0][0] = (sint32)(0 - (uint32)matrix.m[0][2]);
                                            matrix.m[1][0] = (sint32)(0 - (uint32)matrix.m[1][2]);
                                            matrix.m[2][0] = (sint32)(0 - (uint32)matrix.m[2][2]);
                                            matrix.m[0][1] = side.v[0];
                                            matrix.m[1][1] = side.v[1];
                                            matrix.m[2][1] = side.v[2];
                                            goto store_up;
                                        }
                                    }
                                    else
                                    {
                                        mode2_wrapped_roll = (uint32)mode2_world_roll - (uint32)4096;
                                    }
                                    pose->aim_filter[2].u[2] = mode2_wrapped_roll;
                                    goto rotate_joint8;
                                }
                            }
                            else
                            {
                                goal_roll_wrap = (uint32)filter1_goal.v[2] - (uint32)4096;
                            }
                            filter1_goal.v[2] = goal_roll_wrap;
                            goto aim_joint0;
                        }
                        hit_euler.v[0] = pose->aim_filter[0].u[0] + bias.v[0];
                        hit_euler.v[1] = pose->aim_filter[0].u[1] + bias.v[1];
                        filter0_roll = pose->aim_filter[0].u[2];
                        hit_rot.vx = (sint32)(0 - (uint32)((sint16)hit_euler.v[0]));
                        hit_rot.vy = hit_euler.v[1];
                        hit_euler.v[2] = (uint32)filter0_roll + (uint32)bias.v[2];
                        hit_rot.vz = (sint32)(0 - (uint32)((sint16)((sint32)((uint32)filter0_roll + (uint32)bias.v[2]))));
                        RotMatrixYXZ(&hit_rot, &hit_matrix);
                        hit_side.v[1] = 0;
                        hit_matrix.m[0][1] = (sint16)(0 - (uint32)(uint16)hit_matrix.m[0][1]);
                        hit_forward_y = 0 - (uint32)((uint16)hit_matrix.m[1][2]);
                        hit_matrix.m[1][2] = (sint16)(0 - (uint32)(uint16)hit_matrix.m[1][2]);
                        hit_matrix.m[1][0] = (sint16)(0 - (uint32)(uint16)hit_matrix.m[1][0]);
                        hit_forward.v[0] = hit_matrix.m[0][2];
                        hit_matrix.m[2][1] = (sint32)(0 - (uint32)hit_matrix.m[2][1]);
                        hit_forward.v[1] = (sint16)hit_forward_y;
                        hit_side.v[2] = 0 - (uint32)hit_matrix.m[0][2];
                        hit_forward.v[2] = hit_matrix.m[2][2];
                        hit_side.v[0] = hit_matrix.m[2][2];
                        impact.v[0] = request->hit_direction.u[0];
                        impact.v[1] = request->hit_direction.u[1];
                        impact.v[2] = request->hit_direction.u[2];
                        impact.v[3] = request->hit_direction.u[3];
                        hit_forward_dot = impact.v[0] * (uint32)hit_matrix.m[0][2] + (uint32)(sint32)request->hit_direction.u[1] * (uint32)hit_forward.v[1] + (sint32)request->hit_direction.u[2] * (uint32)hit_matrix.m[2][2];
                        hit_proj[0] = hit_forward_dot;
                        if (hit_forward_dot < 0)
                            hit_forward_proj = 0 - (uint32)(((sint32)(0 - (uint32)hit_forward_dot)) >> 12);
                        else
                            hit_forward_proj = hit_forward_dot >> 12;
                        hit_proj[0] = hit_forward_proj;
                        hit_side_dot = (uint32)impact.v[0] * (uint32)hit_side.v[0] + (uint32)impact.v[1] * (uint32)hit_side.v[1] + (uint32)impact.v[2] * (uint32)hit_side.v[2];
                        hit_proj[1] = hit_side_dot;
                        if (hit_side_dot < 0)
                            hit_side_proj = 0 - (uint32)(((sint32)(0 - (uint32)hit_side_dot)) >> 12);
                        else
                            hit_side_proj = hit_side_dot >> 12;
                        hit_anim = actor->character_animation;
                        hit_proj[1] = hit_side_proj;
                        if (hit_anim->mode.kind == 8)
                        {
                            hit_proj[1] = 0 - (uint32)hit_side_proj;
                            hit_proj[0] = 0 - (uint32)hit_proj[0];
                        }
                        if (hit_proj[0] > 0)
                        {
                            filter0.v[0] = (uint32)filter0.v[0] + (uint32)113;
                            if (hit_proj[1] <= 0)
                            {
                                hit_yaw = (uint32)filter0.v[1] - (uint32)113;
                                goto store_hit_yaw;
                            }
                        }
                        else
                        {
                            filter0.v[0] = (uint32)filter0.v[0] - (uint32)56;
                            if (hit_proj[1] > 0)
                            {
                                hit_yaw = (uint32)filter0.v[1] - (uint32)113;
                            store_hit_yaw:
                                filter0.v[1] = hit_yaw;
                                goto clamp_filter0;
                            }
                        }
                        hit_yaw = (uint32)filter0.v[1] + (uint32)113;
                        goto store_hit_yaw;
                    }
                }
                else
                {
                    target_roll_wrap = (uint32)target_roll_delta - (uint32)4096;
                }
                desired.v[2] = target_roll_wrap;
                goto weight_target;
            }
        }
    }
    return;
}

static sint32 select_pose(ACTOR_AIM_REQUEST *request)
{
    FUNCTION_MARKER(0x8007DFD4, "SCUS_942.40");
    GAME_OBJECT *actor = request->actor;
    CHARACTER_ANIMATION *anim = actor->character_animation;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    LEVEL_OBJECT_TABLE objects;
    uint32 mode;
    sint32 id;
    uint8 weapon;
    uint8 enabled;
    if (anim->mode.kind == 7 || anim->flags[0] & 0x2000 || anim->mode.kind == 9 || anim->flags[0] & 0x400)
        return 0;
    if (anim->mode.kind == 8)
    {
        if (!(anim->flags[0] & 0x200000))
            goto disabled;
        id = actor->identity;
        objects = level_object_table();
        desc = level_object_from(objects, id);
        weapon = (uint8)desc->flags;
        if (weapon)
        {
            if (weapon == 19)
                goto disabled;
        }
        else if ((desc->flags & 0x3000) == 0x1000)
            goto disabled;
        id = request->actor->identity;
        objects = level_object_table();
        desc = level_object_from(objects, id);
        weapon = (uint8)desc->flags;
        if (weapon)
        {
            if (weapon == 20)
                goto disabled;
        }
        else if ((desc->flags & 0x3000) == 0x2000)
            goto disabled;
        mode = 1;
        enabled = 0;
        goto publish;
    }
    id = actor->identity;
    objects = level_object_table();
    desc = level_object_from(objects, id);
    weapon = (uint8)desc->flags;
    if (weapon)
    {
        if (weapon == 19)
            goto unarmed;
    }
    else
    {
        if ((desc->flags & 0x3000) != 0x2000)
            goto unarmed;
    }
    id = request->actor->identity;
    objects = level_object_table();
    desc = level_object_from(objects, id);
    weapon = (uint8)desc->flags;
    if (weapon)
    {
        if (weapon == 20)
            goto unarmed;
    }
    else if ((desc->flags & 0x3000) == 0x2000)
        goto unarmed;
    anim = request->actor->character_animation;
    if (anim->mode.selector == 2)
    {
        mode = 1;
        enabled = 1;
    }
    else if (anim->mode.selector == 6)
    {
        mode = 1;
        enabled = (anim->flags[0] & 2) != 0;
    }
    else if (anim->mode.selector == 3)
    {
        mode = 2;
        enabled = 1;
    }
    else if (anim->mode.selector == 7)
    {
        mode = 2;
        enabled = (anim->flags[0] & 2) != 0;
    }
    else
        goto disabled;
    goto publish;
unarmed:;
    if (request->actor->character_animation->mode.kind == 2 && !(request->actor->character_animation->flags[0] & 2))
        goto disabled;
    mode = 0;
    enabled = 1;
    goto publish;
disabled:
    mode = 0;
    enabled = 0;
publish:
    request->pose_mode = mode;
    request->pose_enabled = enabled;
    if (request->actor->character_animation->flags[0] & 0x1000000 && request->pose_mode == 1)
        request->pose_mode = 0;
    return 1;
}

sint32 TargetAimCAS(sint16 id)
{
    FUNCTION_MARKER(0x80032C24, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    GAME_OBJECT *target = NULL;
    uint32 flags;
    ANIMATION *anim;
    CAMERA *camera;
    uint32 player_idx;
    VEC4 point;
    uint32 i;
    uint16 basis[9];
    sint32 actor_id, target_id;
    VEC3 dir;
    uint8 weapon;
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    actor_id = actor->identity;
    weapon = (uint8)level_object_from(objects, actor_id)->flags;
    if (weapon == 18)
        return 18;
    if (weapon == 21 && !player_flashlight.node)
        return 0;
    target_id = actor->target->target_identity;
    if (target_id >= 0)
    {
        objects = level_object_table();
        flags = actor->character_animation->flags[0];
        target = level_object_from(objects, target_id)->actor;
        if (!(flags & 0x200) && !player_flashlight.node)
            goto check_target;
    }
    if (target_tracking.locked)
    {
        if (actor->target->target_identity >= 0 && actor->target->flags & 8)
            goto check_target;
    }
    goto produce;
check_target:
    if ((uint32)target->runtime_flags[2] - 1 < 2)
    {
        anim = target->animation;
        if (!(anim->master->flags & 0x400000))
            goto produce;
        if (anim->flags[0] & 0x10)
            goto produce;
        if (!target->movement)
            goto produce;
    }
    if (!target->target)
        goto produce;
    if (!target->movement)
        goto produce;
    return AnimateGobjRequestAim(actor, NULL, 0, 0);
produce:
    flags = actor->character_animation->flags[0] & 0x300;
    if (flags != 0x100)
        return (sint32)flags;
    actor_id = actor->identity;
    player_idx = player_input.actor_idx;
    if ((uint32)actor_id == player_idx && actor == GameCameraGetPrimaryGobj() && ((uint8)GameCameraCheckAction(0) || (uint8)GameCameraCheckAction(2)))
    {
        camera = &game_camera;
        for (i = 0; i < 9; ++i)
        {
            basis[i] = camera->view->frame->world.m[i / 3][i % 3];
            if (i & 1)
                basis[i] = (uint16)-basis[i];
        }
        dir.v[0] = -((sint16)basis[6]);
        dir.v[1] = 0;
        dir.v[2] = (sint16)basis[0];
    }
    else
    {
        dir.v[0] = actor->animation->frame->world.m[0][2];
        dir.v[1] = actor->animation->frame->world.m[1][2];
        dir.v[2] = actor->animation->frame->world.m[2][2];
        dir.v[1] = -dir.v[1];
        if (dir.v[1])
        {
            dir.v[1] = 0;
            GTEMath_VectorNormal(&dir, &dir);
        }
    }
    point.u[0] = EGSMathFIXMul(dir.v[0], 655360);
    point.u[1] = EGSMathFIXMul(dir.v[1], 655360);
    point.u[2] = EGSMathFIXMul(dir.v[2], 655360);
    point.u[0] += actor->movement->translation.cur[0].u[0];
    point.u[1] += actor->movement->translation.cur[0].u[1];
    point.u[2] += actor->movement->translation.cur[0].u[2];
    // define the originally unproduced queued coordinate word
    point.u[3] = 0;
    return AnimateGobjRequestAim(actor, &point, 1, 0);
}

#include "common.h"

static void GameSysRestartLevel(void);

typedef struct ACTOR_EDGE ACTOR_EDGE;

struct ACTOR_EDGE
{
    VEC4 start;
    VEC4 end;
    VEC4 delta;
    VEC4 normal;
    uint32 facing_dot;
    uint32 kind;
    ACTOR_EDGE *group;
    ACTOR_EDGE *next;
};

typedef struct
{
    const uint32 flag_bits[3];
    const sint32 facing_range[2];
    const sint32 distance_range[2];
    const sint32 radius;
    uint8 processed;
    uint32 count;
    ACTOR_EDGE *edges[16];
    ACTOR_EDGE *sel;
} ACTOR_EDGE_PROBE;

typedef struct
{
    ACTOR_EDGE_PROBE probes[5];
    uint8 processed;
    VEC4 pos;
    VEC3 facing;
    VEC3 vel;
    uint32 reference_y;
    ACTOR_EDGE edges[32];
    uint32 count;
} ACTOR_EDGE_STATE;

/* main 8010d038..8010ddb7: five profiles followed by zeroed work state */
static ACTOR_EDGE_STATE actor_edge_state = {
    .probes =
        {
                 {.flag_bits = {3, 22, 23}, .facing_range = {2048, 2147483647}, .distance_range = {-48, 16}, .radius = 6},
                 {.flag_bits = {4, 0, 0}, .facing_range = {-2147483647, -2048}, .distance_range = {-16, 48}, .radius = 6},
                 {.flag_bits = {5, 12, 13}, .facing_range = {-2147483647, -2048}, .distance_range = {-32, 96}, .radius = 6},
                 {.flag_bits = {6, 14, 15}, .facing_range = {-2147483647, -2048}, .distance_range = {-43, 96}, .radius = 0},
                 {.flag_bits = {7, 16, 17}, .facing_range = {-2147483647, -2048}, .distance_range = {-43, 96}, .radius = 6},
                 },
};

static const VEC3 actor_edge_offset = {
    .u = {0, 0, 0}
};

static void actor_edge_bucket_low(ACTOR_EDGE_STATE *scan, ACTOR_EDGE *edge, uint8 force)
{
    uint32 min_y, max_y, next_count, count;
    FUNCTION_MARKER(0x80088E58, "SCUS_942.40");
    if ((sint32)edge->start.u[1] < (sint32)edge->end.u[1])
    {
        min_y = edge->start.u[1] - scan->reference_y;
        max_y = edge->end.u[1] - scan->reference_y;
    }
    else
    {
        min_y = edge->end.u[1] - scan->reference_y;
        max_y = edge->start.u[1] - scan->reference_y;
    }
    if ((sint32)min_y >= 33)
        return;
    if ((sint32)max_y < -48 && !force)
        return;
    count = scan->probes[0].count;
    next_count = count + 1;
    if ((sint32)count < 16)
    {
        scan->probes[0].count = next_count;
        scan->probes[0].edges[count] = edge;
    }
    return;
}

static sint32 actor_edge_distance_estimate(const uint32 p0[3], const uint32 p1[3])
{
    uint32 dx, dy, dz, major, minor0, minor1, swap;
    FUNCTION_MARKER(0x80088EFC, "SCUS_942.40");
    dx = p0[0] - p1[0];
    if ((sint32)dx < 0)
        dx = 0 - dx;
    dy = p0[1] - p1[1];
    if ((sint32)dy < 0)
        dy = 0 - dy;
    dz = p0[2] - p1[2];
    if ((sint32)dz < 0)
        dz = 0 - dz;
    major = dx;
    minor0 = dy;
    minor1 = dz;
    if ((sint32)major < (sint32)minor0)
    {
        swap = major;
        major = minor0;
        minor0 = swap;
    }
    if ((sint32)major < (sint32)minor1)
    {
        swap = major;
        major = minor1;
        minor1 = swap;
    }
    return major + ((sint32)(minor0 + minor1) >> 2);
}

static void actor_edges_merge(ACTOR_EDGE_STATE *scan)
{
    sint32 count = scan->count;
    ACTOR_EDGE *edges = scan->edges;
    ACTOR_EDGE *base, *peer, *edge;
    uint32 idx, peer_idx;
    FUNCTION_MARKER(0x80088FB4, "SCUS_942.40");
    if (count <= 0)
        return;
    edge = edges;
    for (idx = 0; (sint32)idx < count; ++idx, ++edge)
    {
        edge->group = edge;
        edge->next = NULL;
    }
    base = edges;
    for (idx = 0; (sint32)idx < count; ++idx, ++base)
    {
        peer = edges + idx + 1;
        for (peer_idx = idx + 1; (sint32)peer_idx < count; ++peer_idx, ++peer)
        {
            uint32 pair, axis, close;
            uint32 len, start_distance, end_distance, dot;
            uint32 dot_y, dot_z;
            ACTOR_EDGE *tail, *next, *member;
            if (base->group == peer->group)
                continue;
            if (base->kind != peer->kind)
                continue;
            close = 0;
            for (pair = 0; pair < 4; ++pair)
            {
                const uint32 *p0 = pair >> 1 ? base->end.u : base->start.u;
                const uint32 *p1 = pair & 1 ? peer->end.u : peer->start.u;
                for (axis = 0; axis < 3; ++axis)
                {
                    if (p0[axis] - p1[axis] + 8 >= 17)
                        break;
                }
                if (axis == 3)
                {
                    close = 1;
                    break;
                }
            }
            if (!close)
            {
                len = actor_edge_distance_estimate(peer->start.u, peer->end.u);
                start_distance = actor_edge_distance_estimate(base->start.u, peer->start.u);
                end_distance = actor_edge_distance_estimate(base->start.u, peer->end.u);
                if ((sint32)(len + 40) < (sint32)(start_distance + end_distance))
                {
                    start_distance = actor_edge_distance_estimate(base->end.u, peer->start.u);
                    end_distance = actor_edge_distance_estimate(base->end.u, peer->end.u);
                    if ((sint32)(len + 40) < (sint32)(start_distance + end_distance))
                        continue;
                }
                EGSGeometry_GetFuzzyDistancePoint2Point(&peer->start.xyz, &peer->end.xyz, &len);
                EGSGeometry_GetFuzzyDistancePoint2Point(&base->start.xyz, &peer->start.xyz, &start_distance);
                EGSGeometry_GetFuzzyDistancePoint2Point(&base->start.xyz, &peer->end.xyz, &end_distance);
                if ((sint32)(len + 8) < (sint32)(start_distance + end_distance))
                {
                    EGSGeometry_GetFuzzyDistancePoint2Point(&base->end.xyz, &peer->start.xyz, &start_distance);
                    EGSGeometry_GetFuzzyDistancePoint2Point(&base->end.xyz, &peer->end.xyz, &end_distance);
                    if ((sint32)(len + 8) < (sint32)(start_distance + end_distance))
                        continue;
                }
            }
            dot = EGSMathFIXMul(base->normal.u[0], peer->normal.u[0]);
            dot_y = EGSMathFIXMul(base->normal.u[1], peer->normal.u[1]);
            dot_z = EGSMathFIXMul(base->normal.u[2], peer->normal.u[2]);
            dot += dot_y;
            dot += dot_z;
            if ((sint32)dot < 3974)
                continue;
            tail = base->group;
            next = tail->next;
            while (next)
            {
                tail = tail->next;
                next = tail->next;
            }
            tail->next = peer->group;
            member = peer->group;
            while (member)
            {
                member->group = base->group;
                member = member->next;
            }
        }
    }
}

static void actor_edge_bucket_height(ACTOR_EDGE_STATE *scan, ACTOR_EDGE *edge)
{
    uint32 min_y, max_y;
    uint32 count, next_count, in_top_band;
    ACTOR_EDGE_PROBE *probe;
    ACTOR_EDGE **slot;
    FUNCTION_MARKER(0x80089440, "SCUS_942.40");
    min_y = ((sint32)edge->start.u[1] < (sint32)edge->end.u[1] ? edge->start.u[1] : edge->end.u[1]) - scan->reference_y;
    max_y = ((sint32)edge->start.u[1] < (sint32)edge->end.u[1] ? edge->end.u[1] : edge->start.u[1]) - scan->reference_y;
    if (edge->kind >= 3)
    {
        if ((sint32)scan->vel.u[1] >= 0 && (sint32)max_y >= 200 && (sint32)(scan->vel.u[1] + 224) >= (sint32)min_y)
        {
            probe = &scan->probes[3];
            goto append;
        }
        if ((sint32)max_y >= (sint32)(scan->vel.u[1] + 200) && (sint32)min_y < 225)
        {
            probe = &scan->probes[3];
            goto append;
        }
    }
    if (edge->kind >= 2)
    {
        if ((sint32)min_y < 80)
        {
            if ((sint32)min_y < 33 && (sint32)max_y >= -48)
            {
                count = scan->probes[0].count;
                next_count = count + 1;
                if ((sint32)count >= 16)
                    return;
                scan->probes[0].count = next_count;
                slot = &scan->probes[0].edges[count];
                *slot = edge;
            }
            probe = &scan->probes[1];
            goto append;
        }
        if ((sint32)max_y >= 80 && (sint32)min_y < 201)
        {
            probe = &scan->probes[2];
            goto append;
        }
    }
    if (edge->kind < 3)
        return;
    in_top_band = (sint32)min_y < 417;
    if ((sint32)max_y < 224)
        return;
    if (!in_top_band)
        return;
    probe = &scan->probes[4];
append:
    count = probe->count;
    next_count = count + 1;
    if ((sint32)count >= 16)
        return;
    probe->count = next_count;
    probe->edges[count] = edge;
    return;
}

static sint32 actor_edge_interpolate(sint32 origin, sint32 base, sint32 span, sint32 rise, sint32 coord)
{
    uint32 delta;
    sint32 product;
    FUNCTION_MARKER(0x80089624, "SCUS_942.40");
    delta = coord - (uint32)origin;
    if (span == 0)
        return 0;
    product = rise * delta;
    if (span == -1 && product == (sint32)0x80000000)
        _break(6, 0);
    return (uint32)base + (uint32)(product / span);
}

static sint32 actor_edge_resolve(GAME_OBJECT *actor, ACTOR_EDGE_STATE *scan, ACTOR_EDGE_PROBE *probe)
{
    uint32 idx = 0;
    ACTOR_EDGE *sel = NULL, *edge, *member, *rejected, *tail;
    ACTOR_EDGE **slot = probe->edges;
    ACTOR_MOVEMENT *movement;
    uint32 count, facing_q24, facing_dot, plane_distance, dot_y, dot_z;
    uint32 tangent_z, flags, reply, start_coord, end_coord;
    VEC4 start, normal, dir, point, ends[2];
    VEC3 from_edge, side_offset;
    uint32 point_w, end_w, pass, sample, axis, found;
    uint32 numerator, denominator, neg_x, neg_z;
    uint32 abs_x, abs_z;
    uint32 min_coord, max_coord, member_start, member_end, major_axis, endpoint;
    uint32 coord;
    uint8 start_hit, end_hit;
    sint32 alt_radius, radius;
    FUNCTION_MARKER(0x80089684, "SCUS_942.40");
    if ((sint32)probe->count > 0)
    {
        do
        {
            edge = *slot;
            facing_q24 = scan->facing.u[0] * edge->normal.u[0];
            facing_q24 += scan->facing.u[1] * edge->normal.u[1];
            facing_q24 += scan->facing.u[2] * edge->normal.u[2];
            if ((sint32)facing_q24 < 0)
                facing_dot = 0 - (uint32)((sint32)(0 - facing_q24) >> 12);
            else
                facing_dot = (sint32)facing_q24 >> 12;
            if ((sint32)facing_dot < probe->facing_range[0])
                goto discard;
            if (probe->facing_range[1] < (sint32)facing_dot)
                goto discard;
            edge->facing_dot = facing_dot;
            for (axis = 0; axis < 4; ++axis)
            {
                start.u[axis] = edge->start.u[axis];
            }
            for (axis = 0; axis < 4; ++axis)
            {
                normal.u[axis] = edge->normal.u[axis];
            }
            for (axis = 0; axis < 3; ++axis)
            {
                from_edge.u[axis] = scan->pos.u[axis] - start.u[axis];
            }
            plane_distance = EGSMathFIXMul(from_edge.u[0], normal.u[0]);
            dot_y = EGSMathFIXMul(from_edge.u[1], normal.u[1]);
            dot_z = EGSMathFIXMul(from_edge.u[2], normal.u[2]);
            plane_distance += dot_y;
            plane_distance += dot_z;
            if ((sint32)plane_distance < probe->distance_range[0])
                goto discard;
            if (probe->distance_range[1] < (sint32)plane_distance)
                goto discard;
            ++slot;
            ++idx;
            goto next_record;
        discard:
            count = probe->count;
            rejected = *slot;
            tail = probe->edges[count - 1];
            *slot = tail;
            count = probe->count;
            probe->edges[count - 1] = rejected;
            probe->count -= 1;
        next_record:
            count = probe->count;
        } while ((sint32)idx < (sint32)count);
    }
    for (pass = 0; pass < 2 && !sel; ++pass)
    {
        idx = 0;
        if ((sint32)probe->count <= 0)
            continue;
        do
        {
            edge = probe->edges[idx];
            for (axis = 0; axis < 4; ++axis)
            {
                start.u[axis] = edge->start.u[axis];
            }
            for (axis = 0; axis < 4; ++axis)
            {
                dir.u[axis] = edge->delta.u[axis];
            }
            if (!pass)
            {
                for (axis = 0; axis < 4; ++axis)
                {
                    point.u[axis] = scan->pos.u[axis];
                }
                point_w = point.u[3];
            }
            else
            {
                tangent_z = 0 - edge->normal.u[0];
                side_offset.u[0] = EGSMathFIXMul(edge->normal.u[2], 40);
                side_offset.u[1] = EGSMathFIXMul(0, 40);
                side_offset.u[2] = EGSMathFIXMul(tangent_z, 40);
                for (axis = 0; axis < 3; ++axis)
                {
                    point.u[axis] = scan->pos.u[axis] - side_offset.u[axis];
                }
            }
            for (axis = 0; axis < 4; ++axis)
            {
                normal.u[axis] = edge->normal.u[axis];
            }
            end_w = normal.u[3];
            found = 0;
            for (sample = 0; sample < (pass ? 2 : 1u); ++sample)
            {
                if (sample)
                {
                    for (axis = 0; axis < 3; ++axis)
                    {
                        point.u[axis] = scan->pos.u[axis] + side_offset.u[axis];
                    }
                }
                neg_x = 0 - normal.u[0];
                neg_z = 0 - normal.u[2];
                denominator = neg_x * dir.u[2] - neg_z * dir.u[0];
                numerator = (point.u[2] - start.u[2]) * neg_x - (point.u[0] - start.u[0]) * neg_z;
                if ((sint32)denominator > 0)
                    found = (sint32)numerator >= 0 && (sint32)numerator <= (sint32)denominator;
                else if ((sint32)denominator < 0)
                    found = (sint32)numerator <= 0 && (sint32)numerator >= (sint32)denominator;
                if (found)
                    break;
            }
            if (found && (!sel || (sint32)edge->facing_dot < 2147483647))
                sel = edge;
            count = probe->count;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        movement = actor->movement;
        flags = movement->flags & ~((uint32)1 << (probe->flag_bits[axis] & 31));
        movement->flags = flags;
    }
    probe->sel = sel;
    if (!sel)
        return flags;
    abs_x = sel->delta.u[0];
    if ((sint32)abs_x < 0)
        abs_x = 0 - abs_x;
    abs_z = sel->delta.u[2];
    if ((sint32)abs_z < 0)
        abs_z = 0 - abs_z;
    member = sel->group;
    min_coord = 2147483647;
    max_coord = 0x80000001;
    major_axis = (sint32)abs_z < (sint32)abs_x ? 0 : 2;
    while (member)
    {
        member_start = member->start.u[major_axis];
        member_end = member->end.u[major_axis];
        if ((sint32)member_start < (sint32)min_coord)
            min_coord = member_start;
        if ((sint32)member_end < (sint32)min_coord)
            min_coord = member_end;
        if ((sint32)max_coord < (sint32)member_start)
            max_coord = member_start;
        if ((sint32)max_coord < (sint32)member_end)
            max_coord = member_end;
        member = member->next;
    }
    start_coord = min_coord;
    end_coord = max_coord;
    if ((sint32)sel->delta.u[major_axis] < 0)
    {
        start_coord = max_coord;
        end_coord = min_coord;
    }
    for (endpoint = 0; endpoint < 2; ++endpoint)
    {
        VEC4 *dst = &ends[endpoint];
        coord = endpoint ? end_coord : start_coord;
        if (!major_axis)
        {
            dst->u[0] = coord;
            dst->u[1] = actor_edge_interpolate(sel->start.u[0], sel->start.u[1], sel->delta.u[0], sel->delta.u[1], coord);
            dst->u[2] = actor_edge_interpolate(sel->start.u[0], sel->start.u[2], sel->delta.u[0], sel->delta.u[2], coord);
        }
        else
        {
            dst->u[0] = actor_edge_interpolate(sel->start.u[2], sel->start.u[0], sel->delta.u[2], sel->delta.u[0], coord);
            dst->u[1] = actor_edge_interpolate(sel->start.u[2], sel->start.u[1], sel->delta.u[2], sel->delta.u[1], coord);
            dst->u[2] = coord;
        }
    }
    ends[0].u[3] = point_w;
    ends[1].u[3] = end_w;
    for (axis = 0; axis < 4; ++axis)
    {
        sel->start.u[axis] = ends[0].u[axis];
    }
    for (axis = 0; axis < 4; ++axis)
    {
        sel->end.u[axis] = ends[1].u[axis];
    }
    for (axis = 0; axis < 3; ++axis)
    {
        sel->delta.u[axis] = ends[1].u[axis] - ends[0].u[axis];
    }
    movement = actor->movement;
    movement->flags |= (uint32)1 << (probe->flag_bits[0] & 31);
    alt_radius = actor->character_animation->flags[0] & 2 ? 24 : 12;
    radius = probe->radius;
    col_axis_limits(actor, radius, alt_radius, &actor_edge_offset, &sel->start.xyz, &sel->delta.xyz, &start_hit, &end_hit, NULL);
    if (!start_hit)
    {
        movement = actor->movement;
        movement->flags |= (uint32)1 << (probe->flag_bits[1] & 31);
    }
    reply = 1;
    if (!end_hit)
    {
        movement = actor->movement;
        movement->flags |= (uint32)1 << (probe->flag_bits[2] & 31);
        reply = movement->flags;
    }
    return reply;
}

static void actor_edges_emit_quads(GAME_OBJECT *actor, ACTOR_EDGE_PROBE *probe, uint8 tall)
{
    uint32 eligible = (uint8)JoystickGobjShouldCollideWithEdges(actor);
    uint32 count, idx, axis;
    ACTOR_EDGE **slot;
    ACTOR_EDGE *edge;
    VEC4 ends[2], normal;
    VEC3 offset;
    COLLISION_FAKE_QUAD quad;
    FUNCTION_MARKER(0x8008A0AC, "SCUS_942.40");
    if (!eligible)
        return;
    count = probe->count;
    slot = probe->edges;
    if ((sint32)count <= 0)
        return;
    idx = 0;
    do
    {
        edge = *slot;
        for (axis = 0; axis < 4; ++axis)
        {
            ends[0].u[axis] = edge->start.u[axis];
        }
        edge = *slot;
        for (axis = 0; axis < 4; ++axis)
        {
            ends[1].u[axis] = edge->end.u[axis];
        }
        edge = *slot;
        for (axis = 0; axis < 4; ++axis)
        {
            normal.u[axis] = edge->normal.u[axis];
        }
        for (axis = 0; axis < 3; ++axis)
        {
            offset.u[axis] = EGSMathFIXMul(normal.u[axis], 8);
        }
        for (axis = 0; axis < 3; ++axis)
        {
            ends[0].u[axis] += offset.u[axis];
            ends[1].u[axis] += offset.u[axis];
        }
        for (axis = 0; axis < 3; ++axis)
        {
            quad.vertices[0].u[axis] = ends[1].u[axis];
            quad.vertices[1].u[axis] = ends[0].u[axis];
            quad.vertices[2].u[axis] = ends[0].u[axis];
            quad.vertices[3].u[axis] = ends[1].u[axis];
        }
        quad.vertices[2].u[1] += tall ? 384 : 64;
        quad.vertices[3].u[1] += tall ? 384 : 64;
        ++slot;
        ++idx;
        quad.normal.u[0] = 0 - normal.u[0];
        quad.normal.u[2] = 0 - normal.u[2];
        quad.normal.u[1] = 0 - normal.u[1];
        CollisionGobjAddFakeFace(actor, &quad);
    } while ((sint32)idx < (sint32)count);
    return;
}

static sint32 actor_edge_select_low(GAME_OBJECT *actor, ACTOR_EDGE_STATE *scan)
{
    ACTOR_EDGE_PROBE *probe = &scan->probes[0];
    uint32 count = probe->count;
    uint32 idx = 0, tail_count;
    ACTOR_EDGE **slot = probe->edges;
    ACTOR_EDGE *edge, *tail;
    FUNCTION_MARKER(0x8008A31C, "SCUS_942.40");
    if ((sint32)count > 0)
    {
        do
        {
            edge = *slot;
            if (edge->kind < 2)
            {
                tail = probe->edges[count - 1];
                *slot = tail;
                tail_count = probe->count;
                probe->edges[tail_count - 1] = edge;
                probe->count -= 1;
            }
            count = probe->count;
            ++idx;
            ++slot;
        } while ((sint32)idx < (sint32)count);
    }
    return actor_edge_resolve(actor, scan, probe);
}

/* retained MAP candidate for the 80-200 height selector */
static uint32 LevelDoRestart(GAME_OBJECT *actor, ACTOR_EDGE_STATE *scan)
{
    FUNCTION_MARKER(0x8008A3BC, "SCUS_942.40");
    return actor_edge_resolve(actor, scan, &scan->probes[2]);
}

static sint32 actor_edge_select_upper(GAME_OBJECT *actor, ACTOR_EDGE_STATE *scan)
{
    FUNCTION_MARKER(0x8008A3DC, "SCUS_942.40");
    return actor_edge_resolve(actor, scan, &scan->probes[3]);
}

static uint32 actor_edge_select_top(GAME_OBJECT *actor, ACTOR_EDGE_STATE *scan)
{
    FUNCTION_MARKER(0x8008A3FC, "SCUS_942.40");
    return actor_edge_resolve(actor, scan, &scan->probes[4]);
}

static void actor_edges_collect_core(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8008A41C, "SCUS_942.40");
    uint32 low_bit = actor_edge_state.probes[0].flag_bits[0];
    VEC4 pos;
    uint32 idx, extended = 0, facing_z, motion_q12, edge_count;
    ACTOR_MOVEMENT *movement;
    ANIMATION_FACE *face;
    CHARACTER_ANIMATION *anim;
    actor_edge_state.processed = 0;
    actor_edge_state.count = 0;
    for (idx = 0; idx < 15; ++idx)
    {
        uint32 bit = idx ? actor_edge_state.probes[idx / 3].flag_bits[idx % 3 == 0 ? 0 : idx % 3 == 1 ? 2 : 1] : low_bit;
        if (bit)
        {
            uint32 *flagset = &actor->movement->flags;
            uint32 prev_flags = *flagset;
            *flagset = prev_flags & ~((uint32)1 << (bit & 31));
        }
    }
    movement = actor->movement;
    pos.u[0] = movement->translation.cur[0].u[0];
    pos.u[1] = movement->translation.cur[0].u[1];
    pos.u[2] = movement->translation.cur[0].u[2];
    pos.u[3] = movement->translation.cur[0].u[3];
    for (idx = 0; idx < 4; ++idx)
    {
        actor_edge_state.pos.u[idx] = pos.u[idx];
    }
    actor_edge_state.reference_y = FriendlyGobjGetReferenceY(actor, 0);
    actor_edge_state.facing.u[0] = actor->animation->frame->world.m[0][2];
    actor_edge_state.facing.u[1] = actor->animation->frame->world.m[1][2];
    facing_z = actor->animation->frame->world.m[2][2];
    actor_edge_state.facing.u[1] = 0 - actor_edge_state.facing.u[1];
    actor_edge_state.facing.u[2] = facing_z;
    for (idx = 0; idx < 3; ++idx)
    {
        uint32 motion0, motion1;
        movement = actor->movement;
        motion0 = movement->translation.next[2].u[idx];
        motion1 = movement->translation.next[3].u[idx];
        if (idx == 2)
            motion_q12 = actor_edge_state.vel.u[0];
        actor_edge_state.vel.u[idx] = motion0 + motion1;
    }
    for (idx = 0; idx < 3; ++idx)
    {
        uint32 step;
        if ((sint32)motion_q12 < 0)
            step = 0 - (uint32)((sint32)(0 - motion_q12) >> 12);
        else
            step = (sint32)motion_q12 >> 12;
        if (idx < 2)
            motion_q12 = actor_edge_state.vel.u[1 + idx];
        actor_edge_state.vel.u[idx] = step;
    }
    for (face = actor->animation->faces; face; face = face->next)
    {
        const COLLISION_FACE_METADATA *metadata = &face->polygon.metadata;
        uint8 mask = metadata->present ? metadata->edge_flags : 0;
        if (mask)
        {
            if (!(((uint8)(metadata->descriptor >> 24)) & 8))
            {
                sint32 vertex_count, normal_y;
                SVECTOR *const *slot = face->polygon.vertices;
                uint32 edge_idx;
                vertex_count = face->polygon.vertex_count;
                normal_y = face->polygon.normal->vy;
                for (edge_idx = 0; (sint32)edge_idx < vertex_count; ++edge_idx, ++slot)
                {
                    uint32 kind = mask >> (2 * edge_idx & 31) & 3;
                    if (kind)
                    {
                        uint32 stored_count = actor_edge_state.count;
                        uint32 next_vertex = edge_idx + 1;
                        ACTOR_EDGE *edge, *peer;
                        SVECTOR *const *start_vertex, *const *end_vertex;
                        uint32 peer_idx = 0;
                        uint32 start_x;
                        VEC3 normal;
                        if ((sint32)stored_count >= 32)
                            return;
                        edge = &actor_edge_state.edges[stored_count];
                        if (next_vertex == (uint32)vertex_count)
                            next_vertex = 0;
                        start_vertex = normal_y > 2048 ? slot : face->polygon.vertices + next_vertex;
                        end_vertex = normal_y > 2048 ? face->polygon.vertices + next_vertex : slot;
                        edge->start.u[0] = (*start_vertex)->vx;
                        edge->start.u[1] = (*start_vertex)->vy;
                        edge->start.u[2] = (*start_vertex)->vz;
                        edge->end.u[0] = (*end_vertex)->vx;
                        edge->end.u[1] = (*end_vertex)->vy;
                        edge->end.u[2] = (*end_vertex)->vz;
                        edge->delta.u[0] = edge->end.u[0] - edge->start.u[0];
                        edge->delta.u[1] = edge->end.u[1] - edge->start.u[1];
                        edge->delta.u[2] = edge->end.u[2] - edge->start.u[2];
                        stored_count = actor_edge_state.count;
                        if ((sint32)stored_count > 0)
                        {
                            start_x = edge->start.u[0];
                            peer = actor_edge_state.edges;
                            do
                            {
                                uint32 coord = peer->start.u[0];
                                uint32 component;
                                if (coord == start_x)
                                {
                                    for (component = 1; component < 6; ++component)
                                    {
                                        coord = component < 3 ? peer->start.u[component] : peer->end.u[component - 3];
                                        if (coord != (component < 3 ? edge->start.u[component] : edge->end.u[component - 3]))
                                            break;
                                    }
                                    if (component == 6)
                                        break;
                                }
                                ++peer_idx;
                                ++peer;
                            } while ((sint32)peer_idx < (sint32)stored_count);
                            if ((sint32)peer_idx < (sint32)actor_edge_state.count)
                                continue;
                        }
                        normal.u[0] = 0 - edge->delta.u[2];
                        normal.u[1] = 0;
                        normal.u[2] = edge->delta.u[0];
                        GTEMath_VectorNormal(&normal, &normal);
                        edge->normal.u[0] = normal.u[0];
                        edge->normal.u[1] = normal.u[1];
                        edge->normal.u[2] = normal.u[2];
                        edge->kind = kind;
                        actor_edge_state.count += 1;
                    }
                }
            }
        }
    }
    anim = actor->character_animation;
    if ((uint32)anim->mode.kind == 4)
        extended = 1;
    else
    {
        if (anim->flags[0] & 0x1000 || (uint32)anim->mode.kind == 10 || anim->flags[0] & 0x8000 || (uint32)anim->mode.kind == 12)
            extended = 1;
    }
    edge_count = actor_edge_state.count;
    actor_edge_state.probes[0].count = 0;
    if ((sint32)edge_count > 0)
    {
        idx = 0;
        ACTOR_EDGE *edge = actor_edge_state.edges;
        do
        {
            actor_edge_bucket_low(&actor_edge_state, edge, (uint8)extended);
            ++idx;
            ++edge;
        } while ((sint32)idx < (sint32)actor_edge_state.count);
    }
    actor_edges_emit_quads(actor, &actor_edge_state.probes[0], (uint8)extended);
}

static void actor_edges_update(GAME_OBJECT *actor, uint32 mode)
{
    ACTOR_MOVEMENT *movement;
    ACTOR_EDGE *edge;
    uint8 *processed;
    VEC3 pos;
    uint32 motion_q12, facing_z, idx, edge_count, motion0, motion1, motion_x_q12;
    uint32 step;
    FUNCTION_MARKER(0x8008AD30, "SCUS_942.40");
    if (!actor_edge_state.processed)
    {
        actor_edge_state.processed = 1;
        movement = actor->movement;
        pos.u[0] = movement->translation.cur[0].u[0];
        pos.u[1] = movement->translation.cur[0].u[1];
        pos.u[2] = movement->translation.cur[0].u[2];
        for (idx = 0; idx < 3; ++idx)
        {
            actor_edge_state.pos.u[idx] = pos.u[idx];
        }
        actor_edge_state.pos.u[3] = movement->translation.cur[0].u[3];
        actor_edge_state.reference_y = FriendlyGobjGetReferenceY(actor, 0);
        actor_edge_state.facing.u[0] = actor->animation->frame->world.m[0][2];
        actor_edge_state.facing.u[1] = actor->animation->frame->world.m[1][2];
        facing_z = actor->animation->frame->world.m[2][2];
        actor_edge_state.facing.u[1] = 0 - actor_edge_state.facing.u[1];
        actor_edge_state.facing.u[2] = facing_z;
        motion_x_q12 = actor->movement->translation.next[2].u[0] + actor->movement->translation.next[3].u[0];
        actor_edge_state.vel.u[0] = motion_x_q12;
        for (idx = 1; idx < 3; ++idx)
        {
            movement = actor->movement;
            motion0 = movement->translation.next[2].u[idx];
            motion1 = movement->translation.next[3].u[idx];
            actor_edge_state.vel.u[idx] = motion0 + motion1;
        }
        motion_q12 = motion_x_q12;
        for (idx = 0; idx < 3; ++idx)
        {
            if ((sint32)motion_q12 < 0)
                step = 0 - (uint32)((sint32)(0 - motion_q12) >> 12);
            else
                step = (sint32)motion_q12 >> 12;
            if (idx < 2)
                motion_q12 = actor_edge_state.vel.u[1 + idx];
            actor_edge_state.vel.u[idx] = step;
        }
        actor_edges_merge(&actor_edge_state);
        edge_count = actor_edge_state.count;
        for (idx = 0; idx < 5; ++idx)
        {
            actor_edge_state.probes[idx].processed = 0;
        }
        for (idx = 0; idx < 5; ++idx)
        {
            actor_edge_state.probes[idx].count = 0;
        }
        idx = 0;
        edge = actor_edge_state.edges;
        if ((sint32)edge_count > 0)
        {
            do
            {
                actor_edge_bucket_height(&actor_edge_state, edge);
                edge_count = actor_edge_state.count;
                ++idx;
                ++edge;
            } while ((sint32)idx < (sint32)edge_count);
        }
    }
    if (mode - 3 >= 5)
        return;
    processed = &actor_edge_state.probes[mode - 3].processed;
    if (*processed)
        return;
    *processed = 1;
    switch (mode)
    {
        case 3:
            actor_edge_select_low(actor, &actor_edge_state);
            break;
        case 4:
            GameSysRestartLevel();
            break;
        case 5:
            LevelDoRestart(actor, &actor_edge_state);
            break;
        case 6:
            actor_edge_select_upper(actor, &actor_edge_state);
            break;
        case 7:
            actor_edge_select_top(actor, &actor_edge_state);
            break;
    }
}

sint32 FriendlyGobjGetFoundEdge(GAME_OBJECT *actor, uint32 bit, uint8 publish)
{
    uint32 mode = bit, filter = 0;
    ACTOR_EDGE *sel = NULL;
    ACTOR_MOVEMENT *movement;
    CHARACTER_MOVEMENT *character;
    VEC4 *dst;
    uint32 vector;
    VEC4 snapshot;
    const VEC4 *src;
    FUNCTION_MARKER(0x8008B164, "SCUS_942.40");
    if (bit == 15)
    {
        filter = 1;
        mode = 6;
    }
    else if (bit == 14)
    {
        filter = 2;
        mode = 6;
    }
    else if (bit == 6)
        filter = 3;
    actor_edges_update(actor, mode);
    movement = actor->movement;
    if (!(movement->flags & (uint32)1 << (mode & 31)) || !actor || !movement)
        return 0;
    character = movement->character;
    if (!character)
        return 0;
    switch (mode)
    {
        case 3:
            sel = actor_edge_state.probes[0].sel;
            break;
        case 4:
            sel = actor_edge_state.probes[1].sel;
            break;
        case 5:
            sel = actor_edge_state.probes[2].sel;
            break;
        case 6:
            if (filter == 1 && actor->movement->flags & 0x8000 || filter == 2 && actor->movement->flags & 0x4000 || filter == 3)
                sel = actor_edge_state.probes[3].sel;
            break;
        case 7:
            sel = actor_edge_state.probes[4].sel;
            break;
    }
    if (!sel)
        return 0;
    if (publish)
    {
        for (vector = 0; vector < 3; ++vector)
        {
            src = vector == 0 ? &sel->start : vector == 1 ? &sel->delta : &sel->normal;
            snapshot = *src;
            dst = vector == 0 ? &character->edge_origin : vector == 1 ? &character->edge_dir : &character->edge_normal;
            *dst = snapshot;
        }
    }
    return 1;
}

void actor_edges_collect(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8008B410, "SCUS_942.40");
    actor_edges_collect_core(actor);
}

/* retained MAP candidate for the no-op low-band hook */
static void GameSysRestartLevel(void)
{
    FUNCTION_MARKER(0x8008A3B4, "SCUS_942.40");
}

#include <stdio.h>
#include <stdlib.h>

static uint32 MovementGobjLookAtFrame(GAME_OBJECT *actor, const MATRIX *matrix, uint32 twist);

static sint32 movement_update_character(GAME_OBJECT *actor, ACTOR_MOVEMENT *captured_movement);

/* main 80103f04: fixed-point gravity */
static const VEC3 movement_gravity = {
    .u = {0, 0xFFFFD6EA, 0}
};

/* main 80011f30: reset vector including its fourth word */
const VEC4 movement_zero = {
    .u = {0, 0, 0, 0}
};

GAME_OBJECT *movement_head;
NPC_MOVEMENT_SLOT npc_movement_slots[NPC_MOVEMENT_SLOT_COUNT];
NPC_SLOT_CURSOR npc_slot_cursor;

enum
{
    MOVEMENT_REQUEST_CAPACITY = 30
};

typedef struct
{
    uint16 count;
    GAME_OBJECT *actors[MOVEMENT_REQUEST_CAPACITY];
} MOVEMENT_REQUESTS;

static MOVEMENT_REQUESTS movement_requests;
static const VEC4 movement_request_clear = {
    .u = {0, 0, 0, 0}
};

static sint32 height(GAME_OBJECT *entity);
static sint32 support(GAME_OBJECT *entity);
static sint32 lean(GAME_OBJECT *actor);

void movement_requests_reset(void)
{
    movement_requests = (MOVEMENT_REQUESTS){0};
}

uint32 GameSysRequestMove(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80016D34, "SCUS_942.40");
    uint16 count;
    sint32 offset;
    if ((sint16)movement_requests.count >= 30)
        EGSDebugAssert(1, NULL, diagnostic_file_game, 415);
    count = movement_requests.count;
    if (count >= MOVEMENT_REQUEST_CAPACITY)
    {
        DEBUG_OUTPUT(fputs("SF movement request queue capacity exceeded\n", stderr));
        abort();
    }
    offset = 4 * (sint16)count;
    movement_requests.count = (uint16)(count + 1);
    movement_requests.actors[count] = actor;
    return offset;
}

static void movement_apply_request(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80016DA0, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = actor->movement;
    FRAME *frame;
    VEC3 pos;
    if (!movement)
        return;
    if (!movement->move_request.u[0] && !movement->move_request.u[1] && !movement->move_request.u[2])
        return;
    frame = actor->animation->frame;
    pos.u[0] = frame->world.t[0];
    pos.u[1] = frame->world.t[1];
    pos.u[2] = frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    pos.u[0] += movement->move_request.u[0];
    pos.u[1] += movement->move_request.u[1];
    pos.u[2] += movement->move_request.u[2];
    frame_set_position(frame, NULL, &pos);
}

sint32 GameSysProcessMoveRequests(void)
{
    FUNCTION_MARKER(0x80016E68, "SCUS_942.40");
    sint32 count = (sint16)movement_requests.count;
    uint32 idx = 0;
    if (count <= 0)
        return count;
    do
    {
        movement_apply_request(movement_requests.actors[(sint16)idx]);
        ++idx;
    } while ((sint16)idx < (sint16)movement_requests.count);
    return (sint32)(idx << 16);
}

sint32 GameSysClearMoveRequests(void)
{
    FUNCTION_MARKER(0x80016EDC, "SCUS_942.40");
    const VEC4 clear = movement_request_clear;
    sint32 reply = (sint16)movement_requests.count;
    uint32 idx = 0;
    if (reply > 0)
    {
        do
        {
            GAME_OBJECT *actor = movement_requests.actors[(sint16)idx];
            ACTOR_MOVEMENT *movement;
            ++idx;
            movement = actor->movement;
            movement->move_request = clear;
        } while ((sint16)idx < (sint16)movement_requests.count);
        reply = idx << 16;
    }
    movement_requests_reset();
    return reply;
}

sint32 GameSysInitMoveInfo(ACTOR_MOVEMENT **output)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x80016A64, "SCUS_942.40");
    movement = memory_alloc(sizeof(*movement));
    *output = movement;
    if (!movement)
        return 0;
    movement->path_point = 0;
    (*output)->path_reverse = 0;
    (*output)->path_speed = 0;
    (*output)->move_request.u[0] = 0;
    (*output)->move_request.u[1] = 0;
    (*output)->move_request.u[2] = 0;
    return 1;
}

sint32 PhysicsGobjBasicInit(GAME_OBJECT *actor, sint32 scale, uint8 enabled)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x800223E0, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    movement->physics_scale = scale;
    movement = actor->movement;
    movement->physics_enabled = enabled;
    return 1;
}

static sint32 PhysicsGobjInit(GAME_OBJECT *actor, sint32 scale, uint8 enabled)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x80022418, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    if (!movement->physics_attached)
        movement->physics_attached = 1;
    PhysicsGobjBasicInit(actor, scale, enabled);
    return 1;
}

static uint32 PhysicsGobjUpdate(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    uint32 acc, gravity;
    FUNCTION_MARKER(0x800224AC, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement || !movement->physics_attached)
        return 0;
    if (movement->physics_enabled == 1)
    {
        acc = movement->translation.next[3].u[0];
        gravity = movement_gravity.u[0];
        movement->translation.next[3].u[0] = acc + gravity;
        movement = actor->movement;
        gravity = movement_gravity.u[1];
        acc = movement->translation.next[3].u[1];
        movement->translation.next[3].u[1] = acc + gravity;
        movement = actor->movement;
        gravity = movement_gravity.u[2];
        acc = movement->translation.next[3].u[2];
        movement->translation.next[3].u[2] = acc + gravity;
    }
    return 1;
}

sint32 MovementGobjInit(GAME_OBJECT *actor, MATRIX *matrix, const VEC3 *pos, const VEC3 *angles, uint8 link)
{
    ACTOR_MOVEMENT *movement;
    MOVEMENT_RESET request;
    FUNCTION_MARKER(0x80048884, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
    {
        movement = memory_alloc(sizeof(*movement));
        actor->movement = movement;
        if (!movement)
            return 0;
    }
    PhysicsGobjBasicInit(actor, -1, 0);
    movement = actor->movement;
    movement->collision_mode = 0;
    movement = actor->movement;
    movement->sleep_limit = 0;
    movement = actor->movement;
    movement->sleep_count = 0;
    movement = actor->movement;
    movement->path_point = 0;
    movement->path_ticks = 0;
    movement->path_reverse = 0;
    for (uint32 idx = 0; idx < 4; ++idx)
    {
        movement->move_request.u[idx] = 0;
    }
    movement = actor->movement;
    movement->character = NULL;
    movement = actor->movement;
    movement->physics_attached = 0;
    movement = actor->movement;
    movement->collision = NULL;
    movement = actor->movement;
    movement->next = NULL;
    if (link == 1)
        MovementAddGobj(actor);
    if (matrix)
    {
        request.mode = 0;
        request.matrix = matrix;
    }
    else
    {
        request.mode = 2;
        request.pos = pos;
        request.rot.angles = angles;
    }
    MovementGobjReset(actor, &request);
    return 1;
}

void MovementGobjReset(GAME_OBJECT *actor, const MOVEMENT_RESET *request)
{
    ACTOR_MOVEMENT *movement;
    FRAME *frame;
    uint32 idx, coeff;
    VEC4 pos, angles;
    uint16 basis[9];
    FUNCTION_MARKER(0x80048628, "SCUS_942.40");
    if (!actor)
        return;
    movement = actor->movement;
    if (!movement)
        return;
    frame = actor->animation->frame;
    switch ((request->mode))
    {
        case 0u:
            if (request->matrix)
            {
                MATRIX matrix;
                if (frame)
                    memcpy(&matrix, request->matrix, sizeof(matrix));
                frame_set_matrix(frame, NULL, &matrix);
                if (frame)
                    memcpy(request->matrix, &matrix, sizeof(matrix));
            }
            break;
        case 1u:
            if (request->pos)
                frame_set_position(frame, NULL, request->pos);
            if (request->rot.matrix)
                frame_set_rotation_matrix(frame, NULL, request->rot.matrix);
            break;
        case 2u:
            if (request->pos)
                frame_set_position(frame, NULL, request->pos);
            if (request->rot.angles)
                frame_set_rotation_yxz(frame, NULL, request->rot.angles);
            break;
        case 3u:
            if (request->pos)
                frame_set_position(frame, NULL, request->pos);
            if (request->rot.dir)
                frame_set_orientation(frame, NULL, request->rot.dir, request->twist);
            break;
    }
    if (frame->node)
        frame_update_hierarchy(frame);
    pos.u[0] = frame->world.t[0];
    pos.u[1] = frame->world.t[1];
    pos.u[2] = frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    pos.u[3] = 0;
    MovementBasicInfoReset(&movement->translation, &pos);
    for (idx = 0; idx < 9; ++idx)
    {
        coeff = (uint16)frame->world.m[idx / 3][idx % 3];
        basis[idx] = (uint16)((idx & 1) ? 0 - coeff : coeff);
    }
    angles.u[3] = 0;
    EGSGeometry_RotationMatrixToAngleYXZ(basis, &angles.xyz);
    MovementBasicInfoReset(&movement->rotation, &angles);
    movement->reset_requested = 0;
    support(actor);
    movement->contact_updated = 0;
    movement->flags = 0;
    movement->contact_position.u[0] = 0;
    movement->contact_position.u[1] = 0;
    movement->contact_position.u[2] = 0;
    movement->contact_normal.u[0] = 0;
    movement->contact_normal.u[1] = 4096;
    movement->contact_normal.u[2] = 0;
    movement->floor_height = 0x80000001;
}

void SYSMovementInit(void)
{
    FUNCTION_MARKER(0x800489EC, "SCUS_942.40");
    movement_head = NULL;
}

uint32 MovementAddGobj(GAME_OBJECT *actor)
{
    GAME_OBJECT *node, *head;
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x800489F8, "SCUS_942.40");
    if (!actor || !actor->movement)
        return 0;
    node = movement_head;
    if (!node)
    {
        /* sf-movement-empty-head-stale-link repair */
        actor->movement->next = NULL;
        movement_head = actor;
        return 1;
    }
    do
    {
        if (node == actor)
            return 0;
        node = node->movement->next;
    } while (node);
    movement = actor->movement;
    head = movement_head;
    movement_head = actor;
    movement->next = head;
    return 1;
}

sint32 MovementRemoveGobj(GAME_OBJECT *actor)
{
    GAME_OBJECT *node, *prev = NULL, *next;
    ACTOR_MOVEMENT *prev_movement;
    FUNCTION_MARKER(0x80048A70, "SCUS_942.40");
    if (!actor || !actor->movement)
        return 0;
    node = movement_head;
    while (node != actor)
    {
        if (!node)
            return 0;
        prev = node;
        node = prev->movement->next;
    }
    if (prev)
    {
        prev_movement = prev->movement;
        next = actor->movement->next;
        prev_movement->next = next;
    }
    else
    {
        next = actor->movement->next;
        movement_head = next;
    }
    return 1;
}

static sint32 height(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80048B0C, "SCUS_942.40");
    ANIMATION *anim;
    ACTOR_MOVEMENT *movement;
    uint32 x, y, z;
    VEC4 pos;
    uint32 min_y, max_y;
    uint32 idx;
    if (actor->runtime_flags[2] - 1u >= 2)
        goto fallback;
    anim = actor->animation;
    if (!(anim->master->flags & 0x400000))
        goto fallback;
    if (anim->flags[0] & 0x10)
        goto fallback;
    movement = actor->movement;
    if (!movement)
        goto copy_position;
    y = anim->parts[0]->world.t[1];
    min_y = max_y = 0 - y;
    for (idx = 1; idx < 15; ++idx)
    {
        y = (actor->animation)->parts[idx]->world.t[1];
        y = 0 - y;
        if ((sint32)y < (sint32)min_y)
            min_y = y;
        else if ((sint32)y > (sint32)max_y && idx != 8 && idx != 2 && idx != 9 && idx != 3 && idx != 7 && idx != 1 && idx != 10 && idx != 4)
            max_y = y;
    }
    movement = actor->movement;
    x = movement->translation.cur[0].u[0];
    movement->bounds[0].u[0] = x;
    movement = actor->movement;
    movement->bounds[0].u[1] = min_y;
    movement = actor->movement;
    z = movement->translation.cur[0].u[2];
    movement->bounds[0].u[2] = z;
    movement = actor->movement;
    x = movement->translation.cur[0].u[0];
    movement->bounds[1].u[0] = x;
    movement = actor->movement;
    movement->bounds[1].u[1] = max_y;
    movement = actor->movement;
    z = movement->translation.cur[0].u[2];
    movement->bounds[1].u[2] = z;
    return 1;
fallback:
    movement = actor->movement;
copy_position:
    pos = movement->translation.cur[0];
    movement = actor->movement;
    movement->bounds[0] = pos;
    movement = actor->movement;
    movement->bounds[1] = pos;
    return 1;
}

static sint32 support(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    FRAME *frame;
    uint32 coeff, idx;
    VEC4 bounds[2];
    uint32 min_y, max_y;
    MATRIX matrix;
    VEC3 lowest;
    VEC3S corners[8];
    FUNCTION_MARKER(0x80048D58, "SCUS_942.40");
    movement = actor->movement;
    if (actor->runtime_flags[2] - 1u < 2)
        return height(actor);
    if (movement->collision_mode != 3)
        return 3;
    frame = actor->animation->frame;
    memset(&matrix, 0, sizeof(matrix));
    for (idx = 0; idx < 9; ++idx)
    {
        coeff = (uint16)frame->world.m[idx / 3][idx % 3];
        matrix.m[idx / 3][idx % 3] = (sint16)(uint16)((idx & 1) ? 0 - coeff : coeff);
    }
    matrix.t[0] = frame->world.t[0];
    matrix.t[1] = 0u - frame->world.t[1];
    matrix.t[2] = frame->world.t[2];
    animation_get_bounds(actor->animation, bounds);
    min_y = 0 - bounds[1].u[1];
    max_y = 0 - bounds[0].u[1];
    bounds[0].u[1] = min_y;
    bounds[1].u[1] = max_y;
    EGSGeometry_GetBoxPoints(bounds, corners, &matrix);
    lowest.v[0] = corners[0].v[0];
    lowest.v[1] = corners[0].v[1];
    lowest.v[2] = corners[0].v[2];
    for (idx = 1; idx < 8; ++idx)
    {
        if (corners[idx].v[1] < lowest.v[1])
        {
            lowest.v[0] = corners[idx].v[0];
            lowest.v[1] = corners[idx].v[1];
            lowest.v[2] = corners[idx].v[2];
        }
    }
    movement->bounds[0].u[0] = lowest.v[0];
    movement->bounds[0].u[1] = lowest.v[1];
    movement->bounds[0].u[2] = lowest.v[2];
    movement->bounds[0].u[3] = 0;
    return lowest.v[0];
}

static uint32 movement_fixed_step(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - ((sint32)(0 - value) >> 12);
    return value >> 12;
}

static uint32 movement_wrap_angle(uint32 angle)
{
    if ((sint32)angle > 2048)
        return angle - 4096;
    if ((sint32)angle < -2048)
        return angle + 4096;
    return angle;
}

sint32 MovementGobjUpdatePosition(GAME_OBJECT *actor, sint8 translate, sint8 rotate)
{
    FUNCTION_MARKER(0x80048F3C, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = actor->movement;
    VEC4 zero;
    VEC4 pos, angles;
    VEC4 step, turn;
    uint32 idx;
    FRAME *frame;
    for (idx = 0; idx < 4; ++idx)
    {
        zero.u[idx] = movement_zero.u[idx];
    }
    if (translate)
    {
        for (idx = 0; idx < 4; ++idx)
        {
            pos.u[idx] = movement->translation.next[0].u[idx];
        }
        for (idx = 0; idx < 4; ++idx)
        {
            step.u[idx] = movement->translation.next[1].u[idx];
        }
        for (idx = 0; idx < 4; ++idx)
        {
            movement->translation.cur[1].u[idx] = step.u[idx];
        }
        if (step.u[0] || step.u[1] || step.u[2])
        {
            for (idx = 0; idx < 3; ++idx)
            {
                pos.u[idx] += movement_fixed_step(step.u[idx]);
            }
            for (idx = 0; idx < 4; ++idx)
            {
                movement->translation.next[0].u[idx] = pos.u[idx];
            }
        }
        if (pos.u[0] != movement->translation.cur[0].u[0] || pos.u[1] != movement->translation.cur[0].u[1] || pos.u[2] != movement->translation.cur[0].u[2])
        {
            frame = actor->animation->frame;
            frame_set_position(frame, NULL, &pos.xyz);
            for (idx = 0; idx < 4; ++idx)
            {
                movement->translation.cur[0].u[idx] = pos.u[idx];
            }
        }
        for (idx = 0; idx < 4; ++idx)
        {
            movement->translation.next[1].u[idx] = zero.u[idx];
        }
    }
    if (!(uint8)rotate)
        return 1;
    for (idx = 0; idx < 4; ++idx)
    {
        angles.u[idx] = movement->rotation.next[0].u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        turn.u[idx] = movement->rotation.next[1].u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        movement->rotation.cur[1].u[idx] = turn.u[idx];
    }
    if (turn.u[0] || turn.u[1] || turn.u[2])
    {
        for (idx = 0; idx < 3; ++idx)
        {
            angles.u[idx] = movement_wrap_angle(angles.u[idx] + movement_fixed_step(turn.u[idx]));
        }
        for (idx = 0; idx < 4; ++idx)
        {
            movement->rotation.next[0].u[idx] = angles.u[idx];
        }
    }
    for (idx = 0; idx < 4; ++idx)
    {
        angles.u[idx] = movement->rotation.next[0].u[idx];
    }
    if (angles.u[0] != movement->rotation.cur[0].u[0] || angles.u[1] != movement->rotation.cur[0].u[1] || angles.u[2] != movement->rotation.cur[0].u[2])
    {
        frame = actor->animation->frame;
        frame_set_rotation_yxz(frame, NULL, &angles.xyz);
        for (idx = 0; idx < 4; ++idx)
        {
            movement->rotation.cur[0].u[idx] = angles.u[idx];
        }
    }
    for (idx = 0; idx < 4; ++idx)
    {
        movement->rotation.next[1].u[idx] = zero.u[idx];
    }
    return 1;
}

sint32 MovementGobjUpdateVelocity(GAME_OBJECT *actor, sint8 translate, uint8 rotate)
{
    FUNCTION_MARKER(0x800493F0, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = actor->movement;
    MOTION_STATE *motion;
    VEC4 zero, vel, acc;
    uint32 idx, kind;
    for (idx = 0; idx < 4; ++idx)
    {
        zero.u[idx] = movement_zero.u[idx];
    }
    for (kind = 0; kind < 2; ++kind)
    {
        if (!(kind ? rotate : (uint8)translate))
            continue;
        motion = kind ? &movement->rotation : &movement->translation;
        for (idx = 0; idx < 4; ++idx)
        {
            vel.u[idx] = motion->next[2].u[idx];
        }
        for (idx = 0; idx < 4; ++idx)
        {
            acc.u[idx] = motion->next[3].u[idx];
        }
        if (acc.u[0] || acc.u[1] || acc.u[2])
        {
            for (idx = 0; idx < 3; ++idx)
            {
                vel.u[idx] += acc.u[idx];
            }
            for (idx = 0; idx < 4; ++idx)
            {
                motion->next[2].u[idx] = vel.u[idx];
            }
        }
        for (idx = 0; idx < 4; ++idx)
        {
            motion->cur[2].u[idx] = vel.u[idx];
        }
        for (idx = 0; idx < 4; ++idx)
        {
            motion->cur[3].u[idx] = acc.u[idx];
        }
        for (idx = 0; idx < 4; ++idx)
        {
            motion->next[3].u[idx] = zero.u[idx];
        }
    }
    return 1;
}

static void movement_accumulate(MOTION_STATE *motion)
{
    uint32 step_x = motion->next[1].u[0];
    uint32 vel_x = motion->next[2].u[0];
    uint32 step_y = motion->next[1].u[1];
    uint32 vel_y = motion->next[2].u[1];
    uint32 step_z, vel_z;
    motion->next[1].u[0] = step_x + vel_x;
    step_z = motion->next[1].u[2];
    vel_z = motion->next[2].u[2];
    motion->next[1].u[1] = step_y + vel_y;
    step_x = motion->next[1].u[0];
    uint32 acc_x = motion->next[3].u[0];
    motion->next[1].u[2] = step_z + vel_z;
    step_y = motion->next[1].u[1];
    uint32 acc_y = motion->next[3].u[1];
    motion->next[1].u[0] = step_x + acc_x;
    step_z = motion->next[1].u[2];
    uint32 acc_z = motion->next[3].u[2];
    motion->next[1].u[1] = step_y + acc_y;
    motion->next[1].u[2] = step_z + acc_z;
}

sint32 MovementGobjUpdateMovement(GAME_OBJECT *actor, sint8 translate, uint8 rotate)
{
    FUNCTION_MARKER(0x80049690, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = actor->movement;
    if (translate)
        movement_accumulate(&movement->translation);
    if (rotate)
        movement_accumulate(&movement->rotation);
    return 1;
}

static void iMovementUpdate1(void)
{
    FUNCTION_MARKER(0x80049774, "SCUS_942.40");
    GAME_OBJECT *actor = movement_head;
    while (actor)
    {
        ANIMATION *anim = actor->animation;
        ACTOR_MOVEMENT *movement = actor->movement;
        uint32 reset = 0;
        if (anim->master->flags & 0x400000)
        {
            if (anim->flags[0] & 0x10 || !movement)
                reset = 1;
        }
        if (!reset && movement->reset_requested)
            reset = 1;
        if (reset)
            MovementBasicInfoReset(&movement->rotation, NULL);
        else
        {
            MovementGobjUpdatePosition(actor, 0, 1);
            MovementGobjUpdateVelocity(actor, 0, 1);
            MovementGobjUpdateMovement(actor, 0, 1);
        }
        actor = movement->next;
    }
}

static void iMovementUpdate1_1(void)
{
    FRAME *frame;
    ACTOR_MOVEMENT *movement;
    GAME_OBJECT *node;
    FUNCTION_MARKER(0x80049854, "SCUS_942.40");
    node = movement_head;
    while (node)
    {
        frame = node->animation->frame;
        movement = node->movement;
        if (frame->node)
            frame_update_hierarchy(frame);
        node = movement->next;
    }
}

static void iMovementUpdate1_2(void)
{
    FRAME *frame;
    uint32 idx, coeff;
    VEC4 bounds[2];
    uint32 min_y, max_y;
    ACTOR_MOVEMENT *movement;
    GAME_OBJECT *node;
    VEC3 lowest;
    VEC3S corners[8];
    MATRIX matrix;
    FUNCTION_MARKER(0x800498B4, "SCUS_942.40");
    node = movement_head;
    while (node)
    {
        movement = node->movement;
        if (node->runtime_flags[2] - 1u < 2)
            height(node);
        else if (movement->collision_mode == 3)
        {
            frame = node->animation->frame;
            memset(&matrix, 0, sizeof(matrix));
            for (idx = 0; idx < 9; ++idx)
            {
                coeff = (uint16)frame->world.m[idx / 3][idx % 3];
                matrix.m[idx / 3][idx % 3] = (sint16)(uint16)((idx & 1) ? 0 - coeff : coeff);
            }
            matrix.t[0] = frame->world.t[0];
            matrix.t[1] = 0u - frame->world.t[1];
            matrix.t[2] = frame->world.t[2];
            animation_get_bounds(node->animation, bounds);
            min_y = 0 - bounds[1].u[1];
            max_y = 0 - bounds[0].u[1];
            bounds[0].u[1] = min_y;
            bounds[1].u[1] = max_y;
            EGSGeometry_GetBoxPoints(bounds, corners, &matrix);
            lowest.v[0] = corners[0].v[0];
            lowest.v[1] = corners[0].v[1];
            lowest.v[2] = corners[0].v[2];
            for (idx = 1; idx < 8; ++idx)
            {
                if (corners[idx].v[1] < lowest.v[1])
                {
                    lowest.v[0] = corners[idx].v[0];
                    lowest.v[1] = corners[idx].v[1];
                    lowest.v[2] = corners[idx].v[2];
                }
            }
            movement->bounds[0].u[0] = lowest.v[0];
            movement->bounds[0].u[1] = lowest.v[1];
            movement->bounds[0].u[2] = lowest.v[2];
            movement->bounds[0].u[3] = 0;
        }
        node = movement->next;
    }
}

static void iMovementUpdate5(void)
{
    ACTOR_MOVEMENT *movement;
    GAME_OBJECT *node;
    FUNCTION_MARKER(0x80049ACC, "SCUS_942.40");
    node = movement_head;
    while (node)
    {
        movement = node->movement;
        if (movement->collision)
            actor_edges_collect(node);
        node = movement->next;
    }
}

static void iMovementUpdate3(void)
{
    FUNCTION_MARKER(0x80049B24, "SCUS_942.40");
    GAME_OBJECT *actor = movement_head;
    uint32 gravity, acc;
    ACTOR_MOVEMENT *gravity_motion;
    ACTOR_MOVEMENT *motion;
    while (actor)
    {
        motion = actor->movement;
        if (actor->animation->master->flags & 0x400000 && (actor->animation->flags[0] & 0x10 || !motion) || motion->reset_requested)
        {
            MovementBasicInfoReset(&motion->translation, NULL);
            motion->flags = 0;
            motion->contact_updated = 0;
        }
        else
        {
            if (motion->collision_mode)
            {
                if (motion->collision)
                    CollisionGobjUpdate(actor);
                else if (actor->runtime_flags[2] - 1u >= 2)
                    CollisionGobjBasicUpdate_NonHuman(actor);
                else
                    CollisionGobjBasicUpdate_Human(actor);
            }
            else
            {
                MovementGobjUpdatePosition(actor, 1, 0);
                MovementGobjUpdateVelocity(actor, 1, 0);
                MovementGobjUpdateMovement(actor, 1, 0);
            }
            motion->contact_updated = 1;
        }
        if (motion->physics_attached)
            PhysicsGobjUpdate(actor);
        else if (motion->physics_enabled && (!motion->collision || actor->animation->flags[2] & 2))
        {
            gravity_motion = actor->movement;
            gravity = movement_gravity.u[0];
            acc = gravity_motion->translation.next[3].u[0];
            gravity_motion->translation.next[3].u[0] = acc + gravity;
            gravity_motion = actor->movement;
            gravity = movement_gravity.u[1];
            acc = gravity_motion->translation.next[3].u[1];
            gravity_motion->translation.next[3].u[1] = acc + gravity;
            gravity_motion = actor->movement;
            gravity = movement_gravity.u[2];
            acc = gravity_motion->translation.next[3].u[2];
            gravity_motion->translation.next[3].u[2] = acc + gravity;
        }
        actor = motion->next;
    }
}

static void iMovementUpdate4(void)
{
    FUNCTION_MARKER(0x80049D20, "SCUS_942.40");
    GAME_OBJECT *actor = movement_head;
    while (actor)
    {
        ACTOR_MOVEMENT *movement = actor->movement;
        if (movement->collision)
        {
            frame_update_hierarchy(actor->animation->frame);
            height(actor);
            FriendlyGobjUpdateAfterCollision(actor);
        }
        actor = movement->next;
    }
}

static void movement_react(void)
{
    ACTOR_MOVEMENT *movement;
    GAME_OBJECT *node;
    FUNCTION_MARKER(0x80049DCC, "SCUS_942.40");
    node = movement_head;
    while (node)
    {
        movement = node->movement;
        if (node->character_animation)
            movement_update_character(node, movement);
        node = movement->next;
    }
}

static void iMovementUpdate7(void)
{
    FUNCTION_MARKER(0x80049E1C, "SCUS_942.40");
    GAME_OBJECT *actor = movement_head;
    while (actor)
    {
        ACTOR_MOVEMENT *movement = actor->movement;
        GAME_OBJECT *next = movement->next;
        if (movement->sleep_limit)
        {
            uint32 quiet = 0;
            uint32 inactive = 0;
            if (movement->contact_updated && movement->flags & 0x100000 || !movement->physics_enabled)
            {
                quiet = movement->translation.cur[2].u[0] + 0x2000 < 0x4001 && movement->translation.cur[2].u[1] + 0x2000 < 0x4001 && movement->translation.cur[2].u[2] + 0x2000 < 0x4001 && movement->rotation.cur[2].u[0] + 0x2000 < 0x4001 && movement->rotation.cur[2].u[1] + 0x2000 < 0x4001 && movement->rotation.cur[2].u[2] + 0x2000 < 0x4001;
            }
            if (quiet)
            {
                ANIMATION *anim = actor->animation;
                if (anim->master->flags & 0x400000)
                {
                    if (anim->flags[0] & 0x10 || !actor->movement)
                        inactive = 1;
                }
                if (!inactive && movement->reset_requested)
                    inactive = 1;
            }
            if (!quiet || inactive)
                movement->sleep_count = 0;
            else
            {
                movement->sleep_count = (uint8)(movement->sleep_count + 1);
            }
            {
                if ((uint32)movement->sleep_count >= (uint32)movement->sleep_limit)
                    MovementRemoveGobj(actor);
            }
        }
        actor = next;
    }
}

sint32 MovementGobjRegisterCharacterMovement(GAME_OBJECT *actor, const VEC4 *dir, sint32 mode)
{
    ACTOR_MOVEMENT *movement;
    CHARACTER_MOVEMENT *character;
    FUNCTION_MARKER(0x8004A18C, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    character = movement->character;
    if (!character)
        return 0;
    if (dir)
    {
        character->dir = *dir;
    }
    else
    {
        character->dir.u[0] = 0;
        character->dir.u[1] = 0;
        character->dir.u[2] = 0;
    }
    if (!character->dir.u[0] && !character->dir.u[1] && !character->dir.u[2])
        mode = 5;
    character->prev_mode = character->mode;
    character->mode = mode;
    return 1;
}

sint32 MovementGobjInitCAS(GAME_OBJECT *actor, sint32 turn_rate0, sint32 turn_rate1)
{
    ACTOR_MOVEMENT *movement;
    CHARACTER_MOVEMENT **character_slot;
    CHARACTER_MOVEMENT *character;
    FUNCTION_MARKER(0x8004A240, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    character_slot = &movement->character;
    if (!*character_slot)
    {
        character = memory_alloc(sizeof(*character));
        *character_slot = character;
        if (!character)
            return 0;
    }
    (*character_slot)->turn_rate[0] = turn_rate0;
    (*character_slot)->turn_rate[1] = turn_rate1;
    (*character_slot)->relative_move.u[0] = 0;
    (*character_slot)->relative_move.u[1] = 0;
    (*character_slot)->relative_move.u[2] = 0;
    (*character_slot)->dir.u[0] = 0;
    (*character_slot)->dir.u[1] = 0;
    (*character_slot)->dir.u[2] = 0;
    (*character_slot)->facing.u[0] = 0;
    (*character_slot)->facing.u[1] = 0;
    (*character_slot)->facing.u[2] = 0;
    (*character_slot)->mode = 5;
    (*character_slot)->prev_mode = 5;
    (*character_slot)->route_dirty = 1;
    (*character_slot)->route_start.u[0] = 0;
    (*character_slot)->route_start.u[1] = 0;
    (*character_slot)->route_start.u[2] = 0;
    (*character_slot)->route_end.u[0] = 0;
    (*character_slot)->route_end.u[1] = 0;
    (*character_slot)->route_end.u[2] = 0;
    (*character_slot)->route_len = 0;
    (*character_slot)->route_tangent.u[0] = 0;
    (*character_slot)->route_tangent.u[1] = 0;
    (*character_slot)->route_tangent.u[2] = 0;
    (*character_slot)->edge_origin.u[0] = 0;
    (*character_slot)->edge_origin.u[1] = 0;
    (*character_slot)->edge_origin.u[2] = 0;
    (*character_slot)->edge_dir.u[0] = 0;
    (*character_slot)->edge_dir.u[1] = 0;
    (*character_slot)->edge_dir.u[2] = 0;
    (*character_slot)->edge_normal.u[0] = 0;
    (*character_slot)->edge_normal.u[1] = 0;
    (*character_slot)->edge_normal.u[2] = 0;
    (*character_slot)->launch_response[0] = 0;
    (*character_slot)->launch_response[1] = 0;
    (*character_slot)->aim_stamp[0] = 0;
    (*character_slot)->aim_stamp[1] = 0;
    (*character_slot)->aim_stamp[2] = 0;
    (*character_slot)->aim_filter[0].u[0] = 0;
    (*character_slot)->aim_filter[0].u[1] = 0;
    (*character_slot)->aim_filter[0].u[2] = 0;
    (*character_slot)->aim_filter[1].u[0] = 0;
    (*character_slot)->aim_filter[1].u[1] = 0;
    (*character_slot)->aim_filter[1].u[2] = 0;
    (*character_slot)->aim_filter[2].u[0] = 0;
    (*character_slot)->aim_filter[2].u[1] = 0;
    (*character_slot)->aim_filter[2].u[2] = 0;
    (*character_slot)->aim_filter[3].u[0] = 0;
    (*character_slot)->aim_filter[3].u[1] = 0;
    (*character_slot)->aim_filter[3].u[2] = 0;
    (*character_slot)->ground_height = 0x80000001;
    (*character_slot)->shadow_valid = 0;
    hd_effect_reset(&(*character_slot)->shadow_render);
    return 1;
}

static sint32 movement_update_character(GAME_OBJECT *actor, ACTOR_MOVEMENT *captured_movement)
{
    FUNCTION_MARKER(0x8004A55C, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = actor->movement;
    uint32 flags = movement->flags;
    CHARACTER_MOVEMENT *character = movement->character;
    CHARACTER_ANIMATION *cas;
    ANIMATION *anim;
    uint32 inactive;
    uint32 x, z, min_y;
    sint32 id, event, yaw, limit;
    sint32 step, left;
    if (flags & 0x400)
    {
        CASRequestAction(actor->identity, 20);
        movement = actor->movement;
        movement->flags &= ~0x400;
        goto player_event;
    }
    if (flags & 0x200)
    {
        event = 19;
        goto emit_event;
    }
    if (!(flags & 0x100))
    {
        cas = actor->character_animation;
        if (cas->flags[0] & 0x801000)
            goto special_event;
        if (cas->mode.kind != 4)
            goto falling_event;
    }
    cas = actor->character_animation;
special_event:;
    if (cas->flags[0] & 0x10000)
    {
        if ((sint32)actor->movement->translation.cur[2].u[1] > -73626)
            goto falling_event;
    }
    if (cas->mode.kind == 8 || GameSysJoystickGetMode() == 6)
        goto falling_event;
    if (actor->movement->flags & 0x40000)
        goto falling_event;
    if (!(uint8)FriendlyGobjGetFoundEdge(actor, 6, 0))
        goto falling_event;
    if ((actor->movement->flags & 0xC000) != 0xC000)
        goto falling_event;
    if ((uint8)FriendlyGobjGetFoundEdge(actor, 6, 1))
    {
        event = 28;
        goto emit_event;
    }
falling_event:
    movement = actor->movement;
    if ((sint32)movement->translation.cur[2].u[1] > 0)
        goto reload_definition;
    flags = movement->flags;
    if (!(flags & 0x100))
    {
        if (!(actor->character_animation->flags[0] & 0x800000) && !(flags & 0x80000))
            goto reload_definition;
    }
    cas = actor->character_animation;
    if (cas->flags[0] & 0x1000)
        goto surface_event;
    if (cas->mode.kind == 8)
        goto reload_definition;
    movement = actor->movement;
    id = actor->identity;
    min_y = movement->bounds[0].u[1];
    min_y -= 192;
    if (id == ((sint32)player_actor_index) && (sint32)movement->floor_height >= (sint32)min_y)
    {
        anim = actor->animation;
        inactive = 0;
        if (anim->master->flags & 0x400000)
        {
            if (anim->flags[0] & 0x10 || !movement)
                inactive = 1;
        }
        if (!inactive && captured_movement->reset_requested)
            inactive = 1;
        if (!inactive)
        {
            if (!(actor->movement->flags & 0x80000))
            {
                CASRequestAction(actor->identity, 107);
                goto reload_definition;
            }
        }
        id = actor->identity;
    }
    CASRequestAction(id, 51);
reload_definition:
    cas = actor->character_animation;
surface_event:
    if (!(cas->flags[0] & 0x8000) || cas->mode.kind == 12)
        goto player_event;
    flags = actor->movement->flags;
    if (flags & 0x800)
        event = 33;
    else if (flags & 0x100000)
        event = 63;
    else
        goto player_event;
emit_event:;
    CASRequestAction(actor->identity, event);
player_event:;
    if (actor->identity == ((sint32)player_input.actor_idx))
    {
        cas = actor->character_animation;
        if (cas->mode.kind == 2 && cas->flags[0] & 12 && GameSysJoystickGetMode() != 6 && (uint8)FriendlyGobjGetFoundEdge(actor, 3, 1))
        {
            CASRequestAction(actor->identity, 94);
        }
    }
    lean(actor);
    if (actor->identity != ((sint32)player_input.actor_idx))
        goto finish;
    if (!(actor->character_animation->flags[0] & 0x1000) && actor->character_animation->mode.kind != 4)
    {
        if (!actor)
            goto finish;
        movement = actor->movement;
        if (!movement)
            goto finish;
        if (!movement->collision || movement->collision->mode != 1)
            goto finish;
    }
    if (!actor)
        goto finish;
    if (!actor->movement || !actor->movement->character)
        goto finish;
    if (actor->character_animation->flags[0] & 0x1000 || actor->character_animation->mode.kind == 4)
    {
        character->facing.u[0] = 0 - character->edge_normal.u[0];
        character->facing.u[2] = 0 - character->edge_normal.u[2];
        character->facing.u[1] = 0 - character->edge_normal.u[1];
    }
    x = character->facing.u[0];
    z = character->facing.u[2];
    if (x || character->facing.u[1] || z)
    {
        limit = actor->character_animation->mode.kind == 8 ? 284 : 113;
        yaw = ratan2((sint32)x, (sint32)z);
        EGSGeometry_AngleInterpolate((sint32)actor->movement->rotation.cur[0].u[1], yaw, limit, 0, &step, &left);
        movement = actor->movement;
        movement->rotation.next[1].u[1] = (uint32)step << 12;
    }
finish:
    if (character->shadow_valid)
        shadow_request(actor);
    return 1;
}

static uint32 movement_teleport(GAME_OBJECT *actor, const VEC3 *pos, const VEC3 *dir, uint32 twist, uint32 absent)
{
    MOVEMENT_RESET request;
    if (!actor)
        return absent;
    if (!actor->movement || !actor->movement->character)
        return 0;
    request.mode = 3;
    request.pos = pos;
    request.rot.dir = dir;
    request.twist = twist;
    MovementGobjReset(actor, &request);
    MovementGobjInitCAS(actor, 0, 0);
    hd_animation_reset(actor->animation);
    return CollisionGobjBasicInit(actor, (sint32)0x80000001, -1, -1, -1, -1);
}

void MovementGobjTeleport(GAME_OBJECT *actor, const VEC3 *pos, const VEC3 *dir, uint32 twist)
{
    FUNCTION_MARKER(0x8004AB0C, "SCUS_942.40");
    movement_teleport(actor, pos, dir, twist, 0);
}

uint32 movement_teleport_toward(GAME_OBJECT *actor, const VEC3 *pos, const VEC3 *target, uint32 twist)
{
    ACTOR_MOVEMENT *movement;
    VEC4 origin;
    VEC3 dir;
    if (!target)
    {
        MovementGobjTeleport(actor, pos, NULL, twist);
        return 0;
    }
    if (!pos)
    {
        movement = actor->movement;
        origin.u[0] = movement->translation.cur[0].u[0];
        origin.u[1] = movement->translation.cur[0].u[1];
        origin.u[2] = movement->translation.cur[0].u[2];
        origin.u[3] = movement->translation.cur[0].u[3];
        dir.u[0] = target->u[0] - origin.u[0];
        dir.u[1] = target->u[1] - origin.u[1];
        dir.u[1] = 0;
        dir.u[2] = target->u[2] - origin.u[2];
        return movement_teleport(actor, &origin.xyz, &dir, twist, dir.u[2]);
    }
    dir.u[0] = target->u[0] - pos->u[0];
    dir.u[1] = target->u[1] - pos->u[1];
    dir.u[1] = 0;
    dir.u[2] = target->u[2] - pos->u[2];
    return movement_teleport(actor, pos, &dir, twist, dir.u[2]);
}

static void MovementGobjTeleport_ByXZLookAtPoint(GAME_OBJECT *actor, const VEC3 *pos, const VEC3 *target, uint32 twist)
{
    FUNCTION_MARKER(0x8004ABB4, "SCUS_942.40");
    movement_teleport_toward(actor, pos, target, twist);
}

static uint32 MovementCharacterRelative(sint16 id)
{
    FUNCTION_MARKER(0x8004AC64, "SCUS_942.40");
    LEVEL_OBJECT_TABLE table = level_object_table();
    GAME_OBJECT *actor = level_object_from(table, id)->actor;
    ACTOR_MOVEMENT *movement;
    CHARACTER_MOVEMENT *character;
    sint32 event;
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    character = movement->character;
    if (!character)
        return 0;
    if (!character->relative_move.u[0] && !character->relative_move.u[1] && !character->relative_move.u[2])
    {
        if (actor->character_animation->mode.kind != 8)
            return 1;
        event = 31;
        goto emit_event;
    }
    if (character->mode == 5 || character->mode - 8 < 2)
    {
        if ((sint32)character->relative_move.u[2] > 0)
        {
            if (actor->character_animation->flags[0] & 0x200000)
                return 1;
            event = 26;
        }
        else if ((sint32)character->relative_move.u[2] < 0)
        {
            if (actor->character_animation->flags[0] & 0x400000)
                return 1;
            event = 69;
        }
        else
            return 1;
    }
    else if ((sint32)character->relative_move.u[0] < 0)
    {
        if (actor->character_animation->mode.kind != 8)
            return 1;
        event = (uint8)FriendlyGobjGetFoundEdge(actor, 15, 1) ? 29 : 31;
    }
    else if ((sint32)character->relative_move.u[0] > 0)
    {
        if (actor->character_animation->mode.kind != 8)
            return 1;
        event = (uint8)FriendlyGobjGetFoundEdge(actor, 14, 1) ? 30 : 31;
    }
    else
        return 1;
emit_event:;
    CASRequestAction(actor->identity, event);
    return 1;
}

static uint32 movement_roll_truncate(uint32 value, uint32 shift)
{
    if ((sint32)value < 0)
        return 0u - ((sint32)(0 - value) >> shift);
    return value >> shift;
}

static uint32 movement_roll_wrap(uint32 angle)
{
    if ((sint32)angle > 2048)
        return angle - 4096;
    if ((sint32)angle < -2048)
        return angle + 4096;
    return angle;
}

static sint32 lean(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8004AE84, "SCUS_942.40");
    VEC4 zero, vel, spin;
    VEC3 step, angles;
    ACTOR_MOVEMENT *movement;
    uint32 idx, roll, target_roll, adjust, pitch, yaw, roll_step;
    sint32 speed;
    for (idx = 0; idx < 4; ++idx)
    {
        zero.u[idx] = movement_zero.u[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        movement = actor->movement;
        step.u[idx] = movement_roll_truncate(movement->rotation.next[1].u[idx], 12);
    }
    for (idx = 0; idx < 3; ++idx)
    {
        movement = actor->movement;
        angles.u[idx] = movement_roll_wrap(movement->rotation.next[0].u[idx] + step.u[idx]);
    }
    roll = angles.u[2] << 12;
    if (!(actor->character_animation->flags[0] & 8) || actor->character_animation->mode.kind != 1)
        goto damp;
    movement = actor->movement;
    if (movement->flags & 0x100)
        goto damp;
    for (idx = 0; idx < 4; ++idx)
    {
        vel.u[idx] = movement->translation.cur[2].u[idx];
    }
    vel.u[1] = 0;
    EGSMath_VectorModulus(&vel.xyz, &speed);
    if ((sint32)roll > 326223)
    {
        if (speed < 13089)
            goto damp;
    }
    else if (speed <= 45856)
        goto damp;
    movement = actor->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        spin.u[idx] = movement->rotation.cur[2].u[idx];
    }
    target_roll = (0 - spin.u[1]) << 2;
    if ((sint32)target_roll > 792257)
        target_roll = 792257;
    else if ((sint32)target_roll < -792257)
        target_roll = 0 - 792257u;
    adjust = movement_roll_truncate(target_roll - roll, 3);
    goto apply;
damp:
    if ((sint32)roll < 0)
        adjust = (sint32)(0 - roll) >> 1;
    else
        adjust = 0 - (roll >> 1);
apply:
    movement = actor->movement;
    pitch = movement->rotation.next[1].u[0];
    movement->rotation.next[1].u[0] = pitch + zero.u[0];
    movement = actor->movement;
    yaw = movement->rotation.next[1].u[1];
    movement->rotation.next[1].u[1] = yaw + zero.u[1];
    movement = actor->movement;
    roll_step = movement->rotation.next[1].u[2] + adjust;
    movement->rotation.next[1].u[2] = roll_step;
    return (sint32)roll_step;
}

static sint32 movement_turn_step(sint32 step)
{
    if (step >= 0)
        return step >> 12;
    return (sint32)(0u - ((sint32)(0u - step) >> 12));
}

static sint32 movement_turn_wrap(sint32 angle)
{
    if (angle > 2048)
        return (sint32)(angle - 4096u);
    if (angle < -2048)
        return (sint32)(angle + 4096u);
    return angle;
}

static void actor_turn_direction(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8004B20C, "SCUS_942.40");
    VEC4 dir;
    ACTOR_MOVEMENT *movement = actor->movement;
    CHARACTER_MOVEMENT *character = movement->character;
    uint32 turn_q12;
    uint32 player_id;
    LEVEL_OBJECT_TABLE table;
    uint32 y;
    uint32 z;
    sint32 heading, yaw_step, yaw, rate, step, left, pitch, roll;
    uint32 step_q12;
    uint32 *turn;
    if ((movement->flags & 0x104) != 4)
        return;
    player_id = player_input.actor_idx;
    table = level_object_table();
    if (actor == level_object_from(table, player_id)->actor)
    {
        player_turn_direction();
        return;
    }
    y = character->dir.u[1];
    z = character->dir.u[2];
    dir.u[3] = character->dir.u[3];
    dir.u[0] = character->dir.u[0];
    dir.u[1] = y;
    dir.u[2] = z;
    if (!dir.u[0] && !dir.u[1] && !dir.u[2])
        return;
    pitch = movement_turn_step((sint32)actor->movement->rotation.next[1].u[0]);
    yaw_step = movement_turn_step((sint32)actor->movement->rotation.next[1].u[1]);
    roll = movement_turn_step((sint32)actor->movement->rotation.next[1].u[2]);
    pitch = movement_turn_wrap((sint32)(actor->movement->rotation.next[0].u[0] + pitch));
    heading = movement_turn_wrap((sint32)(actor->movement->rotation.next[0].u[1] + yaw_step));
    roll = movement_turn_wrap((sint32)(actor->movement->rotation.next[0].u[2] + roll));
    (void)pitch;
    (void)roll;
    yaw = ratan2((sint32)dir.u[0], (sint32)dir.u[2]);
    if (actor->character_animation->flags[0] & 0x4000000)
        rate = 0;
    else
    {
        if (character->mode == 5 || character->mode - 8 < 2)
        {
            if (character->prev_mode != 5 && character->prev_mode - 8 >= 2)
                rate = 0;
            else
                rate = 1;
        }
        else
            rate = 1;
        if (rate)
        {
            if (actor->character_animation->mode.kind == 9)
                rate = 0;
            else
            {
                if (character->mode == 5 || character->mode - 8 < 2)
                {
                    if (character->prev_mode == 5 || character->prev_mode - 8 < 2)
                        rate = character->turn_rate[0];
                    else
                        rate = character->turn_rate[1];
                }
                else
                    rate = character->turn_rate[1];
            }
        }
    }
    EGSGeometry_AngleInterpolate(heading, yaw, rate, 1, &step, &left);
    step_q12 = (uint32)step << 12;
    movement = actor->movement;
    turn = rate == 4096 ? &movement->rotation.next[1].u[1] : &movement->rotation.next[2].u[1];
    turn_q12 = *turn + step_q12;
    *turn = turn_q12;
}

static sint32 MovementWorldRelative(sint16 identity)
{
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *movement;
    CHARACTER_MOVEMENT *character;
    sint32 id;
    FUNCTION_MARKER(0x8004B57C, "SCUS_942.40");
    actor = level_object_at(identity)->actor;
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    character = movement->character;
    if (!character)
        return 0;
    actor_turn_direction(actor);
    if (character->prev_mode - 6 < 2)
    {
        if (character->mode == 5 || character->mode - 8 < 2)
        {
            if (actor->character_animation->flags[0] & 0x100000)
                CASRequestAction(actor->identity, 57);
            if (!(actor->character_animation->flags[1] & 0x30))
                return 1;
            CASRequestAction(actor->identity, (sint32)character->mode);
            CASRequestAction(actor->identity, 5);
            CASRequestAction(actor->identity, 100);
            return 1;
        }
    }
    if (character->prev_mode == 5 || character->prev_mode - 8 < 2)
    {
        if (character->mode - 6 < 2)
        {
            if (actor->character_animation->flags[0] & 0x100000)
            {
                id = actor->identity;
                if ((uint32)id != player_actor_index || (sint32)character->relative_move.u[2] >= 0)
                    CASRequestAction(id, 58);
            }
            if (!(actor->character_animation->flags[1] & 0x30))
                return 1;
            CASRequestAction(actor->identity, (sint32)character->mode);
            CASRequestAction(actor->identity, 7);
            CASRequestAction(actor->identity, 100);
            return 1;
        }
    }
    id = actor->identity;
    if ((character->mode == 5 || character->mode - 8 < 2) && (uint32)id != player_input.actor_idx)
        CASRequestAction(id, 5);
    else
        CASRequestAction(id, (sint32)character->mode);
    return 1;
}

void movement_jump(sint16 id)
{
    FUNCTION_MARKER(0x8004B87C, "SCUS_942.40");
    LEVEL_OBJECT_TABLE table = level_object_table();
    GAME_OBJECT *actor = level_object_from(table, id)->actor;
    ACTOR_MOVEMENT *movement;
    uint32 event = 0;
    if (!actor)
        return;
    movement = actor->movement;
    if (!movement)
        return;
    if (!movement->character)
        return;
    if (movement->flags & 0x40000)
        goto clear_flag;
    FriendlyGobjGetFoundEdge(actor, 5, 0);
    FriendlyGobjGetFoundEdge(actor, 6, 0);
    FriendlyGobjGetFoundEdge(actor, 7, 0);
    if ((actor->movement->flags & 0x3000) == 0x3000)
        event = 25;
    else if ((actor->movement->flags & 0xC000) == 0xC000)
        event = 26;
    else if ((actor->movement->flags & 0x30000) == 0x30000)
        event = 24;
    else if (actor->movement->flags & 0x20)
        event = 25;
    else if (actor->movement->flags & 0x40)
        event = 26;
    else if (actor->movement->flags & 0x80)
        event = 24;
    if (event == 25)
        FriendlyGobjGetFoundEdge(actor, 5, 1);
    else if (event == 26)
        FriendlyGobjGetFoundEdge(actor, 6, 1);
    else if (event == 24)
    {
        FriendlyGobjGetFoundEdge(actor, 7, 1);
    }
    if (event)
    {
        CASRequestAction(actor->identity, (sint32)event);
    }
clear_flag:
    movement = actor->movement;
    movement->flags &= 0xFFFBFFFF;
}

uint32 NPCAddGobjToRadar(sint32 id)
{
    sint32 slot = -1;
    GAME_OBJECT *actor;
    uint32 idx;
    FUNCTION_MARKER(0x80066768, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    for (idx = 0; idx < NPC_MOVEMENT_SLOT_COUNT; ++idx)
    {
        if (npc_movement_slots[idx].identity < 0)
        {
            slot = idx;
            break;
        }
    }
    /* sf-npc-slot-exhaustion-before-pool-write repair */
    XASSERT(slot >= 0);
    if (slot < 0)
    {
        DEBUG_OUTPUT(fputs("NPCAddGobjToRadar: all movement slots occupied\n", stderr));
        abort();
    }
    npc_movement_slots[(uint32)slot].identity = id;
    actor->target = npc_target_controls + (uint32)slot;
    actor->movement = &npc_movement_slots[slot].movement;
    return slot;
}

sint32 MovementGobjGetPosition(GAME_OBJECT *actor, VEC4 *pos)
{
    ACTOR_MOVEMENT *movement;
    uint32 y, z;
    FUNCTION_MARKER(0x80048210, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (movement)
    {
        y = movement->translation.cur[0].u[1];
        z = movement->translation.cur[0].u[2];
        pos->u[3] = movement->translation.cur[0].u[3];
        pos->u[0] = movement->translation.cur[0].u[0];
        pos->u[1] = y;
        pos->u[2] = z;
    }
    else
    {
        pos->u[0] = actor->animation->frame->world.t[0];
        pos->u[1] = actor->animation->frame->world.t[1];
        pos->u[2] = actor->animation->frame->world.t[2];
        pos->u[1] = 0 - pos->u[1];
    }
    return 1;
}

sint32 PhysicsGobjRegisterForce(GAME_OBJECT *actor, const VEC3 *force)
{
    FUNCTION_MARKER(0x8002254C, "SCUS_942.40");
    ACTOR_MOVEMENT *movement;
    VEC3 acc;
    uint32 idx, force_component, pending_acc;
    sint32 scale;
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    scale = movement->physics_scale;
    if (scale > 0 && scale != 4096)
    {
        acc.u[0] = EGSMathFIXDiv(((sint32)force->u[0]), scale);
        acc.u[1] = EGSMathFIXDiv(((sint32)force->u[1]), scale);
        acc.u[2] = EGSMathFIXDiv(((sint32)force->u[2]), scale);
        for (idx = 0; idx < 3; ++idx)
        {
            movement = actor->movement;
            pending_acc = movement->translation.next[3].u[idx];
            movement->translation.next[3].u[idx] = pending_acc + acc.u[idx];
        }
    }
    else
    {
        for (idx = 0; idx < 3; ++idx)
        {
            movement = actor->movement;
            force_component = force->u[idx];
            pending_acc = movement->translation.next[3].u[idx];
            movement->translation.next[3].u[idx] = pending_acc + force_component;
        }
    }
    return 1;
}

sint32 collision_pair_motion(GAME_OBJECT *actor, GAME_OBJECT *other, VEC4 *relative, VEC4 *force)
{
    FUNCTION_MARKER(0x80072274, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = actor->movement;
    VEC4 actor_vel;
    VEC4 acc;
    VEC4 other_vel;
    VEC3 actor_momentum;
    VEC3 other_momentum;
    VEC3 shared_momentum;
    VEC3 correction;
    sint32 scale;
    sint32 other_scale;
    sint32 actor_share;
    uint32 force_y;
    actor_vel = movement->translation.next[2];
    movement = actor->movement;
    acc = movement->translation.next[3];
    scale = actor->movement->physics_scale;
    if (scale == 4096)
    {
        actor_momentum = actor_vel.xyz;
    }
    else
    {
        actor_momentum.v[0] = EGSMathFIXMul((sint32)actor_vel.u[0], scale);
        actor_momentum.v[1] = EGSMathFIXMul((sint32)actor_vel.u[1], scale);
        actor_momentum.v[2] = EGSMathFIXMul((sint32)actor_vel.u[2], scale);
    }
    if (other && (movement = other->movement) != 0)
    {
        other_vel = movement->translation.next[2];
        {
            relative->u[0] = actor_vel.u[0] - other_vel.u[0];
        }
        {
            relative->u[1] = actor_vel.u[1] - other_vel.u[1];
        }
        {
            relative->u[2] = actor_vel.u[2] - other_vel.u[2];
        }
        other_scale = other->movement->physics_scale;
        if (other_scale > 0)
        {
            if (other_scale == 4096)
            {
                other_momentum = other_vel.xyz;
            }
            else
            {
                other_momentum.v[0] = EGSMathFIXMul((sint32)other_vel.u[0], other_scale);
                other_momentum.v[1] = EGSMathFIXMul((sint32)other_vel.u[1], other_scale);
                other_momentum.v[2] = EGSMathFIXMul((sint32)other_vel.u[2], other_scale);
            }
            shared_momentum.v[0] = (uint32)actor_momentum.v[0] + (uint32)other_momentum.v[0];
            shared_momentum.v[1] = (uint32)actor_momentum.v[1] + (uint32)other_momentum.v[1];
            shared_momentum.v[2] = (uint32)actor_momentum.v[2] + (uint32)other_momentum.v[2];
            actor_share = EGSMathFIXDiv(scale, (sint32)((uint32)scale + (uint32)other_scale));
            shared_momentum.v[0] = EGSMathFIXMul(shared_momentum.v[0], actor_share);
            shared_momentum.v[1] = EGSMathFIXMul(shared_momentum.v[1], actor_share);
            shared_momentum.v[2] = EGSMathFIXMul(shared_momentum.v[2], actor_share);
        }
        else if (scale == 4096)
        {
            shared_momentum = other_vel.xyz;
        }
        else
        {
            shared_momentum.v[0] = EGSMathFIXMul((sint32)other_vel.u[0], scale);
            shared_momentum.v[1] = EGSMathFIXMul((sint32)other_vel.u[1], scale);
            shared_momentum.v[2] = EGSMathFIXMul((sint32)other_vel.u[2], scale);
        }
    }
    else
    {
        *relative = actor_vel;
        shared_momentum.v[0] = 0;
        shared_momentum.v[1] = 0;
        shared_momentum.v[2] = 0;
    }
    correction.u[0] = shared_momentum.v[0] - (uint32)actor_momentum.v[0];
    correction.u[1] = shared_momentum.v[1] - (uint32)actor_momentum.v[1];
    correction.u[2] = shared_momentum.v[2] - (uint32)actor_momentum.v[2];
    if (scale == 4096)
    {
        *force = acc;
    }
    else
    {
        {
            force->u[0] = EGSMathFIXMul((sint32)acc.u[0], scale);
        }
        {
            force->u[1] = EGSMathFIXMul((sint32)acc.u[1], scale);
        }
        {
            force->u[2] = EGSMathFIXMul((sint32)acc.u[2], scale);
        }
    }
    {
        force->u[0] -= correction.u[0];
    }
    force_y = force->u[1] - correction.u[1];
    {
        force->u[1] = force_y;
    }
    {
        force->u[2] -= correction.u[2];
    }
    return 1;
}

sint32 collision_actor_axis_offsets(GAME_OBJECT *actor, const COLLISION_DETECTOR *detector, VEC4 *relative, VEC4 *force)
{
    FUNCTION_MARKER(0x8007265C, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = actor->movement;
    sint32 scale = movement->physics_scale;
    COLLISION_STATE *collision = movement->collision;
    VEC3 forward;
    VEC3 side_impulse, forward_impulse, next_proj, cur_proj;
    VEC3 force_strafe, relative_strafe;
    VEC4 next_vel, cur_vel;
    sint32 side_z, force_z, relative_z_sum;
    sint32 next_axis_z, next_axis_dot, cur_axis_z, cur_axis_dot;
    bool axis_x_disabled, axis_y_disabled, axis_z_disabled;
    bool not_strafing;
    sint32 reply;
    CAMERA *view;
    const MATRIX *matrix;
    uint32 idx;
    sint16 basis[9];
    relative->u[0] = 0;
    relative->u[1] = 0;
    relative->u[2] = 0;
    force->u[0] = 0;
    force->u[1] = 0;
    force->u[2] = 0;
    if (detector == collision->contact)
    {
        forward.v[0] = (sint16)(uint16)actor->animation->frame->world.m[0][2];
        forward.v[1] = -(sint16)(uint16)actor->animation->frame->world.m[1][2];
        side_z = -forward.v[0];
        forward.v[2] = (sint16)(uint16)actor->animation->frame->world.m[2][2];
        if (collision->impulse_enabled)
        {
            sint32 lateral = collision->impulse.u[0];
            if (lateral)
            {
                side_impulse.v[0] = EGSMathFIXMul(forward.v[2], lateral);
                side_impulse.v[1] = EGSMathFIXMul(0, collision->impulse.u[0]);
                side_impulse.v[2] = EGSMathFIXMul(side_z, collision->impulse.u[0]);
                force->u[0] += side_impulse.v[0];
                force->u[1] += side_impulse.v[1];
                force->u[2] += side_impulse.v[2];
            }
            sint32 longitudinal = collision->impulse.u[2];
            if (longitudinal)
            {
                forward_impulse.v[0] = EGSMathFIXMul(forward.v[0], longitudinal);
                forward_impulse.v[1] = EGSMathFIXMul(forward.v[1], collision->impulse.u[2]);
                forward_impulse.v[2] = EGSMathFIXMul(forward.v[2], collision->impulse.u[2]);
                force->u[0] += forward_impulse.v[0];
                force->u[1] += forward_impulse.v[1];
                force->u[2] += forward_impulse.v[2];
            }
            force->u[1] += collision->impulse.u[1];
        }
        else
        {
            *force = collision->impulse;
        }
        *relative = *force;
        if (scale != 4096 && scale)
        {
            sint32 scaled_x = EGSMathFIXDiv((sint32)relative->u[0], scale);
            relative->u[0] = scaled_x;
            sint32 scaled_y = EGSMathFIXDiv((sint32)relative->u[1], scale);
            relative->u[1] = scaled_y;
            relative->u[2] = EGSMathFIXDiv((sint32)relative->u[2], scale);
        }
        axis_x_disabled = collision->impulse_axes[0] == 0;
        axis_y_disabled = collision->impulse_axes[1] == 0;
        axis_z_disabled = collision->impulse_axes[2] == 0;
        if (axis_x_disabled || axis_y_disabled || axis_z_disabled)
        {
            next_vel = collision->contact->translation.next[2];
            if (!axis_x_disabled)
            {
                sint32 dot_x = EGSMathFIXMul(next_vel.v[0], forward.v[0]);
                sint32 dot_y = EGSMathFIXMul(next_vel.v[1], forward.v[1]);
                sint32 dot = (uint32)dot_x + (uint32)dot_y + (uint32)EGSMathFIXMul(next_vel.v[2], forward.v[2]);
                next_proj.v[0] = EGSMathFIXMul(forward.v[0], dot);
                next_proj.v[1] = EGSMathFIXMul(forward.v[1], dot);
                next_axis_z = forward.v[2];
                next_axis_dot = dot;
            }
            else
            {
                if (axis_z_disabled)
                {
                    force->u[0] += next_vel.u[0];
                    force_z = force->u[2] + next_vel.u[2];
                    goto store_velocity_z;
                }
                sint32 dot_x = EGSMathFIXMul(next_vel.v[0], forward.v[2]);
                sint32 dot_y = EGSMathFIXMul(next_vel.v[1], 0);
                sint32 dot = (uint32)dot_x + (uint32)dot_y + (uint32)EGSMathFIXMul(next_vel.v[2], side_z);
                next_proj.v[0] = EGSMathFIXMul(forward.v[2], dot);
                next_proj.v[1] = EGSMathFIXMul(0, dot);
                next_axis_z = -forward.v[0];
                next_axis_dot = dot;
            }
            next_proj.v[2] = EGSMathFIXMul(next_axis_z, next_axis_dot);
            force->u[0] += next_proj.v[0];
            force->u[1] += next_proj.v[1];
            force_z = force->u[2] + next_proj.v[2];
        store_velocity_z:
            force->u[2] = force_z;
            if (axis_y_disabled)
            {
                force->u[1] += next_vel.u[1];
            }
            if (scale != 4096 && scale)
            {
                sint32 scaled_x = EGSMathFIXMul((sint32)force->u[0], scale);
                force->u[0] = scaled_x;
                sint32 scaled_y = EGSMathFIXMul((sint32)force->u[1], scale);
                force->u[1] = scaled_y;
                force->u[2] = EGSMathFIXMul((sint32)force->u[2], scale);
            }
            if ((sint32)force->u[1] <= 0)
                force->u[1] = 0;
            cur_vel = collision->contact->translation.cur[2];
            if (axis_x_disabled)
            {
                if (axis_z_disabled)
                {
                    relative->u[0] += cur_vel.u[0];
                    relative_z_sum = relative->u[2] + cur_vel.u[2];
                store_relative_z:
                    relative->u[2] = relative_z_sum;
                    if (axis_y_disabled)
                    {
                        relative->u[1] += cur_vel.u[1];
                    }
                    if ((sint32)relative->u[1] <= 0)
                        relative->u[1] = 0;
                    goto strafe;
                }
                sint32 dot_x = EGSMathFIXMul(cur_vel.v[0], forward.v[2]);
                sint32 dot_y = EGSMathFIXMul(cur_vel.v[1], 0);
                sint32 dot = (uint32)dot_x + (uint32)dot_y + (uint32)EGSMathFIXMul(cur_vel.v[2], side_z);
                cur_proj.v[0] = EGSMathFIXMul(forward.v[2], dot);
                cur_proj.v[1] = EGSMathFIXMul(0, dot);
                cur_axis_z = -forward.v[0];
                cur_axis_dot = dot;
            }
            else
            {
                sint32 dot_x = EGSMathFIXMul(cur_vel.v[0], forward.v[0]);
                sint32 dot_y = EGSMathFIXMul(cur_vel.v[1], forward.v[1]);
                sint32 dot = (uint32)dot_x + (uint32)dot_y + (uint32)EGSMathFIXMul(cur_vel.v[2], forward.v[2]);
                cur_proj.v[0] = EGSMathFIXMul(forward.v[0], dot);
                cur_proj.v[1] = EGSMathFIXMul(forward.v[1], dot);
                cur_axis_z = forward.v[2];
                cur_axis_dot = dot;
            }
            cur_proj.v[2] = EGSMathFIXMul(cur_axis_z, cur_axis_dot);
            relative->u[0] += cur_proj.v[0];
            relative->u[1] += cur_proj.v[1];
            relative_z_sum = relative->u[2] + cur_proj.v[2];
            goto store_relative_z;
        }
    }
strafe:
    not_strafing = !(uint8)JoystickGobjIsInPureStrafe(actor);
    reply = 1;
    if (!not_strafing)
    {
        view = &game_camera;
        for (idx = 0; idx < 9; ++idx)
        {
            matrix = &view->view->frame->world;
            basis[idx] = matrix->m[idx / 3][idx % 3];
            if (idx & 1)
                basis[idx] = (sint16)(0u - (uint16)basis[idx]);
        }
        sint32 strafe_x = -basis[6];
        sint32 strafe_z = basis[0];
        sint32 force_dot_x = EGSMathFIXMul((sint32)force->u[0], strafe_x);
        sint32 force_dot_y = EGSMathFIXMul((sint32)force->u[1], 0);
        sint32 force_dot = (uint32)force_dot_x + (uint32)force_dot_y + (uint32)EGSMathFIXMul((sint32)force->u[2], strafe_z);
        force_strafe.v[0] = EGSMathFIXMul(strafe_x, force_dot);
        force_strafe.v[1] = EGSMathFIXMul(0, force_dot);
        force_strafe.v[2] = EGSMathFIXMul(strafe_z, force_dot);
        force->u[0] -= force_strafe.v[0];
        force->u[1] -= force_strafe.v[1];
        force->u[2] -= force_strafe.v[2];
        sint32 relative_dot_x = EGSMathFIXMul((sint32)relative->u[0], strafe_x);
        sint32 relative_dot_y = EGSMathFIXMul((sint32)relative->u[1], 0);
        sint32 relative_dot = (uint32)relative_dot_x + (uint32)relative_dot_y + (uint32)EGSMathFIXMul((sint32)relative->u[2], strafe_z);
        relative_strafe.v[0] = EGSMathFIXMul(strafe_x, relative_dot);
        relative_strafe.v[1] = EGSMathFIXMul(0, relative_dot);
        relative_strafe.v[2] = EGSMathFIXMul(strafe_z, relative_dot);
        relative->u[0] -= relative_strafe.v[0];
        relative->u[1] -= relative_strafe.v[1];
        relative->u[2] -= relative_strafe.v[2];
        return 1;
    }
    return reply;
}

static uint32 actor_jump_impulse(GAME_OBJECT *actor, uint32 kind)
{
    FUNCTION_MARKER(0x800246C0, "SCUS_942.40");
    VEC4 impulse;
    COLLISION_STATE *collision;
    uint32 scale;
    uint32 reply = 4096;
    impulse.u[0] = movement_zero.u[0];
    impulse.u[1] = movement_zero.u[1];
    impulse.u[2] = movement_zero.u[2];
    impulse.u[3] = movement_zero.u[3];
    collision = actor->movement->collision;
    if (collision)
        collision->impulse_enabled = 1;
    if (kind == 6 || kind == 7)
    {
        if (collision && (kind == 6 || actor->character_animation->flags[0] & 0x100000))
        {
            collision->impulse_axes[0] = 0;
            collision->impulse_axes[1] = 0;
            collision->impulse_axes[2] = 0;
        }
    }
    else if (kind == 24)
    {
        ACTOR_MOVEMENT *movement;
        CHARACTER_MOVEMENT *character;
        VEC4 pos;
        VEC4 adjusted;
        VEC4 normal;
        VEC4 offset;
        VEC3 adjust;
        const VEC3 *origin;
        const VEC3 *dir;
        uint32 nx;
        uint32 nz;
        uint32 edge_zx;
        uint32 edge_xz;
        uint32 offset_zx;
        uint32 offset_xz;
        uint32 det;
        if (collision)
        {
            collision->impulse_axes[3] = (uint8)(0x00010101 >> 24);
            collision->impulse_axes[0] = (uint8)0x00010101;
            collision->impulse_axes[1] = (uint8)(0x00010101 >> 8);
            collision->impulse_axes[2] = (uint8)(0x00010101 >> 16);
        }
        SysPlaySong(0, 38, actor, NULL);
        movement = actor->movement;
        character = movement->character;
        pos.u[0] = movement->translation.cur[0].u[0];
        pos.u[1] = movement->translation.cur[0].u[1];
        pos.u[2] = movement->translation.cur[0].u[2];
        pos.u[3] = movement->translation.cur[0].u[3];
        adjusted.u[0] = pos.u[0];
        adjusted.u[1] = pos.u[1];
        adjusted.u[2] = pos.u[2];
        adjusted.u[3] = pos.u[3];
        normal.u[0] = character->edge_normal.u[0];
        normal.u[1] = character->edge_normal.u[1];
        normal.u[2] = character->edge_normal.u[2];
        normal.u[3] = character->edge_normal.u[3];
        offset.u[0] = movement_zero.u[0];
        offset.u[1] = movement_zero.u[1];
        offset.u[2] = movement_zero.u[2];
        offset.u[3] = movement_zero.u[3];
        origin = &actor->movement->character->edge_origin.xyz;
        dir = &actor->movement->character->edge_dir.xyz;
        col_axis_limits(actor, 48, 4, &offset.xyz, origin, dir, NULL, NULL, &adjust);
        adjusted.u[0] += adjust.u[0];
        adjusted.u[2] += adjust.u[2];
        adjusted.u[1] += adjust.u[1];
        edge_zx = character->edge_dir.u[2];
        nx = 0 - normal.u[0];
        edge_zx *= nx;
        edge_xz = character->edge_dir.u[0];
        nz = 0 - normal.u[2];
        edge_xz *= nz;
        offset_zx = (adjusted.u[2] - character->edge_origin.u[2]) * nx;
        offset_xz = (adjusted.u[0] - character->edge_origin.u[0]) * nz;
        det = edge_zx - edge_xz;
        if (det)
        {
            sint32 edge_t = EGSMathFIXDiv((sint32)(offset_zx - offset_xz), (sint32)det);
            uint32 edge_y = EGSMathFIXMul((sint32)character->edge_dir.u[1], edge_t);
            uint32 edge_dx;
            uint32 edge_dz;
            uint32 edge_x;
            uint32 edge_z;
            uint32 rise;
            uint32 duration_bits;
            sint32 duration;
            uint32 dx;
            uint32 dz;
            uint32 reach_x;
            uint32 normal_y;
            uint32 reach_z;
            edge_y += character->edge_origin.u[1];
            edge_dx = EGSMathFIXMul(((sint32)character->edge_dir.u[0]), edge_t);
            (void)character->edge_dir.u[1];
            edge_dz = EGSMathFIXMul((sint32)character->edge_dir.u[2], edge_t);
            edge_x = edge_dx + character->edge_origin.u[0];
            edge_z = edge_dz + character->edge_origin.u[2];
            rise = edge_y - actor->movement->bounds[0].u[1] - 165;
            if ((sint32)rise < 0)
                rise = 0;
            duration_bits = SquareRoot12((sint32)(84144 * rise + 27008)) - 10518;
            duration = (sint32)(duration_bits + (duration_bits >> 31)) >> 1;
            if (duration < 0)
                duration = 0;
            dx = pos.u[0] - edge_x;
            dz = pos.u[2] - edge_z;
            reach_x = EGSMathFIXMul((sint32)character->edge_normal.u[0], 8);
            normal_y = character->edge_normal.u[1];
            reach_z = EGSMathFIXMul((sint32)character->edge_normal.u[2], 8);
            reach_x -= dx;
            reach_z -= dz;
            impulse.u[0] = EGSMathFIXDiv((sint32)((0 - 14462u) * reach_x), duration);
            impulse.u[2] = EGSMathFIXDiv((sint32)((0 - 14462u) * reach_z), duration);
            impulse.u[1] = normal_y - duration;
            if (!collision)
            {
                DEBUG_OUTPUT(fputs("jump impulse: missing collision state\n", stderr));
                abort();
            }
            collision->impulse_enabled = 0;
        }
    }
    scale = actor->movement->physics_scale;
    if (scale != 4096)
    {
        impulse.u[0] = EGSMathFIXMul((sint32)impulse.u[0], (sint32)scale);
        impulse.u[1] = EGSMathFIXMul((sint32)impulse.u[1], (sint32)scale);
        impulse.u[2] = EGSMathFIXMul((sint32)impulse.u[2], (sint32)scale);
        reply = impulse.u[2];
    }
    if (collision)
    {
        reply = impulse.u[0];
        collision->impulse.u[0] = impulse.u[0];
        collision->impulse.u[1] = impulse.u[1];
        collision->impulse.u[2] = impulse.u[2];
        collision->impulse.u[3] = impulse.u[3];
    }
    else if (actor)
    {
        ACTOR_MOVEMENT *movement = actor->movement;
        if (movement)
        {
            CHARACTER_MOVEMENT *character = movement->character;
            if (character)
            {
                character->launch_response[0] = 0 - impulse.u[2];
                reply = 0 - impulse.u[1];
                character->launch_response[1] = reply;
            }
        }
    }
    return reply;
}

uint32 PlayerJumpCASAnimCB(sint16 id, uint32 kind)
{
    FUNCTION_MARKER(0x80024C40, "SCUS_942.40");
    LEVEL_OBJECT_TABLE table = level_object_table();
    GAME_OBJECT *actor = level_object_from(table, id)->actor;
    return actor_jump_impulse(actor, kind);
}

static uint32 MovementGobjSetOrientation(GAME_OBJECT *actor, const VEC3 *dir, uint32 twist)
{
    ACTOR_MOVEMENT *movement;
    FRAME *frame;
    uint32 yaw;
    FUNCTION_MARKER(0x80047EC8, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
    {
        frame = actor->animation->frame;
        frame_set_orientation(frame, NULL, (dir ? dir : NULL), twist);
        return 1;
    }
    EGSGeometryFIX_VectorGetAngleFromXZPlane(dir, &movement->rotation.next[0].u[0]);
    yaw = ratan2((sint32)dir->u[0], (sint32)dir->u[2]);
    movement = actor->movement;
    movement->rotation.next[0].u[1] = yaw;
    movement = actor->movement;
    movement->rotation.next[0].u[2] = twist;
    return 1;
}

static uint32 MovementGobjLookAtGobj(GAME_OBJECT *actor, const GAME_OBJECT *target, uint32 twist)
{
    FRAME *frame;
    FUNCTION_MARKER(0x80047F74, "SCUS_942.40");
    if (!actor || !target)
        return 0;
    frame = target->animation->frame;
    MovementGobjLookAtFrame(actor, frame ? &frame->world : NULL, twist);
    return 1;
}

static uint32 MovementGobjLookAtAnim(GAME_OBJECT *actor, const ANIMATION *target, uint32 twist)
{
    FUNCTION_MARKER(0x80047FB8, "SCUS_942.40");
    if (!actor || !target)
        return 0;
    FRAME *frame = target->frame;
    MovementGobjLookAtFrame(actor, frame ? &frame->world : NULL, twist);
    return 1;
}

static uint32 MovementGobjLookAtFrame(GAME_OBJECT *actor, const MATRIX *matrix, uint32 twist)
{
    ACTOR_MOVEMENT *movement;
    uint32 y, z, yaw;
    VEC3 delta;
    FUNCTION_MARKER(0x80047FF4, "SCUS_942.40");
    if (!actor || !matrix)
        return 0;
    movement = actor->movement;
    if (!movement)
    {
        frame_look_at(actor->animation->frame, matrix, twist);
        return 1;
    }
    y = movement->translation.cur[0].u[1];
    z = movement->translation.cur[0].u[2];
    delta.u[0] = matrix->t[0] - movement->translation.cur[0].u[0];
    delta.u[1] = 0 - ((uint32)matrix->t[1]) - y;
    delta.u[2] = matrix->t[2] - z;
    movement = actor->movement;
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&delta, &movement->rotation.next[0].u[0]);
    yaw = ratan2((sint32)delta.u[0], (sint32)delta.u[2]);
    movement = actor->movement;
    movement->rotation.next[0].u[1] = yaw;
    movement = actor->movement;
    movement->rotation.next[0].u[2] = twist;
    return 1;
}

uint32 MovementGobjLookAtPoint(GAME_OBJECT *actor, const VEC3 *target, uint32 twist)
{
    FUNCTION_MARKER(0x80048108, "SCUS_942.40");
    ACTOR_MOVEMENT *movement;
    FRAME *frame;
    uint32 y, z, yaw;
    VEC3 delta;
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
    {
        frame = actor->animation->frame;
        frame_look_at_point(frame, NULL, target, twist);
        return 1;
    }
    y = movement->translation.cur[0].u[1];
    z = movement->translation.cur[0].u[2];
    delta.u[0] = target->u[0] - movement->translation.cur[0].u[0];
    delta.u[1] = target->u[1] - y;
    delta.u[2] = target->u[2] - z;
    movement = actor->movement;
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&delta, &movement->rotation.next[0].u[0]);
    yaw = ratan2((sint32)delta.u[0], (sint32)delta.u[2]);
    movement = actor->movement;
    movement->rotation.next[0].u[1] = yaw;
    movement = actor->movement;
    movement->rotation.next[0].u[2] = twist;
    return 1;
}

sint32 MovementGobjCrouchCAS(sint16 id, sint32 event)
{
    FUNCTION_MARKER(0x8004BAA8, "SCUS_942.40");
    LEVEL_OBJECT_TABLE table = level_object_table();
    GAME_OBJECT *actor = level_object_from(table, id)->actor;
    sint32 flags, pad_mode, edge;
    if (event == 78)
    {
        if (!(actor->character_animation->flags[0] & 2))
        {
            flags = actor->character_animation->flags[0] & 0x100000;
            if (flags)
                return flags;
            return CASRequestAction(id, 11);
        }
        pad_mode = GameSysJoystickGetMode();
        if (pad_mode == 6)
            return pad_mode;
        edge = (uint8)FriendlyGobjGetFoundEdge(actor, 3, 1);
        if (!edge)
            return edge;
        return CASRequestAction(id, 27);
    }
    if (actor->movement->character->mode == 5 || actor->movement->character->mode - 8 < 2)
        return CASRequestAction(id, 78);
    return 0;
}

sint32 MovementGobjMoveCAS(sint16 id)
{
    FUNCTION_MARKER(0x8004B7C4, "SCUS_942.40");
    LEVEL_OBJECT_TABLE table = level_object_table();
    GAME_OBJECT *actor = level_object_from(table, id)->actor;
    CHARACTER_ANIMATION *cas = actor->character_animation;
    uint32 flags;
    if (cas->mode.kind == 8)
        return (sint32)MovementCharacterRelative(id);
    flags = cas->flags[0] & 0x80000;
    if (!flags)
        return MovementWorldRelative(id);
    return (sint32)flags;
}

static uint32 MovementGobjTranslationInfoReset(GAME_OBJECT *actor, const VEC4 *pos)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x800484A8, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    MovementBasicInfoReset(&movement->translation, pos);
    return 1;
}

static uint32 MovementGobjRotationInfoReset(GAME_OBJECT *actor, const VEC4 *angles)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x800484E8, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    MovementBasicInfoReset(&movement->rotation, angles);
    return 1;
}

static uint32 MovementGobjTranslationInfoUpdateCurrent(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x80048528, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    MovementBasicInfoUpdateCurrent(&movement->translation);
    return 1;
}

static uint32 MovementGobjRotationInfoUpdateCurrent(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x80048568, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    MovementBasicInfoUpdateCurrent(&movement->rotation);
    return 1;
}

static uint32 MovementGobjTranslationInfoUpdate(GAME_OBJECT *actor, const VEC4 *pos)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x800485A8, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    MovementBasicInfoUpdate(&movement->translation, pos);
    return 1;
}

static uint32 MovementGobjRotationInfoUpdate(GAME_OBJECT *actor, const VEC4 *angles)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x800485E8, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    MovementBasicInfoUpdate(&movement->rotation, angles);
    return 1;
}

sint32 MovementUpdateBeforeDisplay(void)
{
    FUNCTION_MARKER(0x8004A0B4, "SCUS_942.40");
    iMovementUpdate7();
    return 1;
}

void SYSGameInit(void)
{
    FUNCTION_MARKER(0x80016A58, "SCUS_942.40");
    movement_requests_reset();
}

sint32 MovementUpdateAfterDisplay(void)
{
    FUNCTION_MARKER(0x80049FDC, "SCUS_942.40");
    iMovementUpdate1();
    AnimateProcess(1);
    iMovementUpdate1_1();
    iMovementUpdate1_2();
    iMovementUpdate5();
    iMovementUpdate3();
    iMovementUpdate4();
    movement_react();
    AnimateProcess(0);
    return 1;
}

static LIST_NODE *shadow_requests;
static RENDER_PRIMITIVE shadow_quads[6][4];
static HD_EFFECT_HISTORY shadow_snapshots[6];
static uint16 shadow_img[32][16];

const HD_EFFECT_HISTORY *actor_shadow_render(const void *visual)
{
    for (uint32 i = 0; i < 6; ++i)
    {
        if (visual == &shadow_quads[i][0])
        {
            return &shadow_snapshots[i];
        }
    }
    return NULL;
}

static void actor_shadow_capture(CHARACTER_MOVEMENT *character, RENDER_PRIMITIVE *quads, const VEC3 vertices[4])
{
    MATRIXF matrix;
    for (uint32 row = 0; row < 3; ++row)
    {
        matrix.t[row] = character->shadow_matrix.t[row];
        for (uint32 column = 0; column < 3; ++column)
        {
            matrix.m[row][column] = character->shadow_matrix.m[row][column] / 4096.0f;
        }
    }
    static const uint8 order[4] = {0, 1, 3, 2};
    VECTORF points[4];
    for (uint32 i = 0; i < 4; ++i)
    {
        const VEC3 *source = &vertices[order[i]];
        VECTORF local = {(sint32)source->u[0], (sint32)source->u[1], (sint32)source->u[2]};
        RotTransf(&matrix, &local, &points[i]);
        points[i].vy = -points[i].vy;
    }
    hd_quad_capture(&character->shadow_render, points, quads->packet.ft4.rgbc.rgbc);
    for (uint32 i = 0; i < 6; ++i)
    {
        if (quads == &shadow_quads[i][0])
        {
            shadow_snapshots[i] = character->shadow_render;
            break;
        }
    }
}

static const VEC4 shadow_bounds[2] = {
    {.u = {0u - 32u, 0, 0u - 16u, 0}},
    {.u = {32, 0, 16, 0}},
};
static const uint32 shadow_parts[5] = {0, 7, 1, 9, 3};
static const VEC4 shadow_radii[5] = {
    {.u = {32, 0, 16, 0}},
    {.u = {12, 0, 16, 0}},
    {.u = {12, 0, 16, 0}},
    {.u = {3, 0, 3, 0}},
    {.u = {3, 0, 3, 0}},
};
static const MATRIX shadow_zero_matrix = {0};
static const VEC4 shadow_up = {
    .u = {0, 4096, 0, 0}
};

static sint32 shadow_signed_scale(sint32 val, uint32 shift)
{
    if (val >= 0)
        return val >> shift;
    return (sint32)(0 - (uint32)(((sint32)(0 - (uint32)val)) >> shift));
}

static sint32 actor_shadow_bounds(GAME_OBJECT *actor, VEC3 *center, VEC3 *vertices, sint32 count)
{
    FUNCTION_MARKER(0x80093AC0, "SCUS_942.40");
    ACTOR_MOVEMENT *movement;
    uint32 part, coord;
    VEC4 bounds[2];
    uint32 parts[5];
    VEC4 radii[5], pos, up;
    uint32 x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
    VEC3 facing, local, axis_x, axis_z;
    VEC3 extent_x, extent_z, half_x, half_z;
    VEC3 offset_x, offset_z;
    sint32 half_w, half_d, cx, cz, min_x, max_x, min_z, max_z;
    MATRIX matrix, transpose;
    sint32 idx, component;
    if ((uint32)actor->runtime_flags[2] - 1 >= 2 || !(actor->animation->master->flags & 0x400000) || actor->animation->flags[0] & 0x10 || !actor->movement)
        return 0;
    for (idx = 0; idx < 2; ++idx)
    {
        bounds[idx] = shadow_bounds[idx];
    }
    for (idx = 0; idx < 5; ++idx)
    {
        parts[idx] = shadow_parts[idx];
    }
    for (idx = 0; idx < 5; ++idx)
    {
        for (component = 0; component < 4; ++component)
        {
            radii[idx].u[component] = shadow_radii[idx].u[component];
        }
    }
    transpose = shadow_zero_matrix;
    movement = actor->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        pos.u[idx] = movement->translation.cur[0].u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        up.u[idx] = shadow_up.u[idx];
    }
    facing.v[0] = actor->animation->frame->world.m[0][2];
    facing.v[1] = actor->animation->frame->world.m[1][2];
    facing.v[2] = actor->animation->frame->world.m[2][2];
    facing.v[1] = 0 - (uint32)facing.v[1];
    if (facing.v[1])
    {
        facing.v[1] = 0;
        GTEMath_VectorNormal(&facing, &facing);
    }
    matrix.m[0][0] = (sint16)facing.v[2];
    matrix.m[0][1] = (sint16)up.u[0];
    matrix.m[0][2] = (sint16)facing.v[0];
    matrix.m[1][0] = 0;
    matrix.m[1][1] = (sint16)up.u[1];
    matrix.m[1][2] = (sint16)facing.v[1];
    matrix.m[2][0] = (sint16)(0 - (uint32)facing.v[0]);
    matrix.m[2][1] = (sint16)up.u[2];
    matrix.m[2][2] = (sint16)facing.v[2];
    // define the original matrix's three unproduced translation words
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    TransposeMatrix(&matrix, &transpose);
    transpose.t[0] = matrix.t[0];
    transpose.t[1] = matrix.t[1];
    transpose.t[2] = matrix.t[2];
    SetRotMatrix(&transpose);
    SetTransMatrix(&transpose);
    min_x = bounds[0].u[0];
    max_x = bounds[1].u[0];
    min_z = bounds[0].u[2];
    max_z = bounds[1].u[2];
    for (idx = 0; idx < 5; ++idx)
    {
        uint32 dx, dy, dz;
        sint32 low_x, high_x, low_z, high_z;
        part = parts[idx];
        dx = actor->animation->parts[part]->world.t[0];
        dy = actor->animation->parts[part]->world.t[1];
        dz = actor->animation->parts[part]->world.t[2];
        dx -= pos.u[0];
        dz -= pos.u[2];
        dy = 0 - dy - pos.u[1];
        xport_gte_write_data(0, (uint16)dx | (uint32)(uint16)dy << 16);
        xport_gte_write_data(1, up.u[1] & 0xFFFF0000 | (uint16)dz);
        xport_gte_execute(0x486012);
        local.v[0] = xport_gte_read_data(9);
        local.v[1] = xport_gte_read_data(10);
        local.v[2] = xport_gte_read_data(11);
        high_x = local.v[0] + radii[idx].u[0];
        high_z = local.v[2] + radii[idx].u[2];
        low_x = local.v[0] - radii[idx].u[0];
        low_z = local.v[2] - radii[idx].u[2];
        if (max_x < high_x)
            max_x = high_x;
        if (low_x < min_x)
            min_x = low_x;
        if (max_z < high_z)
            max_z = high_z;
        if (low_z < min_z)
            min_z = low_z;
    }
    axis_x.v[0] = matrix.m[0][0];
    axis_x.v[1] = matrix.m[1][0];
    axis_x.v[2] = matrix.m[2][0];
    axis_z.v[0] = matrix.m[0][2];
    axis_z.v[1] = matrix.m[1][2];
    axis_z.v[2] = matrix.m[2][2];
    half_w = (sint32)((uint32)max_x - (uint32)min_x) / 2;
    half_d = (sint32)((uint32)max_z - (uint32)min_z) / 2;
    for (component = 0; component < 3; ++component)
    {
        sint32 x_term = axis_x.v[component], z_term = axis_z.v[component];
        if (component != 1)
        {
            x_term = (uint32)x_term * (uint32)half_w;
            z_term = (uint32)z_term * (uint32)half_d;
        }
        extent_x.v[component] = shadow_signed_scale(x_term, 12);
        extent_z.v[component] = shadow_signed_scale(z_term, 12);
    }
    cx = (sint32)((uint32)max_x + (uint32)min_x) / 2;
    cz = (sint32)((uint32)max_z + (uint32)min_z) / 2;
    for (component = 0; component < 3; ++component)
    {
        sint32 x_term = axis_x.v[component], z_term = axis_z.v[component];
        if (component != 1)
        {
            x_term = (uint32)x_term * (uint32)cx;
            z_term = (uint32)z_term * (uint32)cz;
        }
        offset_x.v[component] = shadow_signed_scale(x_term, 12);
        offset_z.v[component] = shadow_signed_scale(z_term, 12);
    }
    for (component = 0; component < 3; ++component)
    {
        center->u[component] = offset_x.v[component] + (uint32)offset_z.v[component];
    }
    half_x.v[0] = shadow_signed_scale(extent_x.v[0], 1);
    half_x.v[1] = extent_x.v[1];
    half_x.v[2] = shadow_signed_scale(extent_x.v[2], 1);
    half_z.v[0] = shadow_signed_scale(extent_z.v[0], 1);
    half_z.v[1] = extent_z.v[1];
    half_z.v[2] = shadow_signed_scale(extent_z.v[2], 1);
    if (count == 6 || count == 8)
    {
        for (component = 0; component < 3; ++component)
        {
            vertices[0].u[component] = extent_z.v[component] - (uint32)half_x.v[component];
        }
        for (component = 0; component < 3; ++component)
        {
            vertices[1].u[component] = extent_z.v[component] + (uint32)half_x.v[component];
        }
        if (count == 6)
        {
            vertices[2].u[0] = extent_x.v[0];
            vertices[2].u[1] = extent_x.v[1];
            vertices[2].u[2] = extent_x.v[2];
            x0 = vertices[0].u[0];
            y0 = vertices[0].u[1];
            z0 = vertices[0].u[2];
            vertices[3].u[0] = 0 - x0;
            x1 = vertices[1].u[0];
            vertices[3].u[2] = 0 - z0;
            y1 = vertices[1].u[1];
            vertices[4].u[0] = 0 - x1;
            z1 = vertices[1].u[2];
            vertices[3].u[1] = y0;
            vertices[4].u[1] = y1;
            x2 = vertices[2].u[0];
            vertices[4].u[2] = 0 - z1;
            vertices[5].u[0] = 0 - x2;
            z2 = vertices[2].u[2];
            y2 = vertices[2].u[1];
            vertices[5].u[1] = y2;
            vertices[5].u[2] = 0 - z2;
        }
        else
        {
            for (component = 0; component < 3; ++component)
            {
                vertices[2].u[component] = extent_x.v[component] + (uint32)half_z.v[component];
            }
            for (component = 0; component < 3; ++component)
            {
                vertices[3].u[component] = extent_x.v[component] - (uint32)half_z.v[component];
            }
            x0 = vertices[0].u[0];
            y0 = vertices[0].u[1];
            z0 = vertices[0].u[2];
            vertices[4].u[0] = 0 - x0;
            x1 = vertices[1].u[0];
            vertices[4].u[1] = y0;
            y1 = vertices[1].u[1];
            vertices[4].u[2] = 0 - z0;
            z1 = vertices[1].u[2];
            vertices[5].u[0] = 0 - x1;
            x2 = vertices[2].u[0];
            vertices[5].u[1] = y1;
            y2 = vertices[2].u[1];
            vertices[5].u[2] = 0 - z1;
            z2 = vertices[2].u[2];
            vertices[6].u[0] = 0 - x2;
            x3 = vertices[3].u[0];
            vertices[6].u[1] = y2;
            y3 = vertices[3].u[1];
            vertices[6].u[2] = 0 - z2;
            z3 = vertices[3].u[2];
            vertices[7].u[0] = 0 - x3;
            vertices[7].u[1] = y3;
            vertices[7].u[2] = 0 - z3;
        }
    }
    else if (count == 4)
    {
        for (component = 0; component < 3; ++component)
        {
            vertices[0].u[component] = extent_z.v[component] - (uint32)extent_x.v[component];
        }
        vertices[1].u[0] = extent_z.v[0] + (uint32)extent_x.v[0];
        y0 = vertices[0].u[1];
        vertices[1].u[1] = extent_z.v[1] + (uint32)extent_x.v[1];
        x0 = vertices[0].u[0];
        z0 = vertices[0].u[2];
        vertices[2].u[1] = y0;
        vertices[2].u[0] = 0 - x0;
        x1 = vertices[1].u[0];
        vertices[1].u[2] = extent_z.v[2] + (uint32)extent_x.v[2];
        y1 = vertices[1].u[1];
        vertices[2].u[2] = 0 - z0;
        z1 = vertices[1].u[2];
        vertices[3].u[0] = 0 - x1;
        vertices[3].u[1] = y1;
        vertices[3].u[2] = 0 - z1;
    }
    else
        return 0;
    for (idx = 0; idx < count; ++idx)
    {
        for (component = 0; component < 3; ++component)
        {
            coord = vertices[idx].u[component];
            coord += center->u[component];
            vertices[idx].u[component] = coord;
        }
    }
    return 1;
}

static sint32 actor_shadow_colour(GAME_OBJECT *actor, uint8 rgb[3])
{
    FUNCTION_MARKER(0x800937DC, "SCUS_942.40");
    ANIMATION *anim;
    ANIMATION_LIGHTING *lighting;
    uint32 peak;
    sint32 intensity;
    anim = actor->animation;
    if (!(anim->master->flags & 0x00400000))
        return 0;
    lighting = anim->lighting;
    if (lighting->color.g < lighting->color.b && lighting->color.r < lighting->color.b || lighting->color.g >= lighting->color.b && lighting->color.r < lighting->color.g)
    {
        peak = (uint16)lighting->color.g;
        if (lighting->color.g < lighting->color.b)
            peak = lighting->color.b;
        intensity = (sint16)peak;
    }
    else
        intensity = lighting->color.r;
    intensity /= 16;
    if (intensity <= 0)
        intensity = 0;
    else if (intensity >= 256)
        intensity = 255;
    rgb[2] = (uint8)intensity;
    rgb[1] = (uint8)intensity;
    rgb[0] = (uint8)intensity;
    return 1;
}

static uint32 actor_shadow_draw(RENDER_PRIMITIVE *quads, const VEC3 *center, const VEC3 *vertices, sint32 count, const uint8 rgb[3])
{
    FUNCTION_MARKER(0x800938CC, "SCUS_942.40");
    uint32 used = 0, idx;
    RENDER_PRIMITIVE *quad;
    LIST_NODE *node;
    sint32 depth;
    if (count != 4)
        return 4;
    if ((sint32)vertices[0].u[2] > 0 && (sint32)vertices[1].u[2] > 0 && (sint32)vertices[2].u[2] > 0 && (sint32)vertices[3].u[2] > 0)
    {
        const QUAD_TEXTURE tex = {2, 768, 160, 16, 32, 768, 483};
        quad_build(quads, vertices[0].u[0] - (vertices[0].u[1] << 16), vertices[1].u[0] - (vertices[1].u[1] << 16), vertices[3].u[0] - (vertices[3].u[1] << 16), vertices[2].u[0] - (vertices[2].u[1] << 16), (((uint32)rgb[2] >> 2) << 16) + (((uint32)rgb[1] >> 2) << 8) + ((uint32)rgb[0] >> 2), &tex, 2);
        setSemiTrans(&quads->packet.ft4, 1);
        depth = (sint32)((center->u[2] - 128) * 3) / 16;
        if (depth < 0)
            depth = 0;
        node = quads->node;
        quads->depth = depth;
        if (!node)
        {
            EGSDisplayAddPoly(game_camera.view, quads);
        }
        used = 1;
    }
    quad = quads + used;
    for (idx = used; idx < 4; ++idx)
    {
        if (quad->node)
        {
            EGSDisplayDeletePoly(game_camera.view, quad);
        }
        ++quad;
    }
    return 0;
}

static sint32 actor_shadow_project(GAME_OBJECT *actor, RENDER_PRIMITIVE quads[4], sint32 count)
{
    FUNCTION_MARKER(0x80094668, "SCUS_942.40");
    ACTOR_MOVEMENT *movement;
    uint32 aim_mode, idx;
    VIEW *view;
    CHARACTER_MOVEMENT *character;
    VEC3 center, vertices[8], scr_center, scr[8];
    VEC4 pos;
    uint8 rgb[3];
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement || !movement->character || !(uint8)actor_shadow_bounds(actor, &center, vertices, count) || !(uint8)actor_shadow_colour(actor, rgb))
        return 0;
    movement = actor->movement;
    pos.u[0] = movement->translation.cur[0].u[0];
    pos.u[1] = movement->translation.cur[0].u[1];
    pos.u[2] = movement->translation.cur[0].u[2];
    pos.u[3] = movement->translation.cur[0].u[3];
    pos.u[1] = actor->movement->floor_height;
    aim_mode = player_aim.mode;
    character = actor->movement->character;
    character->shadow_matrix.t[0] = pos.u[0];
    character->shadow_matrix.t[1] = pos.u[1];
    character->shadow_matrix.t[2] = pos.u[2];
    view = 0;
    if (aim_mode == 2)
        view = sniper_camera.view;
    if (!view)
        view = game_camera.view;
    view_set_local_matrix(view, &character->shadow_matrix);
    EGSDisplayTransformWorldToScreen(&center, &scr_center);
    if ((sint32)scr_center.u[2] <= 0)
        return 0;
    for (idx = 0; (sint32)idx < count; ++idx)
    {
        EGSDisplayTransformWorldToScreen(&vertices[idx], &scr[idx]);
    }
    actor_shadow_draw(quads, &scr_center, scr, count, rgb);
    if (count == 4 && quads->node)
    {
        actor_shadow_capture(character, quads, vertices);
    }
    return 1;
}

static uint32 actor_shadow_clear(RENDER_PRIMITIVE quads[4])
{
    uint32 idx;
    FUNCTION_MARKER(0x80094820, "SCUS_942.40");
    for (idx = 0; idx < 4; ++idx)
    {
        if (quads->node)
        {
            EGSDisplayDeletePoly(game_camera.view, quads);
        }
        ++quads;
    }
    return 0;
}

uint32 ShadowInit(void)
{
    sint32 row, col, shadow, quad, dx, dy, abs_x, abs_y, distance, falloff, shade;
    VEC3 offset;
    uint32 pix, opacity_q12;
    FUNCTION_MARKER(0x80093540, "SCUS_942.40");
    shadow_requests = NULL;
    memset(shadow_snapshots, 0, sizeof(shadow_snapshots));
    for (shadow = 0; shadow < 6; ++shadow)
    {
        for (quad = 3; quad >= 0; --quad)
        {
            shadow_quads[shadow][quad].node = NULL;
        }
    }
    for (row = 0; row < 32; ++row)
    {
        for (col = 0; col < 16; ++col)
        {
            dx = (col - 7) * 512;
            dy = (row - 15) * 256;
            offset.u[0] = dx;
            offset.u[1] = dy;
            offset.u[2] = 0;
            EGSMath_VectorModulus(&offset, &distance);
            falloff = (sint32)((4096 - (uint32)distance) * 155) / 3 / 4096;
            abs_x = dx;
            abs_y = dy;
            if (abs_x < 0)
                abs_x = -abs_x;
            if (abs_y < 0)
                abs_y = -abs_y;
            opacity_q12 = (uint32)falloff * (4096 - (abs_x >= abs_y ? abs_x : abs_y) / 4);
            if ((sint32)opacity_q12 < 0)
                shade = 0 - (uint32)((sint32)(0 - opacity_q12) >> 12);
            else
                shade = (sint32)opacity_q12 >> 12;
            if (shade < 0)
                shade = 0;
            else if (shade >= 32)
                shade = 31;
            pix = 0x8000 | shade | shade << 5 | shade << 10;
            shadow_img[row][col] = (uint16)pix;
        }
    }
    return 0;
}

sint32 ShadowProcess(void)
{
    PSX_RECT rect = {768, 160, 16, 32};
    LIST_NODE *node, *next;
    uint32 used = 0, slot;
    RENDER_PRIMITIVE(*quads)[4] = shadow_quads;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x80094888, "SCUS_942.40");
    graphics_upload(&rect, (RESOURCE_SPAN){(const uint8 *)shadow_img, sizeof(shadow_img)});
    node = shadow_requests;
    while (node)
    {
        next = node->next;
        if (used < 6)
        {
            actor = node->value;
            if (actor_shadow_project(actor, *quads, 4) & 0xFF)
            {
                ++quads;
                ++used;
            }
        }
        EGSListRemove(&shadow_requests, node);
        node = next;
    }
    if (used >= 6)
        return used << 1;
    slot = used;
    quads = shadow_quads + slot;
    do
    {
        actor_shadow_clear(*quads);
        ++slot;
        ++quads;
    } while (slot < 6);
    return 0;
}

sint32 ShadowCalculateProjectionMatrix(const VEC4 *normal, MATRIX *matrix)
{
    /* main 80013554..800135b3: projection basis and plane defaults */
    static const VEC4 frame_default[2][2] = {
        {{.u = {4096, 0, 0, 0}}, {.u = {0, 4096, 0, 0}}},
        {{.u = {0, 0, 4096, 0}}, {.u = {0, 0, 0, 0}}   },
    };
    static const VEC4 plane_default[2] = {
        {.u = {0, 0, 0, 0}},
        {.u = {0, 0, 0, 0}},
    };
    VEC4 basis[3], origin, plane[2];
    uint32 idx, x_height, z_height;
    FUNCTION_MARKER(0x8009498C, "SCUS_942.40");
    uint8 valid;
    for (idx = 0; idx < 4; ++idx)
    {
        basis[0].u[idx] = frame_default[0][0].u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        basis[1].u[idx] = frame_default[0][1].u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        basis[2].u[idx] = frame_default[1][0].u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        origin.u[idx] = frame_default[1][1].u[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        basis[0].u[idx] = (sint32)basis[0].u[idx] / 32;
    }
    for (idx = 0; idx < 2; ++idx)
    {
        plane[idx] = plane_default[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        plane[1].u[idx] = normal->v[idx];
    }
    EGSGeometryINT_PointProjectOnPlaneAlongY(&basis[0].xyz, plane, &valid, &x_height);
    if (!valid)
        return valid;
    basis[0].u[0] <<= 5;
    basis[0].u[1] = x_height << 5;
    basis[0].u[2] <<= 5;
    for (idx = 0; idx < 3; ++idx)
    {
        basis[2].u[idx] = (sint32)basis[2].u[idx] / 32;
    }
    for (idx = 0; idx < 2; ++idx)
    {
        plane[idx] = plane_default[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        plane[1].u[idx] = normal->v[idx];
    }
    EGSGeometryINT_PointProjectOnPlaneAlongY(&basis[2].xyz, plane, &valid, &z_height);
    if (!valid)
        return valid;
    basis[2].u[0] <<= 5;
    basis[2].u[1] = z_height << 5;
    basis[2].u[2] <<= 5;
    if (basis[0].u[0] + 32358 > 0xFCCC || basis[0].u[1] + 32358 > 0xFCCC || basis[0].u[2] + 32358 > 0xFCCC)
        EGSMathFIX_VectorScaleToLength(&basis[0].xyz, 32358, &basis[0].xyz);
    if (basis[2].u[0] + 32358 > 0xFCCC || basis[2].u[1] + 32358 > 0xFCCC || basis[2].u[2] + 32358 > 0xFCCC)
        EGSMathFIX_VectorScaleToLength(&basis[2].xyz, 32358, &basis[2].xyz);
    matrix->m[0][0] = (sint16)(uint16)basis[0].u[0];
    matrix->m[1][0] = (sint16)(uint16)basis[0].u[1];
    matrix->m[2][0] = (sint16)(uint16)basis[0].u[2];
    matrix->m[0][1] = (sint16)(uint16)basis[1].u[0];
    matrix->m[1][1] = (sint16)(uint16)basis[1].u[1];
    matrix->m[2][1] = (sint16)(uint16)basis[1].u[2];
    matrix->m[0][2] = (sint16)(uint16)basis[2].u[0];
    matrix->m[1][2] = (sint16)(uint16)basis[2].u[1];
    matrix->m[2][2] = (sint16)(uint16)basis[2].u[2];
    matrix->t[0] = origin.u[0];
    matrix->t[1] = origin.u[1];
    matrix->t[2] = origin.u[2];
    return valid;
}

LIST_NODE *shadow_request(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80094DC0, "SCUS_942.40");
    return EGSListAdd(&shadow_requests, actor);
}
