#include "batch.h"

sint32 sub_8005AB10(sint32 identity, sint32 enabled)
{
    uint32 entity, state, flags;
    FUNCTION_MARKER(0x8005AB10u, "SCUS_942.40");
    entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    state = r_u32(entity + 28u);
    flags = r_u32(state + 32u);
    flags = enabled ? flags | 0x80000u : flags & 0xFFF7FFFFu;
    w_u32(state + 32u, flags);
    w_u8(state + 75u, 0);
    if (enabled)
        sub_8005B484((sint32)entity);
    else
    {
        w_u8(state + 65u, 0);
        sub_8005B4BC((sint32)entity);
    }
    return sub_80059FCC((sint32)entity, 2, 1, 0);
}
