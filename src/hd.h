#ifndef HD_H
#define HD_H

#include "xport.h"
#include "psx.h"

typedef struct FRAME FRAME;

typedef struct
{
    float radius, angles[3];
} HD_BILLBOARD_STATE;

typedef struct
{
    float left, top, right, bottom, angle, offset_y;
} HD_SPRITE_STATE;

typedef struct
{
    CVECTOR end_color;
    float offsets[2][2];
    uint8 additive;
} HD_LINE_STATE;

typedef struct
{
    VECTORF previous[4], current[4];
    CVECTOR previous_color, color;
    uint64 tick, epoch;
    uint8 ready;
    uint8 kind;
    uint16 image_origin, image_size;
    HD_BILLBOARD_STATE previous_billboard, billboard;
    HD_SPRITE_STATE previous_sprite, sprite;
    HD_LINE_STATE previous_line, line;
    CVECTOR previous_colors[4], colors[4];
} HD_EFFECT_HISTORY;

void hd_effect_reset(HD_EFFECT_HISTORY *history);
void hd_effect_image(HD_EFFECT_HISTORY *history, uint32 u, uint32 v, uint32 width, uint32 height);
void hd_effect_capture(HD_EFFECT_HISTORY *history, const VECTORF vertices[3], uint32 color);
void hd_billboard_capture(HD_EFFECT_HISTORY *history, const VECTORF *center, float radius, const sint32 angles[3], uint32 color);
void hd_sprite_capture(HD_EFFECT_HISTORY *history, const VECTORF *center, const GsSPRITE *sprite, float offset_y, uint8 fast);
void hd_line_capture(HD_EFFECT_HISTORY *history, const VECTORF points[2], const uint32 colors[2], const float offsets[2][2]);
void hd_quad_capture(HD_EFFECT_HISTORY *history, const VECTORF points[4], uint32 color);
struct ANIMATION_RESOURCE;
struct ANIMATION;
struct VIEW;
struct LIST_NODE;
struct EMD_PROJECTED_VERTEX;

typedef struct
{
    float light[3][3];
    float color[3][3];
    float back[3];
    float input[3];
} HD_LIGHT;

typedef struct
{
    SVECTOR positions[3];
    SVECTOR normals[3];
    uint16 part[3];
    uint16 normal_part[3];
    uint32 source_indices[3];
    uint32 sector;
    uint32 face;
    uint16 uv[3];
    uint16 clut;
    uint16 page;
    uint16 image_origin, image_size;
    uint8 image_partition;
    uint8 semi;
    uint8 kind;
    uint8 shaded;
    uint8 half;
} HD_TRIANGLE;

typedef struct
{
    QUATF rotation;
    MATRIXF stretch;
} HD_POSE;

typedef struct
{
    HD_POSE previous;
    HD_POSE current;
    VECTORF previous_velocity, velocity;
    uint64 tick;
    uint64 epoch;
    uint8 ready;
    uint8 camera_path;
} HD_HISTORY;

typedef struct
{
    HD_HISTORY camera;
    MATRIX screen;
    VECTORF previous, current;
    float previous_projection, projection;
    float previous_offsets[2][2], offsets[2][2];
    float previous_opacity, opacity;
    uint64 tick, epoch, fade_tick;
    uint8 ready;
} HD_CURSOR;

typedef struct
{
    float previous[2], current[2];
    float presented[2];
    uint32 tick;
    uint8 span, ready, presented_ready;
} HD_LETTERBOX;

typedef struct
{
    MATRIX screen;
    PSX_RECT area;
    HD_LETTERBOX letterbox;
    uint32 letterbox_tick;
    CVECTOR clear;
    CVECTOR background;
    CVECTOR ambient;
    float previous_projection;
    float projection;
    float center[2];
    uint64 tick;
    uint64 epoch;
    uint16 flags;
    uint8 active;
    uint8 ready;
} HD_VIEW;

typedef struct
{
    uint64 cursor;
    uint64 sampled;
    uint32 fields;
    uint32 budget;
    uint32 generation;
    uint8 valid;
    float phase;
} HD_CLOCK;

void hd_clock_reset(HD_CLOCK *clock, uint32 fields);
uint32 hd_clock_begin(HD_CLOCK *clock, uint32 fields);
void hd_clock_commit(HD_CLOCK *clock);
float hd_clock_phase(const HD_CLOCK *clock);

