#include "hd.h"
#include "texture.h"
#include "game.h"
#include "debug.h"
#include "graphics.h"
#include "hmd.h"
#include "emd.h"
#include "lighting.h"
#include "particle.h"
#include "movie.h"
#include "vid.h"
#include "vid_psx_sampling.h"
#include "vid_shadow.h"
#include "actor.h"
#include "psx_gpu.h"
#include "camera.h"

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

#if defined(_MSC_VER) && defined(_M_IX86) && !defined(_DEBUG)
    #pragma function(fmod)
#endif

enum
{
    HD_STEP_BUDGET = 4,
    HD_STALL_STEPS = 8
};

void hd_clock_reset(HD_CLOCK *clock, uint32 fields)
{
    if (!clock || !fields)
    {
        abort();
    }
    clock->phase = xport_frame_fract(&clock->cursor);
    clock->sampled = clock->cursor;
    clock->fields = fields;
    clock->budget = 0;
    ++clock->generation;
    clock->valid = 1;
}

uint32 hd_clock_begin(HD_CLOCK *clock, uint32 fields)
{
    uint64 now;
    float phase = xport_frame_fract(&now);
    if (!clock || !fields)
    {
        abort();
    }
    if (!clock->valid || fields != clock->fields || now < clock->sampled || now - clock->cursor > (uint64)fields * HD_STALL_STEPS)
    {
        hd_clock_reset(clock, fields);
        return 0;
    }
    clock->sampled = now;
    clock->phase = phase;
    uint64 due = (now - clock->cursor) / fields;
    clock->budget = due < HD_STEP_BUDGET ? (uint32)due : HD_STEP_BUDGET;
    return clock->budget;
}

void hd_clock_commit(HD_CLOCK *clock)
{
    if (!clock || !clock->valid || !clock->budget)
    {
        abort();
    }
    clock->cursor += clock->fields;
    --clock->budget;
}

float hd_clock_phase(const HD_CLOCK *clock)
{
    uint64 now = xport_frame();
    if (!clock || !clock->valid || !clock->fields || now < clock->sampled || clock->sampled < clock->cursor)
    {
        return 0.0f;
    }
    uint64 remainder = clock->sampled - clock->cursor;
    if (remainder >= clock->fields)
    {
        return 1.0f;
    }
    return ((float)remainder + clock->phase) / (float)clock->fields;
}

static void hd_pose_float(const MATRIXF *source, HD_POSE *pose)
{
    MATRIXF rotation;
    VECTORF x = {source->m[0][0], source->m[1][0], source->m[2][0]};
    VECTORF y = {source->m[0][1], source->m[1][1], source->m[2][1]};
    VECTORF z;
    IdentityMatrixf(&rotation);
    if (NormalizeVectorf(&x, &x) > 0.000001f)
    {
        OuterProductf(&x, &y, &z);
        if (NormalizeVectorf(&z, &z) > 0.000001f)
        {
            OuterProductf(&z, &x, &y);
            NormalizeVectorf(&y, &y);
            const float right[3] = {x.vx, x.vy, x.vz};
            const float up[3] = {y.vx, y.vy, y.vz};
            const float forward[3] = {z.vx, z.vy, z.vz};
            for (uint32 row = 0; row < 3; ++row)
            {
                rotation.m[row][0] = right[row];
                rotation.m[row][1] = up[row];
                rotation.m[row][2] = forward[row];
            }
        }
    }
    MatrixQuatf(&rotation, &pose->rotation);
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 column = 0; column < 3; ++column)
        {
            float value = 0.0f;
            for (uint32 k = 0; k < 3; ++k)
            {
                value += rotation.m[k][row] * source->m[k][column];
            }
            pose->stretch.m[row][column] = value;
        }
        pose->stretch.t[row] = (float)source->t[row];
    }
}

static void hd_matrix_float(const MATRIX *source, MATRIXF *matrix)
{
    for (uint32 row = 0; row < 3; ++row)
    {
        matrix->t[row] = (float)source->t[row];
        for (uint32 column = 0; column < 3; ++column)
        {
            matrix->m[row][column] = source->m[row][column] / 4096.0f;
        }
    }
}

static void hd_pose_build(const MATRIX *source, HD_POSE *pose)
{
    MATRIXF matrix;
    hd_matrix_float(source, &matrix);
    hd_pose_float(&matrix, pose);
}

static uint8 hd_frame_read(const FRAME *frame, MATRIXF *matrix)
{
    const FRAME_NODE *node = frame->node;
    if (!node)
    {
        hd_matrix_float(&frame->world, matrix);
        return 0;
    }
    MATRIXF parent, local;
    uint8 dirty = node->dirty != 0;
    if (node->parent)
    {
        dirty |= hd_frame_read(node->parent, &parent);
        if (dirty)
        {
            hd_matrix_float(&node->local, &local);
            CompMatrixf(&parent, &local, matrix);
        }
        else
        {
            hd_matrix_float(&frame->world, matrix);
        }
    }
    else
    {
        hd_matrix_float(dirty || !node->first_child ? &node->local : &frame->world, matrix);
    }
    return dirty;
}

void hd_frame_matrix(const FRAME *frame, MATRIXF *matrix)
{
    if (!frame || !matrix)
    {
        abort();
    }
    const FRAME *slow = frame, *fast = frame;
    while (fast && fast->node && fast->node->parent)
    {
        slow = slow && slow->node ? slow->node->parent : NULL;
        fast = fast->node->parent;
        fast = fast && fast->node ? fast->node->parent : NULL;
        if (fast && slow == fast)
        {
            abort();
        }
    }
    hd_frame_read(frame, matrix);
}

static void hd_history_store(HD_HISTORY *history, const HD_POSE *pose, uint64 tick, uint64 epoch)
{
    if (!history->ready || history->epoch != epoch || tick != history->tick && tick - history->tick != 1)
    {
        history->previous = *pose;
        history->previous_velocity = history->velocity = (VECTORF){0};
    }
    else if (tick != history->tick)
    {
        history->previous = history->current;
        history->previous_velocity = history->velocity;
        history->velocity = (VECTORF){pose->stretch.t[0] - history->current.stretch.t[0], pose->stretch.t[1] - history->current.stretch.t[1], pose->stretch.t[2] - history->current.stretch.t[2]};
    }
    history->current = *pose;
    history->tick = tick;
    history->epoch = epoch;
    history->ready = 1;
}

void hd_history_push(HD_HISTORY *history, const MATRIX *matrix, uint64 tick, uint64 epoch)
{
    HD_POSE pose;
    hd_pose_build(matrix, &pose);
    hd_history_store(history, &pose, tick, epoch);
}

void hd_camera_history(HD_HISTORY *history, const VIEW *view, uint64 tick, uint64 epoch)
{
    MATRIXF matrix;
    HD_POSE pose;
    VECTORF velocity;
    uint8 advanced = history->tick != tick;
    uint8 ready = history->ready && history->epoch == epoch && (tick == history->tick || tick == history->tick + 1);
    uint8 path = camera_render_pose(view->frame, &matrix, &velocity);
    if (path)
    {
        hd_pose_float(&matrix, &pose);
        hd_history_store(history, &pose, tick, epoch);
        history->camera_path = path == 2;
        if (history->camera_path)
        {
            if (!ready)
            {
                history->velocity = (VECTORF){0};
            }
            else if (advanced)
            {
                history->velocity = velocity;
            }
        }
    }
    else
    {
        hd_history_push(history, &view->frame->world, tick, epoch);
        history->camera_path = 0;
    }
}

void hd_history_matrix(const HD_HISTORY *history, float phase, MATRIXF *matrix)
{
    if (!history || !history->ready || !matrix)
    {
        abort();
    }
    if (!(phase >= 0.0f))
    {
        phase = 0.0f;
    }
    if (phase > 1.0f)
    {
        phase = 1.0f;
    }
    const HD_POSE *a = &history->previous, *b = &history->current;
    QUATF rotation;
    MATRIXF basis;
    SlerpQuatf(&a->rotation, &b->rotation, phase, &rotation);
    QuatMatrixf(&rotation, &basis);
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 column = 0; column < 3; ++column)
        {
            float value = 0.0f;
            for (uint32 k = 0; k < 3; ++k)
            {
                float stretch = a->stretch.m[k][column] + (b->stretch.m[k][column] - a->stretch.m[k][column]) * phase;
                value += basis.m[row][k] * stretch;
            }
            matrix->m[row][column] = value;
        }
        matrix->t[row] = a->stretch.t[row] + (b->stretch.t[row] - a->stretch.t[row]) * phase;
    }
}

void hd_camera_matrix(const HD_HISTORY *history, const MATRIX *screen, float phase, MATRIXF *matrix)
{
    MATRIXF world, inverse, display;
    hd_history_matrix(history, phase, &world);
    phase = fminf(1.0f, fmaxf(0.0f, phase));
    const float previous_velocity[3] = {history->previous_velocity.vx, history->previous_velocity.vy, history->previous_velocity.vz};
    const float velocity[3] = {history->velocity.vx, history->velocity.vy, history->velocity.vz};
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        float a = history->previous.stretch.t[axis], b = history->current.stretch.t[axis];
        float delta = b - a, va = previous_velocity[axis], vb = velocity[axis];
        if (delta == 0.0f)
        {
            world.t[axis] = a;
            continue;
        }
        va = fminf(3.0f, fmaxf(0.0f, va / delta)) * delta;
        vb = fminf(3.0f, fmaxf(0.0f, vb / delta)) * delta;
        float t2 = phase * phase, t3 = t2 * phase;
        world.t[axis] = (2.0f * t3 - 3.0f * t2 + 1.0f) * a + (t3 - 2.0f * t2 + phase) * va + (-2.0f * t3 + 3.0f * t2) * b + (t3 - t2) * vb;
    }
    for (uint32 row = 0; row < 3; ++row)
    {
        inverse.t[row] = 0.0f;
        display.t[row] = (float)screen->t[row];
        for (uint32 column = 0; column < 3; ++column)
        {
            inverse.m[row][column] = world.m[column][row];
            inverse.t[row] -= inverse.m[row][column] * world.t[column];
            display.m[row][column] = (float)screen->m[row][column] / 4096.0f;
        }
    }
    CompMatrixf(&display, &inverse, matrix);
}

static uint64 snapshot_tick;
static uint64 snapshot_epoch = 1;
static uint32 snapshot_generation;
static MOVIE_BACKGROUND movie_snapshot;

void hd_reset(void)
{
    snapshot_tick = 0;
    ++snapshot_epoch;
}

static float hd_letterbox_sample(const HD_LETTERBOX *box, uint32 tick, float phase, uint32 edge)
{
    uint32 age = tick - box->tick;
    float alpha = box->span ? fminf(1.0f, (age + fminf(1.0f, fmaxf(0.0f, phase))) / box->span) : 1.0f;
    return box->previous[edge] + (box->current[edge] - box->previous[edge]) * alpha;
}

void hd_letterbox(VIEW *view, const PSX_RECT *previous, uint8 span)
{
    HD_LETTERBOX *box = &view->letterbox;
    float base = view->rect->y >= (sint16)display_configuration.height ? (float)display_configuration.height : 0.0f;
    const float from[2] = {previous->y - base, previous->y + previous->h - base};
    const float to[2] = {view->rect->y - base, view->rect->y + view->rect->h - base};
    for (uint32 edge = 0; edge < 2; ++edge)
    {
        float value = box->ready ? hd_letterbox_sample(box, scene_update_clock, 0, edge) : from[edge];
        if (span && box->presented_ready && (to[edge] - from[edge]) * (box->current[edge] - box->previous[edge]) < 0.0f)
        {
            value = box->presented[edge];
        }
        box->previous[edge] = span ? value : to[edge];
        box->current[edge] = to[edge];
    }
    box->tick = scene_update_clock;
    box->span = span;
    box->ready = 1;
    if (!span)
    {
        box->presented_ready = 0;
    }
}

void hd_frame_reset(FRAME *frame)
{
    if (frame)
    {
        frame->render = (HD_HISTORY){0};
    }
}

void hd_animation_reset(const ANIMATION *anim)
{
    if (!anim)
    {
        return;
    }
    hd_frame_reset(anim->frame);
    ANIMATION_MASTER *master = anim->master;
    if (master && master->flags & 0x400000 && master->res && master->res->kind == ANIMATION_RESOURCE_HMD && anim->parts)
    {
        for (sint32 part = 0; part < master->res->part_count; ++part)
        {
            hd_frame_reset(anim->parts[part]);
        }
    }
}

static void hd_frame_capture(FRAME *frame)
{
    if (frame)
    {
        hd_history_push(&frame->render, &frame->world, snapshot_tick, snapshot_epoch);
    }
}

void hd_capture(uint32 generation)
{
    if (snapshot_generation != generation)
    {
        hd_reset();
        snapshot_generation = generation;
    }
    movie_background(&movie_snapshot);
    ++snapshot_tick;
    hd_frame_capture(&world_origin_frame);
    for (VIEW *view = views.first; view; view = view->pool_next)
    {
        if (!view->rect)
        {
            view->render = (HD_VIEW){0};
            continue;
        }
        if (view->frame)
        {
            hd_camera_history(&view->frame->render, view, snapshot_tick, snapshot_epoch);
        }
        HD_VIEW *render = &view->render;
        if (!render->ready || render->epoch != snapshot_epoch || render->tick + 1 != snapshot_tick)
        {
            render->previous_projection = (float)view->projection;
        }
        else
        {
            render->previous_projection = render->projection;
        }
        render->projection = (float)view->projection;
        render->center[0] = (float)gs_projection_center()[0];
        render->center[1] = (float)gs_projection_center()[1];
        render->screen = view->sdk_view.view;
        render->area = *view->rect;
        render->letterbox = view->letterbox;
        render->letterbox_tick = scene_update_clock;
        if (movie_snapshot.canvas.w > 0 && view == view_at(1) && (view->flags & 4))
        {
            render->area = movie_snapshot.canvas;
            render->letterbox.ready = 0;
        }
        if (render->area.y >= (sint16)display_configuration.height)
        {
            render->area.y -= (sint16)display_configuration.height;
        }
        render->clear = view->clear;
        render->background = view->clear;
        if ((view->flags & 16) && infrared.colour == infrared_filter_colour)
        {
            render->background = (CVECTOR){(uint8)infrared.colour, (uint8)(infrared.colour >> 8), (uint8)(infrared.colour >> 16), 0};
        }
        render->ambient = view->ambient;
        render->flags = view->flags;
        render->active = view_at(0)->flags & 2 ? view == view_at(1) && (view->flags & 4) : view->ordering_enabled && (view->flags & 1);
        render->active &= render_frame.scene_tick >= 8;
        render->tick = snapshot_tick;
        render->epoch = snapshot_epoch;
        render->ready = 1;
    }
}

static SVECTOR hd_gmd_vertex(const ANIMATION_RESOURCE *res, uint32 offset, uint32 packed)
{
    SVECTOR result = {0};
    if (packed)
    {
        uint32 word;
        animation_res_file_read(res, offset, &word, sizeof(word));
        result.vx = (sint16)((sint32)((word & 1023) ^ 512) - 512);
        result.vy = (sint16)((sint32)((word >> 10 & 1023) ^ 512) - 512);
        result.vz = (sint16)((sint32)((word >> 20) ^ 2048) - 2048);
    }
    else
    {
        animation_res_file_read(res, offset, &result, sizeof(result));
    }
    return result;
}

sint32 hd_gmd_triangle(const ANIMATION_RESOURCE *res, uint32 idx, HD_TRIANGLE *triangle)
{
    if (!res || res->kind != ANIMATION_RESOURCE_GMD || !triangle)
    {
        abort();
    }
    const GMD_FILE_HEADER *header = (const GMD_FILE_HEADER *)animation_res_file_span(res, 0, sizeof(*header), 4).data;
    if (idx >= header->polygon_count)
    {
        return 0;
    }
    const GMD_FILE_POLYGON *first = (const GMD_FILE_POLYGON *)animation_res_file_span(res, sizeof(*header), sizeof(*first), 4).data;
    const GMD_FILE_POLYGON *polygon = (const GMD_FILE_POLYGON *)animation_res_file_span(res, sizeof(*header) + idx * sizeof(*polygon), sizeof(*polygon), 4).data;
    uint32 packed = first->vertices_flags >> 31;
    uint32 shift = packed ? 2 : 3;
    *triangle = (HD_TRIANGLE){0};
    triangle->kind = (uint8)(polygon->vertices_flags >> 24 & 127);
    triangle->shaded = triangle->kind != 0;
    triangle->face = idx;
    triangle->image_origin = res->image_origin;
    triangle->image_size = res->image_size;
    triangle->semi = (uint8)(polygon->uv0_texture >> 31);
    uint32 texture = polygon->uv0_texture;
    if (!triangle->kind)
    {
        texture = texture & 0xFF9FFFFF | 0x00200000;
    }
    triangle->clut = (uint16)(((texture >> 24 & 127) + 480) << 6 | 0x30);
    triangle->page = (uint16)(texture >> 16 & 255);
    if ((triangle->page & 15) < 6)
    {
        triangle->page += 6;
    }
    triangle->uv[0] = (uint16)texture;
    triangle->uv[1] = (uint16)polygon->uv1_uv2;
    triangle->uv[2] = (uint16)(polygon->uv1_uv2 >> 16);
    for (uint32 vertex = 0; vertex < 3; ++vertex)
    {
        uint32 offset = header->positions_offset + ((polygon->vertices_flags >> (8 * vertex) & 255) << shift);
        triangle->source_indices[vertex] = idx * 3 + vertex;
        triangle->positions[vertex] = hd_gmd_vertex(res, offset, packed);
        if (triangle->kind)
        {
            uint32 word;
            offset = header->normals_offset + ((polygon->normal_indices >> (8 * vertex) & 255) << shift);
            animation_res_file_read(res, offset, &word, sizeof(word));
            triangle->normals[vertex].vx = (sint16)((sint8)(word & 255) * 64);
            triangle->normals[vertex].vy = (sint16)((sint8)(word >> 8 & 255) * 64);
            triangle->normals[vertex].vz = (sint16)((sint32)(word << 8) >> 18);
        }
    }
    return 1;
}

static SVECTOR hd_hmd_source(const ANIMATION_RESOURCE *res, uint32 idx, uint8 normal, uint16 *bone, uint32 *reference)
{
    uint64 base = 0;
    const SVECTOR *selected = NULL;
    for (sint32 part_idx = 0; part_idx < res->part_count; ++part_idx)
    {
        HMD_PART_VIEW part = hmd_part_view(res, (uint32)part_idx, normal);
        uint32 count = 3 * (normal ? part.header->normal_triplets : part.header->vertex_triplets);
        if (idx >= base && idx - base < count)
        {
            if (part_idx > 65535)
            {
                abort();
            }
            selected = (normal ? part.normals : part.vertices) + (uint32)(idx - base);
            *bone = (uint16)part_idx;
            if (reference)
            {
                *reference = part.normal_file_offset + (uint32)(idx - base) * sizeof(SVECTOR);
            }
        }
        base += part.header->vertex_count;
        if (base > idx)
        {
            break;
        }
    }
    if (!selected)
    {
        abort();
    }
    return *selected;
}

sint32 hd_hmd_triangle(const ANIMATION_RESOURCE *res, uint32 idx, HD_TRIANGLE *triangle)
{
    if (!res || res->kind != ANIMATION_RESOURCE_HMD || res->part_count <= 0 || !triangle)
    {
        abort();
    }
    const HMD_HEADER *header = (const HMD_HEADER *)animation_res_file_span(res, 0, sizeof(*header), 4).data;
    HMD_PART_VIEW last = hmd_part_view(res, (uint32)res->part_count - 1, 0);
    if (idx >= last.header->polygon_count)
    {
        return 0;
    }
    if (!last.header->polygon_count || last.header->polygon_count > header->polygon_words / 4)
    {
        abort();
    }
    const HMD_POLYGON_FILE *polygon = (const HMD_POLYGON_FILE *)animation_res_file_span(res, sizeof(*header) + idx * sizeof(*polygon), sizeof(*polygon), 4).data;
    uint32 format = header->tag & 1;
    uint32 stride = format ? 8 : 12;
    uint32 offsets[3] = {polygon->uv2_vertex0 >> 16, polygon->vertices12 & 65535, polygon->vertices12 >> 16};
    *triangle = (HD_TRIANGLE){0};
    triangle->kind = (uint8)format;
    triangle->shaded = !format;
    triangle->face = idx;
    triangle->clut = (uint16)(polygon->uv0_clut >> 16);
    triangle->page = (uint16)(polygon->uv1_tpage >> 16);
    triangle->uv[0] = (uint16)polygon->uv0_clut;
    triangle->uv[1] = (uint16)polygon->uv1_tpage;
    triangle->uv[2] = (uint16)polygon->uv2_vertex0;
    for (uint32 vertex = 0; vertex < 3; ++vertex)
    {
        if (offsets[vertex] % stride)
        {
            abort();
        }
        uint32 index = offsets[vertex] / stride;
        triangle->positions[vertex] = hd_hmd_source(res, index, 0, &triangle->part[vertex], NULL);
        if (!format)
        {
            triangle->normals[vertex] = hd_hmd_source(res, index, 1, &triangle->normal_part[vertex], &triangle->source_indices[vertex]);
        }
    }
    return 1;
}

sint32 hd_emd_triangle(const ANIMATION_RESOURCE *res, uint32 sector, uint32 idx, uint32 half, HD_TRIANGLE *triangle)
{
    if (!res || res->kind != ANIMATION_RESOURCE_EMD || !triangle || half > 1)
    {
        abort();
    }
    EMD_GEOMETRY_VIEW geometry;
    /* the read-only decoder keeps a mutable collision back-reference */
    emd_geometry_open(&geometry, (ANIMATION_RESOURCE *)res, sector);
    if (geometry.header.polygon_count < 0 || idx >= (uint32)geometry.header.polygon_count)
    {
        return 0;
    }
    const EMD_PRIMITIVE_FILE *face = (const EMD_PRIMITIVE_FILE *)animation_res_file_span(res, geometry.file_offset + sizeof(EMD_GEOMETRY_FILE) + idx * sizeof(*face), sizeof(*face), 4).data;
    uint32 quad = face->uv0_flags >> 31;
    if (!face->uv0_flags || (quad && !(face->uv0_flags & 0x7FFF0000)))
    {
        return 0;
    }
    if (half && !quad)
    {
        return 0;
    }
    uint32 indices[4] = {face->uv1_index >> 24, face->uv2_indices >> 16 & 255, face->uv2_indices >> 24, face->uv2_indices & 255};
    uint16 uv[4] = {(uint16)face->uv0_flags, (uint16)face->uv1_index, (uint16)face->uv2_indices, 0};
    if (quad)
    {
        uint32 u = face->uv2_indices & 0x800 ? 15 : 31;
        uint32 v = face->uv2_indices & 0x100 ? 0x1F00 : 0x3F00;
        uint32 flip = face->uv2_indices & 0x200;
        uint32 base = uv[0];
        uv[0] = (uint16)(base + (flip ? u : 0));
        uv[1] = (uint16)(base + (flip ? 0 : u));
        uv[2] = (uint16)(base + v + (flip ? u : 0));
        uv[3] = (uint16)(base + v + (flip ? 0 : u));
    }
    static const uint8 corners[2][3] = {
        {0, 1, 2},
        {1, 3, 2},
    };
    *triangle = (HD_TRIANGLE){0};
    triangle->kind = (uint8)quad;
    triangle->sector = sector;
    triangle->face = idx;
    triangle->half = (uint8)half;
    if (quad)
    {
        uint32 width = face->uv2_indices & 0x800 ? 16 : 32;
        uint32 height = face->uv2_indices & 0x100 ? 32 : 64;
        uint32 base = (uint16)face->uv0_flags;
        if ((base & 255) + width <= 256 && (base >> 8) + height <= 256)
        {
            triangle->image_origin = (uint16)base;
            triangle->image_size = (uint16)((width - 1) | (height - 1) << 8);
        }
    }
    triangle->clut = (uint16)(face->uv0_flags >> 16 & 0x7C0 | 0x7830);
    triangle->page = (uint16)(face->uv1_index >> 16 & 255);
    uint32 normal = face->normal_material;
    for (uint32 vertex = 0; vertex < 3; ++vertex)
    {
        uint32 corner = corners[half][vertex];
        if (indices[corner] % 3)
        {
            abort();
        }
        triangle->positions[vertex] = *emd_geometry_vertex(&geometry, (sint32)(indices[corner] / 3));
        triangle->source_indices[vertex] = indices[corner] / 3;
        triangle->uv[vertex] = uv[corner];
        triangle->normals[vertex].vx = (sint16)((sint8)(normal & 255) * 64);
        triangle->normals[vertex].vy = (sint16)((sint8)(normal >> 8 & 255) * 64);
        triangle->normals[vertex].vz = (sint16)((sint32)(normal << 8) >> 18 & 0xFFC0);
    }
    return 1;
}

typedef struct HD_CACHE HD_CACHE;

typedef struct HD_MESH
{
    VID_GEOMETRY *mesh;
    VID_INDEX *indices, *ordered;
    uint32 index_capacity, index_count, committed_count;
    uint32 ordered_capacity, ordered_count, ordered_committed;
    uint8 ordered_changed;
    uint8 indices_changed;
} HD_MESH;

typedef struct HD_GROUP HD_GROUP;

typedef struct
{
    HD_LIGHT previous, current;
    uint64 stamp, epoch;
    uint8 ready;
} HD_LIGHT_HISTORY;

typedef struct
{
    float start, scale, face_scale, far[3];
} HD_FOG;

typedef struct
{
    float previous[EMD_PROJECTED_VERTEX_CAPACITY][3];
    float current[EMD_PROJECTED_VERTEX_CAPACITY][3];
    HD_FOG previous_fog, fog;
    uint64 stamp, epoch;
    uint32 count;
    uint8 ready, semi;
} HD_SECTOR;

struct HD_CACHE
{
    const ANIMATION_RESOURCE *source;
    uint64 version, stamp;
    HD_TRIANGLE *triangles;
    uint32 count;
    uint32 capacity;
    HD_MESH gpu;
    HD_CACHE *next;
};

static HD_CACHE *geometry_cache;
static HD_CACHE *hd_geometry(const ANIMATION_RESOURCE *source);

struct HD_GROUP
{
    const ANIMATION *animation;
    const FRAME *root;
    HD_CACHE *cache;
    uint32 occurrence, id, first;
    HD_GROUP *next;
};

static HD_MESH world_mesh;
static HD_GROUP *world_groups;
static uint32 world_count, world_vertices, world_capacity, world_uploaded;
uint32 hd_world_stats[3];

static HD_GROUP *hd_world_group(const ANIMATION *animation, const FRAME *root, HD_CACHE *cache, uint32 occurrence)
{
    HD_GROUP **link = &world_groups;
    while (*link)
    {
        HD_GROUP *group = *link;
        if (group->animation == animation && group->root == root && group->cache == cache && group->occurrence == occurrence)
        {
            return group;
        }
        link = &group->next;
    }
    if (world_count >= 128u * 4096u || cache->count > (0xFFFFFFFFu - world_vertices) / 3)
    {
        abort();
    }
    HD_GROUP *group = malloc(sizeof(*group));
    if (!group)
    {
        abort();
    }
    *group = (HD_GROUP){animation, root, cache, occurrence, world_count++, world_vertices, NULL};
    world_vertices += cache->count * 3;
    *link = group;
    return group;
}

static void hd_world_forget(const HD_CACHE *cache)
{
    HD_GROUP **link = &world_groups;
    uint8 changed = 0;
    while (*link)
    {
        HD_GROUP *group = *link;
        if (group->cache == cache)
        {
            *link = group->next;
            free(group);
            changed = 1;
        }
        else
        {
            link = &group->next;
        }
    }
    if (changed)
    {
        world_count = world_vertices = world_uploaded = 0;
        for (HD_GROUP *group = world_groups; group; group = group->next)
        {
            group->id = world_count++;
            group->first = world_vertices;
            world_vertices += group->cache->count * 3;
        }
        world_mesh.committed_count = 0;
    }
}

static void hd_world_release(void)
{
    while (world_groups)
    {
        HD_GROUP *next = world_groups->next;
        free(world_groups);
        world_groups = next;
    }
    vid_mesh_free(world_mesh.mesh);
    vid_index_free(world_mesh.indices);
    vid_index_free(world_mesh.ordered);
    world_mesh = (HD_MESH){0};
    world_count = world_vertices = world_capacity = world_uploaded = 0;
    memset(hd_world_stats, 0, sizeof(hd_world_stats));
}

typedef struct
{
    const ANIMATION_TRACK *track;
    const uint8 *clip;
    sint32 channel;
    uint32 blending;
} HD_TRACK;

typedef struct
{
    HD_HISTORY local;
    HD_POSE previous, start, target;
    MATRIX matrix;
    uint64 previous_tick, key_tick, end_tick;
    uint32 revision;
    sint16 parent;
    uint8 curve, driven;
} HD_JOINT;

typedef struct HD_MODEL
{
    const ANIMATION *animation;
    const ANIMATION_RESOURCE *source;
    const FRAME *root;
    struct HD_CACHE *geometry;
    HD_CACHE *device_geometry;
    HD_GROUP *group;
    uint64 version;
    HD_HISTORY *poses;
    HD_JOINT *joints;
    HD_HISTORY root_pose;
    HD_TRACK tracks[ANIMATION_TRACK_CAPACITY];
    uint32 track_count;
    uint8 articulated;
    const struct HD_MODEL *anchor;
    uint32 anchor_part;
    HD_LIGHT_HISTORY *lights;
    HD_SECTOR *sectors;
    uint32 sector_capacity;
    uint32 damage[10], damage_count;
    uint32 parts, capacity;
    uint64 stamp;
    sint32 pass;
    sint32 mode;
    uint8 style;
    uint8 flags;
    uint8 extra;
    uint8 seed;
    uint8 trail;
    uint8 caster;
} HD_MODEL;

typedef struct HD_MODELS HD_MODELS;

typedef struct
{
    HD_EFFECT_HISTORY history;
    uint16 uv[4], page, clut;
    uint8 textured, semi, raw, overlay, cull, decal;
} HD_EFFECT;

typedef struct
{
    HD_EFFECT effect;
    HD_HISTORY camera;
    HD_VIEW view;
    uint8 retiring;
} HD_IR_DRAW;

typedef struct
{
    HD_EFFECT_HISTORY history;
    float depth;
} HD_IR_SAMPLE;

typedef struct
{
    const VIEW *owner;
    HD_HISTORY camera;
    HD_VIEW view;
    HD_IR_SAMPLE *samples;
    uint32 count, capacity;
    uint64 tick, epoch;
} HD_IR_FRAME;

static HD_IR_FRAME infrared_frames[INFRARED_RING_COUNT];
static HD_IR_FRAME *active_infrared;
uint32 hd_infrared_counts[2];

typedef struct
{
    GpuDrawPrimitive primitive;
    PSX_RECT area;
    sint8 anchor;
    uint8 rectangle;
    PSX_RECT image;
} HD_UI;

typedef struct
{
    HD_CURSOR history;
    uint32 color;
    uint8 semi;
} HD_CURSOR_DRAW;

typedef struct
{
    uintptr first, end;
    HD_MODELS *owner;
    sint8 anchor;
} HD_UI_SPAN;

typedef struct
{
    uint32 model, face;
    uint8 screen;
    uint32 patch;
} HD_ORDER;

typedef struct
{
    float weights[4][4];
    uint32 sector, face;
    uint8 count;
} HD_PATCH;

typedef struct
{
    float x, y;
} HD_PARAM;

typedef struct
{
    const uint32 *tag;
    HD_MODELS *owner;
    HD_ORDER order;
    uint32 serial;
    uint32 raster_page;
} HD_PACKET;

struct HD_MODELS
{
    const VIEW *view;
    HD_MODEL *models;
    uint32 *order;
    uint32 count, used, capacity, order_capacity;
    HD_ORDER *ordered;
    uint32 ordered_count, ordered_capacity;
    HD_UI *ui;
    uint32 ui_count, ui_capacity;
    HD_EFFECT *effects;
    uint32 effect_count, effect_capacity;
    HD_PATCH *patches;
    uint32 patch_count, patch_capacity;
    HD_CURSOR_DRAW *cursors;
    uint32 cursor_count, cursor_capacity;
    HD_IR_DRAW *infrared;
    uint32 infrared_count, infrared_capacity;
    HD_MODELS *next;
};

static HD_MODELS *model_snapshots;
static uint8 collect_models;
static uint8 screen_output;
static uint8 producer_ready;
static sint32 hd_width, hd_height;
uint64 hd_admitted[3];
uint64 hd_special_hmds, hd_reference_hmds;
static uint64 model_tick;

uint8 hd_native(void)
{
    return collect_models == 2;
}

void hd_cursor_hide(HD_CURSOR *history)
{
    if (!collect_models || !history->ready)
    {
        return;
    }
    if (history->opacity == 0)
    {
        if (history->fade_tick != model_tick)
        {
            history->ready = 0;
        }
        return;
    }
    history->previous = history->current;
    history->camera.previous = history->camera.current;
    history->previous_projection = history->projection;
    memcpy(history->previous_offsets, history->offsets, sizeof(history->offsets));
    history->previous_opacity = history->opacity;
    history->opacity = 0;
    history->fade_tick = model_tick;
}

void hd_cursor_capture(HD_CURSOR *history, const VIEW *view, const VECTORF *world, const float offsets[2][2], uint8 visible)
{
    if (!collect_models)
    {
        return;
    }
    if (!view->frame || !visible)
    {
        hd_cursor_hide(history);
        return;
    }
    uint8 seed = !history->ready || !history->opacity || history->epoch != snapshot_epoch || (history->tick != model_tick && history->tick + 1 != model_tick) || !view->frame->render.ready;
    if (!seed && history->tick != model_tick)
    {
        history->previous = history->current;
        history->previous_projection = history->projection;
        memcpy(history->previous_offsets, history->offsets, sizeof(history->offsets));
    }
    history->current = *world;
    history->projection = view->projection;
    history->screen = view->sdk_view.view;
    memcpy(history->offsets, offsets, sizeof(history->offsets));
    if (seed)
    {
        history->previous = history->current;
        history->previous_projection = history->projection;
        memcpy(history->previous_offsets, history->offsets, sizeof(history->offsets));
        history->camera.ready = 0;
    }
    hd_camera_history(&history->camera, view, model_tick, snapshot_epoch);
    history->tick = model_tick;
    history->epoch = snapshot_epoch;
    history->ready = 1;
    history->previous_opacity = history->opacity = 1;
}

uint64 hd_effect_native_captures;

static uint32 hd_joint_bytes(uint32 control)
{
    return !(control & 0x80) ? 2 : (control & 0x40) ? 4 : (control & 0x20) ? 6 : 3;
}

static SVECTOR hd_joint_angles(const uint8 *p, const SVECTOR *current)
{
    uint32 c = p[0];
    sint32 x, y, z;
    if (!(c & 0x80))
    {
        x = (sint32)(c << 25) >> 27;
        y = (sint32)(c << 30 | (p[1] & 0xE0u) << 22) >> 27;
        z = (sint32)((uint32)p[1] << 27) >> 27;
    }
    else if (c & 0x40)
    {
        x = (sint32)(c << 26 | (p[1] & 0xF0u) << 18) >> 22;
        y = (sint32)((uint32)p[1] << 28 | (p[2] & 0xFCu) << 20) >> 22;
        z = (sint32)((uint32)p[2] << 30) >> 22 | p[3];
    }
    else if (!(c & 0x20))
    {
        x = (sint32)(c << 27 | (p[1] & 0xC0u) << 19) >> 25;
        y = (sint32)((uint32)p[1] << 26 | (p[2] & 0x80u) << 18) >> 25;
        z = (sint32)((uint32)p[2] << 25) >> 25;
    }
    else
    {
        c = c & 0x10 ? c | 0xE0 : c & 0x1F;
        return (SVECTOR){(sint16)(uint16)((c << 8) + p[1]), (sint16)(uint16)((uint32)p[2] << 8 | p[3]), (sint16)(uint16)((uint32)p[4] << 8 | p[5]), 0};
    }
    return (SVECTOR){(sint16)(uint16)((uint32)current->vx + x), (sint16)(uint16)((uint32)current->vy + y), (sint16)(uint16)((uint32)current->vz + z), 0};
}

