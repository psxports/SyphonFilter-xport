#include "game.h"

#include "collision.h"

#include "geometry.h"

#include "render.h"
#include "events.h"

typedef struct
{
    SVECTOR vertices[8];
    ANIMATION_FACE faces[3][2];
} ACTOR_COLLISION_BOX;

static ACTOR_COLLISION_BOX collision_boxes[COLLISION_BOX_COUNT];

/* main 800122f0..8001231f: temporary actor bounds */
static const VECTOR collision_actor_bounds[2] = {
    {.vx = -24, .vy = -100, .vz = -24, .pad = 0},
    {.vx = 24,  .vy = 100,  .vz = 24,  .pad = 0},
};

static const VEC4 collision_push_default = {
    .u = {0, 0, 0, 0}
};

void FriendlyInit(void)
{
    uint32 box_idx, axis, side;
    SVECTOR *vertices, *v0, *v1, *v2, *v3;
    ANIMATION_FACE *face;
    FUNCTION_MARKER(0x80087B10, "SCUS_942.40");
    for (box_idx = 0; box_idx < COLLISION_BOX_COUNT; ++box_idx)
    {
        vertices = collision_boxes[box_idx].vertices;
        for (axis = 0; axis < 3; ++axis)
        {
            for (side = 0; side < 2; ++side)
            {
                if (axis == 0)
                {
                    v0 = vertices + 4 * side;
                    v1 = v0 + 1;
                    v2 = v0 + 3;
                    v3 = v0 + 2;
                }
                else if (axis == 1)
                {
                    v0 = vertices + 2 * side;
                    v1 = vertices + 4 + 2 * side;
                    v2 = v1 + 1;
                    v3 = v0 + 1;
                }
                else
                {
                    v0 = vertices + side;
                    v1 = vertices + 2 + side;
                    v2 = vertices + 6 + side;
                    v3 = vertices + 4 + side;
                }
                face = &collision_boxes[box_idx].faces[axis][side];
                face->polygon.vertex_count = 4;
                face->polygon.vertices = face->vertices;
                face->vertices[0] = v0;
                face->vertices[1] = side ? v3 : v1;
                face->vertices[2] = v2;
                face->vertices[3] = side ? v1 : v3;
                face->polygon.metadata = (COLLISION_FACE_METADATA){0};
                face->polygon.normal = &face->polygon.normal_storage;
            }
        }
    }
    collision_fake_faces_init();
}

static sint32 AddFaceToFaceList(GAME_OBJECT *actor, ANIMATION_FACE *face)
{
    ANIMATION_FACE *head;
    FUNCTION_MARKER(0x800791E8, "SCUS_942.40");
    face->prev = NULL;
    face->next = actor->animation->faces;
    actor->animation->faces = face;
    head = face->next;
    if (head)
        head->prev = face;
    return 1;
}

uint32 iCobjHandleCollisionBox_RegisterBox(GAME_OBJECT *actor, GAME_OBJECT *receiver, sint32 slot, uint8 notify)
{
    VEC4 bounds[2];
    VEC3 pos, offsets[2][3], origin, edges[3];
    VEC3 basis[3];
    ANIMATION_MASTER *master;
    ACTOR_COLLISION_BOX *box;
    SVECTOR *vertex, *dst, *n;
    sint16 *coord;
    uint32 face_axis, axis, side, x_side, y_side, z_side, component, min_y, n_coord, face_flags;
    FUNCTION_MARKER(0x80079228, "SCUS_942.40");
    /* sf-collision-box-slot-domain repair */
    if ((uint32)slot >= COLLISION_BOX_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: collision box slot %d exceeds %d slots\n", slot, COLLISION_BOX_COUNT));
        abort();
    }
    master = actor->animation->master;
    bounds[0].u[0] = master->bounds[0].vx;
    bounds[0].u[1] = master->bounds[0].vy;
    bounds[0].u[2] = master->bounds[0].vz;
    bounds[0].u[3] = master->bounds[0].pad;
    bounds[1].u[0] = master->bounds[1].vx;
    bounds[1].u[1] = master->bounds[1].vy;
    bounds[1].u[2] = master->bounds[1].vz;
    bounds[1].u[3] = master->bounds[1].pad;
    min_y = bounds[0].u[1];
    bounds[0].u[1] = 0 - bounds[1].u[1];
    bounds[1].u[1] = 0 - min_y;
    basis[0].v[0] = actor->animation->frame->world.m[0][0];
    basis[1].v[0] = (sint16)(0u - (uint16)actor->animation->frame->world.m[0][1]);
    basis[2].v[0] = actor->animation->frame->world.m[0][2];
    basis[0].v[1] = (sint16)(0u - (uint16)actor->animation->frame->world.m[1][0]);
    basis[1].v[1] = actor->animation->frame->world.m[1][1];
    basis[2].v[1] = (sint16)(0u - (uint16)actor->animation->frame->world.m[1][2]);
    basis[0].v[2] = actor->animation->frame->world.m[2][0];
    basis[1].v[2] = (sint16)(0u - (uint16)actor->animation->frame->world.m[2][1]);
    basis[2].v[2] = actor->animation->frame->world.m[2][2];
    pos.u[0] = actor->animation->frame->world.t[0];
    pos.u[1] = 0u - actor->animation->frame->world.t[1];
    pos.u[2] = actor->animation->frame->world.t[2];
    for (side = 0; side < 2; ++side)
    {
        for (axis = 0; axis < 3; ++axis)
        {
            for (component = 0; component < 3; ++component)
            {
                offsets[side][axis].u[component] = EGSMathFIXMul(basis[axis].v[component], (sint32)bounds[side].u[axis]);
            }
        }
    }
    for (component = 0; component < 3; ++component)
    {
        origin.u[component] = pos.u[component] + offsets[0][0].u[component] + offsets[0][1].u[component] + offsets[0][2].u[component];
        for (axis = 0; axis < 3; ++axis)
        {
            edges[axis].u[component] = offsets[1][axis].u[component] - offsets[0][axis].u[component];
        }
    }
    box = &collision_boxes[(uint32)slot];
    for (x_side = 0; x_side < 2; ++x_side)
    {
        for (y_side = 0; y_side < 2; ++y_side)
        {
            for (z_side = 0; z_side < 2; ++z_side)
            {
                vertex = &box->vertices[4 * x_side + 2 * y_side + z_side];
                for (component = 0; component < 3; ++component)
                {
                    coord = component == 0 ? &vertex->vx : component == 1 ? &vertex->vy : &vertex->vz;
                    *coord = (sint16)(uint16)origin.u[component];
                }
                if (x_side == 1)
                {
                    dst = &box->vertices[4 + 2 * y_side + z_side];
                    for (component = 0; component < 3; ++component)
                    {
                        coord = component == 0 ? &dst->vx : component == 1 ? &dst->vy : &dst->vz;
                        *coord = (sint16)(uint16)((uint16)*coord + edges[0].u[component]);
                    }
                }
                if (y_side == 1)
                {
                    dst = &box->vertices[4 * x_side + 2 + z_side];
                    for (component = 0; component < 3; ++component)
                    {
                        coord = component == 0 ? &dst->vx : component == 1 ? &dst->vy : &dst->vz;
                        *coord = (sint16)(uint16)((uint16)*coord + edges[1].u[component]);
                    }
                }
                if (z_side == 1)
                {
                    dst = &box->vertices[4 * x_side + 2 * y_side + 1];
                    for (component = 0; component < 3; ++component)
                    {
                        coord = component == 0 ? &dst->vx : component == 1 ? &dst->vy : &dst->vz;
                        *coord = (sint16)(uint16)((uint16)*coord + edges[2].u[component]);
                    }
                }
            }
        }
    }
    for (axis = 0; axis < 3; ++axis)
    {
        for (side = 0; side < 2; ++side)
        {
            n = &box->faces[axis][side].polygon.normal_storage;
            for (component = 0; component < 3; ++component)
            {
                n_coord = basis[axis].v[component];
                if (!side)
                    n_coord = 0 - n_coord;
                coord = component == 0 ? &n->vx : component == 1 ? &n->vy : &n->vz;
                *coord = (sint16)(uint16)n_coord;
            }
            n->pad = 0;
            face_flags = (uint16)n->pad & 0xC00F;
            face_flags |= (actor->identity + 1 & 0x3FFu) << 4;
            n->pad = (sint16)(uint16)face_flags;
            face_flags = (uint16)n->pad;
            if (notify)
                face_flags |= 1 << 14;
            else
                face_flags &= ~(1 << 14);
            n->pad = (sint16)(uint16)face_flags;
        }
    }
    for (face_axis = 0; face_axis < 3; ++face_axis)
    {
        for (side = 0; side < 2; ++side)
        {
            box->faces[face_axis][side].polygon.metadata = (COLLISION_FACE_METADATA){0};
            AddFaceToFaceList(receiver, &box->faces[face_axis][side]);
        }
    }
    return 1;
}

static void GobjCollideLoop(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80079AFC, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    LIST_NODE *node = view_at(0)->scene;
    ANIMATION *anim = actor->animation;
    VEC4 model_pos, origin;
    VEC3 other_pos;
    COLLISION_PROJECTION hit;
    ANIMATION_BOX box;
    VECTOR saved_bounds[2], actor_bounds[2];
    VEC4 push;
    uint32 matrix_words[4];
    ACTOR_MOVEMENT *movement, *other_movement;
    FRAME *frame;
    GAME_OBJECT *other;
    uint32 flags, box_count = 0, forward_x, forward_y, forward_z;
    ANIMATION *other_anim;
    ANIMATION_MASTER *master;
    uint32 idx, chunk, ox, oy, oz;
    uint32 min_x, min_z, max_x, max_z, weapon_id, weapon_y, packed_id, type_idx, move_coord;
    sint32 id, kind, padding, distance;
    bool character, expanded;
    SetGeomScreen(50);
    model_pos.u[0] = actor->animation->frame->world.t[0];
    model_pos.u[1] = actor->animation->frame->world.t[1];
    model_pos.u[2] = actor->animation->frame->world.t[2];
    model_pos.u[1] = 0 - model_pos.u[1];
    movement = actor->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        origin.u[idx] = movement->bounds[0].u[idx];
    }
    frame = anim->frame;
    for (chunk = 0; chunk < 2; ++chunk)
    {
        for (idx = 0; idx < 4; ++idx)
        {
            memcpy(&matrix_words[idx], (const uint8 *)&frame->world + chunk * 16 + idx * 4, sizeof(matrix_words[idx]));
        }
        memcpy((uint8 *)&render_matrices.query_frame.world + chunk * 16, matrix_words, sizeof(matrix_words));
    }
    render_matrices.query_frame.world.t[1] = 0 - 17u - origin.u[1];
    view_set_alternate_matrix(&render_matrices.query_frame.world);
    ox = render_matrices.query_frame.world.t[0];
    oy = render_matrices.query_frame.world.t[1];
    oz = render_matrices.query_frame.world.t[2];
    collision_results.ray[0].u[0] = ox;
    collision_results.ray[0].u[2] = oz;
    forward_x = render_matrices.query_frame.world.m[0][2];
    forward_y = render_matrices.query_frame.world.m[1][2];
    forward_z = render_matrices.query_frame.world.m[2][2];
    render_matrices.selected_projection = &render_matrices.projection;
    collision_results.ray[0].u[1] = oy;
    collision_results.ray[0].u[1] = 0 - oy;
    collision_results.ray[1].u[1] = forward_y;
    collision_results.ray[1].u[0] = forward_x;
    collision_results.ray[1].u[2] = forward_z;
    collision_results.ray[1].u[1] = 0 - forward_y;
    while (node)
    {
        other_anim = node->value;
        flags = other_anim->flags[3];
        master = other_anim->master;
        if (other_anim == anim || !(flags & 6))
            goto next_node;
        if (master->box.invalid == 0xFFFFFFFF)
            InitBxv(master);
        other_pos.u[0] = other_anim->frame->world.t[0];
        other_pos.u[1] = other_anim->frame->world.t[1];
        other_pos.u[2] = other_anim->frame->world.t[2];
        other_pos.u[1] = 0 - other_pos.u[1];
        distance = GameSysFuzzyDistPt2Pt(&origin.xyz, &other_pos);
        if (master->box.vertices[0].pad < distance)
            goto next_node;
        if (flags & 2)
        {
            other = level_object_at((uint16)other_anim->sort_mode & 0x3FF)->actor;
            character = (uint32)other->runtime_flags[2] - 1 < 2;
            expanded = (uint32)other->runtime_flags[2] == 14;
            if ((sint32)box_count >= 10)
                EGSDebugAssert(1, NULL, diagnostic_file_gtegeo, 683);
            if (expanded)
            {
                max_x = master->bounds[1].vx;
                max_z = master->bounds[1].vz;
                master->bounds[1].vx = max_x + 16;
                min_x = master->bounds[0].vx;
                master->bounds[1].vz = max_z + 16;
                min_z = master->bounds[0].vz;
                master->bounds[0].vx = min_x - 16;
                master->bounds[0].vz = min_z - 16;
            }
            else if (character)
            {
                id = other->identity;
                weapon_id = (uint8)level_object_at(id)->flags;
                ANIMATION_MASTER *weapon = weapon_model(weapon_id);
                for (idx = 0; idx < 2; ++idx)
                {
                    actor_bounds[idx] = collision_actor_bounds[idx];
                }
                for (idx = 0; idx < 2; ++idx)
                {
                    saved_bounds[idx] = master->bounds[idx];
                }
                for (idx = 0; idx < 2; ++idx)
                {
                    master->bounds[idx] = actor_bounds[idx];
                }
                if (weapon && (other->character_animation->flags[0] & 0x100 || ((sint16)level_metadata.selected_level) == 4))
                {
                    if (!(weapon->flags & 0x04000000))
                        EGSDebugAssert(1, NULL, diagnostic_file_gtegeo, 711);
                    weapon_y = weapon->res->bounds[1].v[1];
                    master->bounds[1].vz = weapon_y + 16;
                }
            }
            iCobjHandleCollisionBox_RegisterBox(other, actor, (sint32)box_count, (uint8)(flags & 4));
            box_count += 1;
            if (expanded)
            {
                max_x = master->bounds[1].vx;
                max_z = master->bounds[1].vz;
                master->bounds[1].vx = max_x - 16;
                min_x = master->bounds[0].vx;
                master->bounds[1].vz = max_z - 16;
                min_z = master->bounds[0].vz;
                master->bounds[0].vx = min_x + 16;
                master->bounds[0].vz = min_z + 16;
            }
            else if (character)
            {
                for (idx = 0; idx < 2; ++idx)
                {
                    master->bounds[idx] = saved_bounds[idx];
                }
            }
            if (expanded)
                other_anim->depth_bias = 1;
        }
        if (flags & 4)
        {
            packed_id = (uint16)other_anim->sort_mode;
            objects = level_object_table();
            other = level_object_from(objects, packed_id & 0x3FF)->actor;
            id = other->identity;
            kind = 666;
            if (id != 666)
            {
                type_idx = level_object_from(objects, id)->definition_index;
                kind = ((sint16)(uint16)level_definition_read(type_idx).classification);
            }
            padding = kind == 32 ? -120 : (kind == 48 || kind == 37 || kind == 39 || kind == 90 ? 1 : -50);
            LOSSetupGTEBoth(&other_anim->frame->world, &render_matrices.projection);
            hit.anim = other_anim;
            ANIMATION_BONE_BOUNDS bounds = {{.v = {master->bounds[0].vx, master->bounds[0].vy, master->bounds[0].vz, master->bounds[0].pad}}, {.v = {master->bounds[1].vx, master->bounds[1].vy, master->bounds[1].vz, master->bounds[1].pad}}};
            InitBxv2(&box, &bounds, padding, (other_anim->flags[3] & 8u) != 0);
            if (!LOSRotBoxV(&box, -666, &hit, collision_results.ray, NULL, 0))
                goto next_node;
            LOSSetupGTE(&world_origin_frame.world);
            if (!LOSCalculateZ((uint16)hit.pos.u[0], (sint32)hit.pos.u[1], (sint32)hit.pos.u[2]))
                goto next_node;
            MATRIX matrix = render_matrices.alternate[0];
            render_matrices.alternate[0] = *gs_get_view_matrix();
            *gs_get_view_matrix() = matrix;
            LOSSetupGTEBoth(&other_anim->frame->world, &render_matrices.projection);
            if (!LOSRotBoxV(&box, -666, &hit, collision_results.ray, NULL, 0))
                goto next_node;
            LOSSetupGTE(&world_origin_frame.world);
            if (!LOSCalculateZ((uint16)hit.pos.u[0], (sint32)hit.pos.u[1], (sint32)hit.pos.u[2]))
                goto next_node;
            for (idx = 0; idx < 4; ++idx)
            {
                push.u[idx] = collision_push_default.u[idx];
            }
            if (other)
            {
                other_movement = other->movement;
                if (other_movement)
                {
                    for (idx = 0; idx < 4; ++idx)
                    {
                        push.u[idx] = other_movement->move_request.u[idx];
                    }
                }
            }
            if (flags & 2 && (push.u[0] || push.u[1] || push.u[2]))
            {
                movement = actor->movement;
                for (idx = 0; idx < 3; ++idx)
                {
                    move_coord = movement->move_request.u[idx];
                    movement->move_request.u[idx] = move_coord + push.u[idx];
                }
            }
            SysPostMessage(26, 1, actor->identity, other->identity, 0, 0, 0, 0);
        }
    next_node:
        node = node->next;
    }
}

static sint32 collision_boxes_update(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80088244, "SCUS_942.40");
    GobjCollideLoop(actor);
    return 0;
}

sint32 FriendlyGobjCollectGameObjectBoxFaces(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8008B3F0, "SCUS_942.40");
    return collision_boxes_update(actor);
}

sint32 InitBxv(ANIMATION_MASTER *master)
{
    FUNCTION_MARKER(0x80076990, "SCUS_942.40");
    sint32 padding = (master->flags & 0x8000) ? 666 : 0;
    ANIMATION_BONE_BOUNDS bounds = {{.v = {master->bounds[0].vx, master->bounds[0].vy, master->bounds[0].vz, master->bounds[0].pad}}, {.v = {master->bounds[1].vx, master->bounds[1].vy, master->bounds[1].vz, master->bounds[1].pad}}};
    return InitBxv2(&master->box, &bounds, padding, 0);
}

sint32 InitBxv2(ANIMATION_BOX *box, const ANIMATION_BONE_BOUNDS *bounds, sint32 padding, sint8 extend_y)
{
    FUNCTION_MARKER(0x80076630, "SCUS_942.40");
    VEC4 min, max;
    uint32 padding_mag, radius;
    VEC3 extent;
    sint32 span;
    for (uint32 axis = 0; axis < 4; ++axis)
    {
        min.u[axis] = bounds->min.v[axis];
    }
    for (uint32 axis = 0; axis < 4; ++axis)
    {
        max.u[axis] = bounds->max.v[axis];
    }
    if (!padding || padding == 666)
    {
        extent.v[0] = max.u[0] - min.u[0];
        extent.v[1] = max.u[1] - min.u[1];
        extent.v[2] = max.u[2] - min.u[2];
        span = extent.v[0];
        if (span < extent.v[1])
            span = extent.v[1];
        if (span < extent.v[2])
            span = extent.v[2];
        radius = padding ? (uint32)span : (uint32)(span >> 1);
        box->vertices[0].pad = (sint16)(uint16)(radius + 160);
    }
    else
    {
        padding_mag = padding;
        if (padding < 0)
        {
            extent.v[0] = max.u[0] - min.u[0];
            extent.v[1] = max.u[1] - min.u[1];
            extent.v[2] = max.u[2] - min.u[2];
            padding_mag = 0 - padding_mag;
            if (extend_y)
                max.u[1] += 160;
            if (max.u[1] == 166)
                span = extent.v[1];
            else
            {
                span = extent.v[0];
                if (extent.v[1] < span)
                    span = extent.v[1];
                if (extent.v[2] < span)
                    span = extent.v[2];
            }
        }
        if (padding > 0 || span == extent.v[0])
        {
            max.u[0] += padding_mag;
            min.u[0] -= padding_mag;
        }
        if (padding > 0 || span == extent.v[1])
        {
            max.u[1] += padding_mag;
            min.u[1] -= padding_mag;
        }
        if (padding > 0 || span == extent.v[2])
        {
            max.u[2] += padding_mag;
            min.u[2] -= padding_mag;
        }
    }
    box->flags = 128;
    box->invalid = 0;
    for (uint32 face = 0; face < 2; ++face)
    {
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            SVECTOR *vertex = &box->vertices[(face ? 0 : 4) + corner];
            vertex->vx = (sint16)(uint16)((corner & 1) ? max.u[0] : min.u[0]);
            vertex->vy = (sint16)(uint16)(face ? max.u[1] : min.u[1]);
            vertex->vz = (sint16)(uint16)((corner & 2) ? max.u[2] : min.u[2]);
        }
    }
    return (sint32)max.u[2];
}

static COLLISION_MEMBER members[COLLISION_MEMBER_COUNT];
static COLLISION_MEMBER *free_members;
COLLISION_GROUP collision_actor_group;
COLLISION_GROUP collision_secondary_group;

static sint32 collision_member_insert(COLLISION_MEMBER *node, COLLISION_MEMBER **head)
{
    COLLISION_MEMBER *cur = *head;
    FUNCTION_MARKER(0x80073B28, "SCUS_942.40");
    while (cur)
    {
        if (cur == node)
            return 0;
        cur = cur->next;
    }
    if (cur == node)
        return 0;
    cur = *head;
    node->next = cur;
    *head = node;
    return 1;
}

void collision_member_pool_reset(void)
{
    free_members = NULL;
    for (uint32 idx = 0; idx < COLLISION_MEMBER_COUNT; ++idx)
    {
        collision_member_insert(&members[idx], &free_members);
    }
}

static sint32 collision_member_allocate(const COLLISION_MEMBER *request, COLLISION_MEMBER **head)
{
    COLLISION_MEMBER *node;
    GAME_OBJECT *actor;
    uint8 kind, category, trigger_flags, pooled;
    COLLISION_ACTION action;
    FUNCTION_MARKER(0x80073B78, "SCUS_942.40");
    if (!free_members)
        return 0;
    node = *head;
    if (node)
    {
        actor = request->item.target.actor;
        do
        {
            if (node->item.target.actor == actor)
                return 0;
            node = node->next;
        } while (node);
    }
    actor = request->item.target.actor;
    if (!actor)
        return 0;
    node = free_members;
    free_members = node->next;
    actor = request->item.target.actor;
    kind = request->item.kind;
    category = request->category;
    trigger_flags = request->item.trigger_flags;
    pooled = request->pooled;
    node->active = request->active;
    action = request->action;
    node->item.target.actor = actor;
    node->item.kind = kind;
    node->category = category;
    node->item.trigger_flags = trigger_flags;
    node->pooled = pooled;
    node->action = action;
    node->next = request->next;
    node->pooled = 1;
    collision_member_insert(node, head);
    return 1;
}

static sint32 collision_member_remove(GAME_OBJECT *actor, COLLISION_MEMBER **head)
{
    COLLISION_MEMBER *node = *head, *prev = NULL, *next;
    FUNCTION_MARKER(0x80073C44, "SCUS_942.40");
    while (node)
    {
        if (node->item.target.actor == actor)
            break;
        prev = node;
        node = node->next;
    }
    if (!node)
        return 0;
    next = node->next;
    if (prev)
        prev->next = next;
    else
        *head = next;
    if (node->pooled == 1)
    {
        next = free_members;
        free_members = node;
        node->next = next;
    }
    else
        node->next = NULL;
    return 1;
}

sint32 CobjAddBulletCollisionBoxGobj(GAME_OBJECT *actor, sint8 category, COLLISION_ACTION action, sint8 notify)
{
    COLLISION_MEMBER request = {0};
    FUNCTION_MARKER(0x80073CD8, "SCUS_942.40");
    request.item.target.actor = actor;
    request.category = category;
    request.item.kind = 2;
    request.item.trigger_flags = 2 * ((uint8)notify != 0);
    request.action = action;
    collision_member_allocate(&request, &collision_actor_group.heads[1]);
    return 1;
}

sint32 CobjAddWindowGobj(GAME_OBJECT *actor, sint8 category, COLLISION_ACTION action, sint8 notify)
{
    COLLISION_MEMBER request = {0};
    FUNCTION_MARKER(0x80073D30, "SCUS_942.40");
    request.item.target.actor = actor;
    request.category = category;
    request.item.kind = 2;
    request.item.trigger_flags = 2 * ((uint8)notify != 0);
    request.action = action;
    collision_member_allocate(&request, &collision_actor_group.heads[2]);
    return 1;
}

sint32 CobjAddCollisionBoxGobj(GAME_OBJECT *actor, sint32 unused_category, sint32 unused_context, sint8 bounds, sint8 rotated)
{
    FUNCTION_MARKER(0x80073D88, "SCUS_942.40");
    ANIMATION *anim;
    if (bounds)
    {
        anim = actor->animation;
        anim->flags[3] = (uint8)(anim->flags[3] | 2);
    }
    if (rotated)
    {
        anim = actor->animation;
        anim->flags[3] = (uint8)(anim->flags[3] | 4);
    }
    return 1;
}

sint32 CobjRemoveCollisionBoxGobj(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80073DD8, "SCUS_942.40");
    ANIMATION *anim = actor->animation;
    anim->flags[3] = (uint8)(anim->flags[3] & 0xF9);
    return 1;
}

sint32 CobjRemoveBulletCollisionBoxGobj(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80073DF8, "SCUS_942.40");
    collision_member_remove(actor, &collision_actor_group.heads[1]);
    return 1;
}

sint32 CobjRemoveWindowGobj(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80073E20, "SCUS_942.40");
    collision_member_remove(actor, &collision_actor_group.heads[2]);
    return 1;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graphics.h"

typedef struct
{
    sint16 sector;
    GAME_OBJECT *actor;
    GAME_OBJECT *excluded;
    uint8 exclusion_present;
    VEC4 seg[2];
    uint8 hit;
    VEC4 pos;
    VEC4 n;
    COLLISION_METADATA metadata;
} COLLISION_QUERY;

static void GobjLOSLoop(const COLLISION_QUERY *query, uint32 category);
static uint32 LOSGeometry_GetIntersectLine2AnimFacePlane(const VEC4 ray[2], COLLISION_FACE *face, VEC4 *pos_ret, VEC3 *n_ret);
static sint32 LosTransformFaceToWorld(SVECTOR vertices[3], const MATRIX *matrix);
static sint32 LOSVerifyHits(COLLISION_QUERY *query);
static sint32 EGSDisplayLOSSectorPolys(ANIMATION_RESOURCE *res, uint32 force_scan, uint32 include_marked);
static sint32 segment_vectors(const ACTOR_COLLISION_QUERY *request, const VEC4 *origin, const VEC4 *end);
static uint8 target_segment(const TARGET_RAY *request, const VEC4 *end);
COLLISION_RESULTS collision_results;

static const uint8 approximate_edges = 1;
static const uint8 angle_tolerance = 1;

void LOSSetupGTE(const MATRIX *matrix)
{
    FUNCTION_MARKER(0x80077BFC, "SCUS_942.40");
    VEC3 columns[3];
    VEC3 t;
    VEC3 origin;
    uint32 rot[5];
    uint32 vx;
    uint32 packed_rot;
    uint32 vz;
    uint32 vxy;
    uint32 sum;
    uint32 idx;
    memcpy(rot, gs_get_view_matrix(), sizeof(rot));
    for (idx = 0; idx < 5; ++idx)
    {
        xport_gte_write_control(idx, rot[idx]);
    }
    xport_gte_write_data(9, matrix->t[0]);
    xport_gte_write_data(10, matrix->t[1]);
    xport_gte_write_data(11, matrix->t[2]);
    xport_gte_execute(0x49E012);
    for (idx = 0; idx < 3; ++idx)
    {
        t.u[idx] = xport_gte_read_data(25 + idx);
    }
    vx = (uint16)matrix->m[0][0];
    memcpy(&packed_rot, (const uint8 *)matrix + 4, sizeof(packed_rot));
    memcpy(&vz, (const uint8 *)matrix + 12, sizeof(vz));
    xport_gte_write_data(0, vx | packed_rot & 0xFFFF0000);
    xport_gte_write_data(1, vz);
    xport_gte_execute(0x486012);
    vx = (uint16)matrix->m[0][1];
    memcpy(&packed_rot, (const uint8 *)matrix + 8, sizeof(packed_rot));
    vz = matrix->m[2][1];
    vxy = vx | packed_rot << 16;
    for (idx = 0; idx < 3; ++idx)
    {
        columns[0].u[idx] = xport_gte_read_data(9 + idx);
    }
    xport_gte_write_data(0, vxy);
    xport_gte_write_data(1, vz);
    xport_gte_execute(0x486012);
    vx = (uint16)matrix->m[0][2];
    memcpy(&packed_rot, (const uint8 *)matrix + 8, sizeof(packed_rot));
    memcpy(&vz, (const uint8 *)matrix + 16, sizeof(vz));
    vxy = vx | packed_rot & 0xFFFF0000;
    for (idx = 0; idx < 3; ++idx)
    {
        columns[1].u[idx] = xport_gte_read_data(9 + idx);
    }
    xport_gte_write_data(0, vxy);
    xport_gte_write_data(1, vz);
    xport_gte_execute(0x486012);
    for (idx = 0; idx < 3; ++idx)
    {
        columns[2].u[idx] = xport_gte_read_data(9 + idx);
    }
    rot[0] = columns[0].u[0] & 0xFFFF | columns[1].u[0] << 16;
    rot[1] = columns[2].u[0] & 0xFFFF | columns[0].u[1] << 16;
    rot[2] = columns[1].u[1] & 0xFFFF | columns[2].u[1] << 16;
    rot[3] = columns[0].u[2] & 0xFFFF | columns[1].u[2] << 16;
    rot[4] = columns[2].u[2];
    origin.u[0] = gs_get_view_matrix()->t[0];
    origin.u[1] = gs_get_view_matrix()->t[1];
    origin.u[2] = gs_get_view_matrix()->t[2];
    for (idx = 0; idx < 3; ++idx)
    {
        static const uint32 sites[3] = {
            0x80077D54,
            0x80077D58,
            0x80077D5C,
        };
        sum = t.u[idx] + origin.u[idx];
        if (~(t.u[idx] ^ origin.u[idx]) & (t.u[idx] ^ sum) & 0x80000000)
            arithmetic_fault(0x80077BFC, sites[idx]);
        t.u[idx] = sum;
    }
    for (idx = 0; idx < 5; ++idx)
    {
        xport_gte_write_control(idx, rot[idx]);
    }
    for (idx = 0; idx < 3; ++idx)
    {
        xport_gte_write_control(5 + idx, t.u[idx]);
    }
}

static uint32 los_add(uint32 translation, uint32 origin, uint32 site)
{
    uint32 sum = translation + origin;
    if (~(translation ^ origin) & (translation ^ sum) & 0x80000000)
        arithmetic_fault(0x80077DB0, site);
    return sum;
}

