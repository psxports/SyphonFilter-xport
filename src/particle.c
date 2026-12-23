#include "game.h"

static sint32 getShift(sint32 size)
{
    sint32 bits;
    FUNCTION_MARKER(0x80055530, "SCUS_942.40");
    for (bits = 0; size > 0; ++bits)
    {
        size >>= 1;
    }
    return bits - 1;
}

#include "particle.h"

PARTICLE *particle_visual_owner(const void *visual)
{
    uintptr offset = (uintptr)visual - (uintptr)particle_system.particles;
    if (offset >= sizeof(particle_system.particles) || offset % sizeof(PARTICLE) != offsetof(PARTICLE, visual))
    {
        return NULL;
    }
    return &particle_system.particles[offset / sizeof(PARTICLE)];
}

void particle_line_capture(PARTICLE *particle, const VEC3 *start, const VEC3 *end, const float offsets[2][2])
{
    VECTORF points[2] = {
        {(sint32)start->u[0], -(float)(sint32)start->u[1], (sint32)start->u[2]},
        {(sint32)end->u[0],   -(float)(sint32)end->u[1],   (sint32)end->u[2]  },
    };
    const RENDER_PACKET *packet = &particle->visual.primitive.packet;
    uint32 colors[2] = {packet->line_f.rgbc.rgbc, packet->line_f.rgbc.rgbc};
    if (packet->line_f.rgbc.code & 16)
    {
        colors[1] = packet->line_g.p[1].rgbc.rgbc;
    }
    hd_line_capture(&particle->render, points, colors, offsets);
}

#include "level.h"
#include "geometry.h"

#include "camera.h"
#include "weapon.h"

static sint32 bound(sint32 value);

static void ParticleBuildGlass(PARTICLE *particle, const VEC3 *start, const VEC3 *delta, const VEC3 *end, sint32 kind, uint32 textured)
{
    FUNCTION_MARKER(0x800520B0, "SCUS_942.40");
    uint32 dx, sx, sy, ey, dz, sz, dy, edge_x, scaled, stretch, idx, axis;
    VEC3 middle, centre, vertices[3];
    uint32 x, y, z, angle, radius;
    sy = start->u[1];
    ey = end->u[1];
    edge_x = start->u[0] + ((sint32)delta->u[0] >> 1);
    middle.u[0] = (sint32)(edge_x + end->u[0]) >> 1;
    centre.u[0] = (sint32)(edge_x + middle.u[0]) >> 1;
    middle.u[2] = (sint32)(start->u[2] + ((sint32)delta->u[2] >> 1) + end->u[2]) >> 1;
    dy = delta->u[1];
    particle->position.u[0] = centre.u[0];
    middle.u[1] = (sint32)(sy + ((sint32)dy >> 1) + ey) >> 1;
    centre.u[1] = (sint32)(start->u[1] + ((sint32)delta->u[1] >> 1) + middle.u[1]) >> 1;
    particle->position.u[1] = centre.u[1];
    centre.u[2] = (sint32)(start->u[2] + ((sint32)delta->u[2] >> 1) + middle.u[2]) >> 1;
    particle->position.u[2] = centre.u[2];
    sx = start->u[0];
    sy = start->u[1];
    vertices[0].u[0] = sx - centre.u[0];
    vertices[0].u[1] = sy - centre.u[1];
    sz = start->u[2];
    dx = delta->u[0];
    vertices[0].u[2] = sz - centre.u[2];
    vertices[1].u[0] = vertices[0].u[0] + dx;
    dy = delta->u[1];
    dz = delta->u[2];
    vertices[1].u[1] = vertices[0].u[1] + dy;
    vertices[1].u[2] = vertices[0].u[2] + dz;
    stretch = (randPSX() & 15) + 8;
    for (idx = 0; idx < 3; ++idx)
    {
        scaled = (middle.u[idx] - centre.u[idx]) * stretch;
        vertices[2].u[idx] = (sint32)scaled >> 3;
    }
    if (kind == 3 || kind == 6)
    {
        axis = kind == 3 ? 0 : 2;
        if (textured)
            particleGlassTexture(&particle->visual.primitive, (sint32)(centre.u[axis] + vertices[0].u[axis]), (sint32)(centre.u[1] + vertices[0].u[1]), (sint32)(centre.u[axis] + vertices[1].u[axis]), (sint32)(centre.u[1] + vertices[1].u[1]), (sint32)(centre.u[axis] + vertices[2].u[axis]), (sint32)(centre.u[1] + vertices[2].u[1]));
        for (idx = 0; idx < 3; ++idx)
        {
            x = idx == 0 ? vertices[0].u[axis] : idx == 1 ? vertices[1].u[axis] : vertices[2].u[axis];
            y = idx == 0 ? vertices[0].u[1] : idx == 1 ? vertices[1].u[1] : vertices[2].u[1];
            z = idx == 0 ? vertices[0].u[2 - axis] : idx == 1 ? vertices[1].u[2 - axis] : vertices[2].u[2 - axis];
            angle = ratan2((sint32)y, (sint32)x);
            particle->vertices[idx].polar.angle = (sint16)(uint16)angle;
            radius = SquareRoot0((sint32)(y * y + x * x));
            particle->vertices[idx].polar.radial.radius = (sint16)(uint16)radius;
            particle->vertices[idx].polar.extent.depth = (sint16)(uint16)z;
        }
    }
    particle->phase = (uint16)0;
}

uint32 ParticleNPCFireMove(sint16 id, const VEC4 *pos)
{
    FUNCTION_MARKER(0x80050584, "SCUS_942.40");
    PARTICLE_EFFECT *effect;
    PARTICLE *particle;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    uint32 y;
    uint32 z;
    sint32 idx;
    effect = ParticleFindGroup((sint16)((uint16)id | 0x4000u));
    if (!effect)
        return 1;
    idx = effect->head;
    if (effect == particle_system.fire_effect)
    {
        y = pos->u[1];
        z = pos->u[2];
        particle_fire_position.v[0] = pos->u[0];
        particle_fire_position.v[1] = y;
        particle_fire_position.v[2] = z;
        particle_fire_position.v[3] = pos->u[3];
    }
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        particle->position.u[0] += (uint32)((sint32)(pos->u[0] - effect->position.v[0]) >> 2);
        particle->position.u[1] += (uint32)((sint32)(pos->u[1] - effect->position.v[1]) >> 2);
        idx = particle->next;
        particle->position.u[2] += (uint32)((sint32)(pos->u[2] - effect->position.v[2]) >> 2);
    }
    objects = level_object_table();
    actor = level_object_from(objects, ((uint16)id) & 0xFFF)->actor;
    anim = actor->animation;
    if (anim)
        effect->depth_bias = ((uint8)(animation_render_depth(anim) + 15u));
    effect->position.v[0] = (sint16)((uint16)pos->u[0]);
    effect->position.v[1] = (sint16)((uint16)pos->u[1]);
    effect->position.v[2] = (sint16)((uint16)pos->u[2]);
    return 0;
}

sint32 ParticleInitEmitterMask(const VEC3 *pos, const VEC4 *bounds)
{
    FUNCTION_MARKER(0x8004C38C, "SCUS_942.40");
    uint32 y, z, w;
    sint32 half_z, height, depth;
    particle_emitter.position_mode = 1;
    y = bounds->u[1];
    z = bounds->u[2];
    w = bounds->u[3];
    particle_emitter.extent.u[0] = bounds->u[0];
    particle_emitter.extent.u[1] = y;
    particle_emitter.extent.u[2] = z;
    particle_emitter.extent.u[3] = w;
    height = particle_emitter.extent.u[1];
    particle_emitter.origin.u[0] = pos->u[0] - (((sint32)particle_emitter.extent.u[0]) >> 1);
    depth = particle_emitter.extent.u[2];
    particle_emitter.origin.u[1] = pos->u[1] - (height >> 1);
    half_z = depth >> 1;
    particle_emitter.origin.u[2] = pos->u[2] - half_z;
    return half_z;
}

static sint32 ParticleInitNegativeDirection(const VEC3 *vel, sint32 spread, sint32 shift)
{
    FUNCTION_MARKER(0x8004C758, "SCUS_942.40");
    uint32 half = spread >> 1;
    uint32 z;
    uint32 vz;
    particle_emitter.velocity.u[0] = 0u - vel->v[0] - half;
    particle_emitter.velocity.u[1] = 0u - vel->v[1] - half;
    z = vel->v[2];
    particle_emitter.velocity_mask = spread >> 8;
    particle_emitter.velocity_shift = shift;
    vz = 0 - z - half;
    particle_emitter.velocity.u[2] = vz;
    return (sint32)vz;
}

static sint32 ParticleInitEmitterXZPlane(const VEC4 *p0, const VEC4 *p1, const VEC4 *extent)
{
    FUNCTION_MARKER(0x8004C414, "SCUS_942.40");
    uint32 dx, dz, height, y, z;
    VEC3 mid;
    VEC4 bounds;
    dx = p1->u[0] - p0->u[0];
    dz = p1->u[2] - p0->u[2];
    if (!dx)
    {
        bounds.u[0] = 0;
        bounds.u[1] = extent->u[1];
        bounds.u[2] = extent->u[2];
        mid.u[0] = p0->u[0];
        mid.u[1] = (sint32)(p0->u[1] + p1->u[1]) >> 1;
        mid.u[2] = (sint32)(p0->u[2] + p1->u[2]) >> 1;
        bounds.u[3] = 0;
        return ParticleInitEmitterMask(&mid, &bounds);
    }
    if (!dz)
    {
        bounds.u[0] = extent->u[0];
        bounds.u[1] = extent->u[1];
        bounds.u[2] = 0;
        mid.u[0] = (sint32)(p0->u[0] + p1->u[0]) >> 1;
        mid.u[1] = (sint32)(p0->u[1] + p1->u[1]) >> 1;
        mid.u[2] = p0->u[2];
        bounds.u[3] = 0;
        return ParticleInitEmitterMask(&mid, &bounds);
    }
    if (dx == 0xFFFFFFFF && dz << 8 == 0x80000000)
        arithmetic_fault(0x8004C414, 0x8004C534);
    particle_emitter.position_mode = 3;
    y = p0->u[1];
    z = p0->u[2];
    particle_emitter.origin.u[0] = p0->u[0];
    particle_emitter.origin.u[1] = y;
    particle_emitter.origin.u[2] = z;
    particle_emitter.origin.u[3] = p0->u[3];
    y = p1->u[1];
    z = p1->u[2];
    particle_emitter.end.u[0] = p1->u[0];
    particle_emitter.end.u[1] = y;
    particle_emitter.end.u[2] = z;
    particle_emitter.end.u[3] = p1->u[3];
    particle_emitter.extent.u[0] = 127;
    height = extent->u[1];
    particle_emitter.extent.u[1] = height;
    particle_emitter.segment_slope = (sint32)(dz << 8) / (sint32)dx;
    return (sint32)height;
}

PARTICLE_EFFECT *ParticleHitGobj(sint32 source_id, sint32 id, const VEC3 *point, const VEC3 *dir)
{
    FUNCTION_MARKER(0x8004EC5C, "SCUS_942.40");
    GAME_OBJECT *actor = NULL;
    FRAME *frame;
    VEC4 vel;
    VEC4 pos;
    uint32 view_flags = 0;
    PARTICLE_EFFECT *impact, *damage_effect;
    uint32 view_dot, count, axis;
    VEC3 n;
    sint32 depth_bias = -16, hit_damage;
    uint16 floor_y;
    if (id >= 0)
        actor = level_object_at(id)->actor;
    if (player_aim.mode && (uint32)id == player_actor_index)
        return 0;
    if (actor)
        depth_bias = (sint16)animation_render_depth(actor->animation);
    n.v[0] = dir->u[0];
    n.v[1] = dir->u[1];
    n.v[2] = dir->u[2];
    GTEMath_VectorNormal(&n, &n);
    for (axis = 0; axis < 3; ++axis)
    {
        pos.u[axis] = point->u[axis] + (n.v[axis] >> 10);
        vel.u[axis] = n.v[axis];
    }
    pos.u[3] = 0;
    ParticleInitEmitterPoint(&pos);
    SetXACallbackFunction(1365, 0, 255);
    ParticleInitLifeColorFade(15, 200);
    if ((uint32)id == player_actor_index)
    {
        view_dot = n.v[0] * (uint32)game_camera.view->frame->world.m[0][2];
        frame = game_camera.view->frame;
        (void)frame->world.m[1][2];
        view_dot += n.v[2] * (uint32)game_camera.view->frame->world.m[2][2];
        view_flags = 8;
        depth_bias += (sint32)view_dot <= 0 ? -20 : 50;
    }
    ParticleInitDirection(&vel.xyz, 8191, 1);
    particle_emitter.flags = view_flags | (actor ? 0x10430 : 0x430);
    impact = ParticlePoolAllocate(20, 0);
    if (!impact)
        return impact;
    impact->scale = (uint8)8;
    impact->acceleration = (sint16)0xFC00u;
    floor_y = particle_system.floor_height;
    impact->update = 7;
    impact->geometry = 3;
    impact->parameter = (sint16)floor_y;
    ParticleStart(impact, 20);
    if (source_id < 0 || !actor)
        return impact;
    if ((uint32)id != player_actor_index)
    {
        impact->phase = (uint16)id;
        hit_damage = (sint16)actor->parameters->damage;
        impact->depth_bias = (uint8)depth_bias;
        if (hit_damage < 51 && hit_damage < (sint16)actor->parameters->health)
            return impact;
        if (particle_system.floor_height >= (sint32)pos.u[1])
            return impact;
        ParticleInitLifeColor(12, 200);
        particle_emitter.flags = 0x10490;
        ParticleInitDirection(&vel.xyz, 32767, 0);
        damage_effect = ParticlePoolAllocate(8, 0);
        if (!damage_effect)
            return impact;
        count = 8;
        damage_effect->scale = (uint8)3;
        floor_y = particle_system.floor_height;
        damage_effect->acceleration = (sint16)0xEB75u;
        damage_effect->update = 7;
        damage_effect->geometry = 3;
        damage_effect->parameter = (sint16)floor_y;
    }
    else
    {
        impact->phase = (uint16)id;
        impact->depth_bias = (uint8)depth_bias;
        if (!(actor->character_animation->flags[0] & 2))
            return impact;
        ParticleInitEmitterPoint(&pos);
        SetXACallbackFunction(1365, 0, 255);
        ParticleInitLifeColorFade(8, 128);
        particle_emitter.flags = 0x20228;
        ParticleInitDirection(&vel.xyz, 511, 0);
        damage_effect = ParticlePoolAllocate(6, 0);
        if (!damage_effect)
            return impact;
        count = 6;
        damage_effect->scale = (uint8)6;
        damage_effect->acceleration = (sint16)0xFFF0u;
        damage_effect->parameter = (sint16)0;
        damage_effect->update = 9;
        damage_effect->geometry = 0;
    }
    ParticleStart(damage_effect, count);
    damage_effect->depth_bias = (uint8)depth_bias;
    damage_effect->phase = (uint16)id;
    return impact;
}

PARTICLE_EFFECT *ParticleHitChopper(sint32 unused, const VEC4 *pos, const VEC3 *vel)
{
    FUNCTION_MARKER(0x80051104, "SCUS_942.40");
    PARTICLE_EFFECT *effect;
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColorFade(20, 0x50B4FF);
    particle_emitter.flags = 48;
    ParticleInitNegativeDirection(vel, 0x7FFF, 3);
    effect = ParticlePoolAllocate(20, 0);
    if (effect)
    {
        effect->scale = (uint8)3;
        effect->acceleration = (sint16)0xF000u;
        effect->update = 7;
        effect->parameter = (sint16)0;
        effect->geometry = 3;
        ParticleStart(effect, 20);
    }
    return effect;
}

PARTICLE_EFFECT *ParticleWood(sint32 unused, const VEC4 *pos, const VEC3 *dir, sint32 colour)
{
    FUNCTION_MARKER(0x80051530, "SCUS_942.40");
    VEC3 n;
    PARTICLE_EFFECT *effect;
    uint32 spread_jitter, capacity, spawn_count;
    ParticleInitEmitterPoint(pos);
    n.v[0] = dir->u[0];
    n.v[1] = dir->u[1];
    n.v[2] = dir->u[2];
    GTEMath_VectorNormal(&n, &n);
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColorFade(5, colour);
    particle_emitter.flags = 32;
    ParticleInitNegativeDirection(&n, 0x7FFF, 0);
    effect = ParticlePoolAllocate(8, 0);
    if (!effect)
        return 0;
    effect->update = 7;
    effect->scale = (uint8)3;
    effect->parameter = (sint16)0;
    effect->acceleration = (sint16)0;
    effect->geometry = 3;
    ParticleStart(effect, 8);
    SetXACallbackFunction(0x555, 0, 255);
    ParticleInitLifeColorFade(10, colour);
    spread_jitter = (randPSX() & 3u) << 16;
    ParticleInitNegativeDirection(&n, (sint32)(spread_jitter | 0xFFF), 0);
    capacity = (randPSX() & 3) + 1;
    effect = ParticlePoolAllocate((sint32)capacity, 0);
    if (!effect)
        return 0;
    effect->scale = (uint8)10;
    effect->acceleration = (sint16)0xD6EAu;
    effect->parameter = (sint16)0;
    effect->update = 9;
    effect->geometry = 0;
    spawn_count = (randPSX() & 3) + 1;
    ParticleStart(effect, (sint32)spawn_count);
    effect->size_limit = (uint8)3;
    return effect;
}

PARTICLE_EFFECT *ParticleHitFlakJacket(sint32 source_id, sint32 id, const VEC3 *pos, const VEC3 *dir)
{
    FUNCTION_MARKER(0x8004F048, "SCUS_942.40");
    GAME_OBJECT *actor = NULL;
    FRAME *frame;
    VEC4 vel;
    VEC4 origin;
    uint32 view_flags = 0;
    VEC3 n;
    uint32 idx;
    uint32 view_dot;
    PARTICLE_EFFECT *sparks, *smoke;
    sint32 depth_bias = 0;
    if (id >= 0)
        actor = level_object_at(id)->actor;
    if (player_aim.mode && (uint32)id == player_actor_index)
        return 0;
    for (idx = 0; idx < 3; ++idx)
    {
        n.v[idx] = dir->u[idx];
    }
    GTEMath_VectorNormal(&n, &n);
    for (idx = 0; idx < 3; ++idx)
    {
        vel.u[idx] = n.v[idx];
    }
    origin.u[0] = pos->u[0] + (n.v[0] >> 10);
    origin.u[1] = pos->u[1] + (n.v[1] >> 10);
    origin.u[2] = pos->u[2] + (n.v[2] >> 10);
    origin.u[3] = 0;
    ParticleInitEmitterPoint(&origin);
    SetXACallbackFunction(1365, 0, 255);
    ParticleInitLifeColorFade(8, 0x406080);
    if (actor)
        depth_bias = (sint16)animation_render_depth(actor->animation);
    if ((uint32)id == player_actor_index)
    {
        view_dot = n.v[0] * (uint32)game_camera.view->frame->world.m[0][2];
        frame = game_camera.view->frame;
        (void)frame->world.m[1][2];
        view_dot += n.v[2] * (uint32)game_camera.view->frame->world.m[2][2];
        view_flags = 8;
        depth_bias += (sint32)view_dot <= 0 ? -20 : 50;
    }
    particle_emitter.flags = view_flags | (actor ? 0x10420 : 0x420);
    ParticleInitDirection(&vel.xyz, 8191, 2);
    sparks = ParticlePoolAllocate(8, 0);
    if (!sparks)
        return 0;
    sparks->scale = (uint8)5;
    sparks->acceleration = (sint16)0xFFC0u;
    sparks->update = 7;
    sparks->parameter = (sint16)0;
    sparks->geometry = 3;
    ParticleStart(sparks, 8);
    sparks->phase = (uint16)id;
    sparks->size_limit = (uint8)3;
    sparks->depth_bias = (uint8)depth_bias;
    if (source_id < 0)
        return sparks;
    /* sf-flak-effect-required-cas repair */
    XASSERT(actor && actor->character_animation);
    if (!actor || !actor->character_animation)
    {
        DEBUG_OUTPUT(fputs("ParticleHitFlakJacket: required actor/CAS unavailable\n", stderr));
        abort();
    }
    if (!(actor->character_animation->flags[0] & 2))
        return sparks;
    ParticleInitEmitterPoint(&origin);
    SetXACallbackFunction(1365, 0, 255);
    ParticleInitLifeColorFade(5, 0x808080);
    particle_emitter.flags = view_flags | (actor ? 0x20220 : 0x220);
    ParticleInitDirection(&vel.xyz, 511, 0);
    smoke = ParticlePoolAllocate(6, 0);
    if (smoke)
    {
        smoke->scale = (uint8)6;
        smoke->acceleration = (sint16)0xFFF0u;
        smoke->parameter = (sint16)0;
        smoke->update = 9;
        smoke->geometry = 0;
        ParticleStart(smoke, 6);
        smoke->depth_bias = (uint8)depth_bias;
        smoke->phase = (uint16)id;
    }
    return sparks;
}

PARTICLE_EFFECT *ParticleHitWall(sint32 unused, const VEC4 *pos, const VEC3 *dir, sint32 colour)
{
    FUNCTION_MARKER(0x80050D1C, "SCUS_942.40");
    VEC3 n;
    PARTICLE_EFFECT *effect;
    n.v[0] = dir->v[0];
    n.v[1] = dir->v[1];
    n.v[2] = dir->v[2];
    GTEMath_VectorNormal(&n, &n);
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColorFade((sint32)(game_update_clock & 1 | 4), colour);
    particle_emitter.flags = 32;
    ParticleInitNegativeDirection(&n, 0x7FFF, 0);
    effect = ParticlePoolAllocate(8, 0);
    if (effect)
    {
        effect->scale = (uint8)3;
        effect->update = 7;
        effect->parameter = (sint16)0;
        effect->acceleration = (sint16)0;
        effect->geometry = 3;
        ParticleStart(effect, 8);
    }
    return effect;
}

uint32 ParticleFuse(const VEC4 *pos)
{
    FUNCTION_MARKER(0x80050DD4, "SCUS_942.40");
    VEC4 vel;
    VEC4 bounds;
    uint32 axis, intensity;
    PARTICLE_EFFECT *effect;
    for (axis = 0; axis < 4; ++axis)
    {
        vel.u[axis] = particle_default_dir.u[axis];
    }
    for (axis = 0; axis < 4; ++axis)
    {
        bounds.u[axis] = particle_default_extent.u[axis];
    }
    ParticleInitEmitterMask((pos ? &pos->xyz : NULL), &bounds);
    intensity = (randPSX() & 63) + 100;
    ParticleInitLifeColorFade(3, (intensity << 16) + (intensity << 8) | intensity);
    particle_emitter.flags = 0x430;
    ParticleInitDirection(&vel.xyz, 511, 0);
    effect = ParticlePoolAllocate(4, 0);
    if (!effect)
        return 0;
    effect->scale = (uint8)8;
    effect->parameter = (sint16)0;
    effect->acceleration = (sint16)0;
    effect->update = 9;
    effect->geometry = 0;
    ParticleStart(effect, 4);
    effect->size_limit = (uint8)3;
    return 3;
}

PARTICLE_EFFECT *ParticleHitSnow(sint32 id, const VEC4 *pos)
{
    FUNCTION_MARKER(0x80050ED8, "SCUS_942.40");
    VEC4 bounds;
    VEC4 vel;
    uint32 axis;
    uint32 def_idx, height;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    PARTICLE_EFFECT *effect;
    sint32 class3 = 0, count, mode;
    for (axis = 0; axis < 4; ++axis)
    {
        bounds.u[axis] = particle_default_extent.u[axis];
    }
    for (axis = 0; axis < 4; ++axis)
    {
        vel.u[axis] = particle_default_velocity.u[axis];
    }
    if (id != 666)
    {
        desc = level_object_at(id);
        def_idx = desc->definition_index;
        class3 = ((sint16)(uint16)level_definition_read(def_idx).classification) == 3;
    }
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColor(16, 0xA08282);
    particle_emitter.flags = 0x692;
    mode = class3 + 3;
    ParticleInitDirection(&vel.xyz, 0x1FFF, mode);
    count = class3 * 8 + 8;
    effect = ParticlePoolAllocate(count, 0);
    if (effect)
    {
        effect->scale = (uint8)3;
        height = pos->u[1];
        effect->acceleration = (sint16)0xF000u;
        effect->update = 7;
        effect->geometry = 3;
        effect->parameter = (sint16)(height - 32);
        ParticleStart(effect, count);
    }
    ParticleInitEmitterMask((pos ? &pos->xyz : NULL), &bounds);
    particle_emitter.flags = 0x630;
    ParticleInitDirection(&vel.xyz, 0x1FFF, mode);
    ParticleInitLifeColorFade(4, 0xFFFFFF);
    effect = ParticlePoolAllocate(count, 0);
    if (effect)
    {
        effect->scale = (uint8)3;
        effect->update = 7;
        effect->parameter = (sint16)0;
        effect->acceleration = (sint16)0;
        effect->geometry = 3;
        ParticleStart(effect, count);
    }
    return effect;
}

