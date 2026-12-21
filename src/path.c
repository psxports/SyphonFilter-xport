#include "level.h"
#include "geometry.h"
#include "pickup.h"
#include "game.h"
#include "path.h"
#include "events.h"
#include <math.h>

static float path_slope(float a, float b, float left, float right)
{
    if (a * b <= 0.0f || left <= 0.0f || right <= 0.0f)
    {
        return 0.0f;
    }
    float w0 = 2.0f * right + left, w1 = right + 2.0f * left;
    return (w0 + w1) / (w0 / a + w1 / b);
}

static void path_cubic(float a, float b, float va, float vb, float t, float *point, float *velocity)
{
    float t2 = t * t, t3 = t2 * t;
    *point = (2.0f * t3 - 3.0f * t2 + 1.0f) * a + (t3 - 2.0f * t2 + t) * va + (-2.0f * t3 + 3.0f * t2) * b + (t3 - t2) * vb;
    *velocity = (6.0f * t2 - 6.0f * t) * a + (3.0f * t2 - 4.0f * t + 1.0f) * va + (-6.0f * t2 + 6.0f * t) * b + (3.0f * t2 - 2.0f * t) * vb;
}

uint8 path_render(const GAME_OBJECT *leader, const GAME_OBJECT *subject, VECTORF *point, VECTORF *velocity)
{
    uint8 *timing = NULL, *track = NULL;
    uint32 unused;
    if (!leader || !subject || !leader->movement || !leader->animation || !leader->animation->frame || !LevelGetPathInfo(leader->identity, &unused, &timing) || !timing || !LevelGetPathInfo(subject->identity, &unused, &track) || !track)
    {
        return 0;
    }
    sint32 count = path_track_count(timing);
    if (count < 2 || path_track_count(track) < count)
    {
        return 0;
    }
    const ACTOR_MOVEMENT *movement = leader->movement;
    sint32 end = movement->path_point;
    if (end < 0 || end >= count || movement->path_reverse && end != count - 1)
    {
        return 0;
    }
    if (end == 0)
    {
        end = 1;
    }
    const MATRIX *frame = &leader->animation->frame->world;
    if (end > 1 && !movement->path_reverse && !movement->path_ticks)
    {
        const SVECTOR *a = path_track_vertex(timing, (uint32)(end - 2));
        const SVECTOR *b = path_track_vertex(timing, (uint32)(end - 1));
        float x = (float)b->vx - a->vx, y = (float)b->vy - a->vy, z = (float)b->vz - a->vz;
        float span = x * x + y * y + z * z;
        float progress = ((float)frame->t[0] - a->vx) * x + (-(float)frame->t[1] - a->vy) * y + ((float)frame->t[2] - a->vz) * z;
        // the walker advances its index before completing the incoming segment
        if (progress >= 0.0f && progress < span)
        {
            --end;
        }
    }
    sint32 indices[4] = {end > 1 ? end - 2 : 0, end - 1, end, end + 1 < count ? end + 1 : end};
    float p[4][3], lengths[3];
    for (uint32 i = 0; i < 4; ++i)
    {
        const SVECTOR *v = path_track_vertex(track, (uint32)indices[i]);
        p[i][0] = (float)v->vx;
        p[i][1] = (float)v->vy;
        p[i][2] = (float)v->vz;
    }
    for (uint32 i = 0; i < 3; ++i)
    {
        const SVECTOR *a = path_track_vertex(timing, (uint32)indices[i]);
        const SVECTOR *b = path_track_vertex(timing, (uint32)indices[i + 1]);
        float x = (float)b->vx - a->vx, y = (float)b->vy - a->vy, z = (float)b->vz - a->vz;
        lengths[i] = sqrtf(x * x + y * y + z * z);
    }
    float t = 0.0f;
    const SVECTOR *a = path_track_vertex(timing, (uint32)(end - 1));
    const SVECTOR *b = path_track_vertex(timing, (uint32)end);
    if (lengths[1] > 0.0f)
    {
        float x = (float)b->vx - a->vx, y = (float)b->vy - a->vy, z = (float)b->vz - a->vz;
        t = (((float)frame->t[0] - a->vx) * x + (-(float)frame->t[1] - a->vy) * y + ((float)frame->t[2] - a->vz) * z) / (lengths[1] * lengths[1]);
        t = fminf(1.0f, fmaxf(0.0f, t));
    }
    if (movement->path_reverse)
    {
        t = 1.0f;
    }
    float speed = movement->path_reverse ? 0.0f : (float)movement->path_speed;
    float value[3], derivative[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        float d = lengths[1] > 0.0f ? (p[2][axis] - p[1][axis]) / lengths[1] : 0.0f;
        float left = lengths[0] > 0.0f ? (p[1][axis] - p[0][axis]) / lengths[0] : 0.0f;
        float right = lengths[2] > 0.0f ? (p[3][axis] - p[2][axis]) / lengths[2] : 0.0f;
        float va = path_slope(left, d, lengths[0], lengths[1]);
        float vb = path_slope(d, right, lengths[1], lengths[2]);
        path_cubic(p[1][axis], p[2][axis], va * lengths[1], vb * lengths[1], t, &value[axis], &derivative[axis]);
        derivative[axis] *= lengths[1] > 0.0f ? speed / lengths[1] : 0.0f;
    }
    *point = (VECTORF){value[0], value[1], value[2]};
    *velocity = (VECTORF){derivative[0], derivative[1], derivative[2]};
    return 1;
}

