#include "events.h"
#include "geometry.h"
#include "character.h"
#include "debug.h"
#include "game.h"
#include "text.h"
#include "damage.h"
#include "render.h"
#include "player.h"
#include "npc.h"
#include "camera.h"
#include "collision.h"
#include "actor.h"

enum
{
    DAMAGE_PENDING_COUNT = 16
};

typedef struct
{
    VEC3 pos;
    VEC3S dir;
    sint16 victim, damage, source, context;
    uint32 impact;
    uint8 delay, next, decal;
} DAMAGE_PENDING_RECORD;

typedef struct
{
    DAMAGE_PENDING_RECORD events[DAMAGE_PENDING_COUNT];
    uint8 head, cursor;
} DAMAGE_QUEUE;

static DAMAGE_QUEUE queue;

enum
{
    DAMAGE_QUAD_COUNT = 60
};

typedef struct
{
    VEC3S vertices[4];
    uint32 uv[4];
    uint32 active;
    GAME_OBJECT *actor;
    uint8 footprint;
    HD_EFFECT_HISTORY render;
} DAMAGE_QUAD;

typedef struct
{
    DAMAGE_QUAD quads[DAMAGE_QUAD_COUNT];
    uint32 cursor;
    uint8 reset;
} DAMAGE_QUADS;

static DAMAGE_PENDING_RECORD *damage_pending_alloc(void);
static void DamageGobjCAS2(sint16 victim, sint16 source, sint16 context, sint32 damage, sint32 impact, uint32 decal, const VEC4 *pos, const VEC3 *dir);
static void iDamageShowParticle(sint32 source, GAME_OBJECT *actor, sint32 impact, const VEC4 *pos, const VEC3 *dir);
static void EGSDisplaySortDamage(DAMAGE_QUAD *quad, uint32 green, GsNativeOT *ot);
static uint32 add(uint32 left, uint32 right, uint32 site);

static DAMAGE_QUADS marks = {.reset = 1};

static sint32 shift12(uint32 product);
static sint32 WhichBoneIsHit(ANIMATION *anim, const VEC3 *dir_input, const uint32 **parts_ret, sint32 *count_ret);

static void damage_quad_cross(const VEC3 *lhs, const VEC3 *rhs, VECTOR *dst)
{
    VECTOR lhs_sdk, rhs_sdk;
    lhs_sdk.vx = lhs->u[0];
    lhs_sdk.vy = lhs->u[1];
    lhs_sdk.vz = lhs->u[2];
    rhs_sdk.vx = rhs->u[0];
    rhs_sdk.vy = rhs->u[1];
    rhs_sdk.vz = rhs->u[2];
    OuterProduct12(&lhs_sdk, &rhs_sdk, dst);
}

sint32 EGSDisplayRegisterDamage(const VEC3 *pos, const VEC3 *n, const VEC3 *guide, const TEXTURE_RESOURCE *tex, GAME_OBJECT *actor, uint8 footprint)
{
    FUNCTION_MARKER(0x800CCDD0, "SCUS_942.40");
    uint32 idx = marks.cursor;
    marks.cursor = idx + 1;
    DAMAGE_QUAD *quad = &marks.quads[idx];
    uint32 u = (uint16)tex->pixels.x & 63;
    uint32 w = (uint16)tex->pixels.w;
    uint32 h = (uint16)tex->pixels.h;
    uint32 v = (uint16)tex->pixels.y;
    uint32 size_shift = footprint ? 8 : 9;
    if (marks.reset)
    {
        InitDamagePolys();
        marks.reset = 0;
    }
    if (marks.cursor == DAMAGE_QUAD_COUNT)
        marks.cursor = 0;
    quad->active = 1;
    hd_effect_reset(&quad->render);
    hd_effect_image(&quad->render, u * 2, v & 255, w * 2, h);
    quad->actor = actor;
    quad->footprint = footprint;
    uint32 top_v = (v & 255) << 8;
    uint32 left_u = u << 1;
    quad->uv[0] = (((uint32)tex->palette.y << 6 | (uint32)((uint16)tex->palette.x) >> 4 & 63) << 16) + top_v + left_u;
    uint32 bottom_uv = ((uint32)((sint32)(v & 255) + (sint16)(h - 1)) << 8) + left_u;
    uint32 page_x = (uint16)tex->pixels.x;
    quad->uv[2] = bottom_uv;
    sint32 span_u = (sint16)(2 * w - 1);
    quad->uv[3] = bottom_uv + span_u;
    quad->uv[1] = ((v >> 4 & 0x10 | (page_x & 0x3FF) >> 6 | 0x80 | (v & 0x200) << 2) << 16) + top_v + left_u + span_u;
    VECTOR right, up;
    damage_quad_cross(n, guide, &right);
    if (!right.vx && !right.vy && !right.vz)
        damage_quad_cross(n, pos, &right);
    VEC3 right_axis;
    right_axis.v[0] = right.vx;
    right_axis.v[1] = right.vy;
    right_axis.v[2] = right.vz;
    GTEMath_VectorNormal(&right_axis, &right_axis);
    right.vx = right_axis.v[0];
    right.vy = right_axis.v[1];
    right.vz = right_axis.v[2];
    const VEC3 right_unit = {
        .u = {(uint32)right.vx, (uint32)right.vy, (uint32)right.vz}
    };
    damage_quad_cross(&right_unit, n, &up);
    VEC3 up_axis;
    up_axis.v[0] = up.vx;
    up_axis.v[1] = up.vy;
    up_axis.v[2] = up.vz;
    GTEMath_VectorNormal(&up_axis, &up_axis);
    uint32 rx = right_axis.v[0] >> size_shift;
    uint32 ry = right_axis.v[1] >> size_shift;
    uint32 rz = right_axis.v[2] >> size_shift;
    uint32 ux = up_axis.v[0] >> size_shift;
    uint32 uy = up_axis.v[1] >> size_shift;
    uint32 uz = up_axis.v[2] >> size_shift;
    quad->vertices[0].u[0] = (uint16)(pos->u[0] - rx + ux);
    quad->vertices[0].u[1] = (uint16)(0 - (pos->u[1] - ry + uy));
    quad->vertices[0].u[2] = (uint16)(pos->u[2] - rz + uz);
    quad->vertices[1].u[0] = (uint16)(pos->u[0] + rx + ux);
    quad->vertices[1].u[1] = (uint16)(0 - (pos->u[1] + ry + uy));
    quad->vertices[1].u[2] = (uint16)(pos->u[2] + rz + uz);
    quad->vertices[2].u[0] = (uint16)(pos->u[0] + rx - ux);
    quad->vertices[2].u[1] = (uint16)(uy - (pos->u[1] + ry));
    quad->vertices[2].u[2] = (uint16)(pos->u[2] + rz - uz);
    quad->vertices[3].u[0] = (uint16)(pos->u[0] - rx - ux);
    quad->vertices[3].u[1] = (uint16)(uy - (pos->u[1] - ry));
    uint32 vertex_z = pos->u[2] - rz - uz;
    quad->vertices[3].u[2] = (uint16)vertex_z;
    return vertex_z;
}

/* main 800120c4: explosion shake profile */
static const VEC4 explosion_shake = {
    .u = {3, 9, 3, 0}
};

PARTICLE_EFFECT *iDamageShowParticleGlassSpark(sint32 src, const VEC4 *pos, const VEC3 *dir)
{
    FUNCTION_MARKER(0x800677E4, "SCUS_942.40");
    NPCSoundGobj(1, src, (pos ? &pos->xyz : NULL), 480);
    return ParticleHitWall(src, pos, dir, 0x00C0FFFF);
}

static sint32 actor_relative_pos(const VEC3 *pos, GAME_OBJECT *actor, VEC3 *dst)
{
    FUNCTION_MARKER(0x80067448, "SCUS_942.40");
    uint32 actor_y, actor_z, dz;
    actor_y = actor->animation->frame->world.t[1];
    actor_z = actor->animation->frame->world.t[2];
    actor_y = 0 - actor_y;
    dst->v[0] = pos->u[0] - actor->animation->frame->world.t[0];
    dst->v[1] = pos->u[1] - actor_y;
    dz = pos->u[2] - actor_z;
    dst->v[2] = dz;
    return (sint32)dz;
}

