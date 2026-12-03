#include "game_draft.h"
#include "batch.h"

static uint32 sub_80148928(sint16 object_index, sint16 context_index)
{
    FUNCTION_MARKER(0x80148928, "FULL.BASEEXT.OVL");
    return sf_baseext_batch_4.sub_8014731C(object_index, context_index, 0);
}

static uint32 sub_80148958(uint32 mode)
{
    uint32 controller, result, index, objects, record, type_index, actor, state;
    sint32 object_index;
    FUNCTION_MARKER(0x80148958, "FULL.BASEEXT.OVL");
    sub_800CDB34(0x8014B8F8);
    w_u8(0x8014BAC8, 0);
    sub_80040154(180, 0, 0x80148824);
    sf_baseext_switches.sub_8014A424();
    w_u16(0x80116A9C, 1);
    sub_80092308(0x8014AEF4, 0);
    sub_8006BE10(0, 28);
    sub_8006BE10(0, 15);
    actor = r_u32(0x80116B9C);
    w_u8(0x8014BAD0, mode == 3);
    result = sf_baseext_batch_4.sub_801477E4(actor);
    sub_80017ED8(4, -1, result);
    controller = r_u32(0x8011699C);
    if (controller)
        w_u32(controller + 36, r_u32(controller + 36) | 3);
    sub_800686E4(0x801470F4);
    sub_800686F4(0x80148928);
    sub_8001746C(0x80147B58);
    sub_8002D56C(0x801480C8);
    sub_8002D57C(0x801480D0);
    index = 0;
    if (r_s32(0x80116A5C) > 0)
    {
        do
        {
            object_index = (sint16)index;
            if (object_index != 666)
            {
                objects = r_u32(0x80115CCC);
                record = objects + 76 * (uint32)object_index;
                type_index = r_u32(record);
                if (r_s16(r_u32(0x80116B98) + 20 * type_index) == 88)
                {
                    actor = r_u32(record + 52);
                    state = r_u32(actor + 8);
                    w_u8(state + 8, r_u8(state + 8) & 0xF7);
                    w_u8(actor, r_u8(actor) | 0x20);
                }
            }
            ++index;
        } while ((sint16)index < r_s32(0x80116A5C));
    }
    w_u16(0x80116A20, 11);
    return 11;
}

static uint32 sub_80148B58(uint32 actor)
{
    sint32 object_index;
    FUNCTION_MARKER(0x80148B58, "FULL.BASEEXT.OVL");
    w_u8(actor, r_u8(actor) | 8);
    sub_8006BC98(0, 13, actor, 0);
    sub_8006BC98(0, 11, actor, 0);
    object_index = r_s16(actor + 2);
    return sub_80015364(10, 4, object_index, object_index, 0, 0, 0, 0);
}

static uint32 sub_80148D78(sint16 event, uint32 controller)
{
    uint32 bit, context, linked_index;
    FUNCTION_MARKER(0x80148D78, "FULL.BASEEXT.OVL");
    if (controller)
    {
        bit = 1u << (event & 31);
        if (!(r_u32(controller + 24) & bit))
            sub_80017ED8(event, -1, 0);
        controller = r_u32(0x8011699C);
        w_u32(controller + 16, r_u32(controller + 16) | bit);
    }
    if (!r_u8(0x80116B24))
    {
        controller = r_u32(0x8011699C);
        if (controller && (r_u32(controller + 16) & 1))
        {
            context = r_u32(0x80116AB0);
            linked_index = r_u32(0x8014BAB0);
            sub_80015364(27, 5, context, linked_index, 0, 0, 0, 0);
        }
    }
    return sub_80017C24(event);
}

static uint32 sub_80148D70(sint16 event)
{
    FUNCTION_MARKER(0x80148D70, "FULL.BASEEXT.OVL");
    return sub_80148D78(event, r_u32(0x8011699C));
}

static uint32 sub_80148BD4(uint32 actor)
{
    uint8 changed = 255;
    uint8 flags;
    sint32 identity;
    uint32 objects, linked;
    FUNCTION_MARKER(0x80148BD4, "FULL.BASEEXT.OVL");
    sub_80022D10(actor, 0, 1, 1, -1, -1, &changed);
    /* sf-baseext-path-unproduced-change repair */
    if (changed == 255)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 80148BD4: path update did not produce change status\n"));
        abort();
    }
    if (!changed)
    {
        identity = r_s16(actor + 2);
        return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
    }
    flags = r_u8(actor);
    w_u8(actor, flags & 0xE7);
    if ((flags & 0x40) && !(uint8)sub_8008BEA0(r_s16(actor + 2)))
    {
        identity = r_s16(actor + 2);
        sub_80015364(18, 5, identity, identity, 0, 0, 0, 0);
    }
    sub_8006BE10(0, 11);
    sub_8006BC98(0, 12, (sint32)actor, 0);
    identity = r_s16(actor + 2);
    objects = r_u32(0x80115CCC);
    linked = r_u32(objects + 76u * (uint32)identity + 48);
    if (linked == 0xFFFFFFFFu)
        return linked << 2;
    return sub_80148B58(r_u32(objects + 76u * linked + 52));
}

const SF_BASEEXT_BATCH_8 sf_baseext_batch_8 = {sub_80148928, sub_80148958, sub_80148B58, sub_80148D70, sub_80148D78, sub_80148BD4};
