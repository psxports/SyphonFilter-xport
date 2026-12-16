#include "particle.h"
#include "damage.h"
#include "voice.h"
#include "collision.h"
#include "pickup.h"
#include "object.h"
#include "cave.h"
#include "text.h"
#include "level.h"
#include "camera.h"
#include "target.h"
#include "events.h"

static uint32 fade_objects(sint32 initial_count);

static const OBJECT_RESULT_CALLBACK silo_bomb_callback;
static const OBJECT_RESULT_CALLBACK cave_bomb_callback;
static const OBJECT_AMBIENT_CALLBACK cave_ambient_callback;
static const OBJECT_SETTING_CALLBACK cave_setting_callback;
static const OBJECT_AMBIENT_CALLBACK silo_ambient_callback;
static const OBJECT_RESULT_CALLBACK silo_movie_callback;
#include "movie.h"

static const MOVIE_RESUME_CALLBACK silo_resume_cb;
static const MOVIE_RESUME_CALLBACK cave_resume_cb;
#include "game.h"
#include "npc.h"
#include "common.h"

static const INTERACTION_TEXT_CALLBACK unpowered_cb;
static const INTERACTION_TEXT_CALLBACK codes_cb;
static const INTERACTION_TEXT_CALLBACK cave_prompt_cb;
static const INTERACTION_TEXT_CALLBACK elevator_cb;
static const INTERACTION_TEXT_CALLBACK silo_prompt_cb;

static const char safety_text[] = "Safety Released";
static const char elevator_text[] = "Elevator activated";

static const TEXTURE_POINT tex_dst[1] = {
    {752, 16},
};

static const TEXTURE_POINT tex_frames[6] = {
    {736, 32 },
    {736, 48 },
    {736, 64 },
    {736, 80 },
    {736, 96 },
    {736, 112},
};

typedef struct
{
    uint16 scheduled;
    uint16 completed;
} CAVE_PATH_COUNTS;

static CAVE_PATH_COUNTS falls;

typedef struct
{
    uint8 safeties;
    uint8 released;
    uint8 power;
    uint8 elevator;
} CAVE_LEVEL_STATE;

static CAVE_LEVEL_STATE cave;

typedef struct
{
    uint32 launch;
    uint32 exit;
    uint32 control;
    uint32 codes;
    uint32 missile;
    uint8 warned;
    uint8 started;
    uint8 movie;
} SILO_CONTROL;

static SILO_CONTROL silo;

static const VEC3 missile_step = {
    .u = {
          0, 256,
          0, }
};

void cave_module_reset(void)
{
    cave = (CAVE_LEVEL_STATE){0};
    silo = (SILO_CONTROL){0};
    falls.scheduled = 0;
    falls.completed = 0;
}

static const VEC4 amplitude[4] = {
    {.u = {0, 1, 0, 0}},
    {.u = {1, 4, 1, 0}},
    {.u = {2, 8, 2, 0}},
    {.u = {9, 9, 9, 0}},
};

static void output_fail(const char *operation, sint32 id);
static intptr cave_start_path_chain(GAME_OBJECT *actor);
static const TIMER_CALLBACK fall_timer;
static uint32 cave_resume(void);
static uint32 silence(void);
static GAME_OBJECT *link_nearby_light(GAME_OBJECT *actor, uint8 mode);
static uint32 safety(sint16 id);
static uint32 activate_cave_control(sint16 id);
static uint32 linked_actor_is_alive(sint16 id);
static uint32 add_actor_link_objective(sint16 id);
static sint32 cave_ambient(void);
static const char *unpowered(void);
static const char *cave_prompt(sint16 id, sint16 event);
static uint32 iCaveInit(uint32 phase);
static uintptr apply_actor_fog(sint16 id);
static void cave_GameSysRestartLevel(uint8 enabled);
static const char *elevator(uint32 unused, sint16 event);
static uint32 cave2(uint32 phase);
static void scene_damage(void);
static uint32 deactivate_linked_actor(GAME_OBJECT *actor);
static void apply_player_failure(void);
static void failure_damage(GAME_OBJECT *actor);
static uint32 notify_launch_switch(void);
static uint32 missile_timeout(void);
static uint32 timeout_state(MISSION_OBJECTIVE_STATE *objectives);
static uint32 launch_scene(void);
static uint32 launch_objects(sint32 initial_count);
static uint32 fade_effects(void);
static uint32 fade_objects(sint32 initial_count);
static uint32 launch(void);
static uint32 launch_state(uint32 already_started);
static uint32 radio_allowed(void);
static uintptr schedule_missile_deadlines(void);
static void missile_damage(sint16 victim, sint16 context);
static void silo_death(sint16 id, sint16 context);
static uint32 silo_resume(void);
static uint32 silo_stop(void);
static uint32 outro(sint16 id);
static uint32 conclude(sint16 id, uint32 failure);
static uint32 launch_abort(sint16 id);
static uint32 quips(sint16 id);
static uint32 activate_silo_control(sint16 id);
static uint32 silo_movie(sint16 id);
static sint32 silo_ambient(void);
static const char *silo_prompt(sint16 id, sint16 event);
static const char *codes(uint32 unused, sint16 event);
static uint32 cave3(uint32 phase);

