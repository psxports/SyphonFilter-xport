#include "batch.h"

sint32 sub_8005042C(sint16 identity)
{
    uint32 effect, node;
    sint32 index, next;
    FUNCTION_MARKER(0x8005042Cu, "SCUS_942.40");
    effect = sub_8004FCB4((sint16)((uint16)identity | 0x4000u));
    if (!effect) return 0;
    index = r_s16(effect + 30u);
    while (index >= 0)
    {
        node = 0x80137740u + 104u * (uint32)index;
        next = r_s16(node + 38u);
        sub_8004BEDC((sint32)effect, (sint32)node, 0, index);
        index = next;
    }
    w_u16(effect + 32u, 0xFFFFu);
    return -1;
}
