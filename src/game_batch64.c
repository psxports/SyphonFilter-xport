#include "game_draft.h"

sint32 sub_8014E1B8(uint8 enabled, sint32 progress)
{
    uint32 quad, line, grid, table, point0, point1, point2, point3, packed;
    sint32 index, count, row;
    uint16 column;
    uint8 window;
    FUNCTION_MARKER(0x8014E1B8, "FULL.INIT.OVL");
    if (progress <= 0 && enabled)
    {
        quad = 0x801546FC;
        line = 0x80154960;
        grid = 0x80154C90;
        table = 0x8014C17C;
        for (index = 0; index < 17; ++index)
        {
            point0 = r_u32(table);
            point1 = r_u32(table + 4);
            point2 = r_u32(table + 8);
            point3 = r_u32(table + 12);
            sub_800C7CEC(quad, 0x005A281E, point0, point1, point2, point3);
            w_u32(quad + 4, 2);
            quad += 36;
            point0 = r_u32(table);
            w_u32(quad, 0);
            sub_800C8148(line, 0x00B4645A, point0, point2);
            w_u32(line + 4, 1);
            line += 24;
            point1 = r_u32(table + 4);
            table += 8;
            w_u32(line, 0);
            sub_800C8148(line, 0x00B4645A, point1, point3);
            w_u32(line + 4, 1);
            line += 24;
            w_u32(line, 0);
        }
        sub_8014D4F4(0);
        column = (uint16)-156;
        for (index = 0; index < 27; ++index)
        {
            row = (uint32)(index - 9) < 9 ? 83 : 70;
            sub_800C8148(grid, 0x00461E28, column | 0xFFA30000, column | (row << 16));
            w_u32(grid + 4, 7);
            grid += 24;
            column += 12;
            w_u32(grid, 0);
        }
        row = -88;
        for (index = 0; index < 16; ++index)
        {
            packed = (uint32)row << 16;
            sub_800C8148(grid, 0x00461E28, packed | 0xFF59, packed | 0xA7);
            w_u32(grid + 4, 7);
            grid += 24;
            row += 10;
            w_u32(grid, 0);
        }
        line = 0x80155098;
        for (index = 0; index < 3; ++index)
        {
            packed = ((index + 79) << 16) | 0xFFCE;
            sub_800C8148(line, 0x00FFB478, packed, packed);
            line += 24;
        }
    }
    if (enabled)
    {
        count = (uint32)progress * 17 / 12;
        quad = 0x801546FC;
        line = 0x80154960;
        for (index = 0; index < count; ++index)
        {
            if (!r_u32(quad))
                sub_800C7BB0(r_u32(0x80116964), quad);
            w_u32(quad + 12, 0x285A281E);
            quad += 36;
            if (!r_u32(line) && index != 11)
                sub_800C7BB0(r_u32(0x80116964), line);
            line += 24;
            if (!r_u32(line) && index != 15)
                sub_800C7BB0(r_u32(0x80116964), line);
            line += 24;
        }
        if (index < 17)
        {
            sub_800C7BB0(r_u32(0x80116964), quad);
            w_u32(quad + 12, 0x28FFB478);
        }
        count = (sint32)((uint32)progress * 43) / 12;
        grid = 0x80154C90;
        for (index = 0; index < count; ++index)
        {
            if (!r_u32(grid))
                sub_800C7BB0(r_u32(0x80116964), grid);
            w_u32(grid + 12, 0x40461E28);
            grid += 24;
        }
        if (index < 43)
        {
            sub_800C7BB0(r_u32(0x80116964), grid);
            w_u32(grid + 12, 0x40F0B478);
        }
    }
    else
    {
        window = r_u8(0x80115F16);
        if (window != 255)
        {
            sub_80084C30(window);
            w_u8(0x80115F16, 255);
        }
        count = (uint32)progress * 17 / 12;
        quad = 0x801546FC + 36 * (uint32)count;
        line = 0x80154960 + 48 * (uint32)count;
        for (index = count; index < 17; ++index)
        {
            if (r_u32(quad))
                sub_800C7BF8(r_u32(0x80116964), quad);
            quad += 36;
            if (r_u32(line))
                sub_800C7BF8(r_u32(0x80116964), line);
            line += 24;
            if (r_u32(line))
                sub_800C7BF8(r_u32(0x80116964), line);
            line += 24;
        }
        count = (sint32)((uint32)progress * 43) / 12;
        grid = 0x80154C90 + 24 * (uint32)count;
        for (index = count; index < 43; ++index)
        {
            if (r_u32(grid))
                sub_800C7BF8(r_u32(0x80116964), grid);
            grid += 24;
        }
        line = 0x80155098;
        for (index = 0; index < 3; ++index)
        {
            if (r_u32(line))
                sub_800C7BF8(r_u32(0x80116964), line);
            line += 24;
        }
    }
    return 1;
}
