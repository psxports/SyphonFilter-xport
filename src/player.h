#ifndef PLAYER_H
#define PLAYER_H

#include "xport.h"

typedef struct PLAYER_ACTION
{
    sint32 press_event;
    sint32 release_event;
    uint8 edge_only;
    uint32 press_delay;
    uint32 press_ticks;
    sint16 release_delay;
} PLAYER_ACTION;

typedef struct
{
    PLAYER_ACTION actions[128];
    PLAYER_ACTION *active;
} PLAYER_ACTIONS;

extern PLAYER_ACTIONS player_actions;

sint32 player_actions_build_mode0(void);
uint32 player_actions_copy_mode1(void);
sint32 player_actions_copy_mode3(void);
sint32 player_actions_build_mode2(void);
uint32 player_actions_build_mode6(void);
sint32 player_actions_copy_mode7(void);

struct GAME_OBJECT;
void actor_grab_edge(struct GAME_OBJECT *actor);
void PlayerEdgeGrabCASAnimCB(sint16 identity, uint32 event, uint32 variant);

sint32 PlayerClimbDownCAS(sint16 identity);

void PlayerUseCAS(sint32 actor_id, sint32 event);

sint32 PlayerShootCASAnimCB(sint16 identity);
sint32 PlayerReloadCAS(sint16 identity, sint32 event);

uint32 PlayerOpenDoorCASAnimCB(sint16 identity, uint32 event);

#include "render.h"

enum
{
    PLAYER_DEMO_CAPACITY = 4096 / 6,
    PLAYER_DEMO_INDICATOR_GLYPHS = 5
};

enum
{
    PLAYER_DEMO_LEVEL_COUNT = 2
};

typedef struct
{
    sint8 axis[3];
    uint16 buttons;
} PLAYER_DEMO_FRAME;

typedef struct
{
    uint8 active;
    uint8 window;
    uint16 marker;
    uint8 visible;
    uint32 cursor;
    uint32 level_idx;
    uint32 frame_count;
    PLAYER_DEMO_FRAME frames[PLAYER_DEMO_CAPACITY];
    SPRITE glyphs[PLAYER_DEMO_INDICATOR_GLYPHS];
} PLAYER_DEMO;

extern PLAYER_DEMO player_demo;
extern const uint32 player_demo_levels[PLAYER_DEMO_LEVEL_COUNT];

void player_demo_clear(void);
void player_demo_load(const char *filename);
const PLAYER_DEMO_FRAME *player_demo_frame(uint32 cursor);

sint32 demo_blink(void);

sint32 demo_hide(void);

#include "common.h"
#include "pad.h"
#include "object.h"

typedef struct
{
    uint32 x_routes;
    uint32 z_routes;
    VEC4 vec;
} PLAYER_INPUT_SOURCE;

typedef struct
{
    VEC4 raw;
    VEC4 dir;
    sint32 mag;
    sint32 src[2];
} PLAYER_INPUT_VECTOR;

typedef struct
{
    uint8 initialized;
    uint32 actor_idx;
    uint32 mode;
    uint32 prev_mode;
    uint8 disabled;
    uint8 pause_blocked;
    uint16 prev_buttons;
    uint32 block_ticks;
    uint8 until_neutral;
    uint8 modifier_held;
    uint8 strafe_held[2];
    uint32 strafe_mode;
    uint32 inverse_buttons[9];
    uint16 weapon_prev_buttons;
    uint16 skip_ticks;
    PLAYER_INPUT_SOURCE sources[4];
    PLAYER_INPUT_VECTOR vectors[4];
    VEC4 camera_rate;
    sint32 turn_countdown;
    uint32 prev_retreat_mode;
    uint32 retreat_mode;
    uint32 prev_strafe_class;
    uint32 strafe_class;
    uint32 dir_action;
    sint32 lens_step;
    sint32 look_ticks;
    uint32 move_mode_ticks;
    uint8 look_y_mode;
} PLAYER_INPUT_STATE;

