#include "common.h"
#include "damage.h"
#include "level.h"
#include "target.h"
#include "subway3.h"
#include "geometry.h"
#include "movie.h"
#include "events.h"

static const MOVIE_RESUME_CALLBACK continuation;
#include "weapon.h"
#include "game.h"
#include "npc.h"
#include "player.h"
#include "object.h"
#include "subway.h"

typedef struct
{
    uint16 actors[5];
    uint16 root;
    uint8 count;
    VEC3 stop[5];
} SUBWAY3_TRAIN;

static SUBWAY3_TRAIN subway3_trains[2];
static TRAIN_CONTROL subway3_train_control;
static uint8 subway3_region_flags;
static VEC3 subway3_track_axis;

/* subway3 80148b0c: xz references for the two track sides */
static const sint32 subway3_side_points[5][2] = {
    {-11328, -4483},
    {-11605, -4997},
    {-11107, -5300},
    {-11677, -4843},
    {-12234, -4672},
};
static GAME_OBJECT *subway3_tracked_actor;

static uint32 configure(uint32 near_range, uint32 far_range, sint32 intensity, sint32 falloff, sint32 depth_shift);
static GAME_OBJECT *nearest(uint32 group, GAME_OBJECT *actor);
static uint32 nearest_flags(void);
static uint32 align(uint32 group);
static uint32 pace(uint32 group, uint8 fast);
static uint32 activate(uint32 group, uint8 emit_event);
static uint32 deactivate(uint32 group);
static uint32 clear(uint32 group);
static sint32 waypoint(VEC3 *pos);
static uint32 track(void);
static uint32 chase(GAME_OBJECT *entry_actor);
static void killed(sint16 identity, sint16 context);
static uint32 finish(sint16 identity, uint32 pending);
static uint32 report(sint16 context);
static sint32 voice(void);
static intptr schedule(void);

void subway3_trains_reset(void)
{
    for (uint32 group = 0; group < 2; ++group)
    {
        subway3_trains[group] = (SUBWAY3_TRAIN){0};
    }
    subway3_train_control = (TRAIN_CONTROL){0};
    subway3_region_flags = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        subway3_track_axis.v[axis] = 0;
    }
}

void subway3_actor_reset(void)
{
    subway3_tracked_actor = NULL;
}

static const VEC4 subway3_actor_region_bounds[2] = {
    {.u = {(uint32)-20086, 117, (uint32)-17951, 0}},
    {.u = {(uint32)-19853, 117, (uint32)-17756, 0}},
};

static void subway3_finish_group_change(GAME_OBJECT *actor);
static uint32 train_register_chain(GAME_OBJECT *actor);
static uint32 subway3_group_near(uint32 group, const VEC3 *pos);

static const WEAPON_FIRED_CALLBACK subway3_fired_callback = {.kind = WEAPON_FIRED_SIGNED_KIND, .invoke.signed_kind = report};
static uint32 InwhouseTimerEndCallback(sint16 context, uint32 pending);
static sint32 iElectronicStopShockSnd(void);
static uint32 iSubway3Init(uint32 phase);

