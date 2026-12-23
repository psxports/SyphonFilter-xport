#include "game.h"

#include "graphics.h"

#include "xport_trace.h"
#include "psx_gpu.h"
#include "vid.h"
#include "system.h"

#include "render.h"
#include "texture.h"
#include "lighting.h"

static uint32 bound;
static uint32 active;

void graphics_stop(void)
{
    if (!bound)
        return;
    gpu_reset_graph_state();
    vid_cancel();
    active = 0;
}

uint32 graphics_break_draw(void)
{
    if (!bound)
    {
        DEBUG_OUTPUT(fputs("SF: BreakDraw requires a bound synchronous GPU\n", stderr));
        abort();
    }
    if (active)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: BreakDraw cannot interrupt an active synchronous raster call\n"));
        abort();
    }
    return 0;
}

void graphics_bind(void)
{
    if (active)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Cannot rebind an active software GPU\n"));
        abort();
    }
    if (!gpu_bind_psyq_state(NULL))
    {
        abort();
    }
    bound = 1;
}

void graphics_draw(uint32 *ot)
{
    if (!bound || active)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Invalid synchronous GPU submission state\n"));
        abort();
    }
    active = 1;
    hd_order_begin();
    DrawOTag(ot);
    hd_order_end();
    if (gpu_transfer_observation_failed() || gpu_linked_submit_failed() || xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Native ordering table submission failed at %p\n", (void *)ot));
        abort();
    }
    active = 0;
}

void graphics_idle(void)
{
    if (!bound || active)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: GPU SDK operation requires an idle synchronous owner\n"));
        abort();
    }
}

static sint32 EGSDisplayClear(void);

static void graphics_reset(sint32 mode)
{
    uint32 reset_mode = mode & 7;
    graphics_idle();
    if (reset_mode == 0 || reset_mode == 3 || reset_mode == 5)
    {
        system_init();
    }
    if (ResetGraph(mode) < 0)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: native graphics reset failed\n"));
        abort();
    }
}

static DISPENV *graphics_initialize_environment(uint16 width, uint16 height, uint32 flags, uint8 dither, uint16 rgb24)
{
    FUNCTION_MARKER(0x800E89A8, "SCUS_942.40");
    graphics_reset((flags >> 4 & 3) == 3 ? 3 : 0);
    DISPENV *disp = gs_initialize_display_environment(width, height, flags, dither, rgb24);
    video_update_timing();
    return disp;
}

void graphics_initialize(uint16 width, uint16 height, uint16 flags, uint16 dither, uint16 rgb24)
{
    FUNCTION_MARKER(0x800E8934, "SCUS_942.40");
    graphics_initialize_environment(width, height, flags, (uint8)dither, rgb24);
    gs_initialize_graphics_phase(width, height);
}

static sint32 EGSDeviceGraphicsGetDrawingEnvironment(const DRAWENV **env_ret)
{
    FUNCTION_MARKER(0x800D8B38, "SCUS_942.40");
    *env_ret = gs_get_draw_environment();
    return 0;
}

void graphics_swap_buffers(void)
{
    FUNCTION_MARKER(0x800E9024, "SCUS_942.40");
    watchdog_guard();
    gs_publish_display_buffer();
    video_update_timing();
    gs_finish_display_swap();
    watchdog_unguard();
}

uint32 EGSDisplayStopLevel(void)
{
    FUNCTION_MARKER(0x800CCABC, "SCUS_942.40");
    uint16 flags = view_at(0)->flags;
    render_frame.fog_scrim_enabled = 0;
    texture_animations = NULL;
    view_at(0)->reference = NULL;
    flashlights = NULL;
    point_lighting.sources = NULL;
    display_flash.remaining = 0;
    view_at(0)->flags = (uint16)(flags & 0xFF2E);
    VIEW *view = view_at(0);
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        view_flush(view);
        view = view->pool_next;
    }
    return EGSDisplayFadeOff();
}

sint32 EGSDisplayDeleteMovie(VIEW *view)
{
    FUNCTION_MARKER(0x800C7A8C, "SCUS_942.40");
    view->flags = (uint16)(view->flags & 0xFFFD);
    return 0;
}