intptr FALLINGObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8014960C, "FULL.CAVE.OVL");
    uint32 id = event->owner;
    uint16 kind = event->kind;
    LEVEL_OBJECT_DESCRIPTOR *object = level_object_at(id);
    GAME_OBJECT *actor = object->actor;
    uint32 event_idx = kind - 2;
    VEC3 pos;
    if (event_idx >= 41)
        return event_idx << 2;
    switch (kind)
    {
        case 2:
        {
            uint8 flags;
            ANIMATION *anim;
            actor->runtime_flags[2] = 0;
            LevelCreateGOBJ(actor->identity, 0);
            PathSetupEX(actor, 1);
            if (actor->movement)
                flags = actor->flags[1] | 0x80;
            else
                flags = actor->flags[1] & 0x7F;
            actor->flags[1] = flags;
            anim = actor->animation;
            actor->runtime_flags[2] = 6;
            anim->flags[1] = 64;
            actor->mode = 0;
            actor->flags[1] &= 0xF8;
            PathGetPoint(actor, 0, &pos);
            MovementGobjInit(actor, NULL, &pos, NULL, 0);
            PhysicsGobjBasicInit(actor, 8192, 1);
            return (uint32)CollisionGobjBasicInit(actor, (sint32)actor->movement->translation.cur[0].u[1], 819, 2048, 2048, 819);
        }
        case 5:
            CobjRemoveBulletCollisionBoxGobj(actor);
            return (uint32)CobjRemoveCollisionBoxGobj(actor);
        case 6:
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            return (uint32)CobjAddCollisionBoxGobj(actor, 1, 0, 1, 1);
        case 10:
        {
            ACTOR_MOVEMENT *motion = actor->movement;
            uint32 settled = 0;
            if (!motion)
                return 0x80149670;
            if (actor->mode < scene_update_clock)
            {
                uint32 phase = actor->flags[1] & 7;
                if (!phase)
                {
                    actor->flags[1] = actor->flags[1] & 0xF8 | 2;
                    PathGetPoint(actor, 1, &pos);
                    MovementAddGobj(actor);
                    actor->movement->floor_height = pos.v[1];
                }
                else if (phase == 2)
                {
                    uint32 stable = 0;
                    if (motion->contact_updated && motion->flags & 0x100000 || !motion->physics_enabled)
                    {
                        stable = motion->translation.cur[2].u[0] + 8192 < 16385 && motion->translation.cur[2].u[1] + 8192 < 16385 && motion->translation.cur[2].u[2] + 8192 < 16385;
                    }
                    if (!stable)
                        SysSetSongVolPan(0, 24, actor, -1, -1);
                    else
                    {
                        uint16 completed;
                        VEC3 smoke_pos;
                        actor->flags[1] = actor->flags[1] & 0xF8 | 4;
                        MovementRemoveGobj(actor);
                        PathSetPositionToPoint(actor, 1);
                        completed = falls.completed + 1;
                        falls.completed = completed;
                        settled = 1;
                        if (completed & 2)
                        {
                            SysPlaySong(0, 0, actor, 0);
                            smoke_pos.u[0] = actor->animation->frame->world.t[0];
                            smoke_pos.u[1] = actor->animation->frame->world.t[1];
                            smoke_pos.u[2] = actor->animation->frame->world.t[2];
                            smoke_pos.u[1] = 0 - smoke_pos.u[1];
                            ParticleSmoke(&smoke_pos, 4096, 1);
                        }
                        else
                            SysPlaySong(0, 1, actor, 0);
                        if ((sint16)falls.scheduled == (sint16)falls.completed)
                        {
                            ANIMATION *anim;
                            FRAME *frame;
                            smoke_pos.u[0] = actor->animation->frame->world.t[0];
                            smoke_pos.u[1] = actor->animation->frame->world.t[1];
                            anim = actor->animation;
                            falls.completed = 0;
                            frame = anim->frame;
                            falls.scheduled = 1;
                            smoke_pos.u[2] = frame->world.t[2];
                            smoke_pos.u[1] = 0 - smoke_pos.u[1];
                            ParticleSmoke(&smoke_pos, 4096, 1);
                            GameCameraShakeStop(&cave_camera_shakes[1]);
                            SysStopSong(0, 24);
                        }
                    }
                }
            }
            if (!settled)
            {
                sint16 identity = actor->identity;
                return SysPostMessage(10, 4, identity, identity, 0, 0, 0, 0);
            }
            return settled;
        }
        case 18:
        case 20:
        {
            OBJECT_PARAMETERS *params = actor->parameters;
            LEVEL_OBJECT_TABLE objects;
            uint32 link;
            uint32 delay = 10;
            if ((sint16)params->health <= 0)
                return 0xFFFFFFFF;
            params->health = 0xFFFF;
            id = actor->identity;
            objects = level_object_table();
            link = level_object_from(objects, id)->reference_id;
            while (link != 0xFFFFFFFF)
            {
                GAME_OBJECT *linked = level_object_from(objects, link)->actor;
                linked->parameters->health = (uint16)0xFFFF;
                id = linked->identity;
                link = level_object_from(objects, id)->reference_id;
            }
            GameCameraShakeStart(&cave_camera_shakes[1], -1, 1, &amplitude[1], 0, NULL, 0);
            if (actor->flags[1] & 0x80)
                delay = PathGetVelocity(actor);
            return (intptr)SysExeTickQueueTimer(&fall_timer, delay, (uintptr)actor, delay);
        }
        case 26:
        {
            uint32 phase = actor->flags[1] & 7;
            GAME_OBJECT *player;
            sint32 health;
            if (phase != 2)
                return phase;
            player = player_actor;
            health = (sint16)player->parameters->health;
            if (health <= 0)
                return (uint32)health;
            return damage_lethal(player, actor, 15);
        }
        case 42:
        {
            sint32 health = (sint16)actor->parameters->health;
            uint32 count;
            if (health > 0)
                return (uint32)health;
            count = PathGetNumPoints(actor);
            PathGetPoint(actor, count - 1, &pos);
            return (uint32)frame_set_position(actor->animation->frame, 0, &pos);
        }
        default:
            return 0x80149C1C;
    }
}

static void output_fail(const char *operation, sint32 id)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: CAVE %s failed to produce required output for %d\n", operation, (int)id));
    abort();
}

static intptr cave_start_path_chain(GAME_OBJECT *actor)
{
    GAME_OBJECT *head;
    uint32 deadline, link_id, count, now;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    sint32 id, head_id, scheduled;
    FUNCTION_MARKER(0x80147060, "FULL.CAVE.OVL");
    deadline = scene_update_clock;
    actor->mode = deadline;
    SysPlaySong(0, 24, actor, 0);
    id = actor->identity;
    SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
    head = actor;
    for (;;)
    {
        id = actor->identity;
        objects = level_object_table();
        object = level_object_from(objects, id);
        link_id = object->reference_id;
        if (link_id == 0xFFFFFFFF)
            break;
        actor = level_object_from(objects, link_id)->actor;
        if (actor->flags[1] & 0x80)
            deadline += PathGetVelocity(actor);
        else
            deadline += 10;
        count = falls.scheduled;
        actor->mode = deadline;
        head_id = head->identity;
        falls.scheduled = (uint16)(count + 1);
        SysPostMessage(10, 4, head_id, link_id, 0, 0, 0, 0);
    }
    now = scene_update_clock;
    scheduled = (sint16)falls.scheduled;
    return GameCameraShakeStart(0, (sint32)(deadline - now + scheduled), 1, &amplitude[2], 0, NULL, (uint32)scheduled);
}

