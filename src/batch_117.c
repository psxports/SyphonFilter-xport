#include "game_draft.h"
#include "batch.h"

sint32 sub_80061328(sint32 identity)
{
    uint32 table, actor, health, state, auxiliary, value, flags, graph;
    sint32 result;
    FUNCTION_MARKER(0x80061328u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)identity + 52u);
    health = r_u32(actor + 24u);
    result = r_s16(health + 8u);
    if (result <= 0)
        return result;
    state = r_u32(actor + 28u);
    sf_path_record_native_guest(identity, &auxiliary, 0x80116798u);
    value = r_u8(state + 71u);
    w_u8(state + 74u, 0u);
    w_u8(state + 69u, 0u);
    w_u8(state + 71u, value & 1u);
    flags = r_u32(state + 32u);
    graph = r_u32(0x80116798u);
    w_u32(state + 32u, flags | 0x200000u);
    result = sub_80059574((sint32)actor, (sint32)graph);
    value = r_u8(state + 67u);
    if (result == (sint32)value)
    {
        result = (sint32)(r_u32(state + 32u) & 0x10u);
        if (result == 0)
            return result;
    }
    sub_80045F84((sint32)actor, 1u);
    result = sub_80028F3C(r_s16(actor + 2u), 37);
    w_u8(state + 65u, 0u);
    return result;
}
