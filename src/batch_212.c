#include "batch.h"

typedef struct
{
    uint32 minimum[3];
    uint32 maximum[3];
} SF_SEGMENT_BOUNDS;

static void sf_segment_bounds_overlap_guest(const SF_SEGMENT_BOUNDS *first, uint32 second, uint32 margin, uint32 output)
{
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 upper = r_u32(second + 16u + axis * 4u);
        if ((sint32)(upper + margin) < (sint32)first->minimum[axis])
        {
            w_u8(output, 0);
            return;
        }
        uint32 lower = r_u32(second + axis * 4u);
        if ((sint32)first->maximum[axis] < (sint32)(lower - margin))
        {
            w_u8(output, 0);
            return;
        }
    }
    w_u8(output, 1);
}

static void sf_segment_point_in_guest_bounds(const uint32 point[3], uint32 bounds, uint32 margin, uint32 output)
{
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 lower = r_u32(bounds + axis * 4u);
        sint32 value = (sint32)point[axis];
        if (value < (sint32)(lower - margin))
        {
            w_u8(output, 0);
            return;
        }
        uint32 upper = r_u32(bounds + 16u + axis * 4u);
        if ((sint32)(upper + margin) < value)
        {
            w_u8(output, 0);
            return;
        }
    }
    w_u8(output, 1);
}

static sint32 sf_segment_face_candidate(uint32 start, uint32 end, sint32 direction, uint32 lower, uint32 upper, uint32 margin, uint32 *face)
{
    if (direction > 0)
    {
        if (((sint32)(lower + margin) >= (sint32)start && (sint32)end >= (sint32)(lower - margin)) ||
            ((sint32)(lower + margin) >= (sint32)end && (sint32)start >= (sint32)(lower - margin)))
        {
            *face = lower;
            return 1;
        }
    }
    else if (direction < 0)
    {
        if (((sint32)start >= (sint32)(upper - margin) && (sint32)(upper + margin) >= (sint32)end) ||
            ((sint32)end >= (sint32)(upper - margin) && (sint32)(upper + margin) >= (sint32)start))
        {
            *face = upper;
            return 1;
        }
    }
    return 0;
}

static sint32 sf_segment_signed_quotient(uint32 numerator, sint32 denominator)
{
    if (!denominator)
        xport_mips_break(7);
    if (denominator == -1 && numerator == 0x80000000u)
        xport_mips_break(6);
    return (sint32)numerator / denominator;
}

/* original SCUS_942.40 800E35F4, complete MIPS and pseudocode reviewed */
sint32 sub_800E35F4(uint32 input, uint32 bounds, sint32 margin, uint32 output)
{
    FUNCTION_MARKER(0x800E35F4u, "SCUS_942.40");
    uint32 segment[8];
    uint32 original_bounds[8];
    for (uint32 index = 0; index < 8; ++index)
        segment[index] = r_u32(input + index * 4u);
    for (uint32 index = 0; index < 8; ++index)
        original_bounds[index] = r_u32(bounds + index * 4u);
    uint32 expansion = margin;
    if (margin < 0)
        expansion = 0u - expansion;
    uint32 end[3];
    SF_SEGMENT_BOUNDS swept;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        end[axis] = segment[axis] + segment[4u + axis];
        if ((sint32)segment[axis] < (sint32)end[axis])
        {
            swept.minimum[axis] = segment[axis];
            swept.maximum[axis] = end[axis];
        }
        else
        {
            swept.minimum[axis] = end[axis];
            swept.maximum[axis] = segment[axis];
        }
    }
    sf_segment_bounds_overlap_guest(&swept, bounds, expansion, output);
    if (!r_u8(output))
        return 0;
    w_u8(output, 0);
    sf_segment_point_in_guest_bounds(segment, bounds, expansion, output);
    if (r_u8(output) == 1)
        return 0;
    sf_segment_point_in_guest_bounds(end, bounds, expansion, output);
    if (r_u8(output) == 1)
        return 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 face;
        sint32 direction = (sint32)segment[4u + axis];
        if (!sf_segment_face_candidate(segment[axis], end[axis], direction,
                                       original_bounds[axis], original_bounds[4u + axis], expansion, &face))
            continue;
        uint32 distance = face - segment[axis];
        uint32 first_axis = axis == 0 ? 1u : 0u;
        uint32 second_axis = axis == 2 ? 1u : 2u;
        uint32 product = segment[4u + first_axis] * distance;
        sint32 first_quotient = sf_segment_signed_quotient(product, direction);
        product = segment[4u + second_axis] * distance;
        sint32 second_quotient = sf_segment_signed_quotient(product, direction);
        uint32 first = segment[first_axis] + first_quotient;
        uint32 second = segment[second_axis] + second_quotient;
        if ((sint32)first < (sint32)(original_bounds[first_axis] - expansion))
            continue;
        if ((sint32)(original_bounds[4u + first_axis] + expansion) < (sint32)first)
            continue;
        if ((sint32)second < (sint32)(original_bounds[second_axis] - expansion))
            continue;
        if ((sint32)(original_bounds[4u + second_axis] + expansion) < (sint32)second)
            continue;
        w_u8(output, 1);
        return 0;
    }
    return 0;
}
