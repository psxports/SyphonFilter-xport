#include "game_draft.h"

uint32 sub_8015421C(void)
{
    uint32 loaded, index, descriptor, rectangle, context, result = 0;
    sint32 x, y, source_x, source_y;
    FUNCTION_MARKER(0x8015421C, "FULL.INIT.OVL");
    sf_named_resource_native(0x8014C4F4, &loaded);
    if (loaded != 0)
    {
        sf_draft_call(0x8002234C, 1, &loaded);
        sub_800223BC(1);
    }
    else
        sub_800223BC(0xFFFFFFFF);
    context = r_u32(0x80116A60);
    x = r_s16(context + 84);
    if (x != 0)
    {
        y = r_s16(context + 86);
        source_x = r_s16(context + 88);
        source_y = r_s16(context + 90);
        w_u16(0x8012F950, x);
        w_u16(0x8012F95A, y + 64);
        w_u16(0x8012F962, y + 64);
        w_u16(0x8012F952, y);
        w_u16(0x8012F954, 1);
        w_u16(0x8012F956, 64);
        w_u16(0x8012F958, x + 63);
        w_u16(0x8012F95C, 1);
        w_u16(0x8012F95E, 64);
        w_u16(0x8012F960, x);
        w_u16(0x8012F964, 1);
        w_u16(0x8012F966, 64);
        w_u16(0x8012F968, x);
        w_u16(0x8012F96A, y + 128);
        w_u16(0x8012F96C, 1);
        w_u16(0x8012F96E, 64);
        w_u16(0x8012F970, x + 63);
        w_u16(0x8012F972, y + 192);
        w_u16(0x8012F974, 1);
        w_u16(0x8012F976, 64);
        w_u16(0x8012F978, x);
        w_u16(0x8012F97A, y + 192);
        w_u16(0x8012F97C, 1);
        w_u16(0x8012F97E, 64);
        for (index = 0; index < 6; ++index)
        {
            descriptor = 0x80130D40 + 32 * index;
            rectangle = 0x8012F950 + 8 * index;
            sub_800E7FC4(descriptor, rectangle, source_x + index, source_y);
            w_u32(descriptor - 4, 1);
            w_u32(descriptor - 8, 0);
        }
        w_u16(0x8012F984, 63);
        w_u16(0x8012F986, 256);
        w_u16(0x8012F980, x + 1);
        w_u16(0x8012F982, y);
        sub_800E7FC4(0x80130E00, 0x8012F980, x, y);
        w_u32(0x80130DFC, 1);
        w_u32(0x80130DF8, 0);
        for (index = 0; index < 6; ++index)
        {
            rectangle = 0x8012F988 + 8 * index;
            w_u16(rectangle, source_x + index);
            w_u16(rectangle + 4, 1);
            w_u16(rectangle + 6, 64);
            w_u16(rectangle + 2, source_y);
        }
        sub_800E7FC4(0x80130E20, 0x8012F988, x + 63, y + 64);
        w_u32(0x80130E1C, 1);
        w_u32(0x80130E18, 0);
        sub_800E7FC4(0x80130E40, 0x8012F990, x + 62, y + 64);
        w_u32(0x80130E3C, 1);
        w_u32(0x80130E38, 0);
        sub_800E7FC4(0x80130E60, 0x8012F998, x + 63, y);
        w_u32(0x80130E5C, 1);
        w_u32(0x80130E58, 0);
        sub_800E7FC4(0x80130E80, 0x8012F9A0, x + 63, y + 192);
        w_u32(0x80130E7C, 1);
        w_u32(0x80130E78, 0);
        sub_800E7FC4(0x80130EA0, 0x8012F9A8, x + 62, y + 192);
        w_u32(0x80130E9C, 1);
        w_u32(0x80130E98, 0);
        result = sub_800E7FC4(0x80130EC0, 0x8012F9B0, x + 63, y + 128);
        w_u32(0x80130EBC, 1);
        w_u32(0x80130EB8, 0);
    }
    sub_800223CC(0);
    return result;
}

void sub_800223BC(uint32 mode)
{
    FUNCTION_MARKER(0x800223BCu, "SCUS_942.40");
    w_u8(0x80119234u, (uint8)mode);
}

void sub_800223CC(uint32 mode)
{
    FUNCTION_MARKER(0x800223CCu, "SCUS_942.40");
    w_u32(0x80119230u, mode & 255u);
}

uint32 sub_800E7FC4(uint32 packet, uint32 rectangle, uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x800E7FC4u, "SCUS_942.40.DEP");
    return SetDrawMovePSX(packet, rectangle, x, y);
}
