#include "pickup.h"
#include "sound.h"
#include "runtime.h"
#include "object.h"
#include "init.h"
#include "audio.h"
#include "level.h"
#include "psx_gpu.h"
#include "text.h"
#include "collision.h"
#include "target.h"
#include "movie.h"
#include "weapon.h"
#include "hmd.h"
#include "save.h"
#include "player.h"
#include "game.h"
#include "camera.h"
#include "npc.h"
#include "mission.h"
#include "events.h"
#include "interface.h"

static void init_keycard_output_failure(sint16 id, const char *producer);
static const LEVEL_INITIALIZER *const level_initializers[21] = {
    &subway_level_initializer, &subway2_level_initializer, &subway3_level_initializer, &park_level_initializer, &park2_level_initializer, &museum_level_initializer, &museum2_level_initializer, &baseext_level_initializer, &bunker_level_initializer, &chopper_level_initializer, &baseext2_level_initializer, &church_level_initializer, &church_level_initializer, &catacomb_level_initializer, &whouse_level_initializer, &whouse2_level_initializer, &inwhouse_level_initializer, &cave_level_initializer, &cave2_level_initializer, &silo_level_initializer, &subway_level_initializer,
};

static const PSX_RECT init_vram_page_rectangle = {0, 0, 64, 256};
static const PSX_RECT init_palette_rectangle = {768, 480, 256, 32};

static void init_load_model_variant(uint32 idx, uint32 variant);
static void init_model_output_failure(sint16 id, const char *operation);
static void init_large_object(GAME_OBJECT *actor);
static uint32 init_relink_model(GAME_OBJECT *actor, const GAME_OBJECT *ref);
static void init_upload_image(const PSX_RECT *region, const HOG_ARCHIVE *archive, uint32 offset);
OBJECT_PARAMETERS *LevelCreateGOBJ(sint16 id, const ANIMATION_CLIPS *clips_override);
sint32 loading_marker(sint16 offset);
void mission_briefing_display_loading(void);
sint32 LevelSpecificInit(sint32 phase);
sint32 loading_draw(uint8 enabled, sint32 progress);
void ObjectMakeMinimumBox(GAME_OBJECT *actor, sint32 x, sint32 y, sint32 z);
void ObjectMakeMaximumBox(GAME_OBJECT *actor, sint32 x, sint32 y, sint32 z);
void ObjectRaiseTopOfBoxIfTooShort(GAME_OBJECT *actor, sint32 span);
sint32 UseObjectTeleportCameraSetup(GAME_OBJECT *actor);
uint32 AUTOPICKUPObjInit(GAME_OBJECT *actor);
sint32 COMPUTERObjInit(GAME_OBJECT *actor, sint32 kind);
void DOORObjInit(GAME_OBJECT *actor, sint32 kind);
uint32 EFFECTSObjInit(GAME_OBJECT *entity, sint32 type);
uint32 EFFECTS2ObjInit(GAME_OBJECT *entity);
uint32 ELEVATORObjInit(GAME_OBJECT *actor, sint32 kind);
uint32 FIREObjInit(GAME_OBJECT *entity, sint32 type);
uint32 GENObjInit(GAME_OBJECT *entity);
uint32 INTERACTObjInit(GAME_OBJECT *entity, sint32 type);
uint32 LASERObjInit(GAME_OBJECT *actor);
sint32 LIGHTObjInit(GAME_OBJECT *actor, sint32 kind);
sint32 PICKUPObjInit(GAME_OBJECT *actor);
uint32 SWITCHObjInit(GAME_OBJECT *entity, sint32 type);
uint32 ObjectSetupCar(sint16 id);
uint32 TGTObjInit(GAME_OBJECT *entity, sint32 type);

uint32 CASAnimInit(void);
static void SetupTerrain(uint32 sectors_per_block, uint8 preload);
static uint32 WeaponInit(void);
uint32 PathSetupEX(GAME_OBJECT *record, uint8 mode);
sint32 LoadPlayerAnimations(uint8 common);
static sint32 player_collision_init(GAME_OBJECT *record);
uint32 GameCameraScrimInit(void);

static void catalogue(uint8 embedded);
static void settings(void);
static sint32 populate(void);
static void textures(const char *path);
static OBJECT_PARAMETERS *keycard(sint16 id);
static uint32 resolve_reference(GAME_OBJECT *actor);

static void init_keycard_output_failure(sint16 id, const char *producer)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: INIT keycard %d: %s failed\n", (int)id, producer));
    abort();
}

static void init_load_model_variant(uint32 idx, uint32 variant)
{
    LEVEL_DEFINITION_REF definition;
    uint32 attempt, len;
    GAME_FILE_BUFFER src;
    ANIMATION_RESOURCE *res;
    char *name;
    static const char *const extensions[3] = {".GMD", ".HMD", ".EMD"};
    definition = level_definition_ref(idx);
    name = level_definition_read_ref(definition).model[variant].name;
    if ((uint8)name[0] == 0u)
        return;
    for (attempt = 0; attempt < 3; ++attempt)
    {
        definition = level_definition_ref(idx);
        len = (uint32)strlen(level_definition_read_ref(definition).model[variant].name);
        level_definition_read_ref(definition).model[variant].name[len - 4] = '\0';
        definition = level_definition_ref(idx);
        name = level_definition_read_ref(definition).model[variant].name;
        strcat(name, extensions[attempt]);
        definition = level_definition_ref(idx);
        name = level_definition_read_ref(definition).model[variant].name;
        if (hog_find_entry_buffer(&level_resource.models, name, &src) == 0)
        {
            res = animation_res_import(&level_resource.native_models, &src, (ANIMATION_RESOURCE_KIND)attempt);
            level_definition_set_model_resource(definition, variant, res);
            return;
        }
    }
}

static void init_model_output_failure(sint16 id, const char *operation)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: INIT model %d: %s did not produce required output\n", (int)id, operation));
    abort();
}

static void init_large_object(GAME_OBJECT *actor)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    sint32 large;
    anim = actor->animation;
    master = anim->master;
    large = (sint32)(((uint32)master->bounds[1].vx) - ((uint32)master->bounds[0].vx)) >= 97;
    if (!large)
    {
        large = (sint32)(((uint32)master->bounds[1].vz) - ((uint32)master->bounds[0].vz)) >= 97;
    }
    if (large)
    {
        anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
        master = actor->animation->master;
        master->flags |= 0x8000;
    }
}

static uint32 init_relink_model(GAME_OBJECT *actor, const GAME_OBJECT *ref)
{
    MATRIX matrix;
    FRAME *frame = actor->animation->frame;
    FRAME *parent;
    uint32 idx;
    if (frame == NULL)
        return 0;
    /* authorized sf-init-relink-matrix-padding repair */
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    matrix.m[0][0] = frame->world.m[0][0];
    for (idx = 1; idx < 9; ++idx)
    {
        uint16 coeff = frame->world.m[idx / 3][idx % 3];
        matrix.m[idx / 3][idx % 3] = (sint16)(uint16)(idx & 1 ? 0u - coeff : coeff);
    }
    matrix.t[0] = frame->world.t[0];
    matrix.t[1] = 0u - frame->world.t[1];
    matrix.t[2] = frame->world.t[2];
    parent = ref ? ref->animation->frame : NULL;
    frame_create_with_node(&actor->animation->frame, parent);
    frame_set_matrix(actor->animation->frame, NULL, &matrix);
    return frame_update_hierarchy(actor->animation->frame);
}

static void init_upload_image(const PSX_RECT *region, const HOG_ARCHIVE *archive, uint32 offset)
{
    PSX_RECT rect = *region;
    uint32 bytes;
    bytes = rect.w > 0 && rect.h > 0 ? 2 * (uint32)rect.w * (uint32)rect.h : 0;
    if (!archive || !archive->data || archive->size > archive->capacity || offset > archive->size || bytes > archive->size - offset)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: VLF image exceeds native file buffer\n"));
        abort();
    }
    texture_material_invalidate(&rect);
    gpu_load_image_span(&rect, archive->data + offset, bytes);
}

static void catalogue(uint8 embedded)
{
    char path[80];
    const LEVEL_BINARY_HEADER *header;
    uint32 player_idx;
    uint32 idx;
    sint32 definition_count, generator_count, object_count, group_count;
    FUNCTION_MARKER(0x8014C500, "FULL.INIT.OVL");
    if (embedded != 0)
    {
        HOG_ARCHIVE view = level_resource_archive(level_resource.objects_offset);
        level_resource.binary = (GAME_FILE_BUFFER){view.data, view.size, view.capacity};
    }
    else
    {
        level_resource_path(path, sizeof(path), LEVEL_PATH_BIN, (sint16)level_metadata.selected_level);
        SysLoadData(path, &level_resource.binary, 0);
    }
    header = level_binary_header();
    object_count = header->object_count;
    definition_count = header->definition_count;
    player_idx = header->player_idx;
    level_metadata.object_group_count = header->group_count;
    level_metadata.object_count = object_count;
    level_metadata.definition_count = definition_count;
    player_actor_index = player_idx;
    level_definitions_load(&level_resource.binary, header->definitions_offset, definition_count);
    header = level_binary_header();
    level_objects_load(&level_resource.binary, header->objects_offset, ((sint32)level_metadata.object_count));
    header = level_binary_header();
    generator_count = header->generator_count;
    level_metadata.terrain_generator_count = generator_count;
    level_terrain_generators_load(&level_resource.binary, header->generators_offset, generator_count);
    idx = 0;
    if (generator_count > 0)
    {
        do
        {
            NPCInitTerrainGenerator(idx);
            generator_count = level_metadata.terrain_generator_count;
            ++idx;
        } while ((sint32)idx < generator_count);
    }
    group_count = level_metadata.object_group_count;
    header = level_binary_header();
    level_sector_groups_load(&level_resource.binary, header->sectors_offset, header->sector_generators_offset, group_count);
    return;
}

