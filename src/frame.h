#ifndef FRAME_H
#define FRAME_H

#include "common.h"
#include "psx.h"
#include "hd.h"

typedef struct FRAME FRAME;

typedef struct
{
    MATRIX local;
    FRAME *parent;
    FRAME *next_sibling;
    FRAME *first_child;
    uint32 dirty;
    // procedural pose constraint for render interpolation
    uint8 driven;
    uint32 revision;
} FRAME_NODE;

struct FRAME
{
    MATRIX world;
    FRAME_NODE *node;
    HD_HISTORY render;
};

extern FRAME world_origin_frame;

void frame_publish_local_pose(FRAME *frame, const MATRIX *matrix);

sint32 frame_update_hierarchy(FRAME *target);
sint32 frame_link_parent(FRAME *frame, FRAME *parent);

sint32 frame_create(FRAME **frame_ret);
sint32 frame_create_with_node(FRAME **frame_ret, FRAME *parent);

sint32 frame_add_node(FRAME *frame, FRAME *parent);

sint32 frame_update_node(FRAME *frame);

sint32 frame_get_matrix(const MATRIX *src, const MATRIX *dst, MATRIX *matrix_ret);

sint32 frame_rotate_local_yxz(FRAME *frame, const VEC3 *angles);

sint32 frame_set_rotation_parent_yxz(FRAME *frame, const VEC3 *angles);
sint32 frame_set_rotation_yxz(FRAME *frame, const MATRIX *reference, const VEC3 *angles);

sint32 frame_set_rotation_matrix(FRAME *frame, const MATRIX *reference, MATRIX *matrix);
sint32 frame_set_rotation_coefficients(FRAME *frame, const MATRIX *reference, const sint16 rot[3][3]);

sint32 frame_set_matrix(FRAME *frame, const MATRIX *reference, MATRIX *matrix);

sint32 frame_get_orientation(const MATRIX *src, const MATRIX *dst, VEC3 *dir_ret);
sint32 frame_get_position(const MATRIX *src, const MATRIX *dst, VEC3 *pos_ret);
sint32 frame_set_position(FRAME *frame, const MATRIX *reference, const VEC3 *pos);

sint32 frame_get_local_y(const MATRIX *src, const MATRIX *dst, VEC3 *y_ret);
sint32 frame_get_local_z(const MATRIX *src, const MATRIX *dst, VEC3 *z_ret);

sint32 frame_look_at(FRAME *frame, const MATRIX *target, uint32 twist);

sint32 frame_set_orientation(FRAME *frame, const MATRIX *reference, const VEC3 *dir, uint32 twist);

sint32 frame_look_at_point(FRAME *frame, const MATRIX *reference, const VEC3 *point, uint32 twist);

sint32 frame_transform_point(const VEC3 *pos, const MATRIX *src, const MATRIX *dst, VEC3 *pos_ret);
sint32 frame_transform_vector(const VEC3 *vector, const MATRIX *src, const MATRIX *dst, VEC3 *vector_ret);

sint32 frame_export_local(FRAME *frame, MATRIX *matrix_ret);
uint32 frame_merge_local(FRAME *frame, const MATRIX *reference, MATRIX *merged);

#endif
