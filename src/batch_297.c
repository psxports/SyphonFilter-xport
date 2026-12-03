#include "batch.h"

static uint32 sf_menu_recon_index(uint32 record)
{
    uint32 delta = record - 0x8014640Au;
    return (uint32)((sint32)((uint32)((sint32)delta >> 1) + (delta >> 31)) >> 1);
}

static uint32 sf_menu_recon_descriptor(uint32 selection)
{
    sint32 level;
    uint32 index;
    if (!selection)
        return 0x801460DCu;
    level = r_s16(0x80130C88);
    index = sf_menu_recon_index(r_u32(0x80145DB4u + 12u * selection));
    return r_u32(0x801460E0u + ((uint32)level << 2)) + (index << 2);
}

uint32 sub_801407D8(uint32 selection)
{
    FUNCTION_MARKER(0x801407D8, "FULL.MENU.OVL");
    return sub_801407E0(selection, r_s16(0x80145DAA));
}

uint32 sub_801407E0(uint32 selection, sint32 state)
{
    uint32 previous, current, descriptor, group, actor, index, bits;
    uint32 owner, packets, node, text, count, entry, offset, center;
    uint16 item;
    sint32 x, y;
    FUNCTION_MARKER(0x801407E0, "FULL.MENU.OVL");
    if (!state)
        return sub_80082724();
    if (!r_u8(0x801462AF))
        return 127;
    previous = r_u32(0x80145DA4);
    if (selection == 127)
    {
        sub_801407D8(0);
        sub_801402CC(127);
        packets = r_u32(0x80146484);
        w_u32(packets + 12u, 0x285CFFFFu);
        return packets;
    }
    sub_801402CC(selection);
    current = r_u32(0x80145DA4);
    descriptor = sf_menu_recon_descriptor(current);
    group = r_u8(descriptor + 1u);
    if (group != 255)
    {
        current = r_u32(0x80145DA4);
        if (!current)
            goto activate_map;
        actor = r_u32(0x8011699C);
        if (!actor)
            goto unknown_map;
        index = sf_menu_recon_index(r_u32(0x80145DB4u + 12u * current));
        bits = r_u32(actor + 28u);
        if (bits & (1u << (index & 31u)))
            goto activate_map;
    }
    else
        actor = r_u32(0x8011699C);
    if (!actor)
        goto unknown_map;
    index = sf_menu_recon_index(r_u32(0x80145DB4u + 12u * previous));
    bits = r_u32(actor + 28u);
    group = 255;
    if (bits & (1u << (index & 31u)))
    {
        if (previous)
            descriptor = r_u32(0x801460E0u + ((uint32)r_s16(0x80130C88) << 2)) + (index << 2);
        else
            descriptor = 0x801460DCu;
        group = r_u8(descriptor + 1u);
    }
    goto update_notice;

unknown_map:
    group = 255;
update_notice:
    item = r_u16(0x8014644E);
    if (item == 65535)
    {
        packets = r_u32(0x80146454);
        current = r_u32(0x80145DA4);
        if (!current)
        {
            text = r_u32(0x80145D80);
            y = -17;
        }
        else
        {
            text = r_u32(0x80145D84);
            y = -13;
        }
        w_u16(0x8014644E, sub_80085E04(text, packets + 14124u, -57, y));
        item = r_u16(0x8014644E);
        if (item != 65535)
        {
            sub_8008616C(item, 8192);
            sub_80086254(r_u16(0x8014644E), 0);
            sub_80086E44(r_u16(0x8014644E), 240, 180, 180);
        }
    }
    else
    {
        if (previous && r_u32(0x80145DA4))
            goto group_ready;
        current = r_u32(0x80145DA4);
        text = r_u32(current ? 0x80145D84 : 0x80145D80);
        w_u16(0x8014644E, sub_80086EA0(item, text));
    }
    goto group_ready;

activate_map:
    sub_80141014();
    offset = 44u * group;
    owner = r_u32(0x80116998);
    packets = r_u32(0x801464B4);
    node = sub_800DE5E0(owner + 144u, packets + offset);
    packets = r_u32(0x801464B4);
    w_u32(packets + offset + 40u, node);
    item = r_u16(0x8014644E);
    if (item != 65535)
    {
        sub_80086018(item);
        w_u16(0x8014644E, 65535);
    }

group_ready:
    if (group == 255)
        return 255;
    count = r_u8(0x801462AF);
    if (!count)
        return 0;
    entry = 0;
    offset = 0;
    do
    {
        if (r_s32(0x80145DACu + 12u * entry) > 0)
        {
            descriptor = sf_menu_recon_descriptor(entry);
            if (r_u8(descriptor + 1u) == group)
            {
                x = r_s8(descriptor + 2u);
                y = r_s8(descriptor + 3u);
                center = ((uint32)(x - 57) & 65535u) | ((uint32)(y - 5) << 16);
                if (entry)
                {
                    actor = r_u32(0x8011699C);
                    if (actor)
                    {
                        index = sf_menu_recon_index(r_u32(0x80145DB4u + 12u * entry));
                        bits = r_u32(actor + 28u);
                        if (bits & (1u << (index & 31u)))
                        {
                            current = r_u32(0x80145DA4);
                            packets = r_u32(0x80146488);
                            if (current == entry)
                                w_u32(packets + offset - 68u, 0);
                            else
                            {
                                w_u32(packets + offset - 60u, 0x28C08000u);
                                w_u32(packets + offset - 68u, 1);
                            }
                            packets = r_u32(0x80146488);
                            sub_8003B138(packets + offset - 72u, (sint32)center, 1, 1);
                            packets = r_u32(0x80146488);
                            sub_8003B138(packets + offset - 36u, (sint32)center, 2, 2);
                            goto next_entry;
                        }
                    }
                }
                packets = r_u32(0x80146484);
                if (!r_u32(packets))
                {
                    sub_800C7BB0(r_u32(0x80116998), packets);
                    packets = r_u32(0x80146484);
                    owner = r_u32(0x80116998);
                    sub_800C7BB0(owner, packets + 36u);
                }
            }
        }
next_entry:
        offset += 72u;
        count = r_u8(0x801462AF);
        ++entry;
    } while (entry < count);
    return 0;
}
