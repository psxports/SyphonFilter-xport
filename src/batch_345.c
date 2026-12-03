#include "batch.h"

sint32 sub_800DFAE4(uint32 filename, sint32 unused, uint32 output, uint32 supplied, uint32 capacity)
{
    FUNCTION_MARKER(0x800DFAE4, "SCUS_942.40");
    uint32 handle;
    sint32 result;
    if (!filename || filename == 0x80116624 || !output)
        return 1;
    result = sf_file_open_native(filename, &handle);
    if (result)
        return result;
    return sub_800DF83C(handle, unused, output, supplied, capacity);
}

sint32 sub_800DFBEC(uint32 prefix, uint32 suffix, sint32 unused, uint32 output)
{
    FUNCTION_MARKER(0x800DFBEC, "SCUS_942.40");
    uint32 handle;
    sint32 result;
    if (!suffix || suffix == 0x80116624 || !output)
        return 1;
    result = sf_file_open_parts_native(prefix, suffix, &handle);
    if (result)
        return result;
    return sub_800DF83C(handle, unused, output, 0, 0);
}