static uint32 hd_joint_next(const ANIMATION_TRACK *track, uint32 part, uint32 count, const SVECTOR *angles, const MATRIXF *local, MATRIXF *next)
{
    // inspect authored keys only; no track execution, callbacks or future simulation
    if (!track || !track->src.data || track->flags & 0x20000000 || count > 15)
    {
        return 0;
    }
    const uint8 *cursor = track->cursor;
    uintptr first = (uintptr)track->src.data, end = first + track->src.size;
    uint8 wrapped = 0;
    for (uint32 step = 1; step <= 251; ++step)
    {
        uintptr address = (uintptr)cursor;
        if (address < first || address > end || end - address < 2 || (cursor[0] & 0xF0) != 0xF0)
        {
            return 0;
        }
        uint32 tag = cursor[1];
        if (tag == 252)
        {
            if (wrapped || !(track->flags & 0x10000000) || track->repeats == 1 || track->event_mask & 0x10000000)
            {
                return 0;
            }
            cursor = track->clip;
            wrapped = 1;
            --step;
            continue;
        }
        if (track->event_mask & 0x04000000 && (track->event_mask & 255) == tag)
        {
            return 0;
        }
        if (end - (uintptr)cursor < 4)
        {
            return 0;
        }
        uint32 mask = (uint32)cursor[2] << 8 | cursor[3];
        cursor += 4;
        for (uint32 joint = 0; joint < count; ++joint)
        {
            if (!(mask & (1u << joint)))
            {
                continue;
            }
            address = (uintptr)cursor;
            if (address >= end)
            {
                return 0;
            }
            uint32 bytes = hd_joint_bytes(cursor[0]);
            uint32 extent = bytes + (tag == 1 || !joint ? 3 : 0);
            if (extent > end - address)
            {
                return 0;
            }
            if (joint == part)
            {
                SVECTOR target = hd_joint_angles(cursor, angles);
                *next = *local;
                if (tag == 1)
                {
                    const uint8 *t = cursor + bytes;
                    next->t[0] = (sint8)t[0];
                    next->t[1] = (sint8)(uint8)(0u - t[1]);
                    next->t[2] = (sint8)t[2];
                }
                if (target.vx != angles->vx || target.vy != angles->vy || target.vz != angles->vz || memcmp(next->t, local->t, sizeof(next->t)))
                {
                    VECTORF radians = {target.vx * (3.14159265358979323846f / 2048), target.vy * (3.14159265358979323846f / 2048), target.vz * (3.14159265358979323846f / 2048)};
                    RotMatrixYXZf(&radians, next);
                    return step;
                }
            }
            cursor += extent;
        }
    }
    return 0;
}

uint32 hd_joint_curves;

static void hd_joint_local(const HD_MODEL *model, uint32 part, float phase, MATRIXF *matrix);

static uint8 hd_joint_driven(const ANIMATION *anim)
{
    for (uint32 idx = 0; idx < ACTOR_AIM_REQUEST_COUNT; ++idx)
    {
        const ACTOR_AIM_REQUEST *request = &actor_aim_requests[idx];
        if (request->active && request->actor && request->actor->animation == anim && (request->aim_ticks || request->recoil_ticks || request->hit_ticks || request->recoil || request->hit))
        {
            return 1;
        }
    }
    return 0;
}

static void hd_joint_capture(HD_MODEL *model)
{
    const ANIMATION *anim = model->animation;
    uint8 solving = hd_joint_driven(anim);
    model->articulated = 0;
    if (model->source->kind != ANIMATION_RESOURCE_HMD || !model->source->parts || !anim->rot || !anim->tracks || model->parts > 15)
    {
        return;
    }
    HD_TRACK bindings[ANIMATION_TRACK_CAPACITY] = {0};
    uint32 count = 0;
    uint8 changed = model->seed, blending = 0;
    for (const LIST_NODE *node = anim->tracks; node; node = node->next)
    {
        if (count == ANIMATION_TRACK_CAPACITY || !node->value)
        {
            return;
        }
        const ANIMATION_TRACK *track = node->value;
        bindings[count] = (HD_TRACK){track, track->clip, track->channel, track->flags & 0x20000000};
        const HD_TRACK *old = &model->tracks[count];
        changed |= old->track != track || old->clip != track->clip || old->channel != track->channel || old->blending != bindings[count].blending;
        blending |= bindings[count].blending != 0;
        ++count;
    }
    changed |= count != model->track_count;
    for (uint32 part = 0; part < model->parts; ++part)
    {
        const FRAME *frame = anim->parts[part];
        sint32 parent = model->source->parts[part].parent_idx;
        if (!frame->node || parent >= (sint32)model->parts || parent < -1 || frame->node->parent != (parent < 0 ? anim->frame : anim->parts[parent]))
        {
            return;
        }
    }
    memcpy(model->tracks, bindings, sizeof(bindings));
    model->track_count = count;
    model->articulated = 1;
    MATRIXF root;
    hd_frame_matrix(model->root, &root);
    HD_POSE root_pose;
    if (model->seed)
    {
        model->root_pose.ready = 0;
    }
    hd_pose_float(&root, &root_pose);
    hd_history_store(&model->root_pose, &root_pose, model_tick, snapshot_epoch);
    for (uint32 part = 0; part < model->parts; ++part)
    {
        HD_JOINT *joint = &model->joints[part];
        uint8 prior_curve = joint->curve;
        const MATRIX *matrix = &anim->parts[part]->node->local;
        const FRAME_NODE *node = anim->parts[part]->node;
        // authored keys may overwrite a procedural pose later in the same update
        uint8 driven = node->driven || node->revision != joint->revision || (solving && joint->driven);
        joint->revision = node->revision;
        uint8 key = driven != joint->driven || !joint->local.ready || memcmp(joint->matrix.m, matrix->m, sizeof(matrix->m)) || memcmp(joint->matrix.t, matrix->t, sizeof(matrix->t));
        joint->driven = driven;
        HD_POSE continuity;
        uint8 interrupted = changed && !model->seed && joint->local.ready && joint->curve;
        if (interrupted)
        {
            MATRIXF previous;
            hd_joint_local(model, part, 0, &previous);
            hd_pose_float(&previous, &continuity);
        }
        if (model->seed)
        {
            joint->local.ready = 0;
        }
        hd_history_push(&joint->local, matrix, model_tick, snapshot_epoch);
        if (interrupted)
        {
            joint->local.previous = continuity;
        }
        joint->parent = model->source->parts[part].parent_idx;
        if (key || changed)
        {
            joint->previous = changed ? joint->local.previous : joint->start;
            joint->previous_tick = changed || !joint->curve ? model_tick ? model_tick - 1 : 0 : joint->key_tick;
            joint->key_tick = model_tick;
            joint->start = joint->local.current;
            joint->curve = 0;
            joint->matrix = *matrix;
        }
        if (blending || driven)
        {
            joint->curve = 0;
            continue;
        }
        if (joint->curve && joint->end_tick > model_tick)
        {
            continue;
        }
        MATRIXF local;
        hd_matrix_float(matrix, &local);
        uint32 nearest = 0;
        MATRIXF target;
        for (uint32 pass = 0; pass < 2; ++pass)
        {
            for (uint32 idx = 0; idx < count; ++idx)
            {
                const ANIMATION_TRACK *track = bindings[idx].track;
                if (pass ? track->channel != 0x8000 : track->channel && track->channel != 0x4000)
                {
                    continue;
                }
                MATRIXF candidate;
                uint32 steps = hd_joint_next(track, part, model->parts, &anim->rot[part], &local, &candidate);
                if (steps && (!nearest || steps <= nearest))
                {
                    nearest = steps;
                    target = candidate;
                }
            }
        }
        if (nearest)
        {
            if (!joint->curve && !key && !changed)
            {
                joint->start = joint->local.current;
            }
            // retain the actual local basis while smoothing its authored angular delta
            VECTORF radians = {anim->rot[part].vx * (3.14159265358979323846f / 2048), anim->rot[part].vy * (3.14159265358979323846f / 2048), anim->rot[part].vz * (3.14159265358979323846f / 2048)};
            MATRIXF authored, inverse, correction;
            RotMatrixYXZf(&radians, &authored);
            for (uint32 row = 0; row < 3; ++row)
            {
                for (uint32 column = 0; column < 3; ++column)
                {
                    inverse.m[row][column] = authored.m[column][row];
                }
            }
            MulMatrix0f(&local, &inverse, &correction);
            MulMatrix0f(&correction, &target, &target);
            hd_pose_float(&target, &joint->target);
            joint->end_tick = model_tick + nearest;
            joint->curve = 1;
            ++hd_joint_curves;
        }
        else if (key && !changed && prior_curve)
        {
            // finish the preceding segment before holding the last authored key
            joint->target = joint->start;
            joint->end_tick = model_tick + 1;
            joint->curve = 1;
        }
    }
}

static void hd_joint_local(const HD_MODEL *model, uint32 part, float phase, MATRIXF *matrix)
{
    const HD_JOINT *joint = &model->joints[part];
    if (!joint->curve)
    {
        hd_history_matrix(&joint->local, phase, matrix);
        return;
    }
    HD_HISTORY segment = {.ready = 1};
    float elapsed;
    uint64 span;
    if (model->stamp == joint->key_tick && phase < 1)
    {
        segment.previous = joint->previous;
        segment.current = joint->start;
        span = joint->key_tick - joint->previous_tick;
        elapsed = (float)span - 1 + phase;
    }
    else
    {
        segment.previous = joint->start;
        segment.current = joint->target;
        span = joint->end_tick - joint->key_tick;
        elapsed = (float)(model->stamp - joint->key_tick) - 1 + phase;
    }
    hd_history_matrix(&segment, span ? elapsed / (float)span : 1, matrix);
}

static void hd_joint_world(const HD_MODEL *model, uint32 part, float phase, MATRIXF *matrix, uint32 depth)
{
    if (depth >= model->parts || model->joints[part].driven)
    {
        hd_history_matrix(&model->poses[part], phase, matrix);
        return;
    }
    MATRIXF parent, local;
    hd_joint_local(model, part, phase, &local);
    sint32 index = model->joints[part].parent;
    if (index < 0)
    {
        hd_history_matrix(&model->root_pose, phase, &parent);
    }
    else
    {
        hd_joint_world(model, (uint32)index, phase, &parent, depth + 1);
    }
    CompMatrixf(&parent, &local, matrix);
}

static void hd_model_pose(const HD_MODEL *model, uint32 part, float phase, MATRIXF *matrix)
{
    if (model->articulated)
    {
        hd_joint_world(model, part, phase, matrix, 0);
    }
    else if (model->anchor)
    {
        hd_joint_world(model->anchor, model->anchor_part, phase, matrix, 0);
    }
    else
    {
        hd_history_matrix(&model->poses[part], phase, matrix);
    }
}

static void hd_model_bind(const HD_MODELS *models, uint32 count)
{
    // shared frame identity also covers weapons whose root is the hand itself
    for (uint32 idx = 0; idx < count; ++idx)
    {
        HD_MODEL *model = &models->models[models->order[idx]];
        model->anchor = NULL;
        if (model->articulated || model->source->kind == ANIMATION_RESOURCE_EMD)
        {
            continue;
        }
        for (uint32 owner = 0; owner < count && !model->anchor; ++owner)
        {
            const HD_MODEL *body = &models->models[models->order[owner]];
            if (!body->articulated || body->stamp != model->stamp)
            {
                continue;
            }
            for (uint32 part = 0; part < body->parts; ++part)
            {
                if (model->root == body->animation->parts[part])
                {
                    model->anchor = body;
                    model->anchor_part = part;
                    break;
                }
            }
        }
    }
}

void hd_effect_image(HD_EFFECT_HISTORY *history, uint32 u, uint32 v, uint32 width, uint32 height)
{
    history->image_origin = history->image_size = 0;
    if (!width || !height || u > 255 || v > 255 || width > 256 - u || height > 256 - v)
    {
        return;
    }
    history->image_origin = (uint16)(u | v << 8);
    history->image_size = (uint16)((width - 1) | (height - 1) << 8);
}

void hd_effect_reset(HD_EFFECT_HISTORY *history)
{
    memset(history, 0, sizeof(*history));
}

static uint8 hd_effect_store(HD_EFFECT_HISTORY *history, const VECTORF vertices[3], uint32 color, uint8 kind)
{
    if (!collect_models)
    {
        return 0;
    }
    uint8 seed = !history->ready || history->kind != kind || history->epoch != snapshot_epoch || (history->tick != model_tick && history->tick + 1 != model_tick);
    if (!seed && history->tick != model_tick)
    {
        memcpy(history->previous, history->current, sizeof(history->previous));
        history->previous_color = history->color;
    }
    memcpy(history->current, vertices, 3 * sizeof(*vertices));
    history->current[3] = (VECTORF){0};
    history->color = (CVECTOR){(uint8)color, (uint8)(color >> 8), (uint8)(color >> 16), 0};
    if (seed)
    {
        memcpy(history->previous, history->current, sizeof(history->previous));
        history->previous_color = history->color;
    }
    history->tick = model_tick;
    history->epoch = snapshot_epoch;
    history->ready = 1;
    history->kind = kind;
    return seed;
}

void hd_effect_capture(HD_EFFECT_HISTORY *history, const VECTORF vertices[3], uint32 color)
{
    hd_effect_store(history, vertices, color, 0);
}

void hd_quad_capture(HD_EFFECT_HISTORY *history, const VECTORF points[4], uint32 color)
{
    if (!collect_models)
    {
        return;
    }
    uint8 seed = hd_effect_store(history, points, color, 4);
    history->current[3] = points[3];
    if (seed)
    {
        history->previous[3] = points[3];
    }
}

void hd_billboard_capture(HD_EFFECT_HISTORY *history, const VECTORF *center, float radius, const sint32 angles[3], uint32 color)
{
    if (!collect_models)
    {
        return;
    }
    uint8 advance = history->tick != model_tick;
    HD_BILLBOARD_STATE old = history->billboard;
    HD_BILLBOARD_STATE current = {.radius = radius};
    for (uint32 i = 0; i < 3; ++i)
    {
        current.angles[i] = (angles[i] & 4095) * (6.28318530718f / 4096.0f);
    }
    VECTORF points[3] = {*center, *center, *center};
    uint8 seed = hd_effect_store(history, points, color, 1);
    if (seed || advance)
    {
        history->previous_billboard = seed ? current : old;
    }
    history->billboard = current;
}

void hd_sprite_capture(HD_EFFECT_HISTORY *history, const VECTORF *center, const GsSPRITE *sprite, float offset_y, uint8 fast)
{
    if (!collect_models)
    {
        return;
    }
    uint8 advance = history->tick != model_tick;
    HD_SPRITE_STATE old = history->sprite;
    uint8 simple = fast || (sprite->attribute & 0x08000000) || (sprite->scalex == 4096 && sprite->scaley == 4096 && !sprite->rotate && !(sprite->attribute & 0x00C00000));
    float sx = simple ? 1.0f : sprite->scalex / 4096.0f;
    float sy = simple ? 1.0f : sprite->scaley / 4096.0f;
    HD_SPRITE_STATE current = {.left = fast ? 0 : -sprite->mx * sx, .top = fast ? 0 : -sprite->my * sy, .right = (sprite->w - (fast ? 0 : sprite->mx)) * sx, .bottom = (sprite->h - (fast ? 0 : sprite->my)) * sy, .angle = simple ? 0 : sprite->rotate * (6.28318530718f / (360.0f * 4096.0f)), .offset_y = offset_y};
    VECTORF points[3] = {*center, *center, *center};
    uint32 color = sprite->r | (uint32)sprite->g << 8 | (uint32)sprite->b << 16;
    uint8 seed = hd_effect_store(history, points, color, 2);
    if (seed || advance)
    {
        history->previous_sprite = seed ? current : old;
    }
    history->sprite = current;
}

void hd_line_capture(HD_EFFECT_HISTORY *history, const VECTORF points[2], const uint32 colors[2], const float offsets[2][2])
{
    if (!collect_models)
    {
        return;
    }
    uint8 advance = history->tick != model_tick;
    HD_LINE_STATE old = history->line;
    HD_LINE_STATE current = {
        .end_color = {(uint8)colors[1], (uint8)(colors[1] >> 8), (uint8)(colors[1] >> 16), 0}
    };
    if (offsets)
    {
        memcpy(current.offsets, offsets, sizeof(current.offsets));
    }
    VECTORF vertices[3] = {points[0], points[1], points[1]};
    uint8 seed = hd_effect_store(history, vertices, colors[0], 3);
    if (seed || advance)
    {
        history->previous_line = seed ? current : old;
    }
    history->line = current;
}

static HD_MODEL *active_model;
static GsNativeOT *active_emd_ordering;
static sint32 active_emd_origin;
uint64 hd_emd_target_uses;
static HD_MODELS *active_models;
static uint32 active_slot;
static HD_PACKET *ordered_packets;
static uint32 ordered_packet_count, ordered_packet_capacity;
static uint8 ordered_dirty, observing_order;
static uint32 ordered_serial;
static HD_UI_SPAN *ui_spans;
static uint32 ui_span_count, ui_span_capacity;
uint32 hd_ui_snapshot_count;
uint32 hd_ui_span_count;
static uint32 ui_pending_count;

static void hd_order_push(HD_MODELS *models, HD_ORDER order)
{
    if (models->ordered_count == models->ordered_capacity)
    {
        uint64 capacity = models->ordered_capacity ? (uint64)models->ordered_capacity * 2 : 1024;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*models->ordered))
        {
            abort();
        }
        HD_ORDER *orders = realloc(models->ordered, (size_t)capacity * sizeof(*orders));
        if (!orders)
        {
            abort();
        }
        models->ordered = orders;
        models->ordered_capacity = (uint32)capacity;
    }
    models->ordered[models->ordered_count++] = order;
}

static HD_MODELS *hd_models_acquire(const VIEW *view)
{
    for (HD_MODELS *models = model_snapshots; models; models = models->next)
    {
        if (models->view == view)
        {
            return models;
        }
    }
    HD_MODELS *models = calloc(1, sizeof(*models));
    if (!models)
    {
        abort();
    }
    models->view = view;
    models->next = model_snapshots;
    model_snapshots = models;
    return models;
}

static void hd_ui_track(const VIEW *view, const uint32 *first, const uint32 *end, sint8 anchor)
{
    if (!collect_models || first == end)
    {
        return;
    }
    if (!first || (uintptr)end < (uintptr)first)
    {
        abort();
    }
    if (ui_span_count == ui_span_capacity)
    {
        uint64 capacity = ui_span_capacity ? (uint64)ui_span_capacity * 2 : 128;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*ui_spans))
        {
            abort();
        }
        HD_UI_SPAN *spans = realloc(ui_spans, (size_t)capacity * sizeof(*spans));
        if (!spans)
        {
            abort();
        }
        ui_spans = spans;
        ui_span_capacity = (uint32)capacity;
    }
    ui_spans[ui_span_count++] = (HD_UI_SPAN){(uintptr)first, (uintptr)end, hd_models_acquire(view), anchor};
}

void hd_ui_span(const VIEW *view, const uint32 *first, const uint32 *end, sint8 anchor)
{
    if (!view)
    {
        abort();
    }
    hd_ui_track(view, first, end, anchor);
}

void hd_frame_span(const uint32 *first, const uint32 *end)
{
    hd_ui_track(NULL, first, end, 0);
}

static void hd_ui_visit(void *context, const GpuDrawPrimitive *primitive)
{
    if (!primitive)
    {
        return;
    }
    uint32 part;
    uintptr source = (uintptr)gpu_draw_observer_source(&part);
    for (uint32 i = ui_span_count; i; --i)
    {
        const HD_UI_SPAN *span = &ui_spans[i - 1];
        if (source < span->first || source >= span->end)
        {
            continue;
        }
        HD_MODELS *models = span->owner;
        if (models->view && !models->view->rect)
        {
            abort();
        }
        if (models->ui_count == models->ui_capacity)
        {
            uint64 capacity = models->ui_capacity ? (uint64)models->ui_capacity * 2 : 128;
            if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*models->ui))
            {
                abort();
            }
            HD_UI *ui = realloc(models->ui, (size_t)capacity * sizeof(*ui));
            if (!ui)
            {
                abort();
            }
            models->ui = ui;
            models->ui_capacity = (uint32)capacity;
        }
        PSX_RECT area = models->view ? *models->view->rect : gs_get_draw_environment()->clip;
        MOVIE_BACKGROUND background;
        movie_background(&background);
        if (background.canvas.w > 0)
        {
            area = background.canvas;
        }
        uint32 word = gpu_draw_observer_command_word();
        uint8 rectangle = source && word && word < (span->end - source) / sizeof(uint32) && ((((const uint32 *)source)[word] >> 29) == 3);
        models->ui[models->ui_count++] = (HD_UI){*primitive, area, span->anchor, rectangle};
        hd_order_push(models, (HD_ORDER){0, models->ui_count - 1, 1});
        ++ui_pending_count;
        return;
    }
}

static HD_PACKET *hd_packet_add(HD_MODELS *owner, HD_ORDER order, const uint32 *tag)
{
    if (!tag || !owner)
    {
        abort();
    }
    if (ordered_packet_count == ordered_packet_capacity)
    {
        uint64 capacity = ordered_packet_capacity ? (uint64)ordered_packet_capacity * 2 : 1024;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*ordered_packets))
        {
            abort();
        }
        HD_PACKET *packets = realloc(ordered_packets, (size_t)capacity * sizeof(*packets));
        if (!packets)
        {
            abort();
        }
        ordered_packets = packets;
        ordered_packet_capacity = (uint32)capacity;
    }
    if (ordered_serial == 0xFFFFFFFF)
    {
        abort();
    }
    ordered_packets[ordered_packet_count++] = (HD_PACKET){tag, owner, order, ++ordered_serial};
    ordered_dirty = 1;
    return &ordered_packets[ordered_packet_count - 1];
}

void hd_packet(const uint32 *tag, uint32 face)
{
    if (active_model)
    {
        hd_packet_add(active_models, (HD_ORDER){active_slot, face, 0}, tag);
    }
}

void hd_cursor_packet(const VIEW *view, const HD_CURSOR *history, const LINE_F2 *line, const uint32 *tag)
{
    if (!collect_models || !history->ready || history->epoch != snapshot_epoch || (!history->opacity && history->fade_tick != model_tick))
    {
        return;
    }
    HD_MODELS *models = hd_models_acquire(view);
    if (models->cursor_count == models->cursor_capacity)
    {
        uint64 capacity = models->cursor_capacity ? (uint64)models->cursor_capacity * 2 : 64;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*models->cursors))
        {
            abort();
        }
        HD_CURSOR_DRAW *cursors = realloc(models->cursors, (size_t)capacity * sizeof(*cursors));
        if (!cursors)
        {
            abort();
        }
        models->cursors = cursors;
        models->cursor_capacity = (uint32)capacity;
    }
    uint32 index = models->cursor_count++;
    models->cursors[index] = (HD_CURSOR_DRAW){.history = *history, .color = line->rgbc.rgbc, .semi = (line->rgbc.code & 2) != 0};
    hd_packet_add(models, (HD_ORDER){0, index, 4}, tag);
}

static uint32 hd_patch_add(HD_MODELS *models, const HD_PATCH *patch)
{
    if (models->patch_count == models->patch_capacity)
    {
        uint64 capacity = models->patch_capacity ? (uint64)models->patch_capacity * 2 : 128;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*models->patches))
        {
            abort();
        }
        HD_PATCH *patches = realloc(models->patches, (size_t)capacity * sizeof(*patches));
        if (!patches)
        {
            abort();
        }
        models->patches = patches;
        models->patch_capacity = (uint32)capacity;
    }
    uint32 index = models->patch_count++;
    models->patches[index] = *patch;
    return index;
}

static uint32 hd_emd_face_index(const HD_CACHE *cache, uint32 sector, uint32 face)
{
    uint32 first = 0, end = cache->count;
    while (first < end)
    {
        uint32 middle = first + (end - first) / 2;
        const HD_TRIANGLE *triangle = &cache->triangles[middle];
        if (triangle->sector < sector || (triangle->sector == sector && triangle->face < face))
        {
            first = middle + 1;
        }
        else
        {
            end = middle;
        }
    }
    if (first == cache->count || cache->triangles[first].sector != sector || cache->triangles[first].face != face)
    {
        abort();
    }
    return first;
}

void hd_emd_packet(const uint32 *tag, uint32 sector, uint32 face, uint8 count)
{
    if (!active_model)
    {
        return;
    }
    if (count != 3 && count != 4)
    {
        abort();
    }
    HD_PATCH patch = {.sector = sector, .face = face, .count = count};
    for (uint32 i = 0; i < 4; ++i)
    {
        patch.weights[i][i == 3 && count == 3 ? 0 : i] = 1;
    }
    uint32 index = hd_patch_add(active_models, &patch);
    HD_PACKET *packet = hd_packet_add(active_models, (HD_ORDER){.model = active_slot, .face = face, .patch = index + 1}, tag);
    if (hd_native())
    {
        uint32 triangle = hd_emd_face_index(active_model->geometry, sector, face);
        packet->raster_page = 0x10000 | active_model->geometry->triangles[triangle].page;
    }
}

void hd_packet_split(const uint32 *parent, uint32 *const *children, uint32 count, uint8 two)
{
    if (!collect_models)
    {
        return;
    }
    HD_PACKET *source = NULL;
    for (uint32 i = ordered_packet_count; i; --i)
    {
        if (ordered_packets[i - 1].tag == parent)
        {
            source = &ordered_packets[i - 1];
            break;
        }
    }
    if (!source || !source->order.patch || source->order.screen)
    {
        return;
    }
    HD_MODELS *models = source->owner;
    HD_ORDER order = source->order;
    HD_PATCH original = models->patches[order.patch - 1];
    if ((two && count != 2) || (!two && count != (original.count == 3 ? 3u : 4u)))
    {
        abort();
    }
    source->order.screen = 3;
    float weights[9][4];
    memcpy(weights, original.weights, sizeof(original.weights));
    for (uint32 axis = 0; axis < 4; ++axis)
    {
        weights[4][axis] = (weights[0][axis] + weights[1][axis]) * 0.5f;
        weights[5][axis] = (weights[0][axis] + weights[2][axis]) * 0.5f;
        weights[6][axis] = (weights[1][axis] + weights[3][axis]) * 0.5f;
        weights[7][axis] = (weights[2][axis] + weights[3][axis]) * 0.5f;
        weights[8][axis] = original.count == 3 ? (weights[1][axis] + weights[2][axis]) * 0.5f : (weights[0][axis] + weights[1][axis] + weights[2][axis] + weights[3][axis]) * 0.25f;
    }
    static const uint8 four[4][4] = {
        {0, 4, 5, 8},
        {4, 1, 8, 6},
        {5, 8, 2, 7},
        {8, 6, 7, 3},
    };
    static const uint8 halves[2][4] = {
        {0, 1, 5, 6},
        {5, 6, 2, 3},
    };
    for (uint32 child = 0; child < count; ++child)
    {
        HD_PATCH patch = {.sector = original.sector, .face = original.face, .count = !two && original.count == 3 && child ? 3 : 4};
        for (uint32 i = 0; i < 4; ++i)
        {
            memcpy(patch.weights[i], weights[two ? halves[child][i] : four[child][i]], sizeof(patch.weights[i]));
        }
        order.patch = hd_patch_add(models, &patch) + 1;
        hd_packet_add(models, order, children[child]);
    }
}

static uint32 hd_patch_polygon(const HD_PATCH *patch, uint32 half, HD_PARAM output[6])
{
    HD_PARAM input[4];
    static const uint8 order[4] = {0, 1, 3, 2};
    for (uint32 i = 0; i < patch->count; ++i)
    {
        const float *weights = patch->weights[patch->count == 4 ? order[i] : i];
        input[i] = (HD_PARAM){weights[1] + weights[3], weights[2] + weights[3]};
    }
    uint32 count = 0;
    HD_PARAM previous = input[patch->count - 1];
    float previous_distance = (previous.x + previous.y - 1) * (half ? -1 : 1);
    for (uint32 i = 0; i < patch->count; ++i)
    {
        HD_PARAM current = input[i];
        float distance = (current.x + current.y - 1) * (half ? -1 : 1);
        if ((distance <= 0) != (previous_distance <= 0))
        {
            float t = previous_distance / (previous_distance - distance);
            output[count++] = (HD_PARAM){previous.x + (current.x - previous.x) * t, previous.y + (current.y - previous.y) * t};
        }
        if (distance <= 0)
        {
            output[count++] = current;
        }
        previous = current;
        previous_distance = distance;
    }
    return count;
}

static HD_EFFECT *hd_effect_add(const VIEW *view, const HD_EFFECT_HISTORY *history, const uint32 *tag)
{
    if (!collect_models || !history || !history->ready || history->tick != model_tick || history->epoch != snapshot_epoch)
    {
        return NULL;
    }
    HD_MODELS *models = hd_models_acquire(view);
    if (models->effect_count == models->effect_capacity)
    {
        uint64 capacity = models->effect_capacity ? (uint64)models->effect_capacity * 2 : 32;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*models->effects))
        {
            abort();
        }
        HD_EFFECT *effects = realloc(models->effects, (size_t)capacity * sizeof(*effects));
        if (!effects)
        {
            abort();
        }
        models->effects = effects;
        models->effect_capacity = (uint32)capacity;
    }
    uint32 slot = models->effect_count++;
    ++hd_effect_native_captures;
    HD_EFFECT *effect = &models->effects[slot];
    *effect = (HD_EFFECT){.history = *history};
    hd_packet_add(models, (HD_ORDER){0, slot, 2}, tag);
    return effect;
}

static struct
{
    HD_EFFECT_HISTORY *quads;
    uint32 count;
} fog_histories[2];

static HD_MODELS *fog_owner;
static MATRIXF fog_matrix;
static uint8 fog_pass;

void hd_fog_reset(void)
{
    for (uint32 i = 0; i < 2; ++i)
    {
        free(fog_histories[i].quads);
        fog_histories[i].quads = NULL;
        fog_histories[i].count = 0;
    }
    fog_owner = NULL;
}

void hd_fog_begin(const VIEW *view, const MATRIX *matrix, uint32 count, uint8 effect)
{
    fog_owner = NULL;
    if (!collect_models)
    {
        return;
    }
    fog_pass = effect != 0;
    if (fog_histories[fog_pass].count != count)
    {
        if (!count || count > (size_t)-1 / sizeof(HD_EFFECT_HISTORY))
        {
            abort();
        }
        free(fog_histories[fog_pass].quads);
        fog_histories[fog_pass].quads = calloc(count, sizeof(HD_EFFECT_HISTORY));
        if (!fog_histories[fog_pass].quads)
        {
            abort();
        }
        fog_histories[fog_pass].count = count;
    }
    for (uint32 row = 0; row < 3; ++row)
    {
        fog_matrix.t[row] = matrix->t[row];
        for (uint32 column = 0; column < 3; ++column)
        {
            fog_matrix.m[row][column] = matrix->m[row][column] / 4096.0f;
        }
    }
    fog_owner = hd_models_acquire(view);
}

void hd_fog_quad(uint32 index, const SVECTOR points[4], const uint32 colors[4], const uint32 *tag)
{
    if (!collect_models || !fog_owner)
    {
        return;
    }
    if (index >= fog_histories[fog_pass].count)
    {
        abort();
    }
    HD_EFFECT_HISTORY *history = &fog_histories[fog_pass].quads[index];
    uint8 advance = history->tick != model_tick;
    CVECTOR previous[4];
    memcpy(previous, history->colors, sizeof(previous));
    VECTORF positions[4];
    for (uint32 i = 0; i < 4; ++i)
    {
        VECTORF point = {points[i].vx, points[i].vy, points[i].vz};
        RotTransf(&fog_matrix, &point, &positions[i]);
    }
    uint8 seed = hd_effect_store(history, positions, colors[0], 5);
    history->current[3] = positions[3];
    if (seed)
    {
        history->previous[3] = positions[3];
    }
    for (uint32 i = 0; i < 4; ++i)
    {
        history->colors[i] = (CVECTOR){(uint8)colors[i], (uint8)(colors[i] >> 8), (uint8)(colors[i] >> 16), 0};
        if (seed || advance)
        {
            history->previous_colors[i] = seed ? history->colors[i] : previous[i];
        }
    }
    HD_EFFECT *effect = hd_effect_add(fog_owner->view, history, tag);
    effect->semi = (colors[0] >> 25) & 1;
    effect->page = 1 << 5;
    effect->overlay = 1;
}

void hd_quad_packet(const VIEW *view, const HD_EFFECT_HISTORY *history, const POLY_FT4 *material, const uint32 *tag)
{
    HD_EFFECT *effect = hd_effect_add(view, history, tag);
    if (!effect)
    {
        return;
    }
    effect->decal = 1;
    effect->textured = 1;
    effect->semi = (material->rgbc.code & 2) != 0;
    effect->raw = (material->rgbc.code & 1) != 0;
    effect->page = material->p[1].attr;
    effect->clut = material->p[0].attr;
    for (uint32 i = 0; i < 4; ++i)
    {
        effect->uv[i] = material->p[i].uv.u | (uint16)material->p[i].uv.v << 8;
    }
}

void hd_effect_packet(const VIEW *view, const void *visual, const uint32 *tag)
{
    const PARTICLE *particle = particle_visual_owner(visual);
    if (!particle)
    {
        return;
    }
    HD_EFFECT *effect = hd_effect_add(view, &particle->render, tag);
    if (!effect)
    {
        return;
    }
    if (effect->history.kind == 3)
    {
        effect->semi = effect->history.line.additive || (particle->visual.primitive.packet.line_f.rgbc.code & 2) != 0;
        effect->page = effect->history.line.additive ? 0x20 : 0;
        return;
    }
    if (effect->history.kind == 2)
    {
        const GsSPRITE *sprite = &particle->visual.sprite.image;
        uint32 flags = sprite->attribute;
        uint8 simple = (uint8)view->ordinal == 1 || (flags & 0x08000000) || (sprite->scalex == 4096 && sprite->scaley == 4096 && !sprite->rotate && !(flags & 0x00C00000));
        uint8 u0 = sprite->u, v0 = sprite->v;
        uint8 u1 = (uint8)(sprite->u + sprite->w - 1), v1 = (uint8)(sprite->v + sprite->h - 1);
        if (!simple && (flags & 0x00800000))
        {
            uint8 swap = u0;
            u0 = u1;
            u1 = swap;
        }
        if (!simple && (flags & 0x00400000))
        {
            uint8 swap = v0;
            v0 = v1;
            v1 = swap;
        }
        effect->textured = 1;
        effect->semi = (flags >> 30) & 1;
        effect->raw = (flags >> 6) & 1;
        effect->page = (sprite->tpage & 31) | ((flags >> 17) & 0x180) | ((flags >> 23) & 0x60);
        effect->clut = ((uint16)sprite->cy << 6) | (((uint16)sprite->cx >> 4) & 63);
        effect->uv[0] = u0 | (uint16)v0 << 8;
        effect->uv[1] = u1 | (uint16)v0 << 8;
        effect->uv[2] = u0 | (uint16)v1 << 8;
        effect->uv[3] = u1 | (uint16)v1 << 8;
        hd_effect_image(&effect->history, sprite->u, sprite->v, sprite->w, sprite->h);
        return;
    }
    const RENDER_PRIMITIVE *material = &particle->visual.primitive;
    effect->textured = (material->packet.f3.rgbc.code & 4) != 0;
    effect->semi = (material->packet.f3.rgbc.code & 2) != 0;
    if (effect->textured)
    {
        effect->page = material->packet.ft3.p[1].attr;
        effect->clut = material->packet.ft3.p[0].attr;
        for (uint32 i = 0; i < 3; ++i)
        {
            effect->uv[i] = material->packet.ft3.p[i].uv.u | (uint16)material->packet.ft3.p[i].uv.v << 8;
        }
    }
}

static sint32 hd_packet_compare(const void *left, const void *right)
{
    uintptr a = (uintptr)((const HD_PACKET *)left)->tag;
    uintptr b = (uintptr)((const HD_PACKET *)right)->tag;
    if (a != b)
    {
        return a < b ? -1 : 1;
    }
    uint32 sa = ((const HD_PACKET *)left)->serial;
    uint32 sb = ((const HD_PACKET *)right)->serial;
    return sa < sb ? -1 : sa > sb;
}

static void hd_order_visit(void *context, const uint32 *tag)
{
    uint32 first = 0, end = ordered_packet_count;
    while (first < end)
    {
        uint32 middle = first + (end - first) / 2;
        if ((uintptr)ordered_packets[middle].tag < (uintptr)tag)
        {
            first = middle + 1;
        }
        else
        {
            end = middle;
        }
    }
    if (first == ordered_packet_count || ordered_packets[first].tag != tag)
    {
        return;
    }
    HD_PACKET *packet = &ordered_packets[first];
    HD_MODELS *models = packet->owner;
    if (packet->order.screen == 3)
    {
        return;
    }
    if ((!packet->order.screen && (packet->order.model >= models->used || models->models[packet->order.model].stamp != model_tick)) || (packet->order.screen == 2 && packet->order.face >= models->effect_count) || (packet->order.screen == 4 && packet->order.face >= models->cursor_count) || (packet->order.screen == 5 && packet->order.face >= models->infrared_count))
    {
        abort();
    }
    if (packet->raster_page & 0x10000)
    {
        gpu_set_polygon_tpage((uint16)packet->raster_page);
    }
    else if (hd_native() && packet->order.screen == 2 && models->effects[packet->order.face].textured)
    {
        gpu_set_polygon_tpage(models->effects[packet->order.face].page);
    }
    if (packet->order.screen == 6)
    {
        return;
    }
    if (packet->order.screen == 5)
    {
        GpuRasterState raster;
        gpu_export_raster(&raster);
        models->infrared[packet->order.face].effect.page = (uint16)raster.draw_mode;
    }
    hd_order_push(models, packet->order);
}

