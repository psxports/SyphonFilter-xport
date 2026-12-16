#include "interface.h"
#include "voice.h"
#include "graphics.h"
#include "runtime.h"
#include "debug.h"
#include "text.h"
#include "movie.h"
#include "game.h"
#include "save.h"
#include "object.h"
#include "title.h"
#include "player.h"
#include "render.h"
#include "common.h"

static sint32 leave(void);

enum
{
    TITLE_ICON_COUNT = 4
};

static SPRITE title_icons[TITLE_ICON_COUNT];
static const char *const title_icon_files[TITLE_ICON_COUNT] = {"NEW.TIM", "LOAD.TIM", "VIDEO.TIM", "SEARCH.TIM"};
static const uint32 title_icon_colour = 0;
static const char title_select_prompt[] = "%x select";

typedef struct
{
    RENDER_PRIMITIVE quad;
    RECT16 cur;
    RECT16 target;
    RECT16 step;
} TITLE_BACKDROP;

static TITLE_BACKDROP title_backdrop;

enum
{
    TITLE_FRAME_QUADS = 13,
    TITLE_FRAME_SIDES = 26,
    TITLE_FRAME_GRID_LINES = 30,
    TITLE_FRAME_POINTS = 14
};

typedef struct
{
    RENDER_PRIMITIVE quads[TITLE_FRAME_QUADS];
    RENDER_PRIMITIVE sides[TITLE_FRAME_SIDES];
    RENDER_PRIMITIVE grid[TITLE_FRAME_GRID_LINES];
} TITLE_LOADING_FRAME;

static TITLE_LOADING_FRAME title_loading_frame;

/* packed frame endpoints from TITLE 80146c94 */
static const uint32 title_frame_points[TITLE_FRAME_POINTS][2] = {
    {0xFFD1007B, 0xFFD60072},
    {0xFFD1FF85, 0xFFD6FF8A},
    {0xFFDAFF7C, 0xFFDCFF84},
    {0x0026FF7C, 0x001CFF84},
    {0x0030FF86, 0x0026FF8E},
    {0x0035FF8B, 0x0026FF98},
    {0x0035FFF0, 0x0026FFEB},
    {0x002BFFFA, 0x0026FFF6},
    {0x002B0078, 0x00260065},
    {0x001F0084, 0x001F006C},
    {0x00050084, 0x0004006C},
    {0xFFFD0084, 0xFFF80078},
    {0xFFDA0084, 0xFFDC0078},
    {0xFFD1007B, 0xFFD60072},
};
static SPRITE title_select_glyphs[10];
static SPRITE *title_menu_glyphs;
static uint16 title_select_marker = 0xFFFF;
TITLE_CONTROL title_control = {
    .mode = 7,
    .save_status = 7,
    .prev_buttons = 0xFFFFFFFF,
    .windows = {0xFF, 0xFF}
};
static const uint32 title_controller_defaults[9] = {3, 4, 0, 2, 1, 5, 6, 7, 8};
static const uint8 title_hotkey_mode = 0;
static const uint8 title_hotkey_selection = 0;
static const uint16 title_hotkey_buttons = 0x81E6;
static const sint32 title_row_counts[7] = {3, 2, 2, 0, 0, 0, 0};

typedef struct
{
    uint32 columns;
    const char *const *strings;
    uint16 *markers;
} TITLE_TEXT_ROW;

static const char *const title_card_message[1] = {NULL};
static const char *const title_save_question[] = {"\n\nDo you wish to save your game?"};
static const char *const title_save_choices[] = {"\nNo\t", "Yes"};
static const char *const title_slot_prompt[] = {"Choose slot to use\n"};
static const TITLE_TEXT_ROW title_card_rows[] = {
    {1, title_card_message, title_control.markers    },
    {0, NULL,               title_control.markers + 1},
};
static const TITLE_TEXT_ROW title_save_rows[] = {
    {1, title_save_question, title_control.markers    },
    {2, title_save_choices,  title_control.markers + 1},
};
static const TITLE_TEXT_ROW title_slot_rows[] = {
    {1, title_slot_prompt, title_control.markers},
};
static const TITLE_TEXT_ROW *const title_rows[7] = {NULL, title_card_rows, title_save_rows, NULL, title_slot_rows, NULL, NULL};

static sint32 reshape(sint32 x, sint32 y, sint32 w, sint32 h);
static sint32 animate(void);
static sint32 push(uint32 mode);
static uint32 pop(void);
static sint32 setup(void);
static sint32 load(void);
static uint32 hide(void);
static void start(uint32 enabled);
static sint32 save(void);
static uint32 advance(void);
static uint32 back(void);
static uint32 choose(sint32 sel);
static sint32 enter(void);
static uint32 intro(void);
static uint32 idle(void);
static uint32 finish(void);
static uint32 rebuild(void);
static sint32 input(void);

