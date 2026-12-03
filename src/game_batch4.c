#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>

/* TODO Resolve external dependency signatures */
uint32 sub_80040BA8(sint32 mode);
uint32 sub_80040E7C(void);
uint32 sub_80040F04(uint32 phase);
uint32 sub_80068720(uint16 identity);
void sub_80077DB0(uint32 input, uint32 output);
uint32 sub_80079228(uint32 object, uint32 owner, sint32 slot, uint8 flag);
uint32 sub_8007EFD0(uint32 entity);
uint32 sub_80084D70(uint8 index, uint8 enabled);
uint32 sub_800EAF54(uint32 input, uint32 output);

static uint32 sf_window_animation_point(uint32 x, uint32 y)
{
    return (x & 0xFFFF) | (y << 16);
}

static sint32 sf_window_animation_noise(sint32 height)
{
    sint32 divisor = height + 1;
    sint32 random = randPSX();
    if (!divisor)
        _break(7, 0);
    if (divisor == -1 && random == (sint32)0x80000000)
        _break(6, 0);
    return random % divisor - height / 2;
}

uint32 sub_80041830(uint32 enabled)
{
    uint32 phase, packet, resource, owner, index, window, text;
    uint32 x_product, y_product, width_product, height_product;
    uint32 point, right, lower, value;
    sint32 dx, dy, width, height, x, y, outer_x, outer_y, inner_x, inner_y;
    sint32 base_x, base_y, base_width, base_height, y_sum, row, coordinate;
    sint32 x5, x7, x_tail, phase_signed;
    uint8 active = (uint8)enabled, flags;
    FUNCTION_MARKER(0x80041830, "SCUS_942.40");
    if (r_s32(0x8010C36C) < 0)
    {
        if (r_u32(0x80115F44) || r_u32(0x8011C138))
            return r_u32(0x80115F3C) == 2;
    }
    if (!(uint8)sub_80040B50(active, 0x8010C36C))
        return 0;
    phase = r_u32(0x8010C36C);
    if (!active)
    {
        window = r_u8(0x80115F16);
        if (window != 255)
        {
            sub_80084C30((uint8)window);
            w_u8(0x80115F16, 255);
        }
        if ((sint32)phase < 0)
        {
            sub_80040E7C();
            for (index = 0; index < 2; ++index)
                sub_800C7BF8(r_s32(0x80116998), 0x8011C840 + 28 * index);
            resource = sub_80039F60(45);
            sub_800C7B68(r_s32(0x80116998), (sint32)resource);
            for (index = 0; index < 26; ++index)
                sub_800C7BF8(r_s32(0x80116998), 0x8011C138 + 24 * index);
            for (index = 0; index < 14; ++index)
                sub_800C7BF8(r_s32(0x80116998), 0x8011C498 + 36 * index);
            return 0;
        }
    }
    else
    {
        if (r_u8(0x80115F16) == 255)
        {
            value = r_u16(0x80115F2C);
            value += r_u16(0x80115F30);
            window = (uint8)sub_80084998((sint16)(value + 11u), -2, 100, 100);
            w_u8(0x80115F16, (uint8)window);
            sub_80084D70((uint8)window, 1);
            window = r_u8(0x80115F16);
            sub_80084DD0((uint8)window, 16, 96, 16);
            window = r_u8(0x80115F16);
            text = r_u32(0x8010DEA0);
            sub_8008582C((uint8)window, text, 30, 0);
            window = r_u8(0x80115F16);
            text = r_u32(0x8010DEA4);
            sub_8008582C((uint8)window, text, 20, 0);
            window = r_u8(0x80115F16);
            text = r_u32(0x8010DEA8);
            sub_8008582C((uint8)window, text, 20, 0);
            window = r_u8(0x80115F16);
            text = r_u32(0x8010DEAC);
            sub_8008582C((uint8)window, text, 25, 0);
        }
        if (!phase)
        {
            resource = sub_80039F60(45);
            owner = r_u32(0x80116998);
            w_u16(resource + 6, 0);
            w_u16(resource + 4, 0);
            value = (uint32)sub_800DE5E0(owner + 144, (sint32)resource);
            w_u32(resource + 40, value);
            sub_80040FDC((sint32)0x8011C138, 26, 0x40FF40, 1);
            for (index = 0; index < 14; ++index)
            {
                packet = 0x8011C498 + 36 * index;
                w_u32(packet + 12, 0x2840FF40);
                flags = r_u8(packet + 15);
                w_u8(packet + 15, (uint8)(index < 8 ? flags & 0xFD : flags | 2));
                sub_800C7BB0(r_s32(0x80116998), packet);
            }
            for (index = 0; index < 2; ++index)
                sub_800C7BB0(r_s32(0x80116998), 0x8011C840 + 28 * index);
            sub_80040BA8(r_s32(0x80115F3C));
        }
    }
    resource = sub_80039F60(45);
    x_product = (uint32)r_s16(0x80115F2C) * phase;
    y_product = (uint32)r_s16(0x80115F2E) * phase;
    width_product = (uint32)r_s16(0x80115F30) * phase;
    height_product = (uint32)r_s16(0x80115F32) * phase;
    w_u16(resource + 28, (uint16)((sint32)(phase << 12) / 12));
    dx = (sint32)x_product / 12;
    value = r_u16(0x8012C7B0);
    w_u16(0x80115E84, (uint16)(value + (uint32)dx));
    dy = (sint32)y_product / 12;
    value = r_u16(0x8012C7B2);
    w_u16(0x80115E86, (uint16)(value + (uint32)dy));
    width = (sint32)width_product / 12;
    height = (sint32)height_product / 12;
    w_u16(0x80115E88, (uint16)(width || height ? width + 1 : 0));
    w_u16(0x80115E8A, (uint16)(width || height ? height + 1 : 0));
    for (index = 0; index < 4; ++index)
    {
        x = index & 1 ? dx : dx + width + 1;
        y = index & 2 ? dy : dy + height + 1;
        outer_x = x + (index & 1 ? 20 : -20);
        outer_y = y + (index & 2 ? 15 : -15);
        inner_x = x + (index & 1 ? 3 : -3);
        inner_y = y + (index & 2 ? 2 : -2);
        if (index & 1)
        {
            if (outer_x > 0) outer_x = 0;
            if (inner_x > 0) inner_x = 0;
        }
        else
        {
            if (outer_x < 0) outer_x = 0;
            if (inner_x < 0) inner_x = 0;
        }
        if (index & 2)
        {
            if (outer_y > 0) outer_y = 0;
            if (inner_y > 0) inner_y = 0;
        }
        else
        {
            if (outer_y < 0) outer_y = 0;
            if (inner_y < 0) inner_y = 0;
        }
        packet = 0x8011C498 + 72 * index;
        point = sf_window_animation_point((uint32)x, (uint32)y);
        w_u32(packet + 52, point);
        w_u32(packet + 16, point);
        point = sf_window_animation_point((uint32)inner_x, (uint32)inner_y);
        w_u32(packet + 60, point);
        w_u32(packet + 20, point);
        w_u32(packet + 64, sf_window_animation_point((uint32)outer_x, (uint32)inner_y));
        w_u32(packet + 24, sf_window_animation_point((uint32)x, (uint32)outer_y));
        w_u32(packet + 28, sf_window_animation_point((uint32)inner_x, (uint32)outer_y));
        w_u32(packet + 56, sf_window_animation_point((uint32)outer_x, (uint32)y));
    }
    base_y = r_s16(0x80115F2E);
    base_height = r_s16(0x80115F32);
    y_sum = base_y + base_height;
    right = (uint32)(dx + width + 1);
    lower = (uint32)(dy + height);
    w_u32(0x8011C5D4, sf_window_animation_point(right, (uint32)(y_sum + 16)));
    w_u32(0x8011C5EC, sf_window_animation_point((uint32)dx, (uint32)(y_sum + 9)));
    w_u32(0x8011C5D0, sf_window_animation_point((uint32)dx, (uint32)(y_sum + 16)));
    w_u32(0x8011C5F0, sf_window_animation_point((uint32)(dx + 2), (uint32)(y_sum + 9)));
    w_u32(0x8011C5F8, sf_window_animation_point((uint32)(dx + 2), (uint32)(y_sum + 15)));
    w_u32(0x8011C5C8, sf_window_animation_point((uint32)dx, (uint32)(y_sum + 15)));
    w_u32(0x8011C5F4, sf_window_animation_point((uint32)dx, (uint32)(y_sum + 15)));
    w_u32(0x8011C614, sf_window_animation_point(right, (uint32)(y_sum + 9)));
    base_x = r_s16(0x80115F2C);
    w_u32(0x8011C5CC, sf_window_animation_point(right, (uint32)(y_sum + 15)));
    w_u32(0x8011C610, sf_window_animation_point((uint32)(dx + width - 1), (uint32)(y_sum + 9)));
    w_u32(0x8011C618, sf_window_animation_point((uint32)(dx + width - 1), (uint32)(y_sum + 15)));
    w_u32(0x8011C61C, sf_window_animation_point(right, (uint32)(y_sum + 15)));
    w_u32(0x8011C634, sf_window_animation_point((uint32)(base_x - 19), (uint32)dy));
    w_u32(0x8011C638, sf_window_animation_point((uint32)(base_x - 17), (uint32)dy));
    w_u32(0x8011C658, sf_window_animation_point((uint32)(base_x - 17), (uint32)dy));
    w_u32(0x8011C65C, sf_window_animation_point((uint32)(base_x - 10), (uint32)dy));
    w_u32(0x8011C63C, sf_window_animation_point((uint32)(base_x - 19), lower + 1));
    w_u32(0x8011C664, sf_window_animation_point((uint32)(base_x - 10), (uint32)(dy + 1)));
    w_u32(0x8011C680, sf_window_animation_point((uint32)(base_x - 10), lower));
    w_u32(0x8011C640, sf_window_animation_point((uint32)(base_x - 17), lower + 1));
    w_u32(0x8011C660, sf_window_animation_point((uint32)(base_x - 17), (uint32)(dy + 1)));
    w_u32(0x8011C67C, sf_window_animation_point((uint32)(base_x - 17), lower));
    w_u32(0x8011C684, sf_window_animation_point((uint32)(base_x - 17), lower + 1));
    w_u32(0x8011C688, sf_window_animation_point((uint32)(base_x - 10), lower + 1));
    if (width < 101)
    {
        coordinate = sf_window_animation_noise(height);
        w_u32(0x8011C148, sf_window_animation_point((uint32)dx, (uint32)coordinate));
        w_u32(0x8011C14C, sf_window_animation_point((uint32)(dx + width), (uint32)coordinate));
        coordinate = sf_window_animation_noise(height);
        w_u32(0x8011C160, sf_window_animation_point((uint32)dx, (uint32)coordinate));
        w_u32(0x8011C164, sf_window_animation_point((uint32)(dx + width), (uint32)coordinate));
    }
    else
    {
        w_u32(0x8011C148, sf_window_animation_point((uint32)(dx + 40), (uint32)dy));
        w_u32(0x8011C14C, sf_window_animation_point((uint32)(dx + width - 40), (uint32)dy));
        w_u32(0x8011C160, sf_window_animation_point((uint32)(dx + 40), lower));
        w_u32(0x8011C164, sf_window_animation_point((uint32)(dx + width - 40), lower));
    }
    if (height < 71)
    {
        coordinate = sf_window_animation_noise(height);
        w_u32(0x8011C178, sf_window_animation_point((uint32)dx, (uint32)coordinate));
        w_u32(0x8011C17C, sf_window_animation_point((uint32)(dx + width), (uint32)coordinate));
        coordinate = sf_window_animation_noise(height);
        w_u32(0x8011C190, sf_window_animation_point((uint32)dx, (uint32)coordinate));
        w_u32(0x8011C194, sf_window_animation_point((uint32)(dx + width), (uint32)coordinate));
    }
    else
    {
        w_u32(0x8011C178, sf_window_animation_point((uint32)dx, (uint32)(dy + 30)));
        w_u32(0x8011C17C, sf_window_animation_point((uint32)dx, lower - 30));
        w_u32(0x8011C190, sf_window_animation_point((uint32)(dx + width), (uint32)(dy + 30)));
        w_u32(0x8011C194, sf_window_animation_point((uint32)(dx + width), lower - 30));
    }
    base_x = r_s16(0x80115F2C);
    x5 = base_x - 18 + (sint32)(5 * phase) / 12;
    x7 = base_x - 18 + (sint32)(7 * phase) / 12;
    phase_signed = (sint32)phase;
    x_tail = base_x - (phase_signed / 3 + 18);
    for (index = 0; index < 9; ++index)
    {
        row = (sint32)index - 4;
        coordinate = (sint32)((uint32)row * (uint32)height) / 10;
        packet = 0x8011C198 + 24 * index;
        w_u32(packet + 16, sf_window_animation_point((uint32)(index & 1 ? x5 : x7), (uint32)coordinate));
        w_u32(packet + 20, sf_window_animation_point((uint32)x_tail, (uint32)coordinate));
    }
    base_y = r_s16(0x80115F2E);
    base_height = r_s16(0x80115F32);
    y_sum = base_y + base_height;
    for (index = 0; index < 9; ++index)
    {
        row = (sint32)index - 4;
        coordinate = (sint32)((uint32)row * (uint32)width) / 10;
        packet = 0x8011C270 + 24 * index;
        w_u32(packet + 16, sf_window_animation_point((uint32)coordinate, (uint32)(y_sum + phase_signed / 4 + 15)));
        value = (uint32)(y_sum + 15) - (uint32)(index & 1 ? phase_signed / 3 : phase_signed / 2);
        w_u32(packet + 20, sf_window_animation_point((uint32)coordinate, value));
    }
    base_x = r_s16(0x80115F2C);
    base_y = r_s16(0x80115F2E);
    base_height = r_s16(0x80115F32);
    y_sum = base_y + base_height;
    w_u32(0x8011C850, (uint16)(base_x - 17));
    w_u32(0x8011C86C, (uint32)(y_sum + 15) << 16);
    value = (uint16)(base_x + (sint32)(9 * phase) / 12 - 17);
    w_u32(0x8011C854, value | 0x30000);
    w_u32(0x8011C858, value | 0xFFFD0000);
    point = ((uint32)(y_sum + 15) - (uint32)((sint32)(7 * phase) / 12)) << 16;
    w_u32(0x8011C870, point | 4);
    w_u32(0x8011C874, point | 0xFFFC);
    sub_80040F04(phase);
    switch (phase)
    {
    case 0:
        w_u32(0x8011C358, 0);
        break;
    case 3:
        w_u32(0x8011C374, 0x04000400);
        w_u32(0x8011C370, 0x04000400);
        // fall through
    case 1:
    case 2:
        coordinate = r_s16(0x80115F2E) - 20;
        coordinate = (sint32)((uint32)coordinate * phase) / 4;
        w_u32(0x8011C35C, (uint32)coordinate << 16);
        break;
    case 4:
        point = (uint32)(r_s16(0x80115F2E) - 20) << 16;
        w_u32(0x8011C35C, point);
        w_u32(0x8011C374, point | 1);
        w_u32(0x8011C370, point | 1);
        break;
    case 6:
        w_u32(0x8011C38C, 0x04000400);
        w_u32(0x8011C388, 0x04000400);
        // fall through
    case 5:
        point = (uint32)(r_s16(0x80115F2E) - 20) << 16;
        w_u32(0x8011C374, ((25 * (phase - 4)) & 0xFFFF) | point);
        break;
    case 7:
        base_x = r_s16(0x80115F2C);
        base_width = r_s16(0x80115F30);
        base_y = r_s16(0x80115F2E);
        value = (uint16)(base_x + base_width + 16);
        w_u32(0x8011C374, value | ((uint32)(base_y - 20) << 16));
        point = value | ((uint32)(base_y - 19) << 16);
        w_u32(0x8011C38C, point);
        w_u32(0x8011C388, point);
        break;
    case 8:
        base_x = r_s16(0x80115F2C);
        base_width = r_s16(0x80115F30);
        w_u32(0x8011C3A4, 0x04000400);
        w_u32(0x8011C3A0, 0x04000400);
        base_y = r_s16(0x80115F2E);
        point = (uint32)((base_y - 20) / 2) << 16;
        w_u32(0x8011C38C, (uint16)(base_x + base_width + 16) | point);
        break;
    case 9:
        base_x = r_s16(0x80115F2C);
        base_width = r_s16(0x80115F30);
        point = (uint16)(base_x + base_width + 16) | 0xFFFA0000;
        w_u32(0x8011C3A4, point);
        w_u32(0x8011C3A0, point);
        w_u32(0x8011C38C, point);
        break;
    case 10:
        base_x = r_s16(0x80115F2C);
        base_width = r_s16(0x80115F30);
        w_u32(0x8011C3A0, (uint16)(base_x + base_width + 11) | 0xFFFB0000);
        w_u32(0x8011C3A4, (uint16)(base_x + base_width + 41) | 0xFFFB0000);
        break;
    }
    w_u32(0x8011C358, (uint32)(dy - 1) << 16);
    return 1;
}

