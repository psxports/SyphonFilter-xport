#include "game_draft.h"

/* TODO Resolve external dependency signatures */

uint32 sub_80034810(void)
{
    uint32 index, source, destination, first, second, third, fourth;
    FUNCTION_MARKER(0x80034810u, "SCUS_942.40");
    for (index = 0u; index < 16u; ++index)
    {
        source = 0x80128E90u + 24u * index;
        destination = 0x80129010u + 24u * index;
        first = r_u32(source);
        second = r_u32(source + 4u);
        third = r_u32(source + 8u);
        fourth = r_u32(source + 12u);
        w_u32(destination, first);
        w_u32(destination + 4u, second);
        w_u32(destination + 8u, third);
        w_u32(destination + 12u, fourth);
        first = r_u32(source + 16u);
        second = r_u32(source + 20u);
        w_u32(destination + 16u, first);
        w_u32(destination + 20u, second);
    }
    return 0;
}
