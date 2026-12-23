#include "game.h"

#include "texture.h"

void ObjectTextureAnimationsHack(void)
{
    FUNCTION_MARKER(0x80029E40, "SCUS_942.40");
}

LIST_NODE *texture_animations;

TEXTURE_ANIMATION *EGSDisplayInitTextureAnimation(const TEXTURE_POINT *dst, const TEXTURE_POINT *frames, uint8 count, uint8 period, sint32 frame_idx)
{
    FUNCTION_MARKER(0x800CC7C4, "SCUS_942.40");
    TEXTURE_ANIMATION *anim = memory_alloc(sizeof(*anim));
    anim->width = 16;
    anim->destination = dst;
    anim->frames = frames;
    anim->frame_count = count;
    anim->height = 64;
    anim->frame_index = frame_idx < 0 ? 0 : (uint16)frame_idx;
    anim->period = period;
    anim->last_tick = 0;
    anim->node = EGSListAdd(&texture_animations, anim);
    return anim;
}

sint32 EGSDisplayStartTextureAnimation(TEXTURE_ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CC878, "SCUS_942.40");
    if (!anim)
        return 0;
    anim->node = EGSListAdd(&texture_animations, anim);
    return 1;
}

sint32 EGSDisplayStopTextureAnimation(TEXTURE_ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CC8C0, "SCUS_942.40");
    if (!anim)
        return 0;
    LIST_NODE *node = anim->node;
    if (!node)
        return 0;
    EGSListRemove(&texture_animations, node);
    return 1;
}

void EGSDisplayRunTextureAnimations(void)
{
    LIST_NODE *node;
    FUNCTION_MARKER(0x800C83C4, "SCUS_942.40");
    node = texture_animations;
    while (node)
    {
        TEXTURE_ANIMATION *anim = node->value;
        uint32 frame_idx;
        const TEXTURE_POINT *src, *dst;
        PSX_RECT rect;
        rect.w = anim->width;
        rect.h = anim->height;
        if (!anim->period)
            return;
        if ((sint32)render_frame.effect_tick < (sint32)(anim->last_tick + (uint32)anim->period))
            return;
        frame_idx = anim->frame_index;
        anim->last_tick = render_frame.effect_tick;
        src = anim->frames + (sint16)frame_idx;
        anim->frame_index = (uint16)(frame_idx + 1);
        rect.x = src->x;
        rect.y = src->y;
        dst = anim->destination;
        MoveImage(&rect, dst->x, dst->y);
        if (((sint16)anim->frame_index) == anim->frame_count)
            anim->frame_index = 0;
        node = node->next;
    }
}

#include <stdio.h>
#include <stdlib.h>

#include "render.h"

#include "psx_gpu.h"

static sint32 InterfaceHealthMeterTexture(const TEXTURE_RESOURCE *tex);

enum
{
    TEXTURE_MOVE_SLOT_COUNT = 50
};

struct TEXTURE_MOVE_SLOT
{
    sint16 x, y;
    uint8 updated;
    TEXTURE_MOVE_SLOT *next;
};

typedef struct
{
    TEXTURE_MOVE_SLOT slots[TEXTURE_MOVE_SLOT_COUNT];
    TEXTURE_MOVE_SLOT *head;
    uint16 count;
} TEXTURE_MOVE_CACHE;

static TEXTURE_MOVE_CACHE texture_move_cache;

static TEXTURE_MOVE_SLOT *texture_move_slot_alloc(sint32 line)
{
    uint16 count = texture_move_cache.count;
    uint16 next = (uint16)(count + 1);
    texture_move_cache.count = next;
    if ((sint16)next >= 50)
        EGSDebugAssert(1, NULL, diagnostic_file_egstex, line);
    // authorized sf-texture-move-slot-capacity repair
    if (count >= TEXTURE_MOVE_SLOT_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: texture move slot count %u exceeds capacity %u\n", count, TEXTURE_MOVE_SLOT_COUNT));
        abort();
    }
    return texture_move_cache.slots + count;
}

