#include "game.h"

#include "render.h"

#include "graphics.h"

#include "emd.h"
#include "hmd.h"
#include "interface.h"
#include "psx_gpu.h"
#include "render.h"
#include "system.h"
#include "particle.h"

static sint32 iEGSDisplaySort(VIEW *view, sint8 update);
static sint32 EGSDisplayDraw(void);

enum
{
    FRAME_STATISTICS_HISTORY_COUNT = 100
};

typedef struct
{
    uint32 interval_start_tick;
    uint32 published_frames;
    uint32 interval_frames;
    uint32 total_frames;
    uint32 history_index;
    uint32 history_ticks[FRAME_STATISTICS_HISTORY_COUNT];
} FRAME_STATISTICS;

static FRAME_STATISTICS frame_statistics;

static uint32 frame_statistics_tick(uint32 idx)
{
    if (idx >= FRAME_STATISTICS_HISTORY_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: frame history index %u is outside the native ring\n", idx));
        abort();
    }
    return frame_statistics.history_ticks[idx];
}

RENDER_LIGHT_SNAPSHOT render_light_snapshot;

static RENDER_LIGHT *render_frame_light_slot(uint32 idx)
{
    if (idx >= render_light_snapshot.capacity)
    {
        uint64 count = (uint64)idx + 1;
        uint64 bytes = count * sizeof(*render_light_snapshot.lights);
        if (count > 0xFFFFFFFF || bytes > (size_t)-1)
            abort();
        void *buffer = realloc(render_light_snapshot.lights, (size_t)bytes);
        if (!buffer)
            abort();
        render_light_snapshot.lights = buffer;
        render_light_snapshot.capacity = (uint32)count;
    }
    return &render_light_snapshot.lights[idx];
}

void render_frame_lights_release(void)
{
    free(render_light_snapshot.lights);
    render_light_snapshot = (RENDER_LIGHT_SNAPSHOT){0};
}

RENDER_FRAME render_frame = {
    .build_index = 1,
    .alternate_view_pending = 1,
    .sort_level = 0xFFFFFFFF,
};
RENDER_FOG render_fog = {.configured_parameters = 0x000107FF};
GsF_LIGHT render_reference_light;
const GsF_LIGHT render_scene_light = {2400, 0, 2400, 0, 0, 0, 0};
static const GsF_LIGHT render_vertical_light = {0, -4095, 0, 0, 0, 0, 0};

uint32 EGSDisplaySort(uint32 enabled, sint32 elapsed)
{
    FUNCTION_MARKER(0x800C973C, "SCUS_942.40");
    uint8 paused = (uint8)view_at(0)->flags & 2;
    uint16 initial_views = views.count;
    uint8 active = enabled;
    uint8 timeout = initial_views >= 3 ? (uint8)view_at(3)->flags & 1 : 0;
    ANIMATION *anim = active ? view_at(0)->reference : NULL;
    LIST_NODE *node;
    FLASHLIGHT *light;
    uint32 prev_present, watchdog_stamp, light_y, ordered, flash_sample, delay_sample;
    VIEW *view;
    sint32 view_idx, build_idx, fog_ordering, available, prim_count, submitted, capacity;
    if (render_packets.timeout != timeout && initial_views >= 3)
    {
        render_packets_set_timeout(timeout);
        graphics_sync(0);
    }
    watchdog_stamp = device_watchdog.tick;
    render_frame.scene_tick = elapsed;
    emd_subdivision.count = 0;
    render_frame.diagnostic[0] = 0;
    render_frame.packets_exhausted = 0;
    render_frame.scene_enabled = active;
    device_watchdog.sort_tick = watchdog_stamp;
    if (anim)
    {
        VECTOR dir, side, up = {0, 4096, 0, 0};
        dir.vx = anim->frame->world.m[0][2];
        dir.vy = anim->frame->world.m[1][2];
        dir.vz = anim->frame->world.m[2][2];
        dir.vy = 0;
        OuterProduct12(&dir, &up, &side);
        render_reference_light.vx = side.vx;
        render_reference_light.vy = side.vy;
        render_reference_light.vz = side.vz;
        GsSetFlatLight(0, &render_vertical_light);
        GsSetFlatLight(1, &render_reference_light);
        GsSetFlatLight(2, &render_vertical_light);
    }
    if (!paused)
    {
        EGSDisplayCheckInterruptQueue(active);
        paused = (uint8)view_at(0)->flags & 2;
    }
    GsSetWorkBase(render_packet_frame(render_frame.build_index));
    if (!paused)
    {
        node = flashlights;
        render_light_snapshot.count = 0;
        render_light_snapshot.selected_index = -1;
        while (node)
        {
            sint32 x, z;
            uint16 angle;
            uint32 idx;
            light = node->value;
            x = light->matrix->m[0][2];
            (void)light->matrix->m[1][2];
            z = light->matrix->m[2][2];
            if (light->flags & 1)
            {
                x = -x;
                z = -z;
                render_light_snapshot.selected_index = (sint16)(uint16)render_light_snapshot.count;
            }
            angle = ratan2(z, x);
            idx = render_light_snapshot.count;
            RENDER_LIGHT *dst = render_frame_light_slot(idx);
            dst->position.v[0] = ((uint32)light->matrix->t[0]);
            light_y = light->matrix->t[1];
            render_light_snapshot.count = idx + 1;
            dst->position.v[1] = light_y;
            dst->position.v[2] = ((uint32)light->matrix->t[2]);
            dst->position.v[1] = 0 - ((uint32)dst->position.v[1]);
            dst->heading = (sint16)angle;
            dst->red_tint = light->mask == 255;
            node = node->next;
        }
        if (texture_animations && active)
            EGSDisplayRunTextureAnimations();
        if (render_frame.alternate_view_pending)
        {
            gs_get_screen_matrix(&render_matrices.alternate_view.view);
            render_frame.alternate_view_pending = 0;
            GsInitCoordinate2(NULL, &render_matrices.alternate_coordinate);
            render_matrices.alternate_view.super = &render_matrices.alternate_coordinate;
        }
    }
    for (view_idx = views.count - 1; view_idx >= 0; --view_idx)
    {
        view = view_at(view_idx);
        if (view_idx && view->flags & 1)
        {
            view->frame->world = view_at(0)->frame->world;
        }
        if (view->share_mode > 0)
        {
            view->scene = view_at(0)->scene;
            view->sprites = view_at(0)->sprites;
            view->primitives = view_at(0)->primitives;
        }
        ordered = view->ordering_enabled;
        render_frame.ordering_index = (uint16)(sint32)((sint16)(uint16)((uint16)render_frame.build_index + 2 * (uint32)((uint8)view->ordinal)));
        if (!ordered)
            continue;
        views.current_index = (uint16)view_idx;
        if (!paused)
        {
            node = flashlights;
            while (node)
            {
                light = node->value;
                MATRIX matrix = *light->matrix;
                if (light->flags & 1)
                {
                    for (uint32 column = 0; column < 3; column += 2)
                    {
                        for (uint32 row = 0; row < 3; ++row)
                        {
                            matrix.m[row][column] = (sint16)(0u - (uint16)matrix.m[row][column]);
                        }
                    }
                }
                render_matrices.alternate_coordinate.flg = 0;
                render_matrices.alternate_coordinate.coord = matrix;
                GsSetView2(&render_matrices.alternate_view);
                light->cached_view = *gs_get_view_matrix();
                node = node->next;
            }
        }
        if (paused && (view != view_at(1) || !(view_at(1)->flags & 4)))
            continue;
        if (view->flags & 1)
        {
            graphics_idle();
            GsClearOtNative(0, 0, render_view_ordering((sint16)render_frame.ordering_index));
        }
        if (view->share_mode >= 0)
        {
            SetGeomScreen(view->projection);
            view->coordinate.flg = 0;
            view->coordinate.coord = view->frame->world;
            GsSetView2(&view->sdk_view);
            if (flashlights || (sint32)display_flash.remaining > 0 || view->flags & 16)
            {
                render_matrices.fog_view = *gs_get_view_matrix();
            }
            render_fog.active_parameters = render_fog.configured_parameters;
            GsSetLightMode(1);
            GsSetFogParam(&view_at(0)->fog);
        }
        EGSDisplaySetGTEAmbient((uint32)view->ambient.r << 4, (uint32)view->ambient.g << 4, (uint32)view->ambient.b << 4);
        if (view->flags & 1)
            iEGSDisplaySort(view, (sint8)active);
    }
    build_idx = render_frame.build_index;
    GsNativeOT *frame_ordering = render_frame_ordering(build_idx);
    available = render_packet_available(build_idx);
    graphics_idle();
    GsClearOtNative(0, 0, frame_ordering);
    if (render_frame.scene_tick < 8 || available >= 101)
        EGSDisplaySortFade(frame_ordering->org, render_frame.present_index, &render_frame.scene_tick);
    if (!paused && render_frame.fog_scrim_enabled && render_frame.scene_enabled && available >= 5201)
    {
        uint32 alternate = (uint8)view_at(0)->flags & 16;
        const SVECTOR *vertices;
        const uint32 *colours = alternate ? fog_scrim.alternate_colours : fog_scrim.base_colours;
        if (!colours)
        {
            colours = fog_scrim.base_colours;
        }
        vertices = fog_scrim.base_vertices;
        EGSDisplaySortFogScrim(vertices, colours, ((uint32)fog_scrim.blend), 0, frame_ordering, 0);
        if (fog_scrim.effect_colours && render_frame.fog_flash_pending)
        {
            render_frame.fog_flash_pending = 0;
            colours = alternate ? fog_scrim.alternate_effect_colours : fog_scrim.effect_colours;
            if (!colours)
                colours = fog_scrim.effect_colours;
            fog_ordering = (sint16)render_frame.ordering_index;
            vertices = fog_scrim.effect_vertices;
            EGSDisplaySortFogScrim(vertices, colours, 4, 2047, render_view_ordering(fog_ordering), 1);
            flashlight_init(&fog_flashlight);
            flashlight_set_matrix(&fog_flashlight, &view_at(0)->frame->world, 0);
            flash_sample = randPSX();
            flashlight_set_params(&fog_flashlight, flash_sample % 30 + 60, 31, 31);
            flashlight_on(&fog_flashlight);
            delay_sample = randPSX();
            EGSDisplayQueueInterrupt(&scus_942_40_PlayerFailMission_timer, delay_sample % 2 + 2, 0);
        }
    }
    if (render_frame.scene_tick != 0x7FFFFFFF)
    {
        EGSDisplaySubdividePolys();
    }
    if (render_frame.scene_tick < 60)
    {
        prim_count = (sint16)render_packets.primitive_capacity;
        render_frame.submitted_primitives = (uint16)(prim_count >= 10000 ? 9999 : prim_count);
    }
    else
    {
        sint32 used = (sint32)render_packets.frame_bytes - render_packet_available(render_frame.build_index);
        render_frame.submitted_primitives = (uint16)(used / 40);
    }
    prev_present = (uint16)render_frame.present_index;
    render_frame.present_index = (uint32)((uint16)render_frame.build_index);
    render_frame.build_index = prev_present;
    if (!paused && view_at(0)->ordering_enabled)
    {
        video_sync(1);
        graphics_sync(0);
        if (view_at(0)->flags & 16)
            infrared_sort_trails();
    }
    if (paused)
    {
        anim = view_at(0)->reference;
        if (anim)
        {
            anim->faces = NULL;
            anim = view_at(0)->reference;
            anim->flags[2] = (uint8)(anim->flags[2] & 253);
        }
        graphics_sync(0);
        video_sync(0);
        EGSDeviceRender();
        return 1;
    }
    render_frame.last_present_vblank = video_sync(-1);
    if (timeout)
    {
        submitted = (sint16)render_frame.submitted_primitives;
        capacity = (sint16)render_packets.primitive_capacity;
    }
    if (timeout && submitted >= capacity)
    {
        aim_cancel();
        view_at(3)->flags = (uint16)(view_at(3)->flags & 65534);
        graphics_sync(0);
    }
    else
        EGSDeviceRender();
    render_frame.effect_tick += 1;
    return 0;
}

uint32 EGSDeviceRender(void)
{
    uint32 frames, cursor, ticks, total, idx, elapsed, pal;
    FUNCTION_MARKER(0x800D769C, "SCUS_942.40");
    frames = frame_statistics.interval_frames;
    cursor = frame_statistics.history_index;
    ++frames;
    frame_statistics.interval_frames = frames;
    total = frame_statistics.total_frames;
    ++cursor;
    frame_statistics.history_index = cursor;
    frame_statistics.total_frames = total + 1;
    if (cursor == FRAME_STATISTICS_HISTORY_COUNT)
        frame_statistics.history_index = 0;
    idx = frame_statistics.history_index;
    ticks = device_periodic.ticks;
    frame_statistics.history_ticks[idx] = ticks;
    elapsed = device_periodic.ticks - frame_statistics.interval_start_tick;
    pal = GetVideoMode();
    if (elapsed >= (pal ? 50 : 60u))
    {
        ticks = device_periodic.ticks;
        frames = frame_statistics.interval_frames;
        frame_statistics.interval_frames = 0;
        frame_statistics.interval_start_tick = ticks;
        frame_statistics.published_frames = frames;
    }
    return EGSDisplayDraw();
}

static uint32 EGSDeviceFrameRateLastNFrames(sint16 samples)
{
    FUNCTION_MARKER(0x800D8A70, "SCUS_942.40");
    uint32 idx = frame_statistics.history_index;
    uint32 prev = idx - samples;
    uint32 end = frame_statistics_tick(idx);
    uint32 rate = GetVideoMode() ? 50 : 60;
    if ((sint32)prev < 0)
        prev += FRAME_STATISTICS_HISTORY_COUNT;
    uint32 start = frame_statistics_tick(prev);
    uint32 elapsed = end - start;
    uint32 scaled = samples * rate;
    if (!elapsed)
        xport_mips_break(7);
    uint32 fps = scaled / elapsed;
    uint32 limit = rate >> 1;
    return fps > limit ? limit : fps;
}

uint32 EGSDisplayReinitCameras(void)
{
    FUNCTION_MARKER(0x800CCB40, "SCUS_942.40");
    view_reset();
    animation_prim_budget = 0;
    display_interrupts.head = NULL;
    texture_animations = NULL;
    flashlights = NULL;
    display_flash.remaining = 0;
    point_lighting.sources = NULL;
    render_frame.fog_scrim_enabled = 0;
    screen_fade.step = 0;
    screen_fade.opacity = 0;
    screen_fade.callback = NULL;
    for (sint32 idx = DISPLAY_INTERRUPT_COUNT - 1; idx >= 0; --idx)
    {
        display_interrupts.timers[idx].callback = 0;
    }
    point_lighting.prepared_count = 0;
    camera_face_animation.sort_mode = 0;
    camera_face_animation.faces = NULL;
    animation_masters_reset();
    InitGabeDamage();
    InitImages();
    return InitDamagePolys();
}

