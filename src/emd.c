#include "game.h"

#include "emd.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "render.h"
#include "lighting.h"
#include "debug.h"

#include "graphics.h"
#include "render.h"
#include "weapon.h"

static uint32 crossed_axes(uint32 xy3, uint32 triangle);

EMD_RENDER_STATE emd_render;
EMD_SUBDIVISION_QUEUE emd_subdivision;

static SECTOR_FACE_ACTIVITY *registered_sector_activity;

void sector_face_activity_reserve(SECTOR_FACE_ACTIVITY *activity, uint32 capacity)
{
    if (capacity <= activity->capacity)
        return;
    uint8 *counts = realloc(activity->counts, capacity);
    if (!counts)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: sector activity allocation failed\n"));
        abort();
    }
    memset(counts + activity->capacity, 0, capacity - activity->capacity);
    activity->counts = counts;
    activity->capacity = capacity;
}

uint8 *sector_face_activity_slot(SECTOR_FACE_ACTIVITY *activity, uint32 sector)
{
    if (sector == 0xFFFFFFFF)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: sector activity allocation size overflow\n"));
        abort();
    }
    if (sector >= activity->capacity)
        sector_face_activity_reserve(activity, sector + 1);
    return &activity->counts[sector];
}

void sector_face_activity_release(SECTOR_FACE_ACTIVITY *activity)
{
    if (registered_sector_activity == activity)
        registered_sector_activity = NULL;
    free(activity->counts);
    *activity = (SECTOR_FACE_ACTIVITY){0};
}

void EGSDisplayRegisterSectorFaceCollisionArray(SECTOR_FACE_ACTIVITY *activity)
{
    FUNCTION_MARKER(0x800C831C, "SCUS_942.40");
    registered_sector_activity = activity;
}

void emd_geometry_open(EMD_GEOMETRY_VIEW *view, ANIMATION_RESOURCE *res, uint32 idx)
{
    XASSERT(idx < res->sector_count);
    if (idx >= res->sector_count)
        abort();
    view->res = res;
    view->file_offset = res->sectors[idx].file_offset;
    animation_res_file_read(res, view->file_offset, &view->header, sizeof(view->header));
    sint32 count = view->header.vertex_count;
    XASSERT(count > 0 && count <= 75);
    sint64 offset = (sint64)view->file_offset + view->header.vertex_offset;
    if (count <= 0 || count > 75 || offset < 0 || offset > 0xFFFFFFFF)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: EMD geometry exceeds native file domain\n"));
        abort();
    }
    view->vertices_offset = (uint32)offset;
    view->vertices = (SVECTOR *)animation_res_file_span(res, view->vertices_offset, (uint32)count * sizeof(*view->vertices), 2).data;
}

SVECTOR *emd_geometry_vertex(const EMD_GEOMETRY_VIEW *view, sint32 idx)
{
    XASSERT(idx >= 0 && idx < view->header.vertex_count);
    if (idx < 0 || idx >= view->header.vertex_count)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: EMD source vertex index exceeds geometry\n"));
        abort();
    }
    return &view->vertices[idx];
}

static EMD_PROJECTED_VERTEX *emd_projected_vertex(EMD_RENDER_STATE *state, uint32 encoded_offset)
{
    uint32 idx = encoded_offset / 12;
    XASSERT(!(encoded_offset % 12u) && idx < EMD_PROJECTED_VERTEX_CAPACITY);
    if (encoded_offset % 12 || idx >= EMD_PROJECTED_VERTEX_CAPACITY)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: EMD projected vertex index exceeds native cache\n"));
        abort();
    }
    return &state->vertices[idx];
}

static void emd_polygon_depths(EMD_RENDER_STATE *state, sint16 depth_ret[4], uint32 *flags_ret, EMD_PROJECTED_VERTEX **v3_ret)
{
    uint32 flags, offsets[4];
    EMD_PROJECTED_VERTEX *v3;
    sint16 depths[4];
    FUNCTION_MARKER(0x800D5624, "SCUS_942.40");
    flags = state->uv0_flags;
    offsets[0] = state->uv1_index >> 22 & 0x3FC;
    offsets[1] = state->uv2_indices >> 14 & 0x3FC;
    offsets[2] = state->uv2_indices >> 22 & 0x3FC;
    offsets[3] = state->uv2_indices << 2 & 0x3FC;
    v3 = (sint32)flags < 0 ? emd_projected_vertex(state, offsets[3]) : NULL;
    depths[0] = (sint16)emd_projected_vertex(state, offsets[0])->depth_flags;
    depths[1] = (sint16)emd_projected_vertex(state, offsets[1])->depth_flags;
    depths[2] = (sint16)emd_projected_vertex(state, offsets[2])->depth_flags;
    depths[3] = 0;
    if ((sint32)flags < 0)
        depths[3] = (sint16)v3->depth_flags;
    depth_ret[0] = depths[0];
    depth_ret[1] = depths[1];
    depth_ret[2] = depths[2];
    depth_ret[3] = depths[3];
    *flags_ret = flags;
    *v3_ret = v3;
}

static sint32 emd_polygon_depth_span(EMD_RENDER_STATE *state, uint32 triangle, EMD_PROJECTED_VERTEX **v3_ret)
{
    uint32 xy0, xy1, xy2, uv0_flags;
    sint16 depths[4];
    sint32 min_y, max_y, min_depth, max_depth, y;
    uint32 idx, count;
    FUNCTION_MARKER(0x800D5680, "SCUS_942.40");
    if (!triangle)
        (void)(*v3_ret)->sxy;
    xy0 = xport_gte_read_data(12);
    xy1 = xport_gte_read_data(13);
    xy2 = xport_gte_read_data(14);
    min_y = max_y = (sint32)xy0 >> 16;
    y = (sint32)xy1 >> 16;
    if (max_y < y)
        max_y = y;
    if (y < min_y)
        min_y = y;
    y = (sint32)xy2 >> 16;
    if (max_y < y)
        max_y = y;
    if (y < min_y)
        min_y = y;
    if (max_y < -24 || min_y >= 25)
        return 0;
    emd_polygon_depths(state, depths, &uv0_flags, v3_ret);
    min_depth = max_depth = depths[0];
    count = (sint32)uv0_flags < 0 ? 4 : 3;
    for (idx = 1; idx < count; ++idx)
    {
        if (max_depth < depths[idx])
            max_depth = depths[idx];
        if (depths[idx] < min_depth)
            min_depth = depths[idx];
    }
    return max_depth - min_depth >= 206;
}

static void scene_reject_polygon(EMD_RENDER_STATE *state)
{
    uint32 contribution;
    contribution = xport_gte_read_data(26);
    if (contribution && state->face_contributions)
        state->face_contributions -= 1;
}

