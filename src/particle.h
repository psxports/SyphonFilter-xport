#ifndef PARTICLE_H
#define PARTICLE_H

#include "common.h"
#include "xport.h"
#include "render.h"
#include "object.h"

enum
{
    PARTICLE_EFFECT_MAX = 88,
    PARTICLE_POOL_COUNT = 160
};

typedef struct
{
    uint32 wind_angle;
    uint32 wind_variation;
    uint32 rain_phase;
    uint32 rain_variation;
} PARTICLE_WEATHER_PHASE;

extern const VEC4 particle_default_dir;
extern const VEC4 particle_default_extent;
extern const VEC4 particle_default_velocity;

typedef enum
{
    PARTICLE_UPDATE_EXPLOSION,
    PARTICLE_UPDATE_RAIN,
    PARTICLE_UPDATE_SNOW,
    PARTICLE_UPDATE_GLASS,
    PARTICLE_UPDATE_TRACER,
    PARTICLE_UPDATE_TASER,
    PARTICLE_UPDATE_SHELL,
    PARTICLE_UPDATE_LINE_METER,
    PARTICLE_UPDATE_GRENADE_LAUNCHER,
    PARTICLE_UPDATE_NONE
} PARTICLE_UPDATE;

typedef enum
{
    PARTICLE_GEOMETRY_FLAT,
    PARTICLE_GEOMETRY_WORLD,
    PARTICLE_GEOMETRY_LINE_F,
    PARTICLE_GEOMETRY_LINE_G,
    PARTICLE_GEOMETRY_SPRITE,
    PARTICLE_GEOMETRY_NONE
} PARTICLE_GEOMETRY;

typedef union
{
    struct
    {
        sint16 angle;

        union
        {
            sint16 radius;
            uint16 fade;
        } radial;

        union
        {
            sint16 depth;
            uint16 lifetime;
        } extent;
    } polar;

    VEC3S endpoint;
} PARTICLE_VERTEX_PARAMETERS;

typedef union
{
    SPRITE sprite;
    RENDER_PRIMITIVE primitive;
} PARTICLE_VISUAL;

typedef struct
{
    VEC4 position;
    VEC3 velocity;
    uint32 colour;
    sint16 life;
    sint16 next;
    PARTICLE_VISUAL visual;
    PARTICLE_VERTEX_PARAMETERS vertices[3];
    uint16 phase;
    uint16 step;
    HD_EFFECT_HISTORY render;
} PARTICLE;

PARTICLE *particle_visual_owner(const void *visual);
void particle_line_capture(PARTICLE *particle, const VEC3 *start, const VEC3 *end, const float offsets[2][2]);

typedef struct
{
    uint32 state;
    uint32 flags;
    VEC3S position;
    VEC3S velocity;
    uint16 phase;
    uint16 pending;
    sint16 source_identity;
    sint16 acceleration;
    sint16 parameter;
    sint16 head;
    sint16 owner_identity;
    uint8 half_life;
    uint8 scale;
    uint8 size_limit;
    uint8 visible;
    uint8 depth_bias;
    uint8 delay;
    uint8 pool_index;
    uint8 order_index;
    uint32 update;
    uint32 geometry;
} PARTICLE_EFFECT;

sint32 ParticleStart(PARTICLE_EFFECT *effect, sint32 count);

sint32 ParticleGrenadeLauncher(sint32 id, const VEC3 *target);

uint32 ParticleDisplayRain(PARTICLE_EFFECT *request);

typedef struct
{
    uint16 tpage;
    uint16 clut;
    sint16 texture_x, texture_y;
    sint16 scale_x, scale_y;
    sint16 origin_x, origin_y;
    sint16 span_x, span_y;
} PARTICLE_GLASS_TEXTURE;

typedef struct
{
    GAME_OBJECT *source_actor;
    uint32 arch_amplitude;
    uint32 ripple_amplitude;
    uint32 pulse_phase;
    VEC4 origin;
    VEC4 destination;
    VEC3 direction;
    sint16 phase;
    sint16 propagation_steps;
    sint16 steps_remaining;
    sint16 width;
    uint16 initial_arch;
    uint8 part_idx;
    uint8 material;
    uint8 aim_mode;
} PARTICLE_TASER_STATE;

typedef struct
{
    PARTICLE particles[PARTICLE_POOL_COUNT];
    PARTICLE *sound_particle;
    VIEW *view;
    sint16 camera_tilt;
    sint16 breath_enabled;
    PARTICLE_TASER_STATE taser;
    uint8 fire_wave_emitted;
    uint8 direction_pointer_flag;
    uint32 billboard_shift;
    uint32 sprite_phase;
    uint32 sprite_ordinal;
    PARTICLE_GLASS_TEXTURE glass_texture;
    sint16 floor_height;
    uint32 wind_x;
    uint32 wind_z;
    uint32 effect_capacity;
    PARTICLE_EFFECT *effects;
    PARTICLE_EFFECT *fire_effect;
    PARTICLE_EFFECT *previous_fire_effect;
    uint8 fire_light_fade;
    uint8 fire_light_latched;
    uint16 fire_light_scale;
    PARTICLE_EFFECT *tracer_effect;
    PARTICLE_EFFECT *shell_effect;
    PARTICLE_EFFECT *taser_effect;
    PARTICLE_EFFECT *snow_effect;
    uint16 effect_count;
    uint16 particle_count;
    uint16 next_effect;
    uint16 next_particle;
    uint8 order[PARTICLE_EFFECT_MAX + 1];
} PARTICLE_SYSTEM;

typedef struct
{
    uint8 count;
    sint16 heights[7];
} PARTICLE_FLOOR_LEVEL;

extern const PARTICLE_FLOOR_LEVEL particle_floor_levels[21];
extern PARTICLE_SYSTEM particle_system;

