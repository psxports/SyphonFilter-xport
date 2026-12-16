#include "geometry.h"
#include "game.h"
#include "motion.h"

sint32 MovementBasicInfoReset(MOTION_STATE *motion, const VEC4 *pose)
{
    uint32 x, y, z, w, phase, channel;
    FUNCTION_MARKER(0x800482B8, "SCUS_942.40");
    if (pose)
    {
        x = pose->u[0];
        y = pose->u[1];
        z = pose->u[2];
        w = pose->u[3];
        motion->cur[0].x = x;
        motion->cur[0].y = y;
        motion->cur[0].z = z;
        motion->cur[0].w = w;
        x = pose->u[0];
        y = pose->u[1];
        z = pose->u[2];
        w = pose->u[3];
        motion->next[0].x = x;
        motion->next[0].y = y;
        motion->next[0].z = z;
        motion->next[0].w = w;
    }
    for (phase = 0; phase < 2; ++phase)
    {
        VEC4 *channels = phase ? motion->next : motion->cur;
        for (channel = 1; channel < 4; ++channel)
        {
            channels[channel].x = 0;
            channels[channel].y = 0;
            channels[channel].z = 0;
        }
    }
    return 1;
}

sint32 MovementBasicInfoUpdate(MOTION_STATE *motion, const VEC4 *pose)
{
    uint32 pose_x, pose_y, pose_z, pose_w;
    uint32 prev_x, prev_y, prev_z;
    uint32 step_x, step_y, step_z, step_w;
    uint32 vel_x, vel_y, vel_z;
    uint32 prev_vel_x, prev_vel_y, prev_vel_z;
    FUNCTION_MARKER(0x80048354, "SCUS_942.40");
    pose_x = pose->u[0];
    pose_y = pose->u[1];
    pose_z = pose->u[2];
    pose_w = pose->u[3];
    motion->next[0].x = pose_x;
    motion->next[0].y = pose_y;
    motion->next[0].z = pose_z;
    motion->next[0].w = pose_w;
    pose_x = motion->next[0].x;
    prev_x = motion->cur[0].x;
    pose_y = motion->next[0].y;
    prev_y = motion->cur[0].y;
    motion->next[1].x = pose_x - prev_x;
    pose_z = motion->next[0].z;
    prev_z = motion->cur[0].z;
    motion->next[1].y = pose_y - prev_y;
    step_x = motion->next[1].x;
    motion->next[1].z = pose_z - prev_z;
    step_y = motion->next[1].y;
    motion->next[1].x = step_x << 12;
    step_z = motion->next[1].z;
    motion->next[1].y = step_y << 12;
    motion->next[1].z = step_z << 12;
    vel_x = motion->next[1].x;
    vel_y = motion->next[1].y;
    vel_z = motion->next[1].z;
    step_w = motion->next[1].w;
    motion->next[2].x = vel_x;
    motion->next[2].y = vel_y;
    motion->next[2].z = vel_z;
    motion->next[2].w = step_w;
    vel_x = motion->next[2].x;
    prev_vel_x = motion->cur[2].x;
    prev_vel_y = motion->cur[2].y;
    prev_vel_z = motion->cur[2].z;
    motion->next[3].x = vel_x - prev_vel_x;
    vel_y = motion->next[2].y;
    vel_z = motion->next[2].z;
    motion->next[3].y = vel_y - prev_vel_y;
    motion->next[3].z = vel_z - prev_vel_z;
    return 1;
}

sint32 MovementBasicInfoUpdateCurrent(MOTION_STATE *motion)
{
    FUNCTION_MARKER(0x80048420, "SCUS_942.40");
    for (uint32 idx = 0; idx < 4; ++idx)
    {
        motion->cur[idx] = motion->next[idx];
    }
    return 1;
}

sint32 camera_motion_component_update(MOTION_COMPONENT *motion, const VEC4 *pose, sint8 vector)
{
    uint32 idx, coord, vel, acc;
    FUNCTION_MARKER(0x80019A3C, "SCUS_942.40");
    if (vector == 0)
    {
        uint32 prev_pos = motion->pos.x;
        uint32 prev_vel = motion->vel.x;
        coord = pose->u[0];
        motion->pos.x = coord;
        vel = (coord - prev_pos) << 12;
        motion->vel.x = vel;
        acc = vel - prev_vel;
        motion->acc.x = acc;
        return (sint32)acc;
    }
    VEC4 prev_pos = motion->pos;
    VEC4 prev_vel = motion->vel;
    VEC4 sample;
    for (idx = 0; idx < 4; ++idx)
    {
        sample.u[idx] = pose->u[idx];
    }
    motion->pos = sample;
    for (idx = 0; idx < 3; ++idx)
    {
        coord = motion->pos.u[idx];
        motion->vel.u[idx] = coord - prev_pos.u[idx];
    }
    EGSMath_VectorINTtoFIX(&motion->vel.xyz, &motion->vel.xyz);
    for (idx = 0; idx < 3; ++idx)
    {
        acc = motion->vel.u[idx] - prev_vel.u[idx];
        motion->acc.u[idx] = acc;
    }
    return (sint32)acc;
}

