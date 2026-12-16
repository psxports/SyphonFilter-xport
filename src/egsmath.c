#include "game.h"
#include "egsmath.h"

/* signed-input square-root coefficients from MAIN 8010fb38 */
static const sint16 square_root_negative_coefficients[192] = {
    3636, 3639, 3642, 3644, 3647, 3650, 3653, 3656, 3659, 3661, 3664, 3667, 3670, 3673, 3675, 3678, 3681, 3684, 3686, 3689, 3692, 3695, 3697, 3700, 3703, 3705, 3708, 3711, 3713, 3716, 3719, 3721, 3724, 3727, 3729, 3732, 3734, 3737, 3739, 3742, 3745, 3747, 3750, 3752, 3755, 3757, 3760, 3762, 3765, 3767, 3770, 3772, 3775, 3777, 3779, 3782, 3784, 3787, 3789, 3791, 3794, 3796, 3798, 3801, 3803, 3805, 3808, 3810, 3812, 3815, 3817, 3819, 3822, 3824, 3826, 3828, 3831, 3833, 3835, 3837, 3839, 3842, 3844, 3846, 3848, 3850, 3852, 3854, 3857, 3859, 3861, 3863, 3865, 3867, 3869, 3871,
    3873, 3875, 3877, 3879, 3881, 3883, 3885, 3887, 3889, 3891, 3893, 3895, 3897, 3899, 3901, 3903, 3905, 3907, 3909, 3910, 3912, 3914, 3916, 3918, 3920, 3921, 3923, 3925, 3927, 3929, 3930, 3932, 3934, 3936, 3937, 3939, 3941, 3943, 3944, 3946, 3948, 3949, 3951, 3953, 3954, 3956, 3958, 3959, 3961, 3962, 3964, 3965, 3967, 3969, 3970, 3972, 3973, 3975, 3976, 3978, 3979, 3981, 3982, 3984, 3985, 3987, 3988, 3989, 3991, 3992, 3994, 3995, 3996, 3998, 3999, 4001, 4002, 4003, 4005, 4006, 4007, 4008, 4010, 4011, 4012, 4014, 4015, 4016, 4017, 4019, 4020, 4021, 4022, 4023, 4024, 4026,
};

uint32 EGSMath_SquareRoot0(uint32 value)
{
    return SquareRoot0WithNegativeTable(value, square_root_negative_coefficients);
}

sint32 EGSMathFIX_ValueSquareRoot(sint32 value, uint32 *out)
{
    FUNCTION_MARKER(0x800D9374, "SCUS_942.40");
    uint32 root = SquareRoot12(value);
    *out = root;
    return 0;
}

static sint32 EGSMathINT_ValueSquareRoot(sint32 value, uint32 *out)
{
    FUNCTION_MARKER(0x800D93A4, "SCUS_942.40");
    uint32 root = SquareRoot0(value);
    *out = root;
    return 0;
}

static sint32 EGSMath_ValueArctan(sint32 y, sint32 x, sint32 *out)
{
    FUNCTION_MARKER(0x800D93D4, "SCUS_942.40");
    sint32 angle = ratan2(y, x);
    *out = angle;
    return 0;
}

static sint32 EGSMath_ValueSin(sint32 angle, sint32 *out)
{
    FUNCTION_MARKER(0x800D9404, "SCUS_942.40");
    sint32 s = rsin(angle);
    *out = s;
    return 0;
}

static sint32 EGSMath_ValueCos(sint32 angle, sint32 *out)
{
    FUNCTION_MARKER(0x800D9434, "SCUS_942.40");
    sint32 c = rcos(angle);
    *out = c;
    return 0;
}

sint32 EGSMath_ValueTan(sint32 angle, sint32 *out)
{
    FUNCTION_MARKER(0x800D9464, "SCUS_942.40");
    sint32 s = rsin(angle);
    sint32 c = rcos(angle);
    if (!c)
    {
        *out = 0;
        return 7;
    }
    sint32 tangent = EGSMathFIXDiv(s, c);
    *out = tangent;
    return 0;
}

sint32 EGSMathFIXMul(sint32 left, sint32 right)
{
    sint64 product = (sint64)left * right;
    uint32 magnitude;
    FUNCTION_MARKER(0x800C6D4C, "SCUS_942.40");
    if (product >= 0)
        return (uint32)((uint64)product >> 12);
    magnitude = (uint32)((0ull - product) >> 12);
    if (magnitude == 0x80000000)
        arithmetic_fault(0x800C6D4C, 0x800C6D8C);
    return 0 - magnitude;
}

sint32 EGSMathFIXDiv(sint32 numerator, sint32 denominator)
{
    FUNCTION_MARKER(0x800C6D90, "SCUS_942.40");
    uint32 quotient;
    sint32 negative = numerator < 0 != denominator < 0;
    if (!denominator)
        quotient = 0x7FFFFFFF;
    else
    {
        if (numerator == -2147483647 - 1)
            arithmetic_fault(0x800C6D90, 0x800C6DB0);
        uint32 magnitude = numerator < 0 ? -numerator : numerator;
        if (denominator == -2147483647 - 1)
            arithmetic_fault(0x800C6D90, 0x800C6DBC);
        uint32 divisor = denominator < 0 ? -denominator : denominator;
        quotient = (magnitude << 12) / divisor;
        uint32 high = magnitude >> 20;
        if (high)
            quotient += (high << 1) * (0x80000000 / divisor);
    }
    if (negative)
    {
        if (quotient == 0x80000000)
            arithmetic_fault(0x800C6D90, 0x800C6E18);
        quotient = 0 - quotient;
    }
    return quotient;
}

static const VEC4 geometry_upright_axis = {
    .u = {0, 4096, 0, 0}
};

static const VEC4 vector_metric_seed = {
    .u = {0, 0, 0, 0}
};

