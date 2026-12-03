#include "game_draft.h"
#include "batch.h"

void sf_title_frame_dispatch_native(uint32 callback)
{
    switch (callback)
    {
        case 0x80149328u:
            sub_80149328();
            return;
        case 0x8014952Cu:
            sub_8014952C();
            return;
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unknown TITLE frame callback %08X\n", (unsigned)callback));
            abort();
    }
}

void sf_title_init_dispatch_native(uint32 callback)
{
    switch (callback)
    {
        case 0x80148F78u:
            sub_80148F78();
            return;
        case 0x80149154u:
            sub_80149154();
            return;
        case 0x80149300u:
            sub_80149300();
            return;
        case 0x80149048u:
        case 0x801491B8u:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Removed memory-card UI initializer %08X\n", (unsigned)callback));
            abort();
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unknown TITLE initializer %08X\n", (unsigned)callback));
            abort();
    }
}

uint32 sf_title_selection_dispatch_native(uint32 callback, uint32 selection)
{
    switch (callback)
    {
        case 0x80148CD4u:
            return sub_80148CD4((sint32)selection);
        case 0x80148D88u:
        case 0x80148E70u:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Removed memory-card UI selection %08X\n", (unsigned)callback));
            abort();
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unknown TITLE selection callback %08X\n", (unsigned)callback));
            abort();
    }
}

uint32 sf_title_confirm_dispatch_native(uint32 callback)
{
    switch (callback)
    {
        case 0x80148770u:
            return sub_80148770();
        case 0x80148A54u:
            return sub_80148A54();
        case 0x80148B1Cu:
            return sub_80148B1C();
        case 0x80148CB4u:
            return sub_80148CB4();
        case 0x801489D8u:
        case 0x80148C00u:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Removed memory-card UI action %08X\n", (unsigned)callback));
            abort();
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unknown TITLE action callback %08X\n", (unsigned)callback));
            abort();
    }
}
