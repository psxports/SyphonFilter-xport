#include "game.h"
#include "lighting.h"

static uint32 light_add(uint32 colour, uint32 inc, uint32 channel_mask);

ANIMATION camera_face_animation;
PARTICLE_POINT_SOURCE particle_point_sources[PARTICLE_LIGHT_COUNT];
POINT_SOURCE player_flashlight_source;
VEC4 particle_fire_position;

POINT_LIGHTING point_lighting = {.source_radius = 304, .vertical_radius = 392, .face_radius = 165};

void point_lighting_set_radii(sint32 source_radius, sint32 face_radius)
{
    FUNCTION_MARKER(0x800CD808, "SCUS_942.40.DEP");
    point_lighting.source_radius = source_radius;
    point_lighting.face_radius = face_radius;
}

void point_lighting_set_vertical_radius(sint16 radius)
{
    FUNCTION_MARKER(0x800CD818, "SCUS_942.40.DEP");
    point_lighting.vertical_radius = radius;
}

void EGSDisplayPointSourceInit(POINT_SOURCE *source)
{
    FUNCTION_MARKER(0x800CD608, "SCUS_942.40");
    source->node = NULL;
    source->animation = NULL;
    source->colour = 0;
    source->radius = 0;
}

void EGSDisplayPointSourceParams(POINT_SOURCE *source, uint16 radius, uint32 colour)
{
    FUNCTION_MARKER(0x800CD624, "SCUS_942.40");
    source->radius = radius;
    source->colour = colour;
}

void EGSDisplayPointSourceFrame(POINT_SOURCE *source, FRAME *frame)
{
    FUNCTION_MARKER(0x800CD61C, "SCUS_942.40");
    source->frame = frame;
}

uint32 EGSDisplayPointSourceOn(POINT_SOURCE *source)
{
    FUNCTION_MARKER(0x800CD630, "SCUS_942.40");
    if (source->node || !source->frame)
        return 0;
    source->node = EGSListAdd(&point_lighting.sources, source);
    return 1;
}

uint32 EGSDisplayPointSourceOff(POINT_SOURCE *source)
{
    FUNCTION_MARKER(0x800CD68C, "SCUS_942.40");
    LIST_NODE *node = source->node;
    if (!node)
        return 0;
    EGSListRemove(&point_lighting.sources, node);
    source->node = NULL;
    return 1;
}

sint32 InitPointSources(ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CC214, "SCUS_942.40");
    sint32 count = point_lighting.prepared_count;
    LIST_NODE *node = point_lighting.sources;
    if (count > 0)
    {
        uint8 enabled = point_lighting.player_sampling_enabled;
        POINT_SOURCE *prepared = point_lighting.prepared;
        for (sint32 idx = 0; idx < count; ++idx)
        {
            ANIMATION *target = prepared->sample_target;
            if (target)
            {
                sint32 samples = prepared->sample_count;
                ANIMATION_LIGHTING *lighting = target->lighting;
                if (samples && (idx || enabled))
                {
                    for (uint32 channel = 0; channel < 3; ++channel)
                    {
                        sint32 sum = prepared->sum.v[channel];
                        if (samples == -1 && sum == -2147483647 - 1)
                            xport_mips_break(6);
                        uint32 intensity = (uint32)(sum / samples) << 3;
                        lighting->color.v[channel] = (sint16)(uint16)(intensity + 500);
                    }
                }
            }
            ++prepared;
        }
    }
    point_lighting.prepared[0].animation = anim;
    FRAME *view_frame = view_at(0)->frame;
    point_lighting.prepared_count = 2;
    point_lighting.prepared[0].sample_target = anim;
    point_lighting.prepared[1].animation = &camera_face_animation;
    point_lighting.prepared[1].sample_target = NULL;
    camera_face_animation.sort_mode = 0;
    camera_face_animation.frame = view_frame;
    while (node)
    {
        uint32 prepared_idx = point_lighting.prepared_count;
        uint32 next_count = prepared_idx + 1;
        if ((sint32)next_count >= 10)
            break;
        POINT_SOURCE *source = node->value;
        FRAME *frame = source->frame;
        if (frame)
        {
            POINT_SOURCE *prepared = &point_lighting.prepared[prepared_idx];
            source->position.v[0] = (sint16)(uint16)frame->world.t[0];
            source->position.v[1] = (sint16)(uint16)frame->world.t[1];
            uint32 z = frame->world.t[2];
            point_lighting.prepared_count = next_count;
            source->animation = NULL;
            source->sample_target = NULL;
            source->position.v[2] = (sint16)(uint16)z;
            *prepared = *source;
        }
        node = node->next;
    }
    uint32 published = point_lighting.prepared_count;
    point_lighting.published_count = published;
    return published;
}