static void settings(void)
{
    char path[32];
    sint16 level;
    sint16 vertical_radius = 392;
    FUNCTION_MARKER(0x8014C834, "FULL.INIT.OVL");
    level_resource_path(path, sizeof(path), LEVEL_PATH_DAT, (sint16)level_metadata.selected_level);
    GAME_FILE_BUFFER settings_file = {(uint8 *)&level_settings, 0, sizeof(level_settings)};
    SysLoadData(path, &settings_file, sizeof(level_settings));
    SysLoadOverlay(level_module_id((sint16)level_metadata.selected_level));
    point_lighting_set_radii(level_settings.lighting_radius[0], level_settings.lighting_radius[1]);
    level = ((sint16)level_metadata.selected_level);
    if (level == 6)
    {
        vertical_radius = 456;
    }
    else if ((uint16)(level - 11) < 2)
    {
        vertical_radius = 456;
    }
    else
    {
        if (level == 13)
            vertical_radius = 456;
    }
    point_lighting_set_vertical_radius(vertical_radius);
    return;
}

OBJECT_PARAMETERS *LevelCreateGOBJ(sint16 id, const ANIMATION_CLIPS *clips_override)
{
    LEVEL_DEFINITION_REF definition;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    char *name;
    uint32 def_idx;
    GAME_OBJECT *actor;
    ANIMATION_RESOURCE *res, *alternate;
    uint32 len;
    uint8 *clip_data;
    OBJECT_PARAMETERS *params;
    ANIMATION *anim;
    FRAME *frame;
    MATRIX matrix;
    uint32 idx;
    VEC3 pos;
    sint16 coeffs[3][3];
    sint16 actor_id;
    uint8 extension;
    FUNCTION_MARKER(0x8014C94C, "FULL.INIT.OVL");
    desc = level_object_at(id);
    def_idx = desc->definition_index;
    definition = level_definition_ref(def_idx);
    name = level_definition_read_ref(definition).model[0].name;
    actor = desc->actor;
    if (!((uint8)name[0]))
    {
        actor->animation = NULL;
        return NULL;
    }
    res = level_definition_read_ref(definition).model[0].res;
    alternate = level_definition_read_ref(definition).model[1].res;
    if (res)
    {
        len = (uint32)strlen(name);
        extension = (uint8)level_definition_read_ref(definition).model[0].name[len - 3];
        if (extension == 'H')
        {
            if (clips_override)
                animation_create_hmd(res, clips_override, 0, 1, &anim, 5);
            else
            {
                definition = level_definition_ref(def_idx);
                name = level_definition_read_ref(definition).model[0].name;
                len = (uint32)strlen(name);
                level_definition_read_ref(definition).model[0].name[len - 4] = '\0';
                definition = level_definition_ref(def_idx);
                strcat(level_definition_read_ref(definition).model[0].name, ".HAN");
                definition = level_definition_ref(def_idx);
                name = level_definition_read_ref(definition).model[0].name;
                /* authorized sf-init-model-load-output-errors repair */
                if (hog_find(&level_resource.models, name, &clip_data))
                    init_model_output_failure(id, "HAN lookup");
                ANIMATION_CLIPS *clips = memory_alloc(sizeof(*clips));
                clips->single = (ANIMATION_CLIP){
                    clip_data, {level_resource.models.data, level_resource.models.size, level_resource.models.capacity}
                };
                animation_create_hmd(res, clips, 0, 0, &anim, 0);
                anim->flags[0] |= 0x20;
            }
        }
        else if (extension == 'E')
        {
            desc = level_object_at(id);
            animation_create_simple(res, &desc->frame, 0x01100000, &anim, 0);
            FixupEMDGameObject(res, anim);
            if (alternate)
                FixupEMDGameObject(alternate, anim);
        }
        else
        {
            desc = level_object_at(id);
            desc->flags = 0;
            desc->frame.node = NULL;
            hd_frame_reset(&desc->frame);
            animation_create_simple(res, &desc->frame, 0x04000000, &anim, 0);
        }
        if (anim)
        {
            frame = anim->frame;
            anim->sort_mode = (sint16)(uint16)(id + 0x2000u);
            /* authorized sf-init-model-load-output-errors repair */
            if (!LevelGetGameObjectStartPosition(id, &pos))
                init_model_output_failure(id, "position lookup");
            frame_set_position(frame, 0, &pos);
            /* authorized sf-init-model-load-output-errors repair */
            if (!LevelGetGameObjectMatrix(id, &matrix))
                init_model_output_failure(id, "matrix lookup");
            for (idx = 0; idx < 9; ++idx)
            {
                coeffs[idx / 3][idx % 3] = matrix.m[idx / 3][idx % 3];
            }
            frame_set_rotation_coefficients(frame, 0, coeffs);
            frame_update_hierarchy(frame);
        }
    }
    else
        anim = NULL;
    actor->animation = anim;
    if (anim && alternate)
    {
        anim->master->far_res = alternate;
        anim = actor->animation;
        anim->flags[2] |= 8;
    }
    actor_id = actor->identity;
    params = level_object_at(actor_id)->parameters;
    actor->parameters = params;
    return params;
}

static sint32 populate(void)
{
    ANIMATION_RESOURCE *res;
    const char *name;
    uint32 idx = 0;
    sint32 level, count;
    FUNCTION_MARKER(0x8014CC70, "FULL.INIT.OVL");
    level = ((sint16)level_metadata.selected_level);
    npc_population.scripted[0] = -1;
    npc_population.scripted[1] = -1;
    interface_radar.primary_label = NULL;
    interface_radar.secondary_label = NULL;
    if (level == 3)
        name = "TERROX.HMD";
    else if ((uint16)(level - 7) < 2u || level == 10)
        name = "SNOWYX.HMD";
    else if ((uint16)(level - 18) < 2u)
        name = "VERYX.HMD";
    else
        name = "IRMODEL.HMD";
    if (LevelGetHMDModel(name, &res) == 0)
        EGSDisplayRegisterInfraredModel(res);
    if (((sint32)level_metadata.definition_count) > 0)
    {
        do
        {
            init_load_model_variant((uint32)(sint32)(sint16)idx, 0);
            init_load_model_variant((uint32)(sint32)(sint16)idx, 1);
            ++idx;
        } while ((sint16)idx < ((sint32)level_metadata.definition_count));
    }
    count = level_metadata.object_count;
    if (count <= 0)
        return count;
    idx = 0;
    do
    {
        SysPostMessage(2, 5, 65534, (sint16)idx, 0, 0, 0, 0);
        ++idx;
    } while ((sint16)idx < ((sint32)level_metadata.object_count));
    return 0;
}

static void textures(const char *path)
{
    const HOG_ARCHIVE *archive;
    GAME_FILE_BUFFER entry;
    TEXTURE_RESOURCE texture;
    texture.move_slot = NULL;
    sint32 count, idx;
    FUNCTION_MARKER(0x8014D270, "FULL.INIT.OVL");
    archive = common_texture_archive(path[8] == 'I');
    count = hog_count(archive);
    for (idx = 0; idx < count; ++idx)
    {
        /* sf-init-texture-loader-unproduced-descriptor repair */
        if (hog_entry_buffer(archive, idx, &entry))
        {
            EGSDebugAssert(1, NULL, diagnostic_file_init, 840);
            DEBUG_OUTPUT(fprintf(stderr, "SF: 8014D270: archive entry did not produce required texture\n"));
            abort();
        }
        if (texture_decode((RESOURCE_SPAN){entry.data, entry.size}, &texture))
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: 8014D270: texture parse did not produce required image\n"));
            abort();
        }
        texture_upload(&texture);
    }
    if (!strcmp(path, "\\COMMON\\INTRFACE"))
    {
        SpriteSetupInterface(archive);
        return;
    }
    if (!strcmp(path, "\\COMMON\\SPFX"))
    {
        SetupMultiTextures(archive, COMMON_TEXTURE_GROUP_COUNT, common_texture_groups);
        SpriteCreateFootFx(archive);
        ObjectTextureAnimationsHack();
        return;
    }
    return;
}

