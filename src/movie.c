#include "graphics.h"
#include "movie.h"
#include "system.h"
#include "game.h"
#include "file.h"
#include "object.h"
#include "title.h"

#include "psx_gpu.h"

enum
{
    MOVIE_WIDTH = 640,
    MOVIE_HEIGHT = 256,
    MOVIE_RGB_BYTES = MOVIE_WIDTH * MOVIE_HEIGHT * 3
};

typedef struct
{
    uint8 rgb[2][MOVIE_RGB_BYTES];
    uint32 strip[24 * MOVIE_HEIGHT / 2];
} MOVIE_IMAGES;

typedef struct
{
    MOVIE_IMAGES *images;
    XportFmvFrame frame;
    MOVIE_BACKGROUND background;
    char path[260];
    sint32 x, y, end_frame;
    uint32 image, decoded;
    uint8 autoclose;
    uint8 opened, paused, cached, fullscreen;
} MOVIE_SESSION;

MOVIE_PLAYBACK movie_playback;

static MOVIE_SESSION movie;

void movie_reset(void)
{
    movie_playback = (MOVIE_PLAYBACK){0};
}

uint8 movie_background(MOVIE_BACKGROUND *background)
{
    *background = (MOVIE_BACKGROUND){0};
    if (!movie.images || movie.fullscreen)
        return 0;
    if (movie.cached && movie.background.image.w > 0 && movie.background.image.h > 0)
    {
        *background = movie.background;
        return 1;
    }
    background->canvas = gs_get_draw_environment()->clip;
    background->format = (uint8)display_configuration.colour_mode;
    return 0;
}

static sint32 movie_path(const char *src, char dst[260])
{
    size_t len = 5;
    if (!src)
        return 0;
    while (*src == '\\' || *src == '/')
    {
        ++src;
    }
    if (strncmp(src, "DATA/", 5) == 0 || strncmp(src, "DATA\\", 5) == 0)
        src += 5;
    memcpy(dst, "DATA/", 5);
    while (*src && *src != ';')
    {
        if (len + 1u >= 260u)
            return 0;
        dst[len++] = *src == '\\' ? '/' : *src;
        ++src;
    }
    dst[len] = 0;
    return len > 5u;
}

#if AP_WEB
    #include <emscripten.h>

// clang-format off
EM_JS(sint32, movie_registered, (const char *path), {
    const src = '/' + UTF8ToString(path).toUpperCase();
    const videos = Module.xportManifest && Module.xportManifest.video;
    return videos && Object.keys(videos).some(key => key.toUpperCase() === src) ? 1 : 0;
});
// clang-format on
#endif

sint32 movie_exists(const char *filename)
{
#if AP_WEB
    char path[260];
    return movie_path(filename, path) && movie_registered(path);
#else
    size_t bytes;
    return filename && xport_cd_file_size_native(filename, "DATA", &bytes);
#endif
}

uint32 movie_close(void)
{
    if (movie.opened)
    {
        xport_fmv_close();
    }
    if (movie.images)
        movie_playback.active = 0;
    free(movie.images);
    memset(&movie, 0, sizeof(movie));
    return 0;
}

uint32 movie_start(const char *filename, sint32 x, sint32 y, sint32 end_frame, uint8 autoclose)
{
    MOVIE_IMAGES *images;
    char path[260];
    if (!movie_path(filename, path) || x < 0 || y < 0)
        return 1;
    if (!movie_exists(filename))
        return 5;
    images = (MOVIE_IMAGES *)malloc(sizeof(*images));
    if (!images)
        return 4;
    movie_close();
    memcpy(movie.path, path, strlen(path) + 1u);
    movie.images = images;
    movie.x = x;
    movie.y = y;
    movie.end_frame = end_frame;
    movie.autoclose = autoclose;
    /* only the title menu keeps a video behind its interactive scene */
    movie.fullscreen = game_mode.cur != 4 || title_control.mode != 0;
    movie_playback.active = 1;
    /* shared src buffers replace the original numeric workspace and ring */
    return 0;
}

