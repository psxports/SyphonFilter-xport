#include "game.h"
#include "geometry.h"

static sint32 EGSGeometry_ReverseTransformRay(const VECTOR line[2], const MATRIX *matrix, VECTOR line_ret[2]);

static sint32 EGSGeometry_ReverseTransformLine(const VECTOR ray[2], const MATRIX *matrix, VECTOR ray_ret[2]);

static sint32 EGSGeometry_TransformLine(const VECTOR line[2], const MATRIX *matrix, VECTOR line_ret[2]);

static sint32 EGSGeometry_ReverseTransformSegment(const VECTOR seg[2], const MATRIX *matrix, VECTOR seg_ret[2]);

static sint32 EGSGeometry_TransformSegment(const VECTOR seg[2], const MATRIX *matrix, VECTOR seg_ret[2]);

static sint32 EGSGeometry_ReverseTransformPoint(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret);

typedef struct
{
    VEC3 min;
    VEC3 max;
} SEGMENT_BOUNDS;

static const VEC4 vector_plane_reference = {
    .u = {0, 4096, 0, 0}
};

static void EGSGeometry_SweepBounds(const VEC3 *start, const VEC3 *end, VEC4 bounds[2]);
static sint32 EGSGeometry_IsIntersectUnrotBox2UnrotBox(const VEC4 box0[2], const VEC4 box1[2], sint32 margin, uint8 *overlap_ret);
static sint32 EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(const VEC4 box0[2], const VEC4 box1[2], sint32 margin, uint8 *overlap_ret);
static sint32 EGSGeometry_IsIntersectPoint2UnrotBox(const VEC3 *point, const VEC4 bounds[2], sint32 margin, uint8 *inside_ret);
static void EGSGeometry_RequireBounds(const VEC4 *vertices, sint32 count, VEC4 bounds[2], uint32 entry);
static sint32 EGSGeometry_IsIntersectBoundingBox2BoundingBox(const VEC4 *points0, sint32 count0, const VEC4 *points1, sint32 count1, sint32 margin, uint8 *overlap_ret);
static sint32 EGSGeometry_IsIntersectXZBoundingBox2BoundingBox(const VEC4 *points0, sint32 count0, const VEC4 *points1, sint32 count1, sint32 margin, uint8 *overlap_ret);
static sint32 EGSGeometry_IsIntersectPoint2BoundingBox(const VEC3 *point, const VEC4 *vertices, sint32 count, sint32 margin, uint8 *inside_ret);
static sint32 EGSGeometry_IsIntersectXZPoint2BoundingBox(const VEC3 *point, const VEC4 *vertices, sint32 count, sint32 margin, uint8 *inside_ret);
static sint32 EGSGeometry_Divide(uint32 product, sint32 divisor, uint32 zero_site, uint32 overflow_site);
static sint32 EGSGeometry_ScalarInterpolate(sint32 cur, sint32 target, sint32 rate, uint32 mode, uint32 *step_ret, uint32 *remaining_ret);
static sint32 EGSGeometry_VectorInterpolate(const VEC3 *cur, const VEC3 *target, const VEC3 *rate, uint32 mode, VEC3 *step_ret, VEC3 *remaining_ret);
static sint32 EGSGeometry_VectorProjectOnPlane(const VEC3 *vector, const VEC3 *axis, VEC3 *parallel_ret, VEC3 *perpendicular_ret);
static sint32 EGSGeometry_VectorProjectOnUnitVector(const VEC3 *vector, const VEC3 *axis, VEC3 *parallel_ret);
static void EGSGeometry_SegmentBoundsOverlap(const SEGMENT_BOUNDS *sweep, const VEC4 box[2], uint32 margin, uint8 *overlap_ret);
static void EGSGeometry_SegmentPointInBounds(const uint32 point[3], const VEC4 bounds[2], uint32 margin, uint8 *inside_ret);
static sint32 EGSGeometry_SegmentFaceCandidate(uint32 start, uint32 end, sint32 step, uint32 lower, uint32 upper, uint32 margin, uint32 *plane_ret);
static sint32 EGSGeometry_SegmentSignedQuotient(uint32 numerator, sint32 denominator);
static sint32 EGSGeometry_IsIntersectLineSegment2UnrotBox(const VEC4 seg[2], const VEC4 bounds[2], sint32 margin, uint8 *hit_ret);
static sint32 EGSGeometryFIX_VectorProjectOnPlaneAlongY(const VEC3 *v, const VEC3 *n, VEC3 *out);
static sint32 EGSGeometry_VectorAlignAlongPlane(const VEC3 *v, const VEC3 *axis, VEC3 *out);
static uint32 EGSGeometry_PlaneSignedDistance(const VEC3 *point, const GEOMETRY_PLANE *plane);
static sint32 EGSGeometry_GetDistancePoint2Plane(const VEC3 *point, const GEOMETRY_PLANE *plane, uint32 *out);
static sint32 EGSGeometry_GetDistancePointToPlane(const VEC3 *point, const VEC3 *origin, const VEC3 *normal, uint32 *out);
static sint32 EGSGeometry_GetOrientationPoint2Plane(const VEC3 *point, const GEOMETRY_PLANE *plane, sint32 *out);
static sint32 EGSGeometry_VectorReflectAboutUnitNormal(const VEC3 *v, const VEC3 *normal, VEC3 *out);
static sint32 EGSGeometryFIX_VectorReflect(const VEC3 *v, const VEC3 *normal, VEC3 *out);
static sint32 EGSGeometry_PointProjectOnPlane(const VEC3 *point, const GEOMETRY_PLANE *plane, VEC3 *out);
static sint32 EGSGeometryFIX_PlaneGetUnitUphillGradient(const VEC3 *v, VEC3 *out);
static sint32 EGSGeometry_FaceGetNonUnitNormal(GEOMETRY_FACE *polygon);
static sint32 EGSGeometry_FaceGetUnitNormal(GEOMETRY_FACE *polygon);
static sint32 EGSGeometryINT_VectorGetAngleFromYZPlane(const VEC3 *v, sint32 *out);
static sint32 EGSGeometry_VectorGetXZAngleFromXAxis(const VEC3 *v, sint32 *out);
static sint32 EGSGeometry_VectorGetXYAngleFromXAxis(const VEC3 *v, sint32 *out);
static sint32 EGSGeometry_VectorGetXYAngleFromYAxis(const VEC3 *v, sint32 *out);
static sint32 EGSGeometry_VectorGetYZAngleFromYAxis(const VEC3 *v, sint32 *out);
static sint32 EGSGeometry_VectorGetYZAngleFromZAxis(const VEC3 *v, sint32 *out);
static sint32 EGSGeometryFIX_VectorGetAngleFromYZPlane(const VEC3 *v, sint32 *out);
static sint32 EGSGeometry_VectorGetXZAngleFromZAxis(const VEC3 *v, sint32 *out);
static sint32 EGSGeometry_UnitVectorToRotationMatrix(const VEC3 *dir, sint32 twist, MATRIX *out);
static sint32 EGSGeometry_VectorToRotationMatrix(const VEC3 *v, sint32 twist, MATRIX *out);
static sint32 EGSGeometry_RayToMatrix(const GEOMETRY_RAY *ray, sint32 twist, MATRIX *out);
static sint32 EGSGeometryINT_GetDistancePoint2Line(const VEC3 *point, const GEOMETRY_RAY *line, uint32 *out);
static sint32 EGSGeometryINT_VectorToAngleYX(const VEC3 *v, VEC3 *out);
static uint32 EGSGeometry_FlatDistance(uint32 dx, uint32 dz);
static uint32 EGSGeometry_SpatialDistance(uint32 dx, uint32 dy, uint32 dz);
static sint32 EGSGeometry_VectorReverseRotateYXZ(const VEC4 *v, const VEC3 *angles, VEC4 *out);