static const sint16 normalization_coefficients[256] = {
    7419, 7437, 7454, 7472, 7489, 7507, 7524, 7542, 7559, 7576, 7594, 7611, 7628, 7645, 7662, 7680, 7697, 7714, 7731, 7747, 7764, 7781, 7798, 7815, 7832, 7848, 7865, 7882, 7898, 7915, 7931, 7948, 7964, 7981, 7997, 8014, 8030, 8046, 8062, 8079, 8095, 8111, 8127, 8143, 8159, 8175, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    4096, 4064, 4033, 4003, 3973, 3944, 3916, 3888, 3861, 3835, 3809, 3783, 3758, 3734, 3710, 3686, 3663, 3640, 3618, 3596, 3575, 3554, 3533, 3513, 3493, 3473, 3454, 3435, 3416, 3397, 3379, 3361, 3344, 3327, 3310, 3293, 3276, 3260, 3244, 3228, 3213, 3197, 3182, 3167, 3153, 3138, 3124, 3110, 3096, 3082, 3069, 3055, 3042, 3029, 3016, 3003, 2991, 2978, 2966, 2954, 2942, 2930, 2919, 2907,
    2896, 2885, 2873, 2862, 2852, 2841, 2830, 2820, 2809, 2799, 2789, 2779, 2769, 2759, 2749, 2740, 2730, 2721, 2711, 2702, 2693, 2684, 2675, 2666, 2657, 2649, 2640, 2631, 2623, 2615, 2606, 2598, 2590, 2582, 2574, 2566, 2558, 2550, 2543, 2535, 2528, 2520, 2513, 2505, 2498, 2491, 2484, 2477, 2469, 2462, 2456, 2449, 2442, 2435, 2428, 2422, 2415, 2409, 2402, 2396, 2389, 2383, 2377, 2371, 2364, 2358, 2352, 2346, 2340, 2334, 2328, 2322, 2317, 2311, 2305, 2299, 2294, 2288, 2283, 2277, 2272, 2266, 2261, 2255, 2250, 2245, 2239, 2234, 2229, 2224, 2219, 2214, 2209, 2204, 2199, 2194, 2189, 2184, 2179, 2174, 2170, 2165, 2160, 2155, 2151, 2146, 2142, 2137, 2133, 2128, 2124, 2119, 2115, 2110, 2106, 2102, 2097, 2093, 2089, 2084, 2080, 2076, 2072, 2068, 2064, 2060, 2056, 2052,
};

static uint32 vector_shift_component(uint32 value, uint32 shift);
static uint32 scalar_reduction_shift(sint32 value);
static sint32 EGSMathINT_ValueGetScaleForMultiplication(sint32 value, uint32 *shift_ret);
static sint32 geometry_transform_point_upright(const VEC3 *pos, const MATRIX *src, VEC3 *pos_ret);
void geometry_apply_matrix(const MATRIX *matrix, const VECTOR *vector, VECTOR *vector_ret);
static sint32 EGSMath_VectorApplyRotationMatrix(const MATRIX *matrix, const MATRIX *ref, VECTOR *vector_ret, const VECTOR *vector);
static sint32 EGSMath_VectorApplyReverseRotationMatrix(const MATRIX *matrix, const MATRIX *ref, VECTOR *vector_ret, const VECTOR *vector);
static sint32 EGSMath_VectorApplyMatrix(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret);
sint32 EGSMath_VectorApplyReverseMatrix(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret);
static sint32 geometry_linear_magnitude(uint32 value);
static sint32 geometry_linear_maximum(const uint32 *coeffs, uint32 count);
static uint32 geometry_linear_shift(uint32 value, uint32 shift);
static sint32 EGSMathINT_Solve2LinearEquationsIn2Unknowns(const uint32 eq[6], GEOMETRY_RATIO params[2]);
static sint32 EGSMathINT_Solve3LinearEquationsIn3Unknowns(const uint32 eq[3][4], GEOMETRY_RATIO solution[3]);
static void SetDQA(sint32 dqa);
static void SetDQB(uint32 dqb);
static void psyq_SetFarColor(uint32 r, uint32 g, uint32 b);
static void psyq_SetGeomScreen(sint32 distance);
static sint32 psyq_ReadGeomScreen(void);
static void vector_cross_values(const VEC3 *lhs, const VEC3 *rhs, uint32 fractional, VECTOR *result);
static sint32 vector_abs_bits(sint32 value);
static sint32 vector_length_value(const VEC3 *v);
static sint32 EGSMathINT_VectorScaleToLength(const VEC3 *v, sint32 scale, VEC3 *out);
static sint32 EGSMathINT_VectorClipToLength(const VEC4 *v, sint32 limit, VEC4 *out);
static sint32 EGSMathINT_VectorGetXZComponent(const VEC3 *v, uint32 *out);
static sint32 EGSMathINT_VectorGetXYComponent(const VEC3 *v, uint32 *out);
static sint32 EGSMathFIX_VectorGetXYComponent(const VEC3 *v, uint32 *len);
static sint32 EGSMathINT_VectorGetYZComponent(const VEC3 *v, uint32 *out);
static sint32 normalize_components(sint32 x, sint32 y, sint32 z, VEC3 *out, uint32 original_entry);
static sint32 planar_distance_components(uint32 x0, uint32 x1, uint32 z0, uint32 z1);
static uint32 render_planar_distance_core(uint32 x0, uint32 x1, uint32 z0, uint32 z1);
static sint32 GameSysGetYRotationFromZ(const VEC3 *dir, sint32 *angle);

sint32 EGSMath_ValueModulus(sint32 operand, sint32 period, sint32 *remainder_ret)
{
    FUNCTION_MARKER(0x800D92F0, "SCUS_942.40");
    *remainder_ret = operand;
    if (!period)
        return 1;
    if (operand < 0)
        *remainder_ret = (uint32)operand + (uint32)period;
    else if (operand >= period)
        *remainder_ret = (uint32)operand - (uint32)period;
    sint32 remainder = *remainder_ret;
    if (remainder < 0 || remainder >= period)
    {
        if (period == -1 && remainder == (sint32)0x80000000)
            xport_mips_break(6);
        *remainder_ret = remainder % period;
    }
    return 0;
}

static uint32 vector_shift_component(uint32 value, uint32 shift)
{
    shift &= 31;
    if ((sint32)value < 0)
    {
        value = 0 - value;
        return 0u - ((sint32)value >> shift);
    }
    return (sint32)value >> shift;
}

uint32 EGSMath_VectorScaleDownByPowerOf2(const VEC3 *vector, uint32 shift, VEC3 *vector_ret)
{
    uint32 axis, coord;
    FUNCTION_MARKER(0x800D9C10, "SCUS_942.40");
    for (axis = 0; axis < 3; ++axis)
    {
        coord = vector->v[axis];
        vector_ret->v[axis] = vector_shift_component(coord, shift);
    }
    return 0;
}