static uint32 emd_checked_add(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left + (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

static sint32 emd_checked_subtract(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left - (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

static uint32 emd_gte_visible(uint32 depth_reg, uint32 scr_reg, uint32 depth_limit, sint32 x_limit, uint32 site)
{
    sint32 depth, depth_delta, x;
    depth = xport_gte_read_data(depth_reg);
    depth_delta = emd_checked_subtract(depth, depth_limit, site);
    if (depth <= 0 || depth_delta > 0)
        return 0;
    x = (sint16)xport_gte_read_data(scr_reg);
    if (x < 0)
        x = -x;
    return emd_checked_subtract(x, x_limit, site + 0x28) <= 0;
}

static sint32 emd_face_distance_subtract(sint32 left, sint32 right, uint32 site)
{
    sint64 value = (sint64)left - right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

static uint32 emd_face_vertex_relation(const EMD_PROJECTED_VERTEX *vertex, const EMD_GEOMETRY_VIEW *geometry, sint32 cx, sint32 cy, sint32 cz, sint32 extent, uint32 site)
{
    const SVECTOR *pos = emd_geometry_vertex(geometry, (sint32)vertex->colour >> 24);
    sint32 dx, dy, dz;
    dx = pos->vx - cx;
    dz = pos->vz - cz;
    if (dx < 0)
        dx = -dx;
    dx = emd_face_distance_subtract(dx, extent, site);
    if (dx > 0)
        return 0;
    dy = pos->vy - cy;
    if (dz < 0)
        dz = -dz;
    dz = emd_face_distance_subtract(dz, extent, site + 0x18);
    if (dz > 0)
        return 0;
    if (dy < 0)
        dy = -dy;
    dy = emd_face_distance_subtract(dy, extent, site + 0x30);
    return dy <= 0 ? 2 : 1;
}

static POINT_SOURCE *point_source_clip_face(POINT_SOURCE *region, EMD_RENDER_STATE *state, EMD_PROJECTED_VERTEX *v0, EMD_PROJECTED_VERTEX *v1, EMD_PROJECTED_VERTEX *v2, sint32 extent, uint32 primitive_offset, const EMD_GEOMETRY_VIEW *geometry, EMD_PROJECTED_VERTEX **v3_ret, uint32 *flags_ret)
{
    ANIMATION *anim;
    uint32 relation, behind_face, crossing = 0, indices_word, debug_rgb, normal_word;
    ANIMATION_FACE *face, *next_free, *prev_head;
    uint32 face_count;
    sint32 idx1, idx2;
    sint32 cx, cy, cz, depth0, depth1, depth2;
    sint32 min_depth, max_depth, reference_depth, lower;
    FUNCTION_MARKER(0x800D5100, "SCUS_942.40");
    const EMD_PRIMITIVE_FILE *prim = (const EMD_PRIMITIVE_FILE *)animation_res_file_span(geometry->res, primitive_offset, sizeof(*prim), 4).data;
    anim = region->animation;
    if (!prim->normal_material)
        goto finish;
    cx = region->position.v[0];
    if (!anim)
        goto finish;
    cz = region->position.v[2];
    cy = region->position.v[1];
    relation = emd_face_vertex_relation(v0, geometry, cx, cy, cz, extent, 0x800D514C);
    if (relation == 2)
        goto inside;
    crossing |= relation;
    relation = emd_face_vertex_relation(v1, geometry, cx, cy, cz, extent, 0x800D51B8);
    if (relation == 2)
        goto inside;
    crossing |= relation;
    relation = emd_face_vertex_relation(v2, geometry, cx, cy, cz, extent, 0x800D5224);
    if (relation == 2)
        goto inside;
    crossing |= relation;
    indices_word = state->uv2_indices;
    if ((sint32)state->uv0_flags < 0)
    {
        relation = emd_face_vertex_relation(emd_projected_vertex(state, 4 * (indices_word & 0xFF)), geometry, cx, cy, cz, extent, 0x800D52B0);
        if (relation == 2)
            goto inside;
        crossing |= relation;
    }
    if (!crossing)
        goto finish;
    goto select_depth;
inside:
    crossing = 0;
select_depth:
    depth0 = (sint16)v0->depth_flags;
    depth1 = (sint16)v1->depth_flags;
    depth2 = (sint16)v2->depth_flags;
    min_depth = max_depth = depth0;
    if (depth1 >= max_depth)
        max_depth = depth1;
    if (min_depth >= depth1)
        min_depth = depth1;
    if (depth2 >= max_depth)
        max_depth = depth2;
    if (min_depth >= depth2)
        min_depth = depth2;
    reference_depth = (sint16)state->reference_depth;
    lower = min_depth - 12;
    if (max_depth + 12 >= reference_depth)
    {
        behind_face = reference_depth < lower;
        reference_depth = 1;
        if (!behind_face)
            state->depth_mode = 1;
    }
    if ((sint8)state->visibility & 2 && reference_depth < lower)
        state->depth_mode = 3;
    if (game_debug_options.polygon_colours)
    {
        /* diagnostic colour uses address bits without storing an address */
        debug_rgb = (((uint32)(uintptr)prim) << 10) >> 8 | 0x34000000;
        xport_gte_write_data(20, debug_rgb);
        xport_gte_write_data(21, debug_rgb);
        xport_gte_write_data(22, debug_rgb);
    }
    anim = region->animation;
    face = animation_face_free;
    prev_head = anim->faces;
    if (!face)
        goto finish;
    xport_gte_write_data(27, 0);
    next_free = face->next;
    anim->faces = face;
    animation_face_free = next_free;
    face->next = prev_head;
    if ((sint32)state->uv0_flags < 0)
    {
        face->polygon.vertex_count = 4;
        idx1 = (sint32)v1->colour >> 24;
        face->vertices[0] = emd_geometry_vertex(geometry, (sint32)v0->colour >> 24);
        idx2 = (sint32)v2->colour >> 24;
        face->vertices[1] = emd_geometry_vertex(geometry, idx1);
        face->vertices[3] = emd_geometry_vertex(geometry, idx2);
        indices_word = state->uv2_indices;
        EMD_PROJECTED_VERTEX *extra = emd_projected_vertex(state, 4 * (indices_word & 0xFF));
        face->vertices[2] = emd_geometry_vertex(geometry, (sint32)extra->colour >> 24);
        face_count = 2;
        face->polygon.metadata = (COLLISION_FACE_METADATA){prim->uv0_flags, (uint8)prim->uv1_index, 1};
    }
    else
    {
        face->polygon.vertex_count = 3;
        idx1 = (sint32)v1->colour >> 24;
        face->vertices[0] = emd_geometry_vertex(geometry, (sint32)v0->colour >> 24);
        idx2 = (sint32)v2->colour >> 24;
        face->vertices[1] = emd_geometry_vertex(geometry, idx1);
        face->vertices[2] = emd_geometry_vertex(geometry, idx2);
        face->polygon.metadata = (COLLISION_FACE_METADATA){prim->uv0_flags, (uint8)(prim->normal_material >> 24), 1};
        face_count = 1;
    }
    face->polygon.normal = &face->polygon.normal_storage;
    normal_word = prim->normal_material;
    face->polygon.normal_storage.vx = (sint16)(uint16)((sint32)(normal_word << 24) >> 18);
    face->polygon.normal_storage.vy = (sint16)(uint16)((sint32)((normal_word & 0xFF00) << 16) >> 18);
    face->polygon.normal_storage.vz = (sint16)(uint16)((sint32)(normal_word << 8) >> 18 & 0xFFC0);
    face->polygon.normal_storage.pad = (sint16)(uint16)crossing;
    if (region->animation->sort_mode)
    {
        state->face_contributions += face_count;
        xport_gte_write_data(26, face_count);
    }
finish:
    *v3_ret = state->v3;
    *flags_ret = prim->uv0_flags;
    return region;
}

static sint32 EGSDisplaySortSector(ANIMATION_RESOURCE *model, uint32 packed_mode, const RENDER_OT_TARGET *ordering, const ANIMATION *object)
{
    uint32 projection, block_mode;
    uint8 *packet_limit;
    uint32 *packet, *ordering_slot, *packet_start;
    EMD_SUBDIVISION *queued;
    POINT_SOURCE *head;
    POINT_SOURCE_SELECTION *selection;
    SECTOR_FACE_ACTIVITY *activity;
    uint32 triplets, polygons_remaining;
    EMD_VERTEX_CURSOR cursor;
    EMD_PROJECTED_VERTEX *cache;
    uint32 *colour_word, *depth_word;
    LIST_NODE *light_node;
    FLASHLIGHT *light;
    uint32 master_flags, radius_scaled, fog_cfg, packed_y, colour_bits;
    uint32 screen_xy, depth_bits, ot_link, v3_depth_flags, v3_xy, face_count;
    uint32 colour, idx, vertex_inputs[3], uv0_flags, uv1_index, uv2_indices, prim_offset;
    EMD_PROJECTED_VERTEX *v0, *v1, *v2, *v3, *v3_output;
    uint32 depth_flags0, depth_flags1, depth_flags2, depth_sum, mask, leading_zeros, clip_flags;
    uint32 depth, uv, uv1, uv2, u_span, v_span, triangle, subdiv_mode;
    uint32 far_limit, fog_start, fog_shift, fog_pending, fog_blend, queued_count;
    uint32 xy3, subdiv_kind, subdiv_flags, colour_index;
    sint32 sector_id, view_idx, vertex_depth, abs_x, projected_limit, lateral, object_mode, sample_player, x0, z0, x1, z1, middle_y;
    sint32 near_x, near_y, near_z, region_count, source_radius, vertical_radius, triplets_remaining, vertices_remaining, intensity, threshold;
    sint32 clip_x, face_radius, subdiv_depth;
    sint32 fog_distance, depth_bias, sort_depth, visibility_bits, semi, depth_mode, visibility;
    uint32 light_falloff, light_mask, projection_scale, fog_extra, depth_double, subdivide, infrared_colour, colour0, colour1, colour2;
    sint16 depths[4];
    FUNCTION_MARKER(0x800D40A4, "SCUS_942.40");
    emd_render.semi = 0;
    packet_limit = render_packets.submission_end;
    sector_id = model->sector_id;
    emd_render.reference_depth = render_frame.reference_depth;
    packet_limit -= 40;
    emd_render.packet_limit = packet_limit;
    emd_render.sector = sector_id;
    projection = xport_gte_read_control(26);
    projected_limit = (sint32)(projection * (packed_mode & 0xFFFF)) / 38;
    if (projected_limit >= 65536)
        projected_limit = 65535;
    packed_mode = packed_mode & 0xFFFF0000 | projected_limit;
    object_mode = object->sort_mode;
    sample_player = (sint8)point_lighting.player_sampling_enabled;
    master_flags = object->master->flags;
    emd_render.object_mode = object_mode;
    emd_render.visibility = (uint32)sample_player << 7 | master_flags >> 20 & 1;
    emd_render.face_contributions = 0;
    radius_scaled = projection * 5;
    radius_scaled = emd_checked_add(radius_scaled, radius_scaled >> 1, 0x800D418C);
    emd_render.subdiv_depth = radius_scaled;
    projection_scale = object_mode ? packed_mode & 0xFFFF : 192;
    projection = xport_gte_read_control(26);
    projected_limit = (sint32)(projection * projection_scale) / 38;
    if (projected_limit >= 1024)
        projected_limit = 1023;
    emd_render.x_limits = (uint32)projected_limit | (uint32)((sint32)(projection * 120) / 38) << 16;
    fog_cfg = render_fog.active_parameters;
    packet = GsGetWorkBase();
    emd_render.fog_cfg = fog_cfg;
    lateral = (sint32)(projection * (packed_mode & 0xFFFF)) / 38;
    for (uint32 sector_idx = 0; sector_idx < model->sector_count; ++sector_idx)
    {
        block_mode = packed_mode >> 16;
        EMD_GEOMETRY_VIEW geometry;
        emd_geometry_open(&geometry, model, sector_idx);
        near_x = point_lighting.prepared[0].position.v[0];
        near_z = point_lighting.prepared[0].position.v[2];
        source_radius = (sint16)point_lighting.prepared[0].radius;
        vertical_radius = point_lighting.vertical_radius;
        middle_y = geometry.header.y0;
        middle_y = geometry.header.y1 - ((geometry.header.y1 - middle_y) >> 1);
        packed_y = (uint32)middle_y << 16;
        far_limit = render_fog.active_limit;
        fog_extra = far_limit >> 2;
        far_limit = emd_checked_add(far_limit, fog_extra, 0x800D42C0);
        far_limit = emd_checked_add(far_limit, fog_extra >> 1, 0x800D42C8);
        x0 = geometry.header.x0;
        z0 = geometry.header.z0;
        x1 = geometry.header.x1;
        z1 = geometry.header.z1;
        xport_gte_write_data(0, (uint16)x0 | packed_y);
        xport_gte_write_data(1, (uint16)z0);
        xport_gte_write_data(2, (uint16)x0 | packed_y);
        xport_gte_write_data(3, (uint16)z1);
        xport_gte_write_data(4, (uint16)x1 | packed_y);
        xport_gte_write_data(5, (uint16)z1);
        xport_gte_execute(0x280030);
        region_count = 0;
        if (!emd_render.object_mode && x0 - near_x <= 304 && x1 - near_x >= -304 && z0 - near_z <= 304 && z1 - near_z >= -304)
        {
            region_count = 1;
            point_lighting.selected[0].source = &point_lighting.prepared[0];
            near_y = point_lighting.prepared[0].position.v[1];
            point_lighting.selected[0].coords.v[0] = (sint16)(uint16)near_x;
            point_lighting.selected[0].coords.v[1] = (sint16)(uint16)near_y;
            point_lighting.selected[0].coords.v[2] = (sint16)(uint16)near_z;
            point_lighting.selected[0].coords.v[3] = (sint16)(uint16)source_radius;
        }
        if (!(emd_render.object_mode & 0x1000))
        {
            near_z = (sint32)emd_render.camera_xz >> 16;
            near_x = (sint16)emd_render.camera_xz;
            if (!(x0 - near_x <= 304 && x1 - near_x >= -304 && z0 - near_z <= 304 && z1 - near_z >= -304))
            {
                fog_cfg = emd_render.fog_cfg;
                emd_checked_add(fog_cfg, -0x3FFF, 0x800D43E0);
                if (lateral != 2048 && fog_cfg != 0x3FFF && !region_count)
                {
                    if (!emd_gte_visible(17, 12, far_limit, lateral, 0x800D4400) && !emd_gte_visible(18, 13, far_limit, lateral, 0x800D4440) && !emd_gte_visible(19, 14, far_limit, lateral, 0x800D4480))
                    {
                        xport_gte_write_data(0, (uint16)x1 | (uint32)middle_y << 16);
                        xport_gte_write_data(1, (uint16)z0);
                        xport_gte_execute(0x180001);
                        if (!emd_gte_visible(19, 14, far_limit, lateral, 0x800D44E0))
                        {
                            if (hd_native() && hd_sector_extra(sector_idx, packed_mode, ordering ? ordering->table : NULL, ordering ? ordering->origin : 0, emd_render.fog_cfg, emd_render.visibility, far_limit))
                            {
                                packet = GsGetWorkBase();
                            }
                            continue;
                        }
                    }
                }
            }
            else
                (void)emd_render.fog_cfg;
        }
        view_idx = (sint16)views.current_index;
        head = point_lighting.prepared;
        if (!emd_render.object_mode)
        {
            for (;;)
            {
                ++head;
                if (view_idx)
                    break;
                near_x = head->position.v[0];
                near_z = head->position.v[2];
                if (!head->frame)
                    break;
                if (x0 - near_x > 304 || x1 - near_x < -304 || z0 - near_z > 304)
                    continue;
                near_y = head->position.v[1];
                if (z1 - near_z < -304)
                    continue;
                selection = &point_lighting.selected[region_count];
                source_radius = (sint16)head->radius;
                selection->source = head;
                selection->coords.v[0] = (sint16)(uint16)near_x;
                selection->coords.v[1] = (sint16)(uint16)near_y;
                selection->coords.v[2] = (sint16)(uint16)near_z;
                selection->coords.v[3] = (sint16)(uint16)source_radius;
                if (++region_count == 3)
                    break;
            }
        }
        triplets = (geometry.header.vertex_count + 2) / 3;
        cursor = (EMD_VERTEX_CURSOR){&geometry, geometry.vertices_offset};
        vertices_remaining = geometry.header.vertex_count;
        cache = emd_render.vertices;
        colour_index = 0;
        do
        {
            const SVECTOR *src_vertex = (const SVECTOR *)animation_res_file_span(model, cursor.offset, sizeof(*src_vertex), 2).data;
            colour_bits = (uint16)src_vertex->pad;
            vertices_remaining = emd_checked_add(vertices_remaining, -1, 0x800D45E4);
            cache->depth_flags = 0;
            cache->colour = emd_vertex_color((uint16)colour_bits, colour_index >> 8);
            cursor.offset += 8;
            colour_index += 256;
            ++cache;
        } while (vertices_remaining);
        if (block_mode & 0x8000 && (light_node = flashlights) != 0)
        {
            do
            {
                light = light_node->value;
                visibility_bits = (sint8)emd_render.visibility;
                if (!(light->flags & 1) && visibility_bits & 1)
                    goto next_light;
                if (light->flags & 1)
                    emd_render.visibility = visibility_bits | 2;
                if ((sint8)emd_render.sector < 0)
                    render_set_relative_matrix(&object->frame->world, &light->cached_view);
                else
                    render_load_matrix(&light->cached_view);
                cursor = (EMD_VERTEX_CURSOR){&geometry, geometry.vertices_offset};
                triplets_remaining = triplets;
                cache = emd_render.vertices;
                intensity = light->intensity;
                light_falloff = light->falloff;
                light_falloff |= light->depth_shift << 16;
                threshold = light->threshold;
                light_mask = light->mask;
                do
                {
                    uint32 coords[6];
                    animation_res_file_read(model, cursor.offset, coords, sizeof(coords));
                    for (idx = 0; idx < 6; ++idx)
                    {
                        xport_gte_write_data(idx, coords[idx]);
                    }
                    xport_gte_execute(0x280030);
                    cursor.offset += 24;
                    triplets_remaining = emd_checked_add(triplets_remaining, -1, 0x800D4720);
                    for (idx = 0; idx < 3; ++idx)
                    {
                        vertex_depth = xport_gte_read_data(17 + idx);
                        screen_xy = xport_gte_read_data(12 + idx);
                        if (vertex_depth > 0)
                        {
                            colour_word = &cache[idx].colour;
                            colour = point_shade(*colour_word, screen_xy, vertex_depth, light_falloff, intensity, threshold, light_mask, 0x00FEFEFE);
                            *colour_word = colour;
                        }
                    }
                    cache += 3;
                } while (triplets_remaining);
            next_light:
                light_node = light_node->next;
            } while (light_node);
            if ((sint8)emd_render.sector < 0)
                render_set_relative_matrix(&object->frame->world, &render_matrices.fog_view);
            else
                render_load_matrix(&render_matrices.fog_view);
        }
        cursor = (EMD_VERTEX_CURSOR){&geometry, geometry.vertices_offset};
        triplets_remaining = triplets;
        cache = emd_render.vertices;
        (void)point_lighting.source_radius;
        do
        {
            uint32 coords[6];
            animation_res_file_read(model, cursor.offset, coords, sizeof(coords));
            for (idx = 0; idx < 6; ++idx)
            {
                xport_gte_write_data(idx, coords[idx]);
            }
            vertex_inputs[0] = xport_gte_read_data(0);
            vertex_inputs[1] = xport_gte_read_data(2);
            vertex_inputs[2] = xport_gte_read_data(4);
            xport_gte_execute(0x280030);
            if (region_count)
                point_source_sample_vertices(region_count, vertical_radius, vertex_inputs[0], vertex_inputs[1], vertex_inputs[2], cache, triplets_remaining, 0x00FEFEFE, &cursor);
            cursor.offset += 24;
            triplets_remaining = emd_checked_add(triplets_remaining, -1, 0x800D4840);
            cache[0].sxy = xport_gte_read_data(12);
            cache[1].sxy = xport_gte_read_data(13);
            cache[2].sxy = xport_gte_read_data(14);
            if (region_count)
            {
                for (idx = 0; idx < 3; ++idx)
                {
                    depth_word = &cache[idx].depth_flags;
                    depth_bits = *depth_word;
                    depth = xport_gte_read_data(17 + idx);
                    *depth_word = depth | depth_bits;
                }
            }
            else
            {
                clip_x = (sint16)emd_render.x_limits;
                for (idx = 0; idx < 3; ++idx)
                {
                    abs_x = (sint16)cache[idx].sxy;
                    depth = xport_gte_read_data(17 + idx);
                    if (abs_x < 0)
                        abs_x = -abs_x;
                    if (clip_x < abs_x)
                        depth |= 0x10000;
                    cache[idx].depth_flags = depth;
                }
            }
            cache += 3;
        } while (triplets_remaining);
        if (block_mode & 0x2000)
        {
            cache = emd_render.vertices;
            infrared_colour = infrared.colour;
            if ((sint32)infrared_colour > 0)
                emd_render.semi = 2;
            triplets_remaining = triplets;
            do
            {
                colour0 = cache[0].colour;
                colour1 = cache[1].colour;
                colour2 = cache[2].colour;
                if ((sint32)infrared_colour > 0)
                {
                    colour0 = colour0 & 0xFF000000 | infrared_colour & 0xFFFFFF;
                    colour1 = colour1 & 0xFF000000 | infrared_colour & 0xFFFFFF;
                    colour2 = colour2 & 0xFF000000 | infrared_colour & 0xFFFFFF;
                }
                else
                {
                    colour0 &= infrared_colour;
                    colour1 &= infrared_colour;
                    colour2 &= infrared_colour;
                }
                cache[0].colour = colour0;
                cache[1].colour = colour1;
                cache[2].colour = colour2;
                triplets_remaining = (uint32)triplets_remaining - 1;
                cache += 3;
            } while (triplets_remaining);
        }
        if (block_mode & 0x1000)
        {
            cache = emd_render.vertices;
            triplets_remaining = triplets;
            do
            {
                colour0 = cache[0].colour;
                colour1 = cache[1].colour;
                colour2 = cache[2].colour;
                if ((colour0 & 0xFF) >= 24)
                {
                    colour0 = emd_checked_add(colour0 & 0xFF000000, 0x181818, 0x800D4A64);
                    colour1 = emd_checked_add(colour1 & 0xFF000000, 0x181818, 0x800D4A68);
                    colour2 = emd_checked_add(colour2 & 0xFF000000, 0x181818, 0x800D4A6C);
                    cache[0].colour = colour0;
                    cache[1].colour = colour1;
                    cache[2].colour = colour2;
                }
                triplets_remaining = (uint32)triplets_remaining - 1;
                cache += 3;
            } while (triplets_remaining);
        }
        if (block_mode & 0x4000)
        {
            vertices_remaining = geometry.header.vertex_count;
            cache = emd_render.vertices;
            intensity = display_flash.intensity;
            do
            {
                colour = point_shade(cache[0].colour, 0, 1, 0x00100010, intensity, 0, 255, 0x00FEFEFE);
                cache[0].colour = colour;
                vertices_remaining = emd_checked_add(vertices_remaining, -1, 0x800D4994);
                ++cache;
            } while (vertices_remaining);
        }
        fog_cfg = emd_render.fog_cfg;
        polygons_remaining = geometry.header.polygon_count;
        prim_offset = geometry.file_offset + sizeof(EMD_GEOMETRY_FILE);
        fog_start = 2047;
        fog_shift = 0;
        if (fog_cfg)
        {
            fog_start = fog_cfg & 0xFFFF;
            fog_shift = fog_cfg >> 16;
        }
        hd_sector_colors(sector_idx, emd_render.vertices, geometry.header.vertex_count, fog_cfg, emd_render.semi);
        if (fog_start < 4096)
        {
            vertices_remaining = geometry.header.vertex_count;
            cache = emd_render.vertices;
            fog_pending = 0;
            do
            {
                fog_distance = ((3 * (cache->depth_flags & 0xFFFF)) >> 2) - fog_start;
                if (fog_pending)
                    cache[-1].colour = xport_gte_read_data(22);
                fog_pending = 0;
                fog_blend = (uint32)fog_distance << (fog_shift & 31);
                if (fog_distance > 0 && (sint32)fog_blend < 5377)
                {
                    xport_gte_write_data(6, cache[0].colour);
                    xport_gte_write_data(8, fog_blend);
                    fog_pending = 1;
                    xport_gte_execute(0x780010);
                }
                ++cache;
                vertices_remaining = emd_checked_add(vertices_remaining, -1, 0x800D4B24);
            } while (vertices_remaining);
            if (fog_pending)
                cache[-1].colour = xport_gte_read_data(22);
        }
        do
        {
            uint8 native_emitted = 0;
            const EMD_PRIMITIVE_FILE *primitive = (const EMD_PRIMITIVE_FILE *)animation_res_file_span(model, prim_offset, sizeof(*primitive), 4).data;
            const uint32 source_flags = primitive->uv0_flags;
            uv0_flags = source_flags;
            uv1_index = primitive->uv1_index;
            uv2_indices = primitive->uv2_indices;
            emd_render.uv0_flags = uv0_flags;
            emd_render.uv1_index = uv1_index;
            emd_render.uv2_indices = uv2_indices;
            v0 = emd_projected_vertex(&emd_render, uv1_index >> 22 & 0x3FC);
            v1 = emd_projected_vertex(&emd_render, uv2_indices >> 14 & 0x3FC);
            v2 = emd_projected_vertex(&emd_render, uv2_indices >> 22 & 0x3FC);
            v3 = (sint32)uv0_flags < 0 ? emd_projected_vertex(&emd_render, uv2_indices << 2 & 0x3FC) : NULL;
            depth_flags1 = v1->depth_flags;
            depth_flags2 = v2->depth_flags;
            depth_sum = v0->depth_flags + depth_flags1 + depth_flags2;
            depth_flags0 = v0->depth_flags;
            if ((sint32)((depth_sum + ((sint32)uv0_flags < 0 ? v3->depth_flags : 0x10000)) << 13) < 0)
            {
                polygons_remaining = emd_checked_add(polygons_remaining, -1, 0x800D4D18);
                goto next_polygon;
            }
            xport_gte_write_data(12, v0->sxy);
            xport_gte_write_data(13, v1->sxy);
            xport_gte_write_data(14, v2->sxy);
            mask = depth_flags0 & depth_flags1 & depth_flags2 & 0xFFF00000;
            xport_gte_execute(0x1400006);
            emd_render.depth_mode = 0;
            depth_sum &= 0xFFFF;
            semi = (sint8)emd_render.semi;
            xport_gte_write_data(26, 0);
            colour = v0->colour;
            xport_gte_write_data(21, v1->colour);
            xport_gte_write_data(22, v2->colour);
            colour = colour & 0xFFFFFF | 0x34000000 | (uint32)semi << 24;
            xport_gte_write_data(20, colour);
            if (mask)
            {
                emd_render.v3 = v3;
                xport_gte_write_data(25, depth_sum);
                face_radius = point_lighting.face_radius;
                do
                {
                    xport_gte_write_data(30, mask);
                    leading_zeros = xport_gte_read_data(31);
                    mask &= ~(0x80000000 >> (leading_zeros & 31));
                    xport_gte_write_data(27, mask);
                    XASSERT(leading_zeros >= 1u && leading_zeros <= POINT_SOURCE_SELECTION_COUNT);
                    point_source_clip_face(point_lighting.selected[leading_zeros - 1].source, &emd_render, v0, v1, v2, face_radius, prim_offset, &geometry, &v3, &clip_flags);
                    uv0_flags = clip_flags;
                    mask = xport_gte_read_data(27);
                } while (mask);
                depth_sum = xport_gte_read_data(25);
            }
            polygons_remaining = emd_checked_add(polygons_remaining, -1, 0x800D4C24);
            if (!uv0_flags)
                goto next_polygon;
            depth = depth_sum >> 2;
            if (fog_shift && (sint32)((uint32)(sint32)(depth - fog_start) << (fog_shift & 31)) >= 4097)
                goto next_polygon;
            if ((sint32)xport_gte_read_data(24) < 0)
            {
                scene_reject_polygon(&emd_render);
                goto next_polygon;
            }
            if (!ordering || !depth)
                goto next_polygon;
            if (hd_native())
            {
                uint8 count = (sint32)uv0_flags < 0 ? 4 : 3;
                if (count == 4)
                {
                    if (!(uv0_flags & 0x7FFF0000))
                        goto next_polygon;
                    depth = emd_checked_add(depth, (v3->depth_flags & 0xFFFF) >> 2, 0x800D4D5C);
                    depth_double = emd_checked_add(depth, depth, 0x800D4D60);
                    depth = emd_checked_add(depth, depth_double, 0x800D4D64) >> 2;
                    if (depth >= 8185)
                        depth = 8184;
                    if (!depth)
                        goto next_polygon;
                }
                if (emd_render.sector == 240)
                    depth = 8184;
                hd_terrain(ordering->table, ordering->origin, sector_idx, (prim_offset - geometry.file_offset - sizeof(EMD_GEOMETRY_FILE)) / sizeof(EMD_PRIMITIVE_FILE), count, depth);
                native_emitted = 1;
                packet = GsGetWorkBase();
                goto next_polygon;
            }
            if ((sint32)uv0_flags >= 0)
            {
                if (emd_render.sector == 240)
                    depth = 8184;
                ordering_slot = render_ordering_slot(ordering, depth & 0xFFFC);
                ot_link = *ordering_slot;
                if ((uintptr)packet > (uintptr)render_packets.submission_end || (uintptr)render_packets.submission_end - (uintptr)packet < 40)
                {
                    render_frame.packets_exhausted = 1;
                    goto finish;
                }
                render_packet_require_output(packet, 40);
                packet[0] = ot_link | 0x09000000;
                uv1 = emd_render.uv1_index & 0xFEFFFFFF;
                uv2 = emd_render.uv2_indices;
                uv = uv0_flags & 0xFFFF | (uv0_flags >> 16 & 0x7C0 | 0x7830) << 16;
                packet[1] = xport_gte_read_data(20);
                packet[2] = xport_gte_read_data(12);
                packet[3] = uv;
                packet[4] = xport_gte_read_data(21);
                packet[5] = xport_gte_read_data(13);
                packet[6] = uv1;
                packet[7] = xport_gte_read_data(22);
                packet[8] = xport_gte_read_data(14);
                packet[9] = uv2;
                hd_emd_packet(packet, sector_idx, (prim_offset - geometry.file_offset - sizeof(EMD_GEOMETRY_FILE)) / sizeof(EMD_PRIMITIVE_FILE), 3);
                *ordering_slot = gpu_packet_link((uintptr)packet);
                packet += 10;
                triangle = 1;
                *ordering_slot &= 0xFFFFFF;
                v3 = NULL;
                xy3 = 0;
            }
            else
            {
                v3_depth_flags = v3->depth_flags;
                if (!(uv0_flags & 0x7FFF0000))
                    goto next_polygon;
                uv = uv0_flags & 0xFFFF | (uv0_flags >> 16 & 0x7C0 | 0x7830) << 16;
                depth = emd_checked_add(depth, (v3_depth_flags & 0xFFFF) >> 2, 0x800D4D5C);
                depth_double = emd_checked_add(depth, depth, 0x800D4D60);
                depth = emd_checked_add(depth, depth_double, 0x800D4D64) >> 2;
                if (emd_render.sector == 240)
                    depth = 8188;
                if (depth >= 8185)
                    depth = 8184;
                if (!depth)
                    goto next_polygon;
                ordering_slot = render_ordering_slot(ordering, depth & 0xFFFC);
                ot_link = *ordering_slot;
                uv1 = emd_render.uv1_index;
                if ((uintptr)packet > (uintptr)render_packets.submission_end || (uintptr)render_packets.submission_end - (uintptr)packet < 52)
                {
                    render_frame.packets_exhausted = 1;
                    goto finish;
                }
                render_packet_require_output(packet, 52);
                packet[0] = ot_link | 0x0C000000;
                uv1 &= 0xFEFFFFFF;
                uv2 = emd_render.uv2_indices;
                colour = xport_gte_read_data(20);
                packet[1] = colour | 0x08000000;
                packet[2] = xport_gte_read_data(12);
                u_span = uv2 & 0x800 ? 15 : 31;
                packet[3] = uv;
                if (uv2 & 0x200)
                    packet[3] = uv + u_span;
                packet[4] = xport_gte_read_data(21);
                packet[5] = xport_gte_read_data(13);
                uv &= 0xFFFF;
                packet[6] = uv1 & 0xFFFF0000 | (uv2 & 0x200 ? uv : uv + u_span);
                packet[7] = xport_gte_read_data(22);
                packet[8] = xport_gte_read_data(14);
                v_span = uv2 & 0x100 ? 0x1F00 : 0x3F00;
                packet[9] = uv + v_span + (uv2 & 0x200 ? u_span : 0);
                v3_xy = v3->sxy;
                packet[10] = v3->colour;
                packet[11] = v3_xy;
                packet[12] = uv + v_span + (uv2 & 0x200 ? 0 : u_span);
                hd_emd_packet(packet, sector_idx, (prim_offset - geometry.file_offset - sizeof(EMD_GEOMETRY_FILE)) / sizeof(EMD_PRIMITIVE_FILE), 4);
                *ordering_slot = gpu_packet_link((uintptr)packet);
                packet += 13;
                *ordering_slot &= 0xFFFFFF;
                triangle = 0;
                xy3 = 0;
            }
            subdiv_depth = (sint16)emd_render.subdiv_depth;
            depth_mode = (sint8)emd_render.depth_mode;
            subdiv_mode = ((sint16)(emd_render.uv0_flags >> 16)) & 0x2000;
            if (depth_mode)
            {
                subdiv_mode |= (uint32)depth_mode << 8;
                subdiv_depth = (uint32)subdiv_depth << 1;
            }
            xport_gte_write_data(6, subdiv_mode);
            subdiv_depth = (uint32)subdiv_depth << 1;
            if (subdiv_mode)
                subdiv_depth = (uint32)subdiv_depth << 1;
            packet_limit = emd_render.packet_limit;
            if (v3)
                xy3 = v3->sxy;
            if (!depth)
                goto next_polygon;
            if ((uintptr)packet_limit < (uintptr)packet)
            {
                render_frame.packets_exhausted = 1;
                goto finish;
            }
            if (subdiv_depth < (sint32)depth)
                goto next_polygon;
            subdivide = polygon_oversized(xy3, triangle);
            subdiv_kind = 3;
            if (!subdivide)
            {
                if (!xport_gte_read_data(6))
                    goto next_polygon;
                subdivide = emd_polygon_depth_span(&emd_render, triangle, &v3);
                subdiv_kind = 2;
                if (!subdivide)
                    goto next_polygon;
            }
            packet_start = packet - (triangle ? 10 : 13);
            visibility = (sint8)emd_render.visibility;
            if ((sint32)depth <= 80)
            {
                if (visibility < 0 && crossed_axes((triangle ? 0 : v3->sxy), triangle) == 3)
                    goto next_polygon;
            }
            queued_count = emd_subdivision.count;
            depth_bias = emd_subdivision.depth_bias;
            if (queued_count >= EMD_SUBDIVISION_CAPACITY)
                goto next_polygon;
            queued = &emd_subdivision.subdiv[queued_count];
            if (depth_bias && (sint32)depth < 31)
                goto next_polygon;
            sort_depth = emd_checked_add(depth_bias, depth, 0x800D5024);
            subdiv_mode = xport_gte_read_data(6);
            emd_subdivision.count = queued_count + 1;
            queued->polygon = packet_start;
            queued->mode = subdiv_kind | (uint32)sort_depth << 16 | subdiv_mode;
            depth_mode = (sint8)emd_render.depth_mode;
            queued->depths[0] = 0;
            queued->depths[1] = 0;
            if (depth_mode)
            {
                emd_polygon_depths(&emd_render, depths, &subdiv_flags, &v3_output);
                queued->depths[0] = (sint16)(depths[0] + depth_bias);
                queued->depths[1] = (sint16)(depths[1] + depth_bias);
                queued->depths[2] = (sint16)(depths[2] + depth_bias);
                queued->depths[3] = (sint16)(depths[3] + depth_bias);
            }
            queued->ordering = *ordering;
        next_polygon:
            if (!native_emitted && hd_native())
            {
                uint32 face = (prim_offset - geometry.file_offset - sizeof(EMD_GEOMETRY_FILE)) / sizeof(EMD_PRIMITIVE_FILE);
                if (hd_terrain_extra(ordering ? ordering->table : NULL, ordering ? ordering->origin : 0, sector_idx, face, source_flags))
                {
                    packet = GsGetWorkBase();
                }
            }
            prim_offset += 16;
        } while ((sint32)polygons_remaining > 0);
    }
finish:
    activity = registered_sector_activity;
    sector_id = model->sector_id;
    if (activity && sector_id >= 0)
    {
        face_count = emd_render.face_contributions;
        if ((sint32)face_count >= 0)
            *sector_face_activity_slot(activity, sector_id) = (uint8)face_count;
    }
    GsSetWorkBase(packet);
    return 0;
}

static uint32 crossed_axes(uint32 xy3, uint32 triangle)
{
    uint32 xy0, xy1, xy2, flags = 0;
    FUNCTION_MARKER(0x800D57A4, "SCUS_942.40");
    xy0 = xport_gte_read_data(12);
    xy1 = xport_gte_read_data(13);
    xy2 = xport_gte_read_data(14);
    if ((xy0 ^ xy1) & 0x8000 || (xy0 ^ xy2) & 0x8000 || !triangle && (xy0 ^ xy3) & 0x8000)
        flags |= 1;
    if ((xy0 ^ xy1) & 0x80000000 || (xy0 ^ xy2) & 0x80000000 || !triangle && (xy0 ^ xy3) & 0x80000000)
        flags |= 2;
    return flags;
}

sint32 EGSDisplaySubdivideEMDPoly(const EMD_SUBDIVISION *subdiv)
{
    uint32 *polygon, *packet;
    uint32 mode, packed_mode, packed_depths, corner_depths[4], edge_depths[4], center_depth, depth_sum, twice_sum;
    uint32 subdiv_depths[4], depths[4];
    const RENDER_OT_TARGET *ordering = &subdiv->ordering;
    FUNCTION_MARKER(0x800D59CC, "SCUS_942.40");
    polygon = subdiv->polygon;
    packed_mode = subdiv->mode;
    packet = GsGetWorkBase();
    mode = packed_mode & 0xFFFF;
    depths[0] = packed_mode >> 16;
    depths[1] = depths[0];
    depths[2] = depths[0];
    depths[3] = depths[0];
    packed_depths = (uint16)subdiv->depths[0] | (uint32)(uint16)subdiv->depths[1] << 16;
    if (packed_depths)
    {
        corner_depths[0] = packed_depths & 0xFFFF;
        corner_depths[1] = packed_depths >> 16;
        corner_depths[2] = subdiv->depths[2];
        corner_depths[3] = subdiv->depths[3];
        edge_depths[0] = polygon_checked_add(corner_depths[0], corner_depths[1], 0x800D5A34) >> 1;
        edge_depths[1] = polygon_checked_add(corner_depths[0], corner_depths[2], 0x800D5A3C) >> 1;
        edge_depths[2] = polygon_checked_add(corner_depths[1], corner_depths[3], 0x800D5A44) >> 1;
        edge_depths[3] = polygon_checked_add(corner_depths[2], corner_depths[3], 0x800D5A4C) >> 1;
        center_depth = polygon_checked_add(edge_depths[0], edge_depths[1], 0x800D5A54);
        center_depth = polygon_checked_add(center_depth, edge_depths[2], 0x800D5A58);
        center_depth = polygon_checked_add(center_depth, edge_depths[3], 0x800D5A5C) >> 2;
        depth_sum = polygon_checked_add(corner_depths[0], edge_depths[0], 0x800D5A64);
        depth_sum = polygon_checked_add(depth_sum, corner_depths[2], 0x800D5A68);
        depth_sum = polygon_checked_add(depth_sum, center_depth, 0x800D5A6C);
        twice_sum = polygon_checked_add(depth_sum, depth_sum, 0x800D5A70);
        subdiv_depths[0] = polygon_checked_add(depth_sum, twice_sum, 0x800D5A74) >> 4;
        depth_sum = polygon_checked_add(edge_depths[0], corner_depths[1], 0x800D5A7C);
        depth_sum = polygon_checked_add(depth_sum, edge_depths[2], 0x800D5A80);
        depth_sum = polygon_checked_add(depth_sum, center_depth, 0x800D5A84);
        twice_sum = polygon_checked_add(depth_sum, depth_sum, 0x800D5A88);
        subdiv_depths[1] = polygon_checked_add(depth_sum, twice_sum, 0x800D5A8C) >> 4;
        depth_sum = polygon_checked_add(corner_depths[2], edge_depths[3], 0x800D5A94);
        depth_sum = polygon_checked_add(depth_sum, edge_depths[1], 0x800D5A98);
        depth_sum = polygon_checked_add(depth_sum, center_depth, 0x800D5A9C);
        twice_sum = polygon_checked_add(depth_sum, depth_sum, 0x800D5AA0);
        subdiv_depths[2] = polygon_checked_add(depth_sum, twice_sum, 0x800D5AA4) >> 4;
        depth_sum = polygon_checked_add(edge_depths[3], corner_depths[3], 0x800D5AAC);
        depth_sum = polygon_checked_add(depth_sum, edge_depths[2], 0x800D5AB0);
        depth_sum = polygon_checked_add(depth_sum, center_depth, 0x800D5AB4);
        twice_sum = polygon_checked_add(depth_sum, depth_sum, 0x800D5AB8);
        subdiv_depths[3] = polygon_checked_add(depth_sum, twice_sum, 0x800D5ABC) >> 4;
        depths[0] = subdiv_depths[0];
        depths[1] = subdiv_depths[1];
        depths[2] = subdiv_depths[2];
        depths[3] = subdiv_depths[3];
    }
    if ((sint8)(polygon[1] >> 24) & 8 && mode == 0x2002)
        packet_split_gt4(polygon, &packet, ordering, mode, depths);
    else
        iegsSubdivideH4(polygon, &packet, ordering, mode, depths);
    GsSetWorkBase(packet);
    return 1;
}

sint32 SortEMDs(VIEW *view, LIST_NODE *node, sint32 ordering_index)
{
    uint32 fog_cfg, fog_start, fog_end;
    uint32 camera_x, camera_z, player_mask, region_mask;
    ANIMATION *region;
    FRAME *camera;
    VEC3 pos;
    uint32 sample_player, fog_limit;
    RENDER_OT_TARGET ordering;
    ANIMATION *observer;
    uint32 base_mode, animated_count = 0, decals_pending = 1;
    ANIMATION_RESOURCE *animated_res[24], *res;
    ANIMATION *object;
    ANIMATION_MASTER *master;
    FRAME *frame;
    uint32 mode, world_space, prepare_lights;
    uint32 flash_ticks, object_count, draw_with_ordering, restore_config, reply, idx;
    sint32 forward_y, abs_forward_y;
    FUNCTION_MARKER(0x800D3100, "SCUS_942.40");
    fog_cfg = render_fog.configured_parameters;
    fog_start = fog_cfg & 0xFFFF;
    if ((uint8)view->ordinal)
        fog_start += fog_start >> 3;
    fog_end = fog_start + ((sint32)(4096 - fog_start) >> ((uint32)((sint32)fog_cfg >> 16) - 1 & 31));
    camera = view->frame;
    player_mask = level_current_sector_animation->master->flags & 0x20000;
    camera_z = camera->world.t[2];
    camera_x = camera->world.t[0];
    ordering = (RENDER_OT_TARGET){render_view_ordering(ordering_index), 0};
    emd_render.camera_xz = camera_x + (camera_z << 16);
    pos.u[0] = camera_x;
    pos.u[1] = view->frame->world.t[1];
    pos.u[2] = view->frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    region = EGSDisplayGetPointSector(&pos);
    region_mask = 666;
    if (region)
        region_mask = region->master->flags & 0x20000;
    sample_player = 0;
    if (!(uint8)view->ordinal)
    {
        observer = view->reference;
        if ((!observer || observer->scene_node) && !(view->flags & 0x10) && !(view_at(3)->flags & 1))
            sample_player = 1;
    }
    point_lighting.player_sampling_enabled = (uint8)sample_player;
    fog_limit = render_fog.active_parameters ? fog_end : 8192;
    (void)view->frame->world.m[0][2];
    camera = view->frame;
    render_fog.active_limit = fog_limit;
    forward_y = camera->world.m[1][2];
    camera = view->frame;
    (void)camera->world.m[2][2];
    abs_forward_y = -forward_y;
    if (abs_forward_y < 0)
        abs_forward_y = -abs_forward_y;
    base_mode = abs_forward_y >= 2501 ? 2048 : abs_forward_y >= 1801 ? 768 : 256;
    if (!(uint8)view->ordinal)
    {
        flash_ticks = display_flash.remaining;
        render_frame.terrain_animation_tick += 1;
        if ((sint32)flash_ticks > 0)
            display_flash.remaining = flash_ticks - 1;
    }
    while (node)
    {
        object = node->value;
        master = object->master;
        if (!(master->flags & 0x1000000) || object->flags[0] & 8)
            goto next_object;
        mode = base_mode;
        object_count = view->object_count;
        frame = object->frame;
        emd_subdivision.depth_bias = 0;
        ordering.origin = 0;
        view->object_count = (uint16)(object_count + 1);
        world_space = frame == &world_origin_frame;
        prepare_lights = 1;
        if (world_space && !flashlights && !decals_pending && (sint32)display_flash.remaining <= 0)
            prepare_lights = 0;
        if (prepare_lights)
        {
            if (decals_pending)
            {
                render_set_matrix(&psx_identity_matrix);
                SortDamage(ordering_index);
                decals_pending = 0;
            }
            EGSDisplaySetupGTENoLight(&object->frame->world);
            if (flashlights)
                mode |= 0x80000000;
            if ((sint32)display_flash.remaining > 0)
                mode |= 0x40000000;
        }
        if (view->flags & 0x10)
            mode = 0x200000C8;
        if (master->flags & 0x200000)
        {
            render_fog.active_parameters = 0x3FFF;
            render_fog.active_limit = 0x2000;
        }
        if (view->flags & 0x80)
        {
            if (master->res->sector_id == 240)
                goto next_object;
            mode |= 0x10000000;
            render_fog.active_parameters = 0x00050800;
            render_fog.active_limit = 1000;
        }
        if (!(uint8)view->ordinal && view_at(3)->flags & 1)
        {
            mode |= 0x10000000;
            render_fog.active_parameters = 0x00040100;
            render_fog.active_limit = 730;
        }
        EGSDisplaySetupGTENoLight(&object->frame->world);
        if (!world_space)
        {
            mode = mode & 0xFFFF0000 | (mode & 0xFFFF) << 1;
            if (!(object->flags[2] & 0x20) && !EGSDisplayOnScreen(8000, 200))
            {
                hd_emd_extra(view, object, ordering.table, ordering.origin, mode);
                goto next_object;
            }
        }
        else if (region_mask == player_mask && region_mask != 666 && region_mask != (master->flags & 0x20000))
        {
            ordering.origin = 18;
            emd_subdivision.depth_bias = 18;
        }
        if (animated_count < 24)
        {
            res = master->res;
            animated_res[animated_count++] = res;
        }
        draw_with_ordering = 0;
        if (render_frame.scene_tick >= 9)
            draw_with_ordering = EGSDisplaySectorOnScreen(master) != 0;
        res = object->flags[2] & 4 ? master->far_res : master->res;
        if (draw_with_ordering || (hd_native() && render_frame.scene_tick >= 9 && !(mode & 0x20000000)))
        {
            hd_model(view, object, res, (sint32)mode);
            if (hd_native())
            {
                hd_emd_target(ordering.table, ordering.origin);
            }
        }
        else
        {
            hd_model_skip();
        }
        EGSDisplaySortSector(res, mode, draw_with_ordering ? &ordering : NULL, object);
        if (master->flags & 0x200000)
        {
            restore_config = render_fog.configured_parameters;
            render_fog.active_limit = fog_end + ((sint32)fog_end >> 1);
            render_fog.active_parameters = restore_config;
        }
        if (!world_space)
            EGSDisplaySetupGTENoLight(&world_origin_frame.world);
    next_object:
        node = node->next;
    }
    reply = (uint8)view->ordinal;
    if (reply)
        return reply;
    reply = render_frame.terrain_animation_tick & 1;
    if (reply && animated_count)
    {
        for (idx = 0; idx < animated_count; ++idx)
        {
            EGSDisplayRunAnimatedLights(animated_res[idx], world_space);
        }
        reply = 0;
    }
    return reply;
}
