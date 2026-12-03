#include "game_draft.h"
#include "batch.h"
#include "psx_gpu.h"

enum
{
    SF_MOVIE_WIDTH = 640,
    SF_MOVIE_HEIGHT = 256,
    SF_MOVIE_RGB_BYTES = SF_MOVIE_WIDTH * SF_MOVIE_HEIGHT * 3
};

typedef struct
{
    uint8 rgb[2][SF_MOVIE_RGB_BYTES];
    uint32 strip[24 * SF_MOVIE_HEIGHT / 2];
} SF_MOVIE_BUFFERS;

typedef struct
{
    SF_MOVIE_BUFFERS *buffers;
    XportFmvFrame frame;
    char path[260];
    sint32 x, y, limit;
    uint32 end_token, current, pass_frames, last_number;
    uint8 active, opened, paused, cached, rewind_on_resume, fullscreen;
} SF_MOVIE_SESSION;

static SF_MOVIE_SESSION sf_movie;
static uint32 sf_movie_format = 1u;
static uint8 sf_movie_repeat;

static sint32 sf_movie_logical_path_native(const char *source, char destination[260])
{
    size_t length = 5u;
    if (!source)
        return 0;
    while (*source == '\\' || *source == '/')
        ++source;
    if (strncmp(source, "DATA/", 5u) == 0 || strncmp(source, "DATA\\", 5u) == 0)
        source += 5;
    memcpy(destination, "DATA/", 5u);
    while (*source && *source != ';')
    {
        if (length + 1u >= 260u)
            return 0;
        destination[length++] = *source == '\\' ? '/' : *source;
        ++source;
    }
    destination[length] = 0;
    return length > 5u;
}

#if AP_WEB
    #include <emscripten.h>

// clang-format off
EM_JS(sint32, sf_movie_registered_web, (const char *path), {
    const source = '/' + UTF8ToString(path).toUpperCase();
    const entries = Module.xportManifest && Module.xportManifest.video;
    return entries && Object.keys(entries).some(key => key.toUpperCase() === source) ? 1 : 0;
});
// clang-format on
#endif

sint32 sf_movie_source_exists_native(const char *filename)
{
#if AP_WEB
    char path[260];
    return sf_movie_logical_path_native(filename, path) && sf_movie_registered_web(path);
#else
    size_t length;
    return filename && xport_cd_file_size_native(filename, "DATA", &length);
#endif
}

static void sf_movie_restore_data_source_native(void)
{
    if (!sf_data_mount_native())
    {
        SF_DEBUG_OUTPUT(fputs("SF: Cannot restore DATA source after movie playback\n", stderr));
        abort();
    }
}

uint32 sf_movie_close_native(void)
{
    if (sf_movie.opened)
    {
        xport_fmv_close();
        sf_movie_restore_data_source_native();
    }
    if (sf_movie.active)
        w_u8(0x80141A20u, 0u);
    free(sf_movie.buffers);
    memset(&sf_movie, 0, sizeof(sf_movie));
    return 0u;
}

uint32 sf_movie_set_format_native(uint8 format)
{
    sf_movie_format = format == 1u ? 2u : 1u;
    return 1u;
}

uint32 sf_movie_set_repeat_native(uint8 repeat)
{
    sf_movie_repeat = repeat;
    return 0u;
}

uint32 sf_movie_pause_native(void)
{
    if (!sf_movie.active)
        return 28u;
    if (!sf_movie.paused)
    {
        if (sf_movie.opened)
            xport_fmv_pause(1);
        sf_movie.paused = 1u;
    }
    return 0u;
}

uint32 sf_movie_resume_native(void)
{
    if (!sf_movie.active)
        return 28u;
    if (sf_movie.paused)
    {
        if (sf_movie.rewind_on_resume)
        {
            if (sf_movie.opened)
            {
                xport_fmv_close();
                sf_movie_restore_data_source_native();
            }
            sf_movie.opened = 0u;
            sf_movie.pass_frames = 0u;
            sf_movie.rewind_on_resume = 0u;
        }
        else if (sf_movie.opened)
            xport_fmv_pause(0);
        sf_movie.paused = 0u;
    }
    return 0u;
}