static uint32 scalar_reduction_shift(sint32 value)
{
    if (value < 0)
        value = 0 - (uint32)value;
    if (value <= 0x4000)
        return 0;
    if (value <= 0x40000)
        return 4;
    if (value <= 0x400000)
        return 8;
    if (value <= 0x4000000)
        return 12;
    return 17;
}

static sint32 EGSMathINT_ValueGetScaleForMultiplication(sint32 value, uint32 *shift_ret)
{
    FUNCTION_MARKER(0x800DA5C0, "SCUS_942.40");
    *shift_ret = scalar_reduction_shift(value);
    return 0;
}

static sint32 geometry_transform_point_upright(const VEC3 *pos, const MATRIX *src, VEC3 *pos_ret)
{
    FUNCTION_MARKER(0x80019B94, "SCUS_942.40");
    const MATRIX *matrix = src;
    uint32 up_x = geometry_upright_axis.u[0];
    uint32 up_y = geometry_upright_axis.u[1];
    uint32 up_z = geometry_upright_axis.u[2];
    uint16 coeffs[9];
    MATRIX basis = {0};
    VEC3 dir;
    VEC3 translation;
    uint32 z, idx;
    (void)geometry_upright_axis.u[3];
    for (idx = 0; idx < 9; ++idx)
    {
        coeffs[idx] = matrix->m[idx / 3][idx % 3];
    }
    dir.v[0] = (sint16)coeffs[2];
    dir.v[1] = (sint16)(uint16)-coeffs[5];
    dir.v[2] = (sint16)coeffs[8];
    if (dir.v[1])
    {
        dir.v[1] = 0;
        GTEMath_VectorNormal(&dir, &dir);
    }
    basis.m[0][0] = dir.v[2];
    basis.m[0][1] = up_x;
    basis.m[0][2] = dir.v[0];
    basis.m[1][0] = 0;
    basis.m[1][1] = up_y;
    basis.m[1][2] = dir.v[1];
    basis.m[2][0] = 0 - (uint32)dir.v[0];
    basis.m[2][1] = up_z;
    basis.m[2][2] = dir.v[2];
    translation.u[0] = matrix->t[0];
    translation.u[1] = matrix->t[1];
    translation.u[2] = matrix->t[2];
    translation.u[1] = 0 - translation.u[1];
    EGSGeometry_TransformVector(pos, &basis, pos_ret);
    pos_ret->v[0] += translation.u[0];
    pos_ret->v[1] += translation.u[1];
    z = pos_ret->v[2] + translation.u[2];
    pos_ret->v[2] = z;
    return (sint32)z;
}

sint32 geometry_vector_metric(const VEC3 *vector, uint32 *metric_ret)
{
    FUNCTION_MARKER(0x800D9738, "SCUS_942.40");
    sint32 x = vector->u[0];
    if (x < 0)
        x = 0 - (uint32)x;
    sint32 y = vector->u[1];
    sint32 z = vector->u[2];
    if (y < 0)
        y = 0 - (uint32)y;
    if (z < 0)
        z = 0 - (uint32)z;
    if (x < y)
    {
        sint32 prev = x;
        x = y;
        y = prev;
    }
    if (x < z)
    {
        sint32 prev = x;
        x = z;
        z = prev;
    }
    sint32 quarter = (sint32)((uint32)y + (uint32)z) >> 2;
    *metric_ret = x + (uint32)quarter;
    return 1;
}

void geometry_apply_matrix(const MATRIX *matrix, const VECTOR *vector, VECTOR *vector_ret)
{
    VECTOR t;
    ApplyMatrixLV((MATRIX *)matrix, (VECTOR *)vector, &t);
    vector_ret->vx = t.vx;
    vector_ret->vy = t.vy;
    vector_ret->vz = t.vz;
}

static sint32 EGSMath_VectorApplyRotationMatrix(const MATRIX *matrix, const MATRIX *ref, VECTOR *vector_ret, const VECTOR *vector)
{
    FUNCTION_MARKER(0x800D9EA8, "SCUS_942.40");
    bool same_rot = true;
    for (uint32 idx = 0; idx < 4; ++idx)
    {
        uint32 coeff = 2 * idx;
        if (((uint16)matrix->m[coeff / 3][coeff % 3] | (uint32)(uint16)matrix->m[(coeff + 1) / 3][(coeff + 1) % 3] << 16) != ((uint16)ref->m[coeff / 3][coeff % 3] | (uint32)(uint16)ref->m[(coeff + 1) / 3][(coeff + 1) % 3] << 16))
        {
            same_rot = false;
            break;
        }
    }
    if (same_rot)
        same_rot = matrix->m[2][2] == ref->m[2][2];
    if (same_rot)
    {
        VECTOR copy = *vector;
        *vector_ret = copy;
    }
    else
        geometry_apply_matrix(matrix, vector, vector_ret);
    return 0;
}

static sint32 EGSMath_VectorApplyReverseRotationMatrix(const MATRIX *matrix, const MATRIX *ref, VECTOR *vector_ret, const VECTOR *vector)
{
    FUNCTION_MARKER(0x800D9F5C, "SCUS_942.40");
    bool same_rot = true;
    for (uint32 idx = 0; idx < 4; ++idx)
    {
        uint32 coeff = 2 * idx;
        if (((uint16)matrix->m[coeff / 3][coeff % 3] | (uint32)(uint16)matrix->m[(coeff + 1) / 3][(coeff + 1) % 3] << 16) != ((uint16)ref->m[coeff / 3][coeff % 3] | (uint32)(uint16)ref->m[(coeff + 1) / 3][(coeff + 1) % 3] << 16))
        {
            same_rot = false;
            break;
        }
    }
    if (same_rot)
        same_rot = matrix->m[2][2] == ref->m[2][2];
    if (same_rot)
    {
        VECTOR copy = *vector;
        *vector_ret = copy;
    }
    else
    {
        VECTOR t;
        ApplyTransposeMatrixLV((MATRIX *)matrix, (VECTOR *)vector, &t);
        vector_ret->vx = t.vx;
        vector_ret->vy = t.vy;
        vector_ret->vz = t.vz;
    }
    return 0;
}

