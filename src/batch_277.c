#include "batch.h"

sint32 sub_800DDBE8(uint32 expression, uint32 filename, sint32 line)
{
    sint32 result;
    FUNCTION_MARKER(0x800DDBE8, "SCUS_942.40");
    result = sf_printf_guest_string_native("Assertion Failed in file %s on line %d:\n", filename, line);
    if (expression)
        result = sf_printf_guest_string_native("\t%s\n", expression, 0);
    return result;
}