void LOSSetupGTEBoth(const MATRIX *matrix, MATRIX *matrix_ret)
{
    const MATRIX *view_matrix = &render_matrices.alternate[0];
    uint32 pass, rot[5], matrix_words[8];
    VEC3 t, columns[3];
    uint32 vxy, vx, packed_rot, vz, idx;
    FUNCTION_MARKER(0x80077DB0, "SCUS_942.40");
    for (pass = 0; pass < 2; ++pass)
    {
        memcpy(rot, view_matrix, sizeof(rot));
        for (idx = 0; idx < 5; ++idx)
        {
            xport_gte_write_control(idx, rot[idx]);
        }
        for (idx = 0; idx < 3; ++idx)
        {
            xport_gte_write_data(9 + idx, matrix->t[idx]);
        }
        xport_gte_execute(0x49E012);
        for (idx = 0; idx < 3; ++idx)
        {
            t.u[idx] = xport_gte_read_data(25 + idx);
        }
        vx = (uint16)matrix->m[0][0];
        memcpy(&packed_rot, (const uint8 *)matrix + 4, sizeof(packed_rot));
        memcpy(&vz, (const uint8 *)matrix + 12, sizeof(vz));
        xport_gte_write_data(0, vx | packed_rot & 0xFFFF0000);
        xport_gte_write_data(1, vz);
        xport_gte_execute(0x486012);
        vx = (uint16)matrix->m[0][1];
        memcpy(&packed_rot, (const uint8 *)matrix + 8, sizeof(packed_rot));
        vz = matrix->m[2][1];
        vxy = vx | packed_rot << 16;
        for (idx = 0; idx < 3; ++idx)
        {
            columns[0].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, vxy);
        xport_gte_write_data(1, vz);
        xport_gte_execute(0x486012);
        vx = (uint16)matrix->m[0][2];
        memcpy(&packed_rot, (const uint8 *)matrix + 8, sizeof(packed_rot));
        memcpy(&vz, (const uint8 *)matrix + 16, sizeof(vz));
        vxy = vx | packed_rot & 0xFFFF0000;
        for (idx = 0; idx < 3; ++idx)
        {
            columns[1].u[idx] = xport_gte_read_data(9 + idx);
        }
        xport_gte_write_data(0, vxy);
        xport_gte_write_data(1, vz);
        xport_gte_execute(0x486012);
        for (idx = 0; idx < 3; ++idx)
        {
            columns[2].u[idx] = xport_gte_read_data(9 + idx);
        }
        matrix_words[0] = columns[0].u[0] & 65535 | columns[1].u[0] << 16;
        matrix_words[1] = columns[2].u[0] & 65535 | columns[0].u[1] << 16;
        matrix_words[2] = columns[1].u[1] & 65535 | columns[2].u[1] << 16;
        matrix_words[3] = columns[0].u[2] & 65535 | columns[1].u[2] << 16;
        matrix_words[4] = columns[2].u[2];
        uint32 oy = view_matrix->t[1];
        uint32 oz = view_matrix->t[2];
        matrix_words[5] = los_add(t.u[0], view_matrix->t[0], 0x80077F0C);
        matrix_words[6] = los_add(t.u[1], oy, 0x80077F10);
        matrix_words[7] = los_add(t.u[2], oz, 0x80077F14);
        if (!pass)
        {
            memcpy(matrix_ret, matrix_words, sizeof(matrix_words));
            view_matrix = gs_get_view_matrix();
        }
        else
        {
            for (idx = 0; idx < 8; ++idx)
            {
                xport_gte_write_control(idx, matrix_words[idx]);
            }
        }
    }
}

static sint32 WindowLOSLoop(COLLISION_QUERY *query)
{
    FUNCTION_MARKER(0x80077FA0, "SCUS_942.40");
    GobjLOSLoop(query, 2);
    return LOSVerifyHits(query);
}

sint32 _LOSPointAlongDirection(const TARGET_RAY *request)
{
    FUNCTION_MARKER(0x8003A7FC, "SCUS_942.40");
    VEC3 delta;
    VEC4 end;
    uint32 idx;
    sint32 len, coord;
    for (idx = 0; idx < 3; ++idx)
    {
        len = request->len;
        coord = request->vector->u[idx];
        delta.u[idx] = EGSMathFIXMul(coord, len);
    }
    for (idx = 0; idx < 3; ++idx)
    {
        end.u[idx] = request->origin->u[idx] + delta.u[idx];
    }
    /* sf-segment-wrapper-private-fourths repair */
    end.u[3] = 0;
    return target_segment(request, &end);
}

sint32 _LOSPointAlongAngleDirectionYXZ(const TARGET_RAY *request)
{
    FUNCTION_MARKER(0x8003A8BC, "SCUS_942.40");
    static const VEC4 forward = {
        .u = {0, 0, 4096, 0}
    };
    VEC4 dir, end;
    uint32 idx;
    sint32 len;
    for (idx = 0; idx < 4; ++idx)
    {
        dir.u[idx] = forward.u[idx];
    }
    EGSGeometry_VectorRotateYXZ(&dir.xyz, request->vector, &dir.xyz);
    for (idx = 0; idx < 3; ++idx)
    {
        len = request->len;
        dir.u[idx] = EGSMathFIXMul((sint32)dir.u[idx], len);
    }
    for (idx = 0; idx < 3; ++idx)
    {
        end.u[idx] = request->origin->u[idx] + dir.u[idx];
    }
    /* sf-segment-wrapper-private-fourths repair */
    end.u[3] = 0;
    TARGET_RAY segment = *request;
    segment.excluded = NULL;
    segment.exclusion_present = 1;
    return target_segment(&segment, &end);
}

static sint32 _LOSGobj2Gobj(ACTOR_COLLISION_QUERY *request)
{
    GAME_OBJECT *actor;
    VEC4 origin, end;
    FUNCTION_MARKER(0x8003A9B4, "SCUS_942.40");
    actor = request->actor;
    if (!actor || !request->excluded || !actor->animation || !request->excluded->animation)
        return 0;
    LOSGetGobjLOSTestPoint(actor, &origin.xyz);
    LOSGetGobjLOSTestPoint(request->excluded, &end.xyz);
    /* sf-segment-wrapper-private-fourths repair */
    origin.u[3] = 0;
    end.u[3] = 0;
    /* sf-segment-wrapper-dangling-pointers repair */
    request->origin = NULL;
    request->vector = NULL;
    return (uint8)segment_vectors(request, &origin, &end);
}

static sint32 _LOSGobj2Point(ACTOR_COLLISION_QUERY *request)
{
    GAME_OBJECT *actor;
    VEC4 origin;
    FUNCTION_MARKER(0x8003AA50, "SCUS_942.40");
    actor = request->actor;
    if (!actor || !actor->animation)
        return 0;
    LOSGetGobjLOSTestPoint(actor, &origin.xyz);
    /* sf-segment-wrapper-private-fourths repair */
    origin.u[3] = 0;
    /* sf-segment-wrapper-dangling-pointers repair */
    request->origin = NULL;
    return (uint8)segment_vectors(request, &origin, NULL);
}

static sint32 _LOSGobjAlongDirection(ACTOR_COLLISION_QUERY *request)
{
    GAME_OBJECT *actor;
    VEC4 origin, end;
    VEC3 delta;
    uint32 idx;
    const VEC3 *dir;
    sint32 len, coord;
    FUNCTION_MARKER(0x8003AAB0, "SCUS_942.40");
    actor = request->actor;
    if (!actor || !actor->animation)
        return 0;
    LOSGetGobjLOSTestPoint(actor, &origin.xyz);
    for (idx = 0; idx < 3; ++idx)
    {
        dir = request->dir;
        len = request->len;
        coord = dir->v[idx];
        delta.u[idx] = EGSMathFIXMul(coord, len);
    }
    end.u[0] = origin.u[0] + delta.u[0];
    end.u[1] = origin.u[1] + delta.u[1];
    end.u[2] = origin.u[2] + delta.u[2];
    /* sf-segment-wrapper-private-fourths repair */
    origin.u[3] = 0;
    end.u[3] = 0;
    /* sf-segment-wrapper-dangling-pointers repair */
    request->origin = NULL;
    request->vector = NULL;
    return (uint8)segment_vectors(request, &origin, &end);
}

static sint32 _LOSGobjAlongAngleDirectionYXZ(ACTOR_COLLISION_QUERY *request)
{
    static const VEC4 forward = {
        .u = {0, 0, 4096, 0}
    };
    GAME_OBJECT *actor;
    VEC4 dir, origin, end;
    uint32 idx;
    const VEC3 *angles;
    sint32 len;
    FUNCTION_MARKER(0x8003AB88, "SCUS_942.40");
    for (idx = 0; idx < 4; ++idx)
    {
        dir.u[idx] = forward.u[idx];
    }
    actor = request->actor;
    if (!actor || !actor->animation)
        return 0;
    LOSGetGobjLOSTestPoint(actor, &origin.xyz);
    angles = request->angles;
    EGSGeometry_VectorRotateYXZ(&dir.xyz, angles, &dir.xyz);
    for (idx = 0; idx < 3; ++idx)
    {
        len = request->len;
        dir.u[idx] = EGSMathFIXMul((sint32)dir.u[idx], len);
    }
    end.u[0] = origin.u[0] + dir.u[0];
    end.u[1] = origin.u[1] + dir.u[1];
    end.u[2] = origin.u[2] + dir.u[2];
    /* sf-segment-wrapper-private-fourths repair */
    origin.u[3] = 0;
    end.u[3] = 0;
    /* sf-segment-wrapper-dangling-pointers repair */
    request->origin = NULL;
    request->vector = NULL;
    return (uint8)segment_vectors(request, &origin, &end);
}

sint32 HMDLOSLoop(ANIMATION *anim)
{
    FUNCTION_MARKER(0x80075F98, "SCUS_942.40");
    sint32 count = anim->master->res->part_count;
    ANIMATION_BOX box;
    COLLISION_PROJECTION proj;
    uint32 hit_mask = 0;
    sint32 idx;
    proj.n.u[3] = 0;
    proj.pos.u[3] = 0;
    for (idx = count; idx >= 0; --idx)
    {
        FRAME *frame;
        const ANIMATION_BONE_BOUNDS *bounds;
        ANIMATION_BONE_BOUNDS weapon_bounds;
        if (idx == count)
        {
            uint32 actor_id = (uint16)anim->sort_mode & 0x3FF;
            LEVEL_OBJECT_TABLE objects = level_object_table();
            GAME_OBJECT *actor = level_object_from(objects, actor_id)->actor;
            sint32 id = actor->identity;
            LEVEL_OBJECT_DESCRIPTOR *desc = level_object_from(objects, id);
            uint32 weapon_idx = (uint8)desc->flags;
            if (!weapon_idx)
            {
                uint32 flags = desc->flags & 0x3000;
                if (flags == 0x1000)
                    weapon_idx = 19;
                else
                    weapon_idx = flags == 0x2000 ? 20 : 0;
            }
            ANIMATION_MASTER *weapon = weapon_model(weapon_idx);
            if (!weapon)
            {
                hit_mask <<= 1;
                continue;
            }
            weapon_bounds = (ANIMATION_BONE_BOUNDS){{.v = {weapon->bounds[0].vx, weapon->bounds[0].vy, weapon->bounds[0].vz, weapon->bounds[0].pad}}, {.v = {weapon->bounds[1].vx, weapon->bounds[1].vy, weapon->bounds[1].vz, weapon->bounds[1].pad}}};
            bounds = &weapon_bounds;
            frame = anim->parts[8];
        }
        else
        {
            bounds = &anim->master->res->bone_bounds[(uint32)idx];
            frame = anim->parts[(uint32)idx];
        }
        InitBxv2(&box, bounds, 0, 0);
        LOSSetupGTE(&frame->world);
        hit_mask <<= 1;
        if (LOSRotBoxV(&box, (sint16)collision_results.end_depth, &proj, collision_results.ray, &frame->world, 1))
        {
            COLLISION_CANDIDATE *hit = collision_results.sel;
            uint32 pos_y = proj.pos.u[1];
            uint32 pos_z = proj.pos.u[2];
            uint32 pos_w = proj.pos.u[3];
            uint32 normal_y, normal_z, normal_w;
            hit->proj.pos.u[0] = proj.pos.u[0];
            hit->proj.pos.u[1] = pos_y;
            hit->proj.pos.u[2] = pos_z;
            hit->proj.pos.u[3] = pos_w;
            hit = collision_results.sel;
            hit_mask |= 1;
            normal_y = proj.n.u[1];
            normal_z = proj.n.u[2];
            normal_w = proj.n.u[3];
            hit->proj.n.u[0] = proj.n.u[0];
            hit->proj.n.u[1] = normal_y;
            hit->proj.n.u[2] = normal_z;
            hit->proj.n.u[3] = normal_w;
        }
    }
    return (sint32)hit_mask;
}

sint32 LOSGetSortOrder(void)
{
    FUNCTION_MARKER(0x80076380, "SCUS_942.40");
    sint32 ref_depth = (sint16)collision_results.end_depth - 16;
    sint32 lower_raw = -1;
    sint32 upper_raw = -1;
    sint16 lower = 0;
    sint16 upper = 0;
    uint32 idx = 0;
    COLLISION_CANDIDATE **cursor;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE definitions;
    COLLISION_CANDIDATE *hit;
    GAME_OBJECT *actor;
    uint32 actor_id, definition;
    sint32 id, kind;
    sint32 eligible;
    sint32 span;
    sint32 shift;
    sint32 above;
    sint32 below;
    sint32 imbalance;
    sint32 step;
    if (collision_results.sorted_count)
    {
        cursor = collision_results.sorted;
        objects = level_object_table();
        definitions = level_definition_table();
        do
        {
            hit = *cursor;
            if (ref_depth < (sint32)hit->proj.depth)
            {
                if ((sint32)hit->proj.n.u[1] < 500)
                {
                    upper_raw = hit->proj.depth;
                    break;
                }
            }
            else if ((sint32)hit->proj.depth < ref_depth)
            {
                eligible = 1;
                if (hit->category == 1)
                {
                    actor_id = (uint16)hit->proj.anim->sort_mode & 0x3FF;
                    actor = level_object_from(objects, actor_id)->actor;
                    id = actor->identity;
                    kind = id;
                    if (id != 666)
                    {
                        definition = level_object_from(objects, id)->definition_index;
                        kind = ((sint16)(uint16)level_definition_read_from(definitions, definition).classification);
                    }
                    eligible = kind == 44 || kind == 98 || kind == 56 || kind == 30 || kind == 108 || kind == 32 || actor->runtime_flags[2] == 9;
                }
                if (eligible)
                    lower_raw = hit->proj.depth;
            }
            ++idx;
            ++cursor;
        } while (idx < collision_results.sorted_count);
    }
    if (lower_raw >= 0 && (sint32)((uint32)ref_depth - (uint32)lower_raw) < 500)
        lower = (sint16)lower_raw;
    if (upper_raw >= 0 && (sint32)((uint32)upper_raw - (uint32)ref_depth) < 500)
        upper = (sint16)upper_raw;
    if (upper && lower)
    {
        span = upper - lower;
        if (span < 90)
            return 0;
        if (span < 150)
            shift = 3;
        else if (span < 500)
            shift = 2;
        else
            shift = span < 800;
        above = upper - ref_depth;
        below = ref_depth - lower;
        imbalance = above - below;
        if (imbalance < 0)
        {
            if (-imbalance < 10)
                return 0;
        }
        else if (imbalance < 10)
            return 0;
        step = 16 >> shift;
        if (shift == 3 && below >= above)
            return -3;
        return below < above ? step : -step;
    }
    if (lower && ref_depth - lower < 125)
        return 16;
    return -16;
}

static sint32 GTELOSFinish(COLLISION_QUERY *query, uint32 windows)
{
    FUNCTION_MARKER(0x800769CC, "SCUS_942.40");
    uint32 idx = 0;
    if (collision_results.terrain_face_count)
    {
        do
        {
            COLLISION_TERRAIN_FACE *src = &collision_results.terrain_faces[idx];
            EMD_PRIMITIVE_FILE header;
            animation_res_file_read(src->geometry.res, src->prim_offset, &header, sizeof(header));
            const uint8 *packet = (const uint8 *)&header;
            uint32 corners = (sint32)header.uv0_flags < 0 ? 4 : 3;
            uint32 candidate_idx = collision_results.candidate_count;
            COLLISION_CANDIDATE *hit = &collision_results.candidates[candidate_idx];
            SVECTOR *vertices[4];
            vertices[0] = emd_geometry_vertex(&src->geometry, packet[7] / 3);
            vertices[1] = emd_geometry_vertex(&src->geometry, packet[10] / 3);
            vertices[2] = emd_geometry_vertex(&src->geometry, packet[corners == 3 ? 11 : 8] / 3);
            if (corners == 4)
                vertices[3] = emd_geometry_vertex(&src->geometry, packet[11] / 3);
            COLLISION_FACE face = {0};
            face.vertex_count = corners;
            face.normal = &face.normal_storage;
            face.vertices = vertices;
            if (!LOSGeometry_GetIntersectLine2AnimFacePlane(collision_results.ray, &face, &hit->proj.pos, &hit->proj.n.xyz))
            {
                candidate_idx = collision_results.candidate_count;
                hit->src.prim = (COLLISION_PRIMITIVE_REF){src->geometry.res, src->prim_offset};
                hit->category = 0;
                hit->box = NULL;
                if (candidate_idx < 19)
                    collision_results.candidate_count = candidate_idx + 1;
            }
            ++idx;
        } while (idx < collision_results.terrain_face_count);
    }
    GobjLOSLoop(query, 1);
    if ((uint8)windows)
        GobjLOSLoop(query, 2);
    return LOSVerifyHits(query);
}

static sint32 GTELOSLoop(COLLISION_QUERY *query, sint8 shot, uint8 include_marked)
{
    FUNCTION_MARKER(0x80076C58, "SCUS_942.40");
    VEC3 n;
    GAME_OBJECT *actor = query->actor;
    uint8 excluded = query->excluded != NULL || query->exclusion_present;
    VEC4 start, delta;
    VEC3 end;
    uint32 coord;
    sint32 bias;
    sint32 depth;
    uint8 force_scan = 0;
    sint16 x0;
    sint16 z0;
    sint16 x1;
    sint16 z1;
    sint32 sector;
    sint32 idx;
    const uint8 *neighbours;
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    COLLISION_CANDIDATE *candidate;
    sint32 overlap;
    collision_results.terrain_face_count = 0;
    collision_results.near_filter = (uint8)0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        n.v[axis] = query->seg[1].u[axis];
    }
    GTEMath_VectorNormal(&n, &n);
    sint32 focal = 100;
    if (actor && !shot)
    {
        coord = query->seg[0].u[0];
        bias = (uint32)(n.v[0] >> 6) + (uint32)(n.v[0] >> 8);
        query->seg[0].u[0] = coord - bias;
        coord = query->seg[0].u[1];
        bias = (uint32)(n.v[1] >> 6) + (uint32)(n.v[1] >> 8);
        query->seg[0].u[1] = coord - bias;
        collision_results.near_filter = (uint8)1;
        coord = query->seg[0].u[2];
        bias = (uint32)(n.v[2] >> 6) + (uint32)(n.v[2] >> 8);
        query->seg[0].u[2] = coord - bias;
        focal = 500;
    }
    SetGeomScreen(focal);
    VEC3 pos, dir;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        pos.v[axis] = query->seg[0].u[axis];
    }
    frame_set_position(&render_matrices.query_frame, NULL, &pos);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        dir.v[axis] = query->seg[1].u[axis];
    }
    frame_set_orientation(&render_matrices.query_frame, NULL, &dir, 0);
    view_set_alternate_matrix(&render_matrices.query_frame.world);
    coord = query->seg[0].u[0];
    end.u[0] = query->seg[1].u[0];
    render_matrices.selected_projection = &render_matrices.alternate[0];
    end.u[0] += coord;
    collision_results.end.u[0] = end.u[0];
    end.u[1] = query->seg[1].u[1];
    end.u[1] += query->seg[0].u[1];
    collision_results.end.u[1] = end.u[1];
    end.u[2] = query->seg[1].u[2];
    end.u[2] += query->seg[0].u[2];
    collision_results.end.u[2] = end.u[2];
    depth = EGSFastCalculateZ((uint16)end.u[0], (sint16)end.u[1], (sint16)end.u[2]);
    collision_results.end_depth = (uint16)depth;
    collision_results.candidate_count = 0;
    collision_results.tested_actor_count = 0;
    start.u[0] = query->seg[0].u[0];
    start.u[1] = query->seg[0].u[1];
    start.u[2] = query->seg[0].u[2];
    collision_results.ray[0].u[0] = start.u[0];
    collision_results.ray[0].u[1] = start.u[1];
    collision_results.ray[0].u[2] = start.u[2];
    start.u[3] = query->seg[0].u[3];
    delta.u[0] = query->seg[1].u[0];
    delta.u[1] = query->seg[1].u[1];
    collision_results.ray[0].u[3] = start.u[3];
    collision_results.ray[1].u[0] = delta.u[0];
    collision_results.ray[1].u[1] = delta.u[1];
    delta.u[2] = query->seg[1].u[2];
    delta.u[3] = query->seg[1].u[3];
    collision_results.ray[1].u[2] = delta.u[2];
    collision_results.ray[1].u[3] = delta.u[3];
    collision_results.sel = NULL;
    if ((n.v[1] < 0 ? (sint32)(0u - n.v[1]) : n.v[1]) >= 2601 || !excluded && (sint16)collision_results.end_depth < 192)
        force_scan = 1;
    end.u[0] = collision_results.end.u[0];
    end.u[2] = collision_results.end.u[2];
    start.u[0] = query->seg[0].u[0];
    depth = (sint16)collision_results.end_depth;
    start.u[2] = query->seg[0].u[2];
    if (!depth)
        return 0;
    x0 = (sint16)start.u[0];
    z0 = (sint16)start.u[2];
    x1 = (sint16)end.u[0];
    z1 = (sint16)end.u[2];
    neighbours = level_sector_neighbours(query->sector);
    idx = -1;
    for (;;)
    {
        sector = idx < 0 ? query->sector : neighbours[(uint32)idx];
        if (level_terrain.sector_count < sector)
            break;
        anim = level_terrain.sectors[(uint32)sector].animation;
        if (anim->scene_node)
        {
            master = anim->master;
            overlap = master->bounds[0].vx < x0 && x0 < master->bounds[1].vx && master->bounds[0].vz < z0 && z0 < master->bounds[1].vz;
            if (!overlap)
                overlap = master->bounds[0].vx < x1 && x1 < master->bounds[1].vx && master->bounds[0].vz < z1 && z1 < master->bounds[1].vz;
            if (!overlap)
            {
                candidate = &collision_results.candidates[collision_results.candidate_count];
                candidate->proj.anim = anim;
                master = anim->master;
                depth = (sint16)collision_results.end_depth;
                overlap = LOSRotBoxV(&master->box, depth, &candidate->proj, query->seg, NULL, 0) != 0;
            }
            if (overlap)
            {
                EGSDisplayLOSSectorPolys(anim->master->res, force_scan, include_marked);
            }
        }
        idx += 1u;
    }
    return GTELOSFinish(query, (uint8)shot);
}

static uint32 box_word(const ANIMATION_BOX *box, uint32 offset)
{
    const SVECTOR *vertex = &box->vertices[(offset - 4) / 8];
    if (offset - 4 & 4)
        return vertex->vz;
    return (uint16)vertex->vx | (uint32)(uint16)vertex->vy << 16;
}

static sint32 gLOSFace(const ANIMATION_BOX *box, COLLISION_PROJECTION *hit, uint32 v0, uint32 v1, uint32 v2, const MATRIX *matrix, uint8 use_matrix, const VEC4 ray[2], sint32 depth_limit)
{
    FUNCTION_MARKER(0x800770F8, "SCUS_942.40");
    uint32 xy0, xy1, xy2, swap, indices[3], idx;
    if (depth_limit <= 0)
    {
        xy0 = xport_gte_read_data(12);
        xy2 = xport_gte_read_data(14);
        xport_gte_write_data(14, xy0);
        xport_gte_write_data(12, xy2);
        swap = v0;
        v0 = v2;
        v2 = swap;
    }
    xport_gte_execute(0x1400006);
    if ((sint32)xport_gte_read_data(24) <= 0)
        return 0;
    xy0 = xport_gte_read_data(12);
    xy1 = xport_gte_read_data(13);
    xy2 = xport_gte_read_data(14);
    if (!((xy0 ^ xy1) & 0x80000000) && !((xy0 ^ xy2) & 0x80000000) || !((xy0 ^ xy1) & 0x8000) && !((xy0 ^ xy2) & 0x8000))
        return 0;
    indices[0] = v0;
    indices[1] = v1;
    indices[2] = v2;
    for (idx = 0; idx < 3; ++idx)
    {
        hit->vertices[idx].vx = box->vertices[indices[idx]].vx;
        hit->vertices[idx].vy = box->vertices[indices[idx]].vy;
        hit->vertices[idx].vz = box->vertices[indices[idx]].vz;
    }
    if (use_matrix || hit->anim)
    {
        if (!use_matrix)
            matrix = &hit->anim->frame->world;
        if (matrix != &world_origin_frame.world)
            LosTransformFaceToWorld(hit->vertices, matrix);
    }
    SVECTOR *vertices[3] = {&hit->vertices[0], &hit->vertices[1], &hit->vertices[2]};
    COLLISION_FACE face = {0};
    face.vertex_count = 3;
    face.normal = &face.normal_storage;
    face.vertices = vertices;
    return LOSGeometry_GetIntersectLine2AnimFacePlane(ray, &face, &hit->pos, &hit->n.xyz) == 0;
}

sint32 LOSRotBoxV(const ANIMATION_BOX *box, sint32 depth_limit, COLLISION_PROJECTION *hit, const VEC4 segment[2], const MATRIX *matrix, uint8 use_matrix)
{
    FUNCTION_MARKER(0x80077278, "SCUS_942.40");
    static const uint8 triangles[12][3] = {
        {5, 1, 0},
        {7, 3, 1},
        {7, 5, 4},
        {4, 0, 2},
        {6, 2, 3},
        {3, 2, 0},
        {0, 4, 5},
        {1, 5, 7},
        {4, 6, 7},
        {2, 6, 4},
        {3, 7, 6},
        {0, 1, 3},
    };
    uint32 gte_depth[3];
    uint32 scr[8];
    uint32 depths[8];
    uint32 gte_state[8];
    uint32 matrix_words[8];
    const MATRIX *proj_matrix;
    uint32 xy0, z;
    uint32 xy, delta_z;
    uint32 depth_ret;
    uint32 front_count = 0;
    uint32 depth_count = 0;
    uint32 idx;
    uint32 face;
    sint32 x0;
    sint32 x;
    sint32 same_side;
    for (idx = 0; idx < 6; ++idx)
    {
        xport_gte_write_data(idx, box_word(box, 4 + idx * 4));
    }
    xport_gte_execute(0x280030);
    gte_depth[0] = xport_gte_read_data(17);
    scr[0] = xport_gte_read_data(12);
    gte_depth[1] = xport_gte_read_data(18);
    scr[1] = xport_gte_read_data(13);
    gte_depth[2] = xport_gte_read_data(19);
    scr[2] = xport_gte_read_data(14);
    if (depth_limit >= 0 && ((uint16)(box->flags >> 16)) == 0xFFFF && !gte_depth[0])
        return 0;
    for (idx = 0; idx < 6; ++idx)
    {
        xport_gte_write_data(idx, box_word(box, 28 + idx * 4));
    }
    xport_gte_execute(0x280030);
    for (idx = 0; idx < 3; ++idx)
    {
        depths[idx] = gte_depth[idx];
        if (gte_depth[idx])
            ++front_count;
    }
    gte_depth[0] = xport_gte_read_data(17);
    scr[3] = xport_gte_read_data(12);
    gte_depth[1] = xport_gte_read_data(18);
    scr[4] = xport_gte_read_data(13);
    gte_depth[2] = xport_gte_read_data(19);
    scr[5] = xport_gte_read_data(14);
    for (idx = 0; idx < 4; ++idx)
    {
        xport_gte_write_data(idx, box_word(box, 52 + idx * 4));
    }
    xport_gte_execute(0x280030);
    for (idx = 0; idx < 3; ++idx)
    {
        depths[3 + idx] = gte_depth[idx];
        if (gte_depth[idx])
            ++front_count;
    }
    if (!front_count)
        return 0;
    depth_ret = gte_depth[2];
    gte_depth[0] = xport_gte_read_data(17);
    scr[6] = xport_gte_read_data(12);
    gte_depth[1] = xport_gte_read_data(18);
    scr[7] = xport_gte_read_data(13);
    for (idx = 0; idx < 2; ++idx)
    {
        depths[6 + idx] = gte_depth[idx];
        if (gte_depth[idx])
            ++front_count;
    }
    if (depth_limit >= 0 && front_count < 3)
        return 0;
    if (front_count != 8)
    {
        gte_state[5] = xport_gte_read_control(5);
        gte_state[6] = xport_gte_read_control(6);
        gte_state[7] = xport_gte_read_control(7);
        for (idx = 0; idx < 5; ++idx)
        {
            gte_state[idx] = xport_gte_read_control(idx);
        }
        proj_matrix = render_matrices.selected_projection;
        memcpy(matrix_words, proj_matrix, 3 * sizeof(*matrix_words));
        for (idx = 0; idx < 3; ++idx)
        {
            xport_gte_write_control(idx, matrix_words[idx]);
        }
        memcpy(matrix_words + 3, (const uint8 *)proj_matrix + 12, 2 * sizeof(*matrix_words));
        xport_gte_write_control(3, matrix_words[3]);
        xport_gte_write_control(4, matrix_words[4]);
        matrix_words[5] = proj_matrix->t[0];
        matrix_words[6] = proj_matrix->t[1];
        matrix_words[7] = proj_matrix->t[2];
        for (idx = 5; idx < 8; ++idx)
        {
            xport_gte_write_control(idx, matrix_words[idx]);
        }
        depth_ret = matrix_words[7];
        for (idx = 0; idx < 8; ++idx)
        {
            if (!depths[idx])
            {
                xport_gte_write_data(0, box_word(box, idx * 8 + 4));
                xport_gte_write_data(1, box_word(box, idx * 8 + 8));
                xport_gte_execute(0x180001);
                if (xport_gte_read_data(19))
                    scr[idx] = xport_gte_read_data(14) ^ 0xFFFF;
            }
        }
        for (idx = 0; idx < 8; ++idx)
        {
            xport_gte_write_control(idx, gte_state[idx]);
        }
    }
    x0 = (sint16)scr[0];
    if (x0)
    {
        same_side = 1;
        for (idx = 1; idx < 8; ++idx)
        {
            x = (sint16)scr[idx];
            if (!x || (x ^ x0) < 0)
            {
                same_side = 0;
                break;
            }
        }
        if (same_side)
            return 0;
    }
    xy0 = scr[0];
    if (xy0 >> 16)
    {
        same_side = 1;
        for (idx = 1; idx < 8; ++idx)
        {
            xy = scr[idx];
            if (!(xy >> 16) || (xy ^ xy0) & 0x80000000)
            {
                same_side = 0;
                break;
            }
        }
        if (same_side)
            return 0;
    }
    for (idx = 0; idx < 8; ++idx)
    {
        z = depths[idx];
        delta_z = z - depth_limit;
        if ((z ^ depth_limit) & (z ^ delta_z) & 0x80000000)
            arithmetic_fault(0x80077278, 0x800775B4);
        if ((sint32)delta_z <= 0)
        {
            depth_ret = z;
            ++depth_count;
        }
    }
    hit->depth = depth_ret;
    hit->inside = depth_count >= 3;
    for (face = 0; face < 12; ++face)
    {
        xport_gte_write_data(12, scr[triangles[face][0]]);
        xport_gte_write_data(13, scr[triangles[face][1]]);
        xport_gte_write_data(14, scr[triangles[face][2]]);
        if (gLOSFace(box, hit, triangles[face][0], triangles[face][1], triangles[face][2], matrix, use_matrix, segment, depth_limit))
            return 1;
    }
    return 0;
}

static sint32 collision_shift12(sint32 val)
{
    if (val < 0)
    {
        return (sint32)(0u - (((sint32)(0u - val)) >> 12));
    }
    return val >> 12;
}

