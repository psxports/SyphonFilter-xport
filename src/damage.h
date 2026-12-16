#ifndef DAMAGE_H
#define DAMAGE_H

#include "common.h"
#include "xport.h"
#include "particle.h"

void DamageTerrain(sint32 source, const VEC4 *pos, sint32 unused, const VEC3 *dir, sint32 impact);
uint32 DamageInit(void);
uint32 DamageExplosion(sint32 owner, const VEC3 *pos, uint8 weapon_event);
void DamagePacketUpdate(void);
sint32 DamageGobjCAS(sint16 victim);
struct GAME_OBJECT;
uint32 DamageRadius(sint16 owner, const VEC3 *pos, uint32 damage, sint32 inner_radius, sint32 outer_radius, sint32 reaction, uint8 include_owner);

PARTICLE_EFFECT *iDamageShowParticleGlassSpark(sint32 src, const VEC4 *pos, const VEC3 *dir);

sint32 DamageDeathCAS(sint16 id);

sint32 ObjectRemoveAndIgnoreBulletHoles(GAME_OBJECT *actor);

uint32 damage_lethal(GAME_OBJECT *actor, GAME_OBJECT *target, uint32 reaction);

uint32 DamageGOBJHierarchy(sint16 id, sint16 context);

uint32 DamageKillAllPeople(sint32 context, sint16 reaction);

void DamageDestroyImmediately(sint16 context, sint32 victim);

sint32 DamageGOBJ(sint16 source, sint16 context, sint16 victim, sint16 damage, uint16 reaction);

typedef void (*DAMAGE_CALLBACK)(sint16 victim, sint16 context);

typedef struct
{
    DAMAGE_CALLBACK damaged;
    DAMAGE_CALLBACK death;
} DAMAGE_CALLBACKS;

extern DAMAGE_CALLBACKS damage_callbacks;

DAMAGE_CALLBACK DamageSetDamagedCallback(DAMAGE_CALLBACK callback);
DAMAGE_CALLBACK damage_on_death(DAMAGE_CALLBACK callback);

#endif
