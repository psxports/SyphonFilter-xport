#include "game_draft.h"

sint32 sub_80149880(void)
{
    FUNCTION_MARKER(0x80149880u, "FULL.TITLE.OVL");
    uint32 pad_address, held, previous, edges, callback, state, selection;
    uint8 expected;
    uint32 result;

    sf_controller_record_native(&pad_address, 0u);
    held = r_u16(pad_address + 4u);
    expected = r_u8(0x8014A8FCu);
    state = r_u32(0x8014A8B0u);
    if (state == expected)
    {
        expected = r_u8(0x8014A8FDu);
        selection = r_u32(0x8014A8F0u);
        if (selection == expected && held == r_u16(0x8014A8FEu) && r_u32(0x8014A924u) != held)
            sub_80149830(0u);
    }
    previous = r_u32(0x8014A924u);
    w_u32(0x8014A924u, held);
    edges = held & ~previous;
    if (r_u8(pad_address) == 255u || edges == 0u)
        return 255;

    state = r_u32(0x8014A8B0u);
    callback = r_u32(0x80146C24u + (state << 2));
    if (callback != 0u && (edges & 0x40u) != 0u)
        return (sint32)sf_title_confirm_dispatch_native(callback);

    state = r_u32(0x8014A8B0u);
    callback = r_u32(0x80146C40u + (state << 2));
    if (callback != 0u)
    {
        if ((edges & 0x6000u) != 0u)
        {
            state = r_u32(0x8014A8B0u);
            selection = r_u32(0x8014A8F0u);
            callback = r_u32(0x80146C40u + (state << 2));
            sf_title_selection_dispatch_native(callback, selection + 1u);
        }
        if ((edges & 0x9000u) != 0u)
        {
            state = r_u32(0x8014A8B0u);
            selection = r_u32(0x8014A8F0u);
            callback = r_u32(0x80146C40u + (state << 2));
            sf_title_selection_dispatch_native(callback, selection - 1u);
        }
    }
    if (r_u32(0x8014A8B0u) != 4u)
        return 4;
    result = edges & 0x10u;
    if (result != 0u)
    {
        sub_8006BC98(5, 0u, 0, 0u);
        result = sub_8014785C();
    }
    return (sint32)result;
}