uint32 subway3_train_dispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80146F10, "FULL.SUBWAY3.OVL");
    uint32 object_idx = event->owner;
    uint32 group, subject_idx;
    sint32 health;
    uint32 kind = event->kind;
    LEVEL_OBJECT_TABLE table = level_object_table();
    GAME_OBJECT *actor = level_object_from(table, object_idx)->actor;
    GAME_OBJECT *other;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    FRAME *frame, *shake_frame;
    uint32 speed, reference_id, car_id, flags;
    VEC3 player_pos, actor_pos, other_pos;
    sint32 id, distance;
    uint8 changed = 0;
    switch (kind)
    {
        case 2:
            actor->runtime_flags[2] = (uint8)7;
            LevelCreateGOBJ(actor->identity, 0);
            PathSetupEX(actor, 1);
            anim = actor->animation;
            anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
            master = actor->animation->master;
            master->flags |= 0x8000;
            anim = actor->animation;
            actor->flags[0] = (uint8)(actor->flags[0] & 0xB7);
            anim->flags[1] = (uint8)0x80;
            actor->runtime_flags[1] = (uint8)160;
            speed = actor->movement->path_speed;
            actor->mode = speed;
            return speed;
        case 5:
            CobjRemoveBulletCollisionBoxGobj(actor);
            CobjRemoveCollisionBoxGobj(actor);
            flags = actor->flags[0] & 0xBF;
            actor->flags[0] = (uint8)flags;
            return flags;
        case 6:
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            id = actor->identity;
            table = level_object_table();
            reference_id = level_object_from(table, id)->reference_id;
            CobjAddCollisionBoxGobj(actor, 1, 0, 1, reference_id != 0xFFFFFFFF);
            flags = actor->flags[0] | 0x40;
            actor->flags[0] = (uint8)flags;
            return flags;
        case 26:
            other = player_actor;
            health = (sint16)other->parameters->health;
            if (health <= 0)
                return health;
            subject_idx = event->subject;
            if (player_actor_index != subject_idx)
                return subject_idx;
            return damage_lethal(other, actor, 96);
        case 41:
            flags = actor->flags[0];
            snapshot->actor_flags = (uint8)flags;
            return flags;
        case 42:
            flags = snapshot->actor_flags;
            actor->flags[0] = (uint8)flags;
            return flags;
        case 10:
            break;
        default:
            return kind - 2 < 41 ? 0x801477E0 : (kind - 2) << 2;
    }
    if (!actor->movement || !(actor->flags[0] & 8))
        return 0;
    group = actor->flags[1];
    if (group != nearest_flags())
    {
        if ((uint32)actor->flags[1] != ((uint32)subway3_train_control.flags >> 2 & 3))
            goto update_animation;
    }
    id = actor->identity;
    table = level_object_table();
    if (level_object_from(table, id)->reference_id == 0xFFFFFFFF)
    {
        other = player_actor;
        player_pos.u[0] = other->animation->frame->world.t[0];
        player_pos.u[1] = other->animation->frame->world.t[1];
        player_pos.u[2] = other->animation->frame->world.t[2];
        flags = subway3_train_control.flags;
        player_pos.u[1] = 0 - player_pos.u[1];
        if (flags & 0x40)
            goto update_animation;
        car_id = subway3_trains[actor->flags[1]].actors[(uint32)subway3_trains[actor->flags[1]].count - 1];
        frame = actor->animation->frame;
        other = level_object_from(table, car_id)->actor;
        actor_pos.u[0] = frame->world.t[0];
        actor_pos.u[1] = frame->world.t[1];
        actor_pos.u[2] = frame->world.t[2];
        actor_pos.u[1] = 0 - actor_pos.u[1];
        other_pos.u[0] = other->animation->frame->world.t[0];
        other_pos.u[1] = other->animation->frame->world.t[1];
        other_pos.u[2] = other->animation->frame->world.t[2];
        other_pos.u[1] = 0 - other_pos.u[1];
        distance = GameSysFuzzyMathXZDistance(&player_pos, &actor_pos);
        if (distance >= (sint32)subway3_train_control.near_range)
        {
            flags = subway3_train_control.flags;
            if (flags & 0x20 && (sint32)actor->movement->path_speed >= 5001 && distance < 17920)
                pace(actor->flags[1], flags >> 5 & 1);
            goto update_animation;
        }
        align(actor->flags[1]);
        if (distance >= GameSysFuzzyMathXZDistance(&player_pos, &other_pos))
            goto update_animation;
        flags = subway3_train_control.flags;
        subway3_train_control.flags = (uint8)(flags | 0x40);
        if (!(flags & 0x80))
        {
            subway3_train_control.flags = (uint8)(flags | 0xC0);
            car_id = subway3_trains[actor->flags[1]].actors[2];
            table = level_object_table();
            other = level_object_from(table, car_id)->actor;
            shake_frame = other->animation->frame;
            GameCameraShakeStart(&subway3_camera_shake, -1, 1, &camera_train_shake_amplitude, shake_frame, NULL, (intptr)shake_frame);
        }
        subway3_train_control.audio_flags = (uint8)(subway3_train_control.audio_flags | 1);
        SysPlaySong(0, 24, 0, 0);
        subway3_train_control.lead_frame = frame;
        flashlight_set_matrix(&subway3_flashlight, &frame->world, 0);
        flashlight_on(&subway3_flashlight);
    }
    else
    {
        if (!(subway3_train_control.flags & 0x40))
            goto update_animation;
        group = actor->flags[1];
        car_id = subway3_trains[group].actors[(uint32)subway3_trains[group].count - 1];
        other = level_object_from(table, car_id)->actor;
        if (other != actor)
            goto update_animation;
        car_id = subway3_trains[group].actors[0];
        other = level_object_from(table, car_id)->actor;
        frame = other->animation->frame;
        other_pos.u[0] = frame->world.t[0];
        other_pos.u[1] = frame->world.t[1];
        other_pos.u[2] = frame->world.t[2];
        other_pos.u[1] = 0 - other_pos.u[1];
        actor_pos.u[0] = actor->animation->frame->world.t[0];
        actor_pos.u[1] = actor->animation->frame->world.t[1];
        other = player_actor;
        actor_pos.u[2] = actor->animation->frame->world.t[2];
        actor_pos.u[1] = 0 - actor_pos.u[1];
        player_pos.u[0] = other->animation->frame->world.t[0];
        player_pos.u[1] = other->animation->frame->world.t[1];
        player_pos.u[2] = other->animation->frame->world.t[2];
        player_pos.u[1] = 0 - player_pos.u[1];
        distance = GameSysFuzzyMathXZDistance(&player_pos, &actor_pos);
        if (distance < (sint32)subway3_train_control.far_range)
            goto update_animation;
        if (distance >= GameSysFuzzyMathXZDistance(&player_pos, &other_pos))
            goto update_animation;
        flags = subway3_train_control.flags;
        subway3_train_control.flags = (uint8)(flags & 0xBF);
        if (flags & 0x80)
        {
            subway3_train_control.flags = (uint8)(flags & 0x3F);
            GameCameraShakeStop(&subway3_camera_shake);
        }
        subway3_train_control.audio_flags = (uint8)(subway3_train_control.audio_flags & 0xFE);
        SysStopSong(0, 24);
        flashlight_off(&subway3_flashlight);
        subway3_finish_group_change(actor);
    }
