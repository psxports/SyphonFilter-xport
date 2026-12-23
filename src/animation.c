#include "game.h"

#include "animation.h"

#include <stddef.h>

#include "level.h"
#include "graphics.h"
#include "geometry.h"

#include "render.h"
#include "hmd.h"
#include "lighting.h"
#include "hd.h"

#include "hmd.h"
#include "render.h"

static sint32 animation_master_init_bounds(ANIMATION_MASTER *master, ANIMATION_RESOURCE *res);
static sint32 animation_masters_init(void);
static uint32 animation_get_collision_bounds(const ANIMATION *anim, VEC4 bounds[2]);
static ANIMATION_STEP_RESULT EGSDisplayHAnimate(ANIMATION *anim, ANIMATION_TRACK *track, uint8 publish);
static ANIMATION_MASTER *EGSAnimHMDLink(ANIMATION *anim, ANIMATION_RESOURCE *res, const ANIMATION_CLIPS *clips, sint32 cache_count);
static ANIMATION_REGISTER_RESULT EGSDisplayRegisterHMD(ANIMATION_RESOURCE *resource);
static sint32 movable(sint32 id);

const uint32 animation_default_light_colors[ANIMATION_LIGHT_COLOR_WORDS] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

const uint32 animation_gunflash_colors[ANIMATION_LIGHT_COLOR_WORDS] = {0x00000F00, 0x0C800000, 0x00000B40, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000500, 0x04600000, 0x000003C0, 0x00000000, 0x00000000, 0x00000000, 0x00000640, 0x05A00000, 0x00000500, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000F00, 0x0C800000, 0x00000B40, 0x00000DC0, 0x0BE00000, 0x00000AA0, 0x00000000, 0x00000000, 0x00000000, 0x00000A00, 0x08C00000, 0x00000780, 0x00000000, 0x00000000, 0x00000000, 0x00000A00, 0x08C00000, 0x00000780, 0x00000640, 0x05A00000, 0x00000500};

const GsF_LIGHT animation_zero_light = {0, 0, 0, 0, 0, 0, 0};

enum
{
    ANIMATION_MASTER_CAPACITY = 200
};

typedef struct
{
    ANIMATION_RESOURCE *res;
    uint8 unique;
} ANIMATION_MASTER_KEY;

/* storage is owned by the game arena; camera reset invalidates the append cursor */
static ANIMATION_MASTER_KEY *master_keys;
static ANIMATION_MASTER **masters;
static sint16 master_count = -1;

void animation_masters_reset(void)
{
    master_count = -1;
    hmd_selection.target = NULL;
}

static const VECTOR default_actor_bounds[2] = {
    {-48, -100, -32, 0},
    {48,  100,  128, 0},
};

static uint32 animation_on_scr(const ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CD588, "SCUS_942.40");
    SetGeomScreen(view_at(0)->projection);
    XASSERT(anim->frame != NULL);
    render_set_matrix(&anim->frame->world);
    return EGSDisplayOnScreen(8192, 240);
}

static ANIMATION_MASTER *animation_find_master(ANIMATION_RESOURCE *res, ANIMATION *anim, uint32 flags, uint8 unique)
{
    FUNCTION_MARKER(0x800D8B9C, "SCUS_942.40");
    sint32 slot = -1;
    if (master_count == -1)
        animation_masters_init();
    if (!unique)
    {
        for (sint32 idx = 0; idx < ANIMATION_MASTER_CAPACITY; ++idx)
        {
            if (!master_keys[idx].res && !master_keys[idx].unique)
                break;
            if (!master_keys[idx].unique && master_keys[idx].res == res)
            {
                slot = idx;
                break;
            }
        }
    }
    if (slot == -1)
    {
        slot = master_count;
        if (slot < 0 || slot >= ANIMATION_MASTER_CAPACITY)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: animation master catalogue full (%d/%d)\n", slot, ANIMATION_MASTER_CAPACITY));
            abort();
        }
        ANIMATION_MASTER *created = memory_alloc(sizeof(*created));
        sint32 cur = master_count;
        masters[cur] = created;
        master_count = cur + 1;
        master_keys[cur].res = res;
        master_keys[cur].unique = unique;
        created->flags = flags;
        created->box.invalid = 0xFFFFFFFF;
        if (flags & 0x00400000)
            EGSDisplayRegisterHMD(res);
    }
    ANIMATION_MASTER *master = masters[slot];
    master->res = NULL;
    master->far_res = NULL;
    master->clips = NULL;
    if (anim)
        anim->master = master;
    return master;
}

sint32 animation_create_simple(ANIMATION_RESOURCE *res, FRAME *frame, uint32 flags, ANIMATION **anim_ret, uint8 unique)
{
    FUNCTION_MARKER(0x800D8CDC, "SCUS_942.40");
    if (!res && !unique)
        return 1;
    ANIMATION *anim = memory_alloc(sizeof(*anim));
    *anim_ret = anim;
    ANIMATION_MASTER *master = animation_find_master(res, anim, flags, unique);
    (*anim_ret)->master = master;
    if (!(flags & 0x01000000))
        animation_master_init_bounds(master, res);
    master->res = res;
    (*anim_ret)->flags[0] = 0;
    (*anim_ret)->flags[1] = 64;
    (*anim_ret)->flags[2] = 0;
    (*anim_ret)->flags[3] = 0;
    (*anim_ret)->frame = frame;
    (*anim_ret)->scene_node = NULL;
    (*anim_ret)->sector = NULL;
    (*anim_ret)->sort_mode = 0;
    (*anim_ret)->packed_colour = 0;
    (*anim_ret)->lighting = NULL;
    (*anim_ret)->tracks = NULL;
    (*anim_ret)->rot = NULL;
    (*anim_ret)->faces = NULL;
    return 0;
}

ANIMATION_MASTER *animation_create_master(ANIMATION_RESOURCE *res, uint32 flags)
{
    FUNCTION_MARKER(0x800D8DE8, "SCUS_942.40");
    if (!res)
        return NULL;
    ANIMATION_MASTER *master = animation_find_master(res, NULL, flags, 0);
    if (!(flags & 0x01000000))
        animation_master_init_bounds(master, res);
    master->res = res;
    return master;
}

uint32 animation_get_bounds(const ANIMATION *anim, VEC4 bounds[2])
{
    FUNCTION_MARKER(0x800D8E60, "SCUS_942.40");
    const ANIMATION_MASTER *master = anim->master;
    VECTOR corner = master->bounds[0];
    bounds[0].u[0] = corner.vx;
    bounds[0].u[1] = corner.vy;
    bounds[0].u[2] = corner.vz;
    bounds[0].u[3] = corner.pad;
    corner = master->bounds[1];
    bounds[1].u[0] = corner.vx;
    bounds[1].u[1] = corner.vy;
    bounds[1].u[2] = corner.vz;
    bounds[1].u[3] = corner.pad;
    return 0;
}

uint32 animation_get_frame(const ANIMATION *anim, FRAME **frame_ret)
{
    FUNCTION_MARKER(0x800D8EB0, "SCUS_942.40");
    if (!anim)
        return 1;
    FRAME *frame = anim->frame;
    *frame_ret = frame;
    return 0;
}

static sint32 animation_master_init_bounds(ANIMATION_MASTER *master, ANIMATION_RESOURCE *res)
{
    FUNCTION_MARKER(0x800D8ED0, "SCUS_942.40");
    if (master->flags & 0x04000000)
    {
        master->bounds[0].vx = res->bounds[0].v[0];
        master->bounds[0].vy = res->bounds[0].v[1];
        master->bounds[0].vz = res->bounds[0].v[2];
        master->bounds[1].vx = res->bounds[1].v[0];
        master->bounds[1].vy = res->bounds[1].v[1];
        master->bounds[1].vz = res->bounds[1].v[2];
    }
    else if (master->flags & 0x01000000)
        EGSDisplayGetSectorBox(res, master);
    return 0;
}

sint32 animation_show_detail(ANIMATION *anim)
{
    FUNCTION_MARKER(0x800D8F60, "SCUS_942.40");
    ANIMATION_MASTER *master = anim->master;
    if (!master->far_res)
        EGSDebugAssert(1, NULL, diagnostic_file_egsanim, 419);
    anim->flags[2] |= 4;
    return animation_master_init_bounds(master, master->far_res);
}

sint32 animation_hide_detail(ANIMATION *anim)
{
    FUNCTION_MARKER(0x800D8FD4, "SCUS_942.40");
    ANIMATION_MASTER *master = anim->master;
    anim->flags[2] &= 0xFB;
    return animation_master_init_bounds(master, master->res);
}

static uint32 animation_set_bounds(ANIMATION *anim, uint32 unused, const VEC4 bounds[2])
{
    FUNCTION_MARKER(0x800D9008, "SCUS_942.40");
    ANIMATION_MASTER *master = anim->master;
    uint32 x = bounds[0].u[0], y = bounds[0].u[1], z = bounds[0].u[2], meta = bounds[0].u[3];
    master->bounds[0].vx = x;
    master->bounds[0].vy = y;
    master->bounds[0].vz = z;
    master->bounds[0].pad = meta;
    x = bounds[1].u[0];
    y = bounds[1].u[1];
    z = bounds[1].u[2];
    meta = bounds[1].u[3];
    master->bounds[1].vx = x;
    master->bounds[1].vy = y;
    master->bounds[1].vz = z;
    master->bounds[1].pad = meta;
    return 0;
}

static sint32 animation_masters_init(void)
{
    FUNCTION_MARKER(0x800D9054, "SCUS_942.40");
    master_keys = memory_alloc(ANIMATION_MASTER_CAPACITY * sizeof(*master_keys));
    masters = memory_alloc(ANIMATION_MASTER_CAPACITY * sizeof(*masters));
    master_count = 0;
    for (sint32 idx = 0; idx < ANIMATION_MASTER_CAPACITY; ++idx)
    {
        master_keys[idx].res = NULL;
        master_keys[idx].unique = 0;
    }
    return ANIMATION_MASTER_CAPACITY << 16;
}

static sint32 animation_get_depth(const ANIMATION *anim)
{
    FUNCTION_MARKER(0x800D90CC, "SCUS_942.40");
    if (!anim)
        return -1;
    FRAME *frame = anim->frame;
    XASSERT(frame != NULL);
    render_set_matrix(&frame->world);
    return EGSFastCalculateZ(0, 0, 0);
}

sint32 animation_create_hmd(ANIMATION_RESOURCE *res, const ANIMATION_CLIPS *clips, sint32 unused, uint32 indexed, ANIMATION **anim_ret, sint32 cache_count)
{
    FUNCTION_MARKER(0x800D9110, "SCUS_942.40");
    ANIMATION *anim = memory_alloc(sizeof(*anim));
    ANIMATION_LIGHTING *lighting = memory_alloc(sizeof(*lighting));
    ANIMATION_MASTER *master = animation_find_master(res, anim, 0x00400000, 0);
    if ((uint8)indexed == 0)
        master->flags |= 0x02000000;
    master->bounds[0].vx = default_actor_bounds[0].vx;
    master->bounds[0].vy = default_actor_bounds[0].vy;
    master->bounds[0].vz = default_actor_bounds[0].vz;
    master->bounds[0].pad = default_actor_bounds[0].pad;
    master->bounds[1].vx = default_actor_bounds[1].vx;
    master->bounds[1].vy = default_actor_bounds[1].vy;
    master->bounds[1].vz = default_actor_bounds[1].vz;
    /* original master word28 is a point-light colour payload */
    master->bounds[1].pad = default_actor_bounds[1].pad;
    frame_create_with_node(&anim->frame, NULL);
    anim->flags[1] = 128;
    anim->scene_node = NULL;
    anim->sector = NULL;
    anim->flags[0] = 0;
    anim->flags[2] = 0;
    anim->flags[3] = 0;
    anim->master = master;
    anim->sort_mode = 0;
    anim->depth_bias = 0;
    anim->faces = NULL;
    lighting->color.b = 500;
    lighting->color.g = 500;
    lighting->color.r = 500;
    lighting->colors = NULL;
    anim->lighting = lighting;
    EGSAnimHMDLink(anim, res, clips, cache_count);
    *anim_ret = anim;
    return 0;
}

