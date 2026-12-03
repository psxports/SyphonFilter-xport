#include "batch.h"

sint32 sub_8006F818(uint32 actor, uint32 request)
{
    FUNCTION_MARKER(0x8006F818u, "SCUS_942.40");
    sub_8006EC64(actor, request);
    w_u32(request + 32u, 0x8006F288u);
    w_u32(request + 36u, request);
    return 1;
}

sint32 sub_8006F854(sint16 identity)
{
    uint32 actors;
    uint32 actor;
    FUNCTION_MARKER(0x8006F854u, "SCUS_942.40");
    actors = r_u32(0x80115CCCu);
    actor = r_u32(actors + 76u * (uint32)(sint32)identity + 52u);
    return sub_8006EC64(actor, 0u);
}
