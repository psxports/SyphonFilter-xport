#include "events.h"
#include "runtime.h"
#include "game.h"
#include "npc.h"
#include "subway3.h"
#include "object.h"
#include "subway.h"
#include "baseext.h"
#include "park2.h"
#include "whouse.h"
#include "init.h"
#include "mission.h"
#include "level.h"
#include "text.h"
#include "render.h"
#include "camera.h"
#include "animation.h"
#include "actor.h"
#include "stream.h"
#include "player.h"

static uint32 pass_mode(uint32 mode);

EVENT_QUEUE events_pending;
EVENT_QUEUE events_active;

typedef enum
{
    CLASS_EVENT_MISSING,
    CLASS_EVENT_EFFECT,
    CLASS_EVENT_UNSIGNED,
    CLASS_EVENT_SIGNED,
    CLASS_EVENT_CAMERA,
    CLASS_EVENT_EMPTY,
    CLASS_EVENT_INTPTR
} CLASS_EVENT_KIND;

typedef struct
{
    CLASS_EVENT_KIND kind;

    union
    {
        void (*effect)(const LOCAL_EVENT *, OBJECT_SNAPSHOT *);
        uint32 (*unsigned_call)(const LOCAL_EVENT *, OBJECT_SNAPSHOT *);
        intptr (*intptr_call)(const LOCAL_EVENT *, OBJECT_SNAPSHOT *);
        sint32 (*signed_call)(const LOCAL_EVENT *, OBJECT_SNAPSHOT *);
    } call;
} CLASS_EVENT_HANDLER;

enum
{
    CLASS_EVENT_COUNT = 128
};

