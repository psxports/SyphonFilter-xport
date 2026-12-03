#include "game_draft.h"

static uint32 sub_8013DF54(void)
{
    uint8 active;
    FUNCTION_MARKER(0x8013DF54, "FULL.MENU.OVL");
    sub_8006C12C(1);
    sub_8006BE10(1, 0);
    active = sub_8006C180();
    if (active != 0)
        return sub_8006C7CC();
    return active;
}

static uint32 sub_8013DF9C(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013DF9C, "FULL.MENU.OVL");
    if (region == 0)
    {
        z = position[2];
        x = position[0];
        horizontal = z / 111 - 61;
        vertical = x / 111 - 53;
        *output = (uint16)horizontal | ((uint32)vertical << 16);
        if (position[1] < 1951)
            return 0;
        return position[0] >= -2849;
    }
    if (region == 2)
    {
        x = position[0];
        z = position[2];
        horizontal = x / 33 - 37;
        vertical = z / -34 + 107;
        *output = (uint16)horizontal | ((uint32)vertical << 16);
        return (uint32)position[1] - 1031 < 0x398;
    }
    if (position[1] > 0)
    {
        x = position[0];
        z = position[2];
        horizontal = x / 110 - 23;
        vertical = z / -138 - 4;
    }
    else
    {
        x = position[0];
        z = position[2];
        horizontal = x / 118 + 31;
        vertical = z / -140 - 6;
    }
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return position[1] < 1031;
}

static uint32 sub_8013E180(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E180, "FULL.MENU.OVL");
    x = position[0];
    z = position[2];
    horizontal = x / 1057 + 12;
    vertical = z / -1094 + 37;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return 1;
}

static uint32 sub_8013E1E0(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E1E0, "FULL.MENU.OVL");
    x = position[0];
    z = position[2];
    horizontal = x / 278 - 4;
    vertical = z / -276 - 3;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return 1;
}

static uint32 sub_8013E240(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E240, "FULL.MENU.OVL");
    x = position[0];
    z = position[2];
    horizontal = x / 95 + 69;
    vertical = z / -95 - 18;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return 1;
}

static uint32 sub_8013E2A4(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E2A4, "FULL.MENU.OVL");
    x = position[0];
    z = position[2];
    horizontal = x / 76 + 28;
    vertical = z / -77 - 168;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return 1;
}

static uint32 sub_8013E304(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E304, "FULL.MENU.OVL");
    x = position[0];
    z = position[2];
    horizontal = x / 111 - 12;
    vertical = z / -108 - 40;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return position[1] >= -179;
}

static uint32 sub_8013E374(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E374, "FULL.MENU.OVL");
    x = position[0];
    z = position[2];
    horizontal = x / 86 - 7;
    vertical = z / -89 - 17;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return 1;
}

static uint32 sub_8013E3D8(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E3D8, "FULL.MENU.OVL");
    z = position[2];
    x = position[0];
    horizontal = z / 144 + 27;
    vertical = x / 120 - 11;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return 1;
}

static uint32 sub_8013E43C(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E43C, "FULL.MENU.OVL");
    z = position[2];
    x = position[0];
    horizontal = z / 136 + 64;
    vertical = x / 135 + 37;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return 1;
}

static uint32 sub_8013E4A0(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E4A0, "FULL.MENU.OVL");
    x = position[0];
    z = position[2];
    horizontal = x / 123 - 2;
    vertical = z / -150 + 14;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return position[1] >= 373;
}

static uint32 sub_8013E50C(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E50C, "FULL.MENU.OVL");
    x = position[0];
    z = position[2];
    horizontal = x / 79 - 25;
    vertical = z / -95 + 47;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return 1;
}

static uint32 sub_8013E570(sint32 region, const sint32 *position, uint32 *output)
{
    sint32 x, y, z, horizontal, vertical;
    FUNCTION_MARKER(0x8013E570, "FULL.MENU.OVL");
    if (region == 0)
    {
        x = position[0];
        y = position[1];
        horizontal = x / 29 - 244;
        vertical = y / -29 + 41;
        *output = (uint16)horizontal | ((uint32)vertical << 16);
        return position[0] >= 4937;
    }
    z = position[2];
    x = position[0];
    horizontal = z / -84 - 124;
    vertical = x / 83 - 19;
    *output = (uint16)horizontal | ((uint32)vertical << 16);
    return position[0] < 4937;
}

const SF_MENU_BATCH_40 sf_menu_batch_40 = {sub_8013DF54, sub_8013DF9C, sub_8013E180, sub_8013E1E0, sub_8013E240, sub_8013E2A4, sub_8013E304, sub_8013E374, sub_8013E3D8, sub_8013E43C, sub_8013E4A0, sub_8013E50C, sub_8013E570};
