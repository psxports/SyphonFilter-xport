#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147398(sint16 object_index)
{
    uint32 record, mode, resource, actor, flags, result, controller;
    sint32 index;
    FUNCTION_MARKER(0x80147398, "FULL.CATACOMB.OVL");
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    mode = r_u32(record + 40);
    if (mode == 1)
    {
        if (!r_u8(0x80116A95))
            sf_catacomb_batch_15.sub_80146ACC();
        resource = sub_80082044(0x8014696C);
        sub_8002CFAC(object_index, resource);
        sub_800201F0();
        sub_8003B020(0x80146ED8);
        index = r_s16(0x80116AAE);
        record = r_u32(0x80115CCC) + 76 * (uint32)index;
        actor = r_u32(record + 52);
        flags = r_u8(actor + 35) & 0xFD;
        w_u8(actor + 35, flags);
        result = sub_80017ED8(1, -1, flags);
        sub_80017ED8(2, -1, result);
        controller = r_u32(0x8011699C);
        if (controller)
            w_u32(controller + 36, (r_u32(controller + 36) | 4) & 0xFFFFFFFE);
        return sub_80017C24(0);
    }
    if (mode != 2)
        return 2;
    resource = sub_80082044(0x80146970);
    sub_8002CFAC(object_index, resource);
    sub_800201F0();
    sub_8003B020(0x80146ED8);
    index = r_s16(0x80116B00);
    record = r_u32(0x80115CCC) + 76 * (uint32)index;
    actor = r_u32(record + 52);
    w_u8(actor + 35, r_u8(actor + 35) & 0xFD);
    controller = r_u32(0x8011699C);
    if (controller)
        w_u32(controller + 36, r_u32(controller + 36) & 0xFFFFFFFD);
    return sub_80017C24(1);
}

static uint32 sub_80147574(uint32 unused, sint16 flag_index)
{
    FUNCTION_MARKER(0x80147574, "FULL.CATACOMB.OVL");
    if ((r_u32(0x8010C390 + 32 * (uint32)flag_index) >> 14) & 1)
        return 1;
    sf_catacomb_batch_15.sub_80146ACC();
    return sf_catacomb_batch_15.sub_80146C30();
}

static uint32 sub_801475C4(uint32 mode)
{
    uint32 controller, flags, callback, index, objects, types, record, type_index;
    uint32 actor, linked_index, value, body, text, count;
    sint32 kind, selected;
    FUNCTION_MARKER(0x801475C4, "FULL.CATACOMB.OVL");
    w_u32(0x80147CB8, 0);
    w_u32(0x80147CBC, 0);
    w_u32(0x80147CC0, 0);
    w_u32(0x80147CC4, 0xFFFFFFFF);
    w_u32(0x80147CC8, 0xFFFFFFFF);
    sub_80092308(0x80147B14, 0);
    controller = r_u32(0x8011699C);
    if (!r_u32(controller + 24))
    {
        sub_80017ED8(0, -1, 3);
        controller = r_u32(0x8011699C);
        if (controller)
            w_u32(controller + 36, r_u32(controller + 36) | 3);
    }
    if (mode == 3)
        sf_catacomb_batch_16.sub_80146FCC();
    else
        w_u32(0x80115C80, 0x80146FCC);
    sub_800686E4(0x80146B34);
    sub_800686F4(0x80146CA4);
    sub_8001745C(0x8014701C);
    sub_8001746C(0x80146FF8);
    sub_80091220(0x801471AC);
    sub_8002D2D8(0x80147288);
    sub_8002A3F4(0x80147398);
    controller = r_u32(0x8011699C);
    value = controller ? r_u32(controller + 16) & 1 : 0;
    controller = r_u32(0x8011699C);
    w_u8(0x80147CCC, value);
    value = controller ? r_u32(controller + 16) & 2 : 0;
    controller = r_u32(0x8011699C);
    w_u8(0x80147CD0, value);
    if (controller && (r_u32(controller + 16) & 1))
    {
        w_u8(0x80116A95, 1);
        sub_8005A17C();
        sub_8003B020(0x80146ED8);
        controller = r_u32(0x8011699C);
        callback = controller && (r_u32(controller + 16) & 2) ? 0x80146EA4 : 0x80146E70;
        sub_80066F50(callback);
    }
    else
    {
        sub_80066F40(0x801470BC);
        sub_80046A54(0x80147574);
    }
    index = 0;
    if (r_s32(0x80116A5C) > 0)
    {
        objects = r_u32(0x80115CCC);
        types = r_u32(0x80116B98);
        record = objects;
        do
        {
            kind = 666;
            if (index != 666)
            {
                type_index = r_u32(record);
                kind = r_s16(types + 20 * type_index);
            }
            if (kind == 34)
            {
                if (r_u32(record + 48) == 0xFFFFFFFF)
                {
                    value = r_u32(record + 40);
                    if (value == 1)
                        w_u32(0x80147CC4, index);
                    else if (value == 2)
                        w_u32(0x80147CC8, index);
                }
            }
            else if (kind == 101)
            {
                actor = r_u32(record + 52);
                linked_index = r_u32(record + 48);
                w_u32(0x80147CB8, actor);
                if (linked_index != 0xFFFFFFFF)
                    w_u32(0x80147CBC, r_u32(objects + 76 * linked_index + 52));
            }
            count = r_u32(0x80116A5C);
            ++index;
            record += 76;
        } while ((sint32)index < (sint32)count);
    }
    selected = r_s16(0x80116AAE);
    if (selected != -1)
    {
        record = r_u32(0x80115CCC) + 76 * (uint32)selected;
        text = r_u32(0x80116330);
        actor = r_u32(record + 52);
        w_u32(0x80116934, text);
        body = r_u32(actor + 28);
        w_u8(body + 71, 85);
        controller = r_u32(0x8011699C);
        flags = controller ? r_u32(controller + 16) : 0;
        if (!controller || !(flags & 1) || (flags & 2))
            w_u8(actor + 35, r_u8(actor + 35) | 2);
        body = r_u32(actor + 28);
        w_u32(body + 32, r_u32(body + 32) | 1);
        w_u8(r_u32(actor + 28) + 72, 2);
        selected = r_s16(0x80116AAE);
        objects = r_u32(0x80115CCC);
        record = objects + 76 * (uint32)selected;
        linked_index = r_u32(record + 48);
        if (linked_index != 0xFFFFFFFF)
            w_u32(0x80147CC0, r_u32(objects + 76 * linked_index + 52));
    }
    selected = r_s16(0x80116B00);
    if (selected != -1)
    {
        record = r_u32(0x80115CCC) + 76 * (uint32)selected;
        text = r_u32(0x80116324);
        actor = r_u32(record + 52);
        w_u32(0x80116970, text);
        body = r_u32(actor + 28);
        w_u8(body + 71, 84);
        controller = r_u32(0x8011699C);
        if (!controller || !(r_u32(controller + 16) & 2))
            w_u8(actor + 35, r_u8(actor + 35) | 2);
        body = r_u32(actor + 28);
        w_u32(body + 32, r_u32(body + 32) | 1);
        w_u8(r_u32(actor + 28) + 72, 2);
    }
    w_u16(0x80116A20, 11);
    return 11;
}

const SF_CATACOMB_BATCH_18 sf_catacomb_batch_18 = {sub_80147398, sub_80147574, sub_801475C4};