static void movie_upload(void)
{
    PSX_RECT rect;
    sint32 w, h;
    uint32 strips, strip, row, col, src_w, strip_words, format;
    const uint8 *img, *src;
    uint8 *dst;
    uint16 pix;
    movie.background = (MOVIE_BACKGROUND){0};
    if (!movie.cached)
        return;
    const DRAWENV *draw = gs_get_draw_environment();
    rect.x = (sint16)(uint16)((uint32)(uint16)draw->clip.x + movie.x);
    rect.y = (sint16)(uint16)((uint32)(uint16)draw->clip.y + movie.y);
    w = (uint32)(sint32)draw->clip.w - (uint32)movie.x;
    h = (uint32)(sint32)draw->clip.h - (uint32)movie.y;
    if (w < 0)
        w = 0;
    if (h < 0)
        h = 0;
    if ((uint32)w > movie.frame.width)
        w = movie.frame.width;
    if ((uint32)h > movie.frame.height)
        h = movie.frame.height;
    h &= ~15;
    if (!h)
        return;
    strips = w ? (w + 15u) / 16 : 1;
    format = display_configuration.colour_mode;
    strip_words = format == 1 ? 24 : 16;
    movie.background = (MOVIE_BACKGROUND){
        .canvas = draw->clip, .image = {rect.x, rect.y, (sint16)w, (sint16)h},
             .format = (uint8)format
    };
    rect.w = (sint16)strip_words;
    rect.h = (sint16)h;
    src_w = movie.frame.width;
    img = movie.images->rgb[movie.image];
    for (strip = 0; strip < strips; ++strip)
    {
        dst = (uint8 *)movie.images->strip;
        for (row = 0; row < (uint32)h; ++row)
        {
            src = img + (row * src_w + 16 * strip) * 3;
            if (format == 1)
            {
                memcpy(dst, src, 48);
                dst += 48u;
            }
            else
            {
                for (col = 0; col < 16; ++col)
                {
                    pix = (uint16)(src[0] >> 3 | (src[1] >> 3) << 5 | (src[2] >> 3) << 10);
                    memcpy(dst, &pix, sizeof(pix));
                    dst += sizeof(pix);
                    src += 3;
                }
            }
        }
        LoadImagePSX(&rect, movie.images->strip);
        rect.x = (sint16)(uint16)((uint32)(uint16)rect.x + strip_words);
    }
}

static sint32 movie_finish(void)
{
    movie_playback.frame = 0;
    movie_upload();
    if (!movie.decoded)
    {
        movie_close();
        return 4;
    }
    if (movie.autoclose)
        movie_close();
    else
    {
        xport_fmv_pause(1);
        movie.paused = 1;
    }
    return 0;
}