void ParticleSparkShowerTime(const VEC3 *pos, sint32 size, sint32 colour, sint32 count)
{
    FUNCTION_MARKER(0x800513AC, "SCUS_942.40");
    sint32 idx;
    PARTICLE_EFFECT *effect;
    for (idx = 0; idx < count; ++idx)
    {
        effect = ParticleSparkShower(pos, size, colour);
        if (effect)
            effect->delay = (uint8)idx;
    }
}

PARTICLE_EFFECT *ParticleSparkSphere(const VEC4 *pos, sint32 colour)
{
    FUNCTION_MARKER(0x80051430, "SCUS_942.40");
    VEC4 vel;
    uint32 axis, spread_jitter, capacity, spawn_count, floor_y;
    PARTICLE_EFFECT *effect;
    for (axis = 0; axis < 4; ++axis)
    {
        vel.u[axis] = particle_default_dir.u[axis];
    }
    particle_emitter.flags = 0x4090;
    ParticleInitEmitterPoint(pos);
    SetXACallbackFunction(0x555, 0, 255);
    ParticleInitLifeColorFade(40, colour);
    spread_jitter = (randPSX() & 3u) << 15;
    ParticleInitDirection(&vel.xyz, (sint32)(spread_jitter | 0x7FFF), 0);
    capacity = (randPSX() & 15) + 4;
    effect = ParticlePoolAllocate((sint32)capacity, 0);
    if (!effect)
        return 0;
    effect->scale = (uint8)8;
    floor_y = (uint16)particle_system.floor_height;
    effect->acceleration = (sint16)0xEB75u;
    effect->update = 9;
    effect->geometry = 0;
    effect->parameter = (sint16)floor_y;
    spawn_count = (randPSX() & 15) + 4;
    ParticleStart(effect, (sint32)spawn_count);
    effect->size_limit = (uint8)3;
    return effect;
}

PARTICLE_EFFECT *ParticleSparkFence(const VEC4 *pos)
{
    FUNCTION_MARKER(0x80051684, "SCUS_942.40");
    ACTOR_MOVEMENT *motion;
    VEC4 player_pos;
    uint32 axis;
    PARTICLE_EFFECT *effect;
    VEC3 dir;
    sint32 depth_bias;
    depth_bias = animation_render_depth(player_actor->animation);
    motion = player_actor->movement;
    for (axis = 0; axis < 4; ++axis)
    {
        player_pos.u[axis] = motion->translation.cur[0].u[axis];
    }
    player_pos.u[1] = pos->u[1];
    dir.v[0] = player_pos.u[0] - pos->u[0];
    depth_bias = (sint16)depth_bias + 28;
    dir.v[1] = player_pos.u[1] - pos->u[1];
    dir.v[2] = player_pos.u[2] - pos->u[2];
    GTEMath_VectorNormal(&dir, &dir);
    effect = ParticleHitWall(-1, pos, &dir, 0xFFC8C8);
    if (effect)
        effect->depth_bias = (uint8)depth_bias;
    return effect;
}

PARTICLE_EFFECT *ParticleSparkShower(const VEC3 *pos, sint32 size, sint32 colour)
{
    FUNCTION_MARKER(0x8005123C, "SCUS_942.40");
    VEC4 vel;
    VEC4 extent;
    uint32 query_y, spread_roll, count_roll;
    PARTICLE_EFFECT *effect;
    uint32 floor_y;
    vel.u[0] = particle_default_velocity.u[0];
    vel.u[1] = particle_default_velocity.u[1];
    vel.u[2] = particle_default_velocity.u[2];
    vel.u[3] = particle_default_velocity.u[3];
    extent.u[0] = size - 1u;
    extent.u[1] = extent.u[0];
    extent.u[2] = extent.u[0];
    if (((sint16)particle_system.particle_count) + 16 >= 120)
        return 0;
    if (((sint16)level_metadata.selected_level) == 8)
        query_y = pos->u[1] - 96;
    else
        query_y = pos->u[1];
    floor_y = ParticleFindFloor((sint32)query_y);
    extent.u[3] = 0;
    ParticleInitEmitterMask(pos, &extent);
    ParticleInitLifeColorFade((randPSX() & 31) + 4, colour);
    particle_emitter.flags = 1104;
    spread_roll = randPSX();
    ParticleInitDirection(&vel.xyz, (spread_roll & 3) << 15 | 32767, 0);
    count_roll = randPSX();
    effect = ParticlePoolAllocate((count_roll & 7) + 1, 0);
    if (effect)
    {
        effect->scale = (uint8)2;
        effect->acceleration = (sint16)0xD6EAu;
        effect->update = 7;
        effect->parameter = (sint16)floor_y;
        effect->geometry = 3;
        ParticleStart(effect, (randPSX() & 7) + 1);
        effect->depth_bias = (uint8)236;
    }
    return effect;
}

static PARTICLE_EFFECT *ParticleHitWallChopper(sint32 id, const VEC4 *pos)
{
    FUNCTION_MARKER(0x800510E4, "SCUS_942.40");
    return ParticleHitSnow(id, pos);
}

static sint32 glass_grid_classification(sint32 id)
{
    uint32 def_idx = level_object_at(id)->definition_index;
    return ((sint16)(uint16)level_definition_read(def_idx).classification);
}

PARTICLE_EFFECT *ParticleGlassPaneWall(sint32 source_id, GAME_OBJECT *actor, const VEC4 *p0, const VEC4 *p1, const VEC3 *fallback)
{
    FUNCTION_MARKER(0x80052480, "SCUS_942.40");
    PARTICLE *particle, *peer;
    VEC4 vel;
    VEC4 extent, relative;
    VEC3 midpoint, pos, delta;
    uint16 texture[6];
    ANIMATION_MASTER *master;
    GAME_OBJECT *source_actor;
    uint32 texture_flags = 0, depth_bias = 0, dx, dy, dz;
    PARTICLE_EFFECT *shards, *cloud;
    uint32 idx, count, kind, tpage;
    uint32 y1, y0;
    sint32 id, floor_y, y_steps, edge_steps, step_x, step_y, step_z;
    sint32 particle_idx, next_idx, spin_jitter, fragment_scale, wobble;
    vel.u[0] = particle_default_dir.u[0];
    vel.u[1] = particle_default_dir.u[1];
    vel.u[2] = particle_default_dir.u[2];
    vel.u[3] = particle_default_dir.u[3];
    id = actor->identity;
    if (actor)
    {
        master = actor->animation->master;
        if (master->flags & 0x4000000 && !animation_tex_metrics(master->res, texture))
        {
            texture_flags = 0x8000;
            particle_system.glass_texture.texture_y = (sint16)texture[1];
            particle_system.glass_texture.texture_x = (sint16)texture[0];
            particle_system.glass_texture.scale_x = (sint16)(texture[2] - 1u);
            particle_system.glass_texture.scale_y = (sint16)(texture[3] - 1u);
            tpage = GetTPage(1, 1, (sint16)texture[0], (sint16)texture[1]);
            particle_system.glass_texture.tpage = (uint16)tpage;
            particle_system.glass_texture.clut = (uint16)((uint32)texture[5] << 6 | texture[4] >> 4 & 63);
        }
    }
    y1 = p1->u[1];
    y0 = p0->u[1];
    dx = p1->u[0] - p0->u[0];
    if ((sint32)dx < 0)
        dx = 0 - dx;
    dy = y1 - y0;
    if (id == 666 || glass_grid_classification(id) != 49)
    {
        floor_y = ((sint32)dy <= 0 ? p1->u[1] : p0->u[1]);
        if ((uint32)source_id == player_actor_index && particle_system.floor_height < (sint32)(floor_y - 32u))
            depth_bias = 16;
        floor_y = ParticleFindFloor(floor_y);
    }
    else
        floor_y = ((sint32)dy <= 0 ? y1 : y0);
    dz = p1->u[2] - p0->u[2];
    if ((sint32)dz < 0)
        dz = 0 - dz;
    extent.u[0] = bound((sint32)dx);
    extent.u[1] = bound((sint32)dy);
    extent.u[2] = bound((sint32)dz);
    midpoint.u[0] = (sint32)(p0->u[0] + p1->u[0]) >> 1;
    midpoint.u[1] = (sint32)(p0->u[1] + p1->u[1]) >> 1;
    midpoint.u[2] = (sint32)(p0->u[2] + p1->u[2]) >> 1;
    extent.u[3] = 0;
    if (source_id < 0)
    {
        for (idx = 0; idx < 3; ++idx)
        {
            relative.u[idx] = fallback->u[idx];
        }
    }
    else
    {
        source_actor = level_object_at(source_id)->actor;
        pos.u[0] = source_actor->animation->frame->world.t[0];
        pos.u[1] = source_actor->animation->frame->world.t[1];
        pos.u[2] = source_actor->animation->frame->world.t[2];
        pos.u[1] = 0 - pos.u[1];
        relative.u[0] = pos.u[0] - midpoint.u[0];
        relative.u[1] = pos.u[1] - midpoint.u[1];
        relative.u[2] = pos.u[2] - midpoint.u[2];
    }
    kind = (sint32)dz < (sint32)dx ? 3 : 6;
    if (id == 666 || glass_grid_classification(id) != 49)
    {
        if (kind == 3)
            vel.u[2] = (sint32)relative.u[2] > 0 ? (uint32)-16384 : 16384;
        else
            vel.u[0] = (sint32)relative.u[0] > 0 ? (uint32)-16384 : 16384;
    }
    if (texture_flags)
    {
        uint32 x = p0->u[kind == 3 ? 0 : 2];
        uint32 y = p0->u[1];
        particle_system.glass_texture.span_x = (sint16)(kind == 3 ? dx : dz);
        particle_system.glass_texture.span_y = (sint16)dy;
        particle_system.glass_texture.origin_x = (sint16)x;
        particle_system.glass_texture.origin_y = (sint16)y;
    }
    y_steps = (randPSX() & 1) + 2;
    edge_steps = y_steps - (randPSX() & 1);
    if (edge_steps < 2)
        edge_steps = 1;
    ParticleInitEmitterXZPlane(p0, p1, &extent);
    SetXACallbackFunction(1365, 0, 0);
    ParticleInitLifeColor(1, texture_flags ? 0x3F3F3F : 0xEF9F9F);
    particle_emitter.flags = texture_flags | 0x202;
    ParticleInitDirection(&vel.xyz, 511, 0);
    count = 2 * (y_steps + (uint32)edge_steps);
    shards = ParticlePoolAllocate(count, 0);
    if (shards)
    {
        shards->scale = (uint8)16;
        shards->acceleration = (sint16)0xD6EAu;
        shards->update = 3;
        shards->parameter = (sint16)floor_y;
        shards->geometry = 1;
        ParticleStart(shards, count);
        shards->depth_bias = (uint8)depth_bias;
    }
    if (((sint16)particle_system.particle_count) + 12 < 120)
    {
        ParticleInitEmitterMask(&midpoint, &extent);
        SetXACallbackFunction(512, 3, 31);
        particle_emitter.flags = 642;
        ParticleInitDirection(&vel.xyz, 0, 0);
        cloud = ParticlePoolAllocate(6, 0);
        if (cloud)
        {
            cloud->acceleration = (sint16)0xD66Au;
            cloud->parameter = (sint16)floor_y;
            cloud->update = 9;
            cloud->geometry = 0;
            cloud->scale = (uint8)((sint32)extent.u[1] >> 3);
            ParticleStart(cloud, 6);
            cloud->depth_bias = (uint8)depth_bias;
        }
        cloud = ParticlePoolAllocate(6, 0);
        if (cloud)
        {
            cloud->acceleration = (sint16)0xD7EAu;
            cloud->parameter = (sint16)floor_y;
            cloud->update = 9;
            cloud->geometry = 0;
            cloud->scale = (uint8)((sint32)extent.u[1] >> 3);
            ParticleStart(cloud, 6);
            cloud->depth_bias = (uint8)depth_bias;
        }
    }
    if (!shards)
        return 0;
    particle_idx = shards->head;
    if (particle_idx < 0)
        return shards;
    shards->visible = (uint8)kind;
    spin_jitter = (randPSX() & 63) - 31;
    step_y = (sint32)(p1->u[1] - p0->u[1]) / y_steps;
    pos.u[1] = p0->u[1];
    for (idx = 0; (sint32)idx < y_steps; ++idx)
    {
        particle = &particle_system.particles[particle_idx];
        fragment_scale = (randPSX() & 7) + 7;
        pos.u[0] = p0->u[0];
        pos.u[2] = p0->u[2];
        delta.u[0] = 0;
        delta.u[2] = 0;
        delta.u[1] = (sint32)((uint32)fragment_scale * (uint32)step_y) >> 4;
        ParticleBuildGlass(particle, &pos, &delta, &midpoint, kind, texture_flags);
        particle->velocity.u[1] = (uint32)((randPSX() & 15) + 1) << 11;
        wobble = spin_jitter >> (fragment_scale & 1);
        particle->step = (uint16)wobble;
        next_idx = particle->next;
        if (next_idx < 0)
            return shards;
        pos.u[0] = p1->u[0];
        pos.u[2] = p1->u[2];
        peer = &particle_system.particles[next_idx];
        ParticleBuildGlass(peer, &pos, &delta, &midpoint, kind, texture_flags);
        pos.u[1] += step_y;
        peer->step = (uint16)wobble;
        particle_idx = peer->next;
        if (particle_idx < 0)
            return shards;
    }
    step_x = (sint32)(p1->u[0] - p0->u[0]) / edge_steps;
    step_z = (sint32)(p1->u[2] - p0->u[2]) / edge_steps;
    pos.u[0] = p0->u[0];
    pos.u[2] = p0->u[2];
    for (idx = 0; (sint32)idx < edge_steps; ++idx)
    {
        particle = &particle_system.particles[particle_idx];
        pos.u[1] = p0->u[1];
        fragment_scale = (randPSX() & 7) + 7;
        delta.u[1] = 0;
        delta.u[0] = (sint32)((uint32)fragment_scale * (uint32)step_x) >> 4;
        delta.u[2] = (sint32)((uint32)fragment_scale * (uint32)step_z) >> 4;
        ParticleBuildGlass(particle, &pos, &delta, &midpoint, kind, texture_flags);
        particle->velocity.u[1] = (uint32)((randPSX() & 15) + 1) << 11;
        wobble = spin_jitter >> (fragment_scale & 1);
        particle->step = (uint16)wobble;
        pos.u[1] = p1->u[1];
        next_idx = particle->next;
        if (next_idx < 0)
            return shards;
        peer = &particle_system.particles[next_idx];
        ParticleBuildGlass(peer, &pos, &delta, &midpoint, kind, texture_flags);
        pos.u[0] += step_x;
        pos.u[2] += step_z;
        peer->step = (uint16)wobble;
        particle_idx = peer->next;
        if (particle_idx < 0)
            return shards;
    }
    return shards;
}

PARTICLE_EFFECT *ParticleGlassPaneCeiling(sint32 unused, sint32 id, const VEC3 *p0, const VEC3 *p1)
{
    FUNCTION_MARKER(0x80052EF8, "SCUS_942.40");
    PARTICLE *particle, *peer;
    uint32 path_setting;
    uint8 *path = NULL;
    VEC3 midpoint, pos, delta;
    VEC4 extent;
    uint32 texture_flags = 0, idx, def_idx;
    PARTICLE_EFFECT *shards, *cloud;
    uint32 dx, dy, dz, count;
    sint32 floor_y, x_steps, z_steps, spin_jitter, step_x, step_y, step_z;
    sint32 particle_idx, next_idx, fragment_scale, wobble;
    LevelGetPathInfo(id, &path_setting, &path);
    if (path)
        floor_y = path_track_vertex(path, 1)->vy;
    else
        floor_y = ParticleFindFloor((sint32)p0->u[1]);
    if (id != 666)
    {
        def_idx = level_object_at(id)->definition_index;
        if (((sint16)(uint16)level_definition_read(def_idx).classification) == 86)
        {
            texture_flags = 0x8000;
            floor_y = -444;
        }
    }
    dx = p1->u[0] - p0->u[0];
    if ((sint32)dx < 0)
        dx = 0 - dx;
    dy = p1->u[1] - p0->u[1];
    if ((sint32)dy < 0)
        dy = 0 - dy;
    dz = p1->u[2] - p0->u[2];
    if ((sint32)dz < 0)
        dz = 0 - dz;
    extent.u[0] = bound((sint32)dx);
    extent.u[1] = bound((sint32)dy);
    extent.u[2] = bound((sint32)dz);
    midpoint.u[0] = (sint32)(p0->u[0] + p1->u[0]) >> 1;
    midpoint.u[1] = (sint32)(p0->u[1] + p1->u[1]) >> 1;
    midpoint.u[2] = (sint32)(p0->u[2] + p1->u[2]) >> 1;
    extent.u[3] = 0;
    if (texture_flags)
    {
        uint32 x = p0->u[0];
        uint32 z = p0->u[2];
        particle_system.glass_texture.span_x = (sint16)dx;
        particle_system.glass_texture.span_y = (sint16)dz;
        particle_system.glass_texture.origin_x = (sint16)x;
        particle_system.glass_texture.origin_y = (sint16)z;
    }
    x_steps = (randPSX() & 3) + 1;
    z_steps = (randPSX() & 3) + 1;
    ParticleInitEmitterMask(&midpoint, &extent);
    SetXACallbackFunction(1365, 0, 0);
    ParticleInitLifeColor(1, 0xEF9F9F);
    particle_emitter.flags = texture_flags | 0x202;
    ParticleInitDirection(&particle_default_dir.xyz, 0, 0);
    count = 2 * (x_steps + (uint32)z_steps);
    shards = ParticlePoolAllocate(count, 0);
    if (shards)
    {
        shards->scale = (uint8)16;
        shards->acceleration = (sint16)0xD6EAu;
        shards->update = 3;
        shards->parameter = (sint16)floor_y;
        shards->geometry = 1;
        ParticleStart(shards, count);
    }
    if (((sint16)particle_system.particle_count) + 12 < 120)
    {
        ParticleInitEmitterMask(&midpoint, &extent);
        SetXACallbackFunction(512, 3, 31);
        particle_emitter.flags = 642;
        cloud = ParticlePoolAllocate(6, 0);
        if (cloud)
        {
            cloud->acceleration = (sint16)0xD66Au;
            cloud->parameter = (sint16)floor_y;
            cloud->update = 9;
            cloud->geometry = 0;
            cloud->scale = (uint8)((sint32)extent.u[0] >> 4);
            ParticleStart(cloud, 6);
        }
        cloud = ParticlePoolAllocate(6, 0);
        if (cloud)
        {
            cloud->acceleration = (sint16)0xD7EAu;
            cloud->parameter = (sint16)floor_y;
            cloud->update = 9;
            cloud->geometry = 0;
            cloud->scale = (uint8)((sint32)extent.u[0] >> 3);
            ParticleStart(cloud, 6);
        }
    }
    if (!shards)
        return 0;
    particle_idx = shards->head;
    if (particle_idx < 0)
        return shards;
    shards->visible = (uint8)3;
    spin_jitter = randPSX();
    step_y = (sint32)(p1->u[1] - p0->u[1]) / x_steps;
    pos.u[0] = p0->u[0];
    step_x = (sint32)(p1->u[0] - p0->u[0]) / x_steps;
    pos.u[1] = p0->u[1];
    spin_jitter = (spin_jitter & 63) - 31;
    for (idx = 0; (sint32)idx < x_steps; ++idx)
    {
        particle = &particle_system.particles[particle_idx];
        pos.u[2] = p0->u[2];
        fragment_scale = (randPSX() & 7) + 7;
        delta.u[2] = 0;
        delta.u[0] = (sint32)((uint32)fragment_scale * (uint32)step_x) >> 4;
        delta.u[1] = (sint32)((uint32)fragment_scale * (uint32)step_y) >> 4;
        ParticleBuildGlass(particle, &pos, &delta, &midpoint, 3, texture_flags);
        particle->velocity.u[1] = (uint32)((randPSX() & 15) + 1) << 11;
        wobble = spin_jitter >> (fragment_scale & 1);
        particle->step = (uint16)wobble;
        pos.u[2] = p1->u[2];
        next_idx = particle->next;
        if (next_idx < 0)
            return shards;
        peer = &particle_system.particles[next_idx];
        ParticleBuildGlass(peer, &pos, &delta, &midpoint, 3, texture_flags);
        pos.u[0] += step_x;
        pos.u[1] += step_y;
        peer->velocity.u[1] = (uint32)((randPSX() & 15) + 1) << 11;
        peer->step = (uint16)wobble;
        particle_idx = peer->next;
        if (particle_idx < 0)
            return shards;
    }
    step_y = (sint32)(p1->u[1] - p0->u[1]) / z_steps;
    step_z = (sint32)(p1->u[2] - p0->u[2]) / z_steps;
    pos.u[1] = p0->u[1];
    pos.u[2] = p0->u[2];
    for (idx = 0; (sint32)idx < z_steps; ++idx)
    {
        particle = &particle_system.particles[particle_idx];
        pos.u[0] = p0->u[0];
        fragment_scale = (randPSX() & 7) + 7;
        delta.u[0] = 0;
        delta.u[1] = (sint32)((uint32)fragment_scale * (uint32)step_y) >> 4;
        delta.u[2] = (sint32)((uint32)fragment_scale * (uint32)step_z) >> 4;
        ParticleBuildGlass(particle, &pos, &delta, &midpoint, 6, texture_flags);
        particle->velocity.u[1] = (uint32)((randPSX() & 15) + 1) << 11;
        wobble = spin_jitter >> (fragment_scale & 1);
        particle->step = (uint16)wobble;
        pos.u[0] = p1->u[0];
        next_idx = particle->next;
        if (next_idx < 0)
            return shards;
        peer = &particle_system.particles[next_idx];
        ParticleBuildGlass(peer, &pos, &delta, &midpoint, 6, texture_flags);
        pos.u[1] += step_y;
        pos.u[2] += step_z;
        peer->velocity.u[1] = (uint32)((randPSX() & 15) + 1) << 11;
        peer->step = (uint16)wobble;
        particle_idx = peer->next;
        if (particle_idx < 0)
            return shards;
    }
    return shards;
}

enum
{
    CLASS_EFFECT_COLOR_FIRST = 3,
    CLASS_EFFECT_COLOR_COUNT = 5
};

static const sint32 class_effect_colors[CLASS_EFFECT_COLOR_COUNT] = {
    0x00800000,
    0x00008000,
    0x00800080,
    0x00000080,
    0x00008080,
};

static const VEC4 class_effect_extents[2] = {
    {.u = {7, 63, 7, 0}},
    {.u = {31, 63, 31, 0}},
};

