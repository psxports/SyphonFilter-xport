#ifndef DEBUG_H
#define DEBUG_H

#include "xport.h"

typedef struct
{
    uint8 display_disabled;
    uint32 polygon_colours;
    uint8 enhanced_combat;
} GAME_DEBUG_OPTIONS;

extern GAME_DEBUG_OPTIONS game_debug_options;

uint32 debug_fast_path_enabled(void);
void debug_flow_update(void);

uint32 EGSDebugAssert(sint8 condition, const char *text, const char *file, sint32 line);
uint32 EGSDeviceCounterStopSystemClock(uint32 mode);

extern const char diagnostic_file_system[];
extern const char diagnostic_file_game[];
extern const char diagnostic_file_path[];
extern const char diagnostic_file_object[];
extern const char diagnostic_file_intrface[];
extern const char diagnostic_file_sound[];
extern const char diagnostic_file_gtegeo[];
extern const char diagnostic_file_terrain[];
extern const char diagnostic_file_stream[];
extern const char diagnostic_file_text[];
extern const char diagnostic_file_pickup[];
extern const char diagnostic_file_save[];
extern const char diagnostic_file_egsdisp[];
extern const char diagnostic_file_egshmd[];
extern const char diagnostic_file_egsdev[];
extern const char diagnostic_file_egsanim[];
extern const char diagnostic_file_egstex[];
extern const char diagnostic_file_egsfile[];
extern const char diagnostic_file_egshog[];
extern const char diagnostic_file_cas[];
extern const char diagnostic_file_npc[];
extern const char diagnostic_file_menu[];
extern const char diagnostic_file_park2[];
extern const char diagnostic_file_title[];
extern const char diagnostic_file_init[];
extern const char diagnostic_file_objinit[];

#ifdef _DEBUG
    #define DEBUG_OUTPUT(...) __VA_ARGS__
#else
    #define DEBUG_OUTPUT(...) ((void)0)
#endif

#endif
