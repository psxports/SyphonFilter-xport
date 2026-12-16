#ifndef LEVEL_H
#define LEVEL_H

#include "xport.h"

typedef enum
{
    LEVEL_NOTIFICATION_INDEX_RESULT,
    LEVEL_NOTIFICATION_WORD_RESULT,
    LEVEL_NOTIFICATION_INDEX,
    LEVEL_NOTIFICATION_INDEX_INTPTR
} LEVEL_NOTIFICATION_KIND;

typedef struct
{
    LEVEL_NOTIFICATION_KIND kind;

    union
    {
        uint32 (*index_result)(sint16 id);
        uint32 (*word_result)(uint32 id);
        void (*index)(sint16 id);
        intptr (*index_intptr)(sint16 id);
    } call;
} LEVEL_OBJECT_NOTIFICATION;

typedef enum
{
    LEVEL_INITIALIZER_NO_PHASE,
    LEVEL_INITIALIZER_PHASE
} LEVEL_INITIALIZER_KIND;

typedef struct
{
    LEVEL_INITIALIZER_KIND kind;

    union
    {
        uint32 (*no_phase)(void);
        uint32 (*phase)(uint32 phase);
    } invoke;
} LEVEL_INITIALIZER;

extern const LEVEL_INITIALIZER subway_level_initializer;
extern const LEVEL_INITIALIZER subway2_level_initializer;
extern const LEVEL_INITIALIZER subway3_level_initializer;
extern const LEVEL_INITIALIZER park_level_initializer;
extern const LEVEL_INITIALIZER park2_level_initializer;
extern const LEVEL_INITIALIZER museum_level_initializer;
extern const LEVEL_INITIALIZER museum2_level_initializer;
extern const LEVEL_INITIALIZER baseext_level_initializer;
extern const LEVEL_INITIALIZER bunker_level_initializer;
extern const LEVEL_INITIALIZER chopper_level_initializer;
extern const LEVEL_INITIALIZER baseext2_level_initializer;
extern const LEVEL_INITIALIZER church_level_initializer;
extern const LEVEL_INITIALIZER catacomb_level_initializer;
extern const LEVEL_INITIALIZER whouse_level_initializer;
extern const LEVEL_INITIALIZER whouse2_level_initializer;
extern const LEVEL_INITIALIZER inwhouse_level_initializer;
extern const LEVEL_INITIALIZER cave_level_initializer;
extern const LEVEL_INITIALIZER cave2_level_initializer;
extern const LEVEL_INITIALIZER silo_level_initializer;

typedef uint32 (*LEVEL_END_CALLBACK)(void);

extern LEVEL_END_CALLBACK level_end_callback;
LEVEL_END_CALLBACK LevelSetEOLCallback(LEVEL_END_CALLBACK callback);

extern const LEVEL_OBJECT_NOTIFICATION baseext_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION catacomb_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION cave_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION cave_silo_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION levspec_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION museum_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION museum2_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION park_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION subway_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION subway2_object_notification;
extern const LEVEL_OBJECT_NOTIFICATION whouse_object_notification;

void level_object_notification_set(const LEVEL_OBJECT_NOTIFICATION *notification);
void level_object_notification_send(sint16 id);

typedef enum
{
    LEVEL_COMPLETION_UNSIGNED,
    LEVEL_COMPLETION_SIGNED
} LEVEL_COMPLETION_KIND;

typedef struct
{
    LEVEL_COMPLETION_KIND kind;

    union
    {
        uint32 (*unsigned_call)(void);
        sint32 (*signed_call)(void);
    } call;
} LEVEL_COMPLETION_CALLBACK;

const LEVEL_COMPLETION_CALLBACK *LevelSetObjectiveInstructionsCallback(const LEVEL_COMPLETION_CALLBACK *callback);
void level_completion_notify(void);

extern const LEVEL_COMPLETION_CALLBACK baseext_completion_callback;
extern const LEVEL_COMPLETION_CALLBACK shock_completion;
extern const LEVEL_COMPLETION_CALLBACK cave_completion_callback;
extern const LEVEL_COMPLETION_CALLBACK silo_completion_callback;
extern const LEVEL_COMPLETION_CALLBACK chopper_completion_callback;
extern const LEVEL_COMPLETION_CALLBACK park_completion_callback;
extern const LEVEL_COMPLETION_CALLBACK subway_completion_callback;
extern const LEVEL_COMPLETION_CALLBACK subway2_completion_callback;
extern const LEVEL_COMPLETION_CALLBACK subway3_completion_callback;
extern const LEVEL_COMPLETION_CALLBACK whouse_completion_callback;

