#include "weapon.h"
#include "menu.h"
#include "interface.h"
#include "voice.h"
#include "runtime.h"
#include "debug.h"
#include "text.h"
#include "subway.h"
#include "psx.h"
#include "graphics.h"
#include "save.h"
#include "player.h"
#include "game.h"
#include "pad.h"
#include "object.h"
#include "psx_gpu.h"
#include "render.h"
#include "common.h"
#include "midi.h"

/* selection, option value and calibration backup share one owner */
typedef union
{
    uint32 selection;
    sint32 signed_selection;

    struct
    {
        sint16 x, y;
    } saved_screen;
} MENU_POSITION;

typedef struct
{
    uint8 body_window, navigation_window, hint_window, detail_window;
    uint16 artwork_kind, artwork_ready;
    uint16 notice;
} MENU_PRESENTATION;

static MENU_PRESENTATION menu_presentation = {255, 255, 255, 255, 0xFFFF, 0};

typedef struct
{
    uint32 dir;
    uint16 prev_buttons, ticks, repeats, delay, step;
} MENU_INPUT_REPEAT;

typedef struct
{
    uint32 dialog_mode, opened_at, refresh_due, list;
    uint32 hint0, hint1;
    uint32 preview_due;
    MENU_INPUT_REPEAT input;
} MENU_CONTROL;

static MENU_CONTROL menu_control = {
    .opened_at = 0xFFFFFFFF,
    .refresh_due = 0xFFFFFFFF,
    .hint0 = 9,
    .hint1 = 9,
    .input = {.prev_buttons = 0x0840, .delay = 4, .step = 1}
};

enum
{
    MENU_CONTROLLER_BINDING_COUNT = 9,
    MENU_CONTROLLER_PRESET_COUNT = 2,
    MENU_CONTROLLER_REMAPPABLE_BUTTON_COUNT = 8
};

typedef struct
{
    uint8 bindings[MENU_CONTROLLER_BINDING_COUNT];
    uint32 choice;
} MENU_CONTROLLER_STATE;

static MENU_CONTROLLER_STATE menu_pad = {
    .bindings = {255, 255, 255, 255, 255, 255, 255, 255, 255}
};

static const uint8 menu_pad_presets[MENU_CONTROLLER_PRESET_COUNT][MENU_CONTROLLER_BINDING_COUNT] = {
    {3, 4, 0, 2, 1, 5, 6, 7, 8},
    {1, 2, 7, 6, 5, 4, 0, 3, 8},
};

typedef enum
{
    MENU_ACTION_VOID,
    MENU_ACTION_UNSIGNED
} MENU_ACTION_KIND;

typedef struct
{
    MENU_ACTION_KIND kind;

    union
    {
        void (*void_function)(void);
        uint32 (*unsigned_function)(void);
    } invoke;
} MENU_ACTION;

static const MENU_ACTION *menu_dialog_action;

