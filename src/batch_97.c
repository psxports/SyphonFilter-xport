#include "batch.h"

uint32 sub_800478D0(uint32 output)
{
    uint32 index, entry, object, matrix, destination, value, flags;
    FUNCTION_MARKER(0x800478D0, "SCUS_942.40");
    for (index = 0; index < 30; ++index)
    {
        entry = r_u32(0x8012B828 + 4 * index);
        if ((entry & 0x80000000) && entry != 0xFFFFFFFF)
            if (r_s16(r_u32(entry + 24) + 8) <= 0)
                sub_80045F84((sint32)entry, 1);
    }
    for (index = 0; index < 30; ++index)
    {
        destination = output + 8 * index;
        matrix = 0x8011C97C + 36 * index;
        entry = r_u32(0x8012B828 + 4 * index);
        object = r_u32(0x80127CE8 + 4 * index);
        if (entry & 0x80000000)
            w_u16(destination + 6, 0);
        else
        {
            value = r_u32(matrix + 20);
            w_u16(destination, (uint16)value);
            value = r_u32(matrix + 24);
            w_u16(destination + 2, (uint16)value);
            value = r_u32(matrix + 28);
            w_u16(destination + 4, (uint16)value);
            flags = r_u8(object + 22);
            w_u16(destination + 6, (uint16)(flags | ((entry & 255) << 8)));
        }
    }
    return 1;
}

uint32 sub_80047C0C(void)
{
    uint32 index, descriptor;
    sint32 level;
    FUNCTION_MARKER(0x80047C0C, "SCUS_942.40");
    for (index = 0; index < 26; ++index)
    {
        if (index == 18 && r_s16(0x80130C88) != 14)
            continue;
        if (index == 19 && (uint32)r_u16(0x80130C88) - 5 < 9)
            continue;
        if (index == 20)
        {
            level = r_s16(0x80130C88);
            if (level < 7 || (level >= 14 && level != 19))
                continue;
        }
        descriptor = 0x8010C388 + 32 * index;
        if (r_u32(descriptor) && r_u8(descriptor + 4))
        {
            sub_8004532C((sint32)index, 0);
            w_u16(0x8012F0B2 + 4 * index, 0xFFFF);
        }
    }
    return (uint32)sub_8003FDD0();
}
