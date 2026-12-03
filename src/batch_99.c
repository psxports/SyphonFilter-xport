#include "batch.h"

uint32 sub_800484A8(uint32 entity, uint32 position)
{
    uint32 state;
    FUNCTION_MARKER(0x800484A8, "SCUS_942.40");
    if (!entity)
        return 0;
    state = r_u32(entity + 12);
    if (!state)
        return 0;
    sub_800482B8(state, position);
    return 1;
}

uint32 sub_800484E8(uint32 entity, uint32 position)
{
    uint32 state;
    FUNCTION_MARKER(0x800484E8, "SCUS_942.40");
    if (!entity)
        return 0;
    state = r_u32(entity + 12);
    if (!state)
        return 0;
    sub_800482B8(state + 128, position);
    return 1;
}

uint32 sub_80048528(uint32 entity)
{
    uint32 state;
    FUNCTION_MARKER(0x80048528, "SCUS_942.40");
    if (!entity)
        return 0;
    state = r_u32(entity + 12);
    if (!state)
        return 0;
    sub_80048420(state);
    return 1;
}

uint32 sub_80048568(uint32 entity)
{
    uint32 state;
    FUNCTION_MARKER(0x80048568, "SCUS_942.40");
    if (!entity)
        return 0;
    state = r_u32(entity + 12);
    if (!state)
        return 0;
    sub_80048420(state + 128);
    return 1;
}

uint32 sub_800485A8(uint32 entity, uint32 target)
{
    uint32 state;
    FUNCTION_MARKER(0x800485A8, "SCUS_942.40");
    if (!entity)
        return 0;
    state = r_u32(entity + 12);
    if (!state)
        return 0;
    sub_80048354(state, target);
    return 1;
}

uint32 sub_800485E8(uint32 entity, uint32 target)
{
    uint32 state;
    FUNCTION_MARKER(0x800485E8, "SCUS_942.40");
    if (!entity)
        return 0;
    state = r_u32(entity + 12);
    if (!state)
        return 0;
    sub_80048354(state + 128, target);
    return 1;
}
