#include "game_draft.h"
#include "batch.h"

/* original evidence: status/decomp/full-pass-v1/gte-state-api-audit.json */

void sub_800E9170(uint32 matrix)
{
    FUNCTION_MARKER(0x800E9170u, "SCUS_942.40");
    SetRotMatrix((MATRIX *)psx_addr(matrix, 20u));
    SetTransMatrix((MATRIX *)psx_addr(matrix, 32u));
}

void sub_800EB744(uint32 matrix)
{
    FUNCTION_MARKER(0x800EB744u, "SCUS_942.40");
    SetLightMatrix((MATRIX *)psx_addr(matrix, 20u));
}

void sub_800EB774(uint32 matrix)
{
    FUNCTION_MARKER(0x800EB774u, "SCUS_942.40");
    SetColorMatrix((MATRIX *)psx_addr(matrix, 20u));
}
