#include "batch.h"

sint32 sub_800C06EC(uint32 resource, sint16 track, sint16 volume, sint16 pan,
    sint16 group, sint32 repeat, sint32 mode, uint32 state)
{
    FUNCTION_MARKER(0x800C06EC, "SCUS_942.40");
    if (!sub_800C04A4(resource, track, volume, pan, group, repeat, mode))
        return 0;
    w_u32(0x8011640C, state);
    w_u32(0x80116B40, -1);
    return 1;
}

sint32 sub_800C0760(uint32 identity, sint16 track, sint16 volume, sint16 pan,
    sint16 group, sint32 repeat, sint32 mode)
{
    FUNCTION_MARKER(0x800C0760, "SCUS_942.40");
    uint32 resource = sub_800C30AC(identity);
    if (!resource)
        return 0;
    return sub_800C04A4(resource, track, volume, pan, group, repeat, mode);
}

sint32 sub_800C0808(uint32 identity, sint16 track, sint16 volume, sint16 pan,
    sint16 group, sint32 repeat, sint32 mode, uint32 state)
{
    FUNCTION_MARKER(0x800C0808, "SCUS_942.40");
    if (!sub_800C0760(identity, track, volume, pan, group, repeat, mode))
        return 0;
    w_u32(0x8011640C, state);
    w_u32(0x80116B40, -1);
    return 1;
}

uint32 sub_800C30AC(uint32 identity)
{
    FUNCTION_MARKER(0x800C30AC, "SCUS_942.40");
    for (uint32 index = 0; index < 6; ++index)
    {
        uint32 resource = r_u32(0x8012FBF0 + index * 4);
        if (r_u32(resource) == identity)
            return resource;
    }
    return 0;
}
