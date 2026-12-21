#include "game.h"

#include "system.h"

#include <stdlib.h>
#include <string.h>

#include "render.h"

#include "psx_gpu.h"
#include "voice.h"

static uint32 video_initialized;
static uint32 video_pal;

static PsxVideoTiming game_video;
static uint64 video_last_frame;
static float video_last_phase;
static double video_fraction;
static uint32 video_hblanks;
static uint32 video_field;

static uint32 video_wait_hblank;
static uint32 video_wait_field;
static uint32 video_status;
static uint32 video_bound;
static uint32 video_polling;
static uint8 video_scheduled;

void video_schedule(uint8 enabled)
{
    video_scheduled = enabled != 0;
}

void video_start_clock(void)
{
    VSyncCallback(ServiceCallbacks);
}

/* The caller supplies reviewed display timing and initial field phase */
static sint32 video_bind(const PsxCrtcState *initial, uint32 status)
{
    PsxVideoTiming next;
    if (!initial || video_polling)
        return 0;
    memset(&next, 0, sizeof(next));
    next.crtc = *initial;
    next.irq.lines = (initial->scanline < initial->vertical_start || initial->scanline >= initial->vertical_end) ? 1 : 0;
    if (!psx_video_timing_validate(&next))
        return 0;
    game_video = next;
    video_last_phase = xport_frame_fract(&video_last_frame);
    video_fraction = 0;
    video_hblanks = 0;
    video_status = status;
    video_bound = 1;
    video_field = 0;
    video_wait_hblank = 0;
    video_wait_field = 0;
    if (!psx_vblank_bind_guest(0, 0, NULL, NULL))
    {
        return 0;
    }
    return psx_vblank_bind_host_counter(&video_field);
}

static uint64 video_clock_ticks(void)
{
    uint64 now;
    float phase = xport_frame_fract(&now);
    double elapsed = now >= video_last_frame ? (double)(now - video_last_frame) + phase - video_last_phase : 0.0;
    video_last_frame = now;
    video_last_phase = phase;
    if (elapsed < 0.0)
    {
        elapsed = 0.0;
    }
    video_fraction += elapsed * (33868800.0 * FIELD_RATE_DENOMINATOR / FIELD_RATE_NUMERATOR);
    uint64 ticks = 0;
    while (video_fraction >= 2147483648.0)
    {
        ticks += 2147483648u;
        video_fraction -= 2147483648.0;
    }
    uint32 remainder = (uint32)(sint32)video_fraction;
    video_fraction -= remainder;
    return ticks + remainder;
}

void video_poll(void)
{
    uint64 ticks;
    uint32 present_field = 0;
    if (!video_bound)
    {
        DEBUG_OUTPUT(fprintf(stderr, "Unbound native video timing\n"));
        abort();
    }
    if (video_polling)
        return;
    watchdog_guard();
    video_polling = 1;
    xport_poll();
    ticks = video_clock_ticks();
    while (ticks)
    {
        PsxCrtcStep step;
        uint32 until_vblank, amount;
        if (!psx_crtc_until_vblank(&game_video.crtc, &until_vblank))
            abort();
        amount = ticks < until_vblank ? (uint32)ticks : until_vblank;
        if (!amount || !psx_video_timing_advance(&game_video, amount, &step))
            abort();
        ticks -= amount;
        video_hblanks = video_hblanks + step.hblanks & 0xFFFF;
        if (step.vblanks)
        {
            present_field = 1;
            if (video_status & 0x400000)
                video_status ^= 0x80000000;
            /* Canonical delivery owns audio, pads and the registered native callback
       */
            psx_vblank_signal();
            if (psx_vblank_failed())
                abort();
        }
    }
    if (present_field && !gpu_present())
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Native frame presentation failed\n"));
        abort();
    }
    video_polling = 0;
    voice_poll();
    mdec_poll();
    watchdog_unguard();
}

void video_pause_for_movie(void)
{
    if (video_scheduled)
    {
        gpu_frame_end();
    }
}

void video_resume_after_movie(void)
{
    if (video_scheduled)
    {
        gpu_frame_begin();
    }
    if (video_bound)
    {
        video_last_phase = xport_frame_fract(&video_last_frame);
    }
}

static sint32 video_timing_sample(uint32 *timer1, uint32 *gpu_status)
{
    if (!video_bound || !timer1 || !gpu_status)
        return 0;
    video_poll();
    *timer1 = video_hblanks;
    *gpu_status = video_status;
    return 1;
}

/* Display updates preserve SDK counters and the running field phase */
static sint32 video_configure(uint32 horizontal_start, uint32 horizontal_end, uint32 vertical_start, uint32 vertical_end, uint32 interlace)
{
    PsxVideoTiming next;
    if (!video_bound || video_polling || interlace > 1)
        return 0;
    video_poll();
    next = game_video;
    next.crtc.horizontal_start = horizontal_start;
    next.crtc.horizontal_end = horizontal_end;
    next.crtc.vertical_start = vertical_start;
    next.crtc.vertical_end = vertical_end;
    next.irq.lines = (next.crtc.scanline < vertical_start || next.crtc.scanline >= vertical_end) ? 1 : 0;
    if (!psx_video_timing_validate(&next))
        return 0;
    game_video = next;
    video_status = video_status & ~0x400000 | interlace << 22;
    return 1;
}

