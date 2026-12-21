#include "game.h"

#include "npc.h"

#include "damage.h"
#include "common.h"

#include "character.h"
#include "particle.h"
#include "collision.h"
#include "voice.h"
#include "render.h"
#include "camera.h"
#include "pickup.h"
#include "baseext.h"

#include "chopper.h"
#include "level.h"
#include "object.h"

#include "interface.h"
#include "runtime.h"
#include "player.h"
#include "sound.h"
#include "weapon.h"
#include "events.h"
#include "timer.h"

static sint32 NPCUninitSlot(GAME_OBJECT *actor);
static sint32 npcRequestKneel(GAME_OBJECT *actor);
static sint32 NPCLosToPCProcess(sint32 ignore_id, sint32 target_id);
static sint32 NPCDoShootingSchedule(void);
static sint32 NPCLosUpdateOtherStuff(sint32 id);
static sint32 NPCGetMoveMode(GAME_OBJECT *actor);
static intptr doShootingLogic(GAME_OBJECT *actor);
static sint32 NPCRandomActions(GAME_OBJECT *actor);
static sint32 NPCPlayRandXA(GAME_OBJECT *actor, sint32 event);
static sint32 NPCCreateGenerator(const LEVEL_TERRAIN_GENERATOR *generator, sint32 id, sint32 path_idx, sint32 model_idx);
static uint32 NPCPutFireOnNPCHide(sint32 id);
static void NPCSound(sint32 filter, const VEC3 *pos, sint32 radius, sint32 excluded);
static void LevelSetLevelSpecificNpcID2(uint32 id);
static void LevelSetLevelSpecificNpcID(uint32 id);
static sint32 fire_active(sint16 id);

typedef struct
{
    const NPC_IDENTITY_CALLBACK *combat;
    const NPC_IDENTITY_CALLBACK *deactivated;
    const NPC_IDENTITY_CALLBACK *range_entered;
    const NPC_IDENTITY_CALLBACK *range_exited;
    const NPC_IDENTITY_CALLBACK *range_steady;
} NPC_CALLBACK_STATE;

static NPC_CALLBACK_STATE npc_callbacks;
NPC_DEBUG_OPTIONS npc_debug_options;
NPC_SELECTION_STATE npc_selection;
uint16 npc_saved_weapon_kind;
static uint16 npc_release_ticks;
static const sint16 npc_voice_cycle_tracks[4] = {395, 390, 395, 391};
static uint8 npc_voice_cycle;
static uint8 npc_level13_voice_attempted;
static sint32 npc_kneel_decision;

static void destroy(sint32 id, sint32 target_id);

void NPCActionDoneCAS(sint16 id, sint32 event)
{
    GAME_OBJECT *actor;
    NPC_STATE *state;
    FUNCTION_MARKER(0x800232E0, "SCUS_942.40");
    if (id == ((sint32)player_actor_index))
        return;
    actor = level_object_at(id)->actor;
    if (event - 10u >= 76)
        return;
    switch (event)
    {
        case 10:
        case 11:
        case 46:
        case 47:
        case 48:
        case 62:
        case 72:
        case 76:
        case 85:
            state = actor->state;
            if (state)
            {
                if (state->queued_action == (uint32)event)
                    state->queued_action = 0;
            }
            break;
        case 51:
            state = actor->state;
            state->queued_action = 0;
            break;
        default:
            break;
    }
    return;
}

static void npc_call_identity(const NPC_IDENTITY_CALLBACK *callback, sint16 id)
{
    switch (callback->kind)
    {
        case NPC_IDENTITY_SHORT:
            callback->invoke.short_identity(id);
            return;
        case NPC_IDENTITY_WORD:
            callback->invoke.word_identity((uint32)(sint32)id);
            return;
        case NPC_IDENTITY_POINTER_RESULT:
            callback->invoke.pointer_identity((uint32)(sint32)id);
            return;
        case NPC_IDENTITY_SHORT_POINTER_RESULT:
            callback->invoke.pointer_short_identity(id);
            return;
        case NPC_IDENTITY_SHORT_VOID:
            callback->invoke.void_short_identity(id);
            return;
    }
    DEBUG_OUTPUT(fputs("NPC callback: invalid descriptor kind\n", stderr));
    abort();
}

static uint32 npc_shooting_enabled = 1;
static VEC3 npc_turn_dir;
static VEC4 npc_move_dir;
NPC_POSITION_CACHE npc_position_cache;
NPC_POPULATION_STATE npc_population;

enum
{
    NPC_GENERATOR_SLOT_COUNT = 5
};

typedef struct
{
    uint8 generator_idx;
    uint8 path_idx;
    uint8 model_idx;
} NPC_SPAWN;

static NPC_SPAWN npc_spawns[NPC_GENERATOR_SLOT_COUNT];

static const uint8 npc_fire_parts[4][4] = {
    {
     11, 9,
     11, 13,
     },
    {
     5,  3,
     5,  13,
     },
    {
     12,  10,
     12,  14,
     },
    {
     6, 4,
     6, 14,
     },
};

static const uint8 npc_fire_shift[21] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 0,
};

static const uint16 npc_spawn_health[21] = {
    100, 100, 100, 100, 100, 100, 100, 150, 150, 150, 150, 150, 150, 150, 200, 200, 200, 200, 200, 200, 100,
};
static VEC3 npc_away_dir;
static VEC3 npc_spawn_pos;
static VEC3 npc_spawn_proj;

typedef struct
{
    const sint16 *tracks;
    uint8 count;
} NPC_VOICE_POOL;

static const sint16 npc_voice_tracks[][6] = {
    {389, 392},
    {389, 393},
    {410, 419, 423},
    {318, 319, 320, 321},
    {316, 317},
    {322, 324, 326, 350},
    {354, 358, 334},
    {213},
    {212, 214, 215, 216, 217},
    {279, 280, 281},
    {277, 278},
    {248, 249, 250, 275, 276},
    {246, 247},
    {244, 245, 260},
    {257, 265},
    {257, 265},
    {139, 140, 141},
    {234, 235, 236},
    {243},
    {238},
    {239, 240, 241},
    {219, 220, 221, 222, 223, 224},
    {218},
    {298, 299},
    {307, 308, 309, 312, 314},
    {300, 303, 306},
    {301, 311, 313, 315},
    {485, 490, 482, 483, 484},
};

static const NPC_VOICE_POOL npc_voice_pools[NPC_VOICE_CATEGORY_COUNT][NPC_VOICE_EVENT_COUNT] = {
    {
     {NULL, 2},
     {npc_voice_tracks[0], 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     },
    {
     {NULL, 2},
     {npc_voice_tracks[1], 2},
     {npc_voice_tracks[2], 3},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     },
    {
     {npc_voice_tracks[3], 4},
     {npc_voice_tracks[4], 2},
     {NULL, 2},
     {npc_voice_tracks[5], 4},
     {npc_voice_tracks[6], 3},
     {NULL, 2},
     },
    {
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     {npc_voice_tracks[7], 1},
     {npc_voice_tracks[7], 1},
     {npc_voice_tracks[8], 5},
     },
    {
     {npc_voice_tracks[9], 3},
     {npc_voice_tracks[10], 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     },
    {
     {npc_voice_tracks[11], 5},
     {npc_voice_tracks[12], 2},
     {npc_voice_tracks[13], 3},
     {npc_voice_tracks[14], 2},
     {npc_voice_tracks[15], 2},
     {NULL, 2},
     },
    {
     {npc_voice_tracks[16], 3},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     },
    {
     {npc_voice_tracks[17], 3},
     {NULL, 2},
     {npc_voice_tracks[18], 1},
     {npc_voice_tracks[19], 1},
     {npc_voice_tracks[19], 1},
     {npc_voice_tracks[20], 3},
     },
    {
     {npc_voice_tracks[21], 6},
     {npc_voice_tracks[22], 1},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     },
    {
     {npc_voice_tracks[23], 2},
     {NULL, 2},
     {npc_voice_tracks[24], 5},
     {NULL, 2},
     {npc_voice_tracks[25], 3},
     {npc_voice_tracks[26], 4},
     },
    {
     {NULL, 2},
     {npc_voice_tracks[0], 2},
     {NULL, 2},
     {npc_voice_tracks[27], 5},
     {npc_voice_tracks[27], 5},
     {npc_voice_tracks[27], 5},
     },
    {
     {NULL, 2},
     {npc_voice_tracks[1], 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     {NULL, 2},
     },
};

uint16 npc_voice_played[NPC_VOICE_CATEGORY_COUNT][NPC_VOICE_EVENT_COUNT];
static uint32 npc_last_voice = 0xFFFFFFFF;

static uint32 npc_weapon_profile_offset(const LEVEL_OBJECT_DESCRIPTOR *object)
{
    uint32 weapon = (uint8)object->flags, weapon_flags;
    if (weapon)
        return 32 * weapon;
    weapon_flags = object->flags & 0x3000;
    return weapon_flags == 0x1000 ? 608 : weapon_flags == 0x2000 ? 640 : 0;
}

static sint32 npc_negative_shift12(sint32 value)
{
    return (sint32)(0u - (((sint32)(0u - value)) >> 12));
}

sint32 NPCGobjInit(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    NPC_STATE *state;
    uint32 found, behavior;
    uint8 *graph;
    uint32 offset;
    uint32 rounds, capacity_override, object_flags, awareness;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    ANIMATION *anim;
    FRAME *frame;
    GAME_OBJECT *parent;
    uint32 reply;
    uint32 policy;
    VEC3 pos;
    sint32 id, actor_kind, parent_id, parent_actor_id, parent_kind;
    uint16 health;
    FUNCTION_MARKER(0x8005805C, "SCUS_942.40");
    state = actor->state;
    actor->runtime_flags[2] = 2;
    state->target_pending = 0;
    state->node = 255;
    state->node_request = 255;
    state->fire_ticks = 20;
    state->player_distance = 2400;
    state->flags = 0;
    state->prev_node = 0;
    state->action_dir.u[2] = 0;
    state->action_dir.u[1] = 0;
    state->action_dir.u[0] = 0;
    state->move_mode = 5;
    id = actor->identity;
    found = LevelGetPathInfo(id, &behavior, &level_path_cursor.vertices);
    policy = 99;
    if (level_path_cursor.vertices)
    {
        /* sf-actor-init-required-path-auxiliary repair */
        if (!found)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: 8005805C: path auxiliary missing for %d\n", id));
            abort();
        }
        policy = (sint32)behavior < 0 ? 2 : (sint32)behavior >= 99 ? 98 : behavior;
    }
    state->awareness = 0;
    state->memory_ticks = 100;
    state->sound_radius = 0;
    state->idle_ticks = 0;
    state->kneel_ticks = 0;
    state->reaction_ticks = 0;
    state->policy = policy;
    state->role = ((sint16)level_metadata.selected_level) >= 7;
    id = actor->identity;
    objects = level_object_table();
    offset = npc_weapon_profile_offset(level_object_from(objects, id));
    rounds = weapon_profile(offset >> 5)->capacity;
    state->attack_hold = 0;
    state->shot_tick = 0;
    state->rounds = rounds;
    id = actor->identity;
    if ((uint32)id != player_actor_index)
    {
        objects = level_object_table();
        capacity_override = level_object_from(objects, id)->flags & 0x4000;
    }
    else
        capacity_override = 1;
    if (capacity_override)
    {
        health = 600;
        if (id != 666)
        {
            objects = level_object_table();
            type_idx = level_object_from(objects, id)->definition_index;
            defs = level_definition_table();
            if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 2)
                health = 2400;
        }
        actor->parameters->capacity = health;
    }
    state->path_wait = 0;
    state->action_ticks = 0;
    state->step = 0;
    state->flags |= 0x800;
    NPCUninitSlot(actor);
    graph = level_path_cursor.vertices;
    /* preserve authored placement when no route is assigned */
    if (graph)
    {
        pos.u[0] = npc_path_node(graph, 0)->position[0];
        pos.u[1] = npc_path_node(graph, 0)->position[1];
        pos.u[2] = npc_path_node(graph, 0)->position[2];
        id = actor->identity;
        objects = level_object_table();
        level_object_from(objects, id)->frame.world.t[0] = pos.u[0];
        id = actor->identity;
        level_object_from(objects, id)->frame.world.t[1] = 0 - pos.u[1];
        id = actor->identity;
        level_object_from(objects, id)->frame.world.t[2] = pos.u[2];
        frame = actor->animation->frame;
        if (frame->node)
            frame_set_position(frame, 0, &pos);
        else
        {
            frame->world.t[0] = pos.u[0];
            frame = actor->animation->frame;
            frame->world.t[1] = 0 - pos.u[1];
            frame = actor->animation->frame;
            frame->world.t[2] = pos.u[2];
        }
    }
    frame_update_hierarchy(actor->animation->frame);
    graph = level_path_cursor.vertices;
    state->attack_mode = graph ? (uint8)npc_path_node(graph, 0)->flags >> 4 : 0;
    anim = actor->animation;
    anim->flags[3] &= 0xDF;
    id = actor->identity;
    objects = level_object_table();
    object = level_object_from(objects, id);
    object_flags = object->flags & 0x8000;
    if (object_flags && id != 666)
    {
        type_idx = object->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 92)
            object_flags = 0;
    }
    actor->runtime_flags[3] = object_flags ? actor->runtime_flags[3] | 2 : actor->runtime_flags[3] & 0xFD;
    state->voice_ticks = randPSX() | 0xC0;
    id = actor->identity;
    actor_kind = 666;
    if (id != 666)
    {
        objects = level_object_table();
        type_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        actor_kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
    }
    if (actor_kind != 60)
    {
        objects = level_object_table();
        offset = npc_weapon_profile_offset(level_object_from(objects, id));
        PlayerCASInit(actor, weapon_profile(offset >> 5)->flags >> 3 & 7);
    }
    state->queued_action = 0;
    id = actor->identity;
    objects = level_object_table();
    parent_id = level_object_from(objects, id)->reference_id;
    if (parent_id >= 0)
    {
        parent = level_object_from(objects, parent_id)->actor;
        if (parent)
        {
            parent_actor_id = parent->identity;
            parent_kind = 666;
            if (parent_actor_id != 666)
            {
                type_idx = level_object_from(objects, parent_actor_id)->definition_index;
                defs = level_definition_table();
                parent_kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
            }
            if (parent_kind == 46)
            {
                state->policy = 0;
                state->role = 12;
                state->flags |= 8;
            }
            else if (actor->state->policy != 2 && (parent_kind == 55 || parent_kind == 44 || parent_kind == 61 || parent_kind == 33))
                state->flags |= 0x1000000;
        }
    }
    policy = state->policy;
    if (policy < 2)
    {
        state->policy = policy + 98;
        state->flags |= 1;
        NPCSetAwarenessLevel(actor, 2, 1, 0);
        if (!(actor->state->policy & 1) && !((sint16)level_metadata.selected_level) && !(state->flags & 8))
            state->role = 2;
    }
    else
    {
        if (policy == 3)
        {
            state->policy = 90;
            LevelSetLevelSpecificNpcID2(actor->identity);
        }
        if (state->policy == 4)
        {
            state->policy = 91;
            LevelSetLevelSpecificNpcID(actor->identity);
        }
        id = actor->identity;
        objects = level_object_table();
        awareness = (level_object_from(objects, id)->flags & 0x300) >> 8;
        if (awareness >= 2)
            NPCSetAwarenessLevel(actor, awareness - 1, 1, 0);
    }
    if (level_metadata.selected_level - 11u < 2)
    {
        id = actor->identity;
        reply = 4u * id;
        if (id == 666)
            return (sint32)reply;
        objects = level_object_table();
        type_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 92)
            state->role = 10;
    }
    id = actor->identity;
    reply = 4u * id;
    if (id != 666)
    {
        objects = level_object_table();
        type_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        actor_kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
        reply = 11;
        if (actor_kind == 101)
        {
            state->role = 11;
            reply = 13;
            if (((sint16)level_metadata.selected_level) != 13)
            {
                reply = state->flags | 0x28000000;
                state->flags = reply;
            }
        }
    }
    return (sint32)reply;
}

static sint32 NPCIQEveryFrame(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    uint32 flags;
    LEVEL_OBJECT_TABLE objects;
    const NPC_POINT_PROGRAM *program;
    uint8 *graph;
    const NPC_POINT_ACTION *step;
    TARGET_CONTROL *targeting;
    uint32 kind, type_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 node_idx, action_idx, cur_node, prev_node, cur_kind, prev_kind;
    uint32 flags_snapshot, node_flags, yaw, actor_x, action_y, action_z, target_z, random_bits;
    CHARACTER_MOVEMENT *character;
    ACTOR_MOVEMENT *movement;
    GAME_OBJECT *target;
    VEC3 target_pos, start, finish;
    uint32 step_x, step_y, step_z;
    uint32 pred_x, pose_z, delta_z, dot;
    const VEC4 *dir;
    uint32 target_flags, remembered, actor_z;
    sint32 move_mode, id, ticks, action, link, level;
    sint32 step_q12;
    volatile uint32 pred_y;
    volatile sint16 forward_x, forward_y, forward_z;
    FUNCTION_MARKER(0x8005DE18, "SCUS_942.40");
    state = actor->state;
    move_mode = state->move_mode;
    if (state->kneel_ticks)
        state->kneel_ticks -= 1;
    if (state->reaction_ticks)
        state->reaction_ticks -= 1;
    if (state->fire_ticks)
        state->fire_ticks -= 1;
    if (state->queued_action == 62)
    {
        if (state->reload_ticks)
            state->reload_ticks -= 1;
        else
            state->queued_action = 0;
    }
    if (state->voice_ticks)
    {
        if ((scene_update_clock & 1) == (((uint16)actor->identity) & 1u))
            state->voice_ticks -= 1;
    }
    else if (actor->state->role >= 3 && state->awareness == 2 && (state->role != 9 || !(state->flags & 0x100)))
        NPCPlayRandXA(actor, 5);
    if (state->awareness)
    {
        id = actor->identity;
        if (!(scene_update_clock + id & 31))
        {
            kind = 666;
            if (id != 666)
            {
                objects = level_object_table();
                type_idx = level_object_from(objects, id)->definition_index;
                defs = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
            }
            if (kind != 92)
                NPCSound(5, &actor->movement->translation.cur[0].xyz, 960, id);
        }
    }
    if (state->flags & 0x400)
    {
        action_idx = state->step;
        program = state->program;
        ticks = (sint16)state->action_ticks;
        step = &program->actions[action_idx];
        action = step->action;
        npc_point_move_mode = step->move_mode;
        if (ticks == 32767)
        {
            program = state->program;
            doPointAction(actor, program->actions[action_idx].action);
        }
        else
            state->action_ticks = ticks - 1;
        if ((sint16)state->action_ticks <= 0)
        {
            ++action_idx;
            if (action)
            {
                program = state->program;
                const NPC_POINT_PROGRAM *program_base = state->program;
                state->action_ticks = program->actions[action_idx].duration;
                if (program_base->actions[action_idx].random_mask)
                {
                    random_bits = randPSX();
                    program = state->program;
                    state->action_ticks += program->actions[action_idx].random_mask & random_bits;
                }
                program = state->program;
                flags = state->flags;
                if (program->actions[action_idx].hold_fire)
                    flags |= 0x8000;
                else
                    flags &= ~0x8000;
                state->flags = flags;
                if (state->flags & 0x8000)
                    state->attack_hold = 0;
                program = state->program;
                doPointAction(actor, program->actions[action_idx].action);
                state->step = action_idx;
            }
            else
            {
                state->flags &= ~0x400;
                state->action_ticks = 0;
                state->step = 0;
                state->flags = (state->flags | 0x800) & ~0x8000;
            }
        }
        action_y = state->action_dir.u[1];
        action_z = state->action_dir.u[2];
        npc_move_dir.u[0] = state->action_dir.u[0];
        npc_move_dir.u[1] = action_y;
        npc_move_dir.u[2] = action_z;
        npc_move_dir.u[3] = state->action_dir.u[3];
        move_mode = ((sint16)npc_point_move_mode);
    }
    flags = state->flags;
    if (flags & 0x400)
        goto movement;
    graph = level_path_cursor.vertices;
    if (!graph)
    {
        move_mode = 5;
        goto movement;
    }
    if (flags & 0x40000 || actor->state->flags & 0x80000 || flags & 0x1000)
        move_mode = 5;
    else if (!(flags & 0x800))
    {
        node_idx = state->node;
        target_pos.u[0] = npc_path_node(graph, node_idx)->position[0];
        node_idx = state->node;
        target_pos.u[1] = npc_path_node(graph, node_idx)->position[1];
        node_idx = state->node;
        target_pos.u[2] = npc_path_node(graph, node_idx)->position[2];
        step_q12 = actor->movement->translation.next[1].u[0];
        step_x = step_q12 < 0 ? npc_negative_shift12(step_q12) : step_q12 >> 12;
        step_q12 = actor->movement->translation.next[1].u[1];
        step_y = step_q12 < 0 ? npc_negative_shift12(step_q12) : step_q12 >> 12;
        step_q12 = actor->movement->translation.next[1].u[2];
        step_z = step_q12 < 0 ? npc_negative_shift12(step_q12) : step_q12 >> 12;
        pred_x = actor->movement->translation.next[0].u[0] + step_x;
        pred_y = actor->movement->translation.next[0].u[1] + step_y;
        pose_z = actor->movement->translation.next[0].u[2];
        npc_move_dir.u[0] = target_pos.u[0] - pred_x;
        npc_move_dir.u[1] = 0;
        delta_z = target_pos.u[2] - (pose_z + step_z);
        npc_move_dir.u[2] = delta_z;
        dot = state->action_dir.u[0] * npc_move_dir.u[0];
        dot += state->action_dir.u[2] * delta_z;
        if ((sint32)dot > 0)
        {
            if (flags & 0x200000)
            {
                NPCRethinkNextPoint(actor, level_path_cursor.vertices);
                state->flags &= ~0x200000;
            }
            cur_node = state->node;
            graph = level_path_cursor.vertices;
            prev_node = state->prev_node;
            cur_kind = (npc_path_node(graph, cur_node)->flags & 0xF00u) >> 8;
            prev_kind = (npc_path_node(graph, prev_node)->flags & 0xF00u) >> 8;
            if (cur_kind == prev_kind)
            {
                if (state->awareness)
                {
                    if (cur_kind == 2)
                    {
                        npcRequestKneelRelease(actor);
                        move_mode = 6;
                    }
                }
                else if (cur_kind == 3)
                    move_mode = 7;
            }
        }
        else
        {
            flags_snapshot = state->flags;
            state->flags = flags_snapshot & ~0x200000;
            if (flags_snapshot & 0x4000 || state->awareness == 1)
                initPointAction(level_path_cursor.vertices, actor, 6);
            else
                initPointAction(level_path_cursor.vertices, actor, 0);
        }
    }
    flags = state->flags;
    if (move_mode == 5 || !(flags & 0x800))
        goto movement;
    if (state->path_wait & 31)
    {
        move_mode = 5;
        state->path_wait += 1;
    }
    else
    {
        node_idx = state->node;
        graph = level_path_cursor.vertices;
        start.u[0] = npc_path_node(graph, node_idx)->position[0];
        node_idx = state->node;
        start.u[1] = npc_path_node(graph, node_idx)->position[1];
        node_idx = state->node;
        start.u[2] = npc_path_node(graph, node_idx)->position[2];
        node_idx = state->node;
        node_flags = (uint8)npc_path_node(graph, node_idx)->flags;
        state->attack_mode = node_flags >> 4;
        graph = level_path_cursor.vertices;
        if (NPCPickNextPoint(actor, graph, state->node))
        {
            node_idx = state->node;
            graph = level_path_cursor.vertices;
            finish.u[0] = npc_path_node(graph, node_idx)->position[0];
            node_idx = state->node;
            finish.u[1] = npc_path_node(graph, node_idx)->position[1];
            node_idx = state->node;
            finish.u[2] = npc_path_node(graph, node_idx)->position[2];
            character = actor->movement->character;
            character->route_dirty = 1;
            character = actor->movement->character;
            character->route_start.u[0] = start.u[0];
            character->route_start.u[1] = start.u[1];
            character->route_start.u[2] = start.u[2];
            character->route_start.u[3] = 0;
            character = actor->movement->character;
            character->route_end.u[0] = finish.u[0];
            character->route_end.u[1] = finish.u[1];
            character->route_end.u[2] = finish.u[2];
            character->route_end.u[3] = 0;
            actor_x = npc_position_cache.actor.u[0];
            state->action_dir.u[1] = 0;
            state->action_dir.u[0] = finish.u[0] - actor_x;
            state->action_dir.u[2] = finish.u[2] - npc_position_cache.actor.u[2];
            movement = actor->movement;
            movement->floor_height = start.u[1];
            GTEMath_VectorNormal(&state->action_dir.xyz, &state->action_dir.xyz);
            action_y = state->action_dir.u[1];
            action_z = state->action_dir.u[2];
            npc_move_dir.u[0] = state->action_dir.u[0];
            npc_move_dir.u[1] = action_y;
            npc_move_dir.u[2] = action_z;
            npc_move_dir.u[3] = state->action_dir.u[3];
            state->flags &= ~0x800;
            if (state->awareness)
            {
                cur_node = state->node;
                graph = level_path_cursor.vertices;
                prev_node = state->prev_node;
                cur_kind = (npc_path_node(graph, cur_node)->flags & 0xF00u) >> 8;
                prev_kind = (npc_path_node(graph, prev_node)->flags & 0xF00u) >> 8;
                if (cur_kind == prev_kind)
                {
                    state->attack_hold = 0;
                    if (cur_kind == 4)
                        npcRequestKneel(actor);
                    else if (cur_kind == 5)
                    {
                        movement = actor->movement;
                        EGSGeometryFIX_VectorGetAngleFromXZPlane(&state->action_dir.xyz, &movement->rotation.next[0].u[0]);
                        move_mode = 7;
                        yaw = ratan2(((sint32)state->action_dir.u[0]), ((sint32)state->action_dir.u[2]));
                        movement = actor->movement;
                        movement->rotation.next[0].u[1] = yaw;
                        movement = actor->movement;
                        movement->rotation.next[0].u[2] = 0;
                        CASRequestAction(actor->identity, 46);
                    }
                }
            }
        }
        else
        {
            initPointAction(level_path_cursor.vertices, actor, 0);
            move_mode = 5;
            state->path_wait += 1u;
        }
    }
    flags = state->flags;
movement:
    if (flags & 0x1000)
    {
        NPCFaceDirection(actor, &state->action_dir);
        goto finish_update;
    }
    if (move_mode == 5)
    {
        dir = NULL;
        target = NULL;
        if (state->awareness == 2 && !(actor->character_animation->flags[0] & 0x20000000))
        {
            targeting = actor->target;
            target_flags = targeting->flags;
            remembered = 0;
            if (target_flags & 8)
            {
                link = targeting->target_identity;
                if (link >= 0)
                {
                    objects = level_object_table();
                    target = level_object_from(objects, link)->actor;
                }
                if (target && target_flags & 10)
                {
                    if ((uint32)link == player_actor_index)
                        remembered = 1;
                    else
                    {
                        VEC4 position = {0};
                        /* inactive targets retain their animation-frame position */
                        MovementGobjGetPosition(target, &position);
                        npc_move_dir.u[0] = position.u[0] - npc_position_cache.actor.u[0];
                        npc_move_dir.u[1] = position.u[1] - npc_position_cache.actor.u[1];
                        actor_z = npc_position_cache.actor.u[2];
                        target_z = position.u[2];
                        npc_move_dir.u[1] = 0;
                        npc_move_dir.u[2] = target_z - actor_z;
                        GTEMath_VectorNormal(&npc_move_dir.xyz, &npc_move_dir.xyz);
                    }
                }
                else
                {
                    id = actor->identity;
                    kind = 666;
                    if (id != 666)
                    {
                        objects = level_object_table();
                        type_idx = level_object_from(objects, id)->definition_index;
                        defs = level_definition_table();
                        kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
                    }
                    if (kind == 53)
                    {
                        if (target && (uint32)(target ? target->identity : -1) == player_actor_index)
                            remembered = 1;
                        else
                        {
                            level = ((sint16)level_metadata.selected_level);
                            if (level == 0 || level == 3)
                            {
                                actor_x = npc_position_cache.actor.u[0];
                                actor_z = npc_position_cache.actor.u[2];
                                if (level == 0)
                                {
                                    npc_move_dir.u[0] = 3559 - actor_x;
                                    npc_move_dir.u[2] = 7143 - actor_z;
                                }
                                else
                                {
                                    npc_move_dir.u[0] = 712 - actor_x;
                                    npc_move_dir.u[2] = 0 - 8796u - actor_z;
                                }
                            }
                            else
                            {
                                npc_move_dir.u[0] = 0;
                                npc_move_dir.u[2] = 0;
                            }
                        }
                    }
                    else
                    {
                        npc_move_dir.u[0] = 0;
                        npc_move_dir.u[2] = 0;
                    }
                }
                if (remembered)
                {
                    npc_move_dir.u[0] = state->sighting.u[0] - npc_position_cache.actor.u[0];
                    npc_move_dir.u[1] = state->sighting.u[1] - npc_position_cache.actor.u[1];
                    target_z = state->sighting.u[2];
                    actor_z = npc_position_cache.actor.u[2];
                    npc_move_dir.u[1] = 0;
                    npc_move_dir.u[2] = target_z - actor_z;
                    GTEMath_VectorNormal(&npc_move_dir.xyz, &npc_move_dir.xyz);
                }
                npc_move_dir.u[1] = 0;
                dir = &npc_move_dir;
            }
        }
        MovementGobjRegisterCharacterMovement(actor, dir, 5);
        if (state->awareness == 2 && !(flags & 0x400) && !state->queued_action)
            NPCRandomActions(actor);
        goto finish_update;
    }
    state->idle_ticks = 0;
    forward_x = (sint16)actor->animation->frame->world.m[0][2];
    forward_y = (sint16)actor->animation->frame->world.m[1][2];
    forward_z = (sint16)actor->animation->frame->world.m[2][2];
    if (move_mode == 7 && actor->character_animation->flags[0] & 2 && !(flags & 0x400) && !actor->state->queued_action)
    {
        CASRequestAction(actor->identity, 72);
        state->queued_action = 72;
    }
    npc_move_dir.u[1] = 0;
    GTEMath_VectorNormal(&npc_move_dir.xyz, &npc_move_dir.xyz);
    if (state->role == 9)
        move_mode = 7;
    MovementGobjRegisterCharacterMovement(actor, &npc_move_dir, move_mode);
    if ((state->voice_ticks | (uint32)state->role << 16) == 0x20000)
    {
        if ((uint32)actor->target->target_identity != player_actor_index)
        {
            NPCPlayRandXA(actor, 3);
            state->voice_ticks = 255;
        }
    }
finish_update:
    CASRequestAction(actor->identity, 4);
    if (!particle_system.breath_enabled)
        return 0;
    id = actor->identity;
    if (scene_update_clock + 4u * id & 31)
        return 9;
    return (sint32)ParticleBreath(id);
}

static void npc_target_request(GAME_OBJECT *actor, sint16 target)
{
    if (actor->target)
    {
        actor->target->target_identity = target;
        actor->state->target_pending = 0;
    }
    else
    {
        actor->state->target_request = target;
        actor->state->target_pending = 1;
    }
}

static void npc_target_restore(GAME_OBJECT *actor)
{
    if (actor->state->target_pending)
    {
        XASSERT(actor->target);
        if (!actor->target)
            abort();
        npc_target_request(actor, actor->state->target_request);
    }
}

static NPC_STATE *NPCInitSlot(GAME_OBJECT *actor, uint32 slot)
{
    uint32 node_idx;
    NPC_STATE *state, *fresh;
    CHARACTER_MOVEMENT *character;
    uint8 *graph;
    NPC_PATH_POINT *node;
    VEC3 start, finish, origin;
    uint32 i;
    VEC3 dir;
    sint32 neighbor;
    volatile sint16 origin_y, neighbor_y;
    uint32 behavior;
    FUNCTION_MARKER(0x800654F4, "SCUS_942.40");
    /* sf-npc-slot-exhaustion-before-pool-write repair */
    XASSERT(slot < NPC_MOVEMENT_SLOT_COUNT);
    if (slot >= NPC_MOVEMENT_SLOT_COUNT)
    {
        DEBUG_OUTPUT(fputs("NPCInitSlot: slot outside movement pool\n", stderr));
        abort();
    }
    actor->state->movement_slot = slot;
    TargetInitGobj(actor, npc_target_controls + slot, 2);
    npc_target_restore(actor);
    actor->target->enabled = 1;
    actor->movement = &npc_movement_slots[slot].movement;
    MovementGobjInit(actor, 0, NULL, NULL, 0);
    actor->movement->character = &npc_movement_slots[slot].character;
    MovementGobjInitCAS(actor, 819, 819);
    PhysicsGobjBasicInit(actor, -1, 1);
    CollisionGobjBasicInit(actor, -2147483647, 0, 0, -1, -1);
    LevelGetPathInfo(actor->identity, &behavior, &level_path_cursor.vertices);
    node_idx = actor->state->prev_node;
    graph = level_path_cursor.vertices;
    start.u[0] = npc_path_node(graph, node_idx)->position[0];
    node_idx = actor->state->prev_node;
    start.u[1] = npc_path_node(graph, node_idx)->position[1];
    node_idx = actor->state->prev_node;
    start.u[2] = npc_path_node(graph, node_idx)->position[2];
    node_idx = actor->state->node;
    finish.u[0] = npc_path_node(graph, node_idx)->position[0];
    node_idx = actor->state->node;
    finish.u[1] = npc_path_node(graph, node_idx)->position[1];
    node_idx = actor->state->node;
    finish.u[2] = npc_path_node(graph, node_idx)->position[2];
    character = actor->movement->character;
    character->route_dirty = 1;
    character = actor->movement->character;
    character->route_start.u[0] = start.u[0];
    character->route_start.u[1] = start.u[1];
    character->route_start.u[2] = start.u[2];
    character->route_start.u[3] = 0;
    character = actor->movement->character;
    character->route_end.u[0] = finish.u[0];
    character->route_end.u[1] = finish.u[1];
    character->route_end.u[2] = finish.u[2];
    character->route_end.u[3] = 0;
    if (actor->state->flags & 0x20 && !actor->state->node)
    {
        graph = level_path_cursor.vertices;
        origin.u[0] = npc_path_node(graph, 0)->position[0];
        origin_y = npc_path_node(graph, 0)->position[1];
        origin.u[2] = npc_path_node(graph, 0)->position[2];
        neighbor = 0;
        for (i = 0; i < 3; ++i)
        {
            neighbor = npc_path_node(graph, 0)->selector[i];
            if (neighbor > 0)
                break;
        }
        if (neighbor <= 0)
        {
            DEBUG_OUTPUT(fputs("800654F4: required positive route neighbor unavailable\n", stderr));
            abort();
        }
        else
        {
            node = npc_path_node(graph, neighbor);
            dir.u[0] = node->position[0];
            neighbor_y = node->position[1];
            dir.u[2] = node->position[2];
        }
        dir.u[1] = 0;
        dir.u[0] = origin.u[0] - dir.u[0];
        dir.u[2] = origin.u[2] - dir.u[2];
        frame_set_orientation(actor->animation->frame, NULL, &dir, 0);
    }
    state = actor->state;
    state->flags &= ~0x400;
    fresh = actor->state;
    fresh->path_wait = 0;
    npc_movement_slots[slot].in_interaction_range = 0;
    return fresh;
}