static uint32 subway(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 subway3(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 park(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 museum(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 museum2(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 baseext(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 chopper(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 church(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 church2(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 whouse(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 inwhouse(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 silo(sint32 region, const VEC3 *pos, uint32 *xy_ret);
static uint32 pulse(void);
static uint32 recon_pulse(sint32 sel);
static uint32 hints(uint32 hint0, uint32 hint1);
static uint32 reshape(uint32 x, uint32 y, uint32 w, uint32 h);
static uint32 highlight(const PSX_RECT *rect);
static uint32 push(uint32 list);
static void pop(void);
static uint32 quit(void);
static uint32 stop(void);
static uint32 restart(void);
static uint32 confirm(uint32 selection);
static uint32 advance(void);
static uint32 cheat(void);
static uint32 warp(void);
static uint32 eligible(void);
static void equip(void);
static void accept(void);
static void brightness(void);
static void position(void);
static void columns(uint32 sel);
static uint32 choose(sint32 sel);
static void recon_select(uint32 sel);
static void recon_apply(uint32 sel, sint32 ready);
static uint32 inspect(sint32 requested);
static uint32 clear(void);
static uint32 purge(sint32 ready);
static uint32 restore(void);
static uint32 artwork(void);
static uint32 debug_flags(void);
static uint32 effects(void);
static uint32 silence(void);
static uint32 voice(void);
static uint32 recognize(void);
static uint32 modified(void);
static void remap(uint16 buttons);
static uint32 hotkey(sint32 action);
static uint32 input(void);
static void map_ready(sint32 regions);
static void recon(void);
static uint32 objectives_build(void);
static uint32 conditions(void);
static uint32 calibration(void);
static uint32 current_level(void);
static uint32 animate(void);
static uint32 setup(void);
static uint32 dismiss(void);

static void menu_action_invoke(const MENU_ACTION *action)
{
    XASSERT(action != NULL);
    if (!action)
    {
        abort();
    }
    switch (action->kind)
    {
        case MENU_ACTION_VOID:
            action->invoke.void_function();
            return;
        case MENU_ACTION_UNSIGNED:
            (void)action->invoke.unsigned_function();
            return;
        default:
            abort();
    }
}

typedef enum
{
    MENU_SELECTION_UNSIGNED,
    MENU_SELECTION_SIGNED,
    MENU_SELECTION_VOID_UNSIGNED,
    MENU_SELECTION_VOID_SIGNED,
    MENU_SELECTION_VOID
} MENU_SELECTION_KIND;

typedef struct
{
    MENU_SELECTION_KIND kind;

    union
    {
        uint32 (*unsigned_function)(uint32 selection);
        uint32 (*signed_function)(sint32 selection);
        void (*void_unsigned_function)(uint32 selection);
        void (*void_signed_function)(sint32 selection);
        void (*void_function)(void);
    } invoke;
} MENU_SELECTION_CALLBACK;

static void menu_selection_invoke(const MENU_SELECTION_CALLBACK *callback, uint32 selection)
{
    switch (callback->kind)
    {
        case MENU_SELECTION_UNSIGNED:
            (void)callback->invoke.unsigned_function(selection);
            return;
        case MENU_SELECTION_SIGNED:
            (void)callback->invoke.signed_function((sint32)selection);
            return;
        case MENU_SELECTION_VOID_UNSIGNED:
            callback->invoke.void_unsigned_function(selection);
            return;
        case MENU_SELECTION_VOID_SIGNED:
            callback->invoke.void_signed_function((sint32)selection);
            return;
        case MENU_SELECTION_VOID:
            callback->invoke.void_function();
            return;
        default:
            abort();
    }
}

enum
{
    MENU_HIGHLIGHT_COMPONENTS = 4
};

typedef struct
{
    RECT16 target;
    RECT16 cur;
    RECT16 step;
} MENU_HIGHLIGHT;

static MENU_HIGHLIGHT menu_highlight;

static MENU_POSITION menu_position;

static HOG_STREAM_HEADER *menu_catalog;
static SPRITE menu_main_glyphs[45];
static SPRITE menu_hint_glyphs[25];
static SPRITE menu_body_glyphs[350];
static PSX_RECT menu_pal_rect = {768, 510, 256, 2};
static uint32 menu_saved_pal[256];

enum
{
    MENU_RECON_LEVEL_COUNT = 20,
    MENU_RECON_ARROW_DIRECTIONS = 8,
    MENU_RECON_ARROW_COORDS = 6
};

static const sint8 menu_recon_arrows[MENU_RECON_ARROW_DIRECTIONS][MENU_RECON_ARROW_COORDS] = {
    {6,  0,  -3, 3,  -3, -3},
    {4,  4,  -4, 0,  0,  -5},
    {-1, 6,  -4, -4, 3,  -3},
    {-5, 4,  0,  -6, 5,  0 },
    {-6, 0,  3,  -3, 3,  3 },
    {-5, -5, 6,  0,  0,  4 },
    {-1, -6, 3,  3,  -4, 4 },
    {5,  -5, 0,  3,  -5, 0 },
};

typedef struct
{
    uint8 objective, region;
    sint8 x, y;
} MENU_RECON_POINT;

typedef struct
{
    const MENU_RECON_POINT *points;
    uint32 count;
} MENU_RECON_MAP;

static MENU_RECON_POINT menu_recon_player_point = {255, 255, 0, 0};

static const MENU_RECON_POINT menu_recon_subway[5] = {
    {0, 0, -6,  -54},
    {1, 0, 53,  77 },
    {2, 0, -16, -49},
    {3, 1, -11, 3  },
    {4, 1, 28,  -14},
};

static const MENU_RECON_POINT menu_recon_subway2[3] = {
    {0, 255, 0,   0  },
    {1, 1,   -19, -12},
    {2, 1,   -32, -78},
};

static const MENU_RECON_POINT menu_recon_park[5] = {
    {0, 255, 0,  0  },
    {1, 0,   31, -14},
    {2, 0,   12, -34},
    {3, 0,   12, -55},
    {4, 0,   12, -87},
};

static const MENU_RECON_POINT menu_recon_baseext[5] = {
    {0, 255, 0,   0  },
    {1, 255, 0,   0  },
    {2, 0,   79,  34 },
    {3, 0,   52,  0  },
    {4, 0,   -12, -67},
};

static const MENU_RECON_POINT menu_recon_chopper[2] = {
    {0, 0,   33, 33},
    {1, 255, 0,  0 },
};

static const MENU_RECON_POINT menu_recon_museum[3] = {
    {0, 0,   8,  -34},
    {1, 255, 0,  0  },
    {2, 0,   27, 69 },
};

static const MENU_RECON_POINT menu_recon_museum2[2] = {
    {0, 255, 0,   0 },
    {1, 0,   -26, 53},
};

static const MENU_RECON_POINT menu_recon_church2[4] = {
    {0, 255, 0,  0  },
    {1, 255, 0,  0  },
    {2, 255, 0,  0  },
    {3, 0,   35, -43},
};

static const MENU_RECON_POINT menu_recon_whouse[4] = {
    {0, 255, 0,  0},
    {1, 255, 0,  0},
    {2, 255, 0,  0},
    {3, 0,   28, 0},
};

static const MENU_RECON_POINT menu_recon_inwhouse[1] = {
    {0, 0, -3, 47},
};

static const MENU_RECON_POINT menu_recon_silo[3] = {
    {0, 0,   28, 21},
    {1, 1,   8,  82},
    {2, 255, 0,  0 },
};

static const MENU_RECON_MAP menu_recon_levels[MENU_RECON_LEVEL_COUNT] = {
    {menu_recon_subway,   5},
    {menu_recon_subway2,  3},
    {NULL,                0},
    {menu_recon_park,     5},
    {menu_recon_park,     5},
    {menu_recon_museum,   3},
    {menu_recon_museum2,  2},
    {menu_recon_baseext,  5},
    {NULL,                0},
    {menu_recon_chopper,  2},
    {menu_recon_baseext,  5},
    {NULL,                0},
    {menu_recon_church2,  4},
    {NULL,                0},
    {menu_recon_whouse,   4},
    {menu_recon_whouse,   4},
    {menu_recon_inwhouse, 1},
    {NULL,                0},
    {NULL,                0},
    {menu_recon_silo,     3},
};

static const char menu_no_recon_text[] = "No Reconnaissance\nData Available";
static const char menu_unknown_location_text[] = "Location Unknown";
static const char menu_image_controls_text[] = "Use directional buttons to center the image.\n\n%x to Save - %t to Cancel";

typedef struct MENU_ROW MENU_ROW;

struct MENU_ROW
{
    sint32 columns;
    const char *const *strings;
    uint16 *markers;
    uint32 objective;
    uint32 weapon;
};

enum
{
    MENU_LIST_MAIN,
    MENU_LIST_DEBUG,
    MENU_LIST_LEVELS,
    MENU_LIST_OPTIONS,
    MENU_LIST_CONTROLLER,
    MENU_LIST_DIALOG,
    MENU_LIST_WEAPONS,
    MENU_LIST_RECON,
    MENU_LIST_BRIGHTNESS,
    MENU_LIST_OBJECTIVES,
    MENU_LIST_PARAMETERS,
    MENU_LIST_BRIEFING,
    MENU_LIST_EMPTY,
    MENU_LIST_COUNT
};

enum
{
    MENU_HINT_LABEL_COUNT = 9,
    MENU_HINT_NONE = MENU_HINT_LABEL_COUNT,
    MENU_INPUT_COMMAND_COUNT = 4
};

static const char *const menu_hint_labels[MENU_HINT_LABEL_COUNT] = {"%x select", "%x next", "%x accept", "%x equip", "%t back", "%t cancel", "%t exit menu", "Press new button for action", "Press %x to continue"};

typedef struct
{
    uint8 list, selection;
    uint16 buttons;
} MENU_INPUT_COMMAND;

static const MENU_INPUT_COMMAND menu_input_commands[MENU_INPUT_COMMAND_COUNT] = {
    {MENU_LIST_OPTIONS, 2, 0x81CC},
    {MENU_LIST_MAIN,    4, 0x20E3},
    {MENU_LIST_WEAPONS, 0, 0x81C6},
    {MENU_LIST_MAIN,    0, 0x2049},
};

enum
{
    MENU_HISTORY_ENTRY_COUNT = 10,
    MENU_ROOT_SELECTION_COUNT = 6
};

typedef struct
{
    uint8 list, selection;
} MENU_HISTORY_ENTRY;

typedef struct
{
    MENU_HISTORY_ENTRY entries[MENU_HISTORY_ENTRY_COUNT];
    uint8 depth;
} MENU_HISTORY;

static MENU_HISTORY menu_history;
static const uint8 menu_root_destinations[MENU_ROOT_SELECTION_COUNT] = {MENU_LIST_RECON, MENU_LIST_OBJECTIVES, MENU_LIST_PARAMETERS, MENU_LIST_BRIEFING, MENU_LIST_WEAPONS, MENU_LIST_OPTIONS};

enum
{
    MENU_DYNAMIC_ROWS = 13,
    MENU_OBJECTIVE_TEXTS = 8,
    MENU_ROW_HANDLES = 35
};

enum
{
    MENU_WEAPON_KINDS = 26,
    MENU_WEAPON_NAME_COUNT = 28,
    MENU_WEAPON_ROWS = 21
};

static const char *const menu_weapon_names[MENU_WEAPON_NAME_COUNT] = {
    "Bomb", "Computer", "Elevator", "*", "Switch", "Silenced 9mm", "9mm", ".45", "Shotgun", "Combat Shotgun", "PK-102", "M-16", "HK-5", "G-18", "BIZ-2", "K3G4", "Nightvision rifle", "Sniper rifle", "Grenade", "Gas Grenade", "M-79", "Taser", "Flashlight", "Viral Scanner", "Flak Jacket", "Cardkey", "C4 Explosives", "Antigen",
};
static const sint16 menu_weapon_name_indices[MENU_WEAPON_KINDS] = {
    0, 5, 6, 0, 7, 13, 9, 8, 10, 11, 14, 12, 16, 17, 21, 21, 20, 15, 23, 18, 19, 22, 21, 25, 26, 27,
};

typedef struct MENU_VOLUME_SLIDER
{
    RENDER_PRIMITIVE lines[2];
    RENDER_PRIMITIVE quads[2];
} MENU_VOLUME_SLIDER;

enum
{
    MENU_FILE_BYTES = 61440,
    MENU_VOLUME_CHANNELS = 3
};

typedef struct
{
    uint32 file_data[MENU_FILE_BYTES / sizeof(uint32)];
    MENU_VOLUME_SLIDER volume[MENU_VOLUME_CHANNELS];

    struct
    {
        RENDER_PRIMITIVE line;
        RENDER_PRIMITIVE quad;
    } brightness;
} MENU_RESOURCES;

static MENU_RESOURCES menu_resources;
static RENDER_PRIMITIVE menu_selection_quad;
static RENDER_PRIMITIVE menu_recon_player[2];

enum
{
    MENU_RECON_POINTS = 8
};

static RENDER_PRIMITIVE menu_recon_points[MENU_RECON_POINTS][2];

static RENDER_PRIMITIVE *menu_recon_pair(uint32 row)
{
    if (!row || row > MENU_RECON_POINTS)
        abort();
    return menu_recon_points[row - 1];
}

static const char *menu_weapon_descriptions[MENU_WEAPON_KINDS];

static MENU_ROW menu_weapon_rows[MENU_WEAPON_ROWS];
static SPRITE menu_thumbnails[MENU_WEAPON_ROWS];

static const uint8 menu_initial_row_counts[MENU_LIST_COUNT] = {
    6,
    13,
    20,
    11,
    14,
    2,
    0,
    0,
    1,
    0,
    0,
    0,
    0,
};
static uint8 menu_row_counts[MENU_LIST_COUNT] = {
    6,
    13,
    20,
    11,
    14,
    2,
    0,
    0,
    1,
    0,
    0,
    0,
    0,
};

static MENU_ROW menu_dynamic_rows[MENU_DYNAMIC_ROWS];
static uint16 menu_row_handles[MENU_ROW_HANDLES];
static uint16 menu_main_handles[6];

static const char menu_map_label[] = "Map\n";
static const char *const menu_map_cells[1] = {menu_map_label};
static const char menu_objectives_label[] = "Objectives\n";
static const char *const menu_objectives_cells[1] = {menu_objectives_label};
static const char menu_parameters_label[] = "Parameters\n";
static const char *const menu_parameters_cells[1] = {menu_parameters_label};
static const char menu_briefing_label[] = "Briefing\n";
static const char *const menu_briefing_cells[1] = {menu_briefing_label};
static const char menu_weapons_label[] = "Weapons\n";
static const char *const menu_weapons_cells[1] = {menu_weapons_label};
static const char menu_options_label[] = "Options\n";
static const char *const menu_options_cells[1] = {menu_options_label};
static const char menu_brightness_help[] = "\nAdjust game lighting levels by moving bar up or down";
static const char *const menu_brightness_help_cells[1] = {menu_brightness_help};
static const MENU_ROW menu_main_rows[7] = {
    {1, menu_map_cells,             menu_main_handles + 0, 0, 0},
    {1, menu_objectives_cells,      menu_main_handles + 1, 0, 0},
    {1, menu_parameters_cells,      menu_main_handles + 2, 0, 0},
    {1, menu_briefing_cells,        menu_main_handles + 5, 0, 0},
    {1, menu_weapons_cells,         menu_main_handles + 3, 0, 0},
    {1, menu_options_cells,         menu_main_handles + 4, 0, 0},
    {1, menu_brightness_help_cells, menu_row_handles + 0,  0, 0},
};

static const char menu_debug_level_select_label[] = "Select Level";
static const char *const menu_debug_level_select_cells[1] = {menu_debug_level_select_label};
static const char menu_debug_zoom0_label[] = "To first zoom point";
static const char *const menu_debug_zoom0_cells[1] = {menu_debug_zoom0_label};
static const char menu_debug_zoom1_label[] = "To second zoom point";
static const char *const menu_debug_zoom1_cells[1] = {menu_debug_zoom1_label};
static const char menu_debug_complete_objectives_label[] = "Complete Objectives";
static const char *const menu_debug_complete_objectives_cells[1] = {menu_debug_complete_objectives_label};
static const char menu_debug_invincible_label[] = "Invincibility";
static const char menu_debug_on[] = " on";
static const char menu_debug_off[] = " off";
static const char *const menu_debug_invincible_cells[3] = {menu_debug_invincible_label, menu_debug_on, menu_debug_off};
static const char menu_debug_object_drawing_label[] = "Toggle CObj drawing";
static const char *const menu_debug_object_drawing_cells[1] = {menu_debug_object_drawing_label};
static const char menu_debug_revive_label[] = "Resurrect Gabriel";
static const char *const menu_debug_revive_cells[1] = {menu_debug_revive_label};
static const char menu_debug_display_label[] = "Debug Display";
static const char *const menu_debug_display_cells[3] = {menu_debug_display_label, menu_debug_on, menu_debug_off};
static const char menu_debug_unlimited_ammo_label[] = "Lots o' Bullets";
static const char *const menu_debug_unlimited_ammo_cells[1] = {menu_debug_unlimited_ammo_label};
static const char menu_debug_polygons_label[] = "Poly Debug";
static const char *const menu_debug_polygons_cells[3] = {menu_debug_polygons_label, menu_debug_on, menu_debug_off};
static const char menu_debug_radar_label[] = "NPCs on Radar";
static const char *const menu_debug_radar_cells[3] = {menu_debug_radar_label, menu_debug_on, menu_debug_off};
static const char menu_debug_invisible_label[] = "Invisible";
static const char *const menu_debug_invisible_cells[3] = {menu_debug_invisible_label, menu_debug_on, menu_debug_off};
static const char menu_debug_end_level_label[] = "End Level";
static const char *const menu_debug_end_level_cells[1] = {menu_debug_end_level_label};
static const MENU_ROW menu_debug_rows[13] = {
    {1, menu_debug_level_select_cells,        menu_row_handles + 0,  0, 0},
    {1, menu_debug_zoom0_cells,               menu_row_handles + 1,  0, 0},
    {1, menu_debug_zoom1_cells,               menu_row_handles + 2,  0, 0},
    {1, menu_debug_complete_objectives_cells, menu_row_handles + 3,  0, 0},
    {3, menu_debug_invincible_cells,          menu_row_handles + 4,  0, 0},
    {1, menu_debug_object_drawing_cells,      menu_row_handles + 7,  0, 0},
    {1, menu_debug_revive_cells,              menu_row_handles + 8,  0, 0},
    {3, menu_debug_display_cells,             menu_row_handles + 9,  0, 0},
    {1, menu_debug_unlimited_ammo_cells,      menu_row_handles + 12, 0, 0},
    {3, menu_debug_polygons_cells,            menu_row_handles + 13, 0, 0},
    {3, menu_debug_radar_cells,               menu_row_handles + 16, 0, 0},
    {3, menu_debug_invisible_cells,           menu_row_handles + 19, 0, 0},
    {1, menu_debug_end_level_cells,           menu_row_handles + 22, 0, 0},
};

static const char menu_level_georgia_street_label[] = "Georgia Street";
static const char *const menu_level_georgia_street_cells[1] = {menu_level_georgia_street_label};
static const char menu_level_destroyed_subway_label[] = "Destroyed subway";
static const char *const menu_level_destroyed_subway_cells[1] = {menu_level_destroyed_subway_label};
static const char menu_level_main_subway_label[] = "Main subway line";
static const char *const menu_level_main_subway_cells[1] = {menu_level_main_subway_label};
static const char menu_level_washington_park_label[] = "Washington Park";
static const char *const menu_level_washington_park_cells[1] = {menu_level_washington_park_label};
static const char menu_level_freedom_memorial_label[] = "Freedom Memorial";
static const char *const menu_level_freedom_memorial_cells[1] = {menu_level_freedom_memorial_label};
static const char menu_level_expo_reception_label[] = "Expo Center Reception";
static const char *const menu_level_expo_reception_cells[1] = {menu_level_expo_reception_label};
static const char menu_level_expo_dinorama_label[] = "Expo Center Dinorama";
static const char *const menu_level_expo_dinorama_cells[1] = {menu_level_expo_dinorama_label};
static const char menu_level_rhoemer_base_label[] = "Rhoemer's Base";
static const char *const menu_level_rhoemer_base_cells[1] = {menu_level_rhoemer_base_label};
static const char menu_level_base_bunker_label[] = "Base Bunker";
static const char *const menu_level_base_bunker_cells[1] = {menu_level_base_bunker_label};
static const char menu_level_base_tower_label[] = "Base Tower";
static const char *const menu_level_base_tower_cells[1] = {menu_level_base_tower_label};
static const char menu_level_base_escape_label[] = "Base Escape";
static const char *const menu_level_base_escape_cells[1] = {menu_level_base_escape_label};
static const char menu_level_rhoemer_stronghold_label[] = "Rhoemer's Stronghold";
static const char *const menu_level_rhoemer_stronghold_cells[1] = {menu_level_rhoemer_stronghold_label};
static const char menu_level_lower_stronghold_label[] = "Stronghold lower level";
static const char *const menu_level_lower_stronghold_cells[1] = {menu_level_lower_stronghold_label};
static const char menu_level_catacombs_label[] = "Stronghold catacombs";
static const char *const menu_level_catacombs_cells[1] = {menu_level_catacombs_label};
static const char menu_level_pharcom_warehouse_label[] = "PHARCOM warehouses";
static const char *const menu_level_pharcom_warehouse_cells[1] = {menu_level_pharcom_warehouse_label};
static const char menu_level_elite_guards_label[] = "PHARCOM elite guards";
static const char *const menu_level_elite_guards_cells[1] = {menu_level_elite_guards_label};
static const char menu_level_warehouse76_label[] = "Warehouse 76";
static const char *const menu_level_warehouse76_cells[1] = {menu_level_warehouse76_label};
static const char menu_level_silo_tunnels_label[] = "Silo access tunnels";
static const char *const menu_level_silo_tunnels_cells[1] = {menu_level_silo_tunnels_label};
static const char menu_level_tunnel_blackout_label[] = "Tunnel blackout";
static const char *const menu_level_tunnel_blackout_cells[1] = {menu_level_tunnel_blackout_label};
static const char menu_level_missile_silo_label[] = "Missile Silo";
static const char *const menu_level_missile_silo_cells[1] = {menu_level_missile_silo_label};
static const MENU_ROW menu_levels_rows[20] = {
    {1, menu_level_georgia_street_cells,     menu_row_handles + 0,  0, 0},
    {1, menu_level_destroyed_subway_cells,   menu_row_handles + 1,  0, 0},
    {1, menu_level_main_subway_cells,        menu_row_handles + 2,  0, 0},
    {1, menu_level_washington_park_cells,    menu_row_handles + 3,  0, 0},
    {1, menu_level_freedom_memorial_cells,   menu_row_handles + 4,  0, 0},
    {1, menu_level_expo_reception_cells,     menu_row_handles + 5,  0, 0},
    {1, menu_level_expo_dinorama_cells,      menu_row_handles + 6,  0, 0},
    {1, menu_level_rhoemer_base_cells,       menu_row_handles + 7,  0, 0},
    {1, menu_level_base_bunker_cells,        menu_row_handles + 8,  0, 0},
    {1, menu_level_base_tower_cells,         menu_row_handles + 9,  0, 0},
    {1, menu_level_base_escape_cells,        menu_row_handles + 10, 0, 0},
    {1, menu_level_rhoemer_stronghold_cells, menu_row_handles + 11, 0, 0},
    {1, menu_level_lower_stronghold_cells,   menu_row_handles + 12, 0, 0},
    {1, menu_level_catacombs_cells,          menu_row_handles + 13, 0, 0},
    {1, menu_level_pharcom_warehouse_cells,  menu_row_handles + 14, 0, 0},
    {1, menu_level_elite_guards_cells,       menu_row_handles + 15, 0, 0},
    {1, menu_level_warehouse76_cells,        menu_row_handles + 16, 0, 0},
    {1, menu_level_silo_tunnels_cells,       menu_row_handles + 17, 0, 0},
    {1, menu_level_tunnel_blackout_cells,    menu_row_handles + 18, 0, 0},
    {1, menu_level_missile_silo_cells,       menu_row_handles + 19, 0, 0},
};

static const char menu_option_restart_label[] = "Restart Mission";
static const char *const menu_option_restart_cells[1] = {menu_option_restart_label};
static const char menu_option_checkpoint_label[] = "Restart At Last Checkpoint";
static const char *const menu_option_checkpoint_cells[1] = {menu_option_checkpoint_label};
static const char menu_option_mission_select_label[] = "Select Mission";
static const char *const menu_option_mission_select_cells[1] = {menu_option_mission_select_label};
static const char menu_option_quit_label[] = "Quit Game";
static const char *const menu_option_quit_cells[1] = {menu_option_quit_label};
static const char menu_option_effects_label[] = "\nSound FX\n";
static const char *const menu_option_effects_cells[1] = {menu_option_effects_label};
static const char menu_option_music_label[] = "Music\n";
static const char *const menu_option_music_cells[1] = {menu_option_music_label};
static const char menu_option_voice_label[] = "Voice-over\n";
static const char *const menu_option_voice_cells[1] = {menu_option_voice_label};
static const char menu_option_sound_label[] = "Sound\t";
static const char menu_stereo[] = "stereo ";
static const char menu_mono[] = "mono\n";
static const char *const menu_option_sound_cells[3] = {menu_option_sound_label, menu_stereo, menu_mono};
static const char menu_option_brightness_label[] = "Game Brightness";
static const char *const menu_option_brightness_cells[1] = {menu_option_brightness_label};
static const char menu_option_centering_label[] = "Screen Centering";
static const char *const menu_option_centering_cells[1] = {menu_option_centering_label};
static const char menu_option_controller_label[] = "Controller";
static const char *const menu_option_controller_cells[1] = {menu_option_controller_label};
static const MENU_ROW menu_options_rows[11] = {
    {1, menu_option_restart_cells,        menu_row_handles + 9,  0, 0},
    {1, menu_option_checkpoint_cells,     menu_row_handles + 10, 0, 0},
    {1, menu_option_mission_select_cells, menu_row_handles + 11, 0, 0},
    {1, menu_option_quit_cells,           menu_row_handles + 12, 0, 0},
    {1, menu_option_effects_cells,        menu_row_handles + 0,  0, 0},
    {1, menu_option_music_cells,          menu_row_handles + 1,  0, 0},
    {1, menu_option_voice_cells,          menu_row_handles + 2,  0, 0},
    {3, menu_option_sound_cells,          menu_row_handles + 14, 0, 0},
    {1, menu_option_brightness_cells,     menu_row_handles + 4,  0, 0},
    {1, menu_option_centering_cells,      menu_row_handles + 8,  0, 0},
    {1, menu_option_controller_cells,     menu_row_handles + 3,  0, 0},
};

static const char menu_pad_vibration_label[] = "Vibration\t";
static const char menu_pad_on[] = "on ";
static const char menu_pad_off[] = "off";
static const char *const menu_pad_vibration_cells[3] = {menu_pad_vibration_label, menu_pad_on, menu_pad_off};
static const char menu_pad_invert_label[] = "Invert Aim\t";
static const char menu_pad_yes[] = "yes ";
static const char menu_pad_no[] = "no";
static const char *const menu_pad_invert_cells[3] = {menu_pad_invert_label, menu_pad_yes, menu_pad_no};
static const char menu_pad_preset_label[] = "Preset config\t";
static const char menu_pad_preset_placeholder[] = "zzzzzzzzz";
static const char *const menu_pad_preset_cells[2] = {menu_pad_preset_label, menu_pad_preset_placeholder};
static const char menu_pad_config_label[] = "\nController Configuration:";
static const char *const menu_pad_config_cells[1] = {menu_pad_config_label};
static const char menu_pad_aim_label[] = "   Aim\t\t\t\t  ";
static const char menu_pad_button_placeholder[] = "?";
static const char *const menu_pad_aim_cells[2] = {menu_pad_aim_label, menu_pad_button_placeholder};
static const char menu_pad_use_zoom_label[] = "   Use/Zoom In\t\t  ";
static const char *const menu_pad_use_zoom_cells[2] = {menu_pad_use_zoom_label, menu_pad_button_placeholder};
static const char menu_pad_target_lock_label[] = "   Target Lock\t\t  ";
static const char *const menu_pad_target_lock_cells[2] = {menu_pad_target_lock_label, menu_pad_button_placeholder};
static const char menu_pad_step_left_label[] = "   Step Left\t\t\t  ";
static const char *const menu_pad_step_left_cells[2] = {menu_pad_step_left_label, menu_pad_button_placeholder};
static const char menu_pad_step_right_label[] = "   Step Right\t\t\t  ";
static const char *const menu_pad_step_right_cells[2] = {menu_pad_step_right_label, menu_pad_button_placeholder};
static const char menu_pad_roll_zoom_label[] = "   Roll/Zoom Out\t\t  ";
static const char *const menu_pad_roll_zoom_cells[2] = {menu_pad_roll_zoom_label, menu_pad_button_placeholder};
static const char menu_pad_kneel_label[] = "   Kneel\t\t\t\t  ";
static const char *const menu_pad_kneel_cells[2] = {menu_pad_kneel_label, menu_pad_button_placeholder};
static const char menu_pad_shoot_label[] = "   Shoot\t\t\t\t  ";
static const char *const menu_pad_shoot_cells[2] = {menu_pad_shoot_label, menu_pad_button_placeholder};
static const char menu_pad_change_weapon_label[] = "   Change Weapon\t  ";
static const char *const menu_pad_change_weapon_cells[2] = {menu_pad_change_weapon_label, menu_pad_button_placeholder};
static const char menu_pad_cancel[] = "   Cancel   ";
static const char menu_pad_accept[] = "Accept   ";
static const char menu_pad_reset[] = "Reset";
static const char *const menu_pad_confirm_cells[3] = {menu_pad_cancel, menu_pad_accept, menu_pad_reset};
static const MENU_ROW menu_pad_rows[14] = {
    {3, menu_pad_vibration_cells,     menu_row_handles + 21, 0, 0},
    {3, menu_pad_invert_cells,        menu_row_handles + 24, 0, 0},
    {2, menu_pad_preset_cells,        menu_row_handles + 28, 0, 0},
    {1, menu_pad_config_cells,        menu_row_handles + 27, 0, 0},
    {2, menu_pad_aim_cells,           menu_row_handles + 0,  0, 0},
    {2, menu_pad_use_zoom_cells,      menu_row_handles + 2,  0, 0},
    {2, menu_pad_target_lock_cells,   menu_row_handles + 4,  0, 0},
    {2, menu_pad_step_left_cells,     menu_row_handles + 6,  0, 0},
    {2, menu_pad_step_right_cells,    menu_row_handles + 8,  0, 0},
    {2, menu_pad_roll_zoom_cells,     menu_row_handles + 10, 0, 0},
    {2, menu_pad_kneel_cells,         menu_row_handles + 12, 0, 0},
    {2, menu_pad_shoot_cells,         menu_row_handles + 14, 0, 0},
    {2, menu_pad_change_weapon_cells, menu_row_handles + 16, 0, 0},
    {3, menu_pad_confirm_cells,       menu_row_handles + 18, 0, 0},
};

static const char menu_choice_no[] = "\nNo\t";
static const char menu_choice_yes[] = "Yes";
static const char *const menu_dialog_choices[2] = {menu_choice_no, menu_choice_yes};
static const char menu_notice_restart[] = "\n\nDo you really want to restart this mission?";
static const char menu_notice_checkpoint[] = "\n\nDo you really want to restart at the last checkpoint?";
static const char menu_notice_quit[] = "\n\nDo you really want to abort this game?";
static const char menu_notice_weapon_unavailable[] = "\n\n\n\nCannot change weapons while performing current action";
static const char menu_notice_controller_missing[] = "\n\n\nController missing.\n\nPlease reinsert controller into controller port 1 and press the START button to continue";

enum
{
    MENU_NOTICE_RESTART,
    MENU_NOTICE_CHECKPOINT,
    MENU_NOTICE_QUIT,
    MENU_NOTICE_WEAPON_UNAVAILABLE,
    MENU_NOTICE_CONTROLLER,
    MENU_NOTICE_COUNT
};

static const char *const menu_dialog_notices[MENU_NOTICE_COUNT] = {menu_notice_restart, menu_notice_checkpoint, menu_notice_quit, menu_notice_weapon_unavailable, menu_notice_controller_missing};
static const char *menu_dialog_text[1];
static const MENU_ROW menu_initial_dialog_rows[2] = {
    {1, menu_dialog_text, menu_row_handles,     0, 0},
    {0, NULL,             menu_row_handles + 1, 0, 0},
};
static MENU_ROW menu_dialog_rows[2] = {
    {1, menu_dialog_text, menu_row_handles,     0, 0},
    {0, NULL,             menu_row_handles + 1, 0, 0},
};

typedef struct
{
    const MENU_ROW *rows;
    uint32 capacity;
    uint32 limit;
} MENU_ROW_LIST;

static const MENU_ROW_LIST menu_row_lists[MENU_LIST_COUNT] = {
    {menu_main_rows,     7,                 0                },
    {menu_debug_rows,    13,                0                },
    {menu_levels_rows,   20,                0                },
    {menu_options_rows,  11,                0                },
    {menu_pad_rows,      14,                0                },
    {menu_dialog_rows,   2,                 0                },
    {menu_weapon_rows,   MENU_WEAPON_ROWS,  MENU_DYNAMIC_ROWS},
    {menu_dynamic_rows,  MENU_DYNAMIC_ROWS, MENU_DYNAMIC_ROWS},
    {menu_main_rows + 6, 1,                 0                },
    {menu_dynamic_rows,  MENU_DYNAMIC_ROWS, MENU_DYNAMIC_ROWS},
    {menu_dynamic_rows,  MENU_DYNAMIC_ROWS, MENU_DYNAMIC_ROWS},
    {menu_dynamic_rows,  MENU_DYNAMIC_ROWS, MENU_DYNAMIC_ROWS},
    {NULL,               0,                 0                },
};
static const MENU_ROW_LIST *menu_active_list;

static const char menu_preset_standard[] = "Standard";
static const char menu_preset_alternate[] = "Alternate";
static const char menu_preset_custom[] = "Custom";
static const char *const menu_preset_labels[3] = {menu_preset_standard, menu_preset_alternate, menu_preset_custom};
static const char menu_unassigned_button_text[] = "";

static const char menu_objective_prefix[] = "- ";
static const char *objective_menu_strings[MENU_OBJECTIVE_TEXTS][2] = {
    {menu_objective_prefix, NULL},
    {menu_objective_prefix, NULL},
    {menu_objective_prefix, NULL},
    {menu_objective_prefix, NULL},
    {menu_objective_prefix, NULL},
    {menu_objective_prefix, NULL},
    {menu_objective_prefix, NULL},
    {menu_objective_prefix, NULL},
};
static const char *const menu_objective_headings[] = {
    "  none",
    "Mission Objectives:",
    "\nCompleted Objectives:",
    "\nFailed Objectives:",
    "Mission Parameters:",
    "\nFailed Parameters:",
    "Current Location",
};
static const char *const menu_ammo_strings[2] = {
    "Ammo: ",
    "../...",
};

void menu_rows_reset(void)
{
    uint32 idx;
    menu_recon_player_point = (MENU_RECON_POINT){255, 255, 0, 0};
    menu_dialog_action = NULL;
    menu_history = (MENU_HISTORY){0};
    menu_highlight = (MENU_HIGHLIGHT){0};
    memset(menu_pad.bindings, 255, sizeof(menu_pad.bindings));
    menu_pad.choice = 0;
    menu_presentation = (MENU_PRESENTATION){255, 255, 255, 255, 0xFFFF, 0};
    menu_control = (MENU_CONTROL){
        .opened_at = 0xFFFFFFFF, .refresh_due = 0xFFFFFFFF, .hint0 = 9u, .hint1 = 9u, .input = {.prev_buttons = 0x0840u, .delay = 4u, .step = 1u}
    };
    menu_position.selection = 0;
    menu_pal_rect = (PSX_RECT){768, 510, 256, 2};
    memcpy(menu_row_counts, menu_initial_row_counts, sizeof(menu_row_counts));
    memset(menu_dynamic_rows, 0, sizeof(menu_dynamic_rows));
    memset(menu_weapon_rows, 0, sizeof(menu_weapon_rows));
    for (uint32 desc_idx = 0; desc_idx < MENU_WEAPON_KINDS; ++desc_idx)
    {
        menu_weapon_descriptions[desc_idx] = NULL;
    }
    memset(menu_row_handles, 0, sizeof(menu_row_handles));
    memset(menu_main_handles, 0, sizeof(menu_main_handles));
    menu_dialog_text[0] = NULL;
    memcpy(menu_dialog_rows, menu_initial_dialog_rows, sizeof(menu_dialog_rows));
    menu_active_list = NULL;
    for (idx = 0; idx < MENU_OBJECTIVE_TEXTS; ++idx)
    {
        objective_menu_strings[idx][0] = menu_objective_prefix;
        objective_menu_strings[idx][1] = NULL;
    }
}

static void menu_require_row_index(uint32 idx, uint32 capacity)
{
    /* authorized sf-menu-native-row-extents repair */
    if (idx >= capacity)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: MENU row index %u exceeds capacity %u\n", (unsigned)idx, (unsigned)capacity));
        abort();
    }
}

static uint32 menu_pulse_color(uint32 rgb0, uint32 rgb1, uint32 weight);
static const MENU_RECON_POINT *menu_recon_descriptor(uint32 sel);
static uint32 menu_map_vertex(uint32 xy, sint32 x, sint32 y);
static uint32 iMenuVolumeMusicStop(void);
static uint32 menu_enter(uint32 list);
static uint32 menu_dialog_show(const char *text, uint32 mode, uint32 selection, const MENU_ACTION *action);
static uint32 menu_row_toggle_highlight(const MENU_ROW *row, uint32 first_selected, uint32 focused);
static uint32 menu_volume_build(MENU_VOLUME_SLIDER *slider, uint32 y, sint32 w, uint32 offset);
static uint32 menu_volume_highlight(MENU_VOLUME_SLIDER *slider, uint32 selected);
static uint32 menu_volume_set_value(MENU_VOLUME_SLIDER *slider, uint32 offset);
static uint32 menu_volume_remove(MENU_VOLUME_SLIDER *slider);
static uint32 confirm_selection(void);
static void menu_option_activate(void);
static void menu_weapon_select(uint32 depth);
static uint32 menu_weapon_description_show(void);
static void menu_rows_rebuild(sint32 idx);
static void menu_selection_change(sint32 sel);
static uint32 menu_main_select(uint32 requested);
static void menu_columns_select(uint32 requested, uint32 prev, uint32 list);
static uint32 menu_briefing_selection_changed(uint32 sel);
static uint32 menu_briefing_select(sint32 sel, const MISSION_BRIEFING *briefing);
static uint32 menu_dialog_select(sint32 sel, uint32 mode);
static uint32 menu_brightness_select(uint32 level);
static void noop(void);
static uint32 menu_volume_remove_all(void);
static uint32 menu_brightness_close(void);
static uint32 menu_debug_select(sint32 sel);
static uint32 debug_enable(void);
static uint32 menu_debug_enable(uint32 sel);
static uint32 debug_disable(void);
static uint32 menu_debug_disable(uint32 sel);
static uint32 menu_options_select(sint32 sel);
static uint32 menu_volume_adjust_selected(uint32 delta);
static uint32 menu_volume_adjust(uint32 delta, uint32 sel);
static uint32 menu_option_adjust(uint32 delta);
static void menu_controller_select(uint32 sel);
static void menu_controller_edit(uint16 buttons, sint32 sel);
static uint32 menu_input_update(uint32 tick, uint32 deadline);
uint32 menu_weapon_stream_update(uint32 row);
static uint32 menu_weapon_rows_build(void);
static uint32 menu_briefing_rows_build(void);
static uint32 menu_debug_highlight(void);
static uint32 menu_options_initialize(void);
static uint32 menu_controller_initialize(void);
static uint32 menu_brightness_initialize(void);
static uint32 menu_open(void);
static void menu_rows_render(uint32 first_row);

typedef uint32 (*MENU_MAP_FUNCTION)(sint32 region, const VEC3 *pos, uint32 *xy_ret);

static const MENU_MAP_FUNCTION menu_recon_maps[MENU_RECON_LEVEL_COUNT] = {
    subway, subway, subway3, park, park, museum, museum2, baseext, NULL, chopper, baseext, church, church2, NULL, whouse, whouse, inwhouse, NULL, NULL, silo,
};

static const MENU_SELECTION_CALLBACK menu_selection_callbacks[MENU_LIST_COUNT] = {
    {.kind = MENU_SELECTION_UNSIGNED,      .invoke.unsigned_function = menu_main_select               },
    {.kind = MENU_SELECTION_SIGNED,        .invoke.signed_function = menu_debug_select                },
    {.kind = MENU_SELECTION_VOID_SIGNED,   .invoke.void_signed_function = menu_selection_change       },
    {.kind = MENU_SELECTION_SIGNED,        .invoke.signed_function = menu_options_select              },
    {.kind = MENU_SELECTION_VOID_UNSIGNED, .invoke.void_unsigned_function = menu_controller_select    },
    {.kind = MENU_SELECTION_SIGNED,        .invoke.signed_function = choose                           },
    {.kind = MENU_SELECTION_SIGNED,        .invoke.signed_function = inspect                          },
    {.kind = MENU_SELECTION_VOID_UNSIGNED, .invoke.void_unsigned_function = recon_select              },
    {.kind = MENU_SELECTION_UNSIGNED,      .invoke.unsigned_function = menu_brightness_select         },
    {.kind = MENU_SELECTION_VOID_UNSIGNED, .invoke.void_unsigned_function = columns                   },
    {.kind = MENU_SELECTION_VOID_UNSIGNED, .invoke.void_unsigned_function = columns                   },
    {.kind = MENU_SELECTION_UNSIGNED,      .invoke.unsigned_function = menu_briefing_selection_changed},
    {.kind = MENU_SELECTION_VOID,          .invoke.void_function = noop                               },
};

static const MENU_ACTION menu_command_open_selection = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = confirm_selection};
static const MENU_ACTION menu_command_debug_activate = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = cheat};
static const MENU_ACTION menu_command_level_activate = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = warp};
static const MENU_ACTION menu_command_option_activate = {.kind = MENU_ACTION_VOID, .invoke.void_function = menu_option_activate};
static const MENU_ACTION menu_command_dialog_accept = {.kind = MENU_ACTION_VOID, .invoke.void_function = accept};
static const MENU_ACTION menu_command_weapon_description = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = menu_weapon_description_show};
static const MENU_ACTION menu_command_brightness_accept = {.kind = MENU_ACTION_VOID, .invoke.void_function = brightness};
static const MENU_ACTION menu_command_briefing_next = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = advance};
static const MENU_ACTION menu_command_calibration_accept = {.kind = MENU_ACTION_VOID, .invoke.void_function = position};
static const MENU_ACTION menu_command_levels_init = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = current_level};
static const MENU_ACTION menu_command_weapons_init = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = menu_weapon_rows_build};
static const MENU_ACTION menu_command_recon_init = {.kind = MENU_ACTION_VOID, .invoke.void_function = recon};
static const MENU_ACTION menu_command_objectives_init = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = objectives_build};
static const MENU_ACTION menu_command_parameters_init = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = conditions};
static const MENU_ACTION menu_command_briefing_init = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = menu_briefing_rows_build};
static const MENU_ACTION menu_command_calibration_init = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = calibration};
static const MENU_ACTION menu_command_debug_display = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = menu_debug_highlight};
static const MENU_ACTION menu_command_options_display = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = menu_options_initialize};
static const MENU_ACTION menu_command_controller_display = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = menu_controller_initialize};
static const MENU_ACTION menu_command_brightness_display = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = menu_brightness_initialize};
static const MENU_ACTION *const menu_command_callbacks[MENU_LIST_COUNT] = {[MENU_LIST_MAIN] = &menu_command_open_selection, [MENU_LIST_DEBUG] = &menu_command_debug_activate, [MENU_LIST_LEVELS] = &menu_command_level_activate, [MENU_LIST_OPTIONS] = &menu_command_option_activate, [MENU_LIST_DIALOG] = &menu_command_dialog_accept, [MENU_LIST_WEAPONS] = &menu_command_weapon_description, [MENU_LIST_BRIGHTNESS] = &menu_command_brightness_accept, [MENU_LIST_BRIEFING] = &menu_command_briefing_next, [MENU_LIST_EMPTY] = &menu_command_calibration_accept};
static const MENU_ACTION *const menu_initialize_callbacks[MENU_LIST_COUNT] = {[MENU_LIST_LEVELS] = &menu_command_levels_init, [MENU_LIST_WEAPONS] = &menu_command_weapons_init, [MENU_LIST_RECON] = &menu_command_recon_init, [MENU_LIST_OBJECTIVES] = &menu_command_objectives_init, [MENU_LIST_PARAMETERS] = &menu_command_parameters_init, [MENU_LIST_BRIEFING] = &menu_command_briefing_init, [MENU_LIST_EMPTY] = &menu_command_calibration_init};
static const MENU_ACTION *const menu_display_callbacks[MENU_LIST_COUNT] = {[MENU_LIST_DEBUG] = &menu_command_debug_display, [MENU_LIST_OPTIONS] = &menu_command_options_display, [MENU_LIST_CONTROLLER] = &menu_command_controller_display, [MENU_LIST_BRIGHTNESS] = &menu_command_brightness_display};