static sint32 EGSMath_VectorApplyMatrix(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret)
{
    FUNCTION_MARKER(0x800DA004, "SCUS_942.40");
    VECTOR v, t;
    v.vx = pos->v[0];
    v.vy = pos->v[1];
    v.vz = pos->v[2];
    ApplyMatrixLV((MATRIX *)matrix, &v, &t);
    pos_ret->v[0] = t.vx;
    pos_ret->v[1] = t.vy;
    pos_ret->v[2] = t.vz;
    pos_ret->v[0] = ((uint32)pos_ret->v[0]) + ((uint32)matrix->t[0]);
    pos_ret->v[1] = ((uint32)pos_ret->v[1]) + ((uint32)matrix->t[1]);
    pos_ret->v[2] = ((uint32)pos_ret->v[2]) + ((uint32)matrix->t[2]);
    return 0;
}

sint32 EGSMath_VectorApplyReverseMatrix(const VEC3 *pos, const MATRIX *matrix, VEC3 *pos_ret)
{
    FUNCTION_MARKER(0x800DA080, "SCUS_942.40");
    MATRIX inverse;
    ((uint8 *)&inverse)[18] = 0;
    ((uint8 *)&inverse)[19] = 0;
    EGSMath_MatrixInvert(matrix, &inverse);
    VECTOR v, t;
    v.vx = pos->v[0];
    v.vy = pos->v[1];
    v.vz = pos->v[2];
    ApplyMatrixLV(&inverse, &v, &t);
    pos_ret->v[0] = t.vx;
    pos_ret->v[1] = t.vy;
    pos_ret->v[2] = t.vz;
    pos_ret->v[0] = ((uint32)pos_ret->v[0]) + (uint32)inverse.t[0];
    pos_ret->v[1] = ((uint32)pos_ret->v[1]) + (uint32)inverse.t[1];
    pos_ret->v[2] = ((uint32)pos_ret->v[2]) + (uint32)inverse.t[2];
    return 0;
}

sint32 EGSMath_MatrixInvert(const MATRIX *src, MATRIX *matrix_ret)
{
    FUNCTION_MARKER(0x800DA474, "SCUS_942.40");
    TransposeMatrix((MATRIX *)src, matrix_ret);
    matrix_ret->t[0] = src->t[0];
    matrix_ret->t[1] = src->t[1];
    matrix_ret->t[2] = src->t[2];
    VECTOR translation;
    translation.vx = 0u - src->t[0];
    translation.vy = 0u - src->t[1];
    translation.vz = 0u - src->t[2];
    MATRIX basis;
    memcpy(basis.m, matrix_ret->m, sizeof(basis.m));
    ((uint8 *)&basis)[18] = 0;
    ((uint8 *)&basis)[19] = 0;
    ApplyMatrixLV(&basis, &translation, &translation);
    matrix_ret->t[0] = translation.vx;
    matrix_ret->t[1] = translation.vy;
    matrix_ret->t[2] = translation.vz;
    return 0;
}

static sint32 geometry_linear_magnitude(uint32 value)
{
    return (sint32)((sint32)value < 0 ? 0 - value : value);
}

static sint32 geometry_linear_maximum(const uint32 *coeffs, uint32 count)
{
    sint32 max = geometry_linear_magnitude(coeffs[0]);
    uint32 idx;
    for (idx = 1; idx < count; ++idx)
    {
        sint32 mag = geometry_linear_magnitude(coeffs[idx]);
        if (mag > max)
            max = mag;
    }
    return max;
}

static uint32 geometry_linear_shift(uint32 value, uint32 shift)
{
    shift &= 31;
    if ((sint32)value < 0)
        return 0u - ((sint32)(0 - value) >> shift);
    return (uint32)((sint32)value >> shift);
}

static sint32 EGSMathINT_Solve2LinearEquationsIn2Unknowns(const uint32 eq[6], GEOMETRY_RATIO params[2])
{
    FUNCTION_MARKER(0x800DA52C, "SCUS_942.40");
    uint32 den = eq[1] * eq[3] - eq[4] * eq[0];
    uint32 x_num = eq[5] * eq[1] - eq[2] * eq[4];
    uint32 y_num = eq[2] * eq[3] - eq[5] * eq[0];
    params[1].denominator = den;
    params[0].denominator = den;
    params[0].numerator = x_num;
    sint32 singular = params[0].denominator == 0;
    params[1].numerator = y_num;
    return singular;
}

static sint32 EGSMathINT_Solve3LinearEquationsIn3Unknowns(const uint32 eq[3][4], GEOMETRY_RATIO solution[3])
{
    FUNCTION_MARKER(0x800DA628, "SCUS_942.40");
    uint32 row, perm, r1 = 0, r2 = 0, r0 = 0, next, prev;
    /* rows contain x, y, z coefficients followed by the right side */
    uint32 row0[4], row1[4], row2[4], minors[6];
    uint32 z_eq[2], yz[3], shift, idx, den, rhs, cz;
    for (row = 0; row < 3; ++row)
    {
        r0 = row;
        next = row + 1 < 3 ? row + 1 : 0;
        prev = next + 1 < 3 ? next + 1 : 0;
        for (perm = 0; perm < 2; ++perm)
        {
            r1 = perm ? prev : next;
            r2 = perm ? next : prev;
            if (eq[row][0] && eq[r1][1] && eq[r2][2])
                break;
        }
        if (eq[r0][0] && eq[r1][1] && eq[r2][2])
            break;
    }
    const uint32 *src0 = eq[r0];
    const uint32 *src1 = eq[r1];
    const uint32 *src2 = eq[r2];
    row1[0] = src1[0];
    row0[1] = src0[1];
    row1[1] = src1[1];
    row0[0] = src0[0];
    row0[2] = src0[2];
    row1[2] = src1[2];
    row0[3] = src0[3];
    row1[3] = src1[3];
    row2[0] = src2[0];
    row2[1] = src2[1];
    row2[2] = src2[2];
    row2[3] = src2[3];
    minors[0] = row0[1] * row1[0] - row0[0] * row1[1];
    minors[1] = row0[2] * row1[0] - row0[0] * row1[2];
    minors[2] = row0[3] * row1[0] - row0[0] * row1[3];
    minors[3] = row0[1] * row2[0] - row0[0] * row2[1];
    minors[4] = row0[2] * row2[0] - row0[0] * row2[2];
    minors[5] = row0[3] * row2[0] - row0[0] * row2[3];
    shift = scalar_reduction_shift(geometry_linear_maximum(minors, 6));
    if (shift)
        for (idx = 0; idx < 6; ++idx)
        {
            minors[idx] = geometry_linear_shift(minors[idx], shift);
        }
    /* z coefficient and right side */
    z_eq[0] = minors[1] * minors[3] - minors[0] * minors[4];
    z_eq[1] = minors[2] * minors[3] - minors[0] * minors[5];
    shift = scalar_reduction_shift(geometry_linear_maximum(z_eq, 2));
    if (shift)
    {
        z_eq[0] = geometry_linear_shift(z_eq[0], shift);
        z_eq[1] = geometry_linear_shift(z_eq[1], shift);
    }
    /* common denominator, y numerator and z numerator */
    yz[0] = minors[0] * z_eq[0];
    yz[1] = minors[2] * z_eq[0] - minors[1] * z_eq[1];
    yz[2] = minors[0] * z_eq[1];
    shift = scalar_reduction_shift(geometry_linear_maximum(yz, 3));
    if (shift)
        for (idx = 0; idx < 3; ++idx)
        {
            yz[idx] = geometry_linear_shift(yz[idx], shift);
        }
    den = src0[0] * yz[0];
    solution[0].denominator = den;
    rhs = src0[3] * yz[0];
    cz = src0[2] * yz[2];
    uint32 by = src0[1] * yz[1];
    den = solution[0].denominator;
    solution[1].denominator = yz[0];
    solution[1].numerator = yz[1];
    solution[2].denominator = z_eq[0];
    solution[2].numerator = z_eq[1];
    solution[0].numerator = rhs - cz - by;
    if (!den || !solution[1].denominator)
        return 1;
    return solution[2].denominator == 0;
}

