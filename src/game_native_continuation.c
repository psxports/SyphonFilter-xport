#include "batch.h"
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct SF_NATIVE_CONTINUATION
{
    jmp_buf environment;
    uint32 guard_depth;
    uint32 pending;
} SF_NATIVE_CONTINUATION;

static SF_NATIVE_CONTINUATION *sf_protected_active;
static uint32 sf_continuation_guards;

uint32 sf_protected_call_native(uint32 target, sint32 mode, uint32 cancellation, uint32 argument)
{
    SF_NATIVE_CONTINUATION frame;
    uint32 tick, result;
    frame.guard_depth = sf_continuation_guards;
    frame.pending = 0;
    tick = r_u32(0x80116598);
    sf_protected_active = &frame;
    w_u32(0x801165A8, tick);
    w_u8(0x801165BC, (uint8)mode);
    w_u32(0x801165B4, cancellation);
    if (setjmp(frame.environment))
        return 0;
    result = sf_protected_target_native(target, argument, mode, cancellation, argument);
    sf_native_continuation_safepoint();
    sf_protected_active = NULL;
    w_u32(0x801165AC, 0);
    w_u32(0x801165B0, 0);
    w_u32(0x801165A8, 0);
    return result;
}

void sf_native_protected_callback(uint32 target, uint8 mode, uint32 cancellation, uint32 argument)
{
    sf_protected_call_native(target, mode, cancellation, argument);
}

struct SF_NATIVE_CONTINUATION *sf_native_continuation_current(void)
{
    return sf_protected_active;
}

void sf_native_cancel_selected(struct SF_NATIVE_CONTINUATION *frame)
{
    if (!frame || frame != sf_protected_active)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: cancellation without the captured protected continuation\n"));
        abort();
    }
    frame->pending = 1;
}

void sf_native_cancel_request(void)
{
    sf_native_cancel_selected(sf_native_continuation_current());
}

void sub_800C78C8(void)
{
    SF_NATIVE_CONTINUATION *frame;
    FUNCTION_MARKER(0x800C78C8, "SCUS_942.40");
    frame = sf_protected_active;
    if (!frame || sf_continuation_guards != frame->guard_depth)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: protected continuation reached before native callback cleanup\n"));
        abort();
    }
    sf_protected_active = NULL;
    w_u32(0x801165AC, 0);
    w_u32(0x801165B0, 0);
    w_u32(0x801165A8, 0);
    w_u8(0x801165BA, 0);
    w_u8(0x801165BB, 60);
    longjmp(frame->environment, 1);
}

void sf_native_continuation_safepoint(void)
{
    if (sf_protected_active && sf_protected_active->pending && sf_continuation_guards == sf_protected_active->guard_depth)
        sub_800C78C8();
}

void sf_native_continuation_enter(void)
{
    if (sf_continuation_guards == (uint32)-1)
        abort();
    ++sf_continuation_guards;
}

void sf_native_continuation_leave(void)
{
    if (!sf_continuation_guards)
        abort();
    --sf_continuation_guards;
    sf_native_continuation_safepoint();
}
