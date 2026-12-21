#include "game.h"

#include "level.h"

#include <stdlib.h>

static const LEVEL_OBJECT_NOTIFICATION *object_notification;
LEVEL_END_CALLBACK level_end_callback;
OBJECT_CALLBACKS object_callbacks;

LEVEL_END_CALLBACK LevelSetEOLCallback(LEVEL_END_CALLBACK callback)
{
    LEVEL_END_CALLBACK prev = level_end_callback;
    FUNCTION_MARKER(0x8001745C, "SCUS_942.40");
    level_end_callback = callback;
    return prev;
}

void level_object_notification_set(const LEVEL_OBJECT_NOTIFICATION *notification)
{
    FUNCTION_MARKER(0x8002D2D8, "SCUS_942.40");
    object_notification = notification;
}

void level_object_notification_send(sint16 id)
{
    const LEVEL_OBJECT_NOTIFICATION *notification = object_notification;
    if (!notification)
        return;
    switch (notification->kind)
    {
        case LEVEL_NOTIFICATION_INDEX_RESULT:
            notification->call.index_result(id);
            return;
        case LEVEL_NOTIFICATION_WORD_RESULT:
            notification->call.word_result((uint32)(sint32)id);
            return;
        case LEVEL_NOTIFICATION_INDEX_INTPTR:
            notification->call.index_intptr(id);
            return;
        case LEVEL_NOTIFICATION_INDEX:
            notification->call.index(id);
            return;
        default:
            abort();
    }
}

static const LEVEL_COMPLETION_CALLBACK *completion_callback;

const LEVEL_COMPLETION_CALLBACK *LevelSetObjectiveInstructionsCallback(const LEVEL_COMPLETION_CALLBACK *callback)
{
    const LEVEL_COMPLETION_CALLBACK *prev = completion_callback;
    FUNCTION_MARKER(0x8001746C, "SCUS_942.40");
    completion_callback = callback;
    return prev;
}

void level_completion_notify(void)
{
    const LEVEL_COMPLETION_CALLBACK *callback = completion_callback;
    if (!callback)
        return;
    if (callback->kind == LEVEL_COMPLETION_SIGNED)
        callback->call.signed_call();
    else
        callback->call.unsigned_call();
}

OBJECT_QUIP_CALLBACK ObjectSetQuipObjectCallback(OBJECT_QUIP_CALLBACK callback)
{
    FUNCTION_MARKER(0x8002D2C8, "SCUS_942.40");
    OBJECT_QUIP_CALLBACK prev = object_callbacks.quip;
    object_callbacks.quip = callback;
    return prev;
}

const OBJECT_AMBIENT_CALLBACK *ObjectSetAmbientSndIdxCallback(const OBJECT_AMBIENT_CALLBACK *callback)
{
    FUNCTION_MARKER(0x8002D56C, "SCUS_942.40");
    const OBJECT_AMBIENT_CALLBACK *prev = object_callbacks.ambient;
    object_callbacks.ambient = callback;
    return prev;
}

const OBJECT_SETTING_CALLBACK *object_on_setting(const OBJECT_SETTING_CALLBACK *callback)
{
    FUNCTION_MARKER(0x8002D2E8, "SCUS_942.40");
    const OBJECT_SETTING_CALLBACK *prev = object_callbacks.setting;
    object_callbacks.setting = callback;
    return prev;
}

OBJECT_TRIGGER_CALLBACK object_on_trigger(OBJECT_TRIGGER_CALLBACK callback)
{
    FUNCTION_MARKER(0x8002D57C, "SCUS_942.40");
    OBJECT_TRIGGER_CALLBACK prev = object_callbacks.trigger;
    object_callbacks.trigger = callback;
    return prev;
}

const OBJECT_RESULT_CALLBACK *ObjectSetMovieDoneCallback(const OBJECT_RESULT_CALLBACK *callback)
{
    FUNCTION_MARKER(0x8002A3F4, "SCUS_942.40");
    const OBJECT_RESULT_CALLBACK *prev = object_callbacks.movie;
    object_callbacks.movie = callback;
    return prev;
}

sint32 object_ambient_sound_index(const OBJECT_AMBIENT_CALLBACK *callback, sint16 id)
{
    switch (callback->kind)
    {
        case OBJECT_AMBIENT_UNSIGNED:
            return (sint32)callback->call.unsigned_call();
        case OBJECT_AMBIENT_SIGNED:
            return callback->call.signed_call();
        case OBJECT_AMBIENT_INDEX:
            return callback->call.index(id);
        default:
            abort();
    }
}

uint32 object_result_invoke(const OBJECT_RESULT_CALLBACK *callback, sint16 id)
{
    switch (callback->kind)
    {
        case OBJECT_RESULT_INDEX:
            return callback->call.index(id);
        case OBJECT_RESULT_WORD:
            return callback->call.word((uint32)(sint32)id);
        case OBJECT_RESULT_NO_ARGUMENT:
            return callback->call.no_argument();
        default:
            abort();
    }
}

void object_setting_invoke(const OBJECT_SETTING_CALLBACK *callback, sint16 id)
{
    switch (callback->kind)
    {
        case OBJECT_SETTING_WORD_RESULT:
            callback->call.word_result(id);
            return;
        case OBJECT_SETTING_POINTER_RESULT:
            callback->call.pointer_result(id);
            return;
        default:
            abort();
    }
}

const OBJECT_RESULT_CALLBACK *UseSetBombCallback(const OBJECT_RESULT_CALLBACK *callback)
{
    FUNCTION_MARKER(0x8008DE18, "SCUS_942.40");
    const OBJECT_RESULT_CALLBACK *prev = object_callbacks.bomb;
    object_callbacks.bomb = callback;
    return prev;
}

const OBJECT_RESULT_CALLBACK *PickupSetKeyCallback(const OBJECT_RESULT_CALLBACK *callback)
{
    FUNCTION_MARKER(0x8008D624, "SCUS_942.40");
    const OBJECT_RESULT_CALLBACK *prev = object_callbacks.key;
    object_callbacks.key = callback;
    return prev;
}

uint32 object_action_invoke(const OBJECT_RESULT_CALLBACK *callback, sint16 id, sint16 subject)
{
    if (callback->kind == OBJECT_RESULT_PAIR)
        return callback->call.pair(id, subject);
    return object_result_invoke(callback, id);
}

const OBJECT_RESULT_CALLBACK *object_on_bomb(const OBJECT_RESULT_CALLBACK *callback)
{
    FUNCTION_MARKER(0x80091CF8, "SCUS_942.40");
    const OBJECT_RESULT_CALLBACK *prev = object_callbacks.bomb_action;
    object_callbacks.bomb_action = callback;
    return prev;
}

/* encoded definitions have unbound resource words before native model loading */
typedef struct
{
    uint32 classification;

    struct
    {
        uint32 name_offset;
        uint32 reserved_resource;
    } model[2];
} LEVEL_DEFINITION_FILE;

typedef struct
{
    uint32 offset;
    uint32 len;
    uint32 idx;
    uint32 variant;
} LEVEL_NAME_INPUT;

static LEVEL_DEFINITION_TABLE definitions;
static char **owned_names;
static uint32 owned_name_count;

static void definition_failure(const char *operation)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: level definitions: %s\n", operation));
    abort();
}

static int compare_name_inputs(const void *left, const void *right)
{
    const LEVEL_NAME_INPUT *a = left;
    const LEVEL_NAME_INPUT *b = right;
    return (a->offset > b->offset) - (a->offset < b->offset);
}

void level_definitions_release(void)
{
    for (uint32 idx = 0; idx < owned_name_count; ++idx)
    {
        free(owned_names[idx]);
    }
    free(owned_names);
    free(definitions.definitions);
    owned_names = NULL;
    owned_name_count = 0;
    definitions = (LEVEL_DEFINITION_TABLE){0};
}

/* import the serialized rows once; names retain shared and interior aliases */
void level_definitions_load(const GAME_FILE_BUFFER *src, uint32 defs_offset, sint32 count)
{
    LEVEL_DEFINITION_TABLE table = {0};
    LEVEL_NAME_INPUT *names;
    char **new_names;
    uint32 new_count = 0;
    uint32 name_count, cur_start = 0, cur_len = 0;
    char *cur_name = NULL;
    if (count <= 0)
    {
        level_definitions_release();
        return;
    }
    table.count = count;
    if (table.count > 0xFFFFFFFF / sizeof(LEVEL_DEFINITION_FILE))
        definition_failure("invalid input record span");
    const LEVEL_DEFINITION_FILE *rows = (const LEVEL_DEFINITION_FILE *)level_binary_span(src, defs_offset, (uint32)sizeof(*rows) * table.count, 4);
    if ((size_t)table.count > (size_t)-1 / sizeof(*table.definitions) || (size_t)table.count > (size_t)-1 / (2u * sizeof(*names)) || (size_t)table.count > (size_t)-1 / (2u * sizeof(*new_names)))
        definition_failure("allocation size overflow");
    name_count = 2 * table.count;
    table.definitions = malloc((size_t)table.count * sizeof(*table.definitions));
    names = malloc((size_t)name_count * sizeof(*names));
    new_names = malloc((size_t)name_count * sizeof(*new_names));
    if (!table.definitions || !names || !new_names)
        definition_failure("allocation failed");
    for (uint32 idx = 0; idx < table.count; ++idx)
    {
        const LEVEL_DEFINITION_FILE *row = &rows[idx];
        table.definitions[idx].classification = row->classification;
        for (uint32 variant = 0; variant < 2; ++variant)
        {
            LEVEL_NAME_INPUT *input = &names[2 * idx + variant];
            uint32 offset = row->model[variant].name_offset;
            const char *text = level_binary_string(src, offset);
            size_t len;
            if (!text)
                definition_failure("invalid model name span");
            len = strlen(text);
            if (len > 0xFFFFFFFF || len != 0 && len < 4u)
                definition_failure("invalid model name length");
            input->offset = offset;
            input->len = (uint32)len;
            input->idx = idx;
            input->variant = variant;
            if (row->model[variant].reserved_resource)
                definition_failure("prelinked model resource is not a native file reference");
            table.definitions[idx].model[variant].res = NULL;
        }
    }
    qsortPSX(names, name_count, sizeof(*names), compare_name_inputs);
    for (uint32 idx = 0; idx < name_count; ++idx)
    {
        LEVEL_NAME_INPUT *input = &names[idx];
        uint32 displacement = input->offset - cur_start;
        if (!cur_name || input->offset < cur_start || displacement > cur_len)
        {
            const char *text = level_binary_string(src, input->offset);
            cur_start = input->offset;
            cur_len = input->len;
            cur_name = malloc((size_t)cur_len + 1u);
            if (!cur_name)
                definition_failure("name allocation failed");
            memcpy(cur_name, text, (size_t)cur_len + 1u);
            new_names[new_count++] = cur_name;
            displacement = 0;
        }
        table.definitions[input->idx].model[input->variant].name = cur_name + displacement;
    }
    free(names);
    level_definitions_release();
    definitions = table;
    owned_names = new_names;
    owned_name_count = new_count;
}

