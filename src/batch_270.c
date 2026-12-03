#include "batch.h"

/* main original and audit: event-copy-append-audit.json */
uint32 sub_80014F9C(uint32 source)
{
    FUNCTION_MARKER(0x80014F9C, "SCUS_942.40");
    uint32 count = r_u32(0x80116C68);
    uint32 destination = 0x80116C6C + 28 * count;
    sub_800C6E48(destination, source, 7);
    count = r_u32(0x80116C68) + 1;
    w_u32(0x80116C68, count);
    return count;
}
