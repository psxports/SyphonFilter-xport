#include "game_draft.h"

static uint32 sub_80147848(void)
{
    uint32 state, row, result, objects, actor, record, types;
    uint32 index = 0, offset = 0;
    sint32 count, active_index;
    FUNCTION_MARKER(0x80147848, "FULL.WHOUSE.OVL");
    w_u16(0x80148608, 0xFFFF);
    w_u32(0x80148604, 0);
    w_u16(0x8014860C, 0);
    w_u16(0x80148610, 0);
    w_u8(0x80148614, 0);
    w_u8(0x80116A95, 1);
    sub_8005A17C();
    row = r_u32(0x80148544);
    w_u32(row + 8, 0x80148578);
    sub_80092308(0x80148540, 0);
    state = r_u32(0x8011699C);
    if (r_u32(state + 24) == 0)
    {
        result = sub_80017ED8(0, -1, 0);
        result = sub_80017ED8(1, -1, result);
        result = sub_80017ED8(2, -1, result);
        sub_80017ED8(3, -1, result);
        state = r_u32(0x8011699C);
        if (state)
        {
            sint32 bits = r_s32(state + 8);
            uint32 bit = 0;
            if (bits > 0)
            {
                do
                {
                    uint32 flags = r_u32(state + 36);
                    w_u32(state + 36, flags | ((uint32)1 << (bit & 31)));
                    ++bit;
                } while ((sint32)bit < bits);
            }
        }
    }
    sub_800686E4(0x8014717C);
    sub_800686F4(0x80147220);
    sub_8001745C(0x801472D4);
    sub_80091CF8((sint32)0x80147334);
    sub_80091220((sint32)0x80147538);
    sub_8002D2D8((sint32)0x80147690);
    sub_8002A3F4((sint32)0x80147708);
    sub_8002D56C((sint32)0x801477C8);
    sub_8008BE80((sint32)0x801477E8);
    sub_8008BE90((sint32)0x801477F8);
    count = r_s32(0x80116A5C);
    if (count > 0)
    {
        do
        {
            sint32 kind = 666;
            objects = r_u32(0x80115CCC);
            row = objects + offset;
            actor = r_u32(row + 52);
            if (index != 666)
            {
                record = r_u32(row);
                types = r_u32(0x80116B98);
                kind = r_s16(types + 20 * record);
            }
            if (kind == 89)
            {
                uint16 total = r_u16(0x8014860C) + 1;
                w_u16(0x8014860C, total);
                if ((sint16)total == 1)
                    sub_800D0D9C(r_u32(actor + 8));
                if (r_u8(actor) & 0x20)
                {
                    uint16 completed = r_u16(0x80148610) + 1;
                    w_u16(0x80148610, completed);
                }
            }
            else if ((kind == 36 || kind == 123) && (r_u8(actor) & 0x20))
                w_u8(0x80116A3C, 0);
            count = r_s32(0x80116A5C);
            ++index;
            offset += 76;
        } while ((sint32)index < count);
    }
    sf_whouse_batch_73.sub_80147128();
    active_index = r_s16(0x80116AAE);
    if (active_index != -1)
    {
        objects = r_u32(0x80115CCC);
        actor = r_u32(objects + 76 * (uint32)active_index + 52);
        if (r_u8(actor + 34) == 2)
        {
            state = r_u32(0x8011699C);
            if (state && (r_u32(state + 16) & 1))
            {
                uint32 flags = r_u8(actor + 35);
                w_u8(actor + 35, flags | 2);
            }
            else
            {
                uint32 text = r_u32(0x80148514);
                w_u32(0x80116934, text);
            }
            active_index = r_s16(0x80116AAE);
            objects = r_u32(0x80115CCC);
            result = r_u32(objects + 76 * (uint32)active_index + 48);
            w_u16(0x80148608, result);
        }
    }
    w_u16(0x80116A20, 11);
    return 11;
}

static uint32 sub_80147C70(sint16 event)
{
    FUNCTION_MARKER(0x80147C70, "FULL.WHOUSE.OVL");
    return event == 0 ? 0x80146634 : 0;
}

static uint32 sub_80147C90(void)
{
    uint32 state, row, result, index = 0, offset = 0;
    sint32 count;
    FUNCTION_MARKER(0x80147C90, "FULL.WHOUSE.OVL");
    w_u16(0x8014860C, 0);
    w_u16(0x80148610, 0);
    w_u8(0x80116A95, 1);
    sub_8005A17C();
    row = r_u32(0x80148544);
    w_u32(row + 8, 0x80148578);
    sub_80092308(0x80148540, 0);
    state = r_u32(0x8011699C);
    if (r_u32(state + 24) == 0)
    {
        result = sub_80017ED8(2, -1, 0);
        sub_80017ED8(3, -1, result);
    }
    sub_8001745C(0x80147C18);
    sub_80091CF8((sint32)0x80147334);
    sub_8008BE90((sint32)0x80147C70);
    count = r_s32(0x80116A5C);
    w_u8(0x80116A3C, 0);
    if (count > 0)
    {
        do
        {
            uint32 objects = r_u32(0x80115CCC);
            uint32 row_address = objects + offset;
            uint32 actor = r_u32(row_address + 52);
            sint32 kind = 666;
            if (index != 666)
            {
                uint32 record = r_u32(row_address);
                uint32 types = r_u32(0x80116B98);
                kind = r_s16(types + 20 * record);
            }
            if (kind == 89)
            {
                uint16 total = r_u16(0x8014860C) + 1;
                w_u16(0x8014860C, total);
                if ((sint16)total == 1)
                    sub_800D0D9C(r_u32(actor + 8));
                if (r_u8(actor) & 0x20)
                {
                    uint16 completed = r_u16(0x80148610) + 1;
                    w_u16(0x80148610, completed);
                }
            }
            count = r_s32(0x80116A5C);
            ++index;
            offset += 76;
        } while ((sint32)index < count);
    }
    sf_whouse_batch_73.sub_80147128();
    w_u16(0x80116A20, 11);
    return 11;
}

const SF_WHOUSE_BATCH_75 sf_whouse_batch_75 =
{
    sub_80147848, sub_80147C70, sub_80147C90
};