static sint32 sf_93ac0_signed_scale(sint32 value, uint32 shift)
{
    if (value >= 0)
        return value >> shift;
    sint32 magnitude = (sint32)(0 - (uint32)value);
    return (sint32)(0 - (uint32)(magnitude >> shift));
}

static sint32 sf_shadow_bounds_values(uint32 actor, uint32 centre, uint32 vertices, sint32 count, uint32 *native_centre, uint32 (*native_vertices)[3])
{
    uint32 object, position_address, offset, node, value, template_words[8];
    uint32 bounds[8], selectors[5], radii[5][4], position[4], seed[4];
    uint32 x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
    sint32 orientation[3], rotated[3], axis_x[3], axis_z[3];
    sint32 extent_x[3], extent_z[3], half_x[3], half_z[3];
    sint32 middle_x[3], middle_z[3], width, depth, min_x, max_x, min_z, max_z;
    MATRIX basis, transposed;
    sint32 index, component;

    if ((uint32)r_u8(actor + 34) - 1 >= 2)
        return 0;
    object = r_u32(actor + 8);
    if (!(r_u32(r_u32(object + 16) + 40) & 0x400000))
        return 0;
    if (r_u8(object + 8) & 0x10)
        return 0;
    if (!r_u32(actor + 12))
        return 0;
    for (index = 0; index < 8; ++index)
        bounds[index] = r_u32(0x800134B0 + 4 * index);
    for (index = 0; index < 5; ++index)
        selectors[index] = r_u32(0x800134D0 + 4 * index);
    for (index = 0; index < 5; ++index)
        for (component = 0; component < 4; ++component)
            radii[index][component] = r_u32(0x800134E4 + 16 * index + 4 * component);
    for (index = 0; index < 8; ++index)
        template_words[index] = r_u32(0x80013534 + 4 * index);
    memcpy(&transposed, template_words, sizeof(transposed));
    position_address = r_u32(actor + 12);
    for (index = 0; index < 4; ++index)
        position[index] = r_u32(position_address + 4 * index);
    for (index = 0; index < 4; ++index)
        seed[index] = r_u32(0x80013554 + 4 * index);
    orientation[0] = r_s16(r_u32(r_u32(actor + 8) + 12) + 4);
    orientation[1] = r_s16(r_u32(r_u32(actor + 8) + 12) + 10);
    orientation[2] = r_s16(r_u32(r_u32(actor + 8) + 12) + 16);
    orientation[1] = (sint32)(0 - (uint32)orientation[1]);
    if (orientation[1])
    {
        orientation[1] = 0;
        sf_vector_normalize_native(orientation);
    }
    basis.m[0][0] = (sint16)orientation[2];
    basis.m[0][1] = (sint16)seed[0];
    basis.m[0][2] = (sint16)orientation[0];
    basis.m[1][0] = 0;
    basis.m[1][1] = (sint16)seed[1];
    basis.m[1][2] = (sint16)orientation[1];
    basis.m[2][0] = (sint16)(0 - (uint32)orientation[0]);
    basis.m[2][1] = (sint16)seed[2];
    basis.m[2][2] = (sint16)orientation[2];
    // define the original matrix's three unproduced translation words
    basis.t[0] = 0;
    basis.t[1] = 0;
    basis.t[2] = 0;
    TransposeMatrix(&basis, &transposed);
    transposed.t[0] = basis.t[0];
    transposed.t[1] = basis.t[1];
    transposed.t[2] = basis.t[2];
    SetRotMatrix(&transposed);
    SetTransMatrix(&transposed);
    min_x = (sint32)bounds[0];
    max_x = (sint32)bounds[4];
    min_z = (sint32)bounds[2];
    max_z = (sint32)bounds[6];
    for (index = 0; index < 5; ++index)
    {
        uint32 dx, dy, dz;
        sint32 low_x, high_x, low_z, high_z;
        offset = selectors[index] << 2;
        node = r_u32(offset + r_u32(r_u32(actor + 8) + 24));
        dx = r_u32(node + 20);
        node = r_u32(offset + r_u32(r_u32(actor + 8) + 24));
        dy = r_u32(node + 24);
        node = r_u32(offset + r_u32(r_u32(actor + 8) + 24));
        dz = r_u32(node + 28);
        dx -= position[0];
        dz -= position[2];
        dy = 0 - dy - position[1];
        xport_gte_write_data(0, (uint16)dx | ((uint32)(uint16)dy << 16));
        xport_gte_write_data(1, (seed[1] & 0xFFFF0000) | (uint16)dz);
        xport_gte_execute(0x486012);
        rotated[0] = (sint32)xport_gte_read_data(9);
        rotated[1] = (sint32)xport_gte_read_data(10);
        rotated[2] = (sint32)xport_gte_read_data(11);
        high_x = (sint32)((uint32)rotated[0] + radii[index][0]);
        high_z = (sint32)((uint32)rotated[2] + radii[index][2]);
        low_x = (sint32)((uint32)rotated[0] - radii[index][0]);
        low_z = (sint32)((uint32)rotated[2] - radii[index][2]);
        if (max_x < high_x) max_x = high_x;
        if (low_x < min_x) min_x = low_x;
        if (max_z < high_z) max_z = high_z;
        if (low_z < min_z) min_z = low_z;
    }
    axis_x[0] = basis.m[0][0];
    axis_x[1] = basis.m[1][0];
    axis_x[2] = basis.m[2][0];
    axis_z[0] = basis.m[0][2];
    axis_z[1] = basis.m[1][2];
    axis_z[2] = basis.m[2][2];
    width = (sint32)((uint32)max_x - (uint32)min_x) / 2;
    depth = (sint32)((uint32)max_z - (uint32)min_z) / 2;
    for (component = 0; component < 3; ++component)
    {
        sint32 x = axis_x[component], z = axis_z[component];
        if (component != 1)
        {
            x = (sint32)((uint32)x * (uint32)width);
            z = (sint32)((uint32)z * (uint32)depth);
        }
        extent_x[component] = sf_93ac0_signed_scale(x, 12);
        extent_z[component] = sf_93ac0_signed_scale(z, 12);
    }
    width = (sint32)((uint32)max_x + (uint32)min_x) / 2;
    depth = (sint32)((uint32)max_z + (uint32)min_z) / 2;
    for (component = 0; component < 3; ++component)
    {
        sint32 x = axis_x[component], z = axis_z[component];
        if (component != 1)
        {
            x = (sint32)((uint32)x * (uint32)width);
            z = (sint32)((uint32)z * (uint32)depth);
        }
        middle_x[component] = sf_93ac0_signed_scale(x, 12);
        middle_z[component] = sf_93ac0_signed_scale(z, 12);
    }
    for (component = 0; component < 3; ++component)
        {
            if (native_centre)
                native_centre[component] = (uint32)middle_x[component] + (uint32)middle_z[component];
            else
                w_u32(centre + 4 * component, (uint32)middle_x[component] + (uint32)middle_z[component]);
        }
    half_x[0] = sf_93ac0_signed_scale(extent_x[0], 1);
    half_x[1] = extent_x[1];
    half_x[2] = sf_93ac0_signed_scale(extent_x[2], 1);
    half_z[0] = sf_93ac0_signed_scale(extent_z[0], 1);
    half_z[1] = extent_z[1];
    half_z[2] = sf_93ac0_signed_scale(extent_z[2], 1);
    if (count == 6 || count == 8)
    {
        for (component = 0; component < 3; ++component)
            {
                if (native_vertices)
                    native_vertices[0][component] = (uint32)extent_z[component] - (uint32)half_x[component];
                else
                    w_u32(vertices + 4 * component, (uint32)extent_z[component] - (uint32)half_x[component]);
            }
        for (component = 0; component < 3; ++component)
            {
                if (native_vertices)
                    native_vertices[1][component] = (uint32)extent_z[component] + (uint32)half_x[component];
                else
                    w_u32(vertices + 16 + 4 * component, (uint32)extent_z[component] + (uint32)half_x[component]);
            }
        if (count == 6)
        {
            {
                if (native_vertices)
                    native_vertices[2][0] = extent_x[0];
                else
                    w_u32(vertices + 32, extent_x[0]);
            }
            {
                if (native_vertices)
                    native_vertices[2][1] = extent_x[1];
                else
                    w_u32(vertices + 36, extent_x[1]);
            }
            {
                if (native_vertices)
                    native_vertices[2][2] = extent_x[2];
                else
                    w_u32(vertices + 40, extent_x[2]);
            }
            // define the original unproduced fourth word of vertex two
            if (!native_vertices)
                w_u32(vertices + 44, 0);
            x0 = (native_vertices ? native_vertices[0][0] : r_u32(vertices)); y0 = (native_vertices ? native_vertices[0][1] : r_u32(vertices + 4)); z0 = (native_vertices ? native_vertices[0][2] : r_u32(vertices + 8));
            {
                if (native_vertices)
                    native_vertices[3][0] = 0 - x0;
                else
                    w_u32(vertices + 48, 0 - x0);
            }
            x1 = (native_vertices ? native_vertices[1][0] : r_u32(vertices + 16));
            {
                if (native_vertices)
                    native_vertices[3][2] = 0 - z0;
                else
                    w_u32(vertices + 56, 0 - z0);
            }
            y1 = (native_vertices ? native_vertices[1][1] : r_u32(vertices + 20));
            {
                if (native_vertices)
                    native_vertices[4][0] = 0 - x1;
                else
                    w_u32(vertices + 64, 0 - x1);
            }
            z1 = (native_vertices ? native_vertices[1][2] : r_u32(vertices + 24));
            {
                if (native_vertices)
                    native_vertices[3][1] = y0;
                else
                    w_u32(vertices + 52, y0);
            }
            {
                if (native_vertices)
                    native_vertices[4][1] = y1;
                else
                    w_u32(vertices + 68, y1);
            }
            x2 = (native_vertices ? native_vertices[2][0] : r_u32(vertices + 32));
            {
                if (native_vertices)
                    native_vertices[4][2] = 0 - z1;
                else
                    w_u32(vertices + 72, 0 - z1);
            }
            {
                if (native_vertices)
                    native_vertices[5][0] = 0 - x2;
                else
                    w_u32(vertices + 80, 0 - x2);
            }
            z2 = (native_vertices ? native_vertices[2][2] : r_u32(vertices + 40)); y2 = (native_vertices ? native_vertices[2][1] : r_u32(vertices + 36));
            {
                if (native_vertices)
                    native_vertices[5][1] = y2;
                else
                    w_u32(vertices + 84, y2);
            }
            {
                if (native_vertices)
                    native_vertices[5][2] = 0 - z2;
                else
                    w_u32(vertices + 88, 0 - z2);
            }
        }
        else
        {
            for (component = 0; component < 3; ++component)
                {
                    if (native_vertices)
                        native_vertices[2][component] = (uint32)extent_x[component] + (uint32)half_z[component];
                    else
                        w_u32(vertices + 32 + 4 * component, (uint32)extent_x[component] + (uint32)half_z[component]);
                }
            for (component = 0; component < 3; ++component)
                {
                    if (native_vertices)
                        native_vertices[3][component] = (uint32)extent_x[component] - (uint32)half_z[component];
                    else
                        w_u32(vertices + 48 + 4 * component, (uint32)extent_x[component] - (uint32)half_z[component]);
                }
            x0 = (native_vertices ? native_vertices[0][0] : r_u32(vertices)); y0 = (native_vertices ? native_vertices[0][1] : r_u32(vertices + 4)); z0 = (native_vertices ? native_vertices[0][2] : r_u32(vertices + 8));
            {
                if (native_vertices)
                    native_vertices[4][0] = 0 - x0;
                else
                    w_u32(vertices + 64, 0 - x0);
            }
            x1 = (native_vertices ? native_vertices[1][0] : r_u32(vertices + 16));
            {
                if (native_vertices)
                    native_vertices[4][1] = y0;
                else
                    w_u32(vertices + 68, y0);
            }
            y1 = (native_vertices ? native_vertices[1][1] : r_u32(vertices + 20));
            {
                if (native_vertices)
                    native_vertices[4][2] = 0 - z0;
                else
                    w_u32(vertices + 72, 0 - z0);
            }
            z1 = (native_vertices ? native_vertices[1][2] : r_u32(vertices + 24));
            {
                if (native_vertices)
                    native_vertices[5][0] = 0 - x1;
                else
                    w_u32(vertices + 80, 0 - x1);
            }
            x2 = (native_vertices ? native_vertices[2][0] : r_u32(vertices + 32));
            {
                if (native_vertices)
                    native_vertices[5][1] = y1;
                else
                    w_u32(vertices + 84, y1);
            }
            y2 = (native_vertices ? native_vertices[2][1] : r_u32(vertices + 36));
            {
                if (native_vertices)
                    native_vertices[5][2] = 0 - z1;
                else
                    w_u32(vertices + 88, 0 - z1);
            }
            z2 = (native_vertices ? native_vertices[2][2] : r_u32(vertices + 40));
            {
                if (native_vertices)
                    native_vertices[6][0] = 0 - x2;
                else
                    w_u32(vertices + 96, 0 - x2);
            }
            x3 = (native_vertices ? native_vertices[3][0] : r_u32(vertices + 48));
            {
                if (native_vertices)
                    native_vertices[6][1] = y2;
                else
                    w_u32(vertices + 100, y2);
            }
            y3 = (native_vertices ? native_vertices[3][1] : r_u32(vertices + 52));
            {
                if (native_vertices)
                    native_vertices[6][2] = 0 - z2;
                else
                    w_u32(vertices + 104, 0 - z2);
            }
            z3 = (native_vertices ? native_vertices[3][2] : r_u32(vertices + 56));
            {
                if (native_vertices)
                    native_vertices[7][0] = 0 - x3;
                else
                    w_u32(vertices + 112, 0 - x3);
            }
            {
                if (native_vertices)
                    native_vertices[7][1] = y3;
                else
                    w_u32(vertices + 116, y3);
            }
            {
                if (native_vertices)
                    native_vertices[7][2] = 0 - z3;
                else
                    w_u32(vertices + 120, 0 - z3);
            }
        }
    }
    else if (count == 4)
    {
        for (component = 0; component < 3; ++component)
            {
                if (native_vertices)
                    native_vertices[0][component] = (uint32)extent_z[component] - (uint32)extent_x[component];
                else
                    w_u32(vertices + 4 * component, (uint32)extent_z[component] - (uint32)extent_x[component]);
            }
        {
            if (native_vertices)
                native_vertices[1][0] = (uint32)extent_z[0] + (uint32)extent_x[0];
            else
                w_u32(vertices + 16, (uint32)extent_z[0] + (uint32)extent_x[0]);
        }
        y0 = (native_vertices ? native_vertices[0][1] : r_u32(vertices + 4));
        {
            if (native_vertices)
                native_vertices[1][1] = (uint32)extent_z[1] + (uint32)extent_x[1];
            else
                w_u32(vertices + 20, (uint32)extent_z[1] + (uint32)extent_x[1]);
        }
        x0 = (native_vertices ? native_vertices[0][0] : r_u32(vertices)); z0 = (native_vertices ? native_vertices[0][2] : r_u32(vertices + 8));
        {
            if (native_vertices)
                native_vertices[2][1] = y0;
            else
                w_u32(vertices + 36, y0);
        }
        {
            if (native_vertices)
                native_vertices[2][0] = 0 - x0;
            else
                w_u32(vertices + 32, 0 - x0);
        }
        x1 = (native_vertices ? native_vertices[1][0] : r_u32(vertices + 16));
        {
            if (native_vertices)
                native_vertices[1][2] = (uint32)extent_z[2] + (uint32)extent_x[2];
            else
                w_u32(vertices + 24, (uint32)extent_z[2] + (uint32)extent_x[2]);
        }
        y1 = (native_vertices ? native_vertices[1][1] : r_u32(vertices + 20));
        {
            if (native_vertices)
                native_vertices[2][2] = 0 - z0;
            else
                w_u32(vertices + 40, 0 - z0);
        }
        z1 = (native_vertices ? native_vertices[1][2] : r_u32(vertices + 24));
        {
            if (native_vertices)
                native_vertices[3][0] = 0 - x1;
            else
                w_u32(vertices + 48, 0 - x1);
        }
        {
            if (native_vertices)
                native_vertices[3][1] = y1;
            else
                w_u32(vertices + 52, y1);
        }
        {
            if (native_vertices)
                native_vertices[3][2] = 0 - z1;
            else
                w_u32(vertices + 56, 0 - z1);
        }
    }
    else
        return 0;
    for (index = 0; index < count; ++index)
        for (component = 0; component < 3; ++component)
        {
            value = (native_vertices ? native_vertices[index][component] : r_u32(vertices + 16 * index + 4 * component));
            value += (native_centre ? native_centre[component] : r_u32(centre + 4 * component));
            {
                if (native_vertices)
                    native_vertices[index][component] = value;
                else
                    w_u32(vertices + 16 * index + 4 * component, value);
            }
        }
    return 1;
}