PARTICLE_EFFECT *ParticleGlassPoint(sint32 unused, sint32 id, const VEC4 *pos)
{
    FUNCTION_MARKER(0x80051878, "SCUS_942.40");
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    VEC4 vel;
    VEC4 bounds;
    uint32 axis, def_idx, height, capacity, spawn_count;
    PARTICLE_EFFECT *effect, *sparks;
    sint32 kind = 0, floor_y, colour;
    for (axis = 0; axis < 4; ++axis)
    {
        vel.u[axis] = particle_default_velocity.u[axis];
    }
    desc = level_object_at(id);
    actor = desc->actor;
    if (id != 666)
    {
        def_idx = desc->definition_index;
        kind = ((sint16)(uint16)level_definition_read(def_idx).classification);
    }
    if (id != 666 && kind == 77)
    {
        ParticleInitEmitterPoint(pos);
        SetXACallbackFunction(512, 255, 255);
        ParticleInitLifeColor(12, 0x204080);
        particle_emitter.flags = 0x282;
        ParticleInitDirection(&vel.xyz, 0x7FFF, 2);
        effect = ParticlePoolAllocate(8, 0);
        if (effect)
        {
            effect->scale = (uint8)4;
            height = pos->u[1];
            effect->acceleration = (sint16)0xD6EAu;
            effect->update = 9;
            effect->geometry = 0;
            effect->parameter = (sint16)(height - 16);
            ParticleStart(effect, 8);
        }
        vel.u[1] = 0x2000;
        SetXACallbackFunction(0x555, 0, 255);
        ParticleInitLifeColor(7, 0x6080C0);
        ParticleInitDirection(&vel.xyz, 0xFFF, 1);
        effect = ParticlePoolAllocate(8, 0);
        if (effect)
        {
            effect->scale = (uint8)5;
            height = pos->u[1];
            effect->acceleration = (sint16)0xD6EAu;
            effect->update = 9;
            effect->geometry = 0;
            effect->parameter = (sint16)(height - 16);
            ParticleStart(effect, 8);
            effect->size_limit = (uint8)3;
        }
        return effect;
    }
    if (id != 666 && kind == 85)
    {
        for (axis = 0; axis < 4; ++axis)
        {
            bounds.u[axis] = class_effect_extents[0].u[axis];
        }
        vel.u[1] = 0x4000;
        ParticleInitEmitterMask((pos ? &pos->xyz : NULL), &bounds);
        SetXACallbackFunction(0x555, 255, 255);
        ParticleInitLifeColor(10, 0x102040);
        particle_emitter.flags = 0x80;
        floor_y = pos->u[1] - 64;
        if (particle_system.floor_height < floor_y)
            floor_y = particle_system.floor_height;
        ParticleInitDirection(&vel.xyz, 0x7FFF, 1);
        effect = ParticlePoolAllocate(20, 0);
        if (effect)
        {
            effect->scale = (uint8)5;
            effect->acceleration = (sint16)0xD6EAu;
            effect->parameter = (sint16)((uint32)floor_y);
            effect->update = 9;
            effect->geometry = 0;
            ParticleStart(effect, 20);
            effect->depth_bias = (uint8)0xF6;
        }
        ParticleInitLifeColor(10, 0xA152A);
        effect = ParticlePoolAllocate(20, 0);
        if (effect)
        {
            effect->scale = (uint8)5;
            effect->acceleration = (sint16)0xD6EAu;
            effect->parameter = (sint16)((uint32)floor_y);
            effect->update = 9;
            effect->geometry = 0;
            ParticleStart(effect, 20);
            effect->size_limit = (uint8)3;
            effect->depth_bias = (uint8)0xF6;
        }
        return effect;
    }
    if (id != 666 && kind == 114)
    {
        for (axis = 0; axis < 4; ++axis)
        {
            bounds.u[axis] = class_effect_extents[1].u[axis];
        }
        def_idx = level_object_at(id)->definition_index;
        XASSERT(def_idx >= CLASS_EFFECT_COLOR_FIRST && def_idx < CLASS_EFFECT_COLOR_FIRST + CLASS_EFFECT_COLOR_COUNT);
        if (def_idx < CLASS_EFFECT_COLOR_FIRST || def_idx >= CLASS_EFFECT_COLOR_FIRST + CLASS_EFFECT_COLOR_COUNT)
        {
            DEBUG_OUTPUT(fputs("ParticleGlassPoint: class114 definition outside admitted color table\n", stderr));
            abort();
        }
        colour = class_effect_colors[def_idx - CLASS_EFFECT_COLOR_FIRST];
        ParticleInitEmitterMask((pos ? &pos->xyz : NULL), &bounds);
        SetXACallbackFunction(0x555, 0, 255);
        ParticleInitLifeColorFade(4, colour);
        particle_emitter.flags = 48;
        ParticleInitDirection(&vel.xyz, 0xFFFF, 2);
        effect = ParticlePoolAllocate(20, 0);
        if (effect)
        {
            effect->scale = (uint8)8;
            effect->acceleration = (sint16)0xEB75u;
            effect->parameter = (sint16)0;
            effect->update = 9;
            effect->geometry = 0;
            ParticleStart(effect, 20);
            effect->size_limit = (uint8)2;
        }
        ParticleInitLifeColorFade(4, (sint32)((uint32)colour + (uint32)(colour >> 1)));
        particle_emitter.flags = 32;
        effect = ParticlePoolAllocate(20, 0);
        if (effect)
        {
            effect->scale = (uint8)8;
            effect->acceleration = (sint16)0xF24Eu;
            effect->parameter = (sint16)0;
            effect->update = 9;
            effect->geometry = 0;
            ParticleStart(effect, 20);
            effect->size_limit = (uint8)1;
        }
        return effect;
    }
    ParticleInitEmitterPoint(pos);
    floor_y = ParticleFindFloor((sint32)pos->u[1]);
    SetXACallbackFunction(512, 255, 255);
    ParticleInitLifeColor(12, 0xEF9F9F);
    particle_emitter.flags = 0x202;
    ParticleInitDirection(&vel.xyz, 0x7FFF, 0);
    effect = ParticlePoolAllocate(16, 0);
    if (effect)
    {
        effect->scale = (uint8)8;
        effect->acceleration = (sint16)0xD6EAu;
        effect->parameter = (sint16)((uint32)floor_y);
        effect->update = 3;
        effect->geometry = 0;
        ParticleStart(effect, 16);
    }
    if (actor->flags[0] & 2)
    {
        SetXACallbackFunction(0x555, 0, 255);
        ParticleInitLifeColorFade(8, 0xFFFF);
        particle_emitter.flags = 2;
        ParticleInitDirection(&vel.xyz, 0xFFFF, 1);
        capacity = (randPSX() & 15) + 15;
        sparks = ParticlePoolAllocate((sint32)capacity, 0);
        if (sparks)
        {
            sparks->scale = (uint8)3;
            sparks->acceleration = (sint16)0xEB75u;
            sparks->parameter = (sint16)((uint32)floor_y);
            sparks->update = 9;
            sparks->geometry = 0;
            spawn_count = (randPSX() & 15) + 15;
            ParticleStart(sparks, (sint32)spawn_count);
        }
    }
    return effect;
}

static VEC3 emission_direction;
static VEC4 emission_position;

sint32 ParticleDamageDelay(sint32 id, const VEC3 *target)
{
    FUNCTION_MARKER(0x8004CD24, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    FRAME *frame;
    NPC_STATE *npc;
    uint32 from_inventory = 0;
    uint32 weapon, flags, dist, def_idx;
    VEC3 pos;
    sint32 actor_id, delay;
    VEC3 dir;
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    desc = level_object_from(objects, actor->identity);
    weapon = (uint8)desc->flags;
    if (!weapon)
    {
        flags = desc->flags & 0x3000;
        weapon = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
    }
    if (player_aim.mode && (uint32)id == player_actor_index)
    {
        if (weapon - 12 < 2 || weapon == 18)
            return 0;
    }
    if (weapon - 6 < 2)
        return 0;
    if (actor->runtime_flags[2] - 1u < 2)
    {
        if ((uint32)id == player_actor_index)
            from_inventory = 1;
        else
        {
            npc = actor->state;
            /* sf-emission-required-npc-state repair */
            XASSERT(npc != NULL);
            if (!npc)
            {
                DEBUG_OUTPUT(fputs("Particle emission: required NPC state unavailable\n", stderr));
                abort();
            }
            from_inventory = npc->flags & 0x200;
        }
    }
    if (from_inventory)
    {
        if (!WeaponGetTip(actor, &pos))
        {
            DEBUG_OUTPUT(fprintf(stderr, "8004CD24: required inventory origin is unavailable\n"));
            abort();
        }
    }
    else
    {
        actor_id = actor->identity;
        if (actor_id == 666)
            return 0;
        objects = level_object_table();
        def_idx = level_object_from(objects, actor_id)->definition_index;
        if (((sint16)(uint16)level_definition_read(def_idx).classification) != 3)
            return 0;
        anim = actor->animation;
        /* sf-emission-required-model-parts repair */
        XASSERT(anim && anim->parts && anim->master && anim->master->res && anim->master->res->part_count > 4 && anim->parts[4]);
        if (!anim || !anim->parts || !anim->master || !anim->master->res || anim->master->res->part_count <= 4 || !anim->parts[4])
        {
            DEBUG_OUTPUT(fputs("Particle emission: required model part unavailable\n", stderr));
            abort();
        }
        frame = anim->parts[4];
        pos.u[0] = frame->world.t[0];
        pos.u[1] = frame->world.t[1];
        pos.u[2] = frame->world.t[2];
        pos.u[1] = 0 - pos.u[1];
        dir.v[0] = frame->world.m[0][2];
        dir.v[1] = frame->world.m[1][2];
        dir.v[2] = frame->world.m[2][2];
        dir.v[1] = -dir.v[1];
        dir.v[0] = EGSMathFIXMul(dir.v[0], 256);
        dir.v[1] = EGSMathFIXMul(dir.v[1], 256);
        dir.v[2] = EGSMathFIXMul(dir.v[2], 256);
        pos.u[0] += dir.v[0];
        pos.u[1] += dir.v[1];
        pos.u[2] += dir.v[2];
    }
    EGSGeometry_GetFuzzyDistancePoint2Point(&pos, target, &dist);
    actor_id = actor->identity;
    if ((uint32)actor_id == player_actor_index)
        weapon = player_weapon_kind;
    else
    {
        objects = level_object_table();
        weapon = (uint8)level_object_from(objects, actor_id)->flags;
    }
    delay = weapon == 16 ? (sint32)dist >> 7 : (sint32)(dist - 512) >> 9;
    return delay < 0 ? 0 : delay;
}

uint32 ParticleTracer(GAME_OBJECT *actor, const VEC3 *target)
{
    FUNCTION_MARKER(0x8004E1F0, "SCUS_942.40");
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 weapon_kind;
    uint32 selector_bits;
    VIEW *view;
    FRAME *frame;
    ANIMATION *anim;
    NPC_STATE *npc;
    uint32 character_origin = 0;
    uint32 def_idx, weapon_flags, velocity_z, step_y, step_z;
    uint32 coeff, jitter_z, jitter_x, spin_phase;
    uint32 x, y, z, w, player_id, has_capacity, dist, weapon_offset, matrix_i;
    uint32 r, b;
    PARTICLE *particle;
    uint32 step_x, offset_y, offset_z, scaled_light;
    PARTICLE_EFFECT *tracer, *shell, *shell_group;
    uint16 basis[9];
    sint32 identity, segments, rounds, cadence, brightness, limit, height, idx;
    sint32 along_x, along_y, along_z, up_x, up_z;
    identity = actor->identity;
    desc = level_object_at(identity);
    weapon_kind = (uint8)desc->flags;
    if (!weapon_kind)
    {
        selector_bits = desc->flags & 0x3000;
        weapon_kind = selector_bits == 0x1000 ? 19 : (selector_bits == 0x2000 ? 20 : 0);
    }
    if (player_aim.mode && (uint32)identity == player_actor_index)
    {
        if (weapon_kind - 12 < 2)
            return 18;
        if (weapon_kind == 18)
            return weapon_kind - 6;
    }
    if (weapon_kind - 6 < 2)
        return 1;
    CameraGetDisplay(&game_camera, &view);
    if (actor->runtime_flags[2] - 1u < 2 && actor->animation->scene_node)
    {
        if ((uint32)identity == player_actor_index)
            character_origin = 1;
        else
        {
            npc = actor->state;
            /* sf-emission-required-npc-state repair */
            XASSERT(npc != NULL);
            if (!npc)
            {
                DEBUG_OUTPUT(fputs("Particle emission: required NPC state unavailable\n", stderr));
                abort();
            }
            character_origin = npc->flags & 0x200;
        }
    }
    if (character_origin)
        WeaponGetTip(actor, &emission_position.xyz);
    else
    {
        if (identity == 666)
            return identity * 4u;
        def_idx = level_object_at(identity)->definition_index;
        if (((sint16)(uint16)level_definition_read(def_idx).classification) != 3)
            return 3;
        anim = actor->animation;
        /* sf-emission-required-model-parts repair */
        XASSERT(anim && anim->parts && anim->master && anim->master->res && anim->master->res->part_count > 4 && anim->parts[4]);
        if (!anim || !anim->parts || !anim->master || !anim->master->res || anim->master->res->part_count <= 4 || !anim->parts[4])
        {
            DEBUG_OUTPUT(fputs("Particle emission: required model part unavailable\n", stderr));
            abort();
        }
        frame = anim->parts[4];
        emission_position.u[0] = frame->world.t[0];
        emission_position.u[1] = frame->world.t[1];
        z = frame->world.t[2];
        emission_position.u[1] = 0 - emission_position.u[1];
        emission_position.u[2] = z;
        along_x = frame->world.m[0][2];
        along_y = frame->world.m[1][2];
        along_z = frame->world.m[2][2];
        along_y = -along_y;
        along_x = EGSMathFIXMul(along_x, 256);
        along_y = EGSMathFIXMul(along_y, 256);
        along_z = EGSMathFIXMul(along_z, 256);
        emission_position.u[0] += along_x;
        emission_position.u[1] += along_y;
        emission_position.u[2] += along_z;
    }
    emission_direction.u[0] = emission_position.u[0] - target->u[0];
    emission_direction.u[1] = emission_position.u[1] - target->u[1];
    emission_direction.u[2] = emission_position.u[2] - target->u[2];
    GTEMath_VectorNormal(&emission_direction, &emission_direction);
    EGSGeometry_GetFuzzyDistancePoint2Point(&emission_position.xyz, target, &dist);
    emission_direction.u[0] = (sint32)(0 - emission_direction.u[0]) >> 3;
    emission_direction.u[1] = (sint32)(0 - emission_direction.u[1]) >> 3;
    emission_direction.u[2] = (sint32)(0 - emission_direction.u[2]) >> 3;
    npc = actor->state;
    segments = (sint32)(dist - 512) >> 9;
    if (npc)
    {
        desc = level_object_at(actor->identity);
        rounds = (sint16)npc->rounds;
        weapon_kind = (uint8)desc->flags;
        if (rounds < 0)
            rounds = -rounds;
        weapon_offset = weapon_kind << 5;
        if (!weapon_kind)
        {
            selector_bits = desc->flags & 0x3000;
            weapon_offset = selector_bits == 0x1000 ? 608 : (selector_bits == 0x2000 ? 640 : 0);
        }
        weapon_flags = weapon_profile(weapon_offset >> 5)->flags;
    }
    else
    {
        weapon_flags = weapon_profile((player_weapon_kind << 5) >> 5)->flags;
        rounds = 0;
    }
    cadence = weapon_flags >> 11 & 7;
    if (segments < 0)
        goto reload_player;
    player_id = player_actor_index;
    if ((uint32)identity == player_id)
        goto player_effect;
    if (cadence <= 0)
        return player_id;
    /* sf-emission-required-npc-state repair */
    XASSERT(npc != NULL);
    if (!npc)
    {
        DEBUG_OUTPUT(fputs("Particle emission: required NPC state unavailable\n", stderr));
        abort();
    }
    if (rounds % cadence)
        goto reload_player;
    tracer = ParticlePoolAllocate(1, particle_system.tracer_effect);
    if (!tracer)
        goto reload_player;
    tracer->update = 4;
    idx = tracer->head;
    tracer->geometry = 3;
    particle = &particle_system.particles[idx];
    particle->velocity.u[0] = emission_direction.u[0];
    particle->velocity.u[1] = emission_direction.u[1] << 12;
    velocity_z = emission_direction.u[2];
    particle_system.tracer_effect = tracer;
    particle->velocity.u[2] = velocity_z;
    tracer->depth_bias = (uint8)0;
    step_x = emission_direction.u[0];
    offset_y = segments * emission_direction.u[1];
    offset_z = segments * emission_direction.u[2];
    x = target->u[0] - segments * step_x;
    emission_position.u[0] = x;
    emission_position.u[1] = target->u[1] - offset_y;
    emission_position.u[2] = target->u[2] - offset_z;
    particle->vertices[0].endpoint.v[0] = (sint16)(x - step_x);
    y = emission_position.u[1];
    step_y = emission_direction.u[1];
    particle->vertices[0].endpoint.v[1] = (sint16)(y - step_y);
    z = emission_position.u[2];
    step_z = emission_direction.u[2];
    particle->life = (sint16)(segments + 2u);
    particle->vertices[0].endpoint.v[2] = (sint16)(z - step_z);
    y = emission_position.u[1];
    z = emission_position.u[2];
    w = emission_position.u[3];
    particle->position.u[0] = emission_position.u[0];
    particle->position.u[1] = y;
    particle->position.u[2] = z;
    particle->position.u[3] = w;
    particle->colour = 0x96C8;
    if (player_aim.mode && player_weapon_kind == 12)
        particle->colour = 0x9600;
    EGSDisplayBuildLineG(&particle->visual.primitive, 0, 400, 400, ((sint32)particle->colour));
    EGSDisplayAddPoly(view, &particle->visual.primitive);
reload_player:
    player_id = player_actor_index;
    if ((uint32)identity != player_id)
        return player_id;
player_effect:
    has_capacity = ((sint16)particle_system.particle_count) + 24 < 120;
    if (!has_capacity)
        return has_capacity;
    if (player_aim.mode && player_weapon_kind == 12)
        return 12;
    anim = actor->animation;
    brightness = (anim->lighting->color.r + anim->lighting->color.g + anim->lighting->color.b) >> 1;
    if (brightness >= 4097)
        brightness = 4096;
    /* sf-emission-required-model-parts repair */
    XASSERT(anim && anim->parts && anim->master && anim->master->res && anim->master->res->part_count > 8 && anim->parts[8]);
    if (!anim || !anim->parts || !anim->master || !anim->master->res || anim->master->res->part_count <= 8 || !anim->parts[8])
    {
        DEBUG_OUTPUT(fputs("Particle emission: required model part unavailable\n", stderr));
        abort();
    }
    emission_position.u[0] = anim->parts[8]->world.t[0];
    emission_position.u[1] = actor->animation->parts[8]->world.t[1];
    z = actor->animation->parts[8]->world.t[2];
    emission_position.u[1] = 8 - emission_position.u[1];
    emission_position.u[2] = z;
    for (matrix_i = 0; matrix_i < 9; ++matrix_i)
    {
        coeff = (uint16)actor->animation->parts[8]->world.m[matrix_i / 3][matrix_i % 3];
        basis[matrix_i] = matrix_i & 1 ? (uint16)(0 - coeff) : (uint16)coeff;
    }
    up_x = (sint16)basis[1];
    up_z = (sint16)basis[7];
    emission_direction.u[0] = up_x;
    emission_direction.u[1] = ((sint32)(sint16)basis[4]);
    emission_direction.u[2] = up_z;
    emission_direction.u[2] = 0u - up_z;
    emission_direction.u[0] = 0u - up_x;
    emission_direction.u[1] = 0u - ((sint16)basis[4]);
    scaled_light = brightness * 9u;
    emission_direction.u[1] = randPSX() & 0x1FFF | 0x8000;
    jitter_z = randPSX() & 0x1FFF;
    emission_direction.u[2] = jitter_z - (emission_direction.u[0] << 3);
    jitter_x = randPSX() & 0x1FFF;
    shell_group = particle_system.shell_effect;
    emission_direction.u[0] = (0u - up_z) * 8 + jitter_x;
    shell = ParticlePoolAllocate(1, shell_group);
    if (!shell)
        return 0;
    anim = actor->animation;
    /* sf-emission-required-model-parts repair */
    XASSERT(anim && anim->parts && anim->master && anim->master->res && anim->master->res->part_count > 7 && anim->parts[7]);
    if (!anim || !anim->parts || !anim->master || !anim->master->res || anim->master->res->part_count <= 7 || !anim->parts[7])
    {
        DEBUG_OUTPUT(fputs("Particle emission: required model part unavailable\n", stderr));
        abort();
    }
    idx = shell->head;
    x = anim->parts[7]->world.t[0];
    y = actor->animation->parts[7]->world.t[1];
    limit = particle_system.floor_height;
    frame = (actor->animation)->parts[7];
    particle_system.shell_effect = shell;
    z = frame->world.t[2];
    height = 32 - y;
    particle = &particle_system.particles[idx];
    if (height < limit)
        limit = height;
    shell->acceleration = (sint16)0xE000u;
    shell->update = 6;
    shell->parameter = (sint16)((uint32)limit);
    shell->geometry = 2;
    y = emission_position.u[1];
    z = emission_position.u[2];
    particle->position.u[3] = emission_position.u[3];
    particle->position.u[0] = emission_position.u[0];
    particle->position.u[1] = y;
    particle->position.u[2] = z;
    particle->life = (sint16)60;
    particle->velocity.u[0] = ((sint32)emission_direction.u[0]) >> 12;
    particle->velocity.u[1] = emission_direction.u[1];
    particle->velocity.u[2] = ((sint32)emission_direction.u[2]) >> 12;
    spin_phase = randPSX() & 0x7FF;
    particle->phase = (uint16)spin_phase;
    particle->step = (uint16)256;
    particle->vertices[2].polar.extent.lifetime = (uint16)7;
    b = (sint32)scaled_light >> 10;
    r = (sint32)scaled_light >> 8;
    EGSDisplayBuildLineF(&particle->visual.primitive, (sint32)((b << 16) + ((r - b) << 8) + r), 400, 400);
    return EGSDisplayAddPoly(view, &particle->visual.primitive);
}

PARTICLE_EFFECT *iParticleExplosion(const VEC3 *pos, sint32 count, sint32 mode, sint32 id, sint32 scale, sint32 spread)
{
    FUNCTION_MARKER(0x8004F378, "SCUS_942.40");
    PARTICLE *particle;
    CAMERA *camera;
    uint32 vy, frame_idx, oz, wide_scale;
    PARTICLE_EFFECT *effect;
    VEC4 dir;
    VEC4 size;
    sint32 camera_y, camera_z;
    sint32 idx, next_idx, texture_base, blend;
    VEC4 vel;
    VEC4 bounds;
    uint32 axis;
    camera = &game_camera;
    dir.v[0] = particle_default_dir.u[0];
    dir.v[1] = particle_default_dir.u[1];
    dir.v[2] = particle_default_dir.u[2];
    dir.v[3] = particle_default_dir.u[3];
    camera_y = camera->view->frame->world.t[1];
    camera_z = camera->view->frame->world.t[2];
    camera_y = 0u - camera_y;
    if (id < 0)
    {
        dir.v[0] = pos->u[0] - camera->view->frame->world.t[0];
        dir.v[1] = pos->u[1] - camera_y;
        dir.v[2] = pos->u[2] - camera_z;
        GTEMath_VectorNormal(&dir.xyz, &dir.xyz);
        spread = 1023;
        dir.v[0] = (sint32)(0u - dir.v[0]) >> 5;
        dir.v[1] = (sint32)(0u - dir.v[1]) >> 5;
        dir.v[2] = (sint32)(0u - dir.v[2]) >> 5;
    }
    wide_scale = (uint32)scale << 6;
    size.v[0] = (sint32)(wide_scale - scale) >> 12;
    size.v[1] = size.v[0];
    size.v[2] = size.v[0];
    size.v[3] = 0;
    for (axis = 0; axis < 4; ++axis)
    {
        vel.u[axis] = dir.v[axis];
        bounds.u[axis] = size.v[axis];
    }
    ParticleInitEmitterMask(pos, &bounds);
    ParticleInitDirection(&vel.xyz, spread, 0);
    effect = ParticlePoolAllocate(count, 0);
    if (!effect)
        return effect;
    effect->scale = (uint8)0x80;
    effect->acceleration = (sint16)((0u - scale) << 8);
    effect->parameter = (sint16)0;
    effect->update = 0;
    effect->geometry = 4;
    ParticleStart(effect, count);
    idx = effect->head;
    effect->scale = (uint8)((sint32)(wide_scale + ((uint32)scale << 5)) >> 12);
    effect->visible = (uint8)0;
    if (!mode)
    {
        effect->parameter = (sint16)2;
        texture_base = common_texture_groups[COMMON_TEXTURE_EXPLOSION].count - (id >= 0 ? 5 : 1);
        blend = 1;
    }
    else if (mode == 3)
    {
        effect->parameter = (sint16)1;
        texture_base = common_texture_groups[COMMON_TEXTURE_FIRE].count;
        blend = 1;
        effect->acceleration = (sint16)0;
        --texture_base;
    }
    else
    {
        effect->parameter = (sint16)(mode == 1 ? 3 : 4);
        texture_base = common_texture_groups[(uint32)effect->parameter].count - 1;
        blend = 3;
    }
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        next_idx = particle->next;
        if ((sint32)particle->position.u[1] < (sint32)pos->u[1])
            particle->position.u[1] = ((uint32)(sint32)pos->u[1] << 1) - (sint32)particle->position.u[1];
        vy = particle->velocity.u[1];
        if ((sint32)vy < 0)
            vy = 0 - vy;
        particle->velocity.u[1] = vy;
        frame_idx = (randPSX() & 7u) + texture_base;
        particle->life = (sint16)frame_idx;
        particle->vertices[2].polar.extent.lifetime = (uint16)frame_idx;
        EGSTextureSetSpriteTransparency(&particle->visual.sprite, blend);
        particle->step = (uint16)texture_base;
        particle->phase = effect->parameter;
        idx = next_idx;
    }
    effect->position.v[0] = (sint16)particle_emitter.origin.u[0];
    effect->position.v[1] = (sint16)particle_emitter.origin.u[1];
    oz = particle_emitter.origin.u[2];
    effect->owner_identity = (sint16)id;
    effect->state = 0;
    effect->depth_bias = (uint8)0xF0;
    effect->position.v[2] = (sint16)oz;
    return effect;
}