void FinalizePointSources(void)
{
    FUNCTION_MARKER(0x800CC47C, "SCUS_942.40");
    sint32 count = point_lighting.prepared_count;
    sint32 idx = 0;
    if (count > 0)
    {
        do
        {
            POINT_SOURCE *prepared = &point_lighting.prepared[idx];
            ANIMATION *sample_target = prepared->sample_target;
            ANIMATION *camera_anim = prepared->animation;
            if (idx == 1 || sample_target)
            {
                ANIMATION *anim = idx == 1 ? camera_anim : sample_target;
                FRAME *frame = anim->frame;
                anim->faces = NULL;
                anim->flags[2] |= 2;
                prepared->frame = anim->frame;
                prepared->colour = 0;
                prepared->position.v[0] = (sint16)(uint16)frame->world.t[0];
                prepared->position.v[1] = (sint16)(uint16)(frame->world.t[1] + (idx ? 128 : 40u));
                uint32 z = frame->world.t[2];
                prepared->sample_count = 0;
                prepared->sum.b = 0;
                prepared->sum.g = 0;
                prepared->sum.r = 0;
                prepared->position.v[2] = (sint16)(uint16)z;
                uint32 radius = point_lighting.source_radius;
                if (idx == 1)
                    prepared->radius = (uint16)(radius + 64);
                else
                {
                    prepared->radius = (uint16)radius;
                    if (idx)
                        prepared->radius = (uint16)(radius - 140);
                }
                if (sample_target && sample_target->flags[2] & 0x10)
                {
                    prepared->colour = sample_target->master->bounds[1].pad;
                    if (idx)
                    {
                        FRAME *root;
                        root = sample_target->parts[0];
                        (void)root->world.m[1][2];
                        sint32 forward_z = sample_target->parts[0]->world.m[2][2];
                        prepared->position.v[0] = (sint16)(uint16)(((uint16)prepared->position.v[0]) - (uint32)(sample_target->parts[0]->world.m[0][2] >> 5));
                        prepared->position.v[2] = (sint16)(uint16)(((uint16)prepared->position.v[2]) - (uint32)(forward_z >> 5));
                    }
                }
            }
            count = point_lighting.prepared_count;
            ++idx;
        } while (idx < count);
    }
    uint32 final_count = point_lighting.prepared_count;
    point_lighting.prepared[final_count].frame = NULL;
    EGSFastInitFaceList();
}

static uint32 point_source_add_checked(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < -2147483648LL || sum > 2147483647LL)
        xport_mips_overflow_exception(site);
    return sum;
}

static void point_source_sample_vertex(const POINT_SOURCE_SELECTION *selection, EMD_PROJECTED_VERTEX *vertex, uint32 light_idx, uint32 vertex_offset, uint32 mode, uint32 channel_mask, EMD_VERTEX_CURSOR *cursor, sint16 coords[4])
{
    POINT_SOURCE *source;
    uint32 samples, increment, packed_tint, projected_rgb, source_rgb, b, g, r;
    uint32 vertices_end, edit_colour;
    FUNCTION_MARKER(0x800D3D50, "SCUS_942.40");
    vertex->depth_flags |= 0x40000000 >> (light_idx & 31);
    source = selection->source;
    samples = source->sample_count;
    if (source->sample_target)
    {
        source->sample_count = point_source_add_checked(samples, 1, 0x800D3D84);
        projected_rgb = vertex->colour;
        source->sum.r = point_source_add_checked(source->sum.r, projected_rgb & 0xFF, 0x800D3D98);
        source->sum.g = point_source_add_checked(source->sum.g, projected_rgb >> 8 & 0xFF, 0x800D3DAC);
        source->sum.b = point_source_add_checked(source->sum.b, projected_rgb >> 16 & 0xFF, 0x800D3DC0);
    }
    increment = source->colour;
    if (!increment)
        return;
    vertex->colour = light_add(vertex->colour, increment, channel_mask);
    if ((sint32)increment < 0)
    {
        if (mode == 0x80000000)
            xport_mips_overflow_exception(0x800D3E18);
        edit_colour = mode != 1;
        if (!edit_colour)
        {
            vertices_end = (uint32)cursor->geometry->header.vertex_count << 3;
            vertices_end += cursor->geometry->vertices_offset;
            cursor->offset = vertices_end;
            edit_colour = vertex_offset < cursor->offset;
        }
        if (edit_colour)
        {
            SVECTOR *source_vertex = (SVECTOR *)animation_res_file_span(cursor->geometry->res, vertex_offset, sizeof(*source_vertex), 2).data;
            source_rgb = (uint16)source_vertex->pad;
            b = source_rgb >> 7 & 0xF8;
            if (b >= 7)
                b = 7;
            packed_tint = ((b + 4) >> 3) << 10;
            g = source_rgb >> 2 & 0xF8;
            if (g >= 13)
                g = 13;
            packed_tint |= ((g + 4) >> 3) << 5;
            r = source_rgb << 3 & 0xF8;
            if (r >= 18)
                r = 18;
            source_vertex->pad = (sint16)(uint16)(packed_tint | (r + 4) >> 3 | 0x8000);
        }
    }
    coords[0] = selection->coords.v[0];
    coords[1] = selection->coords.v[1];
    coords[2] = selection->coords.v[2];
    coords[3] = selection->coords.v[3];
}