sint32 sub_80093AC0(uint32 actor, uint32 centre, uint32 vertices, sint32 count)
{
    FUNCTION_MARKER(0x80093AC0, "SCUS_942.40");
    return sf_shadow_bounds_values(actor, centre, vertices, count, NULL, NULL);
}

sint32 sf_shadow_bounds_native(uint32 actor, uint32 center[3], uint32 vertices[8][3], sint32 count)
{
    return sf_shadow_bounds_values(actor, 0, 0, count, center, vertices);
}

static void sf_actor_damage_values(sint16 victim, sint16 source, sint16 effect, sint32 damage,
    sint32 impact, uint32 enabled, uint32 position, uint32 direction,
    const uint32 *native_position, const uint32 *native_direction)
{
    uint32 table, actor, initial_health, health, player, source_actor, row, state, flags, source_mode;
    uint32 eligible, apply_damage = 1u, protected, route, callback, body, value, kind;
    sint32 reaction, identity, shield, amount, animation, route_reaction;
    sint32 vector[4], impulse[3];
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)victim + 52u);
    initial_health = r_u32(actor + 24u);
    player = r_u32(0x80116AB0u);
    reaction = r_s16(initial_health + 14u);
    if ((uint32)source == player && r_u8(actor + 34u) == 2u)
        sub_80066D74(victim);
    if (source < 0)
        source_mode = 0u;
    else
    {
        table = r_u32(0x80115CCCu);
        source_actor = r_u32(table + 76u * (uint32)source + 52u);
        identity = r_s16(source_actor + 2u);
        player = r_u32(0x80116AB0u);
        if ((uint32)identity == player)
            source_mode = r_u32(0x80115FB8u);
        else
        {
            row = table + 76u * (uint32)identity;
            source_mode = r_u8(row + 36u);
            if (!source_mode)
            {
                flags = r_u32(row + 36u) & 0x3000u;
                source_mode = flags == 0x1000u ? 19u : flags == 0x2000u ? 20u : 0u;
            }
        }
    }
    if (enabled && source_mode != 16u)
    {
        if (native_position || native_direction)
            sf_actor_damage_quad_native(victim, position, direction, native_position, native_direction);
        else
            sub_80069BF8(victim, position, direction);
    }
    health = r_u32(actor + 24u);
    if (r_s16(health + 8u) == 32767 && r_u8(actor + 34u) == 2u && reaction != 18)
        goto override_impact;
    health = r_u32(actor + 24u);
    if (!r_s16(health + 6u))
        goto regular_impact;
    identity = r_s16(actor + 2u);
    player = r_u32(0x80116AB0u);
    if ((uint32)identity != player)
    {
        table = r_u32(0x80115CCCu);
        flags = r_u32(table + 76u * (uint32)identity + 36u);
        if (!(flags & 0x4000u) && (uint32)victim != player)
            goto regular_impact;
    }
    player = r_u32(0x80116AB0u);
    if ((uint32)source == player && r_u32(0x80115E80u) && damage >= 0)
        goto regular_impact;
    if (source == -1 && reaction != 77)
        goto regular_impact;
    if (source_mode - 16u < 2u || source_mode == 19u || damage == 32767)
        goto regular_impact;
