#ifndef CATACOMB_H
#define CATACOMB_H

#include "object.h"

typedef struct
{
    GAME_OBJECT *control_actor;
    GAME_OBJECT *control_link;
    GAME_OBJECT *escort_link;
    uint32 control_task, escort_task;
    uint8 control_ready, escort_ready;
} CATACOMB_LEVEL_STATE;

extern CATACOMB_LEVEL_STATE catacomb;

#endif