static void wait(uint32 target)
{
    video_poll();
    while ((sint32)video_field < (sint32)target)
    {
        xport_poll();
        video_poll();
    }
}

uint32 video_sync(sint32 mode)
{
    uint32 elapsed, saved_status;
    video_poll();
    elapsed = video_hblanks - video_wait_hblank & 0xFFFF;
    if (mode < 0)
        return video_field;
    if (video_scheduled)
    {
        video_wait_field = video_field;
        video_wait_hblank = video_hblanks;
        return elapsed;
    }
    if (mode == 1)
        return elapsed;
    wait(video_wait_field + (mode > 0 ? mode - 1u : 0));
    saved_status = video_status;
    wait(video_field + 1);
    while (saved_status & 0x400000 && !((saved_status ^ video_status) & 0x80000000))
    {
        wait(video_field + 1);
    }
    video_wait_field = video_field;
    video_wait_hblank = video_hblanks;
    return elapsed;
}

void video_update_timing(void)
{
    GpuDisplayTiming display;
    PsxCrtcState profile;
    uint32 pal, interlace;
    if (!gpu_get_display_timing(&display))
        abort();
    pal = display.mode >> 3 & 1;
    interlace = display.mode >> 5 & 1;
    if (!video_initialized)
    {
        memset(&profile, 0, sizeof(profile));
        profile.pal = pal;
        profile.horizontal_total = pal ? 3406 : 3413;
        profile.vertical_total = pal ? 314 : 263;
        profile.horizontal_start = display.horizontal_start;
        profile.horizontal_end = display.horizontal_end;
        profile.vertical_start = display.vertical_start;
        profile.vertical_end = display.vertical_end;
        // timer1 consumes hblank; no dot-clock consumer is bound
        profile.dot_divider = 1;
        psx_vblank_bind(NULL, NULL, 0);
        VSyncCallback(NULL);
        if (!video_bind(&profile, interlace << 22))
            abort();
        video_pal = pal;
        video_initialized = 1;
    }
    else
    {
        if (pal != video_pal)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: native video standard change requires clock reconfiguration\n"));
            abort();
        }
        if (!video_configure(display.horizontal_start, display.horizontal_end, display.vertical_start, display.vertical_end, interlace))
            abort();
    }
}

void system_init(void)
{
    PsxCrtcState profile;
    uint32 pal, channel;
    if (psx_callback_driver.initialized)
        return;
    psx_native_bus_bind();
    ResetCallbackPSX();
    psx_root_counter_bind(0, 0);
    psx_native_irq_spu_bus_bind();
    for (channel = 0; channel < 7; ++channel)
    {
        DMACallback(channel, NULL);
    }
    pal = GetVideoMode();
    if (pal > 1)
        abort();
    memset(&profile, 0, sizeof(profile));
    profile.pal = pal;
    profile.horizontal_total = pal ? 3406 : 3413;
    profile.vertical_total = pal ? 314 : 263;
    profile.horizontal_start = 0x260;
    profile.horizontal_end = 0xC60;
    profile.vertical_start = 0x10;
    profile.vertical_end = 0xFF;
    profile.dot_divider = 1;
    psx_vblank_bind(NULL, NULL, 0);
    VSyncCallback(NULL);
    if (!video_bind(&profile, 0))
        abort();
    video_pal = pal;
    video_initialized = 1;
    return;
}

#include <setjmp.h>
#include <stdio.h>

static void safepoint(void);

typedef struct RECOVERY
{
    jmp_buf environment;
    uint32 depth;
    uint32 pending;
} RECOVERY;

static RECOVERY *recovery;
static uint32 guards;

DEVICE_WATCHDOG_STATE device_watchdog;
PROTECTED_WATCHDOG_STATE protected_watchdog;
DEVICE_PERIODIC_STATE device_periodic = {.count_enabled = 1};

static const uint32 free_period = 0xCACACACA;

void watchdog_stop(void)
{
    recovery = NULL;
    guards = 0;
    protected_watchdog = (PROTECTED_WATCHDOG_STATE){0};
    device_periodic = (DEVICE_PERIODIC_STATE){0};
}

void watchdog_protect(PROTECTED_CALLBACK target, PROTECTED_CANCELLATION cancellation)
{
    FUNCTION_MARKER(0x800C77F4, "SCUS_942.40");
    RECOVERY context;
    uint32 tick;
    context.depth = guards;
    context.pending = 0;
    tick = device_watchdog.tick;
    recovery = &context;
    protected_watchdog.started_at = tick;
    protected_watchdog.cancellation = cancellation;
    if (setjmp(context.environment))
        return;
    target();
    safepoint();
    recovery = NULL;
    protected_watchdog.started_at = 0;
}

static void request(RECOVERY *context)
{
    if (!context || context != recovery)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: cancellation without the captured protected continuation\n"));
        abort();
    }
    context->pending = 1;
}

