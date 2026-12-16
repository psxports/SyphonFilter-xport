#ifndef CAVE_H
#define CAVE_H

#include "object.h"

uint32 SiloMissileAction(GAME_OBJECT *actor);

struct LOCAL_EVENT;
struct OBJECT_SNAPSHOT;

void cave_module_reset(void);
intptr FALLINGObjDispatch(const struct LOCAL_EVENT *event, struct OBJECT_SNAPSHOT *snapshot);

#endif