static intptr path_update(GAME_OBJECT *actor, sint32 type);

sint32 path_track_count(const uint8 *track)
{
    uint32 offset = level_binary_offset(&level_resource.binary, track);
    const sint32 *count = (const sint32 *)level_binary_span(&level_resource.binary, offset, sizeof(*count), 4);
    return *count;
}

SVECTOR *path_track_vertex(uint8 *track, uint32 idx)
{
    uint32 offset = level_binary_offset(&level_resource.binary, track) + 8 + (idx << 3);
    return (SVECTOR *)level_binary_span(&level_resource.binary, offset, sizeof(SVECTOR), 2);
}

sint32 PathGetVelocity(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80022940, "SCUS_942.40");
    sint32 id = actor->identity;
    uint32 speed;
    uint8 *track = NULL;
    if ((uint8)LevelGetPathInfo(id, &speed, &track) != 1)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_path, 284);
        /* authorized repair: the diagnostic callback may return */
        DEBUG_OUTPUT(fprintf(stderr, "SF 80022940: path lookup did not produce its result\n"));
        abort();
    }
    return (sint32)speed;
}

sint32 PathGetNumPoints(GAME_OBJECT *actor)
{
    uint32 speed;
    uint8 *path = NULL;
    FUNCTION_MARKER(0x80022994, "SCUS_942.40");
    if ((uint8)LevelGetPathInfo(actor->identity, &speed, &path) != 1)
        EGSDebugAssert(1, NULL, diagnostic_file_path, 307);
    return path_track_count(path);
}

sint32 PathGetPoint(GAME_OBJECT *actor, sint32 idx, VEC3 *pos)
{
    uint32 speed;
    uint8 *path = NULL;
    sint32 coord;
    FUNCTION_MARKER(0x800229F0, "SCUS_942.40");
    if ((uint8)LevelGetPathInfo(actor->identity, &speed, &path) != 1)
        EGSDebugAssert(1, NULL, diagnostic_file_path, 329);
    coord = path_track_vertex(path, idx)->vx;
    pos->v[0] = coord;
    coord = path_track_vertex(path, idx)->vy;
    pos->v[1] = coord;
    coord = path_track_vertex(path, idx)->vz;
    pos->v[2] = coord;
    return coord;
}

sint32 PathSetPositionToPoint(GAME_OBJECT *actor, sint32 idx)
{
    VEC3 pos;
    FRAME *frame;
    FUNCTION_MARKER(0x80022AA8, "SCUS_942.40");
    PathGetPoint(actor, idx, &pos);
    frame = actor->animation->frame;
    return frame_set_position(frame, NULL, &pos);
}

