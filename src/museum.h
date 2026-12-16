#ifndef MUSEUM_H
#define MUSEUM_H

#include "xport.h"

typedef struct
{
    sint16 gate_identity;
    uint8 lock_prompt_suppressed;
} MUSEUM_LEVEL_STATE;

extern MUSEUM_LEVEL_STATE museum_level;

struct LOCAL_EVENT;
struct OBJECT_SNAPSHOT;

intptr museum_object_event(const struct LOCAL_EVENT *event, struct OBJECT_SNAPSHOT *snapshot);

#endif