void EGSDisplaySetGTEAmbient(sint32 r, sint32 g, sint32 b)
{
    FUNCTION_MARKER(0x800D1910, "SCUS_942.40");
    // original sha256: 853f70f29b1e0f8664d05fe0d00a0c5f9ddc439d3b009c760a02f599b6d588fb
    xport_gte_write_control(13, r);
    xport_gte_write_control(14, g);
    xport_gte_write_control(15, b);
}

sint32 EGSDisplayTextOverMovies(uint8 enabled)
{
    FUNCTION_MARKER(0x800CDA74, "SCUS_942.40");
    uint32 flags = view_at(1)->flags;
    if (enabled)
        flags |= 4;
    else
        flags &= 0xFFFB;
    view_at(1)->flags = (uint16)flags;
    return flags;
}

uint32 EGSDisplayNoSort(void)
{
    FUNCTION_MARKER(0x800CDB60, "SCUS_942.40");
    return graphics_sync(0);
}

uint32 EGSDisplayOnScreen(sint32 max_depth, sint32 max_x)
{
    FUNCTION_MARKER(0x800D1898, "SCUS_942.40");
    // original sha256: 12ba1bd3a06a37d0025dd7fe30e6df3c1ee39846903c5f0ee23699058482c5aa
    xport_gte_write_data(0, 0);
    xport_gte_write_data(1, 0);
    xport_gte_execute(0x180001);
    sint32 depth = xport_gte_read_data(19);
    if (depth <= 0)
        return 0;
    sint64 depth_delta = (sint64)depth - max_depth;
    if (depth_delta < -2147483647 - 1 || depth_delta > 2147483647)
        xport_mips_overflow_exception(0x800D18C4);
    if (depth_delta > 0)
        return 0;
    sint32 x = (sint16)xport_gte_read_data(14);
    if (x < 0)
        x = -x;
    sint64 x_delta = (sint64)x - max_x;
    if (x_delta < -2147483647 - 1 || x_delta > 2147483647)
        xport_mips_overflow_exception(0x800D18F0);
    if (x_delta >= 0)
        return 0;
    sint64 double_depth = (sint64)depth + depth;
    if (double_depth > 2147483647)
        xport_mips_overflow_exception(0x800D18FC);
    sint64 triple_depth = double_depth + depth;
    if (triple_depth > 2147483647)
        xport_mips_overflow_exception(0x800D1900);
    return (uint32)triple_depth >> 2;
}

sint32 EGSDisplayFlush(void)
{
    FUNCTION_MARKER(0x800CA618, "SCUS_942.40");
    graphics_sync(0);
    graphics_reset(1);
    EGSDisplayClear();
    graphics_swap_buffers();
    graphics_reset(1);
    EGSDisplayClear();
    graphics_swap_buffers();
    graphics_idle();
    for (uint32 frame = 0; frame < 2; ++frame)
    {
        GsNativeOT *ot = render_frame_ordering(frame);
        if (ot->org)
            GsClearOtNative(0, 0, ot);
        if (view_at(0)->ordering_enabled)
            GsClearOtNative(0, 0, &view_at(0)->ordering[frame]);
    }
    return graphics_sync(0);
}

uint32 EGSDisplayEMDOnScreen(sint32 max_depth, sint32 max_x)
{
    FUNCTION_MARKER(0x80077B84, "SCUS_942.40");
    uint32 depth;
    uint32 depth_delta;
    sint32 x;
    xport_gte_write_data(0, 0);
    xport_gte_write_data(1, 0);
    xport_gte_execute(0x180001);
    depth = xport_gte_read_data(19);
    if ((sint32)depth <= 0)
        return 0;
    depth_delta = depth - max_depth;
    if ((depth ^ max_depth) & (depth ^ depth_delta) & 0x80000000)
        arithmetic_fault(0x80077B84, 0x80077BB0);
    if ((sint32)depth_delta > 0)
        return 0;
    x = (sint16)xport_gte_read_data(14);
    if (x < 0)
        x = -x;
    uint32 x_delta = x - (uint32)max_x;
    if ((x ^ max_x) & (x ^ x_delta) & 0x80000000)
        arithmetic_fault(0x80077B84, 0x80077BDC);
    if ((sint32)x_delta >= 0)
        return 0;
    return (3 * depth) >> 2;
}

