#include "game.h"

#include "hmd.h"

#include "hmd.h"

#include "psx_gpu.h"
#include "render.h"
#include "render.h"
#include "geometry.h"
#include "graphics.h"

static void EGSDisplaySortSmallHMD(const ANIMATION_RESOURCE *model, sint32 packed_mode, const RENDER_OT_TARGET *ordering, ANIMATION *anim);
static const char infrared_packet_error[7] = "IR ERR";

HMD_SUBMISSION hmd_submission;
HMD_SELECTION hmd_selection;

static uint8 hmd_trail_packet_available(uint32 *packet, const uint32 *limit, uint32 bytes)
{
    uintptr cur = (uintptr)packet;
    uintptr end = (uintptr)limit;
    if (cur >= end)
        return 0;
    if (end - cur < bytes)
    {
        hmd_submission.exhausted = 1;
        return 0;
    }
    return 1;
}

static const HMD_POLYGON_FILE *hmd_model_polygons(const ANIMATION_RESOURCE *model);

typedef struct
{
    uint32 sxy;
    uint32 depth;
    uint32 colour;
} HMD_PROJECTED_VERTEX;

typedef struct
{
    HMD_PROJECTED_VERTEX *vertices;
    uint32 capacity;
} HMD_PROJECTION;

static HMD_PROJECTION hmd_projection;

typedef struct
{
    uint32 sxy;
    uint32 depth;
} HMD_SMALL_VERTEX;

typedef struct
{
    HMD_SMALL_VERTEX *vertices;
    uint32 capacity;
} HMD_SMALL_PROJECTION;

static HMD_SMALL_PROJECTION hmd_small_projection;

uint32 hmd_projection_allocate(sint32 triplets)
{
    /* the signed model budget reserves four additional projection triplets */
    if (triplets <= 0 || triplets > 32771)
        abort();
    uint32 count = (uint32)triplets * 3;
    HMD_PROJECTED_VERTEX *vertices = malloc(count * sizeof(*vertices));
    if (!vertices)
        abort();
    free(hmd_projection.vertices);
    hmd_projection.vertices = vertices;
    hmd_projection.capacity = count;
    return count * sizeof(*vertices);
}

void hmd_projection_release(void)
{
    hmd_damage_reset();
    hmd_submission = (HMD_SUBMISSION){0};
    free(hmd_projection.vertices);
    hmd_projection.vertices = NULL;
    hmd_projection.capacity = 0;
    free(hmd_small_projection.vertices);
    hmd_small_projection.vertices = NULL;
    hmd_small_projection.capacity = 0;
}

static HMD_PROJECTED_VERTEX *hmd_projection_triplets(uint32 base, uint32 triplets)
{
    if (!hmd_projection.vertices || !triplets || base > hmd_projection.capacity || triplets > (hmd_projection.capacity - base) / 3)
        abort();
    return hmd_projection.vertices + base;
}

static const HMD_PROJECTED_VERTEX *hmd_projection_vertex(const ANIMATION_RESOURCE *model, uint32 proj_offset)
{
    /* polygon indices encode offsets into twelve-byte projected records */
    uint32 idx = proj_offset / 12, base = 0;
    uint8 projected = 0, coloured = 0;
    if (!hmd_projection.vertices || proj_offset % 12 || idx >= hmd_projection.capacity)
        abort();
    for (uint32 part_idx = 0; part_idx < (uint32)model->part_count; ++part_idx)
    {
        HMD_PART_VIEW part = hmd_part_view(model, part_idx, 1);
        if (idx >= base)
        {
            uint32 offset = idx - base;
            if (offset < 3 * part.header->vertex_triplets)
                projected = 1;
            if (offset < 3 * part.header->normal_triplets)
                coloured = 1;
            if (projected && coloured)
                return hmd_projection.vertices + idx;
        }
        base += part.header->vertex_count;
    }
    abort();
}

static uint32 hmd_checked_add(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < -2147483647 - 1 || sum > 2147483647)
        xport_mips_overflow_exception(site);
    return (uint32)sum;
}

static void EGSDisplaySortHMD(const ANIMATION_RESOURCE *model, sint32 packed_mode, const RENDER_OT_TARGET *ordering, ANIMATION *anim)
{
    const HMD_POLYGON_FILE *polygons;
    HMD_PART_VIEW part;
    uint32 base, part_idx, parts, idx, damage_idx = 0;
    uint32 *packet;
    uint32 input_words[6];
    const ANIMATION_BINDING *damage;
    FRAME **frames;
    const uint32 *light_colors;
    sint32 mode = packed_mode >> 16;
    FUNCTION_MARKER(0x800D1BE0, "SCUS_942.40");
    // original sha256: a2b5a42767712a0710e8b67a5c980e193b17e5a6c1a7b0635e7b36421e90ed28
    uint32 *limit = hmd_submission.limit;
    uint32 tint = hmd_submission.tint;
    damage = hmd_damage_selection();
    (void)(sint16)views.current_index;
    light_colors = render_matrices.light_colors;
    hmd_transform_begin();
    polygons = hmd_model_polygons(model);
    packet = GsGetWorkBase();
    part_idx = 0;
    part = hmd_part_view(model, part_idx, 1);
    frames = anim->parts;
    parts = model->part_count;
    base = 0;
    do
    {
        uint32 tint_half, tint_pair, count, normal_idx;
        const SVECTOR *vertices;
        HMD_PROJECTED_VERTEX *dst;
        EGSDisplaySetupGTE_SP(&frames[0]->world);
        tint_half = tint;
        tint_pair = tint_half << 16 | tint_half;
        uint32 light1 = light_colors[1];
        uint32 light2 = light_colors[2];
        xport_gte_write_control(16, light_colors[0] | tint_half << 16);
        xport_gte_write_control(17, light1 | tint_half);
        xport_gte_write_control(18, tint_pair);
        xport_gte_write_control(19, light2 | tint_half << 16);
        xport_gte_write_control(20, tint_pair);
        hd_light(part_idx);
        light_colors += 3;
        vertices = part.vertices;
        count = part.header->vertex_triplets;
        dst = hmd_projection_triplets(base, count);
        do
        {
            memcpy(input_words, vertices, sizeof(input_words));
            for (idx = 0; idx < 6; ++idx)
            {
                xport_gte_write_data(idx, input_words[idx]);
            }
            xport_gte_execute(0x280030);
            --count;
            vertices += 3;
            for (idx = 0; idx < 3; ++idx)
            {
                dst[idx].sxy = xport_gte_read_data(12 + idx);
                dst[idx].depth = xport_gte_read_data(17 + idx);
            }
            dst += 3;
        } while (count != 0);
        count = part.header->normal_triplets;
        vertices = part.normals;
        normal_idx = 0;
        xport_gte_write_data(6, 0x34FFFFFF);
        xport_gte_write_data(8, 0);
        dst = hmd_projection_triplets(base, count);
        do
        {
            HMD_NORMAL_REF masked = {0};
            memcpy(input_words, vertices, sizeof(input_words));
            for (idx = 0; idx < 6; ++idx)
            {
                xport_gte_write_data(idx, input_words[idx]);
            }
            xport_gte_execute(0xF80416);
            if (damage && damage_idx < (uint32)damage->damage_count)
                masked = damage->damage[damage_idx];
            if (masked.res)
            {
                for (idx = 0; idx < 3; ++idx)
                {
                    if (masked.res == model && part.normal_file_offset + (normal_idx + idx) * sizeof(SVECTOR) == masked.file_offset)
                    {
                        xport_gte_write_data(20 + idx, xport_gte_read_data(20 + idx) & 0xFF0000FF);
                        hd_damage(part.normal_file_offset + (normal_idx + idx) * sizeof(SVECTOR));
                        ++damage_idx;
                        if (idx != 2)
                            masked = damage_idx < (uint32)damage->damage_count ? damage->damage[damage_idx] : (HMD_NORMAL_REF){0};
                    }
                }
            }
            vertices += 3;
            for (idx = 0; idx < 3; ++idx)
            {
                dst[idx].colour = xport_gte_read_data(20 + idx);
            }
            if (count == 0x80000000)
                xport_mips_overflow_exception(0x800D1EB0);
            --count;
            normal_idx += 3;
            dst += 3;
        } while (count != 0);
        --parts;
        if (parts != 0)
        {
            frames += 1;
            uint32 vertex_count = part.header->vertex_count;
            if (base > hmd_projection.capacity || vertex_count > hmd_projection.capacity - base)
                abort();
            base += vertex_count;
            ++part_idx;
            part = hmd_part_view(model, part_idx, 1);
        }
    } while (parts != 0);
    {
        uint32 remaining = part.header->polygon_count - 1;
        do
        {
            uint32 uv2_vertex0 = polygons->uv2_vertex0;
            uint32 vertices12 = polygons->vertices12;
            const HMD_PROJECTED_VERTEX *v0 = hmd_projection_vertex(model, uv2_vertex0 >> 16);
            const HMD_PROJECTED_VERTEX *v2 = hmd_projection_vertex(model, vertices12 >> 16);
            const HMD_PROJECTED_VERTEX *v1 = hmd_projection_vertex(model, vertices12 & 0xFFFF);
            uint32 depth, colour0;
            uint32 *tag;
            sint32 area;
            xport_gte_write_data(12, v0->sxy);
            uint32 depth0 = v0->depth;
            xport_gte_write_data(13, v1->sxy);
            uint32 depth1 = v1->depth;
            xport_gte_write_data(14, v2->sxy);
            uint32 depth2 = v2->depth;
            uint32 depth_sum = hmd_checked_add(depth0, depth1, 0x800D1F5C);
            xport_gte_execute(0x1400006);
            depth = hmd_checked_add(depth_sum, depth2, 0x800D1F64) >> 2;
            if (depth != 0)
            {
                uint32 sxy;
                sint32 x, y;
                if (depth >= 8185)
                    depth = 8184;
                tag = render_ordering_slot(ordering, (sint32)(depth - (uint32)((uint16)packed_mode) & 0xFFFFFFFC));
                area = xport_gte_read_data(24);
                uint32 uv0_clut = polygons->uv0_clut;
                uint32 uv1_tpage = polygons->uv1_tpage;
                uint32 visible = area > 0;
                if (visible && area < 65)
                {
                    sxy = xport_gte_read_data(12);
                    x = (sint16)sxy;
                    y = (sint32)sxy >> 16;
                    if (x <= 0)
                        x = -x;
                    if (y <= 0)
                        y = -y;
                    visible = x < 195 && y < 123;
                }
                if (visible)
                {
                    colour0 = v0->colour;
                    uint32 link = *tag & 0xFFFFFF;
                    if (colour0 >> 24 != 0)
                    {
                        if ((mode & 16) != 0)
                        {
                            if (hmd_trail_packet_available(packet, limit, 24))
                            {
                                render_packet_require_output(packet, 24);
                                packet[0] = link | 0x04000000;
                                packet[1] = 0x2200FF48;
                                for (idx = 0; idx < 3; ++idx)
                                {
                                    packet[2 + idx] = xport_gte_read_data(12 + idx);
                                }
                                packet[5] = depth;
                                *tag = gpu_packet_link((uintptr)packet);
                                packet += 6;
                            }
                        }
                        else
                        {
                            uint32 colour1 = v1->colour, colour2 = v2->colour;
                            render_packet_require_output(packet, 40);
                            packet[0] = link | 0x09000000;
                            if (mode <= 0)
                                colour0 |= 0x02000000;
                            packet[1] = colour0;
                            packet[2] = xport_gte_read_data(12);
                            packet[3] = uv0_clut;
                            packet[4] = colour1;
                            packet[5] = xport_gte_read_data(13);
                            packet[6] = uv1_tpage;
                            packet[7] = colour2;
                            packet[8] = xport_gte_read_data(14);
                            packet[9] = (uint16)uv2_vertex0;
                            hd_packet(packet, (uint32)(polygons - hmd_model_polygons(model)));
                            *tag = gpu_packet_link((uintptr)packet);
                            packet += 10;
                        }
                    }
                }
            }
            ++polygons;
        } while (remaining-- != 0);
    }
    GsSetWorkBase(packet);
    for (idx = 16; idx <= 20; ++idx)
    {
        xport_gte_write_control(idx, 0);
    }
}

