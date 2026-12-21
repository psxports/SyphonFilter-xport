#include "geometry.h"
#include "game.h"
#include "frame.h"

static sint32 frame_create_node(FRAME *frame, FRAME *parent);
static sint32 frame_remove_node(FRAME *frame);
static sint32 frame_orthonormalize(FRAME *frame);
static sint32 frame_set_orientation_with_up(FRAME *frame, const MATRIX *reference, const VEC3 *dir, const VECTOR *up, uint32 twist);

static sint32 parent_position(FRAME *frame, const VEC3 *pos);

FRAME world_origin_frame = {
    .world = {{{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}}, {0, 0, 0}},
    .node = NULL
};

static sint32 frame_set_orientation_basis(FRAME *frame, const MATRIX *reference, const VEC3 *forward, const VEC3 *right, uint32 twist)
{
    VECTOR forward_vector, right_vector, up;
    forward_vector.vx = forward->v[0];
    forward_vector.vy = forward->v[1];
    forward_vector.vz = forward->v[2];
    right_vector.vx = right->v[0];
    right_vector.vy = right->v[1];
    right_vector.vz = right->v[2];
    OuterProduct12(&forward_vector, &right_vector, &up);
    MATRIX basis;
    basis.m[0][0] = (sint16)right->v[0];
    basis.m[1][0] = (sint16)right->v[1];
    basis.m[2][0] = (sint16)right->v[2];
    basis.m[0][1] = (sint16)up.vx;
    basis.m[1][1] = (sint16)up.vy;
    basis.m[2][1] = (sint16)up.vz;
    basis.m[0][2] = (sint16)forward->v[0];
    basis.m[1][2] = (sint16)forward->v[1];
    basis.m[2][2] = (sint16)forward->v[2];
    if (twist)
    {
        SVECTOR angles;
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = (sint16)(uint16)(0 - twist);
        MATRIX rot;
        RotMatrixYXZ(&angles, &rot);
        rot.m[0][1] = (sint16)(0u - (uint16)rot.m[0][1]);
        rot.m[1][0] = (sint16)(0u - (uint16)rot.m[1][0]);
        rot.m[1][2] = (sint16)(0u - (uint16)rot.m[1][2]);
        rot.m[2][1] = (sint16)(0u - (uint16)rot.m[2][1]);
        ((uint8 *)&basis)[18] = 0;
        ((uint8 *)&basis)[19] = 0;
        ((uint8 *)&rot)[18] = 0;
        ((uint8 *)&rot)[19] = 0;
        MulMatrix0(&basis, &rot, &basis);
    }
    return frame_set_rotation_coefficients(frame, reference, basis.m);
}

static sint32 frame_set_orientation_normalized(FRAME *frame, const MATRIX *reference, const VEC3 *forward, uint32 twist)
{
    VEC3 right;
    right.v[0] = forward->v[2];
    right.v[1] = 0;
    right.v[2] = 0u - forward->v[0];
    if (!right.v[0] && !right.v[2])
        right.v[2] = 4096;
    GTEMath_VectorNormal(&right, &right);
    return frame_set_orientation_basis(frame, reference, forward, &right, twist);
}

static sint32 frame_set_orientation_up_normalized(FRAME *frame, const MATRIX *reference, const VEC3 *forward, const VECTOR *up, uint32 twist)
{
    VECTOR forward_vector, right_vector;
    forward_vector.vx = forward->v[0];
    forward_vector.vy = forward->v[1];
    forward_vector.vz = forward->v[2];
    OuterProduct12((VECTOR *)up, &forward_vector, &right_vector);
    VEC3 right;
    right.v[0] = right_vector.vx;
    right.v[1] = right_vector.vy;
    right.v[2] = right_vector.vz;
    if (!right.v[0] && !right.v[1] && !right.v[2])
        right.v[2] = 4096;
    GTEMath_VectorNormal(&right, &right);
    return frame_set_orientation_basis(frame, reference, forward, &right, twist);
}

static sint32 matrix_scaled_coefficient_clamp(sint32 val)
{
    if (val > 32767)
        return 32767;
    if (val < -32767)
        return -32767;
    return val;
}

static void frame_flip_matrix(MATRIX *matrix)
{
    sint16 yz = matrix->m[1][2];
    sint16 zy;
    uint32 y;
    matrix->m[0][1] = -matrix->m[0][1];
    matrix->m[1][2] = -yz;
    y = matrix->t[1];
    matrix->m[1][0] = -matrix->m[1][0];
    zy = matrix->m[2][1];
    matrix->t[1] = 0 - y;
    matrix->m[2][1] = -zy;
}