static void GobjLOSLoop(const COLLISION_QUERY *query, uint32 category)
{
    FUNCTION_MARKER(0x80077FD8, "SCUS_942.40");
    COLLISION_MEMBER *node = collision_actor_group.heads[category];
    GAME_OBJECT *query_actor = query->actor;
    GAME_OBJECT *excluded = query->excluded;
    uint32 count = collision_results.candidate_count;
    COLLISION_CANDIDATE *hit;
    sint32 eligible;
    hit = &collision_results.candidates[count];
    while (node)
    {
        GAME_OBJECT *actor = node->item.target.actor;
        ANIMATION *anim = actor->animation;
        sint32 id = actor->identity;
        ANIMATION_MASTER *master = anim->master;
        sint32 kind = 666;
        uint8 force_test;
        if (id != 666)
        {
            LEVEL_OBJECT_TABLE objects = level_object_table();
            uint32 definition = level_object_from(objects, id)->definition_index;
            LEVEL_DEFINITION_TABLE definitions = level_definition_table();
            kind = ((sint16)(uint16)level_definition_read_from(definitions, definition).classification);
        }
        force_test = kind == 44 || kind == 98 || kind == 56 || kind == 30 || kind == 108 || kind == 32 || actor->runtime_flags[2] == 9;
        if ((sint32)master->box.invalid == -1)
            InitBxv(master);
        eligible = force_test;
        master->box.flags = force_test ? 0 : 0xFFFFFFFF;
        if (actor != excluded && actor != query_actor)
        {
            anim = actor->animation;
            LOSSetupGTE(&anim->frame->world);
            eligible = EGSDisplayEMDOnScreen(6000, 150);
            if (!eligible)
                eligible = force_test;
            if (eligible)
            {
                sint32 depth_limit = (sint16)collision_results.end_depth;
                anim = actor->animation;
                collision_results.tested_actor_count = (uint16)(collision_results.tested_actor_count + 1);
                hit->proj.anim = anim;
                if (LOSRotBoxV(&master->box, depth_limit, &hit->proj, collision_results.ray, NULL, 0))
                {
                    count = collision_results.candidate_count;
                    hit->src.member = node;
                    hit->category = category;
                    hit->box = &master->box;
                    if (count < 19)
                        collision_results.candidate_count = count + 1;
                    count = collision_results.candidate_count;
                    hit = &collision_results.candidates[count];
                }
            }
        }
        node = node->next;
    }
}

static sint32 iLOSGeometry_IsIntersectPoint2CoplanarAnimFace(const VEC3 *point, const COLLISION_FACE *polygon, sint32 tolerance)
{
    FUNCTION_MARKER(0x80078254, "SCUS_942.40");
    const SVECTOR *normal = polygon->normal;
    sint32 count = polygon->vertex_count;
    sint32 ax = normal->vx < 0 ? -normal->vx : (sint32)normal->vx;
    sint32 az = normal->vz < 0 ? -normal->vz : (sint32)normal->vz;
    sint32 ay = normal->vy < 0 ? -normal->vy : (sint32)normal->vy;
    uint32 u_axis, v_axis, u, v;
    VEC2 proj[4];
    sint32 idx;
    if (count > 4)
    {
        DEBUG_OUTPUT(fprintf(stderr, "Invalid polygon vertex count %d in 80078254\n", count));
        abort();
    }
    if (ax >= ay && ax >= az)
    {
        sint32 negative = normal->vx < 0;
        u_axis = negative ? 2 : 4;
        v_axis = negative ? 4 : 2;
    }
    else if (ay >= az)
    {
        sint32 negative = normal->vy < 0;
        u_axis = negative ? 4 : 0;
        v_axis = negative ? 0 : 4;
    }
    else
    {
        sint32 negative = normal->vz < 0;
        u_axis = negative ? 0 : 2;
        v_axis = negative ? 2 : 0;
    }
    u = point->u[u_axis / 2];
    v = point->u[v_axis / 2];
    for (idx = 0; idx < count; ++idx)
    {
        const SVECTOR *vertex = polygon->vertices[idx];
        proj[idx].v[0] = u_axis == 0 ? vertex->vx : u_axis == 2 ? vertex->vy : vertex->vz;
        proj[idx].v[1] = v_axis == 0 ? vertex->vx : v_axis == 2 ? vertex->vy : vertex->vz;
    }
    for (idx = 0; idx < count; ++idx)
    {
        sint32 next_idx = idx + 1 == count ? 0 : idx + 1;
        VEC3 edge_normal;
        sint32 len;
        edge_normal.u[0] = proj[idx].v[1] - (uint32)proj[next_idx].v[1];
        edge_normal.u[1] = 0;
        edge_normal.u[2] = proj[next_idx].v[0] - (uint32)proj[idx].v[0];
        if (!approximate_edges)
        {
            EGSMath_VectorModulus(&edge_normal, &len);
            if (len <= 0)
                len = 1;
        }
        else
        {
            sint32 abs_x = (sint32)edge_normal.u[0] < 0 ? -(sint32)edge_normal.u[0] : (sint32)edge_normal.u[0];
            sint32 abs_z = (sint32)edge_normal.u[2] < 0 ? -(sint32)edge_normal.u[2] : (sint32)edge_normal.u[2];
            sint32 sum = abs_x + abs_z;
            sint32 diff = abs_x >= abs_z ? abs_x - abs_z : abs_z - abs_x;
            sint32 half_sum = sum >> 1;
            sint32 quarter = sum >> 2;
            if (diff < half_sum)
                len = sum - quarter;
            else if (half_sum + quarter >= diff)
                len = sum - (sum >> 3);
            else
                len = sum;
            if (len < 2)
                len = 1;
        }
        if ((sint32)((uint32)tolerance * (uint32)len) < (sint32)((u - proj[idx].v[0]) * edge_normal.u[0] + (v - proj[idx].v[1]) * edge_normal.u[2]))
            return 0;
    }
    return 1;
}

static uint32 LOSGeometry_GetIntersectLine2AnimFacePlane(const VEC4 ray[2], COLLISION_FACE *face, VEC4 *pos_ret, VEC3 *n_ret)
{
    VEC3 edge0, edge1;
    uint32 idx = 0, miss = 0, den_dot = 0;
    sint32 den;
    FUNCTION_MARKER(0x80078724, "SCUS_942.40");
    if ((sint32)face->vertex_count > 0)
    {
        do
        {
            SVECTOR *vertex = face->vertices[idx];
            vertex->vy = (sint16)(uint16)(0u - (uint16)vertex->vy);
            sint32 count = face->vertex_count;
            ++idx;
            if ((sint32)idx >= count)
                break;
        } while (1);
    }
    for (idx = 0; idx < 3; ++idx)
    {
        const SVECTOR *tip = face->vertices[2], *base = face->vertices[1];
        sint32 tip_coord = idx == 0 ? tip->vx : idx == 1 ? tip->vy : tip->vz;
        sint32 base_coord = idx == 0 ? base->vx : idx == 1 ? base->vy : base->vz;
        edge0.u[idx] = tip_coord - base_coord;
    }
    for (idx = 0; idx < 3; ++idx)
    {
        const SVECTOR *tip = face->vertices[0], *base = face->vertices[1];
        sint32 tip_coord = idx == 0 ? tip->vx : idx == 1 ? tip->vy : tip->vz;
        sint32 base_coord = idx == 0 ? base->vx : idx == 1 ? base->vy : base->vz;
        edge1.u[idx] = tip_coord - base_coord;
    }
    {
        VEC3 cross;
        vector_cross_integer(&edge0, &edge1, &cross);
        for (idx = 0; idx < 3; ++idx)
        {
            n_ret->u[idx] = cross.v[idx];
        }
        LOSVectorNormal(n_ret, n_ret);
    }
    face->normal->vx = (sint16)(uint16)n_ret->u[0];
    face->normal->vy = (sint16)(uint16)n_ret->u[1];
    face->normal->vz = (sint16)(uint16)n_ret->u[2];
    for (idx = 0; idx < 3; ++idx)
    {
        den_dot += ray[1].u[idx] * n_ret->u[idx];
    }
    den = collision_shift12((sint32)den_dot);
    if (den)
    {
        VEC3 anchor, offset;
        VEC3 step;
        sint32 num;
        for (idx = 0; idx < 3; ++idx)
        {
            const SVECTOR *vertex = face->vertices[1];
            anchor.u[idx] = (idx == 0 ? vertex->vx : idx == 1 ? vertex->vy : vertex->vz);
        }
        for (idx = 0; idx < 3; ++idx)
        {
            offset.u[idx] = anchor.u[idx] - ray[0].u[idx];
        }
        uint32 num_dot = 0;
        for (idx = 0; idx < 3; ++idx)
        {
            num_dot += offset.u[idx] * n_ret->u[idx];
        }
        num = collision_shift12((sint32)num_dot);
        for (idx = 0; idx < 3; ++idx)
        {
            step.v[idx] = EGSMathFIXDiv((sint32)ray[1].u[idx], den);
        }
        for (idx = 0; idx < 3; ++idx)
        {
            step.v[idx] = EGSMathFIXMul(step.v[idx], num);
        }
        for (idx = 0; idx < 3; ++idx)
        {
            pos_ret->u[idx] = ray[0].u[idx] + step.v[idx];
        }
    }
    else
    {
        VEC4 origin;
        for (idx = 0; idx < 4; ++idx)
        {
            origin.u[idx] = ray[0].u[idx];
        }
        for (idx = 0; idx < 4; ++idx)
        {
            pos_ret->u[idx] = origin.u[idx];
        }
        miss = 1;
    }
    if (!miss)
    {
        sint32 tolerance = 4;
        if (angle_tolerance)
        {
            VEC3 dir;
            sint32 alignment;
            uint32 dot = 0;
            for (idx = 0; idx < 3; ++idx)
            {
                dir.v[idx] = ray[1].u[idx];
            }
            GTEMath_VectorNormal(&dir, &dir);
            for (idx = 0; idx < 3; ++idx)
            {
                dot += EGSMathFIXMul(dir.v[idx], (sint32)n_ret->u[idx]);
            }
            alignment = dot;
            if (alignment < 0)
                alignment = 0 - dot;
            if (alignment <= 0)
                alignment = 0;
            else if (alignment >= 4097)
                alignment = 4096;
            tolerance += (27 * (4096 - alignment)) >> 12;
        }
        miss = (uint8)iLOSGeometry_IsIntersectPoint2CoplanarAnimFace(&pos_ret->xyz, face, tolerance) != 1;
    }
    idx = 0;
    if ((sint32)face->vertex_count > 0)
    {
        do
        {
            SVECTOR *vertex = face->vertices[idx];
            vertex->vy = (sint16)(uint16)(0u - (uint16)vertex->vy);
            sint32 count = face->vertex_count;
            ++idx;
            if ((sint32)idx >= count)
                break;
        } while (1);
    }
    face->normal->vy = (sint16)(uint16)(0u - (uint16)face->normal->vy);
    return miss;
}

static sint32 LosTransformFaceToWorld(SVECTOR vertices[3], const MATRIX *matrix)
{
    FUNCTION_MARKER(0x80078BD0, "SCUS_942.40");
    VEC3 pos;
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        VEC3 local, t;
        pos.u[0] = vertices[idx].vx;
        pos.u[1] = vertices[idx].vy;
        pos.u[2] = vertices[idx].vz;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            local.v[axis] = pos.u[axis];
        }
        EGSGeometry_TransformVector(&local, matrix, &t);
        pos.u[0] = t.v[0] + (uint32)matrix->t[0];
        pos.u[1] = t.v[1] + (uint32)matrix->t[1];
        pos.u[2] = t.v[2] + (uint32)matrix->t[2];
        vertices[idx].vx = (sint16)pos.u[0];
        vertices[idx].vy = (sint16)pos.u[1];
        vertices[idx].vz = (sint16)pos.u[2];
    }
    return (sint32)pos.u[2];
}

static sint32 LOSSortHits(void)
{
    FUNCTION_MARKER(0x80078DF4, "SCUS_942.40");
    uint32 idx = 0;
    COLLISION_CANDIDATE *hit = collision_results.candidates;
    uint32 count;
    collision_results.sorted_count = 0;
    LOSSetupGTE(&world_origin_frame.world);
    if (collision_results.candidate_count)
    {
        do
        {
            uint8 actor_hit = hit->category == 1;
            uint32 depth = LOSCalculateZ((uint16)hit->proj.pos.u[0], ((sint32)hit->proj.pos.u[1]), ((sint32)hit->proj.pos.u[2]));
            uint8 near_filter = collision_results.near_filter;
            hit->proj.depth = depth;
            if (!near_filter || hit->category != 0 || depth >= 80)
            {
                if (actor_hit)
                {
                    uint32 id = (uint16)hit->proj.anim->sort_mode & 0x3FF;
                    LEVEL_OBJECT_TABLE objects = level_object_table();
                    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
                    if (actor && actor->runtime_flags[2] - 1u < 2)
                    {
                        ANIMATION *anim = actor->animation;
                        FRAME *frame = anim->frame;
                        hit->proj.depth = LOSCalculateZ((uint16)frame->world.t[0], (sint32)(0u - frame->world.t[1]), frame->world.t[2]);
                    }
                }
                depth = hit->proj.depth;
                if (depth >= 33 && actor_hit)
                    hit->proj.depth = depth - 32;
                if (hit->proj.depth)
                {
                    uint32 sorted_idx = collision_results.sorted_count;
                    collision_results.sorted_count = sorted_idx + 1;
                    collision_results.sorted[sorted_idx] = hit;
                }
            }
            count = collision_results.candidate_count;
            ++idx;
            ++hit;
        } while (idx < count);
    }
    if (collision_results.sorted_count < 2)
        return 1;
    for (;;)
    {
        uint32 swaps = 0;
        COLLISION_CANDIDATE **left = collision_results.sorted;
        COLLISION_CANDIDATE **right = collision_results.sorted + 1;
        uint32 limit = collision_results.sorted_count - 1;
        idx = 0;
        do
        {
            COLLISION_CANDIDATE *hit0 = *left;
            COLLISION_CANDIDATE *hit1 = *right;
            if (hit1->proj.depth < hit0->proj.depth)
            {
                ++swaps;
                *left = hit1;
                *right = hit0;
            }
            ++right;
            ++idx;
            ++left;
        } while (idx < limit);
        if (!swaps)
            return 0;
    }
}

static sint32 LOSVerifyHits(COLLISION_QUERY *query)
{
    FUNCTION_MARKER(0x8007903C, "SCUS_942.40");
    uint32 hit_count;
    uint32 reply;
    collision_results.window_count = 0;
    LOSSortHits();
    if (!collision_results.sorted_count)
        return 0;
    {
        if (collision_results.sorted[0]->proj.depth < ((uint32)(sint16)collision_results.end_depth))
        {
            COLLISION_CANDIDATE *hit = collision_results.sorted[0];
            uint32 prim_words[4];
            VEC4 pos, n;
            uint32 idx;
            query->hit = 1;
            if (hit->category == 0)
            {
                query->metadata.kind = COLLISION_METADATA_PRIMITIVE;
                animation_res_file_read(hit->src.prim.res, hit->src.prim.offset, prim_words, sizeof(prim_words));
                for (idx = 0; idx < 4; ++idx)
                {
                    query->metadata.prim_words[idx] = prim_words[idx];
                }
                animation_res_file_read(hit->src.prim.res, hit->src.prim.offset + 16, &query->metadata.prim_words[4], sizeof(query->metadata.prim_words[4]));
            }
            else
            {
                query->metadata.kind = COLLISION_METADATA_MEMBER;
                query->metadata.member = *hit->src.member;
            }
            for (idx = 0; idx < 4; ++idx)
            {
                pos.u[idx] = hit->proj.pos.u[idx];
            }
            for (idx = 0; idx < 4; ++idx)
            {
                query->pos.u[idx] = pos.u[idx];
            }
            for (idx = 0; idx < 4; ++idx)
            {
                n.u[idx] = hit->proj.n.u[idx];
            }
            for (idx = 0; idx < 4; ++idx)
            {
                query->n.u[idx] = n.u[idx];
            }
        }
    }
    hit_count = collision_results.sorted_count;
    reply = hit_count;
    if (hit_count)
    {
        uint32 idx = 0;
        uint32 depth_limit = (uint32)(sint16)collision_results.end_depth;
        COLLISION_CANDIDATE **cursor = collision_results.sorted;
        do
        {
            COLLISION_CANDIDATE *hit = *cursor;
            reply = depth_limit < hit->proj.depth;
            if (!reply)
            {
                reply = hit->proj.depth < depth_limit + 20;
                if (hit->category == 2)
                {
                    if (reply)
                    {
                        uint32 window_idx = collision_results.window_count;
                        COLLISION_MEMBER *node;
                        collision_results.window_count = window_idx + 1;
                        node = hit->src.member;
                        collision_results.windows[window_idx] = node->item.target.actor;
                    }
                    ++idx;
                    reply = idx < hit_count;
                    ++cursor;
                    continue;
                }
            }
            collision_results.sel = hit;
            return (sint32)reply;
        } while (reply);
    }
    return (sint32)reply;
}

static sint32 EGSDisplayLOSSectorPolys(ANIMATION_RESOURCE *res, uint32 force_scan, uint32 include_marked)
{
    uint32 projected_xy[EMD_PROJECTED_VERTEX_CAPACITY];
    FUNCTION_MARKER(0x800D6C14, "SCUS_942.40");
    for (uint32 geometry_idx = 0; geometry_idx < res->sector_count; ++geometry_idx)
    {
        EMD_GEOMETRY_VIEW geometry;
        emd_geometry_open(&geometry, res, geometry_idx);
        ++collision_results.tested_geometry;
        if (!force_scan)
        {
            sint32 z0 = geometry.header.z0;
            sint32 z1 = geometry.header.z1;
            uint32 packed_y = (uint32)((geometry.header.y1 + geometry.header.y0) >> 1) << 16;
            uint32 left_xy = geometry.header.x0 & 0xFFFF | packed_y;
            uint32 right_xy = geometry.header.x1 & 0xFFFF | packed_y;
            xport_gte_write_data(0, left_xy);
            xport_gte_write_data(1, z0);
            xport_gte_write_data(2, left_xy);
            xport_gte_write_data(3, z1);
            xport_gte_write_data(4, right_xy);
            xport_gte_write_data(5, z0);
            xport_gte_execute(0x280030);
            uint32 depth0 = xport_gte_read_data(17);
            uint32 depth1 = xport_gte_read_data(18);
            uint32 depth2 = xport_gte_read_data(19);
            uint32 scr0 = xport_gte_read_data(12);
            uint32 scr1 = xport_gte_read_data(13);
            uint32 scr2 = xport_gte_read_data(14);
            xport_gte_write_data(0, right_xy);
            xport_gte_write_data(1, z1);
            xport_gte_execute(0x180001);
            uint32 depth3 = xport_gte_read_data(19);
            uint32 sum = polygon_checked_add(depth0, depth1, 0x800D6D18);
            sum = polygon_checked_add(sum, depth2, 0x800D6D1C);
            sum = polygon_checked_add(sum, depth3, 0x800D6D20);
            if (!sum)
                continue;
            if (depth0 && depth1)
            {
                uint32 scr3 = xport_gte_read_data(14);
                if (depth2 && depth3 && !((scr0 ^ scr1 | scr0 ^ scr2 | scr0 ^ scr3) & 0x8000))
                    continue;
            }
        }
        ++collision_results.accepted_geometry;
        sint32 triplets = (geometry.header.vertex_count + 2) / 3;
        uint32 vertex_offset = geometry.vertices_offset;
        uint32 projected_count = 0;
        do
        {
            uint32 vertex_words[6];
            animation_res_file_read(res, vertex_offset, vertex_words, sizeof(vertex_words));
            for (uint32 reg = 0; reg != 6; ++reg)
            {
                xport_gte_write_data(reg, vertex_words[reg]);
            }
            xport_gte_execute(0x280030);
            vertex_offset += 24;
            triplets = polygon_checked_add(triplets, 0xFFFFFFFF, 0x800D6DD8);
            projected_xy[projected_count] = xport_gte_read_data(12);
            projected_xy[projected_count + 1] = xport_gte_read_data(13);
            projected_xy[projected_count + 2] = xport_gte_read_data(14);
            projected_count += 3;
        } while (triplets != 0);
        sint32 remaining = geometry.header.polygon_count;
        uint64 prim_offset = (uint64)geometry.file_offset + sizeof(EMD_GEOMETRY_FILE);
        do
        {
            EMD_PRIMITIVE_FILE polygon;
            if (prim_offset > 0xFFFFFFFF)
                abort();
            animation_res_file_read(res, (uint32)prim_offset, &polygon, sizeof(polygon));
            uint32 flags = polygon.uv0_flags;
            if (flags & 0x7FFFFFFF)
            {
                uint32 vertex_offsets[4] = {polygon.uv1_index >> 22 & 0x3FC, polygon.uv2_indices >> 14 & 0x3FC, polygon.uv2_indices >> 22 & 0x3FC, polygon.uv2_indices << 2 & 0x3FC};
                uint32 face_xy[4];
                uint32 vertex_count = flags & 0x80000000 ? 4 : 3;
                for (uint32 idx = 0; idx < vertex_count; ++idx)
                {
                    uint32 vertex_idx = vertex_offsets[idx] / 12;
                    XASSERT(!(vertex_offsets[idx] % 12u) && vertex_idx < (uint32)geometry.header.vertex_count);
                    if (vertex_offsets[idx] % 12 || vertex_idx >= (uint32)geometry.header.vertex_count)
                    {
                        DEBUG_OUTPUT(fprintf(stderr, "SF: collision geometry vertex index exceeds resource\n"));
                        abort();
                    }
                    face_xy[idx] = projected_xy[vertex_idx];
                }
                uint32 sign_changes = face_xy[0] ^ face_xy[1] | face_xy[0] ^ face_xy[2];
                if (flags & 0x80000000)
                    sign_changes |= face_xy[0] ^ face_xy[3];
                if (sign_changes & 0x80000000 && sign_changes & 0x8000)
                {
                    uint32 face_idx = collision_results.terrain_face_count;
                    uint32 cur_flags;
                    animation_res_file_read(res, (uint32)prim_offset, &cur_flags, sizeof(cur_flags));
                    if ((sint32)face_idx < COLLISION_TERRAIN_FACE_COUNT && (include_marked || !(cur_flags & 0x40000000)))
                    {
                        COLLISION_TERRAIN_FACE *face = &collision_results.terrain_faces[face_idx];
                        face->geometry = geometry;
                        face->prim_offset = (uint32)prim_offset;
                        collision_results.terrain_face_count = face_idx + 1;
                    }
                }
            }
            --remaining;
            prim_offset += sizeof(EMD_PRIMITIVE_FILE);
        } while (remaining > 0);
    }
    return 0;
}

sint32 LOSGetGobjLOSTestPoint(GAME_OBJECT *actor, VEC3 *pos_ret)
{
    ANIMATION *anim;
    uint32 z, y;
    FUNCTION_MARKER(0x8003A2A8, "SCUS_942.40");
    if (actor->runtime_flags[2] - 1u < 2 && (anim = actor->animation, (anim->master->flags & 0x400000) != 0) && (anim->flags[0] & 0x10u) == 0 && actor->movement != NULL)
    {
        pos_ret->u[0] = anim->parts[0]->world.t[0];
        pos_ret->u[1] = (actor->animation)->parts[0]->world.t[1];
        y = 0 - pos_ret->u[1];
        z = (actor->animation)->parts[0]->world.t[2];
        y -= 8;
    }
    else
    {
        pos_ret->u[0] = actor->animation->frame->world.t[0];
        pos_ret->u[1] = actor->animation->frame->world.t[1];
        z = actor->animation->frame->world.t[2];
        y = 0 - pos_ret->u[1];
    }
    pos_ret->u[1] = y;
    pos_ret->u[2] = z;
    return (sint32)y;
}

uint32 actor_collision_direction(const ACTOR_COLLISION_QUERY *request)
{
    VEC3 delta;
    VEC4 end;
    ACTOR_COLLISION_QUERY ray = *request;
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        delta.u[idx] = EGSMathFIXMul(request->vector->v[idx], request->len);
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        end.v[idx] = request->origin->v[idx] + delta.u[idx];
    }
    end.v[3] = 0; /* sf-segment-wrapper-private-fourths repair */
    ray.vector = &end;
    return (uint8)actor_segment(&ray);
}

static sint32 los_half(uint32 val)
{
    if ((sint32)val < 0)
        return (sint32)(0u - ((sint32)(0 - val) >> 1));
    return (sint32)val >> 1;
}

static void los_copy(const VEC4 *src, VEC4 *dst)
{
    uint32 x = src->u[0], y = src->u[1], z = src->u[2], w = src->u[3];
    dst->u[0] = x;
    dst->u[1] = y;
    dst->u[2] = z;
    dst->u[3] = w;
}

