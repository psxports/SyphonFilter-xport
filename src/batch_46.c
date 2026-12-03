#include "game_draft.h"

uint32 sub_80145354(void)
{
    uint16 flags;
    uint32 time;
    FUNCTION_MARKER(0x80145354, "FULL.MENU.OVL");
    flags = r_u16(0x8012D69E);
    w_u16(0x8012D69E, (flags & 0xFFFE) | 0x80);
    sub_800D85BC(2, 0, 0);
    sub_8006C7CC();
    sub_8006C12C(1);
    time = r_u32(0x801169A4);
    w_u8(0x80145DA0, 255);
    w_u8(0x80145DA1, 255);
    w_u8(0x80145DA2, 255);
    w_u8(0x80145DA3, 255);
    w_u32(0x801463CC, 9);
    w_u32(0x801463D0, 9);
    w_u32(0x801464B0, 0);
    w_u16(0x8014644E, 0xFFFF);
    w_u32(0x8014629C, 0);
    w_u32(0x80145DA4, 0);
    w_u8(0x801462A0, 0);
    w_u32(0x8014628C, time);
    return 0xFFFF;
}