LEVEL_DEFINITION_TABLE level_definition_table(void)
{
    return definitions;
}

LEVEL_DEFINITION level_definition_read_from(LEVEL_DEFINITION_TABLE table, uint32 idx)
{
    XASSERT(idx < table.count);
    if (idx >= table.count)
        definition_failure("record index outside current level");
    return table.definitions[idx];
}

LEVEL_DEFINITION level_definition_read(uint32 idx)
{
    return level_definition_read_from(level_definition_table(), idx);
}

LEVEL_DEFINITION_REF level_definition_ref(uint32 idx)
{
    return (LEVEL_DEFINITION_REF){.table = level_definition_table(), .idx = idx};
}

LEVEL_DEFINITION level_definition_read_ref(LEVEL_DEFINITION_REF ref)
{
    return level_definition_read_from(ref.table, ref.idx);
}

void level_definition_set_model_resource(LEVEL_DEFINITION_REF ref, uint32 variant, ANIMATION_RESOURCE *res)
{
    XASSERT(ref.idx < ref.table.count && variant < 2u);
    if (ref.idx >= ref.table.count || variant >= 2)
        definition_failure("model variant outside current level");
    ref.table.definitions[ref.idx].model[variant].res = res;
}

/* original level names: MAIN:80102D1C; overlay names: INIT:801545F4 */
static const char *const level_names[21] = {
    "SUBWAY", "SUBWAY2", "SUBWAY3", "PARK", "PARK2", "MUSEUM", "MUSEUM2", "BASEEXT", "BUNKER", "CHOPPER", "BASEEXT2", "CHURCH", "CHURCH2", "CATACOMB", "WHOUSE", "WHOUSE2", "INWHOUSE", "CAVE", "CAVE2", "SILO", "TRANSTUN",
};

static const GAME_MODULE_ID level_modules[21] = {
    GAME_MODULE_SUBWAY, GAME_MODULE_SUBWAY2, GAME_MODULE_SUBWAY3, GAME_MODULE_PARK, GAME_MODULE_PARK2, GAME_MODULE_MUSEUM, GAME_MODULE_MUSEUM2, GAME_MODULE_BASEEXT, GAME_MODULE_BASEEXT, GAME_MODULE_CHOPPER, GAME_MODULE_BASEEXT, GAME_MODULE_LEVSPEC, GAME_MODULE_LEVSPEC, GAME_MODULE_CATACOMB, GAME_MODULE_WHOUSE, GAME_MODULE_WHOUSE, GAME_MODULE_WHOUSE, GAME_MODULE_CAVE, GAME_MODULE_CAVE, GAME_MODULE_CAVE, GAME_MODULE_SUBWAY,
};

static const char *const level_path_formats[LEVEL_PATH_COUNT] = {
    "\\%s\\%s.BIN;1",
    "\\%s\\%s.DAT;1",
    "\\FOG\\%s.FOG;1",
    "\\%s\\SLF.RFF;1",
    "\\%s\\VLF.RFF;1",
    "\\%s\\DLF.RFF;1",
    "\\%s\\WLDEMD.HOG;1",
    "\\COMMON\\%s.DEM;1",
    "\\SOL\\%s",
    "\\EOL\\%s",
    "\\%s\\MENU.HOG;1",
    "\\%s\\VRAM%s.HOG;1",
    "\\%s\\VRAM%s.HOG;1",
};

const char *level_directory_name(sint32 level)
{
    if (level < 0 || level >= 21)
        abort();
    return level_names[level];
}

GAME_MODULE_ID level_module_id(sint32 level)
{
    if (level < 0 || level >= 21)
        abort();
    return level_modules[level];
}

void level_resource_path(char *path, uint32 capacity, LEVEL_PATH_KIND kind, sint32 level)
{
    const char *dir = level_directory_name(level);
    const char *suffix = NULL;
    sint32 len;
    if (!path || !capacity || (uint32)kind >= LEVEL_PATH_COUNT)
        abort();
    if (kind == LEVEL_PATH_VRAM)
        suffix = "";
    else if (kind == LEVEL_PATH_VRAM_ALT)
        suffix = "1";
    len = snprintf(path, capacity, level_path_formats[kind], dir, suffix ? suffix : dir);
    if (len < 0 || (uint32)len >= capacity)
        abort();
}

#include "hmd.h"

/* encoded DLF prefix */
typedef struct
{
    uint32 models_offset;
    uint32 animations_offset;
    uint32 terrain_offset;
    uint32 objects_offset;
    uint32 settings_offset;
    uint32 reserved0[6];
    uint32 working_header_offset;
    uint32 reserved1;
    uint32 preload_count;
    uint8 preload_models[48];
    uint32 menu_offset;
    uint32 reserved2[19];
} DLF_HEADER;

LEVEL_RESOURCE level_resource;

static void level_resource_input_failure(const char *operation)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: level file: %s\n", operation));
    abort();
}

void level_models_reset(void)
{
    hmd_damage_reset();
    hmd_selection = (HMD_SELECTION){0};
    level_resource.native_models = NULL;
    level_resource.player_model = NULL;
}

void level_resource_attach(HOG_ARCHIVE *bundle)
{
    if (!bundle || !bundle->data || bundle->size > bundle->capacity || bundle->size < sizeof(DLF_HEADER) || ((uintptr)bundle->data & 3u))
        level_resource_input_failure("invalid DLF prefix");
    const DLF_HEADER *prefix = (const DLF_HEADER *)bundle->data;
    if (prefix->models_offset > bundle->size || prefix->preload_count > sizeof(prefix->preload_models) || prefix->settings_offset > bundle->size || 2048 > bundle->size - prefix->settings_offset)
        level_resource_input_failure("invalid DLF resource fields");
    uint32 offset = prefix->working_header_offset;
    if ((offset & 3) || offset < sizeof(*prefix) || offset > bundle->size || sizeof(*prefix) > bundle->size - offset)
        level_resource_input_failure("invalid DLF working header");
    level_models_reset();
    level_resource.bundle = bundle;
    level_resource.models_offset = prefix->models_offset;
    level_resource.animations_offset = prefix->animations_offset;
    level_resource.terrain_offset = prefix->terrain_offset;
    level_resource.objects_offset = prefix->objects_offset;
    level_resource.settings_offset = prefix->settings_offset;
    level_resource.preload_count = prefix->preload_count;
    memcpy(level_resource.preload_models, prefix->preload_models, sizeof(level_resource.preload_models));
    offset = prefix->menu_offset;
    if ((offset & 3) || offset > bundle->size || sizeof(HOG_STREAM_HEADER) > bundle->size - offset)
        level_resource_input_failure("invalid DLF menu directory");
    level_resource.menu = (HOG_STREAM_HEADER *)(bundle->data + offset);
}

HOG_ARCHIVE level_resource_archive(uint32 offset)
{
    HOG_ARCHIVE *bundle = level_resource.bundle;
    if (!bundle || !bundle->data || offset > bundle->size || bundle->size > bundle->capacity)
        level_resource_input_failure("invalid DLF archive offset");
    return (HOG_ARCHIVE){bundle->data + offset, bundle->size - offset, bundle->capacity - offset};
}

uint32 level_binary_offset(const GAME_FILE_BUFFER *src, const uint8 *pos)
{
    if (!src || !src->data || src->size > src->capacity)
        level_resource_input_failure("invalid level BIN source");
    uintptr base = (uintptr)src->data, addr = (uintptr)pos;
    if (addr < base || addr - base > src->size)
        level_resource_input_failure("pointer outside level BIN");
    return (uint32)(addr - base);
}

uint8 *level_binary_span(const GAME_FILE_BUFFER *src, uint32 offset, uint32 bytes, uint32 align)
{
    if (!src || !src->data || src->size > src->capacity || offset > src->size || bytes > src->size - offset || !align || (align & (align - 1)) || ((uintptr)(src->data + offset) & (align - 1)))
        level_resource_input_failure("invalid level BIN span");
    return src->data + offset;
}

const char *level_binary_string(const GAME_FILE_BUFFER *src, uint32 offset)
{
    const char *text = (const char *)level_binary_span(src, offset, 1, 1);
    if (!memchr(text, 0, src->size - offset))
        level_resource_input_failure("unterminated level BIN string");
    return text;
}

const LEVEL_BINARY_HEADER *level_binary_header(void)
{
    GAME_FILE_BUFFER *binary = &level_resource.binary;
    if (!binary->data || binary->size < sizeof(LEVEL_BINARY_HEADER) || binary->size > binary->capacity || ((uintptr)binary->data & 3u))
        level_resource_input_failure("invalid level BIN prefix");
    return (const LEVEL_BINARY_HEADER *)binary->data;
}

HOG_STREAM_HEADER *LevelGetMenuHogHeader(void)
{
    FUNCTION_MARKER(0x80017FFC, "SCUS_942.40");
    return level_resource.menu;
}

#include <stddef.h>

#include "camera.h"

static sint32 LevelZoom2(const LEVEL_ZOOM_POINT *point);

_Static_assert(sizeof(LEVEL_SETTINGS) == LEVEL_SETTINGS_BYTES, "encoded DAT extent");
_Static_assert(offsetof(LEVEL_SETTINGS, aim_rate) == 76, "encoded aim rate");
_Static_assert(offsetof(LEVEL_SETTINGS, pinned_models) == 120, "encoded pinned models");
_Static_assert(offsetof(LEVEL_SETTINGS, neighbours) == 144, "encoded neighbour lists");

LEVEL_SETTINGS level_settings;

const uint8 *level_sector_neighbours(sint32 sector)
{
    return (const uint8 *)&level_settings + offsetof(LEVEL_SETTINGS, neighbours) + (intptr)sector * LEVEL_NEIGHBOUR_STRIDE;
}

static const TIMER_CALLBACK level_zoom_timer = {.kind = TIMER_CALLBACK_LEVEL_ZOOM, .function.level_zoom = LevelZoom2};

static sint32 LevelZoom2(const LEVEL_ZOOM_POINT *point)
{
    FUNCTION_MARKER(0x800177A8, "SCUS_942.40");
    VEC3 pos;
    pos.u[0] = point->pos[0];
    pos.u[1] = point->pos[1];
    pos.u[2] = point->pos[2];
    return TerrainZoom(&pos, point->sector);
}

