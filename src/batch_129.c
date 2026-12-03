#include "batch.h"

sint32 sub_8006EB60(uint32 actor, uint32 request)
{
    uint32 selected = request;
    sint32 result = 1;
    uint32 state;
    FUNCTION_MARKER(0x8006EB60u, "SCUS_942.40");
    if (request != 0u)
    {
        uint32 previous;
        sint32 previous_index = -1;
        uint32 index;
        state = r_u32(r_u32(actor + 12u) + 416u);
        previous = r_u32(state + 8u);
        w_u32(request + 80u, 0u);
        if (previous != 0u)
            previous_index = r_s32(previous + 60u);
        if (r_u8(request + 4u) != 0u && previous_index >= 0)
            w_u32(request + 60u, (uint32)previous_index);
        else
            w_u32(request + 60u, r_u32(request));
        if (r_u32(request + 60u) >= 15u)
        {
            selected = 0u;
            result = 0;
        }
        else
        {
            index = r_u32(request + 60u);
            w_u32(request + 32u, 0u);
            w_u32(request + 36u, 0u);
            if (index == (uint32)previous_index)
            {
                uint32 words[4];
                uint32 component;
                w_u8(request + 40u, r_u8(previous + 40u));
                for (component = 0u; component < 4u; ++component)
                    words[component] = r_u32(previous + 44u + 4u * component);
                for (component = 0u; component < 4u; ++component)
                    w_u32(request + 44u + 4u * component, words[component]);
                for (component = 0u; component < 4u; ++component)
                    words[component] = r_u32(previous + 64u + 4u * component);
                for (component = 0u; component < 4u; ++component)
                    w_u32(request + 64u + 4u * component, words[component]);
            }
            else
                w_u8(request + 40u, 0u);
        }
    }
    state = r_u32(r_u32(actor + 12u) + 416u);
    w_u32(state + 8u, selected);
    return result;
}

sint32 sub_8006EC64(uint32 actor, uint32 request)
{
    uint32 pose;
    uint32 state;
    uint32 mode;
    FUNCTION_MARKER(0x8006EC64u, "SCUS_942.40");
    if (actor == 0u)
        return 0;
    pose = r_u32(actor + 12u);
    if (pose == 0u)
        return 0;
    if (r_u32(pose + 416u) == 0u)
        return 0;
    if ((uint8)sub_8006EB60(actor, request) == 0u)
        return 0;
    state = r_u32(r_u32(actor + 12u) + 416u);
    mode = r_u32(state);
    if (request == 0u)
    {
        if (mode == 1u)
            w_u32(state, r_u32(state + 4u));
    }
    else
    {
        if (mode != 1u)
            w_u32(state + 4u, mode);
        state = r_u32(r_u32(actor + 12u) + 416u);
        w_u32(state, 1u);
    }
    return 1;
}