static const TIMER_CALLBACK fall_timer = {.kind = TIMER_CALLBACK_GAME_OBJECT_INTPTR, .function.game_object_intptr = cave_start_path_chain};

static uint32 cave_resume(void)
{
    FUNCTION_MARKER(0x801471D0, "FULL.CAVE.OVL");
    return SysPlaySong(0, 12, 0, 0);
}

static const MOVIE_RESUME_CALLBACK cave_resume_cb = {.kind = MOVIE_RESUME_UNSIGNED, .invoke.unsigned_function = cave_resume};

static uint32 silence(void)
{
    FUNCTION_MARKER(0x801471FC, "FULL.CAVE.OVL");
    SysStopSong(0, 24);
    SysStopSong(0, 9);
    return SysStopSong(0, 12);
}

static GAME_OBJECT *link_nearby_light(GAME_OBJECT *actor, uint8 mode)
{
    GAME_OBJECT *linked;
    FUNCTION_MARKER(0x80147238, "FULL.CAVE.OVL");
    linked = iObjectFindNearbyLight(actor, 111);
    if (linked)
        object_light_set_link(linked, actor, mode);
    return linked;
}

static uint32 safety(sint16 id)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x80147294, "FULL.CAVE.OVL");
    object = level_object_at(id);
    actor = object->actor;
    cave.released = (uint8)(cave.released + 1);
    link_nearby_light(actor, 0);
    if ((uint32)cave.released == 1)
    {
        TextStatusMessage(safety_text, 0);
        GameCameraShakeStart(&cave_camera_shakes[0], -1, 1, &amplitude[0], 0, NULL, 0);
        SysPlaySong(0, 24, 0, 0);
    }
    else if ((uint32)cave.released == 2)
    {
        TextStatusMessage(safety_text, 0);
        CameraSetLeadFrameOffset(&cave_camera_shakes[0], &amplitude[1]);
    }
    else if ((uint32)cave.released == 3)
        LevelDoEOL(0);
    return 0;
}

static uint32 activate_cave_control(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object, *linked_object;
    uint32 definition, link_id;
    GAME_OBJECT *actor;
    GAME_OBJECT *light;
    const char *text;
    sint32 kind;
    FUNCTION_MARKER(0x801473BC, "FULL.CAVE.OVL");
    kind = 666;
    if (id != 666)
    {
        object = level_object_at(id);
        definition = object->definition_index;
        kind = ((sint16)(uint16)level_definition_read(definition).classification);
    }
    objects = level_object_table();
    object = level_object_from(objects, id);
    link_id = object->reference_id;
    linked_object = level_object_from(objects, link_id);
    if (kind == 29 || kind == 124)
    {
        actor = linked_object->actor;
        SysPostMessage(27, 3, id, actor->identity, 0, 0, 0, 0);
        cave.power = (uint8)1;
        light = link_nearby_light(actor, 1);
        if (light)
        {
            OBJECT_PARAMETERS *parameters;
            parameters = light->parameters;
            light->runtime_flags[3] = (uint8)(light->runtime_flags[3] & 0xFD);
            parameters->health = parameters->capacity;
        }
        LevelObjectiveComplete(0);
        return 0;
    }
    actor = linked_object->actor;
    if (cave.elevator || link_id == 666)
        return 3;
    definition = linked_object->definition_index;
    if (((sint16)(uint16)level_definition_read(definition).classification) != 12)
        return 3;
    text = elevator_text;
    cave.elevator = (uint8)1;
    TextStatusMessage(text, 0);
    SysPostMessage(27, 3, id, actor->identity, 0, 0, 0, 0);
    return 3;
}

static uint32 linked_actor_is_alive(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 link_id;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x801475F0, "FULL.CAVE.OVL");
    objects = level_object_table();
    object = level_object_from(objects, id);
    link_id = object->reference_id;
    if (link_id == 0xFFFFFFFF)
        return 1;
    actor = level_object_from(objects, link_id)->actor;
    return (sint16)actor->parameters->health > 0;
}

static uint32 add_actor_link_objective(sint16 id)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    FUNCTION_MARKER(0x80147668, "FULL.CAVE.OVL");
    object = level_object_at(id);
    return LevelObjectiveAdd(object->reference_id == 0xFFFFFFFF, id, 0xFFFFFFFF);
}

static sint32 cave_ambient(void)
{
    FUNCTION_MARKER(0x801476C4, "FULL.CAVE.OVL");
    return -1;
}

static const char *unpowered(void)
{
    FUNCTION_MARKER(0x801476CC, "FULL.CAVE.OVL");
    return "No Power";
}

static const INTERACTION_TEXT_CALLBACK unpowered_cb = {INTERACTION_TEXT_VOID, {.no_args = unpowered}};

static const char *cave_prompt(sint16 id, sint16 event)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 definition;
    sint32 kind;
    FUNCTION_MARKER(0x801476DC, "FULL.CAVE.OVL");
    if (event == 1)
        return "Control Panel";
    if (event != 4)
        return NULL;
    kind = 666;
    if (id != 666)
    {
        object = level_object_at(id);
        definition = object->definition_index;
        kind = ((sint16)(uint16)level_definition_read(definition).classification);
    }
    if (kind == 36 || kind == 123)
        return "Elevator Call Switch";
    if (kind == 28 || kind == 122)
        return "Elevator Control Panel";
    return "Power Relay";
}

static const INTERACTION_TEXT_CALLBACK cave_prompt_cb = {INTERACTION_TEXT_IDENTITY_EVENT, {.identity_event = cave_prompt}};

