#ifndef PATH_H
#define PATH_H

#include "common.h"
#include "psx.h"
#include "object.h"

sint32 path_track_count(const uint8 *track);
SVECTOR *path_track_vertex(uint8 *track, uint32 idx);
sint32 PathGetVelocity(GAME_OBJECT *actor);
sint32 PathGetNumPoints(GAME_OBJECT *actor);
sint32 PathGetPoint(GAME_OBJECT *actor, sint32 idx, VEC3 *pos);
sint32 PathSetPositionToPoint(GAME_OBJECT *actor, sint32 idx);
uint32 PathObjectIsAtPoint(GAME_OBJECT *actor, uint32 idx);

uint32 PathHandleEx(GAME_OBJECT *actor, uint32 mode, uint8 pingpong, sint16 first, sint16 last, uint8 *changed);
uint32 PathHandleOneWay(GAME_OBJECT *actor, uint32 mode, uint8 *complete, uint8 *changed);
uint32 PathSetupEX(GAME_OBJECT *actor, uint8 multiple);

uint32 path_sync(GAME_OBJECT *leader, GAME_OBJECT *follower);

uint8 path_render(const GAME_OBJECT *leader, const GAME_OBJECT *subject, VECTORF *point, VECTORF *velocity);

#endif