sint32 EGSMathINT_SolveLinear2VectorEquationForParameters(const uint32 eq[3][4], GEOMETRY_RATIO params[2])
{
    FUNCTION_MARKER(0x800DB244, "SCUS_942.40");
    VECTOR a, b, n;
    if (!eq)
        abort();
    a.vx = eq[0][0];
    a.vy = eq[0][1];
    a.vz = eq[0][2];
    a.pad = 0;
    b.vx = eq[1][0];
    b.vy = eq[1][1];
    b.vz = eq[1][2];
    b.pad = 0;
    OuterProduct0(&a, &b, &n);
    sint32 nx_abs = n.vx < 0 ? (sint32)(0 - (uint32)n.vx) : n.vx;
    sint32 nz_abs = n.vz < 0 ? (sint32)(0 - (uint32)n.vz) : n.vz;
    sint32 ny_abs = n.vy < 0 ? (sint32)(0 - (uint32)n.vy) : n.vy;
    sint32 peak = nx_abs;
    if (ny_abs > peak)
        peak = ny_abs;
    if (nz_abs > peak)
        peak = nz_abs;
    uint32 u, v;
    if (peak == nz_abs)
    {
        u = 0;
        v = 1;
    }
    else if (peak == nx_abs)
    {
        u = 1;
        v = 2;
    }
    else
    {
        u = 2;
        v = 0;
    }
    uint32 proj[6];
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        proj[idx] = eq[idx][u];
        proj[idx + 3] = eq[idx][v];
    }
    return EGSMathINT_Solve2LinearEquationsIn2Unknowns(proj, params);
}

uint32 EGSMathINT_SolveLinear3VectorEquationForParameters(const uint32 eq[4][4], GEOMETRY_RATIO params[3])
{
    FUNCTION_MARKER(0x800DB3C4, "SCUS_942.40");
    uint32 transposed[3][4];
    for (uint32 idx = 0; idx != 4; ++idx)
    {
        transposed[0][idx] = eq[idx][0];
        transposed[1][idx] = eq[idx][1];
        transposed[2][idx] = eq[idx][2];
    }
    return EGSMathINT_Solve3LinearEquationsIn3Unknowns(transposed, params);
}

sint32 EGSMath_VectorINTtoFIX(const VEC3 *vector, VEC3 *vector_ret)
{
    FUNCTION_MARKER(0x800D94C8, "SCUS_942.40");
    vector_ret->u[0] = vector->u[0] << 12;
    vector_ret->u[1] = vector->u[1] << 12;
    vector_ret->u[2] = vector->u[2] << 12;
    return 0;
}

static void SetDQA(sint32 dqa)
{
    FUNCTION_MARKER(0x800EB8BC, "SCUS_942.40");
    xport_gte_write_control(27, dqa);
}

static void SetDQB(uint32 dqb)
{
    FUNCTION_MARKER(0x800EB8C8, "SCUS_942.40");
    xport_gte_write_control(28, dqb);
}

static void psyq_SetFarColor(uint32 r, uint32 g, uint32 b)
{
    FUNCTION_MARKER(0x800EB8E4, "SCUS_942.40");
    SetFarColor((sint32)r, (sint32)g, (sint32)b);
}

static void psyq_SetGeomScreen(sint32 distance)
{
    FUNCTION_MARKER(0x800EB924, "SCUS_942.40");
    SetGeomScreen(distance);
}

static sint32 psyq_ReadGeomScreen(void)
{
    FUNCTION_MARKER(0x800EB8D4, "SCUS_942.40");
    return (sint32)xport_gte_read_control(26);
}

static void vector_cross_values(const VEC3 *lhs, const VEC3 *rhs, uint32 fractional, VECTOR *result)
{
    VECTOR left, right;
    memcpy(&left, lhs->v, sizeof(lhs->v));
    memcpy(&right, rhs->v, sizeof(rhs->v));
    if (fractional)
        OuterProduct12(&left, &right, result);
    else
        OuterProduct0(&left, &right, result);
}

void vector_cross_fixed(const VEC3 *lhs, const VEC3 *rhs, VEC3 *out)
{
    VECTOR result;
    vector_cross_values(lhs, rhs, 1, &result);
    out->u[0] = result.vx;
    out->u[1] = result.vy;
    out->u[2] = result.vz;
}

void vector_cross_integer(const VEC3 *lhs, const VEC3 *rhs, VEC3 *out)
{
    VECTOR result;
    vector_cross_values(lhs, rhs, 0, &result);
    out->v[0] = result.vx;
    out->v[1] = result.vy;
    out->v[2] = result.vz;
}

