#ifndef SYSTEM_H
#define SYSTEM_H

#include "xport.h"

enum
{
    DEVICE_PERIODIC_COUNT = 5
};

typedef void (*DEVICE_PERIODIC_CALLBACK)(void);

typedef struct PERIODIC_TIMER
{
    DEVICE_PERIODIC_CALLBACK callback;
    uint32 period;
    uint32 remaining;
    struct PERIODIC_TIMER *next;
} PERIODIC_TIMER;

typedef struct
{
    uint32 ticks;
    PERIODIC_TIMER *head;
    uint8 locked;
    uint8 count_enabled;
    uint8 pool_initialized;
    PERIODIC_TIMER timers[DEVICE_PERIODIC_COUNT];
} DEVICE_PERIODIC_STATE;

extern DEVICE_PERIODIC_STATE device_periodic;

sint32 EGSDeviceCounterSetPeriodicCallback(DEVICE_PERIODIC_CALLBACK callback, uint32 period, PERIODIC_TIMER **out);
sint32 EGSDeviceCounterUnsetPeriodicCallback(PERIODIC_TIMER *timer);

void system_init(void);

#include "psx.h"

void video_poll(void);
void video_schedule(uint8 enabled);
void video_pause_for_movie(void);
void video_resume_after_movie(void);
void video_start_clock(void);

uint32 video_sync(sint32 mode);
void video_update_timing(void);

typedef void (*PROTECTED_CALLBACK)(void);
typedef uint32 (*PROTECTED_CANCELLATION)(void);

typedef struct
{
    uint32 tick;
    uint32 sort_tick;
    uint32 hang_address;
    uint32 reset_words[2];
    uint8 reset_flag;
} DEVICE_WATCHDOG_STATE;

typedef struct
{
    uint32 started_at;
    PROTECTED_CANCELLATION cancellation;
    uint8 cancellation_issued;
    uint8 backoff;
} PROTECTED_WATCHDOG_STATE;

extern DEVICE_WATCHDOG_STATE device_watchdog;
extern PROTECTED_WATCHDOG_STATE protected_watchdog;

sint32 EGSDeviceUnhang(void);

void watchdog_guard(void);
void watchdog_unguard(void);

void watchdog_stop(void);
void watchdog_protect(PROTECTED_CALLBACK target, PROTECTED_CANCELLATION cancellation);
void ServiceCallbacks(void);

void mdec_poll(void);

#endif
