#include "game_draft.h"

uint32 sub_8014FCA0(uint32 entity)
{
    sint16 identity;
    uint32 flags, parameter, object, node, result;
    FUNCTION_MARKER(0x8014FCA0, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 5);
    sub_8014C94C(identity, 0);
    sub_8015389C(entity, 1);
    flags = r_u8(entity);
    parameter = r_u32(entity + 24);
    w_u8(entity, flags & 0x3F);
    w_u16(parameter + 6, 0x7FFF);
    w_u16(parameter + 8, 0x7FFF);
    object = r_u32(entity + 8);
    w_u32(object + 24, 0);
    object = r_u32(entity + 8);
    w_u8(object + 9, 23);
    object = r_u32(entity + 8);
    w_u8(object + 10, r_u8(object + 10) | 0x20);
    node = r_u32(r_u32(entity + 8) + 16);
    w_u32(node + 40, r_u32(node + 40) | 0x8000);
    object = r_u32(entity + 8);
    w_u8(object + 11, r_u8(object + 11) | 8);
    result = r_u8(entity + 1) & 0x80;
    w_u8(entity + 1, result);
    return result;
}

uint32 sub_801502F0(uint32 entity)
{
    sint16 identity;
    uint32 object, state, path;
    FUNCTION_MARKER(0x801502F0, "FULL.INIT.OVL");
    identity = r_s16(entity + 2);
    w_u8(entity + 34, 0);
    sub_8014C94C(identity, 0);
    object = r_u32(entity + 8);
    w_u8(object + 9, 64);
    sub_80048884(entity, 0, 0, 0, 0);
    sub_800223E0(entity, 0x2000, 1);
    state = r_u32(entity + 12);
    path = r_u32(state + 4);
    return sub_8006E0D8(entity, path, 0x666, 0x1000, 0x800, 0);
}