static sint32 NPCUninitSlot(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    FUNCTION_MARKER(0x800658F4, "SCUS_942.40");
    state = actor->state;
    state->movement_slot = 255;
    actor->target = NULL;
    actor->movement = NULL;
    return -1;
}

static NPC_STATE *NPCListAdd(GAME_OBJECT *actor)
{
    uint32 idx = 0;
    NPC_MOVEMENT_SLOT *candidate = npc_movement_slots;
    sint32 slot = -1, actor_id;
    FUNCTION_MARKER(0x8006590C, "SCUS_942.40");
    for (;;)
    {
        if (candidate->identity < 0)
        {
            slot = idx;
            break;
        }
        ++idx;
        ++candidate;
        if (idx >= NPC_MOVEMENT_SLOT_COUNT)
            break;
    }
    /* sf-npc-slot-exhaustion-before-pool-write repair */
    XASSERT(slot >= 0);
    if (slot < 0)
    {
        DEBUG_OUTPUT(fputs("NPCListAdd: all movement slots occupied\n", stderr));
        abort();
    }
    actor_id = actor->identity;
    npc_movement_slots[(uint32)slot].identity = ((uint32)actor_id);
    return NPCInitSlot(actor, slot);
}

static sint32 NPCListDelete(GAME_OBJECT *actor)
{
    sint32 slot;
    FUNCTION_MARKER(0x80065978, "SCUS_942.40");
    slot = (sint8)actor->state->movement_slot;
    /* sf-npc-delete-invalid-slot repair */
    XASSERT(slot >= 0 && slot < NPC_MOVEMENT_SLOT_COUNT);
    if (slot < 0 || slot >= NPC_MOVEMENT_SLOT_COUNT)
    {
        DEBUG_OUTPUT(fputs("NPCListDelete: invalid or detached slot\n", stderr));
        abort();
    }
    npc_movement_slots[(uint32)slot].identity = -1;
    return NPCUninitSlot(actor);
}

static void npc_target_position(GAME_OBJECT *target, sint32 id, VEC4 *pos)
{
    uint32 x, y, z;
    if ((uint32)id == player_actor_index && player_pos_override.enabled)
    {
        pos->u[0] = player_pos_override.pos.u[0];
        pos->u[1] = player_pos_override.pos.u[1];
        pos->u[2] = player_pos_override.pos.u[2];
        return;
    }
    if (target->runtime_flags[2] - 1u < 2)
    {
        x = target->animation->parts[0]->world.t[0];
        y = target->animation->parts[0]->world.t[1];
        z = target->animation->parts[0]->world.t[2];
        y = 0 - y - 8;
    }
    else
    {
        x = target->animation->frame->world.t[0];
        y = target->animation->frame->world.t[1];
        z = target->animation->frame->world.t[2];
        y = 0 - y;
    }
    pos->u[0] = x;
    pos->u[1] = y;
    pos->u[2] = z;
}

static intptr NPCAimAll(GAME_OBJECT *actor)
{
    CHARACTER_ANIMATION *cas;
    TARGET_CONTROL *targeting;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 offset;
    GAME_OBJECT *target;
    NPC_STATE *target_state;
    VEC4 pos;
    uint32 cas_mask, reply, retain, weapon_flags;
    sint32 target_id, id, hostage;
    FUNCTION_MARKER(0x80062220, "SCUS_942.40");
    cas = actor->character_animation;
    targeting = actor->target;
    XASSERT(cas != NULL);
    XASSERT(targeting != NULL);
    cas_mask = cas->flags[0] & 0x100;
    target_id = targeting->target_identity;
    if (!cas_mask || !cas)
        return (sint32)cas_mask;
    if (!(actor->state->flags & 0x10))
    {
        if ((sint16)targeting->probability <= 0 && !(actor->state->flags & 0x10000000))
        {
            if (scene_update_clock - targeting->tracking_stamp >= 40)
                goto stop_tracking;
        }
        object = level_object_at(actor->identity);
        offset = 32 * (uint8)object->flags;
        if (!offset)
        {
            weapon_flags = object->flags & 0x3000;
            offset = weapon_flags == 0x1000 ? 608 : weapon_flags == 0x2000 ? 640 : 0;
        }
        if ((weapon_profile(offset >> 5)->flags >> 3 & 7) == 2 && !(actor->state->flags & 0x2000))
            goto stop_tracking;
    }
    id = actor->identity;
    if (((sint16)npc_selection.aimer) == id)
    {
        cas_mask = actor->character_animation->flags[0] & 0x400;
        if (cas_mask)
            return (sint32)cas_mask;
        if ((uint32)id == player_actor_index)
        {
            if (!player_weapon_kind)
                return 0;
        }
        else
        {
            object = level_object_at(id);
            if (!(uint8)object->flags)
            {
                weapon_flags = object->flags & 0x3000;
                if (weapon_flags != 0x1000 && weapon_flags != 0x2000)
                    return 0x2000;
            }
        }
        if (actor->state->flags & 0x10)
        {
            hostage = NPCPickHostageTarget((sint16)npc_selection.aimer, 0);
            if (hostage >= 0)
            {
                target_id = hostage;
                actor->target->target_identity = (sint16)(uint16)hostage;
            }
        }
        reply = 4u * target_id;
        if (target_id < 0)
            return (sint32)reply;
        target = level_object_at(target_id)->actor;
        if (!target->animation)
            return 0;
        target_state = target->state;
        if (target_state)
        {
            if (!(target_state->flags & 0x200))
                return 0;
        }
        npc_target_position(target, target_id, &pos);
        /* sf-tracking-target-private-fourth-word repair */
        pos.u[3] = 0;
        return AnimateGobjRequestAim(actor, &pos, 1, 0);
    }
    if (actor->state->awareness != 2 || target_id < 0)
        return 2;
    if ((uint32)id == player_actor_index)
    {
        if (!player_weapon_kind)
            return 0;
    }
    else
    {
        object = level_object_at(id);
        if (!(uint8)object->flags)
        {
            weapon_flags = object->flags & 0x3000;
            if (weapon_flags != 0x1000 && weapon_flags != 0x2000)
                return (sint32)(4u * target_id);
        }
    }
    target = level_object_at(target_id)->actor;
    if (!target->animation)
        return 0;
    target_state = target->state;
    if (target_state)
    {
        if (!(target_state->flags & 0x200))
            return 0;
    }
    npc_target_position(target, target_id, &pos);
    if (!(actor->target->flags & 2) && (uint32)target_id == player_actor_index)
        return AnimateGobjRequestAim(actor, &actor->state->sighting, 1, 1);
    /* sf-tracking-target-private-fourth-word repair */
    pos.u[3] = 0;
    return AnimateGobjRequestAim(actor, &pos, 1, 1);
stop_tracking:;
    retain = actor->state->flags & 1;
    if (actor->state->flags & 0x20000000)
        return (sint32)retain;
    if (retain)
    {
        target_id = actor->target->target_identity;
        if (target_id >= 0)
            return target_id;
    }
    return CASRequestAction(actor->identity, 45);
}

static void npc_update_interaction_range(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    NPC_STATE *state;
    VEC3 pos, player_pos;
    uint32 distance, prev_inside;
    const NPC_IDENTITY_CALLBACK *callback;
    sint32 slot;
    volatile uint32 player_w;
    FUNCTION_MARKER(0x80066F90, "SCUS_942.40");
    if (actor->flags[0] & 0x20)
        return;
    movement = player_actor->movement;
    player_pos.u[0] = movement->bounds[0].u[0];
    player_pos.u[1] = movement->bounds[0].u[1];
    player_pos.u[2] = movement->bounds[0].u[2];
    player_w = movement->bounds[0].u[3];
    pos.u[0] = actor->animation->frame->world.t[0];
    pos.u[1] = actor->animation->frame->world.t[1];
    pos.u[2] = actor->animation->frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &player_pos, &distance);
    slot = (sint8)actor->state->movement_slot;
    /* sf-npc-interaction-slot-range repair */
    XASSERT(slot >= 0 && slot < NPC_MOVEMENT_SLOT_COUNT);
    if (slot < 0 || slot >= NPC_MOVEMENT_SLOT_COUNT)
    {
        DEBUG_OUTPUT(fputs("NPC interaction: invalid or detached movement slot\n", stderr));
        abort();
    }
    prev_inside = npc_movement_slots[(uint32)slot].in_interaction_range;
    npc_movement_slots[(uint32)slot].in_interaction_range = (uint8)((sint32)distance < 160);
    state = actor->state;
    if ((sint32)distance < 320)
        state->flags |= 0x80000;
    else
        state->flags &= ~0x80000;
    slot = (sint8)actor->state->movement_slot;
    /* sf-npc-interaction-slot-range repair */
    XASSERT(slot >= 0 && slot < NPC_MOVEMENT_SLOT_COUNT);
    if (slot < 0 || slot >= NPC_MOVEMENT_SLOT_COUNT)
    {
        DEBUG_OUTPUT(fputs("NPC interaction: invalid or detached movement slot\n", stderr));
        abort();
    }
    if (prev_inside == (uint32)npc_movement_slots[(uint32)slot].in_interaction_range)
    {
        callback = npc_callbacks.range_steady;
        if (callback)
            npc_call_identity(callback, actor->identity);
        return;
    }
    if (prev_inside)
    {
        callback = npc_callbacks.range_exited;
        if (callback)
            npc_call_identity(callback, actor->identity);
        PickupRemoveUseMsg(actor->identity);
        SysPostMessage(25, 3, actor->identity, ((sint32)player_actor_index), 0, 0, 0, 0);
    }
    else
    {
        callback = npc_callbacks.range_entered;
        if (callback)
            npc_call_identity(callback, actor->identity);
        use_message_add(actor->identity, 3);
        SysPostMessage(20, 4, actor->identity, ((sint32)player_actor_index), 0, 0, 0, 0);
    }
}

sint32 NPCDoAction(GAME_OBJECT *actor)
{
    LEVEL_DEFINITION_REF definition;
    NPC_STATE *state;
    uint32 behavior, z;
    uint32 reply;
    LEVEL_OBJECT_DESCRIPTOR *object;
    sint32 id;
    FUNCTION_MARKER(0x8006075C, "SCUS_942.40");
    state = actor->state;
    LevelGetPathInfo(actor->identity, &behavior, &level_path_cursor.vertices);
    npc_position_cache.actor.u[0] = actor->animation->frame->world.t[0];
    npc_position_cache.actor.u[1] = actor->animation->frame->world.t[1];
    z = actor->animation->frame->world.t[2];
    npc_position_cache.actor.u[1] = 0 - npc_position_cache.actor.u[1];
    npc_position_cache.actor.u[2] = z;
    reply = z;
    if (state != 0)
    {
        reply = state->flags & 0x200;
        if (reply != 0)
        {
            if ((sint16)actor->parameters->health > 0)
            {
                id = actor->identity;
                if (id != ((sint16)weapon_taser.target_identity))
                {
                    NPCIQEveryFrame(actor);
                    NPCAimAll(actor);
                    id = actor->identity;
                    if (id != 666)
                    {
                        object = level_object_at(id);
                        definition = level_definition_ref(object->definition_index);
                        if (((sint16)(uint16)level_definition_read_ref(definition).classification) == 92)
                            npc_update_interaction_range(actor);
                    }
                }
            }
            if (state->flags & 4)
                NPCPutFireOnNPCMove(actor->identity);
            if ((uint32)state->sighting_age < 255)
                state->sighting_age += 1;
            reply = state->hit_ticks - 1;
            if ((uint32)state->hit_ticks != 0)
                state->hit_ticks = reply;
        }
    }
    return (sint32)reply;
}

uint32 NPCRestore(sint32 id, uint8 awareness, uint32 saved, uint8 node)
{
    LEVEL_DEFINITION_REF definition;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor, *parent_actor, *player;
    NPC_STATE *state;
    ANIMATION *anim;
    uint32 type_idx, reply, runtime_flags, object_flags, tick;
    sint32 actor_id, parent_id;
    VEC3 pos;
    uint32 behavior;
    FUNCTION_MARKER(0x800663A8, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    state = actor->state;
    if (!(saved & 0x40))
    {
        actor_id = actor->identity;
        actor->runtime_flags[3] |= 2;
        reply = (uint32)actor_id << 2;
        if (actor_id == 666)
            return reply;
        objects = level_object_table();
        type_idx = level_object_from(objects, actor_id)->definition_index;
        definition = level_definition_ref(type_idx);
        if (((sint16)(uint16)level_definition_read_ref(definition).classification) != 92)
            return 92;
        if ((uint32)level_metadata.selected_level - 11 >= 2)
            return 0;
        reply = saved & 0x80;
        if (reply)
        {
            reply = actor->flags[0] | 0x20;
            actor->flags[0] = reply;
        }
        return reply;
    }
    actor_id = actor->identity;
    parent_id = level_object_from(objects, actor_id)->reference_id;
    if (parent_id >= 0)
    {
        object = level_object_from(objects, parent_id);
        parent_actor = object->actor;
        if (parent_actor)
        {
            sint32 parent_kind = 666;
            if (parent_id != 666)
            {
                type_idx = object->definition_index;
                parent_kind = ((sint16)(uint16)level_definition_read(type_idx).classification);
            }
            if (parent_kind == 46 && parent_actor->flags[1] & 0x80)
            {
                runtime_flags = actor->runtime_flags[3] | 2;
                actor->runtime_flags[3] = runtime_flags;
                return runtime_flags;
            }
        }
    }
    actor->runtime_flags[3] &= 0xFD;
    object_flags = actor->flags[0];
    if (saved & 0x80)
        object_flags |= 0x20;
    else
        object_flags &= 0xDF;
    actor->flags[0] = object_flags;
    if (saved & 0x20 && id >= 0)
    {
        uint32 generator_idx = saved >> 8 & 0xFF;
        if (generator_idx != 255)
            NPCCreateGenerator(level_terrain_generator(generator_idx), id, saved >> 16 & 0xFF, saved >> 24);
    }
    LevelGetPathInfo(id, &behavior, &level_path_cursor.vertices);
    if (node)
    {
        const NPC_PATH_POINT *point = npc_path_node(level_path_cursor.vertices, node);
        pos.v[0] = point->position[0];
        pos.v[1] = point->position[1];
        pos.v[2] = point->position[2];
        objects = level_object_table();
        object = level_object_from(objects, id);
        object->frame.world.t[0] = pos.v[0];
        object->frame.world.t[1] = pos.v[1];
        object->frame.world.t[2] = pos.v[2];
        anim = actor->animation;
        frame_set_position(anim->frame, NULL, &pos);
        frame_update_hierarchy(actor->animation->frame);
    }
    state->awareness = awareness;
    state->node = node;
    state->prev_node = node;
    state->flags = state->flags & 0xFFFFFFC0 | saved & 0x3F;
    if (awareness)
    {
        player = player_actor;
        state->sighting.u[0] = player->animation->frame->world.t[0];
        state->sighting.u[1] = player->animation->frame->world.t[1];
        state->sighting.u[2] = player->animation->frame->world.t[2];
        state->sighting.u[1] = 0 - state->sighting.u[1];
        state->awareness = 2;
    }
    tick = scene_update_clock;
    state->shot_tick = tick;
    return tick;
}

static sint32 NPCRecordPlayerSighting(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    uint32 y;
    sint32 health, reply = 1;
    FUNCTION_MARKER(0x80059F4C, "SCUS_942.40");
    health = (sint16)actor->parameters->health;
    state = actor->state;
    if (health > 0 && (state->awareness != 1 || (reply = actor->target->flags & 2) != 0))
    {
        y = npc_position_cache.player.u[1];
        state->sighting.u[2] = npc_position_cache.player.u[2];
        state->sighting.u[0] = npc_position_cache.player.u[0];
        state->sighting.u[1] = y;
        state->sighting.u[3] = npc_position_cache.player.u[3];
        reply = 100;
        state->memory_ticks = 100;
    }
    return reply;
}

sint32 NPCSetLOSFirstSeen(GAME_OBJECT *actor, sint32 seen)
{
    TARGET_CONTROL *targeting;
    sint32 id;
    FUNCTION_MARKER(0x8005AD04, "SCUS_942.40");
    if ((sint32)(actor->target->flags >> 3 & 1) == seen)
        return 666;
    id = actor->identity;
    if (id != 666)
    {
        uint32 type_idx = level_object_at(id)->definition_index;
        LEVEL_DEFINITION_TABLE defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 3)
            return 3;
    }
    if (!npc_debug_options.all_on_radar)
    {
        if (seen)
        {
            if ((sint16)actor->parameters->health > 0)
            {
                InterfaceAddNPC(id);
                NPCRecordPlayerSighting(actor);
            }
        }
        else
            InterfaceRemoveNPC(id);
    }
    targeting = actor->target;
    targeting->flags = targeting->flags & 0xFFFFFFF7 | (seen & 1u) << 3;
    return (seen & 1u) << 3;
}

static sint32 npcRequestKneel(GAME_OBJECT *actor)
{
    LEVEL_DEFINITION_TABLE defs;
    NPC_STATE *state;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 type_idx;
    sint32 id;
    FUNCTION_MARKER(0x80058FC0, "SCUS_942.40");
    state = actor->state;
    if (actor->character_animation->flags[0] & 0x80 || state->kneel_ticks || state->attack_hold || actor->character_animation->mode.kind == 2 || state->policy < 11)
        return 0;
    id = actor->identity;
    if (id != 666)
    {
        object = level_object_at(id);
        type_idx = object->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 92)
            return 0;
    }
    if (grenade_effect_flags || state->flags & 0x10000 || !actor->target || actor->target->target_identity < 0)
        return 0;
    CASRequestAction(id, 10);
    state->kneel_ticks = 100;
    state->flags |= 0x10000;
    return 1;
}

sint32 npcRequestKneelRelease(GAME_OBJECT *actor)
{
    LEVEL_DEFINITION_TABLE defs;
    NPC_STATE *state;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 type_idx;
    sint32 id;
    FUNCTION_MARKER(0x80059108, "SCUS_942.40");
    state = actor->state;
    if ((uint32)actor->character_animation->mode.kind != 2 || state->kneel_ticks || state->attack_hold)
        return 0;
    id = actor->identity;
    if (id != 666)
    {
        object = level_object_at(id);
        type_idx = object->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 92)
            return 0;
    }
    if (state->flags & 0x10000)
        return 0;
    CASRequestAction(id, 11);
    state->kneel_ticks = 100;
    state->flags |= 0x10000;
    return 1;
}

sint32 NPCSetAwarenessLevel(GAME_OBJECT *actor, sint32 awareness, sint32 ignored, sint32 notify)
{
    NPC_STATE *state;
    uint32 flags, cur;
    const NPC_IDENTITY_CALLBACK *callback;
    FUNCTION_MARKER(0x80059FCC, "SCUS_942.40");
    state = actor->state;
    flags = state->flags;
    if (((sint16)actor->parameters->health) > 0 && flags & 8)
        return 8;
    if ((uint8)npc_debug_options.invisible)
        return 5;
    if (((sint16)level_metadata.selected_level) == 5 && state->role == 4)
        awareness = 2;
    NPCRecordPlayerSighting(actor);
    cur = state->awareness;
    if ((uint32)awareness == cur)
        return (sint32)cur;
    if (notify && awareness == 2)
    {
        callback = npc_callbacks.combat;
        if (callback)
            npc_call_identity(callback, actor->identity);
    }
    if ((uint32)awareness == state->awareness)
        return 2;
    if (awareness != 2 && !(flags & 1))
    {
        state->awareness = 1;
        return npcRequestKneel(actor);
    }
    state->awareness = 2;
    npcRequestKneelRelease(actor);
    if (npc_population.active_count < 2 || (randPSX() & 3) != 0)
    {
        if (actor->state->role < 3)
            return 1;
    }
    if (state->flags & 0x100)
    {
        if (state->role == 9)
            return 9;
        return NPCPlayRandXA(actor, 4);
    }
    return NPCPlayRandXA(actor, 3);
}

sint32 npcSetLevelAlert(void)
{
    FUNCTION_MARKER(0x8005A17C, "SCUS_942.40");
    sint32 slot = 0, id;
    GAME_OBJECT *actor;
    npc_slot_cursor.next = (uint16)0;
    do
    {
        id = npc_movement_slots[(uint32)slot].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
            break;
        }
        ++slot;
    } while (slot < 6);
    while (id >= 0)
    {
        actor = level_object_at(id)->actor;
        if (actor->state && actor->state->awareness == 0)
        {
            NPCRecordPlayerSighting(actor);
            NPCSetAwarenessLevel(actor, 1, 0, 1);
        }
        slot = (sint16)npc_slot_cursor.next;
        id = -1;
        if (slot < 6)
        {
            do
            {
                id = npc_movement_slots[(uint32)slot].identity;
                if (id >= 0)
                {
                    npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
                    break;
                }
                ++slot;
            } while (slot < 6);
        }
    }
    npc_population.level_alert = 1;
    return 1;
}

sint32 npcHostageSetActivation(GAME_OBJECT *actor, sint32 active)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 id;
    uint32 parent_id;
    FUNCTION_MARKER(0x80056C3C, "SCUS_942.40");
    if (!(actor->state->flags & 16))
        return 0;
    for (;;)
    {
        id = actor->identity;
        objects = level_object_table();
        parent_id = level_object_from(objects, id)->reference_id;
        if ((sint32)parent_id < 0)
            return (sint32)(parent_id << 2);
        actor = level_object_from(objects, parent_id)->actor;
        if (!actor->state)
            return 0;
        if ((sint16)actor->parameters->health <= 0)
            continue;
        if (active)
        {
            actor->runtime_flags[1] = 255;
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFD);
            GSActivateGameObject(actor);
        }
        else
            actor->runtime_flags[1] = 1;
    }
}

static sint32 NPCGetNumActive(void)
{
    uint32 tick, player_id = 0;
    GAME_OBJECT *actor;
    const OBJECT_PARAMETERS *params;
    LEVEL_OBJECT_TABLE objects = {0};
    sint32 recent_id, slot, id, health;
    FUNCTION_MARKER(0x8005F090, "SCUS_942.40");
    tick = scene_update_clock;
    if (tick - npc_population.count_clock < 2)
        return 1;
    recent_id = (sint16)npc_population.recent_id;
    npc_population.active_count = 0;
    if (recent_id >= 0 && tick - npc_population.recent_clock < 20)
        npc_population.active_count = 1;
    npc_population.player_target_count = 0;
    npc_slot_cursor.next = (uint16)0;
    for (slot = 0; slot < 6; ++slot)
    {
        id = npc_movement_slots[(uint32)slot].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
            break;
        }
    }
    if (id >= 0)
    {
        objects = level_object_table();
        player_id = player_actor_index;
    }
    while (id >= 0)
    {
        actor = level_object_from(objects, id)->actor;
        params = actor->parameters;
        health = (sint16)params->health;
        npc_population.active_count = (uint8)(npc_population.active_count + 1);
        if (health > 0 && (uint32)actor->target->target_identity == player_id)
            npc_population.player_target_count = (uint8)(npc_population.player_target_count + 1);
        slot = (sint16)npc_slot_cursor.next;
        id = -1;
        for (; slot < 6; ++slot)
        {
            id = npc_movement_slots[(uint32)slot].identity;
            if (id >= 0)
            {
                npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
                break;
            }
        }
    }
    tick = scene_update_clock;
    npc_population.count_clock = tick;
    return (sint32)tick;
}

sint32 NPCActivate(sint32 id)
{
    LEVEL_DEFINITION_REF definition;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    ANIMATION *anim;
    GAME_OBJECT *parent_actor;
    uint32 y, z, fog_distance, radar;
    OBJECT_PARAMETERS *params;
    sint32 actor_id, kind, parent_id, level;
    FUNCTION_MARKER(0x800659B8, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    state = actor->state;
    /* sf-npc-activate-null-state-precheck repair */
    if (!state)
        return NPCGetNumActive();
    if (state->flags & 0x200)
        return NPCGetNumActive();
    if (state->node == 255)
        state->node = 0;
    EGSDisplayHMDCache(actor->animation, 1);
    NPCListAdd(actor);
    state->flags |= 0x200;
    MovementAddGobj(actor);
    CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
    WeaponReplace(actor);
    if (state->flags & 2)
    {
        state->awareness = 2;
        NPCPutFireOnNPCShow(id);
        SysPlayXA(469, actor, 0);
        state->role = 12;
    }
    if (!(state->flags & 0x20008))
    {
        CobjAddCollisionBoxGobj(actor, 1, 0, 1, 1);
        state->flags |= 0x20000;
    }
    if (npc_population.level_alert)
    {
        object = level_object_at(actor->identity);
        if (!(object->flags & 0x300))
            NPCSetAwarenessLevel(actor, 1, 0, 0);
    }
    anim = actor->animation;
    anim->flags[3] &= 0xBF;
    NPCSetLOSFirstSeen(actor, 0);
    y = npc_position_cache.player.u[1];
    z = npc_position_cache.player.u[2];
    state->sighting.u[0] = npc_position_cache.player.u[0];
    state->sighting.u[1] = y;
    state->sighting.u[2] = z;
    state->sighting.u[3] = npc_position_cache.player.u[3];
    state->sighting_age = 0;
    state->hit_ticks = 0;
    state->sound_radius = 0;
    if (state->flags & 0x400000)
    {
        actor_id = actor->identity;
        kind = 666;
        if (actor_id != 666)
        {
            object = level_object_at(actor_id);
            definition = level_definition_ref(object->definition_index);
            kind = ((sint16)(uint16)level_definition_read_ref(definition).classification);
        }
        if (kind == 101)
        {
            CASRequestAction(id, 87);
            state->flags &= 0xFFBFFFFF;
        }
        else
            CASRequestAction(id, 86);
    }
    else
    {
        actor_id = actor->identity;
        kind = 666;
        if (actor_id != 666)
        {
            object = level_object_at(actor_id);
            definition = level_definition_ref(object->definition_index);
            kind = ((sint16)(uint16)level_definition_read_ref(definition).classification);
        }
        if (kind == 92 && level_metadata.selected_level - 11u < 2 && actor->flags[0] & 0x20)
            CASRequestAction(actor_id, 10);
        else
        {
            actor_id = actor->identity;
            objects = level_object_table();
            parent_id = level_object_from(objects, actor_id)->reference_id;
            /* sf-npc-activate-negative-link-read repair */
            parent_actor = NULL;
            if (parent_id >= 0)
                parent_actor = level_object_from(objects, parent_id)->actor;
            if (parent_actor != NULL && parent_actor->state != 0)
            {
                npcHostageSetActivation(actor, 1);
                if (!(actor->character_animation->flags[0] & 0x100))
                    CASRequestAction(actor->identity, 43);
            }
            else
            {
                if (actor->character_animation->flags[0] & 0x100)
                    CASRequestAction(id, 45);
            }
        }
    }
    if (id == npc_population.scripted[0])
    {
        state->voice_ticks = 0;
        level = ((sint16)level_metadata.selected_level);
        if (level == 0)
        {
            state->role = 3;
            npc_population.path_threat_threshold = 1228;
            state->flags |= 0x28000000;
        }
        else if (level == 3)
        {
            state->role = 7;
            state->flags |= 0x28000000;
        }
        else if (level == 2)
        {
            state->role = 8;
            state->flags |= 0x08000000;
        }
        else
        {
            state->role = 4;
            if (((sint16)level_metadata.selected_level) != 13)
                goto finish;
            fog_distance = EGSDisplayGetFuzzyFoggedOutDistance();
            actor->runtime_flags[1] = fog_distance << 1;
        }
    }
    else if (id == npc_population.scripted[1])
    {
        state->voice_ticks = 0;
        level = ((sint16)level_metadata.selected_level);
        if (level == 5)
        {
            state->role = 6;
            params = actor->parameters;
            params->capacity = 2400;
            state->flags |= 0x28000000;
        }
        else if (level == 6)
            state->role = 8;
        else if (level == 19)
        {
            state->role = 9;
            state->policy = 99;
        }
        else
            state->role = 5;
    }
    else
    {
        actor_id = actor->identity;
        if ((uint32)actor_id == player_actor_index)
        {
            state->flags |= 0x02000000;
        }
        else
        {
            object = level_object_at(actor_id);
            if (object->flags & 0x4000)
            {
                state->flags |= 0x02000000;
            }
        }
    }
    if (((sint16)level_metadata.selected_level) == 13 && actor->state->role >= 3)
        NPCSetLOSFirstSeen(actor, 1);
finish:
    anim = actor->animation;
    radar = npc_debug_options.all_on_radar;
    anim->depth_bias = 0;
    if (radar != 0)
        InterfaceAddNPC(id);
    return NPCGetNumActive();
}

uint32 NPCDeactivate(sint32 id)
{
    LEVEL_DEFINITION_TABLE defs;
    LEVEL_TERRAIN_GENERATOR *generator;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 fallback_id, state_flags, tick, generator_idx;
    const NPC_IDENTITY_CALLBACK *callback;
    TARGET_CONTROL *targeting;
    GAME_OBJECT *player, *other;
    uint32 type_idx;
    sint32 first_generated, linked_id, actor_id;
    FUNCTION_MARKER(0x80065FA0, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    state = actor->state;
    /* sf-npc-deactivate-required-state repair */
    XASSERT(state != NULL);
    if (!state)
    {
        DEBUG_OUTPUT(fputs("NPCDeactivate: required NPC state unavailable\n", stderr));
        abort();
    }
    if (state->flags & 0x200)
    {
        if (state)
        {
            if ((sint16)npc_population.deferred_id == id)
            {
                fallback_id = npc_population.fallback_id;
                tick = scene_update_clock;
                npc_population.deferred_id = 0xFFFF;
                npc_population.recent_id = fallback_id;
                npc_population.recent_clock = tick;
            }
            if (npc_debug_options.all_on_radar)
                InterfaceRemoveNPC(actor->identity);
            first_generated = (sint16)npc_population.spawn_base;
            if (id >= first_generated)
            {
                objects = level_object_table();
                level_object_from(objects, id)->path = 0;
                if ((sint16)actor->parameters->health > 0)
                {
                    generator_idx = npc_spawns[(uint32)id - (uint32)first_generated].generator_idx;
                    generator = level_terrain_generator(generator_idx);
                    if (!(generator->flags & 0x7FF))
                    {
                        if (generator->flags & 0x8000)
                            NPCEnableGenerator(generator_idx);
                        else
                            generator->flags = (uint16)(generator->flags | 0x4000);
                    }
                    generator->flags = (uint16)(generator->flags & 0xF800 | (generator->flags & 0x7FF) + 1 & 0x7FF);
                }
            }
            actor_id = actor->identity;
            objects = level_object_table();
            linked_id = level_object_from(objects, actor_id)->reference_id;
            if (linked_id != -1 && linked_id != 666)
            {
                type_idx = level_object_from(objects, linked_id)->definition_index;
                defs = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 28 && (sint16)actor->parameters->health <= 0)
                    KeyDroppedByNPC(actor);
            }
            EGSDisplayHMDCache(actor->animation, 0);
            MovementRemoveGobj(actor);
            WeaponDrop(actor, 0);
            CobjRemoveBulletCollisionBoxGobj(actor);
            if (state->flags & 0x20000)
            {
                CobjRemoveCollisionBoxGobj(actor);
                state->flags &= 0xFFFDFFFF;
            }
            NPCSetLOSFirstSeen(actor, 0);
            NPCListDelete(actor);
            state_flags = state->flags;
            state->flags = state_flags & 0xFFFFFDFF;
            if (state_flags & 4)
                NPCPutFireOnNPCHide(id);
            if (!(state->flags & 0x20) && (sint16)actor->parameters->health == -1)
                actor->runtime_flags[3] |= 2;
            actor_id = actor->identity;
            objects = level_object_table();
            linked_id = level_object_from(objects, actor_id)->reference_id;
            /* sf-npc-deactivate-negative-link-read repair */
            if (linked_id >= 0)
            {
                other = level_object_from(objects, linked_id)->actor;
                if (other && other->state)
                    npcHostageSetActivation(actor, 0);
            }
            if ((sint16)npc_selection.proximity_voice_actor == id)
                npc_selection.proximity_voice_actor = 0xFFFF;
        }
        callback = npc_callbacks.deactivated;
        if (callback)
            npc_call_identity(callback, (sint16)id);
    }
    targeting = actor->target;
    /* sf-npc-deactivate-detached-target-write repair */
    if (targeting)
    {
        targeting->flags &= 0xFFFFFFFE;
    }
    player = player_actor;
    if (id == player->target->target_identity)
        TargetAcquire(player, 2);
    actor_id = actor->identity;
    if (actor_id == (sint16)npc_selection.aimer)
    {
        npc_selection.aimer = 0xFFFF;
        actor_id = actor->identity;
    }
    if (actor_id == (sint16)npc_selection.point_action_actor)
        npc_selection.point_action_actor = 0xFFFF;
    return NPCGetNumActive();
}

static void npc_copy_collision_vector(uint32 dst[4], const uint32 src[4])
{
    uint32 y = src[1];
    uint32 z = src[2];
    uint32 w = src[3];
    dst[0] = src[0];
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
}

static sint32 NPCGetVisibilityDepthBias(ANIMATION *anim)
{
    uint32 bias;
    FUNCTION_MARKER(0x80063B10, "SCUS_942.40");
    bias = LOSGetSortOrder();
    if (anim->flags[3] & 0x20)
        bias <<= 1;
    return (sint16)bias;
}

uint32 NPCDeactivateGenerated(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8005FBCC, "SCUS_942.40");
    if (!actor->animation->scene_node)
        return 0;
    GSDeactivateGameObject(actor);
    return 1;
}