sint32 movie_tick(void)
{
    XportFmvFrame frame;
    uint32 image;
    sint32 status;
    if (!movie.images)
        return 28;
    /* scene owners observe the cleared active flag on their next update */
    if (debug_fast_path_enabled())
    {
        movie_close();
        return 0;
    }
    if (movie.paused)
    {
        movie_upload();
        return 0;
    }
    if (movie.fullscreen)
    {
        XportFmvPresentation presentation = {0};
        DISPENV disp;
        if (!gpu_get_display_env(&disp))
        {
            movie_close();
            return 4;
        }
        presentation.width = (uint16)movie_control.request.width;
        presentation.height = (uint16)movie_control.request.height;
        presentation.video_x = movie.x;
        presentation.video_y = movie.y;
        presentation.screen_x = disp.screen.x;
        presentation.screen_y = disp.screen.y;
        presentation.screen_width = (uint16)disp.screen.w;
        presentation.screen_height = (uint16)disp.screen.h;
        presentation.interlace = disp.isinter;
        presentation.controllers = 1;
        presentation.skip_buttons = PADRdown | PADstart;
        /* the shared player owns input edges, debounce and the event loop */
        video_pause_for_movie();
#if AP_WEB
        if (strcmp(movie.path, "DATA/SOL/989LOGO.STR") == 0 || strcmp(movie.path, "DATA/SOL/EIDETIC.STR") == 0)
        {
    #if 0
            status = xport_fmv_play_presented(movie.path, movie.end_frame > 0 ? (uint32)movie.end_frame : 0, 0, &presentation);
    #endif
            status = 1;
        }
        else
#endif
            status = xport_fmv_play_presented(movie.path, movie.end_frame > 0 ? (uint32)movie.end_frame : 0, 0, &presentation);
        /* clear RGB24 residue before game page flips resume */
        {
            uint32 page;
            PSX_RECT rect;
            rect.w = disp.isrgb24 ? (sint16)((uint32)(uint16)disp.disp.w * 3 / 2) : disp.disp.w;
            rect.h = disp.disp.h;
            for (page = 0; page < 2; ++page)
            {
                sint16 origin[2];
                gs_get_buffer_origin(page, origin);
                rect.x = origin[0];
                rect.y = origin[1];
                ClearImage(&rect, 0, 0, 0);
            }
        }
        video_resume_after_movie();
        movie_close();
        movie_playback.frame = 0;
        /* the synchronous player has already completed the title video */
        if ((status == 1 || status == 2) && game_mode.cur == 4 && title_control.mode == 3)
            title_control.movie_due = game_update_clock;
        return status == 1 || status == 2 ? 0 : 4;
    }
    /* opening on the first frame preserves the preceding 164AC scene setup */
    if (!movie.opened)
    {
        if (xport_fmv_open(movie.path) <= 0)
        {
            movie_close();
            return 5;
        }
        movie.opened = 1;
    }
    image = movie.image ^ 1;
    status = xport_fmv_next(movie.images->rgb[image], MOVIE_RGB_BYTES, &frame);
    if (status < 0)
    {
        movie_close();
        return 4;
    }
    if (status == 2)
        return movie_finish();
    if (!status)
    {
        movie_upload();
        return 0;
    }
    if (!frame.width || frame.width > MOVIE_WIDTH || frame.width & 15 || !frame.height || frame.height > MOVIE_HEIGHT)
    {
        movie_close();
        return 4;
    }
    if (movie.decoded && frame.number <= movie.frame.number)
        return movie_finish();
    movie.image = image;
    movie.frame = frame;
    movie.cached = 1;
    movie_playback.frame = frame.number;
    ++movie.decoded;
    if (movie.end_frame > 0 && frame.number >= (uint32)movie.end_frame)
        return movie_finish();
    movie_upload();
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "psx_stream.h"
#include "runtime.h"
#include "interface.h"
#include "mission.h"
#include "voice.h"
#include "level.h"
#include "collision.h"
#include "midi.h"
#include "events.h"

static sint32 SysPlayMovieCB(void);
static MOVIE_REQUEST object_movie_request;

MOVIE_CONTROL movie_control;

static const uint8 movie_restore_vram_columns[12] = {0, 1, 2, 6, 7, 8, 16, 17, 18, 22, 23, 24};

intptr SysPlayMovie(const MOVIE_REQUEST *request)
{
    FUNCTION_MARKER(0x80016568, "SCUS_942.40");
    char path[56];
    const char *prefix = "";
    sint32 status = 5;
    uint8 lead;
    EGSDisplayTextOverMovies(0);
    InterfaceWeaponSelect(0, 0);
    if ((uint8)StreamLock() == 0)
    {
        if ((uint8)SysSoundIsXAPlaying() != 0)
            SysStopXA();
        else
        {
            PauseTerrainStream();
            UnpauseTerrainStream();
            StreamLock();
        }
    }
    SysLoadTextureCacheOverlay(GAME_MODULE_MOVIE);
    if (movie_control.presenting != 0)
    {
        SysStopMovie();
        movie_control.presenting = 0;
    }
    lead = (uint8)request->path[0];
    if (lead != 92 && lead != 47)
        prefix = "\\MOVIES\\";
    /* authorized sf-movie-request-path-capacity repair */
    if (!prefix || !request->path || strlen(prefix) + strlen(request->path) + sizeof(".STR;1") > sizeof(path))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Movie request exceeds private path capacity\n"));
        abort();
    }
    snprintf(path, sizeof(path), "%s%s.STR;1", prefix, request->path);
    movie_control.request = *request;
    movie_control.presenting = 0;
    if (file_byte_offsets == 0 && movie_exists(path))
    {
        if (request->rgb24 != 0)
            EGSDeviceGraphicsSetColorMode(1);
        {
            status = movie_start(path, request->x, request->y, -1, 1);
        }
    }
    if (status != 0)
    {
        uint32 mode = game_mode.cur;
        movie_control.presenting = 0;
        if (mode != 4)
            EGSDisplayFadeFull();
        if (game_mode.cur == 3)
            SysStatePop();
        return SysStopMovie();
    }
    if (game_mode.cur != 4)
        EGSDisplayFadeFull();
    return (uint32)SysPlayMovieCB();
}

