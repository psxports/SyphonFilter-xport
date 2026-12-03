#include "batch.h"

uint32 sub_801419F4(uint32 delta)
{
    FUNCTION_MARKER(0x801419F4, "FULL.MENU.OVL");
    return sub_801419FC(delta, r_u32(0x80145DA4));
}

uint32 sub_801419FC(uint32 delta, uint32 selection)
{
    sint32 channel, volume;
    uint32 sum, packets;
    FUNCTION_MARKER(0x801419FC, "FULL.MENU.OVL");
    channel = (sint32)(selection - 4);
    sum = (uint32)sub_8006B854(channel) + delta;
    volume = (sint16)sum;
    if (volume < 0)
        volume = 0;
    if (volume >= 128)
        volume = 127;
    sub_8006B824(channel, volume);
    packets = r_u32(0x80146460) + 120 * (uint32)channel;
    return sf_menu_batch_41.sub_8013F5FC(packets, volume);
}
