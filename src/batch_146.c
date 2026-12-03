#include "batch.h"

uint32 sub_8008E280(uint32 actor, sint32 identity)
{
    uint32 model, table, target, kind, target_position[4], result, dot;
    uint32 direction_x, direction_z, origin_x, origin_z;
    FUNCTION_MARKER(0x8008E280, "SCUS_942.40");
    model = r_u32(actor + 8);
    model = r_u32(model + 12);
    direction_x = r_s16(model + 4);
    (void)r_s16(model + 10);
    direction_z = r_s16(model + 16);
    origin_x = r_u32(model + 20);
    (void)r_u32(model + 24);
    origin_z = r_u32(model + 28);
    table = r_u32(0x80115CCC);
    target = r_u32(table + 76 * (uint32)identity + 52);
    kind = r_u8(target + 34);
    if (kind - 1 >= 2)
        target = r_u32(0x80116B9C);
    model = r_u32(target + 12);
    target_position[0] = r_u32(model);
    target_position[1] = r_u32(model + 4);
    target_position[2] = r_u32(model + 8);
    target_position[3] = r_u32(model + 12);
    dot = (target_position[0] - origin_x) * direction_x;
    dot += (target_position[2] - origin_z) * direction_z;
    result = r_u8(actor);
    if ((sint32)dot > 0)
        result &= 0xFD;
    else
        result |= 2;
    w_u8(actor, result);
    return result;
}

uint32 sub_8008E3BC(uint32 actor)
{
    uint32 result, model;
    FUNCTION_MARKER(0x8008E3BC, "SCUS_942.40");
    result = r_u8(actor) & 1;
    if (result)
    {
        model = r_u32(actor + 8);
        result = r_u8(model + 8) & 0xF7;
        w_u8(model + 8, result);
    }
    return result;
}
