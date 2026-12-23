#include "game.h"

#include "camera.h"

#include "geometry.h"

#include "animation.h"
#include <math.h>
#include "path.h"

sint32 camera_collide(const VEC4 *pos, const VEC3 *delta, const VEC3 *look_dir, VEC4 *pos_ret)
{
    FUNCTION_MARKER(0x800959EC, "SCUS_942.40");
    /* streamed vertices borrow the retained level page buffer */
    uint8 collided = 0;
    GAME_OBJECT *actor = GameCameraGetPrimaryGobj();
    sint32 mode = GameCameraGetAction();
    sint32 phase = camera_transition();
    VEC3 move_dir;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        move_dir.v[axis] = delta->u[axis];
    }
    GTEMath_VectorNormal(&move_dir, &move_dir);
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        VEC3 push, max_push, min_push;
        for (uint32 group = 0; group < 3; ++group)
        {
            VEC3 *dst = group == 0 ? &push : group == 1 ? &max_push : &min_push;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                dst->u[axis] = 0;
            }
        }
        VEC3 center, motion;
        sint32 radius, motion_limit, tolerance, margin;
        if (!pass)
        {
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                center.u[axis] = pos->u[axis];
            }
            (void)pos->u[3];
            radius = 0;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                motion.u[axis] = delta->u[axis] << 12;
            }
            motion_limit = 0;
            tolerance = 0;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                uint32 origin_coord = pos->u[axis];
                uint32 delta_coord = delta->u[axis];
                pos_ret->u[axis] = origin_coord + delta_coord;
            }
            margin = 0x10000;
        }
        else
        {
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                center.u[axis] = pos_ret->u[axis];
            }
            (void)pos_ret->u[3];
            radius = 80;
            motion_limit = 0x8000;
            tolerance = 0x20000;
            motion.u[0] = 0;
            motion.u[1] = 0;
            motion.u[2] = 0;
            margin = 0x20000;
        }
        VEC3 min, max;
        swept_bounds(&center, radius, (sint32)(center.u[1] - radius), (sint32)(center.u[1] + radius), &motion, margin, margin, &min, &max);
        for (uint32 list = 0; list < 2; ++list)
        {
            ANIMATION_FACE *face;
            if (!list)
                face = camera_face_animation.faces;
            else
            {
                face = 0;
                if (actor)
                {
                    if ((uint32)actor->identity == player_input.actor_idx)
                        face = actor->animation->faces;
                }
            }
            if (!face)
                continue;
            do
            {
                COLLISION_FACE *poly = &face->polygon;
                uint32 tag = (uint16)face->polygon.normal_storage.pad;
                LEVEL_OBJECT_TABLE objects = level_object_table();
                uint32 id = ((tag << 18) >> 22) - 1;
                if ((sint32)id >= 0)
                {
                    GAME_OBJECT *owner = level_object_from(objects, id)->actor;
                    if ((uint32)owner->runtime_flags[0] - 1 < 2 && !(mode == 12 && phase == 2))
                        goto next_polygon;
                }
                SVECTOR *vertices[4];
                vertices[0] = poly->vertices[0];
                vertices[1] = poly->vertices[1];
                uint32 vertex_count = poly->vertex_count;
                vertices[2] = poly->vertices[2];
                sint32 vertex_y;
                if (vertex_count == 3)
                    vertex_y = vertices[0]->vy;
                else if (vertex_count == 4)
                {
                    vertex_y = vertices[0]->vy;
                    vertices[3] = poly->vertices[3];
                }
                else
                    goto next_polygon;
                for (uint32 plane = 0; plane < 6; ++plane)
                {
                    uint32 axis = plane < 2 ? 1 : plane < 4 ? 0 : 2;
                    sint32 limit = ((plane & 1) ? max.u[axis] : min.u[axis]);
                    uint32 vertex_idx = 0;
                    for (; vertex_idx < vertex_count; ++vertex_idx)
                    {
                        sint32 coord = plane == 0 && vertex_idx == 0 ? vertex_y : (axis == 0 ? vertices[vertex_idx]->vx : axis == 1 ? vertices[vertex_idx]->vy : vertices[vertex_idx]->vz);
                        if ((plane & 1) ? limit >= coord : coord >= limit)
                            break;
                    }
                    if (vertex_idx == vertex_count)
                        goto next_polygon;
                }
                if (pass == 1)
                {
                    uint32 look_dot = poly->normal->vx * look_dir->u[0] + poly->normal->vy * look_dir->u[1] + poly->normal->vz * look_dir->u[2];
                    uint32 look_cos = (sint32)look_dot < 0 ? 0 - (uint32)((sint32)(0 - look_dot) >> 12) : (uint32)((sint32)look_dot >> 12);
                    uint32 radius_scale = 4096 - (uint32)((sint32)look_cos < -4096 ? -4096 : (sint32)look_cos);
                    radius = 120;
                    if ((sint32)radius_scale < 6145)
                    {
                        uint32 radius_product = radius_scale * 80;
                        radius = ((sint32)radius_product < 0 ? 0 - (uint32)((sint32)(0 - radius_product) >> 12) : (uint32)((sint32)radius_product >> 12));
                    }
                    uint32 move_dot = poly->normal->vx * (uint32)move_dir.v[0] + poly->normal->vy * (uint32)move_dir.v[1] + poly->normal->vz * (uint32)move_dir.v[2];
                    uint32 move_cos = (sint32)move_dot < 0 ? 0 - (uint32)((sint32)(0 - move_dot) >> 12) : (uint32)((sint32)move_dot >> 12);
                    move_cos = 0 - move_cos;
                    uint32 tolerance_product = ((uint32)((sint32)move_cos < -4096 ? -4096 : (sint32)move_cos) + 409) * 3723;
                    tolerance = ((sint32)tolerance_product < 0 ? 0 - (uint32)((sint32)(0 - tolerance_product) >> 12) : (uint32)((sint32)tolerance_product >> 12)) << 5;
                }
                VEC3 correction;
                uint8 contact = contact_query(&center, radius, &motion, poly, motion_limit, tolerance, 0x10000, 0, &correction);
                if (contact == 1)
                {
                    uint32 edge_idx = 0;
                    sint32 edge_count = poly->vertex_count;
                    if (edge_count > 0)
                    {
                        do
                        {
                            uint32 next_idx = edge_idx == poly->vertex_count - 1 ? 0 : edge_idx + 1;
                            VEC3 edge_delta;
                            for (uint32 axis = 0; axis < 3; ++axis)
                            {
                                SVECTOR *edge_end = poly->vertices[next_idx];
                                SVECTOR *edge_start = poly->vertices[edge_idx];
                                sint32 end_coord = (axis == 0 ? edge_end->vx : axis == 1 ? edge_end->vy : edge_end->vz);
                                sint32 start_coord = (axis == 0 ? edge_start->vx : axis == 1 ? edge_start->vy : edge_start->vz);
                                edge_delta.u[axis] = end_coord - start_coord;
                            }
                            uint32 edge_size;
                            geometry_vector_metric(&edge_delta, &edge_size);
                            ++edge_idx;
                            if (edge_size - 1 < 23)
                            {
                                contact = 0;
                                break;
                            }
                            edge_count = poly->vertex_count;
                        } while ((sint32)edge_idx < edge_count);
                    }
                }
                if (contact)
                {
                    collided = 1;
                    for (uint32 axis = 0; axis < 3; ++axis)
                    {
                        if (!pass)
                        {
                            motion.u[axis] += correction.u[axis];
                            push.u[axis] += correction.u[axis];
                        }
                        else
                        {
                            if ((sint32)max_push.u[axis] < (sint32)correction.u[axis])
                                max_push.u[axis] = correction.u[axis];
                            if ((sint32)correction.u[axis] < (sint32)min_push.u[axis])
                                min_push.u[axis] = correction.u[axis];
                        }
                    }
                }
            next_polygon:
                face = face->next;
            } while (face);
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            if (pass == 1)
                push.u[axis] = max_push.u[axis] + min_push.u[axis];
            push.u[axis] = (sint32)push.u[axis] < 0 ? 0 - (uint32)((sint32)(0 - push.u[axis]) >> 12) : (uint32)((sint32)push.u[axis] >> 12);
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            uint32 pos_coord = pos_ret->u[axis] + push.u[axis];
            pos_ret->u[axis] = pos_coord;
        }
    }
    return collided;
}

#include "target.h"

#include "level.h"

#include "voice.h"
#include "player.h"
#include "character.h"

static uint32 camera_event_gate(uint8 *enabled, uint32 mode, const VEC4 *coords, CAMERA_EVENT *event);

typedef struct
{
    const VIEW *view;
    float pos[CAMERA_CHANNEL_COUNT][3];
    float vel[CAMERA_CHANNEL_COUNT][3];
    float target[CAMERA_CHANNEL_COUNT][3];
    uint32 precise;
    uint8 ready, cut;
} CAMERA_RENDER;

static CAMERA_RENDER camera_render;

static float camera_render_wrap(float angle)
{
    return angle - floorf((angle + 2048.0f) / 4096.0f) * 4096.0f;
}

static void camera_render_begin(CAMERA *camera, uint8 cut)
{
    uint8 seed = !camera_render.ready || camera_render.view != camera->view || cut;
    camera_render.view = camera->view;
    camera_render.precise = 0;
    camera_render.cut = seed;
    for (uint32 channel = 0; channel < CAMERA_CHANNEL_COUNT; ++channel)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            camera_render.target[channel][axis] = (float)camera->channels[channel].value.v[axis];
            if (seed)
            {
                camera_render.pos[channel][axis] = (float)camera->channels[channel].input.pos.v[axis];
                camera_render.vel[channel][axis] = camera->channels[channel].input.vel.v[axis] / 4096.0f;
            }
        }
    }
}

static float camera_render_value(uint32 channel, uint32 axis)
{
    return camera_render.cut ? (float)game_camera.channels[channel].input.pos.v[axis] : camera_render.pos[channel][axis];
}

static void camera_render_rotation(MATRIXF *matrix)
{
    const float radians = 3.14159265358979323846f / 2048.0f;
    VECTORF angles = {-camera_render_value(6, 0) * radians, camera_render_value(6, 1) * radians, -camera_render_value(6, 2) * radians};
    IdentityMatrixf(matrix);
    RotMatrixYXZf(&angles, matrix);
    matrix->m[0][1] = -matrix->m[0][1];
    matrix->m[1][0] = -matrix->m[1][0];
    matrix->m[1][2] = -matrix->m[1][2];
    matrix->m[2][1] = -matrix->m[2][1];
}

static VECTORF camera_render_point(const CAMERA_FRAME_RECORD *frame, const VEC4 *fallback)
{
    const MATRIX *matrix = frame->reference.frame ? &frame->reference.frame->world : frame->reference.matrix;
    if (!matrix)
    {
        return (VECTORF){(float)fallback->v[0], (float)fallback->v[1], (float)fallback->v[2]};
    }
    float x = matrix->m[0][2] / 4096.0f, z = matrix->m[2][2] / 4096.0f;
    if (matrix->m[1][2])
    {
        float length = sqrtf(x * x + z * z);
        if (length > 0.000001f)
        {
            x /= length;
            z /= length;
        }
    }
    return (VECTORF){matrix->t[0] + z * frame->offset.v[0] + x * frame->offset.v[2], -(float)matrix->t[1] + frame->offset.v[1], matrix->t[2] - x * frame->offset.v[0] + z * frame->offset.v[2]};
}

static void camera_render_position(const VEC4 *origin)
{
    MATRIXF rotation;
    camera_render_rotation(&rotation);
    float yaw = camera_render_value(6, 1) * (3.14159265358979323846f / 2048.0f);
    float x = sinf(yaw), z = cosf(yaw);
    if (!camera_render.cut)
    {
        float dx = camera_render.pos[2][0] - camera_render.pos[0][0];
        float dz = camera_render.pos[2][2] - camera_render.pos[0][2];
        float length = sqrtf(dx * dx + dz * dz);
        if (length > 0.000001f)
        {
            x = dx / length;
            z = dz / length;
        }
    }
    float side = camera_render_value(1, 0), forward = camera_render_value(1, 2);
    float motion[3] = {z * side + x * forward, camera_render_value(1, 1), -x * side + z * forward};
    VECTORF lead = camera_render_point(&game_camera.lead, origin);
    const float position[3] = {lead.vx, lead.vy, lead.vz};
    float distance = camera_render_value(5, 0);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        camera_render.target[0][axis] = position[axis] + motion[axis] - rotation.m[axis][2] * distance;
    }
    if (camera_control.mode == 1)
    {
        float delta[3], length = 0;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            delta[axis] = (float)game_camera.channels[0].value.v[axis] - camera_render.target[0][axis];
            length += delta[axis] * delta[axis];
        }
        length = sqrtf(length);
        float scale = length > 16.0f ? 16.0f / length : 1.0f;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            camera_render.target[0][axis] += delta[axis] * scale;
        }
    }
    camera_render.precise |= 1u;
}

static void camera_render_offset(void)
{
    MATRIXF rotation;
    camera_render_rotation(&rotation);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        camera_render.target[2][axis] = camera_render.target[0][axis] + rotation.m[axis][2] * 704.0f;
    }
    camera_render.precise |= 1u << 2;
}

static void camera_render_collision(const VEC4 *pos)
{
    // retain the original collision correction without rounding the orbit first
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        camera_render.target[3][axis] = camera_render.target[0][axis] + (float)pos->v[axis] - (float)game_camera.channels[0].value.v[axis];
    }
    camera_render.precise |= 1u << 3;
}

static float camera_render_speed(float distance, float velocity, float speed, float acceleration, float gain)
{
    float target = distance * gain;
    float change = target - velocity;
    if (acceleration >= 0.0f)
    {
        change = fminf(acceleration, fmaxf(-acceleration, change));
    }
    velocity += change;
    velocity = target >= 0.0f ? fminf(target, fmaxf(0.0f, velocity)) : fmaxf(target, fminf(0.0f, velocity));
    if (speed >= 0.0f)
    {
        velocity = fminf(speed, fmaxf(-speed, velocity));
    }
    return velocity;
}

static void camera_render_step(CAMERA *camera)
{
    for (uint32 idx = 0; idx < CAMERA_CHANNEL_COUNT; ++idx)
    {
        const CAMERA_CHANNEL *channel = &camera->channels[idx];
        if (channel->enabled != 1)
        {
            continue;
        }
        uint32 count = channel->format ? 3 : 1;
        float target[3];
        for (uint32 axis = 0; axis < count; ++axis)
        {
            target[axis] = camera_render.precise & (1u << idx) ? camera_render.target[idx][axis] : (float)channel->value.v[axis];
            if (channel->format == 2)
            {
                target[axis] = camera_render.pos[idx][axis] + camera_render_wrap(target[axis] - camera_render.pos[idx][axis]);
            }
            target[axis] = fminf((float)channel->bounds[0].max.v[axis], fmaxf((float)channel->bounds[0].min.v[axis], target[axis]));
        }
        if (camera_render.cut)
        {
            for (uint32 axis = 0; axis < count; ++axis)
            {
                camera_render.pos[idx][axis] = target[axis];
                camera_render.vel[idx][axis] = 0.0f;
            }
            continue;
        }
        uint8 vector = channel->format && channel->integration < 2;
        if (vector)
        {
            float direction[3], length = 0.0f, velocity = 0.0f;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                direction[axis] = channel->integration == 1 && axis == 1 ? 0.0f : target[axis] - camera_render.pos[idx][axis];
                length += direction[axis] * direction[axis];
            }
            length = sqrtf(length);
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                direction[axis] = length > 0.000001f ? direction[axis] / length : 0.0f;
                velocity += camera_render.vel[idx][axis] * direction[axis];
            }
            velocity = camera_render_speed(length, velocity, channel->rate[0].pos.v[0] / 4096.0f, channel->rate[0].vel.v[0] / 4096.0f, channel->rate[0].acc.v[0] / 4096.0f);
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                if (channel->integration == 1 && axis == 1)
                {
                    continue;
                }
                camera_render.vel[idx][axis] = velocity * direction[axis];
                camera_render.pos[idx][axis] += camera_render.vel[idx][axis];
            }
        }
        for (uint32 axis = 0; axis < count; ++axis)
        {
            if (vector && !(channel->integration == 1 && axis == 1))
            {
                continue;
            }
            float velocity = camera_render_speed(target[axis] - camera_render.pos[idx][axis], camera_render.vel[idx][axis], channel->rate[0].pos.v[axis] / 4096.0f, channel->rate[0].vel.v[axis] / 4096.0f, channel->rate[0].acc.v[axis] / 4096.0f);
            camera_render.vel[idx][axis] = velocity;
            camera_render.pos[idx][axis] += velocity;
        }
    }
    camera_render.ready = 1;
}

static VECTORF camera_path_offset(const GAME_OBJECT *actor, const VEC4 *offset, VECTORF point)
{
    const MATRIX *matrix = &actor->animation->frame->world;
    const float local[3] = {(float)offset->v[0], -(float)offset->v[1], (float)offset->v[2]};
    float position[3] = {point.vx, -point.vy, point.vz};
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 column = 0; column < 3; ++column)
        {
            position[row] += matrix->m[row][column] / 4096.0f * local[column];
        }
    }
    return (VECTORF){position[0], position[1], position[2]};
}

uint8 camera_render_pose(const FRAME *frame, MATRIXF *matrix, VECTORF *velocity)
{
    const CAMERA *camera = &game_camera;
    const FRAME *source = frame;
    if (camera->view && sniper_camera.view && sniper_camera.view->frame == frame && sniper_camera.frame.parent.frame == camera->view->frame)
    {
        source = camera->view->frame;
    }
    if (!camera->view || camera->view->frame != source || camera->desc != &game_camera_desc || !camera->channels[0].format || !camera->channels[2].format)
    {
        return 0;
    }
    float x = (float)camera->channels[2].input.pos.v[0] - (float)camera->channels[0].input.pos.v[0];
    float y = (float)camera->channels[0].input.pos.v[1] - (float)camera->channels[2].input.pos.v[1];
    float z = (float)camera->channels[2].input.pos.v[2] - (float)camera->channels[0].input.pos.v[2];
    VECTORF eye = {(float)source->world.t[0], (float)source->world.t[1], (float)source->world.t[2]};
    if (camera_render.ready && camera_render.view == camera->view && !script_camera_active)
    {
        x = camera_render.pos[2][0] - camera_render.pos[0][0];
        y = camera_render.pos[0][1] - camera_render.pos[2][1];
        z = camera_render.pos[2][2] - camera_render.pos[0][2];
        eye.vx = camera_render.pos[3][0] + source->world.t[0] - (float)camera->channels[3].input.pos.v[0];
        eye.vy = -camera_render.pos[3][1] + source->world.t[1] + (float)camera->channels[3].input.pos.v[1];
        eye.vz = camera_render.pos[3][2] + source->world.t[2] - (float)camera->channels[3].input.pos.v[2];
    }
    uint8 path = 0;
    *velocity = (VECTORF){0};
    if (script_camera_active && camera_control.mode == 11)
    {
        const GAME_OBJECT *leader = camera_control.subject[0], *watch = camera_control.subject[1];
        VECTORF point, motion;
        if (path_render(leader, leader, &point, &motion))
        {
            eye = camera_path_offset(leader, &camera->lead.offset, point);
            eye.vx += source->world.t[0] - (float)camera->channels[3].input.pos.v[0];
            eye.vy += source->world.t[1] + (float)camera->channels[3].input.pos.v[1];
            eye.vz += source->world.t[2] - (float)camera->channels[3].input.pos.v[2];
            *velocity = (VECTORF){motion.vx, -motion.vy, motion.vz};
            path = 1;
            if (watch != leader && path_render(leader, watch, &point, &motion))
            {
                VECTORF target = camera_path_offset(watch, &camera->watch.offset, point);
                x = target.vx - eye.vx;
                y = target.vy - eye.vy;
                z = target.vz - eye.vz;
            }
        }
    }
    float horizontal = sqrtf(x * x + z * z);
    if (horizontal < 0.000001f && fabsf(y) < 0.000001f)
    {
        return 0;
    }
    float yaw = atan2f(x, z), pitch = atan2f(y, horizontal);
    float sy = sinf(yaw), cy = cosf(yaw), sp = sinf(pitch), cp = cosf(pitch);
    const float basis[3][3] = {
        {cy,  -sy * sp, sy * cp},
        {0,   cp,       sp     },
        {-sy, -cy * sp, cy * cp},
    };
    for (uint32 column = 0; column < 3; ++column)
    {
        float scale = 0.0f;
        for (uint32 row = 0; row < 3; ++row)
        {
            float value = frame->world.m[row][column] / 4096.0f;
            scale += value * value;
        }
        scale = sqrtf(scale);
        for (uint32 row = 0; row < 3; ++row)
        {
            matrix->m[row][column] = basis[row][column] * scale;
        }
        const float position[3] = {eye.vx, eye.vy, eye.vz};
        matrix->t[column] = position[column];
    }
    return path ? 2 : 1;
}

static sint32 GameCameraSetModeDefault(uint8 enabled, GAME_OBJECT *actor, sint8 cut);
static sint32 camera_activate(sint32 mode, sint32 unused, sint8 cut);
static sint32 GameCameraSetModeFixedDirection(uint8 enabled, GAME_OBJECT *actor, sint8 cut);
static sint32 GameCameraRequestCut(void);

CAMERA_CONTROL camera_control;
uint32 script_camera_active;

static const uint32 view_priority[13] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
static const uint32 input_priority[13] = {0, 4, 1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12};
static const uint32 input_modes[13] = {0, 1, 7, 1, 3, 7, 2, 2, 2, 2, 7, 5, 5};

typedef enum
{
    CAMERA_OFFSET_LEAD,
    CAMERA_OFFSET_WATCH
} CAMERA_OFFSET;

static void camera_copy_offset(uint32 mode, CAMERA_OFFSET channel, VEC4 *offset_ret);

static const uint32 axis_defaults[4] = {1, 1, 1, 0};

static const uint32 axis_zero[4] = {0, 0, 0, 0};

static const VEC4 motion_scale = {
    .u = {3072, 4096, 3072, 0}
};

void camera_subjects_release(void)
{
    camera_control.subject[0] = NULL;
    camera_control.subject[1] = NULL;
    for (uint32 idx = 0; idx < 13; ++idx)
    {
        CAMERA_MODE *mode = camera_mode_get(idx);
        mode->subject[0] = NULL;
        mode->subject[1] = NULL;
    }
}

static void camera_control_clear(void)
{
    camera_control = (CAMERA_CONTROL){0};
}

static uint32 camera_control_view_priority(sint32 mode)
{
    if (mode < 0 || mode >= 13)
        abort();
    return view_priority[mode];
}

static sint32 camera_control_request_view(sint32 mode, uint8 enabled, uint32 *mode_ret)
{
    uint32 bit;
    sint32 priority;
    FUNCTION_MARKER(0x8001C780, "SCUS_942.40");
    bit = 1u << ((uint32)mode & 31);
    if (enabled)
        camera_control.view_mask |= bit;
    else
    {
        if ((camera_control.view_mask & bit) == 0)
            return 0;
        camera_control.view_mask &= ~bit;
    }
    for (priority = 12; priority >= 0; --priority)
    {
        if (camera_control.view_mask & 1u << priority)
        {
            uint32 mode_idx;
            if (mode < priority)
                return 0;
            mode_idx = view_priority[priority];
            *mode_ret = mode_idx;
            return 1;
        }
    }
    return 0;
}

static sint32 camera_control_request_input(sint32 mode, sint8 enabled)
{
    uint32 bit, requests;
    sint32 priority;
    FUNCTION_MARKER(0x8001C838, "SCUS_942.40");
    if (mode < 0 || mode >= 13)
        abort();
    bit = 1u << (input_priority[mode] & 31);
    requests = camera_control.input_mask;
    if (enabled != 0)
        camera_control.input_mask = requests | bit;
    else
    {
        if ((requests & bit) == 0)
            return 0;
        camera_control.input_mask = requests & ~bit;
    }
    requests = camera_control.input_mask;
    for (priority = 12; priority >= 0; --priority)
    {
        if ((requests & 1 << priority) != 0)
        {
            GameSysJoystickSetMode((sint32)input_modes[priority]);
            camera_control.input_mode = input_modes[priority];
            return 1;
        }
    }
    GameSysJoystickSetMode(5);
    camera_control.input_mode = 5;
    return 1;
}