static sint32 projectile(const ACTOR_COLLISION_QUERY *request, const VEC4 *origin_override, const VEC4 *end_override, GAME_OBJECT *actor_override, uint8 *miss_ret, VEC4 *pos_ret, VEC3 *n_ret)
{
    uint32 idx;
    VEC4 origin;
    VEC3 delta, midpoint;
    sint32 len, half_len;
    COLLISION_QUERY query = {0}; /* sf-segment-mode1-private-initialization repair */
    const VEC4 *start = origin_override ? origin_override : request->origin;
    for (idx = 0; idx < 4; ++idx)
    {
        origin.u[idx] = start->u[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        const VEC4 *end = end_override ? end_override : request->vector;
        start = origin_override ? origin_override : request->origin;
        delta.u[idx] = end->u[idx] - start->u[idx];
    }
    EGSMath_VectorModulus(&delta, &len);
    half_len = los_half(len);
    for (idx = 0; idx < 3; ++idx)
    {
        midpoint.u[idx] = origin.u[idx] + los_half(delta.u[idx]);
    }
    query.sector = (sint16)level_current_sector;
    for (idx = 0; idx < 4; ++idx)
    {
        query.seg[0].u[idx] = origin.u[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        query.seg[1].u[idx] = delta.u[idx];
    }
    query.actor = origin_override ? actor_override : request->actor;
    query.excluded = origin_override ? NULL : request->excluded;
    query.exclusion_present = origin_override ? 0 : request->exclusion_present;
    query.hit = 0;
    for (idx = 0; idx < 4; ++idx)
    {
        const VEC4 *end = end_override ? end_override : request->vector;
        query.pos.u[idx] = end->u[idx];
    }
    query.metadata.kind = COLLISION_METADATA_EXCLUSION;
    query.metadata.exclusion.actor = origin_override ? NULL : request->excluded;
    query.metadata.exclusion.present = query.metadata.exclusion.actor != NULL || (origin_override ? 0 : request->exclusion_present);
    GTELOSLoop(&query, 1, 0);
    {
        uint8 *miss = origin_override ? miss_ret : request->miss;
        if (miss)
            *miss = query.hit != 1;
        VEC4 *pos = origin_override ? pos_ret : request->pos;
        if (pos)
            los_copy(&query.pos, pos);
        if (origin_override)
        {
            VEC3 *n = n_ret;
            if (n && query.hit == 1)
            {
                uint32 x = query.n.u[0], y = query.n.u[1], z = query.n.u[2];
                n->u[0] = x;
                n->u[1] = y;
                n->u[2] = z;
            }
        }
        else
        {
            VEC4 *n = request->n;
            if (n && query.hit == 1)
                los_copy(&query.n, n);
        }
        if (!origin_override && request->metadata)
            *request->metadata = query.metadata;
    }
    return 0;
}

static sint32 _LOSPoint2PointCollide(const ACTOR_COLLISION_QUERY *request)
{
    FUNCTION_MARKER(0x8003ACA0, "SCUS_942.40");
    return projectile(request, NULL, NULL, NULL, NULL, NULL, NULL);
}

uint32 projectile_collision(const VEC4 *origin, const VEC4 *end, GAME_OBJECT *actor, uint8 *miss_ret, VEC4 *pos_ret, VEC3 *n_ret)
{
    return projectile(0, origin, end, actor, miss_ret, pos_ret, n_ret);
}

static sint32 segment(const VEC4 *origin_override, const VEC4 *end_override, const ACTOR_COLLISION_QUERY *request, const TARGET_RAY *target)
{
    uint32 idx;
    VEC4 origin;
    VEC3 delta, midpoint;
    sint32 len, half_len;
    COLLISION_QUERY query = {0}; /* sf-segment-query-private-initialization repair */
    const VEC4 *start = origin_override;
    const VEC4 *end = end_override;
    for (idx = 0; idx < 4; ++idx)
    {
        origin.u[idx] = start->u[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        delta.u[idx] = end->u[idx] - start->u[idx];
    }
    EGSMath_VectorModulus(&delta, &len);
    half_len = los_half(len);
    for (idx = 0; idx < 3; ++idx)
    {
        midpoint.u[idx] = origin.u[idx] + los_half(delta.u[idx]);
    }
    query.sector = (sint16)level_current_sector;
    for (idx = 0; idx < 4; ++idx)
    {
        query.seg[0].u[idx] = origin.u[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        query.seg[1].u[idx] = delta.u[idx];
    }
    query.actor = request ? request->actor : target->actor;
    query.excluded = request ? request->excluded : target->excluded;
    query.exclusion_present = request ? request->exclusion_present : target->exclusion_present;
    query.hit = 0;
    for (idx = 0; idx < 4; ++idx)
    {
        query.pos.u[idx] = end->u[idx];
    }
    query.metadata.kind = COLLISION_METADATA_EXCLUSION;
    query.metadata.exclusion.actor = request ? request->excluded : target->excluded;
    query.metadata.exclusion.present = query.metadata.exclusion.actor != NULL || (request ? request->exclusion_present : target->exclusion_present);
    GTELOSLoop(&query, 0, request ? request->include_marked : target->include_marked);
    {
        uint8 *miss = request ? request->miss : target->miss;
        if (miss)
            *miss = query.hit != 1;
    }
    {
        VEC4 *pos = request ? request->pos : target->pos;
        if (pos)
        {
            uint32 x = query.pos.u[0], y = query.pos.u[1];
            uint32 z = query.pos.u[2], w = query.pos.u[3];
            pos->u[0] = x;
            pos->u[1] = y;
            pos->u[2] = z;
            pos->u[3] = w;
            {
                VEC4 *n = request ? request->n : target->n;
                if (n && query.hit == 1)
                    for (idx = 0; idx < 4; ++idx)
                    {
                        n->u[idx] = query.n.u[idx];
                    }
            }
            {
                COLLISION_METADATA *metadata = request ? request->metadata : target->metadata;
                if (metadata)
                    *metadata = query.metadata;
            }
        }
    }
    if (request ? request->has_window && request->window : target->has_window && target->window)
    {
        query.hit = 0;
        query.metadata = (COLLISION_METADATA){0};
        WindowLOSLoop(&query);
        {
            uint32 window_count = collision_results.window_count;
            uint8 *has_window_ret = request ? request->has_window : target->has_window;
            *has_window_ret = window_count != 0;
        }
        collision_results.window.item.kind = 2;
        collision_results.window.item.target.actor = collision_results.windows[0];
        {
            COLLISION_MEMBER *window = request ? request->window : target->window;
            *window = collision_results.window;
        }
    }
    return 0;
}

static sint32 _LOSPoint2Point(const ACTOR_COLLISION_QUERY *request)
{
    FUNCTION_MARKER(0x8003A3C8, "SCUS_942.40");
    return segment(request->origin, request->vector, request, NULL);
}

static sint32 segment_vectors(const ACTOR_COLLISION_QUERY *request, const VEC4 *origin, const VEC4 *end)
{
    return segment(origin ? origin : request->origin, end ? end : request->vector, request, NULL);
}

uint32 actor_segment(const ACTOR_COLLISION_QUERY *query)
{
    return (uint32)segment(query->origin, query->vector, query, NULL);
}

void radial_segment(const VEC4 *origin, const VEC4 *end)
{
    uint8 miss;
    ACTOR_COLLISION_QUERY query = {0};
    query.origin = origin;
    query.vector = end;
    query.miss = &miss;
    actor_segment(&query);
}

static uint8 target_segment(const TARGET_RAY *request, const VEC4 *end)
{
    return (uint8)segment(request->origin, end, NULL, request);
}

uint32 segment_hit(const VEC4 *origin, const VEC4 *end, GAME_OBJECT *actor, GAME_OBJECT *excluded, uint8 *miss_ret, VEC4 *pos_ret, VEC4 *n_ret)
{
    ACTOR_COLLISION_QUERY query = {0};
    query.actor = actor;
    query.excluded = excluded;
    query.miss = miss_ret;
    query.pos = pos_ret;
    query.n = n_ret;
    return (uint32)segment(origin, end, &query, NULL);
}

#include "npc.h"

#include "actor.h"

#include "damage.h"

typedef struct
{
    GAME_OBJECT *actor;
    GAME_OBJECT *excluded;
    VECTOR ray[2];
    VEC4 anchor;
    sint32 limit;
    uint32 half_width;
    uint8 blocked;
} COLLISION_LOS_QUERY;

typedef struct TRIGGER_VOLUME
{
    VEC4 pos;
    GAME_OBJECT *actor;
    sint32 radius;
} TRIGGER_VOLUME;

typedef sint32 (*TRIGGER_PREFILTER)(const COLLISION_GROUP *grp, uint8 *accepted_ret);
typedef sint32 (*TRIGGER_TEST)(const COLLISION_ITEM *item, TRIGGER_VOLUME *volume, uint8 *accepted_ret);

typedef struct TRIGGER_QUERY
{
    uint16 sector;
    uint32 mode;
    uint8 stop_on_accept;
    TRIGGER_PREFILTER prefilter;
    TRIGGER_TEST test;
    TRIGGER_VOLUME volume;
} TRIGGER_QUERY;

static sint32 collision_detector_collect_contacts(GAME_OBJECT *actor, COLLISION_DETECTOR *detector, sint32 max_distance, COLLISION_CONTACT **contacts, uint32 *count_ret);
static sint32 collision_check_actor_hotboxes(GAME_OBJECT *actor);
/* main 800122b4: complete default motion vector */
static const VEC4 zero_motion = {
    .u = {0, 0, 0, 0}
};

static void GameSysRestartLevel(void);

PLAYER_COLLISION_STATE player_collision;
uint8 electric_fence_enabled;
uint8 hotbox_actions_enabled;

static ANIMATION_FACE support_face;
static SVECTOR support_vertices[4];

static sint32 CollisionGobjGetGrabInfo(GAME_OBJECT *actor, COLLISION_STATE **col_ret)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x8006E084, "SCUS_942.40");
    if (!actor)
        return 0;
    movement = actor->movement;
    if (!movement)
        return 0;
    *col_ret = movement->collision;
    return 1;
}

static sint32 CollisionGobjSetMode(GAME_OBJECT *actor, const uint32 mode[1])
{
    COLLISION_STATE *col;
    uint32 next_mode;
    FUNCTION_MARKER(0x8006E0B8, "SCUS_942.40");
    col = actor->movement->collision;
    next_mode = *mode;
    col->mode = next_mode;
    return 1;
}

sint32 CollisionGobjInit(GAME_OBJECT *actor, const uint32 mode[1])
{
    ACTOR_MOVEMENT *movement;
    COLLISION_STATE *col;
    uint32 axis;
    FUNCTION_MARKER(0x8006E150, "SCUS_942.40");
    if (!actor || !actor->movement)
        return 0;
    CollisionGobjBasicInit(actor, (sint32)0x80000001, -1, -1, -1, -1);
    movement = actor->movement;
    col = memory_alloc(sizeof(*col));
    movement->collision = col;
    if (!col)
        return 0;
    col->grab = NULL;
    for (axis = 0; axis < 3; ++axis)
    {
        movement->collision->impulse.u[axis] = 0;
    }
    movement->collision->impulse_enabled = 1;
    for (axis = 0; axis < 3; ++axis)
    {
        movement->collision->impulse_axes[axis] = 0;
    }
    movement->collision->contact = NULL;
    movement->collision->push = NULL;
    movement->collision->hip = NULL;
    /* initialize the absent suspended detector before its first restore */
    movement->collision->suspended = NULL;
    movement->collision->secondary = NULL;
    movement->collision->detectors = NULL;
    movement->collision->ground = NULL;
    movement->collision->sliding = 0;
    CollisionGobjSetMode(actor, mode);
    return 1;
}

static sint32 CollisionGobjGetPushDetectorList(GAME_OBJECT *actor, COLLISION_DETECTOR **head_ret)
{
    COLLISION_STATE *col;
    COLLISION_DETECTOR *head;
    FUNCTION_MARKER(0x8006E4A4, "SCUS_942.40");
    if ((uint8)CollisionGobjGetGrabInfo(actor, &col) == 0 || !col)
        return 0;
    head = col->detectors;
    *head_ret = head;
    return 1;
}

sint32 CollisionGobjSetPushDetectorList(GAME_OBJECT *actor, COLLISION_DETECTOR *head)
{
    COLLISION_STATE *col;
    FUNCTION_MARKER(0x8006E4FC, "SCUS_942.40");
    if ((uint8)CollisionGobjGetGrabInfo(actor, &col) == 0 || !col)
        return 0;
    col->detectors = head;
    return 1;
}

static sint32 collision_grab_select_part(GAME_OBJECT *actor, COLLISION_GRAB_REQUEST *request)
{
    COLLISION_GRAB_REQUEST *sel = request;
    sint32 success = 1;
    COLLISION_STATE *col;
    FUNCTION_MARKER(0x8006EB60, "SCUS_942.40");
    if (request != 0)
    {
        COLLISION_GRAB_REQUEST *prev;
        sint32 prev_part = -1;
        prev = actor->movement->collision->grab;
        request->elapsed = 0;
        if (prev != 0)
            prev_part = prev->part;
        if (request->retain_part != 0 && prev_part >= 0)
            request->part = prev_part;
        else
            request->part = request->requested_part;
        if (request->part >= 15)
        {
            sel = 0;
            success = 0;
        }
        else
        {
            request->callback = 0;
            request->callback_request = 0;
            if (request->part == (uint32)prev_part)
            {
                VEC4 anchor, pos;
                uint32 idx;
                request->anchor_valid = prev->anchor_valid;
                for (idx = 0; idx < 4; ++idx)
                {
                    anchor.u[idx] = prev->anchor.u[idx];
                }
                for (idx = 0; idx < 4; ++idx)
                {
                    request->anchor.u[idx] = anchor.u[idx];
                }
                for (idx = 0; idx < 4; ++idx)
                {
                    pos.u[idx] = prev->pos.u[idx];
                }
                for (idx = 0; idx < 4; ++idx)
                {
                    request->pos.u[idx] = pos.u[idx];
                }
            }
            else
                request->anchor_valid = 0;
        }
    }
    col = actor->movement->collision;
    col->grab = sel;
    return success;
}

static sint32 CollisionGobjSetModeGrab(GAME_OBJECT *actor, COLLISION_GRAB_REQUEST *request)
{
    ACTOR_MOVEMENT *movement;
    COLLISION_STATE *col;
    FUNCTION_MARKER(0x8006EC64, "SCUS_942.40");
    if (actor == 0)
        return 0;
    movement = actor->movement;
    if (movement == 0 || movement->collision == 0 || (uint8)collision_grab_select_part(actor, request) == 0)
        return 0;
    col = actor->movement->collision;
    if (request == 0)
    {
        if (col->mode == 1)
            col->mode = col->prev_mode;
    }
    else
    {
        if (col->mode != 1)
            col->prev_mode = col->mode;
        col = actor->movement->collision;
        col->mode = 1;
    }
    return 1;
}

static void CollisionGobjSetModeEdgeGrab(GAME_OBJECT *actor, COLLISION_GRAB_REQUEST *request)
{
    ACTOR_MOVEMENT *movement;
    CHARACTER_MOVEMENT *character;
    FRAME *part;
    const MATRIX *matrix;
    uint32 world_y, along_edge, idx;
    VEC4 edge_n, anchor;
    VEC3 delta;
    VEC4 facing;
    VEC3 pos, origin;
    FRAME edge_frame = {0}; /* sf-animation-plane-private-initialization repair */
    uint32 neg_nx, neg_nz, numerator, denominator, edge_y;
    VEC3 dir;
    sint32 edge_t;
    volatile uint32 unused_axis_word;
    FUNCTION_MARKER(0x8006F288, "SCUS_942.40");
    if (!request || !actor)
        return;
    movement = actor->movement;
    if (!movement)
        return;
    character = movement->character;
    facing.v[3] = 0; /* sf-animation-plane-private-initialization repair */
    if (request->edge_facing)
    {
        if (request->edge_facing == 1)
        {
            facing.v[0] = 0 - character->edge_normal.u[0];
            facing.v[1] = 0 - character->edge_normal.u[1];
            facing.v[2] = 0 - character->edge_normal.u[2];
        }
        else
        {
            for (idx = 0; idx < 4; ++idx)
            {
                facing.v[idx] = character->edge_normal.u[idx];
            }
        }
    }
    if (request->align_edge == 1 && !request->anchor_valid)
    {
        part = (actor->animation)->parts[request->part];
        if (!request->offset.v[0] && !request->offset.v[1] && !request->offset.v[2])
        {
            pos.v[0] = (uint32)part->world.t[0];
            world_y = part->world.t[1];
            pos.v[2] = (uint32)part->world.t[2];
            pos.v[1] = 0 - world_y;
        }
        else
            frame_transform_point(&request->offset.xyz, &part->world, NULL, &pos);
        if (request->edge_facing)
        {
            origin.v[0] = (uint32)actor->animation->frame->world.t[0];
            world_y = actor->animation->frame->world.t[1];
            origin.v[2] = (uint32)actor->animation->frame->world.t[2];
            origin.v[1] = 0 - world_y;
            frame_set_position(&edge_frame, NULL, &origin);
            frame_set_orientation(&edge_frame, NULL, &facing.xyz, 0);
            matrix = &actor->animation->frame->world;
            frame_transform_point(&pos, NULL, matrix, &pos);
            frame_transform_point(&pos, &edge_frame.world, NULL, &pos);
        }
        for (idx = 0; idx < 4; ++idx)
        {
            edge_n.u[idx] = character->edge_normal.u[idx];
        }
        neg_nx = 0 - edge_n.u[0];
        neg_nz = 0 - edge_n.u[2];
        numerator = (pos.v[2] - character->edge_origin.u[2]) * neg_nx;
        numerator -= (pos.v[0] - character->edge_origin.u[0]) * neg_nz;
        denominator = neg_nx * character->edge_dir.u[2] - neg_nz * character->edge_dir.u[0];
        if (denominator)
        {
            edge_t = EGSMathFIXDiv((sint32)numerator, (sint32)denominator);
            edge_y = EGSMathFIXMul((sint32)character->edge_dir.u[1], edge_t);
            edge_y += character->edge_origin.u[1];
            anchor.u[0] = EGSMathFIXMul((sint32)character->edge_dir.u[0], edge_t);
            unused_axis_word = character->edge_dir.u[1];
            anchor.u[2] = EGSMathFIXMul((sint32)character->edge_dir.u[2], edge_t);
            anchor.u[0] += character->edge_origin.u[0];
            anchor.u[2] += character->edge_origin.u[2];
            anchor.u[1] = edge_y + request->edge_offset.u[1];
            anchor.u[3] = 0; /* sf-animation-plane-private-initialization repair */
            if (request->edge_offset.u[0] || request->edge_offset.u[2])
            {
                dir.v[0] = character->edge_dir.u[0];
                dir.v[1] = character->edge_dir.u[1];
                dir.v[2] = character->edge_dir.u[2];
                unused_axis_word = character->edge_dir.u[3];
                dir.v[1] = 0;
                GTEMath_VectorNormal(&dir, &dir);
                for (idx = 0; idx < 3; ++idx)
                {
                    along_edge = request->edge_offset.u[0];
                    delta.u[idx] = EGSMathFIXMul(dir.v[idx], (sint32)along_edge);
                }
                for (idx = 0; idx < 3; ++idx)
                {
                    anchor.u[idx] += delta.u[idx];
                }
                if (request->edge_offset.u[2])
                {
                    delta.u[0] = EGSMathFIXMul((sint32)(0 - (uint32)dir.v[2]), (sint32)request->edge_offset.u[2]);
                    delta.u[1] = EGSMathFIXMul(0, (sint32)request->edge_offset.u[2]);
                    delta.u[2] = EGSMathFIXMul(dir.v[0], (sint32)request->edge_offset.u[2]);
                    for (idx = 0; idx < 3; ++idx)
                    {
                        anchor.u[idx] += delta.u[idx];
                    }
                }
            }
            for (idx = 0; idx < 4; ++idx)
            {
                request->anchor.u[idx] = anchor.u[idx];
            }
            request->anchor_valid = 1;
            request->pos.u[0] = part->world.t[0];
            request->pos.u[1] = part->world.t[1];
            request->pos.u[2] = part->world.t[2];
            request->pos.u[1] = 0 - request->pos.u[1];
        }
    }
    if (request->edge_facing)
    {
        movement = actor->movement;
        if (movement)
        {
            character = movement->character;
            if (character)
                for (idx = 0; idx < 4; ++idx)
                {
                    character->facing.u[idx] = facing.v[idx];
                }
        }
    }
}

sint32 collision_grab_edge_begin(GAME_OBJECT *actor, COLLISION_GRAB_REQUEST *request)
{
    FUNCTION_MARKER(0x8006F818, "SCUS_942.40");
    CollisionGobjSetModeGrab(actor, request);
    request->callback = CollisionGobjSetModeEdgeGrab;
    request->callback_request = request;
    return 1;
}

sint32 CollisionGobjReleaseModeGrabCAS(sint16 id)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    FUNCTION_MARKER(0x8006F854, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    return CollisionGobjSetModeGrab(actor, 0);
}

void CollisionGobjSetPushDetector(GAME_OBJECT *actor, sint32 ordinal)
{
    ACTOR_MOVEMENT *movement;
    COLLISION_STATE *col;
    COLLISION_DETECTOR *detector;
    uint32 idx;
    sint32 min_y, y;
    FUNCTION_MARKER(0x8006DA20, "SCUS_942.40");
    if (!actor)
        return;
    movement = actor->movement;
    if (!movement)
        return;
    col = movement->collision;
    if (!col)
        return;
    if (ordinal < 0)
    {
        min_y = 0x7FFFFFFF;
        detector = col->detectors;
        while (detector)
        {
            y = detector->translation.cur[0].u[1] - detector->radius;
            if (y < min_y)
            {
                min_y = y;
                col->push = detector;
            }
            detector = detector->next;
        }
    }
    else if (!ordinal)
        col->push = NULL;
    else
    {
        idx = 1;
        detector = col->detectors;
        while (idx != (uint32)ordinal && detector)
        {
            ++idx;
            detector = detector->next;
        }
        col->push = detector;
    }
}

static sint32 CollisionDetectorInitParams(COLLISION_DETECTOR *detector, const COLLISION_DETECTOR_SETTINGS *cfg, GAME_OBJECT *actor)
{
    VEC4 origin;
    VEC4 pos;
    VEC4 offset;
    const MATRIX *matrix;
    FUNCTION_MARKER(0x8006E28C, "SCUS_942.40");
    if (!detector)
        return 0;
    detector->matrix = cfg->matrix;
    offset.v[0] = cfg->offset.v[0];
    offset.v[1] = cfg->offset.v[1];
    offset.v[2] = cfg->offset.v[2];
    offset.v[3] = cfg->offset.v[3];
    detector->offset.v[0] = offset.v[0];
    detector->offset.v[1] = offset.v[1];
    detector->offset.v[2] = offset.v[2];
    detector->offset.v[3] = offset.v[3];
    matrix = detector->matrix;
    detector->radius = cfg->radius;
    detector->ny_range[0] = cfg->ny_range[0];
    detector->ny_range[1] = cfg->ny_range[1];
    detector->resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = cfg->resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED];
    detector->resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = cfg->resistance[COLLISION_NORMAL_OUTSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED];
    detector->resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED] = cfg->resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_LOW_SPEED];
    detector->resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED] = cfg->resistance[COLLISION_NORMAL_INSIDE_RANGE][COLLISION_RESISTANCE_HIGH_SPEED];
    frame_transform_point(&detector->offset.xyz, matrix, NULL, &pos.xyz);
    pos.u[3] = 0; /* sf-animation-select-create-private-fourths repair */
    if (actor)
    {
        MovementGobjGetPosition(actor, &origin);
        pos.u[0] -= origin.u[0];
        pos.u[1] -= origin.u[1];
        pos.u[2] -= origin.u[2];
    }
    MovementBasicInfoReset(&detector->translation, &pos);
    MovementBasicInfoReset(&detector->rotation, &zero_motion);
    detector->pos.u[0] = 0;
    detector->pos.u[1] = 0;
    detector->pos.u[2] = 0;
    detector->vel.u[0] = 0;
    detector->vel.u[1] = 0;
    detector->vel.u[2] = 0;
    detector->response.u[0] = 0;
    detector->response.u[1] = 0;
    detector->response.u[2] = 0;
    detector->contact_count = 0;
    {
        COLLISION_CONTACT **contacts = cfg->contacts;
        detector->next = NULL;
        detector->contacts = contacts;
    }
    return 1;
}

sint32 CollisionDetectorCreate(COLLISION_DETECTOR **detector_ret, const COLLISION_DETECTOR_SETTINGS *cfg, GAME_OBJECT *actor)
{
    COLLISION_DETECTOR *detector;
    FUNCTION_MARKER(0x8006E438, "SCUS_942.40");
    if (!detector_ret)
        return 0;
    detector = memory_alloc(sizeof(*detector));
    *detector_ret = detector;
    if (!detector)
        return 0;
    CollisionDetectorInitParams(detector, cfg, actor);
    return 1;
}

sint32 CollisionDetectorAddToList(COLLISION_DETECTOR *node, sint32 ordinal, COLLISION_DETECTOR **head)
{
    COLLISION_DETECTOR *prev = NULL;
    COLLISION_DETECTOR *cur;
    uint32 idx = 0;
    FUNCTION_MARKER(0x8006E54C, "SCUS_942.40");
    cur = *head;
    while (cur)
    {
        if ((sint32)idx >= ordinal && ordinal >= 0)
            break;
        prev = cur;
        cur = cur->next;
        ++idx;
    }
    if (prev)
        prev->next = node;
    else
        *head = node;
    node->next = cur;
    return 1;
}

static sint32 CollisionDetectorRemoveFromList(COLLISION_DETECTOR *node, COLLISION_DETECTOR **head)
{
    COLLISION_DETECTOR *cur;
    FUNCTION_MARKER(0x8006E5A8, "SCUS_942.40");
    cur = *head;
    if (cur == node)
        *head = node->next;
    else
    {
        while (cur)
        {
            COLLISION_DETECTOR *next = cur->next;
            if (next == node)
                break;
            cur = next;
        }
        if (!cur)
            return 0;
        cur->next = node->next;
    }
    node->next = NULL;
    return 1;
}

static sint32 CollisionDetectorReorderInList(COLLISION_DETECTOR *node, sint32 ordinal, COLLISION_DETECTOR **head)
{
    FUNCTION_MARKER(0x8006E60C, "SCUS_942.40");
    CollisionDetectorRemoveFromList(node, head);
    CollisionDetectorAddToList(node, ordinal, head);
    return 1;
}

static sint32 collision_contact_project_vector(const VEC3 *src, COLLISION_CONTACT *const *contacts, sint32 count, const VEC3 *axis, VEC3 *dst, sint32 *len_ret)
{
    const COLLISION_CONTACT *contact;
    sint32 nx, ny, nz, dot_x, dot_y, dot, reply;
    FUNCTION_MARKER(0x80072F84, "SCUS_942.40");
    if (count == 1)
    {
        contact = *contacts;
        dot_x = EGSMathFIXMul(((sint32)src->u[0]), contact->n.v[0]);
        contact = *contacts;
        dot_y = EGSMathFIXMul(((sint32)src->u[1]), contact->n.v[1]);
        contact = *contacts;
        dot = (uint32)dot_x + (uint32)dot_y + (uint32)EGSMathFIXMul(((sint32)src->u[2]), contact->n.v[2]);
        nx = EGSMathFIXMul((*contacts)->n.v[0], dot);
        ny = EGSMathFIXMul((*contacts)->n.v[1], dot);
        nz = EGSMathFIXMul((*contacts)->n.v[2], dot);
        dst->u[0] = src->u[0] - nx;
        dst->u[1] = src->u[1] - ny;
        reply = src->u[2] - nz;
        dst->u[2] = reply;
        if (len_ret)
        {
            EGSMath_VectorModulus(dst, len_ret);
            return 0;
        }
        return reply;
    }
    if (count == 2)
    {
        dot_x = EGSMathFIXMul(((sint32)src->u[0]), ((sint32)axis->u[0]));
        dot_y = EGSMathFIXMul(((sint32)src->u[1]), ((sint32)axis->u[1]));
        dot = (uint32)dot_x + (uint32)dot_y + (uint32)EGSMathFIXMul(((sint32)src->u[2]), ((sint32)axis->u[2]));
        dst->u[0] = EGSMathFIXMul((sint32)axis->u[0], dot);
        dst->u[1] = EGSMathFIXMul((sint32)axis->u[1], dot);
        reply = EGSMathFIXMul((sint32)axis->u[2], dot);
        dst->u[2] = reply;
        if (len_ret)
        {
            reply = dot < 0 ? (sint32)(0u - dot) : dot;
            *len_ret = reply;
        }
        return reply;
    }
    if (count == 3)
    {
        dst->u[0] = 0;
        dst->u[1] = 0;
        dst->u[2] = 0;
        if (len_ret)
            *len_ret = 0;
    }
    return 3;
}

static sint32 iCollisionPhysicsFaceGetFrictionForceValue(const COLLISION_CONTACT *contact, sint32 *friction_ret)
{
    sint32 force_len;
    sint32 friction;
    FUNCTION_MARKER(0x80073190, "SCUS_942.40");
    EGSMath_VectorModulus(&contact->blocked.xyz, &force_len);
    friction = EGSMathFIXMul((sint32)contact->friction, force_len);
    *friction_ret = friction;
    return 1;
}

static sint32 iCollisionPhysicsGetKineticFrictionForce(const VEC3 *slip, sint32 friction, VEC3 *force_ret)
{
    sint32 speed, negative_friction;
    FUNCTION_MARKER(0x800731E4, "SCUS_942.40");
    EGSMath_VectorModulus(slip, &speed);
    negative_friction = 0u - friction;
    if (friction >= speed)
    {
        force_ret->u[0] = 0 - slip->u[0];
        force_ret->u[1] = 0 - slip->u[1];
        force_ret->u[2] = 0 - slip->u[2];
    }
    else
    {
        force_ret->u[0] = EGSMathFIXMul((sint32)slip->u[0], negative_friction);
        force_ret->u[1] = EGSMathFIXMul((sint32)slip->u[1], negative_friction);
        force_ret->u[2] = EGSMathFIXMul((sint32)slip->u[2], negative_friction);
        force_ret->u[0] = EGSMathFIXDiv(((sint32)force_ret->u[0]), speed);
        force_ret->u[1] = EGSMathFIXDiv(((sint32)force_ret->u[1]), speed);
        force_ret->u[2] = EGSMathFIXDiv(((sint32)force_ret->u[2]), speed);
    }
    return 1;
}

static sint32 collision_contact_separate(const COLLISION_DETECTOR *detector, COLLISION_CONTACT *const *contacts, sint32 count, VEC3 *response)
{
    COLLISION_CONTACT *const *cursor = contacts;
    const COLLISION_CONTACT *contact;
    VEC4 normal_sum;
    VEC3 separation;
    uint32 contact_count = 0, idx;
    sint32 normal_len, scale = 52428, reply;
    FUNCTION_MARKER(0x800732D8, "SCUS_942.40");
    normal_sum.u[0] = zero_motion.u[0];
    normal_sum.u[1] = zero_motion.u[1];
    normal_sum.u[2] = zero_motion.u[2];
    normal_sum.u[3] = zero_motion.u[3];
    for (idx = 0; (sint32)idx < count; ++idx, ++cursor)
    {
        contact = *cursor;
        if (contact->n.v[1] >= detector->ny_range[0])
        {
            normal_sum.u[0] += contact->n.v[0];
            contact = *cursor;
            normal_sum.u[1] += contact->n.v[1];
            contact = *cursor;
            ++contact_count;
            normal_sum.u[2] += contact->n.v[2];
        }
    }
    reply = (sint32)contact_count < 2;
    if ((sint32)contact_count <= 0)
        return reply;
    if ((sint32)contact_count >= 2)
    {
        EGSMath_VectorModulus(&normal_sum.xyz, &normal_len);
        if (!normal_len)
            xport_mips_break(7);
        scale = 214745088 / normal_len;
    }
    scale = 0u - scale;
    cursor = contacts;
    for (idx = 0; (sint32)idx < count; ++idx, ++cursor)
    {
        contact = *cursor;
        if (contact->n.v[1] >= detector->ny_range[0])
        {
            separation.u[0] = EGSMathFIXMul(contact->n.v[0], scale);
            contact = *cursor;
            separation.u[1] = EGSMathFIXMul(contact->n.v[1], scale);
            contact = *cursor;
            separation.u[2] = EGSMathFIXMul(contact->n.v[2], scale);
            response->u[0] += separation.u[0];
            response->u[1] += separation.u[1];
            response->u[2] += separation.u[2];
        }
        reply = (sint32)(idx + 1) < count;
    }
    return reply;
}

enum
{
    CONTACT_PROJECTION_CONSTRAINT_COUNT = 3
};

typedef struct
{
    uint32 rows[CONTACT_PROJECTION_CONSTRAINT_COUNT + 1][4];
    GEOMETRY_RATIO ratios[CONTACT_PROJECTION_CONSTRAINT_COUNT];
} CONTACT_PROJECTION_WORKSPACE;

static CONTACT_PROJECTION_WORKSPACE projection;

static sint32 collision_contacts_project(const VEC4 *src, VEC4 *dst, VEC3 *dir, sint32 *len_ret, COLLISION_CONTACT **contacts, sint32 *count_ret)
{
    VEC4 probe, candidate_n, normals[CONTACT_PROJECTION_CONSTRAINT_COUNT];
    VEC4 blocked, residual = {0};
    COLLISION_CONTACT **cursor = contacts, **slot;
    COLLISION_CONTACT *contact, *other;
    uint32 available, dir_coord, unit_coord, ny, nz, len, dot, alignment, idx, axis;
    uint32 row, weight, scaled_x, reaction_coord;
    VEC4 row_n;
    VEC3 scaled_n;
    uint32 *equation;
    sint32 constraint_count = 0, sel_idx, scan_idx, min_dot, free_len, blocked_len, active_count;
    FUNCTION_MARKER(0x8007159C, "SCUS_942.40");
    blocked.u[3] = 0; /* sf-contact-projection-private-outputs repair */
    do
    {
        if (!constraint_count)
            for (axis = 0; axis < 4; ++axis)
            {
                probe.u[axis] = src->u[axis];
            }
        else
            for (axis = 0; axis < 4; ++axis)
            {
                probe.u[axis] = residual.u[axis];
            }
        sel_idx = -1;
        min_dot = 0x7FFFFFFF;
        scan_idx = constraint_count;
        if (scan_idx < *count_ret)
        {
            slot = contacts + (uint32)scan_idx;
            do
            {
                contact = *slot;
                for (axis = 0; axis < 4; ++axis)
                {
                    candidate_n.u[axis] = contact->n.v[axis];
                }
                dot = 0;
                for (axis = 0; axis < 3; ++axis)
                {
                    dot += EGSMathFIXMul((sint32)probe.u[axis], (sint32)candidate_n.u[axis]);
                }
                if ((!constraint_count && (sint32)dot < 0 || (sint32)dot < -13088) && (sint32)dot < min_dot)
                {
                    uint32 compatible = 1;
                    for (idx = 0; idx < (uint32)constraint_count; ++idx)
                    {
                        alignment = 0;
                        for (axis = 0; axis < 3; ++axis)
                        {
                            alignment += EGSMathFIXMul((sint32)normals[idx].u[axis], (sint32)candidate_n.u[axis]);
                        }
                        if ((sint32)alignment < 0)
                            alignment = 0 - alignment;
                        if ((sint32)alignment >= 3851)
                        {
                            compatible = 0;
                            break;
                        }
                    }
                    if (compatible)
                    {
                        sel_idx = scan_idx;
                        min_dot = dot;
                    }
                }
                available = *count_ret;
                scan_idx = (uint32)scan_idx + 1;
                ++slot;
            } while (scan_idx < (sint32)available);
        }
        if (sel_idx < 0)
            break;
        contact = contacts[(uint32)sel_idx];
        for (axis = 0; axis < 4; ++axis)
        {
            normals[constraint_count].u[axis] = contact->n.v[axis];
        }
        if (!constraint_count)
        {
            for (axis = 0; axis < 3; ++axis)
            {
                blocked.u[axis] = EGSMathFIXMul((sint32)normals[0].u[axis], min_dot);
            }
            for (axis = 0; axis < 3; ++axis)
            {
                residual.u[axis] = src->u[axis] - blocked.u[axis];
            }
        }
        else if (constraint_count == 1)
        {
            VEC3 n;
            vector_cross_fixed(&normals[1].xyz, &normals[0].xyz, dir);
            for (axis = 0; axis < 3; ++axis)
            {
                n.v[axis] = dir->u[axis];
            }
            GTEMath_VectorNormal(&n, &n);
            for (axis = 0; axis < 3; ++axis)
            {
                dir->u[axis] = n.v[axis];
            }
            dot = 0;
            for (axis = 0; axis < 3; ++axis)
            {
                dot += EGSMathFIXMul((sint32)src->u[axis], (sint32)dir->u[axis]);
            }
            *len_ret = dot;
            residual.u[0] = EGSMathFIXMul((sint32)dir->u[0], (sint32)dot);
            for (axis = 1; axis < 3; ++axis)
            {
                dir_coord = dir->u[axis];
                len = *len_ret;
                residual.u[axis] = EGSMathFIXMul((sint32)dir_coord, (sint32)len);
            }
            for (axis = 0; axis < 3; ++axis)
            {
                blocked.u[axis] = src->u[axis] - residual.u[axis];
            }
        }
        else
        {
            for (axis = 0; axis < 4; ++axis)
            {
                blocked.u[axis] = src->u[axis];
            }
            residual.u[0] = 0;
            residual.u[1] = 0;
            residual.u[2] = 0;
        }
        slot = contacts + (uint32)sel_idx;
        contact = *slot;
        other = *cursor;
        constraint_count += 1;
        *slot = other;
        *cursor = contact;
        ++cursor;
    } while (constraint_count < CONTACT_PROJECTION_CONSTRAINT_COUNT);
    if (constraint_count == 1)
    {
        EGSMath_VectorModulus(&residual.xyz, &free_len);
        *len_ret = free_len;
        len = *len_ret;
        if (len)
        {
            dir->u[0] = EGSMathFIXDiv((sint32)residual.u[0], (sint32)len);
            for (axis = 1; axis < 3; ++axis)
            {
                len = *len_ret;
                dir_coord = EGSMathFIXDiv((sint32)residual.u[axis], (sint32)len);
                dir->u[axis] = dir_coord;
            }
        }
        else
        {
            dir->u[0] = 0;
            dir->u[1] = 0;
            dir->u[2] = 0;
        }
    }
    else if (constraint_count == 3)
    {
        *len_ret = 0;
        dir->u[0] = 0;
        dir->u[1] = 0;
        dir->u[2] = 0;
    }
    *count_ret = constraint_count;
    for (axis = 0; axis < 4; ++axis)
    {
        dst->u[axis] = residual.u[axis];
    }
    active_count = *count_ret;
    if (active_count == 1)
    {
        contact = *contacts;
        for (axis = 0; axis < 4; ++axis)
        {
            contact->blocked.u[axis] = blocked.u[axis];
        }
        contact = *contacts;
    }
    else if (active_count == 2 || active_count == 3)
    {
        for (row = 0; row < (uint32)active_count; ++row)
        {
            contact = contacts[row];
            equation = projection.rows[row];
            for (axis = 0; axis < (row ? 3 : 4u); ++axis)
            {
                row_n.u[axis] = contact->n.v[axis];
            }
            for (axis = 0; axis < (row ? 3 : 4u); ++axis)
            {
                equation[axis] = row_n.u[axis];
            }
            if (row)
            {
                equation[3] = contact->n.v[3];
            }
        }
        EGSMath_VectorModulus(&blocked.xyz, &blocked_len);
        for (axis = 0; axis < 3; ++axis)
        {
            unit_coord = EGSMathFIXDiv((sint32)blocked.u[axis], blocked_len);
            projection.rows[(uint32)active_count][axis] = unit_coord;
        }
        if (active_count == 2)
            EGSMathINT_SolveLinear2VectorEquationForParameters(projection.rows, projection.ratios);
        else
            EGSMathINT_SolveLinear3VectorEquationForParameters(projection.rows, projection.ratios);
        for (row = 0; row < (uint32)active_count; ++row)
        {
            weight = EGSMathFIXDiv((sint32)projection.ratios[row].numerator, (sint32)projection.ratios[row].denominator);
            contact = contacts[row];
            equation = projection.rows[row];
            scaled_n.u[0] = EGSMathFIXMul((sint32)equation[0], blocked_len);
            ny = equation[1];
            equation[0] = scaled_n.u[0];
            scaled_n.u[1] = EGSMathFIXMul((sint32)ny, blocked_len);
            nz = equation[2];
            equation[1] = scaled_n.u[1];
            scaled_n.u[2] = EGSMathFIXMul((sint32)nz, blocked_len);
            scaled_x = equation[0];
            equation[2] = scaled_n.u[2];
            reaction_coord = EGSMathFIXMul((sint32)scaled_x, (sint32)weight);
            contact = contacts[row];
            contact->blocked.u[0] = reaction_coord;
            for (axis = 1; axis < 3; ++axis)
            {
                reaction_coord = EGSMathFIXMul((sint32)equation[axis], (sint32)weight);
                contact = contacts[row];
                contact->blocked.u[axis] = reaction_coord;
            }
        }
    }
    return 1;
}