static void frame_compose(const MATRIX *left, const MATRIX *right, MATRIX *matrix_ret)
{
    FUNCTION_MARKER(0x800C733C, "SCUS_942.40");
    uint32 rotation[5];
    VEC3 hi, lo, mac[2], base_pos;
    VEC3 columns[3];
    VEC3 pos;
    for (uint32 idx = 0; idx < 4; ++idx)
    {
        uint32 component = 2 * idx;
        rotation[idx] = (uint16)left->m[component / 3][component % 3] | (uint32)(uint16)left->m[(component + 1) / 3][(component + 1) % 3] << 16;
    }
    rotation[4] = (uint16)left->m[2][2];
    for (uint32 idx = 0; idx < 5; ++idx)
    {
        xport_gte_write_control(idx, rotation[idx] << 2 & 0xFFFCFFFC);
    }
    uint32 x;
    uint32 y;
    uint32 z = (uint16)right->m[2][0] | (uint32)(uint16)right->m[2][1] << 16;
    xport_gte_write_data(0, ((uint16)right->m[0][0]) | ((uint16)right->m[0][2] | (uint32)(uint16)right->m[1][0] << 16) & 0xFFFF0000);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    x = (uint16)right->m[0][1];
    y = (uint16)right->m[1][1] | (uint32)(uint16)right->m[1][2] << 16;
    z = right->m[2][1];
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        columns[0].v[idx] = xport_gte_read_data(9 + idx);
    }
    xport_gte_write_data(0, x | y << 16);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    x = (uint16)right->m[0][2];
    y = (uint16)right->m[1][1] | (uint32)(uint16)right->m[1][2] << 16;
    z = (uint16)right->m[2][2];
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        columns[1].v[idx] = xport_gte_read_data(9 + idx);
    }
    xport_gte_write_data(0, x | y & 0xFFFF0000);
    xport_gte_write_data(1, z);
    xport_gte_execute(0x486012);
    matrix_ret->m[0][0] = (sint16)(columns[0].v[0] >> 2);
    matrix_ret->m[0][1] = (sint16)(columns[1].v[0] >> 2);
    matrix_ret->m[2][0] = (sint16)(columns[0].v[2] >> 2);
    matrix_ret->m[2][1] = (sint16)(columns[1].v[2] >> 2);
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        columns[2].v[idx] = xport_gte_read_data(9 + idx);
    }
    matrix_ret->m[2][2] = (sint16)(columns[2].v[2] >> 2);
    matrix_ret->m[0][2] = (sint16)(columns[2].v[0] >> 2);
    matrix_ret->m[1][0] = (sint16)(columns[0].v[1] >> 2);
    matrix_ret->m[1][1] = (sint16)(columns[1].v[1] >> 2);
    matrix_ret->m[1][2] = (sint16)(columns[2].v[1] >> 2);
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        pos.u[idx] = right->t[idx];
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        uint32 component = pos.u[idx];
        if ((sint32)component >= 0)
        {
            hi.u[idx] = component >> 15;
            lo.u[idx] = component & 0x7FFF;
        }
        else
        {
            uint32 magnitude = 0 - component;
            hi.u[idx] = 0 - (uint32)((sint32)magnitude >> 15);
            lo.u[idx] = 0 - (magnitude & 0x7FFF);
        }
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        xport_gte_write_data(9 + idx, hi.u[idx]);
    }
    xport_gte_execute(0x41E012);
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        mac[0].u[idx] = xport_gte_read_data(25 + idx);
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        xport_gte_write_data(9 + idx, lo.u[idx]);
    }
    xport_gte_execute(0x49E012);
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        mac[0].u[idx] <<= 3;
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        mac[1].u[idx] = xport_gte_read_data(25 + idx);
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        pos.u[idx] = mac[1].u[idx] + mac[0].u[idx];
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        base_pos.u[idx] = left->t[idx];
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        pos.u[idx] = (sint32)(pos.u[idx] + (base_pos.u[idx] << 2)) >> 2;
    }
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        matrix_ret->t[idx] = pos.u[idx];
    }
}

static sint32 frame_update_hierarchy_down(FRAME *target, uint32 flags)
{
    FRAME_NODE *node;
    FRAME *next, *child, *parent;
    uint32 combined;
    FUNCTION_MARKER(0x800C7628, "SCUS_942.40");
    if (!target)
        return 43;
    node = target->node;
    if (!node)
        return 43;
    next = node->next_sibling;
    child = node->first_child;
    combined = node->dirty;
    if (next)
        frame_update_hierarchy_down(next, flags);
    combined |= flags;
    parent = node->parent;
    if (combined && parent)
        frame_compose(&parent->world, &node->local, &target->world);
    else if (!parent && (combined || !child))
        target->world = node->local;
    if (child)
        frame_update_hierarchy_down(child, combined);
    node->dirty = 0;
    return 0;
}

sint32 frame_update_hierarchy(FRAME *target)
{
    FUNCTION_MARKER(0x800C777C, "SCUS_942.40");
    if (!target)
        return 0;
    for (;;)
    {
        FRAME_NODE *node = target->node;
        if (!node)
            return 43;
        FRAME *parent = node->parent;
        if (!parent)
            return frame_update_hierarchy_down(target, 0);
        target = parent;
    }
}

sint32 frame_link_parent(FRAME *frame, FRAME *parent)
{
    FRAME_NODE *node, *parent_node;
    FUNCTION_MARKER(0x800CBF10, "SCUS_942.40");
    node = frame->node;
    node->parent = parent;
    node = frame->node;
    node->next_sibling = parent->node->first_child;
    parent_node = parent->node;
    parent_node->first_child = frame;
    return 0;
}

static sint32 matrix_orthonormalize_yxz(const MATRIX *matrix, MATRIX *matrix_ret)
{
    VECTOR x, y, z;
    FUNCTION_MARKER(0x800DA330, "SCUS_942.40");
    x.vx = matrix->m[0][0];
    x.vy = matrix->m[1][0];
    x.vz = matrix->m[2][0];
    y.vx = matrix->m[0][1];
    y.vy = matrix->m[1][1];
    y.vz = matrix->m[2][1];
    z.vx = matrix->m[0][2];
    z.vy = matrix->m[1][2];
    z.vz = matrix->m[2][2];
    VEC3 n = {
        .v = {y.vx, y.vy, y.vz}
    };
    GTEMath_VectorNormal(&n, &n);
    y.vx = n.v[0];
    y.vy = n.v[1];
    y.vz = n.v[2];
    OuterProduct12(&x, &y, &z);
    n.v[0] = z.vx;
    n.v[1] = z.vy;
    n.v[2] = z.vz;
    GTEMath_VectorNormal(&n, &n);
    z.vx = n.v[0];
    z.vy = n.v[1];
    z.vz = n.v[2];
    OuterProduct12(&y, &z, &x);
    matrix_ret->m[0][0] = (sint16)x.vx;
    matrix_ret->m[1][0] = (sint16)x.vy;
    matrix_ret->m[2][0] = (sint16)x.vz;
    matrix_ret->m[0][1] = (sint16)y.vx;
    matrix_ret->m[1][1] = (sint16)y.vy;
    matrix_ret->m[2][1] = (sint16)y.vz;
    matrix_ret->m[0][2] = (sint16)z.vx;
    matrix_ret->m[1][2] = (sint16)z.vy;
    matrix_ret->m[2][2] = (sint16)z.vz;
    return 0;
}

static sint32 frame_update_ancestors(FRAME *frame)
{
    FRAME_NODE *node;
    FRAME *parent, *child;
    sint32 status;
    FUNCTION_MARKER(0x800DB41C, "SCUS_942.40");
    if (!frame)
        return 24;
    node = frame->node;
    if (!node)
        return 43;
    parent = node->parent;
    if (parent)
    {
        status = frame_update_ancestors(parent);
        if (status)
            return status;
        node = frame->node;
        if (node->dirty == 1)
            CompMatrixLV(&parent->world, &node->local, &frame->world);
    }
    else if (node->dirty == 1)
        frame->world = node->local;
    node = frame->node;
    node->dirty = 0;
    child = frame->node->first_child;
    while (child)
    {
        FRAME_NODE *child_node = child->node;
        if (!child_node)
            return 43;
        child_node->dirty = 1;
        child_node = child->node;
        child = child_node->next_sibling;
    }
    return 0;
}

