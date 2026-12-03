#include "batch.h"

static uint32 sf_effect_burst_values(sint32 unused, uint32 position, const uint32 *native_position, sint32 magnitude, sint32 mode)
{
    sub_8004C5DC(16u, 0x808080u);
    w_u32(0x8011697Cu, 16u);
    return native_position ? sf_effect_spawn_native(unused, native_position, 2, mode, -1, magnitude, 0) : sub_8004F378(unused, position, 2, mode, -1, magnitude, 0);
}

uint32 sub_8004FB1C(sint32 unused, uint32 position, sint32 unused_third, sint32 magnitude, sint32 mode)
{
    FUNCTION_MARKER(0x8004FB1Cu, "SCUS_942.40");
    return sf_effect_burst_values(unused, position, NULL, magnitude, mode);
}

uint32 sf_effect_burst_native(sint32 object_index, const uint32 position[3], sint32 scale, uint32 mode)
{
    return sf_effect_burst_values(object_index, 0, position, scale, (sint32)mode);
}

static uint32 sf_effect_colour_values(sint32 unused, uint32 position, const uint32 *native_position, sint32 magnitude, sint32 colour, sint32 red, sint32 green, sint32 blue)
{
    uint32 effect;
    sint32 mode = 1;
    if (!red)
        mode = green == 0;
    if (colour < 0)
        colour = 0x808080;
    sub_8004C5DC(16u, (uint32)colour);
    w_u32(0x8011697Cu, 16u);
    effect = native_position ? sf_effect_spawn_native(unused, native_position, 2, mode, 666, magnitude, 0) : sub_8004F378(unused, position, 2, mode, 666, magnitude, 0);
    if (effect)
    {
        if (red >= 255)
            red = 254;
        if (green >= 255)
            green = 254;
        if (blue >= 255)
            blue = 254;
        w_u32(effect, (((uint32)red & 255u) << 16) | (((uint32)green & 255u) << 8) | 0x80000000u | ((uint32)blue & 255u));
    }
    return effect;
}

uint32 sub_8004FBA0(sint32 unused, uint32 position, sint32 magnitude, sint32 colour, sint32 red, sint32 green, sint32 blue)
{
    FUNCTION_MARKER(0x8004FBA0u, "SCUS_942.40");
    return sf_effect_colour_values(unused, position, NULL, magnitude, colour, red, green, blue);
}

uint32 sf_effect_colour_native(sint32 unused, const uint32 position[3], sint32 magnitude, sint32 colour, sint32 red, sint32 green, sint32 blue)
{
    return sf_effect_colour_values(unused, 0, position, magnitude, colour, red, green, blue);
}

sint32 sub_80050114(sint16 identity)
{
    uint32 effect, value;
    FUNCTION_MARKER(0x80050114u, "SCUS_942.40");
    effect = sub_8004FCB4(identity);
    if (!effect)
        return 0;
    value = ((uint32)sub_800EC8F4() & 31u) + 10u;
    w_u32(effect, value | 0x80000000u);
    return 1;
}

sint32 sub_80050178(sint16 identity)
{
    uint32 effect, first, second;
    FUNCTION_MARKER(0x80050178u, "SCUS_942.40");
    effect = sub_8004FCB4(identity);
    if (!effect)
        return 0;
    first = (uint32)sub_800EC8F4();
    second = (uint32)sub_800EC8F4();
    w_u32(effect, ((((first & 31u) + 10u) << 8) | ((second & 31u) + 10u) | 0x80000000u));
    return 1;
}