static sint32 CollisionPhysicsGobj_DetectorMotion(GAME_OBJECT *actor, GAME_OBJECT *other, const COLLISION_DETECTOR *detector, COLLISION_CONTACT **contacts, sint32 count, uint8 *sliding_ret)
{
    VEC4 rel_vel, force, vel_bias, force_bias, residual;
    VEC3 axis;
    VEC3 blocked_force, response, kinetic_force;
    VEC4 slip;
    COLLISION_STATE *col;
    COLLISION_CONTACT **cursor;
    COLLISION_CONTACT *contact;
    uint32 axis_idx, range, face_resistance, detector_resistance, resistance;
    uint32 was_sliding, sliding, static_friction;
    sint32 idx, force_len, speed, friction;
    FUNCTION_MARKER(0x800734E4, "SCUS_942.40");
    was_sliding = *sliding_ret;
    *sliding_ret = 0;
    col = actor->movement->collision;
    if (!count)
        return 1;
    force.u[3] = 0; /* sf-contact-response-private-fourths repair */
    collision_pair_motion(actor, other, &rel_vel, &force);
    force_bias.u[3] = 0; /* sf-contact-response-private-fourths repair */
    collision_actor_axis_offsets(actor, detector, &vel_bias, &force_bias);
    if (col->hip)
    {
        rel_vel.u[1] += vel_bias.u[1];
        force.u[1] += force_bias.u[1];
    }
    else
    {
        for (axis_idx = 0; axis_idx < 3; ++axis_idx)
        {
            rel_vel.u[axis_idx] += vel_bias.u[axis_idx];
        }
        for (axis_idx = 0; axis_idx < 3; ++axis_idx)
        {
            force.u[axis_idx] += force_bias.u[axis_idx];
        }
    }
    collision_contacts_project(&force, &residual, &axis, &force_len, contacts, &count);
    for (axis_idx = 0; axis_idx < 3; ++axis_idx)
    {
        blocked_force.u[axis_idx] = force.u[axis_idx] - residual.u[axis_idx];
    }
    if (!count)
        return 1;
    if (col->hip && count != 3)
    {
        vel_bias.u[1] = 0;
        force_bias.u[1] = 0;
        collision_contact_project_vector(&vel_bias.xyz, contacts, count, &axis, &vel_bias.xyz, NULL);
        collision_contact_project_vector(&force_bias.xyz, contacts, count, &axis, &force_bias.xyz, NULL);
        for (axis_idx = 0; axis_idx < 3; ++axis_idx)
        {
            rel_vel.u[axis_idx] += vel_bias.u[axis_idx];
        }
        for (axis_idx = 0; axis_idx < 3; ++axis_idx)
        {
            force.u[axis_idx] += force_bias.u[axis_idx];
        }
    }
    response.u[0] = 0;
    response.u[1] = 0;
    response.u[2] = 0;
    slip.u[3] = 0; /* sf-contact-response-private-fourths repair */
    collision_contact_project_vector(&rel_vel.xyz, contacts, count, &axis, &slip.xyz, &speed);
    cursor = contacts;
    for (idx = 0; idx < count; ++idx)
    {
        contact = *cursor;
        for (axis_idx = 0; axis_idx < 4; ++axis_idx)
        {
            contact->slip.u[axis_idx] = slip.u[axis_idx];
        }
        ++cursor;
    }
    sliding = speed >= (was_sliding ? 6529 : 13089);
    kinetic_force.u[0] = 0;
    kinetic_force.u[1] = 0;
    kinetic_force.u[2] = 0;
    static_friction = 0;
    cursor = contacts;
    for (idx = 0; idx < count; ++idx)
    {
        contact = *cursor;
        if (contact->n.v[1] < detector->ny_range[0] || detector->ny_range[1] < contact->n.v[1])
        {
            contact = *cursor;
            range = COLLISION_NORMAL_OUTSIDE_RANGE;
        }
        else
            range = COLLISION_NORMAL_INSIDE_RANGE;
        face_resistance = contact->resistance[sliding];
        detector_resistance = detector->resistance[range][sliding];
        if (face_resistance == 4096)
            contact->friction = detector_resistance;
        else if (detector_resistance == 4096)
            contact->friction = face_resistance;
        else
        {
            resistance = EGSMathFIXMul((sint32)face_resistance, (sint32)detector_resistance);
            contact = *cursor;
            contact->friction = resistance;
        }
        iCollisionPhysicsFaceGetFrictionForceValue(*cursor, &friction);
        if (sliding)
        {
            iCollisionPhysicsGetKineticFrictionForce(&(*cursor)->slip.xyz, friction, &response);
            for (axis_idx = 0; axis_idx < 3; ++axis_idx)
            {
                kinetic_force.u[axis_idx] += response.u[axis_idx];
            }
        }
        else
            static_friction += friction;
        ++cursor;
    }
    if (sliding)
        for (axis_idx = 0; axis_idx < 3; ++axis_idx)
        {
            response.u[axis_idx] = kinetic_force.u[axis_idx] - blocked_force.u[axis_idx];
        }
    else if (force_len >= (sint32)static_friction)
    {
        sliding = 1;
        response.u[0] = 0 - blocked_force.u[0];
        response.u[2] = 0 - blocked_force.u[2];
        response.u[1] = 0 - blocked_force.u[1];
    }
    else
    {
        response.u[0] = 0 - force.u[0];
        response.u[2] = 0 - force.u[2];
        response.u[1] = 0 - force.u[1];
    }
    if (!col->impulse.u[1])
        collision_contact_separate(detector, contacts, count, &response);
    PhysicsGobjRegisterForce(actor, &response);
    if (other)
    {
        response.u[0] = 0 - response.u[0];
        response.u[2] = 0 - response.u[2];
        response.u[1] = 0 - response.u[1];
        PhysicsGobjRegisterForce(other, &response);
    }
    *sliding_ret = (uint8)sliding;
    return 1;
}

static uint32 collision_motion_shift12(uint32 val)
{
    if ((sint32)val < 0)
        return 0u - ((sint32)(0 - val) >> 12);
    return (uint32)((sint32)val >> 12);
}

static sint32 col_hip_update(GAME_OBJECT *actor, uint32 phase_word)
{
    COLLISION_STATE *col;
    COLLISION_DETECTOR *detector, *contact, *hip;
    COLLISION_CONTACT **src, **dst;
    const MATRIX *matrix;
    const sint8 *motion;
    uint32 idx;
    VEC4 offset;
    sint32 count;
    uint8 phase = (uint8)phase_word;
    FUNCTION_MARKER(0x8006DDEC, "SCUS_942.40");
    col = actor->movement->collision;
    motion = CASGetHipMotion(actor->identity);
    if (motion)
    {
        if (phase != 1)
            return 1;
        if (!col->hip)
        {
            hip = col->suspended;
            col->suspended = NULL;
            col->hip = hip;
        }
        detector = col->hip;
        if (!detector)
            return 1;
        offset.u[0] = 0;
        offset.u[1] = detector->radius - motion[1];
        offset.u[2] = 0;
        offset.u[3] = 0; /* sf-animation-select-create-private-fourths repair */
        matrix = &actor->animation->frame->world;
        frame_transform_vector(&offset.xyz, matrix, NULL, &offset.xyz);
        MovementBasicInfoUpdateCurrent(&detector->translation);
        MovementBasicInfoUpdate(&detector->translation, &offset);
        col->impulse.u[0] = 0 - (((uint32)motion[0]) << 12);
        col->impulse.u[1] = 0;
        col->impulse.u[2] = 0 - (((uint32)motion[2]) << 12);
        if ((uint8)JoystickGobjIsInFullRetreat(actor))
        {
            if (actor->character_animation->flags[0] & 0x100000)
                col->impulse.u[2] = 0 - col->impulse.u[2];
            else if (actor->character_animation->flags[0] & 4)
                col->impulse.u[2] = 0 - (col->impulse.u[2] << 1);
        }
        contact = col->contact;
        if (contact)
        {
            count = contact->contact_count;
            detector->contact_count = count;
            if (count > 0)
            {
                idx = 0;
                do
                {
                    src = col->contact->contacts;
                    dst = detector->contacts;
                    dst[idx] = src[idx];
                    count = detector->contact_count;
                    idx += 1;
                } while ((sint32)idx < count);
            }
        }
        else
            detector->contact_count = 0;
        col->contact = detector;
        col->impulse_axes[0] = 1;
        col->impulse_axes[1] = 1;
        col->impulse_axes[2] = 1;
    }
    else
    {
        if (phase)
            return 1;
        if (!col->suspended)
        {
            hip = col->hip;
            col->hip = NULL;
            col->suspended = hip;
        }
        detector = col->hip;
        if (!detector || !col->contact)
            return 1;
        offset.u[0] = 0;
        offset.u[1] = 0;
        offset.u[2] = 0;
        offset.u[3] = 0; /* sf-animation-select-create-private-fourths repair */
        offset.u[1] = col->contact->translation.next[0].u[1] - col->contact->radius + detector->radius;
        MovementBasicInfoUpdateCurrent(&detector->translation);
        MovementBasicInfoUpdate(&detector->translation, &offset);
    }
    detector->height = actor->movement->bounds[1].u[1] - actor->movement->bounds[0].u[1];
    return 1;
}

static sint32 col_detectors_follow_frame(GAME_OBJECT *actor)
{
    VEC3 offset, pos, t, delta;
    VEC4 relative_pos;
    ACTOR_MOVEMENT *movement;
    COLLISION_STATE *col;
    COLLISION_DETECTOR *detector;
    const MATRIX *matrix;
    sint32 len;
    FUNCTION_MARKER(0x8006DAE0, "SCUS_942.40");
    offset.u[0] = zero_motion.u[0];
    offset.u[1] = zero_motion.u[1];
    offset.u[2] = zero_motion.u[2];
    movement = actor->movement;
    col = movement->collision;
    pos.u[0] = movement->translation.cur[0].u[0];
    pos.u[1] = movement->translation.cur[0].u[1];
    pos.u[2] = movement->translation.cur[0].u[2];
    relative_pos.u[3] = 0; /* sf-animation-follow-private-position-fourth repair */
    detector = col->contact;
    if (detector)
    {
        matrix = detector->matrix;
        frame_transform_point(&detector->offset.xyz, matrix, NULL, &t);
        relative_pos.u[0] = t.u[0] - pos.u[0] + offset.u[0];
        relative_pos.u[1] = t.u[1] - pos.u[1] + offset.u[1];
        relative_pos.u[2] = t.u[2] - pos.u[2] + offset.u[2];
        MovementBasicInfoUpdateCurrent(&detector->translation);
        MovementBasicInfoUpdate(&detector->translation, &relative_pos);
        if (actor->movement->collision->mode == 3)
        {
            delta.u[0] = detector->translation.next[0].u[0] - detector->translation.cur[0].u[0];
            delta.u[1] = detector->translation.next[0].u[1] - detector->translation.cur[0].u[1];
            delta.u[2] = detector->translation.next[0].u[2] - detector->translation.cur[0].u[2];
            EGSMath_VectorModulus(&delta, &len);
            if (len >= 17)
                EGSMathFIX_VectorScaleToLength(&detector->translation.next[1].xyz, 16, &delta);
            relative_pos.u[0] = detector->translation.cur[0].u[0] + delta.u[0];
            relative_pos.u[1] = detector->translation.cur[0].u[1] + delta.u[1];
            relative_pos.u[2] = detector->translation.cur[0].u[2] + delta.u[2];
            MovementBasicInfoUpdate(&detector->translation, &relative_pos);
        }
    }
    detector = col->secondary;
    if (detector)
    {
        matrix = &actor->animation->frame->world;
        frame_transform_point(&detector->offset.xyz, matrix, NULL, &t);
        relative_pos.u[0] = t.u[0] - pos.u[0];
        relative_pos.u[1] = t.u[1] - pos.u[1];
        relative_pos.u[2] = t.u[2] - pos.u[2];
        MovementBasicInfoUpdateCurrent(&detector->translation);
        MovementBasicInfoUpdate(&detector->translation, &relative_pos);
    }
    detector = col->detectors;
    while (detector)
    {
        if (detector != col->contact)
        {
            matrix = detector->matrix;
            frame_transform_point(&detector->offset.xyz, matrix, NULL, &t);
            relative_pos.u[0] = t.u[0] - pos.u[0] + offset.u[0];
            relative_pos.u[1] = t.u[1] - pos.u[1] + offset.u[1];
            relative_pos.u[2] = t.u[2] - pos.u[2] + offset.u[2];
            MovementBasicInfoUpdateCurrent(&detector->translation);
            MovementBasicInfoUpdate(&detector->translation, &relative_pos);
        }
        detector = detector->next;
    }
    return 1;
}

static sint32 col_detectors_update(GAME_OBJECT *actor)
{
    COLLISION_STATE *col;
    COLLISION_DETECTOR *detector, *contact, *probe;
    ACTOR_MOVEMENT *movement;
    VEC4 pos, motion;
    uint32 idx;
    FUNCTION_MARKER(0x8006D708, "SCUS_942.40");
    col = actor->movement->collision;
    col_detectors_follow_frame(actor);
    col_hip_update(actor, 1);
    detector = col->contact;
    if (detector != NULL && actor->movement->collision->mode == 3)
    {
        sint32 count = detector->contact_count;
        COLLISION_CONTACT **contacts = detector->contacts;
        CollisionPhysicsGobj_DetectorMotion(actor, NULL, detector, contacts, count, &col->sliding);
    }
    detector = col->secondary;
    if (detector != NULL)
    {
        sint32 count = detector->contact_count;
        COLLISION_CONTACT **contacts = detector->contacts;
        CollisionPhysicsGobj_DetectorMotion(actor, NULL, detector, contacts, count, &col->sliding);
    }
    MovementGobjUpdateVelocity(actor, 1, 0);
    if ((actor->animation->flags[2] & 2u) != 0)
        MovementGobjUpdateMovement(actor, 1, 0);
    if (actor->movement->collision->mode == 3)
    {
        detector = col->push;
        if (detector == NULL)
        {
            CollisionGobjSetPushDetector(actor, -1);
            detector = col->push;
        }
        col->contact = detector;
        CollisionGobjSetPushDetector(actor, 0);
    }
    col_hip_update(actor, 0);
    movement = actor->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        pos.u[idx] = movement->translation.cur[0].u[idx];
    }
    movement = actor->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        motion.u[idx] = movement->translation.next[1].u[idx];
    }
    probe = col->hip;
    if (probe == NULL)
        probe = col->contact;
    contact = col->contact;
    if (probe == NULL)
        return 1;
    for (idx = 0; idx < 3; ++idx)
    {
        probe->pos.u[idx] = pos.u[idx] + probe->translation.cur[0].u[idx];
    }
    probe->vel.u[0] = motion.u[0] + probe->translation.next[1].u[0];
    probe->vel.u[1] = motion.u[1] + probe->translation.next[1].u[1];
    {
        probe->response.u[0] = 0;
        probe->response.u[1] = 0;
        probe->response.u[2] = 0;
        probe->vel.u[2] = motion.u[2] + probe->translation.next[1].u[2];
    }
    if (probe != col->hip)
    {
        probe->contact_count = 0;
        contact->contact_count = 0;
    }
    else
    {
        collision_detector_collect_contacts(actor, probe, 0x7FFFFFFF, contact->contacts, &contact->contact_count);
    }
    if (contact->contact_count != 0)
    {
        motion.u[0] += probe->response.u[0];
        motion.u[1] += probe->response.u[1];
        motion.u[2] += probe->response.u[2];
        movement = actor->movement;
        for (idx = 0; idx < 4; ++idx)
        {
            movement->translation.next[1].u[idx] = motion.u[idx];
        }
    }
    return 1;
}

uint32 col_axis_limits(GAME_OBJECT *actor, sint32 radius, sint32 alt_radius, const VEC3 *offset, const VEC3 *origin, const VEC3 *axis, uint8 *hit0_ret, uint8 *hit1_ret, VEC3 *correction)
{
    VEC3 pos0, pos1, end, delta;
    VEC3 n;
    uint32 dot, hit0 = 0, hit1 = 0, reply, idx;
    FUNCTION_MARKER(0x8006E6A8, "SCUS_942.40");
    if (correction)
    {
        correction->u[0] = 0;
        correction->u[1] = 0;
        correction->u[2] = 0;
    }
    if (actor->character_animation->mode.kind == 8)
    {
        pos0.u[0] = actor->animation->parts[8]->world.t[0];
        pos0.u[1] = actor->animation->parts[8]->world.t[1];
        pos0.u[2] = actor->animation->parts[8]->world.t[2];
        pos0.u[1] = 0 - pos0.u[1];
        for (idx = 0; idx < 3; ++idx)
        {
            pos0.u[idx] += offset->u[idx];
        }
        pos1.u[0] = actor->animation->parts[2]->world.t[0];
        pos1.u[1] = actor->animation->parts[2]->world.t[1];
        pos1.u[2] = actor->animation->parts[2]->world.t[2];
        pos1.u[1] = 0 - pos1.u[1];
        for (idx = 0; idx < 3; ++idx)
        {
            pos1.u[idx] += offset->u[idx];
        }
        radius = alt_radius;
    }
    else
    {
        pos0.u[0] = actor->animation->frame->world.t[0];
        pos0.u[1] = actor->animation->frame->world.t[1];
        pos0.u[2] = actor->animation->frame->world.t[2];
        pos0.u[1] = 0 - pos0.u[1];
        for (idx = 0; idx < 3; ++idx)
        {
            pos0.u[idx] += offset->u[idx];
            pos1.u[idx] = pos0.u[idx];
        }
    }
    n.v[0] = axis->u[0];
    n.v[1] = axis->u[1];
    n.v[2] = axis->u[2];
    GTEMath_VectorNormal(&n, &n);
    for (idx = 0; idx < 3; ++idx)
    {
        uint32 start = origin->u[idx];
        uint32 extent = axis->u[idx];
        end.u[idx] = start + extent;
    }
    for (idx = 0; idx < 3; ++idx)
    {
        delta.u[idx] = origin->u[idx] - pos0.u[idx];
    }
    dot = EGSMathFIXMul((sint32)delta.u[0], n.v[0]);
    dot += EGSMathFIXMul((sint32)delta.u[1], n.v[1]);
    dot += EGSMathFIXMul((sint32)delta.u[2], n.v[2]);
    if ((sint32)(0 - dot) < radius)
    {
        hit0 = 1;
        if (correction)
        {
            for (idx = 0; idx < 3; ++idx)
            {
                sint32 adjust = EGSMathFIXMul(n.v[idx], (sint32)(radius + dot));
                correction->u[idx] = adjust;
            }
        }
    }
    for (idx = 0; idx < 3; ++idx)
    {
        delta.u[idx] = end.u[idx] - pos1.u[idx];
    }
    dot = EGSMathFIXMul((sint32)delta.u[0], n.v[0]);
    dot += EGSMathFIXMul((sint32)delta.u[1], n.v[1]);
    dot += EGSMathFIXMul((sint32)delta.u[2], n.v[2]);
    if ((sint32)dot < radius)
    {
        hit1 = 1;
        if (correction)
        {
            for (idx = 0; idx < 3; ++idx)
            {
                sint32 adjust = EGSMathFIXMul(n.v[idx], (sint32)(dot - radius));
                correction->u[idx] = adjust;
            }
        }
    }
    if (!correction)
        reply = hit0 | hit1;
    else
    {
        reply = hit1;
        if (hit0 != 0 && hit1 != 0)
        {
            correction->u[0] = ((sint32)correction->u[0]) / 2;
            correction->u[1] = ((sint32)correction->u[1]) / 2;
            reply = ((sint32)correction->u[2]) / 2;
            correction->u[2] = reply;
        }
    }
    if (hit0_ret)
        *hit0_ret = (uint8)hit0;
    if (hit1_ret)
        *hit1_ret = (uint8)hit1;
    return reply;
}

static sint32 col_grab_update(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    COLLISION_DETECTOR *detector;
    COLLISION_GRAB_REQUEST *request;
    COLLISION_GRAB_CALLBACK callback;
    FRAME *part;
    const VEC3 *point, *axis;
    VEC4 pos, delta;
    VEC3 t, offset, correction, step;
    uint32 idx, actor_coord, detector_coord, world_y, anchor_coord, pos_coord, step_coord, motion_coord;
    FUNCTION_MARKER(0x8006ED44, "SCUS_942.40");
    if (!actor || !actor->movement || !actor->movement->collision)
        return 0;
    col_detectors_follow_frame(actor);
    col_hip_update(actor, 1);
    col_hip_update(actor, 0);
    for (idx = 0; idx < 3; ++idx)
    {
        movement = actor->movement;
        detector = movement->collision->hip;
        actor_coord = movement->translation.cur[0].u[idx];
        detector_coord = detector->translation.cur[0].u[idx];
        detector->pos.u[idx] = actor_coord + detector_coord;
    }
    request = actor->movement->collision->grab;
    if (!request)
        return 0;
    if (request->duration >= 0 && (sint32)request->elapsed >= request->duration)
    {
        CollisionGobjSetModeGrab(actor, NULL);
        return 1;
    }
    if (!request->elapsed)
    {
        callback = request->callback;
        if (callback)
        {
            callback(actor, request->callback_request);
        }
    }
    MovementBasicInfoReset(&actor->movement->translation, NULL);
    MovementBasicInfoReset(&actor->movement->rotation, NULL);
    part = (actor->animation)->parts[request->part];
    pos.u[0] = part->world.t[0];
    world_y = part->world.t[1];
    pos.u[2] = part->world.t[2];
    pos.u[1] = 0 - world_y;
    pos.u[3] = 0; /* sf-animation-movement-private-fourths repair */
    if (!request->elapsed && !request->anchor_valid)
    {
        for (idx = 0; idx < 4; ++idx)
        {
            request->anchor.u[idx] = pos.u[idx];
        }
        request->anchor_valid = 1;
        for (idx = 0; idx < 4; ++idx)
        {
            request->pos.u[idx] = pos.u[idx];
        }
    }
    if (request->offset.v[0] || request->offset.v[1] || request->offset.v[2])
    {
        frame_transform_vector(&request->offset.xyz, &part->world, NULL, &t);
        for (idx = 0; idx < 3; ++idx)
        {
            anchor_coord = request->anchor.u[idx];
            request->anchor.u[idx] = anchor_coord + t.u[idx];
        }
    }
    if (request->constrain_edge)
    {
        for (idx = 0; idx < 3; ++idx)
        {
            offset.u[idx] = request->anchor.u[idx] - pos.u[idx];
        }
        point = &actor->movement->character->edge_origin.xyz;
        axis = &actor->movement->character->edge_dir.xyz;
        col_axis_limits(actor, 32, 4, &offset, point, axis, NULL, NULL, &correction);
        for (idx = 0; idx < 3; ++idx)
        {
            anchor_coord = request->anchor.u[idx];
            request->anchor.u[idx] = anchor_coord + correction.u[idx];
        }
    }
    for (idx = 0; idx < 3; ++idx)
    {
        anchor_coord = request->anchor.u[idx];
        pos_coord = request->pos.u[idx];
        delta.u[idx] = anchor_coord - pos_coord;
    }
    delta.u[3] = 0; /* sf-animation-movement-private-fourths repair */
    if (actor->character_animation->mode.kind == 8)
    {
        for (idx = 0; idx < 3; ++idx)
        {
            step_coord = delta.u[idx];
            if ((sint32)step_coord < 0)
                delta.u[idx] = 0 - (uint32)((sint32)(0 - step_coord) >> 1);
            else
                delta.u[idx] = (sint32)step_coord >> 1;
        }
    }
    else
        EGSMathFIX_VectorClipToLength(&delta, 11, &delta);
    request->pos.u[0] += delta.u[0];
    request->pos.u[1] += delta.u[1];
    request->pos.u[2] += delta.u[2];
    step.u[0] = ((request->pos.u[0] - pos.u[0]) * 3) << 10;
    step.u[1] = ((request->pos.u[1] - pos.u[1]) * 3) << 10;
    step.u[2] = ((request->pos.u[2] - pos.u[2]) * 3) << 10;
    for (idx = 0; idx < 3; ++idx)
    {
        movement = actor->movement;
        motion_coord = movement->translation.next[1].u[idx];
        movement->translation.next[1].u[idx] = motion_coord + step.u[idx];
    }
    if ((sint32)request->elapsed <= 0x7FFFFFFE)
        request->elapsed += 1;
    return 1;
}

static uint32 horizontal_contact_half(uint32 val)
{
    if ((sint32)val < 0)
        return 0 - (uint32)((sint32)(0 - val) >> 1);
    return (uint32)((sint32)val >> 1);
}

static sint32 CobjHandleHotBoxLosXZ(const COLLISION_ITEM *item, COLLISION_LOS_QUERY *query, uint8 *accepted_ret)
{
    FUNCTION_MARKER(0x80073FC8, "SCUS_942.40");
    uint32 kind;
    VEC4 anchor, center, extent;
    VEC2 distance;
    VEC4 bounds[2];
    VECTOR ray[2];
    const COLLISION_HOTBOX *box;
    const VECTOR *model_bounds;
    uint32 world_y, coeff, min_y, max_y, idx, half_width, reach;
    VEC3 pos;
    sint32 limit;
    VEC3 n;
    MATRIX matrix;
    *accepted_ret = 0;
    kind = item->kind;
    limit = query->limit;
    for (idx = 0; idx < 4; ++idx)
    {
        anchor.u[idx] = query->anchor.u[idx];
    }
    if (kind < 1 || kind > 3)
    {
        DEBUG_OUTPUT(fprintf(stderr, "Invalid collision request kind %u in 80073FC8\n", kind));
        abort();
    }
    if (kind == 1)
    {
        box = item->target.box;
        for (idx = 0; idx < 4; ++idx)
        {
            center.u[idx] = box->center.u[idx];
        }
    }
    else if (kind == 2)
    {
        center.u[0] = item->target.actor->animation->frame->world.t[0];
        world_y = item->target.actor->animation->frame->world.t[1];
        center.u[2] = item->target.actor->animation->frame->world.t[2];
        center.u[1] = 0 - world_y;
    }
    else
    {
        model_bounds = item->target.anim->master->bounds;
        center.u[0] = model_bounds[1].vx + ((uint32)model_bounds[0].vx);
        center.u[1] = model_bounds[1].vy + ((uint32)model_bounds[0].vy);
        center.u[2] = model_bounds[1].vz + ((uint32)model_bounds[0].vz);
        for (idx = 0; idx < 3; ++idx)
        {
            center.u[idx] = horizontal_contact_half(center.u[idx]);
        }
    }
    for (idx = 0; idx < 2; ++idx)
    {
        distance.u[idx] = center.u[2 * idx] - anchor.u[2 * idx];
        if ((sint32)distance.u[idx] < 0)
            distance.u[idx] = 0 - distance.u[idx];
        if (limit < (sint32)distance.u[idx])
            return 1;
    }
    half_width = query->half_width;
    if (kind == 1)
    {
        box = item->target.box;
        for (idx = 0; idx < 4; ++idx)
        {
            extent.u[idx] = box->extent.u[idx];
        }
        for (idx = 0; idx < 3; ++idx)
        {
            extent.u[idx] = (sint32)extent.u[idx] >> 1;
        }
    }
    else
    {
        if (kind == 2)
            model_bounds = item->target.actor->animation->master->bounds;
        else
            model_bounds = item->target.anim->master->bounds;
        extent.u[0] = model_bounds[1].vx - ((uint32)model_bounds[0].vx);
        if (kind == 3)
            extent.u[0] = (sint32)extent.u[0] >> 1;
        extent.u[1] = model_bounds[1].vy - ((uint32)model_bounds[0].vy);
        if (kind == 3)
            extent.u[1] = (sint32)extent.u[1] >> 1;
        extent.u[2] = model_bounds[1].vz - ((uint32)model_bounds[0].vz);
        if (kind == 3)
            extent.u[2] = (sint32)extent.u[2] >> 1;
    }
    reach = extent.u[0] + extent.u[2] + half_width;
    if ((sint32)reach < (sint32)distance.u[0] || (sint32)reach < (sint32)distance.u[1] || (sint32)reach < (sint32)((sint32)distance.u[1] < (sint32)distance.u[0] ? distance.u[0] : distance.u[1]))
        return 1;
    if (kind == 2)
    {
        GAME_OBJECT *actor = item->target.actor;
        if (actor == query->actor)
            return 1;
    }
    memcpy(ray, query->ray, sizeof(ray));
    if (kind == 1)
    {
        EGSGeometry_TransformRay(ray, &item->target.box->matrix, ray);
    }
    else if (kind == 2)
    {
        ((uint8 *)&matrix)[18] = 0; /* sf-horizontal-collision-private-matrix-padding repair */
        ((uint8 *)&matrix)[19] = 0;
        for (idx = 0; idx < 9; ++idx)
        {
            const MATRIX *src_matrix = &item->target.actor->animation->frame->world;
            coeff = (uint16)src_matrix->m[idx / 3][idx % 3];
            if (idx & 1)
                coeff = 0 - coeff;
            matrix.m[idx / 3][idx % 3] = (sint16)(uint16)coeff;
        }
        matrix.t[0] = (uint32)item->target.actor->animation->frame->world.t[0];
        matrix.t[1] = 0 - (uint32)item->target.actor->animation->frame->world.t[1];
        matrix.t[2] = (uint32)item->target.actor->animation->frame->world.t[2];
        EGSMath_MatrixInvert(&matrix, &matrix);
        EGSGeometry_TransformRay(ray, &matrix, ray);
    }
    else
    {
        model_bounds = item->target.anim->master->bounds;
        center.u[0] = model_bounds[1].vx + ((uint32)model_bounds[0].vx);
        center.u[1] = model_bounds[1].vy + ((uint32)model_bounds[0].vy);
        center.u[2] = model_bounds[1].vz + ((uint32)model_bounds[0].vz);
        for (idx = 0; idx < 3; ++idx)
        {
            center.u[idx] = horizontal_contact_half(center.u[idx]);
        }
        ray[0].vx -= center.u[0];
        ray[0].vy -= center.u[1];
        ray[0].vz -= center.u[2];
    }
    if (kind == 1)
    {
        bounds[0].u[0] = 0;
        bounds[0].u[1] = 0;
        bounds[0].u[2] = 0;
        box = item->target.box;
        for (idx = 0; idx < 4; ++idx)
        {
            bounds[1].u[idx] = box->extent.u[idx];
        }
    }
    else
    {
        if (kind == 2)
            model_bounds = item->target.actor->animation->master->bounds;
        else
            model_bounds = item->target.anim->master->bounds;
        memcpy(bounds, model_bounds, sizeof(bounds));
        max_y = bounds[1].u[1];
        min_y = bounds[0].u[1];
        bounds[0].u[1] = 0 - max_y;
        bounds[1].u[1] = 0 - min_y;
        if (kind == 3)
        {
            for (idx = 0; idx < 3; ++idx)
            {
                center.u[idx] = horizontal_contact_half(bounds[1].u[idx] + bounds[0].u[idx]);
            }
            for (idx = 0; idx < 3; ++idx)
            {
                bounds[0].u[idx] -= center.u[idx];
            }
            for (idx = 0; idx < 3; ++idx)
            {
                bounds[1].u[idx] -= center.u[idx];
            }
        }
    }
    if (ray[0].vx >= (sint32)bounds[0].u[0] && (sint32)bounds[1].u[0] >= ray[0].vx && ray[0].vz >= (sint32)bounds[0].u[2] && (sint32)bounds[1].u[2] >= ray[0].vz)
        *accepted_ret = 1;
    else
    {
        bounds[0].u[1] = -160000;
        bounds[1].u[1] = 160000;
        EGSGeometry_GetIntersectRaySegment2UnrotBox(ray, bounds, 0, accepted_ret, &pos, &n);
    }
    if (*accepted_ret)
    {
        if (kind == 2)
        {
            GAME_OBJECT *actor = item->target.actor;
            if (actor == query->excluded)
                return 1;
        }
        query->blocked = 1;
    }
    return 1;
}

