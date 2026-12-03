#include "game_draft.h"
#include "batch.h"

sint32 sub_800CC878(uint32 object)
{
    FUNCTION_MARKER(0x800CC878, "SCUS_942.40");
    if (!object)
        return 0;
    uint32 node = sub_800DE5E0(0x8011647C, object);
    w_u32(object, node);
    return 1;
}

sint32 sub_800CC8C0(uint32 object)
{
    FUNCTION_MARKER(0x800CC8C0, "SCUS_942.40");
    if (!object)
        return 0;
    uint32 node = r_u32(object);
    if (!node)
        return 0;
    sub_800DE6E0(0x8011647C, node);
    return 1;
}

uint32 sub_800CC908(uint32 object, uint32 coordinates, sint32 count)
{
    FUNCTION_MARKER(0x800CC908, "SCUS_942.40");
    uint32 state = sub_800DE414(12);
    uint32 pairs = sub_800DE414((uint32)count << 2);
    uint32 source = coordinates;
    uint32 destination = pairs;
    for (sint32 index = 0; index < count; ++index)
    {
        uint16 x = r_u16(source);
        uint16 y = r_u16(source + 2);
        source += 4;
        w_u16(destination, x & 63);
        w_u16(destination + 2, y & 255);
        destination += 4;
    }
    w_u32(state + 8, pairs);
    w_u8(state, count);
    sint32 choice = randPSX();
    if (!count)
        xport_mips_break(7);
    w_u16(state + 2, choice % count);
    sint32 timing = randPSX();
    w_u32(state + 4, 0);
    w_u8(state + 1, timing % 3 + 4);
    uint32 metadata = r_u32(object + 16);
    uint32 result = r_u32(metadata + 40) | 0x10000000;
    w_u32(metadata + 40, result);
    w_u32(object + 24, state);
    return result;
}