sint32 frame_create(FRAME **frame_ret)
{
    FRAME *frame;
    FUNCTION_MARKER(0x800DB558, "SCUS_942.40");
    frame = memory_alloc(sizeof(*frame));
    *frame_ret = frame;
    if (!frame)
        return 3;
    frame->world = psx_identity_matrix;
    frame = *frame_ret;
    frame->node = NULL;
    hd_frame_reset(frame);
    return 0;
}

sint32 frame_create_with_node(FRAME **frame_ret, FRAME *parent)
{
    sint32 status;
    FUNCTION_MARKER(0x800DB5EC, "SCUS_942.40");
    status = frame_create(frame_ret);
    if (status)
        return status;
    return frame_create_node(*frame_ret, parent);
}

static sint32 frame_create_node(FRAME *frame, FRAME *parent)
{
    FRAME_NODE *node;
    FUNCTION_MARKER(0x800DB648, "SCUS_942.40");
    if (!frame)
        return 24;
    if (frame->node)
        return 1;
    node = memory_alloc(sizeof(*node));
    frame->node = node;
    if (!node)
        return 3;
    node->local = psx_identity_matrix;
    node = frame->node;
    node->parent = NULL;
    node = frame->node;
    node->next_sibling = NULL;
    node = frame->node;
    node->first_child = NULL;
    node = frame->node;
    /* authorized sf-frame-node-dirty-word-initialization repair */
    node->dirty = 0;
    node->driven = 0;
    node->revision = 0;
    frame_add_node(frame, parent);
    return 0;
}

sint32 frame_add_node(FRAME *frame, FRAME *parent)
{
    FRAME_NODE *node, *parent_node;
    sint32 status;
    MATRIX matrix;
    FUNCTION_MARKER(0x800DB730, "SCUS_942.40");
    if (!frame && !parent)
        return 24;
    if (parent && !parent->node)
    {
        status = frame_create_node(parent, NULL);
        if (status)
            return status;
    }
    if (!frame)
        return 0;
    node = frame->node;
    if (!node)
        return frame_create_node(frame, parent);
    if (node->parent)
        frame_remove_node(frame);
    node = frame->node;
    node->parent = parent;
    if (parent)
    {
        node = frame->node;
        node->next_sibling = parent->node->first_child;
        parent_node = parent->node;
        parent_node->first_child = frame;
    }
    if (frame->node->dirty)
        return 0;
    matrix = frame->world;
    frame_flip_matrix(&matrix);
    /* retain the reviewed private matrix padding initialization */
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    frame_set_matrix(frame, NULL, &matrix);
    return 0;
}

static sint32 frame_remove_node(FRAME *frame)
{
    FRAME_NODE *node, *parent_node, *child_node, *prev_node;
    FRAME *parent, *child, *prev;
    FUNCTION_MARKER(0x800DB8D4, "SCUS_942.40");
    if (!frame)
        return 0;
    node = frame->node;
    if (!node)
        return 43;
    parent = node->parent;
    if (!parent)
        return 0;
    parent_node = parent->node;
    if (!parent_node)
        return 43;
    child = parent_node->first_child;
    if (!child)
        return 43;
    if (child == frame)
    {
        parent_node->first_child = node->next_sibling;
    }
    else
    {
        for (;;)
        {
            prev = child;
            child_node = child->node;
            if (!child_node)
                return 43;
            child = child_node->next_sibling;
            if (!child || child == frame)
                break;
        }
        prev_node = prev->node;
        if (!prev_node || !prev_node->next_sibling)
            return 43;
        prev_node->next_sibling = frame->node->next_sibling;
    }
    node = frame->node;
    node->parent = NULL;
    node = frame->node;
    node->dirty = 1;
    return 0;
}

sint32 frame_update_node(FRAME *frame)
{
    FUNCTION_MARKER(0x800DB9C0, "SCUS_942.40");
    return frame_update_ancestors(frame);
}

static sint32 frame_get_rotation(const MATRIX *src, const MATRIX *dst, MATRIX *matrix_ret)
{
    FUNCTION_MARKER(0x800DB9E0, "SCUS_942.40");
    if (src == dst)
    {
        for (uint32 row = 0; row < 3; ++row)
        {
            for (uint32 col = 0; col < 3; ++col)
            {
                matrix_ret->m[row][col] = psx_identity_matrix.m[row][col];
            }
        }
    }
    else if (!dst)
    {
        for (uint32 row = 0; row < 3; ++row)
        {
            for (uint32 col = 0; col < 3; ++col)
            {
                matrix_ret->m[row][col] = src->m[row][col];
            }
        }
    }
    else if (!src)
    {
        /* SDK source parameters are mutable in ABI but only read */
        TransposeMatrix((MATRIX *)dst, matrix_ret);
        matrix_ret->t[0] = dst->t[0];
        matrix_ret->t[1] = dst->t[1];
        matrix_ret->t[2] = dst->t[2];
    }
    else
    {
        MATRIX transpose;
        TransposeMatrix((MATRIX *)dst, &transpose);
        transpose.t[0] = dst->t[0];
        transpose.t[1] = dst->t[1];
        transpose.t[2] = dst->t[2];
        ((uint8 *)&transpose)[18] = 0;
        ((uint8 *)&transpose)[19] = 0;
        MulMatrix0(&transpose, (MATRIX *)src, matrix_ret);
    }
    uint16 xy = matrix_ret->m[0][1];
    uint16 yz = matrix_ret->m[1][2];
    matrix_ret->t[0] = 0;
    matrix_ret->t[1] = 0;
    matrix_ret->t[2] = 0;
    matrix_ret->m[0][1] = (sint16)(0u - xy);
    matrix_ret->m[1][2] = (sint16)(0u - yz);
    uint32 y = matrix_ret->t[1];
    matrix_ret->m[1][0] = (sint16)(0u - ((uint16)matrix_ret->m[1][0]));
    uint16 zy = matrix_ret->m[2][1];
    matrix_ret->t[1] = 0 - y;
    matrix_ret->m[2][1] = (sint16)(0u - zy);
    return 0;
}

sint32 frame_get_matrix(const MATRIX *src, const MATRIX *dst, MATRIX *matrix_ret)
{
    FUNCTION_MARKER(0x800DBBD4, "SCUS_942.40");
    if (!matrix_ret)
        abort();
    if (src == dst)
        *matrix_ret = psx_identity_matrix;
    else if (!dst)
        *matrix_ret = *src;
    else if (!src)
        EGSMath_MatrixInvert(dst, matrix_ret);
    else
    {
        MATRIX inverse;
        EGSMath_MatrixInvert(dst, &inverse);
        ((uint8 *)&inverse)[18] = 0;
        ((uint8 *)&inverse)[19] = 0;
        CompMatrixLV(&inverse, (MATRIX *)src, matrix_ret);
    }
    frame_flip_matrix(matrix_ret);
    return 0;
}