uint32 LevelZoom(uint32 mode)
{
    FUNCTION_MARKER(0x800177CC, "SCUS_942.40");
    const LEVEL_ZOOM_POINT *point = &level_settings.zoom[mode];
    if (!point->pos[0] && !point->pos[1] && !point->pos[2])
        return 0;
    EGSDisplayQueueInterrupt(&level_zoom_timer, 1, (uintptr)point);
    GameCameraRequestCutToBehind();
    return 1;
}

sint32 LevelSetupLights(void)
{
    /* original occurrences
     * SCUS_942.40:0x800173A0
     * SCUS_942.40.DEP:0x80017390
     */
    VIEW *view = game_camera.view;
    if (!level_settings.fog_enabled)
        return 0;
    view_request_fog(view);
    return view_set_fog_color(view, &level_settings.fog_colour);
}

#include <stdio.h>

#include "text.h"
#include "player.h"
#include "stream.h"

#include "geometry.h"
#include "subway.h"

#include "mission.h"
#include "npc.h"
#include "render.h"
#include "events.h"

static sint32 DeactivateCurrentTerrain(void);
static void FindBadCacheEntries(void);
static sint32 DeactivateSector(sint32 sector_id);
static sint32 FindSectorInNewMap(sint16 sector_id, const uint8 *list, uint8 accept_separator);
static void ClearTerrainCachePending(uint32 sector_id);
static uint32 LevelGameObjectIsInvisibleClass(sint16 id);
static sint32 SectorActivated(uint32 sector_id);
static sint32 ActivateSector(sint32 sector_id, uint8 immediate);
LEVEL_METADATA level_metadata;
ANIMATION *level_current_sector_animation;
uint16 level_current_sector = 0;
LEVEL_TERRAIN_STATE level_terrain = {.activation_tick = 666};
LEVEL_ACTIVATION_QUEUE level_activation = {.synchronous = 1};
SECTOR_FACE_ACTIVITY level_sector_activity;
LEVEL_MEMORY level_memory;
LEVEL_PICKUP_PROGRESS level_pickup_progress;
LEVEL_MISSION_STATE level_mission;
LEVEL_PATH_CURSOR level_path_cursor;
GAME_OBJECT *player_actor;

/* encoded sector object/generator list descriptors */
typedef struct
{
    sint32 count;
    uint32 offset;
} LEVEL_SECTOR_LIST;

/* encoded BIN generator and object rows */
typedef struct
{
    uint16 flags;
    uint16 actor_settings;
    uint8 path_count;
    uint8 model_count;
    uint16 reserved;
    uint32 paths_offset;
    uint32 models_offset;
} LEVEL_GENERATOR_FILE;

typedef struct
{
    uint32 definition_index;
    MATRIX matrix;
    uint32 flags;
    uint32 setting;
    uint32 path_offset;
    uint32 reference_id;
    uint32 reserved_actor;
    uint8 parameters[20];
} LEVEL_OBJECT_FILE;

static LEVEL_SECTOR_GROUP *sector_groups;
static uint32 sector_group_count;
static const LEVEL_OBJECT_DESCRIPTOR **sector_object_references;
static uint8 *sector_generator_indices;

static sint32 select_sector(sint32 sector_id);

static void level_resource_failure(const char *operation)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: level resources: %s\n", operation));
    abort();
}

void level_sector_groups_release(void)
{
    free(sector_groups);
    free(sector_object_references);
    free(sector_generator_indices);
    sector_groups = NULL;
    sector_object_references = NULL;
    sector_generator_indices = NULL;
    sector_group_count = 0;
}

/* the input lists are immutable; copied descriptors share their native spans */
void level_sector_groups_load(const GAME_FILE_BUFFER *src, uint32 groups_offset, uint32 generators_offset, sint32 count)
{
    LEVEL_SECTOR_GROUP *groups;
    const LEVEL_OBJECT_DESCRIPTOR **objects;
    uint8 *generators;
    uint32 object_total = 0, generator_total = 0, object_pos = 0, generator_pos = 0;
    if (count <= 0)
    {
        level_sector_groups_release();
        return;
    }
    if ((uint32)count > 0xFFFFFFFF / sizeof(LEVEL_SECTOR_LIST) || (size_t)count > (size_t)-1 / sizeof(*groups))
        level_resource_failure("invalid descriptor span");
    const LEVEL_SECTOR_LIST *object_rows = (const LEVEL_SECTOR_LIST *)level_binary_span(src, groups_offset, (uint32)sizeof(*object_rows) * count, 4);
    const LEVEL_SECTOR_LIST *generator_rows = (const LEVEL_SECTOR_LIST *)level_binary_span(src, generators_offset, (uint32)sizeof(*generator_rows) * count, 4);
    for (uint32 idx = 0; idx < (uint32)count; ++idx)
    {
        sint32 object_count = object_rows[idx].count;
        sint32 generator_count = generator_rows[idx].count;
        if (object_count > 0)
        {
            uint32 offset = object_rows[idx].offset;
            if ((uint32)object_count > 1073741823 || (uint32)object_count > 0xFFFFFFFF - object_total)
                level_resource_failure("invalid object list span");
            level_binary_span(src, offset, 4u * object_count, 4);
            object_total += object_count;
        }
        if (generator_count > 0)
        {
            uint32 offset = generator_rows[idx].offset;
            if ((uint32)generator_count > 0xFFFFFFFF - generator_total)
                level_resource_failure("invalid generator list span");
            level_binary_span(src, offset, generator_count, 1);
            generator_total += generator_count;
        }
    }
    if ((size_t)object_total > (size_t)-1 / sizeof(*objects))
        level_resource_failure("object list allocation overflow");
    groups = malloc((size_t)count * sizeof(*groups));
    objects = object_total ? malloc((size_t)object_total * sizeof(*objects)) : NULL;
    generators = generator_total ? malloc((size_t)generator_total * sizeof(*generators)) : NULL;
    if (!groups || object_total && !objects || generator_total && !generators)
        level_resource_failure("allocation failed");
    for (uint32 idx = 0; idx < (uint32)count; ++idx)
    {
        const LEVEL_SECTOR_LIST *object_row = &object_rows[idx];
        const LEVEL_SECTOR_LIST *generator_row = &generator_rows[idx];
        sint32 object_count = object_row->count;
        sint32 generator_count = generator_row->count;
        const uint32 *object_list = object_count > 0 ? (const uint32 *)level_binary_span(src, object_row->offset, 4u * object_count, 4) : NULL;
        const uint8 *generator_list = generator_count > 0 ? level_binary_span(src, generator_row->offset, generator_count, 1) : NULL;
        groups[idx].object_count = object_count;
        groups[idx].objects = object_count > 0 ? objects + object_pos : NULL;
        groups[idx].generator_count = generator_count;
        groups[idx].generator_indices = generator_count > 0 ? generators + generator_pos : NULL;
        for (uint32 item = 0; (sint32)item < object_count; ++item)
        {
            uint32 object_idx = object_list[item];
            XASSERT(object_idx < level_metadata.object_count);
            if (object_idx >= level_metadata.object_count)
                level_resource_failure("object index outside level");
            objects[object_pos++] = level_object_at(object_idx);
        }
        for (uint32 item = 0; (sint32)item < generator_count; ++item)
        {
            generators[generator_pos++] = generator_list[item];
        }
    }
    level_sector_groups_release();
    sector_groups = groups;
    sector_group_count = count;
    sector_object_references = objects;
    sector_generator_indices = generators;
}

const LEVEL_SECTOR_GROUP *level_sector_group(uint32 idx)
{
    XASSERT(idx < sector_group_count);
    if (idx >= sector_group_count)
        level_resource_failure("descriptor index outside level");
    return &sector_groups[idx];
}

static void level_sector_group_replace(uint32 dst, uint32 src)
{
    const LEVEL_SECTOR_GROUP *origin = level_sector_group(src);
    level_sector_group(dst);
    sector_groups[dst] = *origin;
}

LEVEL_GENERATOR_STATE level_generator_state;

static LEVEL_TERRAIN_GENERATOR *terrain_generators;
static uint32 terrain_generator_count;
static NPC_PATH_POINT **terrain_generator_paths;
static uint8 *terrain_generator_models;

void level_terrain_generators_release(void)
{
    free(terrain_generators);
    free(terrain_generator_paths);
    free(terrain_generator_models);
    terrain_generators = NULL;
    terrain_generator_paths = NULL;
    terrain_generator_models = NULL;
    terrain_generator_count = 0;
}

/* path records stay shared with actors; only their reference lists move here */
void level_terrain_generators_load(const GAME_FILE_BUFFER *src, uint32 generators_offset, sint32 count)
{
    LEVEL_TERRAIN_GENERATOR *generators;
    NPC_PATH_POINT **paths;
    uint8 *models;
    uint32 path_total = 0, model_total = 0, path_pos = 0, model_pos = 0;
    if (count <= 0)
    {
        level_terrain_generators_release();
        return;
    }
    if ((uint32)count > 0xFFFFFFFF / sizeof(LEVEL_GENERATOR_FILE) || (size_t)count > (size_t)-1 / sizeof(*generators))
        level_resource_failure("invalid generator descriptor span");
    const LEVEL_GENERATOR_FILE *rows = (const LEVEL_GENERATOR_FILE *)level_binary_span(src, generators_offset, (uint32)sizeof(*rows) * count, 4);
    for (uint32 idx = 0; idx < (uint32)count; ++idx)
    {
        const LEVEL_GENERATOR_FILE *row = &rows[idx];
        if (row->path_count)
            level_binary_span(src, row->paths_offset, 4 * row->path_count, 4);
        if (row->model_count)
            level_binary_span(src, row->models_offset, row->model_count, 1);
        if (row->path_count > 0xFFFFFFFF - path_total || row->model_count > 0xFFFFFFFF - model_total)
            level_resource_failure("invalid generator member span");
        path_total += row->path_count;
        model_total += row->model_count;
    }
    if ((size_t)path_total > (size_t)-1 / sizeof(*paths))
        level_resource_failure("generator path allocation overflow");
    generators = malloc((size_t)count * sizeof(*generators));
    paths = path_total ? malloc((size_t)path_total * sizeof(*paths)) : NULL;
    models = model_total ? malloc((size_t)model_total * sizeof(*models)) : NULL;
    if (!generators || path_total && !paths || model_total && !models)
        level_resource_failure("generator allocation failed");
    for (uint32 idx = 0; idx < (uint32)count; ++idx)
    {
        const LEVEL_GENERATOR_FILE *row = &rows[idx];
        const uint32 *path_list = row->path_count ? (const uint32 *)level_binary_span(src, row->paths_offset, 4 * row->path_count, 4) : NULL;
        const uint8 *model_list = row->model_count ? level_binary_span(src, row->models_offset, row->model_count, 1) : NULL;
        generators[idx].flags = row->flags;
        generators[idx].actor_settings = row->actor_settings;
        generators[idx].path_count = row->path_count;
        generators[idx].model_count = row->model_count;
        generators[idx].paths = row->path_count ? paths + path_pos : NULL;
        generators[idx].model_indices = row->model_count ? models + model_pos : NULL;
        for (uint32 item = 0; item < row->path_count; ++item)
        {
            paths[path_pos++] = (NPC_PATH_POINT *)level_binary_span(src, path_list[item], sizeof(NPC_PATH_POINT), 2);
        }
        for (uint32 item = 0; item < row->model_count; ++item)
        {
            models[model_pos++] = model_list[item];
        }
    }
    level_terrain_generators_release();
    terrain_generators = generators;
    terrain_generator_count = count;
    terrain_generator_paths = paths;
    terrain_generator_models = models;
}

