#include "game_draft.h"
#include "batch.h"

uint32 sub_80140E34(sint32 requested)
{
    uint32 selection, row, remaining, weapon, owner, flags, result, packets;
    uint8 ammunition, window;
    uint16 handles[2];
    FUNCTION_MARKER(0x80140E34u, "FULL.MENU.OVL");
    selection = r_u32(0x80145DA4u);
    row = r_u32(0x801464B4u) + 44u * selection;
    if (r_u32(row + 40u))
        sub_800C7B68(r_u32(0x80116998u), row);
    sub_80084C30(r_u8(0x80145DA3u));
    sf_menu_batch_42.sub_8013FE80(requested);
    sf_menu_batch_41.sub_8013E9A8(0u, 4u);
    if (requested == 127)
        return 0xFFFFFFFFu;
    remaining = r_u32(0x80145DA4u);
    weapon = 1u;
    while (remaining)
    {
        weapon = (uint32)sub_80045A84((sint32)weapon);
        --remaining;
    }
    selection = r_u32(0x80145DA4u);
    owner = r_u32(0x80116998u);
    row = r_u32(0x801464B4u) + 44u * selection;
    sub_800C7B20(owner, row);
    if (weapon != 24u)
    {
        flags = r_u32(0x8010C390u + 32u * weapon);
        ammunition = r_u8(0x8010C38Du + 32u * weapon);
        result = (flags & 7u) + 1u;
        if (!(ammunition * result))
            return result;
    }
    if (weapon == 14u)
        return 14u;
    packets = r_u32(0x80146454u) + 0x3994u;
    window = r_u8(0x80145DA3u);
    sf_text_chain_handles_native(window, 2, 0x80145D98u, 0xFFFFFFFFu, packets, handles);
    /* authorized sf-menu-ammo-invalid-window-output repair */
    if (window >= 7u)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: MENU ammo text window %u produced no handles\n", (unsigned)window));
        abort();
    }
    return (uint32)sub_80047D34(handles[1], (sint32)weapon);
}
