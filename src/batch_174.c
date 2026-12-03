#include "game_draft.h"
#include "batch.h"

/* full static MIPS/pseudocode audit: view-matrix-setup-audit.json */

sint32 sub_800C8E28(uint32 view, uint32 matrix)
{
    FUNCTION_MARKER(0x800C8E28, "SCUS_942.40");
    sint16 rotation[9];
    uint32 translation[3];
    for (uint32 index = 0; index < 9; ++index)
    {
        sint32 component = r_u16(matrix + 2 * index);
        rotation[index] = (index & 1) ? -component : component;
    }
    translation[0] = r_u32(matrix + 20);
    translation[1] = 0 - r_u32(matrix + 24);
    translation[2] = r_u32(matrix + 28);
    return sf_view_matrix_native(view, rotation, translation);
}
