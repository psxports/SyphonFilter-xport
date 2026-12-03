#include "batch.h"

/* original SCUS_942.40 angle functions, complete MIPS and pseudocode reviewed */
sint32 sub_800E0C54(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0C54u, "SCUS_942.40");
    uint32 y = r_u32(vector + 4u);
    uint32 z = r_u32(vector + 8u);
    uint32 vertical = SquareRoot0((sint32)(y * y + z * z));
    sint32 x = r_s32(vector);
    w_u32(output, ratan2(x, (sint32)vertical));
    return 0;
}

sint32 sub_800E0D54(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0D54u, "SCUS_942.40");
    uint32 z = r_u32(vector + 8u);
    sint32 x = r_s32(vector);
    w_u32(output, ratan2((sint32)(0u - z), x));
    return 0;
}

sint32 sub_800E0D90(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0D90u, "SCUS_942.40");
    sint32 y = r_s32(vector + 4u);
    sint32 x = r_s32(vector);
    w_u32(output, ratan2(y, x));
    return 0;
}

sint32 sub_800E0DD0(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0DD0u, "SCUS_942.40");
    uint32 x = r_u32(vector);
    sint32 y = r_s32(vector + 4u);
    w_u32(output, ratan2((sint32)(0u - x), y));
    return 0;
}

sint32 sub_800E0E0C(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0E0Cu, "SCUS_942.40");
    sint32 z = r_s32(vector + 8u);
    sint32 y = r_s32(vector + 4u);
    w_u32(output, ratan2(z, y));
    return 0;
}

sint32 sub_800E0E4C(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0E4Cu, "SCUS_942.40");
    uint32 y = r_u32(vector + 4u);
    sint32 z = r_s32(vector + 8u);
    w_u32(output, ratan2((sint32)(0u - y), z));
    return 0;
}