void DamageTerrain(sint32 source, const VEC4 *pos, sint32 unused, const VEC3 *dir, sint32 impact)
{
    FUNCTION_MARKER(0x80069A40, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    uint32 delay;
    DAMAGE_PENDING_RECORD *pending;
    sint32 actor_id;
    uint32 weapon;
    objects = level_object_table();
    actor = level_object_from(objects, source)->actor;
    actor_id = actor->identity;
    if (actor_id == (sint32)player_actor_index)
        weapon = player_weapon_kind;
    else
    {
        desc = level_object_from(objects, actor_id);
        weapon = (uint8)desc->flags;
    }
    if (weapon == 16)
    {
        ParticleGrenadeLauncher(actor->identity, (pos ? &pos->xyz : NULL));
        return;
    }
    if (impact == 25)
    {
        ParticleTracer(actor, (pos ? &pos->xyz : NULL));
        return;
    }
    pending = damage_pending_alloc();
    if (pending && source >= 0)
    {
        delay = (uint32)ParticleDamageDelay(source, (pos ? &pos->xyz : NULL)) + 1;
        pending->delay = (uint8)delay;
        pending->impact = impact;
        pending->decal = (uint8)0;
        pending->victim = (sint16)(uint16)0xFFFF;
        pending->source = (sint16)(uint16)source;
        pending->pos.u[0] = pos->u[0];
        pending->pos.u[1] = (sint32)(sint16)(uint16)pos->u[1];
        pending->pos.u[2] = pos->u[2];
        pending->dir.v[0] = (sint16)(uint16)dir->u[0];
        pending->dir.v[1] = (sint16)(uint16)dir->u[1];
        pending->dir.v[2] = (sint16)(uint16)dir->u[2];
        ParticleTracer(actor, (pos ? &pos->xyz : NULL));
    }
    else
        iDamageShowParticle(source, 0, impact, pos, dir);
}

static const VEC3 quad_guide = {
    .u = {4096, 0, 0}
};

static sint32 DamageShowObjectBulletHole(sint16 id, const VEC3 *pos, const VEC3 *dir)
{
    FUNCTION_MARKER(0x80069BF8, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    const TEXTURE_RESOURCE *tex;
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    if (!(actor->runtime_flags[0] & 0x80))
        return 0;
    tex = BulletTextureGet((sint16)actor->parameters->impact_class);
    if (!tex || actor->runtime_flags[2] == 2)
        return 2;
    return EGSDisplayRegisterDamage(pos, dir, &quad_guide, tex, actor, 0);
}

static VEC4 impact_pos;
static VEC3 area_origin;
static const VEC4 zero_dir = {
    .v = {0, 0, 0, 0}
};

static void impact_request_position_copy(const VEC4 *src)
{
    uint32 y, z;
    y = src->u[1];
    z = src->u[2];
    impact_pos.u[0] = src->u[0];
    impact_pos.u[1] = y;
    impact_pos.u[2] = z;
    impact_pos.u[3] = src->u[3];
}

static uint32 impact_request_direction_copy(const VEC4 *src, VEC3 *dst)
{
    dst->v[0] = src->u[0];
    dst->v[1] = src->u[1];
    dst->v[2] = src->u[2];
    return src->u[3];
}

static void impact_request_model_position(GAME_OBJECT *actor, ANIMATION *anim)
{
    uint32 z;
    impact_pos.u[0] = anim->frame->world.t[0];
    impact_pos.u[1] = actor->animation->frame->world.t[1];
    z = actor->animation->frame->world.t[2];
    impact_pos.u[1] = 0 - impact_pos.u[1];
    impact_pos.u[2] = z;
}

sint32 DamageGobjCAS(sint16 victim)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    OBJECT_PARAMETERS *params;
    ANIMATION *anim;
    GAME_OBJECT *source_actor, *context_actor;
    TARGET_CONTROL *control;
    CAMERA *camera;
    const VEC4 *aim_pos;
    DAMAGE_PENDING_RECORD *pending = NULL;
    uint32 decal = 0, part_idx, damage, impact_z, camera_y, camera_z, origin_y, origin_z;
    sint32 source, context, player_id, delay, impact;
    VEC3 dir;
    volatile uint32 unused_fourth;
    FUNCTION_MARKER(0x80069224, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, victim)->actor;
    params = actor->parameters;
    anim = actor->animation;
    source = (sint16)params->damage_source;
    context = (sint16)params->damage_context;
    if (!anim->scene_node)
    {
        player_id = player_actor_index;
        if (actor->identity != player_id)
            return player_id;
    }
    if ((sint16)params->effect == 2194)
    {
        impact_request_model_position(actor, anim);
        control = actor->target;
        unused_fourth = impact_request_direction_copy(&control->hit_normal, &dir);
        goto dispatch;
    }
    if (source != -1)
    {
        source_actor = level_object_from(objects, source)->actor;
        control = source_actor->target;
        decal = 1;
        if (source == ((sint32)player_actor_index) && player_aim.mode)
        {
            aim_pos = SniperGetTarget(0);
            impact_request_position_copy(aim_pos);
            unused_fourth = impact_request_direction_copy(&control->hit_normal, &dir);
            goto dispatch;
        }
        if (victim == control->target_identity)
        {
            impact_request_position_copy(&control->hit_position);
            unused_fourth = impact_request_direction_copy(&control->hit_normal, &dir);
        }
        else if (victim == control->hit_identity)
        {
            impact_request_position_copy(&control->collision_position);
            unused_fourth = impact_request_direction_copy(&control->collision_normal, &dir);
        }
        else
        {
            impact_request_model_position(actor, actor->animation);
            decal = 0;
            actor_relative_pos(&impact_pos.xyz, source_actor, &dir);
        }
        goto dispatch;
    }
    if (actor->runtime_flags[2] - 1u < 2)
    {
        part_idx = randPSX() % 15;
        impact_pos.u[0] = (actor->animation)->parts[part_idx]->world.t[0];
        part_idx = randPSX() % 15;
        impact_pos.u[1] = (actor->animation)->parts[part_idx]->world.t[1];
        part_idx = randPSX() % 15;
        impact_z = (actor->animation)->parts[part_idx]->world.t[2];
        impact_pos.u[1] = 0 - impact_pos.u[1];
        impact_pos.u[2] = impact_z;
    }
    else
        impact_request_model_position(actor, anim);
    if (context != -1)
    {
        objects = level_object_table();
        context_actor = level_object_from(objects, context)->actor;
        actor_relative_pos(&impact_pos.xyz, context_actor, &dir);
    }
    else
    {
        camera = &game_camera;
        camera_y = camera->view->frame->world.t[1];
        camera_z = camera->view->frame->world.t[2];
        origin_y = impact_pos.u[1];
        origin_z = impact_pos.u[2];
        dir.v[0] = camera->view->frame->world.t[0] - impact_pos.u[0];
        dir.v[1] = 0 - camera_y - origin_y;
        dir.v[2] = camera_z - origin_z;
    }
dispatch:;
    if (source == ((sint32)player_actor_index) && player_weapon_kind == 14 && !particle_system.taser.phase)
    {
        ParticleTaser(&impact_pos);
        goto reset_health;
    }
    if (source < 0)
        goto immediate_damage;
    delay = ParticleDamageDelay(source, &impact_pos.xyz);
    if (delay > 0)
        pending = damage_pending_alloc();
    if (pending)
    {
        pending->delay = (uint8)(delay + 1u);
        impact = (sint16)actor->parameters->impact_class;
        pending->victim = (sint16)(uint16)victim;
        pending->source = (sint16)(uint16)source;
        pending->context = (sint16)(uint16)context;
        pending->impact = impact;
        damage = params->damage;
        pending->decal = (uint8)decal;
        pending->damage = (sint16)(uint16)damage;
        pending->pos.u[0] = impact_pos.u[0];
        pending->pos.u[1] = (sint32)(sint16)(uint16)impact_pos.u[1];
        pending->pos.u[2] = impact_pos.u[2];
        pending->dir.v[0] = (sint16)(uint16)dir.v[0];
        pending->dir.v[1] = (sint16)(uint16)dir.v[1];
        pending->dir.v[2] = (sint16)(uint16)dir.v[2];
    }
    else
    {
    immediate_damage:;
        DamageGobjCAS2(victim, source, context, (sint32)((sint16)params->damage), (uint32)(sint32)((sint16)actor->parameters->impact_class), decal, &impact_pos, &dir);
    }
    if (source >= 0)
    {
        objects = level_object_table();
        source_actor = level_object_from(objects, source)->actor;
        ParticleTracer(source_actor, &impact_pos.xyz);
    }
reset_health:
    params->damage_context = (uint16)0xFFFF;
    params->damage_source = (uint16)0xFFFF;
    return -1;
}

static DAMAGE_PENDING_RECORD *damage_pending_alloc(void)
{
    uint32 head, idx, attempt;
    DAMAGE_PENDING_RECORD *pending;
    FUNCTION_MARKER(0x800671AC, "SCUS_942.40");
    idx = queue.cursor;
    if ((uint32)queue.head == DAMAGE_PENDING_COUNT)
    {
        queue.events[0].next = DAMAGE_PENDING_COUNT;
        queue.head = 0;
        queue.cursor = 1;
        return &queue.events[0];
    }
    for (attempt = 0; attempt < DAMAGE_PENDING_COUNT; ++attempt)
    {
        ++idx;
        if (idx >= DAMAGE_PENDING_COUNT)
            idx = 0;
        if (!queue.events[idx].delay)
        {
            head = queue.head;
            pending = &queue.events[idx];
            queue.cursor = (uint8)idx;
            pending->next = (uint8)head;
            queue.head = (uint8)idx;
            return pending;
        }
    }
    return NULL;
}

static uint32 damage_pending_remove(DAMAGE_PENDING_RECORD *pending, sint32 prev)
{
    uint32 reply, next;
    FUNCTION_MARKER(0x8006725C, "SCUS_942.40");
    reply = (uint32)prev << 5;
    if (prev == DAMAGE_PENDING_COUNT)
    {
        reply = pending->next;
        queue.head = (uint8)reply;
    }
    else
    {
        next = pending->next;
        queue.events[(uint32)prev].next = (uint8)next;
    }
    return reply;
}

void DamagePacketUpdate(void)
{
    uint32 cur;
    uint32 prev;
    DAMAGE_PENDING_RECORD *pending;
    uint32 delay;
    VEC4 pos;
    VEC3 dir;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    sint32 victim;
    FUNCTION_MARKER(0x80067294, "SCUS_942.40");
    cur = queue.head;
    prev = 16;
    while (cur != 16)
    {
        pending = &queue.events[cur];
        delay = pending->delay - 1;
        pending->delay = (uint8)delay;
        if (delay & 0xFF)
            prev = cur;
        else
        {
            pos.u[0] = pending->pos.u[0];
            pos.u[1] = ((sint32)pending->pos.u[1]);
            pos.u[2] = pending->pos.u[2];
            dir.u[0] = pending->dir.v[0];
            dir.u[1] = pending->dir.v[1];
            dir.u[2] = pending->dir.v[2];
            pos.u[3] = 0;
            victim = pending->victim;
            if (victim < 0)
            {
                iDamageShowParticle(pending->source, 0, ((sint32)pending->impact), &pos, &dir);
            }
            else
            {
                objects = level_object_table();
                actor = level_object_from(objects, victim)->actor;
                if (actor->animation->scene_node || (uint32)victim == player_actor_index)
                {
                    if (actor->runtime_flags[2] != 2 || actor->state->flags & 0x200)
                    {
                        DamageGobjCAS2(victim, pending->source, pending->context, pending->damage, pending->impact, pending->decal, &pos, &dir);
                    }
                }
            }
            damage_pending_remove(pending, prev);
        }
        cur = pending->next;
    }
}

uint32 DamageInit(void)
{
    FUNCTION_MARKER(0x80068704, "SCUS_942.40.DEP");
    damage_callbacks.damaged = NULL;
    damage_callbacks.death = NULL;
    queue.cursor = 0;
    queue.head = DAMAGE_PENDING_COUNT;
    return 16;
}

static void DamageGobjCAS2(sint16 victim, sint16 source, sint16 context, sint32 damage, sint32 impact, uint32 decal, const VEC4 *pos, const VEC3 *dir)
{
    FUNCTION_MARKER(0x80068770, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor, *source_actor;
    OBJECT_PARAMETERS *cached_params, *params;
    ACTOR_MOVEMENT *movement;
    uint32 player_id, flags, weapon;
    uint32 damageable, damage_health = 1, bypass_armor, death_override, acc_x, acc_y, acc_z;
    DAMAGE_CALLBACK callback;
    sint32 reaction, id, armor, health, action, death_action;
    VEC4 death_motion, throw_dir, hit_dir;
    VEC3 impulse;
    objects = level_object_table();
    actor = level_object_from(objects, victim)->actor;
    cached_params = actor->parameters;
    reaction = (sint16)cached_params->effect;
    if ((uint32)source == player_actor_index && actor->runtime_flags[2] == 2)
        NPCDamagedByPC(victim);
    if (source < 0)
        weapon = 0;
    else
    {
        objects = level_object_table();
        source_actor = level_object_from(objects, source)->actor;
        id = source_actor->identity;
        if ((uint32)id == player_actor_index)
            weapon = player_weapon_kind;
        else
        {
            desc = level_object_from(objects, id);
            weapon = (uint8)desc->flags;
            if (!weapon)
            {
                flags = desc->flags & 0x3000;
                weapon = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
            }
        }
    }
    if (decal && weapon != 16)
    {
        DamageShowObjectBulletHole(victim, (pos ? &pos->xyz : NULL), dir);
    }
    if ((sint16)actor->parameters->health == 32767 && actor->runtime_flags[2] == 2 && reaction != 18)
        goto override_impact;
    if (!(sint16)actor->parameters->capacity)
        goto regular_impact;
    id = actor->identity;
    player_id = player_actor_index;
    if ((uint32)id != player_id)
    {
        objects = level_object_table();
        flags = level_object_from(objects, id)->flags;
        if (!(flags & 0x4000) && (uint32)victim != player_id)
            goto regular_impact;
    }
    if ((uint32)source == player_actor_index && player_aim.mode && damage >= 0)
        goto regular_impact;
    if (source == -1 && reaction != 77)
        goto regular_impact;
    if (weapon - 16 < 2 || weapon == 19 || damage == 32767)
        goto regular_impact;
override_impact:
    impact = 23;
    goto impact_dispatch;
regular_impact:
    if (actor->runtime_flags[2] == 2)
    {
        id = actor->identity;
        player_id = player_actor_index;
        flags = 0;
        if ((uint32)id != player_id)
        {
            objects = level_object_table();
            flags = level_object_from(objects, id)->flags & 0x4000;
        }
        if (((uint32)id == player_id || flags) && reaction == 17)
        {
            params = actor->parameters;
            params->capacity = (uint16)0;
        }
    }
impact_dispatch:
    if (reaction != 77 && reaction != 18 && reaction != 82)
    {
        iDamageShowParticle(source, actor, impact, pos, dir);
    }
    if (((uint32)actor->parameters->health + 1 & 0xFFFF) < 2)
        return;
    damageable = 1;
    if ((sint16)(uint32)actor->parameters->health == 32767)
    {
        damageable = 0;
        if (reaction == 18)
        {
            if (actor->state && actor->state->role == 9)
                damageable = 1;
        }
    }
    if (!damageable)
        goto final_event;
    if (damage < 0)
        damage = 0u - damage;
    if (impact == 23)
    {
        armor = (sint16)actor->parameters->capacity;
        bypass_armor = 0;
        if ((uint32)source == player_actor_index)
        {
            DamageShowFlakJacketMsg(victim);
            if ((uint32)source == player_actor_index && game_debug_options.enhanced_combat)
                bypass_armor = 1;
        }
        if (!bypass_armor)
        {
            damage_health = 0;
            armor = (uint32)armor - (uint32)damage;
        }
        if (armor <= 0)
        {
            armor = 0;
            if ((uint32)actor->runtime_flags[2] == 2)
            {
                id = actor->identity;
                objects = level_object_table();
                desc = level_object_from(objects, id);
                desc->flags &= ~0x4000;
            }
        }
        params = actor->parameters;
        params->capacity = (uint16)armor;
    }
    if (damage_health)
    {
        health = (sint16)actor->parameters->health;
        if (damage < health && health != 32767)
        {
            cached_params->health = (uint16)(cached_params->health - (uint32)damage);
        }
        else if (NPCDebugGetNoDamageFlag() && (uint32)victim == player_actor_index)
        {
            params = actor->parameters;
            params->health = (uint16)150;
        }
        else
            cached_params->health = (uint16)0;
    }
    if ((sint16)actor->parameters->health)
        goto survival;
    if (!actor->character_animation)
    {
        DamageDeathCAS(victim);
        goto death_callback;
    }
    death_override = 0;
    if ((uint32)victim == player_actor_index)
    {
        CASRequestAction(victim, 13);
        target_tracking.locked = 0;
    }
    else
    {
        death_action = NPCKill(victim, source, &death_motion.xyz);
        if (death_action)
        {
            reaction = death_action;
            death_override = 1;
        }
    }
    action = reaction;
    if ((uint32)victim != player_actor_index && !death_override && actor->character_animation->flags[0] & 2 && (reaction - 15u < 2 || reaction == 18))
    {
        if (randPSX() % 100 >= 41)
            action = randPSX() % 6 + 101;
    }
    CASRequestAction(victim, action);
    if (death_override || reaction == 17)
    {
        if (actor->runtime_flags[2] - 1u < 2)
        {
            if (death_override)
            {
                impulse.v[0] = death_motion.v[0];
                impulse.v[1] = death_motion.v[1];
                impulse.v[2] = death_motion.v[2];
                movement = actor->movement;
                movement->translation.next[2].u[0] = 0;
                movement = actor->movement;
                movement->translation.next[2].u[1] = 0;
                movement = actor->movement;
                movement->translation.next[2].u[2] = 0;
            }
            else
            {
                if (source == -1)
                    actor_relative_pos(&area_origin, actor, &throw_dir.xyz);
                else
                {
                    objects = level_object_table();
                    source_actor = level_object_from(objects, source)->actor;
                    actor_relative_pos((pos ? &pos->xyz : NULL), source_actor, &throw_dir.xyz);
                    throw_dir.v[0] = 0u - throw_dir.v[0];
                    throw_dir.v[2] = 0u - throw_dir.v[2];
                }
                throw_dir.v[1] = 0;
                GTEMath_VectorNormal(&throw_dir.xyz, &throw_dir.xyz);
                impulse.v[0] = EGSMathFIXMul(throw_dir.v[0], -98304);
                impulse.v[1] = EGSMathFIXMul(throw_dir.v[1], -98304);
                impulse.v[2] = EGSMathFIXMul(throw_dir.v[2], -98304);
                impulse.v[1] = impulse.v[1] + (source == -1 ? 131072 : 114688u);
            }
            movement = actor->movement;
            acc_x = movement->translation.next[3].u[0];
            movement->translation.next[3].u[0] = acc_x + impulse.v[0];
            movement = actor->movement;
            acc_y = movement->translation.next[3].u[1];
            movement->translation.next[3].u[1] = acc_y + impulse.v[1];
            movement = actor->movement;
            acc_z = movement->translation.next[3].u[2];
            movement->translation.next[3].u[2] = acc_z + impulse.v[2];
        }
    }
death_callback:
    callback = damage_callbacks.death;
    goto invoke_callback;
survival:;
    if (actor->runtime_flags[2] - 1u < 2)
    {
        hit_dir.v[0] = zero_dir.v[0];
        hit_dir.v[1] = zero_dir.v[1];
        hit_dir.v[2] = zero_dir.v[2];
        hit_dir.v[3] = zero_dir.v[3];
        if (source != -1)
        {
            objects = level_object_table();
            source_actor = level_object_from(objects, source)->actor;
            actor_relative_pos((pos ? &pos->xyz : NULL), source_actor, &hit_dir.xyz);
        }
        id = actor->identity;
        if ((uint32)id == player_actor_index)
        {
            if (!player_burning_phase)
            {
                SysPlaySong(1, randPSX() % 5 + 53, actor, 0);
                id = actor->identity;
            }
            if ((uint32)id == player_actor_index)
            {
                if (player_burning_phase)
                    goto survival_callback;
                if (hit_dir.v[0] || hit_dir.v[1] || hit_dir.v[2])
                    AnimateGobjRequestHit(actor, &hit_dir, 0);
                else
                    AnimateGobjElectrocute(actor);
                goto survival_callback;
            }
        }
        if (hit_dir.v[0] || hit_dir.v[1] || hit_dir.v[2])
            AnimateGobjRequestHit(actor, &hit_dir, 1);
    }
survival_callback:
    callback = damage_callbacks.damaged;
invoke_callback:
    if (callback)
        callback(victim, context);
final_event:
    if (damageable || actor->runtime_flags[2] == 14)
        SysPostMessage(13, 4, context, victim, 0, 0, 0, 0);
}

static void iDamageShowParticle(sint32 source, GAME_OBJECT *actor, sint32 impact, const VEC4 *pos, const VEC3 *dir)
{
    FUNCTION_MARKER(0x8006784C, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    uint32 player_id;
    GAME_OBJECT *source_actor;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 definition;
    LEVEL_DEFINITION_TABLE definitions;
    OBJECT_PARAMETERS *params;
    uint32 flags;
    ANIMATION *anim;
    VEC4 emitter_pos;
    VEC3 src_pos, target_pos;
    VEC4 reverse_dir, shot_dir;
    VEC4 vertices[8];
    VEC3 box_axes[4];
    VEC4 bounds[2];
    const uint32 *parts;
    uint32 weapon, hit_part, part, rng;
    sint32 part_count, idx, part_mask, id, sound, channel, noise_radius, break_threshold;
    uint32 axis, vertex_count;
    switch (impact)
    {
        case 1:
            if (!actor)
            {
                reverse_dir.u[0] = 0 - dir->u[0];
                reverse_dir.u[1] = 0 - dir->u[1];
                reverse_dir.u[2] = 0 - dir->u[2];
                {
                    ParticleHitGobj(source, -1, (pos ? &pos->xyz : NULL), &reverse_dir.xyz);
                }
                return;
            }
            if (!player_aim.mode)
            {
                if (source < 0)
                    return;
                objects = level_object_table();
                player_id = player_actor_index;
                source_actor = level_object_from(objects, source)->actor;
                if ((uint32)source == player_id)
                    weapon = ((uint16)player_weapon_kind);
                else
                {
                    desc = level_object_from(objects, source_actor->identity);
                    weapon = (uint8)desc->flags;
                    if (!weapon)
                    {
                        flags = desc->flags & 0x3000;
                        weapon = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
                    }
                }
                src_pos.u[0] = source_actor->animation->frame->world.t[0];
                src_pos.u[1] = source_actor->animation->frame->world.t[1];
                src_pos.u[2] = source_actor->animation->frame->world.t[2];
                src_pos.u[1] = 0 - src_pos.u[1];
                target_pos.u[0] = actor->animation->frame->world.t[0];
                target_pos.u[1] = actor->animation->frame->world.t[1];
                target_pos.u[2] = actor->animation->frame->world.t[2];
                target_pos.u[1] = 0 - target_pos.u[1];
                shot_dir.u[0] = target_pos.u[0] - src_pos.u[0];
                shot_dir.u[1] = target_pos.u[1] - src_pos.u[1];
                shot_dir.u[2] = target_pos.u[2] - src_pos.u[2];
                hit_part = WhichBoneIsHit(actor->animation, &shot_dir.xyz, &parts, &part_count);
                emitter_pos.u[0] = (actor->animation)->parts[hit_part]->world.t[0];
                emitter_pos.u[1] = (actor->animation)->parts[hit_part]->world.t[1];
                emitter_pos.u[2] = (actor->animation)->parts[hit_part]->world.t[2];
                emitter_pos.u[1] = 0 - emitter_pos.u[1];
                emitter_pos.u[3] = 0;
                if ((weapon - 6 & 0xFFFF) < 2)
                {
                    for (idx = 0; idx < part_count; ++idx)
                    {
                        anim = actor->animation;
                        part = parts[idx];
                        EGSDisplayRegisterHMDDamage(anim, part, &shot_dir, NULL, &emitter_pos.xyz, 0);
                    }
                }
                else
                {
                    anim = actor->animation;
                    EGSDisplayRegisterHMDDamage(anim, hit_part, &shot_dir, NULL, &emitter_pos.xyz, 0);
                }
                id = actor->identity;
                {
                    ParticleHitGobj(source, id, &emitter_pos.xyz, dir);
                }
                return;
            }
            if (source < 0)
                return;
            objects = level_object_table();
            source_actor = level_object_from(objects, source)->actor;
            src_pos.u[0] = source_actor->animation->frame->world.t[0];
            src_pos.u[1] = source_actor->animation->frame->world.t[1];
            src_pos.u[2] = source_actor->animation->frame->world.t[2];
            src_pos.u[1] = 0 - src_pos.u[1];
            target_pos.u[0] = actor->animation->frame->world.t[0];
            target_pos.u[1] = actor->animation->frame->world.t[1];
            part_mask = sniper_aim.hit_mask;
            target_pos.u[2] = actor->animation->frame->world.t[2];
            target_pos.u[1] = 0 - target_pos.u[1];
            shot_dir.u[0] = target_pos.u[0] - src_pos.u[0];
            shot_dir.u[1] = target_pos.u[1] - src_pos.u[1];
            shot_dir.u[2] = target_pos.u[2] - src_pos.u[2];
            for (idx = 0; idx < 15; ++idx)
            {
                if (part_mask & 1)
                {
                    anim = actor->animation;
                    {
                        EGSDisplayRegisterHMDDamage(anim, idx, &shot_dir, (pos ? &pos->xyz : NULL), NULL, 1);
                    }
                }
                part_mask >>= 1;
            }
            {
                ParticleHitGobj(source, actor->identity, (pos ? &pos->xyz : NULL), dir);
            }
            return;
        case 23:
        {
            NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 1600);
        }
            if ((uint32)actor->identity != player_actor_index || !player_burning_phase)
            {
                SysPlaySong(2, randPSX() % 4 + 19, 0, (pos ? &pos->xyz : NULL));
            }
            {
                ParticleHitFlakJacket(source, actor->identity, (pos ? &pos->xyz : NULL), dir);
            }
            return;
        case 4:
            if (source == -1)
                return;
            if (actor && (sint16)actor->parameters->health <= 0)
                goto generic_impact;
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 480);
            }
            rng = randPSX();
            {
                ParticleSparkShowerTime((pos ? &pos->xyz : NULL), 64, 0xFFFF, (rng & 7) + 4);
            }
            channel = 2;
            sound = randPSX() % 4;
            goto positioned_voice;
        case 11:
        case 14:
            if (source == -1)
                return;
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 480);
            }
            {
                ParticleWood(0, pos, dir, 0x003C3232);
            }
            if ((uint32)source != player_actor_index && !(randPSX() & 1))
                return;
            goto random_voice;
        case 13:
        case 20:
            if (source == -1)
                return;
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 480);
            }
            {
                ParticleWood(0, pos, dir, 0x0020303C);
            }
            if (randPSX() & 3)
                return;
            goto random_voice;
        case 3:
        case 19:
            if (source == -1)
                return;
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 480);
            }
            {
                ParticleHitSnow(source, pos);
            }
            if (randPSX() & 3)
                return;
            goto random_voice;
        case 9:
            if (source == -1)
                return;
            if (actor)
            {
                if ((uint32)actor->runtime_flags[2] - 7 < 2)
                {
                    if ((uint32)actor->runtime_flags[2] == 8)
                    {
                        {
                            ParticleHitChopper(0, pos, dir);
                        }
                        noise_radius = 6400;
                    }
                    else
                    {
                        {
                            ParticleHitWall(source, pos, dir, 0x00C0FFFF);
                        }
                        noise_radius = 1600;
                    }
                    {
                        NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), noise_radius);
                    }
                    channel = 2;
                    sound = randPSX() % 4 + 12;
                    goto positioned_voice;
                }
            }
            {
                ParticleHitSnow(source, pos);
            }
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 16000);
            }
            channel = 2;
            sound = randPSX() % 4;
            goto positioned_voice;
        case 5:
        case 17:
            if (!actor)
                return;
            params = actor->parameters;
            break_threshold = (sint16)params->capacity;
            if (break_threshold == 32767)
            {
                {
                    ParticleHitWall(source, pos, dir, 0x00C0FFFF);
                }
                channel = 1;
                sound = 17;
                goto positioned_voice;
            }
            if ((sint16)params->health <= 0 || actor->flags[1] & 0x80 || (sint16)params->damage < break_threshold)
                goto invalid_health;
            if (source != -1)
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 3200);
            }
            EGSCollideGetTransformedBox(actor->animation, box_axes);
            vertex_count = 4;
            goto construct_bounds;
        case 6:
        case 22:
            if (!actor)
                return;
            params = actor->parameters;
            if ((sint16)params->health <= 0 || actor->flags[1] & 0x80)
                goto invalid_health;
            if ((sint32)(uint32)((sint16)params->damage) < (sint32)(uint32)((sint16)params->capacity))
                goto invalid_health;
            id = source;
            if (source == -1)
                id = player_actor_index;
            {
                NPCSoundGobj(1, id, (pos ? &pos->xyz : NULL), 3200);
            }
            EGSCollideGetTransformedBox(actor->animation, box_axes);
            vertex_count = 8;
        construct_bounds:
            for (axis = 0; axis < 3; ++axis)
            {
                vertices[0].u[axis] = box_axes[0].u[axis];
                vertices[1].u[axis] = box_axes[0].u[axis] + box_axes[1].u[axis];
                vertices[2].u[axis] = box_axes[0].u[axis] + box_axes[3].u[axis];
                vertices[3].u[axis] = box_axes[1].u[axis] + vertices[2].u[axis];
                if (vertex_count == 8)
                {
                    vertices[4].u[axis] = box_axes[0].u[axis] + box_axes[2].u[axis];
                    vertices[5].u[axis] = vertices[1].u[axis] + box_axes[2].u[axis];
                    vertices[6].u[axis] = vertices[2].u[axis] + box_axes[2].u[axis];
                    vertices[7].u[axis] = vertices[3].u[axis] + box_axes[2].u[axis];
                }
            }
            vertices[0].u[3] = 0;
            EGSGeometry_GetBoundingBox(vertices, vertex_count, bounds);
            if (vertex_count == 4)
            {
                id = actor->identity;
                ParticleGlassPaneCeiling(source, id, &bounds[0].xyz, &bounds[1].xyz);
                sound = impact == 5 ? 3 : 4;
            }
            else
            {
                {
                    ParticleGlassPaneWall(source, actor, &bounds[0], &bounds[1], dir);
                }
                sound = 4;
            }
            goto actor_voice;
        invalid_health:
            id = actor->identity;
            if (id == 666)
                return;
            objects = level_object_table();
            definition = level_object_from(objects, id)->definition_index;
            definitions = level_definition_table();
            if (((sint16)(uint16)level_definition_read_from(definitions, definition).classification) != 52)
                return;
            SysPlaySong(0, 3, actor, 0);
            {
                iDamageShowParticleGlassSpark(source, pos, dir);
            }
            return;
        case 10:
            if (!actor)
                return;
            params = actor->parameters;
            if ((sint16)params->health <= 0 || actor->flags[1] & 0x80)
                return;
            if ((sint32)(uint32)((sint16)params->damage) < (sint32)(uint32)((sint16)params->capacity))
                return;
            emitter_pos.u[0] = actor->animation->frame->world.t[0];
            emitter_pos.u[1] = actor->animation->frame->world.t[1];
            emitter_pos.u[2] = actor->animation->frame->world.t[2];
            emitter_pos.u[1] = 0 - emitter_pos.u[1];
            emitter_pos.u[3] = 0;
            if (source != -1)
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 640);
            }
            ParticleGlassPoint(source, actor->identity, &emitter_pos);
            id = actor->identity;
            sound = 3;
            if (id != 666)
            {
                objects = level_object_table();
                definition = level_object_from(objects, id)->definition_index;
                definitions = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(definitions, definition).classification) == 114)
                    sound = 28;
            }
        actor_voice:
            SysPlaySong(0, sound, actor, 0);
            actor->flags[1] = (uint8)(actor->flags[1] | 0x80);
            return;
        case 21:
            if (source == -1)
                return;
            {
                iDamageShowParticleGlassSpark(source, pos, dir);
            }
            if (actor)
                SysPlaySong(0, 3, actor, 0);
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 480);
            }
            return;
        case 12:
        case 16:
        case 24:
        {
            ParticleSparkSphere(pos, 0x3214);
        }
            if (source != -1)
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 480);
            }
            return;
        case 8:
            if ((sint16)actor->parameters->health > 0)
            {
                if (source != -1)
                {
                    NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 32000);
                }
                {
                    ParticleExplosion(source, (pos ? &pos->xyz : NULL), 4096, 1);
                }
            }
            return;
        case 18:
            return;
        default:
        generic_impact:
            if (source == -1)
                return;
            {
                NPCSoundGobj(1, source, (pos ? &pos->xyz : NULL), 480);
            }
            {
                ParticleHitWall(source, pos, dir, 0x00C0FFFF);
            }
        random_voice:
            channel = 2;
            sound = randPSX() % 4;
        positioned_voice:
        {
            SysPlaySong(channel, sound, 0, (pos ? &pos->xyz : NULL));
        }
            return;
    }
}