static uint32 iCaveInit(uint32 phase)
{
    TEXTURE_ANIMATION *anim;
    uint32 idx, definition, count;
    GAME_OBJECT *actor;
    LEVEL_OBJECT_DESCRIPTOR *object;
    sint32 kind;
    FUNCTION_MARKER(0x801477BC, "FULL.CAVE.OVL");
    anim = EGSDisplayInitTextureAnimation(tex_dst, tex_frames, 6, 3, 0);
    anim->height = 16;
    anim->width = 16;
    cave.safeties = (uint8)0;
    cave.released = (uint8)0;
    falls.scheduled = 1;
    falls.completed = 0;
    cave.power = (uint8)0;
    cave.elevator = (uint8)0;
    mission_objectives_restore(&cave_objective_states[0], 0);
    if (!mission_objectives_active->objectives_active)
        LevelObjectiveAdd(2, -1, 3);
    if (phase == 3)
        cave_resume();
    else
        movie_resume_callback = &cave_resume_cb;
    LevelSetObjectiveInstructionsCallback(&cave_completion_callback);
    UseSetBombCallback(&cave_bomb_callback);
    switch_on_decision(activate_cave_control);
    ObjectSetQuipObjectCallback(linked_actor_is_alive);
    level_object_notification_set(&cave_object_notification);
    ObjectSetAmbientSndIdxCallback(&cave_ambient_callback);
    SetLockedStringCallback(&unpowered_cb);
    interaction_on_use(&cave_prompt_cb);
    idx = 0;
    if (((sint32)level_metadata.object_count) > 0)
    {
        do
        {
            object = level_object_at(idx);
            actor = object->actor;
            kind = 666;
            if (idx != 666)
            {
                definition = object->definition_index;
                kind = ((sint16)(uint16)level_definition_read(definition).classification);
            }
            if (kind == 4)
            {
                cave.safeties = (uint8)(cave.safeties + 1);
                link_nearby_light(actor, ((uint32)actor->flags[0] >> 5 ^ 1) & 1);
                if (actor->flags[0] & 0x20)
                    cave.released = (uint8)(cave.released + 1);
            }
            else if (kind == 28)
            {
                link_nearby_light(actor, ((uint32)actor->flags[0] >> 4 ^ 1) & 1);
                cave.power = (uint8)((actor->flags[0] >> 4 ^ 1) & 1);
            }
            else if (kind == 12)
                cave.elevator = (uint8)((actor->flags[0] >> 4 ^ 1) & 1);
            count = level_metadata.object_count;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER cave_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = iCaveInit};

static uintptr apply_actor_fog(sint16 id)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    const LEVEL_SETTINGS *cfg;
    FUNCTION_MARKER(0x80147AB8, "FULL.CAVE.OVL");
    object = level_object_at(id);
    cfg = &level_settings;
    EGSDisplaySetTerrainFog((sint16)(object->setting == 1 ? 8000 : cfg->fog_depth), cfg->fog_strength);
    return (uintptr)cfg;
}

static void cave_GameSysRestartLevel(uint8 enabled)
{
    FUNCTION_MARKER(0x80147B3C, "FULL.CAVE.OVL");
}

static const char *elevator(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80147B44, "FULL.CAVE.OVL");
    return event == 4 ? "Elevator Call Switch" : NULL;
}

static const INTERACTION_TEXT_CALLBACK elevator_cb = {INTERACTION_TEXT_WORD_EVENT, {.word_event = elevator}};

static uint32 cave2(uint32 phase)
{
    uint32 count;
    LEVEL_DEFINITION_TABLE definitions;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 definition;
    uint32 idx;
    uint32 ambient_id;
    sint32 default_ambient, alternate_ambient, kind;
    FUNCTION_MARKER(0x80147B68, "FULL.CAVE.OVL");
    default_ambient = -1;
    alternate_ambient = -1;
    falls.scheduled = 1;
    falls.completed = 0;
    mission_objectives_restore(&cave_objective_states[0], 0);
    LevelObjectiveAdd(2, -1, 0);
    if (phase == 3)
        cave_resume();
    else
        movie_resume_callback = &cave_resume_cb;
    LevelSetObjectiveInstructionsCallback(&shock_completion);
    object_on_setting(&cave_setting_callback);
    EGSDebugAssertCallback(cave_GameSysRestartLevel);
    interaction_on_use(&elevator_cb);
    count = level_metadata.object_count;
    idx = 0;
    if ((sint32)count > 0)
    {
        definitions = level_definition_table();
        objects = level_object_table();
        do
        {
            kind = 666;
            if (idx != 666)
            {
                definition = level_object_from(objects, idx)->definition_index;
                kind = ((sint16)(uint16)level_definition_read_from(definitions, definition).classification);
            }
            if (kind == 115)
            {
                if (level_object_from(objects, idx)->setting == 1)
                    default_ambient = idx;
                else
                    alternate_ambient = idx;
            }
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    if (default_ambient != -1 && alternate_ambient != -1)
    {
        object = level_object_at((uint32)(sint32)((sint16)alternate_ambient));
        ambient_id = ((uint32)((uint16)object->flags) & 0x20) ? (uint32)alternate_ambient : (uint32)default_ambient;
        ObjectUpdateAmbientObjectSetting(ambient_id, 115);
        apply_actor_fog(ambient_id);
    }
    default_hit_material = 11;
    return 11;
}

const LEVEL_INITIALIZER cave2_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = cave2};

static void scene_damage(void)
{
    VIEW *view;
    LIST_NODE *node;
    ANIMATION *anim;
    GAME_OBJECT *actor;
    LEVEL_OBJECT_TABLE objects;
    const OBJECT_PARAMETERS *params;
    uint16 tag;
    FUNCTION_MARKER(0x80147D48, "FULL.CAVE.OVL");
    /* sf-cave-camera-output-error repair */
    if (!CameraGetDisplay(&game_camera, &view))
        output_fail("camera lookup", -1);
    node = view->scene;
    while (node)
    {
        anim = node->value;
        tag = anim->sort_mode;
        if (tag & 0x2000)
        {
            objects = level_object_table();
            actor = level_object_from(objects, tag & 0x03FF)->actor;
            if (actor->runtime_flags[2] == 2)
            {
                params = actor->parameters;
                DamageGOBJ(-1, ((sint16)(uint16)silo.missile), actor->identity, ((sint16)params->health), 17);
            }
        }
        node = node->next;
    }
}

static uint32 deactivate_linked_actor(GAME_OBJECT *actor)
{
    OBJECT_PARAMETERS *params;
    uint32 flags;
    FUNCTION_MARKER(0x80147E14, "FULL.CAVE.OVL");
    actor->flags[0] = (uint8)(actor->flags[0] & 0xB7);
    ObjectSetLightState(actor, 0);
    params = actor->parameters;
    params->health = (uint16)0xFFFF;
    flags = actor->runtime_flags[3] | 2;
    actor->runtime_flags[3] = (uint8)flags;
    return flags;
}

static void apply_player_failure(void)
{
    FUNCTION_MARKER(0x80147E68, "FULL.CAVE.OVL");
    failure_damage(player_actor);
}

const TIMER_CALLBACK failure_timer = {.kind = TIMER_CALLBACK_VOID, .function.void_function = apply_player_failure};

static void failure_damage(GAME_OBJECT *actor)
{
    const OBJECT_PARAMETERS *params;
    sint32 health, player_id;
    FUNCTION_MARKER(0x80147E70, "FULL.CAVE.OVL");
    params = actor->parameters;
    health = (sint16)params->health;
    level_mission.failure_pending = 1;
    if (health <= 0)
        return;
    player_id = ((sint16)(uint16)player_actor_index);
    DamageGOBJ(-1, player_id, player_id, (sint16)((uint32)params->capacity + health), 17);
    ParticleFireWaveDeath();
    scene_damage();
}

static uint32 notify_launch_switch(void)
{
    FUNCTION_MARKER(0x80147EE4, "FULL.CAVE.OVL");
    return ObjectRefMultiSYSPOSTMSG0((sint16)(uint16)silo.launch, 24, 3);
}

const TIMER_CALLBACK switch_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = notify_launch_switch};

