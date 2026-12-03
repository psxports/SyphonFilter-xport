#include "game_draft.h"
#include "batch.h"

uint32 sub_800193EC(uint32 owner, uint32 settings)
{
    uint32 view, matrix[8], direction[4], reference, value, displacement;
    sint32 heading;
    FUNCTION_MARKER(0x800193ECu, "SCUS_942.40");
    view = r_u32(owner + 320u);
    if (view != 0u)
    {
        sf_camera_matrix_native(r_u32(view), matrix);
        sf_apply_transpose_matrix_lv_to_native(matrix, settings + 8u, direction);
    }
    else
    {
        direction[0] = r_u32(settings + 8u);
        direction[1] = r_u32(settings + 12u);
        direction[2] = r_u32(settings + 16u);
        direction[3] = r_u32(settings + 20u);
    }
    if (r_u32(settings + 28u) == 1u)
        sf_vector_fixed_pitch_native_guest(direction, settings + 8u);
    if (r_u32(settings + 32u) == 1u)
    {
        if (direction[0] != 0u || direction[2] != 0u)
        {
            sf_vector_heading_native(direction, &heading);
            w_u32(settings + 12u, (uint32)heading);
        }
        else
        {
            value = r_u32(owner + 64u);
            w_u32(settings + 12u, value);
        }
    }
    if (r_u32(settings + 36u) == 1u)
    {
        value = r_u32(owner + 68u);
        w_u32(settings + 16u, value);
    }
    reference = r_u32(owner + 316u);
    if (reference != 0u)
    {
        value = r_u32(settings + 8u);
        displacement = r_u32(reference);
        w_u32(settings + 8u, value - displacement);
        reference = r_u32(owner + 316u);
        value = r_u32(settings + 12u);
        displacement = r_u32(reference + 4u);
        w_u32(settings + 12u, value - displacement);
        reference = r_u32(owner + 316u);
        value = r_u32(settings + 16u);
        displacement = r_u32(reference + 8u);
        w_u32(settings + 16u, value - displacement);
    }
    return (uint8)sub_800191F0(owner, (sint32)settings);
}
