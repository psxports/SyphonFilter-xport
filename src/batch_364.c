#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

sint32 sub_800D86E4(uint32 primitive, uint32 value, sint32 count)
{
    char text[24] = {0};
    sint32 formatted;
    uint32 character, glyph;
    FUNCTION_MARKER(0x800D86E4, "SCUS_942.40");
    formatted = snprintf(text, sizeof(text), "%8lX", (unsigned long)value);
    if (formatted != 8 || count > 24)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: invalid debug hex output span %d/%d\n", formatted, count));
        abort();
    }
    if (count <= 0)
        return formatted;
    for (sint32 index = 0; index < count; ++index)
    {
        character = (uint8)text[index];
        if (character - 48 < 10)
            glyph = 0x8010E1AC + 2 * (character - 48);
        else
            glyph = 0x8010E1C0 + 2 * (character - 65);
        w_u8(primitive + 12, r_u8(glyph));
        w_u8(primitive + 13, r_u8(glyph + 1));
        sf_draw_primitive_guest_native(primitive);
        sub_800E5000(0);
        w_u16(primitive + 8, (uint16)(r_u16(primitive + 8) + 8));
    }
    return 0;
}