sint32 EGSGeometryINT_PointProjectOnFacePlaneAlongY(const VEC3 *point, const VEC3 *vertices, uint8 *valid_ret, sint32 *height_ret)
{
    FUNCTION_MARKER(0x800E1E64, "SCUS_942.40");
    uint32 base_y = vertices[1].v[1];
    uint32 e0x;
    uint32 e0y;
    uint32 e0z;
    uint32 e1x;
    uint32 e1y;
    uint32 e1z;
    uint32 u_num;
    uint32 v_num;
    uint32 det;
    uint32 dy_num;
    e0x = vertices[2].v[0] - ((uint32)vertices[1].v[0]);
    e0y = vertices[2].v[1] - ((uint32)vertices[1].v[1]);
    e0z = vertices[2].v[2] - ((uint32)vertices[1].v[2]);
    e1x = vertices[0].v[0] - ((uint32)vertices[1].v[0]);
    e1y = vertices[0].v[1] - ((uint32)vertices[1].v[1]);
    e1z = vertices[0].v[2] - ((uint32)vertices[1].v[2]);
    u_num = (point->u[2] - vertices[1].v[2]) * e1x;
    u_num -= (point->u[0] - vertices[1].v[0]) * e1z;
    v_num = (point->u[0] - vertices[1].v[0]) * e0z;
    v_num -= (point->u[2] - vertices[1].v[2]) * e0x;
    det = e1x * e0z - e1z * e0x;
    if (det)
    {
        sint32 dy;
        dy_num = u_num * e0y + v_num * e1y;
        if (det == 0xFFFFFFFF && dy_num == 0x80000000)
            xport_mips_break(6);
        dy = (sint32)dy_num / (sint32)det;
        *height_ret = base_y + dy;
        *valid_ret = 1;
    }
    else
        *valid_ret = 0;
    return 0;
}

sint32 EGSGeometry_VectorRotateYXZ(const VEC3 *vector, const VEC3 *angles, VEC3 *vector_ret)
{
    FUNCTION_MARKER(0x800E098C, "SCUS_942.40");
    if (vector->v[0] || vector->v[1] || vector->v[2])
    {
        SVECTOR euler;
        euler.vx = (sint16)(0 - angles->u[0]);
        euler.vy = (sint16)angles->u[1];
        euler.vz = (sint16)(0 - angles->u[2]);
        euler.pad = 0;
        /* private matrix pad is ignored by GTE control register 4 */
        MATRIX matrix = {0};
        RotMatrixYXZ(&euler, &matrix);
        matrix.m[0][1] = (sint16)(0u - (uint16)matrix.m[0][1]);
        matrix.m[1][0] = (sint16)(0u - (uint16)matrix.m[1][0]);
        matrix.m[1][2] = (sint16)(0u - (uint16)matrix.m[1][2]);
        matrix.m[2][1] = (sint16)(0u - (uint16)matrix.m[2][1]);
        VECTOR operand;
        VECTOR *v;
        operand.vx = vector->v[0];
        operand.vy = vector->v[1];
        operand.vz = vector->v[2];
        v = &operand;
        VECTOR t;
        ApplyMatrixLV(&matrix, v, &t);
        vector_ret->v[0] = t.vx;
        vector_ret->v[1] = t.vy;
        vector_ret->v[2] = t.vz;
    }
    else
    {
        uint32 y = vector->v[1];
        uint32 z = vector->v[2];
        vector_ret->v[0] = (uint32)vector->v[0];
        vector_ret->v[1] = y;
        vector_ret->v[2] = z;
    }
    return 0;
}

sint32 EGSGeometryINT_PointProjectOnPlaneAlongY(const VEC3 *point, const VEC4 plane[2], uint8 *valid_ret, uint32 *height_ret)
{
    FUNCTION_MARKER(0x800E2004, "SCUS_942.40");
    VEC4 origin, n;
    VEC3 tangent0, tangent1;
    uint32 det, num, u, v;
    sint32 abs_x, abs_y, abs_z, max, dy;
    origin = plane[0];
    n = plane[1];
    abs_x = n.u[0];
    abs_z = n.u[2];
    if (abs_x < 0)
        abs_x = 0 - n.u[0];
    abs_y = n.u[1];
    if (abs_z < 0)
        abs_z = 0 - n.u[2];
    if (abs_y < 0)
        abs_y = 0 - n.u[1];
    if (abs_y < abs_z)
        max = abs_x >= abs_z ? abs_x : abs_z;
    else
        max = abs_x >= abs_y ? abs_x : abs_y;
    if (max == abs_x)
    {
        tangent0.u[0] = 0 - n.u[1];
        tangent0.u[1] = n.u[0];
        tangent0.u[2] = 0;
        tangent1.u[0] = 0 - n.u[2];
        tangent1.u[1] = 0;
        tangent1.u[2] = n.u[0];
    }
    else if (max == abs_y)
    {
        tangent0.u[0] = 0;
        tangent0.u[1] = 0 - n.u[2];
        tangent0.u[2] = n.u[1];
        tangent1.u[0] = n.u[1];
        tangent1.u[1] = 0 - n.u[0];
        tangent1.u[2] = 0;
    }
    else
    {
        tangent0.u[0] = n.u[2];
        tangent0.u[1] = 0;
        tangent0.u[2] = 0 - n.u[0];
        tangent1.u[0] = 0;
        tangent1.u[1] = n.u[2];
        tangent1.u[2] = 0 - n.u[1];
    }
    det = tangent1.u[0] * tangent0.u[2] - tangent1.u[2] * tangent0.u[0];
    u = (point->u[2] - origin.u[2]) * tangent1.u[0];
    u -= (point->u[0] - origin.u[0]) * tangent1.u[2];
    v = (point->u[0] - origin.u[0]) * tangent0.u[2];
    v -= (point->u[2] - origin.u[2]) * tangent0.u[0];
    if (det == 0)
    {
        *valid_ret = 0;
        return 0;
    }
    num = u * tangent0.u[1] + v * tangent1.u[1];
    if (det == 0xffffffff && num == 0x80000000)
        xport_mips_break(6);
    dy = (sint32)num / (sint32)det;
    *height_ret = origin.u[1] + dy;
    *valid_ret = 1;
    return 0;
}

sint32 EGSGeometry_GetBoundingBox(const VEC4 *vertices, sint32 count, VEC4 bounds[2])
{
    FUNCTION_MARKER(0x800E2814, "SCUS_942.40");
    VEC4 min, max;
    if (!vertices || count <= 0 || !bounds)
        return 1;
    for (uint32 axis = 0; axis < 4; ++axis)
    {
        min.u[axis] = vertices[0].u[axis];
    }
    for (uint32 axis = 0; axis < 4; ++axis)
    {
        max.u[axis] = vertices[0].u[axis];
    }
    for (uint32 idx = 1; idx < (uint32)count; ++idx)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            uint32 coord = vertices[idx].u[axis];
            if ((sint32)coord < (sint32)min.u[axis])
                min.u[axis] = coord;
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            uint32 coord = vertices[idx].u[axis];
            if ((sint32)coord >= (sint32)max.u[axis])
                max.u[axis] = coord;
        }
    }
    for (uint32 axis = 0; axis < 4; ++axis)
    {
        bounds[0].u[axis] = min.u[axis];
    }
    for (uint32 axis = 0; axis < 4; ++axis)
    {
        bounds[1].u[axis] = max.u[axis];
    }
    return 0;
}

static void EGSGeometry_SweepBounds(const VEC3 *start, const VEC3 *end, VEC4 bounds[2])
{
    VEC3 min, max;
    if (!start || !bounds)
        return;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        min.u[axis] = start->u[axis];
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        max.u[axis] = start->u[axis];
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 coord = end->u[axis];
        if ((sint32)coord < (sint32)min.u[axis])
            min.u[axis] = coord;
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 coord = end->u[axis];
        if ((sint32)coord >= (sint32)max.u[axis])
            max.u[axis] = coord;
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        bounds[0].u[axis] = min.u[axis];
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        bounds[1].u[axis] = max.u[axis];
    }
}

