#include "game_draft.h"
#include "batch.h"

uint32 sub_800CB948(uint32 object, sint32 identity, uint32 flags, uint32 channel)
{
    FUNCTION_MARKER(0x800CB948, "SCUS_942.40");
    return sub_800CB7B0(object, identity, flags, channel, 30);
}

uint32 sub_800CB96C(uint32 object, sint32 identity, uint32 flags)
{
    FUNCTION_MARKER(0x800CB96C, "SCUS_942.40");
    return sub_800CB7B0(object, identity, flags, 0, 30);
}