void hd_order_begin(void)
{
    if (!collect_models || (!ordered_packet_count && !ui_span_count))
    {
        return;
    }
    if (observing_order)
    {
        abort();
    }
    if (ordered_dirty)
    {
        qsortPSX(ordered_packets, ordered_packet_count, sizeof(*ordered_packets), hd_packet_compare);
        uint32 used = 0;
        for (uint32 i = 0; i < ordered_packet_count; ++i)
        {
            if (used && ordered_packets[used - 1].tag == ordered_packets[i].tag)
            {
                ordered_packets[used - 1] = ordered_packets[i];
            }
            else
            {
                ordered_packets[used++] = ordered_packets[i];
            }
        }
        ordered_packet_count = used;
        ordered_dirty = 0;
    }
    observing_order = 1;
    gpu_set_linked_tag_observer(hd_order_visit, NULL);
    gpu_set_draw_observer(hd_ui_visit, NULL);
}

void hd_order_end(void)
{
    if (observing_order)
    {
        gpu_set_linked_tag_observer(NULL, NULL);
        gpu_set_draw_observer(NULL, NULL);
        observing_order = 0;
    }
}

static void hd_geometry_begin(void)
{
    HD_CACHE **link = &geometry_cache;
    while (*link)
    {
        HD_CACHE *cache = *link;
        if (cache->version != cache->source->geometry_version && cache->stamp < model_tick)
        {
            *link = cache->next;
            hd_world_forget(cache);
            vid_mesh_free(cache->gpu.mesh);
            vid_index_free(cache->gpu.indices);
            vid_index_free(cache->gpu.ordered);
            free(cache->triangles);
            free(cache);
        }
        else
        {
            link = &cache->next;
        }
    }
}

void hd_model_skip(void)
{
    active_model = NULL;
    active_models = NULL;
    active_emd_ordering = NULL;
    active_emd_origin = 0;
}

static float hd_clamp(float value, float maximum)
{
    return value < 0.0f ? 0.0f : value > maximum ? maximum : value;
}

void hd_light_color(const HD_LIGHT *light, const SVECTOR *normal, float color[3])
{
    float input[3] = {normal->vx / 4096.0f, normal->vy / 4096.0f, normal->vz / 4096.0f};
    float direction[3];
    for (uint32 row = 0; row < 3; ++row)
    {
        float value = 0.0f;
        for (uint32 column = 0; column < 3; ++column)
        {
            value += light->light[row][column] * input[column];
        }
        direction[row] = hd_clamp(value, 32767.0f / 4096.0f);
    }
    for (uint32 row = 0; row < 3; ++row)
    {
        float value = light->back[row];
        for (uint32 column = 0; column < 3; ++column)
        {
            value += light->color[row][column] * direction[column];
        }
        color[row] = hd_clamp(light->input[row] * hd_clamp(value, 32767.0f / 4096.0f), 255.0f);
    }
}

static void hd_light_matrix(uint32 control, float matrix[3][3])
{
    for (uint32 i = 0; i < 9; ++i)
    {
        uint32 word = xport_gte_read_control(control + i / 2);
        matrix[i / 3][i % 3] = (sint16)(word >> ((i & 1) * 16)) / 4096.0f;
    }
}

void hd_light(uint32 part)
{
    if (!active_model)
    {
        return;
    }
    if (part >= active_model->parts)
    {
        abort();
    }
    HD_LIGHT_HISTORY *history = &active_model->lights[part];
    HD_LIGHT light;
    hd_light_matrix(8, light.light);
    hd_light_matrix(16, light.color);
    for (uint32 row = 0; row < 3; ++row)
    {
        light.back[row] = (sint32)xport_gte_read_control(13 + row) / 4096.0f;
        light.input[row] = active_model->source->kind == ANIMATION_RESOURCE_GMD && !xport_gte_read_control(13) && row != 1 ? 0.0f : 255.0f;
    }
    uint8 seed = !history->ready || history->epoch != snapshot_epoch || history->stamp + 1 != model_tick || !active_model->root->render.ready;
    history->previous = seed ? light : history->current;
    history->current = light;
    history->stamp = model_tick;
    history->epoch = snapshot_epoch;
    history->ready = 1;
}

void hd_damage(uint32 normal_offset)
{
    if (!active_model)
    {
        return;
    }
    if (active_model->damage_count >= 10)
    {
        abort();
    }
    active_model->damage[active_model->damage_count++] = normal_offset;
}

void hd_sector_colors(uint32 sector, const EMD_PROJECTED_VERTEX *vertices, uint32 count, uint32 fog, uint8 semi)
{
    if (!active_model)
    {
        return;
    }
    if (active_model->source->kind != ANIMATION_RESOURCE_EMD || sector >= active_model->sector_capacity || count > EMD_PROJECTED_VERTEX_CAPACITY)
    {
        abort();
    }
    HD_SECTOR *state = &active_model->sectors[sector];
    uint8 seed = !state->ready || state->epoch != snapshot_epoch || state->stamp + 1 != model_tick || state->count != count || !active_model->root->render.ready;
    memcpy(state->previous, state->current, sizeof(state->previous));
    state->previous_fog = state->fog;
    for (uint32 vertex = 0; vertex < count; ++vertex)
    {
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            state->current[vertex][channel] = (float)(vertices[vertex].colour >> (channel * 8) & 255);
        }
    }
    state->fog.start = fog ? (float)(fog & 65535) : 2047.0f;
    state->fog.scale = state->fog.start < 4096.0f ? (float)(1u << (fog >> 16 & 31)) : 0.0f;
    state->fog.face_scale = fog >> 16 ? (float)(1u << (fog >> 16 & 31)) : 0.0f;
    for (uint32 channel = 0; channel < 3; ++channel)
    {
        state->fog.far[channel] = (sint32)xport_gte_read_control(21 + channel) / 16.0f;
    }
    if (seed)
    {
        memcpy(state->previous, state->current, sizeof(state->previous));
        state->previous_fog = state->fog;
    }
    state->stamp = model_tick;
    state->epoch = snapshot_epoch;
    state->count = count;
    state->semi = semi;
    state->ready = 1;
}

uint8 hd_begin(uint32 steps)
{
    uint8 changed = 0;
    if (steps || !producer_ready)
    {
        uint8 output = xport_hd != 0;
        uint8 collect = output ? 2 : 0;
#if defined(_DEBUG)
        const char *enabled = getenv("SF_HD_TEST");
        if (enabled && strcmp(enabled, "select"))
        {
            output = !strcmp(enabled, "screen");
            collect = output || !strcmp(enabled, "native") ? 2 : !strcmp(enabled, "1");
        }
#endif
        changed = producer_ready && (screen_output != output || collect_models != collect);
        screen_output = output;
        collect_models = collect;
        producer_ready = 1;
    }
    gpu_set_raster(!screen_output);
    if (collect_models == 2 && !xport_is_headless())
    {
        vid_resize(&hd_width, &hd_height);
    }
    return changed;
}

typedef struct
{
    MATRIXF camera;
    float fx, fy, cx, cy, aspect;
} HD_FRUSTUM;

static float hd_scanout_aspect(float *aspect, sint32 source_width)
{
    PSX_RECT visible;
    if (source_width <= 0 || !display_configuration.width || !gpu_get_scanout_rect(&visible) || visible.w <= 0)
    {
        return 0;
    }
    *aspect *= (float)display_configuration.width / visible.w;
    return (float)((sint32)display_configuration.width - visible.w) / source_width;
}

static uint8 hd_frustum(const VIEW *view, HD_FRUSTUM *frustum)
{
    if (!hd_native() || !view || !view->frame || !view->rect || hd_width <= 0 || hd_height <= 0 || !display_configuration.width || !display_configuration.height)
    {
        return 0;
    }
    PSX_RECT area = *view->rect;
    if (area.y >= (sint16)display_configuration.height)
    {
        area.y -= (sint16)display_configuration.height;
    }
    if (view->letterbox.ready)
    {
        area.y = 0;
        area.h = (sint16)display_configuration.height;
    }
    sint32 left = (sint32)((sint64)area.x * hd_width / display_configuration.width);
    sint32 top = (sint32)((sint64)area.y * hd_height / display_configuration.height);
    sint32 width = (sint32)((sint64)(area.x + area.w) * hd_width / display_configuration.width) - left;
    sint32 height = (sint32)((sint64)(area.y + area.h) * hd_height / display_configuration.height) - top;
    if (area.w <= 0 || area.h <= 0 || width <= 0 || height <= 0)
    {
        return 0;
    }
    float aspect = ((float)area.w / area.h) * (4.0f / 3.0f) * display_configuration.height / display_configuration.width * height / width;
    float shift = hd_scanout_aspect(&aspect, area.w);
    float fx = 2.0f * view->projection / area.w;
    float fy = 2.0f * view->projection / area.h;
    const sint16 *center = gs_projection_center();
    float cx = 2.0f * (center[0] - area.x) / area.w - 1.0f + shift;
    float cy = 1.0f - 2.0f * (center[1] - area.y) / area.h;
    HD_HISTORY pose = {0};
    MATRIXF camera;
    hd_camera_history(&pose, view, model_tick, snapshot_epoch);
    hd_camera_matrix(&pose, &view->sdk_view.view, 1, &camera);
    *frustum = (HD_FRUSTUM){camera, fx, fy, cx, cy, aspect};
    return 1;
}

static uint32 hd_outcode(const HD_FRUSTUM *frustum, const VECTORF *point)
{
    float x = (frustum->fx * point->vx + frustum->cx * point->vz) * frustum->aspect;
    float y = -frustum->fy * point->vy + frustum->cy * point->vz;
    float z = point->vz;
    return (x < -z ? 1u : 0u) | (x > z ? 2u : 0u) | (y < -z ? 4u : 0u) | (y > z ? 8u : 0u) | (z < 1 ? 16u : 0u) | (z > 65535 ? 32u : 0u);
}

sint32 hd_admit(const VIEW *view, const ANIMATION *anim, const ANIMATION_RESOURCE *source, sint32 limit)
{
    HD_FRUSTUM frustum;
    if (!anim || !anim->frame || !source || limit <= 0 || !hd_frustum(view, &frustum))
    {
        return 0;
    }
    source = hd_model_source(anim, source);
    MATRIXF world, transform;
    hd_frame_matrix(anim->frame, &world);
    CompMatrixf(&frustum.camera, &world, &transform);
    if (transform.t[2] > limit)
    {
        return 0;
    }
    uint32 outside = 63;
    for (uint32 corner = 0; corner < 8; ++corner)
    {
        VECTORF point = {source->bounds[corner & 1].x, source->bounds[corner >> 1 & 1].y, source->bounds[corner >> 2 & 1].z};
        VECTORF projected;
        RotTransf(&transform, &point, &projected);
        outside &= hd_outcode(&frustum, &projected);
    }
    if (outside)
    {
        return 0;
    }
    // keep the original three-quarter depth domain for range, tint and ordering
    float depth = transform.t[2] * 0.75f;
    return depth > 1 ? (sint32)depth : 1;
}

static void hd_extra_pose(HD_MODEL *model)
{
    for (uint32 part = 0; part < model->parts; ++part)
    {
        const FRAME *frame = model->source->kind == ANIMATION_RESOURCE_HMD ? model->animation->parts[part] : model->root;
        MATRIXF world;
        hd_frame_matrix(frame, &world);
        HD_HISTORY *history = &model->poses[part];
        hd_pose_float(&world, &history->current);
        if (model->seed)
        {
            history->previous = history->current;
        }
    }
    model->extra = 1;
}

void hd_extra(uint8 flags)
{
    if (!active_model || active_model->source->kind != ANIMATION_RESOURCE_GMD)
    {
        abort();
    }
    MATRIXF world;
    hd_frame_matrix(active_model->root, &world);
    hd_extra_pose(active_model);
    const MATRIX *directions = gs_get_light_directions();
    HD_LIGHT_HISTORY *light = &active_model->lights[0];
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 column = 0; column < 3; ++column)
        {
            float value = 0;
            for (uint32 k = 0; k < 3; ++k)
            {
                value += directions->m[row][k] / 4096.0f * world.m[k][column];
            }
            light->current.light[row][column] = value;
        }
    }
    if (active_model->seed)
    {
        light->previous = light->current;
    }
    active_model->flags = flags;
    active_model->extra = 1;
    ++hd_admitted[ANIMATION_RESOURCE_GMD];
}

void hd_models_begin(void)
{
    hd_order_end();
    hd_model_skip();
    ordered_packet_count = 0;
    ordered_serial = 0;
    ui_span_count = 0;
    ui_pending_count = 0;
    ordered_dirty = 0;
    ++model_tick;
    hd_geometry_begin();
    for (HD_MODELS *models = model_snapshots; models; models = models->next)
    {
        models->count = 0;
        models->ordered_count = 0;
        models->ui_count = 0;
        models->effect_count = 0;
        models->patch_count = 0;
        models->cursor_count = 0;
        models->infrared_count = 0;
    }
}

static HD_MODELS *hd_models_for_view(const VIEW *view)
{
    for (HD_MODELS *models = model_snapshots; models; models = models->next)
    {
        if (models->view == view)
        {
            return models;
        }
    }
    return NULL;
}

const ANIMATION_RESOURCE *hd_model_source(const ANIMATION *anim, const ANIMATION_RESOURCE *source)
{
    const ANIMATION_MASTER *master = anim->master;
    if (!hd_native() || !master || !master->res || source != master->far_res || (anim->flags[2] & 4))
    {
        return source;
    }
    // explicit alternate states are retained; automatic small models use the primary mesh
    return master->res;
}

uint64 hd_detail_models;

static uint8 hd_shadow_character(const ANIMATION *animation)
{
    for (const GAME_OBJECT *actor = movement_head; actor; actor = actor->movement->next)
    {
        if (!actor->movement->character || !actor->animation)
        {
            continue;
        }
        for (const FRAME *frame = animation->frame; frame; frame = frame->node ? frame->node->parent : NULL)
        {
            if (frame == actor->animation->frame)
            {
                return 1;
            }
        }
    }
    return 0;
}

void hd_model(const VIEW *view, const ANIMATION *anim, const ANIMATION_RESOURCE *source, sint32 mode)
{
    hd_model_skip();
    if (!collect_models)
    {
        if (anim && anim->frame)
        {
            hd_history_push(&anim->frame->render, &anim->frame->world, model_tick, snapshot_epoch);
        }
        return;
    }
    if (!view || !anim || !source)
    {
        abort();
    }
    const ANIMATION_RESOURCE *device_source = source;
    source = hd_model_source(anim, source);
    hd_detail_models += source != device_source;
    HD_MODELS *models = hd_models_acquire(view);
    sint32 pass = source->kind == ANIMATION_RESOURCE_HMD ? mode >> 16 & 0x8010 : source->kind == ANIMATION_RESOURCE_GMD ? mode & 32 : 0;
    uint32 slot = 0;
    for (; slot < models->used; ++slot)
    {
        const HD_MODEL *model = &models->models[slot];
        if (model->animation == anim && model->source == source && model->root == anim->frame && model->pass == pass && model->stamp != model_tick)
        {
            break;
        }
    }
    if (slot == models->capacity)
    {
        uint64 capacity = models->capacity ? (uint64)models->capacity * 2 : 64;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*models->models))
        {
            abort();
        }
        HD_MODEL *data = realloc(models->models, (size_t)capacity * sizeof(*data));
        if (!data)
        {
            abort();
        }
        models->models = data;
        models->capacity = (uint32)capacity;
    }
    if (slot == models->used)
    {
        models->models[slot] = (HD_MODEL){0};
        ++models->used;
    }
    HD_MODEL *model = &models->models[slot];
    uint8 source_changed = model->version != source->geometry_version;
    uint32 parts = source->kind == ANIMATION_RESOURCE_HMD ? (uint32)source->part_count : 1;
    if (!anim->frame || !parts || source->kind == ANIMATION_RESOURCE_HMD && (!anim->parts || source->part_count < 0))
    {
        abort();
    }
    if (source->kind == ANIMATION_RESOURCE_HMD && (!anim->master || !anim->master->res || (uint32)anim->master->res->part_count < parts))
    {
        abort();
    }
    if (parts > model->capacity)
    {
        if ((uint64)parts * sizeof(*model->poses) > (size_t)-1)
        {
            abort();
        }
        HD_HISTORY *poses = realloc(model->poses, parts * sizeof(*poses));
        if (!poses)
        {
            abort();
        }
        memset(poses + model->capacity, 0, (parts - model->capacity) * sizeof(*poses));
        model->poses = poses;
        if ((uint64)parts * sizeof(*model->joints) > (size_t)-1)
        {
            abort();
        }
        HD_JOINT *joints = realloc(model->joints, parts * sizeof(*joints));
        if (!joints)
        {
            abort();
        }
        memset(joints + model->capacity, 0, (parts - model->capacity) * sizeof(*joints));
        model->joints = joints;
        HD_LIGHT_HISTORY *lights = realloc(model->lights, parts * sizeof(*lights));
        if (!lights)
        {
            abort();
        }
        memset(lights + model->capacity, 0, (parts - model->capacity) * sizeof(*lights));
        model->lights = lights;
        model->capacity = parts;
    }
    const HD_HISTORY *previous = &model->poses[0];
    model->seed = source_changed || !anim->frame->render.ready || !previous->ready || previous->epoch != snapshot_epoch || (previous->tick != model_tick && model_tick - previous->tick != 1);
    for (uint32 part = 0; part < parts; ++part)
    {
        const FRAME *frame = source->kind == ANIMATION_RESOURCE_HMD ? anim->parts[part] : anim->frame;
        if (!frame)
        {
            abort();
        }
        if (!anim->frame->render.ready || source_changed)
        {
            model->poses[part].ready = 0;
            model->lights[part].ready = 0;
        }
        hd_history_push(&model->poses[part], &frame->world, model_tick, snapshot_epoch);
    }
    model->animation = anim;
    model->source = source;
    model->geometry = hd_geometry(source);
    model->device_geometry = source != device_source ? hd_geometry(device_source) : NULL;
    model->version = source->geometry_version;
    model->root = anim->frame;
    model->caster = source->kind != ANIMATION_RESOURCE_EMD && hd_shadow_character(anim);
    model->group = NULL;
    if (hd_native() && source->kind == ANIMATION_RESOURCE_EMD)
    {
        uint32 occurrence = 0;
        for (uint32 i = 0; i < models->count; ++i)
        {
            const HD_MODEL *prior = &models->models[models->order[i]];
            occurrence += prior->animation == anim && prior->root == anim->frame && prior->geometry == model->geometry;
        }
        model->group = hd_world_group(anim, anim->frame, model->geometry, occurrence);
    }

    model->parts = parts;
    model->stamp = model_tick;
    model->pass = pass;
    model->mode = mode;
    model->style = source->kind == ANIMATION_RESOURCE_GMD ? (uint8)mode : anim->flags[1];
    model->flags = anim->flags[2];
    model->extra = 0;
    model->anchor = NULL;
    model->trail = 0;
    hd_history_push(&anim->frame->render, &anim->frame->world, model_tick, snapshot_epoch);
    hd_joint_capture(model);
    model->damage_count = 0;
    if (source->kind == ANIMATION_RESOURCE_EMD && source->sector_count > model->sector_capacity)
    {
        uint32 capacity = source->sector_count;
        if ((uint64)capacity * sizeof(*model->sectors) > (size_t)-1)
        {
            abort();
        }
        HD_SECTOR *sectors = realloc(model->sectors, capacity * sizeof(*sectors));
        if (!sectors)
        {
            abort();
        }
        memset(sectors + model->sector_capacity, 0, (capacity - model->sector_capacity) * sizeof(*sectors));
        model->sectors = sectors;
        model->sector_capacity = capacity;
    }
    if (source_changed && model->sector_capacity)
    {
        memset(model->sectors, 0, model->sector_capacity * sizeof(*model->sectors));
    }
    active_model = model;
    active_models = models;
    active_slot = slot;
    if (source->kind == ANIMATION_RESOURCE_GMD)
    {
        hd_light(0);
    }
    if (models->count == models->order_capacity)
    {
        uint64 capacity = models->order_capacity ? (uint64)models->order_capacity * 2 : 64;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*models->order))
        {
            abort();
        }
        uint32 *order = realloc(models->order, (size_t)capacity * sizeof(*order));
        if (!order)
        {
            abort();
        }
        models->order = order;
        models->order_capacity = (uint32)capacity;
    }
    models->order[models->count++] = slot;
}

void hd_infrared_reset(void)
{
    for (uint32 idx = 0; idx < INFRARED_RING_COUNT; ++idx)
    {
        free(infrared_frames[idx].samples);
        infrared_frames[idx] = (HD_IR_FRAME){0};
    }
    active_infrared = NULL;
}

typedef struct
{
    VID_RECT area, clear_area;
    uint32 first, count;
    CVECTOR clear;
    uint16 flags;
    float shadow[48];
    uint32 caster_first, caster_count;
} HD_DRAW;

typedef struct
{
    uint32 first, count, material;
    float uniforms[20];
    uint8 screen;
    struct HD_MESH *geometry;
    uint32 merge;
} HD_BATCH;

enum
{
    HD_SHADOW_SIZE = 1024,
    HD_SHADOW_CASCADES = 1
};

typedef struct
{
    HD_CACHE *geometry;
    uint32 base;
} HD_SHADOW_CASTER;

static VID_TARGET *shadow_target;
static VID_SHADER *shadow_shader;
static VID_MATERIAL *shadow_material;
static HD_SHADOW_CASTER *shadow_casters;
static uint32 shadow_capacity, shadow_count, shadow_layers;
uint32 hd_shadow_caster_count, hd_shadow_layer_count;

static VID_SHADER *preview_shader;
static VID_TEXTURE *preview_vram;
static VID_TEXTURE *atlas_texture;
static uint64 atlas_revision;
static uint32 atlas_height;
static VID_MATERIAL *preview_materials[36];
static VID_SHADER *effect_shader, *effect_model_shader;
static VID_SHADER *ui_shader;
static VID_GEOMETRY *preview_mesh;
static VID_TARGET *preview_target;
#if defined(_DEBUG)
static VID_SAMPLE *preview_samples[9];
static uint8 preview_probe;
#endif
static uint32 preview_rows[GPU_VRAM_HEIGHT];
static uint32 preview_vram_ready;
static uint32 preview_capacity;
static uint32 preview_used;
static MATRIXF *preview_matrices;
static HD_LIGHT *preview_lights;
static uint32 preview_matrix_capacity;
static HD_DRAW *preview_draws;
static uint32 preview_draw_capacity;
static HD_BATCH *preview_batches;
static uint32 preview_batch_count, preview_batch_capacity, preview_batch_start;
static const HD_MODEL *preview_prepared;
static VID_SHADER *model_shader;
static VID_TEXTURE *model_parameters;
static VID_MATERIAL *model_materials[13];

typedef struct
{
    const HD_ORDER *order;
    float depth;
    uint32 serial;
} HD_BLEND_ORDER;

static HD_BLEND_ORDER *blend_order;
static uint32 blend_capacity;

static float *model_values;
static uint32 model_value_count, model_value_capacity, model_texture_rows;
static uint32 *model_bases;
static uint32 model_base_capacity, model_vertices;
static uint32 emd_vertices;
uint32 hd_preview_pixels[9];
uint32 hd_preview_vertices;
uint32 hd_preview_draws;
uint64 hd_preview_shader_draws;
static uint64 shader_draw_total;
uint32 hd_preview_kind_counts[3];
uint32 hd_preview_ordered_faces;
uint64 hd_preview_semi_faces;
uint32 hd_material_pixels[24], hd_material_failures, hd_material_checked;
uint32 hd_ui_vertices;
uint32 hd_effect_vertices;
uint32 hd_ui_probe_pixels[32], hd_ui_probe_checked, hd_ui_probe_failures;
uint32 hd_effect_probe_pixels[31], hd_effect_probe_checked, hd_effect_probe_failures;
uint32 hd_emd_probe_pixels[6], hd_emd_probe_checked, hd_emd_probe_failures;
uint32 hd_model_probe_checked, hd_model_probe_failures, hd_model_probe_pixels[8];

static const char ui_vertex[] = "uniform vec4 uDraw[5];"
                                "layout(location=0)in vec4 aPos;layout(location=1)in vec2 aUV;layout(location=2)in vec4 aColor;"
                                "layout(location=4)in float aAlpha;layout(location=5)in uvec4 aTex;layout(location=6)in uvec2 aRect;"
                                "out vec2 vUV;out vec4 vColor;out float vDepth;out vec2 vFog;flat out uvec4 vTex;flat out uvec2 vRect;out vec2 vSource;"
                                "void main(){gl_Position=aPos;gl_Position.x=aPos.x*uDraw[4].x+uDraw[4].y;vUV=aUV;vColor=vec4(aColor.rgb/128.0,aAlpha);vTex=aTex;vRect=aRect;vDepth=0.0;vFog=vec2(0.0);"
                                "vSource=uDraw[3].xy+vec2((aPos.x+1.0)*0.5,(1.0-aPos.y)*0.5)*uDraw[3].zw;}";

static const char ui_fragment[] = "uniform vec4 uDraw[5];"
                                  "flat in uvec4 vTex;flat in uvec2 vRect;in vec2 vSource;"
                                  "uint vidPsxWord(ivec2 p){uvec4 c=uvec4(floor(texelFetch(uTex,p,0)*vec4(31.0,31.0,31.0,1.0)+0.5));"
                                  "return c.r|(c.g<<5)|(c.b<<10)|(c.a<<15);}"
                                  "\n#define VID_PSX_DECODE hdUiDecode\nuint hdUiDecode(uint page,uint clut,ivec2 p);\n" VID_PSX_SAMPLING_GLSL "uint hdUiDecode(uint page,uint clut,ivec2 p){return (uint(uDraw[2].x)&64u)!=0u?vidPsxWord(p&ivec2(1023,511)):vidPsxDecode(page,clut,p);}"
                                  "void main(){if(any(lessThan(vSource,uDraw[0].xy))||any(greaterThanEqual(vSource,uDraw[0].zw)))discard;"
                                  "uint flags=uint(uDraw[2].x);vec3 rgb=vColor.rgb*(128.0/255.0);float alpha=vColor.a;"
                                  "if((flags&64u)!=0u){ivec4 region=ivec4(ivec2(uDraw[2].zw),ivec2(uDraw[4].zw-uDraw[2].zw)+ivec2(1));uint word;"
                                  "vec4 c=vidPsxSample(vUV-vec2(region.xy),vTex.x,vTex.y,region,0u,0u,true,true,word);outColor=vec4(c.rgb,vColor.a);return;}"
                                  "if((flags&4u)!=0u){ivec2 p=ivec2(floor(vUV));ivec2 mask=ivec2(uDraw[1].xy);"
                                  "if((flags&32u)!=0u){ivec2 lo=(flags&128u)!=0u?ivec2(int(vRect.x&255u),int(vRect.x>>8)):ivec2(uDraw[2].zw);ivec2 hi=(flags&128u)!=0u?ivec2(int(vRect.y&255u),int(vRect.y>>8)):ivec2(uDraw[4].zw);p=clamp(p,lo,hi);}p=(p&~mask)|(ivec2(uDraw[1].zw)&mask);uint word=vidPsxDecode(vTex.x,vTex.y,p);"
                                  "uint mode=uint(uDraw[2].y);vec4 c=vidPsxColor(word,mode>=3u?0u:mode,false);if(c.a==0.0)discard;"
                                  "rgb=(flags&1u)!=0u?c.rgb:c.rgb*vColor.rgb;if(mode==3u&&(word&32768u)!=0u)alpha*=0.5;if(mode==4u){rgb=clamp(rgb,0.0,1.0);if((word&32768u)!=0u){if(((vTex.x>>5)&3u)==3u)rgb*=0.25;alpha=0.0;}}}outColor=vec4(clamp(rgb,0.0,1.0),alpha);}";

static const char preview_vertex[] = "uniform vec4 uDraw[12];layout(location=0) in vec4 aPos; layout(location=1) in vec2 aUV;"
                                     "layout(location=2) in vec4 aColor; layout(location=4) in float aAlpha; layout(location=5) in uvec4 aTex;layout(location=6)in uvec2 aRect;\n"
                                     "out vec2 vUV; out vec4 vColor; out float vDepth; out vec2 vFog; flat out uvec4 vTex;flat out uvec2 vRect;out vec3 vShadowPoint;\n"
                                     "void main(){gl_Position=aPos;vUV=aUV;vColor=vec4(aColor.rgb/128.0,aAlpha);vDepth=0.0;vFog=vec2(0.0);vTex=aTex;vRect=aRect;vShadowPoint=vec3(0.0);if(uDraw[9].y>0.0)vShadowPoint=vec3((aPos.x-aPos.w*uDraw[11].z)/uDraw[11].x,-(aPos.y-aPos.w*uDraw[11].w)/uDraw[11].y,aPos.w);}\n";

#define HD_SHADOW_FRAGMENT \
    "uniform highp sampler2DArrayShadow uAux1;uniform vec4 uDraw[12];in vec3 vShadowPoint;" VID_SHADOW_SAMPLING_GLSL "vec3 hdShadowCoord(int row){vec4 p=vec4(vShadowPoint,1.0);return vec3(dot(uDraw[row],p),dot(uDraw[row+1],p),dot(uDraw[row+2],p))*0.5+0.5;}" \
    "float hdShadowEdge(vec3 p){return min(min(p.x,p.y),min(1.0-p.x,1.0-p.y));}" \
    "float hdShadowSample(vec3 p,vec2 gradient,float layer){vec2 texel=vec2(1.0/1024.0);float edge=hdShadowEdge(p);" \
    "if(p.z<=0.0||p.z>=1.0||edge<=2.0*texel.x)return 1.0;p.z-=0.5*texel.x+2.0*dot(abs(gradient),texel);" \
    "return mix(1.0,vidShadowTent3Array(uAux1,p,layer,texel,gradient),smoothstep(2.0*texel.x,16.0*texel.x,edge));}" \
    "float hdShadowVisibility(){vec3 p=hdShadowCoord(3);vec2 gradient=vidShadowGradient(dFdx(p),dFdy(p));" \
    "if(uDraw[9].y==0.0||(vTex.w&4u)==0u)return 1.0;return hdShadowSample(p,gradient,uDraw[9].x);}" \
    "vec3 hdShadowColor(vec3 color,vec3 light,float visibility){" \
    "return clamp(color*light,0.0,1.0)*mix(uDraw[10].rgb,vec3(1.0),visibility);}"

#define HD_ATLAS_FRAGMENT \
    "uniform highp sampler2D uAux2;ivec4 hdAtlasRegion(vec2 uv,uvec2 list){ivec2 pixel=ivec2(floor(uv));ivec2 lo=ivec2(0),hi=ivec2(255);bool found=false;" \
    "if(list.x==0u)return ivec4(pixel,ivec2(1));int key=int(list.x)-1;uvec2 span=uvec2(texelFetch(uAux2,ivec2(key%128,key/128),0).xy);" \
    "for(uint i=0u;i<span.y;++i){int index=int(span.x+i);ivec4 r=ivec4(texelFetch(uAux2,ivec2(index%128,index/128),0));" \
    "if(all(greaterThanEqual(pixel,r.xy))&&all(lessThan(pixel,r.xy+r.zw))){lo=max(lo,r.xy);hi=min(hi,r.xy+r.zw-ivec2(1));found=true;}}" \
    "return found?ivec4(lo,hi-lo+ivec2(1)):ivec4(pixel,ivec2(1));}"

static const char preview_fragment[] = "flat in uvec4 vTex;flat in uvec2 vRect;\n"
                                       "uint vidPsxWord(ivec2 p){uvec4 c=uvec4(floor(texelFetch(uTex,p,0)*vec4(31.0,31.0,31.0,1.0)+0.5));"
                                       "return c.r|(c.g<<5)|(c.b<<10)|(c.a<<15);}\n" VID_PSX_SAMPLING_GLSL HD_SHADOW_FRAGMENT HD_ATLAS_FRAGMENT "void main(){float visibility=hdShadowVisibility();if((vTex.w&1u)!=0u){outColor=vec4(hdShadowColor(vec3(1.0),vColor.rgb*(128.0/255.0),visibility),vColor.a);return;}uint word;bool filtered=(vTex.w&2u)!=0u;ivec4 region=filtered?ivec4(int(vRect.x&255u),int(vRect.x>>8),int(vRect.y&255u)+1,int(vRect.y>>8)+1):ivec4(0,0,256,256);if((vTex.w&8u)!=0u)region=hdAtlasRegion(vUV,vRect);vec4 c=vidPsxSample(vUV-vec2(region.xy),vTex.x,vTex.y,region,filtered?0u:3u,vTex.z,filtered,false,word);"
                                       "if(c.a==0.0)discard;if(filtered&&vTex.z==2u&&((vTex.x>>5)&3u)!=0u)c.rgb=vidPsxFilterAdditive(vUV-vec2(region.xy),vTex.x,vTex.y,region,0u,vTex.z);outColor=vec4(hdShadowColor(c.rgb,vColor.rgb,visibility),vColor.a);}\n";

static const char effect_fragment[] = "flat in uvec4 vTex;flat in uvec2 vRect;"
                                      "uint vidPsxWord(ivec2 p){uvec4 c=uvec4(floor(texelFetch(uTex,p,0)*vec4(31.0,31.0,31.0,1.0)+0.5));return c.r|(c.g<<5)|(c.b<<10)|(c.a<<15);}" VID_PSX_SAMPLING_GLSL HD_ATLAS_FRAGMENT "void main(){if((vTex.w&1u)!=0u){outColor=vec4(vColor.rgb*(128.0/255.0),vColor.a);return;}"
                                      "bool filtered=(vTex.w&2u)!=0u;ivec4 region=filtered?ivec4(int(vRect.x&255u),int(vRect.x>>8),int(vRect.y&255u)+1,int(vRect.y>>8)+1):ivec4(0,0,256,256);if((vTex.w&8u)!=0u)region=hdAtlasRegion(vUV,vRect);"
                                      "vec2 uv=vUV-vec2(region.xy);uint repeatAxes=filtered?0u:3u;vec4 c;"
                                      "if(filtered){vec2 p=uv-0.5;ivec2 b=ivec2(floor(p));vec2 f=fract(p);"
                                      "c=mix(mix(vidPsxTap(b,vTex.x,vTex.y,region,repeatAxes,vTex.z,false),vidPsxTap(b+ivec2(1,0),vTex.x,vTex.y,region,repeatAxes,vTex.z,false),f.x),"
                                      "mix(vidPsxTap(b+ivec2(0,1),vTex.x,vTex.y,region,repeatAxes,vTex.z,false),vidPsxTap(b+ivec2(1,1),vTex.x,vTex.y,region,repeatAxes,vTex.z,false),f.x),f.y);"
                                      "}else{c=vidPsxTap(ivec2(floor(uv)),vTex.x,vTex.y,region,repeatAxes,vTex.z,false);}"
                                      "vec3 color=c.a>0.0?c.rgb/c.a:vec3(0.0);outColor=vec4(clamp(color*vColor.rgb,0.0,1.0),c.a*vColor.a);}";

