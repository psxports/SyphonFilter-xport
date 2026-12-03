#include "game_draft.h"

uint32 sub_8004C06C(uint32 object, uint32 previous_result)
{
    FUNCTION_MARKER(0x8004C06Cu, "SCUS_942.40");
    sint32 index = r_s16(object + 30u);
    uint32 result = previous_result;
    while (index >= 0)
    {
        uint32 node = 0x80137740u + 104u * (uint32)index;
        sint32 next = r_s16(node + 38u);
        result = (uint32)sub_8004BEDC((sint32)object, (sint32)node, index, index);
        index = next;
    }
    return result;
}
