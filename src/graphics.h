#ifndef GRAPHICS_H
#define GRAPHICS_H

typedef struct VIEW VIEW;

#include "common.h"
#include "frame.h"
#include "animation.h"

typedef struct VIEW VIEW;

struct VIEW
{
    FRAME *frame;
    PSX_RECT *rect;
    GsCOORDINATE2 coordinate;
    GsVIEW2 sdk_view;
    GsNativeOT ordering[2];
    uint32 *ordering_storage;
    uint32 ordering_capacity;
    DR_AREA *draw_area;
    uint8 ordering_enabled;
    LIST_NODE *scene;
    LIST_NODE *sprites;
    LIST_NODE *lines;
    LIST_NODE *primitives;
    ANIMATION *reference;
    sint32 share_mode;
    uint16 projection;
    HD_VIEW render;
    HD_LETTERBOX letterbox;
    uint16 flags;
    uint16 draw_count;
    uint16 object_count;
    uint8 layer;
    uint16 ordinal;
    uint8 ot_exponent;
    CVECTOR clear;
    CVECTOR ambient;
    GsFOGPARAM fog;
    uint8 fog_requested;
    VIEW *pool_next;
};

typedef struct
{
    VIEW *first;
    VIEW *last;
    uint16 count;
    uint16 current_index;
    VIEW *interface_view;
    VIEW *overlay_view;
} VIEW_REGISTRY;

extern VIEW_REGISTRY views;
extern const VEC4 view_interface_offset;
extern const VEC4 view_overlay_offset;
extern PSX_RECT view_interface_rect, view_overlay_rect;

VIEW *view_at(uint32 idx);
void view_reset(void);

sint32 view_set_projection(VIEW *view, sint32 angle);
sint32 EGSDisplayProjectionAngleToDistance(sint32 angle, sint32 *out);
sint32 view_create(const MATRIX *reference, const VEC3 *offset, uint16 projection, PSX_RECT *rect, uint8 layer, uint8 exponent, uint32 reserved, VIEW **out);
sint32 view_project_point(const VEC3 *pos, VIEW *view, VEC3 *out);
void view_set_reference(ANIMATION *reference);
sint32 view_request_fog(VIEW *view);
sint32 view_set_fog_color(VIEW *view, const CVECTOR *colour);
void view_flush(VIEW *view);

sint32 EGSDisplayAddAnim(VIEW *owner, ANIMATION *anim);

sint32 EGSDisplayDeleteAnim(VIEW *owner, ANIMATION *anim);

sint32 EGSDisplayAddMovie(VIEW *view);

sint32 GSDeleteAnim(ANIMATION *anim);
sint32 GSAddAnim(ANIMATION *anim);

#include "texture.h"

#include "psx.h"

void graphics_bind(void);
void graphics_idle(void);
void graphics_draw(uint32 *ot);

void graphics_initialize(uint16 width, uint16 height, uint16 flags, uint16 dither, uint16 rgb24);

void graphics_swap_buffers(void);
void graphics_stop(void);
uint32 graphics_break_draw(void);

uint32 EGSDisplayStopLevel(void);

sint32 EGSDisplayDeleteMovie(VIEW *view);
void EGSDisplaySetGTEAmbient(sint32 r, sint32 g, sint32 b);
sint32 EGSDisplayTextOverMovies(uint8 enabled);
uint32 EGSDisplayNoSort(void);

uint32 EGSDisplayOnScreen(sint32 max_depth, sint32 max_x);

sint32 EGSDisplayFlush(void);
uint32 EGSDisplayEMDOnScreen(sint32 max_depth, sint32 max_x);

sint32 graphics_sync(sint32 mode);
sint32 graphics_upload(PSX_RECT *rect, RESOURCE_SPAN pix);

#include "xport.h"

typedef struct
{
    sint16 x, y;
} DISPLAY_CALIBRATION;

extern DISPLAY_CALIBRATION display_calibration;

typedef struct
{
    uint16 width, height;
    uint32 colour_mode;
} DISPLAY_CONFIGURATION;

extern DISPLAY_CONFIGURATION display_configuration;

uint32 EGSDeviceGraphicsInit(uint32 width, uint32 height, uint32 mode);

sint32 EGSDeviceGraphicsSetColorMode(uint32 mode);
sint32 EGSDeviceCounterGetSystemTick(uint32 *mode_ret);
sint32 EGSDeviceGraphicsSetResolution(sint32 width, sint32 height);
uint32 EGSDeviceGraphicsGetResolution(uint16 *width_ret, uint16 *height_ret);

typedef sint32 (*SCREEN_FADE_CALLBACK)(void);

typedef struct
{
    uint32 brightness_colour;
    sint16 step;
    sint16 opacity;
    SCREEN_FADE_CALLBACK callback;
    uint8 packet_init;
    TILE tile[2];
    DR_MODE draw_mode[2];
} SCREEN_FADE;

extern SCREEN_FADE screen_fade;

uint32 EGSDisplayFadeFull(void);
uint32 EGSDisplayFadeOff(void);
sint32 EGSDisplayFade(uint32 dir, uint32 rate, SCREEN_FADE_CALLBACK callback);
uint32 EGSDisplaySortFade(uint32 *head, sint16 frame, const sint32 *scene_tick);

typedef struct LETTERBOX_COMPLETION
{
    void (*invoke)(void);
} LETTERBOX_COMPLETION;

intptr GameSysSetLetterBoxMode(sint32 mode);

sint32 letterbox_restore(void);

void EGSDisplayTransformWorldToScreen(const VEC3 *pos, VEC3 *scr_ret);

#endif
