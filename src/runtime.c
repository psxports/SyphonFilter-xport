#include "game.h"

#include "runtime.h"

#include "events.h"
#include "init.h"
#include "interface.h"
#include "menu.h"

#include "actor.h"
#include "collision.h"
#include "graphics.h"
#include "mission.h"
#include "movie.h"
#include "psx.h"
#include "text.h"

#include "psx_press.h"
#include "psx_spu.h"
#include "xport.h"

#include "file.h"
#include "hd.h"
#include "hmd.h"
#include "psx_gpu.h"
#include "render.h"
#include "system.h"

static uint32 EGSDeviceSetVideoType(uint32 mode);

uint32 game_update_clock;
uint32 scene_update_clock;

/* Original PsyQ graph type storage */
const uint32 xport_gpu_graph_type_address = 0;
const uint32 xport_cd_ready_callback_address = 0;
const uint32 xport_cd_sync_callback_address = 0;
const uint32 xport_cd_status_address = 0;
const uint32 xport_cd_setloc_table_address = 0;
const uint32 xport_spu_register_pointer_address = 0x801150F8;

static uint32 psyq_main(void);
void graphics_bind(void);
void debug_flow_update(void);

static void MainLoop(void);

static void cleanup(void)
{
    video_schedule(0);
    hd_reset();
    watchdog_stop();
    xport_audio_shutdown();
    (void)psx_bios_vsync_exchange((PsxVsyncCallbacks){0});
    DrawSyncCallback(NULL);
    for (uint32 slot = 0; slot < 8; ++slot)
    {
        setIntrVSync(slot, NULL);
    }
    for (uint32 channel = 0; channel < 7; ++channel)
    {
        setIntrDMA(channel, NULL);
    }
    for (sint32 interrupt = 0; interrupt < 11; ++interrupt)
    {
        InterruptCallback(interrupt, NULL);
    }
    DecDCTinCallback(NULL);
    DecDCToutCallback(NULL);
    SpuSetTransferCallback(NULL);
    graphics_stop();
    sector_face_activity_release(&level_sector_activity);
    level_activation_release();
    render_ordering_release();
    render_packets_release();
    common_texture_resources_release();
    level_terrain_generators_release();
    level_sector_groups_release();
    level_objects_release();
    level_definitions_release();
    animation_terrain_res_release();
    hmd_projection_release();
    memory_release();
#if defined(_WIN32)
    xport_set_quit_handoff(NULL);
#endif
}

void xport_main(void)
{
    graphics_bind();
    xport_set_cleanup(cleanup);
#if defined(_WIN32)
    xport_set_quit_handoff(watchdog_stop);
#endif
    psyq_main();
}

static void psyq_SetGeomOffset(uint32 x, uint32 y);
static uint32 EGSDeviceCounterInitSystemClock(void);
static uint32 SysInit(uint32 request);
static uint32 psyq_main(void);

uint32 SysLoadData(const char *filename, GAME_FILE_BUFFER *output, uint32 size);
uint32 EGSDisplayInit(void);
sint32 CdInit(void);

uint32 TerrainUpdateActivation(uint8 force);

uint32 CheckStreamRequests(uint8 skip_submit);

uint32 EGSDisplaySort(uint32 enabled, sint32 elapsed);
uint32 EGSDisplayMalloc(sint32 bytes);

static uint32 psyq_main(void)
{
    FUNCTION_MARKER(0x8001457C, "SCUS_942.40");
    system_init();
    EGSDeviceSetVideoType(0);
    MainLoop();
    return 0;
}

static uint32 EGSDeviceSetVideoType(uint32 mode)
{
    FUNCTION_MARKER(0x800D7758, "SCUS_942.40");
    return SetVideoMode((sint16)mode);
}

