#include "batch.h"

/* original SCUS_942.40 interpolation and projection functions, complete MIPS and pseudocode reviewed */
sint32 sub_800E130C(sint32 current, sint32 target, sint32 rate, uint32 mode, uint32 step, uint32 remaining)
{
    FUNCTION_MARKER(0x800E130Cu, "SCUS_942.40");
    uint32 difference = (uint32)target - (uint32)current;
    uint32 applied;
    if ((mode & 0xFFu) == 1)
        applied = sub_800C6D4C((sint32)difference, rate);
    else
    {
        uint32 limit = rate;
        if (rate < 0)
            limit = 0u - limit;
        if ((sint32)difference >= 0)
            applied = (sint32)difference < (sint32)limit ? difference : limit;
        else
        {
            uint32 magnitude = 0u - difference;
            applied = (sint32)magnitude < (sint32)limit ? difference : 0u - limit;
        }
    }
    w_u32(step, applied);
    uint32 stored_step = r_u32(step);
    w_u32(remaining, difference - stored_step);
    return 0;
}

sint32 sub_800E13B8(uint32 current, uint32 target, uint32 rate, uint32 mode, uint32 step, uint32 remaining)
{
    FUNCTION_MARKER(0x800E13B8u, "SCUS_942.40");
    mode &= 0xFFu;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 offset = axis * 4u;
        sint32 from = r_s32(current + offset);
        sint32 to = r_s32(target + offset);
        sint32 speed = r_s32(rate + offset);
        sub_800E130C(from, to, speed, mode, step + offset, remaining + offset);
    }
    return 0;
}

sint32 sub_800E154C(uint32 vector, uint32 axis, uint32 parallel, uint32 perpendicular)
{
    FUNCTION_MARKER(0x800E154Cu, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 component = 0; component < 3; ++component)
    {
        sint32 left = r_s32(vector + component * 4u);
        sint32 right = r_s32(axis + component * 4u);
        dot += sub_800C6D4C(left, right);
    }
    for (uint32 component = 0; component < 3; ++component)
    {
        sint32 direction = r_s32(axis + component * 4u);
        uint32 projected = sub_800C6D4C(direction, (sint32)dot);
        w_u32(parallel + component * 4u, projected);
    }
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = r_u32(vector + component * 4u);
        uint32 projected = r_u32(parallel + component * 4u);
        w_u32(perpendicular + component * 4u, value - projected);
    }
    return 0;
}

sint32 sub_800E1708(uint32 vector, uint32 axis, uint32 parallel)
{
    FUNCTION_MARKER(0x800E1708u, "SCUS_942.40");
    uint32 dot = 0;
    for (uint32 component = 0; component < 3; ++component)
    {
        sint32 left = r_s32(vector + component * 4u);
        sint32 right = r_s32(axis + component * 4u);
        dot += sub_800C6D4C(left, right);
    }
    for (uint32 component = 0; component < 3; ++component)
    {
        sint32 direction = r_s32(axis + component * 4u);
        uint32 projected = sub_800C6D4C(direction, (sint32)dot);
        w_u32(parallel + component * 4u, projected);
    }
    return 0;
}