sint32 animation_master_link(ANIMATION *anim, ANIMATION_RESOURCE *res, uint8 unique)
{
    FUNCTION_MARKER(0x800D9284, "SCUS_942.40");
    if (!master_keys)
        return 15;
    for (sint32 idx = 0; idx < ANIMATION_MASTER_CAPACITY; ++idx)
    {
        if (!master_keys[idx].res && !master_keys[idx].unique)
            return 15;
        if (unique && master_keys[idx].unique || !unique && !master_keys[idx].unique && master_keys[idx].res == res)
        {
            anim->master = masters[idx];
            return 0;
        }
    }
    return 15;
}

sint32 EGSCollideGetTransformedBox(const ANIMATION *anim, VEC3 box[4])
{
    FUNCTION_MARKER(0x800DEAE8, "SCUS_942.40");
    FRAME *frame;
    VEC4 bounds[2];
    MATRIX matrix;
    sint16 rot[9];
    uint32 axis, component;
    frame = anim->frame;
    animation_get_collision_bounds(anim, bounds);
    frame_get_matrix(frame ? &frame->world : NULL, NULL, &matrix);
    /* native private inputs adapt the reviewed DE958 boundary */
    memcpy(rot, matrix.m, sizeof(rot));
    for (axis = 0; axis < 3; ++axis)
    {
        for (component = 0; component < 3; ++component)
        {
            sint32 edge_coord = EGSMathFIXMul(rot[axis + 3 * component], (sint32)(bounds[1].u[axis] - bounds[0].u[axis]));
            box[axis + 1].u[component] = edge_coord;
        }
    }
    EGSGeometry_TransformPoint(&bounds[0].xyz, &matrix, &box[0]);
    return 0;
}

static uint32 animation_get_collision_bounds(const ANIMATION *anim, VEC4 bounds[2])
{
    FUNCTION_MARKER(0x800DE824, "SCUS_942.40");
    uint32 status = animation_get_bounds(anim, bounds);
    if (!status)
    {
        uint32 max_y = bounds[1].u[1];
        uint32 min_y = bounds[0].u[1];
        bounds[0].u[1] = 0 - max_y;
        bounds[1].u[1] = 0 - min_y;
    }
    return status;
}

static sint32 animation_collision_center_bottom(const ANIMATION *anim, VEC3 *pos_ret)
{
    VEC4 bounds[2];
    VEC3 pos;
    MATRIX matrix;
    uint32 span, half_x, half_z;
    FUNCTION_MARKER(0x800DE878, "SCUS_942.40");
    animation_get_collision_bounds(anim, bounds);
    span = bounds[1].u[0] - bounds[0].u[0];
    if ((sint32)span >= 0)
        half_x = (sint32)span >> 1;
    else
        half_x = 0 - (uint32)((sint32)(bounds[0].u[0] - bounds[1].u[0]) >> 1);
    span = bounds[1].u[2] - bounds[0].u[2];
    if ((sint32)span >= 0)
        half_z = (sint32)span >> 1;
    else
        half_z = 0 - (uint32)((sint32)(bounds[0].u[2] - bounds[1].u[2]) >> 1);
    pos.v[0] = bounds[0].u[0] + half_x;
    pos.v[1] = bounds[0].u[1];
    pos.v[2] = bounds[0].u[2] + half_z;
    const FRAME *frame = anim->frame;
    frame_get_matrix(frame ? &frame->world : NULL, NULL, &matrix);
    EGSGeometry_TransformPoint(&pos, &matrix, pos_ret);
    return 0;
}

/* static track slots are released through their list-node ownership */
static ANIMATION_TRACK animation_tracks[ANIMATION_TRACK_CAPACITY];

void animation_detach_payload(const void *payload)
{
    for (uint32 idx = 0; idx < ANIMATION_TRACK_CAPACITY; ++idx)
    {
        ANIMATION_TRACK *track = &animation_tracks[idx];
        if (track->payload == payload)
        {
            track->callback = NULL;
            track->payload = NULL;
            track->event_mask = 0;
        }
    }
}

sint32 EGSHAnimationInit(void)
{
    sint32 idx;
    FUNCTION_MARKER(0x800CB5F8, "SCUS_942.40");
    for (idx = ANIMATION_TRACK_CAPACITY - 1; idx >= 0; --idx)
    {
        animation_tracks[idx].node = NULL;
    }
    return -172;
}

static ANIMATION_TRACK *FindFreeHAnimation(void)
{
    FUNCTION_MARKER(0x800CB61C, "SCUS_942.40");
    for (uint32 idx = 0; idx < ANIMATION_TRACK_CAPACITY; ++idx)
    {
        if (!animation_tracks[idx].node)
            return &animation_tracks[idx];
    }
    return NULL;
}

ANIMATION_TRACK *EGSDisplayGetHA(ANIMATION *anim, sint32 id)
{
    LIST_NODE *node;
    FUNCTION_MARKER(0x800CB6DC, "SCUS_942.40");
    node = anim->tracks;
    while (node)
    {
        ANIMATION_TRACK *track = node->value;
        if (id < 0 || track->id == id)
            return track;
        node = node->next;
    }
    return NULL;
}

ANIMATION_TRACK *EGSDisplayGetHAWithType(ANIMATION *anim, sint32 channel)
{
    LIST_NODE *node;
    FUNCTION_MARKER(0x800CB720, "SCUS_942.40");
    node = anim->tracks;
    while (node)
    {
        ANIMATION_TRACK *track = node->value;
        if (channel < 0 || track->channel == channel)
            return track;
        node = node->next;
    }
    return NULL;
}

sint32 EGSDisplayHAStop(ANIMATION *anim, sint32 id)
{
    ANIMATION_TRACK *track;
    FUNCTION_MARKER(0x800CB994, "SCUS_942.40");
    track = EGSDisplayGetHA(anim, id);
    if (!track)
        return 45;
    if ((sint32)track->event_mask < 0)
    {
        ANIMATION_TRACK_CALLBACK callback = track->callback;
        if (callback)
        {
            callback(anim, 0x80000000, track->payload);
        }
    }
    EGSListRemove(&anim->tracks, track->node);
    track->id = -1;
    track->node = NULL;
    track->repeats = 0xFFFFFFFF;
    track->flags &= 0xAFFFFFFF;
    return 0;
}

static uint32 EGSDisplayHAInterpolate(ANIMATION *anim, ANIMATION_TRACK *track, sint32 steps)
{
    sint32 count;
    FUNCTION_MARKER(0x800CFA70, "SCUS_942.40");
    count = anim->master->res->part_count;
    for (sint32 idx = 0; idx < count; ++idx)
    {
        SVECTOR *rot = anim->rot;
        SVECTOR pose = rot[idx];
        track->blend_rot[idx] = pose;
    }
    for (sint32 step = 0; step < steps; ++step)
    {
        EGSDisplayHAnimate(anim, track, 0);
    }
    for (sint32 idx = 0; idx < count; ++idx)
    {
        SVECTOR *rot = anim->rot;
        SVECTOR next_rot = rot[idx];
        rot = anim->rot;
        SVECTOR prev_rot = track->blend_rot[idx];
        rot[idx] = prev_rot;
        track->blend_rot[idx] = next_rot;
    }
    const uint8 *clip = track->clip;
    track->frame = 1;
    track->cursor = clip;
    uint32 blend_flags = steps + 0x20000000u;
    track->flags |= blend_flags;
    return blend_flags;
}

ANIMATION_TRACK *EGSDisplayHAStart3(ANIMATION *anim, sint32 id, uint32 repeats, uint32 channel)
{
    ANIMATION_MASTER *master;
    ANIMATION_CLIP src;
    const uint8 *clip;
    LIST_NODE *node;
    ANIMATION_TRACK *track;
    FUNCTION_MARKER(0x800CB7B0, "SCUS_942.40");
    master = anim->master;
    if (master->flags & 0x02000000)
        src = master->clips->single;
    else
        src = master->clips->entries[(uint32)id];
    clip = src.data;
    node = anim->tracks;
    if (clip[0] == 0xEA)
    {
        clip += ((uint32)clip[2] << 8) + (uint32)clip[1];
    }
    while (node)
    {
        ANIMATION_TRACK *existing = node->value;
        const uint8 *existing_clip = existing->clip;
        LIST_NODE *next = node->next;
        if (existing_clip == clip)
            return NULL;
        if ((uint32)existing->channel == channel || !channel || !existing->channel)
            EGSDisplayHAStop(anim, existing->id);
        node = next;
    }
    track = FindFreeHAnimation();
    if (!track)
        return NULL;
    track->node = EGSListAdd(&anim->tracks, track);
    track->flags = 0x40000000;
    if (repeats)
        track->flags = 0x50000000;
    track->clip = clip;
    track->cursor = clip;
    track->src = src.src;
    track->frame = 0xFFFFFFFF;
    track->id = (sint16)id;
    track->event_mask = 0;
    track->callback = NULL;
    track->payload = NULL;
    track->channel = channel;
    track->repeats = repeats;
    EGSDisplayHASetCurrentFrame(anim, id, 1);
    return track;
}

ANIMATION_TRACK *EGSDisplayHAStartUnique(ANIMATION *anim, sint32 id, uint8 repeats)
{
    FUNCTION_MARKER(0x800CB664, "SCUS_942.40");
    LIST_NODE *node = anim->tracks;
    if (node)
    {
        ANIMATION_TRACK *track = node->value;
        EGSDisplayHAStop(anim, track->id);
    }
    return EGSDisplayHAStart3(anim, id, repeats, 0);
}

static ANIMATION_TRACK *EGSDisplayHAStart2(ANIMATION *anim, sint32 id, uint32 repeats, uint32 channel)
{
    FUNCTION_MARKER(0x800CB948, "SCUS_942.40");
    return EGSDisplayHAStart3(anim, id, repeats, channel);
}

static ANIMATION_TRACK *EGSDisplayHAStart(ANIMATION *anim, sint32 id, uint32 repeats)
{
    FUNCTION_MARKER(0x800CB96C, "SCUS_942.40");
    return EGSDisplayHAStart3(anim, id, repeats, 0);
}

sint32 EGSDisplayHASetCurrentFrame(ANIMATION *anim, sint32 id, sint32 frame_tag)
{
    ANIMATION_TRACK *track;
    ANIMATION_RESOURCE *res;
    const uint8 *cursor;
    FUNCTION_MARKER(0x800CD230, "SCUS_942.40");
    track = EGSDisplayGetHA(anim, id);
    res = anim->master->res;
    if (!track)
        return 45;
    cursor = track->clip;
    for (;;)
    {
        if (cursor[0] >> 4 != 15)
            return 0;
        uint8 tag = cursor[1];
        if (tag == frame_tag)
        {
            track->cursor = cursor;
            track->frame = tag;
            return 0;
        }
        cursor += 2;
        if (tag == 252)
            return 46;
        uint32 hi = cursor[0];
        uint32 lo = cursor[1];
        cursor += 2;
        sint32 count = res->part_count;
        uint32 mask = hi << 8 | lo;
        for (sint32 joint = 0; joint < count; ++joint)
        {
            if (mask & 1)
            {
                if (!(cursor[0] & 0x80))
                    cursor += 2;
                else if (cursor[0] & 0x40)
                    cursor += 4;
                else if (cursor[0] & 0x20)
                    cursor += 6;
                else
                    cursor += 3;
                if (tag == 1 || joint == 0)
                    cursor += 3;
            }
            mask >>= 1;
        }
    }
}

