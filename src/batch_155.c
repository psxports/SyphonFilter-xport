#include "batch.h"

uint32 sub_80092834(void)
{
    uint32 result, actor, state, scene, flag, node, rotation_y, source, player, words[3];
    uint32 index, offset, packed_count, record, bit_address, mask, value, table;
    sint32 count, scalar;
    FUNCTION_MARKER(0x80092834, "SCUS_942.40");
    result = r_u8(0x80116B24);
    if (result)
        return result;
    actor = r_u32(0x80116B9C);
    state = r_u32(actor + 24);
    scalar = r_s16(state + 8);
    if (scalar <= 0)
        return (uint32)scalar;
    sub_80092590();
    if (r_s32(0x80116A5C) >= 640)
        sub_800DDC34(1, 0, 0x80013494, 351);
    if (r_s32(0x80116A54) >= 100)
        sub_800DDC34(1, 0, 0x80013494, 352);
    flag = r_u8(0x80116946);
    scene = r_u32(0x80116A60);
    actor = r_u32(0x80116B9C);
    w_u8(0x801218B8, flag);
    w_u32(scene + 140, flag);
    node = r_u32(r_u32(actor + 8) + 12);
    w_u32(0x80121954, r_s16(node + 4));
    node = r_u32(r_u32(actor + 8) + 12);
    rotation_y = r_s16(node + 10);
    w_u32(0x80121958, rotation_y);
    node = r_u32(r_u32(actor + 8) + 12);
    value = r_s16(node + 16);
    w_u32(0x80121958, 0 - rotation_y);
    w_u32(0x8012195C, value);
    source = r_u32(actor + 12);
    player = r_u32(0x80116B9C);
    words[0] = r_u32(source);
    words[1] = r_u32(source + 4);
    words[2] = r_u32(source + 8);
    w_u32(0x80121964, words[0]);
    w_u32(0x80121968, words[1]);
    w_u32(0x8012196C, words[2]);
    w_u32(0x80121970, r_u32(source + 12));
    value = sub_80088ACC(player, 1);
    scene = r_u32(0x8011699C);
    w_u32(0x80121968, value + 105);
    if (!scene)
        sub_800DDC34(1, 0, 0x80013494, 366);
    scene = r_u32(0x8011699C);
    for (index = 0; index < 6; ++index)
    {
        value = r_u32(scene + 16 + 4 * index);
        w_u32(0x80121930 + 4 * index, value);
    }
    scalar = sub_80040288();
    w_u32(0x80121948, scalar);
    if (scalar && scalar < 600)
        w_u32(0x80121948, 600);
    packed_count = 0;
    count = r_s32(0x80116A5C);
    w_u16(0x80121A90, 0xFFFF);
    w_u16(0x80121A92, 0);
    w_u32(0x80121A94, 0);
    index = 0;
    offset = 0;
    if (count > 0)
    {
        do
        {
            scalar = (sint16)packed_count;
            table = r_u32(0x80115CCC);
            actor = r_u32(table + offset + 52);
            record = 0x80121A90 + 8 * (uint32)scalar;
            if (scalar >= 130)
                sub_800DDC34(1, 0, 0x80013494, 397);
            if (actor)
            {
                state = r_u32(actor + 24);
                scalar = r_s16(state + 8);
                bit_address = 0x80121A40 + 4 * (uint32)((sint32)index >> 5);
                mask = 1u << (index & 31);
                value = r_u32(bit_address);
                if (scalar > 0)
                    value |= mask;
                else
                    value &= ~mask;
                w_u32(bit_address, value);
            }
            sub_80015364(41, 5, 65534, index, record + 4, record + 2, 0, 0);
            if (r_s16(record + 2) || r_u32(record + 4))
            {
                ++packed_count;
                w_u16(record, index);
                record = 0x80121A90 + 8 * (uint32)(sint32)(sint16)packed_count;
                w_u16(record + 2, 0);
                w_u32(record + 4, 0);
            }
            count = r_s32(0x80116A5C);
            ++index;
            offset += 76;
        } while ((sint32)index < count);
    }
    scalar = (sint16)packed_count;
    if (scalar < 130)
    {
        record = 0x80121A90 + 8 * (uint32)scalar;
        do
        {
            if (r_s16(record) == -1)
                break;
            w_u16(record, 0xFFFF);
            ++scalar;
            record += 8;
        } while (scalar < 130);
    }
    count = r_s32(0x80116A54);
    if (count > 0)
    {
        source = r_u32(0x80116ADC);
        index = 0;
        do
        {
            value = r_u16(source);
            source += 16;
            w_u16(0x80121978 + 2 * index, value);
            ++index;
        } while ((sint32)index < count);
    }
    sub_800478D0(0x80121EA0);
    value = r_u32(0x80116A5C);
    flag = r_u32(0x80116A54);
    w_u16(0x801218BC, packed_count);
    w_u16(0x801218BA, value);
    w_u16(0x801218BE, flag);
    value = r_u32(0x80116AFC);
    w_u32(0x80121F90, value);
    w_u8(0x801163B1, 1);
    return 1;
}
