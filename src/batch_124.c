#include "batch.h"

void sub_8006C204(uint32 request)
{
    uint32 script;
    uint32 index;
    uint32 table;
    uint32 count;
    FUNCTION_MARKER(0x8006C204u, "SCUS_942.40");
    script = r_u32(request + 4u);
    index = r_u32(script + 12u);
    table = r_u32(script + 4u);
    sub_8006C620(r_u32(table + 4u * index), 0, 1);
    index = r_u32(script + 12u);
    count = r_u32(script + 8u);
    ++index;
    w_u32(script + 12u, index);
    if ((sint32)index < (sint32)count)
        sub_80016834(0x8006C1A0u, 20, request, 1u);
}

uint32 sub_8006C2E4(uint32 request)
{
    uint32 script;
    FUNCTION_MARKER(0x8006C2E4u, "SCUS_942.40");
    sub_8006C7CC();
    script = r_u32(request + 4u);
    w_u32(request, 0x8006C280u);
    w_u32(script + 12u, 0u);
    return sub_8006C280(request);
}
