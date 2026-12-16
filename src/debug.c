#include "game.h"

#include "debug.h"

GAME_DEBUG_OPTIONS game_debug_options;

#include "movie.h"

#include "runtime.h"
#include "title.h"
#include "mission.h"

uint32 debug_fast_path_enabled(void)
{
#ifdef _DEBUG
    static sint32 enabled = -1;
    if (enabled < 0)
    {
        const char *setting = getenv("SF_DEBUG_FAST_PATH");
        enabled = setting != NULL && strcmp(setting, "1") == 0;
    }
    return (uint32)enabled;
#else
    return 0u;
#endif
}

#ifdef _DEBUG
static void debug_trace(void)
{
    static uint32 count;
    const char *setting = getenv("SF_DEBUG_TRACE");
    GAME_OBJECT *actor = player_actor;
    if (!setting || strcmp(setting, "1") || !actor || !actor->movement || (++count > 10 && count % 30))
        return;
    ACTOR_MOVEMENT *body = actor->movement;
    CHARACTER_MOVEMENT *motion = body->character;
    MATRIX *matrix = &actor->animation->frame->world;
    DEBUG_OUTPUT(fprintf(stderr, "SF_INPUT flags=%x mode=%u anim=%d aflags=%x strafe=%u/%u retreat=%u action=%u camera=%d/%u steer=%d,%d\n", body->flags, motion ? motion->mode : 0, actor->character_animation->mode.kind, actor->character_animation->flags[0], player_input.strafe_mode, player_input.strafe_class, player_input.retreat_mode, player_input.dir_action, camera_control.mode, camera_control.action, player_input.vectors[2].raw.v[0], player_input.vectors[2].raw.v[2]));
    if (game_camera.view && game_camera.view->frame)
    {
        MATRIX *camera = &game_camera.view->frame->world;
        DEBUG_OUTPUT(fprintf(stderr, "SF_CAMERA pos=%d,%d,%d dir=%d,%d,%d\n", camera->t[0], camera->t[1], camera->t[2], camera->m[0][2], camera->m[1][2], camera->m[2][2]));
    }
    DEBUG_OUTPUT(fprintf(stderr, "SF_TRACE mode=%u reset=%u yaw=%d spin=%d acc=%d basis=%d,%d pos=%d,%d,%d dir=%d,%d facing=%d,%d character=%u\n", game_mode.cur, body->reset_requested, body->rotation.cur[0].v[1], body->rotation.cur[2].v[1], body->rotation.next[3].v[1], matrix->m[0][2], matrix->m[2][2], matrix->t[0], matrix->t[1], matrix->t[2], motion ? motion->dir.v[0] : 0, motion ? motion->dir.v[2] : 0, motion ? motion->facing.v[0] : 0, motion ? motion->facing.v[2] : 0, motion != NULL));
}
#endif

void debug_flow_update(void)
{
#ifdef _DEBUG
    static uint32 new_game_requested;
    static uint32 briefing_input_owned;
    static uint32 first_scene_skipped;
    uint32 mode;
    debug_trace();
    if (!debug_fast_path_enabled())
        return;
    mode = game_mode.cur;
    if (mode == 4u && title_control.mode == 0u && title_control.redraw == 0u && title_packet_area_active() && movie_playback.active == 0u && !new_game_requested)
    {
        new_game_requested = 1u;
        title_control.sel = 0u;
        DEBUG_OUTPUT(fprintf(stderr, "SF Debug fast path: initialized New Game\n"));
        title_confirm();
    }
    if (mode == 0u && ((sint16)level_metadata.selected_level) == 0 && game_session.scripted && !first_scene_skipped)
    {
        first_scene_skipped = 1u;
        DEBUG_OUTPUT(fprintf(stderr, "SF Debug fast path: ready player scene skipped\n"));
        PlayerConfirmOrders();
    }
    /* Briefing confirmation runs the existing level-loader branch */
    if (mode == 8u)
    {
        xport_input_override(1, 0x40u);
        briefing_input_owned = 1u;
    }
    else if (briefing_input_owned)
    {
        xport_input_override(0, 0u);
        briefing_input_owned = 0u;
    }
#endif
}

#include <stdio.h>

static uint8 print_mode;

const char diagnostic_file_system[] = "s/system.c";
const char diagnostic_file_game[] = "s/game.c";
const char diagnostic_file_path[] = "s/path.c";
const char diagnostic_file_object[] = "s/object.c";
const char diagnostic_file_intrface[] = "s/intrface.c";
const char diagnostic_file_sound[] = "s/sound.c";
const char diagnostic_file_gtegeo[] = "s/gtegeo.c";
const char diagnostic_file_terrain[] = "s/terrain.c";
const char diagnostic_file_stream[] = "s/stream.c";
const char diagnostic_file_text[] = "s/text.c";
const char diagnostic_file_pickup[] = "s/pickup.c";
const char diagnostic_file_save[] = "s/save.c";
const char diagnostic_file_egsdisp[] = "s/egsdisp.c";
const char diagnostic_file_egshmd[] = "s/egshmd.c";
const char diagnostic_file_egsdev[] = "s/egsdev.c";
const char diagnostic_file_egsanim[] = "s/egsanim.c";
const char diagnostic_file_egstex[] = "s/egstex.c";
const char diagnostic_file_egsfile[] = "s/egsfile.c";
const char diagnostic_file_egshog[] = "s/egshog.c";
const char diagnostic_file_cas[] = "s/cas.c";
const char diagnostic_file_npc[] = "s/npc.c";
const char diagnostic_file_menu[] = "bin/menu.c";
const char diagnostic_file_park2[] = "bin/park2.c";
const char diagnostic_file_title[] = "bin/title.c";
const char diagnostic_file_init[] = "bin/init.c";
const char diagnostic_file_objinit[] = "bin/..\\s\\objinit.c";

static sint32 DoAssertPrint(const char *text, const char *file, sint32 line)
{
    sint32 len;
    FUNCTION_MARKER(0x800DDBE8, "SCUS_942.40");
    len = snprintf(NULL, 0, "Assertion Failed in file %s on line %d:\n", file, line);
    DEBUG_OUTPUT(fprintf(stderr, "Assertion Failed in file %s on line %d:\n", file, line));
    if (text)
    {
        len = snprintf(NULL, 0, "\t%s\n", text);
        DEBUG_OUTPUT(fprintf(stderr, "\t%s\n", text));
    }
    return len;
}

uint32 EGSDebugAssert(sint8 condition, const char *text, const char *file, sint32 line)
{
    FUNCTION_MARKER(0x800DDC34, "SCUS_942.40");
    if (condition)
    {
        DoAssertPrint(text, file, line);
        DEBUG_OUTPUT(fputs("Program Halted!\n", stderr));
        _break(0, 0x80);
    }
    if (print_mode == 1)
        return DoAssertPrint(text, file, line);
    return 1;
}

uint32 EGSDeviceCounterStopSystemClock(uint32 mode)
{
    FUNCTION_MARKER(0x800DDB88, "SCUS_942.40");
    print_mode = (uint8)mode;
    return 0;
}