typedef uint32 (*MENU_CLEANUP_CALLBACK)(void);

static const MENU_CLEANUP_CALLBACK menu_cleanup_callbacks[MENU_LIST_COUNT] = {[MENU_LIST_OPTIONS] = menu_volume_remove_all, [MENU_LIST_WEAPONS] = artwork, [MENU_LIST_RECON] = clear, [MENU_LIST_BRIGHTNESS] = menu_brightness_close, [MENU_LIST_EMPTY] = restore};

static uint32 menu_pulse_color(uint32 rgb0, uint32 rgb1, uint32 weight)
{
    uint32 channel, rgb = 0;
    for (channel = 0; channel < 3; ++channel)
    {
        uint32 shift = channel * 8;
        rgb |= ((sint32)(weight * (rgb0 >> shift & 255u) + (256 - weight) * (rgb1 >> shift & 255u)) >> 8 & 255u) << shift;
    }
    return rgb;
}

static const MENU_RECON_POINT *menu_recon_objective(sint32 level, uint32 idx)
{
    const MENU_RECON_MAP *map;
    XASSERT(level >= 0 && level < MENU_RECON_LEVEL_COUNT);
    map = menu_recon_levels + level;
    /* authorized sf-menu-recon-missing-descriptor repair */
    if (!map->points)
    {
        return NULL;
    }
    XASSERT(idx < map->count);
    if (idx >= map->count)
    {
        return NULL;
    }
    return map->points + idx;
}

static const MENU_RECON_POINT *menu_recon_descriptor(uint32 sel)
{
    if (!sel)
        return &menu_recon_player_point;
    return menu_recon_objective((sint32)((sint16)level_metadata.selected_level), menu_dynamic_rows[sel].objective);
}

static uint32 menu_map_vertex(uint32 xy, sint32 x, sint32 y)
{
    return (uint32)(sint32)(sint16)xy + (uint32)x - 57 & 65535 | ((uint32)(sint32)(sint16)(xy >> 16) + (uint32)y - 5) << 16;
}

static uint32 iMenuVolumeMusicStop(void)
{
    uint8 active;
    FUNCTION_MARKER(0x8013DF54, "FULL.MENU.OVL");
    sound_pause(1);
    SysStopSong(1, 0);
    active = SysSoundIsXAPlaying();
    if (active != 0)
        return SysStopXA();
    return active;
}

static uint32 subway(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013DF9C, "FULL.MENU.OVL");
    if (region == 0)
    {
        x = pos->v[2] / 111 - 61;
        y = pos->v[0] / 111 - 53;
        *xy_ret = (uint16)x | (uint32)y << 16;
        if (pos->v[1] < 1951)
            return 0;
        return pos->v[0] >= -2849;
    }
    if (region == 2)
    {
        x = pos->v[0] / 33 - 37;
        y = pos->v[2] / -34 + 107;
        *xy_ret = (uint16)x | (uint32)y << 16;
        return (uint32)pos->v[1] - 1031 < 0x398;
    }
    if (pos->v[1] > 0)
    {
        x = pos->v[0] / 110 - 23;
        y = pos->v[2] / -138 - 4;
    }
    else
    {
        x = pos->v[0] / 118 + 31;
        y = pos->v[2] / -140 - 6;
    }
    *xy_ret = (uint16)x | (uint32)y << 16;
    return pos->v[1] < 1031;
}

static uint32 subway3(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E180, "FULL.MENU.OVL");
    x = pos->v[0] / 1057 + 12;
    y = pos->v[2] / -1094 + 37;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return 1;
}

static uint32 park(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E1E0, "FULL.MENU.OVL");
    x = pos->v[0] / 278 - 4;
    y = pos->v[2] / -276 - 3;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return 1;
}

static uint32 museum(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E240, "FULL.MENU.OVL");
    x = pos->v[0] / 95 + 69;
    y = pos->v[2] / -95 - 18;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return 1;
}

static uint32 museum2(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E2A4, "FULL.MENU.OVL");
    x = pos->v[0] / 76 + 28;
    y = pos->v[2] / -77 - 168;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return 1;
}

static uint32 baseext(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E304, "FULL.MENU.OVL");
    x = pos->v[0] / 111 - 12;
    y = pos->v[2] / -108 - 40;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return pos->v[1] >= -179;
}

static uint32 chopper(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E374, "FULL.MENU.OVL");
    x = pos->v[0] / 86 - 7;
    y = pos->v[2] / -89 - 17;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return 1;
}

static uint32 church(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E3D8, "FULL.MENU.OVL");
    x = pos->v[2] / 144 + 27;
    y = pos->v[0] / 120 - 11;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return 1;
}

static uint32 church2(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E43C, "FULL.MENU.OVL");
    x = pos->v[2] / 136 + 64;
    y = pos->v[0] / 135 + 37;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return 1;
}

static uint32 whouse(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E4A0, "FULL.MENU.OVL");
    x = pos->v[0] / 123 - 2;
    y = pos->v[2] / -150 + 14;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return pos->v[1] >= 373;
}

static uint32 inwhouse(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E50C, "FULL.MENU.OVL");
    x = pos->v[0] / 79 - 25;
    y = pos->v[2] / -95 + 47;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return 1;
}

static uint32 silo(sint32 region, const VEC3 *pos, uint32 *xy_ret)
{
    sint32 x, y;
    FUNCTION_MARKER(0x8013E570, "FULL.MENU.OVL");
    if (region == 0)
    {
        x = pos->v[0] / 29 - 244;
        y = pos->v[1] / -29 + 41;
        *xy_ret = (uint16)x | (uint32)y << 16;
        return pos->v[0] >= 4937;
    }
    x = pos->v[2] / -84 - 124;
    y = pos->v[0] / 83 - 19;
    *xy_ret = (uint16)x | (uint32)y << 16;
    return pos->v[0] < 4937;
}

static uint32 pulse(void)
{
    FUNCTION_MARKER(0x8013E664, "FULL.MENU.OVL");
    return recon_pulse(menu_position.signed_selection);
}

static uint32 recon_pulse(sint32 sel)
{
    uint32 tick, weight, rgb, row;
    RENDER_PRIMITIVE *marker;
    const MENU_RECON_POINT *point;
    uint32 pulse, radius, xy;
    FUNCTION_MARKER(0x8013E66C, "FULL.MENU.OVL");
    weight = (sint32)(rcos((sint32)(game_update_clock << 8)) + 4096u) >> 5;
    if (sel <= 0)
    {
        rgb = menu_pulse_color(0x005CFFFF, 0x00005CFF, weight);
        marker = menu_recon_player;
        marker->packet.f4.rgbc.rgbc = rgb | 0x28000000;
        return 0x28000000;
    }
    rgb = menu_pulse_color(0x005C5CFF, 0x0000FFFF, weight);
    tick = game_update_clock;
    marker = menu_recon_pair(menu_position.selection);
    marker->packet.f4.rgbc.rgbc = rgb | 0x28000000;
    weight = (sint32)(rcos((sint32)(tick << 8)) + 4096u) >> 5;
    rgb = menu_pulse_color(0x00A4A45C, 0x00C05C00, weight);
    marker = menu_recon_player;
    row = menu_position.selection;
    marker->packet.f4.rgbc.rgbc = rgb | 0x28000000;
    if (row)
    {
        point = menu_recon_objective((sint32)((sint16)level_metadata.selected_level), menu_dynamic_rows[row].objective);
    }
    else
        point = &menu_recon_player_point;
    marker = menu_recon_pair(menu_position.selection);
    if (!marker->node || !point)
        return 0;
    xy = point->x - 57 & 65535 | (uint32)(point->y - 5) << 16;
    pulse = game_update_clock >> 1 & 3;
    radius = pulse < 2 ? pulse + 1 : 5 - pulse;
    marker = menu_recon_pair(menu_position.selection);
    return InterfacePlaceQuad(marker, (sint32)xy, (sint16)radius, radius);
}

static uint32 hints(uint32 hint0, uint32 hint1)
{
    char text[40];
    uint32 prev;
    const char *label0, *label1;
    uint16 marker;
    uint8 window;
    FUNCTION_MARKER(0x8013E9A8, "FULL.MENU.OVL");
    prev = menu_control.hint0;
    if (prev == hint0)
    {
        prev = menu_control.hint1;
        if (prev == hint1)
            return prev;
    }
    menu_control.hint0 = hint0;
    window = menu_presentation.hint_window;
    menu_control.hint1 = hint1;
    if (window != 255)
    {
        if (hint0 == MENU_HINT_NONE)
            TextRemoveWindow(window);
        else
            TextRemoveWindowNow(window);
    }
    if (hint0 == MENU_HINT_NONE)
        return 9;
    if (hint1 == MENU_HINT_NONE)
        strcpy(text, menu_hint_labels[hint0]);
    else
    {
        label0 = menu_hint_labels[hint0];
        label1 = menu_hint_labels[hint1];
        snprintf(text, sizeof(text), "%s    %s", label0, label1);
    }
    TextSetWindowJustification(menu_presentation.hint_window, 0);
    marker = TextAddString(menu_presentation.hint_window, text, -1, (TEXT_GLYPH_BUFFER){menu_hint_glyphs, 25});
    TextStringMakeNoise(marker, 1);
    if (25 < TextStringLength(marker, 1))
        return EGSDebugAssert(1, NULL, diagnostic_file_menu, 1159);
    return 0;
}

static uint32 reshape(uint32 x, uint32 y, uint32 w, uint32 h)
{
    sint32 target_x, target_y, prev_x, prev_y;
    sint32 dw, dh;
    FUNCTION_MARKER(0x8013EB30, "FULL.MENU.OVL");
    menu_highlight.target.x = (sint16)(uint16)(x << 6);
    menu_highlight.target.y = (sint16)(uint16)(y << 6);
    target_x = menu_highlight.target.x;
    prev_x = menu_highlight.cur.x;
    target_y = menu_highlight.target.y;
    prev_y = menu_highlight.cur.y;
    menu_highlight.target.width = (sint16)(uint16)(w << 6);
    menu_highlight.target.height = (sint16)(uint16)(h << 6);
    dw = menu_highlight.target.width - menu_highlight.cur.width;
    dh = menu_highlight.target.height - menu_highlight.cur.height;
    menu_highlight.step.x = (sint16)(uint16)((target_x - prev_x) / 4);
    menu_highlight.step.y = (sint16)(uint16)((target_y - prev_y) / 4);
    menu_highlight.step.width = (sint16)(uint16)(dw / 4);
    dh /= 4;
    menu_highlight.step.height = (sint16)(uint16)dh;
    return dh;
}

static uint32 highlight(const PSX_RECT *rect)
{
    FUNCTION_MARKER(0x8013EC20, "FULL.MENU.OVL");
    // authorized sf-text-empty-and-missing-bounds repair
    if (!rect)
        return reshape(0, 0, 0, 0);
    return reshape(rect->x - 3, rect->y - 2, rect->w + 6, rect->h + 4);
}

static uint32 menu_enter(uint32 list)
{
    const MENU_SELECTION_CALLBACK *selector;
    const MENU_ROW_LIST *rows;
    uint32 prev, child, retain, tick;
    MENU_CLEANUP_CALLBACK cleanup;
    uint16 marker;
    uint8 window;
    sint32 justify;
    FUNCTION_MARKER(0x8013EC60, "FULL.MENU.OVL");
    prev = menu_control.list;
    cleanup = menu_cleanup_callbacks[prev];
    if (cleanup != NULL)
    {
        if (list != 0)
            (void)cleanup();
        else
        {
            if (prev != (uint32)menu_root_destinations[menu_history.entries[menu_history.depth].selection])
                (void)cleanup();
        }
    }
    if (prev == 0)
    {
        child = menu_root_destinations[menu_position.selection];
        cleanup = menu_cleanup_callbacks[child];
        if (cleanup != NULL && list != child)
            (void)cleanup();
    }
    else
    {
        marker = menu_presentation.notice;
        if (marker != 0xFFFF)
        {
            TextRemoveString(marker);
            menu_presentation.notice = 0xFFFF;
        }
    }
    retain = 0;
    if (list == 0)
    {
        retain = prev == (uint32)menu_root_destinations[menu_history.entries[menu_history.depth].selection];
    }
    if (retain == 0 && prev == 0)
    {
        retain = list == (uint32)menu_root_destinations[menu_position.selection];
    }
    if (retain != 0)
    {
        if (prev == 0)
        {
            rows = menu_row_lists + list;
            selector = menu_selection_callbacks + list;
            menu_position.selection = 0;
            menu_control.list = list;
            menu_active_list = rows;
            menu_selection_invoke(selector, 0);
        }
        if (list == 0)
        {
            selector = menu_selection_callbacks + prev;
            menu_selection_invoke(selector, 127);
        }
        menu_control.list = list;
    }
    else
    {
        TextRemoveWindow(menu_presentation.body_window);
        TextRemoveWindow(menu_presentation.detail_window);
        tick = game_update_clock;
        menu_control.list = list;
        menu_position.selection = 0;
        menu_control.refresh_due = tick + 10;
    }
    window = menu_presentation.body_window;
    rows = menu_row_lists + menu_control.list;
    menu_active_list = rows;
    TextSetWindowColor(window, 110, 130, 200);
    justify = -1;
    if (list == 5 && menu_control.dialog_mode != 1)
        justify = 0;
    TextSetWindowJustification(menu_presentation.body_window, justify);
    return SysPlaySong(5, 1, 0, 0);
}

static uint32 push(uint32 list)
{
    uint32 idx, list_id, sel;
    uint8 depth;
    FUNCTION_MARKER(0x8013EF1C, "FULL.MENU.OVL");
    depth = menu_history.depth;
    while (depth >= MENU_HISTORY_ENTRY_COUNT)
    {
        for (idx = 0; idx + 1 < MENU_HISTORY_ENTRY_COUNT; ++idx)
        {
            menu_history.entries[idx] = menu_history.entries[idx + 1];
        }
        depth = menu_history.depth - 1;
        menu_history.depth = depth;
    }
    depth = menu_history.depth;
    list_id = menu_control.list;
    menu_history.entries[depth].list = (uint8)list_id;
    depth = menu_history.depth;
    sel = menu_position.selection;
    menu_history.entries[depth].selection = (uint8)sel;
    menu_history.depth = (uint8)(menu_history.depth + 1);
    return menu_enter(list);
}

static void pop(void)
{
    const MENU_SELECTION_CALLBACK *selector;
    uint8 depth, sel;
    uint32 list;
    FUNCTION_MARKER(0x8013F020, "FULL.MENU.OVL");
    iMenuVolumeMusicStop();
    depth = menu_history.depth;
    if (depth == 0)
    {
        dismiss();
        return;
    }
    --depth;
    menu_history.depth = depth;
    menu_enter(menu_history.entries[depth].list);
    sel = menu_history.entries[menu_history.depth].selection;
    list = menu_control.list;
    menu_position.selection = sel;
    if (list != 0)
        return;
    selector = menu_selection_callbacks;
    {
        menu_selection_invoke(selector, sel);
        return;
    }
}

static uint32 quit(void)
{
    uint16 flags;
    FUNCTION_MARKER(0x8013F0D0, "FULL.MENU.OVL");
    dismiss();
    InterfaceSetMode(0);
    flags = view_at(0)->flags;
    view_at(0)->flags = (uint16)(flags & 0xFFFE);
    return SysHalt(5);
}

static uint32 stop(void)
{
    FUNCTION_MARKER(0x8013F118, "FULL.MENU.OVL");
    dismiss();
    InterfaceSetMode(0);
    return mission_stop();
}

static uint32 restart(void)
{
    FUNCTION_MARKER(0x8013F148, "FULL.MENU.OVL");
    checkpoint_reset();
    dismiss();
    InterfaceSetMode(0);
    return SysChangeLevel(((sint16)level_metadata.selected_level));
}

static uint32 menu_dialog_show(const char *text, uint32 mode, uint32 selection, const MENU_ACTION *action)
{
    uint32 list;
    FUNCTION_MARKER(0x8013F188, "FULL.MENU.OVL");
    list = menu_control.list;
    menu_control.dialog_mode = mode;
    if (list == 5)
        menu_enter(5);
    else
        push(5);
    menu_dialog_action = action;
    menu_dialog_text[0] = text;
    menu_position.selection = selection;
    if (mode == 0)
        hints(8, 9);
    if (mode == 0 || mode == 1)
    {
        menu_row_counts[MENU_LIST_DIALOG] = 1;
        menu_dialog_rows[1].columns = 0;
        menu_dialog_rows[1].strings = NULL;
        return 1;
    }
    if (mode == 2)
    {
        hints(0, 4);
        menu_row_counts[MENU_LIST_DIALOG] = 2;
        menu_dialog_rows[1].columns = mode;
        menu_dialog_rows[1].strings = menu_dialog_choices;
        return 2;
    }
    return 2;
}

static uint32 menu_row_toggle_highlight(const MENU_ROW *row, uint32 first_selected, uint32 focused)
{
    uint16 marker;
    FUNCTION_MARKER(0x8013F298, "FULL.MENU.OVL");
    if (focused != 0)
    {
        if (first_selected != 0)
        {
            TextSetStringIntensity(row->markers[1], 140, 240, 140);
            TextSetStringIntensity(row->markers[2], 160, 90, 90);
            marker = row->markers[1];
        }
        else
        {
            TextSetStringIntensity(row->markers[1], 90, 160, 90);
            TextSetStringIntensity(row->markers[2], 240, 140, 140);
            marker = row->markers[2];
        }
        return highlight(text_bounds(marker, 0));
    }
    if (first_selected != 0)
    {
        TextSetStringIntensity(row->markers[1], 90, 160, 90);
        return TextSetStringIntensity(row->markers[2], 100, 60, 60);
    }
    TextSetStringIntensity(row->markers[1], 60, 100, 60);
    return TextSetStringIntensity(row->markers[2], 160, 90, 90);
}

static uint32 menu_volume_build(MENU_VOLUME_SLIDER *slider, uint32 y, sint32 w, uint32 offset)
{
    uint32 idx, y_bits, left, end_x;
    sint32 half_w;
    uint8 code;
    FUNCTION_MARKER(0x8013F3C4, "FULL.MENU.OVL");
    half_w = w / 2;
    y_bits = (y - 5) << 16;
    left = 0 - (uint32)half_w - 57 & 0xFFFF;
    for (idx = 0; idx < 2; ++idx)
    {
        RENDER_PRIMITIVE *line = slider->lines + idx;
        end_x = offset - half_w - 57 & 0xFFFF;
        EGSDisplayBuildLineF(line, 0x00C8826E, (idx == 0 ? left : ((uint32)half_w - 57 & 0xFFFF)) | y_bits, end_x | y_bits);
        code = line->packet.line_f.rgbc.code;
        line->depth = 5;
        line->packet.line_f.rgbc.code = code | 2;
        EGSDisplayAddPoly(views.interface_view, line);
    }
    y_bits = (y - 5) << 16;
    for (idx = 0; idx < 2; ++idx)
    {
        RENDER_PRIMITIVE *quad = slider->quads + idx;
        EGSDisplayBuildPoly4F(quad, 0x00C8826E, 0, 0, 0, 0);
        code = quad->packet.f4.rgbc.code;
        quad->depth = idx + 3;
        quad->packet.f4.rgbc.code = code | 2;
        EGSDisplayAddPoly(views.interface_view, quad);
        InterfacePlaceQuad(quad, end_x | y_bits, 2 * idx + 3, idx + 1);
    }
    return 0;
}

static uint32 menu_volume_highlight(MENU_VOLUME_SLIDER *slider, uint32 selected)
{
    uint32 rgb;
    uint8 code, quad0_code;
    FUNCTION_MARKER(0x8013F558, "FULL.MENU.OVL");
    rgb = selected != 0 ? 0x00F0B4B4 : 0x00C8826E;
    slider->lines[0].packet.line_f.rgbc.rgbc = rgb | 0x40000000;
    code = slider->lines[0].packet.line_f.rgbc.code;
    code = selected == 0 ? code | 2 : code & 0xFD;
    slider->lines[0].packet.line_f.rgbc.code = code;
    slider->lines[1].packet.line_f.rgbc.rgbc = rgb | 0x40000000;
    code = slider->lines[1].packet.line_f.rgbc.code;
    slider->lines[1].packet.line_f.rgbc.code = code | 2;
    quad0_code = slider->quads[0].packet.f4.rgbc.code;
    slider->quads[1].packet.f4.rgbc.rgbc = rgb | 0x28000000;
    slider->quads[0].packet.f4.rgbc.code = quad0_code | 2;
    code = slider->quads[1].packet.f4.rgbc.code;
    code = selected == 0 ? code | 2 : code & 0xFD;
    slider->quads[1].packet.f4.rgbc.code = code;
    return code;
}

