#include "game_draft.h"
#include "batch.h"

/* original evidence: status/decomp/full-pass-v1/gs-light-geometry-api-audit.json */

static void sf_bind_light_matrix_views(void)
{
    MATRIX *directions = (MATRIX *)psx_addr(0x8012DB98u, 32u);
    MATRIX *colors = (MATRIX *)psx_addr(0x8012FA00u, 32u);
    gte_bind_gs_light_matrices(directions, colors);
}

void sub_800E919C(uint32 matrix)
{
    FUNCTION_MARKER(0x800E919Cu, "SCUS_942.40");
    sf_bind_light_matrix_views();
    GsSetLightMatrix((MATRIX *)psx_addr(matrix, 20u));
}

void sub_800E9230(uint32 matrix)
{
    FUNCTION_MARKER(0x800E9230u, "SCUS_942.40");
    sf_bind_light_matrix_views();
    GsSetLightMatrix2((MATRIX *)psx_addr(matrix, 20u));
}

void sub_800E9D64(void)
{
    FUNCTION_MARKER(0x800E9D64u, "SCUS_942.40");
    gs_initialize_geometry_phase();
    w_u16(0x8012F9FAu, 0u);
    w_u16(0x8012F9F8u, 0u);
}
