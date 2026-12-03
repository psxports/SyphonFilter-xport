#include "game_draft.h"

uint32 sub_80149558(void)
{
    FUNCTION_MARKER(0x80149558u, "FULL.TITLE.OVL");
    uint32 used = 0u;
    uint32 state = r_u32(0x8014A8B0u);
    uint32 entry = r_u32(0x8014A8D0u + (state << 2));
    uint32 index, callback, result;
    uint8 group;

    sub_801473A4(0, 0, 0, 0);
    for (index = 8u; index != 0u; --index)
        w_u16(0x8014B458u + (index - 1u) * 2u, 0xFFFFu);
    group = r_u8(0x8014A810u);
    if (group != 255u)
    {
        sub_80084DD0(group, 110u, 130u, 200u);
        if (entry != 0u)
        {
            state = r_u32(0x8014A8B0u);
            group = r_u8(0x8014A810u);
            sub_80084CC0(group, state == 0u);
            index = 0u;
            state = r_u32(0x8014A8B0u);
            if (r_s32(0x8014A8B4u + (state << 2)) > 0)
            {
                do
                {
                    uint32 kind = r_u32(entry);
                    if (kind != 0u)
                    {
                        uint32 packet, output;
                        if (kind == 1u)
                        {
                            uint32 strings = r_u32(entry + 4u);
                            uint32 text = r_u32(strings);
                            sint32 item;
                            packet = r_u32(0x8014B5A0u) + used * 44u;
                            group = r_u8(0x8014A810u);
                            item = sub_8008582C(group, text, 0xFFFFFFFFu, packet);
                            output = r_u32(entry + 8u);
                            w_u16(output, item);
                        }
                        else
                        {
                            uint32 strings;
                            packet = r_u32(0x8014B5A0u) + used * 44u;
                            group = r_u8(0x8014A810u);
                            output = r_u32(entry + 8u);
                            kind = r_u32(entry);
                            strings = r_u32(entry + 4u);
                            sub_800859A0(group, kind, strings, 0xFFFFFFFFu, packet, output);
                        }
                        output = r_u32(entry + 8u);
                        if (r_u16(output) == 0xFFFFu)
                            sub_800DDC34(1, 0u, 0x80146D04u, 2410);
                        output = r_u32(entry + 8u);
                        used += sub_800862DC(r_u16(output), 1);
                        if (r_u32(0x8014A8B0u) == 4u)
                        {
                            if (index == 0u)
                                sub_80084CC0(r_u8(0x8014A810u), -1);
                            else if (index == 5u)
                                sub_80084CC0(r_u8(0x8014A810u), 0);
                        }
                    }
                    ++index;
                    state = r_u32(0x8014A8B0u);
                    entry += 12u;
                } while ((sint32)index < r_s32(0x8014A8B4u + (state << 2)));
            }
        }
    }
    state = r_u32(0x8014A8B0u);
    callback = r_u32(0x80146C5Cu + (state << 2));
    if (callback != 0u)
        sf_title_init_dispatch_native(callback);
    state = r_u32(0x8014A8B0u);
    result = r_u32(0x80146C40u + (state << 2));
    if (result != 0u)
    {
        uint32 selection = r_u32(0x8014A8F0u);
        result = sf_title_selection_dispatch_native(result, selection);
    }
    w_u32(0x8014B468u, 0u);
    return result;
}