static sint32 EGSTextureCreateAnimated(TEXTURE_RESOURCE *tex, const sint16 pos[2])
{
    FUNCTION_MARKER(0x800DDD88, "SCUS_942.40");
    if (!tex)
        return 19;
    if ((uint16)pos[0] >= 1024 || (uint16)pos[1] >= 512)
        return 14;
    tex->state = 1;
    TEXTURE_MOVE_SLOT *node = texture_move_cache.head;
    if (node)
    {
        for (;;)
        {
            if (node->x == pos[0])
            {
                if (node->y == pos[1])
                {
                    tex->move_slot = node;
                    return 0;
                }
            }
            TEXTURE_MOVE_SLOT *next = node->next;
            if (next)
            {
                node = next;
                continue;
            }
            TEXTURE_MOVE_SLOT *slot = texture_move_slot_alloc(158);
            slot->x = (sint16)(uint16)pos[0];
            uint16 y = pos[1];
            slot->updated = 0;
            slot->next = NULL;
            slot->y = (sint16)y;
            tex->move_slot = slot;
            node->next = slot;
            return 0;
        }
    }
    TEXTURE_MOVE_SLOT *slot = texture_move_slot_alloc(182);
    slot->x = (sint16)(uint16)pos[0];
    uint16 y = pos[1];
    slot->updated = 0;
    slot->next = NULL;
    texture_move_cache.head = slot;
    slot->y = (sint16)y;
    tex->move_slot = slot;
    return 0;
}

static sint32 EGSTextureMove(TEXTURE_RESOURCE *tex)
{
    FUNCTION_MARKER(0x800DE058, "SCUS_942.40");
    // authorized sf-texture-move-required-slot repair
    if (!tex)
        return 19;
    if ((uint32)tex->uploaded != 1)
        return 25;
    TEXTURE_MOVE_SLOT *slot;
    if (tex->move_slot && tex->move_slot->updated == (uint32)tex->uploaded)
        return 0;
    slot = tex->move_slot;
    // authorized sf-texture-move-required-slot repair
    if (!slot)
    {
        DEBUG_OUTPUT(fputs("SF: uploaded texture has no move slot\n", stderr));
        abort();
    }
    slot->updated = 1;
    PSX_RECT rect;
    rect.x = tex->pixels.x;
    rect.y = tex->pixels.y;
    rect.w = tex->pixels.w;
    rect.h = tex->pixels.h;
    slot = tex->move_slot;
    MoveImage(&rect, slot->x, slot->y);
    PSX_RECT destination = {slot->x, slot->y, rect.w, rect.h};
    texture_material_invalidate(&destination);
    texture_material_upload(tex, &destination);
    return 0;
}

static const char *const interface_texture_names[SPRITE_RESOURCE_COUNT] = {
    "PISTOL1A.TIM", "PISTOL1B.TIM", "PISTOL4A.TIM", "PISTOL4B.TIM", "PISTOL5A.TIM", "PISTOL5B.TIM", "SHOT1A.TIM", "SHOT1B.TIM", "SHOT1C.TIM", "SHOT2A.TIM", "SHOT2B.TIM", "SHOT2C.TIM", "AS1A.TIM", "AS1B.TIM", "AS1C.TIM", "AS2A.TIM", "AS2B.TIM", "AS2C.TIM", "AS3A.TIM", "AS3B.TIM", "AS3C.TIM", "AS4A.TIM", "AS4B.TIM", "G3A.TIM", "G3B.TIM", "SNIPER1A.TIM", "SNIPER1B.TIM", "SNIPER1C.TIM", "SUPER1A.TIM", "SUPER1B.TIM", "SUPER1C.TIM", "TASERA.TIM", "TASERB.TIM", "GRENADEA.TIM", "GRENADEB.TIM", "GASGRENA.TIM", "GASGRENB.TIM", "GRENLANA.TIM", "GRENLANB.TIM", "GRENLANC.TIM", "FLASHLTA.TIM", "FLASHLTB.TIM", "SNIFFER.TIM", "FLAKA.TIM", "FLAKB.TIM", "SCOPED.TIM", "INFRA.TIM", "INFRA_R.TIM", "INFRAA.TIM", "INFRAB.TIM", "INFRAC.TIM", "SCP0.TIM", "SCP45.TIM", "SCP90.TIM", "SCP135.TIM", "SCP180.TIM", "SCP225.TIM", "SCP270.TIM", "SCP315.TIM", "KEYCARDA.TIM", "KEYCARDB.TIM", "DEVICE.TIM", "ANTIDOTA.TIM", "ANTIDOTB.TIM",
};

