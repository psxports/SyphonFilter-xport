#include "batch.h"

uint32 sub_8008B974(void)
{
    FUNCTION_MARKER(0x8008B974, "SCUS_942.40");
    char text[32];
    uint32 format, arguments[3];
    arguments[2] = r_u32(0x801161BC);
    format = r_u32(0x80116198);
    arguments[0] = r_u32(0x801161A8);
    arguments[1] = 0x80116140;
    sf_format_words_bounded_native(text, sizeof(text), format, arguments, 3);
    return sf_mission_message_native(text);
}

uint32 sub_8008B9B4(uint32 format, uint32 count)
{
    FUNCTION_MARKER(0x8008B9B4, "SCUS_942.40");
    char text[128];
    uint32 arguments[2], index, selected = 2, row, result;
    uint16 handle;
    arguments[0] = count;
    arguments[1] = count == 1 ? 0x80116140 : 0x80116378;
    sf_format_words_bounded_native(text, sizeof(text), format, arguments, 2);
    for (index = 0; index < 2; ++index)
    {
        row = 0x80130CF8 + 8 * index;
        handle = r_u16(row);
        if (!sub_80086104(handle))
            selected = index;
        else if (r_u32(row + 4) == format)
            sub_80086018(r_u16(row));
    }
    if (selected == 2)
        return 2;
    row = 0x80130CF8 + 8 * selected;
    w_u32(row + 4, format);
    result = sf_timed_text_native(text, 0);
    w_u16(row, result);
    return result;
}
