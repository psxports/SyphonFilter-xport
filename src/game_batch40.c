#include "game_draft.h"
#include "batch.h"

/* TODO Resolve external dependency signatures */

static uint32 sf_region_at_values(uint32 position, const uint32 *native_position)
{
    uint32 node = r_u32(0x8012D724);
    while (node)
    {
        uint32 object = r_u32(node);
        uint32 region = r_u32(object + 16);
        if (r_u32(region + 40) & 0x01000000)
        {
            uint32 data = r_u32(region + 32);
            sint32 type = r_s16(data + 2);
            if (type != -1 && type != 240)
            {
                sint32 x = native_position ? (sint32)native_position[0] : r_s32(position);
                if (r_s32(region) < x && x < r_s32(region + 16))
                {
                    sint32 z = native_position ? (sint32)native_position[2] : r_s32(position + 8);
                    if (r_s32(region + 8) < z && z < r_s32(region + 24))
                        return object;
                }
            }
        }
        node = r_u32(node + 8);
    }
    return 0;
}

sint32 sub_800CCCD4(uint32 position)
{
    FUNCTION_MARKER(0x800CCCD4, "SCUS_942.40");
    return (sint32)sf_region_at_values(position, NULL);
}

uint32 sf_region_at_native(const uint32 position[3])
{
    return sf_region_at_values(0, position);
}