static void hmd_native_lights(const ANIMATION_RESOURCE *model, const ANIMATION *anim, uint8 small)
{
    hmd_transform_begin();
    const uint32 *colors = render_matrices.light_colors;
    uint32 tint = hmd_submission.tint;
    const ANIMATION_BINDING *damage = hmd_damage_selection();
    for (uint32 part_idx = 0; part_idx < (uint32)model->part_count; ++part_idx)
    {
        if (small)
        {
            hmd_transform(&anim->parts[part_idx]->world);
        }
        else
        {
            EGSDisplaySetupGTE_SP(&anim->parts[part_idx]->world);
        }
        xport_gte_write_control(16, colors[0] | tint << 16);
        xport_gte_write_control(17, colors[1] | tint);
        xport_gte_write_control(18, tint << 16 | tint);
        xport_gte_write_control(19, colors[2] | tint << 16);
        xport_gte_write_control(20, tint << 16 | tint);
        hd_light(part_idx);
        colors += 3;
        if (!small && damage)
        {
            HMD_PART_VIEW part = hmd_part_view(model, part_idx, 1);
            uint64 end = part.normal_file_offset + (uint64)part.header->normal_triplets * 3 * sizeof(SVECTOR);
            for (sint32 idx = 0; idx < damage->damage_count; ++idx)
            {
                const HMD_NORMAL_REF *normal = &damage->damage[idx];
                if (normal->res == model && normal->file_offset >= part.normal_file_offset && normal->file_offset < end && (normal->file_offset - part.normal_file_offset) % sizeof(SVECTOR) == 0)
                {
                    hd_damage(normal->file_offset);
                }
            }
        }
    }
    for (uint32 idx = 16; idx <= 20; ++idx)
    {
        xport_gte_write_control(idx, 0);
    }
}

static void DoSortHMD(const ANIMATION_RESOURCE *model, sint32 packed_mode, const RENDER_OT_TARGET *ordering, ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CFE64, "SCUS_942.40");
    // original sha256: 645c869366d636994968584b3895a5eacbc0f1441624d4b0879d9da030ac6f63
    GAME_FILE_BUFFER span = animation_res_file_span(model, 0, sizeof(HMD_HEADER), 4);
    const HMD_HEADER *header = (const HMD_HEADER *)span.data;
    uint32 format = header->tag & 1;
    if (anim->flags[0] & 0xA0)
    {
        frame_update_hierarchy(anim->frame);
        anim->flags[0] = (uint8)(anim->flags[0] & 0x7F);
    }
    if (anim->flags[0] & 0x14)
    {
        if (anim->flags[0] & 4)
            anim->flags[0] = (uint8)(anim->flags[0] & 0xFB);
        return;
    }
    if (anim->flags[2] & 0x10)
    {
        FRAME **frames = anim->parts;
        ANIMATION_LIGHTING *lights = anim->lighting;
        const MATRIX *frame = &frames[0]->world;
        const uint32 *light_colors = lights->colors;
        sint32 x = frame->m[0][2];
        sint32 y = frame->m[1][2];
        sint32 z = frame->m[2][2];
        if (light_colors == animation_gunflash_colors)
        {
            x = -x;
            z = -z;
        }
        else
            y = -y;
        render_matrices.light_colors = light_colors;
        MATRIX *directions = gs_get_light_directions();
        directions->m[0][0] = (sint16)x;
        directions->m[0][1] = (sint16)y;
        directions->m[0][2] = (sint16)z;
    }
    egsDisplaySetupDamage(model, anim);
    hd_model(view_at(views.current_index), anim, model, packed_mode);
    if (hd_native())
    {
        const ANIMATION_RESOURCE *detail = hd_model_source(anim, model);
        uint32 detail_tag;
        animation_res_file_read(detail, 0, &detail_tag, sizeof(detail_tag));
        hmd_native_lights(detail, anim, (uint8)(detail_tag & 1));
        hd_mesh(view_at(views.current_index), ordering->table, ordering->origin);
    }
    else if (format)
        EGSDisplaySortSmallHMD(model, packed_mode, ordering, anim);
    else
        EGSDisplaySortHMD(model, packed_mode, ordering, anim);
    anim->flags[0] = (uint8)(anim->flags[0] | 0x40);
    render_matrices.light_colors = animation_default_light_colors;
}

static const HMD_PART_FILE *hmd_part_file(const ANIMATION_RESOURCE *model, uint32 part_idx)
{
    if (!model || model->kind != ANIMATION_RESOURCE_HMD || model->part_count <= 0 || !model->parts || part_idx >= (uint32)model->part_count)
        abort();
    const GAME_FILE_BUFFER *src = &model->parts[part_idx].src;
    if (!src->data || src->size > src->capacity || src->size < 68 || ((uintptr)src->data & 3))
        abort();
    const HMD_PART_FILE *part = (const HMD_PART_FILE *)src->data;
    if (part->bytes > src->size || part->bytes < 68 || !part->vertex_triplets || part->vertex_triplets > (part->bytes - 68) / 24)
        abort();
    return part;
}