enum
{
    COMMON_TEXTURE_COUNT = 60,
    COMMON_FOOT_TEXTURE_FIRST = 58
};

static TEXTURE_RESOURCE common_textures[COMMON_TEXTURE_COUNT];

static const char *const impact_decals_texture_names[6] = {
    "",
    "BHOLE.TIM",
    "CBHOLE.TIM",
    "DBHOLE.TIM",
    "WBHOLE3.TIM",
    "GBHOLE2.TIM",
};

static const char *const fire_texture_names[16] = {
    "FIRE0000.TIM",
    "FIRE0001.TIM",
    "FIRE0002.TIM",
    "FIRE0003.TIM",
    "FIRE0004.TIM",
    "FIRE0005.TIM",
    "FIRE0006.TIM",
    "FIRE0007.TIM",
    "FIRE0008.TIM",
    "FIRE0009.TIM",
    "FIRE0010.TIM",
    "FIRE0011.TIM",
    "FIRE0012.TIM",
    "FIRE0013.TIM",
    "FIRE0014.TIM",
    "FIRE0015.TIM",
};

static const char *const explosion_texture_names[12] = {
    "EXPL000.TIM",
    "EXPL001.TIM",
    "EXPL002.TIM",
    "EXPL003.TIM",
    "EXPL004.TIM",
    "EXPL005.TIM",
    "EXPL006.TIM",
    "EXPL007.TIM",
    "EXPL008.TIM",
    "EXPL009.TIM",
    "EXPL010.TIM",
    "EXPL011.TIM",
};

static const char *const breath_texture_names[16] = {
    "BRETH00.TIM",
    "BRETH01.TIM",
    "BRETH02.TIM",
    "BRETH03.TIM",
    "BRETH04.TIM",
    "BRETH05.TIM",
    "BRETH06.TIM",
    "BRETH07.TIM",
    "BRETH08.TIM",
    "BRETH09.TIM",
    "BRETH10.TIM",
    "BRETH11.TIM",
    "BRETH12.TIM",
    "BRETH13.TIM",
    "BRETH14.TIM",
    "BRETH15.TIM",
};

static const char *const vapour_texture_names[8] = {
    "VAPOR000.TIM",
    "VAPOR001.TIM",
    "VAPOR002.TIM",
    "VAPOR003.TIM",
    "VAPOR004.TIM",
    "VAPOR005.TIM",
    "VAPOR006.TIM",
    "VAPOR007.TIM",
};

const TEXTURE_GROUP common_texture_groups[COMMON_TEXTURE_GROUP_COUNT] = {
    {6,  impact_decals_texture_names, common_textures + 52},
    {16, fire_texture_names,          common_textures + 36},
    {12, explosion_texture_names,     common_textures + 24},
    {16, breath_texture_names,        common_textures + 0 },
    {8,  vapour_texture_names,        common_textures + 16},
};

enum
{
    INTERFACE_PALETTE_COLOURS = 256,
    INTERFACE_PALETTE_OPAQUE_SLOT = 205
};

typedef struct
{
    PSX_RECT rectangle;
    uint16 colours[INTERFACE_PALETTE_COLOURS];
} INTERFACE_PALETTE;

static INTERFACE_PALETTE interface_palette;

static HOG_ARCHIVE common_texture_archives[2];