LEVEL_TERRAIN_GENERATOR *level_terrain_generator(uint32 idx)
{
    XASSERT(idx < terrain_generator_count);
    if (idx >= terrain_generator_count)
        level_resource_failure("generator index outside level");
    return &terrain_generators[idx];
}

LEVEL_TERRAIN_GENERATOR *level_terrain_generator_first(void)
{
    return terrain_generators;
}

static LEVEL_OBJECT_TABLE object_table;

void level_objects_release(void)
{
    movement_requests_reset();
    cas_release_all();
    camera_subjects_release();
    hmd_selection.target = NULL;
    park_actor_reset();
    subway2_actor_reset();
    subway3_actor_reset();
    subway3_trains_reset();
    subway_trains_reset();
    InitDamagePolys();
    free(object_table.parameters);
    free(object_table.objects);
    object_table = (LEVEL_OBJECT_TABLE){0};
}

/* import descriptors once; actor and path resources remain separate pending owners */
void level_objects_load(const GAME_FILE_BUFFER *src, uint32 objects_offset, sint32 count)
{
    LEVEL_OBJECT_TABLE table = {0};
    if (count <= 0)
    {
        level_objects_release();
        return;
    }
    if ((uint32)count > 0xFFFFFFFF / sizeof(LEVEL_OBJECT_FILE) || (size_t)count > (size_t)-1 / sizeof(*table.objects))
        level_resource_failure("invalid object descriptor input span");
    if (sizeof(MATRIX) != 32u || offsetof(MATRIX, t) != 20u)
        level_resource_failure("unsupported matrix file layout");
    LEVEL_OBJECT_FILE *rows = (LEVEL_OBJECT_FILE *)level_binary_span(src, objects_offset, (uint32)sizeof(*rows) * count, 4);
    table.count = count;
    table.objects = calloc((size_t)count, sizeof(*table.objects));
    table.parameters = calloc((size_t)count, sizeof(*table.parameters));
    if (!table.objects || !table.parameters)
        level_resource_failure("object descriptor allocation failed");
    for (uint32 idx = 0; idx < table.count; ++idx)
    {
        LEVEL_OBJECT_FILE *row = &rows[idx];
        LEVEL_OBJECT_DESCRIPTOR *desc = &table.objects[idx];
        desc->definition_index = row->definition_index;
        desc->flags = row->flags;
        desc->setting = row->setting;
        desc->path = row->path_offset ? level_binary_span(src, row->path_offset, 1, 1) : NULL;
        desc->reference_id = row->reference_id;
        desc->flashlight = NULL;
        desc->actor = NULL;
        desc->parameters = &table.parameters[idx];
        desc->parameters->impact_class = (uint16)(row->parameters[2] | row->parameters[3] << 8);
        desc->parameters->damage_source = (uint16)(row->parameters[4] | row->parameters[5] << 8);
        desc->parameters->capacity = (uint16)(row->parameters[6] | row->parameters[7] << 8);
        desc->parameters->health = (uint16)(row->parameters[8] | row->parameters[9] << 8);
        desc->parameters->damage_context = (uint16)(row->parameters[10] | row->parameters[11] << 8);
        desc->parameters->damage = (uint16)(row->parameters[12] | row->parameters[13] << 8);
        desc->parameters->effect = (uint16)(row->parameters[14] | row->parameters[15] << 8);
        memcpy(&desc->frame.world, &row->matrix, sizeof(MATRIX));
        desc->frame.node = NULL;
        hd_frame_reset(&desc->frame);
    }
    level_objects_release();
    object_table = table;
}

sint32 level_objects_create_actors(void)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    uint32 idx = 0;
    sint16 id;
    sint32 count;
    FUNCTION_MARKER(0x8014D118, "FULL.INIT.OVL");
    if (level_metadata.object_count > 0xFFFFFFFF / sizeof(*actor))
        level_resource_failure("native actor array too large");
    actor = memory_alloc((uint32)(level_metadata.object_count * sizeof(*actor)));
    if (actor == NULL)
        EGSDebugAssert(1, NULL, diagnostic_file_init, 753);
    count = level_metadata.object_count;
    if (count <= 0)
        return count;
    do
    {
        id = idx;
        desc = level_object_at(idx);
        actor->character_animation = NULL;
        actor->target = NULL;
        actor->animation = NULL;
        actor->movement = NULL;
        actor->parameters = desc->parameters;
        if ((uint32)((uint8)LevelGameObjectIsInvisibleClass(id)) != 0)
        {
            desc = level_object_at(id);
            level_object_set_flags(desc, 0, 0xFFFF0000);
            level_object_set_flags(desc, 0, 0x0000FFFF);
            desc->actor = NULL;
        }
        else
        {
            actor->identity = (sint16)(uint16)idx;
            actor->flags[0] = 0;
            actor->flags[1] = 0;
            actor->runtime_flags[3] = 0;
            actor->runtime_flags[0] = 6;
            actor->runtime_flags[1] = 0;
            actor->runtime_flags[2] = 0;
            desc = level_object_at(idx);
            actor->mode = 0;
            actor->state = NULL;
            desc->actor = actor;
            ++actor;
        }
        ++idx;
    } while ((sint32)idx < (sint32)level_metadata.object_count);
    return 0;
}

LEVEL_OBJECT_TABLE level_object_table(void)
{
    return object_table;
}

LEVEL_OBJECT_DESCRIPTOR *level_object_from(LEVEL_OBJECT_TABLE table, uint32 idx)
{
    XASSERT(idx < table.count);
    if (idx >= table.count)
        level_resource_failure("object descriptor index outside level");
    return &table.objects[idx];
}

LEVEL_OBJECT_DESCRIPTOR *level_object_at(uint32 idx)
{
    return level_object_from(level_object_table(), idx);
}

void KeyDroppedByNPC(GAME_OBJECT *actor)
{
    uint32 reference_id;
    sint32 id, key_id;
    VEC3 pos;
    GAME_OBJECT *key;
    LEVEL_OBJECT_TABLE table;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    FRAME *bone;
    FUNCTION_MARKER(0x8008D6E8, "SCUS_942.40");
    id = actor->identity;
    table = level_object_table();
    reference_id = level_object_from(table, id)->reference_id;
    if (reference_id == 0xFFFFFFFF)
        return;
    key = ObjectMatchToRefID((sint16)(uint16)reference_id, 99);
    key_id = key->identity;
    if (key_id == actor->identity)
        return;
    if (key->flags[0] & 0x22)
        return;
    key->flags[0] = (uint8)(key->flags[0] | 2);
    ANIMATION *anim = actor->animation;
    const ANIMATION_RESOURCE *res = anim->master->res;
    uint8 has_bone = anim->parts != NULL && res->part_count > 2 && anim->parts[2] != NULL;
    XASSERT(has_bone);
    if (!has_bone)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: key drop requires bone frame 2 for actor %d\n", actor->identity));
        abort();
    }
    bone = anim->parts[2];
    table = level_object_table();
    desc = level_object_from(table, key_id);
    desc->frame.world = bone->world;
    key_id = key->identity;
    table = level_object_table();
    desc = level_object_from(table, key_id);
    desc->frame.world.m[0][0] = 0;
    desc->frame.world.m[2][0] = 0;
    desc->frame.world.m[1][1] = 0;
    desc->frame.world.m[1][2] = 0;
    MatrixNormal(&desc->frame.world, &desc->frame.world);
    desc->frame.world.t[1] = 0 - (actor->movement->floor_height + 40);
    key->animation->frame = &desc->frame;
    pos.v[0] = desc->frame.world.t[0];
    pos.v[1] = 0u - desc->frame.world.t[1];
    pos.v[2] = desc->frame.world.t[2];
    frame_set_position(key->animation->frame, NULL, &pos);
    key->animation->flags[0] = (uint8)(key->animation->flags[0] & 0xF7);
    id = key->identity;
    SysPostMessage(6, 5, id, id, 0, 0, 0, 0);
}

void level_object_set_flags(LEVEL_OBJECT_DESCRIPTOR *desc, uint32 flags, uint32 mask)
{
    desc->flags = desc->flags & ~mask | flags & mask;
}

void level_terrain_bind_pages(const HOG_ARCHIVE *src, uint32 offset, uint64 bytes)
{
    if (!src || !src->data || src->size > src->capacity || offset > src->size || bytes > src->size - offset || ((uintptr)(src->data + offset) & 3u))
        level_resource_failure("terrain pages exceed level archive");
    uint8 *data = src->data + offset;
    level_terrain.page_buffer = (GAME_FILE_BUFFER){data, (uint32)bytes, (uint32)bytes};
}

const HOG_HEADER *level_terrain_prepare_files(GAME_FILE_BUFFER directory)
{
    if (!directory.data || directory.size < sizeof(HOG_HEADER) || directory.size > directory.capacity || ((uintptr)directory.data & 3u))
        level_resource_failure("invalid terrain directory");
    const HOG_HEADER *header = (const HOG_HEADER *)directory.data;
    if (header->count > 0x7FFFFFFF || (header->offsets_offset & 3) || header->offsets_offset > directory.size || header->count > (directory.size - header->offsets_offset) / sizeof(uint32) || header->names_offset > directory.size || header->count > 0xFFFFFFFF / sizeof(LEVEL_TERRAIN_FILE) || header->count > 0xFFFFFFFF / sizeof(LEVEL_TERRAIN_SECTOR))
        level_resource_failure("terrain directory exceeds native spans");
    level_terrain.directory = directory;
    level_terrain.files = memory_alloc(header->count * sizeof(*level_terrain.files));
    return header;
}

