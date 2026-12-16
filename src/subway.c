#include "common.h"
#include "particle.h"
#include "damage.h"
#include "object.h"
#include "interface.h"
#include "level.h"
#include "mission.h"
#include "target.h"
#include "geometry.h"
#include "movie.h"
#include "midi.h"
#include "events.h"

static const MOVIE_RESUME_CALLBACK continuation;
#include "runtime.h"

static const OBJECT_RESULT_CALLBACK subway_bomb_action;
static const OBJECT_SETTING_CALLBACK subway_setting_callback;
#include "weapon.h"
#include "player.h"
#include "game.h"
#include "pad.h"
#include "text.h"
#include "npc.h"
#include "subway.h"

static MOVIE_REQUEST subway_movie_request;
static uint32 subway_movie_index;
static const char *const subway_movie_paths[33] = {
    "\\SOL\\INTRO", "\\SOL\\SUBWAY", "\\EOL\\SUBWAY", "\\EOL\\SUBWAY2", "\\EOL\\SUBWAY3", "\\SOL\\PARK", "\\SOL\\PARK2", "\\EOL\\PARK2", "\\SOL\\MUSEUM", "\\CUT\\MUSEUM", "\\EOL\\MUSEUM", "\\CUT\\MUSEUM2", "\\SOL\\BASEEXT", "\\SOL\\CHOPPER", "\\EOL\\CHOPPER", "\\EOL\\BASEEXT2", "\\SOL\\CHURCH", "\\EOL\\CHURCH", "\\CUT\\CHURCH2", "\\EOL\\CHURCH2", "\\CUT\\CATACOMB", "\\CUT\\CAT2", "\\EOL\\CATACOMB", "\\SOL\\WHOUSE", "\\CUT\\WHOUSE", "\\SOL\\WHOUSE2", "\\EOL\\WHOUSE2", "\\EOL\\INWHOUSE", "\\EOL\\CAVE", "\\EOL\\CAVE2", "\\CUT\\SILO", "\\CUT\\SILO2", "\\EOL\\SILO",
};

SUBWAY_TRAIN subway_trains[2];
TRAIN_CONTROL subway_train_control;
uint32 subway_zoom_object;
static uint8 subway_level_flags = 0;

typedef struct
{
    TEXTURE_ANIMATION *animation;
    uint8 active;
} SUBWAY_TEXTURE_STATE;

static SUBWAY_TEXTURE_STATE subway_texture_animations[2];

static uint32 animate(void);
static uint32 activate(uint32 active);
static uint32 freeze(void);
static uint32 deactivate(uint32 active);
static uint32 configure(uint32 near_range, uint32 far_range, sint32 intensity, sint32 falloff, sint32 depth_shift);
static uint32 nearest_flags(void);
static uint32 park(uint32 group, uint8 emit_event);
static uint32 suspend(uint8 force);
static uint32 resume(void);
static sint32 noop(void);
static void bomb_hit(sint16 object_index, sint16 other);
static uintptr chain(GAME_OBJECT *actor, sint16 context);
static void hit(sint16 entity_index, sint16 context);
static uint32 progress(void);
static uint32 report(uint32 pending);
static sint32 silence(void);
static const char *instructions(void);
static uint32 defused(sint16 entity_index);
static uint32 switch_action(sint16 object_index);
static uint32 radio(sint16 object_index);
static uint32 trigger(sint16 entity_index);
static uint32 advance(void);
static uint32 environment(sint16 entity_index);
static const char *locked(sint16 event);
static const char *describe(sint16 object_index, sint16 event);

void subway_trains_reset(void)
{
    for (uint32 group = 0; group < 2; ++group)
    {
        subway_trains[group] = (SUBWAY_TRAIN){0};
    }
    subway_train_control = (TRAIN_CONTROL){0};
}

static const INTERACTION_TEXT_CALLBACK locked_text;
static const INTERACTION_TEXT_CALLBACK use_text;

static const char subway_kravitch_name[] = "Kravitch";
static const char subway_communications_array_text[] = "Communications array";
static const char subway_cbdc_agent_text[] = "CBDC Agent";

typedef struct
{
    GAME_OBJECT *actor;
    VEC3 position;
} SUBWAY_MARKER;

static SUBWAY_MARKER subway_marker;
static const char objective_instruction_text[] = "Press START to see objectives";

void subway_module_reset(void)
{
    subway_level_flags = 0;
    subway_zoom_object = 0;
    subway_marker = (SUBWAY_MARKER){0};
    subway_movie_request = (MOVIE_REQUEST){0};
    subway_movie_index = 0;
    subway_texture_animations[0].active = 0;
    subway_texture_animations[1].active = 0;
}

static const TEXTURE_POINT subway_texture_destination0[1] = {
    {640, 0},
};

static const TEXTURE_POINT subway_texture_frames0[4] = {
    {656, 0 },
    {672, 0 },
    {688, 0 },
    {640, 32},
};

static const TEXTURE_POINT subway_texture_destination1[1] = {
    {640, 96},
};

static const TEXTURE_POINT subway_texture_frames1[4] = {
    {672, 32},
    {656, 96},
    {640, 64},
    {656, 64},
};

static uint32 train_register_chain(GAME_OBJECT *actor);
static sint32 subway_actor_height_mode(uint32 object_idx);
static uintptr subway_marker_poll(GAME_OBJECT *actor);
static const TIMER_CALLBACK subway_marker_timer;
static uint32 iObjectDoMovieEx(void);
static const PROGRAM_TRANSITION_CALLBACK subway_movie_ready;
static uint32 subway_marker_show(GAME_OBJECT *actor, const VEC3 *pos);
static uint32 iSubwayInit(void);

static uint32 animate(void)
{
    FUNCTION_MARKER(0x80146C18, "FULL.SUBWAY.OVL");
    return activate(subway_texture_animations[0].active);
}

static uint32 activate(uint32 active)
{
    uint32 result;
    FUNCTION_MARKER(0x80146C20, "FULL.SUBWAY.OVL");
    if (active == 0)
    {
        EGSDisplayStartTextureAnimation(subway_texture_animations[0].animation);
        subway_texture_animations[0].active = 1;
    }
    result = subway_texture_animations[1].active;
    if (result == 0)
    {
        EGSDisplayStartTextureAnimation(subway_texture_animations[1].animation);
        result = 1;
        subway_texture_animations[1].active = (uint8)result;
    }
    return result;
}

