#include "batch.h"

sint32 sub_8006D3C8(void)
{
    sint32 channel;
    uint32 program;
    FUNCTION_MARKER(0x8006D3C8u, "SCUS_942.40");
    channel = r_s32(0x80116810u);
    program = r_u32(0x80116814u);
    return sub_8006BC98(channel, program, 0, 0u);
}
