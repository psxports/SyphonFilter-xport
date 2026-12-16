#ifndef MISSION_H
#define MISSION_H

#include "xport.h"
#include "text.h"

typedef struct
{
    const char *headings[3];
    uint32 paragraph_count;
    const char *const *paragraphs;
} MISSION_BRIEFING;

enum
{
    MISSION_BRIEFING_LEVEL_COUNT = 21
};

extern const MISSION_BRIEFING *const mission_briefings[MISSION_BRIEFING_LEVEL_COUNT];
extern const MISSION_BRIEFING chopper_updated_briefing;
extern const MISSION_BRIEFING cave_updated_briefing;
extern const MISSION_BRIEFING *mission_briefing_active;
extern const char mission_loading_prompt[];
extern const char mission_briefing_updated_text[];
extern TEXT_GLYPH_BUFFER mission_loading_text;
extern uint16 mission_loading_prompt_handle;
void mission_loading_module_reset(void);
void mission_loading_text_begin(void);
void mission_briefing_display_loading(void);
void loading_update(void);

sint32 loading_transition(uint8 enabled);

sint32 loading_marker(sint16 offset);

#include "timer.h"
#include "runtime.h"

extern const char mission_objective_added_text[];
extern const char mission_level_alerted_text[];
extern const char mission_failure_text[];
extern const char mission_checkpoint_text[];
extern const char mission_objectives_incomplete_text[];

typedef struct
{
    uint16 text_handle;
    uint8 objective_pending;
    uint32 objective_tick;
} MISSION_CONTACT_NOTICE;

extern MISSION_CONTACT_NOTICE mission_contact_notice;

uint32 LevelObjectiveAdd(uint32 objective, sint16 actor_id, uint32 fallback);

void LevelRemoveContactMeiXingMsgForRadio(void);

uint32 StringContactMeiXingMsg(void);

typedef const char *(*OBJECTIVE_INSTRUCTION_CALLBACK)(void);

OBJECTIVE_INSTRUCTION_CALLBACK objective_on_instruction(OBJECTIVE_INSTRUCTION_CALLBACK callback);
uint32 LevelAddingObjectiveInstruction(void);

typedef struct
{
    uint32 count;
    const char *const *names;
} MISSION_OBJECTIVE_TEXTS;

typedef struct
{
    MISSION_OBJECTIVE_TEXTS objectives;
    MISSION_OBJECTIVE_TEXTS conditions;
} MISSION_OBJECTIVE_CONFIG;

typedef struct
{
    uint32 count;
    const char **names;
} MISSION_OBJECTIVE_NAMES;

typedef struct
{
    MISSION_OBJECTIVE_NAMES objectives;
    MISSION_OBJECTIVE_NAMES conditions;
    uint32 objectives_completed;
    uint32 objectives_failed;
    uint32 objectives_active;
    uint32 objectives_new;
    uint32 conditions_failed;
    uint32 conditions_active;
} MISSION_OBJECTIVE_STATE;

extern const MISSION_OBJECTIVE_CONFIG baseext_objective_configs[2];
extern const MISSION_OBJECTIVE_CONFIG catacomb_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG cave_objective_configs[2];
extern const MISSION_OBJECTIVE_CONFIG chopper_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG levspec_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG museum_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG museum2_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG park_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG park2_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG subway_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG subway2_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG subway3_objective_configs[1];
extern const MISSION_OBJECTIVE_CONFIG whouse_objective_configs[2];

enum
{
    MISSION_OBJECTIVE_TEXT_CAPACITY = 128
};

extern MISSION_OBJECTIVE_STATE *mission_objectives_active;
extern MISSION_OBJECTIVE_STATE baseext_objective_states[2];
extern MISSION_OBJECTIVE_STATE catacomb_objective_states[1];
extern MISSION_OBJECTIVE_STATE cave_objective_states[2];
extern MISSION_OBJECTIVE_STATE chopper_objective_states[1];
extern MISSION_OBJECTIVE_STATE levspec_objective_states[1];
extern MISSION_OBJECTIVE_STATE museum_objective_states[1];
extern MISSION_OBJECTIVE_STATE museum2_objective_states[1];
extern MISSION_OBJECTIVE_STATE park_objective_states[1];
extern MISSION_OBJECTIVE_STATE park2_objective_states[1];
extern MISSION_OBJECTIVE_STATE subway_objective_states[1];
extern MISSION_OBJECTIVE_STATE subway2_objective_states[1];
extern MISSION_OBJECTIVE_STATE subway3_objective_states[1];
extern MISSION_OBJECTIVE_STATE whouse_objective_states[2];

extern char objective_cardkey_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
extern char objective_target_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
extern char baseext_fuel_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
extern char baseext_missile_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
extern char levspec_scientist_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
extern char levspec_subject_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
extern char whouse_carrier_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
extern char park_bomb_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];

void mission_objectives_module_reset(GAME_MODULE_ID module);
uint32 mission_objectives_restore(MISSION_OBJECTIVE_STATE *objectives, uint32 *timer_ret);
sint32 objective_remaining_text(char *dst, const char *format, const char *unit, const char *detail, uint32 completed, uint32 total);

void baseext_objectives_reset(void);
void levspec_objectives_reset(void);
void whouse_objectives_reset(void);
void park_objectives_reset(void);
void park_actor_reset(void);
void subway2_actor_reset(void);
void subway2_module_reset(void);
void subway3_actor_reset(void);
void subway3_trains_reset(void);

sint32 LevelMissionCtrMsg(const char *text, sint32 duration);
uint32 LevelMissionFailed(sint16 id, sint32 voice, uint8 objective);

uint32 objectives_report(void);
uint32 LevelObjectiveComplete(uint32 objective);

uint32 StringMissionCompletedMsg(void);
uint32 objective_interaction_message(const char *format, uint32 count);
sint32 objective_messages_init(void);

uint32 LevelDoEOL(uint32 force);
sint32 mission_stop(void);
void failure_request(void);

uint32 mission_warning(sint16 id);

uint32 mission_fail(sint16 id, uint32 voice, uint8 objective);

uint32 GameSysEOL(void);

extern const TIMER_CALLBACK level_advance_timer;

sint32 PlayerConfirmOrders(void);

#endif