static void level_activation_reserve(uint32 count)
{
    if (count == 0xFFFFFFFF || (uint64)(count + 1u) * sizeof(*level_activation.requests) > (uintptr)-1)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: activation queue allocation size overflow\n"));
        abort();
    }
    if (count < level_activation.capacity)
        return;
    uint32 capacity = level_activation.capacity ? level_activation.capacity * 2 : 16;
    if (capacity < count + 1)
        capacity = count + 1;
    if ((uint64)capacity * sizeof(*level_activation.requests) > (uintptr)-1)
        capacity = count + 1;
    LEVEL_ACTIVATION_REQUEST *requests = realloc(level_activation.requests, capacity * sizeof(*requests));
    if (!requests)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: activation queue allocation failed\n"));
        abort();
    }
    level_activation.requests = requests;
    level_activation.capacity = capacity;
}

void level_activation_release(void)
{
    free(level_activation.requests);
    level_activation = (LEVEL_ACTIVATION_QUEUE){.synchronous = 1};
}

static sint32 SHReq(sint32 id, sint8 mode)
{
    GAME_OBJECT *actor;
    LEVEL_ACTIVATION_REQUEST *slot;
    uint32 count, idx, fresh_count;
    sint32 stored_id;
    FUNCTION_MARKER(0x80081790, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    if ((uint8)mode == 0 && (actor->runtime_flags[3] & 1) != 0)
        return 1;
    count = level_activation.count;
    if ((sint32)count > 0)
    {
        idx = 0;
        do
        {
            slot = &level_activation.requests[idx];
            stored_id = slot->identity;
            ++idx;
            if (stored_id == id)
            {
                slot->mode = mode;
                return stored_id;
            }
        } while ((sint32)idx < (sint32)level_activation.count);
        count = level_activation.count;
    }
    level_activation_reserve(count);
    slot = &level_activation.requests[count];
    level_activation.count = count + 1;
    slot->mode = mode;
    fresh_count = level_activation.count;
    slot->identity = (sint16)(uint16)id;
    if (fresh_count == 125)
        EGSDebugAssert(1, NULL, diagnostic_file_terrain, 919);
    return 125;
}

uint32 TerrainUpdateActivation(uint8 force)
{
    const LEVEL_SECTOR_GROUP *group;
    const LEVEL_OBJECT_DESCRIPTOR *desc;
    sint32 sel_sector = -1, alt_sector = -1, best_votes = 0, alternate_votes = 0;
    sint32 count, cur_sector, sector_id, range, dist;
    VIEW *view;
    GAME_OBJECT *player, *actor;
    FRAME *frame;
    uint32 tick, player_idx, visible, coeff, idx;
    LEVEL_TERRAIN_SECTOR *sectors;
    ANIMATION_MASTER *sel_master, *alt_master;
    const uint8 *neighbours;
    const uint8 *prev_neighbours;
    uint32 item, neighbour_idx, after_separator;
    ANIMATION *anim, *sector_anim;
    VEC3 player_pos, pos;
    uint32 at_end;
    LIST_NODE *node;
    CAMERA *camera;
    sint16 camera_coeffs[9];
    sint16 facing_coeffs[3][3], upright_coeffs[3][3];
    VEC3 dir;
    uint8 vote, synchronous;
    bool inside_selected, inside_alternate;
    const sint16(*coeffs)[3];
    FUNCTION_MARKER(0x80080930, "SCUS_942.40");
    view = game_camera.view;
    if (force)
        level_activation.synchronous = 1;
    player_idx = player_actor_index;
    player = level_object_at(player_idx)->actor;
    player_pos.u[0] = player->animation->frame->world.t[0];
    player_pos.u[1] = player->animation->frame->world.t[1];
    frame = player->animation->frame;
    level_terrain.activation_tick += 1;
    player_pos.u[2] = frame->world.t[2];
    synchronous = level_activation.synchronous;
    player_pos.u[1] = 0 - player_pos.u[1];
    if (synchronous)
    {
        idx = 0;
        while ((sint32)idx < level_terrain.sector_count)
        {
            *sector_face_activity_slot(&level_sector_activity, idx++) = 0;
        }
        EGSDisplayRegisterSectorFaceCollisionArray(&level_sector_activity);
        sel_sector = ((sint16)level_current_sector);
        ActivateSector(sel_sector, level_activation.synchronous);
        level_current_sector = (uint16)65535;
    }
    else
    {
        count = level_terrain.sector_count;
        for (idx = 0; (sint32)idx < count; ++idx)
        {
            vote = *sector_face_activity_slot(&level_sector_activity, idx);
            if (best_votes < vote)
            {
                alternate_votes = best_votes;
                alt_sector = sel_sector;
                best_votes = vote;
                sel_sector = idx;
            }
            else if (alternate_votes < vote && alt_sector != sel_sector)
            {
                alternate_votes = vote;
                alt_sector = idx;
            }
        }
        if (alternate_votes >= 2 && alt_sector >= 0)
        {
            sectors = level_terrain.sectors;
            sel_master = sectors[(uint32)sel_sector].animation->master;
            alt_master = sectors[(uint32)alt_sector].animation->master;
            inside_selected = (sint32)player_pos.u[0] >= sel_master->bounds[0].vx && (sint32)player_pos.u[0] < sel_master->bounds[1].vx && (sint32)player_pos.u[2] >= sel_master->bounds[0].vz && (sint32)player_pos.u[2] < sel_master->bounds[1].vz;
            inside_alternate = (sint32)player_pos.u[0] >= alt_master->bounds[0].vx && (sint32)player_pos.u[0] < alt_master->bounds[1].vx && (sint32)player_pos.u[2] >= alt_master->bounds[0].vz && (sint32)player_pos.u[2] < alt_master->bounds[1].vz;
            if (!inside_selected)
            {
                cur_sector = ((sint16)level_current_sector);
                if (*sector_face_activity_slot(&level_sector_activity, cur_sector))
                    sel_sector = cur_sector;
                else if (inside_alternate || alt_sector == cur_sector)
                    sel_sector = alt_sector;
            }
        }
    }
    if (sel_sector < 0)
        return force;
    after_separator = 0;
    if (force || sel_sector != ((sint16)level_current_sector))
    {
        cur_sector = ((sint16)level_current_sector);
        prev_neighbours = level_sector_neighbours(cur_sector);
        neighbours = level_sector_neighbours(sel_sector);
        if (cur_sector >= 0)
        {
            neighbour_idx = 0;
            FindBadCacheEntries();
            do
            {
                item = *prev_neighbours;
                if (item == 255 || neighbour_idx == 14)
                    item = level_current_sector;
                sector_id = (sint16)item;
                if (sector_id != 254)
                {
                    if ((uint8)FindSectorInNewMap((sint16)sector_id, neighbours, 0) == 0 && sector_id != sel_sector)
                    {
                        group = level_sector_group(sector_id);
                        DeactivateSector(sector_id);
                        for (idx = 0; (sint32)idx < group->object_count; ++idx)
                        {
                            desc = group->objects[idx];
                            actor = desc->actor;
                            player_idx = player_actor_index;
                            sint32 actor_id = actor->identity;
                            if ((uint32)actor_id != player_idx && actor->animation->scene_node != NULL)
                                SHReq(actor_id, 0);
                        }
                    }
                    *sector_face_activity_slot(&level_sector_activity, (uint32)(sint16)item) = 0;
                }
                ++prev_neighbours;
                cur_sector = ((sint16)level_current_sector);
                ++neighbour_idx;
            } while ((sint16)item != cur_sector);
        }
        ActivateSector(sel_sector, level_activation.synchronous);
        for (idx = 0; idx < 14; ++idx, ++neighbours)
        {
            item = *neighbours;
            if (item == 255)
                break;
            if (item == 254)
                after_separator = 1;
            else
            {
                sector_anim = level_terrain.sectors[item].animation;
                if (sector_anim->scene_node == NULL)
                {
                    ActivateSector((sint32)item, level_activation.synchronous);
                }
                if (after_separator && sector_anim->scene_node != NULL)
                    DeactivateSector((sint32)item);
            }
        }
        sector_anim = level_terrain.sectors[(uint32)sel_sector].animation;
        level_current_sector = ((uint16)sel_sector);
        level_current_sector_animation = sector_anim;
    }
    tick = level_terrain.activation_tick;
    neighbours = level_sector_neighbours(sel_sector);
    neighbour_idx = 0;
    at_end = 0;
    for (;;)
    {
        item = *neighbours;
        if (item - 254 < 2 || neighbour_idx == 14)
        {
            at_end = 1;
            item = sel_sector;
        }
        sector_id = (sint16)item;
        sector_anim = level_terrain.sectors[(uint32)sector_id].animation;
        group = level_sector_group(sector_id);
        visible = sector_anim->scene_node != NULL;
        if (visible != 0)
        {
            for (idx = 0; (sint32)idx < group->object_count; ++idx)
            {
                desc = group->objects[idx];
                actor = desc->actor;
                if (actor == 0)
                    continue;
                if ((actor->runtime_flags[3] & 4u) == 0 && actor->runtime_flags[2] != 2 && (idx & 1) == (tick & 1))
                    continue;
                anim = actor->animation;
                if (anim == 0)
                    continue;
                pos.u[0] = anim->frame->world.t[0];
                pos.u[1] = anim->frame->world.t[1];
                pos.u[2] = anim->frame->world.t[2];
                pos.u[1] = 0 - pos.u[1];
                dist = GameSysFuzzyDistPt2Pt(&player_pos, &pos);
                range = actor->runtime_flags[1] ? actor->runtime_flags[1] * 32 : (sint32)npc_population.activation_distance;
                if (!anim->sector)
                    anim->sector = sector_anim;
                if (range < dist || (actor->runtime_flags[3] & 2u) != 0)
                {
                    sint32 actor_id = actor->identity;
                    if ((uint32)actor_id == player_actor_index || anim->scene_node == NULL)
                        continue;
                    SHReq(actor_id, 0);
                }
                else
                    SHReq(actor->identity, 1);
            }
        }
        if (at_end)
            break;
        ++neighbours;
        ++neighbour_idx;
    }
    node = view->scene;
    if (node)
    {
        camera = &game_camera;
        for (idx = 0; idx < 9; ++idx)
        {
            coeff = (uint16)camera->view->frame->world.m[idx / 3][idx % 3];
            if (idx & 1)
                coeff = 0 - coeff;
            camera_coeffs[idx] = (sint16)coeff;
        }
        for (idx = 0; idx < 9; ++idx)
        {
            facing_coeffs[idx / 3][idx % 3] = (sint16)((idx % 3 == 1) ? (uint32)camera_coeffs[idx] : 0 - (uint32)camera_coeffs[idx]);
        }
        dir.v[0] = -camera_coeffs[0];
        dir.v[1] = -camera_coeffs[3];
        dir.v[2] = -camera_coeffs[6];
        if (dir.v[1])
        {
            dir.v[1] = 0;
            GTEMath_VectorNormal(&dir, &dir);
        }
        upright_coeffs[0][0] = (uint16)dir.v[0];
        upright_coeffs[0][1] = 0;
        upright_coeffs[0][2] = (uint16)(0u - dir.v[2]);
        upright_coeffs[1][0] = (uint16)dir.v[1];
        upright_coeffs[1][1] = 4096;
        upright_coeffs[1][2] = 0;
        upright_coeffs[2][0] = (uint16)dir.v[2];
        upright_coeffs[2][1] = 0;
        upright_coeffs[2][2] = (uint16)dir.v[0];
        do
        {
            ANIMATION *billboard = node->value;
            uint32 sort_key = billboard->sort_mode;
            if (sort_key & 0x2000)
            {
                actor = level_object_at(sort_key & 1023)->actor;
                if (actor->runtime_flags[0] & 64)
                    SysPostMessage(10, 2, 65534, actor->identity, 0, 0, 0, 0);
                if (actor->runtime_flags[0] & 8)
                    coeffs = facing_coeffs;
                else if (actor->runtime_flags[0] & 32)
                    coeffs = upright_coeffs;
                else
                    goto next_billboard;
                frame = actor->animation->frame;
                if (frame->node)
                    frame_set_rotation_coefficients(frame, 0, coeffs);
                else
                {
                    frame->world.m[0][0] = coeffs[0][0];
                    for (idx = 1; idx < 9; ++idx)
                    {
                        frame = actor->animation->frame;
                        coeff = (uint16)coeffs[idx / 3][idx % 3];
                        if (idx & 1)
                            coeff = 0 - coeff;
                        frame->world.m[idx / 3][idx % 3] = (sint16)coeff;
                    }
                }
            }
        next_billboard:
            node = node->next;
        } while (node);
    }
    idx = 0;
    while ((sint32)idx < (sint32)level_activation.count)
    {
        sint32 actor_id = level_activation.requests[idx].identity;
        actor = level_object_at(actor_id)->actor;
        anim = actor->animation;
        if (level_activation.requests[idx].mode)
        {
            if (anim->scene_node == NULL && (uint32)actor_id != player_actor_index && actor_id >= 0 && actor_id < ((sint32)level_metadata.object_count))
            {
                uint8 npc_ok = 0;
                if (actor->runtime_flags[2] == 2)
                    npc_ok = (uint8)NPCActivationOK(actor->identity);
                if ((uint32)actor->identity != player_actor_index && (actor->runtime_flags[2] != 2 || npc_ok))
                {
                    if (actor->runtime_flags[0] & 2)
                        SysPostMessage(6, 1, 65534, level_activation.requests[idx].identity, 0, 0, 0, 0);
                    EGSDisplayAddAnim(view, anim);
                }
            }
        }
        else if (anim->scene_node)
        {
            if (actor->runtime_flags[0] & 4)
                SysPostMessage(5, 4, 65534, actor_id, 0, 0, 0, 0);
            actor_id = level_activation.requests[idx].identity;
            if ((uint32)actor_id != player_actor_index && actor_id >= 0 && actor_id < ((sint32)level_metadata.object_count))
            {
                EGSDisplayDeleteAnim(view, anim);
                if (actor->runtime_flags[3] & 8)
                    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 247 | 2);
            }
        }
        ++idx;
    }
    uint32 sync_requested = level_activation.synchronous;
    level_activation.count = 0;
    uint32 status = 0;
    if (sync_requested)
    {
        status = StreamSynchronous();
        level_activation.synchronous = 0;
    }
    return status;
}