// source bones and normals stay compact; render-only parameters change per presentation
static const char model_vertex[] = "uniform vec4 uDraw[12];uniform highp sampler2D uAux0;"
                                   "layout(location=0)in vec4 aPos;layout(location=1)in vec2 aUV;"
                                   "layout(location=3)in vec4 aNormal;layout(location=4)in vec4 aExtra;layout(location=5)in uvec4 aTex;layout(location=6)in uvec2 aSource;"
                                   "out vec2 vUV;out vec4 vColor;out float vDepth;out vec2 vFog;flat out uvec4 vTex;flat out uvec2 vRect;out vec3 vShadowPoint;"
                                   "vec4 parameter(int i){return texelFetch(uAux0,ivec2(i%128,i/128),0);}"
                                   "void main(){bool emd=int(uDraw[1].w)==2;int base=int(uDraw[1].x);if(emd&&uDraw[2].z!=0.0)base=int(parameter(base+int(aExtra.x)).x);"
                                   "int p=base+int(aPos.w)*11;vec4 local=vec4(aPos.xyz,1.0);"
                                   "vec3 point=vec3(dot(parameter(p),local),dot(parameter(p+1),local),dot(parameter(p+2),local));"
                                   "gl_Position=vec4(point.x*uDraw[0].x+point.z*uDraw[0].z,-point.y*uDraw[0].y+point.z*uDraw[0].w,"
                                   "point.z*(65536.0/65534.0)-(131070.0/65534.0),point.z);"
                                   "bool unlit=false;vec3 color;"
                                   "if(emd){int sector=base+3+int(aTex.w)*2;vec4 fog=parameter(sector);"
                                   "color=parameter(int(fog.x)+int(aSource.x)).xyz;float distance=clamp(point.z,0.0,65535.0)*0.75-fog.z;float blend=distance*fog.w;"
                                   "if(distance>0.0&&blend<5377.0&&fog.w>0.0)color=clamp(color+(parameter(sector+1).xyz-color)*(blend/4096.0),0.0,255.0);"
                                   "if(uDraw[2].y!=0.0)gl_Position.z=gl_Position.w*0.9999;"
                                   "}else{bool shaded=(aTex.z&1u)!=0u;bool gmd=int(uDraw[1].w)==0;"
                                   "unlit=gmd&&(aTex.w==0u||(int(uDraw[1].z)&128)!=0);"
                                   "int n=base+(shaded?int(aNormal.w):int(uDraw[1].y)-1)*11;color=parameter(n+9).xyz;"
                                   "if(!unlit){vec3 normal=shaded?aNormal.xyz/4096.0:vec3(4095.0,0.0,4095.0)/4096.0;"
                                   "vec3 direction=clamp(vec3(dot(parameter(n+3).xyz,normal),dot(parameter(n+4).xyz,normal),dot(parameter(n+5).xyz,normal)),0.0,32767.0/4096.0);"
                                   "vec3 light=clamp(parameter(n+10).xyz+vec3(dot(parameter(n+6).xyz,direction),dot(parameter(n+7).xyz,direction),dot(parameter(n+8).xyz,direction)),0.0,32767.0/4096.0);color=clamp(color*light,0.0,255.0);}"
                                   "if(!gmd&&shaded){for(int i=0;i<10;++i){if(i>=int(uDraw[2].y))break;uvec2 damage=uvec2(parameter(int(uDraw[2].z)+i).xy);if(all(equal(damage,aSource)))color.yz=vec2(0.0);}}}"
                                   "uint page=aTex.x;if(unlit)page=(page&~96u)|32u;uint blend=(page>>5)&3u;"
                                   "float alpha=int(uDraw[2].x)!=2?1.0:blend==0u?0.5:blend==3u?0.25:1.0;"
                                   "vColor=vec4(floor(clamp(color,0.0,255.0))/128.0,alpha);vUV=aUV*0.5;vTex=uvec4(page,aTex.y,uint(uDraw[2].x),(aExtra.w!=0.0?2u:0u)|(uint(aExtra.w)>1u?8u:0u));vRect=uvec2(aExtra.yz);vDepth=0.0;vFog=vec2(0.0);vShadowPoint=point;if(uDraw[2].w!=0.0)vTex.w|=4u;} ";

static const char shadow_vertex[] = "layout(location=0)in vec4 aPos;layout(location=1)in vec2 aUV;layout(location=5)in uvec4 aTex;"
                                    "uniform highp sampler2D uAux0;uniform vec4 uDraw[4];out vec2 vUV;out vec4 vColor;out float vDepth;out vec2 vFog;flat out uvec4 vTex;"
                                    "vec4 parameter(int i){return texelFetch(uAux0,ivec2(i%128,i/128),0);}"
                                    "void main(){int base=int(uDraw[3].x)+int(aPos.w)*11;vec4 p=vec4(aPos.xyz,1.0);"
                                    "vec4 camera=vec4(dot(parameter(base),p),dot(parameter(base+1),p),dot(parameter(base+2),p),1.0);"
                                    "gl_Position=vec4(dot(uDraw[0],camera),dot(uDraw[1],camera),dot(uDraw[2],camera),1.0);vUV=aUV*0.5;vTex=aTex;vColor=vec4(1.0);vDepth=0.0;vFog=vec2(0.0);}";

static const char shadow_fragment[] = "flat in uvec4 vTex;uint vidPsxWord(ivec2 p){uvec4 c=uvec4(floor(texelFetch(uTex,p,0)*vec4(31.0,31.0,31.0,1.0)+0.5));"
                                      "return c.r|(c.g<<5)|(c.b<<10)|(c.a<<15);}" VID_PSX_SAMPLING_GLSL "void main(){if(vidPsxDecode(vTex.x,vTex.y,ivec2(floor(vUV)))==0u)discard;outColor=vec4(0.0);}";

static void hd_infrared_view(HD_IR_FRAME *frame, const VIEW *view)
{
    hd_camera_history(&frame->camera, view, model_tick, snapshot_epoch);
    frame->view = (HD_VIEW){
        .screen = view->sdk_view.view, .area = *view->rect, .projection = (float)view->projection, .previous_projection = frame->view.ready ? frame->view.projection : (float)view->projection, .center = {(float)gs_projection_center()[0], (float)gs_projection_center()[1]},
                          .ready = 1
    };
    if (frame->view.area.y >= (sint16)display_configuration.height)
    {
        frame->view.area.y -= (sint16)display_configuration.height;
    }
    frame->owner = view;
    frame->tick = model_tick;
    frame->epoch = snapshot_epoch;
}

void hd_infrared_begin(const VIEW *view, uint32 index)
{
    if (!hd_native())
    {
        return;
    }
    if (!view || !view->frame || !view->rect || index >= INFRARED_RING_COUNT)
    {
        abort();
    }
    HD_IR_FRAME *frame = &infrared_frames[index];
    const HD_IR_FRAME *previous = &infrared_frames[(index + INFRARED_RING_COUNT - 1) % INFRARED_RING_COUNT];
    uint8 consecutive = previous->owner == view && previous->epoch == snapshot_epoch && previous->tick + 1 == model_tick;
    frame->camera = consecutive ? previous->camera : (HD_HISTORY){0};
    frame->view = consecutive ? previous->view : (HD_VIEW){0};
    frame->count = 0;
    hd_infrared_view(frame, view);
    active_infrared = frame;
}

static void hd_infrared_record(HD_MODELS *models, const HD_IR_FRAME *frame, const HD_IR_SAMPLE *sample, uint32 color, uint8 retiring, const uint32 *tag)
{
    if (models->infrared_count == models->infrared_capacity)
    {
        uint64 capacity = models->infrared_capacity ? (uint64)models->infrared_capacity * 2 : 128;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*models->infrared))
        {
            abort();
        }
        HD_IR_DRAW *data = realloc(models->infrared, (size_t)capacity * sizeof(*data));
        if (!data)
        {
            abort();
        }
        models->infrared = data;
        models->infrared_capacity = (uint32)capacity;
    }
    uint32 index = models->infrared_count++;
    HD_IR_DRAW *draw = &models->infrared[index];
    *draw = (HD_IR_DRAW){
        .effect = {.history = sample->history, .cull = 1, .semi = (color >> 25) & 1},
          .camera = frame->camera, .view = frame->view, .retiring = retiring
    };
    draw->effect.history.previous_color = draw->effect.history.color = (CVECTOR){(uint8)color, (uint8)(color >> 8), (uint8)(color >> 16), 0};
    if (retiring)
    {
        // keep the final completed screen sample while its tail disappears
        memcpy(draw->effect.history.previous, draw->effect.history.current, sizeof(draw->effect.history.previous));
        draw->camera.previous = draw->camera.current;
        draw->view.previous_projection = draw->view.projection;
    }
    hd_packet_add(models, (HD_ORDER){.face = index, .screen = 5}, tag);
}

static void hd_infrared_current(const VIEW *view, const HD_MODEL *model, const HD_TRIANGLE *triangle, float depth, const uint32 *tag)
{
    HD_IR_FRAME temporary = {0};
    const HD_IR_FRAME *frame = active_infrared;
    if (!frame || frame->owner != view || frame->tick != model_tick || frame->epoch != snapshot_epoch)
    {
        temporary.camera = view->frame->render;
        temporary.view = view->render;
        hd_infrared_view(&temporary, view);
        frame = &temporary;
    }
    HD_IR_SAMPLE sample = {
        .depth = depth, .history = {.ready = 1, .tick = model_tick, .epoch = snapshot_epoch}
    };
    for (uint32 vertex = 0; vertex < 3; ++vertex)
    {
        const SVECTOR *source = &triangle->positions[vertex];
        VECTORF point = {source->vx, source->vy, source->vz};
        MATRIXF world;
        hd_history_matrix(&model->poses[triangle->part[vertex]], 0, &world);
        RotTransf(&world, &point, &sample.history.previous[vertex]);
        hd_history_matrix(&model->poses[triangle->part[vertex]], 1, &world);
        RotTransf(&world, &point, &sample.history.current[vertex]);
    }
    if (model->extra ? model->trail : hmd_submission.infrared)
    {
        HD_IR_FRAME *target = active_infrared;
        if (!target || target != frame)
        {
            abort();
        }
        if (target->count == target->capacity)
        {
            uint64 capacity = target->capacity ? (uint64)target->capacity * 2 : 128;
            if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*target->samples))
            {
                abort();
            }
            HD_IR_SAMPLE *data = realloc(target->samples, (size_t)capacity * sizeof(*data));
            if (!data)
            {
                abort();
            }
            target->samples = data;
            target->capacity = (uint32)capacity;
        }
        target->samples[target->count++] = sample;
    }
    hd_infrared_record(active_models, frame, &sample, triangle->shaded ? 0x2200FF48 : 0x2000FF48, 0, tag);
    ++hd_infrared_counts[0];
}

void hd_infrared_trails(uint32 next, const uint32 colors[3])
{
    if (next >= INFRARED_RING_COUNT)
    {
        abort();
    }
    GsNativeOT *ordering = render_view_ordering(render_frame.present_index);
    uint32 *cursor = GsGetWorkBase();
    for (uint32 trail = 0; trail < 4; ++trail)
    {
        uint32 index = (next + trail) % INFRARED_RING_COUNT;
        const HD_IR_FRAME *frame = &infrared_frames[index];
        if (!frame->owner || frame->epoch != snapshot_epoch || !frame->count)
        {
            continue;
        }
        HD_MODELS *models = hd_models_acquire(frame->owner);
        for (uint32 face = 0; face < frame->count; ++face)
        {
            const HD_IR_SAMPLE *sample = &frame->samples[face];
            float depth = sample->depth - 8.0f * (trail ? trail : 4);
            if (depth < 4)
            {
                depth = 4;
            }
            if (depth >= 8189)
            {
                continue;
            }
            hd_anchor(cursor, ordering, (uint32)depth / 4);
            hd_infrared_record(models, frame, sample, colors[trail ? trail - 1 : 0], !trail, cursor);
            ++hd_infrared_counts[1];
            ++cursor;
        }
    }
    GsSetWorkBase(cursor);
}

static uint16 hd_triangle_page(const HD_MODEL *model, const HD_TRIANGLE *triangle)
{
    if (model->source->kind == ANIMATION_RESOURCE_GMD && (!triangle->kind || model->style & 128))
    {
        return (triangle->page & ~0x60) | 0x20;
    }
    return triangle->page;
}

uint32 hd_native_counts[3];

void hd_anchor(uint32 *tag, GsNativeOT *ordering, uint32 depth)
{
    if (!ordering || !ordering->org || depth >= ordering->count)
    {
        abort();
    }
    render_packet_require_output(tag, sizeof(*tag));
    *tag = ordering->org[depth] & 0xFFFFFF;
    ordering->org[depth] = gpu_packet_link((uintptr)tag);
}

void hd_sprite(const VIEW *view, const GsSPRITE *sprite, GsNativeOT *ordering, uint32 depth)
{
    uint32 *cursor = GsGetWorkBase();
    uint8 fast = (uint8)view->ordinal == 1;
    if (!fast)
    {
        render_packet_require_output(cursor, 8);
        hd_anchor(cursor, ordering, depth);
        cursor[0] |= 0x01000000;
        cursor[1] = 0xE1000200;
        cursor += 2;
    }
    uint32 flags = sprite->attribute;
    if (!(flags & 0x80000000) && sprite->w && sprite->h)
    {
        uint8 simple = fast || (flags & 0x08000000) || (sprite->scalex == 4096 && sprite->scaley == 4096 && !sprite->rotate && !(flags & 0x00C00000));
        render_packet_require_output(cursor, simple ? 8 : 4);
        hd_anchor(cursor, ordering, depth);
        if (simple)
        {
            cursor[0] |= 0x01000000;
            cursor[1] = 0xE1000200 | (sprite->tpage & 31) | ((flags >> 17) & 0x180) | ((flags >> 23) & 0x60);
        }
        cursor += simple ? 2 : 1;
    }
    GsSetWorkBase(cursor);
}

void hd_terrain(GsNativeOT *ordering, sint32 origin, uint32 sector, uint32 face, uint8 count, uint32 depth)
{
    RENDER_OT_TARGET target = {ordering, origin};
    uint32 *bucket = render_ordering_slot(&target, depth & 0xFFFC);
    uint32 *cursor = GsGetWorkBase();
    render_packet_require_output(cursor, sizeof(*cursor));
    *cursor = *bucket & 0xFFFFFF;
    *bucket = gpu_packet_link((uintptr)cursor);
    hd_emd_packet(cursor, sector, face, count);
    GsSetWorkBase(cursor + 1);
    ++hd_native_counts[2];
}

void hd_fog(const SVECTOR *vertices, const uint32 *colors, const uint32 *indices, uint32 vertex_count, uint32 polygon_count, uint32 *head)
{
    uint32 *cursor = GsGetWorkBase();
    for (uint32 face = 0; face < polygon_count; ++face)
    {
        SVECTOR points[4];
        uint32 rgb[4];
        for (uint32 vertex = 0; vertex < 4; ++vertex)
        {
            uint32 idx = indices[face] >> (vertex * 8) & 255;
            if (idx >= vertex_count)
            {
                abort();
            }
            points[vertex] = vertices[idx];
            rgb[vertex] = colors[idx];
        }
        render_packet_require_output(cursor, sizeof(*cursor));
        *cursor = *head & 0xFFFFFF;
        *head = gpu_packet_link((uintptr)cursor);
        hd_fog_quad(face, points, rgb, cursor);
        ++cursor;
    }
    GsSetWorkBase(cursor);
}

static float hd_mesh_depth(const HD_TRIANGLE *triangle, const HD_MODEL *model, const MATRIXF *camera)
{
    float depth = 0.0f;
    for (uint32 vertex = 0; vertex < 3; ++vertex)
    {
        uint32 part = triangle->part[vertex];
        if (part >= model->parts)
        {
            abort();
        }
        MATRIXF world, transform;
        hd_history_matrix(&model->poses[part], 1.0f, &world);
        CompMatrixf(camera, &world, &transform);
        const SVECTOR *position = &triangle->positions[vertex];
        VECTORF local = {position->vx, position->vy, position->vz}, point;
        RotTransf(&transform, &local, &point);
        depth += hd_clamp(point.vz, 65535.0f);
    }
    return depth * 0.25f;
}

static sint32 hd_mesh_bucket(const HD_TRIANGLE *triangle, const HD_MODEL *model, const MATRIXF *camera, sint32 origin, uint32 count)
{
    float depth = hd_mesh_depth(triangle, model, camera);
    if (model->source->kind == ANIMATION_RESOURCE_HMD)
    {
        depth = hd_clamp(depth, 8184.0f) - (uint16)model->mode;
    }
    sint64 bucket = origin + (sint64)floorf(depth * 0.25f);
    if (bucket < 0)
    {
        return 0;
    }
    return bucket < count ? (sint32)bucket : (sint32)count - 1;
}

void hd_mesh(const VIEW *view, GsNativeOT *ordering, sint32 origin)
{
    if (!active_model || !view || !view->frame || !ordering || !ordering->org || !ordering->count)
    {
        abort();
    }
    HD_HISTORY pose = {0};
    MATRIXF camera;
    hd_camera_history(&pose, view, model_tick, snapshot_epoch);
    hd_camera_matrix(&pose, &view->sdk_view.view, 1.0f, &camera);
    const HD_MODEL *model = active_model;
    const HD_CACHE *cache = model->geometry;
    uint32 *cursor = GsGetWorkBase();
    if (model->device_geometry && !model->extra)
    {
        // keep the original small mesh's ordered page effects without rendering it
        const HD_CACHE *device = model->device_geometry;
        for (uint32 face = 0; face < device->count; ++face)
        {
            const HD_TRIANGLE *triangle = &device->triangles[face];
            sint32 bucket = hd_mesh_bucket(triangle, model, &camera, origin, ordering->count);
            render_packet_require_output(cursor, sizeof(*cursor));
            *cursor = ordering->org[bucket] & 0xFFFFFF;
            ordering->org[bucket] = gpu_packet_link((uintptr)cursor);
            HD_PACKET *packet = hd_packet_add(active_models, (HD_ORDER){.screen = 6}, cursor);
            packet->raster_page = 0x10000 | triangle->page;
            ++cursor;
        }
    }
    if (model->device_geometry)
    {
        active_model->damage_count = 0;
        const ANIMATION_BINDING_CACHE *bindings = model->source->bindings;
        for (sint32 entry = 0; bindings && entry < bindings->count; ++entry)
        {
            const ANIMATION_BINDING *binding = &bindings->entries[entry];
            if (binding->owner != model->animation)
            {
                continue;
            }
            for (sint32 damage = 0; damage < binding->damage_count; ++damage)
            {
                if (binding->damage[damage].res == model->source)
                {
                    hd_damage(binding->damage[damage].file_offset);
                }
            }
            break;
        }
    }
    for (uint32 face = 0; face < cache->count; ++face)
    {
        const HD_TRIANGLE *triangle = &cache->triangles[face];
        if (model->source->kind == ANIMATION_RESOURCE_GMD && ((!triangle->kind && !(model->flags & 16)) || (triangle->kind == 1 && model->flags & 128)))
        {
            continue;
        }
        sint32 bucket = hd_mesh_bucket(triangle, model, &camera, origin, ordering->count);
        render_packet_require_output(cursor, sizeof(*cursor));
        // retain source ordering among world, effects and UI without a raster command
        *cursor = ordering->org[bucket] & 0xFFFFFF;
        ordering->org[bucket] = gpu_packet_link((uintptr)cursor);
        if (model->source->kind == ANIMATION_RESOURCE_HMD && (model->mode >> 16 & 16))
        {
            hd_infrared_current(view, model, triangle, hd_clamp(hd_mesh_depth(triangle, model, &camera), 8184), cursor);
        }
        else
        {
            HD_PACKET *packet = hd_packet_add(active_models, (HD_ORDER){active_slot, triangle->face, 0}, cursor);
            packet->raster_page = model->extra || model->device_geometry ? 0 : 0x10000 | hd_triangle_page(model, triangle);
        }
        ++cursor;
        ++hd_native_counts[1];
    }
    GsSetWorkBase(cursor);
    ++hd_native_counts[0];
}

void hd_emd_target(GsNativeOT *ordering, sint32 origin)
{
    if (!hd_native() || !active_model || active_model->source->kind != ANIMATION_RESOURCE_EMD || !ordering || !ordering->org || !ordering->count)
    {
        abort();
    }
    active_emd_ordering = ordering;
    active_emd_origin = origin;
}

static uint8 hd_emd_order(GsNativeOT **ordering, sint32 *origin)
{
    if (!hd_native() || !active_model)
    {
        return 0;
    }
    if (!*ordering)
    {
        *ordering = active_emd_ordering;
        *origin = active_emd_origin;
        if (*ordering)
        {
            ++hd_emd_target_uses;
        }
    }
    return *ordering && (*ordering)->count;
}

uint8 hd_terrain_extra(GsNativeOT *ordering, sint32 origin, uint32 sector, uint32 face, uint32 flags)
{
    if (!hd_emd_order(&ordering, &origin))
    {
        return 0;
    }
    uint8 count = flags >> 31 ? 4 : 3;
    if (!flags || (count == 4 && !(flags & 0x7FFF0000)))
    {
        return 0;
    }
    if (active_model->source->kind != ANIMATION_RESOURCE_EMD || sector >= active_model->sector_capacity)
    {
        abort();
    }
    const HD_SECTOR *state = &active_model->sectors[sector];
    HD_FRUSTUM frustum;
    if (!state->ready || state->stamp != model_tick || state->semi || !hd_frustum(active_models->view, &frustum))
    {
        return 0;
    }
    uint32 index = hd_emd_face_index(active_model->geometry, sector, face);
    const HD_TRIANGLE *triangle = &active_model->geometry->triangles[index];
    MATRIXF world, transform;
    hd_history_matrix(&active_model->poses[0], 1, &world);
    CompMatrixf(&frustum.camera, &world, &transform);
    VECTORF points[4];
    uint32 outside = 63;
    float depth = 0;
    for (uint32 vertex = 0; vertex < count; ++vertex)
    {
        const SVECTOR *local;
        if (vertex < 3)
        {
            local = &triangle->positions[vertex];
        }
        else
        {
            if (index + 1 >= active_model->geometry->count || active_model->geometry->triangles[index + 1].sector != sector || active_model->geometry->triangles[index + 1].face != face || !active_model->geometry->triangles[index + 1].half)
            {
                abort();
            }
            local = &active_model->geometry->triangles[index + 1].positions[1];
        }
        VECTORF point = {local->vx, local->vy, local->vz};
        RotTransf(&transform, &point, &points[vertex]);
        outside &= hd_outcode(&frustum, &points[vertex]);
        if (vertex < 3)
        {
            depth += hd_clamp(points[vertex].vz, 65535) * 0.25f;
        }
    }
    if (outside || (state->fog.face_scale > 0 && (depth - state->fog.start) * state->fog.face_scale > 4096))
    {
        return 0;
    }
    const VECTORF *a = &points[0], *b = &points[1], *c = &points[2];
    float facing = a->vx * (b->vy * c->vz - b->vz * c->vy) - a->vy * (b->vx * c->vz - b->vz * c->vx) + a->vz * (b->vx * c->vy - b->vy * c->vx);
    if (facing < 0)
    {
        return 0;
    }
    if (count == 4)
    {
        depth = (depth + hd_clamp(points[3].vz, 65535) * 0.25f) * 0.75f;
    }
    if (active_model->source->sector_id == 240)
    {
        depth = 8184;
    }
    sint64 bucket = origin + (sint64)floorf(depth * 0.25f);
    if (bucket < 0)
        bucket = 0;
    if (bucket >= ordering->count)
        bucket = ordering->count - 1;
    hd_terrain(ordering, 0, sector, face, count, (uint32)bucket << 2);
    // additional geometry must not publish a page state absent from the source pass
    ordered_packets[ordered_packet_count - 1].raster_page = 0;
    ++hd_admitted[ANIMATION_RESOURCE_EMD];
    return 1;
}

uint64 hd_prepared_sectors;

static uint8 hd_source_near(const EMD_GEOMETRY_FILE *geometry, const POINT_SOURCE *source)
{
    sint32 x = source->position.v[0], z = source->position.v[2];
    return geometry->x0 - x <= 304 && geometry->x1 - x >= -304 && geometry->z0 - z <= 304 && geometry->z1 - z >= -304;
}

static uint32 hd_light_vertex(uint32 color, const VECTORF *point, const FLASHLIGHT *light, const MATRIXF *matrix, float projection, float ox, float oy)
{
    VECTORF projected;
    RotTransf(matrix, point, &projected);
    sint32 depth = (sint32)hd_clamp(projected.vz, 65535);
    if (!depth)
    {
        return color;
    }
    float ratio = projection / depth;
    if (ratio > 131071.0f / 65536.0f)
        ratio = 131071.0f / 65536.0f;
    float x = projected.vx < -32768 ? -32768 : projected.vx > 32767 ? 32767 : projected.vx;
    float y = projected.vy < -32768 ? -32768 : projected.vy > 32767 ? 32767 : projected.vy;
    x = floorf(x * ratio + ox);
    y = floorf(y * ratio + oy);
    sint32 sx = x < -1024 ? -1024 : x > 1023 ? 1023 : (sint32)x;
    sint32 sy = y < -1024 ? -1024 : y > 1023 ? 1023 : (sint32)y;
    uint32 xy = (uint16)sx | (uint32)(uint16)sy << 16;
    return light_shade(color, xy, depth, light->falloff | light->depth_shift << 16, light->intensity, light->threshold, light->mask, 0x00FEFEFE);
}

uint8 hd_sector_extra(uint32 sector, uint32 mode, GsNativeOT *ordering, sint32 origin, uint32 fog, uint32 visibility, uint32 limit)
{
    if (mode & 0x20000000 || !hd_emd_order(&ordering, &origin))
    {
        return 0;
    }
    if (active_model->source->kind != ANIMATION_RESOURCE_EMD || sector >= active_model->sector_capacity)
    {
        abort();
    }
    const ANIMATION *anim = active_model->animation;
    HD_FRUSTUM frustum;
    if (!hd_frustum(active_models->view, &frustum))
    {
        return 0;
    }
    EMD_GEOMETRY_VIEW geometry;
    emd_geometry_open(&geometry, (ANIMATION_RESOURCE *)active_model->source, sector);
    MATRIXF world, camera;
    hd_history_matrix(&active_model->poses[0], 1, &world);
    CompMatrixf(&frustum.camera, &world, &camera);
    uint32 outside = 127;
    for (uint32 corner = 0; corner < 8; ++corner)
    {
        VECTORF point = {corner & 1 ? geometry.header.x1 : geometry.header.x0, corner & 2 ? geometry.header.y1 : geometry.header.y0, corner & 4 ? geometry.header.z1 : geometry.header.z0};
        VECTORF projected;
        RotTransf(&camera, &point, &projected);
        outside &= hd_outcode(&frustum, &projected) | (projected.vz > limit ? 64u : 0u);
    }
    if (outside)
    {
        return 0;
    }
    EMD_PROJECTED_VERTEX vertices[EMD_PROJECTED_VERTEX_CAPACITY] = {0};
    uint32 count = (uint32)geometry.header.vertex_count;
    if (!count || count > EMD_PROJECTED_VERTEX_CAPACITY)
        abort();
    for (uint32 i = 0; i < count; ++i)
    {
        vertices[i].colour = emd_vertex_color((uint16)geometry.vertices[i].pad, i);
    }
    if (mode & 0x80000000)
    {
        float projection = (float)(uint16)xport_gte_read_control(26);
        float ox = (sint32)xport_gte_read_control(24) / 65536.0f;
        float oy = (sint32)xport_gte_read_control(25) / 65536.0f;
        for (const LIST_NODE *node = flashlights; node; node = node->next)
        {
            const FLASHLIGHT *light = node->value;
            if (!(light->flags & 1) && (visibility & 1))
                continue;
            MATRIXF matrix, base;
            hd_matrix_float(&light->cached_view, &base);
            if ((sint8)active_model->source->sector_id < 0)
                CompMatrixf(&base, &world, &matrix);
            else
                matrix = base;
            for (uint32 i = 0; i < count; ++i)
            {
                const SVECTOR *local = &geometry.vertices[i];
                VECTORF point = {local->vx, local->vy, local->vz};
                vertices[i].colour = hd_light_vertex(vertices[i].colour, &point, light, &matrix, projection, ox, oy);
            }
        }
    }
    if (!anim->sort_mode)
    {
        const POINT_SOURCE *selected[3];
        uint32 selected_count = 0;
        if (hd_source_near(&geometry.header, &point_lighting.prepared[0]))
            selected[selected_count++] = &point_lighting.prepared[0];
        if (!views.current_index)
        {
            for (uint32 i = 1; i < POINT_SOURCE_STORAGE_COUNT && selected_count < 3; ++i)
            {
                const POINT_SOURCE *source = &point_lighting.prepared[i];
                if (!source->frame)
                    break;
                if (hd_source_near(&geometry.header, source))
                    selected[selected_count++] = source;
            }
        }
        for (uint32 light = 0; light < selected_count; ++light)
        {
            const POINT_SOURCE *source = selected[light];
            sint32 radius = (sint16)source->radius;
            for (uint32 i = 0; i < count; ++i)
            {
                const SVECTOR *vertex = &geometry.vertices[i];
                sint32 dx = vertex->vx - source->position.v[0], dy = vertex->vy - source->position.v[1], dz = vertex->vz - source->position.v[2];
                if (abs(dx) <= radius && abs(dz) <= radius && abs(dy) <= point_lighting.vertical_radius && source->colour)
                    vertices[i].colour = light_sum(vertices[i].colour, source->colour, 0x00FEFEFE);
            }
        }
    }
    if (mode & 0x10000000)
    {
        for (uint32 i = 0; i < count; i += 3)
        {
            if ((vertices[i].colour & 255) < 24)
                continue;
            for (uint32 j = i; j < count && j < i + 3; ++j)
            {
                vertices[j].colour = (vertices[j].colour & 0xFF000000) | 0x181818;
            }
        }
    }
    if (mode & 0x40000000)
    {
        for (uint32 i = 0; i < count; ++i)
        {
            vertices[i].colour = light_shade(vertices[i].colour, 0, 1, 0x00100010, display_flash.intensity, 0, 255, 0x00FEFEFE);
        }
    }
    hd_sector_colors(sector, vertices, count, fog, 0);
    ++hd_prepared_sectors;
    uint8 emitted = 0;
    for (sint32 face = 0; face < geometry.header.polygon_count; ++face)
    {
        EMD_PRIMITIVE_FILE primitive;
        animation_res_file_read(active_model->source, geometry.file_offset + sizeof(geometry.header) + (uint32)face * sizeof(primitive), &primitive, sizeof(primitive));
        emitted |= hd_terrain_extra(ordering, origin, sector, (uint32)face, primitive.uv0_flags);
    }
    return emitted;
}

uint64 hd_extra_emds;

void hd_emd_extra(const VIEW *view, const ANIMATION *anim, GsNativeOT *ordering, sint32 origin, uint32 mode)
{
    if (!hd_native() || render_frame.scene_tick < 9 || mode & 0x20000000)
    {
        return;
    }
    const ANIMATION_RESOURCE *source = anim->flags[2] & 4 ? anim->master->far_res : anim->master->res;
    HD_FRUSTUM frustum;
    if (!hd_frustum(view, &frustum))
    {
        return;
    }
    MATRIXF world;
    hd_frame_matrix(anim->frame, &world);
    VECTORF position = {world.t[0], world.t[1], world.t[2]}, center;
    RotTransf(&frustum.camera, &position, &center);
    if (center.vz > 8000.0f)
    {
        return;
    }
    uint32 limit = render_fog.active_limit;
    uint64 far_limit = (uint64)limit + (limit >> 2) + (limit >> 3);
    if (far_limit > 0x7FFFFFFF)
    {
        abort();
    }
    hd_model(view, anim, source, (sint32)mode);
    hd_extra_pose(active_model);
    hd_emd_target(ordering, origin);
    uint32 visibility = (uint32)point_lighting.player_sampling_enabled << 7 | anim->master->flags >> 20 & 1;
    uint8 emitted = 0;
    for (uint32 sector = 0; sector < source->sector_count; ++sector)
    {
        emitted |= hd_sector_extra(sector, mode, ordering, origin, render_fog.active_parameters, visibility, (uint32)far_limit);
    }
    hd_extra_emds += emitted != 0;
    hd_model_skip();
}

static void hd_hmd_light(HD_MODEL *model, const MATRIXF *directions, const sint32 back[3], uint32 tint)
{
    const ANIMATION *anim = model->animation;
    const uint32 *colors = anim->flags[2] & 16 ? anim->lighting->colors : animation_default_light_colors;
    if (!colors)
    {
        abort();
    }
    for (uint32 part = 0; part < model->parts; ++part)
    {
        MATRIXF world, rotated;
        hd_history_matrix(&model->poses[part], 1, &world);
        MulMatrix0f(directions, &world, &rotated);
        HD_LIGHT light = {0};
        uint32 words[5] = {colors[0] | tint << 16, colors[1] | tint, tint << 16 | tint, colors[2] | tint << 16, tint << 16 | tint};
        for (uint32 i = 0; i < 9; ++i)
        {
            light.light[i / 3][i % 3] = rotated.m[i / 3][i % 3];
            light.color[i / 3][i % 3] = (sint16)(words[i / 2] >> ((i & 1) * 16)) / 4096.0f;
        }
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            light.back[channel] = back[channel] / 4096.0f;
            light.input[channel] = 255;
        }
        HD_LIGHT_HISTORY *history = &model->lights[part];
        uint8 seed = model->seed || !history->ready || history->epoch != snapshot_epoch || history->stamp + 1 != model_tick;
        history->previous = seed ? light : history->current;
        history->current = light;
        history->stamp = model_tick;
        history->epoch = snapshot_epoch;
        history->ready = 1;
        colors += 3;
    }
}

static uint8 hd_shadow_bound(const ANIMATION *anim)
{
    if (!anim->parts || !anim->rot || !anim->master || !anim->master->res || anim->master->res->kind != ANIMATION_RESOURCE_HMD)
    {
        return 0;
    }
    const ANIMATION_BINDING_CACHE *cache = anim->master->res->bindings;
    if (!cache)
    {
        return 1;
    }
    for (sint32 i = 0; i < cache->count; ++i)
    {
        const ANIMATION_BINDING *binding = &cache->entries[i];
        if (binding->owner == anim && binding->parts == anim->parts && binding->rot == anim->rot)
        {
            return 1;
        }
    }
    return 0;
}

static void hd_shadow_extras(const VIEW *view, const LIST_NODE *node, const ANIMATION *reference)
{
    if (!hd_native())
    {
        return;
    }
    HD_MODELS *models = hd_models_acquire(view);
    for (; node; node = node->next)
    {
        const ANIMATION *anim = node->value;
        if (!hd_shadow_bound(anim) || !hd_shadow_character(anim) || (anim != reference && ((anim->flags[0] & (0x40 | 0x14)) || (anim->master->flags & 0x02000000))))
        {
            continue;
        }
        uint8 captured = 0;
        for (uint32 i = 0; i < models->count; ++i)
        {
            captured |= models->models[models->order[i]].animation == anim;
        }
        if (!captured)
        {
            /* hidden color geometry still casts, without borrowing or updating animation */
            hd_model(view, anim, anim->master->res, 0x10000);
            hd_extra_pose(active_model);
            hd_model_skip();
        }
    }
}