void point_source_sample_vertices(sint32 light_count, sint32 vertical_radius, uint32 packed_xy0, uint32 packed_xy1, uint32 packed_xy2, EMD_PROJECTED_VERTEX *projected, uint32 mode, uint32 channel_mask, EMD_VERTEX_CURSOR *cursor)
{
    const POINT_SOURCE_SELECTION *selection = point_lighting.selected;
    uint32 light_idx = 0, vertex_idx;
    uint32 packed_xy[3] = {packed_xy0, packed_xy1, packed_xy2};
    const uint32 group_offset = cursor->offset;
    const uint32 vertices_end = cursor->geometry->vertices_offset + (uint32)cursor->geometry->header.vertex_count * sizeof(SVECTOR);
    sint16 coords[4];
    sint32 dx, dz, dy;
    sint64 vertical_gap;
    FUNCTION_MARKER(0x800D3EF4, "SCUS_942.40");
    do
    {
        coords[0] = selection->coords.v[0];
        coords[1] = selection->coords.v[1];
        coords[2] = selection->coords.v[2];
        coords[3] = selection->coords.v[3];
        for (vertex_idx = 0; vertex_idx < 3; ++vertex_idx)
        {
            if (group_offset + vertex_idx * sizeof(SVECTOR) >= vertices_end)
                continue;
            dx = (sint16)packed_xy[vertex_idx] - coords[0];
            if (dx < 0)
                dx = -dx;
            if (dx > coords[3])
                continue;
            sint16 source_z;
            animation_res_file_read(cursor->geometry->res, group_offset + 8 * vertex_idx + 4, &source_z, sizeof(source_z));
            dz = source_z - coords[2];
            if (dz < 0)
                dz = -dz;
            if (dz > coords[3])
                continue;
            dy = ((sint32)packed_xy[vertex_idx] >> 16) - coords[1];
            if (dy < 0)
                dy = -dy;
            vertical_gap = (sint64)dy - vertical_radius;
            if (vertical_gap < -2147483648LL || vertical_gap > 2147483647LL)
                xport_mips_overflow_exception(0x800D3F68 + 128 * vertex_idx);
            if (vertical_gap > 0)
                continue;
            point_source_sample_vertex(selection, &projected[vertex_idx], light_idx, cursor->offset + 8 * vertex_idx, mode, channel_mask, cursor, coords);
        }
        if (light_idx == 0x7FFFFFFF)
            xport_mips_overflow_exception(0x800D4090);
        ++light_idx;
        ++selection;
    } while (light_idx != (uint32)light_count);
}

static sint32 difference(uint32 left, uint32 right, uint32 site)
{
    sint64 diff = (sint64)(sint32)left - (sint32)right;
    if (diff < -2147483648LL || diff > 2147483647LL)
        xport_mips_overflow_exception(site);
    return diff;
}

static uint8 light_increment(uint32 colour, uint32 packed_xy, sint32 depth, uint32 falloff_shifts, sint32 intensity, sint32 threshold, uint32 light_mask, uint32 *result)
{
    uint32 xy_shift, depth_term, increment;
    sint32 dx, dy, brightness;
    if ((sint32)colour < 0)
        return 0;
    if (depth >= 256)
    {
        dx = (sint32)packed_xy >> (falloff_shifts & 31);
        if (!falloff_shifts)
        {
            increment = packed_xy;
            goto apply_light;
        }
        if (dx <= 0)
        {
            if (dx == -2147483647 - 1)
                xport_mips_overflow_exception(0x800D3BB0);
            dx = -dx;
        }
        dy = ((sint32)(packed_xy << 16) >> (falloff_shifts & 31)) >> 1;
        depth_term = depth;
    }
    else
    {
        if (!depth)
            return 0;
        xy_shift = (falloff_shifts & 0xFF) + 1;
        if (depth < 128)
            ++xy_shift;
        depth_term = xy_shift;
        dx = (sint32)packed_xy >> (xy_shift & 31);
        if (dx <= 0)
        {
            if (dx == -2147483647 - 1)
                xport_mips_overflow_exception(0x800D3C44);
            dx = -dx;
        }
        dy = ((sint32)(packed_xy << 16) >> (xy_shift & 31)) >> 1;
    }
    if (dy <= 0)
        dy = -dy;
    brightness = difference(intensity, dy, 0x800D3BCC);
    brightness = difference(brightness, depth_term >> (falloff_shifts >> 16 & 31), 0x800D3BD8);
    brightness = difference(brightness, dx, 0x800D3BDC);
    if (brightness < 0 || brightness < threshold)
        return 0;
    increment = (uint32)brightness << 1;
    if ((sint32)increment >= 255)
        increment = 255;
apply_light:
    increment |= increment << 8;
    increment |= increment << 8;
    *result = increment & light_mask;
    return 1;
}