static uint32 menu_volume_set_value(MENU_VOLUME_SLIDER *slider, uint32 offset)
{
    uint32 x, xy;
    FUNCTION_MARKER(0x8013F5FC, "FULL.MENU.OVL");
    x = slider->lines[0].packet.line_f.p[0].x;
    x += offset;
    xy = x & 0xFFFF | (uint32)slider->lines[0].packet.line_f.p[0].y << 16;
    slider->lines[0].packet.line_f.p[1].x = x;
    slider->lines[1].packet.line_f.p[1].x = x;
    InterfacePlaceQuad(slider->quads, xy, 3, 1);
    return InterfacePlaceQuad(slider->quads + 1, xy, 5, 2);
}

static uint32 menu_volume_remove(MENU_VOLUME_SLIDER *slider)
{
    FUNCTION_MARKER(0x8013F670, "FULL.MENU.OVL");
    if (slider->lines[0].node)
        EGSDisplayDeletePoly(views.interface_view, slider->lines);
    if (slider->lines[1].node)
        EGSDisplayDeletePoly(views.interface_view, slider->lines + 1);
    if (slider->quads[0].node)
        EGSDisplayDeletePoly(views.interface_view, slider->quads);
    if (slider->quads[1].node)
        return EGSDisplayDeletePoly(views.interface_view, slider->quads + 1);
    return 0;
}

static uint32 confirm_selection(void)
{
    FUNCTION_MARKER(0x8013F714, "FULL.MENU.OVL");
    return confirm(menu_position.selection);
}

static uint32 confirm(uint32 selection)
{
    FUNCTION_MARKER(0x8013F71C, "FULL.MENU.OVL");
    if (selection - 1 < 2)
        return 1;
    if (!selection && !menu_thumbnails[0].image.w)
        return 0;
    return push(menu_root_destinations[selection]);
}

static uint32 advance(void)
{
    FUNCTION_MARKER(0x8013F778, "FULL.MENU.OVL");
    return menu_briefing_selection_changed(menu_position.selection + 1);
}

static uint32 cheat(void)
{
    uint32 sel;
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *player;
    uint32 id;
    LEVEL_OBJECT_TABLE objects;
    FUNCTION_MARKER(0x8013F7A0, "FULL.MENU.OVL");
    sel = menu_position.selection;
    if (sel >= 13)
        return 0;
    switch (sel)
    {
        case 0:
            menu_row_counts[MENU_LIST_LEVELS] = 20;
            return push(2);
        case 1:
        case 2:
            LevelZoom(sel - 1);
            return dismiss();
        case 3:
            objectives = mission_objectives_active;
            level_mission.failure_pending = 0;
            objectives->objectives_new = 255;
            objectives->objectives_active = 255;
            objectives->objectives_completed = 255;
            objectives->objectives_failed = 0;
            objectives->conditions_active = 255;
            objectives->conditions_failed = 0;
            return dismiss();
        case 5:
            return dismiss();
        case 6:
            id = player_actor_index;
            objects = level_object_table();
            player = level_object_from(objects, id)->actor;
            player->parameters->health = 150;
            player->parameters->capacity = 600;
            if (player->character_animation->mode.kind == 6)
                CASReset(player->identity);
            return dismiss();
        case 8:
            WeaponUnlimitedAmmo();
            return dismiss();
        case 12:
            dismiss();
            return LevelDoEOL(1);
        default:
            return 0x8013F8DC;
    }
}

static uint32 warp(void)
{
    uint32 weapon;
    FUNCTION_MARKER(0x8013F8EC, "FULL.MENU.OVL");
    dismiss();
    SysChangeLevel(menu_position.selection);
    InterfaceSetMode(0);
    for (weapon = 0; weapon < 26; ++weapon)
    {
        WeaponRemove(weapon);
    }
    return PlayerReinit();
}

static void menu_option_activate(void)
{
    static const MENU_ACTION restart_action = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = restart};
    static const MENU_ACTION checkpoint_action = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = stop};
    static const MENU_ACTION quit_action = {.kind = MENU_ACTION_UNSIGNED, .invoke.unsigned_function = quit};
    FUNCTION_MARKER(0x8013F948, "FULL.MENU.OVL");
    if (menu_position.selection >= 11)
        return;
    switch ((menu_position.selection))
    {
        case 0:
            menu_dialog_show(menu_dialog_notices[MENU_NOTICE_RESTART], 2, 0, &restart_action);
            return;
        case 1:
            menu_dialog_show(menu_dialog_notices[MENU_NOTICE_CHECKPOINT], 2, 0, &checkpoint_action);
            return;
        case 2:
            menu_row_counts[MENU_LIST_LEVELS] = (uint8)(SaveGetHighestLevel() + 1);
            push(2);
            return;
        case 3:
            menu_dialog_show(menu_dialog_notices[MENU_NOTICE_QUIT], 2, 0, &quit_action);
            return;
        case 8:
            push(8);
            return;
        case 9:
            push(12);
            reshape(0, 0, 0, 0);
            return;
        case 10:
            push(4);
            return;
        default:
            return;
    }
}

static uint32 eligible(void)
{
    CHARACTER_ANIMATION *anim;
    FUNCTION_MARKER(0x8013FA58, "FULL.MENU.OVL");
    anim = player_actor->character_animation;
    if ((uint32)anim->mode.kind - 1 >= 2 || (uint32)anim->mode.kind == 8 || (anim->flags[0] & 0x3800) != 0)
        return 0;
    return (anim->flags[1] & 0x80) == 0;
}

static void equip(void)
{
    FUNCTION_MARKER(0x8013FAC0, "FULL.MENU.OVL");
    menu_weapon_select(menu_history.depth);
}

static void menu_weapon_select(uint32 depth)
{
    uint32 rank;
    SPRITE *spr;
    sint32 weapon = 1;
    FUNCTION_MARKER(0x8013FAC8, "FULL.MENU.OVL");
    rank = menu_history.entries[depth].selection;
    if (!(uint8)eligible())
    {
        menu_dialog_show(menu_dialog_notices[MENU_NOTICE_WEAPON_UNAVAILABLE], 0, 0, 0);
        return;
    }
    menu_require_row_index(rank, MENU_WEAPON_ROWS);
    spr = menu_thumbnails + rank;
    if (spr->node)
        EGSDisplayDeleteSprite(views.interface_view, spr);
    while (rank)
    {
        weapon = WeaponGetNextID(weapon);
        --rank;
    }
    dismiss();
    WeaponSelect(player_actor, weapon, 0);
}

static uint32 menu_weapon_description_show(void)
{
    static const MENU_ACTION weapon_action = {.kind = MENU_ACTION_VOID, .invoke.void_function = equip};
    uint32 weapon, row;
    const char *text;
    FUNCTION_MARKER(0x8013FBB8, "FULL.MENU.OVL");
    for (weapon = 0; weapon < MENU_WEAPON_KINDS; ++weapon)
    {
        if (!menu_weapon_descriptions[weapon])
            StreamSynchronous();
    }
    row = menu_position.selection;
    menu_require_row_index(row, MENU_WEAPON_ROWS);
    text = menu_weapon_descriptions[menu_weapon_rows[row].weapon];
    menu_dialog_show(text, 1, 0, &weapon_action);
    if ((uint8)eligible())
        return hints(3, 4);
    return hints(4, 9);
}

static void accept(void)
{
    uint32 choice;
    const MENU_ACTION *action;
    FUNCTION_MARKER(0x8013FCB4, "FULL.MENU.OVL");
    choice = menu_position.selection;
    pop();
    if (menu_control.dialog_mode < 2)
    {
        action = menu_dialog_action;
        if (!action)
            return;
        menu_action_invoke(action);
        return;
    }
    if (menu_control.dialog_mode == 2 && choice)
        menu_action_invoke(menu_dialog_action);
}

static void brightness(void)
{
    FUNCTION_MARKER(0x8013FD44, "FULL.MENU.OVL");
    screen_fade.brightness_colour = menu_position.selection << 24;
    {
        pop();
        return;
    }
}

static void position(void)
{
    uint16 y;
    FUNCTION_MARKER(0x8013FD78, "FULL.MENU.OVL");
    y = display_calibration.y;
    menu_position.saved_screen.x = (sint16)(uint16)((uint16)display_calibration.x);
    menu_position.saved_screen.y = (sint16)(uint16)y;
    {
        pop();
        return;
    }
}

static void menu_rows_rebuild(sint32 idx)
{
    const MENU_ROW *row;
    uint32 first_row;
    FUNCTION_MARKER(0x8013FDB8, "FULL.MENU.OVL");
    if (idx >= 0)
    {
        menu_require_row_index(idx, menu_active_list->capacity);
        row = menu_active_list->rows + idx;
        do
        {
            if (row->markers[0] != 0xFFFF)
                break;
            --idx;
            if (idx >= 0)
                --row;
        } while (idx >= 0);
    }
    first_row = (uint32)idx + 1;
    if (idx >= 0)
    {
        do
        {
            row = menu_active_list->rows + idx;
            --idx;
            row->markers[0] = 0xFFFF;
        } while (idx >= 0);
    }
    TextRemoveWindowNow(menu_presentation.body_window);
    TextRemoveWindowNow(menu_presentation.detail_window);
    {
        menu_rows_render(first_row);
        return;
    }
}

static void menu_selection_change(sint32 sel)
{
    const MENU_SELECTION_CALLBACK *selector;
    const MENU_ROW *row;
    uint32 tick, deadline;
    sint32 prev;
    uint16 marker;
    FUNCTION_MARKER(0x8013FE80, "FULL.MENU.OVL");
    SysPlaySong(5, 2, 0, 0);
    selector = menu_selection_callbacks + menu_control.list;
    if (selector == menu_selection_callbacks + MENU_LIST_LEVELS)
        hints(0, 4);
    if (game_update_clock >= menu_control.refresh_due)
    {
        prev = menu_position.signed_selection;
        if (prev >= 0 && prev < menu_row_counts[menu_control.list])
        {
            menu_require_row_index(prev, menu_active_list->capacity);
            row = menu_active_list->rows + prev;
            marker = row->markers[0];
            if (marker != 0xFFFF)
                TextSetStringIntensity(marker, 110, 130, 200);
        }
    }
    if (sel == 127)
        return;
    if (sel < 0)
        sel = menu_row_counts[menu_control.list] - 1;
    else if (sel >= menu_row_counts[menu_control.list])
        sel = 0;
    tick = game_update_clock;
    deadline = menu_control.refresh_due;
    menu_position.selection = sel;
    if (tick < deadline)
        return;
    menu_require_row_index(sel, menu_active_list->capacity);
    row = menu_active_list->rows + sel;
    marker = row->markers[0];
    if (marker == 0xFFFF)
    {
        menu_rows_rebuild(sel);
        return;
    }
    highlight(text_bounds(marker, 0));
    marker = row->markers[0];
    {
        TextSetStringIntensity(marker, 180, 180, 240);
        return;
    }
}

static uint32 menu_main_select(uint32 requested)
{
    uint32 sel, prev, cur, idx, hint0, hint1;
    MENU_CLEANUP_CALLBACK cleanup;
    RENDER_PRIMITIVE *lines;
    uint8 window;
    FUNCTION_MARKER(0x80140058, "FULL.MENU.OVL");
    SysPlaySong(5, 2, 0, 0);
    sel = requested;
    if ((sint32)sel < 0)
        sel = 5;
    else if (sel >= 6)
        sel = 0;
    hint0 = 0;
    hint1 = 6;
    if (sel - 1 < 2 || sel == 0 && menu_thumbnails[0].image.w == 0)
    {
        hint0 = 6;
        hint1 = 9;
    }
    else if (sel == 3)
    {
        hint0 = 1;
        if ((sint32)mission_briefing_active->paragraph_count < 2)
        {
            hint0 = 6;
            hint1 = 9;
        }
    }
    hints(hint0, hint1);
    prev = menu_position.selection;
    if (sel != prev)
    {
        cleanup = menu_cleanup_callbacks[menu_root_destinations[prev]];
        if (cleanup != NULL)
            (void)cleanup();
        TextSetStringIntensity(menu_main_rows[menu_position.selection].markers[0], 110, 130, 200);
        prev = menu_position.selection;
        lines = menu_frame.lines;
        for (idx = 0; idx < 4; ++idx)
        {
            lines[4 * prev + MENU_FRAME_FIRST_CORNER + idx].packet.line_f.rgbc.rgbc = 0x40C8826E;
        }
        window = menu_presentation.body_window;
        menu_position.selection = sel;
        TextRemoveWindow(window);
        TextRemoveWindow(menu_presentation.detail_window);
        menu_control.refresh_due = game_update_clock + 10;
    }
    TextSetStringIntensity(menu_main_rows[menu_position.selection].markers[0], 180, 180, 240);
    cur = menu_position.selection;
    lines = menu_frame.lines;
    for (idx = 0; idx < 4; ++idx)
    {
        lines[4 * cur + MENU_FRAME_FIRST_CORNER + idx].packet.line_f.rgbc.rgbc = 0x40F0B4B4;
    }
    return reshape(60, menu_position.selection << 4 | 12, 100, 11);
}

static void columns(uint32 sel)
{
    uint32 prev, list;
    FUNCTION_MARKER(0x801402CC, "FULL.MENU.OVL");
    prev = menu_position.selection;
    list = menu_control.list;
    {
        menu_columns_select(sel, prev, list);
        return;
    }
}

static void menu_columns_select(uint32 requested, uint32 prev, uint32 list)
{
    uint32 sel = requested, step = requested - prev;
    const MENU_ROW *row;
    uint16 *markers;
    uint32 cur, count, col_count;
    const uint8 *row_count;
    uint16 marker;
    FUNCTION_MARKER(0x801402DC, "FULL.MENU.OVL");
    if (list)
    {
        SysPlaySong(5, 2, 0, 0);
        hints(4, 9);
    }
    if (step)
    {
        list = menu_control.list;
        cur = menu_position.selection;
        if ((sint32)cur >= 0 && cur < (uint32)menu_row_counts[list])
        {
            menu_require_row_index(cur, menu_active_list->capacity);
            row = menu_active_list->rows + cur;
            markers = row->markers;
            marker = markers[0];
            if (marker != 65535)
            {
                TextSetStringIntensity(marker, 110, 130, 200);
                markers = row->markers;
            }
            marker = markers[1];
            if (marker != 65535)
                TextSetStringIntensity(marker, 110, 130, 200);
        }
    }
    else
        step = 1;
    if (sel == 127)
        return;
    list = menu_control.list;
    count = menu_row_counts[list];
    if ((sint32)sel < 0)
        sel = count - 1;
    else if ((sint32)sel >= (sint32)count)
        sel = 0;
    menu_require_row_index(sel, MENU_DYNAMIC_ROWS);
    if (menu_dynamic_rows[sel].columns == 1)
    {
        row_count = menu_row_counts + menu_control.list;
        sel += step;
        for (;;)
        {
            if ((sint32)sel <= 0)
                sel = (uint32)*row_count - 1u;
            else if ((sint32)sel >= (sint32)*row_count)
                sel = 0;
            menu_require_row_index(sel, MENU_DYNAMIC_ROWS);
            col_count = menu_dynamic_rows[sel].columns;
            sel += step;
            if (col_count != 1)
            {
                sel -= step;
                break;
            }
        }
    }
    menu_require_row_index(sel, menu_active_list->capacity);
    row = menu_active_list->rows + sel;
    markers = row->markers;
    menu_position.selection = sel;
    if (markers[0] == 65535)
    {
        menu_rows_rebuild((sint32)sel);
        return;
    }
    if (markers[1] == 65535)
        EGSDebugAssert(1, NULL, diagnostic_file_menu, 2059);
    marker = row->markers[1];
    highlight(text_bounds(marker, 0));
    TextSetStringIntensity(row->markers[0], 180, 180, 240);
    {
        TextSetStringIntensity(row->markers[1], 180, 180, 240);
        return;
    }
}

static uint32 menu_briefing_selection_changed(uint32 sel)
{
    FUNCTION_MARKER(0x8014057C, "FULL.MENU.OVL");
    return menu_briefing_select((sint32)sel, mission_briefing_active);
}

static uint32 menu_briefing_select(sint32 sel, const MISSION_BRIEFING *briefing)
{
    const MISSION_BRIEFING *cur_briefing;
    uint16 *markers;
    uint32 hint0, hint1;
    FUNCTION_MARKER(0x80140584, "FULL.MENU.OVL");
    if (sel >= (sint32)(briefing->paragraph_count - 1) || menu_control.refresh_due >= game_update_clock)
        return 0;
    if (sel < 0)
    {
        sel = -1;
        pop();
    }
    else
        menu_position.selection = sel;
    markers = menu_dynamic_rows[((uint32)menu_row_counts[MENU_LIST_BRIEFING] - 1)].markers;
    TextRemoveString(*markers);
    cur_briefing = mission_briefing_active;
    menu_row_counts[MENU_LIST_BRIEFING] = 1;
    if (sel + 2u == cur_briefing->paragraph_count)
    {
        hint0 = 4;
        hint1 = 9;
    }
    else
    {
        hint0 = 1;
        hint1 = sel > 0 ? 4 : 6;
    }
    hints(hint0, hint1);
    cur_briefing = mission_briefing_active;
    menu_control.refresh_due = game_update_clock + 10;
    menu_dynamic_rows[0].strings = cur_briefing->paragraphs + (sel + 1u);
    return SysPlaySong(5, 2, 0, 0);
}

static uint32 choose(sint32 sel)
{
    FUNCTION_MARKER(0x801406CC, "FULL.MENU.OVL");
    return menu_dialog_select(sel, menu_control.dialog_mode);
}

static uint32 menu_dialog_select(sint32 sel, uint32 mode)
{
    uint16 *markers;
    uint16 marker;
    FUNCTION_MARKER(0x801406D4, "FULL.MENU.OVL");
    if (mode < 2)
        return reshape(0, 0, 0, 0);
    SysPlaySong(5, 2, 0, 0);
    markers = menu_dialog_rows[1].markers;
    if (sel >= menu_dialog_rows[1].columns)
        sel = 0;
    else if (sel < 0)
        sel = menu_dialog_rows[1].columns - 1u;
    TextSetStringIntensity(markers[menu_position.selection], 110, 130, 200);
    marker = markers[sel];
    menu_position.selection = sel;
    TextSetStringIntensity(marker, 180, 180, 240);
    marker = markers[menu_position.selection];
    return highlight(text_bounds(marker, 0));
}

static void recon_select(uint32 sel)
{
    FUNCTION_MARKER(0x801407D8, "FULL.MENU.OVL");
    {
        recon_apply(sel, ((sint16)menu_presentation.artwork_ready));
        return;
    }
}

static void recon_apply(uint32 sel, sint32 ready)
{
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 prev, cur, region, objective;
    const MENU_RECON_POINT *point;
    const char *notice;
    uint32 count, row, xy;
    RENDER_PRIMITIVE *pair;
    SPRITE *spr;
    LIST_NODE *node;
    uint16 marker;
    sint32 y;
    FUNCTION_MARKER(0x801407E0, "FULL.MENU.OVL");
    if (!ready)
    {
        StreamSynchronous();
        return;
    }
    if (!menu_row_counts[MENU_LIST_RECON])
        return;
    prev = menu_position.selection;
    if (sel == 127)
    {
        recon_select(0);
        columns(127);
        pair = menu_recon_player;
        pair->packet.f4.rgbc.rgbc = 0x285CFFFF;
        return;
    }
    columns(sel);
    point = menu_recon_descriptor(menu_position.selection);
    region = point ? point->region : 255;
    if (region != 255)
    {
        cur = menu_position.selection;
        if (!cur)
            goto activate_map;
        objectives = mission_objectives_active;
        if (!objectives)
            goto unknown_map;
        if (objectives->objectives_new & 1u << (menu_dynamic_rows[cur].objective & 31))
            goto activate_map;
    }
    else
        objectives = mission_objectives_active;
    if (!objectives)
        goto unknown_map;
    objective = menu_dynamic_rows[prev].objective;
    region = 255;
    if (objectives->objectives_new & 1u << (objective & 31))
    {
        if (prev)
            point = menu_recon_objective((sint16)level_metadata.selected_level, objective);
        else
            point = &menu_recon_player_point;
        region = point ? point->region : 255;
    }
    goto update_notice;
unknown_map:
    region = 255;
update_notice:
    marker = menu_presentation.notice;
    if (marker == 65535)
    {
        if (!menu_position.selection)
        {
            notice = menu_no_recon_text;
            y = -17;
        }
        else
        {
            notice = menu_unknown_location_text;
            y = -13;
        }
        menu_presentation.notice = TextAddPersistentString(notice, (TEXT_GLYPH_BUFFER){menu_body_glyphs + 321, 29}, -57, y);
        marker = menu_presentation.notice;
        if (marker != 65535)
        {
            TextSetStringSpeed(marker, 8192);
            TextSetStringJustification(menu_presentation.notice, 0);
            TextSetStringIntensity(menu_presentation.notice, 240, 180, 180);
        }
    }
    else
    {
        if (prev && menu_position.selection)
            goto region_ready;
        cur = menu_position.selection;
        notice = cur ? menu_unknown_location_text : menu_no_recon_text;
        menu_presentation.notice = TextReplaceString(marker, notice);
    }
    goto region_ready;
activate_map:
    clear();
    menu_require_row_index(region, MENU_WEAPON_ROWS);
    node = EGSListAdd(&views.interface_view->sprites, (menu_thumbnails + region));
    spr = menu_thumbnails + region;
    spr->node = node;
    marker = menu_presentation.notice;
    if (marker != 65535)
    {
        TextRemoveString(marker);
        menu_presentation.notice = 65535;
    }
region_ready:
    if (region == 255)
        return;
    if (!menu_row_counts[MENU_LIST_RECON])
        return;
    row = 0;
    do
    {
        if (menu_dynamic_rows[row].columns > 0)
        {
            point = menu_recon_descriptor(row);
            if (point && point->region == region)
            {
                xy = point->x - 57 & 65535 | (uint32)(point->y - 5) << 16;
                if (row)
                {
                    objectives = mission_objectives_active;
                    if (objectives)
                    {
                        if (objectives->objectives_new & 1u << (menu_dynamic_rows[row].objective & 31))
                        {
                            cur = menu_position.selection;
                            pair = menu_recon_pair(row);
                            if (cur == row)
                                pair->depth = 0;
                            else
                            {
                                pair->packet.f4.rgbc.rgbc = 0x28C08000;
                                pair->depth = 1;
                            }
                            InterfacePlaceQuad(menu_recon_pair(row), (sint32)xy, 1, 1);
                            InterfacePlaceQuad(menu_recon_pair(row) + 1, (sint32)xy, 2, 2);
                            goto next_row;
                        }
                    }
                }
                pair = menu_recon_player;
                if (!pair->node)
                {
                    EGSDisplayAddPoly(views.interface_view, pair);
                    pair = menu_recon_player;
                    EGSDisplayAddPoly(views.interface_view, pair + 1);
                }
            }
        }
    next_row:
        count = menu_row_counts[MENU_LIST_RECON];
        ++row;
    } while (row < count);
    return;
}

