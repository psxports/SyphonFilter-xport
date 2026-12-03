#include "batch.h"

uint32 sub_8008F8B0(uint32 actor, sint32 type)
{
    uint32 model, position[3];
    FUNCTION_MARKER(0x8008F8B0, "SCUS_942.40");
    model = r_u32(r_u32(actor + 8) + 12);
    position[0] = r_u32(model + 20);
    model = r_u32(r_u32(actor + 8) + 12);
    position[1] = r_u32(model + 24);
    model = r_u32(r_u32(actor + 8) + 12);
    position[2] = r_u32(model + 28);
    sub_8006BC98(0, 21, actor, 0);
    sub_8006BC98(0, 17, actor, 0);
    w_u8(actor, r_u8(actor) | 8);
    return sub_8008F964(actor, type);
}
