#include "game_draft.h"

sint32 sub_80089624(sint32 origin, sint32 value, sint32 divisor, sint32 slope, sint32 boundary)
{
    uint32 delta;
    sint32 product;
    FUNCTION_MARKER(0x80089624, "SCUS_942.40");
    delta = (uint32)boundary - (uint32)origin;
    if (divisor == 0)
        return 0;
    product = (sint32)((uint32)slope * delta);
    if (divisor == -1 && product == (sint32)0x80000000)
        _break(6, 0);
    return (uint32)value + (uint32)(product / divisor);
}


sint32 sub_8008B718(uint32 output, sint16 count, sint16 item, uint8 flag, uint8 flag2)
{
    FUNCTION_MARKER(0x8008B718, "SCUS_942.40");
    uint32 category = sub_8008B668(item, flag, flag2);
    uint32 count_label = count == 1 ? 0x80116140 : 0x80116378;
    uint32 format = r_u32(0x80116150);
    uint32 suffix = r_u32(0x80116170);
    uint32 name = r_u32(0x8010DE20 + (uint32)(sint32)item * 4);
    return sub_800EC924(output, format, name, category, count_label, suffix);
}

uint32 sub_8008B668(sint16 item, uint8 flag, uint8 flag2)
{
    uint32 format, name;
    FUNCTION_MARKER(0x8008B668, "SCUS_942.40");
    format = r_u32(0x80116164);
    name = r_u32(0x8010DE68);
    sub_800EC924(0x80121718, format, 0x8011637C, name);
    if (!flag)
        return 0x80116140;
    if (!flag2)
        return r_u32(0x80116188);
    if (item == 20)
        return 0x80121718;
    return r_u32(0x8011617C);
}
