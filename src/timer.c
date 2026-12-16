#include "game.h"

#include "timer.h"

void timer_callback_invoke(const TIMER_CALLBACK *callback, uintptr subject)
{
    switch (callback->kind)
    {
        case TIMER_CALLBACK_UINT32_VOID:
            callback->function.uint32_void((uint32)subject);
            return;
        case TIMER_CALLBACK_UINT32_RESULT:
            (void)callback->function.uint32_result((uint32)subject);
            return;
        case TIMER_CALLBACK_TEXTURE:
            (void)callback->function.texture();
            return;
        case TIMER_CALLBACK_VOID:
            callback->function.void_function();
            return;
        case TIMER_CALLBACK_INTPTR:
            (void)callback->function.intptr_function();
            return;
        case TIMER_CALLBACK_UINT32:
            (void)callback->function.uint32_function();
            return;
        case TIMER_CALLBACK_SINT32:
            (void)callback->function.sint32_function();
            return;
        case TIMER_CALLBACK_GAME_OBJECT:
            (void)callback->function.game_object((GAME_OBJECT *)subject);
            return;
        case TIMER_CALLBACK_PLAYER_ACTION:
            callback->function.player_action((PLAYER_ACTION *)subject);
            return;
        case TIMER_CALLBACK_ANIMATION:
            (void)callback->function.animation((ANIMATION *)subject);
            return;
        case TIMER_CALLBACK_GAME_OBJECT_UINT32:
            (void)callback->function.game_object_uint32((GAME_OBJECT *)subject);
            return;
        case TIMER_CALLBACK_GAME_OBJECT_VOID:
            callback->function.game_object_void((GAME_OBJECT *)subject);
            return;
        case TIMER_CALLBACK_GAME_OBJECT_INTPTR:
            (void)callback->function.game_object_intptr((GAME_OBJECT *)subject);
            return;
        case TIMER_CALLBACK_SINT32_UINT32:
            (void)callback->function.sint32_uint32((sint32)(uint32)subject);
            return;
        case TIMER_CALLBACK_UINT32_SINT32:
            (void)callback->function.uint32_sint32((uint32)subject);
            return;
        case TIMER_CALLBACK_EXPLOSION:
            callback->function.explosion((PERSISTENT_EXPLOSION *)subject);
            return;
        case TIMER_CALLBACK_XA_SEQUENCE_VOID:
            callback->function.xa_sequence_void((XA_SEQUENCE *)subject);
            return;
        case TIMER_CALLBACK_XA_SEQUENCE_UINTPTR:
            (void)callback->function.xa_sequence_uintptr((XA_SEQUENCE *)subject);
            return;
        case TIMER_CALLBACK_LETTERBOX:
            (void)callback->function.letterbox((const LETTERBOX_COMPLETION *)subject);
            return;
        case TIMER_CALLBACK_OBJECT_SOUND:
            callback->function.object_sound((OBJECT_SOUND_QUEUE *)subject);
            return;
        case TIMER_CALLBACK_GAME_OBJECT_UINTPTR:
            (void)callback->function.game_object_uintptr((GAME_OBJECT *)subject);
            return;
        case TIMER_CALLBACK_LEVEL_ZOOM:
            (void)callback->function.level_zoom((const LEVEL_ZOOM_POINT *)subject);
            return;
        case TIMER_CALLBACK_ANIMATION_UINTPTR:
            (void)callback->function.animation_uintptr((ANIMATION *)subject);
            return;
        case TIMER_CALLBACK_UINT32_PARAMETERS:
            (void)callback->function.uint32_parameters((uint32)subject);
            return;
        case TIMER_CALLBACK_SCENE_COMPLETION:
            (void)callback->function.scene_completion((const SCENE_COMPLETION *)subject);
            return;
        default:
            DEBUG_OUTPUT(fputs("SF: invalid native timer callback kind\n", stderr));
            abort();
    }
}

SYSTEM_TIMERS system_timers;

uint32 SysExeTickQueueInit(void)
{
    uint32 idx;
    FUNCTION_MARKER(0x800167EC, "SCUS_942.40.DEP");
    system_timers.head = NULL;
    for (idx = 0; idx < SYSTEM_TIMER_COUNT; ++idx)
    {
        system_timers.timers[idx].callback = 0;
        system_timers.timers[idx].remaining = 0;
        system_timers.timers[idx].subject = 0;
    }
    return 0;
}

