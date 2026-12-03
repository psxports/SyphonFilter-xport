#include "batch.h"

uint32 sub_800453A4(uint32 index)
{
    uint32 entry, address, result;
    sint32 next;
    FUNCTION_MARKER(0x800453A4, "SCUS_942.40");
    entry = 0x8012F0B0 + 4 * index;
    if (r_u32(0x80115FB8) == index)
    {
        next = sub_80045A84((sint32)index);
        sub_80045E24(r_s32(0x80116B9C), next, 0);
    }
    w_u16(entry, 0);
    w_u16(entry + 2, 0);
    address = 0x80115FBC + 4 * (uint32)((sint32)index >> 5);
    result = r_u32(address) & ~(1u << (index & 31));
    w_u32(address, result);
    return result;
}

uint32 sub_80045458(uint32 index)
{
    uint32 entry, result, current;
    FUNCTION_MARKER(0x80045458, "SCUS_942.40");
    result = r_u8(0x8010C38D + 32 * index);
    if (result)
        return result;
    entry = 0x8012F0B0 + 4 * index;
    result = r_u16(entry + 2);
    if (!result)
        return 0xFFFFFFFF;
    --result;
    current = r_u32(0x80115FB8);
    w_u16(entry + 2, (uint16)result);
    if (index == current)
        return (uint32)sub_8003FDD0();
    return result;
}