static void animation_add_angle(sint16 *angle, sint32 delta)
{
    uint16 angle_bits = (uint16)*angle;
    *angle = (sint16)(uint16)(angle_bits + (uint32)delta);
}

static uint32 Fooble(uint32 angle, uint32 target)
{
    FUNCTION_MARKER(0x800D0E94, "SCUS_942.40");
    // original sha256: 432b41d2fbd190504f8bd0dc8d87654052701227920ed55ccca74453ecafa1cb
    uint32 delta = angle - target;
    uint32 reverse = target - angle;
    if (((sint32)delta < 0 ? (sint32)reverse : (sint32)delta) >= 2049)
    {
        if ((sint32)angle < 0)
            target -= 4096;
        else
            angle -= 4096;
        reverse = target - angle;
    }
    angle += (uint32)((sint32)reverse >> 2);
    if ((sint32)angle < -2048)
        angle += 4096;
    if ((sint32)angle >= 2049)
        angle -= 4096;
    return angle;
}

static ANIMATION_STEP_RESULT EGSDisplayHAnimate(ANIMATION *anim, ANIMATION_TRACK *track, uint8 publish)
{
    uint32 tag, control;
    const uint8 *cursor, *lookahead, *prev_clip, *clip;
    ANIMATION_RESOURCE *res;
    FRAME **parts;
    FRAME *frame;
    FRAME_NODE *pose;
    SVECTOR *rot, *blend;
    ANIMATION_TRACK_CALLBACK callback;
    uint32 part_idx, byte0, byte1, byte2, bytes, prefix, blend_ticks, part_count, repeats;
    uint32 yaw, roll, pitch, blend_yaw;
    uint16 part_mask, blend_mask = 0x7FFF;
    uint32 blending;
    MATRIX matrix;
    FUNCTION_MARKER(0x800D0F08, "SCUS_942.40");
    cursor = track->cursor;
    blending = track->flags >> 29 & 1;
    prefix = cursor[0];
    parts = anim->parts;
    res = anim->master->res;
    prefix &= 0xF0;
    if (prefix != 0xF0)
        return (ANIMATION_STEP_RESULT){.kind = ANIMATION_STEP_SCALAR, .value.scalar = (sint32)prefix};
    tag = cursor[1];
    track->frame = tag;
    if (blending)
    {
        blend_ticks = (uint8)track->flags;
        if (tag == 252)
        {
            cursor = track->clip;
            track->cursor = cursor;
            tag = cursor[1];
            track->frame = tag; /* sf-animation-blend-loop-frame-publication repair */
        }
        if ((uint32)track->channel == 0x8000)
            blend_mask = 11053;
        else if ((uint32)track->channel == 0x4000)
            blend_mask = 21714;
        blend_ticks -= 1;
        track->flags = blend_ticks ? track->flags & 0xFFFFFF00 | blend_ticks : track->flags & 0xDFFFFF00;
    }
    else
    {
        if (tag == 252 && track->flags & 0x10000000)
        {
            cursor = track->clip;
            track->cursor = cursor;
            tag = cursor[1];
            track->frame = tag;
        }
        if (track->event_mask & 0x04000000 && (track->event_mask & 0xFF) == tag)
        {
            callback = track->callback;
            if (callback)
            {
                prev_clip = track->clip;
                callback(anim, tag | 0x04000000, track->payload);
                clip = track->clip;
                if (clip != prev_clip)
                    return (ANIMATION_STEP_RESULT){.kind = ANIMATION_STEP_CLIP_CHANGED, .value.clip = clip};
            }
        }
    }
    cursor += 2u;
    part_mask = (uint16)((uint32)cursor[0] << 8 | cursor[1]);
    cursor += 2u;
    part_idx = 0;
    blend = track->blend_rot;
    lookahead = cursor + 2;
    if (res->part_count > 0)
    {
        do
        {
            control = cursor[0];
            rot = &anim->rot[part_idx];
            frame = *parts;
            if (blending)
            {
                pose = frame->node;
                if (blend_mask & 1)
                {
                    pitch = Fooble(rot->vx, blend->vx);
                    yaw = rot->vy;
                    rot->vx = (sint16)(uint16)pitch;
                    blend_yaw = Fooble(yaw, blend->vy);
                    roll = rot->vz;
                    rot->vy = (sint16)(uint16)blend_yaw;
                    rot->vz = (sint16)(uint16)Fooble(roll, blend->vz);
                    gte_rot_matrix_yxz_scalar(&rot->vx, &matrix.m[0][0]);
                    ((uint8 *)&matrix)[18] = 0;
                    ((uint8 *)&matrix)[19] = 0;
                    matrix.t[0] = pose->local.t[0];
                    matrix.t[1] = pose->local.t[1];
                    matrix.t[2] = pose->local.t[2];
                    frame_publish_local_pose(frame, &matrix);
                }
                blend_mask >>= 1;
            }
            if (part_mask & 1)
            {
                if (blending)
                {
                    bytes = !(control & 0x80) ? 2 : (control & 0x40) ? 4 : (control & 0x20) ? 6 : 3;
                    lookahead += bytes;
                    cursor += bytes;
                    if (tag == 1 || !part_idx)
                    {
                        lookahead += 3u;
                        cursor += 3u;
                    }
                }
                else
                {
                    if (!(control & 0x80))
                    {
                        byte0 = lookahead[-1];
                        lookahead += 2u;
                        cursor += 2u;
                        animation_add_angle(&rot->vx, (sint32)(control << 25) >> 27);
                        animation_add_angle(&rot->vy, (sint32)(control << 30 | (byte0 & 0xE0) << 22) >> 27);
                        animation_add_angle(&rot->vz, (sint32)(byte0 << 27) >> 27);
                    }
                    else if (control & 0x40)
                    {
                        byte0 = lookahead[-1];
                        byte1 = lookahead[0];
                        byte2 = lookahead[1];
                        lookahead += 4u;
                        cursor += 4u;
                        animation_add_angle(&rot->vx, (sint32)(control << 26 | (byte0 & 0xF0) << 18) >> 22);
                        animation_add_angle(&rot->vy, (sint32)(byte0 << 28 | (byte1 & 0xFC) << 20) >> 22);
                        animation_add_angle(&rot->vz, (sint32)(byte1 << 30) >> 22 | (sint32)byte2);
                    }
                    else if (!(control & 0x20))
                    {
                        byte0 = lookahead[-1];
                        byte1 = lookahead[0];
                        lookahead += 3u;
                        cursor += 3u;
                        animation_add_angle(&rot->vx, (sint32)(control << 27 | (byte0 & 0xC0) << 19) >> 25);
                        animation_add_angle(&rot->vy, (sint32)(byte0 << 26 | (byte1 & 0x80) << 18) >> 25);
                        animation_add_angle(&rot->vz, (sint32)(byte1 << 25) >> 25);
                    }
                    else
                    {
                        control = (control & 0x10) ? control | 0xE0 : control & 0x1F;
                        cursor += 6u;
                        rot->vx = (sint16)(uint16)((control << 8) + lookahead[-1]);
                        rot->vy = (sint16)(uint16)(((uint32)lookahead[0] << 8) + (uint32)lookahead[1]);
                        byte0 = lookahead[2];
                        byte1 = lookahead[3];
                        lookahead += 6u;
                        rot->vz = (sint16)(uint16)((byte0 << 8) + byte1);
                    }
                    if (tag == 1)
                    {
                        matrix.t[0] = (uint32)(sint32)(sint8)cursor[0];
                        cursor += 3u;
                        matrix.t[1] = (uint32)(sint32)(sint8)(0 - (uint32)lookahead[-1]);
                        matrix.t[2] = (uint32)(sint32)(sint8)lookahead[0];
                        lookahead += 3u;
                    }
                    else
                    {
                        pose = frame->node;
                        if (!part_idx)
                        {
                            lookahead += 3u;
                            cursor += 3u;
                        }
                        matrix.t[0] = pose->local.t[0];
                        matrix.t[1] = pose->local.t[1];
                        matrix.t[2] = pose->local.t[2];
                    }
                    if (publish)
                    {
                        gte_rot_matrix_yxz_scalar(&rot->vx, &matrix.m[0][0]);
                        ((uint8 *)&matrix)[18] = 0;
                        ((uint8 *)&matrix)[19] = 0;
                        frame_publish_local_pose(frame, &matrix);
                    }
                }
            }
            blend += 1;
            part_idx += 1;
            parts += 1;
            part_count = res->part_count;
            part_mask >>= 1;
        } while ((sint32)part_idx < (sint32)part_count);
    }
    track->cursor = cursor;
    if (blending || cursor[1] != 252)
        return (ANIMATION_STEP_RESULT){.kind = ANIMATION_STEP_SCALAR, .value.scalar = 252};
    if (!(track->flags & 0x10000000))
        return (ANIMATION_STEP_RESULT){.kind = ANIMATION_STEP_SCALAR, .value.scalar = EGSDisplayHAStop(anim, track->id)};
    repeats = track->repeats - 1;
    track->repeats = repeats;
    if (!repeats)
        return (ANIMATION_STEP_RESULT){.kind = ANIMATION_STEP_SCALAR, .value.scalar = EGSDisplayHAStop(anim, track->id)};
    if (!(track->event_mask & 0x10000000))
        return (ANIMATION_STEP_RESULT){.kind = ANIMATION_STEP_SCALAR, .value.scalar = 0};
    callback = track->callback;
    if (!callback)
        return (ANIMATION_STEP_RESULT){.kind = ANIMATION_STEP_SCALAR, .value.scalar = 0};
    return (ANIMATION_STEP_RESULT){.kind = ANIMATION_STEP_SCALAR, .value.scalar = callback(anim, 0x10000000u, track->payload)};
}

/* main 80116534 starts null; native callback retains the post-animation hook */
ANIMATION_UPDATE_CALLBACK animation_update_callback = NULL;

uint32 EGSDisplayAnimateHMD(ANIMATION *anim)
{
    LIST_NODE *node;
    FUNCTION_MARKER(0x800D0DA8, "SCUS_942.40");
    node = anim->tracks;
    if (!anim->parts || !anim->rot)
        return 0;
    while (node)
    {
        ANIMATION_TRACK *track = node->value;
        node = node->next;
        if (!track->channel || (uint32)track->channel == 0x4000)
            EGSDisplayHAnimate(anim, track, 1);
    }
    node = anim->tracks;
    while (node)
    {
        ANIMATION_TRACK *track = node->value;
        node = node->next;
        if (((uint32)track->channel) == 0x8000)
            EGSDisplayHAnimate(anim, track, 1);
    }
    ANIMATION_UPDATE_CALLBACK callback = animation_update_callback;
    if (callback)
        return callback(anim);
    return 0;
}

