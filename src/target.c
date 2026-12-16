#include "game.h"

#include "target.h"

#include "camera.h"
#include "debug.h"
#include "geometry.h"
#include "weapon.h"
#include "runtime.h"
#include "player.h"

#include "npc.h"
#include "damage.h"

static sint32 target_distance(GAME_OBJECT *actor);
static uintptr target_stance(GAME_OBJECT *actor);
static uint32 target_score_tracking(GAME_OBJECT *actor);
static uintptr target_aim(GAME_OBJECT *actor);
static sint32 target_score_motion(GAME_OBJECT *actor);
static sint32 target_burst(GAME_OBJECT *actor);
static sint32 check_cone(GAME_OBJECT *actor, sint32 target_index, uint8 mode);
static sint32 target_select(GAME_OBJECT *actor);
TARGET_SCORE_PROFILE target_score_profiles[TARGET_PROFILE_COUNT] = {
    {2560, 0, 0,  0,  3,  100, 0,  0,   0,     0,     64536, 75   },
    {2560, 0, 0,  0,  0,  0,   3,  200, 65486, 65436, 64536, 65526},
    {2880, 5, 80, 40, 10, 20,  16, 80,  65516, 65496, 64536, 65526},
};

uint16 default_hit_material = 0;

TARGET_CONTROL common_target_control;
TARGET_FILTER_CALLBACK target_filter;
TARGET_CONTROL npc_target_controls[NPC_MOVEMENT_SLOT_COUNT];
TARGET_CONTROL baseext_target_control;
TARGET_CONTROL museum_target_control;
TARGET_CONTROL museum2_target_control;

static const TARGET_SCORER distance_score = {TARGET_SCORER_SIGNED, {.signed_word = target_distance}};
static const TARGET_SCORER stance_score = {TARGET_SCORER_POINTER, {.pointer_word = target_stance}};
static const TARGET_SCORER tracking_score = {TARGET_SCORER_UNSIGNED, {.unsigned_word = target_score_tracking}};
static const TARGET_SCORER movement_score = {TARGET_SCORER_POINTER, {.pointer_word = target_aim}};
static const TARGET_SCORER heading_score = {TARGET_SCORER_SIGNED, {.signed_word = target_score_motion}};
static const TARGET_SCORER burst_score = {TARGET_SCORER_SIGNED, {.signed_word = target_burst}};

static void target_score_invoke(const TARGET_SCORER *scorer, GAME_OBJECT *actor)
{
    switch (scorer->kind)
    {
        case TARGET_SCORER_SIGNED:
            (void)scorer->function.signed_word(actor);
            return;
        case TARGET_SCORER_UNSIGNED:
            (void)scorer->function.unsigned_word(actor);
            return;
        case TARGET_SCORER_POINTER:
            (void)scorer->function.pointer_word(actor);
            return;
        default:
            DEBUG_OUTPUT(fputs("SF: invalid target scorer kind\n", stderr));
            abort();
    }
}

void target_control_module_reset(GAME_MODULE_ID module)
{
    if (module == GAME_MODULE_BASEEXT)
        baseext_target_control = (TARGET_CONTROL){0};
    else if (module == GAME_MODULE_MUSEUM)
        museum_target_control = (TARGET_CONTROL){0};
    else if (module == GAME_MODULE_MUSEUM2)
        museum2_target_control = (TARGET_CONTROL){0};
}

sint32 TargetInitGobj(GAME_OBJECT *actor, TARGET_CONTROL *control, sint32 kind)
{
    uint32 now, score_idx;
    FUNCTION_MARKER(0x80032784, "SCUS_942.40");
    XASSERT((uint32)kind <= TARGET_PROFILE_COUNT);
    if ((uint32)kind > TARGET_PROFILE_COUNT)
    {
        DEBUG_OUTPUT(fputs("SF: invalid native target kind\n", stderr));
        abort();
    }
    if (!control)
    {
        control = memory_alloc(sizeof(*control));
        /* sf-target-control-fresh-native-initialization */
        *control = (TARGET_CONTROL){0};
    }
    actor->target = control;
    for (score_idx = TARGET_SCORE_COUNT; score_idx != 0; --score_idx)
    {
        control->scores[score_idx - 1] = 0;
    }
    control->profile = kind ? target_score_profiles + (uint32)kind - 1 : NULL;
    switch (kind)
    {
        case 1:
        case 2:
            control->scorers[0] = &distance_score;
            control->scorers[1] = &stance_score;
            control->scorers[2] = &tracking_score;
            control->scorers[3] = &movement_score;
            control->scorers[4] = &heading_score;
            control->scorers[5] = NULL;
            break;
        case 3:
            control->scorers[0] = &distance_score;
            control->scorers[1] = &tracking_score;
            control->scorers[2] = &movement_score;
            control->scorers[3] = &heading_score;
            control->scorers[4] = &burst_score;
            control->scorers[5] = NULL;
            break;
        case 0:
            control->scorers[0] = NULL;
            break;
    }
    control->tracking_progress = 0x80000000;
    now = scene_update_clock;
    control->tracking_stamp = 0;
    control->material = 0;
    control->enabled = 0;
    control->threat = 0;
    control->burst_stamp = 0;
    control->flags &= 0xFFFFFFF5;
    control->target_identity = -1;
    control->burst_identity = -1;
    control->previous_identity = -1;
    control->secondary_identity = -1;
    control->hit_identity = -1;
    control->aim_stamp = now;
    control->shot_stamp = now;
    control->flags |= 1;
    return -1;
}

static sint32 target_heading_difference(sint32 difference)
{
    if (difference < 0)
        difference += 4096u;
    if (difference >= 2049)
        difference = 4096u - difference;
    return difference;
}

static uint32 target_weapon_offset(sint32 id, sint32 player_id)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 offset;
    uint32 kind;
    if (id == player_id)
        return player_weapon_kind << 5;
    desc = level_object_at(id);
    offset = (uint32)(uint8)desc->flags << 5;
    if (offset)
        return offset;
    kind = desc->flags & 0x3000;
    return kind == 0x1000 ? 608 : (kind == 0x2000 ? 640 : 0);
}

