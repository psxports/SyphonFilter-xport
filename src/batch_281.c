#include "game_draft.h"
#include "batch.h"

sint32 sub_80148610(uint16 item)
{
    FUNCTION_MARKER(0x80148610u, "FULL.TITLE.OVL");
    uint32 rectangle = sub_800864F8(item, 0);
    uint32 x = r_u16(rectangle);
    uint32 width = r_u16(rectangle + 4u);
    uint32 y, height, redraw;
    sint32 left, top, expanded_width, expanded_height;
    w_u16(rectangle, x - 3u);
    y = r_u16(rectangle + 2u);
    w_u16(rectangle + 4u, width + 6u);
    w_u16(rectangle + 2u, y - 2u);
    height = r_u16(rectangle + 6u);
    redraw = r_u32(0x8014B468u);
    w_u16(rectangle + 6u, height + 4u);
    if (redraw == 0u)
        sub_8006BC98(5, 2u, 0, 0u);
    left = r_s16(rectangle);
    top = r_s16(rectangle + 2u);
    expanded_width = r_s16(rectangle + 4u);
    expanded_height = r_s16(rectangle + 6u);
    return sub_801473A4(left, top, expanded_width, expanded_height);
}
