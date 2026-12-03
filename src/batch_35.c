#include "game_draft.h"

uint32 sub_8014D3A8(void)
{
    uint32 result, total, expected, elapsed, numerator;
    sint32 percent;
    FUNCTION_MARKER(0x8014D3A8, "FULL.INIT.OVL");
    result = r_u32(0x801546F8);
    if (result)
        return result;
    w_u32(0x801546F8, 1);
    total = r_u32(0x801546A0);
    elapsed = r_u32(0x801169A4);
    w_u32(0x801546A0, total + 1);
    w_u32(0x801169A4, elapsed + 1);
    sub_80086830();
    if (r_u32(0x80116984) == 9)
        sub_8003B1FC();
    expected = r_u32(0x801546A4 + (uint32)r_s16(0x80130C88) * 4);
    total = r_u32(0x801546A0);
    result = total << 1;
    if (expected + 1 >= total)
    {
        numerator = total * 100;
        if (!expected)
            _break(7, 0);
        if (expected == 0xFFFFFFFF && numerator == 0x80000000)
            _break(6, 0);
        percent = (sint32)numerator / (sint32)expected;
        if (percent < 101)
            sub_8014D4F4((sint16)percent);
        result = sub_800C973C(1, 0x7FFFFFFF);
    }
    w_u32(0x801546F8, 0);
    return result;
}

uint32 sub_8014E0B4(uint32 previous_result)
{
    FUNCTION_MARKER(0x8014E0B4, "FULL.INIT.OVL");
    w_u32(0x801168D4, 0);
    w_u32(0x8011699C, 0);
    return previous_result;
}