uint32 PathObjectIsAtPoint(GAME_OBJECT *actor, uint32 idx)
{
    uint32 height;
    VEC3 point;
    FUNCTION_MARKER(0x80022AE8, "SCUS_942.40");
    (void)(uint32)actor->animation->frame->world.t[0];
    height = actor->animation->frame->world.t[1];
    (void)(uint32)actor->animation->frame->world.t[2];
    height = 0 - height;
    PathGetPoint(actor, idx, &point);
    return height == (uint32)point.v[1];
}

static uint32 PathObjectIsAtClosestPoint(GAME_OBJECT *actor, GAME_OBJECT *other, sint16 first, sint16 last, uint8 fallback)
{
    uint32 height, other_height;
    VEC3 first_point, last_point;
    FUNCTION_MARKER(0x80022B6C, "SCUS_942.40");
    (void)(uint32)actor->animation->frame->world.t[0];
    height = actor->animation->frame->world.t[1];
    (void)(uint32)actor->animation->frame->world.t[2];
    height = 0 - height;
    PathGetPoint(actor, (uint32)(sint32)first, &first_point);
    PathGetPoint(actor, (uint32)(sint32)last, &last_point);
    if (height != (uint32)first_point.v[1] && height != (uint32)last_point.v[1])
        return fallback;
    (void)(uint32)other->animation->frame->world.t[0];
    other_height = other->animation->frame->world.t[1];
    (void)(uint32)other->animation->frame->world.t[2];
    other_height = 0 - other_height;
    return (((sint32)height < first_point.v[1] ? (sint32)(first_point.v[1] - height) : (sint32)(height - first_point.v[1])) >= ((sint32)height < last_point.v[1] ? (sint32)(last_point.v[1] - height) : (sint32)(height - last_point.v[1]))) ^ (((sint32)other_height < first_point.v[1] ? (sint32)(first_point.v[1] - other_height) : (sint32)(other_height - first_point.v[1])) < ((sint32)other_height < last_point.v[1] ? (sint32)(last_point.v[1] - other_height) : (sint32)(other_height - last_point.v[1])));
}

uint32 PathHandleEx(GAME_OBJECT *actor, uint32 mode, uint8 pingpong, sint16 first, sint16 last, uint8 *changed)
{
    ACTOR_MOVEMENT *movement;
    uint32 track_speed;
    uint8 *track = NULL;
    FRAME *frame = NULL;
    const ANIMATION *anim;
    sint32 speed, distance, first_idx, last_idx, idx, step;
    VEC3 pos, target, dir;
    FUNCTION_MARKER(0x80022D10, "SCUS_942.40");
    movement = actor->movement;
    if (!movement)
        EGSDebugAssert(1, NULL, diagnostic_file_path, 467);
    if ((uint8)LevelGetPathInfo(actor->identity, &track_speed, &track) != 1)
        EGSDebugAssert(1, NULL, diagnostic_file_path, 471);
    anim = actor->animation;
    speed = movement->path_speed;
    if (animation_get_frame(anim, &frame))
        return 0;
    if (frame_get_position(frame ? &frame->world : NULL, NULL, &pos))
        return 0;
    idx = movement->path_point;
    target.v[0] = path_track_vertex(track, idx)->vx;
    idx = movement->path_point;
    target.v[1] = path_track_vertex(track, idx)->vy;
    idx = movement->path_point;
    target.v[2] = path_track_vertex(track, idx)->vz;
    EGSGeometryINT_GetDistancePointToPoint(&pos, &target, &distance);
    first_idx = first == -1 ? 0 : first;
    last_idx = last;
    *changed = 0;
    if (last == -1)
        last_idx = path_track_count(track) - 1u;
    if (speed >= distance)
    {
        if (pingpong)
        {
            if (!movement->path_reverse)
            {
                idx = movement->path_point + 1;
                movement->path_point = idx;
                if (last_idx < idx)
                {
                    *changed = 1;
                    movement->path_point = last_idx;
                    movement->path_reverse = 1;
                }
            }
            else
            {
                idx = movement->path_point - 1;
                movement->path_point = idx;
                if (idx < first_idx)
                {
                    *changed = 1;
                    movement->path_point = first_idx;
                    movement->path_reverse = 0;
                }
            }
        }
        else
        {
            if (!movement->path_reverse)
            {
                idx = movement->path_point + 1;
                movement->path_point = idx;
                if (last_idx < idx)
                {
                    *changed = 1;
                    movement->path_point = first_idx;
                    PathSetPositionToPoint(actor, first_idx);
                }
            }
            else
            {
                idx = movement->path_point - 1;
                movement->path_point = idx;
                if (idx < first_idx)
                {
                    *changed = 1;
                    movement->path_point = last_idx;
                    PathSetPositionToPoint(actor, last_idx);
                }
            }
            if (frame_get_position(frame ? &frame->world : NULL, NULL, &pos))
                return 0;
        }
        EGSGeometryINT_GetDistancePointToPoint(&pos, &target, &distance);
        movement->path_ticks = 0;
    }
    else
        movement->path_ticks += 1;
    if (*changed)
    {
        movement->move_request.u[0] = target.v[0] - (uint32)pos.v[0];
        movement->move_request.u[1] = target.v[1] - (uint32)pos.v[1];
        movement->move_request.u[2] = target.v[2] - (uint32)pos.v[2];
    }
    else
    {
        dir.v[0] = (uint32)target.v[0] - (uint32)pos.v[0];
        dir.v[1] = (uint32)target.v[1] - (uint32)pos.v[1];
        dir.v[2] = (uint32)target.v[2] - (uint32)pos.v[2];
        GTEMath_VectorNormal(&dir, &dir);
        step = speed < distance ? speed : distance;
        movement->move_request.u[0] = EGSMathFIXMul(dir.v[0], step);
        movement->move_request.u[1] = EGSMathFIXMul(dir.v[1], step);
        movement->move_request.u[2] = EGSMathFIXMul(dir.v[2], step);
    }
    if (movement->move_request.u[0] || movement->move_request.u[1] || movement->move_request.u[2])
    {
        if (mode == 2)
            frame_set_orientation(actor->animation->frame, NULL, &movement->move_request.xyz, 0);
        GameSysRequestMove(actor);
    }
    return 1;
}

