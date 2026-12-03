#include "game_draft.h"

/* original sha256: 239ef77a0b0aedec851d68ba15ce9c678675ae72819fda9dd7d4a23d332d58c2 */
uint32 sub_8002D424(sint32 expected_type, uint32 objects, uint32 reference)
{
    uint32 types, row, index = 0, packed_index = 0;
    sint32 count;
    FUNCTION_MARKER(0x8002D424, "SCUS_942.40");
    count = r_s32(0x80116A5C);
    if (count <= 0)
        return count;
    types = r_u32(0x80116B98);
    row = objects;
    do
    {
        sint32 matches;
        if (index == 666)
            matches = expected_type == 666;
        else
        {
            uint32 type_index = r_u32(row);
            matches = expected_type == r_s16(types + type_index * 20u);
        }
        if (matches)
        {
            sint32 destination_index = (sint32)packed_index >> 16;
            uint32 group = r_u32(row + 40);
            uint32 destination = objects + (uint32)destination_index * 76u;
            if (reference == group)
            {
                uint16 flags = r_u16(destination + 36);
                w_u16(destination + 36, flags | 0x20);
            }
        }
        else if (index != 666)
        {
            uint32 type_index = r_u32(row);
            if (r_s16(types + type_index * 20u) == 105)
            {
                sint32 destination_index = (sint32)packed_index >> 16;
                uint32 group = r_u32(row + 40);
                uint32 destination = objects + (uint32)destination_index * 76u;
                if (reference == group)
                {
                    uint16 flags = r_u16(destination + 36);
                    w_u16(destination + 36, flags & 0xFFDF);
                }
            }
        }
        packed_index += 0x10000;
        count = r_s32(0x80116A5C);
        index += 1;
        row += 76;
    } while ((sint32)index < count);
    return 0;
}
