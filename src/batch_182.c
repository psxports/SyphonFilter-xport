#include "game_draft.h"
#include "batch.h"

sint32 sub_800D777C(void)
{
    FUNCTION_MARKER(0x800D777C, "SCUS_942.40");
    return (sint16)sub_800E4C68();
}

sint32 sub_800D7A6C(sint32 mode)
{
    FUNCTION_MARKER(0x800D7A6C, "SCUS_942.40");
    if (mode >= 4 || mode == 2)
        return 1;
    ResetGraph(mode);
    return 0;
}
