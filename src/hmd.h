#ifndef HMD_H
#define HMD_H

#include "graphics.h"
#include "common.h"

#include "xport.h"
#include "animation.h"

typedef struct
{
    uint32 tag;
    sint32 part_count;
    uint32 polygon_words;
    uint8 reserved0[8];
    uint32 bounds_offset;
    uint32 reserved1;
    char name[8];
} HMD_HEADER;

typedef struct
{
    uint32 bytes;
    uint32 polygon_count;
    uint32 vertex_triplets;
    uint32 normal_triplets;
    sint16 basis_columns[9];
    sint16 translation[3];
    uint8 reserved0[12];
    uint16 vertex_count;
    uint16 vertex_count_hi;
    sint16 parent;
    uint8 reserved1[6];
} HMD_PART_FILE;

typedef struct
{
    uint32 uv0_clut, uv1_tpage;
    uint32 uv2_vertex0, vertices12;
} HMD_POLYGON_FILE;

_Static_assert(sizeof(HMD_HEADER) == 36, "HMD header extent");
_Static_assert(offsetof(HMD_HEADER, part_count) == 4 && offsetof(HMD_HEADER, polygon_words) == 8 && offsetof(HMD_HEADER, bounds_offset) == 20 && offsetof(HMD_HEADER, name) == 28, "HMD header fields");
_Static_assert(sizeof(HMD_PART_FILE) == 64, "HMD part header extent");
_Static_assert(offsetof(HMD_PART_FILE, vertex_triplets) == 8 && offsetof(HMD_PART_FILE, normal_triplets) == 12 && offsetof(HMD_PART_FILE, basis_columns) == 16 && offsetof(HMD_PART_FILE, translation) == 34, "HMD part geometry fields");
_Static_assert(offsetof(HMD_PART_FILE, vertex_count) == 52 && offsetof(HMD_PART_FILE, parent) == 56 && offsetof(HMD_PART_FILE, reserved1) == 58, "HMD part hierarchy fields");
_Static_assert(sizeof(HMD_POLYGON_FILE) == 16, "HMD polygon extent");
_Static_assert(offsetof(HMD_POLYGON_FILE, uv0_clut) == 0 && offsetof(HMD_POLYGON_FILE, uv1_tpage) == 4 && offsetof(HMD_POLYGON_FILE, uv2_vertex0) == 8 && offsetof(HMD_POLYGON_FILE, vertices12) == 12, "HMD polygon fields");

#include "render.h"

typedef struct
{
    const HMD_PART_FILE *header;
    const SVECTOR *vertices;
    const SVECTOR *normals;
    uint32 normal_file_offset;
} HMD_PART_VIEW;

HMD_PART_VIEW hmd_part_view(const ANIMATION_RESOURCE *model, uint32 part_idx, uint8 with_normals);

typedef struct
{
    uint32 *limit;
    uint32 tint;
    uint8 exhausted;
    uint8 infrared;
} HMD_SUBMISSION;

extern HMD_SUBMISSION hmd_submission;

typedef struct
{
    ANIMATION *target;
    const ANIMATION_RESOURCE *infrared_model;
} HMD_SELECTION;

extern HMD_SELECTION hmd_selection;

uint32 hmd_projection_allocate(sint32 triplets);
void hmd_projection_release(void);

void hmd_select(ANIMATION *anim);

void EGSDisplayRegisterInfraredModel(const ANIMATION_RESOURCE *res);

void SortGs(VIEW *view, LIST_NODE *node, sint32 index);

void SortHMDs(VIEW *view, LIST_NODE *node, sint32 ot_idx);

void hmd_damage_reset(void);
FRAME **InitGabeDamage(void);
const ANIMATION_BINDING *egsDisplaySetupDamage(const ANIMATION_RESOURCE *model, const ANIMATION *anim);
const ANIMATION_BINDING *hmd_damage_selection(void);

sint32 EGSDisplayRegisterHMDDamage(ANIMATION *anim, sint32 part_idx, VEC4 *dir_pos, const VEC3 *point, VEC3 *pos_ret, uint8 near_point);

#endif
