#ifndef INTERFACE_H
#define INTERFACE_H

#include "xport.h"

enum
{
    INTERFACE_MODE_COUNT = 8
};

typedef struct
{
    uint32 mode;
    uint32 phase;
    uint8 needs_update;
    uint8 text_window;
    uint16 sniffer_text;
    sint32 transition_ticks[INTERFACE_MODE_COUNT];
} INTERFACE_CONTROL;

extern INTERFACE_CONTROL interface_control;

typedef struct
{
    uint32 ticks;
    uint32 pad_mode;
    uint32 weapon;
    uint8 changed;
} INTERFACE_WEAPON_SELECT_STATE;

extern INTERFACE_WEAPON_SELECT_STATE interface_weapon_select;

enum
{
    INTERFACE_DIAGNOSTIC_TEXT_COUNT = 4,
    INTERFACE_SCOPE_TEXT_COUNT = 4,
    INTERFACE_VIRAL_TEXT_COUNT = 3
};

extern const char *const interface_diagnostic_text[INTERFACE_DIAGNOSTIC_TEXT_COUNT];
extern const char *const interface_scope_text[INTERFACE_SCOPE_TEXT_COUNT];
extern const char *const interface_viral_text[INTERFACE_VIRAL_TEXT_COUNT];
extern const char interface_sniffer_prompt[];
extern const uint8 interface_mode_flags[8];

sint32 interface_transition_advance(uint32 enabled, sint32 *ticks);
sint32 InterfaceSetMode(sint32 mode);
sint32 InterfaceWeaponChange(void);
sint32 InterfaceWeaponSelect(uint8 active, sint32 dir);
sint32 InterfaceAnimate(void);
uint32 interface_update_random_countdown(void);
uint32 diagnostic_text(void);

uint32 InterfaceForceOff(void);

uint32 interface_tick(void);

sint32 InterfaceSetup(void);

#include "render.h"

enum
{
    INTERFACE_COUNTDOWN_GLYPHS = 8
};

typedef uint32 (*COUNTDOWN_COMPLETION)(void);

typedef struct
{
    SPRITE glyphs[INTERFACE_COUNTDOWN_GLYPHS];
    uint32 ticks;
    uint32 limit;
    COUNTDOWN_COMPLETION completion;
    sint16 deferred_start;
    sint16 deferred_limit;
    COUNTDOWN_COMPLETION deferred_completion;
    uint16 text;
    uint32 colour_phase;
    uint32 enabled;
    uint32 fraction_digit;
} INTERFACE_COUNTDOWN;

extern INTERFACE_COUNTDOWN interface_countdown;

uint32 countdown_update(void);
uint32 InterfaceStartCountdown(sint16 start, sint16 limit, COUNTDOWN_COMPLETION callback);

void InterfaceStartCountdownAfterGameCam(sint16 start, sint16 limit, COUNTDOWN_COMPLETION callback);
sint32 countdown_start(void);

sint16 GetStereoMode(void);
uint32 InterfaceCountdownAbort(void);
void InterfaceCountdownReset(uint32 ticks);

#include "common.h"

typedef struct
{
    RENDER_PRIMITIVE quad;
    VEC3 pos;
    sint32 id;
    uint8 enabled;
} INTERFACE_INDICATOR;

extern INTERFACE_INDICATOR interface_indicator;

sint32 InterfaceViralRadarInit(void);
uint32 InterfaceAddBomb(sint32 id);
uint32 InterfaceDeleteBomb(void);
sint32 interface_update_indicator(const VECTOR *pos);
sint32 interface_sniffer_animate(uint8 active);
uintptr iInterfaceDoSniffer(void);

enum
{
    INTERFACE_LINES = 36
};

extern RENDER_PRIMITIVE interface_lines[INTERFACE_LINES];

void interface_lines_build(RENDER_PRIMITIVE *lines, sint32 count, sint32 colour, sint32 transparent);

enum
{
    INTERFACE_METER_QUADS = 4,
    INTERFACE_METER_LINES = 6,
    INTERFACE_METER_PAIRS = 3,
    INTERFACE_METER_TEXT_GLYPHS = 19,
    INTERFACE_METER_LABEL_COUNT = 3
};

typedef struct
{
    RENDER_PRIMITIVE quads[INTERFACE_METER_QUADS];
    RENDER_PRIMITIVE lines[INTERFACE_METER_LINES];
    SPRITE text_glyphs[INTERFACE_METER_TEXT_GLYPHS];
    uint16 text_handles[INTERFACE_METER_LABEL_COUNT];
} INTERFACE_METER;

extern INTERFACE_METER interface_meter;
sint8 interface_anchor(const void *visual);

typedef struct
{
    uint32 colour;
    sint16 x, y;
} INTERFACE_METER_STYLE;

extern const INTERFACE_METER_STYLE interface_meter_styles[INTERFACE_METER_QUADS];

sint32 interface_meter_update(void);

enum
{
    INTERFACE_PANEL_LINES = 4
};

extern RENDER_PRIMITIVE interface_panel_lines[INTERFACE_PANEL_LINES];
extern RENDER_PRIMITIVE interface_panel_fill[2];
extern RENDER_PRIMITIVE interface_panel_direction[2];
extern RENDER_PRIMITIVE interface_panel_wedge;
extern RENDER_PRIMITIVE interface_panel_outline[5];

typedef struct
{
    uint32 fill;
    uint32 outline;
    uint32 text;
} INTERFACE_PANEL_COLOURS;

