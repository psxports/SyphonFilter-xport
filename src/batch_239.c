#include "batch.h"

uint32 sub_80028B20(sint32 identity, uint32 kind_output, uint32 data_output)
{
    FUNCTION_MARKER(0x80028B20u, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * (uint32)identity + 52u);
    uint32 model = r_u32(actor + 8u);
    uint32 record = (uint32)sub_800CB720(model, 0);
    sint32 kind = r_s16(record + 4u);
    uint32 result;
    w_u32(kind_output, (uint32)kind);
    result = r_u32(record + 20u);
    w_u32(data_output, result);
    return result;
}