static void MainLoop(void)
{
    FUNCTION_MARKER(0x800145B4, "SCUS_942.40");
    CONTROLLER_RECORD *pad;
    char path[32];
    uint16 w, h;
    uint8 request;
    HD_CLOCK clock = {0};
    game_update_clock = 0;
    player_demo.level_idx = 0;
    player_demo.active = 0;
    if (game_mode.cur == 2)
        goto transition;
initialize:
    request = game_mode.requested;
    if (request == 5)
        SysStatePush(4);
    else
        SysInit(request);
    if (game_mode.cur == 2)
        goto transition;
    hd_clock_reset(&clock, 3);
    hd_capture(clock.generation);
    for (;;)
    {
        if (xport_isquit())
            return;
        uint32 frame_mode = game_mode.cur;
        uint32 fields = (view_at(0)->flags & 2) ? 1 : (SysIsPaused() ? 2 : 3);
        uint32 generation = clock.generation;
        gpu_frame_begin();
        video_schedule(1);
        video_poll();
        uint32 steps = hd_clock_begin(&clock, fields);
        if (generation != clock.generation)
        {
            hd_capture(clock.generation);
        }
        uint8 handoff = hd_begin(steps);
        if (handoff)
        {
            hd_reset();
        }
        for (uint32 step = 0; step < steps; ++step)
        {
            hd_models_begin();
            game_update_clock += 1;
            EGSDeviceControllerPoll();
            debug_flow_update();
            switch (game_mode.cur)
            {
                case 3u:
                    if (movie_playback.active == 0)
                        SysStopMovie();
                    else
                        SysPostMessage(4, 5, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
                    break;
                case 0u:
                case 5u:
                    SysExecute();
                    {
                        GAME_OBJECT *player = player_actor;
                        game_session.updates += 1;
                        MovementAddGobj(player);
                    }
                    break;
                case 4u:
                    TitleExecute();
                    break;
                case 7u:
                    menu_tick();
                    {
                        uint32 mode = game_mode.cur;
                        if (mode == 7)
                            CheckStreamRequests(0);
                        else
                        {
                            game_mode.cur = 0;
                            StreamSynchronous();
                            game_mode.cur = mode;
                        }
                    }
                    break;
                case 8u:
                    EGSDeviceControllerRead(&pad, 0);
                    {
                        uint32 cross = 0;
                        if (pad->status != 0xFF)
                            cross = controller_button_mask(pad, 6);
                        if (cross != 0 || player_demo.active != 0)
                        {
                            TextRemoveString(TextReplaceString(mission_loading_prompt_handle, "") & 0xFFFF);
                            TextRemoveWindowNow(interface_control.text_window);
                            InterfaceForceOff();
                            mission_loading_prompt_handle = 0xFFFF;
                            interface_control.text_window = 0xFF;
                            EGSDisplayMalloc(memory_available());
                            uint32 demo = player_demo.active;
                            player_demo_clear();
                            if (demo != 0)
                            {
                                uint32 level = ((sint16)level_metadata.selected_level);
                                level_resource_path(path, sizeof(path), LEVEL_PATH_DEMO, (sint32)level);
                                player_demo_load(path);
                            }
                            SysStatePop();
                        }
                        else
                            TextUpdate();
                        if ((game_update_clock & 15) == 0)
                        {
                            uint32 marker = mission_loading_prompt_handle;
                            if (marker != 0xFFFF)
                            {
                                uint32 blink = (game_update_clock & 16) >> 4;
                                TextSetStringIntensity(marker, 200 * blink & 0xFF, 200 * blink & 0xFF, 255 * blink & 0xFF);
                            }
                        }
                    }
                    break;
                case 9u:
                    MovementRemoveGobj(player_actor);
                    view_at(3)->flags = (uint16)(view_at(3)->flags & 0xFFFE);
                    CheckStreamRequests(0);
                    transition_tick();
                    break;
                default:
                    break;
            }
            uint32 dy = ((uint16)display_calibration.y);
            uint32 dx = ((uint16)display_calibration.x);
            if ((display_calibration.x < 0 ? -display_calibration.x : (sint32)display_calibration.x) >= 17 || ((sint16)dy < 0 ? -((sint16)dy) : (sint32)(sint16)dy) >= 17)
            {
                dy = 0;
                dx = 0;
                display_calibration.y = ((uint16)0);
                display_calibration.x = ((uint16)0);
            }
            EGSDeviceGraphicsGetResolution(&w, &h);
            uint32 sort_mode = game_mode.sort_mode;
            gs_projection_center()[0] = (sint16)(uint16)(dx + (((sint16)w) >> 1));
            uint32 mode = game_mode.cur;
            gs_projection_center()[1] = (sint16)(uint16)(dy + (((sint16)h) >> 1));
            if (sort_mode == mode)
            {
                uint32 paused = SysIsPaused() & 0xFF;
                uint32 tick = 0x7FFFFFFF;
                if (paused == 0)
                    tick = scene_update_clock;
                EGSDisplaySort(paused == 0, tick);
            }
            else
            {
                EGSDisplayNoSort();
                mode = game_mode.cur;
                if (mode == 6)
                    SysStatePop();
                else
                    game_mode.sort_mode = mode;
                GAME_OBJECT *player = player_actor;
                if (player != NULL)
                {
                    ANIMATION *anim = player->animation;
                    if (anim != NULL)
                    {
                        anim->faces = NULL;
                        anim = player->animation;
                        anim->flags[2] &= 0xFD;
                    }
                }
            }
            hd_capture(clock.generation);
            hd_clock_commit(&clock);
            if (game_mode.cur != frame_mode)
            {
                hd_clock_reset(&clock, fields);
                hd_capture(clock.generation);
                break;
            }
        }
        if (handoff)
        {
            hd_clock_reset(&clock, fields);
            hd_capture(clock.generation);
            if (gpu_get_raster())
            {
                // publish the completed draw page before returning to OG
                gs_publish_display_buffer();
            }
        }
        video_schedule(0);
        gpu_frame_end();
        if (!gpu_present())
        {
            abort();
        }
        hd_preview(hd_clock_phase(&clock));
        if (game_mode.cur == 2)
        {
            goto transition;
        }
    }
transition:
    if (game_mode.requested == 2)
    {
        game_mode.depth = 1;
        game_mode.requested = 4;
    }
    else
        SysStatePop();
    goto initialize;
}

static uint32 SysInit(uint32 request)
{
    FUNCTION_MARKER(0x80014D6C, "SCUS_942.40");
    uint32 phase = request & 0xFF;
    game_update_clock = 0;
    EGSDeviceCounterStopSystemClock(0);
    memory_init(MEMORY_CAPACITY_BYTES);
    EGSDeviceCounterStopSystemClock(0);
    if (phase == 3)
    {
        sint32 object_count = level_metadata.object_count;
        if (object_count > 0)
        {
            LEVEL_OBJECT_TABLE objects = level_object_table();
            for (sint32 idx = 0; idx < object_count; ++idx)
            {
                GAME_OBJECT *actor = level_object_from(objects, idx)->actor;
                ANIMATION_MASTER *master = NULL;
                if (actor != NULL)
                {
                    ANIMATION *anim = actor->animation;
                    if (anim != NULL)
                        master = anim->master;
                    if (master != NULL && (master->flags & 0x400000) != 0)
                        master->res->bindings = NULL;
                }
            }
        }
    }
    if (phase == 1)
    {
        EGSDeviceGraphicsInit(384, 240, 0);
        EGSDeviceCounterInitSystemClock();
        CdInit();
        SysLoadTextureCacheOverlay(GAME_MODULE_MOVIE);
        EGSDeviceControllerInit();
        EGSDisplayInit();
        if (game_mode.depth != 1)
            game_mode.depth = 1;
    }
    else
    {
        EGSDisplayInit();
        EGSDisplayReinitCameras();
        EGSDeviceRender();
        EGSDeviceRender();
        PauseTerrainStream();
        UnpauseTerrainStream();
        graphics_break_draw();
    }
    SysLoadOverlay(GAME_MODULE_INIT);
    SYSCasInit();
    SYSCameraInit();
    SYSMovementInit();
    SYSGameInit();
    ShadowInit();
    for (sint32 idx = EVENT_CAPACITY - 1; idx >= 0; --idx)
    {
        events_pending.events[idx].kind = 0;
    }
    events_pending.count = 0;
    GameSysTableHook();
    hotbox_actions_enabled = 0;
    init_level(phase);
    if (phase == 1)
        SysStatePush(4);
    else
        TerrainUpdateActivation(1);
    player_demo.window = 0xFF;
    return 0xFF;
}

static void psyq_SetGeomOffset(uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x800EB904, "SCUS_942.40");
    SetGeomOffset((sint32)(sint16)x, (sint32)(sint16)y);
}

