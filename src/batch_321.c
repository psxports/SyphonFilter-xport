#include "game_draft.h"
#include "batch.h"

static void sf_init_keycard_output_failure(sint16 index, const char *producer)
{
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF: INIT keycard %d: %s failed\n", (int)index, producer));
    abort();
}

uint32 sub_8014EBD4(sint16 index)
{
    uint32 offset, actor, primary, secondary, row, object, payload;
    uint32 position[3], matrix[8], result;
    uint16 rotation[9];
    uint32 coefficient;
    sint16 identity;
    FUNCTION_MARKER(0x8014EBD4u, "FULL.INIT.OVL");
    offset = 76u * (uint32)(sint32)index;
    actor = r_u32(r_u32(0x80115CCCu) + offset + 52u);
    sf_named_resource_native(0x8014C310u, &primary);
    sf_named_resource_native(0x8014C31Cu, &secondary);
    if (!primary)
        sub_800DDC34(1, 0, 0x8014C328u, 257);
    if (!secondary)
        sub_800DDC34(1, 0, 0x8014C328u, 258);
    if (primary)
    {
        row = r_u32(0x80115CCCu) + offset;
        w_u32(row + 36u, 0u);
        sf_static_model_create_native(primary, row + 4u, 0x04010000u, &object);
        if (object)
        {
            w_u32(object + 24u, 0u);
            w_u8(object + 9u, 17u);
            payload = r_u32(object + 12u);
            w_u16(object + 20u, (uint16)((uint32)(sint32)index + 0x2000u));
            /* authorized sf-init-keycard-model-output-errors repair */
            if (!sf_level_position_native(index, position))
                sf_init_keycard_output_failure(index, "position lookup");
            sf_model_set_position_native(payload, 0u, position);
            if (!sf_level_transform_native(index, matrix))
                sf_init_keycard_output_failure(index, "matrix lookup");
            for (coefficient = 0u; coefficient < 9u; ++coefficient)
                rotation[coefficient] = (uint16)(matrix[coefficient >> 1u] >> ((coefficient & 1u) * 16u));
            sf_model_rotation_native(payload, 0u, rotation);
            sub_800C777C(payload);
        }
    }
    else
        object = 0u;
    w_u32(actor + 8u, object);
    if (object && secondary)
    {
        w_u32(r_u32(object + 16u) + 36u, secondary);
        object = r_u32(actor + 8u);
        w_u8(object + 10u, r_u8(object + 10u) | 8u);
    }
    identity = r_s16(actor + 2u);
    result = r_u32(0x80115CCCu) + 76u * (uint32)(sint32)identity + 56u;
    w_u32(actor + 24u, result);
    return result;
}