static uint32 menu_brightness_select(uint32 level)
{
    uint32 y_bits, xy;
    RENDER_PRIMITIVE *line;
    FUNCTION_MARKER(0x80140DB4, "FULL.MENU.OVL");
    line = &menu_resources.brightness.line;
    if (level >= 31)
        return 0;
    SysPlaySong(5, 2, 0, 0);
    y_bits = (5 * level - 85) << 16;
    xy = y_bits | 31;
    menu_position.selection = level;
    line->packet.line_f.p[0].xy = y_bits | 0xFF6F;
    line->packet.line_f.p[1].xy = xy;
    return xy;
}

static void noop(void)
{
    FUNCTION_MARKER(0x80140E2C, "FULL.MENU.OVL");
}

static uint32 inspect(sint32 requested)
{
    uint32 row, rank, weapon, flags, multiplier;
    VIEW *view;
    SPRITE *spr;
    uint8 capacity, window;
    uint16 markers[2];
    FUNCTION_MARKER(0x80140E34, "FULL.MENU.OVL");
    row = menu_position.selection;
    menu_require_row_index(row, MENU_WEAPON_ROWS);
    spr = menu_thumbnails + row;
    if (spr->node)
        EGSDisplayDeleteSprite(views.interface_view, spr);
    TextRemoveWindowNow(menu_presentation.detail_window);
    menu_selection_change(requested);
    hints(0, 4);
    if (requested == 127)
        return 0xFFFFFFFF;
    rank = menu_position.selection;
    weapon = 1;
    while (rank)
    {
        weapon = WeaponGetNextID((sint32)weapon);
        --rank;
    }
    row = menu_position.selection;
    view = views.interface_view;
    menu_require_row_index(row, MENU_WEAPON_ROWS);
    EGSDisplayAddSprite(view, (menu_thumbnails + row));
    if (weapon != 24)
    {
        flags = weapon_profile((32 * weapon) >> 5)->flags;
        capacity = weapon_profile((32 * weapon) >> 5)->capacity;
        multiplier = (flags & 7) + 1;
        if (!(capacity * multiplier))
            return multiplier;
    }
    if (weapon == 14)
        return 14;
    window = menu_presentation.detail_window;
    TextAddStringMulti(window, 2, menu_ammo_strings, 0xFFFFFFFF, (TEXT_GLYPH_BUFFER){menu_body_glyphs + 335, 15}, markers);
    /* authorized sf-menu-ammo-invalid-window-output repair */
    if (window >= 7)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: MENU ammo text window %u produced no handles\n", (unsigned)window));
        abort();
    }
    return WeaponMakeRoundsString(markers[1], (sint32)weapon);
}

static uint32 menu_volume_remove_all(void)
{
    uint32 channel;
    FUNCTION_MARKER(0x80140FC4, "FULL.MENU.OVL");
    for (channel = 0; channel < 3; ++channel)
    {
        menu_volume_remove(menu_resources.volume + channel);
    }
    return 0;
}

static uint32 clear(void)
{
    FUNCTION_MARKER(0x80141014, "FULL.MENU.OVL");
    return purge(((sint16)menu_presentation.artwork_ready));
}

static uint32 purge(sint32 ready)
{
    uint32 idx;
    RENDER_PRIMITIVE *pair;
    SPRITE *spr;
    uint16 marker;
    FUNCTION_MARKER(0x8014101C, "FULL.MENU.OVL");
    if (!ready)
    {
        menu_presentation.artwork_kind = (uint16)65535;
        StreamSynchronous();
        if (((sint16)menu_presentation.artwork_ready))
            menu_presentation.artwork_kind = (uint16)7;
    }
    /* authorized sf-menu-thumbnail-capacity-lifecycle repair */
    for (idx = 0; idx < MENU_WEAPON_ROWS; ++idx)
    {
        spr = menu_thumbnails + idx;
        if (spr->node)
            EGSDisplayDeleteSprite(views.interface_view, spr);
    }
    pair = menu_recon_player;
    if (pair->node)
    {
        EGSDisplayDeletePoly(views.interface_view, pair);
        pair = menu_recon_player;
        EGSDisplayDeletePoly(views.interface_view, pair + 1);
    }
    for (idx = 0; idx < MENU_RECON_POINTS; ++idx)
    {
        pair = menu_recon_points[idx];
        if (pair->node)
        {
            EGSDisplayDeletePoly(views.interface_view, pair);
            pair = menu_recon_points[idx];
            EGSDisplayDeletePoly(views.interface_view, pair + 1);
        }
    }
    marker = menu_presentation.notice;
    if (marker != 65535)
    {
        TextRemoveString(marker);
        menu_presentation.notice = 65535;
    }
    return 65535;
}

static uint32 menu_brightness_close(void)
{
    uint32 brightness, rgb;
    RENDER_PRIMITIVE *line;
    RENDER_PRIMITIVE *quad;
    FUNCTION_MARKER(0x8014118C, "FULL.MENU.OVL");
    line = &menu_resources.brightness.line;
    quad = &menu_resources.brightness.quad;
    EGSDisplayDeletePoly(views.interface_view, line);
    EGSDisplayDeletePoly(views.interface_view, quad);
    brightness = (sint8)(screen_fade.brightness_colour >> 24);
    rgb = (brightness << 16) + (brightness << 8) + brightness;
    screen_fade.brightness_colour = rgb;
    return rgb;
}

static uint32 restore(void)
{
    uint32 idx, cur_x, saved_x, saved_y, center_x, center_y;
    uint32 dx, dy, next_y;
    RENDER_PRIMITIVE *quad;
    uint16 flags;
    FUNCTION_MARKER(0x801411F8, "FULL.MENU.OVL");
    InterfaceSetMode(4);
    quad = &menu_selection_quad;
    EGSDisplayDeletePoly(views.interface_view, quad);
    for (idx = 0; idx < 6; ++idx)
    {
        TextSetStringIntensity(menu_main_handles[idx], 110, 130, 200);
    }
    cur_x = ((uint16)display_calibration.x);
    saved_x = ((uint16)menu_position.saved_screen.x);
    center_x = ((uint16)gs_projection_center()[0]);
    saved_y = ((uint16)menu_position.saved_screen.y);
    dx = cur_x - saved_x;
    dy = ((uint16)display_calibration.y) - saved_y;
    gs_projection_center()[0] = (sint16)(uint16)(center_x - dx);
    center_y = ((uint16)gs_projection_center()[1]);
    flags = view_at(0)->flags;
    next_y = center_y - dy;
    gs_projection_center()[1] = (sint16)(uint16)next_y;
    display_calibration.x = (sint16)(uint16)saved_x;
    display_calibration.y = (sint16)(uint16)saved_y;
    view_at(0)->flags = (uint16)(flags & 0xFFFE);
    return next_y;
}

static uint32 artwork(void)
{
    sint32 ready;
    FUNCTION_MARKER(0x801412E4, "FULL.MENU.OVL");
    ready = ((sint16)menu_presentation.artwork_ready);
    if (ready != 0)
        return ready;
    menu_presentation.artwork_kind = (uint16)0xFFFF;
    StreamSynchronous();
    if (((sint16)menu_presentation.artwork_ready) != 0)
        menu_presentation.artwork_kind = (uint16)6;
    return 6;
}

static uint32 debug_flags(void)
{
    uint32 flags;
    FUNCTION_MARKER(0x80141338, "FULL.MENU.OVL");
    flags = NPCDebugGetNoDamageFlag() != 0 ? 16 : 0;
    if (npc_debug_options.all_on_radar != 0)
        flags |= 0x400;
    if (game_debug_options.display_disabled == 0)
        flags |= 0x80;
    if (game_debug_options.polygon_colours != 0)
        flags |= 0x200;
    if (npc_debug_options.invisible != 0)
        flags |= 0x800;
    return flags;
}

static uint32 menu_debug_select(sint32 sel)
{
    const MENU_ROW *row;
    uint32 flags, cur, bit;
    FUNCTION_MARKER(0x801413BC, "FULL.MENU.OVL");
    flags = debug_flags();
    cur = menu_position.selection;
    menu_require_row_index(cur, 13);
    row = menu_debug_rows + cur;
    if (row->columns == 3)
    {
        bit = 1u << (cur & 31);
        menu_row_toggle_highlight(row, (flags & bit) == bit, 0);
    }
    menu_selection_change(sel);
    hints(0, 4);
    cur = menu_position.selection;
    menu_require_row_index(cur, 13);
    row = menu_debug_rows + cur;
    if (row->columns == 3)
    {
        bit = 1u << (cur & 31);
        return menu_row_toggle_highlight(row, (flags & bit) == bit, 1);
    }
    return 1;
}

static uint32 debug_enable(void)
{
    FUNCTION_MARKER(0x801414A0, "FULL.MENU.OVL");
    return menu_debug_enable(menu_position.selection);
}

static uint32 menu_debug_enable(uint32 sel)
{
    const MENU_ROW *row;
    FUNCTION_MARKER(0x801414A8, "FULL.MENU.OVL");
    menu_require_row_index(sel, 13);
    row = menu_debug_rows + sel;
    if (row->columns != 3)
        return 0;
    menu_row_toggle_highlight(row, 1, 1);
    SysPlaySong(5, 2, 0, 0);
    switch (menu_position.selection)
    {
        case 4:
            NPCSetShooting(0);
            break;
        case 7:
            game_debug_options.display_disabled = 0;
            break;
        case 9:
            game_debug_options.polygon_colours = 1;
            break;
        case 10:
            NPCPutAllOnRadar(1);
            break;
        case 11:
            npc_debug_options.invisible = 1;
            break;
        default:
            break;
    }
    return 1;
}

static uint32 debug_disable(void)
{
    FUNCTION_MARKER(0x80141590, "FULL.MENU.OVL");
    return menu_debug_disable(menu_position.selection);
}

static uint32 menu_debug_disable(uint32 sel)
{
    const MENU_ROW *row;
    FUNCTION_MARKER(0x80141598, "FULL.MENU.OVL");
    menu_require_row_index(sel, 13);
    row = menu_debug_rows + sel;
    if (row->columns != 3)
        return 0;
    menu_row_toggle_highlight(row, 0, 1);
    SysPlaySong(5, 2, 0, 0);
    switch (menu_position.selection)
    {
        case 4:
            NPCSetShooting(1);
            break;
        case 7:
            game_debug_options.display_disabled = 1;
            break;
        case 9:
            game_debug_options.polygon_colours = 0;
            break;
        case 10:
            NPCPutAllOnRadar(0);
            break;
        case 11:
            npc_debug_options.invisible = 0;
            break;
        default:
            break;
    }
    return 1;
}

static uint32 menu_options_select(sint32 sel)
{
    sint32 cur;
    const MENU_ROW *row;
    FUNCTION_MARKER(0x8014167C, "FULL.MENU.OVL");
    cur = menu_position.signed_selection;
    menu_require_row_index(cur, 11);
    row = menu_options_rows + cur;
    if (cur >= 4)
    {
        if (cur < 7)
        {
            menu_volume_highlight(menu_resources.volume + ((uint32)cur - 4), 0);
            if ((uint8)GetGlobalExcite() < 10)
                SysSetMusicExciteLevel(10);
        }
        else if (cur == 7)
        {
            menu_row_toggle_highlight(row, (uint8)SysSoundGetStereoFlag(), 0);
        }
    }
    menu_selection_change(sel);
    if (sel == 127)
        return 127;
    if (menu_position.selection - 4 < 4)
        hints(4, 9);
    else
        hints(0, 4);
    cur = menu_position.signed_selection;
    menu_require_row_index(cur, 11);
    row = menu_options_rows + cur;
    if (cur >= 4 && cur < 7)
    {
        menu_volume_highlight(menu_resources.volume + ((uint32)cur - 4), 1);
        return sound_pause(0);
    }
    if (cur == 7)
    {
        menu_row_toggle_highlight(row, (uint8)SysSoundGetStereoFlag(), 1);
        return sound_pause(0);
    }
    return iMenuVolumeMusicStop();
}

static uint32 effects(void)
{
    VEC4 pos;
    uint32 flags;
    FUNCTION_MARKER(0x80141858, "FULL.MENU.OVL");
    sound_pause(0);
    if (game_update_clock >= menu_control.preview_due)
    {
        pos = player_actor->movement->translation.cur[0];
        SysPlaySong(1, 0, 0, &pos.xyz);
        flags = weapon_profile(1)->damage_flags;
        menu_control.preview_due = game_update_clock + (flags >> 26 & 31);
    }
    if (((uint8)SysSoundIsXAPlaying()))
        return SysStopXA();
    return 0;
}

static uint32 silence(void)
{
    uint8 playing;
    FUNCTION_MARKER(0x8014191C, "FULL.MENU.OVL");
    sound_pause(0);
    SysStopSong(1, 0);
    playing = SysSoundIsXAPlaying();
    if (playing != 0)
        return SysStopXA();
    return playing;
}

static uint32 voice(void)
{
    uint32 interval;
    uint8 playing;
    FUNCTION_MARKER(0x80141964, "FULL.MENU.OVL");
    sound_pause(0);
    if (game_update_clock < menu_control.preview_due)
        return 1;
    playing = SysSoundIsXAPlaying();
    if (playing != 0)
        return playing;
    SysStopSong(1, 0);
    SysPlayXA(166, 0, 0);
    interval = weapon_profile(1)->damage_flags >> 26 & 31;
    menu_control.preview_due = game_update_clock + interval;
    return interval;
}

static uint32 menu_volume_adjust_selected(uint32 delta)
{
    FUNCTION_MARKER(0x801419F4, "FULL.MENU.OVL");
    return menu_volume_adjust(delta, menu_position.selection);
}

static uint32 menu_volume_adjust(uint32 delta, uint32 sel)
{
    sint32 channel, volume;
    uint32 raw_volume;
    FUNCTION_MARKER(0x801419FC, "FULL.MENU.OVL");
    channel = sel - 4;
    raw_volume = SysSoundGetMasterVolume(channel) + delta;
    volume = (sint16)raw_volume;
    if (volume < 0)
        volume = 0;
    if (volume >= 128)
        volume = 127;
    SysSoundSetMasterVolume(channel, volume);
    return menu_volume_set_value((menu_resources.volume + channel), volume);
}

static uint32 menu_option_adjust(uint32 delta)
{
    const MENU_ROW *row;
    uint32 sel, stereo;
    FUNCTION_MARKER(0x80141A98, "FULL.MENU.OVL");
    sel = menu_position.selection;
    menu_require_row_index(sel, 11);
    row = menu_options_rows + sel;
    switch (sel)
    {
        case 4:
            menu_volume_adjust_selected(delta);
            effects();
            return 1;
        case 5:
            menu_volume_adjust_selected(delta);
            silence();
            return 1;
        case 6:
            menu_volume_adjust_selected(delta);
            voice();
            return 1;
        case 7:
            SysPlaySong(5, 2, 0, 0);
            stereo = delta >> 31;
            SysSoundSetStereoFlag(stereo);
            menu_row_toggle_highlight(row, stereo, 1);
            return 1;
        default:
            return 0;
    }
}

static void menu_controller_select(uint32 sel)
{
    const MENU_ROW *row;
    uint32 cur, rumble, inverted;
    FUNCTION_MARKER(0x80141B9C, "FULL.MENU.OVL");
    cur = menu_position.selection;
    menu_require_row_index(cur, 14);
    row = menu_pad_rows + cur;
    if (cur == 0)
    {
        rumble = EGSDeviceControllerVibrate(5, 0, 0) == 7;
        menu_row_toggle_highlight(row, rumble, 0);
    }
    else if (cur == 1)
    {
        inverted = JoystickGetFlightControls() & 255;
        menu_row_toggle_highlight(row, inverted, 0);
    }
    else
    {
        if (cur == 13)
            TextSetStringIntensity(row->markers[2], 110, 130, 200);
        TextSetStringIntensity(row->markers[1], 110, 130, 200);
    }
    if (sel == 12)
        sel = 24 - menu_position.selection;
    else if (modified() != 0)
    {
        if ((sint32)sel < 4)
            sel = 13;
        else if ((sint32)sel >= 14)
            sel = 4;
    }
    else if (sel == 3)
        sel = 6 - menu_position.selection;
    menu_selection_change(sel);
    hints((uint32)(menu_position.selection == 13 ? 0 : (sint32)menu_position.selection < 4 ? 4 : 7), 9);
    cur = menu_position.selection;
    menu_require_row_index(cur, 14);
    row = menu_pad_rows + cur;
    if (cur >= 14)
        return;
    switch (cur)
    {
        case 0:
            rumble = EGSDeviceControllerVibrate(5, 0, 0) == 7;
            menu_row_toggle_highlight(row, rumble, 1);
            return;
        case 1:
            inverted = JoystickGetFlightControls() & 255;
            menu_row_toggle_highlight(row, inverted, 1);
            return;
        case 3:
            return;
        case 13:
            TextSetStringIntensity(row->markers[0], 240, 140, 140);
            return;
        default:
            TextSetStringIntensity(row->markers[1], 180, 180, 240);
            return;
    }
}

static uint32 recognize(void)
{
    uint32 preset, button;
    FUNCTION_MARKER(0x80141DE0, "FULL.MENU.OVL");
    for (preset = 0; preset < MENU_CONTROLLER_PRESET_COUNT; ++preset)
    {
        for (button = 0; button < MENU_CONTROLLER_BINDING_COUNT; ++button)
        {
            if (menu_pad.bindings[button] != menu_pad_presets[preset][button])
                break;
        }
        if (button == MENU_CONTROLLER_BINDING_COUNT)
            break;
    }
    return preset;
}

static uint32 modified(void)
{
    uint32 button;
    FUNCTION_MARKER(0x80141E44, "FULL.MENU.OVL");
    for (button = 0; button < MENU_CONTROLLER_BINDING_COUNT; ++button)
    {
        if (menu_pad.bindings[button] != controller_bindings[button])
            return 1;
    }
    return 0;
}

static void remap(uint16 buttons)
{
    uint32 sel;
    FUNCTION_MARKER(0x80141E88, "FULL.MENU.OVL");
    sel = menu_position.selection;
    {
        menu_controller_edit(buttons, (sint32)sel);
        return;
    }
}

static void menu_controller_edit(uint16 buttons, sint32 sel)
{
    const MENU_ROW *row;
    uint16 *markers;
    const char *label;
    uint32 preset, button, action, target_action, other_button;
    uint32 text_code, choice, mapped_actions, missing_action;
    uint16 marker;
    FUNCTION_MARKER(0x80141E90, "FULL.MENU.OVL");
    menu_require_row_index(sel, 14);
    row = menu_pad_rows + sel;
    if (sel < 4 && buttons & 0x10)
    {
        pop();
        return;
    }
    if (menu_position.selection >= 14)
        return;
    switch ((menu_position.selection))
    {
        case 0u:
        case 1u:
            if (buttons & 0x2000)
            {
                if (!menu_position.selection)
                    EGSDeviceControllerVibrate(4, 0, 0);
                else
                    JoystickSetFlightControls(0);
                menu_row_toggle_highlight(row, 0, 1);
                SysPlaySong(5, 2, 0, 0);
            }
            else
            {
                if (buttons & 0x8000)
                {
                    if (!menu_position.selection)
                        EGSDeviceControllerVibrate(3, 0, 0);
                    else
                        JoystickSetFlightControls(1);
                    menu_row_toggle_highlight(row, 1, 1);
                    SysPlaySong(5, 2, 0, 0);
                }
            }
            menu_pad.choice = 0;
            return;
        case 2u:
            menu_pad.choice = 0;
            preset = recognize();
            if (buttons & 0x2000)
                ++preset;
            if (buttons & 0x8000)
                --preset;
            if (preset >= MENU_CONTROLLER_PRESET_COUNT)
                return;
            for (button = 0; button < MENU_CONTROLLER_BINDING_COUNT; ++button)
            {
                action = menu_pad_presets[preset][button];
                controller_bindings[button] = action;
            }
            GameSysJoystickInit();
            {
                menu_controller_initialize();
                return;
            }
        case 3u:
            return;
        case 4u:
        case 5u:
        case 6u:
        case 7u:
        case 8u:
        case 9u:
        case 10u:
        case 11u:
        case 12u:
            target_action = menu_position.selection - 4;
            for (button = 0; button < MENU_CONTROLLER_REMAPPABLE_BUTTON_COUNT; ++button)
            {
                if (!((uint32)buttons & 1u << button))
                    continue;
                action = menu_pad.bindings[button];
                if (action != target_action && action != 255)
                {
                    menu_require_row_index(action + 4, 14);
                    markers = menu_pad_rows[action + 4].markers;
                    text_code = TextReplaceString(markers[1], menu_unassigned_button_text);
                    menu_require_row_index(action + 4, 14);
                    markers = menu_pad_rows[action + 4].markers;
                    markers[1] = (uint16)text_code;
                }
                for (other_button = 0; other_button < MENU_CONTROLLER_BINDING_COUNT; ++other_button)
                {
                    if (menu_pad.bindings[other_button] == target_action)
                        menu_pad.bindings[other_button] = 255;
                }
                menu_pad.bindings[button] = (uint8)target_action;
                markers = row->markers;
                label = controller_button_labels[button];
                text_code = TextReplaceString(markers[1], label);
                markers = row->markers;
                markers[1] = (uint16)text_code;
                preset = recognize();
                markers = menu_pad_rows[2].markers;
                label = menu_preset_labels[preset];
                row = menu_pad_rows + 2;
                text_code = TextReplaceString(markers[1], label);
                markers = menu_pad_rows[2].markers;
                markers[1] = (uint16)text_code;
                SysPlaySong(5, 2, 0, 0);
            }
            menu_pad.choice = 0;
            return;
        case 13u:
            if (buttons & 0x40)
            {
                choice = menu_pad.choice;
                if (choice == 1)
                {
                    mapped_actions = 0;
                    for (button = 0; button < MENU_CONTROLLER_BINDING_COUNT; ++button)
                    {
                        action = menu_pad.bindings[button];
                        if (action == 255)
                            continue;
                        /* authorized sf-menu-remap-bitset-range repair */
                        if (action >= 32)
                        {
                            DEBUG_OUTPUT(fprintf(stderr, "SF: Invalid MENU button mapping %u: %u\n", (unsigned)button, (unsigned)action));
                            abort();
                        }
                        mapped_actions |= 1u << action;
                    }
                    for (missing_action = 0; missing_action < MENU_CONTROLLER_BINDING_COUNT; ++missing_action)
                    {
                        if (!(mapped_actions & 1u << missing_action))
                            break;
                    }
                    if (missing_action != MENU_CONTROLLER_BINDING_COUNT)
                    {
                        menu_controller_select(missing_action + 4);
                        return;
                    }
                    for (button = 0; button < MENU_CONTROLLER_BINDING_COUNT; ++button)
                    {
                        action = menu_pad.bindings[button];
                        controller_bindings[button] = action;
                    }
                    GameSysJoystickInit();
                    {
                        pop();
                        return;
                    }
                }
                if (!choice)
                {
                    menu_controller_initialize();
                    {
                        menu_controller_select(2);
                        return;
                    }
                }
                if (choice != 2)
                    return;
                for (button = 0; button < MENU_CONTROLLER_BINDING_COUNT; ++button)
                {
                    action = menu_pad_presets[0][button];
                    controller_bindings[button] = action;
                }
                {
                    menu_controller_initialize();
                    return;
                }
            }
            if (buttons & 0x2000)
            {
                choice = menu_pad.choice;
                if (!choice)
                {
                    markers = row->markers;
                    menu_pad.choice = 1;
                    TextSetStringIntensity(markers[0], 110, 130, 200);
                    TextSetStringIntensity(row->markers[1], 140, 240, 140);
                    SysPlaySong(5, 2, 0, 0);
                }
                else if (choice == 1)
                {
                    marker = row->markers[1];
                    menu_pad.choice = 2;
                    TextSetStringIntensity(marker, 110, 130, 200);
                    TextSetStringIntensity(row->markers[2], 240, 140, 140);
                    SysPlaySong(5, 2, 0, 0);
                }
            }
            else if (buttons & 0x8000)
            {
                choice = menu_pad.choice;
                if (choice == 1)
                {
                    markers = row->markers;
                    menu_pad.choice = 0;
                    TextSetStringIntensity(markers[0], 240, 140, 140);
                    TextSetStringIntensity(row->markers[1], 110, 130, 200);
                    SysPlaySong(5, 2, 0, 0);
                }
                else if (choice == 2)
                {
                    marker = row->markers[1];
                    menu_pad.choice = 1;
                    TextSetStringIntensity(marker, 140, 240, 140);
                    TextSetStringIntensity(row->markers[2], 110, 130, 200);
                    SysPlaySong(5, 2, 0, 0);
                }
            }
            choice = menu_pad.choice;
            markers = row->markers;
            menu_require_row_index(choice, 3);
            marker = markers[choice];
            {
                highlight(text_bounds(marker, 0));
                return;
            }
    }
    return;
}

