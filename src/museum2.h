#ifndef MUSEUM2_H
#define MUSEUM2_H

#include "xport.h"

typedef struct
{
    uint8 hostage_response_started;
} MUSEUM2_LEVEL_STATE;

extern MUSEUM2_LEVEL_STATE museum2_level;

struct LOCAL_EVENT;
struct OBJECT_SNAPSHOT;

uint32 TGTMUSEUM2ObjDispatch(const struct LOCAL_EVENT *event, struct OBJECT_SNAPSHOT *snapshot);

#endif