void title_module_reset(void)
{
    memset(title_icons, 0, sizeof(title_icons));
    memset(&title_backdrop, 0, sizeof(title_backdrop));
    title_loading_frame = (TITLE_LOADING_FRAME){0};
    memset(title_select_glyphs, 0, sizeof(title_select_glyphs));
    title_select_marker = 0xFFFF;
    title_control = (TITLE_CONTROL){
        .mode = 7u, .save_status = 7u, .prev_buttons = 0xFFFFFFFF, .windows = {0xFFu, 0xFFu}
    };
    title_menu_glyphs = NULL;
}

uint32 title_packet_area_active(void)
{
    return title_menu_glyphs != NULL;
}

static intptr training(void);
static void title_enable_hard_mode(uint32 shortcut);
sint32 TitleExecute(void);

typedef enum
{
    TITLE_ACTION_NONE,
    TITLE_ACTION_UINT32,
    TITLE_ACTION_SINT32,
    TITLE_ACTION_SELECTION,
    TITLE_ACTION_REMOVED_CARD,
    TITLE_ACTION_INTPTR
} TITLE_ACTION_KIND;

typedef struct
{
    TITLE_ACTION_KIND kind;

    union
    {
        uint32 (*uint32_function)(void);
        intptr (*intptr_function)(void);
        sint32 (*sint32_function)(void);
        uint32 (*selection_function)(sint32 selection);
    } function;
} TITLE_ACTION;

typedef struct
{
    TITLE_ACTION confirm;
    TITLE_ACTION select;
    TITLE_ACTION init;
    TITLE_ACTION frame;
} TITLE_MODE_ACTIONS;

static const TITLE_MODE_ACTIONS title_actions[7] = {
    {.confirm = {TITLE_ACTION_UINT32, {.uint32_function = title_confirm}}, .select = {TITLE_ACTION_SELECTION, {.selection_function = choose}}, .init = {TITLE_ACTION_SINT32, {.sint32_function = enter}}, .frame = {TITLE_ACTION_UINT32, {.uint32_function = idle}}},
    {.confirm = {.kind = TITLE_ACTION_REMOVED_CARD}, .select = {.kind = TITLE_ACTION_REMOVED_CARD}, .init = {.kind = TITLE_ACTION_REMOVED_CARD}},
    {.confirm = {TITLE_ACTION_SINT32, {.sint32_function = save}}, .select = {.kind = TITLE_ACTION_REMOVED_CARD}, .init = {.kind = TITLE_ACTION_REMOVED_CARD}},
    {.confirm = {TITLE_ACTION_UINT32, {.uint32_function = advance}}, .init = {TITLE_ACTION_UINT32, {.uint32_function = intro}}},
    {.confirm = {.kind = TITLE_ACTION_REMOVED_CARD}, .select = {.kind = TITLE_ACTION_REMOVED_CARD}, .init = {.kind = TITLE_ACTION_REMOVED_CARD}},
    {0},
    {.confirm = {TITLE_ACTION_UINT32, {.uint32_function = back}}, .init = {TITLE_ACTION_INTPTR, {.intptr_function = training}}, .frame = {TITLE_ACTION_UINT32, {.uint32_function = finish}}},
};

static intptr title_action_call(const TITLE_ACTION *action, uint32 sel)
{
    switch (action->kind)
    {
        case TITLE_ACTION_INTPTR:
            return action->function.intptr_function();
        case TITLE_ACTION_UINT32:
            return action->function.uint32_function();
        case TITLE_ACTION_SINT32:
            return (uint32)action->function.sint32_function();
        case TITLE_ACTION_SELECTION:
            return action->function.selection_function((sint32)sel);
        case TITLE_ACTION_REMOVED_CARD:
            DEBUG_OUTPUT(fputs("SF: Removed memory-card UI action\n", stderr));
            abort();
        default:
            DEBUG_OUTPUT(fputs("SF: Missing TITLE action\n", stderr));
            abort();
    }
}

static const MOVIE_REQUEST title_intro_movies[3] = {
    {.path = "\\SOL\\989LOGO", .width = 320, .height = 240},
    {.path = "\\SOL\\EIDETIC", .width = 320, .height = 240},
    {.path = "\\SOL\\INTRO", .width = 320, .height = 240, .y = 40, .rgb24 = 1},
};
static const MOVIE_REQUEST title_background_movie = {.path = "\\SOL\\TITLE", .width = 320, .height = 240};
static const MOVIE_REQUEST title_training_movie = {.path = "\\SOL\\TRAINING", .width = 320, .height = 240, .y = 40};