HMD_PART_VIEW hmd_part_view(const ANIMATION_RESOURCE *model, uint32 part_idx, uint8 with_normals)
{
    const HMD_PART_FILE *header = hmd_part_file(model, part_idx);
    const ANIMATION_RESOURCE_PART *part = &model->parts[part_idx];
    GAME_FILE_BUFFER span = animation_res_file_span(model, part->file_offset, part->src.size, 4);
    if (span.data != part->src.data)
        abort();
    uint32 normal_offset = 68 + 24 * header->vertex_triplets;
    HMD_PART_VIEW view = {.header = header, .vertices = (const SVECTOR *)(span.data + 68)};
    if (with_normals)
    {
        if (!header->normal_triplets || header->normal_triplets > (header->bytes - normal_offset) / 24)
            abort();
        view.normals = (const SVECTOR *)(span.data + normal_offset);
        view.normal_file_offset = part->file_offset + normal_offset;
    }
    return view;
}

static void hmd_small_prepare(const ANIMATION_RESOURCE *model)
{
    uint32 base = 0, needed = 0;
    hmd_part_file(model, 0);
    for (uint32 part_idx = 0; part_idx < (uint32)model->part_count; ++part_idx)
    {
        const HMD_PART_FILE *part = hmd_part_file(model, part_idx);
        uint32 count = 3 * part->vertex_triplets;
        if (count > 0xFFFFFFFF / sizeof(*hmd_small_projection.vertices) || base > 0xFFFFFFFF / sizeof(*hmd_small_projection.vertices) - count)
            abort();
        uint32 end = base + count;
        if (end > needed)
            needed = end;
        if (part_idx + 1 < (uint32)model->part_count)
        {
            if (part->vertex_count > 0xFFFFFFFF - base)
                abort();
            base += part->vertex_count;
        }
    }
    if (needed > hmd_small_projection.capacity)
    {
        void *vertices = realloc(hmd_small_projection.vertices, needed * sizeof(*hmd_small_projection.vertices));
        if (!vertices)
            abort();
        hmd_small_projection.vertices = vertices;
        hmd_small_projection.capacity = needed;
    }
}

static const HMD_POLYGON_FILE *hmd_model_polygons(const ANIMATION_RESOURCE *model)
{
    GAME_FILE_BUFFER span = animation_res_file_span(model, 0, sizeof(HMD_HEADER), 4);
    const HMD_HEADER *header = (const HMD_HEADER *)span.data;
    const HMD_PART_FILE *last = hmd_part_file(model, model->part_count - 1);
    uint32 bytes = animation_res_file_size(model);
    if (header->polygon_words > (bytes - sizeof(*header)) / 4 || !last->polygon_count || last->polygon_count > header->polygon_words / 4)
        abort();
    span = animation_res_file_span(model, sizeof(*header), last->polygon_count * sizeof(HMD_POLYGON_FILE), 4);
    return (const HMD_POLYGON_FILE *)span.data;
}

static const HMD_SMALL_VERTEX *hmd_small_vertex(const ANIMATION_RESOURCE *model, uint32 proj_offset)
{
    /* polygon offsets address the original eight-byte projected records */
    uint32 idx = proj_offset / 8, base = 0;
    if (proj_offset % 8 || idx >= hmd_small_projection.capacity)
        abort();
    for (uint32 part_idx = 0; part_idx < (uint32)model->part_count; ++part_idx)
    {
        const HMD_PART_FILE *part = hmd_part_file(model, part_idx);
        if (idx >= base && idx - base < 3 * part->vertex_triplets)
            return hmd_small_projection.vertices + idx;
        base += part->vertex_count;
    }
    /* never read a cache gap merely because it fits the allocated backing */
    abort();
}

static void EGSDisplaySortSmallHMD(const ANIMATION_RESOURCE *model, sint32 packed_mode, const RENDER_OT_TARGET *ordering, ANIMATION *anim)
{
    const HMD_POLYGON_FILE *polygon;
    const HMD_PART_FILE *part;
    const HMD_SMALL_VERTEX *v0, *v1, *v2;
    HMD_SMALL_VERTEX *dst;
    const SVECTOR *vertices;
    uint32 base, part_idx, parts, batches;
    uint32 *packet;
    FRAME **frames;
    const uint32 *light_colors;
    uint32 words[3], input_words[6], idx, tint_half, tint_pair;
    uint32 *packet_limit;
    uint32 tint;
    uint32 uv2_vertex0, vertices12, depth0, depth1, depth2;
    uint32 depth, uv0, uv1, link, remaining;
    uint32 *slot;
    sint32 area, x, y, view_idx;
    uint32 mode = packed_mode >> 16, bias = (uint16)packed_mode;
    FUNCTION_MARKER(0x800D2424, "SCUS_942.40");
    // original sha256: beb71ddf71cb5de09b460d6476a46bccdc460e762c236cff03720147f73c5146
    packet_limit = hmd_submission.limit;
    tint = hmd_submission.tint;
    view_idx = (sint16)views.current_index;
    (void)view_idx;
    light_colors = render_matrices.light_colors;
    hmd_transform_begin();
    hmd_small_prepare(model);
    polygon = hmd_model_polygons(model);
    packet = GsGetWorkBase();
    part_idx = 0;
    part = hmd_part_file(model, part_idx);
    frames = anim->parts;
    parts = model->part_count;
    base = 0;
    for (;;)
    {
        hmd_transform(&frames[0]->world);
        tint_half = tint;
        tint_pair = tint_half << 16 | tint_half;
        words[0] = light_colors[0];
        words[1] = light_colors[1];
        words[2] = light_colors[2];
        xport_gte_write_control(16, words[0] | tint_half << 16);
        xport_gte_write_control(17, words[1] | tint_half);
        xport_gte_write_control(18, tint_pair);
        xport_gte_write_control(19, words[2] | tint_half << 16);
        xport_gte_write_control(20, tint_pair);
        hd_light(part_idx);
        light_colors += 3;
        batches = part->vertex_triplets;
        vertices = (const SVECTOR *)(model->parts[part_idx].src.data + 68);
        dst = hmd_small_projection.vertices + base;
        do
        {
            memcpy(input_words, vertices, sizeof(input_words));
            for (idx = 0; idx < 6; ++idx)
            {
                xport_gte_write_data(idx, input_words[idx]);
            }
            xport_gte_execute(0x280030);
            --batches;
            vertices += 3;
            for (idx = 0; idx < 3; ++idx)
            {
                dst[idx].sxy = xport_gte_read_data(12 + idx);
                dst[idx].depth = xport_gte_read_data(17 + idx);
            }
            dst += 3;
        } while (batches);
        --parts;
        if (!parts)
            break;
        frames += 1;
        base += part->vertex_count;
        ++part_idx;
        part = hmd_part_file(model, part_idx);
    }
    xport_gte_write_data(6, 0x24FFFFFF);
    xport_gte_write_data(8, 0);
    xport_gte_write_data(0, 4095);
    xport_gte_write_data(1, 4095);
    xport_gte_execute(0xE80413);
    remaining = part->polygon_count - 1;
    do
    {
        uv2_vertex0 = polygon->uv2_vertex0;
        vertices12 = polygon->vertices12;
        v0 = hmd_small_vertex(model, uv2_vertex0 >> 16);
        v1 = hmd_small_vertex(model, (uint16)vertices12);
        v2 = hmd_small_vertex(model, vertices12 >> 16);
        xport_gte_write_data(12, v0->sxy);
        depth0 = v0->depth;
        xport_gte_write_data(13, v1->sxy);
        depth1 = v1->depth;
        xport_gte_write_data(14, v2->sxy);
        depth2 = v2->depth;
        uint32 depth_sum = hmd_checked_add(depth0, depth1, 0x800D26C8);
        xport_gte_execute(0x1400006);
        depth = hmd_checked_add(depth_sum, depth2, 0x800D26D0) >> 2;
        if (depth)
        {
            slot = render_ordering_slot(ordering, (sint32)(depth - bias & 0xFFFFFFFC));
            area = xport_gte_read_data(24);
            uv0 = polygon->uv0_clut;
            uv1 = polygon->uv1_tpage;
            if (area > 0)
            {
                uint32 visible = 1;
                if (area < 65)
                {
                    uint32 sxy = xport_gte_read_data(12);
                    x = (sint16)sxy;
                    y = (sint32)sxy >> 16;
                    if (x <= 0)
                        x = -x;
                    if (y <= 0)
                        y = -y;
                    visible = x < 195 && y < 123;
                }
                if (visible)
                {
                    link = *slot & 0xFFFFFF;
                    if (mode & 0x10)
                    {
                        if (hmd_trail_packet_available(packet, packet_limit, 24))
                        {
                            render_packet_require_output(packet, 24);
                            packet[0] = link | 0x04000000;
                            packet[1] = 0x2000FF48;
                            packet[2] = xport_gte_read_data(12);
                            packet[3] = xport_gte_read_data(13);
                            packet[4] = xport_gte_read_data(14);
                            packet[5] = depth;
                            *slot = gpu_packet_link((uintptr)packet);
                            packet += 6;
                        }
                    }
                    else
                    {
                        render_packet_require_output(packet, 32);
                        packet[0] = link | 0x07000000;
                        packet[1] = xport_gte_read_data(22);
                        packet[2] = xport_gte_read_data(12);
                        packet[3] = uv0;
                        packet[4] = xport_gte_read_data(13);
                        packet[5] = uv1;
                        packet[6] = xport_gte_read_data(14);
                        packet[7] = (uint16)uv2_vertex0;
                        hd_packet(packet, (uint32)(polygon - hmd_model_polygons(model)));
                        *slot = gpu_packet_link((uintptr)packet);
                        packet += 8;
                    }
                }
            }
        }
        ++polygon;
    } while (remaining-- != 0);
    GsSetWorkBase(packet);
    for (idx = 16; idx <= 20; ++idx)
    {
        xport_gte_write_control(idx, 0);
    }
}

