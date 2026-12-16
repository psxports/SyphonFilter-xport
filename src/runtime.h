#ifndef RUNTIME_H
#define RUNTIME_H

#include "xport.h"

typedef struct
{
    uint32 cur;
    uint32 sort_mode;
    uint32 depth;
    uint32 stack[11];
    uint8 requested;
    uint8 ending;
} GAME_MODE;

extern GAME_MODE game_mode;

void SysStatePush(uint32 mode);
void SysStatePop(void);

sint32 SysHalt(sint8 mode);
sint32 SysChangeLevel(uint32 level);
uint32 SysIsPaused(void);
void GameSysTableHook(void);

uint32 SysSaveScreen(void);

typedef struct
{
    uint32 updates;
    uint8 hard;
    uint8 scripted;
} GAME_SESSION;

extern GAME_SESSION game_session;

typedef enum
{
    GAME_MODULE_NONE,
    GAME_MODULE_INIT,
    GAME_MODULE_TITLE,
    GAME_MODULE_MENU,
    GAME_MODULE_MOVIE,
    GAME_MODULE_BASEEXT,
    GAME_MODULE_CATACOMB,
    GAME_MODULE_CAVE,
    GAME_MODULE_CHOPPER,
    GAME_MODULE_LEVSPEC,
    GAME_MODULE_MUSEUM,
    GAME_MODULE_MUSEUM2,
    GAME_MODULE_PARK,
    GAME_MODULE_PARK2,
    GAME_MODULE_SUBWAY,
    GAME_MODULE_SUBWAY2,
    GAME_MODULE_SUBWAY3,
    GAME_MODULE_WHOUSE,
    GAME_MODULE_COUNT
} GAME_MODULE_ID;

void SysLoadOverlay(GAME_MODULE_ID module);
void SysLoadTextureCacheOverlay(GAME_MODULE_ID module);
void SysStreamTextureCacheOverlay(GAME_MODULE_ID module);
void game_module_stream_complete(GAME_MODULE_ID module);
void game_module_cache_publish(uint32 payload);

typedef enum
{
    PROGRAM_TRANSITION_VOID,
    PROGRAM_TRANSITION_SIGNED,
    PROGRAM_TRANSITION_UNSIGNED
} PROGRAM_TRANSITION_CALLBACK_KIND;

typedef struct
{
    PROGRAM_TRANSITION_CALLBACK_KIND kind;

    union
    {
        void (*void_function)(void);
        sint32 (*signed_function)(void);
        uint32 (*unsigned_function)(void);
    } invoke;
} PROGRAM_TRANSITION_CALLBACK;

typedef struct
{
    GAME_MODULE_ID module;
    uint16 ticks;
    uint8 stream_complete;
    uint8 faded;
    const PROGRAM_TRANSITION_CALLBACK *callback;
} PROGRAM_TRANSITION;

extern PROGRAM_TRANSITION program_transition;
extern const PROGRAM_TRANSITION_CALLBACK program_menu_ready;
extern const PROGRAM_TRANSITION_CALLBACK program_movie_ready;
extern const PROGRAM_TRANSITION_CALLBACK program_demo_complete;

uint32 SysStall(GAME_MODULE_ID module, uint32 rate, const PROGRAM_TRANSITION_CALLBACK *callback);
sint32 StallFadeCallback(void);

void transition_tick(void);

typedef enum
{
    SCENE_COMPLETION_UINT32,
    SCENE_COMPLETION_SINT32,
    SCENE_COMPLETION_UINTPTR
} SCENE_COMPLETION_KIND;

typedef struct SCENE_COMPLETION
{
    SCENE_COMPLETION_KIND kind;

    union
    {
        uint32 (*unsigned_word)(void);
        sint32 (*signed_word)(void);
        uintptr (*pointer_word)(void);
    } function;
} SCENE_COMPLETION;

extern const SCENE_COMPLETION countdown_camera_completion;
extern const SCENE_COMPLETION objective_camera_completion;

#endif