sint32 init_level(sint32 phase)
{
    const MISSION_BRIEFING *briefing;
    HOG_ARCHIVE *archive;
    uint8 *data;
    PERIODIC_TIMER *timer = NULL;
    uint32 tex_offset, page_mask, idx, page;
    PSX_RECT rect;
    LEVEL_OBJECT_TABLE objects;
    uint32 settings_offset, animations_offset, count;
    TEXT_GLYPH_BUFFER packets;
    const LEVEL_SETTINGS *cfg;
    sint32 level, fog_depth, vertical_radius;
    char path[32], fog_path[80];
    FUNCTION_MARKER(0x8014D7AC, "FULL.INIT.OVL");
    GameCameraInit();
    TextInitialize(1);
    InterfaceSetup();
    EGSDisplayCameraMalloc(view_at(1), 400);
    SysStatePush(1);
    EGSDisplayFadeOff();
    level = ((sint16)level_metadata.selected_level);
    briefing = mission_briefings[level];
    movie_resume_callback = NULL;
    mission_briefing_active = briefing;
    if (phase == 1)
    {
        textures("\\COMMON\\INTRFACE");
        textures("\\COMMON\\SPFX");
        LoadPlayerAnimations(1);
        SetupSound(1);
        SysInitMenuSoundBank();
        level_memory.saved = memory_get_heap();
    }
    else if (phase == 3)
    {
        if (!level_memory.resource)
            EGSDebugAssert(1, NULL, diagnostic_file_init, 1133);
        settings();
        SysPlaySong(3, 0, 0, 0);
        level_models_reset();
        memory_set_heap(level_memory.resource);
        InitStreamRequests();
        hotbox_actions_enabled = 1;
    }
    else
    {
        level_resource_path(fog_path, sizeof(fog_path), LEVEL_PATH_FOG, level);
        EGSFileOpenFog(fog_path);
        SysLoadOverlay(level_module_id((sint16)level_metadata.selected_level));
        mission_briefing_display_loading();
        memory_set_heap(level_memory.saved);
        memory_clear_below(level_memory.saved);
        level_resource_path(path, sizeof(path), LEVEL_PATH_SLF, (sint16)level_metadata.selected_level);
        SysInitSound(path, 0);
        SysPlaySong(3, 0, 0, 0);
        EGSDeviceCounterSetPeriodicCallback(loading_update, 3, &timer);
        InitStreaming();
        level_resource_path(path, sizeof(path), LEVEL_PATH_VLF, (sint16)level_metadata.selected_level);
        /* sf-init-level-archive-output-errors repair */
        if (hog_open(path, &archive))
        {
            EGSDebugAssert(1, NULL, diagnostic_file_init, 1224);
            DEBUG_OUTPUT(fprintf(stderr, "SF: 8014D7AC: required archive did not load: %s\n", path));
            abort();
        }
        if (archive->size < sizeof(uint32))
            abort();
        tex_offset = 0;
        page_mask = *(const uint32 *)archive->data;
        for (idx = 0; idx < 32; ++idx)
        {
            rect = init_vram_page_rectangle;
            if (page_mask & 1)
            {
                page = (idx & 15) < 6 ? idx + 6 : idx;
                rect.x = (sint16)((page & 15) << 6);
                rect.y = page < 16 ? 0 : 256;
                init_upload_image(&rect, archive, tex_offset);
                DrawSync(0);
                tex_offset += 0x8000;
                vram_stream.resident[0][idx] = 1;
            }
            page_mask >>= 1;
        }
        rect = init_palette_rectangle;
        init_upload_image(&rect, archive, tex_offset);
        DrawSync(0);
        hog_close(&archive);
        level_resource_path(path, sizeof(path), LEVEL_PATH_DLF, (sint16)level_metadata.selected_level);
        if (hog_open(path, &archive))
        {
            EGSDebugAssert(1, NULL, diagnostic_file_init, 1269);
            DEBUG_OUTPUT(fprintf(stderr, "SF: 8014D7AC: required archive did not load: %s\n", path));
            abort();
        }
        data = archive->data;
        level_resource_attach(archive);
        settings_offset = level_resource.settings_offset;
        memcpy(&level_settings, data + settings_offset, sizeof(level_settings));
        point_lighting_set_radii((sint32)((uint32)level_settings.lighting_radius[0]), (sint32)((uint32)level_settings.lighting_radius[1]));
        level = ((sint16)level_metadata.selected_level);
        vertical_radius = 392;
        if (level == 6 || (uint16)(level - 11) < 2 || level == 13)
            vertical_radius = 456;
        point_lighting_set_vertical_radius((sint16)vertical_radius);
        level_resource.models = level_resource_archive(level_resource.models_offset);
        animations_offset = level_resource.animations_offset;
        if (animations_offset != level_resource.terrain_offset)
        {
            level_resource.animations = level_resource_archive(animations_offset);
            LoadPlayerAnimations(0);
        }
        level_memory.resource = data + level_resource.models_offset;
        memory_rewind(level_memory.resource);
    }
    cfg = &level_settings;
    fog_depth = cfg->fog_depth;
    if (!fog_depth)
        fog_depth = 2047;
    EGSDisplaySetTerrainFog((sint16)fog_depth, cfg->fog_strength);
    if (phase != 1)
    {
        if (phase == 3)
            memory_clear_below(level_memory.resource);
        catalogue(phase != 3);
        memory_rewind(level_resource.binary.data);
        memory_clear_below(level_resource.binary.data);
        ParticleInit();
        CASAnimInit();
        NPCInit();
        TargetInit();
        SetupTerrain(level_settings.sectors_per_block, phase != 3);
        GameCameraScrimInit();
        DamageInit();
        NPCInitData();
        PickupInitData();
        if (phase == 3)
            FixupTerrain();
        level_current_sector = (uint16)level_settings.current_sector;
        CobjInit();
        scene_update_clock = 0;
        SysExeTickQueueInit();
        level_objects_create_actors();
        populate();
        LevelSetupLights();
        CollisionInit();
        game_mode.ending = 0;
        AnimateInit();
        objective_messages_init();
        uint32 player_id = player_actor_index;
        objects = level_object_table();
        SysPauseSound(1, level_object_from(objects, player_id)->actor);
        GameCameraRequestCutToBehind();
        npc_population.script_alerted = 0;
        level_mission.failure_pending = 0;
        level_mission.failure_voice = 0xFFFFFFFF;
        SysPostMessage(1, 5, 65534, 65534, 0, 0, 0, 0);
    }
    if (timer)
    {
        loading_marker(100);
        EGSDeviceCounterUnsetPeriodicCallback(timer);
        timer = NULL;
    }
    SysStatePop();
    if (phase == 1)
        goto restore_memory;
    LevelSpecificInit(phase);
    GameSysSetLetterBoxMode(3);
    if (phase != 3 && !player_demo.active)
    {
        EGSDisplayQueueInterrupt(&LevelPlaySOLMovie_timer, 2, 0);
        goto after_movie;
    }
    if (player_demo.active)
        hotbox_actions_enabled = 1;
    EGSDisplayFadeFull();
    EGSDisplayFade(-1, 15, NULL);
after_movie:
    if (phase == 3)
        goto restore_memory;
    packets = mission_loading_text;
    count = (uint32)strlen(mission_loading_prompt);
    TextSpriteInitialize(text_glyph_range(packets, 0, count), count);
    uint32 prompt_id = TextAddPersistentString(mission_loading_prompt, packets, 170, 98);
    mission_loading_prompt_handle = (uint16)prompt_id;
    TextSetStringJustification((uint16)prompt_id, 1);
    uint32 glyph_count = TextStringLength(mission_loading_prompt_handle, 1);
    packets.data = text_glyph_range(packets, glyph_count, 0);
    packets.capacity -= glyph_count;
    uint32 prompt_handle = mission_loading_prompt_handle;
    mission_loading_text = packets;
    TextSetStringIntensity((uint16)prompt_handle, 0, 0, 0);
    SysStatePush(8);
    goto finish;
restore_memory:;
    EGSDisplayMalloc((sint32)memory_available());
    mission_loading_prompt_handle = 0xFFFF;
finish:;
    uint32 status = InterfaceSetMode(phase == 3);
    render_set_sort_level(((sint16)level_metadata.selected_level));
    return (sint32)status;
}

sint32 LevelSpecificInit(sint32 phase)
{
    uint32 now;
    const LEVEL_INITIALIZER *initializer;
    sint32 level;
    FUNCTION_MARKER(0x8014E0CC, "FULL.INIT.OVL");
    LevelSetEOLCallback(NULL);
    LevelSetObjectiveInstructionsCallback(NULL);
    objective_on_instruction(NULL);
    ObjectInitData();
    WeaponSetTaserHitNpcCallback(NULL);
    weapon_on_taser(NULL);
    level = ((sint16)level_metadata.selected_level);
    now = scene_update_clock;
    default_hit_material = 2;
    XASSERT(level >= 0 && level < 21);
    if (level < 0 || level >= 21)
        abort();
    initializer = level_initializers[level];
    mission_contact_notice.objective_pending = 0;
    weapon_callbacks.hit = NULL;
    npc_population.linked_death_count = 0;
    level_mission.transition_requested = 0;
    level_mission.transition_started = 0;
    level_mission.failure_fade_started = 0;
    electric_fence_enabled = 1;
    object_loop_sound_suppressed = 0;
    level_mission.failure_message_deadline = now;
    level_mission.status_message_deadline = now;
    mission_contact_notice.objective_tick = now;
    switch (initializer->kind)
    {
        case LEVEL_INITIALIZER_NO_PHASE:
            return (sint32)initializer->invoke.no_phase();
        case LEVEL_INITIALIZER_PHASE:
            return (sint32)initializer->invoke.phase((uint32)phase);
        default:
            abort();
    }
}

