#include "batch.h"

uint32 sub_800923F8(sint32 mode)
{
    FUNCTION_MARKER(0x800923F8, "SCUS_942.40");
    if (mode == 21)
        return sub_800258B4(r_s16(0x80116AB0), 37);
    return 21;
}

uint32 sub_80092428(void)
{
    uint32 first, second, mode, value, index;
    FUNCTION_MARKER(0x80092428, "SCUS_942.40");
    first = r_u16(0x80130FD0);
    second = r_u16(0x80130FD2);
    mode = r_u32(0x80130F60);
    w_u16(0x80121974, first);
    w_u16(0x80121976, second);
    w_u32(0x801218C0, mode);
    sub_800923F8(mode);
    value = r_u32(0x80130F64);
    w_u32(0x801218C4, value);
    for (index = 0; index < 26; ++index)
    {
        value = r_u32(0x80130F68 + 4 * index);
        w_u32(0x801218C8 + 4 * index, value);
    }
    return 0;
}

uint32 sub_8009268C(void)
{
    uint32 actor, state, value, inventory, index, mode, player, table, row, offset, category;
    sint16 identity;
    FUNCTION_MARKER(0x8009268C, "SCUS_942.40");
    actor = r_u32(0x80116B9C);
    value = r_u16(0x80121974);
    state = r_u32(actor + 24);
    w_u16(state + 8, value);
    state = r_u32(actor + 24);
    value = r_u16(0x80121976);
    w_u16(state + 6, value);
    inventory = r_u32(0x801218C4);
    w_u32(0x80115FBC, inventory);
    for (index = 0; index < 26; ++index)
    {
        value = r_u32(0x801218C8 + 4 * index);
        w_u32(0x8012F0B0 + 4 * index, value);
    }
    actor = r_u32(0x80116B9C);
    mode = r_u32(0x801218C0);
    sub_80045E24(actor, mode, 1);
    sub_80045C04(r_u32(0x80116B9C));
    actor = r_u32(0x80116B9C);
    player = r_u32(0x80116AB0);
    identity = r_s16(actor + 2);
    if ((uint32)identity == player)
        offset = r_u32(0x80115FB8) << 5;
    else
    {
        table = r_u32(0x80115CCC);
        row = table + 76 * (uint32)identity;
        value = r_u8(row + 36);
        offset = value << 5;
        if (!value)
        {
            value = r_u32(row + 36) & 0x3000;
            if (value == 0x1000)
                offset = 0x260;
            else
                offset = value == 0x2000 ? 0x280 : 0;
        }
    }
    category = (r_u32(0x8010C390 + offset) >> 3) & 7;
    sub_80023214(actor, category);
    sub_800923F8(r_u32(0x801218C0));
    sub_80040294();
    return 1;
}
