#include "batch.h"

uint32 sub_80092FF8(void)
{
    uint32 index, value, first, second, mode, packed, option, colour, flag, level, counter;
    uint32 xor_checksum = 0, sum_checksum = 0;
    FUNCTION_MARKER(0x80092FF8, "SCUS_942.40");
    for (index = 0; index < 8; ++index)
    {
        value = r_u32(0x8010BAF4 + 4 * index);
        w_u8(0x801217C3 + index, value);
    }
    value = r_u32(0x801218C4);
    w_u32(0x801217CC, value);
    for (index = 0; index < 25; ++index)
    {
        value = r_u32(0x801218CC + 4 * index);
        w_u32(0x801217D0 + 4 * index, value);
    }
    first = r_u16(0x80121974);
    second = r_u16(0x80121976);
    mode = r_u32(0x801218C0);
    w_u16(0x801217B8, first);
    w_u16(0x801217BA, second);
    w_u8(0x801217BD, mode);
    option = (sub_800396F8() & 0xFF) != 0;
    packed = r_u32(0x801217BC);
    w_u32(0x801217BC, (packed & 0xFFFDFFFF) | (option << 17));
    option = (sub_8003CA68() & 0xFF) != 0;
    packed = (r_u32(0x801217BC) & 0xFFFEFFFF) | (option << 16);
    colour = r_u32(0x800D37F4);
    w_u32(0x801217BC, packed);
    w_u32(0x801217BC, (packed & 0xC0FFFFFF) | ((colour & 63) << 24));
    for (index = 0; index < 3; ++index)
    {
        value = sub_8006B854(index);
        w_u8(0x801217C0 + index, value);
    }
    option = sub_8006B818() & 1;
    packed = (r_u32(0x801217BC) & 0xFF7FFFFF) | (option << 23);
    flag = r_u8(0x801168D0);
    level = r_u16(0x80130C88);
    w_u32(0x801217BC, packed);
    w_u32(0x801217BC, (packed & 0xBFFFFFFF) | ((flag & 1) << 30));
    w_u8(0x801217BC, level);
    packed = r_u32(0x801217BC);
    level &= 0xFF;
    if (((packed >> 18) & 31) < level)
        w_u32(0x801217BC, (packed & 0xFF83FFFF) | ((level & 31) << 18));
    first = r_u16(0x8011658C);
    second = r_u16(0x8011658E);
    counter = r_u32(0x801163B4);
    w_u16(0x80121836, second);
    w_u16(0x80121834, first);
    w_u32(0x80121838, counter);
    for (index = 0; index < 62; ++index)
    {
        value = r_u32(0x801217B8 + 4 * index);
        sum_checksum += value;
        xor_checksum ^= value;
    }
    w_u32(0x801218B0, xor_checksum);
    w_u32(0x801218B4, sum_checksum);
    return 0;
}