uint32 DamageRadius(sint16 owner, const VEC3 *pos, uint32 damage, sint32 inner_radius, sint32 outer_radius, sint32 reaction, uint8 include_owner)
{
    FUNCTION_MARKER(0x8006A4B8, "SCUS_942.40");
    VEC4 origin;
    VEC4 target_pos;
    LIST_NODE *scene_node;
    ANIMATION *anim;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor, *blocker, *origin_actor;
    uint32 flags;
    uint32 origin_z, definition, target_z, hit_count;
    uint32 idx;
    COLLISION_CANDIDATE *hit;
    COLLISION_CANDIDATE **cursor;
    LEVEL_OBJECT_TABLE objects;
    uint32 player_seen;
    uint32 character;
    uint32 blocked;
    uint32 raw_distance;
    uint32 published_y, published_z;
    sint32 id, distance, near_survivors, blocker_id, falloff_num, falloff_span, falloff_damage;
    player_seen = 0;
    near_survivors = 0;
    if (pos)
    {
        origin.u[0] = pos->u[0];
        origin.u[1] = pos->u[1];
        origin.u[2] = pos->u[2];
        origin.u[3] = 0; /* sf-radial-query-private-fourths repair */
    }
    else
    {
        origin_actor = level_object_at(owner)->actor;
        origin.u[0] = origin_actor->animation->frame->world.t[0];
        origin.u[1] = origin_actor->animation->frame->world.t[1];
        origin_z = origin_actor->animation->frame->world.t[2];
        origin.u[1] = 0 - origin.u[1];
        origin.u[2] = origin_z;
        origin.u[3] = 0; /* sf-radial-query-private-fourths repair */
    }
    scene_node = game_camera.view->scene;
    for (;;)
    {
        if (!scene_node && player_seen)
            return near_survivors;
        anim = scene_node ? scene_node->value : player_actor->animation;
        flags = (uint16)anim->sort_mode;
        id = flags & 1023;
        if (!(flags & 0x2000))
            goto next_target;
        desc = level_object_at(id);
        actor = desc->actor;
        character = (uint32)actor->runtime_flags[2] - 1 < 2;
        if (id == (sint32)player_actor_index)
            player_seen = 1;
        if (!include_owner && owner == id)
            goto next_target;
        if ((sint16)actor->parameters->health <= 0 || !actor->target)
            goto next_target;
        if (id != 666)
        {
            definition = desc->definition_index;
            if (((sint16)(uint16)level_definition_read(definition).classification) == 2)
                goto next_target;
        }
        if (reaction == 18 && !character)
            goto next_target;
        if (player_seen && player_pos_override.enabled)
        {
            target_pos.u[0] = player_pos_override.pos.u[0];
            target_pos.u[1] = player_pos_override.pos.u[1];
            target_pos.u[2] = player_pos_override.pos.u[2];
            target_pos.u[3] = player_pos_override.enabled;
        }
        else
        {
            target_pos.u[0] = anim->frame->world.t[0];
            target_pos.u[1] = anim->frame->world.t[1];
            target_z = anim->frame->world.t[2];
            target_pos.u[1] = 0 - target_pos.u[1];
            target_pos.u[2] = target_z;
            target_pos.u[3] = 0; /* sf-radial-query-private-fourths repair */
        }
        EGSGeometry_GetFuzzyDistancePoint2Point(&target_pos.xyz, &origin.xyz, &raw_distance);
        distance = raw_distance;
        if (distance <= 0)
            distance = 1;
        if (distance > outer_radius)
            goto next_target;
        blocked = 0;
        if (id == (sint32)player_actor_index)
        {
            radial_segment(&target_pos, &origin);
            if (collision_results.sorted_count)
            {
                idx = 0;
                cursor = collision_results.sorted;
                objects = level_object_table();
                do
                {
                    hit = *cursor;
                    if ((uint32)distance < hit->proj.depth)
                        break;
                    if (!hit->category)
                    {
                        blocked = 1;
                        break;
                    }
                    blocker_id = -1;
                    if (hit && hit->category == 1)
                        blocker_id = (uint16)hit->proj.anim->sort_mode & 1023;
                    if (blocker_id != -1)
                    {
                        blocker = level_object_from(objects, blocker_id)->actor;
                        if (((blocker->runtime_flags[0] | (uint32)blocker->runtime_flags[2] << 16) & 0xFF0010) == 0x90000)
                        {
                            blocked = 1;
                            break;
                        }
                    }
                    hit_count = collision_results.sorted_count;
                    idx += 1;
                    ++cursor;
                } while (idx < hit_count);
            }
        }
        if (blocked)
            goto next_target;
        if (distance > inner_radius)
        {
            falloff_num = damage * ((uint32)outer_radius - (uint32)distance);
            falloff_span = (uint32)outer_radius - (uint32)inner_radius;
            if (!falloff_span)
                arithmetic_fault(0x8006A4B8, 0x8006AA14);
            if (falloff_span == -1 && (uint32)falloff_num == 0x80000000)
                arithmetic_fault(0x8006A4B8, 0x8006AA2C);
            falloff_damage = falloff_num / falloff_span;
            if (falloff_damage <= 0)
                falloff_damage = 1;
            DamageGOBJ(-1, owner, id, (sint16)falloff_damage, (uint16)reaction);
        }
        else
        {
            DamageGOBJ(-1, owner, id, (sint16)damage, (uint16)reaction);
            if (inner_radius >= 256 && distance < inner_radius >> 1 && reaction == 17)
            {
                if (character && !(actor->state->flags & 4) && (sint16)actor->parameters->health != 32767)
                    NPCPutFireOnNPCMove(id);
                if ((sint16)actor->parameters->health >= 2)
                    near_survivors = (uint32)near_survivors + 1;
            }
        }
        published_y = origin.u[1];
        published_z = origin.u[2];
        area_origin.u[0] = origin.u[0];
        area_origin.u[1] = published_y;
        area_origin.u[2] = published_z;
        if (reaction == 18)
            return 1;
    next_target:
        if (scene_node)
            scene_node = scene_node->next;
    }
}