void hmd_select(ANIMATION *anim)
{
    FUNCTION_MARKER(0x800D0D9C, "SCUS_942.40");
    hmd_selection.target = anim;
}

void EGSDisplayRegisterInfraredModel(const ANIMATION_RESOURCE *res)
{
    FUNCTION_MARKER(0x800D0D90, "SCUS_942.40");
    hmd_selection.infrared_model = res;
}

static uint32 add(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < -2147483647 - 1 || sum > 2147483647)
        xport_mips_overflow_exception(site);
    return (uint32)sum;
}

static void vertex(const ANIMATION_RESOURCE *res, uint32 value, uint32 shift, uint32 idx)
{
    if (shift == 3)
    {
        const uint32 *vertex = (const uint32 *)animation_res_file_span(res, value, 8, 4).data;
        xport_gte_write_data(idx * 2, vertex[0]);
        xport_gte_write_data(idx * 2 + 1, vertex[1]);
    }
    else
    {
        xport_gte_write_data(idx * 2, (sint32)(value << 22) >> 22 & 0xffffu | (sint32)(value << 12) >> 6 & 0xffff0000);
        xport_gte_write_data(idx * 2 + 1, (uint32)((sint32)value >> 20));
    }
}

static const MATRIX *billboard_matrix(const MATRIX *source, const sint16 basis[3][3], MATRIX *matrix)
{
    *matrix = *source;
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 column = 0; column < 3; ++column)
        {
            matrix->m[row][column] = (row + column) & 1 ? (sint16)-basis[row][column] : basis[row][column];
        }
    }
    return matrix;
}

static sint32 EGSDisplaySortGMD(const ANIMATION_RESOURCE *res, uint32 object_flags, const RENDER_OT_TARGET *ordering, sint32 render_flags)
{
    FUNCTION_MARKER(0x800CF0E4, "SCUS_942.40");
    // original sha256: ba469508bfae6f48c5c856130d169f57889d9a03f0d16c90b2306b51806b9937
    const uintptr limit = (uintptr)render_packets.submission_end;
    uint32 *packet, *bucket;
    uint32 remaining, positions_offset, normals_offset, poly_offset, shift, indices;
    const GMD_FILE_POLYGON *polygon;
    uint32 next_vertex_data[3];
    uint32 idx;
    XASSERT(res && res->kind == ANIMATION_RESOURCE_GMD);
    const GMD_FILE_HEADER *header = (const GMD_FILE_HEADER *)animation_res_file_span(res, 0, sizeof(*header), 4).data;
    packet = GsGetWorkBase();
    remaining = header->polygon_count;
    positions_offset = header->positions_offset;
    normals_offset = header->normals_offset;
    poly_offset = sizeof(*header);
    polygon = (const GMD_FILE_POLYGON *)animation_res_file_span(res, poly_offset, sizeof(*polygon), 4).data;
    indices = polygon->vertices_flags;
    shift = (sint32)indices < 0 ? 2 : 3;
    for (idx = 0; idx < 3; ++idx)
    {
        next_vertex_data[idx] = positions_offset + ((indices >> (8 * idx) & 255) << shift);
    }
    if (shift != 3)
    {
        for (idx = 0; idx < 3; ++idx)
        {
            animation_res_file_read(res, next_vertex_data[idx], &next_vertex_data[idx], sizeof(next_vertex_data[idx]));
        }
    }
    for (;;)
    {
        if ((uintptr)packet > limit || limit - (uintptr)packet < 40)
        {
            render_frame.packets_exhausted = 1;
            break;
        }
        uint32 colour, flags = render_flags, depth, texture, uv;
        int exhausted = 0;
        for (idx = 0; idx < 3; ++idx)
        {
            vertex(res, next_vertex_data[idx], shift, idx);
        }
        xport_gte_execute(0x280030);
        colour = xport_gte_read_control(13) ? 0x34ffffff : 0x3400ff00;
        if (remaining > 1)
        {
            animation_res_file_read(res, poly_offset + 24, &indices, sizeof(indices));
            for (idx = 0; idx < 3; ++idx)
            {
                next_vertex_data[idx] = positions_offset + ((indices >> (8 * idx) & 255) << shift);
            }
            if (shift != 3)
            {
                for (idx = 0; idx < 3; ++idx)
                {
                    animation_res_file_read(res, next_vertex_data[idx], &next_vertex_data[idx], sizeof(next_vertex_data[idx]));
                }
            }
        }
        indices = polygon->vertices_flags;
        depth = xport_gte_read_data(16);
        depth = add(depth, xport_gte_read_data(17), 0x800CF2C8);
        depth = add(depth, xport_gte_read_data(18), 0x800CF2D4) >> 2;
        xport_gte_execute(0x1400006);
        if ((indices >> 24 & 127) == 1 && object_flags & 128)
            goto next_polygon;
        if ((indices >> 24 & 127) == 0)
        {
            if (!(object_flags & 16))
                goto next_polygon;
            flags = 0x80000000;
        }
        if (((sint32)xport_gte_read_data(24)) < 0)
            goto next_polygon;
        render_packet_require_output(packet, 40);
        packet[5] = xport_gte_read_data(13);
        packet[8] = xport_gte_read_data(14);
        packet[2] = xport_gte_read_data(12);
        texture = polygon->uv0_texture;
        if (render_flags & 32 || (sint32)texture < 0)
            colour |= 0x02000000;
        if ((sint32)flags >= 0)
        {
            uint32 normal_indices = polygon->normal_indices;
            for (idx = 0; idx < 3; ++idx)
            {
                uint32 packed_normal;
                uint32 offset = normals_offset + ((normal_indices >> (8 * idx) & 255) << shift);
                animation_res_file_read(res, offset, &packed_normal, sizeof(packed_normal));
                xport_gte_write_data(idx * 2, (uint32)((sint32)((packed_normal & 255) << 24) >> 18) & 0xffff | ((uint32)((sint32)((packed_normal & 0xff00) << 16) >> 2)));
                xport_gte_write_data(idx * 2 + 1, (uint32)((sint32)(packed_normal << 8) >> 18));
            }
            xport_gte_write_data(6, colour);
            xport_gte_write_data(8, 0);
            xport_gte_execute(0xF80416);
        }
        else
        {
            xport_gte_write_data(20, colour);
            xport_gte_write_data(21, colour);
            xport_gte_write_data(22, colour);
            texture = texture & 0xff9fffff | 0x00200000;
        }
        uv = polygon->uv1_uv2;
        packet[3] = texture & 0xffff | ((texture >> 24 & 127) + 480) << 22 | 0x00300000;
        texture = uv & 0xffff | texture & 0x00ff0000;
        if ((texture >> 16 & 15) < 6)
            texture = add(texture, 0x00060000, 0x800CF4C0);
        packet[6] = texture;
        packet[9] = uv >> 16;
        sint32 slot_idx = ordering->origin + (sint32)((depth & 0xFFFC) >> 2);
        RENDER_OT_TARGET target = {ordering->table, slot_idx < 0 ? 0 : slot_idx};
        bucket = render_ordering_slot(&target, 0);
        packet[0] = *bucket;
        packet[0] = packet[0] & 0xFFFFFF | 0x09000000;
        *bucket = gpu_packet_link((uintptr)packet);
        *bucket &= 0xFFFFFF;
        packet[1] = xport_gte_read_data(20);
        packet[4] = xport_gte_read_data(21);
        packet[7] = xport_gte_read_data(22);
        hd_packet(packet, (poly_offset - sizeof(GMD_FILE_HEADER)) / sizeof(GMD_FILE_POLYGON));
        packet += 10;
        exhausted = limit - (uintptr)packet < 40;
    next_polygon:
        remaining -= 1;
        if (exhausted)
        {
            render_frame.packets_exhausted = 1;
            break;
        }
        poly_offset += sizeof(*polygon);
        if ((sint32)remaining <= 0)
            break;
        polygon = (const GMD_FILE_POLYGON *)animation_res_file_span(res, poly_offset, sizeof(*polygon), 4).data;
    }
    GsSetWorkBase(packet);
    return 0;
}

static void colour(sint32 r, sint32 g, sint32 b)
{
    xport_gte_write_control(13, r);
    xport_gte_write_control(14, g);
    xport_gte_write_control(15, b);
}