PARTICLE_EFFECT *ParticleExplosion(sint32 id, const VEC3 *pos, sint32 scale, sint32 enabled)
{
    FUNCTION_MARKER(0x8004F6DC, "SCUS_942.40");
    uint32 fixed_origin = 0;
    PARTICLE_EFFECT *effect;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    PARTICLE *particle;
    uint32 axis;
    uint32 def_idx, coord, lift;
    CAMERA *camera;
    uint32 y;
    uint32 z;
    sint32 owner_id = id, count, idx;
    VEC3 dir;
    if (owner_id == 666)
        owner_id = -1;
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    particle_emitter.flags = 16;
    count = enabled ? 3 : 1;
    if (owner_id >= 0)
    {
        desc = level_object_at(owner_id);
        def_idx = desc->definition_index;
        if (((sint16)(uint16)level_definition_read(def_idx).classification) == 108)
        {
            fixed_origin = 1;
            owner_id = -1;
        }
    }
    effect = iParticleExplosion(pos, count, 0, 0, scale, 0);
    if (!effect)
        return 0;
    effect->state = 0x80000F00;
    if (fixed_origin)
    {
        for (axis = 0; axis < 3; ++axis)
        {
            particle = &particle_system.particles[effect->head];
            coord = pos->u[axis];
            particle->position.u[axis] = coord;
        }
        for (axis = 0; axis < 3; ++axis)
        {
            particle = &particle_system.particles[effect->head];
            particle->velocity.u[axis] = axis == 1 ? 0xFFFF8000 : 0;
        }
    }
    if (!enabled)
        return effect;
    SysPlaySong(0, 0, 0, pos);
    effect->flags |= 0x80000;
    if (id != 666)
        return effect;
    if (((sint16)particle_system.particle_count) + 24 >= 120)
        return effect;
    ParticleInitLifeColorNoInfrared(16, 0xFFFFFF);
    particle_emitter.flags = 0x810;
    idx = 0;
    for (;;)
    {
        count = (randPSX() & 1) + 2;
        if (idx >= count)
            break;
        effect = iParticleExplosion(pos, 9, 0, 666, 256, 0);
        if (effect)
        {
            dir.v[0] = (((uint32)randPSX()) & 0xFFF) - 2047;
            dir.v[2] = (((uint32)randPSX()) & 0xFFF) - 2047;
            dir.v[1] = 0;
            GTEMath_VectorNormal(&dir, &dir);
            effect->velocity.v[0] = (sint16)((uint32)(dir.v[0] >> 2));
            camera = &game_camera;
            effect->velocity.v[2] = (sint16)((uint32)(dir.v[2] >> 2));
            y = camera->view->frame->world.t[1];
            z = camera->view->frame->world.t[2];
            y = 0 - y;
            dir.v[0] = camera->view->frame->world.t[0] - pos->u[0];
            dir.v[1] = y - pos->u[1];
            dir.v[2] = z - pos->u[2];
            GTEMath_VectorNormal(&dir, &dir);
            effect->velocity.v[0] = (sint16)(((uint16)effect->velocity.v[0]) + (uint32)(dir.v[0] >> 1));
            effect->velocity.v[2] = (sint16)((uint32)((uint16)effect->velocity.v[2]) + (dir.v[2] >> 1));
            effect->velocity.v[0] = (sint16)((uint32)(((sint16)(uint32)((uint16)effect->velocity.v[0])) >> 1));
            effect->velocity.v[2] = (sint16)((uint32)(((sint16)(uint32)((uint16)effect->velocity.v[2])) >> 1));
            lift = (randPSX() & 0x1FF) + 700;
            effect->velocity.v[1] = (sint16)(lift * 2);
            effect->acceleration = (sint16)0xD6EAu;
            effect->state = 0x800007FF;
        }
        ++idx;
    }
    return effect;
}

PARTICLE_EFFECT *ParticleSmoke(const VEC3 *pos, sint32 scale, sint32 mode)
{
    FUNCTION_MARKER(0x8004FB1C, "SCUS_942.40");
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    particle_emitter.flags = 16;
    return iParticleExplosion(pos, 2, mode, -1, scale, 0);
}

PARTICLE_EFFECT *ParticleFire(const VEC3 *pos, sint32 scale, sint32 colour, sint32 smoke_ticks, sint32 flame_ticks, sint32 fade_ticks)
{
    FUNCTION_MARKER(0x8004FBA0, "SCUS_942.40");
    PARTICLE_EFFECT *effect;
    sint32 mode = 1;
    if (!smoke_ticks)
        mode = flame_ticks == 0;
    if (colour < 0)
        colour = 0x808080;
    ParticleInitLifeColorNoInfrared(16, colour);
    particle_emitter.flags = 16;
    effect = iParticleExplosion(pos, 2, mode, 666, scale, 0);
    if (effect)
    {
        if (smoke_ticks >= 255)
            smoke_ticks = 254;
        if (flame_ticks >= 255)
            flame_ticks = 254;
        if (fade_ticks >= 255)
            fade_ticks = 254;
        effect->state = (smoke_ticks & 255u) << 16 | (flame_ticks & 255u) << 8 | 0x80000000 | fade_ticks & 255;
    }
    return effect;
}

PARTICLE_EFFECT *ParticleFireShow(sint16 id, const VEC3 *pos, sint32 scale, sint32 mode)
{
    FUNCTION_MARKER(0x8004FD20, "SCUS_942.40");
    uint8 *path = NULL;
    const SVECTOR *vertex;
    uint32 path_setting, delay;
    PARTICLE_EFFECT *effect;
    VEC3 point;
    VEC3 vel;
    sint32 idx, lifetime, frame_idx, level;
    sint32 divisor = 9;
    if (id < ((sint32)level_metadata.object_count))
        LevelGetPathInfo(id, &path_setting, &path);
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    if (!path)
    {
        point.u[0] = pos->u[0];
        particle_emitter.flags = 0x201010;
        point.u[1] = pos->u[1];
        if (scale >= 410)
            point.u[1] += 112;
        point.u[2] = pos->u[2];
        effect = iParticleExplosion(&point, 2, mode, id, scale, 0);
        if (mode == 3 && effect)
            effect->depth_bias = (uint8)12;
        return effect;
    }
    vertex = path_track_vertex(path, 0);
    point.u[0] = vertex->vx;
    vertex = path_track_vertex(path, 0);
    point.u[1] = vertex->vy;
    vertex = path_track_vertex(path, 0);
    point.u[2] = vertex->vz;
    particle_emitter.flags = 0x41010;
    level = ((sint16)level_metadata.selected_level);
    if (level == 19 && mode == 0)
    {
        effect = iParticleExplosion(&point, 2, 0, 0, ((sint32)((uint32)scale + (uint32)(scale / 2))), 0);
        delay = randPSX();
        delay = (delay & 15) + (randPSX() & 7);
        divisor = 2;
        if (!effect)
        {
            DEBUG_OUTPUT(fprintf(stderr, "8004FD20: required level19 effect allocation failed\n"));
            abort();
        }
        effect->delay = (uint8)delay;
        effect->state = ((id & 1) ? 0x80000000 : 0x801F0000) | 0x7F7F;
    }
    else
    {
        if (level == 19)
            scale >>= 1;
        effect = iParticleExplosion(&point, 9, mode, id, scale >> 1, 0);
    }
    if (!effect)
        return effect;
    vertex = path_track_vertex(path, 1);
    vel.v[0] = (sint32)((uint32)vertex->vx - point.u[0]) >> 4;
    vertex = path_track_vertex(path, 1);
    vel.v[1] = ((uint32)vertex->vy - point.u[1]) << 8;
    vertex = path_track_vertex(path, 1);
    vel.v[2] = (sint32)((uint32)vertex->vz - point.u[2]) >> 4;
    idx = effect->head;
    frame_idx = 1;
    while (idx >= 0)
    {
        PARTICLE *particle = &particle_system.particles[idx];
        particle->velocity.u[0] = vel.v[0];
        particle->velocity.u[1] = vel.v[1];
        particle->velocity.u[2] = vel.v[2];
        particle->vertices[2].polar.extent.lifetime = (uint16)18;
        lifetime = ((sint16)particle->vertices[2].polar.extent.lifetime);
        particle->life = (sint16)frame_idx;
        frame_idx = (uint32)frame_idx + (uint32)(lifetime / divisor);
        idx = particle->next;
    }
    effect->velocity.v[0] = (sint16)vel.v[0];
    effect->velocity.v[1] = (sint16)(vel.v[1] >> 12);
    effect->acceleration = (sint16)0;
    effect->velocity.v[2] = (sint16)vel.v[2];
    return effect;
}

uint32 ParticleNPCFireShow(sint16 owner_id, const VEC3 *pos, sint32 scale)
{
    FUNCTION_MARKER(0x80050258, "SCUS_942.40");
    uint32 id;
    uint32 taser_target;
    PARTICLE_EFFECT *effect;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    uint32 reply, player_id, more;
    uint32 capacity;
    uint32 idx;
    PARTICLE_EFFECT *groups;
    PARTICLE_EFFECT *candidate;
    uint32 tried;
    sint32 life;
    id = (uint16)owner_id & 0xFFF;
    taser_target = id == (uint32)(sint32)((sint16)weapon_taser.target_identity);
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    particle_emitter.flags = 16;
    effect = iParticleExplosion(pos, 2, (sint32)taser_target, (sint16)((uint16)owner_id | 0x4000u), scale, 0);
    if (effect)
    {
        objects = level_object_table();
        actor = level_object_from(objects, id)->actor;
        effect->state = (taser_target ? 0x80FF0000 : 0x8000FF00);
        reply = randPSX() & 15;
        effect->delay = ((uint8)reply);
        anim = actor->animation;
        if (anim)
        {
            reply = animation_render_depth(anim) + 15u;
            effect->depth_bias = ((uint8)reply);
        }
        return reply;
    }
    player_id = player_actor_index;
    if (id != player_id)
        return player_id;
    capacity = particle_system.effect_capacity;
    idx = ((sint32)(sint16)particle_system.next_effect);
    if ((sint32)capacity <= 0)
        return player_id;
    groups = particle_system.effects;
    candidate = groups + idx;
    idx += 1;
    tried = 0;
    for (;;)
    {
        ++candidate;
        if ((sint32)idx >= (sint32)capacity)
        {
            candidate = groups + 1;
            idx = 1;
        }
        if (candidate->head >= 0)
        {
            life = particle_system.particles[candidate->head].life;
            if (life != -32768)
                return ParticleGroupFree(candidate, life);
        }
        capacity = particle_system.effect_capacity;
        tried += 1;
        more = (sint32)tried < (sint32)capacity;
        idx += 1;
        if (!more)
            return more;
    }
}

uint32 ParticleInitEmitterPoint(const VEC4 *pos)
{
    FUNCTION_MARKER(0x8004C354, "SCUS_942.40");
    uint32 y, z, w;
    particle_emitter.position_mode = 0;
    y = pos->u[1];
    z = pos->u[2];
    particle_emitter.origin.u[0] = pos->u[0];
    particle_emitter.origin.u[1] = y;
    particle_emitter.origin.u[2] = z;
    w = pos->u[3];
    particle_emitter.origin.u[3] = w;
    return w;
}

static PARTICLE_EFFECT *ParticleElectricalSpark(sint32 unused, const VEC4 *pos, sint32 colour)
{
    VEC4 vel;
    uint32 axis;
    PARTICLE_EFFECT *effect;
    sint32 count, life;
    FUNCTION_MARKER(0x80051778, "SCUS_942.40");
    for (axis = 0; axis < 4; ++axis)
    {
        vel.u[axis] = particle_default_dir.u[axis];
    }
    ParticleInitEmitterPoint(pos);
    count = (randPSX() & 7) + 1;
    life = (randPSX() & 7) + 5;
    SetXACallbackFunction(0x555, 0, 255);
    ParticleInitLifeColorFade(life, colour);
    particle_emitter.flags = 32;
    ParticleInitDirection(&vel.xyz, 0x7FF, 0);
    effect = ParticlePoolAllocate(count, 0);
    if (effect)
    {
        effect->scale = (uint8)8;
        effect->acceleration = (sint16)0xE000u;
        effect->update = 7;
        effect->parameter = (sint16)0;
        effect->geometry = 3;
        ParticleStart(effect, count);
    }
    return effect;
}

sint32 ParticleInitDirection(const VEC3 *vel, sint32 spread, sint32 shift)
{
    FUNCTION_MARKER(0x8004C70C, "SCUS_942.40");
    uint32 z, vz;
    sint32 half = spread >> 1;
    particle_emitter.velocity.u[0] = vel->u[0] - half;
    particle_emitter.velocity.u[1] = vel->u[1] - half;
    z = vel->u[2];
    particle_emitter.velocity_mask = spread >> 8;
    particle_emitter.velocity_shift = shift;
    vz = z - half;
    particle_emitter.velocity.u[2] = vz;
    return (sint32)vz;
}

static sint32 bound(sint32 value)
{
    uint32 extent = value;
    FUNCTION_MARKER(0x80052448, "SCUS_942.40");
    if (value < 0)
        extent = 0 - extent;
    if ((sint32)extent <= 0)
        return 0;
    xport_gte_write_data(30, extent);
    xport_gte_read_data(31);
    return 0x7FFFFFFF;
}

#include "events.h"
#include "common.h"
#include "render.h"
#include "chopper.h"
#include "baseext.h"

#include "player.h"
#include "actor.h"

#include "voice.h"

static sint32 ParticleFree(PARTICLE_EFFECT *effect, PARTICLE *particle, sint32 prev_idx, sint32 idx);
static void ParticleUpdateTaser(void);
static void ParticleUpdateLineMeter(PARTICLE_EFFECT *effect);
static void ParticleUpdateTracer(PARTICLE_EFFECT *effect);
static void ParticleDisplayPolyWorld(PARTICLE_EFFECT *effect);
static void ParticleDisplayPolyFlat4(PARTICLE_EFFECT *effect);
static void ParticleUpdateExplosion(PARTICLE_EFFECT *effect);
static const VEC4 glass_impact_extent = {
    .u = {31, 31, 31, 0}
};

static void particleGroupAdd(PARTICLE_EFFECT *effect);

static void ParticleDisplayPolyFlat(PARTICLE_EFFECT *effect);

static void ParticleUpdateShell(PARTICLE_EFFECT *effect);

static void ParticleUpdateGlass(PARTICLE_EFFECT *effect)
{
    VEC4 extent;
    VEC3 pos;
    VEC3 proj;
    uint32 axis, trig;
    PARTICLE_EFFECT *spawned;
    PARTICLE *particle, *chip;
    uint32 angle, fade, x, dx, dz;
    sint32 idx, prev_idx = 0, next_idx, chip_idx;
    FUNCTION_MARKER(0x800546F0, "SCUS_942.40");
    for (axis = 0; axis < 4; ++axis)
    {
        extent.u[axis] = glass_impact_extent.u[axis];
    }
    idx = effect->head;
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        next_idx = particle->next;
        if ((sint32)particle->position.u[1] < (sint32)((uint32)(sint32)effect->parameter))
        {
            if (!(idx & 1) && ((sint16)particle_system.particle_count) + 12 < 120)
            {
                x = particle->position.u[0];
                particle->velocity.u[1] = (sint32)~particle->velocity.u[1] >> 3;
                pos.u[0] = x;
                pos.u[1] = effect->parameter;
                pos.u[2] = particle->position.u[2];
                ParticleInitEmitterMask(&pos, &extent);
                SetXACallbackFunction(1365, 3, 0);
                ParticleInitLifeColor(8, 0xEF9F9F);
                particle_emitter.flags = 802;
                ParticleInitDirection(&particle->velocity, 2047, 0);
                spawned = ParticlePoolAllocate(6, 0);
                if (spawned)
                {
                    spawned->scale = (uint8)4;
                    spawned->acceleration = (sint16)0xD6EAu;
                    spawned->parameter = (sint16)0;
                    spawned->update = 9;
                    spawned->geometry = 0;
                    ParticleStart(spawned, 6);
                    spawned->acceleration = (sint16)0;
                    chip_idx = spawned->head;
                    spawned->depth_bias = effect->depth_bias;
                    while (chip_idx >= 0)
                    {
                        angle = randPSX();
                        chip = &particle_system.particles[chip_idx];
                        trig = rcos((sint32)angle);
                        chip->velocity.u[0] = (sint32)trig >> 8;
                        chip->velocity.u[1] = 0;
                        trig = rsin((sint32)angle);
                        chip->velocity.u[2] = (sint32)trig >> 8;
                        EGSDisplayTransformWorldToScreen(&chip->position.xyz, &proj);
                        fade = (sint32)((sint8)effect->depth_bias);
                        fade = (uint32)((sint32)proj.u[2] >> 2) - (uint32)((sint32)proj.u[2] >> 4) + fade - 16u;
                        chip->visual.primitive.depth = ((sint32)fade < 0 ? 0 : fade);
                        chip_idx = chip->next;
                    }
                }
            }
            ParticleFree(effect, particle, prev_idx, idx);
        }
        else
        {
            prev_idx = idx;
            particle->position.u[1] = particle->position.u[1] + ((sint32)particle->velocity.u[1] < 0 ? 0u - ((sint32)(0 - particle->velocity.u[1]) >> 12) : (uint32)((sint32)particle->velocity.u[1] >> 12));
            fade = particle->vertices[2].polar.radial.fade;
            dz = particle->velocity.u[2];
            particle->phase = ((uint16)(particle->phase + particle->step));
            x = particle->position.u[0];
            dx = particle->velocity.u[0];
            particle->vertices[2].polar.radial.fade = ((uint16)(fade - 3));
            particle->position.u[0] = x + dx;
            particle->position.u[2] += dz;
            particle->velocity.u[1] += effect->acceleration;
        }
        idx = next_idx;
    }
}

static void ParticleUpdateFireLight(void)
{
    FUNCTION_MARKER(0x80055D90, "SCUS_942.40");
    PARTICLE_EFFECT *cur = particle_system.fire_effect;
    PARTICLE_EFFECT *prev = particle_system.previous_fire_effect;
    if (cur != prev)
    {
        particle_system.fire_light_latched = 0;
        if (!cur)
            particle_system.fire_light_fade = 16;
        else if (!prev)
        {
            if (particle_point_sources[PARTICLE_LIGHT_FIRE].source.node == NULL)
                EGSDisplayPointSourceOn(&particle_point_sources[PARTICLE_LIGHT_FIRE].source);
            particle_system.fire_light_fade = 4;
        }
        particle_system.previous_fire_effect = particle_system.fire_effect;
    }
    if (particle_system.fire_effect)
    {
        uint32 roll, intensity, rgb, flags, radius;
        PARTICLE_EFFECT *effect;
        if (particle_system.fire_light_fade)
            particle_system.fire_light_fade = (uint8)(particle_system.fire_light_fade - 1);
        roll = randPSX();
        intensity = ((4u - particle_system.fire_light_fade) << 5) + (roll & 31);
        rgb = (((sint32)intensity / 2 + (randPSX() & 31u)) << 8) + intensity;
        effect = particle_system.fire_effect;
        particle_system.fire_light_fade = 4;
        flags = effect->flags;
        if (flags & 0x80000)
        {
            rgb |= 0x80000000;
            effect->flags = flags & 0xfff7ffff;
            particle_system.fire_light_latched = 1;
        }
        radius = 2 * (uint32)(sint16)particle_system.fire_light_scale + 100;
        EGSDisplayPointSourceParams(&particle_point_sources[PARTICLE_LIGHT_FIRE].source, (sint16)radius, (sint32)rgb);
        frame_set_position(particle_point_sources[PARTICLE_LIGHT_FIRE].frame, 0, &particle_fire_position.xyz);
        return;
    }
    if (particle_system.fire_light_fade)
    {
        uint32 intensity = ((uint32)particle_system.fire_light_fade << 3) + 15;
        uint32 rgb = ((intensity >> 1) << 8) + intensity;
        uint32 radius = 2 * (uint32)(sint16)particle_system.fire_light_scale + 100;
        particle_system.fire_light_fade = (uint8)(particle_system.fire_light_fade - 1);
        EGSDisplayPointSourceParams(&particle_point_sources[PARTICLE_LIGHT_FIRE].source, (sint16)radius, rgb);
        if (particle_system.fire_light_fade)
            return;
    }
    if ((particle_point_sources[PARTICLE_LIGHT_FIRE].source.node != NULL))
    {
        EGSDisplayPointSourceOff(&particle_point_sources[PARTICLE_LIGHT_FIRE].source);
        particle_system.previous_fire_effect = NULL;
    }
}

sint32 ParticleGrenadeLauncher(sint32 id, const VEC3 *target)
{
    FUNCTION_MARKER(0x80050724, "SCUS_942.40");
    GAME_OBJECT *actor;
    VEC3 origin, vel;
    uint32 dist, target_z;
    PARTICLE *particle;
    PARTICLE_EFFECT *effect;
    VEC3 dir;
    sint32 steps, idx, wave_amplitude;
    actor = level_object_at(id)->actor;
    if (!WeaponGetTip(actor, &origin))
    {
        DEBUG_OUTPUT(fprintf(stderr, "80050724: required inventory origin is unavailable\n"));
        abort();
    }
    dir.v[0] = target->u[0] - origin.u[0];
    dir.v[1] = target->u[1] - origin.u[1];
    dir.v[2] = target->u[2] - origin.u[2];
    GTEMath_VectorNormal(&dir, &dir);
    EGSGeometry_GetFuzzyDistancePoint2Point(&origin, target, &dist);
    steps = (sint32)dist / 128;
    if (steps <= 0)
        steps = 1;
    vel.u[0] = (uint32)dir.v[0] << 7;
    vel.u[2] = (uint32)dir.v[2] << 7;
    vel.u[1] = (uint32)dir.v[1] << 7;
    effect = ParticlePoolAllocate(1, 0);
    if (!effect)
        return 0;
    idx = effect->head;
    effect->position.v[0] = (sint16)target->u[0];
    effect->position.v[1] = (sint16)target->u[1];
    target_z = target->u[2];
    effect->pending = (uint16)0xFFFF;
    effect->update = 8;
    effect->geometry = 5;
    effect->source_identity = (sint16)id;
    effect->delay = (uint8)steps;
    effect->position.v[2] = (sint16)target_z;
    particle = &particle_system.particles[idx];
    particle->position.u[0] = origin.u[0] << 12;
    particle->position.u[1] = origin.u[1] << 12;
    particle->position.u[2] = origin.u[2] << 12;
    particle->velocity.u[0] = vel.u[0];
    particle->velocity.u[1] = vel.u[1];
    particle->velocity.u[2] = vel.u[2];
    particle->life = (sint16)1;
    frame_set_position(particle_point_sources[PARTICLE_LIGHT_EFFECT].frame, 0, &origin);
    EGSDisplayPointSourceParams(&particle_point_sources[PARTICLE_LIGHT_EFFECT].source, 100, 0xFFFF);
    if (particle_point_sources[PARTICLE_LIGHT_EFFECT].source.node == NULL)
        EGSDisplayPointSourceOn(&particle_point_sources[PARTICLE_LIGHT_EFFECT].source);
    wave_amplitude = (sint32)dist >> 5;
    effect->acceleration = (sint16)wave_amplitude;
    particle->phase = (uint16)0;
    particle->step = (uint16)(2048 / steps);
    return wave_amplitude;
}

static void ParticleUpdateGrenadeLauncher(PARTICLE_EFFECT *effect)
{
    PARTICLE *particle;
    uint32 phase, dx, dy, dz, x, colour;
    VEC4 pos;
    sint32 wave;
    FUNCTION_MARKER(0x80050980, "SCUS_942.40");
    particle = &particle_system.particles[effect->head];
    phase = particle->phase;
    dx = particle->velocity.u[0];
    dy = particle->velocity.u[1];
    dz = particle->velocity.u[2];
    phase += particle->step;
    x = particle->position.u[0];
    particle->phase = (uint16)phase;
    particle->position.u[0] = x + dx;
    particle->position.u[1] += dy;
    particle->position.u[2] += dz;
    wave = rsin((sint16)phase);
    pos.u[0] = ((sint32)particle->position.u[0]) >> 12;
    pos.u[1] = (sint32)(particle->position.u[1] + (uint32)(sint32)effect->acceleration * (uint32)wave) >> 12;
    pos.u[2] = ((sint32)particle->position.u[2]) >> 12;
    pos.u[3] = 0;
    colour = (((randPSX() & 127) + 32u) << 8) + 255;
    ParticleHitWall(-1, &pos, &particle->velocity, (sint32)colour);
    EGSDisplayPointSourceParams(&particle_point_sources[PARTICLE_LIGHT_EFFECT].source, 100, colour);
    frame_set_position(particle_point_sources[PARTICLE_LIGHT_EFFECT].frame, 0, &pos.xyz);
}