static uint32 EGSDeviceCounterInitSystemClock(void)
{
    FUNCTION_MARKER(0x800D88FC, "SCUS_942.40");
    device_periodic.ticks = 0;
    device_periodic.head = NULL;
    device_periodic.locked = 0;
    video_start_clock();
    return 0;
}

static void __do_global_dtors(void)
{
    FUNCTION_MARKER(0x800E3EC4, "SCUS_942.40");
    /* the table count is zero on both entry paths */
}

#include "level.h"
#include "player.h"
#include "save.h"
#include "sound.h"
#include "title.h"

static void game_mode_set(uint32 mode, sint32 init);

GAME_MODE game_mode = {.depth = 1, .requested = 1};

void SysStatePush(uint32 mode)
{
    FUNCTION_MARKER(0x80016020, "SCUS_942.40");
    uint32 prev_depth = game_mode.depth;
    uint32 depth;
    if (prev_depth >= 10)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_system, 1530);
        DEBUG_OUTPUT(fputs("SF: Invalid mode stack push index\n", stderr));
        abort();
    }
    depth = prev_depth + 1;
    game_mode.depth = depth;
    game_mode.stack[depth] = mode;
    game_mode_set(mode, 1);
}

void SysStatePop(void)
{
    FUNCTION_MARKER(0x80016094, "SCUS_942.40");
    uint32 depth = game_mode.depth;
    uint32 prev_depth, mode;
    if (!depth || depth > 10)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_system, 1547);
        DEBUG_OUTPUT(fputs("SF: Invalid mode stack pop index\n", stderr));
        abort();
    }
    prev_depth = depth - 1;
    mode = game_mode.stack[prev_depth];
    game_mode.depth = prev_depth;
    game_mode_set(mode, 0);
}

