#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

void sub_800EB924(sint32 projection_distance)
{
    FUNCTION_MARKER(0x800EB924u, "SCUS_942.40");
    SetGeomScreen(projection_distance);
}

sint32 sub_800C6F08(uint16 x, sint32 y, sint32 z)
{
    FUNCTION_MARKER(0x800C6F08, "SCUS_942.40");
    if (y == (-2147483647 - 1))
        sf_native_arithmetic_exception(0x800C6F08, 0x800C6F0C);
    uint32 xy = ((uint32)-y << 16) | x;
    sf_gte_write_data(0, xy);
    sf_gte_write_data(1, z);
    sf_gte_execute(0x180001);
    return sf_gte_read_data(19);
}

uint32 sub_800CF06C(sint32 maximum_depth, sint32 horizontal_limit)
{
    FUNCTION_MARKER(0x800CF06C, "SCUS_942.40");
    // original sha256: 12ba1bd3a06a37d0025dd7fe30e6df3c1ee39846903c5f0ee23699058482c5aa
    sf_gte_write_data(0, 0);
    sf_gte_write_data(1, 0);
    sf_gte_execute(0x180001);
    sint32 depth = (sint32)sf_gte_read_data(19);
    if (depth <= 0)
        return 0;

    sint64 depth_difference = (sint64)depth - maximum_depth;
    if (depth_difference < (-2147483647 - 1) || depth_difference > 2147483647)
        xport_mips_overflow_exception(0x800CF098);
    if (depth_difference > 0)
        return 0;

    sint32 horizontal = (sint16)sf_gte_read_data(14);
    if (horizontal < 0)
        horizontal = -horizontal;
    sint64 horizontal_difference = (sint64)horizontal - horizontal_limit;
    if (horizontal_difference < (-2147483647 - 1) || horizontal_difference > 2147483647)
        xport_mips_overflow_exception(0x800CF0C4);
    if (horizontal_difference >= 0)
        return 0;

    sint64 doubled_depth = (sint64)depth + depth;
    if (doubled_depth > 2147483647)
        xport_mips_overflow_exception(0x800CF0D0);
    sint64 tripled_depth = doubled_depth + depth;
    if (tripled_depth > 2147483647)
        xport_mips_overflow_exception(0x800CF0D4);
    return (uint32)tripled_depth >> 2;
}
