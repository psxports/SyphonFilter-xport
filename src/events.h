#ifndef EVENTS_H
#define EVENTS_H

#include "object.h"

enum
{
    EVENT_CAPACITY = 100
};

enum
{
    SYSTEM_EVENT_COUNT = 46
};

typedef struct
{
    uint32 count;
    LOCAL_EVENT events[EVENT_CAPACITY];
} EVENT_QUEUE;

extern EVENT_QUEUE events_pending;
extern EVENT_QUEUE events_active;

intptr SysPostMessage(uint32 kind, uint32 mode, sint32 subject, sint32 owner, sint32 payload0, sint32 payload1, sint32 payload2, sint32 payload3);

void checkpoint_event(uint32 kind, sint32 actor, OBJECT_SNAPSHOT *snapshot);

uint32 SysExecute(void);

#endif