void ObjectMakeMinimumBox(GAME_OBJECT *actor, sint32 x, sint32 y, sint32 z)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 axis, low, high, extent, half_delta, delta;
    sint32 limits[3] = {x, y, z};
    FUNCTION_MARKER(0x8014E748, "FULL.INIT.OVL");
    anim = actor->animation;
    if (!anim)
        return;
    master = anim->master;
    sint32 *lower[3] = {&master->bounds[0].vx, &master->bounds[0].vy, &master->bounds[0].vz};
    sint32 *upper[3] = {&master->bounds[1].vx, &master->bounds[1].vy, &master->bounds[1].vz};
    for (axis = 0; axis < 3; ++axis)
    {
        high = *upper[axis];
        low = *lower[axis];
        extent = high - low;
        delta = limits[axis] - extent;
        if ((sint32)extent < limits[axis])
        {
            half_delta = (sint32)delta >> 1;
            high = *upper[axis];
            *lower[axis] = low - half_delta;
            *upper[axis] = high + half_delta;
        }
    }
    return;
}

void ObjectMakeMaximumBox(GAME_OBJECT *actor, sint32 x, sint32 y, sint32 z)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 axis, low, high, extent, half_delta, delta;
    sint32 limits[3] = {x, y, z};
    FUNCTION_MARKER(0x8014E804, "FULL.INIT.OVL");
    anim = actor->animation;
    if (!anim)
        return;
    master = anim->master;
    sint32 *lower[3] = {&master->bounds[0].vx, &master->bounds[0].vy, &master->bounds[0].vz};
    sint32 *upper[3] = {&master->bounds[1].vx, &master->bounds[1].vy, &master->bounds[1].vz};
    for (axis = 0; axis < 3; ++axis)
    {
        high = *upper[axis];
        low = *lower[axis];
        extent = high - low;
        delta = extent - limits[axis];
        if (limits[axis] < (sint32)extent)
        {
            half_delta = (sint32)delta >> 1;
            high = *upper[axis];
            *lower[axis] = low + half_delta;
            *upper[axis] = high - half_delta;
        }
    }
    return;
}

void ObjectRaiseTopOfBoxIfTooShort(GAME_OBJECT *actor, sint32 span)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    FRAME *frame;
    uint32 axis, low, high, extend;
    sint32 coeffs[9];
    VEC3 dir, mag;
    FUNCTION_MARKER(0x8014E8C0, "FULL.INIT.OVL");
    anim = actor->animation;
    if (!anim)
        return;
    frame = anim->frame;
    master = anim->master;
    sint32 *lower[3] = {&master->bounds[0].vx, &master->bounds[0].vy, &master->bounds[0].vz};
    sint32 *upper[3] = {&master->bounds[1].vx, &master->bounds[1].vy, &master->bounds[1].vz};
    for (uint32 idx = 0; idx < 9; ++idx)
    {
        uint32 coeff;
        if (idx)
            frame = actor->animation->frame;
        coeff = (uint16)frame->world.m[idx / 3][idx % 3];
        if (idx % 3 == 1)
            coeff = 0 - coeff;
        coeffs[idx] = (sint16)coeff;
    }
    for (axis = 0; axis < 3; ++axis)
    {
        dir.v[axis] = coeffs[axis + 3];
        mag.v[axis] = dir.v[axis] < 0 ? -dir.v[axis] : dir.v[axis];
    }
    if (mag.v[0] >= mag.v[1] && mag.v[0] >= mag.v[2])
        axis = 0;
    else if (mag.v[1] >= mag.v[2])
        axis = 1;
    else
        axis = 2;
    high = *upper[axis];
    low = *lower[axis];
    extend = span - (high - low);
    if ((sint32)extend < 0)
        extend = 0;
    if (dir.v[axis] < 0 != (axis == 1))
        *lower[axis] = low - extend;
    else
        *upper[axis] = high + extend;
}

sint32 UseObjectTeleportCameraSetup(GAME_OBJECT *actor)
{
    sint16 owner_id, target_id;
    FUNCTION_MARKER(0x8014EB54, "FULL.INIT.OVL");
    actor->mode = 0xFFFFFFFF;
    owner_id = ObjectInvisibleMatchToRefID(actor->identity, 119);
    if (actor->identity == owner_id || actor->runtime_flags[2] == 2)
        return 2;
    target_id = ObjectInvisibleMatchToRefID(owner_id, 34);
    if (target_id != owner_id)
        actor->mode = target_id;
    return target_id;
}

static OBJECT_PARAMETERS *keycard(sint16 id)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    ANIMATION_RESOURCE *primary, *secondary;
    GAME_OBJECT *actor;
    ANIMATION *anim;
    FRAME *frame;
    MATRIX matrix;
    VEC3 pos;
    OBJECT_PARAMETERS *params;
    sint16 coeffs[3][3];
    uint32 idx;
    sint16 actor_id;
    FUNCTION_MARKER(0x8014EBD4, "FULL.INIT.OVL");
    desc = level_object_at(id);
    actor = desc->actor;
    primary = level_model_find("KEYCARD.GMD", ANIMATION_RESOURCE_GMD);
    secondary = level_model_find("XEYCARD.GMD", ANIMATION_RESOURCE_GMD);
    if (!primary)
        EGSDebugAssert(1, NULL, diagnostic_file_objinit, 257);
    if (!secondary)
        EGSDebugAssert(1, NULL, diagnostic_file_objinit, 258);
    if (primary)
    {
        desc = level_object_at(id);
        desc->flags = 0;
        desc->frame.node = NULL;
        hd_frame_reset(&desc->frame);
        animation_create_simple(primary, &desc->frame, 0x04010000, &anim, 0);
        if (anim)
        {
            anim->parts = NULL;
            anim->flags[1] = 17;
            frame = anim->frame;
            anim->sort_mode = (sint16)(uint16)(id + 0x2000u);
            /* authorized sf-init-keycard-model-output-errors repair */
            if (!LevelGetGameObjectStartPosition(id, &pos))
                init_keycard_output_failure(id, "position lookup");
            frame_set_position(frame, 0, &pos);
            if (!LevelGetGameObjectMatrix(id, &matrix))
                init_keycard_output_failure(id, "matrix lookup");
            for (idx = 0; idx < 9; ++idx)
            {
                coeffs[idx / 3][idx % 3] = matrix.m[idx / 3][idx % 3];
            }
            frame_set_rotation_coefficients(frame, 0, coeffs);
            frame_update_hierarchy(frame);
        }
    }
    else
        anim = NULL;
    actor->animation = anim;
    if (anim && secondary)
    {
        anim->master->far_res = secondary;
        anim = actor->animation;
        anim->flags[2] |= 8;
    }
    actor_id = actor->identity;
    params = level_object_at(actor_id)->parameters;
    actor->parameters = params;
    return params;
}

uint32 AUTOPICKUPObjInit(GAME_OBJECT *actor)
{
    ANIMATION *anim;
    OBJECT_PARAMETERS *params;
    uint32 pickups;
    FUNCTION_MARKER(0x8014EDBC, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)0;
    keycard(actor->identity);
    anim = actor->animation;
    actor->flags[1] = (uint8)64;
    anim->flags[0] = (uint8)(anim->flags[0] | 8);
    params = actor->parameters;
    actor->flags[0] = (uint8)(actor->flags[0] & 0x9D);
    pickups = level_pickup_progress.total;
    params->capacity = (uint16)0x7FFF;
    params->health = (uint16)0x7FFF;
    ++pickups;
    level_pickup_progress.total = pickups;
    return pickups;
}

sint32 COMPUTERObjInit(GAME_OBJECT *actor, sint32 kind)
{
    uint8 flags;
    FUNCTION_MARKER(0x8014EE38, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)0;
    LevelCreateGOBJ(actor->identity, 0);
    actor->animation->flags[1] = (uint8)64;
    flags = actor->flags[0];
    actor->flags[0] = (uint8)(flags & 0x16);
    actor->flags[0] = (uint8)(kind == 5 ? flags & 0x16 | 0x10 : flags & 6);
    actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
    TargetInitGobj(actor, &common_target_control, 0);
    actor->character_animation = NULL;
    return UseObjectTeleportCameraSetup(actor);
}

static uint32 resolve_reference(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_TABLE table;
    LEVEL_DEFINITION_TABLE definitions;
    uint32 reference_word;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *other;
    uint32 def_idx;
    sint32 id, linked_id, kind, hops = 1;
    FUNCTION_MARKER(0x8014EED8, "FULL.INIT.OVL");
    table = level_object_table();
    id = actor->identity;
    actor->mode = 0xFFFFFFFF;
    reference_word = level_object_from(table, id)->reference_id;
    linked_id = (sint16)reference_word;
    if (linked_id == -1)
        return linked_id;
    definitions = level_definition_table();
    for (;;)
    {
        desc = level_object_from(table, linked_id);
        other = desc->actor;
        kind = 666;
        if (linked_id != 666)
        {
            def_idx = desc->definition_index;
            kind = ((sint16)(uint16)level_definition_read_from(definitions, def_idx).classification);
        }
        if (kind == 34)
        {
            actor->mode = linked_id;
            return linked_id;
        }
        if (other && kind != 6 && kind != 73 && kind != 113 && kind != 118 && kind != 62 && kind != 10 && (uint32)kind - 96 >= 2 && kind != 84 && kind != 7 && kind != 59 && kind != 126)
            return 126;
        ++hops;
        if (hops >= 3)
            return 0;
        table = level_object_table();
        reference_word = level_object_from(table, linked_id)->reference_id;
        linked_id = (sint16)reference_word;
        if (linked_id == -1)
            return reference_word << 16;
    }
}

void DOORObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 path_flag;
    FUNCTION_MARKER(0x8014F04C, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)9;
    LevelCreateGOBJ(actor->identity, 0);
    anim = actor->animation;
    anim->flags[1] = (uint8)64;
    PathSetupEX(actor, 1);
    if (actor->movement != 0)
    {
        PathSetPositionToPoint(actor, 0);
        actor->flags[0] = (uint8)(actor->flags[0] | 0x40);
    }
    else
        actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
    actor->flags[1] = (uint8)(actor->flags[1] & 0xF8);
    actor->flags[0] = (uint8)(actor->flags[0] & 0xD4);
    actor->flags[0] = (uint8)(kind == 10 || (uint32)kind - 96 < 2 || kind == 84 ? (uint32)actor->flags[0] | 0x10 : (uint32)actor->flags[0] & 0xEF);
    if (kind == 73 || kind == 96 || kind == 59 || kind == 118 || kind == 84 || kind == 62)
    {
        actor->flags[1] = (uint8)(actor->flags[1] | 0x80);
        if (kind == 62)
        {
            actor->flags[0] = (uint8)(actor->flags[0] & 0xFB);
            actor->flags[1] = (uint8)(actor->flags[1] & 0xF8);
            MovementGobjInit(actor, 0, NULL, NULL, 0);
            PhysicsGobjBasicInit(actor, 0x2000, 1);
            CollisionGobjBasicInit(actor, (sint32)actor->movement->translation.cur[0].u[1], 0x666, 0x800, 1, 0xC00);
        }
    }
    else
    {
        actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
        actor->flags[1] = (uint8)(actor->flags[1] & 0x7F);
        if (kind == 126)
        {
            anim = actor->animation;
            actor->flags[0] = (uint8)(actor->flags[0] | 5);
            anim->flags[0] = (uint8)(anim->flags[0] | 8);
        }
    }
    if (kind == 113 || kind == 118)
    {
        TargetInitGobj(actor, &common_target_control, 0);
        actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x10);
    }
    anim = actor->animation;
    anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
    master = actor->animation->master;
    master->flags |= 0x8000;
    path_flag = actor->flags[1] & 0x80;
    actor->flags[1] = (uint8)path_flag;
    if (kind == 59 || kind == 7)
        actor->flags[1] = (uint8)path_flag;
    else
    {
        uint32 wide = IsWideDoor(actor);
        actor->flags[1] = (uint8)(path_flag | ((wide & 0xFF) ? 15 : 6));
    }
    actor->mode = 0xFFFFFFFF;
    if (kind != 62)
        resolve_reference(actor);
    if (((actor->flags[0] | (uint32)actor->flags[1] << 8) & 0x8040) == 0x40)
    {
        anim = actor->animation;
        actor->flags[0] = (uint8)(actor->flags[0] | 0x80);
        anim->flags[3] = (uint8)(anim->flags[3] | 8);
    }
    return;
}

uint32 ELEVATORObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 base_flags, path_flags, path_bit;
    FUNCTION_MARKER(0x8014F444, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)13;
    LevelCreateGOBJ(actor->identity, 0);
    actor->animation->flags[1] = (uint8)64;
    anim = actor->animation;
    anim->flags[3] = (uint8)(anim->flags[3] | 1);
    master = actor->animation->master;
    master->bounds[1].vy = 166;
    PathSetupEX(actor, 1);
    if (actor->movement)
    {
        actor->flags[1] = (uint8)(actor->flags[1] | 0x80);
        if (kind == 64)
        {
            PathSetPositionToPoint(actor, (uint32)PathGetNumPoints(actor) - 1);
            actor->movement->path_point = 0;
            actor->movement->path_reverse = 1;
        }
        else
            PathSetPositionToPoint(actor, 0);
        path_bit = actor->flags[1] & 0x80;
        actor->flags[1] = (uint8)path_bit;
        if (path_bit)
            path_flags = PathGetNumPoints(actor) & 0x7F | path_bit;
        else
            path_flags = 1;
    }
    else
        path_flags = actor->flags[1] & 0x7F;
    actor->flags[1] = (uint8)path_flags;
    base_flags = actor->flags[0] & 0xF5 | 1;
    uint32 object_flags = base_flags & 0x7F;
    actor->flags[0] = (uint8)object_flags;
    if (kind == 12)
        actor->flags[0] = (uint8)(object_flags | 16);
    else
    {
        actor->flags[0] = (uint8)(base_flags & 0x6F);
        if (kind == 13)
            actor->flags[0] = (uint8)(base_flags & 0x6B);
    }
    actor->mode = 0;
    uint32 runtime_flags = actor->runtime_flags[3] | 4;
    actor->runtime_flags[3] = (uint8)runtime_flags;
    return runtime_flags;
}

uint32 LASERObjInit(GAME_OBJECT *actor)
{
    OBJECT_PARAMETERS *params;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 path_flag;
    FUNCTION_MARKER(0x8014FCA0, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)5;
    LevelCreateGOBJ(actor->identity, 0);
    PathSetupEX(actor, 1);
    params = actor->parameters;
    actor->flags[0] = (uint8)(actor->flags[0] & 0x3F);
    params->capacity = (uint16)0x7FFF;
    params->health = (uint16)0x7FFF;
    anim = actor->animation;
    anim->parts = NULL;
    anim = actor->animation;
    anim->flags[1] = (uint8)23;
    anim = actor->animation;
    anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
    master = actor->animation->master;
    master->flags |= 0x8000;
    anim = actor->animation;
    anim->flags[3] = (uint8)(anim->flags[3] | 8);
    path_flag = actor->flags[1] & 0x80;
    actor->flags[1] = (uint8)path_flag;
    return path_flag;
}

sint32 LIGHTObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 runtime_flags;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x8014FD78, "FULL.INIT.OVL");
    LevelCreateGOBJ(actor->identity, 0);
    actor->runtime_flags[2] = (uint8)4;
    actor->character_animation = NULL;
    actor->runtime_flags[1] = (uint8)0xFF;
    master = actor->animation->master;
    master->flags |= 0x100000;
    actor->animation->parts = NULL;
    actor->animation->flags[1] = (uint8)23;
    anim = actor->animation;
    anim->flags[3] = (uint8)(anim->flags[3] | 0x80);
    actor->flags[0] = (uint8)((actor->flags[0] | 2) & 0x37);
    actor->flags[1] = (uint8)(actor->flags[1] & 0x7F);
    PathSetupEX(actor, kind == 109);
    if (kind == 52)
    {
        init_large_object(actor);
        runtime_flags = actor->runtime_flags[0] | 0x80;
    }
    else
        runtime_flags = actor->runtime_flags[0] & 0x7F;
    actor->runtime_flags[0] = (uint8)runtime_flags;
    ObjectMakeMinimumBox(actor, 32, 32, 32);
    switch (kind)
    {
        case 21:
        case 35:
        case 107:
        case 111:
        case 40:
            anim = actor->animation;
            actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 8);
            anim->flags[3] = (uint8)(anim->flags[3] | 1);
            ObjectMakeMaximumBox(actor, 64, 64, 32);
            if (kind == 107 || kind == 111)
            {
                uint32 speed = PathGetVelocity(actor);
                actor->mode = speed;
                actor->flags[1] = (uint8)speed;
                actor->flags[0] = (uint8)(actor->flags[0] | 8);
            }
            break;
        case 19:
        case 70:
            init_large_object(actor);
            if ((uint32)level_metadata.selected_level - 4 < 2 || (sint16)level_metadata.selected_level == 6)
            {
                anim = actor->animation;
                anim->flags[3] = (uint8)(anim->flags[3] | 1);
            }
            break;
        case 49:
        case 72:
            anim = actor->animation;
            anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
            master = actor->animation->master;
            master->flags |= 0x8000;
            break;
        case 109:
            actor->flags[1] = (uint8)(actor->flags[1] & 0x80);
            MovementGobjInit(actor, 0, NULL, NULL, 0);
            PhysicsGobjBasicInit(actor, 0x10000, 1);
            CollisionGobjBasicInit(actor, ((sint32)actor->movement->translation.cur[0].u[1]), 0, 4096, 0, 4096);
            break;
        case 52:
            actor->mode = 0;
            actor->runtime_flags[1] = (uint8)0xA0;
            break;
    }
    if (kind != 111)
        return TargetInitGobj(actor, &common_target_control, 0);
    params = actor->parameters;
    params->capacity = 0x7FFF;
    params->health = 0x7FFF;
    return 0x7FFF;
}