static uint32 missile_timeout(void)
{
    FUNCTION_MARKER(0x80147F10, "FULL.CAVE.OVL");
    return timeout_state(mission_objectives_active);
}

static uint32 timeout_state(MISSION_OBJECTIVE_STATE *objectives)
{
    uint32 completed;
    FUNCTION_MARKER(0x80147F18, "FULL.CAVE.OVL");
    if (objectives)
    {
        completed = objectives->objectives_completed & 2;
        if (completed)
            return completed;
    }
    return LevelMissionFailed(2, 84, 0);
}

static uint32 launch_scene(void)
{
    FUNCTION_MARKER(0x80147F58, "FULL.CAVE.OVL");
    return launch_objects(((sint32)level_metadata.object_count));
}

static uint32 launch_objects(sint32 initial_count)
{
    uint32 idx, definition, reply;
    GAME_OBJECT *actor;
    CAMERA *camera;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    sint32 kind, count;
    FUNCTION_MARKER(0x80147F60, "FULL.CAVE.OVL");
    idx = 0;
    reply = initial_count;
    if (initial_count > 0)
    {
        do
        {
            kind = 666;
            if (idx != 666)
            {
                object = level_object_at(idx);
                definition = object->definition_index;
                kind = ((sint16)(uint16)level_definition_read(definition).classification);
            }
            if (kind == 48)
            {
                object = level_object_at(idx);
                actor = object->actor;
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFD);
                object = level_object_at(idx);
                actor = object->actor;
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 1);
                objects = level_object_table();
                camera = &game_camera;
                actor = level_object_from(objects, idx)->actor;
                (void)camera->view;
                GSActivateGameObject(actor);
            }
            if (kind == 54)
            {
                object = level_object_at(idx);
                actor = object->actor;
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            }
            count = level_metadata.object_count;
            ++idx;
            reply = (sint32)idx < count;
        } while (reply);
    }
    return GameCameraShakeStart(0, 320, 1, &amplitude[3], 0, NULL, reply);
}

static uint32 fade_effects(void)
{
    FUNCTION_MARKER(0x801480D0, "FULL.CAVE.OVL");
    return fade_objects(((sint32)level_metadata.object_count));
}

static uint32 fade_objects(sint32 initial_count)
{
    uint8 *points;
    uint32 idx = 0, definition, path_kind;
    GAME_OBJECT *actor;
    uint32 reply = initial_count, more;
    sint32 kind, count;
    sint16 id;
    FUNCTION_MARKER(0x801480D8, "FULL.CAVE.OVL");
    if (initial_count <= 0)
        return reply;
    do
    {
        kind = 666;
        if (idx != 666)
        {
            definition = level_object_at(idx)->definition_index;
            kind = ((sint16)(uint16)level_definition_read(definition).classification);
        }
        if (kind == 54)
        {
            /* sf-cave-path-output-error repair */
            if (!LevelGetPathInfo((sint32)idx, &path_kind, &points))
                output_fail("path lookup", (sint32)idx);
            id = (sint16)idx;
            if (path_kind == 1)
                reply = ParticleFireFade(id);
            else
                reply = ParticleSmokeFade(id);
            if (!reply)
            {
                actor = level_object_at(idx)->actor;
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            }
        }
        count = level_metadata.object_count;
        ++idx;
        more = (sint32)idx < count;
    } while (more);
    return more;
}

static uint32 launch(void)
{
    FUNCTION_MARKER(0x801481F4, "FULL.CAVE.OVL");
    return launch_state(silo.started);
}

const TIMER_CALLBACK launch_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = launch};

static uint32 launch_state(uint32 already_started)
{
    FUNCTION_MARKER(0x801481FC, "FULL.CAVE.OVL");
    uint32 pending, point_count, reply;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    uint32 link_id;
    MISSION_OBJECTIVE_STATE *objectives;
    sint32 health;
    VEC3 pos;
    if (already_started)
        return already_started;
    pending = silo.movie;
    if (pending)
        return pending;
    objects = level_object_table();
    object = level_object_from(objects, silo.missile);
    health = (sint16)object->actor->parameters->health;
    if (health <= 0)
        return health;
    link_id = object->reference_id;
    if (link_id != 0xFFFFFFFF)
        deactivate_linked_actor(level_object_from(objects, link_id)->actor);
    object = level_object_at(silo.launch);
    link_id = object->reference_id;
    if (link_id != 0xFFFFFFFF)
    {
        do
        {
            ACTOR_MOVEMENT *motion;
            actor = level_object_at(link_id)->actor;
            motion = actor->movement;
            actor->flags[0] = (uint8)(actor->flags[0] & 0xF7 | 5);
            motion->path_point = 0;
            actor->movement->path_reverse = 0;
            PathSetPositionToPoint(actor, 0);
            link_id = level_object_at(link_id)->reference_id;
        } while (link_id != 0xFFFFFFFF);
        ObjectRefMultiSYSPOSTMSG0((sint16)(uint16)silo.launch, 20, 3);
    }
    object = level_object_at(silo.missile);
    actor = object->actor;
    actor->flags[0] = (uint8)(actor->flags[0] | 0x18);
    MovementAddGobj(actor);
    point_count = PathGetNumPoints(actor);
    PathGetPoint(actor, point_count - 1, &pos);
    actor->mode = pos.v[1];
    SysPlaySong(0, 24, actor, 0);
    object_loop_sound_suppressed = 1;
    launch_scene();
    fade_effects();
    link_id = silo.missile;
    SysPostMessage(10, 4, link_id, link_id, 0, 0, 0, 0);
    objectives = mission_objectives_active;
    silo.started = (uint8)1;
    if (objectives && objectives->objectives_completed & 1)
    {
        SysExeTickQueueTimer(&switch_timer, 320, 0, 1);
        reply = InterfaceStartCountdown(180, 0, missile_timeout);
    }
    else
    {
        if ((uint8)UseObjectAlreadyInList(actor->identity))
        {
            PickupRemoveUseMsg(actor->identity);
            SysPostMessage(25, 5, actor->identity, ((sint32)player_actor_index), 0, 0, 0, 0);
        }
        reply = LevelMissionFailed(1, 83, 0);
    }
    return SysExeTickQueueTimer(&failure_timer, 150, 0, reply);
}

