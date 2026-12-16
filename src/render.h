#ifndef RENDER_H
#define RENDER_H

typedef struct ANIMATION_MASTER ANIMATION_MASTER;
typedef struct GAME_OBJECT GAME_OBJECT;

#include "common.h"
#include "frame.h"
#include "xport.h"
#include "psx.h"

typedef struct
{
    sint32 scene_tick;
    uint32 effect_tick;
    sint16 present_index;
    sint16 build_index;
    uint8 scene_enabled;
    uint8 fog_scrim_enabled;
    uint8 fog_flash_pending;
    uint32 reference_depth;
    uint32 sort_level;
    uint16 ordering_index;
    uint16 submitted_primitives;
    uint32 geometry_draw_count;
    uint32 last_present_vblank;
    uint32 terrain_animation_tick;
    uint8 alternate_view_pending;
    char diagnostic[8];
    uint8 packets_exhausted;
} RENDER_FRAME;

extern RENDER_FRAME render_frame;

typedef struct
{
    uint32 configured_parameters;
    uint32 active_parameters;
    uint32 active_limit;
} RENDER_FOG;

extern RENDER_FOG render_fog;

typedef struct
{
    VEC3 position;
    sint16 heading;
    uint8 red_tint;
} RENDER_LIGHT;

typedef struct
{
    RENDER_LIGHT *lights;
    uint32 count;
    uint32 capacity;
    sint16 selected_index;
} RENDER_LIGHT_SNAPSHOT;

extern RENDER_LIGHT_SNAPSHOT render_light_snapshot;
void render_frame_lights_release(void);

extern GsF_LIGHT render_reference_light;
extern const GsF_LIGHT render_scene_light;

uint32 EGSDisplaySort(uint32 enabled, sint32 elapsed);
uint32 EGSDeviceRender(void);
uint32 EGSDisplayReinitCameras(void);
void render_set_sort_level(sint32 level);

sint32 EGSDisplayGetFuzzyFoggedOutDistance(void);

void EGSDisplaySetTerrainFog(sint16 depth, sint32 strength);

typedef struct VIEW VIEW;

typedef struct
{
    GsNativeOT *table;
    sint32 origin;
} RENDER_OT_TARGET;

sint32 HMDInitOT(void);
GsNativeOT *render_hmd_ordering(sint32 idx);
GsNativeOT *render_view_ordering(sint32 idx);
uint32 *render_ordering_slot(const RENDER_OT_TARGET *target, sint32 offset);
GsNativeOT *render_frame_ordering(sint32 idx);
void render_view_ordering_release(VIEW *view);
void render_ordering_release(void);

sint32 EGSDisplayCameraMalloc(VIEW *view, sint32 packet_count);
uint32 EGSDisplayInit(void);
uint32 EGSDisplayResetOTs(void);

typedef struct
{
    uint8 *storage;
    uint32 storage_bytes;
    uint8 *frame[2];
    uint32 frame_bytes;
    uint32 reservation_budget;
    uint32 reserved_half;
    uint16 primitive_capacity;
    uint8 timeout;
    uint8 *submission_end;
    uint8 *alternate[2];
} RENDER_PACKETS;

extern RENDER_PACKETS render_packets;

void render_packets_configure(uint32 frame_bytes, uint8 reversed);
uint32 *render_packet_frame(sint32 frame);
sint32 render_packet_available(sint32 frame);
void render_packets_set_timeout(uint8 timeout);
void render_packets_release(void);
uint32 render_packets_reclaim(uint32 idle_result);
void render_packet_require_output(uint32 *packet, uint32 bytes);
void *EGSDisplayPacketAreaMalloc(uint32 bytes);

sint32 EGSDisplaySubdividePolys(void);

void packet_split_gt4(uint32 *polygon, uint32 **cursor, const RENDER_OT_TARGET *ordering, uint32 depth_flags, const uint32 depths[4]);

sint32 polygon_oversized(uint32 fourth_sxy, uint32 triangle);

uint32 polygon_checked_add(uint32 left, uint32 right, uint32 site);

void iegsSubdivideH4(uint32 *polygon, uint32 **cursor, const RENDER_OT_TARGET *ordering, uint32 depth_flags, const uint32 depths[4]);

uint32 EGSDisplayPacketAreaFree(void);

uint32 EGSDisplayMalloc(sint32 bytes);

typedef struct VIEW VIEW;
#include "texture.h"