uint32 PathSetupEX(GAME_OBJECT *actor, uint8 multiple)
{
    uint32 speed;
    ACTOR_MOVEMENT *movement;
    uint8 *track = NULL;
    FUNCTION_MARKER(0x8015389C, "FULL.INIT.OVL");
    if (actor->movement)
        return 1;
    if ((uint8)LevelGetPathInfo(actor->identity, &speed, &track) != 1)
        EGSDebugAssert(1, NULL, diagnostic_file_init, 0x963);
    if (!track || !speed || multiple && path_track_count(track) < 2)
        return 1;
    if (!(uint8)GameSysInitMoveInfo(&actor->movement))
        EGSDebugAssert(1, NULL, diagnostic_file_init, 0x983);
    movement = actor->movement;
    movement->path_point = 0;
    movement->path_ticks = 0;
    movement->path_speed = speed;
    return 1;
}

static intptr path_start(GAME_OBJECT *actor, sint32 type)
{
    VEC3 pos;
    FUNCTION_MARKER(0x8008F8B0, "SCUS_942.40");
    pos.u[0] = actor->animation->frame->world.t[0];
    pos.u[1] = actor->animation->frame->world.t[1];
    pos.u[2] = actor->animation->frame->world.t[2];
    SysPlaySong(0, 21, actor, 0);
    SysPlaySong(0, 17, actor, 0);
    actor->flags[0] |= 8;
    return path_update(actor, type);
}

