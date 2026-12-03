#include "batch.h"

uint32 sub_80143C6C(void)
{
    uint32 actor, record = 0x80145DACu, strings = 0x80146180u;
    uint32 callback, bit, names, text, slot = 4, total, object, index, result;
    sint32 level, count, entry = 0, state;
    FUNCTION_MARKER(0x80143C6C, "FULL.MENU.OVL");
    actor = r_u32(0x8011699C);
    if (!actor)
        sub_800DDC34(1, 0, 0x8013DD84, 3910);
    actor = r_u32(0x8011699C);
    if (r_s32(actor) >= 9)
        sub_800DDC34(1, 0, 0x8013DD84, 3911);
    level = r_s16(0x80130C88);
    if (!r_u32(0x801460E0u + ((uint32)level << 2)))
        w_u32(r_u32(0x8011699C) + 28u, 0);
    level = r_s16(0x80130C88);
    callback = r_u32(0x80146130u + ((uint32)level << 2));
    if (callback)
    {
        text = r_u32(0x80145D24);
        w_u32(0x80146184, text);
        w_u32(record, 2);
        w_u32(0x80145DB0, strings);
        strings += 8u;
        record += 12u;
        w_u32(0x80145DB4, 0x80146408);
    }
    actor = r_u32(0x8011699C);
    count = r_s32(actor);
    if (count > 0)
    {
        do
        {
            bit = 1u << ((uint32)entry & 31u);
            if (actor && (r_u32(actor + 24u) & bit)
                && !(r_u32(actor + 16u) & bit) && !(r_u32(actor + 20u) & bit))
            {
                names = r_u32(actor + 4u);
                text = r_u32(names + ((uint32)entry << 2));
                w_u32(strings + 4u, text);
                w_u32(record, 2);
                w_u32(record + 4u, strings);
                strings += 8u;
                w_u32(record + 8u, 0x80146408u + slot);
                record += 12u;
            }
            actor = r_u32(0x8011699C);
            count = r_s32(actor);
            ++entry;
            slot += 4u;
        } while (entry < count);
    }
    total = (record - 0x80145DACu) * 0xAAAAAAABu;
    state = r_s16(0x80145DA8);
    w_u8(0x801462AF, (sint32)total >> 2);
    if (state == 7)
        return sub_80143780(-1);
    sub_80141014();
    object = r_u32(0x801464B4);
    w_u16(0x80145DAA, 0);
    for (index = 0; index < 16; ++index)
    {
        w_u16(object + 10u, 0);
        w_u16(object + 8u, 0);
        object += 44u;
    }
    sub_800C7CEC(r_u32(0x80146484), 0x005CFFFF, 0, 0, 0, 0);
    sub_800C7CEC(r_u32(0x80146484) + 36u, 0, 0, 0, 0, 0);
    object = r_u32(0x80146484);
    w_u32(object + 4u, 1);
    w_u32(object + 40u, 2);
    for (index = 0; index < 8; ++index)
    {
        sub_800C7CEC(r_u32(0x80146488) + 72u * index, 0, 0, 0, 0, 0);
        sub_800C7CEC(r_u32(0x80146488) + 72u * index + 36u, 0, 0, 0, 0, 0);
        object = r_u32(0x80146488);
        w_u32(object + 72u * index + 40u, 2);
    }
    sub_800828F8();
    object = r_u32(0x80146460);
    w_u16(0x80145DA8, 7);
    result = sub_800827FC(0x8013DF38, object, 61440, 0, 0x80143B50);
    if (result)
        return sub_80143780(0);
    return 0;
}

uint32 sub_8014573C(uint32 count)
{
    sint32 item_index = (sint32)count;
    uint32 pool, menu, selection, effective, callback, descriptor, base, kind;
    uint32 source, strings, output, result, used, index;
    uint8 window;
    uint16 item;
    FUNCTION_MARKER(0x8014573C, "FULL.MENU.OVL");
    pool = r_u32(0x80146454);
    if (r_u8(0x80145DA0) == 255)
        return 255;
    for (index = 0; index < 35; ++index)
        w_u16(0x8014644Cu - 2u * index, 65535);
    effective = r_u32(0x8014629C);
    if (!effective)
        effective = r_u8(0x80146294u + r_u32(0x80145DA4));
    if (item_index < 0)
    {
        callback = r_u32(0x80146320u + (effective << 2));
        item_index = 0;
        if (callback)
            sf_menu_command_native(callback);
    }
    base = r_u32(0x801462B8u + (effective << 2));
    descriptor = base + 12u * (uint32)item_index;
    if (effective - 7u < 2u)
    {
        window = r_u8(0x80145DA3);
        sub_80084D70(window, 1);
    }
    else
        window = r_u8(0x80145DA0);
    menu = r_u32(0x8014629C);
    if (menu == 11 || (!menu && r_u8(0x80146294u + r_u32(0x80145DA4)) == 11))
    {
        while (r_u32(pool + 40u))
            pool += 44u;
    }
    if (descriptor && item_index < r_u8(0x801462A8u + effective))
    {
        do
        {
            base = r_u32(0x801462B8u + (effective << 2));
            if (base == 0x80145DACu && descriptor >= base + 156u)
                break;
            kind = r_u32(descriptor);
            if (kind)
            {
                if (kind == 1)
                {
                    source = r_u32(descriptor + 4u);
                    result = sub_8008582C(window, r_u32(source), 0xFFFFFFFFu, pool);
                    output = r_u32(descriptor + 8u);
                    w_u16(output, result);
                }
                else
                {
                    output = r_u32(descriptor + 8u);
                    kind = r_u32(descriptor);
                    strings = r_u32(descriptor + 4u);
                    sub_800859A0(window, (sint32)kind, strings, 0xFFFFFFFFu, pool, output);
                }
                item = r_u16(r_u32(descriptor + 8u));
                if (item == 65535)
                {
                    result = r_u32(0x8014629C);
                    if (!result)
                        result = r_u8(0x80146294u + r_u32(0x80145DA4));
                    if (result != 7)
                    {
                        w_u8(0x801462A8u + effective, item_index);
                        return result;
                    }
                    item_index = (sint32)r_u8(0x801462A8u + effective) + 1;
                    goto next_descriptor;
                }
                sub_800861AC(item, 1);
                item = r_u16(r_u32(descriptor + 8u));
                used = sub_800862DC(item, 1);
                base = r_u32(0x80146454);
                pool += 44u * used;
                if (pool >= base + 15400u)
                    sub_800DDC34(1, 0, 0x8013DD84, 4789);
            }
            ++item_index;
next_descriptor:
            descriptor += 12u;
        } while (item_index < r_u8(0x801462A8u + effective));
    }
    callback = r_u32(0x80146354u + (effective << 2));
    if (callback)
        sf_menu_command_native(callback);
    menu = r_u32(0x8014629C);
    if (!menu)
        return 0;
    selection = r_u32(0x80145DA4);
    callback = r_u32(0x8013DD44u + (menu << 2));
    return sf_menu_selection_native(callback, selection, callback);
}