uint32 DamageExplosion(sint32 owner, const VEC3 *pos, uint8 weapon_event)
{
    FUNCTION_MARKER(0x8006AAF0, "SCUS_942.40");
    VEC4 amplitude;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 damage;
    uint32 grenade_flags;
    sint32 radius = 640, near_survivors;
    amplitude.u[0] = explosion_shake.u[0];
    amplitude.u[1] = explosion_shake.u[1];
    amplitude.u[2] = explosion_shake.u[2];
    amplitude.u[3] = explosion_shake.u[3];
    if (weapon_event)
    {
        WeaponDoFiredCallback((sint16)owner, 19);
        if (owner != -1)
        {
            objects = level_object_table();
            actor = level_object_from(objects, owner)->actor;
            if (actor->state && actor->state->role == 9)
                radius = 320;
        }
    }
    damage = weapon_profile(19)->damage_flags >> 6 & 0x3FF;
    near_survivors = DamageRadius((sint16)owner, pos, damage, radius, radius, 17, 1);
    ParticleExplosion((near_survivors > 0 || !weapon_event ? 666 : -1), pos, 4096, 1);
    if (near_survivors > 0)
    {
        ParticleFire(pos, 4096, -1, 0, 50, 75);
    }
    GameCameraShakeStart(NULL, 5, 1, &amplitude, NULL, pos, 0);
    if (!weapon_event)
        return 0;
    grenade_flags = grenade_effect_flags;
    grenade_flags &= owner == (sint32)player_actor_index ? 0xFE : 0xFD;
    grenade_effect_flags = (uint8)grenade_flags;
    return grenade_flags;
}