static ANIMATION_MASTER *EGSAnimHMDLink(ANIMATION *anim, ANIMATION_RESOURCE *res, const ANIMATION_CLIPS *clips, sint32 cache_count)
{
    FRAME *root, **parts, *created, *parent, *child, *prev_parent;
    FRAME_NODE *node;
    ANIMATION_MASTER *master;
    ANIMATION_BINDING_CACHE *cache;
    ANIMATION_BINDING *bindings, *binding;
    ANIMATION_RESOURCE_PART *part;
    SVECTOR *rot;
    uint32 slot_idx, idx;
    sint16 parent_idx;
    MATRIX matrix;
    FUNCTION_MARKER(0x800CBF44, "SCUS_942.40");
    root = anim->frame;
    anim->master->res = res;
    master = anim->master;
    master->flags |= 0x00400000;
    anim->parts = NULL;
    anim->rot = NULL;
    if (cache_count == 0 || !res->bindings)
    {
        cache = memory_alloc(sizeof(*cache));
        bindings = memory_alloc(sizeof(*bindings) * (uint32)cache_count);
        if (cache_count != 0)
        {
            cache->count = cache_count;
            cache->entries = bindings;
            res->bindings = cache;
        }
        slot_idx = 0;
        while (cache_count != 0 && (sint32)slot_idx < cache_count || cache_count == 0 && slot_idx == 0)
        {
            parts = memory_alloc(sizeof(*parts) * (uint32)res->part_count);
            if (cache_count != 0)
            {
                binding = &bindings[slot_idx];
                *binding = (ANIMATION_BINDING){0};
                binding->parts = parts;
                rot = memory_alloc(sizeof(*rot) * (uint32)res->part_count);
                binding->rot = rot;
            }
            else
            {
                anim->parts = parts;
                rot = memory_alloc(sizeof(*rot) * (uint32)res->part_count);
                anim->rot = rot;
            }
            idx = 0;
            part = res->parts;
            FRAME **slot = parts;
            if (res->part_count > 0)
            {
                do
                {
                    matrix.m[0][0] = part->bind_matrix.m[0][0];
                    matrix.m[1][0] = part->bind_matrix.m[1][0];
                    matrix.m[2][0] = part->bind_matrix.m[2][0];
                    matrix.m[0][1] = part->bind_matrix.m[0][1];
                    matrix.m[1][1] = part->bind_matrix.m[1][1];
                    matrix.m[2][1] = part->bind_matrix.m[2][1];
                    matrix.m[0][2] = part->bind_matrix.m[0][2];
                    matrix.m[1][2] = part->bind_matrix.m[1][2];
                    matrix.m[2][2] = part->bind_matrix.m[2][2];
                    matrix.t[0] = part->bind_matrix.t[0];
                    matrix.t[1] = part->bind_matrix.t[1];
                    ++idx;
                    matrix.t[2] = part->bind_matrix.t[2];
                    /* authorized sf-model-bind-private-matrix-halfword repair */
                    ((uint8 *)&matrix)[18] = 0;
                    ((uint8 *)&matrix)[19] = 0;
                    frame_create_with_node(slot, NULL);
                    created = *slot;
                    ++slot;
                    node = created->node;
                    prev_parent = node ? node->parent : NULL;
                    frame_set_matrix(created, prev_parent ? &prev_parent->world : NULL, &matrix);
                    ++part;
                } while ((sint32)idx < res->part_count);
            }
            idx = 0;
            part = res->parts;
            slot = parts;
            if (res->part_count > 0)
            {
                do
                {
                    parent_idx = part->parent_idx;
                    parent = parent_idx < 0 ? root : parts[(uint32)(sint32)parent_idx];
                    child = *slot;
                    ++slot;
                    ++idx;
                    frame_link_parent(child, parent);
                    ++part;
                } while ((sint32)idx < res->part_count);
            }
            ++slot_idx;
        }
    }
    else
    {
        anim->parts = NULL;
        anim->rot = NULL;
    }
    master = anim->master;
    master->clips = clips;
    anim->tracks = NULL;
    return master;
}

ANIMATION_CACHE_RESULT EGSDisplayHMDCache(ANIMATION *anim, sint32 acquire)
{
    ANIMATION_BINDING_CACHE *cache;
    ANIMATION_BINDING *binding;
    ANIMATION *occupant;
    FRAME **parts;
    FRAME *parent;
    uint32 idx;
    sint32 count;
    FUNCTION_MARKER(0x800CBA34, "SCUS_942.40");
    cache = anim->master->res->bindings;
    if (!cache)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_egsdisp, 2485);
        DEBUG_OUTPUT(fprintf(stderr, "SF 800CBA34: required render binding queue is missing\n"));
        abort();
    }
    count = cache->count;
    if (count > 0)
    {
        idx = 0;
        do
        {
            occupant = cache->entries[idx].owner;
            if (occupant)
            {
                if ((movable((uint16)occupant->sort_mode & 0x3ff) & 0xffu) == 0)
                    cache->entries[idx].owner = NULL;
            }
            ++idx;
            count = cache->count;
        } while ((sint32)idx < count);
        count = cache->count;
    }
    if (count > 0)
    {
        idx = 0;
        do
        {
            binding = &cache->entries[idx];
            occupant = binding->owner;
            if (acquire != 0)
            {
                if (!occupant)
                {
                    parts = binding->parts;
                    binding->owner = anim;
                    anim->parts = parts;
                    anim->rot = binding->rot;
                    for (sint32 part_idx = 0; part_idx < anim->master->res->part_count; ++part_idx)
                    {
                        hd_frame_reset(parts[part_idx]);
                    }
                    parts = binding->parts;
                    binding->damage_count = 0;
                    memset(binding->damage, 0, sizeof(binding->damage));
                    parent = anim->frame;
                    return (ANIMATION_CACHE_RESULT){.kind = ANIMATION_CACHE_SCALAR, .value.scalar = frame_add_node(parts[14], parent)};
                }
            }
            else if (occupant == anim)
            {
                binding->owner = NULL;
                binding->damage_count = 0;
                memset(binding->damage, 0, sizeof(binding->damage));
                anim->parts = NULL;
                anim->rot = NULL;
                return (ANIMATION_CACHE_RESULT){.kind = ANIMATION_CACHE_RELEASED, .value.released = occupant};
            }
            count = cache->count;
            ++idx;
        } while ((sint32)idx < count);
    }
    EGSDebugAssert(1, NULL, diagnostic_file_egsdisp, 2518);
    DEBUG_OUTPUT(fprintf(stderr, "SF 800CBA34: required render binding or free slot is missing\n"));
    abort();
}

static const char *const common_clip_names[151] = {"CLIMBA.HAN", "CW0.LWR",    "CW0.UPR",     "CW1.UPR",     "CW1AIM.UPR",  "CW2.UPR",    "CW2AIM.UPR", "CW2PSG.UPR", "CW1RLD.UPR", "CW2RLD.UPR", "CWDRW0.UPR",  "CWDRW1.UPR", "CWDRW2.UPR", "CWLOB.UPR",  "CWRHL0.UPR", "CWRHL1.UPR", "CWRHL2.UPR", "CWSTP2.HAN", "DETH11A.HAN", "DETH11B.HAN", "DETH11C.HAN", "DETH11D.HAN", "DETH12A.HAN",  "DETH12B.HAN",  "DETH12C.HAN", "DETH12D.HAN", "DETH1A.HAN",  "DETH1B.HAN",  "DETH1C.HAN", "DETH1D.HAN", "DETH6A.HAN", "DETH6B.HAN", "DETH6C.HAN",  "DETH6D.HAN",  "DETHFIR0.HAN", "DISARM.UPR", "EXDETH00.HAN", "EXDTH12C.HAN", "FALL1.HAN",  "FALL2.HAN",  "FIREDANC.HAN", "FLEE0.HAN",   "HLDDRPA.HAN", "HLDDRPB.HAN", "IDLE13.HAN",  "IDLE2C.UPR", "IDLE3A.UPR",  "IDLE5C.UPR",  "IDLE6B.UPR", "IDLE7C.UPR", "JP1.HAN",
                                                   "KIKDR.HAN",  "KN0.LWR",    "KN1AIM.UPR",  "KN2AIM.UPR",  "KN2FIRE.UPR", "KN1RLD.UPR", "KN2RLD.UPR", "KNCW0.HAN",  "KNCW1.HAN",  "KNCW2.HAN",  "KNDRW0.UPR",  "KNDRW1.UPR", "KNDRW2.UPR", "KNLOB.UPR",  "KNPKL0.UPR", "KNPKL1.UPR", "KNPKL2.UPR", "KNRHL0.UPR", "KNRHL1.UPR",  "KNRHL2.UPR",  "KNROL0.HAN",  "KNROL1.HAN",  "KNROL2.HAN",   "KNST0.HAN",    "KNST2.HAN",   "KNTNL.LWR",   "KNTNR.LWR",   "KNTOSU.HAN",  "PKH0.UPR",   "PKH2.UPR",   "PUL4.HAN",   "PUL8.HAN",   "RADIOC1.UPR", "RADIOC2.UPR", "RADKN1.UPR",   "RADKN2.UPR", "RN0.LWR",      "RN0.UPR",      "RN1AIM.UPR", "RN1RLD.UPR", "RN2.UPR",      "RN2AIM.UPR",  "RN2PSG.UPR",  "RN2RLD.UPR",  "RNDRW0.UPR",  "RNDRW2.UPR", "RNFAL0B.HAN", "RNFAL2B.HAN", "RNLOB.UPR",  "RNLUN0.HAN", "RNLUN2.HAN",
                                                   "RNRHL0.UPR", "RNRHL2.UPR", "RNSTTR0.HAN", "RNSTTR2.HAN", "SHIML.HAN",   "SHIMR.HAN",  "ST0.LWR",    "ST02.UPR",   "ST1AIM.UPR", "ST2AIM.UPR", "ST2FIRE.UPR", "ST2RLD.UPR", "STDRW0.UPR", "STDRW2.UPR", "STEPL0.LWR", "STEPR0.LWR", "STKN0.HAN",  "STKN2.HAN",  "STLOB.UPR",   "STRHL0.UPR",  "STRHL2.UPR",  "STRLD1B.UPR", "STRNTRN0.HAN", "STRNTRN2.HAN", "STROL0.HAN",  "STROL2.HAN",  "SUREND1.HAN", "SWIT0_1.UPR", "SWIT2.UPR",  "TURNL0.LWR", "TURNR0.LWR", "WK0.LWR",    "WK0.UPR",     "WK1AIM.UPR",  "WK1RLD.UPR",   "WK2.UPR",    "WK2AIM.UPR",   "WK2PSG.UPR",   "WK2RLD.UPR", "WKDRW0.UPR", "WKDRW2.UPR",   "WKFAL01.HAN", "WKFAL02.HAN", "WKFAL2A.HAN", "WKFAL2B.HAN", "WKLOB.UPR",  "WKRHL0.UPR",  "WKRHL2.UPR",  NULL};

