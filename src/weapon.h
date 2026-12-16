#ifndef WEAPON_H
#define WEAPON_H

#include "xport.h"

typedef enum
{
    WEAPON_FIRED_SIGNED_PAIR,
    WEAPON_FIRED_UNSIGNED_SIGNED_PAIR,
    WEAPON_FIRED_UNSIGNED_KIND,
    WEAPON_FIRED_SIGNED_KIND
} WEAPON_FIRED_CALLBACK_KIND;

typedef struct
{
    WEAPON_FIRED_CALLBACK_KIND kind;

    union
    {
        uint32 (*signed_pair)(sint16 identity, sint16 kind);
        uint32 (*unsigned_signed_pair)(uint32 identity, sint16 kind);
        uint32 (*unsigned_kind)(uint32 kind);
        uint32 (*signed_kind)(sint16 kind);
    } invoke;
} WEAPON_FIRED_CALLBACK;

typedef intptr (*WEAPON_TASER_CALLBACK)(sint16 identity);
typedef intptr (*WEAPON_HIT_CALLBACK)(sint16 identity, uint16 flags);

typedef struct
{
    const WEAPON_FIRED_CALLBACK *fired;
    WEAPON_TASER_CALLBACK taser;
    WEAPON_HIT_CALLBACK hit;
} WEAPON_CALLBACKS;

extern WEAPON_CALLBACKS weapon_callbacks;

const WEAPON_FIRED_CALLBACK *WeaponSetTaserHitNpcCallback(const WEAPON_FIRED_CALLBACK *callback);
WEAPON_TASER_CALLBACK weapon_on_taser(WEAPON_TASER_CALLBACK callback);
uint32 weapon_fired_callback_invoke(const WEAPON_FIRED_CALLBACK *callback, uint32 identity, uint32 kind);
uint32 WeaponDoFiredCallback(sint16 identity, sint16 kind);

enum
{
    WEAPON_PROFILE_COUNT = 26
};

typedef struct
{
    const char *asset;
    uint8 icon, capacity, pickup_rounds, drop_rounds;
    uint32 flags;
    sint16 noise_radius, damage_effect;
    uint32 damage_flags;
    sint16 text_item;
    sint8 tip_offset[2];
    uint32 colour;
} WEAPON_PROFILE;

const WEAPON_PROFILE *weapon_profile(uint32 kind);

uint32 WeaponGetPreviousID(uint32 kind);

sint32 WeaponGetNextID(sint32 kind);

sint32 GetMasterVolume(sint32 kind);

#include "common.h"
#include "animation.h"

#include "object.h"

extern ANIMATION_MASTER *weapon_models[WEAPON_PROFILE_COUNT];
ANIMATION_MASTER *weapon_model(uint32 kind);
ANIMATION *weapon_player_animation(GAME_OBJECT *actor);
sint32 WeaponGetTip(GAME_OBJECT *actor, VEC3 *pos);

enum
{
    WEAPON_RING_COUNT = 30,
    WEAPON_SLOT_COUNT = 31
};

typedef struct
{
    VEC3S pos;
    uint8 pickup;
    sint8 sector;
} WEAPON_SNAPSHOT;

typedef enum
{
    WEAPON_REFERENCE_SECTOR,
    WEAPON_REFERENCE_ACTOR,
    WEAPON_REFERENCE_FREE
} WEAPON_REFERENCE_KIND;

typedef struct
{
    WEAPON_REFERENCE_KIND kind;

    union
    {
        GAME_OBJECT *actor;
        sint32 sector;
    } value;
} WEAPON_REFERENCE;

typedef struct
{
    ANIMATION *anim;
    FRAME frame;
    WEAPON_REFERENCE reference;
} WEAPON_SLOT;

typedef struct
{
    WEAPON_SLOT slots[WEAPON_SLOT_COUNT];
    uint32 cursor;
} WEAPON_POOL;

extern WEAPON_POOL weapon_pool;
extern ANIMATION_MASTER *weapon_default_master;

sint32 WeaponReplace(GAME_OBJECT *actor);
void WeaponSelect(GAME_OBJECT *actor, sint32 selection, sint32 immediate);
intptr WeaponDrop(GAME_OBJECT *actor, uint8 place);
sint32 WeaponUpdate(void);
uint32 WeaponGetSaveInfo(WEAPON_SNAPSHOT snapshots[WEAPON_RING_COUNT]);
sint32 WeaponRestoreSaveInfo(const WEAPON_SNAPSHOT snapshots[WEAPON_RING_COUNT]);

uint32 WeaponRemove(uint32 kind);

void WeaponSpecialUse(uint32 kind);

uint32 WeaponUnlimitedAmmo(void);

uint32 PlayerChangeWpnCAS(sint16 id, sint32 event);

uint32 WeaponSubRound(GAME_OBJECT *actor);

void iPlayerShoot(GAME_OBJECT *actor, uint32 event);

typedef struct
{
    uint16 target_identity;
    uint16 sound_handle;
    uint32 elapsed_ticks;
    uint8 armed;
} WEAPON_TASER_STATE;

extern WEAPON_TASER_STATE weapon_taser;

struct GAME_OBJECT;
void WeaponTaser(struct GAME_OBJECT *actor, uint8 enabled);

#endif
