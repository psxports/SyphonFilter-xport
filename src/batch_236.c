#include "batch.h"

sint32 sub_80024E84(sint16 identity)
{
    FUNCTION_MARKER(0x80024E84u, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 entity = r_u32(objects + 76u * (uint32)(sint32)identity + 52u);
    uint32 vector[3];
    uint32 output;
    sint32 heading;
    vector[0] = (uint32)(sint32)r_s16(r_u32(r_u32(entity + 8u) + 12u) + 4u);
    vector[1] = (uint32)(sint32)r_s16(r_u32(r_u32(entity + 8u) + 12u) + 10u);
    vector[2] = (uint32)(sint32)r_s16(r_u32(r_u32(entity + 8u) + 12u) + 16u);
    vector[0] = 0u - vector[0];
    vector[2] = 0u - vector[2];
    output = r_u32(entity + 12u) + 192u;
    sf_vector_fixed_pitch_native_guest(vector, output);
    heading = ratan2((sint32)vector[0], (sint32)vector[2]);
    w_u32(r_u32(entity + 12u) + 196u, (uint32)heading);
    w_u32(r_u32(entity + 12u) + 200u, 0u);
    sub_8006F854(identity);
    return sub_80028F3C(identity, 32);
}