static sint32 target_distance(GAME_OBJECT *actor)
{
    TARGET_CONTROL *control;
    GAME_OBJECT *target;
    NPC_STATE *npc;
    sint32 distance, score;
    FUNCTION_MARKER(0x80030DA8, "SCUS_942.40");
    control = actor->target;
    target = level_object_at(control->target_identity)->actor;
    if (actor->runtime_flags[2] == 2 && (uint32)target->identity == player_actor_index)
        npc = actor->state;
    else if (target->runtime_flags[2] == 2 && (uint32)actor->identity == player_actor_index)
        npc = target->state;
    else
    {
        VEC3 pos;
        pos.u[0] = target->animation->frame->world.t[0];
        pos.u[1] = target->animation->frame->world.t[1];
        pos.u[2] = target->animation->frame->world.t[2];
        pos.u[1] = 0 - pos.u[1];
        distance = GameSysFuzzyMathXZDistance(&pos, &actor->movement->translation.cur[0].xyz);
        goto distance_score;
    }
    distance = (sint16)npc->player_distance;
distance_score:
    score = (sint32)((uint32)(sint16)control->profile->distance - distance) >> 5;
    control->scores[0] = (uint16)score;
    return score;
}

static uintptr target_stance(GAME_OBJECT *actor)
{
    TARGET_CONTROL *control;
    GAME_OBJECT *target;
    CHARACTER_ANIMATION *anim;
    uintptr reply;
    FUNCTION_MARKER(0x80030EEC, "SCUS_942.40");
    control = actor->target;
    target = level_object_at(control->target_identity)->actor;
    if ((uint32)actor->identity == player_actor_index)
    {
        if ((actor->character_animation->flags[0] & 0x100002) == 0x100002)
            control->scores[10] = control->profile->stance_weight;
    }
    else
        control->scores[10] = 0;
    anim = target->character_animation;
    reply = (uintptr)anim;
    if (anim)
    {
        reply = 2;
        if ((uint32)anim->mode.kind == 2)
        {
            reply = control->profile->stance_weight;
            control->scores[10] = (uint16)reply;
        }
    }
    return reply;
}

static uint32 target_score_tracking(GAME_OBJECT *actor)
{
    TARGET_CONTROL *control;
    uint32 tracked = 0, class_match, progress, result;
    sint32 id, rate;
    FUNCTION_MARKER(0x80030FA4, "SCUS_942.40");
    control = actor->target;
    if ((uint32)actor->identity == player_actor_index)
    {
        sint32 target_id = control->target_identity;
        LEVEL_OBJECT_TABLE table = level_object_table();
        uint32 flags = control->flags;
        GAME_OBJECT *target = level_object_from(table, target_id)->actor;
        if (flags & 2)
            tracked = target->identity == control->previous_identity;
    }
    else if (control->flags & 2 && control->target_identity == control->previous_identity && actor->state->flags & 0x100)
        tracked = 1;
    if (!tracked)
    {
        progress = control->tracking_progress;
        result = control->profile->untracked_weight;
        control->scores[7] = (uint16)result;
        if ((sint32)progress >= 0)
        {
            uint32 now = scene_update_clock;
            result = progress | 0x80000000;
            control->tracking_progress = result;
            control->tracking_stamp = now;
        }
        return result;
    }
    if ((uint32)actor->identity == player_actor_index)
    {
        if (game_debug_options.enhanced_combat)
            control->scores[7] = 200;
        return 200;
    }
    progress = control->tracking_progress;
    if ((sint32)progress < 0)
    {
        uint32 elapsed = scene_update_clock - control->tracking_stamp;
        if ((sint32)elapsed >= 40)
            control->tracking_stamp = scene_update_clock;
        else
        {
            control->tracking_stamp = scene_update_clock - ((progress & 0x7FFFFFFF) << 2) * (40 - elapsed) / 40;
        }
    }
    progress = (scene_update_clock - control->tracking_stamp) >> 2;
    if (progress >= 129)
        progress = 128;
    control->tracking_progress = progress;
    id = actor->identity;
    class_match = 0;
    if (id != 666)
    {
        uint32 definition_idx = level_object_at(id)->definition_index;
        class_match = ((sint16)(uint16)level_definition_read(definition_idx).classification) == 2;
    }
    if (class_match || actor->state->flags & 0x20000000)
        rate = actor->state->role == 3 ? 4 : 10;
    else if (((sint16)level_metadata.selected_level) || (uint32)control->target_identity == player_actor_index)
        rate = level_settings.aim_rate;
    else
        rate = 3;
    result = rate * progress;
    if (game_session.hard && (uint32)control->target_identity == player_actor_index)
        result = (rate + 6u) * progress;
    {
        sint32 cap, score = (sint16)result;
        control->scores[7] = (uint16)result;
        cap = (sint16)control->profile->tracking_cap;
        result = cap < score;
        if (result)
            control->scores[7] = (uint16)cap;
    }
    return result;
}

static uintptr target_aim(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_TABLE objects;
    TARGET_CONTROL *control;
    TARGET_SCORE_PROFILE *profile;
    GAME_OBJECT *target;
    CHARACTER_ANIMATION *anim;
    uintptr reply;
    uint32 player_id;
    sint32 id, target_id;
    FUNCTION_MARKER(0x8003129C, "SCUS_942.40");
    control = actor->target;
    target_id = control->target_identity;
    id = actor->identity;
    objects = level_object_table();
    player_id = player_actor_index;
    target = level_object_from(objects, target_id)->actor;
    if ((uint32)id == player_id)
    {
        uint32 mode = actor->character_animation->flags[0] >> 20 & 1;
        uint32 elapsed;
        sint32 cap;
        if (!(actor->character_animation->flags[0] & 2) || mode != target_tracking.player_aim_mode || actor->character_animation->flags[0] & 0x01001400)
        {
            uint32 now = scene_update_clock;
            target_tracking.player_aim_mode = mode;
            control->aim_stamp = now;
        }
        elapsed = (scene_update_clock - control->aim_stamp) >> 2;
        if (elapsed >= 101)
            elapsed = 100;
        reply = (uint32)(sint16)control->profile->player_aim_gain * elapsed;
        control->scores[6] = (uint16)reply;
        reply = (uint32)(sint32)(sint16)reply;
        cap = (sint16)control->profile->player_aim_cap;
        if (cap < (sint32)reply)
            control->scores[6] = (uint16)cap;
        return reply;
    }
    anim = target->character_animation;
    reply = (uintptr)anim;
    if (!anim)
    {
        control->scores[8] = 0;
        return reply;
    }
    {
        if (anim->flags[0] & 0x400)
        {
            control->aim_stamp = 0 - scene_update_clock;
            reply = control->profile->jumping_weight;
            control->scores[8] = (uint16)reply;
        }
        else if (anim->flags[0] & 8)
        {
            control->aim_stamp = scene_update_clock;
            reply = control->profile->movement_weight;
            control->scores[8] = (uint16)reply;
        }
        else
        {
            uint32 timestamp, elapsed;
            sint32 base, decline;
            profile = control->profile;
            timestamp = control->aim_stamp;
            base = (sint16)profile->movement_weight;
            if ((sint32)timestamp < 0)
            {
                timestamp = 0 - timestamp;
                base = (sint16)profile->jumping_weight;
            }
            elapsed = (scene_update_clock - timestamp) >> 2;
            if (elapsed >= 101)
                elapsed = 100;
            decline = (0 - elapsed) * (uint32)level_settings.aim_rate;
            reply = (uint32)base - (uint32)decline;
            if (base < decline)
                control->scores[8] = (uint16)reply;
        }
    }
    return reply;
}