const VEC4 particle_default_dir = {
    .u = {0, 0, 0, 0}
};
const VEC4 particle_default_extent = {
    .u = {7, 7, 7, 0}
};
const VEC4 particle_default_velocity = {
    .u = {0, 4096, 0, 0}
};

const VEC4 particle_weather_extent = {
    .u = {1023, 511, 1023, 0}
};
const VEC4 particle_weather_velocity = {
    .u = {0, 0, 0, 0}
};

PARTICLE_EMITTER particle_emitter;
const PARTICLE_FLOOR_LEVEL particle_floor_levels[21] = {
    {7, {2236, 1204, 236, 102, -440, -1014, -1143}},
    {2, {236, -1013, 0, 0, 0, 0, 0}               },
    {1, {-1013, 0, 0, 0, 0, 0, 0}                 },
    {5, {106, -22, -266, -398, -714, 0, 0}        },
    {1, {-154, 0, 0, 0, 0, 0, 0}                  },
    {3, {2470, 783, 105, 0, 0, 0, 0}              },
    {3, {752, 462, -217, 0, 0, 0, 0}              },
    {3, {106, -411, -700, 0, 0, 0, 0}             },
    {2, {-413, -575, 0, 0, 0, 0, 0}               },
    {1, {851, 0, 0, 0, 0, 0, 0}                   },
    {1, {106, 0, 0, 0, 0, 0, 0}                   },
    {1, {5389, 0, 0, 0, 0, 0, 0}                  },
    {1, {1930, 0, 0, 0, 0, 0, 0}                  },
    {2, {1555, 830, 0, 0, 0, 0, 0}                },
    {2, {513, 113, 0, 0, 0, 0, 0}                 },
    {2, {513, 113, 0, 0, 0, 0, 0}                 },
    {1, {106, 0, 0, 0, 0, 0, 0}                   },
    {6, {2286, 2051, 1780, 1169, 800, -179, 0}    },
    {6, {2286, 2051, 1780, 1169, 800, -179, 0}    },
    {3, {1723, 235, -285, 0, 0, 0, 0}             },
    {7, {2236, 1204, 236, 102, -440, -1014, -1143}},
};

PARTICLE_SYSTEM particle_system;

static PARTICLE_EFFECT effect_records[PARTICLE_EFFECT_MAX];

void SetXACallbackFunction(sint32 size, sint32 size_mask, sint32 angle_mask)
{
    FUNCTION_MARKER(0x8004C5C8, "SCUS_942.40");
    particle_emitter.size = size;
    particle_emitter.size_mask = size_mask;
    particle_emitter.angle_mask = angle_mask;
}

void ParticleInitLifeColorNoInfrared(uint32 life, uint32 colour)
{
    FUNCTION_MARKER(0x8004C5DC, "SCUS_942.40");
    particle_emitter.life = life;
    particle_emitter.colour = colour;
    particle_emitter.colour_fade = 0;
}

sint32 ParticleInitLifeColor(sint32 life, uint32 colour)
{
    FUNCTION_MARKER(0x8004C5F0, "SCUS_942.40");
    uint32 aiming = player_aim.mode;
    sint32 reply = 12;
    particle_emitter.life = life;
    if (aiming)
    {
        reply = colour >> 16;
        if (player_weapon_kind == 12)
        {
            reply = (colour >> 16 & 255) + (colour >> 8 & 255) + (colour & 255);
            reply = (reply >> 2) << 8;
            particle_emitter.colour = reply;
        }
        else
        {
            particle_emitter.colour = colour;
        }
    }
    else
    {
        particle_emitter.colour = colour;
    }
    particle_emitter.colour_fade = 0;
    return reply;
}

sint32 ParticleInitLifeColorFade(sint32 life, sint32 colour)
{
    FUNCTION_MARKER(0x8004C654, "SCUS_942.40");
    uint32 aiming = player_aim.mode;
    uint32 rgb = colour;
    uint32 shift, b, g, r;
    particle_emitter.life = life;
    if (aiming && player_weapon_kind == 12)
        rgb = (((rgb >> 16 & 255) + (rgb >> 8 & 255) + (rgb & 255)) >> 2) << 8;
    particle_emitter.colour = rgb;
    xport_gte_write_data(30, life);
    shift = 31 - xport_gte_read_data(31) & 31;
    b = rgb & 0xFF0000;
    b = (b - (b >> 2)) >> shift & 0xFF0000u;
    g = rgb & 0xFF00;
    g = (g - (g >> 2)) >> shift & 0xFF00u;
    r = rgb & 255;
    r = (r - (r >> 2)) >> shift & 255u;
    particle_emitter.colour_fade = b | g | r;
    return (sint32)r;
}

static void particleGroupAdd(PARTICLE_EFFECT *effect)
{
    FUNCTION_MARKER(0x8004BE10, "SCUS_942.40");
    uint32 idx = ((sint32)(sint16)particle_system.effect_count);
    uint8 *order = particle_system.order;
    uint32 pool_idx = effect->pool_index;
    uint32 next_count, count;
    order[idx] = (uint8)pool_idx;
    effect->order_index = (uint8)particle_system.effect_count;
    next_count = particle_system.effect_count;
    count = particle_system.effect_count;
    next_count += 1;
    count += 1;
    particle_system.effect_count = (uint16)next_count;
    particle_system.effect_count = (uint16)count;
}

static void particleGroupDelete(PARTICLE_EFFECT *effect)
{
    FUNCTION_MARKER(0x8004BE50, "SCUS_942.40");
    uint32 count = particle_system.effect_count;
    uint32 last_idx = particle_system.effect_count;
    uint32 order_idx, pool_idx;
    PARTICLE_EFFECT *effects;
    uint8 *order, *sentinel;
    count -= 1;
    last_idx -= 1;
    particle_system.effect_count = (uint16)last_idx;
    last_idx = (sint32)(sint16)(uint16)last_idx;
    particle_system.effect_count = (uint16)count;
    order = particle_system.order;
    order_idx = effect->order_index;
    pool_idx = order[last_idx];
    order[order_idx] = (uint8)pool_idx;
    order = particle_system.order;
    pool_idx = order[((uint32)((sint32)(sint16)particle_system.effect_count))];
    order_idx = effect->order_index;
    effects = particle_system.effects;
    effects[pool_idx].order_index = (uint8)order_idx;
    order = particle_system.order;
    sentinel = order + ((uint32)((sint32)(sint16)particle_system.effect_count));
    *sentinel = 255;
}

static void ssUpdateAndDisplay(PARTICLE_EFFECT *effect)
{
    uint32 selector;
    FUNCTION_MARKER(0x80055D14, "SCUS_942.40");
    selector = effect->update;
    switch (selector)
    {
        case PARTICLE_UPDATE_EXPLOSION:
            ParticleUpdateExplosion(effect);
            break;
        case PARTICLE_UPDATE_RAIN:
            ParticleDisplayRain(effect);
            break;
        case PARTICLE_UPDATE_SNOW:
            ParticleUpdateSnow(effect);
            break;
        case PARTICLE_UPDATE_GLASS:
            ParticleUpdateGlass(effect);
            break;
        case PARTICLE_UPDATE_TRACER:
            ParticleUpdateTracer(effect);
            break;
        case PARTICLE_UPDATE_TASER:
            ParticleUpdateTaser();
            break;
        case PARTICLE_UPDATE_SHELL:
            ParticleUpdateShell(effect);
            break;
        case PARTICLE_UPDATE_LINE_METER:
            ParticleUpdateLineMeter(effect);
            break;
        case PARTICLE_UPDATE_GRENADE_LAUNCHER:
            ParticleUpdateGrenadeLauncher(effect);
            break;
        case PARTICLE_UPDATE_NONE:
            break;
        default:
            /* authorized sf-particle-dispatch-selector boundary */
            DEBUG_OUTPUT(fprintf(stderr, "SF: invalid particle update selector: %u\n", selector));
            abort();
    }
    selector = effect->geometry;
    switch (selector)
    {
        case PARTICLE_GEOMETRY_FLAT:
            ParticleDisplayPolyFlat(effect);
            return;
        case PARTICLE_GEOMETRY_WORLD:
            ParticleDisplayPolyWorld(effect);
            return;
        case PARTICLE_GEOMETRY_LINE_F:
        case PARTICLE_GEOMETRY_LINE_G:
            return;
        case PARTICLE_GEOMETRY_SPRITE:
            ParticleDisplayPolyFlat4(effect);
            return;
        case PARTICLE_GEOMETRY_NONE:
            return;
        default:
            /* authorized sf-particle-dispatch-selector boundary */
            DEBUG_OUTPUT(fprintf(stderr, "SF: invalid particle geometry selector: %u\n", selector));
            abort();
    }
}

void ParticleInit(void)
{
    FUNCTION_MARKER(0x8004BBB0, "SCUS_942.40");
    sint32 level = ((sint16)level_metadata.selected_level);
    uint32 count, idx;
    sint32 particle_idx;
    uint8 *order;
    PARTICLE_EFFECT *effect, *pool;
    particle_system.effect_capacity = 40;
    if (level == 16)
        particle_system.effect_capacity = 80;
    else if (level == 1)
        particle_system.effect_capacity = 88;
    particle_system.effects = effect_records;
    count = particle_system.effect_capacity;
    idx = 0;
    if ((sint32)count > 0)
    {
        do
        {
            effect = particle_system.effects + idx;
            effect->size_limit = 255;
            pool = particle_system.effects;
            effect->head = -1;
            pool[idx].delay = 0;
            pool = particle_system.effects;
            pool[idx].visible = 0;
            pool = particle_system.effects;
            pool[idx].depth_bias = 0;
            effect = particle_system.effects + idx;
            effect->pool_index = (uint8)idx;
            order = particle_system.order;
            effect->owner_identity = -1;
            effect->pending = 0;
            order[idx] = 255;
            count = particle_system.effect_capacity;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    order = particle_system.order;
    count = particle_system.effect_capacity;
    order[count] = 255;
    particle_system.effect_count = 0;
    particle_system.next_particle = 0;
    particle_idx = PARTICLE_POOL_COUNT - 1;
    do
    {
        particle_system.particles[particle_idx].life = (sint16)0x8000u;
        hd_effect_reset(&particle_system.particles[particle_idx].render);
        --particle_idx;
    } while (particle_idx >= 0);
    particle_system.next_effect = 0;
    particle_system.effect_count = 0;
    particle_system.particle_count = 0;
    particle_system.floor_height = 0;
    particle_system.breath_enabled = ((uint16)0);
    particle_system.fire_wave_emitted = (uint8)0;
    particle_system.fire_effect = NULL;
    particle_system.previous_fire_effect = NULL;
    particle_system.taser.phase = ((uint16)0);
    particle_system.tracer_effect = NULL;
    particle_system.shell_effect = NULL;
    particle_system.snow_effect = NULL;
    particle_system.direction_pointer_flag = (uint8)0;
    for (idx = 0; idx < PARTICLE_LIGHT_COUNT; ++idx)
    {
        PARTICLE_POINT_SOURCE *light = &particle_point_sources[idx];
        EGSDisplayPointSourceInit(&light->source);
        frame_create(&light->frame);
        EGSDisplayPointSourceFrame(&light->source, light->frame);
        EGSDisplayPointSourceParams(&light->source, 100, 0x20FFFFFF);
    }
    SysPostMessage(16, 4, 65534, 65534, 0, 0, 0, 0);
}

PARTICLE_EFFECT *ParticlePoolAllocate(sint32 count, PARTICLE_EFFECT *existing)
{
    FUNCTION_MARKER(0x8004C0E8, "SCUS_942.40");
    PARTICLE_EFFECT *effect = existing;
    PARTICLE_EFFECT *pool, *candidate;
    uint32 effect_idx, attempts, allocated = 0, candidate_head, prev_head;
    sint32 capacity, idx, head = -1, tail = 0;
    if (!effect)
    {
        capacity = particle_system.effect_capacity;
        if (((sint16)particle_system.effect_count) < capacity && capacity > 0)
        {
            pool = particle_system.effects;
            attempts = 0;
            do
            {
                effect_idx = particle_system.next_effect + 1;
                particle_system.next_effect = (uint16)effect_idx;
                if (((sint16)(uint16)effect_idx) >= capacity)
                    particle_system.next_effect = 0;
                candidate = pool + ((sint16)particle_system.next_effect);
                candidate_head = candidate->head;
                ++attempts;
                if (candidate_head == 0xFFFFFFFF)
                {
                    effect = candidate;
                    break;
                }
            } while ((sint32)attempts < capacity);
        }
    }
    if (!effect)
        return 0;
    if (!(particle_emitter.flags & 0x100000))
    {
        if (count >= 9)
        {
            if ((sint32)((uint32)((sint32)(sint16)particle_system.particle_count) + (uint32)count) >= 129)
                count >>= 2;
        }
        if (count >= 4)
        {
            if ((sint32)((uint32)((sint32)(sint16)particle_system.particle_count) + (uint32)count) >= 121)
                count >>= 1;
        }
    }
    idx = ((sint32)(sint16)particle_system.next_particle);
    if (idx < 160)
    {
        do
        {
            if (particle_system.particles[idx].life == -32768)
            {
                if (head >= 0)
                    particle_system.particles[tail].next = (sint16)(uint16)idx;
                else
                    head = idx;
                ++allocated;
                particle_system.particle_count = (uint16)(particle_system.particle_count + 1);
                tail = idx;
                if (allocated == (uint32)count)
                    break;
            }
            ++idx;
        } while (idx < 160);
    }
    if (head < 0)
        return 0;
    if (existing)
    {
        prev_head = (uint16)effect->head;
        particle_system.particles[tail].next = (sint16)(uint16)prev_head;
    }
    else
    {
        particle_system.particles[tail].next = -1;
        particleGroupAdd(effect);
    }
    idx = ((sint32)(sint16)particle_system.next_particle);
    effect->head = (sint16)head;
    if (idx < tail)
        particle_system.next_particle = (uint16)tail;
    return effect;
}

PARTICLE_EFFECT *ParticleFindGroup(sint32 id)
{
    sint32 count, idx = 0;
    PARTICLE_EFFECT *effect;
    FUNCTION_MARKER(0x8004FCB4, "SCUS_942.40");
    count = particle_system.effect_capacity;
    if (count <= 0)
        return 0;
    effect = particle_system.effects;
    do
    {
        if (effect->head >= 0 && effect->owner_identity == id)
            return effect;
        ++idx;
        ++effect;
    } while (idx < count);
    return 0;
}

static sint32 ParticleFree(PARTICLE_EFFECT *effect, PARTICLE *particle, sint32 prev_idx, sint32 idx)
{
    FUNCTION_MARKER(0x8004BEDC, "SCUS_942.40");
    hd_effect_reset(&particle->render);
    CAMERA *camera = &game_camera;
    VIEW *view;
    uint32 next_idx, cursor;
    PARTICLE_EFFECT *fire;
    sint32 head;
    sint32 rewind;
    CameraGetDisplay(camera, &view);
    if (effect->update != 8)
    {
        if (effect->geometry != 4)
            EGSDisplayDeletePoly(view, &particle->visual.primitive);
        else if (effect->visible)
            EGSDisplayDeleteSprite(view, &particle->visual.sprite);
    }
    particle->life = (sint16)0x8000u;
    head = effect->head;
    particle_system.particle_count = (uint16)(particle_system.particle_count - 1);
    if (idx == head)
    {
        next_idx = ((uint16)particle->next);
        effect->head = (sint16)((uint16)next_idx);
        if (next_idx & 0x8000)
        {
            /* preserve the original second division of the effect slot */
            cursor = effect->pool_index / 52;
            effect->pending = (uint16)0;
            particle_system.next_effect = (uint16)cursor;
            effect->delay = (uint8)0;
            effect->visible = (uint8)0;
            effect->depth_bias = (uint8)0;
            fire = particle_system.fire_effect;
            effect->geometry = 5;
            if (fire == effect)
                particle_system.fire_effect = NULL;
            effect->owner_identity = (sint16)65535u;
            effect->size_limit = (uint8)255;
            effect->flags = 0;
            particleGroupDelete(effect);
        }
    }
    else
    {
        next_idx = ((uint16)particle->next);
        particle_system.particles[prev_idx].next = (sint16)(uint16)next_idx;
    }
    rewind = idx < ((sint16)particle_system.next_particle);
    particle->next = -1;
    if (rewind)
        particle_system.next_particle = (uint16)idx;
    return rewind;
}

void LevelSetDirectionPointerFlag(uint8 enabled)
{
    FUNCTION_MARKER(0x8005653C, "SCUS_942.40");
    particle_system.direction_pointer_flag = enabled;
}

void ParticleTaserSetTarget(GAME_OBJECT *unused, sint32 part_idx)
{
    FUNCTION_MARKER(0x8004D114, "SCUS_942.40");
    particle_system.taser.part_idx = (uint8)(part_idx < 0 ? 0 : (uint8)part_idx);
}

static void ParticleTaserGetDestination(GAME_OBJECT *actor, VEC4 *dst)
{
    ANIMATION *anim;
    FRAME **parts;
    const VEC4 *target_point, *sniper_point;
    uint32 part_idx, x, y, z, w, y_pos, aiming;
    sint32 target_idx;
    FUNCTION_MARKER(0x8004D134, "SCUS_942.40");
    if (actor && (anim = actor->animation) && (parts = anim->parts))
    {
        part_idx = particle_system.taser.part_idx;
        /* sf-taser-part-index-boundary repair */
        XASSERT(anim->master && anim->master->res && anim->master->res->part_count > 0 && part_idx < (uint32)anim->master->res->part_count && parts[part_idx]);
        if (!anim->master || !anim->master->res || anim->master->res->part_count <= 0 || part_idx >= (uint32)anim->master->res->part_count || !parts[part_idx])
        {
            DEBUG_OUTPUT(fputs("ParticleTaserGetDestination: selected part unavailable\n", stderr));
            abort();
        }
        dst->u[0] = parts[part_idx]->world.t[0];
        dst->u[1] = actor->animation->parts[part_idx]->world.t[1];
        z = actor->animation->parts[part_idx]->world.t[2];
        aiming = particle_system.taser.aim_mode;
        y_pos = 0 - dst->u[1];
        dst->u[1] = y_pos;
        dst->u[2] = z;
        if (!aiming)
        {
            y_pos -= 8;
            dst->u[1] = y_pos;
        }
        return;
    }
    if (particle_system.taser.aim_mode)
    {
        sniper_point = SniperGetTarget(&target_idx);
        x = sniper_point->u[0];
        y = sniper_point->u[1];
        z = sniper_point->u[2];
        w = sniper_point->u[3];
    }
    else
    {
        target_point = &particle_system.taser.source_actor->target->collision_position;
        x = target_point->u[0];
        y = target_point->u[1];
        z = target_point->u[2];
        w = target_point->u[3];
    }
    dst->u[0] = x;
    dst->u[1] = y;
    dst->u[2] = z;
    dst->u[3] = w;
}

uint32 ParticleTaser(const VEC4 *pos)
{
    sint32 target_id, dist;
    VEC3 dir;
    uint32 raw_dist;
    GAME_OBJECT *target = NULL;
    LEVEL_OBJECT_TABLE objects;
    uint32 aim_mode;
    ANIMATION *anim;
    FRAME *frame;
    uint32 part_idx = 0;
    uint32 axis;
    VEC4 endpoint;
    uint32 material, steps, y, z;
    PARTICLE_EFFECT *effect;
    FUNCTION_MARKER(0x8004D278, "SCUS_942.40");
    target_id = ((sint16)weapon_taser.target_identity);
    if (target_id >= 0)
    {
        objects = level_object_table();
        target = level_object_from(objects, target_id)->actor;
    }
    WeaponGetTip(player_actor, &particle_system.taser.origin.xyz);
    aim_mode = player_aim.mode;
    particle_system.taser.source_actor = player_actor;
    particle_system.taser.aim_mode = ((uint8)aim_mode);
    if (target)
    {
        anim = target->animation;
        part_idx = particle_system.taser.part_idx;
        /* sf-taser-part-index-boundary repair */
        XASSERT(anim && anim->parts && anim->master && anim->master->res && anim->master->res->part_count > 0 && part_idx < (uint32)anim->master->res->part_count && anim->parts[part_idx]);
        if (!anim || !anim->parts || !anim->master || !anim->master->res || anim->master->res->part_count <= 0 || part_idx >= (uint32)anim->master->res->part_count || !anim->parts[part_idx])
        {
            DEBUG_OUTPUT(fputs("ParticleTaser: required target part unavailable\n", stderr));
            abort();
        }
        endpoint.u[0] = anim->parts[part_idx]->world.t[0];
        for (axis = 1; axis < 3; ++axis)
        {
            frame = (target->animation)->parts[part_idx];
            endpoint.u[axis] = frame->world.t[axis];
        }
        endpoint.u[1] = 0 - endpoint.u[1];
    }
    else
        for (axis = 0; axis < 4; ++axis)
        {
            endpoint.u[axis] = pos->u[axis];
        }
    dir.v[0] = particle_system.taser.origin.u[0] - endpoint.u[0];
    z = particle_system.taser.origin.u[2];
    dir.v[1] = particle_system.taser.origin.u[1] - endpoint.u[1];
    dir.v[2] = z - endpoint.u[2];
    GTEMath_VectorNormal(&dir, &dir);
    EGSGeometry_GetFuzzyDistancePoint2Point(&particle_system.taser.origin.xyz, &endpoint.xyz, &raw_dist);
    dist = raw_dist;
    particle_system.taser.width = (sint16)(uint16)((uint16)(dist < 2561 ? dist / 20 : 128));
    particle_system.taser.direction.u[0] = (sint32)(0u - dir.v[0]) >> 4;
    particle_system.taser.direction.u[1] = (sint32)(0u - dir.v[1]) >> 4;
    steps = dist >> 8;
    particle_system.taser.propagation_steps = (sint16)(uint16)((uint16)steps);
    particle_system.taser.direction.u[2] = (sint32)(0u - dir.v[2]) >> 4;
    if (steps & 0x8000)
        particle_system.taser.propagation_steps = ((uint16)0);
    steps = (uint16)particle_system.taser.propagation_steps;
    particle_emitter.flags = 0x100000;
    particle_system.taser.steps_remaining = (sint16)(uint16)((uint16)steps);
    if (target)
        endpoint.u[3] = 0;
    ParticleInitEmitterPoint(&endpoint);
    ParticleInitLifeColor(1, 0xFFFFFF);
    ParticleInitDirection(&particle_system.taser.direction, 0, 0);
    effect = ParticlePoolAllocate(32, 0);
    if (effect)
    {
        effect->scale = (uint8)10;
        effect->update = 5;
        effect->parameter = (sint16)0;
        effect->acceleration = (sint16)0;
        effect->geometry = 3;
        ParticleStart(effect, 32);
        effect->delay = (uint8)0;
        effect->depth_bias = (uint8)251;
        y = particle_system.taser.origin.u[1];
        z = particle_system.taser.origin.u[2];
        particle_system.taser.destination.u[0] = particle_system.taser.origin.u[0];
        particle_system.taser.destination.u[1] = y;
        particle_system.taser.destination.u[2] = z;
        particle_system.taser.destination.u[3] = particle_system.taser.origin.u[3];
        particle_system.taser.phase = ((uint16)1);
        particle_system.taser_effect = effect;
        frame_set_position(particle_point_sources[PARTICLE_LIGHT_EFFECT].frame, 0, &particle_system.taser.origin.xyz);
        EGSDisplayPointSourceParams(&particle_point_sources[PARTICLE_LIGHT_EFFECT].source, 100, 0xFF0000);
        if (particle_point_sources[PARTICLE_LIGHT_EFFECT].source.node == NULL)
            EGSDisplayPointSourceOn(&particle_point_sources[PARTICLE_LIGHT_EFFECT].source);
    }
    material = player_actor->target->material;
    particle_system.taser.material = ((uint8)material);
    return material;
}

static sint32 taser_particle_divide(sint32 numerator, sint32 denominator)
{
    if (!denominator)
        _break(7, 0);
    if (denominator == -1 && numerator == (sint32)0x80000000)
        _break(6, 0);
    return numerator / denominator;
}

static uint32 taser_particle_product_shift(uint32 left, uint32 right)
{
    return (uint32)((sint32)(left * right) >> 12);
}

static void ParticleUpdateTaser(void)
{
    static const VEC4 cloud_vel = {
        .u = {0, 0, 0, 0}
    };
    GAME_OBJECT *target = NULL;
    VEC4 point, prev_point;
    VEC3 proj;
    VEC4 vel;
    VEC3 dir;
    sint32 phase_state, player_id;
    uint32 segment_idx = 0;
    PARTICLE *particle;
    VEC3 centre;
    uint32 axis, light_roll, elapsed, life, taper_shift, wave_sum, emit_cloud, intensity = 100;
    uint32 origin_x, weighted_origin, weighted_dest, pulse_sin, origin_product, dest_product, radial_sin, radial_cos, arch_sin, arch_base, ripple_sin;
    PARTICLE_EFFECT *tip_effect;
    uint32 arch_phase = 512, arch_step = 32, ripple_phase, radial_phase, ripple_step;
    uint32 arch_amplitude, ripple_amplitude, local_arch, local_ripple, radial_amplitude, arch_offset, ripple_offset, rgb;
    sint32 idx, target_id, next_idx, prev_idx = 0, steps_left, steps_total, width, light_radius, order_depth, floor_y, count;
    FUNCTION_MARKER(0x8004D5C4, "SCUS_942.40");
    if (particle_system.taser.phase != 3 && (sint16)particle_system.taser.source_actor->parameters->health <= 0)
        particle_system.taser.phase = ((uint16)3);
    target_id = ((sint16)weapon_taser.target_identity);
    if (target_id >= 0)
        target = level_object_at(target_id)->actor;
    if (particle_system.taser.phase != 3)
        ParticleTaserGetDestination(target, &particle_system.taser.destination);
    for (axis = 0; axis < 3; ++axis)
    {
        dir.v[axis] = particle_system.taser.origin.u[axis] - particle_system.taser.destination.u[axis];
    }
    GTEMath_VectorNormal(&dir, &dir);
    for (axis = 0; axis < 3; ++axis)
    {
        particle_system.taser.direction.u[axis] = (sint32)(0u - dir.v[axis]) >> 4;
    }
    light_radius = ((uint32)randPSX()) % 64 + 90;
    light_roll = randPSX();
    EGSDisplayPointSourceParams(&particle_point_sources[PARTICLE_LIGHT_EFFECT].source, (sint16)light_radius, ((light_roll & 127) + 127) << 16);
    idx = particle_system.taser_effect->head;
    steps_left = particle_system.taser.steps_remaining;
    for (axis = 0; axis < 4; ++axis)
    {
        point.u[axis] = particle_system.taser.origin.u[axis];
    }
    if (steps_left > 0)
    {
        steps_left = (sint16)(steps_left - 1);
        origin_x = particle_system.taser.origin.u[0];
        steps_total = particle_system.taser.propagation_steps;
        elapsed = steps_total - (uint32)steps_left;
        for (axis = 0; axis < 3; ++axis)
        {
            weighted_origin = taser_particle_divide((sint32)(steps_left * (axis ? particle_system.taser.origin.u[axis] : origin_x)), steps_total);
            weighted_dest = taser_particle_divide((sint32)(elapsed * particle_system.taser.destination.u[axis]), steps_total);
            centre.u[axis] = weighted_origin + weighted_dest;
        }
        arch_step = taser_particle_divide((sint32)(32 * elapsed), steps_total);
        width = particle_system.taser.width;
        particle_system.taser.steps_remaining = (sint16)(uint16)((uint16)steps_left);
        particle_system.taser.ripple_amplitude = 0;
        particle_system.taser.pulse_phase = 0;
        ripple_amplitude = 0;
        arch_amplitude = 2u * width;
        phase_state = particle_system.taser.phase;
        particle_system.taser.arch_amplitude = arch_amplitude;
        particle_system.taser.initial_arch = ((uint16)arch_amplitude);
        for (axis = 0; axis < 3; ++axis)
        {
            particle_system.taser.destination.u[axis] = centre.u[axis];
        }
        if (phase_state == 3)
            particle_system.taser.steps_remaining = ((uint16)0);
        else if (steps_left <= 0)
        {
            particle_system.taser.ripple_amplitude = width;
            if (!(((uint32)randPSX()) & 1))
                particle_system.taser.ripple_amplitude = 0 - particle_system.taser.ripple_amplitude;
            player_id = player_actor_index;
            particle_system.taser.phase = ((uint16)2);
            NPCSoundGobj(1, player_id, &particle_system.taser.destination.xyz, 480);
        }
    }
    else
    {
        if (particle_system.taser.phase == 1)
        {
            player_id = player_actor_index;
            particle_system.taser.phase = ((uint16)2);
            NPCSoundGobj(1, player_id, &particle_system.taser.destination.xyz, 480);
        }
        if ((sint32)particle_system.taser.arch_amplitude > 0)
            particle_system.taser.arch_amplitude -= (sint32)particle_system.taser.arch_amplitude >> 4;
        if ((sint32)particle_system.taser.ripple_amplitude > 0)
            particle_system.taser.ripple_amplitude -= (sint32)particle_system.taser.arch_amplitude >> 4;
        pulse_sin = rsin((sint32)particle_system.taser.pulse_phase);
        arch_amplitude = taser_particle_product_shift(particle_system.taser.arch_amplitude, pulse_sin);
        pulse_sin = rsin((sint32)particle_system.taser.pulse_phase);
        ripple_amplitude = taser_particle_product_shift(particle_system.taser.ripple_amplitude, pulse_sin);
        particle_system.taser.pulse_phase += (uint32)((sint32)((uint32)(particle_system.taser.width >> 1) << 12) / 360);
    }
    ripple_phase = (game_update_clock & 127) * (128 - particle_system.taser.width / 2);
    radial_phase = ripple_phase;
    ripple_step = (sint32)((uint32)(particle_system.taser.width >> 2) << 12) / 360;
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        next_idx = particle->next;
        if (particle_system.taser.phase == 3)
        {
            life = ((uint16)particle->life) - 1;
            particle->life = (sint16)((uint16)life);
            if ((uint16)life)
                prev_idx = idx;
            else
            {
                ParticleFree(particle_system.taser_effect, particle, prev_idx, idx);
                particle_system.taser.ripple_amplitude = 256;
            }
        }
        if (particle->life != -32768)
        {
            local_arch = arch_amplitude;
            if ((sint32)segment_idx < 8)
                local_ripple = taser_particle_divide((sint32)ripple_amplitude, (sint32)(8 - segment_idx));
            else if ((sint32)segment_idx >= 30 && particle_system.taser.phase == 2)
            {
                taper_shift = 2 * (segment_idx - 29);
                local_arch = (sint32)arch_amplitude >> (taper_shift & 31);
                local_ripple = (sint32)ripple_amplitude >> (taper_shift & 31);
            }
            else
                local_ripple = ripple_amplitude;
            for (axis = 0; axis < 3; ++axis)
            {
                origin_product = (31 - segment_idx) * particle_system.taser.origin.u[axis];
                dest_product = segment_idx * particle_system.taser.destination.u[axis];
                centre.u[axis] = (uint32)((sint32)origin_product / 31) + (uint32)((sint32)dest_product / 31);
            }
            for (axis = 0; axis < 4; ++axis)
            {
                prev_point.u[axis] = point.u[axis];
            }
            arch_phase += arch_step;
            radial_amplitude = (sint32)local_ripple / 16;
            radial_sin = rsin((sint32)radial_phase);
            point.u[0] = centre.u[0] + taser_particle_product_shift(radial_amplitude, radial_sin);
            radial_cos = rcos((sint32)radial_phase);
            point.u[2] = centre.u[2] + taser_particle_product_shift(radial_amplitude, radial_cos);
            arch_sin = rsin((sint32)arch_phase);
            arch_base = rsin(512);
            arch_offset = taser_particle_product_shift(local_arch, arch_sin - arch_base);
            ripple_sin = rsin((sint32)ripple_phase);
            ripple_offset = taser_particle_product_shift(local_ripple, ripple_sin);
            point.u[1] = centre.u[1] + arch_offset + (sint32)ripple_offset / 16;
            ripple_phase += ripple_step;
            radial_phase += 2 * ripple_step;
            rgb = 65793 * intensity;
            particle->visual.primitive.packet.line_g.p[0].rgbc.rgbc = ((rgb & 0xFF000000) ? rgb & 0xFFFFFF : rgb) | 0x50000000;
            wave_sum = arch_offset + ripple_offset;
            if ((sint32)wave_sum > 0)
            {
                intensity = wave_sum + 100;
                if ((sint32)intensity >= 201)
                    intensity = 255;
            }
            else
                intensity = ((sint32)wave_sum >> 1) + 100u;
            if ((sint32)intensity < 0)
                intensity = 0;
            particle->visual.primitive.packet.line_g.p[1].rgbc.rgbc = 65793 * intensity;
            EGSDisplayTransformWorldToScreen(&prev_point.xyz, &proj);
            if ((sint32)proj.u[2] > 0)
            {
                particle->visual.primitive.packet.line_g.p[0].xy.xy = (uint16)proj.u[0] - (proj.u[1] << 16);
                EGSDisplayTransformWorldToScreen(&point.xyz, &proj);
                if ((sint32)proj.u[2] > 0)
                {
                    particle->visual.primitive.packet.line_g.p[1].xy.xy = (uint16)proj.u[0] - (proj.u[1] << 16);
                    order_depth = ((sint32)proj.u[2] >> 2) - ((sint32)proj.u[2] >> 4) + ((sint8)particle_system.taser_effect->depth_bias) - 16;
                    particle->visual.primitive.depth = (order_depth < 0 ? 0 : (uint32)order_depth);
                    particle_line_capture(particle, &prev_point.xyz, &point.xyz, NULL);
                    goto ribbon_projected;
                }
            }
            particle->visual.primitive.packet.line_g.p[1].xy.xy = 0x04000400;
            particle->visual.primitive.packet.line_g.p[0].xy.xy = 0x04000400;
        ribbon_projected:
            prev_idx = idx;
        }
        idx = next_idx;
        ++segment_idx;
    }
    if (particle_system.taser_effect->head < 0)
    {
        particle_system.taser.phase = ((uint16)0);
        return;
    }
    if (particle_system.taser.phase != 2)
        return;
    emit_cloud = target ? game_update_clock & 1 : particle_system.taser.width >= 65;
    if (particle_system.taser.material == 25)
        return;
    if (!emit_cloud)
    {
        tip_effect = ParticleHitWall(-1, &point, &particle_system.taser.direction, 0xFFC8C8);
    }
    else
    {
        for (axis = 0; axis < 4; ++axis)
        {
            vel.u[axis] = cloud_vel.u[axis];
        }
        if (target)
        {
            floor_y = particle_system.taser.destination.u[1] - 96;
            if (particle_system.floor_height < floor_y)
                floor_y = particle_system.floor_height;
            count = (randPSX() & 1) + 1;
        }
        else
        {
            floor_y = particle_system.floor_height;
            count = (randPSX() & 3) + 3;
        }
        particle_emitter.flags = 64;
        ParticleInitEmitterPoint(&particle_system.taser.destination);
        ParticleInitLifeColorFade(24, 0xFFC8C8);
        ParticleInitDirection(&vel.xyz, 2047, 0);
        tip_effect = ParticlePoolAllocate(count, 0);
        if (!tip_effect)
            return;
        tip_effect->scale = (uint8)3;
        tip_effect->acceleration = (sint16)((uint16)-10518);
        tip_effect->parameter = (sint16)((uint16)floor_y);
        tip_effect->update = 9;
        tip_effect->geometry = 0;
        ParticleStart(tip_effect, count);
    }
    if (tip_effect)
    {
        tip_effect->depth_bias = ((uint8)-5);
        tip_effect->size_limit = (uint8)3;
    }
}

static sint32 ParticleUpdateMovement(PARTICLE_EFFECT *effect, PARTICLE *particle)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 flags, coord, vy, vx, vz, motion_step, actor_id, axis, roll, bounce_shift;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *motion;
    sint32 life, half_life, quarter_life;
    FUNCTION_MARKER(0x80054FBC, "SCUS_942.40");
    flags = effect->flags;
    if (!(flags & 0x80))
        particle->life = (sint16)((uint16)(((uint16)particle->life) - 1u));
    life = particle->life;
    if (!life)
        return 0;
    if (life < effect->half_life)
    {
        particle->colour -= effect->state;
    }
    if (effect->flags & 0x20000)
    {
        actor_id = (uint32)((sint16)effect->phase);
        objects = level_object_table();
        actor = level_object_from(objects, actor_id)->actor;
        motion = actor->movement;
        for (axis = 0; axis < 3; ++axis)
        {
            motion_step = motion->translation.cur[1].u[axis];
            coord = particle->position.u[axis];
            particle->position.u[axis] = coord + ((sint32)motion_step >> 12);
        }
    }
    particle->position.u[1] = particle->position.u[1] + ((sint32)particle->velocity.u[1] < 0 ? 0u - ((sint32)(0 - particle->velocity.u[1]) >> 12) : (uint32)((sint32)particle->velocity.u[1] >> 12));
    vz = particle->velocity.u[2];
    particle->position.u[0] += particle->velocity.u[0];
    particle->position.u[2] += vz;
    if (flags & 0x4000)
    {
        particle->position.u[0] += (uint32)((sint32)particle_system.wind_x >> 5);
        particle->position.u[2] += (uint32)((sint32)particle_system.wind_z >> 5);
    }
    particle->velocity.u[1] += effect->acceleration;
    if (flags & 0x10)
    {
        vx = particle->velocity.u[0];
        vz = particle->velocity.u[2];
        vx -= (uint32)((sint32)(vx + 1) >> 4);
        vz -= (uint32)((sint32)(vz + 1) >> 4);
        particle->velocity.u[0] = vx;
        particle->velocity.u[2] = vz;
    }
    if (flags & 0x20 || (sint32)particle->position.u[1] >= effect->parameter)
        return 1;
    if (flags & 0x80)
        return 0;
    if (flags & 0x40)
    {
        life = particle->life;
        roll = randPSX();
        vx = particle->velocity.u[0];
        half_life = life >> 1;
        vx = ((sint32)vx >> 1) + (roll & life) - (uint32)half_life;
        particle->velocity.u[0] = vx;
        roll = randPSX();
        vz = particle->velocity.u[2];
        vz = ((sint32)vz >> 1) + (roll & life) - (uint32)half_life;
        particle->velocity.u[2] = vz;
        bounce_shift = (randPSX() & 1) + 1;
        roll = randPSX();
        quarter_life = life >> 2;
        vy = (sint32)particle->velocity.u[1] >> bounce_shift;
        if ((sint32)vy < 0)
            vy = 0 - vy;
        vy += (roll & half_life) - quarter_life;
        particle->velocity.u[1] = vy;
        particle->position.u[1] = effect->parameter;
    }
    else
    {
        particle->position.u[1] = effect->parameter;
        particle->velocity.u[0] = 0;
        particle->velocity.u[1] = 0;
        particle->velocity.u[2] = 0;
    }
    return 1;
}

