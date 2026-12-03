#include "game_draft.h"
#include "batch.h"

void sub_800DE784(uint32 head)
{
    FUNCTION_MARKER(0x800DE784, "SCUS_942.40");
    uint32 node = r_u32(head);
    while (node)
    {
        uint32 next = r_u32(node + 8);
        sub_800DE6E0(head, node);
        node = next;
    }
    w_u32(head, 0);
}

void sub_800CDAF0(uint32 view)
{
    FUNCTION_MARKER(0x800CDAF0, "SCUS_942.40");
    sub_800DE784(view + 140);
    sub_800DE784(view + 144);
    sub_800DE784(view + 148);
    sub_800DE784(view + 152);
}