sint32 NPCLosCheck(void)
{
    LEVEL_DEFINITION_TABLE defs;
    uint32 visibility_id;
    uint32 player_id;
    uint32 definition_idx;
    uint32 observer_id;
    LEVEL_OBJECT_TABLE objects;
    TARGET_CONTROL *targeting;
    ANIMATION *visibility_anim;
    uint32 category;
    uint32 camera_count;
    FRAME *frame;
    ANIMATION *player_anim;
    GAME_OBJECT *player_target;
    CAMERA *view;
    sint32 linked_id;
    ACTOR_COLLISION_QUERY query;
    COLLISION_MEMBER secondary;
    VEC3 ray_start;
    uint32 hit_distance;
    VEC4 ray, origin, camera_pos;
    VEC4 view_origin, view_target;
    uint16 basis[9];
    uint32 idx;
    bool use_target;
    FUNCTION_MARKER(0x80063B5C, "SCUS_942.40");
    sint32 ray_ready;
    sint32 warming, next_slot;
    sint16 start_slot;
    sint32 slot_idx;
    sint32 id;
    NPC_MOVEMENT_SLOT *slot;
    sint32 prev_passes;
    sint32 phase;
    bool player_selected;
    bool no_secondary;
    bool grenade_idle;
    sint32 fallback_idx;
    NPC_MOVEMENT_SLOT *fallback_slot;
    LEVEL_OBJECT_TABLE actor_table;
    sint32 level;
    GAME_OBJECT *scheduled, *target = NULL;
    sint32 actor_id;
    TARGET_CONTROL *chopper_control;
    sint32 seen_bits;
    NPC_STATE *sector_state;
    GAME_OBJECT *visibility_actor;
    sint32 camera_z;
    sint32 camera_y;
    uint32 camera_hit_idx;
    COLLISION_CANDIDATE **camera_cursor;
    COLLISION_CANDIDATE *camera_candidate;
    sint32 camera_actor_id;
    ANIMATION *depth_anim;
    sint16 depth_bias;
    COLLISION_CANDIDATE *contact;
    sint32 health;
    sint32 trace_player;
    NPC_STATE *dead_state;
    GAME_OBJECT *observer;
    TARGET_CONTROL *control;
    NPC_STATE *toggled_state;
    sint32 kind;
    sint32 observer_z;
    sint32 endpoint_z;
    sint32 target_id;
    sint32 target_z;
    sint32 target_y;
    sint32 origin_z;
    sint32 joint0_z;
    sint32 forward_z;
    sint32 body_z;
    uint32 hit_idx;
    uint32 scan_idx;
    COLLISION_CANDIDATE *candidate;
    sint32 hit_actor_id;
    GAME_OBJECT *hit_actor;
    sint32 contact_id;
    sint32 collateral_id;
    GAME_OBJECT *collateral_actor;
    uint8 target_visible;
    uint8 grenade_ticks;
    uint8 chopper_seen;
    VEC4 focus;
    uint8 camera_hit;
    uint8 target_hit;
    uint8 visibility_hit;
    uint8 secondary_hit;
    GAME_OBJECT *player;
    sint32 passes;
    ray_ready = 0;
    warming = scene_update_clock < 5;
    passes = 2;
    if (scene_update_clock < 5)
        return warming;
    player_id = player_actor_index;
    objects = level_object_table();
    player = level_object_from(objects, player_id)->actor;
    while (1)
    {
        start_slot = (sint16)npc_slot_cursor.start;
        slot_idx = start_slot;
        npc_slot_cursor.next = start_slot;
        id = -1;
        if (start_slot < 6)
        {
            slot = &npc_movement_slots[(uint32)slot_idx];
            while (1)
            {
                id = slot->identity;
                if (id >= 0)
                    break;
                ++slot_idx;
                ++slot;
                if (slot_idx >= 6)
                    goto choose_actor;
            }
            npc_slot_cursor.next = ((uint16)(slot_idx + 1u));
        }
    choose_actor:
        if (id < 0)
        {
            prev_passes = passes;
            npc_slot_cursor.next = (uint16)0;
            passes = prev_passes - 1;
            if (prev_passes == 1)
            {
                npc_slot_cursor.start = (uint16)0;
                goto finish;
            }
            phase = npc_population.los_schedule_phase + 1;
            npc_population.los_schedule_phase = (uint16)phase;
            if ((sint32)((uint32)phase << 16) > 0)
                npc_population.los_schedule_phase = 0xFFFF;
            player_id = player_actor_index;
            player_selected = (uint32)id == player_id;
            id = player_id;
            if (!player_selected)
            {
                goto inspect_actor;
            }
            fallback_idx = 0;
            fallback_slot = npc_movement_slots;
            while (1)
            {
                id = fallback_slot->identity;
                if (id >= 0)
                    break;
                ++fallback_idx;
                ++fallback_slot;
                if (fallback_idx >= 6)
                    goto choose_fallback;
            }
            npc_slot_cursor.next = ((uint16)(fallback_idx + 1u));
        choose_fallback:
            if (id < 0)
                break;
        }
    inspect_actor:
        actor_table = level_object_table();
        level = (sint16)level_metadata.selected_level;
        scheduled = level_object_from(actor_table, id)->actor;
        npc_slot_cursor.start = npc_slot_cursor.next;
        if (level == 9)
        {
            actor_id = (sint16)(uint16)scheduled->identity;
            if (actor_id != 666)
            {
                definition_idx = level_object_from(actor_table, actor_id)->definition_index;
                defs = level_definition_table();
            }
            if (actor_id != 666 && (sint16)(uint16)level_definition_read_from(defs, definition_idx).classification == 3)
            {
                chopper_control = scheduled->target;
                seen_bits = chopper_control->flags >> 3;
                chopper_target(&chopper_control->threat, &chopper_seen);
                if ((seen_bits & 1) != chopper_seen)
                {
                    if (chopper_seen)
                    {
                        InterfaceAddNPC((sint16)(uint16)scheduled->identity);
                    }
                    else if (scheduled->state)
                    {
                        InterfaceRemoveNPC((sint16)(uint16)scheduled->identity);
                    }
                    targeting = scheduled->target;
                    targeting->flags = targeting->flags & 0xFFFFFFF7 | (chopper_seen & 1u) << 3;
                }
                if (!chopper_seen)
                    player->target->target_identity = -1;
                next_slot = npc_slot_cursor.next;
                npc_slot_cursor.start = ((uint16)next_slot);
                return next_slot;
            }
            if ((uint32)id != player_actor_index && (scheduled->movement->flags & 0x100000) == 0 && (sint16)npc_population.los_schedule_phase < 0)
                goto next_actor;
        }
        if ((uint8)EGSDisplayHMDInActiveSector(scheduled->animation))
        {
            if ((sint16)npc_population.los_schedule_phase < 0)
            {
                visibility_actor = level_object_at(id)->actor;
                focus = visibility_actor->movement->bounds[0];
                focus.v[1] = focus.u[1] + 32;
                view = &game_camera;
                camera_pos.v[0] = (uint32)view->view->frame->world.t[0];
                camera_pos.v[1] = (uint32)view->view->frame->world.t[1];
                camera_z = (uint32)view->view->frame->world.t[2];
                camera_y = 0u - camera_pos.v[1];
                camera_pos.v[1] = camera_y;
                camera_pos.v[2] = camera_z;
                if ((visibility_actor->animation->flags[3] & 0x20u) == 0)
                    camera_pos.v[1] = camera_y - 134u;
                camera_pos.v[3] = 0;
                query = (ACTOR_COLLISION_QUERY){.origin = &camera_pos, .vector = &focus, .actor = NULL, .excluded = NULL, .include_marked = 1, .len = 0, .miss = &camera_hit, .pos = 0, .n = 0, .metadata = 0, .has_window = NULL, .window = NULL};
                actor_segment(&query);
                ray_ready = 1;
                if (!camera_hit)
                {
                    camera_hit_idx = 0;
                    camera_count = collision_results.sorted_count;
                    if (camera_count)
                    {
                        objects = level_object_table();
                        camera_cursor = collision_results.sorted;
                        do
                        {
                            camera_candidate = *camera_cursor;
                            camera_actor_id = -1;
                            if (camera_candidate && camera_candidate->category == 1)
                                camera_actor_id = (uint16)camera_candidate->proj.anim->sort_mode & 0x3FF;
                            if (camera_actor_id < 0)
                            {
                                category = camera_candidate->category;
                                ++camera_hit_idx;
                                if (category != 2)
                                    break;
                            }
                            else
                            {
                                if (level_object_from(objects, camera_actor_id)->actor->runtime_flags[2] - 1u >= 2)
                                    break;
                                visibility_id = (sint32)(sint16)(uint16)visibility_actor->identity;
                                ++camera_hit_idx;
                                if ((uint32)camera_actor_id == visibility_id)
                                {
                                    camera_hit = 1;
                                    break;
                                }
                            }
                            ++camera_cursor;
                        } while (camera_hit_idx < camera_count);
                    }
                }
                targeting = visibility_actor->target;
                targeting->flags = targeting->flags & 0xFFFFFFDF | (camera_hit & 1u) << 5;
                if ((visibility_actor->character_animation->flags[1] & 0x80) != 0 || visibility_actor->character_animation->mode.kind == 8 || game_session.scripted)
                {
                    depth_anim = visibility_actor->animation;
                    depth_bias = -16;
                }
                else
                {
                    depth_bias = NPCGetVisibilityDepthBias(visibility_actor->animation);
                    depth_anim = visibility_actor->animation;
                }
                depth_anim->depth_bias = (sint16)(uint16)depth_bias;
                XASSERT(camera_hit || (collision_results.sorted_count && collision_results.sorted[0]));
                if (!camera_hit && collision_results.sorted[0]->proj.depth < 0x80)
                {
                    visibility_anim = visibility_actor->animation;
                    visibility_anim->flags[3] &= 0xBF;
                    if ((sint16)visibility_actor->parameters->health == -1)
                    {
                        visibility_anim = visibility_actor->animation;
                        visibility_anim->flags[3] &= 0xDF;
                    }
                    goto next_actor;
                }
                visibility_anim = visibility_actor->animation;
                visibility_anim->flags[3] |= 0x40;
                if ((visibility_actor->target->flags & 8) != 0 || !camera_hit || (uint32)id == player_actor_index || (visibility_actor->animation->flags[0] & 0x40u) == 0)
                {
                living_visibility:
                    if ((sint16)visibility_actor->parameters->health > 0)
                        goto next_actor;
                }
                else if ((sint16)visibility_actor->parameters->health > 0)
                {
                    if (GameCameraGetAction() != 11)
                        NPCSetLOSFirstSeen(visibility_actor, 1);
                    goto living_visibility;
                }
                visibility_anim = visibility_actor->animation;
                visibility_anim->flags[3] |= 0x20;
                goto next_actor;
            }
            contact = 0;
            if (npc_population.los_schedule_phase)
                goto next_actor;
            health = (sint16)scheduled->parameters->health;
            trace_player = 0;
            secondary_hit = 0;
            target_hit = 0;
            if (health <= 0)
            {
                dead_state = scheduled->state;
                if (dead_state)
                {
                    if (!dead_state->attack_hold)
                        goto next_actor;
                }
            }
            observer = level_object_at(id)->actor;
            control = observer->target;
            if ((uint32)id != player_actor_index)
            {
                toggled_state = observer->state;
                toggled_state->flags = (((sint32)toggled_state->flags & 0x800000) != 0 ? (sint32)toggled_state->flags & 0xFF7FFFFF : (sint32)toggled_state->flags | 0x800000);
                if (((uint32)(sint32)(sint16)(uint16)observer->target->target_identity) != player_actor_index && (uint32)id != (uint32)(sint32)(sint16)(uint16)player_actor->target->target_identity && (observer->state->flags & 0x800000) != 0)
                {
                    if (id == 666)
                        kind = 666;
                    else
                    {
                        objects = level_object_table();
                        definition_idx = level_object_from(objects, id)->definition_index;
                        defs = level_definition_table();
                        kind = (sint16)(uint16)level_definition_read_from(defs, definition_idx).classification;
                    }
                    if (kind != 53 && kind != 76 && kind != 92)
                        trace_player = 1;
                }
            }
            if (trace_player)
            {
                origin.v[0] = (uint32)observer->animation->parts[0]->world.t[0];
                origin.v[1] = (uint32)observer->animation->parts[0]->world.t[1];
                player_target = player_actor;
                frame = observer->animation->parts[0];
                origin.v[1] = 0u - origin.v[1];
                observer_z = (uint32)frame->world.t[2];
                origin.v[1] -= 8u;
                origin.v[2] = observer_z;
                ray.v[0] = (uint32)player_target->animation->parts[0]->world.t[0];
                ray.v[1] = (uint32)player_target->animation->parts[0]->world.t[1];
                player_anim = player_target->animation;
                ray.v[0] = (uint32)ray.v[0] - (uint32)origin.v[0];
                frame = player_anim->parts[0];
                ray.v[1] = 0u - ray.v[1];
                ray.v[2] = (uint32)frame->world.t[2] - (uint32)observer_z;
                ray.v[1] = ray.v[1] - 8u - origin.v[1];
                origin.v[3] = 0;
                query = (ACTOR_COLLISION_QUERY){.origin = &origin, .vector = &ray, .actor = 0, .excluded = 0, .len = 6400, .miss = &target_hit, .pos = 0, .n = 0, .metadata = 0, .has_window = NULL, .window = NULL};
                actor_collision_direction(&query);
                if (!target_hit)
                    target_hit = (uint8)NPCLosToPCProcess(id, player_actor_index);
                if ((control->flags & 8) == 0 && target_hit && (uint32)id != player_actor_index && (observer->animation->flags[0] & 0x40u) != 0 && (sint16)observer->parameters->health > 0)
                {
                    NPCSetLOSFirstSeen(observer, 1);
                }
                ray_ready = 1;
                goto publish_player_los;
            }
            if ((uint32)id != player_actor_index && (observer->target->flags & 8) == 0)
            {
                if ((observer->state->flags & 0x800000) != 0 && !observer->state->attack_hold && (sint16)observer->parameters->health > 0)
                {
                    view_target.v[0] = (uint32)observer->animation->parts[0]->world.t[0];
                    view_target.v[1] = (uint32)observer->animation->parts[0]->world.t[1];
                    view = &game_camera;
                    frame = observer->animation->parts[0];
                    view_target.v[1] = 0u - view_target.v[1];
                    endpoint_z = (uint32)frame->world.t[2];
                    view_target.v[1] -= 8u;
                    view_target.v[2] = endpoint_z;
                    view_origin.v[0] = (uint32)view->view->frame->world.t[0];
                    view_origin.v[1] = (uint32)view->view->frame->world.t[1];
                    frame = view->view->frame;
                    view_origin.v[1] = 0u - view_origin.v[1];
                    view_origin.v[2] = ((uint32)frame->world.t[2]);
                    view_origin.v[3] = 0;
                    view_target.v[3] = 0;
                    query = (ACTOR_COLLISION_QUERY){.origin = &view_origin, .vector = &view_target, .actor = 0, .excluded = observer, .len = 0, .miss = &visibility_hit, .pos = 0, .n = 0, .metadata = 0, .has_window = NULL, .window = NULL};
                    actor_segment(&query);
                    ray_ready = 1;
                    if ((observer->target->flags & 8) == 0 && visibility_hit && (observer->animation->flags[0] & 0x40u) != 0 && GameCameraGetAction() != 11)
                    {
                        NPCSetLOSFirstSeen(observer, 1);
                    }
                    goto next_actor;
                }
            }
            target_id = (sint16)(uint16)observer->target->target_identity;
            if (target_id >= 0)
            {
                objects = level_object_table();
                target = level_object_from(objects, target_id)->actor;
                if (target)
                {
                    use_target = target->animation->parts != 0 && observer->animation->parts != 0;
                    if (!use_target)
                    {
                        if (observer->state && (observer->state->flags & 0x1000000) != 0)
                        {
                            observer_id = (uint32)(sint16)(uint16)observer->identity;
                            linked_id = target ? target->identity : -1;
                            use_target = (uint32)linked_id == level_object_from(objects, observer_id)->reference_id;
                        }
                    }
                    if (use_target)
                    {
                        if ((uint32)(target ? target->identity : -1) == player_actor_index && player_pos_override.enabled)
                        {
                            ray.v[0] = player_pos_override.pos.u[0];
                            ray.v[1] = player_pos_override.pos.u[1];
                            ray.v[2] = player_pos_override.pos.u[2];
                        }
                        else
                        {
                            if (target->runtime_flags[2] - 1u >= 2)
                            {
                                ray.v[0] = (uint32)target->animation->frame->world.t[0];
                                ray.v[1] = (uint32)target->animation->frame->world.t[1];
                                target_z = (uint32)target->animation->frame->world.t[2];
                                target_y = 0u - ray.v[1];
                            }
                            else
                            {
                                ray.v[0] = (uint32)target->animation->parts[0]->world.t[0];
                                ray.v[1] = (uint32)target->animation->parts[0]->world.t[1];
                                target_z = (uint32)target->animation->parts[0]->world.t[2];
                                target_y = 0u - ray.v[1] - 8;
                            }
                            ray.v[1] = target_y;
                            ray.v[2] = target_z;
                        }
                        origin.v[0] = (uint32)observer->animation->parts[0]->world.t[0];
                        origin.v[1] = (uint32)observer->animation->parts[0]->world.t[1];
                        ray_ready = 1;
                        origin_z = (uint32)observer->animation->parts[0]->world.t[2];
                        ray.v[0] = (uint32)ray.v[0] - (uint32)origin.v[0];
                        origin.v[1] = 0u - origin.v[1] - 8;
                        origin.v[2] = origin_z;
                        ray.v[1] = (uint32)ray.v[1] - (uint32)origin.v[1];
                        ray.v[2] = (uint32)ray.v[2] - (uint32)origin_z;
                    }
                }
            }
            if (!ray_ready)
            {
                ray_ready = 1;
                if (observer->runtime_flags[2] - 1u >= 2)
                {
                    origin.v[0] = (uint32)observer->animation->frame->world.t[0];
                    origin.v[1] = (uint32)observer->animation->frame->world.t[1];
                    body_z = (uint32)observer->animation->frame->world.t[2];
                    origin.v[1] = 0u - origin.v[1];
                    origin.v[2] = body_z;
                }
                else
                {
                    origin.v[0] = (uint32)observer->animation->parts[0]->world.t[0];
                    origin.v[1] = (uint32)observer->animation->parts[0]->world.t[1];
                    joint0_z = (uint32)observer->animation->parts[0]->world.t[2];
                    origin.v[1] = 0u - origin.v[1] - 8;
                    origin.v[2] = joint0_z;
                    if ((uint32)(sint32)((sint16)(uint16)observer->identity) == player_actor_index && (observer->character_animation->flags[0] & 0x2000000) != 0)
                    {
                        view = &game_camera;
                        ray.v[0] = (sint16)(uint16)view->view->frame->world.m[0][2];
                        ray.v[1] = (sint16)(uint16)view->view->frame->world.m[1][2];
                        forward_z = (sint16)(uint16)view->view->frame->world.m[2][2];
                        ray.v[1] = 0;
                        goto set_forward_z;
                    }
                    if ((observer->character_animation->flags[0] & 0x1000120) == 288)
                    {
                        for (idx = 0; idx < 9; ++idx)
                        {
                            frame = observer->animation->parts[8];
                            basis[idx] = frame->world.m[idx / 3][idx % 3];
                            if (idx & 1)
                                basis[idx] = (uint16)-basis[idx];
                        }
                        ray.v[0] = -((sint16)basis[1]);
                        ray.v[1] = -((sint16)basis[4]);
                        ray.v[2] = -((sint16)basis[7]);
                        goto ray_prepared;
                    }
                }
                ray.v[0] = (sint16)(uint16)observer->animation->frame->world.m[0][2];
                ray.v[1] = (sint16)(uint16)observer->animation->frame->world.m[1][2];
                forward_z = (sint16)(uint16)observer->animation->frame->world.m[2][2];
                ray.v[1] = 0u - ray.v[1];
            set_forward_z:
                ray.v[2] = forward_z;
            ray_prepared:
                target = 0;
            }
            origin.v[3] = 0;
            query = (ACTOR_COLLISION_QUERY){.origin = &origin, .vector = &ray, .actor = observer, .excluded = 0, .len = 6400, .miss = &target_hit, .pos = &control->hit_position, .n = &control->hit_normal, .metadata = 0, .has_window = &secondary_hit, .window = &secondary};
            actor_collision_direction(&query);
            hit_idx = 0;
            if (!collision_results.sorted_count)
                goto publish_collision;
            scan_idx = 0;
            while (1)
            {
                candidate = collision_results.sorted[scan_idx];
                hit_actor_id = -1;
                if (candidate && candidate->category == 1)
                    hit_actor_id = (uint16)candidate->proj.anim->sort_mode & 0x3FF;
                if (hit_actor_id != id)
                {
                    contact = candidate;
                    if (hit_actor_id < 0)
                    {
                        if (contact->category != 2)
                        {
                        blocked:
                            target_hit = 0;
                            goto publish_collision;
                        }
                        contact = 0;
                    }
                    else
                    {
                        hit_actor = level_object_at(hit_actor_id)->actor;
                        if (target && hit_actor_id == (sint16)(uint16)target->identity)
                        {
                            if (hit_actor->runtime_flags[2] - 1u < 2)
                                HMDLOSLoop(hit_actor->animation);
                            npc_copy_collision_vector(control->hit_position.u, contact->proj.pos.u);
                            npc_copy_collision_vector(control->hit_normal.u, contact->proj.n.u);
                            target_hit = 1;
                            if (hit_idx + 1 < collision_results.sorted_count)
                                contact = collision_results.sorted[1 + hit_idx];
                            else
                                contact = 0;
                        publish_collision:
                            if (contact)
                            {
                                npc_copy_collision_vector(control->collision_position.u, contact->proj.pos.u);
                                npc_copy_collision_vector(control->collision_normal.u, contact->proj.n.u);
                                /* actor membership has no polygon material */
                                uint16 material = 0;
                                if (contact->category == 0)
                                    animation_res_file_read(contact->src.prim.res, contact->src.prim.offset + 2, &material, sizeof(material));
                                control->material = material & 0x3F;
                                contact_id = -1;
                                if (contact->category == 1)
                                    contact_id = (uint16)contact->proj.anim->sort_mode & 0x3FF;
                                if (contact_id < 0 || contact_id >= (sint32)level_metadata.object_count)
                                    control->hit_identity = 0xFFFFu;
                                else
                                    control->hit_identity = (uint16)contact_id;
                            }
                            else
                            {
                                GTEMath_VectorNormal(&ray.xyz, &ray.xyz);
                                control->collision_normal.u[0] = ray.v[0];
                                control->collision_normal.u[1] = ray.v[1];
                                control->collision_normal.u[2] = ray.v[2];
                                control->collision_position.u[0] = origin.v[0] + (uint32)ray.v[0];
                                control->collision_position.u[1] = origin.v[1] + (uint32)ray.v[1];
                                control->collision_position.u[2] = origin.v[2] + (uint32)ray.v[2];
                                control->hit_identity = 0xFFFFu;
                                control->material = 25;
                            }
                            if ((uint32)(target ? target->identity : -1) == player_actor_index)
                            {
                                if (player_pos_override.enabled)
                                {
                                    if (!target_hit)
                                    {
                                        ray_start = origin.xyz;
                                        EGSGeometry_GetFuzzyDistancePoint2Point(&ray_start, &control->collision_position.xyz, &hit_distance);
                                        if ((sint16)observer->state->player_distance < ((sint32)hit_distance))
                                            target_hit = 1;
                                    }
                                }
                            }
                            control->flags = control->flags & 0xFFFFFFFD | (target_hit & 1u) << 1;
                            no_secondary = secondary_hit == 0;
                            control->previous_identity = (uint16)(target ? (uint16)target->identity : 0xFFFF);
                            if (no_secondary || secondary.item.kind != 2)
                                control->secondary_identity = 0xFFFFu;
                            else
                                control->secondary_identity = (uint16)secondary.item.target.actor->identity;
                            player_id = player_actor_index;
                            if ((uint32)(target ? target->identity : -1) == player_id)
                            {
                                if ((observer->target->flags & 8) != 0)
                                    goto check_target_los;
                                if (!target_hit)
                                    goto fallback_player_los;
                                if ((observer->animation->flags[0] & 0x40u) != 0 && (sint16)observer->parameters->health > 0)
                                    NPCSetLOSFirstSeen(observer, 1);
                            check_target_los:
                                if (!target_hit)
                                fallback_player_los:
                                    target_hit = (uint8)NPCLosToPCProcess(id, player_actor_index);
                            publish_player_los:;
                                control->flags = control->flags & 0xFFFFFFEF | (target_hit & 1u) << 4;
                            }
                            else if ((uint32)(sint16)(uint16)observer->identity == player_id)
                            {
                                if (target_hit)
                                {
                                    collateral_id = (sint16)(uint16)control->hit_identity;
                                    if (collateral_id >= 0)
                                    {
                                        collateral_actor = level_object_at(collateral_id)->actor;
                                        if (collateral_actor->runtime_flags[2] == 2)
                                        {
                                            if (target && target->state->awareness)
                                                npcRequestKneel(target);
                                            if (collateral_actor->state->awareness)
                                                npcRequestKneelRelease(collateral_actor);
                                        }
                                    }
                                }
                                if (target)
                                {
                                    target_visible = target_hit;
                                    if (!target_hit)
                                    {
                                        target_visible = (uint8)NPCLosToPCProcess(player_actor_index, id);
                                        target_hit = target_visible;
                                    }
                                    targeting = target->target;
                                    targeting->flags = targeting->flags & 0xFFFFFFEF | (target_visible & 1u) << 4;
                                }
                            }
                            goto next_actor;
                        }
                        if (hit_actor->runtime_flags[2] == 2)
                        {
                            if (HMDLOSLoop(hit_actor->animation))
                                goto blocked;
                        }
                        else
                        {
                            if (hit_actor_id == 666)
                                goto blocked;
                            definition_idx = level_object_at(hit_actor_id)->definition_index;
                            defs = level_definition_table();
                            if ((sint16)(uint16)level_definition_read_from(defs, definition_idx).classification != 66)
                            {
                                target_hit = 0;
                                goto publish_collision;
                            }
                        }
                    }
                }
                hit_idx += 1;
                scan_idx = hit_idx;
                if (hit_idx >= collision_results.sorted_count)
                    goto publish_collision;
            }
        }
        targeting = scheduled->target;
        targeting->flags &= 0xFFFFFFFD;
        targeting = scheduled->target;
        targeting->flags &= 0xFFFFFFEF;
        targeting = scheduled->target;
        targeting->flags &= 0xFFFFFFDF;
        sector_state = scheduled->state;
        if (!sector_state)
            goto next_actor;
        sector_state->sound_radius = 0;
        if ((sector_state->flags & 0x20) == 0)
            goto next_actor;
        if (sector_state->sighting_age >= 0x51)
        {
            NPCDeactivateGenerated(scheduled);
            goto next_actor;
        }
        if (!(sint16)npc_population.los_schedule_phase)
            goto finish;
    next_actor:
        if (ray_ready)
            goto finish;
    }
    npc_slot_cursor.next = (uint16)0;
finish:
    if (id >= 0)
    {
        NPCLosUpdateOtherStuff(id);
        grenade_idle = npc_population.grenade_target_ticks == 0;
        grenade_ticks = npc_population.grenade_target_ticks - 1;
        if (!grenade_idle)
            npc_population.grenade_target_ticks = grenade_ticks;
    }
    return NPCDoShootingSchedule();
}

static sint32 NPCLosToPCProcess(sint32 ignore_id, sint32 target_id)
{
    uint32 count, idx;
    COLLISION_CANDIDATE *hit;
    sint32 id;
    FUNCTION_MARKER(0x80063A6C, "SCUS_942.40");
    count = collision_results.sorted_count;
    for (idx = 0; idx < count; ++idx)
    {
        hit = collision_results.sorted[idx];
        id = -1;
        if (hit != 0 && hit->category == 1)
        {
            id = (uint16)hit->proj.anim->sort_mode & 0x3FF;
        }
        if (id == ignore_id)
            continue;
        if (id == target_id)
            return 1;
        if (id < 0)
            return 0;
    }
    return 0;
}

static sint32 NPCViewConeCheck(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    TARGET_CONTROL *targeting;
    LEVEL_OBJECT_DESCRIPTOR *object;
    VEC4 target_pos;
    sint32 cone = 0, distance, target_id, actor_id, radius, aperture;
    VEC3 dir;
    sint32 have_target = 0;
    FUNCTION_MARKER(0x8005A2B0, "SCUS_942.40");
    state = actor->state;
    TargetAcquire(actor, 0);
    distance = (sint16)state->player_distance;
    if (distance >= (sint32)(npc_population.view_distance - 160))
    {
        if (!(state->flags & 1))
            goto finish;
        if ((uint32)actor->target->target_identity == player_actor_index)
            goto finish;
    }
    targeting = actor->target;
    if ((uint32)targeting->target_identity == player_actor_index && player_flashlight.node && distance < 2560)
    {
        cone = 1;
        if (targeting->flags & 2)
            goto finish;
    }
    if (state->awareness)
    {
        radius = npc_population.view_distance - 160;
        aperture = 1934;
    }
    else
    {
        aperture = 682;
        if (((sint16)level_metadata.selected_level) == 18)
            radius = 1184;
        else
        {
            radius = npc_population.view_distance - (((sint32)((npc_population.view_distance - 160) * 6) >> 4) + 160u);
        }
    }
    if (state->awareness != 2)
    {
        dir.v[0] = actor->animation->frame->world.m[0][2];
        dir.v[1] = actor->animation->frame->world.m[1][2];
        dir.v[2] = actor->animation->frame->world.m[2][2];
        dir.v[1] = 0;
    }
    else
    {
        target_id = actor->target->target_identity;
        if ((uint32)target_id == player_actor_index)
        {
            dir.v[0] = state->sighting.u[0] - npc_position_cache.actor.u[0];
            dir.v[1] = state->sighting.u[1] - npc_position_cache.actor.u[1];
            dir.v[2] = state->sighting.u[2] - npc_position_cache.actor.u[2];
        }
        else if (target_id < 0)
        {
            dir.v[0] = actor->animation->parts[0]->world.m[0][2];
            dir.v[1] = actor->animation->parts[0]->world.m[1][2];
            dir.v[2] = actor->animation->parts[0]->world.m[2][2];
            dir.v[0] = -dir.v[0];
            dir.v[1] = -dir.v[1];
            dir.v[2] = -dir.v[2];
        }
        else
        {
            object = level_object_at(target_id);
            // sf-npc-view-cone-inactive-target-position repair
            target_pos = (VEC4){0};
            MovementGobjGetPosition(object->actor, &target_pos);
            dir.v[0] = target_pos.u[0] - npc_position_cache.actor.u[0];
            dir.v[1] = target_pos.u[1] - npc_position_cache.actor.u[1];
            dir.v[2] = target_pos.u[2] - npc_position_cache.actor.u[2];
            have_target = 1;
        }
    }
    GTEMath_VectorNormal(&dir, &dir);
    actor_id = actor->identity;
    if (have_target)
        cone = TargetViewConeCheck(actor_id, &npc_position_cache.actor.xyz, &dir, radius, aperture, &target_pos.xyz);
    else
        cone = TargetViewConeCheck(actor_id, &npc_position_cache.actor.xyz, &dir, radius, aperture, &npc_position_cache.player.xyz);
finish:
    if (cone)
    {
        if (!(actor->target->flags & 2))
            return 0;
        NPCRecordPlayerSighting(actor);
    }
    return cone;
}

static sint32 NPCDeadContactTheLiving(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    GAME_OBJECT *other;
    NPC_STATE *state;
    uint32 distance;
    sint32 slot = 0, id = -1;
    FUNCTION_MARKER(0x80058E58, "SCUS_942.40");
    movement = actor->movement;
    npc_slot_cursor.next = (uint16)0;
    while (slot < 6)
    {
        id = npc_movement_slots[(uint32)slot].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
            break;
        }
        ++slot;
    }
    while (id >= 0)
    {
        other = level_object_at(id)->actor;
        if ((sint16)other->parameters->health > 0)
        {
            state = other->state;
            if (state)
            {
                EGSGeometry_GetFuzzyDistancePoint2Point(&other->movement->translation.cur[0].xyz, &movement->translation.cur[0].xyz, &distance);
                if ((sint32)distance < 480 && state->awareness != 2)
                    NPCSetAwarenessLevel(other, 1, 0, 1);
            }
        }
        slot = (sint16)npc_slot_cursor.next;
        id = -1;
        while (slot < 6)
        {
            id = npc_movement_slots[(uint32)slot].identity;
            if (id >= 0)
            {
                npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
                break;
            }
            ++slot;
        }
    }
    return (sint32)(4u * id);
}

