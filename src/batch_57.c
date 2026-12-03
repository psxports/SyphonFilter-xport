#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147450(uint32 mode)
{
    uint32 result, pointer, player, objects, types, record, descriptor, related;
    uint32 child, saved, flags;
    sint32 count, index, type, type_index;
    sint16 current_index, related_index, first_index;
    FUNCTION_MARKER(0x80147450, "FULL.MUSEUM2.OVL");
    result = sub_800CC7C4(0x80147B34, 0x80147BCC, 9, 60, 4);
    w_u8(result + 9, 32);
    sub_800C8A9C(0x801468E8, 10, 0);
    sub_800C8A9C(0x80146924, 20, 0);
    sub_800C8A9C(0x80146964, 30, 0);
    sub_800C8A9C(0x801469A4, 40, 0);
    sub_800C8A9C(0x801469E4, 50, 0);
    pointer = r_u32(0x80147C18);
    w_u8(0x80147D2C, 0);
    w_u32(pointer, 0x80130130);
    sub_80092308(0x80147C14, 0);
    player = r_u32(0x8011699C);
    if (r_u32(player + 24) == 0)
    {
        result = sub_80017ED8(0, -1, 3);
        sub_80017ED8(1, -1, result);
        player = r_u32(0x8011699C);
        if (player != 0)
        {
            count = r_s32(player + 8);
            for (index = 0; index < count; ++index)
                w_u32(player + 36, r_u32(player + 36) | (1U << (index & 31)));
        }
    }
    if (mode == 3)
        sf_museum2_batch_55.sub_80146C74();
    else
        w_u32(0x80115C80, 0x80146C74);
    sub_800686F4(0x80146A70);
    sub_8001746C(0x80146CA0);
    sub_8001745C(0x80146CC4);
    sub_8002D2D8(0x80146DAC);
    sub_8002A3F4(0x80146E68);
    sub_8008BE80(0x80146F1C);
    sub_8008BE90(0x80146F2C);
    sub_8008D624(0x80146FE8);
    player = r_u32(0x8011699C);
    w_u32(0x801169BC, 0x80147404);
    if (player == 0 || (r_u32(player + 16) & 2) == 0)
    {
        sub_80066F40(0x80146D30);
        w_u32(0x80116B0C, 0x80147210);
        sub_80046A64(0x80147354);
    }
    count = r_s32(0x80116A5C);
    if (count > 0)
    {
        types = r_u32(0x80116B98);
        record = r_u32(0x80115CCC);
        for (index = 0; index < count; ++index)
        {
            if (index == 666)
                type = 666;
            else
            {
                type_index = r_s32(record);
                type = r_s16(types + 20 * (uint32)type_index);
            }
            if (type == 76 && r_s16(0x80116AAE) == -1)
                w_u16(0x80116AAE, index);
            record += 76;
        }
    }
    current_index = r_s16(0x80116AAE);
    if (current_index == -1)
        goto finished;
    objects = r_u32(0x80115CCC);
    record = objects + 76 * (uint32)(sint32)current_index;
    saved = r_u32(0x80116330);
    descriptor = r_u32(record + 52);
    w_u32(0x80116934, saved);
    flags = r_u8(descriptor + 35);
    current_index = r_s16(descriptor + 2);
    w_u8(descriptor + 35, flags | 1);
    related = sub_8002A634(current_index, 1);
    related_index = r_s16(related + 2);
    first_index = r_s16(descriptor + 2);
    if (related_index == first_index)
        goto finished;
    saved = r_u32(0x8011633C);
    w_u16(0x80116B00, related_index);
    w_u32(0x80116970, saved);
    w_u8(related + 35, r_u8(related + 35) | 1);
    player = r_u32(0x8011699C);
    if (player == 0 || (r_u32(player + 16) & 2) == 0)
    {
        sub_80056994(r_s16(0x80116B00));
        goto finished;
    }
    child = r_u32(related + 24);
    if (r_s16(child + 8) <= 0)
        goto finished;
    sub_80028F3C(r_s16(0x80116B00), 97);
    child = r_u32(related + 28);
    w_u32(child + 32, r_u32(child + 32) | 0x80000);
    sub_80045F84(related, 0);
    related_index = r_s16(related + 2);
    objects = r_u32(0x80115CCC);
    w_u8(objects + 76 * (uint32)(sint32)related_index + 36, 0);
finished:
    w_u16(0x80116A20, 11);
    return 11;
}

const SF_MUSEUM2_BATCH_57 sf_museum2_batch_57 = {sub_80147450};
