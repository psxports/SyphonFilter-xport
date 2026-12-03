#include "batch.h"

sint32 sub_800DEE4C(uint32 descriptor, uint32 offset)
{
    FUNCTION_MARKER(0x800DEE4C, "SCUS_942.40");
    sint32 mode = r_s32(descriptor + 8);
    uint32 sector;
    if (mode <= 0)
    {
        sf_host_file_seek_native(0u - (uint32)mode, offset, 0);
        return 0;
    }
    sector = (uint32)sub_800EDB24(descriptor);
    if (offset & 0x7FF)
        sub_800DDC34(1, 0, 0x800139D4, 204);
    sub_800EDA20((sint32)(sector + (offset >> 11)), descriptor + 12);
    w_u32(descriptor + 16, r_u32(descriptor + 4) - offset);
    return 0;
}