update_animation:
    PathHandleEx(actor, 2, 0, -1, -1, &changed);
    id = actor->identity;
    table = level_object_table();
    if (level_object_from(table, id)->reference_id == 0xFFFFFFFF)
    {
        if ((uint32)actor->flags[1] == ((uint32)subway3_train_control.flags >> 2 & 3))
        {
            track();
            if (changed)
                subway3_finish_group_change(actor);
        }
    }
    if (!(actor->flags[0] & 8))
        return 0;
    id = actor->identity;
    return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

static void subway3_finish_group_change(GAME_OBJECT *actor)
{
    uint32 group;
    deactivate(actor->flags[1]);
    group = actor->flags[1];
    if (subway3_train_control.flags & 0x20)
        activate(group ^ 1, 1);
    else
        activate(group, 0);
}

static uint32 configure(uint32 near_range, uint32 far_range, sint32 intensity, sint32 falloff, sint32 depth_shift)
{
    uint32 flags;
    FUNCTION_MARKER(0x80146948, "FULL.SUBWAY3.OVL");
    flashlight_init(&subway3_flashlight);
    flashlight_set_params(&subway3_flashlight, intensity, falloff, depth_shift);
    flags = subway3_train_control.flags;
    subway3_flashlight.threshold = 40;
    subway3_train_control.near_range = near_range;
    subway3_train_control.far_range = far_range;
    subway3_train_control.flags = (uint8)(flags & 0xEC);
    return 40;
}

static uint32 train_register_chain(GAME_OBJECT *actor)
{
    uint32 flags, group, car_idx = 0, actor_id, coord, object_idx, found;
    uint32 *stop;
    GAME_OBJECT *candidate;
    LEVEL_OBJECT_TABLE objects, scan_objects;
    sint32 count, candidate_id, linked;
    FUNCTION_MARKER(0x801469F8, "FULL.SUBWAY3.OVL");
    flags = subway3_train_control.flags & 0xF3;
    subway3_train_control.flags = (uint8)flags;
    actor_id = (uint16)actor->identity;
    subway3_trains[flags & 3].root = (uint16)actor_id;
    actor->flags[1] = (uint8)(subway3_train_control.flags & 3);
    do
    {
        group = subway3_train_control.flags & 3;
        actor_id = (uint16)actor->identity;
        subway3_trains[group].actors[car_idx] = (uint16)actor_id;
        group = subway3_train_control.flags & 3;
        coord = actor->animation->frame->world.t[0];
        subway3_trains[group].stop[car_idx].u[0] = coord;
        group = subway3_train_control.flags & 3;
        coord = actor->animation->frame->world.t[1];
        subway3_trains[group].stop[car_idx].u[1] = coord;
        group = subway3_train_control.flags & 3;
        coord = actor->animation->frame->world.t[2];
        subway3_trains[group].stop[car_idx].u[2] = coord;
        group = subway3_train_control.flags & 3;
        objects = level_object_table();
        stop = subway3_trains[group].stop[car_idx].u;
        count = level_metadata.object_count;
        stop[1] = 0 - stop[1];
        found = 0;
        object_idx = 0;
        scan_objects = objects;
        if (count > 0)
        {
            do
            {
                candidate = level_object_from(scan_objects, object_idx)->actor;
                if (candidate && candidate->runtime_flags[2] == 7)
                {
                    candidate_id = candidate->identity;
                    objects = level_object_table();
                    linked = (sint16)(uint16)level_object_from(objects, candidate_id)->reference_id;
                    if (linked != -1 && level_object_from(objects, linked)->actor == actor)
                    {
                        actor = candidate;
                        found = 1;
                        actor->flags[1] = (uint8)(subway3_train_control.flags & 3);
                        break;
                    }
                }
                ++object_idx;
                count = level_metadata.object_count;
            } while ((sint32)object_idx < count);
        }
        ++car_idx;
    } while (found);
    group = subway3_train_control.flags & 3;
    subway3_trains[group].count = (uint8)car_idx;
    group = (subway3_train_control.flags & 3) + 1 & 3;
    subway3_train_control.flags = (uint8)(subway3_train_control.flags & 0xFC | group);
    return group;
}