void render_set_sort_level(sint32 level)
{
    FUNCTION_MARKER(0x800C7940, "SCUS_942.40.DEP");
    render_frame.sort_level = level;
}

sint32 EGSDisplayGetFuzzyFoggedOutDistance(void)
{
    FUNCTION_MARKER(0x800CDAB0, "SCUS_942.40");
    uint32 near_depth = render_fog.configured_parameters & 0xFFFF;
    if (near_depth >= 4096)
        return 15000;
    uint32 far_depth = near_depth + ((4096 - near_depth) >> ((render_fog.configured_parameters >> 16) - 1 & 31));
    return far_depth + (far_depth >> 3);
}

void EGSDisplaySetTerrainFog(sint16 depth, sint32 strength)
{
    FUNCTION_MARKER(0x800CB5B8, "SCUS_942.40.DEP");
    render_fog.configured_parameters = ((uint32)strength << 16) + depth;
}

static uint8 render_screen_visual(const void *visual)
{
    return particle_visual_owner(visual) == NULL && actor_shadow_render(visual) == NULL && interface_cursor_history(visual) == NULL;
}

static sint32 iEGSDisplaySort(VIEW *view, sint8 update)
{
    LIST_NODE *sprites, *primitives, *lines;
    uint32 limit;
    uint8 *end;
    LIST_NODE *scene;
    uint32 depth, payload_words, flags, opcode, packet_words;
    sint32 build_idx, ordering_idx, scene_tick;
    uint8 skip = 0;
    FUNCTION_MARKER(0x800C84F4, "SCUS_942.40");
    sprites = view->sprites;
    primitives = view->primitives;
    lines = view->lines;
    build_idx = render_frame.build_index;
    view->draw_count = (uint16)0;
    view->object_count = (uint16)0;
    end = (uint8 *)render_packet_frame(build_idx) + render_packets.frame_bytes;
    limit = 1u << ((uint32)view->ot_exponent & 31);
    scene_tick = render_frame.scene_tick;
    scene = view->scene;
    render_frame.geometry_draw_count = 0;
    render_packets.submission_end = end;
    if (scene_tick < 2 || !(uint8)view->ordinal && view_at(3)->flags & 1)
        skip = 1;
    while (sprites && !skip)
    {
        uint32 *work = GsGetWorkBase();
        SPRITE *spr = sprites->value;
        if ((uintptr)end < (uintptr)work + 64)
        {
            render_frame.packets_exhausted = 1;
            break;
        }
        render_packet_require_output(work, 64);
        if (spr->depth >= limit)
            spr->depth = limit - 1;
        if (spr->image.tpage < 32)
        {
            if (hd_native() && !render_screen_visual(spr))
            {
                hd_sprite(view, &spr->image, render_view_ordering((sint16)render_frame.ordering_index), spr->depth);
            }
            else if ((uint8)view->ordinal == 1)
            {
                ordering_idx = (sint16)render_frame.ordering_index;
                depth = (uint16)spr->depth;
                GsSortFastSpriteNative(&spr->image, render_view_ordering(ordering_idx), (uint16)depth);
            }
            else
            {
                work[0] = 0x01000000;
                ordering_idx = (sint16)render_frame.ordering_index;
                work[1] = 0xE1000200;
                depth = spr->depth;
                RENDER_OT_TARGET target = {render_view_ordering(ordering_idx), 0};
                AddPrim(render_ordering_slot(&target, (sint32)(4 * depth)), work);
                depth = (uint16)spr->depth;
                ordering_idx = (sint16)render_frame.ordering_index;
                GsSetWorkBase(work + 2);
                GsSortSpriteNative(&spr->image, render_view_ordering(ordering_idx), (uint16)depth);
            }
        }
        if (render_screen_visual(spr))
        {
            hd_ui_span(view, work, GsGetWorkBase(), interface_anchor(spr));
        }
        else if (spr->image.tpage < 32 && GsGetWorkBase() > work + ((uint8)view->ordinal == 1 ? 0 : 2))
        {
            hd_effect_packet(view, spr, (uint8)view->ordinal == 1 ? work : work + 2);
        }
        sprites = sprites->next;
    }
    if (!(view->flags & 2) && scene)
    {
        if (!(uint8)view->ordinal)
            InitPointSources(view->reference);
        if (update)
            SortHMDs(view, scene, (sint16)render_frame.ordering_index);
        if (!(uint8)view->ordinal)
            FinalizePointSources();
        SortEMDs(view, scene, (sint16)render_frame.ordering_index);
        /* native call frames replace the original scratchpad stack switch */
        SortGs(view, scene, render_frame.ordering_index);
    }
    view->draw_count = (uint16)(view->draw_count + render_frame.geometry_draw_count);
    while (lines)
    {
        uint32 *work = GsGetWorkBase();
        RENDER_GLINE *line = lines->value;
        if ((uintptr)end < (uintptr)work + 32)
        {
            render_frame.packets_exhausted = 1;
            break;
        }
        render_packet_require_output(work, 32);
        ordering_idx = (sint16)render_frame.ordering_index;
        GsSortGLineNative(&line->image, render_view_ordering(ordering_idx), 1);
        hd_ui_span(view, work, GsGetWorkBase(), 0);
        lines = lines->next;
    }
    uint32 *work = GsGetWorkBase();
    while (primitives && !skip)
    {
        RENDER_PRIMITIVE *prim = primitives->value;
        payload_words = render_prim_words(prim);
        flags = render_prim_flags(prim);
        opcode = flags >> 24 & 0xFD;
        packet_words = payload_words + 1;
        if ((uintptr)end < (uintptr)work + 40)
        {
            render_frame.packets_exhausted = 1;
            break;
        }
        if ((payload_words != 2 || opcode == 104) && (payload_words != 3 || opcode == 64) && (payload_words != 6 || opcode == 48) && (payload_words != 4 || opcode == 32 || opcode == 80) && opcode && payload_words && !(opcode & 128))
        {
            if (packet_words > sizeof(prim->packet) / sizeof(uint32))
                abort();
            uint32 required = packet_words * sizeof(uint32);
            if ((flags & 0x06000000) == 0x02000000)
                required += 8;
            if ((uintptr)work > (uintptr)end || required > (uintptr)end - (uintptr)work)
            {
                render_frame.packets_exhausted = 1;
                break;
            }
            uint8 screen = render_screen_visual(prim);
            uint8 native = hd_native() && !screen;
            render_packet_require_output(work, native ? 4 : packet_words * sizeof(uint32));
            if (prim->depth >= limit)
                prim->depth = limit - 1;
            ordering_idx = (sint16)render_frame.ordering_index;
            depth = prim->depth;
            RENDER_OT_TARGET target = {render_view_ordering(ordering_idx), 0};
            if (native)
            {
                hd_anchor(work, target.table, depth);
            }
            else
            {
                memcpy(work, &prim->packet, packet_words * sizeof(uint32));
                AddPrim(render_ordering_slot(&target, (sint32)(4 * depth)), work);
            }
            if (screen)
            {
                hd_ui_span(view, work, work + packet_words, interface_anchor(prim));
            }
            else
            {
                const HD_EFFECT_HISTORY *shadow = actor_shadow_render(prim);
                const HD_CURSOR *cursor = interface_cursor_history(prim);
                if (cursor)
                {
                    hd_cursor_packet(view, cursor, &prim->packet.line_f, work);
                }
                else if (shadow)
                {
                    if (!native)
                    {
                        hd_quad_packet(view, shadow, &prim->packet.ft4, work);
                    }
                }
                else
                {
                    hd_effect_packet(view, prim, work);
                }
            }
            work += native ? 1 : packet_words;
            if ((flags & 0x06000000) == 0x02000000)
            {
                sint32 blend = 0;
                if ((opcode == 40 || opcode == 56) && prim->blend != 4)
                    blend = prim->blend;
                uint16 page = GetTPage(2, blend, 0, 0);
                DR_MODE draw = {0};
                setDrawMode1(&draw, 0, 1, page);
                render_packet_require_output(work, 8);
                work[0] = draw.tag;
                work[1] = draw.code[0];
                uint32 *draw_packet = work;
                work += 2;
                depth = prim->depth;
                target.table = render_view_ordering((sint32)((sint16)render_frame.ordering_index));
                AddPrim(render_ordering_slot(&target, (sint32)(4 * depth)), draw_packet);
            }
        }
        else
        {
            memcpy(render_frame.diagnostic, "GPU ERR", 8);
        }
        primitives = primitives->next;
    }
    GsSetWorkBase(work);
    return 0;
}

static uint8 scanline(void)
{
    DISPENV env;
    if (!gpu_get_display_env(&env))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: Native GPU display environment is unavailable\n"));
        abort();
    }
    return (uint8)env.disp.y;
}

static sint32 EGSDisplayDraw(void)
{
    FUNCTION_MARKER(0x800CA7FC, "SCUS_942.40");
    GsNativeOT *frame_ordering = render_frame_ordering(render_frame.present_index);
    uint16 width, height;
    sint32 result;
    uint8 cleared = 0;
    ResetGraph(1);
    if (protected_watchdog.backoff == 0)
        watchdog_protect(graphics_swap_buffers, aim_cancel);
    else
        graphics_swap_buffers();
    EGSDeviceGraphicsGetResolution(&width, &height);
    SetDispMask(render_frame.scene_tick >= 8);
    if ((view_at(0)->flags & 2u) != 0)
    {
        result = movie_tick();
        if (result != 0)
            return result;
        if ((view_at(1)->flags & 4u) != 0)
        {
            sint16 ordering_idx = (sint16)((uint16)render_frame.present_index + 2u);
            graphics_draw(render_view_ordering(ordering_idx)->tag);
        }
    }
    else
    {
        uint8 page_y = scanline();
        uint32 layer;
        for (layer = 0; layer < 5; ++layer)
        {
            uint32 count = 0;
            VIEW *view = view_at(0);
            if (views.count == 0)
                continue;
            do
            {
                uint32 frame = (uint16)render_frame.present_index;
                sint16 ordering_idx = (sint16)(frame + 2 * (uint32)((uint8)view->ordinal));
                GsNativeOT *ordering = render_view_ordering(ordering_idx);
                PSX_RECT *rect;
                if (!view->ordering_enabled || view->layer != layer)
                    goto next_record;
                rect = view->rect;
                if (rect->w == 0 || rect->h == 0)
                    goto next_record;
                if (page_y == 0)
                {
                    if (rect->y < 240)
                        rect->y = (sint16)(rect->y + 240);
                    else
                    {
                        PSX_RECT *cur = view->rect;
                        cur->y = (sint16)((uint16)cur->y - 240u);
                    }
                }
                else if (rect->y >= 240)
                {
                    PSX_RECT *cur = view->rect;
                    cur->y = (sint16)((uint16)cur->y - 240u);
                }
                if ((view->flags & 1u) != 0)
                {
                    DR_AREA *packet = &view->draw_area[frame];
                    SetDrawArea(packet, view->rect);
                    uint32 *slot = ordering->tag;
                    if ((*slot & 0x00FFFFFFu) != gpu_packet_link((uintptr)packet))
                        AddPrim(slot, packet);
                    if (cleared == 0)
                    {
                        PSX_RECT bounds;
                        uint8 red, green, blue;
                        rect = view->rect;
                        bounds = *rect;
                        if (bounds.h != 240)
                        {
                            bounds.h = 240;
                            bounds.y = bounds.y < 240 ? 0 : 240;
                        }
                        if ((view->flags & 0x10u) != 0)
                        {
                            if (infrared.colour == infrared_filter_colour)
                            {
                                red = infrared.colour;
                                green = infrared.colour >> 8;
                                blue = infrared.colour >> 16;
                                goto clear;
                            }
                        }
                        red = view->clear.r;
                        green = view->clear.g;
                        blue = view->clear.b;
                    clear:
                        cleared = 1;
                        ClearImage(&bounds, red, green, blue);
                    }
                    else if ((view->flags & 8u) != 0)
                    {
                        struct
                        {
                            uint32 attribute;
                            uint16 x, y, width, height;
                            uint8 red, green, blue;
                        } box;

                        uint32 origin;
                        box.attribute = 0;
                        rect = view->rect;
                        origin = ((uint16)gs_projection_center()[0]);
                        box.x = rect->x - origin;
                        rect = view->rect;
                        if (rect->y >= 240)
                            rect->y = (sint16)(rect->y - 240);
                        rect = view->rect;
                        origin = ((uint16)gs_projection_center()[1]);
                        box.y = rect->y - origin;
                        box.width = view->rect->w;
                        box.height = view->rect->h;
                        box.red = view->clear.r;
                        box.green = view->clear.g;
                        box.blue = view->clear.b;
                        GsSortBoxFillNative(&box, ordering, (uint16)(ordering->count - 2));
                    }
                    graphics_draw(ordering->tag);
                }
            next_record:
                ++count;
                view = view->pool_next;
            } while (count < views.count);
        }
    }
    if ((view_at(0)->flags & 2u) == 0)
    {
        if (screen_fade.opacity != 0 || render_frame.fog_scrim_enabled != 0)
            graphics_draw(frame_ordering->tag);
    }
    return 0;
}

#include "mission.h"

enum
{
    HMD_ORDERING_COUNT = 6 * 2 * 2,
    HMD_ORDERING_TAGS = 256
};

static uint32 *hmd_ordering_storage;
static GsNativeOT hmd_ordering[HMD_ORDERING_COUNT];
static uint32 *frame_ordering_storage;
static GsNativeOT frame_ordering[2];

static void render_frame_ordering_init(void)
{
    graphics_idle();
    if (!frame_ordering_storage)
    {
        frame_ordering_storage = gpu_packet_alloc(8 * sizeof(uint32));
        if (!frame_ordering_storage)
            abort();
    }
    for (uint32 frame = 0; frame < 2; ++frame)
    {
        frame_ordering[frame] = (GsNativeOT){.org = frame_ordering_storage + frame * 4, .count = 4};
        GsClearOtNative(0, 0, &frame_ordering[frame]);
    }
}

GsNativeOT *render_frame_ordering(sint32 idx)
{
    if (idx < 0 || idx >= 2)
        abort();
    return &frame_ordering[idx];
}