static intptr path_update(GAME_OBJECT *actor, sint32 type)
{
    FUNCTION_MARKER(0x8008F964, "SCUS_942.40");
    uint32 flags, control_flags, countdown;
    ACTOR_MOVEMENT *movement;
    sint32 id, first, last;
    uint8 changed, finish = 1;
    flags = actor->flags[0];
    if (!(flags & 8))
    {
        if (!(flags & 4) || type != 13)
            return 13;
        countdown = actor->flags[1];
        countdown = countdown & 0x80 | (countdown & 0x7F) - 1 & 0x7F;
        actor->flags[1] = countdown;
        id = actor->identity;
        return SysPostMessage((countdown & 0x7F) ? 10 : 35, 4, id, id, 0, 0, 0, 0);
    }
    first = -1;
    last = -1;
    if (type == 64)
    {
        first = 0;
        last = (uint32)actor->flags[0] & 0x80 ? (actor->flags[1] & 0x7F) - 1 : 1;
    }
    if ((uint8)PathHandleEx(actor, 1, 1, first, last, &changed) != 1)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_pickup, 2361);
        DEBUG_OUTPUT(fprintf(stderr, "SF 8008F964: motion failed without producing changed\n"));
        abort();
    }
    if (!changed)
    {
        id = actor->identity;
        SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
        if (actor->mode < scene_update_clock)
        {
            control_flags = actor->flags[0] & 2;
            if (!control_flags)
                return control_flags;
            SysPostMessage(38, 5, actor->identity, (sint32)player_actor_index, 0, 0, 0, 0);
            control_flags = actor->flags[0] & 0xFD;
            actor->flags[0] = control_flags;
            return control_flags;
        }
        flags = actor->flags[0];
        if (flags & 2)
            return flags & 1;
        if (!(flags & 1))
            return 0;
        SysPostMessage(37, 5, actor->identity, (sint32)player_actor_index, 0, 0, 0, 0);
        control_flags = actor->flags[0] | 2;
        actor->flags[0] = control_flags;
        return control_flags;
    }
    SysPostMessage(38, 5, actor->identity, (sint32)player_actor_index, 0, 0, 0, 0);
    flags = actor->flags[0] & 0xF5 | 1;
    actor->flags[0] = flags;
    if (flags & 0x80 && type == 64)
    {
        movement = actor->movement;
        actor->flags[0] = flags & 0x7F;
        movement->path_point = 0;
    }
    else if (type == 13)
    {
        control_flags = actor->flags[0] ^ 4;
        actor->flags[0] = control_flags;
        if (control_flags & 4)
        {
            id = actor->identity;
            actor->flags[1] = actor->flags[1] & 0x80 | 60;
            SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
        }
        else
        {
            if (actor->mode >= scene_update_clock)
            {
                if ((sint16)player_actor->parameters->health > 0)
                {
                    finish = 0;
                    LevelDoEOL(0);
                }
            }
        }
        actor->mode = scene_update_clock;
    }
    else if (((sint16)level_metadata.selected_level) == 8)
    {
        if (actor->mode >= scene_update_clock)
        {
            if ((sint16)player_actor->parameters->health > 0)
            {
                finish = 0;
                LevelDoEOL(0);
            }
        }
    }
    if (!finish)
        return 0;
    SysStopSong(0, 21);
    return (uint32)SysPlaySong(0, 18, actor, NULL);
}

