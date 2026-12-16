#ifndef BASEEXT_H
#define BASEEXT_H

#include "object.h"
#include "particle.h"

uint32 SPOTLIGHTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
intptr ALERTLIGHTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);
void baseext_object_event(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);

uint32 baseext_missile_start(GAME_OBJECT *actor);
uint32 BunkerMissileAction(GAME_OBJECT *actor);
uint32 ParticleUpdateSnow(PARTICLE_EFFECT *effect);

void baseext_lighting_reset(void);
void baseext_particles_reset(void);

#endif
