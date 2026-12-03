#include "batch.h"

void sub_800E3DA4(void)
{
    FUNCTION_MARKER(0x800E3DA4, "SCUS_942.40");
    uint32 address = 0x80116628;
    uint32 stack_top, heap_bytes;
    do
    {
        w_u32(address, 0);
        address += 4;
    }
    while (address < 0x8013D630);
    stack_top = sf_polygon_checked_add(r_u32(0x8010E234), -8, 0x800E3DD4);
    heap_bytes = stack_top - r_u32(0x8010E230) - 0x0013D630;
    w_u32(0x8010E214, heap_bytes);
    w_u32(0x8010E210, 0x8013D630);
    InitHeap(sf_polygon_checked_add(0x8013D630, 4, 0x800E3E30), heap_bytes);
    sub_8001457C();
    xport_mips_break(1);
}