static sint32 EGSDisplayClear(void)
{
    FUNCTION_MARKER(0x800C82B8, "SCUS_942.40");
    uint16 width, height;
    EGSDeviceGraphicsGetResolution(&width, &height);
    PSX_RECT rect;
    rect.y = 0;
    rect.x = 0;
    rect.w = width;
    rect.h = 2 * height;
    return ClearImage(&rect, 0, 0, 0);
}

sint32 graphics_sync(sint32 mode)
{
    sint32 status;
    graphics_idle();
    status = DrawSync(mode ? 1 : 0);
    if (gpu_sync_failed())
        abort();
    return status;
}

sint32 graphics_upload(PSX_RECT *rect, RESOURCE_SPAN pix)
{
    sint32 status;
    graphics_idle();
    /* the original direct queue uploader clamps the caller rectangle */
    if (rect->w < 0)
        rect->w = 0;
    else if (rect->w > GPU_VRAM_WIDTH)
        rect->w = GPU_VRAM_WIDTH;
    if (rect->h < 0)
        rect->h = 0;
    else if (rect->h > GPU_VRAM_HEIGHT)
        rect->h = GPU_VRAM_HEIGHT;
    if (rect->w < 0 || rect->h < 0)
        abort();
    texture_material_invalidate(rect);
    status = gpu_load_image_span(rect, pix.data, pix.bytes);
    if (status < 0 || gpu_transfer_observation_failed())
        abort();
    return status;
}

DISPLAY_CALIBRATION display_calibration;

static uint32 EGSDeviceGraphicsClearScreen(const uint8 colour[3]);

DISPLAY_CONFIGURATION display_configuration;

uint32 EGSDeviceGraphicsInit(uint32 width, uint32 height, uint32 mode)
{
    FUNCTION_MARKER(0x800D77A0, "SCUS_942.40");
    if ((sint32)width <= 0 || (sint32)height <= 0 || mode >= 2)
        return 1;
    graphics_initialize((uint16)width, (uint16)height, 4, 1, mode == 1);
    GsDefDispBuff(0, 0, 0, (uint16)height);
    GsInit3D();
    display_configuration.width = width;
    display_configuration.height = height;
    display_configuration.colour_mode = mode;
    EGSDeviceGraphicsClearScreen(0);
    return 0;
}

static sint32 EGSDeviceGraphicsReInit(sint32 width, sint32 height, uint32 mode)
{
    FUNCTION_MARKER(0x800D7854, "SCUS_942.40");
    if (width <= 0)
        width = (sint16)display_configuration.width;
    if (height <= 0)
        height = (sint16)display_configuration.height;
    if (mode >= 2)
        mode = display_configuration.colour_mode;
    GsInitGraph2((uint16)width, (uint16)height, 4, 1, mode == 1);
    GsDefDispBuff(0, 0, 0, (uint16)height);
    uint32 offset = ((uint16)display_calibration.x);
    display_configuration.width = width;
    display_configuration.height = height;
    display_configuration.colour_mode = mode;
    gs_projection_center()[0] = (sint16)(uint16)(offset + (width >> 1));
    offset = ((uint16)display_calibration.y);
    gs_projection_center()[1] = (sint16)(uint16)(offset + (height >> 1));
    EGSDeviceGraphicsClearScreen(0);
    return 0;
}

static uint32 EGSDeviceGraphicsClearScreen(const uint8 colour[3])
{
    FUNCTION_MARKER(0x800D7930, "SCUS_942.40");
    uint32 mode = display_configuration.colour_mode;
    PSX_RECT rect;
    rect.x = 0;
    rect.y = 0;
    if (mode == 0)
        rect.w = display_configuration.width;
    else if (mode == 1)
        rect.w = 3 * (sint16)display_configuration.width / 2;
    else
        return 1;
    rect.h = 2 * (sint16)display_configuration.height;
    VSync(0);
    ResetGraph(1);
    uint8 r = 0, g = 0, b = 0;
    if (colour)
    {
        r = colour[0];
        g = colour[1];
        b = colour[2];
    }
    ClearImage(&rect, r, g, b);
    return 0;
}