static sint32 ParticleUpdate(uint32 breath_enabled)
{
    FUNCTION_MARKER(0x80055F60, "SCUS_942.40");
    uint32 order_idx, light_active;
    VEC3 blast_pos, view_dir;
    CAMERA *camera;
    VIEW *view;
    uint8 *order;
    PARTICLE *sound_particle;
    PARTICLE_EFFECT *effect;
    particle_system.sound_particle = NULL;
    if (breath_enabled && (sint16)player_actor->parameters->health > 0)
    {
        uint32 allowed = 1;
        if (player_aim.mode)
        {
            allowed = player_weapon_kind - 12 >= 2 && player_weapon_kind != 18;
        }
        if (allowed)
        {
            uint32 player_id = player_actor_index;
            if ((scene_update_clock + 4 * player_id & 31) == 0)
            {
                ParticleBreath(player_id);
            }
        }
    }
    DamagePacketUpdate();
    ParticleUpdateFireLight();
    if (((sint16)particle_system.effect_count) > 0)
    {
        order = particle_system.order;
        order_idx = 0;
        if (order[0] != 255)
        {
            do
            {
                effect = particle_system.effects + (uint32)order[order_idx];
                if (effect->head >= 0)
                {
                    if (effect->delay)
                    {
                        if (effect->update == 8)
                            ParticleUpdateGrenadeLauncher(effect);
                    }
                    else if (((sint16)effect->pending))
                    {
                        if (effect->update == 8)
                        {
                            sint32 source_id;
                            sint32 particle_idx;
                            blast_pos.u[0] = effect->position.v[0];
                            source_id = effect->source_identity;
                            blast_pos.u[1] = effect->position.v[1];
                            blast_pos.u[2] = effect->position.v[2];
                            particle_idx = effect->head;
                            ParticleFree(effect, &particle_system.particles[particle_idx], 0, particle_idx);
                            light_active = (particle_point_sources[PARTICLE_LIGHT_EFFECT].source.node != NULL);
                            --order_idx;
                            if (light_active)
                                EGSDisplayPointSourceOff(&particle_point_sources[PARTICLE_LIGHT_EFFECT].source);
                            DamageExplosion(source_id, &blast_pos, 1);
                        }
                        effect->pending = (uint16)0;
                    }
                }
                order = particle_system.order;
                ++order_idx;
            } while (order[order_idx] != 255);
        }
        if (particle_system.taser.phase)
        {
            if (!player_aim.mode)
                WeaponGetTip(player_actor, &particle_system.taser.origin.xyz);
            else
            {
                GAME_OBJECT *actor = player_actor;
                uint32 y, z, reference_y, reference_z;
                particle_system.taser.origin.u[0] = actor->animation->parts[11]->world.t[0];
                y = actor->animation->parts[11]->world.t[1];
                particle_system.taser.origin.u[1] = y;
                z = actor->animation->parts[11]->world.t[2];
                y = 0 - y;
                particle_system.taser.origin.u[1] = y;
                particle_system.taser.origin.u[2] = z;
                reference_y = actor->animation->parts[5]->world.t[1];
                reference_z = actor->animation->parts[5]->world.t[2];
                reference_y = 0 - reference_y;
                particle_system.taser.origin.u[0] += particle_system.taser.origin.u[0] - actor->animation->parts[5]->world.t[0];
                particle_system.taser.origin.u[2] = z + (z - reference_z);
                particle_system.taser.origin.u[1] = y - 64;
            }
            frame_set_position(particle_point_sources[PARTICLE_LIGHT_EFFECT].frame, 0, &particle_system.taser.destination.xyz);
        }
        {
            uint32 player_id = player_actor_index;
            sint32 height = level_object_at(player_id)->actor->movement->floor_height;
            if (height >= -31999)
                particle_system.floor_height = (sint16)(uint16)height;
        }
        if (sniper_camera.view->flags & 1)
            camera = &sniper_camera;
        else
            camera = &game_camera;
        CameraGetDisplay(camera, &particle_system.view);
        order_idx = 0;
        camera = &game_camera;
        view_dir.u[0] = camera->view->frame->world.m[0][2];
        view_dir.u[1] = camera->view->frame->world.m[1][2];
        view_dir.u[1] = 0 - view_dir.u[1];
        view = particle_system.view;
        view_dir.u[2] = camera->view->frame->world.m[2][2];
        particle_system.camera_tilt = (sint16)(uint16)((sint32)view_dir.u[1] < 0 ? 0 - view_dir.u[1] : view_dir.u[1]);
        view_set_world_matrix(view);
        order = particle_system.order;
        if (order[0] != 255)
        {
            do
            {
                uint32 id;
                order = particle_system.order;
                id = order[order_idx];
                effect = particle_system.effects + id;
                if (effect->head >= 0)
                {
                    if (!effect->delay)
                        ssUpdateAndDisplay(effect);
                    else
                        effect->delay = (uint8)(effect->delay - 1);
                }
                order = particle_system.order;
                if (id == order[order_idx])
                    ++order_idx;
            } while (order[order_idx] != 255);
        }
        sound_particle = particle_system.sound_particle;
        if (sound_particle)
            SysPlaySong(2, 23, 0, &sound_particle->position.xyz);
    }
    return SysPostMessage(16, 4, 65534, 65534, 0, 0, 0, 0);
}

static void ParticleUpdateLineMeter(PARTICLE_EFFECT *effect)
{
    PARTICLE *particle;
    uint32 axis, actor_id, motion_step, coord, order_depth, tail_colour, colour;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *motion;
    VEC3 proj, render_tail;
    LEVEL_OBJECT_TABLE objects;
    sint32 idx, next_idx, prev_idx = 0;
    FUNCTION_MARKER(0x80055298, "SCUS_942.40");
    idx = effect->head;
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        next_idx = particle->next;
        if (effect->flags & 0x10000)
        {
            actor_id = (uint32)((sint16)effect->phase);
            objects = level_object_table();
            actor = level_object_from(objects, actor_id)->actor;
            motion = actor->movement;
            if (motion)
            {
                for (axis = 0; axis < 3; ++axis)
                {
                    motion_step = motion->translation.cur[1].u[axis];
                    coord = particle->position.u[axis];
                    particle->position.u[axis] = coord + ((sint32)motion_step >> 13);
                }
            }
        }
        render_tail = particle->position.xyz;
        EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
        if ((sint32)proj.u[2] <= 0 || !ParticleUpdateMovement(effect, particle))
            goto remove_particle;
        particle->visual.primitive.packet.line_g.p[1].xy.xy = (uint16)proj.u[0] - (proj.u[1] << 16);
        order_depth = ((sint32)proj.u[2] >> 2) - ((sint32)proj.u[2] >> 4);
        order_depth += (uint32)((sint8)effect->depth_bias) - 16;
        particle->visual.primitive.depth = ((sint32)order_depth < 0 ? 0 : order_depth);
        EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
        if ((sint32)proj.u[2] <= 0)
            goto remove_particle;
        colour = particle->colour;
        if (effect->flags & 2 && !(game_update_clock + idx & 15))
            colour = 0xFFFFFF;
        particle->visual.primitive.packet.line_g.p[0].xy.xy = (uint16)proj.u[0] - (proj.u[1] << 16);
        if (colour & 0xFF000000)
            colour &= 0xFFFFFF;
        particle->visual.primitive.packet.line_g.p[0].rgbc.rgbc = colour | 0x50000000;
        tail_colour = particle->colour;
        if (effect->flags & 0x400)
            tail_colour = (tail_colour & 0xFEFEFE) >> 1;
        particle->visual.primitive.packet.line_g.p[1].rgbc.rgbc = tail_colour;
        prev_idx = idx;
        if (effect->flags & 0x200)
            particle->visual.primitive.packet.line_g.p[0].rgbc.code = (uint8)(particle->visual.primitive.packet.line_g.p[0].rgbc.code | 2);
        particle_line_capture(particle, &particle->position.xyz, &render_tail, NULL);
        idx = next_idx;
        continue;
    remove_particle:
        ParticleFree(effect, particle, prev_idx, idx);
        idx = next_idx;
    }
}

sint32 ParticleFindFloor(sint32 height)
{
    uint32 mode, count, index;
    sint32 boundary;
    FUNCTION_MARKER(0x800511A0, "SCUS_942.40");
    mode = level_metadata.selected_level;
    if (mode >= 21)
        return particle_system.floor_height;
    count = particle_floor_levels[mode].count;
    for (index = 0; index < count; ++index)
    {
        boundary = particle_floor_levels[mode].heights[index];
        if (boundary - 128 < height)
            return boundary - 96;
    }
    return height;
}