static sint32 attenuate(sint32 colour, sint32 distance, sint32 span)
{
    sint32 product = (uint32)(sint32)(sint16)colour * (uint32)distance;
    if (!span)
        xport_mips_break(7);
    if (span == -1 && product == -2147483647 - 1)
        xport_mips_break(6);
    return product / span;
}

void SortGs(VIEW *view, LIST_NODE *node, sint32 index)
{
    uint32 fog_cfg, view_mode, view_flags, fade, scene_enabled, infrared_tint = 0, dimmed = 0;
    ANIMATION *reference;
    ANIMATION *level_sector;
    uint32 level_sector_flags, camera_sector_flags, same_sector_flags = 0;
    ANIMATION *camera_sector;
    VEC3 pos;
    RENDER_OT_TARGET ordering;
    sint32 fog_start, fog_end;
    VEC3 dir, up;
    sint16 basis_coeffs[3][3] = {
        {4096, 0,    0   },
        {0,    4096, 0   },
        {0,    0,    4096},
    };
    FUNCTION_MARKER(0x800CDE88, "SCUS_942.40");
    fog_cfg = render_fog.configured_parameters;
    fog_start = (uint16)fog_cfg;
    view_mode = (uint8)view->ordinal;
    ordering = (RENDER_OT_TARGET){render_view_ordering(index), 0};
    if (view_mode)
        fog_start += fog_start >> 3;
    fog_end = (uint32)fog_start + (uint32)((sint32)(4096 - (uint32)fog_start) >> ((fog_cfg >> 16) - 1 & 31));
    view_flags = view->flags;
    fade = render_fog.active_parameters;
    scene_enabled = render_frame.scene_enabled;
    reference = point_lighting.prepared[0].animation;
    if (view_flags & 0x10)
    {
        infrared_tint = infrared.colour == infrared_filter_colour;
    }
    if (!view_mode && !(view_flags & 0x10))
    {
        if (view_flags & 0x80)
            dimmed = 1;
        else if ((uint8)view_at(3)->flags & 1)
            dimmed = 1;
    }
    level_sector = level_current_sector_animation;
    pos.u[0] = view->frame->world.t[0];
    level_sector_flags = level_sector->master->flags & 0x20000;
    pos.u[1] = view->frame->world.t[1];
    pos.u[2] = view->frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    camera_sector = EGSDisplayGetPointSector(&pos);
    if (camera_sector)
    {
        camera_sector_flags = camera_sector->master->flags & 0x20000;
    }
    else
        camera_sector_flags = 666;
    if (camera_sector_flags == level_sector_flags && camera_sector_flags != 666)
        same_sector_flags = 1;
    if (render_frame.scene_tick < 9)
        return;
    if (view->scene)
    {
        uint16 coeffs[9];
        FRAME *reference_frame = view_at(0)->frame;
        for (uint32 idx = 0; idx < 9; ++idx)
        {
            coeffs[idx] = reference_frame->world.m[idx / 3][idx % 3];
        }
        dir.v[0] = -((sint16)coeffs[0]);
        dir.v[1] = 0;
        dir.v[2] = -((sint16)coeffs[6]);
        GTEMath_VectorNormal(&dir, &dir);
        up.v[0] = 0 - (uint32)dir.v[2];
        up.v[1] = 4096;
        up.v[2] = dir.v[0];
        GTEMath_VectorNormal(&up, &up);
        basis(&up, basis_coeffs);
    }
    while (node)
    {
        ANIMATION *anim = node->value;
        ANIMATION_MASTER *master = anim->master;
        uint32 master_flags = master->flags;
        ANIMATION *counterpart = NULL, *sector;
        ANIMATION_RESOURCE *render_model;
        ANIMATION_LIGHTING *lighting;
        uint32 style, anim_flags, raise_bias;
        uint8 extra = 0;
        uint32 saved_colour[3];
        uint8 render_flags;
        MATRIX billboard;
        const MATRIX *display_world = &anim->frame->world;
        sint32 light_r = 0, light_g = 0, light_b = 0;
        sint32 fade_end = fog_end, fade_span = (uint32)fog_end - (uint32)fog_start, far_limit, depth;
        sint32 r, g, b, bias;
        if (!(master_flags & 0x06000000))
            goto next_node;
        if (anim->flags[0] & 8)
            goto next_node;
        style = anim->flags[1];
        if (master_flags & 0x400000 && anim->flags[2] & 0x40)
            far_limit = 20000;
        else if (dimmed)
            far_limit = 900;
        else
        {
            far_limit = 2000;
            if (!(master_flags & 0x10000))
                far_limit = 4500;
            else
            {
                counterpart = anim->attachment;
                if (counterpart)
                    far_limit = 4500;
                else if (!hd_native() && master->far_res)
                {
                    display_world = billboard_matrix(&anim->frame->world, basis_coeffs, &billboard);
                }
            }
        }
        if (!(master_flags & 0x100000))
        {
            sint32 light_count = render_light_snapshot.count;
            uint32 light_idx = 0;
            if (light_count > 0)
            {
                do
                {
                    const RENDER_LIGHT *light = &render_light_snapshot.lights[light_idx];
                    sint16 heading = light->heading;
                    uint8 red_tint = light->red_tint;
                    VEC3 light_pos;
                    sint32 angle, intensity, falloff_shift, light_dist;
                    light_pos.v[0] = anim->frame->world.t[0];
                    light_pos.v[1] = anim->frame->world.t[1];
                    light_pos.v[2] = anim->frame->world.t[2];
                    light_pos.v[1] = 0 - (uint32)light_pos.v[1];
                    light_dist = FuzzyXZDistancePoint2Point(&light_pos, &light->position);
                    sector = anim->sector;
                    if (sector && render_light_snapshot.selected_index != (sint32)light_idx)
                    {
                        if (sector->master->flags & 0x100000)
                            goto next_light;
                    }
                    if (light_dist >= (red_tint ? 1281 : 2081))
                        goto next_light;
                    VEC3 light_delta;
                    light_delta.v[0] = (uint32)light_pos.v[0] - (uint32)light->position.v[0];
                    light_delta.v[1] = (uint32)light_pos.v[1] - (uint32)light->position.v[1];
                    light_delta.v[2] = (uint32)light_pos.v[2] - (uint32)light->position.v[2];
                    angle = (uint32)ratan2(light_delta.v[2], light_delta.v[0]) - (uint32)(sint32)heading;
                    if (angle < 0)
                        angle = (uint32)angle + 4096;
                    if (angle >= 2049)
                        angle = 4096 - (uint32)angle;
                    if (angle < 600)
                    {
                        intensity = 600 - (uint32)angle;
                        falloff_shift = light_dist >> 9;
                        if (falloff_shift < 2)
                            falloff_shift = 2;
                        intensity >>= (uint32)falloff_shift & 31;
                        light_r = (uint32)light_r + (uint32)intensity;
                        if (red_tint)
                        {
                            light_r = intensity >> 2;
                            light_g = (uint32)light_g + (uint32)(intensity >> 4);
                            light_b = (uint32)light_b + (uint32)(intensity >> 4);
                        }
                        else
                        {
                            light_g = (uint32)light_g + (uint32)intensity;
                            light_b = (uint32)light_b + (uint32)intensity;
                        }
                    }
                next_light:
                    light_count = render_light_snapshot.count;
                    ++light_idx;
                } while ((sint32)light_idx < light_count);
            }
        }
        if (anim->flags[1] & 0x80)
        {
            fade_end = (uint32)fade_end + (uint32)(fade_end >> 1);
            fade_span = (uint32)fade_end - (uint32)fog_start;
        }
        EGSDisplayTMDSetupGTE(display_world);
        depth = EGSDisplayTMDOnScreen(far_limit, (((uint32)anim->flags[2] & 0x20) ? 1024 : view_mode ? 140 : 400));
        if (!(anim->flags[2] & 0x40))
        {
            if (!depth)
            {
                render_model = (anim->flags[2] & 4) ? master->far_res : master->res;
                if (master_flags & 0x10000 && !counterpart && master->far_res)
                    render_model = master->far_res;
                if (master_flags & 0x400000 || !render_model || render_model->kind != ANIMATION_RESOURCE_GMD)
                    goto next_node;
                depth = hd_admit(view, anim, render_model, far_limit);
                if (!depth)
                    goto next_node;
                extra = 1;
                for (uint32 channel = 0; channel < 3; ++channel)
                {
                    saved_colour[channel] = xport_gte_read_control(13 + channel);
                }
            }
            if (fade)
            {
                if (fade_end < depth)
                    goto next_node;
            }
        }
        r = ((uint32)anim->flags[1] & 0x10) ? (sint32)(((uint32)anim->flags[1] & 15) << 8) : 3072;
        r = (uint32)r + ((uint32)light_r << 4);
        if (r >= 4096)
            r = 4095;
        if (view_flags & 0x10)
        {
            r = 0;
            g = 1023;
            b = -(anim->flags[3] >> 7) & 400;
        }
        else if (anim->flags[1] & 0x40)
        {
            sint32 packed = anim->packed_colour;
            if (!packed)
            {
                RGB16 colour;
                EGSDisplayCalculateHMDTerrainLighting(view_at(0)->scene, anim, &colour);
                packed = ((uint32)((sint16)colour.u[0] >> 4) << 16) + ((uint32)((sint16)colour.u[1] >> 4) << 8) + (uint32)((sint16)colour.u[2] >> 4);
                if (!extra)
                {
                    anim->packed_colour = packed ? packed : 1;
                }
            }
            r = packed >> 16;
            g = (uint32)packed >> 8 & 255;
            b = (uint8)packed;
            if (light_r)
            {
                r = (uint32)r + (uint32)light_r;
                if (r >= 256)
                    r = 255;
                g = (uint32)g + (uint32)light_g;
                if (g >= 256)
                    g = 255;
                b = (uint32)b + (uint32)light_b;
                if (b >= 256)
                    b = 255;
            }
            r = (uint32)r << 4;
            g = (uint32)g << 4;
            b = (uint32)b << 4;
        }
        else
        {
            g = b = r;
            if (light_r >= 31 && light_b < light_r)
            {
                sint32 shade = r >> 6;
                if (light_r < 256)
                    r = (uint32)(shade < light_r ? light_r : shade) << 4;
                else
                    r = shade < 255 ? 4080 : (sint32)((uint32)shade << 4);
                g = b = 0;
            }
        }
        if (fade && fog_start < depth)
        {
            sint32 remaining = (uint32)fade_end - (uint32)depth;
            r = attenuate(r, remaining, fade_span);
            g = attenuate(g, remaining, fade_span);
            b = attenuate(b, remaining, fade_span);
        }
        colour(r, g, b);
        render_flags = (uint8)(anim->flags[2] & 0x7F);
        if (!extra)
            anim->flags[2] = render_flags;
        if (counterpart)
        {
            lighting = counterpart->lighting;
            if (!scene_enabled)
                goto next_node;
            if (!counterpart->scene_node)
                goto next_node;
            if (counterpart == reference)
            {
                if ((sint32)render_frame.reference_depth < 37)
                    goto next_node;
            }
            if (!(view_flags & 0x10))
            {
                if (!(view_at(3)->flags & 1))
                    goto copy_counterpart;
            }
            if (counterpart == reference)
                goto next_node;
        copy_counterpart:;
            render_flags = (uint8)(render_flags & 15 | counterpart->flags[2] & 0xF0 | 0x80);
            if (!extra)
                anim->flags[2] = render_flags;
            if (counterpart->flags[1] & 0x20)
                style |= 0x20;
            if (!(view_flags & 0x10))
            {
                b = (uint16)lighting->color.b;
                colour(((uint16)lighting->color.r), ((uint16)lighting->color.g), b);
            }
            bias = -48;
            if (!(counterpart->flags[3] & 0x10))
                bias = animation_render_depth(counterpart);
            if (depth < 60 && (sint16)bias < 0)
                bias = 0;
        }
        else if (anim->depth_bias == 1)
            bias = (uint16)reference->depth_bias;
        else
        {
            bias = -10;
            if (master_flags & 0x04000000 && anim->flags[3] & 1)
                bias = -24;
        }
        raise_bias = 0;
        if (same_sector_flags)
        {
            sector = anim->sector;
            if (sector)
            {
                if (camera_sector_flags != (sector->master->flags & 0x20000))
                    raise_bias = 1;
            }
        }
        if (!raise_bias && render_frame.sort_level == 8)
        {
            sector = anim->sector;
            if (sector == level_sector && depth >= 1251)
                raise_bias = 1;
        }
        if (raise_bias)
            bias = (uint32)bias + 24;
        ordering.origin = (sint16)bias;
        if (!extra)
        {
            if (master_flags & 0x10000)
            {
                if (anim->flags[0] & 0x20)
                    frame_update_hierarchy(anim->frame);
            }
            else
                anim->depth_bias = 0;
        }
        if (master_flags & 0x400000)
        {
            EGSDisplayAnimateHMD(anim);
            DoSortHMD(master->res, (sint32)((uint32)view->flags << 16), &ordering, anim);
        }
        else
        {
            anim_flags = render_flags;
            render_model = ((anim_flags & 4) ? master->far_res : master->res);
            if (master_flags & 0x10000 && !counterpart && master->far_res)
            {
                uint32 phase = render_frame.effect_tick & 15;
                sint32 pulse = 4095 - 250 * (phase < 8 ? phase : 15 - phase);
                if (!(view_flags & 0x10))
                    colour(pulse, pulse, pulse);
                render_model = master->far_res;
            }
            if (dimmed)
                colour(300, 300, 300);
            if (infrared_tint)
                style |= 0x20;
            hd_model(view, anim, render_model, (sint8)style);
            if (extra)
                hd_extra(render_flags);
            if (hd_native())
            {
                hd_mesh(view, ordering.table, ordering.origin);
            }
            else
            {
                EGSDisplaySortGMD(render_model, anim->flags[2], &ordering, (sint8)style);
            }
        }
    next_node:
        if (extra)
        {
            for (uint32 channel = 0; channel < 3; ++channel)
            {
                xport_gte_write_control(13 + channel, saved_colour[channel]);
            }
        }
        node = node->next;
    }
    return;
}

