#include "batch.h"

uint32 sub_80028B98(sint32 identity, sint32 animation, sint32 target)
{
    FUNCTION_MARKER(0x80028B98u, "SCUS_942.40");
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * (uint32)identity + 52u);
    uint32 model = r_u32(actor + 8u);
    uint32 flags;
    sub_800CB664(model, animation, 0u);
    model = r_u32(actor + 8u);
    sub_800CD230(model, animation, target);
    model = r_u32(actor + 8u);
    flags = r_u8(model + 8u) & 0x10u;
    if (flags)
    {
        sub_800D0DA8(model);
        model = r_u32(actor + 8u);
        sub_800C777C(r_u32(model + 12u));
        model = r_u32(actor + 8u);
        flags = r_u8(model + 8u) | 4u;
        w_u8(model + 8u, flags);
        model = r_u32(actor + 8u);
        flags = r_u8(model + 8u) & 0xEFu;
        w_u8(model + 8u, flags);
    }
    return flags;
}
