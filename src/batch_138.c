#include "batch.h"

uint32 sub_80084BD8(uint8 window)
{
    FUNCTION_MARKER(0x80084BD8, "SCUS_942.40");
    if (window >= 7)
        return 0;
    return (uint8)sub_80084B58(0x80120EF8 + 20 * window);
}

uint32 sub_80084E18(uint8 enabled)
{
    FUNCTION_MARKER(0x80084E18, "SCUS_942.40");
    uint32 group = 0x80120EF8;
    uint32 index;

    for (index = 0; index < 8; ++index)
    {
        uint32 node;
        if (index < 7)
        {
            uint32 flags = r_u32(group);
            if (!(flags & 1))
            {
                group += 20;
                continue;
            }
            node = r_u32(group + 16);
            if (enabled)
                w_u32(group, flags | 2);
            else
                w_u32(group, flags & 0xFFFFFFFD);
        }
        else
            node = r_u32(0x801160D8);
        while (node)
        {
            uint32 request = r_u32(node);
            uint32 count = r_u16(request + 12);
            uint32 base = r_u32(request);
            uint32 limit = base + 44 * count;
            uint32 cursor = limit - 44;
            uint32 flags = r_u8(request + 20);
            base = r_u32(request);
            if (enabled)
                w_u8(request + 20, flags & 0xEF);
            else
                w_u8(request + 20, flags | 0x10);
            if (base < limit)
            {
                uint32 more;
                do
                {
                    uint32 packet = cursor;
                    uint32 ordering = r_u32(0x80116964);
                    if (enabled)
                    {
                        sub_800C7B20(ordering, packet);
                        base = r_u32(request);
                        more = base < packet;
                        cursor -= 44;
                    }
                    else
                    {
                        cursor -= 44;
                        sub_800C7B68(ordering, packet);
                        w_u32(packet + 40, 0x80000000);
                        base = r_u32(request);
                        more = base < packet;
                    }
                } while (more);
            }
            node = r_u32(node + 8);
        }
        group += 20;
    }
    if (enabled)
        return sub_800834D8();
    group = 0x80120F84;
    for (index = 0; index < 10; ++index)
    {
        w_u32(group + 20, 0x04000400);
        w_u32(group + 16, 0x04000400);
        group += 24;
    }
    return 0;
}
