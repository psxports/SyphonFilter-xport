#include "game_draft.h"

sint32 sub_800C302C(sint16 sequence_id)
{
    FUNCTION_MARKER(0x800C302C, "SCUS_942.40");
    for (sint32 index = 0; index < 6; ++index)
    {
        uint32 resource = r_u32(0x8012FF98 + index * 4);
        if (r_s16(resource + 12) == sequence_id)
            return index;
    }
    return -1;
}

uint32 sf_native_clear_sequence(uint32 initial_result)
{
    uint32 sequence, result = initial_result, table_slot, record;
    sint32 index = 0, count, sequence_index;
    sequence = r_u32(0x801163C4);
    if (!sequence)
        return result;
    sequence_index = r_s16(0x801163CC);
    record = sequence + 24 * (uint32)sequence_index;
    if (r_s8(record + 4) == -1)
        return 0xFFFFFFFF;
    table_slot = 0x8012FF98 + 4 * (uint32)sub_800C302C(r_u8(record + 3));
    count = r_s16(r_u32(table_slot) + 6);
    result = (uint32)count;
    if (count > 0)
    {
        do
        {
            sequence_index = r_s16(0x801163CC);
            sequence = r_u32(0x801163C4);
            record = sequence + 24 * (uint32)sequence_index;
            sub_800F74BC(r_u8(record + 3), (sint16)index);
            count = r_s16(r_u32(table_slot) + 6);
            ++index;
            result = index < count;
        } while (result);
    }
    w_u32(0x801163C4, 0);
    return result;
}

void sub_800C0C74(void)
{
    FUNCTION_MARKER(0x800C0C74, "SCUS_942.40");
    uint32 records = r_u32(0x801163C4);
    if (!records)
        return;
    sint16 index = r_s16(0x801163CC);
    uint32 row = records + index * 24;
    if (r_s8(row + 4) == -1)
        return;
    uint8 sequence = r_u8(row + 3);
    uint32 slot = 0x8012FF98 + (uint32)sub_800C302C(sequence) * 4;
    sint32 count = r_s16(r_u32(slot) + 6);
    for (sint32 track = 0; track < count; ++track)
    {
        index = r_s16(0x801163CC);
        records = r_u32(0x801163C4);
        sequence = r_u8(records + index * 24 + 3);
        sub_800F74BC(sequence, track);
        count = r_s16(r_u32(slot) + 6);
    }
    w_u32(0x801163C4, 0);
}

void sub_8005FCC8(void)
{
    FUNCTION_MARKER(0x8005FCC8u, "SCUS_942.40");
}