typedef union
{
    POLY_F3 f3;
    POLY_F4 f4;
    POLY_FT3 ft3;
    POLY_FT4 ft4;
    POLY_G3 g3;
    POLY_G4 g4;
    POLY_GT4 gt4;
    LINE_F2 line_f;
    LINE_G2 line_g;
    DR_MOVE move;
} RENDER_PACKET;

typedef struct
{
    LIST_NODE *node;
    uint32 depth;
    RENDER_PACKET packet;
    sint32 blend;
} RENDER_PRIMITIVE;

typedef struct
{
    uint32 flags;
    sint16 x, y;
    uint16 width, height, clut_x, clut_y;
} QUAD_TEXTURE;

typedef struct
{
    GsGLINE image;
    LIST_NODE *node;
} RENDER_GLINE;

sint32 EGSDisplayBuildLineF(RENDER_PRIMITIVE *prim, sint32 colour, sint32 xy0, sint32 xy1);

sint32 InterfacePlaceQuad(RENDER_PRIMITIVE *prim, sint32 xy, sint16 half_width, sint32 half_height);
uint32 render_prim_flags(const RENDER_PRIMITIVE *prim);
uint32 render_prim_words(const RENDER_PRIMITIVE *prim);
sint32 EGSDisplayAddPoly(VIEW *view, RENDER_PRIMITIVE *prim);
sint32 EGSDisplayDeletePoly(VIEW *view, RENDER_PRIMITIVE *prim);

sint32 EGSDisplayBuildPoly3F(RENDER_PRIMITIVE *prim, uint32 colour, uint32 xy0, uint32 xy1, uint32 xy2);

sint32 EGSDisplayBuildPoly4F(RENDER_PRIMITIVE *prim, sint32 colour, sint32 xy0, sint32 xy1, sint32 xy2, sint32 xy3);

sint32 EGSDisplayBuildPoly3G(RENDER_PRIMITIVE *prim, uint32 colour0, uint32 xy0, uint32 xy1, uint32 xy2, uint32 colour1, uint32 colour2);

sint32 EGSDisplayBuildPoly4G(RENDER_PRIMITIVE *prim, uint32 colour0, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour1, uint32 colour2, uint32 colour3);

sint32 EGSDisplayBuildLineG(RENDER_PRIMITIVE *prim, uint32 colour0, uint32 xy0, uint32 xy1, uint32 colour1);

uint32 EGSDisplayBuildPoly3FT(RENDER_PRIMITIVE *prim, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2);

sint32 EGSDisplayBuildPoly4FT(RENDER_PRIMITIVE *prim, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour, const TEXTURE_RESOURCE *tex, uint32 blend);

void quad_build(RENDER_PRIMITIVE *prim, uint32 xy0, uint32 xy1, uint32 xy3, uint32 xy2, uint32 colour, const QUAD_TEXTURE *tex, sint32 blend);

typedef struct VIEW VIEW;

typedef struct
{
    GsCOORDINATE2 alternate_coordinate;
    GsVIEW2 alternate_view;
    MATRIX alternate[2];
    MATRIX fog_view;
    MATRIX projection;
    FRAME query_frame;
    const MATRIX *selected_projection;
    const uint32 *light_colors;
} RENDER_MATRICES;

extern RENDER_MATRICES render_matrices;

void view_set_alternate_matrix(MATRIX *matrix);
void render_set_relative_matrix(const MATRIX *matrix, const MATRIX *base);
sint32 EGSDisplaySectorOnScreen(const ANIMATION_MASTER *bounds);
void render_load_matrix(const MATRIX *matrix);

void hmd_transform_begin(void);
void hmd_transform(const MATRIX *matrix);
void EGSDisplaySetupGTE_SP(const MATRIX *matrix);

void render_set_matrix(const MATRIX *matrix);
void EGSDisplayTMDSetupGTE(const MATRIX *matrix);
void EGSDisplaySetupGTENoLight(const MATRIX *matrix);

sint32 view_set_local_matrix(VIEW *view, MATRIX *matrix);
void view_set_world_matrix(VIEW *view);

sint32 EGSFastCalculateZ(uint16 x, sint32 y, sint32 z);

uint32 EGSDisplayTMDOnScreen(sint32 maximum_depth, sint32 horizontal_limit);

sint32 LOSCalculateZ(uint16 x, sint32 y, sint32 z);

