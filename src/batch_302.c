#include "batch.h"

uint32 sub_80142950(void)
{
    uint32 frame, deadline;
    FUNCTION_MARKER(0x80142950, "FULL.MENU.OVL");
    frame = r_u32(0x801169A4);
    deadline = r_u32(0x80146290);
    return sub_80142960(frame, deadline);
}

uint32 sub_80142960(uint32 frame, uint32 deadline)
{
    uint32 pad, menu, selection, callback, direction = 0, handled;
    uint32 state_address, screen_address, index, entry, entry_menu;
    uint16 held, previous, pressed, counter, delay, ramp, screen;
    sint32 state, increment;
    FUNCTION_MARKER(0x80142960, "FULL.MENU.OVL");
    if (frame < deadline)
        return 1;
    sf_controller_record_native(&pad, 0);
    if (r_u8(pad) == 255)
    {
        if (r_u16(0x801463FC) == 65535)
            return 65535;
        selection = r_u32(0x80145D5C);
        w_u16(0x801463FC, 65535);
        return sub_8013F188(selection, 0, 0, 0);
    }
    frame = r_u32(0x801169A4);
    deadline = r_u32(0x80146290);
    held = r_u16(pad + 4u);
    if (frame == deadline)
    {
        w_u16(0x801463FC, held);
        return deadline;
    }
    previous = r_u16(0x801463FC);
    pressed = previous & held ? 0 : held & ~previous;
    if ((pressed & 0x800u) || ((pressed & 16u) && !r_u8(0x801462A0)))
        return sub_80145418();
    if (pressed & 0x4000u)
        direction = 4;
    if (pressed & 0x1000u)
        direction = direction == 4 ? 0 : 3;
    if (!direction)
    {
        if (pressed & 0x8000u)
            direction = 1;
        if (pressed & 0x2000u)
            direction = direction == 1 ? 0 : 2;
    }
    if (pressed)
    {
        menu = r_u32(0x8014629C);
        handled = 0;
        if (menu == 11 && direction - 3u < 2u)
            sub_8013F020();
        if (direction == 4)
        {
            menu = r_u32(0x8014629C);
            selection = r_u32(0x80145DA4);
            callback = r_u32(0x8013DD44u + (menu << 2));
            sf_menu_selection_native(callback, selection + 1u, callback);
        }
        if (direction == 3)
        {
            menu = r_u32(0x8014629C);
            selection = r_u32(0x80145DA4);
            callback = r_u32(0x8013DD44u + (menu << 2));
            sf_menu_selection_native(callback, selection - 1u, callback);
        }
        menu = r_u32(0x8014629C);
        switch (menu)
        {
        case 1:
            if (direction == 2)
                handled = sub_80141590();
            if (direction == 1)
                handled = sub_801414A0();
            break;
        case 3:
            if (direction == 2)
                handled = sf_menu_batch_44.sub_80141A98(r_u16(0x80146404));
            if (direction == 1)
                handled = sf_menu_batch_44.sub_80141A98(0u - (uint32)r_u16(0x80146404));
            break;
        case 5:
            if (direction == 2)
                sub_801406CC((sint32)(r_u32(0x80145DA4) + 1u));
            handled = 1;
            if (direction == 1)
                sub_801406CC((sint32)(r_u32(0x80145DA4) - 1u));
            break;
        case 12:
            if (direction)
            {
                state_address = direction <= 2 ? 0x8011658Cu : 0x8011658Eu;
                screen_address = direction <= 2 ? 0x8012C7B0u : 0x8012C7B2u;
                increment = direction == 1 || direction == 3 ? -1 : 1;
                state = r_s16(state_address);
                if ((increment < 0 && state >= -15) || (increment > 0 && state < 16))
                {
                    screen = r_u16(screen_address);
                    w_u16(state_address, state + increment);
                    w_u16(screen_address, screen + increment);
                }
                sub_8006BC98(5, 2, 0, 0);
            }
            handled = 1;
            break;
        case 4:
        case 8:
        case 11:
            handled = 1;
            break;
        default:
            break;
        }
        if (!handled)
        {
            menu = r_u32(0x8014629C);
            if (!menu)
            {
                if (direction == 1)
                    sub_8013F714();
            }
            else if (direction == 2)
            {
                while (r_u8(0x801462A0))
                    sub_8013F020();
                if (r_u32(0x8014629C))
                    sub_8013EC60(0);
            }
        }
        menu = r_u32(0x8014629C);
        w_u16(0x801463FE, 0);
        if (menu == 4)
            sub_80141E88(pressed);
        else if (!direction)
        {
            if (pressed & 16u)
            {
                if (menu == 11)
                    sub_8014057C(r_u32(0x80145DA4) - 1u);
                else
                    sub_8013F020();
            }
            menu = r_u32(0x8014629C);
            callback = r_u32(0x801462ECu + (menu << 2));
            if (callback && (pressed & 64u))
            {
                held |= 0x800u;
                sf_menu_command_native(callback);
            }
        }
    }
    if (!(held & 0xF000u))
    {
        w_u16(0x801463FC, held);
        w_u32(0x801463F8, 0);
        w_u16(0x80146400, 0);
    }
    else if (!r_u16(0x801463FC) && r_u32(0x801463F8) != direction)
    {
        menu = r_u32(0x8014629C);
        w_u16(0x801463FC, held);
        w_u16(0x801463FE, 0);
        w_u16(0x80146400, 0);
        w_u16(0x80146404, 1);
        w_u32(0x801463F8, direction);
        if (menu == 12)
            delay = 1;
        else if (direction - 1u < 2u)
        {
            if (menu == 3 && r_u32(0x80145DA4) - 4u < 3u)
                delay = 1;
            else
                delay = 65535;
        }
        else
            delay = 6;
        w_u16(0x80146402, delay);
    }
    else
    {
        counter = r_u16(0x801463FE);
        delay = r_u16(0x80146402);
        w_u16(0x801463FC, held);
        ++counter;
        w_u16(0x801463FE, counter);
        if (delay < counter)
        {
            menu = r_u32(0x8014629C);
            w_u16(0x801463FE, 0);
            if (menu == 3 && r_u32(0x80145DA4) - 4u < 3u)
                w_u16(0x80146400, r_u16(0x80146400) + 1u);
            w_u16(0x801463FC, r_u16(0x801463FC) & 0xFFFu);
        }
        ramp = r_u16(0x80146400);
        if (ramp >= 5)
        {
            delay = r_u16(0x80146402);
            if (delay)
            {
                w_u16(0x80146400, 0);
                w_u16(0x80146402, delay - 1u);
            }
            else
                w_u16(0x80146404, (ramp >> 4) + 2u);
        }
    }
    for (index = 0; index < 4; ++index)
    {
        entry = 0x801463BCu + 4u * index;
        entry_menu = r_u8(entry);
        menu = r_u32(0x8014629C);
        if (menu == entry_menu)
        {
            selection = r_u8(entry + 1u);
            if (r_u32(0x80145DA4) == selection && held == r_u16(entry + 2u))
            {
                callback = r_u32(0x801462ECu + (menu << 2));
                sf_menu_command_native(callback);
                sub_80142790(index);
            }
        }
    }
    return 0;
}