static uint32 radio_allowed(void)
{
    FUNCTION_MARKER(0x801484FC, "FULL.CAVE.OVL");
    if (level_mission.failure_pending || mission_objectives_active && mission_objectives_active->objectives_completed & 1)
        return 0;
    return 1;
}

static const uint32 radio_tracks[10] = {86, 87, 88, 89, 90, 91, 92, 93, 94, 95};

static const XA_SEQUENCE_CONFIG radio_cfg = {.gate = radio_allowed, .tracks = radio_tracks, .count = 10};

XA_SEQUENCE cave_radio = {.cfg = &radio_cfg};

static uintptr schedule_missile_deadlines(void)
{
    FUNCTION_MARKER(0x80148544, "FULL.CAVE.OVL");
    uintptr reply = SysExeTickQueueTimer(&launch_timer, 1200, 0, 0);
    return SysExeTickQueueTimer(&xa_sequence_start_timer, 960, (uintptr)&cave_radio, reply);
}

static const SCENE_COMPLETION launch_callback = {.kind = SCENE_COMPLETION_UINTPTR, .function.pointer_word = schedule_missile_deadlines};

uint32 SiloMissileAction(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80148588, "FULL.CAVE.OVL");
    VEC3 pos;
    ACTOR_MOVEMENT *motion;
    uint32 step;
    sint16 id;
    pos.u[0] = actor->animation->frame->world.t[0];
    pos.u[1] = actor->animation->frame->world.t[1];
    pos.u[2] = actor->animation->frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    if (!(scene_update_clock & 3))
    {
        pos.u[1] -= 1952;
        ParticleExplosion(actor->identity, &pos, 4096, 0);
        pos.u[1] -= 288;
        ParticleExplosion(actor->identity, &pos, 2048, 0);
    }
    if ((sint32)pos.u[1] < (sint32)actor->mode)
    {
        motion = actor->movement;
        step = missile_step.u[0];
        motion->translation.next[3].u[0] += step;
        motion = actor->movement;
        step = missile_step.u[1];
        motion->translation.next[3].u[1] += step;
        motion = actor->movement;
        step = missile_step.u[2];
        motion->translation.next[3].u[2] += step;
        id = actor->identity;
        return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
    }
    else
    {
        uint32 reply;
        actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFB | 2);
        actor->flags[0] = (uint8)(actor->flags[0] & 0xF7);
        MovementRemoveGobj(actor);
        reply = SysStopSong(0, 24);
        object_loop_sound_suppressed = 0;
        return reply;
    }
}

static void missile_damage(sint16 victim, sint16 context)
{
    uint32 object_id = victim;
    FUNCTION_MARKER(0x80148730, "FULL.CAVE.OVL");
    sint16 id;
    uint32 definition;
    if (context != (sint32)player_actor_index)
    {
        (void)player_actor_index;
        return;
    }
    if (silo.warned)
    {
        (void)(object_id << 16);
        return;
    }
    id = object_id;
    if (id == 666)
    {
        (void)((uint32)id << 2);
        return;
    }
    definition = level_object_at(id)->definition_index;
    if (((sint16)(uint16)level_definition_read(definition).classification) != 108)
    {
        (void)1;
        return;
    }
    silo.warned = (uint8)1;
    {
        SysPlayXA(39, 0, 1);
        return;
    }
}

static void silo_death(sint16 id, sint16 context)
{
    FUNCTION_MARKER(0x801487E4, "FULL.CAVE.OVL");
    uint32 definition;
    uint32 missile_id;
    LEVEL_OBJECT_TABLE objects;
    uint32 link_id;
    VEC3 pos;
    if (id == npc_population.scripted[1] && !level_mission.failure_started)
    {
        LevelDoEOL(0);
        return;
    }
    if (id == 666)
        return;
    definition = level_object_at(id)->definition_index;
    if (((sint16)(uint16)level_definition_read(definition).classification) != 108)
        return;
    level_mission.failure_started = 1;
    LevelMissionFailed(0, -1, 0);
    missile_id = silo.missile;
    objects = level_object_table();
    link_id = level_object_from(objects, missile_id)->reference_id;
    if (link_id != 0xFFFFFFFF)
        deactivate_linked_actor(level_object_from(objects, link_id)->actor);
    if ((uint8)SysSoundIsXAPlaying())
        SysStopXA();
    ObjectBigExplosionFX(id, &pos, 4096, 5, 10);
    apply_player_failure();
    SysExeTickQueueTimer(&launch_timer, 0, 0, 0);
}

static uint32 silo_resume(void)
{
    FUNCTION_MARKER(0x80148964, "FULL.CAVE.OVL");
    return SysPlaySong(0, 12, 0, 0);
}

static const MOVIE_RESUME_CALLBACK silo_resume_cb = {.kind = MOVIE_RESUME_UNSIGNED, .invoke.unsigned_function = silo_resume};

static uint32 silo_stop(void)
{
    FUNCTION_MARKER(0x80148990, "FULL.CAVE.OVL");
    SysStopSong(0, 9);
    return SysStopSong(0, 12);
}

static uint32 outro(sint16 id)
{
    FUNCTION_MARKER(0x801489C0, "FULL.CAVE.OVL");
    return conclude(id, level_mission.failure_pending);
}

static uint32 conclude(sint16 id, uint32 failure)
{
    FUNCTION_MARKER(0x801489C8, "FULL.CAVE.OVL");
    if (!failure)
    {
        InterfaceCountdownAbort();
        ObjectDoMovieEx("SILO2", 45, id, id);
    }
    return 0;
}