typedef struct VIEW VIEW;

enum
{
    INFRARED_RING_COUNT = 5,
    INFRARED_RING_BYTES = 8000,
    INFRARED_CANDIDATES = 6
};

typedef struct
{
    uint32 *storage;
    uint32 *begin;
    uint32 *end;
    uint32 *starts[INFRARED_CANDIDATES];
    sint32 depths[INFRARED_CANDIDATES];
    uint32 count;
} INFRARED_RING;

typedef struct
{
    INFRARED_RING rings[INFRARED_RING_COUNT];
    uint32 next_ring;
    uint32 colour;
    uint8 images_pending;
} INFRARED;

extern INFRARED infrared;
extern const uint32 infrared_filter_colour;

uint32 EGSDisplayInfraredOn(VIEW *view, sint32 mode);
uint32 EGSDisplayInfraredOff(VIEW *view);
void infrared_reset_loans(void);
void infrared_sort_trails(void);

sint32 InitImages(void);

typedef struct VIEW VIEW;

typedef struct
{
    GsSPRITE image;
    uint32 depth;
    LIST_NODE *node;
    uint8 held;
} SPRITE;

enum
{
    SPRITE_RESOURCE_COUNT = 64,
    SPRITE_TEMPORARY_COUNT = 42
};

typedef struct
{
    sint16 x, y;
    sint32 count;
    SPRITE *sprites;
} SPRITE_GROUP;

void SpriteClearMulti(SPRITE_GROUP *group);

sint32 EGSDisplayAddSprite(VIEW *owner, SPRITE *spr);
sint32 EGSDisplayDeleteSprite(VIEW *owner, SPRITE *spr);
void SpriteShowMulti(VIEW *owner, SPRITE_GROUP *group);
void SpriteHideMulti(VIEW *owner, SPRITE_GROUP *group);
void SpriteCreateMulti(SPRITE_GROUP *group, sint32 count, SPRITE *sprs);
void SpriteSetMultiXY(SPRITE_GROUP *group, sint16 x, sint16 y);
void SpriteSuperSetXY(SPRITE *sprs, sint32 count, sint32 cx, sint16 y);
SPRITE *SpriteGet(sint32 idx);
uint32 SpriteInitTemporary(void);
SPRITE *SpriteGetTemporary(sint32 count);
uint32 SpriteDisposeTemporary(SPRITE *block);
sint32 EGSTextureCreateSprite(const TEXTURE_RESOURCE *tex, SPRITE *spr, sint32 x, sint32 y, uint32 width, uint16 height);

sint32 EGSTextureSetSpriteTransparency(SPRITE *spr, sint32 mode);

uint32 sprite_fog(SPRITE *spr, sint32 depth);

typedef struct
{
    uint32 tag;
    uint16 polygon_count;
    uint16 positions_offset;
    uint16 normals_offset;
    sint16 bounds[2][3];
    uint16 reserved;
} GMD_FILE_HEADER;

typedef struct
{
    uint32 uv0_texture;
    uint32 uv1_uv2;
    uint32 vertices_flags;
    uint32 normal_indices;
} GMD_FILE_POLYGON;

_Static_assert(sizeof(GMD_FILE_HEADER) == 24, "GMD header extent");
_Static_assert(offsetof(GMD_FILE_HEADER, polygon_count) == 4 && offsetof(GMD_FILE_HEADER, positions_offset) == 6 && offsetof(GMD_FILE_HEADER, normals_offset) == 8 && offsetof(GMD_FILE_HEADER, bounds) == 10, "GMD header fields");
_Static_assert(sizeof(GMD_FILE_POLYGON) == 16, "GMD polygon extent");
_Static_assert(offsetof(GMD_FILE_POLYGON, uv0_texture) == 0 && offsetof(GMD_FILE_POLYGON, uv1_uv2) == 4 && offsetof(GMD_FILE_POLYGON, vertices_flags) == 8 && offsetof(GMD_FILE_POLYGON, normal_indices) == 12, "GMD polygon fields");

sint32 EGSDisplayRegisterDamage(const VEC3 *pos, const VEC3 *n, const VEC3 *guide, const TEXTURE_RESOURCE *tex, GAME_OBJECT *actor, uint8 footprint);

sint32 SortDamage(uint32 ot_idx);

sint32 EGSDisplayRemoveDamage(GAME_OBJECT *actor);

sint32 InitDamagePolys(void);

#endif