const HOG_ARCHIVE *common_texture_archive(uint8 interface_textures)
{
    static const char *const filenames[2] = {"\\COMMON\\INTRFACE.HOG;1", "\\COMMON\\SPFX.HOG;1"};
    uint32 idx = interface_textures ? 0 : 1;
    HOG_ARCHIVE *archive = common_texture_archives + idx;
    GAME_FILE *file = NULL;
    uint8 *data = NULL;
    uint32 length, capacity, transferred;
    sint32 status, close_status;
    if (archive->data)
        return archive;
    /* authorized sf-common-texture-archive-input boundary */
    if (game_file_open(filenames[idx], &file))
        goto invalid;
    length = file->size;
    if (EGSFileGetFileSize(file, &capacity) || length < sizeof(HOG_HEADER) || length > capacity)
        goto invalid;
    data = malloc(capacity);
    if (!data)
        goto invalid;
    status = game_file_read(file, data, capacity, &transferred);
    close_status = game_file_close(&file);
    if (status || close_status || transferred != length)
        goto invalid;
    *archive = (HOG_ARCHIVE){data, length, capacity};
    return archive;
invalid:
    if (file)
        game_file_close(&file);
    free(data);
    DEBUG_OUTPUT(fprintf(stderr, "SF: required common texture archive could not load: %s\n", filenames[idx]));
    abort();
}

void common_texture_resources_release(void)
{
    texture_material_release();
    for (uint32 idx = 0; idx < COMMON_TEXTURE_COUNT; ++idx)
    {
        common_textures[idx] = (TEXTURE_RESOURCE){0};
    }
    for (uint32 idx = 0; idx < 2; ++idx)
    {
        free(common_texture_archives[idx].data);
        common_texture_archives[idx] = (HOG_ARCHIVE){0};
    }
}

sint32 texture_decode(RESOURCE_SPAN data, TEXTURE_RESOURCE *tex)
{
    FUNCTION_MARKER(0x800DDD24, "SCUS_942.40");
    GpuTimImage image;
    uint32 magic;
    if (!tex)
        abort();
    tex->data = data;
    if (!data.data || data.bytes < sizeof(magic))
        return 19;
    memcpy(&magic, data.data, sizeof(magic));
    if (magic != 16)
        return 19;
    if (!gpu_read_tim_body(data.data + sizeof(magic), data.bytes - sizeof(magic), &image))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: invalid native TIM body\n"));
        abort();
    }
    tex->mode = image.mode;
    tex->pixels = image.pixels;
    tex->pixel_data.data = image.pixel_data;
    tex->pixel_data.bytes = data.bytes - (uint32)(image.pixel_data - data.data);
    tex->palette = image.clut;
    if (image.mode & 8)
    {
        tex->palette_data.data = image.clut_data;
        tex->palette_data.bytes = data.bytes - (uint32)(image.clut_data - data.data);
    }
    else
    {
        tex->palette_data.data = NULL;
        tex->palette_data.bytes = 0;
    }
    tex->extra = 0;
    tex->uploaded = 0;
    tex->state = 0;
    return 0;
}

sint32 texture_upload(TEXTURE_RESOURCE *tex)
{
    FUNCTION_MARKER(0x800DDF84, "SCUS_942.40");
    PSX_RECT rect;
    DrawSync(0);
    if (!tex)
        abort();
    rect = tex->pixels;
    graphics_upload(&rect, tex->pixel_data);
    if (tex->mode & 8)
    {
        rect = tex->palette;
        graphics_upload(&rect, tex->palette_data);
    }
    tex->uploaded = 1;
    texture_material_upload(tex, &tex->pixels);
    return 0;
}

static sint32 SpriteInitTextureRam(const HOG_ARCHIVE *archive, const char *name, TEXTURE_RESOURCE *tex)
{
    GAME_FILE_BUFFER entry;
    FUNCTION_MARKER(0x80039718, "SCUS_942.40");
    if (hog_find_entry_buffer(archive, name, &entry) != 0)
        return 0;
    return texture_decode((RESOURCE_SPAN){entry.data, entry.size}, tex) == 0;
}