static sint32 vector_abs_bits(sint32 value)
{
    return value < 0 ? (uint32)0 - (uint32)value : value;
}

static sint32 vector_length_value(const VEC3 *v)
{
    VEC4 squares, origin;
    squares = vector_metric_seed;
    origin = vector_metric_seed;
    sint32 x = v->u[0];
    sint32 ax = vector_abs_bits(x);
    if (ax > 1712317)
        goto approximate;
    sint32 y = v->u[1];
    sint32 ay = vector_abs_bits(y);
    if (ay > 1712317)
        goto approximate;
    sint32 z = v->u[2];
    sint32 az = vector_abs_bits(z);
    if (az > 1712317)
        goto approximate;
    if (ax < 26755 && ay < 26755 && az < 26755)
    {
        uint32 sum = x * (uint32)x;
        sum += y * (uint32)y;
        sum += z * (uint32)z;
        return SquareRoot0(sum);
    }
    else
    {
        for (uint32 axis = 0; axis != 3; ++axis)
        {
            sint32 component = v->u[axis];
            if (component)
                squares.u[axis] = EGSMathFIXMul(component, component);
        }
        return SquareRoot12(squares.u[0] + squares.u[1] + squares.u[2]);
    }
approximate:
{
    uint32 distance;
    EGSGeometry_GetFuzzyDistancePoint2Point(&origin.xyz, v, &distance);
    return (sint32)distance;
}
}

sint32 EGSMath_VectorModulus(const VEC3 *v, sint32 *out)
{
    sint32 length;
    FUNCTION_MARKER(0x800D9580, "SCUS_942.40");
    if (!v || !out)
        abort();
    length = vector_length_value(v);
    *out = length;
    return 0;
}

static sint32 EGSMathINT_VectorScaleToLength(const VEC3 *v, sint32 scale, VEC3 *out)
{
    FUNCTION_MARKER(0x800D97D4, "SCUS_942.40");
    sint32 length;
    EGSMath_VectorModulus(v, &length);
    if (!length)
        return 7;
    for (uint32 axis = 0; axis != 3; ++axis)
    {
        sint32 numerator = v->u[axis] * scale;
        if (length == -1 && numerator == (sint32)0x80000000)
            xport_mips_break(6);
        out->u[axis] = numerator / length;
    }
    return 0;
}

uint32 EGSMathFIX_VectorScaleToLength(const VEC3 *v, sint32 scale, VEC3 *out)
{
    FUNCTION_MARKER(0x800D990C, "SCUS_942.40");
    sint32 length;
    EGSMath_VectorModulus(v, &length);
    if (!length)
        return 7;
    VEC3 n;
    for (uint32 axis = 0; axis != 3; ++axis)
    {
        sint32 component = v->u[axis];
        n.v[axis] = EGSMathFIXDiv(component, length);
    }
    for (uint32 axis = 0; axis != 3; ++axis)
    {
        sint32 product = EGSMathFIXMul(n.v[axis], scale);
        out->u[axis] = product;
    }
    return 0;
}

static sint32 EGSMathINT_VectorClipToLength(const VEC4 *v, sint32 limit, VEC4 *out)
{
    FUNCTION_MARKER(0x800D99C8, "SCUS_942.40");
    if (!limit)
    {
        out->u[2] = 0;
        out->u[1] = 0;
        out->u[0] = 0;
        return 0;
    }
    sint32 len;
    EGSMath_VectorModulus(v ? &v->xyz : NULL, &len);
    if (limit < 0)
        limit = 0 - (uint32)limit;
    if (limit < len)
    {
        sint32 component = EGSMathFIXDiv(((sint32)v->u[0]), len);
        out->u[0] = component;
        component = EGSMathFIXDiv(((sint32)v->u[1]), len);
        out->u[1] = component;
        component = EGSMathFIXDiv(((sint32)v->u[2]), len);
        out->u[2] = component;
        component = EGSMathFIXMul(((sint32)out->u[0]), limit);
        out->u[0] = component;
        component = EGSMathFIXMul(((sint32)out->u[1]), limit);
        out->u[1] = component;
        component = EGSMathFIXMul(((sint32)out->u[2]), limit);
        out->u[2] = component;
    }
    else
    {
        uint32 y = v->u[1];
        uint32 z = v->u[2];
        uint32 w = v->u[3];
        out->u[0] = v->u[0];
        out->u[1] = y;
        out->u[2] = z;
        out->u[3] = w;
    }
    return 0;
}

sint32 EGSMathFIX_VectorClipToLength(const VEC4 *v, sint32 limit, VEC4 *out)
{
    FUNCTION_MARKER(0x800D9AD0, "SCUS_942.40");
    if (!limit)
    {
        out->u[2] = 0;
        out->u[1] = 0;
        out->u[0] = 0;
        return 0;
    }
    sint32 len;
    EGSMath_VectorModulus(v ? &v->xyz : NULL, &len);
    if (limit < 0)
        limit = 0 - (uint32)limit;
    if (limit < len)
    {
        sint32 component = EGSMathFIXDiv(((sint32)v->u[0]), len);
        out->u[0] = component;
        component = EGSMathFIXDiv(((sint32)v->u[1]), len);
        out->u[1] = component;
        component = EGSMathFIXDiv(((sint32)v->u[2]), len);
        out->u[2] = component;
        component = EGSMathFIXMul(((sint32)out->u[0]), limit);
        out->u[0] = component;
        component = EGSMathFIXMul(((sint32)out->u[1]), limit);
        out->u[1] = component;
        component = EGSMathFIXMul(((sint32)out->u[2]), limit);
        out->u[2] = component;
    }
    else
    {
        uint32 y = v->u[1];
        uint32 z = v->u[2];
        uint32 w = v->u[3];
        out->u[0] = v->u[0];
        out->u[1] = y;
        out->u[2] = z;
        out->u[3] = w;
    }
    return 0;
}

sint32 EGSMath_VectorNegate(const VEC3 *src, VEC3 *out)
{
    FUNCTION_MARKER(0x800D9E64, "SCUS_942.40");
    for (uint32 axis = 0; axis != 3; ++axis)
    {
        uint32 component = src->u[axis];
        out->u[axis] = 0 - component;
    }
    return 0;
}