extern const VEC4 player_input_zero_vector;
extern PLAYER_INPUT_STATE player_input;

sint32 GameSysJoystickSetMode(sint32 mode);
sint32 GameSysJoystickGetMode(void);

void GameSysJoystickInit(void);

sint32 JoystickGobjIsInPureStrafe(GAME_OBJECT *actor);
sint32 JoystickGobjIsInFullRetreat(GAME_OBJECT *actor);

sint32 JoystickGobjShouldCollideWithEdges(GAME_OBJECT *actor);
uint32 JoystickGetFlightControls(void);
void JoystickSetFlightControls(sint8 enabled);
sint32 JoystickDeactivate(void);
void JoystickActivate(void);
void player_input_block_pause(sint8 blocked);
void JoystickDirInputDeactivate(uint32 ticks, sint8 until_neutral);

void input_poll(void);

uintptr JoystickGobjTeleport_ByXZLookAtPoint(GAME_OBJECT *actor, const VEC3 *pos, const VEC3 *dir, uint32 twist);

void player_turn_direction(void);

#include "weapon.h"

typedef struct CAMERA CAMERA;

/* level-header actor index, not an actor pointer */
extern uint32 player_actor_index;

typedef struct
{
    VEC3 pos;
    uint32 enabled;
} PLAYER_POSITION_OVERRIDE;

extern PLAYER_POSITION_OVERRIDE player_pos_override;
void LOSOverride(const VEC3 *pos);
extern uint32 player_weapon_kind;
extern uint32 player_weapon_mask;

typedef struct
{
    uint8 trigger_ready;
    uint32 burst; /* shot count, plus 100 after trigger release */
    uint32 fire_tick;
    uint32 streak; /* signed hit/miss counter */
    uint8 shot_phase;
} PLAYER_FIRE_STATE;

extern PLAYER_FIRE_STATE player_fire;
extern uint8 player_burning_phase;

typedef struct
{
    uint32 captured;
    uint8 contact;
    uint8 capture_fire_blocked;
    uint16 event;
    sint16 target;
} PLAYER_INTERACTION_STATE;

extern PLAYER_INTERACTION_STATE player_interaction;

typedef struct
{
    uint32 mode;
    uint32 requests;
    uint32 saved_sniper_projection;
    uint32 saved_game_projection;
    uint8 allowed;
    uint8 displayed;
} PLAYER_AIM_STATE;

extern PLAYER_AIM_STATE player_aim;
uint32 player_weapon_bit(uint32 kind);

typedef struct
{
    uint16 reserve, loaded;
} PLAYER_AMMO;

typedef struct
{
    uint32 weapon_kind, weapon_mask;
    PLAYER_AMMO ammo[WEAPON_PROFILE_COUNT];
    uint16 health, energy;
} PLAYER_EQUIPMENT_SNAPSHOT;

extern PLAYER_AMMO player_ammo[WEAPON_PROFILE_COUNT];
extern PLAYER_EQUIPMENT_SNAPSHOT player_checkpoint;
extern PLAYER_EQUIPMENT_SNAPSHOT player_level_start;
PLAYER_AMMO *player_ammo_at(uint32 kind);
void WeaponGetRounds(sint32 kind, uint32 *out_loaded, uint32 *out_reserve);

sint32 PlayerReinit(void);

sint32 WeaponAddAmmo(sint32 kind, sint32 rounds);
sint32 WeaponReload(sint32 kind);

sint32 WeaponHasMaxAmmo(uint32 kind);
sint32 PlayerChangeSniperWpnCAS(sint16 identity);
sint32 SniperSetMode(uint8 command);
CAMERA *SniperGetCam(void);
sint32 SniperSetupCamera(void);
sint32 WeaponAdd(sint32 kind, sint32 rounds);

uint32 checkpoint_reset(void);

uint32 SavePlayerRestore(void);

uint32 aim_cancel(void);

#endif