override_impact:
    impact = 23;
    goto impact_dispatch;
regular_impact:
    if (r_u8(actor + 34u) == 2u)
    {
        identity = r_s16(actor + 2u);
        player = r_u32(0x80116AB0u);
        flags = 0u;
        if ((uint32)identity != player)
        {
            table = r_u32(0x80115CCCu);
            flags = r_u32(table + 76u * (uint32)identity + 36u) & 0x4000u;
        }
        if (((uint32)identity == player || flags) && reaction == 17)
        {
            health = r_u32(actor + 24u);
            w_u16(health + 6u, 0u);
        }
    }
impact_dispatch:
    if (reaction != 77 && reaction != 18 && reaction != 82)
    {
        if (native_position)
            sf_actor_impact_vectors_native(source, actor, impact, native_position, native_direction);
        else if (native_direction)
            sf_actor_impact_direction_native(source, actor, impact, position, native_direction);
        else
            sub_8006784C(source, actor, impact, position, direction);
    }
    health = r_u32(actor + 24u);
    value = r_u16(health + 8u);
    if (((value + 1u) & 0xFFFFu) < 2u)
        return;
    eligible = 1u;
    if ((sint16)value == 32767)
    {
        eligible = 0u;
        if (reaction == 18)
        {
            state = r_u32(actor + 28u);
            if (state && r_u8(state + 82u) == 9u)
                eligible = 1u;
        }
    }
    if (!eligible)
        goto final_event;
    if (damage < 0)
        damage = (sint32)(0u - (uint32)damage);
    if (impact == 23)
    {
        health = r_u32(actor + 24u);
        player = r_u32(0x80116AB0u);
        shield = r_s16(health + 6u);
        protected = 0u;
        if ((uint32)source == player)
        {
            sub_80068720((uint16)victim);
            player = r_u32(0x80116AB0u);
            if ((uint32)source == player && r_u8(0x801168D1u))
                protected = 1u;
        }
        if (!protected)
        {
            apply_damage = 0u;
            shield = (sint32)((uint32)shield - (uint32)damage);
        }
        if (shield <= 0)
        {
            kind = r_u8(actor + 34u);
            shield = 0;
            if (kind == 2u)
            {
                identity = r_s16(actor + 2u);
                table = r_u32(0x80115CCCu);
                row = table + 76u * (uint32)identity;
                flags = r_u32(row + 36u);
                w_u32(row + 36u, flags & ~0x4000u);
            }
        }
        health = r_u32(actor + 24u);
        w_u16(health + 6u, shield);
    }
    if (apply_damage)
    {
        health = r_u32(actor + 24u);
        amount = r_s16(health + 8u);
        if (damage < amount && amount != 32767)
        {
            value = r_u16(initial_health + 8u);
            w_u16(initial_health + 8u, value - (uint32)damage);
        }
        else if (sub_8005A688() && (uint32)victim == r_u32(0x80116AB0u))
        {
            health = r_u32(actor + 24u);
            w_u16(health + 8u, 150u);
        }
        else
            w_u16(initial_health + 8u, 0u);
    }
    health = r_u32(actor + 24u);
    if (r_s16(health + 8u))
        goto survival;
    if (!r_u32(actor + 16u))
    {
        sub_80069980(victim);
        goto death_callback;
    }
    player = r_u32(0x80116AB0u);
    route = 0u;
    if ((uint32)victim == player)
    {
        sub_80028F3C(victim, 13);
        w_u8(0x80116B7Cu, 0u);
    }
    else
    {
        route_reaction = sf_actor_death_route_native(victim, source, vector);
        if (route_reaction)
        {
            reaction = route_reaction;
            route = 1u;
        }
    }
    player = r_u32(0x80116AB0u);
    animation = reaction;
    if ((uint32)victim != player && !route &&
        (r_u32(r_u32(actor + 16u)) & 2u) &&
        ((uint32)reaction - 15u < 2u || reaction == 18))
    {
        if (randPSX() % 100 >= 41)
            animation = randPSX() % 6 + 101;
    }
    sub_80028F3C(victim, animation);
    if (route || reaction == 17)
    {
        kind = r_u8(actor + 34u);
        if (kind - 1u < 2u)
        {
            if (route)
            {
                impulse[0] = vector[0];
                impulse[1] = vector[1];
                impulse[2] = vector[2];
                body = r_u32(actor + 12u);
                w_u32(body + 96u, 0u);
                body = r_u32(actor + 12u);
                w_u32(body + 100u, 0u);
                body = r_u32(actor + 12u);
                w_u32(body + 104u, 0u);
            }
            else
            {
                if (source == -1)
                    sf_actor_relative_position_native(0x80135D78u, actor, vector);
                else
                {
                    table = r_u32(0x80115CCCu);
                    source_actor = r_u32(table + 76u * (uint32)source + 52u);
                    if (native_position)
                        sf_actor_relative_vectors_native(native_position, source_actor, vector);
                    else
                        sf_actor_relative_position_native(position, source_actor, vector);
                    vector[0] = (sint32)(0u - (uint32)vector[0]);
                    vector[2] = (sint32)(0u - (uint32)vector[2]);
                }
                vector[1] = 0;
                sf_vector_normalize_native(vector);
                impulse[0] = sub_800C6D4C(vector[0], -98304);
                impulse[1] = sub_800C6D4C(vector[1], -98304);
                impulse[2] = sub_800C6D4C(vector[2], -98304);
                impulse[1] = (sint32)((uint32)impulse[1] + (source == -1 ? 131072u : 114688u));
            }
            body = r_u32(actor + 12u);
            value = r_u32(body + 112u);
            w_u32(body + 112u, value + (uint32)impulse[0]);
            body = r_u32(actor + 12u);
            value = r_u32(body + 116u);
            w_u32(body + 116u, value + (uint32)impulse[1]);
            body = r_u32(actor + 12u);
            value = r_u32(body + 120u);
            w_u32(body + 120u, value + (uint32)impulse[2]);
        }
    }