static sint32 target_score_motion(GAME_OBJECT *actor)
{
    TARGET_CONTROL *control;
    GAME_OBJECT *target;
    FRAME *frame;
    ACTOR_MOVEMENT *movement;
    uint32 weapon_offset, reply;
    VEC4 pos;
    VEC3 point, forward;
    sint32 angle, target_angle, gap, score = 0;
    FUNCTION_MARKER(0x80031488, "SCUS_942.40");
    control = actor->target;
    target = level_object_at(control->target_identity)->actor;
    frame = actor->animation->frame;
    movement = actor->movement;
    pos.u[0] = movement->translation.cur[0].u[0];
    pos.u[1] = movement->translation.cur[0].u[1];
    pos.u[2] = movement->translation.cur[0].u[2];
    pos.u[3] = movement->translation.cur[0].u[3];
    point.u[0] = target->animation->frame->world.t[0];
    point.u[1] = 0u - target->animation->frame->world.t[1];
    point.u[2] = target->animation->frame->world.t[2];
    forward.u[0] = frame->world.m[0][2];
    forward.u[1] = -frame->world.m[1][2];
    forward.u[2] = frame->world.m[2][2];
    angle = ratan2((sint32)forward.u[2], (sint32)forward.u[0]);
    target_angle = ratan2((sint32)(point.u[2] - pos.u[2]), (sint32)(point.u[0] - pos.u[0]));
    gap = target_heading_difference((sint32)((uint32)angle - (uint32)target_angle));
    if (actor->runtime_flags[2] == 2)
        NPCPickAimer(actor->identity, gap);
    if ((uint32)actor->identity == player_actor_index)
    {
        if (gap < 113)
            score = (sint32)(113u - gap) >> 1;
        else if (gap >= 1025)
            score = (sint32)(1024u - gap) >> 5;
        weapon_offset = target_weapon_offset(actor->identity, (sint32)player_actor_index);
        reply = gap < 1201;
        if ((weapon_profile(weapon_offset >> 5)->flags >> 3 & 7) == 2 && !reply)
            score = -3000;
        control->scores[2] = (uint16)score;
        return (sint32)reply;
    }
    if (game_session.scripted && (uint32)target->identity == player_actor_index)
    {
        control->scores[1] = (uint16)-5000;
        return -5000;
    }
    {
        reply = target->character_animation ? target->character_animation->flags[0] & 8 : 0;
    }
    if (!reply)
    {
        control->scores[1] = 0;
        return (sint32)reply;
    }
    {
        VEC4 velocity[2];
        uint32 axis;
        movement = target->movement;
        for (axis = 0; axis < 4; ++axis)
        {
            velocity[0].u[axis] = movement->translation.cur[2].u[axis];
        }
        movement = actor->movement;
        for (axis = 0; axis < 4; ++axis)
        {
            velocity[1].u[axis] = movement->translation.cur[2].u[axis];
        }
        angle = ratan2((sint32)(velocity[0].u[2] - velocity[1].u[2]), (sint32)(velocity[0].u[0] - velocity[1].u[0]));
        gap = target_heading_difference((sint32)((uint32)target_angle - (uint32)angle));
    }
    if (gap >= 1025)
        gap = 2048u - gap;
    reply = (uint32)gap << 4;
    reply = (sint32)((reply - gap) << 3) >> 11;
    control->scores[1] = (uint16)(0 - reply);
    return (sint32)reply;
}

static sint32 target_burst(GAME_OBJECT *actor)
{
    TARGET_CONTROL *control;
    TARGET_SCORE_PROFILE *profile;
    uint32 limit;
    sint32 product, cap, result;
    FUNCTION_MARKER(0x80031858, "SCUS_942.40");
    control = actor->target;
    profile = control->profile;
    limit = (sint32)(sint16)profile->burst_window;
    if (control->burst_identity != control->target_identity)
        goto reset;
    if (limit < scene_update_clock - control->burst_stamp)
        goto reset;
    if (limit < control->burst_stamp - control->previous_burst_stamp)
        goto reset;
    product = profile->burst_weight * control->burst_count;
    control->scores[4] = (uint16)product;
    product = (sint16)product;
    cap = (sint16)control->profile->burst_cap;
    result = cap < product;
    if (result)
        control->scores[4] = (uint16)cap;
    return result;
reset:
    control->burst_identity = (sint16)(uint16)0xFFFF;
    control->burst_count = ((uint8)0);
    control->previous_burst_stamp = 0;
    control->burst_stamp = 0;
    control->scores[4] = 0;
    return -1;
}

static uint32 target_reset(TARGET_CONTROL *control)
{
    FUNCTION_MARKER(0x80031918, "SCUS_942.40");
    control->aim_stamp = scene_update_clock;
    control->burst_identity = (sint16)(uint16)0xFFFF;
    control->burst_count = ((uint8)0);
    control->previous_burst_stamp = 0;
    control->burst_stamp = 0;
    control->probability = 0;
    control->tracking_stamp = 0;
    control->tracking_progress = 0x80000000;
    return 0x80000000;
}