sint32 reject(const VEC3 *v, const VEC3 *axis, VEC3 *out)
{
    FUNCTION_MARKER(0x800E17C0, "SCUS_942.40");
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
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = v->u[component];
        out->u[component] = value - proj.u[component];
    }
    return 0;
}

sint32 EGSMathFIX_VectorScaleForMultiplication(const VEC3 *src, VEC3 *out)
{
    FUNCTION_MARKER(0x800D9C90, "SCUS_942.40");
    sint32 x = src->u[0];
    sint32 z = src->u[2];
    if (x < 0)
        x = 0 - (uint32)x;
    sint32 y = src->u[1];
    if (z < 0)
        z = 0 - (uint32)z;
    if (y < 0)
        y = 0 - (uint32)y;
    sint32 maximum = x;
    if (maximum < y)
        maximum = y;
    if (maximum < z)
        maximum = z;
    sint32 shift;
    if (maximum <= 4096)
        shift = 8;
    else if (maximum <= 0x40000)
        shift = 2;
    else if (maximum <= 0x1000000)
        shift = -4;
    else
        shift = -11;
    for (uint32 axis = 0; axis != 3; ++axis)
    {
        uint32 component = src->u[axis];
        if (shift >= 0)
            component <<= shift;
        else
            component = (sint32)component >> -shift;
        out->v[axis] = component;
    }
    return 0;
}

static sint32 EGSMathINT_VectorGetXZComponent(const VEC3 *v, uint32 *out)
{
    FUNCTION_MARKER(0x800DA108, "SCUS_942.40");
    uint32 length = SquareRoot0(v->u[0] * v->u[0] + v->u[2] * v->u[2]);
    out[0] = length;
    return 0;
}

static sint32 EGSMathINT_VectorGetXYComponent(const VEC3 *v, uint32 *out)
{
    FUNCTION_MARKER(0x800DA1C0, "SCUS_942.40");
    uint32 length = SquareRoot0(v->u[0] * v->u[0] + v->u[1] * v->u[1]);
    out[0] = length;
    return 0;
}

static sint32 EGSMathFIX_VectorGetXYComponent(const VEC3 *v, uint32 *len)
{
    FUNCTION_MARKER(0x800DA214, "SCUS_942.40");
    sint32 x = v->u[0];
    uint32 xx = EGSMathFIXMul(x, x);
    sint32 y = v->u[1];
    uint32 yy = EGSMathFIXMul(y, y);
    uint32 length = SquareRoot12(xx + yy);
    len[0] = length;
    return 0;
}

static sint32 EGSMathINT_VectorGetYZComponent(const VEC3 *v, uint32 *out)
{
    FUNCTION_MARKER(0x800DA278, "SCUS_942.40");
    uint32 length = SquareRoot0(v->u[1] * v->u[1] + v->u[2] * v->u[2]);
    out[0] = length;
    return 0;
}

sint32 EGSMathFIX_VectorGetYZComponent(const VEC3 *v, uint32 *len)
{
    FUNCTION_MARKER(0x800DA2CC, "SCUS_942.40");
    sint32 y = v->u[1];
    uint32 yy = EGSMathFIXMul(y, y);
    sint32 z = v->u[2];
    uint32 zz = EGSMathFIXMul(z, z);
    *len = SquareRoot12(yy + zz);
    return 0;
}

sint32 EGSMathFIX_VectorGetXZComponent(const VEC3 *v, uint32 *out)
{
    FUNCTION_MARKER(0x800DA15C, "SCUS_942.40");
    sint32 x = v->u[0];
    uint32 square_x = EGSMathFIXMul(x, x);
    sint32 z = v->u[2];
    uint32 square_z = EGSMathFIXMul(z, z);
    uint32 length = SquareRoot12(square_x + square_z);
    out[0] = length;
    return 0;
}

sint32 rotation_basis_core(VECTOR *forward, sint16 out[3][3])
{
    VEC3 side;
    side.v[0] = forward->vz;
    side.v[1] = 0;
    side.v[2] = 0 - (uint32)forward->vx;
    if (!forward->vz && !side.v[2])
        side.v[2] = 4096;
    GTEMath_VectorNormal(&side, &side);
    VECTOR sdk_side = {side.v[0], side.v[1], side.v[2], 0};
    VECTOR up;
    OuterProduct12(forward, &sdk_side, &up);
    out[0][0] = (sint16)side.v[0];
    out[1][0] = (sint16)side.v[1];
    out[2][0] = (sint16)side.v[2];
    out[0][1] = (sint16)up.vx;
    out[1][1] = (sint16)up.vy;
    out[2][1] = (sint16)up.vz;
    out[0][2] = (sint16)forward->vx;
    out[1][2] = (sint16)forward->vy;
    out[2][2] = (sint16)forward->vz;
    return 1;
}

sint32 basis(const VEC3 *dir, sint16 out[3][3])
{
    VECTOR forward;
    if (!dir || !(dir->v[0] || dir->v[1] || dir->v[2]))
        return 1;
    forward.vx = dir->v[0];
    forward.vy = dir->v[1];
    forward.vz = dir->v[2];
    /* forward.pad is never read by the core or OuterProduct12 */
    return rotation_basis_core(&forward, out);
}

static sint32 normalize_components(sint32 x, sint32 y, sint32 z, VEC3 *out, uint32 original_entry)
{
    if (x == -2147483647 - 1)
        arithmetic_fault(original_entry, original_entry + 0x14);
    uint32 ax = x < 0 ? -x : x;
    if (y == -2147483647 - 1)
        arithmetic_fault(original_entry, original_entry + 0x20);
    uint32 ay = y < 0 ? -y : y;
    if (z == -2147483647 - 1)
        arithmetic_fault(original_entry, original_entry + 0x2C);
    xport_gte_write_data(30, ax | ay | (z < 0 ? -z : z));
    sint32 leading = xport_gte_read_data(31);
    sint32 shift = 18 - leading;
    if (shift > 0)
    {
        x >>= shift;
        y >>= shift;
        z >>= shift;
    }
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0xA00428);
    sint32 square_x = xport_gte_read_data(25);
    sint32 square_y = xport_gte_read_data(26);
    sint32 square_z = xport_gte_read_data(27);
    sint32 sum = square_x + square_y + square_z;
    xport_gte_write_data(30, sum);
    leading = xport_gte_read_data(31) & 0xFFFFFFFE;
    sint32 normalization = (31 - leading) >> 1;
    uint32 table_index;
    if (leading < 24)
        table_index = sum >> (24 - leading);
    else
        table_index = (uint32)sum << (leading - 24);
    xport_gte_write_data(8, normalization_coefficients[table_index]);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x190003D);
    sint32 scaled_x = xport_gte_read_data(25);
    sint32 scaled_y = xport_gte_read_data(26);
    sint32 scaled_z = xport_gte_read_data(27);
    uint32 final_shift = normalization & 31;
    out->v[0] = scaled_x >> final_shift;
    out->v[1] = scaled_y >> final_shift;
    out->v[2] = scaled_z >> final_shift;
    return sum;
}

