#include "psx.h"
#include "xport.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

sint32 sub_80039A28(uint32 group)
{
    FUNCTION_MARKER(0x80039A28, "SCUS_942.40");
    uint16 position[2];
    uint32 index = 0, offset = 0, sprite, relative, sum;
    sint32 count = r_s32(group + 4);
    sint32 average_x, average_y;
    int produced = 0;
    if (count > 0)
    {
        do
        {
            ++index;
            sprite = r_u32(group + 8) + offset;
            sf_sprite_position_native(sprite, position);
            offset += 44;
            if (sprite)
                produced = 1;
            if (!produced)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80039A28: missing initial sprite position\n"));
                abort();
            }
            relative = (uint32)position[0] - r_u16(0x8012C7B0);
            sum = r_u16(group) + relative;
            w_u16(group, (uint16)sum);
            relative = (uint32)position[1] - r_u16(0x8012C7B2);
            count = r_s32(group + 4);
            sum = r_u16(group + 2) + relative;
            w_u16(group + 2, (uint16)sum);
        } while ((sint32)index < count);
    }
    average_x = r_s16(group);
    count = r_s32(group + 4);
    if (!count)
        xport_mips_break(7);
    average_x /= count;
    average_y = r_s16(group + 2);
    count = r_s32(group + 4);
    if (!count)
        xport_mips_break(7);
    average_y /= count;
    w_u16(group, (uint16)average_x);
    w_u16(group + 2, (uint16)average_y);
    return count;
}