uint32 point_shade(uint32 colour, uint32 packed_xy, sint32 depth, uint32 falloff_shifts, sint32 intensity, sint32 threshold, uint32 light_mask, uint32 channel_mask)
{
    FUNCTION_MARKER(0x800D3B8C, "SCUS_942.40");
    uint32 increment;
    if (!light_increment(colour, packed_xy, depth, falloff_shifts, intensity, threshold, light_mask, &increment))
    {
        return colour;
    }
    return light_add(colour, increment, channel_mask);
}

uint32 light_shade(uint32 colour, uint32 packed_xy, sint32 depth, uint32 falloff_shifts, sint32 intensity, sint32 threshold, uint32 light_mask, uint32 channel_mask)
{
    uint32 increment;
    if (!light_increment(colour, packed_xy, depth, falloff_shifts, intensity, threshold, light_mask, &increment))
    {
        return colour;
    }
    return light_sum(colour, increment, channel_mask);
}

uint32 light_sum(uint32 colour, uint32 inc, uint32 channel_mask)
{
    uint32 rgb, overflow;
    sint64 sum;
    const uint32 high = colour & 0xFF000000;
    sum = (sint64)(sint32)(colour & channel_mask) + (sint32)(inc & channel_mask);
    if (sum < -2147483648LL || sum > 2147483647LL)
        xport_mips_overflow_exception(0x800D3CD8);
    rgb = sum;
    overflow = rgb & 0x01010100;
    if (overflow & 0x100)
        rgb = rgb & ~0x1FF | 0xFF;
    if (overflow & 0x10000)
        rgb = rgb & ~0x1FF00 | 0xFF00;
    if (overflow & 0x1000000)
        rgb = rgb & ~0x1FF0000 | 0xFF0000;
    return rgb | high;
}

static uint32 light_add(uint32 colour, uint32 inc, uint32 channel_mask)
{
    FUNCTION_MARKER(0x800D3CB4, "SCUS_942.40");
    xport_gte_write_data(25, colour & 0xFF000000);
    uint32 result = light_sum(colour, inc, channel_mask);
    return result | xport_gte_read_data(25);
}

typedef struct
{
    sint16 x, y, z;
    uint16 colour;
} EMD_COLOUR_VERTEX_FILE;

static void terrain_light_failure(const char *reason)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: native terrain lighting: %s\n", reason));
    abort();
}

static uint32 terrain_light_add(uint32 lhs, uint32 rhs, uint32 site)
{
    uint32 result = lhs + rhs;
    if (~(lhs ^ rhs) & (lhs ^ result) & 0x80000000)
        xport_mips_overflow_exception(site);
    return result;
}

static uint32 terrain_light_subtract(uint32 lhs, uint32 rhs, uint32 site)
{
    uint32 result = lhs - rhs;
    if ((lhs ^ rhs) & (lhs ^ result) & 0x80000000)
        xport_mips_overflow_exception(site);
    return result;
}

void terrain_light_table_decode(ANIMATION_RESOURCE *resource, TERRAIN_LIGHT_TABLE *table)
{
    GAME_FILE_BUFFER prefix = animation_res_file_span(resource, 0, 132, 4);
    uint32 offset = ((const uint32 *)prefix.data)[32];
    memset(table, 0, sizeof(*table));
    resource->lights = NULL;
    if (!offset)
        return;
    table->res = resource;
    table->file_offset = offset;
    animation_res_file_read(resource, offset, table->entries, sizeof(table->entries));
    resource->lights = table;
}

TERRAIN_LIGHT_TABLE *EGSDisplayGetSectorLightArray(const ANIMATION_RESOURCE *resource)
{
    FUNCTION_MARKER(0x800C6A94, "SCUS_942.40");
    return resource ? resource->lights : NULL;
}

sint32 EGSDisplayFindSectorWithLight(const ANIMATION *anim, sint32 identity)
{
    FUNCTION_MARKER(0x800C8328, "SCUS_942.40");
    ANIMATION_RESOURCE *resource = anim->master->res;
    if (!resource)
        return 25;
    TERRAIN_LIGHT_TABLE *table = EGSDisplayGetSectorLightArray(resource);
    if (!table)
        return 9;
    for (uint32 entry_idx = 0; entry_idx < 16; ++entry_idx)
    {
        uint16 entry = table->entries[entry_idx].tag;
        if ((entry & 0x7FFF) == identity)
            return 0;
        if (entry == 0xFFFF)
            return 9;
    }
    return 9;
}

