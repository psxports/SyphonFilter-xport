#include "batch.h"

uint32 sub_8005B4F4(uint32 actor)
{
    uint32 table, parent, entity, result, model, state, flags;
    sint32 identity, x, z, angle;
    FUNCTION_MARKER(0x8005B4F4u, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    parent = r_u32(table + 76u * (uint32)identity + 48u);
    entity = r_u32(table + 76u * parent + 52u);
    if (!entity)
        return 0;
    result = r_u8(entity + 1u) & 0x80u;
    if (result)
        return result;
    model = r_u32(actor + 12u);
    state = r_u32(actor + 28u);
    sub_800E0C00(state, model + 192u);
    state = r_u32(actor + 28u);
    x = r_s32(state);
    z = r_s32(state + 8u);
    angle = ratan2(x, z);
    w_u32(r_u32(actor + 12u) + 196u, (uint32)angle);
    w_u32(r_u32(actor + 12u) + 200u, 0);
    sub_80028F3C(r_s16(actor + 2u), 47);
    sub_80015364(20, 3, r_s16(actor + 2u), (sint32)parent, 0, 0, 0, 0);
    result = 13;
    if (r_s16(0x80130C88u) == 13)
    {
        state = r_u32(actor + 28u);
        flags = r_u32(state + 32u);
        result = 0xFFFFFFFEu;
        if (flags & 1u)
        {
            w_u32(state + 32u, flags & 0xFFFFFFFEu);
            state = r_u32(actor + 28u);
            result = 9;
            w_u8(state + 71u, 9);
        }
    }
    return result;
}

uint32 sub_8005B640(uint32 actor)
{
    uint32 table, parent, entity, result, model, state;
    sint32 identity, x, z, angle;
    FUNCTION_MARKER(0x8005B640u, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    parent = r_u32(table + 76u * (uint32)identity + 48u);
    entity = r_u32(table + 76u * parent + 52u);
    if (!entity)
        return 0;
    result = r_u8(entity) & 0x20u;
    if (result)
        return result;
    model = r_u32(actor + 12u);
    state = r_u32(actor + 28u);
    sub_800E0C00(state, model + 192u);
    state = r_u32(actor + 28u);
    x = r_s32(state);
    z = r_s32(state + 8u);
    angle = ratan2(x, z);
    w_u32(r_u32(actor + 12u) + 196u, (uint32)angle);
    w_u32(r_u32(actor + 12u) + 200u, 0);
    return sub_80028F3C(r_s16(actor + 2u), 48);
}

uint32 sub_8005B718(uint32 actor)
{
    uint32 table, parent, entity, result;
    sint32 identity;
    FUNCTION_MARKER(0x8005B718u, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    parent = r_u32(table + 76u * (uint32)identity + 48u);
    entity = r_u32(table + 76u * parent + 52u);
    if (!entity)
        return 0;
    result = r_u8(entity) & 0x20u;
    if (result)
        return result;
    return sub_80015364(24, 3, identity, (sint32)parent, 0, 0, 0, 0);
}
