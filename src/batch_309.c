#include "game_draft.h"
#include "batch.h"

sint32 sub_800E9460(uint32 matrix)
{
    sint32 x, y, z;
    const char *format;
    FUNCTION_MARKER(0x800E9460, "SCUS_942.40");
    x = r_s32(matrix + 20);
    y = r_s32(matrix + 24);
    z = r_s32(matrix + 28);
    format = psx_addr(0x80013D20, 12);
    return sub_800EC914(format, (uint32)x, (uint32)y, (uint32)z);
}
