#include "batch.h"

uint32 sub_80145418(void)
{
    uint16 item, flags;
    uint32 frame, deadline, menu, callback, selection, cursor, end;
    FUNCTION_MARKER(0x80145418, "FULL.MENU.OVL");
    sub_8006BC98(5, 2, 0, 0);
    item = r_u16(0x8014644E);
    if (item != 65535)
    {
        item = (uint16)sub_80086EA0(item, 0x8013D634);
        sub_80086018(item);
        w_u16(0x8014644E, 65535);
    }
    sub_80084C30(r_u8(0x80145DA0));
    sub_80084C30(r_u8(0x80145DA1));
    frame = r_u32(0x801169A4);
    deadline = r_u32(0x80146290);
    if (frame >= deadline)
    {
        menu = r_u32(0x8014629C);
        callback = r_u32(0x80146388u + (menu << 2));
        if (!callback && !menu)
        {
            selection = r_u32(0x80145DA4);
            selection = r_u8(0x80146294u + selection);
            callback = r_u32(0x80146388u + (selection << 2));
        }
        if (callback)
            sf_menu_cleanup_native(callback);
    }
    cursor = r_u32(0x80115F34);
    end = cursor + 1116u;
    while (cursor < end)
    {
        sub_800C7BF8(r_u32(0x80116998), cursor);
        end = r_u32(0x80115F34) + 1116u;
        cursor += 36u;
    }
    cursor = r_u32(0x8014648C);
    end = cursor + 36u;
    while (cursor < end)
    {
        sub_800C7BF8(r_u32(0x80116998), cursor);
        end = r_u32(0x8014648C) + 36u;
        cursor += 36u;
    }
    cursor = r_u32(0x80115F38);
    end = cursor + 3264u;
    while (cursor < end)
    {
        sub_800C7BF8(r_u32(0x80116998), cursor);
        end = r_u32(0x80115F38) + 3264u;
        cursor += 24u;
    }
    sub_80084C30(r_u8(0x80145DA2));
    sub_80084C30(r_u8(0x80145DA3));
    sub_80141014();
    w_u32(0x8014628C, 0xFFFFFFFFu);
    w_u32(0x80146290, 0xFFFFFFFFu);
    w_u32(0x80146454, 0);
    w_u32(0x80115F34, 0);
    w_u32(0x80115F38, 0);
    sub_80084E18(1);
    sub_80044848(1);
    sub_800CB1FC();
    sub_80040294();
    sub_80016094();
    sub_800E5000(0);
    sub_800E52AC(0x8013DCA4, r_s32(0x80146464));
    sub_8008040C(14, 0);
    sub_8008040C(15, 0);
    sub_8008040C(30, 0);
    if ((uint32)r_u16(0x80130C88) - 11u < 2u)
        sub_8008040C(31, 0);
    w_u16(0x80145DA8, 65535);
    sub_800DF3B0(0x8014645C);
    flags = r_u16(0x8012D69E);
    w_u16(0x8012D69E, (flags | 1u) & 0xFF7Fu);
    sub_800CA718();
    return sub_800CA780(0xFFFFFFFFu, 30, 0);
}