intptr ELEVATORObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8008FD64, "SCUS_942.40");
    uint32 id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 kind;
    uint32 flags;
    uint32 health, same_end, busy, cleared, packed, active;
    ACTOR_MOVEMENT *movement;
    FRAME *frame;
    GAME_OBJECT *other;
    uint32 point_count;
    sint32 actor_id, type;
    VEC3 other_pos;
    VEC3 pos;
    id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    actor_id = actor->identity;
    type = 666;
    if (actor_id != 666)
    {
        type_idx = level_object_from(objects, actor_id)->definition_index;
        defs = level_definition_table();
        type = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
    }
    kind = event->kind;
    if (kind - 2 >= 41)
        return (kind - 2) << 2;
    switch (kind)
    {
        case 2:
            return ELEVATORObjInit(actor, type);
        case 5:
            return (uint32)CobjRemoveCollisionBoxGobj(actor);
        case 6:
            return (uint32)CobjAddCollisionBoxGobj(actor, 1, 0, 1, 1);
        case 10:
            if (!actor->movement)
                return 0;
            health = (sint16)player_actor->parameters->health;
            if ((sint32)health <= 0)
                return health;
            return path_update(actor, type);
        case 18:
            same_end = PathObjectIsAtClosestPoint(actor, player_actor, 0, 1, 1) & 0xFF;
            if (!same_end)
                return same_end;
            use_message_add(actor->identity, 2);
            return SysPostMessage(35, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
        case 19:
            SysPostMessage(25, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
            return PickupRemoveUseMsg(actor->identity);
        case 20:
            if (type == 13)
            {
                busy = actor->flags[0] & 12;
                if (busy)
                    return busy;
                return path_start(actor, 13);
            }
            busy = actor->flags[0] & 24;
            if (busy)
                return busy;
            id = event->subject;
            objects = level_object_table();
            other = level_object_from(objects, id)->actor;
            same_end = PathObjectIsAtClosestPoint(actor, other, 0, 1, 0) & 0xFF;
            if (same_end)
                return same_end;
            return path_start(actor, type);
        case 26:
            actor->mode = scene_update_clock;
            if (type == 13)
                return 13;
            flags = actor->flags[0];
            if (!(flags & 8))
                return 0;
            id = event->subject;
            objects = level_object_table();
            object = level_object_from(objects, id);
            other = object->actor;
            if (!(flags & 1))
                return (intptr)object;
            pos.v[0] = actor->animation->frame->world.t[0];
            pos.v[1] = actor->animation->frame->world.t[1];
            pos.v[2] = actor->animation->frame->world.t[2];
            pos.v[1] = 0 - (uint32)pos.v[1];
            other_pos.v[0] = other->animation->frame->world.t[0];
            other_pos.v[1] = other->animation->frame->world.t[1];
            other_pos.v[2] = other->animation->frame->world.t[2];
            other_pos.v[1] = 0 - (uint32)other_pos.v[1];
            if (other_pos.v[1] >= pos.v[1])
                return 0;
            movement = actor->movement;
            actor->mode = 0;
            actor->flags[0] = (uint8)(actor->flags[0] & 0xFE);
            if (movement->path_reverse)
            {
                movement->path_point = 1;
                movement->path_reverse = 0;
            }
            else
            {
                movement->path_point = 0;
                movement->path_reverse = 1;
            }
            return 1;
        case 27:
            flags = actor->flags[0];
            cleared = flags & 0xEF;
            if (flags & 16)
                actor->flags[0] = (uint8)cleared;
            return cleared;
        case 35:
        case 39:
            flags = actor->flags[0];
            if (flags & 16)
                return locked_message_show(actor->identity, type);
            if (flags & 8)
                return 8;
            UseObject(actor->identity);
            if (type == 64)
            {
                id = event->subject;
                if (id != 666)
                {
                    objects = level_object_table();
                    type_idx = level_object_from(objects, id)->definition_index;
                    defs = level_definition_table();
                    if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 65)
                    {
                        movement = actor->movement;
                        actor->flags[0] = (uint8)(actor->flags[0] | 128);
                        movement->path_reverse = 0;
                        movement = actor->movement;
                        movement->path_point = (actor->flags[1] & 0x7F) - 1;
                    }
                }
            }
            if (actor->mode >= scene_update_clock)
            {
                if (type == 13)
                    SysPlayXA(136, 0, 1);
                SysPostMessage(37, 5, actor->identity, player_actor_index, 0, 0, 0, 0);
                actor->flags[0] = (uint8)(actor->flags[0] | 2);
            }
            return path_start(actor, type);
        case 41:
        case 42:
            pos.v[0] = actor->animation->frame->world.t[0];
            pos.v[1] = actor->animation->frame->world.t[1];
            pos.v[2] = actor->animation->frame->world.t[2];
            pos.v[1] = 0 - (uint32)pos.v[1];
            if (kind == 41)
            {
                snapshot->height = pos.v[1];
                packed = actor->flags[0] | actor->movement->path_point << 8;
                snapshot->actor_flags = (uint8)packed;
                snapshot->path_index = (uint8)(packed >> 8);
                return packed;
            }
            pos.v[1] = snapshot->height;
            frame = actor->animation->frame;
            frame_set_position(frame, NULL, &pos);
            actor->flags[0] = snapshot->actor_flags;
            movement = actor->movement;
            movement->path_point = snapshot->path_index;
            movement = actor->movement;
            movement->path_reverse = movement->path_point != 0;
            if (type == 64)
            {
                point_count = PathGetNumPoints(actor);
                if (PathObjectIsAtPoint(actor, point_count - 1) & 0xFF)
                    actor->movement->path_reverse = 1;
            }
            active = actor->flags[0] & 8;
            if (!active)
                return active;
            actor_id = actor->identity;
            return SysPostMessage(10, 4, actor_id, actor_id, 0, 0, 0, 0);
        default:
            return 0x80090474;
    }
}