sint32 title_animate_frame(uint8 opening, sint32 tick)
{
    FUNCTION_MARKER(0x80146DE8, "FULL.TITLE.OVL");
    uint32 idx;
    sint32 quad_count, line_count;
    if (tick <= 0)
    {
        if (opening != 0)
        {
            RENDER_PRIMITIVE *quad = title_loading_frame.quads;
            RENDER_PRIMITIVE *line = title_loading_frame.sides;
            const uint32(*outer)[2] = title_frame_points;
            const uint32(*inner)[2] = title_frame_points;
            RENDER_PRIMITIVE *grid_line = title_loading_frame.grid;
            for (idx = 0; idx < 13; ++idx)
            {
                uint32 xy2 = inner[1][0];
                uint32 xy3 = inner[1][1];
                EGSDisplayBuildPoly4F(quad, 0x5A281E, outer[0][0], inner[0][1], xy2, xy3);
                quad->depth = 2;
                ++quad;
                EGSDisplayBuildLineF(line, 0xB4645A, outer[0][0], xy2);
                ++outer;
                line->depth = 1;
                ++line;
                EGSDisplayBuildLineF(line, 0xB4645A, inner[0][1], xy3);
                ++inner;
                line->depth = 1;
                ++line;
            }
            for (idx = 0; idx < 20; ++idx)
            {
                uint32 x = 0xFFFFFF8A + 12 * idx & 0xFFFF;
                EGSDisplayBuildLineF(grid_line, 0x461E28, x | 0xFFD60000, x | 0x00260000);
                grid_line->depth = 7;
                ++grid_line;
            }
            for (idx = 0; idx < 8; ++idx)
            {
                uint32 y = (0xFFFFFFDB + 10 * idx) << 16;
                EGSDisplayBuildLineF(grid_line, 0x461E28, y | 0xFF84, y | 0x78);
                grid_line->depth = 7;
                ++grid_line;
            }
            EGSDisplayBuildLineF(grid_line, 0xB4645A, 0x0030FFF5, 0x00300080);
            ++grid_line;
            EGSDisplayBuildLineF(grid_line, 0xB4645A, 0x00230080, 0x00300080);
        }
        if (tick < 0)
            return opening;
    }
    if (opening != 0)
    {
        uint16 marker = title_select_marker;
        if (marker == 0xFFFF)
        {
            sint32 text_code = TextAddPersistentString(title_select_prompt, (TEXT_GLYPH_BUFFER){title_select_glyphs, 10}, -66, 42);
            title_select_marker = text_code;
            marker = text_code;
            if (marker != 0xFFFF)
            {
                TextSetStringJustification(marker, 0);
                TextSetStringIntensity(title_select_marker, 110, 130, 200);
            }
        }
        quad_count = 13u * tick / 12;
        line_count = 30u * tick / 12;
        if (quad_count != 0)
        {
            for (idx = 0; (sint32)idx < quad_count; ++idx)
            {
                RENDER_PRIMITIVE *quad = title_loading_frame.quads + idx;
                RENDER_PRIMITIVE *line = title_loading_frame.sides + 2 * idx;
                if (quad->node == 0)
                    EGSDisplayAddPoly(views.overlay_view, quad);
                else
                    quad->packet.f4.rgbc.rgbc = 0x285A281E;
                if (line->node == 0)
                {
                    EGSDisplayAddPoly(views.overlay_view, line);
                    EGSDisplayAddPoly(views.overlay_view, line + 1);
                }
            }
        }
        if (line_count > 0)
        {
            for (idx = 0; (sint32)idx < line_count; ++idx)
            {
                RENDER_PRIMITIVE *line = title_loading_frame.grid + idx;
                if (line->node == 0)
                    EGSDisplayAddPoly(views.overlay_view, line);
                else
                    line->packet.line_f.rgbc.rgbc = 0x40461E28;
            }
        }
    }
    else
    {
        uint16 marker = title_select_marker;
        if (marker != 0xFFFF)
        {
            uint32 text_code = TextReplaceString(marker, "");
            title_select_marker = text_code;
            TextRemoveString((uint16)text_code);
            title_select_marker = 0xFFFF;
        }
        quad_count = 13 - (sint32)(13u * tick / 12);
        line_count = 30 - (sint32)(30u * tick / 12);
        if (quad_count > 0)
        {
            for (idx = 0; (sint32)idx < quad_count; ++idx)
            {
                RENDER_PRIMITIVE *quad = title_loading_frame.quads + idx;
                RENDER_PRIMITIVE *line = title_loading_frame.sides + 2 * idx;
                if (quad->node != 0)
                {
                    EGSDisplayDeletePoly(views.overlay_view, quad);
                    EGSDisplayDeletePoly(views.overlay_view, line);
                    EGSDisplayDeletePoly(views.overlay_view, line + 1);
                }
            }
        }
        if (line_count > 0)
        {
            for (idx = 0; (sint32)idx < line_count; ++idx)
            {
                RENDER_PRIMITIVE *line = title_loading_frame.grid + idx;
                if (line->node != 0)
                    EGSDisplayDeletePoly(views.overlay_view, line);
            }
        }
    }
    if ((uint32)quad_count < 13)
    {
        RENDER_PRIMITIVE *quad = title_loading_frame.quads + (uint32)quad_count;
        quad->packet.f4.rgbc.rgbc = 0x28FFB478;
        if (quad->node == 0)
            EGSDisplayAddPoly(views.overlay_view, quad);
    }
    if ((uint32)line_count < 30)
    {
        RENDER_PRIMITIVE *line = title_loading_frame.grid + (uint32)line_count;
        LIST_NODE *node = line->node;
        line->packet.line_f.rgbc.rgbc = 0x40F0B478;
        if (node == 0)
            EGSDisplayAddPoly(views.overlay_view, line);
    }
    return 1;
}

