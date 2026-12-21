#ifndef EMD_H
#define EMD_H

#include "xport.h"
#include "animation.h"
#include "graphics.h"
#include "render.h"

typedef struct
{
    uint32 prefix;
    sint16 polygon_count;
    sint16 vertex_count;
    sint16 x0, z0, x1, z1, y0, y1;
    uint32 reserved[4];
    sint32 vertex_offset;
    uint32 reserved_end;
} EMD_GEOMETRY_FILE;

typedef struct EMD_PRIMITIVE_FILE
{
    uint32 uv0_flags, uv1_index, uv2_indices, normal_material;
} EMD_PRIMITIVE_FILE;

typedef struct
{
    ANIMATION_RESOURCE *res;
    uint32 file_offset;
    uint32 vertices_offset;
    SVECTOR *vertices;
    EMD_GEOMETRY_FILE header;
} EMD_GEOMETRY_VIEW;

typedef struct
{
    const EMD_GEOMETRY_VIEW *geometry;
    /* resource file offset */
    uint32 offset;
} EMD_VERTEX_CURSOR;

static inline uint32 emd_vertex_color(uint16 rgb, uint32 index)
{
    return index << 24 | (uint32)(rgb >> 7 & 0xF8) << 16 | (uint32)(rgb >> 2 & 0xF8) << 8 | (uint32)(rgb << 3 & 0xF8);
}

void emd_geometry_open(EMD_GEOMETRY_VIEW *view, ANIMATION_RESOURCE *res, uint32 idx);
SVECTOR *emd_geometry_vertex(const EMD_GEOMETRY_VIEW *view, sint32 idx);

typedef struct
{
    uint8 *counts;
    uint32 capacity;
} SECTOR_FACE_ACTIVITY;

void sector_face_activity_reserve(SECTOR_FACE_ACTIVITY *activity, uint32 capacity);
uint8 *sector_face_activity_slot(SECTOR_FACE_ACTIVITY *activity, uint32 sector);
void sector_face_activity_release(SECTOR_FACE_ACTIVITY *activity);
void EGSDisplayRegisterSectorFaceCollisionArray(SECTOR_FACE_ACTIVITY *activity);

enum
{
    EMD_PROJECTED_VERTEX_CAPACITY = 77
};

typedef struct EMD_PROJECTED_VERTEX
{
    uint32 sxy;
    uint32 depth_flags;
    uint32 colour;
} EMD_PROJECTED_VERTEX;

typedef struct
{
    EMD_PROJECTED_VERTEX vertices[EMD_PROJECTED_VERTEX_CAPACITY];
    sint32 object_mode;
    uint32 x_limits;
    EMD_PROJECTED_VERTEX *v3;
    uint32 fog_cfg;
    uint32 face_contributions;
    uint32 uv0_flags, uv1_index, uv2_indices;
    uint8 *packet_limit;
    uint8 semi;
    uint8 depth_mode;
    uint8 visibility;
    uint8 sector;
    uint16 subdiv_depth;
    uint16 reference_depth;
    uint32 camera_xz;
} EMD_RENDER_STATE;

enum
{
    EMD_SUBDIVISION_CAPACITY = 95
};

typedef struct
{
    uint32 *polygon;
    uint32 mode;
    sint16 depths[4];
    RENDER_OT_TARGET ordering;
} EMD_SUBDIVISION;

typedef struct
{
    EMD_SUBDIVISION subdiv[EMD_SUBDIVISION_CAPACITY];
    uint32 count;
    sint8 depth_bias;
} EMD_SUBDIVISION_QUEUE;

extern EMD_SUBDIVISION_QUEUE emd_subdivision;
extern EMD_RENDER_STATE emd_render;

sint32 EGSDisplaySubdivideEMDPoly(const EMD_SUBDIVISION *subdiv);

sint32 SortEMDs(VIEW *view, LIST_NODE *node, sint32 ordering_index);

#endif
