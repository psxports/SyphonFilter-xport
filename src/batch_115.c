#include "batch.h"

uint32 sub_8005B7B0(uint32 actor)
{
    uint32 state, table, entity, effect, result, flags, random;
    sint32 identity, actor_identity, parent, timer;
    FUNCTION_MARKER(0x8005B7B0u, "SCUS_942.40");
    state = r_u32(actor + 28u);
    if (r_s16(state + 48u) == 32766)
    {
        w_u16(0x8011677Cu, 800);
        w_u16(state + 48u, 32767);
        return 32767;
    }
    if (r_u8(r_u32(actor + 16u) + 8u) == 1u)
    {
        sint32 level = r_s16(0x80130C88u);
        identity = r_s16(actor + 2u);
        table = r_u32(0x80115CCCu);
        w_u8(table + 76u * (uint32)identity + 36u, level == 3 ? 4 : 2);
        sub_80028F3C(r_s16(actor + 2u), 37);
        w_u8(state + 71u, r_u8(state + 71u) & 0xFEu);
        w_u32(state + 32u, (r_u32(state + 32u) & 0xFFFFFFF7u) | 1u);
        sub_80059FCC((sint32)actor, 2, 1, 0);
        w_u16(state + 48u, 0);
        result = r_u16(actor + 2u);
        w_u16(0x80116ACCu, (uint16)result);
        return result;
    }
    timer = (sint16)(r_u16(0x8011677Cu) - 1u);
    w_u16(0x8011677Cu, (uint16)timer);
    if (timer > 0 && r_s16(state + 48u) != 32767)
        return 32767;
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    actor_identity = identity;
    parent = r_s32(table + 76u * (uint32)identity + 48u);
    if (parent < 0)
        return 4u * (uint32)parent;
    entity = r_u32(table + 76u * (uint32)parent + 52u);
    identity = r_s16(entity + 2u);
    parent = r_s32(table + 76u * (uint32)identity + 48u);
    effect = r_u32(0x80116ADCu) + ((uint32)parent << 4);
    if (!effect)
        return 0;
    if (timer > 0)
    {
        flags = r_u16(effect) & 0x7FFu;
        if (flags)
            return timer < 101;
        if (timer >= 101)
            w_u16(0x8011677Cu, 100);
        return 100;
    }
    sub_80028F3C(actor_identity, 64);
    flags = r_u8(actor + 35u);
    identity = r_s16(actor + 2u);
    w_u8(actor + 35u, (flags & 0xFEu) | 8u);
    table = r_u32(0x80115CCCu);
    parent = r_s32(table + 76u * (uint32)identity + 48u);
    sub_80015364(36, 3, identity, parent, 0, 0, 0, 0);
    state = r_u32(actor + 28u);
    w_u32(state + 32u, r_u32(state + 32u) | 0x80000u);
    random = (uint32)randPSX();
    identity = r_u16(actor + 2u);
    return sub_8006C620((random & 4u) + ((uint32)identity & 3u) + 370u, (sint32)actor, 0);
}
