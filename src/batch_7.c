#include "game_draft.h"
#include "batch.h"

static uint32 sub_801480C8(void)
{
    FUNCTION_MARKER(0x801480C8, "FULL.BASEEXT.OVL");
    return 28;
}

static void sub_801480D0(uint8 flag)
{
    FUNCTION_MARKER(0x801480D0, "FULL.BASEEXT.OVL");
    sub_8005653C(flag);
}

static uint32 sub_801480F0(void)
{
    FUNCTION_MARKER(0x801480F0, "FULL.BASEEXT.OVL");
    sub_8006C620(26, 0, 1);
    return r_u32(0x80116304);
}

static uint32 sub_80148120(sint16 object_index)
{
    sint32 kind;
    uint32 record, type_index;
    FUNCTION_MARKER(0x80148120, "FULL.BASEEXT.OVL");
    if (object_index == 666)
        kind = 666;
    else
    {
        record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
        type_index = r_u32(record);
        kind = r_s16(r_u32(0x80116B98) + 20 * type_index);
    }
    if (kind == 88)
        return r_u32(0x8014AEBC);
    if (kind == 29 || kind == 124)
        return r_u32(0x8014AEC4);
    return 0;
}

static uint32 sub_801481C4(uint32 pending)
{
    FUNCTION_MARKER(0x801481C4, "FULL.BASEEXT.OVL");
    if (!pending)
        sub_800923E8(r_u32(0x8014BAAC));
    return sub_80017C24(1);
}

static uint32 sub_801481BC(void)
{
    FUNCTION_MARKER(0x801481BC, "FULL.BASEEXT.OVL");
    return sub_801481C4(r_u8(0x80116B24));
}