static uint32 terrain_light_vertex_offset(const ANIMATION_RESOURCE *resource, uint32 sector_idx)
{
    if (sector_idx >= resource->sector_count)
        terrain_light_failure("geometry selector exceeds resource directory");
    const ANIMATION_RESOURCE_SECTOR *geometry = &resource->sectors[sector_idx];
    EMD_GEOMETRY_FILE header;
    animation_res_file_read(resource, geometry->file_offset, &header, sizeof(header));
    sint64 offset = (sint64)geometry->file_offset + header.vertex_offset;
    if (offset < 0 || offset > 0xFFFFFFFF)
        terrain_light_failure("palette offset exceeds file domain");
    return (uint32)offset;
}

static uint16 *terrain_light_colour(ANIMATION_RESOURCE *resource, uint32 vertex_offset, uint8 vertices_valid, uint32 command)
{
    if (!vertices_valid)
        terrain_light_failure("colour command precedes geometry selection");
    uint64 offset = (uint64)vertex_offset + ((command >> 24) << 3) + 6;
    if (offset > 0xFFFFFFFF)
        terrain_light_failure("colour offset exceeds file domain");
    return (uint16 *)animation_res_file_span(resource, (uint32)offset, 2, 2).data;
}

uint32 EGSDisplaySectorLight(ANIMATION_RESOURCE *resource, sint32 identity, uint32 add)
{
    FUNCTION_MARKER(0x800C6AC0, "SCUS_942.40");
    if (identity <= 0 || !resource)
        return 1;
    TERRAIN_LIGHT_TABLE *table = resource->lights;
    if (!table)
        terrain_light_failure("missing required light table");
    uint32 vertex_offset = 0;
    uint8 vertices_valid = 0;
    for (uint32 entry_idx = 0; entry_idx < 16; ++entry_idx)
    {
        if (terrain_light_subtract(((uint32)(sint32)(sint16)table->entries[entry_idx].tag), identity, 0x800C6B28))
            continue;
        uint32 cursor = table->file_offset + table->entries[entry_idx].script_offset;
        for (;; cursor += 4)
        {
            uint32 command;
            animation_res_file_read(resource, cursor, &command, sizeof(command));
            if ((sint32)command < 0)
            {
                if ((command & 255) == 255)
                    return 0;
                vertex_offset = terrain_light_vertex_offset(resource, command & 255);
                vertices_valid = 1;
                continue;
            }
            uint16 *target = terrain_light_colour(resource, vertex_offset, vertices_valid, command);
            uint16 colour = *target;
            sint32 b = colour >> 10 & 31;
            sint32 g = colour >> 5 & 31;
            sint32 r = colour & 31;
            sint32 db = command >> 19 & 31;
            sint32 dg = command >> 11 & 31;
            sint32 dr = command >> 3 & 31;
            if (add)
            {
                b += db;
                if (b >= 32)
                    b = 31;
                g += dg;
                if (g >= 32)
                    g = 31;
                r += dr;
                if (r >= 32)
                    r = 31;
            }
            else
            {
                b -= db;
                if (b < 0)
                    b = 0;
                g -= dg;
                if (g < 0)
                    g = 0;
                r -= dr;
                if (r < 0)
                    r = 0;
            }
            *target = (uint16)(b << 10 | g << 5 | r);
        }
    }
    return 1;
}

static TERRAIN_LIGHT_SCRIPT *terrain_light_script(TERRAIN_LIGHT_TABLE *table, uint32 entry)
{
    uint32 offset = table->file_offset + table->entries[entry].script_offset;
    for (uint32 idx = 0; idx < table->script_count; ++idx)
    {
        if (table->scripts[idx].file_offset == offset)
            return &table->scripts[idx];
    }
    if (table->script_count == 16)
        terrain_light_failure("script capacity exceeded");
    uint32 header[4];
    animation_res_file_read(table->res, offset, header, sizeof(header));
    if (header[2])
        terrain_light_failure("file contains a preinitialized runtime cursor");
    TERRAIN_LIGHT_SCRIPT *script = &table->scripts[table->script_count++];
    *script = (TERRAIN_LIGHT_SCRIPT){.file_offset = offset, .count = header[1], .direction = (sint32)header[3]};
    return script;
}

