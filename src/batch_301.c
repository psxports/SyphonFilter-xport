#include "batch.h"

uint32 sub_80143628(void)
{
    uint32 record = 0x80145DACu, handles = 0x80145DB4u;
    uint32 weapon = 1, total, object, index, packets;
    sint32 name, state;
    FUNCTION_MARKER(0x80143628, "FULL.MENU.OVL");
    do
    {
        w_u32(record, 1);
        record += 12u;
        name = r_s16(0x8010C39Cu + (weapon << 5));
        w_u32(handles, 0x80146408u + (weapon << 1));
        w_u32(handles - 4u, 0x8010DE20u + ((uint32)name << 2));
        handles += 12u;
        weapon = sub_80045A84((sint32)weapon);
    } while (weapon != 1);
    total = (record - 0x80145DACu) * 0xAAAAAAABu;
    state = r_s16(0x80145DA8);
    w_u8(0x801462AE, (sint32)total >> 2);
    if (state == 6)
        return 6;
    object = r_u32(0x801464B4);
    for (index = 0; index < 16; ++index)
    {
        w_u16(object + 10u, 0);
        w_u16(object + 8u, 0);
        object += 44u;
    }
    w_u16(0x80145DA8, 6);
    packets = r_u32(0x80146460);
    w_u16(0x80145DAA, 0);
    return sub_800827FC(0x8013DF20, packets, 61440, 0, 0x801432F8);
}