static sint32 NPCIQ(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    uint32 initial_flags;
    uint32 view_hit;
    uint32 flags;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 reaction, reaction_mask, program_mask, reaction_gate, view_mask, spacing, player_health, reply;
    sint32 id;
    FUNCTION_MARKER(0x8005D5B0, "SCUS_942.40");
    state = actor->state;
    initial_flags = state->flags;
    if (!(initial_flags & 0x400))
        NPCGetMoveMode(actor);
    id = actor->identity;
    if (id != 666)
    {
        uint32 type_idx = level_object_at(id)->definition_index;
        LEVEL_DEFINITION_TABLE defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 2)
        {
            NPCSetAwarenessLevel(actor, 2, 0, 0);
            npc_selection.aimer = actor->identity;
        }
    }
    view_hit = initial_flags & 0x100;
    if ((uint8)npc_debug_options.invisible)
    {
        view_hit = 0;
        state->sound_radius = 0;
        state->flags &= 0xFFFFFEFF;
    }
    if ((sint16)state->sound_radius > 0)
    {
        if (!state->awareness)
        {
            NPCSetAwarenessLevel(actor, 2, 0, 1);
            if (state->node != state->prev_node)
            {
                flags = state->flags;
                if (!(flags & 0x08000000))
                    state->flags = flags | 0x200000;
            }
        }
        else if ((uint32)state->awareness == 1)
            NPCSetAwarenessLevel(actor, 2, 0, 0);
        else
            NPCRecordPlayerSighting(actor);
    }
    if (!state->awareness && view_hit)
    {
        NPCSetAwarenessLevel(actor, 2, 0, 1);
        if (state->node != state->prev_node)
        {
            flags = state->flags;
            if (!(flags & 0x08000000))
                state->flags = flags | 0x200000;
        }
    }
    if ((uint32)state->awareness == 1)
    {
        if (view_hit)
        {
            NPCSetAwarenessLevel(actor, 2, 0, 1);
            if (state->node != state->prev_node)
            {
                flags = state->flags;
                if (!(flags & 0x08000000))
                    state->flags = flags | 0x200000;
            }
        }
        else
        {
            uint32 memory_ticks = state->memory_ticks - 1;
            state->memory_ticks = (uint16)memory_ticks;
            if ((sint32)(memory_ticks << 16) <= 0 && !(initial_flags & 0x400))
            {
                NPCRecordPlayerSighting(actor);
                if (initial_flags & 0x4000)
                {
                    NPCSetAwarenessLevel(actor, 2, 1, 0);
                    state->flags &= 0xFFFFBFFF;
                }
            }
        }
    }
    if ((uint32)state->awareness == 2)
    {
        if (state->flags & 0x20000000)
        {
            NPC_STATE *fresh = actor->state;
            flags = fresh->flags;
            if (flags & 0x80000)
            {
                if ((sint16)npc_population.path_threat_threshold < (sint32)(actor->target->threat & 0xFFFF3FFF) || actor->target->threat & 0x8000)
                {
                    fresh->flags = flags & 0xFFF7FFFF;
                    state->attack_hold = 0;
                    npcRequestKneelRelease(actor);
                    state->attack_hold = 127;
                    state->fire_ticks = 0;
                }
            }
        }
        else if (actor->target->flags & 8)
        {
            uint32 memory_ticks = state->memory_ticks - 1;
            state->memory_ticks = (uint16)memory_ticks;
            if ((sint32)(memory_ticks << 16) <= 0 && !(initial_flags & 0x400))
                NPCSetAwarenessLevel(actor, 1, 0, 0);
        }
        else if (view_hit && actor->animation->flags[0] & 0x40)
            NPCSetLOSFirstSeen(actor, 1);
        if (!(initial_flags & 0x8000))
        {
            /* preserve the unused probability read */
            (sint16) actor->target->probability;
            doShootingLogic(actor);
        }
    }
    reaction = state->reaction_ticks;
    state->sound_radius = 0;
    if (reaction)
        return (sint32)reaction;
    state->flags &= 0xFFFBFFFF;
    if (initial_flags & 0x40000000)
    {
        uint32 distance;
        if (!state->awareness)
            NPCSetAwarenessLevel(actor, 2, 0, 1);
        EGSGeometry_GetFuzzyDistancePoint2Point(&npc_position_cache.player.xyz, &npc_position_cache.actor.xyz, &distance);
        if ((sint32)distance < 512)
        {
            state->reaction_ticks = 40;
            state->flags |= 0x40000;
        }
    }
    flags = state->flags;
    reaction_mask = flags & 0xBFFFFFFF & 0x40000;
    state->flags = flags & 0xBFFFFFFF;
    if (reaction_mask)
        return (sint32)reaction_mask;
    program_mask = flags & 0x400;
    if (!state->awareness)
        return (sint32)program_mask;
    /* preserve return values from branch delay slots */
    if (program_mask)
        return initial_flags & 0x800;
    if (initial_flags & 0x800)
        return 0x08000000;
    reaction_gate = flags & 0x08000000;
    if (reaction_gate)
        return (sint32)reaction_gate;
    view_mask = initial_flags & 0x100;
    if (grenade_effect_flags || !view_mask)
        return (sint32)view_mask;
    object = level_object_at(actor->identity);
    if (!(uint8)object->flags)
    {
        uint32 kind = object->flags & 0x3000;
        if (kind != 0x1000 && kind != 0x2000)
            return 0x2000;
    }
    if ((uint32)state->policy < 51 || state->attack_mode == 1)
        return 1;
    if ((sint16)actor->target->probability < 80 && state->flags & 0x2000)
    {
        spacing = (100u - state->policy) << 5;
        if ((sint16)state->player_distance >= (sint32)spacing)
            return (sint32)spacing;
    }
    object = level_object_at(player_actor_index);
    player_health = (uint32)(sint16)object->actor->parameters->health;
    reply = player_health;
    if ((sint32)player_health > 0)
    {
        if (!(state->flags & 0x40000) && actor->character_animation->flags[0] & 8 && !actor->state->queued_action)
        {
            CASRequestAction(actor->identity, 76);
            state->queued_action = 76;
        }
        state->reaction_ticks = 40;
        reply = state->flags | 0x40000;
        state->flags = reply;
    }
    return (sint32)reply;
}

static sint32 NPCTakeShot(GAME_OBJECT *actor, sint32 player_distance)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    NPC_STATE *state;
    TARGET_CONTROL *targeting, *shot_targeting;
    uint32 weapon, offset, weapon_flags, fire_ticks, burst_left, damage_weapon, due, reply, random_bits, damage_flags, flash_rgb;
    GAME_OBJECT *target;
    ANIMATION *anim;
    ACTOR_MOVEMENT *movement, *target_movement;
    CHARACTER_ANIMATION *cas;
    const OBJECT_PARAMETERS *params;
    uint32 target_distance, damage, voice;
    sint32 id, target_id, saved_target = -1, hit, damage_effect;
    FUNCTION_MARKER(0x800630C0, "SCUS_942.40");
    id = actor->identity;
    state = actor->state;
    if (id == ((sint32)player_actor_index))
        weapon = player_weapon_kind;
    else
    {
        object = level_object_at(id);
        weapon = (uint8)object->flags;
        if (weapon == 0)
        {
            weapon_flags = object->flags & 0x3000;
            weapon = weapon_flags == 0x1000 ? 19 : weapon_flags == 0x2000 ? 20 : 0;
        }
    }
    targeting = actor->target;
    if ((sint16)targeting->probability <= 0)
    {
        if (!(actor->state->flags & 0x10000000))
        {
            if (scene_update_clock - targeting->tracking_stamp >= 40)
                return 0;
        }
    }
    fire_ticks = state->fire_ticks;
    if (fire_ticks != 0)
        return (sint32)fire_ticks;
    offset = weapon << 5;
    if (player_interaction.capture_fire_blocked || game_session.scripted)
    {
        if (actor->target->target_identity == ((sint32)player_actor_index))
            return (sint32)offset;
    }
    damage_flags = weapon_profile(offset >> 5)->damage_flags;
    due = GameSysIsTime((sint32)state->shot_tick, damage_flags >> 26 & 31) & 255;
    if (due == 0)
        return 0;
    cas = actor->character_animation;
    XASSERT(cas != NULL);
    if (!(cas->flags[0] & 0x100) && cas != 0)
    {
        CASRequestAction(actor->identity, 43);
        state->fire_ticks = 10;
        return 10;
    }
    shot_targeting = actor->target;
    state->shot_tick = scene_update_clock;
    NPCSoundGobj(0, actor->identity, NULL, 32000);
    if (!(shot_targeting->flags & 8))
    {
        params = actor->parameters;
        if ((sint16)params->health > 0)
            NPCSetLOSFirstSeen(actor, 1);
    }
    burst_left = state->attack_hold - 1 & 255;
    state->attack_hold = burst_left;
    if (burst_left == 0)
    {
        random_bits = randPSX();
        id = actor->identity;
        if (id == ((sint32)player_actor_index))
            offset = player_weapon_kind << 5;
        else
        {
            object = level_object_at(id);
            offset = (uint32)(uint8)object->flags << 5;
            if (offset == 0)
            {
                weapon_flags = object->flags & 0x3000;
                offset = weapon_flags == 0x1000 ? 608 : weapon_flags == 0x2000 ? 640 : 0;
            }
        }
        damage_flags = weapon_profile(offset >> 5)->damage_flags;
        state->fire_ticks = (damage_flags >> 26 & 31) + (((random_bits & 31) + 20) >> ((uint32)npc_fire_shift[(uint32)(sint32)((sint16)level_metadata.selected_level)] & 31));
        state->flags &= 0xEFFFFFFF;
    }
    WeaponSubRound(actor);
    if (weapon - 19 >= 2)
        WeaponDoFiredCallback(actor->identity, (sint16)weapon);
    if (state->hit_ticks)
    {
        target_id = actor->target->target_identity;
        if (target_id >= 0)
        {
            object = level_object_at(target_id);
            target_movement = object->actor->movement;
            EGSGeometry_GetFuzzyDistancePoint2Point(&npc_position_cache.actor.xyz, &target_movement->translation.cur[0].xyz, &target_distance);
            if ((sint32)target_distance >= 321)
            {
                saved_target = actor->target->target_identity;
                shot_targeting->target_identity = -1;
            }
        }
    }
    hit = TargetShoot(actor, 0);
    if (!(state->flags & 0x04000000) && state->role == 5)
    {
        if (!(randPSX() & 1u))
        {
            voice = (randPSX() & 1u) ? 267 : 259;
            SysPlayXA(voice, actor, 0);
        }
    }
    state->flags |= 0x04000000;
    CASRequestAction(actor->identity, 21);
    movement = actor->movement;
    /* the original copies these words into an otherwise unused local */
    (void)movement->translation.cur[0].u[0];
    (void)movement->translation.cur[0].u[1];
    (void)movement->translation.cur[0].u[2];
    (void)movement->translation.cur[0].u[3];
    object = level_object_at(actor->identity);
    offset = (uint32)(uint8)object->flags << 5;
    if (offset == 0)
    {
        weapon_flags = object->flags & 0x3000;
        offset = weapon_flags == 0x1000 ? 608 : weapon_flags == 0x2000 ? 640 : 0;
    }
    anim = actor->animation;
    flash_rgb = weapon_profile(offset >> 5)->colour;
    EGSAnimGunFlash2(anim, 2, (sint32)flash_rgb);
    reply = SysSoundSetShootingExciteLevel();
    if (saved_target >= 0)
    {
        shot_targeting->target_identity = (sint16)(uint16)saved_target;
        return (sint32)reply;
    }
    if (hit != 0)
    {
        target_id = actor->target->target_identity;
        objects = level_object_table();
        target = level_object_from(objects, target_id)->actor;
        if (player_distance >= 1921)
            player_distance = 1920;
        id = actor->identity;
        if (id == ((sint32)player_actor_index))
            offset = player_weapon_kind << 5;
        else
        {
            object = level_object_from(objects, id);
            offset = (uint32)(uint8)object->flags << 5;
            if (offset == 0)
            {
                weapon_flags = object->flags & 0x3000;
                offset = weapon_flags == 0x1000 ? 608 : weapon_flags == 0x2000 ? 640 : 0;
            }
        }
        if (player_distance < 961)
            damage = weapon_profile(offset >> 5)->damage_flags >> 6;
        else
            damage = ((uint16)(weapon_profile(offset >> 5)->damage_flags >> 16));
        object = level_object_at(actor->identity);
        damage_weapon = (uint8)object->flags;
        damage &= 0x3FF;
        if (damage_weapon == 0)
        {
            weapon_flags = object->flags & 0x3000;
            damage_weapon = weapon_flags == 0x1000 ? 19 : weapon_flags == 0x2000 ? 20 : 0;
        }
        damage_effect = (sint16)GetMasterVolume((sint32)damage_weapon);
        id = actor->identity;
        DamageGOBJ(id, id, target->identity, (sint16)damage, (uint16)damage_effect);
        if (state->role == 1 && ((sint16)level_metadata.selected_level) != 9)
            return 9;
        return NPCPlayRandXA(actor, 2);
    }
    if (actor->state->role >= 3)
        return NPCPlayRandXA(actor, 2);
    if ((state->voice_ticks | (uint32)state->role << 16) != 0x20000)
        return 0x20000;
    if (actor->target->target_identity != ((sint32)player_actor_index))
        NPCPlayRandXA(actor, 4);
    else
    {
        if ((player_actor->character_animation->flags[0] & 2) == 0)
            return 0;
        SysPlayXA((((uint16)actor->identity) & 3) + 330, actor, 0);
    }
    state->voice_ticks = 255;
    return 255;
}

static sint32 NPCDoShootingSchedule(void)
{
    LEVEL_DEFINITION_REF definition;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 attempt, reply;
    GAME_OBJECT *actor = NULL;
    NPC_STATE *state;
    const OBJECT_PARAMETERS *params;
    uint16 next_slot;
    sint32 id, aimer;
    FUNCTION_MARKER(0x800638E4, "SCUS_942.40");
    for (attempt = 0; attempt < 6; ++attempt)
    {
        next_slot = (uint16)(npc_slot_cursor.shooting + 1);
        npc_slot_cursor.shooting = next_slot;
        if ((sint16)next_slot >= 6)
            npc_slot_cursor.shooting = (uint16)0;
        id = npc_movement_slots[(uint32)(sint32)((sint16)npc_slot_cursor.shooting)].identity;
        reply = 666;
        if (id < 0)
            continue;
        if (id != 666)
        {
            object = level_object_at(id);
            definition = level_definition_ref(object->definition_index);
            reply = 3;
            if (((sint16)(uint16)level_definition_read_ref(definition).classification) == 3)
                continue;
        }
        object = level_object_at(id);
        actor = object->actor;
        params = actor->parameters;
        reply = (uint32)(sint16)params->health;
        if (reply != 0xFFFFFFFF)
            break;
    }
    if (attempt == 6)
        return (sint32)reply;
    state = actor->state;
    reply = state->flags & 0x2000;
    if ((uint32)state->attack_hold == 0)
        return (sint32)reply;
    reply = state->flags & 0x1000;
    if (!(state->flags & 0x2000))
        return (sint32)reply;
    if (reply != 0)
    {
        aimer = (sint16)npc_selection.aimer;
        if (actor->identity != aimer)
            return aimer;
    }
    if ((actor->movement->flags & 0x100000) == 0)
        return 0;
    reply = state->queued_action;
    if (reply != 0)
        return (sint32)reply;
    return NPCTakeShot(actor, (sint16)state->player_distance);
}

static void NPCDropPickupStuff(sint32 id)
{
    LEVEL_DEFINITION_REF definition;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 weapon_flags, weapon, type_idx;
    sint32 actor_id, linked_id;
    FUNCTION_MARKER(0x80062918, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    actor_id = actor->identity;
    object = level_object_from(objects, actor_id);
    if ((uint8)object->flags != 0)
        goto byte_selector;
    weapon_flags = object->flags & 0x3000;
    if (weapon_flags != 0x1000 && weapon_flags != 0x2000)
    {
        if ((uint32)actor_id != player_actor_index && !(object->flags & 0x4000))
            goto parent_action;
    }
    actor_id = actor->identity;
    objects = level_object_table();
    object = level_object_from(objects, actor_id);
    if ((uint8)object->flags != 0)
        goto byte_selector;
    if ((object->flags & 0x3000) == 0x1000)
        goto clear_selector;
    goto secondary_selector;
byte_selector:
    actor_id = actor->identity;
    objects = level_object_table();
    object = level_object_from(objects, actor_id);
    if ((uint8)object->flags == 19)
        goto clear_selector;
secondary_selector:
    actor_id = actor->identity;
    objects = level_object_table();
    object = level_object_from(objects, actor_id);
    weapon = (uint8)object->flags;
    if (weapon != 0)
    {
        if (weapon == 20)
            goto clear_selector;
        goto reset_action;
    }
    weapon_flags = object->flags & 0x3000;
    if (weapon_flags == 0x1000)
        goto reset_action;
    if (weapon_flags != 0x2000)
        goto reset_action;
clear_selector:
    actor_id = actor->identity;
    objects = level_object_table();
    object = level_object_from(objects, actor_id);
    object->flags &= 0xFFFFCFFF;
    actor_id = actor->identity;
    weapon = npc_saved_weapon_kind;
    level_object_set_flags(level_object_from(objects, actor_id), weapon, 0xFF);
    WeaponReplace(actor);
reset_action:
    WeaponDrop(actor, 1);
    state = actor->state;
    state->attack_hold = 0;
parent_action:
    actor_id = actor->identity;
    objects = level_object_table();
    linked_id = level_object_from(objects, actor_id)->reference_id;
    if (linked_id != -1 && linked_id != 666)
    {
        type_idx = level_object_from(objects, linked_id)->definition_index;
        definition = level_definition_ref(type_idx);
        if (((sint16)(uint16)level_definition_read_ref(definition).classification) == 28)
        {
            KeyDroppedByNPC(actor);
            return;
        }
    }
    return;
}

static sint32 NPCLosUpdateOtherStuff(sint32 id)
{
    uint32 player_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor, *player, *aimer;
    ACTOR_MOVEMENT *movement, *player_movement;
    NPC_STATE *state;
    uint32 fog_distance;
    uint32 cone, drop, reply;
    uint8 *graph;
    VEC4 pos, player_pos, player_bounds;
    VEC3 node_pos, corpse_pos;
    uint32 behavior, node_distance, actor_distance, corpse_distance;
    sint32 aimer_id, path_id, level;
    FUNCTION_MARKER(0x80062BC0, "SCUS_942.40");
    player_id = player_actor_index;
    objects = level_object_table();
    player = level_object_from(objects, player_id)->actor;
    player_movement = player->movement;
    player_id = player_actor_index;
    player_pos.u[0] = player_movement->translation.cur[0].u[0];
    player_pos.u[1] = player_movement->translation.cur[0].u[1];
    player_pos.u[2] = player_movement->translation.cur[0].u[2];
    player_pos.u[3] = player_movement->translation.cur[0].u[3];
    npc_position_cache.player.u[0] = player_pos.u[0];
    npc_position_cache.player.u[1] = player_pos.u[1];
    npc_position_cache.player.u[2] = player_pos.u[2];
    npc_position_cache.player.u[3] = player_pos.u[3];
    if ((uint32)id == player_id)
    {
        fog_distance = EGSDisplayGetFuzzyFoggedOutDistance();
        level = ((sint16)level_metadata.selected_level);
        npc_population.activation_distance = fog_distance;
        npc_population.view_distance = fog_distance;
        if (level == 3)
        {
            npc_population.view_distance = 2560;
            npc_population.activation_distance = fog_distance + 960;
        }
        else if (level == 7 || level == 10)
        {
            npc_population.view_distance = 2560;
            npc_population.activation_distance = fog_distance + 256;
        }
        NPCGetNumActive();
        if (((sint16)level_metadata.selected_level) != 9)
            NPCCheckGenerators();
        aimer_id = (sint16)npc_selection.aimer;
        if (aimer_id >= 0)
        {
            objects = level_object_table();
            aimer = level_object_from(objects, aimer_id)->actor;
            if ((sint16)aimer->parameters->health <= 0)
                npc_selection.aimer = 0xFFFF;
            else
            {
                if (aimer->state->awareness != 2 && !(aimer->state->flags & 0x10))
                    npc_selection.aimer = 0xFFFF;
            }
        }
        goto finish;
    }
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    movement = actor->movement;
    state = actor->state;
    pos.u[0] = movement->translation.cur[0].u[0];
    pos.u[1] = movement->translation.cur[0].u[1];
    pos.u[2] = movement->translation.cur[0].u[2];
    pos.u[3] = movement->translation.cur[0].u[3];
    npc_position_cache.actor.u[0] = pos.u[0];
    npc_position_cache.actor.u[1] = pos.u[1];
    npc_position_cache.actor.u[2] = pos.u[2];
    npc_position_cache.actor.u[3] = pos.u[3];
    if ((sint16)actor->parameters->health > 0)
    {
        path_id = actor->identity;
        /* sf-actor-update-required-path repair */
        if (!LevelGetPathInfo(path_id, &behavior, &graph))
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: 80062BC0: path lookup failed for %d\n", path_id));
            abort();
        }
        node_pos.u[0] = npc_path_node(graph, state->node)->position[0];
        node_pos.u[1] = npc_path_node(graph, state->node)->position[1];
        node_pos.u[2] = npc_path_node(graph, state->node)->position[2];
        EGSGeometry_GetFuzzyDistancePoint2Point(&node_pos, &npc_position_cache.player.xyz, &node_distance);
        EGSGeometry_GetFuzzyDistancePoint2Point(&npc_position_cache.actor.xyz, &npc_position_cache.player.xyz, &actor_distance);
        state->player_distance = actor_distance;
        cone = NPCViewConeCheck(actor);
        state->flags = cone ? state->flags | 0x100 : state->flags & 0xFFFFFEFF;
        if ((uint8)npc_debug_options.invisible)
            state->flags &= 0xFFFFFEFF;
        NPCIQ(actor);
    }
    else
    {
        NPCDeadContactTheLiving(actor);
        player_id = player_actor_index;
        objects = level_object_table();
        player_movement = level_object_from(objects, player_id)->actor->movement;
        player_bounds.u[0] = player_movement->bounds[0].u[0];
        player_bounds.u[1] = player_movement->bounds[0].u[1];
        player_bounds.u[2] = player_movement->bounds[0].u[2];
        player_bounds.u[3] = player_movement->bounds[0].u[3];
        corpse_pos.u[0] = actor->animation->frame->world.t[0];
        corpse_pos.u[1] = actor->animation->frame->world.t[1];
        corpse_pos.u[2] = actor->animation->frame->world.t[2];
        corpse_pos.u[1] = 0 - corpse_pos.u[1];
        EGSGeometry_GetFuzzyDistancePoint2Point(&corpse_pos, &player_bounds.xyz, &corpse_distance);
        state->player_distance = corpse_distance;
        drop = (sint32)corpse_distance < 160;
        if ((sint16)actor->parameters->health)
            drop = actor->movement->flags & 0x100000;
        if (drop)
        {
            NPCDropPickupStuff(actor->identity);
            if ((sint32)actor->state->flags < 0)
            {
                voice_cancel(state->role);
                state = actor->state;
                state->flags &= 0x7FFFFFFF;
            }
        }
    }
finish:
    TargetCalcProb(id);
    if ((uint32)id != player_actor_index)
    {
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        if ((actor->state->flags & 0x8010) == 0x10)
            actor->target->probability = 200;
    }
    TargetSetThreatLevel(id);
    reply = npc_population.level_alert;
    if (reply)
    {
        reply = npc_population.generation_cooldown - 1;
        if (npc_population.generation_cooldown)
            npc_population.generation_cooldown = (uint8)reply;
    }
    return (sint32)reply;
}

static sint32 NPCGetMoveMode(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 weapon_flags, voice_attempted, armed;
    uint32 target_distance = 3200;
    uint32 actor_z, player_y, player_z, dot, random_bits;
    sint32 move_mode, target_id, player_distance;
    FUNCTION_MARKER(0x8005A694, "SCUS_942.40");
    state = actor->state;
    if (state->flags & 0x4000 && actor->target->target_identity >= 0)
    {
        move_mode = 6;
        goto finish;
    }
    if (!(state->flags & 3) && (!(state->flags & 0x08000000) || !state->awareness) && !(state->flags & 8))
    {
        move_mode = 6;
        if (state->awareness)
        {
            move_mode = 7;
            if ((sint16)state->player_distance < 800 && state->flags & 0x2000 && state->policy >= 80 && (uint16)actor->identity & 1 && !grenade_effect_flags)
                move_mode = 6;
        }
        goto finish;
    }
    move_mode = 7;
    if (((sint16)level_metadata.selected_level) != 13)
        goto finish;
    target_id = actor->target->target_identity;
    if (target_id >= 0)
    {
        object = level_object_at(target_id);
        EGSGeometry_GetFuzzyDistancePoint2Point(&npc_position_cache.actor.xyz, &object->actor->movement->translation.cur[0].xyz, &target_distance);
    }
    object = level_object_at(actor->identity);
    if (!(uint8)object->flags)
    {
        weapon_flags = object->flags & 0x3000;
        if (weapon_flags != 0x1000 && weapon_flags != 0x2000 && ((sint32)target_distance < 480 || (sint32)(player_actor->target->threat & 0xFFFF3FFF) >= 2744))
        {
            if (actor->target->target_identity < 0)
                goto facing;
            voice_attempted = npc_level13_voice_attempted;
            npc_kneel_decision = 1;
            move_mode = 5;
            if (!voice_attempted)
            {
                random_bits = randPSX();
                if ((random_bits & 15) < 13)
                    SysPlayXA(random_bits & 1 | 0x120, actor, 0);
                npc_level13_voice_attempted = (uint8)1;
            }
            goto publish;
        }
    }
    if (actor->target->target_identity < 0 || (sint32)target_distance >= 1601)
    {
    facing:;
        player_y = npc_position_cache.player.u[1];
        player_z = npc_position_cache.player.u[2];
        npc_away_dir.u[0] = npc_position_cache.actor.u[0] - npc_position_cache.player.u[0];
        actor_z = npc_position_cache.actor.u[2];
        npc_away_dir.u[1] = npc_position_cache.actor.u[1] - player_y;
        npc_away_dir.u[2] = actor_z - player_z;
        npc_away_dir.u[1] = 0;
        GTEMath_VectorNormal(&npc_away_dir, &npc_away_dir);
        dot = npc_away_dir.u[0] * state->action_dir.u[0];
        dot += npc_away_dir.u[2] * state->action_dir.u[2];
        if ((sint32)dot < 0 || (sint16)state->player_distance < 320)
        {
            npc_kneel_decision = -1;
            move_mode = 7;
            goto publish;
        }
    }
    player_distance = (sint16)state->player_distance;
    move_mode = 5;
    if (player_distance < 1601)
    {
        move_mode = 7;
        if (player_distance >= 641)
        {
            npc_kneel_decision = 1;
            move_mode = 6;
        }
    }
publish:;
    object = level_object_at(actor->identity);
    armed = (uint8)object->flags;
    if (!armed)
    {
        weapon_flags = object->flags & 0x3000;
        armed = weapon_flags == 0x1000 || weapon_flags == 0x2000;
    }
    if (armed && npc_kneel_decision >= 0)
        goto finish;
    if (npc_kneel_decision > 0)
    {
        if (actor->character_animation->mode.kind != 2 && !(state->flags & 0x10000))
        {
            CASRequestAction(actor->identity, 10);
            state->flags |= 0x10000;
        }
    }
    else if (npc_kneel_decision < 0)
        npcRequestKneelRelease(actor);
finish:
    state->move_mode = (uint8)move_mode;
    return move_mode;
}

static intptr doShootingLogic(GAME_OBJECT *actor)
{
    NPC_STATE *state, *target_state;
    LEVEL_OBJECT_DESCRIPTOR *object;
    TARGET_CONTROL *targeting;
    CHARACTER_ANIMATION *cas;
    GAME_OBJECT *target;
    uint32 fire;
    uint32 offset;
    uint32 burst_scale;
    sint32 id, target_id;
    intptr reply, burst;
    FUNCTION_MARKER(0x8005AE20, "SCUS_942.40");
    reply = actor->target->target_identity;
    state = actor->state;
    fire = 0;
    if (reply < 0)
        return reply;
    reply = state->attack_hold;
    if (reply)
        return reply;
    id = actor->identity;
    if ((uint32)id == player_actor_index)
    {
        reply = (sint32)player_weapon_kind;
        if (!reply)
            return reply;
    }
    else
    {
        object = level_object_at(id);
        if (!(uint8)object->flags)
        {
            uint32 kind = object->flags & 0x3000;
            if (kind != 0x1000 && kind != 0x2000)
                return 0x2000;
        }
    }
    if ((uint32)state->attack_mode == 1 || ((sint16)level_metadata.selected_level) == 4)
        return 4;
    reply = (sint16)actor->parameters->health;
    if (reply <= 0)
        return reply;
    if (state->fire_ticks)
        return 2;
    if ((uint32)state->attack_mode == 2)
        fire = 1;
    if (state->flags & 0x100 && (sint16)actor->target->probability > 0)
    {
        object = level_object_at(player_actor_index);
        reply = (sint16)object->actor->parameters->health;
        if (reply > 0)
            fire = 1;
    }
    else
    {
        targeting = actor->target;
        reply = targeting->target_identity;
        if (reply >= 0)
        {
            target_id = targeting->hit_identity;
            if (target_id >= 0)
            {
                reply = (sint32)((uint32)target_id << 2);
                if (targeting->flags & 8)
                {
                    target = level_object_at(target_id)->actor;
                    reply = (sint16)target->parameters->health;
                    if (reply > 0)
                    {
                        target_state = target->state;
                        reply = (intptr)target_state;
                        if (!target_state)
                        {
                            VEC3 position, origin;
                            uint32 distance;
                            position.u[0] = target->animation->frame->world.t[0];
                            position.u[1] = target->animation->frame->world.t[1];
                            position.u[2] = target->animation->frame->world.t[2];
                            position.u[1] = 0 - position.u[1];
                            origin.u[0] = npc_position_cache.actor.u[0];
                            origin.u[1] = npc_position_cache.actor.u[1];
                            origin.u[2] = npc_position_cache.actor.u[2];
                            EGSGeometry_GetFuzzyDistancePoint2Point(&origin, &position, &distance);
                            reply = (sint32)distance < 641;
                            if ((sint32)distance >= 641)
                                fire = 1;
                        }
                    }
                }
            }
        }
    }
    if (!fire)
        return reply;
    id = actor->identity;
    if ((uint32)id == player_actor_index)
        offset = player_weapon_kind << 5;
    else
    {
        object = level_object_at(id);
        offset = (uint32)(uint8)object->flags << 5;
        if (!offset)
        {
            uint32 kind = object->flags & 0x3000;
            offset = kind == 0x1000 ? 608 : (kind == 0x2000 ? 640 : 0);
        }
    }
    /* literal table base */
    burst_scale = (weapon_profile(offset >> 5)->flags >> 8 & 7) ? 3 : 1;
    XASSERT(actor->character_animation != NULL);
    if (!(actor->character_animation->flags[0] & 0x20))
        npcRequestKneelRelease(actor);
    cas = actor->character_animation;
    XASSERT(cas != NULL);
    if (!(cas->flags[0] & 0x100) && cas)
    {
        CASRequestAction(actor->identity, 43);
        state->fire_ticks = 10;
    }
    burst = (randPSX() & 3) + 1;
    state->attack_hold = (uint8)(burst_scale * (uint32)burst);
    return burst;
}

intptr NPCShoot(GAME_OBJECT *actor)
{
    uint32 view_hit;
    FUNCTION_MARKER(0x8005B1FC, "SCUS_942.40");
    view_hit = actor->state->flags & 0x100;
    if (view_hit)
        return doShootingLogic(actor);
    return (sint32)view_hit;
}

