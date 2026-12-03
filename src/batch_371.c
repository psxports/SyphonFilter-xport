#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

uint32 sub_80102434(uint32 pattern, uint32 record)
{
    uint32 length = 0;
    const char *name;
    void *entry;
    FUNCTION_MARKER(0x80102434u, "SCUS_942.40");
    while (r_u8(pattern + length))
    {
        if (length == 0xFFFFFFFEu)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "BIOS directory pattern has no bounded terminator\n"));
            abort();
        }
        ++length;
    }
    name = psx_addr(pattern, (size_t)length + 1u);
    if (!name)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Unmapped BIOS directory pattern %08X\n", pattern));
        abort();
    }
    entry = firstfile(name, NULL);
    if (entry)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Unbound BIOS directory output adapter %08X\n", record));
        abort();
    }
    return 0;
}

uint32 sub_80102194(uint32 pattern, uint32 record)
{
    FUNCTION_MARKER(0x80102194u, "SCUS_942.40");
    return sub_80102434(pattern, record);
}