sint32 PICKUPObjInit(GAME_OBJECT *actor)
{
    LEVEL_DEFINITION_REF definition_ref;
    sint32 id;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    ANIMATION *anim;
    uint32 anim_flags;
    uint32 pickup_flags;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x80150148, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)11;
    desc = level_object_at(actor->identity);
    if (desc->flags)
    {
        pickup_flags = PickupGetData(actor);
        actor->flags[1] = (uint8)pickup_flags;
        desc = level_object_at(actor->identity);
        desc->flags = 0;
    }
    id = actor->identity;
    desc = level_object_at(id);
    definition_ref = level_definition_ref(desc->definition_index);
    if ((uint8)level_definition_read_ref(definition_ref).model[0].name[0])
    {
        LevelCreateGOBJ(id, 0);
        id = actor->identity;
        anim_flags = 64;
        if (id != 666)
        {
            desc = level_object_at(id);
            definition_ref = level_definition_ref(desc->definition_index);
            if ((sint16)(uint16)level_definition_read_ref(definition_ref).classification == 79)
            {
                actor->animation->parts = NULL;
                anim_flags = 16;
            }
        }
        anim = actor->animation;
        anim->flags[1] = (uint8)anim_flags;
        ObjectRaiseTopOfBoxIfTooShort(actor, 48);
    }
    params = actor->parameters;
    actor->flags[0] = (uint8)(actor->flags[0] & 0xDF);
    params->capacity = (uint16)0x7FFF;
    params->health = (uint16)0x7FFF;
    return UseObjectTeleportCameraSetup(actor);
}

uint32 ObjectSetupCar(sint16 id)
{
    FUNCTION_MARKER(0x8015050C, "FULL.INIT.OVL");
    LEVEL_OBJECT_TABLE table;
    GAME_OBJECT *actor;
    GAME_OBJECT *linked;
    uint32 reference_word;
    uint32 kind;
    ANIMATION_MASTER *linked_master;
    sint16 link, actor_id;
    table = level_object_table();
    actor = level_object_from(table, id)->actor;
    actor_id = actor->identity;
    reference_word = level_object_from(table, actor_id)->reference_id;
    link = (sint16)(uint16)reference_word;
    if (link == -1)
        return 666;
    if (link == 666)
        kind = 666;
    else
    {
        uint32 def_idx = level_object_from(table, link)->definition_index;
        kind = (uint16)level_definition_read(def_idx).classification;
    }
    if ((sint16)(uint16)kind != 44)
        return (uint32)(sint32)(sint16)(uint16)kind;
    linked = level_object_at(link)->actor;
    linked_master = linked->animation->master;
    uint32 lower_y = 0u - linked->animation->frame->world.t[1] - (0u - actor->animation->frame->world.t[1]) + actor->animation->master->bounds[1].vy;
    linked_master->bounds[0].vy = lower_y;
    init_relink_model(linked, NULL);
    init_relink_model(actor, linked);
    actor_id = linked->identity;
    table = level_object_table();
    link = (sint16)(uint16)level_object_from(table, actor_id)->reference_id;
    if (link != -1)
    {
        actor = level_object_from(table, link)->actor;
        return init_relink_model(actor, linked);
    }
    return 0xFFFFFFFC;
}

uint32 init_bomb(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x80150E9C, "FULL.INIT.OVL");
    actor->runtime_flags[2] = 0;
    LevelCreateGOBJ(actor->identity, 0);
    actor->flags[0] = (uint8)(actor->flags[0] & 0x9F);
    actor->flags[1] = (uint8)(actor->flags[1] & 0x7F);
    if (kind == 46)
    {
        TargetInitGobj(actor, &common_target_control, 0);
        actor->animation->flags[1] = 64;
        actor->runtime_flags[0] |= 0x80;
    }
    else
    {
        anim = actor->animation;
        anim->flags[0] |= 8;
        params = actor->parameters;
        params->capacity = 0x7FFF;
        params->health = 0x7FFF;
    }
    SysExeTickQueueTimer(&object_light_link_timer, 1, (uintptr)actor, 0);
    return UseObjectTeleportCameraSetup(actor);
}

static void SetupTerrain(uint32 sectors_per_block, uint8 preload)
{
    CdlFILE file;
    char path[80];
    GAME_FILE_BUFFER loaded = {0};
    const HOG_HEADER *header;
    char *names, *dot;
    const uint32 *offsets;
    uint32 base_sector;
    const uint8 *pinned_models;
    uint32 idx, start, end, last_byte;
    LEVEL_TERRAIN_FILE *sector_file, *files;
    LEVEL_TERRAIN_CACHE_ENTRY *page;
    uint32 name_tag, sector;
    const uint8 *neighbours;
    const uint8 *scan;
    uint8 *page_data;
    uint32 prev_sector = 254, page_idx = 0, block_bytes;
    sint32 sector_count, max_pages = 0, pages, page_sectors;
    uint8 pinned;
    FUNCTION_MARKER(0x80152EEC, "FULL.INIT.OVL");
    npc_population.activation_distance = 5;
    level_terrain.sectors_per_block = sectors_per_block;
    pinned_models = level_settings.pinned_models;
    level_resource_path(path, sizeof(path), LEVEL_PATH_WORLD_MODELS, (sint16)level_metadata.selected_level);
    if (!(EGSFileSearchCD(&file, path) != NULL))
    {
        EGSDebugAssert(1, NULL, diagnostic_file_init, 2019);
        /* authorized sf-init-stream-header-load-errors repair */
        DEBUG_OUTPUT(fprintf(stderr, "SF: INIT WLDEMD.HOG lookup failed\n"));
        abort();
    }
    base_sector = CdPosToInt(&file.pos);
    if (hog_header_load(path, &loaded) != 0)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_init, 2023);
        DEBUG_OUTPUT(fprintf(stderr, "SF: INIT WLDEMD.HOG header load failed\n"));
        abort();
    }
    header = level_terrain_prepare_files(loaded);
    names = (char *)loaded.data + header->names_offset;
    sector_count = header->count;
    offsets = (const uint32 *)(loaded.data + header->offsets_offset);
    level_terrain.sectors = memory_alloc((uint32)sector_count * sizeof(*level_terrain.sectors));
    level_terrain.sector_count = (uint32)sector_count;
    sector_face_activity_reserve(&level_sector_activity, sector_count);
    for (idx = 0; (sint32)idx < sector_count; ++idx)
    {
        pinned = 0;
        start = offsets[idx];
        sector_file = &level_terrain.files[idx];
        if (idx == sector_count - 1u)
            end = file.size - header->data_offset;
        else
            end = offsets[idx + 1];
        CdIntToPos((sint32)(base_sector + ((start + header->data_offset) >> 11)), &sector_file->position);
        last_byte = end - (start + 1);
        uint32 block_sectors = level_terrain.sectors_per_block;
        block_bytes = block_sectors << 11;
        if (block_bytes == 0)
            _break(7, 0);
        sector_file->name = names;
        sector_file->length = (uint16)last_byte;
        sector_file->sector_id = (uint8)idx;
        sector_file->original_id = (uint8)idx;
        sector_file->block_count = (uint8)((last_byte / block_bytes + 1u) * block_sectors);
        if (!memchr(names, 0, (size_t)((char *)loaded.data + loaded.size - names)))
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: unterminated terrain model name\n"));
            abort();
        }
        name_tag = (uint8)*names;
        scan = pinned_models;
        do
        {
            sector = *scan;
            if (sector == 255)
                break;
            ++scan;
            if (sector == idx)
            {
                pinned = 1;
                break;
            }
        } while (scan < pinned_models + 16);
        names += strlen(names) + 1;
        dot = strchr(sector_file->name, 46);
        if (dot != 0)
            *dot = 0;
        animation_create_simple(NULL, &world_origin_frame, 0x1000000, &level_terrain.sectors[idx].animation, 1);
        level_terrain.sectors[idx].resource_state = LEVEL_TERRAIN_EMPTY;
        level_terrain.sectors[idx].res = animation_terrain_res_at(idx);
        if (pinned != 0)
            level_terrain.sectors[idx].animation->master->flags |= 0x20000;
        if (name_tag - 56 < 2)
            level_terrain.sectors[idx].animation->master->flags |= name_tag == 57 ? 0x200000 : 0x100000;
    }
    if (sector_count > 0)
    {
        files = level_terrain.files;
        page_sectors = level_terrain.sectors_per_block;
        for (idx = 0; (sint32)idx < sector_count; ++idx)
        {
            if (page_sectors == 0)
                _break(7, 0);
            pages = files[idx].block_count / page_sectors;
            neighbours = level_sector_neighbours((sint32)idx);
            sector = *neighbours;
            for (uint32 neighbour_idx = 0; sector != 255 && neighbour_idx < 14; ++neighbour_idx)
            {
                if (sector != 254)
                    pages = (uint32)pages + (uint32)(files[sector].block_count / page_sectors);
                sector = *++neighbours;
            }
            pages = (sint16)(uint16)pages;
            if (max_pages < pages)
                max_pages = pages;
        }
    }
    level_terrain.cache_count = max_pages;
    level_terrain.available_pages = max_pages;
    level_terrain.reusable_pages = max_pages;
    if ((uint32)max_pages > 0xFFFFFFFF / sizeof(*level_terrain.cache))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: terrain cache metadata exceeds native allocation\n"));
        abort();
    }
    level_terrain.cache = memory_alloc((uint32)max_pages * sizeof(*level_terrain.cache));
    level_terrain_bind_pages(level_resource.bundle, level_resource.terrain_offset, (uint64)(uint32)max_pages * (sectors_per_block << 11));
    page_data = level_terrain.page_buffer.data;
    for (idx = 0; (sint32)idx < max_pages; ++idx)
    {
        page = &level_terrain.cache[idx];
        page->destination = (STREAM_BUFFER){(uint32 *)page_data, sectors_per_block << 11};
        page_data += sectors_per_block << 11;
        page->animation = NULL;
        page->file = NULL;
        page->sector = 0xFFFFFFFF;
        page->state = 1;
    }
    if (preload != 0)
    {
        for (idx = 0; idx < level_resource.preload_count; ++idx)
        {
            if (idx >= level_terrain.cache_count)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: preload pages exceed terrain cache\n"));
                abort();
            }
            page = &level_terrain.cache[idx];
            sector = level_resource.preload_models[idx];
            uint32 available = level_terrain.available_pages;
            page->state = -1;
            files = level_terrain.files;
            level_terrain.available_pages = available - 1;
            if (sector >= (uint32)level_terrain.sector_count)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: preload sector outside terrain catalogue\n"));
                abort();
            }
            page->sector = sector;
            page->file = &files[sector];
            uint32 reusable = level_terrain.reusable_pages;
            page->animation = level_terrain.sectors[sector].animation;
            level_terrain.reusable_pages = reusable - 1;
            if (sector == (prev_sector & 255))
                ++page_idx;
            else
            {
                page_idx = 0;
                if ((prev_sector & 255) != 254)
                {
                    terrain_relocate(prev_sector & 255);
                    page_idx = 0;
                }
                prev_sector = sector;
                level_terrain.sectors[sector].resource_state = LEVEL_TERRAIN_CACHED;
                level_terrain.sectors[sector].animation->master->res = animation_terrain_bind(level_terrain.sectors[sector].res, &page->destination, 1, page->destination.capacity_bytes);
            }
            if (page_idx >= 4)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: terrain preload exceeds four sector pages\n"));
                abort();
            }
            level_terrain.sectors[sector].pages[page_idx] = page->destination;
        }
        terrain_relocate((sint32)prev_sector);
    }
    SysLoadTextureCacheOverlay(GAME_MODULE_NONE);
}