sint32 EGSGeometry_GetBoxPoints(const VEC4 bounds[2], VEC3S *points, const MATRIX *matrix)
{
    FUNCTION_MARKER(0x800E29B0, "SCUS_942.40");
    if (!bounds || !points)
        return 1;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        points[0].v[axis] = (sint16)(uint16)bounds[0].u[axis];
    }
    MATRIX edges;
    VECTOR extent;
    if (matrix)
    {
        MATRIX basis;
        SVECTOR corner;
        memcpy(&basis, matrix, sizeof(basis));
        corner.vx = points[0].v[0];
        corner.vy = points[0].v[1];
        corner.vz = points[0].v[2];
        corner.pad = 0;
        ApplyMatrixSV(&basis, &corner, &corner);
        points[0].v[0] = corner.vx;
        points[0].v[1] = corner.vy;
        points[0].v[2] = corner.vz;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            uint32 translation = matrix->t[axis];
            uint32 coord = (uint16)points[0].v[axis];
            points[0].v[axis] = (sint16)(uint16)(coord + translation);
        }
        extent.vx = bounds[1].u[0] - bounds[0].u[0];
        extent.vy = bounds[1].u[1] - bounds[0].u[1];
        extent.vz = bounds[1].u[2] - bounds[0].u[2];
        extent.pad = 0;
        memcpy(&edges, matrix, sizeof(edges));
        ScaleMatrix(&edges, &extent);
    }
    else
    {
        memcpy(&edges, &psx_identity_matrix, sizeof(edges));
        extent.vx = bounds[1].u[0] - bounds[0].u[0];
        extent.vy = bounds[1].u[1] - bounds[0].u[1];
        extent.vz = bounds[1].u[2] - bounds[0].u[2];
        edges.m[0][0] = (sint16)extent.vx;
        edges.m[1][1] = (sint16)extent.vy;
        edges.m[2][2] = (sint16)extent.vz;
    }
    for (uint32 mask = 1; mask < 8; ++mask)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            points[mask].v[axis] = points[0].v[axis];
        }
        for (uint32 col = 0; col < 3; ++col)
        {
            if (!(mask & 1u << col))
                continue;
            sint32 x = edges.m[0][col];
            sint32 y = edges.m[1][col];
            sint32 z = edges.m[2][col];
            points[mask].v[0] = (sint16)(uint16)((uint16)points[mask].v[0] + x);
            points[mask].v[1] = (sint16)(uint16)((uint16)points[mask].v[1] + y);
            points[mask].v[2] = (sint16)(uint16)((uint16)points[mask].v[2] + z);
        }
    }
    return 0;
}

static sint32 EGSGeometry_IsIntersectUnrotBox2UnrotBox(const VEC4 box0[2], const VEC4 box1[2], sint32 margin, uint8 *overlap_ret)
{
    FUNCTION_MARKER(0x800E25D4, "SCUS_942.40");
    uint32 expansion = margin;
    for (uint32 offset = 0; offset < 12; offset += 4)
    {
        if ((sint32)(box1[1].u[offset / 4] + expansion) < ((sint32)box0[0].u[offset / 4]))
        {
            *overlap_ret = 0;
            return 0;
        }
        if (((sint32)box0[1].u[offset / 4]) < (sint32)(box1[0].u[offset / 4] - expansion))
        {
            *overlap_ret = 0;
            return 0;
        }
    }
    *overlap_ret = 1;
    return 0;
}

static sint32 EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(const VEC4 box0[2], const VEC4 box1[2], sint32 margin, uint8 *overlap_ret)
{
    FUNCTION_MARKER(0x800E267C, "SCUS_942.40");
    uint32 expansion = margin;
    for (uint32 offset = 0; offset <= 8; offset += 8)
    {
        if ((sint32)(box1[1].u[offset / 4] + expansion) < ((sint32)box0[0].u[offset / 4]))
        {
            *overlap_ret = 0;
            return 0;
        }
        if (((sint32)box0[1].u[offset / 4]) < (sint32)(box1[0].u[offset / 4] - expansion))
        {
            *overlap_ret = 0;
            return 0;
        }
    }
    *overlap_ret = 1;
    return 0;
}

static sint32 EGSGeometry_IsIntersectPoint2UnrotBox(const VEC3 *point, const VEC4 bounds[2], sint32 margin, uint8 *inside_ret)
{
    FUNCTION_MARKER(0x800E26F4, "SCUS_942.40");
    uint32 expansion = margin;
    for (uint32 offset = 0; offset < 12; offset += 4)
    {
        sint32 coord = point->u[offset / 4];
        if (coord < (sint32)(bounds[0].u[offset / 4] - expansion))
        {
            *inside_ret = 0;
            return 0;
        }
        if ((sint32)(bounds[1].u[offset / 4] + expansion) < coord)
        {
            *inside_ret = 0;
            return 0;
        }
    }
    *inside_ret = 1;
    return 0;
}

sint32 EGSGeometry_IsIntersectXZPoint2UnrotBox(const VEC3 *point, const VEC4 bounds[2], sint32 margin, uint8 *inside_ret)
{
    FUNCTION_MARKER(0x800E279C, "SCUS_942.40");
    uint32 expansion = margin;
    uint8 inside = 1;
    for (uint32 offset = 0; offset <= 8; offset += 8)
    {
        sint32 coord = point->u[offset / 4];
        if (coord < (sint32)(bounds[0].u[offset / 4] - expansion))
        {
            inside = 0;
            break;
        }
        if ((sint32)(bounds[1].u[offset / 4] + expansion) < coord)
        {
            inside = 0;
            break;
        }
    }
    *inside_ret = inside;
    return 0;
}

static void EGSGeometry_RequireBounds(const VEC4 *vertices, sint32 count, VEC4 bounds[2], uint32 entry)
{
    /* sf-bounds-wrapper-producer-errors repair */
    if (EGSGeometry_GetBoundingBox(vertices, count, bounds))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: %08X: vertices/count did not produce required bounds\n", (unsigned int)entry));
        abort();
    }
}

static sint32 EGSGeometry_IsIntersectBoundingBox2BoundingBox(const VEC4 *points0, sint32 count0, const VEC4 *points1, sint32 count1, sint32 margin, uint8 *overlap_ret)
{
    VEC4 box0[2], box1[2];
    FUNCTION_MARKER(0x800E2CD8, "SCUS_942.40");
    EGSGeometry_RequireBounds(points0, count0, box0, 0x800E2CD8);
    EGSGeometry_RequireBounds(points1, count1, box1, 0x800E2CD8);
    EGSGeometry_IsIntersectUnrotBox2UnrotBox(box0, box1, margin, overlap_ret);
    return 0;
}

static sint32 EGSGeometry_IsIntersectXZBoundingBox2BoundingBox(const VEC4 *points0, sint32 count0, const VEC4 *points1, sint32 count1, sint32 margin, uint8 *overlap_ret)
{
    VEC4 box0[2], box1[2];
    FUNCTION_MARKER(0x800E2D54, "SCUS_942.40");
    EGSGeometry_RequireBounds(points0, count0, box0, 0x800E2D54);
    EGSGeometry_RequireBounds(points1, count1, box1, 0x800E2D54);
    EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(box0, box1, margin, overlap_ret);
    return 0;
}

static sint32 EGSGeometry_IsIntersectPoint2BoundingBox(const VEC3 *point, const VEC4 *vertices, sint32 count, sint32 margin, uint8 *inside_ret)
{
    VEC4 bounds[2];
    FUNCTION_MARKER(0x800E2DD0, "SCUS_942.40");
    EGSGeometry_RequireBounds(vertices, count, bounds, 0x800E2DD0);
    EGSGeometry_IsIntersectPoint2UnrotBox(point, bounds, margin, inside_ret);
    return 0;
}

static sint32 EGSGeometry_IsIntersectXZPoint2BoundingBox(const VEC3 *point, const VEC4 *vertices, sint32 count, sint32 margin, uint8 *inside_ret)
{
    VEC4 bounds[2];
    FUNCTION_MARKER(0x800E2E34, "SCUS_942.40");
    EGSGeometry_RequireBounds(vertices, count, bounds, 0x800E2E34);
    EGSGeometry_IsIntersectXZPoint2UnrotBox(point, bounds, margin, inside_ret);
    return 0;
}

static sint32 EGSGeometry_Divide(uint32 product, sint32 divisor, uint32 zero_site, uint32 overflow_site)
{
    sint32 numerator = product;
    if (!divisor)
        arithmetic_fault(0x800E2E98, zero_site);
    if (numerator == -2147483647 - 1 && divisor == -1)
        arithmetic_fault(0x800E2E98, overflow_site);
    return numerator / divisor;
}

