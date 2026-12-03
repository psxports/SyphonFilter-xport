#include "batch.h"

uint32 sub_8002A438(uint32 actor)
{
    FUNCTION_MARKER(0x8002A438u, "SCUS_942.40");
    uint32 groups = r_u32(0x80116A60u) + 108u;
    uint32 offset = 0u;
    for (;;)
    {
        sint32 current = r_s16(0x80116946u);
        sint32 selected = r_u8(groups + 15u * (uint32)current + offset + 36u);
        if (selected != 254)
        {
            uint32 table;
            sint32 count;
            sint32 index;
            if (selected == 255)
                selected = current;
            table = r_u32(0x80116A30u) + ((uint32)selected << 3);
            count = r_s32(table);
            if (count > 0)
            {
                index = 0;
                do
                {
                    uint32 entries = r_u32(table + 4u);
                    uint32 record = r_u32(entries + ((uint32)index << 2));
                    uint32 candidate = r_u32(record + 52u);
                    ++index;
                    if (actor == candidate)
                    {
                        uint32 amount = sub_800820B8((uint32)selected);
                        return (uint32)sub_80081F6C(selected, (sint32)(amount + 1u));
                    }
                    count = r_s32(table);
                } while (index < count);
            }
        }
        current = r_s16(0x80116946u);
        ++offset;
        if (selected == current)
            return (uint32)current;
    }
}