sint32 EGSDeviceGraphicsSetColorMode(uint32 mode)
{
    FUNCTION_MARKER(0x800D79E8, "SCUS_942.40");
    return EGSDeviceGraphicsReInit((sint32)((sint16)display_configuration.width), (sint32)((sint16)display_configuration.height), mode);
}

sint32 EGSDeviceCounterGetSystemTick(uint32 *mode_ret)
{
    FUNCTION_MARKER(0x800D7A14, "SCUS_942.40.DEP");
    uint32 mode = display_configuration.colour_mode;
    *mode_ret = mode;
    return 0;
}

sint32 EGSDeviceGraphicsSetResolution(sint32 width, sint32 height)
{
    FUNCTION_MARKER(0x800D7A28, "SCUS_942.40");
    return EGSDeviceGraphicsReInit(width, height, display_configuration.colour_mode);
}

uint32 EGSDeviceGraphicsGetResolution(uint16 *width_ret, uint16 *height_ret)
{
    FUNCTION_MARKER(0x800D7A4C, "SCUS_942.40");
    *width_ret = display_configuration.width;
    *height_ret = display_configuration.height;
    return 0;
}

static sint32 EGSDeviceGetVideoType(void)
{
    FUNCTION_MARKER(0x800D777C, "SCUS_942.40");
    return (sint16)GetVideoMode();
}

static sint32 EGSDeviceGraphicsReset(sint32 mode)
{
    FUNCTION_MARKER(0x800D7A6C, "SCUS_942.40");
    if (mode >= 4 || mode == 2)
        return 1;
    ResetGraph(mode);
    return 0;
}

#include <stdlib.h>

static uint32 complete(void);

SCREEN_FADE screen_fade = {.brightness_colour = 0x000F0F0F, .packet_init = 1};

uint32 EGSDisplayFadeFull(void)
{
    FUNCTION_MARKER(0x800CA718, "SCUS_942.40");
    screen_fade.step = 1;
    screen_fade.opacity = 255;
    EGSDisplayFlush();
    return complete();
}

uint32 EGSDisplayFadeOff(void)
{
    FUNCTION_MARKER(0x800CA750, "SCUS_942.40");
    uint8 minimum = (uint8)screen_fade.brightness_colour;
    screen_fade.step = 0;
    screen_fade.opacity = minimum;
    return complete();
}

sint32 EGSDisplayFade(uint32 dir, uint32 rate, SCREEN_FADE_CALLBACK callback)
{
    FUNCTION_MARKER(0x800CA780, "SCUS_942.40");
    if (!rate || rate >= 256)
        rate = 0;
    SCREEN_FADE_CALLBACK prev = screen_fade.callback;
    if (prev)
        prev();
    screen_fade.callback = callback;
    screen_fade.step = (sint16)(dir * rate);
    return 1;
}

static uint32 complete(void)
{
    FUNCTION_MARKER(0x800CA6EC, "SCUS_942.40");
    SCREEN_FADE_CALLBACK callback = screen_fade.callback;
    if (!callback)
        return 0;
    screen_fade.callback = NULL;
    return callback();
}

uint32 EGSDisplaySortFade(uint32 *head, sint16 frame, const sint32 *scene_tick)
{
    FUNCTION_MARKER(0x800C8EE8, "SCUS_942.40");
    XASSERT(frame >= 0 && frame < 2);
    TILE *tile = &screen_fade.tile[frame];
    DR_MODE *mode = &screen_fade.draw_mode[frame];
    sint32 minimum = (uint8)screen_fade.brightness_colour;
    if (screen_fade.packet_init)
    {
        /* retain device tag identities without storing packets in game RAM */
        if (!gpu_register_packet_range_at(screen_fade.tile, sizeof(screen_fade.tile), 0x001223C8) || !gpu_register_packet_range_at(screen_fade.draw_mode, sizeof(screen_fade.draw_mode), 0x001223E8))
            abort();
        screen_fade.packet_init = 0;
        screen_fade.opacity = minimum;
        for (uint32 idx = 0; idx < 2; ++idx)
        {
            TILE *tile = &screen_fade.tile[idx];
            setTile(tile);
            setXY0(tile, -208, -136);
            setWH(tile, 416, 272);
            setSemiTrans(tile, 1);
            uint16 page = getTPage(1, 2, 0, 0);
            SetDrawMode(&screen_fade.draw_mode[idx], 0, 1, page, NULL);
        }
    }
    uint8 colour;
    if (screen_fade.opacity == 255 && screen_fade.step > 0 || screen_fade.opacity == minimum && screen_fade.step < 0)
    {
        complete();
        colour = screen_fade.opacity;
    }
    else
    {
        sint16 opacity = ((uint16)screen_fade.opacity) + ((uint16)screen_fade.step);
        screen_fade.opacity = opacity;
        if (opacity >= 256)
            screen_fade.opacity = 255;
        else if (opacity < minimum)
            screen_fade.opacity = minimum;
        colour = 255;
        if (*scene_tick >= 8)
        {
            colour = minimum;
            if (screen_fade.step)
                colour = screen_fade.opacity;
        }
    }
    setRGB0(tile, colour, colour, colour);
    AddPrim(head, tile);
    hd_frame_span((const uint32 *)tile, (const uint32 *)(tile + 1));
    AddPrim(head, mode);
    return *head;
}