static GAME_OBJECT *nearest(uint32 group, GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    GAME_OBJECT *best_actor = NULL;
    uint32 count;
    VEC4 pos;
    uint32 car_idx = 0;
    sint32 best_distance = 0x7FFFFFFF;
    FUNCTION_MARKER(0x80146C50, "FULL.SUBWAY3.OVL");
    movement = actor->movement;
    count = subway3_trains[group].count;
    pos.u[0] = movement->translation.cur[0].u[0];
    pos.u[1] = movement->translation.cur[0].u[1];
    pos.u[2] = movement->translation.cur[0].u[2];
    pos.u[3] = movement->translation.cur[0].u[3];
    if (count == 0)
        return 0;
    do
    {
        uint32 id = subway3_trains[group].actors[car_idx];
        LEVEL_OBJECT_TABLE objects = level_object_table();
        GAME_OBJECT *candidate = level_object_from(objects, id)->actor;
        if (candidate->flags[0] & 0x40)
        {
            VEC3 target;
            sint32 distance;
            target.u[0] = candidate->animation->frame->world.t[0];
            target.u[1] = candidate->animation->frame->world.t[1];
            target.u[2] = candidate->animation->frame->world.t[2];
            target.u[1] = 0 - target.u[1];
            distance = GameSysFuzzyMathXZDistance(&pos.xyz, &target);
            if (distance < best_distance)
            {
                best_distance = distance;
                best_actor = candidate;
            }
        }
        ++car_idx;
    } while (car_idx < count);
    return best_actor;
}

static uint32 nearest_flags(void)
{
    ACTOR_MOVEMENT *movement;
    uint32 flags;
    uint32 player_y;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *best_actor = NULL;
    uint32 best_gap = 0x7FFFFFFF, group = 0;
    FUNCTION_MARKER(0x80146DC4, "FULL.SUBWAY3.OVL");
    movement = player_actor->movement;
    flags = subway3_train_control.flags;
    (void)movement->translation.cur[0].u[0];
    player_y = movement->translation.cur[0].u[1];
    (void)movement->translation.cur[0].u[2];
    (void)movement->translation.cur[0].u[3];
    if (flags & 3)
    {
        objects = level_object_table();
        do
        {
            uint32 id = subway3_trains[group].root;
            GAME_OBJECT *candidate = level_object_from(objects, id)->actor;
            uint32 candidate_y, gap;
            (void)(uint32)candidate->animation->frame->world.t[0];
            candidate_y = candidate->animation->frame->world.t[1];
            (void)(uint32)candidate->animation->frame->world.t[2];
            candidate_y = 0 - candidate_y;
            gap = player_y - candidate_y;
            if ((sint32)gap < 0)
                gap = 0 - gap;
            if ((sint32)gap < (sint32)best_gap)
            {
                best_gap = gap;
                best_actor = candidate;
            }
            flags = subway3_train_control.flags;
            ++group;
        } while (group < (flags & 3));
    }
    return best_actor->flags[1];
}

static uint32 align(uint32 group)
{
    uint32 count, car_idx = 0;
    VEC3 lead;
    FUNCTION_MARKER(0x80147800, "FULL.SUBWAY3.OVL");
    if ((uint32)subway3_trains[group].count == 0)
        return 0;
    do
    {
        uint32 id = subway3_trains[group].actors[car_idx];
        LEVEL_OBJECT_TABLE objects = level_object_table();
        GAME_OBJECT *actor = level_object_from(objects, id)->actor;
        ACTOR_MOVEMENT *movement = actor->movement;
        movement->path_speed = actor->mode;
        if (car_idx)
        {
            VEC3 pos;
            pos.v[0] = lead.v[0] - subway3_trains[group].stop[0].u[0] + subway3_trains[group].stop[car_idx].u[0];
            pos.v[1] = lead.v[1];
            pos.v[2] = lead.v[2] - subway3_trains[group].stop[0].u[2] + subway3_trains[group].stop[car_idx].u[2];
            frame_set_position(actor->animation->frame, 0, &pos);
        }
        else
        {
            uint32 y;
            lead.v[0] = actor->animation->frame->world.t[0];
            y = actor->animation->frame->world.t[1];
            lead.v[2] = actor->animation->frame->world.t[2];
            lead.v[1] = 0 - y;
        }
        count = subway3_trains[group].count;
        ++car_idx;
    } while (car_idx < count);
    return 0;
}