static ANIMATION_RESOURCE *weapon_required_resource(const char *name)
{
    GAME_FILE_BUFFER src;
    if (hog_find_entry_buffer(&level_resource.models, name, &src))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: required weapon resource %s missing\n", name));
        abort();
    }
    return animation_res_import(&level_resource.native_models, &src, ANIMATION_RESOURCE_GMD);
}

static uint32 WeaponInit(void)
{
    uint32 idx;
    const char *name;
    char far_name[16];
    FUNCTION_MARKER(0x80153578, "FULL.INIT.OVL");
    player_weapon_mask = 0;
    for (idx = 0; idx < 26; ++idx)
    {
        player_ammo[idx].loaded = 0;
        name = weapon_profile(idx)->asset;
        player_ammo[idx].reserve = 0;
        GAME_FILE_BUFFER src;
        if (!name || !name[0] || hog_find_entry_buffer(&level_resource.models, name, &src))
        {
            weapon_models[idx] = NULL;
            continue;
        }
        ANIMATION_RESOURCE *res = animation_res_import(&level_resource.native_models, &src, ANIMATION_RESOURCE_GMD);
        weapon_models[idx] = animation_create_master(res, 0x04010000);
        strcpy(far_name, weapon_profile(idx)->asset);
        far_name[0] = 'X';
        if (!hog_find_entry_buffer(&level_resource.models, far_name, &src))
            weapon_models[idx]->far_res = animation_res_import(&level_resource.native_models, &src, ANIMATION_RESOURCE_GMD);
    }
    ANIMATION_RESOURCE *vest = weapon_required_resource("VEST.GMD");
    weapon_default_master = animation_create_master(vest, 0x04010000);
    ANIMATION_RESOURCE *far_vest = weapon_required_resource("XEST.GMD");
    weapon_default_master->far_res = far_vest;
    for (idx = 0; idx < WEAPON_SLOT_COUNT; ++idx)
    {
        animation_create_simple(far_vest, NULL, 0x04010000, &weapon_pool.slots[idx].anim, 0);
        weapon_pool.slots[idx].anim->attachment = NULL;
        weapon_pool.slots[idx].anim->flags[1] = 17;
        weapon_pool.slots[idx].reference = (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_FREE};
    }
    weapon_taser.target_identity = (uint16)0xFFFF;
    weapon_taser.armed = (uint8)1;
    return 1;
}

sint32 init_player_state(void)
{
    uint8 new_player;
    sint32 level;
    FUNCTION_MARKER(0x801537AC, "FULL.INIT.OVL");
    GameSysJoystickInit();
    WeaponInit();
    new_player = SaveIsPlayerVirginal();
    if (new_player || player_demo.active == 1)
    {
        SaveObjectivesNTimersClear();
        PlayerReinit();
    }
    else if (mission_checkpoint.valid)
        SaveRestoreContinue();
    else
    {
        SaveObjectivesNTimersClear();
        level = ((sint16)level_metadata.selected_level);
        if (level == 0 || level == 5 || level == 7 || level == 11 || level == 14)
            PlayerReinit();
        else
            SavePlayerRestore();
    }
    return SysPostMessage(17, 0, 65534, 65534, 0, 0, 0, 0);
}

static sint32 player_collision_init(GAME_OBJECT *actor)
{
    uint32 idx;
    ANIMATION *anim;
    COLLISION_STATE *col;
    COLLISION_DETECTOR *detector, *hip, *head = NULL;
    COLLISION_DETECTOR_SETTINGS cfg;
    const uint32 collision_mode = 3;
    FUNCTION_MARKER(0x80153A50, "FULL.INIT.OVL");
    for (idx = 0; idx < COLLISION_CONTACT_CAPACITY; ++idx)
    {
        player_collision.lists[PLAYER_CONTACT_HIP][idx] = &player_collision.contacts[PLAYER_CONTACT_HIP][idx];
        player_collision.lists[PLAYER_CONTACT_PART14][idx] = &player_collision.contacts[PLAYER_CONTACT_PART14][idx];
        player_collision.lists[PLAYER_CONTACT_SHARED_PARTS][idx] = &player_collision.contacts[PLAYER_CONTACT_SHARED_PARTS][idx];
    }
    CollisionGobjInit(actor, &collision_mode);
    anim = actor->animation;
    cfg.matrix = &anim->frame->world;
    cfg.offset.v[0] = 0;
    cfg.offset.v[1] = -73;
    cfg.offset.v[2] = 0;
    /* authorized sf-init-animation-request-fourth-word repair */
    cfg.offset.v[3] = 0;
    cfg.radius = 48;
    cfg.ny_range[0] = 0xB50;
    cfg.ny_range[1] = 0x7FFFFFFF;
    cfg.resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = 0;
    cfg.resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = 0;
    cfg.resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = 4096;
    cfg.resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = 4096;
    cfg.contacts = player_collision.lists[PLAYER_CONTACT_HIP];
    CollisionDetectorCreate(&player_collision.detectors[PLAYER_DETECTOR_HIP], &cfg, actor);
    anim = actor->animation;
    cfg.matrix = &anim->parts[14]->world;
    cfg.offset.v[0] = 0;
    cfg.offset.v[1] = -4;
    cfg.offset.v[2] = 0;
    cfg.radius = 20;
    cfg.ny_range[0] = 0xB50;
    cfg.ny_range[1] = 0x7FFFFFFF;
    cfg.resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = 0;
    cfg.resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = 0;
    cfg.resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = 4096;
    cfg.resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = 4096;
    cfg.contacts = player_collision.lists[PLAYER_CONTACT_PART14];
    CollisionDetectorCreate(&player_collision.detectors[PLAYER_DETECTOR_PART14], &cfg, actor);
    anim = actor->animation;
    cfg.matrix = &anim->parts[7]->world;
    cfg.offset.v[0] = 0;
    cfg.offset.v[1] = 3;
    cfg.offset.v[2] = -5;
    cfg.radius = 16;
    cfg.ny_range[0] = 0xB50;
    cfg.ny_range[1] = 0x7FFFFFFF;
    cfg.resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = 0;
    cfg.resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = 0;
    cfg.resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = 4096;
    cfg.resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = 4096;
    cfg.contacts = player_collision.lists[PLAYER_CONTACT_SHARED_PARTS];
    CollisionDetectorCreate(&player_collision.detectors[PLAYER_DETECTOR_PART7], &cfg, actor);
    anim = actor->animation;
    cfg.matrix = &anim->parts[1]->world;
    cfg.offset.v[0] = 0;
    cfg.offset.v[1] = 3;
    cfg.offset.v[2] = -5;
    cfg.radius = 16;
    cfg.ny_range[0] = 0xB50;
    cfg.ny_range[1] = 0x7FFFFFFF;
    cfg.resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = 0;
    cfg.resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = 0;
    cfg.resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = 4096;
    cfg.resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = 4096;
    cfg.contacts = player_collision.lists[PLAYER_CONTACT_SHARED_PARTS];
    CollisionDetectorCreate(&player_collision.detectors[PLAYER_DETECTOR_PART1], &cfg, actor);
    col = actor->movement->collision;
    col->secondary = NULL;
    hip = player_collision.detectors[PLAYER_DETECTOR_HIP];
    col = actor->movement->collision;
    col->hip = hip;
    detector = player_collision.detectors[PLAYER_DETECTOR_PART7];
    col = actor->movement->collision;
    col->suspended = hip;
    CollisionDetectorAddToList(detector, 0, &head);
    CollisionDetectorAddToList(player_collision.detectors[PLAYER_DETECTOR_PART1], 1, &head);
    CollisionDetectorAddToList(player_collision.detectors[PLAYER_DETECTOR_PART14], 2, &head);
    CollisionGobjSetPushDetectorList(actor, head);
    CollisionGobjSetPushDetector(actor, -1);
    actor->movement->collision->mode = 3;
    actor->movement->character->turn_rate[1] = 0x599;
    return 1;
}

