#include "batch.h"

uint32 sub_80058B28(sint32 identity)
{
    uint32 entity, index, state, result;
    sint16 effect;
    FUNCTION_MARKER(0x80058B28u, "SCUS_942.40");
    entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    for (index = 0u; index < 4u; ++index)
    {
        effect = (sint16)(r_u16(entity + 2u) | (index << 12));
        sub_8005042C(effect);
    }
    state = r_u32(entity + 28u);
    result = 0u;
    if (state)
    {
        result = r_u32(state + 32u) & 0xFFFFFFFBu;
        w_u32(state + 32u, result);
    }
    return result;
}