/* default class bindings from MAIN 801028a4..80102aa3 */
static const CLASS_EVENT_HANDLER class_handlers[CLASS_EVENT_COUNT] = {
    [0] = {CLASS_EVENT_EFFECT,   {.effect = PLAYERObjDispatch}            },
    [1] = {CLASS_EVENT_SIGNED,   {.signed_call = NPCObjDispatch}          },
    [2] = {CLASS_EVENT_SIGNED,   {.signed_call = NPCObjDispatch}          },
    [3] = {CLASS_EVENT_INTPTR,   {.intptr_call = CHOPPERObjDispatch}      },
    [4] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = COMPUTERObjDispatch}   },
    [5] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = COMPUTERObjDispatch}   },
    [6] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [7] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [8] = {CLASS_EVENT_CAMERA,   {0}                                      },
    [9] = {CLASS_EVENT_CAMERA,   {0}                                      },
    [10] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [11] = {CLASS_EVENT_INTPTR,   {.intptr_call = ELEVATORObjDispatch}     },
    [12] = {CLASS_EVENT_INTPTR,   {.intptr_call = ELEVATORObjDispatch}     },
    [13] = {CLASS_EVENT_INTPTR,   {.intptr_call = ELEVATORObjDispatch}     },
    [14] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [15] = {CLASS_EVENT_INTPTR,   {.intptr_call = FALLINGObjDispatch}      },
    [16] = {CLASS_EVENT_EFFECT,   {.effect = FIREObjDispatch}              },
    [17] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = GENObjDispatch}        },
    [18] = {CLASS_EVENT_EFFECT,   {.effect = LASERObjDispatch}             },
    [19] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [20] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [21] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [22] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = SPOTLIGHTObjDispatch}  },
    [23] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = whouse_platform_event} },
    [24] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [25] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = GENObjDispatch}        },
    [26] = {CLASS_EVENT_EFFECT,   {.effect = INTERACTObjDispatch}          },
    [27] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [28] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [29] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [30] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = TRAINObjDispatch}      },
    [31] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = subway3_train_dispatch}},
    [32] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [33] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [34] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [35] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [36] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [37] = {CLASS_EVENT_EFFECT,   {.effect = FIREObjDispatch}              },
    [39] = {CLASS_EVENT_EFFECT,   {.effect = FIREObjDispatch}              },
    [40] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [41] = {CLASS_EVENT_EMPTY,    {0}                                      },
    [42] = {CLASS_EVENT_SIGNED,   {.signed_call = NPCGenDispatch}          },
    [44] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [45] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [46] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = BOMBObjDispatch}       },
    [47] = {CLASS_EVENT_EFFECT,   {.effect = EFFECTS2ObjDispatch}          },
    [48] = {CLASS_EVENT_EFFECT,   {.effect = FIREObjDispatch}              },
    [49] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [51] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [52] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [53] = {CLASS_EVENT_SIGNED,   {.signed_call = NPCObjDispatch}          },
    [54] = {CLASS_EVENT_EFFECT,   {.effect = EFFECTSObjDispatch}           },
    [55] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [56] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [57] = {CLASS_EVENT_EFFECT,   {.effect = EFFECTS2ObjDispatch}          },
    [58] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [59] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [60] = {CLASS_EVENT_EFFECT,   {.effect = BOSSObjDispatch}              },
    [61] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [62] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [63] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = ROTATINGObjDispatch}   },
    [64] = {CLASS_EVENT_INTPTR,   {.intptr_call = ELEVATORObjDispatch}     },
    [65] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [66] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [67] = {CLASS_EVENT_INTPTR,   {.intptr_call = museum_object_event}     },
    [69] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [70] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [71] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [72] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [73] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [74] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [75] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [76] = {CLASS_EVENT_SIGNED,   {.signed_call = NPCObjDispatch}          },
    [77] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [78] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = GENObjDispatch}        },
    [79] = {CLASS_EVENT_INTPTR,   {.intptr_call = PICKUPObjDispatch}       },
    [80] = {CLASS_EVENT_INTPTR,   {.intptr_call = PICKUPObjDispatch}       },
    [81] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [82] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [83] = {CLASS_EVENT_EFFECT,   {.effect = EFFECTSObjDispatch}           },
    [84] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [85] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [86] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [87] = {CLASS_EVENT_EFFECT,   {.effect = INTERACTObjDispatch}          },
    [88] = {CLASS_EVENT_EFFECT,   {.effect = INTERACTObjDispatch}          },
    [89] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = BOMBObjDispatch}       },
    [90] = {CLASS_EVENT_EFFECT,   {.effect = FIREObjDispatch}              },
    [91] = {CLASS_EVENT_EFFECT,   {.effect = EFFECTS2ObjDispatch}          },
    [92] = {CLASS_EVENT_SIGNED,   {.signed_call = NPCObjDispatch}          },
    [93] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [94] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [95] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [96] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [97] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [98] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [99] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = AUTOPICKUPObjDispatch} },
    [100] = {CLASS_EVENT_EFFECT,   {.effect = INTERACTObjDispatch}          },
    [101] = {CLASS_EVENT_SIGNED,   {.signed_call = NPCObjDispatch}          },
    [102] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [103] = {CLASS_EVENT_EFFECT,   {.effect = TGTObjDispatch}               },
    [104] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [105] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [106] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [107] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [108] = {CLASS_EVENT_EFFECT,   {.effect = INTERACTObjDispatch}          },
    [109] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [110] = {CLASS_EVENT_INTPTR,   {.intptr_call = ALERTLIGHTObjDispatch}   },
    [111] = {CLASS_EVENT_EFFECT,   {.effect = LIGHTObjDispatch}             },
    [112] = {CLASS_EVENT_EFFECT,   {.effect = GLASSObjDispatch}             },
    [113] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [114] = {CLASS_EVENT_UNSIGNED, {.unsigned_call = TGTMUSEUM2ObjDispatch} },
    [115] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [116] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [117] = {CLASS_EVENT_EFFECT,   {.effect = EFFECTSObjDispatch}           },
    [118] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [119] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
    [120] = {CLASS_EVENT_INTPTR,   {.intptr_call = ELEVATORObjDispatch}     },
    [121] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [122] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [123] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [124] = {CLASS_EVENT_INTPTR,   {.intptr_call = SWITCHObjDispatch}       },
    [125] = {CLASS_EVENT_EFFECT,   {.effect = baseext_object_event}         },
    [126] = {CLASS_EVENT_EFFECT,   {.effect = DOORObjDispatch}              },
    [127] = {CLASS_EVENT_EFFECT,   {.effect = SPECIALObjDispatch}           },
};

