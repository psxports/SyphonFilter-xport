#include "game_draft.h"

sint32 sub_8008B8DC(uint32 output, uint32 unused, uint8 first, uint8 second)
{
    uint32 format, prefix, first_word, second_word;
    FUNCTION_MARKER(0x8008B8DC, "SCUS_942.40");
    if (first && second)
    {
        format = r_u32(0x80116194);
        first_word = r_u32(0x801161AC);
        second_word = r_u32(0x801161C0);
        return sub_800EC924(output, format, first_word, second_word);
    }
    format = r_u32(0x8011619C);
    prefix = r_u32(0x801161A8);
    if (first)
        first_word = r_u32(0x801161AC);
    else
        first_word = r_u32(0x801161B0);
    if (second)
        second_word = r_u32(0x801161C0);
    else
        second_word = r_u32(0x801161BC);
    return sub_800EC924(output, format, prefix, first_word, second_word);
}

uint32 sub_8008BCAC(uint32 text)
{
    uint16 handle;
    FUNCTION_MARKER(0x8008BCAC, "SCUS_942.40");
    handle = r_u16(0x80116374);
    if (sub_80086104(handle))
        sub_80086018(r_u16(0x80116374));
    if (text)
    {
        handle = sub_80085D04(text, 0);
        sub_800861AC(handle, 1);
    }
    w_u16(0x80116374, 0xFFFF);
    return 0xFFFF;
}
