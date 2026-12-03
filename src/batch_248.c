#include "game_draft.h"
#include "batch.h"

/* original source: SCUS_942.40, complete MIPS and pseudocode */
void sub_8006C1A0(uint32 request)
{
    uint8 busy;
    uint32 callback;
    FUNCTION_MARKER(0x8006C1A0u, "SCUS_942.40");
    busy = (uint8)sub_8006C180();
    if (busy)
        sub_80016834(0x8006C1A0u, 1, request, busy);
    else if (request)
    {
        callback = r_u32(request);
        sf_sound_request_callback_native(callback, request);
    }
}

/* original source: SCUS_942.40, complete MIPS and pseudocode */
uint32 sub_8006C280(uint32 request)
{
    uint32 script, predicate;
    uint8 ready = 0u;
    FUNCTION_MARKER(0x8006C280u, "SCUS_942.40");
    script = r_u32(request + 4u);
    predicate = r_u32(script);
    if (predicate)
    {
        ready = sf_sound_script_predicate_native(predicate, request);
        if (!ready)
            return 0u;
    }
    return sub_80016834(0x8006C204u, 1, request, ready);
}