static uint32 point_contact_half(uint32 val)
{
    if ((sint32)val < 0)
        return 0 - (uint32)((sint32)(0 - val) >> 1);
    return (uint32)((sint32)val >> 1);
}

static sint32 CobjHandleHotBox(const COLLISION_ITEM *item, TRIGGER_VOLUME *query, uint8 *accepted_ret)
{
    FUNCTION_MARKER(0x80074D54, "SCUS_942.40");
    uint32 kind;
    VEC4 pos, center, extent;
    VEC3 distance;
    VEC4 bounds[2];
    uint32 world_y, coeff, min_y, max_y, idx, reach, max_distance, extent_pair;
    const COLLISION_HOTBOX *box;
    const VECTOR *model_bounds;
    sint32 limit;
    MATRIX matrix;
    *accepted_ret = 0;
    kind = item->kind;
    limit = query->radius;
    for (idx = 0; idx < 4; ++idx)
    {
        pos.u[idx] = query->pos.u[idx];
    }
    if (kind < 1 || kind > 3)
    {
        DEBUG_OUTPUT(fprintf(stderr, "Invalid collision request kind %u in 80074D54\n", kind));
        abort();
    }
    if (kind == 1)
    {
        box = item->target.box;
        for (idx = 0; idx < 4; ++idx)
        {
            center.u[idx] = box->center.u[idx];
        }
    }
    else if (kind == 2)
    {
        center.u[0] = item->target.actor->animation->frame->world.t[0];
        world_y = item->target.actor->animation->frame->world.t[1];
        center.u[2] = item->target.actor->animation->frame->world.t[2];
        center.u[1] = 0 - world_y;
    }
    else
    {
        model_bounds = item->target.anim->master->bounds;
        center.u[0] = model_bounds[1].vx + ((uint32)model_bounds[0].vx);
        center.u[1] = model_bounds[1].vy + ((uint32)model_bounds[0].vy);
        center.u[2] = model_bounds[1].vz + ((uint32)model_bounds[0].vz);
        for (idx = 0; idx < 3; ++idx)
        {
            center.u[idx] = point_contact_half(center.u[idx]);
        }
    }
    for (idx = 0; idx < 3; ++idx)
    {
        distance.u[idx] = center.u[idx] - pos.u[idx];
        if ((sint32)distance.u[idx] < 0)
            distance.u[idx] = 0 - distance.u[idx];
        if (limit < (sint32)distance.u[idx])
            return 1;
    }
    if (kind == 1)
    {
        box = item->target.box;
        for (idx = 0; idx < 4; ++idx)
        {
            extent.u[idx] = box->extent.u[idx];
        }
        for (idx = 0; idx < 3; ++idx)
        {
            extent.u[idx] = (sint32)extent.u[idx] >> 1;
        }
    }
    else
    {
        if (kind == 2)
            model_bounds = item->target.actor->animation->master->bounds;
        else
            model_bounds = item->target.anim->master->bounds;
        extent.u[0] = model_bounds[1].vx - ((uint32)model_bounds[0].vx);
        if (kind == 3)
            extent.u[0] = (sint32)extent.u[0] >> 1;
        extent.u[1] = model_bounds[1].vy - ((uint32)model_bounds[0].vy);
        if (kind == 3)
            extent.u[1] = (sint32)extent.u[1] >> 1;
        extent.u[2] = model_bounds[1].vz - ((uint32)model_bounds[0].vz);
        if (kind == 3)
            extent.u[2] = (sint32)extent.u[2] >> 1;
    }
    reach = extent.u[0] + extent.u[1] + extent.u[2];
    for (idx = 0; idx < 3; ++idx)
    {
        if ((sint32)reach < (sint32)distance.u[idx])
            return 1;
    }
    max_distance = distance.u[2];
    if ((sint32)distance.u[1] < (sint32)distance.u[0])
    {
        if ((sint32)max_distance < (sint32)distance.u[0])
            max_distance = distance.u[0];
    }
    else if ((sint32)max_distance < (sint32)distance.u[1])
        max_distance = distance.u[1];
    if ((sint32)extent.u[1] < (sint32)extent.u[0])
        extent_pair = (sint32)extent.u[1] < (sint32)extent.u[2] ? extent.u[0] + extent.u[2] : extent.u[1] + extent.u[0];
    else
        extent_pair = (sint32)extent.u[0] < (sint32)extent.u[2] ? extent.u[1] + extent.u[2] : extent.u[1] + extent.u[0];
    if ((sint32)extent_pair < (sint32)max_distance)
        return 1;
    if (kind == 2)
    {
        GAME_OBJECT *actor = item->target.actor;
        if (actor == query->actor)
            return 1;
    }
    if (kind == 1)
    {
        const MATRIX *src_matrix = &item->target.box->matrix;
        EGSGeometry_TransformVector(&pos.xyz, src_matrix, &pos.xyz);
        pos.u[0] += src_matrix->t[0];
        pos.u[1] += src_matrix->t[1];
        pos.u[2] += src_matrix->t[2];
    }
    else if (kind == 2)
    {
        ((uint8 *)&matrix)[18] = 0; /* sf-point-collision-private-matrix-padding repair */
        ((uint8 *)&matrix)[19] = 0;
        for (idx = 0; idx < 9; ++idx)
        {
            const MATRIX *src_matrix = &item->target.actor->animation->frame->world;
            coeff = (uint16)src_matrix->m[idx / 3][idx % 3];
            if (idx & 1)
                coeff = 0 - coeff;
            matrix.m[idx / 3][idx % 3] = (sint16)(uint16)coeff;
        }
        matrix.t[0] = (uint32)item->target.actor->animation->frame->world.t[0];
        matrix.t[1] = 0 - (uint32)item->target.actor->animation->frame->world.t[1];
        matrix.t[2] = (uint32)item->target.actor->animation->frame->world.t[2];
        EGSMath_MatrixInvert(&matrix, &matrix);
        EGSGeometry_TransformVector(&pos.xyz, &matrix, &pos.xyz);
        pos.u[0] += matrix.t[0];
        pos.u[1] += matrix.t[1];
        pos.u[2] += matrix.t[2];
    }
    else
    {
        model_bounds = item->target.anim->master->bounds;
        center.u[0] = model_bounds[1].vx + ((uint32)model_bounds[0].vx);
        center.u[1] = model_bounds[1].vy + ((uint32)model_bounds[0].vy);
        center.u[2] = model_bounds[1].vz + ((uint32)model_bounds[0].vz);
        for (idx = 0; idx < 3; ++idx)
        {
            center.u[idx] = point_contact_half(center.u[idx]);
        }
        for (idx = 0; idx < 3; ++idx)
        {
            pos.u[idx] -= center.u[idx];
        }
    }
    if (kind == 1)
    {
        bounds[0].u[0] = 0;
        bounds[0].u[1] = 0;
        bounds[0].u[2] = 0;
        box = item->target.box;
        for (idx = 0; idx < 4; ++idx)
        {
            bounds[1].u[idx] = box->extent.u[idx];
        }
    }
    else
    {
        if (kind == 2)
            model_bounds = item->target.actor->animation->master->bounds;
        else
            model_bounds = item->target.anim->master->bounds;
        memcpy(bounds, model_bounds, sizeof(bounds));
        max_y = bounds[1].u[1];
        min_y = bounds[0].u[1];
        bounds[0].u[1] = 0 - max_y;
        bounds[1].u[1] = 0 - min_y;
        if (kind == 3)
        {
            for (idx = 0; idx < 3; ++idx)
            {
                center.u[idx] = point_contact_half(bounds[1].u[idx] + bounds[0].u[idx]);
            }
            for (idx = 0; idx < 3; ++idx)
            {
                bounds[0].u[idx] -= center.u[idx];
            }
            for (idx = 0; idx < 3; ++idx)
            {
                bounds[1].u[idx] -= center.u[idx];
            }
        }
    }
    for (idx = 0; idx < 3; ++idx)
    {
        if ((sint32)pos.u[idx] < (sint32)bounds[0].u[idx] || (sint32)bounds[1].u[idx] < (sint32)pos.u[idx])
            return 1;
    }
    *accepted_ret = 1;
    if (kind == 2 && item->trigger_flags & 2)
    {
        GAME_OBJECT *actor = item->target.actor;
        SysPostMessage(26, 1, query->actor->identity, actor->identity, 0, 0, 0, 0);
    }
    return 1;
}

uint32 HotboxInit(ANIMATION *anim)
{
    FUNCTION_MARKER(0x80082FD8, "SCUS_942.40");
    uint32 box_count, idx;
    COLLISION_HOTBOX *boxes;
    EGSDisplayGetSectorRotBoxList(anim, &box_count, &boxes);
    if (!box_count)
        return 0;
    idx = 0;
    do
    {
        COLLISION_HOTBOX *box = &boxes[idx];
        uint32 kind = (uint8)box->flags;
        if (kind == 16)
        {
            if ((sint32)box->payload < 0)
                NPCInitHotBoxGenerator();
        }
        if (kind == 18)
        {
            uint32 offset = box->payload + 68 + box->file_offset;
            uint32 file_size = animation_res_file_size(box->res);
            if (box->camera_offset_valid || offset > file_size || 16 > file_size - offset)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: invalid or repeated native hotbox camera relocation\n"));
                abort();
            }
            animation_res_file_span(box->res, offset, 0, 4);
            box->camera_offset = offset;
            box->camera_offset_valid = 1;
        }
        ++idx;
    } while (idx < box_count);
    return 0;
}

static sint32 HotboxCallback(const COLLISION_ITEM *request, uint32 query_mode, GAME_OBJECT *query_context)
{
    FUNCTION_MARKER(0x800830AC, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 player_id, kind;
    GAME_OBJECT *actor;
    COLLISION_HOTBOX *box;
    VEC4 pos;
    sint32 part0, part1, target;
    uint8 enabled, action;
    player_id = player_actor_index;
    objects = level_object_table();
    desc = level_object_from(objects, player_id);
    actor = desc->actor;
    if (!hotbox_actions_enabled || (sint16)actor->parameters->damage_context <= 0)
        return 0;
    box = request->target.box;
    kind = box->flags & 255;
    if (kind == 20)
    {
        if ((uint32)(level_metadata.selected_level - 14) >= 2)
        {
            if ((sint16)player_actor->parameters->damage_context > 0 && !player_burning_phase)
                SysPostMessage(13, 4, 666, (sint32)player_id, 0, 0, 0, 0);
            return 1;
        }
        if (!electric_fence_enabled || game_update_clock & 3)
            return 1;
        part0 = (sint32)((uint32)randPSX()) % 15;
        pos.u[0] = actor->animation->parts[part0]->world.t[0];
        pos.u[1] = actor->animation->parts[part0]->world.t[1];
        pos.u[2] = actor->animation->parts[part0]->world.t[2];
        pos.u[1] = 0 - pos.u[1];
        pos.u[3] = 0;
        ParticleSparkFence(&pos);
        part1 = (sint32)((uint32)randPSX()) % 15;
        if (part0 != part1)
        {
            pos.u[0] = actor->animation->parts[part1]->world.t[0];
            pos.u[1] = actor->animation->parts[part1]->world.t[1];
            pos.u[2] = actor->animation->parts[part1]->world.t[2];
            pos.u[1] = 0 - pos.u[1];
            ParticleSparkFence(&pos);
        }
        DamageGOBJ(-1, -1, actor->identity, ((uint8)box->payload), 16);
        return 1;
    }
    if (kind == 17 || kind == 24)
    {
        if (box->flags & 0x200)
        {
            box->flags &= 0xFFFFFDFF;
            action = kind == 17 ? 55 : 56;
        }
        else
        {
            box->flags |= 0x200;
            action = kind == 17 ? 53 : 54;
        }
        CASRequestAction(actor->identity, action);
        return 1;
    }
    if (kind == 18)
    {
        enabled = (box->flags & 0x200) == 0;
        box->flags = enabled ? box->flags | 0x200 : box->flags & 0xFFFFFDFF;
        if (!box->camera_offset_valid)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: native hotbox camera used before relocation\n"));
            abort();
        }
        animation_res_file_read(box->res, box->camera_offset, box->camera_pos.u, sizeof(box->camera_pos.u));
        GameCameraSetModeFixed(enabled, 0, &box->camera_pos, 0, 1);
        return 1;
    }
    if (kind != 16)
        return 1;
    target = box->payload;
    if (box->flags & 0x200)
    {
        box->flags &= 0xFFFFFDFF;
        if (target < 0)
            return 1;
        action = 19;
    }
    else
    {
        box->flags |= 0x200;
        if (target < 0)
        {
            NPCEnableGenerator(target & 0x7FFFFFFF);
            return 1;
        }
        action = 18;
    }
    SysPostMessage(action, 4, 65534, ((sint32)box->payload), 0, 0, 0, 0);
    return 1;
}

static sint32 collision_contact_from_face(const COLLISION_FACE *face, COLLISION_CONTACT *contact_ret)
{
    FUNCTION_MARKER(0x80097ED8, "SCUS_942.40");
    sint32 vertex_count = face->vertex_count;
    uint32 dst_idx = 0;
    uint32 src_idx = 0;
    while ((sint32)dst_idx < vertex_count)
    {
        if (dst_idx >= COLLISION_CONTACT_VERTEX_LIMIT)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF 80097ED8: contact vertex destination is out of bounds\n"));
            abort();
        }
        sint32 x = face->vertices[src_idx]->vx;
        sint32 y = face->vertices[src_idx]->vy;
        const SVECTOR *vertex = face->vertices[src_idx];
        uint32 saved_idx = dst_idx;
        ++dst_idx;
        sint32 z = vertex->vz;
        ++src_idx;
        vertex_count = face->vertex_count;
    }
    contact_ret->n.v[0] = face->normal->vx;
    contact_ret->n.v[1] = face->normal->vy;
    contact_ret->n.v[2] = face->normal->vz;
    return 1;
}

static uint8 collision_node_overlap(const ANIMATION_FACE *face, const uint32 min[3], const uint32 max[3])
{
    const SVECTOR *vertices[4];
    sint32 vertex_count, y0, plane, idx;
    vertices[0] = face->polygon.vertices[0];
    vertices[1] = face->polygon.vertices[1];
    vertex_count = face->polygon.vertex_count;
    vertices[2] = face->polygon.vertices[2];
    if (vertex_count != 3 && vertex_count != 4)
        return 0;
    y0 = vertices[0]->vy;
    if (vertex_count == 4)
        vertices[3] = face->polygon.vertices[3];
    for (plane = 0; plane < 6; ++plane)
    {
        sint32 axis = plane < 2 ? 1 : (plane < 4 ? 0 : 2);
        sint32 bound = ((plane & 1) ? max[axis] : min[axis]);
        for (idx = 0; idx < vertex_count; ++idx)
        {
            sint32 coord = plane == 0 && idx == 0 ? y0 : (axis == 0 ? vertices[idx]->vx : axis == 1 ? vertices[idx]->vy : vertices[idx]->vz);
            if ((plane & 1) ? coord <= bound : coord >= bound)
                break;
        }
        if (idx == vertex_count)
            return 0;
    }
    return 1;
}

static ANIMATION_FACE *collision_actor_faces(GAME_OBJECT *actor)
{
    CHARACTER_ANIMATION *character;
    ACTOR_MOVEMENT *movement;
    uint32 x, z, ground_y;
    SVECTOR *v0;
    FUNCTION_MARKER(0x80097F98, "SCUS_942.40");
    character = actor->character_animation;
    if ((uint32)character->mode.kind != 4 && (character->flags[0] & 0x810000) != 0x800000)
        return actor->animation->faces;
    if ((uint32)character->mode.kind == 6 || actor == 0)
        return actor->animation->faces;
    if (!actor->movement || !actor->movement->character)
        return actor->animation->faces;
    support_face.polygon.vertex_count = 4;
    support_face.polygon.vertices = support_face.vertices;
    for (uint32 vertex_idx = 0; vertex_idx < 4; ++vertex_idx)
    {
        support_face.vertices[vertex_idx] = &support_vertices[vertex_idx];
    }
    support_face.polygon.normal = &support_face.polygon.normal_storage;
    support_face.polygon.metadata = (COLLISION_FACE_METADATA){0};
    support_face.polygon.normal->pad = 0;
    support_face.prev = NULL;
    support_face.next = NULL;
    movement = actor->movement;
    x = movement->translation.cur[0].u[0];
    z = movement->translation.cur[0].u[2];
    (void)movement->translation.cur[0].u[1];
    (void)movement->translation.cur[0].u[3];
    v0 = support_face.polygon.vertices[0];
    ground_y = actor->movement->character->ground_height;
    v0->vx = (sint16)(uint16)(x - 256);
    support_face.polygon.vertices[0]->vy = (sint16)(uint16)ground_y;
    support_face.polygon.vertices[0]->vz = (sint16)(uint16)(z - 256);
    support_face.polygon.vertices[1]->vx = (sint16)(uint16)(x - 256);
    support_face.polygon.vertices[1]->vy = (sint16)(uint16)ground_y;
    support_face.polygon.vertices[1]->vz = (sint16)(uint16)(z + 256);
    support_face.polygon.vertices[2]->vx = (sint16)(uint16)(x + 256);
    support_face.polygon.vertices[2]->vy = (sint16)(uint16)ground_y;
    support_face.polygon.vertices[2]->vz = (sint16)(uint16)(z + 256);
    support_face.polygon.vertices[3]->vx = (sint16)(uint16)(x + 256);
    support_face.polygon.vertices[3]->vy = (sint16)(uint16)ground_y;
    support_face.polygon.vertices[3]->vz = (sint16)(uint16)(z - 256);
    support_face.polygon.normal->vx = 0;
    support_face.polygon.normal->vy = 4096;
    support_face.polygon.normal->vz = 0;
    return &support_face;
}

static sint32 collision_detector_collect_contacts(GAME_OBJECT *actor, COLLISION_DETECTOR *detector, sint32 max_distance, COLLISION_CONTACT **contacts, uint32 *count_ret)
{
    CHARACTER_ANIMATION *character_anim;
    ANIMATION_FACE *faces, *face;
    VEC3 pos;
    VEC3 lower_center, upper_center;
    VEC3 vel, bias, lower, upper;
    VEC3 residual_max, residual_min;
    uint32 radius, scaled_margin, lower_y, upper_y, margin_abs;
    sint32 margin, floor_max_y, ceiling_min_y, floor_cutoff, prev_actor = -1;
    uint8 fixed_margin, collect, ground = 0, walkable = 0, wall = 0;
    sint32 axis, pass;
    FUNCTION_MARKER(0x80096A90, "SCUS_942.40");
    /* streamed vertices borrow retained level pages; notifications remain queued */
    character_anim = actor->character_animation;
    fixed_margin = character_anim->mode.kind == 9;
    if (!fixed_margin)
        fixed_margin = (character_anim->flags[0] & 0x400) != 0;
    for (axis = 0; axis < 3; ++axis)
    {
        residual_max.u[axis] = zero_motion.u[axis];
    }
    for (axis = 0; axis < 3; ++axis)
    {
        residual_min.u[axis] = zero_motion.u[axis];
    }
    collect = count_ret != 0 && contacts != 0;
    if (collect)
        *count_ret = 0;
    faces = collision_actor_faces(actor);
    for (axis = 0; axis < 3; ++axis)
    {
        pos.u[axis] = detector->pos.u[axis];
    }
    lower_y = pos.u[1] - detector->radius;
    upper_y = pos.u[1] + (detector->radius + detector->height);
    for (axis = 0; axis < 3; ++axis)
    {
        vel.u[axis] = detector->vel.u[axis];
    }
    radius = detector->radius;
    for (axis = 0; axis < 3; ++axis)
    {
        lower_center.u[axis] = pos.u[axis];
        upper_center.u[axis] = pos.u[axis];
    }
    lower_center.u[1] = lower_y + radius;
    upper_center.u[1] = upper_y - radius;
    scaled_margin = 1228 * radius;
    margin_abs = (sint32)scaled_margin < 0 ? 0 - scaled_margin : scaled_margin;
    margin = (sint32)margin_abs < 26208 ? 26208 : (sint32)margin_abs;
    floor_max_y = lower_center.u[1] + collision_motion_shift12(((sint32)vel.u[1] < 0 ? 0 : vel.u[1]) + (uint32)margin);
    ceiling_min_y = upper_center.u[1] + collision_motion_shift12(((sint32)vel.u[1] > 0 ? 0 : vel.u[1]) - (uint32)margin);
    swept_bounds(&pos, (sint32)radius, (sint32)lower_y, (sint32)upper_y, &vel, margin, margin, &lower, &upper);
    for (face = faces; face; face = face->next)
    {
        COLLISION_FACE *polygon = &face->polygon;
        if (!((uint16)face->polygon.normal_storage.pad & 1 << 0) && collision_node_overlap(face, lower.u, upper.u))
        {
            sint32 vertex_count = polygon->vertex_count;
            face->polygon.normal_storage.pad = (sint16)(uint16)(((uint16)face->polygon.normal_storage.pad) | 2);
            if (polygon->vertices[0]->vy <= floor_max_y || polygon->vertices[1]->vy <= floor_max_y || polygon->vertices[2]->vy <= floor_max_y || vertex_count == 4 && polygon->vertices[3]->vy <= floor_max_y)
                face->polygon.normal_storage.pad = (sint16)(uint16)((uint16)face->polygon.normal_storage.pad | 8);
            if (polygon->vertices[0]->vy >= ceiling_min_y || polygon->vertices[1]->vy >= ceiling_min_y || polygon->vertices[2]->vy >= ceiling_min_y || vertex_count == 4 && polygon->vertices[3]->vy >= ceiling_min_y)
                face->polygon.normal_storage.pad = (sint16)(uint16)((uint16)face->polygon.normal_storage.pad | 4);
        }
    }
    floor_cutoff = (uint32)floor_max_y - 20;
    for (pass = 0; pass < 2; ++pass)
    {
        for (face = faces; face; face = face->next)
        {
            COLLISION_FACE *polygon = &face->polygon;
            VEC3 correction, residual;
            sint32 vertex_count, ny, actor_id, distance;
            uint8 status = 0;
            if (!((uint16)face->polygon.normal_storage.pad & 2))
                continue;
            vertex_count = face->polygon.vertex_count;
            ny = face->polygon.normal_storage.vy;
            if (pass == 1)
            {
                if ((uint16)face->polygon.normal_storage.pad & 8 && ny >= -2047 && (ny >= 2896 || face->polygon.vertices[0]->vy >= floor_cutoff || face->polygon.vertices[1]->vy >= floor_cutoff || face->polygon.vertices[2]->vy >= floor_cutoff || vertex_count == 4 && face->polygon.vertices[3]->vy >= floor_cutoff))
                {
                    for (axis = 0; axis < 3; ++axis)
                    {
                        vel.u[axis] = detector->vel.u[axis];
                    }
                    status = contact_response(&lower_center, (sint32)radius, &vel, polygon, max_distance, (sint32)scaled_margin, 26208, 19648, &distance, &correction, &residual);
                }
            }
            else if ((uint16)face->polygon.normal_storage.pad & 4 && ny < 2048)
            {
                for (axis = 0; axis < 3; ++axis)
                {
                    vel.u[axis] = detector->vel.u[axis];
                }
                status = contact_response(&upper_center, (sint32)radius, &vel, polygon, max_distance, (sint32)scaled_margin, fixed_margin ? 26208 : (sint32)(radius << 11), 19648, &distance, &correction, &residual);
            }
            if (!status)
                continue;
            actor_id = ((uint16)face->polygon.normal_storage.pad >> 4 & 1023) - 1;
            if (actor_id >= 0 && actor_id != prev_actor && (uint16)face->polygon.normal_storage.pad & 1 << 14)
            {
                LEVEL_OBJECT_DESCRIPTOR *desc = level_object_at(actor_id);
                if (desc->actor->runtime_flags[2] != 7)
                {
                    uint8 notify = actor_id == 666;
                    if (!notify)
                    {
                        uint32 definition = desc->definition_index;
                        LEVEL_DEFINITION_TABLE definitions = level_definition_table();
                        sint32 classification = ((sint16)(uint16)level_definition_read_from(definitions, definition).classification);
                        notify = classification != 32 && classification != 55;
                    }
                    if (notify)
                    {
                        SysPostMessage(26, 1, actor->identity, actor_id, 0, 0, 0, 0);
                    }
                }
            }
            prev_actor = actor_id;
            if (status != 1)
                continue;
            if (ny >= 2897)
            {
                sint32 edge;
                for (edge = 0; edge < vertex_count; ++edge)
                {
                    sint32 next = edge == vertex_count - 1 ? 0 : edge + 1;
                    sint32 edge_len[3], swap;
                    for (axis = 0; axis < 3; ++axis)
                    {
                        const SVECTOR *end = face->polygon.vertices[next];
                        const SVECTOR *start = face->polygon.vertices[edge];
                        sint32 delta = (axis == 0 ? end->vx : axis == 1 ? end->vy : end->vz) - (axis == 0 ? start->vx : axis == 1 ? start->vy : start->vz);
                        edge_len[axis] = delta < 0 ? -delta : delta;
                    }
                    if (edge_len[0] < edge_len[1])
                    {
                        swap = edge_len[0];
                        edge_len[0] = edge_len[1];
                        edge_len[1] = swap;
                    }
                    if (edge_len[0] < edge_len[2])
                    {
                        swap = edge_len[0];
                        edge_len[0] = edge_len[2];
                        edge_len[2] = swap;
                    }
                    if ((uint32)(edge_len[0] + ((edge_len[1] + edge_len[2]) >> 2) - 1) < 10)
                        status = 0;
                }
            }
            if (status != 1)
                continue;
            if (actor_id >= 0 && actor_id != 666)
            {
                LEVEL_OBJECT_TABLE objects = level_object_table();
                uint32 definition = level_object_from(objects, actor_id)->definition_index;
                LEVEL_DEFINITION_TABLE definitions = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(definitions, definition).classification) == 55)
                {
                    if (actor->character_animation->flags[0] & 8 || actor->character_animation->mode.kind == 8 || actor->character_animation->flags[0] & 0x400)
                        status = 0;
                }
            }
            if (status != 1)
                continue;
            if (collect && !((uint16)face->polygon.normal_storage.pad & 1 << 15) && (sint32)*count_ret > 0)
            {
                COLLISION_CONTACT **cursor = contacts;
                sint32 idx = 0;
                do
                {
                    if (distance < 20960 || (sint32)(*cursor)->distance < 20960)
                    {
                        COLLISION_CONTACT *prev = *cursor;
                        if (!(prev->face_flags & 0x8000))
                        {
                            const SVECTOR *n = polygon->normal;
                            uint32 dot = EGSMathFIXMul(n->vx, (sint32)((uint32)prev->n.v[0]));
                            n = polygon->normal;
                            prev = *cursor;
                            dot += EGSMathFIXMul(n->vy, (sint32)((uint32)prev->n.v[1]));
                            n = polygon->normal;
                            prev = *cursor;
                            dot += EGSMathFIXMul(n->vz, (sint32)((uint32)prev->n.v[2]));
                            if ((sint32)dot < -4014)
                            {
                                status = 0;
                                break;
                            }
                        }
                    }
                    ++idx;
                    ++cursor;
                    if (idx >= (sint32)*count_ret)
                        break;
                } while (1);
            }
            if (status != 1)
                continue;
            for (axis = 0; axis < 3; ++axis)
            {
                detector->vel.u[axis] += correction.u[axis];
            }
            for (axis = 0; axis < 3; ++axis)
            {
                detector->response.u[axis] += correction.u[axis];
            }
            for (axis = 0; axis < 3; ++axis)
            {
                if ((sint32)residual_max.u[axis] < (sint32)residual.u[axis])
                    residual_max.u[axis] = residual.u[axis];
                if ((sint32)residual.u[axis] < (sint32)residual_min.u[axis])
                    residual_min.u[axis] = residual.u[axis];
            }
            if (ny < 2048)
            {
                if (ny >= -2048)
                    wall = 1;
            }
            else if (pass == 1)
            {
                ground = 1;
                if (ny >= 2896)
                    walkable = 1;
            }
            if (collect && (sint32)*count_ret < COLLISION_CONTACT_CAPACITY)
            {
                uint32 contact_idx = *count_ret;
                COLLISION_CONTACT *contact;
                uint8 frictionless = 0;
                collision_contact_from_face(polygon, contacts[contact_idx]);
                if (actor_id >= 0 && actor_id != 666)
                {
                    LEVEL_OBJECT_TABLE objects = level_object_table();
                    uint32 definition = level_object_from(objects, actor_id)->definition_index;
                    LEVEL_DEFINITION_TABLE definitions = level_definition_table();
                    sint32 classification = ((sint16)(uint16)level_definition_read_from(definitions, definition).classification);
                    frictionless = classification == 15 || classification == 67;
                }
                contact_idx = *count_ret;
                contact = contacts[contact_idx];
                contact->resistance[COLLISION_RESISTANCE_LOW_SPEED] = frictionless ? 0 : 6195;
                contact_idx = *count_ret;
                contact = contacts[contact_idx];
                contact->resistance[COLLISION_RESISTANCE_HIGH_SPEED] = frictionless ? 0 : 2162;
                contact_idx = *count_ret;
                contact = contacts[contact_idx];
                contact->distance = distance;
                contact_idx = *count_ret;
                contact = contacts[contact_idx];
                contact->face_flags = polygon->normal_storage.pad;
                *count_ret += 1;
            }
        }
    }
    for (axis = 0; axis < 3; ++axis)
    {
        bias.u[axis] = (sint32)(residual_max.u[axis] + residual_min.u[axis]) / 3;
    }
    for (axis = 0; axis < 3; ++axis)
    {
        detector->response.u[axis] += bias.u[axis];
    }
    for (face = faces; face; face = face->next)
    {
        face->polygon.normal_storage.pad = (sint16)(uint16)((uint16)face->polygon.normal_storage.pad & 0xFFF1);
    }
    if (walkable)
    {
        ACTOR_MOVEMENT *movement = actor->movement;
        movement->flags |= 0x100000;
    }
    if (ground)
    {
        ACTOR_MOVEMENT *movement = actor->movement;
        movement->flags |= 4;
    }
    if (wall)
    {
        ACTOR_MOVEMENT *movement = actor->movement;
        uint32 flags = movement->flags | 2;
        movement->flags = flags;
        return (sint32)flags;
    }
    return 0;
}

static sint32 collision_motion_coordinate_step(sint32 val)
{
    if (val >= 0)
        return val >> 12;
    return (sint32)(0u - ((sint32)(0u - val) >> 12));
}