typedef uint32 (*OBJECT_QUIP_CALLBACK)(sint16 id);
typedef void (*OBJECT_TRIGGER_CALLBACK)(uint8 enabled);

typedef enum
{
    OBJECT_AMBIENT_UNSIGNED,
    OBJECT_AMBIENT_SIGNED,
    OBJECT_AMBIENT_INDEX
} OBJECT_AMBIENT_KIND;

typedef struct
{
    OBJECT_AMBIENT_KIND kind;

    union
    {
        uint32 (*unsigned_call)(void);
        sint32 (*signed_call)(void);
        sint32 (*index)(sint16 id);
    } call;
} OBJECT_AMBIENT_CALLBACK;

typedef enum
{
    OBJECT_RESULT_INDEX,
    OBJECT_RESULT_WORD,
    OBJECT_RESULT_NO_ARGUMENT,
    OBJECT_RESULT_PAIR
} OBJECT_RESULT_KIND;

typedef struct
{
    OBJECT_RESULT_KIND kind;

    union
    {
        uint32 (*index)(sint16 id);
        uint32 (*word)(uint32 id);
        uint32 (*no_argument)(void);
        uint32 (*pair)(sint16 id, sint16 subject);
    } call;
} OBJECT_RESULT_CALLBACK;

typedef enum
{
    OBJECT_SETTING_WORD_RESULT,
    OBJECT_SETTING_POINTER_RESULT
} OBJECT_SETTING_KIND;

typedef struct
{
    OBJECT_SETTING_KIND kind;

    union
    {
        uint32 (*word_result)(sint16 id);
        uintptr (*pointer_result)(sint16 id);
    } call;
} OBJECT_SETTING_CALLBACK;

typedef struct
{
    OBJECT_QUIP_CALLBACK quip;
    const OBJECT_AMBIENT_CALLBACK *ambient;
    const OBJECT_SETTING_CALLBACK *setting;
    OBJECT_TRIGGER_CALLBACK trigger;
    const OBJECT_RESULT_CALLBACK *movie;
    const OBJECT_RESULT_CALLBACK *bomb;
    const OBJECT_RESULT_CALLBACK *key;
    const OBJECT_RESULT_CALLBACK *bomb_action;
} OBJECT_CALLBACKS;

extern OBJECT_CALLBACKS object_callbacks;
const OBJECT_RESULT_CALLBACK *object_on_bomb(const OBJECT_RESULT_CALLBACK *callback);
uint32 object_action_invoke(const OBJECT_RESULT_CALLBACK *callback, sint16 id, sint16 subject);
const OBJECT_RESULT_CALLBACK *PickupSetKeyCallback(const OBJECT_RESULT_CALLBACK *callback);
const OBJECT_RESULT_CALLBACK *UseSetBombCallback(const OBJECT_RESULT_CALLBACK *callback);

OBJECT_QUIP_CALLBACK ObjectSetQuipObjectCallback(OBJECT_QUIP_CALLBACK callback);
const OBJECT_AMBIENT_CALLBACK *ObjectSetAmbientSndIdxCallback(const OBJECT_AMBIENT_CALLBACK *callback);
const OBJECT_SETTING_CALLBACK *object_on_setting(const OBJECT_SETTING_CALLBACK *callback);
OBJECT_TRIGGER_CALLBACK object_on_trigger(OBJECT_TRIGGER_CALLBACK callback);
const OBJECT_RESULT_CALLBACK *ObjectSetMovieDoneCallback(const OBJECT_RESULT_CALLBACK *callback);

sint32 object_ambient_sound_index(const OBJECT_AMBIENT_CALLBACK *callback, sint16 id);
uint32 object_result_invoke(const OBJECT_RESULT_CALLBACK *callback, sint16 id);
void object_setting_invoke(const OBJECT_SETTING_CALLBACK *callback, sint16 id);

#include "file.h"
#include "animation.h"

typedef struct
{
    char *name;
    ANIMATION_RESOURCE *res;
} LEVEL_MODEL_VARIANT;

typedef struct
{
    uint32 classification;
    LEVEL_MODEL_VARIANT model[2];
} LEVEL_DEFINITION;

