#include "game.h"

#include "character.h"

#include "grenade.h"
#include "player.h"
#include "frame.h"
#include "object.h"

#include "npc.h"
#include "events.h"
#include "camera.h"

static sint32 cas_process_actions(GAME_OBJECT *actor, CAS_ACTION_QUEUE *queue);
static sint32 cas_play_song(void);

static struct
{
    MATRIX last[3];
    MATRIX base[3];
} electrocution_pose;

CAS_RUNTIME cas_runtime;
CAS_CLIP_ACTION cas_clips[CAS_CLIP_COUNT];

static sint32 cas_choose_variant(GAME_OBJECT *actor, const CAS_PROFILE *profile, const CAS_MODE *mode);
static sint32 cas_profile_allowed(GAME_OBJECT *actor, const CAS_PROFILE *profile, const CAS_MODE *mode);
static uint32 cas_apply_profile(GAME_OBJECT *actor, const CAS_PROFILE *profile, const CAS_MODE *mode, sint32 param);
static uint32 cas_transition_clip(GAME_OBJECT *actor, sint32 prev_clip, sint32 next_clip);
static uint32 cas_complete_slots(GAME_OBJECT *actor);

static void cas_pending_unlink(CAS_PENDING_ACTOR *node)
{
    if (!node->linked)
        return;
    if (node->prev)
        node->prev->next = node->next;
    else
        cas_runtime.pending = node->next;
    if (node->next)
        node->next->prev = node->prev;
    node->next = NULL;
    node->prev = NULL;
    node->linked = 0;
}

static CAS_PENDING_ACTOR *cas_pending_link(CAS_PENDING_ACTOR *node)
{
    node->prev = NULL;
    node->next = cas_runtime.pending;
    if (node->next)
        node->next->prev = node;
    cas_runtime.pending = node;
    node->linked = 1;
    return node;
}

static void cas_discard_owner(CHARACTER_ANIMATION *controller)
{
    CAS_STATE *state = controller->state;
    GAME_OBJECT *actor = state->pending_actor.actor;
    cas_pending_unlink(&state->pending_actor);
    for (uint32 idx = 0; idx < CAS_PLAYBACK_COUNT; ++idx)
    {
        animation_detach_payload(&state->playback[idx]);
    }
    if (actor && actor->character_animation == controller)
        actor->character_animation = NULL;
    free(state->pending);
    state->pending = NULL;
    state->pending_count = 0;
    state->pending_capacity = 0;
}

void cas_release_all(void)
{
    while (cas_runtime.owners)
    {
        CHARACTER_ANIMATION *controller = cas_runtime.owners;
        cas_runtime.owners = controller->owner_next;
        cas_discard_owner(controller);
    }
    cas_runtime.pending = NULL;
    cas_runtime.processing.count = 0;
    cas_runtime.processing.actions = NULL;
}

static uint8 cas_in_discard_span(const void *ptr, uint32 bytes, uintptr begin, uintptr end)
{
    uintptr addr = (uintptr)ptr;
    return ptr && bytes && addr < end && (begin <= addr || begin - addr < bytes);
}

void cas_arena_release(const void *begin, const void *end)
{
    uintptr lo = (uintptr)begin;
    uintptr hi = (uintptr)end;
    CHARACTER_ANIMATION **link = &cas_runtime.owners;
    if (lo >= hi)
        return;
    while (*link)
    {
        CHARACTER_ANIMATION *controller = *link;
        CAS_STATE *state = controller->state;
        if (cas_in_discard_span(controller, sizeof(*controller), lo, hi) || cas_in_discard_span(state, sizeof(*state), lo, hi) || cas_in_discard_span(state->queue.actions, state->queue_storage_bytes, lo, hi) || cas_in_discard_span(state->pending_actor.actor, sizeof(*state->pending_actor.actor), lo, hi) || state->pending_actor.actor && cas_in_discard_span(state->pending_actor.actor->state, sizeof(*state->pending_actor.actor->state), lo, hi))
        {
            *link = controller->owner_next;
            cas_discard_owner(controller);
        }
        else
            link = &controller->owner_next;
    }
    if (!cas_runtime.owners)
    {
        cas_runtime.processing.count = 0;
        cas_runtime.processing.actions = NULL;
    }
}

static intptr cas_clear_impulse_axes(sint16 id)
{
    GAME_OBJECT *actor = level_object_at(id)->actor;
    ACTOR_MOVEMENT *movement;
    COLLISION_STATE *collision;
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    collision = movement->collision;
    if (!collision)
        return 0;
    collision->impulse_axes[0] = 0;
    collision->impulse_axes[1] = 0;
    collision->impulse_axes[2] = 0;
    return (intptr)collision;
}

static void cas_clip_event_dispatch(const CAS_MODEL_CALLBACK *callback, sint16 id, uint8 event, uint32 idx)
{
    XASSERT(callback != NULL);
    switch (callback->kind)
    {
        case CAS_MODEL_SINT32_NONE:
            callback->invoke.no_args();
            return;
        case CAS_MODEL_SINT32_IDENTITY:
            callback->invoke.sint32_identity(id);
            return;
        case CAS_MODEL_UINT32_IDENTITY:
            callback->invoke.uint32_identity(id);
            return;
        case CAS_MODEL_INTPTR_IDENTITY:
            callback->invoke.intptr_identity(id);
            return;
        case CAS_MODEL_UINT32_PAIR:
            callback->invoke.uint32_pair(id, event);
            return;
        case CAS_MODEL_UINT32_SIGNED_PAIR:
            callback->invoke.uint32_signed_pair(id, event);
            return;
        case CAS_MODEL_SINT32_TRIPLE:
            callback->invoke.sint32_triple(id, event, (sint32)idx);
            return;
        case CAS_MODEL_VOID_TRIPLE:
            callback->invoke.void_triple(id, event, idx);
            return;
        case CAS_MODEL_VOID_SIGNED_TRIPLE:
            callback->invoke.void_signed_triple(id, event, (sint32)idx);
            return;
    }
    DEBUG_OUTPUT(fprintf(stderr, "CAS: invalid clip callback kind %d\n", callback->kind));
    abort();
}