sint32 DamageDeathCAS(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 player_id;
    OBJECT_PARAMETERS *params;
    uint32 aim_mode;
    ANIMATION *anim;
    uint32 reply;
    FUNCTION_MARKER(0x80069980, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    player_id = player_actor_index;
    params = actor->parameters;
    params->health = (uint16)0xFFFF;
    if (id == (sint32)player_id)
    {
        params = actor->parameters;
        aim_mode = player_aim.mode;
        params->capacity = (uint16)0;
        if (aim_mode)
            SniperSetMode(0);
    }
    reply = (uint32)actor->runtime_flags[2] - 1 < 2;
    if (!reply)
    {
        anim = actor->animation;
        reply = anim->flags[2] & 8;
        if (reply)
            return animation_show_detail(anim);
    }
    return (sint32)reply;
}

sint32 SortDamage(uint32 ot_idx)
{
    FUNCTION_MARKER(0x800D3050, "SCUS_942.40");
    /* original sha256: d2fdfa605fbcdec5184551aec9fcb0a086c819b0444063fc3982fa6cb4aa3f63 */
    for (uint32 idx = 0; idx < DAMAGE_QUAD_COUNT; ++idx)
    {
        DAMAGE_QUAD *quad = &marks.quads[idx];
        if (quad->active)
        {
            uint32 view_idx = views.current_index;
            uint32 green = view_at(view_idx)->flags & 0x10;
            EGSDisplaySortDamage(quad, green, render_view_ordering((sint32)ot_idx));
        }
    }
    return 0;
}

sint32 EGSDisplayRemoveDamage(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x800CD1EC, "SCUS_942.40");
    for (uint32 idx = 0; idx < DAMAGE_QUAD_COUNT; ++idx)
    {
        DAMAGE_QUAD *quad = &marks.quads[idx];
        if (!quad->footprint && quad->actor == actor)
        {
            quad->active = 0;
            quad->actor = NULL;
        }
    }
    return 0;
}