static const char *const level_clip_names[21][9] = {
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {"XRUN0.HAN",   "XRUN0.HAN",  NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {"B1DEATH.HAN", "B1IDLE.HAN", "B1IDLE2.HAN",  "B1STHIT.HAN", "B1STHIT2.HAN", "B1STTAL.HAN", "WK0.HAN",  NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {"HUDDLE.HAN",  "VIDLEA.HAN", "VIRUSWLK.HAN", NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {"HUDDLE.HAN",  "VIDLEA.HAN", "VIRUSWLK.HAN", NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {"XRUN0.HAN",   "XRUN0.HAN",  "TCRN.UPR",     "TCRNAIM.UPR", "TCST.UPR",     "TCSTAIM.UPR", "TCWK.UPR", "TCWKAIM.UPR", NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
    {NULL,          NULL,         NULL,           NULL,          NULL,           NULL,          NULL,       NULL,          NULL},
};

static HOG_ARCHIVE common_clip_archive;
static ANIMATION_CLIP player_clips[158];
const ANIMATION_CLIPS player_animation_clips = {.entries = player_clips};

void player_animation_res_release(void)
{
    free(common_clip_archive.data);
    common_clip_archive = (HOG_ARCHIVE){0};
    for (uint32 idx = 0; idx < 158; ++idx)
    {
        player_clips[idx] = (ANIMATION_CLIP){0};
    }
}

static void common_clips_load(void)
{
    GAME_FILE *file;
    uint8 *archive_data;
    uint32 len, payload_bytes, read_bytes;
    if (common_clip_archive.data)
        return;
    if (game_file_open("\\COMMON\\PCHAN.HOG;1", &file))
        goto invalid;
    if (EGSFileGetFileSize(file, &len) || len < sizeof(HOG_HEADER))
    {
        game_file_close(&file);
        goto invalid;
    }
    payload_bytes = file->size;
    archive_data = malloc(len);
    if (!archive_data)
    {
        game_file_close(&file);
        goto invalid;
    }
    sint32 status = game_file_read(file, archive_data, len, &read_bytes);
    sint32 close_status = game_file_close(&file);
    if (status || close_status || read_bytes != payload_bytes)
    {
        free(archive_data);
        goto invalid;
    }
    common_clip_archive = (HOG_ARCHIVE){archive_data, read_bytes, len};
    return;
invalid:
    DEBUG_OUTPUT(fprintf(stderr, "SF: required common HAN archive could not load\n"));
    abort();
}

static sint32 LevelLoadHMD(const char *const *names, ANIMATION_CLIP *clips, sint32 base_idx)
{
    HOG_ARCHIVE *archive;
    uint32 idx = 0;
    FUNCTION_MARKER(0x800171A8, "SCUS_942.40");
    archive = base_idx ? &level_resource.animations : &common_clip_archive;
    if (!*names)
        return 0;
    do
    {
        const char *name = *names;
        uint8 *clip;
        ++names;
        if (!hog_find(archive, name, &clip))
            clips[(base_idx + idx)] = (ANIMATION_CLIP){
                clip, {archive->data, archive->size, archive->capacity}
            };
        ++idx;
    } while (*names);
    return 0;
}

sint32 LoadPlayerAnimations(uint8 common)
{
    FUNCTION_MARKER(0x801539A0, "FULL.INIT.OVL");
    if (common)
    {
        common_clips_load();
        return LevelLoadHMD(common_clip_names, player_clips, 0);
    }
    const char *names[9] = {NULL};
    for (uint32 idx = 0; idx < 8; ++idx)
    {
        sint32 level = (sint16)level_metadata.selected_level;
        names[idx] = level_clip_names[level][idx];
    }
    return LevelLoadHMD(names, player_clips, 150);
}

static uint32 animation_file_offset(const GAME_FILE_BUFFER *src, const uint8 *ptr, uint32 bytes)
{
    uintptr base = (uintptr)src->data;
    uintptr addr = (uintptr)ptr;
    if (!src->data || src->size > src->capacity || addr < base || addr - base > src->size || bytes > src->size - (uint32)(addr - base))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: HAN reference exceeds its native file buffer\n"));
        abort();
    }
    return (uint32)(addr - base);
}

static const sint8 *EGSDisplayHAGetHipMotionArray(const ANIMATION_TRACK *track)
{
    uint32 marker;
    const GAME_FILE_BUFFER *src = &track->src;
    FUNCTION_MARKER(0x800CB764, "SCUS_942.40");
    uint32 clip_offset = animation_file_offset(src, track->clip, 0);
    if (clip_offset < sizeof(marker))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: HAN marker precedes its native file buffer\n"));
        abort();
    }
    memcpy(&marker, src->data + clip_offset - sizeof(marker), sizeof(marker));
    if ((marker & 0xFFFF) != 0xEFEF)
        return NULL;
    uint32 header_distance = (marker >> 8 & 0xFF00) + (marker >> 24);
    if (header_distance > clip_offset)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: HAN header precedes its native file buffer\n"));
        abort();
    }
    uint32 header_offset = clip_offset - header_distance;
    const uint8 *header = src->data + header_offset;
    animation_file_offset(src, header, 4);
    if (header[0] == 0xEA)
        return (const sint8 *)(header + 4);
    return NULL;
}

enum
{
    HIP_OVERRIDE_ROW_COUNT = 15
};

typedef struct
{
    sint8 rows[HIP_OVERRIDE_ROW_COUNT][4];
    uint8 cold;
} HIP_OVERRIDE;

/* main 80119404 has sixty zero bytes; 80115e4c starts at one */
static HIP_OVERRIDE hip_override = {.cold = 1};

const sint8 *CASGetHipMotion(sint32 id)
{
    FUNCTION_MARKER(0x80028C7C, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    ANIMATION_TRACK *track = EGSDisplayGetHAWithType(actor->animation, 0x4000);
    uint32 frame_idx;
    const sint8 *hip;
    ANIMATION_MASTER *master;
    const uint8 *clip;
    if (!track)
    {
        track = EGSDisplayGetHAWithType(actor->animation, 0);
        if (!track)
            return NULL;
    }
    frame_idx = track->frame;
    hip = EGSDisplayHAGetHipMotionArray(track);
    if (!hip)
        return NULL;
    if (id != 666)
    {
        uint32 type_idx;
        LEVEL_DEFINITION_TABLE defs;
        objects = level_object_table();
        type_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, type_idx).classification) == 60)
            goto ordinary_hip;
    }
    master = actor->animation->master;
    if (master->flags & 0x2000000)
        clip = master->clips->single.data;
    else
        clip = master->clips->entries[87].data;
    if (clip[0] == 234)
    {
        clip += (uint32)clip[1] + ((uint32)clip[2] << 8);
    }
    if (track->clip == clip)
    {
        if (hip_override.cold)
        {
            uint32 idx;
            for (idx = 0; idx < 14; ++idx)
            {
                sint32 phase = (idx + 1) << 12;
                sint32 scaled_phase = ((sint32)(((sint64)phase * -1840700269LL) >> 32)) + phase;
                sint32 angle = scaled_phase >> 2;
                sint32 c = rcos(scaled_phase >> 3);
                hip_override.rows[idx + 1][0] = (sint8)(c / 4096);
                c = rcos(angle);
                hip_override.rows[idx + 1][1] = (sint8)(98 - c / 2048);
                c = rcos(angle);
                hip_override.rows[idx + 1][2] = (sint8)(25 - c / 1024);
            }
            hip_override.cold = 0;
        }
        if (frame_idx >= HIP_OVERRIDE_ROW_COUNT)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: hip override frame %u exceeds its 15 rows\n", frame_idx));
            abort();
        }
        return hip_override.rows[frame_idx];
    }
ordinary_hip:
{
    uint32 hip_offset = animation_file_offset(&track->src, (const uint8 *)hip, 0);
    if (frame_idx == 1 && !track->repeats)
        hip_offset += 4;
    else
        hip_offset += (frame_idx << 2) - 4;
    if (hip_offset > track->src.size)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: HAN hip row exceeds its native file buffer\n"));
        abort();
    }
    const uint8 *hip_row = track->src.data + hip_offset;
    animation_file_offset(&track->src, hip_row, 3);
    return (const sint8 *)hip_row;
}
}

typedef struct
{
    uint32 flags;
    uint32 center[4];
    MATRIX to_local;
    uint32 extent[4];
    uint32 payload;
} EMD_HOTBOX_FILE;

_Static_assert(sizeof(EMD_HOTBOX_FILE) == 72, "EMD hotbox extent");
_Static_assert(offsetof(EMD_HOTBOX_FILE, center) == 4 && offsetof(EMD_HOTBOX_FILE, to_local) == 20 && offsetof(EMD_HOTBOX_FILE, extent) == 52 && offsetof(EMD_HOTBOX_FILE, payload) == 68, "EMD hotbox fields");
_Static_assert(sizeof(ANIMATION_BONE_BOUNDS) == 32 && offsetof(ANIMATION_BONE_BOUNDS, max) == 16, "HMD bounds copy layout");

static uint8 *animation_res_span(const GAME_FILE_BUFFER *src, uint32 offset, uint32 bytes, uint32 alignment)
{
    if (!src || !src->data || src->size > src->capacity || offset > src->size || bytes > src->size - offset || !alignment || (alignment & (alignment - 1)) || ((uintptr)(src->data + offset) & (alignment - 1)))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: model record exceeds its native file buffer\n"));
        abort();
    }
    return src->data + offset;
}

ANIMATION_RESOURCE *animation_res_import(ANIMATION_RESOURCE **catalogue, const GAME_FILE_BUFFER *src, ANIMATION_RESOURCE_KIND kind)
{
    for (ANIMATION_RESOURCE *cached = *catalogue; cached; cached = cached->next)
    {
        if (cached->src.data == src->data && cached->kind == kind)
            return cached;
    }
    ANIMATION_RESOURCE *res = memory_alloc(sizeof(*res));
    *res = (ANIMATION_RESOURCE){.src = *src, .kind = kind};
    const uint8 *prefix = animation_res_span(src, 0, 4, 2);
    res->sector_id = (sint16)(uint16)(prefix[2] | (uint16)prefix[3] << 8);
    if (kind == ANIMATION_RESOURCE_HMD)
    {
        const HMD_HEADER *header = (const HMD_HEADER *)animation_res_span(src, 0, sizeof(*header), 4);
        if ((header->tag & 0xFF000000) != 0x48000000 || header->part_count < 0 || header->polygon_words > (src->size - sizeof(*header)) / 4u || (uint32)header->part_count > src->size / sizeof(HMD_PART_FILE) || (uint32)header->part_count > 0xFFFFFFFF / sizeof(*res->parts))
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: invalid native HMD hierarchy header\n"));
            abort();
        }
        res->part_count = header->part_count;
        res->parts = memory_alloc(sizeof(*res->parts) * (uint32)res->part_count);
        uint32 part_offset = sizeof(*header) + 4 * header->polygon_words;
        for (sint32 idx = 0; idx < res->part_count; ++idx)
        {
            const HMD_PART_FILE *part_file = (const HMD_PART_FILE *)animation_res_span(src, part_offset, sizeof(*part_file), 4);
            if (part_file->bytes < sizeof(*part_file) || part_file->bytes > src->size - part_offset || part_file->parent >= 0 && part_file->parent >= res->part_count)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: invalid native HMD part record\n"));
                abort();
            }
            ANIMATION_RESOURCE_PART *part = &res->parts[idx];
            *part = (ANIMATION_RESOURCE_PART){0};
            for (uint32 column = 0; column < 3; ++column)
            {
                for (uint32 row = 0; row < 3; ++row)
                {
                    part->bind_matrix.m[row][column] = part_file->basis_columns[3 * column + row];
                }
            }
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                part->bind_matrix.t[axis] = part_file->translation[axis];
            }
            part->parent_idx = part_file->parent;
            part->src = (GAME_FILE_BUFFER){src->data + part_offset, part_file->bytes, part_file->bytes};
            part->vertex_triplets = part_file->vertex_triplets;
            part->file_offset = part_offset;
            part_offset += part_file->bytes;
        }
        if (res->part_count > 0)
        {
            uint32 bytes = sizeof(*res->bone_bounds) * (uint32)res->part_count;
            const void *bounds = animation_res_span(src, header->bounds_offset, bytes, 4);
            res->bone_bounds = memory_alloc(bytes);
            memcpy(res->bone_bounds, bounds, bytes);
        }
    }
    else if (kind == ANIMATION_RESOURCE_GMD)
    {
        const sint16 *bounds = (const sint16 *)animation_res_span(src, 10, 12, 2);
        for (uint32 corner = 0; corner < 2; ++corner)
        {
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                res->bounds[corner].v[axis] = bounds[3 * corner + axis];
            }
        }
    }
    else if (kind == ANIMATION_RESOURCE_EMD)
    {
        const uint32 *header = (const uint32 *)animation_res_span(src, 0, 136, 4);
        uint32 sector_count = 0;
        while (sector_count < 32 && header[1 + sector_count] != 0xFFFFFFFF)
        {
            ++sector_count;
        }
        if (sector_count == 32)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: unterminated native EMD sector directory\n"));
            abort();
        }
        res->sector_count = sector_count;
        res->sectors = memory_alloc(sizeof(*res->sectors) * sector_count);
        for (uint32 idx = 0; idx < sector_count; ++idx)
        {
            uint32 sector_offset = header[1 + idx];
            if (!sector_offset)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: missing native EMD sector geometry\n"));
                abort();
            }
            const uint8 *sector_prefix = animation_res_span(src, sector_offset, 20, 2);
            const sint16 *bounds = (const sint16 *)(sector_prefix + 8);
            ANIMATION_RESOURCE_SECTOR *sector = &res->sectors[idx];
            sector->min.v[0] = bounds[0];
            sector->min.v[2] = bounds[1];
            sector->max.v[0] = bounds[2];
            sector->max.v[2] = bounds[3];
            sector->min.v[1] = bounds[4];
            sector->max.v[1] = bounds[5];
            sector->src = (GAME_FILE_BUFFER){src->data + sector_offset, src->size - sector_offset, src->size - sector_offset};
            sector->file_offset = sector_offset;
        }
        uint32 hotbox_offset = header[33];
        res->hotbox_kind = hotbox_offset == 0xFFFFFFFF ? ANIMATION_HOTBOX_SENTINEL : hotbox_offset != 0;
        if (res->hotbox_kind == ANIMATION_HOTBOX_TABLE)
        {
            const uint32 *hotbox_header = (const uint32 *)animation_res_span(src, hotbox_offset, sizeof(uint32), 4);
            uint32 hotbox_count = *hotbox_header;
            if (hotbox_count > (src->size - hotbox_offset - sizeof(uint32)) / sizeof(EMD_HOTBOX_FILE) || hotbox_count > 0xFFFFFFFF / sizeof(*res->hotboxes))
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: native EMD hotbox table exceeds file buffer\n"));
                abort();
            }
            res->hotbox_count = hotbox_count;
            /* retain a native address for a present empty table */
            res->hotboxes = memory_alloc(sizeof(*res->hotboxes) * (hotbox_count ? hotbox_count : 1));
            for (uint32 idx = 0; idx < hotbox_count; ++idx)
            {
                uint32 box_offset = hotbox_offset + sizeof(uint32) + idx * sizeof(EMD_HOTBOX_FILE);
                const EMD_HOTBOX_FILE *box_file = (const EMD_HOTBOX_FILE *)animation_res_span(src, box_offset, sizeof(*box_file), 4);
                COLLISION_HOTBOX *box = &res->hotboxes[idx];
                box->flags = box_file->flags;
                memcpy(box->center.u, box_file->center, sizeof(box->center.u));
                memcpy(&box->matrix, &box_file->to_local, sizeof(box->matrix));
                memcpy(box->extent.u, box_file->extent, sizeof(box->extent.u));
                box->payload = box_file->payload;
                box->res = res;
                box->file_offset = box_offset;
                box->camera_offset_valid = 0;
            }
        }
    }
    if (kind == ANIMATION_RESOURCE_EMD)
    {
        TERRAIN_LIGHT_TABLE *lights = memory_alloc(sizeof(*lights));
        terrain_light_table_decode(res, lights);
        texture_material_terrain(res);
    }
    res->next = *catalogue;
    *catalogue = res;
    return res;
}