void TargetCalcProb(sint32 idx)
{
    LEVEL_OBJECT_TABLE table;
    GAME_OBJECT *actor;
    TARGET_CONTROL *control;
    GAME_OBJECT *target;
    uint32 profile_offset;
    uint32 sum;
    uint32 slot;
    sint32 target_id, identity, penalty = 0;
    FUNCTION_MARKER(0x8003194C, "SCUS_942.40");
    table = level_object_table();
    actor = level_object_from(table, idx)->actor;
    control = actor->target;
    if ((sint32)((uint32)(sint32)(sint16)actor->parameters->health) <= 0 || ((sint16)weapon_taser.target_identity) == idx)
    {
        target_reset(control);
        control->target_identity = (sint16)(uint16)0xFFFF;
        return;
    }
    target_id = control->target_identity;
    if (target_id < 0)
    {
        target_reset(control);
        return;
    }
    target = level_object_from(table, target_id)->actor;
    for (slot = 0; slot < 15; ++slot)
    {
        control->scores[slot] = 0;
    }
    for (slot = 0; slot < 10; ++slot)
    {
        const TARGET_SCORER *scorer = control->scorers[slot];
        if (!scorer)
            break;
        target_score_invoke(scorer, actor);
    }
    if (target->runtime_flags[2] - 1u < 2)
    {
        ANIMATION_LIGHTING *lighting = target->animation->lighting;
        sint32 brightness = lighting->color.r;
        brightness += lighting->color.g;
        brightness += lighting->color.b;
        if (brightness < 1024)
        {
            identity = actor->identity;
            if ((uint32)identity == player_actor_index)
            {
                if (!player_flashlight.node)
                    penalty = -20;
                goto score_table;
            }
            penalty = -40;
        }
    }
    identity = actor->identity;
score_table:
    profile_offset = target_weapon_offset(identity, (sint32)player_actor_index);
    control->probability = (uint16)((((uint8)weapon_profile(profile_offset >> 5)->damage_flags) & 0x3Fu) + penalty);
    for (slot = 0; slot < 15; ++slot)
    {
        sum = control->probability;
        sum += control->scores[slot];
        control->probability = (uint16)sum;
    }
    if ((sint32)(sum << 16) < 0)
        control->probability = 0;
    if ((uint32)idx != player_actor_index)
        return;
    if (!((sint16)control->probability < 15))
        return;
    if (!(control->flags & 2))
        return;
    if (!target_tracking.locked)
        return;
    profile_offset = target_weapon_offset(actor->identity, idx);
    if ((weapon_profile(profile_offset >> 5)->flags >> 3 & 7) == 1)
        control->probability = 15;
    return;
}

uint32 TargetAcquire(GAME_OBJECT *actor, sint32 mode)
{
    LEVEL_OBJECT_TABLE table;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    TARGET_CONTROL *control;
    GAME_OBJECT *peer;
    sint32 prev, selected, identity;
    FUNCTION_MARKER(0x8003320C, "SCUS_942.40");
    control = actor->target;
    prev = control->target_identity;
    if ((uint32)actor->runtime_flags[2] == 2)
    {
        selected = -1;
        if (actor->state->flags & 0x01000000)
        {
            identity = actor->identity;
            table = level_object_table();
            selected = level_object_from(table, identity)->reference_id;
            peer = level_object_from(table, selected)->actor;
            if ((sint16)peer->parameters->health > 0)
            {
                identity = peer->identity;
                if (identity != 666)
                {
                    desc = level_object_from(table, identity);
                    if (((sint16)(uint16)level_definition_read(desc->definition_index).classification) == 55)
                        selected = -1;
                }
            }
            else
                selected = -1;
        }
        if (selected < 0)
            selected = target_select(actor);
        control->target_identity = (sint16)(uint16)selected;
    }
    else
    {
        if (mode && (prev >= 0 || mode == 2))
        {
            if (mode == 1)
            {
                control->target_identity = (sint16)(uint16)retarget(actor);
                control->flags |= 8;
            }
            else if (mode == 2)
            {
                control->target_identity = (sint16)(uint16)0xFFFF;
                target_tracking.locked = 0;
            }
        }
        else if (target_tracking.locked && prev >= 0)
        {
            if (!(uint8)check_cone(actor, prev, 0))
                control->target_identity = (sint16)(uint16)0xFFFF;
        }
        else
            control->target_identity = (sint16)(uint16)target_select(actor);
        if (player_weapon_kind == 18 || player_weapon_kind == 21 && !player_flashlight.node)
            CASRequestAction(actor->identity, 45);
        else if (!(actor->character_animation->flags[0] & 0x02000000) && !player_flashlight.node)
        {
            if (actor->target->target_identity >= 0 && (uint8)check_cone(actor, control->target_identity, 0))
                CASRequestAction(actor->identity, 43);
            else
            {
                control->target_identity = (sint16)(uint16)0xFFFF;
                if (mode != 2)
                    CASRequestAction(actor->identity, 45);
                target_tracking.locked = 0;
            }
        }
        TargetCameraUpdate();
    }
    selected = control->target_identity;
    if (selected != prev)
        return target_reset(control);
    return selected;
}

sint32 TargetSetThreatLevel(sint32 idx)
{
    LEVEL_OBJECT_TABLE table;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    TARGET_CONTROL *control;
    uint32 threat, flags, reply;
    sint32 identity, score;
    FUNCTION_MARKER(0x80031D00, "SCUS_942.40");
    table = level_object_table();
    actor = level_object_from(table, idx)->actor;
    control = actor->target;
    threat = control->threat & 0xFFFF3FFF;
    if (control->target_identity < 0)
        goto inactive;
    identity = actor->identity;
    if ((uint32)identity == player_actor_index)
    {
        if (!player_weapon_kind)
            goto inactive;
    }
    else
    {
        desc = level_object_from(table, identity);
        if (!(uint8)desc->flags)
        {
            flags = desc->flags & 0x3000;
            if (flags != 0x1000 && flags != 0x2000)
                goto inactive;
        }
    }
    if (actor->runtime_flags[2] == 2 && actor->state->awareness != 2)
    {
        threat = 1;
        goto clamp;
    }
    score = (sint16)control->probability * 4096 / 100;
    threat = score <= 0 ? 1 : (uint32)score;
    goto clamp;
inactive:;
    control->flags &= 0xFFFFFFFD;
    threat = 0;
clamp:
    if ((sint32)threat >= 4097)
        threat = 4096;
    reply = player_aim.mode;
    if (reply)
    {
        reply = control->threat & 0xC000;
        threat |= reply;
    }
    control->threat = threat;
    return (sint32)reply;
}

