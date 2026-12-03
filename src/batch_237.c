#include "batch.h"

uint32 sub_80024F94(sint16 identity, uint32 event)
{
    FUNCTION_MARKER(0x80024F94u, "SCUS_942.40");
    uint16 enabled;
    sint16 target;
    if (event != 48u)
        return 48u;
    enabled = r_u16(0x80116A98u);
    if (!enabled)
        return 0xFFFFFFFFu;
    target = r_s16(0x80116A9Au);
    if (target == -1)
        return 0xFFFFFFFFu;
    return sub_80015364((uint8)enabled, 4u, identity, target, 0, 0, 0, 0);
}

uint32 sub_80024FFC(uint32 actor, uint32 object, uint32 payload, sint32 identity)
{
    FUNCTION_MARKER(0x80024FFCu, "SCUS_942.40");
    uint32 position[3];
    uint32 objects;
    uint32 row;
    uint32 target;
    sint16 current;
    if (identity != -1 && identity != 666)
    {
        uint32 type;
        uint32 types;
        objects = r_u32(0x80115CCCu);
        type = r_u32(objects + 76u * (uint32)identity);
        types = r_u32(0x80116B98u);
        if (r_s16(types + 20u * type) == 119)
        {
            row = objects + 76u * (uint32)(sint32)(sint16)identity;
            position[0] = r_u32(row + 24u);
            position[1] = r_u32(row + 28u);
            position[2] = r_u32(row + 32u);
            sf_camera_effect_position_native(1u, 0u, position, payload, 1u);
        }
    }
    current = r_s16(0x80116A9Au);
    objects = r_u32(0x80115CCCu);
    target = r_u32(objects + 76u * (uint32)(sint32)current + 52u);
    if (!target || !r_u32(target + 8u))
    {
        current = r_s16(0x80116A9Au);
        objects = r_u32(0x80115CCCu);
        row = objects + 76u * (uint32)(sint32)current;
        position[0] = r_u32(row + 24u);
        position[1] = r_u32(row + 28u);
        position[2] = r_u32(row + 32u);
    }
    else
    {
        position[0] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 20u);
        position[1] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 24u);
        position[2] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 28u);
        position[1] = 0u - position[1];
    }
    if (r_u8(object + 34u) == 9u)
        return 9u;
    return sf_actor_target_from_position_native(actor, 0u, position, 0u);
}