sint32 motion_ballistic_velocity(const VEC3 *origin, const VEC3 *target, sint32 loft, sint32 min_pitch, VEC3 *vel)
{
    FUNCTION_MARKER(0x80027094, "SCUS_942.40");
    VEC3 delta;
    VEC3 flat;
    uint32 planar;
    uint32 vertical;
    sint32 range;
    uint32 idx;
    for (idx = 0; idx < 3; ++idx)
    {
        uint32 dst = target->u[idx];
        uint32 src = origin->u[idx];
        delta.u[idx] = dst - src;
    }
    flat.u[0] = delta.u[0];
    flat.u[1] = 0;
    flat.u[2] = delta.u[2];
    EGSMath_VectorModulus(&flat, &range);
    if (!range)
    {
        planar = 0;
        vertical = (sint32)delta.u[1] > 0 ? SquareRoot12((sint32)(21036 * delta.u[1])) : 0;
    }
    else
    {
        sint32 target_pitch;
        sint32 pitch;
        sint32 lift;
        uint32 lift_q12;
        uint32 range_sq = range * (uint32)range;
        EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &target_pitch);
        pitch = 0u - target_pitch;
        if (pitch > 0)
            lift_q12 = loft * (1024u - pitch);
        else
            lift_q12 = (uint32)loft << 10;
        if ((sint32)lift_q12 >= 0)
            lift = (sint32)lift_q12 >> 12;
        else if (lift_q12 == 0x80000000)
            lift = 524288;
        else
            lift = 0;
        pitch = (uint32)pitch + (uint32)lift;
        if (pitch < min_pitch)
            pitch = min_pitch;
        if (pitch < -1023)
            pitch = -1023;
        if (pitch > 1023)
            pitch = 1023;
        if (!pitch)
        {
            uint32 speed_num = (0 - 10518u) * range;
            sint32 height_gap = delta.u[1] << 1;
            sint32 speed_quotient;
            if ((sint32)range_sq <= 204172)
                speed_num *= range;
            if (!height_gap)
                xport_mips_break(7);
            if (height_gap == -1 && speed_num == 0x80000000)
                xport_mips_break(6);
            speed_quotient = (sint32)speed_num / height_gap;
            uint32 planar_sq;
            if ((sint32)range_sq > 204172)
                planar_sq = speed_quotient * (uint32)range;
            else
                planar_sq = speed_quotient;
            planar = SquareRoot12((sint32)planar_sq);
            vertical = 0;
        }
        else
        {
            sint32 s = rsin(pitch);
            sint32 c = rcos(pitch);
            sint32 t = EGSMathFIXDiv(s, c);
            sint32 height_gap = ((delta.u[1] << 12) - (uint32)range * (uint32)t) << 1;
            uint32 speed_num = (0 - 10518u) * range;
            uint32 planar_sq, speed_product, vertical_sq;
            if (height_gap >= 0)
                height_gap = -1;
            if ((sint32)range_sq > 204172)
                planar_sq = EGSMathFIXDiv((sint32)speed_num, height_gap) * (uint32)range;
            else
                planar_sq = EGSMathFIXDiv((sint32)(speed_num * range), height_gap);
            speed_product = EGSMathFIXMul((sint32)planar_sq, t);
            vertical_sq = EGSMathFIXMul((sint32)speed_product, t);
            vertical = SquareRoot12((sint32)vertical_sq);
            if (t < 0)
                vertical = 0 - vertical;
            planar = EGSMathFIXDiv((sint32)vertical, t);
        }
    }
    GTEMath_VectorNormal(&flat, &flat);
    uint32 vel_x = EGSMathFIXMul((sint32)flat.u[0], (sint32)planar);
    vel->u[0] = vel_x;
    uint32 vel_y = EGSMathFIXMul((sint32)flat.u[1], (sint32)planar);
    vel->u[1] = vel_y;
    uint32 vel_z = EGSMathFIXMul((sint32)flat.u[2], (sint32)planar);
    vel->u[2] = vel_z;
    vel->u[1] = vertical;
    return (sint32)vertical;
}

static sint32 PhysicsApplyFrictionToVelocity(sint32 amount, const VEC3 *v, sint32 mode, const VEC3 *normal, VEC3 *out);

static sint32 PhysicsApplyFrictionToVelocity(sint32 amount, const VEC3 *v, sint32 mode, const VEC3 *normal, VEC3 *out)
{
    sint32 length, factor, neg_scale, component;
    uint32 axis;
    FUNCTION_MARKER(0x80022674, "SCUS_942.40");
    if (amount <= 0 || normal && !normal->u[0] && !normal->u[1] && !normal->u[2] || v && !v->u[0] && !v->u[1] && !v->u[2])
    {
        out->u[0] = 0;
        out->u[1] = 0;
        out->u[2] = 0;
        return 1;
    }
    if (mode == 0)
    {
        EGSMath_VectorModulus(v, &length);
        if (amount < length)
        {
            neg_scale = 0u - amount;
            out->u[0] = EGSMathFIXMul((sint32)v->u[0], neg_scale);
            out->u[1] = EGSMathFIXMul((sint32)v->u[1], neg_scale);
            out->u[2] = EGSMathFIXMul((sint32)v->u[2], neg_scale);
            out->u[0] = EGSMathFIXDiv(((sint32)out->u[0]), length);
            out->u[1] = EGSMathFIXDiv(((sint32)out->u[1]), length);
            out->u[2] = EGSMathFIXDiv(((sint32)out->u[2]), length);
        }
        else
            EGSMath_VectorNegate(v, out);
    }
    else if (mode == 1 || mode == 2)
    {
        factor = amount;
        if (mode == 2)
        {
            EGSMath_VectorModulus(v, &length);
            factor = EGSMathFIXMul(amount, length);
        }
        if (factor < 4096)
        {
            neg_scale = 0u - factor;
            for (axis = 0; axis < 3; ++axis)
            {
                component = EGSMathFIXMul((sint32)v->u[axis], neg_scale);
                out->u[axis] = component;
            }
        }
        else
            EGSMath_VectorNegate(v, out);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        if (!out->u[axis])
        {
            component = v->u[axis];
            out->u[axis] = component > 0 ? 0xFFFFFFFF : (uint32)component >> 31;
        }
    }
    if (normal)
        reject(out, normal, out);
    return 1;
}