static sint32 check_cone(GAME_OBJECT *actor, sint32 target_index, uint8 mode)
{
    GAME_OBJECT *target;
    TARGET_CONTROL *control;
    ACTOR_MOVEMENT *movement;
    CAMERA *camera;
    FRAME *frame;
    uint32 idx;
    VEC4 origin, target_pos;
    VEC3 dir;
    uint16 matrix[9], coefficient;
    sint32 heading, result;
    uint8 locked;
    FUNCTION_MARKER(0x80031F2C, "SCUS_942.40");
    target = level_object_at(target_index)->actor;
    if (!(target->target->flags & 1) || target->runtime_flags[3] & 2)
        return 0;
    movement = actor->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        origin.u[idx] = movement->translation.cur[0].u[idx];
    }
    movement = target->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        target_pos.u[idx] = movement->translation.cur[0].u[idx];
    }
    if (!target->animation->scene_node)
        return 0;
    if ((uint32)actor->identity == player_actor_index)
    {
        camera = &game_camera;
        for (idx = 0; idx < 9; ++idx)
        {
            coefficient = camera->view->frame->world.m[idx / 3][idx % 3];
            matrix[idx] = (idx & 1) ? (uint16)(0u - coefficient) : coefficient;
        }
        dir.u[0] = 0u - ((sint16)matrix[6]);
        dir.u[1] = 0;
        dir.u[2] = (sint32)(sint16)matrix[0];
    }
    else if (actor->character_animation->flags[0] & 0x100000)
    {
        dir.u[0] = actor->animation->frame->world.m[0][2];
        dir.u[1] = actor->animation->frame->world.m[1][2];
        dir.u[2] = actor->animation->frame->world.m[2][2];
        dir.u[1] = 0 - dir.u[1];
    }
    else
    {
        frame = actor->animation->parts[14];
        {
            VEC3 angles;
            frame_get_orientation(&frame->world, NULL, &angles);
            dir.u[0] = angles.v[0];
            dir.u[1] = angles.v[1];
            dir.u[2] = angles.v[2];
        }
        dir.u[0] = 0 - dir.u[0];
        dir.u[2] = 0 - dir.u[2];
        dir.u[1] = 0 - dir.u[1];
    }
    dir.u[1] = 0;
    azimuth(&dir, &heading);
    if ((uint32)actor->identity != player_actor_index)
        return 0;
    locked = target_tracking.locked;
    if (((sint16)target->parameters->health) <= 0)
    {
        if (!locked)
        {
            control = target->target;
            control->flags &= 0xFFFFFFFE;
            return 0;
        }
    }
    else if (!locked)
    {
        if (!(target->target->flags & 0x10))
            return 0;
        locked = target_tracking.locked;
    }
    result = TargetViewConeCheck(((sint32)player_actor_index), &origin.xyz, &dir, 32000, (mode ? (locked ? 2048 : 625) : 4096), &target_pos.xyz);
    result = (uint8)result;
    return target_tracking.locked && !result ? 3 : result;
}

static sint32 target_select(GAME_OBJECT *actor)
{
    sint32 primary = -1, secondary = -1, candidate, slot, kind, identity, allowed, facing, distance;
    sint16 primary_limit, secondary_limit = 32000;
    NPC_STATE *npc;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *target;
    TARGET_FILTER_CALLBACK filter;
    TARGET_CONTROL *control;
    FUNCTION_MARKER(0x80032340, "SCUS_942.40");
    primary_limit = (sint16)(uint16)npc_population.activation_distance;
    if (actor->runtime_flags[2] == 2)
    {
        npc = actor->state;
        primary = player_actor_index;
        if (npc && npc->flags & 1)
            return NPCPickNPCTarget(actor->identity);
        if (npc->flags & 0x100000 && ((sint16)level_metadata.selected_level) == 13)
            return NPCPickNPCTarget(actor->identity);
        return primary;
    }
    identity = ((sint16)weapon_taser.target_identity);
    if (identity >= 0)
        return identity;
    npc_slot_cursor.next = (uint16)0;
    candidate = -1;
    for (slot = 0; slot < NPC_MOVEMENT_SLOT_COUNT; ++slot)
    {
        candidate = npc_movement_slots[(uint32)slot].identity;
        if (candidate >= 0)
        {
            npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
            break;
        }
    }
    while (candidate >= 0)
    {
        desc = level_object_at(candidate);
        target = desc->actor;
        if (target && target->parameters)
        {
            kind = candidate == 666 ? 666 : ((sint16)(uint16)level_definition_read(desc->definition_index).classification);
            allowed = 1;
            if ((uint32)actor->identity == player_actor_index)
            {
                allowed = 0;
                if (kind != 53 && kind != 76 && kind != 92)
                {
                    filter = target_filter;
                    if (!filter)
                        allowed = 1;
                    else
                    {
                        allowed = (uint8)filter(target->identity) != 0;
                    }
                }
            }
            if ((sint16)target->parameters->health <= 0 || !allowed)
            {
                control = target->target;
                control->flags &= 0xFFFFFFFE;
            }
            if (target->target->flags & 8)
            {
                identity = target->identity;
                if (identity != actor->identity && (!target_tracking.locked || identity != actor->target->target_identity))
                {
                    facing = (uint8)check_cone(actor, identity, 1);
                    if (facing == 1 && target_tracking.locked && !(target->target->flags & 0x10))
                        facing = 2;
                    if (facing == 1)
                    {
                        distance = (sint16)target->state->player_distance;
                        if (distance < primary_limit)
                        {
                            primary = target->identity;
                            primary_limit = (sint16)distance;
                        }
                    }
                    else if (target_tracking.locked && facing)
                    {
                        distance = (sint16)target->state->player_distance;
                        if (distance < secondary_limit)
                        {
                            secondary = target->identity;
                            secondary_limit = (sint16)distance;
                        }
                    }
                }
            }
        }
        candidate = -1;
        for (slot = (sint16)npc_slot_cursor.next; slot < NPC_MOVEMENT_SLOT_COUNT; ++slot)
        {
            candidate = npc_movement_slots[(uint32)slot].identity;
            if (candidate >= 0)
            {
                npc_slot_cursor.next = (uint16)((uint16)(slot + 1));
                break;
            }
        }
    }
    return primary == -1 && secondary != -1 ? secondary : primary;
}

uint32 retarget(GAME_OBJECT *actor)
{
    sint32 target_id;
    FUNCTION_MARKER(0x800329A4, "SCUS_942.40");
    target_id = target_select(actor);
    if (target_id == -1)
        target_id = actor->target->target_identity;
    return target_id;
}

