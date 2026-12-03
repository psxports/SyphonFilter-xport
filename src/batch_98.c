#include "batch.h"

uint32 sub_80047EC8(uint32 entity, uint32 direction, uint32 mode)
{
    uint32 body, model, x, z, angle;
    FUNCTION_MARKER(0x80047EC8, "SCUS_942.40");
    if (!entity)
        return 0;
    body = r_u32(entity + 12);
    if (!body)
    {
        model = r_u32(r_u32(entity + 8) + 12);
        sub_800DD0DC((sint32)model, 0, direction, (sint32)mode);
        return 1;
    }
    sub_800E0C00(direction, body + 192);
    x = r_u32(direction);
    z = r_u32(direction + 8);
    angle = (uint32)ratan2((sint32)x, (sint32)z);
    body = r_u32(entity + 12);
    w_u32(body + 196, angle);
    body = r_u32(entity + 12);
    w_u32(body + 200, mode);
    return 1;
}

uint32 sub_80047F74(uint32 entity, uint32 target, uint32 mode)
{
    uint32 matrix;
    FUNCTION_MARKER(0x80047F74, "SCUS_942.40");
    if (!entity || !target)
        return 0;
    matrix = r_u32(r_u32(target + 8) + 12);
    sub_80047FF4(entity, matrix, mode);
    return 1;
}

uint32 sub_80047FB8(uint32 entity, uint32 target, uint32 mode)
{
    FUNCTION_MARKER(0x80047FB8, "SCUS_942.40");
    if (!entity || !target)
        return 0;
    sub_80047FF4(entity, r_u32(target + 12), mode);
    return 1;
}

uint32 sub_80047FF4(uint32 entity, uint32 target_matrix, uint32 mode)
{
    uint32 body, model, x, y, z, target_x, target_y, target_z, delta[3], angle;
    FUNCTION_MARKER(0x80047FF4, "SCUS_942.40");
    if (!entity || !target_matrix)
        return 0;
    body = r_u32(entity + 12);
    if (!body)
    {
        model = r_u32(r_u32(entity + 8) + 12);
        sub_800DCF64(model, target_matrix, mode);
        return 1;
    }
    x = r_u32(body);
    y = r_u32(body + 4);
    z = r_u32(body + 8);
    (void)r_u32(body + 12);
    target_x = r_u32(target_matrix + 20);
    target_y = r_u32(target_matrix + 24);
    target_z = r_u32(target_matrix + 28);
    delta[0] = target_x - x;
    delta[1] = 0 - target_y - y;
    delta[2] = target_z - z;
    body = r_u32(entity + 12);
    sf_vector_fixed_pitch_native_guest(delta, body + 192);
    angle = (uint32)ratan2((sint32)delta[0], (sint32)delta[2]);
    body = r_u32(entity + 12);
    w_u32(body + 196, angle);
    body = r_u32(entity + 12);
    w_u32(body + 200, mode);
    return 1;
}

static uint32 sf_actor_target_values(uint32 entity, uint32 target_position, uint32 mode, const uint32 *native_target)
{
    uint32 body, model, x, y, z, delta[3], angle;
    if (!entity)
        return 0;
    body = r_u32(entity + 12);
    if (!body)
    {
        model = r_u32(r_u32(entity + 8) + 12);
        if (native_target)
            sf_model_point_target_native(model, 0, native_target, mode);
        else
            sub_800DD464(model, 0, target_position, mode);
        return 1;
    }
    x = r_u32(body);
    y = r_u32(body + 4);
    z = r_u32(body + 8);
    (void)r_u32(body + 12);
    delta[0] = (native_target ? native_target[0] : r_u32(target_position)) - x;
    delta[1] = (native_target ? native_target[1] : r_u32(target_position + 4)) - y;
    delta[2] = (native_target ? native_target[2] : r_u32(target_position + 8)) - z;
    body = r_u32(entity + 12);
    sf_vector_fixed_pitch_native_guest(delta, body + 192);
    angle = (uint32)ratan2((sint32)delta[0], (sint32)delta[2]);
    body = r_u32(entity + 12);
    w_u32(body + 196, angle);
    body = r_u32(entity + 12);
    w_u32(body + 200, mode);
    return 1;
}

uint32 sub_80048108(uint32 entity, uint32 target_position, uint32 mode)
{
    FUNCTION_MARKER(0x80048108, "SCUS_942.40");
    return sf_actor_target_values(entity, target_position, mode, NULL);
}

uint32 sf_actor_target_native(uint32 actor, const uint32 target[3], uint32 mode)
{
    return sf_actor_target_values(actor, 0, mode, target);
}
