#include "batch.h"

static uint32 sf_texture_slot_allocate(sint32 line)
{
    uint16 count = r_u16(0x801165E4);
    uint32 offset = (uint32)((sint32)(sint16)count * 12);
    uint32 slot = 0x80122830 + offset;
    uint16 next = (uint16)(count + 1);
    w_u16(0x801165E4, next);
    if ((sint16)next >= 50)
        sub_800DDC34(1, 0, 0x800139BC, line);
    return slot;
}

sint32 sub_800DDD88(uint32 object, uint32 coordinates)
{
    FUNCTION_MARKER(0x800DDD88, "SCUS_942.40");
    if (!object)
        return 19;
    if (r_u16(coordinates) >= 1024)
        return 14;
    if (r_u16(coordinates + 2) >= 512)
        return 14;
    w_u8(object + 8, 1);
    uint32 node = r_u32(0x801165E0);
    if (node)
    {
        for (;;)
        {
            sint16 x = r_s16(node);
            sint16 requested_x = r_s16(coordinates);
            if (x == requested_x)
            {
                sint16 y = r_s16(node + 2);
                sint16 requested_y = r_s16(coordinates + 2);
                if (y == requested_y)
                {
                    w_u32(object + 4, node);
                    return 0;
                }
            }
            uint32 next = r_u32(node + 8);
            if (next)
            {
                node = next;
                continue;
            }
            uint32 slot = sf_texture_slot_allocate(158);
            w_u16(slot, r_u16(coordinates));
            uint16 y = r_u16(coordinates + 2);
            w_u8(slot + 4, 0);
            w_u32(slot + 8, 0);
            w_u16(slot + 2, y);
            w_u32(object + 4, slot);
            w_u32(node + 8, slot);
            return 0;
        }
    }
    uint32 slot = sf_texture_slot_allocate(182);
    w_u16(slot, r_u16(coordinates));
    uint16 y = r_u16(coordinates + 2);
    w_u8(slot + 4, 0);
    w_u32(slot + 8, 0);
    w_u32(0x801165E0, slot);
    w_u16(slot + 2, y);
    w_u32(object + 4, slot);
    return 0;
}