static uint32 freeze(void)
{
    FUNCTION_MARKER(0x80146C88, "FULL.SUBWAY.OVL");
    return deactivate(subway_texture_animations[0].active);
}

static uint32 deactivate(uint32 active)
{
    uint32 result;
    FUNCTION_MARKER(0x80146C90, "FULL.SUBWAY.OVL");
    if (active != 0)
    {
        EGSDisplayStopTextureAnimation(subway_texture_animations[0].animation);
        subway_texture_animations[0].active = 0;
    }
    result = subway_texture_animations[1].active;
    if (result != 0)
    {
        result = EGSDisplayStopTextureAnimation(subway_texture_animations[1].animation);
        subway_texture_animations[1].active = 0;
    }
    return result;
}

static uint32 configure(uint32 near_range, uint32 far_range, sint32 intensity, sint32 falloff, sint32 depth_shift)
{
    FUNCTION_MARKER(0x80146CF0, "FULL.SUBWAY.OVL");
    uint32 flags;
    flashlight_init(&subway_flashlight);
    flashlight_set_params(&subway_flashlight, intensity, falloff, depth_shift);
    flags = subway_train_control.flags;
    subway_flashlight.threshold = 40;
    subway_train_control.near_range = near_range;
    subway_train_control.far_range = far_range;
    subway_train_control.flags = (uint8)(flags & 0xEC);
    return 40;
}

static uint32 train_register_chain(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80146DA0, "FULL.SUBWAY.OVL");
    uint32 flags, group, car_idx = 0, actor_id, coord, object_idx, found;
    uint32 *stop;
    GAME_OBJECT *candidate;
    LEVEL_OBJECT_TABLE table, scan_objects;
    sint32 count, candidate_id, reference_id;
    flags = subway_train_control.flags & 0xF3;
    subway_train_control.flags = (uint8)flags;
    actor_id = (uint16)actor->identity;
    subway_trains[flags & 3].root = (uint16)actor_id;
    actor->flags[1] = (uint8)(subway_train_control.flags & 3);
    do
    {
        group = subway_train_control.flags & 3;
        actor_id = (uint16)actor->identity;
        subway_trains[group].actors[car_idx] = (uint16)actor_id;
        group = subway_train_control.flags & 3;
        coord = actor->animation->frame->world.t[0];
        subway_trains[group].stop[car_idx].u[0] = coord;
        group = subway_train_control.flags & 3;
        coord = actor->animation->frame->world.t[1];
        subway_trains[group].stop[car_idx].u[1] = coord;
        group = subway_train_control.flags & 3;
        coord = actor->animation->frame->world.t[2];
        subway_trains[group].stop[car_idx].u[2] = coord;
        group = subway_train_control.flags & 3;
        table = level_object_table();
        stop = subway_trains[group].stop[car_idx].u;
        count = level_metadata.object_count;
        stop[1] = 0 - stop[1];
        found = 0;
        object_idx = 0;
        scan_objects = table;
        if (count > 0)
        {
            do
            {
                candidate = level_object_from(scan_objects, object_idx)->actor;
                if (candidate && candidate->runtime_flags[2] == 7)
                {
                    candidate_id = candidate->identity;
                    table = level_object_table();
                    reference_id = (sint16)(uint16)level_object_from(table, candidate_id)->reference_id;
                    if (reference_id != -1 && level_object_from(table, reference_id)->actor == actor)
                    {
                        actor = candidate;
                        found = 1;
                        actor->flags[1] = (uint8)(subway_train_control.flags & 3);
                        break;
                    }
                }
                object_idx += 1;
                count = level_metadata.object_count;
            } while ((sint32)object_idx < count);
        }
        car_idx += 1;
    } while (found);
    group = subway_train_control.flags & 3;
    subway_trains[group].count = (uint8)car_idx;
    group = (subway_train_control.flags & 3) + 1 & 3;
    subway_train_control.flags = (uint8)(subway_train_control.flags & 0xFC | group);
    return group;
}

static uint32 nearest_flags(void)
{
    ACTOR_MOVEMENT *movement;
    uint32 flags;
    uint32 player_y;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *best_actor = NULL;
    uint32 best_gap = 0x7FFFFFFF, group = 0;
    FUNCTION_MARKER(0x80146FF8, "FULL.SUBWAY.OVL");
    movement = player_actor->movement;
    flags = subway_train_control.flags;
    (void)movement->translation.cur[0].u[0];
    player_y = movement->translation.cur[0].u[1];
    (void)movement->translation.cur[0].u[2];
    (void)movement->translation.cur[0].u[3];
    if (flags & 3)
    {
        objects = level_object_table();
        do
        {
            uint32 id = subway_trains[group].root;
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
            flags = subway_train_control.flags;
            ++group;
        } while (group < (flags & 3));
    }
    return best_actor->flags[1];
}

