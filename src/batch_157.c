#include "batch.h"

// original SCUS_942.40 800BED24; full MIPS and pseudocode reviewed
uint32 sub_800BED24(uint32 header, uint32 source, uint32 bytes)
{
    FUNCTION_MARKER(0x800BED24, "SCUS_942.40");
    sint16 bank = r_s16(header + 8);
    sint32 transferred = (sint16)sub_800FE594(source, bytes, bank);
    if (transferred == -1)
    {
        w_u32(0x801163E8, 0xFFFFFFFF);
        w_u32(0x801163EC, 0);
        return 0;
    }
    uint32 published_bank = r_u32(header + 8);
    uint32 expected_bank = r_u32(header + 8);
    w_u32(0x801163EC, header);
    w_u32(0x801163E8, published_bank);
    if ((uint32)transferred != expected_bank)
        return 0;
    return header;
}
