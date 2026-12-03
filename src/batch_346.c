#include "batch.h"

sint32 sub_800E01A0(uint32 descriptor, uint32 header)
{
    FUNCTION_MARKER(0x800E01A0, "SCUS_942.40");
    uint32 transferred, sector, length;
    if (sf_file_read_guest_native(descriptor, header, 2048, &transferred))
        return 0;
    if (r_u32(header + 16) != 2048)
        sub_800DDC34(1, 0, 0x800139E0, 597);
    sector = (uint32)sub_800EDB24(descriptor);
    w_u32(header + 0x7F8, sector);
    length = r_u32(descriptor + 4);
    w_u32(header + 0x7FC, length);
    return 1;
}