uint32 SpriteSetupInterface(const HOG_ARCHIVE *archive)
{
    FUNCTION_MARKER(0x80039CF4, "SCUS_942.40");
    uint32 idx, result = 0;
    TEXTURE_RESOURCE tex;
    tex.move_slot = NULL;
    for (idx = 0; idx < SPRITE_RESOURCE_COUNT; ++idx)
    {
        const char *name = interface_texture_names[idx];
        SPRITE *spr = SpriteGet(idx);
        result = SpriteInitTextureRam(archive, name, &tex);
        if ((uint8)result)
        {
            if (texture_upload(&tex) != 0)
                result = 0;
            if (EGSTextureCreateSprite(&tex, spr, 128, 128, 0, 0) != 0)
                result = 0;
            spr->image.r = 255;
            spr->image.g = 255;
            spr->image.b = 255;
            if (idx == 0)
                InterfaceHealthMeterTexture(&tex);
            EGSTextureSetSpriteTransparency(spr, idx - 44 < 15 ? 0 : 4);
        }
    }
    return (uint8)result;
}

sint32 SetupMultiTextures(const HOG_ARCHIVE *archive, sint16 count, const TEXTURE_GROUP *groups)
{
    uint32 result = 1;
    FUNCTION_MARKER(0x80039E38, "SCUS_942.40");
    if (count <= 0)
        return 1;
    for (sint32 group_idx = 0; group_idx < count; ++group_idx)
    {
        sint32 entries = groups[group_idx].count;
        for (sint32 tex_idx = 0; tex_idx < entries; ++tex_idx)
        {
            const char *name = groups[group_idx].names[tex_idx];
            if (name[0])
            {
                result = SpriteInitTextureRam(archive, name, groups[group_idx].textures + tex_idx);
                if ((uint8)result && texture_upload(groups[group_idx].textures + tex_idx) != 0)
                    result = 0;
            }
        }
    }
    return (uint8)result;
}

static const uint8 impact_texture_indices[26] = {0, 0, 1, 0, 0, 5, 5, 0, 0, 0, 5, 2, 3, 0, 0, 0, 0, 0, 2, 0, 4, 5, 5, 0, 0, 0};

const TEXTURE_RESOURCE *BulletTextureGet(uint32 material)
{
    uint32 idx;
    FUNCTION_MARKER(0x80039F84, "SCUS_942.40");
    idx = material < 26 ? impact_texture_indices[material] : 2;
    return idx ? common_texture_groups[COMMON_TEXTURE_IMPACT].textures + idx : NULL;
}

sint32 SpriteCreateFootFx(const HOG_ARCHIVE *archive)
{
    FUNCTION_MARKER(0x80039FDC, "SCUS_942.40");
    SpriteInitTextureRam(archive, "SNOPRTR.TIM", common_textures + COMMON_FOOT_TEXTURE_FIRST);
    return SpriteInitTextureRam(archive, "SNOPRTL.TIM", common_textures + COMMON_FOOT_TEXTURE_FIRST + 1);
}

const TEXTURE_RESOURCE *SpriteFootFxTextureGet(sint32 idx)
{
    FUNCTION_MARKER(0x8003A02C, "SCUS_942.40");
    XASSERT((uint32)idx < 2);
    return common_textures + COMMON_FOOT_TEXTURE_FIRST + idx;
}

static sint32 InterfaceHealthMeterTexture(const TEXTURE_RESOURCE *tex)
{
    uint32 bytes, idx;
    uint16 colour;
    FUNCTION_MARKER(0x8003FD24, "SCUS_942.40");
    if (!tex)
        abort();
    interface_palette.rectangle = tex->palette;
    /* authorized sf-interface-palette-span repair */
    if (tex->palette.w < 0 || tex->palette.w > INTERFACE_PALETTE_COLOURS)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: interface palette width exceeds its owner\n"));
        abort();
    }
    bytes = (uint32)tex->palette.w * sizeof(uint16);
    if (bytes > tex->palette_data.bytes || bytes && !tex->palette_data.data)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: interface palette source span is too short\n"));
        abort();
    }
    if (bytes)
        memcpy(interface_palette.colours, tex->palette_data.data, bytes);
    for (idx = 0; idx < INTERFACE_PALETTE_COLOURS; ++idx)
    {
        colour = interface_palette.colours[idx];
        if ((colour & 0x7FFF) != 0)
            interface_palette.colours[idx] = colour | 0x8000;
    }
    colour = interface_palette.colours[INTERFACE_PALETTE_OPAQUE_SLOT] & 0x7FFF;
    interface_palette.colours[INTERFACE_PALETTE_OPAQUE_SLOT] = colour;
    return colour;
}