sint32 GameCameraSetModeFixed(uint8 enabled, GAME_OBJECT *actor, const VEC4 *pos, CAMERA_EVENT *event, uint8 cut)
{
    FUNCTION_MARKER(0x8001CC64, "SCUS_942.40");
    uint8 active = enabled;
    CAMERA *camera;
    uint32 mode_idx;
    VEC3 camera_pos;
    if (!camera_event_gate(&active, 4, pos, event))
        return 1;
    if (actor != 0)
        camera_control.subject[0] = actor;
    if (pos)
        camera_frame_set_position((pos ? &pos->xyz : NULL));
    else
    {
        camera = &game_camera;
        camera_pos.u[0] = camera->view->frame->world.t[0];
        camera_pos.u[1] = camera->view->frame->world.t[1];
        camera_pos.u[2] = camera->view->frame->world.t[2];
        camera_pos.u[1] = 0 - camera_pos.u[1];
        camera_frame_set_position(&camera_pos);
    }
    camera_frame_select();
    if (camera_control_request_view(4, active, &mode_idx) == 1)
        camera_activate((sint32)mode_idx, active, cut);
    camera_control_request_input(4, active);
    return 1;
}

uint32 camera_set_fixed_xyz(uint8 enabled, GAME_OBJECT *actor, const VEC3 *pos, CAMERA_EVENT *event, uint8 cut)
{
    if (pos)
    {
        VEC4 coords;
        coords.u[0] = pos->u[0];
        coords.u[1] = pos->u[1];
        coords.u[2] = pos->u[2];
        /* sf-camera-position-event-native-fourth repair */
        coords.u[3] = 0;
        return GameCameraSetModeFixed(enabled, actor, &coords, event, cut);
    }
    return (uint32)GameCameraSetModeFixed(enabled, actor, NULL, event, cut);
}

CAMERA_EVENTS camera_events;
CAMERA_EVENT camera_door_event;
CAMERA_EVENT camera_actor_position_event;
CAMERA_EVENT camera_death_event;

static void camera_events_zero(void)
{
    camera_events = (CAMERA_EVENTS){0};
}

static LIST_NODE *camera_event_find(uint32 mode, const VEC4 *coords, CAMERA_EVENT *event)
{
    FUNCTION_MARKER(0x800208F4, "SCUS_942.40");
    LIST_NODE *node = camera_events.head;
    if (!coords && !event)
        return NULL;
    while (node)
    {
        CAMERA_EVENT *slot = node->value;
        if (slot == event)
            return node;
        if (!event && slot->mode == mode)
        {
            uint32 left = slot->coords.u[0];
            uint32 right = coords->u[0];
            if (left == right)
            {
                left = slot->coords.u[1];
                right = coords->u[1];
                if (left == right)
                {
                    left = slot->coords.u[2];
                    right = coords->u[2];
                    if (left == right)
                        return node;
                }
            }
        }
        node = node->next;
    }
    return NULL;
}

static uint32 camera_event_insert(uint32 mode, const VEC4 *coords, CAMERA_EVENT *event)
{
    FUNCTION_MARKER(0x80020A8C, "SCUS_942.40");
    CAMERA_EVENT *slot = event;
    if (!coords)
        return 0;
    if (!slot)
    {
        for (uint32 idx = 0; idx < CAMERA_EVENT_CAPACITY; ++idx)
        {
            CAMERA_EVENT *candidate = &camera_events.slots[idx];
            if (candidate->mode == 0xFFFFFFFF)
            {
                slot = candidate;
                break;
            }
        }
    }
    if (!slot || camera_event_find(mode, coords, event))
        return 0;
    slot->mode = mode;
    uint32 y = coords->u[1];
    uint32 z = coords->u[2];
    uint32 w = coords->u[3];
    slot->coords.u[0] = coords->u[0];
    slot->coords.u[1] = y;
    slot->coords.u[2] = z;
    slot->coords.u[3] = w;
    LIST_NODE *node = EGSListAdd(&camera_events.head, slot);
    if (!node)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: camera event list allocation failed\n"));
        abort();
    }
    camera_events.head = node;
    return 1;
}

static sint32 camera_event_remove(uint32 mode, const VEC4 *coords, CAMERA_EVENT *event)
{
    FUNCTION_MARKER(0x80020B70, "SCUS_942.40");
    LIST_NODE *node = camera_event_find(mode, coords, event);
    if (!node)
        return 0;
    EGSListRemove(&camera_events.head, node);
    CAMERA_EVENT *slot = node->value;
    slot->mode = 0xFFFFFFFF;
    return 1;
}

static uint32 camera_event_gate(uint8 *enabled, uint32 mode, const VEC4 *coords, CAMERA_EVENT *event)
{
    FUNCTION_MARKER(0x80020990, "SCUS_942.40");
    if (*enabled)
    {
        if ((uint8)camera_event_insert(mode, coords, event))
            goto inserted;
        if (*enabled)
            return 0;
    }
    if (!(uint8)camera_event_remove(mode, coords, event))
        return 0;
inserted:
    if (!*enabled)
    {
        LIST_NODE *node = camera_events.head;
        while (node)
        {
            CAMERA_EVENT *slot = node->value;
            if (slot->mode == mode)
            {
                *enabled = 1;
                break;
            }
            node = node->next;
        }
    }
    return 1;
}

static void camera_events_release(void)
{
    LIST_NODE *node = camera_events.head;
    while (node)
    {
        LIST_NODE *next = node->next;
        EGSListRemove(&camera_events.head, node);
        CAMERA_EVENT *slot = node->value;
        slot->mode = 0xFFFFFFFF;
        node = next;
    }
    camera_events.head = NULL;
}

static sint32 GameCameraSetMode(sint32 mode, uint32 transition, GAME_OBJECT *actor, GAME_OBJECT *other, const VEC4 *lead, const VEC4 *watch, CAMERA_EVENT *event, uint8 enabled, uint8 basis_cut)
{
    FUNCTION_MARKER(0x8001D384, "SCUS_942.40");
    uint8 active = enabled;
    uint32 mode_idx;
    if (transition == 2)
    {
        if (!camera_event_gate(&active, mode, lead, event))
            return 0;
    }
    camera_mode_store(camera_control_view_priority(mode), transition, actor, other, lead, watch, basis_cut);
    if (camera_control_request_view(mode, active, &mode_idx) == 1)
        camera_activate((sint32)mode_idx, active, basis_cut);
    return camera_control_request_input(mode, active);
}

sint32 GameCameraSetModeDeath(uint8 enabled, uint32 transition, GAME_OBJECT *actor, GAME_OBJECT *other, const VEC4 *lead, const VEC4 *watch, CAMERA_EVENT *event, uint8 basis_cut)
{
    FUNCTION_MARKER(0x8001D494, "SCUS_942.40");
    return GameCameraSetMode(12, transition, actor, other, lead, watch, event, enabled, basis_cut);
}

uint32 GameCameraSetModeInteraction(uint8 enabled, GAME_OBJECT *actor, const VEC4 *pos, CAMERA_EVENT *event, uint8 cut)
{
    uint8 active = enabled;
    CAMERA *camera;
    uint32 accepted, mode_idx;
    VEC3 camera_pos;
    FUNCTION_MARKER(0x8001D0AC, "SCUS_942.40");
    accepted = camera_event_gate(&active, 10, pos, event);
    if (!accepted)
        return accepted;
    if (actor)
        camera_control.subject[0] = actor;
    if (pos)
        camera_frame_set_position((pos ? &pos->xyz : NULL));
    else
    {
        camera = &game_camera;
        camera_pos.u[0] = camera->view->frame->world.t[0];
        camera_pos.u[1] = camera->view->frame->world.t[1];
        camera_pos.u[2] = camera->view->frame->world.t[2];
        camera_pos.u[1] = 0 - camera_pos.u[1];
        camera_frame_set_position(&camera_pos);
    }
    camera_frame_select();
    if (camera_control_request_view(10, active, &mode_idx) == 1)
        camera_activate((sint32)mode_idx, active, cut);
    return camera_control_request_input(10, active);
}

CAMERA_SCRIM camera_scrim;
RENDER_PRIMITIVE camera_scroll_primitives[CAMERA_SCROLL_PRIMITIVE_COUNT];

static void camera_scrim_clear(void)
{
    camera_scrim = (CAMERA_SCRIM){0};
}

sint32 camera_scrim_update(void)
{
    FUNCTION_MARKER(0x80022120, "SCUS_942.40");
    if ((uint8)(camera_scrim.state + 1) >= 2)
    {
        CAMERA *camera = &game_camera;
        VEC3 pos;
        pos.u[0] = camera->view->frame->world.t[0];
        uint32 y = camera->view->frame->world.t[1];
        pos.u[2] = camera->view->frame->world.t[2];
        pos.u[1] = 0 - y;
        sint32 forward_y = camera->view->frame->world.m[1][2];
        sint32 forward_z = camera->view->frame->world.m[2][2];
        forward_y = -forward_y;
        uint32 dx = EGSMathFIXMul(camera->view->frame->world.m[0][2], 32);
        uint32 dy = EGSMathFIXMul(forward_y, 32);
        uint32 dz = EGSMathFIXMul(forward_z, 32);
        pos.u[0] += dx;
        pos.u[1] += dy;
        pos.u[2] += dz;
        ANIMATION *anim = camera_scrim.anim;
        VEC3 scrim_pos = {
            .v = {(sint32)pos.u[0], (sint32)pos.u[1], (sint32)pos.u[2]}
        };
        frame_set_position(anim->frame, NULL, &scrim_pos);
    }
    uint32 scroll;
    if (!camera_scrim.scroll)
        return 0;
    CAMERA *camera = &game_camera;
    VIEW *view = NULL;
    uint32 has_camera = camera != NULL;
    if (has_camera)
        view = camera->view;
    scroll = camera_scrim.scroll;
    if (!scroll)
        return 0;
    if (!has_camera)
    {
        /* authorized repair: reject an unproduced model before first use */
        DEBUG_OUTPUT(fprintf(stderr, "SF 80022120: missing required camera model\n"));
        abort();
    }
    if ((sint32)scroll < 0)
    {
        for (uint32 idx = 0; idx < CAMERA_SCROLL_PRIMITIVE_COUNT; ++idx)
        {
            EGSDisplayAddPoly(view, &camera_scroll_primitives[idx]);
        }
        scroll = camera_scrim.scroll;
        if ((sint32)scroll < 0)
            scroll = 0 - scroll;
    }
    else
    {
        for (uint32 idx = 0; idx < CAMERA_SCROLL_PRIMITIVE_COUNT; ++idx)
        {
            EGSDisplayDeletePoly(view, &camera_scroll_primitives[idx]);
        }
        scroll = 0 - camera_scrim.scroll;
    }
    camera_scrim.scroll = scroll;
    return (sint32)scroll;
}

static uint32 iScrimRemoveVRAMScroll(void)
{
    FUNCTION_MARKER(0x80021FC4, "SCUS_942.40");
    CAMERA *camera = &game_camera;
    VIEW *view;
    uint32 idx;
    if (!camera)
    {
        /* authorized repair: reject an unproduced required model pointer */
        DEBUG_OUTPUT(fprintf(stderr, "SF 80021FC4: missing required camera model\n"));
        abort();
    }
    view = camera->view;
    for (idx = 0; idx < CAMERA_SCROLL_PRIMITIVE_COUNT; ++idx)
    {
        EGSDisplayDeletePoly(view, &camera_scroll_primitives[idx]);
    }
    return 0;
}

uint32 GameCameraSetScrimOnFlag(uint8 enabled)
{
    FUNCTION_MARKER(0x80022024, "SCUS_942.40");
    uint32 reply = enabled;
    if ((sint8)camera_scrim.state == -1)
        return reply;
    camera_scrim.state = enabled;
    if (enabled)
    {
        GSAddAnim(camera_scrim.anim);
        reply = level_settings.scrim[0];
        if (reply != 0)
            camera_scrim.scroll = 0xFFFFFFFF;
    }
    else
    {
        GSDeleteAnim(camera_scrim.anim);
        reply = camera_scrim.scroll;
        if ((sint32)reply > 0)
            reply = iScrimRemoveVRAMScroll();
        camera_scrim.scroll = 0;
    }
    return reply;
}

uint32 GameCameraSetScrimScrollRate(uint32 rate)
{
    FUNCTION_MARKER(0x800220D4, "SCUS_942.40");
    if ((sint32)camera_scrim.scroll > 0 || rate == 0)
        iScrimRemoveVRAMScroll();
    rate = 0 - rate;
    camera_scrim.scroll = rate;
    return rate;
}

void JoystickDeactivateMenu(uint32 state)
{
    FUNCTION_MARKER(0x800223BC, "SCUS_942.40");
    camera_scrim.state = (uint8)state;
}

void scrim_scroll(uint32 rate)
{
    FUNCTION_MARKER(0x800223CC, "SCUS_942.40");
    camera_scrim.scroll = rate & 255;
}

sint32 scrim_create(ANIMATION_RESOURCE *res)
{
    FRAME *frame;
    FUNCTION_MARKER(0x8002234C, "SCUS_942.40");
    frame_create(&frame);
    animation_create_simple(res, frame, 0x01300000, &camera_scrim.anim, 0);
    FixupEMDGameObject(res, camera_scrim.anim);
    res->sector_id = 240;
    return GSAddAnim(camera_scrim.anim);
}

CAMERA_SHAKES camera_shakes;
CAMERA_SHAKE cave_camera_shakes[2];
CAMERA_SHAKE subway_camera_shake;
CAMERA_SHAKE subway3_camera_shake;
CAMERA_SHAKE whouse_camera_shake;
const VEC4 camera_train_shake_amplitude = {
    .u = {0, 4, 0, 0}
};
const VEC4 camera_explosion_shake_amplitude = {
    .u = {6, 9, 6, 0}
};

static void camera_shakes_clear(void)
{
    camera_shakes = (CAMERA_SHAKES){0};
}

void camera_shake_module_reset(GAME_MODULE_ID module)
{
    if (module == GAME_MODULE_CAVE)
    {
        cave_camera_shakes[0] = (CAMERA_SHAKE){0};
        cave_camera_shakes[1] = (CAMERA_SHAKE){0};
    }
    else if (module == GAME_MODULE_SUBWAY)
        subway_camera_shake = (CAMERA_SHAKE){0};
    else if (module == GAME_MODULE_SUBWAY3)
        subway3_camera_shake = (CAMERA_SHAKE){0};
    else if (module == GAME_MODULE_WHOUSE)
        whouse_camera_shake = (CAMERA_SHAKE){0};
}

intptr GameCameraShakeStart(CAMERA_SHAKE *slot, sint32 duration, sint32 kind, const VEC4 *amplitude, FRAME *source, const VEC3 *pos, intptr prior_reply)
{
    FUNCTION_MARKER(0x80020724, "SCUS_942.40");
    CAMERA_SHAKE *shake = slot;
    uint32 y, z;
    if (!duration || !kind || !amplitude || duration < 0 && !slot)
        return prior_reply;
    if (!shake)
    {
        for (uint32 idx = 0; idx < CAMERA_SHAKE_CAPACITY; ++idx)
        {
            CAMERA_SHAKE *candidate = &camera_shakes.slots[idx];
            if (!candidate->active)
            {
                shake = candidate;
                break;
            }
            if (!shake)
                shake = candidate;
            else if ((sint32)candidate->duration < (sint32)shake->duration)
                shake = candidate;
        }
    }
    shake->active = 1;
    shake->duration = duration;
    y = amplitude->u[1];
    z = amplitude->u[2];
    shake->amplitude.u[3] = amplitude->u[3];
    shake->amplitude.u[0] = amplitude->u[0];
    shake->amplitude.u[1] = y;
    shake->amplitude.u[2] = z;
    if (source)
        shake->source = source;
    else if (pos)
    {
        FRAME *origin = &shake->origin;
        FRAME_NODE *pose = shake->origin.node;
        shake->source = origin;
        if (pose)
            frame_set_position(origin, NULL, pos);
        else
        {
            shake->origin.world.t[0] = pos->u[0];
            origin = shake->source;
            origin->world.t[1] = 0 - pos->u[1];
            origin = shake->source;
            origin->world.t[2] = pos->u[2];
        }
    }
    else
        shake->source = NULL;
    intptr reply = (uint8)EGSListFind(&camera_shakes.head, NULL, shake);
    if (!(uint8)reply)
    {
        LIST_NODE *node = EGSListAdd(&camera_shakes.head, shake);
        if (!node)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: camera shake list allocation failed\n"));
            abort();
        }
        camera_shakes.head = node;
        reply = (intptr)node;
    }
    return reply;
}

uint32 CameraSetLeadFrameOffset(CAMERA_SHAKE *slot, const VEC4 *amplitude)
{
    uint32 x, y, z;
    FUNCTION_MARKER(0x800208A4, "SCUS_942.40");
    x = amplitude->u[0];
    y = amplitude->u[1];
    z = amplitude->u[2];
    slot->amplitude.u[3] = amplitude->u[3];
    slot->amplitude.u[0] = x;
    slot->amplitude.u[1] = y;
    slot->amplitude.u[2] = z;
    return x;
}

void GameCameraShakeStop(CAMERA_SHAKE *slot)
{
    FUNCTION_MARKER(0x800208CC, "SCUS_942.40");
    slot->duration = 0;
}

static sint32 negative_half(sint32 value)
{
    return (sint32)(0u - (((sint32)(0u - value)) >> 1));
}

sint32 camera_shakes_update(void)
{
    FUNCTION_MARKER(0x8001F1B8, "SCUS_942.40");
    CAMERA *camera = &game_camera;
    VEC3 offset, camera_pos;
    uint32 had_shakes, axis, basis_idx;
    FRAME *frame;
    LIST_NODE *node;
    sint32 y_polarity;
    offset.u[0] = 0;
    offset.u[1] = 0;
    offset.u[2] = 0;
    camera_pos.u[0] = camera->view->frame->world.t[0];
    camera_pos.u[1] = camera->view->frame->world.t[1];
    node = camera_shakes.head;
    camera_pos.u[2] = camera->view->frame->world.t[2];
    camera_pos.u[1] = 0 - camera_pos.u[1];
    had_shakes = node != 0;
    while (node)
    {
        CAMERA_SHAKE *shake = node->value;
        uint32 duration = shake->duration;
        LIST_NODE *next = node->next;
        uint16 rotation[9];
        VEC3 right, flat_forward, right_push, forward_push;
        VEC3 amplitude, raw_amplitude;
        uint32 attenuation;
        FRAME *source;
        uint32 y_push, random;
        if (!duration)
        {
            shake->amplitude.u[0] = EGSMathFIXMul((sint32)shake->amplitude.u[0], 3481);
            shake->amplitude.u[1] = EGSMathFIXMul((sint32)shake->amplitude.u[1], 3481);
            shake->amplitude.u[2] = EGSMathFIXMul((sint32)shake->amplitude.u[2], 3481);
        }
        camera = &game_camera;
        for (basis_idx = 0; basis_idx < 9; ++basis_idx)
        {
            rotation[basis_idx] = camera->view->frame->world.m[basis_idx / 3][basis_idx % 3];
        }
        right.v[0] = (sint16)rotation[0];
        right.v[1] = (sint16)(uint16)-rotation[3];
        right.v[2] = (sint16)rotation[6];
        flat_forward.v[0] = -right.v[2];
        flat_forward.v[1] = 0;
        flat_forward.v[2] = right.v[0];
        random = randPSX();
        amplitude.u[0] = (sint32)((uint32)(sint8)camera_control.shake_polarity[0] * shake->amplitude.u[0] * (random % 4096)) / 4096;
        amplitude.u[1] = (uint32)(sint8)camera_control.shake_polarity[1] * shake->amplitude.u[1];
        random = randPSX();
        amplitude.u[2] = (sint32)((uint32)(sint8)camera_control.shake_polarity[2] * shake->amplitude.u[2] * (random % 4096)) / 4096;
        for (axis = 0; axis < 3; ++axis)
        {
            raw_amplitude.u[axis] = amplitude.u[axis];
        }
        source = shake->source;
        if (source)
        {
            uint32 dx = source->world.t[0] - camera_pos.u[0];
            uint32 dy = 0 - ((uint32)shake->source->world.t[1]) - camera_pos.u[1];
            uint32 dz = shake->source->world.t[2] - camera_pos.u[2];
            uint32 major, minor0, minor1, swap, distance;
            major = (sint32)dx < 0 ? 0 - dx : dx;
            minor0 = (sint32)dy < 0 ? 0 - dy : dy;
            minor1 = (sint32)dz < 0 ? 0 - dz : dz;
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
            distance = major + ((sint32)(minor0 + minor1) >> 2);
            attenuation = (sint32)(distance + 256) < 4097 ? 3840 - distance : 0;
            for (axis = 0; axis < 3; ++axis)
            {
                amplitude.u[axis] = EGSMathFIXMul((sint32)amplitude.u[axis], (sint32)attenuation);
            }
        }
        for (axis = 0; axis < 3; ++axis)
        {
            right_push.v[axis] = EGSMathFIXMul(right.v[axis], (sint32)amplitude.u[0]);
        }
        for (axis = 0; axis < 3; ++axis)
        {
            right_push.v[axis] = right_push.v[axis] < 0 ? negative_half(right_push.v[axis]) : right_push.v[axis] >> 1;
        }
        if (!right_push.v[0] && (sint32)raw_amplitude.u[0] > 0)
        {
            sint32 sign_product = right.v[0] * raw_amplitude.u[0];
            right_push.v[0] = sign_product > 0 ? 1 : sign_product >> 31;
        }
        if (!right_push.v[2] && (sint32)raw_amplitude.u[0] < 0)
        {
            sint32 sign_product = right.v[2] * raw_amplitude.u[0];
            right_push.v[2] = sign_product > 0 ? 1 : sign_product >> 31;
        }
        for (axis = 0; axis < 3; ++axis)
        {
            forward_push.v[axis] = EGSMathFIXMul(flat_forward.v[axis], (sint32)amplitude.u[2]);
        }
        for (axis = 0; axis < 3; ++axis)
        {
            forward_push.v[axis] = forward_push.v[axis] < 0 ? negative_half(forward_push.v[axis]) : forward_push.v[axis] >> 1;
        }
        if (!forward_push.v[0] && (sint32)raw_amplitude.u[2] < 0)
        {
            sint32 sign_product = right.v[0] * raw_amplitude.u[2];
            forward_push.v[0] = sign_product > 0 ? 1 : sign_product >> 31;
        }
        if (!forward_push.v[2] && (sint32)raw_amplitude.u[2] > 0)
        {
            sint32 sign_product = right.v[2] * raw_amplitude.u[2];
            forward_push.v[2] = sign_product > 0 ? 1 : sign_product >> 31;
        }
        y_push = (sint32)amplitude.u[1] < 0 ? negative_half((sint32)amplitude.u[1]) : (sint32)amplitude.u[1] >> 1;
        if (!y_push)
            y_push = (sint32)raw_amplitude.u[1] > 0;
        offset.u[0] += right_push.v[0] + (uint32)forward_push.v[0];
        offset.u[1] += y_push;
        offset.u[2] += right_push.v[2] + (uint32)forward_push.v[2];
        duration = shake->duration;
        if ((sint32)duration > 0)
            shake->duration = duration - 1;
        if (!shake->duration && !shake->amplitude.u[0] && !shake->amplitude.u[1] && !shake->amplitude.u[2])
        {
            shake->active = 0;
            EGSListRemove(&camera_shakes.head, node);
        }
        node = next;
    }
    camera_pos.u[0] += offset.u[0];
    camera_pos.u[1] += offset.u[1];
    camera = &game_camera;
    camera_pos.u[2] += offset.u[2];
    frame = camera->view->frame;
    if (!frame->node)
    {
        frame->world.t[0] = camera_pos.u[0];
        camera->view->frame->world.t[1] = 0 - camera_pos.u[1];
        camera->view->frame->world.t[2] = camera_pos.u[2];
    }
    else
    {
        VEC3 frame_pos = {
            .v = {(sint32)camera_pos.u[0], (sint32)camera_pos.u[1], (sint32)camera_pos.u[2]}
        };
        frame_set_position(frame, NULL, &frame_pos);
    }
    if (had_shakes)
    {
        sint32 len, rumble;
        for (axis = 0; axis < 3; ++axis)
        {
            offset.u[axis] *= 2816;
        }
        EGSMath_VectorModulus(&offset, &len);
        rumble = EGSMath_SquareRoot0(len);
        if (rumble < 57)
            rumble = 56;
        else if (rumble >= 256)
            rumble = 255;
        EGSDeviceControllerVibrate(1, (uint8)rumble, 2);
    }
    camera_control.shake_polarity[0] = -camera_control.shake_polarity[0];
    y_polarity = -camera_control.shake_polarity[1];
    camera_control.shake_polarity[1] = y_polarity;
    camera_control.shake_polarity[2] = -camera_control.shake_polarity[2];
    return y_polarity;
}