static void game_mode_set(uint32 mode, sint32 init)
{
    FUNCTION_MARKER(0x80015E80, "SCUS_942.40");
    game_mode.cur = mode;
    switch (mode)
    {
        case 0:
            sound_pause(0);
            UnpauseTerrainStream();
            break;
        case 1:
        case 2:
        case 5:
        case 6:
        case 8:
        case 9:
            break;
        case 3:
            PauseTerrainStream();
            break;
        case 4:
            if (init != 0)
            {
                void *heap;
                SysStopXA();
                StreamSynchronous();
                heap = level_memory.resource;
                movie_resume_callback = NULL;
                if (heap != 0)
                {
                    player_actor = NULL;
                    EGSDisplayStopLevel();
                    EGSDisplayFlush();
                    graphics_sync(0);
                }
                SysLoadOverlay(GAME_MODULE_TITLE);
                SysLoadTextureCacheOverlay(GAME_MODULE_MOVIE);
                if (level_memory.resource != 0)
                {
                    EGSDisplayFlush();
                    memory_set_heap(level_memory.resource);
                    EGSDisplayResetOTs();
                    EGSDisplayMalloc(memory_available());
                }
            }
            break;
        case 7:
            if (init != 0)
            {
                uint32 flags = view_at(3)->flags;
                view_at(3)->flags = (uint16)(flags & 0xFFFE);
                SysStall(GAME_MODULE_MENU, 14, &program_menu_ready);
            }
            break;
        case 10:
            EGSDebugAssert(1, NULL, diagnostic_file_system, 1462);
            break;
        default:
            EGSDebugAssert(1, NULL, diagnostic_file_system, 1467);
            break;
    }
}

