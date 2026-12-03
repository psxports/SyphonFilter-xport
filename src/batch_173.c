#include "game_draft.h"
#include "batch.h"

/* full static MIPS/pseudocode audit: textured-gouraud-model-links-audit.json */

sint32 sub_800C7FB0(uint32 packet, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour0, uint32 colour1, uint32 colour2, uint32 colour3, uint32 texture, uint32 blend)
{
    FUNCTION_MARKER(0x800C7FB0, "SCUS_942.40");
    w_u32(packet + 28, xy1);
    w_u32(packet + 4, 0);
    w_u32(packet + 8, 0x0C000000);
    w_u32(packet + 16, xy0);
    w_u32(packet + 40, xy2);
    w_u32(packet + 12, colour0 | 0x3C000000);
    w_u32(packet + 24, colour1);
    w_u32(packet + 36, colour2);
    w_u32(packet + 48, colour3);
    w_u32(packet + 52, xy3);
    uint32 mode = r_u32(texture + 12) & 3;
    uint32 shift = mode == 0 ? 2 : (mode == 1 ? 1 : 0);
    sint16 texture_x = r_s16(texture + 16);
    sint16 texture_y = r_s16(texture + 18);
    uint16 page = sub_800E7F14(mode, blend, texture_x, texture_y);
    uint32 cell = page < 16 ? page : page - 16;
    uint32 u = ((uint32)r_s16(texture + 16) - (cell << 6)) << shift;
    sint32 v = r_s16(texture + 18);
    if (v >= 256)
        v -= 256;
    uint32 width = r_u16(texture + 20);
    sint32 height = r_u16(texture + 22);
    w_u8(packet + 20, u);
    w_u8(packet + 21, v);
    uint32 clut_y = r_u16(texture + 30);
    uint32 clut_x = r_u16(texture + 28);
    w_u8(packet + 33, v);
    w_u16(packet + 34, page);
    w_u8(packet + 44, u);
    clut_x = (clut_x >> 4) & 63;
    uint32 last_u = u + (width << shift) - 1;
    sint32 last_v = v + height - 1;
    w_u16(packet + 22, (clut_y << 6) | clut_x);
    w_u8(packet + 32, last_u);
    w_u8(packet + 45, last_v);
    w_u8(packet + 56, last_u);
    w_u8(packet + 57, last_v);
    return clut_x;
}