sint32 interface_palette_upload(void)
{
    RESOURCE_SPAN pixels = {(const uint8 *)interface_palette.colours, sizeof(interface_palette.colours)};
    return graphics_upload(&interface_palette.rectangle, pixels);
}

/* native image metadata; no source names, level IDs or geometry fingerprints */
typedef struct TEXTURE_MATERIAL
{
    struct TEXTURE_MATERIAL *next;
    uint16 page, clut;
    TEXTURE_REGION *regions;
    uint32 count, capacity;
} TEXTURE_MATERIAL;

typedef struct
{
    TEXTURE_MATERIAL *material;
    TEXTURE_REGION query;
} TEXTURE_BINDING;

typedef struct
{
    PSX_RECT pixels, palette;
    uint32 mode;
    uint8 valid;
} TEXTURE_IMAGE;

static TEXTURE_MATERIAL *texture_materials;
static TEXTURE_BINDING *texture_bindings;
static TEXTURE_IMAGE *texture_images;
static float *texture_cells;
static uint32 texture_binding_count, texture_binding_capacity;
static uint32 texture_image_count, texture_image_capacity;
static uint32 texture_cell_count, texture_cell_capacity;
static uint64 texture_revision = 1, texture_packed_revision;

static void *texture_reserve(void *data, uint32 *capacity, uint32 count, size_t stride)
{
    if (count <= *capacity)
    {
        return data;
    }
    uint32 next = *capacity && *capacity <= 0x7FFFFFFFu ? *capacity * 2 : 16;
    if (next < count)
    {
        next = count;
    }
    if ((uint64)next * stride > (size_t)-1)
    {
        abort();
    }
    void *result = realloc(data, (size_t)next * stride);
    if (!result)
    {
        abort();
    }
    *capacity = next;
    return result;
}

static TEXTURE_MATERIAL *texture_material(uint16 page, uint16 clut)
{
    page &= (uint16)~0x60u;
    for (TEXTURE_MATERIAL *material = texture_materials; material; material = material->next)
    {
        if (material->page == page && material->clut == clut)
        {
            return material;
        }
    }
    TEXTURE_MATERIAL *material = calloc(1, sizeof(*material));
    if (!material)
    {
        abort();
    }
    material->page = page;
    material->clut = clut;
    material->next = texture_materials;
    texture_materials = material;
    return material;
}

void texture_material_region(uint16 page, uint16 clut, TEXTURE_REGION region)
{
    if (!region.w || !region.h || region.x + region.w > 256 || region.y + region.h > 256)
    {
        return;
    }
    TEXTURE_MATERIAL *material = texture_material(page, clut);
    for (uint32 idx = 0; idx < material->count; ++idx)
    {
        if (!memcmp(&material->regions[idx], &region, sizeof(region)))
        {
            return;
        }
    }
    material->regions = texture_reserve(material->regions, &material->capacity, material->count + 1, sizeof(*material->regions));
    material->regions[material->count++] = region;
    ++texture_revision;
}

void texture_material_terrain(const ANIMATION_RESOURCE *source)
{
    if (!source || source->kind != ANIMATION_RESOURCE_EMD)
    {
        return;
    }
    uint32 bytes = animation_res_file_size(source);
    for (uint32 sector = 0; sector < source->sector_count; ++sector)
    {
        uint32 offset = source->sectors[sector].file_offset;
        EMD_GEOMETRY_FILE geometry;
        animation_res_file_read(source, offset, &geometry, sizeof(geometry));
        uint64 end = (uint64)offset + sizeof(geometry) + (uint64)(uint16)geometry.polygon_count * sizeof(EMD_PRIMITIVE_FILE);
        if (geometry.polygon_count < 0 || end > bytes)
        {
            abort();
        }
        for (sint32 face = 0; face < geometry.polygon_count; ++face)
        {
            EMD_PRIMITIVE_FILE primitive;
            animation_res_file_read(source, offset + sizeof(geometry) + (uint32)face * sizeof(primitive), &primitive, sizeof(primitive));
            if (!(primitive.uv0_flags & 0x80000000u) || !(primitive.uv0_flags & 0x7FFF0000u))
            {
                continue;
            }
            TEXTURE_REGION region = {(uint8)primitive.uv0_flags, (uint8)(primitive.uv0_flags >> 8), primitive.uv2_indices & 0x800 ? 16 : 32, primitive.uv2_indices & 0x100 ? 32 : 64};
            texture_material_region((uint16)(primitive.uv1_index >> 16 & 255), (uint16)(primitive.uv0_flags >> 16 & 0x7C0 | 0x7830), region);
        }
    }
}