sint32 ObjectRemoveAndIgnoreBulletHoles(GAME_OBJECT *actor)
{
    uint32 reply;
    FUNCTION_MARKER(0x8002A404, "SCUS_942.40");
    reply = actor->runtime_flags[0] & 0x7F;
    if (actor->runtime_flags[0] & 0x80)
    {
        actor->runtime_flags[0] = (uint8)reply;
        reply = EGSDisplayRemoveDamage(actor);
    }
    return (sint32)reply;
}

static void EGSDisplaySortDamage(DAMAGE_QUAD *quad, uint32 green, GsNativeOT *ot)
{
    uint32 *packet, *ot_entry;
    uint32 command, uv, link, sz0, sz1, sz2, depth_sum, idx;
    sint32 depth;
    RENDER_OT_TARGET ot_target = {ot, 0};
    FUNCTION_MARKER(0x800D69D8, "SCUS_942.40");
    command = green ? 0x2E002800 : 0x2E282828;
    packet = GsGetWorkBase();
    xport_gte_write_data(0, quad->vertices[0].u[0] | (uint32)quad->vertices[0].u[1] << 16);
    xport_gte_write_data(1, quad->vertices[0].u[2]);
    xport_gte_write_data(2, quad->vertices[1].u[0] | (uint32)quad->vertices[1].u[1] << 16);
    xport_gte_write_data(3, quad->vertices[1].u[2]);
    xport_gte_write_data(4, quad->vertices[3].u[0] | (uint32)quad->vertices[3].u[1] << 16);
    xport_gte_write_data(5, quad->vertices[3].u[2]);
    xport_gte_execute(0x280030);
    sz0 = xport_gte_read_data(16);
    sz1 = xport_gte_read_data(17);
    depth_sum = add(sz0, sz1, 0x800D6A2C);
    sz2 = xport_gte_read_data(18);
    depth_sum = add(depth_sum, sz2, 0x800D6A38);
    depth = (sint32)(depth_sum >> 2) - 50;
    if (depth < 50 || depth >= 4097)
        return;
    xport_gte_execute(0x1400006);
    if ((sint32)xport_gte_read_data(24) < 0)
        return;
    uint8 native = hd_native();
    render_packet_require_output(packet, native ? 4 : 40);
    if (!native)
    {
        packet[1] = command;
        for (idx = 0; idx < 3; ++idx)
        {
            packet[2 + 2 * idx] = xport_gte_read_data(12 + idx);
            uv = quad->uv[idx];
            packet[3 + 2 * idx] = uv;
        }
    }
    xport_gte_write_data(0, quad->vertices[2].u[0] | (uint32)quad->vertices[2].u[1] << 16);
    xport_gte_write_data(1, quad->vertices[2].u[2]);
    xport_gte_execute(0x180001);
    if (!native)
    {
        packet[8] = xport_gte_read_data(14);
        packet[9] = quad->uv[3];
    }
    ot_entry = render_ordering_slot(&ot_target, depth & 0xFFFC);
    link = *ot_entry;
    packet[0] = link & 0x00FFFFFF | (native ? 0 : 0x09000000);
    static const uint8 render_order[4] = {0, 1, 3, 2};
    VECTORF render_points[4];
    POLY_FT4 render_material = {0};
    render_material.rgbc.rgbc = command;
    for (uint32 i = 0; i < 4; ++i)
    {
        const VEC3S *point = &quad->vertices[render_order[i]];
        render_points[i] = (VECTORF){point->v[0], point->v[1], point->v[2]};
        render_material.p[i].uv.u = (uint8)quad->uv[i];
        render_material.p[i].uv.v = (uint8)(quad->uv[i] >> 8);
        render_material.p[i].attr = (uint16)(quad->uv[i] >> 16);
    }
    hd_quad_capture(&quad->render, render_points, command);
    HD_EFFECT_HISTORY render = quad->render;
    render.color = render.previous_color = (CVECTOR){(uint8)command, (uint8)(command >> 8), (uint8)(command >> 16), 0};
    hd_quad_packet(view_at(views.current_index), &render, &render_material, packet);
    *ot_entry = gpu_packet_link((uintptr)packet);
    GsSetWorkBase(packet + (native ? 1 : 10));
}