static sint32 NPCRandomActions(GAME_OBJECT *actor)
{
    NPC_STATE *state, *fresh;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 weapon_flags;
    TARGET_CONTROL *targeting;
    uint32 reply, in_sector, armed_weapon, target_id, action_gate, program_gate, burst_left, voice_reply;
    uint32 idle_ticks, choice, weapon, offset, burst_scale;
    sint32 id;
    FUNCTION_MARKER(0x8005D088, "SCUS_942.40");
    id = actor->identity;
    state = actor->state;
    if (id != 666)
    {
        type_idx = level_object_at(id)->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 92)
            return 92;
    }
    in_sector = EGSDisplayHMDInActiveSector(actor->animation) & 255;
    if (!in_sector)
        return 0;
    if (!(actor->target->flags & 8))
        return 13;
    if (((sint16)level_metadata.selected_level) == 13 && actor->state->role >= 3)
        return 0;
    idle_ticks = state->idle_ticks + 1 & 255;
    state->idle_ticks = (uint8)idle_ticks;
    if (idle_ticks < 21)
        return 1;
    id = actor->identity;
    if (id != 666)
    {
        object = level_object_at(id);
        type_idx = object->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 101)
        {
            if (!(state->flags & 0x100))
                return 0;
            armed_weapon = (uint8)object->flags;
            if (armed_weapon)
                return (sint32)armed_weapon;
            weapon_flags = object->flags & 0x3000;
            if (weapon_flags == 0x1000 || weapon_flags == 0x2000)
                return 0x2000;
            targeting = player_actor->target;
            target_id = targeting->target_identity;
            if ((sint32)target_id != id)
                return (sint32)target_id;
            if ((sint16)targeting->probability < 51)
                return 1;
            return NPCRequestAction86(actor);
        }
    }
    object = level_object_at(actor->identity);
    if (!(uint8)object->flags)
    {
        weapon_flags = object->flags & 0x3000;
        if (weapon_flags != 0x1000 && weapon_flags != 0x2000 && state->policy < 2)
        {
            fresh = actor->state;
            reply = fresh->flags | 0x80000;
            if (fresh->flags & 0x80000)
                return (sint32)reply;
            fresh->flags = reply;
            return NPCRequestAction86(actor);
        }
    }
    if (state->idle_ticks < 61)
        return 1;
    action_gate = actor->state->flags & 0x80000;
    if (action_gate)
        return (sint32)action_gate;
    program_gate = state->flags & 0x400;
    if (program_gate)
        return (sint32)program_gate;
    burst_left = state->attack_hold;
    if (burst_left)
        return (sint32)burst_left;
    choice = randPSX() & 7;
    if (choice < 4)
    {
        if (actor->character_animation->mode.kind == 2)
            npcRequestKneelRelease(actor);
        else
            npcRequestKneel(actor);
    }
    if (choice < 6)
    {
        if (((sint16)level_metadata.selected_level) == 14)
        {
            targeting = actor->target;
            if ((uint32)targeting->target_identity != player_actor_index && (sint16)targeting->probability <= 0 && !(player_actor->character_animation->flags[0] & 0x200000))
            {
                targeting->target_identity = (sint16)(uint16)player_actor_index;
                state->flags |= 0x100000;
            }
        }
        voice_reply = NPCPlayRandXA(actor, 5);
        state->idle_ticks = 0;
        return (sint32)voice_reply;
    }
    object = level_object_at(actor->identity);
    if (!((uint8)object->flags))
    {
        weapon_flags = object->flags & 0x3000;
        if (weapon_flags != 0x1000 && weapon_flags != 0x2000)
        {
            reply = 0x2000;
            goto reset_counter;
        }
    }
    reply = 1;
    if (!(actor->target->flags & 8) || state->attack_mode == 1)
        goto reset_counter;
    reply = state->flags & 0x2001;
    if (reply != 0x2000)
        goto reset_counter;
    id = actor->identity;
    if ((uint32)id == player_actor_index)
        offset = player_weapon_kind << 5;
    else
    {
        object = level_object_at(id);
        weapon = (uint8)object->flags;
        offset = weapon << 5;
        if (!weapon)
        {
            weapon_flags = object->flags & 0x3000;
            offset = weapon_flags == 0x1000 ? 608 : weapon_flags == 0x2000 ? 640 : 0;
        }
    }
    burst_scale = (weapon_profile(offset >> 5)->flags >> 8 & 7) ? 3 : 1;
    state->attack_hold = (uint8)burst_scale;
    state->fire_ticks = 0;
    reply = state->flags | 0x10000000;
    state->flags = reply;
reset_counter:
    state->idle_ticks = 0;
    return (sint32)reply;
}

static sint32 NPCPlayRandXA(GAME_OBJECT *actor, sint32 event)
{
    FUNCTION_MARKER(0x80056740, "SCUS_942.40");
    NPC_STATE *state = actor->state;
    uint32 category;
    const NPC_VOICE_POOL *pool;
    uint16 *played;
    uint32 busy = SysSoundIsXAPlaying() & 255;
    uint32 repeatable, last_voice, was_played, cooldown, played_bit, reply;
    uint32 count;
    uint32 variant = 0;
    sint32 draw;
    sint32 idx;
    if (busy)
        return busy;
    if (state->voice_ticks && event >= 2)
        return 0;
    category = state->role;
    if (category == 12)
        return 12;
    XASSERT(category < NPC_VOICE_CATEGORY_COUNT);
    XASSERT(event >= 0 && event < NPC_VOICE_EVENT_COUNT);
    pool = &npc_voice_pools[category][(uint32)event];
    played = &npc_voice_played[category][(uint32)event];
    if (!pool->tracks)
        return 0;
    draw = ((uint32)randPSX());
    count = pool->count;
    category = state->role;
    if (!count)
        _break(7, 0);
    idx = draw % (sint32)count;
    repeatable = event < 2;
    if (category == 10)
    {
        if (!(player_actor->character_animation->flags[0] & 2))
            return 0;
        repeatable = event < 2;
        if (((sint16)state->player_distance) >= 257)
            return (sint32)repeatable;
    }
    if (!repeatable)
    {
        const sint16 *tracks = pool->tracks;
        last_voice = npc_last_voice;
        if (last_voice == (uint32)tracks[idx])
            return (sint32)last_voice;
        was_played = (sint16)*played >> (idx & 31u) & 1u;
        if (was_played)
            return (sint32)was_played;
    }
    if (!category)
        variant = (uint16)actor->identity & 1;
    else if (category == 2)
    {
        if (!(player_actor->character_animation->flags[0] & 2))
            return 0;
        variant = (uint16)actor->identity & 3;
    }
    SysPlayXA(pool->tracks[(uint32)idx] + variant, actor, 0);
    npc_last_voice = pool->tracks[(uint32)idx];
    cooldown = randPSX();
    cooldown |= 0xC0;
    state->voice_ticks = (uint8)cooldown;
    if ((uint32)state->role < 2)
        return (sint32)cooldown;
    played_bit = 1u << (idx & 31u);
    *played = (uint16)(*played | played_bit);
    reply = (uint32)state->role < 3;
    if (!reply)
    {
        reply = state->voice_ticks >> 1;
        state->voice_ticks = (uint8)reply;
    }
    return (sint32)reply;
}

sint32 NPCRequestAction86(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    uint32 armed, reply, weapon_flags;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    sint32 health, id;
    FUNCTION_MARKER(0x800588A8, "SCUS_942.40");
    health = (sint16)actor->parameters->health;
    state = actor->state;
    if (health <= 0)
        return health;
    reply = state->flags & 0x400000;
    if (reply)
        return (sint32)reply;
    CASRequestAction(actor->identity, 86);
    id = actor->identity;
    objects = level_object_table();
    object = level_object_from(objects, id);
    armed = (uint8)object->flags;
    if (!armed)
    {
        weapon_flags = object->flags & 0x3000;
        armed = weapon_flags == 0x1000 || weapon_flags == 0x2000;
    }
    if (armed)
    {
        WeaponDrop(actor, 1);
        CASRequestAction(actor->identity, 37);
        state->attack_hold = 0;
    }
    reply = state->flags | 0x400000;
    state->flags = reply;
    return (sint32)reply;
}

void NPCDamaged(sint32 id, sint32 target_id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    GAME_OBJECT *target;
    uint32 kind;
    TARGET_CONTROL *targeting;
    NPC_STATE *state;
    FUNCTION_MARKER(0x80057B14, "SCUS_942.40");
    if (id < 0 || target_id < 0)
        return;
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    kind = actor->runtime_flags[2];
    target = level_object_from(objects, target_id)->actor;
    if (kind != 2)
        return;
    if (target->runtime_flags[2] - 1u >= 2)
        return;
    targeting = actor->target;
    targeting->target_identity = (sint16)(uint16)target_id;
    state = actor->state;
    state->flags |= 0x100000;
}

uint32 NPCFaceDirection(GAME_OBJECT *actor, const VEC4 *dir)
{
    FRAME *frame;
    NPC_STATE *state;
    uint32 heading, turn;
    ACTOR_MOVEMENT *movement;
    uint32 yaw, c, s;
    VEC4 action_dir;
    sint32 forward_x;
    FUNCTION_MARKER(0x8005DC08, "SCUS_942.40");
    state = actor->state;
    forward_x = actor->animation->frame->world.m[0][2];
    frame = actor->animation->frame;
    (void)frame->world.m[1][2];
    heading = ratan2(actor->animation->frame->world.m[2][2], forward_x);
    turn = ratan2((sint32)dir->u[2], (sint32)dir->u[0]) - heading;
    if ((sint32)turn >= 2049)
        turn -= 4096;
    if ((sint32)turn < -2048)
        turn += 4096;
    if ((sint32)((sint32)turn < 0 ? 0 - turn : turn) < 819)
    {
        state->flags &= ~0x1000;
        movement = actor->movement;
        EGSGeometryFIX_VectorGetAngleFromXZPlane((dir ? &dir->xyz : NULL), &movement->rotation.next[0].u[0]);
        yaw = ratan2((sint32)dir->u[0], (sint32)dir->u[2]);
        movement = actor->movement;
        movement->rotation.next[0].u[1] = yaw;
        movement = actor->movement;
        movement->rotation.next[0].u[2] = 0;
        MovementGobjRegisterCharacterMovement(actor, NULL, 5);
        return 1;
    }
    heading += (sint32)turn > 0 ? 819 : 0 - 819u;
    c = rcos((sint32)heading);
    npc_turn_dir.u[0] = c;
    npc_turn_dir.u[1] = 0;
    s = rsin((sint32)heading);
    npc_turn_dir.u[2] = s;
    movement = actor->movement;
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&npc_turn_dir, &movement->rotation.next[0].u[0]);
    yaw = ratan2((sint32)npc_turn_dir.u[0], (sint32)npc_turn_dir.u[2]);
    movement = actor->movement;
    movement->rotation.next[0].u[1] = yaw;
    movement = actor->movement;
    movement->rotation.next[0].u[2] = 0;
    MovementGobjRegisterCharacterMovement(actor, NULL, 5);
    if (!(state->flags & 0x1000))
    {
        action_dir.u[0] = dir->u[0];
        action_dir.u[1] = dir->u[1];
        action_dir.u[2] = dir->u[2];
        action_dir.u[3] = dir->u[3];
        state->action_dir.u[0] = action_dir.u[0];
        state->action_dir.u[1] = action_dir.u[1];
        state->action_dir.u[2] = action_dir.u[2];
        state->action_dir.u[3] = action_dir.u[3];
        state->flags |= 0x1000;
    }
    return 0;
}

sint32 NPCDoDamage(GAME_OBJECT *actor)
{
    LEVEL_DEFINITION_REF definition;
    OBJECT_PARAMETERS *params;
    NPC_STATE *state;
    uint32 z;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 voice;
    sint32 id, hp, capacity, radius, src, draw, effect;
    FUNCTION_MARKER(0x80061410, "SCUS_942.40");
    params = actor->parameters;
    id = actor->identity;
    state = actor->state;
    hp = (sint16)params->health;
    capacity = (sint16)params->capacity;
    if (capacity < 100)
        capacity = 100;
    radius = 64000 * hp / capacity + 640;
    NPCSoundGobj(4, id, NULL, radius);
    if ((sint16)actor->parameters->health > 0)
    {
        if (level_metadata.selected_level - 13u < 2)
        {
            src = (sint16)npc_population.damage_source;
            if (src >= 0 && src < ((sint32)level_metadata.object_count))
                NPCDamaged(actor->identity, src);
        }
        npc_position_cache.actor.u[0] = actor->animation->frame->world.t[0];
        npc_position_cache.actor.u[1] = actor->animation->frame->world.t[1];
        z = actor->animation->frame->world.t[2];
        npc_position_cache.actor.u[1] = 0 - npc_position_cache.actor.u[1];
        npc_position_cache.actor.u[2] = z;
        NPCRecordPlayerSighting(actor);
        NPCSetAwarenessLevel(actor, 2, 1, 0);
        if (state->hit_ticks == 0)
        {
            if ((sint16)actor->parameters->damage != 0)
            {
                id = actor->identity;
                if (id != 666)
                {
                    object = level_object_at(id);
                    definition = level_definition_ref(object->definition_index);
                    if (((sint16)(uint16)level_definition_read_ref(definition).classification) == 92)
                        PickupRemoveUseMsg(id);
                }
                if ((uint32)state->policy >= 41 && !(state->flags & 2))
                    state->policy -= 20;
            }
        }
        if (!(SysSoundIsXAPlaying() & 0xFFu))
        {
            if (state->role == 9)
                NPCPlayRandXA(actor, 4);
            else if (((state->voice_ticks | (uint32)state->role << 16) & 0xFF00FF) == 0x20000)
            {
                if (((sint16)actor->parameters->damage_source) != ((sint32)player_actor_index))
                {
                    if (player_actor->character_animation->flags[0] & 2)
                    {
                        voice = (randPSX() & 1u) ? 338 : 326;
                        SysPlayXA(voice + (((uint16)actor->identity) & 3), actor, 0);
                        state->voice_ticks = 255;
                    }
                }
            }
        }
        if ((uint32)actor->state->role < 3 || state->role - 10u < 2)
        {
            draw = randPSX();
            return SysPlaySong(2, draw % 5 + 37, actor, 0);
        }
        return NPCPlayRandXA(actor, 0);
    }
    if (SysSoundIsXAPlaying() & 0xFF)
    {
        if (state->flags & 2 && state->role == 12)
            return SysStopXA();
        return voice_cancel(state->role);
    }
    if ((uint32)state->role == 3)
        return 3;
    effect = (sint16)actor->parameters->effect;
    if (effect == 18)
    {
        if ((uint32)state->role == 9)
            return 9;
        voice = (randPSX() & 3u) ? 151 : 150;
        return SysPlayXA(voice, actor, 0);
    }
    if (effect == 89)
        return 89;
    return NPCPlayRandXA(actor, 1);
}

sint32 NPCPickHostageTarget(sint32 id, sint32 activate)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor, *link;
    NPC_STATE *state;
    uint32 object_flags, anim_flags, candidate;
    sint32 hostage = -1;
    FUNCTION_MARKER(0x80056D40, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    object = level_object_from(objects, actor->identity);
    if (!(uint8)object->flags)
    {
        object_flags = object->flags & 0x3000;
        if (object_flags != 0x1000 && object_flags != 0x2000)
            return -1;
    }
    anim_flags = actor->character_animation->flags[0];
    npc_selection.aimer = (uint16)id;
    link = actor;
    if (!(anim_flags & 0x100))
        CASRequestAction(id, 43);
    for (;;)
    {
        objects = level_object_table();
        object = level_object_from(objects, link->identity);
        candidate = object->reference_id;
        if ((sint32)candidate < 0)
            break;
        link = level_object_from(objects, candidate)->actor;
        if (!link->state)
            continue;
        if ((sint16)link->parameters->health <= 0)
            continue;
        hostage = candidate;
        break;
    }
    if (hostage >= 0 || !activate)
        return hostage;
    state = actor->state;
    state->flags &= 0xFFFFFFFE;
    state = actor->state;
    candidate = player_actor_index;
    state->flags &= 0xFFFFFFEF;
    state = actor->state;
    state->flags &= 0xFFF7FFFF;
    NPCSetAwarenessLevel(actor, 2, 1, 1);
    NPCRecordPlayerSighting(actor);
    return (sint32)candidate;
}

static sint32 npc_next_target_slot(sint32 slot)
{
    sint32 id = -1;
    while (slot < 6)
    {
        id = npc_movement_slots[(uint32)slot].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = ((uint16)(slot + 1u));
            break;
        }
        ++slot;
    }
    return id;
}

static void npc_target_origin(const ACTOR_MOVEMENT *movement, uint32 pos[4])
{
    pos[0] = movement->translation.cur[0].u[0];
    pos[1] = movement->translation.cur[0].u[1];
    pos[2] = movement->translation.cur[0].u[2];
    pos[3] = movement->translation.cur[0].u[3];
}

sint32 NPCPickNPCTarget(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    TARGET_CONTROL *targeting;
    NPC_STATE *state;
    NPC_STATE *actor_state;
    GAME_OBJECT *other;
    ACTOR_MOVEMENT *movement;
    NPC_STATE *other_state;
    uint32 state_flags;
    uint32 hostile;
    VEC4 pos, candidate_pos;
    uint32 distance, dot;
    sint32 target, candidate, aimer, hit, other_id, player_distance, level, nearest = 0x07FFFFFF;
    sint32 friendly_min = 0x07FFFFFF, hostile_min = 0x07FFFFFF;
    FUNCTION_MARKER(0x80056F8C, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    level = ((sint16)level_metadata.selected_level);
    targeting = actor->target;
    state = actor->state;
    target = targeting->target_identity;
    if (level == 14)
    {
        if ((sint16)actor->parameters->health <= 0)
            return target;
        other = target >= 0 ? level_object_from(objects, target)->actor : NULL;
        if (state->flags & 0x100000)
        {
            if (!other || (sint16)other->parameters->health <= 0 || (other_state = other->state) && !(other_state->flags & 0x200))
            {
                target = -1;
                state->flags &= ~0x100000;
            }
        }
        else
        {
            npc_target_origin(actor->movement, pos.u);
            npc_slot_cursor.next = (uint16)0;
            candidate = npc_next_target_slot(0);
            npc_selection.friendly_count = (uint8)0;
            npc_selection.hostile_count = (uint8)0;
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.xyz, &npc_position_cache.player.xyz, &distance);
            target = -1;
            if ((sint32)distance < 481)
            {
                target = player_actor_index;
                nearest = distance;
            }
            while (candidate >= 0)
            {
                other = level_object_at(candidate)->actor;
                if ((sint16)other->parameters->health > 0)
                {
                    other_state = other->state;
                    if (other_state->flags & 1)
                    {
                        if (other_state->policy & 1)
                            npc_selection.hostile_count = (uint8)(npc_selection.hostile_count + 1);
                        else
                            npc_selection.friendly_count = (uint8)(npc_selection.friendly_count + 1);
                        if (((actor->state->policy ^ 1u) & 1) != ((other->state->policy ^ 1u) & 1))
                        {
                            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.xyz, &other->movement->translation.cur[0].xyz, &distance);
                            if ((sint32)distance < nearest)
                            {
                                target = candidate;
                                nearest = distance;
                            }
                        }
                    }
                }
                candidate = npc_next_target_slot((sint16)npc_slot_cursor.next);
            }
            if (target < 0 && !(player_actor->character_animation->flags[0] & 0x200000))
                target = player_actor_index;
        }
        state->attack_mode = 0;
        return target;
    }
    if (level == 13)
    {
        if (state->role < 3)
        {
            aimer = (sint16)npc_selection.aimer;
            state_flags = state->flags;
            if (!(state_flags & 0x100000))
                return aimer;
            other = level_object_at(target)->actor;
            state->flags = state_flags | 1;
            if (other && (sint16)other->parameters->health > 0)
            {
                if (!other->state || other->state->flags & 0x200)
                {
                    if (target != actor->target->previous_identity || (sint16)actor->target->probability > 0)
                        return target;
                }
            }
            state->flags &= 0xFFEFFFFE;
            state->policy |= 1;
            return -1;
        }
        target = -1;
        if ((sint16)actor->parameters->health <= 0)
            return target;
        movement = actor->movement;
        npc_selection.aimer = actor->identity;
        npc_target_origin(movement, pos.u);
        npc_slot_cursor.next = (uint16)0;
        candidate = npc_next_target_slot(0);
        while (candidate >= 0)
        {
            if (candidate != actor->identity)
            {
                other = level_object_at(candidate)->actor;
                npc_target_origin(other->movement, candidate_pos.u);
                EGSGeometry_GetFuzzyDistancePoint2Point(&pos.xyz, &candidate_pos.xyz, &distance);
                if ((sint16)other->parameters->health != -1)
                {
                    npc_away_dir.u[0] = pos.u[0] - candidate_pos.u[0];
                    npc_away_dir.u[1] = pos.u[1] - candidate_pos.u[1];
                    npc_away_dir.u[2] = pos.u[2] - candidate_pos.u[2];
                    npc_away_dir.u[1] = 0;
                    GTEMath_VectorNormal(&npc_away_dir, &npc_away_dir);
                    dot = npc_away_dir.u[0] * state->action_dir.u[0];
                    dot += npc_away_dir.u[2] * state->action_dir.u[2];
                    if (((sint32)dot < 0 || (sint32)distance < 480) && (sint32)distance < nearest)
                    {
                        target = candidate;
                        nearest = distance;
                    }
                }
            }
            candidate = npc_next_target_slot((sint16)npc_slot_cursor.next);
        }
        state->attack_mode = 0;
        if (target < 0 && state->attack_hold)
            state->attack_hold = 0;
        return target;
    }
    if (state->flags & 0x10)
        return NPCPickHostageTarget(id, 1);
    if ((sint16)actor->parameters->health <= 0)
        return target;
    if (state->policy & 1 && targeting->flags & 2 && target >= 0 && (sint16)level_object_from(objects, target)->actor->parameters->health > 0)
        return target;
    hit = actor->target->hit_identity;
    other = hit >= 0 ? level_object_at(hit)->actor : NULL;
    state->memory_ticks = 100;
    hostile = actor->state->policy & 1;
    if (!hostile)
    {
        if ((sint16)npc_selection.nearest_friendly == id && npc_population.cop_killed)
            return (sint32)player_actor_index;
        hostile = actor->state->policy & 1;
    }
    if (hostile && other)
    {
        other_id = other->identity;
        if (other_id == ((sint32)player_actor_index))
            return other_id;
        if (!(other->state->policy & 1) && other->state->flags & 1)
            return other_id;
    }
    npc_target_origin(actor->movement, pos.u);
    npc_slot_cursor.next = (uint16)0;
    candidate = npc_next_target_slot(0);
    actor_state = actor->state;
    npc_selection.friendly_count = (uint8)0;
    if (actor_state->policy & 1)
    {
        if (((sint16)level_metadata.selected_level) != 3 || (uint16)actor->identity & 1)
        {
            movement = player_actor->movement;
            target = player_actor_index;
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.xyz, &movement->translation.cur[0].xyz, &distance);
            nearest = distance;
        }
        else
            target = -1;
    }
    else
        target = -1;
    while (candidate >= 0)
    {
        other = level_object_at(candidate)->actor;
        if ((sint16)other->parameters->health > 0)
        {
            other_state = other->state;
            if (other_state->flags & 1)
            {
                if (other_state->policy & 1)
                {
                    if ((sint16)other_state->player_distance < hostile_min)
                    {
                        hostile_min = (sint16)other->state->player_distance;
                        npc_selection.nearest_hostile = other->identity;
                    }
                    if (!(actor->state->policy & 1))
                    {
                        EGSGeometry_GetFuzzyDistancePoint2Point(&pos.xyz, &other->movement->translation.cur[0].xyz, &distance);
                        if ((sint32)distance < nearest)
                        {
                            target = candidate;
                            nearest = distance;
                        }
                    }
                }
                else
                {
                    player_distance = (sint16)other->state->player_distance;
                    npc_selection.friendly_count = (uint8)(npc_selection.friendly_count + 1);
                    if (player_distance < friendly_min)
                    {
                        friendly_min = (sint16)other->state->player_distance;
                        npc_selection.nearest_friendly = other->identity;
                    }
                    if (actor->state->policy & 1)
                    {
                        EGSGeometry_GetFuzzyDistancePoint2Point(&pos.xyz, &other->movement->translation.cur[0].xyz, &distance);
                        if ((sint32)distance < nearest)
                        {
                            target = candidate;
                            nearest = distance;
                        }
                    }
                }
            }
        }
        candidate = npc_next_target_slot((sint16)npc_slot_cursor.next);
    }
    if (target >= 0)
        return target;
    if (actor->state->policy & 1 || npc_population.cop_killed)
        return (sint32)player_actor_index;
    npcRequestKneelRelease(actor);
    state->attack_hold = 0;
    state->path_wait = 0;
    if (actor->identity == (sint16)npc_selection.proximity_voice_actor)
    {
        EGSGeometry_GetFuzzyDistancePoint2Point(&pos.xyz, &npc_position_cache.player.xyz, &distance);
        if ((sint32)distance < 640)
        {
            SysPlayXA(68, 0, 1);
            npc_selection.proximity_voice_actor = 0xFFFF;
        }
    }
    return target;
}

intptr NPCPutFireOnNPCShow(sint32 id)
{
    GAME_OBJECT *actor;
    NPC_STATE *state;
    VEC3 pos;
    uint32 idx, active, target_id;
    sint32 hp, actor_id;
    sint16 effect;
    FUNCTION_MARKER(0x8005898C, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    hp = (sint16)actor->parameters->health;
    if (hp <= 0)
        return hp;
    if ((uint32)id != player_actor_index)
    {
        active = actor->state->flags & 512;
        if (!active)
            return (sint32)active;
    }
    for (idx = 0; idx < 4; ++idx)
    {
        pos.u[0] = (actor->animation)->parts[npc_fire_parts[idx][0]]->world.t[0];
        pos.u[1] = (actor->animation)->parts[npc_fire_parts[idx][0]]->world.t[1];
        pos.u[1] = 0 - pos.u[1];
        pos.u[2] = (actor->animation)->parts[npc_fire_parts[idx][0]]->world.t[2];
        effect = (sint16)((uint16)actor->identity | idx << 12);
        ParticleNPCFireShow(effect, &pos, (idx & 1) ? 1024 : 512);
    }
    state = actor->state;
    target_id = 0;
    if (state)
    {
        state->flags |= 4;
        actor_id = actor->identity;
        target_id = (uint32)((sint16)weapon_taser.target_identity);
        if ((uint32)actor_id != target_id)
            return CASRequestAction(actor_id, 80);
    }
    return (sint32)target_id;
}

uint32 NPCPutFireOnNPCMove(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 idx;
    uint32 last_idx;
    FRAME *frame;
    uint32 axis;
    uint32 sample;
    VEC4 pos;
    uint32 missing = 0, reply;
    sint16 effect;
    FUNCTION_MARKER(0x80058BC0, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    state = actor->state;
    if (state)
    {
        if (!(state->flags & 4))
            NPCPutFireOnNPCShow(id);
        if (!player_burning_phase && fire_active((sint16)id))
        {
            if ((sint16)actor->state->player_distance < 128)
                SysPostMessage(13, 4, 666, (sint32)player_actor_index, 0, 0, 0, 0);
        }
        if ((sint16)actor->parameters->health != -1)
        {
            state = actor->state;
            state->memory_ticks = 100;
        }
        last_idx = scene_update_clock + id & 3;
        idx = last_idx;
    }
    else
    {
        idx = 0;
        last_idx = 3;
    }
    while ((sint32)idx <= (sint32)last_idx)
    {
        for (axis = 0; axis < 3; ++axis)
        {
            sample = randPSX() & 3;
            frame = (actor->animation)->parts[npc_fire_parts[idx][sample]];
            pos.u[axis] = frame->world.t[axis];
        }
        effect = (sint16)(id | idx << 12);
        pos.u[1] = 0 - pos.u[1];
        pos.u[3] = 0;
        missing = ParticleNPCFireMove(effect, &pos);
        if ((sint16)actor->parameters->health == -1 || (uint32)id == player_actor_index && player_burning_phase == 2)
            ParticleNPCFireFade(effect);
        idx += 1;
    }
    reply = 1;
    if (missing)
    {
        state = actor->state;
        if (state)
        {
            reply = state->flags & 0xFFFFFFFD;
            state->flags = reply;
        }
    }
    return reply;
}

uint32 NPCHazmatStop(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 flags;
    FUNCTION_MARKER(0x800669B4, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    flags = actor->runtime_flags[3] & 0xFE | 8;
    actor->runtime_flags[3] = flags;
    return flags;
}

static sint32 NPCFindGobjIDForGenerator(void)
{
    sint16 base, slot;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 id;
    uint32 attempt;
    FUNCTION_MARKER(0x8005EE00, "SCUS_942.40");
    base = (sint16)npc_population.spawn_base;
    objects = level_object_table();
    for (attempt = 0; attempt < NPC_GENERATOR_SLOT_COUNT; ++attempt)
    {
        slot = (sint16)(npc_population.spawn_slot + 1u);
        npc_population.spawn_slot = slot;
        if (slot >= NPC_GENERATOR_SLOT_COUNT)
            npc_population.spawn_slot = 0;
        id = (uint32)base + (uint32)((sint16)npc_population.spawn_slot);
        actor = level_object_from(objects, id)->actor;
        if ((actor->state->flags & 0x200) == 0)
            return actor->identity;
    }
    return -1;
}

static sint32 NPCFindGeneratorPath(sint32 idx)
{
    const LEVEL_TERRAIN_GENERATOR *generator;
    NPC_PATH_POINT *node;
    LEVEL_OBJECT_DESCRIPTOR *object;
    LEVEL_OBJECT_TABLE objects;
    sint32 count, excluded = -1, candidate, draw, start;
    VEC3 pos;
    uint32 distance;
    sint32 base;
    sint32 offset, slot;
    FUNCTION_MARKER(0x8005EEA4, "SCUS_942.40");
    generator = level_terrain_generator(idx);
    count = generator->path_count;
    for (offset = 0; offset < count; ++offset)
    {
        node = generator->paths[(uint32)offset];
        if (node->selector[0] <= 0 && node->selector[1] <= 0 && node->selector[2] <= 0)
        {
            pos.u[0] = node->position[0];
            pos.u[1] = node->position[1];
            pos.u[2] = node->position[2];
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &npc_position_cache.player.xyz, &distance);
            if ((sint32)distance >= 2241)
                return -1;
            excluded = offset;
        }
    }
    draw = randPSX();
    if (count == 0)
        arithmetic_fault(0x8005EEA4, 0x8005EF8C);
    start = draw % count;
    base = (sint16)npc_population.spawn_base;
    objects = level_object_table();
    for (offset = 0; offset < count; ++offset)
    {
        candidate = offset + start;
        if (candidate >= count)
            candidate -= count;
        if (candidate == excluded)
            continue;
        node = generator->paths[(uint32)candidate];
        for (slot = 0; slot < 5; ++slot)
        {
            object = level_object_from(objects, base + (uint32)slot);
            if ((sint16)object->actor->parameters->health > 0 && object->path == (uint8 *)node)
                candidate = -1;
        }
        if (candidate >= 0)
            return candidate;
    }
    return -1;
}

static sint32 NPCCreateGenerator(const LEVEL_TERRAIN_GENERATOR *generator, sint32 id, sint32 path_idx, sint32 model_idx)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    NPC_PATH_POINT *node;
    uint32 type_idx;
    uint32 kind;
    uint32 settings;
    NPC_STATE *state;
    OBJECT_PARAMETERS *params;
    ANIMATION *anim;
    uint32 level;
    ANIMATION_RESOURCE *res;
    uint16 spawn_kind;
    sint32 fixed_health = 0;
    FUNCTION_MARKER(0x8005F204, "SCUS_942.40");
    XASSERT((uint32)path_idx < generator->path_count && (uint32)model_idx < generator->model_count);
    if ((uint32)path_idx >= generator->path_count || (uint32)model_idx >= generator->model_count)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: generator selection outside member lists\n"));
        abort();
    }
    object = level_object_at(id);
    node = generator->paths[(uint32)path_idx];
    actor = object->actor;
    type_idx = generator->model_indices[(uint32)model_idx];
    object->setting = 99;
    object->path = (uint8 *)node;
    object->definition_index = type_idx;
    spawn_kind = 9;
    if (((sint16)level_metadata.selected_level) == 14)
        spawn_kind = (randPSX() & 1u) ? 8 : 6;
    settings = generator->actor_settings;
    kind = settings & 0x1F;
    if (kind == 1)
    {
        if (level_metadata.selected_level - 14u < 2 && npc_selection.friendly_count >= 3 || ((sint16)level_metadata.selected_level) == 0 && npc_selection.friendly_count >= 2)
            return 0;
        if (((sint16)level_metadata.selected_level) == 15)
            spawn_kind = 16;
        level_object_at(id)->setting = 0;
        settings = generator->actor_settings & 0xFFE0 | spawn_kind;
    }
    else if (kind == 15)
    {
        if (level_metadata.selected_level - 14u < 2 && npc_selection.hostile_count >= 3 || ((sint16)level_metadata.selected_level) == 0 && npc_selection.hostile_count >= 3)
            return 0;
        level_object_at(id)->setting = 1;
        level = (uint32)((sint16)level_metadata.selected_level);
        if (level == 3)
            spawn_kind = 4;
        else
        {
            if (level == 0)
                spawn_kind = 2;
            level = (uint32)((sint16)level_metadata.selected_level);
        }
        if (level == 15)
            spawn_kind = 10;
        settings = generator->actor_settings & 0xFFE0 | spawn_kind;
    }
    else if (kind == 3)
    {
        fixed_health = 1;
        settings &= 0xFFE0;
    }
    level_object_at(id)->flags = settings & 0x7FFF;
    LEVEL_DEFINITION_TABLE defs = level_definition_table();
    anim = actor->animation;
    res = level_definition_read_from(defs, type_idx).model[0].res;
    animation_master_link(anim, res, 0);
    params = actor->parameters;
    params->capacity = npc_spawn_health[((uint32)((sint16)level_metadata.selected_level))];
    params->health = params->capacity;
    NPCGobjInit(actor);
    if (fixed_health)
    {
        params = actor->parameters;
        params->capacity = 500;
        params->health = 500;
        state = actor->state;
        state->flags |= 2;
    }
    state = actor->state;
    state->flags |= 0x20;
    actor->runtime_flags[3] &= 0xFD;
    GSActivateGameObject(actor);
    return 1;
}