void hd_hmds(const VIEW *view, const LIST_NODE *node, GsNativeOT *ordering, const ANIMATION *reference, const ANIMATION *const *original, uint32 original_count)
{
    const LIST_NODE *shadow_nodes = node;
    HD_FRUSTUM frustum;
    if (!hd_frustum(view, &frustum))
    {
        return;
    }
    uint32 mode = (uint8)view->ordinal;
    uint8 special = (view->flags & 16) != 0;
    uint8 thermal = special && infrared.colour != infrared_filter_colour;
    const ANIMATION_MASTER *target = hmd_selection.target ? hmd_selection.target->master : NULL;
    sint32 fog_start = (uint16)render_fog.configured_parameters;
    if (mode)
    {
        fog_start += fog_start >> 3;
    }
    sint32 span = (4096 - fog_start) >> ((render_fog.configured_parameters >> 16) - 1 & 31);
    sint32 fog_end = fog_start + span;
    for (; node; node = node->next)
    {
        const ANIMATION *anim = node->value;
        const ANIMATION_MASTER *master = anim->master;
        uint8 selected = special && !thermal && master == target;
        if ((anim == reference && (mode || special)) || !(master->flags & 0x400000) || ((master->flags & 0x02000000 || anim->flags[0] & 8) && !selected) || anim->flags[0] & (0x40 | 0x14) || !anim->parts || !anim->rot)
        {
            continue;
        }
        uint8 excluded = 0;
        for (uint32 candidate = 0; candidate < original_count; ++candidate)
        {
            excluded |= original[candidate] == anim;
        }
        if (excluded)
        {
            continue;
        }
        MATRIXF world;
        hd_frame_matrix(anim->frame, &world);
        VECTORF position = {world.t[0], world.t[1], world.t[2]}, center;
        RotTransf(&frustum.camera, &position, &center);
        if (center.vz > (anim->flags[2] & 64 ? 20000 : 4500))
        {
            continue;
        }
        sint32 depth = center.vz > 2 ? (sint32)(center.vz * 0.75f) : 1;
        if (selected)
        {
            depth = 200;
        }
        if (!thermal && render_fog.active_parameters && depth > fog_end && !mode && !(anim->flags[2] & 16))
        {
            continue;
        }
        if (!anim->lighting)
        {
            abort();
        }
        if (anim == reference && depth < 37 && !(anim->flags[3] & 32))
        {
            continue;
        }
        const ANIMATION_RESOURCE *source = master->res;
        if (thermal && master != target)
        {
            source = hmd_selection.infrared_model;
            if (!source)
            {
                abort();
            }
        }
        uint32 view_flags = special && !thermal && !selected ? (view->flags & ~16u) | 0x8000 : view->flags;
        if (anim == reference && depth < 70 && !(anim->flags[3] & 32))
        {
            view_flags |= 0x8000;
        }
        hd_model(view, anim, source, selected ? 0x100000 : (sint32)(view_flags << 16 | (uint16)depth));
        HD_MODEL *model = active_model;
        source = model->source;
        hd_extra_pose(model);
        model->trail = thermal || selected;
        uint32 outside = 63;
        for (uint32 face = 0; face < model->geometry->count && outside; ++face)
        {
            const HD_TRIANGLE *triangle = &model->geometry->triangles[face];
            for (uint32 vertex = 0; vertex < 3; ++vertex)
            {
                MATRIXF part, transform;
                hd_history_matrix(&model->poses[triangle->part[vertex]], 1, &part);
                CompMatrixf(&frustum.camera, &part, &transform);
                const SVECTOR *local = &triangle->positions[vertex];
                VECTORF point = {local->vx, local->vy, local->vz}, projected;
                RotTransf(&transform, &point, &projected);
                outside &= hd_outcode(&frustum, &projected);
            }
        }
        if (outside)
        {
            if (!model->caster)
            {
                --active_models->count;
            }
            hd_model_skip();
            continue;
        }
        sint32 back[3] = {anim->lighting->color.r, anim->lighting->color.g, anim->lighting->color.b};
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            if (back[channel] > 4095)
                back[channel] = 4095;
        }
        uint32 tint = 1536;
        if (thermal || selected)
        {
            back[0] = 0;
            back[1] = thermal ? 3000 : 0;
            back[2] = selected ? 3072 : 0;
        }
        else if (render_fog.active_parameters && depth > fog_start)
        {
            if (!span)
                abort();
            tint = (uint32)(1536 * (fog_end - depth) / span);
            for (uint32 channel = 0; channel < 3; ++channel)
            {
                back[channel] = back[channel] * (fog_end - depth) / span;
            }
        }
        MATRIXF directions;
        hd_matrix_float(gs_get_light_directions(), &directions);
        const GsF_LIGHT *flat_light = anim == reference ? &render_reference_light : &render_scene_light;
        VECTORF direction = {flat_light->vx, flat_light->vy, flat_light->vz};
        if (NormalizeVectorf(&direction, &direction) > 0)
        {
            directions.m[1][0] = -direction.vx;
            directions.m[1][1] = -direction.vy;
            directions.m[1][2] = -direction.vz;
        }
        if (anim->flags[2] & 16)
        {
            MATRIXF first;
            hd_history_matrix(&model->poses[0], 1, &first);
            uint8 flash = anim->lighting->colors == animation_gunflash_colors;
            directions.m[0][0] = flash ? -first.m[0][2] : first.m[0][2];
            directions.m[0][1] = flash ? first.m[1][2] : -first.m[1][2];
            directions.m[0][2] = flash ? -first.m[2][2] : first.m[2][2];
        }
        hd_hmd_light(model, &directions, back, tint);
        if (source->bindings)
        {
            for (sint32 entry = 0; entry < source->bindings->count; ++entry)
            {
                const ANIMATION_BINDING *binding = &source->bindings->entries[entry];
                if (binding->owner != anim)
                    continue;
                for (sint32 damage = 0; damage < binding->damage_count; ++damage)
                {
                    if (binding->damage[damage].res == source)
                        hd_damage(binding->damage[damage].file_offset);
                }
                break;
            }
        }
        if (selected)
        {
            hd_mesh(view, ordering, 0);
            ++hd_special_hmds;
            ++hd_admitted[ANIMATION_RESOURCE_HMD];
            continue;
        }
        uint32 *tags = GsGetWorkBase();
        render_packet_require_output(tags, 256 * sizeof(*tags));
        GsSetWorkBase(tags + 256);
        GsNativeOT child = {.org = tags, .count = 256};
        GsClearOtNative(0, 0, &child);
        hd_mesh(view, &child, 128);
        sint32 point = (depth >> 2) + (sint16)animation_render_depth(anim);
        child.point = point <= 0 ? 1 : (uint32)point < ordering->count ? (uint32)point : ordering->count - 1;
        GsSortOtNative(&child, ordering);
        hd_special_hmds += special != 0;
        hd_reference_hmds += anim == reference;
        ++hd_admitted[ANIMATION_RESOURCE_HMD];
    }
    hd_model_skip();
    hd_shadow_extras(view, shadow_nodes, reference);
}

static void hd_cache_append(HD_CACHE *cache, const HD_TRIANGLE *triangle)
{
    if ((triangle->page >> 7 & 3) == 3)
    {
        abort();
    }
    if (cache->count == cache->capacity)
    {
        uint64 capacity = cache->capacity ? (uint64)cache->capacity * 2 : 256;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*cache->triangles))
        {
            abort();
        }
        HD_TRIANGLE *data = realloc(cache->triangles, (size_t)capacity * sizeof(*data));
        if (!data)
        {
            abort();
        }
        cache->triangles = data;
        cache->capacity = (uint32)capacity;
    }
    cache->triangles[cache->count++] = *triangle;
}

static void hd_filter_triangles(HD_TRIANGLE *triangles, uint32 count)
{
    // publish authored image extents before binding unknown material regions
    for (uint32 face = 0; face < count; ++face)
    {
        HD_TRIANGLE *triangle = &triangles[face];
        if (triangle->image_size)
        {
            TEXTURE_REGION region = {triangle->image_origin & 255, triangle->image_origin >> 8, (triangle->image_size & 255) + 1, (triangle->image_size >> 8) + 1};
            texture_material_region(triangle->page, triangle->clut, region);
        }
    }
    for (uint32 face = 0; face < count; ++face)
    {
        HD_TRIANGLE *triangle = &triangles[face];
        if (!triangle->image_size)
        {
            uint16 binding = texture_material_bind(triangle->page, triangle->clut, triangle->uv);
            triangle->image_origin = binding;
            triangle->image_size = binding ? 1 : 0;
            triangle->image_partition = binding != 0;
        }
    }
}

static HD_CACHE *hd_geometry(const ANIMATION_RESOURCE *source)
{
    for (HD_CACHE *cache = geometry_cache; cache; cache = cache->next)
    {
        if (cache->source == source && cache->version == source->geometry_version)
        {
            cache->stamp = model_tick;
            return cache;
        }
    }
    HD_CACHE *cache = calloc(1, sizeof(*cache));
    if (!cache)
    {
        abort();
    }
    cache->source = source;
    cache->version = source->geometry_version;
    cache->stamp = model_tick;
    cache->next = geometry_cache;
    geometry_cache = cache;
    HD_TRIANGLE triangle;
    if (source->kind == ANIMATION_RESOURCE_EMD)
    {
        for (uint32 sector = 0; sector < source->sector_count; ++sector)
        {
            EMD_GEOMETRY_VIEW geometry;
            emd_geometry_open(&geometry, (ANIMATION_RESOURCE *)source, sector);
            for (sint32 face = 0; face < geometry.header.polygon_count; ++face)
            {
                for (uint32 half = 0; half < 2; ++half)
                {
                    if (hd_emd_triangle(source, sector, (uint32)face, half, &triangle))
                    {
                        hd_cache_append(cache, &triangle);
                    }
                }
            }
        }
    }
    else
    {
        for (uint32 face = 0;; ++face)
        {
            sint32 present = source->kind == ANIMATION_RESOURCE_HMD ? hd_hmd_triangle(source, face, &triangle) : hd_gmd_triangle(source, face, &triangle);
            if (!present)
            {
                break;
            }
            hd_cache_append(cache, &triangle);
        }
    }
    hd_filter_triangles(cache->triangles, cache->count);
    return cache;
}

static void hd_models_release(HD_MODELS *models)
{
    for (uint32 i = 0; i < models->used; ++i)
    {
        free(models->models[i].poses);
        free(models->models[i].joints);
        free(models->models[i].lights);
        free(models->models[i].sectors);
    }
    free(models->order);
    free(models->ordered);
    free(models->ui);
    free(models->effects);
    free(models->patches);
    free(models->cursors);
    free(models->infrared);
    free(models->models);
    free(models);
}

void hd_scene_release(void)
{
    movie_snapshot = (MOVIE_BACKGROUND){0};
    hd_infrared_reset();
    hd_fog_reset();
    hd_order_end();
    hd_model_skip();
    free(ordered_packets);
    ordered_packets = NULL;
    ordered_packet_count = ordered_packet_capacity = 0;
    ordered_dirty = 0;
    free(ui_spans);
    ui_spans = NULL;
    ui_span_count = ui_span_capacity = 0;
    while (model_snapshots)
    {
        HD_MODELS *next = model_snapshots->next;
        hd_models_release(model_snapshots);
        model_snapshots = next;
    }
    hd_world_release();
    texture_material_reset();
    while (geometry_cache)
    {
        HD_CACHE *next = geometry_cache->next;
        vid_mesh_free(geometry_cache->gpu.mesh);
        vid_index_free(geometry_cache->gpu.indices);
        vid_index_free(geometry_cache->gpu.ordered);
        free(geometry_cache->triangles);
        free(geometry_cache);
        geometry_cache = next;
    }
    shadow_count = hd_shadow_caster_count = hd_shadow_layer_count = 0;
    hd_preview_vertices = 0;
    hd_preview_draws = 0;
    hd_preview_shader_draws = 0;
    hd_preview_ordered_faces = 0;
    hd_preview_semi_faces = 0;
    preview_prepared = NULL;
    memset(hd_preview_kind_counts, 0, sizeof(hd_preview_kind_counts));
}

void hd_free(void)
{
    hd_scene_release();
    for (uint32 i = 0; i < 13; ++i)
    {
        vid_mat_free(model_materials[i]);
        model_materials[i] = NULL;
    }
    vid_tex_free(model_parameters);
    vid_shader_free(model_shader);
    vid_mat_free(shadow_material);
    vid_shader_free(shadow_shader);
    vid_target_free(shadow_target);
    free(shadow_casters);
    shadow_material = NULL;
    shadow_shader = NULL;
    shadow_target = NULL;
    shadow_casters = NULL;
    shadow_capacity = shadow_count = shadow_layers = 0;
    free(model_values);
    free(model_bases);
    model_parameters = NULL;
    model_shader = NULL;
    model_values = NULL;
    model_bases = NULL;
    model_value_count = model_value_capacity = model_texture_rows = model_base_capacity = model_vertices = 0;
    vid_mesh_free(preview_mesh);
    for (uint32 i = 0; i < 36; ++i)
    {
        vid_mat_free(preview_materials[i]);
        preview_materials[i] = NULL;
    }
    vid_tex_free(preview_vram);
    vid_tex_free(atlas_texture);
    atlas_texture = NULL;
    atlas_revision = 0;
    atlas_height = 0;
    free(blend_order);
    blend_order = NULL;
    blend_capacity = 0;
    vid_shader_free(effect_shader);
    vid_shader_free(effect_model_shader);
    effect_shader = effect_model_shader = NULL;
    shader_draw_total = 0;
    vid_shader_free(preview_shader);
    vid_shader_free(ui_shader);
    ui_shader = NULL;
    vid_target_free(preview_target);
#if defined(_DEBUG)
    for (uint32 i = 0; i < 9; ++i)
    {
        vid_sample_free(preview_samples[i]);
        preview_samples[i] = NULL;
        hd_preview_pixels[i] = 0;
    }
    preview_probe = 0;
#endif
    free(preview_matrices);
    free(preview_lights);
    free(preview_draws);
    free(preview_batches);
    preview_mesh = NULL;
    preview_vram = NULL;
    preview_shader = NULL;
    preview_target = NULL;
    preview_matrices = NULL;
    preview_lights = NULL;
    preview_draws = NULL;
    preview_batches = NULL;
    preview_batch_count = preview_batch_capacity = preview_batch_start = 0;
    preview_capacity = preview_matrix_capacity = preview_draw_capacity = 0;
    preview_used = preview_vram_ready = 0;
    memset(preview_rows, 0, sizeof(preview_rows));
}

static void hd_preview_init(void)
{
    if (preview_shader)
    {
        return;
    }
    preview_shader = vid_shader_create(preview_vertex, preview_fragment);
    effect_shader = vid_shader_create(preview_vertex, effect_fragment);
    effect_model_shader = vid_shader_create(model_vertex, effect_fragment);
    ui_shader = vid_shader_create(ui_vertex, ui_fragment);
    model_shader = vid_shader_create(model_vertex, preview_fragment);
    preview_vram = vid_tex_create_fmt(GPU_VRAM_WIDTH, GPU_VRAM_HEIGHT, VID_RGBA5551);
    atlas_texture = vid_tex_create_fmt(128, 1, VID_RGBA32F);
    if (!atlas_texture)
    {
        abort();
    }
    memset(vid_tex_data(atlas_texture), 0, 128 * 4 * sizeof(float));
    vid_tex_commit(atlas_texture);
    atlas_revision = 0;
    atlas_height = 1;
    preview_target = vid_target_create();
    shadow_target = vid_target_create_depth_array(HD_SHADOW_SIZE, HD_SHADOW_CASCADES);
    shadow_layers = HD_SHADOW_CASCADES;
    shadow_shader = vid_shader_create(shadow_vertex, shadow_fragment);
    shadow_material = vid_mat_create();
    if (!effect_shader || !effect_model_shader || !preview_shader || !ui_shader || !model_shader || !preview_vram || !preview_target || !shadow_target || !shadow_shader || !shadow_material)
    {
        abort();
    }
    for (uint32 i = 0; i < 36; ++i)
    {
        preview_materials[i] = vid_mat_create();
        if (!preview_materials[i])
        {
            abort();
        }
        VID_MATERIAL_DATA *material = vid_mat_data(preview_materials[i]);
        material->texture = preview_vram;
        material->shader = preview_shader;
        material->aux[1] = vid_target_texture(shadow_target);
        material->aux[2] = atlas_texture;
        material->filter = VID_FILTER_NEAREST;
        uint32 state = i >= 12 ? i - 12 : i;
        material->blend = state < 2 || state == 6 ? VID_BLEND_NONE : state == 2 ? VID_BLEND_ALPHA : state == 4 ? VID_BLEND_SUBTRACT : VID_BLEND_ADD;
        material->depth_test = 1;
        material->depth_write = state < 2;
        material->depth_compare = state ? VID_DEPTH_LEQUAL : VID_DEPTH_LESS;
        material->cull = 1;
        if ((i >= 7 && i < 12) || i == 23)
        {
            material->shader = ui_shader;
            material->blend = i == 23 ? VID_BLEND_PREMULTIPLIED : i == 7 ? VID_BLEND_NONE : i == 8 ? VID_BLEND_ALPHA : i == 10 ? VID_BLEND_SUBTRACT : VID_BLEND_ADD;
            material->depth_test = material->depth_write = material->cull = 0;
        }
        if (i >= 12)
        {
            material->cull = 0;
        }
        if (i >= 18 && i < 23)
        {
            material->depth_test = material->depth_write = 0;
            material->blend = i == 18 ? VID_BLEND_NONE : i == 19 ? VID_BLEND_ALPHA : i == 21 ? VID_BLEND_SUBTRACT : VID_BLEND_ADD;
        }
        if (i >= 24)
        {
            *material = *vid_mat_read(preview_materials[12 + i - 24]);
            material->depth_bias_slope = -1.0f;
            material->depth_bias_units = -2.0f;
        }
        if (i >= 30)
        {
            *material = *vid_mat_read(preview_materials[12 + i - 30]);
            material->shader = effect_shader;
            material->depth_write = 0;
            material->depth_compare = VID_DEPTH_LEQUAL;
            if (i < 32)
            {
                material->blend = VID_BLEND_ALPHA;
            }
        }
        vid_mat_commit(preview_materials[i]);
    }
    for (uint32 i = 0; i < 13; ++i)
    {
        model_materials[i] = vid_mat_create();
        if (!model_materials[i])
        {
            abort();
        }
        *vid_mat_data(model_materials[i]) = *vid_mat_read(preview_materials[i < 7 ? i : 30 + i - 7]);
        vid_mat_data(model_materials[i])->shader = i < 7 ? model_shader : effect_model_shader;
        vid_mat_commit(model_materials[i]);
    }
    VID_MATERIAL_DATA *depth = vid_mat_data(shadow_material);
    depth->shader = shadow_shader;
    depth->texture = preview_vram;
    depth->depth_test = depth->depth_write = 1;
    depth->depth_compare = VID_DEPTH_LEQUAL;
    depth->depth_bias_slope = 2.0f;
    depth->depth_bias_units = 4.0f;
    vid_mat_commit(shadow_material);
#if defined(_DEBUG)
    const char *readback = getenv("SF_HD_READBACK");
    preview_probe = readback && !strcmp(readback, "1");
    if (preview_probe)
    {
        for (uint32 i = 0; i < 9; ++i)
        {
            preview_samples[i] = vid_sample_create();
            if (!preview_samples[i])
            {
                abort();
            }
        }
    }
#endif
}

#if defined(_DEBUG)
static void hd_material_probe(void)
{
    if (hd_material_checked)
    {
        return;
    }

    static const struct
    {
        uint32 material, mask, texel, expected;
        float alpha;
    } cases[24] = {
        {0, 0, 0,  0x844221, 1.0f },
        {1, 1, 1,  0x844221, 1.0f },
        {1, 1, 0,  0x406080, 1.0f },
        {2, 2, 0,  0x625151, 0.5f },
        {3, 2, 0,  0xC4A2A1, 1.0f },
        {4, 2, 0,  0x001E5F, 1.0f },
        {5, 2, 0,  0x617188, 0.25f},
        {3, 2, 1,  0x406080, 1.0f },
        {0, 0, 2,  0x406080, 1.0f },
        {2, 2, 3,  0x203040, 0.5f },
        {0, 0, 16, 0x844221, 1.0f },
        {1, 1, 17, 0x844221, 1.0f },
        {0, 0, 18, 0x406080, 1.0f },
        {2, 2, 19, 0x203040, 0.5f },
        {0, 0, 10, 0x844221, 1.0f },
        {1, 1, 11, 0x844221, 1.0f },
        {0, 0, 12, 0x406080, 1.0f },
        {2, 2, 13, 0x203040, 0.5f },
        {0, 0, 28, 0x844221, 1.0f },
        {0, 0, 14, 0x844221, 1.0f },
        {0, 0, 28, 0xFF0000, 1.0f },
        {0, 0, 10, 0x00FF00, 1.0f },
        {0, 0, 28, 0x406080, 1.0f },
        {3, 2, 10, 0x406080, 1.0f },
    };

    VID_TEXTURE *texture = vid_tex_create_fmt(64, 1, VID_RGBA5551);
    VID_TARGET *target = vid_target_create();
    VID_GEOMETRY *mesh = vid_mesh_create_2d(6);
    VID_SAMPLE *sample = vid_sample_create();
    VID_MATERIAL *materials[6] = {0};
    if (!texture || !target || !mesh || !sample)
    {
        abort();
    }
    uint16 *texels = (uint16 *)vid_tex_data(texture);
    texels[0] = (16 << 11) | (8 << 6) | (4 << 1) | 1;
    texels[1] = texels[0] & ~1;
    texels[2] = 0;
    texels[3] = 1;
    // packed indices and their private CLUT use the canonical word transport
    static const uint16 packed[3] = {0x4321, 0x0201, 0x0403};
    for (uint32 i = 0; i < 3; ++i)
    {
        uint16 word = packed[i];
        texels[4 + i] = (uint16)((word & 31) << 11 | (word & 0x3E0) << 1 | (word & 0x7C00) >> 9 | word >> 15);
    }
    texels[7] = 0;
    texels[16] = texels[17] = texels[0];
    texels[18] = texels[1];
    texels[19] = 0;
    texels[20] = 1;
    vid_tex_commit(texture);
    for (uint32 i = 0; i < 6; ++i)
    {
        materials[i] = vid_mat_create();
        if (!materials[i])
        {
            abort();
        }
        VID_MATERIAL_DATA *data = vid_mat_data(materials[i]);
        *data = *vid_mat_read(preview_materials[i]);
        data->texture = texture;
        vid_mat_commit(materials[i]);
    }
    const float positions[6][2] = {
        {-1, -1},
        {-1, 1 },
        {1,  -1},
        {1,  -1},
        {-1, 1 },
        {1,  1 },
    };
    for (uint32 test = 0; test < 24; ++test)
    {
        if (test >= 20)
        {
            if (test == 20)
            {
                texels[16] = (31 << 11) | 1;
            }
            else if (test == 21)
            {
                texels[17] = (31 << 6) | 1;
            }
            else if (test == 22)
            {
                texels[16] = 0;
            }
            else
            {
                texels[17] &= ~1u;
            }
            vid_tex_commit_rows(texture, 0, 1);
        }
        VID_VERTEX2D *vertices = vid_mesh_data_2d(mesh);
        for (uint32 i = 0; i < 6; ++i)
        {
            vertices[i] = (VID_VERTEX2D){0};
            vertices[i].pos[0] = positions[i][0];
            vertices[i].pos[1] = positions[i][1];
            vertices[i].pos[3] = 1.0f;
            vertices[i].uv[0] = cases[test].texel + 0.5f;
            vertices[i].uv[1] = 0.5f;
            vertices[i].alpha = cases[test].alpha;
            memset(vertices[i].color, 128, 3);
            vertices[i].tex[0] = test < 10 ? 256 : (test >= 14 && test < 18) || test == 19 || test == 21 || test == 23 ? 128 : 0;
            vertices[i].tex[1] = test >= 10 ? 1 : 0;
            vertices[i].tex[2] = (uint16)cases[test].mask;
        }
        vid_mesh_commit(mesh);
        if (!vid_begin(0, 0, 0) || !vid_target_select_offscreen_size(target, 16, 16))
        {
            abort();
        }
        vid_viewport((VID_RECT){0, 0, 16, 16});
        vid_clear_viewport(64.0f / 255.0f, 96.0f / 255.0f, 128.0f / 255.0f, 0);
        vid_clear_depth();
        if (!vid_draw(mesh, 0, 6, materials[cases[test].material]) || !vid_sample(sample, 0.5f, 0.5f) || !vid_end())
        {
            abort();
        }
        uint32 pixel = vid_sample_color(sample);
        hd_material_pixels[test] = pixel;
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            sint32 actual = pixel >> (channel * 8) & 255;
            sint32 expected = cases[test].expected >> (channel * 8) & 255;
            if (actual < expected - 1 || actual > expected + 1)
            {
                ++hd_material_failures;
            }
        }
    }
    for (uint32 i = 0; i < 6; ++i)
    {
        vid_mat_free(materials[i]);
    }
    vid_sample_free(sample);
    vid_mesh_free(mesh);
    vid_target_free(target);
    vid_tex_free(texture);
    hd_material_checked = 1;
}
#endif

static void hd_vram_upload(void)
{
    uint16 *pixels = (uint16 *)vid_tex_data(preview_vram);
    uint32 first = GPU_VRAM_HEIGHT, last = 0;
    for (uint32 y = 0; y < GPU_VRAM_HEIGHT; ++y)
    {
        uint32 version = gpu_vram_row_version(y);
        if (preview_vram_ready && version == preview_rows[y])
        {
            continue;
        }
        preview_rows[y] = version;
        if (y < first)
        {
            first = y;
        }
        last = y;
        for (uint32 x = 0; x < GPU_VRAM_WIDTH; ++x)
        {
            uint16 word = VRAM[y * GPU_VRAM_WIDTH + x];
            pixels[y * GPU_VRAM_WIDTH + x] = (uint16)((word & 31) << 11 | (word & 0x3E0) << 1 | (word & 0x7C00) >> 9 | word >> 15);
        }
    }
    if (first < GPU_VRAM_HEIGHT)
    {
        vid_tex_commit_rows(preview_vram, first, last - first + 1);
    }
    preview_vram_ready = 1;
}

static VID_VERTEX2D *hd_vertex_reserve(void)
{
    if (preview_capacity - preview_used < 3)
    {
        uint64 capacity = preview_capacity ? (uint64)preview_capacity * 2 : 4096;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(VID_VERTEX2D))
        {
            abort();
        }
        VID_GEOMETRY *next = vid_mesh_create_2d((uint32)capacity);
        VID_VERTEX2D *data = vid_mesh_data_2d(next);
        if (!next || !data)
        {
            abort();
        }
        if (preview_used)
        {
            memcpy(data, vid_mesh_data_2d(preview_mesh), preview_used * sizeof(*data));
        }
        vid_mesh_free(preview_mesh);
        preview_mesh = next;
        preview_capacity = (uint32)capacity;
    }
    VID_VERTEX2D *result = vid_mesh_data_2d(preview_mesh) + preview_used;
    preview_used += 3;
    return result;
}

static float hd_mix(float previous, float current, float phase)
{
    return previous + (current - previous) * phase;
}

static void hd_light_mix(const HD_LIGHT_HISTORY *history, float phase, HD_LIGHT *light)
{
    if (history->epoch != snapshot_epoch)
    {
        phase = 1.0f;
    }
    for (uint32 row = 0; row < 3; ++row)
    {
        light->input[row] = hd_mix(history->previous.input[row], history->current.input[row], phase);
        light->back[row] = hd_mix(history->previous.back[row], history->current.back[row], phase);
        for (uint32 column = 0; column < 3; ++column)
        {
            light->light[row][column] = hd_mix(history->previous.light[row][column], history->current.light[row][column], phase);
            light->color[row][column] = hd_mix(history->previous.color[row][column], history->current.color[row][column], phase);
        }
    }
}

static HD_FOG hd_fog_mix(const HD_SECTOR *sector, float phase)
{
    HD_FOG fog;
    fog.start = hd_mix(sector->previous_fog.start, sector->fog.start, phase);
    fog.scale = hd_mix(sector->previous_fog.scale, sector->fog.scale, phase);
    fog.face_scale = sector->fog.face_scale;
    for (uint32 channel = 0; channel < 3; ++channel)
    {
        fog.far[channel] = hd_mix(sector->previous_fog.far[channel], sector->fog.far[channel], phase);
    }
    return fog;
}

static void hd_fog_color(const HD_FOG *fog, float depth, float color[3])
{
    float distance = hd_clamp(depth, 65535.0f) * 0.75f - fog->start;
    float blend = distance * fog->scale;
    if (distance > 0.0f && blend < 5377.0f && fog->scale > 0.0f)
    {
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            color[channel] = hd_clamp(color[channel] + (fog->far[channel] - color[channel]) * (blend / 4096.0f), 255.0f);
        }
    }
}

static uint8 hd_triangle_semi(const HD_MODEL *model, const HD_TRIANGLE *triangle)
{
    if (model->source->kind == ANIMATION_RESOURCE_HMD)
    {
        return triangle->shaded && (model->mode >> 16) <= 0;
    }
    if (model->source->kind == ANIMATION_RESOURCE_GMD)
    {
        return triangle->semi || (model->style & 32);
    }
    return 0;
}

static uint32 hd_cache_face(const HD_CACHE *cache, uint32 face)
{
    uint32 first = 0, end = cache->count;
    while (first < end)
    {
        uint32 middle = first + (end - first) / 2;
        if (cache->triangles[middle].face < face)
        {
            first = middle + 1;
        }
        else
        {
            end = middle;
        }
    }
    if (first == cache->count || cache->triangles[first].face != face)
    {
        abort();
    }
    return first;
}

static HD_BATCH *hd_batch_create(uint32 first, uint32 count, uint32 material)
{
    if (preview_batch_count == preview_batch_capacity)
    {
        uint64 capacity = preview_batch_capacity ? (uint64)preview_batch_capacity * 2 : 128;
        if (capacity > 0xFFFFFFFF || capacity > (size_t)-1 / sizeof(*preview_batches))
        {
            abort();
        }
        HD_BATCH *batches = realloc(preview_batches, (size_t)capacity * sizeof(*batches));
        if (!batches)
        {
            abort();
        }
        preview_batches = batches;
        preview_batch_capacity = (uint32)capacity;
    }
    HD_BATCH *batch = &preview_batches[preview_batch_count++];
    *batch = (HD_BATCH){first, count, material};
    return batch;
}

static void hd_batch(uint32 first, uint32 material)
{
    uint32 count = preview_used - first;
    if (!count)
    {
        return;
    }
    if (preview_batch_count > preview_batch_start)
    {
        HD_BATCH *last = &preview_batches[preview_batch_count - 1];
        if (!last->screen && !last->geometry && last->material == material && last->first + last->count == first)
        {
            last->count += count;
            return;
        }
    }
    hd_batch_create(first, count, material);
}

static void hd_ui_batch(uint32 first, uint32 material, const float uniforms[20])
{
    uint32 count = preview_used - first;
    if (!count)
    {
        return;
    }
    if (preview_batch_count > preview_batch_start)
    {
        HD_BATCH *last = &preview_batches[preview_batch_count - 1];
        if (last->screen && last->material == material && last->first + last->count == first && !memcmp(last->uniforms, uniforms, sizeof(last->uniforms)))
        {
            last->count += count;
            return;
        }
    }
    uint32 boundary = preview_batch_start;
    preview_batch_start = preview_batch_count;
    hd_batch(first, material);
    preview_batch_start = boundary;
    HD_BATCH *batch = &preview_batches[preview_batch_count - 1];
    batch->screen = 1;
    memcpy(batch->uniforms, uniforms, sizeof(batch->uniforms));
}

static void hd_world_aspect(uint32 first, float aspect, float shift)
{
    VID_VERTEX2D *vertices = vid_mesh_data_2d(preview_mesh);
    for (uint32 i = first; i < preview_batch_count; ++i)
    {
        const HD_BATCH *batch = &preview_batches[i];
        if (batch->screen)
        {
            continue;
        }
        if (batch->geometry)
        {
            preview_batches[i].uniforms[0] *= aspect;
            preview_batches[i].uniforms[2] = (preview_batches[i].uniforms[2] + shift) * aspect;
            continue;
        }
        for (uint32 vertex = batch->first; vertex < batch->first + batch->count; ++vertex)
        {
            vertices[vertex].pos[0] = (vertices[vertex].pos[0] + shift * vertices[vertex].pos[3]) * aspect;
        }
    }
}

static void hd_mesh_pack(const HD_CACHE *cache, VID_VERTEX16 *vertices, uint32 group)
{
    for (uint32 face = 0; face < cache->count; ++face)
    {
        const HD_TRIANGLE *triangle = &cache->triangles[face];
        for (uint32 corner = 0; corner < 3; ++corner)
        {
            VID_VERTEX16 *vertex = &vertices[face * 3 + corner];
            if (triangle->part[corner] > 32767 || triangle->normal_part[corner] > 32767)
            {
                abort();
            }
            *vertex = (VID_VERTEX16){0};
            vertex->pos[0] = triangle->positions[corner].vx;
            vertex->pos[1] = triangle->positions[corner].vy;
            vertex->pos[2] = triangle->positions[corner].vz;
            vertex->pos[3] = (sint16)triangle->part[corner];
            vertex->uv[0] = (sint16)((triangle->uv[corner] & 255) * 2 + 1);
            vertex->uv[1] = (sint16)((triangle->uv[corner] >> 8) * 2 + 1);
            vertex->n[0] = triangle->normals[corner].vx;
            vertex->n[1] = triangle->normals[corner].vy;
            vertex->n[2] = triangle->normals[corner].vz;
            vertex->n[3] = (sint16)triangle->normal_part[corner];
            vertex->tex[0] = triangle->page;
            vertex->tex[1] = triangle->clut;
            vertex->tex[2] = triangle->shaded != 0;
            vertex->tex[3] = triangle->kind;
            if (cache->source->kind == ANIMATION_RESOURCE_EMD)
            {
                if (triangle->sector > 65535 || triangle->source_indices[corner] >= EMD_PROJECTED_VERTEX_CAPACITY)
                {
                    abort();
                }
                vertex->tex[3] = (uint16)triangle->sector;
            }
            vertex->extra[0] = (float)group;
            vertex->extra[1] = (float)triangle->image_origin;
            vertex->extra[2] = (float)triangle->image_size;
            vertex->extra[3] = triangle->image_size ? (triangle->image_partition ? 3.0f : 1.0f) : 0.0f;
            vertex->rect[0] = (uint16)triangle->source_indices[corner];
            vertex->rect[1] = (uint16)(triangle->source_indices[corner] >> 16);
        }
    }
}

static void hd_model_mesh(HD_CACHE *cache)
{
    if (cache->gpu.mesh || !cache->count)
    {
        return;
    }
    if (cache->count > 0xFFFFFFFFu / 3)
    {
        abort();
    }
    cache->gpu.mesh = vid_mesh_create_16(cache->count * 3);
    VID_VERTEX16 *vertices = vid_mesh_data_16(cache->gpu.mesh);
    if (!cache->gpu.mesh || !vertices)
    {
        abort();
    }
    hd_mesh_pack(cache, vertices, 0);
    vid_mesh_commit(cache->gpu.mesh);
    vid_mesh_static(cache->gpu.mesh);
}

static void hd_world_upload(void)
{
    if (world_vertices > world_capacity)
    {
        uint32 capacity = world_capacity ? world_capacity : 4096;
        while (capacity < world_vertices)
        {
            if (capacity > 0xFFFFFFFFu / 2)
            {
                capacity = world_vertices;
                break;
            }
            capacity *= 2;
        }
        VID_GEOMETRY *mesh = vid_mesh_create_16(capacity);
        if (!mesh || !vid_mesh_data_16(mesh))
        {
            abort();
        }
        vid_mesh_free(world_mesh.mesh);
        world_mesh.mesh = mesh;
        world_capacity = capacity;
        world_uploaded = 0;
    }
    if (world_uploaded < world_vertices)
    {
        VID_VERTEX16 *vertices = vid_mesh_data_16(world_mesh.mesh);
        for (const HD_GROUP *group = world_groups; group; group = group->next)
        {
            if (group->first >= world_uploaded)
            {
                hd_mesh_pack(group->cache, vertices + group->first, group->id);
            }
        }
        vid_mesh_commit_range(world_mesh.mesh, world_uploaded, world_vertices - world_uploaded);
        world_uploaded = world_vertices;
        ++hd_world_stats[2];
    }
    hd_world_stats[0] = world_count;
    hd_world_stats[1] = world_vertices;
}

static uint32 hd_model_values(uint32 count)
{
    uint64 required = (uint64)model_value_count + count;
    if (required > 128u * 4096u)
    {
        abort();
    }
    if (required > model_value_capacity)
    {
        uint32 capacity = model_value_capacity ? model_value_capacity : 128;
        while (capacity < required)
        {
            capacity *= 2;
        }
        float *values = realloc(model_values, (size_t)capacity * 4 * sizeof(float));
        if (!values)
        {
            abort();
        }
        model_values = values;
        model_value_capacity = capacity;
    }
    uint32 first = model_value_count;
    memset(model_values + first * 4, 0, (size_t)count * 4 * sizeof(float));
    model_value_count += count;
    return first;
}

static uint8 hd_shadow_inverse(const MATRIXF *matrix, MATRIXF *inverse);

static void hd_model_prepare(const HD_MODELS *models, uint32 count, const MATRIXF *camera, float phase)
{
    if (!count)
    {
        return;
    }
    if (count > models->count || !models->order)
    {
        abort();
    }
    hd_model_bind(models, count);
    if (models->used > model_base_capacity)
    {
        uint32 *bases = realloc(model_bases, (size_t)models->used * sizeof(*bases));
        if (!bases)
        {
            abort();
        }
        model_bases = bases;
        model_base_capacity = models->used;
    }
    for (uint32 i = 0; i < count; ++i)
    {
        uint32 slot = models->order[i];
        if (slot >= models->used)
        {
            abort();
        }
        const HD_MODEL *model = &models->models[slot];
        if (model->source->kind == ANIMATION_RESOURCE_EMD)
        {
            if (model->parts != 1 || model->sector_capacity > (128u * 4096u - 3) / 2)
            {
                abort();
            }
            uint32 base = hd_model_values(3 + 2 * model->sector_capacity);
            model_bases[slot] = base;
            MATRIXF world, transform;
            hd_history_matrix(&model->poses[0], model->poses[0].epoch == snapshot_epoch ? phase : 1, &world);
            CompMatrixf(camera, &world, &transform);
            for (uint32 row = 0; row < 3; ++row)
            {
                float *data = model_values + (base + row) * 4;
                memcpy(data, transform.m[row], 3 * sizeof(float));
                data[3] = transform.t[row];
            }
            for (uint32 sector = 0; sector < model->sector_capacity; ++sector)
            {
                const HD_SECTOR *state = &model->sectors[sector];
                if (!state->ready || state->stamp != model->stamp)
                {
                    continue;
                }
                float color_phase = state->epoch == snapshot_epoch ? phase : 1;
                HD_FOG fog = hd_fog_mix(state, color_phase);
                uint32 colors = hd_model_values(state->count);
                float *data = model_values + (base + 3 + sector * 2) * 4;
                data[0] = (float)colors;
                data[1] = (float)state->count;
                data[2] = fog.start;
                data[3] = fog.scale;
                memcpy(data + 4, fog.far, 3 * sizeof(float));
                for (uint32 vertex = 0; vertex < state->count; ++vertex)
                {
                    for (uint32 channel = 0; channel < 3; ++channel)
                    {
                        model_values[(colors + vertex) * 4 + channel] = hd_mix(state->previous[vertex][channel], state->current[vertex][channel], color_phase);
                    }
                }
            }
            continue;
        }
        if ((uint64)model->parts * 11 + model->damage_count > 128u * 4096u)
        {
            abort();
        }
        uint32 base = hd_model_values(model->parts * 11 + model->damage_count);
        model_bases[slot] = base;
        for (uint32 part = 0; part < model->parts; ++part)
        {
            MATRIXF world, transform;
            hd_model_pose(model, part, model->poses[part].epoch == snapshot_epoch ? phase : 1, &world);
            CompMatrixf(camera, &world, &transform);
            HD_LIGHT light;
            hd_light_mix(&model->lights[part], phase, &light);
            if (model->articulated || model->anchor)
            {
                MATRIXF original, inverse, delta, directions = {0};
                hd_history_matrix(&model->poses[part], phase, &original);
                if (hd_shadow_inverse(&original, &inverse))
                {
                    memcpy(directions.m, light.light, sizeof(directions.m));
                    MulMatrix0f(&inverse, &world, &delta);
                    MulMatrix0f(&directions, &delta, &directions);
                    memcpy(light.light, directions.m, sizeof(light.light));
                }
            }
            float *data = model_values + (base + part * 11) * 4;
            for (uint32 row = 0; row < 3; ++row)
            {
                memcpy(data + row * 4, transform.m[row], 3 * sizeof(float));
                data[row * 4 + 3] = transform.t[row];
                memcpy(data + (row + 3) * 4, light.light[row], 3 * sizeof(float));
                memcpy(data + (row + 6) * 4, light.color[row], 3 * sizeof(float));
            }
            memcpy(data + 9 * 4, light.input, 3 * sizeof(float));
            memcpy(data + 10 * 4, light.back, 3 * sizeof(float));
        }
        for (uint32 damage = 0; damage < model->damage_count; ++damage)
        {
            float *data = model_values + (base + model->parts * 11 + damage) * 4;
            data[0] = (float)(model->damage[damage] & 65535);
            data[1] = (float)(model->damage[damage] >> 16);
        }
    }
}

