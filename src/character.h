#ifndef CHARACTER_H
#define CHARACTER_H

#include "object.h"

#include "xport.h"
#include "psx.h"
#include "common.h"

typedef struct CAS_STATE CAS_STATE;
typedef struct CAS_PROFILE CAS_PROFILE;
typedef struct CAS_SEQUENCE CAS_SEQUENCE;
typedef struct CAS_CLIP_ACTION CAS_CLIP_ACTION;
typedef struct CAS_ACTION_CALLBACK CAS_ACTION_CALLBACK;
typedef struct CAS_MODEL_CALLBACK CAS_MODEL_CALLBACK;

enum
{
    CAS_PROFILE_COUNT = 108,
    CAS_PROCESSING_WORDS = 43,
    CAS_SLOT_COUNT = 3,
    CAS_PLAYBACK_COUNT = 2,
    CAS_CLIP_COUNT = 158
};

typedef enum
{
    CAS_ACTION_SINT32_IDENTITY,
    CAS_ACTION_VOID_IDENTITY,
    CAS_ACTION_SINT32_UNSIGNED_IDENTITY,
    CAS_ACTION_SINT32_PAIR,
    CAS_ACTION_UINT32_PAIR,
    CAS_ACTION_VOID_WIDE_PAIR,
    CAS_ACTION_INTPTR_PAIR,
    CAS_ACTION_VOID_PAIR,
} CAS_ACTION_CALLBACK_KIND;

struct CAS_ACTION_CALLBACK
{
    CAS_ACTION_CALLBACK_KIND kind;

    union
    {
        sint32 (*sint32_identity)(sint16 id);
        void (*void_identity)(sint16 id);
        sint32 (*unsigned_identity)(uint32 id);
        sint32 (*sint32_pair)(sint16 id, sint32 event);
        void (*void_pair)(sint16 id, sint32 event);
        uint32 (*uint32_pair)(sint16 id, sint32 event);
        void (*wide_pair)(sint32 id, sint32 event);
        intptr (*intptr_pair)(sint16 id, sint32 event);
    } invoke;
};

typedef enum
{
    CAS_MODEL_SINT32_NONE,
    CAS_MODEL_SINT32_IDENTITY,
    CAS_MODEL_UINT32_IDENTITY,
    CAS_MODEL_INTPTR_IDENTITY,
    CAS_MODEL_UINT32_PAIR,
    CAS_MODEL_UINT32_SIGNED_PAIR,
    CAS_MODEL_SINT32_TRIPLE,
    CAS_MODEL_VOID_TRIPLE,
    CAS_MODEL_VOID_SIGNED_TRIPLE
} CAS_MODEL_CALLBACK_KIND;

struct CAS_MODEL_CALLBACK
{
    CAS_MODEL_CALLBACK_KIND kind;

    union
    {
        sint32 (*no_args)(void);
        sint32 (*sint32_identity)(sint16 id);
        uint32 (*uint32_identity)(sint16 id);
        intptr (*intptr_identity)(sint16 id);
        uint32 (*uint32_pair)(sint16 id, uint32 event);
        uint32 (*uint32_signed_pair)(sint16 id, sint32 event);
        sint32 (*sint32_triple)(sint16 id, sint32 event, sint32 idx);
        void (*void_triple)(sint16 id, uint32 event, uint32 idx);
        void (*void_signed_triple)(sint16 id, uint32 event, sint32 idx);
    } invoke;
};

typedef struct
{
    uint8 kind, selector;
} CAS_MODE;

typedef struct
{
    uint32 id;
    CAS_MODE mode;
    sint32 param;
    CAS_PROFILE *profile;
} CAS_PENDING_EVENT;

typedef struct
{
    uint8 count, capacity;
    uint32 *actions;
} CAS_ACTION_QUEUE;

typedef struct
{
    uint32 id, clip;
    CAS_MODE mode;
    sint32 param;
    CAS_PROFILE *profile;
} CAS_PLAYBACK;

typedef struct
{
    uint32 clip, phase, profile_idx;
    CAS_MODE mode;
    sint32 param;
} CAS_SLOT;

typedef struct CAS_PENDING_ACTOR
{
    struct CAS_PENDING_ACTOR *next, *prev;
    struct GAME_OBJECT *actor;
    uint8 linked;
} CAS_PENDING_ACTOR;

struct CAS_STATE
{
    CAS_ACTION_QUEUE queue;
    uint32 queue_storage_bytes;
    uint32 slot;
    CAS_SLOT slots[CAS_SLOT_COUNT];
    CAS_PLAYBACK playback[CAS_PLAYBACK_COUNT];
    sint16 pending_count;
    CAS_PENDING_EVENT *pending;
    uint32 pending_capacity;
    CAS_PENDING_ACTOR pending_actor;
};

struct CAS_SEQUENCE
{
    sint16 selector, variant;
    uint8 blocked[2];
    uint8 clips[3];
    sint8 policy[3];
    uint8 priority;
    CAS_MODE mode;
    uint8 next_action;
    const CAS_ACTION_CALLBACK *callback;
    uint8 effect;
};

struct CAS_PROFILE
{
    uint32 kind_mask, action, required, excluded;
    uint32 set_flags, clear_flags;
    const CAS_SEQUENCE *sequences;
    const CAS_ACTION_CALLBACK *callback;
    uint32 effect;
    const VECTOR *bounds;
    uint16 options;
    sint16 sequence_count;
};

typedef struct
{
    uint32 code;
    const CAS_MODEL_CALLBACK *callback;
} CAS_CLIP_EVENT;

struct CAS_CLIP_ACTION
{
    uint8 enabled;
    uint32 set_flags, clear_flags;
    uint32 set_blocked, clear_blocked;
    uint8 on_complete, emit_effect;
    uint32 event_mask;
    const CAS_CLIP_EVENT *events;
};

struct CHARACTER_ANIMATION
{
    uint32 flags[2];
    CAS_MODE mode;
    CAS_STATE *state;
    CAS_PROFILE *profiles;
    const CAS_CLIP_ACTION *clips;
    struct CHARACTER_ANIMATION *owner_next;
};

typedef struct
{
    CAS_ACTION_QUEUE processing;
    uint32 processing_storage[CAS_PROCESSING_WORDS];
    CAS_PENDING_ACTOR *pending;
    struct CHARACTER_ANIMATION *owners;
    sint16 blocked_id;
    uint32 blocked_duration, blocked_start;
    uint8 seen[CAS_PROFILE_COUNT];
} CAS_RUNTIME;

/* todo: close index domains and actor, animation and arena loans before integration */
extern CAS_RUNTIME cas_runtime;
void cas_release_all(void);
void cas_arena_release(const void *begin, const void *end);
extern CAS_CLIP_ACTION cas_clips[CAS_CLIP_COUNT];
extern CAS_PROFILE cas_player_profiles[CAS_PROFILE_COUNT];
extern CAS_PROFILE cas_boss_profiles[CAS_PROFILE_COUNT];
void cas_action_dispatch(const CAS_ACTION_CALLBACK *callback, sint16 id, uint32 event);

uint32 AnimateGobjElectrocute(GAME_OBJECT *actor);

intptr PlayerCASInit(GAME_OBJECT *actor, sint32 mode);

intptr CASInit(sint32 id, CAS_PROFILE *profiles, const CAS_CLIP_ACTION *clips, sint32 capacity);
uintptr CASRequestAction(sint32 id, sint32 action);
void CASProcess(void);
CHARACTER_ANIMATION *CASReset(sint32 id);
void SYSCasInit(void);
uint32 CASAnimInit(void);

#endif