static sint32 reshape(sint32 x, sint32 y, sint32 w, sint32 h)
{
    FUNCTION_MARKER(0x801473A4, "FULL.TITLE.OVL");
    sint32 target_x, cur_x, target_y, cur_y, target_w, cur_w, target_h, cur_h, step;
    title_backdrop.target.x = (uint16)((uint32)x << 6);
    title_backdrop.target.y = (uint16)((uint32)y << 6);
    target_x = title_backdrop.target.x;
    cur_x = title_backdrop.cur.x;
    title_backdrop.target.width = (uint16)((uint32)w << 6);
    title_backdrop.target.height = (uint16)((uint32)h << 6);
    target_y = title_backdrop.target.y;
    cur_y = title_backdrop.cur.y;
    title_backdrop.step.x = (target_x - cur_x) / 8;
    target_w = title_backdrop.target.width;
    cur_w = title_backdrop.cur.width;
    title_backdrop.step.y = (target_y - cur_y) / 8;
    target_h = title_backdrop.target.height;
    cur_h = title_backdrop.cur.height;
    title_backdrop.step.width = (target_w - cur_w) / 8;
    step = (target_h - cur_h) / 8;
    title_backdrop.step.height = step;
    return step;
}

static sint32 animate(void)
{
    FUNCTION_MARKER(0x8014748C, "FULL.TITLE.OVL");
    uint32 component;
    sint32 x, y, h;
    uint16 height_bits;
    uint32 left, right, top, bottom;
    for (component = 0; component < 4; ++component)
    {
        sint16 *cur_ptr = title_backdrop.cur.v + component;
        sint16 *target_ptr = title_backdrop.target.v + component;
        sint16 *step_ptr = title_backdrop.step.v + component;
        sint32 step = *step_ptr;
        sint32 cur = *cur_ptr;
        sint32 target = *target_ptr;
        sint32 abs_step = step < 0 ? -step : step;
        sint32 distance = cur - target;
        if (distance < 0)
            distance = target - cur;
        if (distance < abs_step)
        {
            uint16 target_bits = (uint16)*target_ptr;
            *step_ptr = (uint16)0;
            *cur_ptr = (uint16)target_bits;
        }
        else
        {
            uint32 cur_bits = (uint16)*cur_ptr;
            uint32 step_bits = (uint16)*step_ptr;
            *cur_ptr = (uint16)(cur_bits + step_bits);
        }
    }
    x = (sint16)((uint16)title_backdrop.cur.x) >> 6;
    y = (sint16)((uint16)title_backdrop.cur.y) >> 6;
    left = x & 0xFFFF;
    top = (uint32)y << 16;
    right = x + ((sint16)((uint16)title_backdrop.cur.width) >> 6) & 0xFFFFu;
    height_bits = title_backdrop.cur.height;
    title_backdrop.quad.packet.f4.p[0].xy = left | top;
    title_backdrop.quad.packet.f4.p[1].xy = right | top;
    h = (sint16)height_bits >> 6;
    bottom = (uint32)(y + h) << 16;
    title_backdrop.quad.packet.f4.p[2].xy = left | bottom;
    title_backdrop.quad.packet.f4.p[3].xy = right | bottom;
    return h;
}

static sint32 push(uint32 mode)
{
    FUNCTION_MARKER(0x8014775C, "FULL.TITLE.OVL");
    uint32 prev_mode;
    uint32 depth;
    uint8 window;
    sint32 window_code;
    if ((sint32)title_control.depth >= 10)
        EGSDebugAssert(1, NULL, diagnostic_file_title, 956);
    if (mode >= 7)
        EGSDebugAssert(1, NULL, diagnostic_file_title, 957);
    prev_mode = title_control.mode;
    if (prev_mode != 3)
    {
        uint32 sel;
        depth = title_control.depth;
        sel = title_control.sel;
        title_control.history[depth].mode = (uint16)prev_mode;
        title_control.history[depth].sel = (uint16)sel;
        title_control.depth = depth + 1;
    }
    window = title_control.windows[0];
    title_control.redraw = 1;
    window_code = 255;
    title_control.mode = mode;
    if (window != 255)
    {
        TextRemoveWindowNow(window);
        window_code = TextRemoveWindowNow(title_control.windows[1]);
    }
    title_control.sel = 0;
    return window_code;
}

static uint32 pop(void)
{
    uint32 depth;
    sint32 sel, mode;
    uint8 window;
    FUNCTION_MARKER(0x8014785C, "FULL.TITLE.OVL");
    if ((sint32)title_control.depth < 2)
        return 1;
    depth = title_control.depth - 1;
    sel = (sint16)title_control.history[depth].sel;
    mode = (sint16)title_control.history[depth].mode;
    title_control.redraw = 1;
    title_control.sel = sel;
    window = title_control.windows[0];
    title_control.depth = depth;
    title_control.mode = mode;
    if (window == 255)
        return 255;
    TextRemoveWindowNow(window);
    return TextRemoveWindowNow(title_control.windows[1]);
}

