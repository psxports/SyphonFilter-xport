#include "game_draft.h"
#include "psx_spu.h"

uint32 sub_80082358(void)
{
    uint32 index;
    FUNCTION_MARKER(0x80082358u, "SCUS_942.40.DEP");
    w_u32(0x80116AA4u, 0x8013D630u);
    w_u32(0x8011609Cu, 0u);
    w_u32(0x80116A08u, 0u);
    w_u32(0x80116B3Cu, 0u);
    for (index = 0u; index < 30u; ++index)
    {
        w_u32(0x8012BD44u + 36u * index, 0xFFFFFFFFu);
        w_u32(0x8012BD48u + 36u * index, index);
    }
    return 0u;
}

uint32 sub_80152D6C(void)
{
    CdlFILE file;
    uint32 group, offset, index, address, suffix, sector, cursor, directory;
    sint32 found;
    FUNCTION_MARKER(0x80152D6C, "FULL.INIT.OVL");
    sub_80082358();
    for (group = 0; group < 2; ++group)
    {
        address = 0x80127CA8 + 32 * group;
        for (index = 32; index; --index)
            w_u8(address + index - 1, 0);
        suffix = group ? 0x8014C470 : 0x8014C0A8;
        directory = r_u32(0x80102D1C + 4 * (uint32)r_s16(0x80130C88));
        sf_sprintf_two_strings_native(psx_addr(0x8012FF68, 80), 0x8014C45C, directory, suffix);
        found = sf_find_data_file_native(0x8012FF68, &file);
        if (!group && !found)
            sub_800DDC34(1, 0, 0x8014C284, 1830);
        if (found)
        {
            w_u16(0x8011606A, r_u16(0x8011606A) + 1);
            sector = CdPosToInt(&file.pos) + 1;
            offset = 528 * group;
            cursor = 0x8012DBB8;
            for (index = 0; index < 33; ++index)
            {
                address = cursor + offset;
                w_u32(address, 0);
                CdIntToPos(sector, psx_addr(address + 4, sizeof(CdlLOC)));
                cursor += 16;
                w_u8(address + 9, index);
                w_u8(address + 10, index);
                sector += 16;
            }
        }
    }
    return 0;
}

void sub_800CD808(sint32 first, sint32 second)
{
    FUNCTION_MARKER(0x800CD808u, "SCUS_942.40.DEP");
    w_u32(0x801164B8u, first);
    w_u32(0x801164C0u, second);
}

void sub_800CD818(sint16 value)
{
    FUNCTION_MARKER(0x800CD818u, "SCUS_942.40.DEP");
    w_u16(0x801164BCu, value);
}
