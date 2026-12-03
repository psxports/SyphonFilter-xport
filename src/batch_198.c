#include "batch.h"

static uint32 sf_model_point_target_values(uint32 model, uint32 reference, uint32 point, uint32 twist, const uint32 *native_point)
{
    sint32 position[3];
    sint32 result = sf_model_position_native(model, reference, position);
    uint32 direction[3];
    direction[0] = (native_point ? native_point[0] : r_u32(point)) - (uint32)position[0];
    direction[1] = (native_point ? native_point[1] : r_u32(point + 4)) - (uint32)position[1];
    direction[2] = (native_point ? native_point[2] : r_u32(point + 8)) - (uint32)position[2];
    if (result)
        return result;
    return sf_model_direction_native(model, reference, direction, twist);
}

uint32 sub_800DD464(uint32 model, uint32 reference, uint32 point, uint32 twist)
{
    FUNCTION_MARKER(0x800DD464, "SCUS_942.40");
    return sf_model_point_target_values(model, reference, point, twist, NULL);
}

uint32 sf_model_point_target_native(uint32 model, uint32 reference, const uint32 point[3], uint32 twist)
{
    return sf_model_point_target_values(model, reference, 0, twist, point);
}

sint32 sub_800DD508(uint32 model, uint32 reference, uint32 point, uint32 upper_axis, uint32 twist)
{
    FUNCTION_MARKER(0x800DD508, "SCUS_942.40");
    sint32 position[3];
    sint32 result = sf_model_position_native(model, reference, position);
    uint32 direction[3];
    direction[0] = r_u32(point) - (uint32)position[0];
    direction[1] = r_u32(point + 4) - (uint32)position[1];
    direction[2] = r_u32(point + 8) - (uint32)position[2];
    if (result)
        return result;
    return sf_model_direction_up_native(model, reference, direction, upper_axis, twist);
}