static sint32 setup(void)
{
    VIEW *view;
    FUNCTION_MARKER(0x80147924, "FULL.TITLE.OVL");
    InterfaceForceOff();
    title_control.windows[0] = TextAddWindow(-106, -38, 204, 79);
    title_control.windows[1] = TextAddWindow(0, -22, 98, 63);
    EGSDisplayFadeFull();
    EGSDisplayFade(0xFFFFFFFF, 51, NULL);
    title_control.depth = 0;
    /* native save actions are synchronous and need no card-event startup */
    title_control.save_status = 0;
    title_menu_glyphs = EGSDisplayPacketAreaMalloc(0xF000);
    TextSpriteInitialize(title_menu_glyphs, 210);
    TextSpriteInitialize(title_select_glyphs, 10);
    EGSDisplayBuildPoly4F(&title_backdrop.quad, 0xB46450, 0, 0, 0, 0);
    view = views.overlay_view;
    uint8 code = title_backdrop.quad.packet.f4.rgbc.code;
    title_backdrop.quad.depth = 1;
    title_backdrop.quad.packet.f4.rgbc.code = code | 2;
    EGSDisplayAddPoly(view, &title_backdrop.quad);
    RECT16 *rect[3] = {&title_backdrop.cur, &title_backdrop.target, &title_backdrop.step};
    rect[0]->width = 0;
    rect[0]->height = 0;
    rect[0]->x = 0;
    rect[0]->y = 0;
    rect[1]->width = 0;
    rect[1]->height = 0;
    rect[1]->x = 0;
    rect[1]->y = 0;
    rect[2]->width = 0;
    rect[2]->height = 0;
    rect[2]->x = 0;
    rect[2]->y = 0;
    return 0;
}

static sint32 title_release_scene(void)
{
    VIEW *view;
    FUNCTION_MARKER(0x80147A70, "FULL.TITLE.OVL");
    view = views.overlay_view;
    title_control.save_status = 8;
    EGSDisplayDeletePoly(view, &title_backdrop.quad);
    InterfaceSetMode(0);
    TextRemoveWindowNow(title_control.windows[0]);
    TextRemoveWindowNow(title_control.windows[1]);
    EGSDisplayPacketAreaFree();
    title_menu_glyphs = NULL;
    return 0;
}

static sint32 load(void)
{
    FUNCTION_MARKER(0x80148474, "FULL.TITLE.OVL");
    TEXTURE_RESOURCE tex;
    tex.move_slot = NULL;
    GAME_FILE *file;
    HOG_ARCHIVE archive;
    GAME_FILE_BUFFER img;
    uint32 icon;
    uint32 rgb = title_icon_colour;
    sint32 status;
    status = game_file_open("\\COMMON\\TITLE.HOG;1", &file);
    if (status != 0)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: TITLE.HOG open failed (%d)\n", status));
        abort();
    }
    status = hog_load(file, &archive, title_menu_glyphs, 0xF000);
    if (status != 0)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: TITLE.HOG load failed (%d)\n", status));
        abort();
    }
    for (icon = 0; icon < TITLE_ICON_COUNT; ++icon)
    {
        sint32 x, y;
        SPRITE *spr;
        status = hog_find_entry_buffer(&archive, title_icon_files[icon], &img);
        if (status != 0)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: TITLE texture %s lookup failed (%d)\n", title_icon_files[icon], status));
            abort();
        }
        status = texture_decode((RESOURCE_SPAN){img.data, img.size}, &tex);
        if (status != 0)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: TITLE texture %s decode failed (%d)\n", title_icon_files[icon], status));
            abort();
        }
        texture_upload(&tex);
        if (icon == 0)
        {
            x = 42;
            y = 157;
        }
        else if (icon == 1)
        {
            x = 131;
            y = 157;
        }
        else if (icon == 2)
        {
            x = 233;
            y = 157;
        }
        else
        {
            x = 133;
            y = 166;
        }
        spr = title_icons + icon;
        EGSTextureCreateSprite(&tex, spr, x, y, 0, 0);
        spr->image.r = rgb;
        spr->image.g = rgb >> 8;
        spr->image.b = rgb >> 16;
        EGSTextureSetSpriteTransparency(spr, 1);
    }
    return 0;
}

static uint32 hide(void)
{
    FUNCTION_MARKER(0x801486A8, "FULL.TITLE.OVL");
    uint32 idx;
    SPRITE *spr;
    LIST_NODE *node;
    SysStopMovie();
    for (idx = 0; idx < TITLE_ICON_COUNT; ++idx)
    {
        spr = title_icons + idx;
        node = spr->node;
        spr->image.r = 0;
        spr->image.g = 0;
        spr->image.b = 0;
        if (node)
            EGSDisplayDeleteSprite(views.overlay_view, spr);
    }
    return 0;
}