static const CAS_MODEL_CALLBACK cas_model_shoot = {CAS_MODEL_SINT32_IDENTITY, .invoke.sint32_identity = PlayerShootCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_clear_impulse = {CAS_MODEL_INTPTR_IDENTITY, .invoke.intptr_identity = cas_clear_impulse_axes};
static const CAS_MODEL_CALLBACK cas_model_jump = {CAS_MODEL_UINT32_PAIR, .invoke.uint32_pair = PlayerJumpCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_edge_grab = {CAS_MODEL_VOID_TRIPLE, .invoke.void_triple = PlayerEdgeGrabCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_grenade = {CAS_MODEL_SINT32_IDENTITY, .invoke.sint32_identity = PlayerGrenadeCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_left_foot = {CAS_MODEL_SINT32_IDENTITY, .invoke.sint32_identity = PlayerLeftFootCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_right_foot = {CAS_MODEL_SINT32_IDENTITY, .invoke.sint32_identity = PlayerRightFootCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_land = {CAS_MODEL_UINT32_IDENTITY, .invoke.uint32_identity = PlayerLandCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_open_door = {CAS_MODEL_UINT32_PAIR, .invoke.uint32_pair = PlayerOpenDoorCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_death_view = {CAS_MODEL_VOID_SIGNED_TRIPLE, .invoke.void_signed_triple = GameCamDeathViewCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_reload_sound = {CAS_MODEL_SINT32_TRIPLE, .invoke.sint32_triple = WeaponPlayReloadSndCASAnimCB};
static const CAS_MODEL_CALLBACK cas_model_radio = {CAS_MODEL_UINT32_SIGNED_PAIR, .invoke.uint32_signed_pair = npc_handle_radio_event};
static const CAS_MODEL_CALLBACK cas_model_song = {CAS_MODEL_SINT32_NONE, .invoke.no_args = cas_play_song};

static const CAS_CLIP_EVENT shoot_events[] = {
    {0x00000001, &cas_model_shoot},
    {0xFFFFFFFF, NULL            },
};

static const CAS_CLIP_EVENT jump_events[] = {
    {0x00000001, &cas_model_clear_impulse},
    {0x00000002, &cas_model_clear_impulse},
    {0x00000003, &cas_model_clear_impulse},
    {0x00000004, &cas_model_clear_impulse},
    {0x00000005, &cas_model_clear_impulse},
    {0x00000006, &cas_model_clear_impulse},
    {0x00000007, &cas_model_clear_impulse},
    {0x00000008, &cas_model_clear_impulse},
    {0x00000009, &cas_model_clear_impulse},
    {0x0000000A, &cas_model_jump         },
    {0x0000000B, &cas_model_clear_impulse},
    {0x0000000C, &cas_model_clear_impulse},
    {0x0000000D, &cas_model_clear_impulse},
    {0x0000000E, &cas_model_clear_impulse},
    {0x0000000F, &cas_model_clear_impulse},
    {0xFFFFFFFF, NULL                    },
};

static const CAS_CLIP_EVENT grab_events0[] = {
    {0x00000001, &cas_model_edge_grab},
    {0x00000009, &cas_model_edge_grab},
    {0xFFFFFFFF, NULL                },
};

static const CAS_CLIP_EVENT grab_events1[] = {
    {0x00000001, &cas_model_edge_grab},
    {0xFFFFFFFF, NULL                },
};

static const CAS_CLIP_EVENT grab_events2[] = {
    {0x00000001, &cas_model_edge_grab},
    {0x0000000A, &cas_model_edge_grab},
    {0x00000015, &cas_model_edge_grab},
    {0x0000001B, &cas_model_edge_grab},
    {0xFFFFFFFF, NULL                },
};

static const CAS_CLIP_EVENT grab_events3[] = {
    {0x00000001, &cas_model_edge_grab},
    {0x00000008, &cas_model_edge_grab},
    {0xFFFFFFFF, NULL                },
};

static const CAS_CLIP_EVENT grab_events4[] = {
    {0x00000001, &cas_model_edge_grab},
    {0x00000008, &cas_model_edge_grab},
    {0xFFFFFFFF, NULL                },
};

static const CAS_CLIP_EVENT grab_events5[] = {
    {0x00000001, &cas_model_edge_grab},
    {0xFFFFFFFF, NULL                },
};

static const CAS_CLIP_EVENT grenade_events0[] = {
    {0x00000014, &cas_model_grenade},
    {0xFFFFFFFF, NULL              },
};

static const CAS_CLIP_EVENT grenade_events1[] = {
    {0x0000000D, &cas_model_grenade},
    {0xFFFFFFFF, NULL              },
};

static const CAS_CLIP_EVENT grenade_events2[] = {
    {0x0000000E, &cas_model_grenade},
    {0xFFFFFFFF, NULL              },
};

static const CAS_CLIP_EVENT grenade_events3[] = {
    {0x0000001A, &cas_model_grenade},
    {0xFFFFFFFF, NULL              },
};

static const CAS_CLIP_EVENT grenade_events4[] = {
    {0x0000000F, &cas_model_grenade},
    {0xFFFFFFFF, NULL              },
};

static const CAS_CLIP_EVENT footstep_events0[] = {
    {0x0000000B, &cas_model_left_foot },
    {0x00000017, &cas_model_right_foot},
    {0xFFFFFFFF, NULL                 },
};

static const CAS_CLIP_EVENT footstep_events1[] = {
    {0x00000003, &cas_model_left_foot },
    {0x0000000D, &cas_model_right_foot},
    {0xFFFFFFFF, NULL                 },
};

static const CAS_CLIP_EVENT footstep_events2[] = {
    {0x00000007, &cas_model_left_foot },
    {0x0000000E, &cas_model_right_foot},
    {0xFFFFFFFF, NULL                 },
};

static const CAS_CLIP_EVENT land_events[] = {
    {0x00000001, &cas_model_land},
    {0xFFFFFFFF, NULL           },
};

static const CAS_CLIP_EVENT door_events[] = {
    {0x00000019, &cas_model_open_door},
    {0xFFFFFFFF, NULL                },
};

static const CAS_CLIP_EVENT death_events[] = {
    {0x00000001, &cas_model_death_view},
    {0xFFFFFFFF, NULL                 },
};

static const CAS_CLIP_EVENT reload_events0[] = {
    {0x00000006, &cas_model_reload_sound},
    {0x00000013, &cas_model_reload_sound},
    {0xFFFFFFFF, NULL                   },
};

static const CAS_CLIP_EVENT reload_events1[] = {
    {0x00000005, &cas_model_reload_sound},
    {0x00000009, &cas_model_reload_sound},
    {0xFFFFFFFF, NULL                   },
};

static const CAS_CLIP_EVENT reload_events2[] = {
    {0x00000004, &cas_model_reload_sound},
    {0x0000000B, &cas_model_reload_sound},
    {0xFFFFFFFF, NULL                   },
};

static const CAS_CLIP_EVENT reload_events3[] = {
    {0x00000006, &cas_model_reload_sound},
    {0x00000012, &cas_model_reload_sound},
    {0xFFFFFFFF, NULL                   },
};

static const CAS_CLIP_EVENT reload_events4[] = {
    {0x00000006, &cas_model_reload_sound},
    {0x0000000F, &cas_model_reload_sound},
    {0xFFFFFFFF, NULL                   },
};

static const CAS_CLIP_EVENT radio_events[] = {
    {0x00000032, &cas_model_radio},
    {0xFFFFFFFF, NULL            },
};

static const CAS_CLIP_EVENT song_events0[] = {
    {0x00000010, &cas_model_song},
    {0xFFFFFFFF, NULL           },
};

static const CAS_CLIP_EVENT song_events1[] = {
    {0x0000000E, &cas_model_song},
    {0xFFFFFFFF, NULL           },
};

static const CAS_CLIP_EVENT song_events2[] = {
    {0x0000000A, &cas_model_song},
    {0xFFFFFFFF, NULL           },
};

static const CAS_CLIP_EVENT song_events3[] = {
    {0x0000000C, &cas_model_song},
    {0xFFFFFFFF, NULL           },
};

static const CAS_CLIP_EVENT song_events4[] = {
    {0x00000009, &cas_model_song},
    {0xFFFFFFFF, NULL           },
};

static void cas_alloc_fail(sint32 line)
{
    EGSDebugAssert(1, NULL, diagnostic_file_cas, line);
    DEBUG_OUTPUT(fprintf(stderr, "SF 800288BC: mandatory allocation failed at s/cas.c:%d\n", line));
    abort();
}

void SYSCasInit(void)
{
    FUNCTION_MARKER(0x80027E2C, "SCUS_942.40");
    cas_release_all();
    cas_runtime.processing.actions = NULL;
    cas_runtime.pending = NULL;
    cas_runtime.blocked_id = -1;
    cas_runtime.blocked_duration = 0;
    cas_runtime.blocked_start = 0;
}

intptr CASInit(sint32 id, CAS_PROFILE *profiles, const CAS_CLIP_ACTION *clips, sint32 capacity)
{
    FUNCTION_MARKER(0x800288BC, "SCUS_942.40");
    GAME_OBJECT *actor = level_object_at(id)->actor;
    CAS_PROFILE *profile = profiles;
    const CAS_SEQUENCE *sequences;
    CHARACTER_ANIMATION *controller;
    CAS_STATE *state;
    uint32 seq_count, idx;
    uint32 *actions;
    intptr reply;
    XASSERT(capacity > 0 && capacity <= 20);
    for (idx = 0; idx < CAS_PROFILE_COUNT; ++idx)
    {
        seq_count = 0;
        sequences = profile->sequences;
        while (sequences && sequences->selector >= 0) /* sf-cas-null-sequence-count repair */
        {
            ++sequences;
            ++seq_count;
        }
        profile->sequence_count = (sint16)(uint16)seq_count;
        ++profile;
    }
    controller = memory_alloc(sizeof(*controller));
    if (!controller)
        cas_alloc_fail(615);
    state = memory_alloc(sizeof(*state));
    if (!state)
        cas_alloc_fail(619);
    *state = (CAS_STATE){0};
    state->pending_actor.actor = actor;
    state->queue_storage_bytes = (uint32)capacity * 4;
    actions = memory_alloc(state->queue_storage_bytes);
    state->queue.actions = actions;
    if (!actions)
        cas_alloc_fail(622);
    state->queue.count = 0;
    state->queue.capacity = (uint8)capacity;
    state->slot = 0xFFFFFFFF;
    state->pending_count = 0;
    for (idx = 0; idx < 3; ++idx)
    {
        state->slots[idx].clip = 255;
        state->slots[idx].phase = 0;
    }
    controller->mode.kind = 1;
    controller->mode.selector = 1;
    controller->state = state;
    controller->profiles = profiles;
    controller->clips = clips;
    actor->character_animation = controller;
    controller->flags[0] = 0;
    actor->character_animation->flags[1] = 0;
    reply = 20;
    if (!cas_runtime.processing.actions)
    {
        cas_runtime.processing.count = 0;
        cas_runtime.processing.capacity = 20;
        cas_runtime.processing.actions = cas_runtime.processing_storage;
        reply = (intptr)cas_runtime.processing.actions;
    }
    controller->owner_next = cas_runtime.owners;
    cas_runtime.owners = controller;
    return reply;
}

CHARACTER_ANIMATION *CASReset(sint32 id)
{
    FUNCTION_MARKER(0x80028A98, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    CHARACTER_ANIMATION *controller = actor->character_animation;
    CAS_STATE *state = controller->state;
    uint32 idx;
    CHARACTER_ANIMATION *fresh;
    state->slot = 0xFFFFFFFF;
    state->pending_count = 0;
    for (idx = 0; idx < 3; ++idx)
    {
        state->slots[idx].clip = 255;
        state->slots[idx].phase = 0;
    }
    controller->mode.kind = 1;
    controller->mode.selector = 2;
    fresh = actor->character_animation;
    fresh->flags[0] = 0;
    fresh = actor->character_animation;
    fresh->flags[1] = 0;
    return fresh;
}

static sint32 cas_queue_action(CAS_ACTION_QUEUE *queue, sint32 action)
{
    FUNCTION_MARKER(0x80028F04, "SCUS_942.40");
    uint32 count = queue->count;
    if (count < (uint32)queue->capacity)
    {
        uint32 *actions = queue->actions;
        queue->count = (uint8)(count + 1);
        actions[count] = action;
    }
    return 1;
}

uintptr CASRequestAction(sint32 id, sint32 action)
{
    FUNCTION_MARKER(0x80028F3C, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    CHARACTER_ANIMATION *controller = actor->character_animation;
    CAS_ACTION_QUEUE *queue = &controller->state->queue;
    uintptr reply = (uintptr)controller;
    if (action)
    {
        if (cas_runtime.blocked_duration)
        {
            if (cas_runtime.blocked_id == actor->identity)
            {
                reply = cas_runtime.blocked_duration < game_update_clock - cas_runtime.blocked_start;
                if (reply)
                {
                    cas_runtime.blocked_duration = 0;
                    cas_runtime.blocked_start = 0;
                }
                return reply;
            }
        }
        /* sf-cas-action-profile-range repair */
        if ((uint32)action >= CAS_PROFILE_COUNT)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: CAS action %d outside profile catalogue\n", action));
            abort();
        }
        reply = (uint8)cas_queue_action(queue, action);
        if (reply)
        {
            CAS_PENDING_ACTOR *node = &controller->state->pending_actor;
            reply = node->linked;
            if (!reply)
                return (uintptr)cas_pending_link(node);
        }
    }
    return reply;
}

static sint32 cas_take_actions(CAS_ACTION_QUEUE *queue)
{
    uint32 idx = 0;
    uint8 *seen;
    sint32 reply;
    FUNCTION_MARKER(0x80029CC4, "SCUS_942.40");
    XASSERT(queue->count <= queue->capacity && queue->count <= 20);
    cas_runtime.processing.count = queue->count;
    reply = queue->count;
    if (reply)
    {
        do
        {
            XASSERT(queue->actions[idx] < CAS_PROFILE_COUNT);
            seen = &cas_runtime.seen[queue->actions[idx]];
            if (*seen)
                cas_runtime.processing.actions[idx] = 0;
            else
            {
                uint32 *dst, action;
                *seen = 1;
                dst = cas_runtime.processing.actions;
                action = queue->actions[idx];
                dst[idx] = action;
            }
            ++idx;
            queue->actions[idx - 1] = 0;
            reply = idx < queue->count;
        } while (reply);
    }
    queue->count = 0;
    return reply;
}

void CASProcess(void)
{
    FUNCTION_MARKER(0x80029D88, "SCUS_942.40");
    CAS_PENDING_ACTOR *node = cas_runtime.pending;
    while (node)
    {
        CAS_PENDING_ACTOR *cur = node;
        GAME_OBJECT *actor = cur->actor;
        CHARACTER_ANIMATION *controller = actor->character_animation;
        CAS_ACTION_QUEUE *queue;
        node = cur->next;
        queue = &controller->state->queue;
        cas_pending_unlink(cur);
        if ((uint32)actor->identity != player_actor_index)
        {
            if (!(actor->state->flags & 0x200))
                continue;
        }
        cas_complete_slots(actor);
        cas_take_actions(queue);
        cas_process_actions(actor, &cas_runtime.processing);
    }
}

static const CAS_SEQUENCE *CASGetAnimSequence(const CAS_PROFILE *profile, sint32 selector, sint32 param)
{
    FUNCTION_MARKER(0x800282C4, "SCUS_942.40");
    static const CAS_SEQUENCE fallback = {
        .selector = -1, .clips = {255, 255, 255},
             .priority = 255
    };
    const CAS_SEQUENCE *sequences = profile->sequences;
    uint32 idx = 0;
    if (!sequences)
        return &fallback;
    for (;;)
    {
        const CAS_SEQUENCE *seq = &sequences[idx];
        if (seq->selector <= 0)
            return seq;
        if (seq->selector == selector)
        {
            if (!seq->variant || seq->variant == param)
                return seq;
        }
        ++idx;
    }
}

static sint32 cas_choose_variant(GAME_OBJECT *actor, const CAS_PROFILE *profile, const CAS_MODE *mode)
{
    FUNCTION_MARKER(0x800287AC, "SCUS_942.40");
    uint32 priority = 255;
    sint32 chosen = -1;
    sint32 count = profile->sequence_count;
    if (count > 0)
    {
        const CAS_SEQUENCE *sequences = profile->sequences;
        uint32 flags = actor->character_animation->flags[0];
        for (sint32 idx = 0; idx < count; ++idx)
        {
            const CAS_SEQUENCE *seq = &sequences[idx];
            if (!(flags & 1u << (seq->variant & 31u)))
                continue;
            if (priority < seq->priority)
                continue;
            if (seq->selector > 0 && seq->selector != mode->selector)
                continue;
            if (seq->clips[0] != 255 || seq->clips[1] != 255 || seq->clips[2] != 255 || seq->mode.kind || seq->mode.selector || seq->next_action || seq->callback || seq->effect)
            {
                priority = seq->priority;
                chosen = seq->variant;
            }
        }
    }
    return chosen != -1 ? chosen : 0;
}

static sint32 cas_profile_allowed(GAME_OBJECT *actor, const CAS_PROFILE *profile, const CAS_MODE *mode)
{
    FUNCTION_MARKER(0x800283E0, "SCUS_942.40");
    CAS_STATE *state = actor->character_animation->state;
    uint32 slot_idx = state->slot;
    uint32 matched;
    XASSERT(slot_idx == 0xFFFFFFFFu || slot_idx < CAS_SLOT_COUNT);
    if (slot_idx != 0xFFFFFFFF && state->slots[slot_idx].phase == 2)
        return 1;
    if (profile->kind_mask && !(profile->kind_mask & 1u << (mode->kind & 31u)) || profile->excluded == 0xFFFFFFFF && actor->character_animation->flags[0])
        return 0;
    matched = actor->character_animation->flags[0] & profile->required;
    if (matched != profile->required || profile->excluded == 0xFFFFFFFF && actor->character_animation->flags[0] != matched)
        return 0;
    return (actor->character_animation->flags[0] & profile->excluded) == 0;
}

static uint32 cas_apply_profile(GAME_OBJECT *actor, const CAS_PROFILE *profile, const CAS_MODE *mode, sint32 param)
{
    FUNCTION_MARKER(0x800284C8, "SCUS_942.40");
    CHARACTER_ANIMATION *controller = actor->character_animation;
    CAS_STATE *state = controller->state;
    const CAS_CLIP_ACTION *clips = controller->clips;
    uint32 overridden = 0;
    const VECTOR *bounds;
    if (clips)
    {
        uint32 selected = state->slot;
        XASSERT(selected == 0xFFFFFFFFu || selected < CAS_SLOT_COUNT);
        if (selected != 0xFFFFFFFF && state->slots[selected].phase == 2)
        {
            uint8 selector = mode->selector;
            const CAS_SEQUENCE *seq = CASGetAnimSequence(profile, selector, param);
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                uint32 clip_id = seq->clips[idx];
                if (clip_id != 255)
                {
                    const CAS_CLIP_ACTION *clip;
                    XASSERT(clip_id < CAS_CLIP_COUNT);
                    controller = actor->character_animation;
                    clip = &controller->clips[clip_id];
                    overridden = 1;
                    controller->flags[0] |= clip->set_flags;
                    controller = actor->character_animation;
                    controller->flags[0] &= ~clip->clear_flags;
                }
            }
        }
    }
    if (!overridden)
    {
        controller = actor->character_animation;
        controller->flags[0] |= profile->set_flags;
        controller = actor->character_animation;
        controller->flags[0] &= ~profile->clear_flags;
    }
    bounds = profile->bounds;
    if (bounds)
    {
        ANIMATION_MASTER *master = actor->animation->master;
        for (uint32 corner = 0; corner < 2; ++corner)
        {
            VECTOR bound = bounds[corner];
            master->bounds[corner] = bound;
        }
    }
    if (mode->kind != 1)
        return 0x100000;
    controller = actor->character_animation;
    uint32 flags = controller->flags[0];
    if (!(flags & 0x100000))
        return 0xFFEF0000;
    flags &= 0xFFEFFFFF;
    controller->flags[0] = flags;
    return flags;
}

static uint32 cas_transition_clip(GAME_OBJECT *actor, sint32 prev_clip, sint32 next_clip)
{
    CHARACTER_ANIMATION *controller;
    const CAS_CLIP_ACTION *clips, *clip;
    uint32 reply = 0;
    FUNCTION_MARKER(0x80028720, "SCUS_942.40");
    controller = actor->character_animation;
    clips = controller->clips;
    XASSERT(prev_clip == -1 || (uint32)prev_clip < CAS_CLIP_COUNT);
    XASSERT(next_clip == -1 || (uint32)next_clip < CAS_CLIP_COUNT);
    if (prev_clip != -1)
    {
        clip = &clips[(uint32)prev_clip];
        controller->flags[1] &= ~clip->clear_blocked;
        controller = actor->character_animation;
        reply = ~clip->clear_flags;
        controller->flags[0] &= reply;
    }
    if (next_clip != -1)
    {
        clip = &clips[(uint32)next_clip];
        controller = actor->character_animation;
        controller->flags[1] |= clip->set_blocked;
        controller = actor->character_animation;
        reply = controller->flags[0] | clip->set_flags;
        controller->flags[0] = reply;
    }
    return reply;
}

static uint32 cas_complete_slots(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x800297A8, "SCUS_942.40");
    CHARACTER_ANIMATION *controller = actor->character_animation;
    CAS_STATE *state = controller->state;
    for (uint32 slot_idx = 0; slot_idx < CAS_SLOT_COUNT; ++slot_idx)
    {
        CAS_SLOT *slot = &state->slots[slot_idx];
        if (slot->phase == 2)
        {
            uint32 profile_idx = slot->profile_idx;
            sint32 param;
            uint32 clip_id;
            CAS_PROFILE *profiles, *profile;
            const CAS_CLIP_ACTION *clips, *clip;
            controller = actor->character_animation;
            param = slot->param;
            clip_id = slot->clip;
            profiles = controller->profiles;
            clips = controller->clips;
            state->slot = slot_idx;
            XASSERT(profile_idx < CAS_PROFILE_COUNT && clip_id < CAS_CLIP_COUNT);
            profile = &profiles[profile_idx];
            clip = &clips[clip_id];
            cas_apply_profile(actor, profile, &slot->mode, param);
            if (clip->on_complete)
            {
                const CAS_ACTION_CALLBACK *callback = profile->callback;
                if (callback)
                {
                    cas_action_dispatch(callback, actor->identity, profile_idx);
                }
            }
            if (clip->emit_effect)
            {
                uint32 effect = profile->effect;
                if (effect)
                {
                    sint32 id = actor->identity;
                    SysPostMessage(effect & 255, 5, id, id, 0, 0, 0, 0);
                }
            }
            slot->phase = 0;
            slot->clip = 255;
            slot->profile_idx = 0;
            slot->mode.kind = 0;
            slot->mode.selector = 0;
            slot->param = 0;
        }
    }
    return 0;
}

static uint32 cas_pending_append(CAS_STATE *state, uint32 id, const CAS_MODE *mode, sint32 param, CAS_PROFILE *profile)
{
    sint32 count = state->pending_count;
    XASSERT(count >= 0 && count < 32767);
    if (count < 0 || count >= 32767)
    {
        DEBUG_OUTPUT(fprintf(stderr, "CAS: invalid pending event count %d\n", count));
        abort();
    }
    if ((uint32)count == state->pending_capacity)
    {
        uint32 capacity = state->pending_capacity ? state->pending_capacity * 2 : 3;
        CAS_PENDING_EVENT *events;
        if (capacity > 32767)
            capacity = 32767;
        events = realloc(state->pending, capacity * sizeof(*events));
        if (!events)
        {
            DEBUG_OUTPUT(fprintf(stderr, "CAS: pending event allocation failed\n"));
            abort();
        }
        state->pending = events;
        state->pending_capacity = capacity;
    }
    CAS_PENDING_EVENT *event = &state->pending[count];
    event->id = id;
    event->mode = *mode;
    event->param = param;
    event->profile = profile;
    state->pending_count = (sint16)(count + 1);
    return count + 1;
}

static intptr cas_track_event(ANIMATION *anim, uint32 signal, void *payload)
{
    FUNCTION_MARKER(0x80027E50, "SCUS_942.40");
    CAS_PLAYBACK *playback = payload;
    uint32 id = playback->id;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    uint32 clip_id = playback->clip;
    ANIMATION_TRACK *track = EGSDisplayGetHA(actor->animation, (sint32)clip_id);
    CHARACTER_ANIMATION *controller;
    CAS_STATE *state;
    const CAS_CLIP_ACTION *clips, *clip;
    const CAS_CLIP_EVENT *events;
    sint32 slot_idx = -1;
    uint32 event_idx, idx;
    track->event_mask &= ~signal;
    controller = actor->character_animation;
    state = controller->state;
    clips = controller->clips;
    if (!clips)
        return (intptr)controller;
    clip_id = playback->clip;
    XASSERT(clip_id < CAS_CLIP_COUNT);
    clip = &clips[clip_id];
    events = clip->events;
    if (clip->enabled)
    {
        if (signal == 0x80000000)
            cas_transition_clip(actor, (sint32)clip_id, -1);
        if (events && events->code != 0xFFFFFFFF)
        {
            const CAS_CLIP_EVENT *event = events;
            uint32 kind = signal & 0xFFFF0000;
            event_idx = 0;
            for (;;)
            {
                uint8 matched = 0;
                if (kind == 0x04000000 && (signal & 255) == event->code)
                {
                    uint32 next_event = 0xFFFFFFFF;
                    matched = 1;
                    if (event[1].code != 0xFFFFFFFF)
                        next_event = event_idx + 1;
                    else
                    {
                        const CAS_SEQUENCE *seq = CASGetAnimSequence(playback->profile, playback->mode.selector, playback->param);
                        if ((uint32)track->channel == 0x8000 && seq->policy[0] == -1 || (uint32)track->channel == 0x4000 && seq->policy[1] == -1 || seq->policy[2] == -1)
                            next_event = 0;
                    }
                    if (next_event != 0xFFFFFFFF)
                    {
                        track->event_mask = track->event_mask & 0xFFFFFF00 | events[next_event].code | 0x04000000;
                    }
                }
                else if (kind == 0x80000000 && event->code == 0xFFFFFFFF)
                    matched = 1;
                if (matched)
                {
                    const CAS_MODEL_CALLBACK *callback = event->callback;
                    cas_clip_event_dispatch(callback, actor->identity, ((uint8)playback->profile->action), event_idx);
                    break;
                }
                ++event;
                ++event_idx;
                if (event->code == 0xFFFFFFFF)
                    break;
            }
        }
    }
    for (idx = 0; idx < CAS_SLOT_COUNT; ++idx)
    {
        uint32 slot_clip = state->slots[idx].clip;
        if (slot_clip != 255 && slot_clip == playback->clip)
        {
            slot_idx = idx;
            break;
        }
    }
    if (slot_idx != -1)
    {
        CAS_SLOT *slot = &state->slots[slot_idx];
        if (slot->phase == 1 && (signal & 0xFFFF0000) == clip->event_mask)
        {
            slot->phase = 2;
            slot->profile_idx = (uint8)playback->profile->action;
            slot->mode.kind = playback->mode.kind;
            slot->mode.selector = playback->mode.selector;
            slot->param = playback->param;
            CASRequestAction(actor->identity, 91);
        }
    }
    if (signal == 0x80000000)
    {
        const CAS_SEQUENCE *seq = CASGetAnimSequence(playback->profile, playback->mode.selector, playback->param);
        uint8 action = seq->next_action;
        if (action)
            CASRequestAction(actor->identity, action);
        if (!seq->callback && !seq->effect)
            return 0;
        cas_pending_append(state, playback->id, &playback->mode, playback->param, playback->profile);
        return (intptr)CASRequestAction(actor->identity, 91);
    }
    return (sint32)0x80000000;
}

static uint32 cas_sequence_allowed(GAME_OBJECT *actor, const CAS_PROFILE *profile, const CAS_MODE *mode, sint32 param)
{
    FUNCTION_MARKER(0x8002833C, "SCUS_942.40");
    CAS_STATE *state = actor->character_animation->state;
    uint32 slot_idx = state->slot;
    const CAS_SEQUENCE *seq;
    uint32 flags;
    XASSERT(slot_idx == 0xFFFFFFFFu || slot_idx < CAS_SLOT_COUNT);
    if (slot_idx != 0xFFFFFFFF && state->slots[slot_idx].phase == 2)
        return 0;
    seq = CASGetAnimSequence(profile, mode->selector, param);
    flags = actor->character_animation->flags[1];
    if (!(flags & seq->blocked[0]))
        return 1;
    return (flags & seq->blocked[1]) == 0;
}

static uint32 cas_publish_sequence(GAME_OBJECT *actor, CAS_PROFILE *profile, const CAS_MODE *mode, sint32 param)
{
    FUNCTION_MARKER(0x80029048, "SCUS_942.40");
    CHARACTER_ANIMATION *controller = actor->character_animation;
    const CAS_CLIP_ACTION *clips = controller->clips;
    CAS_STATE *state = controller->state;
    uint8 mode_kind = mode->kind;
    uint8 mode_sel = mode->selector;
    uint8 seq_sel = mode->selector;
    const CAS_SEQUENCE *seq = CASGetAnimSequence(profile, seq_sel, param);
    sint32 upper_clip = 255;
    uint16 lower_clip = 255;
    sint32 channel = 0;
    sint32 policy = 0;
    uint32 restoring = 0;
    uint32 attempted = 0;
    uint32 reply;
    if (seq->mode.kind)
    {
        controller = actor->character_animation;
        controller->mode.kind = seq->mode.kind;
        controller = actor->character_animation;
        controller->mode.selector = seq->mode.selector;
    }
    reply = 255;
    if (seq->clips[0] == 255 && seq->clips[1] == 255 && seq->clips[2] == 255)
    {
        uint32 next_action = seq->next_action;
        if (next_action)
            CASRequestAction(actor->identity, next_action);
        if (!seq->callback)
        {
            reply = seq->effect;
            if (!reply)
                return reply;
        }
        CAS_MODE event_mode = {mode_kind, mode_sel};
        return cas_pending_append(state, actor->identity, &event_mode, param, profile);
    }
    if (!clips)
        return reply;
    CAS_MODE select_mode = {mode_kind, mode_sel};
    reply = (uint8)cas_sequence_allowed(actor, profile, &select_mode, param);
    if (!reply)
        return reply;
    if (!actor->animation->scene_node)
    {
        reply = player_actor_index;
        if ((uint32)actor->identity != reply)
            return reply;
    }
    do
    {
        uint32 mask = 0;
        uint32 choice;
        uint32 playback_idx;
        sint32 clip_id;
        ANIMATION_TRACK *track;
        if (channel == 0)
        {
            playback_idx = 0;
            choice = seq->clips[2];
            policy = seq->policy[2];
        }
        else if (channel == 0x4000)
        {
            if ((sint16)upper_clip == 255 || (sint16)upper_clip == -666)
            {
                choice = seq->clips[1];
                policy = seq->policy[1];
            }
            else
            {
                choice = upper_clip;
                restoring = 1;
            }
            playback_idx = 1;
        }
        else
        {
            if ((sint16)lower_clip == 255 || (sint16)lower_clip == -666)
            {
                choice = seq->clips[0];
                policy = seq->policy[0];
            }
            else
            {
                choice = lower_clip;
                restoring = 1;
            }
            playback_idx = 0;
        }
        if (channel == 0 || channel == 0x8000)
        {
            if (actor->character_animation->flags[1] & seq->blocked[0])
                choice = 255;
        }
        else if (channel == 0x4000)
        {
            if (actor->character_animation->flags[1] & seq->blocked[1])
                choice = 255;
        }
        clip_id = (sint16)choice;
        if (clip_id == 255)
            goto next_channel;
        XASSERT((uint32)clip_id < CAS_CLIP_COUNT);
        track = EGSDisplayGetHAWithType(actor->animation, channel);
        if (track && track->id == clip_id && policy != -2 && (sint16)lower_clip == 255 && (sint16)upper_clip == 255 && policy != -3)
            goto next_channel;
        if (policy == -3)
            policy = 0;
        if (track)
        {
            if (restoring)
                policy = track->repeats;
            EGSDisplayHAStop(actor->animation, track->id);
        }
        if (policy == -2)
            goto next_channel;
        attempted = 1;
        EGSDisplayHAStart3(actor->animation, clip_id, policy, channel);
        if (channel == 0x8000 && (sint16)lower_clip == 255)
        {
            if (seq->clips[1] == 255)
            {
                ANIMATION_TRACK *prev = EGSDisplayGetHAWithType(actor->animation, 0x4000);
                if (prev)
                    upper_clip = (uint16)prev->id;
            }
            else
                upper_clip = -666;
        }
        else if (channel == 0x4000 && (sint16)upper_clip == 255)
        {
            if (seq->clips[0] == 255)
            {
                ANIMATION_TRACK *prev = EGSDisplayGetHAWithType(actor->animation, 0x8000);
                if (prev)
                    lower_clip = prev->id;
            }
            else
                lower_clip = (uint16)-666;
        }
        const CAS_CLIP_ACTION *clip = &clips[(uint32)clip_id];
        if (clip->enabled)
        {
            cas_transition_clip(actor, -1, clip_id);
            if (clip->event_mask)
            {
                uint32 slot_idx;
                if (state->slot == 0xFFFFFFFF)
                {
                    for (uint32 idx = 0; idx < CAS_SLOT_COUNT; ++idx)
                    {
                        if (!state->slots[idx].phase)
                        {
                            state->slot = idx;
                            break;
                        }
                    }
                }
                slot_idx = state->slot;
                XASSERT(slot_idx < CAS_SLOT_COUNT);
                if (slot_idx >= CAS_SLOT_COUNT)
                {
                    DEBUG_OUTPUT(fprintf(stderr, "CAS: no slot for animation %d\n", clip_id));
                    abort();
                }
                state->slots[slot_idx].phase = 1;
                slot_idx = state->slot;
                state->slots[slot_idx].clip = clip_id;
                mask |= clips[(uint32)clip_id].event_mask;
            }
            const CAS_CLIP_EVENT *events = clips[(uint32)clip_id].events;
            if (events)
                mask |= 0x4000000 | (uint8)events->code;
        }
        mask |= 0x80000000;
        if (!restoring)
        {
            CAS_PLAYBACK *playback = &state->playback[playback_idx];
            playback->clip = clip_id;
            playback->id = actor->identity;
            playback->profile = profile;
            playback->mode.kind = mode_kind;
            playback->param = param;
            playback->mode.selector = mode_sel;
        }
        track = EGSDisplayGetHAWithType(actor->animation, channel);
        track->callback = cas_track_event;
        track->event_mask = mask;
        track->payload = &state->playback[playback_idx];
    next_channel:
        if (restoring || channel == 0x8000 && (sint16)lower_clip == -666 || channel == 0x4000 && (sint16)upper_clip == -666)
            channel = -1;
        else if (channel == 0)
            channel = 0x4000;
        else if (channel == 0x4000 || (sint16)lower_clip != 255)
            channel = 0x8000;
        else if ((sint16)upper_clip != 255)
            channel = 0x4000;
        else
            channel = -1;
    } while (channel != -1);
    reply = attempted;
    if (attempted)
    {
        ANIMATION *anim = actor->animation;
        reply = anim->flags[0] & 0x10;
        if (reply)
        {
            EGSDisplayAnimateHMD(anim);
            frame_update_hierarchy(actor->animation->frame);
            anim = actor->animation;
            anim->flags[0] = (uint8)(anim->flags[0] | 4);
            anim = actor->animation;
            reply = anim->flags[0] & 0xEF;
            anim->flags[0] = (uint8)reply;
        }
    }
    return reply;
}

static sint32 cas_process_actions(GAME_OBJECT *actor, CAS_ACTION_QUEUE *queue)
{
    FUNCTION_MARKER(0x80029924, "SCUS_942.40");
    CHARACTER_ANIMATION *controller = actor->character_animation;
    CAS_STATE *state = controller->state;
    const CAS_CLIP_ACTION *clips = controller->clips;
    uint32 retry;
    XASSERT(queue->count <= queue->capacity && queue->count <= 20);
    do
    {
        uint32 action_idx = 0;
        retry = 0;
        if (queue->count)
        {
            for (;;)
            {
                uint32 *actions;
                uint32 profile_idx = queue->actions[action_idx];
                if (profile_idx)
                {
                    XASSERT(profile_idx < CAS_PROFILE_COUNT);
                    sint32 param = 0;
                    CAS_PROFILE *profile;
                    const CAS_MODE *mode;
                    uint32 slot_idx;
                    sint32 pending_count;
                    controller = actor->character_animation;
                    cas_runtime.seen[profile_idx] = 0;
                    profile = &controller->profiles[profile_idx];
                    mode = &controller->mode;
                    if (profile->sequences)
                        param = cas_choose_variant(actor, profile, mode);
                    state->slot = 0xFFFFFFFF;
                    for (slot_idx = 0; slot_idx < CAS_SLOT_COUNT; ++slot_idx)
                    {
                        CAS_SLOT *slot = &state->slots[slot_idx];
                        if (slot->clip == 255)
                            continue;
                        for (uint32 channel_idx = 0; channel_idx < 3; ++channel_idx)
                        {
                            uint8 selector = mode->selector;
                            const CAS_SEQUENCE *seq = CASGetAnimSequence(profile, selector, param);
                            if (slot->clip == (uint32)seq->clips[channel_idx])
                            {
                                state->slot = slot_idx;
                                goto slot_found;
                            }
                        }
                    }
                slot_found:
                    if ((uint8)cas_profile_allowed(actor, profile, mode))
                    {
                        uint32 immediate = 0;
                        cas_publish_sequence(actor, profile, mode, param);
                        cas_apply_profile(actor, profile, mode, param);
                        if (!clips)
                            immediate = 1;
                        else
                        {
                            if (state->slot == 0xFFFFFFFF || state->slots[state->slot].phase != 1)
                                immediate = 1;
                        }
                        if (immediate)
                        {
                            const CAS_ACTION_CALLBACK *callback = profile->callback;
                            if (callback)
                                cas_action_dispatch(callback, actor->identity, profile_idx);
                            uint32 effect = profile->effect;
                            if (effect)
                            {
                                sint32 id = actor->identity;
                                SysPostMessage(effect & 255, 2, id, id, 0, 0, 0, 0);
                            }
                        }
                        retry = 1;
                        actions = queue->actions;
                        actions[action_idx] = 0;
                    }
                    pending_count = state->pending_count;
                    if (pending_count)
                    {
                        if (pending_count > 0)
                        {
                            sint32 pending_idx = 0;
                            do
                            {
                                CAS_PENDING_EVENT *pending = &state->pending[pending_idx];
                                CAS_PROFILE *pending_profile = pending->profile;
                                uint8 selector = pending->mode.selector;
                                sint32 pending_param = pending->param;
                                const CAS_SEQUENCE *seq = CASGetAnimSequence(pending_profile, selector, pending_param);
                                const CAS_ACTION_CALLBACK *callback = seq->callback;
                                uint32 effect;
                                if (callback)
                                {
                                    cas_action_dispatch(callback, ((sint16)pending->id), ((uint8)pending->profile->action));
                                }
                                effect = seq->effect;
                                if (effect)
                                {
                                    sint32 id = actor->identity;
                                    SysPostMessage(effect, 5, id, id, 0, 0, 0, 0);
                                }
                                pending_count = state->pending_count;
                                ++pending_idx;
                            } while (pending_idx < pending_count);
                        }
                        state->pending_count = 0;
                    }
                }
                uint32 action_count = queue->count;
                ++action_idx;
                if (action_idx >= action_count)
                    break;
            }
        }
    } while (retry);
    queue->count = 0;
    return 0;
}

static uint32 InitAnimStruct(CAS_CLIP_ACTION *clips, sint32 count, uint32 reply)
{
    FUNCTION_MARKER(0x80150F78, "FULL.INIT.OVL");
    for (sint32 idx = 0; idx < count;)
    {
        clips->enabled = 0;
        clips->set_blocked = 0;
        clips->clear_blocked = 0;
        clips->set_flags = 0;
        clips->clear_flags = 0;
        clips->event_mask = 0;
        clips->events = NULL;
        ++idx;
        reply = idx < count;
        ++clips;
    }
    return reply;
}

uint32 CASAnimInit(void)
{
    uint32 set_blocked, clear_blocked, reply;
    FUNCTION_MARKER(0x80150FBC, "FULL.INIT.OVL");
    InitAnimStruct(cas_clips, CAS_CLIP_COUNT, 0);
    cas_clips[144].events = land_events;
    cas_clips[146].events = land_events;
    cas_clips[97].events = land_events;
    cas_clips[98].events = land_events;
    cas_clips[43].events = land_events;
    cas_clips[144].enabled = 0x00000001;
    cas_clips[146].enabled = 0x00000001;
    cas_clips[97].enabled = 0x00000001;
    cas_clips[98].enabled = 0x00000001;
    cas_clips[43].enabled = 0x00000001;
    cas_clips[89].enabled = 0x00000001;
    cas_clips[89].clear_flags = 0x00000020;
    cas_clips[89].events = shoot_events;
    cas_clips[92].enabled = 0x00000001;
    cas_clips[92].clear_flags = 0x00000020;
    cas_clips[92].events = shoot_events;
    cas_clips[110].enabled = 0x00000001;
    cas_clips[110].clear_flags = 0x00000020;
    cas_clips[110].events = shoot_events;
    cas_clips[111].enabled = 0x00000001;
    cas_clips[111].clear_flags = 0x00000020;
    cas_clips[111].events = shoot_events;
    cas_clips[53].enabled = 0x00000001;
    cas_clips[53].clear_flags = 0x00000020;
    cas_clips[53].events = shoot_events;
    cas_clips[54].enabled = 0x00000001;
    cas_clips[54].clear_flags = 0x00000020;
    cas_clips[54].events = shoot_events;
    cas_clips[4].enabled = 0x00000001;
    cas_clips[4].clear_flags = 0x00000020;
    cas_clips[4].events = shoot_events;
    cas_clips[6].enabled = 0x00000001;
    cas_clips[6].clear_flags = 0x00000020;
    cas_clips[6].events = shoot_events;
    cas_clips[135].events = shoot_events;
    cas_clips[138].events = shoot_events;
    cas_clips[135].enabled = 0x00000001;
    cas_clips[135].clear_flags = 0x00000020;
    cas_clips[138].enabled = 0x00000001;
    cas_clips[138].clear_flags = 0x00000020;
    cas_clips[114].enabled = 0x00000001;
    cas_clips[114].clear_flags = 0x01000000;
    cas_clips[114].clear_blocked = 0x00000102;
    cas_clips[115] = cas_clips[114];
    cas_clips[141] = cas_clips[114];
    cas_clips[142] = cas_clips[114];
    cas_clips[95] = cas_clips[114];
    cas_clips[96] = cas_clips[114];
    cas_clips[61] = cas_clips[114];
    cas_clips[62] = cas_clips[114];
    cas_clips[63] = cas_clips[114];
    cas_clips[10] = cas_clips[114];
    cas_clips[11] = cas_clips[114];
    cas_clips[12] = cas_clips[114];
    cas_clips[121].enabled = 0x00000001;
    cas_clips[121].set_flags = 0x01000000;
    cas_clips[121].set_blocked = 0x00000102;
    cas_clips[122] = cas_clips[121];
    cas_clips[148] = cas_clips[121];
    cas_clips[149] = cas_clips[121];
    cas_clips[102] = cas_clips[121];
    cas_clips[103] = cas_clips[121];
    cas_clips[68] = cas_clips[121];
    cas_clips[69] = cas_clips[121];
    cas_clips[70] = cas_clips[121];
    cas_clips[14] = cas_clips[121];
    cas_clips[15] = cas_clips[121];
    cas_clips[16] = cas_clips[121];
    cas_clips[52].enabled = 0x00000001;
    cas_clips[118].enabled = 0x00000001;
    cas_clips[118].on_complete = 0x00000001;
    cas_clips[118].event_mask = 0x80000000;
    cas_clips[118].set_flags = 0x00080000;
    cas_clips[118].clear_flags = 0x00080000;
    cas_clips[118].set_blocked = 0x00000006;
    cas_clips[118].clear_blocked = 0x00000006;
    cas_clips[119] = cas_clips[118];
    cas_clips[74].enabled = 0x00000001;
    cas_clips[74].on_complete = 0x00000001;
    cas_clips[74].set_flags = 0x00080000;
    cas_clips[74].event_mask = 0x80000000;
    cas_clips[74].clear_flags = 0x00180000;
    cas_clips[74].set_blocked = 0x00000006;
    cas_clips[74].clear_blocked = 0x00000006;
    cas_clips[75] = cas_clips[74];
    cas_clips[58].enabled = 0x00000001;
    cas_clips[58].set_blocked = 0x00000046;
    cas_clips[58].clear_blocked = 0x00000046;
    cas_clips[59] = cas_clips[58];
    cas_clips[60] = cas_clips[58];
    cas_clips[17].enabled = 0x00000001;
    cas_clips[17].set_blocked = 0x00000006;
    cas_clips[17].clear_blocked = 0x00000006;
    cas_clips[124].enabled = 0x00000001;
    cas_clips[124].set_flags = 0x08000008;
    cas_clips[124].clear_flags = 0x08000000;
    cas_clips[124].on_complete = 0x00000001;
    cas_clips[124].event_mask = 0x80000000;
    cas_clips[125] = cas_clips[124];
    cas_clips[104].enabled = 0x00000001;
    cas_clips[104].set_flags = 0x04000008;
    cas_clips[104].clear_flags = 0x04000008;
    cas_clips[104].set_blocked = 0x00000002;
    cas_clips[104].clear_blocked = 0x00000002;
    cas_clips[104].on_complete = 0x00000001;
    cas_clips[104].event_mask = 0x80000000;
    cas_clips[105] = cas_clips[104];
    cas_clips[81].enabled = 0x00000001;
    cas_clips[81].events = grab_events0;
    cas_clips[82].events = grab_events1;
    cas_clips[81].set_flags = 0x00082000;
    cas_clips[81].clear_flags = 0x00882000;
    cas_clips[81].event_mask = 0x80000000;
    cas_clips[81].on_complete = 0x00000001;
    cas_clips[82].enabled = 0x00000001;
    cas_clips[82].set_flags = 0x00082000;
    cas_clips[82].clear_flags = 0x00882000;
    cas_clips[82].event_mask = 0x80000000;
    cas_clips[82].on_complete = 0x00000001;
    cas_clips[0].enabled = 0x00000001;
    cas_clips[0].set_blocked = 0x00000082;
    cas_clips[0].clear_blocked = 0x00000082;
    cas_clips[0].events = grab_events2;
    cas_clips[109].enabled = 0x00000001;
    cas_clips[48].enabled = 0x00000001;
    cas_clips[46].enabled = 0x00000001;
    cas_clips[45].enabled = 0x00000001;
    cas_clips[49].enabled = 0x00000001;
    cas_clips[47].enabled = 0x00000001;
    cas_clips[120].enabled = 0x00000001;
    cas_clips[120].set_flags = 0x00000800;
    cas_clips[120].clear_flags = 0x00000800;
    cas_clips[120].set_blocked = 0x00000002;
    cas_clips[120].clear_blocked = 0x00000002;
    cas_clips[120].events = grenade_events0;
    cas_clips[147] = cas_clips[120];
    cas_clips[147].events = grenade_events1;
    cas_clips[99] = cas_clips[120];
    cas_clips[99].events = grenade_events2;
    cas_clips[64] = cas_clips[120];
    cas_clips[64].events = grenade_events3;
    cas_clips[13] = cas_clips[120];
    cas_clips[13].events = grenade_events4;
    cas_clips[100].enabled = 0x00000001;
    cas_clips[100].set_flags = 0x00000400;
    cas_clips[100].clear_flags = 0x00000400;
    cas_clips[100].events = song_events0;
    cas_clips[101] = cas_clips[100];
    cas_clips[101].events = song_events1;
    cas_clips[126] = cas_clips[100];
    cas_clips[126].events = song_events2;
    cas_clips[127] = cas_clips[100];
    cas_clips[127].events = song_events3;
    cas_clips[71] = cas_clips[100];
    cas_clips[71].events = song_events4;
    cas_clips[72] = cas_clips[100];
    cas_clips[72].events = song_events4;
    cas_clips[73] = cas_clips[100];
    cas_clips[73].events = song_events4;
    cas_clips[50].enabled = 0x00000001;
    cas_clips[50].clear_flags = 0x00001000;
    cas_clips[50].events = jump_events;
    cas_clips[50].set_flags = 0x00801000;
    cas_clips[123].enabled = 0x00000001;
    cas_clips[123].set_flags = 0x01000000;
    cas_clips[123].clear_flags = 0x01000000;
    cas_clips[123].set_blocked = 0x00000022;
    cas_clips[123].clear_blocked = 0x00000022;
    cas_clips[123].on_complete = 0x00000001;
    cas_clips[123].event_mask = 0x80000000;
    cas_clips[123].events = reload_events0;
    cas_clips[136] = cas_clips[123];
    cas_clips[136].events = reload_events3;
    cas_clips[90] = cas_clips[123];
    cas_clips[90].events = reload_events1;
    cas_clips[113] = cas_clips[123];
    cas_clips[113].events = reload_events2;
    cas_clips[112] = cas_clips[123];
    set_blocked = cas_clips[112].set_blocked;
    clear_blocked = cas_clips[112].clear_blocked;
    cas_clips[112].set_blocked = set_blocked | 0x10;
    cas_clips[112].clear_blocked = clear_blocked | 0x10;
    cas_clips[139] = cas_clips[123];
    set_blocked = cas_clips[139].set_blocked;
    clear_blocked = cas_clips[139].clear_blocked;
    cas_clips[139].set_blocked = set_blocked | 0x10;
    cas_clips[139].clear_blocked = clear_blocked | 0x10;
    cas_clips[140] = cas_clips[123];
    cas_clips[140].events = reload_events3;
    cas_clips[94] = cas_clips[123];
    cas_clips[94].events = reload_events2;
    cas_clips[93] = cas_clips[123];
    cas_clips[93].set_blocked = 0x00000012;
    cas_clips[93].clear_blocked = 0x00000012;
    cas_clips[93].events = reload_events2;
    cas_clips[57] = cas_clips[123];
    cas_clips[57].events = reload_events2;
    cas_clips[56] = cas_clips[123];
    cas_clips[56].events = reload_events2;
    cas_clips[55] = cas_clips[123];
    set_blocked = cas_clips[55].set_blocked;
    clear_blocked = cas_clips[55].clear_blocked;
    cas_clips[55].events = reload_events2;
    cas_clips[55].set_blocked = set_blocked | 0x10;
    cas_clips[55].clear_blocked = clear_blocked | 0x10;
    cas_clips[7] = cas_clips[123];
    set_blocked = cas_clips[7].set_blocked;
    clear_blocked = cas_clips[7].clear_blocked;
    cas_clips[7].events = reload_events2;
    cas_clips[7].set_blocked = set_blocked | 0x10;
    cas_clips[7].clear_blocked = clear_blocked | 0x10;
    cas_clips[9] = cas_clips[123];
    cas_clips[9].events = reload_events4;
    cas_clips[8] = cas_clips[123];
    cas_clips[8].events = reload_events4;
    cas_clips[44].events = grab_events5;
    cas_clips[44].enabled = 0x00000001;
    cas_clips[106].enabled = 0x00000001;
    cas_clips[106].set_flags = 0x00020000;
    cas_clips[106].clear_flags = 0x00020000;
    cas_clips[106].event_mask = 0x80000000;
    cas_clips[106].events = grab_events3;
    cas_clips[106].on_complete = 0x00000001;
    cas_clips[107].enabled = 0x00000001;
    cas_clips[107].set_flags = 0x00020000;
    cas_clips[107].clear_flags = 0x00020000;
    cas_clips[107].events = grab_events4;
    cas_clips[107].event_mask = 0x80000000;
    cas_clips[107].on_complete = 0x00000001;
    cas_clips[133].enabled = 0x00000001;
    cas_clips[133].events = footstep_events0;
    cas_clips[133].set_blocked = 0x00000008;
    cas_clips[133].clear_blocked = 0x00000008;
    cas_clips[87].enabled = 0x00000001;
    cas_clips[87].events = footstep_events2;
    cas_clips[87].set_blocked = 0x00000008;
    cas_clips[87].clear_blocked = 0x00000008;
    cas_clips[1].enabled = 0x00000001;
    cas_clips[1].events = footstep_events1;
    cas_clips[1].set_blocked = 0x00000008;
    cas_clips[1].clear_blocked = 0x00000008;
    cas_clips[26].enabled = 0x00000001;
    cas_clips[26].event_mask = 0x80000000;
    cas_clips[26].on_complete = 0x00000001;
    cas_clips[26].emit_effect = 0x00000001;
    cas_clips[26].events = death_events;
    cas_clips[27] = cas_clips[26];
    cas_clips[28] = cas_clips[26];
    cas_clips[29] = cas_clips[26];
    cas_clips[30] = cas_clips[26];
    cas_clips[31] = cas_clips[26];
    cas_clips[32] = cas_clips[26];
    cas_clips[33] = cas_clips[26];
    cas_clips[18] = cas_clips[26];
    cas_clips[19] = cas_clips[26];
    cas_clips[20] = cas_clips[26];
    cas_clips[21] = cas_clips[26];
    cas_clips[22] = cas_clips[26];
    cas_clips[23] = cas_clips[26];
    cas_clips[24] = cas_clips[26];
    cas_clips[25] = cas_clips[26];
    cas_clips[37] = cas_clips[26];
    cas_clips[25] = cas_clips[26];
    cas_clips[36] = cas_clips[26];
    cas_clips[38] = cas_clips[26];
    cas_clips[38].event_mask = 0x00000000;
    cas_clips[38].on_complete = 0x00000000;
    cas_clips[38].emit_effect = 0x00000000;
    cas_clips[39] = cas_clips[26];
    cas_clips[34] = cas_clips[26];
    cas_clips[129].enabled = 0x00000001;
    cas_clips[129].on_complete = 0x00000001;
    cas_clips[129].event_mask = 0x80000000;
    cas_clips[130] = cas_clips[129];
    cas_clips[51].enabled = 0x00000001;
    cas_clips[51].on_complete = 0x00000001;
    cas_clips[51].event_mask = 0x80000000;
    cas_clips[51].events = door_events;
    cas_clips[85].enabled = 0x00000001;
    cas_clips[85].emit_effect = 0x00000001;
    cas_clips[85].event_mask = 0x80000000;
    cas_clips[86] = cas_clips[85];
    cas_clips[128].enabled = 0x00000001;
    cas_clips[128].events = radio_events;
    cas_clips[131].enabled = 0x00000001;
    cas_clips[131].set_flags = 0x00000080;
    cas_clips[131].clear_flags = 0x00000080;
    reply = cas_clips[131].event_mask;
    cas_clips[132] = cas_clips[131];
    return reply;
}

static uint32 CASGetCurrentAnim(sint32 id, sint32 *clip_ret, uint32 *frame_ret)
{
    FUNCTION_MARKER(0x80028B20, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    ANIMATION *anim = actor->animation;
    ANIMATION_TRACK *track = EGSDisplayGetHAWithType(anim, 0);
    sint32 clip_id = track->id;
    uint32 frame;
    *clip_ret = clip_id;
    frame = track->frame;
    *frame_ret = frame;
    return frame;
}

uint32 AnimateGobjElectrocute(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8007EFD0, "SCUS_942.40");
    MATRIX matrix[2];
    uint32 reply = (uint32)actor->runtime_flags[2] - 1 < 2;
    ANIMATION *anim;
    FRAME *frame, *parent;
    FRAME_NODE *pose;
    const SVECTOR *rot;
    uint32 slot, idx, part_idx, coeff, pos_coord;
    VEC3 angles;
    VEC3 jitter;
    sint32 roll;
    if (!reply)
        return reply;
    anim = actor->animation;
    reply = anim->master->flags & 0x400000;
    if (!reply)
        return reply;
    reply = anim->flags[0] & 16;
    if (reply)
        return reply;
    if (!actor->movement)
        return 0;
    frame_merge_local(anim->parts[14], &electrocution_pose.last[0], &electrocution_pose.base[0]);
    frame_merge_local(actor->animation->parts[6], &electrocution_pose.last[1], &electrocution_pose.base[1]);
    frame_merge_local(actor->animation->parts[12], &electrocution_pose.last[2], &electrocution_pose.base[2]);
    frame_update_hierarchy(actor->animation->frame);
    for (slot = 0; slot < 2; ++slot)
    {
        part_idx = slot ? 12 : 6;
        for (idx = 0; idx < 9; ++idx)
        {
            coeff = (uint16)actor->animation->parts[part_idx]->world.m[idx / 3][idx % 3];
            if (idx & 1)
                coeff = 0 - coeff;
            matrix[slot].m[idx / 3][idx % 3] = (sint16)coeff;
        }
        for (idx = 0; idx < 3; ++idx)
        {
            pos_coord = actor->animation->parts[part_idx]->world.t[idx];
            matrix[slot].t[idx] = idx == 1 ? 0 - pos_coord : pos_coord;
        }
        ((uint8 *)&matrix[slot])[18] = 0;
        ((uint8 *)&matrix[slot])[19] = 0;
    }
    for (idx = 0; idx < 15; ++idx)
    {
        frame = actor->animation->parts[idx];
        jitter.v[0] = (randPSX() & 255) - 128;
        jitter.v[1] = (randPSX() & 255) - 128;
        jitter.v[2] = (randPSX() & 255) - 128;
        if (idx == 1 || idx == 7 || idx == 4 || idx == 10 || idx == 6 || idx == 12)
            continue;
        rot = actor->animation->rot;
        angles.u[0] = -rot[idx].vx;
        rot = actor->animation->rot;
        angles.u[1] = rot[idx].vy;
        rot = actor->animation->rot;
        roll = rot[idx].vz;
        angles.u[1] += jitter.v[1];
        angles.u[0] += jitter.v[0];
        angles.u[2] = jitter.v[2] - roll;
        pose = frame->node;
        parent = pose ? pose->parent : NULL;
        frame_set_rotation_yxz(frame, parent ? &parent->world : NULL, &angles);
    }
    frame_update_hierarchy(actor->animation->frame);
    frame = actor->animation->parts[6];
    frame_set_matrix(frame, NULL, &matrix[0]);
    frame = actor->animation->parts[12];
    frame_set_matrix(frame, NULL, &matrix[1]);
    frame_update_hierarchy(actor->animation->frame);
    frame_export_local(actor->animation->parts[14], &electrocution_pose.last[0]);
    frame_export_local(actor->animation->parts[6], &electrocution_pose.last[1]);
    return frame_export_local(actor->animation->parts[12], &electrocution_pose.last[2]);
}

static sint32 cas_play_song(void)
{
    FUNCTION_MARKER(0x80027DCC, "SCUS_942.40");
    return SysPlaySong(0, 2, 0, 0);
}

intptr PlayerCASInit(GAME_OBJECT *actor, sint32 mode)
{
    CHARACTER_ANIMATION *controller;
    FUNCTION_MARKER(0x80023214, "SCUS_942.40");
    if (actor->character_animation)
        CASReset(actor->identity);
    else
        CASInit(actor->identity, cas_player_profiles, cas_clips, 20);
    controller = actor->character_animation;
    controller->mode.kind = 1;
    if (mode == 2)
    {
        actor->character_animation->mode.selector = 3;
        return 3;
    }
    if (mode == 1)
    {
        actor->character_animation->mode.selector = 2;
        return 2;
    }
    if (mode == 0)
    {
        controller = actor->character_animation;
        controller->mode.selector = 1;
        return (intptr)controller;
    }
    if (mode == 4)
        actor->character_animation->mode.selector = 4;
    return 4;
}

static uint32 CASSetAnimFrame(sint32 id, sint32 clip_id, sint32 frame_tag)
{
    FUNCTION_MARKER(0x80028B98, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    ANIMATION *anim;
    uint32 flags;
    EGSDisplayHAStartUnique(actor->animation, clip_id, 0);
    EGSDisplayHASetCurrentFrame(actor->animation, clip_id, frame_tag);
    anim = actor->animation;
    flags = anim->flags[0] & 0x10;
    if (flags)
    {
        EGSDisplayAnimateHMD(anim);
        frame_update_hierarchy(actor->animation->frame);
        anim = actor->animation;
        anim->flags[0] = (uint8)(anim->flags[0] | 4);
        anim = actor->animation;
        flags = anim->flags[0] & 0xEF;
        anim->flags[0] = (uint8)flags;
    }
    return flags;
}

#include "weapon.h"
#include "damage.h"

#include "actor.h"

void cas_action_dispatch(const CAS_ACTION_CALLBACK *callback, sint16 id, uint32 event)
{
    XASSERT(callback != NULL);
    switch (callback->kind)
    {
        case CAS_ACTION_SINT32_IDENTITY:
            callback->invoke.sint32_identity(id);
            return;
        case CAS_ACTION_VOID_IDENTITY:
            callback->invoke.void_identity(id);
            return;
        case CAS_ACTION_SINT32_UNSIGNED_IDENTITY:
            callback->invoke.unsigned_identity((uint32)(sint32)id);
            return;
        case CAS_ACTION_VOID_PAIR:
            callback->invoke.void_pair(id, (sint32)event);
            return;
        case CAS_ACTION_SINT32_PAIR:
            callback->invoke.sint32_pair(id, (sint32)event);
            return;
        case CAS_ACTION_UINT32_PAIR:
            callback->invoke.uint32_pair(id, (sint32)event);
            return;
        case CAS_ACTION_VOID_WIDE_PAIR:
            callback->invoke.wide_pair(id, (sint32)event);
            return;
        case CAS_ACTION_INTPTR_PAIR:
            callback->invoke.intptr_pair(id, (sint32)event);
            return;
    }
    DEBUG_OUTPUT(fprintf(stderr, "CAS: invalid action callback kind %d\n", callback->kind));
    abort();
}

static const CAS_ACTION_CALLBACK cas_action_npc_done = {
    .kind = CAS_ACTION_VOID_PAIR,
    .invoke.void_pair = NPCActionDoneCAS,
};
static const CAS_ACTION_CALLBACK cas_action_climb_down = {CAS_ACTION_SINT32_IDENTITY, .invoke.sint32_identity = PlayerClimbDownCAS};
static const CAS_ACTION_CALLBACK cas_action_use = {CAS_ACTION_VOID_WIDE_PAIR, .invoke.wide_pair = PlayerUseCAS};
static const CAS_ACTION_CALLBACK cas_action_change_weapon = {CAS_ACTION_UINT32_PAIR, .invoke.uint32_pair = PlayerChangeWpnCAS};
static const CAS_ACTION_CALLBACK cas_action_camera_mode = {
    .kind = CAS_ACTION_VOID_PAIR,
    .invoke.void_pair = PlayerCameraModeCAS,
};
static const CAS_ACTION_CALLBACK cas_action_sniper_weapon = {CAS_ACTION_SINT32_IDENTITY, .invoke.sint32_identity = PlayerChangeSniperWpnCAS};
static const CAS_ACTION_CALLBACK cas_action_reload = {CAS_ACTION_SINT32_PAIR, .invoke.sint32_pair = PlayerReloadCAS};
static const CAS_ACTION_CALLBACK cas_action_target_acquire = {CAS_ACTION_SINT32_PAIR, .invoke.sint32_pair = TargetAcquireCAS};
static const CAS_ACTION_CALLBACK cas_action_target_none = {CAS_ACTION_INTPTR_PAIR, .invoke.intptr_pair = TargetAcquireNoneCAS};
static const CAS_ACTION_CALLBACK cas_action_target_aim = {CAS_ACTION_SINT32_IDENTITY, .invoke.sint32_identity = TargetAimCAS};
static const CAS_ACTION_CALLBACK cas_action_target_set = {CAS_ACTION_SINT32_PAIR, .invoke.sint32_pair = TargetSetCAS};
static const CAS_ACTION_CALLBACK cas_action_move = {CAS_ACTION_SINT32_IDENTITY, .invoke.sint32_identity = MovementGobjMoveCAS};
static const CAS_ACTION_CALLBACK cas_action_jump = {CAS_ACTION_VOID_IDENTITY, .invoke.void_identity = movement_jump};
static const CAS_ACTION_CALLBACK cas_action_crouch = {CAS_ACTION_SINT32_PAIR, .invoke.sint32_pair = MovementGobjCrouchCAS};
static const CAS_ACTION_CALLBACK cas_action_npc_sound = {CAS_ACTION_SINT32_UNSIGNED_IDENTITY, .invoke.unsigned_identity = NPCRegPCSound};
static const CAS_ACTION_CALLBACK cas_action_damage = {CAS_ACTION_SINT32_IDENTITY, .invoke.sint32_identity = DamageGobjCAS};
static const CAS_ACTION_CALLBACK cas_action_death = {CAS_ACTION_SINT32_IDENTITY, .invoke.sint32_identity = DamageDeathCAS};
static const CAS_ACTION_CALLBACK cas_action_release_grab = {CAS_ACTION_SINT32_IDENTITY, .invoke.sint32_identity = CollisionGobjReleaseModeGrabCAS};

static const VECTOR cas_profile_bounds[2] = {
    {-32, -96, -128, 0},
    {32,  96,  128,  0},
};

static const CAS_SEQUENCE target_seq0[] = {
    {1,  24, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {0, 0}, 0,  &cas_action_target_acquire, 0},
    {1,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {0, 0}, 0,  &cas_action_target_none,    0},
    {2,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {3,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {4,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {5,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_target_none,    0},
    {6,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {7,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {8,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {26, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {27, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {28, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 42, &cas_action_target_acquire, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0,  NULL,                       0},
};

static const CAS_SEQUENCE target_seq1[] = {
    {1,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_none,    0},
    {2,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {3,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {4,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {5,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_none,    0},
    {6,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {7,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {8,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {25, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_none,    0},
    {26, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {27, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {28, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_acquire, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL,                       0},
};

static const CAS_SEQUENCE idle_seq[] = {
    {1,  1,  {2, 6}, {109, 108, 255}, {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {1,  24, {0, 4}, {255, 108, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {1,  29, {0, 0}, {255, 255, 151}, {0, 0, -1},  1,   {0, 0}, 0, NULL, 0},
    {2,  8,  {2, 4}, {110, 108, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {2,  1,  {2, 4}, {109, 108, 255}, {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {3,  8,  {2, 4}, {111, 108, 255}, {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {3,  1,  {2, 4}, {46, 108, 255},  {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {4,  1,  {2, 4}, {109, 108, 255}, {-1, -1, 0}, 255, {0, 0}, 0, NULL, 0},
    {5,  29, {0, 0}, {255, 255, 150}, {0, 0, -1},  1,   {0, 0}, 0, NULL, 0},
    {5,  1,  {2, 4}, {47, 52, 255},   {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {5,  24, {0, 4}, {255, 52, 255},  {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {6,  8,  {2, 4}, {53, 52, 255},   {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {6,  1,  {2, 4}, {48, 52, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {7,  8,  {2, 4}, {54, 52, 255},   {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {7,  1,  {2, 4}, {49, 52, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {8,  1,  {2, 4}, {47, 52, 255},   {-1, -1, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0},   255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE walk_seq[] = {
    {1,  29, {0, 0}, {255, 255, 152}, {0, 0, -1},  1,   {0, 0}, 0, NULL, 0},
    {2,  30, {0, 0}, {255, 255, 151}, {0, 0, -1},  1,   {0, 0}, 0, NULL, 0},
    {1,  0,  {2, 0}, {134, 133, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {2,  9,  {0, 0}, {135, 133, 255}, {0, 0, 0},   2,   {0, 0}, 0, NULL, 0},
    {2,  8,  {2, 0}, {135, 133, 255}, {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {2,  0,  {2, 0}, {134, 133, 255}, {-1, -1, 0}, 4,   {0, 0}, 0, NULL, 0},
    {3,  9,  {0, 0}, {138, 133, 255}, {0, 0, 0},   1,   {0, 0}, 0, NULL, 0},
    {3,  8,  {2, 0}, {138, 133, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {3,  0,  {2, 0}, {137, 133, 255}, {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {4,  0,  {2, 0}, {134, 133, 255}, {-1, -1, 0}, 255, {0, 0}, 0, NULL, 0},
    {5,  0,  {2, 4}, {2, 1, 255},     {-1, -1, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  8,  {2, 4}, {4, 1, 255},     {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {6,  0,  {2, 4}, {3, 1, 255},     {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {7,  8,  {2, 4}, {6, 1, 255},     {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {7,  0,  {2, 4}, {5, 1, 255},     {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {8,  0,  {2, 4}, {2, 1, 255},     {-1, -1, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0},   255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE run_seq[] = {
    {1,  29, {0, 0}, {255, 255, 152}, {0, 0, -1},  1,   {0, 0}, 0, NULL, 0},
    {2,  30, {0, 0}, {255, 255, 151}, {0, 0, -1},  1,   {0, 0}, 0, NULL, 0},
    {1,  0,  {2, 0}, {88, 87, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {2,  9,  {0, 0}, {89, 87, 255},   {0, 0, 0},   2,   {0, 0}, 0, NULL, 0},
    {2,  8,  {2, 0}, {89, 87, 255},   {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {2,  0,  {2, 0}, {88, 87, 255},   {-1, -1, 0}, 4,   {0, 0}, 0, NULL, 0},
    {3,  9,  {0, 0}, {92, 87, 255},   {0, 0, 0},   1,   {0, 0}, 0, NULL, 0},
    {3,  8,  {2, 0}, {92, 87, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {3,  0,  {2, 0}, {91, 87, 255},   {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {4,  0,  {2, 0}, {88, 87, 255},   {-1, -1, 0}, 255, {0, 0}, 0, NULL, 0},
    {5,  0,  {2, 4}, {2, 1, 255},     {-1, -1, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  8,  {2, 4}, {4, 1, 255},     {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {6,  0,  {2, 4}, {3, 1, 255},     {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {7,  8,  {2, 4}, {6, 1, 255},     {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {7,  0,  {2, 4}, {5, 1, 255},     {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {8,  0,  {2, 4}, {2, 1, 255},     {-1, -1, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0},   255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE turn_left[] = {
    {4,  9, {2, 2}, {109, 108, 255}, {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {1,  1, {2, 2}, {109, 131, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {2,  1, {2, 2}, {109, 131, 255}, {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {2,  8, {2, 2}, {110, 131, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {3,  1, {2, 2}, {46, 131, 255},  {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {3,  8, {2, 2}, {111, 131, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {4,  1, {2, 2}, {109, 131, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {5,  1, {2, 2}, {47, 76, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {6,  1, {2, 2}, {48, 76, 255},   {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {6,  8, {2, 2}, {53, 76, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {7,  1, {2, 2}, {49, 76, 255},   {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {7,  8, {2, 2}, {54, 76, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {8,  1, {2, 2}, {47, 76, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0},   255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE turn_right[] = {
    {4,  9, {2, 2}, {109, 108, 255}, {-1, -1, 0}, 1,   {0, 0}, 0, NULL, 0},
    {1,  1, {2, 2}, {109, 132, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {2,  1, {2, 2}, {109, 132, 255}, {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {2,  8, {2, 2}, {110, 132, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {3,  1, {2, 2}, {46, 132, 255},  {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {3,  8, {2, 2}, {111, 132, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {4,  1, {2, 2}, {109, 132, 255}, {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {5,  1, {2, 2}, {47, 77, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {6,  1, {2, 2}, {48, 77, 255},   {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {6,  8, {2, 2}, {53, 77, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {7,  1, {2, 2}, {49, 77, 255},   {-1, -1, 0}, 3,   {0, 0}, 0, NULL, 0},
    {7,  8, {2, 2}, {54, 77, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {8,  1, {2, 2}, {47, 77, 255},   {-1, -1, 0}, 2,   {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0},   255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE kneel_mode[] = {
    {1,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {2, 5}, 0, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {2, 6}, 0, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {2, 7}, 0, NULL, 0},
    {4,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {2, 8}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE kneel_seq[] = {
    {5,  0, {0, 0}, {255, 255, 118}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_crouch, 0},
    {6,  0, {0, 0}, {255, 255, 118}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_crouch, 0},
    {7,  0, {0, 0}, {255, 255, 119}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_crouch, 0},
    {8,  0, {0, 0}, {255, 255, 118}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_crouch, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL,               0},
};

static const CAS_SEQUENCE stand_seq[] = {
    {6,  11, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {0, 0}, 11, NULL, 0},
    {7,  11, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {0, 0}, 11, NULL, 0},
    {8,  11, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {0, 0}, 11, NULL, 0},
    {5,  1,  {0, 0}, {255, 255, 74},  {0, 0, 0}, 2,   {1, 1}, 0,  NULL, 0},
    {6,  1,  {0, 0}, {255, 255, 74},  {0, 0, 0}, 2,   {1, 2}, 0,  NULL, 0},
    {7,  1,  {0, 0}, {255, 255, 75},  {0, 0, 0}, 2,   {1, 3}, 0,  NULL, 0},
    {8,  1,  {0, 0}, {255, 255, 74},  {0, 0, 0}, 2,   {1, 4}, 0,  NULL, 0},
    {5,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 3,   {1, 1}, 0,  NULL, 0},
    {8,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 3,   {1, 4}, 0,  NULL, 0},
    {6,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 3,   {1, 2}, 0,  NULL, 0},
    {7,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 3,   {1, 3}, 0,  NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0,  NULL, 0},
};

static const CAS_SEQUENCE move_stop[] = {
    {5,  0, {2, 0}, {255, 255, 17},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  0, {2, 0}, {255, 255, 17},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  0, {2, 0}, {255, 255, 17},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {8,  0, {2, 0}, {255, 255, 17},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE move_start[] = {
    {5,  0, {2, 0}, {255, 255, 58},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  0, {2, 0}, {255, 255, 59},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  0, {2, 0}, {255, 255, 60},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {8,  0, {2, 0}, {255, 255, 58},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE run_transition[] = {
    {1,  0, {0, 0}, {255, 255, 124}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 124}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 125}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {4,  0, {0, 0}, {255, 255, 124}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE alert_seq[] = {
    {1,  0, {0, 0}, {255, 255, 104}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 104}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 105}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {4,  0, {0, 0}, {255, 255, 104}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE death1a_seq[] = {
    {0,  0, {0, 0}, {255, 255, 26},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE death1c_seq[] = {
    {0,  0, {0, 0}, {255, 255, 28},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE death1_seq[] = {
    {25, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  15, &cas_action_release_grab, 0},
    {26, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  15, &cas_action_release_grab, 0},
    {27, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  15, &cas_action_release_grab, 0},
    {28, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  15, &cas_action_release_grab, 0},
    {1,  1, {0, 0}, {255, 255, 29},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  1, {0, 0}, {255, 255, 29},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  1, {0, 0}, {255, 255, 29},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  1, {0, 0}, {255, 255, 29},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {1,  2, {0, 0}, {255, 255, 29},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  2, {0, 0}, {255, 255, 29},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  2, {0, 0}, {255, 255, 29},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  2, {0, 0}, {255, 255, 29},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {1,  3, {0, 0}, {255, 255, 27},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  3, {0, 0}, {255, 255, 27},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  3, {0, 0}, {255, 255, 27},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  3, {0, 0}, {255, 255, 27},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  1, {0, 0}, {255, 255, 26},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  1, {0, 0}, {255, 255, 26},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  1, {0, 0}, {255, 255, 26},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  1, {0, 0}, {255, 255, 26},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  2, {0, 0}, {255, 255, 28},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  2, {0, 0}, {255, 255, 28},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  2, {0, 0}, {255, 255, 28},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  2, {0, 0}, {255, 255, 28},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  3, {0, 0}, {255, 255, 28},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  3, {0, 0}, {255, 255, 28},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  3, {0, 0}, {255, 255, 28},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  3, {0, 0}, {255, 255, 28},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {54, 0, {0, 0}, {255, 255, 26},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {0,  0, {0, 0}, {255, 255, 29},  {0, 0, 0}, 2,   {6, 49}, 0,  NULL,                     0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,                     0},
};

static const CAS_SEQUENCE death6a_seq[] = {
    {0,  0, {0, 0}, {255, 255, 30},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE death6c_seq[] = {
    {0,  0, {0, 0}, {255, 255, 32},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE death6_seq[] = {
    {25, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  19, &cas_action_release_grab, 0},
    {26, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  19, &cas_action_release_grab, 0},
    {27, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  19, &cas_action_release_grab, 0},
    {28, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  19, &cas_action_release_grab, 0},
    {1,  1, {0, 0}, {255, 255, 33},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  1, {0, 0}, {255, 255, 33},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  1, {0, 0}, {255, 255, 33},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  1, {0, 0}, {255, 255, 33},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {1,  2, {0, 0}, {255, 255, 33},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  2, {0, 0}, {255, 255, 33},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  2, {0, 0}, {255, 255, 33},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  2, {0, 0}, {255, 255, 33},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {1,  3, {0, 0}, {255, 255, 31},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  3, {0, 0}, {255, 255, 31},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  3, {0, 0}, {255, 255, 31},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  3, {0, 0}, {255, 255, 31},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  1, {0, 0}, {255, 255, 30},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  1, {0, 0}, {255, 255, 30},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  1, {0, 0}, {255, 255, 30},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  1, {0, 0}, {255, 255, 30},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  2, {0, 0}, {255, 255, 32},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  2, {0, 0}, {255, 255, 32},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  2, {0, 0}, {255, 255, 32},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  2, {0, 0}, {255, 255, 32},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  3, {0, 0}, {255, 255, 32},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  3, {0, 0}, {255, 255, 32},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  3, {0, 0}, {255, 255, 32},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  3, {0, 0}, {255, 255, 32},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {0,  0, {0, 0}, {255, 255, 33},  {0, 0, 0}, 2,   {6, 49}, 0,  NULL,                     0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,                     0},
};

static const CAS_SEQUENCE death11_seq[] = {
    {25, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  17, &cas_action_release_grab, 0},
    {26, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  17, &cas_action_release_grab, 0},
    {27, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  17, &cas_action_release_grab, 0},
    {28, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  17, &cas_action_release_grab, 0},
    {1,  1, {0, 0}, {255, 255, 21},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  1, {0, 0}, {255, 255, 21},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  1, {0, 0}, {255, 255, 21},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  1, {0, 0}, {255, 255, 21},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {1,  2, {0, 0}, {255, 255, 19},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  2, {0, 0}, {255, 255, 19},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  2, {0, 0}, {255, 255, 19},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  2, {0, 0}, {255, 255, 19},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {1,  3, {0, 0}, {255, 255, 19},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  3, {0, 0}, {255, 255, 19},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  3, {0, 0}, {255, 255, 19},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  3, {0, 0}, {255, 255, 19},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  1, {0, 0}, {255, 255, 18},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  1, {0, 0}, {255, 255, 18},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  1, {0, 0}, {255, 255, 18},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  1, {0, 0}, {255, 255, 18},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  2, {0, 0}, {255, 255, 20},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  2, {0, 0}, {255, 255, 20},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  2, {0, 0}, {255, 255, 20},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  2, {0, 0}, {255, 255, 20},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  3, {0, 0}, {255, 255, 20},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  3, {0, 0}, {255, 255, 20},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  3, {0, 0}, {255, 255, 20},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  3, {0, 0}, {255, 255, 20},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {0,  0, {0, 0}, {255, 255, 21},  {0, 0, 0}, 2,   {6, 49}, 0,  NULL,                     0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,                     0},
};

static const CAS_SEQUENCE death12a_seq[] = {
    {0,  0, {0, 0}, {255, 255, 22},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE death11c_seq[] = {
    {0,  0, {0, 0}, {255, 255, 20},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE death12_seq[] = {
    {25, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  19, &cas_action_release_grab, 0},
    {26, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  19, &cas_action_release_grab, 0},
    {27, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  19, &cas_action_release_grab, 0},
    {28, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  19, &cas_action_release_grab, 0},
    {1,  1, {0, 0}, {255, 255, 25},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  1, {0, 0}, {255, 255, 25},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  1, {0, 0}, {255, 255, 25},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  1, {0, 0}, {255, 255, 25},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {1,  2, {0, 0}, {255, 255, 25},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  2, {0, 0}, {255, 255, 25},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  2, {0, 0}, {255, 255, 25},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  2, {0, 0}, {255, 255, 25},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {1,  3, {0, 0}, {255, 255, 23},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {2,  3, {0, 0}, {255, 255, 23},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {3,  3, {0, 0}, {255, 255, 23},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {4,  3, {0, 0}, {255, 255, 23},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  1, {0, 0}, {255, 255, 22},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  1, {0, 0}, {255, 255, 22},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  1, {0, 0}, {255, 255, 22},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  1, {0, 0}, {255, 255, 22},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  2, {0, 0}, {255, 255, 24},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  2, {0, 0}, {255, 255, 24},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  2, {0, 0}, {255, 255, 24},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  2, {0, 0}, {255, 255, 24},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {5,  3, {0, 0}, {255, 255, 24},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {8,  3, {0, 0}, {255, 255, 24},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {6,  3, {0, 0}, {255, 255, 24},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {7,  3, {0, 0}, {255, 255, 24},  {0, 0, 0}, 1,   {6, 49}, 0,  NULL,                     0},
    {0,  0, {0, 0}, {255, 255, 25},  {0, 0, 0}, 2,   {6, 49}, 0,  NULL,                     0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,                     0},
};

static const CAS_SEQUENCE fall_seq0[] = {
    {0,  0, {0, 0}, {255, 255, 38},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE burn_death[] = {
    {0,  0, {0, 0}, {255, 255, 34},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE fall_seq1[] = {
    {0,  0, {0, 0}, {255, 255, 39},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE blast_death[] = {
    {5,  0, {0, 0}, {255, 255, 36},  {0, 0, 0}, 1,   {6, 49}, 0, NULL, 0},
    {6,  0, {0, 0}, {255, 255, 36},  {0, 0, 0}, 1,   {6, 49}, 0, NULL, 0},
    {7,  0, {0, 0}, {255, 255, 36},  {0, 0, 0}, 1,   {6, 49}, 0, NULL, 0},
    {8,  0, {0, 0}, {255, 255, 36},  {0, 0, 0}, 1,   {6, 49}, 0, NULL, 0},
    {0,  0, {0, 0}, {255, 255, 37},  {0, 0, 0}, 2,   {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE shock_seq[] = {
    {1,  0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {2,  0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 50}, 0, NULL, 0},
    {3,  0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 51}, 0, NULL, 0},
    {4,  0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 52}, 0, NULL, 0},
    {29, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {30, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 50}, 0, NULL, 0},
    {31, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 51}, 0, NULL, 0},
    {32, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 52}, 0, NULL, 0},
    {33, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {34, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 50}, 0, NULL, 0},
    {35, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 51}, 0, NULL, 0},
    {36, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 52}, 0, NULL, 0},
    {41, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {42, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 50}, 0, NULL, 0},
    {43, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 51}, 0, NULL, 0},
    {44, 0, {0, 0}, {45, 108, 255},  {0, 0, 0}, 255, {6, 52}, 0, NULL, 0},
    {5,  0, {0, 0}, {48, 52, 255},   {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {6,  0, {0, 0}, {48, 52, 255},   {0, 0, 0}, 255, {6, 50}, 0, NULL, 0},
    {7,  0, {0, 0}, {48, 52, 255},   {0, 0, 0}, 255, {6, 51}, 0, NULL, 0},
    {8,  0, {0, 0}, {48, 52, 255},   {0, 0, 0}, 255, {6, 52}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE shock_death[] = {
    {49, 20, {0, 0}, {255, 255, 36},  {0, 0, 0}, 1,   {0, 0},  0, NULL, 0},
    {50, 20, {0, 0}, {255, 255, 36},  {0, 0, 0}, 1,   {0, 0},  0, NULL, 0},
    {51, 20, {0, 0}, {255, 255, 36},  {0, 0, 0}, 1,   {0, 0},  0, NULL, 0},
    {52, 20, {0, 0}, {255, 255, 36},  {0, 0, 0}, 1,   {0, 0},  0, NULL, 0},
    {49, 0,  {0, 0}, {255, 255, 37},  {0, 0, 0}, 2,   {0, 0},  0, NULL, 0},
    {50, 0,  {0, 0}, {255, 255, 37},  {0, 0, 0}, 2,   {0, 0},  0, NULL, 0},
    {51, 0,  {0, 0}, {255, 255, 37},  {0, 0, 0}, 2,   {0, 0},  0, NULL, 0},
    {52, 0,  {0, 0}, {255, 255, 37},  {0, 0, 0}, 2,   {0, 0},  0, NULL, 0},
    {54, 0,  {0, 0}, {255, 255, 36},  {0, 0, 0}, 3,   {6, 49}, 0, NULL, 0},
    {0,  20, {0, 0}, {255, 255, 36},  {0, 0, 0}, 4,   {6, 49}, 0, NULL, 0},
    {0,  0,  {0, 0}, {255, 255, 37},  {0, 0, 0}, 5,   {6, 49}, 0, NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE shock_release[] = {
    {49, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 5}, 0, NULL, 0},
    {49, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {1, 1}, 0, NULL, 0},
    {50, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 6}, 0, NULL, 0},
    {50, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {1, 2}, 0, NULL, 0},
    {51, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 7}, 0, NULL, 0},
    {51, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {1, 3}, 0, NULL, 0},
    {52, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 8}, 0, NULL, 0},
    {52, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {1, 4}, 0, NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE attack_seq[] = {
    {2,  1, {0, 0}, {110, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  1, {0, 0}, {111, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  2, {0, 0}, {135, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  2, {0, 0}, {138, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  3, {0, 0}, {89, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  3, {0, 0}, {92, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {4,  1, {0, 0}, {120, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {4,  2, {0, 0}, {147, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {4,  3, {0, 0}, {99, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {8,  1, {0, 0}, {64, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {8,  3, {0, 0}, {13, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE pullup_seq0[] = {
    {1,  1, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_release_grab, 0},
    {2,  1, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_release_grab, 0},
    {3,  1, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_release_grab, 0},
    {4,  1, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_release_grab, 0},
    {1,  3, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_release_grab, 0},
    {2,  3, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_release_grab, 0},
    {3,  3, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_release_grab, 0},
    {4,  3, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {0, 0}, 0,  &cas_action_release_grab, 0},
    {25, 0, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {1, 1}, 32, &cas_action_release_grab, 0},
    {26, 0, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {1, 2}, 32, &cas_action_release_grab, 0},
    {27, 0, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {1, 3}, 32, &cas_action_release_grab, 0},
    {28, 0, {0, 0}, {255, 255, 81},  {0, 0, 0}, 255, {1, 4}, 32, &cas_action_release_grab, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0,  NULL,                     0},
};

static const CAS_SEQUENCE pullup_seq1[] = {
    {1,  1, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {2,  1, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {3,  1, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {4,  1, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {1,  3, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {2,  3, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {3,  3, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {4,  3, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {25, 0, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {0, 0},  25, NULL, 0},
    {26, 0, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {8, 26}, 25, NULL, 0},
    {27, 0, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {8, 27}, 25, NULL, 0},
    {28, 0, {0, 0}, {255, 255, 82},  {0, 0, 0}, 255, {8, 28}, 25, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL, 0},
};

static const CAS_SEQUENCE climbdown_seq0[] = {
    {6,  0, {0, 0}, {255, 255, 0},   {0, 0, 0}, 255, {5, 18}, 0, &cas_action_climb_down, 0},
    {7,  0, {0, 0}, {255, 255, 0},   {0, 0, 0}, 255, {5, 19}, 0, &cas_action_climb_down, 0},
    {8,  0, {0, 0}, {255, 255, 0},   {0, 0, 0}, 255, {5, 20}, 0, &cas_action_climb_down, 0},
    {22, 1, {0, 0}, {255, 255, 0},   {0, 0, 0}, 255, {5, 18}, 0, &cas_action_climb_down, 0},
    {23, 1, {0, 0}, {255, 255, 0},   {0, 0, 0}, 255, {5, 19}, 0, &cas_action_climb_down, 0},
    {24, 1, {0, 0}, {255, 255, 0},   {0, 0, 0}, 255, {5, 20}, 0, &cas_action_climb_down, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL,                   0},
};

static const CAS_SEQUENCE climbdown_seq1[] = {
    {6,  0, {0, 0}, {255, 255, 17},  {0, 0, -3}, 255, {5, 18}, 94, NULL,                   0},
    {7,  0, {0, 0}, {255, 255, 17},  {0, 0, -3}, 255, {5, 19}, 94, NULL,                   0},
    {8,  0, {0, 0}, {255, 255, 17},  {0, 0, -3}, 255, {5, 20}, 94, NULL,                   0},
    {18, 0, {0, 0}, {255, 255, 0},   {0, 0, 0},  255, {0, 0},  0,  &cas_action_climb_down, 0},
    {19, 0, {0, 0}, {255, 255, 0},   {0, 0, 0},  255, {0, 0},  0,  &cas_action_climb_down, 0},
    {20, 0, {0, 0}, {255, 255, 0},   {0, 0, 0},  255, {0, 0},  0,  &cas_action_climb_down, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0},  255, {0, 0},  0,  NULL,                   0},
};

static const CAS_SEQUENCE jump_seq[] = {
    {1,  0, {0, 0}, {255, 255, 50},  {0, 0, 0}, 255, {4, 13}, 0, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 50},  {0, 0, 0}, 255, {4, 14}, 0, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 50},  {0, 0, 0}, 255, {4, 15}, 0, NULL, 0},
    {4,  0, {0, 0}, {255, 255, 50},  {0, 0, 0}, 255, {4, 16}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE use_seq0[] = {
    {1,  0,  {0, 0}, {255, 255, 118}, {0, 0, 0},  1,   {5, 17}, 36, NULL,            0},
    {2,  1,  {0, 0}, {255, 255, 118}, {0, 0, 0},  1,   {5, 18}, 36, NULL,            0},
    {3,  1,  {0, 0}, {255, 255, 119}, {0, 0, 0},  1,   {5, 19}, 36, NULL,            0},
    {4,  1,  {0, 0}, {255, 255, 118}, {0, 0, 0},  1,   {5, 20}, 36, NULL,            0},
    {1,  2,  {0, 0}, {255, 108, 255}, {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {2,  2,  {0, 0}, {255, 108, 255}, {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {3,  2,  {0, 0}, {255, 108, 255}, {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {4,  2,  {0, 0}, {255, 108, 255}, {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {1,  3,  {0, 0}, {255, 108, 255}, {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {2,  3,  {0, 0}, {255, 108, 255}, {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {3,  3,  {0, 0}, {255, 108, 255}, {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {4,  3,  {0, 0}, {255, 108, 255}, {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {1,  0,  {0, 0}, {255, 108, 255}, {0, 0, 0},  2,   {0, 0},  36, NULL,            0},
    {2,  0,  {0, 0}, {255, 108, 255}, {0, 0, 0},  2,   {0, 0},  36, NULL,            0},
    {3,  0,  {0, 0}, {255, 108, 255}, {0, 0, 0},  2,   {0, 0},  36, NULL,            0},
    {4,  0,  {0, 0}, {255, 108, 255}, {0, 0, 0},  2,   {0, 0},  36, NULL,            0},
    {5,  1,  {0, 0}, {65, 255, 255},  {0, 0, 0},  1,   {3, 9},  36, &cas_action_use, 0},
    {6,  1,  {0, 0}, {66, 255, 255},  {0, 0, 0},  1,   {3, 10}, 36, &cas_action_use, 0},
    {7,  1,  {0, 0}, {67, 255, 255},  {0, 0, 0},  1,   {3, 11}, 36, &cas_action_use, 0},
    {8,  1,  {0, 0}, {65, 255, 255},  {0, 0, 0},  1,   {3, 12}, 36, &cas_action_use, 0},
    {5,  3,  {0, 0}, {255, 255, 17},  {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {6,  3,  {0, 0}, {255, 255, 17},  {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {7,  3,  {0, 0}, {255, 255, 17},  {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {8,  3,  {0, 0}, {255, 255, 17},  {0, 0, 0},  1,   {0, 0},  36, NULL,            0},
    {5,  0,  {0, 0}, {65, 255, 255},  {0, 0, 0},  2,   {3, 9},  36, &cas_action_use, 0},
    {6,  0,  {0, 0}, {66, 255, 255},  {0, 0, 0},  2,   {3, 10}, 36, &cas_action_use, 0},
    {7,  0,  {0, 0}, {67, 255, 255},  {0, 0, 0},  2,   {3, 11}, 36, &cas_action_use, 0},
    {8,  0,  {0, 0}, {65, 255, 255},  {0, 0, 0},  2,   {3, 12}, 36, &cas_action_use, 0},
    {17, 11, {0, 0}, {35, 255, 255},  {-1, 0, 0}, 1,   {0, 0},  0,  NULL,            0},
    {17, 1,  {0, 0}, {65, 255, 255},  {0, 0, 0},  2,   {3, 9},  36, &cas_action_use, 0},
    {18, 1,  {0, 0}, {66, 255, 255},  {0, 0, 0},  2,   {3, 10}, 36, &cas_action_use, 0},
    {19, 1,  {0, 0}, {67, 255, 255},  {0, 0, 0},  2,   {3, 11}, 36, &cas_action_use, 0},
    {20, 1,  {0, 0}, {65, 255, 255},  {0, 0, 0},  2,   {3, 12}, 36, &cas_action_use, 0},
    {9,  20, {0, 0}, {255, 255, 255}, {0, 0, 0},  1,   {0, 0},  35, NULL,            0},
    {10, 20, {0, 0}, {255, 255, 255}, {0, 0, 0},  1,   {0, 0},  35, NULL,            0},
    {11, 20, {0, 0}, {255, 255, 255}, {0, 0, 0},  1,   {0, 0},  35, NULL,            0},
    {12, 20, {0, 0}, {255, 255, 255}, {0, 0, 0},  1,   {0, 0},  35, NULL,            0},
    {9,  0,  {0, 0}, {255, 255, 74},  {0, 0, 0},  2,   {0, 0},  35, NULL,            0},
    {10, 1,  {0, 0}, {255, 255, 74},  {0, 0, 0},  2,   {0, 0},  35, NULL,            0},
    {11, 1,  {0, 0}, {255, 255, 75},  {0, 0, 0},  2,   {0, 0},  35, NULL,            0},
    {12, 1,  {0, 0}, {255, 255, 74},  {0, 0, 0},  2,   {0, 0},  35, NULL,            0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0},  255, {0, 0},  0,  NULL,            0},
};

static const CAS_SEQUENCE use_seq1[] = {
    {1,  0,  {0, 0}, {255, 255, 118}, {0, 0, 0}, 255, {5, 17}, 64, NULL,            0},
    {2,  0,  {0, 0}, {255, 255, 118}, {0, 0, 0}, 255, {5, 18}, 64, NULL,            0},
    {3,  0,  {0, 0}, {255, 255, 119}, {0, 0, 0}, 255, {5, 19}, 64, NULL,            0},
    {4,  0,  {0, 0}, {255, 255, 118}, {0, 0, 0}, 255, {5, 20}, 64, NULL,            0},
    {5,  0,  {0, 0}, {65, 255, 255},  {0, 0, 0}, 255, {3, 9},  64, &cas_action_use, 0},
    {6,  0,  {0, 0}, {66, 255, 255},  {0, 0, 0}, 255, {3, 10}, 64, &cas_action_use, 0},
    {7,  0,  {0, 0}, {67, 255, 255},  {0, 0, 0}, 255, {3, 11}, 64, &cas_action_use, 0},
    {8,  0,  {0, 0}, {65, 255, 255},  {0, 0, 0}, 255, {3, 12}, 64, &cas_action_use, 0},
    {17, 0,  {0, 0}, {65, 255, 255},  {0, 0, 0}, 255, {3, 9},  64, &cas_action_use, 0},
    {18, 0,  {0, 0}, {66, 255, 255},  {0, 0, 0}, 255, {3, 10}, 64, &cas_action_use, 0},
    {19, 0,  {0, 0}, {67, 255, 255},  {0, 0, 0}, 255, {3, 11}, 64, &cas_action_use, 0},
    {20, 0,  {0, 0}, {65, 255, 255},  {0, 0, 0}, 255, {3, 12}, 64, &cas_action_use, 0},
    {9,  20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {0, 0},  35, NULL,            0},
    {10, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {0, 0},  35, NULL,            0},
    {11, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {0, 0},  35, NULL,            0},
    {12, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {0, 0},  35, NULL,            0},
    {9,  0,  {0, 0}, {255, 255, 74},  {0, 0, 0}, 2,   {0, 0},  35, NULL,            0},
    {10, 0,  {0, 0}, {255, 255, 74},  {0, 0, 0}, 2,   {0, 0},  35, NULL,            0},
    {11, 0,  {0, 0}, {255, 255, 75},  {0, 0, 0}, 2,   {0, 0},  35, NULL,            0},
    {12, 0,  {0, 0}, {255, 255, 74},  {0, 0, 0}, 2,   {0, 0},  35, NULL,            0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,            0},
};

static const CAS_SEQUENCE switch_seq[] = {
    {1,  1, {0, 0}, {129, 255, 255}, {0, 0, 0}, 1,   {5, 17}, 47, NULL,            0},
    {2,  1, {0, 0}, {129, 255, 255}, {0, 0, 0}, 1,   {5, 18}, 47, NULL,            0},
    {3,  1, {0, 0}, {130, 255, 255}, {0, 0, 0}, 1,   {5, 19}, 47, NULL,            0},
    {4,  1, {0, 0}, {129, 255, 255}, {0, 0, 0}, 1,   {5, 20}, 47, NULL,            0},
    {1,  2, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {2,  2, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {3,  2, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {4,  2, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {1,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {2,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {3,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {4,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {1,  7, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {2,  7, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {3,  7, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {4,  7, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  47, NULL,            0},
    {1,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  47, NULL,            0},
    {2,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  47, NULL,            0},
    {3,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  47, NULL,            0},
    {4,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  47, NULL,            0},
    {17, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  0,  &cas_action_use, 0},
    {18, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2},  0,  &cas_action_use, 0},
    {19, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3},  0,  &cas_action_use, 0},
    {20, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4},  0,  &cas_action_use, 0},
    {6,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  &cas_action_use, 0},
    {7,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  &cas_action_use, 0},
    {8,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  &cas_action_use, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,            0},
};

static const CAS_SEQUENCE kick_seq[] = {
    {1,  0, {0, 0}, {255, 255, 51},  {0, 0, 0}, 255, {5, 17}, 49, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 51},  {0, 0, 0}, 255, {5, 18}, 49, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 51},  {0, 0, 0}, 255, {5, 19}, 49, NULL, 0},
    {4,  0, {0, 0}, {255, 255, 51},  {0, 0, 0}, 255, {5, 20}, 49, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL, 0},
};

static const CAS_SEQUENCE use_seq2[] = {
    {17, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_use, 0},
    {18, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2}, 0, &cas_action_use, 0},
    {19, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3}, 0, &cas_action_use, 0},
    {20, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4}, 0, &cas_action_use, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL,            0},
};

static const CAS_SEQUENCE pickup_seq0[] = {
    {2,  1, {0, 0}, {79, 255, 255},  {0, 0, 0}, 1,   {5, 18}, 50, NULL,            0},
    {3,  1, {0, 0}, {80, 255, 255},  {0, 0, 0}, 1,   {5, 19}, 50, NULL,            0},
    {4,  1, {0, 0}, {79, 255, 255},  {0, 0, 0}, 1,   {5, 20}, 50, NULL,            0},
    {1,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  50, NULL,            0},
    {2,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  50, NULL,            0},
    {3,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  50, NULL,            0},
    {4,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  50, NULL,            0},
    {18, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2},  0,  &cas_action_use, 0},
    {19, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3},  0,  &cas_action_use, 0},
    {20, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4},  0,  &cas_action_use, 0},
    {1,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  50, NULL,            0},
    {2,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  50, NULL,            0},
    {3,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  50, NULL,            0},
    {4,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  50, NULL,            0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,            0},
};

static const CAS_SEQUENCE pickup_seq1[] = {
    {1,  1, {0, 0}, {79, 255, 255},  {0, 0, 0}, 1,   {5, 17}, 65, NULL,            0},
    {2,  1, {0, 0}, {79, 255, 255},  {0, 0, 0}, 1,   {5, 18}, 65, NULL,            0},
    {3,  1, {0, 0}, {80, 255, 255},  {0, 0, 0}, 1,   {5, 19}, 65, NULL,            0},
    {4,  1, {0, 0}, {79, 255, 255},  {0, 0, 0}, 1,   {5, 20}, 65, NULL,            0},
    {1,  2, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  65, NULL,            0},
    {2,  2, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  65, NULL,            0},
    {3,  2, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  65, NULL,            0},
    {4,  2, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  65, NULL,            0},
    {1,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  65, NULL,            0},
    {2,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  65, NULL,            0},
    {3,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  65, NULL,            0},
    {4,  3, {0, 0}, {255, 108, 255}, {0, 0, 0}, 1,   {0, 0},  65, NULL,            0},
    {1,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  65, NULL,            0},
    {2,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  65, NULL,            0},
    {3,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  65, NULL,            0},
    {4,  0, {0, 0}, {255, 108, 255}, {0, 0, 0}, 2,   {0, 0},  65, NULL,            0},
    {17, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  0,  &cas_action_use, 0},
    {18, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2},  0,  &cas_action_use, 0},
    {19, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3},  0,  &cas_action_use, 0},
    {20, 1, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4},  0,  &cas_action_use, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,            0},
};

static const CAS_SEQUENCE holster_seq[] = {
    {33, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_change_weapon, 0},
    {34, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_change_weapon, 0},
    {35, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_change_weapon, 0},
    {36, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_change_weapon, 0},
    {1,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {2,  1, {0, 0}, {121, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {3,  1, {0, 0}, {122, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {4,  1, {0, 0}, {121, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {2,  2, {0, 0}, {148, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {3,  2, {0, 0}, {149, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {4,  2, {0, 0}, {148, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {2,  3, {0, 0}, {102, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {3,  3, {0, 0}, {103, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {4,  3, {0, 0}, {102, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_change_weapon, 0},
    {5,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {6,  1, {0, 0}, {69, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {7,  1, {0, 0}, {70, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {8,  1, {0, 0}, {68, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {6,  2, {0, 0}, {15, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {7,  2, {0, 0}, {16, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {8,  2, {0, 0}, {14, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {6,  3, {0, 0}, {15, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {7,  3, {0, 0}, {16, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {8,  3, {0, 0}, {14, 255, 255},  {0, 0, 0}, 255, {2, 5}, 0, &cas_action_change_weapon, 0},
    {9,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {10, 1, {0, 0}, {121, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {11, 1, {0, 0}, {122, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {12, 1, {0, 0}, {121, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {10, 2, {0, 0}, {148, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {11, 2, {0, 0}, {149, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {12, 2, {0, 0}, {148, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {10, 3, {0, 0}, {102, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {11, 3, {0, 0}, {103, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {12, 3, {0, 0}, {102, 255, 255}, {0, 0, 0}, 255, {3, 9}, 0, &cas_action_change_weapon, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL,                      0},
};

static const CAS_SEQUENCE aim_seq[] = {
    {2,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {3,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {4,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {6,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {7,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {8,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {26, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {27, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {28, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, &cas_action_target_aim, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL,                   0},
};

static const CAS_SEQUENCE hang_enter[] = {
    {33, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 25}, 0, NULL, 0},
    {34, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 26}, 0, NULL, 0},
    {35, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 27}, 0, NULL, 0},
    {36, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 28}, 0, NULL, 0},
    {13, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 25}, 0, NULL, 0},
    {14, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 26}, 0, NULL, 0},
    {15, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 27}, 0, NULL, 0},
    {16, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 28}, 0, NULL, 0},
    {17, 1, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 25}, 0, NULL, 0},
    {18, 1, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 26}, 0, NULL, 0},
    {19, 1, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 27}, 0, NULL, 0},
    {20, 1, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 28}, 0, NULL, 0},
    {45, 1, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 25}, 0, NULL, 0},
    {46, 1, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 26}, 0, NULL, 0},
    {47, 1, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 27}, 0, NULL, 0},
    {48, 1, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {8, 28}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE hang_seq[] = {
    {25, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {26, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {27, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {28, 0, {0, 0}, {255, 255, 44},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE shimmy_left[] = {
    {25, 0, {0, 0}, {255, 255, 106}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {26, 0, {0, 0}, {255, 255, 106}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {27, 0, {0, 0}, {255, 255, 106}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {28, 0, {0, 0}, {255, 255, 106}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE shimmy_right[] = {
    {25, 0, {0, 0}, {255, 255, 107}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {26, 0, {0, 0}, {255, 255, 107}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {27, 0, {0, 0}, {255, 255, 107}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {28, 0, {0, 0}, {255, 255, 107}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE grab_release[] = {
    {17, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, NULL,                     0},
    {18, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2}, 0, NULL,                     0},
    {19, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3}, 0, NULL,                     0},
    {20, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4}, 0, NULL,                     0},
    {25, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, &cas_action_release_grab, 0},
    {26, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2}, 0, &cas_action_release_grab, 0},
    {27, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3}, 0, &cas_action_release_grab, 0},
    {28, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4}, 0, &cas_action_release_grab, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL,                     0},
};

static const CAS_SEQUENCE hang_drop[] = {
    {25, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {13, 45}, 51, &cas_action_release_grab, 0},
    {26, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {13, 46}, 51, &cas_action_release_grab, 0},
    {27, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {13, 47}, 51, &cas_action_release_grab, 0},
    {28, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {13, 48}, 51, &cas_action_release_grab, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0,  NULL,                     0},
};

static const CAS_SEQUENCE roll_seq[] = {
    {2,  1,  {0, 0}, {255, 255, 126}, {0, 0, 0}, 255, {9, 30}, 46, NULL,                 0},
    {3,  1,  {0, 0}, {255, 255, 127}, {0, 0, 0}, 255, {9, 31}, 46, NULL,                 0},
    {4,  1,  {0, 0}, {255, 255, 126}, {0, 0, 0}, 255, {9, 32}, 46, NULL,                 0},
    {2,  2,  {0, 0}, {255, 255, 126}, {0, 0, 0}, 255, {9, 30}, 46, NULL,                 0},
    {3,  2,  {0, 0}, {255, 255, 127}, {0, 0, 0}, 255, {9, 31}, 46, NULL,                 0},
    {4,  2,  {0, 0}, {255, 255, 126}, {0, 0, 0}, 255, {9, 32}, 46, NULL,                 0},
    {2,  3,  {0, 0}, {255, 255, 100}, {0, 0, 0}, 255, {9, 30}, 46, NULL,                 0},
    {3,  3,  {0, 0}, {255, 255, 101}, {0, 0, 0}, 255, {9, 31}, 46, NULL,                 0},
    {4,  3,  {0, 0}, {255, 255, 100}, {0, 0, 0}, 255, {9, 32}, 46, NULL,                 0},
    {6,  1,  {0, 0}, {255, 255, 72},  {0, 0, 0}, 255, {9, 30}, 46, NULL,                 0},
    {7,  1,  {0, 0}, {255, 255, 73},  {0, 0, 0}, 255, {9, 31}, 46, NULL,                 0},
    {8,  1,  {0, 0}, {255, 255, 71},  {0, 0, 0}, 255, {9, 32}, 46, NULL,                 0},
    {6,  2,  {0, 0}, {255, 255, 72},  {0, 0, 0}, 255, {9, 30}, 46, NULL,                 0},
    {7,  2,  {0, 0}, {255, 255, 73},  {0, 0, 0}, 255, {9, 31}, 46, NULL,                 0},
    {8,  2,  {0, 0}, {255, 255, 71},  {0, 0, 0}, 255, {9, 32}, 46, NULL,                 0},
    {6,  3,  {0, 0}, {255, 255, 72},  {0, 0, 0}, 255, {9, 30}, 46, NULL,                 0},
    {7,  3,  {0, 0}, {255, 255, 73},  {0, 0, 0}, 255, {9, 31}, 46, NULL,                 0},
    {8,  3,  {0, 0}, {255, 255, 71},  {0, 0, 0}, 255, {9, 32}, 46, NULL,                 0},
    {30, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 6},  0,  &cas_action_npc_done, 0},
    {31, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 7},  0,  &cas_action_npc_done, 0},
    {32, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 8},  0,  &cas_action_npc_done, 0},
    {30, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {2, 6},  11, &cas_action_npc_done, 0},
    {31, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {2, 7},  11, &cas_action_npc_done, 0},
    {32, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {2, 8},  11, &cas_action_npc_done, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL,                 0},
};

static const CAS_SEQUENCE fall_seq2[] = {
    {33, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 33}, 0, NULL, 0},
    {34, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 34}, 0, NULL, 0},
    {35, 0, {0, 0}, {255, 255, 145}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {36, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 36}, 0, NULL, 0},
    {1,  0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 33}, 0, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 34}, 0, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 145}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {4,  0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 36}, 0, NULL, 0},
    {5,  0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 33}, 0, NULL, 0},
    {6,  0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 34}, 0, NULL, 0},
    {7,  0, {0, 0}, {255, 255, 145}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {8,  0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 36}, 0, NULL, 0},
    {13, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 33}, 0, NULL, 0},
    {14, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 34}, 0, NULL, 0},
    {15, 0, {0, 0}, {255, 255, 145}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {16, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 36}, 0, NULL, 0},
    {45, 0, {0, 0}, {255, 255, 42},  {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
    {46, 0, {0, 0}, {255, 255, 42},  {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
    {47, 0, {0, 0}, {255, 255, 42},  {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
    {48, 0, {0, 0}, {255, 255, 42},  {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
};

static const CAS_SEQUENCE fall_mode[] = {
    {1,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 33}, 0, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 34}, 0, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {4,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 36}, 0, NULL, 0},
    {5,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 33}, 0, NULL, 0},
    {6,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 34}, 0, NULL, 0},
    {7,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {8,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 36}, 0, NULL, 0},
    {13, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 33}, 0, NULL, 0},
    {14, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 34}, 0, NULL, 0},
    {15, 0, {0, 0}, {255, 255, 145}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {16, 0, {0, 0}, {255, 255, 143}, {0, 0, 0}, 255, {10, 36}, 0, NULL, 0},
    {45, 0, {0, 0}, {255, 255, 42},  {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
    {46, 0, {0, 0}, {255, 255, 42},  {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
    {47, 0, {0, 0}, {255, 255, 42},  {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
    {48, 0, {0, 0}, {255, 255, 42},  {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
};

static const CAS_SEQUENCE land_seq[] = {
    {33, 1, {0, 0}, {255, 255, 144}, {0, 0, 0}, 255, {12, 41}, 33, NULL, 0},
    {34, 1, {0, 0}, {255, 255, 144}, {0, 0, 0}, 255, {12, 42}, 33, NULL, 0},
    {35, 1, {0, 0}, {255, 255, 146}, {0, 0, 0}, 255, {12, 43}, 33, NULL, 0},
    {36, 1, {0, 0}, {255, 255, 144}, {0, 0, 0}, 255, {12, 44}, 33, NULL, 0},
    {33, 2, {0, 0}, {255, 255, 144}, {0, 0, 0}, 255, {12, 41}, 33, NULL, 0},
    {34, 2, {0, 0}, {255, 255, 144}, {0, 0, 0}, 255, {12, 42}, 33, NULL, 0},
    {35, 2, {0, 0}, {255, 255, 146}, {0, 0, 0}, 255, {12, 43}, 33, NULL, 0},
    {36, 2, {0, 0}, {255, 255, 144}, {0, 0, 0}, 255, {12, 44}, 33, NULL, 0},
    {33, 3, {0, 0}, {255, 255, 97},  {0, 0, 0}, 255, {12, 41}, 33, NULL, 0},
    {34, 3, {0, 0}, {255, 255, 97},  {0, 0, 0}, 255, {12, 42}, 33, NULL, 0},
    {35, 3, {0, 0}, {255, 255, 98},  {0, 0, 0}, 255, {12, 43}, 33, NULL, 0},
    {36, 3, {0, 0}, {255, 255, 97},  {0, 0, 0}, 255, {12, 44}, 33, NULL, 0},
    {45, 0, {0, 0}, {255, 255, 43},  {0, 0, 0}, 255, {12, 41}, 33, NULL, 0},
    {46, 0, {0, 0}, {255, 255, 43},  {0, 0, 0}, 255, {12, 42}, 33, NULL, 0},
    {47, 0, {0, 0}, {255, 255, 43},  {0, 0, 0}, 255, {12, 43}, 33, NULL, 0},
    {48, 0, {0, 0}, {255, 255, 43},  {0, 0, 0}, 255, {12, 44}, 33, NULL, 0},
    {41, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},   0,  NULL, 0},
    {42, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2},   0,  NULL, 0},
    {43, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3},   0,  NULL, 0},
    {44, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4},   0,  NULL, 0},
    {41, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},   0,  NULL, 0},
    {42, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2},   0,  NULL, 0},
    {43, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3},   0,  NULL, 0},
    {44, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4},   0,  NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0,  NULL, 0},
};

static const CAS_SEQUENCE land_reset[] = {
    {41, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, NULL, 0},
    {42, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2}, 0, NULL, 0},
    {43, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3}, 0, NULL, 0},
    {44, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4}, 0, NULL, 0},
    {33, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, NULL, 0},
    {34, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2}, 0, NULL, 0},
    {35, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3}, 0, NULL, 0},
    {36, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4}, 0, NULL, 0},
    {45, 0, {0, 0}, {255, 255, 43},  {0, 0, 0}, 255, {1, 1}, 0, NULL, 0},
    {46, 0, {0, 0}, {255, 255, 43},  {0, 0, 0}, 255, {1, 2}, 0, NULL, 0},
    {47, 0, {0, 0}, {255, 255, 43},  {0, 0, 0}, 255, {1, 3}, 0, NULL, 0},
    {48, 0, {0, 0}, {255, 255, 43},  {0, 0, 0}, 255, {1, 4}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE use_finish[] = {
    {10, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 6}, 0, NULL, 0},
    {11, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 7}, 0, NULL, 0},
    {12, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 8}, 0, NULL, 0},
    {9,  0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {1, 1}, 0, NULL, 0},
    {10, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {1, 2}, 0, NULL, 0},
    {11, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {1, 3}, 0, NULL, 0},
    {12, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 2,   {1, 4}, 0, NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE unarmed_seq[] = {
    {1,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1}, 0, NULL, 0},
    {5,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {2, 5}, 0, NULL, 0},
    {6,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {2, 5}, 0, NULL, 0},
    {7,  0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {2, 5}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE draw_seq0[] = {
    {33, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 36}, 0, NULL,                      0},
    {34, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 36}, 0, NULL,                      0},
    {35, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 36}, 0, NULL,                      0},
    {1,  1, {0, 0}, {114, 255, 255}, {0, 0, 0}, 2,   {1, 4},   0, NULL,                      0},
    {1,  9, {0, 0}, {114, 255, 255}, {0, 0, 0}, 1,   {1, 4},   0, &cas_action_sniper_weapon, 0},
    {1,  2, {0, 0}, {141, 255, 255}, {0, 0, 0}, 255, {1, 4},   0, NULL,                      0},
    {1,  3, {0, 0}, {95, 255, 255},  {0, 0, 0}, 255, {1, 4},   0, NULL,                      0},
    {2,  1, {0, 0}, {114, 255, 255}, {0, 0, 0}, 2,   {1, 4},   0, NULL,                      0},
    {2,  9, {0, 0}, {114, 255, 255}, {0, 0, 0}, 1,   {1, 4},   0, &cas_action_sniper_weapon, 0},
    {2,  2, {0, 0}, {141, 255, 255}, {0, 0, 0}, 255, {1, 4},   0, NULL,                      0},
    {2,  3, {0, 0}, {95, 255, 255},  {0, 0, 0}, 255, {1, 4},   0, NULL,                      0},
    {3,  1, {0, 0}, {114, 255, 255}, {0, 0, 0}, 2,   {1, 4},   0, NULL,                      0},
    {3,  9, {0, 0}, {114, 255, 255}, {0, 0, 0}, 1,   {1, 4},   0, &cas_action_sniper_weapon, 0},
    {3,  2, {0, 0}, {141, 255, 255}, {0, 0, 0}, 255, {1, 4},   0, NULL,                      0},
    {3,  3, {0, 0}, {95, 255, 255},  {0, 0, 0}, 255, {1, 4},   0, NULL,                      0},
    {5,  1, {0, 0}, {61, 255, 255},  {0, 0, 0}, 2,   {2, 8},   0, NULL,                      0},
    {5,  9, {0, 0}, {61, 255, 255},  {0, 0, 0}, 1,   {2, 8},   0, &cas_action_sniper_weapon, 0},
    {5,  2, {0, 0}, {10, 255, 255},  {0, 0, 0}, 255, {2, 8},   0, NULL,                      0},
    {5,  3, {0, 0}, {10, 255, 255},  {0, 0, 0}, 255, {2, 8},   0, NULL,                      0},
    {6,  1, {0, 0}, {61, 255, 255},  {0, 0, 0}, 2,   {2, 8},   0, NULL,                      0},
    {6,  9, {0, 0}, {61, 255, 255},  {0, 0, 0}, 1,   {2, 8},   0, &cas_action_sniper_weapon, 0},
    {6,  2, {0, 0}, {10, 255, 255},  {0, 0, 0}, 255, {2, 8},   0, NULL,                      0},
    {6,  3, {0, 0}, {10, 255, 255},  {0, 0, 0}, 255, {2, 8},   0, NULL,                      0},
    {7,  1, {0, 0}, {61, 255, 255},  {0, 0, 0}, 2,   {2, 8},   0, NULL,                      0},
    {7,  9, {0, 0}, {61, 255, 255},  {0, 0, 0}, 1,   {2, 8},   0, &cas_action_sniper_weapon, 0},
    {7,  2, {0, 0}, {10, 255, 255},  {0, 0, 0}, 255, {2, 8},   0, NULL,                      0},
    {7,  3, {0, 0}, {10, 255, 255},  {0, 0, 0}, 255, {2, 8},   0, NULL,                      0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0, NULL,                      0},
};

static const CAS_SEQUENCE draw_seq1[] = {
    {33, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 34}, 0, NULL,                      0},
    {34, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 34}, 0, NULL,                      0},
    {35, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 34}, 0, NULL,                      0},
    {1,  1, {0, 0}, {114, 255, 255}, {0, 0, 0}, 2,   {1, 2},   0, NULL,                      0},
    {1,  9, {0, 0}, {114, 255, 255}, {0, 0, 0}, 1,   {1, 2},   0, &cas_action_sniper_weapon, 0},
    {1,  2, {0, 0}, {141, 255, 255}, {0, 0, 0}, 255, {1, 2},   0, NULL,                      0},
    {1,  3, {0, 0}, {95, 255, 255},  {0, 0, 0}, 255, {1, 2},   0, NULL,                      0},
    {5,  1, {0, 0}, {62, 255, 255},  {0, 0, 0}, 2,   {2, 6},   0, NULL,                      0},
    {5,  9, {0, 0}, {62, 255, 255},  {0, 0, 0}, 1,   {2, 6},   0, &cas_action_sniper_weapon, 0},
    {5,  2, {0, 0}, {11, 255, 255},  {0, 0, 0}, 255, {2, 6},   0, NULL,                      0},
    {5,  3, {0, 0}, {11, 255, 255},  {0, 0, 0}, 255, {2, 6},   0, NULL,                      0},
    {3,  1, {0, 0}, {114, 255, 255}, {0, 0, 0}, 2,   {1, 2},   0, NULL,                      0},
    {3,  9, {0, 0}, {114, 255, 255}, {0, 0, 0}, 1,   {1, 2},   0, &cas_action_sniper_weapon, 0},
    {3,  2, {0, 0}, {141, 255, 255}, {0, 0, 0}, 255, {1, 2},   0, NULL,                      0},
    {3,  3, {0, 0}, {95, 255, 255},  {0, 0, 0}, 255, {1, 2},   0, NULL,                      0},
    {7,  1, {0, 0}, {62, 255, 255},  {0, 0, 0}, 2,   {2, 6},   0, NULL,                      0},
    {7,  9, {0, 0}, {62, 255, 255},  {0, 0, 0}, 1,   {2, 6},   0, &cas_action_sniper_weapon, 0},
    {7,  2, {0, 0}, {11, 255, 255},  {0, 0, 0}, 255, {2, 6},   0, NULL,                      0},
    {7,  3, {0, 0}, {11, 255, 255},  {0, 0, 0}, 255, {2, 6},   0, NULL,                      0},
    {4,  1, {0, 0}, {114, 255, 255}, {0, 0, 0}, 2,   {1, 2},   0, NULL,                      0},
    {4,  9, {0, 0}, {114, 255, 255}, {0, 0, 0}, 1,   {1, 2},   0, &cas_action_sniper_weapon, 0},
    {4,  2, {0, 0}, {141, 255, 255}, {0, 0, 0}, 255, {1, 2},   0, NULL,                      0},
    {4,  3, {0, 0}, {95, 255, 255},  {0, 0, 0}, 255, {1, 2},   0, NULL,                      0},
    {8,  1, {0, 0}, {62, 255, 255},  {0, 0, 0}, 2,   {2, 6},   0, NULL,                      0},
    {8,  9, {0, 0}, {62, 255, 255},  {0, 0, 0}, 1,   {2, 6},   0, &cas_action_sniper_weapon, 0},
    {8,  2, {0, 0}, {11, 255, 255},  {0, 0, 0}, 255, {2, 6},   0, NULL,                      0},
    {8,  3, {0, 0}, {11, 255, 255},  {0, 0, 0}, 255, {2, 6},   0, NULL,                      0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0, NULL,                      0},
};

static const CAS_SEQUENCE draw_seq2[] = {
    {33, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 35}, 0, NULL,                      0},
    {34, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 35}, 0, NULL,                      0},
    {35, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {10, 35}, 0, NULL,                      0},
    {1,  1, {0, 0}, {115, 255, 255}, {0, 0, 0}, 2,   {1, 3},   0, NULL,                      0},
    {1,  9, {0, 0}, {115, 255, 255}, {0, 0, 0}, 1,   {1, 3},   0, &cas_action_sniper_weapon, 0},
    {1,  2, {0, 0}, {142, 255, 255}, {0, 0, 0}, 255, {1, 3},   0, NULL,                      0},
    {1,  3, {0, 0}, {96, 255, 255},  {0, 0, 0}, 255, {1, 3},   0, NULL,                      0},
    {2,  1, {0, 0}, {115, 255, 255}, {0, 0, 0}, 2,   {1, 3},   0, NULL,                      0},
    {2,  9, {0, 0}, {115, 255, 255}, {0, 0, 0}, 1,   {1, 3},   0, &cas_action_sniper_weapon, 0},
    {2,  2, {0, 0}, {142, 255, 255}, {0, 0, 0}, 255, {1, 3},   0, NULL,                      0},
    {2,  3, {0, 0}, {96, 255, 255},  {0, 0, 0}, 255, {1, 3},   0, NULL,                      0},
    {4,  1, {0, 0}, {115, 255, 255}, {0, 0, 0}, 2,   {1, 3},   0, NULL,                      0},
    {4,  9, {0, 0}, {115, 255, 255}, {0, 0, 0}, 1,   {1, 3},   0, &cas_action_sniper_weapon, 0},
    {4,  2, {0, 0}, {142, 255, 255}, {0, 0, 0}, 255, {1, 3},   0, NULL,                      0},
    {4,  3, {0, 0}, {96, 255, 255},  {0, 0, 0}, 255, {1, 3},   0, NULL,                      0},
    {5,  1, {0, 0}, {63, 255, 255},  {0, 0, 0}, 2,   {2, 7},   0, NULL,                      0},
    {5,  1, {0, 0}, {63, 255, 255},  {0, 0, 0}, 1,   {2, 7},   0, &cas_action_sniper_weapon, 0},
    {5,  2, {0, 0}, {12, 255, 255},  {0, 0, 0}, 255, {2, 7},   0, NULL,                      0},
    {5,  3, {0, 0}, {12, 255, 255},  {0, 0, 0}, 255, {2, 7},   0, NULL,                      0},
    {6,  1, {0, 0}, {63, 255, 255},  {0, 0, 0}, 2,   {2, 7},   0, NULL,                      0},
    {6,  1, {0, 0}, {63, 255, 255},  {0, 0, 0}, 1,   {2, 7},   0, &cas_action_sniper_weapon, 0},
    {6,  2, {0, 0}, {12, 255, 255},  {0, 0, 0}, 255, {2, 7},   0, NULL,                      0},
    {6,  3, {0, 0}, {12, 255, 255},  {0, 0, 0}, 255, {2, 7},   0, NULL,                      0},
    {8,  1, {0, 0}, {63, 255, 255},  {0, 0, 0}, 2,   {2, 7},   0, NULL,                      0},
    {8,  1, {0, 0}, {63, 255, 255},  {0, 0, 0}, 1,   {2, 7},   0, &cas_action_sniper_weapon, 0},
    {8,  2, {0, 0}, {12, 255, 255},  {0, 0, 0}, 255, {2, 7},   0, NULL,                      0},
    {8,  3, {0, 0}, {12, 255, 255},  {0, 0, 0}, 255, {2, 7},   0, NULL,                      0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0, NULL,                      0},
};

static const CAS_SEQUENCE reload_seq[] = {
    {2,  1, {0, 0}, {123, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  2, {0, 0}, {136, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  3, {0, 0}, {90, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  1, {0, 0}, {113, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  2, {0, 0}, {140, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  3, {0, 0}, {94, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  1, {0, 0}, {56, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  2, {0, 0}, {8, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  3, {0, 0}, {8, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  1, {0, 0}, {57, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  2, {0, 0}, {9, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  3, {0, 0}, {9, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE reload_reset[] = {
    {2,  1, {0, 0}, {109, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  2, {0, 0}, {134, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  3, {0, 0}, {88, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  1, {0, 0}, {46, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  2, {0, 0}, {137, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  3, {0, 0}, {91, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  1, {0, 0}, {47, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  2, {0, 0}, {3, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {6,  3, {0, 0}, {3, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  1, {0, 0}, {49, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  2, {0, 0}, {5, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  3, {0, 0}, {5, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE reload_special[] = {
    {3,  1, {0, 0}, {112, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  2, {0, 0}, {139, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  3, {0, 0}, {93, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  1, {0, 0}, {55, 255, 255},  {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  2, {0, 0}, {7, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {7,  3, {0, 0}, {7, 255, 255},   {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE step_left[] = {
    {1,  1, {0, 0}, {255, 116, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  1, {0, 0}, {255, 116, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  1, {0, 0}, {255, 116, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {4,  1, {0, 0}, {255, 116, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE step_right[] = {
    {1,  1, {0, 0}, {255, 117, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {2,  1, {0, 0}, {255, 117, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {3,  1, {0, 0}, {255, 117, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {4,  1, {0, 0}, {255, 117, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE burn_seq[] = {
    {0,  0, {0, 0}, {255, 255, 40},  {0, 0, -1}, 255, {14, 53}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0},  255, {0, 0},   0, NULL, 0},
};

static const CAS_SEQUENCE surrender_seq[] = {
    {1,  0, {0, 0}, {255, 255, 118}, {0, 0, 0},  1,   {5, 17},  86, NULL, 0},
    {2,  0, {0, 0}, {255, 255, 118}, {0, 0, 0},  1,   {5, 17},  86, NULL, 0},
    {3,  0, {0, 0}, {255, 255, 119}, {0, 0, 0},  1,   {5, 17},  86, NULL, 0},
    {4,  0, {0, 0}, {255, 255, 118}, {0, 0, 0},  1,   {5, 17},  86, NULL, 0},
    {5,  0, {0, 0}, {255, 255, 78},  {0, 0, 0},  1,   {15, 54}, 86, NULL, 0},
    {6,  0, {0, 0}, {255, 255, 78},  {0, 0, 0},  1,   {15, 54}, 86, NULL, 0},
    {7,  0, {0, 0}, {255, 255, 78},  {0, 0, 0},  1,   {15, 54}, 86, NULL, 0},
    {8,  0, {0, 0}, {255, 255, 78},  {0, 0, 0},  1,   {15, 54}, 86, NULL, 0},
    {17, 0, {0, 0}, {255, 255, 78},  {0, 0, 0},  1,   {15, 54}, 86, NULL, 0},
    {0,  0, {0, 0}, {255, 255, 128}, {0, 0, -1}, 2,   {15, 54}, 0,  NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0},  255, {0, 0},   0,  NULL, 0},
};

static const CAS_SEQUENCE flee_seq[] = {
    {54, 0, {0, 0}, {255, 255, 41},  {0, 0, 0}, 255, {5, 17}, 87, NULL, 0},
    {17, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 1},  0,  NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0,  NULL, 0},
};

static const CAS_SEQUENCE radio_seq0[] = {
    {2,  0,  {0, 0}, {255, 255, 118}, {0, 0, 0}, 255, {5, 18},  92, NULL, 0},
    {3,  0,  {0, 0}, {255, 255, 119}, {0, 0, 0}, 255, {5, 19},  92, NULL, 0},
    {4,  0,  {0, 0}, {255, 255, 118}, {0, 0, 0}, 255, {5, 20},  92, NULL, 0},
    {10, 0,  {0, 0}, {255, 255, 118}, {0, 0, 0}, 2,   {5, 18},  92, NULL, 0},
    {11, 0,  {0, 0}, {255, 255, 119}, {0, 0, 0}, 2,   {5, 19},  92, NULL, 0},
    {12, 0,  {0, 0}, {255, 255, 118}, {0, 0, 0}, 2,   {5, 20},  92, NULL, 0},
    {10, 20, {0, 0}, {85, 52, 255},   {0, 0, 0}, 1,   {16, 56}, 0,  NULL, 0},
    {11, 20, {0, 0}, {86, 52, 255},   {0, 0, 0}, 1,   {16, 57}, 0,  NULL, 0},
    {12, 20, {0, 0}, {85, 52, 255},   {0, 0, 0}, 1,   {16, 58}, 0,  NULL, 0},
    {6,  0,  {0, 0}, {85, 52, 255},   {0, 0, 0}, 255, {16, 56}, 0,  NULL, 0},
    {7,  0,  {0, 0}, {86, 52, 255},   {0, 0, 0}, 255, {16, 57}, 0,  NULL, 0},
    {8,  0,  {0, 0}, {85, 52, 255},   {0, 0, 0}, 255, {16, 58}, 0,  NULL, 0},
    {18, 0,  {0, 0}, {85, 52, 255},   {0, 0, 0}, 255, {16, 56}, 0,  NULL, 0},
    {19, 0,  {0, 0}, {86, 52, 255},   {0, 0, 0}, 255, {16, 57}, 0,  NULL, 0},
    {20, 0,  {0, 0}, {85, 52, 255},   {0, 0, 0}, 255, {16, 58}, 0,  NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0,  NULL, 0},
};

static const CAS_SEQUENCE radio_seq1[] = {
    {2,  0, {0, 0}, {83, 108, 255},  {0, 0, 0}, 255, {16, 56}, 0, NULL, 0},
    {3,  0, {0, 0}, {84, 108, 255},  {0, 0, 0}, 255, {16, 57}, 0, NULL, 0},
    {4,  0, {0, 0}, {83, 108, 255},  {0, 0, 0}, 255, {16, 58}, 0, NULL, 0},
    {6,  0, {0, 0}, {83, 108, 255},  {0, 0, 0}, 255, {16, 56}, 0, NULL, 0},
    {7,  0, {0, 0}, {84, 108, 255},  {0, 0, 0}, 255, {16, 57}, 0, NULL, 0},
    {8,  0, {0, 0}, {83, 108, 255},  {0, 0, 0}, 255, {16, 58}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
};

static const CAS_SEQUENCE radio_finish[] = {
    {56, 0,  {0, 0}, {255, 255, 74},  {0, 0, 0}, 2,   {1, 2}, 0,  NULL, 0},
    {57, 0,  {0, 0}, {255, 255, 75},  {0, 0, 0}, 2,   {1, 3}, 0,  NULL, 0},
    {58, 0,  {0, 0}, {255, 255, 74},  {0, 0, 0}, 2,   {1, 4}, 0,  NULL, 0},
    {56, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 6}, 11, NULL, 0},
    {57, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 7}, 11, NULL, 0},
    {58, 20, {0, 0}, {255, 255, 255}, {0, 0, 0}, 1,   {2, 8}, 11, NULL, 0},
    {-1, 0,  {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0,  NULL, 0},
};

static const CAS_SEQUENCE radio_reset[] = {
    {56, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 2}, 0, NULL, 0},
    {57, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3}, 0, NULL, 0},
    {58, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 4}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

CAS_PROFILE cas_player_profiles[CAS_PROFILE_COUNT] = {
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,           NULL,                      0x00000000, cas_profile_bounds, 0, 0},
    {0x00000002, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, idle_seq,       NULL,                      0x00000000, cas_profile_bounds, 0, 0},
    {0x00000106, 0x00000002, 0x00000000, 0x00020000, 0x00000000, 0x00000000, target_seq0,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00000106, 0x00000003, 0x00000000, 0x00020000, 0x10000000, 0x00000000, target_seq1,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00014316, 0x00000004, 0x00000000, 0x000C0000, 0x00000000, 0x00000000, NULL,           &cas_action_move,          0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000005, 0x00000000, 0x00083400, 0x00000002, 0x0000000C, idle_seq,       NULL,                      0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000006, 0x00000000, 0x08083400, 0x00000004, 0x0000000A, walk_seq,       NULL,                      0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000007, 0x00000000, 0x08003400, 0x00000008, 0x00000006, run_seq,        &cas_action_npc_sound,     0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000008, 0x00000000, 0x0008240C, 0x00000000, 0x00000000, turn_left,      NULL,                      0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000009, 0x00000000, 0x0008240C, 0x00000000, 0x00000000, turn_right,     NULL,                      0x00000000, NULL,               0, 0},
    {0x00000306, 0x0000000A, 0x00000000, 0x00102800, 0x00100000, 0x00000000, kneel_mode,     &cas_action_crouch,        0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000000B, 0x00000000, 0x00002000, 0x00000000, 0x00100000, stand_seq,      &cas_action_npc_done,      0x00000000, cas_profile_bounds, 0, 0},
    {0x00000106, 0x0000000C, 0x00000000, 0x0C020200, 0x00000200, 0x00000010, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000000D, 0x00000000, 0x00000000, 0x00000000, 0x00000210, NULL,           NULL,                      0x0000000B, NULL,               0, 0},
    {0x00000000, 0x0000000E, 0x00000000, 0x00040000, 0x00000000, 0x00000000, NULL,           &cas_action_damage,        0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000000F, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death1_seq,     &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000010, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death6_seq,     &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000011, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death11_seq,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000012, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death12_seq,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000013, 0x00000000, 0x00000000, 0x00000000, 0x00000000, fall_seq0,      NULL,                      0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, fall_seq1,      &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000106, 0x00000015, 0x00000000, 0x00023400, 0x00000000, 0x00000000, NULL,           NULL,                      0x00000007, NULL,               0, 0},
    {0x00000106, 0x00000016, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,           NULL,                      0x00000008, NULL,               0, 0},
    {0x00000012, 0x00000017, 0x00000000, 0x01002000, 0x00000000, 0x00000000, NULL,           &cas_action_jump,          0x00000000, NULL,               0, 0},
    {0x00000012, 0x00000018, 0x00000000, 0x00000000, 0x00000000, 0x01000000, jump_seq,       NULL,                      0x00000000, NULL,               0, 0},
    {0x00000132, 0x00000019, 0x00000000, 0x00000000, 0x00000000, 0x00000000, pullup_seq0,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00000132, 0x0000001A, 0x00000000, 0x00200000, 0x00000000, 0x00000000, pullup_seq1,    NULL,                      0x00000000, NULL,               0, 0},
    {0x000000A4, 0x0000001B, 0x00000000, 0x00000200, 0x00000000, 0x00000000, climbdown_seq0, &cas_action_camera_mode,   0x00000000, NULL,               0, 0},
    {0x00002432, 0x0000001C, 0x00000000, 0x01000000, 0x00000000, 0x00010000, hang_enter,     &cas_action_camera_mode,   0x00000000, NULL,               0, 0},
    {0x00000100, 0x0000001D, 0x00000000, 0x00000000, 0x00000000, 0x00008102, shimmy_right,   NULL,                      0x00000000, NULL,               0, 0},
    {0x00000100, 0x0000001E, 0x00000000, 0x00000000, 0x00000000, 0x00008102, shimmy_left,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00000100, 0x0000001F, 0x00000000, 0x00000000, 0x00000002, 0x00008000, hang_seq,       &cas_action_camera_mode,   0x00000000, NULL,               0, 0},
    {0x00000122, 0x00000020, 0x00000000, 0x00000000, 0x00000000, 0x00000000, grab_release,   &cas_action_camera_mode,   0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000021, 0x00000000, 0x00040000, 0x00000000, 0x00018000, land_seq,       &cas_action_camera_mode,   0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000022, 0x00000000, 0x01080800, 0x00000802, 0x00000000, NULL,           &cas_action_use,           0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00000800, use_finish,     &cas_action_use,           0x00000000, NULL,               0, 0},
    {0x0000002E, 0x00000024, 0x00000000, 0x00000000, 0x00000002, 0x0000000C, use_seq0,       NULL,                      0x00000000, NULL,               0, 0},
    {0x0000040E, 0x00000025, 0x00000000, 0x00003000, 0x00000000, 0x00000000, holster_seq,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00000406, 0x00000026, 0x00000000, 0x00001000, 0x00000000, 0x00000000, unarmed_seq,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00000406, 0x00000027, 0x00000000, 0x00001000, 0x00000000, 0x00000000, draw_seq0,      NULL,                      0x00000000, NULL,               0, 0},
    {0x00000406, 0x00000028, 0x00000000, 0x00001000, 0x00000000, 0x00000000, draw_seq1,      NULL,                      0x00000000, NULL,               0, 0},
    {0x00000406, 0x00000029, 0x00000000, 0x00001000, 0x00000000, 0x00000000, draw_seq2,      NULL,                      0x00000000, NULL,               0, 0},
    {0x00000106, 0x0000002A, 0x00000000, 0x00060000, 0x00000000, 0x00000000, aim_seq,        NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000002B, 0x00000000, 0x00000000, 0x00000100, 0x00000000, NULL,           &cas_action_target_set,    0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000002C, 0x00000000, 0x00000000, 0x00000000, 0x00000100, NULL,           &cas_action_target_set,    0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000002D, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,           &cas_action_target_set,    0x00000000, NULL,               0, 0},
    {0x00000206, 0x0000002E, 0x00000000, 0x01003C00, 0x00000000, 0x00000000, roll_seq,       NULL,                      0x00000000, cas_profile_bounds, 0, 0},
    {0x00000026, 0x0000002F, 0x00000000, 0x00000000, 0x00000002, 0x0000000C, switch_seq,     &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00000002, 0x00000030, 0x00000000, 0x00000000, 0x00000000, 0x00000000, kick_seq,       &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00000020, 0x00000031, 0x00000000, 0x00000000, 0x00000000, 0x00000000, use_seq2,       NULL,                      0x00000000, NULL,               0, 0},
    {0x00000022, 0x00000032, 0x00000000, 0x00000000, 0x00000000, 0x00000000, pickup_seq0,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00002012, 0x00000033, 0x00000000, 0x01008000, 0x00008000, 0x00800000, fall_seq2,      &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000034, 0x00000000, 0x00003800, 0x00000000, 0x00000000, NULL,           &cas_action_change_weapon, 0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000035, 0x00000000, 0x00000000, 0x00200000, 0x00000000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000036, 0x00000000, 0x00000000, 0x00400000, 0x00000000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000037, 0x00000000, 0x00000000, 0x00000000, 0x00200000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000038, 0x00000000, 0x00000000, 0x00000000, 0x00400000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000004, 0x00000039, 0x00100000, 0x00000000, 0x00000000, 0x00000000, move_stop,      NULL,                      0x00000000, cas_profile_bounds, 0, 0},
    {0x00000004, 0x0000003A, 0x00100000, 0x02000000, 0x00000000, 0x00000000, move_start,     NULL,                      0x00000000, cas_profile_bounds, 0, 0},
    {0x00000106, 0x0000003B, 0x00000000, 0x01002400, 0x00000000, 0x00000000, attack_seq,     NULL,                      0x00000000, NULL,               0, 0},
    {0x00000106, 0x0000003C, 0x00000000, 0x01002400, 0x00000000, 0x00000000, attack_seq,     NULL,                      0x00000000, NULL,               0, 0},
    {0x00000106, 0x0000003D, 0x00000000, 0x01000000, 0x00000010, 0x00000000, NULL,           NULL,                      0x0000000B, NULL,               0, 0},
    {0x00000006, 0x0000003E, 0x00000000, 0x00000000, 0x00000000, 0x00000000, reload_seq,     &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000003F, 0x00000000, 0x00040000, 0x00000000, 0x00018000, land_reset,     &cas_action_camera_mode,   0x00000000, NULL,               0, 0},
    {0x0000002E, 0x00000040, 0x00000000, 0x00000000, 0x00000000, 0x00000000, use_seq1,       NULL,                      0x00000000, NULL,               0, 0},
    {0x00000022, 0x00000041, 0x00000000, 0x00000000, 0x00000002, 0x0000000C, pickup_seq1,    &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000042, 0x00000000, 0x00000000, 0x00000000, 0x10000000, NULL,           &cas_action_target_none,   0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000043, 0x00000000, 0x02000000, 0x02000000, 0x00000000, NULL,           NULL,                      0x0000001E, NULL,               0, 0},
    {0x00000000, 0x00000044, 0x00000000, 0x00000000, 0x00000000, 0x02000000, NULL,           NULL,                      0x0000001E, NULL,               0, 0},
    {0x00000122, 0x00000045, 0x00000000, 0x00000000, 0x00010000, 0x00000000, hang_drop,      &cas_action_camera_mode,   0x00000000, NULL,               0, 0},
    {0x00000106, 0x00000046, 0x00000000, 0x01002400, 0x00000020, 0x00000000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000002, 0x00000047, 0x00000000, 0x20000000, 0x00000000, 0x00000000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000048, 0x00000000, 0x20000000, 0x00000000, 0x00000000, run_transition, &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00000002, 0x00000049, 0x00000000, 0x00000000, 0x00000000, 0x00000000, step_left,      NULL,                      0x00000000, NULL,               0, 0},
    {0x00000002, 0x0000004A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, step_right,     NULL,                      0x00000000, NULL,               0, 0},
    {0x00000002, 0x0000004B, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000004C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, alert_seq,      &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000004D, 0x00000000, 0x00000000, 0x00000000, 0x00000000, burn_death,     &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000004, 0x0000004E, 0x00000000, 0x00002000, 0x00000000, 0x00000000, kneel_seq,      &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00000006, 0x0000004F, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,           &cas_action_reload,        0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000050, 0x00000000, 0x00000000, 0x00000000, 0x00000000, burn_seq,       NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000051, 0x00000000, 0x00000800, 0x00000800, 0x00000000, shock_seq,      NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000052, 0x00000000, 0x00000040, 0x00000000, 0x00000800, shock_death,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000053, 0x00000000, 0x00000040, 0x00000000, 0x00000800, shock_release,  NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000054, 0x00000000, 0x00000000, 0x00000800, 0x00000000, use_seq0,       NULL,                      0x00000014, NULL,               0, 0},
    {0x00000006, 0x00000055, 0x00000000, 0x00000000, 0x00000000, 0x00000000, reload_special, &cas_action_npc_done,      0x00000000, NULL,               0, 0},
    {0x00008026, 0x00000056, 0x00000000, 0x00000000, 0x00000000, 0x00000000, surrender_seq,  NULL,                      0x00000000, NULL,               0, 0},
    {0x00008020, 0x00000057, 0x00000000, 0x00000000, 0x00000000, 0x00000000, flee_seq,       NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000058, 0x00000000, 0x00000000, 0x20000000, 0x00000000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000059, 0x00000000, 0x00000000, 0x00000000, 0x00000000, blast_death,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x0000005A, 0x00000000, 0x00000000, 0x40000000, 0x00000000, NULL,           NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x0000005B, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,           NULL,                      0x00000000, cas_profile_bounds, 0, 0},
    {0x0000002E, 0x0000005C, 0x00000000, 0x00000000, 0x00000002, 0x0000000C, radio_seq0,     NULL,                      0x0000002B, NULL,               0, 0},
    {0x00010020, 0x0000005D, 0x00000000, 0x00000000, 0x00000002, 0x0000000C, radio_finish,   NULL,                      0x00000000, NULL,               0, 0},
    {0x000000A4, 0x0000005E, 0x00000000, 0x00000200, 0x00000000, 0x00000000, climbdown_seq1, &cas_action_camera_mode,   0x00000000, NULL,               0, 0},
    {0x00000206, 0x0000005F, 0x00000000, 0x01003C00, 0x00000000, 0x00000000, NULL,           NULL,                      0x00000028, NULL,               0, 0},
    {0x00000000, 0x00000060, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death11_seq,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000061, 0x00000000, 0x00000000, 0x00000040, 0x00000000, blast_death,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000062, 0x00000000, 0x00000000, 0x80000002, 0x0000000C, radio_seq1,     NULL,                      0x0000002B, NULL,               0, 0},
    {0x00010020, 0x00000063, 0x00000000, 0x00000000, 0x00000002, 0x8000000C, radio_reset,    NULL,                      0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000064, 0x00000000, 0x00000000, 0x00000000, 0x00000000, reload_reset,   &cas_action_reload,        0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000065, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death1a_seq,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000066, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death1c_seq,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000067, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death6a_seq,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000068, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death6c_seq,    &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000069, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death12a_seq,   &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000069, 0x00000000, 0x00000000, 0x00040000, 0x00000000, death11c_seq,   &cas_action_death,         0x00000020, NULL,               0, 0},
    {0x00002012, 0x0000006B, 0x00000000, 0x01008000, 0x00008000, 0x00800000, fall_mode,      NULL,                      0x00000000, NULL,               0, 0},
};

static const CAS_SEQUENCE boss_idle[] = {
    {3,  0, {2, 0}, {255, 255, 151}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE boss_walk[] = {
    {3,  0, {2, 0}, {255, 255, 156}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE boss_death[] = {
    {3,  0, {0, 0}, {255, 255, 150}, {0, 0, 0}, 255, {6, 49}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},  0, NULL, 0},
};

static const CAS_SEQUENCE boss_hit[] = {
    {3,  0, {0, 0}, {255, 255, 153}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0}, 0, NULL, 0},
};

static const CAS_SEQUENCE boss_fall[] = {
    {3,  1, {0, 0}, {255, 255, 145}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {3,  2, {0, 0}, {255, 255, 145}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {3,  3, {0, 0}, {255, 255, 145}, {0, 0, 0}, 255, {10, 35}, 0, NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0, NULL, 0},
};

static const CAS_SEQUENCE boss_land[] = {
    {35, 1, {0, 0}, {255, 255, 146}, {0, 0, 0}, 255, {12, 43}, 33, NULL, 0},
    {35, 2, {0, 0}, {255, 255, 146}, {0, 0, 0}, 255, {12, 43}, 33, NULL, 0},
    {35, 3, {0, 0}, {255, 255, 98},  {0, 0, 0}, 255, {12, 43}, 33, NULL, 0},
    {43, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {1, 3},   0,  NULL, 0},
    {-1, 0, {0, 0}, {255, 255, 255}, {0, 0, 0}, 255, {0, 0},   0,  NULL, 0},
};

CAS_PROFILE cas_boss_profiles[CAS_PROFILE_COUNT] = {
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000002, 0x00000001, 0x00000000, 0x00000000, 0x00000100, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000316, 0x00000004, 0x00000000, 0x000C0280, 0x00000000, 0x00000000, NULL,       &cas_action_move,   0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000005, 0x00000000, 0x00083400, 0x00000002, 0x0000000C, boss_idle,  NULL,               0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000006, 0x00000000, 0x00083400, 0x00000004, 0x0000000A, boss_walk,  NULL,               0x00000000, NULL,               0, 0},
    {0x00000006, 0x00000007, 0x00000000, 0x00001400, 0x00000008, 0x00000006, boss_walk,  NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000009, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000000A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000000B, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000000C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000000D, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000000E, 0x00000000, 0x00040000, 0x00000000, 0x00000000, boss_hit,   &cas_action_damage, 0x0000000D, NULL,               0, 0},
    {0x00000000, 0x0000000F, 0x00000000, 0x00000000, 0x00040000, 0x00000000, boss_death, &cas_action_death,  0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000010, 0x00000000, 0x00000000, 0x00040000, 0x00000000, boss_death, &cas_action_death,  0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000011, 0x00000000, 0x00000000, 0x00040000, 0x00000000, boss_death, &cas_action_death,  0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000012, 0x00000000, 0x00000000, 0x00040000, 0x00000000, boss_death, &cas_action_death,  0x00000020, NULL,               0, 0},
    {0x00000000, 0x00000013, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000006, 0x00000015, 0x00000000, 0x01002400, 0x00000000, 0x00080000, NULL,       NULL,               0x00000007, NULL,               0, 0},
    {0x00000006, 0x00000016, 0x00000000, 0x01002400, 0x00000000, 0x00080000, NULL,       NULL,               0x00000008, NULL,               0, 0},
    {0x00000000, 0x00000017, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000019, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000001B, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000001C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000001D, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000001E, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000001F, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000020, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000021, 0x00000000, 0x00040000, 0x00000000, 0x00018000, boss_land,  NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000022, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000024, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000025, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000026, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000027, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000028, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000029, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000002A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000002B, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000002C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000002D, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000002E, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000002F, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000030, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000031, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00002012, 0x00000033, 0x00000000, 0x01008000, 0x00008000, 0x00800000, boss_fall,  NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000034, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000035, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000036, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000037, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000038, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000039, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000003A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000003B, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000003C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000003D, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000003E, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000003F, 0x00000000, 0x00040000, 0x00000000, 0x00018000, boss_land,  NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000040, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000041, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000042, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000043, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000044, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000045, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000046, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000047, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000048, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000049, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000004A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000004B, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000004C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000004D, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000004E, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x0000004F, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000050, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000051, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000052, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000053, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000054, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, cas_profile_bounds, 0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, NULL,       NULL,               0x00000000, NULL,               0, 0},
};