uint16 texture_material_bind(uint16 page, uint16 clut, const uint16 uv[3])
{
    TEXTURE_REGION query = {255, 255, 0, 0};
    uint32 right = 0, bottom = 0;
    for (uint32 corner = 0; corner < 3; ++corner)
    {
        uint32 u = uv[corner] & 255, v = uv[corner] >> 8;
        if (u < query.x)
        {
            query.x = (uint16)u;
        }
        if (v < query.y)
        {
            query.y = (uint16)v;
        }
        if (u > right)
        {
            right = u;
        }
        if (v > bottom)
        {
            bottom = v;
        }
    }
    query.w = (uint16)(right - query.x + 1);
    query.h = (uint16)(bottom - query.y + 1);
    TEXTURE_MATERIAL *material = texture_material(page, clut);
    for (uint32 idx = 0; idx < texture_binding_count; ++idx)
    {
        if (texture_bindings[idx].material == material && !memcmp(&texture_bindings[idx].query, &query, sizeof(query)))
        {
            return (uint16)(idx + 1);
        }
    }
    if (texture_binding_count == 65535)
    {
        return 0;
    }
    texture_bindings = texture_reserve(texture_bindings, &texture_binding_capacity, texture_binding_count + 1, sizeof(*texture_bindings));
    texture_bindings[texture_binding_count++] = (TEXTURE_BINDING){material, query};
    ++texture_revision;
    return (uint16)texture_binding_count;
}

static uint8 texture_rect_overlap(const PSX_RECT *a, const PSX_RECT *b)
{
    return a->w > 0 && a->h > 0 && b->w > 0 && b->h > 0 && a->x < b->x + b->w && b->x < a->x + a->w && a->y < b->y + b->h && b->y < a->y + a->h;
}

void texture_material_invalidate(const PSX_RECT *pixels)
{
    for (uint32 idx = 0; idx < texture_image_count; ++idx)
    {
        TEXTURE_IMAGE *image = &texture_images[idx];
        if (image->valid && texture_rect_overlap(&image->pixels, pixels))
        {
            image->valid = 0;
            ++texture_revision;
        }
    }
}

void texture_material_upload(const TEXTURE_RESOURCE *texture, const PSX_RECT *pixels)
{
    if (!texture || !pixels || pixels->w <= 0 || pixels->h <= 0 || (texture->mode & 3) == 3)
    {
        return;
    }
    uint32 idx = 0;
    for (; idx < texture_image_count; ++idx)
    {
        if (!texture_images[idx].valid)
        {
            break;
        }
    }
    if (idx == texture_image_count)
    {
        texture_images = texture_reserve(texture_images, &texture_image_capacity, texture_image_count + 1, sizeof(*texture_images));
        ++texture_image_count;
    }
    texture_images[idx] = (TEXTURE_IMAGE){*pixels, texture->palette, texture->mode, 1};
    ++texture_revision;
}

