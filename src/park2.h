#ifndef PARK2_H
#define PARK2_H

#include "object.h"
#include "particle.h"

void BOSSObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot);

PARTICLE_EFFECT *park2_actor_explosion(GAME_OBJECT *actor);
uint32 park2_damage(GAME_OBJECT *actor, uint16 source_id);
uint32 ShadowRequestDraw(GAME_OBJECT *actor, uint32 fallback);

void park2_module_reset(void);

#endif