sint32 NPCGenerate(sint32 idx)
{
    LEVEL_TERRAIN_GENERATOR *generator;
    NPC_PATH_POINT *const *nodes;
    NPC_PATH_POINT *node;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 tick, slot;
    const LEVEL_SETTINGS *settings;
    sint32 id, node_idx, draw, model_idx;
    sint32 unrestricted;
    uint32 models, distance;
    sint16 base;
    uint8 active;
    uint16 spawned;
    FUNCTION_MARKER(0x8005F58C, "SCUS_942.40");
    unrestricted = scene_update_clock < 100;
    generator = level_terrain_generator(idx);
    settings = &level_settings;
    if (npc_population.active_count >= settings->npc_limit)
    {
        NPCRemoveDead();
        return 0;
    }
    id = NPCFindGobjIDForGenerator();
    if (id < 0)
        return 0;
    actor = level_object_at(id)->actor;
    node_idx = NPCFindGeneratorPath(idx);
    if (node_idx < 0)
        return 0;
    nodes = generator->paths;
    node = nodes[(uint32)node_idx];
    if (((sint16)level_metadata.selected_level) == 9)
    {
        unrestricted = 1;
        node->position[1] = (sint16)(uint16)chopper_generator_height();
    }
    npc_spawn_pos.v[0] = node->position[0];
    npc_spawn_pos.v[1] = node->position[1];
    npc_spawn_pos.v[2] = node->position[2];
    EGSGeometry_GetFuzzyDistancePoint2Point(&npc_spawn_pos, &npc_position_cache.player.xyz, &distance);
    if (!unrestricted && distance - 961 >= 0x1B7F)
        return 0;
    view_project_point(&npc_spawn_pos, game_camera.view, &npc_spawn_proj);
    if (!unrestricted && (sint32)distance < 1601 && npc_spawn_proj.v[2] > 0 && npc_spawn_proj.v[0] + 200u < 0x311)
        return 0;
    draw = randPSX();
    models = generator->model_count;
    if (models == 0)
        arithmetic_fault(0x8005F58C, 0x8005F748);
    model_idx = draw % (sint32)models;
    if (!NPCCreateGenerator(generator, id, node_idx, model_idx))
        return 0;
    state = actor->state;
    tick = scene_update_clock;
    state->player_distance = (uint16)distance;
    base = (sint16)npc_population.spawn_base;
    active = npc_population.active_count;
    spawned = actor->identity;
    npc_population.count_clock = tick;
    npc_population.recent_clock = tick;
    npc_population.active_count = (uint8)(active + 1);
    slot = id - (uint32)base;
    npc_population.recent_id = spawned;
    npc_spawns[slot].generator_idx = (uint8)idx;
    npc_spawns[slot].path_idx = (uint8)node_idx;
    npc_spawns[slot].model_idx = (uint8)model_idx;
    return 1;
}

sint32 NPCDisableGenerator(sint32 idx)
{
    LEVEL_TERRAIN_GENERATOR *generator;
    uint32 flags, reply;
    sint32 enabled;
    FUNCTION_MARKER(0x8005FCD0, "SCUS_942.40");
    generator = level_terrain_generator(idx);
    enabled = level_generator_state.enabled_count;
    flags = generator->flags & 0xBFFF;
    generator->flags = (uint16)flags;
    reply = flags;
    if (enabled > 0)
    {
        level_generator_state.enabled_count = enabled - 1u;
        reply = level_generator_state.enabled_count;
    }
    return (sint32)reply;
}

sint32 NPCEnableGenerator(sint32 idx)
{
    LEVEL_TERRAIN_GENERATOR *generator;
    uint32 flags, enabled;
    FUNCTION_MARKER(0x8005FD04, "SCUS_942.40");
    generator = level_terrain_generator(idx);
    flags = generator->flags & 0x7ff;
    if (generator->flags & 0x4000)
        return (sint32)flags;
    flags = generator->flags & 0xc7ff;
    if (generator->flags & 0x7ff)
    {
        enabled = level_generator_state.enabled_count;
        flags |= 0x4000;
        generator->flags = (uint16)flags;
        level_generator_state.enabled_count = enabled + 1;
    }
    return (sint32)flags;
}

sint32 NPCTryToDeactivate(sint32 force, sint32 fallback)
{
    LEVEL_DEFINITION_REF definition;
    uint32 tick;
    LEVEL_OBJECT_TABLE objects;
    uint32 type_idx;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    GAME_OBJECT *sel = NULL;
    uint32 best = 0, slot, cursor, score, selected_id, state_flags, runtime_flags;
    sint32 protected_id, id = -1, kind, parent_id, actor_id, script_id;
    FUNCTION_MARKER(0x8005FD4C, "SCUS_942.40");
    tick = scene_update_clock;
    protected_id = player_actor->target->target_identity;
    if (tick - npc_population.deactivation_clock < 6)
        return 1;
    if ((sint16)npc_population.recent_id >= 0)
    {
        if (tick - npc_population.recent_clock < 21)
            return 1;
    }
    npc_slot_cursor.next = (uint16)0;
    for (slot = 0; slot < 6; ++slot)
    {
        id = npc_movement_slots[slot].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)(slot + 1);
            break;
        }
    }
    while (id >= 0)
    {
        kind = 666;
        if (id != 666)
        {
            objects = level_object_table();
            type_idx = level_object_from(objects, id)->definition_index;
            definition = level_definition_ref(type_idx);
            kind = ((sint16)(uint16)level_definition_read_ref(definition).classification);
        }
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        state = actor->state;
        if (kind == 101 || kind == 92 || kind == 3)
            goto next_candidate;
        actor_id = actor->identity;
        parent_id = level_object_from(objects, actor_id)->reference_id;
        if (parent_id != -1 && parent_id != 666)
        {
            type_idx = level_object_from(objects, parent_id)->definition_index;
            definition = level_definition_ref(type_idx);
            if (((sint16)(uint16)level_definition_read_ref(definition).classification) == 28)
                goto next_candidate;
        }
        if (actor->runtime_flags[3] & 1)
            goto next_candidate;
        if (id == npc_population.scripted[0])
            goto next_candidate;
        if (id == npc_population.scripted[1])
            goto next_candidate;
        if (force == 0 && !(state->flags & 0x20))
        {
            if ((sint16)actor->parameters->health != -1 || actor->runtime_flags[2] == 8 || actor->animation->flags[0] & 0x40)
            {
                if (EGSDisplayHMDInActiveSector(actor->animation) & 0xFF)
                    goto next_candidate;
            }
        }
        if (id == protected_id)
            goto next_candidate;
        score = (uint32)(sint16)state->player_distance;
        if (state->flags & 0x20)
            score += 100;
        if (!(EGSDisplayHMDInActiveSector(actor->animation) & 0xFFu))
            score += 1000000;
        else
        {
            if (actor->runtime_flags[2] != 8 && !(actor->animation->flags[0] & 0x40))
                score += 100000;
            if ((sint16)actor->parameters->health == -1)
                score += 10000;
            if (!(state->flags & 0x100))
                score += 1000;
        }
        if ((sint32)best < (sint32)score)
        {
            best = score;
            sel = actor;
        }
    next_candidate:
        cursor = (uint32)(sint16)npc_slot_cursor.next;
        id = -1;
        if ((sint32)cursor < 6)
        {
            do
            {
                id = npc_movement_slots[cursor].identity;
                if (id >= 0)
                {
                    npc_slot_cursor.next = (uint16)(cursor + 1);
                    break;
                }
                ++cursor;
            } while ((sint32)cursor < 6);
        }
    }
    if (sel != NULL)
    {
        state = sel->state;
        state->attack_hold = 0;
        if (sel->state->flags & 0x20)
        {
            if (NPCDeactivateGenerated(sel) == 0)
                return 0;
        }
        else
            sel->runtime_flags[3] |= 2;
        selected_id = (uint16)sel->identity;
        tick = scene_update_clock;
        npc_population.fallback_id = fallback;
        npc_population.deferred_id = selected_id;
        npc_population.deactivation_clock = tick;
        return (sint32)selected_id;
    }
    kind = 666;
    if (fallback != 666)
    {
        objects = level_object_table();
        type_idx = level_object_from(objects, fallback)->definition_index;
        definition = level_definition_ref(type_idx);
        kind = ((sint16)(uint16)level_definition_read_ref(definition).classification);
    }
    objects = level_object_table();
    actor = level_object_from(objects, fallback)->actor;
    if (kind == 101)
        return 92;
    if (kind == 92 || kind == 3)
        return 3;
    actor_id = actor->identity;
    parent_id = level_object_from(objects, actor_id)->reference_id;
    if (parent_id != -1 && parent_id != 666)
    {
        type_idx = level_object_from(objects, parent_id)->definition_index;
        definition = level_definition_ref(type_idx);
        if (((sint16)(uint16)level_definition_read_ref(definition).classification) == 28)
            return 1;
    }
    state_flags = actor->state->flags & 8;
    if (state_flags != 0)
        return (sint32)state_flags;
    runtime_flags = actor->runtime_flags[3] & 1;
    if (runtime_flags != 0)
        return (sint32)runtime_flags;
    script_id = npc_population.scripted[0];
    if (fallback == script_id)
        return script_id;
    runtime_flags = actor->runtime_flags[3] | 2;
    if (fallback != npc_population.scripted[1])
        actor->runtime_flags[3] = runtime_flags;
    return (sint32)runtime_flags;
}

uint32 NPCHazmatStart(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 flags;
    CAMERA *camera;
    FUNCTION_MARKER(0x80066934, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    actor->runtime_flags[3] &= 0xFD;
    camera = &game_camera;
    (void)camera->view;
    GSActivateGameObject(actor);
    flags = actor->runtime_flags[3] | 1;
    actor->runtime_flags[3] = flags;
    return flags;
}

static void destroy(sint32 id, sint32 target_id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x800669F4, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    NPCHazmatStop(id);
    if (((sint16)actor->parameters->health) > 0)
        DamageDestroyImmediately((sint16)id, target_id);
}

static uint32 NPCPutFireOnNPCHide(sint32 id)
{
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 idx, flags;
    FUNCTION_MARKER(0x80058B28, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    for (idx = 0; idx < 4; ++idx)
    {
        ParticleNPCFireHide(((sint16)((uint16)actor->identity | idx << 12)));
    }
    state = actor->state;
    flags = 0;
    if (state)
    {
        flags = state->flags & 0xFFFFFFFB;
        state->flags = flags;
    }
    return flags;
}

sint32 NPCSetChaseStopFlag(sint32 id, sint32 enabled)
{
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 flags;
    FUNCTION_MARKER(0x8005AB10, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    state = actor->state;
    flags = state->flags;
    flags = enabled ? flags | 0x80000 : flags & 0xFFF7FFFF;
    state->flags = flags;
    state->attack_mode = 0;
    if (enabled)
        NPCStand(actor);
    else
    {
        state->attack_hold = 0;
        npc_release_kneel(actor);
    }
    return NPCSetAwarenessLevel(actor, 2, 1, 0);
}

uint32 NPCSwitch(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 target_id;
    GAME_OBJECT *target;
    uint32 target_flags, reply;
    ACTOR_MOVEMENT *movement;
    NPC_STATE *state;
    sint32 id, yaw;
    FUNCTION_MARKER(0x8005B4F4, "SCUS_942.40");
    id = actor->identity;
    objects = level_object_table();
    target_id = level_object_from(objects, id)->reference_id;
    target = level_object_from(objects, target_id)->actor;
    if (!target)
        return 0;
    target_flags = target->flags[1] & 0x80;
    if (target_flags)
        return target_flags;
    movement = actor->movement;
    state = actor->state;
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&state->action_dir.xyz, &movement->rotation.next[0].u[0]);
    state = actor->state;
    yaw = ratan2(((sint32)state->action_dir.u[0]), ((sint32)state->action_dir.u[2]));
    actor->movement->rotation.next[0].u[1] = yaw;
    actor->movement->rotation.next[0].u[2] = 0;
    CASRequestAction(actor->identity, 47);
    SysPostMessage(20, 3, actor->identity, (sint32)target_id, 0, 0, 0, 0);
    reply = 13;
    if (((sint16)level_metadata.selected_level) == 13)
    {
        state = actor->state;
        reply = 0xFFFFFFFE;
        if (state->flags & 1)
        {
            state->flags &= 0xFFFFFFFE;
            state = actor->state;
            reply = 9;
            state->policy = 9;
        }
    }
    return reply;
}

uintptr NPCOpenDoor(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 door_id;
    GAME_OBJECT *door;
    uint32 door_flags;
    ACTOR_MOVEMENT *movement;
    NPC_STATE *state;
    sint32 id, yaw;
    FUNCTION_MARKER(0x8005B640, "SCUS_942.40");
    id = actor->identity;
    objects = level_object_table();
    door_id = level_object_from(objects, id)->reference_id;
    door = level_object_from(objects, door_id)->actor;
    if (!door)
        return 0;
    door_flags = door->flags[0] & 0x20;
    if (door_flags)
        return door_flags;
    movement = actor->movement;
    state = actor->state;
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&state->action_dir.xyz, &movement->rotation.next[0].u[0]);
    state = actor->state;
    yaw = ratan2(((sint32)state->action_dir.u[0]), ((sint32)state->action_dir.u[2]));
    actor->movement->rotation.next[0].u[1] = yaw;
    actor->movement->rotation.next[0].u[2] = 0;
    return CASRequestAction(actor->identity, 48);
}

uint32 NPCOpenDoorMessage(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 door_id;
    GAME_OBJECT *door;
    uint32 door_flags;
    sint32 id;
    FUNCTION_MARKER(0x8005B718, "SCUS_942.40");
    id = actor->identity;
    objects = level_object_table();
    door_id = level_object_from(objects, id)->reference_id;
    door = level_object_from(objects, door_id)->actor;
    if (!door)
        return 0;
    door_flags = door->flags[0] & 0x20;
    if (door_flags)
        return door_flags;
    return SysPostMessage(24, 3, id, (sint32)door_id, 0, 0, 0, 0);
}

sint32 NPCStand(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    sint32 reply;
    FUNCTION_MARKER(0x8005B484, "SCUS_942.40");
    state = actor->state;
    reply = npcRequestKneel(actor);
    if (!reply)
        state->action_ticks = 0;
    return reply;
}

sint32 npc_release_kneel(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    sint32 reply;
    FUNCTION_MARKER(0x8005B4BC, "SCUS_942.40");
    state = actor->state;
    reply = npcRequestKneelRelease(actor);
    if (!reply)
        state->action_ticks = 0;
    return reply;
}

static sint32 NPCGetCamera(sint32 id)
{
    sint32 camera;
    FUNCTION_MARKER(0x80066EFC, "SCUS_942.40");
    camera = ObjectInvisibleMatchToRefID((sint16)id, 119);
    if (id == camera)
        return -1;
    return camera;
}

uint32 NPCShootHostage(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 flags;
    FUNCTION_MARKER(0x80056F0C, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    state = actor->state;
    state->flags |= 1;
    NPCSetAwarenessLevel(actor, 2, 1, 0);
    state = actor->state;
    flags = state->flags & 0xFFFF7FFF;
    state->flags = flags;
    return flags;
}

sint32 NPCDamagedByPC(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 type_idx, cooldown;
    sint32 kind, voice;
    FUNCTION_MARKER(0x80066D74, "SCUS_942.40");
    objects = level_object_table();
    object = level_object_from(objects, id);
    actor = object->actor;
    if (((sint16)level_metadata.selected_level) == 14)
        return NPCSetAwarenessLevel(actor, 2, 0, 1);
    if (!(actor->state->flags & 1))
        return NPCSetAwarenessLevel(actor, 2, 0, 1);
    kind = 666;
    if (id != 666)
    {
        type_idx = object->definition_index;
        kind = ((sint16)(uint16)level_definition_read(type_idx).classification);
    }
    if (kind != 53)
    {
        return NPCSetAwarenessLevel(actor, 2, 0, 1);
    }
    if ((sint16)actor->parameters->health <= 0)
        npc_population.cop_killed = 1;
    else if (!(SysSoundIsXAPlaying() & 0xFF))
    {
        state = actor->state;
        if (state->role != 5)
        {
            voice = (randPSX() & 1) ? 346 : 342;
            voice += (uint16)actor->identity & 3;
            SysPlayXA(voice, actor, 0);
            cooldown = randPSX() & 0x3F;
            state = actor->state;
            state->voice_ticks = cooldown - 128;
        }
    }
    return NPCSetAwarenessLevel(actor, 2, 0, 1);
}

sint32 NPCActivationOK(sint32 id)
{
    LEVEL_DEFINITION_TABLE defs;
    LEVEL_OBJECT_TABLE objects;
    uint8 *graph;
    GAME_OBJECT *actor;
    uint32 behavior, tick, type_idx;
    const LEVEL_SETTINGS *settings;
    sint32 recent, kind;
    uint32 force = 0;
    sint32 allowed = 1;
    FUNCTION_MARKER(0x80060500, "SCUS_942.40");
    /* sf-actor-admission-required-lookup repair */
    if (!LevelGetPathInfo(id, &behavior, &graph))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: 80060500: actor lookup failed for %d\n", id));
        abort();
    }
    if (!graph)
    {
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        actor->runtime_flags[3] |= 2;
        return 0;
    }
    if (npc_population.activation_suppressed)
        return 0;
    recent = (sint16)npc_population.recent_id;
    if (recent >= 0)
    {
        if (scene_update_clock - npc_population.recent_clock < 20)
        {
            if (recent != id)
                return 0;
            npc_population.recent_id = 0xFFFF;
            goto publish;
        }
    }
    if (npc_population.level_alert && ((sint16)level_metadata.selected_level) == 7)
    {
        allowed = 0;
        if (id != npc_population.scripted[0])
            return 0;
        settings = &level_settings;
        if (npc_population.active_count < settings->npc_limit)
            allowed = 1;
        else if ((sint16)npc_population.deferred_id < 0)
            NPCTryToDeactivate(0, id);
        goto publish;
    }
    settings = &level_settings;
    if (npc_population.active_count < settings->npc_limit)
        goto publish;
    if ((sint16)npc_population.deferred_id < 0)
    {
        if (level_metadata.selected_level - 11u < 2 || (sint16)level_metadata.selected_level == 13)
        {
            kind = 666;
            if (id != 666)
            {
                objects = level_object_table();
                type_idx = level_object_from(objects, id)->definition_index;
                defs = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
            }
            if (kind == 101 || kind == 92)
                force = 1;
        }
        NPCTryToDeactivate(force, id);
    }
    allowed = 0;
publish:
    if (allowed)
    {
        tick = scene_update_clock;
        npc_population.active_count += 1;
        npc_population.count_clock = tick;
    }
    return allowed;
}

void NPCInitHostageTaker(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    VEC4 position;
    OBJECT_PARAMETERS *params;
    uint32 parent_id, actor_id;
    FUNCTION_MARKER(0x80056994, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    state = actor->state;
    if ((state->flags & 0x80000) != 0)
    {
        state->flags &= 0xFFFFFFEF;
        state = actor->state;
        state->flags &= 0xFFF7FFFF;
        actor_id = actor->identity;
        MovementGobjGetPosition(actor, &position);
        NPCSound(5, &position.xyz, 32000, (sint32)actor_id);
    }
    else
    {
        state->flags |= 0x10;
        state = actor->state;
        state->flags |= 0x80000;
        actor->runtime_flags[1] = 100;
    }
    actor->state->policy = 99;
    actor_id = actor->identity;
    objects = level_object_table();
    npc_target_request(actor, (sint16)(uint16)level_object_from(objects, actor_id)->reference_id);
    for (;;)
    {
        actor_id = actor->identity;
        objects = level_object_table();
        parent_id = level_object_from(objects, actor_id)->reference_id;
        if ((sint32)parent_id < 0)
            return;
        actor = level_object_from(objects, parent_id)->actor;
        state = actor->state;
        if (state == NULL)
            return;
        if ((sint16)actor->parameters->health <= 0)
            continue;
        state->flags = (state->flags & 0x80000) != 0 ? state->flags & 0xFFF7FFFF : state->flags | 0x80000;
        state = actor->state;
        if ((state->flags & 0x80000) != 0)
        {
            state->flags |= 0x400000;
            params = actor->parameters;
            actor->runtime_flags[1] = 1;
            params->capacity = 50;
            params->health = 50;
        }
        else
        {
            state->flags &= 0xFFBFFFFF;
            CASRequestAction(actor->identity, 87);
            actor->runtime_flags[1] = actor->state->role == 4 ? 80 : 0;
            actor->runtime_flags[3] |= 8;
        }
        state = actor->state;
        state->policy &= 0xFE;
        actor->state->awareness = 0;
        actor->state->path_wait = 0;
        state = actor->state;
        state->flags |= 8;
        state = actor->state;
        state->flags |= 0x8000;
    }
}

uint32 NPCRemoveDead(void)
{
    GAME_OBJECT *sel = NULL, *actor;
    NPC_STATE *state;
    uint32 reply, runtime_flags;
    LEVEL_OBJECT_TABLE objects = {0};
    sint32 slot = 0, id = -1, best = 0, score;
    FUNCTION_MARKER(0x80060334, "SCUS_942.40");
    npc_slot_cursor.next = (uint16)0;
    do
    {
        id = npc_movement_slots[(uint32)slot].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)(slot + 1);
            break;
        }
        ++slot;
    } while (slot < 6);
    reply = (uint32)id << 2;
    if (id >= 0)
    {
        objects = level_object_table();
        do
        {
            actor = level_object_from(objects, id)->actor;
            if ((sint16)actor->parameters->health == -1 && actor->runtime_flags[2] != 8 && !(actor->animation->flags[0] & 64) && id != player_actor->target->target_identity)
            {
                state = actor->state;
                score = (sint16)state->player_distance;
                if (state->flags & 32)
                    score += 100;
                if (best < score)
                {
                    best = score;
                    sel = actor;
                }
            }
            slot = (sint16)npc_slot_cursor.next;
            id = -1;
            while (slot < 6)
            {
                id = npc_movement_slots[(uint32)slot].identity;
                if (id >= 0)
                {
                    npc_slot_cursor.next = (uint16)(slot + 1);
                    break;
                }
                ++slot;
            }
            reply = (uint32)id << 2;
        } while (id >= 0);
    }
    if (sel)
    {
        sel->state->attack_hold = 0;
        if (sel->state->flags & 32)
            return NPCDeactivateGenerated(sel);
        runtime_flags = sel->runtime_flags[3] | 2;
        sel->runtime_flags[3] = runtime_flags;
        reply = runtime_flags;
    }
    return reply;
}

sint32 NPCPickAimer(sint32 id, sint32 angle)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 profile_offset, weapon_flags, flags;
    sint32 aimer, actor_id, limit = 1024;
    FUNCTION_MARKER(0x80061F78, "SCUS_942.40");
    if (((sint16)level_metadata.selected_level) == 4)
        return (sint32)((uint32)id << 2);
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    state = actor->state;
    if (state->flags & 0x10)
        goto publish_actor;
    aimer = (sint16)npc_selection.aimer;
    if (aimer >= 0)
        goto existing_selection;
    if (actor->character_animation->flags[0] & 2 && npc_population.player_target_count != 1 || (sint16)actor->parameters->health <= 0 || state->awareness != 2)
    {
        aimer = (sint16)npc_selection.aimer;
        goto existing_selection;
    }
    actor_id = actor->identity;
    if ((uint32)actor_id != player_actor_index)
    {
        object = level_object_from(objects, actor_id);
        if (!(uint8)object->flags)
        {
            weapon_flags = object->flags & 0x3000;
            if (weapon_flags != 0x1000 && weapon_flags != 0x2000)
                goto angle_flags;
        }
    }
    else if (!player_weapon_kind)
        goto angle_flags;
    if (id != 666)
    {
        uint32 type_idx = level_object_at(id)->definition_index;
        if (((sint16)(uint16)level_definition_read(type_idx).classification) == 76)
            goto angle_flags;
    }
publish_actor:
    npc_selection.aimer = id;
    goto angle_flags;
existing_selection:
    if (id == aimer)
    {
        if (angle < 819 && actor->character_animation->flags[0] & 2)
        {
            limit = 8192;
            if (npc_population.player_target_count < 2)
                goto angle_flags;
            npc_selection.aimer = 0xFFFF;
        }
        limit = 8192;
    }
angle_flags:;
    object = level_object_at(actor->identity);
    profile_offset = (uint32)(uint8)object->flags << 5;
    if (!profile_offset)
    {
        weapon_flags = object->flags & 0x3000;
        profile_offset = weapon_flags == 0x1000 ? 608 : (weapon_flags == 0x2000 ? 640 : 0);
    }
    if ((weapon_profile(profile_offset >> 5)->flags >> 3 & 7) == 2)
        limit = 819;
    flags = state->flags;
    flags = angle > limit ? flags & 0xFFFFDFFF : flags | 0x2000;
    state->flags = flags;
    return (sint32)flags;
}

static sint32 NPCSoundFromPC(sint32 radius)
{
    GAME_OBJECT *actor;
    NPC_STATE *state;
    sint32 slot = 0, id = -1;
    FUNCTION_MARKER(0x80057DD4, "SCUS_942.40");
    if (radius > 35000)
        radius = 35000;
    npc_slot_cursor.next = (uint16)0;
    while (slot < 6)
    {
        id = npc_movement_slots[(uint32)slot].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
            break;
        }
        ++slot;
    }
    while (id >= 0)
    {
        actor = level_object_at(id)->actor;
        state = actor->state;
        if (state && (sint16)state->sound_radius < radius && (sint16)state->player_distance < radius)
        {
            state->sound_radius = (uint16)radius;
        }
        slot = (sint16)npc_slot_cursor.next;
        id = -1;
        while (slot < 6)
        {
            id = npc_movement_slots[(uint32)slot].identity;
            if (id >= 0)
            {
                npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
                break;
            }
            ++slot;
        }
    }
    return (sint32)(4u * id);
}

sint32 NPCRegPCSound(uint32 id)
{
    sint32 actor_id = (sint16)id, player_id, phase;
    FUNCTION_MARKER(0x80057FEC, "SCUS_942.40");
    player_id = player_actor_index;
    if (actor_id != player_id)
        return player_id;
    phase = scene_update_clock & 7;
    if (phase)
        return phase;
    if (player_actor->character_animation->mode.kind == 2)
        return 2;
    return NPCSoundFromPC(480);
}

void NPCSetShooting(uint32 enabled)
{
    FUNCTION_MARKER(0x8005A67C, "SCUS_942.40");
    npc_shooting_enabled = enabled;
}

uint32 NPCDebugGetNoDamageFlag(void)
{
    FUNCTION_MARKER(0x8005A688, "SCUS_942.40");
    return npc_shooting_enabled == 0;
}

const NPC_IDENTITY_CALLBACK *NPCCombatModeCallback(const NPC_IDENTITY_CALLBACK *callback)
{
    const NPC_IDENTITY_CALLBACK *prev;
    FUNCTION_MARKER(0x80066F40, "SCUS_942.40");
    prev = npc_callbacks.combat;
    npc_callbacks.combat = callback;
    return prev;
}

const NPC_IDENTITY_CALLBACK *npc_on_deactivated(const NPC_IDENTITY_CALLBACK *callback)
{
    const NPC_IDENTITY_CALLBACK *prev;
    FUNCTION_MARKER(0x80066F50, "SCUS_942.40");
    prev = npc_callbacks.deactivated;
    npc_callbacks.deactivated = callback;
    return prev;
}

static const NPC_IDENTITY_CALLBACK *npc_on_range(const NPC_IDENTITY_CALLBACK *callback)
{
    const NPC_IDENTITY_CALLBACK *prev;
    FUNCTION_MARKER(0x80066F60, "SCUS_942.40");
    prev = npc_callbacks.range_entered;
    npc_callbacks.range_entered = callback;
    return prev;
}

static const NPC_IDENTITY_CALLBACK *NPCSetInteractEnteredRangeCallback(const NPC_IDENTITY_CALLBACK *callback)
{
    const NPC_IDENTITY_CALLBACK *prev;
    FUNCTION_MARKER(0x80066F70, "SCUS_942.40");
    prev = npc_callbacks.range_exited;
    npc_callbacks.range_exited = callback;
    return prev;
}

static const NPC_IDENTITY_CALLBACK *NPCSetInteractExitedRangeCallback(const NPC_IDENTITY_CALLBACK *callback)
{
    const NPC_IDENTITY_CALLBACK *prev;
    FUNCTION_MARKER(0x80066F80, "SCUS_942.40");
    prev = npc_callbacks.range_steady;
    npc_callbacks.range_steady = callback;
    return prev;
}

const NPC_IDENTITY_CALLBACK *NPCInitData(void)
{
    FUNCTION_MARKER(0x80056548, "SCUS_942.40");
    NPCCombatModeCallback(NULL);
    npc_on_deactivated(NULL);
    npc_on_range(NULL);
    NPCSetInteractEnteredRangeCallback(NULL);
    return NPCSetInteractExitedRangeCallback(NULL);
}

static void NPCCopDeactivateWashingtonCallback(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 link_id;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 link_offset;
    FUNCTION_MARKER(0x80066848, "SCUS_942.40");
    objects = level_object_table();
    object = level_object_from(objects, id);
    link_id = object->reference_id;
    if (link_id == 0xFFFFFFFF || id == 666)
        return;
    type_idx = object->definition_index;
    defs = level_definition_table();
    if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) != 53)
        return;
    link_offset = link_id << 2;
    if (link_id == 666)
        return;
    object = level_object_from(objects, link_id);
    type_idx = object->definition_index;
    if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) != 46)
        return;
    if (!(object->actor->flags[1] & 0x80))
        DamageDestroyImmediately(-1, id);
    return;
}

const NPC_IDENTITY_CALLBACK npc_washington_deactivate_callback = {NPC_IDENTITY_SHORT_VOID, {.void_short_identity = NPCCopDeactivateWashingtonCallback}};

uint32 NPCPutAllOnRadar(uint32 enabled)
{
    uint32 prev;
    NPC_MOVEMENT_SLOT *slot;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    sint32 idx = 0, id;
    FUNCTION_MARKER(0x8005ABC8, "SCUS_942.40");
    prev = npc_debug_options.all_on_radar;
    if (enabled == prev)
        return prev;
    slot = npc_movement_slots;
    npc_debug_options.all_on_radar = enabled;
    npc_slot_cursor.next = (uint16)0;
    do
    {
        id = slot->identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)((uint16)(idx + 1));
            break;
        }
        ++idx;
        ++slot;
    } while (idx < 6);
    while (id >= 0)
    {
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        if (!(actor->target->flags & 8))
        {
            if (enabled)
                InterfaceAddNPC(actor->identity);
            else
                InterfaceRemoveNPC(actor->identity);
        }
        idx = (sint16)npc_slot_cursor.next;
        id = -1;
        if (idx < 6)
        {
            slot = &npc_movement_slots[(uint32)idx];
            do
            {
                id = slot->identity;
                if (id >= 0)
                {
                    npc_slot_cursor.next = (uint16)((uint16)(idx + 1));
                    break;
                }
                ++idx;
                ++slot;
            } while (idx < 6);
        }
    }
    return (uint32)id << 2;
}

uint32 NPCHazmatDone(GAME_OBJECT *actor)
{
    const LEVEL_TERRAIN_GENERATOR *generator;
    LEVEL_OBJECT_TABLE objects;
    NPC_STATE *state;
    GAME_OBJECT *parent_actor;
    uint32 released_id, draw;
    sint32 id, actor_id, link_id, timer, parent_id, generator_idx;
    FUNCTION_MARKER(0x8005B7B0, "SCUS_942.40");
    state = actor->state;
    if ((sint16)state->action_ticks == 32766)
    {
        npc_release_ticks = 800;
        state->action_ticks = 32767;
        return 32767;
    }
    if (actor->character_animation->mode.kind == 1)
    {
        sint32 level = ((sint16)level_metadata.selected_level);
        id = actor->identity;
        objects = level_object_table();
        level_object_set_flags(level_object_from(objects, id), level == 3 ? 4 : 2, 0xFF);
        CASRequestAction(actor->identity, 37);
        state->policy &= 0xFE;
        state->flags = state->flags & 0xFFFFFFF7 | 1;
        NPCSetAwarenessLevel(actor, 2, 1, 0);
        state->action_ticks = 0;
        released_id = (uint16)actor->identity;
        npc_selection.proximity_voice_actor = (uint16)released_id;
        return released_id;
    }
    timer = (sint16)(npc_release_ticks - 1u);
    npc_release_ticks = (uint16)timer;
    if (timer > 0 && (sint16)state->action_ticks != 32767)
        return 32767;
    id = actor->identity;
    objects = level_object_table();
    actor_id = id;
    link_id = level_object_from(objects, id)->reference_id;
    if (link_id < 0)
        return 4u * link_id;
    parent_actor = level_object_from(objects, link_id)->actor;
    parent_id = parent_actor->identity;
    generator_idx = level_object_from(objects, parent_id)->reference_id;
    generator = level_terrain_generator(generator_idx);
    if (!generator)
        return 0;
    if (timer > 0)
    {
        if (generator->flags & 0x7FF)
            return timer < 101;
        if (timer >= 101)
            npc_release_ticks = 100;
        return 100;
    }
    CASRequestAction(actor_id, 64);
    id = actor->identity;
    actor->runtime_flags[3] = actor->runtime_flags[3] & 0xFE | 8;
    objects = level_object_table();
    link_id = level_object_from(objects, id)->reference_id;
    SysPostMessage(36, 3, id, link_id, 0, 0, 0, 0);
    state = actor->state;
    state->flags |= 0x80000;
    draw = randPSX();
    return SysPlayXA((draw & 4) + (((uint16)actor->identity) & 3) + 370, actor, 0);
}

