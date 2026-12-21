#ifndef ANIMATION_H
#define ANIMATION_H

#include "common.h"
#include "frame.h"
#include "file.h"
#include "stream.h"

typedef struct ANIMATION ANIMATION;
typedef struct ANIMATION_MASTER ANIMATION_MASTER;
typedef struct ANIMATION_FACE ANIMATION_FACE;
typedef struct ANIMATION_RESOURCE ANIMATION_RESOURCE;
typedef struct ANIMATION_TERRAIN_RESOURCE ANIMATION_TERRAIN_RESOURCE;
typedef struct TERRAIN_LIGHT_TABLE TERRAIN_LIGHT_TABLE;

typedef struct COLLISION_HOTBOX COLLISION_HOTBOX;
typedef struct ANIMATION_CLIPS ANIMATION_CLIPS;
typedef struct ANIMATION_TRACK ANIMATION_TRACK;

typedef intptr (*ANIMATION_TRACK_CALLBACK)(ANIMATION *anim, uint32 event, void *payload);

typedef enum
{
    ANIMATION_STEP_SCALAR,
    ANIMATION_STEP_CLIP_CHANGED
} ANIMATION_STEP_KIND;

typedef struct
{
    ANIMATION_STEP_KIND kind;

    union
    {
        intptr scalar;
        const uint8 *clip;
    } value;
} ANIMATION_STEP_RESULT;

typedef uint32 (*ANIMATION_UPDATE_CALLBACK)(ANIMATION *anim);
extern ANIMATION_UPDATE_CALLBACK animation_update_callback;

enum
{
    ANIMATION_TRACK_CAPACITY = 14,
    ANIMATION_TRACK_JOINT_CAPACITY = 15
};

typedef struct
{
    const uint8 *data;
    GAME_FILE_BUFFER src;
} ANIMATION_CLIP;

struct ANIMATION_CLIPS
{
    union
    {
        ANIMATION_CLIP single;
        const ANIMATION_CLIP *entries;
    };
};

typedef enum
{
    ANIMATION_RESOURCE_GMD,
    ANIMATION_RESOURCE_HMD,
    ANIMATION_RESOURCE_EMD
} ANIMATION_RESOURCE_KIND;

typedef struct
{
    MATRIX bind_matrix;
    sint16 parent_idx;
    GAME_FILE_BUFFER src;
    uint32 vertex_triplets;
    uint32 file_offset;
} ANIMATION_RESOURCE_PART;

typedef struct
{
    const ANIMATION_RESOURCE *res;
    uint32 file_offset;
} HMD_NORMAL_REF;

enum
{
    ANIMATION_DAMAGE_CAPACITY = 10
};

typedef struct
{
    ANIMATION *owner;
    FRAME **parts;
    SVECTOR *rot;
    sint32 damage_count;
    HMD_NORMAL_REF damage[ANIMATION_DAMAGE_CAPACITY];
} ANIMATION_BINDING;

typedef struct
{
    sint32 count;
    ANIMATION_BINDING *entries;
} ANIMATION_BINDING_CACHE;

typedef struct
{
    VEC4 min;
    VEC4 max;
} ANIMATION_BONE_BOUNDS;

typedef enum
{
    ANIMATION_REGISTER_SCALAR,
    ANIMATION_REGISTER_BOUNDS
} ANIMATION_REGISTER_KIND;

typedef struct
{
    ANIMATION_REGISTER_KIND kind;

    union
    {
        sint32 scalar;
        ANIMATION_BONE_BOUNDS *bounds;
    } value;
} ANIMATION_REGISTER_RESULT;

enum
{
    ANIMATION_LIGHT_COLOR_WORDS = 45
};

extern const uint32 animation_default_light_colors[ANIMATION_LIGHT_COLOR_WORDS];
extern const uint32 animation_gunflash_colors[ANIMATION_LIGHT_COLOR_WORDS];
sint32 EndFlash(ANIMATION *anim);
intptr EGSAnimGunFlash(ANIMATION *anim, sint32 ticks);
ANIMATION_MASTER *EGSAnimGunFlash2(ANIMATION *anim, sint32 ticks, uint32 colour);

extern uint16 animation_prim_budget;

typedef struct
{
    VEC3S min;
    VEC3S max;
    GAME_FILE_BUFFER src;
    uint32 file_offset;
} ANIMATION_RESOURCE_SECTOR;

