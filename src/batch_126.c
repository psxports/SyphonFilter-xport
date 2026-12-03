#include "batch.h"

uint32 sub_8006CC94(uint32 text, uint32 actor)
{
    uint32 result;
    uint32 clock;
    uint32 deadline;
    FUNCTION_MARKER(0x8006CC94u, "SCUS_942.40");
    result = (uint8)sub_8006C180();
    if (result != 0u)
        return result;
    clock = r_u32(0x80116A88u);
    deadline = r_u32(text + 68u);
    if (deadline >= clock)
        return 0u;
    sub_8006CB74(text, (sint32)actor);
    clock = r_u32(0x80116A88u);
    result = clock + r_u32(text + 72u);
    w_u32(text + 68u, result);
    return result;
}

uint32 sub_8006CD78(sint16 identity, sint32 event)
{
    uint32 actor;
    uint32 model;
    uint32 result;
    uint32 previous;
    uint32 clock;
    uint32 delta;
    FUNCTION_MARKER(0x8006CD78u, "SCUS_942.40");
    if (event != 86)
        return 86u;
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)identity + 52u);
    model = r_u32(actor + 28u);
    if (model == 0u)
        return 0u;
    if (r_u8(model + 82u) != 11u)
        return 11u;
    result = r_u32(0x80115E80u);
    if (result == 0u)
        return result;
    previous = r_u32(0x80116048u);
    clock = r_u32(0x80116A88u);
    delta = previous - clock;
    if ((sint32)delta < 0)
        delta = 0u - delta;
    if ((sint32)delta < 61)
        return 1u;
    sub_8006CB74(0x8010CFD4u, (sint32)actor);
    result = r_u32(0x80116A88u);
    w_u32(0x80116048u, result);
    return result;
}
