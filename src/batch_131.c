#include "batch.h"

sint32 sub_80075E80(void)
{
    FUNCTION_MARKER(0x80075E80u, "SCUS_942.40");
    sint32 sector = r_s16(0x80116946u);
    sint32 sector_count;
    uint32 group;
    uint32 count;
    uint32 records;
    uint32 index;
    uint32 offset;
    uint32 record;
    uint32 flags;
    if (!sector)
        return 1;
    sector_count = r_s32(0x801169B0u);
    if (sector < sector_count && sector >= 0)
        group = r_u32(0x80116994u) + 60u * (uint32)sector;
    else
        group = 0u;
    sf_model_primitives_native(r_u32(group), &count, &records);
    if (count)
    {
        index = 0u;
        offset = 0u;
        do
        {
            record = records + offset;
            flags = r_u32(record);
            if ((flags & 0x10u) && ((flags >> 9) & 1u))
                sf_trigger_record_native(record);
            ++index;
            offset += 72u;
        } while (index < count);
    }
    return 1;
}