static void SysSetState(uint32 mode)
{
    uint32 depth;
    FUNCTION_MARKER(0x800160F4, "SCUS_942.40");
    depth = game_mode.depth;
    if (depth > 10)
    {
        DEBUG_OUTPUT(fputs("SF: Invalid mode stack replacement index\n", stderr));
        abort();
    }
    game_mode.stack[depth] = mode;
    game_mode_set(mode, 1);
}

sint32 SysHalt(sint8 mode)
{
    sint32 text_reply;
    FUNCTION_MARKER(0x80016184, "SCUS_942.40");
    EGSDeviceControllerVibrate(2, 0, 0);
    view_at(3)->flags = (uint16)(view_at(3)->flags & 0xFFFE);
    if ((uint8)mode == 3)
        SysStopAllSongs();
    else
        SysStopSound();
    if ((uint8)mode == 5)
        demo_hide();
    SysStatePush(2);
    text_reply = TextInitialize(0);
    game_mode.requested = mode;
    return text_reply;
}

sint32 SysChangeLevel(uint32 level)
{
    sint32 halt_reply;
    FUNCTION_MARKER(0x80014D24, "SCUS_942.40");
    if (level >= 21)
        level = 0;
    mission_checkpoint.valid = (uint8)0;
    halt_reply = SysHalt(4);
    level_metadata.selected_level = (uint16)level;
    return halt_reply;
}

uint32 SysIsPaused(void)
{
    uint32 mode;
    FUNCTION_MARKER(0x80016160, "SCUS_942.40");
    mode = game_mode.cur;
    if (mode == 0)
        return 0;
    return mode - 5 >= 2;
}

void GameSysTableHook(void)
{
    FUNCTION_MARKER(0x80016AFC, "SCUS_942.40");
    /* the default catalogue now has static native lifetime */
}

static void SysUnhalt(void)
{
    FUNCTION_MARKER(0x80016220, "SCUS_942.40");
    UnpauseTerrainStream();
    SysStatePop();
    game_mode.requested = 0;
}

uint32 SysSaveScreen(void)
{
    FUNCTION_MARKER(0x80016128, "SCUS_942.40");
    GameSysSetLetterBoxMode(3);
    PauseTerrainStream();
    SysStatePush(4);
    return title_save();
}

GAME_SESSION game_session;

#include "chopper.h"

#include "catacomb.h"
#include "museum.h"
#include "museum2.h"
#include "psx_gpu.h"

typedef struct
{
    GAME_MODULE_ID module;
    uint8 ready;
} MODULE_CACHE;

static MODULE_CACHE cache;

static void require_cached(GAME_MODULE_ID module)
{
    XASSERT(module == GAME_MODULE_MENU || module == GAME_MODULE_MOVIE);
    if (module != GAME_MODULE_MENU && module != GAME_MODULE_MOVIE)
    {
        DEBUG_OUTPUT(fputs("SF: invalid native cached module\n", stderr));
        abort();
    }
}