enum
{
    ANIMATION_HOTBOX_ABSENT,
    ANIMATION_HOTBOX_TABLE,
    ANIMATION_HOTBOX_SENTINEL
};

struct ANIMATION_RESOURCE
{
    GAME_FILE_BUFFER src;
    uint64 geometry_version;
    uint16 image_origin, image_size;
    ANIMATION_RESOURCE_KIND kind;
    sint16 sector_id;
    ANIMATION_TERRAIN_RESOURCE *terrain;
    ANIMATION_RESOURCE *next;
    VEC3S bounds[2];
    sint32 part_count;
    ANIMATION_RESOURCE_PART *parts;
    ANIMATION_BINDING_CACHE *bindings;
    ANIMATION_BONE_BOUNDS *bone_bounds;
    uint32 sector_count;
    ANIMATION_RESOURCE_SECTOR *sectors;
    TERRAIN_LIGHT_TABLE *lights;
    uint8 hotbox_kind;
    uint32 hotbox_count;
    COLLISION_HOTBOX *hotboxes;
};

typedef enum
{
    ANIMATION_CACHE_SCALAR,
    ANIMATION_CACHE_RELEASED
} ANIMATION_CACHE_KIND;

typedef struct
{
    ANIMATION_CACHE_KIND kind;

    union
    {
        sint32 scalar;
        ANIMATION *released;
    } value;
} ANIMATION_CACHE_RESULT;

struct ANIMATION_TRACK
{
    LIST_NODE *node;
    sint16 id;
    uint32 flags;
    const uint8 *clip;
    const uint8 *cursor;
    GAME_FILE_BUFFER src;
    uint32 frame;
    ANIMATION_TRACK_CALLBACK callback;
    uint32 event_mask;
    void *payload;
    sint32 channel;
    uint32 repeats;
    SVECTOR blend_rot[ANIMATION_TRACK_JOINT_CAPACITY];
};

typedef struct
{
    uint32 flags;
    SVECTOR vertices[8];
    uint32 invalid;
} ANIMATION_BOX;

struct ANIMATION_MASTER
{
    /* bounds[0].pad is copied metadata; bounds[1].pad is point-light colour */
    VECTOR bounds[2];
    ANIMATION_RESOURCE *res;
    ANIMATION_RESOURCE *far_res;
    uint32 flags;
    const ANIMATION_CLIPS *clips;
    ANIMATION_BOX box;
};

typedef struct
{
    const uint32 *colors;
    RGB16 color;
} ANIMATION_LIGHTING;

struct ANIMATION
{
    LIST_NODE *scene_node;
    ANIMATION *sector;
    uint8 flags[4];
    FRAME *frame;
    ANIMATION_MASTER *master;
    sint16 sort_mode;
    sint16 depth_bias;

    union
    {
        FRAME **parts;
        ANIMATION *attachment;
        uint32 packed_colour;
    };

    ANIMATION_LIGHTING *lighting;
    LIST_NODE *tracks;
    SVECTOR *rot;
    ANIMATION_FACE *faces;
};

ANIMATION_MASTER *animation_create_master(ANIMATION_RESOURCE *res, uint32 flags);
sint32 animation_master_link(ANIMATION *anim, ANIMATION_RESOURCE *res, uint8 unique);

void animation_masters_reset(void);

sint32 animation_create_simple(ANIMATION_RESOURCE *res, FRAME *frame, uint32 flags, ANIMATION **anim_ret, uint8 unique);
sint32 animation_create_hmd(ANIMATION_RESOURCE *res, const ANIMATION_CLIPS *clips, sint32 unused, uint32 indexed, ANIMATION **anim_ret, sint32 cache_count);

uint32 animation_get_bounds(const ANIMATION *anim, VEC4 bounds[2]);

sint32 EGSCollideGetTransformedBox(const ANIMATION *anim, VEC3 box[4]);

extern const GsF_LIGHT animation_zero_light;

uint32 animation_get_frame(const ANIMATION *anim, FRAME **frame_ret);
sint32 animation_show_detail(ANIMATION *anim);
sint32 animation_hide_detail(ANIMATION *anim);

sint32 animation_render_depth(const ANIMATION *anim);

void animation_detach_payload(const void *payload);
sint32 EGSHAnimationInit(void);