static sint32 divide(sint32 numerator, sint32 denominator)
{
    if (!denominator)
        xport_mips_break(7);
    if (denominator == -1 && numerator == -2147483647 - 1)
        xport_mips_break(6);
    return numerator / denominator;
}

void SortHMDs(VIEW *view, LIST_NODE *node, sint32 ot_idx)
{
    struct
    {
        ANIMATION *object;
        uint16 depth;
    } candidates[6];

    ANIMATION *deferred[6];
    uint32 deferred_count;
    uint32 fog_cfg, mode, fade;
    ANIMATION *target;
    ANIMATION_MASTER *target_master;
    ANIMATION *reference;
    uint32 green_filter = 0, highlight = 0, count = 0;
    INFRARED_RING *ring = NULL;
    uint32 *saved_packet = NULL;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 ring_idx, sel, far_limit, slot, initial_flags, deferred_idx;
    sint32 fog_start, fog_end, fade_span, scr_depth, ot_depth, deferred_total;
    FUNCTION_MARKER(0x800D0058, "SCUS_942.40");
    fog_cfg = render_fog.configured_parameters;
    fog_start = (uint16)fog_cfg;
    reference = point_lighting.prepared[0].animation;
    mode = (uint8)view->ordinal;
    if (mode)
        fog_start += fog_start >> 3;
    fade = render_fog.active_parameters;
    fade_span = (sint32)(4096 - (uint32)fog_start) >> ((fog_cfg >> 16) - 1 & 31);
    fog_end = (uint32)fog_start + (uint32)fade_span;
    target = hmd_selection.target;
    /* sf-hmd-native-target-sentinel: absent target has no selected master */
    target_master = target ? target->master : NULL;
    if (!mode)
    {
        if (view_at(3)->flags & 1)
            return;
    }
    initial_flags = view->flags;
    deferred_count = 0;
    render_matrices.light_colors = animation_default_light_colors;
    if (initial_flags & 0x10)
    {
        if (infrared.colour == infrared_filter_colour)
            highlight = 1;
        else
            green_filter = 1;
    }
    if (node && (uint8)view->ordinal)
        node = view_at(0)->scene;
    const LIST_NODE *native_head = node;
    if (infrared.images_pending)
    {
        infrared.images_pending = (uint8)0;
        InitImages();
    }
    if (view->flags & 0x10)
    {
        ring_idx = infrared.next_ring;
        infrared.next_ring = ring_idx + 1;
        if (infrared.next_ring == INFRARED_RING_COUNT)
            infrared.next_ring = 0;
        ring = &infrared.rings[ring_idx];
        ring->count = 0;
        hd_infrared_begin(view, ring_idx);
    }
    while (node)
    {
        anim = node->value;
        sel = 0;
        if (highlight)
            sel = anim->master == target_master;
        if (anim->master->flags & 0x400000 && anim->parts && anim->rot && (!(anim->flags[0] & 8) || sel) && (!(anim->master->flags & 0x02000000) || sel))
        {
            far_limit = (anim->flags[2] & 0x40) ? 20000 : 4500;
            render_set_matrix(&anim->frame->world);
            if (!sel)
                EGSDisplayAnimateHMD(anim);
            scr_depth = EGSDisplayOnScreen((sint32)far_limit, 240);
            if ((sint16)scr_depth >= 1001 && !mode)
                scr_depth = EGSDisplayOnScreen((sint32)far_limit, 205);
            if (anim == reference)
            {
                render_frame.reference_depth = ((sint32)(sint16)scr_depth);
                if (mode || view->flags & 0x10 || view_at(3)->flags & 1)
                    goto clear_candidate_flags;
            }
            if ((sint16)scr_depth)
            {
                slot = count < 6 ? count : 5;
                candidates[slot].object = anim;
                candidates[slot].depth = sel ? 200 : (uint16)scr_depth;
                if (count < 6)
                    ++count;
            }
        }
    clear_candidate_flags:;
        anim->flags[0] = ((uint8)(anim->flags[0] & 0xBF));
        anim->flags[1] = ((uint8)(anim->flags[1] & 0xDF));
        node = node->next;
    }
    for (uint32 idx = 0; idx < count; ++idx)
    {
        GsNativeOT *ot;
        ANIMATION_LIGHTING *lighting;
        const ANIMATION_RESOURCE *render_model, *far_model;
        uint32 is_reference, view_flags;
        uint32 ring_count;
        uint32 *cur, *begin;
        uint16 r, depth;
        sint16 depth_offset;
        sint32 g, b, base_r, fade_percent, tint, fade_r, fade_g;
        sint32 ot_row = render_frame.build_index;
        anim = candidates[idx].object;
        master = anim->master;
        lighting = anim->lighting;
        ot_row = ot_row + 4 * idx + (mode ? 2 : 0);
        ot = render_hmd_ordering(ot_row);
        render_model = master->res;
        depth = candidates[idx].depth;
        sel = highlight && master == target_master;
        view_flags = view->flags;
        is_reference = anim == reference;
        base_r = lighting->color.r;
        if (base_r >= 4096)
            base_r = 4095;
        r = (uint16)base_r;
        g = lighting->color.g;
        if (g >= 4096)
            g = 4095;
        b = lighting->color.b;
        if (b >= 4096)
            b = 4095;
        depth_offset = (sint16)animation_render_depth(anim);
        hmd_submission.tint = 1536;
        if (green_filter)
            colour(0, 3000, 0);
        else if (fade && fog_start < (sint16)depth)
        {
            if (fog_end < (sint16)depth && !mode && !(anim->flags[2] & 0x10))
            {
                goto next_candidate;
            }
            sint32 fade_distance = (uint32)fog_end - (uint32)(sint32)(sint16)depth;
            fade_percent = divide((sint32)(100 * (uint32)fade_distance), fade_span);
            tint = divide((sint32)(1536 * (uint32)fade_distance), fade_span);
            fade_r = divide((sint32)((uint32)(sint32)(sint16)r * (uint32)fade_distance), fade_span);
            fade_g = divide((sint32)((uint32)(sint32)(sint16)g * (uint32)fade_distance), fade_span);
            hmd_submission.tint = tint;
            colour(fade_r, fade_g, divide((sint32)((uint32)(sint32)(sint16)b * (uint32)fade_distance), fade_span));
        }
        else
        {
            if (fade && fog_end < (sint16)depth && !mode && !(anim->flags[2] & 0x10))
            {
                goto next_candidate;
            }
            if (!hd_native() && (sint16)depth >= 512 && master->far_res)
            {
                sint32 lod_distance = 1024 - (sint16)depth;
                if (lod_distance < 0)
                    lod_distance = 0;
                tint = 3 * lod_distance;
                hmd_submission.tint = tint;
                sint32 colour_lift = 1536 - tint;
                if (colour_lift > 0)
                {
                    r = (sint16)r + colour_lift >= 4096 ? 4095 : (uint16)(r + colour_lift);
                    g = (sint16)g + colour_lift >= 4096 ? 4095 : (sint32)((uint32)g + (uint32)colour_lift);
                    b = (sint16)b + colour_lift >= 4096 ? 4095 : (sint32)((uint32)b + (uint32)colour_lift);
                }
            }
            colour(r, g, b);
        }
        GsClearOtNative(0, 0, ot);
        far_model = master->far_res;
        if (far_model && !mode && (sint16)depth >= 1024)
            render_model = far_model;
        if (view_flags & 0x10)
        {
            if (!green_filter && !sel)
                view_flags = view_flags & 0xFFEF | 0x8000;
            else
            {
                saved_packet = GsGetWorkBase();
                if (!ring || !ring->storage || ring->count >= INFRARED_CANDIDATES)
                    abort();
                if (!hd_native())
                {
                    hmd_submission.limit = ring->storage + INFRARED_RING_BYTES / sizeof(uint32);
                    if (ring->count)
                        GsSetWorkBase(ring->end);
                    else
                    {
                        ring->begin = ring->storage;
                        hmd_submission.exhausted = 0;
                        GsSetWorkBase(ring->storage);
                    }
                }
                else if (!ring->count)
                {
                    ring->begin = GsGetWorkBase();
                }
                ring_count = ring->count;
                cur = GsGetWorkBase();
                ring->starts[ring_count] = cur;
                ring->count = ring_count + 1;
                ring->depths[ring_count] = ((sint16)depth) >> 2;
                if (master != target_master)
                {
                    render_model = hmd_selection.infrared_model;
                    if (!render_model)
                        EGSDebugAssert(1, NULL, diagnostic_file_egshmd, 638);
                }
            }
        }
        if ((sint16)depth < 70 && is_reference && !(anim->flags[3] & 0x20))
        {
            if ((sint16)depth < 37)
                goto next_candidate;
            view_flags |= 0x8000;
            anim->flags[1] = ((uint8)(anim->flags[1] | 0x20));
        }
        GsSetFlatLight(1, is_reference ? &render_reference_light : &render_scene_light);
        hmd_submission.infrared = (green_filter || sel) != 0;
        if (sel)
        {
            colour(0, 0, 3072);
            RENDER_OT_TARGET target = {render_view_ordering(ot_idx), 0};
            DoSortHMD(render_model, 0x100000, &target, anim);
        }
        else
        {
            uint32 header_word;
            animation_res_file_read(render_model, 0, &header_word, sizeof(header_word));
            RENDER_OT_TARGET target = {ot, 128};
            DoSortHMD(render_model, (sint32)((view_flags << 16) + ((sint16)depth)), &target, anim);
        }
        hmd_submission.infrared = 0;
        if (green_filter || sel)
        {
            cur = GsGetWorkBase();
            begin = ring->begin;
            ring->end = cur;
            if (!hd_native() && (hmd_submission.exhausted || (uintptr)cur >= (uintptr)begin + 8001))
            {
                memcpy(render_frame.diagnostic, infrared_packet_error, sizeof(infrared_packet_error));
            }
            if (!hd_native())
                GsSetWorkBase(saved_packet);
            if (sel)
                goto next_candidate;
        }
        if (!mode && !is_reference)
        {
            deferred_idx = deferred_count;
            deferred_count = deferred_idx + 1;
            deferred[deferred_idx] = anim;
        }
        ot_depth = (((sint16)depth) >> 2) + depth_offset;
        if (ot_depth <= 0)
            ot_depth = 1;
        ot->point = ot_depth;
        GsSortOtNative(ot, render_view_ordering(ot_idx));
    next_candidate:;
    }
    deferred_total = deferred_count;
    if (deferred_total > 0)
    {
        uint32 pending_idx = 0;
        do
        {
            sint32 used = point_lighting.prepared_count;
            if (used >= 10)
                break;
            point_lighting.prepared[used].animation = NULL;
            anim = deferred[pending_idx];
            point_lighting.prepared_count = (uint32)used + 1;
            ++pending_idx;
            point_lighting.prepared[used].sample_target = anim;
        } while ((sint32)pending_idx < deferred_total);
    }
    const ANIMATION *original[6];
    for (uint32 idx = 0; idx < count; ++idx)
    {
        original[idx] = candidates[idx].object;
    }
    hd_hmds(view, native_head, render_view_ordering(ot_idx), reference, original, count);
    return;
}