death_callback:
    callback = r_u32(0x80116010u);
    goto invoke_callback;
survival:
    kind = r_u8(actor + 34u);
    if (kind - 1u < 2u)
    {
        vector[0] = r_s32(0x800120A4u);
        vector[1] = r_s32(0x800120A8u);
        vector[2] = r_s32(0x800120ACu);
        vector[3] = r_s32(0x800120B0u);
        if (source != -1)
        {
            table = r_u32(0x80115CCCu);
            source_actor = r_u32(table + 76u * (uint32)source + 52u);
            if (native_position)
                sf_actor_relative_vectors_native(native_position, source_actor, vector);
            else
                sf_actor_relative_position_native(position, source_actor, vector);
        }
        identity = r_s16(actor + 2u);
        player = r_u32(0x80116AB0u);
        if ((uint32)identity == player)
        {
            if (!r_u8(0x801169C0u))
            {
                sub_8006BC98(1, randPSX() % 5 + 53, actor, 0);
                identity = r_s16(actor + 2u);
            }
            player = r_u32(0x80116AB0u);
            if ((uint32)identity == player)
            {
                if (r_u8(0x801169C0u))
                    goto survival_callback;
                if (vector[0] || vector[1] || vector[2])
                    sf_actor_aim_direction_native(actor, vector, 0u);
                else
                    sub_8007EFD0(actor);
                goto survival_callback;
            }
        }
        if (vector[0] || vector[1] || vector[2])
            sf_actor_aim_direction_native(actor, vector, 1u);
    }
