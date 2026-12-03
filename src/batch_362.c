#include "batch.h"

sint32 sub_8006A170(sint16 parent, sint16 source, sint16 type)
{
    sint32 count;
    uint32 index = 0, offset = 0;
    FUNCTION_MARKER(0x8006A170, "SCUS_942.40");
    count = r_s32(0x80116A5C);
    if (count <= 0)
        return count;
    do
    {
        sint32 eligible;
        if (index == 666)
            eligible = type == 666;
        else
        {
            uint32 table = r_u32(0x80115CCC);
            uint32 kind = r_u32(table + offset);
            uint32 types = r_u32(0x80116B98);
            eligible = r_s16(types + kind * 20) == type;
        }
        if (eligible)
        {
            uint32 table = r_u32(0x80115CCC);
            uint32 actor = r_u32(table + offset + 52);
            if (actor)
            {
                sint16 identity = r_s16(actor + 2);
                if (r_s32(table + (uint32)identity * 76 + 48) == parent)
                {
                    uint32 body = r_u32(actor + 24);
                    sint16 health = r_s16(body + 8);
                    sub_80069CB0(-1, source, identity, health, 15);
                }
            }
        }
        count = r_s32(0x80116A5C);
        ++index;
        offset += 76;
    } while ((sint32)index < count);
    return 0;
}