sint32 TargetShoot(GAME_OBJECT *actor, uint8 enabled)
{
    TARGET_CONTROL *control;
    GAME_OBJECT *target_actor = NULL;
    LEVEL_OBJECT_TABLE table;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    LEVEL_DEFINITION_TABLE definitions;
    ACTOR_MOVEMENT *movement;
    VEC4 origin, target_pos;
    VEC3 dir, pos, delta;
    uint32 distance;
    uint32 weapon, dir_z, damage, definition_idx, pos_z, tracking_player, jitter, flags, now, chance;
    const TEXTURE_RESOURCE *tex;
    GAME_OBJECT *other;
    sint32 probability, weapon_kind, linked_id, id, classification, material;
    sint16 sender, receiver, reason, saved_target;
    uint16 material_word;
    uint8 angle_valid = 1, burst_count;
    FUNCTION_MARKER(0x8003352C, "SCUS_942.40");
    control = actor->target;
    probability = (sint16)control->probability;
    AnimateGobjRequestShotRecoil(actor, actor->identity != (sint32)player_actor_index);
    material_word = control->material;
    if (!((sint16)control->material))
        material_word = default_hit_material;
    id = actor->identity;
    if (id == ((sint32)player_actor_index))
        weapon_kind = ((uint16)player_weapon_kind);
    else
    {
        table = level_object_table();
        desc = level_object_from(table, id);
        weapon = (uint8)desc->flags;
        weapon_kind = weapon;
        if (!weapon)
        {
            flags = desc->flags & 0x3000;
            weapon_kind = flags == 4096 ? 19 : flags == 8192 ? 20 : 0;
        }
    }
    dir.u[0] = actor->animation->frame->world.m[0][2];
    dir.u[1] = actor->animation->frame->world.m[1][2];
    dir_z = actor->animation->frame->world.m[2][2];
    dir.u[1] = 0 - dir.u[1];
    dir.u[2] = dir_z;
    movement = actor->movement;
    origin.u[0] = movement->translation.cur[0].u[0];
    origin.u[1] = movement->translation.cur[0].u[1];
    origin.u[2] = movement->translation.cur[0].u[2];
    origin.u[3] = movement->translation.cur[0].u[3];
    id = actor->target->target_identity;
    if (id < 0)
        CASRequestAction(actor->identity, 43);
    else
    {
        target_actor = level_object_at(id)->actor;
        (void)target_actor->animation->frame->world.m[0][2];
        (void)target_actor->animation->frame->world.m[1][2];
        (void)target_actor->animation->frame->world.m[2][2];
        movement = target_actor->movement;
        target_pos.u[0] = movement->translation.cur[0].u[0];
        target_pos.u[1] = movement->translation.cur[0].u[1];
        target_pos.u[2] = movement->translation.cur[0].u[2];
        target_pos.u[3] = movement->translation.cur[0].u[3];
        if ((weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->flags >> 3 & 7) == 2)
            angle_valid = (uint8)TargetViewConeCheck(actor->identity, &origin.xyz, &dir, 32000, 2048, &target_pos.xyz);
    }
    receiver = control->secondary_identity;
    control->shot_stamp = scene_update_clock;
    if (receiver >= 0)
    {
        sender = actor->identity;
        damage = ((uint16)(weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->damage_flags >> 16));
        DamageGOBJ(sender, sender, receiver, damage & 1023, 2194);
    }
    id = actor->identity;
    table = level_object_table();
    linked_id = level_object_from(table, id)->reference_id;
    if (linked_id >= 0 && actor->runtime_flags[2] == 2 && linked_id != control->secondary_identity && actor->state->flags & 0x1000000)
    {
        other = level_object_from(table, linked_id)->actor;
        if ((sint16)other->parameters->health > 0)
        {
            id = other->identity;
            classification = 666;
            if (id != 666)
            {
                definition_idx = level_object_from(table, id)->definition_index;
                definitions = level_definition_table();
                classification = ((sint16)(uint16)level_definition_read_from(definitions, definition_idx).classification);
            }
            if (classification != 55)
            {
                reason = (sint16)GetMasterVolume((sint16)weapon_kind);
                sender = actor->identity;
                damage = weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->damage_flags;
                DamageGOBJ(sender, sender, (sint16)linked_id, damage >> 6 & 1023, reason);
                return 1;
            }
            sender = actor->identity;
            damage = weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->damage_flags;
            DamageGOBJ(sender, sender, (sint16)linked_id, damage >> 6 & 1023, 2194);
        }
    }
    TARGET_CONTROL *shot_control = actor->target;
    if (shot_control->target_identity < 0 || !angle_valid)
    {
        pos.u[0] = actor->animation->frame->world.t[0];
        pos.u[1] = actor->animation->frame->world.t[1];
        pos_z = actor->animation->frame->world.t[2];
        pos.u[1] = 0 - pos.u[1];
        pos.u[2] = pos_z;
        EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &control->collision_position.xyz, &distance);
        if ((sint32)distance < 961)
            damage = weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->damage_flags >> 6;
        else
            damage = ((uint16)(weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->damage_flags >> 16));
        damage &= 1023;
        id = control->hit_identity;
        if (id >= 0)
        {
            if (id != ((sint32)player_actor_index))
            {
                reason = (sint16)GetMasterVolume((sint16)weapon_kind);
                sender = actor->identity;
                DamageGOBJ(sender, sender, control->hit_identity, (sint16)damage, reason);
            }
            return 0;
        }
        material = (sint16)material_word;
        id = actor->identity;
        if ((sint16)weapon_kind != 16)
        {
            tex = BulletTextureGet(material);
            if (tex)
                EGSDisplayRegisterDamage(&control->collision_position.xyz, &control->collision_normal.xyz, &dir, tex, NULL, 0);
        }
        DamageTerrain(id, &control->collision_position, 0, &dir, material);
        if (actor->identity != ((sint32)player_actor_index))
            return 0;
        goto decrease_counter;
    }
    id = control->target_identity;
    if (control->burst_identity != id)
    {
        now = scene_update_clock;
        control->burst_identity = (sint16)(uint16)id;
        control->burst_count = ((uint8)0);
        control->previous_burst_stamp = now;
        control->burst_stamp = now;
    }
    else if (shot_control->flags & 2)
    {
        burst_count = control->burst_count;
        now = scene_update_clock;
        burst_count += 1;
        control->burst_count = (sint8)(uint8)burst_count;
        control->previous_burst_stamp = control->burst_stamp;
        control->burst_stamp = now;
        if ((sint8)burst_count >= 101)
            control->burst_count = ((uint8)100);
    }
    if (actor->runtime_flags[2] == 2)
    {
        if (target_actor->identity == ((sint32)player_actor_index))
        {
            (void)actor->identity;
            if (EGSCameraView())
                probability = 0;
        }
        if (probability >= 120)
            return probability;
    }
    else if (probability >= 100 || (sint16)weapon_kind == 16)
        return 100;
    if (enabled && probability > 0)
    {
        chance = randPSX() % 100;
        if (probability >= (sint32)chance)
        {
            player_fire.streak = (sint32)player_fire.streak < 0 ? 1 : player_fire.streak + 1;
            return probability;
        }
    }
    if (actor->runtime_flags[2] == 2)
    {
        other = 0;
        if (control->hit_identity >= 0)
        {
            id = actor->target->hit_identity;
            other = level_object_at(id)->actor;
        }
        if (other && other->runtime_flags[2] - 1U >= 2)
        {
            if ((sint16)other->parameters->health > 0)
            {
                saved_target = control->target_identity;
                control->target_identity = (sint16)(uint16)65535;
                reason = (sint16)GetMasterVolume((sint16)weapon_kind);
                sender = actor->identity;
                receiver = control->hit_identity;
                damage = ((uint16)(weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->damage_flags >> 16));
                DamageGOBJ(sender, sender, receiver, damage & 1023, reason);
                control->target_identity = (sint16)(uint16)saved_target;
                return 0;
            }
        }
        tracking_player = 0;
        if (actor->target->flags & 2)
        {
            tracking_player = control->target_identity == ((sint32)player_actor_index);
        }
        if (tracking_player)
        {
            if ((uint8)actor_polygon_point(target_actor, &origin.xyz, &origin.xyz, &delta) == 1)
            {
                material = (sint16)default_hit_material;
                id = actor->identity;
                tex = BulletTextureGet(material);
                if (tex)
                    EGSDisplayRegisterDamage(&origin.xyz, &delta, &delta, tex, NULL, 0);
                DamageTerrain(id, &origin, 0, &delta, material);
            }
            return 0;
        }
        if (!other)
            DamageTerrain(actor->identity, &control->collision_position, 0, &control->collision_normal.xyz, (sint16)material_word);
        return 0;
    }
    if (actor->target->flags & 2)
    {
        delta.u[0] = origin.u[0] - control->collision_position.u[0];
        delta.u[1] = origin.u[1] - control->collision_position.u[1];
        delta.u[2] = origin.u[2] - control->collision_position.u[2];
        jitter = randPSX() & 255;
        control->collision_position.u[0] = control->collision_position.u[0] - 127 + ((sint32)delta.u[0] >> 4) + jitter;
        jitter = randPSX() & 255;
        control->collision_position.u[1] = control->collision_position.u[1] - 127 + ((sint32)delta.u[1] >> 4) + jitter;
        jitter = randPSX() & 255;
        control->collision_position.u[2] = control->collision_position.u[2] - 127 + ((sint32)delta.u[2] >> 4) + jitter;
        DamageTerrain(actor->identity, &control->collision_position, 0, &delta, (sint16)material_word);
    }
    else
    {
        id = control->hit_identity;
        if (id >= 0)
        {
            if (id != ((sint32)player_actor_index))
            {
                pos.u[0] = actor->animation->frame->world.t[0];
                pos.u[1] = actor->animation->frame->world.t[1];
                pos_z = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - pos.u[1];
                pos.u[2] = pos_z;
                EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &control->collision_position.xyz, &distance);
                reason = (sint16)GetMasterVolume((sint16)weapon_kind);
                sender = actor->identity;
                receiver = control->hit_identity;
                if ((sint32)distance < 961)
                    damage = weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->damage_flags >> 6;
                else
                    damage = ((uint16)(weapon_profile((32 * (uint32)(sint16)weapon_kind) >> 5)->damage_flags >> 16));
                DamageGOBJ(sender, sender, receiver, damage & 1023, reason);
            }
            goto decrease_counter;
        }
        DamageTerrain(actor->identity, &control->collision_position, 0, &control->collision_normal.xyz, (sint16)material_word);
    }
