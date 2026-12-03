#include "game_draft.h"

sint32 sub_80081E80(sint32 identity)
{
    uint32 object, record, index, offset, available;
    sint32 count, result;
    FUNCTION_MARKER(0x80081E80u, "SCUS_942.40");
    record = r_u32(0x80116994u) + 60u * (uint32)identity;
    object = r_u32(record);
    count = r_s32(0x80116950u);
    record = r_u32(object + 16u);
    w_u32(record + 32u, 0xFFFFFFFFu);
    result = -1;
    if (count <= 0)
        return result;
    index = 0u;
    offset = 0u;
    do
    {
        record = r_u32(0x80116A8Cu) + offset;
        if (r_u32(record + 4u) == object)
        {
            if (r_s32(record + 16u) < 2)
                sub_800DDC34(1, 0u, 0x80012350u, 1171);
            available = r_u32(0x80116A50u);
            w_u32(record + 4u, 0u);
            w_u32(record + 12u, 0xFFFFFFFFu);
            w_u32(record + 16u, 1u);
            w_u32(0x80116A50u, available + 1u);
        }
        count = r_s32(0x80116950u);
        ++index;
        result = (sint32)index < count;
        offset += 20u;
    } while (result);
    return result;
}

sint32 sub_80081F6C(sint32 destination, sint32 source)
{
    uint32 table, target, origin, words[4];
    FUNCTION_MARKER(0x80081F6Cu, "SCUS_942.40");
    sub_80081CB4(destination);
    sub_80081E80(destination);
    table = r_u32(0x80116BA4u);
    target = table + ((uint32)destination << 4);
    origin = table + ((uint32)source << 4);
    words[0] = r_u32(origin);
    words[1] = r_u32(origin + 4u);
    words[2] = r_u32(origin + 8u);
    words[3] = r_u32(origin + 12u);
    w_u32(target, words[0]);
    w_u32(target + 4u, words[1]);
    w_u32(target + 8u, words[2]);
    w_u32(target + 12u, words[3]);
    table = r_u32(0x80116BA4u);
    w_u8(table + ((uint32)destination << 4) + 9u, (uint8)destination);
    table = r_u32(0x80116A30u);
    target = table + ((uint32)destination << 3);
    origin = table + ((uint32)source << 3);
    words[0] = r_u32(origin);
    words[1] = r_u32(origin + 4u);
    w_u32(target, words[0]);
    w_u32(target + 4u, words[1]);
    table = r_u32(0x80116B10u);
    target = table + ((uint32)destination << 3);
    origin = table + ((uint32)source << 3);
    words[0] = r_u32(origin);
    words[1] = r_u32(origin + 4u);
    w_u32(target, words[0]);
    w_u32(target + 4u, words[1]);
    return sub_80081A30(destination, 1u);
}

uint32 sub_800820B8(uint32 identity)
{
    uint32 table;
    FUNCTION_MARKER(0x800820B8u, "SCUS_942.40");
    table = r_u32(0x80116BA4u);
    return r_u8(table + (identity << 4) + 10u);
}

sint32 sub_800820D4(sint32 identity)
{
    uint32 table;
    uint16 flags;
    sint16 current;
    FUNCTION_MARKER(0x800820D4u, "SCUS_942.40");
    table = r_u32(0x80116A60u);
    if (identity >= r_s32(table + 136u))
        sub_800DDC34(1, 0u, 0x80012350u, 1213);
    sub_8002FA48(0);
    flags = r_u16(0x8012D97Au);
    current = r_s16(0x80116946u);
    w_u16(0x8012D97Au, flags & 65534u);
    if (current != identity)
    {
        sub_80075E80();
        sub_800818D8();
        w_u16(0x80116946u, (uint16)identity);
        sub_80080930(1u);
    }
    return sub_80082724();
}
