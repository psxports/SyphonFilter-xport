#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

static void sf_bounds_overlap_core_native(const uint32 first[8], const uint32 second[8], sint32 margin, uint32 output, uint32 planar, uint8 *native_output)
{
    uint32 axis, limit, bound;
    for (axis = 0u; axis < 3u; ++axis)
    {
        if (planar && axis == 1u)
            continue;
        limit = second[axis + 4u];
        bound = first[axis];
        if ((sint32)limit < (sint32)(bound + (uint32)margin))
        {
            if (native_output)
                *native_output = 0u;
            else
                w_u8(output, 0u);
            return;
        }
        limit = second[axis];
        bound = first[axis + 4u];
        if ((sint32)(bound - (uint32)margin) < (sint32)limit)
        {
            if (native_output)
                *native_output = 0u;
            else
                w_u8(output, 0u);
            return;
        }
    }
    if (native_output)
        *native_output = 1u;
    else
        w_u8(output, 1u);
}

void sf_sweep_overlap_native(const uint32 first[8], const uint32 second[8], sint32 margin, uint32 output)
{
    sf_bounds_overlap_core_native(first, second, margin, output, 0u, NULL);
}

void sf_bounds_overlap_xz_native(const uint32 first[8], const uint32 second[8], sint32 margin, uint32 output)
{
    sf_bounds_overlap_core_native(first, second, margin, output, 1u, NULL);
}

static void sf_point_bounds_core_native(uint32 point, const uint32 bounds[8], sint32 margin, uint32 output, uint32 planar)
{
    uint32 axis, bound, value;
    for (axis = 0u; axis < 3u; ++axis)
    {
        if (planar && axis == 1u)
            continue;
        bound = bounds[axis];
        value = r_u32(point + 4u * axis);
        if ((sint32)value < (sint32)(bound - (uint32)margin))
        {
            w_u8(output, 0u);
            return;
        }
        bound = bounds[axis + 4u];
        if ((sint32)(bound + (uint32)margin) < (sint32)value)
        {
            w_u8(output, 0u);
            return;
        }
    }
    w_u8(output, 1u);
}

void sf_point_bounds_xyz_native(uint32 point, const uint32 bounds[8], sint32 margin, uint32 output)
{
    sf_point_bounds_core_native(point, bounds, margin, output, 0u);
}

void sf_point_bounds_xz_native(uint32 point, const uint32 bounds[8], sint32 margin, uint32 output)
{
    sf_point_bounds_core_native(point, bounds, margin, output, 1u);
}

static void sf_bounds_required_native(uint32 vertices, sint32 count, uint32 bounds[8], uint32 owner)
{
    /* sf-bounds-wrapper-producer-errors repair */
    if (sf_bounds_vertices_guest_native(vertices, count, bounds))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: %08X: vertices/count did not produce required bounds\n", (unsigned int)owner));
        abort();
    }
}

sint32 sub_800E2CD8(uint32 first, sint32 first_count, uint32 second, sint32 second_count, sint32 margin, uint32 output)
{
    uint32 first_bounds[8], second_bounds[8];
    FUNCTION_MARKER(0x800E2CD8u, "SCUS_942.40");
    sf_bounds_required_native(first, first_count, first_bounds, 0x800E2CD8u);
    sf_bounds_required_native(second, second_count, second_bounds, 0x800E2CD8u);
    sf_sweep_overlap_native(first_bounds, second_bounds, margin, output);
    return 0;
}

sint32 sub_800E2D54(uint32 first, sint32 first_count, uint32 second, sint32 second_count, sint32 margin, uint32 output)
{
    uint32 first_bounds[8], second_bounds[8];
    FUNCTION_MARKER(0x800E2D54u, "SCUS_942.40");
    sf_bounds_required_native(first, first_count, first_bounds, 0x800E2D54u);
    sf_bounds_required_native(second, second_count, second_bounds, 0x800E2D54u);
    sf_bounds_overlap_xz_native(first_bounds, second_bounds, margin, output);
    return 0;
}

sint32 sub_800E2DD0(uint32 point, uint32 vertices, sint32 count, sint32 margin, uint32 output)
{
    uint32 bounds[8];
    FUNCTION_MARKER(0x800E2DD0u, "SCUS_942.40");
    sf_bounds_required_native(vertices, count, bounds, 0x800E2DD0u);
    sf_point_bounds_xyz_native(point, bounds, margin, output);
    return 0;
}

sint32 sub_800E2E34(uint32 point, uint32 vertices, sint32 count, sint32 margin, uint32 output)
{
    uint32 bounds[8];
    FUNCTION_MARKER(0x800E2E34u, "SCUS_942.40");
    sf_bounds_required_native(vertices, count, bounds, 0x800E2E34u);
    sf_point_bounds_xz_native(point, bounds, margin, output);
    return 0;
}

void sf_sweep_overlap_flag_native(const uint32 first[8], const uint32 second[8], sint32 margin, uint8 *output)
{
    sf_bounds_overlap_core_native(first, second, margin, 0, 0, output);
}
