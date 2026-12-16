#ifndef INIT_H
#define INIT_H

#include "object.h"
#include "frame.h"
typedef struct ANIMATION_CLIPS ANIMATION_CLIPS;

sint32 init_player(GAME_OBJECT *actor, FRAME **frame_ret);

sint32 init_level(sint32 phase);

uint32 init_bomb(GAME_OBJECT *actor, sint32 kind);

sint32 init_player_state(void);

uint32 ELEVATORObjInit(GAME_OBJECT *actor, sint32 kind);
uint32 GameCameraScrimInit(void);
OBJECT_PARAMETERS *LevelCreateGOBJ(sint16 id, const ANIMATION_CLIPS *clips_override);
sint32 UseObjectTeleportCameraSetup(GAME_OBJECT *actor);
sint32 COMPUTERObjInit(GAME_OBJECT *actor, sint32 kind);
sint32 LIGHTObjInit(GAME_OBJECT *actor, sint32 kind);
void ObjectMakeMinimumBox(GAME_OBJECT *actor, sint32 x, sint32 y, sint32 z);
void ObjectMakeMaximumBox(GAME_OBJECT *actor, sint32 x, sint32 y, sint32 z);
sint32 PICKUPObjInit(GAME_OBJECT *actor);
void ObjectRaiseTopOfBoxIfTooShort(GAME_OBJECT *actor, sint32 span);
sint32 LevelSpecificInit(sint32 phase);
void DOORObjInit(GAME_OBJECT *actor, sint32 kind);
uint32 ObjectSetupCar(sint16 id);
uint32 AUTOPICKUPObjInit(GAME_OBJECT *actor);
uint32 LASERObjInit(GAME_OBJECT *actor);

#endif
