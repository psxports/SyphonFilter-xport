#include "batch.h"

uint32 sub_800DCF64(uint32 model, uint32 target, uint32 twist)
{
    FUNCTION_MARKER(0x800DCF64, "SCUS_942.40");
    sint32 first[3];
    sint32 second[3];
    sf_model_position_native(model, 0, first);
    sf_model_position_native(target, 0, second);
    uint32 direction[3];
    direction[0] = (uint32)second[0] - (uint32)first[0];
    direction[1] = (uint32)second[1] - (uint32)first[1];
    direction[2] = (uint32)second[2] - (uint32)first[2];
    return sf_model_direction_native(model, 0, direction, twist);
}
