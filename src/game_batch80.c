#include "game_draft.h"

sint32 sub_801473A4(sint32 x, sint32 y, sint32 z, sint32 w)
{
    FUNCTION_MARKER(0x801473A4u, "FULL.TITLE.OVL");
    sint32 first, second, difference, step;
    w_u32(0x8014B248u, (((uint32)x << 6) & 0xFFFFu) | ((uint32)y << 22));
    first = r_s16(0x8014B248u);
    second = r_s16(0x8014B240u);
    w_u32(0x8014B24Cu, (((uint32)z << 6) & 0xFFFFu) | ((uint32)w << 22));
    difference = first - second;
    step = difference / 8;
    first = r_s16(0x8014B24Au);
    second = r_s16(0x8014B242u);
    w_u16(0x8014B250u, step);
    difference = first - second;
    step = difference / 8;
    first = r_s16(0x8014B24Cu);
    second = r_s16(0x8014B244u);
    w_u16(0x8014B252u, step);
    difference = first - second;
    step = difference / 8;
    first = r_s16(0x8014B24Eu);
    second = r_s16(0x8014B246u);
    w_u16(0x8014B254u, step);
    difference = first - second;
    step = difference / 8;
    w_u16(0x8014B256u, step);
    return step;
}