sint32 EGSDisplayCameraMalloc(VIEW *view, sint32 packet_count)
{
    FUNCTION_MARKER(0x800CAED0, "SCUS_942.40");
    if (view->ordering_enabled)
        return 0;
    uint32 exponent = view->ot_exponent & 31;
    if (exponent > 19)
        abort();
    uint32 count = 1u << exponent;
    uint32 bytes = 2 * count * sizeof(uint32);
    graphics_idle();
    if (view->ordering_capacity != count)
    {
        gpu_packet_free(view->ordering_storage);
        view->ordering_storage = gpu_packet_alloc(bytes);
        if (!view->ordering_storage)
            abort();
        view->ordering_capacity = count;
    }
    if (!view->draw_area)
    {
        view->draw_area = gpu_packet_alloc(2 * sizeof(*view->draw_area));
        if (!view->draw_area)
            abort();
        memset(view->draw_area, 0, 2 * sizeof(*view->draw_area));
    }
    for (uint32 frame = 0; frame < 2; ++frame)
    {
        view->ordering[frame] = (GsNativeOT){.org = view->ordering_storage + frame * count, .count = count};
        GsClearOtNative(0, 0, &view->ordering[frame]);
    }
    view->ordering_enabled = view->ot_exponent != 0;
    if (packet_count > 0)
    {
        render_packets_configure((uint32)packet_count << 6, 1);
        mission_loading_text_begin();
    }
    return bytes;
}

uint32 EGSDisplayResetOTs(void)
{
    FUNCTION_MARKER(0x800CDB80, "SCUS_942.40");
    VIEW *view = views.first;
    for (uint32 idx = 0; idx < views.count; ++idx)
    {
        view->ordering_enabled = 0;
        view = view->pool_next;
    }
    return 0;
}

uint32 EGSDisplayInit(void)
{
    FUNCTION_MARKER(0x800C794C, "SCUS_942.40");
    EGSListInit();
    EGSHAnimationInit();
    for (VIEW *view = views.first; view; view = view->pool_next)
    {
        view->ordering_enabled = 0;
        for (uint32 frame = 0; frame < 2; ++frame)
        {
            if (view->ordering[frame].org)
            {
                GsClearOtNative(0, 0, &view->ordering[frame]);
            }
        }
    }
    render_frame_ordering_init();
    GsNativeOT *ordering = render_frame_ordering(render_frame.present_index);
    GsSortClearNative(0, 0, 0, ordering->tag);
    EGSDeviceRender();
    EGSDeviceRender();
    view_reset();
    VIEW *view = views.first;
    for (uint32 idx = 0; idx < 5 && view; ++idx)
    {
        view->ordering_enabled = 0;
        view = view->pool_next;
    }
    animation_prim_budget = 0;
    camera_face_animation.sort_mode = 0;
    camera_face_animation.faces = NULL;
    return 0;
}

sint32 HMDInitOT(void)
{
    FUNCTION_MARKER(0x800CFC08, "SCUS_942.40");
    uint32 bytes = HMD_ORDERING_COUNT * HMD_ORDERING_TAGS * sizeof(uint32);
    graphics_idle();
    if (!hmd_ordering_storage)
    {
        hmd_ordering_storage = gpu_packet_alloc(bytes);
        if (!hmd_ordering_storage)
            abort();
    }
    for (uint32 idx = 0; idx < HMD_ORDERING_COUNT; ++idx)
    {
        hmd_ordering[idx] = (GsNativeOT){.org = hmd_ordering_storage + idx * HMD_ORDERING_TAGS, .count = HMD_ORDERING_TAGS};
        GsClearOtNative(0, 0, &hmd_ordering[idx]);
    }
    return bytes;
}

GsNativeOT *render_hmd_ordering(sint32 idx)
{
    if (!hmd_ordering_storage || idx < 0 || idx >= HMD_ORDERING_COUNT)
        abort();
    return &hmd_ordering[idx];
}

uint32 *render_ordering_slot(const RENDER_OT_TARGET *target, sint32 offset)
{
    if (!target || !target->table || !target->table->org || offset & 3)
        abort();
    sint64 idx = (sint64)target->origin + offset / 4;
    if (idx < 0 || idx >= target->table->count)
        abort();
    return target->table->org + (uint32)idx;
}

GsNativeOT *render_view_ordering(sint32 idx)
{
    if (idx < 0)
        abort();
    VIEW *view = view_at((uint32)idx / 2);
    if (!view)
        abort();
    return &view->ordering[(uint32)idx & 1];
}

void render_view_ordering_release(VIEW *view)
{
    graphics_idle();
    gpu_packet_free(view->ordering_storage);
    gpu_packet_free(view->draw_area);
    view->ordering_storage = NULL;
    view->draw_area = NULL;
    view->ordering_capacity = 0;
    view->ordering_enabled = 0;
    memset(view->ordering, 0, sizeof(view->ordering));
}

void render_ordering_release(void)
{
    graphics_idle();
    for (VIEW *view = views.first; view; view = view->pool_next)
    {
        render_view_ordering_release(view);
    }
    gpu_packet_free(frame_ordering_storage);
    frame_ordering_storage = NULL;
    memset(frame_ordering, 0, sizeof(frame_ordering));
    gpu_packet_free(hmd_ordering_storage);
    hmd_ordering_storage = NULL;
    memset(hmd_ordering, 0, sizeof(hmd_ordering));
}

enum
{
    PACKET_TIMEOUT_DELTA = 8188,
    PACKET_ALTERNATE_BYTES = 0x4730
};

RENDER_PACKETS render_packets;

static sint32 subdiv(uint8 pass);
static uint32 midpoint_xy(uint32 xy0, uint32 xy1);
static uint32 midpoint_uv(uint32 uv0, uint32 uv1);
static uint32 midpoint_rgb(uint32 rgb0, uint32 rgb1);

static uint8 *render_packet_span(uint8 *begin, uint32 bytes)
{
    uintptr base = (uintptr)render_packets.storage;
    uintptr address = (uintptr)begin;
    if (!base || address < base || address - base > render_packets.storage_bytes || bytes > render_packets.storage_bytes - (uint32)(address - base))
        abort();
    return begin;
}

void render_packets_configure(uint32 frame_bytes, uint8 reversed)
{
    graphics_idle();
    emd_subdivision = (EMD_SUBDIVISION_QUEUE){0};
    emd_render.packet_limit = NULL;
    uint32 halves = reversed ? 3 : 2;
    if (!frame_bytes || frame_bytes & 7 || render_packets.reserved_half || frame_bytes > (0x600000u - 3u * PACKET_TIMEOUT_DELTA) / halves)
        abort();
    // include both timeout directions and the tail carved from the first frame
    uint32 bytes = halves * frame_bytes + 3u * PACKET_TIMEOUT_DELTA;
    GsSetWorkBase(NULL);
    if (render_packets.storage_bytes != bytes)
    {
        gpu_packet_free(render_packets.storage);
        render_packets.storage = gpu_packet_alloc(bytes);
        if (!render_packets.storage)
            abort();
        render_packets.storage_bytes = bytes;
    }
    uint8 *begin = render_packets.storage + PACKET_TIMEOUT_DELTA;
    infrared_reset_loans();
    render_packets.frame[0] = begin + (reversed ? frame_bytes : 0);
    render_packets.frame[1] = begin + (reversed ? 0 : frame_bytes);
    render_packets.frame_bytes = frame_bytes;
    render_packets.reservation_budget = frame_bytes;
    render_packets.submission_end = NULL;
}

void render_packet_require_output(uint32 *packet, uint32 bytes)
{
    uintptr address = (uintptr)packet;
    uintptr base = (uintptr)render_packets.storage;
    if (base && address >= base && address - base <= render_packets.storage_bytes && bytes <= render_packets.storage_bytes - (uint32)(address - base))
        return;
    for (uint32 frame = 0; frame < 2; ++frame)
    {
        base = (uintptr)render_packets.alternate[frame];
        if (base && address >= base && address - base <= PACKET_ALTERNATE_BYTES && bytes <= PACKET_ALTERNATE_BYTES - (uint32)(address - base))
            return;
    }
    abort();
}

uint32 *render_packet_frame(sint32 frame)
{
    if (frame < 0 || frame >= 2)
        abort();
    return (uint32 *)render_packet_span(render_packets.frame[frame], render_packets.frame_bytes);
}

sint32 render_packet_available(sint32 frame)
{
    uint8 *begin = (uint8 *)render_packet_frame(frame);
    uint8 *cursor = (uint8 *)GsGetWorkBase();
    render_packet_span(cursor, 0);
    uintptr end = (uintptr)begin + render_packets.frame_bytes;
    uintptr pos = (uintptr)cursor;
    sint64 remaining = pos <= end ? (sint64)(end - pos) : -(sint64)(pos - end);
    if (remaining < -2147483647 - 1 || remaining > 2147483647)
        abort();
    return (sint32)remaining;
}

void render_packets_set_timeout(uint8 timeout)
{
    if (render_packets.timeout == timeout)
        return;
    graphics_idle();
    sint32 delta = timeout ? -PACKET_TIMEOUT_DELTA : PACKET_TIMEOUT_DELTA;
    sint64 bytes = (sint64)render_packets.frame_bytes + delta;
    uintptr prev = (uintptr)render_packets.frame[1];
    uintptr next = delta < 0 ? prev - (uint32)-delta : prev + (uint32)delta;
    if (bytes <= 0 || bytes > 0x7FFFFFFF)
        abort();
    render_packet_span((uint8 *)next, (uint32)bytes);
    render_packet_span(render_packets.frame[0], (uint32)bytes);
    render_packets.frame[1] = (uint8 *)next;
    render_packets.frame_bytes = (uint32)bytes;
    render_packets.timeout = timeout;
}

uint32 EGSDisplayMalloc(sint32 bytes)
{
    FUNCTION_MARKER(0x800CB000, "SCUS_942.40");
    sint32 prim_count = (sint16)animation_prim_budget;
    mission_loading_text = (TEXT_GLYPH_BUFFER){0};
    uint32 used = hmd_projection_allocate(prim_count + 4);
    uint32 view_count = views.count;
    uint32 view_idx = 0;
    VIEW *view = views.first;
    while (view_idx < view_count)
    {
        if (view_idx == view_count - 1)
            used += HMDInitOT();
        used += EGSDisplayCameraMalloc(view, 0);
        view_count = views.count;
        ++view_idx;
        view = view->pool_next;
    }
    sint32 frame_bytes = (sint32)(bytes - used - 2048) >> 1;
    if (frame_bytes <= 0)
        abort();
    sint32 capacity = frame_bytes / 40;
    render_packets_configure(frame_bytes & 0xFFFFFFF8, 0);
    render_packets.timeout = 1;
    render_packets.primitive_capacity = (uint16)capacity;
    return capacity;
}

void *EGSDisplayPacketAreaMalloc(uint32 bytes)
{
    FUNCTION_MARKER(0x800CB118, "SCUS_942.40");
    graphics_sync(0);
    sint32 aligned = bytes + 8 & 0xFFFFFFF8;
    sint32 half = aligned >> 1;
    if (aligned <= 0 || (sint32)render_packets.frame_bytes < half || render_packets.reservation_budget < (uint32)half || render_packets.reserved_half)
        abort();
    uint32 remaining = render_packets.frame_bytes - half;
    uintptr base = (uintptr)render_packets.frame[0];
    uint8 *frame1 = (uint8 *)(base + remaining);
    uint8 *block = (uint8 *)(base + 2 * remaining);
    render_packet_span(frame1, remaining);
    render_packet_span(block, aligned);
    render_packets.reserved_half = half;
    render_packets.reservation_budget -= half;
    render_packets.frame_bytes = remaining;
    render_packets.frame[1] = frame1;
    memset(block, 0, (uint32)aligned);
    return block;
}

uint32 render_packets_reclaim(uint32 idle_result)
{
    uint32 pending = render_packets.reserved_half;
    if (!pending)
        return idle_result;
    uint32 bytes = render_packets.frame_bytes + pending;
    uint8 *frame1 = (uint8 *)((uintptr)render_packets.frame[0] + bytes);
    render_packet_span(frame1, bytes);
    infrared_reset_loans();
    render_packets.reserved_half = 0;
    render_packets.reservation_budget += pending;
    render_packets.frame_bytes = bytes;
    render_packets.frame[1] = frame1;
    return graphics_sync(0);
}

sint32 EGSDisplaySubdividePolys(void)
{
    FUNCTION_MARKER(0x800C964C, "SCUS_942.40");
    uint8 alternate = (uint8)view_at(3)->flags & 1;
    uint32 *saved = GsGetWorkBase();
    if (alternate)
    {
        sint32 frame = render_frame.present_index;
        if (frame < 0 || frame >= 2)
            abort();
        if (!render_packets.alternate[frame])
        {
            render_packets.alternate[frame] = gpu_packet_alloc(PACKET_ALTERNATE_BYTES);
            if (!render_packets.alternate[frame])
                abort();
        }
        GsSetWorkBase((uint32 *)render_packets.alternate[frame]);
        render_packets.submission_end = render_packets.alternate[frame] + PACKET_ALTERNATE_BYTES;
    }
    subdiv(1);
    if (alternate)
        GsSetWorkBase(saved);
    else
        subdiv(0);
    if (render_frame.packets_exhausted)
    {
        memcpy(render_frame.diagnostic, "SDPKFL", 7);
        return 6;
    }
    return 0;
}

void render_packets_release(void)
{
    graphics_idle();
    render_frame_lights_release();
    emd_subdivision = (EMD_SUBDIVISION_QUEUE){0};
    emd_render.packet_limit = NULL;
    GsSetWorkBase(NULL);
    infrared_reset_loans();
    gpu_packet_free(render_packets.storage);
    for (uint32 frame = 0; frame < 2; ++frame)
    {
        gpu_packet_free(render_packets.alternate[frame]);
    }
    render_packets = (RENDER_PACKETS){0};
    mission_loading_text = (TEXT_GLYPH_BUFFER){0};
}