static uint32 hotkey(sint32 action)
{
    uint32 track, id, distance, voice_code;
    VEC3 target;
    VEC4 pos;
    ACTOR_MOVEMENT *movement;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    FUNCTION_MARKER(0x80142790, "FULL.MENU.OVL");
    if (action == 1)
    {
        WeaponUnlimitedAmmo();
        menu_presentation.artwork_kind = (uint16)65535;
        return menu_enter(6);
    }
    if (action < 2)
    {
        if (!action)
            menu_row_counts[MENU_LIST_LEVELS] = 20;
        return 20;
    }
    if (action == 2)
    {
        if (game_debug_options.enhanced_combat)
        {
            voice_code = SysPlayXA(175, 0, 0);
            game_debug_options.enhanced_combat = 0;
            return voice_code;
        }
        SysPlayXA(171, 0, 0);
        game_debug_options.enhanced_combat = 1;
        return 1;
    }
    if (action != 3)
        return 3;
    track = 184;
    if (!((sint16)level_metadata.selected_level))
    {
        id = subway_zoom_object;
        if (id == 0xFFFFFFFF)
            distance = 0;
        else
        {
            desc = level_object_at((uint32)(sint32)(sint16)id);
            target.u[0] = desc->frame.world.t[0];
            target.u[1] = desc->frame.world.t[1];
            target.u[2] = desc->frame.world.t[2];
            movement = player_actor->movement;
            memcpy(pos.u, movement->translation.cur[0].u, sizeof(pos.u));
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.xyz, &target, &distance);
        }
        if ((sint32)distance < 160)
        {
            LevelZoom(0);
            track = 169;
        }
    }
    return SysPlayXA(track, 0, 0);
}

static uint32 input(void)
{
    FUNCTION_MARKER(0x80142950, "FULL.MENU.OVL");
    return menu_input_update(game_update_clock, menu_control.refresh_due);
}

static uint32 menu_input_update(uint32 tick, uint32 deadline)
{
    const MENU_SELECTION_CALLBACK *selector;
    CONTROLLER_RECORD *pad;
    const char *notice;
    uint32 list, dir = 0, handled;
    const MENU_ACTION *action;
    sint16 *calibration, *center;
    uint32 idx;
    const MENU_INPUT_COMMAND *shortcut;
    uint16 held, pressed, repeat_ticks, delay, proj_coord;
    sint32 offset, step;
    FUNCTION_MARKER(0x80142960, "FULL.MENU.OVL");
    if (tick < deadline)
        return 1;
    EGSDeviceControllerRead(&pad, 0);
    if (pad->status == 255)
    {
        if (menu_control.input.prev_buttons == 65535)
            return 65535;
        notice = menu_dialog_notices[MENU_NOTICE_CONTROLLER];
        menu_control.input.prev_buttons = (uint16)65535;
        return menu_dialog_show(notice, 0, 0, 0);
    }
    tick = game_update_clock;
    deadline = menu_control.refresh_due;
    held = pad->buttons;
    if (tick == deadline)
    {
        menu_control.input.prev_buttons = held;
        return deadline;
    }
    pressed = menu_control.input.prev_buttons & held ? 0 : held & ~menu_control.input.prev_buttons;
    if (pressed & 0x800 || pressed & 16 && !menu_history.depth)
        return dismiss();
    if (pressed & 0x4000)
        dir = 4;
    if (pressed & 0x1000)
        dir = dir == 4 ? 0 : 3;
    if (!dir)
    {
        if (pressed & 0x8000)
            dir = 1;
        if (pressed & 0x2000)
            dir = dir == 1 ? 0 : 2;
    }
    if (pressed)
    {
        handled = 0;
        if (menu_control.list == 11 && dir - 3 < 2)
            pop();
        if (dir == 4)
        {
            selector = menu_selection_callbacks + menu_control.list;
            menu_selection_invoke(selector, menu_position.selection + 1);
        }
        if (dir == 3)
        {
            selector = menu_selection_callbacks + menu_control.list;
            menu_selection_invoke(selector, menu_position.selection - 1);
        }
        list = menu_control.list;
        switch (list)
        {
            case 1:
                if (dir == 2)
                    handled = debug_disable();
                if (dir == 1)
                    handled = debug_enable();
                break;
            case 3:
                if (dir == 2)
                    handled = menu_option_adjust(menu_control.input.step);
                if (dir == 1)
                    handled = menu_option_adjust(-menu_control.input.step);
                break;
            case 5:
                if (dir == 2)
                    choose((sint32)(menu_position.selection + 1));
                handled = 1;
                if (dir == 1)
                    choose((sint32)(menu_position.selection - 1));
                break;
            case 12:
                if (dir)
                {
                    calibration = dir <= 2 ? &display_calibration.x : &display_calibration.y;
                    center = gs_projection_center() + (dir <= 2 ? 0 : 1);
                    step = dir == 1 || dir == 3 ? -1 : 1;
                    offset = *calibration;
                    if (step < 0 && offset >= -15 || step > 0 && offset < 16)
                    {
                        proj_coord = (uint16)*center;
                        *calibration = (sint16)(uint16)(offset + step);
                        *center = (sint16)(uint16)(proj_coord + step);
                    }
                    SysPlaySong(5, 2, 0, 0);
                }
                handled = 1;
                break;
            case 4:
            case 8:
            case 11:
                handled = 1;
                break;
            default:
                break;
        }
        if (!handled)
        {
            if (!menu_control.list)
            {
                if (dir == 1)
                    confirm_selection();
            }
            else if (dir == 2)
            {
                while (menu_history.depth)
                {
                    pop();
                }
                if (menu_control.list)
                    menu_enter(0);
            }
        }
        list = menu_control.list;
        menu_control.input.ticks = (uint16)0;
        if (list == 4)
            remap(pressed);
        else if (!dir)
        {
            if (pressed & 16)
            {
                if (list == 11)
                    menu_briefing_selection_changed(menu_position.selection - 1);
                else
                    pop();
            }
            action = menu_command_callbacks[menu_control.list];
            if (action && pressed & 64)
            {
                held |= 0x800;
                menu_action_invoke(action);
            }
        }
    }
    if (!(held & 0xF000))
    {
        menu_control.input.prev_buttons = held;
        menu_control.input.dir = 0;
        menu_control.input.repeats = (uint16)0;
    }
    else if (!menu_control.input.prev_buttons && menu_control.input.dir != dir)
    {
        list = menu_control.list;
        menu_control.input.prev_buttons = held;
        menu_control.input.ticks = (uint16)0;
        menu_control.input.repeats = (uint16)0;
        menu_control.input.step = (uint16)1;
        menu_control.input.dir = dir;
        if (list == 12)
            delay = 1;
        else if (dir - 1 < 2)
        {
            if (list == 3 && menu_position.selection - 4 < 3)
                delay = 1;
            else
                delay = 65535;
        }
        else
            delay = 6;
        menu_control.input.delay = delay;
    }
    else
    {
        repeat_ticks = menu_control.input.ticks;
        delay = menu_control.input.delay;
        menu_control.input.prev_buttons = held;
        ++repeat_ticks;
        menu_control.input.ticks = repeat_ticks;
        if (delay < repeat_ticks)
        {
            list = menu_control.list;
            menu_control.input.ticks = (uint16)0;
            if (list == 3 && menu_position.selection - 4 < 3)
                menu_control.input.repeats = (uint16)(menu_control.input.repeats + 1);
            menu_control.input.prev_buttons = (uint16)(menu_control.input.prev_buttons & 0xFFF);
        }
        if (menu_control.input.repeats >= 5)
        {
            delay = menu_control.input.delay;
            if (delay)
            {
                menu_control.input.repeats = (uint16)0;
                menu_control.input.delay = (uint16)(delay - 1);
            }
            else
                menu_control.input.step = (uint16)((menu_control.input.repeats >> 4) + 2);
        }
    }
    for (idx = 0; idx < MENU_INPUT_COMMAND_COUNT; ++idx)
    {
        shortcut = menu_input_commands + idx;
        list = menu_control.list;
        if (list == (uint32)shortcut->list)
        {
            if (menu_position.selection == (uint32)shortcut->selection && held == shortcut->buttons)
            {
                action = menu_command_callbacks[list];
                menu_action_invoke(action);
                hotkey(idx);
            }
        }
    }
    return 0;
}

uint32 menu_weapon_stream_update(uint32 row)
{
    TEXTURE_RESOURCE tex;
    tex.move_slot = NULL;
    uint32 weapon, status, desc_idx, ch;
    uint32 *file, *dst;
    SPRITE *spr;
    uint16 cx, cy;
    char filename[24];
    const char *asset;
    char *ext;
    size_t len;
    FUNCTION_MARKER(0x801432F8, "FULL.MENU.OVL");
    if (row >= MENU_WEAPON_KINDS)
    {
        char *cursor = (char *)menu_resources.file_data;
        char *end = cursor + sizeof(menu_resources.file_data);
        /* authorized sf-menu-description-scan-bounds repair */
        for (desc_idx = 0; desc_idx < MENU_WEAPON_KINDS; ++desc_idx)
        {
            for (;; ++cursor)
            {
                if (cursor == end)
                {
                    DEBUG_OUTPUT(fprintf(stderr, "SF: missing weapon description start\n"));
                    abort();
                }
                ch = (uint8)*cursor;
                if (ch - 48 < 10 || ch - 65 < 26 || ch == 46)
                    break;
            }
            menu_weapon_descriptions[desc_idx] = cursor;
            while (*cursor != '*')
            {
                ++cursor;
                if (cursor == end)
                {
                    DEBUG_OUTPUT(fprintf(stderr, "SF: missing weapon description delimiter\n"));
                    abort();
                }
            }
            *cursor = 0;
        }
        menu_presentation.artwork_ready = (uint16)1;
        return 1;
    }
    menu_require_row_index(row, MENU_WEAPON_ROWS);
    weapon = menu_weapon_rows[row].weapon;
    spr = menu_thumbnails + row;
    file = menu_resources.file_data;
    /* authorized sf-menu-stream-texture-and-filename-errors repair */
    RESOURCE_SPAN source = {(const uint8 *)file, sizeof(menu_resources.file_data)};
    if (texture_decode(source, &tex))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: MENU weapon texture decode failed\n"));
        abort();
    }
    cx = gs_projection_center()[0];
    cy = gs_projection_center()[1];
    EGSTextureCreateSprite(&tex, spr, (sint16)(uint16)(cx + 99u), (sint16)(uint16)(cy - 45u), 0, 0);
    texture_upload(&tex);
    spr->depth = 3;
    DrawSync(0);
    if (((sint16)menu_presentation.artwork_kind) != 6)
        return 6;
    for (;;)
    {
        weapon = WeaponGetNextID((sint32)weapon);
        ++row;
        if (weapon == 1)
        {
            dst = menu_resources.file_data;
            return hog_stream_request("WEAPDESC.TXT", dst, 0xF000, 0xFFFFFFFF, STREAM_DATA_MENU_WEAPON);
        }
        if (weapon == 18)
            memcpy(filename, "VIRLSCAN.TIM", sizeof("VIRLSCAN.TIM"));
        else if (weapon == 20)
            memcpy(filename, "GASGREN.TIM", sizeof("GASGREN.TIM"));
        else
        {
            asset = weapon_profile(weapon)->asset;
            if (!asset)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: MENU weapon filename has no bounded native view\n"));
                abort();
            }
            len = strlen(asset);
            if (len >= sizeof(filename))
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: MENU weapon filename exceeds private buffer\n"));
                abort();
            }
            memcpy(filename, asset, len + 1);
            ext = strchr(filename, '.');
            if (!ext)
            {
                EGSDebugAssert(1, NULL, diagnostic_file_menu, 3683);
                DEBUG_OUTPUT(fprintf(stderr, "SF: MENU weapon filename has no extension\n"));
                abort();
            }
            if ((size_t)(ext - filename) + 5u > sizeof(filename))
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: MENU TIM extension exceeds private buffer\n"));
                abort();
            }
            memcpy(ext + 1, "TIM", sizeof("TIM"));
        }
        dst = menu_resources.file_data;
        status = hog_stream_request(filename, dst, 0xF000, row, STREAM_DATA_MENU_WEAPON);
        if (!status)
            return status;
    }
}

static uint32 menu_weapon_rows_build(void)
{
    MENU_ROW *row;
    SPRITE *spr;
    uint32 weapon = 1, row_count = 0, idx;
    uint32 *dst;
    sint32 kind;
    FUNCTION_MARKER(0x80143628, "FULL.MENU.OVL");
    do
    {
        /* authorized sf-menu-weapon-row-storage repair */
        menu_require_row_index(row_count, MENU_WEAPON_ROWS);
        menu_require_row_index(weapon, MENU_WEAPON_KINDS);
        row = menu_weapon_rows + row_count;
        row->columns = 1;
        row->markers = menu_row_handles + weapon;
        row->strings = menu_weapon_names + menu_weapon_name_indices[weapon];
        row->objective = 0;
        row->weapon = weapon;
        ++row_count;
        weapon = WeaponGetNextID((sint32)weapon);
    } while (weapon != 1);
    kind = ((sint16)menu_presentation.artwork_kind);
    menu_row_counts[MENU_LIST_WEAPONS] = (uint8)row_count;
    if (kind == 6)
        return 6;
    /* authorized sf-menu-thumbnail-capacity-lifecycle repair */
    for (idx = 0; idx < MENU_WEAPON_ROWS; ++idx)
    {
        spr = menu_thumbnails + idx;
        spr->image.h = 0;
        spr->image.w = 0;
    }
    menu_presentation.artwork_kind = (uint16)6;
    for (uint32 desc_idx = 0; desc_idx < MENU_WEAPON_KINDS; ++desc_idx)
    {
        menu_weapon_descriptions[desc_idx] = NULL;
    }
    dst = menu_resources.file_data;
    menu_presentation.artwork_ready = (uint16)0;
    return hog_stream_request("GLOKSIL.TIM", dst, 61440, 0, STREAM_DATA_MENU_WEAPON);
}

static void map_ready(sint32 regions)
{
    const MENU_SELECTION_CALLBACK *selector;
    sint32 level, region, arrow[6];
    VEC4 pos;
    VEC2 delta;
    MENU_MAP_FUNCTION map;
    uint32 xy, ahead_xy, angle, octant_q12;
    GAME_OBJECT *player;
    ACTOR_MOVEMENT *movement;
    FRAME *frame;
    RENDER_PRIMITIVE *pair;
    uint32 octant, coord, layer, marker, sel;
    FUNCTION_MARKER(0x80143780, "FULL.MENU.OVL");
    level = ((sint16)level_metadata.selected_level);
    XASSERT(level >= 0 && level < MENU_RECON_LEVEL_COUNT);
    map = menu_recon_maps[level];
    if (!map)
    {
        marker = TextAddPersistentString(menu_no_recon_text, (TEXT_GLYPH_BUFFER){menu_body_glyphs + 321, 29}, -57, -17);
        marker &= 65535;
        menu_presentation.notice = marker;
        if (marker != 65535)
        {
            TextSetStringSpeed(marker, 8192);
            TextSetStringJustification(menu_presentation.notice, 0);
            TextSetStringIntensity(menu_presentation.notice, 240, 180, 180);
        }
        menu_recon_player_point.region = 255;
        menu_presentation.artwork_ready = (uint16)1;
        return;
    }
    region = 0;
    while (region < regions)
    {
        movement = player_actor->movement;
        level = ((sint16)level_metadata.selected_level);
        memcpy(pos.u, movement->translation.cur[0].u, sizeof(pos));
        XASSERT(level >= 0 && level < MENU_RECON_LEVEL_COUNT);
        map = menu_recon_maps[level];
        pair = menu_recon_player;
        if (map(region, &pos.xyz, &xy))
        {
            player = player_actor;
            menu_recon_player_point.region = region;
            frame = player->animation->frame;
            pos.v[0] = (uint32)pos.v[0] + (uint32)(sint32)frame->world.m[0][2];
            level = ((sint16)level_metadata.selected_level);
            pos.v[2] = (uint32)pos.v[2] + (uint32)(sint32)frame->world.m[2][2];
            XASSERT(level >= 0 && level < MENU_RECON_LEVEL_COUNT);
            map = menu_recon_maps[level];
            map(region, &pos.xyz, &ahead_xy);
            delta.v[1] = (sint16)(ahead_xy >> 16) - (sint16)(xy >> 16);
            delta.v[0] = (sint16)ahead_xy - (sint16)xy;
            angle = ratan2(delta.v[1], delta.v[0]) + 256u;
            if ((sint32)angle < 0)
                angle += 4096;
            octant_q12 = angle << 3;
            if ((sint32)octant_q12 >= 0)
                octant = (sint32)octant_q12 >> 12;
            else
                octant = 0u - ((sint32)(0 - octant_q12) >> 12);
            for (coord = 0; coord < MENU_RECON_ARROW_COORDS; ++coord)
            {
                arrow[coord] = menu_recon_arrows[octant][coord];
            }
            for (layer = 0; layer < 2; ++layer)
            {
                pair->packet.f4.p[0].xy = menu_map_vertex(xy, arrow[2], arrow[3]);
                pair->packet.f4.p[1].xy = menu_map_vertex(xy, arrow[0], arrow[1]);
                pair->packet.f4.p[2].xy = menu_map_vertex(xy, 0, 0);
                pair->packet.f4.p[3].xy = menu_map_vertex(xy, arrow[4], arrow[5]);
                for (coord = 0; coord < 6; ++coord)
                {
                    if (arrow[coord] > 0)
                        ++arrow[coord];
                    else if (arrow[coord] < 0)
                        --arrow[coord];
                }
                ++pair;
            }
            break;
        }
        ++region;
    }
    if (region == regions)
        menu_recon_player_point.region = 255;
    sel = menu_position.selection;
    menu_presentation.artwork_ready = (uint16)1;
    recon_select(127);
    selector = menu_selection_callbacks + menu_control.list;
    {
        menu_selection_invoke(selector, sel);
        return;
    }
}

void menu_texture(uint32 region)
{
    TEXTURE_RESOURCE tex;
    tex.move_slot = NULL;
    uint32 next_region;
    uint32 *dst;
    SPRITE *spr;
    uint16 cx, cy;
    char filename[24];
    FUNCTION_MARKER(0x80143B50, "FULL.MENU.OVL");
    if (((sint16)menu_presentation.artwork_kind) != 7)
        return;
    menu_require_row_index(region, MENU_WEAPON_ROWS);
    spr = menu_thumbnails + region;
    next_region = region + 1;
    RESOURCE_SPAN source = {(const uint8 *)menu_resources.file_data, sizeof(menu_resources.file_data)};
    if (texture_decode(source, &tex))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: MENU map texture decode failed\n"));
        abort();
    }
    cx = gs_projection_center()[0];
    cy = gs_projection_center()[1];
    EGSTextureCreateSprite(&tex, spr, (sint16)(uint16)(cx - 57u), (sint16)(uint16)(cy - 5u), 0, 0);
    DrawSync(0);
    texture_upload(&tex);
    spr->depth = 3;
    snprintf(filename, sizeof(filename), "MAP%lu.TIM", (unsigned long)(next_region + 1));
    dst = menu_resources.file_data;
    if (hog_stream_request(filename, dst, 0xF000, next_region, STREAM_DATA_MENU_TEXTURE))
    {
        map_ready(next_region);
        return;
    }
    return;
}