static uint32 hd_world_parameters(const HD_MODELS *models, uint32 count)
{
    uint32 base = hd_model_values(world_count);
    for (uint32 i = 0; i < count; ++i)
    {
        uint32 slot = models->order[i];
        const HD_GROUP *group = models->models[slot].group;
        if (group)
        {
            if (group->id >= world_count)
            {
                abort();
            }
            model_values[(base + group->id) * 4] = (float)model_bases[slot];
        }
    }
    return base;
}

static void hd_mesh_indices(HD_MESH *mesh, uint32 first)
{
    if (mesh->index_count > 0xFFFFFFFFu - 3)
    {
        abort();
    }
    if (mesh->index_capacity - mesh->index_count < 3)
    {
        uint64 capacity = mesh->index_capacity ? (uint64)mesh->index_capacity * 2 : 4096;
        if (capacity > 0xFFFFFFFFu || capacity > (size_t)-1 / sizeof(uint32))
        {
            abort();
        }
        VID_INDEX *indices = vid_index_create((uint32)capacity);
        uint32 *data = vid_index_data(indices);
        if (!indices || !data)
        {
            abort();
        }
        if (mesh->index_count)
        {
            memcpy(data, vid_index_data(mesh->indices), (size_t)mesh->index_count * sizeof(*data));
        }
        vid_index_free(mesh->indices);
        mesh->indices = indices;
        mesh->index_capacity = (uint32)capacity;
        mesh->indices_changed = 1;
    }
    uint32 *data = vid_index_data(mesh->indices) + mesh->index_count;
    for (uint32 i = 0; i < 3; ++i)
    {
        uint32 vertex = first + i;
        if (!mesh->indices_changed && (mesh->index_count + i >= mesh->committed_count || data[i] != vertex))
        {
            mesh->indices_changed = 1;
        }
        data[i] = vertex;
    }
    mesh->index_count += 3;
}

static void hd_index_batch(HD_MESH *mesh, uint32 first, uint32 material, const float uniforms[20])
{
    uint32 count = mesh->index_count - first;
    HD_BATCH *last = preview_batch_count > preview_batch_start ? &preview_batches[preview_batch_count - 1] : NULL;
    if (last && last->geometry == mesh && last->material == material && last->first + last->count == first && !memcmp(last->uniforms, uniforms, sizeof(last->uniforms)))
    {
        last->count += count;
    }
    else
    {
        HD_BATCH *batch = hd_batch_create(first, count, material);
        batch->geometry = mesh;
        memcpy(batch->uniforms, uniforms, sizeof(batch->uniforms));
    }
}

static void hd_model_draw(const HD_MODEL *model, uint32 base, uint32 face, const HD_VIEW *view, float projection, uint32 pass)
{
    const HD_TRIANGLE *triangle = &model->geometry->triangles[face];
    uint8 gmd = model->source->kind == ANIMATION_RESOURCE_GMD;
    if ((!gmd && (model->mode >> 16 & 16)) || (gmd && ((!triangle->kind && !(model->flags & 16)) || (triangle->kind == 1 && model->flags & 128))))
    {
        return;
    }
    for (uint32 i = 0; i < 3; ++i)
    {
        uint32 part = triangle->shaded ? triangle->normal_part[i] : model->parts - 1;
        if (triangle->part[i] >= model->parts || part >= model->parts || !model->lights[part].ready || model->lights[part].stamp != model->stamp)
        {
            abort();
        }
    }
    HD_CACHE *cache = model->geometry;
    hd_model_mesh(cache);
    uint32 first = cache->gpu.index_count;
    hd_mesh_indices(&cache->gpu, face * 3);
    uint32 material = pass == 2 ? 2 + (hd_triangle_page(model, triangle) >> 5 & 3) : pass;
    if (gmd && hd_triangle_semi(model, triangle))
    {
        material += 7;
    }
    float uniforms[20] = {2 * projection / view->area.w, 2 * projection / view->area.h, 2 * (view->center[0] - view->area.x) / view->area.w - 1, 1 - 2 * (view->center[1] - view->area.y) / view->area.h, (float)base, (float)model->parts, (float)model->style, (float)model->source->kind, (float)pass, (float)model->damage_count, (float)(base + model->parts * 11), model->caster ? 0.0f : 1.0f};
    hd_index_batch(&cache->gpu, first, material, uniforms);
    model_vertices += 3;
    ++hd_preview_kind_counts[model->source->kind];
    if (pass == 2)
    {
        ++hd_preview_semi_faces;
    }
}

static void hd_emd_mesh(const HD_MODEL *model, uint32 base, const HD_PATCH *patch, const HD_VIEW *view, float projection, uint32 pass)
{
    if (model->source->kind != ANIMATION_RESOURCE_EMD || model->parts != 1 || patch->sector >= model->sector_capacity)
    {
        abort();
    }
    const HD_SECTOR *state = &model->sectors[patch->sector];
    if (!state->ready || state->stamp != model->stamp)
    {
        return;
    }
    HD_CACHE *cache = model->geometry;
    uint32 index = hd_emd_face_index(cache, patch->sector, patch->face);
    const HD_TRIANGLE *triangle = &cache->triangles[index];
    uint32 count = triangle->kind ? 2 : 1;
    if (count == 2 && (index + 1 >= cache->count || cache->triangles[index + 1].sector != patch->sector || cache->triangles[index + 1].face != patch->face || !cache->triangles[index + 1].half))
    {
        abort();
    }
    HD_MESH *mesh = model->group ? &world_mesh : &cache->gpu;
    uint32 offset = model->group ? model->group->first : 0;
    if (!model->group)
    {
        hd_model_mesh(cache);
    }
    uint32 first = mesh->index_count;
    for (uint32 half = 0; half < count; ++half)
    {
        const HD_TRIANGLE *part = &cache->triangles[index + half];
        for (uint32 vertex = 0; vertex < 3; ++vertex)
        {
            if (part->source_indices[vertex] >= state->count)
            {
                abort();
            }
        }
        hd_mesh_indices(mesh, offset + (index + half) * 3);
    }
    uint8 background = model->source->sector_id == 240;
    uint32 material = background && !pass ? 6 : pass == 2 ? 2 + (triangle->page >> 5 & 3) : pass;
    float uniforms[20] = {2 * projection / view->area.w, 2 * projection / view->area.h, 2 * (view->center[0] - view->area.x) / view->area.w - 1, 1 - 2 * (view->center[1] - view->area.y) / view->area.h, (float)base, 0, 0, (float)ANIMATION_RESOURCE_EMD, (float)pass, (float)background, model->group ? 1.0f : 0.0f, background ? 0.0f : 1.0f};
    hd_index_batch(mesh, first, material, uniforms);
    emd_vertices += count * 3;
    hd_preview_kind_counts[ANIMATION_RESOURCE_EMD] += count;
}

static void hd_mesh_upload(HD_MESH *mesh)
{
    if (mesh->ordered)
    {
        if (mesh->ordered_count && (mesh->ordered_changed || mesh->ordered_count != mesh->ordered_committed))
        {
            vid_index_commit(mesh->ordered, mesh->ordered_count);
            mesh->ordered_committed = mesh->ordered_count;
        }
        mesh->committed_count = mesh->index_count;
        mesh->ordered_changed = 0;
    }
    else if (mesh->index_count && (mesh->indices_changed || mesh->index_count != mesh->committed_count))
    {
        vid_index_commit(mesh->indices, mesh->index_count);
        mesh->committed_count = mesh->index_count;
    }
    mesh->indices_changed = 0;
}

static void hd_model_upload(void)
{
    if (model_value_count)
    {
        uint32 rows = (model_value_count + 127) / 128;
        if (rows > model_texture_rows)
        {
            uint32 capacity = model_texture_rows ? model_texture_rows : 1;
            while (capacity < rows)
            {
                capacity *= 2;
            }
            vid_tex_free(model_parameters);
            model_parameters = vid_tex_create_fmt(128, capacity, VID_RGBA32F);
            if (!model_parameters)
            {
                abort();
            }
            model_texture_rows = capacity;
            vid_mat_data(shadow_material)->aux[0] = model_parameters;
            vid_mat_commit(shadow_material);
            for (uint32 i = 0; i < 13; ++i)
            {
                vid_mat_data(model_materials[i])->aux[0] = model_parameters;
                vid_mat_commit(model_materials[i]);
            }
        }
        memcpy(vid_tex_data(model_parameters), model_values, (size_t)model_value_count * 4 * sizeof(float));
        vid_tex_commit_rows(model_parameters, 0, rows);
    }
    hd_world_upload();
    hd_mesh_upload(&world_mesh);
    for (HD_CACHE *cache = geometry_cache; cache; cache = cache->next)
    {
        hd_mesh_upload(&cache->gpu);
    }
}

static void hd_emd_patch_draw(const HD_MODEL *model, const HD_PATCH *patch, const HD_VIEW *view, const MATRIXF *camera, float projection, float phase, uint32 pass)
{
    if (model->source->kind != ANIMATION_RESOURCE_EMD || model->parts != 1 || patch->sector >= model->sector_capacity)
    {
        abort();
    }
    const HD_SECTOR *sector = &model->sectors[patch->sector];
    if (!sector->ready || sector->stamp != model->stamp)
    {
        return;
    }
    uint32 index = hd_emd_face_index(model->geometry, patch->sector, patch->face);
    const HD_TRIANGLE *triangle = &model->geometry->triangles[index];
    const HD_TRIANGLE *second = triangle;
    if (triangle->kind)
    {
        if (index + 1 >= model->geometry->count)
        {
            abort();
        }
        second = &model->geometry->triangles[index + 1];
        if (second->sector != patch->sector || second->face != patch->face || !second->half)
        {
            abort();
        }
    }
    MATRIXF world, transform;
    hd_history_matrix(&model->poses[0], model->poses[0].epoch == snapshot_epoch ? phase : 1, &world);
    CompMatrixf(camera, &world, &transform);
    float source_color[4][3], source_uv[4][2];
    VECTORF positions[4];
    float color_phase = sector->epoch == snapshot_epoch ? phase : 1;
    HD_FOG fog = hd_fog_mix(sector, color_phase);
    for (uint32 i = 0; i < 4; ++i)
    {
        const HD_TRIANGLE *part = i == 3 && triangle->kind ? second : triangle;
        uint32 corner = i == 3 ? (triangle->kind ? 1 : 0) : i;
        const SVECTOR *position = &part->positions[corner];
        positions[i] = (VECTORF){position->vx, position->vy, position->vz};
        source_uv[i][0] = (part->uv[corner] & 255) + 0.5f;
        source_uv[i][1] = (part->uv[corner] >> 8) + 0.5f;
        uint32 vertex = part->source_indices[corner];
        if (vertex >= sector->count)
        {
            abort();
        }
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            source_color[i][channel] = hd_mix(sector->previous[vertex][channel], sector->current[vertex][channel], color_phase);
        }
    }
    uint32 first = preview_used;
    uint32 blend = triangle->page >> 5 & 3;
    uint8 background = model->source->sector_id == 240;
    for (uint32 half = 0; half < (triangle->kind ? 2u : 1u); ++half)
    {
        HD_PARAM polygon[6];
        uint32 count = hd_patch_polygon(patch, half, polygon);
        for (uint32 face = 1; face + 1 < count; ++face)
        {
            HD_PARAM points[3] = {polygon[0], polygon[face], polygon[face + 1]};
            float area = (points[1].x - points[0].x) * (points[2].y - points[0].y) - (points[1].y - points[0].y) * (points[2].x - points[0].x);
            if (fabsf(area) < 0.0000001f)
            {
                continue;
            }
            VID_VERTEX2D *vertices = hd_vertex_reserve();
            for (uint32 i = 0; i < 3; ++i)
            {
                float x = points[i].x, y = points[i].y;
                float weights[4] = {1 - x - y, x, y, 0};
                if (half)
                {
                    weights[0] = 0;
                    weights[1] = 1 - y;
                    weights[2] = 1 - x;
                    weights[3] = x + y - 1;
                }
                VECTORF local = {0}, screen;
                float color[3] = {0};
                VID_VERTEX2D *vertex = &vertices[i];
                *vertex = (VID_VERTEX2D){0};
                for (uint32 source = 0; source < 4; ++source)
                {
                    float weight = weights[source];
                    local.vx += positions[source].vx * weight;
                    local.vy += positions[source].vy * weight;
                    local.vz += positions[source].vz * weight;
                    vertex->uv[0] += source_uv[source][0] * weight;
                    vertex->uv[1] += source_uv[source][1] * weight;
                    for (uint32 channel = 0; channel < 3; ++channel)
                    {
                        color[channel] += source_color[source][channel] * weight;
                    }
                }
                RotTransf(&transform, &local, &screen);
                ProjectVertexf(&screen, 2.0f * projection / view->area.w, 2.0f * projection / view->area.h, 1, 65535, vertex->pos);
                vertex->pos[0] += (2.0f * (view->center[0] - view->area.x) / view->area.w - 1.0f) * screen.vz;
                vertex->pos[1] += (1.0f - 2.0f * (view->center[1] - view->area.y) / view->area.h) * screen.vz;
                if (background)
                {
                    vertex->pos[2] = vertex->pos[3] * 0.9999f;
                }
                hd_fog_color(&fog, screen.vz, color);
                for (uint32 channel = 0; channel < 3; ++channel)
                {
                    vertex->color[channel] = (uint8)hd_clamp(color[channel], 255);
                }
                vertex->color[3] = 255;
                vertex->alpha = pass != 2 ? 1 : blend == 0 ? 0.5f : blend == 3 ? 0.25f : 1;
                vertex->tex[0] = triangle->page;
                vertex->tex[1] = triangle->clut;
                vertex->tex[2] = (uint16)pass;
                vertex->tex[3] = (triangle->image_size ? 2 : 0) | (triangle->image_partition ? 8 : 0);
                vertex->rect[0] = triangle->image_origin;
                vertex->rect[1] = triangle->image_size;
            }
            ++hd_preview_kind_counts[ANIMATION_RESOURCE_EMD];
        }
    }
    hd_batch(first, background && !pass ? 6 : pass == 2 ? 2 + blend : pass == 1 ? 1 : 0);
}

static void hd_preview_object(const VIEW *view, const HD_MODEL *model, const MATRIXF *camera, float projection, float phase, uint32 selected, uint32 pass)
{
    const ANIMATION_RESOURCE *source = model->source;
    if (!source)
    {
        return;
    }
    uint8 background = source->kind == ANIMATION_RESOURCE_EMD && source->sector_id == 240;
    if (background != (pass == 3))
    {
        return;
    }
    uint32 mask = pass == 3 ? 0 : pass;
    uint32 parts = model->parts;
    if (parts > preview_matrix_capacity)
    {
        if ((uint64)parts * sizeof(*preview_matrices) > (size_t)-1)
        {
            abort();
        }
        MATRIXF *matrices = realloc(preview_matrices, parts * sizeof(*matrices));
        if (!matrices)
        {
            abort();
        }
        preview_matrices = matrices;
        HD_LIGHT *lights = realloc(preview_lights, parts * sizeof(*lights));
        if (!lights)
        {
            abort();
        }
        preview_lights = lights;
        preview_matrix_capacity = parts;
    }
    if (preview_prepared != model)
    {
        for (uint32 part = 0; part < parts; ++part)
        {
            MATRIXF world;
            float part_phase = model->poses[part].epoch == snapshot_epoch ? phase : 1.0f;
            hd_model_pose(model, part, part_phase, &world);
            CompMatrixf(camera, &world, &preview_matrices[part]);
            hd_light_mix(&model->lights[part], phase, &preview_lights[part]);
        }
        preview_prepared = model;
    }
    HD_CACHE *cache = model->geometry;
    const HD_VIEW *snapshot = &view->render;
    float fx = 2.0f * projection / snapshot->area.w;
    float fy = 2.0f * projection / snapshot->area.h;
    float cx = 2.0f * (snapshot->center[0] - snapshot->area.x) / snapshot->area.w - 1.0f;
    float cy = 1.0f - 2.0f * (snapshot->center[1] - snapshot->area.y) / snapshot->area.h;
    uint8 fog_culled = 0;
    uint32 begin = selected != 0xFFFFFFFF ? selected : 0;
    uint32 end = selected != 0xFFFFFFFF ? selected + 1 : cache->count;
    if (begin > end || end > cache->count)
    {
        abort();
    }
    for (uint32 face = begin; face < end; ++face)
    {
        const HD_TRIANGLE *triangle = &cache->triangles[face];
        if (source->kind == ANIMATION_RESOURCE_HMD && (model->mode >> 16 & 16))
        {
            continue;
        }
        if (source->kind == ANIMATION_RESOURCE_EMD && (uint32)model->mode & 0x20000000)
        {
            continue;
        }
        if ((hd_triangle_semi(model, triangle) != 0) != (mask != 0))
        {
            continue;
        }
        if (source->kind == ANIMATION_RESOURCE_GMD && ((!triangle->kind && !(model->flags & 16)) || (triangle->kind == 1 && model->flags & 128)))
        {
            continue;
        }
        const HD_SECTOR *sector = NULL;
        HD_FOG fog = {0};
        float sector_phase = phase;
        if (source->kind == ANIMATION_RESOURCE_EMD)
        {
            if (triangle->sector >= model->sector_capacity)
            {
                abort();
            }
            sector = &model->sectors[triangle->sector];
            if (!sector->ready || sector->stamp != model->stamp || sector->semi)
            {
                continue;
            }
            if (sector->epoch != snapshot_epoch)
            {
                sector_phase = 1.0f;
            }
            fog = hd_fog_mix(sector, sector_phase);
        }
        VID_VERTEX2D vertices[3];
        float depths[3];
        for (uint32 vertex = 0; vertex < 3; ++vertex)
        {
            if (triangle->part[vertex] >= parts)
            {
                abort();
            }
            const SVECTOR *position = &triangle->positions[vertex];
            VECTORF local = {position->vx, position->vy, position->vz}, screen;
            RotTransf(&preview_matrices[triangle->part[vertex]], &local, &screen);
            depths[vertex] = hd_clamp(screen.vz, 65535.0f);
            vertices[vertex] = (VID_VERTEX2D){0};
            ProjectVertexf(&screen, fx, fy, 1.0f, 65535.0f, vertices[vertex].pos);
            vertices[vertex].pos[0] += cx * screen.vz;
            vertices[vertex].pos[1] += cy * screen.vz;
            if (background)
            {
                vertices[vertex].pos[2] = vertices[vertex].pos[3] * 0.9999f;
            }
            vertices[vertex].uv[0] = (triangle->uv[vertex] & 255) + 0.5f;
            vertices[vertex].uv[1] = (triangle->uv[vertex] >> 8) + 0.5f;
            uint32 blend = hd_triangle_page(model, triangle) >> 5 & 3;
            vertices[vertex].alpha = pass != 2 ? 1.0f : blend == 0 ? 0.5f : blend == 3 ? 0.25f : 1.0f;
            float color[3];
            if (sector)
            {
                uint32 index = triangle->source_indices[vertex];
                if (index >= sector->count)
                {
                    abort();
                }
                for (uint32 channel = 0; channel < 3; ++channel)
                {
                    color[channel] = hd_mix(sector->previous[index][channel], sector->current[index][channel], sector_phase);
                }
                hd_fog_color(&fog, screen.vz, color);
            }
            else
            {
                uint32 part = triangle->shaded ? triangle->normal_part[vertex] : parts - 1;
                if (part >= parts || !model->lights[part].ready || model->lights[part].stamp != model->stamp)
                {
                    abort();
                }
                if (source->kind == ANIMATION_RESOURCE_GMD && (!triangle->kind || model->style & 128))
                {
                    memcpy(color, preview_lights[part].input, sizeof(color));
                }
                else
                {
                    const SVECTOR flat = {4095, 0, 4095, 0};
                    hd_light_color(&preview_lights[part], triangle->shaded ? &triangle->normals[vertex] : &flat, color);
                }
                if (source->kind == ANIMATION_RESOURCE_HMD && triangle->shaded)
                {
                    for (uint32 damage = 0; damage < model->damage_count; ++damage)
                    {
                        if (model->damage[damage] == triangle->source_indices[vertex])
                        {
                            color[1] = color[2] = 0.0f;
                        }
                    }
                }
            }
            for (uint32 channel = 0; channel < 3; ++channel)
            {
                vertices[vertex].color[channel] = (uint8)hd_clamp(color[channel], 255.0f);
            }
            vertices[vertex].color[3] = 255;
            vertices[vertex].tex[0] = hd_triangle_page(model, triangle);
            vertices[vertex].tex[1] = triangle->clut;
            vertices[vertex].tex[2] = (uint16)mask;
            vertices[vertex].tex[3] = (triangle->image_size ? 2 : 0) | (triangle->image_partition ? 8 : 0) | (!model->caster && !background ? 4 : 0);
            vertices[vertex].rect[0] = triangle->image_origin;
            vertices[vertex].rect[1] = triangle->image_size;
        }
        if (sector)
        {
            if (!triangle->half)
            {
                float depth = (depths[0] + depths[1] + depths[2]) * 0.25f;
                fog_culled = fog.face_scale > 0.0f && (depth - fog.start) * fog.face_scale > 4096.0f;
            }
            if (fog_culled)
            {
                continue;
            }
        }
        memcpy(hd_vertex_reserve(), vertices, sizeof(vertices));
        ++hd_preview_kind_counts[source->kind];
    }
}

static float hd_angle_mix(float previous, float current, float phase)
{
    float delta = (float)fmod(current - previous, 6.28318530718f);
    if (delta > 3.14159265359f)
    {
        delta -= 6.28318530718f;
    }
    if (delta < -3.14159265359f)
    {
        delta += 6.28318530718f;
    }
    return previous + delta * phase;
}

static uint8 hd_line_vertices(const HD_EFFECT_HISTORY *history, const HD_VIEW *view, const MATRIXF *camera, float projection, float phase, VID_VERTEX2D vertices[6])
{
    float clip[2][4], offsets[2][2];
    CVECTOR colors[2];
    for (uint32 i = 0; i < 2; ++i)
    {
        const VECTORF *a = &history->previous[i], *b = &history->current[i];
        VECTORF point = {hd_mix(a->vx, b->vx, phase), hd_mix(a->vy, b->vy, phase), hd_mix(a->vz, b->vz, phase)}, screen;
        RotTransf(camera, &point, &screen);
        if (screen.vz <= 1.0f)
        {
            return 0;
        }
        ProjectVertexf(&screen, 2.0f * projection / view->area.w, 2.0f * projection / view->area.h, 1, 65535, clip[i]);
        clip[i][0] += (2.0f * (view->center[0] - view->area.x) / view->area.w - 1.0f) * screen.vz;
        clip[i][1] += (1.0f - 2.0f * (view->center[1] - view->area.y) / view->area.h) * screen.vz;
        for (uint32 axis = 0; axis < 2; ++axis)
        {
            offsets[i][axis] = hd_mix(history->previous_line.offsets[i][axis], history->line.offsets[i][axis], phase);
        }
        const CVECTOR *old = i ? &history->previous_line.end_color : &history->previous_color;
        const CVECTOR *current = i ? &history->line.end_color : &history->color;
        colors[i] = (CVECTOR){(uint8)hd_mix(old->r, current->r, phase), (uint8)hd_mix(old->g, current->g, phase), (uint8)hd_mix(old->b, current->b, phase), 0};
    }
    float dx = (clip[1][0] / clip[1][3] - clip[0][0] / clip[0][3]) * view->area.w * 0.5f + offsets[1][0] - offsets[0][0];
    float dy = -(clip[1][1] / clip[1][3] - clip[0][1] / clip[0][3]) * view->area.h * 0.5f + offsets[1][1] - offsets[0][1];
    float length = sqrtf(dx * dx + dy * dy);
    float nx = length > 0 ? -dy / length * 0.5f : 0.5f;
    float ny = length > 0 ? dx / length * 0.5f : 0;
    static const uint8 corners[6] = {0, 1, 2, 1, 3, 2};
    for (uint32 i = 0; i < 6; ++i)
    {
        uint32 corner = corners[i], end = corner >> 1;
        float side = corner & 1 ? 1.0f : -1.0f;
        VID_VERTEX2D *vertex = &vertices[i];
        *vertex = (VID_VERTEX2D){0};
        memcpy(vertex->pos, clip[end], sizeof(vertex->pos));
        vertex->pos[0] += 2.0f * (offsets[end][0] + 0.5f + side * nx) / view->area.w * clip[end][3];
        vertex->pos[1] -= 2.0f * (offsets[end][1] + 0.5f + side * ny + (length == 0 ? (float)end - 0.5f : 0)) / view->area.h * clip[end][3];
        vertex->color[0] = colors[end].r;
        vertex->color[1] = colors[end].g;
        vertex->color[2] = colors[end].b;
        vertex->alpha = 1;
        vertex->tex[3] = 1;
    }
    return 1;
}

static void hd_cursor_draw(const HD_CURSOR_DRAW *draw, const HD_VIEW *view, float phase)
{
    const HD_CURSOR *history = &draw->history;
    if (history->epoch != snapshot_epoch)
    {
        phase = 1;
    }
    MATRIXF camera;
    hd_camera_matrix(&history->camera, &history->screen, phase, &camera);
    HD_EFFECT_HISTORY line = {0};
    for (uint32 i = 0; i < 2; ++i)
    {
        line.previous[i] = history->previous;
        line.current[i] = history->current;
    }
    memcpy(line.previous_line.offsets, history->previous_offsets, sizeof(history->previous_offsets));
    memcpy(line.line.offsets, history->offsets, sizeof(history->offsets));
    line.previous_color = line.color = line.previous_line.end_color = line.line.end_color = (CVECTOR){(uint8)draw->color, (uint8)(draw->color >> 8), (uint8)(draw->color >> 16), 0};
    VID_VERTEX2D vertices[6];
    if (!hd_line_vertices(&line, view, &camera, hd_mix(history->previous_projection, history->projection, phase), phase, vertices))
    {
        return;
    }
    uint32 first = preview_used;
    for (uint32 i = 0; i < 6; ++i)
    {
        vertices[i].alpha = (draw->semi ? 0.5f : 1) * hd_mix(history->previous_opacity, history->opacity, phase);
    }
    memcpy(hd_vertex_reserve(), vertices, 3 * sizeof(*vertices));
    memcpy(hd_vertex_reserve(), vertices + 3, 3 * sizeof(*vertices));
    hd_batch(first, draw->semi || history->opacity < 1 ? 19 : 18);
}

static void hd_effect_draw(const HD_EFFECT *effect, const HD_VIEW *view, const MATRIXF *camera, float projection, float phase, uint32 pass)
{
    if (effect->history.epoch != snapshot_epoch)
    {
        phase = 1.0f;
    }
    uint32 first = preview_used;
    if (effect->history.kind == 3)
    {
        VID_VERTEX2D line[6];
        if (!hd_line_vertices(&effect->history, view, camera, projection, phase, line))
        {
            return;
        }
        for (uint32 i = 0; i < 6; ++i)
        {
            line[i].alpha = pass == 2 && !(effect->page & 0x60) ? 0.5f : 1.0f;
        }
        memcpy(hd_vertex_reserve(), line, 3 * sizeof(*line));
        memcpy(hd_vertex_reserve(), line + 3, 3 * sizeof(*line));
        hd_batch(first, pass == 2 ? 32 + (effect->page >> 5 & 3) : 30);
        hd_effect_vertices += 6;
        return;
    }
    uint32 count = effect->history.kind == 2 || effect->history.kind == 4 || effect->history.kind == 5 ? 6 : 3;
    hd_vertex_reserve();
    if (count == 6)
    {
        hd_vertex_reserve();
    }
    VID_VERTEX2D *vertices = vid_mesh_data_2d(preview_mesh) + first;
    uint32 blend = effect->page >> 5 & 3;
    static const uint8 corners[6] = {0, 1, 2, 1, 3, 2};
    for (uint32 v = 0; v < count; ++v)
    {
        uint32 i = count == 6 ? corners[v] : v;
        uint32 point_index = effect->history.kind == 2 ? 0 : i;
        const VECTORF *a = &effect->history.previous[point_index], *b = &effect->history.current[point_index];
        VECTORF point = {hd_mix(a->vx, b->vx, phase), hd_mix(a->vy, b->vy, phase), hd_mix(a->vz, b->vz, phase)}, screen;
        RotTransf(camera, &point, &screen);
        VID_VERTEX2D *vertex = &vertices[v];
        *vertex = (VID_VERTEX2D){0};
        ProjectVertexf(&screen, 2.0f * projection / view->area.w, 2.0f * projection / view->area.h, 1, 65535, vertex->pos);
        vertex->pos[0] += (2.0f * (view->center[0] - view->area.x) / view->area.w - 1.0f) * screen.vz;
        vertex->pos[1] += (1.0f - 2.0f * (view->center[1] - view->area.y) / view->area.h) * screen.vz;
        if (effect->history.kind == 1)
        {
            const HD_BILLBOARD_STATE *old = &effect->history.previous_billboard, *current = &effect->history.billboard;
            float radius = hd_mix(old->radius, current->radius, phase);
            float angle = hd_angle_mix(old->angles[i], current->angles[i], phase);
            vertex->pos[0] += 2.0f * radius * cosf(angle) / view->area.w * screen.vz;
            vertex->pos[1] += 2.0f * radius * sinf(angle) / view->area.h * screen.vz;
        }
        else if (effect->history.kind == 2)
        {
            const HD_SPRITE_STATE *old = &effect->history.previous_sprite, *current = &effect->history.sprite;
            float x = i & 1 ? hd_mix(old->right, current->right, phase) : hd_mix(old->left, current->left, phase);
            float y = i & 2 ? hd_mix(old->bottom, current->bottom, phase) : hd_mix(old->top, current->top, phase);
            float angle = hd_angle_mix(old->angle, current->angle, phase), c = cosf(angle), s = sinf(angle);
            vertex->pos[0] += 2.0f * (c * x - s * y) / view->area.w * screen.vz;
            vertex->pos[1] -= 2.0f * (s * x + c * y + hd_mix(old->offset_y, current->offset_y, phase)) / view->area.h * screen.vz;
        }
        vertex->uv[0] = (effect->uv[i] & 255) + 0.5f;
        vertex->uv[1] = (effect->uv[i] >> 8) + 0.5f;
        const CVECTOR *old = &effect->history.previous_color, *current = &effect->history.color;
        if (effect->history.kind == 5)
        {
            old = &effect->history.previous_colors[i];
            current = &effect->history.colors[i];
        }
        vertex->color[0] = effect->raw ? 128 : (uint8)hd_mix(old->r, current->r, phase);
        vertex->color[1] = effect->raw ? 128 : (uint8)hd_mix(old->g, current->g, phase);
        vertex->color[2] = effect->raw ? 128 : (uint8)hd_mix(old->b, current->b, phase);
        vertex->alpha = pass != 2 ? 1.0f : blend == 0 ? 0.5f : blend == 3 ? 0.25f : 1.0f;
        vertex->tex[0] = effect->page;
        vertex->tex[1] = effect->clut;
        vertex->tex[2] = (uint16)pass;
        vertex->tex[3] = !effect->textured | (effect->textured && effect->history.image_size ? 2 : 0);
        vertex->rect[0] = effect->history.image_origin;
        vertex->rect[1] = effect->history.image_size;
    }
    hd_batch(first, effect->decal ? (pass == 2 ? 26 + blend : pass == 1 ? 25 : 24) : effect->cull ? (pass == 2 ? 2 + blend : pass == 1 ? 1 : 0) : effect->overlay ? (pass == 2 ? 19 + blend : 18) : pass == 2 ? 32 + blend : pass == 1 ? 31 : 30);
    hd_effect_vertices += count;
}

static void hd_infrared_draw(const HD_IR_DRAW *draw, float phase)
{
    if (draw->camera.epoch != snapshot_epoch || draw->effect.history.epoch != snapshot_epoch)
    {
        phase = 1;
    }
    MATRIXF camera;
    hd_camera_matrix(&draw->camera, &draw->view.screen, phase, &camera);
    float projection = hd_mix(draw->view.previous_projection, draw->view.projection, phase);
    HD_EFFECT effect = draw->effect;
    if (draw->retiring)
    {
        effect.page = 0;
    }
    uint32 first = preview_used;
    hd_effect_draw(&effect, &draw->view, &camera, projection, phase, effect.semi || draw->retiring ? 2 : 0);
    if (draw->retiring)
    {
        VID_VERTEX2D *vertices = vid_mesh_data_2d(preview_mesh);
        for (uint32 idx = first; idx < preview_used; ++idx)
        {
            vertices[idx].alpha = 1 - phase;
        }
    }
}

static float hd_ui_scale(const PSX_RECT *source, const VID_RECT *target, const DISPLAY_CONFIGURATION *display)
{
    if (source->w <= 0 || source->h <= 0 || target->w <= 0 || target->h <= 0 || !display->width || !display->height)
    {
        return 1.0f;
    }
    float pixel_aspect = (4.0f / 3.0f) * display->height / display->width;
    return ((float)source->w / source->h) * pixel_aspect * ((float)target->h / target->w);
}

static void hd_ui_frame(HD_UI *ui, const HD_VIEW *snapshot, uint8 global)
{
    if (!global && snapshot->letterbox.ready)
    {
        sint16 height = (sint16)display_configuration.height;
        ui->area.y = ui->primitive.clip[1] >= height ? height : 0;
        ui->area.h = height;
    }
}