static void cancel(void)
{
    RECOVERY *context;
    FUNCTION_MARKER(0x800C78C8, "SCUS_942.40");
    context = recovery;
    if (!context || guards != context->depth)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: protected continuation reached before native callback cleanup\n"));
        abort();
    }
    recovery = NULL;
    protected_watchdog.started_at = 0;
    protected_watchdog.cancellation_issued = 0;
    protected_watchdog.backoff = 60;
    longjmp(context->environment, 1);
}

static void safepoint(void)
{
    if (recovery && recovery->pending && guards == recovery->depth)
        cancel();
}

void watchdog_guard(void)
{
    if (guards == (uint32)-1)
        abort();
    ++guards;
}

void watchdog_unguard(void)
{
    if (!guards)
        abort();
    --guards;
    safepoint();
}

sint32 EGSDeviceUnhang(void)
{
    FUNCTION_MARKER(0x800D86C4, "SCUS_942.40");
    uint32 tick = device_watchdog.tick;
    device_watchdog.reset_flag = 0;
    device_watchdog.reset_words[0] = 0;
    device_watchdog.reset_words[1] = 0;
    device_watchdog.hang_address = 0;
    device_watchdog.sort_tick = tick;
    return tick;
}

static PERIODIC_TIMER *FindFreeCallback(void)
{
    FUNCTION_MARKER(0x800D7614, "SCUS_942.40");
    if (!device_periodic.pool_initialized)
    {
        device_periodic.pool_initialized = 1;
        for (sint32 idx = DEVICE_PERIODIC_COUNT - 1; idx >= 0; --idx)
        {
            device_periodic.timers[idx].period = free_period;
        }
    }
    for (uint32 idx = 0; idx < DEVICE_PERIODIC_COUNT; ++idx)
    {
        PERIODIC_TIMER *timer = &device_periodic.timers[idx];
        if (timer->period == free_period)
        {
            timer->period = 0;
            return timer;
        }
    }
    return NULL;
}

sint32 EGSDeviceCounterSetPeriodicCallback(DEVICE_PERIODIC_CALLBACK callback, uint32 period, PERIODIC_TIMER **out)
{
    FUNCTION_MARKER(0x800D8930, "SCUS_942.40");
    uint8 prev_lock = device_periodic.locked;
    if (!callback || !period)
        return 1;
    device_periodic.locked = 1;
    PERIODIC_TIMER *timer = FindFreeCallback();
    if (!timer)
    {
        device_periodic.locked = prev_lock;
        return 3;
    }
    PERIODIC_TIMER *head = device_periodic.head;
    timer->callback = callback;
    timer->period = period;
    timer->remaining = period;
    device_periodic.head = timer;
    timer->next = head;
    *out = timer;
    device_periodic.locked = prev_lock;
    return 0;
}

sint32 EGSDeviceCounterUnsetPeriodicCallback(PERIODIC_TIMER *timer)
{
    FUNCTION_MARKER(0x800D89D8, "SCUS_942.40");
    if (!timer)
        return 1;
    PERIODIC_TIMER *cur = device_periodic.head;
    uint8 prev_lock = device_periodic.locked;
    device_periodic.locked = 1;
    PERIODIC_TIMER *prev = NULL;
    while (cur && cur != timer)
    {
        prev = cur;
        cur = cur->next;
    }
    if (!cur)
    {
        device_periodic.locked = prev_lock;
        return 1;
    }
    PERIODIC_TIMER *next = cur->next;
    if (prev)
        prev->next = next;
    else
        device_periodic.head = next;
    cur->period = free_period;
    device_periodic.locked = prev_lock;
    return 0;
}

void ServiceCallbacks(void)
{
    uint32 tick, start;
    DEVICE_PERIODIC_CALLBACK callback;
    PERIODIC_TIMER *timer, *next;
    RECOVERY *context;
    PROTECTED_CANCELLATION cancellation;
    FUNCTION_MARKER(0x800D87E0, "SCUS_942.40");
    tick = device_watchdog.tick;
    start = protected_watchdog.started_at;
    ++tick;
    device_watchdog.tick = tick;
    if (start && !protected_watchdog.cancellation_issued && start + 1 < tick)
    {
        cancellation = protected_watchdog.cancellation;
        if (cancellation)
            cancellation();
        context = recovery;
        protected_watchdog.cancellation_issued = 1;
        request(context);
    }
    if (device_periodic.count_enabled == 1)
    {
        device_periodic.ticks += 1;
    }
    timer = device_periodic.head;
    if (timer)
    {
        if (device_periodic.locked != 1)
        {
            device_periodic.locked = 1;
            do
            {
                next = timer->next;
                if (timer->remaining == 1)
                {
                    callback = timer->callback;
                    timer->remaining = timer->period;
                    callback();
                }
                else
                {
                    timer->remaining -= 1;
                }
                timer = next;
            } while (timer);
            device_periodic.locked = 0;
        }
    }
    return;
}

#include "../../xport/src/psx_press.h"

static uint32 pumping;

void mdec_poll(void)
{
    if (pumping)
        return;
    watchdog_guard();
    pumping = 1;
    mdec_psyq_pump(0);
    pumping = 0;
    watchdog_unguard();
}
