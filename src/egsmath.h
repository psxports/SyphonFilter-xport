#ifndef EGSMATH_H
#define EGSMATH_H

#include "common.h"
#include "psx.h"

typedef struct
{
    uint32 denominator;
    uint32 numerator;
} GEOMETRY_RATIO;

uint32 EGSMath_SquareRoot0(uint32 value);
sint32 EGSMathFIX_ValueSquareRoot(sint32 value, uint32 *out);
sint32 EGSMath_ValueTan(sint32 angle, sint32 *out);
sint32 EGSMathFIXMul(sint32 left, sint32 right);
sint32 EGSMathFIXDiv(sint32 numerator, sint32 denominator);

sint32 EGSMath_ValueModulus(sint32 operand, sint32 period, sint32 *remainder_ret);
uint32 EGSMath_VectorScaleDownByPowerOf2(const VEC3 *vector, uint32 shift, VEC3 *vector_ret);
sint32 geometry_vector_metric(const VEC3 *vector, uint32 *metric_ret);
sint32 EGSMath_MatrixInvert(const MATRIX *src, MATRIX *matrix_ret);
sint32 EGSMathINT_SolveLinear2VectorEquationForParameters(const uint32 eq[3][4], GEOMETRY_RATIO params[2]);
uint32 EGSMathINT_SolveLinear3VectorEquationForParameters(const uint32 eq[4][4], GEOMETRY_RATIO params[3]);
sint32 EGSMath_VectorINTtoFIX(const VEC3 *vector, VEC3 *vector_ret);
void vector_cross_fixed(const VEC3 *lhs, const VEC3 *rhs, VEC3 *out);
void vector_cross_integer(const VEC3 *lhs, const VEC3 *rhs, VEC3 *out);
sint32 EGSMath_VectorModulus(const VEC3 *v, sint32 *out);
uint32 EGSMathFIX_VectorScaleToLength(const VEC3 *v, sint32 scale, VEC3 *out);
sint32 EGSMathFIX_VectorClipToLength(const VEC4 *v, sint32 limit, VEC4 *out);
sint32 EGSMath_VectorNegate(const VEC3 *src, VEC3 *out);
sint32 reject(const VEC3 *v, const VEC3 *axis, VEC3 *out);
sint32 EGSMathFIX_VectorScaleForMultiplication(const VEC3 *src, VEC3 *out);
sint32 EGSMathFIX_VectorGetYZComponent(const VEC3 *v, uint32 *len);
sint32 EGSMathFIX_VectorGetXZComponent(const VEC3 *v, uint32 *out);
sint32 rotation_basis_core(VECTOR *forward, sint16 out[3][3]);
sint32 basis(const VEC3 *dir, sint16 out[3][3]);
sint32 GTEMath_VectorNormal(const VEC3 *src, VEC3 *out);
sint32 LOSVectorNormal(const VEC3 *src, VEC3 *out);
void inverse_orientation_matrix(uint32 pitch, uint32 yaw, uint32 roll, MATRIX *matrix);
void unorient(const VEC3 *v, const VEC3 *angles, VEC3 *out);
sint32 GameSysFuzzyMathXZDistance(const VEC3 *p0, const VEC3 *p1);
uint32 FuzzyXZDistancePoint2Point(const VEC3 *p0, const VEC3 *p1);
sint32 GameSysFuzzyDistPt2Pt(const VEC3 *p0, const VEC3 *p1);
void azimuth(const VEC3 *v, sint32 *heading);

void geometry_apply_matrix(const MATRIX *matrix, const VECTOR *vector, VECTOR *vector_ret);

sint32 EGSMath_VectorApplyReverseMatrix(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret);

#endif