static ANIMATION_BINDING player_damage;
static uint8 player_damage_initialized;
static const ANIMATION_BINDING *selected_damage;

void hmd_damage_reset(void)
{
    selected_damage = NULL;
    player_damage = (ANIMATION_BINDING){0};
    player_damage_initialized = 0;
}

FRAME **InitGabeDamage(void)
{
    FUNCTION_MARKER(0x800CBC7C, "SCUS_942.40");
    ANIMATION *anim = view_at(0)->reference;
    selected_damage = NULL;
    player_damage = (ANIMATION_BINDING){.owner = anim, .parts = anim ? anim->parts : NULL};
    player_damage_initialized = 1;
    return player_damage.parts;
}

const ANIMATION_BINDING *egsDisplaySetupDamage(const ANIMATION_RESOURCE *model, const ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CFDB0, "SCUS_942.40");
    selected_damage = NULL;
    if (anim == view_at(0)->reference)
    {
        if (player_damage_initialized && player_damage.owner == anim)
            selected_damage = &player_damage;
    }
    else if (model->bindings)
    {
        ANIMATION_BINDING_CACHE *cache = model->bindings;
        for (sint32 idx = 0; idx < cache->count; ++idx)
        {
            if (cache->entries[idx].owner == anim)
            {
                selected_damage = &cache->entries[idx];
                break;
            }
        }
    }
    return selected_damage;
}

