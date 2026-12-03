#include "game_draft.h"
#include "batch.h"
#include <string.h>

uint32 sf_polygon_checked_add(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left + (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

uint32 sf_polygon_midpoint_xy(uint32 first, uint32 second)
{
    sint32 ax = (sint16)first, ay = (sint32)first >> 16;
    sint32 bx = (sint16)second, by = (sint32)second >> 16;
    sint32 x = ax + ((bx - ax) >> 1);
    sint32 y = ay + ((by - ay) >> 1);
    x += (by > ay) - (by < ay);
    y -= (bx > ax) - (bx < ax);
    return (uint16)x | ((uint32)y << 16);
}

uint32 sf_polygon_midpoint_uv(uint32 first, uint32 second)
{
    sint32 ax = first & 0xFF, ay = first >> 8;
    sint32 bx = second & 0xFF, by = second >> 8;
    return (ax - ((ax - bx) >> 1)) | ((ay - ((ay - by) >> 1)) << 8);
}

uint32 sf_polygon_midpoint_rgb(uint32 first, uint32 second)
{
    return (first & 0xFF000000)
        | ((((first & 0xFF0000) + (second & 0xFF0000)) >> 1) & 0xFF0000)
        | ((((first & 0xFF00) + (second & 0xFF00)) >> 1) & 0xFF00)
        | (((first & 0xFF) + (second & 0xFF)) >> 1);
}

void sub_800D5B50(uint32 polygon, uint32 *cursor, uint32 ordering_table, uint32 depth_flags)
{
    uint32 budget, packet, limit, triangle, command, index, vertex, head, old_head;
    uint32 uv[4], uv01, uv02, uv13, uv23, uv_center, uv_word0, uv_word1;
    uint32 xy[4], xy01, xy02, xy13, xy23, xy_center, diagonal0, diagonal1;
    uint32 rgb[4], rgb01, rgb02, rgb13, rgb23, rgb_center, fourth, kind;
    uint32 children[4], children_count, child_uv[4][4], child_xy[4][4], child_rgb[4][4];
    FUNCTION_MARKER(0x800D5B50, "SCUS_942.40");
    budget = sf_polygon_checked_add(depth_flags, -1, 0x800D5B9C);
    packet = *cursor;
    limit = r_u32(0x801164A0);
    if ((sint32)limit < (sint32)sf_polygon_checked_add(packet, 260, 0x800D5BB0))
    {
        w_u32(0x8011649C, packet);
        return;
    }
    command = r_u8(polygon + 7);
    w_u8(polygon + 3, 0);
    triangle = !(command & 8);
    uv[0] = r_u16(polygon + 12);
    uv[1] = r_u16(polygon + 24);
    uv[2] = r_u16(polygon + 36);
    uv[3] = r_u16(polygon + 48);
    if (triangle)
        uv[3] = r_u16(polygon + 12);
    uv01 = sf_polygon_midpoint_uv(uv[0], uv[1]);
    uv02 = sf_polygon_midpoint_uv(uv[0], uv[2]);
    uv13 = sf_polygon_midpoint_uv(uv[1], uv[3]);
    uv23 = sf_polygon_midpoint_uv(uv[2], uv[3]);
    uv_center = triangle ? sf_polygon_midpoint_uv(uv[1], uv[2]) : sf_polygon_midpoint_uv(uv[0], uv[3]);
    uv_word0 = r_u32(polygon + 12);
    uv_word1 = r_u32(polygon + 24);
    children[0] = packet;
    children[1] = packet + 52;
    children[2] = children[1] + (triangle ? 40 : 52);
    children[3] = children[2] + (triangle ? 40 : 52);
    child_uv[0][0] = (uv_word0 & 0xFFFF0000) | uv[0];
    child_uv[0][1] = (uv_word1 & 0xFFFF0000) | uv01;
    child_uv[0][2] = uv02;
    child_uv[0][3] = uv_center;
    child_uv[1][0] = (uv_word0 & 0xFFFF0000) | uv01;
    child_uv[1][1] = (uv_word1 & 0xFFFF0000) | uv[1];
    child_uv[1][2] = uv_center;
    child_uv[1][3] = uv13;
    child_uv[2][0] = (uv_word0 & 0xFFFF0000) | uv02;
    child_uv[2][1] = (uv_word1 & 0xFFFF0000) | uv_center;
    child_uv[2][2] = uv[2];
    child_uv[2][3] = uv23;
    child_uv[3][0] = (uv_word0 & 0xFFFF0000) | uv_center;
    child_uv[3][1] = (uv_word1 & 0xFFFF0000) | uv13;
    child_uv[3][2] = uv23;
    child_uv[3][3] = uv[3];
    for (index = 0; index < 4; ++index)
        for (vertex = 0; vertex < 4; ++vertex)
            w_u32(children[index] + 12 + 12 * vertex, child_uv[index][vertex]);
    xy[0] = r_u32(polygon + 8);
    xy[1] = r_u32(polygon + 20);
    xy[2] = r_u32(polygon + 32);
    xy[3] = r_u32(polygon + 44);
    if (triangle)
        xy[3] = r_u32(polygon + 8);
    xy01 = sf_polygon_midpoint_xy(xy[0], xy[1]);
    xy02 = sf_polygon_midpoint_xy(xy[2], xy[0]);
    xy13 = sf_polygon_midpoint_xy(xy[1], xy[3]);
    xy23 = sf_polygon_midpoint_xy(xy[3], xy[2]);
    if (triangle)
        xy_center = sf_polygon_midpoint_xy(xy[1], xy[2]);
    else
    {
        diagonal0 = sf_polygon_midpoint_xy(xy[0], xy[3]);
        diagonal1 = sf_polygon_midpoint_xy(xy[1], xy[2]);
        xy_center = sf_polygon_midpoint_xy(diagonal0, diagonal1);
    }
    rgb[0] = r_u32(polygon + 4);
    rgb[1] = r_u32(polygon + 16);
    rgb[2] = r_u32(polygon + 28);
    rgb[3] = r_u32(polygon + 40);
    if (triangle)
        rgb[3] = r_u32(polygon + 4);
    rgb01 = sf_polygon_midpoint_rgb(rgb[0], rgb[1]);
    rgb02 = sf_polygon_midpoint_rgb(rgb[0], rgb[2]);
    rgb13 = sf_polygon_midpoint_rgb(rgb[1], rgb[3]);
    rgb23 = sf_polygon_midpoint_rgb(rgb[2], rgb[3]);
    if (triangle)
        rgb_center = sf_polygon_midpoint_rgb(rgb[1], rgb[2]);
    else
    {
        sf_gte_write_data(25, rgb01);
        sf_gte_write_data(26, rgb02);
        diagonal0 = sf_polygon_midpoint_rgb(rgb[0], rgb[3]);
        diagonal1 = sf_polygon_midpoint_rgb(rgb[1], rgb[2]);
        rgb_center = sf_polygon_midpoint_rgb(diagonal0, diagonal1);
        rgb01 = sf_gte_read_data(25);
        rgb02 = sf_gte_read_data(26);
    }
    child_xy[0][0] = xy[0]; child_xy[0][1] = xy01; child_xy[0][2] = xy02; child_xy[0][3] = xy_center;
    child_xy[1][0] = xy01; child_xy[1][1] = xy[1]; child_xy[1][2] = xy_center; child_xy[1][3] = xy13;
    child_xy[2][0] = xy02; child_xy[2][1] = xy_center; child_xy[2][2] = xy[2]; child_xy[2][3] = xy23;
    child_xy[3][0] = xy_center; child_xy[3][1] = xy13; child_xy[3][2] = xy23; child_xy[3][3] = xy[3];
    child_rgb[0][0] = (rgb[0] & 0xF7FFFFFF) | 0x08000000;
    child_rgb[0][1] = rgb01; child_rgb[0][2] = rgb02; child_rgb[0][3] = rgb_center;
    child_rgb[1][0] = (rgb01 & 0xF7FFFFFF) | (triangle ? 0 : 0x08000000);
    child_rgb[1][1] = rgb[1]; child_rgb[1][2] = rgb_center; child_rgb[1][3] = rgb13;
    child_rgb[2][0] = (rgb02 & 0xF7FFFFFF) | (triangle ? 0 : 0x08000000);
    child_rgb[2][1] = rgb_center; child_rgb[2][2] = rgb[2]; child_rgb[2][3] = rgb23;
    child_rgb[3][0] = (rgb_center & 0xF7FFFFFF) | 0x08000000;
    child_rgb[3][1] = rgb13; child_rgb[3][2] = rgb23; child_rgb[3][3] = rgb[3];
    children_count = triangle ? 3 : 4;
    for (index = 0; index < children_count; ++index)
    {
        for (vertex = 0; vertex < 4; ++vertex)
        {
            w_u32(packet + 4 + 12 * vertex, child_rgb[index][vertex]);
            w_u32(packet + 8 + 12 * vertex, child_xy[index][vertex]);
        }
        head = ordering_table + (r_u32(0x1F800010 + 4 * index) & 0xFFFC);
        old_head = r_u32(head);
        w_u32(packet, old_head);
        w_u8(packet + 3, 12);
        w_u32(head, packet);
        w_u8(head + 3, 0);
        if (!(child_rgb[index][0] & 0x08000000))
        {
            w_u8(packet + 3, 9);
            packet += 40;
        }
        else
            packet += 52;
    }
    *cursor = packet;
    if (!(budget & 0xFF))
        return;
    for (index = 0; index < children_count; ++index)
    {
        command = r_u32(children[index] + 4);
        sf_gte_write_data(12, r_u32(children[index] + 8));
        sf_gte_write_data(13, r_u32(children[index] + 20));
        sf_gte_write_data(14, r_u32(children[index] + 32));
        fourth = r_u32(children[index] + 44);
        kind = !(command & 0x08000000);
        if (sub_800D5824(fourth, kind))
            sub_800D5B50(children[index], cursor, ordering_table, budget);
        else if (budget & 0x2000)
            sub_800D7110(children[index], cursor, ordering_table, budget);
    }
}