static void hd_ui_draw(const HD_UI *ui, uint32 pass, float aspect, float shift)
{
    const GpuDrawPrimitive *primitive = &ui->primitive;
    const PSX_RECT *area = &ui->area;
    if (area->w <= 0 || area->h <= 0 || primitive->count < 2 || primitive->count > 4)
    {
        return;
    }
    float positions[4][2];
    uint32 corners[4] = {0, 1, 2, 3};
    for (uint32 i = 0; i < primitive->count; ++i)
    {
        positions[i][0] = (float)primitive->vertex[i].x;
        positions[i][1] = (float)primitive->vertex[i].y;
    }
    uint32 count = primitive->count;
    if (count == 2)
    {
        float dx = positions[1][0] - positions[0][0], dy = positions[1][1] - positions[0][1];
        float length = sqrtf(dx * dx + dy * dy);
        float nx = length > 0.0f ? -dy / length * 0.5f : 0.5f;
        float ny = length > 0.0f ? dx / length * 0.5f : 0.0f;
        float ax = positions[0][0] + 0.5f, ay = positions[0][1] + 0.5f;
        float bx = positions[1][0] + 0.5f, by = positions[1][1] + 0.5f;
        if (length == 0.0f)
        {
            by += 1.0f;
        }
        positions[0][0] = ax - nx;
        positions[0][1] = ay - ny;
        positions[1][0] = ax + nx;
        positions[1][1] = ay + ny;
        positions[2][0] = bx - nx;
        positions[2][1] = by - ny;
        positions[3][0] = bx + nx;
        positions[3][1] = by + ny;
        corners[0] = corners[1] = 0;
        corners[2] = corners[3] = 1;
        count = 4;
    }
    uint8 packed = ui->rectangle && !ui->image.w && (primitive->flags & GPU_DRAW_TEXTURE) && primitive->count == 4 && primitive->vertex[0].u >= 0 && primitive->vertex[0].v >= 0 && primitive->vertex[3].u > primitive->vertex[0].u && primitive->vertex[3].v > primitive->vertex[0].v && primitive->vertex[3].u <= 256 && primitive->vertex[3].v <= 256;
    uint32 first = preview_used;
    const uint32 indices[6] = {0, 1, 2, 1, 3, 2};
    uint32 blend = primitive->page >> 5 & 3;
    float alpha = pass == 2 ? (blend == 0 ? 0.5f : blend == 3 ? 0.25f : 1.0f) : 1.0f;
    for (uint32 triangle = 0; triangle < (count == 4 ? 2u : 1u); ++triangle)
    {
        VID_VERTEX2D *vertices = hd_vertex_reserve();
        for (uint32 i = 0; i < 3; ++i)
        {
            uint32 index = indices[triangle * 3 + i];
            const GpuDrawVertex *source = &primitive->vertex[corners[index]];
            VID_VERTEX2D *vertex = &vertices[i];
            *vertex = (VID_VERTEX2D){0};
            vertex->pos[0] = 2.0f * (positions[index][0] - area->x) / area->w - 1.0f;
            vertex->pos[1] = 1.0f - 2.0f * (positions[index][1] - area->y) / area->h;
            vertex->pos[3] = 1.0f;
            vertex->uv[0] = (float)source->u;
            vertex->uv[1] = (float)source->v;
            vertex->alpha = alpha;
            for (uint32 channel = 0; channel < 3; ++channel)
            {
                vertex->color[channel] = (uint8)(source->rgb >> (16 - channel * 8));
            }
            vertex->tex[0] = primitive->page;
            vertex->tex[1] = primitive->clut;
            if (packed)
            {
                vertex->rect[0] = (uint16)(primitive->vertex[0].u | primitive->vertex[0].v << 8);
                vertex->rect[1] = (uint16)((primitive->vertex[3].u - 1) | (primitive->vertex[3].v - 1) << 8);
            }
        }
    }
    float uniforms[20] = {0};
    for (uint32 i = 0; i < 4; ++i)
    {
        uniforms[i] = (float)primitive->clip[i];
    }
    uniforms[4] = (float)((primitive->texture_window & 31) << 3);
    uniforms[5] = (float)((primitive->texture_window >> 5 & 31) << 3);
    uniforms[6] = (float)((primitive->texture_window >> 10 & 31) << 3);
    uniforms[7] = (float)((primitive->texture_window >> 15 & 31) << 3);
    uniforms[8] = (float)primitive->flags;
    uniforms[9] = (primitive->flags & GPU_DRAW_TEXTURE) ? (float)pass : 0.0f;
    uniforms[12] = (float)area->x;
    uniforms[13] = (float)area->y;
    uniforms[14] = (float)area->w;
    uniforms[15] = (float)area->h;
    uniforms[16] = aspect;
    uniforms[17] = ui->anchor * (1.0f - aspect) + shift * aspect;
    if (ui->rectangle && (primitive->flags & GPU_DRAW_TEXTURE) && primitive->count == 4)
    {
        uniforms[8] = (float)(primitive->flags | 32u);
        uniforms[10] = (float)primitive->vertex[0].u;
        uniforms[11] = (float)primitive->vertex[0].v;
        uniforms[18] = (float)(primitive->vertex[3].u - 1);
        uniforms[19] = (float)(primitive->vertex[3].v - 1);
    }
    if (packed)
    {
        uniforms[8] = (float)(primitive->flags | 32u | 128u);
        uniforms[10] = uniforms[11] = uniforms[18] = uniforms[19] = 0;
    }
    if (ui->image.w > 0 && ui->image.h > 0)
    {
        uniforms[8] = (float)(primitive->flags | 64u);
        uniforms[10] = ui->image.x;
        uniforms[11] = ui->image.y;
        uniforms[18] = ui->image.x + ui->image.w - 1;
        uniforms[19] = ui->image.y + ui->image.h - 1;
    }
    hd_ui_batch(first, pass == 4 ? 23 : pass == 3 ? 8 : pass == 2 ? 8 + blend : 7, uniforms);
    hd_ui_vertices += preview_used - first;
}

static void hd_ui(const HD_UI *ui, float aspect, float shift)
{
    uint32 flags = ui->primitive.flags;
    if (flags & GPU_DRAW_BLEND)
    {
        if ((flags & GPU_DRAW_TEXTURE) && (ui->primitive.page >> 5 & 3) != 2)
        {
            hd_ui_draw(ui, (ui->primitive.page >> 5 & 3) ? 4 : 3, aspect, shift);
            return;
        }
        if (flags & GPU_DRAW_TEXTURE)
        {
            hd_ui_draw(ui, 1, aspect, shift);
        }
        hd_ui_draw(ui, 2, aspect, shift);
    }
    else
    {
        hd_ui_draw(ui, 0, aspect, shift);
    }
}

static void hd_movie_draw(const VID_RECT *area)
{
    const PSX_RECT *image = &movie_snapshot.image;
    if (image->w <= 0 || image->h <= 0)
    {
        return;
    }
    if (movie_snapshot.format)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF HD: embedded movie requires 16-bit display mode\n"));
        abort();
    }
    float aspect = hd_ui_scale(&movie_snapshot.canvas, area, &display_configuration);
    float shift = hd_scanout_aspect(&aspect, movie_snapshot.canvas.w);
    if (image->x < 0 || image->y < 0 || image->x + image->w > GPU_VRAM_WIDTH || image->y + image->h > GPU_VRAM_HEIGHT)
    {
        abort();
    }
    // sample the complete image so filtering crosses device page boundaries
    HD_UI ui = {.area = movie_snapshot.canvas, .image = *image};
    GpuDrawPrimitive *primitive = &ui.primitive;
    primitive->count = 4;
    primitive->flags = GPU_DRAW_TEXTURE | GPU_DRAW_RAW;
    primitive->page = 256;
    primitive->clip[0] = ui.area.x;
    primitive->clip[1] = ui.area.y;
    primitive->clip[2] = ui.area.x + ui.area.w;
    primitive->clip[3] = ui.area.y + ui.area.h;
    for (uint32 i = 0; i < 4; ++i)
    {
        sint32 x = image->x + (i & 1 ? image->w : 0), y = image->y + (i & 2 ? image->h : 0);
        primitive->vertex[i] = (GpuDrawVertex){x, y, x, y, 0x808080};
    }
    hd_ui_draw(&ui, 0, aspect, shift);
}

#if defined(_DEBUG)
static void hd_ui_probe(void)
{
    if (hd_ui_probe_checked)
    {
        return;
    }
    const uint32 expected[32] = {0xFF0000, 0, 0xFF0000, 0xFF0000, 0, 0, 0xFF0000, 0xFF0000, 0xFF0000, 0, 0x0000FF, 0, 0xFF0000, 0xFF0000, 0, 0, 0x000080, 0xFF0000, 0x7F7F7F, 0x400080, 0xFF0000, 0xFF0000, 0x7F7FFF, 0xFFFFFF, 0x7F7F7F, 0xFF0000, 0xFF00FF, 0xFF0000, 0xFF0040, 0xFF0040, 0xFF00FF, 0xFF0040};
    VID_TEXTURE *texture = vid_tex_create_fmt(32, 1, VID_RGBA5551);
    VID_TARGET *target = vid_target_create();
    VID_SAMPLE *sample = vid_sample_create();
    VID_MATERIAL *materials[6] = {0};
    if (!texture || !target || !sample)
    {
        abort();
    }
    uint16 *texels = (uint16 *)vid_tex_data(texture);
    memset(texels, 0, 32 * sizeof(*texels));
    texels[0] = 31 << 11;
    texels[16] = (31 << 1) | 1;
    texels[17] = 1;
    vid_tex_commit(texture);
    for (uint32 i = 0; i < 6; ++i)
    {
        materials[i] = vid_mat_create();
        if (!materials[i])
        {
            abort();
        }
        *vid_mat_data(materials[i]) = *vid_mat_read(preview_materials[i == 5 ? 23 : 7 + i]);
        vid_mat_data(materials[i])->texture = texture;
        vid_mat_commit(materials[i]);
    }
    const VID_RECT viewport = {0, 0, 384, 216};
    const DISPLAY_CONFIGURATION display = {384, 240, 0};
    for (uint32 test = 0; test < sizeof(expected) / sizeof(expected[0]); ++test)
    {
        HD_UI ui = {
            .area = {0, 0, 384, 240}
        };
        GpuDrawPrimitive *primitive = &ui.primitive;
        primitive->count = 4;
        primitive->page = 256;
        primitive->clip[2] = 384;
        primitive->clip[3] = 240;
        for (uint32 i = 0; i < 4; ++i)
        {
            primitive->vertex[i] = (GpuDrawVertex){(i & 1) ? 384 : 0, (i & 2) ? 240 : 0, 0, 0, 0xFF0000};
        }
        float x = 192.5f, y = 108.5f;
        uint32 pass = 0;
        if (test == 1 || test == 2)
        {
            x = 24.5f;
        }
        if (test == 3 || test == 4)
        {
            x = 360.5f;
        }
        ui.anchor = test == 2 || test == 4 ? -1 : test == 3 ? 1 : 0;
        if (test == 5 || test == 6)
        {
            primitive->clip[0] = 200;
            if (test == 6)
            {
                x = 270.5f;
            }
        }
        if ((test >= 7 && test <= 11) || test >= 15)
        {
            primitive->flags = GPU_DRAW_TEXTURE;
            for (uint32 i = 0; i < 4; ++i)
            {
                primitive->vertex[i].rgb = test == 8 || test == 9 ? 0x00FF00 : 0x808080;
                primitive->vertex[i].u = test == 11 ? 8 : test >= 15 ? 16 : 0;
            }
            if (test == 8 || test == 10 || test >= 15)
            {
                primitive->flags |= GPU_DRAW_RAW;
            }
            if (test == 10)
            {
                primitive->texture_window = 2 | (2 << 10);
            }
            if (test >= 15)
            {
                primitive->flags |= GPU_DRAW_BLEND;
                pass = test == 15 ? 1 : 2;
            }
        }
        if (test >= 12 && test <= 14)
        {
            primitive->count = 2;
            primitive->vertex[0] = (GpuDrawVertex){test == 13 ? 192 : 80, 120, 0, 0, 0xFF0000};
            primitive->vertex[1] = (GpuDrawVertex){test == 13 ? 192 : 304, 120, 0, 0, 0xFF0000};
            if (test == 14)
            {
                y = 112.5f;
            }
        }
        if (test >= 17)
        {
            ui.area.y = 240;
            primitive->flags = test == 18 ? GPU_DRAW_BLEND : 0;
            primitive->page = 2 << 5;
            primitive->clip[1] = 240;
            primitive->clip[3] = 480;
            for (uint32 i = 0; i < 4; ++i)
            {
                primitive->vertex[i] = (GpuDrawVertex){i & 1 ? 400 : -16, i & 2 ? 496 : 224, 0, 0, test == 18 ? 0x808080 : 0xFF0000};
            }
            x = test == 17 ? 24.5f : 360.5f;
            pass = test == 18 ? 2 : 0;
        }
        if (test >= 19)
        {
            ui = (HD_UI){
                .area = {0, 0, 384, 240}
            };
            primitive = &ui.primitive;
            primitive->count = 4;
            primitive->flags = test == 19 ? GPU_DRAW_BLEND : 0;
            primitive->clip[2] = 384;
            primitive->clip[3] = 240;
            for (uint32 i = 0; i < 4; ++i)
            {
                primitive->vertex[i] = (GpuDrawVertex){i & 1 ? 384 : 0, i & 2 ? 240 : 0, 0, 0, 0xFF0000};
            }
            x = 192.5f;
            y = 108.5f;
            pass = test == 19 ? 2 : 0;
        }
        if (test >= 21)
        {
            primitive->flags = GPU_DRAW_TEXTURE | GPU_DRAW_BLEND | GPU_DRAW_RAW;
            primitive->page = 256;
            for (uint32 i = 0; i < 4; ++i)
            {
                primitive->vertex[i].u = test == 21 ? 0 : test == 22 ? 16 : test == 23 ? 8 : 17;
            }
        }
        if (test >= 25)
        {
            primitive->page |= (test == 25 || test == 26 || test >= 30 ? 1 : 3) << 5;
            if (test == 29)
            {
                primitive->flags &= ~GPU_DRAW_RAW;
            }
            for (uint32 i = 0; i < 4; ++i)
            {
                primitive->vertex[i].u = test == 25 || test == 27 || test >= 30 ? 0 : 16;
                primitive->vertex[i].rgb = test == 29 ? 0x0000FF : 0x808080;
            }
        }
        preview_used = preview_batch_count = preview_batch_start = 0;
        if (test >= 21)
        {
            hd_ui(&ui, 1, 0);
        }
        else
        {
            hd_ui_draw(&ui, pass, test >= 17 ? 1 : hd_ui_scale(&ui.area, &viewport, &display), 0);
        }
        if (test == 19 || test == 20)
        {
            if (test == 20)
            {
                primitive->clip[0] = 300;
            }
            for (uint32 i = 0; i < 4; ++i)
            {
                primitive->vertex[i].rgb = test == 19 ? 0x0000FF : 0x00FF00;
            }
            hd_ui_draw(&ui, pass, 1, 0);
            if (preview_batch_count != (test == 19 ? 1u : 2u))
            {
                ++hd_ui_probe_failures;
            }
        }
        if (test >= 30)
        {
            for (uint32 i = 0; i < 4; ++i)
            {
                primitive->vertex[i].u = 16;
            }
            if (test == 31)
            {
                primitive->page = 256 | (3 << 5);
            }
            hd_ui(&ui, 1, 0);
            if (preview_batch_count != 1)
            {
                ++hd_ui_probe_failures;
            }
        }
        vid_mesh_commit(preview_mesh);
        if (!vid_begin(0, 0, 0) || !vid_target_select_offscreen_size(target, 384, 216))
        {
            abort();
        }
        vid_viewport(viewport);
        uint32 background = test == 18 || test >= 21 ? 0xFFFFFF : 0;
        if (test == 25 || test == 27)
        {
            background = 0x0000FF;
        }
        else if (test == 26 || test == 28 || test == 29)
        {
            background = 0xFF0000;
        }
        vid_clear_viewport((background >> 16 & 255) / 255.0f, (background >> 8 & 255) / 255.0f, (background & 255) / 255.0f, 0);
        for (uint32 i = 0; i < preview_batch_count; ++i)
        {
            const HD_BATCH *batch = &preview_batches[i];
            vid_uniforms(batch->uniforms, 5);
            if (!vid_draw(preview_mesh, batch->first, batch->count, materials[batch->material == 23 ? 5 : batch->material - 7]))
            {
                abort();
            }
        }
        if (!vid_sample(sample, x / viewport.w, y / viewport.h) || !vid_end())
        {
            abort();
        }
        uint32 pixel = vid_sample_color(sample);
        hd_ui_probe_pixels[test] = pixel;
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            sint32 actual = pixel >> (channel * 8) & 255;
            sint32 reference = expected[test] >> (channel * 8) & 255;
            if (actual < reference - 1 || actual > reference + 1)
            {
                ++hd_ui_probe_failures;
            }
        }
    }
    for (uint32 i = 0; i < 6; ++i)
    {
        vid_mat_free(materials[i]);
    }
    vid_sample_free(sample);
    vid_target_free(target);
    vid_tex_free(texture);
    hd_ui_probe_checked = 1;
}
#endif

#if defined(_DEBUG)
static void hd_effect_probe(void)
{
    if (hd_effect_probe_checked)
    {
        return;
    }
    const uint32 expected[31] = {0xFF0000, 0, 0x7F007F, 0xFF0000, 0x800080, 0, 0xFF0000, 0, 0xFF0000, 0, 0xFF0000, 0, 0xFF0000, 0, 0x7F007F, 0xFF0000, 0xFF0000, 0, 0xFF0000, 0, 0xFFFF00, 0x7E0081, 0x7F007F, 0, 0xFF0000, 0xFF0000, 0, 0x800000, 0xFF0000, 0, 0x800000};
    VID_TARGET *target = vid_target_create();
    VID_SAMPLE *sample = vid_sample_create();
    if (!target || !sample)
    {
        abort();
    }
    MATRIXF camera;
    IdentityMatrixf(&camera);
    HD_VIEW view = {
        .area = {0, 0, 384, 240},
          .center = {192, 120}
    };
    const VECTORF points[3] = {
        {-40, -40, 100},
        {40,  -40, 100},
        {0,   40,  100},
    };
    for (uint32 test = 0; test < 31; ++test)
    {
        HD_EFFECT effect = {0};
        effect.history.epoch = test == 5 ? snapshot_epoch - 1 : snapshot_epoch;
        effect.history.previous_color = (CVECTOR){255, 0, 0, 0};
        effect.history.color = test == 2 ? (CVECTOR){0, 0, 255, 0} : effect.history.previous_color;
        for (uint32 i = 0; i < 3; ++i)
        {
            effect.history.previous[i] = points[i];
            effect.history.current[i] = points[i];
            effect.history.current[i].vx += 100;
        }
        float phase = test == 0 || test == 5 ? 0.0f : test == 2 ? 0.5f : 1.0f;
        float x = test == 2 ? 252.5f : test == 3 || test == 4 ? 312.5f : 192.5f;
        float y = 120.5f;
        if (test >= 6)
        {
            effect.history.kind = 1;
            effect.history.previous_billboard.radius = test == 6 ? 40.0f : 4.0f;
            effect.history.billboard.radius = test == 6 ? 40.0f : 8.0f;
            for (uint32 i = 0; i < 3; ++i)
            {
                effect.history.previous[i] = (VECTORF){0, 0, 100};
                effect.history.current[i] = (VECTORF){100, 0, 100};
                effect.history.previous_billboard.angles[i] = effect.history.billboard.angles[i] = i * (6.28318530718f / 3.0f);
            }
            phase = 0.5f;
            x = test == 6 ? 252.5f : 266.5f;
        }
        if (test >= 8)
        {
            effect.history.kind = 2;
            effect.history.previous_sprite = (HD_SPRITE_STATE){.left = -4, .right = 4, .top = -20, .bottom = 20};
            effect.history.sprite = effect.history.previous_sprite;
            effect.history.sprite.left = -8;
            effect.history.sprite.right = 8;
            x = test == 8 || test == 11 ? 252.5f : 266.5f;
            if (test == 10)
            {
                effect.history.previous_sprite.angle = effect.history.sprite.angle = 1.57079632679f;
            }
            if (test == 11)
            {
                effect.history.previous_sprite.offset_y = effect.history.sprite.offset_y = 30;
            }
        }
        if (test >= 12)
        {
            effect.history.kind = 3;
            effect.history.previous[0] = (VECTORF){-40, 0, 100};
            effect.history.previous[1] = (VECTORF){40, 0, 100};
            effect.history.current[0] = (VECTORF){60, 0, 100};
            effect.history.current[1] = (VECTORF){140, 0, 100};
            effect.history.previous_line.end_color = effect.history.line.end_color = test == 14 ? (CVECTOR){0, 0, 255, 0} : effect.history.color;
            x = test == 13 ? 316.5f : 252.5f;
            if (test >= 15)
            {
                effect.history.previous[0] = effect.history.previous[1] = (VECTORF){0, 0, 100};
                effect.history.current[0] = effect.history.current[1] = (VECTORF){100, 0, 100};
                if (test == 15)
                {
                    effect.history.previous_line.offsets[0][0] = -4;
                    effect.history.previous_line.offsets[1][0] = 4;
                    effect.history.line.offsets[0][0] = -8;
                    effect.history.line.offsets[1][0] = 8;
                }
                if (test == 17)
                {
                    effect.history.previous[0].vz = effect.history.current[0].vz = 0;
                }
            }
        }
        if (test >= 18)
        {
            effect.history.kind = 4;
            for (uint32 i = 0; i < 4; ++i)
            {
                effect.history.previous[i] = (VECTORF){i & 1 ? 40 : -40, i & 2 ? 40 : -40, 100};
                effect.history.current[i] = effect.history.previous[i];
                effect.history.current[i].vx += 100;
            }
            if (test == 19)
            {
                effect.history.current[3].vx -= 80;
            }
            x = 280.5f;
            y = 140.5f;
        }
        preview_used = preview_batch_count = preview_batch_start = 0;
        if (test >= 20)
        {
            effect.history.kind = 5;
            effect.overlay = 1;
            x = 252.5f;
            y = 120.5f;
            for (uint32 i = 0; i < 4; ++i)
            {
                effect.history.previous_colors[i] = (CVECTOR){255, 0, 0, 0};
                effect.history.colors[i] = test == 22 || (test == 21 && (i & 1)) ? (CVECTOR){0, 0, 255, 0} : effect.history.previous_colors[i];
                if (test == 21)
                {
                    effect.history.previous_colors[i] = effect.history.colors[i];
                }
            }
            if (test == 20)
            {
                HD_EFFECT occluder = {
                    .history = {.kind = 4, .epoch = snapshot_epoch, .color = {0, 255, 0, 0}, .previous_color = {0, 255, 0, 0}}
                };
                for (uint32 i = 0; i < 4; ++i)
                {
                    occluder.history.previous[i] = occluder.history.current[i] = (VECTORF){i & 1 ? 100 : -100, i & 2 ? 100 : -100, 50};
                }
                hd_effect_draw(&occluder, &view, &camera, 120, phase, 0);
                effect.page = 1 << 5;
            }
        }
        if (test >= 28)
        {
            HD_IR_DRAW draw = {.view = view};
            draw.effect.cull = 1;
            draw.effect.history.epoch = snapshot_epoch;
            draw.effect.history.previous_color = draw.effect.history.color = (CVECTOR){255, 0, 0, 0};
            for (uint32 i = 0; i < 3; ++i)
            {
                draw.effect.history.previous[i] = (VECTORF){points[i].vx * 0.25f, points[i].vy * 0.25f, 100};
                draw.effect.history.current[i] = draw.effect.history.previous[i];
                draw.effect.history.current[i].vx += 100;
            }
            MATRIX pose = {
                {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}},
                {0,            0,            0           }
            };
            draw.view.screen = pose;
            draw.view.previous_projection = draw.view.projection = 120;
            hd_history_push(&draw.camera, &pose, 1, snapshot_epoch);
            pose.t[0] = 20;
            hd_history_push(&draw.camera, &pose, 2, snapshot_epoch);
            if (test == 30)
            {
                draw.retiring = 1;
                memcpy(draw.effect.history.previous, draw.effect.history.current, sizeof(draw.effect.history.previous));
                draw.camera.previous = draw.camera.current;
            }
            camera.t[0] = 500;
            hd_infrared_draw(&draw, 0.5f);
            x = test == 28 ? 228.5f : test == 29 ? 246.5f : 264.5f;
        }
        else if (test >= 25)
        {
            HD_CURSOR_DRAW cursor = {.color = 0x0000FF};
            cursor.history.previous_opacity = cursor.history.opacity = 1;
            cursor.history.ready = 1;
            cursor.history.epoch = snapshot_epoch;
            cursor.history.previous = (VECTORF){0, 0, 100};
            cursor.history.current = (VECTORF){100, 0, 100};
            cursor.history.previous_projection = cursor.history.projection = 120;
            MATRIX pose = {
                {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}},
                {0,            0,            0           }
            };
            cursor.history.screen = pose;
            hd_history_push(&cursor.history.camera, &pose, 1, snapshot_epoch);
            pose.t[0] = 20;
            hd_history_push(&cursor.history.camera, &pose, 2, snapshot_epoch);
            cursor.history.previous_offsets[0][0] = cursor.history.offsets[0][0] = -10;
            cursor.history.previous_offsets[1][0] = cursor.history.offsets[1][0] = 10;
            if (test == 27)
            {
                cursor.history.previous = cursor.history.current;
                cursor.history.camera.previous = cursor.history.camera.current;
                cursor.history.opacity = 0;
            }
            camera.t[0] = 500;
            hd_cursor_draw(&cursor, &view, 0.5f);
            x = test == 25 ? 228.5f : test == 27 ? 264.5f : 246.5f;
        }
        else
        {
            hd_effect_draw(&effect, &view, &camera, 120, phase, test == 4 || test == 20 ? 2 : 0);
            if (test >= 23)
            {
                x = test == 23 ? 292.5f : 237.5f;
            }
        }
        if (test >= 23)
        {
            hd_world_aspect(0, 0.75f, 0);
        }
        vid_mesh_commit(preview_mesh);
        if (!vid_begin(0, 0, 0) || !vid_target_select_offscreen_size(target, 384, 240))
        {
            abort();
        }
        vid_viewport((VID_RECT){0, 0, 384, 240});
        vid_clear_viewport(0, 0, test == 4 ? 1.0f : 0.0f, 0);
        vid_clear_depth();
        vid_uniforms(NULL, 0);
        for (uint32 i = 0; i < preview_batch_count; ++i)
        {
            const HD_BATCH *batch = &preview_batches[i];
            if (!vid_draw(preview_mesh, batch->first, batch->count, preview_materials[batch->material]))
            {
                abort();
            }
        }
        if (!vid_sample(sample, x / 384, y / 240) || !vid_end())
        {
            abort();
        }
        uint32 pixel = vid_sample_color(sample);
        hd_effect_probe_pixels[test] = pixel;
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            sint32 actual = pixel >> (channel * 8) & 255;
            sint32 reference = expected[test] >> (channel * 8) & 255;
            if (actual < reference - 1 || actual > reference + 1)
            {
                ++hd_effect_probe_failures;
            }
        }
    }
    vid_sample_free(sample);
    vid_target_free(target);
    hd_effect_probe_checked = 1;
}

static void hd_emd_probe(void)
{
    if (hd_emd_probe_checked)
    {
        return;
    }
    static const uint32 expected[6] = {0xFFFFFF, 0x008000, 0xFFFFFF, 0, 0xFF0000, 0};
    VID_TEXTURE *texture = vid_tex_create_fmt(2, 1, VID_RGBA5551);
    VID_TARGET *target = vid_target_create();
    VID_SAMPLE *sample = vid_sample_create();
    VID_MATERIAL *materials[7] = {0};
    VID_MATERIAL *gpu_materials[7] = {0};
    if (!texture || !target || !sample)
    {
        abort();
    }
    uint16 *texels = (uint16 *)vid_tex_data(texture);
    texels[0] = 0xFFFF;
    texels[1] = 0xFFFE;
    vid_tex_commit(texture);
    for (uint32 i = 0; i < 7; ++i)
    {
        materials[i] = vid_mat_create();
        if (!materials[i])
        {
            abort();
        }
        VID_MATERIAL_DATA *data = vid_mat_data(materials[i]);
        *data = *vid_mat_read(preview_materials[i]);
        data->texture = texture;
        vid_mat_commit(materials[i]);
        gpu_materials[i] = vid_mat_create();
        if (!gpu_materials[i])
        {
            abort();
        }
        *vid_mat_data(gpu_materials[i]) = *data;
        vid_mat_data(gpu_materials[i])->shader = model_shader;
    }
    MATRIX fixed = {
        {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}},
        {0,            0,            0           }
    };
    MATRIXF camera;
    IdentityMatrixf(&camera);
    HD_HISTORY pose = {0};
    hd_history_push(&pose, &fixed, 1, snapshot_epoch);
    HD_TRIANGLE triangles[2] = {0};
    const SVECTOR positions[4] = {
        {-40, 40,  100, 0},
        {-40, -40, 100, 0},
        {40,  40,  100, 0},
        {40,  -40, 100, 0},
    };
    static const uint8 indices[2][3] = {
        {0, 1, 2},
        {1, 3, 2},
    };
    for (uint32 half = 0; half < 2; ++half)
    {
        triangles[half].kind = 1;
        triangles[half].half = (uint8)half;
        triangles[half].page = 256;
        for (uint32 i = 0; i < 3; ++i)
        {
            triangles[half].source_indices[i] = indices[half][i];
            triangles[half].positions[i] = positions[indices[half][i]];
        }
    }
    HD_CACHE cache = {.triangles = triangles, .count = 2};
    ANIMATION_RESOURCE source = {.kind = ANIMATION_RESOURCE_EMD};
    HD_SECTOR sector = {.ready = 1, .stamp = 1, .epoch = snapshot_epoch, .count = 4};
    HD_MODEL model = {.source = &source, .geometry = &cache, .poses = &pose, .parts = 1, .sectors = &sector, .sector_capacity = 1, .stamp = 1};
    HD_VIEW view = {
        .area = {0, 0, 384, 240},
          .center = {192, 120}
    };
    cache.source = &source;
    uint32 order = 0;
    HD_MODELS models = {.models = &model, .count = 1, .used = 1, .order = &order};
    for (uint32 test = 0; test < 8; ++test)
    {
        HD_PATCH patch = {.count = 4};
        source.sector_id = test == 0 ? 240 : 0;
        sector.epoch = test == 7 ? snapshot_epoch + 1 : snapshot_epoch;
        pose.epoch = sector.epoch;
        pose.current.stretch.t[0] = test >= 6 ? 12 : 0;
        for (uint32 i = 0; i < 4; ++i)
        {
            patch.weights[i][i] = 1;
            for (uint32 channel = 0; channel < 3; ++channel)
            {
                sector.previous[i][channel] = test >= 6 ? (float)(40 + i * 20 + channel * 10) : test == 1 && channel != 1 ? 0 : 128;
                sector.current[i][channel] = test >= 6 ? (float)(80 + i * 30 + channel * 7) : sector.previous[i][channel];
            }
        }
        sector.fog = sector.previous_fog = (HD_FOG){.start = 4096};
        if (test == 4 || test >= 6)
        {
            sector.fog = sector.previous_fog = (HD_FOG){
                .start = 11, .scale = 64, .far = {255, 0, 0}
            };
        }
        if (test == 5)
        {
            patch.weights[2][0] = patch.weights[2][2] = 0.5f;
            patch.weights[3][1] = patch.weights[3][3] = 0.5f;
        }
        for (uint32 half = 0; half < 2; ++half)
        {
            for (uint32 i = 0; i < 3; ++i)
            {
                triangles[half].uv[i] = test == 2 ? 1 : 0;
                static const sint16 depths[4] = {100, 130, 110, 160};
                triangles[half].positions[i].vz = test >= 6 ? depths[indices[half][i]] : 100;
            }
        }
        preview_used = preview_batch_count = preview_batch_start = 0;
        hd_emd_patch_draw(&model, &patch, &view, &camera, 120, 0.5f, test == 1 ? 2 : test == 2 || test == 3 ? 1 : 0);
        vid_mesh_commit(preview_mesh);
        if (!vid_begin(0, 0, 0) || !vid_target_select_offscreen_size(target, 384, 240))
        {
            abort();
        }
        vid_viewport((VID_RECT){0, 0, 384, 240});
        vid_clear_viewport(0, 0, 0, 0);
        vid_clear_depth();
        vid_uniforms(NULL, 0);
        for (uint32 i = 0; i < preview_batch_count; ++i)
        {
            const HD_BATCH *batch = &preview_batches[i];
            if (!vid_draw(preview_mesh, batch->first, batch->count, materials[batch->material]))
            {
                abort();
            }
        }
        if (!vid_sample(sample, 200.5f / 384, 130.5f / 240) || !vid_end())
        {
            abort();
        }
        uint32 pixel = vid_sample_color(sample);
        if (test < 6)
        {
            hd_emd_probe_pixels[test] = pixel;
        }
        for (uint32 channel = 0; test < 6 && channel < 3; ++channel)
        {
            sint32 actual = pixel >> (channel * 8) & 255;
            sint32 reference = expected[test] >> (channel * 8) & 255;
            if (actual < reference - 1 || actual > reference + 1)
            {
                ++hd_emd_probe_failures;
            }
        }
        if (test != 5)
        {
            for (uint32 path = 0; path < 2; ++path)
            {
                // native EMD emits full source faces before the original affine subdivision
                uint32 pass = test == 1 ? 2 : test == 2 || test == 3 ? 1 : 0;
                preview_batch_count = preview_batch_start = 0;
                model_value_count = cache.gpu.index_count = world_mesh.index_count = 0;
                model.group = path ? hd_world_group(NULL, NULL, &cache, 0) : NULL;
                hd_model_prepare(&models, 1, &camera, 0.5f);
                hd_emd_mesh(&model, path ? hd_world_parameters(&models, 1) : model_bases[0], &patch, &view, 120, pass);
                hd_model_upload();
                if (!path)
                {
                    vid_index_commit(cache.gpu.indices, cache.gpu.index_count);
                }
                for (uint32 i = 0; i < 7; ++i)
                {
                    vid_mat_data(gpu_materials[i])->aux[0] = model_parameters;
                    vid_mat_commit(gpu_materials[i]);
                }
                if (!vid_begin(0, 0, 0) || !vid_target_select_offscreen_size(target, 384, 240))
                {
                    abort();
                }
                vid_viewport((VID_RECT){0, 0, 384, 240});
                vid_clear_viewport(0, 0, 0, 0);
                vid_clear_depth();
                for (uint32 batch = 0; batch < preview_batch_count; ++batch)
                {
                    const HD_BATCH *range = &preview_batches[batch];
                    VID_MATERIAL *material = gpu_materials[range->material];
                    vid_uniforms(range->uniforms, 3);
                    vid_pass(material);
                    if (!vid_submit(range->geometry->mesh, range->geometry->ordered ? range->geometry->ordered : range->geometry->indices, range->first, range->count))
                    {
                        abort();
                    }
                }
                if (!vid_sample(sample, 200.5f / 384, 130.5f / 240) || !vid_end())
                {
                    abort();
                }
                uint32 gpu_pixel = vid_sample_color(sample);
                for (uint32 channel = 0; channel < 3; ++channel)
                {
                    sint32 actual = gpu_pixel >> (channel * 8) & 255;
                    sint32 reference = pixel >> (channel * 8) & 255;
                    if (actual < reference - 1 || actual > reference + 1)
                    {
                        ++hd_emd_probe_failures;
                    }
                }
                if (test >= 6 && !pixel)
                {
                    ++hd_emd_probe_failures;
                }
                hd_world_forget(&cache);
                model.group = NULL;
            }
            vid_mesh_free(cache.gpu.mesh);
            cache.gpu.mesh = NULL;
        }
    }
    vid_index_free(cache.gpu.indices);
    vid_index_free(cache.gpu.ordered);
    for (uint32 i = 0; i < 7; ++i)
    {
        vid_mat_free(gpu_materials[i]);
        vid_mat_free(materials[i]);
    }
    vid_sample_free(sample);
    vid_target_free(target);
    vid_tex_free(texture);
    hd_emd_probe_checked = 1;
}
#endif

