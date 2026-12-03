#include "batch.h"

/* original SCUS_942.40 800E0F90, complete MIPS and pseudocode reviewed */
sint32 sub_800E0F90(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0F90u, "SCUS_942.40");
    sint32 x = r_s32(vector);
    sint32 z = r_s32(vector + 8u);
    w_u32(output + 4u, ratan2(x, z));
    sub_800E0B8C(vector, output);
    w_u32(output + 8u, 0);
    return 0;
}