static uint32 pace(uint32 group, uint8 fast)
{
    uint32 count;
    LEVEL_OBJECT_TABLE objects;
    uint32 car_idx = 0;
    FUNCTION_MARKER(0x801479AC, "FULL.SUBWAY3.OVL");
    if ((uint32)subway3_trains[group].count == 0)
        return 0;
    objects = level_object_table();
    do
    {
        uint32 id = subway3_trains[group].actors[car_idx];
        GAME_OBJECT *actor = level_object_from(objects, id)->actor;
        ACTOR_MOVEMENT *movement = actor->movement;
        movement->path_speed = (fast ? 7500 : 5000);
        count = subway3_trains[group].count;
        ++car_idx;
    } while (car_idx < count);
    return 0;
}

static uint32 activate(uint32 group, uint8 emit_event)
{
    uint32 count, car_idx = 0;
    VEC4 player_pos;
    ACTOR_MOVEMENT *player_movement;
    sint32 distance;
    FUNCTION_MARKER(0x80147A5C, "FULL.SUBWAY3.OVL");
    subway3_train_control.flags = (uint8)(subway3_train_control.flags & 0xF3 | (group & 3) << 2);
    if (subway3_trains[group].count)
    {
        do
        {
            uint32 id = subway3_trains[group].actors[car_idx];
            LEVEL_OBJECT_TABLE objects = level_object_table();
            GAME_OBJECT *actor = level_object_from(objects, id)->actor;
            FRAME *frame;
            ACTOR_MOVEMENT *movement;
            actor->flags[0] = (uint8)(actor->flags[0] | 8);
            frame = actor->animation->frame;
            frame_set_position(frame, NULL, &subway3_trains[group].stop[car_idx]);
            movement = actor->movement;
            movement->path_point = 0;
            movement = actor->movement;
            movement->path_reverse = 0;
            movement = actor->movement;
            movement->path_ticks = 0;
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFD);
            if (emit_event)
                SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
            count = subway3_trains[group].count;
            ++car_idx;
        } while (car_idx < count);
    }
    player_movement = player_actor->movement;
    player_pos.u[0] = player_movement->translation.cur[0].u[0];
    player_pos.u[1] = player_movement->translation.cur[0].u[1];
    player_pos.u[2] = player_movement->translation.cur[0].u[2];
    player_pos.u[3] = player_movement->translation.cur[0].u[3];
    distance = GameSysFuzzyMathXZDistance(&player_pos.xyz, &subway3_trains[group].stop[0]);
    if (((sint32)subway3_train_control.near_range) < distance)
        return pace(group, 0);
    return distance;
}

static uint32 deactivate(uint32 group)
{
    uint32 flags, count, car_idx = 0;
    FUNCTION_MARKER(0x80147C48, "FULL.SUBWAY3.OVL");
    flags = subway3_train_control.flags;
    if (flags & 0x40)
    {
        flags &= 0xBF;
        subway3_train_control.flags = (uint8)flags;
        pace(group, flags >> 5 & 1);
    }
    flags = subway3_train_control.flags;
    if (flags & 0x80)
    {
        subway3_train_control.flags = (uint8)(flags & 0x7F);
        GameCameraShakeStop(&subway3_camera_shake);
    }
    flags = subway3_train_control.audio_flags;
    if (flags & 1)
    {
        subway3_train_control.audio_flags = (uint8)(flags & 0xFE);
        SysStopSong(0, 24);
    }
    if ((uint32)subway3_trains[group].count == 0)
        return 0;
    do
    {
        uint32 id = subway3_trains[group].actors[car_idx];
        LEVEL_OBJECT_TABLE objects = level_object_table();
        GAME_OBJECT *actor = level_object_from(objects, id)->actor;
        FRAME *frame;
        actor->flags[0] = (uint8)(actor->flags[0] & 0xF7);
        frame = actor->animation->frame;
        frame_set_position(frame, NULL, &subway3_trains[group].stop[car_idx]);
        actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
        count = subway3_trains[group].count;
        ++car_idx;
    } while (car_idx < count);
    return 0;
}