uint32 TRAINObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80147144, "FULL.SUBWAY.OVL");
    /* complete event handler with typed private outputs */
    LEVEL_OBJECT_TABLE table;
    LEVEL_OBJECT_DESCRIPTOR *row;
    GAME_OBJECT *actor, *other;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    FRAME *frame, *shake_frame;
    uint32 definition_idx, reference_id, car_id, flags, object_idx, subject_idx, group;
    sint32 health;
    VEC3 player_pos, actor_pos, other_pos;
    uint8 changed = 0;
    sint32 id, dy, distance;
    uint32 type = 666, kind;
    object_idx = event->owner;
    table = level_object_table();
    actor = level_object_from(table, object_idx)->actor;
    id = actor->identity;
    if (id != 666)
    {
        definition_idx = level_object_from(table, id)->definition_index;
        type = ((uint16)level_definition_read(definition_idx).classification);
    }
    kind = event->kind;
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
            actor->runtime_flags[1] = (uint8)150;
            return 150;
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
        case 18:
            if (actor->flags[0] & 8)
                return type << 16;
            if ((sint16)type != 30)
                return (sint32)(sint16)type;
            return suspend(0);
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
            return kind - 2 < 41 ? 0x801479F4 : (kind - 2) << 2;
    }
    if (!actor->movement || !(actor->flags[0] & 8))
        return 0;
    group = actor->flags[1];
    if (group != nearest_flags())
        goto update_animation;
    id = actor->identity;
    table = level_object_table();
    row = level_object_from(table, id);
    if (row->reference_id == 0xFFFFFFFF)
    {
        other = player_actor;
        player_pos.u[0] = other->animation->frame->world.t[0];
        player_pos.u[1] = other->animation->frame->world.t[1];
        player_pos.u[2] = other->animation->frame->world.t[2];
        flags = subway_train_control.flags;
        player_pos.u[1] = 0 - player_pos.u[1];
        if (flags & 0x40)
            goto update_animation;
        car_id = subway_trains[actor->flags[1]].actors[(uint32)subway_trains[actor->flags[1]].count - 1];
        frame = actor->animation->frame;
        other = level_object_from(table, car_id)->actor;
        actor_pos.u[0] = frame->world.t[0];
        actor_pos.u[1] = frame->world.t[1];
        actor_pos.u[2] = frame->world.t[2];
        actor_pos.u[1] = 0 - actor_pos.u[1];
        other_pos.u[0] = other->animation->frame->world.t[0];
        other_pos.u[1] = other->animation->frame->world.t[1];
        other_pos.u[2] = other->animation->frame->world.t[2];
        dy = player_pos.u[1] - actor_pos.u[1];
        other_pos.u[1] = 0 - other_pos.u[1];
        if (dy < 0)
            dy = 0 - (uint32)dy;
        if (dy >= 1120)
            goto update_animation;
        distance = GameSysFuzzyMathXZDistance(&player_pos, &actor_pos);
        if (distance >= (sint32)subway_train_control.near_range)
            goto update_animation;
        if (distance >= GameSysFuzzyMathXZDistance(&player_pos, &other_pos))
            goto update_animation;
        flags = subway_train_control.flags;
        subway_train_control.flags = (uint8)(flags | 0x40);
        if (!((flags | 0x40) & 0x80) && subway_level_flags & 8)
        {
            subway_train_control.flags = (uint8)(flags | 0xC0);
            car_id = subway_trains[actor->flags[1]].actors[2];
            table = level_object_table();
            other = level_object_from(table, car_id)->actor;
            shake_frame = other->animation->frame;
            GameCameraShakeStart(&subway_camera_shake, -1, 1, &camera_train_shake_amplitude, shake_frame, NULL, (intptr)shake_frame);
        }
        subway_train_control.audio_flags = (uint8)(subway_train_control.audio_flags | 1);
        SysPlaySong(0, 24, 0, 0);
        subway_train_control.lead_frame = frame;
        flashlight_set_matrix(&subway_flashlight, &frame->world, 0);
        flashlight_on(&subway_flashlight);
    }
    else
    {
        if (!(subway_train_control.flags & 0x40))
            goto update_animation;
        group = actor->flags[1];
        car_id = subway_trains[group].actors[(uint32)subway_trains[group].count - 1];
        other = level_object_from(table, car_id)->actor;
        if (other != actor)
            goto update_animation;
        car_id = subway_trains[group].actors[0];
        other = level_object_from(table, car_id)->actor;
        frame = other->animation->frame;
        other_pos.u[0] = frame->world.t[0];
        other_pos.u[1] = frame->world.t[1];
        other_pos.u[2] = frame->world.t[2];
        other_pos.u[1] = 0 - other_pos.u[1];
        actor_pos.u[0] = actor->animation->frame->world.t[0];
        actor_pos.u[1] = actor->animation->frame->world.t[1];
        actor_pos.u[2] = actor->animation->frame->world.t[2];
        actor_pos.u[1] = 0 - actor_pos.u[1];
        other = player_actor;
        player_pos.u[0] = other->animation->frame->world.t[0];
        player_pos.u[1] = other->animation->frame->world.t[1];
        player_pos.u[2] = other->animation->frame->world.t[2];
        dy = 0 - player_pos.u[1] - actor_pos.u[1];
        player_pos.u[1] = 0 - player_pos.u[1];
        if (dy < 0)
            dy = 0 - (uint32)dy;
        if (dy < 1120)
        {
            distance = GameSysFuzzyMathXZDistance(&player_pos, &actor_pos);
        }
        else
            distance = subway_train_control.near_range + 1;
        if (dy < 1120)
        {
            if (distance < (sint32)subway_train_control.far_range)
                goto update_animation;
            if (distance >= GameSysFuzzyMathXZDistance(&player_pos, &other_pos))
                goto update_animation;
        }
        flags = subway_train_control.flags;
        subway_train_control.flags = (uint8)(flags & 0xBF);
        if (flags & 0x80)
        {
            subway_train_control.flags = (uint8)(flags & 0x3F);
            GameCameraShakeStop(&subway_camera_shake);
        }
        subway_train_control.audio_flags = (uint8)(subway_train_control.audio_flags & 0xFE);
        SysStopSong(0, 24);
        flashlight_off(&subway_flashlight);
    }
update_animation:
    PathHandleEx(actor, 2, 0, -1, -1, &changed);
    id = actor->identity;
    table = level_object_table();
    if (level_object_from(table, id)->reference_id == 0xFFFFFFFF && changed)
    {
        park(actor->flags[1], 0);
    }
    if (actor->flags[0] & 8)
    {
        id = actor->identity;
        return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
    }
    return 0;
}

static uint32 park(uint32 group, uint8 emit_event)
{
    uint32 count, car_idx = 0;
    FUNCTION_MARKER(0x80147A18, "FULL.SUBWAY.OVL");
    if ((uint32)subway_trains[group].count == 0)
        return 0;
    do
    {
        uint32 id = subway_trains[group].actors[car_idx];
        LEVEL_OBJECT_TABLE objects = level_object_table();
        GAME_OBJECT *actor = level_object_from(objects, id)->actor;
        FRAME *frame;
        ACTOR_MOVEMENT *movement;
        actor->flags[0] = (uint8)(actor->flags[0] | 8);
        frame = actor->animation->frame;
        frame_set_position(frame, NULL, &subway_trains[group].stop[car_idx]);
        movement = actor->movement;
        movement->path_point = 0;
        movement = actor->movement;
        movement->path_reverse = 0;
        movement = actor->movement;
        movement->path_ticks = 0;
        if (emit_event)
            SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
        count = subway_trains[group].count;
        ++car_idx;
    } while (car_idx < count);
    return 0;
}