void SysLoadOverlay(GAME_MODULE_ID module)
{
    FUNCTION_MARKER(0x80015A00, "SCUS_942.40");
    DrawSync(0);
    XASSERT((uint32)module < GAME_MODULE_COUNT);
    if ((uint32)module >= GAME_MODULE_COUNT)
    {
        DEBUG_OUTPUT(fputs("SF: invalid native module\n", stderr));
        abort();
    }
    if (module == GAME_MODULE_NONE)
        return;
    if (module == GAME_MODULE_TITLE || module >= GAME_MODULE_BASEEXT)
        cache.ready = 0;
    if (module == GAME_MODULE_MOVIE)
        movie_reset();
    if (module == GAME_MODULE_INIT)
        mission_loading_module_reset();
    mission_objectives_module_reset(module);
    if (module == GAME_MODULE_TITLE || module >= GAME_MODULE_BASEEXT)
    {
        if (module == GAME_MODULE_MUSEUM)
            museum_level = (MUSEUM_LEVEL_STATE){0};
        if (module == GAME_MODULE_CATACOMB)
            catacomb = (CATACOMB_LEVEL_STATE){0};
        if (module == GAME_MODULE_MUSEUM2)
            museum2_level = (MUSEUM2_LEVEL_STATE){0};
        camera_shake_module_reset(module);
        xa_sequence_module_reset(module);
        random_voice_module_reset(module);
        target_control_module_reset(module);
        if (module == GAME_MODULE_CHOPPER)
        {
            chopper_aim_reset();
            chopper_motion_reset();
            chopper_controller_reset();
        }
        if (module == GAME_MODULE_CAVE)
            cave_module_reset();
        if (module == GAME_MODULE_BASEEXT)
        {
            baseext_lighting_reset();
            baseext_particles_reset();
        }
        if (module == GAME_MODULE_PARK)
            park_particles_reset();
        if (module == GAME_MODULE_PARK2)
            park2_module_reset();
        if (module == GAME_MODULE_SUBWAY)
            subway_module_reset();
    }
    if (module == GAME_MODULE_MENU)
        menu_rows_reset();
    if (module == GAME_MODULE_TITLE)
        title_module_reset();
}

void SysLoadTextureCacheOverlay(GAME_MODULE_ID module)
{
    FUNCTION_MARKER(0x80015B68, "SCUS_942.40");
    if (module == GAME_MODULE_NONE)
    {
        cache.ready = 0;
        return;
    }
    require_cached(module);
    if (!cache.ready || cache.module != module)
    {
        SysLoadOverlay(module);
        cache.module = module;
        cache.ready = 1;
    }
}

void SysStreamTextureCacheOverlay(GAME_MODULE_ID module)
{
    FUNCTION_MARKER(0x80015BEC, "SCUS_942.40");
    DrawSync(0);
    require_cached(module);
    if (cache.ready && cache.module == module)
    {
        StallFadeCallback();
        return;
    }
    StreamModuleRequest(module);
    cache.module = module;
    cache.ready = 0;
}

void game_module_stream_complete(GAME_MODULE_ID module)
{
    require_cached(module);
    if (module == GAME_MODULE_MENU)
        menu_rows_reset();
    else
        movie_reset();
    StallFadeCallback();
}

void game_module_cache_publish(uint32 payload)
{
    if (payload >> 24 == 255)
    {
        cache.ready = (uint8)payload == (uint8)'M' && (cache.module == GAME_MODULE_MENU || cache.module == GAME_MODULE_MOVIE);
    }
}

#include <stdio.h>
#include <stdlib.h>

static sint32 faded(void);

static void transition_done(void);
static sint32 halt(void);

PROGRAM_TRANSITION program_transition;

const PROGRAM_TRANSITION_CALLBACK program_menu_ready = {.kind = PROGRAM_TRANSITION_VOID, .invoke.void_function = transition_done};

const PROGRAM_TRANSITION_CALLBACK program_demo_complete = {.kind = PROGRAM_TRANSITION_SIGNED, .invoke.signed_function = halt};

uint32 SysStall(GAME_MODULE_ID module, uint32 rate, const PROGRAM_TRANSITION_CALLBACK *callback)
{
    FUNCTION_MARKER(0x80015CF0, "SCUS_942.40");
    SysStatePush(9);
    program_transition.stream_complete = 0;
    program_transition.faded = 0;
    program_transition.callback = callback;
    program_transition.ticks = 0;
    GameSysSetLetterBoxMode(3);
    EGSDisplayFade(1, rate, faded);
    SysStopXA();
    view_at(3)->flags = (uint16)(view_at(3)->flags & 0xFFFE);
    if (module == GAME_MODULE_NONE)
    {
        program_transition.stream_complete = 1;
        return 1;
    }
    program_transition.module = module;
    SysStreamTextureCacheOverlay(module);
    return 1;
}

