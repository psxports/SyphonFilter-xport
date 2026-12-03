#include "game_draft.h"
#include "batch.h"

static uint32 sub_80149034(uint32 mode)
{
    FUNCTION_MARKER(0x80149034, "FULL.CAVE.OVL");
    uint32 controller;
    uint32 result;
    uint32 context;
    uint32 index;
    uint32 offset;
    sint16 player_index;

    w_u32(0x80149E50u, 0xFFFFFFFFu);
    w_u32(0x80149E54u, 0xFFFFFFFFu);
    w_u32(0x80149E58u, 0xFFFFFFFFu);
    w_u32(0x80149E5Cu, 0xFFFFFFFFu);
    w_u32(0x80149E60u, 0xFFFFFFFFu);
    w_u8(0x80149E64u, 0);
    sub_80092308(0x80149D30u, 0);
    controller = r_u32(0x8011699Cu);
    if (!r_u32(controller + 24u))
    {
        result = sub_80017ED8(0, -1, 0);
        result = sub_80017ED8(1, -1, result);
        controller = r_u32(0x8011699Cu);
        if (controller)
        {
            result = r_u32(controller + 36u) | 7u;
            w_u32(controller + 36u, result);
        }
        sub_80016834(0x800212E4u, 20, 0x80148544u, result);
    }
    context = r_u32(0x80149D34u);
    controller = r_u32(0x8011699Cu);
    w_u32(context + 8u, 0x80127D70u);
    if (controller && (r_u32(controller + 16u) & 2u))
    {
        w_u32(0x801168D4u, 0x80149C90u);
        sub_8006D3BC(50);
    }
    if (mode == 3)
        sf_cave_batch_25.sub_80148964();
    else
        w_u32(0x80115C80u, 0x80148964u);
    sub_800686E4(0x80148730u);
    sub_800686F4(0x801487E4u);
    sub_8001746C(0x80148990u);
    sub_8001746C(0x80148990u);
    sub_8008DE18(0x801489C0u);
    sub_80090614(0x80148A18u);
    sub_8002D2C8(0x80148B20u);
    sub_8002D2D8(0x80148B8Cu);
    sub_8002D56C(0x80148F04u);
    sub_8002A3F4(0x80148D5Cu);
    sub_8008BE80(0x80149000u);
    sub_8008BE90(0x80148F0Cu);
    controller = r_u32(0x8011699Cu);
    result = controller ? r_u32(controller + 16u) & 2u : 0;
    // the original loads the count before publishing these two bytes
    {
        sint32 count = r_s32(0x80116A5Cu);
        w_u8(0x80149E68u, result);
        w_u8(0x80149E6Cu, 0);
        index = 0;
        offset = 0;
        while ((sint32)index < count)
        {
            sint32 kind = 666;
            if (index != 666)
            {
                uint32 type = r_u32(r_u32(0x80115CCCu) + offset);
                kind = r_s16(r_u32(0x80116B98u) + type * 20u);
            }
            if (kind == 48 || kind == 54)
            {
                uint32 set_flags = kind == 48;
                if (!set_flags)
                {
                    controller = r_u32(0x8011699Cu);
                    set_flags = controller && (r_u32(controller + 16u) & 1u);
                }
                if (set_flags)
                {
                    uint32 actor = r_u32(r_u32(0x80115CCCu) + offset + 52u);
                    w_u8(actor + 35u, r_u8(actor + 35u) | 2u);
                }
            }
            else if (kind == 34)
            {
                uint32 variant = r_u32(r_u32(0x80115CCCu) + offset + 40u);
                if (variant == 2)
                    w_u32(0x80149E50u, index);
                else if (variant == 3)
                    w_u32(0x80149E54u, index);
            }
            else if (kind == 108)
            {
                uint32 actor = r_u32(r_u32(0x80115CCCu) + offset + 52u);
                uint32 model = r_u32(actor + 8u);
                uint32 part;
                uint8 flags;

                w_u32(0x80149E60u, index);
                w_u8(model + 10u, r_u8(model + 10u) | 0x20u);
                part = r_u32(r_u32(actor + 8u) + 16u);
                w_u32(part + 40u, r_u32(part + 40u) | 0x8000u);
                flags = r_u8(actor + 35u);
                w_u8(actor + 33u, 250);
                w_u8(actor + 35u, flags | 4u);
                sub_80048884(actor, 0, 0, 0, 0);
                sub_800223E0(actor, 4096, 0);
            }
            else if (kind == 5)
            {
                uint32 record = r_u32(0x80115CCCu) + offset;
                uint32 actor = r_u32(record + 52u);
                uint32 health = r_u32(actor + 24u);
                uint32 link;

                w_u32(0x80149E5Cu, index);
                w_u16(health + 6u, 0x7FFF);
                w_u16(health + 8u, 0x7FFF);
                link = r_u32(record + 48u);
                if (link != 0xFFFFFFFFu)
                    w_u32(0x80149E58u, link);
            }
            count = r_s32(0x80116A5Cu);
            ++index;
            offset += 76u;
        }
    }
    player_index = r_s16(0x80116B00u);
    if (player_index != -1)
    {
        uint32 actor = r_u32(r_u32(0x80115CCCu) + (uint32)(sint32)player_index * 76u + 52u);
        if (r_u8(actor + 34u) == 2)
        {
            uint32 resource = r_u32(0x80116348u);
            uint32 health = r_u32(actor + 24u);
            controller = r_u32(0x8011699Cu);
            w_u32(0x80116970u, resource);
            w_u16(health + 8u, 0x7FFF);
            if (!controller || !(r_u32(controller + 16u) & 2u))
                w_u8(actor + 35u, r_u8(actor + 35u) | 2u);
        }
    }
    controller = r_u32(0x8011699Cu);
    if (controller)
    {
        uint32 flags = r_u32(controller + 16u);
        if ((flags & 1u) && !(flags & 2u))
        {
            uint32 link = r_u32(r_u32(0x80115CCCu) + r_u32(0x80149E50u) * 76u + 48u);
            while (link != 0xFFFFFFFFu)
            {
                uint32 actor;
                uint32 state;
                uint32 last;

                offset = link * 76u;
                actor = r_u32(r_u32(0x80115CCCu) + offset + 52u);
                state = r_u32(actor + 12u);
                w_u32(state + 364u, 0);
                last = sub_80022994(actor);
                state = r_u32(actor + 12u);
                w_u32(state + 356u, last - 1u);
                sub_80022AA8(actor, 0);
                link = r_u32(r_u32(0x80115CCCu) + offset + 48u);
            }
            sf_cave_batch_24.sub_801481F4();
        }
    }
    w_u16(0x80116A20u, 15);
    return 15;
}

const SF_CAVE_BATCH_28 sf_cave_batch_28 = {
    sub_80149034
};