static uint32 clear(uint32 group)
{
    uint32 count;
    LEVEL_OBJECT_TABLE objects;
    uint32 car_idx = 0;
    FUNCTION_MARKER(0x80147DC0, "FULL.SUBWAY3.OVL");
    count = subway3_trains[group].count;
    if (count == 0)
        return 1;
    objects = level_object_table();
    do
    {
        uint32 id = subway3_trains[group].actors[car_idx];
        GAME_OBJECT *actor = level_object_from(objects, id)->actor;
        if (actor->flags[0] & 0x40)
            return 0;
        ++car_idx;
    } while (car_idx < count);
    return 1;
}

static sint32 waypoint(VEC3 *pos)
{
    FUNCTION_MARKER(0x80147E60, "FULL.SUBWAY3.OVL");
    GAME_OBJECT *actor = subway3_tracked_actor;
    sint32 id = actor->identity;
    sint32 node_idx = actor->state->node;
    uint32 auxiliary;
    uint8 *path;
    if (!LevelGetPathInfo(id, &auxiliary, &path))
    {
        /* authorized repair: reject an unproduced required path pointer */
        DEBUG_OUTPUT(fprintf(stderr, "SF SUBWAY3 80147E60: invalid path identity %d\n", id));
        abort();
    }
    sint32 next = npc_path_node(path, node_idx)->selector[0];
    if (next != -1)
        node_idx = next;
    NPC_PATH_POINT *point = npc_path_node(path, node_idx);
    pos->u[0] = point->position[0];
    pos->u[1] = point->position[1];
    sint32 z = point->position[2];
    pos->u[2] = z;
    return z;
}

static uint32 subway3_group_near(uint32 group, const VEC3 *pos)
{
    FUNCTION_MARKER(0x80147F08, "FULL.SUBWAY3.OVL");
    uint32 actor_id = subway3_trains[group].actors[(uint32)subway3_trains[group].count - 1];
    LEVEL_OBJECT_TABLE table = level_object_table();
    GAME_OBJECT *actor = level_object_from(table, actor_id)->actor;
    VEC3 origin;
    origin.u[0] = actor->animation->frame->world.t[0];
    uint32 y = actor->animation->frame->world.t[1];
    origin.u[2] = actor->animation->frame->world.t[2];
    origin.u[1] = 0 - y;
    VEC3 point;
    waypoint(&point);
    uint32 negative = ((point.u[0] - subway3_side_points[0][0]) * subway3_track_axis.v[0] + (point.u[2] - subway3_side_points[0][1]) * subway3_track_axis.v[2]) >> 31;
    if (!group && negative || group == 1 && !negative)
        return 0;
    if (actor != nearest(group, subway3_tracked_actor))
        return 1;
    uint32 distance;
    EGSGeometry_GetFuzzyXZDistancePoint2Point(&origin, pos, &distance);
    return (sint32)distance < 320;
}

static uint32 track(void)
{
    FUNCTION_MARKER(0x801480AC, "FULL.SUBWAY3.OVL");
    return chase(subway3_tracked_actor);
}