sint32 StallFadeCallback(void)
{
    FUNCTION_MARKER(0x80015CD0, "SCUS_942.40");
    program_transition.stream_complete = 1;
    return 1;
}

static sint32 faded(void)
{
    FUNCTION_MARKER(0x80015CE0, "SCUS_942.40");
    program_transition.faded = 1;
    return 1;
}

static void invoke(const PROGRAM_TRANSITION_CALLBACK *callback)
{
    XASSERT(callback != NULL);
    if (!callback)
        abort();
    switch (callback->kind)
    {
        case PROGRAM_TRANSITION_VOID:
            callback->invoke.void_function();
            return;
        case PROGRAM_TRANSITION_SIGNED:
            (void)callback->invoke.signed_function();
            return;
        case PROGRAM_TRANSITION_UNSIGNED:
            (void)callback->invoke.unsigned_function();
            return;
        default:
            abort();
    }
}

void transition_tick(void)
{
    uint16 ticks;
    uint8 faded;
    FUNCTION_MARKER(0x80015DC8, "SCUS_942.40");
    faded = program_transition.faded;
    ticks = program_transition.ticks + 1;
    program_transition.ticks = ticks;
    if (!faded && (sint16)ticks >= 31)
    {
        program_transition.faded = 1;
        EGSDisplayFadeFull();
    }
    else if ((sint16)program_transition.ticks >= 76)
    {
        SysLoadOverlay(program_transition.module);
        program_transition.stream_complete = 1;
    }
    if (!program_transition.stream_complete)
        return;
    if (!program_transition.faded)
        return;
    invoke(program_transition.callback);
}

static void transition_done(void)
{
    FUNCTION_MARKER(0x80015CA0, "SCUS_942.40");
    InterfaceForceOff();
    EGSDisplayFadeOff();
    SysStatePop();
}

static sint32 halt(void)
{
    FUNCTION_MARKER(0x80034C00, "SCUS_942.40");
    SysStatePop();
    return SysHalt(5);
}

static uintptr GameCamCheckScriptCamDoneCallback(const SCENE_COMPLETION *completion);

const SCENE_COMPLETION countdown_camera_completion = {.kind = SCENE_COMPLETION_SINT32, .function.signed_word = countdown_start};

const SCENE_COMPLETION objective_camera_completion = {.kind = SCENE_COMPLETION_UINT32, .function.unsigned_word = LevelAddingObjectiveInstruction};

const TIMER_CALLBACK GameCamCheckScriptCamDoneCallback_timer = {.kind = TIMER_CALLBACK_SCENE_COMPLETION, .function.scene_completion = GameCamCheckScriptCamDoneCallback};

static uintptr scene_completion_call(const SCENE_COMPLETION *completion)
{
    switch (completion->kind)
    {
        case SCENE_COMPLETION_UINT32:
            return completion->function.unsigned_word();
        case SCENE_COMPLETION_SINT32:
            return (uint32)completion->function.signed_word();
        case SCENE_COMPLETION_UINTPTR:
            return completion->function.pointer_word();
        default:
            DEBUG_OUTPUT(fputs("SF: invalid native scene completion kind\n", stderr));
            abort();
    }
}

static uintptr GameCamCheckScriptCamDoneCallback(const SCENE_COMPLETION *completion)
{
    FUNCTION_MARKER(0x800212E4, "SCUS_942.40");
    uint32 reply = script_camera_active;
    if (!reply)
    {
        reply = 9;
        if (interface_control.phase && interface_control.phase != 9)
        {
            if (completion)
                return scene_completion_call(completion);
            return reply;
        }
    }
    return SysExeTickQueueTimer(&GameCamCheckScriptCamDoneCallback_timer, 1, (uintptr)completion, reply);
}