void packet_split_gt4(uint32 *polygon, uint32 **cursor, const RENDER_OT_TARGET *ordering, uint32 depth_flags, const uint32 depths[4])
{
    uint32 *packet, *head;
    uint32 budget, uv[4], xy[4], rgb[4], uv02, uv13, xy02, xy13, rgb02, rgb13;
    uint32 *children[2];
    uint32 uv_clut, uv_page, child_uv[2][4], child_xy[2][4], child_rgb[2][4];
    uint32 child, v, link;
    FUNCTION_MARKER(0x800D7110, "SCUS_942.40");
    budget = polygon_checked_add(depth_flags, -1, 0x800D715C);
    if (!((uint8)(polygon[1] >> 24) & 8))
        return;
    packet = *cursor;
    if ((uintptr)packet > (uintptr)render_packets.submission_end || (uintptr)render_packets.submission_end - (uintptr)packet < 104)
    {
        render_frame.packets_exhausted = 1;
        return;
    }
    render_packet_require_output(packet, 104);
    polygon[0] &= 0xFFFFFF;
    uv[0] = (uint16)polygon[3];
    uv[1] = (uint16)polygon[6];
    uv[2] = (uint16)polygon[9];
    uv[3] = (uint16)polygon[12];
    uv02 = midpoint_uv(uv[2], uv[0]);
    uv13 = midpoint_uv(uv[1], uv[3]);
    uv_clut = polygon[3];
    uv_page = polygon[6];
    children[0] = packet;
    children[1] = packet + 13;
    child_uv[0][0] = uv_clut & 0xFFFF0000 | uv[0];
    child_uv[0][1] = uv_page & 0xFFFF0000 | uv[1];
    child_uv[0][2] = uv02;
    child_uv[0][3] = uv13;
    child_uv[1][0] = uv_clut & 0xFFFF0000 | uv02;
    child_uv[1][1] = uv_page & 0xFFFF0000 | uv13;
    child_uv[1][2] = uv[2];
    child_uv[1][3] = uv[3];
    for (child = 0; child < 2; ++child)
    {
        for (v = 0; v < 4; ++v)
        {
            children[child][3 + 3 * v] = child_uv[child][v];
        }
    }
    xy[0] = polygon[2];
    xy[1] = polygon[5];
    xy[2] = polygon[8];
    xy[3] = polygon[11];
    xy02 = midpoint_xy(xy[2], xy[0]);
    xy13 = midpoint_xy(xy[1], xy[3]);
    rgb[0] = polygon[1];
    rgb[1] = polygon[4];
    rgb[2] = polygon[7];
    rgb[3] = polygon[10];
    rgb02 = midpoint_rgb(rgb[0], rgb[2]);
    rgb13 = midpoint_rgb(rgb[1], rgb[3]);
    child_xy[0][0] = xy[0];
    child_xy[0][1] = xy[1];
    child_xy[0][2] = xy02;
    child_xy[0][3] = xy13;
    child_xy[1][0] = xy02;
    child_xy[1][1] = xy13;
    child_xy[1][2] = xy[2];
    child_xy[1][3] = xy[3];
    child_rgb[0][0] = rgb[0] & 0xF7FFFFFF | 0x08000000;
    child_rgb[0][1] = rgb[1];
    child_rgb[0][2] = rgb02;
    child_rgb[0][3] = rgb13;
    child_rgb[1][0] = rgb02 & 0xF7FFFFFF | 0x08000000;
    child_rgb[1][1] = rgb13;
    child_rgb[1][2] = rgb[2];
    child_rgb[1][3] = rgb[3];
    for (child = 0; child < 2; ++child)
    {
        for (v = 0; v < 4; ++v)
        {
            packet[1 + 3 * v] = child_rgb[child][v];
            packet[2 + 3 * v] = child_xy[child][v];
        }
        head = render_ordering_slot(ordering, depths[child] & 0xFFFC);
        link = *head;
        packet[0] = link;
        packet[0] = packet[0] & 0xFFFFFF | 0x0C000000;
        *head = gpu_packet_link((uintptr)packet);
        *head &= 0xFFFFFF;
        packet += 13;
    }
    *cursor = packet;
    hd_packet_split(polygon, children, 2, 1);
    if (budget & 0xFF)
    {
        for (child = 0; child < 2; ++child)
        {
            packet_split_gt4(children[child], cursor, ordering, budget, depths);
        }
    }
}

sint32 polygon_oversized(uint32 fourth_sxy, uint32 triangle)
{
    sint32 coords[4], lo, hi, tall;
    uint32 idx, count;
    FUNCTION_MARKER(0x800D5824, "SCUS_942.40");
    coords[0] = (sint32)xport_gte_read_data(12) >> 16;
    coords[1] = (sint32)xport_gte_read_data(13) >> 16;
    coords[2] = (sint32)xport_gte_read_data(14) >> 16;
    coords[3] = (sint32)fourth_sxy >> 16;
    count = triangle ? 3 : 4;
    lo = hi = coords[0];
    for (idx = 1; idx < count; ++idx)
    {
        if (coords[idx] >= hi)
            hi = coords[idx];
        if (lo >= coords[idx])
            lo = coords[idx];
    }
    if (lo > 120 || hi < -120)
        return 0;
    tall = hi - lo >= 351;
    coords[0] = (sint16)xport_gte_read_data(12);
    coords[1] = (sint16)xport_gte_read_data(13);
    coords[2] = (sint16)xport_gte_read_data(14);
    coords[3] = (sint16)fourth_sxy;
    lo = hi = coords[0];
    for (idx = 1; idx < count; ++idx)
    {
        if (coords[idx] >= hi)
            hi = coords[idx];
        if (lo >= coords[idx])
            lo = coords[idx];
    }
    if (lo > 192 || hi < -192)
        return 0;
    if (hi - lo >= 501)
        return 1;
    return tall;
}

static sint32 subdiv(uint8 pass)
{
    FUNCTION_MARKER(0x800C956C, "SCUS_942.40");
    uint32 count = emd_subdivision.count;
    uint32 *begin = GsGetWorkBase();
    uint32 idx = 0;
    EMD_SUBDIVISION *item = emd_subdivision.subdiv;
    if (count)
    {
        do
        {
            uint8 mode = (uint8)item->mode;
            if (render_frame.packets_exhausted)
                break;
            if ((mode == 3 || !(pass & 1)) && (pass != 0 || mode != 3))
                EGSDisplaySubdivideEMDPoly(item);
            count = emd_subdivision.count;
            ++idx;
            ++item;
        } while (idx < count);
    }
    return (uint16)(((uint8 *)GsGetWorkBase() - (uint8 *)begin) / 40);
}

uint32 polygon_checked_add(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < -2147483648LL || sum > 2147483647LL)
        xport_mips_overflow_exception(site);
    return sum;
}

static uint32 midpoint_xy(uint32 xy0, uint32 xy1)
{
    sint32 x0 = (sint16)xy0, y0 = (sint32)xy0 >> 16;
    sint32 x1 = (sint16)xy1, y1 = (sint32)xy1 >> 16;
    sint32 x = x0 + ((x1 - x0) >> 1);
    sint32 y = y0 + ((y1 - y0) >> 1);
    x += (y1 > y0) - (y1 < y0);
    y -= (x1 > x0) - (x1 < x0);
    return (uint16)x | (uint32)y << 16;
}

static uint32 midpoint_uv(uint32 uv0, uint32 uv1)
{
    sint32 u0 = uv0 & 0xFF, v0 = uv0 >> 8;
    sint32 u1 = uv1 & 0xFF, v1 = uv1 >> 8;
    return u0 - ((u0 - u1) >> 1) | (v0 - ((v0 - v1) >> 1)) << 8;
}

static uint32 midpoint_rgb(uint32 rgb0, uint32 rgb1)
{
    return rgb0 & 0xFF000000 | ((rgb0 & 0xFF0000) + (rgb1 & 0xFF0000)) >> 1 & 0xFF0000 | ((rgb0 & 0xFF00) + (rgb1 & 0xFF00)) >> 1 & 0xFF00 | ((rgb0 & 0xFF) + (rgb1 & 0xFF)) >> 1;
}

void iegsSubdivideH4(uint32 *polygon, uint32 **cursor, const RENDER_OT_TARGET *ordering, uint32 depth_flags, const uint32 depths[4])
{
    uint32 budget, triangle, opcode, colour, child, v, link;
    uint32 *packet, *head;
    uint32 uv[4], uv01, uv02, uv13, uv23, uv_center, uv_clut, uv_page;
    uint32 xy[4], xy01, xy02, xy13, xy23, xy_center, xy_diag0, xy_diag1;
    uint32 rgb[4], rgb01, rgb02, rgb13, rgb23, rgb_center, rgb_diag0, rgb_diag1;
    uint32 *children[4];
    uint32 child_count, child_uv[4][4], child_xy[4][4], child_rgb[4][4];
    FUNCTION_MARKER(0x800D5B50, "SCUS_942.40");
    budget = polygon_checked_add(depth_flags, -1, 0x800D5B9C);
    packet = *cursor;
    if ((uintptr)render_packets.submission_end < (uintptr)packet + 260)
    {
        render_frame.packets_exhausted = 1;
        return;
    }
    render_packet_require_output(packet, 260);
    opcode = (uint8)(polygon[1] >> 24);
    polygon[0] &= 0xFFFFFF;
    triangle = !(opcode & 8);
    uv[0] = (uint16)polygon[3];
    uv[1] = (uint16)polygon[6];
    uv[2] = (uint16)polygon[9];
    uv[3] = (uint16)polygon[12];
    if (triangle)
        uv[3] = (uint16)polygon[3];
    uv01 = midpoint_uv(uv[0], uv[1]);
    uv02 = midpoint_uv(uv[0], uv[2]);
    uv13 = midpoint_uv(uv[1], uv[3]);
    uv23 = midpoint_uv(uv[2], uv[3]);
    uv_center = triangle ? midpoint_uv(uv[1], uv[2]) : midpoint_uv(uv[0], uv[3]);
    uv_clut = polygon[3];
    uv_page = polygon[6];
    children[0] = packet;
    children[1] = packet + 13;
    children[2] = children[1] + (triangle ? 10 : 13);
    children[3] = children[2] + (triangle ? 10 : 13);
    child_uv[0][0] = uv_clut & 0xFFFF0000 | uv[0];
    child_uv[0][1] = uv_page & 0xFFFF0000 | uv01;
    child_uv[0][2] = uv02;
    child_uv[0][3] = uv_center;
    child_uv[1][0] = uv_clut & 0xFFFF0000 | uv01;
    child_uv[1][1] = uv_page & 0xFFFF0000 | uv[1];
    child_uv[1][2] = uv_center;
    child_uv[1][3] = uv13;
    child_uv[2][0] = uv_clut & 0xFFFF0000 | uv02;
    child_uv[2][1] = uv_page & 0xFFFF0000 | uv_center;
    child_uv[2][2] = uv[2];
    child_uv[2][3] = uv23;
    child_uv[3][0] = uv_clut & 0xFFFF0000 | uv_center;
    child_uv[3][1] = uv_page & 0xFFFF0000 | uv13;
    child_uv[3][2] = uv23;
    child_uv[3][3] = uv[3];
    for (child = 0; child < 4; ++child)
    {
        for (v = 0; v < 4; ++v)
        {
            children[child][3 + 3 * v] = child_uv[child][v];
        }
    }
    xy[0] = polygon[2];
    xy[1] = polygon[5];
    xy[2] = polygon[8];
    xy[3] = polygon[11];
    if (triangle)
        xy[3] = polygon[2];
    xy01 = midpoint_xy(xy[0], xy[1]);
    xy02 = midpoint_xy(xy[2], xy[0]);
    xy13 = midpoint_xy(xy[1], xy[3]);
    xy23 = midpoint_xy(xy[3], xy[2]);
    if (triangle)
        xy_center = midpoint_xy(xy[1], xy[2]);
    else
    {
        xy_diag0 = midpoint_xy(xy[0], xy[3]);
        xy_diag1 = midpoint_xy(xy[1], xy[2]);
        xy_center = midpoint_xy(xy_diag0, xy_diag1);
    }
    rgb[0] = polygon[1];
    rgb[1] = polygon[4];
    rgb[2] = polygon[7];
    rgb[3] = polygon[10];
    if (triangle)
        rgb[3] = polygon[1];
    rgb01 = midpoint_rgb(rgb[0], rgb[1]);
    rgb02 = midpoint_rgb(rgb[0], rgb[2]);
    rgb13 = midpoint_rgb(rgb[1], rgb[3]);
    rgb23 = midpoint_rgb(rgb[2], rgb[3]);
    if (triangle)
        rgb_center = midpoint_rgb(rgb[1], rgb[2]);
    else
    {
        xport_gte_write_data(25, rgb01);
        xport_gte_write_data(26, rgb02);
        rgb_diag0 = midpoint_rgb(rgb[0], rgb[3]);
        rgb_diag1 = midpoint_rgb(rgb[1], rgb[2]);
        rgb_center = midpoint_rgb(rgb_diag0, rgb_diag1);
        rgb01 = xport_gte_read_data(25);
        rgb02 = xport_gte_read_data(26);
    }
    child_xy[0][0] = xy[0];
    child_xy[0][1] = xy01;
    child_xy[0][2] = xy02;
    child_xy[0][3] = xy_center;
    child_xy[1][0] = xy01;
    child_xy[1][1] = xy[1];
    child_xy[1][2] = xy_center;
    child_xy[1][3] = xy13;
    child_xy[2][0] = xy02;
    child_xy[2][1] = xy_center;
    child_xy[2][2] = xy[2];
    child_xy[2][3] = xy23;
    child_xy[3][0] = xy_center;
    child_xy[3][1] = xy13;
    child_xy[3][2] = xy23;
    child_xy[3][3] = xy[3];
    child_rgb[0][0] = rgb[0] & 0xF7FFFFFF | 0x08000000;
    child_rgb[0][1] = rgb01;
    child_rgb[0][2] = rgb02;
    child_rgb[0][3] = rgb_center;
    child_rgb[1][0] = rgb01 & 0xF7FFFFFF | (triangle ? 0 : 0x08000000);
    child_rgb[1][1] = rgb[1];
    child_rgb[1][2] = rgb_center;
    child_rgb[1][3] = rgb13;
    child_rgb[2][0] = rgb02 & 0xF7FFFFFF | (triangle ? 0 : 0x08000000);
    child_rgb[2][1] = rgb_center;
    child_rgb[2][2] = rgb[2];
    child_rgb[2][3] = rgb23;
    child_rgb[3][0] = rgb_center & 0xF7FFFFFF | 0x08000000;
    child_rgb[3][1] = rgb13;
    child_rgb[3][2] = rgb23;
    child_rgb[3][3] = rgb[3];
    child_count = triangle ? 3 : 4;
    for (child = 0; child < child_count; ++child)
    {
        for (v = 0; v < 4; ++v)
        {
            packet[1 + 3 * v] = child_rgb[child][v];
            packet[2 + 3 * v] = child_xy[child][v];
        }
        head = render_ordering_slot(ordering, depths[child] & 0xFFFC);
        link = *head;
        packet[0] = link;
        packet[0] = packet[0] & 0xFFFFFF | 0x0C000000;
        *head = gpu_packet_link((uintptr)packet);
        *head &= 0xFFFFFF;
        if (!(child_rgb[child][0] & 0x08000000))
        {
            packet[0] = packet[0] & 0xFFFFFF | 0x09000000;
            packet += 10;
        }
        else
            packet += 13;
    }
    *cursor = packet;
    hd_packet_split(polygon, children, child_count, 0);
    if (!(budget & 0xFF))
        return;
    for (child = 0; child < child_count; ++child)
    {
        colour = children[child][1];
        xport_gte_write_data(12, children[child][2]);
        xport_gte_write_data(13, children[child][5]);
        xport_gte_write_data(14, children[child][8]);
        if (polygon_oversized(children[child][11], !(colour & 0x08000000)))
            iegsSubdivideH4(children[child], cursor, ordering, budget, depths);
        else if (budget & 0x2000)
            packet_split_gt4(children[child], cursor, ordering, budget, depths);
    }
}