typedef struct
{
    LEVEL_DEFINITION *definitions;
    uint32 count;
} LEVEL_DEFINITION_TABLE;

typedef struct
{
    LEVEL_DEFINITION_TABLE table;
    uint32 idx;
} LEVEL_DEFINITION_REF;

LEVEL_DEFINITION_TABLE level_definition_table(void);
LEVEL_DEFINITION level_definition_read_from(LEVEL_DEFINITION_TABLE table, uint32 idx);
LEVEL_DEFINITION_REF level_definition_ref(uint32 idx);
LEVEL_DEFINITION level_definition_read_ref(LEVEL_DEFINITION_REF ref);
LEVEL_DEFINITION level_definition_read(uint32 idx);
void level_definition_set_model_resource(LEVEL_DEFINITION_REF ref, uint32 variant, ANIMATION_RESOURCE *res);
void level_definitions_load(const GAME_FILE_BUFFER *src, uint32 defs_offset, sint32 count);
void level_definitions_release(void);

#include "runtime.h"

typedef enum
{
    LEVEL_PATH_BIN,
    LEVEL_PATH_DAT,
    LEVEL_PATH_FOG,
    LEVEL_PATH_SLF,
    LEVEL_PATH_VLF,
    LEVEL_PATH_DLF,
    LEVEL_PATH_WORLD_MODELS,
    LEVEL_PATH_DEMO,
    LEVEL_PATH_SOL,
    LEVEL_PATH_EOL,
    LEVEL_PATH_MENU,
    LEVEL_PATH_VRAM,
    LEVEL_PATH_VRAM_ALT,
    LEVEL_PATH_COUNT
} LEVEL_PATH_KIND;

const char *level_directory_name(sint32 level);
GAME_MODULE_ID level_module_id(sint32 level);
void level_resource_path(char *path, uint32 capacity, LEVEL_PATH_KIND kind, sint32 level);

#include "hog.h"

/* encoded level BIN prefix */
typedef struct
{
    uint32 reserved;
    uint32 group_count;
    sint32 object_count;
    sint32 definition_count;
    uint32 definitions_offset;
    uint32 objects_offset;
    uint32 sectors_offset;
    uint32 player_idx;
    sint32 generator_count;
    uint32 generators_offset;
    uint32 sector_generators_offset;
} LEVEL_BINARY_HEADER;

typedef struct
{
    HOG_ARCHIVE *bundle;
    uint32 models_offset;
    uint32 animations_offset;
    uint32 terrain_offset;
    uint32 objects_offset;
    uint32 settings_offset;
    uint32 preload_count;
    uint8 preload_models[48];
    HOG_STREAM_HEADER *menu;
    HOG_ARCHIVE models;
    HOG_ARCHIVE animations;
    GAME_FILE_BUFFER binary;
    struct ANIMATION_RESOURCE *native_models;
    struct ANIMATION_RESOURCE *player_model;
} LEVEL_RESOURCE;

extern LEVEL_RESOURCE level_resource;

void level_models_reset(void);
void level_resource_attach(HOG_ARCHIVE *bundle);
HOG_ARCHIVE level_resource_archive(uint32 offset);
const LEVEL_BINARY_HEADER *level_binary_header(void);
uint32 level_binary_offset(const GAME_FILE_BUFFER *src, const uint8 *pos);
uint8 *level_binary_span(const GAME_FILE_BUFFER *src, uint32 offset, uint32 bytes, uint32 align);
const char *level_binary_string(const GAME_FILE_BUFFER *src, uint32 offset);
HOG_STREAM_HEADER *LevelGetMenuHogHeader(void);

#include "psx.h"

enum
{
    LEVEL_SETTINGS_BYTES = 2048,
    LEVEL_NEIGHBOUR_STRIDE = 15,
    LEVEL_NEIGHBOUR_ROWS = (LEVEL_SETTINGS_BYTES - 144) / LEVEL_NEIGHBOUR_STRIDE
};

typedef struct LEVEL_ZOOM_POINT
{
    uint32 pos[3];
    sint32 sector;
} LEVEL_ZOOM_POINT;