static sint32 GameCameraActivate(uint8 enabled, GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80020100, "SCUS_942.40");
    if (enabled)
    {
        if (actor)
            camera_control.subject[0] = actor;
        else if (!camera_control.subject[0])
            return 0;
        if (camera_control.mode == -1)
            GameCameraSetModeDefault(1, actor, 1);
    }
    return CameraActivate(&game_camera, enabled);
}

static sint32 GameCameraDisplay(uint8 enabled)
{
    FUNCTION_MARKER(0x80020180, "SCUS_942.40");
    return CameraDisplay(&game_camera, enabled);
}

sint32 SysPauseSound(uint8 enabled, GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x800201A8, "SCUS_942.40");
    GameCameraActivate(enabled, actor);
    return GameCameraDisplay(enabled);
}

sint32 GameCameraSetModeGetBehind(uint8 enabled, GAME_OBJECT *actor, uint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001CBD0, "SCUS_942.40");
    if (camera_control_request_view(3, enabled, &mode_idx) == 1)
    {
        if (actor != 0)
            camera_control.subject[0] = actor;
        camera_activate((sint32)mode_idx, enabled, (sint8)cut);
    }
    camera_control_request_input(3, (sint8)enabled);
    return 1;
}

uint32 GameCameraSetModeScripted(uint8 enabled, GAME_OBJECT *actor, GAME_OBJECT *other, uint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001D1F0, "SCUS_942.40");
    if (camera_control_request_view(11, enabled, &mode_idx) == 1)
    {
        if (actor)
            camera_control.subject[0] = actor;
        if (other)
            camera_control.subject[1] = other;
        camera_activate((sint32)mode_idx, enabled, cut);
    }
    return camera_control_request_input(11, enabled);
}

sint32 GameCameraRequestGetBehind(void)
{
    FUNCTION_MARKER(0x80020210, "SCUS_942.40");
    camera_control.action = 5;
    return 5;
}

uint32 GameCameraSetCollision(uint8 enabled)
{
    FUNCTION_MARKER(0x80020224, "SCUS_942.40");
    camera_control.collision = enabled;
    return 1;
}

void camera_endpoints(GAME_OBJECT *path_actor)
{
    FUNCTION_MARKER(0x80020BC0, "SCUS_942.40");
    uint32 controlled_id = player_input.actor_idx;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *controlled = level_object_from(objects, controlled_id)->actor;
    if (!controlled)
        return;
    FRAME *frame = controlled->animation->frame;
    CAMERA_PROFILE *profile = camera_profile_get(0);
    VEC3 origin;
    origin.u[0] = frame->world.t[0];
    uint32 y = frame->world.t[1];
    origin.u[2] = frame->world.t[2];
    origin.u[1] = 0 - y;
    VEC3 lead_offset;
    frame_transform_vector(&profile->lead.xyz, &frame->world, NULL, &lead_offset);
    ACTOR_MOVEMENT *motion = controlled->movement;
    (void)motion->rotation.cur[0].u[0];
    uint32 actor_yaw = motion->rotation.cur[0].u[1];
    (void)motion->rotation.cur[0].u[2];
    (void)motion->rotation.cur[0].u[3];
    uint32 pitch = profile->angles.u[0];
    uint32 heading = profile->angles.u[1];
    uint32 roll = profile->angles.u[2];
    (void)profile->angles.u[3];
    heading += actor_yaw;
    SVECTOR angles;
    angles.vx = (sint16)(0 - pitch);
    angles.vy = (sint16)heading;
    angles.vz = (sint16)(0 - roll);
    MATRIX matrix = {0};
    RotMatrixYXZ(&angles, &matrix);
    matrix.m[0][1] = (sint16)(0 - (uint32)(uint16)matrix.m[0][1]);
    matrix.m[1][0] = (sint16)(0 - (uint32)(uint16)matrix.m[1][0]);
    matrix.m[1][2] = (sint16)(0 - (uint32)(uint16)matrix.m[1][2]);
    matrix.m[2][1] = (sint16)(0 - (uint32)(uint16)matrix.m[2][1]);
    VECTOR pivot_offset;
    VECTOR local_offset = {(sint32)profile->offset.u[0], (sint32)profile->offset.u[1], (sint32)profile->offset.u[2], (sint32)profile->offset.u[3]};
    ApplyMatrixLV(&matrix, &local_offset, &pivot_offset);
    VECTOR boom;
    boom.vx = 0;
    boom.vy = 0;
    boom.vz = 0 - profile->distance;
    ApplyMatrixLV(&matrix, &boom, &boom);
    VEC4 start;
    VEC3 pivot;
    VEC4 eye;
    VEC3 delta;
    start.u[0] = origin.u[0] + lead_offset.u[0];
    start.u[2] = origin.u[2] + lead_offset.u[2];
    start.u[1] = origin.u[1] + lead_offset.u[1];
    pivot.u[0] = start.u[0] + pivot_offset.vx;
    pivot.u[1] = start.u[1] + pivot_offset.vy;
    eye.u[0] = pivot.u[0] + boom.vx;
    eye.u[1] = pivot.u[1] + boom.vy;
    pivot.u[2] = start.u[2] + pivot_offset.vz;
    eye.u[2] = pivot.u[2] + boom.vz;
    VEC3 look_dir;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        delta.u[axis] = eye.u[axis] - start.u[axis];
        look_dir.v[axis] = pivot.u[axis] - eye.u[axis];
    }
    GTEMath_VectorNormal(&look_dir, &look_dir);
    VEC3 look_axis = {
        .u = {(uint32)look_dir.v[0], (uint32)look_dir.v[1], (uint32)look_dir.v[2]}
    };
    /* authorized repair: both private fourth words have no original producer */
    start.u[3] = 0;
    eye.u[3] = 0;
    camera_collide(&start, &delta, &look_axis, &eye);
    uint32 path_aux;
    uint8 *track = NULL;
    LevelGetPathInfo(path_actor->identity, &path_aux, &track);
    if (track)
    {
        uint32 last_idx = path_track_count(track) - 1u;
        if ((sint32)last_idx >= 0)
        {
            path_track_vertex(track, last_idx)->vx = (sint16)(uint16)eye.u[0];
            path_track_vertex(track, last_idx)->vy = (sint16)(uint16)eye.u[1];
            path_track_vertex(track, last_idx)->vz = (sint16)(uint16)eye.u[2];
        }
    }
    sint32 id = path_actor->identity;
    objects = level_object_table();
    uint32 linked_id = level_object_from(objects, id)->reference_id;
    if (linked_id == 0xFFFFFFFF)
        return;
    GAME_OBJECT *linked_actor = level_object_from(objects, linked_id)->actor;
    if (!linked_actor)
        return;
    uint32 path_status, linked_last;
    if (!linked_actor->movement)
        return;
    /* the original reuses the first path pointer when this lookup fails */
    path_status = LevelGetPathInfo(linked_actor->identity, &path_aux, &track);
    if (track)
    {
        linked_last = path_track_count(track) - 1u;
        if ((sint32)linked_last >= 0)
        {
            path_track_vertex(track, linked_last)->vx = (sint16)(uint16)pivot.u[0];
            path_track_vertex(track, linked_last)->vy = (sint16)(uint16)pivot.u[1];
            path_track_vertex(track, linked_last)->vz = (sint16)(uint16)pivot.u[2];
        }
    }
}

static sint32 GameCameraSetModeDefault(uint8 enabled, GAME_OBJECT *actor, sint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001C9F0, "SCUS_942.40");
    if (camera_control_request_view(0, enabled, &mode_idx) == 1)
    {
        if (actor != 0)
            camera_control.subject[0] = actor;
        camera_activate((sint32)mode_idx, enabled, cut);
    }
    camera_control_request_input(0, enabled);
    return 1;
}

void PlayerCameraModeCAS(sint16 id, sint32 action)
{
    FUNCTION_MARKER(0x80025B90, "SCUS_942.40");
    if (id < 0)
        return;
    if ((uint32)id != player_input.actor_idx)
        return;
    if ((uint32)action - 27 >= 68)
        return;
    switch (action)
    {
        case 27:
        case 28:
        case 31:
        case 94:
            GameCameraSetModeFixedDirection(1, 0, 0);
            return;
        case 32:
        case 33:
        case 63:
        case 69:
            GameCameraSetModeFixedDirection(0, 0, 0);
            return;
        default:
            return;
    }
}

sint32 GameCameraRequestCutToBehind(void)
{
    FUNCTION_MARKER(0x800201F0, "SCUS_942.40");
    camera_control.cut = (uint8)1;
    camera_control.action = 5;
    return 5;
}

sint32 GameCameraGetAction(void)
{
    FUNCTION_MARKER(0x8001C950, "SCUS_942.40");
    return camera_control.mode;
}

void GameCameraSetTransitionTime(sint32 action)
{
    FUNCTION_MARKER(0x8001C9C8, "SCUS_942.40");
    camera_control.action = action;
}

sint32 GameCameraCheckMode(sint32 mode)
{
    FUNCTION_MARKER(0x8001C9D8, "SCUS_942.40");
    return camera_control.input_mode == (uint32)mode;
}

GAME_OBJECT *GameCameraGetPrimaryGobj(void)
{
    FUNCTION_MARKER(0x80020714, "SCUS_942.40");
    return camera_control.subject[0];
}

sint32 camera_action(void)
{
    FUNCTION_MARKER(0x8001C9A0, "SCUS_942.40");
    return camera_control.action;
}

sint32 GameCameraSetModeTarget(uint8 enabled, GAME_OBJECT *actor, GAME_OBJECT *other, uint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001CDAC, "SCUS_942.40");
    if (camera_control_request_view(5, enabled, &mode_idx) == 1)
    {
        if (actor)
            camera_control.subject[0] = actor;
        if (other)
            camera_control.subject[1] = other;
        camera_activate((sint32)mode_idx, enabled, cut);
    }
    camera_control_request_input(5, enabled);
    return 1;
}

sint32 GameCameraSetModeHead(uint8 enabled, GAME_OBJECT *actor, uint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001CEF0, "SCUS_942.40");
    if (camera_control_request_view(7, enabled, &mode_idx) == 1)
    {
        if (actor)
            camera_control.subject[0] = actor;
        camera_activate((sint32)mode_idx, enabled, (sint8)cut);
    }
    camera_control_request_input(7, (sint8)enabled);
    return 1;
}

sint32 GameCameraSetModeStrafe(uint8 enabled, GAME_OBJECT *actor, uint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001CF84, "SCUS_942.40");
    if (camera_control_request_view(8, enabled, &mode_idx) == 1)
    {
        if (actor)
            camera_control.subject[0] = actor;
        camera_activate((sint32)mode_idx, enabled, (sint8)cut);
    }
    camera_control_request_input(8, (sint8)enabled);
    return 1;
}

sint32 camera_transition(void)
{
    FUNCTION_MARKER(0x8001C978, "SCUS_942.40");
    return (sint32)camera_control.death_mode;
}

static void camera_copy_offset(uint32 mode, CAMERA_OFFSET channel, VEC4 *offset_ret)
{
    CAMERA_PROFILE *profile = camera_profile_for_mode(mode);
    if (channel != CAMERA_OFFSET_LEAD && channel != CAMERA_OFFSET_WATCH)
        abort();
    const VEC4 *source = channel == CAMERA_OFFSET_LEAD ? &profile->lead : &profile->watch;
    uint32 y = source->u[1];
    uint32 z = source->u[2];
    uint32 w = source->u[3];
    offset_ret->u[0] = source->u[0];
    offset_ret->u[1] = y;
    offset_ret->u[2] = z;
    offset_ret->u[3] = w;
}

sint32 GameCameraUpdateLeadAndWatchOffsets(void)
{
    CAMERA *camera;
    CAMERA_FRAME_REFERENCE lead_ref, watch_ref;
    GAME_OBJECT *actor;
    FRAME *frame;
    ACTOR_MOVEMENT *motion;
    VEC4 offset;
    uint32 actor_y, height_delta;
    VEC4 *dst;
    sint32 subject_idx;
    FUNCTION_MARKER(0x8001D5AC, "SCUS_942.40");
    camera = (&game_camera);
    CameraAccessFrameInfo(camera, 0, 1, 0);
    camera = (&game_camera);
    lead_ref = camera->property.reference;
    CameraAccessFrameInfo(camera, 0, 2, 0);
    watch_ref = game_camera.property.reference;
    for (subject_idx = 0; subject_idx < 2; ++subject_idx)
    {
        actor = camera_control.subject[subject_idx];
        if (!actor)
            continue;
        frame = actor->animation->frame;
        if (frame != lead_ref.frame && frame != watch_ref.frame)
            continue;
        if (!actor->movement)
            continue;
        if ((uint32)actor->runtime_flags[2] - 1 >= 2)
            continue;
        camera_copy_offset(camera_control.mode, frame == lead_ref.frame ? CAMERA_OFFSET_LEAD : CAMERA_OFFSET_WATCH, &offset);
        if ((uint8)GameCameraCheckAction(6) || (uint8)GameCameraCheckAction(7) || (uint8)GameCameraCheckAction(8))
            goto publish;
        motion = actor->movement;
        if (motion)
        {
            if (motion->collision && motion->collision->mode == 1)
                goto publish;
            motion = actor->movement;
        }
        if (!motion->contact_updated)
            goto publish;
        if (motion && motion->collision)
        {
            (void)(uint32)frame->world.t[0];
            actor_y = 0 - (uint32)frame->world.t[1];
            (void)(uint32)frame->world.t[2];
            height_delta = actor_y - FriendlyGobjGetReferenceY(actor, 1);
            if (subject_idx == 0 && (uint32)camera_control.mode == 12 && camera_control.death_mode != 9)
                offset.u[1] -= 32;
            else if ((sint32)height_delta < 234)
                offset.u[1] = offset.u[1] + 105 - height_delta;
        }
        else
        {
            motion = actor->movement;
            (void)(uint32)frame->world.t[0];
            actor_y = 0 - (uint32)frame->world.t[1];
            (void)(uint32)frame->world.t[2];
            height_delta = actor_y - motion->floor_height;
            if ((sint32)height_delta < 234)
                offset.u[1] = offset.u[1] + 105 - height_delta;
            if ((uint32)camera_control.mode == 5)
            {
                if (actor->character_animation->mode.kind == 2 || actor->character_animation->flags[0] & 0x100000)
                    offset.u[1] -= 32;
            }
        }
    publish:
        camera = (&game_camera);
        dst = frame == lead_ref.frame ? &camera->lead.offset : &camera->watch.offset;
        dst->u[0] = offset.u[0];
        dst->u[1] = offset.u[1];
        dst->u[2] = offset.u[2];
        dst->u[3] = offset.u[3];
    }
    return 0;
}

static sint32 camera_activate(sint32 mode, sint32 unused, sint8 cut)
{
    VEC4 target_angles, lead_pos;
    VEC4 angles;
    bool w_ready = false;
    bool yaw_ready = false;
    sint32 axis_enabled[4];
    GAME_OBJECT *actor;
    ANIMATION *anim;
    const VEC3 *axis_scale;
    FUNCTION_MARKER(0x8001B584, "SCUS_942.40");
    CAMERA_MODE *cfg = camera_mode_get(mode);
    uint32 profile_idx = cfg->profile;
    sint32 w_enabled = axis_zero[3];
    CAMERA_PROFILE *profile = camera_profile_get(profile_idx);
    sint32 saved_distance = profile->distance;
    camera_control.death_mode = 0;
    sint32 prev_mode = (uint32)camera_control.mode;
    game_camera.property.value = profile->angle_max;
    game_camera.property.axis_enabled[0] = 1;
    game_camera.property.axis_enabled[1] = 1;
    game_camera.property.axis_enabled[2] = 1;
    game_camera.property.axis_enabled[3] = w_enabled;
    game_camera.property.copy_related = (uint8)1;
    CameraAccessMoveInfo((&game_camera), 1, 6, 3);
    game_camera.property.value = profile->angle_min;
    game_camera.property.axis_enabled[0] = 1;
    game_camera.property.axis_enabled[1] = 1;
    game_camera.property.axis_enabled[2] = 1;
    game_camera.property.axis_enabled[3] = w_enabled;
    game_camera.property.copy_related = (uint8)1;
    CameraAccessMoveInfo((&game_camera), 1, 6, 2);
    LIST_NODE *node = camera_events.head;
    if (node)
    {
        CAMERA_EVENT *event = node->value;
        VEC4 lead = event->coords;
        cfg->lead = lead;
        camera_frame_store_position(&cfg->lead.xyz);
    }
    VEC4 turn_accel = {
        .v = {-1, -1, -1, 0}
    };
    sint32 yaw_enabled;
    switch (mode)
    {
        case 2:
        case 5:
        case 11:
            actor = camera_control.subject[0];
            if (actor)
            {
                anim = actor->animation;
                if (anim)
                    cfg->frame[0] = (CAMERA_FRAME_REFERENCE){.frame = anim->frame};
            }
            actor = camera_control.subject[1];
            if (actor)
            {
                anim = actor->animation;
                if (anim)
                    cfg->frame[1] = (CAMERA_FRAME_REFERENCE){.frame = anim->frame};
            }
            turn_accel.v[0] = 46603;
            turn_accel.v[1] = 46603;
            goto configure;
        case 4:
        case 10:
            cfg->frame[0] = camera_frame_selected_reference();
            actor = camera_control.subject[0];
            if (actor)
            {
                anim = actor->animation;
                if (anim)
                    cfg->frame[1] = (CAMERA_FRAME_REFERENCE){.frame = anim->frame};
            }
            if (mode == 4)
            {
                turn_accel.v[0] = 46603;
                turn_accel.v[1] = 46603;
            }
            goto configure;
        case 6:
        case 7:
        case 8:
        case 9:
            actor = camera_control.subject[0];
            if (actor)
            {
                anim = actor->animation;
                if (anim)
                    cfg->frame[0] = (CAMERA_FRAME_REFERENCE){.frame = anim->frame};
            }
            cfg->frame[1] = (CAMERA_FRAME_REFERENCE){0};
            yaw_enabled = 0;
            if (mode == 9)
            {
                target_angles.u[0] = profile->angles.u[0];
            publish:
                if (mode == 9)
                    target_angles.u[1] = 0;
                target_angles.u[2] = 0;
                target_angles.u[3] = 0;
                game_camera.property.value = target_angles;
                game_camera.property.axis_enabled[0] = 1;
                game_camera.property.axis_enabled[1] = yaw_enabled;
                game_camera.property.axis_enabled[2] = 0;
                game_camera.property.axis_enabled[3] = w_enabled;
                game_camera.property.copy_related = (uint8)1;
                CameraAccessMoveInfo((&game_camera), 1, 6, 1);
                goto configure;
            }
            yaw_enabled = 1;
            if (game_camera.channels[6].format)
            {
                angles = game_camera.channels[6].input.pos;
                yaw_ready = true;
            }
            else
            {
                angles.v[0] = game_camera.channels[6].input.pos.u[0];
            }
            if ((sint32)((uint32)(sint32)profile->angles.u[0] - (uint32)angles.v[0]) < 0)
            {
                if ((sint32)((uint32)angles.v[0] - (uint32)(sint32)profile->angles.u[0]) < 114)
                {
                snap:
                    target_angles.u[0] = profile->angles.u[0];
                merge:
                    if (!yaw_ready)
                        angles.v[1] = 0;
                    target_angles.u[1] = angles.v[1];
                    goto publish;
                }
            }
            else if ((sint32)((uint32)(sint32)profile->angles.u[0] - (uint32)angles.v[0]) < 114)
            {
                goto snap;
            }
            target_angles.u[0] = angles.v[0];
            goto merge;
        case 12:
        {
            camera_control.death_mode = cfg->transition;
            camera_control.subject[0] = cfg->subject[0];
            camera_control.subject[1] = cfg->subject[1];
            lead_pos = cfg->lead;
            VEC4 watch = cfg->watch;
            w_ready = true;
            camera_control.cut = cfg->cut;
            if (cfg->transition == 2)
            {
                camera_control.subject[1] = 0;
                cfg->frame[0] = camera_frame_interaction_reference();
                if (camera_control.subject[0])
                {
                    anim = camera_control.subject[0]->animation;
                    if (anim)
                        cfg->frame[1] = (CAMERA_FRAME_REFERENCE){.frame = anim->frame};
                }
                camera_frame_set_position(&lead_pos.xyz);
                profile->distance = 0;
            }
            else if (cfg->transition >= 3)
            {
                if (cfg->transition == 3)
                {
                    camera_control.subject[0] = 0;
                    camera_control.subject[1] = 0;
                    cfg->frame[0] = camera_frame_interaction_reference();
                    cfg->frame[1] = (CAMERA_FRAME_REFERENCE){0};
                    camera_frame_set_position(&lead_pos.xyz);
                    axis_enabled[0] = 1;
                    axis_enabled[1] = 1;
                    axis_enabled[2] = 0;
                    game_camera.property.value = watch;
                    game_camera.property.axis_enabled[0] = axis_enabled[0];
                    game_camera.property.axis_enabled[1] = axis_enabled[1];
                    game_camera.property.axis_enabled[2] = axis_enabled[2];
                    game_camera.property.axis_enabled[3] = 0;
                    game_camera.property.copy_related = (uint8)1;
                    CameraAccessMoveInfo((&game_camera), 2, 6, 1);
                    profile->distance = 0;
                }
                else if (cfg->transition == 9)
                {
                    camera_control.subject[1] = 0;
                    if (camera_control.subject[0])
                    {
                        anim = camera_control.subject[0]->animation;
                        if (anim)
                            cfg->frame[0] = (CAMERA_FRAME_REFERENCE){.frame = anim->frame};
                    }
                    cfg->frame[1] = (CAMERA_FRAME_REFERENCE){0};
                }
            }
            else if (cfg->transition == 1)
            {
                camera_control.subject[1] = 0;
                if (camera_control.subject[0])
                {
                    anim = camera_control.subject[0]->animation;
                    if (anim)
                        cfg->frame[0] = (CAMERA_FRAME_REFERENCE){.frame = anim->frame};
                }
                cfg->frame[1] = (CAMERA_FRAME_REFERENCE){0};
                axis_enabled[0] = 1;
                axis_enabled[1] = 1;
                axis_enabled[2] = 0;
                game_camera.property.value = watch;
                game_camera.property.axis_enabled[0] = axis_enabled[0];
                game_camera.property.axis_enabled[1] = axis_enabled[1];
                game_camera.property.axis_enabled[2] = axis_enabled[2];
                game_camera.property.axis_enabled[3] = 0;
                game_camera.property.copy_related = (uint8)1;
                CameraAccessMoveInfo((&game_camera), 2, 6, 1);
            }
            turn_accel.v[0] = 46603;
            turn_accel.v[1] = 46603;
            goto configure;
        }
        default:
            actor = camera_control.subject[0];
            if (actor)
            {
                anim = actor->animation;
                if (anim)
                    cfg->frame[0] = (CAMERA_FRAME_REFERENCE){.frame = anim->frame};
            }
            cfg->frame[1] = cfg->frame[0];
            if (mode == 1 || mode == 3)
            {
                game_camera.property.value = profile->angles;
                game_camera.property.axis_enabled[0] = 1;
                game_camera.property.axis_enabled[1] = 0;
                game_camera.property.axis_enabled[2] = 0;
                game_camera.property.axis_enabled[3] = w_enabled;
                game_camera.property.copy_related = (uint8)1;
                CameraAccessMoveInfo((&game_camera), 1, 6, 1);
                if (mode == 1)
                {
                    turn_accel.v[0] = 233016;
                    turn_accel.v[1] = 233016;
                }
            }
            else
            {
                turn_accel.v[1] = 139810;
                turn_accel.v[0] = 46603;
            }
        configure:
            game_camera.property.value = turn_accel;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 0;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 6, 5);
            camera_control.mode = ((uint32)mode);
            CameraSetLeadFrame(&game_camera, cfg->frame[0], &profile->lead);
            CameraSetWatchFrame(&game_camera, cfg->frame[1], &profile->watch);
            game_camera.property.value = profile->offset;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 1, 1);
            if (prev_mode == 11)
            {
                game_camera.property.value = profile->offset;
                game_camera.property.axis_enabled[0] = 1;
                game_camera.property.axis_enabled[1] = 1;
                game_camera.property.axis_enabled[2] = 1;
                game_camera.property.axis_enabled[3] = w_enabled;
                CameraAccessMoveInfo((&game_camera), 1, 1, 0);
            }
            game_camera.property.value = profile->angles;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 7, 1);
            if (prev_mode == 11)
            {
                game_camera.property.value = profile->angles;
                game_camera.property.axis_enabled[0] = 1;
                game_camera.property.axis_enabled[1] = 1;
                game_camera.property.axis_enabled[2] = 1;
                game_camera.property.axis_enabled[3] = w_enabled;
                CameraAccessMoveInfo((&game_camera), 1, 7, 0);
            }
            sint32 distance = profile->distance;
            game_camera.property.copy_related = (uint8)1;
            game_camera.property.value.u[0] = distance;
            CameraAccessMoveInfo(&game_camera, 1, 5, 1);
            if (prev_mode == 11)
            {
                game_camera.property.value.u[0] = profile->distance;
                CameraAccessMoveInfo(&game_camera, 1, 5, 0);
            }
            sint32 projection = profile->proj;
            if (projection >= 0)
            {
                game_camera.property.copy_related = (uint8)1;
                game_camera.property.value.u[0] = projection;
                CameraAccessMoveInfo(&game_camera, 1, 8, 1);
            }
            game_camera.property.value = profile->turn_speed;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 6, 4);
            VEC4 scale = motion_scale;
            if (mode - 7u < 2 || (axis_scale = &scale.xyz, mode == 6))
                axis_scale = 0;
            sint32 gain = profile->gain.u[0];
            sint32 accel_limit = profile->accel.u[0];
            sint32 speed_limit = profile->speed.u[0];
            game_camera.property.value = profile->gain;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 0, 6);
            VEC4 rates = profile->gain;
            w_ready = true;
            if (axis_scale)
            {
                if (rates.v[0] > 0)
                {
                    sint32 rate_product = (uint32)rates.v[0] * (uint32)axis_scale->v[0];
                    sint32 scaled_rate;
                    if (rate_product < 0)
                        scaled_rate = 0u - ((sint32)(0u - rate_product) >> 12);
                    else
                        scaled_rate = rate_product >> 12;
                    rates.v[0] = scaled_rate;
                }
                if (rates.v[1] > 0)
                {
                    sint32 rate_product = (uint32)rates.v[1] * (uint32)axis_scale->v[1];
                    sint32 scaled_rate;
                    if (rate_product < 0)
                        scaled_rate = 0u - ((sint32)(0u - rate_product) >> 12);
                    else
                        scaled_rate = rate_product >> 12;
                    rates.v[1] = scaled_rate;
                }
                if (rates.v[2] > 0)
                {
                    sint32 rate_product = (uint32)rates.v[2] * (uint32)axis_scale->v[2];
                    sint32 scaled_rate;
                    if (rate_product < 0)
                        scaled_rate = 0u - ((sint32)(0u - rate_product) >> 12);
                    else
                        scaled_rate = rate_product >> 12;
                    rates.v[2] = scaled_rate;
                }
            }
            game_camera.property.value = rates;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 3, 6);
            axis_enabled[0] = axis_defaults[0];
            axis_enabled[1] = axis_defaults[1];
            axis_enabled[2] = axis_defaults[2];
            axis_enabled[3] = axis_defaults[3];
            rates.v[0] = gain;
            rates.v[1] = gain;
            rates.v[2] = gain;
            if (!w_ready)
            {
                rates.v[3] = 0;
                w_ready = true;
            }
            game_camera.property.value.u[3] = rates.v[3];
            game_camera.property.value.u[0] = gain;
            game_camera.property.value.u[1] = gain;
            game_camera.property.value.u[2] = gain;
            game_camera.property.axis_enabled[0] = axis_enabled[0];
            game_camera.property.axis_enabled[1] = axis_enabled[1];
            game_camera.property.axis_enabled[2] = axis_enabled[2];
            game_camera.property.axis_enabled[3] = axis_enabled[3];
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 2, 6);
            game_camera.property.value = profile->accel;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 0, 5);
            game_camera.property.value = profile->accel;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 3, 5);
            axis_enabled[0] = axis_defaults[0];
            axis_enabled[1] = axis_defaults[1];
            axis_enabled[2] = axis_defaults[2];
            axis_enabled[3] = axis_defaults[3];
            rates.v[0] = accel_limit;
            rates.v[1] = accel_limit;
            rates.v[2] = accel_limit;
            game_camera.property.value.u[3] = rates.v[3];
            game_camera.property.value.u[0] = accel_limit;
            game_camera.property.value.u[1] = accel_limit;
            game_camera.property.value.u[2] = accel_limit;
            game_camera.property.axis_enabled[0] = axis_enabled[0];
            game_camera.property.axis_enabled[1] = axis_enabled[1];
            game_camera.property.axis_enabled[2] = axis_enabled[2];
            game_camera.property.axis_enabled[3] = axis_enabled[3];
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 2, 5);
            game_camera.property.value = profile->speed;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 0, 4);
            game_camera.property.value = profile->speed;
            game_camera.property.axis_enabled[0] = 1;
            game_camera.property.axis_enabled[1] = 1;
            game_camera.property.axis_enabled[2] = 1;
            game_camera.property.axis_enabled[3] = w_enabled;
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 3, 4);
            axis_enabled[0] = axis_defaults[0];
            axis_enabled[1] = axis_defaults[1];
            axis_enabled[2] = axis_defaults[2];
            axis_enabled[3] = axis_defaults[3];
            rates.v[0] = speed_limit;
            rates.v[1] = speed_limit;
            rates.v[2] = speed_limit;
            game_camera.property.value.u[3] = rates.v[3];
            game_camera.property.value.u[0] = speed_limit;
            game_camera.property.value.u[1] = speed_limit;
            game_camera.property.value.u[2] = speed_limit;
            game_camera.property.axis_enabled[0] = axis_enabled[0];
            game_camera.property.axis_enabled[1] = axis_enabled[1];
            game_camera.property.axis_enabled[2] = axis_enabled[2];
            game_camera.property.axis_enabled[3] = axis_enabled[3];
            game_camera.property.copy_related = (uint8)1;
            CameraAccessMoveInfo((&game_camera), 1, 2, 4);
            if (cut == 1)
                GameCameraRequestCut();
            profile->distance = saved_distance;
            return 1;
    }
}