#include "camera.h"
#include "runtime.h"

#include "voice.h"
#include "geometry.h"
#include "player.h"

static intptr iEGSDisplayToLetterbox(const LETTERBOX_COMPLETION *completion);
static intptr iEGSDisplayFromLetterbox(const LETTERBOX_COMPLETION *completion);

static void GameSysRestartLevel(void)
{
    FUNCTION_MARKER(0x80016F88, "SCUS_942.40");
}

static const LETTERBOX_COMPLETION letterbox_complete = {.invoke = GameSysRestartLevel};

static const TIMER_CALLBACK letterbox_to_timer = {.kind = TIMER_CALLBACK_LETTERBOX, .function.letterbox = iEGSDisplayToLetterbox};

static const TIMER_CALLBACK letterbox_from_timer = {.kind = TIMER_CALLBACK_LETTERBOX, .function.letterbox = iEGSDisplayFromLetterbox};

static intptr iEGSDisplayToLetterbox(const LETTERBOX_COMPLETION *completion)
{
    FUNCTION_MARKER(0x800CD90C, "SCUS_942.40");
    uint32 changed = 0;
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        PSX_RECT *rect = view_at(idx)->rect;
        PSX_RECT previous = *rect;
        if (completion)
        {
            if (rect->h >= 161)
            {
                changed = 1;
                rect->h = (sint16)(rect->h - 4);
                rect->y = (sint16)(((uint16)rect->y) + 2);
            }
        }
        else
        {
            sint32 h = rect->h;
            uint16 h_bits = rect->h;
            if (h >= 161)
            {
                do
                {
                    rect->h = (sint16)(h_bits - 4);
                    h_bits = rect->h;
                    h = rect->h;
                    rect->y = (sint16)(((uint16)rect->y) + 2);
                } while (h >= 161);
            }
        }
        if (!completion || previous.y != rect->y || previous.h != rect->h)
        {
            hd_letterbox(view_at(idx), &previous, completion ? 2 : 0);
        }
    }
    if (!completion)
        return 0;
    if (changed)
        return EGSDisplayQueueInterrupt(&letterbox_to_timer, 2, (uintptr)completion);
    completion->invoke();
    return 0;
}

static intptr iEGSDisplayFromLetterbox(const LETTERBOX_COMPLETION *completion)
{
    FUNCTION_MARKER(0x800CD824, "SCUS_942.40");
    uint32 changed = 0;
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        PSX_RECT *rect = view_at(idx)->rect;
        PSX_RECT previous = *rect;
        if (completion)
        {
            if (rect->h < 240)
            {
                changed = 1;
                rect->h = (sint16)(rect->h + 4);
                rect->y = (sint16)(((uint16)rect->y) - 2);
            }
        }
        else
        {
            sint32 h = rect->h;
            uint16 h_bits = rect->h;
            if (h < 240)
            {
                do
                {
                    rect->h = (sint16)(h_bits + 4);
                    h_bits = rect->h;
                    h = rect->h;
                    rect->y = (sint16)(((uint16)rect->y) - 2);
                } while (h < 240);
            }
        }
        if (!completion || previous.y != rect->y || previous.h != rect->h)
        {
            hd_letterbox(view_at(idx), &previous, completion ? 2 : 0);
        }
    }
    if (!completion)
        return 0;
    if (changed)
        return EGSDisplayQueueInterrupt(&letterbox_from_timer, 2, (uintptr)completion);
    completion->invoke();
    return 0;
}