PARTICLE_EFFECT *ParticlePoolAllocate(sint32 count, PARTICLE_EFFECT *existing);
PARTICLE_EFFECT *ParticleFindGroup(sint32 identity);

typedef struct
{
    uint32 flags;
    uint32 life;
    uint32 colour;
    uint32 colour_fade;
    uint32 position_mode;
    uint32 segment_slope;
    uint32 size;
    uint32 size_mask;
    uint32 angle_mask;
    uint32 velocity_mask;
    uint32 velocity_shift;
    VEC4 origin;
    VEC4 end;
    VEC4 extent;
    VEC3 velocity;
} PARTICLE_EMITTER;

extern PARTICLE_EMITTER particle_emitter;
extern const VEC4 particle_weather_extent;
extern const VEC4 particle_weather_velocity;

void ParticleTaserSetTarget(GAME_OBJECT *unused, sint32 part_idx);

uint32 ParticleTaser(const VEC4 *pos);

void SetXACallbackFunction(sint32 size, sint32 size_mask, sint32 angle_mask);
void ParticleInitLifeColorNoInfrared(uint32 life, uint32 colour);
sint32 ParticleInitLifeColor(sint32 life, uint32 colour);
sint32 ParticleInitLifeColorFade(sint32 life, sint32 colour);

sint32 ParticleFindFloor(sint32 height);

uint32 ParticleNPCFireFade(sint16 id);
sint32 ParticleFireHide(sint16 id);
sint32 taser_fade(void);
sint32 ParticleTaserRetract(void);

uint32 particleGlassTexture(RENDER_PRIMITIVE *prim, sint32 x0, sint32 y0, sint32 x1, sint32 y1, sint32 x2, sint32 y2);

sint32 particle_tick(void);

uint32 ParticleGroupFree(PARTICLE_EFFECT *effect, uint32 fallback);

sint32 ParticleSmokeFade(sint16 id);

sint32 ParticleFireFade(sint16 id);

sint32 ParticleNPCFireHide(sint16 id);

uint32 ParticleFireWaveDeath(void);

void ParticleInit(void);
void LevelSetDirectionPointerFlag(uint8 enabled);

uint32 ParticleInitEmitterPoint(const VEC4 *pos);
sint32 ParticleInitDirection(const VEC3 *vel, sint32 spread, sint32 shift);

sint32 ParticleInitEmitterMask(const VEC3 *pos, const VEC4 *bounds);

PARTICLE_EFFECT *iParticleExplosion(const VEC3 *pos, sint32 count, sint32 mode, sint32 id, sint32 scale, sint32 spread);
PARTICLE_EFFECT *ParticleExplosion(sint32 id, const VEC3 *pos, sint32 scale, sint32 enabled);
PARTICLE_EFFECT *ParticleSmoke(const VEC3 *pos, sint32 scale, sint32 mode);
PARTICLE_EFFECT *ParticleFire(const VEC3 *pos, sint32 scale, sint32 colour, sint32 smoke_ticks, sint32 flame_ticks, sint32 fade_ticks);
PARTICLE_EFFECT *ParticleFireShow(sint16 id, const VEC3 *pos, sint32 scale, sint32 mode);

uint32 ParticleNPCFireMove(sint16 id, const VEC4 *pos);

uint32 ParticleNPCFireShow(sint16 owner_id, const VEC3 *pos, sint32 scale);

sint32 ParticleDamageDelay(sint32 id, const VEC3 *target);

uint32 ParticleTracer(GAME_OBJECT *actor, const VEC3 *target);

PARTICLE_EFFECT *ParticleHitGobj(sint32 source_id, sint32 id, const VEC3 *point, const VEC3 *dir);
PARTICLE_EFFECT *ParticleHitChopper(sint32 unused, const VEC4 *pos, const VEC3 *vel);
PARTICLE_EFFECT *ParticleWood(sint32 unused, const VEC4 *pos, const VEC3 *dir, sint32 colour);

PARTICLE_EFFECT *ParticleHitFlakJacket(sint32 source_id, sint32 id, const VEC3 *pos, const VEC3 *dir);

PARTICLE_EFFECT *ParticleHitWall(sint32 unused, const VEC4 *pos, const VEC3 *dir, sint32 colour);
uint32 ParticleFuse(const VEC4 *pos);
PARTICLE_EFFECT *ParticleHitSnow(sint32 id, const VEC4 *pos);
void ParticleSparkShowerTime(const VEC3 *pos, sint32 size, sint32 colour, sint32 count);
PARTICLE_EFFECT *ParticleSparkSphere(const VEC4 *pos, sint32 colour);
PARTICLE_EFFECT *ParticleSparkFence(const VEC4 *pos);
PARTICLE_EFFECT *ParticleSparkShower(const VEC3 *pos, sint32 size, sint32 colour);

PARTICLE_EFFECT *ParticleGlassPaneWall(sint32 source_id, GAME_OBJECT *actor, const VEC4 *p0, const VEC4 *p1, const VEC3 *fallback);

PARTICLE_EFFECT *ParticleGlassPaneCeiling(sint32 unused, sint32 id, const VEC3 *p0, const VEC3 *p1);

PARTICLE_EFFECT *ParticleGlassPoint(sint32 unused, sint32 id, const VEC4 *pos);

typedef struct PERSISTENT_EXPLOSION
{
    VEC3 pos;
    sint32 source_id;
    uint32 remaining;
    uint8 clear_grenade_flag;
} PERSISTENT_EXPLOSION;

extern PERSISTENT_EXPLOSION persistent_explosion;
extern uint8 grenade_effect_flags;

uintptr DamageGasCloud(sint32 source_id, const VEC3 *pos, uint8 clear_flag);

#endif