static uint32 launch_abort(sint16 id)
{
    FUNCTION_MARKER(0x80148A18, "FULL.CAVE.OVL");
    uint32 pending = level_mission.failure_pending;
    MISSION_OBJECTIVE_STATE *objectives;
    if (pending)
        return pending;
    SysPostMessage(27, 5, id, (sint32)silo.codes, 0, 0, 0, 0);
    objectives = mission_objectives_active;
    if (objectives)
    {
        if (!(objectives->objectives_active & 1))
            LevelObjectiveAdd(0, -1, 0);
        objectives = mission_objectives_active;
        objectives->objectives_completed |= 1;
    }
    SysPostMessage(18, 5, id, (sint32)silo.launch, 0, 0, 0, 0);
    SysExeTickQueueTimer(&launch_timer, 0, 0, 0);
    SysExeTickQueueTimer(&xa_sequence_start_timer, 0, 0, 0);
    return SysStopXA();
}

static uint32 quips(sint16 id)
{
    FUNCTION_MARKER(0x80148B20, "FULL.CAVE.OVL");
    LEVEL_OBJECT_DESCRIPTOR *object = level_object_at(id);
    if (object->reference_id == 0xFFFFFFFF || mission_objectives_active && mission_objectives_active->objectives_completed & 1)
        return 1;
    return 0;
}

static uint32 activate_silo_control(sint16 id)
{
    FUNCTION_MARKER(0x80148B8C, "FULL.CAVE.OVL");
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 link_id;
    uint32 control_id;
    uint32 flags;
    if (id == (sint32)silo.launch)
    {
        if (level_mission.failure_pending)
            goto clear_object_flag;
        if (!mission_objectives_active || !(mission_objectives_active->objectives_completed & 1))
            goto clear_object_flag;
        silo.movie = (uint8)1;
        return ObjectDoMovieEx("SILO", 45, id, id);
    }
    if (id == (sint32)silo.exit)
    {
        if (level_mission.failure_pending)
            goto clear_object_flag;
        if (!mission_objectives_active || !(mission_objectives_active->objectives_completed & 1))
            goto clear_object_flag;
        SysExeTickQueueTimer(&failure_timer, 0, 0, 1);
        ObjectTeleportPlayer(id, TerrainGetSectorIdByName("C3"));
        scene_damage();
        control_id = silo.control;
        return SysPostMessage(18, 3, control_id, control_id, 0, 0, 0, 0);
    }
    object = level_object_at(id);
    link_id = object->reference_id;
    if (link_id == 0xFFFFFFFF)
        return 0xFFFFFFFF;
    return SysPostMessage(24, 3, id, link_id, 0, 0, 0, 0);
clear_object_flag:
    object = level_object_at(id);
    flags = (uint16)object->flags & 0xFFDF;
    level_object_set_flags(object, ((uint16)flags), 0x0000FFFF);
    return flags;
}

static uint32 silo_movie(sint16 id)
{
    FUNCTION_MARKER(0x80148D5C, "FULL.CAVE.OVL");
    sint32 kind = 666;
    uint32 definition;
    MISSION_OBJECTIVE_STATE *objectives;
    if (id != 666)
    {
        definition = level_object_at(id)->definition_index;
        kind = ((sint16)(uint16)level_definition_read(definition).classification);
    }
    if (kind == 34)
    {
        silo.movie = (uint8)0;
        ObjectTeleportPlayer(id, TerrainGetSectorIdByName("C3"));
        launch();
        objectives = mission_objectives_active;
        if (objectives)
            objectives->conditions_active &= ~2;
        return LevelObjectiveComplete(0);
    }
    else
    {
        sint16 npc_id = npc_population.scripted[1];
        GAME_OBJECT *actor = level_object_at(npc_id)->actor;
        uint32 flags = actor->runtime_flags[3] & 0xFD;
        uint16 message;
        const char *text;
        uint32 reply = 0xFFFF;
        actor->runtime_flags[3] = (uint8)flags;
        LevelObjectiveAdd(2, -1, flags);
        objectives = mission_objectives_active;
        if (objectives)
            objectives->conditions_active &= ~4;
        LevelObjectiveComplete(1);
        text = mission_briefing_updated_text;
        mission_briefing_active = &cave_updated_briefing;
        message = TextStatusMessage(text, 0);
        if (message != 0xFFFF)
            reply = TextStringMakeNoise(message, 1);
        sound_set_offset(50);
        return reply;
    }
}

static sint32 silo_ambient(void)
{
    FUNCTION_MARKER(0x80148F04, "FULL.CAVE.OVL");
    return -1;
}

static const char *silo_prompt(sint16 id, sint16 event)
{
    FUNCTION_MARKER(0x80148F0C, "FULL.CAVE.OVL");
    if (event == 4)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        uint32 link_id = level_object_from(objects, id)->reference_id;
        sint32 kind;
        if (link_id == 0xFFFFFFFF)
            kind = -1;
        else if (link_id == 666)
            kind = 666;
        else
        {
            uint32 definition = level_object_from(objects, link_id)->definition_index;
            kind = ((sint16)(uint16)level_definition_read(definition).classification);
        }
        return kind == 11 ? "Elevator Call Switch" : NULL;
    }
    if (event == 1)
        return "Command Computer";
    if (event == 3)
        return "R-9 Devyatka Missile";
    return NULL;
}

static const INTERACTION_TEXT_CALLBACK silo_prompt_cb = {INTERACTION_TEXT_IDENTITY_EVENT, {.identity_event = silo_prompt}};

static const char *codes(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80149000, "FULL.CAVE.OVL");
    return event == 5 ? "Need missile codes" : "Lock Code Required";
}

static const INTERACTION_TEXT_CALLBACK codes_cb = {INTERACTION_TEXT_WORD_EVENT, {.word_event = codes}};