uint32 EGSDisplayPacketAreaFree(void)
{
    FUNCTION_MARKER(0x800CB1FC, "SCUS_942.40");
    return render_packets_reclaim(0);
}

static sint32 EGSDisplayAddGLine(VIEW *view, RENDER_GLINE *line)
{
    FUNCTION_MARKER(0x800C7AA4, "SCUS_942.40");
    line->node = EGSListAdd(&view->lines, line);
    return 0;
}

static sint32 EGSDisplayDeleteGLine(VIEW *view, RENDER_GLINE *line)
{
    FUNCTION_MARKER(0x800C7AD8, "SCUS_942.40");
    if (line)
    {
        LIST_NODE *node = line->node;
        if (node)
        {
            EGSListRemove(&view->lines, node);
            line->node = NULL;
        }
    }
    return 0;
}

sint32 InterfacePlaceQuad(RENDER_PRIMITIVE *prim, sint32 xy, sint16 half_width, sint32 half_height)
{
    uint32 cx, cy, left, right, top, bottom;
    FUNCTION_MARKER(0x8003B138, "SCUS_942.40");
    if (!prim->node)
        EGSDisplayAddPoly(views.interface_view, prim);
    cx = (uint16)xy;
    cy = (sint32)(sint16)((uint32)xy >> 16);
    left = cx - half_width & 0xFFFF;
    right = cx + half_width & 0xFFFF;
    top = (cy - half_height) << 16;
    prim->packet.f4.p[0].xy = left | top;
    prim->packet.f4.p[1].xy = right | top;
    bottom = (cy + half_height) << 16;
    prim->packet.f4.p[2].xy = left | bottom;
    prim->packet.f4.p[3].xy = right | bottom;
    return (sint32)bottom;
}

uint32 render_prim_flags(const RENDER_PRIMITIVE *prim)
{
    uint32 flags;
    // decode the fixed GPU command word, outside native bookkeeping
    memcpy(&flags, (const uint8 *)&prim->packet + 4, sizeof(flags));
    return flags;
}

uint32 render_prim_words(const RENDER_PRIMITIVE *prim)
{
    uint32 tag;
    memcpy(&tag, &prim->packet, sizeof(tag));
    return tag >> 24;
}

static void begin_prim(RENDER_PRIMITIVE *prim)
{
    prim->depth = 0;
    prim->packet = (RENDER_PACKET){0};
    prim->blend = 0;
}

sint32 EGSDisplayAddPoly(VIEW *view, RENDER_PRIMITIVE *prim)
{
    FUNCTION_MARKER(0x800C7BB0, "SCUS_942.40");
    if (view->share_mode > 0)
        prim->node = NULL;
    else
        prim->node = EGSListAdd(&view->primitives, prim);
    return 0;
}

sint32 EGSDisplayDeletePoly(VIEW *view, RENDER_PRIMITIVE *prim)
{
    FUNCTION_MARKER(0x800C7BF8, "SCUS_942.40");
    if (prim && prim->node)
    {
        EGSListRemove(&view->primitives, prim->node);
        prim->node = NULL;
    }
    return 0;
}

sint32 EGSDisplayBuildPoly3F(RENDER_PRIMITIVE *prim, uint32 colour, uint32 xy0, uint32 xy1, uint32 xy2)
{
    FUNCTION_MARKER(0x800C7C40, "SCUS_942.40");
    begin_prim(prim);
    prim->packet.f3 = (POLY_F3){
        .tag = 0x04000000, .rgbc = {.rgbc = colour | 0x20000000},
             .p = {{.xy = xy0}, {.xy = xy1}, {.xy = xy2}}
    };
    return 0x20000000;
}

sint32 EGSDisplayBuildPoly4F(RENDER_PRIMITIVE *prim, sint32 colour, sint32 xy0, sint32 xy1, sint32 xy2, sint32 xy3)
{
    FUNCTION_MARKER(0x800C7CEC, "SCUS_942.40");
    begin_prim(prim);
    prim->packet.f4 = (POLY_F4){
        .tag = 0x05000000, .rgbc = {.rgbc = (uint32)colour | 0x28000000},
             .p = {{.xy = (uint32)xy0}, {.xy = (uint32)xy1}, {.xy = (uint32)xy2}, {.xy = (uint32)xy3}}
    };
    prim->blend = 4;
    return 4;
}

sint32 EGSDisplayBuildPoly3G(RENDER_PRIMITIVE *prim, uint32 colour0, uint32 xy0, uint32 xy1, uint32 xy2, uint32 colour1, uint32 colour2)
{
    FUNCTION_MARKER(0x800C7CB0, "SCUS_942.40");
    begin_prim(prim);
    prim->packet.g3 = (POLY_G3){
        .tag = 0x06000000, .p = {{.rgbc = {.rgbc = colour0 | 0x30000000}, .xy = {.xy = xy0}}, {.rgbc = {.rgbc = colour1}, .xy = {.xy = xy1}}, {.rgbc = {.rgbc = colour2}, .xy = {.xy = xy2}}}
    };
    return 0x30000000;
}

sint32 EGSDisplayBuildPoly4G(RENDER_PRIMITIVE *prim, uint32 colour0, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour1, uint32 colour2, uint32 colour3)
{
    FUNCTION_MARKER(0x800C7EE0, "SCUS_942.40");
    begin_prim(prim);
    prim->packet.g4 = (POLY_G4){
        .tag = 0x08000000, .p = {{.rgbc = {.rgbc = colour0 | 0x38000000}, .xy = {.xy = xy0}}, {.rgbc = {.rgbc = colour1}, .xy = {.xy = xy1}}, {.rgbc = {.rgbc = colour2}, .xy = {.xy = xy2}}, {.rgbc = {.rgbc = colour3}, .xy = {.xy = xy3}}}
    };
    prim->blend = 4;
    return 4;
}

sint32 EGSDisplayBuildLineF(RENDER_PRIMITIVE *prim, sint32 colour, sint32 xy0, sint32 xy1)
{
    FUNCTION_MARKER(0x800C8148, "SCUS_942.40");
    begin_prim(prim);
    prim->packet.line_f = (LINE_F2){
        .tag = 0x03000000, .rgbc = {.rgbc = (uint32)colour | 0x40000000},
             .p = {{.xy = (uint32)xy0}, {.xy = (uint32)xy1}}
    };
    return 0x40000000;
}

sint32 EGSDisplayBuildLineG(RENDER_PRIMITIVE *prim, uint32 colour0, uint32 xy0, uint32 xy1, uint32 colour1)
{
    FUNCTION_MARKER(0x800C811C, "SCUS_942.40");
    begin_prim(prim);
    prim->packet.line_g = (LINE_G2){
        .tag = 0x04000000, .p = {{.rgbc = {.rgbc = colour0 | 0x50000000}, .xy = {.xy = xy0}}, {.rgbc = {.rgbc = colour1}, .xy = {.xy = xy1}}}
    };
    return 0x50000000;
}

uint32 EGSDisplayBuildPoly3FT(RENDER_PRIMITIVE *prim, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2)
{
    FUNCTION_MARKER(0x800C7C6C, "SCUS_942.40");
    begin_prim(prim);
    prim->packet.ft3 = (POLY_FT3){
        .tag = 0x07000000, .rgbc = {.rgbc = colour | 0x24000000},
             .p = {{.xy = {.xy = xy0}, .uv_attr = uv0}, {.xy = {.xy = xy1}, .uv_attr = uv1}, {.xy = {.xy = xy2}, .uv_attr = uv2}}
    };
    return 0x24000000;
}

typedef struct
{
    uint16 page, clut;
    uint8 u0, v0, u1, v1;
} PRIMITIVE_TEXTURE_COORDS;

static PRIMITIVE_TEXTURE_COORDS tex_coords(const QUAD_TEXTURE *tex, uint32 blend)
{
    uint32 mode = tex->flags & 3;
    uint32 shift = mode == 0 ? 2 : (mode == 1 ? 1 : 0);
    uint16 page = GetTPage(mode, (sint8)blend, tex->x, tex->y);
    uint32 u = ((uint32)tex->x - ((uint32)(page < 16 ? page : page - 16) << 6)) << shift;
    sint32 v = tex->y;
    if (v >= 256)
        v -= 256;
    return (PRIMITIVE_TEXTURE_COORDS){.page = page, .clut = (uint16)(tex->clut_y << 6 | tex->clut_x >> 4 & 63), .u0 = (uint8)u, .v0 = (uint8)v, .u1 = (uint8)(u + ((uint32)tex->width << shift) - 1), .v1 = (uint8)(v + tex->height - 1)};
}

static QUAD_TEXTURE tex_view(const TEXTURE_RESOURCE *tex)
{
    return (QUAD_TEXTURE){.flags = tex->mode, .x = tex->pixels.x, .y = tex->pixels.y, .width = (uint16)tex->pixels.w, .height = (uint16)tex->pixels.h, .clut_x = (uint16)tex->palette.x, .clut_y = (uint16)tex->palette.y};
}

static sint32 build_quad(RENDER_PRIMITIVE *prim, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour, const QUAD_TEXTURE *tex, uint32 blend)
{
    begin_prim(prim);
    PRIMITIVE_TEXTURE_COORDS uv = tex_coords(tex, blend);
    prim->packet.ft4 = (POLY_FT4){
        .tag = 0x09000000, .rgbc = {.rgbc = colour | 0x2C000000},
             .p = {{.xy = {.xy = xy0}, .uv = {.u = uv.u0, .v = uv.v0}, .attr = uv.clut}, {.xy = {.xy = xy1}, .uv = {.u = uv.u1, .v = uv.v0}, .attr = uv.page}, {.xy = {.xy = xy2}, .uv = {.u = uv.u0, .v = uv.v1}}, {.xy = {.xy = xy3}, .uv = {.u = uv.u1, .v = uv.v1}}}
    };
    return uv.clut & 63;
}

sint32 EGSDisplayBuildPoly4FT(RENDER_PRIMITIVE *prim, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour, const TEXTURE_RESOURCE *tex, uint32 blend)
{
    FUNCTION_MARKER(0x800C7D8C, "SCUS_942.40");
    QUAD_TEXTURE quad = tex_view(tex);
    return build_quad(prim, xy0, xy1, xy2, xy3, colour, &quad, blend);
}

void quad_build(RENDER_PRIMITIVE *prim, uint32 xy0, uint32 xy1, uint32 xy3, uint32 xy2, uint32 colour, const QUAD_TEXTURE *tex, sint32 blend)
{
    build_quad(prim, xy0, xy1, xy3, xy2, colour, tex, blend);
}

static sint32 EGSDisplayBuildPoly4GT(RENDER_PRIMITIVE *prim, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour0, uint32 colour1, uint32 colour2, uint32 colour3, const TEXTURE_RESOURCE *tex, uint32 blend)
{
    FUNCTION_MARKER(0x800C7FB0, "SCUS_942.40");
    begin_prim(prim);
    QUAD_TEXTURE quad = tex_view(tex);
    PRIMITIVE_TEXTURE_COORDS uv = tex_coords(&quad, blend);
    prim->packet.gt4 = (POLY_GT4){
        .tag = 0x0C000000, .p = {{.rgbc = {.rgbc = colour0 | 0x3C000000}, .xy = {.xy = xy0}, .uv = {.u = uv.u0, .v = uv.v0}, .attr = uv.clut}, {.rgbc = {.rgbc = colour1}, .xy = {.xy = xy1}, .uv = {.u = uv.u1, .v = uv.v0}, .attr = uv.page}, {.rgbc = {.rgbc = colour2}, .xy = {.xy = xy2}, .uv = {.u = uv.u0, .v = uv.v1}}, {.rgbc = {.rgbc = colour3}, .xy = {.xy = xy3}, .uv = {.u = uv.u1, .v = uv.v1}}}
    };
    return uv.clut & 63;
}

RENDER_MATRICES render_matrices = {.light_colors = animation_default_light_colors};

static uint32 render_depth_add(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < -2147483648LL || sum > 2147483647LL)
        xport_mips_overflow_exception(site);
    return sum;
}

sint32 EGSDisplaySectorOnScreen(const ANIMATION_MASTER *bounds)
{
    uint32 x0, z0, x1, z1, y0, y1, xy0, xy1;
    uint32 depth0, depth1, depth2, sum;
    FUNCTION_MARKER(0x800D6B04, "SCUS_942.40");
    x0 = bounds->bounds[0].vx & 0xFFFF;
    z0 = bounds->bounds[0].vz & 0xFFFF;
    x1 = bounds->bounds[1].vx & 0xFFFF;
    z1 = bounds->bounds[1].vz & 0xFFFF;
    y0 = bounds->bounds[0].vy;
    y1 = bounds->bounds[1].vy;
    xy0 = x0 | y0 << 16;
    xport_gte_write_data(0, xy0);
    xport_gte_write_data(1, z0);
    xport_gte_write_data(2, xy0);
    xport_gte_write_data(3, z1);
    xy1 = x1 | y0 << 16;
    xport_gte_write_data(4, xy1);
    xport_gte_write_data(5, z0);
    xport_gte_execute(0x280030);
    depth0 = xport_gte_read_data(17);
    depth1 = xport_gte_read_data(18);
    depth2 = xport_gte_read_data(19);
    sum = render_depth_add(depth0, depth1, 0x800D6B6C);
    sum = render_depth_add(sum, depth2, 0x800D6B70);
    if (sum)
        return 1;
    xport_gte_write_data(0, xy1);
    xport_gte_write_data(1, z1);
    xy1 &= 0xFFFF;
    y1 <<= 16;
    xy1 |= y1;
    xport_gte_write_data(2, xy1);
    xport_gte_write_data(3, z1);
    xport_gte_write_data(4, xy1);
    xport_gte_write_data(5, z0);
    xport_gte_execute(0x280030);
    depth0 = xport_gte_read_data(17);
    depth1 = xport_gte_read_data(18);
    depth2 = xport_gte_read_data(19);
    sum = render_depth_add(depth0, depth1, 0x800D6BBC);
    sum = render_depth_add(sum, depth2, 0x800D6BC0);
    if (sum)
        return 1;
    xy0 = y1 << 16 | x0;
    xport_gte_write_data(0, xy0);
    xport_gte_write_data(1, z1);
    xport_gte_write_data(2, xy0);
    xport_gte_write_data(3, z0);
    xport_gte_execute(0x280030);
    depth1 = xport_gte_read_data(18);
    depth2 = xport_gte_read_data(19);
    return render_depth_add(depth1, depth2, 0x800D6C00);
}

