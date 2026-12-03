#include "batch.h"

static uint32 sf_text_chain_handles_values(uint8 index, sint32 string_count, uint32 strings, uint32 lifetime, uint32 packets, uint32 handles, uint16 *native_handles)
{
    uint16 position[2];
    uint16 first = 0xFFFF;
    uint16 last = 0xFFFF;
    uint32 window;
    uint32 item_index = 0;
    uint32 flags;
    if (index >= 7)
        return 0xFFFF;
    window = 0x80120EF8 + 20 * index;
    sf_text_position_native(window, &position[0], &position[1]);
    while ((sint32)item_index < string_count)
    {
        uint32 text = r_u32(strings + 4 * item_index);
        uint16 item = sf_text_layout_native(window, text, lifetime, packets, &position[0], &position[1]);
        uint32 object;
        if (item == 0xFFFF)
        {
            uint32 reverse = item_index;
            while (reverse)
            {
                uint32 handle;
                uint32 released;
                --reverse;
                handle = (native_handles ? native_handles[reverse] : r_u16(handles + 2 * reverse));
                released = sub_80083584(handle);
                sub_80086050(released);
            }
            item_index = 0;
            while ((sint32)item_index < string_count)
            {
                if (native_handles)
                    native_handles[item_index] = 0xFFFF;
                else
                    w_u16(handles + 2 * item_index, 0xFFFF);
                ++item_index;
            }
            return 0xFFFF;
        }
        object = sub_80083584(item);
        if (last != 0xFFFF)
        {
            uint32 previous = sub_80083584(last);
            uint32 head;
            uint32 total;
            uint32 lines;
            w_u32(previous + 24, object);
            head = sub_80083584(first);
            total = r_u8(head + 19);
            lines = r_u8(object + 19);
            w_u8(head + 19, total + 255 + lines);
        }
        else
        {
            sub_800DE644(window + 16, 0, object);
            first = item;
        }
        if (native_handles)
            native_handles[item_index] = item;
        else if (handles)
            w_u16(handles + 2 * item_index, item);
        last = item;
        flags = r_u16(object + 12);
        ++item_index;
        packets += 44 * flags;
    }
    flags = r_u32(window);
    if (flags & 4)
    {
        sint32 left = r_s16(window + 8);
        sint32 width = r_s16(window + 12);
        uint32 tail = sub_80083584(last);
        uint32 count = r_u16(tail + 12);
        uint32 base = r_u32(tail);
        uint32 final_packet = base + 44 * count - 44;
        sint32 x = r_s16(final_packet + 4);
        uint32 glyph_width = r_u16(final_packet + 8);
        sint32 delta = left + width - (x + (sint32)glyph_width);
        sint32 center = delta / 2;
        uint32 object = sub_80083584(first);
        while (object)
        {
            sint32 offset;
            sint32 end;
            count = r_u16(object + 12);
            base = r_u32(object);
            final_packet = base + 44 * count - 44;
            offset = r_s16(object + 14);
            x = r_s16(final_packet + 4);
            flags = r_u8(object + 20);
            glyph_width = r_u16(final_packet + 8);
            end = offset + x + glyph_width;
            w_u8(object + 20, flags | 8);
            w_u16(object + 14, (uint32)(end / 2) + (uint32)center);
            sub_800835C8((sint32)object);
            object = r_u32(object + 24);
        }
    }
    flags = r_u32(window);
    if (flags & 8)
    {
        uint32 object = sub_80083584(first);
        sint32 left = r_s16(window + 8);
        sint32 width = r_s16(window + 12);
        uint32 tail = sub_80083584(last);
        sint32 offset = r_s16(tail + 14);
        sint32 delta = left + width - offset;
        while (object)
        {
            uint32 x = r_u16(object + 14);
            flags = r_u8(object + 20);
            w_u16(object + 14, x + (uint32)delta);
            w_u8(object + 20, flags | 0x40);
            sub_800835C8((sint32)object);
            object = r_u32(object + 24);
        }
    }
    return first;
}

uint32 sub_800859A0(uint8 index, sint32 string_count, uint32 strings, uint32 lifetime, uint32 packets, uint32 handles)
{
    FUNCTION_MARKER(0x800859A0u, "SCUS_942.40");
    return sf_text_chain_handles_values(index, string_count, strings, lifetime, packets, handles, NULL);
}

uint32 sf_text_chain_handles_native(uint8 window, sint32 count, uint32 strings, uint32 lifetime, uint32 packets, uint16 *handles)
{
    return sf_text_chain_handles_values(window, count, strings, lifetime, packets, 0, handles);
}