void hd_history_push(HD_HISTORY *history, const MATRIX *matrix, uint64 tick, uint64 epoch);
void hd_letterbox(struct VIEW *view, const PSX_RECT *previous, uint8 span);
void hd_camera_history(HD_HISTORY *history, const struct VIEW *view, uint64 tick, uint64 epoch);
void hd_history_matrix(const HD_HISTORY *history, float phase, MATRIXF *matrix);
void hd_camera_matrix(const HD_HISTORY *history, const MATRIX *screen, float phase, MATRIXF *matrix);
void hd_reset(void);
void hd_scene_release(void);
void hd_free(void);
void hd_preview(float phase);
void hd_loading(void);
uint8 hd_begin(uint32 steps);
void hd_models_begin(void);
void hd_model(const struct VIEW *view, const struct ANIMATION *anim, const struct ANIMATION_RESOURCE *source, sint32 mode);
const struct ANIMATION_RESOURCE *hd_model_source(const struct ANIMATION *anim, const struct ANIMATION_RESOURCE *source);
void hd_model_skip(void);
uint8 hd_native(void);
sint32 hd_admit(const struct VIEW *view, const struct ANIMATION *anim, const struct ANIMATION_RESOURCE *source, sint32 limit);
void hd_extra(uint8 flags);
void hd_hmds(const struct VIEW *view, const struct LIST_NODE *node, GsNativeOT *ordering, const struct ANIMATION *reference, const struct ANIMATION *const *original, uint32 original_count);
void hd_mesh(const struct VIEW *view, GsNativeOT *ordering, sint32 origin);
void hd_terrain(GsNativeOT *ordering, sint32 origin, uint32 sector, uint32 face, uint8 count, uint32 depth);
void hd_emd_target(GsNativeOT *ordering, sint32 origin);
void hd_emd_extra(const struct VIEW *view, const struct ANIMATION *anim, GsNativeOT *ordering, sint32 origin, uint32 mode);
uint8 hd_terrain_extra(GsNativeOT *ordering, sint32 origin, uint32 sector, uint32 face, uint32 flags);
uint8 hd_sector_extra(uint32 sector, uint32 mode, GsNativeOT *ordering, sint32 origin, uint32 fog, uint32 visibility, uint32 limit);
void hd_anchor(uint32 *tag, GsNativeOT *ordering, uint32 depth);
void hd_sprite(const struct VIEW *view, const GsSPRITE *sprite, GsNativeOT *ordering, uint32 depth);
void hd_fog(const SVECTOR *vertices, const uint32 *colors, const uint32 *indices, uint32 vertex_count, uint32 polygon_count, uint32 *head);
void hd_infrared_reset(void);
void hd_infrared_begin(const struct VIEW *view, uint32 index);
void hd_infrared_trails(uint32 next, const uint32 colors[3]);
void hd_packet(const uint32 *tag, uint32 face);
void hd_emd_packet(const uint32 *tag, uint32 sector, uint32 face, uint8 count);
void hd_packet_split(const uint32 *parent, uint32 *const *children, uint32 count, uint8 two);
void hd_effect_packet(const struct VIEW *view, const void *visual, const uint32 *tag);
void hd_quad_packet(const struct VIEW *view, const HD_EFFECT_HISTORY *history, const POLY_FT4 *material, const uint32 *tag);
void hd_order_begin(void);
void hd_order_end(void);
void hd_ui_span(const struct VIEW *view, const uint32 *first, const uint32 *end, sint8 anchor);
void hd_frame_span(const uint32 *first, const uint32 *end);
void hd_cursor_capture(HD_CURSOR *history, const struct VIEW *view, const VECTORF *world, const float offsets[2][2], uint8 visible);
void hd_cursor_hide(HD_CURSOR *history);
void hd_cursor_packet(const struct VIEW *view, const HD_CURSOR *history, const LINE_F2 *line, const uint32 *tag);
void hd_fog_reset(void);
void hd_fog_begin(const struct VIEW *view, const MATRIX *matrix, uint32 count, uint8 effect);
void hd_fog_quad(uint32 index, const SVECTOR points[4], const uint32 colors[4], const uint32 *tag);
void hd_light(uint32 part);
void hd_light_color(const HD_LIGHT *light, const SVECTOR *normal, float color[3]);
void hd_damage(uint32 normal_offset);
void hd_sector_colors(uint32 sector, const struct EMD_PROJECTED_VERTEX *vertices, uint32 count, uint32 fog, uint8 semi);
void hd_capture(uint32 generation);
void hd_frame_reset(FRAME *frame);
void hd_frame_matrix(const FRAME *frame, MATRIXF *matrix);
void hd_animation_reset(const struct ANIMATION *anim);
sint32 hd_gmd_triangle(const struct ANIMATION_RESOURCE *res, uint32 idx, HD_TRIANGLE *triangle);
sint32 hd_hmd_triangle(const struct ANIMATION_RESOURCE *res, uint32 idx, HD_TRIANGLE *triangle);
sint32 hd_emd_triangle(const struct ANIMATION_RESOURCE *res, uint32 sector, uint32 idx, uint32 half, HD_TRIANGLE *triangle);

#endif