uint32 sf_movie_start_native(const char *filename, sint32 x, sint32 y, sint32 limit, uint32 end_token, uint32 workspace, uint32 capacity)
{
    SF_MOVIE_BUFFERS *buffers;
    char path[260];
    if (!sf_movie_logical_path_native(filename, path) || x < 0 || y < 0)
        return 1u;
    if (!sf_movie_source_exists_native(filename))
        return 5u;
    buffers = (SF_MOVIE_BUFFERS *)malloc(sizeof(*buffers));
    if (!buffers)
        return 4u;
    sf_movie_close_native();
    memcpy(sf_movie.path, path, strlen(path) + 1u);
    sf_movie.buffers = buffers;
    sf_movie.x = x;
    sf_movie.y = y;
    sf_movie.limit = limit;
    sf_movie.end_token = end_token;
    /* only the title menu keeps a video behind its interactive scene */
    sf_movie.fullscreen = r_u32(0x80115C78u) != 4u || r_u32(0x8014A8B0u) != 0u;
    sf_movie.active = 1u;
    w_u8(0x80141A20u, 1u);
    /* shared source buffers replace the original numeric workspace and ring */
    return 0u;
}

static void sf_movie_upload_native(void)
{
    PSX_RECT rectangle;
    sint32 width, height;
    uint32 strips, strip, row, column, source_width, words, display_mode;
    const uint8 *rgb, *source;
    uint8 *destination;
    uint16 pixel;
    if (!sf_movie.cached)
        return;
    /* original D8B38 returns this game-owned current draw rectangle */
    rectangle.x = (sint16)(uint16)((uint32)r_u16(0x8012F038u) + (uint32)sf_movie.x);
    rectangle.y = (sint16)(uint16)((uint32)r_u16(0x8012F03Au) + (uint32)sf_movie.y);
    width = (sint32)((uint32)(sint32)r_s16(0x8012F03Cu) - (uint32)sf_movie.x);
    height = (sint32)((uint32)(sint32)r_s16(0x8012F03Eu) - (uint32)sf_movie.y);
    if (width < 0)
        width = 0;
    if (height < 0)
        height = 0;
    if ((uint32)width > sf_movie.frame.width)
        width = (sint32)sf_movie.frame.width;
    if ((uint32)height > sf_movie.frame.height)
        height = (sint32)sf_movie.frame.height;
    height &= ~15;
    if (!height)
        return;
    strips = width ? ((uint32)width + 15u) / 16u : 1u;
    display_mode = r_u32(0x8011656Cu);
    words = display_mode == 1u ? 24u : 16u;
    rectangle.w = (sint16)words;
    rectangle.h = (sint16)height;
    source_width = sf_movie.frame.width;
    rgb = sf_movie.buffers->rgb[sf_movie.current];
    for (strip = 0u; strip < strips; ++strip)
    {
        destination = (uint8 *)sf_movie.buffers->strip;
        for (row = 0u; row < (uint32)height; ++row)
        {
            source = rgb + (row * source_width + 16u * strip) * 3u;
            if (display_mode == 1u)
            {
                memcpy(destination, source, 48u);
                destination += 48u;
            }
            else
            {
                for (column = 0u; column < 16u; ++column)
                {
                    pixel = (uint16)((source[0] >> 3u) | ((source[1] >> 3u) << 5u) | ((source[2] >> 3u) << 10u));
                    memcpy(destination, &pixel, sizeof(pixel));
                    destination += sizeof(pixel);
                    source += 3;
                }
            }
        }
        LoadImagePSX(&rectangle, sf_movie.buffers->strip);
        rectangle.x = (sint16)(uint16)((uint32)(uint16)rectangle.x + words);
    }
}

static sint32 sf_movie_finish_native(void)
{
    w_u32(0x80141A24u, 0u);
    sf_movie_upload_native();
    if (!sf_movie.pass_frames)
    {
        sf_movie_close_native();
        return 4;
    }
    if (sf_movie_repeat)
    {
        xport_fmv_close();
        sf_movie_restore_data_source_native();
        sf_movie.opened = 0u;
        sf_movie.pass_frames = 0u;
    }
    else if (sf_movie.end_token)
        sf_movie_close_native();
    else
    {
        xport_fmv_pause(1);
        sf_movie.paused = 1u;
        sf_movie.rewind_on_resume = 1u;
    }
    return 0;
}

