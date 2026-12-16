#ifndef GEOMETRY_H
#define GEOMETRY_H

#include "common.h"
#include "psx.h"
#include "egsmath.h"

#include "xport.h"

typedef struct
{
    VEC3 origin;
    VEC3 normal;
} GEOMETRY_PLANE;

typedef struct
{
    uint32 vertex_count;
    VEC3 vertices[4];
    VEC3 normal;
    uint8 normalized;
} GEOMETRY_FACE;

typedef struct
{
    VEC3 origin;
    VEC3 direction;
} GEOMETRY_RAY;

sint32 EGSGeometryINT_PointProjectOnFacePlaneAlongY(const VEC3 *point, const VEC3 *vertices, uint8 *valid_ret, sint32 *height_ret);
sint32 EGSGeometry_VectorRotateYXZ(const VEC3 *vector, const VEC3 *angles, VEC3 *vector_ret);
sint32 EGSGeometryINT_PointProjectOnPlaneAlongY(const VEC3 *point, const VEC4 plane[2], uint8 *valid_ret, uint32 *height_ret);
sint32 EGSGeometry_GetBoundingBox(const VEC4 *vertices, sint32 count, VEC4 bounds[2]);
sint32 EGSGeometry_GetBoxPoints(const VEC4 bounds[2], VEC3S *points, const MATRIX *matrix);
sint32 EGSGeometry_IsIntersectXZPoint2UnrotBox(const VEC3 *point, const VEC4 bounds[2], sint32 margin, uint8 *inside_ret);
sint32 EGSGeometry_GetIntersectRaySegment2UnrotBox(const VECTOR motion[2], const VEC4 bounds[2], sint32 margin, uint8 *hit_ret, VEC3 *pos_ret, VEC3 *n_ret);
sint32 EGSGeometry_AngleInterpolate(sint32 cur, sint32 target, sint32 rate, uint32 mode, sint32 *step_ret, sint32 *remaining_ret);
sint32 EGSGeometryINT_VectorGetAngleFromXZPlane(const VEC3 *v, sint32 *out);
sint32 EGSGeometryFIX_VectorGetAngleFromXZPlane(const VEC3 *v, uint32 *out);
sint32 EGSGeometry_RotationMatrixToAngleYXZ(const uint16 rotation[9], VEC3 *out);
sint32 EGSGeometry_AngleToVectorYX(const VEC3 *angles, VEC3 *out);
sint32 EGSGeometryINT_GetDistancePointToPoint(const VEC3 *p0, const VEC3 *p1, sint32 *out);
sint32 EGSGeometryINT_GetXZDistancePoint2Point(const VEC3 *p0, const VEC3 *p1, sint32 *len);
uint32 EGSGeometry_GetFuzzyXZDistancePoint2Point(const VEC3 *p0, const VEC3 *p1, uint32 *out);
sint32 EGSGeometry_GetFuzzyDistancePoint2Point(const VEC3 *p0, const VEC3 *p1, uint32 *out);

sint32 EGSGeometry_TransformPoint(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret);
sint32 EGSGeometry_TransformVector(const VEC3 *vector, const MATRIX *matrix, VEC3 *vector_ret);
sint32 EGSGeometry_ReverseTransformVector(const VEC3 *vector, const MATRIX *matrix, VEC3 *vector_ret);
sint32 EGSGeometry_TransformRay(const VECTOR ray[2], const MATRIX *matrix, VECTOR ray_ret[2]);

#endif