decrease_counter:;
    player_fire.streak = (sint32)player_fire.streak > 0 ? 0xFFFFFFFF : player_fire.streak - 1;
    return 0;
}

intptr aimpoint(VEC4 *output)
{
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *movement;
    VEC3 anchor[2];
    uint32 axis;
    sint32 target_id, coord;
    FUNCTION_MARKER(0x8003F2F0, "SCUS_942.40");
    target_id = player_actor->target->target_identity;
    actor = level_object_at(target_id)->actor;
    if (actor->runtime_flags[2] - 1u >= 2)
    {
        movement = actor->movement;
        anchor[0].u[0] = movement->translation.cur[0].u[0];
        anchor[0].u[1] = movement->translation.cur[0].u[1];
        anchor[0].u[2] = movement->translation.cur[0].u[2];
        output->v[3] = movement->translation.cur[0].u[3];
        output->v[0] = anchor[0].u[0];
        output->v[1] = anchor[0].u[1];
        output->v[2] = anchor[0].u[2];
        return (intptr)movement;
    }
    anchor[0].u[0] = actor->animation->parts[0]->world.t[0];
    anchor[0].u[1] = actor->animation->parts[0]->world.t[1];
    anchor[0].u[2] = actor->animation->parts[0]->world.t[2];
    anchor[0].u[1] = 0 - anchor[0].u[1];
    anchor[1].u[0] = actor->animation->parts[13]->world.t[0];
    anchor[1].u[1] = actor->animation->parts[13]->world.t[1];
    anchor[1].u[2] = actor->animation->parts[13]->world.t[2];
    anchor[1].u[1] = 0 - anchor[1].u[1];
    for (axis = 0; axis < 3; ++axis)
    {
        coord = (sint32)(3 * anchor[0].u[axis] + anchor[1].u[axis]) >> 2;
        output->v[axis] = coord;
    }
    return coord;
}

