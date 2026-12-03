#include "batch.h"

uint32 sub_80141014(void)
{
    FUNCTION_MARKER(0x80141014, "FULL.MENU.OVL");
    return sub_8014101C(r_s16(0x80145DAA));
}

uint32 sub_8014101C(sint32 state)
{
    uint32 offset, object, owner;
    uint16 item;
    FUNCTION_MARKER(0x8014101C, "FULL.MENU.OVL");
    if (!state)
    {
        w_u16(0x80145DA8, 65535);
        sub_80082724();
        if (r_s16(0x80145DAA))
            w_u16(0x80145DA8, 7);
    }
    for (offset = 0; offset < 16u * 44u; offset += 44)
    {
        object = r_u32(0x801464B4) + offset;
        if (r_u32(object + 40))
            sub_800C7B68(r_u32(0x80116998), object);
    }
    object = r_u32(0x80146484);
    if (r_u32(object))
    {
        sub_800C7BF8(r_u32(0x80116998), object);
        object = r_u32(0x80146484);
        owner = r_u32(0x80116998);
        sub_800C7BF8(owner, object + 36u);
    }
    for (offset = 0; offset < 8u * 72u; offset += 72)
    {
        object = r_u32(0x80146488) + offset;
        if (r_u32(object))
        {
            sub_800C7BF8(r_u32(0x80116998), object);
            object = r_u32(0x80146488);
            owner = r_u32(0x80116998);
            sub_800C7BF8(owner, object + offset + 36u);
        }
    }
    item = r_u16(0x8014644E);
    if (item != 65535)
    {
        sub_80086018(item);
        w_u16(0x8014644E, 65535);
    }
    return 65535;
}
