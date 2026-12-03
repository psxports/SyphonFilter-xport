#include "batch.h"

sint32 sub_800DF588(void)
{
    FUNCTION_MARKER(0x800DF588, "SCUS_942.40");
    sint32 sector, status;
    uint32 descriptor, limit;
    status = sf_file_stream_position_native(&sector);
    if (status != 1)
        return status;
    descriptor = r_u32(0x80116600);
    limit = r_u32(descriptor + 8) - 12;
    if ((sint32)limit < sector)
        return sub_800DF6EC(1);
    return sector;
}

sint32 sub_800E3D80(uint32 descriptor, uint32 offset, sint32 origin)
{
    FUNCTION_MARKER(0x800E3D80, "SCUS_942.40");
    return sf_host_file_seek_native(descriptor, offset, origin);
}