/* encoded data-only DAT record with one stable native owner */
typedef struct
{
    uint8 fog_enabled;
    uint8 fog_strength;
    sint16 fog_depth;
    CVECTOR fog_colour;
    uint8 flashlight_colour[3];
    uint8 sectors_per_block;
    LEVEL_ZOOM_POINT zoom[2];
    uint8 reserved0[32];
    sint16 aim_rate;
    sint16 lighting_radius[2];
    sint16 npc_limit;
    sint16 scrim[4];
    uint8 reserved1[28];
    uint8 pinned_models[16];
    sint32 sector_count;
    uint32 current_sector;
    uint8 neighbours[LEVEL_NEIGHBOUR_ROWS][LEVEL_NEIGHBOUR_STRIDE];
    uint8 file_tail[(LEVEL_SETTINGS_BYTES - 144) % LEVEL_NEIGHBOUR_STRIDE];
} LEVEL_SETTINGS;

extern LEVEL_SETTINGS level_settings;

const uint8 *level_sector_neighbours(sint32 sector);

uint32 LevelZoom(uint32 mode);
sint32 LevelSetupLights(void);

#include "common.h"
#include "frame.h"
#include "lighting.h"
#include "object.h"
#include "emd.h"
#include "collision.h"

typedef struct
{
    uint32 object_group_count;
    uint32 object_count;
    uint32 definition_count;
    uint32 terrain_generator_count;
    uint16 selected_level;
} LEVEL_METADATA;

extern LEVEL_METADATA level_metadata;
extern ANIMATION *level_current_sector_animation;
extern uint16 level_current_sector;

typedef struct
{
    char *name;
    CdlLOC position;
    uint8 block_count;
    uint8 sector_id;
    uint8 original_id;
    uint16 length;
} LEVEL_TERRAIN_FILE;

typedef struct
{
    STREAM_BUFFER destination;
    ANIMATION *animation;
    LEVEL_TERRAIN_FILE *file;
    uint32 sector;
    sint32 state;
} LEVEL_TERRAIN_CACHE_ENTRY;

typedef enum
{
    LEVEL_TERRAIN_EMPTY,
    LEVEL_TERRAIN_CACHED,
    LEVEL_TERRAIN_ACTIVE_EMPTY,
    LEVEL_TERRAIN_ACTIVE,
    LEVEL_TERRAIN_FLUSHED
} LEVEL_TERRAIN_RESOURCE_STATE;

struct LEVEL_TERRAIN_SECTOR
{
    ANIMATION *animation;
    STREAM_BUFFER pages[4];
    LEVEL_TERRAIN_RESOURCE_STATE resource_state;
    ANIMATION_TERRAIN_RESOURCE *res;
    COLLISION_GROUP collision;
};

typedef struct
{
    uint32 sectors_per_block;
    sint32 sector_count;
    uint32 cache_count;
    uint32 available_pages;
    uint32 reusable_pages;
    uint32 activation_tick;
    GAME_FILE_BUFFER page_buffer;
    GAME_FILE_BUFFER directory;
    LEVEL_TERRAIN_FILE *files;
    LEVEL_TERRAIN_CACHE_ENTRY *cache;
    LEVEL_TERRAIN_SECTOR *sectors;
} LEVEL_TERRAIN_STATE;

typedef struct
{
    sint16 identity;
    uint8 mode;
} LEVEL_ACTIVATION_REQUEST;

typedef struct
{
    LEVEL_ACTIVATION_REQUEST *requests;
    uint32 count;
    uint32 capacity;
    uint8 synchronous;
} LEVEL_ACTIVATION_QUEUE;

extern LEVEL_ACTIVATION_QUEUE level_activation;
void level_activation_release(void);

uint32 TerrainUpdateActivation(uint8 force);

extern LEVEL_TERRAIN_STATE level_terrain;
extern SECTOR_FACE_ACTIVITY level_sector_activity;
void level_terrain_bind_pages(const HOG_ARCHIVE *src, uint32 offset, uint64 bytes);
const HOG_HEADER *level_terrain_prepare_files(GAME_FILE_BUFFER directory);

typedef struct
{
    void *resource;
    void *saved;
} LEVEL_MEMORY;

extern LEVEL_MEMORY level_memory;

typedef struct
{
    uint32 total;
    uint32 recovered;
} LEVEL_PICKUP_PROGRESS;

extern LEVEL_PICKUP_PROGRESS level_pickup_progress;

typedef struct
{
    uint8 transition_requested;
    uint8 transition_started;
    uint8 failure_fade_started;
    uint32 saved_health;
    uint32 saved_capacity;
    uint8 failure_pending;
    uint8 failure_started;
    uint8 failure_voice_set;
    uint8 warning_played;
    uint32 failure_voice;
    uint32 failure_message_deadline;
    uint32 status_message_deadline;
} LEVEL_MISSION_STATE;