static void dispatch_class(sint32 class_id, const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    /* sf-class-event-table-domain repair */
    if (class_id < 0 || class_id >= CLASS_EVENT_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: class event selector %d outside catalogue\n", class_id));
        abort();
    }
    const CLASS_EVENT_HANDLER *handler = &class_handlers[class_id];
    switch (handler->kind)
    {
        case CLASS_EVENT_EFFECT:
            handler->call.effect(event, snapshot);
            return;
        case CLASS_EVENT_UNSIGNED:
            handler->call.unsigned_call(event, snapshot);
            return;
        case CLASS_EVENT_INTPTR:
            handler->call.intptr_call(event, snapshot);
            return;
        case CLASS_EVENT_SIGNED:
            handler->call.signed_call(event, snapshot);
            return;
        case CLASS_EVENT_CAMERA:
            CAMERAObjDispatch(event);
            return;
        case CLASS_EVENT_EMPTY:
            pass_mode(event->mode);
            return;
        default:
            return;
    }
}

static void sort(EVENT_QUEUE *src, EVENT_QUEUE *dst)
{
    uint32 sorted_count = 0, priority, idx;
    LOCAL_EVENT *event, *sorted;
    sint32 count;
    FUNCTION_MARKER(0x800156DC, "SCUS_942.40");
    count = src->count;
    if (count)
    {
        for (priority = 0; priority < 5; ++priority)
        {
            event = src->events;
            sorted = dst->events + sorted_count;
            for (idx = 0; (sint32)idx < count; ++idx, ++event)
            {
                if (event->mode != priority)
                    continue;
                if (!event->kind)
                    continue;
                if (game_mode.ending)
                {
                    if (event->kind == 10 || event->kind == 17)
                        continue;
                }
                ++sorted_count;
                *sorted = *event;
                ++sorted;
                event->kind = 0;
            }
        }
    }
    src->count = 0;
    dst->count = sorted_count;
}

static uint32 CopyMsgToSysQueue(const LOCAL_EVENT *event)
{
    FUNCTION_MARKER(0x80014F9C, "SCUS_942.40");
    uint32 count = events_pending.count;
    /* sf-event-copy-append-capacity repair */
    if (count >= EVENT_CAPACITY)
    {
        DEBUG_OUTPUT(fputs("SF: event copy append exceeds queue capacity\n", stderr));
        abort();
    }
    events_pending.events[count] = *event;
    count = events_pending.count + 1;
    events_pending.count = count;
    return count;
}

static uint32 pass_mode(uint32 mode)
{
    FUNCTION_MARKER(0x8002AB2C, "SCUS_942.40");
    return mode;
}

static void ANIMATEDObjDispatch(void)
{
    FUNCTION_MARKER(0x80016CE4, "SCUS_942.40");
}

typedef enum
{
    SYSTEM_HANDLER_MISSING,
    SYSTEM_HANDLER_EMPTY,
    SYSTEM_HANDLER_UNSIGNED,
    SYSTEM_HANDLER_SIGNED,
    SYSTEM_HANDLER_VOID
} SYSTEM_HANDLER_KIND;

typedef struct
{
    SYSTEM_HANDLER_KIND kind;

    union
    {
        uint32 (*unsigned_call)(void);
        sint32 (*signed_call)(void);
        void (*void_call)(void);
    } call;
} SYSTEM_HANDLER;

