#include "game_draft.h"
#include "batch.h"

sint32 sub_80066EFC(sint32 identity)
{
    sint32 result;
    FUNCTION_MARKER(0x80066EFC, "SCUS_942.40");
    result = sub_8002A528((sint16)identity, 119);
    if (identity == result)
        return -1;
    return result;
}