static intptr EGSDisplayToLetterbox(const LETTERBOX_COMPLETION *completion)
{
    FUNCTION_MARKER(0x800CDA34, "SCUS_942.40");
    EGSDisplayQueueInterrupt(&letterbox_from_timer, 0, (uintptr)completion);
    return iEGSDisplayToLetterbox(completion);
}

static intptr EGSDisplayFromLetterbox(const LETTERBOX_COMPLETION *completion)
{
    FUNCTION_MARKER(0x800CD9F4, "SCUS_942.40");
    EGSDisplayQueueInterrupt(&letterbox_to_timer, 0, (uintptr)completion);
    return iEGSDisplayFromLetterbox(completion);
}

intptr GameSysSetLetterBoxMode(sint32 mode)
{
    FUNCTION_MARKER(0x80016F90, "SCUS_942.40");
    uint32 phase;
    switch (mode)
    {
        case 0:
            InterfaceSetMode(1);
            return EGSDisplayFromLetterbox(&letterbox_complete);
        case 1:
            InterfaceSetMode(0);
            return EGSDisplayToLetterbox(&letterbox_complete);
        case 2:
            InterfaceSetMode(0);
            return EGSDisplayToLetterbox(0);
        case 3:
            EGSDisplayFromLetterbox(0);
            phase = interface_control.phase;
            if (phase)
                return (sint32)phase;
            return InterfaceSetMode(1);
        default:
            return 3;
    }
}

sint32 letterbox_restore(void)
{
    sint32 action, reply;
    FUNCTION_MARKER(0x8001625C, "SCUS_942.40");
    reply = game_session.scripted;
    if (!game_session.scripted)
    {
        action = GameCameraGetAction();
        reply = action;
        if (action != 11)
            return GameSysSetLetterBoxMode(0);
    }
    return reply;
}

/* four cold slots are directly observed even before all views are active */
static VIEW cold_views[4] = {
    {.pool_next = &cold_views[1]},
    {.pool_next = &cold_views[2]},
    {.pool_next = &cold_views[3]},
    {0},
};

const VEC4 view_interface_offset = {
    .v = {0, 0, 0, 0}
};

const VEC4 view_overlay_offset = {
    .v = {0, 0, 0, 0}
};

PSX_RECT view_interface_rect = {
    .x = 0,
    .y = 0,
    .w = 384,
    .h = 240,
};

PSX_RECT view_overlay_rect = {
    .x = 0,
    .y = 0,
    .w = 384,
    .h = 240,
};

VIEW_REGISTRY views = {.first = cold_views, .last = &cold_views[3]};

VIEW *view_at(uint32 idx)
{
    VIEW *view = views.first;
    while (view && idx)
    {
        view = view->pool_next;
        --idx;
    }
    return view;
}

void view_reset(void)
{
    views.count = 0;
    for (VIEW *view = views.first; view; view = view->pool_next)
    {
        view->frame = NULL;
        view->rect = NULL;
        view->reference = NULL;
        view->scene = NULL;
        view->sprites = NULL;
        view->lines = NULL;
        view->primitives = NULL;
        view->render = (HD_VIEW){0};
    }
}

static void view_release(void)
{
    for (VIEW *item = views.first; item; item = item->pool_next)
    {
        render_view_ordering_release(item);
    }
    VIEW *view = cold_views[3].pool_next;
    while (view)
    {
        VIEW *next = view->pool_next;
        free(view);
        view = next;
    }
    for (uint32 idx = 0; idx < 4; ++idx)
    {
        cold_views[idx] = (VIEW){0};
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        cold_views[idx].pool_next = &cold_views[idx + 1];
    }
    views = (VIEW_REGISTRY){.first = cold_views, .last = &cold_views[3]};
}