survival_callback:
    callback = r_u32(0x8011600Cu);
invoke_callback:
    if (callback)
        sf_actor_damage_callback_native(callback, victim, effect);
final_event:
    if (eligible || r_u8(actor + 34u) == 14u)
        sub_80015364(13u, 4u, effect, victim, 0, 0, 0, 0);
}

void sub_80068770(sint16 victim, sint16 source, sint16 effect, sint32 damage, sint32 impact,
    uint32 enabled, uint32 position, uint32 direction)
{
    FUNCTION_MARKER(0x80068770u, "SCUS_942.40");
    sf_actor_damage_values(victim, source, effect, damage, impact, enabled, position, direction, NULL, NULL);
}

void sf_actor_damage_vectors_native(sint16 identity, sint16 source, sint16 effect, sint32 damage,
    uint32 mode, uint32 enabled, const uint32 position[4], const uint32 direction[3])
{
    sf_actor_damage_values(identity, source, effect, damage, (sint32)mode, enabled, 0, 0, position, direction);
}

void sf_actor_damage_direction_native(sint16 victim, sint16 source, sint16 effect, sint32 damage,
    sint32 impact, uint32 enabled, uint32 position, const sint32 direction[3])
{
    sf_actor_damage_values(victim, source, effect, damage, impact, enabled, position, 0,
        NULL, (const uint32 *)direction);
}