/* default system catalogue from MAIN 80102af4..80102d1b */
static const SYSTEM_HANDLER system_handlers[SYSTEM_EVENT_COUNT] = {
    [1] = {SYSTEM_HANDLER_SIGNED,   {.signed_call = init_player_state}  },
    [3] = {SYSTEM_HANDLER_EMPTY,    {0}                                 },
    [4] = {SYSTEM_HANDLER_VOID,     {.void_call = input_poll}           },
    [14] = {SYSTEM_HANDLER_UNSIGNED, {.unsigned_call = interface_tick}   },
    [15] = {SYSTEM_HANDLER_UNSIGNED, {.unsigned_call = countdown_update} },
    [16] = {SYSTEM_HANDLER_SIGNED,   {.signed_call = particle_tick}      },
    [17] = {SYSTEM_HANDLER_UNSIGNED, {.unsigned_call = level_stream_tick}},
    [31] = {SYSTEM_HANDLER_UNSIGNED, {.unsigned_call = TextUpdate}       },
    [33] = {SYSTEM_HANDLER_UNSIGNED, {.unsigned_call = GameSysEOL}       }
};

static void dispatch_system(uint32 kind)
{
    /* sf-system-event-table-domain repair */
    if (kind >= SYSTEM_EVENT_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: system event selector %u outside catalogue\n", kind));
        abort();
    }
    const SYSTEM_HANDLER *handler = &system_handlers[kind];
    switch (handler->kind)
    {
        case SYSTEM_HANDLER_UNSIGNED:
            handler->call.unsigned_call();
            return;
        case SYSTEM_HANDLER_SIGNED:
            handler->call.signed_call();
            return;
        case SYSTEM_HANDLER_VOID:
            handler->call.void_call();
            return;
        case SYSTEM_HANDLER_EMPTY:
            ANIMATEDObjDispatch();
            return;
        default:
            DEBUG_OUTPUT(fprintf(stderr, "SF: no native system event handler for kind %u\n", kind));
            abort();
    }
}

static intptr post(uint32 kind, uint32 mode, sint32 subject, sint32 owner, sint32 payload0, sint32 payload1, sint32 payload2, sint32 payload3, OBJECT_SNAPSHOT *snapshot)
{
    LEVEL_DEFINITION_REF definition_ref;
    uint32 event_count, idx;
    sint32 class_id;
    LOCAL_EVENT *queued;
    LEVEL_OBJECT_DESCRIPTOR *owner_obj;
    LOCAL_EVENT event;
    kind &= 255;
    mode &= 255;
    if (!kind)
    {
        return 0;
    }
    event_count = events_pending.count;
    if ((sint32)event_count >= 100)
        return event_count << 3;
    queued = &events_pending.events[event_count];
    /* all admitted default prehook slots are empty */
    if (subject == 65535 && kind - 2 >= SYSTEM_EVENT_COUNT || subject == 65534 && kind >= SYSTEM_EVENT_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: invalid prehook event selector %u\n", kind));
        abort();
    }
    if (mode == 5)
    {
        if (owner == 65535)
        {
            queued->payload[0] = payload0;
            dispatch_system(kind - 2);
            return 0;
        }
        if (owner == 65534)
        {
            dispatch_system(kind);
            return 0;
        }
        if (owner == 65533)
        {
            event.kind = kind;
            event.mode = mode;
            event.subject = subject;
            event.owner = owner;
            event.payload[0] = 0;
            event.payload[1] = 0;
            event.payload[2] = 0;
            event.payload[3] = 0;
            dispatch_system(kind);
            return 0;
        }
        if (owner == 666)
            class_id = 666;
        else
        {
            owner_obj = level_object_at(owner);
            definition_ref = level_definition_ref(owner_obj->definition_index);
            class_id = (sint16)(uint16)level_definition_read_ref(definition_ref).classification;
        }
        event.kind = kind;
        event.mode = mode;
        event.subject = subject;
        event.owner = owner;
        event.payload[0] = payload0;
        event.payload[1] = payload1;
        event.payload[2] = payload2;
        event.payload[3] = payload3;
        dispatch_class(class_id, &event, snapshot);
        return 0;
    }
    event_count = events_pending.count;
    for (idx = 0; (sint32)idx < (sint32)event_count; ++idx)
    {
        const LOCAL_EVENT *existing = &events_pending.events[idx];
        if (existing->kind == kind && existing->subject == subject && existing->owner == owner && owner != 65534)
            return (uint32)owner;
    }
    queued->kind = (uint16)kind;
    queued->mode = (uint16)mode;
    queued->subject = subject;
    queued->owner = owner;
    queued->payload[0] = payload0;
    event_count = events_pending.count + 1;
    events_pending.count = event_count;
    return event_count;
}