static sint32 SysPlayMovieCB(void)
{
    FUNCTION_MARKER(0x800164AC, "SCUS_942.40");
    EGSDeviceControllerVibrate(2, 0, 0);
    if (game_mode.cur != 4)
    {
        SysStatePush(3);
        SysSetMusicExciteLevel(1);
    }
    movie_control.presenting = 1;
    EGSDisplayFlush();
    EGSDeviceGraphicsSetResolution(movie_control.request.width, movie_control.request.height);
    EGSDisplayFadeOff();
    EGSDisplayAddMovie(game_camera.view);
    return PrepareMovieSound();
}

intptr SysStopMovie(void)
{
    FUNCTION_MARKER(0x8001629C, "SCUS_942.40");
    sint32 volume = SysSoundGetMasterVolume(2);
    VIEW *view;
    uint32 event;
    const MOVIE_RESUME_CALLBACK *callback;
    SysSoundSetMasterVolume(2, 0);
    view = game_camera.view;
    hotbox_actions_enabled = 1;
    EGSDisplayDeleteMovie(view);
    EGSDeviceGraphicsSetResolution(384, 240);
    EGSDeviceGraphicsSetColorMode(0);
    movie_close();
    UnpauseTerrainStream();
    UnpauseTerrainStream();
    if (game_mode.cur == 3)
        SysStatePop();
    if (movie_control.presenting != 0)
    {
        EGSDisplayFlush();
        if (game_mode.cur == 4)
            goto dispatch;
        if (movie_control.request.event != 33)
        {
            uint32 idx;
            for (idx = 0; idx < 12; ++idx)
            {
                uint32 col = movie_restore_vram_columns[idx];
                if (vram_stream.resident[0][col] != 0)
                    StreamVramPage(col, 0);
            }
            StreamSynchronous();
        }
    }
    if (game_mode.cur != 4)
    {
        GameSysSetLetterBoxMode(2);
        graphics_sync(0);
        EGSDisplayFadeFull();
        graphics_sync(0);
        EGSDisplayFade(-1, 7, letterbox_restore);
    }
dispatch:
    event = movie_control.request.event;
    movie_control.presenting = 0;
    if (event != 0)
    {
        if (event == 33)
            EGSDisplayQueueInterrupt(&level_advance_timer, 2, 0);
        else
        {
            SysPostMessage(event, 3, movie_control.request.subject, movie_control.request.owner, 0, 0, 0, 0);
        }
    }
    SysSoundSetMasterVolume(2, volume);
    EGSDisplayFlush();
    callback = movie_resume_callback;
    if (callback != 0)
    {
        movie_resume_callback = NULL;
        return movie_resume_callback_invoke(callback);
    }
    return 0;
}

intptr LevelDoEOLMovie(void)
{
    FUNCTION_MARKER(0x8001748C, "SCUS_942.40");
    SysStatePop();
    level_completion_notify();
    sint32 level = ((sint16)level_metadata.selected_level);
    /* authorized repair: define only previously unproduced request bytes */
    MOVIE_REQUEST request = {0};
    const char *name = level_directory_name(level);
    if (!name || strlen(name) + sizeof("\\EOL\\") > sizeof(request.path))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 8001748C: movie request name exceeds path capacity\n"));
        abort();
    }
    level_resource_path(request.path, sizeof(request.path), LEVEL_PATH_EOL, level);
    request.width = 320;
    request.height = 240;
    request.y = 40;
    request.rgb24 = 1;
    request.event = 33;
    request.x = 0;
    request.subject = 65534;
    request.owner = 65534;
    return SysPlayMovie(&request);
}