sint32 sf_movie_tick_native(void)
{
    XportFmvFrame frame;
    uint32 next;
    sint32 result;
    if (!sf_movie.active)
        return 28;
    /* scene owners observe the cleared active flag on their next update */
    if (sf_debug_fast_path_enabled())
    {
        sf_movie_close_native();
        return 0;
    }
    if (sf_movie.paused)
    {
        sf_movie_upload_native();
        return 0;
    }
    if (sf_movie.fullscreen)
    {
        XportFmvPresentation presentation = {0};
        DISPENV display;
        if (!gpu_get_display_env(&display))
        {
            sf_movie_close_native();
            return 4;
        }
        presentation.width = r_u16(0x8013D540u);
        presentation.height = r_u16(0x8013D542u);
        presentation.video_x = sf_movie.x;
        presentation.video_y = sf_movie.y;
        presentation.screen_x = display.screen.x;
        presentation.screen_y = display.screen.y;
        presentation.screen_width = (uint16)display.screen.w;
        presentation.screen_height = (uint16)display.screen.h;
        presentation.interlace = display.isinter;
        presentation.controllers = 1;
        presentation.skip_buttons = PADRdown | PADstart;
        /* the shared player owns input edges, debounce and the event loop */
#if AP_WEB
        if (strcmp(sf_movie.path, "DATA/SOL/989LOGO.STR") == 0 || strcmp(sf_movie.path, "DATA/SOL/EIDETIC.STR") == 0)
        {
#if 0
            result = xport_fmv_play_presented(sf_movie.path, sf_movie.limit > 0 ? (uint32)sf_movie.limit : 0, sf_movie_repeat, &presentation);
#endif
            result = 1;
        }
        else
#endif
        result = xport_fmv_play_presented(sf_movie.path, sf_movie.limit > 0 ? (uint32)sf_movie.limit : 0, sf_movie_repeat, &presentation);
        /* clear RGB24 residue before game page flips resume */
        {
            uint32 page;
            PSX_RECT rectangle;
            rectangle.w = display.isrgb24 ? (sint16)((uint32)(uint16)display.disp.w * 3u / 2u) : display.disp.w;
            rectangle.h = display.disp.h;
            for (page = 0u; page < 2u; ++page)
            {
                rectangle.x = r_s16(0x801287D8u + 2u * page);
                rectangle.y = r_s16(0x80128874u + 2u * page);
                ClearImage(&rectangle, 0, 0, 0);
            }
        }
        sf_native_video_resume_after_movie();
        sf_movie_restore_data_source_native();
        sf_movie_close_native();
        w_u32(0x80141A24u, 0);
        /* the synchronous player has already completed the title video */
        if ((result == 1 || result == 2) && r_u32(0x80115C78u) == 4u && r_u32(0x8014A8B0u) == 3u)
            w_u32(0x8014A80Cu, r_u32(0x801169A4u));
        return result == 1 || result == 2 ? 0 : 4;
    }
    /* opening on the first frame preserves the preceding 164AC scene setup */
    if (!sf_movie.opened)
    {
        if (xport_fmv_open(sf_movie.path) <= 0)
        {
            sf_movie_restore_data_source_native();
            sf_movie_close_native();
            return 5;
        }
        sf_movie.opened = 1u;
    }
    next = sf_movie.current ^ 1u;
    result = xport_fmv_next(sf_movie.buffers->rgb[next], SF_MOVIE_RGB_BYTES, &frame);
    if (result < 0)
    {
        sf_movie_close_native();
        return 4;
    }
    if (result == 2)
        return sf_movie_finish_native();
    if (!result)
    {
        sf_movie_upload_native();
        return 0;
    }
    if (!frame.width || frame.width > SF_MOVIE_WIDTH || (frame.width & 15u) || !frame.height || frame.height > SF_MOVIE_HEIGHT)
    {
        sf_movie_close_native();
        return 4;
    }
    if (sf_movie.pass_frames && frame.number <= sf_movie.last_number)
        return sf_movie_finish_native();
    sf_movie.current = next;
    sf_movie.frame = frame;
    sf_movie.cached = 1u;
    sf_movie.last_number = frame.number;
    w_u32(0x80141A24u, frame.number);
    ++sf_movie.pass_frames;
    if (sf_movie.limit > 0 && frame.number >= (uint32)sf_movie.limit)
        return sf_movie_finish_native();
    sf_movie_upload_native();
    return 0;
}