ANIMATION_RESOURCE *level_model_find(const char *name, ANIMATION_RESOURCE_KIND kind)
{
    GAME_FILE_BUFFER src;
    if (hog_find_entry_buffer(&level_resource.models, name, &src) != 0)
        return NULL;
    return animation_res_import(&level_resource.native_models, &src, kind);
}

sint32 LevelGetHMDModel(const char *name, ANIMATION_RESOURCE **res_ret)
{
    GAME_FILE_BUFFER src;
    FUNCTION_MARKER(0x80017244, "SCUS_942.40");
    sint32 status = hog_find_entry_buffer(&level_resource.models, name, &src);
    if (!status)
        *res_ret = animation_res_import(&level_resource.native_models, &src, ANIMATION_RESOURCE_HMD);
    return status;
}

/* main 80116942: preserve the original signed read and low-halfword publication */
uint16 animation_prim_budget = 0;

static ANIMATION_REGISTER_RESULT EGSDisplayRegisterHMD(ANIMATION_RESOURCE *res)
{
    FUNCTION_MARKER(0x800CBBD8, "SCUS_942.40");
    sint32 part_count = res->part_count;
    const ANIMATION_RESOURCE_PART *part = res->parts;
    uint32 prims = 0;
    for (sint32 idx = 0; idx < part_count; ++idx)
    {
        prims += part->vertex_triplets;
        ++part;
    }
    if ((sint16)animation_prim_budget < (sint32)prims)
        animation_prim_budget = (uint16)prims;
    if (res->part_count != 15)
        return (ANIMATION_REGISTER_RESULT){.kind = ANIMATION_REGISTER_SCALAR, .value.scalar = 15};
    ANIMATION_BONE_BOUNDS *bounds = res->bone_bounds;
    bounds[13].min.v[1] = -51;
    bounds[13].max.v[1] = -10;
    bounds = res->bone_bounds;
    bounds[14].min.v[1] = -20;
    bounds[14].max.v[1] = 20;
    return (ANIMATION_REGISTER_RESULT){.kind = ANIMATION_REGISTER_BOUNDS, .value.bounds = bounds};
}

intptr EGSDisplayGetSectorRotBoxList(ANIMATION *anim, uint32 *count_ret, COLLISION_HOTBOX **boxes_ret)
{
    FUNCTION_MARKER(0x800CCA38, "SCUS_942.40");
    ANIMATION_RESOURCE *res = anim->master->res;
    intptr reply = -1;
    if (res && res->hotbox_kind)
    {
        reply = anim->flags[0] | (uint32)anim->flags[1] << 8 | (uint32)anim->flags[2] << 16 | (uint32)anim->flags[3] << 24;
        if (reply)
        {
            if (res->hotbox_kind != ANIMATION_HOTBOX_TABLE)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: native EMD has no usable hotbox table\n"));
                abort();
            }
            *count_ret = res->hotbox_count;
            *boxes_ret = res->hotboxes;
            return (intptr)res->hotboxes;
        }
    }
    *count_ret = 0;
    *boxes_ret = NULL;
    return reply;
}

sint32 EGSDisplayGetSectorBox(const ANIMATION_RESOURCE *res, ANIMATION_MASTER *master)
{
    FUNCTION_MARKER(0x800D2850, "SCUS_942.40");
    sint32 min_x = 100000, min_z = 100000, min_y = 100000;
    sint32 max_x = -100000, max_z = -100000, max_y = -100000;
    for (uint32 idx = 0; idx < res->sector_count; ++idx)
    {
        const ANIMATION_RESOURCE_SECTOR *sector = &res->sectors[idx];
        sint32 x = sector->min.v[0];
        sint32 z = sector->min.v[2];
        if (x < min_x)
            min_x = x;
        if (z < min_z)
            min_z = z;
        x = sector->max.v[0];
        z = sector->max.v[2];
        if (x > max_x)
            max_x = x;
        if (z > max_z)
            max_z = z;
        if (sector->min.v[1] < min_y)
            min_y = sector->min.v[1];
        if (sector->max.v[1] > max_y)
            max_y = sector->max.v[1];
    }
    master->bounds[0].vx = min_x;
    master->bounds[0].vy = min_y;
    master->bounds[0].vz = min_z;
    master->bounds[1].vx = max_x;
    master->bounds[1].vy = max_y;
    master->bounds[1].vz = max_z;
    return 0;
}

sint32 FixupEMDGameObject(ANIMATION_RESOURCE *res, ANIMATION *anim)
{
    FUNCTION_MARKER(0x80082234, "SCUS_942.40");
    if (res->sector_id != -1)
        res->sector_id = -1;
    return EGSDisplayGetSectorBox(res, anim->master);
}

sint32 EndFlash(ANIMATION *anim)
{
    FUNCTION_MARKER(0x800CCBE8, "SCUS_942.40");
    ANIMATION_LIGHTING *lighting = anim->lighting;
    lighting->colors = NULL;
    uint8 flags = anim->flags[2] & 0xEF;
    anim->flags[2] = flags;
    return flags;
}

const TIMER_CALLBACK EndFlash_timer = {.kind = TIMER_CALLBACK_ANIMATION, .function.animation = EndFlash};

intptr EGSAnimGunFlash(ANIMATION *anim, sint32 ticks)
{
    FUNCTION_MARKER(0x800CCC08, "SCUS_942.40");
    ANIMATION_LIGHTING *lighting = anim->lighting;
    intptr reply = (intptr)lighting->colors;
    if (!reply)
    {
        lighting->colors = animation_gunflash_colors;
        anim->flags[2] = (uint8)(anim->flags[2] | 0x10);
        if (ticks != 666)
            EGSDisplayQueueInterrupt(&EndFlash_timer, ticks, (uintptr)anim);
        ANIMATION_MASTER *master = anim->master;
        reply = (intptr)master;
        master->bounds[1].pad = 0x00304050;
    }
    return reply;
}

ANIMATION_MASTER *EGSAnimGunFlash2(ANIMATION *anim, sint32 ticks, uint32 colour)
{
    FUNCTION_MARKER(0x800CCC8C, "SCUS_942.40");
    EGSAnimGunFlash(anim, ticks);
    ANIMATION_MASTER *master = anim->master;
    master->bounds[1].pad = colour & 0xFFFFFF;
    return master;
}

sint32 animation_render_depth(const ANIMATION *anim)
{
    FUNCTION_MARKER(0x800D0028, "SCUS_942.40");
    // original sha256: e8e972754c38444761e45039cdf6951348186362f6b9230c40628f8f2dbf9385
    uint32 flags = view_at(0)->flags;
    sint32 bias = anim->depth_bias;
    if (flags & 0x40)
        return (sint16)(bias - 20);
    return bias;
}

struct ANIMATION_TERRAIN_RESOURCE
{
    ANIMATION_RESOURCE res;
    ANIMATION_RESOURCE_SECTOR sectors[32];
    TERRAIN_LIGHT_TABLE lights;
    COLLISION_HOTBOX *hotbox_storage;
    uint32 hotbox_capacity;
    STREAM_BUFFER pages[4];
    uint32 page_count;
    uint32 page_bytes;
};

static ANIMATION_TERRAIN_RESOURCE **terrain_resources;
static uint32 terrain_resource_count;

static void terrain_res_fail(const char *reason)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: native terrain resource: %s\n", reason));
    abort();
}

ANIMATION_TERRAIN_RESOURCE *animation_terrain_res_at(uint32 idx)
{
    if (idx >= terrain_resource_count)
    {
        if (idx == 0xFFFFFFFF || (uint64)(idx + 1u) * sizeof(*terrain_resources) > (size_t)-1)
            terrain_res_fail("resource slot extent overflows");
        uint32 count = idx + 1;
        void *slots = realloc(terrain_resources, (size_t)count * sizeof(*terrain_resources));
        if (!slots)
            terrain_res_fail("resource slot allocation failed");
        terrain_resources = slots;
        for (uint32 slot = terrain_resource_count; slot < count; ++slot)
        {
            ANIMATION_TERRAIN_RESOURCE *terrain = calloc(1, sizeof(*terrain));
            if (!terrain)
                terrain_res_fail("resource allocation failed");
            terrain->res.kind = ANIMATION_RESOURCE_EMD;
            terrain->res.terrain = terrain;
            terrain->res.sectors = terrain->sectors;
            terrain_resources[slot] = terrain;
        }
        terrain_resource_count = count;
    }
    return terrain_resources[idx];
}

ANIMATION_RESOURCE *animation_terrain_bind(ANIMATION_TERRAIN_RESOURCE *terrain, const STREAM_BUFFER *pages, uint32 page_count, uint32 page_bytes)
{
    if (!terrain || !pages || !page_count || page_count > 4 || !page_bytes || (page_bytes & 3) || (uint64)page_count * page_bytes > 0xFFFFFFFF)
        terrain_res_fail("invalid page mapping");
    for (uint32 idx = 0; idx < page_count; ++idx)
    {
        if (!pages[idx].data || pages[idx].capacity_bytes < page_bytes || ((uintptr)pages[idx].data & 3u))
            terrain_res_fail("invalid page buffer");
        terrain->pages[idx] = pages[idx];
    }
    terrain->page_count = page_count;
    terrain->page_bytes = page_bytes;
    terrain->res.src = (GAME_FILE_BUFFER){(uint8 *)pages[0].data, page_bytes, page_bytes};
    if (++terrain->res.geometry_version == 0)
    {
        terrain_res_fail("geometry version exhausted");
    }
    return &terrain->res;
}

