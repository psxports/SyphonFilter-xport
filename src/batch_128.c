#include "batch.h"

sint32 sub_8006E4A4(sint32 actor, uint32 output)
{
    uint32 state;
    uint32 head;
    FUNCTION_MARKER(0x8006E4A4u, "SCUS_942.40");
    if ((uint8)sf_actor_animation_state_native(actor, &state) == 0u)
        return 0;
    if (state == 0u)
        return 0;
    head = r_u32(state + 56u);
    w_u32(output, head);
    return 1;
}

sint32 sub_8006E5A8(uint32 node, uint32 head_address)
{
    uint32 current;
    FUNCTION_MARKER(0x8006E5A8u, "SCUS_942.40");
    current = r_u32(head_address);
    if (current == node)
        w_u32(head_address, r_u32(node + 372u));
    else
    {
        while (current != 0u)
        {
            uint32 next = r_u32(current + 372u);
            if (next == node)
                break;
            current = next;
        }
        if (current == 0u)
            return 0;
        w_u32(current + 372u, r_u32(node + 372u));
    }
    w_u32(node + 372u, 0u);
    return 1;
}

sint32 sub_8006E60C(uint32 node, sint32 ordinal, uint32 head_address)
{
    FUNCTION_MARKER(0x8006E60Cu, "SCUS_942.40");
    sub_8006E5A8(node, head_address);
    sub_8006E54C((sint32)node, ordinal, head_address);
    return 1;
}