static uint32 add(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < -2147483647 - 1 || sum > 2147483647)
        xport_mips_overflow_exception(site);
    return (uint32)sum;
}

uint32 damage_lethal(GAME_OBJECT *actor, GAME_OBJECT *target, uint32 reaction)
{
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x8006A330, "SCUS_942.40");
    params = actor->parameters;
    params->effect = (uint16)reaction;
    params = actor->parameters;
    params->damage_source = (uint16)0xFFFF;
    params = actor->parameters;
    params->damage_context = target->identity;
    params = actor->parameters;
    params->damage = (uint16)(params->capacity + params->health);
    return DamageGobjCAS(actor->identity);
}

uint32 DamageGOBJHierarchy(sint16 id, sint16 context)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    sint16 linked;
    FUNCTION_MARKER(0x8006A080, "SCUS_942.40");
    objects = level_object_table();
    linked = (sint16)level_object_from(objects, id)->reference_id;
    actor = level_object_from(objects, id)->actor;
    while (linked != -1)
    {
        if (level_object_from(objects, linked)->actor)
        {
            DamageGOBJ(-1, context, linked, (sint32)((sint16)actor->parameters->damage), 15);
        }
        objects = level_object_table();
        linked = (sint16)level_object_from(objects, linked)->reference_id;
    }
    return 0xFFFF0000;
}

uint32 DamageKillAllPeople(sint32 context, sint16 reaction)
{
    sint32 object_count, idx = 0;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor, *target;
    FUNCTION_MARKER(0x8006A398, "SCUS_942.40");
    object_count = level_metadata.object_count;
    while (idx < object_count)
    {
        objects = level_object_table();
        actor = level_object_from(objects, idx)->actor;
        if (actor)
        {
            if ((uint32)actor->runtime_flags[2] - 1 < 2)
            {
                if ((uint32)actor->runtime_flags[2] == 2 && (sint8)actor->state->movement_slot == -1)
                    DamageDestroyImmediately((sint16)context, idx);
                else
                {
                    objects = level_object_table();
                    target = level_object_from(objects, context)->actor;
                    damage_lethal(actor, target, reaction);
                }
            }
        }
        object_count = level_metadata.object_count;
        ++idx;
    }
    npc_population.activation_suppressed = 1;
    return 1;
}

static const uint32 default_parts[4] = {5, 6, 14, 13};
static const uint32 positive_parts[4] = {5, 6, 3, 4};
static const uint32 negative_parts[4] = {11, 12, 9, 10};
static const uint32 axial_parts[2] = {14, 13};

static struct
{
    uint8 pending;
    uint32 c[4];
} hit_limits = {
    1,
    {0, 0, 0, 0}
};

static sint32 shift12(uint32 product)
{
    if ((sint32)product < 0)
        return (sint32)(0 - (uint32)((sint32)(0 - product) >> 12));
    return (sint32)product >> 12;
}