sint32 GTEMath_VectorNormal(const VEC3 *src, VEC3 *out)
{
    FUNCTION_MARKER(0x800C720C, "SCUS_942.40");
    return normalize_components(src->v[0], src->v[1], src->v[2], out, 0x800C720C);
}

sint32 LOSVectorNormal(const VEC3 *src, VEC3 *out)
{
    FUNCTION_MARKER(0x80077A18, "SCUS_942.40");
    return normalize_components(((sint32)src->u[0]), ((sint32)src->u[1]), ((sint32)src->u[2]), out, 0x80077A18);
}

void inverse_orientation_matrix(uint32 pitch, uint32 yaw, uint32 roll, MATRIX *matrix)
{
    SVECTOR angles;
    angles.vx = (sint16)(0 - pitch);
    angles.vy = (sint16)yaw;
    angles.vz = (sint16)(0 - roll);
    angles.pad = 0;
    RotMatrixYXZ(&angles, matrix);
    matrix->m[0][1] = (sint16) - ((uint16)matrix->m[0][1]);
    matrix->m[1][0] = (sint16) - ((uint16)matrix->m[1][0]);
    matrix->m[1][2] = (sint16) - ((uint16)matrix->m[1][2]);
    matrix->m[2][1] = (sint16) - ((uint16)matrix->m[2][1]);
}

void unorient(const VEC3 *v, const VEC3 *angles, VEC3 *out)
{
    sint32 y;
    MATRIX rotation;
    if (v->v[0] || v->v[1] || v->v[2])
    {
        inverse_orientation_matrix(angles->u[0], angles->u[1], angles->u[2], &rotation);
        EGSGeometry_ReverseTransformVector(v, &rotation, out);
    }
    else
    {
        y = v->v[1];
        out->v[2] = v->v[2];
        out->v[0] = v->v[0];
        out->v[1] = y;
    }
}

static sint32 planar_distance_components(uint32 x0, uint32 x1, uint32 z0, uint32 z1)
{
    sint32 dx = x0 - x1;
    sint32 dz, sum, difference, half, quarter;
    if (dx < 0)
        dx = x1 - x0;
    dz = z0 - z1;
    if (dz < 0)
        dz = z1 - z0;
    sum = (uint32)dx + (uint32)dz;
    difference = (uint32)dx - (uint32)dz;
    half = sum >> 1;
    quarter = sum >> 2;
    if (difference < 0)
        difference = (uint32)dz - (uint32)dx;
    if (difference < half)
        sum = (uint32)sum - (uint32)quarter;
    else if ((sint32)((uint32)half + (uint32)quarter) >= difference)
        sum = (uint32)sum - (uint32)(sum >> 3);
    return sum;
}

sint32 GameSysFuzzyMathXZDistance(const VEC3 *p0, const VEC3 *p1)
{
    FUNCTION_MARKER(0x80016B14, "SCUS_942.40");
    return planar_distance_components(p0->u[0], p1->u[0], p0->u[2], p1->u[2]);
}

static uint32 render_planar_distance_core(uint32 x0, uint32 x1, uint32 z0, uint32 z1)
{
    uint32 dx = x0 - x1;
    if ((sint32)dx < 0)
        dx = x1 - x0;
    uint32 dz = z0 - z1;
    if ((sint32)dz < 0)
        dz = z1 - z0;
    uint32 sum = dx + dz;
    uint32 difference = dx - dz;
    sint32 half = (sint32)sum >> 1;
    sint32 quarter = (sint32)sum >> 2;
    if ((sint32)difference < 0)
        difference = dz - dx;
    if ((sint32)difference < half)
        sum -= quarter;
    else if ((sint32)((uint32)half + (uint32)quarter) >= (sint32)difference)
        sum -= (sint32)sum >> 3;
    return sum;
}

uint32 FuzzyXZDistancePoint2Point(const VEC3 *p0, const VEC3 *p1)
{
    FUNCTION_MARKER(0x800CDE04, "SCUS_942.40");
    return render_planar_distance_core(p0->v[0], p1->v[0], p0->v[2], p1->v[2]);
}

sint32 GameSysFuzzyDistPt2Pt(const VEC3 *p0, const VEC3 *p1)
{
    FUNCTION_MARKER(0x8007FFD0, "SCUS_942.40");
    VEC3 delta;
    sint32 tmp;
    uint32 axis;
    for (axis = 0; axis < 3; ++axis)
    {
        uint32 a = p0->u[axis];
        uint32 b = p1->u[axis];
        delta.v[axis] = a - b;
        if (delta.v[axis] < 0)
            delta.v[axis] = b - a;
    }
    if (delta.v[0] < delta.v[1])
    {
        tmp = delta.v[0];
        delta.v[0] = delta.v[1];
        delta.v[1] = tmp;
    }
    if (delta.v[0] < delta.v[2])
    {
        tmp = delta.v[0];
        delta.v[0] = delta.v[2];
        delta.v[2] = tmp;
    }
    return (sint32)((uint32)delta.v[0] + (uint32)(((sint32)((uint32)delta.v[1] + (uint32)delta.v[2])) >> 2));
}

static sint32 GameSysGetYRotationFromZ(const VEC3 *dir, sint32 *angle)
{
    sint32 yaw;
    FUNCTION_MARKER(0x80016CEC, "SCUS_942.40");
    yaw = ratan2(dir->v[0], dir->v[2]);
    *angle = yaw;
    return 0;
}

void azimuth(const VEC3 *v, sint32 *heading)
{
    sint32 x, z;
    x = v->u[0];
    z = v->u[2];
    *heading = ratan2(x, z);
}