static void terrain_light_animated_colour(uint16 *target, uint32 command, sint32 dir, uint32 *sum, uint32 sum_site)
{
    uint32 colour = *target;
    uint32 step = (sint32)(sint8)(command >> 16);
    uint32 channel = colour >> 7 & 248;
    channel = dir < 0 ? channel - step : channel + step;
    if (channel & 256)
        return;
    uint32 packed = ((channel + 4) >> 3) << 10;
    step = (sint32)(sint8)(command >> 8);
    channel = colour >> 2 & 248;
    channel = dir < 0 ? channel - step : channel + step;
    *sum = terrain_light_add(*sum, channel, sum_site);
    if (channel & 256)
        return;
    packed |= ((channel + 4) >> 3) << 5;
    step = (sint32)(sint8)command;
    channel = colour << 3 & 248;
    channel = dir < 0 ? channel - step : channel + step;
    if (!(channel & 256))
        *target = (uint16)(packed | (channel + 4) >> 3);
}

static uint8 terrain_light_animate(TERRAIN_LIGHT_TABLE *table, uint32 entry, uint8 cancel, uint32 *vertex_offset, uint8 *vertices_valid, uint32 *accumulator)
{
    ANIMATION_RESOURCE *resource = table->res;
    for (;;)
    {
        TERRAIN_LIGHT_SCRIPT *script = terrain_light_script(table, entry);
        uint32 cursor = script->cursor;
        uint32 command;
        if (!script->cursor_valid)
        {
            cursor = script->file_offset + 16;
            do
            {
                animation_res_file_read(resource, cursor, &command, sizeof(command));
                cursor += 4;
            } while (command != 0xFF00C001);
            cursor -= 4;
            script->cursor = cursor;
            script->cursor_valid = 1;
        }
        sint32 direction = script->direction;
        animation_res_file_read(resource, cursor, &command, sizeof(command));
        script->count = command & 255;
        cursor += 4;
        for (;;)
        {
            animation_res_file_read(resource, cursor, &command, sizeof(command));
            if ((sint32)command >= 0)
            {
                uint16 *colour = terrain_light_colour(resource, *vertex_offset, *vertices_valid, command);
                terrain_light_animated_colour(colour, command, direction, accumulator, cancel ? 0x800C6924 : 0x800C6654);
                cursor += 4;
                continue;
            }
            if (command & 0xFF00)
            {
                if (command & 0xA800)
                    break;
                xport_mips_break(0x80);
            }
            uint32 selector = command & 255;
            if (selector == 255)
                return 0;
            *vertex_offset = terrain_light_vertex_offset(resource, selector);
            *vertices_valid = 1;
            cursor += 4;
        }
        uint32 count = terrain_light_add(script->count, 0 - 1u, cancel ? 0x800C69A4 : 0x800C66D4);
        if (command & 0x800 && script->direction >= 0)
        {
            script->direction = 0u - script->direction;
            ++count;
        }
        if (script->direction <= 0)
        {
            if (cancel && (sint32)count < 0)
                return 1;
            uint32 marker;
            if (!cancel && !count)
            {
                script->direction = 0xC001;
                marker = 0xFF00C001;
            }
            else
                marker = count | 0xFF00C000;
            cursor -= 4;
            uint32 delta;
            do
            {
                animation_res_file_read(resource, cursor, &command, sizeof(command));
                delta = terrain_light_subtract(command & 0xFFFFDFFF, marker, cancel ? 0x800C6A00 : 0x800C6730);
                cursor -= 4;
            } while (delta);
            cursor += 4;
        }
        script->cursor = cursor;
        if (!cancel)
            return 0;
    }
}

void EGSDisplayRunAnimatedLights(ANIMATION_RESOURCE *resource, sint32 accumulator)
{
    FUNCTION_MARKER(0x800C6510, "SCUS_942.40");
    TERRAIN_LIGHT_TABLE *table = resource->lights;
    if (!table)
        return;
    uint32 vertex_offset = 0, sum = accumulator;
    uint8 vertices_valid = 0;
    for (uint32 entry = 0; entry < 16; ++entry)
    {
        uint16 tag = table->entries[entry].tag;
        if (tag == 0xFFF)
            continue;
        if (tag == 0xFFFF)
            return;
        if (tag & 0x8000)
            terrain_light_animate(table, entry, 0, &vertex_offset, &vertices_valid, &sum);
    }
}

void EGSDisplayKillAnimatedLight(ANIMATION_RESOURCE *resource, sint32 identity, sint32 colour_sum)
{
    FUNCTION_MARKER(0x800C67CC, "SCUS_942.40");
    TERRAIN_LIGHT_TABLE *table = resource->lights;
    if (!table)
        return;
    uint32 vertex_offset = 0, sum = colour_sum;
    uint8 vertices_valid = 0;
    for (uint32 entry = 0; entry < 16; ++entry)
    {
        uint16 tag = table->entries[entry].tag;
        if (tag == 0xFFFF)
            return;
        if ((tag & 0xFFF) != identity || !(tag & 0x8000))
            continue;
        table->entries[entry].tag = 0xFFF;
        if (terrain_light_animate(table, entry, 1, &vertex_offset, &vertices_valid, &sum))
            return;
    }
}

