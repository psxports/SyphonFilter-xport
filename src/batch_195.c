#include "batch.h"

sint32 sub_800DCC6C(uint32 object, uint32 reference, uint32 input)
{
    FUNCTION_MARKER(0x800DCC6C, "SCUS_942.40");
    uint32 local = r_u32(object + 32);
    uint32 parent = local ? r_u32(local + 32) : 0;
    uint32 direction[3];
    sint32 result = sf_transform_direction_guest_native(input, reference, parent, direction);
    direction[1] = 0 - direction[1];
    if (local)
    {
        local = r_u32(object + 32);
        w_u16(local, (uint16)direction[0]);
        local = r_u32(object + 32);
        w_u16(local + 6, (uint16)direction[1]);
        local = r_u32(object + 32);
        w_u16(local + 12, (uint16)direction[2]);
        local = r_u32(object + 32);
        w_u8(local + 44, 1);
    }
    else
    {
        w_u16(object, (uint16)direction[0]);
        w_u16(object + 6, (uint16)direction[1]);
        w_u16(object + 12, (uint16)direction[2]);
    }
    return result;
}

sint32 sub_800DCD38(uint32 object, uint32 reference, uint32 input)
{
    FUNCTION_MARKER(0x800DCD38, "SCUS_942.40");
    uint32 local = r_u32(object + 32);
    uint32 parent = local ? r_u32(local + 32) : 0;
    uint32 direction[3];
    sint32 result = sf_transform_direction_guest_native(input, reference, parent, direction);
    direction[0] = 0 - direction[0];
    direction[2] = 0 - direction[2];
    if (local)
    {
        local = r_u32(object + 32);
        w_u16(local + 2, (uint16)direction[0]);
        local = r_u32(object + 32);
        w_u16(local + 8, (uint16)direction[1]);
        local = r_u32(object + 32);
        w_u16(local + 14, (uint16)direction[2]);
        local = r_u32(object + 32);
        w_u8(local + 44, 1);
    }
    else
    {
        w_u16(object + 2, (uint16)direction[0]);
        w_u16(object + 8, (uint16)direction[1]);
        w_u16(object + 14, (uint16)direction[2]);
    }
    return result;
}

sint32 sub_800DCE10(uint32 object, uint32 reference, uint32 input)
{
    FUNCTION_MARKER(0x800DCE10, "SCUS_942.40");
    uint32 local = r_u32(object + 32);
    uint32 parent = local ? r_u32(local + 32) : 0;
    uint32 direction[3];
    sint32 result = sf_transform_direction_guest_native(input, reference, parent, direction);
    direction[1] = 0 - direction[1];
    if (local)
    {
        local = r_u32(object + 32);
        w_u16(local + 4, (uint16)direction[0]);
        local = r_u32(object + 32);
        w_u16(local + 10, (uint16)direction[1]);
        local = r_u32(object + 32);
        w_u16(local + 16, (uint16)direction[2]);
        local = r_u32(object + 32);
        w_u8(local + 44, 1);
    }
    else
    {
        w_u16(object + 4, (uint16)direction[0]);
        w_u16(object + 10, (uint16)direction[1]);
        w_u16(object + 16, (uint16)direction[2]);
    }
    return result;
}