sint32 GSActivateGameObject(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8008187C, "SCUS_942.40");
    return SHReq(actor->identity, 1);
}

uint32 GSDeactivateGameObject(GAME_OBJECT *actor)
{
    uint32 blocked;
    FUNCTION_MARKER(0x800818A0, "SCUS_942.40");
    blocked = actor->runtime_flags[3] & 1;
    if (!blocked)
        return SHReq(actor->identity, 0);
    return blocked;
}

void ObjectUpdateAmbientObjectSetting(uint32 id, sint32 kind)
{
    FUNCTION_MARKER(0x8002D2F8, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    LEVEL_OBJECT_DESCRIPTOR *selected = level_object_from(objects, id);
    sint32 count = level_metadata.object_count;
    uint32 group = selected->setting;
    uint32 idx = 0;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    LEVEL_DEFINITION_TABLE definitions;
    if (count <= 0)
        return;
    definitions = level_definition_table();
    do
    {
        sint32 matches;
        desc = level_object_from(objects, idx);
        if (idx == 666)
            matches = kind == 666;
        else
            matches = kind == ((sint16)(uint16)level_definition_read_from(definitions, desc->definition_index).classification);
        if (matches)
        {
            LEVEL_OBJECT_DESCRIPTOR *dst = level_object_from(objects, (uint32)(sint32)(sint16)idx);
            uint16 flags = (uint16)dst->flags;
            if (desc->setting == group)
                flags |= 0x20;
            else
                flags &= 0xFFDF;
            level_object_set_flags(dst, flags, 0xFFFF);
        }
        count = level_metadata.object_count;
        ++idx;
    } while ((sint32)idx < count);
}

uint32 FixupTerrain(void)
{
    uint32 idx = 0;
    sint32 count, state;
    /* original occurrences
     * SCUS_942.40:0x80080584
     * SCUS_942.40.DEP:0x80080580
     */
    count = level_terrain.cache_count;
    if (count > 0)
    {
        do
        {
            LEVEL_TERRAIN_CACHE_ENTRY *page = &level_terrain.cache[idx];
            ANIMATION *anim = page->animation;
            state = page->state;
            uint32 sector_id = page->sector;
            if (state == 0 && level_terrain.sectors[sector_id].resource_state == LEVEL_TERRAIN_EMPTY)
                SectorActivated(sector_id);
            if (state >= 2)
            {
                LEVEL_TERRAIN_SECTOR *sector = &level_terrain.sectors[sector_id];
                if (sector->resource_state == LEVEL_TERRAIN_EMPTY)
                {
                    sint32 page_sectors = level_terrain.sectors_per_block;
                    if (!page_sectors)
                        xport_mips_break(7);
                    sint32 pages = level_terrain.files[sector_id].block_count / page_sectors;
                    anim->master->res = animation_terrain_bind(sector->res, sector->pages, pages, level_terrain.sectors_per_block << 11);
                    sector->resource_state = LEVEL_TERRAIN_CACHED;
                }
            }
            count = level_terrain.cache_count;
            ++idx;
        } while ((sint32)idx < count);
    }
    return DeactivateCurrentTerrain();
}

static sint32 DeactivateCurrentTerrain(void)
{
    uint32 offset = 0;
    uint32 i = 0;
    sint32 sector_id;
    sint32 cur_sector;
    FUNCTION_MARKER(0x800818D8, "SCUS_942.40");
    do
    {
        sint32 prev_sector = ((sint16)level_current_sector);
        sector_id = level_sector_neighbours(prev_sector)[offset];
        if (sector_id == 255 || i == 14)
            sector_id = prev_sector;
        if (sector_id != 254)
        {
            const LEVEL_SECTOR_GROUP *group = level_sector_group(sector_id);
            sint32 object_idx = 0;
            DeactivateSector(sector_id);
            while (object_idx < group->object_count)
            {
                const LEVEL_OBJECT_DESCRIPTOR *desc = group->objects[(uint32)object_idx];
                GAME_OBJECT *actor = desc->actor;
                if (actor)
                {
                    sint32 id = actor->identity;
                    if (id != ((sint32)player_actor_index) && actor->animation->scene_node)
                        SHReq(id, 0);
                }
                ++object_idx;
            }
            *sector_face_activity_slot(&level_sector_activity, sector_id) = 0;
        }
        ++offset;
        cur_sector = ((sint16)level_current_sector);
        ++i;
    } while (sector_id != cur_sector);
    return cur_sector;
}

static void FindBadCacheEntries(void)
{
    sint32 count, cached_id;
    uint32 idx;
    LEVEL_TERRAIN_CACHE_ENTRY *page;
    const uint8 *neighbours;
    FUNCTION_MARKER(0x8008005C, "SCUS_942.40");
    count = level_terrain.cache_count;
    neighbours = level_sector_neighbours((sint32)((sint16)level_current_sector));
    if (count <= 0)
        return;
    idx = 0;
    do
    {
        page = &level_terrain.cache[idx];
        cached_id = page->sector;
        if (page->state <= 0 && cached_id != ((sint16)level_current_sector))
        {
            if ((uint8)FindSectorInNewMap((sint16)cached_id, neighbours, 1) == 0)
                DeactivateSector(cached_id);
        }
        count = level_terrain.cache_count;
        ++idx;
    } while ((sint32)idx < count);
    return;
}

GAME_OBJECT *ObjectMatchToRefID(sint16 id, sint16 kind)
{
    sint32 count;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE definitions;
    uint32 idx = 0;
    FUNCTION_MARKER(0x8002A634, "SCUS_942.40");
    count = level_metadata.object_count;
    if (count > 0)
    {
        objects = level_object_table();
        definitions = level_definition_table();
        do
        {
            GAME_OBJECT *actor = level_object_from(objects, (uint32)(sint16)idx)->actor;
            if (actor != 0 && actor->animation != 0)
            {
                sint32 matches;
                if (idx == 666)
                    matches = kind == 666;
                else
                {
                    uint32 def_idx = level_object_from(objects, idx)->definition_index;
                    matches = kind == ((sint16)(uint16)level_definition_read_from(definitions, def_idx).classification);
                }
                if (matches && level_object_from(objects, idx)->reference_id == (uint32)id)
                {
                    GAME_OBJECT *candidate = level_object_from(objects, idx)->actor;
                    if (candidate != 0 && candidate->runtime_flags[2] != 4)
                        return candidate;
                }
            }
            count = level_metadata.object_count;
            idx += 1;
        } while ((sint32)idx < count);
    }
    objects = level_object_table();
    return level_object_from(objects, id)->actor;
}

static sint32 DeactivateSector(sint32 sector_id)
{
    ANIMATION *anim;
    LEVEL_TERRAIN_CACHE_ENTRY *page;
    uint32 tick, idx, reusable, available;
    sint32 count;
    FUNCTION_MARKER(0x80081CB4, "SCUS_942.40");
    LEVEL_TERRAIN_SECTOR *sector = &level_terrain.sectors[(uint32)sector_id];
    count = level_terrain.cache_count;
    anim = sector->animation;
    if (count > 0)
    {
        tick = level_terrain.activation_tick;
        page = level_terrain.cache;
        for (idx = 0; (sint32)idx < count; ++idx, ++page)
        {
            if (page->animation != anim)
                continue;
            if ((uint32)page->state == 0)
            {
                reusable = level_terrain.reusable_pages;
                page->state = tick;
                level_terrain.reusable_pages = reusable + 1;
            }
            else if ((sint32)(uint32)page->state < 0)
            {
                reusable = level_terrain.reusable_pages;
                available = level_terrain.available_pages;
                page->animation = NULL;
                page->sector = 0xFFFFFFFF;
                page->state = 1;
                level_terrain.reusable_pages = reusable + 1;
                level_terrain.available_pages = available + 1;
            }
        }
    }
    FlushStreamRequests(sector_id);
    if (sector->resource_state == LEVEL_TERRAIN_ACTIVE)
        sector->resource_state = LEVEL_TERRAIN_CACHED;
    else if (sector->resource_state == LEVEL_TERRAIN_ACTIVE_EMPTY)
        sector->resource_state = LEVEL_TERRAIN_EMPTY;
    return GSDeleteAnim(anim);
}

GAME_OBJECT *ObjectMatchToRefIDByCatID(sint16 id, sint16 kind)
{
    FUNCTION_MARKER(0x8002A784, "SCUS_942.40");
    sint32 count = level_metadata.object_count;
    if (count > 0)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        sint32 idx;
        for (idx = 0; idx < count; ++idx)
        {
            GAME_OBJECT *candidate = level_object_from(objects, (uint32)(sint32)(sint16)idx)->actor;
            if (candidate && candidate->animation)
            {
                GAME_OBJECT *actor = level_object_from(objects, idx)->actor;
                if (actor && actor->runtime_flags[2] == kind && level_object_from(objects, idx)->reference_id == (uint32)id)
                    return actor;
            }
        }
    }
    return level_object_at(id)->actor;
}