sint32 view_set_projection(VIEW *view, sint32 angle)
{
    FUNCTION_MARKER(0x800CAD98, "SCUS_942.40");
    sint32 focal;
    sint32 status = EGSDisplayProjectionAngleToDistance(angle, &focal);
    if (!status)
        view->projection = (uint16)focal;
    return status;
}

sint32 view_create(const MATRIX *reference, const VEC3 *offset, uint16 projection, PSX_RECT *rect, uint8 layer, uint8 exponent, uint32 reserved, VIEW **out)
{
    FUNCTION_MARKER(0x800CB250, "SCUS_942.40");
    uint16 idx = views.count;
    VIEW *view = view_at(idx);
    if (!view)
    {
        view = calloc(1, sizeof(*view));
        if (!view)
            return 3;
        views.last->pool_next = view;
        views.last = view;
    }
    views.count = (uint16)(idx + 1);
    sint32 result = frame_create(&view->frame);
    if (result)
        return result;
    view->share_mode = -1;
    view->projection = projection;
    view->render = (HD_VIEW){0};
    view->layer = layer;
    view->rect = rect;
    view->ordinal = (uint8)idx;
    view->ot_exponent = exponent;
    view->flags = 0;
    view->scene = NULL;
    view->sprites = NULL;
    view->lines = NULL;
    view->primitives = NULL;
    view->reference = NULL;
    view->clear.b = 0;
    view->clear.g = 0;
    view->clear.r = 0;
    view->fog_requested = 0;
    view->ambient.r = 128;
    view->ambient.g = 128;
    view->ambient.b = 128;
    gs_get_screen_matrix(&view->sdk_view.view);
    GsInitCoordinate2(NULL, &view->coordinate);
    FRAME *frame = view->frame;
    view->sdk_view.super = &view->coordinate;
    VEC3 pos;
    frame_get_position(&frame->world, reference, &pos);
    pos.v[0] = (uint32)pos.v[0] + (uint32)offset->v[0];
    pos.v[1] = (uint32)pos.v[1] + (uint32)offset->v[1];
    pos.v[2] = (uint32)pos.v[2] + (uint32)offset->v[2];
    VEC3 translated;
    translated.v[0] = pos.v[0];
    translated.v[1] = pos.v[1];
    translated.v[2] = pos.v[2];
    frame_set_position(view->frame, reference, &translated);
    *out = view;
    return 0;
}

sint32 view_project_point(const VEC3 *pos, VIEW *view, VEC3 *out)
{
    FUNCTION_MARKER(0x800CB424, "SCUS_942.40");
    uint16 width, height;
    MATRIX camera_matrix, inverse = {0};
    EGSDeviceGraphicsGetResolution(&width, &height);
    frame_get_matrix(view->frame ? &view->frame->world : NULL, NULL, &camera_matrix);
    EGSMath_MatrixInvert(&camera_matrix, &inverse);
    EGSGeometry_TransformPoint(pos, &inverse, out);
    if ((sint16)width == 0)
        return 7;
    sint32 depth = out->v[2];
    if (!depth)
        return 7;
    sint32 x_ratio = EGSMathFIXDiv(out->v[0], depth);
    sint32 x = EGSMathFIXMul(x_ratio, view->projection);
    out->v[0] = x;
    sint32 y_ratio = EGSMathFIXDiv(out->v[1], out->v[2]);
    out->v[1] = EGSMathFIXMul((sint32)((uint32)y_ratio * ((uint32)(sint32)(sint16)height << 2)) / (3 * (sint16)width), view->projection);
    return 1;
}

void view_set_reference(ANIMATION *reference)
{
    FUNCTION_MARKER(0x800CB554, "SCUS_942.40");
    view_at(0)->reference = reference;
}

sint32 view_request_fog(VIEW *view)
{
    FUNCTION_MARKER(0x800CB570, "SCUS_942.40");
    view->fog_requested = 1;
    return 0;
}

sint32 view_set_fog_color(VIEW *view, const CVECTOR *colour)
{
    FUNCTION_MARKER(0x800CB580, "SCUS_942.40");
    uint8 component = colour->r;
    view->clear.r = component;
    view->fog.r = component;
    component = colour->g;
    view->clear.g = component;
    view->fog.g = component;
    component = colour->b;
    view->clear.b = component;
    view->fog.b = component;
    return 0;
}