GAME_FILE_BUFFER animation_res_file_span(const ANIMATION_RESOURCE *res, uint32 offset, uint32 bytes, uint32 alignment)
{
    if (!res || !alignment || (alignment & (alignment - 1)))
        terrain_res_fail("invalid file span");
    if (!res->terrain)
    {
        uint8 *start = animation_res_span(&res->src, offset, bytes, alignment);
        uint32 remaining = res->src.size - offset;
        return (GAME_FILE_BUFFER){start, remaining, remaining};
    }
    const ANIMATION_TERRAIN_RESOURCE *terrain = res->terrain;
    if (!terrain->page_bytes)
        terrain_res_fail("unbound resource pages");
    uint32 page = offset / terrain->page_bytes;
    uint32 page_offset = offset % terrain->page_bytes;
    if (page >= terrain->page_count)
        terrain_res_fail("file offset exceeds page mapping");
    uint8 *start = (uint8 *)terrain->pages[page].data + page_offset;
    uint32 remaining = terrain->page_bytes - page_offset;
    for (uint32 next = page + 1; next < terrain->page_count; ++next)
    {
        if (start + remaining != (uint8 *)terrain->pages[next].data)
            break;
        remaining += terrain->page_bytes;
    }
    if (bytes > remaining || ((uintptr)start & (alignment - 1)))
        terrain_res_fail("file span crosses noncontiguous pages");
    return (GAME_FILE_BUFFER){start, remaining, remaining};
}

uint32 animation_tex_metrics(const ANIMATION_RESOURCE *res, uint16 placement_ret[6])
{
    FUNCTION_MARKER(0x800CF5AC, "SCUS_942.40");
    uint32 polygons, poly_offset, tex_word, tpage = 0, clut_y = 0, next_page, next_clut_y, packed_uv;
    uint32 min_uv = 65535, max_uv = 0;
    uint16 layout[6];
    uint32 idx;
    uint32 count_offset = offsetof(GMD_FILE_HEADER, polygon_count);
    uint32 tex_offset = offsetof(GMD_FILE_POLYGON, uv0_texture);
    uint32 uv_offset = offsetof(GMD_FILE_POLYGON, uv1_uv2);
    const uint16 *poly_count = (const uint16 *)animation_res_file_span(res, count_offset, sizeof(uint16), 2).data;
    polygons = poly_count[0];
    poly_offset = sizeof(GMD_FILE_HEADER);
    do
    {
        const uint32 *poly_words = (const uint32 *)animation_res_file_span(res, poly_offset + tex_offset, sizeof(uint32), 4).data;
        tex_word = poly_words[0];
        next_page = tex_word >> 16 & 31;
        if ((next_page & 15) < 6)
            next_page += 6;
        if (tpage && tpage != next_page)
            return 1;
        tpage = next_page;
        next_clut_y = (tex_word >> 24 & 127) + 480;
        if (clut_y && clut_y != next_clut_y)
            return 2;
        clut_y = next_clut_y;
        packed_uv = tex_word & 65535;
        if (max_uv < packed_uv)
            max_uv = packed_uv;
        if (min_uv >= packed_uv)
            min_uv = packed_uv;
        poly_words = (const uint32 *)animation_res_file_span(res, poly_offset + uv_offset, sizeof(uint32), 4).data;
        packed_uv = poly_words[0] & 65535;
        if (max_uv < packed_uv)
            max_uv = packed_uv;
        if (min_uv >= packed_uv)
            min_uv = packed_uv;
        packed_uv = poly_words[0] >> 16;
        if (max_uv < packed_uv)
            max_uv = packed_uv;
        if (min_uv >= packed_uv)
            min_uv = packed_uv;
        polygons -= 1;
        poly_offset += sizeof(GMD_FILE_POLYGON);
    } while ((sint32)polygons > 0);
    layout[0] = (uint16)((tpage << 6) + ((min_uv & 255) >> 1));
    layout[1] = (uint16)((min_uv >> 8) + (tpage >= 16 ? 256 : 0));
    layout[2] = (uint16)(((max_uv & 255) - (min_uv & 255) + 1) >> 1);
    layout[3] = (uint16)((max_uv >> 8) - (min_uv >> 8) + 1);
    layout[4] = 768;
    layout[5] = (uint16)clut_y;
    for (idx = 0; idx < 6; ++idx)
    {
        placement_ret[idx] = layout[idx];
    }
    return 0;
}

void animation_tex_filter(ANIMATION_RESOURCE *res)
{
    if (!res || res->kind != ANIMATION_RESOURCE_GMD)
    {
        return;
    }
    const GMD_FILE_HEADER *header = (const GMD_FILE_HEADER *)animation_res_file_span(res, 0, sizeof(*header), 4).data;
    uint16 placement[6];
    if (!header->polygon_count || animation_tex_metrics(res, placement))
    {
        return;
    }
    const GMD_FILE_POLYGON *polygons = (const GMD_FILE_POLYGON *)animation_res_file_span(res, sizeof(*header), header->polygon_count * sizeof(*polygons), 4).data;
    if (!(polygons[0].uv0_texture & 0x00800000))
    {
        return;
    }
    uint32 page = polygons[0].uv0_texture >> 16 & 31;
    if ((page & 15) < 6)
    {
        page += 6;
    }
    uint32 u = (placement[0] - (page & 15) * 64u) * 2u;
    uint32 v = placement[1] - (page >= 16 ? 256u : 0u);
    uint32 width = placement[2] * 2u, height = placement[3];
    if (!width || !height || u + width > 256 || v + height > 256 || u > 255 || v > 255)
    {
        return;
    }
    // the glass shard image supplies the bounds; reject UVs outside that image
    for (uint32 face = 0; face < header->polygon_count; ++face)
    {
        if (!(polygons[face].uv0_texture & 0x00800000))
        {
            return;
        }
        uint16 uv[3] = {(uint16)polygons[face].uv0_texture, (uint16)polygons[face].uv1_uv2, (uint16)(polygons[face].uv1_uv2 >> 16)};
        for (uint32 corner = 0; corner < 3; ++corner)
        {
            uint32 x = uv[corner] & 255, y = uv[corner] >> 8;
            if (x < u || x >= u + width || y < v || y >= v + height)
            {
                return;
            }
        }
    }
    uint16 origin = (uint16)(u | v << 8), size = (uint16)((width - 1) | (height - 1) << 8);
    if (res->image_origin != origin || res->image_size != size)
    {
        res->image_origin = origin;
        res->image_size = size;
        ++res->geometry_version;
    }
}

void animation_terrain_decode(ANIMATION_TERRAIN_RESOURCE *terrain)
{
    if (!terrain)
        terrain_res_fail("missing resource owner");
    ANIMATION_RESOURCE *res = &terrain->res;
    GAME_FILE_BUFFER directory_span = animation_res_file_span(res, 0, 136, 4);
    const uint32 *directory = (const uint32 *)directory_span.data;
    res->sector_id = (sint16)(uint16)(directory[0] >> 16);
    uint32 sector_count = 0;
    while (sector_count < 32 && directory[1 + sector_count] != 0xFFFFFFFF)
    {
        ++sector_count;
    }
    if (sector_count == 32 && directory[33] != 0xFFFFFFFF)
        terrain_res_fail("unterminated geometry directory");
    res->sector_count = sector_count;
    for (uint32 idx = 0; idx < sector_count; ++idx)
    {
        uint32 sector_offset = directory[1 + idx];
        if (!sector_offset)
            terrain_res_fail("missing sector geometry");
        GAME_FILE_BUFFER sector_source = animation_res_file_span(res, sector_offset, 0, 2);
        uint8 sector_header[20];
        sint16 bounds[6];
        animation_res_file_read(res, sector_offset, sector_header, sizeof(sector_header));
        memcpy(bounds, sector_header + 8, sizeof(bounds));
        ANIMATION_RESOURCE_SECTOR *sector = &terrain->sectors[idx];
        sector->min.v[0] = bounds[0];
        sector->min.v[2] = bounds[1];
        sector->max.v[0] = bounds[2];
        sector->max.v[2] = bounds[3];
        sector->min.v[1] = bounds[4];
        sector->max.v[1] = bounds[5];
        sector->src = sector_source;
        sector->file_offset = sector_offset;
    }
    uint32 hotbox_offset = directory[33];
    res->hotbox_kind = hotbox_offset == 0xFFFFFFFF ? ANIMATION_HOTBOX_SENTINEL : hotbox_offset != 0;
    res->hotbox_count = 0;
    res->hotboxes = NULL;
    if (res->hotbox_kind == ANIMATION_HOTBOX_TABLE)
    {
        GAME_FILE_BUFFER hotbox_header = animation_res_file_span(res, hotbox_offset, 4, 4);
        uint32 hotbox_count = *(const uint32 *)hotbox_header.data;
        uint32 file_bytes = terrain->page_bytes * terrain->page_count;
        if (hotbox_offset > file_bytes - 4 || hotbox_count > (file_bytes - hotbox_offset - 4u) / sizeof(EMD_HOTBOX_FILE) || (uint64)(hotbox_count ? hotbox_count : 1u) * sizeof(*res->hotboxes) > (size_t)-1)
            terrain_res_fail("hotbox table exceeds file pages");
        uint32 required = hotbox_count ? hotbox_count : 1;
        if (required > terrain->hotbox_capacity)
        {
            void *hotboxes = realloc(terrain->hotbox_storage, (size_t)required * sizeof(*terrain->hotbox_storage));
            if (!hotboxes)
                terrain_res_fail("hotbox allocation failed");
            terrain->hotbox_storage = hotboxes;
            terrain->hotbox_capacity = required;
        }
        res->hotbox_count = hotbox_count;
        res->hotboxes = terrain->hotbox_storage;
        for (uint32 idx = 0; idx < hotbox_count; ++idx)
        {
            uint32 box_offset = hotbox_offset + 4 + idx * sizeof(EMD_HOTBOX_FILE);
            EMD_HOTBOX_FILE box_file;
            animation_res_file_span(res, box_offset, 0, 4);
            animation_res_file_read(res, box_offset, &box_file, sizeof(box_file));
            const EMD_HOTBOX_FILE *input = &box_file;
            COLLISION_HOTBOX *box = &res->hotboxes[idx];
            box->flags = input->flags;
            memcpy(box->center.u, input->center, sizeof(box->center.u));
            memcpy(&box->matrix, &input->to_local, sizeof(box->matrix));
            memcpy(box->extent.u, input->extent, sizeof(box->extent.u));
            box->payload = input->payload;
            box->res = res;
            box->file_offset = box_offset;
            box->camera_offset_valid = 0;
        }
    }
    terrain_light_table_decode(res, &terrain->lights);
    texture_material_terrain(res);
}

void animation_terrain_res_release(void)
{
    hd_scene_release();
    for (uint32 idx = 0; idx < terrain_resource_count; ++idx)
    {
        free(terrain_resources[idx]->hotbox_storage);
        free(terrain_resources[idx]);
    }
    free(terrain_resources);
    terrain_resources = NULL;
    terrain_resource_count = 0;
}

void animation_res_file_read(const ANIMATION_RESOURCE *res, uint32 offset, void *dst, uint32 bytes)
{
    if (!res || !dst && bytes)
        terrain_res_fail("missing file read output");
    uint32 file_bytes = animation_res_file_size(res);
    if (offset > file_bytes || bytes > file_bytes - offset)
        terrain_res_fail("file read exceeds source extent");
    uint8 *cursor = dst;
    while (bytes)
    {
        GAME_FILE_BUFFER span = animation_res_file_span(res, offset, 0, 1);
        uint32 chunk = bytes < span.size ? bytes : span.size;
        memcpy(cursor, span.data, chunk);
        cursor += chunk;
        offset += chunk;
        bytes -= chunk;
    }
}