void render_set_matrix(const MATRIX *matrix)
{
    FUNCTION_MARKER(0x800C6F44, "SCUS_942.40");
    uint32 controls[5], rotation[5];
    VEC3 columns[3];
    VEC3 translation, offset;
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        if (pass)
        {
            memcpy(controls, gs_get_view_matrix(), sizeof(controls));
        }
        else
            memcpy(controls, gs_get_light_directions(), sizeof(controls));
        for (uint32 idx = 0; idx < 5; ++idx)
        {
            xport_gte_write_control(idx, controls[idx]);
        }
        if (pass)
        {
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                xport_gte_write_data(9 + idx, matrix->t[idx]);
            }
            xport_gte_execute(0x49E012);
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                translation.v[idx] = xport_gte_read_data(25 + idx);
            }
        }
        uint32 row0;
        uint32 row1;
        uint32 row2 = (uint16)matrix->m[2][0] | (uint32)(uint16)matrix->m[2][1] << 16;
        xport_gte_write_data(0, ((uint16)matrix->m[0][0]) | ((uint16)matrix->m[0][2] | (uint32)(uint16)matrix->m[1][0] << 16) & 0xFFFF0000);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        row0 = (uint16)matrix->m[0][1];
        row1 = (uint16)matrix->m[1][1] | (uint32)(uint16)matrix->m[1][2] << 16;
        row2 = matrix->m[2][1];
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[0].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, row0 | row1 << 16);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        row0 = (uint16)matrix->m[0][2];
        row1 = (uint16)matrix->m[1][1] | (uint32)(uint16)matrix->m[1][2] << 16;
        row2 = (uint16)matrix->m[2][2];
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[1].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, row0 | row1 & 0xFFFF0000);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[2].u[idx] = xport_gte_read_data(9 + idx);
        }
        rotation[0] = columns[0].u[0] & 0xFFFF | columns[1].u[0] << 16;
        rotation[1] = columns[2].u[0] & 0xFFFF | columns[0].u[1] << 16;
        rotation[2] = columns[1].u[1] & 0xFFFF | columns[2].u[1] << 16;
        rotation[3] = columns[0].u[2] & 0xFFFF | columns[1].u[2] << 16;
        rotation[4] = columns[2].u[2];
        if (!pass)
        {
            for (uint32 idx = 0; idx < 5; ++idx)
            {
                xport_gte_write_control(8 + idx, rotation[idx]);
            }
        }
        else
        {
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                offset.v[idx] = gs_get_view_matrix()->t[idx];
            }
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                sint64 sum = (sint64)translation.v[idx] + offset.v[idx];
                if (sum < -2147483647 - 1 || sum > 2147483647)
                    arithmetic_fault(0x800C6F44, 0x800C71B0 + 4 * idx);
                translation.v[idx] = sum;
            }
            for (uint32 idx = 0; idx < 5; ++idx)
            {
                xport_gte_write_control(idx, rotation[idx]);
            }
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                xport_gte_write_control(5 + idx, translation.v[idx]);
            }
        }
    }
}

sint32 view_set_local_matrix(VIEW *view, MATRIX *matrix)
{
    FUNCTION_MARKER(0x800C8C8C, "SCUS_942.40");
    view->coordinate.flg = 0;
    view->coordinate.coord = view->frame->world;
    SetGeomScreen(view->projection);
    GsSetView2(&view->sdk_view);
    uint32 pass = 0;
    for (;;)
    {
        uint16 m12 = matrix->m[1][2];
        matrix->m[0][1] = (sint16)(0u - ((uint16)matrix->m[0][1]));
        matrix->m[1][2] = (sint16)(0u - m12);
        uint32 ty = matrix->t[1];
        matrix->m[1][0] = (sint16)(0u - ((uint16)matrix->m[1][0]));
        sint32 m21 = (uint16)matrix->m[2][1];
        matrix->t[1] = 0 - ty;
        m21 = -m21;
        matrix->m[2][1] = (sint16)m21;
        if (pass)
            return m21;
        render_set_matrix(matrix);
        pass = 1;
    }
}

void view_set_world_matrix(VIEW *view)
{
    FUNCTION_MARKER(0x800C8D98, "SCUS_942.40");
    view->coordinate.flg = 0;
    view->coordinate.coord = view->frame->world;
    SetGeomScreen(view->projection);
    GsSetView2(&view->sdk_view);
    render_set_matrix(&psx_identity_matrix);
}

static sint32 view_set_frame_matrix(VIEW *view, const MATRIX *src)
{
    FUNCTION_MARKER(0x800C8E28, "SCUS_942.40");
    MATRIX matrix = {0};
    for (uint32 idx = 0; idx < 9; ++idx)
    {
        sint32 component = (uint16)src->m[idx / 3][idx % 3];
        matrix.m[idx / 3][idx % 3] = (sint16)((idx & 1) ? -component : component);
    }
    matrix.t[0] = src->t[0];
    matrix.t[1] = 0u - src->t[1];
    matrix.t[2] = src->t[2];
    return view_set_local_matrix(view, &matrix);
}

static uint32 render_set_color_matrix(MATRIX *matrix)
{
    FUNCTION_MARKER(0x800E9A8C, "SCUS_942.40");
    uint32 ty = matrix->t[1];
    gs_set_color_matrix(matrix);
    return ty;
}

void render_set_relative_matrix(const MATRIX *matrix, const MATRIX *base)
{
    uint32 rotation[5];
    VEC3 translation, offset;
    uint32 xy, z, idx;
    VEC3 columns[3];
    sint64 sum;
    FUNCTION_MARKER(0x800D37FC, "SCUS_942.40");
    memcpy(rotation, base, sizeof(rotation));
    for (idx = 0; idx < 5; ++idx)
    {
        xport_gte_write_control(idx, rotation[idx]);
    }
    xport_gte_write_data(9, matrix->t[0]);
    xport_gte_write_data(10, matrix->t[1]);
    xport_gte_write_data(11, matrix->t[2]);
    xport_gte_execute(0x49E012);
    translation.u[0] = xport_gte_read_data(25);
    translation.u[1] = xport_gte_read_data(26);
    translation.u[2] = xport_gte_read_data(27);
    xy = (uint16)matrix->m[0][0];
    xy |= (uint32)(uint16)matrix->m[1][0] << 16;
    z = (uint16)matrix->m[2][0] | (uint32)(uint16)matrix->m[2][1] << 16;
    xport_gte_write_data(0, xy);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    xy = (uint16)matrix->m[0][1];
    xy |= (uint32)(uint16)matrix->m[1][1] << 16;
    z = matrix->m[2][1];
    columns[0].u[0] = xport_gte_read_data(9);
    columns[0].u[1] = xport_gte_read_data(10);
    columns[0].u[2] = xport_gte_read_data(11);
    xport_gte_write_data(0, xy);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    xy = (uint16)matrix->m[0][2];
    xy |= (uint32)(uint16)matrix->m[1][2] << 16;
    memcpy(&z, (const uint8 *)matrix + 16, sizeof(z));
    columns[1].u[0] = xport_gte_read_data(9);
    columns[1].u[1] = xport_gte_read_data(10);
    columns[1].u[2] = xport_gte_read_data(11);
    xport_gte_write_data(0, xy);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    rotation[0] = columns[1].u[0] << 16 | columns[0].u[0] & 0xFFFF;
    rotation[3] = columns[1].u[2] << 16 | columns[0].u[2] & 0xFFFF;
    columns[2].u[0] = xport_gte_read_data(9);
    columns[2].u[1] = xport_gte_read_data(10);
    rotation[1] = columns[0].u[1] << 16 | columns[2].u[0] & 0xFFFF;
    rotation[2] = columns[2].u[1] << 16 | columns[1].u[1] & 0xFFFF;
    columns[2].u[2] = xport_gte_read_data(11);
    rotation[4] = columns[2].u[2];
    for (idx = 0; idx < 3; ++idx)
    {
        offset.u[idx] = base->t[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        sum = (sint64)(sint32)translation.u[idx] + (sint32)offset.u[idx];
        if (sum < -2147483648LL || sum > 2147483647LL)
            xport_mips_overflow_exception(0x800D3968 + 4 * idx);
        translation.u[idx] = sum;
    }
    for (idx = 0; idx < 5; ++idx)
    {
        xport_gte_write_control(idx, rotation[idx]);
    }
    for (idx = 0; idx < 3; ++idx)
    {
        xport_gte_write_control(5 + idx, translation.u[idx]);
    }
}

void render_load_matrix(const MATRIX *matrix)
{
    uint32 words[4], idx;
    FUNCTION_MARKER(0x800D3C6C, "SCUS_942.40");
    memcpy(words, matrix, sizeof(words));
    for (idx = 0; idx < 4; ++idx)
    {
        xport_gte_write_control(idx, words[idx]);
    }
    memcpy(words, (const uint8 *)matrix + 16, sizeof(words));
    for (idx = 0; idx < 4; ++idx)
    {
        xport_gte_write_control(4 + idx, words[idx]);
    }
}

void view_set_alternate_matrix(MATRIX *matrix)
{
    FUNCTION_MARKER(0x800CD35C, "SCUS_942.40");
    render_matrices.alternate_coordinate.flg = 0;
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        uint16 m22, m00, m10, m20;
        uint16 m12 = matrix->m[1][2];
        matrix->m[0][2] = (sint16)(0u - ((uint16)matrix->m[0][2]));
        m22 = matrix->m[2][2];
        matrix->m[1][2] = (sint16)(0u - m12);
        m00 = matrix->m[0][0];
        matrix->m[2][2] = (sint16)(0u - m22);
        m10 = matrix->m[1][0];
        matrix->m[0][0] = (sint16)(0u - m00);
        m20 = matrix->m[2][0];
        matrix->m[1][0] = (sint16)(0u - m10);
        matrix->m[2][0] = (sint16)(0u - m20);
        render_matrices.alternate_coordinate.coord = *matrix;
        GsSetView2(&render_matrices.alternate_view);
        if (!pass)
            render_set_matrix(&psx_identity_matrix);
        render_matrices.alternate[pass] = *gs_get_view_matrix();
    }
    render_set_matrix(&psx_identity_matrix);
}

typedef struct
{
    uint32 light_words[5];
    uint32 view_words[8];
} HMD_TRANSFORM_CACHE;

static HMD_TRANSFORM_CACHE hmd_transform_cache;

void hmd_transform_begin(void)
{
    /* snapshot both matrices before per-part GTE operations modify control
   * registers */
    memcpy(hmd_transform_cache.light_words, gs_get_light_directions(), sizeof(hmd_transform_cache.light_words));
    memcpy(hmd_transform_cache.view_words, gs_get_view_matrix(), sizeof(hmd_transform_cache.view_words));
}

void hmd_transform(const MATRIX *matrix)
{
    FUNCTION_MARKER(0x800D2168, "SCUS_942.40");
    // original sha256: b9a28387065628e7b47b8f47cc90dbc3e5af26b3cf6c6db48d84f60b095b7d01
    uint32 controls[5], rotation[5];
    VEC3 columns[3];
    VEC3 translation, offset;
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        const uint32 *src = pass ? hmd_transform_cache.view_words : hmd_transform_cache.light_words;
        for (uint32 idx = 0; idx < 5; ++idx)
        {
            controls[idx] = src[idx];
        }
        for (uint32 idx = 0; idx < 5; ++idx)
        {
            xport_gte_write_control(idx, controls[idx]);
        }
        if (pass)
        {
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                xport_gte_write_data(9 + idx, matrix->t[idx]);
            }
            xport_gte_execute(0x49E012);
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                translation.v[idx] = xport_gte_read_data(25 + idx);
            }
        }
        uint32 row0;
        uint32 row1;
        uint32 row2 = (uint16)matrix->m[2][0] | (uint32)(uint16)matrix->m[2][1] << 16;
        xport_gte_write_data(0, ((uint16)matrix->m[0][0]) | ((uint16)matrix->m[0][2] | (uint32)(uint16)matrix->m[1][0] << 16) & 0xFFFF0000);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        row0 = (uint16)matrix->m[0][1];
        row1 = (uint16)matrix->m[1][1] | (uint32)(uint16)matrix->m[1][2] << 16;
        row2 = matrix->m[2][1];
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[0].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, row0 | row1 << 16);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        row0 = (uint16)matrix->m[0][2];
        row1 = (uint16)matrix->m[1][1] | (uint32)(uint16)matrix->m[1][2] << 16;
        row2 = (uint16)matrix->m[2][2];
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[1].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, row0 | row1 & 0xFFFF0000);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[2].u[idx] = xport_gte_read_data(9 + idx);
        }
        rotation[0] = columns[0].u[0] & 0xFFFF | columns[1].u[0] << 16;
        rotation[1] = columns[2].u[0] & 0xFFFF | columns[0].u[1] << 16;
        rotation[2] = columns[1].u[1] & 0xFFFF | columns[2].u[1] << 16;
        rotation[3] = columns[0].u[2] & 0xFFFF | columns[1].u[2] << 16;
        rotation[4] = columns[2].u[2];
        if (!pass)
        {
            for (uint32 idx = 0; idx < 5; ++idx)
            {
                xport_gte_write_control(8 + idx, rotation[idx]);
            }
        }
        else
        {
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                offset.v[idx] = hmd_transform_cache.view_words[5 + idx];
            }
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                sint64 sum = (sint64)translation.v[idx] + offset.v[idx];
                if (sum < -2147483647 - 1 || sum > 2147483647)
                    xport_mips_overflow_exception(0x800D23C8 + 4 * idx);
                translation.v[idx] = sum;
            }
            for (uint32 idx = 0; idx < 5; ++idx)
            {
                xport_gte_write_control(idx, rotation[idx]);
            }
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                xport_gte_write_control(5 + idx, translation.v[idx]);
            }
        }
    }
}