void view_flush(VIEW *view)
{
    FUNCTION_MARKER(0x800CDAF0, "SCUS_942.40");
    EGSListFlush(&view->scene);
    EGSListFlush(&view->sprites);
    EGSListFlush(&view->lines);
    EGSListFlush(&view->primitives);
}

sint32 EGSDisplayDeleteAnim(VIEW *owner, ANIMATION *anim)
{
    FUNCTION_MARKER(0x800C8218, "SCUS_942.40");
    if (owner->share_mode)
        return 0;
    if (!anim)
        return 1;
    if (!anim->scene_node)
        return 0;
    if (anim->master->flags & 0x00400000)
    {
        for (;;)
        {
            ANIMATION_TRACK *entry = EGSDisplayGetHA(anim, -1);
            if (!entry)
                break;
            EGSDisplayHAStop(anim, entry->id);
        }
    }
    EGSListRemove(&owner->scene, anim->scene_node);
    anim->scene_node = NULL;
    return 0;
}

sint32 EGSDisplayAddAnim(VIEW *owner, ANIMATION *anim)
{
    FUNCTION_MARKER(0x800C818C, "SCUS_942.40");
    if (owner->share_mode)
        return 0;
    if (!anim)
        return 1;
    if (anim->scene_node)
        return 0;
    if ((anim->master->flags & 0x02400000) == 0x00400000)
    {
        anim->flags[0] |= 0x10;
    }
    anim->scene_node = EGSListAdd(&owner->scene, anim);
    return 0;
}

sint32 GSAddAnim(ANIMATION *anim)
{
    VIEW *secondary;
    FUNCTION_MARKER(0x80081DBC, "SCUS_942.40");
    secondary = sniper_camera.view;
    EGSDisplayAddAnim(game_camera.view, anim);
    if (player_aim.mode == 2)
        return EGSDisplayAddAnim(secondary, anim);
    return 2;
}

sint32 GSDeleteAnim(ANIMATION *anim)
{
    VIEW *secondary;
    FUNCTION_MARKER(0x80081E20, "SCUS_942.40");
    secondary = sniper_camera.view;
    EGSDisplayDeleteAnim(game_camera.view, anim);
    if (anim->scene_node)
        return EGSDisplayDeleteAnim(secondary, anim);
    return 0;
}

sint32 EGSDisplayProjectionAngleToDistance(sint32 angle, sint32 *out)
{
    FUNCTION_MARKER(0x800CACF0, "SCUS_942.40");
    uint16 width, height;
    sint32 tangent;
    sint32 half_angle;
    sint32 status;
    if (angle >= 2048)
        return 1;
    EGSDeviceGraphicsGetResolution(&width, &height);
    if (angle < 0)
        half_angle = 0 - (uint32)((sint32)(0 - (uint32)angle) >> 1);
    else
        half_angle = angle >> 1;
    status = EGSMath_ValueTan(half_angle, &tangent);
    if (status)
        return status;
    *out = EGSMathFIXDiv((sint16)width / 2, tangent);
    return 0;
}

sint32 EGSDisplayAddMovie(VIEW *view)
{
    FUNCTION_MARKER(0x800C7A58, "SCUS_942.40");
    if (view->flags & 2)
        return 29;
    view->flags = (uint16)(view->flags | 2);
    return 0;
}

void EGSDisplayTransformWorldToScreen(const VEC3 *pos, VEC3 *scr_ret)
{
    FUNCTION_MARKER(0x800C6EAC, "SCUS_942.40");
    sint32 y = pos->u[1];
    uint32 x = pos->u[0];
    if (y == -2147483647 - 1)
        arithmetic_fault(0x800C6EAC, 0x800C6EB4);
    xport_gte_write_data(0, (0u - y) << 16 | x & 0xFFFF);
    xport_gte_write_data(1, pos->u[2]);
    xport_gte_execute(0x180001);
    sint32 sxy = xport_gte_read_data(14);
    uint32 depth = xport_gte_read_data(19);
    scr_ret->u[2] = depth;
    scr_ret->u[1] = -(sxy >> 16);
    scr_ret->u[0] = (sint32)(sint16)sxy;
}
