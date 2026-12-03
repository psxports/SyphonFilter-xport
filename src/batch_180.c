#include "game_draft.h"
#include "batch.h"

uint32 sub_800CD588(uint32 object)
{
    FUNCTION_MARKER(0x800CD588, "SCUS_942.40");
    sub_800E95B4(r_u16(0x8012D69C));
    sub_800C6F44(r_u32(object + 12));
    return sub_800D1898(8192, 240);
}

uint32 sub_800CD790(uint32 object)
{
    FUNCTION_MARKER(0x800CD790, "SCUS_942.40");
    uint32 node = r_u32(object);
    if (!node)
        return 0;
    sub_800DE6E0(0x80116464, node);
    w_u32(object, 0);
    return 1;
}