sint32 npcGrenadeLanded(sint32 slot)
{
    uint32 handled, flags, coin, reply, voice, distance;
    ACTOR_MOVEMENT *movement;
    GAME_OBJECT *actor = NULL, *speaker = NULL;
    NPC_STATE *state;
    uint32 quota = 1, mask = slot + 1u;
    GAME_OBJECT *grenade;
    sint32 idx, id, variant;
    FUNCTION_MARKER(0x800591FC, "SCUS_942.40");
    handled = grenade_effect_flags & mask;
    if (handled)
        return (sint32)handled;
    XASSERT(slot >= 0 && slot < 2);
    grenade = grenade_objects.actors[(uint32)slot];
    npc_slot_cursor.next = (uint16)0;
    movement = grenade->movement;
    for (idx = 0; idx < 6; ++idx)
    {
        id = npc_movement_slots[(uint32)idx].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)((uint16)(idx + 1));
            break;
        }
    }
    while (id >= 0)
    {
        actor = level_object_at(id)->actor;
        if ((sint16)actor->parameters->health > 0 && actor->state->awareness)
        {
            EGSGeometry_GetFuzzyDistancePoint2Point(&actor->movement->translation.cur[0].xyz, &movement->translation.cur[0].xyz, &distance);
            if ((sint32)distance < 2560)
            {
                state = actor->state;
                state->path_wait = 0;
                state->flags = (state->flags | 0x00200000) & 0xFFFBFFFF;
                npcRequestKneelRelease(actor);
                if ((sint32)distance < 640)
                {
                    --quota;
                    speaker = actor;
                }
            }
        }
        idx = (sint16)npc_slot_cursor.next;
        id = -1;
        for (; idx < 6; ++idx)
        {
            id = npc_movement_slots[(uint32)idx].identity;
            if (id >= 0)
            {
                npc_slot_cursor.next = (uint16)((uint16)(idx + 1));
                break;
            }
        }
    }
    flags = grenade_effect_flags;
    npc_population.grenade_target_ticks = 0;
    flags |= mask;
    grenade_effect_flags = (uint8)flags;
    if (slot || !speaker)
        return (sint32)flags;
    coin = randPSX() & 1;
    if (coin)
        return (sint32)coin;
    if (!speaker->state->role)
    {
        variant = ((uint16)actor->identity) & 1;
    }
    else
    {
        reply = 1;
        variant = (uint32)speaker->state->role == 1 ? 2 : -1;
    }
    if (variant < 0)
        return (sint32)reply;
    if ((sint32)quota < 0)
        voice = variant == 2 ? 433 : variant + 445u;
    else
    {
        if (quota)
            return 2;
        voice = (randPSX() & 1u) ? variant + 386u : variant + 449u;
    }
    return SysPlayXA(voice, speaker, 0);
}

uint32 npc_voice(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 allowed, flags;
    FUNCTION_MARKER(0x80056698, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    allowed = actor->state->role < 2;
    if (!allowed)
        return allowed;
    SysPlayXA(npc_voice_cycle_tracks[(npc_voice_cycle & 3)], actor, 0);
    state = actor->state;
    npc_voice_cycle = (uint8)(npc_voice_cycle + 1);
    flags = state->flags | 0x80000000;
    state->flags = flags;
    return flags;
}

sint32 NPCCheckGenerators(void)
{
    uint32 seen = 0, count = 0;
    const uint8 *scan;
    const uint8 *neighbors;
    const LEVEL_SECTOR_GROUP *members;
    LEVEL_TERRAIN_GENERATOR *generator;
    const LEVEL_TERRAIN_SECTOR *sectors, *sector;
    uint32 idx, stop, step;
    uint32 member_idx, bit, flags, remaining, sector_idx;
    sint32 sector_count, cur_sector, sector_id, generator_idx;
    FUNCTION_MARKER(0x8005F834, "SCUS_942.40");
    if ((sint16)npc_population.recent_id >= 0)
    {
        if (scene_update_clock - npc_population.recent_clock < 21)
            return 0;
    }
    sector_count = level_terrain.sector_count;
    sectors = level_terrain.sectors;
    neighbors = level_sector_neighbours((sint32)((sint16)level_current_sector));
    scan = neighbors;
    for (;;)
    {
        sector_idx = *scan;
        if ((sint32)sector_idx >= sector_count)
            break;
        ++scan;
        if (sectors == NULL)
            break;
        ++count;
    }
    if (npc_population.generation_order & 1)
    {
        idx = count - 1;
        stop = 0xFFFFFFFE;
        step = 0xFFFFFFFF;
    }
    else
    {
        idx = 0xFFFFFFFF;
        stop = count;
        step = 1;
    }
    if (idx == stop)
        return 0;
    do
    {
        if (idx == 0xFFFFFFFF)
        {
            cur_sector = ((sint16)level_current_sector);
            sector = NULL;
            if (cur_sector < level_terrain.sector_count && cur_sector >= 0)
                sector = &level_terrain.sectors[(uint32)cur_sector];
            sector_id = ((sint16)level_current_sector);
        }
        else
        {
            sector_idx = neighbors[idx];
            sector = NULL;
            if ((sint32)sector_idx < level_terrain.sector_count)
                sector = &level_terrain.sectors[sector_idx];
            sector_id = neighbors[idx];
        }
        if (sector == NULL)
            return 0;
        members = level_sector_group(sector_id);
        member_idx = 0;
        if (members->generator_count > 0)
        {
            do
            {
                if (npc_population.generation_order & 1)
                {
                    generator_idx = members->generator_indices[members->generator_count - member_idx - 1];
                }
                else
                {
                    generator_idx = members->generator_indices[member_idx];
                }
                bit = 1u << (generator_idx & 31u);
                if (!(seen & bit))
                {
                    generator = level_terrain_generator(generator_idx);
                    flags = generator->flags;
                    seen |= bit;
                    if (flags & 0x8000)
                    {
                        if (!(flags & 0x4000))
                            goto next_entry;
                    }
                    else
                    {
                        if (!npc_population.level_alert || !(flags & 0x7FF))
                            goto next_entry;
                        if (npc_population.generation_cooldown)
                            goto next_entry;
                    }
                    if (!NPCGenerate(generator_idx))
                        goto next_entry;
                    flags = generator->flags;
                    remaining = flags - 1 & 0x7FF;
                    flags = flags & 0xF800 | remaining;
                    generator->flags = (uint16)flags;
                    if (remaining == 0)
                    {
                        if (flags & 0x8000)
                            NPCDisableGenerator(generator_idx);
                        else
                            generator->flags = (uint16)(flags & 0xBFFF);
                    }
                    npc_population.generation_order = (uint8)(npc_population.generation_order + 1);
                    return 1;
                }
            next_entry:
                ++member_idx;
            } while ((sint32)member_idx < members->generator_count);
        }
        idx += step;
    } while (idx != stop);
    return 0;
}

sint32 NPCInit(void)
{
    uint32 slot, category, event;
    FUNCTION_MARKER(0x80056588, "SCUS_942.40.DEP");
    for (slot = 0; slot < 6; ++slot)
    {
        npc_movement_slots[slot].identity = -1;
        npc_movement_slots[slot].in_interaction_range = 0;
    }
    npc_selection.aimer = 0xFFFF;
    npc_selection.point_action_actor = 0xFFFF;
    npc_population.recent_id = 0xFFFF;
    npc_population.spawn_base = 0xFFFF;
    npc_selection.nearest_hostile = 0xFFFF;
    npc_selection.nearest_friendly = 0xFFFF;
    npc_population.deferred_id = 0xFFFF;
    npc_population.fallback_id = 0xFFFF;
    npc_population.los_schedule_phase = 0xFFFF;
    npc_population.active_count = 0x00000000;
    npc_population.count_clock = 0x00000000;
    npc_population.level_alert = 0;
    npc_population.recent_clock = 0xFFFFFFD8;
    npc_selection.friendly_count = (uint8)0x00000000;
    npc_selection.hostile_count = (uint8)0x00000000;
    npc_population.cop_killed = 0;
    npc_population.bomb_damage_notified = 0x00000000;
    level_generator_state.initialized_count = 0;
    player_pos_override.enabled = 0;
    npc_population.view_distance = 0x00000000;
    grenade_effect_flags = 0;
    npc_population.grenade_target_ticks = 0x00000000;
    npc_population.activation_suppressed = 0x00000000;
    npc_population.spawn_slot = 0x00000000;
    npc_population.generation_order = (uint8)0x00000000;
    npc_slot_cursor.start = (uint16)0x00000000;
    npc_slot_cursor.shooting = (uint16)0x00000000;
    npc_level13_voice_attempted = (uint8)0x00000000;
    npc_population.generation_cooldown = (uint8)0x0000008C;
    for (category = 0; category < NPC_VOICE_CATEGORY_COUNT; ++category)
    {
        for (event = NPC_VOICE_EVENT_COUNT; event != 0; --event)
        {
            npc_voice_played[category][event - 1] = 0;
        }
    }
    npc_population.path_threat_threshold = 2048;
    npc_selection.proximity_voice_actor = 0xFFFF;
    return -1;
}

static void npc_death_route_publish(GAME_OBJECT *actor, const VEC3 *start, VEC3 *end, VEC3 *vel)
{
    CHARACTER_MOVEMENT *character = actor->movement->character;
    character->route_dirty = 1;
    character = actor->movement->character;
    character->route_start.u[0] = start->u[0];
    character->route_start.u[1] = start->u[1];
    character->route_start.u[2] = start->u[2];
    /* sf-route-transition-private-fourth-words repair */
    character->route_start.u[3] = 0;
    character = actor->movement->character;
    character->route_end.u[0] = end->u[0];
    character->route_end.u[1] = end->u[1];
    character->route_end.u[2] = end->u[2];
    character->route_end.u[3] = 0;
    end->u[1] += 64;
    motion_ballistic_velocity(&actor->movement->translation.cur[0].xyz, end, 1351, 170, vel);
    end->u[1] -= 64;
}

static sint32 npc_death_route_parent_mode(GAME_OBJECT *actor, NPC_STATE *state, sint32 reaction)
{
    sint32 id = actor->identity, link_id, parent_id, kind;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *parent;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 profile_offset;
    uint32 damage;
    link_id = level_object_from(objects, id)->reference_id;
    if (link_id < 0)
        return reaction;
    parent = level_object_from(objects, link_id)->actor;
    if (!parent)
        return reaction;
    parent_id = parent->identity;
    kind = 666;
    if (parent_id != 666)
    {
        type_idx = level_object_from(objects, parent_id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
    }
    if (kind != 55 || state->flags & 0x1000000)
        return reaction;
    id = actor->identity;
    objects = level_object_table();
    parent_id = parent->identity;
    object = level_object_from(objects, id);
    profile_offset = npc_weapon_profile_offset(object);
    damage = weapon_profile(profile_offset >> 5)->damage_flags >> 6 & 0x3FF;
    DamageGOBJ((sint16)id, id, parent_id, (sint16)damage, 0x892);
    return 17;
}

sint32 NPCKill(sint32 id, sint32 source_id, VEC3 *vel)
{
    FUNCTION_MARKER(0x8006090C, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 behavior;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 profile_offset;
    uint8 *graph;
    NPC_PATH_POINT *node;
    uint32 cur_idx;
    GAME_OBJECT *source_actor;
    ANIMATION *anim;
    VEC3 start, end, node_pos, threat, pos;
    uint32 distance;
    ACTOR_MOVEMENT *movement;
    sint32 reaction = 0, node_idx = -1, neighbor, slot, actor_id, max_distance;
    VEC3 dir;
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    state = actor->state;
    LevelGetPathInfo(actor->identity, &behavior, &level_path_cursor.vertices);
    NPCSoundGobj(4, id, NULL, 640);
    NPCSetLOSFirstSeen(actor, 0);
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFE);
    CASRequestAction(actor->identity, 45);
    if (state->attack_hold)
    {
        object = level_object_at(actor->identity);
        profile_offset = npc_weapon_profile_offset(object);
        if (weapon_profile(profile_offset >> 5)->flags >> 8 & 7 && !(randPSX() & 1))
            actor->target->target_identity = -1;
        else
            state->attack_hold = 0;
    }
    if (!(actor->movement->flags & 0x100000))
        goto finish;
    graph = level_path_cursor.vertices;
    node = npc_path_node(graph, state->node);
    if ((node->flags & 0xF00) >> 8 == 7)
    {
        for (slot = 0; slot < 3; ++slot)
        {
            neighbor = node->selector[(uint32)slot];
            if (neighbor != slot && neighbor >= 0 && (npc_path_node(graph, neighbor)->flags & 0xF00) >> 8 == 7)
            {
                node_idx = neighbor;
                break;
            }
        }
        if (node_idx < 0)
            goto finish;
        graph = level_path_cursor.vertices;
        node = npc_path_node(graph, node_idx);
        end.u[0] = node->position[0];
        end.u[1] = node->position[1];
        end.u[2] = node->position[2];
        start.u[0] = npc_path_node(graph, state->node)->position[0];
        start.u[1] = npc_path_node(graph, state->node)->position[1];
        start.u[2] = npc_path_node(graph, state->node)->position[2];
        npc_death_route_publish(actor, &start, &end, vel);
        movement = actor->movement;
        movement->floor_height = end.u[1];
        reaction = npc_death_route_parent_mode(actor, state, 15);
        if (reaction == 15)
        {
            actor_id = actor->identity;
            if (actor_id != ((sint16)weapon_taser.target_identity) && (sint32)(start.u[1] - end.u[1]) >= 1281)
                npc_voice(actor_id);
        }
    }
    else
    {
        if (source_id < 0)
            goto finish;
        objects = level_object_table();
        source_actor = level_object_from(objects, source_id)->actor;
        anim = source_actor->animation;
        if (!anim)
            goto finish;
        threat.u[0] = anim->frame->world.t[0];
        threat.u[1] = source_actor->animation->frame->world.t[1];
        threat.u[2] = source_actor->animation->frame->world.t[2];
        threat.u[1] = 0 - threat.u[1];
        pos.u[0] = actor->animation->frame->world.t[0];
        pos.u[1] = actor->animation->frame->world.t[1];
        pos.u[2] = actor->animation->frame->world.t[2];
        pos.u[1] = 0 - pos.u[1];
        dir.v[0] = threat.u[0] - pos.u[0];
        dir.v[1] = 0;
        dir.v[2] = threat.u[2] - pos.u[2];
        GTEMath_VectorNormal(&dir, &dir);
        threat.u[0] += dir.v[0];
        threat.u[1] += dir.v[1];
        threat.u[2] += dir.v[2];
        max_distance = 0;
        for (slot = 0; slot < 3; ++slot)
        {
            cur_idx = state->node;
            graph = level_path_cursor.vertices;
            neighbor = npc_path_node(graph, cur_idx)->selector[(uint32)slot];
            if (neighbor == slot || neighbor < 0)
                continue;
            node = npc_path_node(graph, neighbor);
            if (((uint32)node->flags & 0xF00) >> 8 != 1 || ((uint32)node->flags & 15) != 1)
                continue;
            node_pos.u[0] = node->position[0];
            node_pos.u[1] = node->position[1];
            node_pos.u[2] = node->position[2];
            node_pos.u[1] = threat.u[1];
            EGSGeometry_GetFuzzyDistancePoint2Point(&threat, &node_pos, &distance);
            if (max_distance < (sint32)distance)
            {
                node_idx = neighbor;
                max_distance = distance;
            }
        }
        if (node_idx < 0)
            goto finish;
        graph = level_path_cursor.vertices;
        node = npc_path_node(graph, node_idx);
        end.u[0] = node->position[0];
        end.u[1] = node->position[1];
        end.u[2] = node->position[2];
        start.u[0] = npc_path_node(graph, state->node)->position[0];
        start.u[1] = npc_path_node(graph, state->node)->position[1];
        start.u[2] = npc_path_node(graph, state->node)->position[2];
        npc_death_route_publish(actor, &start, &end, vel);
        reaction = npc_death_route_parent_mode(actor, state, 17);
    }
finish:
    if (state->flags & 0x20000)
    {
        CobjRemoveCollisionBoxGobj(actor);
        state->flags &= 0xFFFDFFFF;
    }
    return reaction;
}

static void NPCSound(sint32 filter, const VEC3 *pos, sint32 radius, sint32 excluded)
{
    FUNCTION_MARKER(0x80057BB4, "SCUS_942.40");
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 distance;
    sint32 slot = 0, id = -1, limited;
    npc_slot_cursor.next = (uint16)0;
    while (slot < 6)
    {
        id = npc_movement_slots[(uint32)slot].identity;
        if (id >= 0)
        {
            npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
            break;
        }
        ++slot;
    }
    limited = radius < 3200 && filter;
    while (id >= 0)
    {
        if (id != excluded)
        {
            actor = level_object_at(id)->actor;
            state = actor->state;
            /* sf-npc-sound-null-state */
            XASSERT(state);
            if (state)
            {
                if (limited)
                {
                    if (!(sint16)state->sound_radius && state)
                    {
                        EGSGeometry_GetFuzzyDistancePoint2Point(pos, &actor->movement->translation.cur[0].xyz, &distance);
                        if ((sint32)distance < radius)
                        {
                            state->sound_radius = (uint16)radius;
                        }
                    }
                }
                else
                {
                    state->sound_radius = (uint16)radius;
                }
            }
        }
        slot = (sint16)npc_slot_cursor.next;
        id = -1;
        while (slot < 6)
        {
            id = npc_movement_slots[(uint32)slot].identity;
            if (id >= 0)
            {
                npc_slot_cursor.next = ((uint16)(slot + 1));
                break;
            }
            ++slot;
        }
    }
}

void NPCSoundGobj(sint32 mode, sint32 id, const VEC3 *pos, sint32 radius)
{
    FUNCTION_MARKER(0x80057EF0, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    sint32 player_id;
    VEC4 position = {0};
    if (id < 0)
        return;
    objects = level_object_table();
    player_id = player_actor_index;
    actor = level_object_from(objects, id)->actor;
    if (id == player_id)
    {
        if (mode != 1)
        {
            NPCSoundFromPC(radius);
            return;
        }
        mode = 3;
    }
    else
    {
        if (mode == 4)
        {
            state = actor->state;
            /* sf-npc-sound-null-state */
            XASSERT(state);
            if (!state)
                return;
            state->sound_radius = (uint16)radius;
        }
        player_id = player_actor_index;
    }
    if (id != player_id)
    {
        state = actor->state;
        if (!state)
            return;
        if (state->flags & 1 && (!actor->target || actor->target->target_identity != player_id))
            return;
    }
    if (!pos)
    {
        if (!MovementGobjGetPosition(actor, &position))
            return;
        pos = &position.xyz;
    }
    NPCSound(mode, pos, radius, id);
}

static void LevelSetLevelSpecificNpcID2(uint32 id)
{
    FUNCTION_MARKER(0x80017FE4, "SCUS_942.40");
    npc_population.scripted[0] = (sint16)(uint16)id;
}

static void LevelSetLevelSpecificNpcID(uint32 id)
{
    FUNCTION_MARKER(0x80017FF0, "SCUS_942.40");
    npc_population.scripted[1] = (sint16)(uint16)id;
}

sint32 NPCObjDispatch(const LOCAL_EVENT *message, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80061874, "SCUS_942.40");
    uint32 owner;
    uint32 event;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *parent_actor;
    uint32 type_idx, kind;
    LEVEL_DEFINITION_TABLE defs;
    OBJECT_PARAMETERS *params;
    uint32 npc_flags, weapon_flags, parent_flags, runtime_flags, object_flags, path_state, active, saved, reply, slot;
    sint32 id, link_id, parent_id, hp;
    MATRIX matrix;
    FRAME *frame;
    owner = message->owner;
    event = message->kind;
    objects = level_object_table();
    actor = level_object_from(objects, owner)->actor;
    if (event - 2 >= 41)
        return (sint32)((event - 2) << 2);
    switch (event)
    {
        case 2:
            if (!actor->state)
            {
                LevelCreateGOBJ(actor->identity, &player_animation_clips);
                state = memory_alloc(sizeof(NPC_STATE));
                if (!state)
                    EGSDebugAssert(1, NULL, diagnostic_file_npc, 5470);
                actor->state = state;
                if (!LevelGetGameObjectMatrix(actor->identity, &matrix))
                {
                    DEBUG_OUTPUT(fputs("80061874: required actor transform unavailable\n", stderr));
                    abort();
                }
                frame = actor->animation->frame;
                frame_set_matrix(frame, NULL, &matrix);
                actor->runtime_flags[0] |= 0x40;
                NPCGobjInit(actor);
                actor->runtime_flags[1] = 0;
            }
            actor->mode = 0xFFFFFFFF;
            return -1;
        case 5:
            return NPCDeactivate((uint16)actor->identity);
        case 6:
            NPCActivate((uint16)actor->identity);
            if (actor->character_animation->mode.kind == 10)
                CASRequestAction(actor->identity, 63);
            return CASRequestAction(actor->identity, 5);
        case 10:
            if (!(actor->runtime_flags[3] & 2))
                NPCDoAction(actor);
            state = actor->state;
            npc_flags = state->flags & 0xFFFEFFFF;
            state->flags = npc_flags;
            return (sint32)npc_flags;
        case 13:
            npc_population.damage_source = message->subject;
            return NPCDoDamage(actor);
        case 18:
            hp = (sint16)actor->parameters->health;
            if (hp <= 0)
                return hp;
            id = actor->identity;
            if (id != 666)
            {
                objects = level_object_table();
                type_idx = level_object_from(objects, id)->definition_index;
                defs = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 92)
                    return 92;
            }
            objects = level_object_table();
            object = level_object_from(objects, id);
            link_id = object->reference_id;
            if (link_id >= 0)
            {
                parent_actor = level_object_from(objects, link_id)->actor;
                if (parent_actor)
                {
                    parent_id = parent_actor->identity;
                    kind = 666;
                    if (parent_id != 666)
                    {
                        type_idx = level_object_from(objects, parent_id)->definition_index;
                        defs = level_definition_table();
                        kind = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification);
                    }
                    if (kind == 46)
                    {
                        parent_flags = parent_actor->flags[1] & 0x80;
                        if (parent_flags)
                            return (sint32)parent_flags;
                    }
                }
            }
            runtime_flags = actor->runtime_flags[3] & 0xFD;
            actor->runtime_flags[3] = runtime_flags;
            return (sint32)runtime_flags;
        case 20:
        case 39:;
            object_flags = actor->flags[0] | 0x20;
            if (actor->flags[0] & 0x20)
                return (sint32)object_flags;
            actor->flags[0] = object_flags;
            object_use_notification_send(actor->identity);
            return UseObject(actor->identity);
        case 26:
            if (((uint32)message->subject) != player_actor_index)
                return 666;
            id = actor->identity;
            if (id != 666)
            {
                objects = level_object_table();
                object = level_object_from(objects, id);
                type_idx = object->definition_index;
                defs = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 101 && !(uint8)object->flags)
                {
                    weapon_flags = object->flags & 0x3000;
                    if (weapon_flags != 0x1000 && weapon_flags != 0x2000)
                        return NPCRequestAction86(actor);
                }
            }
            state = actor->state;
            if (state->flags & 2)
                return 0x40000000;
            npc_flags = state->flags | 0x40000000;
            state->flags = npc_flags;
            return (sint32)npc_flags;
        case 41:
            id = actor->identity;
            saved = 0;
            if (id != 666)
            {
                objects = level_object_table();
                type_idx = level_object_from(objects, id)->definition_index;
                defs = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 92 && level_metadata.selected_level - 11u < 2 && actor->flags[0] & 0x20)
                {
                    params = actor->parameters;
                    params->health = 0xFFFF;
                    snapshot->npc_flags = 128;
                    reply = message->payload[1];
                    snapshot->awareness = 0;
                    snapshot->path_node = 0;
                    return (sint32)reply;
                }
            }
            params = actor->parameters;
            if ((sint16)params->health <= 0)
                return 255;
            state = actor->state;
            if (state->node == 255)
                return 255;
            if (actor->runtime_flags[3] & 2)
                params->health = 0xFFFF;
            else
            {
                saved = state->flags;
                saved |= 0x40;
                if (actor->flags[0] & 0x20)
                    saved |= 0x80;
                else
                    saved &= ~0x80;
                if (saved & 0x20)
                {
                    active = saved & 0x200;
                    saved &= 0xFF;
                    if (active)
                    {
                        slot = (uint32)(sint32)actor->identity - (uint32)(sint32)((sint16)npc_population.spawn_base);
                        saved |= (uint32)npc_spawns[slot].generator_idx << 8;
                        saved |= (uint32)npc_spawns[slot].path_idx << 16;
                        saved |= (uint32)npc_spawns[slot].model_idx << 24;
                    }
                    else
                        saved = 0;
                }
                snapshot->npc_flags = saved;
                path_state = actor->state->awareness | (uint32)actor->state->node << 8;
                snapshot->awareness = (uint8)path_state;
                snapshot->path_node = (uint8)(path_state >> 8);
            }
            if (!(actor->state->flags & 0x20))
                return 0;
            if (!saved)
            {
                params = actor->parameters;
                params->health = 0xFFFF;
            }
            return -1;
        case 42:
            saved = snapshot->npc_flags;
            if (saved)
            {
                return NPCRestore(actor->identity, snapshot->awareness, saved, snapshot->path_node);
            }
            params = actor->parameters;
            if ((sint16)params->health > 0)
                return -1;
            params->health = 0xFFFF;
            runtime_flags = actor->runtime_flags[3] | 2;
            actor->runtime_flags[3] = runtime_flags;
            return (sint32)runtime_flags;
        default:
            return (sint32)0x80061F5C;
    }
}

uint32 ObjectBombDamagedCallback(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 type_idx;
    sint32 kind;
    FUNCTION_MARKER(0x80066A74, "SCUS_942.40");
    objects = level_object_table();
    if (id == 666)
        kind = 666;
    else
    {
        type_idx = level_object_from(objects, id)->definition_index;
        kind = ((sint16)(uint16)level_definition_read(type_idx).classification);
    }
    if (npc_population.bomb_damage_notified != 0)
        return 53;
    if (kind == 53 || kind == 76)
    {
        npc_population.bomb_damage_notified = 1;
        return 1;
    }
    return 76;
}

uint32 NPCCopKilledWashington(sint16 id, sint16 killer, sint32 link_id, uint32 condition, uint32 objective)
{
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 condition_mask, objective_mask;
    uint32 count;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    FUNCTION_MARKER(0x80066B08, "SCUS_942.40");
    if (killer == ((sint32)player_actor_index))
    {
        objectives = mission_objectives_active;
        if (objectives)
        {
            condition_mask = 1u << (condition & 31);
            if (objectives->conditions_failed & condition_mask)
                return condition_mask;
        }
        count = npc_population.linked_death_count + 1;
        npc_population.linked_death_count = count;
        if (count != 1)
            return 0xFFFFFFFF;
        // sf-linked-death-sentinel-before-actor-access repair
        if (link_id != -1 && link_id != 666)
        {
            objects = level_object_table();
            object = level_object_from(objects, link_id);
            if (!(object->actor->flags[1] & 0x80))
            {
                type_idx = object->definition_index;
                defs = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 46)
                {
                    destroy(id, killer);
                    objectives = mission_objectives_active;
                    if (objectives)
                    {
                        objectives->objectives_failed |= count << (objective & 31);
                    }
                }
            }
        }
        if ((uint8)SysSoundIsXAPlaying())
            SysStopXA();
        return LevelMissionFailed((sint16)condition, 105, 0);
    }
    if (link_id == -1)
        return (uint32)link_id << 2;
    // sf-linked-death-sentinel-before-actor-access repair
    if (link_id == 666)
        return 666;
    objects = level_object_table();
    object = level_object_from(objects, link_id);
    if (object->actor->flags[1] & 0x80)
        return 666;
    type_idx = object->definition_index;
    defs = level_definition_table();
    if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) != 46)
        return 46;
    objectives = mission_objectives_active;
    if (objectives)
    {
        objective_mask = 1u << (objective & 31);
        if (objectives->objectives_failed & objective_mask)
            return objective_mask;
    }
    if ((uint8)SysSoundIsXAPlaying())
        SysStopXA();
    destroy(id, killer);
    return LevelMissionFailed((sint16)objective, 100, 1);
}

uint32 npc_handle_radio_event(sint16 id, sint32 event)
{
    static uint32 last_tick;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 aim, tick;
    uint32 delta;
    FUNCTION_MARKER(0x8006CD78, "SCUS_942.40");
    if (event != 86)
        return 86;
    actor = level_object_at(id)->actor;
    state = actor->state;
    if (!state)
        return 0;
    if (state->role != 11)
        return 11;
    aim = player_aim.mode;
    if (aim == 0)
        return aim;
    delta = last_tick - scene_update_clock;
    if ((sint32)delta < 0)
        delta = 0 - delta;
    if ((sint32)delta < 61)
        return 1;
    SysSoundPlayRandXA(&main_random_voices[5], actor);
    tick = scene_update_clock;
    last_tick = tick;
    return tick;
}

static sint32 fire_active(sint16 id)
{
    PARTICLE_EFFECT *effect;
    uint32 group_id = (sint32)(sint16)((uint16)id | 0x4000u);
    FUNCTION_MARKER(0x800501F8, "SCUS_942.40");
    effect = ParticleFindGroup((sint32)group_id);
    if (!effect)
        return 0;
    return (effect->state & 0x00FFFF00) - 1 <= 0xFEFF;
}