sint32 camera_target_lock(uint8 enabled, GAME_OBJECT *actor, GAME_OBJECT *target, uint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001CB20, "SCUS_942.40");
    if (camera_control_request_view(2, enabled, &mode_idx) == 1)
    {
        if (actor)
            camera_control.subject[0] = actor;
        if (target)
            camera_control.subject[1] = target;
        camera_activate((sint32)mode_idx, enabled, (sint8)cut);
    }
    camera_control_request_input(2, (sint8)enabled);
    return 1;
}

sint32 TargetCameraUpdate(void)
{
    sint32 prior_mode, target_id;
    GAME_OBJECT *target = NULL;
    uint8 enabled = 0;
    FUNCTION_MARKER(0x80031E7C, "SCUS_942.40");
    prior_mode = GameSysJoystickGetMode();
    if (target_tracking.locked)
    {
        target_id = player_actor->target->target_identity;
        if (target_id >= 0)
        {
            target = level_object_at(target_id)->actor;
            enabled = 1;
        }
    }
    camera_target_lock(enabled, 0, target, 0);
    if (prior_mode == 6)
        return GameSysJoystickSetMode(6);
    return 6;
}

static sint32 GameCameraSetModeFixedDirection(uint8 enabled, GAME_OBJECT *actor, sint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001CA84, "SCUS_942.40");
    if (camera_control_request_view(1, enabled, &mode_idx) == 1)
    {
        if (actor != 0)
            camera_control.subject[0] = actor;
        camera_activate((sint32)mode_idx, enabled, cut);
    }
    camera_control_request_input(1, enabled);
    return 1;
}

static sint32 GameCameraResetModeToDefault(uint8 basis_cut)
{
    sint32 mode;
    FUNCTION_MARKER(0x8001D4DC, "SCUS_942.40");
    for (mode = 1; mode < 13; ++mode)
    {
        GameCameraSetMode(mode, 0, 0, 0, NULL, NULL, 0, 0, basis_cut);
    }
    camera_events_release();
    GameCameraSetMode(0, 0, 0, 0, NULL, NULL, 0, 1, basis_cut);
    camera_control.action = 0;
    camera_control.collision = (uint8)1;
    return 1;
}

static sint32 GameCameraSetModeWaist(uint8 enabled, GAME_OBJECT *actor, uint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001CE5C, "SCUS_942.40");
    if (camera_control_request_view(6, enabled, &mode_idx) == 1)
    {
        if (actor != 0)
            camera_control.subject[0] = actor;
        camera_activate((sint32)mode_idx, enabled, (sint8)cut);
    }
    camera_control_request_input(6, (sint8)enabled);
    return 1;
}

uint32 GameCameraSetModeAim(uint8 enabled, GAME_OBJECT *actor, uint8 cut)
{
    uint32 mode_idx;
    FUNCTION_MARKER(0x8001D018, "SCUS_942.40");
    if (camera_control_request_view(9, enabled, &mode_idx) == 1)
    {
        if (actor != 0)
            camera_control.subject[0] = actor;
        camera_activate((sint32)mode_idx, enabled, (sint8)cut);
    }
    camera_control_request_input(9, (sint8)enabled);
    return 1;
}

sint32 GameCameraInit(void)
{
    VEC4 pos, angles;
    uint32 projection_num;
    CAMERA *camera, *target;
    sint32 cosine, sine, shake_offset, event_offset;
    FUNCTION_MARKER(0x8001FCC4, "SCUS_942.40");
    pos.u[0] = 0;
    pos.u[1] = 384;
    pos.u[2] = 0;
    pos.u[3] = 0;
    angles.u[0] = 0;
    angles.u[1] = 2048;
    angles.u[2] = 0;
    angles.u[3] = 0;
    script_camera_active = 0;
    cosine = rcos(413);
    sine = rsin(413);
    projection_num = 192 * (uint32)cosine;
    if (!sine)
        xport_mips_break(7);
    if (sine == -1 && projection_num == 0x80000000)
        xport_mips_break(6);
    CameraInit(&game_camera, 0, &pos, &angles, (sint32)projection_num / sine, &game_camera_rect, 0, 2400, &game_camera_desc, &game_camera_defaults, 0, 0);
    camera_control_clear();
    camera_frames_clear();
    camera_scrim_clear();
    camera_shakes_clear();
    camera_events_zero();
    camera_control.mode = 0xFFFFFFFF;
    camera_control.input_mode = 5;
    camera_control.death_mode = 0;
    camera_control.action = 0;
    camera_control.view_mask = 0;
    camera_control.input_mask = 0;
    camera_control.collision = (uint8)1;
    camera_control.collision_hit = (uint8)0;
    camera_control.cut = (uint8)1;
    camera_modes_clear();
    camera_scrim.anim = NULL;
    for (shake_offset = 272; shake_offset >= 0; shake_offset -= 68)
    {
        camera_shakes.slots[shake_offset / 68].active = 0;
    }
    camera_shakes.head = NULL;
    camera_control.shake_polarity[0] = 1;
    camera_control.shake_polarity[1] = 1;
    camera_control.shake_polarity[2] = 1;
    for (event_offset = 15; event_offset >= 0; event_offset -= 5)
    {
        camera_events.slots[event_offset / 5].mode = 0xFFFFFFFF;
    }
    camera = &game_camera;
    camera_events.head = NULL;
    camera->property.copy_related = 1;
    target = &game_camera;
    camera->property.value.u[0] = 215;
    CameraAccessMoveInfo(target, 1, 8, 2);
    camera = &game_camera;
    camera->property.copy_related = 1;
    target = &game_camera;
    camera->property.value.u[0] = 827;
    return CameraAccessMoveInfo(target, 1, 8, 3);
}

sint32 GameCameraCheckAction(sint32 mode)
{
    FUNCTION_MARKER(0x8001C960, "SCUS_942.40");
    return (uint32)camera_control.mode == (uint32)mode;
}

static sint32 GameCameraRequestCut(void)
{
    FUNCTION_MARKER(0x800201DC, "SCUS_942.40");
    camera_control.cut = (uint8)1;
    return 1;
}

void GameCamDeathViewCASAnimCB(sint16 id, uint32 event, sint32 unused_variant)
{
    FUNCTION_MARKER(0x80021B68, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    sint32 player_id = player_actor_index;
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    if (id != player_id)
        return;
    GameSysSetLetterBoxMode(1);
    ACTOR_MOVEMENT *motion = actor->movement;
    VEC3 actor_pos;
    actor_pos.u[0] = motion->translation.cur[0].u[0];
    actor_pos.u[1] = motion->translation.cur[0].u[1];
    actor_pos.u[2] = motion->translation.cur[0].u[2];
    (void)motion->translation.cur[0].u[3];
    VEC3 look_dir;
    look_dir.v[0] = actor->animation->frame->world.m[0][2];
    sint32 forward_y = actor->animation->frame->world.m[1][2];
    look_dir.v[2] = actor->animation->frame->world.m[2][2];
    look_dir.v[1] = -forward_y;
    if (event == 17 && randPSX() & 1)
    {
        look_dir.v[0] = -look_dir.v[0];
        look_dir.v[2] = -look_dir.v[2];
    }
    sint32 tangent_x = look_dir.v[2] / 2;
    sint32 tangent_z = -look_dir.v[0] / 2;
    if (randPSX() & 1)
    {
        look_dir.v[0] += tangent_x;
        look_dir.v[2] += tangent_z;
    }
    else
    {
        look_dir.v[0] -= tangent_x;
        look_dir.v[2] -= tangent_z;
    }
    GTEMath_VectorNormal(&look_dir, &look_dir);
    uint32 transition = 0;
    uint8 basis_cut = 0;
    /* authorized repair: define only words left unproduced by the original */
    VEC4 eye = {.u = {0}};
    VEC4 look_delta = {.u = {0}};
    if (event == 20)
    {
        PlayerLandCASAnimCB(id);
        transition = (uint32)camera_control.mode != 12 ? 9 : 0;
    }
    else if (event == 19)
        transition = 9;
    else if (event >= 15 && event <= 18 || event == 77 || event == 81 || event == 96)
    {
        uint32 choice = randPSX() & 1;
        transition = choice || event == 96 ? 2 : 9;
        if (transition == 2)
        {
            basis_cut = 1;
            sint32 distance = event == 96 ? 0 : 320;
            uint32 x = EGSMathFIXMul(look_dir.v[0], distance);
            uint32 y = EGSMathFIXMul(look_dir.v[1], distance);
            uint32 z = EGSMathFIXMul(look_dir.v[2], distance);
            eye.u[0] = x + actor_pos.u[0];
            eye.u[2] = z + actor_pos.u[2];
            eye.u[1] = y + actor_pos.u[1];
            if (event == 96)
                eye.u[1] += 624;
            look_delta.u[0] = actor_pos.u[0] - eye.u[0];
            look_delta.u[2] = actor_pos.u[2] - eye.u[2];
            look_delta.u[1] = actor_pos.u[1] - eye.u[1];
        }
    }
    if (transition)
        GameCameraSetModeDeath(1, transition, actor, 0, &eye, &look_delta, &camera_death_event, basis_cut);
    if (event == 96)
        GameCameraSetCollision(0);
    if ((uint8)SysSoundIsXAPlaying())
    {
        SysStopXA();
        return;
    }
    uint32 voice = level_mission.failure_voice;
    if (voice != 0xFFFFFFFF)
    {
        SysPlayXA((sint32)voice, 0, 1);
        return;
    }
    if (event == 20)
    {
        voice_play(&main_random_voices[1]);
        return;
    }
    if (event == 18)
    {
        voice_play(&main_random_voices[2]);
        return;
    }
    if (event != 19)
    {
        voice_play(&main_random_voices[0]);
        return;
    }
}

static MATRIX interaction_matrix;
static uint8 interaction_selected;

void camera_frames_clear(void)
{
    interaction_matrix = world_origin_frame.world;
    interaction_selected = 0;
}

void camera_frame_store_position(const VEC3 *pos)
{
    uint32 x = pos->u[0], y = 0 - pos->u[1], z = pos->u[2];
    interaction_matrix.t[0] = x;
    interaction_matrix.t[1] = y;
    interaction_matrix.t[2] = z;
}

void camera_frame_set_position(const VEC3 *pos)
{
    VEC3 point;
    frame_transform_point(pos, 0, 0, &point);
    camera_frame_store_position(&point);
}

void camera_frame_select(void)
{
    interaction_selected = 1;
}

CAMERA_FRAME_REFERENCE camera_frame_interaction_reference(void)
{
    return (CAMERA_FRAME_REFERENCE){.matrix = &interaction_matrix};
}

CAMERA_FRAME_REFERENCE camera_frame_selected_reference(void)
{
    return interaction_selected ? camera_frame_interaction_reference() : (CAMERA_FRAME_REFERENCE){0};
}

sint32 camera_property_reference_access(sint32 mode, CAMERA_FRAME_REFERENCE *binding, sint8 writable, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x8001987C, "SCUS_942.40");
    if (mode == 0)
    {
        CAMERA_FRAME_REFERENCE reference = *binding;
        request->reference_source = binding;
        request->reference = reference;
        return 1;
    }
    if (mode != 1 || writable != 1)
        return 0;
    CAMERA_FRAME_REFERENCE reference = request->reference;
    *binding = reference;
    return 1;
}

sint32 camera_property_vector_access(sint32 mode, VEC4 *vector, sint8 writable, CAMERA_PROPERTY *request)
{
    uint32 y, z;
    FUNCTION_MARKER(0x800198CC, "SCUS_942.40");
    if (mode == 0)
    {
        y = vector->u[1];
        z = vector->u[2];
        request->value.u[3] = vector->u[3];
        request->value.u[0] = vector->u[0];
        request->value.u[1] = y;
        request->value.u[2] = z;
        request->source = (CAMERA_SOURCE){.vector = vector};
        return 1;
    }
    if (mode != 1 || writable != 1)
        return 0;
    y = request->value.u[1];
    z = request->value.u[2];
    vector->u[3] = request->value.u[3];
    vector->u[0] = request->value.u[0];
    vector->u[1] = y;
    vector->u[2] = z;
    return 1;
}

sint32 camera_property_value_read(CAMERA_SOURCE source, sint32 unused, uint32 format, CAMERA_PROPERTY *request)
{
    uint32 x, y, z, w;
    FUNCTION_MARKER(0x80018CFC, "SCUS_942.40");
    if (format == 0)
    {
        x = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[0] : source.vector->u[0]);
        request->value.u[0] = x;
    }
    else if (format < 3)
    {
        x = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[0] : source.vector->u[0]);
        y = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[1] : source.vector->u[1]);
        z = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[2] : source.vector->u[2]);
        w = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[3] : source.vector->u[3]);
        request->value.u[0] = x;
        request->value.u[1] = y;
        request->value.u[2] = z;
        request->value.u[3] = w;
    }
    else
        return 0;
    request->source = source;
    return 1;
}

static sint32 camera_property_value_write(VEC4 *primary, VEC4 *secondary, uint32 format, CAMERA_PROPERTY *request)
{
    uint32 component;
    FUNCTION_MARKER(0x80018D68, "SCUS_942.40");
    if (format == 0)
    {
        primary->u[0] = request->value.u[0];
        if (request->copy_related == 1 && secondary)
        {
            secondary->u[0] = request->value.u[0];
        }
        return 1;
    }
    if (format >= 3)
        return 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        if (request->axis_enabled[axis] == 1)
        {
            component = request->value.u[axis];
            primary->u[axis] = component;
        }
    }
    if (request->copy_related == 1 && secondary)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            if (request->axis_enabled[axis] == 1)
            {
                component = request->value.u[axis];
                secondary->u[axis] = component;
            }
        }
    }
    return 1;
}

sint32 camera_property_value_access(sint32 mode, VEC4 *source, VEC4 *related, sint32 format, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80018C0C, "SCUS_942.40");
    if (mode == 0)
        return (uint8)camera_property_value_read((CAMERA_SOURCE){.vector = source}, 0, format, request);
    if (mode == 1)
        return (uint8)camera_property_value_write(source, related, format, request);
    return 0;
}

uint32 camera_property_value_readonly(uint32 mode, const uint32 (*source)[4], sint32 unused, uint32 format, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80018BCC, "SCUS_942.40");
    if (mode != 0)
        return 0;
    return (uint8)camera_property_value_read((CAMERA_SOURCE){.kind = CAMERA_SOURCE_FLAGS, .flags = source}, unused, format, request);
}

const MATRIX *camera_frame_matrix(CAMERA_FRAME_REFERENCE reference)
{
    if (reference.matrix)
        return reference.matrix;
    return reference.frame ? &reference.frame->world : NULL;
}

void camera_frame_offset_position(const VEC3 *offset, CAMERA_FRAME_REFERENCE reference, VEC3 *pos_ret)
{
    const MATRIX *matrix = camera_frame_matrix(reference);
    uint32 up_x = 0;
    uint32 up_y = 4096;
    uint32 up_z = 0;
    uint16 basis[9];
    VEC3 forward;
    VEC3 origin;
    uint32 basis_idx;
    MATRIX flat_matrix;
    VECTOR local_offset, rotated;
    for (basis_idx = 0; basis_idx < 9; ++basis_idx)
    {
        basis[basis_idx] = matrix->m[basis_idx / 3][basis_idx % 3];
    }
    forward.v[0] = (sint16)basis[2];
    forward.v[1] = (sint16)(uint16)-basis[5];
    forward.v[2] = (sint16)basis[8];
    if (forward.v[1])
    {
        forward.v[1] = 0;
        GTEMath_VectorNormal(&forward, &forward);
    }
    flat_matrix.m[0][0] = forward.v[2];
    flat_matrix.m[0][1] = up_x;
    flat_matrix.m[0][2] = forward.v[0];
    flat_matrix.m[1][0] = 0;
    flat_matrix.m[1][1] = up_y;
    flat_matrix.m[1][2] = forward.v[1];
    flat_matrix.m[2][0] = 0 - (uint32)forward.v[0];
    flat_matrix.m[2][1] = up_z;
    flat_matrix.m[2][2] = forward.v[2];
    /* only the low half of GTE rotation control four is consumed */
    ((uint8 *)&flat_matrix)[18] = 0;
    ((uint8 *)&flat_matrix)[19] = 0;
    origin.u[0] = matrix->t[0];
    origin.u[1] = matrix->t[1];
    origin.u[2] = matrix->t[2];
    origin.u[1] = 0 - origin.u[1];
    local_offset.vx = offset->u[0];
    local_offset.vy = offset->u[1];
    local_offset.vz = offset->u[2];
    ApplyMatrixLV(&flat_matrix, &local_offset, &rotated);
    pos_ret->u[0] = rotated.vx;
    pos_ret->u[1] = rotated.vy;
    pos_ret->u[2] = rotated.vz;
    pos_ret->u[0] += origin.u[0];
    pos_ret->u[1] += origin.u[1];
    pos_ret->u[2] += origin.u[2];
}

static sint32 camera_channel_store_angles(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request);
static sint32 camera_channel_commit(CAMERA_CHANNEL *channel, const uint32 axis_enabled[3]);
static sint32 camera_channel_store_scalar(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request);
static uint32 camera_channel_add_vector(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request);
static void camera_update_lead(CAMERA *camera);
static void camera_update_watch(CAMERA *camera);
static sint32 camera_frame_property_access(sint32 mode, CAMERA_FRAME_RECORD *frame, sint32 property, CAMERA_PROPERTY *request);
static sint32 CameraSetMode(CAMERA *camera, const CAMERA_DESCRIPTOR *desc, const CAMERA_DEFAULTS *defaults);
static sint32 camera_channel_property_access(sint32 mode, CAMERA_CHANNEL *channel, sint32 property, CAMERA_PROPERTY *request);
static sint32 camera_channel_integrate(CAMERA_CHANNEL *channel);
static sint32 camera_prepare_display(CAMERA *camera);
static sint32 camera_motion_tick(CAMERA *camera);
static sint32 camera_capture_motion(CAMERA *camera);
static uint32 EGSDisplayFlushClearRegions(CAMERA *unused);
static uint32 sniper_camera_setup(CAMERA *unused);
static uint32 sniper_camera_update(CAMERA *unused);
static uint32 game_camera_update(CAMERA *unused);
static uint32 game_camera_apply(CAMERA *camera);
static uint32 sniper_camera_apply(CAMERA *camera);
static sint32 camera_update_angles(void);
static sint32 camera_update_sequence(void);
static sint32 camera_offset_position(VEC4 *pos);
static sint32 camera_adjust_angles(VEC4 *angles);
static sint32 camera_update_position(void);
static sint32 camera_update_motion(void);
static sint32 camera_update_collision(void);
static sint32 camera_noop_update(void);
static sint32 camera_move_vector(const VEC3 *motion, VEC3 *delta);
/* two process-lifetime slots; callbacks may replace an active camera between passes */
CAMERA_MANAGER camera_manager;