uint32 GameCameraScrimInit(void)
{
    ANIMATION_RESOURCE *res;
    uint32 idx, extent = 0;
    RENDER_PRIMITIVE *prim;
    PSX_RECT rects[CAMERA_SCROLL_PRIMITIVE_COUNT], *rect;
    const LEVEL_SETTINGS *cfg;
    sint32 x, y, src_x, src_y;
    FUNCTION_MARKER(0x8015421C, "FULL.INIT.OVL");
    res = level_model_find("SCRIM.EMD", ANIMATION_RESOURCE_EMD);
    if (res != 0)
    {
        scrim_create(res);
        JoystickDeactivateMenu(1);
    }
    else
        JoystickDeactivateMenu(0xFFFFFFFF);
    cfg = &level_settings;
    x = cfg->scrim[0];
    if (x != 0)
    {
        y = cfg->scrim[1];
        src_x = cfg->scrim[2];
        src_y = cfg->scrim[3];
        rects[0].x = x;
        rects[1].y = y + 64;
        rects[2].y = y + 64;
        rects[0].y = y;
        rects[0].w = 1;
        rects[0].h = 64;
        rects[1].x = x + 63;
        rects[1].w = 1;
        rects[1].h = 64;
        rects[2].x = x;
        rects[2].w = 1;
        rects[2].h = 64;
        rects[3].x = x;
        rects[3].y = y + 128;
        rects[3].w = 1;
        rects[3].h = 64;
        rects[4].x = x + 63;
        rects[4].y = y + 192;
        rects[4].w = 1;
        rects[4].h = 64;
        rects[5].x = x;
        rects[5].y = y + 192;
        rects[5].w = 1;
        rects[5].h = 64;
        for (idx = 0; idx < 6; ++idx)
        {
            prim = &camera_scroll_primitives[idx];
            rect = &rects[idx];
            SetDrawMove(&prim->packet.move, rect, src_x + idx, src_y);
            prim->depth = 1;
            prim->node = NULL;
        }
        rects[6].w = 63;
        rects[6].h = 256;
        rects[6].x = x + 1;
        rects[6].y = y;
        SetDrawMove(&camera_scroll_primitives[6].packet.move, &rects[6], x, y);
        camera_scroll_primitives[6].depth = 1;
        camera_scroll_primitives[6].node = NULL;
        for (idx = 0; idx < 6; ++idx)
        {
            rect = &rects[7 + idx];
            rect->x = src_x + idx;
            rect->w = 1;
            rect->h = 64;
            rect->y = src_y;
        }
        SetDrawMove(&camera_scroll_primitives[7].packet.move, &rects[7], x + 63, y + 64);
        camera_scroll_primitives[7].depth = 1;
        camera_scroll_primitives[7].node = NULL;
        SetDrawMove(&camera_scroll_primitives[8].packet.move, &rects[8], x + 62, y + 64);
        camera_scroll_primitives[8].depth = 1;
        camera_scroll_primitives[8].node = NULL;
        SetDrawMove(&camera_scroll_primitives[9].packet.move, &rects[9], x + 63, y);
        camera_scroll_primitives[9].depth = 1;
        camera_scroll_primitives[9].node = NULL;
        SetDrawMove(&camera_scroll_primitives[10].packet.move, &rects[10], x + 63, y + 192);
        camera_scroll_primitives[10].depth = 1;
        camera_scroll_primitives[10].node = NULL;
        SetDrawMove(&camera_scroll_primitives[11].packet.move, &rects[11], x + 62, y + 192);
        camera_scroll_primitives[11].depth = 1;
        camera_scroll_primitives[11].node = NULL;
        SetDrawMove(&camera_scroll_primitives[12].packet.move, &rects[12], x + 63, y + 128);
        extent = (uint16)rects[12].w | (uint32)(uint16)rects[12].h << 16;
        camera_scroll_primitives[12].depth = 1;
        camera_scroll_primitives[12].node = NULL;
    }
    scrim_scroll(0);
    return extent;
}

sint32 init_player(GAME_OBJECT *actor, FRAME **frame_ret)
{
    uint32 saved_max_z, idx;
    CAMERA *camera;
    VIEW *view;
    GAME_OBJECT **slot;
    GAME_OBJECT *grenade;
    ANIMATION *grenade_anim;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    MATRIX matrix;
    ANIMATION_RESOURCE *res;
    uint16 id;
    sint32 level;
    FUNCTION_MARKER(0x80153D88, "FULL.INIT.OVL");
    LevelGetHMDModel("GABE.HMD", &level_resource.player_model);
    animation_create_hmd(level_resource.player_model, &player_animation_clips, 0, 30, &actor->animation, 0);
    anim = actor->animation;
    anim->sort_mode = (sint16)(uint16)(((uint16)actor->identity) + 0x2000u);
    view_set_reference(actor->animation);
    master = actor->animation->master;
    saved_max_z = master->bounds[1].vz;
    master->bounds[1].vz = 32;
    InitBxv(actor->animation->master);
    camera = &game_camera;
    master->bounds[1].vz = (sint32)(sint16)saved_max_z;
    anim = actor->animation;
    view = camera->view;
    player_actor = actor;
    EGSDisplayAddAnim(view, anim);
    actor->animation->depth_bias = -1;
    CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
    EGSDisplayPointSourceInit(&player_flashlight_source);
    EGSDisplayPointSourceFrame(&player_flashlight_source, actor->animation->parts[8]);
    EGSDisplayPointSourceParams(&player_flashlight_source, 200, 0x20282828);
    *frame_ret = actor->animation->frame;
    /* authorized sf-init-player-required-output-errors repair */
    if (!LevelGetGameObjectMatrix(actor->identity, &matrix))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: INIT player matrix lookup failed\n"));
        abort();
    }
    matrix.t[1] += 105u;
    MovementGobjInit(actor, &matrix, NULL, NULL, 1);
    MovementGobjInitCAS(actor, 0xE66, 0x599);
    PhysicsGobjBasicInit(actor, 4096, 1);
    player_collision_init(actor);
    for (idx = 0; idx < 2; ++idx)
    {
        slot = &grenade_objects.actors[idx];
        *slot = memory_alloc(sizeof(**slot));
        if (!*slot)
        {
            EGSDebugAssert(1, NULL, diagnostic_file_init, 2738);
            DEBUG_OUTPUT(fprintf(stderr, "SF: INIT grenade actor allocation failed\n"));
            abort();
        }
        frame_create(&grenade_objects.frames[idx]);
        res = level_model_find("GRENADE.GMD", ANIMATION_RESOURCE_GMD);
        grenade = *slot;
        animation_create_simple(res, grenade_objects.frames[idx], 0x04010000, &grenade->animation, 0);
        grenade_anim = (*slot)->animation;
        if (!grenade_anim)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: INIT grenade model creation failed\n"));
            abort();
        }
        grenade_anim->parts = NULL;
        (*slot)->animation->flags[1] = 17;
        (*slot)->animation->parts = NULL;
        (*slot)->movement = NULL;
        MovementGobjInit(*slot, &matrix, NULL, NULL, 0);
        PhysicsGobjBasicInit(*slot, 4096, 1);
        CollisionGobjBasicInit(*slot, (sint32)0x80000001, 409, 3993, -1, -1);
        (*slot)->character_animation = NULL;
        (*slot)->identity = 666;
        (*slot)->runtime_flags[2] = 15;
        (*slot)->flags[0] = 1;
        (*slot)->mode = 19;
    }
    id = actor->identity;
    actor->runtime_flags[3] = 0;
    actor->parameters = level_object_at((uint32)(sint32)(sint16)id)->parameters;
    actor->runtime_flags[2] = 1;
    flashlight_init(&player_flashlight);
    flashlight_set_matrix(&player_flashlight, &actor->animation->parts[0]->world, 1);
    flashlight_set_params(&player_flashlight, level_settings.flashlight_colour[0], level_settings.flashlight_colour[1], level_settings.flashlight_colour[2]);
    EGSDebugAssertCallback(NULL);
    level = ((sint16)level_metadata.selected_level);
    player_fire.trigger_ready = 1;
    player_fire.fire_tick = 0;
    player_fire.burst = 0;
    player_fire.shot_phase = 0;
    player_aim.mode = 0;
    player_interaction.capture_fire_blocked = 0;
    game_session.scripted = 0;
    if (level == 3)
        footstep_effect_mode = 1;
    else if (level == 7 || (uint16)(level - 9) < 2u)
        footstep_effect_mode = 2;
    else
        footstep_effect_mode = 0;
    player_fire.streak = 0;
    player_interaction.event = 0;
    player_interaction.target = -1;
    player_burning_phase = 0;
    return voice_reset();
}