intptr NPCDropGun(sint32 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    NPC_STATE *state;
    uint32 behavior;
    uint8 *graph;
    intptr hp, node_idx, hostage, reply;
    FUNCTION_MARKER(0x80061328, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    hp = (sint16)actor->parameters->health;
    if (hp <= 0)
        return hp;
    state = actor->state;
    LevelGetPathInfo(id, &behavior, &level_path_cursor.vertices);
    state->idle_ticks = 0;
    state->path_wait = 0;
    state->policy &= 1;
    graph = level_path_cursor.vertices;
    state->flags |= 0x200000;
    node_idx = NPCPointIQ(actor, graph);
    if (node_idx == (sint32)(uint32)state->node)
    {
        hostage = (sint32)(state->flags & 0x10);
        if (hostage == 0)
            return hostage;
    }
    WeaponDrop(actor, 1);
    reply = CASRequestAction(actor->identity, 37);
    state->attack_hold = 0;
    return reply;
}

void NPCAim(void)
{
    FUNCTION_MARKER(0x80062218, "SCUS_942.40");
}

uint32 NPCInitTerrainGenerator(uint32 idx)
{
    LEVEL_TERRAIN_GENERATOR *generator;
    uint32 flags, count;
    FUNCTION_MARKER(0x8005FC80, "SCUS_942.40");
    generator = level_terrain_generator(idx);
    flags = generator->flags;
    if ((flags & 0x7FF) == 0)
        generator->flags = (uint16)(flags | 0x7FF);
    count = level_generator_state.initialized_count;
    flags = generator->flags & 0xBFFF;
    generator->flags = (uint16)flags;
    level_generator_state.initialized_count = (uint16)(count + 1);
    return flags;
}

void NPCInitHotBoxGenerator(void)
{
    FUNCTION_MARKER(0x8005FCC8, "SCUS_942.40");
}

#include "grenade.h"

static uint32 NPCRollTowardPath(GAME_OBJECT *actor);
static uintptr NPCRollAwayFromPath(GAME_OBJECT *actor);
static uint32 NPCWalkToPoint(GAME_OBJECT *actor);
static uint32 NPCStrafeTowardPath(GAME_OBJECT *actor);
static uint32 NPCStrafeAwayFromPath(GAME_OBJECT *actor);

static uint32 whole(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - ((sint32)(0 - value) >> 12);
    return (uint32)((sint32)value >> 12);
}

VEC3 npc_grenade_target;
static VEC3 npc_path_midpoint;

typedef enum
{
    NPC_POINT_NONE,
    NPC_POINT_SINT32,
    NPC_POINT_UINT32,
    NPC_POINT_UINTPTR,
    NPC_POINT_INTPTR,
    NPC_POINT_VOID
} NPC_POINT_CALLBACK_KIND;

typedef struct
{
    sint16 event;
    NPC_POINT_CALLBACK_KIND kind;

    union
    {
        sint32 (*signed_result)(GAME_OBJECT *actor);
        uint32 (*unsigned_result)(GAME_OBJECT *actor);
        uintptr (*pointer_result)(GAME_OBJECT *actor);
        intptr (*mixed_result)(GAME_OBJECT *actor);
        void (*effect)(GAME_OBJECT *actor);
    } invoke;
} NPC_POINT_DISPATCH;

/* main 8010c8dc: the 19 entries selected by the point programs */
static const NPC_POINT_DISPATCH npc_point_dispatch[] = {
    {0,  NPC_POINT_NONE,    {.effect = NULL}                          },
    {0,  NPC_POINT_SINT32,  {.signed_result = NPCStand}               },
    {0,  NPC_POINT_SINT32,  {.signed_result = npc_release_kneel}      },
    {0,  NPC_POINT_UINT32,  {.unsigned_result = NPCRollTowardPath}    },
    {0,  NPC_POINT_UINTPTR, {.pointer_result = NPCRollAwayFromPath}   },
    {0,  NPC_POINT_UINT32,  {.unsigned_result = NPCStrafeTowardPath}  },
    {0,  NPC_POINT_UINT32,  {.unsigned_result = NPCStrafeAwayFromPath}},
    {0,  NPC_POINT_INTPTR,  {.mixed_result = NPCShoot}                },
    {0,  NPC_POINT_INTPTR,  {.mixed_result = NPCShoot}                },
    {0,  NPC_POINT_VOID,    {.effect = NPCThrowGrenade}               },
    {61, NPC_POINT_NONE,    {.effect = NULL}                          },
    {0,  NPC_POINT_UINT32,  {.unsigned_result = NPCSwitch}            },
    {0,  NPC_POINT_UINTPTR, {.pointer_result = NPCOpenDoor}           },
    {0,  NPC_POINT_UINT32,  {.unsigned_result = NPCOpenDoorMessage}   },
    {21, NPC_POINT_NONE,    {.effect = NULL}                          },
    {0,  NPC_POINT_UINT32,  {.unsigned_result = NPCWalkToPoint}       },
    {37, NPC_POINT_NONE,    {.effect = NULL}                          },
    {0,  NPC_POINT_UINT32,  {.unsigned_result = NPCHazmatDone}        },
    {84, NPC_POINT_NONE,    {.effect = NULL}                          },
};

uint16 npc_point_move_mode;

static const NPC_POINT_ACTION npc_point_actions_0[] = {
    {1, 20, 0,  5, 1},
    {8, 30, 63, 5, 0},
    {2, 20, 0,  5, 1},
    {7, 30, 63, 5, 0},
    {0, 0,  0,  5, 0},
};

static const NPC_POINT_ACTION npc_point_actions_1[] = {
    {1,  20,    0,  5, 1},
    {8,  2,     0,  5, 0},
    {3,  32766, 0,  6, 1},
    {7,  40,    63, 5, 0},
    {4,  32766, 0,  6, 1},
    {15, 32766, 0,  6, 0},
    {8,  30,    63, 5, 0},
    {0,  0,     0,  5, 0},
};

static const NPC_POINT_ACTION npc_point_actions_2[] = {
    {5, 32766, 0,  5, 0},
    {7, 40,    63, 5, 0},
    {6, 32766, 0,  5, 0},
    {8, 30,    63, 5, 0},
    {0, 0,     0,  5, 0},
};

static const NPC_POINT_ACTION npc_point_actions_3[] = {
    {10, 120, 31, 5, 0},
    {0,  0,   0,  5, 0},
};

static const NPC_POINT_ACTION npc_point_actions_4[] = {
    {2,  20, 0, 5, 1},
    {12, 20, 0, 5, 1},
    {13, 1,  0, 5, 1},
    {0,  0,  0, 5, 0},
};

static const NPC_POINT_ACTION npc_point_actions_5[] = {
    {2,  20, 0, 5, 1},
    {11, 20, 0, 5, 1},
    {0,  0,  0, 5, 0},
};

static const NPC_POINT_ACTION npc_point_actions_6[] = {
    {18, 20,    0, 5, 1},
    {17, 32766, 0, 5, 1},
    {0,  0,     0, 5, 0},
};

static const NPC_POINT_ACTION npc_point_actions_7[] = {
    {16, 5,     0, 5, 1},
    {9,  32767, 0, 5, 1},
    {16, 5,     0, 5, 1},
    {0,  0,     0, 5, 0},
};

const NPC_POINT_PROGRAM npc_point_programs[NPC_POINT_PROGRAM_COUNT] = {
    {npc_point_actions_0, sizeof(npc_point_actions_0) / sizeof(npc_point_actions_0[0])},
    {npc_point_actions_1, sizeof(npc_point_actions_1) / sizeof(npc_point_actions_1[0])},
    {npc_point_actions_2, sizeof(npc_point_actions_2) / sizeof(npc_point_actions_2[0])},
    {npc_point_actions_3, sizeof(npc_point_actions_3) / sizeof(npc_point_actions_3[0])},
    {npc_point_actions_4, sizeof(npc_point_actions_4) / sizeof(npc_point_actions_4[0])},
    {npc_point_actions_5, sizeof(npc_point_actions_5) / sizeof(npc_point_actions_5[0])},
    {npc_point_actions_6, sizeof(npc_point_actions_6) / sizeof(npc_point_actions_6[0])},
    {npc_point_actions_7, sizeof(npc_point_actions_7) / sizeof(npc_point_actions_7[0])},
};

NPC_PATH_POINT *npc_path_node(uint8 *graph, uint32 idx)
{
    uint32 offset = level_binary_offset(&level_resource.binary, graph) + 12 * idx;
    return (NPC_PATH_POINT *)level_binary_span(&level_resource.binary, offset, sizeof(NPC_PATH_POINT), 2);
}

static sint32 npc_path_distance_error(const NPC_PATH_POINT *node, const VEC3 *goal, sint32 spacing)
{
    VEC3 pos;
    uint32 distance;
    uint32 error;
    pos.u[0] = node->position[0];
    pos.u[1] = node->position[1];
    pos.u[2] = node->position[2];
    EGSGeometry_GetFuzzyDistancePoint2Point(&pos, goal, &distance);
    error = distance - spacing;
    if ((sint32)error < 0)
        error = 0 - error;
    return (sint32)error;
}

static uint32 npc_pick_link(uint8 *graph, sint32 node, sint32 excluded)
{
    uint32 start, attempt;
    NPC_PATH_POINT *point;
    FUNCTION_MARKER(0x80059488, "SCUS_942.40");
    start = randPSX() & 3;
    point = npc_path_node(graph, node);
    for (attempt = 0; attempt < 3; ++attempt)
    {
        uint32 slot = start + attempt;
        sint32 candidate;
        uint32 kind;
        if (slot >= 3)
            slot -= 3;
        candidate = point->selector[slot];
        kind = (npc_path_node(graph, candidate)->flags & 0xF00u) >> 8;
        if (candidate >= 0 && candidate != node && candidate != excluded && kind != 1 && kind != 7)
            return candidate;
    }
    return node;
}

sint32 NPCPointIQ(GAME_OBJECT *actor, uint8 *graph)
{
    NPC_PATH_POINT *node, *cur_node;
    NPC_STATE *state;
    const VEC3 *goal;
    VEC4 target_position = {0};
    uint32 i, distance;
    sint32 spacing = 0, cur, sel, exclude = -1, best_error;
    FUNCTION_MARKER(0x80059574, "SCUS_942.40");
    state = actor->state;
    goal = &state->sighting.xyz;
    if (grenade_effect_flags)
    {
        if (grenade_effect_flags & 1)
        {
            EGSGeometry_GetFuzzyDistancePoint2Point(&grenade_objects.actors[0]->movement->translation.cur[0].xyz, &npc_position_cache.actor.xyz, &distance);
            if ((sint32)distance < 2560)
            {
                goal = &grenade_objects.actors[0]->movement->translation.cur[0].xyz;
                spacing = 1920;
            }
        }
        else if (grenade_effect_flags & 2)
        {
            EGSGeometry_GetFuzzyDistancePoint2Point(&grenade_objects.actors[1]->movement->translation.cur[0].xyz, &npc_position_cache.actor.xyz, &distance);
            if ((sint32)distance < 1280)
            {
                goal = &grenade_objects.actors[1]->movement->translation.cur[0].xyz;
                spacing = 960;
            }
        }
    }
    else if (npc_population.grenade_target_ticks)
    {
        EGSGeometry_GetFuzzyDistancePoint2Point(&npc_grenade_target, &npc_position_cache.actor.xyz, &distance);
        if ((sint32)distance < 960)
        {
            goal = &npc_grenade_target;
            spacing = 32000;
        }
    }
    if (spacing)
    {
        uint32 z, player_z;
        npc_path_midpoint.u[0] = (sint32)(goal->u[0] + npc_position_cache.player.u[0]) >> 1;
        player_z = npc_position_cache.player.u[2];
        npc_path_midpoint.u[1] = goal->u[1];
        z = goal->u[2];
        goal = &npc_path_midpoint;
        npc_path_midpoint.u[2] = (sint32)(z + player_z) >> 1;
    }
    else
    {
        uint32 spacing_code = state->policy;
        if (spacing_code < 10)
            spacing = 32000;
        else if (state->flags & 1)
        {
            sint32 target_id;
            if (((sint16)level_metadata.selected_level) == 13)
                return npc_path_node(graph, state->node)->selector[0];
            target_id = actor->target->target_identity;
            if (target_id < 0)
                spacing = 32000;
            else
            {
                GAME_OBJECT *target = level_object_at(target_id)->actor;
                if (!MovementGobjGetPosition(target, &target_position))
                    return state->node;
                goal = &target_position.xyz;
                spacing = 32;
            }
        }
        else
        {
            spacing = 32;
            if (state->awareness != 1)
            {
                uint32 player_id = player_actor_index;
                GAME_OBJECT *target = level_object_at(player_id)->actor;
                if ((sint16)target->parameters->health > 0)
                    spacing = (100 - spacing_code) << 5;
            }
        }
    }
    cur = state->node;
    sel = cur;
    cur_node = npc_path_node(graph, cur);
    best_error = npc_path_distance_error(cur_node, goal, spacing);
    if ((cur_node->flags & 0xF00u) >> 8 == 7)
        exclude = 7;
    for (i = 0; i < 3; ++i)
    {
        sint32 candidate = cur_node->selector[i];
        uint32 j, candidate_mode;
        sint32 candidate_error;
        node = npc_path_node(graph, candidate);
        /* original reads node flags before checking the signed link */
        candidate_mode = (node->flags & 0xF00u) >> 8;
        if (candidate < 0 || candidate == cur || candidate_mode == 1 || (sint32)candidate_mode == exclude)
            continue;
        candidate_error = npc_path_distance_error(node, goal, spacing);
        for (j = 0; j < 3; ++j)
        {
            sint32 next = node->selector[j];
            if (next >= 0 && next != cur && next != candidate && next != 1 && next != exclude)
            {
                sint32 next_error = npc_path_distance_error(npc_path_node(graph, next), goal, spacing);
                if (next_error < candidate_error)
                    candidate_error = next_error;
            }
        }
        if (candidate_error < best_error)
        {
            sel = candidate;
            best_error = candidate_error;
            state->flags &= 0xFFFFBFFF;
        }
    }
    if (sel != cur && sel != state->prev_node)
        return sel;
    if (state->flags & 2)
    {
        DamageGOBJ(-1, -1, actor->identity, 0x7FFF, 77);
        return sel;
    }
    if ((uint32)state->awareness == 1)
        goto random_route;
    if (state->flags & 1)
    {
        if (actor->target->target_identity >= 0 && !(actor->target->flags & 2) && state->idle_ticks >= 41)
        {
            sint32 level = ((sint16)level_metadata.selected_level);
            if (!level || level == 3)
                goto random_route;
        }
    }
    if ((uint32)state->awareness != 2 || spacing >= 961 || actor->target->flags & 2)
        return sel;
    {
        VEC3 delta;
        uint32 actor_z = npc_position_cache.actor.u[2];
        delta.u[0] = goal->u[0] - npc_position_cache.actor.u[0];
        delta.u[1] = goal->u[1] - npc_position_cache.actor.u[1];
        delta.u[2] = goal->u[2] - actor_z;
        for (i = 0; i < 3; ++i)
        {
            sint32 candidate = cur_node->selector[i];
            uint32 candidate_mode, dot;
            VEC3 point, offset;
            node = npc_path_node(graph, candidate);
            candidate_mode = (node->flags & 0xF00u) >> 8;
            if (candidate < 0 || candidate == cur || candidate_mode == 1 || (sint32)candidate_mode == exclude)
                continue;
            point.u[0] = node->position[0];
            point.u[1] = node->position[1];
            point.u[2] = node->position[2];
            offset.u[0] = goal->u[0] - point.u[0];
            dot = offset.u[0] * delta.u[0];
            offset.u[1] = goal->u[1] - point.u[1];
            offset.u[2] = goal->u[2] - point.u[2];
            dot += offset.u[2] * delta.u[2];
            if ((sint32)dot < 0)
            {
                state->flags |= 0x4000;
                return candidate;
            }
        }
    }
    return sel;
random_route:
    sel = npc_pick_link(graph, cur, -1);
    if (state->awareness != 1)
        state->idle_ticks = 0;
    NPCSetAwarenessLevel(actor, 2, 1, 0);
    state->flags |= 0x4000;
    return sel;
}

sint32 NPCPickNextPoint(GAME_OBJECT *actor, uint8 *graph, sint32 node)
{
    FUNCTION_MARKER(0x80059CF4, "SCUS_942.40");
    NPC_STATE *state = actor->state;
    sint32 candidate = -1, id, excluded, link;
    NPC_STATE *fresh;
    uint32 kind;
    sint32 adaptive = 0;
    if (state->awareness)
    {
        id = actor->identity;
        if (id == 666)
            adaptive = 1;
        else
        {
            uint32 type_idx = level_object_at(id)->definition_index;
            LEVEL_DEFINITION_TABLE defs = level_definition_table();
            adaptive = ((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) != 2;
        }
    }
    if (adaptive)
    {
        if (state->flags & 0x20000000)
        {
            kind = (npc_path_node(graph, node)->flags & 0xF00u) >> 8;
            sint32 backtrack = 0;
            if (kind == 6)
            {
                backtrack = (sint32)(actor->target->threat & 0xFFFF3FFF) < (sint16)npc_population.path_threat_threshold - 409;
            }
            if (backtrack)
            {
                fresh = actor->state;
                fresh->flags |= 0x80000;
                state->attack_hold = 0;
                excluded = -1;
            }
            else
                excluded = state->prev_node;
            candidate = npc_pick_link(graph, node, excluded);
        }
        else
            candidate = NPCPointIQ(actor, graph);
    }
    else
    {
        link = npc_path_node(graph, node)->selector[0];
        kind = (npc_path_node(graph, link)->flags & 0xF00u) >> 8;
        if (link >= 0 && kind != 1 && kind != 7)
            candidate = link;
    }
    if (candidate < 0 || state->node == candidate)
        return 0;
    state->prev_node = state->node;
    state->node = candidate;
    state->node_request = 255;
    return 1;
}

sint32 NPCRethinkNextPoint(GAME_OBJECT *actor, uint8 *graph)
{
    FUNCTION_MARKER(0x80059EC0, "SCUS_942.40");
    NPC_STATE *state = actor->state;
    uint32 flags = state->flags, pending = flags & 0x800;
    sint32 sel;
    uint32 reverse_x;
    if (flags & 0x408)
        return pending;
    if (pending)
    {
        state->path_wait = 0;
        return pending;
    }
    sel = NPCPointIQ(actor, graph);
    if ((uint32)sel != (uint32)state->prev_node)
        return 255;
    state->prev_node = state->node;
    state->node_request = 255;
    state->node = state->prev_node;
    reverse_x = 0 - state->action_dir.u[0];
    state->action_dir.u[0] = reverse_x;
    state->action_dir.u[2] = 0 - state->action_dir.u[2];
    return (sint32)reverse_x;
}

static sint32 getPointActionLink(uint8 *graph, GAME_OBJECT *actor)
{
    uint32 idx, flags;
    NPC_PATH_POINT *point;
    sint32 candidate, last = -1;
    FUNCTION_MARKER(0x8005B3A4, "SCUS_942.40");
    point = npc_path_node(graph, actor->state->node);
    for (idx = 0; idx < 3; ++idx)
    {
        candidate = point->selector[idx];
        if (candidate >= 0)
        {
            last = candidate;
            flags = npc_path_node(graph, candidate)->flags;
            if ((flags & 0xF00) >> 8 == 1)
                return candidate;
        }
    }
    return last;
}

sint32 NPCGetGrenadeLink(GAME_OBJECT *actor)
{
    NPC_STATE *state;
    uint32 idx, distance;
    uint8 *graph;
    NPC_PATH_POINT *point;
    sint32 candidate;
    FUNCTION_MARKER(0x8005BA6C, "SCUS_942.40");
    state = actor->state;
    for (idx = 0; idx < 3; ++idx)
    {
        uint32 cur = state->node;
        graph = level_path_cursor.vertices;
        candidate = npc_path_node(graph, cur)->selector[idx];
        if (candidate < 0)
            continue;
        point = npc_path_node(graph, candidate);
        if ((point->flags & 0xF00u) >> 8 != 1)
            continue;
        npc_grenade_target.u[0] = point->position[0];
        npc_grenade_target.u[1] = point->position[1];
        npc_grenade_target.u[2] = point->position[2];
        EGSGeometry_GetFuzzyDistancePoint2Point(&npc_position_cache.player.xyz, &npc_grenade_target, &distance);
        if ((sint32)distance < 768)
            return candidate;
    }
    return -1;
}

static uint32 NPCRollTowardPath(GAME_OBJECT *actor)
{
    uint8 *graph;
    NPC_STATE *state;
    uint32 selected, idx, flags, request;
    VEC3 start, finish;
    CHARACTER_MOVEMENT *character;
    FUNCTION_MARKER(0x8005BEB4, "SCUS_942.40");
    state = actor->state;
    if ((sint16)state->action_ticks == 32766)
    {
        selected = getPointActionLink(level_path_cursor.vertices, actor);
        graph = level_path_cursor.vertices;
        start.v[0] = npc_path_node(graph, selected)->position[0];
        start.v[1] = npc_path_node(graph, selected)->position[1];
        start.v[2] = npc_path_node(graph, selected)->position[2];
        NPCPathDeltaToAction(actor, &start, &state->action_dir.xyz);
        idx = state->node;
        graph = level_path_cursor.vertices;
        finish.v[0] = npc_path_node(graph, idx)->position[0];
        idx = state->node;
        finish.v[1] = npc_path_node(graph, idx)->position[1];
        idx = state->node;
        finish.v[2] = npc_path_node(graph, idx)->position[2];
        character = actor->movement->character;
        character->route_dirty = 1;
        character = actor->movement->character;
        character->route_start.u[0] = finish.v[0];
        character->route_start.u[1] = finish.v[1];
        character->route_start.u[2] = finish.v[2];
        character->route_start.u[3] = 0;
        character = actor->movement->character;
        character->route_end.u[0] = start.v[0];
        character->route_end.u[1] = start.v[1];
        character->route_end.u[2] = start.v[2];
        character->route_end.u[3] = 0;
        flags = state->flags;
        state->action_ticks = 32767;
        state->node_request = selected | 0x80;
        npc_point_move_mode = (uint16)5;
        state->attack_hold = 0;
        state->flags = flags | 0x1000;
        return 5;
    }
    flags = state->flags & 0x1000;
    if (flags)
        return flags;
    request = state->node_request & 0x80;
    if (request)
    {
        CASRequestAction(actor->identity, 46);
        request = state->node_request & 0x7F;
        state->node_request = request;
    }
    else
        state->action_ticks = 0;
    return request;
}

static uintptr NPCRollAwayFromPath(GAME_OBJECT *actor)
{
    uint8 *graph;
    NPC_STATE *state;
    uint32 idx, flags, anim_flags, request;
    VEC3 start, finish;
    CHARACTER_MOVEMENT *character;
    FUNCTION_MARKER(0x8005C09C, "SCUS_942.40");
    state = actor->state;
    if ((sint16)state->action_ticks == 32766)
    {
        idx = state->node;
        graph = level_path_cursor.vertices;
        start.v[0] = npc_path_node(graph, idx)->position[0];
        idx = state->node;
        start.v[1] = npc_path_node(graph, idx)->position[1];
        idx = state->node;
        start.v[2] = npc_path_node(graph, idx)->position[2];
        NPCPathDeltaToAction(actor, &start, &state->action_dir.xyz);
        idx = state->node_request;
        graph = level_path_cursor.vertices;
        finish.v[0] = npc_path_node(graph, idx)->position[0];
        idx = state->node_request;
        finish.v[1] = npc_path_node(graph, idx)->position[1];
        idx = state->node_request;
        finish.v[2] = npc_path_node(graph, idx)->position[2];
        character = actor->movement->character;
        character->route_dirty = 1;
        character = actor->movement->character;
        character->route_start.u[0] = finish.v[0];
        character->route_start.u[1] = finish.v[1];
        character->route_start.u[2] = finish.v[2];
        character->route_start.u[3] = 0;
        character = actor->movement->character;
        character->route_end.u[0] = start.v[0];
        character->route_end.u[1] = start.v[1];
        character->route_end.u[2] = start.v[2];
        character->route_end.u[3] = 0;
        flags = state->flags;
        state->action_ticks = 32767;
        npc_point_move_mode = (uint16)5;
        state->attack_hold = 0;
        state->flags = flags | 0x1000;
        return 5u;
    }
    flags = state->flags & 0x1000;
    if (flags)
        return flags;
    anim_flags = actor->character_animation->flags[0];
    npc_point_move_mode = (uint16)5;
    anim_flags &= 0x400;
    if (anim_flags)
        return anim_flags;
    idx = state->node;
    request = state->node_request;
    if (request == idx)
        state->action_ticks = 0;
    else
    {
        state->node_request = idx;
        return CASRequestAction(actor->identity, 46);
    }
    return request;
}

static uint32 NPCNavigateActionPath(GAME_OBJECT *actor)
{
    uint8 *graph;
    NPC_STATE *state;
    uint32 idx, step_x, step_z, pred_x, pred_z;
    VEC3 dir;
    uint32 along;
    sint32 point_x, point_z;
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x8005C2AC, "SCUS_942.40");
    state = actor->state;
    idx = state->node_request;
    graph = level_path_cursor.vertices;
    point_x = npc_path_node(graph, idx)->position[0];
    idx = state->node_request;
    npc_path_node(graph, idx)->position[1];
    idx = state->node_request;
    point_z = npc_path_node(graph, idx)->position[2];
    step_x = whole(actor->movement->translation.next[1].u[0]);
    whole(actor->movement->translation.next[1].u[1]);
    step_z = whole(actor->movement->translation.next[1].u[2]);
    pred_x = actor->movement->translation.next[0].u[0] + step_x;
    movement = actor->movement;
    (void)movement->translation.next[0].u[1];
    pred_z = actor->movement->translation.next[0].u[2] + step_z;
    dir.v[0] = point_x - pred_x;
    dir.v[1] = 0;
    dir.v[2] = point_z - pred_z;
    GTEMath_VectorNormal(&dir, &dir);
    along = state->action_dir.u[0] * dir.v[0] + state->action_dir.u[2] * dir.v[2];
    if ((sint32)along <= 0)
        state->action_ticks = 0;
    return along;
}

static uint32 NPCWalkToPoint(GAME_OBJECT *actor)
{
    uint8 *graph;
    NPC_STATE *state;
    uint32 node_idx, flags;
    VEC3 pos;
    FUNCTION_MARKER(0x8005C470, "SCUS_942.40");
    state = actor->state;
    if ((sint16)state->action_ticks == 32766)
    {
        node_idx = state->node;
        graph = level_path_cursor.vertices;
        pos.v[0] = npc_path_node(graph, node_idx)->position[0];
        node_idx = state->node;
        pos.v[1] = npc_path_node(graph, node_idx)->position[1];
        node_idx = state->node;
        pos.v[2] = npc_path_node(graph, node_idx)->position[2];
        NPCPathDeltaToAction(actor, &pos, &state->action_dir.xyz);
        state->action_ticks = 0x7FFF;
        flags = state->flags;
        npc_point_move_mode = (uint16)5;
        flags |= 0x1000;
        state->flags = flags;
        return flags;
    }
    if (!(state->flags & 0x1000))
    {
        state->move_mode = 6;
        return NPCNavigateActionPath(actor);
    }
    return 6;
}

static uint32 NPCStrafeTowardPath(GAME_OBJECT *actor)
{
    uint8 *graph;
    NPC_STATE *state;
    uint32 selected, idx, flags;
    VEC3 start, finish;
    CHARACTER_MOVEMENT *character;
    FUNCTION_MARKER(0x8005C55C, "SCUS_942.40");
    state = actor->state;
    if ((sint16)state->action_ticks == 32766)
    {
        selected = getPointActionLink(level_path_cursor.vertices, actor);
        graph = level_path_cursor.vertices;
        start.v[0] = npc_path_node(graph, selected)->position[0];
        start.v[1] = npc_path_node(graph, selected)->position[1];
        start.v[2] = npc_path_node(graph, selected)->position[2];
        NPCPathDeltaToAction(actor, &start, &state->action_dir.xyz);
        idx = state->node;
        graph = level_path_cursor.vertices;
        finish.v[0] = npc_path_node(graph, idx)->position[0];
        idx = state->node;
        finish.v[1] = npc_path_node(graph, idx)->position[1];
        idx = state->node;
        finish.v[2] = npc_path_node(graph, idx)->position[2];
        character = actor->movement->character;
        character->route_dirty = 1;
        character = actor->movement->character;
        character->route_start.u[0] = finish.v[0];
        character->route_start.u[1] = finish.v[1];
        character->route_start.u[2] = finish.v[2];
        character->route_start.u[3] = 0;
        character = actor->movement->character;
        character->route_end.u[0] = start.v[0];
        character->route_end.u[1] = start.v[1];
        character->route_end.u[2] = start.v[2];
        character->route_end.u[3] = 0;
        state->action_ticks = 32767;
        flags = state->flags;
        state->node_request = selected;
        npc_point_move_mode = (uint16)5;
        state->flags = flags | 0x1000;
    }
    else if (!(state->flags & 0x1000))
    {
        npc_point_move_mode = (uint16)7;
        NPCNavigateActionPath(actor);
    }
    npc_selection.aimer = actor->identity;
    state->attack_hold = 127;
    state->fire_ticks = 0;
    return 127;
}

static uint32 NPCStrafeAwayFromPath(GAME_OBJECT *actor)
{
    uint8 *graph;
    NPC_STATE *state;
    uint32 idx, flags, actor_id, ticks, reply, x;
    VEC3 start, finish;
    CHARACTER_MOVEMENT *character;
    FUNCTION_MARKER(0x8005C728, "SCUS_942.40");
    state = actor->state;
    if ((sint16)state->action_ticks == 32766)
    {
        idx = state->node;
        graph = level_path_cursor.vertices;
        start.v[0] = npc_path_node(graph, idx)->position[0];
        idx = state->node;
        start.v[1] = npc_path_node(graph, idx)->position[1];
        idx = state->node;
        start.v[2] = npc_path_node(graph, idx)->position[2];
        NPCPathDeltaToAction(actor, &start, &state->action_dir.xyz);
        idx = state->node_request;
        graph = level_path_cursor.vertices;
        finish.v[0] = npc_path_node(graph, idx)->position[0];
        idx = state->node_request;
        finish.v[1] = npc_path_node(graph, idx)->position[1];
        idx = state->node_request;
        finish.v[2] = npc_path_node(graph, idx)->position[2];
        character = actor->movement->character;
        character->route_dirty = 1;
        character = actor->movement->character;
        character->route_start.u[0] = finish.v[0];
        character->route_start.u[1] = finish.v[1];
        character->route_start.u[2] = finish.v[2];
        character->route_start.u[3] = 0;
        character = actor->movement->character;
        character->route_end.u[0] = start.v[0];
        character->route_end.u[1] = start.v[1];
        character->route_end.u[2] = start.v[2];
        character->route_end.u[3] = 0;
        state->action_ticks = 32767;
        flags = state->flags;
        state->node_request = state->node;
        npc_point_move_mode = (uint16)7;
        state->flags = flags | 0x1000;
        state->attack_hold = 127;
        state->fire_ticks = 0;
        actor_id = (uint16)actor->identity;
        npc_selection.aimer = actor_id;
        return actor_id;
    }
    flags = state->flags & 0x1000;
    if (flags)
        return flags;
    state->attack_hold = 127;
    state->fire_ticks = 0;
    actor_id = (uint16)actor->identity;
    npc_point_move_mode = (uint16)7;
    npc_selection.aimer = actor_id;
    NPCNavigateActionPath(actor);
    ticks = (sint16)state->action_ticks;
    reply = ticks;
    if ((sint32)ticks <= 0)
    {
        x = state->action_dir.u[0];
        state->attack_hold = 0;
        npc_selection.point_action_actor = 65535;
        state->action_dir.u[0] = 0 - x;
        state->flags |= 0x1000;
        state->action_dir.u[2] = 0 - state->action_dir.u[2];
        reply = state->action_dir.u[2];
    }
    return reply;
}

void initPointAction(uint8 *graph, GAME_OBJECT *actor, sint32 default_action)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object, *weapon_object;
    NPC_STATE *state;
    uint32 initial_flags, flags, node_idx, actor_idx, action, player_id;
    uint32 type_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 weapon;
    uint32 parent;
    GAME_OBJECT *player, *parent_actor;
    const NPC_POINT_PROGRAM *program;
    uint32 selected_id;
    sint32 id;
    FUNCTION_MARKER(0x8005C9E4, "SCUS_942.40");
    state = actor->state;
    initial_flags = state->flags;
    node_idx = state->node;
    state->flags = initial_flags | 0x800;
    action = npc_path_node(graph, node_idx)->flags & 15;
    if (!action)
        action = default_action;
    if (!action)
        goto clear_current;
    player_id = player_actor_index;
    objects = level_object_table();
    player = level_object_from(objects, player_id)->actor;
    if ((sint16)player->parameters->health <= 0)
        goto clear_current;
    state->flags = initial_flags | 0xC00;
    if (state->awareness && action != (uint32)default_action)
    {
        switch (action)
        {
            case 1:
                id = actor->identity;
                if (id != 666)
                {
                    object = level_object_at(id);
                    type_idx = object->definition_index;
                    defs = level_definition_table();
                    if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 101 && !(uint8)object->flags)
                    {
                        flags = object->flags & 0x3000;
                        if (flags != 0x1000 && flags != 0x2000)
                        {
                            if (player_actor->target->target_identity == id && (sint16)player_actor->target->probability >= 51)
                            {
                                NPCRequestAction86(actor);
                                goto cancel;
                            }
                        }
                    }
                }
                state->program = &npc_point_programs[0];
                goto finish;
            case 2:
                if (!state->awareness || state->flags & 0x100)
                    goto cancel;
                state->program = &npc_point_programs[1];
                state->node_request = state->node;
                goto finish;
            case 3:
                if (state->awareness != 2 || !grenade_objects.actors[1]->flags[0] || NPCGetGrenadeLink(actor) < 0)
                    goto cancel;
                grenade_objects.npc_thrower_identity = actor->identity;
                state->attack_hold = 0;
                object = level_object_at(actor->identity);
                weapon = (uint8)object->flags;
                if (weapon)
                {
                    if (weapon == 19)
                        goto interaction_sequence;
                }
                else if ((object->flags & 0x3000) == 0x1000)
                    goto interaction_sequence;
                object = level_object_at(actor->identity);
                weapon = (uint8)object->flags;
                if (weapon)
                {
                    if (weapon == 20)
                        goto interaction_sequence;
                }
                else
                {
                    flags = object->flags & 0x3000;
                    if (flags != 0x1000 && flags == 0x2000)
                        goto interaction_sequence;
                }
                id = actor->identity;
                objects = level_object_table();
                actor_idx = actor->identity;
                object = level_object_from(objects, id);
                weapon_object = level_object_from(objects, actor_idx);
                flags = weapon_object->flags & 0x3000;
                npc_saved_weapon_kind = ((uint8)object->flags);
                level_object_set_flags(weapon_object, flags == 0x2000 ? 20 : 19, 0xFF);
            interaction_sequence:
                state->program = &npc_point_programs[7];
                goto finish;
            case 4:
                if (((sint16)level_metadata.selected_level) != 13)
                    goto default_sequence;
                id = actor->identity;
                if (id == 666)
                    goto default_sequence;
                type_idx = level_object_at(id)->definition_index;
                defs = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) != 101)
                    goto default_sequence;
                state->flags &= 0xFFFFFBFF;
                NPC_STATE *fresh = actor->state;
                fresh->flags |= 0x80000;
                goto finish;
            case 5:
                state->program = &npc_point_programs[4];
                goto finish;
            case 7:
                if (!state->awareness || state->flags & 0x100 || (sint16)npc_selection.point_action_actor >= 0)
                    goto cancel;
                state->program = &npc_point_programs[2];
                state->node_request = state->node;
                npcRequestKneelRelease(actor);
                selected_id = (uint16)actor->identity;
                npc_selection.aimer = actor->identity;
                npc_selection.point_action_actor = (uint16)selected_id;
                goto finish;
            default:
                goto clear_current;
        }
    }
    if (action == 4)
    {
        if (initial_flags & 8)
        {
            id = actor->identity;
            parent = level_object_from(objects, id)->reference_id;
            parent_actor = level_object_from(objects, parent)->actor;
            if (!parent_actor || parent_actor->flags[1] & 0x80)
                goto cancel;
            state->program = &npc_point_programs[6];
            SysPostMessage(20, 3, actor->identity, (sint32)parent, 0, 0, 0, 0);
            actor->runtime_flags[3] &= 0xFE;
            state->flags &= 0xFFFFFFF7;
            SysPlayXA(((uint16)actor->identity & 3) + 378, actor, 0);
            if (!(state->flags & 0x20000))
            {
                CobjAddCollisionBoxGobj(actor, 1, 0, 1, 1);
                state->flags |= 0x20000;
            }
            goto finish;
        }
    default_sequence:
        state->program = &npc_point_programs[5];
        goto finish;
    }
    if (action != 6)
    {
        state->flags = (initial_flags | 0xC00) & 0xFFFFFBFF;
        return;
    }
    state->program = &npc_point_programs[3];
    goto finish;
cancel:
    state->flags &= 0xFFFFFBFF;
    goto finish;
clear_current:;
    state->flags &= 0xFFFFFBFF;
    return;
finish:
    flags = state->flags;
    if (!(flags & 0x400))
        return;
    program = state->program;
    state->flags = flags & 0xFFFFF7FF;
    state->step = 0;
    state->action_ticks = program->actions[0].duration;
    program = state->program;
    state->move_mode = (uint8)program->actions[0].move_mode;
    program = state->program;
    flags = state->flags;
    flags = (program->actions[0].hold_fire != 0) ? flags | 0x8000 : flags & 0xFFFF7FFF;
    state->flags = flags;
    program = state->program;
    doPointAction(actor, program->actions[0].action);
}

sint32 NPCPathDeltaToAction(GAME_OBJECT *actor, const VEC3 *point, VEC3 *action)
{
    ACTOR_MOVEMENT *movement;
    uint32 x;
    sint32 reply;
    VEC3 delta;
    FUNCTION_MARKER(0x8005B438, "SCUS_942.40");
    movement = actor->movement;
    x = movement->translation.cur[0].u[0];
    delta.u[1] = 0;
    delta.u[0] = point->u[0] - x;
    delta.u[2] = point->u[2] - movement->translation.cur[0].u[2];
    reply = GTEMath_VectorNormal(&delta, &delta);
    action->u[0] = delta.u[0];
    action->u[1] = delta.u[1];
    action->u[2] = delta.u[2];
    return reply;
}

void doPointAction(GAME_OBJECT *actor, sint32 action)
{
    const NPC_POINT_DISPATCH *dispatch;
    sint32 event;
    FUNCTION_MARKER(0x8005C96C, "SCUS_942.40");
    dispatch = &npc_point_dispatch[(uint32)action];
    event = dispatch->event;
    if (event)
        CASRequestAction(actor->identity, event);
    switch (dispatch->kind)
    {
        case NPC_POINT_NONE:
            return;
        case NPC_POINT_SINT32:
            dispatch->invoke.signed_result(actor);
            return;
        case NPC_POINT_UINT32:
            dispatch->invoke.unsigned_result(actor);
            return;
        case NPC_POINT_UINTPTR:
            dispatch->invoke.pointer_result(actor);
            return;
        case NPC_POINT_INTPTR:
            dispatch->invoke.mixed_result(actor);
            return;
        case NPC_POINT_VOID:
            dispatch->invoke.effect(actor);
            return;
    }
}