sint32 TargetViewConeCheck(sint32 identity, const VEC3 *origin, const VEC3 *dir, sint32 range, sint32 angle_limit, const VEC3 *target)
{
    FUNCTION_MARKER(0x80034450, "SCUS_942.40");
    uint32 distance, weapon_kind;
    VEC3 delta;
    sint32 facing_yaw, yaw, pitch, facing_pitch, target_pitch;
    sint32 yaw_abs, reply = 0;
    uint8 pitch_valid = 1;
    EGSGeometry_GetFuzzyDistancePoint2Point(origin, target, &distance);
    if ((sint32)distance < range)
    {
        facing_yaw = ratan2((sint32)dir->u[0], (sint32)dir->u[2]);
        delta.u[0] = target->u[0] - origin->u[0];
        delta.u[1] = target->u[1] - origin->u[1];
        delta.u[2] = target->u[2] - origin->u[2];
        yaw = (uint32)ratan2((sint32)delta.u[0], (sint32)delta.u[2]) - (uint32)facing_yaw;
        if (yaw >= 2049)
            yaw = (uint32)yaw - 4096;
        else if (yaw < -2048)
            yaw = (uint32)yaw + 4096;
        if (identity == ((sint32)player_actor_index))
        {
            weapon_kind = player_weapon_kind;
            if ((weapon_profile((weapon_kind << 5) >> 5)->flags >> 3 & 7) == 2 && !target_tracking.locked)
            {
                EGSGeometryINT_VectorGetAngleFromXZPlane(dir, &facing_pitch);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &target_pitch);
                pitch = (uint32)target_pitch - (uint32)facing_pitch;
                if (pitch >= 2049)
                    pitch = (uint32)pitch - 4096;
                else if (pitch < -2048)
                    pitch = (uint32)pitch + 4096;
                if (angle_limit >> 1 < (pitch < 0 ? (sint32)(0 - (uint32)pitch) : pitch))
                    pitch_valid = 0;
            }
        }
        yaw_abs = yaw < 0 ? (sint32)(0 - (uint32)yaw) : yaw;
        if (angle_limit >> 1 < yaw_abs)
        {
            if (identity == ((sint32)player_actor_index))
            {
                weapon_kind = player_weapon_kind;
                if ((weapon_profile((weapon_kind << 5) >> 5)->flags >> 3 & 7) == 1 || (sint32)distance < 641)
                {
                    if (yaw_abs < 1025)
                        reply = 2;
                }
            }
        }
        else
            reply = 1;
    }
    return pitch_valid ? reply : 0;
}

#include "text.h"

TARGET_TRACKING target_tracking = {.message = 0xFFFF};

sint32 TargetSetCAS(sint16 identity, sint32 event)
{
    sint32 slot, available = -1, stored;
    TARGET_ACQUIRE_EVENT *entry;
    uint32 now;
    FUNCTION_MARKER(0x80033090, "SCUS_942.40");
    for (slot = 0; slot < TARGET_ACQUIRE_EVENT_COUNT; ++slot)
    {
        entry = target_tracking.events + (uint32)slot;
        stored = entry->identity;
        if (stored == identity)
        {
            if (event == 43)
                entry->stamp = scene_update_clock;
            else if (event == 44)
                entry->identity = -1;
            else if (event == 45)
            {
                if (scene_update_clock - entry->stamp >= 61 && ((uint32)stored != player_actor_index || !player_flashlight.node))
                    CASRequestAction(stored, 44);
            }
            return -1;
        }
        if (stored == -1)
            available = slot;
    }
    if (available != -1 && event == 43)
    {
        now = scene_update_clock;
        entry = target_tracking.events + (uint32)available;
        entry->identity = identity;
        entry->stamp = now;
    }
    if (event == 45 && (uint32)identity != player_actor_index)
        return CASRequestAction(identity, 44);
    return (sint32)((uint32)identity << 16);
}

sint32 TargetAcquireCAS(sint16 identity, sint32 mode)
{
    GAME_OBJECT *actor;
    TARGET_CONTROL *control;
    uint32 locked, reply;
    sint32 target_id;
    FUNCTION_MARKER(0x80032A1C, "SCUS_942.40");
    actor = level_object_at(identity)->actor;
    if (mode == 2)
    {
        if (target_tracking.reacquire_pending)
        {
            target_tracking.locked = 1;
            reply = TargetAcquire(actor, 1);
            target_tracking.reacquire_pending = 0;
            return (sint32)reply;
        }
        locked = target_tracking.locked;
        reply = TargetAcquire(actor, 0);
        if (!locked)
            return (sint32)reply;
        if (TextIsStringShowing(target_tracking.message))
        {
            if (actor->target->target_identity < 0)
                return (sint32)TextChangeStringDuration(target_tracking.message, 40);
            return (sint32)TextRemoveString(target_tracking.message);
        }
        target_id = actor->target->target_identity;
        if (target_id >= 0)
            return target_id;
        reply = TextStatusMessage("No Target Available", 0);
        target_tracking.message = (uint16)reply;
        return (sint32)reply;
    }
    if (mode != 3)
        return 3;
    locked = target_tracking.locked;
    target_tracking.interrupt_pending = 0;
    if (locked)
    {
        target_tracking.reacquire_pending = 1;
        return 1;
    }
    if (player_aim.mode)
        CASRequestAction(identity, 13);
    control = actor->target;
    target_tracking.locked = 1;
    control->target_identity = (sint16)(uint16)0xFFFF;
    return -1;
}

uint32 TargetInit(void)
{
    uint32 slot, rate;
    FUNCTION_MARKER(0x80032730, "SCUS_942.40.DEP");
    target_tracking.message = 0xFFFF;
    target_tracking.interrupt_pending = 0;
    for (slot = TARGET_ACQUIRE_EVENT_COUNT; slot != 0; --slot)
    {
        target_tracking.events[slot - 1].identity = -1;
    }
    rate = (uint16)level_settings.aim_rate;
    target_filter = NULL;
    target_score_profiles[1].aim_rate = (uint16)rate;
    return rate;
}

intptr TargetAcquireNoneCAS(sint16 identity, sint32 event)
{
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x80032BA8, "SCUS_942.40");
    actor = level_object_at(identity)->actor;
    if (event != 66)
        return (sint32)TargetAcquire(actor, 2);
    target_tracking.interrupt_pending = 1;
    return EGSDisplayQueueInterrupt(&LevelRemoveContactMeiXingMsgForAddingObjectiveMsg_timer, 5, (uintptr)&target_tracking.interrupt_pending);
}

static sint32 LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void)
{
    uint32 reply;
    FUNCTION_MARKER(0x800329E8, "SCUS_942.40");
    reply = target_tracking.interrupt_pending;
    if (target_tracking.interrupt_pending)
        reply = TargetAcquire(player_actor, 2);
    target_tracking.interrupt_pending = 0;
    return (sint32)reply;
}

const TIMER_CALLBACK LevelRemoveContactMeiXingMsgForAddingObjectiveMsg_timer = {.kind = TIMER_CALLBACK_SINT32, .function.sint32_function = LevelRemoveContactMeiXingMsgForAddingObjectiveMsg};