static uint32 suspend(uint8 force)
{
    uint32 flags, result, audio_flags, group = 0;
    FUNCTION_MARKER(0x80147B68, "FULL.SUBWAY.OVL");
    flags = subway_train_control.flags;
    result = flags & 0x3F;
    if (flags & 0x10)
        return result;
    subway_train_control.flags = (uint8)result;
    audio_flags = subway_train_control.audio_flags;
    flags = result | 0x10;
    subway_train_control.flags = (uint8)flags;
    subway_train_control.audio_flags = (uint8)(audio_flags & 0xFE);
    if ((flags & 3) == 0)
        return 0;
    do
    {
        uint8 emit_event = 0;
        if (force)
            emit_event = 1;
        else
        {
            uint32 id = subway_trains[group].actors[0];
            LEVEL_OBJECT_TABLE objects = level_object_table();
            GAME_OBJECT *actor = level_object_from(objects, id)->actor;
            if ((actor->flags[0] & 8) == 0)
                emit_event = 1;
        }
        park(group, emit_event);
        flags = subway_train_control.flags;
        ++group;
    } while (group < (flags & 3));
    return 0;
}

static uint32 resume(void)
{
    FUNCTION_MARKER(0x80147C68, "FULL.SUBWAY.OVL");
    uint32 flags = subway_train_control.flags;
    uint32 group, car_idx, count, engaged = flags & 0x40;
    if ((flags & 0x10) == 0)
        return engaged;
    if (engaged)
    {
        subway_train_control.flags = (uint8)(flags & 0xBF);
        flags = subway_train_control.flags;
    }
    if (flags & 0x80)
    {
        subway_train_control.flags = (uint8)(flags & 0x7F);
        GameCameraShakeStop(&subway_camera_shake);
    }
    flags = subway_train_control.flags & 0xEF;
    subway_train_control.flags = (uint8)flags;
    group = 0;
    if ((flags & 3) == 0)
        return 0;
    do
    {
        count = subway_trains[group].count;
        car_idx = 0;
        if (count > 0)
        {
            do
            {
                uint32 actor_id = subway_trains[group].actors[car_idx];
                GAME_OBJECT *entity = level_object_at(actor_id)->actor;
                entity->flags[0] = (uint8)(entity->flags[0] & 0xF7);
                count = subway_trains[group].count;
                ++car_idx;
            } while ((sint32)car_idx < count);
        }
        count = subway_train_control.flags & 3;
        ++group;
    } while ((sint32)group < count);
    return 0;
}

static sint32 subway_actor_height_mode(uint32 object_idx)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 y;
    FUNCTION_MARKER(0x80147D88, "FULL.SUBWAY.OVL");
    if (object_idx == 0xFFFFFFFF)
        return 0;
    desc = level_object_at(object_idx);
    /* preserve all three original coordinate reads */
    (void)desc->actor->animation->frame->world.t[0];
    y = desc->actor->animation->frame->world.t[1];
    (void)desc->actor->animation->frame->world.t[2];
    y = 0 - y;
    return (sint32)y < 1210 ? 3 : 1;
}

static sint32 noop(void)
{
    FUNCTION_MARKER(0x80147D90, "FULL.SUBWAY.OVL");
    /* the 7d9c block is reached by 7d88 and lives in that native body */
    return 0;
}

static void bomb_hit(sint16 object_index, sint16 other)
{
    uint32 flags;
    FUNCTION_MARKER(0x80147E48, "FULL.SUBWAY.OVL");
    if ((uint32)other != player_actor_index)
    {
        (void)player_actor_index;
        return;
    }
    flags = subway_level_flags;
    if ((flags & 0x10) == 0 && ((sint16)level_metadata.selected_level) == 0 && object_index != 666)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        uint32 definition_idx = level_object_from(objects, object_index)->definition_index;
        LEVEL_DEFINITION_TABLE types = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(types, definition_idx).classification) == 53)
        {
            const char *message = subway_cbdc_agent_text;
            subway_level_flags = (uint8)(flags | 0x10);
            TextAddMarker(object_index, message, 40, (TEXT_GLYPH_BUFFER){0});
        }
    }
    ObjectBombDamagedCallback(object_index);
    {
        mission_warning(object_index);
        return;
    }
}