static intptr LevelPlaySOLMovie(void)
{
    MOVIE_REQUEST request = {0};
    FUNCTION_MARKER(0x800173EC, "SCUS_942.40");
    const char *name = level_directory_name((sint16)level_metadata.selected_level);
    if (!name || strlen(name) + sizeof("\\SOL\\") > sizeof(request.path))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 800173EC: movie request name exceeds path capacity\n"));
        abort();
    }
    level_resource_path(request.path, sizeof(request.path), LEVEL_PATH_SOL, (sint16)level_metadata.selected_level);
    request.width = 320;
    request.height = 240;
    request.y = 40;
    request.x = 0;
    request.rgb24 = 1;
    request.event = 0;
    return SysPlayMovie(&request);
}

const TIMER_CALLBACK LevelPlaySOLMovie_timer = {.kind = TIMER_CALLBACK_INTPTR, .function.intptr_function = LevelPlaySOLMovie};

static uint32 iObjectDoMovieEx(void)
{
    FUNCTION_MARKER(0x8002A254, "SCUS_942.40");
    InterfaceForceOff();
    EGSDisplayFadeOff();
    SysStatePop();
    SysPlayMovie(&object_movie_request);
    player_aim.allowed = 1;
    return 1;
}

const PROGRAM_TRANSITION_CALLBACK program_movie_ready = {.kind = PROGRAM_TRANSITION_UNSIGNED, .invoke.unsigned_function = iObjectDoMovieEx};

uint32 ObjectDoMovieEx(const char *name, sint32 event, uint32 owner, uint32 subject)
{
    FUNCTION_MARKER(0x8002A2A0, "SCUS_942.40");
    uint32 aim_mode;
    snprintf(object_movie_request.path, sizeof(object_movie_request.path), "\\CUT\\%s", name);
    aim_mode = player_aim.mode;
    object_movie_request.y = 40;
    object_movie_request.width = 320;
    object_movie_request.height = 240;
    object_movie_request.x = 0;
    object_movie_request.event = (uint8)event;
    object_movie_request.subject = subject;
    object_movie_request.owner = owner;
    object_movie_request.rgb24 = 1;
    player_aim.allowed = 0;
    if (aim_mode)
    {
        uint32 flags;
        SniperSetMode(0);
        sniper_camera.property.value.u[0] = 827;
        CameraAccessMoveInfo(&sniper_camera, 1, 8, 0);
        player_aim.displayed = 0;
        CameraActivateAndDisplay(&sniper_camera, 0);
        flags = view_at(3)->flags;
        aim_mode = player_aim.mode;
        view_at(3)->flags = (uint16)(flags & 0xFFFE);
        if (aim_mode)
            EGSDebugAssert(1, NULL, diagnostic_file_object, 384);
    }
    return SysStall(GAME_MODULE_MOVIE, 14, &program_movie_ready);
}

static uint32 init_ring_status(uint32 start, uint32 count)
{
    FUNCTION_MARKER(0x800F0A14, "SCUS_942.40");
    return StClearRingRangeNative(start, count);
}

static void psyq_StCdInterrupt(void)
{
    FUNCTION_MARKER(0x800F0B34, "SCUS_942.40");
    StCdInterrupt();
}

const MOVIE_RESUME_CALLBACK *movie_resume_callback;

intptr movie_resume_callback_invoke(const MOVIE_RESUME_CALLBACK *callback)
{
    switch (callback->kind)
    {
        case MOVIE_RESUME_UNSIGNED:
            return callback->invoke.unsigned_function();
        case MOVIE_RESUME_SIGNED:
            return (uint32)callback->invoke.signed_function();
        case MOVIE_RESUME_INTPTR:
            return callback->invoke.intptr_function();
        default:
            abort();
    }
}