ANIMATION *EGSDisplayGetPointSector(const VEC3 *pos)
{
    FUNCTION_MARKER(0x800CCCD4, "SCUS_942.40");
    LIST_NODE *node = view_at(0)->scene;
    while (node)
    {
        ANIMATION *anim = node->value;
        ANIMATION_MASTER *region = anim->master;
        if (region->flags & 0x01000000)
        {
            if (region->res->sector_id != -1 && region->res->sector_id != 240)
            {
                if (region->bounds[0].vx < (sint32)pos->u[0] && (sint32)pos->u[0] < region->bounds[1].vx)
                {
                    if (region->bounds[0].vz < (sint32)pos->u[2] && (sint32)pos->u[2] < region->bounds[1].vz)
                        return anim;
                }
            }
        }
        node = node->next;
    }
    return NULL;
}

static ANIMATION *EGSDisplayGetHMDSector(const ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CF98C, "SCUS_942.40");
    VEC3 pos;
    FRAME *frame = anim->frame;
    pos.u[0] = frame->world.t[0];
    frame = anim->frame;
    uint32 y = frame->world.t[1];
    frame = anim->frame;
    pos.u[1] = 0 - y;
    pos.u[2] = frame->world.t[2];
    return EGSDisplayGetPointSector(&pos);
}

sint32 EGSDisplayHMDInActiveSector(const ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CF9E8, "SCUS_942.40");
    ANIMATION *region = EGSDisplayGetHMDSector(anim);
    if (!region)
        return 0;
    return region->scene_node != NULL;
}

sint32 EGSDisplayGetAnimSector(const ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CFA20, "SCUS_942.40");
    ANIMATION *region = EGSDisplayGetHMDSector(anim);
    if (!region || !region->scene_node)
        return -1;
    return region->master->res->sector_id;
}

static sint32 EGSDisplayPointColor(const ANIMATION_RESOURCE *resource, TERRAIN_LIGHT_SAMPLE *sample)
{
    FUNCTION_MARKER(0x800D298C, "SCUS_942.40");
    LIGHT_SUM sum = {0};
    sint32 x = sample->coordinates.v[0];
    sint32 z = sample->coordinates.v[2];
    for (uint32 sector_idx = 0; sector_idx < resource->sector_count; ++sector_idx)
    {
        const ANIMATION_RESOURCE_SECTOR *geometry = &resource->sectors[sector_idx];
        EMD_GEOMETRY_FILE header;
        animation_res_file_read(resource, geometry->file_offset, &header, sizeof(header));
        sint32 groups = (header.vertex_count + 2) / 3;
        sint64 offset = (sint64)geometry->file_offset + header.vertex_offset;
        if (offset < 0 || offset > 0xFFFFFFFF)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: EMD colour vertex offset exceeds file domain\n"));
            abort();
        }
        uint32 cursor = (uint32)offset;
        do
        {
            EMD_COLOUR_VERTEX_FILE vertices[3];
            animation_res_file_read(resource, cursor, vertices, sizeof(vertices));
            for (uint32 v = 0; v < 3; ++v)
            {
                const EMD_COLOUR_VERTEX_FILE *point = &vertices[v];
                sint32 dx = point->x - x;
                sint32 dz = point->z - z;
                if (dx < 0)
                    dx = -dx;
                if (dx <= 350)
                {
                    if (dz < 0)
                        dz = -dz;
                    if (dz <= 350)
                    {
                        uint32 colour = point->colour;
                        ++sum.count;
                        sum.red += colour << 3 & 0xF8;
                        sum.green += colour >> 2 & 0xF8;
                        sum.blue += colour >> 7 & 0xF8;
                    }
                }
            }
            if (groups == -2147483647 - 1)
                xport_mips_overflow_exception(0x800D2B58);
            --groups;
            cursor += 24;
        } while (groups);
    }
    LIGHT_SUM prev;
    prev.count = sample->sum.count;
    for (uint32 channel = 0; channel < 3; ++channel)
    {
        prev.rgb[channel] = sample->sum.rgb[channel];
    }
    sample->sum.count = prev.count + sum.count;
    for (uint32 channel = 0; channel < 3; ++channel)
    {
        sample->sum.rgb[channel] = prev.rgb[channel] + sum.rgb[channel];
    }
    return 0;
}