static sint32 frame_rotate_yxz(FRAME *frame, const MATRIX *reference, const VEC3 *angles)
{
    MATRIX relative, rot;
    FUNCTION_MARKER(0x800DBD18, "SCUS_942.40");
    sint32 status = frame_get_rotation(frame ? &frame->world : NULL, reference, &relative);
    inverse_orientation_matrix(angles->v[0], angles->v[1], angles->v[2], &rot);
    ((uint8 *)&rot)[18] = 0;
    ((uint8 *)&rot)[19] = 0;
    ((uint8 *)&relative)[18] = 0;
    ((uint8 *)&relative)[19] = 0;
    MulMatrix0(&rot, &relative, &relative);
    if (!status)
        status = frame_set_rotation_coefficients(frame, reference, relative.m);
    frame_orthonormalize(frame);
    return status;
}

static sint32 frame_revolve_yxz(FRAME *frame, const MATRIX *reference, const VEC3 *angles)
{
    MATRIX relative, rot;
    FUNCTION_MARKER(0x800DBDF8, "SCUS_942.40");
    sint32 status = frame_get_matrix(frame ? &frame->world : NULL, reference, &relative);
    inverse_orientation_matrix(angles->v[0], angles->v[1], angles->v[2], &rot);
    ((uint8 *)&rot)[18] = 0;
    ((uint8 *)&rot)[19] = 0;
    ((uint8 *)&relative)[18] = 0;
    ((uint8 *)&relative)[19] = 0;
    /* retain authorized sf-relative-angle-private-translation repair */
    rot.t[0] = 0;
    rot.t[1] = 0;
    rot.t[2] = 0;
    CompMatrixLV(&rot, &relative, &relative);
    if (!status)
        status = frame_set_matrix(frame, reference, &relative);
    frame_orthonormalize(frame);
    return status;
}

sint32 frame_rotate_local_yxz(FRAME *frame, const VEC3 *angles)
{
    FUNCTION_MARKER(0x800DBED8, "SCUS_942.40");
    return frame_rotate_yxz(frame, frame ? &frame->world : NULL, angles);
}

