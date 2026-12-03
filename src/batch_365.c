#include "batch.h"

sint32 sub_800DDBA4(uint32 format, ...)
{
    va_list arguments;
    FUNCTION_MARKER(0x800DDBA4, "SCUS_942.40");
    if (r_u8(0x801165D0) == 1)
    {
        va_start(arguments, format);
        sf_debug_vprintf_guest_native(format, arguments);
        va_end(arguments);
    }
    return 0;
}
