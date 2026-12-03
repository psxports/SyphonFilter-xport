#include "batch.h"

uint32 sub_800924D0(void)
{
    uint32 packed, level, first, second, mode, inventory, index, value;
    FUNCTION_MARKER(0x800924D0, "SCUS_942.40");
    packed = r_u32(0x801217BC);
    level = r_u8(0x801217BC);
    if (((packed >> 18) & 31) < level)
        w_u32(0x801217BC, (packed & 0xFF83FFFF) | ((level & 31) << 18));
    first = r_u16(0x80121974);
    second = r_u16(0x80121976);
    mode = r_u32(0x801218C0);
    inventory = r_u32(0x801218C4);
    w_u16(0x80130FD0, first);
    w_u16(0x80130FD2, second);
    w_u32(0x80130F60, mode);
    w_u32(0x80130F64, inventory);
    for (index = 0; index < 26; ++index)
    {
        value = r_u32(0x801218C8 + 4 * index);
        w_u32(0x80130F68 + 4 * index, value);
    }
    return 0;
}