static uint32 cave3(uint32 phase)
{
    const char *label;
    FUNCTION_MARKER(0x80149034, "FULL.CAVE.OVL");
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 reply, started;
    uint32 idx;
    sint16 npc_id;
    silo.launch = 0xFFFFFFFF;
    silo.exit = 0xFFFFFFFF;
    silo.control = 0xFFFFFFFF;
    silo.codes = 0xFFFFFFFF;
    silo.missile = 0xFFFFFFFF;
    silo.warned = (uint8)0;
    mission_objectives_restore(&cave_objective_states[1], 0);
    objectives = mission_objectives_active;
    if (!objectives->objectives_active)
    {
        reply = LevelObjectiveAdd(0, -1, 0);
        reply = LevelObjectiveAdd(1, -1, reply);
        objectives = mission_objectives_active;
        if (objectives)
        {
            reply = objectives->conditions_active | 7;
            objectives->conditions_active = reply;
        }
        SysExeTickQueueTimer(&GameCamCheckScriptCamDoneCallback_timer, 20, (uintptr)&launch_callback, reply);
    }
    objectives = mission_objectives_active;
    cave_objective_states[1].objectives.names[2] = objective_target_text;
    if (objectives && objectives->objectives_completed & 2)
    {
        mission_briefing_active = &cave_updated_briefing;
        sound_set_offset(50);
    }
    if (phase == 3)
        silo_resume();
    else
        movie_resume_callback = &silo_resume_cb;
    DamageSetDamagedCallback(missile_damage);
    damage_on_death(silo_death);
    LevelSetObjectiveInstructionsCallback(&silo_completion_callback);
    LevelSetObjectiveInstructionsCallback(&silo_completion_callback);
    UseSetBombCallback(&silo_bomb_callback);
    UseSetLevSpecObjCallback(launch_abort);
    ObjectSetQuipObjectCallback(quips);
    level_object_notification_set(&cave_silo_object_notification);
    ObjectSetAmbientSndIdxCallback(&silo_ambient_callback);
    ObjectSetMovieDoneCallback(&silo_movie_callback);
    SetLockedStringCallback(&codes_cb);
    interaction_on_use(&silo_prompt_cb);
    started = mission_objectives_active ? mission_objectives_active->objectives_completed & 2 : 0;
    // the original loads the count before publishing these two bytes
    {
        sint32 count = level_metadata.object_count;
        silo.started = (uint8)started;
        silo.movie = (uint8)0;
        idx = 0;
        while ((sint32)idx < count)
        {
            sint32 kind = 666;
            if (idx != 666)
            {
                uint32 definition = level_object_at(idx)->definition_index;
                kind = ((sint16)(uint16)level_definition_read(definition).classification);
            }
            if (kind == 48 || kind == 54)
            {
                uint32 set_flags = kind == 48;
                if (!set_flags)
                {
                    set_flags = mission_objectives_active && mission_objectives_active->objectives_completed & 1;
                }
                if (set_flags)
                {
                    GAME_OBJECT *actor = level_object_at(idx)->actor;
                    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
                }
            }
            else if (kind == 34)
            {
                uint32 variant = level_object_at(idx)->setting;
                if (variant == 2)
                    silo.launch = idx;
                else if (variant == 3)
                    silo.exit = idx;
            }
            else if (kind == 108)
            {
                GAME_OBJECT *actor = level_object_at(idx)->actor;
                ANIMATION *anim = actor->animation;
                ANIMATION_MASTER *master;
                silo.missile = idx;
                anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
                master = actor->animation->master;
                master->flags |= 0x8000;
                actor->runtime_flags[1] = (uint8)250;
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 4);
                MovementGobjInit(actor, 0, NULL, NULL, 0);
                PhysicsGobjBasicInit(actor, 4096, 0);
            }
            else if (kind == 5)
            {
                LEVEL_OBJECT_DESCRIPTOR *object = level_object_at(idx);
                GAME_OBJECT *actor = object->actor;
                OBJECT_PARAMETERS *params = actor->parameters;
                silo.codes = idx;
                params->capacity = (uint16)0x7FFF;
                params->health = (uint16)0x7FFF;
                if (object->reference_id != 0xFFFFFFFF)
                    silo.control = object->reference_id;
            }
            count = level_metadata.object_count;
            ++idx;
        }
    }
    npc_id = npc_population.scripted[1];
    if (npc_id != -1)
    {
        GAME_OBJECT *actor = level_object_at(npc_id)->actor;
        if (actor->runtime_flags[2] == 2)
        {
            label = interface_character_names[INTERFACE_CHARACTER_RHOEMER];
            OBJECT_PARAMETERS *params = actor->parameters;
            objectives = mission_objectives_active;
            interface_radar.secondary_label = label;
            params->health = (uint16)0x7FFF;
            if (!objectives || !(objectives->objectives_completed & 2))
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
        }
    }
    objectives = mission_objectives_active;
    if (objectives)
    {
        if (objectives->objectives_completed & 1 && !(objectives->objectives_completed & 2))
        {
            uint32 link_id = level_object_at(silo.launch)->reference_id;
            while (link_id != 0xFFFFFFFF)
            {
                GAME_OBJECT *actor;
                ACTOR_MOVEMENT *motion;
                uint32 point_count;
                actor = level_object_at(link_id)->actor;
                motion = actor->movement;
                motion->path_reverse = 0;
                point_count = PathGetNumPoints(actor);
                motion = actor->movement;
                motion->path_point = point_count - 1;
                PathSetPositionToPoint(actor, 0);
                link_id = level_object_at(link_id)->reference_id;
            }
            launch();
        }
    }
    default_hit_material = 15;
    return 15;
}

const LEVEL_INITIALIZER silo_level_initializer = {.kind = LEVEL_INITIALIZER_PHASE, .invoke.phase = cave3};

const LEVEL_OBJECT_NOTIFICATION cave_object_notification = {
    LEVEL_NOTIFICATION_INDEX_RESULT,
    {.index_result = add_actor_link_objective},
};

const LEVEL_OBJECT_NOTIFICATION cave_silo_object_notification = {
    LEVEL_NOTIFICATION_INDEX_RESULT,
    {.index_result = activate_silo_control},
};

const LEVEL_COMPLETION_CALLBACK cave_completion_callback = {LEVEL_COMPLETION_UNSIGNED, {.unsigned_call = silence}};

const LEVEL_COMPLETION_CALLBACK silo_completion_callback = {LEVEL_COMPLETION_UNSIGNED, {.unsigned_call = silo_stop}};

static const OBJECT_AMBIENT_CALLBACK cave_ambient_callback = {OBJECT_AMBIENT_SIGNED, {.signed_call = cave_ambient}};

static const OBJECT_SETTING_CALLBACK cave_setting_callback = {OBJECT_SETTING_POINTER_RESULT, {.pointer_result = apply_actor_fog}};

static const OBJECT_AMBIENT_CALLBACK silo_ambient_callback = {OBJECT_AMBIENT_SIGNED, {.signed_call = silo_ambient}};

static const OBJECT_RESULT_CALLBACK silo_movie_callback = {OBJECT_RESULT_INDEX, {.index = silo_movie}};

static const OBJECT_RESULT_CALLBACK cave_bomb_callback = {OBJECT_RESULT_INDEX, {.index = safety}};

static const OBJECT_RESULT_CALLBACK silo_bomb_callback = {OBJECT_RESULT_INDEX, {.index = outro}};
