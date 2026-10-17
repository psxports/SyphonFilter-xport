#include "game_draft.h"

/* TODO Resolve external dependency signatures */

sint32 sub_800CCCD4(uint32 a1)
{
    FUNCTION_MARKER(0x800CCCD4u, "SCUS_942.40");
    const sint32 *position = SF_DRAFT_PTR(sint32, a1);
    uint32 node = r_u32(0x8012D724u);
    while (node != 0u)
    {
        uint32 object = r_u32(node);
        uint32 region = r_u32(object + 16u);
        if ((r_u32(region + 40u) & 0x1000000u) != 0u)
        {
            sint32 type = r_s16(r_u32(region + 32u) + 2u);
            if (type != -1 && type != 240)
            {
                sint32 x = position[0];
                if (r_s32(region) < x && x < r_s32(region + 16u))
                {
                    sint32 z = position[2];
                    if (r_s32(region + 8u) < z && z < r_s32(region + 24u))
                        return (sint32)object;
                }
            }
        }
        node = r_u32(node + 8u);
    }
    return 0;
}