extern INTERFACE_PANEL_COLOURS interface_panel_colours;
sint32 interface_panel_set_colours(sint32 fill, sint32 outline, sint32 text);
sint32 interface_panel_animate(uint32 enabled);

enum
{
    INTERFACE_RADAR_SLOTS = 6
};

typedef struct INTERFACE_NPC_RESULT INTERFACE_NPC_RESULT;
typedef INTERFACE_NPC_RESULT (*INTERFACE_NPC_CALLBACK)(sint16 id);

typedef enum
{
    INTERFACE_NPC_RESULT_SCALAR,
    INTERFACE_NPC_RESULT_CALLBACK
} INTERFACE_NPC_RESULT_KIND;

struct INTERFACE_NPC_RESULT
{
    INTERFACE_NPC_RESULT_KIND kind;

    union
    {
        sint32 scalar;
        INTERFACE_NPC_CALLBACK callback;
    } value;
};

typedef enum
{
    INTERFACE_CHARACTER_LIAN_XING,
    INTERFACE_CHARACTER_PHAGAN,
    INTERFACE_CHARACTER_ARAMOV,
    INTERFACE_CHARACTER_RHOEMER,
    INTERFACE_CHARACTER_NAME_COUNT
} INTERFACE_CHARACTER_NAME;

typedef struct
{
    RENDER_PRIMITIVE marker;
    RENDER_PRIMITIVE glow;
    sint16 id;
    sint32 threat;
} INTERFACE_RADAR_SLOT;

typedef struct
{
    RENDER_PRIMITIVE heading;
    RENDER_PRIMITIVE chase;
    VEC3 target;
    INTERFACE_RADAR_SLOT slots[INTERFACE_RADAR_SLOTS];
    RENDER_PRIMITIVE selected;
    const char *primary_label;
    const char *secondary_label;
    INTERFACE_NPC_CALLBACK add_callback;
    sint16 axis_scale[2];
    uint32 visibility_weight;
    uint8 enabled;
} INTERFACE_RADAR;

extern INTERFACE_RADAR interface_radar;
extern const char *const interface_character_names[INTERFACE_CHARACTER_NAME_COUNT];
INTERFACE_NPC_CALLBACK InterfaceSetAddLevelSpecificNPCCallback(INTERFACE_NPC_CALLBACK callback);
INTERFACE_NPC_RESULT InterfaceAddNPC(sint32 id);
sint32 InterfaceRemoveNPC(sint32 id);

INTERFACE_RADAR_SLOT *interface_radar_slot(sint32 idx);

sint32 InterfaceSetRadarWorldRadius(sint32 radius);
sint32 interface_update_radar(void);

uint32 iInterfaceRadarRemove(void);

uintptr iInterfaceRadarAdd(void);

uint32 InterfaceRadarIsOn(void);

typedef struct
{
    uint32 scale;
    VEC3S pos;
    sint16 mode;
} INTERFACE_RETICLE;

extern INTERFACE_RETICLE interface_reticle;
const HD_CURSOR *interface_cursor_history(const void *visual);

uintptr iDeleteTargetCursor(void);

sint32 reticle_update(void);

enum
{
    INTERFACE_ICON_GROUP_COUNT = 23,
    INTERFACE_CAROUSEL_GROUP_COUNT = 7,
    INTERFACE_VERTICAL_DIRECTION_COUNT = 5,
    INTERFACE_HORIZONTAL_DIRECTION_COUNT = 8
};

enum
{
    INTERFACE_AMMO_GLYPH_COUNT = 6
};

typedef struct
{
    uint8 first, count;
} INTERFACE_ICON_DEFINITION;

typedef struct
{
    SPRITE_GROUP icons[INTERFACE_ICON_GROUP_COUNT];
    SPRITE_GROUP carousel[INTERFACE_CAROUSEL_GROUP_COUNT];
    SPRITE cursor;
    SPRITE ammo_glyphs[INTERFACE_AMMO_GLYPH_COUNT];
    uint16 ammo_text;
    SPRITE *vertical_dir;
    SPRITE *horizontal_dir;
} INTERFACE_SPRITES;

extern INTERFACE_SPRITES interface_sprites;
void interface_require_icon_group(uint32 idx);
const INTERFACE_ICON_DEFINITION *interface_icon_definition(uint32 idx);
uint32 interface_carousel_build(uint32 weapon);
uint32 interface_carousel_clear(void);
uint32 interface_carousel_move(uint32 weapon, sint32 dir);

uint32 interface_dir_setup(sint32 mode);
uint32 interface_dir_clear(void);
uint32 interface_dir_animate(uint32 tick);
sint32 InterfaceSetSniperDoodads(sint32 pitch, sint32 yaw, sint32 proj);

sint32 InterfaceWeaponDisplayUpdate(void);

sint32 WeaponMakeRoundsString(uint16 marker, sint32 kind);

enum
{
    INTERFACE_WINDOW_QUADS = 26,
    INTERFACE_WINDOW_TRIANGLES = 2
};

typedef struct
{
    RENDER_PRIMITIVE quads[INTERFACE_WINDOW_QUADS];
    RENDER_PRIMITIVE triangles[INTERFACE_WINDOW_TRIANGLES];
} INTERFACE_WINDOW;

extern INTERFACE_WINDOW interface_window;
extern const PSX_RECT interface_scope_bounds;

uint32 interface_scope_animate(uint32 enabled);
sint32 interface_side_panel_animate(uint32 enabled);

#endif
