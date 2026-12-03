#include "batch.h"

uint32 sub_80144F1C(void)
{
    uint32 allocation, pool, reserve, quads, catalog, buffer, source, text;
    uint32 cursor, target, row, corner, used, result, first, second;
    uint32 top = 12, bottom = 23, directory;
    uint16 item;
    uint8 window;
    sint32 level;
    char filename[32];
    FUNCTION_MARKER(0x80144F1C, "FULL.MENU.OVL");
    sub_80016F90(3);
    allocation = sub_800CB118(88760);
    pool = allocation + 15400u;
    w_u32(0x80146458, allocation + 17380u);
    w_u32(0x80146454, allocation);
    w_u32(0x801464B4, allocation + 18480u);
    w_u32(0x80146460, allocation + 19184u);
    reserve = allocation + 80624u;
    w_u32(0x8014648C, reserve + 1024u);
    w_u32(0x80146484, reserve + 1060u);
    w_u32(0x80115F34, reserve + 1132u);
    w_u32(0x80146488, reserve + 2248u);
    w_u32(0x80146450, pool);
    w_u32(0x80146464, reserve);
    w_u32(0x80115F38, reserve + 2824u);
    quads = reserve + 5512u;
    catalog = sub_80017FFC();
    buffer = r_u32(0x80146450);
    w_u32(0x80146468, catalog);
    sub_800848D4(buffer, 45);
    sub_800848D4(r_u32(0x80146454), 350);
    sub_800848D4(r_u32(0x80146458), 25);
    sub_80084E18(0);
    w_u8(0x80145DA0, sub_80084998(-140, -88, 165, 155));
    w_u8(0x80145DA1, sub_80084998(60, 14, 100, 100));
    w_u8(0x80145DA3, sub_80084998(44, -80, 109, 70));
    result = sub_80084998(-140, 80, 165, 10);
    window = r_u8(0x80145DA0);
    w_u8(0x80145DA2, result);
    sub_80084DD0(window, 110, 130, 200);
    sub_80084DD0(r_u8(0x80145DA3), 110, 130, 200);
    sub_80084DD0(r_u8(0x80145DA1), 110, 130, 200);
    sub_80084DD0(r_u8(0x80145DA2), 130, 160, 200);
    sub_80084CC0(r_u8(0x80145DA1), 0);
    sub_80084D70(r_u8(0x80145DA3), 1);
    cursor = 0x80145E50u;
    w_u32(0x801462A4, 0x80145E48);
    for (row = 0; row < 6; ++row)
    {
        source = r_u32(cursor - 4u);
        window = r_u8(0x80145DA1);
        text = r_u32(source);
        result = sub_8008582C(window, text, 0xFFFFFFFFu, pool);
        target = r_u32(cursor);
        w_u16(target, result);
        target = r_u32(cursor);
        item = r_u16(target);
        if (item == 65535)
        {
            sub_80145418();
            break;
        }
        sub_8008616C(item, 2048);
        item = r_u16(r_u32(cursor));
        used = sub_800862DC(item, 1);
        pool += 44u * used;
        for (corner = 0; corner < 4; ++corner)
        {
            first = corner & 2u ? (bottom << 16) | 160u : (top << 16) | 60u;
            second = corner & 1u ? (top << 16) | 160u : (bottom << 16) | 60u;
            sub_800C8148(quads + 24u * (corner + 4u * row), 0x00C8826E, first, second);
        }
        top += 16u;
        bottom += 16u;
        cursor += 12u;
    }
    sub_800E5000(0);
    sub_800E530C(0x8013DCA4, r_s32(0x80146464));
    buffer = r_u32(0x80115F34);
    sub_800C7CEC(buffer + 1080u, 0, 0, 0, 0, 0);
    buffer = r_u32(0x80115F34);
    w_u32(buffer + 1084u, 5);
    level = r_s16(0x80130C88);
    directory = r_u32(0x80102D1Cu + ((uint32)level << 2));
    sf_sprintf_one_string_native(filename, 0x8013DF44, directory);
    sf_archive_directory_native(filename, r_u32(0x80146468));
    sub_80140058(0);
    w_u16(0x80146474, 60);
    w_u16(0x80146476, 12);
    w_u16(0x80146478, 0);
    w_u16(0x8014647A, 11);
    return sub_800CA750();
}
