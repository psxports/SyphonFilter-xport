#include "batch.h"

uint32 sub_80024C40(sint16 identity, uint32 kind)
{
    FUNCTION_MARKER(0x80024C40u, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 entity = r_u32(objects + 76u * (uint32)(sint32)identity + 52u);
    return sub_800246C0(entity, kind);
}

uint32 sub_80024CD8(sint16 identity, uint32 event, uint32 variant)
{
    FUNCTION_MARKER(0x80024CD8u, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 row = objects + 76u * (uint32)(sint32)identity;
    uint32 entity = r_u32(row + 52u);
    uint32 request;
    if (event - 25u >= 70u)
        return row;
    switch (event)
    {
        case 25u:
            request = 0x8010AF60u;
            break;
        case 26u:
            request = 0x8010B0A4u;
            break;
        case 27u:
        case 94u:
            request = 0x8010B110u;
            break;
        case 28u:
        case 31u:
            request = 0x8010B470u;
            break;
        case 29u:
        case 30u:
            if (r_u8(r_u32(entity + 16u) + 8u) != 8u)
                return 8u;
            sub_8006BC98(0, 36u, (sint32)entity, 0u);
            request = event == 29u ? 0x8010B2C0u : 0x8010B398u;
            break;
        default:
            return 0x80024E6Cu;
    }
    return (uint32)sub_8006F818(entity, request + 108u * variant);
}