const ANIMATION_BINDING *hmd_damage_selection(void)
{
    if (selected_damage && (selected_damage->damage_count < 0 || selected_damage->damage_count > ANIMATION_DAMAGE_CAPACITY))
        abort();
    return selected_damage;
}

static HMD_NORMAL_REF EGSDisplayFindHMDBoneNormalFacing(const ANIMATION_RESOURCE *model, sint32 part_idx, VEC4 *dir_pos, const ANIMATION *anim)
{
    FUNCTION_MARKER(0x800D2BF0, "SCUS_942.40");
    HMD_NORMAL_REF normal = {0};
    if (part_idx >= 0 && part_idx < 15)
    {
        dir_pos->u[3] = 255;
        GsF_LIGHT light;
        memcpy(&light, dir_pos->u, sizeof(light));
        GsSetFlatLight(2, &light);
        uint32 light_r = xport_gte_read_control(17) & 0xFFFF;
        for (uint32 reg = 13; reg <= 20; ++reg)
        {
            xport_gte_write_control(reg, reg == 17 ? light_r : 0);
        }
        HMD_PART_VIEW part = hmd_part_view(model, part_idx, 1);
        render_set_matrix(&anim->parts[part_idx]->world);
        if (part.header->vertex_count || part.header->vertex_count_hi)
        {
            sint32 count = (sint16)part.header->vertex_count;
            if (count <= 0 || (uint32)count > 3 * part.header->normal_triplets || (uint32)count > 3 * part.header->vertex_triplets)
                abort();
            xport_gte_write_data(6, 0x34FFFFFF);
            xport_gte_write_data(8, 0);
            uint32 max_light = 0, vertex_idx = 0;
            for (sint32 idx = 0; idx < count; ++idx)
            {
                uint32 words[2];
                memcpy(words, &part.normals[idx], sizeof(words));
                xport_gte_write_data(0, words[0]);
                xport_gte_write_data(1, words[1]);
                xport_gte_execute(0xE80413);
                uint32 intensity = xport_gte_read_data(22) & 0xFF;
                xport_gte_read_data(21);
                xport_gte_read_data(20);
                if (max_light < intensity)
                {
                    normal = (HMD_NORMAL_REF){model, part.normal_file_offset + (uint32)idx * sizeof(SVECTOR)};
                    vertex_idx = idx;
                    max_light = intensity;
                }
            }
            if (normal.res)
            {
                dir_pos->u[0] = part.vertices[vertex_idx].vx;
                dir_pos->u[1] = part.vertices[vertex_idx].vy;
                dir_pos->u[2] = part.vertices[vertex_idx].vz;
            }
        }
    }
    GsSetFlatLight(2, &animation_zero_light);
    return normal;
}

static HMD_NORMAL_REF EGSDisplayFindAnimBoneVertexNearAndFacing(const ANIMATION *anim, sint32 part_idx, VEC4 *dir, const VEC3 *point)
{
    FUNCTION_MARKER(0x800D2DD4, "SCUS_942.40");
    HMD_NORMAL_REF normal = {0};
    if (part_idx >= 0 && part_idx < 15)
    {
        dir->u[3] = 255;
        GsF_LIGHT light;
        memcpy(&light, dir->u, sizeof(light));
        GsSetFlatLight(2, &light);
        render_set_matrix(&psx_identity_matrix);
        const ANIMATION_RESOURCE *model = anim->master->res;
        uint32 x = point->u[0], y = point->u[1];
        xport_gte_write_data(1, point->u[2]);
        if (y == 0x80000000)
            xport_mips_overflow_exception(0x800D2E74);
        xport_gte_write_data(0, x & 0xFFFF | (0 - y) << 16);
        xport_gte_execute(0x180001);
        uint32 target_sxy = xport_gte_read_data(14);
        uint32 light_r = xport_gte_read_control(17) & 0xFFFF;
        for (uint32 reg = 13; reg <= 20; ++reg)
        {
            xport_gte_write_control(reg, reg == 17 ? light_r : 0);
        }
        HMD_PART_VIEW part = hmd_part_view(model, part_idx, 1);
        render_set_matrix(&anim->parts[part_idx]->world);
        if (part.header->vertex_count || part.header->vertex_count_hi)
        {
            sint32 count = (sint16)part.header->vertex_count;
            if (count <= 0 || (uint32)count > 3 * part.header->normal_triplets || (uint32)count > 3 * part.header->vertex_triplets)
                abort();
            xport_gte_write_data(6, 0x34FFFFFF);
            xport_gte_write_data(8, 0);
            sint32 min_dist = 32767;
            for (sint32 idx = 0; idx < count; ++idx)
            {
                uint32 words[2];
                memcpy(words, &part.normals[idx], sizeof(words));
                xport_gte_write_data(0, words[0]);
                xport_gte_write_data(1, words[1]);
                xport_gte_execute(0xE80413);
                uint32 intensity = xport_gte_read_data(22) & 0xFF;
                if (intensity)
                {
                    memcpy(words, &part.vertices[idx], sizeof(words));
                    xport_gte_write_data(0, words[0]);
                    xport_gte_write_data(1, words[1]);
                    xport_gte_execute(0x180001);
                    uint32 sxy = xport_gte_read_data(14);
                    sint32 dx = (sint16)sxy - (sint16)target_sxy;
                    sint32 dy = (sint32)sxy >> 16;
                    dy -= (sint32)target_sxy >> 16;
                    if (dx < 0)
                        dx = -dx;
                    if (dy < 0)
                        dy = -dy;
                    sint32 dist = dx + dy;
                    if (dist <= min_dist)
                    {
                        normal = (HMD_NORMAL_REF){model, part.normal_file_offset + (uint32)idx * sizeof(SVECTOR)};
                        min_dist = dist;
                    }
                }
            }
        }
    }
    GsSetFlatLight(2, &animation_zero_light);
    return normal;
}

sint32 EGSDisplayRegisterHMDDamage(ANIMATION *anim, sint32 part_idx, VEC4 *dir_pos, const VEC3 *point, VEC3 *pos_ret, uint8 near_point)
{
    FUNCTION_MARKER(0x800CBCB8, "SCUS_942.40");
    ANIMATION_RESOURCE *model = anim->master->res;
    ANIMATION_BINDING *binding = NULL;
    if (anim == view_at(0)->reference)
    {
        if (!player_damage_initialized || player_damage.parts != anim->parts)
            InitGabeDamage();
        binding = &player_damage;
    }
    SetGeomScreen(300);
    if (!binding && model->bindings)
    {
        ANIMATION_BINDING_CACHE *cache = model->bindings;
        for (sint32 idx = 0; idx < cache->count; ++idx)
        {
            if (cache->entries[idx].parts == anim->parts)
            {
                binding = &cache->entries[idx];
                break;
            }
        }
    }
    if (!binding)
        return 0;
    if (part_idx < 0 || part_idx >= model->part_count || !binding->parts)
        abort();
    const MATRIX *matrix = &binding->parts[part_idx]->world;
    HMD_NORMAL_REF normal = near_point ? EGSDisplayFindAnimBoneVertexNearAndFacing(anim, part_idx, dir_pos, point) : EGSDisplayFindHMDBoneNormalFacing(model, part_idx, dir_pos, anim);
    if (!normal.res)
        return 0;
    sint32 count = binding->damage_count;
    if (!near_point)
    {
        VEC3 t = {
            .v = {(sint32)dir_pos->u[0], (sint32)dir_pos->u[1], (sint32)dir_pos->u[2]}
        };
        EGSGeometry_TransformVector(&t, matrix, &t);
        pos_ret->u[0] = t.v[0] + (uint32)matrix->t[0];
        pos_ret->u[1] = t.v[1] + (uint32)matrix->t[1];
        pos_ret->u[2] = t.v[2] + (uint32)matrix->t[2];
        pos_ret->u[1] = 0 - pos_ret->u[1];
    }
    if (count < 0 || count > ANIMATION_DAMAGE_CAPACITY || normal.res != model)
        abort();
    if (count == ANIMATION_DAMAGE_CAPACITY)
        return 0;
    sint32 idx = 0;
    while (idx < count)
    {
        HMD_NORMAL_REF existing = binding->damage[idx];
        if (existing.res != normal.res)
            abort();
        if (normal.file_offset == existing.file_offset)
            return 0;
        if (normal.file_offset < existing.file_offset)
            break;
        ++idx;
    }
    for (sint32 tail = count; idx < tail; --tail)
    {
        binding->damage[tail] = binding->damage[tail - 1];
    }
    binding->damage[idx] = normal;
    binding->damage_count = count + 1;
    return 1;
}