static uint32 sub_801481F8(uint32 mode)
{
    uint32 context, objects, actor, task_subject, controller, stamp, event_result;
    uint32 index, offset, record, type_index, state, count, body, flags, available;
    sint32 kind, selected;
    FUNCTION_MARKER(0x801481F8, "FULL.BASEEXT.OVL");
    context = r_u32(0x80116AB0);
    objects = r_u32(0x80115CCC);
    actor = r_u32(objects + 76 * context + 52);
    task_subject = r_u32(actor + 8);
    sub_800CDB34(0x8014B8F8);
    w_u32(0x8014BAAC, 0);
    w_u32(0x8014BABC, 0);
    w_u32(0x8014BAC0, 0);
    w_u8(0x8014BAC8, 0);
    w_u8(0x8014BAC4, 1);
    sf_baseext_switches.sub_8014A424();
    body = r_u32(0x8014AEF8);
    w_u16(0x80116A9C, 1);
    w_u32(body, 0x8014B954);
    sub_80092308(0x8014AEF4, 0x8014BAAC);
    controller = r_u32(0x8011699C);
    if (!r_u32(controller + 24))
    {
        event_result = sub_80017ED8(0, -1, 0);
        event_result = sub_80017ED8(1, -1, event_result);
        sub_80017ED8(3, -1, event_result);
        controller = r_u32(0x8011699C);
        if (controller)
            w_u32(controller + 36, r_u32(controller + 36) | 1);
    }
    sub_800686E4(0x801470F4);
    sub_800686F4(0x80147524);
    sub_8001745C(0x80147AF0);
    sub_8001746C(0x80147B58);
    sub_80090614(0x80147B7C);
    sub_80091220(0x80147DBC);
    sub_8002D2C8(0x80147F28);
    sub_8002D2D8(0x80147F98);
    sub_8002D56C(0x801480C8);
    sub_8002D57C(0x801480D0);
    sub_8008BE80(0x801480F0);
    sub_8008BE90(0x80148120);
    sub_8008D624(0x801481BC);
    sub_80046A54(0x80147A54);
    sub_800C8A9C(0x801476CC, 40, task_subject);
    sub_8006BE10(0, 28);
    sub_8006BE10(0, 15);
    stamp = r_u32(0x8014BAAC);
    w_u8(0x8014BAD0, mode == 3);
    if (stamp)
    {
        if (stamp == 1)
            sf_baseext_batch_4.sub_801477E4(r_u32(0x80116B9C));
        else
            sub_80016834(0x801477E4, (sint32)(stamp - r_u32(0x801169A4)), 0, 1);
    }
    count = r_u32(0x80116A5C);
    w_u8(0x8014BAD0, 1);
    index = 0;
    offset = 0;
    if ((sint32)count > 0)
    {
        do
        {
            objects = r_u32(0x80115CCC);
            record = objects + offset;
            actor = r_u32(record + 52);
            kind = 666;
            if (index != 666)
            {
                type_index = r_u32(record);
                kind = r_s16(r_u32(0x80116B98) + 20 * type_index);
            }
            if (!r_u8(0x80116A95) && index != 666)
            {
                objects = r_u32(0x80115CCC);
                type_index = r_u32(objects + offset);
                if (r_s16(r_u32(0x80116B98) + 20 * type_index) == 110)
                {
                    sub_80015364(20, 2, 65534, index, 0, 0, 0, 0);
                    goto next_object;
                }
            }
            if (kind == 88)
            {
                w_u32(0x8014BABC, r_u32(0x8014BABC) + 1);
                if (r_u8(actor) & 0x20)
                {
                    count = r_u32(0x8014BAC0);
                    state = r_u32(actor + 8);
                    w_u32(0x8014BAC0, count + 1);
                    w_u8(state + 8, r_u8(state + 8) & 0xF7);
                }
            }
            else if (kind == 100)
            {
                flags = r_u32(actor);
                count = r_u32(0x8014BAB4);
                available = (flags & 0x28) == 0x20;
                w_u32(0x8014BAB4, count + 1);
                if (available)
                {
                    if (r_u32(actor + 12))
                    {
                        state = sub_80022994(actor);
                        available = (uint8)sub_80022AE8(actor, state - 1) != 0;
                    }
                    if (available)
                        w_u32(0x8014BAB8, r_u32(0x8014BAB8) + 1);
                }
            }
            else if (kind == 95)
            {
                objects = r_u32(0x80115CCC);
                if (r_u32(objects + offset + 48) == 0xFFFFFFFF)
                {
                    selected = (sint16)index;
                    if (r_u16(objects + 76 * (uint32)selected + 36) & 0x20)
                        sf_baseext_batch_6.sub_80147F98(selected);
                }
            }
next_object:
            count = r_u32(0x80116A5C);
            ++index;
            offset += 76;
        } while ((sint32)index < (sint32)count);
    }
    controller = r_u32(0x8011699C);
    if (!controller || !(r_u32(controller + 16) & 1))
    {
        if (!(r_u32(0x80115FBC) & 0x01000000))
            sub_8004532C(24, r_u32(0x8014BABC));
    }
    sf_baseext_batch_1.sub_801470A0();
    selected = r_s16(0x80116AAE);
    if (selected != -1 && selected != 666)
    {
        objects = r_u32(0x80115CCC);
        record = objects + 76 * (uint32)selected;
        type_index = r_u32(record);
        if (r_s16(r_u32(0x80116B98) + 20 * type_index) == 1)
        {
            actor = r_u32(record + 52);
            body = r_u32(0x8014AEB8);
            state = r_u32(actor + 28);
            w_u32(0x80116934, body);
            w_u8(state + 71, 11);
        }
    }
    w_u16(0x80116A20, 11);
    return 11;
}

static uint32 sub_8014882C(uint32 disabled)
{
    uint32 root, node, flags, object_index, record, type_index, actor;
    FUNCTION_MARKER(0x8014882C, "FULL.BASEEXT.OVL");
    if (disabled)
        return disabled;
    root = r_u32(0x80115D84);
    root = r_u32(root);
    node = r_u32(root + 140);
    while (node)
    {
        flags = r_u16(r_u32(node) + 20);
        object_index = flags & 0x3FF;
        if ((flags & 0x2000) && object_index != 666)
        {
            record = r_u32(0x80115CCC) + 76 * object_index;
            type_index = r_u32(record);
            if (r_s16(r_u32(0x80116B98) + 20 * type_index) == 88)
            {
                actor = r_u32(record + 52);
                if (r_s16(r_u32(actor + 24) + 8) > 0)
                    sf_baseext_batch_3.sub_801471B4(actor);
                break;
            }
        }
        node = r_u32(node + 8);
    }
    return sf_baseext_batch_3.sub_80147210(1);
}

static uint32 sub_80148824(void)
{
    FUNCTION_MARKER(0x80148824, "FULL.BASEEXT.OVL");
    return sub_8014882C(r_u8(0x80116960));
}

const SF_BASEEXT_BATCH_7 sf_baseext_batch_7 =
{
    sub_801480C8, sub_801480D0, sub_801480F0, sub_80148120,
    sub_801481BC, sub_801481C4, sub_801481F8, sub_80148824, sub_8014882C
};
