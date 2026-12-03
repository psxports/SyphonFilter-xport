#include "batch.h"

sint32 sub_80092D3C(void)
{
    uint8 empty[4] = {0, 0, 0, 0};
    uint32 seen = 0, index = 0, offset = 0, record = 0x80121A90;
    uint32 state, level, fresh_level, timer, actor, table, node, source, target;
    sint32 count, identity, saved_count;
    FUNCTION_MARKER(0x80092D3C, "SCUS_942.40");
    if (!r_u8(0x801163B1))
        return 0;
    sub_8009268C();
    saved_count = r_s16(0x801218BA);
    count = r_s32(0x80116A5C);
    if (saved_count != count)
        sub_800DDC34(1, 0, 0x80013494, 513);
    saved_count = r_s16(0x801218BE);
    count = r_s32(0x80116A54);
    if (saved_count != count)
        sub_800DDC34(1, 0, 0x80013494, 514);
    state = r_u32(0x80116A60);
    level = r_u8(0x801218B8);
    w_u32(state + 140, level);
    fresh_level = r_u8(0x801218B8);
    w_u16(0x80116946, (uint16)level);
    sub_800821D4(0x80121964, 0x80121954, (sint32)fresh_level);
    sub_800201F0();
    sub_80047A0C(0x80121EA0);
    timer = r_u32(0x80121950);
    count = r_s32(0x80116A5C);
    w_u32(0x80116A88, timer);
    if (count > 0)
    {
        do
        {
            table = r_u32(0x80115CCC);
            actor = r_u32(table + offset + 52);
            if (actor)
            {
                uint32 bits = r_u32(0x80121A40 + 4 * (index >> 5));
                if ((bits & ((uint32)1 << (index & 31))) == 0)
                {
                    node = r_u32(actor + 24);
                    w_u16(node + 8, 0xFFFF);
                }
            }
            if (r_s16(record) == (sint32)index)
            {
                if ((sint32)seen >= r_s16(0x801218BC))
                    sub_800DDC34(1, 0, 0x80013494, 547);
                source = record + 4;
                target = record + 2;
                identity = r_s16(record);
                record += 8;
                ++seen;
                sub_80015364(42, 5, 65534, identity, (sint32)source, (sint32)target, 0, 0);
            }
            else
                sf_restore_empty_event_native((sint32)index, empty);
            count = r_s32(0x80116A5C);
            ++index;
            offset += 76;
        } while ((sint32)index < count);
    }
    count = r_s32(0x80116A54);
    if (count > 0)
    {
        index = 0;
        target = r_u32(0x80116ADC);
        source = 0x80121978;
        do
        {
            uint16 value = r_u16(source);
            source += 2;
            ++index;
            w_u16(target, value);
            target += 16;
        } while ((sint32)index < count);
    }
    w_u32(0x80116AFC, r_u32(0x80121F90));
    return 1;
}