uintptr SysExeTickQueueTimer(const TIMER_CALLBACK *callback, sint32 ticks, uintptr subject, uintptr fallback)
{
    FUNCTION_MARKER(0x80016834, "SCUS_942.40");
    LIST_NODE *node;
    SYSTEM_TIMER *timer = NULL;
    uintptr reply = fallback;
    sint32 idx;
    node = system_timers.head;
    while (node)
    {
        timer = node->value;
        reply = (uintptr)timer->callback;
        if (timer->callback == callback)
        {
            reply = timer->subject;
            if (timer->subject == subject)
            {
                if (ticks)
                    timer->remaining = ticks;
                else
                {
                    reply = EGSListRemove(&system_timers.head, node);
                    timer->callback = 0;
                }
                return reply;
            }
        }
        node = node->next;
    }
    if (!ticks)
        return reply;
    for (idx = 0; idx < SYSTEM_TIMER_COUNT; ++idx)
    {
        timer = &system_timers.timers[idx];
        if (!timer->callback)
            break;
    }
    if (idx == SYSTEM_TIMER_COUNT)
        EGSDebugAssert(1, NULL, diagnostic_file_system, 1967);
    timer->callback = callback;
    timer->remaining = ticks;
    timer->subject = subject;
    return (uintptr)EGSListAdd(&system_timers.head, timer);
}

void system_timers_update(void)
{
    FUNCTION_MARKER(0x80016994, "SCUS_942.40");
    LIST_NODE *node = system_timers.head;
    while (node)
    {
        SYSTEM_TIMER *timer = node->value;
        uint32 remaining = timer->remaining;
        LIST_NODE *next = node->next;
        remaining -= 1;
        timer->remaining = remaining;
        if (!remaining)
        {
            const TIMER_CALLBACK *callback = timer->callback;
            uintptr subject;
            timer->callback = 0;
            EGSListRemove(&system_timers.head, node);
            subject = timer->subject;
            timer_callback_invoke(callback, subject);
        }
        node = next;
    }
}

sint32 GameSysIsTime(sint32 origin, uint32 duration)
{
    FUNCTION_MARKER(0x80016AE0, "SCUS_942.40");
    return scene_update_clock - origin >= duration;
}

DISPLAY_INTERRUPTS display_interrupts = {.needs_reset = 1};

intptr EGSDisplayQueueInterrupt(const TIMER_CALLBACK *callback, sint32 ticks, uintptr subject)
{
    FUNCTION_MARKER(0x800C8A9C, "SCUS_942.40");
    intptr reply;
    LIST_NODE *node;
    DISPLAY_INTERRUPT *timer;
    sint32 idx;
    reply = display_interrupts.needs_reset;
    node = display_interrupts.head;
    if (reply)
    {
        for (idx = DISPLAY_INTERRUPT_COUNT - 1; idx >= 0; --idx)
        {
            display_interrupts.timers[idx].callback = 0;
        }
        reply = -12;
        display_interrupts.needs_reset = 0;
    }
    while (node)
    {
        timer = node->value;
        reply = (intptr)timer->callback;
        if (timer->callback == callback)
        {
            reply = (intptr)timer->subject;
            if (timer->subject == subject)
            {
                if (ticks)
                    timer->remaining = ticks;
                else
                {
                    reply = (sint32)EGSListRemove(&display_interrupts.head, node);
                    timer->callback = 0;
                }
                return reply;
            }
        }
        node = node->next;
    }
    if (!ticks)
        return reply;
    for (idx = 0; idx < DISPLAY_INTERRUPT_COUNT; ++idx)
    {
        timer = &display_interrupts.timers[idx];
        if (!timer->callback)
        {
            timer->callback = callback;
            timer->remaining = ticks;
            timer->subject = subject;
            return (intptr)EGSListAdd(&display_interrupts.head, timer);
        }
    }
    return 0;
}

void EGSDisplayCheckInterruptQueue(uint8 advance)
{
    LIST_NODE *node;
    ANIMATION *scene;
    FUNCTION_MARKER(0x800C8BB0, "SCUS_942.40");
    node = display_interrupts.head;
    scene = view_at(0)->reference;
    while (node)
    {
        DISPLAY_INTERRUPT *timer = node->value;
        LIST_NODE *next = node->next;
        uint32 remaining = 666;
        if (advance || timer->subject == 0xE0C00000)
        {
            remaining = timer->remaining - 1;
            timer->remaining = remaining;
        }
        if (!remaining)
        {
            const TIMER_CALLBACK *callback = timer->callback;
            timer->callback = 0;
            EGSListRemove(&display_interrupts.head, node);
            if (view_at(0)->reference == scene)
                timer_callback_invoke(callback, timer->subject);
        }
        node = next;
    }
}
