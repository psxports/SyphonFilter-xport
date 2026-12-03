#include "game_draft.h"
#include "batch.h"

uint32 sub_80141E88(uint16 buttons)
{
    uint32 selection;
    FUNCTION_MARKER(0x80141E88u, "FULL.MENU.OVL");
    selection = r_u32(0x80145DA4u);
    return sub_80141E90(buttons, (sint32)selection);
}

uint32 sub_80141E90(uint16 buttons, sint32 entry_selection)
{
    uint32 row, selection, result, choice, index, mapping, role, cursor;
    uint32 pointer, text, updated, state, seen, first_missing;
    uint16 handle;
    FUNCTION_MARKER(0x80141E90u, "FULL.MENU.OVL");
    row = 0x801461C0u + 12u * (uint32)entry_selection;
    if (entry_selection < 4 && (buttons & 0x10u))
        return sub_8013F020();
    selection = r_u32(0x80145DA4u);
    if (selection >= 14u)
        return selection << 2u;
    switch (selection)
    {
        case 0u:
        case 1u:
            if (buttons & 0x2000u)
            {
                if (!selection)
                    sub_800D85BC(4, 0u, 0u);
                else
                    sub_80039708(0);
                sf_menu_batch_41.sub_8013F298(row, 0u, 1u);
                result = (uint32)sub_8006BC98(5, 2u, 0, 0u);
            }
            else
            {
                result = buttons & 0x8000u;
                if (result)
                {
                    if (!selection)
                        sub_800D85BC(3, 0u, 0u);
                    else
                        sub_80039708(1);
                    sf_menu_batch_41.sub_8013F298(row, 1u, 1u);
                    result = (uint32)sub_8006BC98(5, 2u, 0, 0u);
                }
            }
            w_u32(0x801463F4u, 0u);
            return result;
        case 2u:
            w_u32(0x801463F4u, 0u);
            choice = sf_menu_batch_44.sub_80141DE0();
            if (buttons & 0x2000u)
                ++choice;
            if (buttons & 0x8000u)
                --choice;
            if (choice >= 2u)
                return 0u;
            cursor = 0x801463E0u + 9u * choice;
            for (index = 0u; index < 9u; ++index)
            {
                mapping = r_u8(cursor++);
                w_u32(0x8010BAF4u + 4u * index, mapping);
            }
            sub_80034A58();
            return sub_80144994();
        case 3u:
            return 0x80142768u;
        case 4u:
        case 5u:
        case 6u:
        case 7u:
        case 8u:
        case 9u:
        case 10u:
        case 11u:
        case 12u:
            role = r_u32(0x80145DA4u) - 4u;
            for (index = 0u; index < 8u; ++index)
            {
                if (!((uint32)buttons & (1u << index)))
                    continue;
                mapping = r_u8(0x801463D4u + index);
                if (mapping != role && mapping != 255u)
                {
                    pointer = r_u32(0x801461C8u + 12u * (mapping + 4u));
                    handle = r_u16(pointer + 2u);
                    updated = sub_80086EA0(handle, 0x8013D634u);
                    pointer = r_u32(0x801461C8u + 12u * (mapping + 4u));
                    w_u16(pointer + 2u, (uint16)updated);
                }
                for (cursor = 0x801463D4u; cursor < 0x801463DDu; ++cursor)
                {
                    if (r_u8(cursor) == role)
                        w_u8(cursor, 255u);
                }
                w_u8(0x801463D4u + index, (uint8)role);
                pointer = r_u32(row + 8u);
                text = r_u32(0x8010BB18u + 4u * index);
                handle = r_u16(pointer + 2u);
                updated = sub_80086EA0(handle, text);
                pointer = r_u32(row + 8u);
                w_u16(pointer + 2u, (uint16)updated);
                choice = sf_menu_batch_44.sub_80141DE0();
                pointer = r_u32(0x801461E0u);
                text = r_u32(0x80145D8Cu + 4u * choice);
                handle = r_u16(pointer + 2u);
                row = 0x801461D8u;
                updated = sub_80086EA0(handle, text);
                pointer = r_u32(0x801461E0u);
                w_u16(pointer + 2u, (uint16)updated);
                sub_8006BC98(5, 2u, 0, 0u);
            }
            w_u32(0x801463F4u, 0u);
            return 0u;
        case 13u:
            if (buttons & 0x40u)
            {
                state = r_u32(0x801463F4u);
                if (state == 1u)
                {
                    seen = 0u;
                    for (index = 0u; index < 9u; ++index)
                    {
                        mapping = r_u8(0x801463D4u + index);
                        if (mapping == 255u)
                            continue;
                        /* authorized sf-menu-remap-bitset-range repair */
                        if (mapping >= 32u)
                        {
                            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Invalid MENU button mapping %u: %u\n", (unsigned)index, (unsigned)mapping));
                            abort();
                        }
                        seen |= 1u << mapping;
                    }
                    for (first_missing = 0u; first_missing < 9u; ++first_missing)
                    {
                        if (!(seen & (1u << first_missing)))
                            break;
                    }
                    if (first_missing != 9u)
                        return sf_menu_batch_45.sub_80141B9C(first_missing + 4u);
                    for (index = 0u; index < 9u; ++index)
                    {
                        mapping = r_u8(0x801463D4u + index);
                        w_u32(0x8010BAF4u + 4u * index, mapping);
                    }
                    sub_80034A58();
                    return sub_8013F020();
                }
                if (!state)
                {
                    sub_80144994();
                    return sf_menu_batch_45.sub_80141B9C(2u);
                }
                if (state != 2u)
                    return 2u;
                for (index = 0u; index < 9u; ++index)
                {
                    mapping = r_u8(0x801463E0u + index);
                    w_u32(0x8010BAF4u + 4u * index, mapping);
                }
                return sub_80144994();
            }
            if (buttons & 0x2000u)
            {
                state = r_u32(0x801463F4u);
                if (!state)
                {
                    pointer = r_u32(row + 8u);
                    w_u32(0x801463F4u, 1u);
                    handle = r_u16(pointer);
                    sub_80086E44(handle, 110u, 130u, 200u);
                    handle = r_u16(r_u32(row + 8u) + 2u);
                    sub_80086E44(handle, 140u, 240u, 140u);
                    sub_8006BC98(5, 2u, 0, 0u);
                }
                else if (state == 1u)
                {
                    handle = r_u16(r_u32(row + 8u) + 2u);
                    w_u32(0x801463F4u, 2u);
                    sub_80086E44(handle, 110u, 130u, 200u);
                    handle = r_u16(r_u32(row + 8u) + 4u);
                    sub_80086E44(handle, 240u, 140u, 140u);
                    sub_8006BC98(5, 2u, 0, 0u);
                }
            }
            else if (buttons & 0x8000u)
            {
                state = r_u32(0x801463F4u);
                if (state == 1u)
                {
                    pointer = r_u32(row + 8u);
                    w_u32(0x801463F4u, 0u);
                    handle = r_u16(pointer);
                    sub_80086E44(handle, 240u, 140u, 140u);
                    handle = r_u16(r_u32(row + 8u) + 2u);
                    sub_80086E44(handle, 110u, 130u, 200u);
                    sub_8006BC98(5, 2u, 0, 0u);
                }
                else if (state == 2u)
                {
                    handle = r_u16(r_u32(row + 8u) + 2u);
                    w_u32(0x801463F4u, 1u);
                    sub_80086E44(handle, 140u, 240u, 140u);
                    handle = r_u16(r_u32(row + 8u) + 4u);
                    sub_80086E44(handle, 110u, 130u, 200u);
                    sub_8006BC98(5, 2u, 0, 0u);
                }
            }
            state = r_u32(0x801463F4u);
            pointer = r_u32(row + 8u);
            handle = r_u16(pointer + 2u * state);
            result = sub_800864F8(handle, 0);
            return sf_menu_batch_41.sub_8013EC20(result);
    }
    return selection << 2u;
}