uint32 animation_res_file_size(const ANIMATION_RESOURCE *res)
{
    if (!res)
        terrain_res_fail("missing file resource");
    if (res->terrain)
        return res->terrain->page_count * res->terrain->page_bytes;
    if (!res->src.data || res->src.size > res->src.capacity)
        terrain_res_fail("invalid file resource extent");
    return res->src.size;
}

static sint32 movable(sint32 id)
{
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x80016A14, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    if (!actor)
        return 0;
    return actor->movement != NULL;
}

#include "emd.h"

static sint32 FriendlyGobjUnNegateFaceListYs(GAME_OBJECT *actor);

static struct
{
    ANIMATION_FACE faces[COLLISION_FAKE_FACE_COUNT];
    SVECTOR vertices[COLLISION_FAKE_FACE_COUNT][4];
    uint32 allocated;
} fake_face_pool;

static ANIMATION_FACE animation_face_pool[ANIMATION_FACE_POOL_COUNT];
ANIMATION_FACE *animation_face_free;

static struct
{
    sint32 count;
    SVECTOR *vertices[400];
} face_flip_cache;

static void EGSFaceListInit(ANIMATION_FACE *faces, sint16 count)
{
    FUNCTION_MARKER(0x800CC678, "SCUS_942.40");
    ANIMATION_FACE *face = faces;
    for (sint32 idx = 0; idx < count; ++idx)
    {
        face->polygon.vertices = face->vertices;
        face->next = idx < count - 1 ? face + 1 : NULL;
        ++face;
    }
}

void EGSFastInitFaceList(void)
{
    FUNCTION_MARKER(0x800CC700, "SCUS_942.40");
    animation_face_free = animation_face_pool;
    EGSFaceListInit(animation_face_pool, ANIMATION_FACE_POOL_COUNT);
}

static sint32 animation_flip_faces(ANIMATION *anim, uint8 restore)
{
    ANIMATION_FACE *face = anim->faces;
    uint32 reply = 1;
    if (restore == 1)
    {
        sint32 count = face_flip_cache.count;
        uint32 idx = 0;
        if (count > 0)
        {
            do
            {
                SVECTOR *vertex = face_flip_cache.vertices[idx];
                uint32 y = (uint16)vertex->vy;
                ++idx;
                vertex->vy = (sint16)(uint16)(0 - y);
            } while ((sint32)idx < count);
            reply = 0;
        }
        face_flip_cache.count = 0;
        while (face)
        {
            SVECTOR *normal = face->polygon.normal;
            reply = -((uint16)normal->vy);
            normal->vy = (sint16)(uint16)reply;
            face = face->next;
        }
    }
    else
    {
        while (face)
        {
            sint32 vertex_count = face->polygon.vertex_count;
            uint32 idx = 0;
            if (vertex_count > 0)
            {
                do
                {
                    sint32 cached_count = face_flip_cache.count;
                    SVECTOR *vertex = face->polygon.vertices[idx];
                    uint32 slot = 0;
                    uint32 append = 1;
                    if (cached_count > 0)
                    {
                        do
                        {
                            if (face_flip_cache.vertices[slot] == vertex)
                                break;
                            ++slot;
                        } while ((sint32)slot < cached_count);
                        cached_count = face_flip_cache.count;
                        if ((sint32)slot < cached_count)
                            append = 0;
                    }
                    if (append)
                    {
                        uint32 used = face_flip_cache.count;
                        reply = used + 1;
                        if ((sint32)used >= 400)
                            return (sint32)reply;
                        face_flip_cache.count = reply;
                        {
                            vertex->vy = (sint16)(uint16)(0 - (uint32)((uint16)vertex->vy));
                        }
                        face_flip_cache.vertices[used] = vertex;
                    }
                    ++idx;
                } while ((sint32)idx < vertex_count);
            }
            {
                SVECTOR *normal = face->polygon.normal;
                reply = -((uint16)normal->vy);
                normal->vy = (sint16)(uint16)reply;
            }
            face = face->next;
        }
    }
    return (sint32)reply;
}

static sint32 animation_flip_actor_faces(GAME_OBJECT *actor, uint8 restore)
{
    FUNCTION_MARKER(0x80087FE4, "SCUS_942.40");
    return animation_flip_faces(actor->animation, restore);
}

sint32 actor_polygon_point(GAME_OBJECT *actor, const VEC3 *origin, VEC3 *pos, VEC3 *normal)
{
    ANIMATION_FACE *face, *sel;
    const SVECTOR *vertex, *face_n;
    uint32 face_count = 0, idx, tag, accepted = 0, blend;
    uint32 dx, dy, dz;
    sint32 start_idx, step_x, step_y, step_z;
    FUNCTION_MARKER(0x800340AC, "SCUS_942.40");
    face = actor->animation->faces;
    while (face)
    {
        face = face->next;
        ++face_count;
    }
    if (!face_count)
        return 0;
    start_idx = randPSX() % (sint32)face_count;
    face = actor->animation->faces;
    for (idx = 0; (sint32)idx < start_idx; ++idx)
    {
        face = face->next;
    }
    sel = face;
    if (origin)
    {
        do
        {
            tag = 0;
            /* triangle record+15 carries the original low-bit tag */
            if (face->polygon.vertex_count == 4)
            {
                const COLLISION_FACE_METADATA *metadata = &face->polygon.metadata;
                /* sf-synthetic-face-primitive-prefix repair */
                if (metadata->present && !(metadata->descriptor >> 24 & 64))
                    tag = metadata->descriptor & 0x7FFFFFFF;
            }
            if (tag)
            {
                vertex = face->polygon.vertices[0];
                dx = vertex->vx;
                face_n = face->polygon.normal;
                dx -= origin->u[0];
                dy = vertex->vy;
                dy = 0 - dy - origin->u[1];
                dz = vertex->vz;
                dz -= origin->u[2];
                if ((sint32)(face_n->vx * dx - face_n->vy * dy + face_n->vz * dz) <= 0)
                {
                    accepted = 1;
                    sel = face;
                }
            }
            face = face->next;
            if (!face)
                face = actor->animation->faces;
        } while (!accepted && face && face != sel);
    }
    else
        accepted = 1;
    if (accepted != 1)
        return (sint32)accepted;
    pos->u[0] = sel->polygon.vertices[0]->vx;
    pos->u[1] = sel->polygon.vertices[0]->vy;
    pos->u[2] = sel->polygon.vertices[0]->vz;
    idx = 1;
    if ((sint32)sel->polygon.vertex_count > 1)
    {
        do
        {
            vertex = sel->polygon.vertices[idx];
            dx = vertex->vx - pos->u[0];
            vertex = sel->polygon.vertices[idx];
            dy = vertex->vy - pos->u[1];
            vertex = sel->polygon.vertices[idx];
            dz = vertex->vz - pos->u[2];
            blend = randPSX() & 4095;
            step_x = EGSMathFIXMul((sint32)dx, (sint32)blend);
            step_y = EGSMathFIXMul((sint32)dy, (sint32)blend);
            step_z = EGSMathFIXMul((sint32)dz, (sint32)blend);
            pos->u[0] += step_x;
            pos->u[1] += step_y;
            ++idx;
            pos->u[2] += step_z;
        } while ((sint32)idx < (sint32)sel->polygon.vertex_count);
    }
    pos->u[1] = 0 - pos->u[1];
    normal->u[0] = sel->polygon.normal->vx;
    normal->u[1] = -sel->polygon.normal->vy;
    normal->u[2] = sel->polygon.normal->vz;
    return (sint32)accepted;
}

void collision_fake_faces_init(void)
{
    uint32 idx;
    ANIMATION_FACE *face;
    FUNCTION_MARKER(0x80087DA0, "SCUS_942.40");
    for (idx = 0; idx < COLLISION_FAKE_FACE_COUNT; ++idx)
    {
        face = &fake_face_pool.faces[idx];
        face->polygon.vertex_count = 0;
        face->polygon.vertices = face->vertices;
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            SVECTOR *vertex = &fake_face_pool.vertices[idx][corner];
            face->vertices[corner] = vertex;
            vertex->vx = 0;
            vertex->vy = 0;
            vertex->vz = 0;
        }
        face->polygon.normal = &face->polygon.normal_storage;
        face->polygon.normal_storage.vx = 0;
        face->polygon.normal_storage.vy = 0;
        face->polygon.normal_storage.vz = 0;
        face->polygon.metadata = (COLLISION_FACE_METADATA){0};
        face->prev = NULL;
        face->next = NULL;
    }
    CollisionClearFakeFaces();
}

void CollisionClearFakeFaces(void)
{
    FUNCTION_MARKER(0x80087E64, "SCUS_942.40");
    fake_face_pool.allocated = 0;
}

uint32 CollisionGobjAddFakeFace(GAME_OBJECT *actor, const COLLISION_FAKE_QUAD *quad)
{
    uint32 allocated = fake_face_pool.allocated;
    ANIMATION_FACE *face, *prev_head;
    ANIMATION *anim;
    uint32 normal_z, count;
    FUNCTION_MARKER(0x80087E74, "SCUS_942.40");
    if ((sint32)allocated >= COLLISION_FAKE_FACE_COUNT)
        return 0;
    face = &fake_face_pool.faces[allocated];
    face->polygon.vertex_count = 4;
    for (uint32 idx = 0; idx < 4; ++idx)
    {
        SVECTOR *vertex = face->polygon.vertices[idx];
        vertex->vx = (sint16)(uint16)quad->vertices[idx].u[0];
        vertex = face->polygon.vertices[idx];
        vertex->vy = (sint16)(uint16)quad->vertices[idx].u[1];
        vertex = face->polygon.vertices[idx];
        vertex->vz = (sint16)(uint16)quad->vertices[idx].u[2];
    }
    face->polygon.normal_storage.vx = (sint16)(uint16)quad->normal.u[0];
    face->polygon.normal_storage.vy = (sint16)(uint16)quad->normal.u[1];
    normal_z = quad->normal.u[2];
    face->polygon.normal = &face->polygon.normal_storage;
    face->polygon.normal_storage.vz = (sint16)(uint16)normal_z;
    face->polygon.metadata = (COLLISION_FACE_METADATA){0};
    face->polygon.normal_storage.pad = 0;
    face->polygon.normal_storage.pad = (sint16)(uint16)((uint16)face->polygon.normal_storage.pad | 0x8000u);
    face->prev = NULL;
    face->next = actor->animation->faces;
    anim = actor->animation;
    anim->faces = face;
    prev_head = face->next;
    if (prev_head)
        prev_head->prev = face;
    count = fake_face_pool.allocated + 1;
    fake_face_pool.allocated = count;
    return count;
}

static sint32 FriendlyGobjNegateFaceListYs(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8008B378, "SCUS_942.40");
    return animation_flip_actor_faces(actor, 0);
}

sint32 FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8 update)
{
    FUNCTION_MARKER(0x8008B4E0, "SCUS_942.40");
    GAME_OBJECT *actor = player_actor;
    uint32 present;
    if (actor)
    {
        FriendlyGobjNegateFaceListYs(actor);
        if (update)
            FriendlyGobjCollectGameObjectBoxFaces(player_actor);
    }
    present = camera_face_animation.faces != NULL;
    if (present)
        return animation_flip_faces(&camera_face_animation, 0);
    return present;
}

sint32 FriendlyRevertPlayerAndCameraFaceListsAfterUse(void)
{
    FUNCTION_MARKER(0x8008B564, "SCUS_942.40");
    GAME_OBJECT *actor = player_actor;
    uint32 present;
    if (actor)
        FriendlyGobjUnNegateFaceListYs(actor);
    present = camera_face_animation.faces != NULL;
    if (present)
        return animation_flip_faces(&camera_face_animation, 1);
    return present;
}

static sint32 FriendlyGobjUnNegateFaceListYs(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8008B3B4, "SCUS_942.40");
    return animation_flip_actor_faces(actor, 1);
}