void SYSCameraInit(void)
{
    FUNCTION_MARKER(0x80018008, "SCUS_942.40");
    camera_manager.next_ordinal = 0;
}

sint32 CameraActivate(CAMERA *camera, uint8 mode)
{
    uint32 idx;
    CAMERA *registered;
    FUNCTION_MARKER(0x800182C0, "SCUS_942.40");
    if (mode == 1)
        CameraActivate(camera, 0);
    if (!camera)
        return 0;
    for (idx = 0; idx < 2; ++idx)
    {
        registered = camera_manager.slots[idx].camera;
        if (mode == 1)
        {
            if (!registered)
            {
                camera_manager.slots[idx].camera = camera;
                return 1;
            }
        }
        else if (registered == camera)
        {
            camera_manager.slots[idx].camera = NULL;
            return 1;
        }
    }
    return 0;
}

sint32 CameraUpdateBeforeDisplay(void)
{
    FUNCTION_MARKER(0x8001AF64, "SCUS_942.40");
    uint32 idx;
    for (idx = 0; idx < 2; ++idx)
    {
        CAMERA_SLOT *slot = &camera_manager.slots[idx];
        CAMERA *camera = slot->camera;
        if (camera)
        {
            VIEW *view = camera->view;
            FRAME *frame = view->frame;
            frame_get_matrix(&frame->world, NULL, &slot->matrix);
            camera = slot->camera;
            view = camera->view;
            slot->proj = view->projection;
        }
    }
    for (idx = 0; idx < 2; ++idx)
    {
        CAMERA *camera = camera_manager.slots[idx].camera;
        if (camera)
            camera_prepare_display(camera);
    }
    return 1;
}

sint32 CameraUpdateAfterDisplay(void)
{
    FUNCTION_MARKER(0x8001B040, "SCUS_942.40");
    uint32 idx;
    CAMERA *camera;
    for (idx = 0; idx < 2; ++idx)
    {
        CAMERA_SLOT *slot = &camera_manager.slots[idx];
        camera = slot->camera;
        if (camera)
        {
            VIEW *view = camera->view;
            FRAME *frame = view->frame;
            frame_set_matrix(frame, NULL, &slot->matrix);
            view = slot->camera->view;
            view->projection = slot->proj;
        }
    }
    for (idx = 0; idx < 2; ++idx)
    {
        camera = camera_manager.slots[idx].camera;
        if (camera)
            camera_motion_tick(camera);
    }
    return 1;
}

static uint32 camera_channel_store_direction(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    CAMERA_FRAME_REFERENCE *binding;
    CAMERA_SOURCE source;
    VEC4 direction;
    uint32 angle, base_angle;
    MATRIX matrix;
    sint32 yaw;
    FUNCTION_MARKER(0x800193EC, "SCUS_942.40");
    binding = channel->binding;
    if (binding != 0)
    {
        frame_get_matrix(camera_frame_matrix(*binding), NULL, &matrix);
        EGSGeometry_ReverseTransformVector(&request->value.xyz, &matrix, &direction.xyz);
    }
    else
    {
        direction.u[0] = request->value.u[0];
        direction.u[1] = request->value.u[1];
        direction.u[2] = request->value.u[2];
        direction.u[3] = request->value.u[3];
    }
    if (request->axis_enabled[0] == 1)
        EGSGeometryFIX_VectorGetAngleFromXZPlane(&direction.xyz, &request->value.u[0]);
    if (request->axis_enabled[1] == 1)
    {
        if (direction.u[0] != 0 || direction.u[2] != 0)
        {
            azimuth(&direction.xyz, &yaw);
            request->value.u[1] = yaw;
        }
        else
        {
            request->value.u[1] = channel->value.u[1];
        }
    }
    if (request->axis_enabled[2] == 1)
    {
        request->value.u[2] = channel->value.u[2];
    }
    source = channel->source;
    if (source.kind == CAMERA_SOURCE_FLAGS ? source.flags != NULL : source.vector != NULL)
    {
        angle = request->value.u[0];
        base_angle = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[0] : source.vector->u[0]);
        request->value.u[0] = angle - base_angle;
        source = channel->source;
        angle = request->value.u[1];
        base_angle = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[1] : source.vector->u[1]);
        request->value.u[1] = angle - base_angle;
        source = channel->source;
        angle = request->value.u[2];
        base_angle = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[2] : source.vector->u[2]);
        request->value.u[2] = angle - base_angle;
    }
    return (uint8)camera_channel_store_angles(channel, request);
}

static uint32 camera_channel_add_scalar(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80019550, "SCUS_942.40");
    request->value.u[0] += channel->value.u[0];
    return (uint8)camera_channel_store_scalar(channel, request);
}

static sint32 camera_channel_store_angles(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    uint32 axis_offset;
    sint32 requested, clamped, current, target;
    FUNCTION_MARKER(0x800191F0, "SCUS_942.40");
    for (axis_offset = 0; axis_offset < 12; axis_offset += 4)
    {
        if (request->axis_enabled[axis_offset / 4] == 1)
        {
            requested = request->value.u[axis_offset / 4];
            clamped = channel->bounds[0].min.u[axis_offset / 4];
            if (requested >= clamped)
            {
                clamped = channel->bounds[0].max.u[axis_offset / 4];
                if (clamped >= requested)
                    clamped = requested;
            }
            request->value.u[axis_offset / 4] = clamped;
            if (clamped != (sint32)channel->value.u[axis_offset / 4])
            {
                camera_angle_wrap(clamped, &channel->value.u[axis_offset / 4]);
                current = channel->input.pos.u[axis_offset / 4];
                camera_angle_wrap(current, &channel->input.pos.u[axis_offset / 4]);
                current = channel->input.pos.u[axis_offset / 4];
                target = channel->value.u[axis_offset / 4];
                camera_angle_nearest(current, target, &channel->input.pos.u[axis_offset / 4]);
            }
            channel->axis_locked[axis_offset / 4] = 1;
        }
    }
    if (request->copy_related == 1)
        return (uint8)camera_channel_commit(channel, request->axis_enabled);
    return 1;
}

static sint32 camera_channel_store_vector(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    CAMERA_FRAME_REFERENCE *binding;
    CAMERA_SOURCE source;
    uint32 axis_offset, component, source_component;
    MATRIX matrix;
    sint32 requested, clamped;
    FUNCTION_MARKER(0x8001902C, "SCUS_942.40");
    binding = channel->binding;
    if (binding != 0)
    {
        frame_get_matrix(camera_frame_matrix(*binding), NULL, &matrix);
        EGSGeometry_ReverseTransformVector(&request->value.xyz, &matrix, &request->value.xyz);
    }
    for (axis_offset = 0; axis_offset < 12; axis_offset += 4)
    {
        if (request->axis_enabled[axis_offset / 4] == 1)
        {
            requested = request->value.u[axis_offset / 4];
            clamped = channel->bounds[0].min.u[axis_offset / 4];
            if (requested >= clamped)
            {
                clamped = channel->bounds[0].max.u[axis_offset / 4];
                if (clamped >= requested)
                    clamped = requested;
            }
            channel->value.u[axis_offset / 4] = clamped;
            channel->axis_locked[axis_offset / 4] = 1;
        }
    }
    source = channel->source;
    if (source.kind == CAMERA_SOURCE_FLAGS ? source.flags != NULL : source.vector != NULL)
    {
        component = request->value.u[0];
        source_component = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[0] : source.vector->u[0]);
        request->value.u[0] = component - source_component;
        source = channel->source;
        component = request->value.u[1];
        source_component = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[1] : source.vector->u[1]);
        request->value.u[1] = component - source_component;
        source = channel->source;
        component = request->value.u[2];
        source_component = (source.kind == CAMERA_SOURCE_FLAGS ? (*source.flags)[2] : source.vector->u[2]);
        request->value.u[2] = component - source_component;
    }
    if (request->copy_related == 1)
        return (uint8)camera_channel_commit(channel, request->axis_enabled);
    return 1;
}

static sint32 camera_channel_commit(CAMERA_CHANNEL *channel, const uint32 axis_enabled[3])
{
    uint32 axis_offset, component;
    FUNCTION_MARKER(0x800196E4, "SCUS_942.40");
    if (channel->format == 0)
    {
        channel->committed.u[0] = channel->value.u[0];
        return 1;
    }
    if (axis_enabled == 0)
        return 0;
    for (axis_offset = 0; axis_offset < 12; axis_offset += 4)
    {
        if (axis_enabled[axis_offset / 4] == 1)
        {
            component = channel->value.u[axis_offset / 4];
            channel->committed.u[axis_offset / 4] = component;
        }
    }
    return 1;
}

static sint32 camera_channel_store(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80018E78, "SCUS_942.40");
    switch ((channel->format))
    {
        case 0:
            camera_channel_store_scalar(channel, request);
            break;
        case 1:
            camera_channel_store_vector(channel, request);
            break;
        case 2:
            camera_channel_store_angles(channel, request);
            break;
        default:
            return 0;
    }
    return 1;
}

static sint32 camera_channel_store_scalar(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    sint32 clamped;
    FUNCTION_MARKER(0x80018FB8, "SCUS_942.40");
    clamped = channel->bounds[0].min.u[0];
    if ((sint32)request->value.u[0] >= clamped)
    {
        clamped = channel->bounds[0].max.u[0];
        if (clamped >= (sint32)request->value.u[0])
            clamped = request->value.u[0];
    }
    channel->value.u[0] = clamped;
    channel->axis_locked[0] = 1;
    if (request->copy_related == 1)
        return (uint8)camera_channel_commit(channel, 0);
    return 1;
}

static sint32 camera_channel_add_angles(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x800195D8, "SCUS_942.40");
    request->value.u[0] += channel->value.u[0];
    request->value.u[1] += channel->value.u[1];
    request->value.u[2] += channel->value.u[2];
    return (uint8)camera_channel_store_angles(channel, request);
}

static sint32 camera_channel_add(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80018F3C, "SCUS_942.40");
    switch ((channel->format))
    {
        case 0:
            camera_channel_add_scalar(channel, request);
            break;
        case 1:
            camera_channel_add_vector(channel, request);
            break;
        case 2:
            camera_channel_add_angles(channel, request);
            break;
        default:
            return 0;
    }
    return 1;
}

static uint32 camera_channel_store_direction_only(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80018EF4, "SCUS_942.40");
    if (channel->format != 2)
        return 0;
    camera_channel_store_direction(channel, request);
    return 1;
}

static uint32 camera_channel_add_vector(CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80019580, "SCUS_942.40");
    request->value.u[0] += channel->value.u[0];
    request->value.u[1] += channel->value.u[1];
    request->value.u[2] += channel->value.u[2];
    return (uint8)camera_channel_store_vector(channel, request);
}

sint32 CameraInit(CAMERA *camera, VIEW *view, const VEC4 *pos, const VEC4 *angles, sint32 proj, PSX_RECT *rect, uint8 layer, uint32 reserved, const CAMERA_DESCRIPTOR *desc, const CAMERA_DEFAULTS *defaults, uint8 active, uint8 visible)
{
    if (camera == &game_camera)
    {
        camera_render = (CAMERA_RENDER){0};
    }
    FUNCTION_MARKER(0x80018014, "SCUS_942.40");
    static const VEC4 origin = {
        .u = {0, 0, 0, 0}
    };
    static const CAMERA_DEFAULTS fallback = {.distance = 0xFFFFFFFF};
    uint32 idx;
    VEC4 snapshot;
    uint16 ordinal, flags;
    sint32 focal;
    if (!camera || !rect)
        return 0;
    *camera = (CAMERA){0};
    if (!pos)
        pos = &origin;
    if (proj < 0)
        proj = 682;
    if (layer >= 5)
        layer = CAMERA_DEFAULT_LAYER;
    if (!angles)
        angles = &origin;
    if (!defaults)
        defaults = &fallback;
    EGSDisplayProjectionAngleToDistance(proj, &focal);
    if (view)
        camera->view = view;
    else
    {
        view_create(NULL, (pos ? &pos->xyz : NULL), (uint16)focal, rect, layer, 11, reserved, &camera->view);
        ordinal = camera_manager.next_ordinal;
        camera->view->share_mode = (sint16)ordinal;
        flags = camera->view->flags;
        camera->view->flags = flags | 8;
        FRAME *frame = camera->view->frame;
        camera_manager.next_ordinal = ordinal + 1;
        frame_set_rotation_yxz(frame, NULL, &angles->xyz);
    }
    camera->frame.reference = (CAMERA_FRAME_REFERENCE){.frame = camera->view->frame};
    for (idx = 0; idx < 4; ++idx)
    {
        snapshot.u[idx] = pos->u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        camera->frame.motion[0].pos.u[idx] = snapshot.u[idx];
    }
    camera->frame.motion[0].vel.u[0] = 0;
    camera->frame.motion[0].vel.u[1] = 0;
    camera->frame.motion[0].vel.u[2] = 0;
    camera->frame.motion[0].acc.u[0] = 0;
    camera->frame.motion[0].acc.u[1] = 0;
    camera->frame.motion[0].acc.u[2] = 0;
    for (idx = 0; idx < 4; ++idx)
    {
        snapshot.u[idx] = angles->u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        camera->frame.motion[1].pos.u[idx] = snapshot.u[idx];
    }
    camera->frame.motion[1].vel.u[0] = 0;
    camera->frame.motion[1].vel.u[1] = 0;
    camera->frame.motion[1].vel.u[2] = 0;
    camera->frame.motion[1].acc.u[0] = 0;
    camera->frame.motion[1].acc.u[1] = 0;
    camera->frame.motion[1].acc.u[2] = 0;
    CameraSetLeadFrame(camera, (CAMERA_FRAME_REFERENCE){0}, NULL);
    CameraSetWatchFrame(camera, (CAMERA_FRAME_REFERENCE){0}, NULL);
    camera->property.axis_enabled[3] = 0;
    CameraSetMode(camera, desc, defaults);
    camera->property.value.u[0] = proj;
    CameraAccessMoveInfo(camera, 1, 8, 0);
    camera->property.value.u[0] = proj;
    camera->property.copy_related = 1;
    CameraAccessMoveInfo(camera, 1, 8, 1);
    if (active == 1)
        CameraActivate(camera, 1);
    CameraDisplay(camera, visible);
    return 1;
}

void CameraSetLeadFrame(CAMERA *camera, CAMERA_FRAME_REFERENCE binding, const VEC4 *offset)
{
    FUNCTION_MARKER(0x80018804, "SCUS_942.40");
    uint32 y, z;
    if (!camera)
        return;
    camera->lead.reference = binding;
    if (offset)
    {
        y = offset->u[1];
        z = offset->u[2];
        camera->lead.offset.u[3] = offset->u[3];
        camera->lead.offset.u[0] = offset->u[0];
        camera->lead.offset.u[1] = y;
        camera->lead.offset.u[2] = z;
    }
    camera_update_lead(camera);
    camera->lead.motion[0].vel.u[0] = 0;
    camera->lead.motion[0].vel.u[1] = 0;
    camera->lead.motion[0].vel.u[2] = 0;
    camera->lead.motion[0].acc.u[0] = 0;
    camera->lead.motion[0].acc.u[1] = 0;
    camera->lead.motion[0].acc.u[2] = 0;
    camera->lead.motion[1].vel.u[0] = 0;
    camera->lead.motion[1].vel.u[1] = 0;
    camera->lead.motion[1].vel.u[2] = 0;
    camera->lead.motion[1].acc.u[0] = 0;
    camera->lead.motion[1].acc.u[1] = 0;
    camera->lead.motion[1].acc.u[2] = 0;
}

void CameraSetWatchFrame(CAMERA *camera, CAMERA_FRAME_REFERENCE binding, const VEC4 *offset)
{
    FUNCTION_MARKER(0x8001888C, "SCUS_942.40");
    uint32 y, z;
    if (!camera)
        return;
    camera->watch.reference = binding;
    if (offset)
    {
        y = offset->u[1];
        z = offset->u[2];
        camera->watch.offset.u[3] = offset->u[3];
        camera->watch.offset.u[0] = offset->u[0];
        camera->watch.offset.u[1] = y;
        camera->watch.offset.u[2] = z;
    }
    camera_update_watch(camera);
    camera->watch.motion[0].vel.u[0] = 0;
    camera->watch.motion[0].vel.u[1] = 0;
    camera->watch.motion[0].vel.u[2] = 0;
    camera->watch.motion[0].acc.u[0] = 0;
    camera->watch.motion[0].acc.u[1] = 0;
    camera->watch.motion[0].acc.u[2] = 0;
    camera->watch.motion[1].vel.u[0] = 0;
    camera->watch.motion[1].vel.u[1] = 0;
    camera->watch.motion[1].vel.u[2] = 0;
    camera->watch.motion[1].acc.u[0] = 0;
    camera->watch.motion[1].acc.u[1] = 0;
    camera->watch.motion[1].acc.u[2] = 0;
}

static void camera_update_lead(CAMERA *camera)
{
    FUNCTION_MARKER(0x80019D60, "SCUS_942.40");
    CAMERA_FRAME_REFERENCE binding = camera->lead.reference;
    VEC4 pos;
    if (!binding.matrix && !binding.frame)
        return;
    camera_frame_offset_position(&camera->lead.offset.xyz, binding, &pos.xyz);
    /* authorized initialization of the unproduced fourth word */
    pos.u[3] = 0;
    camera_motion_component_update(&camera->lead.motion[0], &pos, 1);
    frame_get_orientation(camera_frame_matrix(camera->lead.reference), NULL, &camera->lead.orientation.xyz);
}

static void camera_update_watch(CAMERA *camera)
{
    FUNCTION_MARKER(0x80019DBC, "SCUS_942.40");
    CAMERA_FRAME_REFERENCE binding = camera->watch.reference;
    VEC4 pos;
    if (!binding.matrix && !binding.frame)
        return;
    camera_frame_offset_position(&camera->watch.offset.xyz, binding, &pos.xyz);
    /* authorized initialization of the unproduced fourth word */
    pos.u[3] = 0;
    camera_motion_component_update(&camera->watch.motion[0], &pos, 1);
    frame_get_orientation(camera_frame_matrix(camera->watch.reference), NULL, &camera->watch.orientation.xyz);
}

sint32 CameraSetParent(CAMERA *camera, CAMERA *parent)
{
    FUNCTION_MARKER(0x80018964, "SCUS_942.40");
    if (!camera)
        return 0;
    CAMERA_FRAME_REFERENCE binding = {0};
    if (parent)
        binding = parent->frame.reference;
    camera->frame.parent = binding;
    return 1;
}

sint32 CameraDisplay(CAMERA *camera, uint8 mode)
{
    FUNCTION_MARKER(0x80018388, "SCUS_942.40");
    if (!camera)
        return 0;
    VIEW *view = camera->view;
    if (!view)
        return 0;
    uint16 flags = view->flags;
    if (mode == 1)
        flags |= 1;
    else
        flags &= 0xFFFE;
    view->flags = flags;
    return 1;
}

sint32 CameraAccessFrameInfo(CAMERA *camera, sint32 mode, sint32 channel, sint32 property)
{
    FUNCTION_MARKER(0x800189FC, "SCUS_942.40");
    CAMERA_FRAME_RECORD *frame;
    CAMERA_FRAME_REFERENCE binding = camera->frame.reference;
    camera->property.reference = binding;
    switch (channel)
    {
        case 0:
            frame = &camera->frame;
            break;
        case 1:
            frame = &camera->lead;
            break;
        case 2:
            frame = &camera->watch;
            break;
        default:
            return 0;
    }
    return (uint8)camera_frame_property_access(mode, frame, property, &camera->property);
}

static sint32 camera_frame_property_access(sint32 mode, CAMERA_FRAME_RECORD *frame, sint32 property, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80019768, "SCUS_942.40");
    CAMERA_FRAME_REFERENCE binding = frame->reference;
    VEC4 *target;
    if (!binding.matrix && !binding.frame && property != 0)
        return 0;
    switch (property)
    {
        case 0:
            camera_property_reference_access(mode, &frame->reference, 0, request);
            return 1;
        case 1:
            target = &frame->motion[0].pos;
            break;
        case 2:
            target = &frame->motion[0].vel;
            break;
        case 3:
            target = &frame->motion[0].acc;
            break;
        case 7:
            target = &frame->orientation;
            break;
        case 9:
            camera_property_reference_access(mode, &frame->parent, 1, request);
            return 1;
        default:
        {
            binding = frame->reference;
            CAMERA_FRAME_REFERENCE requested = request->reference;
            if (binding.matrix == requested.matrix && binding.frame == requested.frame)
            {
                if (property == 5)
                    target = &frame->motion[1].vel;
                else if (property >= 6)
                {
                    if (property != 6)
                        return 0;
                    target = &frame->motion[1].acc;
                }
                else
                {
                    if (property != 4)
                        return 0;
                    target = &frame->motion[1].pos;
                }
            }
            else
            {
                if (property != 8)
                    return 0;
                target = &frame->offset;
            }
            break;
        }
    }
    camera_property_vector_access(mode, target, 0, request);
    return 1;
}

sint32 CameraAccessMoveInfo(CAMERA *camera, sint32 mode, sint32 idx, sint32 property)
{
    FUNCTION_MARKER(0x80018994, "SCUS_942.40");
    CAMERA_CHANNEL *channel = &camera->channels[idx];
    if (channel->enabled != 1)
        return 0;
    return (uint8)camera_channel_property_access(mode, channel, property, &camera->property);
}

static sint32 CameraSetMode(CAMERA *camera, const CAMERA_DESCRIPTOR *desc, const CAMERA_DEFAULTS *defaults)
{
    FUNCTION_MARKER(0x800184BC, "SCUS_942.40");
    uint8 success = 1, set_result, get_result;
    const CAMERA_DESCRIPTOR *prev_desc;
    const CAMERA_CHANNEL_CONFIGURATION *cfg;
    const MOTION_COMPONENT *rates;
    CAMERA_CHANNEL *channel;
    CAMERA_SOURCE input, source;
    CAMERA_FRAME_REFERENCE *binding;
    uint32 idx, format, val, property, frame_idx;
    if (defaults)
        camera->defaults = defaults;
    else
        success = camera->defaults != NULL;
    if (!success)
        return 0;
    prev_desc = camera->desc;
    camera->desc = desc;
    for (idx = 0; idx < CAMERA_CHANNEL_COUNT; ++idx)
    {
        channel = &camera->channels[idx];
        cfg = &camera->desc->channels[idx];
        rates = &camera->defaults->channels[idx];
        if (!channel || !rates || !cfg)
        {
            success = 0;
            continue;
        }
        channel->enabled = cfg->enabled;
        channel->format = cfg->format;
        format = channel->format;
        channel->integration = cfg->integration;
        channel->bounds[1].min.u[0] = 0x80000001;
        channel->bounds[0].min.u[0] = 0x80000001;
        if (format)
        {
            channel->bounds[1].min.u[1] = 0x80000001;
            channel->bounds[0].min.u[1] = 0x80000001;
            channel->bounds[1].min.u[2] = 0x80000001;
            channel->bounds[0].min.u[2] = 0x80000001;
        }
        channel->bounds[1].max.u[0] = 0x7FFFFFFF;
        channel->bounds[0].max.u[0] = 0x7FFFFFFF;
        if (format)
        {
            channel->bounds[1].max.u[1] = 0x7FFFFFFF;
            channel->bounds[0].max.u[1] = 0x7FFFFFFF;
            channel->bounds[1].max.u[2] = 0x7FFFFFFF;
            channel->bounds[0].max.u[2] = 0x7FFFFFFF;
        }
        channel->rate[0] = *rates;
        channel->rate[1] = *rates;
        if (channel->format)
        {
            channel->axis_locked[0] = 0;
            channel->axis_locked[1] = 0;
            channel->axis_locked[2] = 0;
        }
        else
            channel->axis_locked[0] = 0;
    }
    if (!success)
        return 0;
    if (camera->channels[5].enabled == 1)
    {
        val = camera->defaults->distance;
        camera->property.copy_related = 1;
        camera->property.value.u[0] = val;
        CameraAccessMoveInfo(camera, 1, 5, 1);
    }
    for (idx = 0; idx < CAMERA_CHANNEL_COUNT; ++idx)
    {
        cfg = &camera->desc->channels[idx];
        property = cfg->value_property;
        channel = &camera->channels[idx];
        if (property < 2)
            set_result = CameraAccessMoveInfo(camera, 0, cfg->value_channel, property);
        else
            set_result = 0;
        frame_idx = cfg->frame_channel;
        input = camera->property.source;
        get_result = 0;
        if (frame_idx != 0xFFFFFFFF)
        {
            property = cfg->frame_property;
            if (property != 0xFFFFFFFF)
                get_result = CameraAccessFrameInfo(camera, 0, frame_idx, property);
        }
        source = camera->property.source;
        binding = camera->property.reference_source;
        if (set_result == 1)
            channel->source = input;
        else if (get_result == 1 && cfg->frame_property)
            channel->source = source;
        else
            channel->source = (CAMERA_SOURCE){0};
        if (get_result == 1 && cfg->frame_property == 0)
            channel->binding = binding;
        else
            channel->binding = NULL;
    }
    desc = camera->desc;
    if (desc != prev_desc)
        return (uint8)desc->setup(camera);
    return 1;
}