static void start(uint32 enabled)
{
    FUNCTION_MARKER(0x80148740, "FULL.TITLE.OVL");
    if (enabled != 0)
    {
        title_release_scene();
        title_control.mode = 8;
    }
}

uint32 title_confirm(void)
{
    uint32 start_tick, sel;
    sint32 status;
    FUNCTION_MARKER(0x80148770, "FULL.TITLE.OVL");
    SysPlaySong(5, 1, 0, 0);
    hide();
    TextSpriteInitialize(title_menu_glyphs, 210);
    if (title_control.sel != 2)
        InterfaceSetMode(7);
    sel = title_control.sel;
    if (sel == 1)
    {
        status = save_load();
        if (status == 1)
        {
            title_release_scene();
            title_control.mode = 9;
            return 9;
        }
        DEBUG_OUTPUT(fprintf(stderr, status == 0 ? "SF: No native save found\n" : "SF: Native save is invalid or unavailable\n"));
        title_control.redraw = 1;
        return status;
    }
    if (sel == 2)
        return push(6);
    if (sel != 0)
        return (sint32)sel < 2;
    if (game_session.hard)
    {
        start_tick = VSync(-1);
        SysPlayXA(177, 0, 1);
        while ((SysSoundIsXAPlaying() & 0xFFu) != 0)
        {
            if ((sint32)(VSync(-1) - start_tick) >= 2000)
                break;
        }
    }
    start(1);
    return 8;
}

static sint32 save(void)
{
    FUNCTION_MARKER(0x80148A54, "FULL.TITLE.OVL");
    SysPlaySong(5, 1, 0, 0);
    return leave();
}

static uint32 advance(void)
{
    FUNCTION_MARKER(0x80148B1C, "FULL.TITLE.OVL");
    uint32 waiting = game_update_clock < title_control.movie_due;
    uint32 playing, due;
    uint32 movie;
    if (waiting)
        return waiting;
    if (!title_control.sel)
    {
        playing = movie_playback.active;
        if (playing)
            return playing;
    }
    SysStopMovie();
    movie = title_control.sel + 1;
    title_control.sel = movie;
    if (movie >= 3)
        return push(0);
    UnpauseTerrainStream();
    SysPlayMovie(title_intro_movies + title_control.sel);
    due = game_update_clock + 40;
    title_control.movie_due = due;
    return due;
}

static uint32 back(void)
{
    FUNCTION_MARKER(0x80148CB4, "FULL.TITLE.OVL");
    return pop();
}

static uint32 choose(sint32 sel)
{
    FUNCTION_MARKER(0x80148CD4, "FULL.TITLE.OVL");
    uint32 reply;
    if (sel == 1 && title_control.save_status != 0)
        sel = 2 - title_control.sel;
    reply = sel < title_row_counts[title_control.mode];
    if (reply != 0 && sel >= 0)
    {
        reply = title_control.redraw;
        if (reply == 0)
            reply = SysPlaySong(5, 2, 0, 0);
        title_control.sel = sel;
    }
    return reply;
}

static sint32 enter(void)
{
    FUNCTION_MARKER(0x80148F78, "FULL.TITLE.OVL");
    InterfaceSetMode(0);
    InterfaceForceOff();
    InterfaceAnimate();
    title_backdrop.cur.width = 0;
    title_backdrop.cur.height = 0;
    title_backdrop.cur.x = 0;
    title_backdrop.cur.y = 0;
    LIST_NODE *node = title_icons[0].node;
    title_backdrop.cur.x = 1;
    if (!node)
    {
        SPRITE *spr = title_icons;
        for (sint32 idx = 0; idx < TITLE_ICON_COUNT; ++idx)
        {
            VIEW *view = views.overlay_view;
            SPRITE *icon = spr;
            ++spr;
            EGSDisplayAddSprite(view, icon);
        }
    }
    SysPlayMovie(&title_background_movie);
    EGSDisplayTextOverMovies(1);
    game_session.hard = (uint8)0;
    game_debug_options.enhanced_combat = 0;
    return EGSDeviceControllerVibrate(3, 0, 0);
}

static uint32 intro(void)
{
    FUNCTION_MARKER(0x80149154, "FULL.TITLE.OVL");
    if (title_control.sel == 0)
    {
        UnpauseTerrainStream();
        SysPlayMovie(title_intro_movies);
        uint32 due = game_update_clock + 40;
        title_control.movie_due = due;
        return due;
    }
    else
    {
        return advance();
    }
}

static intptr training(void)
{
    FUNCTION_MARKER(0x80149300, "FULL.TITLE.OVL");
    return SysPlayMovie(&title_training_movie);
}