static void recon(void)
{
    MISSION_OBJECTIVE_STATE *objectives;
    const char *const *names;
    const char *label;
    MENU_MAP_FUNCTION map;
    uint32 bit, idx;
    uint32 *dst;
    SPRITE *spr;
    uint32 row_count = 0, text_idx = 0;
    sint32 level, objective_count, objective = 0, kind;
    FUNCTION_MARKER(0x80143C6C, "FULL.MENU.OVL");
    if (!mission_objectives_active)
        EGSDebugAssert(1, NULL, diagnostic_file_menu, 3910);
    if ((sint32)mission_objectives_active->objectives.count >= 9)
        EGSDebugAssert(1, NULL, diagnostic_file_menu, 3911);
    level = ((sint16)level_metadata.selected_level);
    XASSERT(level >= 0 && level < MENU_RECON_LEVEL_COUNT);
    if (!menu_recon_levels[level].points)
        mission_objectives_active->objectives_new = 0;
    level = ((sint16)level_metadata.selected_level);
    XASSERT(level >= 0 && level < MENU_RECON_LEVEL_COUNT);
    map = menu_recon_maps[level];
    if (map)
    {
        objective_menu_strings[0][1] = menu_objective_headings[6];
        menu_dynamic_rows[0].columns = 2;
        menu_dynamic_rows[0].strings = objective_menu_strings[0];
        ++text_idx;
        ++row_count;
        menu_dynamic_rows[0].markers = menu_row_handles;
        menu_dynamic_rows[0].objective = 0;
    }
    objectives = mission_objectives_active;
    objective_count = objectives->objectives.count;
    if (objective_count > 0)
    {
        do
        {
            bit = 1u << (objective & 31u);
            if (objectives && objectives->objectives_active & bit && !(objectives->objectives_completed & bit) && !(objectives->objectives_failed & bit))
            {
                names = objectives->objectives.names;
                label = names[objective];
                objective_menu_strings[text_idx][1] = label;
                menu_dynamic_rows[row_count].columns = 2;
                menu_dynamic_rows[row_count].strings = objective_menu_strings[text_idx];
                ++text_idx;
                menu_dynamic_rows[row_count].markers = menu_row_handles + 2 + 2 * objective;
                menu_dynamic_rows[row_count].objective = objective;
                ++row_count;
            }
            objectives = mission_objectives_active;
            objective_count = objectives->objectives.count;
            ++objective;
        } while (objective < objective_count);
    }
    kind = ((sint16)menu_presentation.artwork_kind);
    menu_row_counts[MENU_LIST_RECON] = (uint8)row_count;
    if (kind == 7)
    {
        map_ready(-1);
        return;
    }
    clear();
    menu_presentation.artwork_ready = (uint16)0;
    /* authorized sf-menu-thumbnail-capacity-lifecycle repair */
    for (idx = 0; idx < MENU_WEAPON_ROWS; ++idx)
    {
        spr = menu_thumbnails + idx;
        spr->image.h = 0;
        spr->image.w = 0;
    }
    EGSDisplayBuildPoly4F(menu_recon_player, 0x005CFFFF, 0, 0, 0, 0);
    EGSDisplayBuildPoly4F(menu_recon_player + 1, 0, 0, 0, 0, 0);
    menu_recon_player[0].depth = 1;
    menu_recon_player[1].depth = 2;
    for (idx = 0; idx < MENU_RECON_POINTS; ++idx)
    {
        EGSDisplayBuildPoly4F(menu_recon_points[idx], 0, 0, 0, 0, 0);
        EGSDisplayBuildPoly4F(menu_recon_points[idx] + 1, 0, 0, 0, 0, 0);
        menu_recon_points[idx][1].depth = 2;
    }
    FlushAllStreamRequests();
    dst = menu_resources.file_data;
    menu_presentation.artwork_kind = (uint16)7;
    if (hog_stream_request("MAP1.TIM", dst, 61440, 0, STREAM_DATA_MENU_TEXTURE))
    {
        map_ready(0);
        return;
    }
    return;
}

static uint32 objectives_build(void)
{
    MISSION_OBJECTIVE_STATE *objectives, *names_owner;
    const char *const *names;
    const char *label;
    uint32 row_count = 1, marker_idx = 1;
    uint32 objective, bit, section_count;
    sint32 objective_count;
    FUNCTION_MARKER(0x80144004, "FULL.MENU.OVL");
    menu_dynamic_rows[0].columns = 1;
    menu_dynamic_rows[0].markers = menu_row_handles;
    objectives = mission_objectives_active;
    menu_dynamic_rows[0].strings = menu_objective_headings + 1;
    menu_dynamic_rows[0].objective = 0;
    objective_count = objectives->objectives.count;
    if (objective_count > 0)
    {
        objective = 0;
        do
        {
            bit = 1u << (objective & 31);
            if (objectives != NULL && (objectives->objectives_active & bit) != 0 && (objectives->objectives_completed & bit) == 0 && (objectives->objectives_failed & bit) == 0)
            {
                names = objectives->objectives.names;
                label = names[objective];
                objective_menu_strings[objective][1] = label;
                menu_dynamic_rows[row_count].columns = 2;
                menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
                marker_idx += 2;
                menu_dynamic_rows[row_count].strings = objective_menu_strings[objective];
                menu_dynamic_rows[row_count].objective = objective;
                ++row_count;
            }
            objectives = mission_objectives_active;
            objective_count = objectives->objectives.count;
            ++objective;
        } while ((sint32)objective < objective_count);
    }
    objectives = mission_objectives_active;
    objective_count = objectives->objectives.count;
    section_count = 0;
    if (objective_count > 0)
    {
        names_owner = objectives;
        objective = 0;
        do
        {
            bit = 1u << (objective & 31);
            if (objectives != NULL && (objectives->objectives_active & bit) != 0 && (objectives->objectives_completed & bit) != 0 && (objectives->objectives_failed & bit) == 0)
            {
                if (section_count == 0)
                {
                    menu_dynamic_rows[row_count].columns = 1;
                    menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
                    ++marker_idx;
                    menu_dynamic_rows[row_count].strings = menu_objective_headings + 2;
                    menu_dynamic_rows[row_count].objective = 0;
                    ++row_count;
                }
                names = names_owner->objectives.names;
                label = names[objective];
                ++section_count;
                objective_menu_strings[objective][1] = label;
                menu_dynamic_rows[row_count].columns = 2;
                menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
                marker_idx += 2;
                menu_dynamic_rows[row_count].strings = objective_menu_strings[objective];
                menu_dynamic_rows[row_count].objective = objective;
                ++row_count;
            }
            objectives = mission_objectives_active;
            objective_count = objectives->objectives.count;
            ++objective;
        } while ((sint32)objective < objective_count);
        objectives = mission_objectives_active;
        objective_count = objectives->objectives.count;
        section_count = 0;
    }
    if (objective_count > 0)
    {
        names_owner = objectives;
        objective = 0;
        do
        {
            bit = 1u << (objective & 31);
            if (objectives != NULL && (objectives->objectives_active & bit) != 0 && (objectives->objectives_failed & bit) != 0)
            {
                if (section_count == 0)
                {
                    menu_dynamic_rows[row_count].columns = 1;
                    menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
                    ++marker_idx;
                    menu_dynamic_rows[row_count].strings = menu_objective_headings + 3;
                    menu_dynamic_rows[row_count].objective = 0;
                    ++row_count;
                }
                names = names_owner->objectives.names;
                label = names[objective];
                ++section_count;
                objective_menu_strings[objective][1] = label;
                menu_dynamic_rows[row_count].columns = 2;
                menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
                marker_idx += 2;
                menu_dynamic_rows[row_count].strings = objective_menu_strings[objective];
                menu_dynamic_rows[row_count].objective = objective;
                ++row_count;
            }
            objectives = mission_objectives_active;
            objective_count = objectives->objectives.count;
            ++objective;
        } while ((sint32)objective < objective_count);
    }
    menu_row_counts[MENU_LIST_OBJECTIVES] = (uint8)row_count;
    return row_count;
}

static uint32 conditions(void)
{
    MISSION_OBJECTIVE_STATE *objectives, *names_owner;
    const char *const *names;
    const char *label;
    uint32 row_count = 1, marker_idx = 1;
    uint32 condition, bit, section_count;
    sint32 condition_count;
    FUNCTION_MARKER(0x80144340, "FULL.MENU.OVL");
    menu_dynamic_rows[0].columns = 1;
    menu_dynamic_rows[0].markers = menu_row_handles;
    objectives = mission_objectives_active;
    menu_dynamic_rows[0].strings = menu_objective_headings + 4;
    menu_dynamic_rows[0].objective = 0;
    condition_count = objectives->conditions.count;
    if (condition_count > 0)
    {
        condition = 0;
        do
        {
            bit = 1u << (condition & 31);
            if (objectives != NULL && (objectives->conditions_active & bit) != 0 && (objectives->conditions_failed & bit) == 0)
            {
                names = objectives->conditions.names;
                label = names[condition];
                objective_menu_strings[condition][1] = label;
                menu_dynamic_rows[row_count].columns = 2;
                menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
                marker_idx += 2;
                menu_dynamic_rows[row_count].strings = objective_menu_strings[condition];
                menu_dynamic_rows[row_count].objective = condition;
                ++row_count;
            }
            objectives = mission_objectives_active;
            condition_count = objectives->conditions.count;
            ++condition;
        } while ((sint32)condition < condition_count);
    }
    objectives = mission_objectives_active;
    condition_count = objectives->conditions.count;
    section_count = 0;
    if (condition_count > 0)
    {
        names_owner = objectives;
        condition = 0;
        do
        {
            bit = 1u << (condition & 31);
            if (objectives != NULL && (objectives->conditions_active & bit) != 0 && (objectives->conditions_failed & bit) != 0)
            {
                if (section_count == 0)
                {
                    menu_dynamic_rows[row_count].columns = 1;
                    menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
                    ++marker_idx;
                    menu_dynamic_rows[row_count].strings = menu_objective_headings + 5;
                    menu_dynamic_rows[row_count].objective = 0;
                    ++row_count;
                }
                names = names_owner->conditions.names;
                label = names[condition];
                ++section_count;
                objective_menu_strings[condition][1] = label;
                menu_dynamic_rows[row_count].columns = 2;
                menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
                marker_idx += 2;
                menu_dynamic_rows[row_count].strings = objective_menu_strings[condition];
                menu_dynamic_rows[row_count].objective = condition;
                ++row_count;
            }
            objectives = mission_objectives_active;
            condition_count = objectives->conditions.count;
            ++condition;
        } while ((sint32)condition < condition_count);
    }
    if (row_count == 1)
    {
        menu_dynamic_rows[row_count].columns = 1;
        menu_dynamic_rows[row_count].strings = menu_objective_headings;
        menu_dynamic_rows[row_count].markers = menu_row_handles + marker_idx;
        menu_dynamic_rows[row_count].objective = 0;
        ++row_count;
    }
    menu_row_counts[MENU_LIST_PARAMETERS] = (uint8)row_count;
    return row_count;
}

static uint32 menu_briefing_rows_build(void)
{
    const MISSION_BRIEFING *briefing;
    MENU_ROW *row;
    uint32 held, idx;
    FUNCTION_MARKER(0x80144594, "FULL.MENU.OVL");
    held = menu_body_glyphs[0].node != NULL || menu_body_glyphs[0].held;
    if (held != 0)
        return held;
    briefing = mission_briefing_active;
    for (idx = 0; idx < 3; ++idx)
    {
        row = menu_dynamic_rows + idx;
        row->markers = menu_row_handles + idx;
        row->strings = briefing->headings + idx;
        row->columns = 1;
        row->objective = 0;
        row->weapon = 0;
    }
    briefing = mission_briefing_active;
    row = menu_dynamic_rows + 3;
    row->columns = 1;
    row->markers = menu_row_handles + 3;
    row->objective = 0;
    row->weapon = 0;
    menu_row_counts[MENU_LIST_BRIEFING] = 4;
    row->strings = briefing->paragraphs;
    return 4;
}

static uint32 calibration(void)
{
    uint32 idx, text_code;
    const PSX_RECT *rect;
    const char *instructions;
    uint32 left, top;
    uint16 marker, saved_x, saved_y, flags;
    RENDER_PRIMITIVE *quad;
    FUNCTION_MARKER(0x80144628, "FULL.MENU.OVL");
    InterfaceSetMode(1);
    hints(9, 9);
    for (idx = 0; idx < 6; ++idx)
    {
        TextSetStringIntensity(menu_main_handles[idx], 0, 0, 0);
    }
    instructions = menu_image_controls_text;
    text_code = TextAddPersistentString(instructions, (TEXT_GLYPH_BUFFER){menu_body_glyphs, 350}, 0, 0);
    marker = text_code;
    TextSetStringJustification(marker, 0);
    TextSetStringIntensity(marker, 130, 160, 200);
    rect = text_bounds(marker, 0);
    // authorized sf-text-empty-and-missing-bounds repair
    if (rect)
    {
        quad = &menu_selection_quad;
        left = (uint16)(rect->x - 5);
        top = (uint32)(rect->y - 4) << 16;
        EGSDisplayBuildPoly4F(quad, 0, left | top, (uint16)(rect->x + rect->w + 5) | top, left | (uint32)(rect->y + rect->h + 4) << 16, (uint16)(rect->x + rect->w + 5) | (uint32)(rect->y + rect->h + 4) << 16);
        quad = &menu_selection_quad;
        quad->packet.f4.rgbc.code |= 2;
        quad = &menu_selection_quad;
        EGSDisplayAddPoly(views.interface_view, quad);
    }
    else if (menu_selection_quad.node)
        EGSDisplayDeletePoly(views.interface_view, &menu_selection_quad);
    saved_x = display_calibration.x;
    saved_y = display_calibration.y;
    flags = view_at(0)->flags;
    menu_presentation.notice = text_code;
    menu_position.saved_screen.x = (sint16)(uint16)saved_x;
    menu_position.saved_screen.y = (sint16)(uint16)saved_y;
    view_at(0)->flags = (uint16)(flags | 1);
    return flags | 1;
}

static uint32 menu_debug_highlight(void)
{
    const MENU_ROW *row;
    uint32 flags, idx, bit;
    FUNCTION_MARKER(0x801447DC, "FULL.MENU.OVL");
    flags = debug_flags();
    for (idx = 0; idx < 13; ++idx)
    {
        row = menu_debug_rows + idx;
        if ((uint32)row->columns == 3)
        {
            bit = 1 << idx;
            if ((flags & bit) == bit)
            {
                TextSetStringIntensity(row->markers[1], 90, 160, 90);
                TextSetStringIntensity(row->markers[2], 100, 60, 60);
            }
            else
            {
                TextSetStringIntensity(row->markers[1], 60, 100, 60);
                TextSetStringIntensity(row->markers[2], 160, 90, 90);
            }
        }
    }
    return 0;
}

static uint32 menu_options_initialize(void)
{
    uint32 channel;
    sint32 volume;
    uint8 stereo;
    FUNCTION_MARKER(0x801448D0, "FULL.MENU.OVL");
    if (((sint16)menu_presentation.artwork_kind) == 6)
        menu_presentation.artwork_kind = (uint16)0xFFFF;
    for (channel = 0; channel < 3; ++channel)
    {
        volume = SysSoundGetMasterVolume(channel);
        menu_volume_build(menu_resources.volume + channel, 16 * channel - 31, 128, volume);
    }
    stereo = SysSoundGetStereoFlag();
    return menu_row_toggle_highlight(menu_options_rows + 7, stereo, 0);
}

static uint32 current_level(void)
{
    sint32 level;
    FUNCTION_MARKER(0x8014497C, "FULL.MENU.OVL");
    level = ((sint16)level_metadata.selected_level);
    menu_position.selection = level;
    return level;
}

static uint32 menu_controller_initialize(void)
{
    const MENU_ROW *row;
    uint16 *markers;
    const char *label;
    uint32 button, action, preset, text_code;
    uint8 rumble, inverted;
    FUNCTION_MARKER(0x80144994, "FULL.MENU.OVL");
    for (button = 0; button < MENU_CONTROLLER_BINDING_COUNT; ++button)
    {
        menu_pad.bindings[button] = (uint8)controller_bindings[button];
    }
    preset = recognize();
    markers = menu_pad_rows[2].markers;
    label = menu_preset_labels[preset];
    text_code = TextReplaceString(markers[1], label);
    markers = menu_pad_rows[2].markers;
    markers[1] = (uint16)text_code;
    rumble = EGSDeviceControllerVibrate(5, 0, 0) == 7;
    menu_row_toggle_highlight(menu_pad_rows, rumble, 0);
    inverted = JoystickGetFlightControls();
    menu_row_toggle_highlight(menu_pad_rows + 1, inverted, 0);
    for (button = 0; button < MENU_CONTROLLER_BINDING_COUNT; ++button)
    {
        action = menu_pad.bindings[button];
        menu_require_row_index(action + 4, 14);
        row = menu_pad_rows + action + 4;
        markers = row->markers;
        label = controller_button_labels[button];
        text_code = TextReplaceString(markers[1], label);
        TextSetStringJustification((uint16)text_code, 0);
        markers = row->markers;
        markers[1] = (uint16)text_code;
    }
    return 0;
}

static uint32 menu_brightness_initialize(void)
{
    uint16 *markers;
    uint32 rgb;
    VIEW *view;
    RENDER_PRIMITIVE *line;
    RENDER_PRIMITIVE *quad;
    FUNCTION_MARKER(0x80144AF0, "FULL.MENU.OVL");
    line = &menu_resources.brightness.line;
    quad = &menu_resources.brightness.quad;
    menu_selection_change(0);
    hints(2, 5);
    menu_presentation.artwork_kind = (uint16)0xFFFF;
    rgb = screen_fade.brightness_colour;
    menu_position.selection = rgb & 255;
    screen_fade.brightness_colour = rgb << 24;
    EGSDisplayBuildLineF(line, 0x00FF5C00, 0, 0);
    EGSDisplayBuildPoly4G(quad, 0x005A1E1E, 0xFFABFF77, 0xFFAB0017, 0x0041FF77, 0x00410017, 0x005A1E1E, 0, 0);
    view = views.interface_view;
    line->depth = 1;
    quad->depth = 2;
    EGSDisplayAddPoly(view, line);
    EGSDisplayAddPoly(views.interface_view, quad);
    markers = menu_main_rows[6].markers;
    return TextSetStringIntensity(markers[0], 180, 180, 240);
}

static uint32 animate(void)
{
    uint32 component;
    RENDER_PRIMITIVE *quad;
    uint16 step, cur_bits, target_bits;
    sint32 half_step, target, cur, distance, x, y;
    uint32 left, right, top, bottom, xy;
    FUNCTION_MARKER(0x80144C18, "FULL.MENU.OVL");
    for (component = 0; component < MENU_HIGHLIGHT_COMPONENTS; ++component)
    {
        target = menu_highlight.target.v[component];
        half_step = (sint16)((uint16)menu_highlight.step.v[component]) / 2;
        cur = menu_highlight.cur.v[component];
        if (half_step < 0)
            half_step = -half_step;
        distance = target - cur;
        if (distance < 0)
            distance = -distance;
        if (half_step < distance)
        {
            cur_bits = menu_highlight.cur.v[component];
            step = menu_highlight.step.v[component];
            menu_highlight.cur.v[component] = (sint16)(uint16)(cur_bits + step);
        }
        else
        {
            target_bits = menu_highlight.target.v[component];
            menu_highlight.step.v[component] = ((uint16)0);
            menu_highlight.cur.v[component] = (sint16)(uint16)target_bits;
        }
    }
    quad = menu_frame.quads + 30;
    x = ((sint16)((uint16)menu_highlight.cur.x)) >> 6;
    y = ((sint16)((uint16)menu_highlight.cur.y)) >> 6;
    left = (uint16)x;
    right = (uint16)(x + (((sint16)((uint16)menu_highlight.cur.width)) >> 6));
    top = (uint32)y << 16;
    bottom = (uint32)(y + (((sint16)((uint16)menu_highlight.cur.height)) >> 6)) << 16;
    xy = left | top;
    quad->packet.f4.p[0].xy = xy;
    quad->packet.f4.p[1].xy = right | top;
    quad->packet.f4.p[2].xy = left | bottom;
    quad->packet.f4.p[3].xy = right | bottom;
    return xy;
}

static uint32 menu_open(void)
{
    const MENU_ROW *desc;
    TEXT_GLYPH_BUFFER glyphs = {menu_main_glyphs, 45};
    RENDER_PRIMITIVE *corner_lines;
    uint32 row, corner, glyph_count, window_code, text_code;
    uint32 top = 12, bottom = 23;
    uint16 marker;
    uint8 window;
    sint32 level;
    char filename[32];
    FUNCTION_MARKER(0x80144F1C, "FULL.MENU.OVL");
    GameSysSetLetterBoxMode(3);
    EGSDisplayPacketAreaMalloc(88760);
    memset(menu_main_glyphs, 0, sizeof(menu_main_glyphs));
    memset(menu_hint_glyphs, 0, sizeof(menu_hint_glyphs));
    memset(menu_body_glyphs, 0, sizeof(menu_body_glyphs));
    memset(menu_saved_pal, 0, sizeof(menu_saved_pal));
    memset(menu_thumbnails, 0, sizeof(menu_thumbnails));
    /* keep the original renderer reservation through menu teardown */
    memset(&menu_resources, 0, sizeof(menu_resources));
    for (uint32 desc_idx = 0; desc_idx < MENU_WEAPON_KINDS; ++desc_idx)
    {
        menu_weapon_descriptions[desc_idx] = NULL;
    }
    menu_selection_quad = (RENDER_PRIMITIVE){0};
    memset(menu_recon_player, 0, sizeof(menu_recon_player));
    memset(&menu_frame, 0, sizeof(menu_frame));
    menu_frame.enabled = 1;
    memset(menu_recon_points, 0, sizeof(menu_recon_points));
    corner_lines = menu_frame.lines + MENU_FRAME_FIRST_CORNER;
    menu_catalog = LevelGetMenuHogHeader();
    TextSpriteInitialize(menu_main_glyphs, 45);
    TextSpriteInitialize(menu_body_glyphs, 350);
    TextSpriteInitialize(menu_hint_glyphs, 25);
    TextActivateAllWindows(0);
    menu_presentation.body_window = (uint8)TextAddWindow(-140, -88, 165, 155);
    menu_presentation.navigation_window = (uint8)TextAddWindow(60, 14, 100, 100);
    menu_presentation.detail_window = (uint8)TextAddWindow(44, -80, 109, 70);
    window_code = TextAddWindow(-140, 80, 165, 10);
    window = menu_presentation.body_window;
    menu_presentation.hint_window = (uint8)window_code;
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowColor(menu_presentation.detail_window, 110, 130, 200);
    TextSetWindowColor(menu_presentation.navigation_window, 110, 130, 200);
    TextSetWindowColor(menu_presentation.hint_window, 130, 160, 200);
    TextSetWindowJustification(menu_presentation.navigation_window, 0);
    TextSetWindowMini(menu_presentation.detail_window, 1);
    menu_active_list = menu_row_lists + MENU_LIST_MAIN;
    for (row = 0; row < 6; ++row)
    {
        desc = menu_main_rows + row;
        text_code = TextAddString(menu_presentation.navigation_window, desc->strings[0], -1, glyphs);
        TEXT_REQUEST *request = text_request_from_handle((uint16)text_code);
        if (request)
            request->glyphs.capacity = request->glyph_count;
        desc->markers[0] = (uint16)text_code;
        marker = desc->markers[0];
        if (marker == 65535)
        {
            dismiss();
            break;
        }
        TextSetStringSpeed(marker, 2048);
        glyph_count = TextStringLength(desc->markers[0], 1);
        glyphs.data = text_glyph_range(glyphs, glyph_count, 0);
        glyphs.capacity -= glyph_count;
        for (corner = 0; corner < 4; ++corner)
        {
            EGSDisplayBuildLineF(corner_lines + corner + 4 * row, 0x00C8826E, (corner & 2 ? bottom << 16 | 160 : top << 16 | 60), (corner & 1 ? top << 16 | 160 : bottom << 16 | 60));
        }
        top += 16;
        bottom += 16;
    }
    graphics_sync(0);
    graphics_idle();
    StoreImage(&menu_pal_rect, menu_saved_pal);
    EGSDisplayBuildPoly4F(menu_frame.quads + 30, 0, 0, 0, 0, 0);
    menu_frame.quads[30].depth = 5;
    level = ((sint16)level_metadata.selected_level);
    level_resource_path(filename, sizeof(filename), LEVEL_PATH_MENU, level);
    hog_stream_select(filename, menu_catalog);
    menu_main_select(0);
    menu_highlight.cur.x = ((uint16)60);
    menu_highlight.cur.y = ((uint16)12);
    menu_highlight.cur.width = ((uint16)0);
    menu_highlight.cur.height = ((uint16)11);
    return EGSDisplayFadeOff();
}