sint32 EGSGeometry_GetIntersectRaySegment2UnrotBox(const VECTOR motion[2], const VEC4 bounds[2], sint32 margin, uint8 *hit_ret, VEC3 *pos_ret, VEC3 *n_ret)
{
    FUNCTION_MARKER(0x800E2E98, "SCUS_942.40");
    static const uint32 other_axes[3][2] = {
        {1, 2},
        {0, 2},
        {0, 1},
    };
    static const uint32 division_sites[3][2][2] = {
        {{0x800E3170, 0x800E3188}, {0x800E31B4, 0x800E31CC}},
        {{0x800E331C, 0x800E3334}, {0x800E3360, 0x800E3378}},
        {{0x800E34C8, 0x800E34E0}, {0x800E350C, 0x800E3524}},
    };
    VEC3 start, step, end, lower, upper;
    VEC4 broad[2];
    VEC3 candidate;
    uint32 slack = margin, abs_margin, axis, u, v, plane, plane_offset;
    sint32 axis_step, n_coord, du, dv;
    uint8 overlap;
    start.u[0] = motion[0].vx;
    start.u[1] = motion[0].vy;
    start.u[2] = motion[0].vz;
    step.u[0] = motion[1].vx;
    step.u[1] = motion[1].vy;
    step.u[2] = motion[1].vz;
    lower.u[0] = bounds[0].u[0];
    lower.u[1] = bounds[0].u[1];
    lower.u[2] = bounds[0].u[2];
    upper.u[0] = bounds[1].u[0];
    upper.u[1] = bounds[1].u[1];
    upper.u[2] = bounds[1].u[2];
    end.u[0] = start.u[0] + step.u[0];
    end.u[1] = start.u[1] + step.u[1];
    end.u[2] = start.u[2] + step.u[2];
    pos_ret->u[2] = 0;
    pos_ret->u[1] = 0;
    pos_ret->u[0] = 0;
    EGSGeometry_SweepBounds(&start, &end, broad);
    EGSGeometry_IsIntersectUnrotBox2UnrotBox(broad, bounds, margin, hit_ret);
    overlap = *hit_ret;
    abs_margin = margin < 0 ? 0 - slack : slack;
    if (!overlap)
        return 0;
    *hit_ret = 0;
    if ((sint32)(bounds[0].u[0] + abs_margin) < (sint32)start.u[0] && (sint32)start.u[0] < (sint32)(bounds[1].u[0] - abs_margin) && (sint32)(bounds[0].u[1] + abs_margin) < (sint32)start.u[1] && (sint32)start.u[1] < (sint32)(bounds[1].u[1] - abs_margin) && (sint32)(bounds[0].u[2] + abs_margin) < (sint32)start.u[2] && (sint32)start.u[2] < (sint32)(bounds[1].u[2] - abs_margin))
        return 0;
    for (axis = 0; axis < 3; ++axis)
    {
        axis_step = step.u[axis];
        if (axis_step > 0)
        {
            if ((sint32)(lower.u[axis] + slack) < (sint32)start.u[axis] || (sint32)end.u[axis] < (sint32)(lower.u[axis] - slack))
                continue;
            plane = lower.u[axis];
            n_coord = -4096;
        }
        else if (axis_step < 0)
        {
            if ((sint32)start.u[axis] < (sint32)(upper.u[axis] - slack) || (sint32)(upper.u[axis] + slack) < (sint32)end.u[axis])
                continue;
            plane = upper.u[axis];
            n_coord = 4096;
        }
        else
            continue;
        candidate.u[axis] = plane;
        n_ret->v[0] = axis == 0 ? n_coord : 0;
        n_ret->v[1] = axis == 1 ? n_coord : 0;
        n_ret->v[2] = axis == 2 ? n_coord : 0;
        u = other_axes[axis][0];
        v = other_axes[axis][1];
        plane_offset = plane - start.u[axis];
        du = EGSGeometry_Divide(step.u[u] * plane_offset, axis_step, division_sites[axis][0][0], division_sites[axis][0][1]);
        dv = EGSGeometry_Divide(step.u[v] * plane_offset, axis_step, division_sites[axis][1][0], division_sites[axis][1][1]);
        candidate.u[u] = start.u[u] + du;
        candidate.u[v] = start.u[v] + dv;
        if ((sint32)candidate.u[u] < (sint32)(lower.u[u] - slack) || (sint32)(upper.u[u] + slack) < (sint32)candidate.u[u] || (sint32)candidate.u[v] < (sint32)(lower.u[v] - slack) || (sint32)(upper.u[v] + slack) < (sint32)candidate.u[v])
            continue;
        *hit_ret = 1;
        pos_ret->u[0] = candidate.u[0];
        pos_ret->u[1] = candidate.u[1];
        pos_ret->u[2] = candidate.u[2];
        return 0;
    }
    return 0;
}

static sint32 EGSGeometry_ScalarInterpolate(sint32 cur, sint32 target, sint32 rate, uint32 mode, uint32 *step_ret, uint32 *remaining_ret)
{
    FUNCTION_MARKER(0x800E130C, "SCUS_942.40");
    uint32 delta = target - (uint32)cur;
    uint32 applied;
    if ((mode & 0xFF) == 1)
        applied = EGSMathFIXMul((sint32)delta, rate);
    else
    {
        uint32 limit = rate;
        if (rate < 0)
            limit = 0 - limit;
        if ((sint32)delta >= 0)
            applied = (sint32)delta < (sint32)limit ? delta : limit;
        else
        {
            applied = (sint32)(0 - delta) < (sint32)limit ? delta : 0 - limit;
        }
    }
    *step_ret = applied;
    uint32 stored_step = *step_ret;
    *remaining_ret = delta - stored_step;
    return 0;
}

static sint32 EGSGeometry_VectorInterpolate(const VEC3 *cur, const VEC3 *target, const VEC3 *rate, uint32 mode, VEC3 *step_ret, VEC3 *remaining_ret)
{
    FUNCTION_MARKER(0x800E13B8, "SCUS_942.40");
    mode &= 0xFF;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 from = cur->u[axis];
        sint32 to = target->u[axis];
        sint32 speed = rate->u[axis];
        EGSGeometry_ScalarInterpolate(from, to, speed, mode, &step_ret->u[axis], &remaining_ret->u[axis]);
    }
    return 0;
}

static sint32 EGSGeometry_VectorProjectOnPlane(const VEC3 *vector, const VEC3 *axis, VEC3 *parallel_ret, VEC3 *perpendicular_ret)
{
    FUNCTION_MARKER(0x800E154C, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 coord = 0; coord < 3; ++coord)
    {
        dot += EGSMathFIXMul(((sint32)vector->u[coord]), ((sint32)axis->u[coord]));
    }
    for (uint32 coord = 0; coord < 3; ++coord)
    {
        uint32 proj = EGSMathFIXMul(((sint32)axis->u[coord]), (sint32)dot);
        parallel_ret->u[coord] = proj;
    }
    for (uint32 coord = 0; coord < 3; ++coord)
    {
        uint32 operand = vector->u[coord];
        uint32 proj = parallel_ret->u[coord];
        perpendicular_ret->u[coord] = operand - proj;
    }
    return 0;
}

static sint32 EGSGeometry_VectorProjectOnUnitVector(const VEC3 *vector, const VEC3 *axis, VEC3 *parallel_ret)
{
    FUNCTION_MARKER(0x800E1708, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 coord = 0; coord < 3; ++coord)
    {
        dot += EGSMathFIXMul(((sint32)vector->u[coord]), ((sint32)axis->u[coord]));
    }
    for (uint32 coord = 0; coord < 3; ++coord)
    {
        uint32 proj = EGSMathFIXMul(((sint32)axis->u[coord]), (sint32)dot);
        parallel_ret->u[coord] = proj;
    }
    return 0;
}

static void EGSGeometry_SegmentBoundsOverlap(const SEGMENT_BOUNDS *sweep, const VEC4 box[2], uint32 margin, uint8 *overlap_ret)
{
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        if ((sint32)(box[1].u[axis] + margin) < (sint32)sweep->min.u[axis])
        {
            *overlap_ret = 0;
            return;
        }
        if ((sint32)sweep->max.u[axis] < (sint32)(box[0].u[axis] - margin))
        {
            *overlap_ret = 0;
            return;
        }
    }
    *overlap_ret = 1;
}

static void EGSGeometry_SegmentPointInBounds(const uint32 point[3], const VEC4 bounds[2], uint32 margin, uint8 *inside_ret)
{
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 coord = point[axis];
        if (coord < (sint32)(bounds[0].u[axis] - margin))
        {
            *inside_ret = 0;
            return;
        }
        if ((sint32)(bounds[1].u[axis] + margin) < coord)
        {
            *inside_ret = 0;
            return;
        }
    }
    *inside_ret = 1;
}

static sint32 EGSGeometry_SegmentFaceCandidate(uint32 start, uint32 end, sint32 step, uint32 lower, uint32 upper, uint32 margin, uint32 *plane_ret)
{
    if (step > 0)
    {
        if ((sint32)(lower + margin) >= (sint32)start && (sint32)end >= (sint32)(lower - margin) || (sint32)(lower + margin) >= (sint32)end && (sint32)start >= (sint32)(lower - margin))
        {
            *plane_ret = lower;
            return 1;
        }
    }
    else if (step < 0)
    {
        if ((sint32)start >= (sint32)(upper - margin) && (sint32)(upper + margin) >= (sint32)end || (sint32)end >= (sint32)(upper - margin) && (sint32)(upper + margin) >= (sint32)start)
        {
            *plane_ret = upper;
            return 1;
        }
    }
    return 0;
}

