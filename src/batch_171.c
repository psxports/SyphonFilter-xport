#include "game_draft.h"
#include "batch.h"

uint32 sub_800C4910(void)
{
    FUNCTION_MARKER(0x800C4910, "SCUS_942.40");
    for (uint32 index = 0; index < 8; ++index)
    {
        uint32 task = 0x80135E20 + index * 28;
        if (r_s16(task + 2) == -1)
            return task;
    }
    return 0;
}
