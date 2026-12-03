#include "batch.h"

static sint32 sf_model_direction_up_normalized(uint32 model, uint32 reference, const sint32 forward[3], uint32 upper_axis, uint32 twist)
{
    VECTOR forward_vector;
    forward_vector.vx = forward[0];
    forward_vector.vy = forward[1];
    forward_vector.vz = forward[2];
    VECTOR *upper = (VECTOR *)psx_addr(upper_axis, 12);
    if (!upper)
        abort();
    VECTOR right_vector;
    OuterProduct12(upper, &forward_vector, &right_vector);
    sint32 right[3];
    right[0] = right_vector.vx;
    right[1] = right_vector.vy;
    right[2] = right_vector.vz;
    if (!right[0] && !right[1] && !right[2])
        right[2] = 4096;
    sf_vector_normalize_native(right);
    return sf_model_direction_basis_native(model, reference, forward, right, twist);
}

sint32 sf_model_direction_up_native(uint32 model, uint32 reference, const uint32 direction[3], uint32 upper_axis, uint32 twist)
{
    if (!model || !direction)
        return 1;
    if (!direction[0] && !direction[1] && !direction[2])
        return 1;
    sint32 forward[3];
    forward[0] = direction[0];
    forward[1] = direction[1];
    forward[2] = direction[2];
    sf_vector_normalize_native(forward);
    return sf_model_direction_up_normalized(model, reference, forward, upper_axis, twist);
}

sint32 sub_800DD290(uint32 model, uint32 reference, uint32 direction, uint32 upper_axis, uint32 twist)
{
    FUNCTION_MARKER(0x800DD290, "SCUS_942.40");
    if (!model || !direction)
        return 1;
    if (!r_u32(direction) && !r_u32(direction + 4) && !r_u32(direction + 8))
        return 1;
    sint32 forward[3];
    sf_vector_normalize_guest_output_native(direction, forward);
    return sf_model_direction_up_normalized(model, reference, forward, upper_axis, twist);
}

sint32 sub_800DD018(uint32 model, uint32 target, uint32 upper_axis, uint32 twist)
{
    FUNCTION_MARKER(0x800DD018, "SCUS_942.40");
    sint32 first[3];
    sint32 second[3];
    sf_model_position_native(model, 0, first);
    sf_model_position_native(target, 0, second);
    uint32 direction[3];
    direction[0] = (uint32)second[0] - (uint32)first[0];
    direction[1] = (uint32)second[1] - (uint32)first[1];
    direction[2] = (uint32)second[2] - (uint32)first[2];
    return sf_model_direction_up_native(model, 0, direction, upper_axis, twist);
}