static sint32 EGSGeometry_SegmentSignedQuotient(uint32 numerator, sint32 denominator)
{
    if (!denominator)
        xport_mips_break(7);
    if (denominator == -1 && numerator == 0x80000000)
        xport_mips_break(6);
    return (sint32)numerator / denominator;
}

static sint32 EGSGeometry_IsIntersectLineSegment2UnrotBox(const VEC4 seg[2], const VEC4 bounds[2], sint32 margin, uint8 *hit_ret)
{
    FUNCTION_MARKER(0x800E35F4, "SCUS_942.40");
    VEC4 motion[2];
    VEC4 saved_box[2];
    for (uint32 idx = 0; idx < 2; ++idx)
    {
        motion[idx] = seg[idx];
    }
    for (uint32 idx = 0; idx < 2; ++idx)
    {
        saved_box[idx] = bounds[idx];
    }
    uint32 expansion = margin;
    if (margin < 0)
        expansion = 0 - expansion;
    VEC3 end;
    SEGMENT_BOUNDS sweep;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        end.u[axis] = motion[0].u[axis] + motion[1].u[axis];
        if ((sint32)motion[0].u[axis] < (sint32)end.u[axis])
        {
            sweep.min.u[axis] = motion[0].u[axis];
            sweep.max.u[axis] = end.u[axis];
        }
        else
        {
            sweep.min.u[axis] = end.u[axis];
            sweep.max.u[axis] = motion[0].u[axis];
        }
    }
    EGSGeometry_SegmentBoundsOverlap(&sweep, bounds, expansion, hit_ret);
    if (!*hit_ret)
        return 0;
    *hit_ret = 0;
    EGSGeometry_SegmentPointInBounds(motion[0].u, bounds, expansion, hit_ret);
    if (*hit_ret == 1)
        return 0;
    EGSGeometry_SegmentPointInBounds(end.u, bounds, expansion, hit_ret);
    if (*hit_ret == 1)
        return 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 plane;
        sint32 step = motion[1].u[axis];
        if (!EGSGeometry_SegmentFaceCandidate(motion[0].u[axis], end.u[axis], step, saved_box[0].u[axis], saved_box[1].u[axis], expansion, &plane))
            continue;
        uint32 plane_offset = plane - motion[0].u[axis];
        uint32 u = axis == 0 ? 1 : 0;
        uint32 v = axis == 2 ? 1 : 2;
        sint32 du = EGSGeometry_SegmentSignedQuotient(motion[1].u[u] * plane_offset, step);
        sint32 dv = EGSGeometry_SegmentSignedQuotient(motion[1].u[v] * plane_offset, step);
        uint32 pu = motion[0].u[u] + du;
        uint32 pv = motion[0].u[v] + dv;
        if ((sint32)pu < (sint32)(saved_box[0].u[u] - expansion))
            continue;
        if ((sint32)(saved_box[1].u[u] + expansion) < (sint32)pu)
            continue;
        if ((sint32)pv < (sint32)(saved_box[0].u[v] - expansion))
            continue;
        if ((sint32)(saved_box[1].u[v] + expansion) < (sint32)pv)
            continue;
        *hit_ret = 1;
        return 0;
    }
    return 0;
}

sint32 EGSGeometry_AngleInterpolate(sint32 cur, sint32 target, sint32 rate, uint32 mode, sint32 *step_ret, sint32 *remaining_ret)
{
    FUNCTION_MARKER(0x800E1480, "SCUS_942.40");
    uint32 delta = target - (uint32)cur;
    if ((sint32)delta > 2048)
        delta -= 4096;
    else if ((sint32)delta < -2048)
        delta += 4096;
    uint32 applied;
    if ((mode & 0xFF) == 1)
        applied = EGSMathFIXMul((sint32)delta, rate);
    else
    {
        uint32 limit = rate;
        if (rate < 0)
            limit = 0 - limit;
        if ((sint32)delta >= 0)
            applied = (sint32)delta < (sint32)limit ? delta : limit;
        else
        {
            applied = (sint32)(0 - delta) < (sint32)limit ? delta : 0 - limit;
        }
    }
    *step_ret = applied;
    uint32 stored_step = *step_ret;
    *remaining_ret = delta - stored_step;
    return 0;
}

static sint32 EGSGeometryFIX_VectorProjectOnPlaneAlongY(const VEC3 *v, const VEC3 *n, VEC3 *out)
{
    FUNCTION_MARKER(0x800E18B4, "SCUS_942.40");
    VEC4 reference;
    VEC3 cross, plane;
    reference = vector_plane_reference;
    vector_cross_fixed(&reference.xyz, v, &cross);
    vector_cross_fixed(&cross, n, &plane);
    out->u[0] = v->u[0];
    uint32 z = v->u[2];
    out->u[2] = z;
    uint32 plane_x = (sint32)plane.u[0];
    uint32 plane_z = (sint32)plane.u[2];
    if (!plane_x && !plane_z)
    {
        out->u[1] = 0;
        return 0;
    }
    sint32 numerator;
    sint32 denominator;
    if ((sint32)((sint32)plane_x < 0 ? 0 - plane_x : plane_x) < (sint32)((sint32)plane_z < 0 ? 0 - plane_z : plane_z))
    {
        numerator = EGSMathFIXMul((sint32)z, (sint32)plane.u[1]);
        denominator = plane.u[2];
    }
    else
    {
        numerator = EGSMathFIXMul((sint32)out->u[0], (sint32)plane.u[1]);
        denominator = plane.u[0];
    }
    out->u[1] = EGSMathFIXDiv(numerator, denominator);
    return 0;
}

static sint32 EGSGeometry_VectorAlignAlongPlane(const VEC3 *v, const VEC3 *axis, VEC3 *out)
{
    FUNCTION_MARKER(0x800E19F0, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 component = 0; component < 3; ++component)
    {
        dot += EGSMathFIXMul(((sint32)v->u[component]), ((sint32)axis->u[component]));
    }
    VEC3 proj;
    for (uint32 component = 0; component < 3; ++component)
    {
        proj.u[component] = EGSMathFIXMul((sint32)axis->u[component], (sint32)dot);
    }
    VEC3 residual;
    for (uint32 component = 0; component < 3; ++component)
    {
        residual.v[component] = v->u[component] - proj.u[component];
    }
    if (!residual.v[0] && !residual.v[1] && !residual.v[2])
    {
        out->u[0] = 0;
        out->u[1] = 0;
        out->u[2] = 0;
        return 1;
    }
    GTEMath_VectorNormal(&residual, &residual);
    sint32 length;
    EGSMath_VectorModulus(v, &length);
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = EGSMathFIXMul(residual.v[component], length);
        out->u[component] = value;
    }
    return 0;
}

static uint32 EGSGeometry_PlaneSignedDistance(const VEC3 *point, const GEOMETRY_PLANE *plane)
{
    VEC3 delta;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 left = point->u[axis];
        uint32 right = plane->origin.u[axis];
        delta.u[axis] = left - right;
    }
    uint32 sum = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sum += EGSMathFIXMul((sint32)delta.u[axis], ((sint32)plane->normal.u[axis]));
    }
    return sum;
}

static sint32 EGSGeometry_GetDistancePoint2Plane(const VEC3 *point, const GEOMETRY_PLANE *plane, uint32 *out)
{
    FUNCTION_MARKER(0x800E055C, "SCUS_942.40");
    *out = EGSGeometry_PlaneSignedDistance(point, plane);
    return 0;
}

static sint32 EGSGeometry_GetDistancePointToPlane(const VEC3 *point, const VEC3 *origin, const VEC3 *normal, uint32 *out)
{
    FUNCTION_MARKER(0x800E060C, "SCUS_942.40");
    VEC3 delta;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 left = point->u[axis];
        uint32 right = origin->u[axis];
        delta.u[axis] = left - right;
    }
    uint32 sum = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sum += EGSMathFIXMul((sint32)delta.u[axis], ((sint32)normal->u[axis]));
    }
    out[0] = sum;
    return 0;
}

