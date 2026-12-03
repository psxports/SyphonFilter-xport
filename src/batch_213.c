#include "batch.h"

/* original SCUS_942.40 packet wrappers, complete MIPS and pseudocode reviewed */
uint32 sub_800E5D8C(uint32 packet, uint32 texture_window)
{
    FUNCTION_MARKER(0x800E5D8Cu, "SCUS_942.40");
    w_u8(packet + 3u, 2);
    uint32 command = 0;
    if (texture_window)
    {
        PSX_RECT window;
        window.x = r_u8(texture_window);
        window.w = r_s16(texture_window + 4u);
        window.y = r_u8(texture_window + 2u);
        window.h = r_s16(texture_window + 6u);
        command = psx_texture_window(&window);
    }
    w_u32(packet + 4u, command);
    w_u32(packet + 8u, 0);
    return command;
}

uint32 sub_800E5E44(uint32 packet, uint32 offset)
{
    FUNCTION_MARKER(0x800E5E44u, "SCUS_942.40");
    w_u8(packet + 3u, 2);
    sint16 position[2];
    position[0] = r_s16(offset);
    position[1] = r_s16(offset + 2u);
    DR_OFFSET native_packet = {0};
    SetDrawOffset(&native_packet, position);
    uint32 command = native_packet.code[0];
    w_u32(packet + 4u, command);
    w_u32(packet + 8u, 0);
    return command;
}
