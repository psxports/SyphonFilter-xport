#include "game_draft.h"

static uint32 sub_80144004(void)
{
    uint32 entry = 0x80145DB8, handle = 0x8014640A;
    uint32 state, initial_state, index, bit, table, value, headers, product;
    sint32 count;
    FUNCTION_MARKER(0x80144004, "FULL.MENU.OVL");
    w_u32(0x80145DAC, 1);
    w_u32(0x80145DB4, 0x80146408);
    state = r_u32(0x8011699C);
    w_u32(0x80145DB0, 0x80145D6C);
    count = r_s32(state);
    if (count > 0)
    {
        index = 0;
        do
        {
            bit = 1u << (index & 31);
            if (state != 0 && (r_u32(state + 24) & bit) != 0 &&
                (r_u32(state + 16) & bit) == 0 && (r_u32(state + 20) & bit) == 0)
            {
                table = r_u32(state + 4);
                value = r_u32(table + 4 * index);
                w_u32(0x80146184 + 8 * index, value);
                w_u32(entry, 2);
                w_u32(entry + 8, handle);
                handle += 4;
                w_u32(entry + 4, 0x80146180 + 8 * index);
                entry += 12;
            }
            state = r_u32(0x8011699C);
            count = r_s32(state);
            ++index;
        } while ((sint32)index < count);
    }
    state = r_u32(0x8011699C);
    count = r_s32(state);
    headers = 0;
    if (count > 0)
    {
        initial_state = state;
        index = 0;
        do
        {
            bit = 1u << (index & 31);
            if (state != 0 && (r_u32(state + 24) & bit) != 0 &&
                (r_u32(state + 16) & bit) != 0 && (r_u32(state + 20) & bit) == 0)
            {
                if (headers == 0)
                {
                    w_u32(entry, 1);
                    w_u32(entry + 8, handle);
                    handle += 2;
                    w_u32(entry + 4, 0x80145D70);
                    entry += 12;
                }
                table = r_u32(initial_state + 4);
                value = r_u32(table + 4 * index);
                ++headers;
                w_u32(0x80146184 + 8 * index, value);
                w_u32(entry, 2);
                w_u32(entry + 8, handle);
                handle += 4;
                w_u32(entry + 4, 0x80146180 + 8 * index);
                entry += 12;
            }
            state = r_u32(0x8011699C);
            count = r_s32(state);
            ++index;
        } while ((sint32)index < count);
        state = r_u32(0x8011699C);
        count = r_s32(state);
        headers = 0;
    }
    if (count > 0)
    {
        initial_state = state;
        index = 0;
        do
        {
            bit = 1u << (index & 31);
            if (state != 0 && (r_u32(state + 24) & bit) != 0 &&
                (r_u32(state + 20) & bit) != 0)
            {
                if (headers == 0)
                {
                    w_u32(entry, 1);
                    w_u32(entry + 8, handle);
                    handle += 2;
                    w_u32(entry + 4, 0x80145D74);
                    entry += 12;
                }
                table = r_u32(initial_state + 4);
                value = r_u32(table + 4 * index);
                ++headers;
                w_u32(0x80146184 + 8 * index, value);
                w_u32(entry, 2);
                w_u32(entry + 8, handle);
                handle += 4;
                w_u32(entry + 4, 0x80146180 + 8 * index);
                entry += 12;
            }
            state = r_u32(0x8011699C);
            count = r_s32(state);
            ++index;
        } while ((sint32)index < count);
    }
    product = 0xAAAAAAAB * (entry - 0x80145DAC);
    product = (sint32)product >> 2;
    w_u8(0x801462B1, product);
    return product;
}

