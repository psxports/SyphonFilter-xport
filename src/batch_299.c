#include "batch.h"

uint32 sub_8013F148(void)
{
    FUNCTION_MARKER(0x8013F148, "FULL.MENU.OVL");
    sub_80092428();
    sub_80145418();
    sub_80044848(0);
    return sub_80014D24(r_s16(0x80130C88));
}

uint32 sub_8013FBB8(void)
{
    uint32 index, packets, value, selection, record, offset, text;
    FUNCTION_MARKER(0x8013FBB8, "FULL.MENU.OVL");
    for (index = 0; index < 26; ++index)
    {
        packets = r_u32(0x80146460);
        value = r_u32(packets + 4u * index);
        if (value < packets || packets + 61440u < value)
            sub_80082724();
    }
    selection = r_u32(0x80145DA4);
    record = r_u32(0x80145DB4u + 12u * selection);
    offset = (uint32)((sint32)(record - 0x80146408u) >> 1) << 2;
    packets = r_u32(0x80146460);
    text = r_u32(packets + offset);
    sub_8013F188(text, 1, 0, 0x8013FAC0);
    if ((uint8)sf_menu_batch_42.sub_8013FA58())
        return sf_menu_batch_41.sub_8013E9A8(3, 4);
    return sf_menu_batch_41.sub_8013E9A8(4, 9);
}

uint32 sub_8013FCB4(void)
{
    uint32 previous, mode, callback;
    FUNCTION_MARKER(0x8013FCB4, "FULL.MENU.OVL");
    previous = r_u32(0x80145DA4);
    sub_8013F020();
    mode = r_u32(0x80146284);
    if (mode < 2)
    {
        callback = r_u32(0x80146288);
        if (!callback)
            return 0;
        return sf_menu_action_native(callback, 1);
    }
    if (mode == 2 && previous)
        return sf_menu_action_native(r_u32(0x80146288), 1);
    return 2;
}