uint32 PathHandleOneWay(GAME_OBJECT *actor, uint32 mode, uint8 *complete, uint8 *changed)
{
    FUNCTION_MARKER(0x80023130, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = NULL;
    uint32 count, reply;
    uint8 transition;
    if (actor)
        movement = actor->movement;
    if (!movement)
    {
        reply = 0;
        goto completed;
    }
    count = PathGetNumPoints(actor);
    if (movement->path_point == count - 1 && movement->path_reverse == 1)
    {
        reply = 1;
        goto completed;
    }
    reply = PathHandleEx(actor, mode, 1, -1, -1, changed);
    transition = *changed;
    *complete = transition;
    return (uint8)reply;
completed:
    *changed = 0;
    *complete = 1;
    return reply;
}

uint32 path_sync(GAME_OBJECT *leader, GAME_OBJECT *follower)
{
    ACTOR_MOVEMENT *movement;
    uint32 lead_x, lead_y, lead_z, follow_x, follow_y, follow_z;
    sint32 cur = 0, prev = 0, last, travel, span, axis, scaled_delta;
    VEC3 lead_start, lead_end, follow_start, follow_end, pos, delta, target;
    FUNCTION_MARKER(0x80020F48, "SCUS_942.40");
    if (leader && (movement = leader->movement))
    {
        cur = movement->path_point;
        if (movement->path_reverse)
        {
            prev = cur + 1u;
            last = PathGetNumPoints(leader) - 1u;
            if (prev >= last)
                prev = PathGetNumPoints(leader) - 1u;
        }
        else
        {
            prev = cur - 1u;
            if (prev < 0)
                prev = 0;
        }
    }
    PathGetPoint(leader, (uint32)prev, &lead_start);
    PathGetPoint(leader, (uint32)cur, &lead_end);
    lead_x = leader->animation->frame->world.t[0];
    lead_y = leader->animation->frame->world.t[1];
    lead_z = leader->animation->frame->world.t[2];
    lead_y = 0 - lead_y;
    lead_x += leader->movement->move_request.u[0];
    lead_y += leader->movement->move_request.u[1];
    lead_z += leader->movement->move_request.u[2];
    pos.v[0] = lead_x;
    pos.v[1] = lead_y;
    pos.v[2] = lead_z;
    EGSGeometryINT_GetDistancePointToPoint(&lead_start, &pos, &travel);
    EGSGeometryINT_GetDistancePointToPoint(&lead_start, &lead_end, &span);
    PathGetPoint(follower, (uint32)prev, &follow_start);
    PathGetPoint(follower, (uint32)cur, &follow_end);
    if (span)
    {
        for (axis = 0; axis < 3; ++axis)
        {
            scaled_delta = ((uint32)follow_end.v[axis] - (uint32)follow_start.v[axis]) * (uint32)travel;
            if (span == -1 && (uint32)scaled_delta == 0x80000000)
                xport_mips_break(6);
            delta.v[axis] = scaled_delta / span;
        }
    }
    else
        delta.v[0] = delta.v[1] = delta.v[2] = 0;
    target.v[0] = (uint32)follow_start.v[0] + (uint32)delta.v[0];
    target.v[2] = (uint32)follow_start.v[2] + (uint32)delta.v[2];
    target.v[1] = (uint32)follow_start.v[1] + (uint32)delta.v[1];
    follow_x = follower->animation->frame->world.t[0];
    follow_y = follower->animation->frame->world.t[1];
    follow_z = follower->animation->frame->world.t[2];
    follow_y = 0 - follow_y;
    follower->movement->move_request.u[0] = target.v[0] - follow_x;
    follower->movement->move_request.u[1] = target.v[1] - follow_y;
    follower->movement->move_request.u[2] = target.v[2] - follow_z;
    return GameSysRequestMove(follower);
}