#if defined(_DEBUG)
static void hd_model_probe(void)
{
    if (hd_model_probe_checked)
    {
        return;
    }
    VID_TEXTURE *texture = vid_tex_create_fmt(2, 1, VID_RGBA5551);
    VID_TARGET *target = vid_target_create();
    VID_SAMPLE *samples[9];
    VID_MATERIAL *materials[2][6];
    if (!texture || !target)
    {
        abort();
    }
    uint16 *texels = (uint16 *)vid_tex_data(texture);
    texels[0] = 0xFFFF;
    texels[1] = 0xFFFE;
    vid_tex_commit(texture);
    for (uint32 i = 0; i < 9; ++i)
    {
        samples[i] = vid_sample_create();
        if (!samples[i])
        {
            abort();
        }
    }
    for (uint32 path = 0; path < 2; ++path)
    {
        for (uint32 i = 0; i < 6; ++i)
        {
            materials[path][i] = vid_mat_create();
            if (!materials[path][i])
            {
                abort();
            }
            *vid_mat_data(materials[path][i]) = *vid_mat_read(preview_materials[i]);
            vid_mat_data(materials[path][i])->texture = texture;
            vid_mat_data(materials[path][i])->shader = path ? model_shader : preview_shader;
        }
    }
    MATRIX fixed = {
        {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}},
        {0,            0,            0           }
    };
    MATRIXF camera;
    IdentityMatrixf(&camera);
    HD_HISTORY poses[3] = {0};
    HD_LIGHT_HISTORY lights[3] = {0};
    for (uint32 part = 0; part < 3; ++part)
    {
        fixed.t[0] = (sint32)part * 8 - 8;
        hd_history_push(&poses[part], &fixed, 1, snapshot_epoch);
        fixed.t[1] = (sint32)part * 4;
        hd_history_push(&poses[part], &fixed, 2, snapshot_epoch);
        lights[part].ready = 1;
        lights[part].stamp = 2;
        lights[part].epoch = snapshot_epoch;
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            lights[part].previous.light[channel][channel] = lights[part].current.light[channel][channel] = 1;
            lights[part].previous.color[channel][channel] = lights[part].current.color[channel][channel] = 1;
            lights[part].previous.input[channel] = lights[part].current.input[channel] = 128 + part * 16;
            lights[part].previous.back[channel] = 0.125f;
            lights[part].current.back[channel] = 0.25f;
        }
    }
    static const SVECTOR positions[3] = {
        {-90, 70,  100, 0},
        {-90, -70, 100, 0},
        {90,  70,  100, 0},
    };
    for (uint32 test = 0; test < 8; ++test)
    {
        ANIMATION_RESOURCE source = {.kind = test & 1 ? ANIMATION_RESOURCE_HMD : ANIMATION_RESOURCE_GMD};
        HD_TRIANGLE triangle = {.page = (uint16)(256 | (test == 2 ? 2 : test >= 4 ? test - 4 : 0) << 5), .kind = (uint8)(test % 3), .shaded = test != 0 && test != 1, .semi = test == 2 || test >= 4};
        for (uint32 i = 0; i < 3; ++i)
        {
            triangle.positions[i] = positions[i];
            triangle.normals[i] = (SVECTOR){1024, 2048, 4095, 0};
            triangle.part[i] = (uint16)i;
            triangle.normal_part[i] = (uint16)((i + 1) % 3);
            triangle.source_indices[i] = 0xABCD1234;
            triangle.uv[i] = test == 6 ? 1 : 0;
        }
        HD_CACHE cache = {.source = &source, .triangles = &triangle, .count = 1};
        HD_MODEL model = {.source = &source, .geometry = &cache, .poses = poses, .lights = lights, .parts = 3, .stamp = 2, .mode = test >= 4 ? 0 : 0x10000, .style = test == 6 ? 128 : 0, .flags = 16};
        if (test == 7)
        {
            model.damage_count = 1;
            model.damage[0] = 0xABCD1234;
        }
        VIEW view = {
            .render = {.area = {0, 0, 384, 240}, .center = {184, 116}}
        };
        uint32 order = 0;
        HD_MODELS models = {.models = &model, .count = 1, .used = 1, .order = &order};
        uint32 pass = test == 6 ? 1 : hd_triangle_semi(&model, &triangle) ? 2 : 0;
        uint32 material = pass == 2 ? 2 + (hd_triangle_page(&model, &triangle) >> 5 & 3) : 0;
        uint32 expected[9];
        uint32 contributions = 0;
        for (uint32 path = 0; path < 2; ++path)
        {
            preview_used = preview_batch_count = preview_batch_start = 0;
            preview_prepared = NULL;
            if (!path)
            {
                hd_preview_object(&view, &model, &camera, 120, 0.5f, 0, pass);
                hd_batch(0, material);
                vid_mesh_commit(preview_mesh);
            }
            else
            {
                model_value_count = 0;
                hd_model_prepare(&models, 1, &camera, 0.5f);
                hd_model_draw(&model, model_bases[0], 0, &view.render, 120, pass);
                hd_model_upload();
                vid_index_commit(cache.gpu.indices, cache.gpu.index_count);
                vid_mat_data(materials[1][material])->aux[0] = model_parameters;
            }
            hd_world_aspect(0, test >= 4 ? 0.75f : 1, 0);
            vid_mat_commit(materials[path][material]);
            if (!vid_begin(0, 0, 0) || !vid_target_select_offscreen_size(target, 384, 240))
            {
                abort();
            }
            vid_viewport((VID_RECT){0, 0, 384, 240});
            vid_clear_viewport(0.125f, 0.25f, 0.5f, 0);
            vid_clear_depth();
            for (uint32 i = 0; i < preview_batch_count; ++i)
            {
                const HD_BATCH *batch = &preview_batches[i];
                vid_uniforms(path ? batch->uniforms : NULL, path ? 3 : 0);
                vid_pass(materials[path][material]);
                if (!vid_submit(path ? cache.gpu.mesh : preview_mesh, path ? cache.gpu.indices : NULL, batch->first, batch->count))
                {
                    abort();
                }
            }
            for (uint32 i = 0; i < 9; ++i)
            {
                vid_sample(samples[i], (100.5f + (i % 3) * 55) / 384, (80.5f + (i / 3) * 35) / 240);
            }
            if (!vid_end())
            {
                abort();
            }
            for (uint32 i = 0; i < 9; ++i)
            {
                uint32 pixel = vid_sample_color(samples[i]);
                if (!path)
                {
                    expected[i] = pixel;
                    contributions += pixel != 0x204080;
                    continue;
                }
                hd_model_probe_pixels[test] = pixel;
                for (uint32 channel = 0; channel < 3; ++channel)
                {
                    sint32 actual = pixel >> (channel * 8) & 255;
                    sint32 reference = expected[i] >> (channel * 8) & 255;
                    if (actual < reference - 1 || actual > reference + 1)
                    {
                        ++hd_model_probe_failures;
                    }
                }
            }
        }
        if (!contributions)
        {
            ++hd_model_probe_failures;
        }
        vid_mesh_free(cache.gpu.mesh);
        vid_index_free(cache.gpu.indices);
        vid_index_free(cache.gpu.ordered);
    }
    for (uint32 path = 0; path < 2; ++path)
    {
        for (uint32 i = 0; i < 6; ++i)
        {
            vid_mat_free(materials[path][i]);
        }
    }
    for (uint32 i = 0; i < 9; ++i)
    {
        vid_sample_free(samples[i]);
    }
    vid_tex_free(texture);
    vid_target_free(target);
    hd_model_probe_checked = 1;
}
#endif

static uint8 hd_view_ready(const VIEW *view, const HD_MODELS *models)
{
    const HD_VIEW *snapshot = &view->render;
    uint8 world = models && (models->count || models->effect_count || models->cursor_count || models->infrared_count) && view->frame && view->frame->render.ready;
    return (world || (models && models->ui_count) || (snapshot->flags & 1)) && snapshot->ready && snapshot->active && snapshot->area.w > 0 && snapshot->area.h > 0;
}

static uint8 hd_blended(const HD_MODELS *models, const HD_ORDER *order)
{
    if (order->screen == 2)
    {
        const HD_EFFECT *effect = &models->effects[order->face];
        return !effect->overlay && !effect->cull && !effect->decal;
    }
    if (order->screen || order->patch)
    {
        return 0;
    }
    const HD_MODEL *model = &models->models[order->model];
    return model->source->kind == ANIMATION_RESOURCE_GMD && hd_triangle_semi(model, &model->geometry->triangles[hd_cache_face(model->geometry, order->face)]);
}

static sint32 hd_blend_compare(const void *left, const void *right)
{
    const HD_BLEND_ORDER *a = left, *b = right;
    if (a->depth != b->depth)
    {
        return a->depth > b->depth ? -1 : 1;
    }
    return a->serial < b->serial ? -1 : a->serial > b->serial;
}

static uint32 hd_blend_order(const HD_MODELS *models, const MATRIXF *camera, float phase)
{
    if (models->ordered_count > blend_capacity)
    {
        if ((uint64)models->ordered_count * sizeof(*blend_order) > (size_t)-1)
        {
            abort();
        }
        HD_BLEND_ORDER *data = realloc(blend_order, (size_t)models->ordered_count * sizeof(*data));
        if (!data)
        {
            abort();
        }
        blend_order = data;
        blend_capacity = models->ordered_count;
    }
    uint32 count = 0;
    for (uint32 i = 0; i < models->ordered_count; ++i)
    {
        const HD_ORDER *order = &models->ordered[i];
        if (!hd_blended(models, order))
        {
            continue;
        }
        float depth = 0;
        if (order->screen == 2)
        {
            const HD_EFFECT_HISTORY *history = &models->effects[order->face].history;
            float alpha = history->epoch == snapshot_epoch ? phase : 1;
            uint32 points = history->kind == 1 || history->kind == 2 ? 1 : history->kind == 3 ? 2 : history->kind == 4 ? 4 : 3;
            for (uint32 vertex = 0; vertex < points; ++vertex)
            {
                const VECTORF *a = &history->previous[vertex], *b = &history->current[vertex];
                VECTORF world = {hd_mix(a->vx, b->vx, alpha), hd_mix(a->vy, b->vy, alpha), hd_mix(a->vz, b->vz, alpha)}, point;
                RotTransf(camera, &world, &point);
                depth += point.vz / points;
            }
        }
        else
        {
            const HD_MODEL *model = &models->models[order->model];
            const HD_TRIANGLE *triangle = &model->geometry->triangles[hd_cache_face(model->geometry, order->face)];
            for (uint32 vertex = 0; vertex < 3; ++vertex)
            {
                const HD_HISTORY *history = &model->poses[triangle->part[vertex]];
                MATRIXF matrix;
                hd_history_matrix(history, history->epoch == snapshot_epoch ? phase : 1, &matrix);
                const SVECTOR *position = &triangle->positions[vertex];
                VECTORF local = {position->vx, position->vy, position->vz}, world, point;
                RotTransf(&matrix, &local, &world);
                RotTransf(camera, &world, &point);
                depth += point.vz / 3;
            }
        }
        blend_order[count++] = (HD_BLEND_ORDER){order, depth, i};
    }
    if (count > 1)
    {
        qsortPSX(blend_order, count, sizeof(*blend_order), hd_blend_compare);
    }
    return count;
}

static void hd_draw_records(const VIEW *view, const HD_MODELS *models, const HD_VIEW *snapshot, const MATRIXF *camera, float projection, float phase, const VID_RECT *area, uint8 global)
{
    uint32 batch_begin = preview_batch_count;
    uint32 first;
    uint8 world_ready = view->frame && view->frame->render.ready;
    uint32 world_count = world_ready ? models->count : 0;
    hd_model_prepare(models, world_count, camera, phase);
    uint32 world_base = hd_world_parameters(models, world_count);
    uint32 blended_count = world_ready ? hd_blend_order(models, camera, phase) : 0;
    for (uint32 ordered = 0; ordered < models->ordered_count; ++ordered)
    {
        const HD_ORDER *order = &models->ordered[ordered];
        if (world_ready && hd_blended(models, order))
        {
            continue;
        }
        if (order->screen == 5)
        {
            hd_infrared_draw(&models->infrared[order->face], phase);
            continue;
        }
        if (order->screen == 4)
        {
            hd_cursor_draw(&models->cursors[order->face], snapshot, phase);
            continue;
        }
        if (order->screen == 2)
        {
            if (view->frame && view->frame->render.ready)
            {
                const HD_EFFECT *effect = &models->effects[order->face];
                if (effect->semi && effect->textured)
                {
                    hd_effect_draw(effect, snapshot, camera, projection, phase, 1);
                }
                hd_effect_draw(effect, snapshot, camera, projection, phase, effect->semi ? 2 : 0);
            }
            continue;
        }
        if (order->screen == 1)
        {
            HD_UI full = models->ui[order->face];
            hd_ui_frame(&full, snapshot, global);
            const HD_UI *primitive = &full;
            float aspect = global ? 1.0f : hd_ui_scale(&primitive->area, area, &display_configuration);
            float shift = global ? 0 : hd_scanout_aspect(&aspect, primitive->area.w);
            hd_ui(primitive, aspect, shift);
            continue;
        }
        ++hd_preview_ordered_faces;
        if (!world_count)
        {
            continue;
        }
        const HD_MODEL *model = &models->models[order->model];
        if (order->patch)
        {
            if (order->patch > models->patch_count)
            {
                abort();
            }
            const HD_PATCH *patch = &models->patches[order->patch - 1];
            if (patch->sector >= model->sector_capacity)
            {
                abort();
            }
            if (model->sectors[patch->sector].semi)
            {
                if (hd_native())
                {
                    hd_emd_mesh(model, model->group ? world_base : model_bases[order->model], patch, snapshot, projection, 1);
                    hd_emd_mesh(model, model->group ? world_base : model_bases[order->model], patch, snapshot, projection, 2);
                }
                else
                {
                    hd_emd_patch_draw(model, patch, snapshot, camera, projection, phase, 1);
                    hd_emd_patch_draw(model, patch, snapshot, camera, projection, phase, 2);
                }
            }
            else
            {
                if (hd_native())
                {
                    hd_emd_mesh(model, model->group ? world_base : model_bases[order->model], patch, snapshot, projection, 0);
                }
                else
                {
                    hd_emd_patch_draw(model, patch, snapshot, camera, projection, phase, 0);
                }
            }
            continue;
        }
        uint32 face = hd_cache_face(model->geometry, order->face);
        const HD_TRIANGLE *triangle = &model->geometry->triangles[face];
        if (model->source->kind != ANIMATION_RESOURCE_EMD)
        {
            if (hd_triangle_semi(model, triangle))
            {
                hd_model_draw(model, model_bases[order->model], face, snapshot, projection, 1);
                hd_model_draw(model, model_bases[order->model], face, snapshot, projection, 2);
            }
            else
            {
                hd_model_draw(model, model_bases[order->model], face, snapshot, projection, 0);
            }
            continue;
        }
        if (!hd_triangle_semi(model, triangle))
        {
            first = preview_used;
            hd_preview_object(view, model, camera, projection, phase, face, 0);
            hd_batch(first, 0);
            continue;
        }
        first = preview_used;
        hd_preview_object(view, model, camera, projection, phase, face, 1);
        hd_batch(first, 1);
        first = preview_used;
        hd_preview_object(view, model, camera, projection, phase, face, 2);
        hd_batch(first, 2 + (hd_triangle_page(model, triangle) >> 5 & 3));
        if (preview_used != first)
        {
            ++hd_preview_semi_faces;
        }
    }
    for (uint32 i = 0; i < blended_count; ++i)
    {
        const HD_ORDER *order = blend_order[i].order;
        if (order->screen == 2)
        {
            const HD_EFFECT *effect = &models->effects[order->face];
            if (effect->semi && effect->textured)
            {
                hd_effect_draw(effect, snapshot, camera, projection, phase, 1);
            }
            hd_effect_draw(effect, snapshot, camera, projection, phase, effect->semi ? 2 : 0);
        }
        else
        {
            const HD_MODEL *model = &models->models[order->model];
            uint32 face = hd_cache_face(model->geometry, order->face);
            hd_model_draw(model, model_bases[order->model], face, snapshot, projection, 1);
            hd_model_draw(model, model_bases[order->model], face, snapshot, projection, 2);
        }
    }
    float aspect = hd_ui_scale(&snapshot->area, area, &display_configuration);
    float shift = hd_scanout_aspect(&aspect, snapshot->area.w);
    hd_world_aspect(batch_begin, aspect, shift);
}

static void hd_shadow_record(HD_DRAW *draw, const HD_MODELS *models)
{
    draw->caster_first = shadow_count;
    for (uint32 i = 0; i < models->count; ++i)
    {
        uint32 slot = models->order[i];
        const HD_MODEL *model = &models->models[slot];
        if (!model->caster || !model->geometry->count)
        {
            continue;
        }
        if (shadow_count == shadow_capacity)
        {
            uint64 capacity = shadow_capacity ? (uint64)shadow_capacity * 2 : 32;
            if (capacity > 0xFFFFFFFFu || capacity > (size_t)-1 / sizeof(*shadow_casters))
            {
                abort();
            }
            HD_SHADOW_CASTER *casters = realloc(shadow_casters, (size_t)capacity * sizeof(*casters));
            if (!casters)
            {
                abort();
            }
            shadow_casters = casters;
            shadow_capacity = (uint32)capacity;
        }
        hd_model_mesh(model->geometry);
        shadow_casters[shadow_count++] = (HD_SHADOW_CASTER){model->geometry, model_bases[slot]};
    }
    draw->caster_count = shadow_count - draw->caster_first;
}

static uint8 hd_shadow_inverse(const MATRIXF *matrix, MATRIXF *inverse)
{
    VECTORF rows[3], cofactors[3];
    for (uint32 row = 0; row < 3; ++row)
    {
        rows[row] = (VECTORF){matrix->m[row][0], matrix->m[row][1], matrix->m[row][2]};
    }
    OuterProductf(&rows[1], &rows[2], &cofactors[0]);
    OuterProductf(&rows[2], &rows[0], &cofactors[1]);
    OuterProductf(&rows[0], &rows[1], &cofactors[2]);
    float determinant = rows[0].vx * cofactors[0].vx + rows[0].vy * cofactors[0].vy + rows[0].vz * cofactors[0].vz;
    if (fabsf(determinant) < 0.000001f)
    {
        return 0;
    }
    IdentityMatrixf(inverse);
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 column = 0; column < 3; ++column)
        {
            const float values[3] = {cofactors[column].vx, cofactors[column].vy, cofactors[column].vz};
            inverse->m[row][column] = values[row] / determinant;
            inverse->t[row] -= inverse->m[row][column] * matrix->t[column];
        }
    }
    return 1;
}

static void hd_shadow_projection(MATRIXF *projection, const MATRIXF *world)
{
    /* retain the original vertical projection, with fixed world-unit footprints */
    float radius = 2048.0f;
    float texel = 2.0f * radius / HD_SHADOW_SIZE;
    float x = world->t[0] + world->m[0][2] * radius * 0.5f;
    float z = world->t[2] + world->m[2][2] * radius * 0.5f;
    *projection = (MATRIXF){0};
    projection->m[0][0] = 1.0f / radius;
    projection->m[1][2] = 1.0f / radius;
    projection->m[2][1] = 1.0f / (radius * 4.0f);
    projection->t[0] = -floorf(x / texel + 0.5f) * texel / radius;
    projection->t[1] = -floorf(z / texel + 0.5f) * texel / radius;
    projection->t[2] = -world->t[1] / (radius * 4.0f);
}

static void hd_shadow_view(HD_DRAW *draw, const HD_MODELS *models, const MATRIXF *camera, float projection, const HD_VIEW *view)
{
    MATRIXF world;
    if (!hd_shadow_inverse(camera, &world))
    {
        return;
    }
    hd_shadow_record(draw, models);
    if (!draw->caster_count)
    {
        return;
    }
    for (uint32 cascade = 0; cascade < HD_SHADOW_CASCADES; ++cascade)
    {
        MATRIXF light, transform;
        hd_shadow_projection(&light, &world);
        CompMatrixf(&light, &world, &transform);
        for (uint32 row = 0; row < 3; ++row)
        {
            float *data = draw->shadow + 12 + cascade * 12 + row * 4;
            memcpy(data, transform.m[row], 3 * sizeof(float));
            data[3] = transform.t[row];
        }
    }
    draw->shadow[37] = HD_SHADOW_CASCADES;
    draw->shadow[40] = draw->shadow[41] = draw->shadow[42] = 0.5f;
    float aspect = hd_ui_scale(&view->area, &draw->area, &display_configuration);
    float shift = hd_scanout_aspect(&aspect, view->area.w);
    draw->shadow[44] = 2.0f * projection / view->area.w * aspect;
    draw->shadow[45] = 2.0f * projection / view->area.h;
    draw->shadow[46] = (2.0f * (view->center[0] - view->area.x) / view->area.w - 1.0f + shift) * aspect;
    draw->shadow[47] = 1.0f - 2.0f * (view->center[1] - view->area.y) / view->area.h;
}

static void hd_shadow_capture(uint32 count)
{
    hd_shadow_caster_count = hd_shadow_layer_count = 0;
    uint32 layers = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        HD_DRAW *draw = &preview_draws[i];
        draw->shadow[36] = (float)layers;
        if (draw->caster_count)
        {
            layers += HD_SHADOW_CASCADES;
        }
    }
    if (layers > shadow_layers)
    {
        vid_target_free(shadow_target);
        shadow_target = vid_target_create_depth_array(HD_SHADOW_SIZE, layers);
        if (!shadow_target)
        {
            abort();
        }
        shadow_layers = layers;
        for (uint32 i = 0; i < 36; ++i)
        {
            vid_mat_data(preview_materials[i])->aux[1] = vid_target_texture(shadow_target);
            vid_mat_commit(preview_materials[i]);
        }
        for (uint32 i = 0; i < 13; ++i)
        {
            vid_mat_data(model_materials[i])->aux[1] = vid_target_texture(shadow_target);
            vid_mat_commit(model_materials[i]);
        }
    }
    uint8 started = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        HD_DRAW *draw = &preview_draws[i];
        if (!draw->caster_count)
        {
            continue;
        }
        for (uint32 cascade = 0; cascade < HD_SHADOW_CASCADES; ++cascade)
        {
            uint32 layer = (uint32)draw->shadow[36] + cascade;
            if (!started && !vid_begin(0, 0, 0))
            {
                abort();
            }
            if (!(started ? vid_target_next_part(layer) : vid_target_select_depth_layer(shadow_target, layer)))
            {
                vid_cancel();
                abort();
            }
            started = 1;
            vid_viewport((VID_RECT){0, 0, HD_SHADOW_SIZE, HD_SHADOW_SIZE});
            for (uint32 caster = draw->caster_first; caster < draw->caster_first + draw->caster_count; ++caster)
            {
                const HD_SHADOW_CASTER *record = &shadow_casters[caster];
                float uniforms[16] = {0};
                memcpy(uniforms, draw->shadow + 12 + cascade * 12, 12 * sizeof(float));
                uniforms[12] = (float)record->base;
                vid_uniforms(uniforms, 4);
                if (!vid_draw(record->geometry->gpu.mesh, 0, record->geometry->count * 3, shadow_material))
                {
                    vid_cancel();
                    abort();
                }
                ++hd_shadow_caster_count;
            }
            ++hd_shadow_layer_count;
        }
    }
    if (started && !vid_end())
    {
        abort();
    }
}

static void hd_background(HD_DRAW *draw, const HD_VIEW *snapshot, uint8 first, sint32 height)
{
    uint8 normal = (snapshot->flags & 1) != 0;
    draw->clear_area = draw->area;
    draw->clear = first && normal ? snapshot->background : snapshot->clear;
    draw->flags = normal && (first || (snapshot->flags & 8)) ? 8 : 0;
    if (first && normal && snapshot->area.h != (sint16)display_configuration.height)
    {
        draw->clear_area.y = 0;
        draw->clear_area.h = height;
    }
}

static float hd_letterbox_present(const HD_VIEW *snapshot, HD_LETTERBOX *progress, float phase, uint32 edge)
{
    const HD_LETTERBOX *box = &snapshot->letterbox;
    float value = hd_letterbox_sample(box, snapshot->letterbox_tick, phase, edge);
    float delta = box->current[edge] - box->previous[edge];
    if (box->span && progress->presented_ready)
    {
        if (delta > 0.0f)
        {
            value = fmaxf(value, progress->presented[edge]);
        }
        else if (delta < 0.0f)
        {
            value = fminf(value, progress->presented[edge]);
        }
        value = fminf(fmaxf(box->previous[edge], box->current[edge]), fmaxf(fminf(box->previous[edge], box->current[edge]), value));
    }
    progress->presented[edge] = value;
    return value;
}

static void hd_letterbox_draw(const HD_VIEW *snapshot, HD_LETTERBOX *progress, float phase)
{
    float height = (float)display_configuration.height;
    float top = fminf(height, fmaxf(0.0f, hd_letterbox_present(snapshot, progress, phase, 0)));
    float bottom = fminf(height, fmaxf(top, hd_letterbox_present(snapshot, progress, phase, 1)));
    progress->presented_ready = 1;
    const float edges[4] = {0, top, bottom, height};
    uint32 first = preview_used;
    const uint32 corners[6] = {0, 1, 2, 1, 3, 2};
    for (uint32 bar = 0; bar < 2; ++bar)
    {
        float lo = edges[bar * 2], hi = edges[bar * 2 + 1];
        if (hi <= lo)
        {
            continue;
        }
        for (uint32 triangle = 0; triangle < 2; ++triangle)
        {
            VID_VERTEX2D *vertices = hd_vertex_reserve();
            for (uint32 vertex = 0; vertex < 3; ++vertex)
            {
                uint32 corner = corners[triangle * 3 + vertex];
                vertices[vertex] = (VID_VERTEX2D){0};
                vertices[vertex].pos[0] = corner & 1 ? 1.0f : -1.0f;
                vertices[vertex].pos[1] = 1.0f - 2.0f * (corner & 2 ? hi : lo) / height;
                vertices[vertex].pos[3] = 1.0f;
                vertices[vertex].alpha = 1.0f;
            }
        }
    }
    if (first != preview_used)
    {
        float uniforms[20] = {0};
        uniforms[2] = uniforms[14] = (float)display_configuration.width;
        uniforms[3] = uniforms[15] = height;
        uniforms[16] = 1.0f;
        hd_ui_batch(first, 7, uniforms);
    }
}

static void hd_draw_view(VIEW *view, HD_MODELS *models, float phase, sint32 width, sint32 height, uint8 first, HD_DRAW *draw)
{
    HD_VIEW full = view->render;
    if (full.letterbox.ready)
    {
        full.area.y = 0;
        full.area.h = (sint16)display_configuration.height;
    }
    const HD_VIEW *snapshot = &full;
    *draw = (HD_DRAW){0};
    draw->first = preview_batch_count;
    preview_batch_start = preview_batch_count;
    preview_prepared = NULL;
    draw->area.x = (sint32)((sint64)snapshot->area.x * width / display_configuration.width);
    draw->area.y = (sint32)((sint64)snapshot->area.y * height / display_configuration.height);
    draw->area.w = (sint32)((sint64)(snapshot->area.x + snapshot->area.w) * width / display_configuration.width) - draw->area.x;
    draw->area.h = (sint32)((sint64)(snapshot->area.y + snapshot->area.h) * height / display_configuration.height) - draw->area.y;
    hd_background(draw, snapshot, first, height);
    MATRIXF camera;
    uint32 world_count = models && view->frame && view->frame->render.ready ? models->count : 0;
    IdentityMatrixf(&camera);
    if (world_count || (models && models->effect_count && view->frame && view->frame->render.ready))
    {
        hd_camera_matrix(&view->frame->render, &snapshot->screen, phase, &camera);
    }
    float projection = snapshot->previous_projection + (snapshot->projection - snapshot->previous_projection) * phase;
    if (models)
    {
        hd_draw_records(view, models, snapshot, &camera, projection, phase, &draw->area, 0);
        if (world_count && hd_native())
        {
            hd_shadow_view(draw, models, &camera, projection, snapshot);
        }
    }
    if (snapshot->letterbox.ready)
    {
        hd_letterbox_draw(snapshot, &view->letterbox, phase);
    }
    draw->count = preview_batch_count - draw->first;
}

static uint32 hd_batch_phase(const HD_BATCH *batch)
{
    if (batch->screen)
    {
        return 3;
    }
    if (batch->material == 6)
    {
        return 0;
    }
    const VID_MATERIAL_DATA *material = vid_mat_read(batch->geometry ? model_materials[batch->material] : preview_materials[batch->material]);
    return material->blend == VID_BLEND_NONE && material->depth_write ? 1 : 2;
}

uint32 hd_batches_before, hd_batches_after;

static void hd_compact_mesh(HD_MESH *mesh, uint32 views_count)
{
    mesh->ordered_count = 0;
    if (!mesh->index_count)
    {
        return;
    }
    if (mesh->ordered_capacity < mesh->index_count)
    {
        vid_index_free(mesh->ordered);
        mesh->ordered = vid_index_create(mesh->index_capacity);
        mesh->ordered_capacity = mesh->index_capacity;
        mesh->ordered_changed = 1;
        mesh->ordered_committed = 0;
        if (!mesh->ordered)
        {
            abort();
        }
    }
    const uint32 *source = vid_index_data(mesh->indices);
    uint32 *target = vid_index_data(mesh->ordered);
    for (uint32 view = 0; view < views_count; ++view)
    {
        const HD_DRAW *draw = &preview_draws[view];
        uint32 end = draw->first + draw->count;
        for (uint32 i = draw->first; i < end; ++i)
        {
            HD_BATCH *batch = &preview_batches[i];
            if (!batch->count || batch->geometry != mesh || batch->merge)
            {
                continue;
            }
            uint32 first = mesh->ordered_count, total = 0;
            for (uint32 j = i; j < end; ++j)
            {
                HD_BATCH *part = &preview_batches[j];
                if (j != i && part->merge != i + 1)
                {
                    continue;
                }
                if (part->first > mesh->index_count || part->count > mesh->index_count - part->first || part->count > mesh->index_count - mesh->ordered_count)
                {
                    abort();
                }
                uint32 bytes = part->count * sizeof(uint32);
                if (mesh->ordered_count + part->count > mesh->ordered_committed || memcmp(target + mesh->ordered_count, source + part->first, bytes))
                {
                    mesh->ordered_changed = 1;
                }
                memcpy(target + mesh->ordered_count, source + part->first, bytes);
                mesh->ordered_count += part->count;
                total += part->count;
                if (j != i)
                {
                    part->count = 0;
                }
            }
            batch->first = first;
            batch->count = total;
        }
    }
}

static void hd_compact(uint32 count)
{
    hd_batches_before = hd_batches_after = 0;
    for (uint32 view = 0; view < count; ++view)
    {
        const HD_DRAW *draw = &preview_draws[view];
        HD_BATCH *last = NULL;
        for (uint32 i = draw->first; i < draw->first + draw->count; ++i)
        {
            HD_BATCH *batch = &preview_batches[i];
            batch->merge = 0;
            hd_batches_before += batch->count != 0;
            if (!batch->count || hd_batch_phase(batch) != 1)
            {
                continue;
            }
            // only join neighbors in the opaque phase; preserve depth ties and alpha order
            if (last && batch->geometry && last->geometry == batch->geometry && last->material == batch->material && !memcmp(last->uniforms, batch->uniforms, sizeof(batch->uniforms)))
            {
                batch->merge = (uint32)(last - preview_batches) + 1;
            }
            else
            {
                last = batch;
            }
        }
    }
    hd_compact_mesh(&world_mesh, count);
    for (HD_CACHE *cache = geometry_cache; cache; cache = cache->next)
    {
        hd_compact_mesh(&cache->gpu, count);
    }
    for (uint32 i = 0; i < preview_batch_count; ++i)
    {
        hd_batches_after += preview_batches[i].count != 0;
    }
}

static void hd_atlas_sync(void)
{
    uint32 cells;
    uint64 revision;
    const float *data = texture_material_data(&cells, &revision);
    if (revision == atlas_revision)
    {
        return;
    }
    uint32 height = (cells + 127) / 128;
    if (height != atlas_height)
    {
        VID_TEXTURE *previous = atlas_texture;
        atlas_texture = vid_tex_create_fmt(128, height, VID_RGBA32F);
        if (!atlas_texture)
        {
            abort();
        }
        for (uint32 idx = 0; idx < 36; ++idx)
        {
            vid_mat_data(preview_materials[idx])->aux[2] = atlas_texture;
            vid_mat_commit(preview_materials[idx]);
        }
        for (uint32 idx = 0; idx < 13; ++idx)
        {
            vid_mat_data(model_materials[idx])->aux[2] = atlas_texture;
            vid_mat_commit(model_materials[idx]);
        }
        vid_tex_free(previous);
        atlas_height = height;
    }
    float *output = (float *)vid_tex_data(atlas_texture);
    memset(output, 0, (size_t)128 * height * 4 * sizeof(*output));
    memcpy(output, data, (size_t)cells * 4 * sizeof(*output));
    vid_tex_commit(atlas_texture);
    atlas_revision = revision;
}

void hd_preview(float phase)
{
    if (!collect_models || xport_is_headless())
    {
        return;
    }
    sint32 width, height;
    vid_resize(&width, &height);
    if (width <= 0 || height <= 0 || !display_configuration.width || !display_configuration.height)
    {
        return;
    }
    hd_preview_init();
    hd_ui_snapshot_count = ui_pending_count;
    hd_ui_span_count = ui_span_count;
#if defined(_DEBUG)
    hd_material_probe();
    hd_ui_probe();
    hd_effect_probe();
    hd_emd_probe();
    hd_model_probe();
#endif
    preview_used = 0;
    model_value_count = model_vertices = 0;
    shadow_count = 0;
    emd_vertices = 0;
    world_mesh.index_count = 0;
    for (HD_CACHE *cache = geometry_cache; cache; cache = cache->next)
    {
        cache->gpu.index_count = 0;
    }
    hd_ui_vertices = 0;
    hd_effect_vertices = 0;
    preview_batch_count = 0;
    hd_preview_ordered_faces = 0;
    memset(hd_preview_kind_counts, 0, sizeof(hd_preview_kind_counts));
    uint32 draw_capacity = (uint32)views.count + 2;
    if (draw_capacity > preview_draw_capacity)
    {
        HD_DRAW *draws = realloc(preview_draws, (size_t)draw_capacity * sizeof(*draws));
        if (!draws)
        {
            abort();
        }
        preview_draws = draws;
        preview_draw_capacity = draw_capacity;
    }
    uint32 count = 0;
    if (movie_snapshot.image.w > 0 && movie_snapshot.image.h > 0)
    {
        HD_DRAW *draw = &preview_draws[count++];
        *draw = (HD_DRAW){
            .area = {0, 0, width, height},
              .first = preview_batch_count
        };
        preview_batch_start = preview_batch_count;
        hd_movie_draw(&draw->area);
        draw->count = preview_batch_count - draw->first;
    }
    for (uint32 layer = 0; layer < 5; ++layer)
    {
        for (VIEW *view = views.first; view; view = view->pool_next)
        {
            HD_MODELS *models = hd_models_for_view(view);
            if (view->layer != layer || !hd_view_ready(view, models))
            {
                continue;
            }
            hd_draw_view(view, models, phase, width, height, count == 0, &preview_draws[count]);
            ++count;
        }
    }
    HD_MODELS *frame = hd_models_for_view(NULL);
    if (frame && frame->ordered_count)
    {
        HD_DRAW *draw = &preview_draws[count++];
        *draw = (HD_DRAW){
            .area = {0, 0, width, height},
              .first = preview_batch_count
        };
        preview_batch_start = preview_batch_count;
        VIEW *view = view_at(0);
        HD_VIEW snapshot = view->render;
        snapshot.area = (PSX_RECT){0, 0, (sint16)display_configuration.width, (sint16)display_configuration.height};
        MATRIXF camera;
        IdentityMatrixf(&camera);
        if (view->frame && view->frame->render.ready)
        {
            hd_camera_matrix(&view->frame->render, &snapshot.screen, phase, &camera);
        }
        float projection = hd_mix(snapshot.previous_projection, snapshot.projection, phase);
        hd_draw_records(view, frame, &snapshot, &camera, projection, phase, &draw->area, 1);
        draw->count = preview_batch_count - draw->first;
    }
    if (!preview_used && !count && !screen_output)
    {
        return;
    }
    hd_atlas_sync();
    hd_vram_upload();
    hd_compact(count);
    hd_model_upload();
    hd_shadow_capture(count);
    if (preview_used)
    {
        vid_mesh_commit(preview_mesh);
    }
    if (!vid_begin(0, 0, 0) || !screen_output && !vid_target_select_offscreen_size(preview_target, (uint32)width, (uint32)height))
    {
        abort();
    }
    hd_preview_vertices = preview_used + model_vertices + emd_vertices;
    hd_preview_draws = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        HD_DRAW *draw = &preview_draws[i];
        if (!draw->count && !(draw->flags & 8))
        {
            continue;
        }
        if (draw->flags & 8)
        {
            vid_viewport(draw->clear_area);
            if (!vid_clear_viewport(draw->clear.r / 255.0f, draw->clear.g / 255.0f, draw->clear.b / 255.0f, 0))
            {
                abort();
            }
        }
        vid_viewport(draw->area);
        if (!vid_clear_depth())
        {
            abort();
        }
        // retain ordering within background, opaque and blended passes
        for (uint32 pass = 0; pass < 4; ++pass)
        {
            for (uint32 batch = draw->first; batch < draw->first + draw->count; ++batch)
            {
                const HD_BATCH *range = &preview_batches[batch];
                if (!range->count || hd_batch_phase(range) != pass)
                {
                    continue;
                }
                if (range->geometry)
                {
                    float uniforms[48];
                    memcpy(uniforms, draw->shadow, sizeof(uniforms));
                    memcpy(uniforms, range->uniforms, 12 * sizeof(float));
                    vid_uniforms(uniforms, 12);
                    vid_pass(model_materials[range->material]);
                    if (!vid_submit(range->geometry->mesh, range->geometry->ordered ? range->geometry->ordered : range->geometry->indices, range->first, range->count))
                    {
                        abort();
                    }
                    ++hd_preview_draws;
                    continue;
                }
                VID_MATERIAL *material = preview_materials[range->material];
                vid_uniforms(range->screen ? range->uniforms : draw->shadow, range->screen ? 5 : 12);
                if (!vid_draw(preview_mesh, range->first, range->count, material))
                {
                    abort();
                }
                ++hd_preview_draws;
            }
        }
    }
    vid_viewport((VID_RECT){0, 0, width, height});
#if defined(_DEBUG)
    if (preview_probe)
    {
        for (uint32 i = 0; i < 9; ++i)
        {
            vid_sample(preview_samples[i], 0.25f + (i % 3) * 0.25f, 0.25f + (i / 3) * 0.25f);
        }
    }
#endif
    if (!vid_end())
    {
        abort();
    }
    uint64 total = vid_shader_draw_count(preview_shader) + vid_shader_draw_count(model_shader) + vid_shader_draw_count(effect_shader) + vid_shader_draw_count(effect_model_shader) + vid_shader_draw_count(ui_shader);
    hd_preview_shader_draws = total - shader_draw_total;
    shader_draw_total = total;
#if defined(_DEBUG)
    if (preview_probe)
    {
        for (uint32 i = 0; i < 9; ++i)
        {
            hd_preview_pixels[i] = vid_sample_color(preview_samples[i]);
        }
    }
#endif
}

void hd_loading(void)
{
    if (!hd_native() || xport_is_headless())
    {
        return;
    }
    hd_capture(snapshot_generation);
    hd_preview(1.0f);
}