sint32 ObjectInvisibleMatchToRefID(sint16 id, sint16 kind)
{
    FUNCTION_MARKER(0x8002A528, "SCUS_942.40");
    sint32 count = level_metadata.object_count;
    if (count > 0)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        LEVEL_DEFINITION_TABLE kinds = level_definition_table();
        sint32 idx = 0;
        do
        {
            GAME_OBJECT *actor = level_object_from(objects, (uint32)(sint32)(sint16)idx)->actor;
            if (!actor || !actor->animation)
            {
                sint32 candidate_kind;
                if (idx == 666)
                    candidate_kind = 666;
                else
                {
                    uint32 def_idx = level_object_from(objects, idx)->definition_index;
                    candidate_kind = ((sint16)(uint16)level_definition_read_from(kinds, def_idx).classification);
                }
                if (candidate_kind == kind && level_object_from(objects, idx)->reference_id == (uint32)id)
                    return idx;
            }
            count = level_metadata.object_count;
            ++idx;
        } while (idx < count);
    }
    return id;
}

sint32 LevelGetGameObjectMatrix(sint32 id, MATRIX *matrix_ret)
{
    const LEVEL_OBJECT_DESCRIPTOR *desc;
    FUNCTION_MARKER(0x8001704C, "SCUS_942.40");
    if (id >= (sint32)level_metadata.object_count || id < 0)
        return 0;
    desc = level_object_at(id);
    memcpy(matrix_ret, &desc->frame.world, sizeof(*matrix_ret));
    return 1;
}

sint32 LevelGetPathInfo(sint32 id, uint32 *setting_ret, uint8 **path_ret)
{
    FUNCTION_MARKER(0x80017140, "SCUS_942.40");
    if (id >= (sint32)level_metadata.object_count || id < 0)
        return 0;
    *path_ret = level_object_at(id)->path;
    *setting_ret = level_object_at(id)->setting;
    return 1;
}

static sint32 FindSectorInNewMap(sint16 sector_id, const uint8 *list, uint8 accept_separator)
{
    uint32 idx;
    uint8 candidate;
    FUNCTION_MARKER(0x800808C4, "SCUS_942.40");
    for (idx = 0;; ++idx)
    {
        candidate = *list;
        if (candidate == 255 || idx == 14 || accept_separator == 0 && candidate == 254)
            return 0;
        ++list;
        if (candidate == sector_id)
            return 1;
    }
}

uint32 level_stream_tick(void)
{
    FUNCTION_MARKER(0x80016B98, "SCUS_942.40");
    TerrainUpdateActivation(0);
    CheckStreamRequests(0);
    return SysPostMessage(17, 0, 65534, 65534, 0, 0, 0, 0);
}

static sint32 select_sector(sint32 sector_id)
{
    uint16 flags;
    sint16 cur_sector;
    FUNCTION_MARKER(0x800820D4, "SCUS_942.40");
    if (sector_id >= level_settings.sector_count)
        EGSDebugAssert(1, NULL, diagnostic_file_terrain, 1213);
    SniperSetMode(0);
    flags = view_at(3)->flags;
    cur_sector = ((sint16)level_current_sector);
    view_at(3)->flags = (uint16)(flags & 65534);
    if (cur_sector != sector_id)
    {
        collision_update_sector_hotboxes();
        DeactivateCurrentTerrain();
        level_current_sector = ((uint16)sector_id);
        TerrainUpdateActivation(1);
    }
    return StreamSynchronous();
}

static void FlushSectorFromCache(sint32 sector_id)
{
    ANIMATION *anim;
    LEVEL_TERRAIN_CACHE_ENTRY *page;
    uint32 idx, available;
    sint32 count;
    FUNCTION_MARKER(0x80081E80, "SCUS_942.40");
    LEVEL_TERRAIN_SECTOR *sector = &level_terrain.sectors[(uint32)sector_id];
    anim = sector->animation;
    count = level_terrain.cache_count;
    sector->resource_state = LEVEL_TERRAIN_FLUSHED;
    anim->master->res = NULL;
    if (count <= 0)
        return;
    idx = 0;
    do
    {
        page = &level_terrain.cache[idx];
        if (page->animation == anim)
        {
            if (page->state < 2)
                EGSDebugAssert(1, NULL, diagnostic_file_terrain, 1171);
            available = level_terrain.available_pages;
            page->animation = NULL;
            page->sector = 0xFFFFFFFF;
            page->state = 1;
            level_terrain.available_pages = available + 1;
        }
        count = level_terrain.cache_count;
        ++idx;
    } while ((sint32)idx < count);
    return;
}

static sint32 TerrainReplaceSector(sint32 dst, sint32 src)
{
    FUNCTION_MARKER(0x80081F6C, "SCUS_942.40");
    DeactivateSector(dst);
    FlushSectorFromCache(dst);
    LEVEL_TERRAIN_FILE *target_file = &level_terrain.files[(uint32)dst];
    const LEVEL_TERRAIN_FILE *source_file = &level_terrain.files[(uint32)src];
    LEVEL_TERRAIN_FILE snapshot = *source_file;
    *target_file = snapshot;
    level_terrain.files[(uint32)dst].sector_id = (uint8)dst;
    level_sector_group_replace(dst, src);
    return ActivateSector(dst, 1);
}

static uint32 TerrainGetOriginalId(uint32 sector_id)
{
    FUNCTION_MARKER(0x800820B8, "SCUS_942.40");
    return level_terrain.files[sector_id].original_id;
}

sint32 TerrainZoom(const VEC3 *pos, sint32 sector_id)
{
    GAME_OBJECT *actor;
    sint32 cur_sector;
    FUNCTION_MARKER(0x80082178, "SCUS_942.40");
    actor = player_actor;
    JoystickGobjTeleport_ByXZLookAtPoint(actor, pos, NULL, 0);
    cur_sector = ((sint16)level_current_sector);
    if (cur_sector != sector_id)
        return select_sector(sector_id);
    return cur_sector;
}

sint32 TerrainZoomAndOrient(const VEC3 *pos, const VEC3 *dir, sint32 sector_id)
{
    sint32 cur_sector;
    FUNCTION_MARKER(0x800821D4, "SCUS_942.40");
    JoystickGobjTeleport_ByXZLookAtPoint(player_actor, pos, dir, 0);
    cur_sector = ((sint16)level_current_sector);
    if (cur_sector != sector_id)
        return select_sector(sector_id);
    return cur_sector;
}

void terrain_relocate(uint32 sector_id)
{
    LEVEL_TERRAIN_SECTOR *sector = &level_terrain.sectors[sector_id];
    ANIMATION *anim = sector->animation;
    sint32 page_sectors = level_terrain.sectors_per_block;
    if (!page_sectors || !(level_terrain.sectors_per_block << 11))
    {
        DEBUG_OUTPUT(fprintf(stderr, "Original BREAK7 terrain division at sub_80080758\n"));
        abort();
    }
    sint32 pages = level_terrain.files[sector_id].block_count / page_sectors;
    ANIMATION_RESOURCE *res = animation_terrain_bind(sector->res, sector->pages, pages, level_terrain.sectors_per_block << 11);
    animation_terrain_decode(sector->res);
    SectorActivated(sector_id);
    HotboxInit(anim);
    EGSDisplayGetSectorBox(res, anim->master);
    InitBxv(anim->master);
    ObjectSetSectorLighting((sint32)sector_id);
    ClearTerrainCachePending(sector_id);
    return;
}

void TerrainStreamCallback(STREAM_REQUEST *request)
{
    FUNCTION_MARKER(0x80080758, "SCUS_942.40");
    terrain_relocate(request->payload);
    return;
}

static void ClearTerrainCachePending(uint32 sector_id)
{
    sint32 count;
    uint32 idx;
    LEVEL_TERRAIN_CACHE_ENTRY *page;
    FUNCTION_MARKER(0x80080674, "SCUS_942.40");
    if ((sint32)level_terrain.cache_count <= 0)
        return;
    idx = 0;
    do
    {
        page = &level_terrain.cache[idx];
        if (page->sector == sector_id)
        {
            if (page->state >= 0)
                EGSDebugAssert(1, NULL, diagnostic_file_terrain, 387);
            page = &level_terrain.cache[idx];
            if ((uint32)page->state == 1)
            {
                level_terrain.available_pages -= 1;
            }
            page->state = 0;
        }
        count = level_terrain.cache_count;
        ++idx;
    } while ((sint32)idx < count);
    return;
}