static uintptr chain(GAME_OBJECT *actor, sint16 context)
{
    FUNCTION_MARKER(0x80147F5C, "FULL.SUBWAY.OVL");
    uintptr reply = actor->flags[0] & 0x80;
    VEC3 origin, pos;
    VIEW *scene;
    CAMERA *camera;
    LIST_NODE *node;
    if (reply != 0)
        return reply;
    origin.u[0] = actor->animation->frame->world.t[0];
    origin.u[1] = actor->animation->frame->world.t[1];
    camera = &game_camera;
    origin.u[2] = actor->animation->frame->world.t[2];
    origin.u[1] = 0 - origin.u[1];
    if (!CameraGetDisplay(camera, &scene))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: SUBWAY nearby query requires a scene resource\n"));
        abort();
    }
    reply = (uintptr)scene;
    for (node = scene->scene; node; node = node->next)
    {
        ANIMATION *anim = node->value;
        FRAME *frame = anim->frame;
        uint32 id = (uint16)anim->sort_mode & 0x3FF;
        reply = (uintptr)anim;
        if ((uint16)anim->sort_mode & 0x2000)
        {
            reply = 666;
            if (actor->identity != id)
            {
                reply = id << 2;
                if (id != 666)
                {
                    LEVEL_OBJECT_DESCRIPTOR *row = level_object_at(id);
                    uint32 definition_idx = row->definition_index;
                    LEVEL_DEFINITION_TABLE types = level_definition_table();
                    reply = 77;
                    if (((sint16)(uint16)level_definition_read_from(types, definition_idx).classification) == 77)
                    {
                        GAME_OBJECT *candidate = row->actor;
                        sint16 health = (sint16)candidate->parameters->health;
                        reply = (uint32)(sint32)health;
                        if (health > 0)
                        {
                            uint32 distance;
                            pos.u[0] = frame->world.t[0];
                            pos.u[1] = frame->world.t[1];
                            pos.u[2] = frame->world.t[2];
                            pos.u[1] = 0 - pos.u[1];
                            EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &origin, &distance);
                            reply = (sint32)distance < 32;
                            if (reply != 0)
                            {
                                reply = candidate->flags[0] & 0x80;
                                if (reply == 0)
                                {
                                    candidate->flags[0] = (uint8)(candidate->flags[0] | 0x80);
                                    health = (sint16)candidate->parameters->health;
                                    DamageGOBJ(-1, context, id, health, 15);
                                    reply = candidate->runtime_flags[3] | 2;
                                    candidate->runtime_flags[3] = (uint8)reply;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return reply;
}

static void hit(sint16 entity_index, sint16 context)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc, *other_desc;
    GAME_OBJECT *actor;
    LEVEL_DEFINITION_TABLE types;
    uint32 definition_idx;
    uint32 result;
    uint32 flags;
    GAME_OBJECT *attacker;
    uint32 weapon_kind, weapon_flags;
    VEC3 pos;
    sint32 kind, linked_index, mode;
    FUNCTION_MARKER(0x80148168, "FULL.SUBWAY.OVL");
    objects = level_object_table();
    desc = level_object_from(objects, entity_index);
    actor = desc->actor;
    if (entity_index == 666)
        kind = 666;
    else
    {
        definition_idx = desc->definition_index;
        types = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
    }
    switch (kind)
    {
        case 1:
            if (entity_index != npc_population.scripted[0])
            {
                (void)((uint32)(sint32)entity_index);
                return;
            }
            result = level_mission.failure_started;
            if (result != 0)
            {
                (void)result;
                return;
            }
            flags = subway_level_flags | 1;
            subway_level_flags = (uint8)flags;
            result = flags & 2;
            break;
        case 53:
            result = level_mission.failure_started;
            if (result != 0)
            {
                (void)result;
                return;
            }
            objects = level_object_table();
            desc = level_object_from(objects, entity_index);
            linked_index = (sint16)(uint16)desc->reference_id;
            mode = subway_actor_height_mode(linked_index);
            {
                NPCCopKilledWashington(entity_index, context, linked_index, 0, mode);
                return;
            }
        case 77:
            if (context == -1)
            {
                (void)0xFFFFFFFF;
                return;
            }
            if ((uint32)context == player_actor_index)
                weapon_kind = ((uint16)player_weapon_kind);
            else
            {
                objects = level_object_table();
                flags = actor->runtime_flags[2];
                attacker = level_object_from(objects, context)->actor;
                weapon_kind = 0;
                if (flags == 2)
                {
                    other_desc = level_object_from(objects, attacker->identity);
                    weapon_kind = (uint8)other_desc->flags;
                    if (weapon_kind == 0)
                    {
                        flags = other_desc->flags & 0x3000;
                        if (flags == 0x1000)
                            weapon_kind = 19;
                        else if (flags == 0x2000)
                            weapon_kind = 20;
                    }
                }
            }
            weapon_flags = weapon_profile((32u * ((sint16)weapon_kind)) >> 5)->flags;
            if ((weapon_flags >> 8 & 7) == 1 || (uint16)(weapon_kind - 6) < 2)
            {
                chain(actor, context);
                return;
            }
            {
                (void)0;
                return;
            }
        case 46:
            result = actor->flags[1] & 0x80;
            if (result != 0)
            {
                (void)result;
                return;
            }
            {
                mission_fail(1, 107, 0);
                return;
            }
        case 88:
            level_mission.failure_pending = 1;
            level_mission.failure_started = 1;
            ObjectBigExplosionFX(entity_index, &pos, 4096, 5, 10);
            ParticleFireWaveDeath();
            {
                DamageKillAllPeople(((sint32)player_actor_index), 17);
                return;
            }
        case 5:
            flags = subway_level_flags | 2;
            subway_level_flags = (uint8)flags;
            result = flags & 1;
            break;
        default:
        {
            (void)5;
            return;
        }
    }
    if (result == 0)
    {
        (void)result;
        return;
    }
    SysPlayXA(98, 0, 1);
    {
        LevelObjectiveComplete(0);
        return;
    }
}

static uint32 progress(void)
{
    FUNCTION_MARKER(0x801484CC, "FULL.SUBWAY.OVL");
    return report(level_mission.failure_pending);
}

static uint32 report(uint32 pending)
{
    MISSION_OBJECTIVE_STATE *objectives;
    FUNCTION_MARKER(0x801484D4, "FULL.SUBWAY.OVL");
    if (pending == 0)
    {
        objectives = mission_objectives_active;
        if (objectives != 0)
        {
            if ((objectives->objectives_completed & 2) != 0 && (objectives->objectives_completed & 1) != 0 && (objectives->objectives_completed & 8) != 0)
            {
                SysPlayXA(271, 0, 1);
                return 1;
            }
        }
    }
    objectives_report();
    return 0;
}

static sint32 silence(void)
{
    FUNCTION_MARKER(0x80148548, "FULL.SUBWAY.OVL");
    SysStopSong(0, 24);
    SysStopSong(1, 25);
    SysStopSong(1, 26);
    return SysStopSong(1, 27);
}

static const char *instructions(void)
{
    FUNCTION_MARKER(0x80148590, "FULL.SUBWAY.OVL");
    objective_on_instruction(NULL);
    return objective_instruction_text;
}

static uint32 defused(sint16 entity_index)
{
    sint32 mode;
    FUNCTION_MARKER(0x801485B8, "FULL.SUBWAY.OVL");
    mode = subway_actor_height_mode(entity_index);
    if (mode != 1)
        SysPlayXA(110, 0, 1);
    return LevelObjectiveComplete(mode);
}

static uint32 switch_action(sint16 object_index)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 linked;
    sint32 type;
    FUNCTION_MARKER(0x8014860C, "FULL.SUBWAY.OVL");
    objects = level_object_table();
    linked = level_object_from(objects, object_index)->reference_id;
    if (linked != 666)
    {
        uint32 definition_idx = level_object_from(objects, linked)->definition_index;
        LEVEL_DEFINITION_TABLE types = level_definition_table();
        type = ((sint16)(uint16)level_definition_read_from(types, definition_idx).classification);
        if (type == 11)
            return 3;
    }
    SysPlayXA(102, 0, 1);
    subway_level_flags = (uint8)(subway_level_flags | 4);
    LevelObjectiveComplete(2);
    return 1;
}

static uintptr subway_marker_poll(GAME_OBJECT *actor)
{
    uint32 flags;
    FUNCTION_MARKER(0x801486DC, "FULL.SUBWAY.OVL");
    if (!actor)
        return 0;
    flags = actor->flags[0];
    if (flags & 0x20)
        return 0x20;
    if ((sint16)actor->parameters->health <= 0)
        return flags & 0x40;
    if (flags & 0x40)
    {
        GAME_OBJECT *player = player_actor;
        ACTOR_MOVEMENT *movement = player->movement;
        VEC4 pos;
        uint32 distance;
        pos.u[0] = movement->translation.cur[0].u[0];
        pos.u[1] = movement->translation.cur[0].u[1];
        pos.u[2] = movement->translation.cur[0].u[2];
        pos.u[3] = movement->translation.cur[0].u[3];
        EGSGeometry_GetFuzzyXZDistancePoint2Point(&pos.xyz, &subway_marker.position, &distance);
        if ((sint32)distance < 160)
            subway_marker_show(actor, &pos.xyz);
    }
    flags = actor->flags[0] & 0x20;
    if (flags)
        return flags;
    return SysExeTickQueueTimer(&subway_marker_timer, 5, (uintptr)actor, flags);
}

static const TIMER_CALLBACK subway_marker_timer = {.kind = TIMER_CALLBACK_GAME_OBJECT_UINTPTR, .function.game_object_uintptr = subway_marker_poll};

static uint32 radio(sint16 object_index)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 group, match;
    FUNCTION_MARKER(0x801487C4, "FULL.SUBWAY.OVL");
    objects = level_object_table();
    desc = level_object_from(objects, object_index);
    if (desc->reference_id != 0xFFFFFFFF)
        return 1;
    group = desc->setting;
    if ((sint32)group >= 100)
        group -= 100;
    ((sint16)level_metadata.selected_level);
    match = radio_group_uses_track(97, group) & 0xFF;
    if (match)
    {
        SysExeTickQueueTimer(&subway_marker_timer, 5, (uintptr)subway_marker.actor, match);
        return 1;
    }
    ((sint16)level_metadata.selected_level);
    match = radio_group_uses_track(111, group) & 0xFF;
    if (match)
    {
        MISSION_OBJECTIVE_STATE *objectives = mission_objectives_active;
        if (objectives)
        {
            objectives->objectives_new |= 0x10;
        }
    }
    return 1;
}

static uint32 trigger(sint16 entity_index)
{
    FUNCTION_MARKER(0x801488C8, "FULL.SUBWAY.OVL");
    LEVEL_OBJECT_TABLE table = level_object_table();
    LEVEL_OBJECT_DESCRIPTOR *row = level_object_from(table, entity_index);
    sint32 linked = row->reference_id;
    sint32 kind;
    uint32 flags;
    if (linked == -1)
    {
        const char *path;
        level_object_set_flags(row, ((uint16)row->flags) & 0xFFDF, 0xFFFF);
        path = subway_movie_paths[0];
        subway_movie_index = 0;
        strcpy(subway_movie_request.path, path);
        subway_movie_request.y = 40;
        subway_movie_request.width = 320;
        subway_movie_request.height = 240;
        subway_movie_request.x = 0;
        subway_movie_request.event = 0;
        subway_movie_request.subject = entity_index;
        subway_movie_request.owner = entity_index;
        subway_movie_request.rgb24 = 1;
        SysStall(GAME_MODULE_MOVIE, 14, &subway_movie_ready);
        return SysSetMusicExciteLevel(1);
    }
    if (linked == 666)
        kind = 666;
    else
    {
        uint32 definition_idx = level_object_from(table, linked)->definition_index;
        LEVEL_DEFINITION_TABLE kinds = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(kinds, definition_idx).classification);
    }
    if (kind == 46)
    {
        sint32 mode = subway_actor_height_mode(linked);
        MISSION_OBJECTIVE_STATE *objectives = mission_objectives_active;
        uint32 reply = (uint32)mode << 16;
        if (objectives != 0)
        {
            reply = 1 << mode;
            if ((objectives->objectives_active & reply) != 0)
                return reply;
        }
        return LevelObjectiveAdd(mode, entity_index, reply);
    }
    flags = subway_level_flags;
    if ((flags & 4) == 0)
    {
        flags |= 4;
        subway_level_flags = (uint8)flags;
        return LevelObjectiveAdd(2, entity_index, flags);
    }
    if (kind == 84)
        return 84;
    return ObjectDoQuip(entity_index);
}

static uint32 advance(void)
{
    CONTROLLER_RECORD *pad;
    uint32 idx;
    const char *path;
    FUNCTION_MARKER(0x80148AC0, "FULL.SUBWAY.OVL");
    EGSDeviceControllerRead(&pad, 0);
    if (pad->buttons == 2048)
        return 2048;
    idx = subway_movie_index + 1;
    subway_movie_index = idx;
    if ((sint32)idx >= 33)
        return idx * 4;
    path = subway_movie_paths[idx];
    strcpy(subway_movie_request.path, path);
    SysPlayMovie(&subway_movie_request);
    movie_resume_callback = &continuation;
    return 0x80148AC0;
}

static const MOVIE_RESUME_CALLBACK continuation = {.kind = MOVIE_RESUME_UNSIGNED, .invoke.unsigned_function = advance};

static uint32 iObjectDoMovieEx(void)
{
    FUNCTION_MARKER(0x80148B5C, "FULL.SUBWAY.OVL");
    InterfaceForceOff();
    EGSDisplayFadeOff();
    SysStatePop();
    SysPlayMovie(&subway_movie_request);
    movie_resume_callback = &continuation;
    return 0x80148AC0;
}

static const PROGRAM_TRANSITION_CALLBACK subway_movie_ready = {.kind = PROGRAM_TRANSITION_UNSIGNED, .invoke.unsigned_function = iObjectDoMovieEx};

static uint32 environment(sint16 entity_index)
{
    FUNCTION_MARKER(0x80148BAC, "FULL.SUBWAY.OVL");
    uint32 setting = level_object_at(entity_index)->setting;
    const LEVEL_SETTINGS *settings;
    if (setting == 1)
    {
        settings = &level_settings;
        subway_level_flags = (uint8)(subway_level_flags & 0xF7);
        EGSDisplaySetTerrainFog(settings->fog_depth, settings->fog_strength);
        GameCameraSetScrimOnFlag(1);
        GameCameraSetScrimScrollRate(0);
        animate();
        return resume();
    }
    settings = &level_settings;
    subway_level_flags = (uint8)(subway_level_flags | 8);
    EGSDisplaySetTerrainFog(900, settings->fog_strength);
    GameCameraSetScrimOnFlag(0);
    GameCameraSetScrimScrollRate(1);
    freeze();
    return suspend(0);
}

static const char *locked(sint16 event)
{
    FUNCTION_MARKER(0x80148C98, "FULL.SUBWAY.OVL");
    return event == 84 ? "Locked" : NULL;
}

static const INTERACTION_TEXT_CALLBACK locked_text = {INTERACTION_TEXT_EVENT, {.event = locked}};

static uint32 subway_marker_show(GAME_OBJECT *actor, const VEC3 *pos)
{
    uint32 flags, dot;
    GAME_OBJECT *player;
    FUNCTION_MARKER(0x80148CBC, "FULL.SUBWAY.OVL");
    if (!actor)
        return 0;
    flags = actor->flags[0] & 0x20;
    if (flags)
        return flags;
    player = player_actor;
    (void)player->animation->frame->world.m[1][2];
    dot = (subway_marker.position.u[0] - pos->u[0]) * player->animation->frame->world.m[0][2] + (subway_marker.position.u[2] - pos->u[2]) * player->animation->frame->world.m[2][2];
    if ((sint32)dot < 0)
        return dot;
    flags = actor->flags[0];
    {
        uint16 id = actor->identity;
        const char *message;
        actor->flags[0] = (uint8)(flags | 0x20);
        message = subway_communications_array_text;
        return TextAddMarker(id, message, 60, (TEXT_GLYPH_BUFFER){0});
    }
}

static const char *describe(sint16 object_index, sint16 event)
{
    FUNCTION_MARKER(0x80148DB4, "FULL.SUBWAY.OVL");
    if (event == 4)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        uint32 linked = level_object_from(objects, object_index)->reference_id;
        if (linked != 666)
        {
            uint32 definition_idx = level_object_from(objects, linked)->definition_index;
            LEVEL_DEFINITION_TABLE types = level_definition_table();
            if (((sint16)(uint16)level_definition_read_from(types, definition_idx).classification) == 11)
                return "Elevator Call Switch";
        }
        return "Power Switch";
    }
    if (event == 1)
    {
        GAME_OBJECT *player = player_actor;
        ACTOR_MOVEMENT *movement = player->movement;
        VEC4 pos;
        pos.u[0] = movement->translation.cur[0].u[0];
        pos.u[1] = movement->translation.cur[0].u[1];
        pos.u[2] = movement->translation.cur[0].u[2];
        pos.u[3] = movement->translation.cur[0].u[3];
        subway_marker_show(subway_marker.actor, &pos.xyz);
        return "";
    }
    return NULL;
}

static const INTERACTION_TEXT_CALLBACK use_text = {INTERACTION_TEXT_IDENTITY_EVENT, {.identity_event = describe}};

static uint32 iSubwayInit(void)
{
    const char *label;
    FUNCTION_MARKER(0x80148ED0, "FULL.SUBWAY.OVL");
    MISSION_OBJECTIVE_STATE *objectives;
    LEVEL_OBJECT_TABLE table;
    LEVEL_OBJECT_DESCRIPTOR *row;
    TEXTURE_ANIMATION *tex_anim;
    uint32 z, flags, condition_count, definition_idx, train_id, object_idx = 0, condition_idx;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    NPC_STATE *npc;
    uint32 bounds_adjusted = 0, sibling;
    sint32 type, identity, sibling_kind, default_ambient = -1, alternate_ambient = -1;
    tex_anim = EGSDisplayInitTextureAnimation(subway_texture_destination0, subway_texture_frames0, 4, 2, 0);
    subway_texture_animations[0].animation = tex_anim;
    tex_anim->height = 32;
    subway_texture_animations[0].active = 1;
    tex_anim = EGSDisplayInitTextureAnimation(subway_texture_destination1, subway_texture_frames1, 4, 2, 0);
    subway_texture_animations[1].animation = tex_anim;
    tex_anim->height = 32;
    flags = subway_level_flags;
    subway_texture_animations[1].active = 1;
    subway_marker.actor = NULL;
    subway_zoom_object = 0xFFFFFFFF;
    subway_level_flags = (uint8)(flags & 0xE8);
    npcSetLevelAlert();
    InterfaceViralRadarInit();
    configure(5760, 5760, 120, 13, 6);
    mission_objectives_restore(&subway_objective_states[0], 0);
    objectives = mission_objectives_active;
    if (objectives->objectives_active == 0)
    {
        LevelObjectiveAdd(4, -1, LevelObjectiveAdd(0, -1, 0));
        objectives = mission_objectives_active;
        if (objectives)
        {
            condition_count = objectives->conditions.count;
            for (condition_idx = 0; (sint32)condition_idx < (sint32)condition_count; ++condition_idx)
            {
                objectives->conditions_active |= 1u << (condition_idx & 31);
            }
            objectives = mission_objectives_active;
            if (objectives)
                objectives->objectives_new &= ~16;
        }
        SysExeTickQueueTimer(&GameCamCheckScriptCamDoneCallback_timer, 20, (uintptr)&objective_camera_completion, 0);
    }
    subway_objective_states[0].objectives.names[4] = objective_target_text;
    SysStopSong(0, 24);
    DamageSetDamagedCallback(bomb_hit);
    damage_on_death(hit);
    LevelSetEOLCallback(progress);
    LevelSetObjectiveInstructionsCallback(&subway_completion_callback);
    objectives = mission_objectives_active;
    {
        OBJECTIVE_INSTRUCTION_CALLBACK instruction = instructions;
        if (objectives && objectives->objectives_active & 10)
            instruction = NULL;
        objective_on_instruction(instruction);
    }
    npc_on_deactivated(&npc_washington_deactivate_callback);
    object_on_bomb(&subway_bomb_action);
    switch_on_decision(switch_action);
    ObjectSetQuipObjectCallback(radio);
    level_object_notification_set(&subway_object_notification);
    object_on_setting(&subway_setting_callback);
    SetLockedStringCallback(&locked_text);
    interaction_on_use(&use_text);
    object_idx = 0;
    while ((sint32)object_idx < ((sint32)level_metadata.object_count))
    {
        table = level_object_table();
        row = level_object_from(table, object_idx);
        actor = row->actor;
        type = 666;
        if (object_idx != 666)
        {
            definition_idx = row->definition_index;
            type = ((sint16)(uint16)level_definition_read(definition_idx).classification);
        }
        if (type == 1)
        {
            if (actor->identity == npc_population.scripted[0] && (sint16)actor->parameters->health <= 0)
                subway_level_flags = (uint8)(subway_level_flags | 1);
            goto next_entity;
        }
        if (type == 56)
        {
            ObjectSetupCar((sint16)object_idx);
            goto next_entity;
        }
        if (type == 44 && !bounds_adjusted)
        {
            master = actor->animation->master;
            bounds_adjusted = 1;
            master->bounds[1].vy += 32u;
            goto next_entity;
        }
        if (actor && actor->runtime_flags[2] == 7)
        {
            row = level_object_at(object_idx);
            if (row->reference_id == 0xFFFFFFFF)
            {
                train_register_chain(actor);
                goto next_entity;
            }
        }
        if (type == 29 || type == 124)
        {
            if (actor->flags[0] & 0x20)
                subway_level_flags = (uint8)(subway_level_flags | 4);
        }
        else if (type == 93)
        {
            uint32 group = level_object_at(object_idx)->setting;
            if ((sint32)group >= 100)
                group -= 100;
            (void)((sint16)level_metadata.selected_level);
            if (!radio_group_uses_track(97, group))
                goto next_entity;
            row = level_object_at((uint32)(sint32)(sint16)object_idx);
            if (!((uint16)row->flags & 32))
                goto next_entity;
            if (mission_objectives_active && mission_objectives_active->objectives_completed & 1)
                goto next_entity;
            SysExeTickQueueTimer(&subway_marker_timer, 5, (uintptr)subway_marker.actor, 0);
        }
        else if (type == 95)
        {
            table = level_object_table();
            row = level_object_from(table, object_idx);
            sibling = row->reference_id;
            if (sibling != 0xFFFFFFFF)
            {
                if (sibling != 666)
                {
                    definition_idx = level_object_from(table, sibling)->definition_index;
                    sibling_kind = ((sint16)(uint16)level_definition_read(definition_idx).classification);
                    if (sibling_kind == 46)
                        goto special_entity;
                }
                row = level_object_from(table, (uint32)(sint32)(sint16)object_idx);
                if ((uint16)row->flags & 32)
                {
                    subway_level_flags = (uint8)(subway_level_flags | 4);
                    goto next_entity;
                }
            }
        special_entity:
            row = level_object_at(object_idx);
            if (row->setting == 5)
                subway_zoom_object = object_idx;
        }
        else if (type == 88)
        {
            anim = actor->animation;
            anim->flags[0] = (uint8)(anim->flags[0] & 0xF7);
            actor->flags[0] = (uint8)(actor->flags[0] | 32);
        }
        else if (type == 5)
        {
            GAME_OBJECT *subject = row->actor;
            subway_marker.actor = subject;
            subject->flags[0] = (uint8)(subject->flags[0] | 8);
            subject = subway_marker.actor;
            subway_marker.position.u[0] = subject->animation->frame->world.t[0];
            subway_marker.position.u[1] = subject->animation->frame->world.t[1];
            z = subject->animation->frame->world.t[2];
            subway_marker.position.u[1] = 0 - subway_marker.position.u[1];
            subway_marker.position.u[2] = z;
            if ((sint16)subject->parameters->health <= 0)
                subway_level_flags = (uint8)(subway_level_flags | 2);
        }
        else if (type == 46)
        {
            if (subway_actor_height_mode(object_idx) == 1)
            {
                GAME_OBJECT *linked_actor = ObjectMatchToRefID((sint16)object_idx, 53);
                if ((sint16)linked_actor->parameters->health <= 0)
                    npc_population.linked_death_count += 1;
            }
        }
        else if (type == 115)
        {
            row = level_object_at(object_idx);
            if (row->setting == 1)
                default_ambient = object_idx;
            else
                alternate_ambient = object_idx;
        }
    next_entity:
        object_idx += 1;
    }
    train_id = subway_trains[0].actors[0];
    table = level_object_table();
    actor = level_object_from(table, train_id)->actor;
    if (actor && actor->flags[0] & 8)
    {
        suspend(1);
    }
    if (default_ambient != -1 && alternate_ambient != -1)
    {
        row = level_object_at((uint32)(sint16)alternate_ambient);
        identity = ((uint16)row->flags & 32) ? alternate_ambient : default_ambient;
        ObjectUpdateAmbientObjectSetting(identity, 115);
        environment((sint16)identity);
    }
    identity = npc_population.scripted[0];
    if (identity != -1)
    {
        row = level_object_at(identity);
        if (row->actor->runtime_flags[2] == 2)
        {
            label = subway_kravitch_name;
            npc = row->actor->state;
            interface_radar.primary_label = label;
            npc->policy = 90;
        }
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER subway_level_initializer = {.kind = LEVEL_INITIALIZER_NO_PHASE, .invoke.no_phase = iSubwayInit};

const LEVEL_OBJECT_NOTIFICATION subway_object_notification = {
    LEVEL_NOTIFICATION_INDEX_RESULT,
    {.index_result = trigger},
};

const LEVEL_COMPLETION_CALLBACK subway_completion_callback = {LEVEL_COMPLETION_SIGNED, {.signed_call = silence}};

static const OBJECT_SETTING_CALLBACK subway_setting_callback = {OBJECT_SETTING_WORD_RESULT, {.word_result = environment}};

static const OBJECT_RESULT_CALLBACK subway_bomb_action = {OBJECT_RESULT_INDEX, {.index = defused}};
