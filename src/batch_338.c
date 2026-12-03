#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

static uint32 sf_horizontal_contact_half(uint32 value)
{
    if ((sint32)value < 0)
        return 0 - (uint32)((sint32)(0 - value) >> 1);
    return (uint32)((sint32)value >> 1);
}

static sint32 sf_trigger_horizontal_test_values(uint32 request, uint32 params, uint32 output, const uint32 *native_item, uint8 *native_output)
{
    uint32 kind, anchor[4], center[4], extent[4], absolute[2], segment[8], bounds[8];
    uint32 source, value, other, index, width, sum, maximum, point[3];
    sint32 bound, normal[3];
    MATRIX matrix;
    value = r_u32(params + 8);
    w_u32(params + 4, value);
    if (native_output)
        *native_output = 0;
    else
        w_u8(output, 0);
    kind = (native_item ? ((const uint8 *)native_item)[4] : r_u8(request + 4));
    bound = r_s32(params + 68);
    for (index = 0; index < 4; ++index)
        anchor[index] = r_u32(params + 52 + 4 * index);
    if (kind < 1 || kind > 3)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Invalid collision request kind %u in 80073FC8\n", kind));
        abort();
    }
    if (kind == 1)
    {
        source = (native_item ? native_item[0] : r_u32(request));
        for (index = 0; index < 4; ++index)
            center[index] = r_u32(source + 4 + 4 * index);
    }
    else if (kind == 2)
    {
        center[0] = r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 20);
        value = r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 24);
        center[2] = r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 28);
        center[1] = 0 - value;
    }
    else
    {
        source = r_u32((native_item ? native_item[0] : r_u32(request)) + 16);
        for (index = 0; index < 3; ++index)
        {
            value = r_u32(source + 16 + 4 * index);
            other = r_u32(source + 4 * index);
            center[index] = value + other;
        }
        for (index = 0; index < 3; ++index)
            center[index] = sf_horizontal_contact_half(center[index]);
    }
    for (index = 0; index < 2; ++index)
    {
        absolute[index] = center[2 * index] - anchor[2 * index];
        if ((sint32)absolute[index] < 0)
            absolute[index] = 0 - absolute[index];
        if (bound < (sint32)absolute[index])
            return 1;
    }
    width = r_u32(params + 76);
    if (kind == 1)
    {
        source = (native_item ? native_item[0] : r_u32(request));
        for (index = 0; index < 4; ++index)
            extent[index] = r_u32(source + 52 + 4 * index);
        for (index = 0; index < 3; ++index)
            extent[index] = (uint32)((sint32)extent[index] >> 1);
    }
    else
    {
        source = (native_item ? native_item[0] : r_u32(request));
        if (kind == 2)
            source = r_u32(r_u32(source + 8) + 16);
        else
            source = r_u32(source + 16);
        for (index = 0; index < 3; ++index)
        {
            value = r_u32(source + 16 + 4 * index);
            other = r_u32(source + 4 * index);
            extent[index] = value - other;
            if (kind == 3)
                extent[index] = (uint32)((sint32)extent[index] >> 1);
        }
    }
    sum = extent[0] + extent[2] + width;
    if ((sint32)sum < (sint32)absolute[0] || (sint32)sum < (sint32)absolute[1])
        return 1;
    maximum = (sint32)absolute[1] < (sint32)absolute[0] ? absolute[0] : absolute[1];
    if ((sint32)sum < (sint32)maximum)
        return 1;
    if (kind == 2)
    {
        value = (native_item ? native_item[0] : r_u32(request));
        other = r_u32(params + 8);
        if (value == other)
            return 1;
    }
    for (index = 0; index < 8; ++index)
        segment[index] = r_u32(params + 20 + 4 * index);
    if (kind == 1)
    {
        source = (native_item ? native_item[0] : r_u32(request)) + 20;
        sf_transform_segment_guest_matrix_native(segment, source);
    }
    else if (kind == 2)
    {
        ((uint8 *)&matrix)[18] = 0; /* sf-horizontal-collision-private-matrix-padding repair */
        ((uint8 *)&matrix)[19] = 0;
        for (index = 0; index < 9; ++index)
        {
            source = r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12);
            value = r_u16(source + 2 * index);
            if (index & 1)
                value = 0 - value;
            matrix.m[index / 3][index % 3] = (sint16)(uint16)value;
        }
        matrix.t[0] = (sint32)r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 20);
        matrix.t[1] = (sint32)(0 - r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 24));
        matrix.t[2] = (sint32)r_u32(r_u32(r_u32((native_item ? native_item[0] : r_u32(request)) + 8) + 12) + 28);
        sf_inverse_matrix_native(&matrix, &matrix);
        sf_transform_segment_matrix_native(segment, &matrix);
    }
    else
    {
        source = r_u32((native_item ? native_item[0] : r_u32(request)) + 16);
        for (index = 0; index < 3; ++index)
        {
            value = r_u32(source + 16 + 4 * index);
            other = r_u32(source + 4 * index);
            center[index] = value + other;
        }
        for (index = 0; index < 3; ++index)
            center[index] = sf_horizontal_contact_half(center[index]);
        for (index = 0; index < 3; ++index)
            segment[index] -= center[index];
    }
    if (kind == 1)
    {
        bounds[0] = 0;
        bounds[1] = 0;
        bounds[2] = 0;
        source = (native_item ? native_item[0] : r_u32(request));
        for (index = 0; index < 4; ++index)
            bounds[4 + index] = r_u32(source + 52 + 4 * index);
    }
    else
    {
        source = (native_item ? native_item[0] : r_u32(request));
        if (kind == 2)
            source = r_u32(r_u32(source + 8) + 16);
        else
            source = r_u32(source + 16);
        for (index = 0; index < 8; ++index)
            bounds[index] = r_u32(source + 4 * index);
        value = bounds[5];
        other = bounds[1];
        bounds[1] = 0 - value;
        bounds[5] = 0 - other;
        if (kind == 3)
        {
            for (index = 0; index < 3; ++index)
                center[index] = sf_horizontal_contact_half(bounds[4 + index] + bounds[index]);
            for (index = 0; index < 3; ++index)
                bounds[index] -= center[index];
            for (index = 0; index < 3; ++index)
                bounds[4 + index] -= center[index];
        }
    }
    if ((sint32)segment[0] >= (sint32)bounds[0] && (sint32)bounds[4] >= (sint32)segment[0] && (sint32)segment[2] >= (sint32)bounds[2] && (sint32)bounds[6] >= (sint32)segment[2])
        if (native_output)
            *native_output = 1;
        else
            w_u8(output, 1);
    else
    {
        bounds[1] = (uint32)-160000;
        bounds[5] = 160000;
        if (native_output)
            sf_swept_bounds_flag_native(segment, bounds, 0, native_output, point, normal);
        else
            sub_800E2E98(segment, bounds, 0, output, point, normal);
    }
    if ((native_output ? *native_output : r_u8(output)))
    {
        if (kind == 2)
        {
            value = (native_item ? native_item[0] : r_u32(request));
            other = r_u32(params + 12);
            if (value == other)
                return 1;
        }
        w_u8(params + 84, 1);
    }
    return 1;
}

sint32 sub_80073FC8(uint32 request, uint32 params, uint32 output)
{
    FUNCTION_MARKER(0x80073FC8u, "SCUS_942.40");
    return sf_trigger_horizontal_test_values(request, params, output, NULL, NULL);
}

sint32 sf_trigger_horizontal_test_native(uint32 item, uint32 *native_item, uint32 params, uint8 *accepted)
{
    return sf_trigger_horizontal_test_values(item, params, 0, native_item, accepted);
}
