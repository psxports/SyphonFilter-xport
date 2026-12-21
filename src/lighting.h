#ifndef LIGHTING_H
#define LIGHTING_H

#include "common.h"
#include "xport.h"
#include "emd.h"
#include "animation.h"
#include "frame.h"

typedef struct
{
    LIST_NODE *node;
    FRAME *frame;
    ANIMATION *animation;
    uint32 colour;
    VEC3S position;
    uint16 radius;
    sint32 sample_count;
    RGB32 sum;
    ANIMATION *sample_target;
} POINT_SOURCE;

enum
{
    POINT_SOURCE_LIMIT = 10,
    POINT_SOURCE_STORAGE_COUNT = POINT_SOURCE_LIMIT + 1
};

enum
{
    POINT_SOURCE_SELECTION_COUNT = 3
};

typedef struct
{
    POINT_SOURCE *source;
    VEC4S coords;
} POINT_SOURCE_SELECTION;

typedef struct
{
    LIST_NODE *sources;
    POINT_SOURCE prepared[POINT_SOURCE_STORAGE_COUNT];
    POINT_SOURCE_SELECTION selected[POINT_SOURCE_SELECTION_COUNT];
    uint32 source_radius;
    sint16 vertical_radius;
    sint32 face_radius;
    sint32 prepared_count;
    uint8 player_sampling_enabled;
    uint32 published_count;
} POINT_LIGHTING;

typedef struct
{
    POINT_SOURCE source;
    FRAME *frame;
} PARTICLE_POINT_SOURCE;

enum
{
    PARTICLE_LIGHT_EFFECT,
    PARTICLE_LIGHT_FIRE,
    PARTICLE_LIGHT_COUNT
};

extern PARTICLE_POINT_SOURCE particle_point_sources[PARTICLE_LIGHT_COUNT];
extern POINT_SOURCE player_flashlight_source;
extern VEC4 particle_fire_position;

extern POINT_LIGHTING point_lighting;
extern ANIMATION camera_face_animation;

void point_lighting_set_radii(sint32 source_radius, sint32 face_radius);
void point_lighting_set_vertical_radius(sint16 radius);

void EGSDisplayPointSourceInit(POINT_SOURCE *source);
void EGSDisplayPointSourceFrame(POINT_SOURCE *source, FRAME *frame);
void EGSDisplayPointSourceParams(POINT_SOURCE *source, uint16 radius, uint32 colour);
uint32 EGSDisplayPointSourceOn(POINT_SOURCE *source);
uint32 EGSDisplayPointSourceOff(POINT_SOURCE *source);
sint32 InitPointSources(ANIMATION *anim);

void FinalizePointSources(void);

void point_source_sample_vertices(sint32 light_count, sint32 vertical_radius, uint32 packed_xy0, uint32 packed_xy1, uint32 packed_xy2, EMD_PROJECTED_VERTEX *projected, uint32 mode, uint32 channel_mask, EMD_VERTEX_CURSOR *cursor);

uint32 light_sum(uint32 colour, uint32 increment, uint32 channel_mask);
uint32 light_shade(uint32 colour, uint32 packed_xy, sint32 depth, uint32 falloff_shifts, sint32 intensity, sint32 threshold, uint32 light_mask, uint32 channel_mask);
uint32 point_shade(uint32 colour, uint32 packed_xy, sint32 depth, uint32 falloff_shifts, sint32 intensity, sint32 threshold, uint32 light_mask, uint32 channel_mask);

typedef struct
{
    uint32 count;

    union
    {
        struct
        {
            uint32 red, green, blue;
        };

        uint32 rgb[3];
    };
} LIGHT_SUM;

typedef struct
{
    VEC3S coordinates;
    LIGHT_SUM sum;
} TERRAIN_LIGHT_SAMPLE;

typedef struct
{
    uint32 file_offset;
    uint32 count;
    uint32 cursor;
    sint32 direction;
    uint8 cursor_valid;
} TERRAIN_LIGHT_SCRIPT;

typedef struct
{
    uint16 tag;
    uint16 script_offset;
} TERRAIN_LIGHT_ENTRY;

struct TERRAIN_LIGHT_TABLE
{
    ANIMATION_RESOURCE *res;
    uint32 file_offset;
    TERRAIN_LIGHT_ENTRY entries[16];
    TERRAIN_LIGHT_SCRIPT scripts[16];
    uint32 script_count;
};

void terrain_light_table_decode(ANIMATION_RESOURCE *resource, TERRAIN_LIGHT_TABLE *table);
TERRAIN_LIGHT_TABLE *EGSDisplayGetSectorLightArray(const ANIMATION_RESOURCE *resource);
sint32 EGSDisplayFindSectorWithLight(const ANIMATION *anim, sint32 identity);
uint32 EGSDisplaySectorLight(ANIMATION_RESOURCE *resource, sint32 identity, uint32 add);
void EGSDisplayRunAnimatedLights(ANIMATION_RESOURCE *resource, sint32 accumulator);
void EGSDisplayKillAnimatedLight(ANIMATION_RESOURCE *resource, sint32 identity, sint32 colour_sum);

ANIMATION *EGSDisplayGetPointSector(const VEC3 *pos);

sint32 EGSDisplayHMDInActiveSector(const ANIMATION *anim);
sint32 EGSDisplayGetAnimSector(const ANIMATION *anim);

sint32 EGSDisplayCalculateHMDTerrainLighting(LIST_NODE *head, const ANIMATION *anim, RGB16 *out);

#include "psx.h"

typedef void (*FLASHLIGHT_CHANGE_CALLBACK)(uint8 enabled);

void EGSDebugAssertCallback(FLASHLIGHT_CHANGE_CALLBACK callback);
void player_set_flashlight_enabled(uint8 enabled);

typedef struct FLASHLIGHT
{
    LIST_NODE *node;
    uint32 flags;
    const MATRIX *matrix;
    sint32 intensity;
    uint32 falloff;
    uint32 depth_shift;
    sint32 threshold;
    uint32 mask;
    MATRIX cached_view;
} FLASHLIGHT;

typedef struct
{
    uint32 remaining;
    sint32 intensity;
} DISPLAY_FLASH;

extern DISPLAY_FLASH display_flash;

uint32 EGSDisplaySetFlashTime(uint32 duration);

extern LIST_NODE *flashlights;
extern FLASHLIGHT player_flashlight, fog_flashlight;
extern FLASHLIGHT chopper_flashlight, subway_flashlight, subway3_flashlight;

sint32 flashlight_init(FLASHLIGHT *light);
void flashlight_set_matrix(FLASHLIGHT *light, const MATRIX *matrix, uint8 enabled);
void flashlight_set_params(FLASHLIGHT *light, uint32 intensity, uint32 falloff, uint32 depth_shift);
uint32 flashlight_on(FLASHLIGHT *light);
uint32 flashlight_off(FLASHLIGHT *light);

#endif
