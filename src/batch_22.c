#include "game_draft.h"
#include "batch.h"

static uint32 sub_80147AB8(sint16 object_index)
{
    uint32 record, mode, config;
    sint16 depth;
    uint8 flags;
    FUNCTION_MARKER(0x80147AB8, "FULL.CAVE.OVL");
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    mode = r_u32(record + 40);
    config = r_u32(0x80116A60);
    depth = mode == 1 ? 8000 : r_s16(config + 2);
    flags = r_u8(config + 1);
    sub_800CB5B8(depth, flags);
    return config;
}

static uint32 sub_80147B44(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80147B44, "FULL.CAVE.OVL");
    return event == 4 ? r_u32(0x80116308) : 0;
}

static uint32 sub_80147B68(uint32 mode)
{
    uint32 count, types, record, type_index, index, value, chosen;
    sint32 first, second, selected, kind;
    FUNCTION_MARKER(0x80147B68, "FULL.CAVE.OVL");
    first = -1;
    second = -1;
    w_u16(0x80149E38, 1);
    w_u16(0x80149E3C, 0);
    sub_80092308(0x80149D08, 0);
    sub_80017ED8(2, -1, 0);
    if (mode == 3)
        sf_cave_batch_19.sub_801471D0();
    else
        w_u32(0x80115C80, 0x801471D0);
    sub_8001746C(0x80147A94);
    sub_8002D2E8(0x80147AB8);
    sub_80024278(0x80147B3C);
    sub_8008BE90(0x80147B44);
    count = r_u32(0x80116A5C);
    index = 0;
    if ((sint32)count > 0)
    {
        types = r_u32(0x80116B98);
        record = r_u32(0x80115CCC);
        do
        {
            kind = 666;
            if (index != 666)
            {
                type_index = r_u32(record);
                kind = r_s16(types + 20 * type_index);
            }
            if (kind == 115)
            {
                if (r_u32(record + 40) == 1)
                    first = index;
                else
                    second = index;
            }
            ++index;
            record += 76;
        } while ((sint32)index < (sint32)count);
    }
    if (first != -1 && second != -1)
    {
        selected = (sint16)second;
        record = r_u32(0x80115CCC) + 76 * (uint32)selected;
        value = r_u16(record + 36);
        chosen = (value & 0x20) ? (uint32)second : (uint32)first;
        sub_8002D2F8(chosen, 115);
        sub_80147AB8(chosen);
    }
    w_u16(0x80116A20, 11);
    return 11;
}

static uint32 sub_80147E14(uint32 actor)
{
    uint32 body, flags;
    FUNCTION_MARKER(0x80147E14, "FULL.CAVE.OVL");
    w_u8(actor, r_u8(actor) & 0xB7);
    sub_8002BA08(actor, 0);
    body = r_u32(actor + 24);
    w_u16(body + 8, 0xFFFF);
    flags = r_u8(actor + 35) | 2;
    w_u8(actor + 35, flags);
    return flags;
}

static uint32 sub_80147E70(uint32 actor)
{
    uint32 body, maximum;
    sint32 health, index;
    sint16 amount;
    FUNCTION_MARKER(0x80147E70, "FULL.CAVE.OVL");
    body = r_u32(actor + 24);
    health = r_s16(body + 8);
    w_u8(0x80116B24, 1);
    if (health <= 0)
        return 1;
    maximum = r_u16(body + 6);
    index = r_s16(0x80116AB0);
    amount = maximum + (uint32)health;
    sub_80069CB0(-1, index, index, amount, 17);
    sub_80050AB0();
    return sf_cave_pending.sub_80147D48();
}

static uint32 sub_80147E68(void)
{
    FUNCTION_MARKER(0x80147E68, "FULL.CAVE.OVL");
    return sub_80147E70(r_u32(0x80116B9C));
}

static uint32 sub_80147EE4(void)
{
    FUNCTION_MARKER(0x80147EE4, "FULL.CAVE.OVL");
    return sub_8002A890(r_s16(0x80149E50), 24, 3);
}

const SF_CAVE_BATCH_22 sf_cave_batch_22 = {sub_80147AB8, sub_80147B44, sub_80147B68, sub_80147E14, sub_80147E68, sub_80147E70, sub_80147EE4};