void EGSDisplaySetupGTE_SP(const MATRIX *matrix)
{
    FUNCTION_MARKER(0x800D1924, "SCUS_942.40");
    // original sha256: 7b37f9440be0f787ed987f11ca7b3e38d4026a56f3e7e307af82fe7e0a49e877
    uint32 controls[5], rotation[5];
    VEC3 columns[3];
    VEC3 translation, offset;
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        const uint32 *src = pass ? hmd_transform_cache.view_words : hmd_transform_cache.light_words;
        for (uint32 idx = 0; idx < 5; ++idx)
        {
            controls[idx] = src[idx];
        }
        for (uint32 idx = 0; idx < 5; ++idx)
        {
            xport_gte_write_control(idx, controls[idx]);
        }
        if (pass)
        {
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                xport_gte_write_data(9 + idx, matrix->t[idx]);
            }
            xport_gte_execute(0x49E012);
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                translation.v[idx] = xport_gte_read_data(25 + idx);
            }
        }
        uint32 row0;
        uint32 row1;
        uint32 row2 = (uint16)matrix->m[2][0] | (uint32)(uint16)matrix->m[2][1] << 16;
        xport_gte_write_data(0, ((uint16)matrix->m[0][0]) | ((uint16)matrix->m[0][2] | (uint32)(uint16)matrix->m[1][0] << 16) & 0xFFFF0000);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        row0 = (uint16)matrix->m[0][1];
        row1 = (uint16)matrix->m[1][1] | (uint32)(uint16)matrix->m[1][2] << 16;
        row2 = matrix->m[2][1];
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[0].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, row0 | row1 << 16);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        row0 = (uint16)matrix->m[0][2];
        row1 = (uint16)matrix->m[1][1] | (uint32)(uint16)matrix->m[1][2] << 16;
        row2 = (uint16)matrix->m[2][2];
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[1].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, row0 | row1 & 0xFFFF0000);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[2].u[idx] = xport_gte_read_data(9 + idx);
        }
        rotation[0] = columns[0].u[0] & 0xFFFF | columns[1].u[0] << 16;
        rotation[1] = columns[2].u[0] & 0xFFFF | columns[0].u[1] << 16;
        rotation[2] = columns[1].u[1] & 0xFFFF | columns[2].u[1] << 16;
        rotation[3] = columns[0].u[2] & 0xFFFF | columns[1].u[2] << 16;
        rotation[4] = columns[2].u[2];
        if (!pass)
        {
            for (uint32 idx = 0; idx < 5; ++idx)
            {
                xport_gte_write_control(8 + idx, rotation[idx]);
            }
        }
        else
        {
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                offset.v[idx] = hmd_transform_cache.view_words[5 + idx];
            }
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                sint64 sum = (sint64)translation.v[idx] + offset.v[idx];
                if (sum < -2147483647 - 1 || sum > 2147483647)
                    xport_mips_overflow_exception(0x800D1B84 + 4 * idx);
                translation.v[idx] = sum;
            }
            for (uint32 idx = 0; idx < 5; ++idx)
            {
                xport_gte_write_control(idx, rotation[idx]);
            }
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                xport_gte_write_control(5 + idx, translation.v[idx]);
            }
        }
    }
}

void EGSDisplaySetupGTENoLight(const MATRIX *matrix)
{
    uint32 rotation[5];
    VEC3 translation, offset;
    uint32 xy, z, idx;
    VEC3 columns[3];
    sint64 sum;
    FUNCTION_MARKER(0x800D39D8, "SCUS_942.40");
    memcpy(rotation, gs_get_view_matrix(), sizeof(rotation));
    for (idx = 0; idx < 5; ++idx)
    {
        xport_gte_write_control(idx, rotation[idx]);
    }
    xport_gte_write_data(9, matrix->t[0]);
    xport_gte_write_data(10, matrix->t[1]);
    xport_gte_write_data(11, matrix->t[2]);
    xport_gte_execute(0x49E012);
    translation.u[0] = xport_gte_read_data(25);
    translation.u[1] = xport_gte_read_data(26);
    translation.u[2] = xport_gte_read_data(27);
    xy = (uint16)matrix->m[0][0];
    xy |= (uint32)(uint16)matrix->m[1][0] << 16;
    z = (uint16)matrix->m[2][0] | (uint32)(uint16)matrix->m[2][1] << 16;
    xport_gte_write_data(0, xy);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    xy = (uint16)matrix->m[0][1];
    xy |= (uint32)(uint16)matrix->m[1][1] << 16;
    z = matrix->m[2][1];
    columns[0].u[0] = xport_gte_read_data(9);
    columns[0].u[1] = xport_gte_read_data(10);
    columns[0].u[2] = xport_gte_read_data(11);
    xport_gte_write_data(0, xy);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    xy = (uint16)matrix->m[0][2];
    xy |= (uint32)(uint16)matrix->m[1][2] << 16;
    memcpy(&z, (const uint8 *)matrix + 16, sizeof(z));
    columns[1].u[0] = xport_gte_read_data(9);
    columns[1].u[1] = xport_gte_read_data(10);
    columns[1].u[2] = xport_gte_read_data(11);
    xport_gte_write_data(0, xy);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    rotation[0] = columns[1].u[0] << 16 | columns[0].u[0] & 0xFFFF;
    rotation[3] = columns[1].u[2] << 16 | columns[0].u[2] & 0xFFFF;
    columns[2].u[0] = xport_gte_read_data(9);
    columns[2].u[1] = xport_gte_read_data(10);
    rotation[1] = columns[0].u[1] << 16 | columns[2].u[0] & 0xFFFF;
    rotation[2] = columns[2].u[1] << 16 | columns[1].u[1] & 0xFFFF;
    columns[2].u[2] = xport_gte_read_data(11);
    rotation[4] = columns[2].u[2];
    for (idx = 0; idx < 3; ++idx)
    {
        offset.u[idx] = gs_get_view_matrix()->t[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        sum = (sint64)(sint32)translation.u[idx] + (sint32)offset.u[idx];
        if (sum < -2147483648LL || sum > 2147483647LL)
            xport_mips_overflow_exception(0x800D3B30 + 4 * idx);
        translation.u[idx] = sum;
    }
    for (idx = 0; idx < 5; ++idx)
    {
        xport_gte_write_control(idx, rotation[idx]);
    }
    for (idx = 0; idx < 3; ++idx)
    {
        xport_gte_write_control(5 + idx, translation.u[idx]);
    }
}

void EGSDisplayTMDSetupGTE(const MATRIX *matrix)
{
    FUNCTION_MARKER(0x800CEDA4, "SCUS_942.40");
    uint32 controls[5], rotation[5];
    VEC3 columns[3];
    VEC3 translation, offset;
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        if (pass)
        {
            memcpy(controls, gs_get_view_matrix(), sizeof(controls));
        }
        else
            memcpy(controls, gs_get_light_directions(), sizeof(controls));
        for (uint32 idx = 0; idx < 5; ++idx)
        {
            xport_gte_write_control(idx, controls[idx]);
        }
        if (pass)
        {
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                xport_gte_write_data(9 + idx, matrix->t[idx]);
            }
            xport_gte_execute(0x49E012);
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                translation.v[idx] = xport_gte_read_data(25 + idx);
            }
        }
        uint32 row0;
        uint32 row1;
        uint32 row2 = (uint16)matrix->m[2][0] | (uint32)(uint16)matrix->m[2][1] << 16;
        xport_gte_write_data(0, ((uint16)matrix->m[0][0]) | ((uint16)matrix->m[0][2] | (uint32)(uint16)matrix->m[1][0] << 16) & 0xFFFF0000);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        row0 = (uint16)matrix->m[0][1];
        row1 = (uint16)matrix->m[1][1] | (uint32)(uint16)matrix->m[1][2] << 16;
        row2 = matrix->m[2][1];
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[0].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, row0 | row1 << 16);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        row0 = (uint16)matrix->m[0][2];
        row1 = (uint16)matrix->m[1][1] | (uint32)(uint16)matrix->m[1][2] << 16;
        row2 = (uint16)matrix->m[2][2];
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[1].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, row0 | row1 & 0xFFFF0000);
        xport_gte_write_data(1, row2);
        xport_gte_execute(0x486012);
        for (uint32 idx = 0; idx < 3; ++idx)
        {
            columns[2].u[idx] = xport_gte_read_data(9 + idx);
        }
        rotation[0] = columns[0].u[0] & 0xFFFF | columns[1].u[0] << 16;
        rotation[1] = columns[2].u[0] & 0xFFFF | columns[0].u[1] << 16;
        rotation[2] = columns[1].u[1] & 0xFFFF | columns[2].u[1] << 16;
        rotation[3] = columns[0].u[2] & 0xFFFF | columns[1].u[2] << 16;
        rotation[4] = columns[2].u[2];
        if (!pass)
        {
            for (uint32 idx = 0; idx < 5; ++idx)
            {
                xport_gte_write_control(8 + idx, rotation[idx]);
            }
        }
        else
        {
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                offset.v[idx] = gs_get_view_matrix()->t[idx];
            }
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                sint64 sum = (sint64)translation.v[idx] + offset.v[idx];
                if (sum < -2147483647 - 1 || sum > 2147483647)
                    arithmetic_fault(0x800CEDA4, 0x800CF010 + 4 * idx);
                translation.v[idx] = sum;
            }
            for (uint32 idx = 0; idx < 5; ++idx)
            {
                xport_gte_write_control(idx, rotation[idx]);
            }
            for (uint32 idx = 0; idx < 3; ++idx)
            {
                xport_gte_write_control(5 + idx, translation.v[idx]);
            }
        }
    }
}

sint32 EGSFastCalculateZ(uint16 x, sint32 y, sint32 z)
{
    FUNCTION_MARKER(0x800C6F08, "SCUS_942.40");
    if (y == -2147483647 - 1)
        arithmetic_fault(0x800C6F08, 0x800C6F0C);
    xport_gte_write_data(0, (uint32)-y << 16 | x);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x180001);
    return xport_gte_read_data(19);
}

uint32 EGSDisplayTMDOnScreen(sint32 maximum_depth, sint32 horizontal_limit)
{
    FUNCTION_MARKER(0x800CF06C, "SCUS_942.40");
    // original sha256: 12ba1bd3a06a37d0025dd7fe30e6df3c1ee39846903c5f0ee23699058482c5aa
    xport_gte_write_data(0, 0);
    xport_gte_write_data(1, 0);
    xport_gte_execute(0x180001);
    sint32 depth = xport_gte_read_data(19);
    if (depth <= 0)
        return 0;
    sint64 depth_difference = (sint64)depth - maximum_depth;
    if (depth_difference < -2147483647 - 1 || depth_difference > 2147483647)
        xport_mips_overflow_exception(0x800CF098);
    if (depth_difference > 0)
        return 0;
    sint32 horizontal = (sint16)xport_gte_read_data(14);
    if (horizontal < 0)
        horizontal = -horizontal;
    sint64 horizontal_difference = (sint64)horizontal - horizontal_limit;
    if (horizontal_difference < -2147483647 - 1 || horizontal_difference > 2147483647)
        xport_mips_overflow_exception(0x800CF0C4);
    if (horizontal_difference >= 0)
        return 0;
    sint64 doubled_depth = (sint64)depth + depth;
    if (doubled_depth > 2147483647)
        xport_mips_overflow_exception(0x800CF0D0);
    sint64 tripled_depth = doubled_depth + depth;
    if (tripled_depth > 2147483647)
        xport_mips_overflow_exception(0x800CF0D4);
    return (uint32)tripled_depth >> 2;
}

sint32 LOSCalculateZ(uint16 x, sint32 y, sint32 z)
{
    FUNCTION_MARKER(0x80077B48, "SCUS_942.40");
    if (y == (sint32)0x80000000)
        arithmetic_fault(0x80077B48, 0x80077B4C);
    xport_gte_write_data(0, (0u - y) << 16 | x);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x180001);
    return (sint32)xport_gte_read_data(19);
}

INFRARED infrared = {.images_pending = 1};
const uint32 infrared_filter_colour = 0x360087F9;
static const uint32 infrared_mode_colours[2] = {0xFF00FF00, 0x360087F9};
static const uint32 infrared_trail_colours[3] = {0x20621A05, 0x20956807, 0x20ABA500};

void infrared_reset_loans(void)
{
    hd_infrared_reset();
    memset(infrared.rings, 0, sizeof(infrared.rings));
    hmd_submission.limit = NULL;
    hmd_submission.exhausted = 0;
    hmd_submission.infrared = 0;
}

uint32 EGSDisplayInfraredOn(VIEW *view, sint32 mode)
{
    FUNCTION_MARKER(0x800CFC9C, "SCUS_942.40");
    uint32 *storage = EGSDisplayPacketAreaMalloc(INFRARED_RING_COUNT * INFRARED_RING_BYTES);
    if (!storage || mode < 0 || mode >= 2)
        abort();
    view->flags |= 16;
    infrared.colour = infrared_mode_colours[mode];
    for (uint32 idx = 0; idx < INFRARED_RING_COUNT; ++idx)
    {
        infrared.rings[idx] = (INFRARED_RING){.storage = storage + idx * (INFRARED_RING_BYTES / sizeof(uint32))};
    }
    infrared.next_ring = 0;
    return 0;
}

uint32 EGSDisplayInfraredOff(VIEW *view)
{
    FUNCTION_MARKER(0x800CFD84, "SCUS_942.40");
    view->flags &= 0xFFEF;
    return render_packets_reclaim(view->flags);
}

sint32 InitImages(void)
{
    FUNCTION_MARKER(0x800D0000, "SCUS_942.40");
    hd_infrared_reset();
    for (uint32 idx = 0; idx < INFRARED_RING_COUNT; ++idx)
    {
        infrared.rings[idx].begin = NULL;
    }
    infrared.next_ring = 0;
    return -68;
}

void infrared_sort_trails(void)
{
    if (hd_native())
    {
        hd_infrared_trails(infrared.next_ring, infrared_trail_colours);
        return;
    }
    for (uint32 trail = 1; trail < 4; ++trail)
    {
        uint32 idx = (infrared.next_ring + trail) % INFRARED_RING_COUNT;
        INFRARED_RING *ring = &infrared.rings[idx];
        uint32 *packet = ring->begin;
        if (!ring->count || !packet || (uintptr)packet >= (uintptr)ring->end)
            continue;
        uint32 *first_packet = ring->starts[0];
        do
        {
            render_packet_require_output(packet, 24);
            if (packet == first_packet)
                first_packet = ring->starts[0];
            uint32 depth = packet[5] - 8 * trail;
            if (depth < 4)
                depth = 4;
            packet[1] = infrared_trail_colours[trail - 1];
            if (depth < 8189)
            {
                GsNativeOT *ot = render_view_ordering(render_frame.present_index);
                RENDER_OT_TARGET target = {ot, 0};
                AddPrim(render_ordering_slot(&target, (sint32)(depth & 0xFFFFFFFC)), packet);
            }
            packet += 6;
        } while ((uintptr)packet < (uintptr)ring->end);
    }
}

#include "psx.h"

static sint32 EGSTextureGetSpriteXY(const SPRITE *sprite, uint16 pos[2]);

static SPRITE sprite_resources[SPRITE_RESOURCE_COUNT];

typedef struct
{
    SPRITE sprs[SPRITE_TEMPORARY_COUNT];
    sint32 allocation[SPRITE_TEMPORARY_COUNT];
} TEMPORARY_SPRITES;

static TEMPORARY_SPRITES sprite_temporary;

