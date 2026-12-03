#include "batch.h"

/* original source: FULL.LEVSPEC.OVL, complete MIPS and pseudocode */
uint32 sub_80146E08(uint32 blocked)
{
    uint32 controller, flags;
    FUNCTION_MARKER(0x80146E08u, "FULL.LEVSPEC.OVL");
    if (!blocked)
    {
        controller = r_u32(0x8011699Cu);
        if (controller)
        {
            flags = r_u32(controller + 16u);
            if ((flags & 1u) && (flags & 2u))
                return 1u;
        }
    }
    sub_80017BB0();
    return 0u;
}

/* original source: FULL.LEVSPEC.OVL, complete MIPS and pseudocode */
uint32 sub_80146E00(void)
{
    FUNCTION_MARKER(0x80146E00u, "FULL.LEVSPEC.OVL");
    return sub_80146E08(r_u8(0x80116B24u));
}

/* original source: FULL.WHOUSE.OVL, complete MIPS and pseudocode */
uint32 sub_801472DC(uint32 blocked)
{
    uint32 controller, flags;
    FUNCTION_MARKER(0x801472DCu, "FULL.WHOUSE.OVL");
    if (!blocked)
    {
        controller = r_u32(0x8011699Cu);
        if (controller)
        {
            flags = r_u32(controller + 16u);
            if ((flags & 4u) && (flags & 1u))
                return 1u;
        }
    }
    sub_80017BB0();
    return 0u;
}

/* original source: FULL.WHOUSE.OVL, complete MIPS and pseudocode */
uint32 sub_801472D4(void)
{
    FUNCTION_MARKER(0x801472D4u, "FULL.WHOUSE.OVL");
    return sub_801472DC(r_u8(0x80116B24u));
}