static CAMERA_SCALAR_INTEGRATION scalar_motion;
static CAMERA_VECTOR_INTEGRATION vector_motion;

static sint32 camera_motion_step(sint32 vel)
{
    sint32 rounded = vel + (vel < 0 ? 0xfffff001 : 4095);
    if (rounded >= 0)
        return rounded >> 12;
    return (sint32)(0u - ((sint32)(0u - rounded) >> 12));
}

static sint32 camera_integrate_scalar(CAMERA_SCALAR_INTEGRATION *state)
{
    uint32 target, pos, step;
    sint32 acc, vel, limit, lower, rounded;
    FUNCTION_MARKER(0x8001A7AC, "SCUS_942.40");
    if (state->pos == state->target_pos)
    {
        if (state->vel == 0 && state->acc == 0)
            return 0;
    }
    target = (state->target_pos - state->pos) * state->rate[2];
    limit = state->rate[1];
    acc = target - state->vel;
    if (limit >= 0)
    {
        if (acc > limit)
            acc = limit;
        else
        {
            lower = 0u - limit;
            if (acc < lower)
                acc = lower;
        }
    }
    vel = state->vel + acc;
    if (vel > 0 && (sint32)target <= 0 || vel < 0 && (sint32)target >= 0)
        vel = 0;
    else if (vel > 0 && vel >= (sint32)target || vel < 0 && (sint32)target >= vel)
        vel = target;
    limit = state->rate[0];
    if (limit >= 0)
    {
        if (vel > limit)
            vel = limit;
        else
        {
            lower = 0u - limit;
            if (vel < lower)
                vel = lower;
        }
    }
    state->acc = vel - state->vel;
    state->vel = vel;
    if (vel < 0)
        rounded = vel - 4095u;
    else
        rounded = vel + 4095u;
    if (rounded < 0)
        step = 0u - ((sint32)(0u - rounded) >> 12);
    else
        step = rounded >> 12;
    pos = state->pos + step;
    state->pos = pos;
    return (sint32)pos;
}

static sint32 camera_integrate_planar(CAMERA_VECTOR_INTEGRATION *state)
{
    VEC3 delta, vel, step;
    CAMERA_SCALAR_INTEGRATION motion;
    uint32 dist_x, vel_x, acc_x, axis, rounded, pos_z;
    VEC3 n;
    FUNCTION_MARKER(0x8001A924, "SCUS_942.40");
    if (state->state.pos.u[0] == state->target.pos.u[0] && state->state.vel.u[0] == 0 && state->state.acc.u[0] == 0)
    {
        if (state->state.pos.u[2] == state->target.pos.u[2] && state->state.vel.u[2] == 0 && state->state.acc.u[2] == 0)
            return 0;
    }
    delta.u[0] = state->target.pos.u[0] - state->state.pos.u[0];
    delta.u[1] = 0;
    delta.u[2] = state->target.pos.u[2] - state->state.pos.u[2];
    if (delta.u[0] != 0 || delta.u[2] != 0)
    {
        n.v[0] = delta.u[0];
        n.v[1] = 0;
        n.v[2] = delta.u[2];
        GTEMath_VectorNormal(&n, &n);
        motion.pos = 0;
        dist_x = EGSMathFIXMul((sint32)delta.u[0], n.v[0]);
        motion.target_pos = dist_x + EGSMathFIXMul((sint32)delta.u[2], n.v[2]);
        vel_x = EGSMathFIXMul((sint32)state->state.vel.u[0], n.v[0]);
        motion.vel = vel_x + EGSMathFIXMul((sint32)state->state.vel.u[2], n.v[2]);
        acc_x = EGSMathFIXMul((sint32)state->state.acc.u[0], n.v[0]);
        motion.acc = acc_x + EGSMathFIXMul((sint32)state->state.acc.u[2], n.v[2]);
        motion.rate[0] = state->rate[0];
        motion.rate[1] = state->rate[1];
        motion.rate[2] = state->rate[2];
        camera_integrate_scalar(&motion);
        vel.u[0] = EGSMathFIXMul(n.v[0], (sint32)motion.vel);
        vel.u[1] = n.v[1];
        vel.u[2] = EGSMathFIXMul(n.v[2], (sint32)motion.vel);
    }
    else
    {
        vel.u[0] = 0;
        vel.u[1] = 0;
        vel.u[2] = 0;
    }
    state->state.acc.u[0] = vel.u[0] - state->state.vel.u[0];
    state->state.acc.u[1] = state->state.acc.u[1];
    state->state.acc.u[2] = vel.u[2] - state->state.vel.u[2];
    state->state.vel.u[1] = state->state.vel.u[1];
    state->state.vel.u[0] = vel.u[0];
    state->state.vel.u[2] = vel.u[2];
    for (axis = 0; axis < 3; ++axis)
    {
        rounded = (sint32)vel.u[axis] < 0 ? vel.u[axis] - 4095 : vel.u[axis] + 4095;
        if ((sint32)rounded < 0)
            step.u[axis] = 0u - ((sint32)(0 - rounded) >> 12);
        else
            step.u[axis] = (sint32)rounded >> 12;
    }
    state->state.pos.u[0] += step.u[0];
    state->state.pos.u[1] = state->state.pos.u[1];
    pos_z = state->state.pos.u[2] + step.u[2];
    state->state.pos.u[2] = pos_z;
    return (sint32)pos_z;
}

static sint32 camera_integrate_vector(CAMERA_VECTOR_INTEGRATION *state)
{
    uint32 axis, pos, target, prev_vel, dist_x, dist_y, vel_x, vel_y, acc_x, acc_y, next_pos;
    VEC3 delta, dir, vel;
    CAMERA_SCALAR_INTEGRATION motion;
    FUNCTION_MARKER(0x8001ABE4, "SCUS_942.40");
    for (axis = 0; axis < 3; ++axis)
    {
        if (state->state.pos.u[axis] != state->target.pos.u[axis])
            break;
        if (state->state.vel.u[axis] != 0)
            break;
        if (state->state.acc.u[axis] != 0)
            break;
    }
    if (axis == 3)
        return 0;
    for (axis = 0; axis < 3; ++axis)
    {
        target = state->target.pos.u[axis];
        pos = state->state.pos.u[axis];
        delta.v[axis] = target - pos;
    }
    if (delta.v[0] != 0 || delta.v[1] != 0 || delta.v[2] != 0)
    {
        dir.v[0] = delta.v[0];
        dir.v[1] = delta.v[1];
        dir.v[2] = delta.v[2];
        GTEMath_VectorNormal(&dir, &dir);
        motion.pos = 0;
        dist_x = EGSMathFIXMul(delta.v[0], dir.v[0]);
        dist_y = EGSMathFIXMul(delta.v[1], dir.v[1]);
        motion.target_pos = dist_x + dist_y + EGSMathFIXMul(delta.v[2], dir.v[2]);
        vel_x = EGSMathFIXMul((sint32)state->state.vel.u[0], dir.v[0]);
        vel_y = EGSMathFIXMul((sint32)state->state.vel.u[1], dir.v[1]);
        motion.vel = vel_x + vel_y + EGSMathFIXMul((sint32)state->state.vel.u[2], dir.v[2]);
        acc_x = EGSMathFIXMul((sint32)state->state.acc.u[0], dir.v[0]);
        acc_y = EGSMathFIXMul((sint32)state->state.acc.u[1], dir.v[1]);
        motion.acc = acc_x + acc_y + EGSMathFIXMul((sint32)state->state.acc.u[2], dir.v[2]);
        /* the reviewed scalar helper does not read words 4 and 5 */
        motion.rate[0] = state->rate[0];
        motion.rate[1] = state->rate[1];
        motion.rate[2] = state->rate[2];
        camera_integrate_scalar(&motion);
        vel.v[0] = EGSMathFIXMul(dir.v[0], (sint32)motion.vel);
        vel.v[1] = EGSMathFIXMul(dir.v[1], (sint32)motion.vel);
        vel.v[2] = EGSMathFIXMul(dir.v[2], (sint32)motion.vel);
    }
    else
    {
        vel.v[0] = 0;
        vel.v[1] = 0;
        vel.v[2] = 0;
    }
    for (axis = 0; axis < 3; ++axis)
    {
        prev_vel = state->state.vel.u[axis];
        state->state.acc.u[axis] = vel.v[axis] - prev_vel;
    }
    /* authorized repair: define the unproduced fourth vel word */
    state->state.vel.u[0] = vel.v[0];
    state->state.vel.u[1] = vel.v[1];
    state->state.vel.u[2] = vel.v[2];
    state->state.vel.u[3] = 0;
    for (axis = 0; axis < 3; ++axis)
    {
        vel.v[axis] = camera_motion_step(vel.v[axis]);
    }
    for (axis = 0; axis < 3; ++axis)
    {
        next_pos = state->state.pos.u[axis] + vel.v[axis];
        state->state.pos.u[axis] = next_pos;
    }
    return (sint32)next_pos;
}

static sint32 camera_channel_value_access(sint32 mode, CAMERA_CHANNEL *channel, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80018C6C, "SCUS_942.40");
    switch (mode)
    {
        case 0:
            return (uint8)camera_property_value_read((CAMERA_SOURCE){.vector = &channel->value}, 0, channel->format, request);
        case 1:
            return (uint8)camera_channel_store(channel, request);
        case 2:
            return (uint8)camera_channel_store_direction_only(channel, request);
        case 3:
            return (uint8)camera_channel_add(channel, request);
        default:
            return 0;
    }
}

static sint32 camera_channel_property_access(sint32 mode, CAMERA_CHANNEL *channel, sint32 property, CAMERA_PROPERTY *request)
{
    FUNCTION_MARKER(0x80018A70, "SCUS_942.40");
    VEC4 *source, *related;
    uint8 result;
    switch (property)
    {
        case 0:
            result = (uint8)camera_property_value_access(mode, &channel->input.pos, NULL, (sint32)channel->format, request);
            if (mode == 1)
            {
                channel->input.vel.u[0] = 0;
                channel->input.vel.u[1] = 0;
                channel->input.vel.u[2] = 0;
                channel->input.acc.u[0] = 0;
                channel->input.acc.u[1] = 0;
                channel->input.acc.u[2] = 0;
            }
            return result;
        case 1:
            return (uint8)camera_channel_value_access(mode, channel, request);
        case 2:
            source = &channel->bounds[0].min;
            related = &channel->bounds[1].min;
            break;
        case 3:
            source = &channel->bounds[0].max;
            related = &channel->bounds[1].max;
            break;
        case 4:
            source = &channel->rate[0].pos;
            related = &channel->rate[1].pos;
            break;
        case 5:
            source = &channel->rate[0].vel;
            related = &channel->rate[1].vel;
            break;
        case 6:
            source = &channel->rate[0].acc;
            related = &channel->rate[1].acc;
            break;
        case 7:
            return (uint8)camera_property_value_readonly((uint32)mode, &channel->axis_locked, 0, channel->format, request);
        default:
            return 0;
    }
    return (uint8)camera_property_value_access(mode, source, related, (sint32)channel->format, request);
}

static sint32 camera_channels_update(CAMERA *camera)
{
    FUNCTION_MARKER(0x80019F24, "SCUS_942.40");
    uint32 idx, count, grp, y, z, val;
    sint8 vector;
    for (idx = 0; idx < CAMERA_CHANNEL_COUNT; ++idx)
    {
        CAMERA_CHANNEL *channel = &camera->channels[idx];
        if (channel->enabled == 1)
        {
            vector = channel->format != 0;
            camera_motion_component_update(&channel->history, &channel->value, vector);
            camera_channel_integrate(channel);
            count = vector != 0 ? 3 : 1;
            for (grp = 0; grp < count; ++grp)
            {
                if (channel->axis_locked[grp])
                    channel->axis_locked[grp] = 0;
                else
                {
                    val = channel->committed.u[grp];
                    channel->value.u[grp] = val;
                }
            }
            for (grp = 0; grp < 2; ++grp)
            {
                const VEC4 *src = grp ? &channel->bounds[1].max : &channel->bounds[1].min;
                VEC4 *dst = grp ? &channel->bounds[0].max : &channel->bounds[0].min;
                y = src->u[1];
                z = src->u[2];
                dst->u[3] = src->u[3];
                dst->u[0] = src->u[0];
                dst->u[1] = y;
                dst->u[2] = z;
            }
            channel->rate[0] = channel->rate[1];
        }
    }
    return 1;
}

static sint32 camera_channel_integrate(CAMERA_CHANNEL *channel)
{
    FUNCTION_MARKER(0x8001A0A4, "SCUS_942.40");
    VEC4 *motion[9] = {&channel->input.pos, &channel->input.vel, &channel->input.acc, &channel->history.pos, &channel->history.vel, &channel->history.acc, &channel->rate[0].pos, &channel->rate[0].vel, &channel->rate[0].acc};
    VEC4 *vectors[6] = {&vector_motion.state.pos, &vector_motion.state.vel, &vector_motion.state.acc, &vector_motion.target.pos, &vector_motion.target.vel, &vector_motion.target.acc};
    uint32 *scalars[9] = {&scalar_motion.pos, &scalar_motion.vel, &scalar_motion.acc, &scalar_motion.target_pos, &scalar_motion.target_vel, &scalar_motion.target_acc, &scalar_motion.rate[0], &scalar_motion.rate[1], &scalar_motion.rate[2]};
    uint32 mode, grp, x, y, z, w, axis, start, end, idx, val, next;
    if (channel->enabled != 1)
        return 1;
    if (channel->format == 0)
    {
        start = 0;
        end = 1;
    }
    else
    {
        mode = channel->integration;
        if (mode == 0 || mode == 1)
        {
            for (grp = 0; grp < 6; ++grp)
            {
                const VEC4 *src = motion[grp];
                VEC4 *dst = vectors[grp];
                x = src->u[0];
                y = src->u[1];
                z = src->u[2];
                if (grp == 0)
                    w = src->u[3];
                dst->u[0] = x;
                dst->u[1] = y;
                dst->u[2] = z;
                if (grp != 0)
                    w = src->u[3];
                dst->u[3] = w;
            }
            for (idx = 6; idx < 9; ++idx)
            {
                val = motion[idx]->u[0];
                vector_motion.rate[idx - 6] = val;
            }
            if (mode == 0)
                camera_integrate_vector(&vector_motion);
            else
                camera_integrate_planar(&vector_motion);
            for (grp = 0; grp < 3; ++grp)
            {
                const VEC4 *src = vectors[grp];
                VEC4 *dst = motion[grp];
                x = src->u[0];
                y = src->u[1];
                z = src->u[2];
                if (grp == 0)
                    w = src->u[3];
                dst->u[0] = x;
                dst->u[1] = y;
                dst->u[2] = z;
                if (grp != 0)
                    w = src->u[3];
                dst->u[3] = w;
            }
            if (mode == 0)
                return 1;
            start = 1;
            end = 2;
        }
        else if (mode == 2)
        {
            start = 0;
            end = 3;
        }
        else
            return 0;
    }
    scalar_motion.pos = channel->input.pos.u[start];
    for (axis = start; axis < end; ++axis)
    {
        for (idx = 1; idx < 9; ++idx)
        {
            val = motion[idx]->u[axis];
            *scalars[idx] = val;
        }
        camera_integrate_scalar(&scalar_motion);
        val = scalar_motion.pos;
        if (axis + 1 < end)
            next = channel->input.pos.u[axis + 1];
        channel->input.pos.u[axis] = val;
        val = scalar_motion.vel;
        channel->input.vel.u[axis] = val;
        val = scalar_motion.acc;
        channel->input.acc.u[axis] = val;
        if (axis + 1 < end)
            scalar_motion.pos = next;
    }
    return 1;
}

static void camera_rotation_columns(const MATRIX *matrix, VEC3 columns[3])
{
    uint16 rot[9];
    const MATRIX *src = matrix ? matrix : &psx_identity_matrix;
    sint32 idx;
    for (idx = 0; idx < 9; ++idx)
    {
        rot[idx] = src->m[idx / 3][idx % 3];
    }
    rot[1] = (uint16)-rot[1];
    rot[5] = (uint16)-rot[5];
    rot[3] = (uint16)-rot[3];
    rot[7] = (uint16)-rot[7];
    columns[0].v[0] = (sint16)rot[0];
    columns[0].v[1] = (sint16)rot[3];
    columns[0].v[2] = (sint16)rot[6];
    columns[1].v[0] = (sint16)rot[1];
    columns[1].v[1] = (sint16)rot[4];
    columns[1].v[2] = (sint16)rot[7];
    columns[2].v[0] = (sint16)rot[2];
    columns[2].v[1] = (sint16)rot[5];
    columns[2].v[2] = (sint16)rot[8];
}

static sint32 camera_prepare_display(CAMERA *camera)
{
    VIEW *view;
    FRAME *frame;
    sint16 rot[3][3];
    VEC3 columns[3];
    FUNCTION_MARKER(0x8001B120, "SCUS_942.40");
    frame = camera->view->frame;
    camera_rotation_columns(&frame->world, columns);
    columns[0].v[0] = EGSMathFIXMul(columns[0].v[0], 27648);
    columns[0].v[1] = EGSMathFIXMul(columns[0].v[1], 27648);
    columns[0].v[2] = EGSMathFIXMul(columns[0].v[2], 27648);
    columns[1].v[0] = EGSMathFIXMul(columns[1].v[0], 27648);
    columns[1].v[1] = EGSMathFIXMul(columns[1].v[1], 27648);
    columns[1].v[2] = EGSMathFIXMul(columns[1].v[2], 27648);
    rot[0][0] = (sint16)(uint16)columns[0].v[0];
    rot[1][0] = (sint16)(uint16)columns[0].v[1];
    rot[2][0] = (sint16)(uint16)columns[0].v[2];
    rot[0][1] = (sint16)(uint16)columns[1].v[0];
    rot[1][1] = (sint16)(uint16)columns[1].v[1];
    rot[2][1] = (sint16)(uint16)columns[1].v[2];
    rot[0][2] = (sint16)(uint16)columns[2].v[0];
    rot[1][2] = (sint16)(uint16)columns[2].v[1];
    rot[2][2] = (sint16)(uint16)columns[2].v[2];
    frame_set_rotation_coefficients(frame, NULL, rot);
    view = camera->view;
    view->projection = (uint16)((sint32)(((uint64)((uint32)view->projection << 12) * 0x4BDA12F7) >> 32) >> 13);
    return 1;
}

static sint32 camera_motion_tick(CAMERA *camera)
{
    FUNCTION_MARKER(0x80019954, "SCUS_942.40");
    CAMERA_CALLBACK callback;
    /* native call frames replace the original scratchpad stack switches */
    camera_update_lead(camera);
    camera_update_watch(camera);
    callback = camera->desc->before_update;
    callback(camera);
    if (camera == &game_camera)
    {
        camera_render_step(camera);
    }
    camera_channels_update(camera);
    callback = camera->desc->after_update;
    callback(camera);
    return camera_capture_motion(camera);
}

static sint32 camera_capture_motion(CAMERA *camera)
{
    FUNCTION_MARKER(0x80019E18, "SCUS_942.40");
    VEC4 pos, angles;
    uint32 y;
    sint32 pitch, yaw, x, z, len;
    VEC3 up;
    uint32 xx, zz;
    pos.u[0] = camera_frame_matrix(camera->frame.reference)->t[0];
    y = camera_frame_matrix(camera->frame.reference)->t[1];
    pos.u[2] = camera_frame_matrix(camera->frame.reference)->t[2];
    pos.u[1] = 0 - y;
    /* authorized initialization of both unproduced fourth words */
    pos.u[3] = 0;
    camera_motion_component_update(&camera->frame.motion[0], &pos, 1);
    frame_get_local_z(camera_frame_matrix(camera->frame.reference), NULL, &camera->frame.orientation.xyz);
    x = camera->frame.orientation.u[0];
    xx = EGSMathFIXMul(x, x);
    z = camera->frame.orientation.u[2];
    zz = EGSMathFIXMul(z, z);
    len = SquareRoot12((sint32)(xx + zz));
    pitch = 0u - ratan2((sint32)camera->frame.orientation.u[1], len);
    yaw = ratan2(((sint32)camera->frame.orientation.u[0]), ((sint32)camera->frame.orientation.u[2]));
    angles.u[0] = pitch;
    angles.u[1] = yaw;
    angles.u[2] = 0;
    frame_get_local_y(camera_frame_matrix(camera->frame.reference), NULL, &up);
    if (up.v[1] < 0)
    {
        angles.u[0] = (pitch < 0 ? -2048 : 2048) - angles.u[0];
        angles.u[1] += yaw < 0 ? 2048 : (uint32)-2048;
    }
    angles.u[3] = 0;
    return camera_motion_component_update(&camera->frame.motion[1], &angles, 1);
}

uint32 CameraActivateAndDisplay(CAMERA *camera, uint8 mode)
{
    uint32 result;
    FUNCTION_MARKER(0x800183D4, "SCUS_942.40");
    result = (uint8)CameraActivate(camera, mode);
    if (result == 1)
        result = (uint8)CameraDisplay(camera, mode);
    return result;
}

CAMERA game_camera;
CAMERA sniper_camera;
PSX_RECT game_camera_rect = {0, 0, 384, 240};
PSX_RECT sniper_camera_rect = {192, 120, 0, 0};

const CAMERA_DESCRIPTOR game_camera_desc = {
    EGSDisplayFlushClearRegions,
    game_camera_update,
    game_camera_apply,
    {{0x00000001, 0x00000001, 0x00000001, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000001, 0x00000001, 0x00000002, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000001, 0x00000001, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000001, 0x00000001, 0x00000001, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000000, 0x00000002, 0x00000002, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000001, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000001, 0x00000002, 0x00000002, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000001, 0x00000002, 0x00000002, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000002, 0x00000000}, {0x00000001, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}}
};

const CAMERA_DESCRIPTOR sniper_camera_desc = {
    sniper_camera_setup,
    sniper_camera_update,
    sniper_camera_apply,
    {{0x00000000, 0x00000001, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000000, 0x00000001, 0x00000002, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000000, 0x00000001, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000000, 0x00000001, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000000, 0x00000002, 0x00000002, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000000, 0x00000002, 0x00000002, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000000, 0x00000002, 0x00000002, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}, {0x00000001, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}}
};

const CAMERA_DEFAULTS game_camera_defaults = {
    0x00000160,
    {{
         .pos = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
         .vel = {.u = {0x00006492, 0x00003249, 0x00006492, 0x00000000}},
         .acc = {.u = {0x00000555, 0x00000100, 0x00000555, 0x00000000}},
     }, {
         .pos = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
         .vel = {.u = {0x00006492, 0x00003249, 0x00006492, 0x00000000}},
         .acc = {.u = {0x00000555, 0x00000555, 0x00000555, 0x00000000}},
     }, {
         .pos = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
         .vel = {.u = {0x00006492, 0x00006492, 0x00006492, 0x00000000}},
         .acc = {.u = {0x00000555, 0x00000555, 0x00000555, 0x00000000}},
     }, {
         .pos = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
         .vel = {.u = {0x00006492, 0x00003249, 0x00006492, 0x00000000}},
         .acc = {.u = {0x00000555, 0x00000100, 0x00000555, 0x00000000}},
     }, {
         .pos = {.u = {0xFFFF5000, 0xFFFF5000, 0xFFFF5000, 0x00000000}},
         .vel = {.u = {0xFFFF49F5, 0xFFFF49F5, 0xFFFF49F5, 0x00000000}},
         .acc = {.u = {0x00001000, 0x00001000, 0x00001000, 0x00000000}},
     }, {
         .pos = {.u = {0xFFFE0000, 0x00000000, 0x00000000, 0x00000000}},
         .vel = {.u = {0xFFFE0000, 0x00000000, 0x00000000, 0x00000000}},
         .acc = {.u = {0x00001000, 0x00000000, 0x00000000, 0x00000000}},
     }, {
         .pos = {.u = {0xFFFF5000, 0xFFFF5000, 0xFFFF5000, 0x00000000}},
         .vel = {.u = {0xFFFF49F5, 0xFFFF49F5, 0xFFFF49F5, 0x00000000}},
         .acc = {.u = {0x00001000, 0x00001000, 0x00001000, 0x00000000}},
     }, {
         .pos = {.u = {0xFFFF5000, 0xFFFF5000, 0xFFFF5000, 0x00000000}},
         .vel = {.u = {0xFFFF49F5, 0xFFFF49F5, 0xFFFF49F5, 0x00000000}},
         .acc = {.u = {0x00001000, 0x00001000, 0x00001000, 0x00000000}},
     }, {
         .pos = {.u = {0x0002D82D, 0x00000000, 0x00000000, 0x00000000}},
         .vel = {.u = {0x0005B05B, 0x00000000, 0x00000000, 0x00000000}},
         .acc = {.u = {0x00000800, 0x00000000, 0x00000000, 0x00000000}},
     }}
};

