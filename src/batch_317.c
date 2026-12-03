#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

static void sf_cave_required_output_failure_native(const char *operation, sint32 index)
{
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF: CAVE %s failed to produce required output for %d\n", operation, (int)index));
    abort();
}

static uint32 sub_801496A0(uint32 actor)
{
    uint32 body, level, linked;
    sint16 identity;
    FUNCTION_MARKER(0x801496A0u, "FULL.BASEEXT.OVL");
    sub_800489F8((sint32)actor);
    body = r_u32(actor + 12u);
    w_u32(body + 0xE0u, 0u);
    w_u32(body + 0xE4u, 0x000E38E3u);
    w_u32(body + 0xE8u, 0u);
    /* sf-baseext-private-vector-fourth repair */
    w_u32(body + 0xECu, 0u);
    identity = r_s16(actor + 2u);
    level = r_u32(0x80115CCCu);
    linked = r_u32(level + 76u * (uint32)(sint32)identity + 48u);
    return sub_800CD734(linked);
}

static uint32 sub_80147D48(void)
{
    uint32 head, node, object, actor, level, descriptor, result;
    sint16 sound, identity, code;
    uint16 tag;
    FUNCTION_MARKER(0x80147D48u, "FULL.CAVE.OVL");
    /* sf-cave-camera-output-error repair */
    if (!sf_model_object_native(r_u32(0x80115D84u), &head))
        sf_cave_required_output_failure_native("camera lookup", -1);
    result = head;
    node = r_u32(head + 0x8Cu);
    while (node)
    {
        object = r_u32(node);
        tag = r_u16(object + 20u);
        result = tag & 0x2000u;
        if (result)
        {
            level = r_u32(0x80115CCCu);
            actor = r_u32(level + 76u * (uint32)(tag & 0x03FFu) + 52u);
            result = 2u;
            if (r_u8(actor + 34u) == 2u)
            {
                sound = r_s16(0x80149E60u);
                descriptor = r_u32(actor + 24u);
                identity = r_s16(actor + 2u);
                code = r_s16(descriptor + 8u);
                result = (uint32)sub_80069CB0(-1, sound, identity, code, 17u);
            }
        }
        node = r_u32(node + 8u);
    }
    return result;
}

static uint32 sub_801480D8(sint32 initial_count)
{
    uint32 index = 0u, offset = 0u, definition, actor, mode, vertices;
    uint32 result = (uint32)initial_count;
    sint32 kind, count;
    sint16 identity;
    FUNCTION_MARKER(0x801480D8u, "FULL.CAVE.OVL");
    if (initial_count <= 0)
        return result;
    do
    {
        kind = 666;
        if (index != 666u)
        {
            definition = r_u32(r_u32(0x80115CCCu) + offset);
            kind = r_s16(r_u32(0x80116B98u) + 20u * definition);
        }
        if (kind == 54)
        {
            /* sf-cave-path-output-error repair */
            if (!sf_path_record_native((sint32)index, &mode, &vertices))
                sf_cave_required_output_failure_native("path lookup", (sint32)index);
            identity = (sint16)index;
            if (mode == 1u)
                result = (uint32)sub_80050178(identity);
            else
                result = (uint32)sub_80050114(identity);
            if (!result)
            {
                actor = r_u32(r_u32(0x80115CCCu) + offset + 52u);
                w_u8(actor + 35u, r_u8(actor + 35u) | 2u);
            }
        }
        count = r_s32(0x80116A5Cu);
        ++index;
        result = (sint32)index < count;
        offset += 76u;
    } while (result);
    return result;
}

const SF_BASEEXT_PENDING sf_baseext_pending = {sub_801496A0};

const SF_CAVE_PENDING sf_cave_pending = {sub_80147D48, sub_801480D8};