void sub_80079AFC(uint32 entity)
{
    FUNCTION_MARKER(0x80079AFCu, "SCUS_942.40");
    uint32 node = r_u32(0x8012D724u);
    uint32 owner_model = r_u32(entity + 8u);
    uint32 position[4], other_position[3], result[20];
    uint8 geometry[72];
    uint32 backup[8], template_bounds[8], effect[4], words[4];
    uint32 state, transform, model, bounds, flags, other, count = 0;
    uint32 i, group, x, y, z;
    sint32 identity, type, offset, distance;
    bool actor, expanded;

    sub_800E95B4(50);
    position[0] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
    position[1] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
    position[2] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
    position[1] = 0u - position[1];
    state = r_u32(entity + 12u);
    for (i = 0; i < 4; ++i)
        position[i] = r_u32(state + 268u + 4u * i);
    transform = r_u32(owner_model + 12u);
    for (group = 0; group < 2; ++group)
    {
        for (i = 0; i < 4; ++i)
            words[i] = r_u32(transform + group * 16u + i * 4u);
        for (i = 0; i < 4; ++i)
            w_u32(0x80130C98u + group * 16u + i * 4u, words[i]);
    }
    w_u32(0x80130CB0u, 0u - 17u - position[1]);
    sub_800CD35C(0x80130C98u);
    w_u32(0x80128E20u, 3);
    w_u32(0x80128E28u, 0x80128E2Cu);
    x = r_u32(0x80130CACu);
    y = r_u32(0x80130CB0u);
    z = r_u32(0x80130CB4u);
    w_u32(0x8012C7B8u, x);
    w_u32(0x8012C7C0u, z);
    x = (uint32)r_s16(0x80130C9Cu);
    z = (uint32)r_s16(0x80130CA2u);
    transform = (uint32)r_s16(0x80130CA8u);
    w_u32(0x80116A34u, 0x8012FCE0u);
    w_u32(0x8012C7BCu, y);
    w_u32(0x8012C7BCu, 0u - y);
    w_u32(0x8012C7CCu, z);
    w_u32(0x8012C7C8u, x);
    w_u32(0x8012C7D0u, transform);
    w_u32(0x8012C7CCu, 0u - z);

    while (node)
    {
        model = r_u32(node);
        flags = r_u8(model + 11u);
        bounds = r_u32(model + 16u);
        if (model == owner_model || !(flags & 6u))
            goto next_node;
        if (r_u32(bounds + 116u) == 0xFFFFFFFFu)
            sub_80076990(bounds);
        other_position[0] = r_u32(r_u32(model + 12u) + 20u);
        other_position[1] = r_u32(r_u32(model + 12u) + 24u);
        other_position[2] = r_u32(r_u32(model + 12u) + 28u);
        other_position[1] = 0u - other_position[1];
        distance = sf_contact_distance_native(position, other_position);
        if (r_s16(bounds + 58u) < distance)
            goto next_node;
        if (flags & 2u)
        {
            other = r_u32(r_u32(0x80115CCCu) + 76u * (r_u16(model + 20u) & 0x3FFu) + 52u);
            x = r_u8(other + 34u);
            actor = x - 1u < 2u;
            expanded = x == 14u;
            if ((sint32)count >= 10)
                sub_800DDC34(1, 0, 0x800122E4u, 683);
            if (expanded)
            {
                x = r_u32(bounds + 16u);
                y = r_u32(bounds + 24u);
                w_u32(bounds + 16u, x + 16u);
                x = r_u32(bounds);
                w_u32(bounds + 24u, y + 16u);
                y = r_u32(bounds + 8u);
                w_u32(bounds, x - 16u);
                w_u32(bounds + 8u, y - 16u);
            }
            else if (actor)
            {
                identity = r_s16(other + 2u);
                x = r_u8(r_u32(0x80115CCCu) + 76u * (uint32)identity + 36u);
                transform = r_u32(0x8010C388u + 32u * x);
                for (i = 0; i < 8; ++i)
                    template_bounds[i] = r_u32(0x800122F0u + 4u * i);
                for (i = 0; i < 8; ++i)
                    backup[i] = r_u32(bounds + 4u * i);
                for (i = 0; i < 8; ++i)
                    w_u32(bounds + 4u * i, template_bounds[i]);
                if (transform && ((r_u32(r_u32(other + 16u)) & 0x100u) || r_s16(0x80130C88u) == 4))
                {
                    if (!(r_u32(transform + 40u) & 0x04000000u))
                        sub_800DDC34(1, 0, 0x800122E4u, 711);
                    x = (uint32)r_s16(r_u32(transform + 32u) + 18u);
                    w_u32(bounds + 24u, x + 16u);
                }
            }
            sub_80079228(other, entity, (sint32)count, (uint8)(flags & 4u));
            count += 1u;
            if (expanded)
            {
                x = r_u32(bounds + 16u);
                y = r_u32(bounds + 24u);
                w_u32(bounds + 16u, x - 16u);
                x = r_u32(bounds);
                w_u32(bounds + 24u, y - 16u);
                y = r_u32(bounds + 8u);
                w_u32(bounds, x + 16u);
                w_u32(bounds + 8u, y + 16u);
            }
            else if (actor)
            {
                for (i = 0; i < 8; ++i)
                    w_u32(bounds + 4u * i, backup[i]);
            }
            if (expanded)
                w_u16(model + 22u, 1);
        }
        if (flags & 4u)
        {
            x = r_u16(model + 20u);
            transform = r_u32(0x80115CCCu);
            other = r_u32(transform + 76u * (x & 0x3FFu) + 52u);
            identity = r_s16(other + 2u);
            type = 666;
            if (identity != 666)
            {
                x = r_u32(transform + 76u * (uint32)identity);
                type = r_s16(r_u32(0x80116B98u) + 20u * x);
            }
            offset = type == 32 ? -120 : (type == 48 || type == 37 || type == 39 || type == 90 ? 1 : -50);
            sub_80077DB0(r_u32(model + 12u), 0x8012FCE0u);
            result[18] = model;
            sf_bounds_mesh_guest_native(geometry, bounds, offset, (r_u8(model + 11u) & 8u) != 0);
            if (!sf_box_projection_native(geometry, -666, result, 0x8012C7B8u))
                goto next_node;
            sub_80077BFC(0x8010E1ECu);
            if (!sub_80077B48((uint16)result[8], (sint32)result[9], (sint32)result[10]))
                goto next_node;
            for (i = 0; i < 8; ++i)
                backup[i] = r_u32(0x8012DB60u + 4u * i);
            for (group = 0; group < 2; ++group)
            {
                for (i = 0; i < 4; ++i)
                    words[i] = r_u32(0x80130CD8u + 16u * group + 4u * i);
                for (i = 0; i < 4; ++i)
                    w_u32(0x8012DB60u + 16u * group + 4u * i, words[i]);
            }
            for (i = 0; i < 8; ++i)
                w_u32(0x80130CD8u + 4u * i, backup[i]);
            sub_80077DB0(r_u32(model + 12u), 0x8012FCE0u);
            if (!sf_box_projection_native(geometry, -666, result, 0x8012C7B8u))
                goto next_node;
            sub_80077BFC(0x8010E1ECu);
            if (!sub_80077B48((uint16)result[8], (sint32)result[9], (sint32)result[10]))
                goto next_node;
            for (i = 0; i < 4; ++i)
                effect[i] = r_u32(0x80012310u + 4u * i);
            if (other)
            {
                state = r_u32(other + 12u);
                if (state)
                    for (i = 0; i < 4; ++i)
                        effect[i] = r_u32(state + 388u + 4u * i);
            }
            if ((flags & 2u) && (effect[0] || effect[1] || effect[2]))
            {
                state = r_u32(entity + 12u);
                for (i = 0; i < 3; ++i)
                {
                    x = r_u32(state + 388u + 4u * i);
                    w_u32(state + 388u + 4u * i, x + effect[i]);
                }
            }
            identity = r_s16(other + 2u);
            type = r_s16(entity + 2u);
            sub_80015364(26u, 1u, type, identity, 0, 0, 0, 0);
        }
    next_node:
        node = r_u32(node + 8u);
    }
}