static uint32 sub_80144340(void)
{
    uint32 entry = 0x80145DB8, handle = 0x8014640A;
    uint32 state, initial_state, index, bit, table, value, headers, product;
    sint32 count;
    FUNCTION_MARKER(0x80144340, "FULL.MENU.OVL");
    w_u32(0x80145DAC, 1);
    w_u32(0x80145DB4, 0x80146408);
    state = r_u32(0x8011699C);
    w_u32(0x80145DB0, 0x80145D78);
    count = r_s32(state + 8);
    if (count > 0)
    {
        index = 0;
        do
        {
            bit = 1u << (index & 31);
            if (state != 0 && (r_u32(state + 36) & bit) != 0 &&
                (r_u32(state + 32) & bit) == 0)
            {
                table = r_u32(state + 12);
                value = r_u32(table + 4 * index);
                w_u32(0x80146184 + 8 * index, value);
                w_u32(entry, 2);
                w_u32(entry + 8, handle);
                handle += 4;
                w_u32(entry + 4, 0x80146180 + 8 * index);
                entry += 12;
            }
            state = r_u32(0x8011699C);
            count = r_s32(state + 8);
            ++index;
        } while ((sint32)index < count);
    }
    state = r_u32(0x8011699C);
    count = r_s32(state + 8);
    headers = 0;
    if (count > 0)
    {
        initial_state = state;
        index = 0;
        do
        {
            bit = 1u << (index & 31);
            if (state != 0 && (r_u32(state + 36) & bit) != 0 &&
                (r_u32(state + 32) & bit) != 0)
            {
                if (headers == 0)
                {
                    w_u32(entry, 1);
                    w_u32(entry + 8, handle);
                    handle += 2;
                    w_u32(entry + 4, 0x80145D7C);
                    entry += 12;
                }
                table = r_u32(initial_state + 12);
                value = r_u32(table + 4 * index);
                ++headers;
                w_u32(0x80146184 + 8 * index, value);
                w_u32(entry, 2);
                w_u32(entry + 8, handle);
                handle += 4;
                w_u32(entry + 4, 0x80146180 + 8 * index);
                entry += 12;
            }
            state = r_u32(0x8011699C);
            count = r_s32(state + 8);
            ++index;
        } while ((sint32)index < count);
    }
    if (entry == 0x80145DB8)
    {
        w_u32(entry, 1);
        entry += 12;
        w_u32(0x80145DBC, 0x80145D54);
        w_u32(0x80145DC0, handle);
    }
    product = 0xAAAAAAAB * (entry - 0x80145DAC);
    product = (sint32)product >> 2;
    w_u8(0x801462B2, product);
    return product;
}

uint32 sub_80144C18(void)
{
    uint32 component, step_address, target_address, current_address, packets;
    uint16 step, position, target_bits, x_bits, y_bits, width_bits, height_bits;
    sint32 half_step, target, current, difference, x, y, width, height;
    uint32 left, right, top, bottom, result;
    FUNCTION_MARKER(0x80144C18, "FULL.MENU.OVL");
    for (component = 0; component < 4; ++component)
    {
        step_address = 0x8014647C + 2 * component;
        target_address = 0x8014646C + 2 * component;
        current_address = 0x80146474 + 2 * component;
        step = r_u16(step_address);
        target = r_s16(target_address);
        half_step = (sint16)step / 2;
        current = r_s16(current_address);
        if (half_step < 0)
            half_step = -half_step;
        difference = target - current;
        if (difference < 0)
            difference = -difference;
        if (half_step < difference)
        {
            position = r_u16(current_address);
            step = r_u16(step_address);
            w_u16(current_address, position + step);
        }
        else
        {
            target_bits = r_u16(target_address);
            w_u16(step_address, 0);
            w_u16(current_address, target_bits);
        }
    }
    x_bits = r_u16(0x80146474);
    y_bits = r_u16(0x80146476);
    width_bits = r_u16(0x80146478);
    height_bits = r_u16(0x8014647A);
    packets = r_u32(0x80115F34);
    x = (sint32)(sint16)x_bits >> 6;
    y = (sint32)(sint16)y_bits >> 6;
    width = (sint32)(sint16)width_bits >> 6;
    height = (sint32)(sint16)height_bits >> 6;
    left = (uint16)x;
    right = (uint16)(x + width);
    top = (uint32)y << 16;
    bottom = (uint32)(y + height) << 16;
    result = left | top;
    w_u32(packets + 1096, result);
    w_u32(packets + 1100, right | top);
    w_u32(packets + 1104, left | bottom);
    w_u32(packets + 1108, right | bottom);
    return result;
}

const SF_MENU_BATCH_47 sf_menu_batch_47 =
{
    sub_80144004, sub_80144340
};
