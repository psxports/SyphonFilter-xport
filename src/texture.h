#ifndef TEXTURE_H
#define TEXTURE_H

#include "xport.h"
#include "common.h"

typedef struct
{
    sint16 x, y;
} TEXTURE_POINT;

typedef struct TEXTURE_ANIMATION
{
    LIST_NODE *node;
    uint8 frame_count, period;
    uint16 frame_index;
    uint8 width, height;
    uint32 last_tick;
    const TEXTURE_POINT *destination;
    const TEXTURE_POINT *frames;
} TEXTURE_ANIMATION;

extern LIST_NODE *texture_animations;

TEXTURE_ANIMATION *EGSDisplayInitTextureAnimation(const TEXTURE_POINT *dst, const TEXTURE_POINT *frames, uint8 count, uint8 period, sint32 frame_idx);
sint32 EGSDisplayStartTextureAnimation(TEXTURE_ANIMATION *anim);
sint32 EGSDisplayStopTextureAnimation(TEXTURE_ANIMATION *anim);
void EGSDisplayRunTextureAnimations(void);

void ObjectTextureAnimationsHack(void);

#include "psx.h"
#include "hog.h"

typedef struct
{
    const uint8 *data;
    uint32 bytes;
} RESOURCE_SPAN;

typedef struct TEXTURE_MOVE_SLOT TEXTURE_MOVE_SLOT;

typedef struct TEXTURE_RESOURCE
{
    RESOURCE_SPAN data;
    TEXTURE_MOVE_SLOT *move_slot;
    uint32 mode;
    PSX_RECT pixels;
    RESOURCE_SPAN pixel_data;
    PSX_RECT palette;
    RESOURCE_SPAN palette_data;
    uint32 extra;
    uint8 state;
    uint8 uploaded;
} TEXTURE_RESOURCE;

typedef struct
{
    sint16 count;
    const char *const *names;
    TEXTURE_RESOURCE *textures;
} TEXTURE_GROUP;

typedef enum
{
    COMMON_TEXTURE_IMPACT,
    COMMON_TEXTURE_FIRE,
    COMMON_TEXTURE_EXPLOSION,
    COMMON_TEXTURE_BREATH,
    COMMON_TEXTURE_VAPOUR,
    COMMON_TEXTURE_GROUP_COUNT
} COMMON_TEXTURE_GROUP;

extern const TEXTURE_GROUP common_texture_groups[COMMON_TEXTURE_GROUP_COUNT];

uint32 SpriteSetupInterface(const HOG_ARCHIVE *archive);
sint32 SetupMultiTextures(const HOG_ARCHIVE *archive, sint16 count, const TEXTURE_GROUP *groups);
const TEXTURE_RESOURCE *BulletTextureGet(uint32 material);
sint32 SpriteCreateFootFx(const HOG_ARCHIVE *archive);
const TEXTURE_RESOURCE *SpriteFootFxTextureGet(sint32 idx);

const HOG_ARCHIVE *common_texture_archive(uint8 interface_textures);
void common_texture_resources_release(void);

sint32 texture_decode(RESOURCE_SPAN data, TEXTURE_RESOURCE *tex);
sint32 texture_upload(TEXTURE_RESOURCE *tex);

typedef struct
{
    uint16 x, y, w, h;
} TEXTURE_REGION;

struct ANIMATION_RESOURCE;
void texture_material_region(uint16 page, uint16 clut, TEXTURE_REGION region);
void texture_material_terrain(const struct ANIMATION_RESOURCE *source);
uint16 texture_material_bind(uint16 page, uint16 clut, const uint16 uv[3]);
const float *texture_material_data(uint32 *cells, uint64 *revision);
void texture_material_reset(void);
void texture_material_release(void);
void texture_material_invalidate(const PSX_RECT *pixels);
void texture_material_upload(const TEXTURE_RESOURCE *texture, const PSX_RECT *pixels);

sint32 interface_palette_upload(void);

#endif