intptr SysPostMessage(uint32 kind, uint32 mode, sint32 subject, sint32 owner, sint32 payload0, sint32 payload1, sint32 payload2, sint32 payload3)
{
    FUNCTION_MARKER(0x80015364, "SCUS_942.40");
    return post(kind, mode, subject, owner, payload0, payload1, payload2, payload3, NULL);
}

void checkpoint_event(uint32 kind, sint32 actor, OBJECT_SNAPSHOT *snapshot)
{
    post(kind, 5, 65534, actor, 0, 0, 0, 0, snapshot);
}

uint32 SysExecute(void)
{
    LEVEL_DEFINITION_REF definition_ref;
    uint32 reappear_ticks, event_count, idx, owner, definition_index;
    ANIMATION *anim;
    sint32 class_id;
    LOCAL_EVENT *event;
    static const char reappear_message[] = "GABERR";
    FUNCTION_MARKER(0x80014FF8, "SCUS_942.40");
    scene_update_clock += 1;
    FriendlyPreparePlayerAndCameraFaceListsBeforeUse(1);
    GameCameraUpdateLeadAndWatchOffsets();
    CameraUpdateAfterDisplay();
    SysPostMessage(4, 5, 65534, 65534, 0, 0, 0, 0);
    MovementUpdateAfterDisplay();
    GameSysProcessMoveRequests();
    GameSysClearMoveRequests();
    FriendlyRevertPlayerAndCameraFaceListsAfterUse();
    CASProcess();
    if (game_mode.cur == 0 || game_mode.cur == 5)
    {
        reappear_ticks = stream_diagnostics.player_reappear_ticks;
        if (reappear_ticks != 0)
        {
            stream_diagnostics.player_reappear_ticks = reappear_ticks + 1;
            if ((sint32)reappear_ticks < 61)
            {
                memcpy(stream_diagnostics.message, reappear_message, sizeof(reappear_message));
            }
            else
                stream_diagnostics.player_reappear_ticks = 0;
        }
        anim = player_actor->animation;
        if (anim != 0 && anim->scene_node == NULL && player_aim.mode == 0)
        {
            EGSDisplayAddAnim(view_at(0), anim);
            stream_diagnostics.player_reappear_ticks = 1;
        }
        system_timers_update();
        sort(&events_pending, &events_active);
        event_count = events_active.count;
        for (idx = 0; (sint32)idx < (sint32)event_count; ++idx)
        {
            event = &events_active.events[idx];
            owner = event->owner;
            if (events_active.count == 0)
                break;
            if (owner == 65535)
            {
                dispatch_system(event->kind - 2);
            }
            else if (owner - 65533 < 2)
            {
                dispatch_system(event->kind);
            }
            else
            {
                if (owner == 666)
                    class_id = 666;
                else
                {
                    definition_index = level_object_at(owner)->definition_index;
                    definition_ref = level_definition_ref(definition_index);
                    class_id = (sint16)(uint16)level_definition_read_ref(definition_ref).classification;
                }
                dispatch_class(class_id, event, NULL);
            }
        }
        demo_blink();
    }
    MovementUpdateBeforeDisplay();
    ShadowProcess();
    return CameraUpdateBeforeDisplay();
}
