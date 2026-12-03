#include "batch.h"

uint32 sub_8006A2B8(sint16 mode, sint32 object_index)
{
    uint32 table, actor, flags, health, callback;
    FUNCTION_MARKER(0x8006A2B8u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)object_index + 52u);
    flags = r_u8(actor + 35u);
    w_u8(actor + 35u, flags | 2u);
    health = r_u32(actor + 24u);
    callback = r_u32(0x80116010u);
    w_u16(health + 8u, 0xFFFFu);
    if (!callback)
        return 0xFFFFFFFFu;
    return sf_actor_damage_callback_native(callback, (sint16)object_index, mode);
}
