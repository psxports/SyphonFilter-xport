#include "batch.h"

void sub_80091230(uint32 actor)
{
    uint32 flags, player;
    sint16 identity;
    FUNCTION_MARKER(0x80091230, "SCUS_942.40");
    if (!actor)
        return;
    flags = r_u8(actor);
    if (!(flags & 64))
        return;
    identity = r_s16(actor + 2);
    w_u8(actor, flags & 0xDF);
    sub_8008C358(identity, 4);
    identity = r_s16(actor + 2);
    player = r_u32(0x80116AB0);
    sub_80015364(20, 3, identity, player, 0, 0, 0, 0);
}
