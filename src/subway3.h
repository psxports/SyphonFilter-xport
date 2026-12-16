#ifndef SUBWAY3_H
#define SUBWAY3_H

#include "xport.h"

struct LOCAL_EVENT;
struct OBJECT_SNAPSHOT;
uint32 subway3_train_dispatch(const struct LOCAL_EVENT *event, struct OBJECT_SNAPSHOT *snapshot);

#endif