static sint32 EGSGeometry_GetOrientationPoint2Plane(const VEC3 *point, const GEOMETRY_PLANE *plane, sint32 *out)
{
    FUNCTION_MARKER(0x800E06B8, "SCUS_942.40");
    VEC3 delta;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 left = point->u[axis];
        uint32 right = plane->origin.u[axis];
        delta.u[axis] = left - right;
    }
    VEC3 scaled;
    EGSMathFIX_VectorScaleForMultiplication(&delta, &scaled);
    VEC3 normal;
    EGSMathFIX_VectorScaleForMultiplication(&plane->normal, &normal);
    uint32 sum = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sum += EGSMathFIXMul(scaled.v[axis], normal.v[axis]);
    }
    *out = sum;
    sint32 sign = sum ? ((sint32)sum < 0 ? -1 : 1) : 0;
    *out = sign;
    return 0;
}

static sint32 EGSGeometry_VectorReflectAboutUnitNormal(const VEC3 *v, const VEC3 *normal, VEC3 *out)
{
    FUNCTION_MARKER(0x800E0798, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        dot += EGSMathFIXMul(((sint32)v->u[axis]), ((sint32)normal->u[axis]));
    }
    VEC3 offset;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 component = normal->u[axis];
        offset.u[axis] = EGSMathFIXMul(component, (sint32)(dot << 1));
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 component = v->u[axis];
        out->u[axis] = component - offset.u[axis];
    }
    return 0;
}

static sint32 EGSGeometryFIX_VectorReflect(const VEC3 *v, const VEC3 *normal, VEC3 *out)
{
    FUNCTION_MARKER(0x800E0890, "SCUS_942.40");
    VEC3 n;
    n.v[0] = normal->u[0];
    n.v[1] = normal->u[1];
    n.v[2] = normal->u[2];
    GTEMath_VectorNormal(&n, &n);
    uint32 dot = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        dot += EGSMathFIXMul((sint32)v->u[axis], n.v[axis]);
    }
    VEC3 offset;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        offset.u[axis] = EGSMathFIXMul(n.v[axis], (sint32)(dot << 1));
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 component = v->u[axis];
        out->u[axis] = component - offset.u[axis];
    }
    return 0;
}

static sint32 EGSGeometry_PointProjectOnPlane(const VEC3 *point, const GEOMETRY_PLANE *plane, VEC3 *out)
{
    uint32 distance, dx, dy, dz;
    FUNCTION_MARKER(0x800E1650, "SCUS_942.40");
    EGSGeometry_GetDistancePoint2Plane(point, plane, &distance);
    dx = EGSMathFIXMul(((sint32)plane->normal.u[0]), (sint32)distance);
    dy = EGSMathFIXMul(((sint32)plane->normal.u[1]), (sint32)distance);
    dz = EGSMathFIXMul(((sint32)plane->normal.u[2]), (sint32)distance);
    out->u[0] = point->u[0] - dx;
    out->u[1] = point->u[1] - dy;
    out->u[2] = point->u[2] - dz;
    return 0;
}

static sint32 EGSGeometryFIX_PlaneGetUnitUphillGradient(const VEC3 *v, VEC3 *out)
{
    FUNCTION_MARKER(0x800E1B60, "SCUS_942.40");
    sint32 y = v->u[1];
    uint32 square = EGSMathFIXMul(y, y);
    EGSMathFIX_ValueSquareRoot((sint32)(4096 - square), &out->u[1]);
    if (!out->u[1])
    {
        out->u[0] = 0;
        out->u[2] = 0;
        return 0;
    }
    sint32 product = EGSMathFIXMul((sint32)(0 - v->u[0]), ((sint32)v->u[1]));
    out->u[0] = EGSMathFIXDiv(product, ((sint32)out->u[1]));
    product = EGSMathFIXMul((sint32)(0 - v->u[2]), ((sint32)v->u[1]));
    out->u[2] = EGSMathFIXDiv(product, ((sint32)out->u[1]));
    return 0;
}

static sint32 EGSGeometry_FaceGetNonUnitNormal(GEOMETRY_FACE *polygon)
{
    FUNCTION_MARKER(0x800E1D6C, "SCUS_942.40");
    if (polygon->vertex_count - 3 >= 2)
        return 1;
    VEC3 edge0;
    VEC3 edge1;
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 vertex = polygon->vertices[2].u[component];
        uint32 origin = polygon->vertices[1].u[component];
        edge0.u[component] = vertex - origin;
    }
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 vertex = polygon->vertices[0].u[component];
        uint32 origin = polygon->vertices[1].u[component];
        edge1.u[component] = vertex - origin;
    }
    VEC3 scaled0;
    VEC3 scaled1;
    EGSMathFIX_VectorScaleForMultiplication(&edge0, &scaled0);
    EGSMathFIX_VectorScaleForMultiplication(&edge1, &scaled1);
    VECTOR left = {scaled0.v[0], scaled0.v[1], scaled0.v[2], 0};
    VECTOR right = {scaled1.v[0], scaled1.v[1], scaled1.v[2], 0};
    VECTOR normal;
    OuterProduct12(&left, &right, &normal);
    polygon->normal.v[0] = normal.vx;
    polygon->normal.v[1] = normal.vy;
    polygon->normal.v[2] = normal.vz;
    polygon->normalized = 0;
    return 0;
}

static sint32 EGSGeometry_FaceGetUnitNormal(GEOMETRY_FACE *polygon)
{
    FUNCTION_MARKER(0x800E1D18, "SCUS_942.40");
    sint32 result = EGSGeometry_FaceGetNonUnitNormal(polygon);
    if (!result)
    {
        GTEMath_VectorNormal(&polygon->normal, &polygon->normal);
        polygon->normalized = 1;
    }
    return result;
}

static sint32 EGSGeometryINT_VectorGetAngleFromYZPlane(const VEC3 *v, sint32 *out)
{
    FUNCTION_MARKER(0x800E0C54, "SCUS_942.40");
    uint32 y = v->u[1];
    uint32 z = v->u[2];
    uint32 yz_length = SquareRoot0((sint32)(y * y + z * z));
    out[0] = ratan2(((sint32)v->u[0]), (sint32)yz_length);
    return 0;
}

static sint32 EGSGeometry_VectorGetXZAngleFromXAxis(const VEC3 *v, sint32 *out)
{
    FUNCTION_MARKER(0x800E0D54, "SCUS_942.40");
    out[0] = ratan2((sint32)(0 - v->u[2]), ((sint32)v->u[0]));
    return 0;
}

static sint32 EGSGeometry_VectorGetXYAngleFromXAxis(const VEC3 *v, sint32 *out)
{
    FUNCTION_MARKER(0x800E0D90, "SCUS_942.40");
    out[0] = ratan2(((sint32)v->u[1]), ((sint32)v->u[0]));
    return 0;
}

static sint32 EGSGeometry_VectorGetXYAngleFromYAxis(const VEC3 *v, sint32 *out)
{
    FUNCTION_MARKER(0x800E0DD0, "SCUS_942.40");
    out[0] = ratan2((sint32)(0 - v->u[0]), ((sint32)v->u[1]));
    return 0;
}

static sint32 EGSGeometry_VectorGetYZAngleFromYAxis(const VEC3 *v, sint32 *out)
{
    FUNCTION_MARKER(0x800E0E0C, "SCUS_942.40");
    out[0] = ratan2(((sint32)v->u[2]), ((sint32)v->u[1]));
    return 0;
}

static sint32 EGSGeometry_VectorGetYZAngleFromZAxis(const VEC3 *v, sint32 *out)
{
    FUNCTION_MARKER(0x800E0E4C, "SCUS_942.40");
    out[0] = ratan2((sint32)(0 - v->u[1]), ((sint32)v->u[2]));
    return 0;
}

static sint32 EGSGeometryFIX_VectorGetAngleFromYZPlane(const VEC3 *v, sint32 *out)
{
    uint32 length;
    FUNCTION_MARKER(0x800E0CC4, "SCUS_942.40");
    EGSMathFIX_VectorGetYZComponent(v, &length);
    out[0] = ratan2(((sint32)v->u[0]), (sint32)length);
    return 0;
}

static sint32 EGSGeometry_VectorGetXZAngleFromZAxis(const VEC3 *v, sint32 *out)
{
    FUNCTION_MARKER(0x800E0D14, "SCUS_942.40");
    out[0] = ratan2(((sint32)v->u[0]), ((sint32)v->u[2]));
    return 0;
}