extern LEVEL_MISSION_STATE level_mission;

/* encoded mutable NPC node, separate from a track header and SVECTOR array */
typedef struct NPC_PATH_POINT
{
    sint16 position[3];
    uint16 flags;
    sint8 selector[3];
    uint8 reserved;
} NPC_PATH_POINT;

typedef struct
{
    uint8 *vertices;
} LEVEL_PATH_CURSOR;

extern LEVEL_PATH_CURSOR level_path_cursor;

typedef struct
{
    uint32 definition_index;
    uint32 flags;
    uint32 setting;
    uint8 *path;
    uint32 reference_id;
    FLASHLIGHT *flashlight;
    GAME_OBJECT *actor;
    OBJECT_PARAMETERS *parameters;
    FRAME frame;
} LEVEL_OBJECT_DESCRIPTOR;

typedef struct
{
    LEVEL_OBJECT_DESCRIPTOR *objects;
    OBJECT_PARAMETERS *parameters;
    uint32 count;
} LEVEL_OBJECT_TABLE;

LEVEL_OBJECT_TABLE level_object_table(void);
LEVEL_OBJECT_DESCRIPTOR *level_object_from(LEVEL_OBJECT_TABLE table, uint32 idx);
LEVEL_OBJECT_DESCRIPTOR *level_object_at(uint32 idx);
void level_objects_load(const GAME_FILE_BUFFER *src, uint32 objects_offset, sint32 count);
void level_objects_release(void);
void KeyDroppedByNPC(GAME_OBJECT *actor);
sint32 level_objects_create_actors(void);
void level_object_set_flags(LEVEL_OBJECT_DESCRIPTOR *desc, uint32 flags, uint32 mask);
void ObjectUpdateAmbientObjectSetting(uint32 id, sint32 kind);

typedef struct
{
    sint32 object_count;
    const LEVEL_OBJECT_DESCRIPTOR *const *objects;
    sint32 generator_count;
    const uint8 *generator_indices;
} LEVEL_SECTOR_GROUP;

const LEVEL_SECTOR_GROUP *level_sector_group(uint32 idx);

void level_sector_groups_load(const GAME_FILE_BUFFER *src, uint32 groups_offset, uint32 generators_offset, sint32 count);
void level_sector_groups_release(void);

typedef struct
{
    uint16 flags;
    uint16 actor_settings;
    uint8 path_count;
    uint8 model_count;
    NPC_PATH_POINT *const *paths;
    const uint8 *model_indices;
} LEVEL_TERRAIN_GENERATOR;

typedef struct
{
    uint32 enabled_count;
    uint16 initialized_count;
} LEVEL_GENERATOR_STATE;

extern LEVEL_GENERATOR_STATE level_generator_state;

LEVEL_TERRAIN_GENERATOR *level_terrain_generator(uint32 idx);
LEVEL_TERRAIN_GENERATOR *level_terrain_generator_first(void);
void level_terrain_generators_load(const GAME_FILE_BUFFER *src, uint32 generators_offset, sint32 count);
void level_terrain_generators_release(void);

sint32 GSActivateGameObject(GAME_OBJECT *actor);
uint32 GSDeactivateGameObject(GAME_OBJECT *actor);

uint32 FixupTerrain(void);

GAME_OBJECT *ObjectMatchToRefID(sint16 id, sint16 kind);

GAME_OBJECT *ObjectMatchToRefIDByCatID(sint16 id, sint16 kind);
sint32 ObjectInvisibleMatchToRefID(sint16 id, sint16 kind);
sint32 LevelGetGameObjectMatrix(sint32 id, MATRIX *matrix_ret);
sint32 LevelGetPathInfo(sint32 id, uint32 *setting_ret, uint8 **path_ret);

uint32 level_stream_tick(void);

sint32 TerrainZoom(const VEC3 *pos, sint32 sector_id);

sint32 TerrainZoomAndOrient(const VEC3 *pos, const VEC3 *dir, sint32 sector_id);

void TerrainStreamCallback(STREAM_REQUEST *request);

void terrain_relocate(uint32 sector_id);

sint32 TerrainGetSectorIdByName(const char *name_query);

uint32 LevelGetGameObjectStartPosition(sint32 id, VEC3 *pos_ret);

#endif