static uint32 chase(GAME_OBJECT *entry_actor)
{
    FUNCTION_MARKER(0x801480B4, "FULL.SUBWAY3.OVL");
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *movement;
    VEC4 pos;
    uint32 actor_id, blocked, flags, train_flags, result;
    uint32 x, z, axis_z, group, other_group;
    uint8 in_region, in_lane, have_position = 0;
    sint32 prev_side;
    if ((sint16)entry_actor->parameters->health > 0 && (uint8)((uint32)randPSX()) == 0)
        random_voice_play_once(&subway3_random_voices[0], subway3_tracked_actor, 0);
    result = subway3_region_flags & 8;
    if (result != 0)
        return result;
    actor = subway3_tracked_actor;
    if ((sint16)actor->parameters->health <= 0)
        in_region = 1;
    else
    {
        movement = actor->movement;
        if (movement)
        {
            pos.u[0] = movement->translation.cur[0].u[0];
            pos.u[1] = movement->translation.cur[0].u[1];
            pos.u[2] = movement->translation.cur[0].u[2];
            pos.u[3] = movement->translation.cur[0].u[3];
            have_position = 1;
            EGSGeometry_IsIntersectXZPoint2UnrotBox(&pos.xyz, subway3_actor_region_bounds, 0, &in_region);
        }
        else
            in_region = 0;
    }
    train_flags = subway3_train_control.flags;
    flags = subway3_region_flags;
    flags = flags & 0xF7 | (in_region & 1) << 3;
    subway3_region_flags = (uint8)flags;
    result = flags & 8;
    subway3_train_control.flags = (uint8)(train_flags & 0xDF | (in_region & 1) << 5);
    if (result != 0)
        return result;
    movement = player_actor->movement;
    actor = subway3_tracked_actor;
    (void)movement->translation.cur[0].u[0];
    (void)movement->translation.cur[0].u[1];
    (void)movement->translation.cur[0].u[2];
    (void)movement->translation.cur[0].u[3];
    actor->state->memory_ticks = 0x7FFF;
    if (!have_position)
    {
        /* inactive NPCs retain their position in the model transform */
        ANIMATION *anim = actor->animation;
        FRAME *frame = anim ? anim->frame : NULL;
        if (!frame)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: SUBWAY3 side classification requires actor position\n"));
            abort();
        }
        pos.u[0] = frame->world.t[0];
        pos.u[2] = frame->world.t[2];
    }
    x = pos.u[0];
    z = pos.u[2];
    axis_z = subway3_track_axis.v[2];
    flags = subway3_region_flags;
    prev_side = (sint32)(flags << 30) >> 30;
    flags = flags & 0xFC | ((x - subway3_side_points[0][0]) * subway3_track_axis.v[0] + (z - subway3_side_points[0][1]) * axis_z) >> 31;
    subway3_region_flags = (uint8)flags;
    if (flags & 1)
    {
        if ((sint32)((x - subway3_side_points[1][0]) * subway3_track_axis.v[0] + (z - subway3_side_points[1][1]) * axis_z) > 0)
            in_lane = 1;
        else
        {
            in_lane = (sint32)((x - subway3_side_points[2][0]) * subway3_track_axis.v[0] + (z - subway3_side_points[2][1]) * axis_z) <= 0;
        }
    }
    else
    {
        if ((sint32)((x - subway3_side_points[3][0]) * subway3_track_axis.v[0] + (z - subway3_side_points[3][1]) * axis_z) < 0)
            in_lane = 1;
        else
        {
            in_lane = (sint32)((x - subway3_side_points[4][0]) * subway3_track_axis.v[0] + (z - subway3_side_points[4][1]) * axis_z) >= 0;
        }
    }
    subway3_train_control.flags = (uint8)(in_lane ? (uint32)subway3_train_control.flags | 0x20 : (uint32)subway3_train_control.flags & 0xDF);
    flags = subway3_region_flags;
    if ((uint8)prev_side != (sint32)(flags << 30) >> 30 || flags & 4)
    {
        group = (flags & 3) != 0;
        other_group = group == 0;
        if ((uint8)clear(group))
        {
            deactivate(group);
            actor_id = subway3_trains[other_group].actors[0];
            actor = level_object_at(actor_id)->actor;
            if (!(actor->flags[0] & 8))
                activate(other_group, 1);
            flags = subway3_region_flags;
            result = flags & 0xFB;
            if (flags & 4)
            {
                actor = subway3_tracked_actor;
                subway3_region_flags = (uint8)result;
                return NPCSetChaseStopFlag(actor->identity, 0);
            }
            return result;
        }
        blocked = (uint8)subway3_group_near(group, &pos.xyz);
        flags = subway3_region_flags;
        flags = flags & 0xF8 | prev_side & 3 | (blocked & 1) << 2;
        actor = subway3_tracked_actor;
        subway3_region_flags = (uint8)flags;
        return NPCSetChaseStopFlag(actor->identity, blocked);
    }
    result = flags & 3;
    if (!(subway3_train_control.flags & 0x20))
    {
        if (!(subway3_tracked_actor->state->flags & 0x80000))
            return result;
    }
    group = result == 0;
    if ((uint8)clear(group) == 0)
    {
        result = (uint8)subway3_group_near(group, &pos.xyz);
        if (result != 0)
            return result;
    }
    if (player_aim.mode)
        blocked = 0;
    else
        blocked = (sint16)subway3_tracked_actor->state->player_distance >= 3201;
    if (blocked == 0)
        subway3_train_control.flags = (uint8)(subway3_train_control.flags & 0xDF);
    return NPCSetChaseStopFlag(subway3_tracked_actor->identity, blocked);
}

static void killed(sint16 identity, sint16 context)
{
    FUNCTION_MARKER(0x80148618, "FULL.SUBWAY3.OVL");
    {
        finish(identity, level_mission.failure_pending);
        return;
    }
}

static uint32 finish(sint16 identity, uint32 pending)
{
    FUNCTION_MARKER(0x80148620, "FULL.SUBWAY3.OVL");
    MISSION_OBJECTIVE_STATE *objectives;
    if (pending != 0)
        return pending;
    if (npc_population.scripted[0] != identity)
        return identity;
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        if ((objectives->objectives_active & 1) == 0)
            LevelObjectiveAdd(0, -1, 0);
        objectives = mission_objectives_active;
        objectives->objectives_completed |= 1;
    }
    return LevelDoEOL(0);
}