static sint32 collision_update_surface_flags(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    uint32 prev_flags;
    VEC4 vel;
    VEC4 bounds;
    uint32 ground_y;
    CHARACTER_MOVEMENT *character;
    uint32 idx;
    sint32 gap = 0;
    sint32 grabbing = 0;
    FUNCTION_MARKER(0x8006F8C0, "SCUS_942.40");
    movement = actor->movement;
    prev_flags = movement->flags;
    movement->flags = prev_flags & 0xFFFFFDFF;
    movement = actor->movement;
    movement->flags &= 0xFFFFFBFF;
    movement = actor->movement;
    movement->flags &= 0xFFFFF7FF;
    movement = actor->movement;
    movement->flags &= 0xFFDFFFFF;
    movement = actor->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        vel.u[idx] = movement->translation.cur[2].u[idx];
    }
    movement = actor->movement;
    ground_y = movement->character->ground_height;
    for (idx = 0; idx < 4; ++idx)
    {
        bounds.u[idx] = movement->bounds[0].u[idx];
    }
    if (actor != NULL)
    {
        movement = actor->movement;
        if (movement != NULL)
        {
            COLLISION_STATE *col = movement->collision;
            if (col != NULL)
                grabbing = col->mode == 1;
        }
    }
    if (!grabbing && ground_y != 0x80000001)
        gap = ground_y - bounds.u[1];
    if ((prev_flags & 0x200) != 0 || gap >= 705 && (prev_flags & 0x200000) != 0 && (prev_flags & 0x80000) == 0)
    {
        movement = actor->movement;
        if ((movement->flags & 0x100000) != 0)
            movement->flags |= 0x400;
        else
        {
            movement->flags |= 0x200000;
            if (gap >= 1297)
            {
                movement = actor->movement;
                movement->flags |= 0x200;
            }
        }
    }
    else if ((prev_flags & 0x200000) != 0 || (sint32)vel.u[1] < -73626)
    {
        movement = actor->movement;
        grabbing = 0;
        if ((movement->flags & 0x100000) == 0 && actor != NULL && movement != NULL)
        {
            COLLISION_STATE *col = movement->collision;
            if (col != NULL)
                grabbing = col->mode == 1;
        }
        if ((movement->flags & 0x100000) != 0 || grabbing)
        {
            if (gap >= 289)
                movement->flags |= 0x800;
        }
        else
        {
            movement = actor->movement;
            movement->flags |= 0x200000;
        }
    }
    movement = actor->movement;
    grabbing = 0;
    if ((movement->flags & 0x100000) == 0 && actor != NULL && movement != NULL)
    {
        COLLISION_STATE *col = movement->collision;
        if (col != NULL)
            grabbing = col->mode == 1;
    }
    if (((movement->flags & 0x100000) != 0 || grabbing || ground_y == 0x80000001) != 0u)
    {
        character = actor->movement->character;
        character->ground_height = bounds.u[1];
    }
    return 1;
}

static sint32 collision_update_distance_flags(GAME_OBJECT *actor, sint32 distance)
{
    ACTOR_MOVEMENT *movement;
    uint32 flags = 0;
    FUNCTION_MARKER(0x8006FB70, "SCUS_942.40");
    movement = actor->movement;
    if ((movement->flags & 4) != 0)
    {
        movement->flags &= 0xFFFFFEFF;
        movement = actor->movement;
    }
    if ((movement->flags & 0x100000) != 0)
        movement->flags &= 0xFFF7FFFF;
    if (distance <= 0x40000 || (actor->movement->flags & 4) != 0)
    {
        movement = actor->movement;
        if ((movement->flags & 0x100000) == 0)
            movement->flags |= 0x80000;
    }
    if (distance > 0x40000)
    {
        movement = actor->movement;
        flags = movement->flags | 0x100;
        if ((movement->flags & 4) == 0)
            movement->flags = flags;
    }
    return (sint32)flags;
}

static sint32 collision_apply_rotation_response(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    VEC4 angular_vel;
    uint32 idx;
    uint32 acc_coord;
    FUNCTION_MARKER(0x8006FC48, "SCUS_942.40");
    if (actor->runtime_flags[2] - 1u < 2)
    {
        uint32 yaw_drag;
        movement = actor->movement;
        for (idx = 0; idx < 4; ++idx)
        {
            angular_vel.u[idx] = movement->rotation.cur[2].u[idx];
        }
        yaw_drag = 0 - angular_vel.u[1];
        movement = actor->movement;
        movement->rotation.next[3].u[0] = movement->rotation.next[3].u[0];
        movement = actor->movement;
        movement->rotation.next[3].u[1] += yaw_drag;
        movement = actor->movement;
        acc_coord = movement->rotation.next[3].u[2];
        movement->rotation.next[3].u[2] = acc_coord;
        return (sint32)acc_coord;
    }
    movement = actor->movement;
    if ((movement->flags & 4) == 0)
        return 0;
    for (idx = 0; idx < 3; ++idx)
    {
        angular_vel.u[idx] = movement->rotation.next[2].u[idx] + movement->rotation.next[3].u[idx];
        if (idx < 2)
            movement = actor->movement;
    }
    movement = actor->movement;
    {
        uint32 damping = movement->collision_response.u[3];
        if (damping == 0)
        {
            angular_vel.u[0] = 0;
            angular_vel.u[1] = 0;
            angular_vel.u[2] = 0;
        }
        else if (damping != 4096)
        {
            for (idx = 0; idx < 3; ++idx)
            {
                angular_vel.u[idx] = EGSMathFIXMul((sint32)angular_vel.u[idx], (sint32)damping);
            }
        }
    }
    movement = actor->movement;
    {
        if (movement->collision_response.u[2] == 4096)
        {
            angular_vel.u[0] <<= 1;
            angular_vel.u[2] <<= 1;
            angular_vel.u[1] <<= 1;
        }
        else if (movement->collision_response.u[2] != 0)
        {
            uint32 rebound = movement->collision_response.u[2] + 4096;
            for (idx = 0; idx < 3; ++idx)
            {
                angular_vel.u[idx] = EGSMathFIXMul((sint32)angular_vel.u[idx], (sint32)rebound);
            }
        }
    }
    for (idx = 0; idx < 3; ++idx)
    {
        movement = actor->movement;
        acc_coord = movement->rotation.next[3].u[idx] - angular_vel.u[idx];
        movement->rotation.next[3].u[idx] = acc_coord;
    }
    return (sint32)acc_coord;
}

void CollisionGobjBasicUpdate_Human(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8006FED0, "SCUS_942.40");
    VEC4 plane_pos, n, tangent;
    plane_pos.v[3] = 0; /* sf-contact-plane-private-fourths repair */
    n.v[3] = 0;
    tangent.v[3] = 0;
    VEC4 impulse = zero_motion;
    if (actor)
    {
        ACTOR_MOVEMENT *movement = actor->movement;
        if (movement)
        {
            CHARACTER_MOVEMENT *character = movement->character;
            if (character)
            {
                VEC4 pos = movement->translation.cur[0];
                /* preserve the pre-call character capture */
                const sint8 *hip = CASGetHipMotion(actor->identity);
                if (hip)
                {
                    impulse.v[2] = (uint32)impulse.v[2] - ((uint32)(sint32)hip[2] << 12);
                    impulse.v[0] = (uint32)impulse.v[0] - ((uint32)(sint32)hip[0] << 12);
                    pos.v[1] = (uint32)pos.v[1] - (uint32)(sint32)hip[1];
                }
                else
                {
                    VEC4 zero = zero_motion;
                    VEC4 bounds = movement->bounds[0];
                    bounds.v[1] = (uint32)bounds.v[1] - 9;
                    pos.v[1] = (uint32)bounds.v[1] + (uint32)zero.v[1];
                }
                VEC4 start = movement->character->route_start;
                VEC4 end = movement->character->route_end;
                sint32 route_len;
                if (character->route_dirty)
                {
                    VEC3 span;
                    span.v[0] = (uint32)end.v[0] - (uint32)start.v[0];
                    span.v[1] = (uint32)end.v[1] - (uint32)start.v[1];
                    span.v[2] = (uint32)end.v[2] - (uint32)start.v[2];
                    sint32 min_y;
                    if (end.v[0] == start.v[0] && (min_y = start.v[1], end.v[2] == start.v[2]))
                    {
                        n.v[1] = 4096;
                        n.v[0] = 0;
                        n.v[2] = 0;
                        plane_pos.v[0] = start.v[0];
                        if (end.v[1] < start.v[1])
                            min_y = end.v[1];
                        plane_pos.v[1] = min_y;
                        plane_pos.v[2] = start.v[2];
                    }
                    else
                    {
                        VEC3 side;
                        side.v[1] = 0;
                        side.v[0] = span.v[2];
                        side.v[2] = 0 - (uint32)span.v[0];
                        vector_cross_integer(&span, &side, &n.xyz);
                        GTEMath_VectorNormal(&n.xyz, &n.xyz);
                        sint32 start_dist, end_dist;
                        EGSGeometry_GetFuzzyDistancePoint2Point(&start.xyz, &pos.xyz, (uint32 *)&start_dist);
                        EGSGeometry_GetFuzzyDistancePoint2Point(&end.xyz, &pos.xyz, (uint32 *)&end_dist);
                        if (end_dist < start_dist)
                            plane_pos = end;
                        else
                            plane_pos = start;
                    }
                    tangent.v[1] = 0;
                    tangent.v[0] = span.v[0];
                    tangent.v[2] = span.v[2];
                    sint32 tangent_len;
                    EGSMath_VectorModulus(&tangent.xyz, &tangent_len);
                    if (tangent_len)
                    {
                        tangent.v[0] = EGSMathFIXDiv(tangent.v[0], tangent_len);
                        tangent.v[2] = EGSMathFIXDiv(tangent.v[2], tangent_len);
                    }
                    else
                    {
                        tangent.v[0] = 0;
                        tangent.v[1] = 0;
                        tangent.v[2] = 0;
                    }
                    route_len = (uint32)tangent_len << 12;
                    movement->contact_position = plane_pos;
                    movement->contact_normal = n;
                    character->route_len = route_len;
                    character->route_tangent = tangent;
                    character->route_dirty = (uint8)0;
                    character->shadow_valid = (uint8)ShadowCalculateProjectionMatrix(&n, &character->shadow_matrix);
                }
                else
                {
                    plane_pos = movement->contact_position;
                    n = movement->contact_normal;
                    route_len = character->route_len;
                    tangent = character->route_tangent;
                }
                if ((actor->movement->flags & 4) != 0)
                {
                    VEC3 vel = zero_motion.xyz;
                    if ((actor->movement->flags & 0x100000) != 0)
                    {
                        impulse.v[2] -= character->launch_response[0];
                        impulse.v[1] -= character->launch_response[1];
                        VEC3 forward;
                        forward.v[0] = actor->animation->frame->world.m[0][2];
                        forward.v[1] = actor->animation->frame->world.m[1][2];
                        forward.v[2] = actor->animation->frame->world.m[2][2];
                        forward.v[1] = 0 - (uint32)forward.v[1];
                        VEC3 side;
                        side.v[1] = 0;
                        side.v[2] = 0 - (uint32)forward.v[0];
                        side.v[0] = forward.v[2];
                        if (impulse.v[0])
                        {
                            VEC3 lateral;
                            lateral.v[0] = EGSMathFIXMul(forward.v[2], impulse.v[0]);
                            lateral.v[1] = EGSMathFIXMul(side.v[1], impulse.v[0]);
                            lateral.v[2] = EGSMathFIXMul(side.v[2], impulse.v[0]);
                            vel.v[0] = (uint32)vel.v[0] + (uint32)lateral.v[0];
                            vel.v[1] = (uint32)vel.v[1] + (uint32)lateral.v[1];
                            vel.v[2] = (uint32)vel.v[2] + (uint32)lateral.v[2];
                        }
                        if (impulse.v[2])
                        {
                            VEC3 longitudinal;
                            longitudinal.v[0] = EGSMathFIXMul(forward.v[0], impulse.v[2]);
                            longitudinal.v[1] = EGSMathFIXMul(forward.v[1], impulse.v[2]);
                            longitudinal.v[2] = EGSMathFIXMul(forward.v[2], impulse.v[2]);
                            vel.v[0] = (uint32)vel.v[0] + (uint32)longitudinal.v[0];
                            vel.v[1] = (uint32)vel.v[1] + (uint32)longitudinal.v[1];
                            vel.v[2] = (uint32)vel.v[2] + (uint32)longitudinal.v[2];
                        }
                        sint32 impulse_x = EGSMathFIXMul(vel.v[0], n.v[0]);
                        sint32 impulse_y = EGSMathFIXMul(vel.v[1], n.v[1]);
                        sint32 impulse_dot = (uint32)impulse_x + (uint32)impulse_y + (uint32)EGSMathFIXMul(vel.v[2], n.v[2]);
                        VEC3 normal_impulse;
                        normal_impulse.v[0] = EGSMathFIXMul(n.v[0], impulse_dot);
                        normal_impulse.v[1] = EGSMathFIXMul(n.v[1], impulse_dot);
                        normal_impulse.v[2] = EGSMathFIXMul(n.v[2], impulse_dot);
                        vel.v[0] = (uint32)vel.v[0] - (uint32)normal_impulse.v[0];
                        vel.v[2] = (uint32)vel.v[2] - (uint32)normal_impulse.v[2];
                        vel.v[1] = (uint32)vel.v[1] - (uint32)normal_impulse.v[1] + (uint32)impulse.v[1];
                    }
                    vel.v[0] = (uint32)vel.v[0] + (uint32)((sint32)movement->translation.next[2].u[0]);
                    vel.v[1] = (uint32)vel.v[1] + (uint32)(sint32)movement->translation.next[2].u[1];
                    vel.v[2] = (uint32)vel.v[2] + (uint32)(sint32)movement->translation.next[2].u[2];
                    vel.v[0] = (uint32)vel.v[0] + (uint32)((sint32)movement->translation.next[3].u[0]);
                    vel.v[2] = (uint32)vel.v[2] + (uint32)(sint32)movement->translation.next[3].u[2];
                    vel.v[1] = (uint32)vel.v[1] + (uint32)(sint32)movement->translation.next[3].u[1];
                    sint32 inward_x = EGSMathFIXMul(vel.v[0], n.v[0]);
                    sint32 inward_y = EGSMathFIXMul(vel.v[1], n.v[1]);
                    sint32 inward_dot = (uint32)inward_x + (uint32)inward_y + (uint32)EGSMathFIXMul(vel.v[2], n.v[2]);
                    if (inward_dot < 0)
                    {
                        if (!character->launch_response[1])
                        {
                            if ((actor->movement->flags & 0x100000) != 0)
                            {
                                VEC3 separation;
                                separation.v[0] = EGSMathFIXMul(n.v[0], 52428);
                                separation.v[1] = EGSMathFIXMul(n.v[1], 52428);
                                separation.v[2] = EGSMathFIXMul(n.v[2], 52428);
                                vel.v[0] = (uint32)vel.v[0] + (uint32)separation.v[0];
                                vel.v[1] = (uint32)vel.v[1] + (uint32)separation.v[1];
                                vel.v[2] = (uint32)vel.v[2] + (uint32)separation.v[2];
                            }
                            else
                            {
                                vel.v[0] = EGSMathFIXMul(n.v[0], (sint32)((uint32)inward_dot + 52428));
                                vel.v[1] = EGSMathFIXMul(n.v[1], (sint32)((uint32)inward_dot + 52428));
                                vel.v[2] = EGSMathFIXMul(n.v[2], (sint32)((uint32)inward_dot + 52428));
                            }
                        }
                        vel.v[0] = 0 - (uint32)vel.v[0];
                        vel.v[1] = 0 - (uint32)vel.v[1];
                        vel.v[2] = 0 - (uint32)vel.v[2];
                        actor->movement->translation.next[3].u[0] += vel.v[0];
                        actor->movement->translation.next[3].u[1] += vel.v[1];
                        actor->movement->translation.next[3].u[2] += vel.v[2];
                    }
                }
                MovementGobjUpdateVelocity(actor, 1, 0);
                MovementGobjUpdateMovement(actor, 1, 0);
                actor->movement->flags &= ~0x100;
                actor->movement->flags &= ~4;
                actor->movement->flags &= ~0x100000;
                VEC3 correction = zero_motion.xyz;
                movement = actor->movement;
                VEC4 step = movement->translation.next[1];
                sint32 gap_y = (((uint32)pos.v[1] - (uint32)plane_pos.v[1]) << 12) + (uint32)(sint32)movement->translation.next[1].u[1];
                sint32 gap_z = (((uint32)pos.v[2] - (uint32)plane_pos.v[2]) << 12) + (uint32)(sint32)movement->translation.next[1].u[2];
                sint32 plane_x = EGSMathFIXMul(((sint32)((((uint32)pos.v[0] - (uint32)plane_pos.v[0]) << 12) + (uint32)step.v[0])), n.v[0]);
                sint32 plane_y = EGSMathFIXMul(gap_y, n.v[1]);
                sint32 plane_dist = (uint32)plane_x + (uint32)plane_y + (uint32)EGSMathFIXMul(gap_z, n.v[2]);
                if (plane_dist < 19649)
                {
                    /* retain the calls despite the unused dot product */
                    EGSMathFIXMul(step.v[0], n.v[0]);
                    EGSMathFIXMul(step.v[1], n.v[1]);
                    EGSMathFIXMul(step.v[2], n.v[2]);
                    actor->movement->flags |= 4;
                    if (n.v[1] >= 2896)
                        actor->movement->flags |= 0x100000;
                    correction.v[0] = EGSMathFIXMul(n.v[0], (sint32)(0 - (uint32)plane_dist));
                    correction.v[1] = EGSMathFIXMul(n.v[1], (sint32)(0 - (uint32)plane_dist));
                    correction.v[2] = EGSMathFIXMul(n.v[2], (sint32)(0 - (uint32)plane_dist));
                }
                actor->movement->translation.next[1].u[0] += correction.v[0];
                actor->movement->translation.next[1].u[1] += correction.v[1];
                actor->movement->translation.next[1].u[2] += correction.v[2];
                character->launch_response[0] = 0;
                character->launch_response[1] = 0;
                if (route_len || start.v[1] == end.v[1])
                {
                    VEC3 route_adjust = zero_motion.xyz;
                    movement = actor->movement;
                    VEC4 step_fixed = movement->translation.next[1];
                    VEC3 step_pos;
                    step_pos.v[0] = collision_motion_coordinate_step(step_fixed.v[0]);
                    step_pos.v[1] = collision_motion_coordinate_step(step_fixed.v[1]);
                    step_pos.v[2] = collision_motion_coordinate_step(step_fixed.v[2]);
                    VEC3 next_pos;
                    next_pos.v[0] = (uint32)pos.v[0] + (uint32)step_pos.v[0];
                    next_pos.v[2] = (uint32)pos.v[2] + (uint32)step_pos.v[2];
                    next_pos.v[1] = (uint32)pos.v[1] + (uint32)step_pos.v[1];
                    VEC3 route_delta;
                    route_delta.v[1] = (uint32)pos.v[1] + (uint32)step_pos.v[1] - (uint32)start.v[1];
                    route_delta.v[2] = (uint32)pos.v[2] + (uint32)step_pos.v[2] - (uint32)start.v[2];
                    route_delta.v[0] = (uint32)pos.v[0] + (uint32)step_pos.v[0] - (uint32)start.v[0];
                    if (start.v[0] == end.v[0] && start.v[1] == end.v[1] && start.v[2] == end.v[2])
                    {
                        route_adjust.v[0] = 0 - ((uint32)route_delta.v[0] << 12);
                        route_adjust.v[1] = 0;
                        route_adjust.v[2] = 0 - ((uint32)route_delta.v[2] << 12);
                    }
                    else
                    {
                        sint32 along = (uint32)route_delta.v[0] * (uint32)tangent.v[0] + (uint32)route_delta.v[2] * (uint32)tangent.v[2];
                        if (along >= -6)
                        {
                            sint32 cross_x = (uint32)route_delta.v[0] * (uint32)tangent.v[2];
                            if ((sint32)((uint32)route_len + 6) >= along)
                            {
                                VEC3 side;
                                side.v[0] = tangent.v[2];
                                side.v[1] = 0;
                                side.v[2] = 0 - (uint32)tangent.v[0];
                                sint32 cross_z = (uint32)route_delta.v[2] * (0 - (uint32)tangent.v[0]);
                                sint32 abs_side = (uint32)cross_x + (uint32)cross_z;
                                if (abs_side < 0)
                                    abs_side = 0 - (uint32)abs_side;
                                sint32 side_projection = (uint32)cross_x + (uint32)cross_z;
                                if (abs_side >= 26209)
                                {
                                    route_adjust.v[0] = EGSMathFIXMul(tangent.v[2], (sint32)(0 - ((uint32)cross_x + (uint32)cross_z)));
                                    route_adjust.v[1] = EGSMathFIXMul(side.v[1], (sint32)(0 - (uint32)side_projection));
                                    route_adjust.v[2] = EGSMathFIXMul(side.v[2], (sint32)(0 - (uint32)side_projection));
                                }
                            }
                            else
                            {
                                sint32 end_dy = (uint32)end.v[1] - (uint32)next_pos.v[1];
                                route_adjust.v[0] = ((uint32)end.v[0] - (uint32)next_pos.v[0]) << 12;
                                if (end_dy < 0)
                                    end_dy = 0;
                                route_adjust.v[1] = (uint32)end_dy << 12;
                                route_adjust.v[2] = ((uint32)end.v[2] - (uint32)next_pos.v[2]) << 12;
                                if (n.v[1] < 2896 && start.v[1] >= end.v[1])
                                {
                                    actor->movement->character->route_dirty = (uint8)1;
                                    CHARACTER_MOVEMENT *route = actor->movement->character;
                                    route->route_start = end;
                                    route = actor->movement->character;
                                    route->route_end = end;
                                }
                            }
                        }
                        else
                        {
                            route_adjust.v[0] = 0 - ((uint32)route_delta.v[0] << 12);
                            sint32 start_dy;
                            if (route_delta.v[1] > 0)
                                start_dy = 0;
                            else
                                start_dy = 0 - ((uint32)route_delta.v[1] << 12);
                            route_adjust.v[1] = start_dy;
                            route_adjust.v[2] = 0 - ((uint32)route_delta.v[2] << 12);
                            if (n.v[1] < 2896 && end.v[1] >= start.v[1])
                            {
                                actor->movement->character->route_dirty = (uint8)1;
                                CHARACTER_MOVEMENT *route = actor->movement->character;
                                route->route_start = start;
                                route = actor->movement->character;
                                route->route_end = start;
                            }
                        }
                    }
                    actor->movement->translation.next[1].u[0] += route_adjust.v[0];
                    actor->movement->translation.next[1].u[1] += route_adjust.v[1];
                    actor->movement->translation.next[1].u[2] += route_adjust.v[2];
                }
                MovementGobjUpdatePosition(actor, 1, 0);
                movement = actor->movement;
                VEC4 cur_pos = movement->translation.cur[0];
                VEC3 span;
                span.v[0] = (uint32)end.v[0] - (uint32)start.v[0];
                span.v[1] = (uint32)end.v[1] - (uint32)start.v[1];
                span.v[2] = (uint32)end.v[2] - (uint32)start.v[2];
                sint32 ground_y;
                if (end.v[0] == start.v[0] && (ground_y = start.v[1], end.v[2] == start.v[2]))
                {
                    if (end.v[1] < start.v[1])
                        ground_y = end.v[1];
                }
                else
                {
                    sint32 abs_x = span.v[0];
                    if (span.v[0] < 0)
                        abs_x = 0 - (uint32)span.v[0];
                    sint32 abs_z = span.v[2];
                    if (span.v[2] < 0)
                        abs_z = 0 - (uint32)span.v[2];
                    sint32 rise;
                    if (abs_z >= abs_x)
                    {
                        sint32 rise_num = (uint32)span.v[1] * ((uint32)cur_pos.v[2] - (uint32)start.v[2]);
                        if (!span.v[2])
                            arithmetic_fault(0x8006FED0, 0x80070F00);
                        if (span.v[2] == -1 && rise_num == 0x80000000)
                            arithmetic_fault(0x8006FED0, 0x80070F18);
                        rise = rise_num / span.v[2];
                    }
                    else
                    {
                        sint32 rise_num = (uint32)span.v[1] * ((uint32)cur_pos.v[0] - (uint32)start.v[0]);
                        if (!span.v[0])
                            arithmetic_fault(0x8006FED0, 0x80070EAC);
                        if (span.v[0] == -1 && rise_num == 0x80000000)
                            arithmetic_fault(0x8006FED0, 0x80070EC4);
                        rise = rise_num / span.v[0];
                    }
                    ground_y = (uint32)start.v[1] + (uint32)rise;
                }
                actor->movement->floor_height = ground_y;
                collision_update_surface_flags(actor);
                collision_update_distance_flags(actor, plane_dist);
                collision_apply_rotation_response(actor);
                return;
            }
        }
    }
    return;
}

uint32 CollisionGobjBasicUpdate_NonHuman(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *cached_movement, *movement;
    const VEC4 *reference_pos;
    VEC4 correction, pos, vel, acc, reaction;
    VEC3 next_vel, drag;
    uint32 idx, step_y, gap, bounce, friction, vel_coord, step_coord, acc_coord;
    FUNCTION_MARKER(0x80070F74, "SCUS_942.40");
    cached_movement = actor->movement;
    for (idx = 0; idx < 4; ++idx)
    {
        correction.u[idx] = zero_motion.u[idx];
    }
    movement = actor->movement;
    movement->flags &= ~4;
    movement = actor->movement;
    movement->flags &= ~0x100000;
    reference_pos = cached_movement->collision_mode == 3 ? &cached_movement->bounds[0] : &cached_movement->translation.cur[0];
    for (idx = 0; idx < 4; ++idx)
    {
        pos.u[idx] = reference_pos->u[idx];
    }
    step_y = cached_movement->translation.next[1].u[1];
    gap = cached_movement->floor_height - pos.u[1];
    if ((sint32)step_y < 0)
        gap += (uint32)((sint32)(0 - step_y) >> 12);
    else
        gap -= (uint32)((sint32)step_y >> 12);
    if ((sint32)((sint32)gap < 0 ? 0 - gap : gap) > 524286)
        goto finish;
    correction.u[1] = gap << 12;
    if ((sint32)correction.u[1] < -19648 || (sint32)cached_movement->translation.next[1].u[1] >= 21697)
        goto finish;
    for (idx = 0; idx < 3; ++idx)
    {
        movement = actor->movement;
        vel_coord = movement->translation.next[2].u[idx];
        next_vel.u[idx] = vel_coord + movement->translation.next[3].u[idx];
    }
    if ((sint32)next_vel.u[1] < 21697)
    {
        movement = actor->movement;
        movement->flags |= 4;
        movement = actor->movement;
        movement->flags |= 0x100000;
    }
    for (idx = 0; idx < 3; ++idx)
    {
        step_coord = cached_movement->translation.next[1].u[idx];
        cached_movement->translation.next[1].u[idx] = step_coord + correction.u[idx];
    }
    if (!(actor->movement->flags & 4))
        goto finish;
    for (idx = 0; idx < 4; ++idx)
    {
        reaction.u[idx] = zero_motion.u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        vel.u[idx] = cached_movement->translation.next[2].u[idx];
    }
    for (idx = 0; idx < 4; ++idx)
    {
        acc.u[idx] = cached_movement->translation.next[3].u[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        next_vel.u[idx] = vel.u[idx] + acc.u[idx];
    }
    bounce = cached_movement->collision_response.u[0];
    friction = cached_movement->collision_response.u[1];
    reaction.u[1] = (sint32)next_vel.u[1] < 0 ? 0 - next_vel.u[1] : 0;
    if (bounce && (sint32)next_vel.u[1] < 0)
        reaction.u[1] += EGSMathFIXMul((sint32)next_vel.u[1], (sint32)(0 - bounce));
    if (friction && (sint32)next_vel.u[1] < 0)
    {
        friction = 0 - friction;
        drag.u[0] = EGSMathFIXMul((sint32)next_vel.u[0], (sint32)friction);
        drag.u[1] = EGSMathFIXMul(0, (sint32)friction);
        drag.u[2] = EGSMathFIXMul((sint32)next_vel.u[2], (sint32)friction);
        reaction.u[0] += drag.u[0];
        reaction.u[1] += drag.u[1];
        reaction.u[2] += drag.u[2];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        acc_coord = cached_movement->translation.next[3].u[idx];
        cached_movement->translation.next[3].u[idx] = acc_coord + reaction.u[idx];
    }
finish:
    MovementGobjUpdatePosition(actor, 1, 0);
    MovementGobjUpdateVelocity(actor, 1, 0);
    MovementGobjUpdateMovement(actor, 1, 0);
    return collision_apply_rotation_response(actor);
}

sint32 CollisionGobjUpdate(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    COLLISION_STATE *col;
    uint32 *request;
    FUNCTION_MARKER(0x80071384, "SCUS_942.40");
    if (actor == NULL)
        return 0;
    movement = actor->movement;
    if (movement == NULL)
        return 0;
    if (movement->collision == NULL)
        return 0;
    movement->flags &= 0xFFEFFFFF;
    movement = actor->movement;
    movement->flags &= 0xFFFFFFFB;
    movement = actor->movement;
    movement->flags &= 0xFFFFFFFD;
    if (actor->movement->collision->mode == 1)
        col_grab_update(actor);
    else if (actor->movement->collision->mode == 3)
        col_detectors_update(actor);
    else
        return 0;
    collision_update_surface_flags(actor);
    col = actor->movement->collision;
    col->impulse.u[0] = 0;
    col->impulse.u[1] = 0;
    col->impulse.u[2] = 0;
    col->impulse_enabled = 1;
    col->impulse_axes[0] = 1;
    col->impulse_axes[1] = 1;
    col->impulse_axes[2] = 1;
    request = actor->movement->move_request.u;
    if (request[0] != 0 || request[1] != 0 || request[2] != 0)
    {
        uint32 z = request[2];
        uint32 y;
        uint32 idx;
        request[0] <<= 12;
        y = request[1];
        request[2] = z << 12;
        request[1] = y << 12;
        for (idx = 0; idx < 3; ++idx)
        {
            uint32 request_coord;
            uint32 step_coord;
            movement = actor->movement;
            request_coord = request[idx];
            step_coord = movement->translation.next[1].u[idx];
            movement->translation.next[1].u[idx] = step_coord + request_coord;
        }
        request[0] = 0;
        request[1] = 0;
        request[2] = 0;
    }
    if ((actor->animation->flags[2] & 2u) != 0 || actor->movement->collision->mode == 1)
        MovementGobjUpdatePosition(actor, 1, 0);
    collision_apply_rotation_response(actor);
    return 1;
}

static sint32 collision_find_ground(GAME_OBJECT *actor, uint8 *found_ret, COLLISION_FACE **face_ret, uint32 *height_ret, sint32 *dist_ret)
{
    ANIMATION_FACE *node;
    ACTOR_MOVEMENT *movement;
    COLLISION_FACE *face;
    const SVECTOR *v;
    uint32 idx;
    VEC4 pos;
    VEC3 vertices[5];
    sint32 vertex_count, max_y, ground_y, gap;
    uint8 eligible, inside, hit;
    FUNCTION_MARKER(0x8008836C, "SCUS_942.40");
    node = actor->animation->faces;
    movement = actor->movement;
    pos.u[0] = movement->bounds[0].u[0];
    pos.u[1] = movement->bounds[0].u[1];
    pos.u[2] = movement->bounds[0].u[2];
    pos.u[3] = movement->bounds[0].u[3];
    pos.u[1] -= 9;
    movement = actor->movement;
    pos.u[0] = movement->translation.cur[0].u[0];
    pos.u[1] = movement->translation.cur[0].u[1];
    pos.u[2] = movement->translation.cur[0].u[2];
    pos.u[3] = movement->translation.cur[0].u[3];
    pos.u[0] += actor->movement->collision->hip->translation.cur[0].u[0];
    pos.u[1] += actor->movement->collision->hip->translation.cur[0].u[1];
    pos.u[2] += actor->movement->collision->hip->translation.cur[0].u[2];
    pos.u[1] -= actor->movement->collision->hip->radius;
    actor->movement->floor_height = 0x80000001;
    *found_ret = 0;
    *face_ret = NULL;
    *dist_ret = 0x7FFFFFFF;
    max_y = pos.u[1] + 64;
    while (node)
    {
        face = &node->polygon;
        if (node->polygon.normal->vy >= 2049)
        {
            vertex_count = node->polygon.vertex_count;
            eligible = 0;
            if (vertex_count != 3 && vertex_count != 4)
                vertex_count = face->vertex_count;
            for (idx = 0; (sint32)idx < vertex_count; ++idx)
            {
                v = face->vertices[idx];
                if (max_y >= v->vy)
                {
                    eligible = 1;
                    break;
                }
            }
            if (eligible)
            {
                vertex_count = face->vertex_count;
                if (vertex_count < 3 || vertex_count > 5)
                {
                    DEBUG_OUTPUT(fprintf(stderr, "SF 8008836C: invalid candidate polygon vertex count %d\n", vertex_count));
                    abort();
                }
                for (idx = 0; (sint32)idx < vertex_count; ++idx)
                {
                    v = face->vertices[idx];
                    vertices[idx].v[0] = v->vx;
                    v = face->vertices[idx];
                    vertices[idx].v[1] = v->vy;
                    v = face->vertices[idx];
                    vertices[idx].v[2] = v->vz;
                }
                polygon_contains_xz(&pos.xyz, vertex_count, vertices, &inside);
                if (inside)
                {
                    EGSGeometryINT_PointProjectOnFacePlaneAlongY(&pos.xyz, vertices, &hit, &ground_y);
                    if (hit)
                    {
                        gap = pos.u[1] - ground_y;
                        if (gap >= -63 && gap < *dist_ret)
                        {
                            actor->movement->floor_height = ground_y;
                            *found_ret = 1;
                            *face_ret = face;
                            *height_ret = ground_y;
                            *dist_ret = gap;
                        }
                    }
                }
            }
        }
        node = node->next;
    }
    return 1;
}

static void collision_update_ground(GAME_OBJECT *actor)
{
    ACTOR_MOVEMENT *movement;
    COLLISION_STATE *col;
    ANIMATION *anim;
    COLLISION_FACE *face;
    uint32 height, idx;
    CHARACTER_MOVEMENT *character;
    uint8 found, anim_flags;
    VEC4 pos, n;
    sint32 distance, shadow_valid;
    FUNCTION_MARKER(0x80088770, "SCUS_942.40");
    if (!actor)
        return;
    movement = actor->movement;
    if (!movement)
        return;
    col = movement->collision;
    if (!col)
        return;
    if (col->mode == 1)
    {
        movement->flags &= 0xFFFFFEFF;
        movement = actor->movement;
        movement->flags &= 0xFFF7FFFF;
    }
    else
    {
        if (movement->flags & 4)
            movement->flags &= 0xFFFFFEFF;
        movement = actor->movement;
        if (movement->flags & 0x100000)
            movement->flags &= 0xFFF7FFFF;
    }
    collision_find_ground(actor, &found, &face, &height, &distance);
    col = actor->movement->collision;
    col->ground = face;
    if (face && face->vertex_count == 3)
    {
        anim = actor->animation;
        anim_flags = anim->flags[3] | 0x80;
    }
    else
    {
        anim = actor->animation;
        anim_flags = anim->flags[3] & 0x7F;
    }
    anim->flags[3] = anim_flags;
    if (face)
    {
        pos.v[0] = face->vertices[0]->vx;
        pos.v[1] = face->vertices[0]->vy;
        pos.v[2] = face->vertices[0]->vz;
        n.v[0] = face->normal->vx;
        n.v[1] = face->normal->vy;
        n.v[2] = face->normal->vz;
        movement = actor->movement;
        pos.v[3] = 0;
        n.v[3] = 0;
        for (idx = 0; idx < 4; ++idx)
        {
            movement->contact_position.u[idx] = pos.v[idx];
        }
        for (idx = 0; idx < 4; ++idx)
        {
            movement->contact_normal.u[idx] = n.v[idx];
        }
        shadow_valid = ShadowCalculateProjectionMatrix(&n, &actor->movement->character->shadow_matrix);
        character = actor->movement->character;
        character->shadow_valid = (uint8)shadow_valid;
    }
    else
        actor->movement->character->shadow_valid = 0;
    if (found && distance < 65 && face->normal_storage.vy < 2896 || actor->movement->flags & 4)
    {
        movement = actor->movement;
        if (movement->collision->mode != 1)
        {
            if (!(movement->flags & 0x100000))
            {
                movement->flags &= 0xFFFFFEFF;
                movement = actor->movement;
                movement->flags |= 0x80000;
                return;
            }
        }
    }
    if (!found || distance >= 65)
    {
        movement = actor->movement;
        if (movement->collision->mode != 1)
        {
            if (!(movement->flags & 4))
            {
                movement->flags |= 0x100;
                movement = actor->movement;
                movement->flags &= 0xFFF7FFFF;
            }
        }
    }
}

void FriendlyGobjUpdateAfterCollision(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8008B44C, "SCUS_942.40");
    collision_check_actor_hotboxes(actor);
    collision_update_ground(actor);
    GameSysRestartLevel();
    CollisionClearFakeFaces();
}