static void ParticleUpdateTracer(PARTICLE_EFFECT *effect)
{
    PARTICLE *particle;
    uint32 life, order_depth, x, dx, y, tail_step_z, vy, head_step_z, dy;
    VEC3 point, proj;
    uint32 end_x, end_y, end_z;
    sint32 idx, next_idx, prev_idx = 0;
    FUNCTION_MARKER(0x800558C0, "SCUS_942.40");
    idx = effect->head;
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        life = ((uint16)particle->life);
        next_idx = particle->next;
        life -= 1;
        particle->life = (sint16)((uint16)life);
        if (!(uint16)life)
        {
            ParticleFree(effect, particle, prev_idx, idx);
            idx = next_idx;
            continue;
        }
        point.u[0] = particle->vertices[0].endpoint.v[0];
        point.u[1] = particle->vertices[0].endpoint.v[1];
        point.u[2] = particle->vertices[0].endpoint.v[2];
        EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
        if ((sint32)proj.u[2] <= 0)
            goto clipped;
        particle->visual.primitive.packet.line_g.p[1].xy.xy = (uint16)proj.u[0] - (proj.u[1] << 16);
        EGSDisplayTransformWorldToScreen(&point, &proj);
        if ((sint32)proj.u[2] <= 0)
            goto clipped;
        particle->visual.primitive.packet.line_g.p[0].xy.xy = (uint16)proj.u[0] - (proj.u[1] << 16);
        order_depth = ((sint32)proj.u[2] >> 2) - ((sint32)proj.u[2] >> 4);
        order_depth += (uint32)((sint8)effect->depth_bias) - 16;
        particle->visual.primitive.depth = ((sint32)order_depth < 0 ? 0 : order_depth);
        particle_line_capture(particle, &point, &particle->position.xyz, NULL);
        particle->render.line.additive = 1;
        goto move_particle;
    clipped:
        particle->visual.primitive.packet.line_g.p[1].xy.xy = 0x04000400;
        particle->visual.primitive.packet.line_g.p[0].xy.xy = 0x04000400;
    move_particle:
        x = particle->position.u[0];
        x += particle->velocity.u[0];
        dx = particle->velocity.u[0];
        particle->position.u[0] = x;
        end_x = ((uint16)particle->vertices[0].endpoint.v[0]);
        vy = particle->velocity.u[1];
        particle->vertices[0].endpoint.v[0] = (sint16)((uint16)(end_x + dx));
        dy = (sint32)vy < 0 ? 0u - ((sint32)(0 - vy) >> 12) : (uint32)((sint32)vy >> 12);
        y = particle->position.u[1];
        end_y = ((uint16)particle->vertices[0].endpoint.v[1]);
        tail_step_z = particle->velocity.u[2];
        y += dy;
        particle->vertices[0].endpoint.v[1] = (sint16)((uint16)(end_y + dy));
        head_step_z = particle->velocity.u[2];
        prev_idx = idx;
        particle->position.u[1] = y;
        end_z = ((uint16)particle->vertices[0].endpoint.v[2]);
        particle->position.u[2] += head_step_z;
        particle->vertices[0].endpoint.v[2] = (sint16)((uint16)(end_z + tail_step_z));
        idx = next_idx;
    }
    if (effect->head < 0)
        particle_system.tracer_effect = NULL;
}

uint32 ParticleNPCFireFade(sint16 id)
{
    PARTICLE_EFFECT *effect;
    uint32 state_bits, burn_roll, durations;
    FUNCTION_MARKER(0x800504CC, "SCUS_942.40");
    effect = ParticleFindGroup((sint32)((sint16)((uint16)id | 0x4000u)));
    if (!effect)
        return 0;
    if ((sint32)effect->state < 0)
    {
        state_bits = 0xFF00;
        if ((effect->state & 0xFF00) != state_bits)
            return state_bits;
    }
    state_bits = 0x80000000;
    if ((id & 0xFFFu) == player_actor_index)
    {
        state_bits |= 31;
        effect->state = state_bits;
        return state_bits;
    }
    burn_roll = randPSX();
    durations = ((burn_roll & 31) + 10) << 8 | (randPSX() & 31) + 10;
    effect->state = durations | 0x80000000;
    return state_bits;
}

sint32 ParticleFireHide(sint16 id)
{
    PARTICLE_EFFECT *effect;
    PARTICLE *particle;
    sint32 idx, next_idx;
    FUNCTION_MARKER(0x80050078, "SCUS_942.40");
    effect = ParticleFindGroup(id);
    if (!effect)
        return 0;
    idx = effect->head;
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        next_idx = particle->next;
        ParticleFree(effect, particle, 0, idx);
        idx = next_idx;
    }
    effect->owner_identity = (sint16)0xFFFFu;
    return -1;
}

sint32 taser_fade(void)
{
    uint32 slot, group_id;
    PARTICLE_EFFECT *effect;
    FUNCTION_MARKER(0x8004D044, "SCUS_942.40");
    for (slot = 0; slot < 4; ++slot)
    {
        group_id = (sint32)((sint16)weapon_taser.target_identity);
        group_id |= slot << 12 | 0x4000;
        effect = ParticleFindGroup((sint32)group_id);
        if (effect)
        {
            effect->state = (randPSX() & 31u) << 16 | 0x8000FF00;
        }
    }
    return 0;
}

sint32 ParticleTaserRetract(void)
{
    uint32 light_active;
    FUNCTION_MARKER(0x8004D0CC, "SCUS_942.40");
    if (particle_system.taser.phase == 3)
        return 3;
    light_active = (particle_point_sources[PARTICLE_LIGHT_EFFECT].source.node != NULL);
    particle_system.taser.phase = ((uint16)3);
    if (light_active)
        return (sint32)EGSDisplayPointSourceOff(&particle_point_sources[PARTICLE_LIGHT_EFFECT].source);
    return 3;
}

static uint32 uv_divide(uint32 product, sint32 denominator)
{
    if (!denominator)
        _break(7, 0);
    if (denominator == -1 && product == 0x80000000)
        _break(6, 0);
    return (uint32)((sint32)product / denominator);
}

uint32 particleGlassTexture(RENDER_PRIMITIVE *prim, sint32 x0, sint32 y0, sint32 x1, sint32 y1, sint32 x2, sint32 y2)
{
    uint32 xs[3] = {(uint32)x0, (uint32)x1, (uint32)x2};
    uint32 ys[3] = {(uint32)y0, (uint32)y1, (uint32)y2};
    uint32 idx, scale_y, u, v, base_u, page = 0, texture_u = 0;
    FUNCTION_MARKER(0x80051E08, "SCUS_942.40");
    for (idx = 0; idx < 3; ++idx)
    {
        u = uv_divide((xs[idx] - particle_system.glass_texture.origin_x) * particle_system.glass_texture.scale_x, particle_system.glass_texture.span_x);
        scale_y = particle_system.glass_texture.scale_y;
        v = uv_divide((ys[idx] - particle_system.glass_texture.origin_y) * scale_y, particle_system.glass_texture.span_y);
        base_u = particle_system.glass_texture.texture_x;
        if (idx == 1)
            prim->packet.ft3.p[0].attr = particle_system.glass_texture.clut;
        else if (idx == 2)
            prim->packet.ft3.p[1].attr = particle_system.glass_texture.tpage;
        v = particle_system.glass_texture.texture_y + scale_y - v;
        if (!idx)
            page = particle_system.glass_texture.tpage & 31;
        texture_u = (base_u + u - ((page >= 16 ? page - 16 : page) << 6)) << 1;
        prim->packet.ft3.p[idx].uv.u = (uint8)texture_u;
        prim->packet.ft3.p[idx].uv.v = (uint8)v;
    }
    PARTICLE *particle = particle_visual_owner(prim);
    if (particle)
    {
        uint32 u = ((uint32)particle_system.glass_texture.texture_x - ((particle_system.glass_texture.tpage & 15u) << 6)) * 2u;
        uint32 v = (uint16)particle_system.glass_texture.texture_y & 255u;
        hd_effect_image(&particle->render, u, v, ((uint32)(uint16)particle_system.glass_texture.scale_x + 1u) * 2u, (uint32)(uint16)particle_system.glass_texture.scale_y + 1u);
    }
    return texture_u;
}

static void ParticleDisplayPolyWorld(PARTICLE_EFFECT *effect)
{
    VEC3 pos, proj;
    VECTORF render_vertices[3];
    uint32 xy[3], colour, plane, idx, centre_coord, plane_coord, order_depth, code;
    sint32 particle_idx, prev_idx, angle, trig, plane_offset, radial_product, depth;
    uint32 clipped;
    PARTICLE *particle;
    RGBC *packet_colour;
    FUNCTION_MARKER(0x800549DC, "SCUS_942.40");
    prev_idx = 0;
    particle_idx = effect->head;
    xy[2] = 0x7FFFFFFF;
    while (particle_idx >= 0)
    {
        particle = &particle_system.particles[particle_idx];
        angle = ((sint16)particle->phase);
        if (particle->life <= 0)
            goto next_particle;
        if (particle->life < effect->half_life)
        {
            particle->colour -= effect->state;
        }
        colour = particle->colour;
        plane = effect->visible;
        if (plane == 3 || plane == 6)
        {
            clipped = 0;
            for (idx = 0; idx < 3; ++idx)
            {
                trig = rcos(angle + particle->vertices[idx].polar.angle);
                radial_product = (uint32)(sint32)particle->vertices[idx].polar.radial.radius * (uint32)trig;
                centre_coord = particle->position.u[plane == 3 ? 0 : 2];
                pos.u[plane == 3 ? 0 : 2] = centre_coord + (radial_product >> 12);
                trig = rsin(angle + particle->vertices[idx].polar.angle);
                pos.u[1] = particle->position.u[1] + (((sint32)((uint32)(sint32)particle->vertices[idx].polar.radial.radius * (uint32)trig)) >> 12);
                plane_offset = particle->vertices[idx].polar.extent.depth;
                plane_coord = particle->position.u[plane == 3 ? 2 : 0];
                pos.u[plane == 3 ? 2 : 0] = plane_coord + plane_offset;
                render_vertices[idx] = (VECTORF){(float)(sint32)pos.u[0], -(float)(sint32)pos.u[1], (float)(sint32)pos.u[2]};
                EGSDisplayTransformWorldToScreen(&pos, &proj);
                depth = proj.u[2];
                if (plane == 6 && idx == 0)
                    xy[0] = (uint16)proj.u[0] - (proj.u[1] << 16);
                if (depth <= 0)
                {
                    clipped = 1;
                    break;
                }
                if (idx < 2)
                    xy[idx] = (uint16)proj.u[0] - (proj.u[1] << 16);
                else
                {
                    prev_idx = particle_idx;
                    xy[2] = (uint16)proj.u[0] - (proj.u[1] << 16);
                }
            }
            if (clipped)
                ParticleFree(effect, particle, prev_idx, particle_idx);
        }
        if (xy[2] != 0x7FFFFFFF)
        {
            code = effect->flags & 0x8000 ? 0x24000000 : 0x20000000;
            if (colour & 0xFF000000)
                colour &= 0xFFFFFF;
            packet_colour = code == 0x24000000 ? &particle->visual.primitive.packet.ft3.rgbc : &particle->visual.primitive.packet.f3.rgbc;
            packet_colour->rgbc = colour | code;
            if (effect->flags & 0x200)
                packet_colour->code |= 2;
            if (code == 0x24000000)
            {
                particle->visual.primitive.packet.ft3.p[0].xy.xy = xy[0];
                particle->visual.primitive.packet.ft3.p[1].xy.xy = xy[1];
                particle->visual.primitive.packet.ft3.p[2].xy.xy = xy[2];
            }
            else
            {
                particle->visual.primitive.packet.f3.p[0].xy = xy[0];
                particle->visual.primitive.packet.f3.p[1].xy = xy[1];
                particle->visual.primitive.packet.f3.p[2].xy = xy[2];
            }
            order_depth = ((sint32)proj.u[2] >> 2) - ((sint32)proj.u[2] >> 4);
            if ((plane == 3 || plane == 6) && !clipped)
            {
                hd_effect_capture(&particle->render, render_vertices, packet_colour->rgbc);
            }
            order_depth += ((sint8)effect->depth_bias) - 16u;
            particle->visual.primitive.depth = ((sint32)order_depth < 0 ? 0 : order_depth);
        }
    next_particle:
        particle_idx = particle->next;
    }
}

static void ParticleDisplayPolyFlat4(PARTICLE_EFFECT *effect)
{
    CAMERA *camera;
    VIEW *view, *detached_view;
    VEC3 proj, pos;
    PARTICLE *particle;
    SPRITE *spr;
    uint32 coefficient, cx, cy, order_depth, sprite_phase, clock, x_phase, y_phase, green_only, idx, publish_sprites;
    uint16 basis[9];
    sint32 particle_idx, prev_idx, sprite_size, prev_y, dy, world_scale, axis_product, phase_step, x_product, y_product, tilt_product, image_scale, scaled_y, depth;
    FUNCTION_MARKER(0x800540DC, "SCUS_942.40");
    camera = &game_camera;
    CameraGetDisplay(camera, &view);
    camera = &game_camera;
    particle_idx = effect->head;
    world_scale = effect->scale * 16;
    green_only = (uint8)view->flags & 16;
    basis[0] = camera->view->frame->world.m[0][0];
    for (idx = 1; idx < 9; ++idx)
    {
        coefficient = (uint16)camera->view->frame->world.m[idx / 3][idx % 3];
        basis[idx] = (uint16)(idx & 1 ? 0 - coefficient : coefficient);
    }
    prev_idx = 0;
    publish_sprites = 0;
    particle = &particle_system.particles[particle_idx];
    for (idx = 0; idx < 3; ++idx)
    {
        axis_product = (uint32)(sint32)(sint16)basis[1 + 3 * idx] * (uint32)world_scale;
        pos.u[idx] = particle->position.u[idx] + (axis_product >> 12);
    }
    EGSDisplayTransformWorldToScreen(&pos, &proj);
    sprite_size = 0;
    if ((sint32)proj.u[2] > 0 && proj.u[0] + 255 < 511)
    {
        prev_y = proj.u[1];
        EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
        dy = prev_y - proj.u[1];
        if ((sint32)proj.u[1] < prev_y)
        {
            sprite_size = (uint32)dy << 6;
            if ((sint32)effect->state >= 0 && effect->parameter == 3)
                sprite_size = (uint32)dy << 7;
            if (sprite_size > 32767)
                sprite_size = 32767;
        }
    }
    if (effect->visible)
    {
        if (!sprite_size)
        {
            camera = &game_camera;
            CameraGetDisplay(camera, &detached_view);
            particle_idx = effect->head;
            while (particle_idx >= 0)
            {
                particle = &particle_system.particles[particle_idx];
                EGSDisplayDeleteSprite(detached_view, &particle->visual.sprite);
                particle_idx = particle->next;
            }
            effect->visible = (uint8)0;
            return;
        }
    }
    else if (sprite_size)
    {
        publish_sprites = 1;
        effect->visible = (uint8)1;
    }
    while (particle_idx >= 0)
    {
        particle = &particle_system.particles[particle_idx];
        spr = &particle->visual.sprite;
        if (particle_idx != effect->head)
            EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
        depth = proj.u[2];
        if (depth <= 0)
        {
            if (effect->owner_identity >= 0)
                prev_idx = particle_idx;
            else
                ParticleFree(effect, particle, prev_idx, particle_idx);
            goto next_sprite;
        }
        if (effect->parameter == 1)
        {
            clock = game_update_clock;
            particle_system.sprite_ordinal += 1;
            phase_step = rcos((sint32)clock) + 8192u;
            sprite_phase = particle_system.sprite_phase;
            sprite_phase += phase_step >> 6;
            x_phase = sprite_phase * (particle_system.sprite_ordinal + 1 & 1);
            particle_system.sprite_phase = sprite_phase;
            x_product = (uint32)sprite_size * (uint32)rcos((sint32)x_phase);
            y_phase = particle_system.sprite_phase * (particle_system.sprite_ordinal + 1 & 3);
            particle->visual.sprite.image.scalex = (sint16)((uint16)((uint32)sprite_size + (uint32)(x_product >> 14)));
            y_product = (uint32)sprite_size * (uint32)rcos((sint32)y_phase);
            image_scale = (sint32)((uint32)sprite_size + (uint32)(y_product >> 15)) >> 1;
            tilt_product = (uint32)(sint32)(sint16)image_scale * (uint32)(4096 - particle_system.camera_tilt);
            particle->visual.sprite.image.scaley = (sint16)((uint16)image_scale);
            scaled_y = (uint32)image_scale + (uint32)(tilt_product >> 12);
            particle->visual.sprite.image.scaley = (sint16)((uint16)scaled_y);
            cx = ((uint16)gs_projection_center()[0]);
            particle->visual.sprite.image.x = (sint16)((uint16)(proj.u[0] - (cx - 192)));
            cy = ((uint16)gs_projection_center()[1]);
            particle->visual.sprite.image.y = (sint16)((uint16)(0 - proj.u[1] - (((sint16)scaled_y >> 8) - 120) - cy));
        }
        else
        {
            image_scale = sprite_size;
            if ((sint32)effect->state < 0 && ((sint16)particle->phase) == 3 && image_scale < 16384)
                image_scale = (uint32)image_scale << 1;
            cx = ((uint16)gs_projection_center()[0]);
            particle->visual.sprite.image.x = (sint16)((uint16)(proj.u[0] - (cx - 192)));
            cy = ((uint16)gs_projection_center()[1]);
            particle->visual.sprite.image.scalex = (sint16)((uint16)image_scale);
            particle->visual.sprite.image.scaley = (sint16)((uint16)image_scale);
            particle->visual.sprite.image.y = (sint16)((uint16)(0 - proj.u[1] - (cy - 120)));
        }
        order_depth = (depth >> 2) - (depth >> 4);
        order_depth += ((sint8)effect->depth_bias) - 16u;
        particle->visual.sprite.depth = ((sint32)order_depth < 0 ? 0 : order_depth);
        spr->image.attribute &= 0x7FFFFFFF;
        if (green_only)
        {
            particle->visual.sprite.image.r = (uint8)0;
            particle->visual.sprite.image.g = ((uint8)((((uint8)(particle->colour >> 16)) + ((uint8)(particle->colour >> 8)) + (uint32)((uint8)particle->colour)) >> 2));
            particle->visual.sprite.image.b = (uint8)0;
        }
        else
        {
            particle->visual.sprite.image.r = ((uint8)particle->colour);
            particle->visual.sprite.image.g = ((uint8)(particle->colour >> 8));
            particle->visual.sprite.image.b = ((uint8)((uint16)(particle->colour >> 16)));
        }
        prev_idx = particle_idx;
        if (effect->flags & 0x200000)
            sprite_fog(spr, (sint32)proj.u[2]);
        VECTORF render_center = {(sint32)particle->position.u[0], -(sint32)particle->position.u[1], (sint32)particle->position.u[2]};
        float render_offset_y = effect->parameter == 1 ? -((sint16)spr->image.scaley >> 8) : 0;
        hd_sprite_capture(&particle->render, &render_center, &spr->image, render_offset_y, (uint8)view->ordinal == 1);
    next_sprite:
        particle_idx = particle->next;
    }
    if (publish_sprites)
    {
        particle_idx = effect->head;
        while (particle_idx >= 0)
        {
            particle = &particle_system.particles[particle_idx];
            EGSDisplayAddSprite(view, &particle->visual.sprite);
            particle_idx = particle->next;
        }
    }
}

static void publish(const PARTICLE *particle)
{
    uint32 x = particle->position.u[0], y = particle->position.u[1], z = particle->position.u[2];
    particle_fire_position.v[0] = x;
    particle_fire_position.v[1] = y;
    particle_fire_position.v[2] = z;
    particle_fire_position.v[3] = particle->position.u[3];
}

static sint32 divide(sint32 numerator, sint32 denominator)
{
    if (!denominator)
        _break(7, 0);
    if (denominator == -1 && numerator == (sint32)0x80000000)
        _break(6, 0);
    return numerator / denominator;
}

static void ParticleUpdateExplosion(PARTICLE_EFFECT *effect)
{
    sint32 idx, prev_idx = 0, group = 0, next_idx, restart_idx, min_life, scan_idx, drifting = 0, owner_id;
    sint32 floor_y, accel, intensity, frame_base, frame_offset;
    PARTICLE *particle, *candidate;
    uint32 durations, life, texture_base, frame_roll, frame_idx, x_roll, z_roll, y_roll, vx_roll, vy_roll, vz_roll, vy, scaled_size, jitter_mask, jitter_bias;
    VIEW *view;
    uint32 y, z, forward_x, forward_y, forward_z, pixel_mode, page, pixel_shift, damping_shift;
    const TEXTURE_RESOURCE *tex;
    FUNCTION_MARKER(0x800536C0, "SCUS_942.40");
    durations = effect->state;
    idx = effect->head;
    if ((sint32)durations < 0)
    {
        group = 3;
        if (durations & 0xFF0000)
            effect->state = durations - 0x10000;
        else if (durations & 0xFF00)
        {
            group = 2;
            if ((durations & 0xFF00) != 0xFF00)
                effect->state = durations - 256;
            if (effect->flags & 0x800)
                drifting = 1;
            else
            {
                if ((((uint16)effect->owner_identity) & 0x3FFFu) < 4095)
                {
                    if (particle_system.fire_effect != effect && (!particle_system.fire_effect || !(particle_system.fire_effect->flags & 0x80000)))
                    {
                        particle_system.fire_effect = effect;
                        particle_system.fire_light_scale = effect->scale;
                        publish(&particle_system.particles[idx]);
                    }
                }
                if (!effect->owner_identity)
                    publish(&particle_system.particles[idx]);
            }
        }
        else
        {
            if ((uint8)durations != 255 && durations != 0x80000000)
                effect->state = durations - 1;
            if (particle_system.fire_effect == effect)
                particle_system.fire_effect = NULL;
        }
    }
    if ((drifting || effect->flags & 0x800) && effect->parameter != 1)
    {
        y = effect->position.v[1] + effect->velocity.v[1] / 64;
        effect->position.v[0] = (sint16)((uint16)((uint32)(effect->position.v[0] + effect->velocity.v[0] / 64)));
        z = effect->position.v[2] + effect->velocity.v[2] / 64;
        effect->position.v[1] = (sint16)((uint16)y);
        accel = effect->acceleration;
        effect->position.v[2] = (sint16)((uint16)z);
        floor_y = particle_system.floor_height;
        effect->velocity.v[1] = (sint16)((uint16)(((uint16)effect->velocity.v[1]) + (uint32)(accel >> 7)));
        if (effect->position.v[1] < floor_y)
        {
            effect->state = 0x80000000;
            effect->position.v[1] = (sint16)((uint16)floor_y);
        }
        restart_idx = effect->head;
        scan_idx = restart_idx;
        min_life = 100;
        while (scan_idx >= 0)
        {
            candidate = &particle_system.particles[scan_idx];
            life = ((uint16)candidate->life) - 1;
            candidate->life = (sint16)((uint16)life);
            if ((sint16)life < min_life)
            {
                restart_idx = scan_idx;
                min_life = (sint16)life;
            }
            scan_idx = candidate->next;
        }
        candidate = &particle_system.particles[restart_idx];
        candidate->life = (sint16)0;
        intensity = (effect->position.v[1] - particle_system.floor_height) >> 1;
        if (intensity >= 256)
            intensity = 255;
        candidate->colour = (uint32)intensity << 16 | (uint32)intensity << 8 | intensity;
    }
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        life = ((uint16)particle->life) - 1;
        particle->life = (sint16)((uint16)life);
        owner_id = effect->owner_identity;
        next_idx = particle->next;
        if ((sint16)life <= 0)
        {
            if (owner_id < 0 || (durations = effect->state) == 0x80000000)
            {
                ParticleFree(effect, particle, prev_idx, idx);
                idx = next_idx;
                continue;
            }
            if ((sint32)durations < 0)
            {
                particle->phase = ((uint16)group);
                if (group == 3)
                {
                    EGSTextureSetSpriteTransparency(&particle->visual.sprite, 3);
                    texture_base = (uint16)common_texture_groups[COMMON_TEXTURE_BREATH].count - 1;
                }
                else
                {
                    EGSTextureSetSpriteTransparency(&particle->visual.sprite, (effect->flags & 0x800) ? 3 : 1);
                    texture_base = (uint16)common_texture_groups[(uint32)group].count - 5;
                }
                particle->step = ((uint16)texture_base);
                if (!(effect->state & 0xFFFF00))
                {
                    effect->scale = ((uint8)(effect->scale - ((uint32)effect->scale >> 4)));
                }
            }
            frame_roll = randPSX();
            frame_idx = particle->step + (frame_roll & 7);
            particle->vertices[2].polar.extent.lifetime = ((uint16)frame_idx);
            particle->life = (sint16)((uint16)frame_idx);
            scaled_size = 127 * effect->scale;
            jitter_mask = scaled_size >> 7;
            jitter_bias = scaled_size >> 8;
            x_roll = randPSX();
            particle->position.u[0] = (jitter_mask & x_roll) - jitter_bias + effect->position.v[0];
            z_roll = randPSX();
            particle->position.u[2] = (jitter_mask & z_roll) - jitter_bias + effect->position.v[2];
            if (effect->flags & 0x2000)
            {
                view = particle_system.view;
                y = 0u - view->frame->world.t[1];
                z = view->frame->world.t[2];
                forward_x = view->frame->world.m[0][2];
                forward_y = -view->frame->world.m[1][2];
                forward_z = view->frame->world.m[2][2];
                particle->position.u[0] = ((uint32)view->frame->world.t[0]) + (uint32)((sint32)forward_x >> 4);
                particle->position.u[2] = z + ((sint32)forward_z >> 4);
                particle->position.u[1] = y + ((sint32)forward_y >> 4);
                if (effect->position.v[0] < 0)
                {
                    particle->position.u[0] -= (uint32)((sint32)forward_z >> 5);
                    particle->position.u[2] += (uint32)((sint32)forward_x >> 5);
                }
                if (effect->position.v[0] > 0)
                {
                    particle->position.u[0] += (uint32)((sint32)forward_z >> 5);
                    particle->position.u[2] -= (uint32)((sint32)forward_x >> 5);
                }
                particle->velocity.u[0] = (randPSX() & 15) - 7;
                particle->velocity.u[1] = ((randPSX() & 15) - 7u) << 12;
                particle->velocity.u[2] = (randPSX() & 15) - 7;
            }
            else if (effect->flags & 0x40000)
            {
                if (effect->parameter != 1)
                {
                    y_roll = randPSX();
                    particle->position.u[1] = (jitter_mask & y_roll) - jitter_bias + effect->position.v[1];
                    jitter_mask = scaled_size >> 9;
                    jitter_bias = scaled_size >> 10;
                    vx_roll = randPSX();
                    particle->velocity.u[0] = effect->velocity.v[0] + (jitter_mask & vx_roll) - jitter_bias;
                    vy_roll = randPSX();
                    particle->velocity.u[1] = (effect->velocity.v[1] + (jitter_mask & vy_roll) - jitter_bias) << 12;
                    vz_roll = randPSX();
                    particle->velocity.u[2] = effect->velocity.v[2] + (jitter_mask & vz_roll) - jitter_bias;
                }
            }
            else
            {
                y_roll = randPSX();
                particle->position.u[1] = (jitter_mask & y_roll) + effect->position.v[1];
                jitter_mask = scaled_size >> 9;
                particle->velocity.u[0] = (jitter_bias & randPSX()) - jitter_mask;
                particle->velocity.u[1] = (jitter_bias & randPSX()) << 10;
                particle->velocity.u[2] = (jitter_bias & randPSX()) - jitter_mask;
            }
        }
        durations = effect->state;
        frame_offset = divide(((sint16)particle->step) * particle->life, (sint32)((sint16)particle->vertices[2].polar.extent.lifetime));
        group = (sint32)durations < 0 ? ((sint16)particle->phase) : effect->parameter;
        frame_base = ((sint16)particle->step);
        XASSERT((uint32)group < COMMON_TEXTURE_GROUP_COUNT);
        tex = common_texture_groups[(uint32)group].textures + ((uint32)frame_base - (uint32)frame_offset);
        pixel_mode = tex->mode & 3;
        page = GetTPage((sint32)pixel_mode, 0, tex->pixels.x, tex->pixels.y) & 31;
        pixel_shift = 2 - pixel_mode & 31;
        particle->visual.sprite.image.u = (uint8)((uint8)(((uint32)tex->pixels.x - ((page >= 16 ? page - 16 : page) << 6)) << pixel_shift));
        particle->visual.sprite.image.v = ((uint8)tex->pixels.y);
        particle->visual.sprite.image.tpage = ((uint16)page);
        particle->visual.sprite.image.w = (uint16)((uint16)((uint32)(uint16)tex->pixels.w << pixel_shift));
        particle->visual.sprite.image.h = tex->pixels.h;
        particle->visual.sprite.image.mx = ((uint16)((uint32)particle->visual.sprite.image.w >> 1));
        particle->visual.sprite.image.my = ((uint16)((uint32)particle->visual.sprite.image.h >> 1));
        particle->visual.sprite.image.cx = (sint16)((uint16)(uint32)((uint16)tex->palette.x));
        particle->visual.sprite.image.cy = (sint16)((uint16)(uint32)((uint16)tex->palette.y));
        particle->visual.sprite.image.attribute = particle->visual.sprite.image.attribute | 0x80000000 | pixel_mode << 24;
        if (!(effect->flags & 0x800) && effect->parameter != 1)
        {
            particle->position.u[0] += particle->velocity.u[0];
            vy = particle->velocity.u[1] + effect->acceleration;
            particle->position.u[2] += particle->velocity.u[2];
            particle->position.u[1] += ((sint32)vy < 0 ? 0u - ((sint32)(0 - vy) >> 12) : (uint32)((sint32)vy >> 12));
            if (effect->flags & 16)
            {
                damping_shift = (effect->flags & 0x1000) ? 4 : 2;
                particle->velocity.u[0] -= (uint32)((sint32)(particle->velocity.u[0] + 1) >> damping_shift);
                particle->velocity.u[1] -= (uint32)((sint32)(particle->velocity.u[1] + 1) >> damping_shift);
                particle->velocity.u[2] -= (uint32)((sint32)(particle->velocity.u[2] + 1) >> damping_shift);
            }
        }
        prev_idx = idx;
        idx = next_idx;
    }
}

