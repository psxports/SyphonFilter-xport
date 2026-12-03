#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

static uint32 sf_menu_map_dispatch_native(uint32 callback, sint32 region, const sint32 position[3], uint32 *output)
{
    switch (callback)
    {
        case 0x8013DF9C:
            return sf_menu_batch_40.sub_8013DF9C(region, position, output);
        case 0x8013E180:
            return sf_menu_batch_40.sub_8013E180(region, position, output);
        case 0x8013E1E0:
            return sf_menu_batch_40.sub_8013E1E0(region, position, output);
        case 0x8013E240:
            return sf_menu_batch_40.sub_8013E240(region, position, output);
        case 0x8013E2A4:
            return sf_menu_batch_40.sub_8013E2A4(region, position, output);
        case 0x8013E304:
            return sf_menu_batch_40.sub_8013E304(region, position, output);
        case 0x8013E374:
            return sf_menu_batch_40.sub_8013E374(region, position, output);
        case 0x8013E3D8:
            return sf_menu_batch_40.sub_8013E3D8(region, position, output);
        case 0x8013E43C:
            return sf_menu_batch_40.sub_8013E43C(region, position, output);
        case 0x8013E4A0:
            return sf_menu_batch_40.sub_8013E4A0(region, position, output);
        case 0x8013E50C:
            return sf_menu_batch_40.sub_8013E50C(region, position, output);
        case 0x8013E570:
            return sf_menu_batch_40.sub_8013E570(region, position, output);
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native MENU map callback %08X\n", callback));
            abort();
    }
}

static uint32 sf_menu_map_vertex(uint32 mapped, sint32 x, sint32 y)
{
    uint32 horizontal = (uint32)(sint32)(sint16)mapped + (uint32)x - 57u;
    uint32 vertical = (uint32)(sint32)(sint16)(mapped >> 16) + (uint32)y - 5u;
    return (horizontal & 65535u) | (vertical << 16);
}

uint32 sub_80143780(sint32 count)
{
    sint32 level, region, position[4], corners[6], x_offset, z_offset;
    uint32 callback, player, body, model, packets, mapped, second, angle, scaled;
    uint32 direction, table, index, pass, item, selection, menu;
    FUNCTION_MARKER(0x80143780, "FULL.MENU.OVL");
    level = r_s16(0x80130C88);
    callback = r_u32(0x80146130u + ((uint32)level << 2));
    if (!callback)
    {
        packets = r_u32(0x80146454);
        item = sub_80085E04(r_u32(0x80145D80), packets + 14124u, -57, -17);
        item &= 65535u;
        w_u16(0x8014644E, item);
        if (item != 65535)
        {
            sub_8008616C(item, 8192);
            sub_80086254(r_u16(0x8014644E), 0);
            sub_80086E44(r_u16(0x8014644E), 240, 180, 180);
        }
        w_u8(0x801460DD, 255);
        w_u16(0x80145DAA, 1);
        return 1;
    }
    region = 0;
    while (region < count)
    {
        player = r_u32(0x80116B9C);
        body = r_u32(player + 12u);
        level = r_s16(0x80130C88);
        position[0] = r_s32(body);
        position[1] = r_s32(body + 4u);
        position[2] = r_s32(body + 8u);
        position[3] = r_s32(body + 12u);
        callback = r_u32(0x80146130u + ((uint32)level << 2));
        packets = r_u32(0x80146484);
        if (sf_menu_map_dispatch_native(callback, region, position, &mapped))
        {
            player = r_u32(0x80116B9C);
            w_u8(0x801460DD, region);
            model = r_u32(r_u32(player + 8u) + 12u);
            x_offset = r_s16(model + 4u);
            position[0] = (sint32)((uint32)position[0] + (uint32)x_offset);
            z_offset = r_s16(model + 16u);
            level = r_s16(0x80130C88);
            position[2] = (sint32)((uint32)position[2] + (uint32)z_offset);
            callback = r_u32(0x80146130u + ((uint32)level << 2));
            sf_menu_map_dispatch_native(callback, region, position, &second);
            position[1] = (sint16)(second >> 16) - (sint16)(mapped >> 16);
            position[0] = (sint16)second - (sint16)mapped;
            angle = (uint32)sub_800EC124(position[1], position[0]) + 256u;
            if ((sint32)angle < 0)
                angle += 4096u;
            scaled = angle << 3;
            if ((sint32)scaled >= 0)
                direction = (uint32)((sint32)scaled >> 12);
            else
                direction = 0u - (uint32)((sint32)(0u - scaled) >> 12);
            table = 0x801460ACu + 6u * direction;
            for (index = 0; index < 6; ++index)
                corners[index] = r_s8(table + index);
            for (pass = 0; pass < 2; ++pass)
            {
                w_u32(packets + 16u, sf_menu_map_vertex(mapped, corners[2], corners[3]));
                w_u32(packets + 20u, sf_menu_map_vertex(mapped, corners[0], corners[1]));
                w_u32(packets + 24u, sf_menu_map_vertex(mapped, 0, 0));
                w_u32(packets + 28u, sf_menu_map_vertex(mapped, corners[4], corners[5]));
                for (index = 0; index < 6; ++index)
                {
                    if (corners[index] > 0)
                        ++corners[index];
                    else if (corners[index] < 0)
                        --corners[index];
                }
                packets += 36u;
            }
            break;
        }
        ++region;
    }
    if (region == count)
        w_u8(0x801460DD, 255);
    selection = r_u32(0x80145DA4);
    w_u16(0x80145DAA, 1);
    sub_801407D8(127);
    menu = r_u32(0x8014629C);
    callback = r_u32(0x8013DD44u + (menu << 2));
    return sf_menu_selection_native(callback, selection, callback);
}