static sint32 EGSGeometry_UnitVectorToRotationMatrix(const VEC3 *dir, sint32 twist, MATRIX *out)
{
    FUNCTION_MARKER(0x800E1088, "SCUS_942.40");
    VECTOR forward;
    if (!dir || !(dir->v[0] || dir->v[1] || dir->v[2]))
        return 1;
    forward.vx = dir->v[0];
    forward.vy = dir->v[1];
    forward.vz = dir->v[2];
    /* forward.pad is never read by the core or OuterProduct12 */
    rotation_basis_core(&forward, out->m);
    if (twist)
    {
        SVECTOR angles = {0, 0, (sint16)(0 - (uint32)twist), 0};
        /* private matrix pad is ignored by GTE vertex Z input */
        MATRIX rotation = {0};
        RotMatrixYXZ(&angles, &rotation);
        rotation.m[0][1] = (sint16) - ((uint16)rotation.m[0][1]);
        rotation.m[1][0] = (sint16) - ((uint16)rotation.m[1][0]);
        rotation.m[1][2] = (sint16) - ((uint16)rotation.m[1][2]);
        rotation.m[2][1] = (sint16) - ((uint16)rotation.m[2][1]);
        MATRIX left = {0};
        for (uint32 row = 0; row < 3; ++row)
        {
            for (uint32 column = 0; column < 3; ++column)
            {
                left.m[row][column] = out->m[row][column];
            }
        }
        MulMatrix0(&left, &rotation, out);
    }
    return 1;
}

static sint32 EGSGeometry_VectorToRotationMatrix(const VEC3 *v, sint32 twist, MATRIX *out)
{
    VEC3 n;
    FUNCTION_MARKER(0x800E1244, "SCUS_942.40");
    n.v[0] = v->u[0];
    n.v[1] = v->u[1];
    n.v[2] = v->u[2];
    GTEMath_VectorNormal(&n, &n);
    EGSGeometry_UnitVectorToRotationMatrix(&n, twist, out);
    return 1;
}

static sint32 EGSGeometry_RayToMatrix(const GEOMETRY_RAY *ray, sint32 twist, MATRIX *out)
{
    VEC3 n;
    FUNCTION_MARKER(0x800E1290, "SCUS_942.40");
    n.v[0] = ray->direction.u[0];
    n.v[1] = ray->direction.u[1];
    n.v[2] = ray->direction.u[2];
    GTEMath_VectorNormal(&n, &n);
    EGSGeometry_UnitVectorToRotationMatrix(&n, twist, out);
    out->t[0] = ray->origin.u[0];
    out->t[1] = ray->origin.u[1];
    out->t[2] = ray->origin.u[2];
    return 1;
}

static sint32 EGSGeometryINT_GetDistancePoint2Line(const VEC3 *point, const GEOMETRY_RAY *line, uint32 *out)
{
    FUNCTION_MARKER(0x800E03F8, "SCUS_942.40");
    VEC3 delta;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 left = point->u[axis];
        uint32 right = line->origin.u[axis];
        delta.u[axis] = left - right;
    }
    VEC3 normal;
    normal.v[0] = line->direction.u[0];
    normal.v[1] = line->direction.u[1];
    normal.v[2] = line->direction.u[2];
    GTEMath_VectorNormal(&normal, &normal);
    uint32 first_product = EGSMathFIXMul((sint32)delta.u[0], normal.v[0]);
    uint32 second_product = EGSMathFIXMul((sint32)delta.u[1], normal.v[1]);
    uint32 third_product = EGSMathFIXMul((sint32)delta.u[2], normal.v[2]);
    VEC3 offset;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        offset.u[axis] = EGSMathFIXMul(normal.v[axis], (sint32)(first_product + second_product + third_product));
    }
    VEC3 nearest;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        nearest.u[axis] = line->origin.u[axis] + offset.u[axis];
    }
    VEC3 residual;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        residual.u[axis] = point->u[axis] - nearest.u[axis];
    }
    sint32 length;
    EGSMath_VectorModulus(&residual, &length);
    out[0] = length;
    return 0;
}

sint32 EGSGeometryINT_VectorGetAngleFromXZPlane(const VEC3 *v, sint32 *out)
{
    FUNCTION_MARKER(0x800E0B8C, "SCUS_942.40");
    uint32 x = v->u[0];
    uint32 z = v->u[2];
    uint32 horizontal = SquareRoot0((sint32)(x * x + z * z));
    uint32 pitch = ratan2(((sint32)v->u[1]), (sint32)horizontal);
    *out = 0 - pitch;
    return 0;
}

static sint32 EGSGeometryINT_VectorToAngleYX(const VEC3 *v, VEC3 *out)
{
    FUNCTION_MARKER(0x800E0F90, "SCUS_942.40");
    out->v[1] = ratan2(((sint32)v->u[0]), ((sint32)v->u[2]));
    EGSGeometryINT_VectorGetAngleFromXZPlane(v, (out ? out->v : NULL));
    out->v[2] = 0;
    return 0;
}

sint32 EGSGeometryFIX_VectorGetAngleFromXZPlane(const VEC3 *v, uint32 *out)
{
    uint32 length;
    sint32 angle;
    FUNCTION_MARKER(0x800E0C00, "SCUS_942.40");
    EGSMathFIX_VectorGetXZComponent(v, &length);
    angle = ratan2((sint32)v->u[1], (sint32)length);
    *out = 0u - angle;
    return 0;
}

sint32 EGSGeometry_RotationMatrixToAngleYXZ(const uint16 rotation[9], VEC3 *out)
{
    FUNCTION_MARKER(0x800E0E88, "SCUS_942.40");
    VEC3 column0;
    VEC3 column2, angles;
    column0.v[0] = (sint16)rotation[0];
    column0.v[1] = (sint16)rotation[3];
    column0.v[2] = (sint16)rotation[6];
    column2.u[0] = (sint32)(sint16)rotation[2];
    column2.u[1] = (sint32)(sint16)rotation[5];
    column2.u[2] = (sint32)(sint16)rotation[8];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&column2, (out ? out->u : NULL));
    uint32 yaw;
    if (column2.u[0] || column2.u[2])
        yaw = ratan2((sint32)column2.u[0], (sint32)column2.u[2]);
    else
        yaw = 0;
    out->u[1] = yaw;
    angles.u[0] = out->u[0];
    angles.u[1] = out->u[1];
    angles.u[2] = 0;
    unorient(&column0, &angles, &column0);
    uint32 roll = ratan2(column0.v[1], column0.v[0]);
    out->u[2] = roll;
    return 0;
}

sint32 EGSGeometry_AngleToVectorYX(const VEC3 *angles, VEC3 *out)
{
    FUNCTION_MARKER(0x800E0FE8, "SCUS_942.40");
    SVECTOR rotation_angles;
    rotation_angles.vx = (sint16)(0 - angles->u[0]);
    rotation_angles.vy = (sint16)angles->u[1];
    rotation_angles.vz = (sint16)(0 - angles->u[2]);
    rotation_angles.pad = 0;
    MATRIX rotation;
    RotMatrixYXZ(&rotation_angles, &rotation);
    rotation.m[0][1] = (sint16) - ((uint16)rotation.m[0][1]);
    rotation.m[1][2] = (sint16) - ((uint16)rotation.m[1][2]);
    rotation.m[1][0] = (sint16) - ((uint16)rotation.m[1][0]);
    rotation.m[2][1] = (sint16) - ((uint16)rotation.m[2][1]);
    out->v[0] = rotation.m[0][2];
    out->v[1] = rotation.m[1][2];
    out->v[2] = rotation.m[2][2];
    return 0;
}

sint32 EGSGeometryINT_GetDistancePointToPoint(const VEC3 *p0, const VEC3 *p1, sint32 *out)
{
    FUNCTION_MARKER(0x800E0220, "SCUS_942.40");
    VEC3 delta;
    delta.u[0] = p0->v[0] - ((uint32)p1->v[0]);
    delta.u[1] = p0->v[1] - ((uint32)p1->v[1]);
    delta.u[2] = p0->v[2] - ((uint32)p1->v[2]);
    sint32 len;
    EGSMath_VectorModulus(&delta, &len);
    *out = len;
    return 0;
}

sint32 EGSGeometryINT_GetXZDistancePoint2Point(const VEC3 *p0, const VEC3 *p1, sint32 *len)
{
    FUNCTION_MARKER(0x800E027C, "SCUS_942.40");
    VEC3 delta;
    delta.u[0] = p0->u[0] - p1->u[0];
    delta.u[2] = p0->u[2] - p1->u[2];
    delta.u[1] = 0;
    EGSMath_VectorModulus(&delta, len);
    return 0;
}