static sint32 AllocateFromTerrainCache(ANIMATION *anim, LEVEL_TERRAIN_FILE *file, LEVEL_TERRAIN_CACHE_ENTRY *pages_ret[4])
{
    uint32 block_sectors, count, idx, reusable, available, allocated, sector_id;
    LEVEL_TERRAIN_CACHE_ENTRY *page, *pool;
    sint32 page_sectors, needed, oldest_tick, state, remaining;
    uint8 reused;
    FUNCTION_MARKER(0x8008012C, "SCUS_942.40");
    if (!pages_ret)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: missing native terrain page output\n"));
        abort();
    }
    block_sectors = file->block_count;
    page_sectors = level_terrain.sectors_per_block;
    count = level_terrain.cache_count;
    if (page_sectors == 0)
    {
        DEBUG_OUTPUT(fprintf(stderr, "Original sub_8008012C BREAK7 zero terrain divisor\n"));
        abort();
    }
    needed = (sint32)block_sectors / page_sectors;
    reused = 0;
    if ((sint32)count > 0)
    {
        pool = level_terrain.cache;
        for (idx = 0; (sint32)idx < (sint32)count; ++idx)
        {
            page = &pool[idx];
            if (page->animation == anim)
            {
                state = page->state;
                if (state <= 0)
                    return 0;
                if (state >= 2)
                {
                    reusable = level_terrain.reusable_pages;
                    reused = 1;
                    page->state = 0;
                    level_terrain.reusable_pages = reusable - 1;
                }
            }
        }
    }
    if (reused != 0)
        return -1;
    if ((sint32)level_terrain.reusable_pages < needed)
    {
        FindBadCacheEntries();
        if ((sint32)level_terrain.reusable_pages < needed)
        {
            DEBUG_OUTPUT(fprintf(stderr, "Original sub_8008012C BREAK0/FF terrain pool exhaustion\n"));
            abort();
        }
    }
    while ((sint32)level_terrain.available_pages < needed)
    {
        oldest_tick = 2147483647;
        count = level_terrain.cache_count;
        if ((sint32)count > 0)
        {
            pool = level_terrain.cache;
            for (idx = 0; (sint32)idx < (sint32)count; ++idx)
            {
                state = pool[idx].state;
                if (state >= 2 && state < oldest_tick)
                    oldest_tick = state;
            }
            count = level_terrain.cache_count;
        }
        if ((sint32)count > 0)
        {
            idx = 0;
            do
            {
                page = &level_terrain.cache[idx];
                if (page->state == oldest_tick)
                {
                    /* the original assertion state -1 cannot equal minimum >= 2 */
                    available = level_terrain.available_pages;
                    page->state = 1;
                    page->animation = NULL;
                    page->sector = 0xFFFFFFFF;
                    level_terrain.available_pages = available + 1;
                }
                count = level_terrain.cache_count;
                ++idx;
            } while ((sint32)idx < (sint32)count);
        }
    }
    allocated = 0;
    remaining = needed;
    if (remaining <= 0)
        return 0;
    count = level_terrain.cache_count;
    pool = level_terrain.cache;
    for (idx = 0; (sint32)idx < (sint32)count && remaining > 0; ++idx)
    {
        page = &pool[idx];
        if (page->state == 1)
        {
            if (allocated >= 4)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: Terrain allocation exceeds four native page records\n"));
                abort();
            }
            --remaining;
            page->animation = anim;
            page->file = file;
            sector_id = file->sector_id;
            reusable = level_terrain.reusable_pages;
            page->state = -1;
            page->sector = sector_id;
            pages_ret[allocated] = page;
            ++allocated;
            available = level_terrain.available_pages;
            level_terrain.reusable_pages = reusable - 1;
            level_terrain.available_pages = available - 1;
        }
    }
    return (sint32)allocated;
}

uint32 LevelGetGameObjectStartPosition(sint32 id, VEC3 *pos_ret)
{
    const LEVEL_OBJECT_DESCRIPTOR *desc;
    FUNCTION_MARKER(0x800170D8, "SCUS_942.40");
    if (id >= (sint32)level_metadata.object_count || id < 0)
        return 0;
    desc = level_object_at(id);
    pos_ret->u[0] = desc->frame.world.t[0];
    pos_ret->u[1] = desc->frame.world.t[1];
    pos_ret->u[2] = desc->frame.world.t[2];
    return 1;
}

static uint32 LevelGameObjectIsInvisibleClass(sint16 id)
{
    sint32 kind;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    FUNCTION_MARKER(0x800172B4, "SCUS_942.40");
    if (id == 666)
        kind = 666;
    else
    {
        desc = level_object_at(id);
        def_idx = desc->definition_index;
        kind = ((sint16)(uint16)level_definition_read(def_idx).classification);
    }
    switch (kind)
    {
        case 14:
        case 24:
        case 34:
        case 93:
        case 95:
        case 115:
        case 116:
        case 119:
            return 1;
        default:
            return 0;
    }
}

static uint32 ObjectReplaceSector(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8002A438, "SCUS_942.40");
    uint32 offset = 0;
    for (;;)
    {
        sint32 cur_sector = ((sint16)level_current_sector);
        sint32 sector_id = level_sector_neighbours(cur_sector)[offset];
        if (sector_id != 254)
        {
            const LEVEL_SECTOR_GROUP *group;
            sint32 idx;
            if (sector_id == 255)
                sector_id = cur_sector;
            group = level_sector_group(sector_id);
            if (group->object_count > 0)
            {
                idx = 0;
                do
                {
                    const LEVEL_OBJECT_DESCRIPTOR *desc = group->objects[(uint32)idx];
                    GAME_OBJECT *candidate = desc->actor;
                    ++idx;
                    if (actor == candidate)
                    {
                        uint32 original_id = TerrainGetOriginalId(sector_id);
                        return TerrainReplaceSector(sector_id, (sint32)(original_id + 1));
                    }
                } while (idx < group->object_count);
            }
        }
        cur_sector = ((sint16)level_current_sector);
        ++offset;
        if (sector_id == cur_sector)
            return cur_sector;
    }
}

static sint32 SectorActivated(uint32 sector_id)
{
    uint32 page_mask, bank, col;
    sint16 bank_count;
    FUNCTION_MARKER(0x80080494, "SCUS_942.40");
    LEVEL_TERRAIN_SECTOR *sector = &level_terrain.sectors[sector_id];
    ANIMATION *anim = sector->animation;
    sint32 page_sectors = level_terrain.sectors_per_block;
    if (!page_sectors)
        xport_mips_break(7);
    sint32 pages = level_terrain.files[sector_id].block_count / page_sectors;
    ANIMATION_RESOURCE *res = animation_terrain_bind(sector->res, sector->pages, pages, level_terrain.sectors_per_block << 11);
    GAME_FILE_BUFFER header = animation_res_file_span(res, 0, 140, 4);
    memcpy(&page_mask, header.data + 136, sizeof(page_mask));
    anim->master->res = res;
    sector->resource_state = LEVEL_TERRAIN_ACTIVE;
    bank = header.data[0] >> 4;
    bank_count = (sint16)vram_stream.source_count;
    res->sector_id = (sint16)(uint16)sector_id;
    if ((sint32)bank >= bank_count)
        EGSDebugAssert(1, NULL, diagnostic_file_terrain, 345);
    XASSERT(bank < VRAM_BANK_COUNT);
    if (bank >= VRAM_BANK_COUNT)
        abort();
    for (col = 0; col < VRAM_COLUMN_COUNT; ++col)
    {
        if ((page_mask & 1) != 0 && vram_stream.resident[bank][col] == 0)
            StreamVramPage(col, bank);
        page_mask >>= 1;
    }
    return GSAddAnim(anim);
}

static sint32 ActivateSector(sint32 sector_id, uint8 immediate)
{
    FUNCTION_MARKER(0x80081A30, "SCUS_942.40");
    LEVEL_TERRAIN_CACHE_ENTRY *cached_pages[4];
    uint16 sectors[4], page_sectors;
    LEVEL_TERRAIN_SECTOR *sector;
    ANIMATION *anim;
    LEVEL_TERRAIN_FILE *file;
    uint32 page_bytes, stream_pos;
    STREAM_COMPLETION callback;
    sint32 count, last, idx;
    sector = &level_terrain.sectors[(uint32)sector_id];
    anim = sector->animation;
    if (sector->resource_state == LEVEL_TERRAIN_ACTIVE || sector->resource_state == LEVEL_TERRAIN_ACTIVE_EMPTY)
        return SectorActivated(sector_id);
    file = &level_terrain.files[(uint32)sector_id];
    count = AllocateFromTerrainCache(anim, file, cached_pages);
    if (!count)
        return 0;
    last = (uint32)count - 1;
    if (count < 0)
    {
        if (sector->resource_state == LEVEL_TERRAIN_EMPTY)
            sector->resource_state = LEVEL_TERRAIN_ACTIVE_EMPTY;
        else if (sector->resource_state == LEVEL_TERRAIN_CACHED)
            sector->resource_state = LEVEL_TERRAIN_ACTIVE;
        return SectorActivated(sector_id);
    }
    page_sectors = (uint16)level_terrain.sectors_per_block;
    for (idx = 0; idx < 4; ++idx)
    {
        sectors[idx] = page_sectors;
    }
    stream_pos = CdPosToInt(&file->position);
    for (idx = 0; idx < count; ++idx)
    {
        sector->pages[idx] = cached_pages[idx]->destination;
    }
    if (last > 0)
    {
        page_bytes = level_terrain.sectors_per_block << 11;
        for (idx = last; idx > 0; --idx)
        {
            if (((uint8 *)cached_pages[idx - 1]->destination.data) + page_bytes == ((uint8 *)cached_pages[idx]->destination.data))
            {
                sectors[idx - 1] = (uint16)(sectors[idx - 1] + sectors[idx]);
                sectors[idx] = 0;
                if (idx == last)
                {
                    last = idx - 1;
                    --count;
                }
            }
        }
    }
    for (idx = 0; idx < count; ++idx)
    {
        sint16 group_sectors = (sint16)sectors[idx];
        if (group_sectors)
        {
            callback = idx < last ? STREAM_COMPLETE_FLUSHED : STREAM_COMPLETE_TERRAIN;
            STREAM_BUFFER dst = cached_pages[idx]->destination;
            dst.capacity_bytes = (uint32)(uint16)group_sectors << 11;
            StreamRequest(dst, stream_pos, group_sectors, immediate, callback, sector_id);
        }
        uint32 stream_step = level_terrain.sectors_per_block;
        if (file_byte_offsets)
            stream_step <<= 11;
        stream_pos += stream_step;
    }
    return 0;
}

sint32 TerrainGetSectorIdByName(const char *name_query)
{
    uint32 idx = 0;
    const char *name;
    sint32 count;
    FUNCTION_MARKER(0x80082044, "SCUS_942.40");
    if (level_terrain.sector_count <= 0 || !name_query)
        return -1;
    do
    {
        name = level_terrain.files[idx].name;
        if (strcmp(name, name_query) == 0)
            return idx;
        count = level_terrain.sector_count;
        ++idx;
    } while ((sint32)idx < count);
    return -1;
}
