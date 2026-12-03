#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147398(uint32 mode)
{
    uint32 pointer, player, objects, record, descriptor, child, value, offset;
    uint32 animation, saved;
    sint32 count, index, type, type_index;
    sint16 linked_index, current_index;
    int eligible;
    FUNCTION_MARKER(0x80147398, "FULL.MUSEUM.OVL");
    pointer = r_u32(0x80147C34);
    w_u16(0x80147D30, 0xFFFF);
    w_u8(0x80147D34, 0);
    w_u32(pointer + 4, 0x80130130);
    sub_80092308(0x80147C30, 0);
    player = r_u32(0x8011699C);
    if (r_u32(player + 24) == 0)
    {
        sub_80017ED8(0, -1, 3);
        player = r_u32(0x8011699C);
        if (player != 0)
        {
            count = r_s32(player + 8);
            for (index = 0; index < count; ++index)
                w_u32(player + 36, r_u32(player + 36) | (1U << (index & 31)));
        }
    }
    if (mode == 3)
        sf_museum_batch_50.sub_80146CCC();
    else
        w_u32(0x80115C80, 0x80146CCC);
    sub_800686F4(0x80146C10);
    sub_8001746C(0x80146CF8);
    player = r_u32(0x8011699C);
    if (player == 0 || (r_u32(player + 16) & 1) == 0)
    {
        sub_800686E4(0x80146BB4);
        sub_80066F40(0x80146D54);
        sub_80046A54(0x80147344);
    }
    else
        sub_8005A17C();
    sub_8001745C(0x80146D1C);
    sub_80091220(0x80146DA0);
    sub_8002D2C8(0x80146EA8);
    sub_8002D2D8(0x80146F20);
    sub_8002A3F4(0x80146F98);
    sub_8002D56C(0x80147068);
    sub_8008BE80(0x801470AC);
    sub_8008BE90(0x80147134);
    sub_8008D624(0x80147200);
    index = 0;
    offset = 0;
    if (r_s32(0x80116A5C) > 0)
    {
        do
        {
            if (index == 666)
                type = 666;
            else
            {
                objects = r_u32(0x80115CCC);
                type_index = r_s32(objects + offset);
                pointer = r_u32(0x80116B98);
                type = r_s16(pointer + 20 * (uint32)type_index);
            }
            if (type == 34)
            {
                objects = r_u32(0x80115CCC);
                linked_index = r_s16(objects + offset + 48);
                eligible = linked_index != -1;
                if (eligible && linked_index != 666)
                {
                    record = objects + 76 * (uint32)(sint32)linked_index;
                    type_index = r_s32(record);
                    pointer = r_u32(0x80116B98);
                    eligible = r_s16(pointer + 20 * (uint32)type_index) != 119;
                }
                if (eligible)
                {
                    descriptor = r_u32(objects + 76 * (uint32)(sint32)linked_index + 52);
                    if (descriptor != 0 && r_u8(descriptor + 34) == 9)
                    {
                        player = r_u32(0x8011699C);
                        if (player == 0 || (r_u32(player + 16) & 1) == 0)
                        {
                            w_u8(descriptor, r_u8(descriptor) | 5);
                            animation = sub_80022994(descriptor);
                            child = r_u32(descriptor + 12);
                            animation -= 1;
                            if (child != 0)
                            {
                                w_u32(child + 364, 1);
                                child = r_u32(descriptor + 12);
                                w_u32(child + 356, animation);
                            }
                        }
                        else
                        {
                            value = r_u8(descriptor);
                            child = r_u32(descriptor + 12);
                            w_u8(descriptor, value & 0xFA);
                            if (child != 0)
                            {
                                w_u32(child + 364, 0);
                                child = r_u32(descriptor + 12);
                                w_u32(child + 356, 0);
                            }
                            animation = 0;
                        }
                        offset += 76;
                        sub_80022AA8(descriptor, animation);
                        w_u16(0x80147D30, index);
                        goto next_object;
                    }
                }
            }
            else if (type == 99 && r_u8(0x80147D34) == 0)
            {
                objects = r_u32(0x80115CCC);
                descriptor = r_u32(objects + offset + 52);
                if ((r_u8(descriptor) & 0x20) != 0)
                    w_u8(0x80147D34, 1);
            }
            offset += 76;
next_object:
            count = r_s32(0x80116A5C);
            ++index;
        }
        while (index < count);
    }
    current_index = r_s16(0x80116AAE);
    if (current_index != -1)
    {
        objects = r_u32(0x80115CCC);
        record = objects + 76 * (uint32)(sint32)current_index;
        saved = r_u32(0x80116330);
        descriptor = r_u32(record + 52);
        w_u32(0x80116934, saved);
        child = r_u32(descriptor + 28);
        w_u8(child + 71, 9);
        player = r_u32(0x8011699C);
        if (player != 0 && (r_u32(player + 16) & 1) != 0)
        {
            current_index = r_s16(0x80116AAE);
            objects = r_u32(0x80115CCC);
            descriptor = r_u32(objects + 76 * (uint32)(sint32)current_index + 52);
            w_u8(descriptor + 35, r_u8(descriptor + 35) | 2);
        }
    }
    current_index = r_s16(0x80116B00);
    if (current_index != -1)
    {
        objects = r_u32(0x80115CCC);
        record = objects + 76 * (uint32)(sint32)current_index;
        saved = r_u32(0x80147C28);
        descriptor = r_u32(record + 52);
        w_u32(0x80116970, saved);
        child = r_u32(descriptor + 28);
        w_u8(child + 71, 50);
        player = r_u32(0x8011699C);
        if (player == 0 || (r_u32(player + 16) & 1) == 0)
        {
            current_index = r_s16(0x80116B00);
            objects = r_u32(0x80115CCC);
            descriptor = r_u32(objects + 76 * (uint32)(sint32)current_index + 52);
            w_u8(descriptor + 35, r_u8(descriptor + 35) | 2);
        }
    }
    w_u16(0x80116A20, 11);
    return 11;
}

const SF_MUSEUM_BATCH_52 sf_museum_batch_52 = {sub_80147398};