sint32 particle_tick(void)
{
    FUNCTION_MARKER(0x80055F5C, "SCUS_942.40");
    return ParticleUpdate(particle_system.breath_enabled);
}

static void ParticleDisplayPolyFlat(PARTICLE_EFFECT *effect)
{
    PARTICLE *particle;
    uint32 world_size, order_depth, colour, update_kind, x, y, idx;
    VEC3 proj, pos;
    sint32 particle_idx, next_idx, prev_idx = 0, prev_y, size, billboard_shift, angle, trig;
    FUNCTION_MARKER(0x8005554C, "SCUS_942.40");
    particle_idx = effect->head;
    world_size = effect->scale;
    particle = &particle_system.particles[particle_idx];
    EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
    pos.u[0] = particle->position.u[0];
    pos.u[1] = particle->position.u[1] + world_size;
    prev_y = proj.u[1];
    pos.u[2] = particle->position.u[2];
    EGSDisplayTransformWorldToScreen(&pos, &proj);
    size = proj.u[1] - prev_y;
    if (effect->size_limit < size)
        size = effect->size_limit;
    billboard_shift = getShift(size);
    particle_system.billboard_shift = billboard_shift;
    while (particle_idx >= 0)
    {
        particle = &particle_system.particles[particle_idx];
        angle = ((sint16)particle->phase);
        update_kind = effect->update;
        next_idx = particle->next;
        if (update_kind == 9 && !ParticleUpdateMovement(effect, particle))
            goto remove_particle;
        colour = particle->colour;
        if (colour & 0xFF000000)
            colour &= 0xFFFFFF;
        particle->visual.primitive.packet.f3.rgbc.rgbc = colour | 0x20000000;
        if (effect->flags & 2 && !(game_update_clock + particle_idx & 15))
        {
            colour = 0xFFFFFF;
            if (player_aim.mode && player_weapon_kind == 12)
                colour = 0xFF00;
            particle->visual.primitive.packet.f3.rgbc.rgbc = colour | 0x20000000;
        }
        EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
        if ((sint32)proj.u[2] <= 0)
            goto remove_particle;
        if (!(effect->flags & 0x100))
        {
            order_depth = ((sint32)proj.u[2] >> 2) - ((sint32)proj.u[2] >> 4);
            order_depth += (uint32)((sint8)effect->depth_bias) - 16;
            particle->visual.primitive.depth = ((sint32)order_depth < 0 ? 0 : order_depth);
        }
        for (idx = 0; idx < 3; ++idx)
        {
            trig = rcos(angle + (idx ? particle->vertices[idx].polar.angle : 0));
            x = proj.u[0] + (trig >> (12 - particle_system.billboard_shift & 31));
            trig = rsin(angle + (idx ? particle->vertices[idx].polar.angle : 0));
            y = proj.u[1] + (trig >> (12 - particle_system.billboard_shift & 31));
            particle->visual.primitive.packet.f3.p[idx].xy = (uint16)x - (y << 16);
        }
        prev_idx = particle_idx;
        if (effect->flags & 0x200)
            particle->visual.primitive.packet.f3.rgbc.code = (uint8)(particle->visual.primitive.packet.f3.rgbc.code | 2);
        VECTORF render_center = {(float)(sint32)particle->position.u[0], -(float)(sint32)particle->position.u[1], (float)(sint32)particle->position.u[2]};
        sint32 render_angles[3] = {angle, angle + particle->vertices[1].polar.angle, angle + particle->vertices[2].polar.angle};
        float render_radius = billboard_shift < 0 ? 0.5f : (float)(1u << billboard_shift);
        hd_billboard_capture(&particle->render, &render_center, render_radius, render_angles, particle->visual.primitive.packet.f3.rgbc.rgbc);
        particle_idx = next_idx;
        continue;
    remove_particle:
        ParticleFree(effect, particle, prev_idx, particle_idx);
        particle_idx = next_idx;
    }
}

uint32 ParticleGroupFree(PARTICLE_EFFECT *effect, uint32 fallback)
{
    FUNCTION_MARKER(0x8004C06C, "SCUS_942.40");
    sint32 idx = effect->head;
    uint32 reply = fallback;
    while (idx >= 0)
    {
        PARTICLE *particle = &particle_system.particles[idx];
        sint32 next_idx = particle->next;
        reply = ParticleFree(effect, particle, idx, idx);
        idx = next_idx;
    }
    return reply;
}

sint32 ParticleSmokeFade(sint16 id)
{
    PARTICLE_EFFECT *effect;
    uint32 fade_ticks;
    FUNCTION_MARKER(0x80050114, "SCUS_942.40");
    effect = ParticleFindGroup(id);
    if (!effect)
        return 0;
    fade_ticks = (randPSX() & 31) + 10;
    effect->state = fade_ticks | 0x80000000;
    return 1;
}

sint32 ParticleFireFade(sint16 id)
{
    PARTICLE_EFFECT *effect;
    uint32 burn_roll;
    FUNCTION_MARKER(0x80050178, "SCUS_942.40");
    effect = ParticleFindGroup(id);
    if (!effect)
        return 0;
    burn_roll = randPSX();
    effect->state = ((burn_roll & 31) + 10) << 8 | (randPSX() & 31) + 10 | 0x80000000;
    return 1;
}

sint32 ParticleNPCFireHide(sint16 id)
{
    PARTICLE_EFFECT *effect;
    PARTICLE *particle;
    sint32 idx, next_idx;
    FUNCTION_MARKER(0x8005042C, "SCUS_942.40");
    effect = ParticleFindGroup((sint16)((uint16)id | 0x4000u));
    if (!effect)
        return 0;
    idx = effect->head;
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        next_idx = particle->next;
        ParticleFree(effect, particle, 0, idx);
        idx = next_idx;
    }
    effect->owner_identity = (sint16)0xFFFFu;
    return -1;
}

static void ParticleUpdateShell(PARTICLE_EFFECT *effect)
{
    PARTICLE *particle;
    uint32 life, order_depth, angle, dz, y, vy;
    VEC3 point, proj;
    sint32 idx, next_idx, prev_idx = 0, trig, acceleration;
    FUNCTION_MARKER(0x80055ACC, "SCUS_942.40");
    idx = effect->head;
    while (idx >= 0)
    {
        particle = &particle_system.particles[idx];
        life = ((uint16)particle->life);
        next_idx = particle->next;
        life -= 1;
        particle->life = (sint16)((uint16)life);
        if (!(uint16)life)
            goto remove_particle;
        angle = particle->phase;
        angle += particle->step;
        particle->phase = ((uint16)angle);
        trig = rcos((sint16)angle);
        point.u[0] = particle->position.u[0] + (trig >> 10);
        point.u[1] = particle->position.u[1];
        trig = rsin(((sint16)particle->phase));
        point.u[2] = particle->position.u[2] + (trig >> 10);
        particle->phase = ((uint16)(particle->phase + particle->step));
        EGSDisplayTransformWorldToScreen(&particle->position.xyz, &proj);
        if ((sint32)proj.u[2] <= 0)
            goto remove_particle;
        particle->visual.primitive.packet.line_f.p[1].xy = (uint16)proj.u[0] - (proj.u[1] << 16);
        EGSDisplayTransformWorldToScreen(&point, &proj);
        if ((sint32)proj.u[2] <= 0)
            goto remove_particle;
        particle->visual.primitive.packet.line_f.p[0].xy = (uint16)proj.u[0] - (proj.u[1] << 16);
        order_depth = ((sint32)proj.u[2] >> 2) - ((sint32)proj.u[2] >> 4);
        order_depth += (uint32)((sint8)effect->depth_bias) - 16;
        particle->visual.primitive.depth = ((sint32)order_depth < 0 ? 0 : order_depth);
        particle_line_capture(particle, &point, &particle->position.xyz, NULL);
        dz = particle->velocity.u[2];
        particle->position.u[0] += particle->velocity.u[0];
        acceleration = effect->acceleration;
        vy = particle->velocity.u[1];
        particle->position.u[2] += dz;
        y = particle->position.u[1];
        vy += acceleration;
        particle->velocity.u[1] = vy;
        particle->position.u[1] = y + ((sint32)vy >> 12);
        if ((sint32)particle->position.u[1] < effect->parameter)
        {
            ParticleFree(effect, particle, prev_idx, idx);
            particle_system.sound_particle = particle;
        }
        else
            prev_idx = idx;
        idx = next_idx;
        continue;
    remove_particle:
        ParticleFree(effect, particle, prev_idx, idx);
        idx = next_idx;
    }
    if (effect->head < 0)
        particle_system.shell_effect = NULL;
}

uint32 ParticleFireWaveDeath(void)
{
    VEC3 pos, vel;
    uint32 emitted, wave_idx, frame_idx;
    VIEW *view;
    PARTICLE *particle;
    PARTICLE_EFFECT *effect;
    sint32 forward_x, forward_y, forward_z, offset_x, offset_z, floor_y, idx, lifetime;
    FUNCTION_MARKER(0x80050AB0, "SCUS_942.40");
    emitted = particle_system.fire_wave_emitted;
    if (emitted)
        return emitted;
    view = particle_system.view;
    pos.u[0] = view->frame->world.t[0];
    pos.u[1] = view->frame->world.t[1];
    pos.u[2] = view->frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    forward_x = view->frame->world.m[0][2];
    forward_y = view->frame->world.m[1][2];
    particle_system.fire_wave_emitted = (uint8)1;
    floor_y = particle_system.floor_height;
    forward_z = view->frame->world.m[2][2];
    pos.u[0] += forward_x >> 2;
    pos.u[1] = floor_y;
    pos.u[2] += forward_z >> 2;
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    particle_emitter.flags = 0x3010;
    offset_x = -(forward_z >> 3);
    offset_z = forward_x >> 3;
    pos.u[0] -= offset_x;
    pos.u[2] -= offset_z;
    vel.u[0] = -forward_x >> 7;
    vel.u[2] = -forward_z >> 7;
    vel.u[1] = (uint32)forward_y << 5;
    for (wave_idx = 0; wave_idx < 3; ++wave_idx)
    {
        pos.u[0] += offset_x;
        pos.u[2] += offset_z;
        effect = iParticleExplosion(&pos, 3, 0xFFFFFFFF, 0, 2048, 0);
        if (!effect)
            continue;
        idx = effect->head;
        frame_idx = 1;
        while (idx >= 0)
        {
            particle = &particle_system.particles[idx];
            particle->velocity.u[0] = vel.u[0];
            particle->velocity.u[1] = vel.u[1];
            particle->velocity.u[2] = vel.u[2];
            particle->vertices[2].polar.extent.lifetime = (uint16)12;
            lifetime = (sint16)particle->vertices[2].polar.extent.lifetime;
            particle->life = (sint16)frame_idx;
            idx = particle->next;
            frame_idx += lifetime / 3;
        }
        effect->position.v[0] = (sint16)(wave_idx - 1);
        effect->acceleration = (sint16)0;
        effect->depth_bias = (uint8)0x81;
        effect->state = 0x8000FF00;
    }
    return EGSDisplaySetFlashTime(100);
}

sint32 ParticleStart(PARTICLE_EFFECT *effect, sint32 count)
{
    uint32 roll, geometry, emitter_flags, ox, colour, fade_colour, vx_sample, vz_sample, vertex_angle, vel_shift;
    CAMERA *camera;
    VIEW *view;
    PARTICLE *particle;
    uint32 negative_x, oy, negative_z, vy, vz;
    sint32 idx, remaining = count, reply, numerator, divisor, angle;
    uint32 life_shift;
    FUNCTION_MARKER(0x8004C7B0, "SCUS_942.40");
    life_shift = (randPSX() & 1) + 2;
    idx = (sint16)((uint16)effect->head);
    emitter_flags = particle_emitter.flags;
    effect->half_life = (uint8)((uint8)((sint32)particle_emitter.life >> 1));
    camera = &game_camera;
    fade_colour = particle_emitter.colour_fade;
    effect->flags = emitter_flags;
    effect->state = fade_colour;
    reply = CameraGetDisplay(camera, &view);
    if (idx < 0)
        return reply;
    do
    {
        particle = &particle_system.particles[idx];
        if (particle_emitter.position_mode == 1)
        {
            roll = randPSX();
            particle->position.u[0] = particle_emitter.origin.u[0] + (particle_emitter.extent.u[0] & roll);
            roll = randPSX();
            particle->position.u[1] = particle_emitter.origin.u[1] + (particle_emitter.extent.u[1] & roll);
            roll = randPSX();
            particle->position.u[2] = particle_emitter.origin.u[2] + (particle_emitter.extent.u[2] & roll);
        }
        else if (particle_emitter.position_mode == 0)
        {
            oy = particle_emitter.origin.u[1];
            particle->position.u[2] = particle_emitter.origin.u[2];
            particle->position.u[0] = particle_emitter.origin.u[0];
            particle->position.u[1] = oy;
            particle->position.u[3] = particle_emitter.origin.u[3];
        }
        else
        {
            roll = randPSX();
            ox = particle_emitter.origin.u[0];
            numerator = (roll & particle_emitter.extent.u[0]) * (particle_emitter.end.u[0] - ox);
            divisor = particle_emitter.extent.u[0];
            if (!divisor)
                _break(7, 0);
            if (divisor == -1 && numerator == (sint32)0x80000000)
                _break(6, 0);
            particle->position.u[0] = ox + numerator / divisor;
            roll = randPSX();
            particle->position.u[1] = particle_emitter.origin.u[1] - (particle_emitter.extent.u[1] & roll);
            particle->position.u[2] = particle_emitter.origin.u[2] + ((sint32)((particle->position.u[0] - particle_emitter.origin.u[0]) * particle_emitter.segment_slope) >> 8);
        }
        if (particle_emitter.velocity_mask)
        {
            roll = randPSX();
            negative_x = (sint32)(particle_emitter.velocity.u[0] + ((particle_emitter.velocity_mask & roll) << 8)) < 0;
            roll = randPSX();
            vel_shift = 12 - particle_emitter.velocity_shift & 31;
            vx_sample = particle_emitter.velocity.u[0] + ((particle_emitter.velocity_mask & roll) << 8);
            particle->velocity.u[0] = (negative_x ? 0u - ((sint32)(0 - vx_sample) >> vel_shift) : (uint32)((sint32)vx_sample >> vel_shift));
            roll = randPSX();
            particle->velocity.u[1] = (particle_emitter.velocity.u[1] + ((particle_emitter.velocity_mask & roll) << 8)) << (particle_emitter.velocity_shift & 31);
            roll = randPSX();
            negative_z = (sint32)(particle_emitter.velocity.u[2] + ((particle_emitter.velocity_mask & roll) << 8)) < 0;
            roll = randPSX();
            vel_shift = 12 - particle_emitter.velocity_shift & 31;
            vz_sample = particle_emitter.velocity.u[2] + ((particle_emitter.velocity_mask & roll) << 8);
            vz = negative_z ? 0u - ((sint32)(0 - vz_sample) >> vel_shift) : (uint32)((sint32)vz_sample >> vel_shift);
        }
        else
        {
            vel_shift = particle_emitter.velocity_shift;
            particle->velocity.u[0] = (sint32)particle_emitter.velocity.u[0] >> (12 - vel_shift & 31);
            particle->velocity.u[1] = particle_emitter.velocity.u[1] << (vel_shift & 31);
            vz = (sint32)particle_emitter.velocity.u[2] >> (12 - vel_shift & 31);
        }
        particle->velocity.u[2] = vz;
        vy = particle->velocity.u[1];
        vz = particle->velocity.u[2];
        particle->position.u[0] += particle->velocity.u[0];
        particle->position.u[1] += (uint32)((sint32)vy >> 12);
        particle->position.u[2] += vz;
        particle->life = (sint16)((uint16)(particle_emitter.life + (remaining >> life_shift)));
        geometry = effect->geometry;
        remaining -= 1u;
        if (geometry < 2)
        {
            particle->colour = particle_emitter.colour;
            particle->phase = ((uint16)randPSX());
            roll = randPSX();
            vertex_angle = (particle_emitter.size_mask & roll) - ((sint32)particle_emitter.size_mask >> 1) + particle_emitter.size;
            particle->vertices[1].polar.angle = (sint16)((uint16)vertex_angle);
            angle = ((sint16)vertex_angle >> 1) + 2048;
            particle->vertices[2].polar.angle = (sint16)((uint16)angle);
            roll = randPSX();
            particle->step = (uint16)((uint16)((particle_emitter.angle_mask & roll) - ((sint32)particle_emitter.angle_mask >> 1)));
            colour = particle_emitter.colour;
            if (effect->flags & 0x8000)
                EGSDisplayBuildPoly3FT(&particle->visual.primitive, colour, 400, 0, 400, 0, 400, 0);
            else
                EGSDisplayBuildPoly3F(&particle->visual.primitive, (sint32)colour, 400, 400, 400);
        }
        else if (geometry == 4)
        {
            EGSTextureCreateSprite(common_texture_groups[COMMON_TEXTURE_FIRE].textures, &particle->visual.sprite, 128, 128, 0, 0);
            particle->colour = particle_emitter.colour;
        }
        else if (geometry == 2)
            EGSDisplayBuildLineF(&particle->visual.primitive, (sint32)particle_emitter.colour, 400, 400);
        else if (geometry == 3)
        {
            colour = particle_emitter.colour;
            particle->colour = colour;
            EGSDisplayBuildLineG(&particle->visual.primitive, 0, 400, 400, (sint32)colour);
        }
        if (geometry < 4)
        {
            EGSDisplayAddPoly(view, &particle->visual.primitive);
        }
        idx = (sint16)((uint16)particle->next);
        reply = idx * 2;
    } while (idx >= 0);
    return reply;
}

PERSISTENT_EXPLOSION persistent_explosion;
uint8 grenade_effect_flags;

static void tick(PERSISTENT_EXPLOSION *state)
{
    uint32 radius, damage, delay, remaining, flags;
    sint16 source_id;
    FUNCTION_MARKER(0x8006ACEC, "SCUS_942.40");
    if (state->remaining)
    {
        radius = 384 - ((3 * (200 - state->remaining)) >> 1);
        source_id = (sint16)state->source_id;
        damage = weapon_profile(20)->damage_flags >> 6 & 0x3FF;
        DamageRadius(source_id, &state->pos, damage, (sint32)radius, (sint32)radius, 18, 1);
        delay = (sint32)(uint32)randPSX() % 3 + 2;
        remaining = state->remaining - delay;
        if (state->remaining < delay)
        {
            delay = state->remaining;
            state->remaining = 0;
        }
        else
            state->remaining = remaining;
        SysExeTickQueueTimer(&persistent_explosion_tick_timer, delay, (uintptr)state, remaining);
    }
    else if (state->clear_grenade_flag)
    {
        flags = grenade_effect_flags;
        flags &= ((uint32)state->source_id) == player_actor_index ? 0xFE : 0xFD;
        grenade_effect_flags = (uint8)flags;
    }
}

const TIMER_CALLBACK persistent_explosion_tick_timer = {.kind = TIMER_CALLBACK_EXPLOSION, .function.explosion = tick};

uintptr DamageGasCloud(sint32 source_id, const VEC3 *pos, uint8 clear_flag)
{
    FUNCTION_MARKER(0x8006AE14, "SCUS_942.40");
    uint32 damage, z;
    damage = weapon_profile(20)->damage_flags >> 6 & 0x3FF;
    DamageRadius((sint16)source_id, pos, damage, 384, 384, 18, 1);
    SysPlaySong(1, 29, 0, pos);
    NPCSoundGobj(1, source_id, pos, 960);
    ParticleExplosion(-1, pos, 1024, 0);
    ParticleFire(pos, 5120, 0x203C5A14, 100, 0, 100);
    persistent_explosion.pos.u[0] = pos->u[0];
    persistent_explosion.pos.u[1] = pos->u[1];
    z = pos->u[2];
    persistent_explosion.source_id = source_id;
    persistent_explosion.remaining = 195;
    persistent_explosion.clear_grenade_flag = clear_flag;
    persistent_explosion.pos.u[2] = z;
    return SysExeTickQueueTimer(&persistent_explosion_tick_timer, 5, (uintptr)&persistent_explosion, 195);
}
