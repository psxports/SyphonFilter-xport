#ifndef SNIPER_H
#define SNIPER_H

#include "common.h"
#include "object.h"
#include "collision.h"

typedef struct
{
    VEC4 point;
    VEC4 normal;
    uint32 material;
    uint32 hit_mask;
    uint32 window_count;
    uint16 hit_identity;
    uint16 rejected_identity;
    uint16 headshot_message;
    uint8 clear;
    COLLISION_CANDIDATE hit;
    GAME_OBJECT *windows[COLLISION_CANDIDATE_COUNT];
    uint8 collection_hit;
    COLLISION_MEMBER collection;
} SNIPER_AIM;

extern SNIPER_AIM sniper_aim;

sint32 SniperInit(void);
const VEC4 *SniperGetTarget(sint32 *out_idx);

sint32 SniperUpdate(void);
uint32 SniperShoot(void);

#endif