const CAMERA_DEFAULTS sniper_camera_defaults = {
    0x00000000,
    {{
         .pos = {.u = {0x000A0000, 0x000A0000, 0x000A0000, 0x00000000}},
         .vel = {.u = {0x00003320, 0x00001980, 0x00003320, 0x00000000}},
         .acc = {.u = {0x00000400, 0x00000100, 0x00000400, 0x00000000}},
     }, {
         .pos = {.u = {0x000A0000, 0x000A0000, 0x000A0000, 0x00000000}},
         .vel = {.u = {0x00003320, 0x00003320, 0x00003320, 0x00000000}},
         .acc = {.u = {0x00000100, 0x00000100, 0x00000100, 0x00000000}},
     }, {
         .pos = {.u = {0x000A0000, 0x000A0000, 0x000A0000, 0x00000000}},
         .vel = {.u = {0x00003320, 0x00003320, 0x00003320, 0x00000000}},
         .acc = {.u = {0x00000100, 0x00000100, 0x00000100, 0x00000000}},
     }, {
         .pos = {.u = {0x000A0000, 0x000A0000, 0x000A0000, 0x00000000}},
         .vel = {.u = {0x00003320, 0x00001980, 0x00003320, 0x00000000}},
         .acc = {.u = {0x00000400, 0x00000100, 0x00000400, 0x00000000}},
     }, {
         .pos = {.u = {0x01000000, 0x01000000, 0x01000000, 0x00000000}},
         .vel = {.u = {0x00002466, 0x00002466, 0x00002466, 0x00000000}},
         .acc = {.u = {0x00000200, 0x00000200, 0x00000200, 0x00000000}},
     }, {
         .pos = {.u = {0x000A0000, 0x00000000, 0x00000000, 0x00000000}},
         .vel = {.u = {0x00009980, 0x00000000, 0x00000000, 0x00000000}},
         .acc = {.u = {0x00000400, 0x00000000, 0x00000000, 0x00000000}},
     }, {
         .pos = {.u = {0x01000000, 0x01000000, 0x01000000, 0x00000000}},
         .vel = {.u = {0x0000122D, 0x0000122D, 0x0000122D, 0x00000000}},
         .acc = {.u = {0x00000100, 0x00000100, 0x00000100, 0x00000000}},
     }, {
         .pos = {.u = {0xFFFF5000, 0xFFFF5000, 0xFFFF5000, 0x00000000}},
         .vel = {.u = {0xFFFF49F5, 0xFFFF49F5, 0xFFFF49F5, 0x00000000}},
         .acc = {.u = {0x00001000, 0x00001000, 0x00001000, 0x00000000}},
     }, {
         .pos = {.u = {0x0002D82D, 0x00000000, 0x00000000, 0x00000000}},
         .vel = {.u = {0x0005B05B, 0x00000000, 0x00000000, 0x00000000}},
         .acc = {.u = {0x00000800, 0x00000000, 0x00000000, 0x00000000}},
     }}
};

static uint32 EGSDisplayFlushClearRegions(CAMERA *unused)
{
    FUNCTION_MARKER(0x8001D5A4, "SCUS_942.40");
    return 1;
}

static uint32 sniper_camera_setup(CAMERA *unused)
{
    FUNCTION_MARKER(0x80030CB8, "SCUS_942.40");
    return 1;
}

static uint32 sniper_camera_update(CAMERA *unused)
{
    FUNCTION_MARKER(0x80030CC0, "SCUS_942.40");
    return 1;
}

static uint32 game_camera_update(CAMERA *unused)
{
    CAMERA *camera;
    uint32 idx, pass;
    VEC4 rates;
    uint32 planar[4], vertical[4], spatial[4];
    VEC4 pos;
    FUNCTION_MARKER(0x8001EE00, "SCUS_942.40");
    camera_render_begin(&game_camera, camera_control.cut);
    if (camera_control.cut == 1)
    {
        hd_reset();
        camera_update_sequence();
    }
    else
    {
        camera_update_angles();
        camera_noop_update();
        camera_update_motion();
        camera_update_position();
        /* authorized repair: define the original unproduced fourth input */
        pos.u[3] = 0;
        camera_offset_position(&pos);
        camera_update_collision();
    }
    if ((uint32)camera_control.action == 7 && (uint32)camera_control.mode == 0)
    {
        rates.u[0] = 0xFFFFFFFF;
        rates.u[1] = 0x00000000;
        rates.u[2] = 0xFFFFFFFF;
        rates.u[3] = 0x00000000;
        planar[0] = 0x00000001;
        planar[1] = 0x00000000;
        planar[2] = 0x00000001;
        planar[3] = 0x00000000;
        camera = &game_camera;
        vertical[0] = 0x00000000;
        vertical[1] = 0x00000001;
        vertical[2] = 0x00000000;
        vertical[3] = 0x00000000;
        for (pass = 0; pass < 2; ++pass)
        {
            if (pass != 0)
                camera = &game_camera;
            for (idx = 0; idx < 4; ++idx)
            {
                camera->property.value.u[idx] = rates.u[idx];
            }
            camera = &game_camera;
            for (idx = 0; idx < 4; ++idx)
            {
                camera->property.axis_enabled[idx] = planar[idx];
            }
            game_camera.property.copy_related = 0;
            CameraAccessMoveInfo(&game_camera, 1, pass == 0 ? 0 : 3, 5);
        }
        spatial[0] = 0x00000001;
        spatial[1] = 0x00000001;
        spatial[2] = 0x00000001;
        spatial[3] = 0x00000000;
        camera = &game_camera;
        /* authorized repair: the original local fourth word has no producer */
        rates.u[3] = 0;
        rates.u[0] = rates.u[1] = rates.u[2] = 0xFFFFFFFF;
        for (idx = 0; idx < 4; ++idx)
        {
            camera->property.value.u[idx] = rates.u[idx];
        }
        camera = &game_camera;
        for (idx = 0; idx < 4; ++idx)
        {
            camera->property.axis_enabled[idx] = spatial[idx];
        }
        game_camera.property.copy_related = 0;
        CameraAccessMoveInfo(&game_camera, 1, 2, 5);
        for (pass = 0; pass < 2; ++pass)
        {
            camera = &game_camera;
            rates.u[3] = 0;
            rates.u[0] = 0;
            rates.u[1] = pass == 0 ? 1630208 : 0xFFFFFFFF;
            rates.u[2] = 0;
            for (idx = 0; idx < 4; ++idx)
            {
                camera->property.value.u[idx] = rates.u[idx];
            }
            camera = &game_camera;
            for (idx = 0; idx < 4; ++idx)
            {
                camera->property.axis_enabled[idx] = vertical[idx];
            }
            game_camera.property.copy_related = 0;
            CameraAccessMoveInfo(&game_camera, 1, 6, pass == 0 ? 4 : 5);
        }
    }
    camera_control.cut = (uint8)0;
    return 1;
}

static uint32 game_camera_apply(CAMERA *camera)
{
    FRAME *frame;
    uint32 base_x, base_y, base_z;
    uint32 target_x, target_y, target_z;
    VEC3 pos, delta;
    uint32 vector, proj;
    FUNCTION_MARKER(0x8001FB0C, "SCUS_942.40");
    if (camera->channels[8].format)
    {
        proj = camera->channels[8].input.pos.u[0];
        /* retain reads without the original saved-register overwrite */
        (void)camera->channels[8].input.pos.u[1];
        (void)camera->channels[8].input.pos.u[2];
        (void)camera->channels[8].input.pos.u[3];
    }
    else
        proj = camera->channels[8].input.pos.u[0];
    view_set_projection(camera->view, proj);
    vector = camera->channels[0].format;
    frame = camera->view->frame;
    base_x = camera->channels[0].input.pos.u[0];
    if (vector)
    {
        base_y = camera->channels[0].input.pos.u[1];
        base_z = camera->channels[0].input.pos.u[2];
        (void)camera->channels[0].input.pos.u[3];
    }
    pos.u[0] = camera->channels[3].input.pos.u[0];
    if (camera->channels[3].format)
    {
        pos.u[1] = camera->channels[3].input.pos.u[1];
        pos.u[2] = camera->channels[3].input.pos.u[2];
        (void)camera->channels[3].input.pos.u[3];
    }
    else
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001FB0C: model position requires a vector record\n"));
        abort();
    }
    frame_set_position(frame, NULL, &pos);
    target_x = camera->channels[2].input.pos.u[0];
    if (camera->channels[2].format)
    {
        target_y = camera->channels[2].input.pos.u[1];
        target_z = camera->channels[2].input.pos.u[2];
        (void)camera->channels[2].input.pos.u[3];
    }
    else
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001FB0C: target requires a vector record\n"));
        abort();
    }
    delta.u[0] = target_x - base_x;
    if (!vector)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001FB0C: base position requires a vector record\n"));
        abort();
    }
    delta.u[1] = target_y - base_y;
    delta.u[2] = target_z - base_z;
    frame_set_orientation(frame, NULL, &delta, 0);
    camera_shakes_update();
    camera_scrim_update();
    return 1;
}

static uint32 sniper_camera_apply(CAMERA *camera)
{
    FUNCTION_MARKER(0x80030CC8, "SCUS_942.40");
    uint32 proj = camera->channels[8].input.pos.u[0];
    if (camera->channels[8].format)
    {
        /* retain the original four-word source observation */
        (void)camera->channels[8].input.pos.u[1];
        (void)camera->channels[8].input.pos.u[2];
        (void)camera->channels[8].input.pos.u[3];
    }
    view_set_projection(camera->view, (sint32)proj);
    CameraAccessFrameInfo(camera, 0, 0, 9);
    CAMERA_FRAME_REFERENCE binding = camera->property.reference;
    if (binding.matrix || binding.frame)
    {
        FRAME *frame = camera->view->frame;
        frame->world = *camera_frame_matrix(binding);
        frame->node = binding.frame ? binding.frame->node : NULL;
    }
    return 1;
}

static uint32 camera_sequence_snapshot(const CAMERA_CHANNEL *channel, VEC4 *pos)
{
    uint32 vector = channel->format;
    pos->u[0] = channel->value.u[0];
    if (vector)
    {
        pos->u[1] = channel->value.u[1];
        pos->u[2] = channel->value.u[2];
        pos->u[3] = channel->value.u[3];
    }
    return vector;
}

static void camera_sequence_publish(const VEC4 *pos, uint32 vector, uint32 stage)
{
    CAMERA *camera = &game_camera;
    if (!vector)
    {
        /* authorized repair: scalar record leaves required vector words unwritten */
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001E8A4: stage %u requires a vector record\n", stage));
        abort();
    }
    camera->property.value.u[0] = pos->u[0];
    camera->property.value.u[1] = pos->u[1];
    camera->property.value.u[2] = pos->u[2];
    camera->property.value.u[3] = pos->u[3];
}

static void camera_sequence_enable_axes(void)
{
    CAMERA *camera = &game_camera;
    camera->property.axis_enabled[0] = 1;
    camera->property.axis_enabled[1] = 1;
    camera->property.axis_enabled[2] = 1;
    /* authorized repair: clear the unproduced fourth word at the related-copy flag */
    camera->property.copy_related = 0;
}

static void camera_interpolation_vector_required(uint32 vector, uint32 property)
{
    if (!vector)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001D9A4: scalar camera property %03X used as vector\n", property));
        abort();
    }
}

static sint32 camera_update_angles(void)
{
    FUNCTION_MARKER(0x8001D9A4, "SCUS_942.40");
    VEC4 angles, dir;
    float render_angles[3] = {0}, render_desired[2] = {0};
    uint8 render_direction = 0;
    uint32 mask[4];
    VEC4 target, origin, desired, cur;
    VEC3 error;
    CAMERA *camera;
    CAMERA_FRAME_REFERENCE lead, watch;
    uint32 death, vector, proj;
    GAME_OBJECT *actor, *other;
    uint32 idx, step;
    sint32 pitch, yaw_limit, pitch_upper, pitch_lower;
    uint8 cut;
    int disable_limit;
    for (idx = 0; idx < 4; ++idx)
    {
        angles.u[idx] = 0;
    }
    for (idx = 0; idx < 4; ++idx)
    {
        mask[idx] = 0;
    }
    CameraAccessFrameInfo(&game_camera, 0, 1, 0);
    camera = &game_camera;
    lead = camera->property.reference;
    CameraAccessFrameInfo(camera, 0, 2, 0);
    camera = &game_camera;
    watch = camera->property.reference;
    if (!watch.matrix && !watch.frame)
    {
        death = camera_control.death_mode;
        if (death != 3 && death != 9)
            return 1;
        vector = camera->channels[6].format;
        angles.u[0] = camera->channels[6].value.u[0];
        if (vector)
        {
            angles.u[1] = camera->channels[6].value.u[1];
            angles.u[2] = camera->channels[6].value.u[2];
            angles.u[3] = camera->channels[6].value.u[3];
        }
        if (death == 9)
        {
            angles.u[1] += 34;
            camera = &game_camera;
            if (camera->channels[7].format)
            {
                (void)camera->channels[7].input.pos.u[1];
                (void)camera->channels[7].input.pos.u[2];
                (void)camera->channels[7].input.pos.u[3];
            }
            angles.u[0] = camera->channels[7].input.pos.u[0];
        }
        goto publish;
    }
    if ((uint8)GameCameraCheckAction(0) && (uint32)camera_control.action == 5)
        goto heading;
    if (!camera_control.mode)
        goto configured_angles;
    if (camera_control.death_mode == 3 || camera_control.death_mode == 1)
        goto configured_angles;
    if (lead.matrix == watch.matrix && lead.frame == watch.frame)
        goto heading;
    CameraAccessFrameInfo(&game_camera, 0, 2, 1);
    camera = &game_camera;
    cut = camera_control.cut;
    for (idx = 0; idx < 4; ++idx)
    {
        target.u[idx] = camera->property.value.u[idx];
    }
    if (cut)
    {
        CameraAccessFrameInfo(&game_camera, 0, 1, 1);
        camera = &game_camera;
        for (idx = 0; idx < 4; ++idx)
        {
            origin.u[idx] = camera->property.value.u[idx];
        }
    }
    else
    {
        camera = &game_camera;
        vector = camera->channels[3].format;
        origin.u[0] = camera->channels[3].value.u[0];
        // reject unproduced interpolation coordinates
        camera_interpolation_vector_required(vector, 0x580);
        origin.u[1] = camera->channels[3].value.u[1];
        origin.u[2] = camera->channels[3].value.u[2];
        origin.u[3] = camera->channels[3].value.u[3];
    }
    dir.u[0] = target.u[0] - origin.u[0];
    dir.u[2] = target.u[2] - origin.u[2];
    dir.u[1] = target.u[1] - origin.u[1];
    angles.u[1] = ratan2((sint32)dir.u[0], (sint32)dir.u[2]);
    EGSGeometryINT_VectorGetAngleFromXZPlane(&dir.xyz, &pitch);
    angles.u[0] = pitch;
    VECTORF render_target = camera_render_point(&game_camera.watch, &target);
    VECTORF render_origin = cut ? camera_render_point(&game_camera.lead, &origin) : (VECTORF){origin.v[0] + camera_render.pos[3][0] - (float)game_camera.channels[3].input.pos.v[0], origin.v[1] + camera_render.pos[3][1] - (float)game_camera.channels[3].input.pos.v[1], origin.v[2] + camera_render.pos[3][2] - (float)game_camera.channels[3].input.pos.v[2]};
    float dx = render_target.vx - render_origin.vx, dy = render_target.vy - render_origin.vy, dz = render_target.vz - render_origin.vz;
    render_angles[0] = -atan2f(dy, sqrtf(dx * dx + dz * dz)) * (2048.0f / 3.14159265358979323846f);
    render_angles[1] = atan2f(dx, dz) * (2048.0f / 3.14159265358979323846f);
    render_direction = 1;
    camera = &game_camera;
    angles.u[2] = 0;
    vector = camera->channels[6].format;
    desired.u[0] = camera->channels[6].value.u[0];
    camera_interpolation_vector_required(vector, 0x94C);
    desired.u[1] = camera->channels[6].value.u[1];
    desired.u[2] = camera->channels[6].value.u[2];
    desired.u[3] = camera->channels[6].value.u[3];
    camera = &game_camera;
    vector = camera->channels[6].format;
    cur.u[0] = camera->channels[6].input.pos.u[0];
    camera_interpolation_vector_required(vector, 0x94C);
    cur.u[1] = camera->channels[6].input.pos.u[1];
    cur.u[2] = camera->channels[6].input.pos.u[2];
    cur.u[3] = camera->channels[6].input.pos.u[3];
    for (uint32 axis = 0; axis < 2; ++axis)
    {
        float current = camera_render_value(6, axis);
        render_desired[axis] = current + camera_render_wrap((float)desired.v[axis] - current) / 256.0f;
    }
    for (idx = 0; idx < 3; ++idx)
    {
        step = (sint32)(desired.u[idx] - cur.u[idx]) / 256;
        desired.u[idx] = cur.u[idx] + step;
    }
    for (idx = 0; idx < 3; ++idx)
    {
        error.u[idx] = angles.u[idx] - desired.u[idx];
        if ((sint32)error.u[idx] >= 2049)
            error.u[idx] -= 4096;
        else if ((sint32)error.u[idx] < -2048)
            error.u[idx] += 4096;
    }
    camera = &game_camera;
    proj = camera->channels[8].input.pos.u[0];
    if (camera->channels[8].format)
    {
        // keep the lens reads without overwriting saved registers
        (void)camera->channels[8].input.pos.u[1];
        (void)camera->channels[8].input.pos.u[2];
        (void)camera->channels[8].input.pos.u[3];
    }
    yaw_limit = 0;
    if ((uint32)camera_control.mode == 12)
        yaw_limit = (sint32)(proj * 7) / 50;
    else if ((uint32)camera_control.mode == 2 || (uint32)camera_control.mode == 5)
    {
        disable_limit = 0;
        actor = camera_control.subject[0];
        if (actor)
        {
            if (actor->target && actor->target->target_identity >= 0 && actor->target->flags & 2)
            {
                other = camera_control.subject[1];
                if (other && other->runtime_flags[2] == 2)
                    disable_limit = !(other->target->flags & 0x20);
            }
        }
        if (!disable_limit)
            yaw_limit = (sint32)(proj * 3) / 8;
    }
    if ((sint32)error.u[1] < yaw_limit)
    {
        if ((sint32)(0 - (uint32)yaw_limit) < (sint32)error.u[1])
            angles.u[1] = desired.u[1];
        else
            angles.u[1] = desired.u[1] + error.u[1] + yaw_limit;
    }
    else
        angles.u[1] = desired.u[1] + error.u[1] - yaw_limit;
    if ((uint32)camera_control.mode - 11 < 2)
    {
        pitch_upper = 0;
        pitch_lower = 0;
    }
    else if ((uint32)camera_control.mode == 5)
    {
        pitch_upper = (sint32)proj / 4;
        pitch_lower = (sint32)(0 - proj) / 4;
    }
    else
    {
        pitch_upper = (sint32)((0 - proj) * 3) / 64;
        pitch_lower = (sint32)(0 - proj) / 8;
    }
    if ((sint32)error.u[0] < pitch_upper)
    {
        if (pitch_lower < (sint32)error.u[0])
            angles.u[0] = desired.u[0];
        else
            angles.u[0] = desired.u[0] + error.u[0] - pitch_lower;
    }
    else
        angles.u[0] = desired.u[0] + error.u[0] - pitch_upper;
    for (uint32 axis = 0; axis < 2; ++axis)
    {
        float wanted = render_desired[axis];
        float error = camera_render_wrap(render_angles[axis] - wanted);
        float lens = camera_render_value(8, 0);
        float yaw_band = camera_control.mode == 12 ? lens * (7.0f / 50.0f) : yaw_limit ? lens * (3.0f / 8.0f) : 0.0f;
        float pitch_min = (uint32)camera_control.mode - 11 < 2 ? 0.0f : camera_control.mode == 5 ? -lens * 0.25f : -lens * 0.125f;
        float pitch_max = (uint32)camera_control.mode - 11 < 2 ? 0.0f : camera_control.mode == 5 ? lens * 0.25f : -lens * (3.0f / 64.0f);
        float lower = axis ? -yaw_band : pitch_min;
        float upper = axis ? yaw_band : pitch_max;
        render_angles[axis] = wanted + error - fminf(upper, fmaxf(lower, error));
    }
    goto publish;
configured_angles:
    camera = &game_camera;
    vector = camera->channels[6].format;
    angles.u[0] = camera->channels[6].value.u[0];
    if (vector)
    {
        angles.u[1] = camera->channels[6].value.u[1];
        angles.u[2] = camera->channels[6].value.u[2];
        angles.u[3] = camera->channels[6].value.u[3];
    }
    goto adjust;
heading:
    CameraAccessFrameInfo(&game_camera, 0, 1, 7);
    camera = &game_camera;
    for (idx = 0; idx < 4; ++idx)
    {
        dir.u[idx] = camera->property.value.u[idx];
    }
    angles.u[1] = ratan2((sint32)dir.u[0], (sint32)dir.u[2]);
    EGSGeometryINT_VectorGetAngleFromXZPlane(&dir.xyz, &pitch);
    angles.u[0] = pitch;
    angles.u[2] = 0;
    const MATRIX *heading_matrix = camera_frame_matrix(lead);
    render_angles[1] = atan2f((float)heading_matrix->m[0][2], (float)heading_matrix->m[2][2]) * (2048.0f / 3.14159265358979323846f);
    render_angles[0] = camera_render_value(7, 0);
    render_direction = 1;
adjust:
    camera_adjust_angles(&angles);
publish:
    if (render_direction)
    {
        camera_render.target[6][0] = render_angles[0];
        camera_render.target[6][1] = render_angles[1];
        camera_render.target[6][2] = (float)angles.v[2];
        camera_render.precise |= 1u << 6;
    }
    mask[0] = 1;
    mask[1] = 1;
    mask[2] = 0;
    camera = &game_camera;
    for (idx = 0; idx < 4; ++idx)
    {
        camera->property.value.u[idx] = angles.u[idx];
    }
    camera = &game_camera;
    for (idx = 0; idx < 4; ++idx)
    {
        camera->property.axis_enabled[idx] = mask[idx];
    }
    camera = &game_camera;
    camera->property.copy_related = 0;
    CameraAccessMoveInfo(&game_camera, 1, 6, 1);
    return 1;
}

static sint32 camera_update_sequence(void)
{
    CAMERA *camera;
    uint32 vector, distance, proj;
    VEC4 pos, offset;
    FUNCTION_MARKER(0x8001E8A4, "SCUS_942.40");
    camera = &game_camera;
    distance = camera->channels[5].value.u[0];
    if (camera->channels[5].format)
    {
        /* retain reads without overwriting saved native registers */
        (void)camera->channels[5].value.u[1];
        (void)camera->channels[5].value.u[2];
        (void)camera->channels[5].value.u[3];
    }
    camera = &game_camera;
    camera->property.value.u[0] = distance;
    CameraAccessMoveInfo(camera, 1, 5, 0);
    vector = camera_sequence_snapshot(&game_camera.channels[7], &pos);
    camera_sequence_publish(&pos, vector, 7);
    camera_sequence_enable_axes();
    CameraAccessMoveInfo(&game_camera, 1, 7, 0);
    camera_update_angles();
    vector = camera_sequence_snapshot(&game_camera.channels[6], &pos);
    camera_sequence_publish(&pos, vector, 6);
    camera_sequence_enable_axes();
    CameraAccessMoveInfo(&game_camera, 1, 6, 0);
    camera_noop_update();
    vector = camera_sequence_snapshot(&game_camera.channels[1], &pos);
    camera_sequence_publish(&pos, vector, 1);
    camera_sequence_enable_axes();
    CameraAccessMoveInfo(&game_camera, 1, 1, 0);
    camera_update_motion();
    camera_update_position();
    vector = camera_sequence_snapshot(&game_camera.channels[0], &pos);
    camera_sequence_publish(&pos, vector, 0);
    camera_sequence_enable_axes();
    CameraAccessMoveInfo(&game_camera, 1, 0, 0);
    /* authorized repair: the original private fourth input has no producer */
    offset.u[3] = 0;
    camera_offset_position(&offset);
    camera_sequence_publish(&offset, 1, 2);
    camera_sequence_enable_axes();
    camera = &game_camera;
    camera->property.copy_related = 0;
    CameraAccessMoveInfo(&game_camera, 1, 2, 1);
    camera_sequence_publish(&offset, 1, 2);
    camera_sequence_enable_axes();
    CameraAccessMoveInfo(&game_camera, 1, 2, 0);
    camera_update_collision();
    vector = camera_sequence_snapshot(&game_camera.channels[3], &pos);
    camera_sequence_publish(&pos, vector, 3);
    camera_sequence_enable_axes();
    CameraAccessMoveInfo(&game_camera, 1, 3, 0);
    camera = &game_camera;
    proj = camera->channels[8].value.u[0];
    if (camera->channels[8].format)
    {
        /* retain reads without overwriting saved registers or the caller frame */
        (void)camera->channels[8].value.u[1];
        (void)camera->channels[8].value.u[2];
        (void)camera->channels[8].value.u[3];
    }
    camera = &game_camera;
    camera->property.value.u[0] = proj;
    return CameraAccessMoveInfo(camera, 1, 8, 0);
}

