#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147A94(void)
{
    FUNCTION_MARKER(0x80147A94, "FULL.CAVE.OVL");
    return sub_8006BE10(0, 12);
}

static uint32 sub_80147B3C(uint32 previous_result)
{
    FUNCTION_MARKER(0x80147B3C, "FULL.CAVE.OVL");
    return previous_result;
}

const SF_CAVE_BATCH_21 sf_cave_batch_21 = {sub_80147A94, sub_80147B3C};