sint32 collision_update_sector_hotboxes(void)
{
    FUNCTION_MARKER(0x80075E80, "SCUS_942.40");
    sint32 sector = ((sint16)level_current_sector);
    sint32 sector_count;
    uint32 box_count;
    COLLISION_HOTBOX *boxes;
    uint32 idx;
    COLLISION_HOTBOX *box;
    if (!sector)
        return 1;
    sector_count = level_terrain.sector_count;
    XASSERT(sector >= 0 && sector < sector_count);
    if (sector < 0 || sector >= sector_count)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: invalid sector %d for hotbox update (%d sectors)\n", sector, sector_count));
        abort();
    }
    EGSDisplayGetSectorRotBoxList(level_terrain.sectors[(uint32)sector].animation, &box_count, &boxes);
    if (box_count)
    {
        idx = 0;
        do
        {
            box = &boxes[idx];
            if (box->flags & 0x10 && box->flags >> 9 & 1)
            {
                COLLISION_ITEM item = {.kind = 1, .trigger_flags = 0, .target.box = box};
                HotboxCallback(&item, 4, NULL);
            }
            ++idx;
        } while (idx < box_count);
    }
    return 1;
}

sint32 CobjInit(void)
{
    FUNCTION_MARKER(0x80073E48, "SCUS_942.40");
    uint32 idx, head_idx;
    sint32 count;
    collision_member_pool_reset();
    collision_secondary_group.bounds.target.anim = NULL;
    for (idx = 0; idx < COLLISION_MEMBER_HEAD_COUNT; ++idx)
    {
        collision_secondary_group.heads[COLLISION_MEMBER_HEAD_COUNT - 1u - idx] = NULL;
    }
    collision_actor_group.bounds.target.anim = NULL;
    for (idx = 0; idx < COLLISION_MEMBER_HEAD_COUNT; ++idx)
    {
        collision_actor_group.heads[COLLISION_MEMBER_HEAD_COUNT - 1u - idx] = NULL;
    }
    count = level_terrain.sector_count;
    if (count > 0)
    {
        idx = 0;
        do
        {
            LEVEL_TERRAIN_SECTOR *sector = &level_terrain.sectors[idx];
            COLLISION_GROUP *grp = &sector->collision;
            grp->sector = sector;
            grp->bounds.kind = 3;
            grp->bounds.target.anim = sector->animation;
            grp->bounds.trigger_flags = 0;
            for (head_idx = 0; head_idx < COLLISION_MEMBER_HEAD_COUNT; ++head_idx)
            {
                grp->heads[COLLISION_MEMBER_HEAD_COUNT - 1u - head_idx] = NULL;
            }
            count = level_terrain.sector_count;
            ++idx;
        } while ((sint32)idx < count);
    }
    return 1;
}

static sint32 CobjHandleHotBoxXZ(const COLLISION_GROUP *grp, uint8 *accepted_ret)
{
    FUNCTION_MARKER(0x80074D08, "SCUS_942.40");
    ANIMATION_RESOURCE *res = grp->bounds.target.anim->master->res;
    if (grp->sector->resource_state == LEVEL_TERRAIN_FLUSHED || !res)
        *accepted_ret = 0;
    else
    {
        sint16 sector = res->sector_id;
        uint8 active = *sector_face_activity_slot(&level_sector_activity, sector);
        *accepted_ret = active != 0;
    }
    return 1;
}

static sint32 CobjLoop(TRIGGER_QUERY *query)
{
    FUNCTION_MARKER(0x80075B08, "SCUS_942.40");
    sint32 group_idx = -3;
    sint32 sector = (sint16)query->sector;
    const uint8 *neighbours = level_sector_neighbours(sector);
    uint8 accepted = 0;
    for (;; group_idx += 1u)
    {
        COLLISION_GROUP *grp = NULL;
        COLLISION_MEMBER *member = NULL;
        COLLISION_HOTBOX *boxes = NULL;
        COLLISION_ITEM item = {.kind = 1, .trigger_flags = 0, .target.box = NULL};
        COLLISION_ACTION box_action = NULL;
        uint8 box_active = 0;
        uint32 mode, box_idx = 0, box_count = 0;
        sint32 enumerate_boxes;
        if (group_idx == -3)
            grp = &collision_actor_group;
        else if (group_idx == -2)
            grp = &collision_secondary_group;
        else
        {
            sint32 id = group_idx == -1 ? (sint16)query->sector : neighbours[(uint32)group_idx];
            if (id < level_terrain.sector_count && (group_idx != -1 || id >= 0))
                grp = &level_terrain.sectors[(uint32)id].collision;
        }
        if (!grp)
            return 1;
        TRIGGER_PREFILTER prefilter = query->prefilter;
        if (prefilter && grp->bounds.target.anim)
            prefilter(grp, &accepted);
        else
            accepted = 1;
        if (!accepted)
            continue;
        mode = query->mode;
        enumerate_boxes = group_idx >= -1 && (mode == 4 || mode == 0);
        if (enumerate_boxes)
            EGSDisplayGetSectorRotBoxList(grp->sector->animation, &box_count, &boxes);
        else
        {
            XASSERT(mode < COLLISION_MEMBER_HEAD_COUNT);
            member = grp->heads[mode];
        }
        while (enumerate_boxes || member)
        {
            if (enumerate_boxes)
            {
                sint32 found = 0;
                while (box_idx < box_count)
                {
                    COLLISION_HOTBOX *box = &boxes[box_idx];
                    item.target.box = box;
                    if (mode == 0 && box->flags & 1)
                    {
                        box_action = NULL;
                        found = 1;
                        break;
                    }
                    if (mode == 4 && box->flags & 16)
                    {
                        box_action = HotboxCallback;
                        box_active = box->flags >> 9 & 1;
                        found = 1;
                        break;
                    }
                    ++box_idx;
                }
                if (!found)
                    break;
            }
            TRIGGER_TEST test = query->test;
            if (test)
            {
                test = query->test;
                accepted = 0;
                test(enumerate_boxes ? &item : &member->item, &query->volume, &accepted);
                COLLISION_ACTION action = enumerate_boxes ? box_action : member->action;
                if (action)
                {
                    uint8 active = enumerate_boxes ? box_active : member->active;
                    if (accepted && active == 0 || !accepted && active == 1)
                    {
                        uint32 action_mode = query->mode;
                        GAME_OBJECT *subject = query->volume.actor;
                        action(enumerate_boxes ? &item : &member->item, action_mode, subject);
                    }
                }
                if (accepted && query->stop_on_accept == 1)
                    return 1;
            }
            if (enumerate_boxes)
                ++box_idx;
            else
                member = member->next;
        }
    }
}

static sint32 collision_check_actor_hotboxes(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80088154, "SCUS_942.40");
    ACTOR_MOVEMENT *movement = actor->movement;
    VEC4 pos;
    uint16 sector;
    TRIGGER_QUERY query;
    pos.u[0] = movement->translation.cur[0].u[0];
    pos.u[1] = movement->translation.cur[0].u[1];
    pos.u[2] = movement->translation.cur[0].u[2];
    pos.u[3] = movement->translation.cur[0].u[3];
    pos.u[1] = FriendlyGobjGetReferenceY(actor, 1);
    sector = level_current_sector;
    pos.u[1] += 105;
    query.mode = 4;
    query.stop_on_accept = 0;
    query.prefilter = CobjHandleHotBoxXZ;
    query.sector = sector;
    query.test = CobjHandleHotBox;
    query.volume.pos.u[0] = pos.u[0];
    query.volume.pos.u[1] = pos.u[1];
    query.volume.pos.u[2] = pos.u[2];
    query.volume.pos.u[3] = pos.u[3];
    query.volume.actor = actor;
    query.volume.radius = 2560;
    CobjLoop(&query);
    return 0;
}

sint32 CollisionGobjBasicInit(GAME_OBJECT *actor, sint32 floor_height, sint32 bounce, sint32 friction, sint32 rot_bounce, sint32 rot_friction)
{
    ACTOR_MOVEMENT *movement;
    FUNCTION_MARKER(0x8006E0D8, "SCUS_942.40");
    if (actor == 0)
        return 0;
    movement = actor->movement;
    if (movement == 0)
        return 0;
    movement->collision_mode = 2;
    movement->floor_height = floor_height;
    if (bounce < 0)
        bounce = 0;
    if (friction < 0)
        friction = 4096;
    if (rot_bounce < 0)
        rot_bounce = 0;
    if (rot_friction < 0)
        rot_friction = 4096;
    movement->collision_response.u[0] = bounce;
    movement->collision_response.u[1] = friction;
    movement->collision_response.u[2] = rot_bounce;
    movement->collision_response.u[3] = rot_friction;
    movement->floor_height = 0;
    return 1;
}

sint32 CollisionInit(void)
{
    FUNCTION_MARKER(0x8006E064, "SCUS_942.40");
    FriendlyInit();
    return 1;
}

sint32 FriendlyGobjGetReferenceY(GAME_OBJECT *actor, uint8 use_bounds)
{
    COLLISION_STATE *col = NULL;
    ACTOR_MOVEMENT *movement;
    CHARACTER_ANIMATION *character;
    ANIMATION *anim;
    COLLISION_GRAB_REQUEST *grab;
    uint32 part_y0, part_y1;
    FUNCTION_MARKER(0x80088ACC, "SCUS_942.40");
    if (actor)
    {
        movement = actor->movement;
        if (movement)
            col = movement->collision;
    }
    if ((uint32)actor->character_animation->mode.kind == 8)
    {
        if ((uint32)actor->runtime_flags[2] - 1 < 2)
        {
            anim = actor->animation;
            if (anim->master->flags & 0x400000)
            {
                if (!(anim->flags[0] & 0x10))
                {
                    if (actor->movement && col && col->mode == 1)
                    {
                        grab = col->grab;
                        if (grab)
                        {
                            if (grab->part == 8 || grab->part == 2)
                            {
                                return 0u - (actor->animation)->parts[col->grab->part]->world.t[1] - 212;
                            }
                        }
                    }
                }
            }
        }
        part_y0 = actor->animation->parts[8]->world.t[1];
        part_y0 = 0 - part_y0;
        part_y1 = actor->animation->parts[8]->world.t[1];
        part_y1 = 0 - part_y1;
        return ((sint32)part_y0 < (sint32)part_y1 ? part_y1 : part_y0) - 212;
    }
    movement = actor->movement;
    {
        uint32 floor_y = movement->floor_height;
        uint32 bounds_y = movement->bounds[0].u[1];
        bounds_y -= 9;
        character = actor->character_animation;
        if (!(character->flags[0] & 0x9000))
        {
            if ((uint32)character->mode.kind != 4 && (uint32)character->mode.kind != 10 && !(character->flags[0] & 0x800000))
            {
                if (!(actor->movement->flags & 0x100) && floor_y != 0x80000001 && (sint32)(bounds_y - floor_y) < 65)
                {
                    if (!col)
                        return floor_y;
                    if (col->mode != 1)
                        return floor_y;
                }
            }
        }
        if (use_bounds)
            return bounds_y;
    }
    return actor->movement->translation.cur[0].u[1] - 105;
}

static void GameSysRestartLevel(void)
{
    FUNCTION_MARKER(0x8008AD28, "SCUS_942.40");
    ;
}

typedef struct CONTACT_QUERY
{
    const VEC3 *center;
    const VEC3 *vel;
    sint32 radius, max_gap, tolerance, proj_radius, approach_limit;
    COLLISION_FACE *face;
    uint8 status;
    uint32 distance, approach;
    VEC3 intersection;
    VEC3 correction;
    VEC3 reaction;
    VEC3 residual;
} CONTACT_QUERY;

static uint32 collision_project_shift12(uint32 val)
{
    if ((sint32)val < 0)
        return 0 - (uint32)((sint32)(0 - val) >> 12);
    return (sint32)val >> 12;
}

static sint32 contact_plane(CONTACT_QUERY *query)
{
    FUNCTION_MARKER(0x80096708, "SCUS_942.40");
    COLLISION_FACE *face = query->face;
    {
        query->status = 0;
    }
    sint32 nx = face->normal->vx;
    sint32 ny = query->face->normal->vy;
    sint32 nz = query->face->normal->vz;
    VEC3 motion;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 step_coord = query->vel->u[axis];
        if ((sint32)step_coord < 0)
            motion.u[axis] = 0 - (uint32)((sint32)(0 - step_coord) >> 12);
        else
            motion.u[axis] = (sint32)step_coord >> 12;
    }
    uint32 approach = 0 - (motion.u[0] * nx + motion.u[1] * ny + motion.u[2] * nz);
    if ((sint32)approach < -21696)
        return 1;
    SVECTOR *vertex = query->face->vertices[0];
    uint32 dx = query->center->u[0] - vertex->vx;
    vertex = query->face->vertices[0];
    uint32 dy = query->center->u[1] - vertex->vy;
    vertex = query->face->vertices[0];
    uint32 dz = query->center->u[2] - vertex->vz;
    uint32 distance = dx * nx + dy * ny + dz * nz;
    dx <<= 12;
    dy <<= 12;
    dz <<= 12;
    uint32 separation = distance - approach - (((uint32)query->radius) << 12);
    if (query->max_gap < (sint32)separation)
        return (sint32)separation;
    if ((sint32)distance < (sint32)(0 - ((uint32)query->tolerance)))
        return 1;
    {
        query->status = 1;
    }
    {
        query->distance = distance;
    }
    {
        query->approach = approach;
    }
    uint32 step_x, step_y, step_z;
    if (query->approach_limit < (sint32)approach)
    {
        sint32 ratio = EGSMathFIXDiv((sint32)distance, approach);
        step_x = EGSMathFIXMul(((sint32)query->vel->u[0]), ratio);
        step_y = EGSMathFIXMul(((sint32)query->vel->u[1]), ratio);
        step_z = EGSMathFIXMul(((sint32)query->vel->u[2]), ratio);
    }
    else
    {
        sint32 overshoot = approach - distance;
        uint32 delta_x = EGSMathFIXMul(nx, overshoot);
        uint32 delta_y = EGSMathFIXMul(ny, overshoot);
        uint32 delta_z = EGSMathFIXMul(nz, overshoot);
        step_x = query->vel->u[0] + delta_x;
        step_y = query->vel->u[1] + delta_y;
        step_z = query->vel->u[2] + delta_z;
    }
    {
        query->intersection.u[0] = dx + step_x;
    }
    {
        query->intersection.u[1] = dy + step_y;
    }
    uint32 intersection_z = dz + step_z;
    {
        query->intersection.u[2] = intersection_z;
    }
    return (sint32)intersection_z;
}

static sint32 contact_finish(CONTACT_QUERY *query)
{
    FUNCTION_MARKER(0x800950C4, "SCUS_942.40");
    uint32 approach = query->approach;
    COLLISION_FACE *face = query->face;
    uint32 distance = query->distance;
    uint32 radius_scaled = ((uint32)query->radius) << 12;
    SVECTOR *n = face->normal;
    if (query->approach_limit < (sint32)approach)
    {
        sint32 dir_x = EGSMathFIXDiv(((sint32)query->vel->u[0]), approach);
        sint32 dir_y = EGSMathFIXDiv(((sint32)query->vel->u[1]), approach);
        sint32 dir_z = EGSMathFIXDiv(((sint32)query->vel->u[2]), approach);
        uint32 clearance = distance - radius_scaled;
        uint32 step_x = EGSMathFIXMul(dir_x, (sint32)clearance);
        uint32 step_y = EGSMathFIXMul(dir_y, (sint32)clearance);
        uint32 step_z = EGSMathFIXMul(dir_z, (sint32)clearance);
        {
            query->correction.u[0] = step_x - query->vel->u[0];
        }
        {
            query->correction.u[1] = step_y - query->vel->u[1];
        }
        {
            query->correction.u[2] = step_z - query->vel->u[2];
        }
        uint32 reaction_x = query->correction.u[0];
        {
            query->reaction.u[0] = reaction_x;
            query->reaction.u[1] = query->correction.u[1];
            query->reaction.u[2] = query->correction.u[2];
        }
        {
            query->residual.u[0] = 0;
        }
        {
            query->residual.u[1] = 0;
        }
        {
            query->residual.u[2] = 0;
        }
        return (sint32)reaction_x;
    }
    sint32 nx = n->vx;
    uint32 penetration = approach - distance;
    sint32 ny = n->vy;
    penetration += radius_scaled;
    sint32 nz = n->vz;
    {
        query->correction.u[0] = EGSMathFIXMul(nx, (sint32)penetration);
    }
    {
        query->correction.u[1] = EGSMathFIXMul(ny, (sint32)penetration);
    }
    {
        query->correction.u[2] = EGSMathFIXMul(nz, (sint32)penetration);
    }
    {
        query->reaction.u[0] = EGSMathFIXMul(nx, (sint32)approach);
    }
    {
        query->reaction.u[1] = EGSMathFIXMul(ny, (sint32)approach);
    }
    uint32 reaction_z = EGSMathFIXMul(nz, (sint32)approach);
    {
        query->reaction.u[2] = reaction_z;
    }
    reaction_z = query->reaction.u[2];
    uint32 delta_x = query->correction.u[0] - query->reaction.u[0];
    {
        query->residual.u[0] = delta_x;
    }
    uint32 delta_y = query->correction.u[1] - query->reaction.u[1];
    uint32 delta_z = query->correction.u[2] - reaction_z;
    {
        query->residual.u[1] = delta_y;
    }
    {
        query->residual.u[2] = delta_z;
    }
    return (sint32)delta_y;
}

static sint32 collision_polygon_point(const VEC3 *point, const COLLISION_FACE *face, sint32 radius)
{
    FUNCTION_MARKER(0x80095464, "SCUS_942.40");
    const SVECTOR *n;
    uint32 point_u_axis, u_axis, v_axis, idx;
    const SVECTOR *lhs, *rhs;
    VEC2 proj, vertices[6];
    sint32 abs_nx, abs_ny, abs_nz, max_n, vertex_count, u_lhs, u_rhs, v_lhs, v_rhs;
    uint8 reverse;
    n = face->normal;
    abs_nx = n->vx;
    if (abs_nx < 0)
        abs_nx = -abs_nx;
    abs_ny = n->vy;
    abs_nz = n->vz;
    if (abs_ny < 0)
        abs_ny = -abs_ny;
    if (abs_nz < 0)
        abs_nz = -abs_nz;
    max_n = abs_nx;
    if (abs_ny > max_n)
        max_n = abs_ny;
    if (abs_nz > max_n)
        max_n = abs_nz;
    vertex_count = face->vertex_count;
    if (vertex_count > 6)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 80095464: polygon exceeds six proj vertices\n"));
        abort();
    }
    n = face->normal;
    if (max_n == abs_nx)
    {
        reverse = n->vx >= 0;
        point_u_axis = 1;
        u_axis = 1;
        v_axis = 2;
    }
    else if (max_n == abs_ny)
    {
        reverse = n->vy < 0;
        point_u_axis = 0;
        u_axis = 0;
        v_axis = 2;
    }
    else
    {
        reverse = n->vz >= 0;
        point_u_axis = 0;
        u_axis = 0;
        v_axis = 1;
    }
    proj.u[0] = collision_project_shift12(point->u[point_u_axis]);
    if (reverse)
        proj.u[0] = 0 - proj.u[0];
    proj.u[1] = collision_project_shift12(point->u[v_axis]);
    vertices[0].u[0] = 0;
    vertices[0].u[1] = 0;
    for (idx = 1; (sint32)idx < (sint32)face->vertex_count; ++idx)
    {
        if (idx >= 6)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF 80095464: proj vertex destination is out of bounds\n"));
            abort();
        }
        if (reverse)
        {
            lhs = face->vertices[0];
            rhs = face->vertices[idx];
        }
        else
        {
            lhs = face->vertices[idx];
            rhs = face->vertices[0];
        }
        u_lhs = (u_axis == 0 ? lhs->vx : u_axis == 1 ? lhs->vy : lhs->vz);
        u_rhs = (u_axis == 0 ? rhs->vx : u_axis == 1 ? rhs->vy : rhs->vz);
        vertices[idx].u[0] = u_lhs - (uint32)u_rhs;
        lhs = face->vertices[idx];
        rhs = face->vertices[0];
        v_lhs = (v_axis == 0 ? lhs->vx : v_axis == 1 ? lhs->vy : lhs->vz);
        v_rhs = (v_axis == 0 ? rhs->vx : v_axis == 1 ? rhs->vy : rhs->vz);
        vertices[idx].u[1] = v_lhs - (uint32)v_rhs;
    }
    return (uint8)collision_polygon_2d(&proj, vertex_count, vertices, radius);
}

static sint32 contact_resolve(CONTACT_QUERY *query)
{
    FUNCTION_MARKER(0x80096A30, "SCUS_942.40");
    contact_plane(query);
    uint8 status = query->status;
    if (!status)
        return status;
    status = collision_polygon_point(&query->intersection, query->face, query->proj_radius);
    {
        query->status = status;
    }
    if (status)
        return contact_finish(query);
    return status;
}

uint8 contact_response(const VEC3 *center, sint32 radius, const VEC3 *vel, COLLISION_FACE *face, sint32 approach_limit, sint32 tolerance, sint32 proj_radius, sint32 max_gap, sint32 *distance_ret, VEC3 *reaction_ret, VEC3 *residual_ret)
{
    CONTACT_QUERY query;
    uint32 axis;
    query.center = center;
    query.vel = vel;
    query.radius = radius;
    query.face = face;
    query.approach_limit = approach_limit;
    query.tolerance = tolerance;
    query.proj_radius = proj_radius;
    query.max_gap = max_gap;
    contact_resolve(&query);
    if (query.status)
    {
        *distance_ret = query.distance;
        for (axis = 0; axis < 3; ++axis)
        {
            reaction_ret->u[axis] = query.reaction.u[axis];
        }
        for (axis = 0; axis < 3; ++axis)
        {
            residual_ret->u[axis] = query.residual.u[axis];
        }
    }
    return query.status;
}

uint8 contact_query(const VEC3 *center, sint32 radius, const VEC3 *vel, COLLISION_FACE *face, sint32 approach_limit, sint32 tolerance, sint32 proj_radius, sint32 max_gap, VEC3 *correction_ret)
{
    CONTACT_QUERY query;
    query.center = center;
    query.vel = vel;
    query.radius = radius;
    query.face = face;
    query.approach_limit = approach_limit;
    query.tolerance = tolerance;
    query.proj_radius = proj_radius;
    query.max_gap = max_gap;
    contact_resolve(&query);
    if (query.status)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            correction_ret->u[axis] = query.correction.u[axis];
        }
    }
    return query.status;
}

sint32 polygon_contains_xz(const VEC3 *point, sint32 vertex_count, const VEC3 *vertices, uint8 *inside_ret)
{
    FUNCTION_MARKER(0x80088290, "SCUS_942.40");
    uint32 count;
    uint32 idx = 0;
    *inside_ret = 1;
    count = vertex_count;
    if ((sint32)count <= 0)
        return 1;
    for (;;)
    {
        uint32 next = idx + 1;
        if ((sint32)((point->u[0] - vertices[idx].v[0]) * (((uint32)vertices[idx].v[2]) - ((uint32)vertices[next == count ? 0 : next].v[2])) + (point->u[2] - vertices[idx].v[2]) * (((uint32)vertices[next == count ? 0 : next].v[0]) - ((uint32)vertices[idx].v[0]))) > 0)
        {
            *inside_ret = 0;
            return 1;
        }
        count = vertex_count;
        idx = next;
        if ((sint32)idx >= (sint32)count)
            return 1;
    }
}

sint32 collision_polygon_2d(const VEC2 *point, sint32 vertex_count, const VEC2 *vertices, sint32 radius)
{
    FUNCTION_MARKER(0x800952A4, "SCUS_942.40");
    uint32 scaled_radius;
    if (radius < 0)
        scaled_radius = 0 - (uint32)((sint32)(0 - (uint32)radius) >> 12);
    else
        scaled_radius = radius >> 12;
    sint32 count = vertex_count;
    uint32 idx = 0;
    while ((sint32)idx < count)
    {
        uint32 next = idx + 1;
        if (next == (uint32)count)
            next = 0;
        uint32 edge_z = vertices[idx].u[1] - vertices[next].u[1];
        uint32 edge_x = vertices[next].u[0] - vertices[idx].u[0];
        uint32 abs_z = (sint32)edge_z < 0 ? 0 - edge_z : edge_z;
        uint32 abs_x = (sint32)edge_x < 0 ? 0 - edge_x : edge_x;
        uint32 len = abs_z + abs_x;
        uint32 delta = abs_z - abs_x;
        if ((sint32)delta < 0)
            delta = abs_x - abs_z;
        sint32 half = (sint32)len >> 1;
        sint32 quarter = (sint32)len >> 2;
        if ((sint32)delta < half)
            len -= quarter;
        else if ((sint32)((uint32)half + (uint32)quarter) >= (sint32)delta)
            len -= (uint32)((sint32)len >> 3);
        // both original scalar-only length passes have identical inputs and wrapping
        if ((sint32)len < 2)
            len = 1;
        uint32 product_x = (point->u[0] - vertices[idx].u[0]) * edge_z;
        uint32 product_z = (point->u[1] - vertices[idx].u[1]) * edge_x;
        ++idx;
        if ((sint32)(scaled_radius * len) < (sint32)(product_x + product_z))
            return 0;
        count = vertex_count;
    }
    return 1;
}

sint32 swept_bounds(const VEC3 *center, sint32 radius, sint32 lower_y, sint32 upper_y, const VEC3 *velocity, sint32 xz_step, sint32 y_step, VEC3 *lower, VEC3 *upper)
{
    FUNCTION_MARKER(0x80094DEC, "SCUS_942.40");
    uint32 axis, sign_vel, vel_coord, step, base, delta, coord, margin;
    for (axis = 0; axis < 3; ++axis)
    {
        sign_vel = velocity->u[axis];
        base = axis == 1 ? (uint32)lower_y : center->u[axis];
        step = axis == 1 ? (uint32)y_step : (uint32)xz_step;
        margin = axis == 1 ? 0 : (uint32)radius;
        vel_coord = velocity->u[axis];
        if ((sint32)((sint32)sign_vel > 0 ? 0 - step : sign_vel - step) >= 0)
        {
            coord = base + ((sint32)((sint32)vel_coord > 0 ? 0 - step : vel_coord - step) >> 12);
        }
        else
        {
            coord = base - ((sint32)((sint32)vel_coord > 0 ? step : step - vel_coord) >> 12);
        }
        lower->u[axis] = coord - margin;
    }
    for (axis = 0; axis < 3; ++axis)
    {
        sign_vel = velocity->u[axis];
        base = axis == 1 ? (uint32)upper_y : center->u[axis];
        step = axis == 1 ? (uint32)y_step : (uint32)xz_step;
        margin = axis == 1 ? 0 : (uint32)radius;
        vel_coord = velocity->u[axis];
        delta = (sint32)vel_coord < 0 ? step : vel_coord + step;
        if ((sint32)((sint32)sign_vel < 0 ? step : sign_vel + step) < 0)
            coord = base - ((sint32)(0 - delta) >> 12);
        else
            coord = base + ((sint32)delta >> 12);
        coord += margin;
        upper->u[axis] = coord;
    }
    return (sint32)coord;
}