static uint32 setup(void)
{
    uint16 flags;
    uint32 tick;
    FUNCTION_MARKER(0x80145354, "FULL.MENU.OVL");
    flags = view_at(0)->flags;
    view_at(0)->flags = (uint16)(flags & 0xFFFE | 0x80);
    EGSDeviceControllerVibrate(2, 0, 0);
    SysStopXA();
    sound_pause(1);
    tick = game_update_clock;
    menu_presentation.body_window = (uint8)255;
    menu_presentation.navigation_window = (uint8)255;
    menu_presentation.hint_window = (uint8)255;
    menu_presentation.detail_window = (uint8)255;
    menu_control.hint0 = 9;
    menu_control.hint1 = 9;
    menu_control.preview_due = 0;
    menu_presentation.notice = 0xFFFF;
    menu_control.list = 0;
    menu_position.selection = 0;
    menu_history.depth = (uint8)0;
    menu_control.opened_at = tick;
    return 0xFFFF;
}

static uint32 dismiss(void)
{
    uint16 marker, flags;
    uint32 idx;
    MENU_CLEANUP_CALLBACK cleanup;
    FUNCTION_MARKER(0x80145418, "FULL.MENU.OVL");
    SysPlaySong(5, 2, 0, 0);
    marker = menu_presentation.notice;
    if (marker != 65535)
    {
        marker = (uint16)TextReplaceString(marker, "");
        TextRemoveString(marker);
        menu_presentation.notice = 65535;
    }
    TextRemoveWindowNow(menu_presentation.body_window);
    TextRemoveWindowNow(menu_presentation.navigation_window);
    if (game_update_clock >= menu_control.refresh_due)
    {
        cleanup = menu_cleanup_callbacks[menu_control.list];
        if (!cleanup && !menu_control.list)
        {
            cleanup = menu_cleanup_callbacks[menu_root_destinations[menu_position.selection]];
        }
        if (cleanup)
            (void)cleanup();
    }
    for (idx = 0; idx < MENU_FRAME_QUADS; ++idx)
    {
        EGSDisplayDeletePoly(views.interface_view, menu_frame.quads + idx);
    }
    EGSDisplayDeletePoly(views.interface_view, &menu_selection_quad);
    for (idx = 0; idx < MENU_FRAME_LINES; ++idx)
    {
        EGSDisplayDeletePoly(views.interface_view, menu_frame.lines + idx);
    }
    TextRemoveWindowNow(menu_presentation.hint_window);
    TextRemoveWindowNow(menu_presentation.detail_window);
    clear();
    menu_control.opened_at = 0xFFFFFFFF;
    menu_control.refresh_due = 0xFFFFFFFF;
    menu_frame.enabled = 0;
    TextActivateAllWindows(1);
    InterfaceSetMode(1);
    EGSDisplayPacketAreaFree();
    for (uint32 desc_idx = 0; desc_idx < MENU_WEAPON_KINDS; ++desc_idx)
    {
        menu_weapon_descriptions[desc_idx] = NULL;
    }
    InterfaceWeaponChange();
    SysStatePop();
    graphics_sync(0);
    graphics_upload(&menu_pal_rect, (RESOURCE_SPAN){(const uint8 *)menu_saved_pal, sizeof(menu_saved_pal)});
    StreamVramPage(14, 0);
    StreamVramPage(15, 0);
    StreamVramPage(30, 0);
    if (level_metadata.selected_level - 11u < 2)
        StreamVramPage(31, 0);
    menu_presentation.artwork_kind = (uint16)65535;
    flags = view_at(0)->flags;
    view_at(0)->flags = (uint16)((flags | 1) & 0xFF7F);
    EGSDisplayFadeFull();
    return EGSDisplayFade(0xFFFFFFFF, 30, NULL);
}

static void menu_rows_render(uint32 first_row)
{
    const MENU_SELECTION_CALLBACK *selector;
    const MENU_ROW_LIST *rows;
    const MENU_ROW *desc;
    sint32 row = first_row;
    TEXT_GLYPH_BUFFER glyphs = {menu_body_glyphs, 350};
    uint32 sel, list_id;
    const MENU_ACTION *action;
    uint32 text_code, cur_list, glyph_count, idx, desc_idx;
    uint8 window;
    uint16 marker;
    FUNCTION_MARKER(0x8014573C, "FULL.MENU.OVL");
    if (menu_presentation.body_window == 255)
        return;
    for (idx = 0; idx < MENU_ROW_HANDLES; ++idx)
    {
        menu_row_handles[MENU_ROW_HANDLES - 1u - idx] = 65535;
    }
    list_id = menu_control.list;
    if (!list_id)
        list_id = menu_root_destinations[menu_position.selection];
    if (row < 0)
    {
        action = menu_initialize_callbacks[list_id];
        row = 0;
        if (action)
            menu_action_invoke(action);
    }
    rows = menu_row_lists + list_id;
    desc_idx = row;
    if (list_id - 7 < 2)
    {
        window = menu_presentation.detail_window;
        TextSetWindowMini(window, 1);
    }
    else
        window = menu_presentation.body_window;
    if (menu_control.list == 11 || !menu_control.list && menu_root_destinations[menu_position.selection] == 11)
    {
        while (glyphs.capacity && (glyphs.data->node || glyphs.data->held))
        {
            ++glyphs.data;
            --glyphs.capacity;
        }
    }
    if (rows->rows && row < menu_row_counts[list_id])
    {
        do
        {
            if (rows->limit && desc_idx >= rows->limit)
                break;
            /* authorized sf-menu-native-row-extents repair */
            menu_require_row_index(desc_idx, rows->capacity);
            desc = rows->rows + desc_idx;
            if (desc->columns)
            {
                if ((uint32)desc->columns == 1)
                {
                    text_code = TextAddString(window, desc->strings[0], -1, glyphs);
                    TEXT_REQUEST *request = text_request_from_handle((uint16)text_code);
                    if (request)
                        request->glyphs.capacity = request->glyph_count;
                    desc->markers[0] = (uint16)text_code;
                }
                else
                {
                    TextAddStringMulti(window, (sint32)(uint32)desc->columns, desc->strings, 0xFFFFFFFF, glyphs, desc->markers);
                }
                marker = desc->markers[0];
                if (marker == 65535)
                {
                    cur_list = menu_control.list;
                    if (!cur_list)
                        cur_list = menu_root_destinations[menu_position.selection];
                    if (cur_list != 7)
                    {
                        menu_row_counts[list_id] = (uint8)row;
                        return;
                    }
                    row = menu_row_counts[list_id] + 1;
                    goto next_descriptor;
                }
                TextStringMakeNoise(marker, 1);
                glyph_count = TextStringLength(desc->markers[0], 1);
                glyphs.data = text_glyph_range(glyphs, glyph_count, 0);
                glyphs.capacity -= glyph_count;
                if (!glyphs.capacity)
                    EGSDebugAssert(1, NULL, diagnostic_file_menu, 4789);
            }
            ++row;
        next_descriptor:
            ++desc_idx;
        } while (row < menu_row_counts[list_id]);
    }
    action = menu_display_callbacks[list_id];
    if (action)
        menu_action_invoke(action);
    if (!menu_control.list)
        return;
    sel = menu_position.selection;
    selector = menu_selection_callbacks + menu_control.list;
    {
        menu_selection_invoke(selector, sel);
        return;
    }
}

uint32 menu_tick(void)
{
    uint32 reserved;
    FUNCTION_MARKER(0x80145ACC, "FULL.MENU.OVL");
    if (game_update_clock < menu_control.opened_at)
    {
        setup();
        reserved = render_packets.reserved_half;
        if (reserved != 0)
        {
            InterfaceSetMode(0);
            reserved = render_packets.reserved_half;
        }
    }
    else
        reserved = render_packets.reserved_half;
    if (reserved == 0)
    {
        InterfaceSetMode(4);
        menu_open();
        menu_control.refresh_due = game_update_clock;
    }
    if (game_update_clock == menu_control.refresh_due)
        menu_rows_render(0xFFFFFFFF);
    if (game_update_clock < menu_control.opened_at)
        return 7;
    if (menu_control.list == 7)
        pulse();
    if (menu_highlight.step.x != 0 || menu_highlight.step.y != 0 || menu_highlight.step.width != 0 || menu_highlight.step.height != 0)
        animate();
    input();
    TextUpdate();
    return InterfaceAnimate();
}

MENU_FRAME menu_frame;

/* packed screen endpoints from MAIN 80011bb0 */
static const sint32 frame_animation_points[MENU_FRAME_QUADS][2] = {
    {-5898201, -5636061},
    {-6619108, -6291431},
    {-6553763, -6226070},
    {-5767343, -5767325},
    {-2293935, -1507485},
    {-1507491, -917652 },
    {3014493,  3669868 },
    {3800913,  4194156 },
    {5570385,  5504876 },
    {6225755,  5898098 },
    {6225862,  5898185 },
    {6815695,  5898202 },
    {6750233,  5832731 },
    {5701673,  5308451 },
    {1441833,  1310755 },
    {-786391,  -655325 },
    {-5242839, -5636061},
    {-5636049, -5898201},
    {-5635981, -5898131},
    {-5635966, -6422411},
    {-5635944, -6422377},
    {-5308259, -5635933},
    {-2948963, -3211101},
    {-2424675, -2424657},
    {-786275,  -261969 },
    {-261995,  524451  },
    {-262023,  524407  },
    {-262033,  111     },
    {-262078,  63      },
    {-262095,  917553  },
    {-786391,  1441833 },
};

static uint32 frame_animation_point(uint32 x, uint32 y)
{
    return x & 0xFFFF | y << 16;
}

static void frame_animation_labels(sint32 step, uint8 opening)
{
    uint32 i;
    RENDER_PRIMITIVE *line;
    sint32 x, y;
    if ((uint32)(step - 6) >= 25)
    {
        if (!opening)
            for (i = 0; i < 3; ++i)
            {
                line = interface_lines + 3 + i;
                if (line->node)
                    EGSDisplayDeletePoly(views.interface_view, line);
            }
        return;
    }
    if (step >= 26)
    {
        if (opening && !interface_lines[1].node)
            EGSDisplayAddPoly(views.interface_view, interface_lines + 1);
        interface_lines[1].packet.line_f.p[0].xy = 0x00040073;
        x = -56 * (step - 26) / 4 + 115;
        interface_lines[1].packet.line_f.p[1].xy = frame_animation_point(x, 4);
    }
    else if (step >= 10 && !opening && interface_lines[1].node)
        EGSDisplayDeletePoly(views.interface_view, interface_lines + 1);
    if (step >= 10)
    {
        if (opening && !interface_lines[3].node)
            EGSDisplayAddPoly(views.interface_view, interface_lines + 3);
        interface_lines[3].packet.line_f.p[0].xy = 0x0062FFCA;
        x = -115 * (step - 10) / 20 - 54;
        interface_lines[3].packet.line_f.p[1].xy = frame_animation_point(x, 98);
    }
    if (step >= 8)
    {
        if (opening && !interface_lines[4].node)
            EGSDisplayAddPoly(views.interface_view, interface_lines + 4);
        interface_lines[4].packet.line_f.p[0].xy = 0x005AFF57;
        y = 8 * (step - 8) / 22 + 90;
        interface_lines[4].packet.line_f.p[1].xy = frame_animation_point(0xFF57, y);
    }
    if (opening && !interface_lines[5].node)
        EGSDisplayAddPoly(views.interface_view, interface_lines + 5);
    interface_lines[5].packet.line_f.p[0].xy = 0x0033FF57;
    y = -81 * (step - 6) / 24 + 51;
    interface_lines[5].packet.line_f.p[1].xy = frame_animation_point(0xFF57, y);
}

sint32 menu_frame_animate(uint8 opening)
{
    uint32 prev_tick;
    const sint32(*points)[2];
    RENDER_PRIMITIVE *hud_line;
    RENDER_PRIMITIVE *quads, *lines, *quad, *line, *packet, *fill_base, *corner_lines;
    LIST_NODE *node;
    VIEW *view;
    uint32 i, x, xy, xy0, xy1;
    sint32 prev_quads, quad_count, prev_stripes, stripe_count, prev_corners, corner_count, idx;
    sint32 xy2, xy3;
    sint32 y, top, right, connector_w;
    uint8 code;
    FUNCTION_MARKER(0x8004308C, "SCUS_942.40");
    if (interface_control.transition_ticks[4] < 0)
        for (i = 0; i < 6; ++i)
        {
            if (interface_lines[i].node)
                return interface_control.mode == 4;
        }
    if (!menu_frame.enabled)
    {
        if ((uint32)interface_control.transition_ticks[4] != 0xFFFFFFFF)
        {
            interface_control.transition_ticks[4] = -1;
            for (i = 0; i < 36; ++i)
            {
                hud_line = interface_lines + i;
                if (hud_line->node)
                    EGSDisplayDeletePoly(views.interface_view, hud_line);
            }
        }
        return opening;
    }
    prev_tick = interface_control.transition_ticks[4];
    if (!(uint8)interface_transition_advance(opening, &interface_control.transition_ticks[4]))
        return 0;
    prev_quads = (sint32)(30 * prev_tick) / 12;
    quad_count = (sint32)(30 * (uint32)interface_control.transition_ticks[4]) / 12;
    prev_stripes = (sint32)(26 * prev_tick) / 12;
    stripe_count = (sint32)(26 * (uint32)interface_control.transition_ticks[4]) / 12;
    prev_corners = 2 * prev_tick;
    corner_count = 2 * (uint32)interface_control.transition_ticks[4];
    if ((sint32)(uint32)interface_control.transition_ticks[4] <= 0)
    {
        if (opening)
        {
            EGSDisplayBuildLineF(interface_lines, 0xF060F0, 0x04000400, 0x04000400);
            for (i = 1; i < 36; ++i)
            {
                EGSDisplayBuildLineF(interface_lines + i, 0xB4645A, 0x04000400, 0x04000400);
            }
            if (!interface_lines[0].node)
                EGSDisplayAddPoly(views.interface_view, interface_lines);
            return opening;
        }
        if ((sint32)(uint32)interface_control.transition_ticks[4] < 0)
            return 0;
    }
    else if ((sint32)(uint32)interface_control.transition_ticks[4] >= 12 && (!opening || (sint32)(uint32)interface_control.transition_ticks[4] >= 13))
        return opening == 0;
    if (interface_panel_fill[0].node)
        interface_update_radar();
    quads = menu_frame.quads;
    lines = menu_frame.lines;
    if (opening)
    {
        points = frame_animation_points + prev_quads;
        quad = quads + prev_quads;
        line = lines + 2 * prev_quads;
        if (!quads[30].node)
        {
            EGSDisplayAddPoly(views.interface_view, quads + 30);
            fill_base = menu_frame.quads;
            fill_base[30].packet.f4.rgbc.rgbc = 0x28B46450;
            code = fill_base[30].packet.f4.rgbc.code;
            fill_base[30].packet.f4.rgbc.code = code | 2;
        }
        for (idx = prev_quads; idx < quad_count; ++idx)
        {
            xy2 = points[1][0];
            EGSDisplayBuildPoly4F(quad, 0xA0463C, points[0][0], points[0][1], xy2, points[1][1]);
            code = quad->packet.f4.rgbc.code;
            quad->depth = 6;
            quad->packet.f4.rgbc.code = code | 2;
            if (!quad->node)
                EGSDisplayAddPoly(views.interface_view, quad);
            ++quad;
            if (idx != 14)
            {
                EGSDisplayBuildLineF(line, 0xB4645A, points[0][0], xy2);
                node = line->node;
                line->depth = 5;
                if (!node)
                    EGSDisplayAddPoly(views.interface_view, line);
            }
            ++line;
            if (idx != 16)
            {
                EGSDisplayBuildLineF(line, 0xB4645A, points[0][1], points[1][1]);
                node = line->node;
                line->depth = 5;
                if (!node)
                    EGSDisplayAddPoly(views.interface_view, line);
            }
            ++line;
            ++points;
        }
        if (quad_count < 30)
        {
            xy3 = points[1][1];
            EGSDisplayBuildPoly4F(quad, 0xFFB478, points[0][0], points[0][1], points[1][0], xy3);
            view = views.interface_view;
            quad->depth = 6;
            EGSDisplayAddPoly(view, quad);
            EGSDisplayBuildLineF(line, 0xFFB478, points[0][1], xy3);
            view = views.interface_view;
            line->depth = 5;
            EGSDisplayAddPoly(view, line);
            ++line;
            EGSDisplayBuildLineF(line, 0xFFB478, points[0][1], xy3);
            view = views.interface_view;
            line->depth = 5;
            EGSDisplayAddPoly(view, line);
        }
        frame_animation_labels(quad_count, 1);
        if (!interface_lines[2].node)
            EGSDisplayAddPoly(views.interface_view, interface_lines + 2);
        lines = menu_frame.lines;
        interface_lines[2].packet.line_f.p[0].xy = 0xFFA20023;
        packet = lines + prev_stripes + 60;
        connector_w = 78 * quad_count / 30;
        interface_lines[2].packet.line_f.p[1].xy = (uint16)(connector_w + 35) | 0xFFA20000;
        for (idx = prev_stripes; idx <= stripe_count; ++idx)
        {
            y = idx < 18 ? 10 * idx - 89 : 170 - 10 * idx;
            right = !idx ? 31 : idx < 18 ? 34 : idx == 18 ? 154 : 156;
            xy0 = frame_animation_point((idx < 7 ? -156 : idx == 7 ? -151 : idx < 18 ? -147 : idx == 18 ? 43 : idx < 25 ? 42 : 43), y);
            xy1 = frame_animation_point(right, y);
            if (idx == stripe_count)
            {
                if (stripe_count < 26)
                {
                    EGSDisplayBuildLineF(packet, 0xF0B478, (sint32)xy0, (sint32)xy1);
                    view = views.interface_view;
                    packet->depth = 5;
                    EGSDisplayAddPoly(view, packet);
                }
            }
            else
            {
                EGSDisplayBuildLineF(packet, 0x8C3C46, (sint32)xy0, (sint32)xy1);
                code = packet->packet.line_f.rgbc.code;
                packet->depth = 5;
                packet->packet.line_f.rgbc.code = code | 2;
                if (!packet->node)
                    EGSDisplayAddPoly(views.interface_view, packet);
            }
            ++packet;
        }
        lines = menu_frame.lines;
        packet = lines + prev_stripes + 86;
        for (idx = prev_stripes; idx <= stripe_count; ++idx)
        {
            x = idx < 16 ? 12 * (uint32)idx - 151 : 12 * (uint32)idx - 148;
            top = !idx ? -94 : idx < 15 ? -95 : idx == 15 ? -91 : idx == 16 ? -82 : idx < 25 ? -85 : -84;
            xy0 = frame_animation_point(x, (!idx ? -20 : idx < 15 ? 88 : idx == 15 ? 86 : idx == 16 ? -10 : idx < 25 ? -5 : -9));
            xy1 = frame_animation_point(x, top);
            if (idx == stripe_count)
            {
                if (stripe_count < 26)
                {
                    EGSDisplayBuildLineF(packet, 0xF0B478, (sint32)xy0, (sint32)xy1);
                    view = views.interface_view;
                    packet->depth = 5;
                    EGSDisplayAddPoly(view, packet);
                }
            }
            else
            {
                EGSDisplayBuildLineF(packet, 0x8C3C46, (sint32)xy0, (sint32)xy1);
                code = packet->packet.line_f.rgbc.code;
                packet->depth = 5;
                packet->packet.line_f.rgbc.code = code | 2;
                if (!packet->node)
                    EGSDisplayAddPoly(views.interface_view, packet);
            }
            ++packet;
        }
        corner_lines = menu_frame.lines + MENU_FRAME_FIRST_CORNER;
        packet = corner_lines + prev_corners;
        for (idx = prev_corners; idx < corner_count; ++idx)
        {
            EGSDisplayAddPoly(views.interface_view, packet);
            ++packet;
        }
        if (idx < 12)
        {
            packet = corner_lines + idx;
            xy = packet->packet.line_f.p[0].xy;
            interface_lines[0].packet.line_f.p[0].xy = xy;
            xy = packet->packet.line_f.p[1].xy;
            interface_lines[0].packet.line_f.p[1].xy = xy;
            return 1;
        }
        EGSDisplayDeletePoly(views.interface_view, interface_lines);
        return 1;
    }
    quad = quads + quad_count;
    line = lines + 2 * quad_count;
    if (quads[30].node)
        EGSDisplayDeletePoly(views.interface_view, quads + 30);
    for (idx = quad_count; idx < prev_quads; ++idx)
    {
        if (quad->node)
            EGSDisplayDeletePoly(views.interface_view, quad);
        if (line->node)
            EGSDisplayDeletePoly(views.interface_view, line);
        ++line;
        if (line->node)
            EGSDisplayDeletePoly(views.interface_view, line);
        ++line;
        ++quad;
    }
    frame_animation_labels(quad_count, 0);
    connector_w = 78 * quad_count / 30;
    if (connector_w > 0)
    {
        interface_lines[2].packet.line_f.p[0].xy = 0xFFA20023;
        interface_lines[2].packet.line_f.p[1].xy = (uint16)(connector_w + 35) | 0xFFA20000;
    }
    else if (interface_lines[2].node)
        EGSDisplayDeletePoly(views.interface_view, interface_lines + 2);
    lines = menu_frame.lines;
    packet = lines + stripe_count + 60;
    for (idx = stripe_count; idx < prev_stripes; ++idx)
    {
        EGSDisplayDeletePoly(views.interface_view, packet);
        ++packet;
    }
    lines = menu_frame.lines;
    packet = lines + stripe_count + 86;
    for (idx = stripe_count; idx < prev_stripes; ++idx)
    {
        EGSDisplayDeletePoly(views.interface_view, packet);
        ++packet;
    }
    lines = menu_frame.lines;
    packet = lines + MENU_FRAME_FIRST_CORNER + corner_count;
    for (idx = corner_count; idx < prev_corners; ++idx)
    {
        EGSDisplayDeletePoly(views.interface_view, packet);
        ++packet;
    }
    if (interface_lines[0].node)
        EGSDisplayDeletePoly(views.interface_view, interface_lines);
    return 1;
}
