#ifndef TIMER_H
#define TIMER_H

#include "xport.h"
typedef struct TEXTURE_ANIMATION TEXTURE_ANIMATION;
typedef struct OBJECT_PARAMETERS OBJECT_PARAMETERS;
typedef struct GAME_OBJECT GAME_OBJECT;
typedef struct PLAYER_ACTION PLAYER_ACTION;
typedef struct ANIMATION ANIMATION;
typedef struct PERSISTENT_EXPLOSION PERSISTENT_EXPLOSION;
typedef struct XA_SEQUENCE XA_SEQUENCE;
typedef struct LETTERBOX_COMPLETION LETTERBOX_COMPLETION;
typedef struct OBJECT_SOUND_QUEUE OBJECT_SOUND_QUEUE;
typedef struct LEVEL_ZOOM_POINT LEVEL_ZOOM_POINT;
typedef struct SCENE_COMPLETION SCENE_COMPLETION;

typedef enum
{
    TIMER_CALLBACK_UINT32_VOID,
    TIMER_CALLBACK_UINT32_RESULT,
    TIMER_CALLBACK_TEXTURE,
    TIMER_CALLBACK_VOID,
    TIMER_CALLBACK_UINT32,
    TIMER_CALLBACK_SINT32,
    TIMER_CALLBACK_GAME_OBJECT,
    TIMER_CALLBACK_PLAYER_ACTION,
    TIMER_CALLBACK_ANIMATION,
    TIMER_CALLBACK_GAME_OBJECT_UINT32,
    TIMER_CALLBACK_GAME_OBJECT_VOID,
    TIMER_CALLBACK_GAME_OBJECT_INTPTR,
    TIMER_CALLBACK_SINT32_UINT32,
    TIMER_CALLBACK_UINT32_SINT32,
    TIMER_CALLBACK_EXPLOSION,
    TIMER_CALLBACK_XA_SEQUENCE_VOID,
    TIMER_CALLBACK_XA_SEQUENCE_UINTPTR,
    TIMER_CALLBACK_LETTERBOX,
    TIMER_CALLBACK_OBJECT_SOUND,
    TIMER_CALLBACK_GAME_OBJECT_UINTPTR,
    TIMER_CALLBACK_LEVEL_ZOOM,
    TIMER_CALLBACK_ANIMATION_UINTPTR,
    TIMER_CALLBACK_UINT32_PARAMETERS,
    TIMER_CALLBACK_SCENE_COMPLETION,
    TIMER_CALLBACK_INTPTR
} TIMER_CALLBACK_KIND;

typedef struct
{
    TIMER_CALLBACK_KIND kind;

    union
    {
        void (*uint32_void)(uint32 value);
        uint32 (*uint32_result)(uint32 value);
        OBJECT_PARAMETERS *(*uint32_parameters)(uint32 value);
        TEXTURE_ANIMATION *(*texture)(void);
        void (*void_function)(void);
        uint32 (*uint32_function)(void);
        intptr (*intptr_function)(void);
        sint32 (*sint32_function)(void);
        sint32 (*game_object)(GAME_OBJECT *actor);
        void (*player_action)(PLAYER_ACTION *action);
        sint32 (*animation)(ANIMATION *anim);
        uintptr (*animation_uintptr)(ANIMATION *anim);
        uint32 (*game_object_uint32)(GAME_OBJECT *actor);
        void (*game_object_void)(GAME_OBJECT *actor);
        intptr (*game_object_intptr)(GAME_OBJECT *actor);
        uintptr (*game_object_uintptr)(GAME_OBJECT *actor);
        uint32 (*sint32_uint32)(sint32 value);
        sint32 (*uint32_sint32)(uint32 value);
        void (*explosion)(PERSISTENT_EXPLOSION *state);
        void (*xa_sequence_void)(XA_SEQUENCE *request);
        uintptr (*xa_sequence_uintptr)(XA_SEQUENCE *request);
        intptr (*letterbox)(const LETTERBOX_COMPLETION *completion);
        void (*object_sound)(OBJECT_SOUND_QUEUE *queue);
        sint32 (*level_zoom)(const LEVEL_ZOOM_POINT *point);
        uintptr (*scene_completion)(const SCENE_COMPLETION *completion);
    } function;
} TIMER_CALLBACK;

extern const TIMER_CALLBACK SysSoundSetChaseExciteLevel_timer;
extern const TIMER_CALLBACK save_capture_continue_timer;
extern const TIMER_CALLBACK failure_timer;
extern const TIMER_CALLBACK switch_timer;
extern const TIMER_CALLBACK launch_timer;
extern const TIMER_CALLBACK contact_timer;
extern const TIMER_CALLBACK TextUpdate_timer;
extern const TIMER_CALLBACK iWeaponShootCB_timer;
extern const TIMER_CALLBACK pickup_delayed_sound_timer;
extern const TIMER_CALLBACK LevelRemoveContactMeiXingMsgForAddingObjectiveMsg_timer;
extern const TIMER_CALLBACK iSndExciteShootCB_timer;
extern const TIMER_CALLBACK iSndXACB_timer;
extern const TIMER_CALLBACK LevelPlaySOLMovie_timer;
extern const TIMER_CALLBACK voice_dequeue_timer;
extern const TIMER_CALLBACK mission_defer_objective_notice_timer;
extern const TIMER_CALLBACK scus_942_40_PlayerFailMission_timer;

extern const TIMER_CALLBACK iWeaponGrenadeCB_timer;
extern const TIMER_CALLBACK iJoystickRelTimerCB_timer;

extern const TIMER_CALLBACK EndFlash_timer;

extern const TIMER_CALLBACK scus_942_40_iElectronicStopShockSnd_variant2_timer;

extern const TIMER_CALLBACK persistent_explosion_tick_timer;

extern const TIMER_CALLBACK SndSysCheckXADoneCallback_timer;
extern const TIMER_CALLBACK xa_sequence_play_next_timer;
extern const TIMER_CALLBACK xa_sequence_start_timer;

extern const TIMER_CALLBACK GameCamCheckScriptCamDoneCallback_timer;

void timer_callback_invoke(const TIMER_CALLBACK *callback, uintptr subject);

#include "common.h"

enum
{
    SYSTEM_TIMER_COUNT = 16
};

typedef struct
{
    const TIMER_CALLBACK *callback;
    uint32 remaining;
    uintptr subject;
} SYSTEM_TIMER;

typedef struct
{
    LIST_NODE *head;
    SYSTEM_TIMER timers[SYSTEM_TIMER_COUNT];
} SYSTEM_TIMERS;

extern SYSTEM_TIMERS system_timers;

uint32 SysExeTickQueueInit(void);
uintptr SysExeTickQueueTimer(const TIMER_CALLBACK *callback, sint32 ticks, uintptr subject, uintptr fallback);
void system_timers_update(void);

sint32 GameSysIsTime(sint32 origin, uint32 duration);

enum
{
    DISPLAY_INTERRUPT_COUNT = 12
};

typedef struct
{
    const TIMER_CALLBACK *callback;
    uint32 remaining;
    uintptr subject;
} DISPLAY_INTERRUPT;

typedef struct
{
    LIST_NODE *head;
    DISPLAY_INTERRUPT timers[DISPLAY_INTERRUPT_COUNT];
    uint8 needs_reset;
} DISPLAY_INTERRUPTS;

extern DISPLAY_INTERRUPTS display_interrupts;

intptr EGSDisplayQueueInterrupt(const TIMER_CALLBACK *callback, sint32 ticks, uintptr subject);
void EGSDisplayCheckInterruptQueue(uint8 advance);

#endif