static uint8 texture_image_region(const TEXTURE_IMAGE *image, const TEXTURE_MATERIAL *material, TEXTURE_REGION *region)
{
    uint32 depth = material->page >> 7 & 3;
    if (!image->valid || depth != (image->mode & 3) || depth == 3)
    {
        return 0;
    }
    if (depth < 2)
    {
        sint32 x = (material->clut & 63) * 16, y = material->clut >> 6;
        if (!(image->mode & 8) || x < image->palette.x || x + (depth ? 256 : 16) > image->palette.x + image->palette.w || y < image->palette.y || y >= image->palette.y + image->palette.h)
        {
            return 0;
        }
    }
    sint32 scale = depth == 0 ? 4 : depth == 1 ? 2 : 1;
    sint32 x = (image->pixels.x - (material->page & 15) * 64) * scale;
    sint32 y = image->pixels.y - ((material->page & 16) ? 256 : 0);
    sint32 right = x + image->pixels.w * scale, bottom = y + image->pixels.h;
    if (x < 0)
    {
        x = 0;
    }
    if (y < 0)
    {
        y = 0;
    }
    if (right > 256)
    {
        right = 256;
    }
    if (bottom > 256)
    {
        bottom = 256;
    }
    if (right <= x || bottom <= y)
    {
        return 0;
    }
    *region = (TEXTURE_REGION){(uint16)x, (uint16)y, (uint16)(right - x), (uint16)(bottom - y)};
    return 1;
}

static void texture_binding_region(const TEXTURE_BINDING *binding, TEXTURE_REGION region, uint32 first)
{
    const TEXTURE_REGION *query = &binding->query;
    if (region.x >= query->x + query->w || query->x >= region.x + region.w || region.y >= query->y + query->h || query->y >= region.y + region.h)
    {
        return;
    }
    for (uint32 idx = first; idx < texture_cell_count; ++idx)
    {
        const float *cell = texture_cells + idx * 4;
        if (cell[0] == region.x && cell[1] == region.y && cell[2] == region.w && cell[3] == region.h)
        {
            return;
        }
    }
    if (texture_cell_count == 0xFFFFFFu)
    {
        abort();
    }
    texture_cells = texture_reserve(texture_cells, &texture_cell_capacity, texture_cell_count + 1, 4 * sizeof(*texture_cells));
    float *cell = texture_cells + texture_cell_count++ * 4;
    cell[0] = region.x;
    cell[1] = region.y;
    cell[2] = region.w;
    cell[3] = region.h;
}

const float *texture_material_data(uint32 *cells, uint64 *revision)
{
    if (texture_packed_revision != texture_revision)
    {
        texture_cell_count = texture_binding_count ? texture_binding_count : 1;
        texture_cells = texture_reserve(texture_cells, &texture_cell_capacity, texture_cell_count, 4 * sizeof(*texture_cells));
        memset(texture_cells, 0, (size_t)texture_cell_count * 4 * sizeof(*texture_cells));
        for (uint32 idx = 0; idx < texture_binding_count; ++idx)
        {
            const TEXTURE_BINDING *binding = &texture_bindings[idx];
            uint32 first = texture_cell_count;
            for (uint32 region = 0; region < binding->material->count; ++region)
            {
                texture_binding_region(binding, binding->material->regions[region], first);
            }
            for (uint32 image = 0; image < texture_image_count; ++image)
            {
                TEXTURE_REGION region;
                if (texture_image_region(&texture_images[image], binding->material, &region))
                {
                    texture_binding_region(binding, region, first);
                }
            }
            texture_cells[idx * 4] = (float)first;
            texture_cells[idx * 4 + 1] = (float)(texture_cell_count - first);
        }
        texture_packed_revision = texture_revision;
    }
    *cells = texture_cell_count;
    *revision = texture_packed_revision;
    return texture_cells;
}

void texture_material_reset(void)
{
    while (texture_materials)
    {
        TEXTURE_MATERIAL *next = texture_materials->next;
        free(texture_materials->regions);
        free(texture_materials);
        texture_materials = next;
    }
    free(texture_bindings);
    texture_bindings = NULL;
    texture_binding_count = texture_binding_capacity = 0;
    free(texture_cells);
    texture_cells = NULL;
    texture_cell_count = texture_cell_capacity = 0;
    ++texture_revision;
}

void texture_material_release(void)
{
    texture_material_reset();
    free(texture_images);
    texture_images = NULL;
    texture_image_count = texture_image_capacity = 0;
}
