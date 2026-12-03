#include "batch.h"

uint32 sub_8002A890(sint16 object_index, sint32 event, sint32 mode)
{
    FUNCTION_MARKER(0x8002A890u, "SCUS_942.40");
    sint16 current = object_index;
    for (;;)
    {
        uint32 objects = r_u32(0x80115CCCu);
        uint32 raw = r_u32(objects + 76u * (uint32)(sint32)current + 48u);
        sint16 linked = (sint16)raw;
        uint32 actor;
        uint32 stop;
        if (linked == -1)
            return 0u;
        actor = r_u32(objects + 76u * (uint32)(sint32)linked + 52u);
        stop = actor && r_u8(actor + 34u) == 4u;
        sub_80015364((uint32)event & 255u, (uint32)mode & 255u,
                     object_index, linked, 0, 0, 0, 0);
        if (stop)
            return 0u;
        current = linked;
    }
}
