#ifndef SUBWAY_H
#define SUBWAY_H

#include "common.h"
typedef struct FRAME FRAME;

typedef struct
{
    uint32 near_range;
    uint32 far_range;
    uint8 flags;
    uint8 audio_flags;
    FRAME *lead_frame;
} TRAIN_CONTROL;

typedef struct
{
    uint16 actors[4];
    uint16 root;
    uint8 count;
    VEC3 stop[4];
} SUBWAY_TRAIN;

extern SUBWAY_TRAIN subway_trains[2];
extern TRAIN_CONTROL subway_train_control;
extern uint32 subway_zoom_object;

struct LOCAL_EVENT;
struct OBJECT_SNAPSHOT;
uint32 TRAINObjDispatch(const struct LOCAL_EVENT *event, struct OBJECT_SNAPSHOT *snapshot);
void subway_trains_reset(void);

void subway_module_reset(void);

#endif