static uint32 report(sint16 context)
{
    FUNCTION_MARKER(0x801486A8, "FULL.SUBWAY3.OVL");
    return InwhouseTimerEndCallback(context, level_mission.failure_pending);
}

static uint32 InwhouseTimerEndCallback(sint16 context, uint32 pending)
{
    FUNCTION_MARKER(0x801486B0, "FULL.SUBWAY3.OVL");
    if (pending != 0)
        return pending;
    if (context == 19 || context == 16)
        return LevelMissionFailed(0, -2, 0);
    return 16;
}

static sint32 voice(void)
{
    FUNCTION_MARKER(0x801486F8, "FULL.SUBWAY3.OVL");
    return SysPlayXA(225, subway3_tracked_actor, 0);
}

static const TIMER_CALLBACK voice_timer = {.kind = TIMER_CALLBACK_SINT32, .function.sint32_function = voice};

static intptr schedule(void)
{
    FUNCTION_MARKER(0x80148724, "FULL.SUBWAY3.OVL");
    /* positive ticks define every returned carrier before it is read */
    return (intptr)SysExeTickQueueTimer(&voice_timer, 20, 0, 0);
}

static const MOVIE_RESUME_CALLBACK continuation = {.kind = MOVIE_RESUME_INTPTR, .invoke.intptr_function = schedule};

static sint32 iElectronicStopShockSnd(void)
{
    FUNCTION_MARKER(0x80148750, "FULL.SUBWAY3.OVL");
    return SysStopSong(0, 24);
}

static uint32 iSubway3Init(uint32 phase)
{
    const char *label;
    FUNCTION_MARKER(0x80148774, "FULL.SUBWAY3.OVL");
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 object_idx = 0;
    LEVEL_OBJECT_TABLE table;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    uint32 kind, definition_idx;
    subway3_tracked_actor = NULL;
    subway3_region_flags = (uint8)((subway3_region_flags | 2) & 0xF2);
    configure(12800, 6400, 120, 13, 7);
    subway3_train_control.flags = (uint8)((subway3_train_control.flags | 16) & 0xDF);
    SysStopSong(0, 24);
    subway3_track_axis.v[0] = 0xFFFF29AF;
    subway3_track_axis.v[1] = 0;
    subway3_track_axis.v[2] = 31884;
    GTEMath_VectorNormal(&subway3_track_axis, &subway3_track_axis);
    LevelObjectiveAdd(0, -1, mission_objectives_restore(&subway3_objective_states[0], 0));
    objectives = mission_objectives_active;
    if (objectives != 0)
    {
        objectives->conditions_active |= 1;
    }
    if (phase == 3)
        schedule();
    else
        movie_resume_callback = &continuation;
    damage_on_death(killed);
    LevelSetObjectiveInstructionsCallback(&subway3_completion_callback);
    WeaponSetTaserHitNpcCallback(&subway3_fired_callback);
    while ((sint32)object_idx < ((sint32)level_metadata.object_count))
    {
        table = level_object_table();
        desc = level_object_from(table, object_idx);
        actor = desc->actor;
        kind = 666;
        if (object_idx != 666)
        {
            definition_idx = desc->definition_index;
            kind = ((uint16)level_definition_read(definition_idx).classification);
        }
        if (actor != 0 && actor->runtime_flags[2] == 7)
        {
            desc = level_object_at(actor->identity);
            if (desc->reference_id == 0xFFFFFFFF)
                train_register_chain(actor);
            else
                ObjectMakeMinimumBox(actor, 430, 32, 32);
        }
        else if ((sint16)kind == 2)
            subway3_tracked_actor = actor;
        object_idx += 1;
    }
    activate(0, 1);
    actor = subway3_tracked_actor;
    if (actor != 0)
    {
        uint16 identity = actor->identity;
        label = interface_character_names[INTERFACE_CHARACTER_ARAMOV];
        interface_radar.primary_label = label;
        npc = actor->state;
        npc_population.scripted[0] = (sint16)identity;
        npc->policy = (uint8)9;
        NPCSetAwarenessLevel(subway3_tracked_actor, 2, 1, 0);
        actor = subway3_tracked_actor;
        actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 1);
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER subway3_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = iSubway3Init};

const LEVEL_COMPLETION_CALLBACK subway3_completion_callback = {LEVEL_COMPLETION_SIGNED, {.signed_call = iElectronicStopShockSnd}};