static sint32 frame_rotate_parent_yxz(FRAME *frame, const VEC3 *angles)
{
    FUNCTION_MARKER(0x800DBEFC, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    return frame_rotate_yxz(frame, parent ? &parent->world : NULL, angles);
}

static sint32 frame_revolve_parent_yxz(FRAME *frame, const VEC3 *angles)
{
    FUNCTION_MARKER(0x800DBF38, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    return frame_revolve_yxz(frame, parent ? &parent->world : NULL, angles);
}

static sint32 frame_set_rotation_local_yxz(FRAME *frame, const VEC3 *angles)
{
    FUNCTION_MARKER(0x800DBF74, "SCUS_942.40");
    return frame_set_rotation_yxz(frame, frame ? &frame->world : NULL, angles);
}

sint32 frame_set_rotation_parent_yxz(FRAME *frame, const VEC3 *angles)
{
    FUNCTION_MARKER(0x800DBF98, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    return frame_set_rotation_yxz(frame, parent ? &parent->world : NULL, angles);
}

sint32 frame_set_rotation_yxz(FRAME *frame, const MATRIX *reference, const VEC3 *angles)
{
    SVECTOR euler;
    MATRIX matrix;
    FUNCTION_MARKER(0x800DBFD4, "SCUS_942.40");
    euler.vx = (sint16)(uint16)(0u - angles->v[0]);
    euler.vy = (sint16)(uint16)angles->v[1];
    euler.vz = (sint16)(uint16)(0u - angles->v[2]);
    RotMatrixYXZ(&euler, &matrix);
    matrix.m[0][1] = (sint16)(0u - (uint16)matrix.m[0][1]);
    matrix.m[1][0] = (sint16)(0u - (uint16)matrix.m[1][0]);
    matrix.m[1][2] = (sint16)(0u - (uint16)matrix.m[1][2]);
    matrix.m[2][1] = (sint16)(0u - (uint16)matrix.m[2][1]);
    return frame_set_rotation_coefficients(frame, reference, matrix.m);
}

static sint32 frame_set_rotation_matrix_parent(FRAME *frame, MATRIX *matrix)
{
    FUNCTION_MARKER(0x800DC07C, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    return frame_set_rotation_matrix(frame, parent ? &parent->world : NULL, matrix);
}

sint32 frame_set_rotation_matrix(FRAME *frame, const MATRIX *reference, MATRIX *matrix)
{
    FRAME_NODE *node;
    FRAME *parent;
    MATRIX product, transpose;
    FUNCTION_MARKER(0x800DC0B8, "SCUS_942.40");
    if (!frame)
        return 24;
    frame_flip_matrix(matrix);
    node = frame->node;
    if (node)
    {
        parent = node->parent;
        if (reference == (parent ? &parent->world : NULL))
        {
            node->local.m[0][0] = matrix->m[0][0];
            for (uint32 idx = 1; idx < 9; ++idx)
            {
                node = frame->node;
                node->local.m[idx / 3][idx % 3] = matrix->m[idx / 3][idx % 3];
            }
        }
        else if (!parent)
            MulMatrix0((MATRIX *)reference, matrix, &node->local);
        else
        {
            if (reference)
            {
                MulMatrix0((MATRIX *)reference, matrix, &product);
                parent = frame->node->parent;
            }
            TransposeMatrix(&parent->world, &transpose);
            transpose.t[0] = frame->node->parent->world.t[0];
            transpose.t[1] = frame->node->parent->world.t[1];
            transpose.t[2] = frame->node->parent->world.t[2];
            ((uint8 *)&transpose)[18] = 0;
            ((uint8 *)&transpose)[19] = 0;
            node = frame->node;
            MulMatrix0(&transpose, reference ? &product : matrix, &node->local);
        }
        frame->node->dirty = 1;
        frame->node->driven = 1;
        frame->node->revision += 1;
    }
    else if (reference)
        MulMatrix0((MATRIX *)reference, matrix, &frame->world);
    else
    {
        for (uint32 idx = 0; idx < 9; ++idx)
        {
            frame->world.m[idx / 3][idx % 3] = matrix->m[idx / 3][idx % 3];
        }
    }
    frame_flip_matrix(matrix);
    return 0;
}

sint32 frame_set_rotation_coefficients(FRAME *frame, const MATRIX *reference, const sint16 rot[3][3])
{
    if (!frame)
        return 24;
    MATRIX matrix = {0};
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 col = 0; col < 3; ++col)
        {
            matrix.m[row][col] = rot[row][col];
        }
    }
    return frame_set_rotation_matrix(frame, reference, &matrix);
}

static sint32 frame_set_matrix_parent(FRAME *frame, MATRIX *matrix)
{
    FUNCTION_MARKER(0x800DC3D0, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    return frame_set_matrix(frame, parent ? &parent->world : NULL, matrix);
}

sint32 frame_set_matrix(FRAME *frame, const MATRIX *reference, MATRIX *matrix)
{
    FRAME_NODE *node;
    FRAME *parent;
    MATRIX inverse, composed;
    FUNCTION_MARKER(0x800DC40C, "SCUS_942.40");
    if (!frame)
        return 24;
    frame_flip_matrix(matrix);
    node = frame->node;
    if (node)
    {
        parent = node->parent;
        if (reference == (parent ? &parent->world : NULL))
            node->local = *matrix;
        else if (reference && !parent)
            CompMatrixLV((MATRIX *)reference, matrix, &node->local);
        else if (!reference && parent)
        {
            EGSMath_MatrixInvert(&parent->world, &inverse);
            ((uint8 *)&inverse)[18] = 0;
            ((uint8 *)&inverse)[19] = 0;
            CompMatrixLV(&inverse, matrix, &frame->node->local);
        }
        else
        {
            CompMatrixLV((MATRIX *)reference, matrix, &composed);
            EGSMath_MatrixInvert(&frame->node->parent->world, &inverse);
            ((uint8 *)&inverse)[18] = 0;
            ((uint8 *)&inverse)[19] = 0;
            CompMatrixLV(&inverse, &composed, &frame->node->local);
        }
        frame->node->dirty = 1;
        frame->node->driven = 1;
        frame->node->revision += 1;
    }
    else if (!reference)
        frame->world = *matrix;
    else
        CompMatrixLV((MATRIX *)reference, matrix, &frame->world);
    frame_flip_matrix(matrix);
    return 0;
}

static sint32 frame_orthonormalize_yxz(FRAME *frame)
{
    FUNCTION_MARKER(0x800DC610, "SCUS_942.40");
    if (!frame)
        return 24;
    FRAME_NODE *node = frame->node;
    if (node)
    {
        matrix_orthonormalize_yxz(&node->local, &node->local);
        frame->node->dirty = 1;
    }
    else
        matrix_orthonormalize_yxz(&frame->world, &frame->world);
    return 0;
}

static sint32 frame_orthonormalize(FRAME *frame)
{
    FUNCTION_MARKER(0x800DC678, "SCUS_942.40");
    if (!frame)
        return 24;
    FRAME_NODE *node = frame->node;
    if (node)
    {
        MatrixNormal(&node->local, &node->local);
        frame->node->dirty = 1;
    }
    else
        MatrixNormal(&frame->world, &frame->world);
    return 0;
}

static sint32 frame_set_identity_rotation(FRAME *frame, const MATRIX *reference)
{
    FUNCTION_MARKER(0x800DC6E0, "SCUS_942.40");
    MATRIX matrix = psx_identity_matrix;
    return frame_set_rotation_matrix(frame, reference, &matrix);
}

static sint32 frame_set_identity_matrix(FRAME *frame, const MATRIX *reference)
{
    FUNCTION_MARKER(0x800DC708, "SCUS_942.40");
    MATRIX matrix = psx_identity_matrix;
    return frame_set_matrix(frame, reference, &matrix);
}

sint32 frame_get_orientation(const MATRIX *src, const MATRIX *dst, VEC3 *dir_ret)
{
    FUNCTION_MARKER(0x800DC730, "SCUS_942.40");
    MATRIX matrix;
    sint32 status = frame_get_rotation(src, dst, &matrix);
    dir_ret->v[0] = matrix.m[0][2];
    dir_ret->v[1] = matrix.m[1][2];
    dir_ret->v[2] = matrix.m[2][2];
    return status;
}

sint32 frame_get_position(const MATRIX *src, const MATRIX *dst, VEC3 *pos_ret)
{
    FUNCTION_MARKER(0x800DC780, "SCUS_942.40");
    if (!pos_ret)
        abort();
    if (src == dst)
    {
        pos_ret->v[0] = 0;
        pos_ret->v[1] = 0;
        pos_ret->v[2] = 0;
    }
    else if (!dst)
    {
        pos_ret->v[0] = src->t[0];
        pos_ret->v[1] = src->t[1];
        pos_ret->v[2] = src->t[2];
    }
    else if (!src)
    {
        MATRIX inverse;
        EGSMath_MatrixInvert(dst, &inverse);
        pos_ret->v[0] = inverse.t[0];
        pos_ret->v[1] = inverse.t[1];
        pos_ret->v[2] = inverse.t[2];
    }
    else
    {
        MATRIX inverse;
        VECTOR v, t;
        pos_ret->v[0] = src->t[0];
        pos_ret->v[1] = src->t[1];
        pos_ret->v[2] = src->t[2];
        EGSMath_MatrixInvert(dst, &inverse);
        ((uint8 *)&inverse)[18] = 0;
        ((uint8 *)&inverse)[19] = 0;
        v.vx = pos_ret->v[0];
        v.vy = pos_ret->v[1];
        v.vz = pos_ret->v[2];
        ApplyMatrixLV(&inverse, &v, &t);
        pos_ret->v[0] = t.vx;
        pos_ret->v[1] = t.vy;
        pos_ret->v[2] = t.vz;
        pos_ret->v[0] = (uint32)pos_ret->v[0] + (uint32)inverse.t[0];
        pos_ret->v[1] = (uint32)pos_ret->v[1] + (uint32)inverse.t[1];
        pos_ret->v[2] = (uint32)pos_ret->v[2] + (uint32)inverse.t[2];
    }
    pos_ret->v[1] = 0u - pos_ret->v[1];
    return 0;
}

sint32 frame_set_position(FRAME *frame, const MATRIX *reference, const VEC3 *pos)
{
    FRAME_NODE *node;
    FRAME *parent;
    sint32 status;
    VEC3 t;
    uint32 y;
    FUNCTION_MARKER(0x800DC8AC, "SCUS_942.40");
    node = frame->node;
    parent = node ? node->parent : NULL;
    status = frame_transform_point(pos, reference, parent ? &parent->world : NULL, &t);
    y = 0u - t.v[1];
    if (node)
    {
        frame->node->local.t[0] = t.v[0];
        frame->node->local.t[1] = y;
        frame->node->local.t[2] = t.v[2];
        frame->node->dirty = 1;
        frame->node->driven = 1;
        frame->node->revision += 1;
    }
    else
    {
        frame->world.t[0] = t.v[0];
        frame->world.t[1] = y;
        frame->world.t[2] = t.v[2];
    }
    return status;
}

static sint32 frame_set_position_local(FRAME *frame, const VEC3 *pos)
{
    FUNCTION_MARKER(0x800DC978, "SCUS_942.40");
    return frame_set_position(frame, frame ? &frame->world : NULL, pos);
}

static sint32 frame_set_position_parent(FRAME *frame, const VEC3 *pos)
{
    FUNCTION_MARKER(0x800DC99C, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    return frame_set_position(frame, parent ? &parent->world : NULL, pos);
}

static sint32 frame_move(FRAME *frame, const MATRIX *reference, const VEC3 *delta)
{
    VEC3 pos, next_pos;
    FUNCTION_MARKER(0x800DC9D8, "SCUS_942.40");
    sint32 status = frame_get_position(frame ? &frame->world : NULL, reference, &pos);
    next_pos.v[0] = (uint32)pos.v[0] + (uint32)delta->v[0];
    next_pos.v[1] = (uint32)pos.v[1] + (uint32)delta->v[1];
    next_pos.v[2] = (uint32)pos.v[2] + (uint32)delta->v[2];
    if (!status)
        status = frame_set_position(frame, reference, &next_pos);
    return status;
}

static sint32 frame_move_local(FRAME *frame, const VEC3 *delta)
{
    FUNCTION_MARKER(0x800DCA6C, "SCUS_942.40");
    return frame_move(frame, frame ? &frame->world : NULL, delta);
}

static sint32 frame_move_parent(FRAME *frame, const VEC3 *delta)
{
    FUNCTION_MARKER(0x800DCA90, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    return frame_move(frame, parent ? &parent->world : NULL, delta);
}

static sint32 frame_get_local_x(const MATRIX *src, const MATRIX *dst, VEC3 *x_ret)
{
    FUNCTION_MARKER(0x800DCACC, "SCUS_942.40");
    MATRIX matrix;
    frame_get_rotation(src, dst, &matrix);
    x_ret->v[0] = matrix.m[0][0];
    x_ret->v[1] = matrix.m[1][0];
    x_ret->v[2] = matrix.m[2][0];
    return 0;
}

sint32 frame_get_local_y(const MATRIX *src, const MATRIX *dst, VEC3 *y_ret)
{
    FUNCTION_MARKER(0x800DCB1C, "SCUS_942.40");
    MATRIX matrix;
    frame_get_rotation(src, dst, &matrix);
    y_ret->v[0] = matrix.m[0][1];
    y_ret->v[1] = matrix.m[1][1];
    y_ret->v[2] = matrix.m[2][1];
    return 0;
}

sint32 frame_get_local_z(const MATRIX *src, const MATRIX *dst, VEC3 *z_ret)
{
    FUNCTION_MARKER(0x800DCB6C, "SCUS_942.40");
    MATRIX matrix;
    frame_get_rotation(src, dst, &matrix);
    z_ret->v[0] = matrix.m[0][2];
    z_ret->v[1] = matrix.m[1][2];
    z_ret->v[2] = matrix.m[2][2];
    return 0;
}

static sint32 frame_get_local_axes(const MATRIX *src, const MATRIX *dst, VEC3 *x, VEC3 *y, VEC3 *z)
{
    FUNCTION_MARKER(0x800DCBBC, "SCUS_942.40");
    MATRIX matrix;
    frame_get_rotation(src, dst, &matrix);
    x->v[0] = matrix.m[0][0];
    x->v[1] = matrix.m[1][0];
    x->v[2] = matrix.m[2][0];
    y->v[0] = matrix.m[0][1];
    y->v[1] = matrix.m[1][1];
    y->v[2] = matrix.m[2][1];
    z->v[0] = matrix.m[0][2];
    z->v[1] = matrix.m[1][2];
    z->v[2] = matrix.m[2][2];
    return 0;
}

static sint32 frame_set_local_x(FRAME *frame, const MATRIX *reference, const VEC3 *axis)
{
    FUNCTION_MARKER(0x800DCC6C, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    VEC3 dir;
    sint32 status = frame_transform_vector(axis, reference, parent ? &parent->world : NULL, &dir);
    dir.v[1] = 0u - dir.v[1];
    if (node)
    {
        frame->node->local.m[0][0] = (sint16)dir.v[0];
        frame->node->local.m[1][0] = (sint16)dir.v[1];
        frame->node->local.m[2][0] = (sint16)dir.v[2];
        frame->node->dirty = 1;
        frame->node->driven = 1;
        frame->node->revision += 1;
    }
    else
    {
        frame->world.m[0][0] = (sint16)dir.v[0];
        frame->world.m[1][0] = (sint16)dir.v[1];
        frame->world.m[2][0] = (sint16)dir.v[2];
    }
    return status;
}

static sint32 frame_set_local_y(FRAME *frame, const MATRIX *reference, const VEC3 *axis)
{
    FUNCTION_MARKER(0x800DCD38, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    VEC3 dir;
    sint32 status = frame_transform_vector(axis, reference, parent ? &parent->world : NULL, &dir);
    dir.v[0] = 0u - dir.v[0];
    dir.v[2] = 0u - dir.v[2];
    if (node)
    {
        frame->node->local.m[0][1] = (sint16)dir.v[0];
        frame->node->local.m[1][1] = (sint16)dir.v[1];
        frame->node->local.m[2][1] = (sint16)dir.v[2];
        frame->node->dirty = 1;
        frame->node->driven = 1;
        frame->node->revision += 1;
    }
    else
    {
        frame->world.m[0][1] = (sint16)dir.v[0];
        frame->world.m[1][1] = (sint16)dir.v[1];
        frame->world.m[2][1] = (sint16)dir.v[2];
    }
    return status;
}

static sint32 frame_set_local_z(FRAME *frame, const MATRIX *reference, const VEC3 *axis)
{
    FUNCTION_MARKER(0x800DCE10, "SCUS_942.40");
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    VEC3 dir;
    sint32 status = frame_transform_vector(axis, reference, parent ? &parent->world : NULL, &dir);
    dir.v[1] = 0u - dir.v[1];
    if (node)
    {
        frame->node->local.m[0][2] = (sint16)dir.v[0];
        frame->node->local.m[1][2] = (sint16)dir.v[1];
        frame->node->local.m[2][2] = (sint16)dir.v[2];
        frame->node->dirty = 1;
        frame->node->driven = 1;
        frame->node->revision += 1;
    }
    else
    {
        frame->world.m[0][2] = (sint16)dir.v[0];
        frame->world.m[1][2] = (sint16)dir.v[1];
        frame->world.m[2][2] = (sint16)dir.v[2];
    }
    return status;
}

static sint32 frame_set_local_axes(FRAME *frame, const MATRIX *reference, const VEC3 *x, const VEC3 *y, const VEC3 *z)
{
    FUNCTION_MARKER(0x800DCEDC, "SCUS_942.40");
    sint16 rotation[3][3];
    rotation[0][0] = (sint16)x->v[0];
    rotation[1][0] = (sint16)x->v[1];
    rotation[2][0] = (sint16)x->v[2];
    rotation[0][1] = (sint16)y->v[0];
    rotation[1][1] = (sint16)y->v[1];
    rotation[2][1] = (sint16)y->v[2];
    rotation[0][2] = (sint16)z->v[0];
    rotation[1][2] = (sint16)z->v[1];
    rotation[2][2] = (sint16)z->v[2];
    return frame_set_rotation_coefficients(frame, reference, rotation);
}

sint32 frame_look_at(FRAME *frame, const MATRIX *target, uint32 twist)
{
    FUNCTION_MARKER(0x800DCF64, "SCUS_942.40");
    VEC3 pos, target_pos, dir;
    frame_get_position(frame ? &frame->world : NULL, NULL, &pos);
    frame_get_position(target, NULL, &target_pos);
    dir.v[0] = (uint32)target_pos.v[0] - (uint32)pos.v[0];
    dir.v[1] = (uint32)target_pos.v[1] - (uint32)pos.v[1];
    dir.v[2] = (uint32)target_pos.v[2] - (uint32)pos.v[2];
    return frame_set_orientation(frame, NULL, &dir, twist);
}

static sint32 frame_look_at_with_up(FRAME *frame, const MATRIX *target, const VECTOR *up, uint32 twist)
{
    FUNCTION_MARKER(0x800DD018, "SCUS_942.40");
    VEC3 pos, target_pos, dir;
    frame_get_position(frame ? &frame->world : NULL, NULL, &pos);
    frame_get_position(target, NULL, &target_pos);
    dir.v[0] = (uint32)target_pos.v[0] - (uint32)pos.v[0];
    dir.v[1] = (uint32)target_pos.v[1] - (uint32)pos.v[1];
    dir.v[2] = (uint32)target_pos.v[2] - (uint32)pos.v[2];
    return frame_set_orientation_with_up(frame, NULL, &dir, up, twist);
}

sint32 frame_set_orientation(FRAME *frame, const MATRIX *reference, const VEC3 *dir, uint32 twist)
{
    FUNCTION_MARKER(0x800DD0DC, "SCUS_942.40");
    if (!frame || !dir || !dir->v[0] && !dir->v[1] && !dir->v[2])
        return 1;
    VEC3 forward;
    forward.v[0] = dir->v[0];
    forward.v[1] = dir->v[1];
    forward.v[2] = dir->v[2];
    GTEMath_VectorNormal(&forward, &forward);
    return frame_set_orientation_normalized(frame, reference, &forward, twist);
}

static sint32 frame_set_orientation_with_up(FRAME *frame, const MATRIX *reference, const VEC3 *dir, const VECTOR *up, uint32 twist)
{
    FUNCTION_MARKER(0x800DD290, "SCUS_942.40");
    if (!frame || !dir || !dir->v[0] && !dir->v[1] && !dir->v[2])
        return 1;
    VEC3 forward;
    forward.v[0] = dir->v[0];
    forward.v[1] = dir->v[1];
    forward.v[2] = dir->v[2];
    GTEMath_VectorNormal(&forward, &forward);
    return frame_set_orientation_up_normalized(frame, reference, &forward, up, twist);
}

sint32 frame_look_at_point(FRAME *frame, const MATRIX *reference, const VEC3 *point, uint32 twist)
{
    FUNCTION_MARKER(0x800DD464, "SCUS_942.40");
    VEC3 pos, dir;
    sint32 status = frame_get_position(frame ? &frame->world : NULL, reference, &pos);
    dir.v[0] = (uint32)point->v[0] - (uint32)pos.v[0];
    dir.v[1] = (uint32)point->v[1] - (uint32)pos.v[1];
    dir.v[2] = (uint32)point->v[2] - (uint32)pos.v[2];
    if (status)
        return status;
    return frame_set_orientation(frame, reference, &dir, twist);
}

static sint32 frame_look_at_point_with_up(FRAME *frame, const MATRIX *reference, const VEC3 *point, const VECTOR *up, uint32 twist)
{
    FUNCTION_MARKER(0x800DD508, "SCUS_942.40");
    VEC3 pos, dir;
    sint32 status = frame_get_position(frame ? &frame->world : NULL, reference, &pos);
    dir.v[0] = (uint32)point->v[0] - (uint32)pos.v[0];
    dir.v[1] = (uint32)point->v[1] - (uint32)pos.v[1];
    dir.v[2] = (uint32)point->v[2] - (uint32)pos.v[2];
    if (status)
        return status;
    return frame_set_orientation_with_up(frame, reference, &dir, up, twist);
}

static sint32 frame_scale(MATRIX *matrix, const VEC3 *scale)
{
    FUNCTION_MARKER(0x800DD5BC, "SCUS_942.40");
    sint32 coefficient = matrix->m[0][0];
    for (uint32 idx = 0; idx < 9; ++idx)
    {
        uint32 row = idx % 3, col = idx / 3;
        sint32 product = EGSMathFIXMul(coefficient, scale->v[col]);
        sint16 scaled = (sint16)matrix_scaled_coefficient_clamp(product);
        if (idx < 8)
        {
            sint32 next = matrix->m[(idx + 1) % 3][(idx + 1) / 3];
            matrix->m[row][col] = scaled;
            coefficient = next;
        }
        else
            matrix->m[row][col] = scaled;
    }
    return 0;
}

sint32 frame_transform_point(const VEC3 *pos, const MATRIX *src, const MATRIX *dst, VEC3 *pos_ret)
{
    MATRIX matrix;
    VECTOR v, t;
    sint32 status;
    FUNCTION_MARKER(0x800DD8C0, "SCUS_942.40");
    status = frame_get_matrix(src, dst, &matrix);
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    v.vx = pos->v[0];
    v.vy = pos->v[1];
    v.vz = pos->v[2];
    ApplyMatrixLV(&matrix, &v, &t);
    pos_ret->v[0] = t.vx;
    pos_ret->v[1] = t.vy;
    pos_ret->v[2] = t.vz;
    pos_ret->v[0] = (uint32)pos_ret->v[0] + (uint32)matrix.t[0];
    pos_ret->v[1] = (uint32)pos_ret->v[1] + (uint32)matrix.t[1];
    pos_ret->v[2] = ((uint32)pos_ret->v[2]) + (uint32)matrix.t[2];
    return status;
}

sint32 frame_transform_vector(const VEC3 *vector, const MATRIX *src, const MATRIX *dst, VEC3 *vector_ret)
{
    MATRIX matrix;
    VECTOR v, t;
    sint32 status;
    FUNCTION_MARKER(0x800DD950, "SCUS_942.40");
    status = frame_get_rotation(src, dst, &matrix);
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    v.vx = vector->v[0];
    v.vy = vector->v[1];
    v.vz = vector->v[2];
    ApplyMatrixLV(&matrix, &v, &t);
    vector_ret->v[0] = t.vx;
    vector_ret->v[1] = t.vy;
    vector_ret->v[2] = t.vz;
    return status;
}

static sint32 frame_transform_line(const VECTOR line[2], const MATRIX *src, const MATRIX *dst, VECTOR line_ret[2])
{
    /* original occurrences
     * SCUS_942.40:0x800DD9A8
     * SCUS_942.40:0x800DDA48
     * SCUS_942.40:0x800DDAE8
     */
    MATRIX matrix;
    VECTOR t;
    sint32 status = frame_get_matrix(src, dst, &matrix);
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    ApplyMatrixLV(&matrix, (VECTOR *)&line[0], &t);
    line_ret[0].vx = t.vx;
    line_ret[0].vy = t.vy;
    line_ret[0].vz = t.vz;
    line_ret[0].vx = (uint32)line_ret[0].vx + (uint32)matrix.t[0];
    line_ret[0].vy = (uint32)line_ret[0].vy + (uint32)matrix.t[1];
    line_ret[0].vz = (uint32)line_ret[0].vz + (uint32)matrix.t[2];
    ApplyMatrixLV(&matrix, (VECTOR *)&line[1], &t);
    line_ret[1].vx = t.vx;
    line_ret[1].vy = t.vy;
    line_ret[1].vz = t.vz;
    return status;
}

void frame_publish_local_pose(FRAME *frame, const MATRIX *matrix)
{
    FRAME_NODE *node = frame->node;
    node->driven = 0;
    if (&node->local != matrix)
        memcpy(&node->local, matrix, sizeof(*matrix));
    frame->node->dirty = frame->node->dirty & 0xFFFFFF00 | 1;
}

sint32 frame_export_local(FRAME *frame, MATRIX *matrix_ret)
{
    FUNCTION_MARKER(0x8007EC58, "SCUS_942.40");
    *matrix_ret = frame->node->local;
    matrix_ret->m[0][1] = (sint16)(uint16)(0u - (uint16)matrix_ret->m[0][1]);
    matrix_ret->m[1][0] = (sint16)(uint16)(0u - (uint16)matrix_ret->m[1][0]);
    matrix_ret->m[1][2] = (sint16)(uint16)(0u - (uint16)matrix_ret->m[1][2]);
    matrix_ret->m[2][1] = (sint16)(uint16)(0u - (uint16)matrix_ret->m[2][1]);
    matrix_ret->t[1] = 0u - matrix_ret->t[1];
    return matrix_ret->t[1];
}

static sint32 parent_position(FRAME *frame, const VEC3 *pos)
{
    FRAME_NODE *node = frame->node;
    FRAME *parent = node ? node->parent : NULL;
    return frame_set_position(frame, parent ? &parent->world : NULL, pos);
}

uint32 frame_merge_local(FRAME *frame, const MATRIX *reference, MATRIX *merged)
{
    MATRIX local;
    VEC3 reference_pos, merged_pos;
    uint32 idx, same_rot;
    VEC3 pos;
    FUNCTION_MARKER(0x8007ED18, "SCUS_942.40");
    local = frame->node->local;
    local.m[0][1] = (sint16)(uint16)(0u - (uint16)local.m[0][1]);
    local.m[1][0] = (sint16)(uint16)(0u - (uint16)local.m[1][0]);
    local.m[1][2] = (sint16)(uint16)(0u - (uint16)local.m[1][2]);
    local.m[2][1] = (sint16)(uint16)(0u - (uint16)local.m[2][1]);
    local.t[1] = 0u - local.t[1];
    same_rot = 1;
    for (idx = 0; idx < 9; ++idx)
    {
        if (local.m[idx / 3][idx % 3] != reference->m[idx / 3][idx % 3])
        {
            same_rot = 0;
            break;
        }
    }
    if (same_rot)
        frame_set_rotation_matrix_parent(frame, merged);
    else
    {
        for (idx = 0; idx < 9; ++idx)
        {
            merged->m[idx / 3][idx % 3] = local.m[idx / 3][idx % 3];
        }
    }
    pos.u[0] = local.t[0];
    pos.u[1] = local.t[1];
    pos.u[2] = local.t[2];
    for (idx = 0; idx < 3; ++idx)
    {
        reference_pos.u[idx] = reference->t[idx];
    }
    for (idx = 0; idx < 3; ++idx)
    {
        merged_pos.u[idx] = merged->t[idx];
    }
    if (pos.u[0] == reference_pos.u[0])
        pos.u[0] = merged_pos.u[0];
    else if (pos.u[1] != reference_pos.u[1] && pos.u[2] != reference_pos.u[2])
        goto write_translation;
    if (pos.u[1] == reference_pos.u[1])
        pos.u[1] = merged_pos.u[1];
    if (pos.u[2] == reference_pos.u[2])
        pos.u[2] = merged_pos.u[2];
    parent_position(frame, &pos);
write_translation:
    merged->t[0] = pos.u[0];
    merged->t[1] = pos.u[1];
    merged->t[2] = pos.u[2];
    return pos.u[2];
}