static uint32 idle(void)
{
    FUNCTION_MARKER(0x80149328, "FULL.TITLE.OVL");
    uint32 icon, button;
    SPRITE *spr;
    uint8 rgb[3];
    bool dim;
    if (title_control.sel == 1 && title_control.save_status != 0)
        title_control.sel = 0;
    if (movie_playback.active != 0)
    {
        spr = title_icons;
        for (icon = 0; icon < TITLE_ICON_COUNT; ++icon, ++spr)
        {
            rgb[0] = spr->image.r;
            rgb[1] = spr->image.g;
            rgb[2] = spr->image.b;
            dim = false;
            if (icon == 1 && title_control.save_status != 0)
                dim = true;
            else if (icon == 3 && title_control.save_status != 7)
                dim = true;
            else if (movie_playback.frame >= 629)
                dim = true;
            if (dim)
            {
                if (rgb[0] == 0)
                    continue;
                rgb[0] = rgb[0] >= 11 ? (uint8)(rgb[0] - 10u) : 0;
            }
            else if (icon == title_control.sel)
            {
                if (rgb[0] == 200)
                    continue;
                rgb[0] = rgb[0] < 190 ? (uint8)(rgb[0] + 10) : 200;
            }
            else
            {
                if (rgb[0] == 70)
                    continue;
                if (rgb[0] >= 81)
                    rgb[0] = (uint8)(rgb[0] - 10);
                else if (rgb[0] < 60)
                    rgb[0] = (uint8)(rgb[0] + 10);
                else
                    rgb[0] = 70;
            }
            rgb[2] = rgb[0];
            rgb[1] = rgb[0];
            spr->image.r = rgb[0];
            spr->image.g = rgb[1];
            spr->image.b = rgb[2];
        }
        return 0;
    }
    hide();
    title_release_scene();
    title_control.mode = 11;
    for (button = 0; button < 9; ++button)
    {
        controller_bindings[button] = title_controller_defaults[button];
    }
    JoystickSetFlightControls(1);
    return 0;
}

static uint32 finish(void)
{
    uint32 playing;
    FUNCTION_MARKER(0x8014952C, "FULL.TITLE.OVL");
    playing = movie_playback.active;
    if (playing)
        return playing;
    return pop();
}

static uint32 rebuild(void)
{
    FUNCTION_MARKER(0x80149558, "FULL.TITLE.OVL");
    uint32 glyph_count = 0;
    uint32 mode = title_control.mode;
    const TITLE_TEXT_ROW *row = title_rows[mode];
    uint32 idx, reply;
    const TITLE_ACTION *action;
    uint8 window;
    reshape(0, 0, 0, 0);
    for (idx = 8; idx != 0; --idx)
    {
        title_control.markers[idx - 1] = 0xFFFF;
    }
    window = title_control.windows[0];
    if (window != 255)
    {
        TextSetWindowColor(window, 110, 130, 200);
        if (row)
        {
            TextSetWindowJustification(title_control.windows[0], title_control.mode == 0);
            idx = 0;
            mode = title_control.mode;
            if (title_row_counts[mode] > 0)
            {
                do
                {
                    uint32 columns = row->columns;
                    if (columns != 0)
                    {
                        TEXT_GLYPH_BUFFER glyphs;
                        uint16 *markers;
                        if (columns == 1)
                        {
                            const char *const *strings = row->strings;
                            const char *label = strings[0];
                            sint32 text_code;
                            glyphs = (TEXT_GLYPH_BUFFER){title_menu_glyphs, 210};
                            glyphs.data = text_glyph_range(glyphs, glyph_count, 0);
                            glyphs.capacity -= glyph_count;
                            text_code = TextAddString(title_control.windows[0], label, -1, glyphs);
                            TEXT_REQUEST *request = text_request_from_handle((uint16)text_code);
                            if (request)
                                request->glyphs.capacity = request->glyph_count;
                            markers = row->markers;
                            *markers = (uint16)text_code;
                        }
                        else
                        {
                            const char *const *strings;
                            glyphs = (TEXT_GLYPH_BUFFER){title_menu_glyphs, 210};
                            glyphs.data = text_glyph_range(glyphs, glyph_count, 0);
                            glyphs.capacity -= glyph_count;
                            markers = row->markers;
                            columns = row->columns;
                            strings = row->strings;
                            TextAddStringMulti(title_control.windows[0], (sint32)columns, strings, 0xFFFFFFFF, glyphs, markers);
                        }
                        markers = row->markers;
                        if (*markers == 0xFFFFu)
                            EGSDebugAssert(1, NULL, diagnostic_file_title, 2410);
                        markers = row->markers;
                        glyph_count += TextStringLength(*markers, 1);
                        if (title_control.mode == 4)
                        {
                            if (idx == 0)
                                TextSetWindowJustification(title_control.windows[0], -1);
                            else if (idx == 5)
                                TextSetWindowJustification(title_control.windows[0], 0);
                        }
                    }
                    ++idx;
                    mode = title_control.mode;
                    ++row;
                } while ((sint32)idx < title_row_counts[mode]);
            }
        }
    }
    mode = title_control.mode;
    action = &title_actions[mode].init;
    if (action->kind != TITLE_ACTION_NONE)
        title_action_call(action, 0);
    mode = title_control.mode;
    action = &title_actions[mode].select;
    reply = 0;
    if (action->kind != TITLE_ACTION_NONE)
    {
        reply = title_action_call(action, title_control.sel);
    }
    title_control.redraw = 0;
    return reply;
}

