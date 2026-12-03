#include "batch.h"

sint32 sub_80026608(sint16 identity)
{
    FUNCTION_MARKER(0x80026608u, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * (uint32)(sint32)identity + 52u);
    uint32 current = r_u32(0x80116AB0u);
    uint32 timestamp = r_u32(0x80116A88u);
    uint32 target = 0u;
    uint32 point = 0u;
    sint32 jitter = 0;
    sint32 reach = 1351;
    if ((uint32)(sint32)identity == current)
    {
        uint32 state;
        sint16 selected;
        sint32 scaled;
        if (!r_u8(r_u32(0x801169D8u)))
            return 0;
        state = r_u32(actor + 20u);
        selected = r_s16(state);
        if (selected >= 0)
        {
            sint32 count = r_s16(state + 88u);
            if (count > 100)
                count = 100;
            target = r_u32(objects + 76u * (uint32)(sint32)selected + 52u);
            jitter = ((100 - count) / 10) * 32;
        }
        else
        {
            uint32 elapsed = timestamp - r_u32(0x80127DA0u);
            if (elapsed < 20u)
                elapsed = 20u;
            if (elapsed > 80u)
                elapsed = 80u;
            jitter = (sint32)(elapsed << 5);
        }
        if (r_u32(0x80115E80u))
        {
            sint32 candidate;
            point = sub_8002FC5C(&candidate);
        }
        scaled = (sint32)((timestamp - r_u32(0x80127DA0u)) << 12);
        reach = scaled / 120;
        if (reach < 655)
            reach = 655;
        if (reach > 3276)
            reach = 3276;
    }
    else
        point = 0x80127DA8u;
    return sub_80027584(actor, target, reach, jitter, point);
}