static sint32 WhichBoneIsHit(ANIMATION *anim, const VEC3 *dir_input, const uint32 **parts_ret, sint32 *count_ret)
{
    FUNCTION_MARKER(0x800674E4, "SCUS_942.40");
    uint32 rng, side_dot, forward_dot, sector_mask;
    VEC3 forward, dir, side;
    sint32 side_proj, forward_proj;
    rng = randPSX() & 3;
    forward.v[0] = anim->frame->world.m[0][2];
    forward.v[1] = anim->frame->world.m[1][2];
    forward.v[2] = anim->frame->world.m[2][2];
    forward.v[1] = 0 - (uint32)forward.v[1];
    if (hit_limits.pending)
    {
        hit_limits.c[0] = rcos(455);
        hit_limits.c[1] = rcos(455);
        hit_limits.c[2] = rcos(739);
        hit_limits.c[3] = rcos(739);
        hit_limits.pending = 0;
    }
    dir.v[0] = dir_input->u[0];
    dir.v[1] = dir_input->u[1];
    dir.v[2] = dir_input->u[2];
    dir.v[1] = 0;
    GTEMath_VectorNormal(&dir, &dir);
    forward.v[1] = 0;
    GTEMath_VectorNormal(&forward, &forward);
    side.v[0] = forward.v[2];
    side.v[1] = 0;
    side.v[2] = 0 - (uint32)forward.v[0];
    *count_ret = 4;
    side_dot = dir.v[0] * (uint32)side.v[0];
    side_dot += dir.v[1] * (uint32)side.v[1];
    side_dot += dir.v[2] * (uint32)side.v[2];
    side_proj = shift12(side_dot);
    sector_mask = 0;
    if (side_proj >= (sint32)hit_limits.c[1])
        sector_mask = 2;
    else
    {
        if (((sint32)(0 - hit_limits.c[0])) >= side_proj)
            sector_mask = 1;
    }
    forward_dot = dir.v[0] * (uint32)forward.v[0];
    forward_dot += dir.v[1] * (uint32)forward.v[1];
    forward_dot += dir.v[2] * (uint32)forward.v[2];
    forward_proj = shift12(forward_dot);
    if (forward_proj >= (sint32)hit_limits.c[3])
        sector_mask |= 8;
    else
    {
        if (((sint32)(0 - hit_limits.c[2])) >= forward_proj)
            sector_mask |= 4;
    }
    if (sector_mask & 2)
    {
        *parts_ret = positive_parts;
        return (rng & 1) ? 5 : 6;
    }
    if (sector_mask & 1)
    {
        *parts_ret = negative_parts;
        return (rng & 1) ? 11 : 12;
    }
    if (sector_mask & 12)
    {
        *parts_ret = axial_parts;
        *count_ret = 2;
        return (rng & 1) ? 14 : 13;
    }
    *parts_ret = default_parts;
    return (sint32)default_parts[rng];
}

void DamageDestroyImmediately(sint16 context, sint32 victim)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    OBJECT_PARAMETERS *params;
    DAMAGE_CALLBACK callback;
    FUNCTION_MARKER(0x8006A2B8, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, victim)->actor;
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
    params = actor->parameters;
    callback = damage_callbacks.death;
    params->health = (uint16)0xFFFF;
    if (!callback)
        return;
    callback((sint16)victim, context);
}

static sint32 DamageDestroyAssociatedObjects(sint16 parent, sint16 source, sint16 classification)
{
    sint32 object_count;
    uint32 idx = 0;
    FUNCTION_MARKER(0x8006A170, "SCUS_942.40");
    object_count = level_metadata.object_count;
    if (object_count <= 0)
        return object_count;
    do
    {
        sint32 matches;
        if (idx == 666)
            matches = classification == 666;
        else
        {
            LEVEL_OBJECT_TABLE objects = level_object_table();
            uint32 definition = level_object_from(objects, idx)->definition_index;
            LEVEL_DEFINITION_TABLE definitions = level_definition_table();
            matches = ((sint16)(uint16)level_definition_read_from(definitions, definition).classification) == classification;
        }
        if (matches)
        {
            LEVEL_OBJECT_TABLE objects = level_object_table();
            GAME_OBJECT *actor = level_object_from(objects, idx)->actor;
            if (actor)
            {
                sint16 id = actor->identity;
                if ((sint32)level_object_from(objects, id)->reference_id == parent)
                {
                    const OBJECT_PARAMETERS *params = actor->parameters;
                    DamageGOBJ(-1, source, id, ((sint16)params->health), 15);
                }
            }
        }
        object_count = level_metadata.object_count;
        ++idx;
    } while ((sint32)idx < object_count);
    return 0;
}

sint32 InitDamagePolys(void)
{
    FUNCTION_MARKER(0x800CCDA8, "SCUS_942.40");
    sint32 idx;
    for (idx = DAMAGE_QUAD_COUNT - 1; idx >= 0; --idx)
    {
        DAMAGE_QUAD *quad = &marks.quads[(uint32)idx];
        quad->active = 0;
        quad->actor = NULL;
        quad->footprint = 0;
        hd_effect_reset(&quad->render);
    }
    marks.cursor = 0;
    return -56;
}

sint32 DamageGOBJ(sint16 source, sint16 context, sint16 victim, sint16 damage, uint16 reaction)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *source_actor;
    GAME_OBJECT *actor;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 definition;
    LEVEL_DEFINITION_TABLE definitions;
    OBJECT_PARAMETERS *params;
    uint32 flags;
    const VEC3 *pos;
    TARGET_CONTROL *control;
    uint32 refresh_shadow;
    sint32 source_id, weapon, boosted_damage, pending_damage;
    FUNCTION_MARKER(0x80069CB0, "SCUS_942.40");
    if (source == -1)
        weapon = -1;
    else
    {
        objects = level_object_table();
        source_actor = level_object_from(objects, source)->actor;
        source_id = source_actor->identity;
        if ((uint32)source_id == player_actor_index)
            weapon = player_weapon_kind;
        else
        {
            desc = level_object_from(objects, source_id);
            weapon = (uint8)desc->flags;
            if (!weapon)
            {
                flags = desc->flags & 0x3000;
                weapon = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
            }
        }
    }
    objects = level_object_table();
    actor = level_object_from(objects, victim)->actor;
    if (source == -1)
        source_actor = NULL;
    else
        source_actor = level_object_from(objects, source)->actor;
    pending_damage = damage;
    if ((uint32)source == player_actor_index && game_debug_options.enhanced_combat)
    {
        if (victim == source)
            return victim;
        boosted_damage = 10 * damage;
        pending_damage = (sint16)boosted_damage > damage ? boosted_damage : 32767;
    }
    if (actor->runtime_flags[2] == 2)
    {
        if (actor->state && !(actor->state->flags & 0x200))
            return 0;
    }
    if ((sint16)reaction != 2194 && weapon == 16)
    {
        control = source_actor->target;
        if (victim == control->target_identity)
        {
            if ((uint32)victim == player_actor_index && player_pos_override.enabled)
                return ParticleGrenadeLauncher(source, &player_pos_override.pos);
            else
                pos = &source_actor->target->hit_position.xyz;
        }
        else
            pos = &control->collision_position.xyz;
        return ParticleGrenadeLauncher(source, pos);
    }
    if ((uint32)context != player_actor_index && victim != 666)
    {
        objects = level_object_table();
        definition = level_object_from(objects, victim)->definition_index;
        definitions = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(definitions, definition).classification) == 46)
            return 46;
    }
    refresh_shadow = 0;
    if (((sint16)level_metadata.selected_level) == 4)
    {
        if ((sint16)actor->parameters->health == 32767)
            refresh_shadow = actor->character_animation != 0;
    }
    params = actor->parameters;
    params->damage_source = source;
    params = actor->parameters;
    params->damage_context = context;
    params = actor->parameters;
    if (source != -1 && actor->runtime_flags[0] & 0x10)
        pending_damage = 0;
    params->damage = (uint16)pending_damage;
    params = actor->parameters;
    params->effect = reaction;
    if (actor->character_animation)
    {
        if ((sint16)actor->parameters->health > 0 && !refresh_shadow)
            return CASRequestAction(victim, 14);
    }
    DamageGobjCAS(victim);
    if (refresh_shadow)
        return (sint32)ShadowRequestDraw(actor, 1);
    return 0;
}

DAMAGE_CALLBACKS damage_callbacks;

DAMAGE_CALLBACK DamageSetDamagedCallback(DAMAGE_CALLBACK callback)
{
    DAMAGE_CALLBACK prev;
    FUNCTION_MARKER(0x800686E4, "SCUS_942.40");
    prev = damage_callbacks.damaged;
    damage_callbacks.damaged = callback;
    return prev;
}

DAMAGE_CALLBACK damage_on_death(DAMAGE_CALLBACK callback)
{
    DAMAGE_CALLBACK prev;
    FUNCTION_MARKER(0x800686F4, "SCUS_942.40");
    prev = damage_callbacks.death;
    damage_callbacks.death = callback;
    return prev;
}