static void title_enable_hard_mode(uint32 shortcut)
{
    FUNCTION_MARKER(0x80149830, "FULL.TITLE.OVL");
    if (shortcut != 0)
        return;
    game_session.hard = (uint8)1;
    SysPlaySong(5, 2, 0, 0);
    SysPlaySong(5, 0, 0, 0);
}

static sint32 input(void)
{
    FUNCTION_MARKER(0x80149880, "FULL.TITLE.OVL");
    CONTROLLER_RECORD *pad;
    uint32 held, prev, pressed, mode, sel;
    const TITLE_ACTION *action;
    uint32 cancel, reply;
    EGSDeviceControllerRead(&pad, 0);
    held = pad->buttons;
    if (title_control.mode == title_hotkey_mode)
    {
        if (title_control.sel == title_hotkey_selection && held == title_hotkey_buttons && title_control.prev_buttons != held)
            title_enable_hard_mode(0);
    }
    prev = title_control.prev_buttons;
    title_control.prev_buttons = held;
    pressed = held & ~prev;
    if (pad->status == 255 || pressed == 0)
        return 255;
    mode = title_control.mode;
    action = &title_actions[mode].confirm;
    if (action->kind != TITLE_ACTION_NONE && (pressed & 0x40) != 0)
        return (sint32)title_action_call(action, 0);
    mode = title_control.mode;
    action = &title_actions[mode].select;
    if (action->kind != TITLE_ACTION_NONE)
    {
        if ((pressed & 0x6000) != 0)
        {
            mode = title_control.mode;
            sel = title_control.sel;
            action = &title_actions[mode].select;
            title_action_call(action, sel + 1);
        }
        if ((pressed & 0x9000) != 0)
        {
            mode = title_control.mode;
            sel = title_control.sel;
            action = &title_actions[mode].select;
            title_action_call(action, sel - 1);
        }
    }
    if (title_control.mode != 4)
        return 4;
    cancel = pressed & 0x10;
    reply = cancel;
    if (cancel != 0)
    {
        SysPlaySong(5, 0, 0, 0);
        reply = pop();
    }
    return (sint32)reply;
}

sint32 TitleExecute(void)
{
    uint32 mode, icon, level, tick;
    const TITLE_ACTION *action;
    sint32 phase, reply;
    FUNCTION_MARKER(0x80149CF4, "FULL.TITLE.OVL");
    InterfaceAnimate();
    mode = title_control.mode;
    if (mode >= 8)
    {
        phase = interface_control.phase;
        if (phase)
            return phase;
        for (icon = 0; icon < TITLE_ICON_COUNT; ++icon)
        {
            EGSDisplayDeleteSprite(views.overlay_view, title_icons + icon);
        }
        SysStatePop();
        if ((sint32)title_control.mode == 9)
            return SaveMemoryCardLoaded();
        if ((sint32)title_control.mode < 10)
        {
            reply = 8;
            if ((sint32)title_control.mode == 8)
            {
                reply = SysChangeLevel(0);
                game_session.updates = 0;
            }
            return reply;
        }
        if ((sint32)title_control.mode == 11)
        {
            player_demo.active = 1;
            EGSDeviceControllerVibrate(4, 0, 0);
            level = player_demo_levels[player_demo.level_idx];
            player_demo.level_idx += 1;
            SysChangeLevel(level);
            if (player_demo.level_idx == PLAYER_DEMO_LEVEL_COUNT)
                player_demo.level_idx = 0;
            return 2;
        }
        return 11;
    }
    if (mode == 7)
    {
        setup();
        load();
        tick = game_update_clock;
        push(tick < 40 ? 3 : 0);
    }
    if (title_control.redraw)
        rebuild();
    else
    {
        mode = title_control.mode;
        action = &title_actions[mode].frame;
        if (action->kind != TITLE_ACTION_NONE)
            title_action_call(action, 0);
        if (title_control.mode >= 7)
            return 0;
        input();
        if (title_control.mode >= 7)
            return 0;
    }
    if (title_control.mode == 3)
    {
        uint32 playing = movie_playback.active;
        if (playing)
            return playing;
        return advance();
    }
    /* host save/load completes at the selected action, without card polling */
    if (title_backdrop.step.x || title_backdrop.step.y || title_backdrop.step.width || title_backdrop.step.height)
        animate();
    return TextUpdate();
}

sint32 title_save(void)
{
    FUNCTION_MARKER(0x8014A430, "FULL.TITLE.OVL");
    setup();
    InterfaceForceOff();
    InterfaceSetMode(7);
    return leave();
}

static sint32 leave(void)
{
    sint32 status = save_store();
    if (status != 1)
        DEBUG_OUTPUT(fprintf(stderr, "SF: Native save failed\n"));
    title_release_scene();
    title_control.mode = 10;
    return status;
}
