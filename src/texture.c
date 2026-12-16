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
