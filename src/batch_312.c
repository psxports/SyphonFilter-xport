#include "game_draft.h"
#include "batch.h"

static sint32 sf_sweep_divide_native(uint32 product, sint32 divisor, uint32 zero_site, uint32 overflow_site)
{
    sint32 numerator = (sint32)product;
    if (!divisor)
        sf_native_arithmetic_exception(0x800E2E98, zero_site);
    if (numerator == (-2147483647 - 1) && divisor == -1)
        sf_native_arithmetic_exception(0x800E2E98, overflow_site);
    return numerator / divisor;
}

static sint32 sf_swept_bounds_flag_values(const uint32 motion[8], const uint32 bounds[8], sint32 margin, uint32 flag, uint32 point[3], sint32 normal[3], uint8 *native_flag)
{
    static const uint32 other_axes[3][2] = {{1, 2}, {0, 2}, {0, 1}};
    static const uint32 division_sites[3][2][2] = {
        {{0x800E3170, 0x800E3188}, {0x800E31B4, 0x800E31CC}},
        {{0x800E331C, 0x800E3334}, {0x800E3360, 0x800E3378}},
        {{0x800E34C8, 0x800E34E0}, {0x800E350C, 0x800E3524}}
    };
    uint32 start[3], step[3], end[3], lower[3], upper[3], broad[8], candidate[3];
    uint32 slack = margin, absolute, axis, first, second, plane, difference, product;
    sint32 velocity, direction, first_quotient, second_quotient;
    uint8 overlap;
    start[0] = motion[0];
    start[1] = motion[1];
    start[2] = motion[2];
    step[0] = motion[4];
    step[1] = motion[5];
    step[2] = motion[6];
    lower[0] = bounds[0];
    lower[1] = bounds[1];
    lower[2] = bounds[2];
    upper[0] = bounds[4];
    upper[1] = bounds[5];
    upper[2] = bounds[6];
    end[0] = start[0] + step[0];
    end[1] = start[1] + step[1];
    end[2] = start[2] + step[2];
    point[2] = 0;
    point[1] = 0;
    point[0] = 0;
    sf_sweep_minmax_native(start, end, broad);
    if (native_flag)
        sf_sweep_overlap_flag_native(broad, bounds, margin, native_flag);
    else
        sf_sweep_overlap_native(broad, bounds, margin, flag);
    overlap = (native_flag ? *native_flag : r_u8(flag));
    absolute = margin < 0 ? 0 - slack : slack;
    if (!overlap)
        return 0;
    if (native_flag)
        *native_flag = 0;
    else
        w_u8(flag, 0);
    if ((sint32)(bounds[0] + absolute) < (sint32)start[0]
        && (sint32)start[0] < (sint32)(bounds[4] - absolute)
        && (sint32)(bounds[1] + absolute) < (sint32)start[1]
        && (sint32)start[1] < (sint32)(bounds[5] - absolute)
        && (sint32)(bounds[2] + absolute) < (sint32)start[2]
        && (sint32)start[2] < (sint32)(bounds[6] - absolute))
        return 0;
    for (axis = 0; axis < 3; ++axis)
    {
        velocity = (sint32)step[axis];
        if (velocity > 0)
        {
            if ((sint32)(lower[axis] + slack) < (sint32)start[axis]
                || (sint32)end[axis] < (sint32)(lower[axis] - slack))
                continue;
            plane = lower[axis];
            direction = -4096;
        }
        else if (velocity < 0)
        {
            if ((sint32)start[axis] < (sint32)(upper[axis] - slack)
                || (sint32)(upper[axis] + slack) < (sint32)end[axis])
                continue;
            plane = upper[axis];
            direction = 4096;
        }
        else
            continue;
        candidate[axis] = plane;
        normal[0] = axis == 0 ? direction : 0;
        normal[1] = axis == 1 ? direction : 0;
        normal[2] = axis == 2 ? direction : 0;
        first = other_axes[axis][0];
        second = other_axes[axis][1];
        difference = plane - start[axis];
        product = step[first] * difference;
        first_quotient = sf_sweep_divide_native(product, velocity,
            division_sites[axis][0][0], division_sites[axis][0][1]);
        product = step[second] * difference;
        second_quotient = sf_sweep_divide_native(product, velocity,
            division_sites[axis][1][0], division_sites[axis][1][1]);
        candidate[first] = start[first] + first_quotient;
        candidate[second] = start[second] + second_quotient;
        if ((sint32)candidate[first] < (sint32)(lower[first] - slack)
            || (sint32)(upper[first] + slack) < (sint32)candidate[first]
            || (sint32)candidate[second] < (sint32)(lower[second] - slack)
            || (sint32)(upper[second] + slack) < (sint32)candidate[second])
            continue;
        if (native_flag)
            *native_flag = 1;
        else
            w_u8(flag, 1);
        point[0] = candidate[0];
        point[1] = candidate[1];
        point[2] = candidate[2];
        return 0;
    }
    return 0;
}

sint32 sub_800E2E98(const uint32 motion[8], const uint32 bounds[8], sint32 margin, uint32 flag, uint32 point[3], sint32 normal[3])
{
    FUNCTION_MARKER(0x800E2E98u, "SCUS_942.40");
    return sf_swept_bounds_flag_values(motion, bounds, margin, flag, point, normal, NULL);
}

sint32 sf_swept_bounds_flag_native(const uint32 motion[8], const uint32 bounds[8], sint32 margin, uint8 *flag, uint32 point[3], sint32 normal[3])
{
    return sf_swept_bounds_flag_values(motion, bounds, margin, 0, point, normal, flag);
}
