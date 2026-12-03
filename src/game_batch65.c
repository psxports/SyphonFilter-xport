#include "game_draft.h"

sint32 sub_80149CF4(void)
{
    uint32 state, index, level, callback, timestamp;
    sint32 mode, result;
    FUNCTION_MARKER(0x80149CF4u, "FULL.TITLE.OVL");
    sub_8003B1FC();
    state = r_u32(0x8014A8B0u);
    if (state >= 8u)
    {
        result = r_s32(0x80116984u);
        if (result)
            return result;
        for (index = 0u; index < 4u; ++index)
            sub_800C7B68(r_u32(0x80116964u), 0x8014B4F0u + 44u * index);
        sub_80016094();
        mode = r_s32(0x8014A8B0u);
        if (mode == 9)
            return sub_800932DC();
        if (mode < 10)
        {
            result = 8;
            if (mode == 8)
            {
                result = sub_80014D24(0u);
                w_u32(0x801163B4u, 0u);
            }
            return result;
        }
        if (mode == 11)
        {
            w_u8(0x80116AF0u, 1u);
            sub_800D85BC(4, 0u, 0u);
            index = r_u32(0x80116B8Cu);
            level = r_u32(0x80115E34u + (index << 2));
            w_u32(0x80116B8Cu, index + 1u);
            sub_80014D24(level);
            if (r_u32(0x80116B8Cu) == 2u)
                w_u32(0x80116B8Cu, 0u);
            return 2;
        }
        return 11;
    }
    if (state == 7u)
    {
        sub_80147924();
        sub_80148474();
        timestamp = r_u32(0x801169A4u);
        w_u32(0x8014A840u, 1u);
        sub_8014775C(timestamp < 40u ? 3u : 0u);
    }
    if (r_u32(0x8014B468u))
        sub_80149558();
    else
    {
        state = r_u32(0x8014A8B0u);
        callback = r_u32(0x80146C78u + (state << 2));
        if (callback)
            sf_title_frame_dispatch_native(callback);
        if (r_u32(0x8014A8B0u) >= 7u)
            return 0;
        sub_80149880();
        if (r_u32(0x8014A8B0u) >= 7u)
            return 0;
    }
    if (r_u32(0x8014A8B0u) == 3u)
    {
        uint32 active = r_u8(0x80141A20u);
        if (active)
            return active;
        return sub_80148B1C();
    }
    /* host save/load completes at the selected action, without card polling */
    if (r_u32(0x8014B250u) || r_u32(0x8014B254u))
        sub_8014748C();
    return sub_80086830();
}