void SpriteCreateMulti(SPRITE_GROUP *group, sint32 count, SPRITE *sprs)
{
    FUNCTION_MARKER(0x80039778, "SCUS_942.40");
    uint16 pos[2];
    SPRITE *spr, *cursor = sprs;
    uint32 remaining = count, offset;
    sint32 avg_x, avg_y;
    int have_position = 0;
    group->y = 0;
    group->x = 0;
    group->sprites = cursor;
    group->count = count;
    if (remaining)
    {
        do
        {
            spr = cursor;
            if (cursor)
                ++cursor;
            EGSTextureGetSpriteXY(spr, pos);
            --remaining;
            if (spr)
                have_position = 1;
            if (!have_position)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF 80039778: missing initial sprite position\n"));
                abort();
            }
            offset = pos[0] - ((uint16)gs_projection_center()[0]);
            group->x = (sint16)(uint16)((uint16)group->x + offset);
            offset = pos[1] - ((uint16)gs_projection_center()[1]);
            group->y = (sint16)(uint16)((uint16)group->y + offset);
        } while (remaining);
    }
    avg_x = group->x;
    if (!count)
        xport_mips_break(7);
    avg_x /= count;
    avg_y = group->y;
    avg_y /= count;
    group->x = (sint16)(uint16)avg_x;
    group->y = (sint16)(uint16)avg_y;
}

void SpriteClearMulti(SPRITE_GROUP *group)
{
    FUNCTION_MARKER(0x800398A0, "SCUS_942.40");
    group->count = 0;
}

void SpriteSetMultiXY(SPRITE_GROUP *group, sint16 x, sint16 y)
{
    uint32 dx, dy, idx;
    SPRITE *spr;
    sint32 more;
    FUNCTION_MARKER(0x800398A8, "SCUS_942.40");
    dx = x - group->x;
    dy = y - group->y;
    if (group->count > 0)
    {
        idx = 0;
        do
        {
            spr = group->sprites + idx;
            ++idx;
            spr->image.x = (sint16)(uint16)((uint32)((uint16)spr->image.x) + dx);
            spr->image.y = (sint16)(uint16)((uint32)((uint16)spr->image.y) + dy);
            more = (sint32)idx < group->count;
        } while (more != 0);
    }
    group->x = x;
    group->y = y;
}

void SpriteShowMulti(VIEW *owner, SPRITE_GROUP *group)
{
    uint32 idx;
    SPRITE *spr;
    sint32 more;
    FUNCTION_MARKER(0x80039920, "SCUS_942.40");
    if (group->count <= 0)
        return;
    idx = 0;
    do
    {
        ++idx;
        spr = group->sprites + (idx - 1);
        spr->node = EGSListAdd(&owner->sprites, spr);
        spr->held = 0;
        more = (sint32)idx < group->count;
    } while (more != 0);
}

void SpriteHideMulti(VIEW *owner, SPRITE_GROUP *group)
{
    uint32 idx;
    sint32 more;
    FUNCTION_MARKER(0x800399AC, "SCUS_942.40");
    if (group->count <= 0)
        return;
    idx = 0;
    do
    {
        ++idx;
        EGSDisplayDeleteSprite(owner, (group->sprites + (idx - 1)));
        more = (sint32)idx < group->count;
    } while (more != 0);
}

void SpriteSuperSetXY(SPRITE *sprs, sint32 count, sint32 cx, sint16 y)
{
    uint32 x = cx;
    uint32 first_width, second_width, second_half, third_width, third_half, fourth_half;
    uint32 left, right, fourth_width, fifth_half;
    FUNCTION_MARKER(0x80039B44, "SCUS_942.40");
    switch (count)
    {
        case 2:
            first_width = sprs[0].image.w;
            second_width = sprs[1].image.w;
            sprs[0].image.y = y;
            sprs[1].image.y = y;
            left = x - (first_width >> 1);
            right = x + (second_width >> 1);
            sprs[0].image.x = (sint16)(uint16)left;
            sprs[1].image.x = (sint16)(uint16)right;
            break;
        case 3:
            second_width = sprs[1].image.w;
            first_width = sprs[0].image.w;
            third_width = sprs[2].image.w;
            sprs[0].image.y = y;
            sprs[1].image.x = (sint16)(uint16)x;
            sprs[1].image.y = y;
            sprs[2].image.y = y;
            second_half = second_width >> 1;
            left = x - (first_width >> 1) - second_half;
            right = x + (third_width >> 1) + second_half;
            sprs[0].image.x = (sint16)(uint16)left;
            sprs[2].image.x = (sint16)(uint16)right;
            break;
        case 1:
            sprs[0].image.x = (sint16)(uint16)x;
            sprs[0].image.y = y;
            break;
        case 4:
            first_width = sprs[0].image.w;
            second_width = sprs[1].image.w;
            second_half = sprs[1].image.w >> 1;
            sprs[0].image.y = y;
            sprs[1].image.y = y;
            sprs[2].image.y = y;
            sprs[3].image.y = y;
            sprs[0].image.x = (sint16)(uint16)(x - (first_width >> 1) - second_width);
            third_width = sprs[2].image.w;
            sprs[1].image.x = (sint16)(uint16)(x - second_half);
            fourth_half = sprs[3].image.w >> 1;
            sprs[2].image.x = (sint16)(uint16)(x + (third_width >> 1));
            right = sprs[2].image.w + x + fourth_half;
            sprs[3].image.x = (sint16)(uint16)right;
            break;
        case 5:
            left = x - ((uint32)sprs[0].image.w >> 1) - sprs[1].image.w - (sprs[2].image.w >> 1);
            second_half = sprs[1].image.w >> 1;
            third_half = sprs[2].image.w >> 1;
            sprs[0].image.y = y;
            sprs[1].image.y = y;
            sprs[2].image.x = (sint16)(uint16)x;
            sprs[2].image.y = y;
            sprs[3].image.y = y;
            sprs[4].image.y = y;
            sprs[0].image.x = (sint16)(uint16)left;
            right = x + (sprs[3].image.w >> 1);
            sprs[1].image.x = (sint16)(uint16)(x - second_half - third_half);
            right += sprs[2].image.w >> 1;
            left = x + ((uint32)sprs[2].image.w >> 1);
            sprs[3].image.x = (sint16)(uint16)right;
            fourth_width = sprs[3].image.w;
            fifth_half = sprs[4].image.w >> 1;
            sprs[4].image.x = (sint16)(uint16)(fourth_width + left + fifth_half);
            break;
        default:
            break;
    }
}

SPRITE *SpriteGet(sint32 idx)
{
    FUNCTION_MARKER(0x80039F60, "SCUS_942.40");
    /* immutable empty groups use first-index255 with count0 */
    if (idx == 255)
        return NULL;
    /* authorized sf-sprite-catalogue-domain native guard */
    if ((uint32)idx >= SPRITE_RESOURCE_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: sprite resource index outside catalogue: %d\n", idx));
        abort();
    }
    return sprite_resources + idx;
}

uint32 SpriteInitTemporary(void)
{
    uint32 idx;
    FUNCTION_MARKER(0x8003A050, "SCUS_942.40");
    for (idx = 0; idx < SPRITE_TEMPORARY_COUNT; ++idx)
    {
        sprite_temporary.sprs[idx].node = NULL;
        sprite_temporary.sprs[idx].held = 0;
        sprite_temporary.allocation[idx] = -1;
    }
    return 0;
}

SPRITE *SpriteGetTemporary(sint32 count)
{
    uint32 start, idx, length;
    FUNCTION_MARKER(0x8003A090, "SCUS_942.40");
    /* authorized sf-temporary-sprite-allocation-boundaries repair */
    if (count <= 0 || count > SPRITE_TEMPORARY_COUNT)
        return NULL;
    length = count;
    for (start = 0; start <= SPRITE_TEMPORARY_COUNT - length; ++start)
    {
        for (idx = 0; idx < length; ++idx)
        {
            if (sprite_temporary.allocation[start + idx] >= 0)
                break;
        }
        if (idx != length)
            continue;
        sprite_temporary.allocation[start] = count;
        for (idx = 1; idx < length; ++idx)
        {
            sprite_temporary.allocation[start + idx] = 0;
        }
        return sprite_temporary.sprs + start;
    }
    return NULL;
}

uint32 SpriteDisposeTemporary(SPRITE *block)
{
    uintptr address = (uintptr)block;
    uintptr base = (uintptr)sprite_temporary.sprs;
    uint32 idx, offset;
    sint32 length;
    FUNCTION_MARKER(0x8003A1A8, "SCUS_942.40");
    /* authorized sf-temporary-sprite-allocation-boundaries repair */
    if (address < base || address - base >= sizeof(sprite_temporary.sprs) || (address - base) % sizeof(SPRITE))
        return 2;
    idx = (uint32)((address - base) / sizeof(SPRITE));
    length = sprite_temporary.allocation[idx];
    if (length <= 0 || (uint32)length > SPRITE_TEMPORARY_COUNT - idx)
        return 3;
    for (offset = 1; offset < (uint32)length; ++offset)
    {
        if (sprite_temporary.allocation[idx + offset] != 0)
            return 3;
    }
    for (offset = 1; offset < (uint32)length; ++offset)
    {
        sprite_temporary.allocation[idx + offset] = -1;
    }
    sprite_temporary.allocation[idx] = -1;
    return 0;
}

sint32 EGSDisplayAddSprite(VIEW *owner, SPRITE *spr)
{
    FUNCTION_MARKER(0x800C7B20, "SCUS_942.40");
    spr->held = 0;
    if (owner->share_mode > 0)
        spr->node = NULL;
    else
    {
        spr->node = EGSListAdd(&owner->sprites, spr);
    }
    return 0;
}

sint32 EGSDisplayDeleteSprite(VIEW *owner, SPRITE *spr)
{
    FUNCTION_MARKER(0x800C7B68, "SCUS_942.40");
    if (spr)
    {
        LIST_NODE *node = spr->node;
        if (node)
        {
            EGSListRemove(&owner->sprites, node);
            spr->node = NULL;
        }
        // authorized sf-text-hidden-glyph-reservation repair
        spr->held = 0;
    }
    return 0;
}

sint32 EGSTextureCreateSprite(const TEXTURE_RESOURCE *tex, SPRITE *spr, sint32 x, sint32 y, uint32 width, uint16 height)
{
    FUNCTION_MARKER(0x800DE120, "SCUS_942.40");
    if (!tex)
        return 19;
    uint32 format = tex->mode & 3;
    uint32 page = GetTPage(format, 0, tex->pixels.x, tex->pixels.y) & 31;
    uint32 shift = 2 - format & 31;
    spr->image.attribute = format << 24;
    uint32 origin_x = ((uint16)gs_projection_center()[0]);
    spr->image.x = (sint16)(uint16)(x - origin_x);
    uint32 origin_y = ((uint16)gs_projection_center()[1]);
    spr->image.y = (sint16)(uint16)(y - origin_y);
    if ((uint16)width)
        spr->image.w = width;
    else
        spr->image.w = (uint32)(uint16)tex->pixels.w << shift;
    if (height)
        spr->image.h = height;
    else
        spr->image.h = tex->pixels.h;
    spr->image.tpage = page;
    spr->image.mx = (uint32)spr->image.w >> 1;
    spr->image.my = (uint32)spr->image.h >> 1;
    spr->image.u = ((uint32)tex->pixels.x - ((page < 16 ? page : page - 16) << 6)) << shift;
    spr->image.v = tex->pixels.y;
    spr->image.cx = (sint16)(uint16)(uint32)((uint16)tex->palette.x);
    uint32 palette_y = (uint16)tex->palette.y;
    spr->image.r = 128;
    spr->image.g = 128;
    spr->image.b = 128;
    spr->image.rotate = 0;
    spr->image.scalex = 4096;
    spr->image.scaley = 4096;
    spr->depth = 0;
    spr->image.cy = (sint16)(uint16)palette_y;
    return 0;
}

static sint32 EGSTextureGetSpriteXY(const SPRITE *sprite, uint16 pos[2])
{
    FUNCTION_MARKER(0x800DE2DC, "SCUS_942.40");
    if (!sprite)
        return 22;
    uint32 x = (uint16)sprite->image.x;
    uint32 base_x = ((uint16)gs_projection_center()[0]);
    pos[0] = x + base_x;
    uint32 y = (uint16)sprite->image.y;
    uint32 base_y = ((uint16)gs_projection_center()[1]);
    pos[1] = y + base_y;
    return 0;
}

sint32 EGSTextureSetSpriteTransparency(SPRITE *sprite, sint32 mode)
{
    FUNCTION_MARKER(0x800DE31C, "SCUS_942.40");
    if (!sprite)
        return 22;
    uint32 flags = sprite->image.attribute & 0x8FFFFFFF;
    sprite->image.attribute = flags;
    if (mode != 4)
        sprite->image.attribute = flags | 0x40000000 | ((uint32)mode & 3) << 28;
    return 0;
}

static sint32 sprite_recalculate_center(SPRITE_GROUP *group)
{
    FUNCTION_MARKER(0x80039A28, "SCUS_942.40");
    uint16 pos[2];
    uint32 idx = 0, relative;
    SPRITE *sprite;
    sint32 count = group->count;
    sint32 avg_x, avg_y;
    int produced = 0;
    if (count > 0)
    {
        do
        {
            ++idx;
            sprite = group->sprites;
            if (sprite)
            {
                sprite += idx - 1;
            }
            EGSTextureGetSpriteXY(sprite, pos);
            if (sprite)
                produced = 1;
            if (!produced)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF 80039A28: missing initial sprite position\n"));
                abort();
            }
            relative = pos[0] - ((uint16)gs_projection_center()[0]);
            group->x = (sint16)(uint16)((uint16)group->x + relative);
            relative = pos[1] - ((uint16)gs_projection_center()[1]);
            count = group->count;
            group->y = (sint16)(uint16)((uint16)group->y + relative);
        } while ((sint32)idx < count);
    }
    avg_x = group->x;
    count = group->count;
    if (!count)
        xport_mips_break(7);
    avg_x /= count;
    avg_y = group->y;
    count = group->count;
    if (!count)
        xport_mips_break(7);
    avg_y /= count;
    group->x = (sint16)(uint16)avg_x;
    group->y = (sint16)(uint16)avg_y;
    return count;
}

uint32 sprite_fog(SPRITE *spr, sint32 depth)
{
    FUNCTION_MARKER(0x800CDBC8, "SCUS_942.40");
    uint32 near_depth = render_fog.configured_parameters & 0xFFFF;
    sint32 span = (sint32)(4096 - near_depth) >> ((render_fog.configured_parameters >> 16) - 1 & 31);
    uint32 far_depth = near_depth + span;
    if (!render_fog.active_parameters)
        return 0;
    uint32 within = depth < (sint32)far_depth;
    if ((sint32)near_depth >= depth)
        return within;
    if (!within)
    {
        spr->image.b = (uint8)0;
        spr->image.g = (uint8)0;
        spr->image.r = (uint8)0;
        return 0;
    }
    uint32 remaining = far_depth - depth;
    uint32 b = spr->image.b * remaining / span;
    spr->image.r = (uint8)(spr->image.r * remaining / span);
    spr->image.g = (uint8)(spr->image.g * remaining / span);
    spr->image.b = (uint8)b;
    return b;
}