sint32 EGSDisplayCalculateHMDTerrainLighting(LIST_NODE *head, const ANIMATION *anim, RGB16 *out)
{
    FUNCTION_MARKER(0x800CF77C, "SCUS_942.40");
    TERRAIN_LIGHT_SAMPLE sample = {.sum = {0}};
    VEC3 pos;
    FRAME *frame = anim->frame;
    sample.coordinates.v[0] = (sint16)frame->world.t[0];
    sample.coordinates.v[1] = (sint16)frame->world.t[1];
    sample.coordinates.v[2] = (sint16)frame->world.t[2];
    frame = anim->frame;
    frame_get_position(&frame->world, NULL, &pos);
    LIST_NODE *node = head;
    while (node)
    {
        ANIMATION *candidate = node->value;
        ANIMATION_MASTER *bounds = candidate->master;
        if (bounds->flags & 0x01000000 && bounds->bounds[0].vx < pos.v[0] && pos.v[0] < bounds->bounds[1].vx && bounds->bounds[0].vz < pos.v[2] && pos.v[2] < bounds->bounds[1].vz)
        {
            EGSDisplayPointColor(bounds->res, &sample);
        }
        node = node->next;
    }
    sint32 count = sample.sum.count;
    if (!count)
    {
        out->u[2] = 450;
        out->u[1] = 450;
        out->u[0] = 450;
        return 0;
    }
    for (uint32 channel = 0; channel < 3; ++channel)
    {
        sint32 sum = sample.sum.rgb[channel];
        if (count == -1 && sum == -2147483647 - 1)
            xport_mips_break(6);
        uint32 avg = sum / count;
        out->u[channel] = (uint16)(avg << 4);
    }
    return 0;
}

#include "timer.h"
#include "pickup.h"

static FLASHLIGHT_CHANGE_CALLBACK on_change;

void EGSDebugAssertCallback(FLASHLIGHT_CHANGE_CALLBACK callback)
{
    FUNCTION_MARKER(0x80024278, "SCUS_942.40");
    on_change = callback;
}

void player_set_flashlight_enabled(uint8 enabled)
{
    ANIMATION *anim;
    FLASHLIGHT_CHANGE_CALLBACK callback;
    FUNCTION_MARKER(0x80024190, "SCUS_942.40");
    if (enabled)
    {
        flashlight_on(&player_flashlight);
        EGSDisplayPointSourceOn(&player_flashlight_source);
        EGSAnimGunFlash(player_actor->animation, 666);
    }
    else
    {
        flashlight_off(&player_flashlight);
        EGSDisplayPointSourceOff(&player_flashlight_source);
        anim = player_actor->animation;
        anim->flags[2] = (uint8)(anim->flags[2] & 0xEF);
        EndFlash(player_actor->animation);
    }
    UseMsgUpdate4FlashlightChange();
    callback = on_change;
    if (callback)
        callback(enabled);
}

DISPLAY_FLASH display_flash = {.intensity = 110};

LIST_NODE *flashlights;
FLASHLIGHT player_flashlight, fog_flashlight;
FLASHLIGHT chopper_flashlight, subway_flashlight, subway3_flashlight;

sint32 flashlight_init(FLASHLIGHT *light)
{
    FUNCTION_MARKER(0x800CD6D8, "SCUS_942.40");
    light->intensity = 80;
    light->falloff = 14;
    light->node = NULL;
    light->matrix = NULL;
    light->flags = 0;
    light->depth_shift = 6;
    light->threshold = 0;
    light->mask = 0xFFFFFF;
    return 6;
}

void flashlight_set_matrix(FLASHLIGHT *light, const MATRIX *matrix, uint8 enabled)
{
    FUNCTION_MARKER(0x800CD710, "SCUS_942.40");
    light->flags = enabled != 0;
    light->matrix = matrix;
}

void flashlight_set_params(FLASHLIGHT *light, uint32 intensity, uint32 falloff, uint32 depth_shift)
{
    FUNCTION_MARKER(0x800CD724, "SCUS_942.40");
    light->intensity = intensity;
    light->falloff = falloff;
    light->depth_shift = depth_shift;
}

uint32 flashlight_on(FLASHLIGHT *light)
{
    FUNCTION_MARKER(0x800CD734, "SCUS_942.40");
    if (light->node || !light->matrix)
        return 0;
    light->node = EGSListAdd(&flashlights, light);
    return 1;
}

uint32 flashlight_off(FLASHLIGHT *light)
{
    FUNCTION_MARKER(0x800CD790, "SCUS_942.40");
    LIST_NODE *node = light->node;
    if (!node)
        return 0;
    EGSListRemove(&flashlights, node);
    light->node = NULL;
    return 1;
}

uint32 EGSDisplaySetFlashTime(uint32 duration)
{
    FUNCTION_MARKER(0x800CC790, "SCUS_942.40");
    display_flash.remaining = duration;
    display_flash.intensity = 120;
    return 120;
}

static uint32 fog_off(void)
{
    FUNCTION_MARKER(0x800C9714, "SCUS_942.40");
    return flashlight_off(&fog_flashlight);
}

const TIMER_CALLBACK scus_942_40_PlayerFailMission_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = fog_off};