static uint32 EGSGeometry_FlatDistance(uint32 dx, uint32 dz)
{
    if ((sint32)dx < 0)
        dx = 0 - dx;
    if ((sint32)dz < 0)
        dz = 0 - dz;
    uint32 sum = dx + dz;
    uint32 difference = dx - dz;
    sint32 half = (sint32)sum >> 1;
    sint32 quarter = (sint32)sum >> 2;
    if ((sint32)difference < 0)
        difference = dz - dx;
    if ((sint32)difference < half)
        sum -= quarter;
    else if ((sint32)((uint32)half + (uint32)quarter) >= (sint32)difference)
        sum -= (uint32)((sint32)sum >> 3);
    return sum;
}

uint32 EGSGeometry_GetFuzzyXZDistancePoint2Point(const VEC3 *p0, const VEC3 *p1, uint32 *out)
{
    FUNCTION_MARKER(0x800E02DC, "SCUS_942.40");
    out[0] = EGSGeometry_FlatDistance(p0->u[0] - p1->u[0], p0->u[2] - p1->u[2]);
    return 0;
}

static uint32 EGSGeometry_SpatialDistance(uint32 dx, uint32 dy, uint32 dz)
{
    if ((sint32)dx < 0)
        dx = 0 - dx;
    if ((sint32)dy < 0)
        dy = 0 - dy;
    if ((sint32)dz < 0)
        dz = 0 - dz;
    if ((sint32)dx < (sint32)dy)
    {
        uint32 tmp = dx;
        dx = dy;
        dy = tmp;
    }
    if ((sint32)dx < (sint32)dz)
    {
        uint32 tmp = dx;
        dx = dz;
        dz = tmp;
    }
    return dx + ((sint32)(dy + dz) >> 2);
}

sint32 EGSGeometry_GetFuzzyDistancePoint2Point(const VEC3 *p0, const VEC3 *p1, uint32 *out)
{
    FUNCTION_MARKER(0x800E0364, "SCUS_942.40");
    out[0] = EGSGeometry_SpatialDistance(p0->u[0] - p1->u[0], p0->u[1] - p1->u[1], p0->u[2] - p1->u[2]);
    return 0;
}

static sint32 EGSGeometry_VectorReverseRotateYXZ(const VEC4 *v, const VEC3 *angles, VEC4 *out)
{
    uint32 y, z;
    MATRIX rotation;
    FUNCTION_MARKER(0x800E0A8C, "SCUS_942.40");
    if (v->v[0] || v->v[1] || v->v[2])
    {
        inverse_orientation_matrix(angles->u[0], angles->u[1], angles->u[2], &rotation);
        EGSGeometry_ReverseTransformVector((v ? &v->xyz : NULL), &rotation, (out ? &out->xyz : NULL));
    }
    else
    {
        y = v->v[1];
        z = v->v[2];
        out->v[3] = ((uint32)v->v[3]);
        out->v[0] = ((uint32)v->v[0]);
        out->v[1] = y;
        out->v[2] = z;
    }
    return 0;
}

sint32 EGSGeometry_TransformPoint(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret)
{
    FUNCTION_MARKER(0x800E2274, "SCUS_942.40");
    MATRIX basis = *matrix;
    VECTOR v, t;
    v.vx = pos->v[0];
    v.vy = pos->v[1];
    v.vz = pos->v[2];
    ApplyMatrixLV(&basis, &v, &t);
    pos_ret->v[0] = t.vx;
    pos_ret->v[1] = t.vy;
    pos_ret->v[2] = t.vz;
    pos_ret->v[0] = ((uint32)pos_ret->v[0]) + ((uint32)matrix->t[0]);
    pos_ret->v[1] = ((uint32)pos_ret->v[1]) + ((uint32)matrix->t[1]);
    pos_ret->v[2] = ((uint32)pos_ret->v[2]) + ((uint32)matrix->t[2]);
    return 0;
}

static sint32 EGSGeometry_ReverseTransformPoint(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret)
{
    FUNCTION_MARKER(0x800E22F0, "SCUS_942.40");
    EGSMath_VectorApplyReverseMatrix(pos, matrix, pos_ret);
    return 0;
}

sint32 EGSGeometry_TransformVector(const VEC3 *vector, const MATRIX *matrix, VEC3 *vector_ret)
{
    FUNCTION_MARKER(0x800E2310, "SCUS_942.40");
    VECTOR v, t;
    v.vx = vector->v[0];
    v.vy = vector->v[1];
    v.vz = vector->v[2];
    ApplyMatrixLV((MATRIX *)matrix, &v, &t);
    vector_ret->v[0] = t.vx;
    vector_ret->v[1] = t.vy;
    vector_ret->v[2] = t.vz;
    return 0;
}

sint32 EGSGeometry_ReverseTransformVector(const VEC3 *vector, const MATRIX *matrix, VEC3 *vector_ret)
{
    FUNCTION_MARKER(0x800E2338, "SCUS_942.40");
    VECTOR v, t;
    v.vx = vector->v[0];
    v.vy = vector->v[1];
    v.vz = vector->v[2];
    ApplyTransposeMatrixLV((MATRIX *)matrix, &v, &t);
    vector_ret->v[0] = t.vx;
    vector_ret->v[1] = t.vy;
    vector_ret->v[2] = t.vz;
    return 0;
}

static sint32 EGSGeometry_TransformSegment(const VECTOR seg[2], const MATRIX *matrix, VECTOR seg_ret[2])
{
    FUNCTION_MARKER(0x800E2360, "SCUS_942.40");
    geometry_apply_matrix(matrix, &seg[0], &seg_ret[0]);
    seg_ret[0].vx = (uint32)seg_ret[0].vx + (uint32)matrix->t[0];
    seg_ret[0].vy = (uint32)seg_ret[0].vy + (uint32)matrix->t[1];
    seg_ret[0].vz = (uint32)seg_ret[0].vz + (uint32)matrix->t[2];
    geometry_apply_matrix(matrix, &seg[1], &seg_ret[1]);
    return 0;
}

static sint32 EGSGeometry_ReverseTransformSegment(const VECTOR seg[2], const MATRIX *matrix, VECTOR seg_ret[2])
{
    FUNCTION_MARKER(0x800E23EC, "SCUS_942.40");
    MATRIX inverse = {0};
    EGSMath_MatrixInvert(matrix, &inverse);
    geometry_apply_matrix(&inverse, &seg[0], &seg_ret[0]);
    seg_ret[0].vx = (uint32)seg_ret[0].vx + (uint32)inverse.t[0];
    seg_ret[0].vy = (uint32)seg_ret[0].vy + (uint32)inverse.t[1];
    seg_ret[0].vz = (uint32)seg_ret[0].vz + (uint32)inverse.t[2];
    geometry_apply_matrix(&inverse, &seg[1], &seg_ret[1]);
    return 1;
}

static sint32 EGSGeometry_TransformLine(const VECTOR line[2], const MATRIX *matrix, VECTOR line_ret[2])
{
    FUNCTION_MARKER(0x800E247C, "SCUS_942.40");
    geometry_apply_matrix(matrix, &line[0], &line_ret[0]);
    line_ret[0].vx = (uint32)line_ret[0].vx + (uint32)matrix->t[0];
    line_ret[0].vy = (uint32)line_ret[0].vy + (uint32)matrix->t[1];
    line_ret[0].vz = (uint32)line_ret[0].vz + (uint32)matrix->t[2];
    geometry_apply_matrix(matrix, &line[1], &line_ret[1]);
    return 0;
}

static sint32 EGSGeometry_ReverseTransformLine(const VECTOR ray[2], const MATRIX *matrix, VECTOR ray_ret[2])
{
    FUNCTION_MARKER(0x800E2508, "SCUS_942.40");
    EGSGeometry_ReverseTransformSegment(ray, matrix, ray_ret);
    return 0;
}

sint32 EGSGeometry_TransformRay(const VECTOR ray[2], const MATRIX *matrix, VECTOR ray_ret[2])
{
    FUNCTION_MARKER(0x800E2528, "SCUS_942.40");
    geometry_apply_matrix(matrix, &ray[0], &ray_ret[0]);
    ray_ret[0].vx = (uint32)ray_ret[0].vx + (uint32)matrix->t[0];
    ray_ret[0].vy = (uint32)ray_ret[0].vy + (uint32)matrix->t[1];
    ray_ret[0].vz = (uint32)ray_ret[0].vz + (uint32)matrix->t[2];
    geometry_apply_matrix(matrix, &ray[1], &ray_ret[1]);
    return 0;
}

static sint32 EGSGeometry_ReverseTransformRay(const VECTOR line[2], const MATRIX *matrix, VECTOR line_ret[2])
{
    FUNCTION_MARKER(0x800E25B4, "SCUS_942.40");
    EGSGeometry_ReverseTransformSegment(line, matrix, line_ret);
    return 0;
}