static sint32 camera_offset_position(VEC4 *pos)
{
    FUNCTION_MARKER(0x8001E710, "SCUS_942.40");
    CAMERA *camera = &game_camera;
    uint32 mask[4];
    VEC3 angles, base;
    VEC4 snapshot;
    VEC3 offset = {
        .v = {0, 0, 704}
    };
    uint32 vector, idx;
    mask[0] = 1;
    mask[1] = 1;
    mask[2] = 1;
    mask[3] = 0;
    vector = camera->channels[6].format;
    angles.u[0] = camera->channels[6].input.pos.u[0];
    if (vector)
    {
        angles.u[1] = camera->channels[6].input.pos.u[1];
        angles.u[2] = camera->channels[6].input.pos.u[2];
        (void)camera->channels[6].input.pos.u[3];
    }
    else
    {
        /* authorized repair: scalar rotation leaves y and z unproduced */
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001E710: camera rotation requires a vector record\n"));
        abort();
    }
    EGSGeometry_VectorRotateYXZ(&offset, &angles, &offset);
    camera = &game_camera;
    vector = camera->channels[0].format;
    base.u[0] = camera->channels[0].value.u[0];
    if (vector)
    {
        base.u[1] = camera->channels[0].value.u[1];
        base.u[2] = camera->channels[0].value.u[2];
        (void)camera->channels[0].value.u[3];
    }
    else
    {
        /* authorized repair: scalar position leaves y and z unproduced */
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001E710: camera position requires a vector record\n"));
        abort();
    }
    pos->u[0] = base.u[0] + offset.v[0];
    pos->u[1] = base.u[1] + offset.v[1];
    camera = &game_camera;
    pos->u[2] = base.u[2] + offset.v[2];
    for (idx = 0; idx < 4; ++idx)
    {
        snapshot.u[idx] = pos->u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        camera->property.value.u[idx] = snapshot.u[idx];
    }
    camera = &game_camera;
    for (idx = 0; idx < 4; ++idx)
    {
        camera->property.axis_enabled[idx] = mask[idx];
    }
    game_camera.property.copy_related = 0;
    camera_render_offset();
    CameraAccessMoveInfo(&game_camera, 1, 2, 1);
    return 1;
}

static sint32 camera_adjust_angles(VEC4 *angles)
{
    FUNCTION_MARKER(0x8001D924, "SCUS_942.40");
    CAMERA *camera;
    uint32 pitch;
    camera = &game_camera;
    (void)angles->u[0];
    (void)angles->u[1];
    (void)angles->u[2];
    (void)angles->u[3];
    pitch = camera->channels[7].input.pos.u[0];
    if (camera->channels[7].format)
    {
        (void)camera->channels[7].input.pos.u[1];
        (void)camera->channels[7].input.pos.u[2];
        (void)camera->channels[7].input.pos.u[3];
    }
    angles->u[0] = pitch;
    return (sint32)pitch;
}

static sint32 camera_update_position(void)
{
    MATRIX matrix;
    CAMERA *camera;
    uint32 idx, mask[4];
    uint32 pitch, yaw, roll, distance, vector;
    VEC3 offset;
    VEC4 pos, base, cur;
    SVECTOR angles;
    VEC3S forward;
    VEC3 delta;
    sint32 len;
    FUNCTION_MARKER(0x8001E350, "SCUS_942.40");
    camera = &game_camera;
    for (idx = 0; idx < 4; ++idx)
    {
        mask[idx] = 0;
    }
    pitch = camera->channels[6].input.pos.u[0];
    if (camera->channels[6].format)
    {
        yaw = camera->channels[6].input.pos.u[1];
        roll = camera->channels[6].input.pos.u[2];
        camera->channels[6].input.pos.u[3];
    }
    else
    {
        /* authorized repair: scalar rotation does not produce y and z */
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001E350: camera rotation requires a vector record\n"));
        abort();
    }
    angles.vx = (sint16)(0 - pitch);
    angles.vy = (sint16)yaw;
    angles.vz = (sint16)(0 - roll);
    RotMatrixYXZ(&angles, &matrix);
    forward.v[0] = matrix.m[0][2];
    camera = &game_camera;
    matrix.m[0][1] = (sint16)(0 - (uint32)(uint16)matrix.m[0][1]);
    matrix.m[1][2] = (sint16)(0 - (uint32)(uint16)matrix.m[1][2]);
    matrix.m[1][0] = (sint16)(0 - (uint32)(uint16)matrix.m[1][0]);
    matrix.m[2][1] = (sint16)(0 - (uint32)(uint16)matrix.m[2][1]);
    forward.v[1] = matrix.m[1][2];
    forward.v[2] = matrix.m[2][2];
    distance = camera->channels[5].input.pos.u[0];
    if (camera->channels[5].format)
    {
        /* retain guest reads without the original saved-register overwrite */
        (void)camera->channels[5].input.pos.u[1];
        (void)camera->channels[5].input.pos.u[2];
        (void)camera->channels[5].input.pos.u[3];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        offset.u[idx] = EGSMathFIXMul(forward.v[idx], (sint32)distance);
    }
    CameraAccessFrameInfo(&game_camera, 0, 1, 1);
    camera = &game_camera;
    for (idx = 0; idx < 4; ++idx)
    {
        cur.u[idx] = camera->property.value.u[idx];
    }
    uint32 dy = camera_control.motion.u[1];
    uint32 dz = camera_control.motion.u[2];
    pos.u[0] = cur.u[0] + camera_control.motion.u[0] - offset.u[0];
    pos.u[1] = cur.u[1] + dy - offset.u[1];
    pos.u[2] = cur.u[2] + dz - offset.u[2];
    /* authorized repair: define the otherwise unproduced fourth word */
    pos.u[3] = 0;
    if ((uint32)camera_control.mode == 1)
    {
        camera = &game_camera;
        vector = camera->channels[0].format;
        /* scalar base reuses produced rotation words in the original */
        base.u[0] = camera->channels[0].value.u[0];
        if (vector)
        {
            base.u[1] = camera->channels[0].value.u[1];
            base.u[2] = camera->channels[0].value.u[2];
            base.u[3] = camera->channels[0].value.u[3];
        }
        else
        {
            uint32 packed[4];
            memcpy(packed, &matrix, sizeof(packed));
            base.u[1] = packed[1];
            base.u[2] = packed[2];
            base.u[3] = packed[3];
        }
        for (idx = 0; idx < 3; ++idx)
        {
            delta.u[idx] = base.u[idx] - pos.u[idx];
        }
        EGSMath_VectorModulus(&delta, &len);
        if (len < 17)
        {
            for (idx = 0; idx < 4; ++idx)
            {
                pos.u[idx] = base.u[idx];
            }
        }
        else
        {
            VEC3 n;
            for (idx = 0; idx < 3; ++idx)
            {
                n.v[idx] = delta.u[idx];
            }
            GTEMath_VectorNormal(&n, &n);
            for (idx = 0; idx < 3; ++idx)
            {
                delta.u[idx] = EGSMathFIXMul(n.v[idx], 16);
            }
            for (idx = 0; idx < 3; ++idx)
            {
                pos.u[idx] += delta.u[idx];
            }
        }
    }
    camera_render_position(&cur);
    camera = &game_camera;
    mask[0] = mask[1] = mask[2] = 1;
    for (idx = 0; idx < 4; ++idx)
    {
        camera->property.value.u[idx] = pos.u[idx];
    }
    camera = &game_camera;
    for (idx = 0; idx < 4; ++idx)
    {
        camera->property.axis_enabled[idx] = mask[idx];
    }
    game_camera.property.copy_related = 0;
    CameraAccessMoveInfo(&game_camera, 1, 0, 1);
    return 1;
}

static sint32 camera_update_motion(void)
{
    CAMERA *camera;
    uint32 vector;
    VEC3 input;
    FUNCTION_MARKER(0x8001B51C, "SCUS_942.40");
    camera = &game_camera;
    vector = camera->channels[1].format;
    input.u[0] = camera->channels[1].input.pos.u[0];
    /* sf-camera-scalar-form-vector-use repair */
    if (!vector)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: 8001B51C requires vector-form camera motion\n"));
        abort();
    }
    input.u[1] = camera->channels[1].input.pos.u[1];
    input.u[2] = camera->channels[1].input.pos.u[2];
    (void)camera->channels[1].input.pos.u[3];
    return camera_move_vector(&input, &camera_control.motion);
}

static sint32 camera_update_collision(void)
{
    FUNCTION_MARKER(0x80020258, "SCUS_942.40");
    CAMERA *camera = &game_camera;
    VEC4 pos;
    uint32 vector = camera->channels[0].format;
    pos.u[0] = camera->channels[0].value.u[0];
    if (vector)
    {
        pos.u[1] = camera->channels[0].value.u[1];
        pos.u[2] = camera->channels[0].value.u[2];
        pos.u[3] = camera->channels[0].value.u[3];
    }
    uint32 enabled = camera_control.collision;
    camera_control.collision_hit = (uint8)0;
    if (!vector)
    {
        /* authorized repair: scalar position leaves vector words unproduced */
        DEBUG_OUTPUT(fprintf(stderr, "SF 80020258: camera position requires a vector record\n"));
        abort();
    }
    uint32 mode = 0;
    if (enabled)
    {
        if ((uint32)camera_control.mode != 4 && (uint32)camera_control.mode != 11)
        {
            if (camera_control.death_mode != 3)
                mode = (uint32)camera_control.mode == 10 || camera_control.death_mode == 2 ? 2 : 1;
        }
    }
    /* authorized repair: the disabled path never produces this word */
    uint32 packed_basis = 0;
    if (mode)
    {
        CameraAccessFrameInfo(&game_camera, 0, mode, 1);
        camera = &game_camera;
        VEC4 origin;
        for (uint32 idx = 0; idx < 4; ++idx)
        {
            origin.u[idx] = camera->property.value.u[idx];
        }
        if (camera_control.subject[0]->character_animation->mode.kind == 8)
            origin.u[1] += 64;
        VEC3 delta;
        delta.u[0] = pos.u[0] - origin.u[0];
        delta.u[1] = pos.u[1] - origin.u[1];
        camera = &game_camera;
        delta.u[2] = pos.u[2] - origin.u[2];
        uint32 pitch = camera->channels[6].value.u[0];
        if (!camera->channels[6].format)
        {
            /* authorized repair: scalar rotation leaves y and z unproduced */
            DEBUG_OUTPUT(fprintf(stderr, "SF 80020258: camera rotation requires a vector record\n"));
            abort();
        }
        uint32 yaw = camera->channels[6].value.u[1];
        uint32 roll = camera->channels[6].value.u[2];
        (void)camera->channels[6].value.u[3];
        SVECTOR angles;
        angles.vx = (sint16)(0 - pitch);
        angles.vy = (sint16)yaw;
        angles.vz = (sint16)(0 - roll);
        MATRIX matrix;
        RotMatrixYXZ(&angles, &matrix);
        sint16 forward_x = matrix.m[0][2];
        matrix.m[0][1] = (sint16)(0 - (uint32)(uint16)matrix.m[0][1]);
        matrix.m[1][2] = (sint16)(0 - (uint32)(uint16)matrix.m[1][2]);
        matrix.m[1][0] = (sint16)(0 - (uint32)(uint16)matrix.m[1][0]);
        matrix.m[2][1] = (sint16)(0 - (uint32)(uint16)matrix.m[2][1]);
        VEC3 forward;
        forward.u[0] = forward_x;
        forward.u[1] = matrix.m[1][2];
        forward.u[2] = matrix.m[2][2];
        memcpy(&packed_basis, (const uint8 *)&matrix + 12, sizeof(packed_basis));
        if ((uint8)camera_collide(&origin, &delta, &forward, &pos))
            camera_control.collision_hit = (uint8)1;
    }
    camera = &game_camera;
    for (uint32 idx = 0; idx < 4; ++idx)
    {
        camera->property.value.u[idx] = pos.u[idx];
    }
    camera = &game_camera;
    camera->property.axis_enabled[0] = 1;
    camera->property.axis_enabled[1] = 1;
    camera->property.axis_enabled[2] = 1;
    camera->property.axis_enabled[3] = packed_basis;
    game_camera.property.copy_related = 0;
    camera_render_collision(&pos);
    CameraAccessMoveInfo(&game_camera, 1, 3, 1);
    return 1;
}

static sint32 camera_noop_update(void)
{
    FUNCTION_MARKER(0x8001E314, "SCUS_942.40");
    return 0;
}

static sint32 camera_move_vector(const VEC3 *motion, VEC3 *delta)
{
    FUNCTION_MARKER(0x8001B224, "SCUS_942.40");
    VEC3 forward, right;
    sint32 dy;
    CAMERA *camera;
    uint32 vector;
    VEC3 angles;
    uint32 result, axis;
    sint16 rot[9];
    if (camera_control.cut)
    {
        MATRIX matrix;
        camera = &game_camera;
        vector = camera->channels[6].format;
        angles.u[0] = camera->channels[6].value.u[0];
        /* sf-camera-scalar-form-vector-use repair */
        if (!vector)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: 8001B224 requires vector-form camera angles\n"));
            abort();
        }
        angles.u[1] = camera->channels[6].value.u[1];
        angles.u[2] = camera->channels[6].value.u[2];
        (void)camera->channels[6].value.u[3];
        inverse_orientation_matrix(angles.u[0], angles.u[1], angles.u[2], &matrix);
        forward.v[0] = matrix.m[0][2];
        forward.v[1] = matrix.m[1][2];
        forward.v[2] = matrix.m[2][2];
    }
    else
    {
        camera = &game_camera;
        for (axis = 0; axis < 9; ++axis)
        {
            uint16 coeff = camera->view->frame->world.m[axis / 3][axis % 3];
            rot[axis] = (sint16)((axis & 1) ? 0 - (uint32)coeff : coeff);
        }
        forward.v[0] = 0u - rot[6];
        forward.v[1] = 0;
        forward.v[2] = rot[0];
    }
    if (forward.v[1])
    {
        forward.v[1] = 0;
        GTEMath_VectorNormal(&forward, &forward);
    }
    right.v[0] = forward.v[2];
    right.v[1] = 0;
    right.v[2] = 0u - forward.v[0];
    right.v[0] = EGSMathFIXMul(right.v[0], ((sint32)motion->u[0]));
    right.v[1] = EGSMathFIXMul(right.v[1], ((sint32)motion->u[0]));
    right.v[2] = EGSMathFIXMul(right.v[2], ((sint32)motion->u[0]));
    dy = motion->u[1];
    forward.v[0] = EGSMathFIXMul(forward.v[0], ((sint32)motion->u[2]));
    forward.v[1] = EGSMathFIXMul(forward.v[1], ((sint32)motion->u[2]));
    forward.v[2] = EGSMathFIXMul(forward.v[2], ((sint32)motion->u[2]));
    delta->u[0] = 0;
    delta->u[1] = 0;
    delta->u[2] = 0;
    delta->u[0] += right.v[0];
    delta->u[1] += right.v[1];
    delta->u[2] += right.v[2];
    delta->u[1] += dy;
    delta->u[0] += forward.v[0];
    delta->u[1] += forward.v[1];
    result = delta->u[2] + forward.v[2];
    delta->u[2] = result;
    return (sint32)result;
}

sint32 CameraGetDisplay(CAMERA *camera, VIEW **view_ret)
{
    FUNCTION_MARKER(0x80018430, "SCUS_942.40");
    if (!camera || !view_ret)
        return 0;
    *view_ret = camera->view;
    return 1;
}

sint32 EGSCameraView(void)
{
    FUNCTION_MARKER(0x8005ABC0, "SCUS_942.40");
    return 0;
}

static CAMERA_MODE modes[13] = {
    {.profile = 0},
    {.profile = 1},
    {.profile = 2},
    {.profile = 3},
    {.profile = 4},
    {.profile = 5},
    {.profile = 6},
    {.profile = 7},
    {.profile = 8},
    {.profile = 9},
    {.profile = 10},
    {.profile = 11},
    {.profile = 12},
};

CAMERA_MODE *camera_mode_get(uint32 mode)
{
    if (mode >= 13)
        abort();
    return &modes[mode];
}

void camera_modes_clear(void)
{
    for (uint32 idx = 0; idx < 13; ++idx)
    {
        CAMERA_MODE *cfg = &modes[idx];
        cfg->frame[0] = (CAMERA_FRAME_REFERENCE){0};
        cfg->frame[1] = (CAMERA_FRAME_REFERENCE){0};
        cfg->transition = 0;
        cfg->subject[0] = 0;
        cfg->subject[1] = 0;
        cfg->lead.u[0] = 0;
        cfg->lead.u[1] = 0;
        cfg->lead.u[2] = 0;
        cfg->watch.u[0] = 0;
        cfg->watch.u[1] = 0;
        cfg->watch.u[2] = 0;
        cfg->cut = 0;
    }
}

CAMERA_MODE *camera_mode_store(uint32 idx, uint32 transition, GAME_OBJECT *subject, GAME_OBJECT *other, const VEC4 *lead, const VEC4 *watch, uint8 cut)
{
    FUNCTION_MARKER(0x8001D29C, "SCUS_942.40");
    CAMERA_MODE *cfg = camera_mode_get(idx);
    uint32 y, z;
    cfg->transition = transition;
    if (subject)
        cfg->subject[0] = subject;
    if (other)
        cfg->subject[1] = other;
    if (lead)
    {
        y = lead->u[1];
        z = lead->u[2];
        cfg->lead.u[3] = lead->u[3];
        cfg->lead.u[0] = lead->u[0];
        cfg->lead.u[1] = y;
        cfg->lead.u[2] = z;
    }
    if (watch)
    {
        y = watch->u[1];
        z = watch->u[2];
        cfg->watch.u[3] = watch->u[3];
        cfg->watch.u[0] = watch->u[0];
        cfg->watch.u[1] = y;
        cfg->watch.u[2] = z;
    }
    cfg->cut = cut;
    return cfg;
}

static CAMERA_PROFILE profiles[13] = {
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000013, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000062, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000160,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x00071C71, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00003249, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000100, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFD1D, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000013, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x000001EE, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000160,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x0018E000, 0x0018E000, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00003249, 0x00003249, 0x00003249, 0x00000000}},
     .gain = {.u = {0x00000100, 0x00000100, 0x00000100, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000013, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000062, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000160,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x00071C71, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00003249, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000100, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFD1D, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000013, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x0000038E, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x000000B0,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0xFFFFFFFF, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00006492, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000555, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFD1D, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x0000038E, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000000,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x000C16C1, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00006492, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000555, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0xFFFFFFFA, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x000000C1,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x000C16C1, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00006492, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000555, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000000,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00020000, 0x00020000, 0x00020000, 0x00000000}},
     .gain = {.u = {0x00000800, 0x00000800, 0x00000800, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000000,
     .proj = 0x0000026C,
     .turn_speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00020000, 0x00020000, 0x00020000, 0x00000000}},
     .gain = {.u = {0x00000800, 0x00000800, 0x00000800, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000000,
     .proj = 0xFFFFFFFF,
     .turn_speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00020000, 0x00020000, 0x00020000, 0x00000000}},
     .gain = {.u = {0x00000800, 0x00000800, 0x00000800, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000013, 0x00000080, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000062, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000160,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x000C16C1, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00006492, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000555, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000000,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x000C16C1, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00006492, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000555, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000000,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x000C16C1, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00006492, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000555, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
    {
     .lead = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .watch = {.u = {0x00000000, 0x00000048, 0x00000000, 0x00000000}},
     .offset = {.u = {0x00000000, 0x00000000, 0x00000000, 0x00000000}},
     .angles = {.u = {0x00000128, 0x00000000, 0x00000000, 0x00000000}},
     .distance = 0x00000160,
     .proj = 0x0000033B,
     .turn_speed = {.u = {0x000C16C1, 0x000C16C1, 0xFFFFFFFF, 0x00000000}},
     .speed = {.u = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}},
     .accel = {.u = {0x00006492, 0x00003249, 0x00006492, 0x00000000}},
     .gain = {.u = {0x00000555, 0x00000100, 0x00000555, 0x00000000}},
     .angle_min = {.u = {0xFFFFFCAB, 0x80000001, 0x80000001, 0x00000000}},
     .angle_max = {.u = {0x00000355, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000000}},
     },
};

CAMERA_PROFILE *camera_profile_get(uint32 idx)
{
    if (idx >= 13)
        abort();
    return &profiles[idx];
}

CAMERA_PROFILE *camera_profile_for_mode(uint32 mode)
{
    return camera_profile_get(camera_mode_get(mode)->profile);
}

static CAMERA_PROFILE *GameCameraModeGetDefaultLeadOffset(sint32 mode, VEC4 *offset_ret)
{
    uint32 idx, y, z;
    FUNCTION_MARKER(0x80020514, "SCUS_942.40");
    idx = camera_mode_get(mode)->profile;
    CAMERA_PROFILE *profile = camera_profile_get(idx);
    y = profile->lead.u[1];
    z = profile->lead.u[2];
    offset_ret->u[3] = profile->lead.u[3];
    offset_ret->u[0] = profile->lead.u[0];
    offset_ret->u[1] = y;
    offset_ret->u[2] = z;
    return profile;
}

static CAMERA_PROFILE *GameCameraModeGetDefaultWatchOffset(sint32 mode, VEC4 *offset_ret)
{
    uint32 idx, y, z;
    FUNCTION_MARKER(0x80020578, "SCUS_942.40");
    idx = camera_mode_get(mode)->profile;
    CAMERA_PROFILE *profile = camera_profile_get(idx);
    y = profile->watch.u[1];
    z = profile->watch.u[2];
    offset_ret->u[3] = profile->watch.u[3];
    offset_ret->u[0] = profile->watch.u[0];
    offset_ret->u[1] = y;
    offset_ret->u[2] = z;
    return profile;
}

uint32 camera_profile_distance(void)
{
    return camera_profile_for_mode(camera_control.mode)->distance;
}

uint32 GameCameraCurrentModeGetDefaultDistance(uint32 *distance_ret)
{
    uint32 distance;
    FUNCTION_MARKER(0x8002062C, "SCUS_942.40");
    distance = camera_profile_distance();
    *distance_ret = distance;
    return distance;
}

sint32 camera_angle_nearest(sint32 angle, sint32 reference, uint32 *angle_ret)
{
    sint32 delta;
    uint32 adjusted;
    FUNCTION_MARKER(0x800196AC, "SCUS_942.40");
    delta = (uint32)angle - (uint32)reference;
    if (delta >= 2049)
    {
        adjusted = angle - 4096u;
        *angle_ret = adjusted;
    }
    else
    {
        adjusted = angle + 4096u;
        if (delta < -2048)
            *angle_ret = adjusted;
        else
            *angle_ret = angle;
    }
    return (sint32)adjusted;
}

sint32 camera_angle_wrap(sint32 angle, uint32 *angle_ret)
{
    sint32 mag, remainder;
    FUNCTION_MARKER(0x80019630, "SCUS_942.40");
    mag = angle < 0 ? (sint32)(0u - angle) : angle;
    remainder = angle;
    if (mag >= 4097)
        EGSMath_ValueModulus(angle, 4096, &remainder);
    if (remainder >= 2049)
        remainder -= 4096u;
    else if (remainder < -2048)
        remainder += 4096u;
    *angle_ret = remainder;
    return remainder;
}