ANIMATION_TRACK *EGSDisplayGetHA(ANIMATION *anim, sint32 id);
ANIMATION_TRACK *EGSDisplayGetHAWithType(ANIMATION *anim, sint32 channel);
sint32 EGSDisplayHAStop(ANIMATION *anim, sint32 id);

ANIMATION_TRACK *EGSDisplayHAStart3(ANIMATION *anim, sint32 id, uint32 repeats, uint32 channel);
ANIMATION_TRACK *EGSDisplayHAStartUnique(ANIMATION *anim, sint32 id, uint8 repeats);

sint32 EGSDisplayHASetCurrentFrame(ANIMATION *anim, sint32 id, sint32 frame_tag);

uint32 EGSDisplayAnimateHMD(ANIMATION *anim);

ANIMATION_CACHE_RESULT EGSDisplayHMDCache(ANIMATION *anim, sint32 acquire);

extern const ANIMATION_CLIPS player_animation_clips;
void player_animation_res_release(void);

sint32 LoadPlayerAnimations(uint8 common);

const sint8 *CASGetHipMotion(sint32 id);

ANIMATION_RESOURCE *animation_res_import(ANIMATION_RESOURCE **catalogue, const GAME_FILE_BUFFER *src, ANIMATION_RESOURCE_KIND kind);
ANIMATION_RESOURCE *level_model_find(const char *name, ANIMATION_RESOURCE_KIND kind);
sint32 LevelGetHMDModel(const char *name, ANIMATION_RESOURCE **res_ret);
ANIMATION_TERRAIN_RESOURCE *animation_terrain_res_at(uint32 idx);
ANIMATION_RESOURCE *animation_terrain_bind(ANIMATION_TERRAIN_RESOURCE *terrain, const STREAM_BUFFER *pages, uint32 page_count, uint32 page_bytes);
void animation_terrain_decode(ANIMATION_TERRAIN_RESOURCE *terrain);
uint32 animation_tex_metrics(const ANIMATION_RESOURCE *res, uint16 placement_ret[6]);
void animation_tex_filter(ANIMATION_RESOURCE *res);
GAME_FILE_BUFFER animation_res_file_span(const ANIMATION_RESOURCE *res, uint32 offset, uint32 bytes, uint32 alignment);
void animation_terrain_res_release(void);
void animation_res_file_read(const ANIMATION_RESOURCE *res, uint32 offset, void *dst, uint32 bytes);
uint32 animation_res_file_size(const ANIMATION_RESOURCE *res);

intptr EGSDisplayGetSectorRotBoxList(ANIMATION *anim, uint32 *count_ret, COLLISION_HOTBOX **boxes_ret);
sint32 EGSDisplayGetSectorBox(const ANIMATION_RESOURCE *res, ANIMATION_MASTER *master);
sint32 FixupEMDGameObject(ANIMATION_RESOURCE *res, ANIMATION *anim);

#include "object.h"

typedef struct COLLISION_FACE COLLISION_FACE;

typedef struct
{
    uint32 descriptor;
    uint8 edge_flags;
    uint8 present;
} COLLISION_FACE_METADATA;

struct COLLISION_FACE
{
    uint32 vertex_count;
    COLLISION_FACE_METADATA metadata;
    SVECTOR *normal;
    SVECTOR normal_storage;
    SVECTOR *const *vertices;
};

struct ANIMATION_FACE
{
    ANIMATION_FACE *prev;
    ANIMATION_FACE *next;
    COLLISION_FACE polygon;
    SVECTOR *vertices[4];
};

enum
{
    ANIMATION_FACE_POOL_COUNT = 150
};

extern ANIMATION_FACE *animation_face_free;

void EGSFastInitFaceList(void);

sint32 actor_polygon_point(GAME_OBJECT *actor, const VEC3 *origin, VEC3 *pos, VEC3 *normal);

enum
{
    COLLISION_FAKE_FACE_COUNT = 30
};

typedef struct
{
    VEC3 vertices[4];
    VEC3 normal;
} COLLISION_FAKE_QUAD;

void collision_fake_faces_init(void);
void CollisionClearFakeFaces(void);
uint32 CollisionGobjAddFakeFace(GAME_OBJECT *actor, const COLLISION_FAKE_QUAD *quad);

sint32 FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8 update);

sint32 FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);

#endif
