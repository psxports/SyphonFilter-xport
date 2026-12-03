#include "batch.h"

uint32 sub_8002A254(void)
{
    FUNCTION_MARKER(0x8002A254u, "SCUS_942.40");
    sub_8003B030();
    sub_800CA750();
    sub_80016094();
    sub_80016568(0x801194B0u);
    w_u8(0x80116925u, 1u);
    return 1u;
}

uint32 sub_8002A2A0(uint32 resource, sint32 delay, uint32 first, uint32 last)
{
    FUNCTION_MARKER(0x8002A2A0u, "SCUS_942.40");
    uint32 active;
    sprintfPSX(0x801194B0u, 0x80115E6Cu, resource);
    active = r_u32(0x80115E80u);
    w_u16(0x80119536u, 40u);
    w_u16(0x80119530u, 320u);
    w_u16(0x80119532u, 240u);
    w_u16(0x80119534u, 0u);
    w_u8(0x80119539u, (uint32)delay);
    w_u32(0x8011953Cu, last);
    w_u32(0x80119540u, first);
    w_u8(0x80119538u, 1u);
    w_u8(0x80116925u, 0u);
    if (active)
    {
        uint32 flags;
        sub_8002FA48(0u);
        w_u32(0x8013D44Cu, 827u);
        sub_80018994((sint32)0x8013C730u, 1, 8, 0);
        w_u8(0x80115E8Cu, 0u);
        sub_800183D4(0x8013C730u, 0u);
        flags = r_u16(0x8012D97Au);
        active = r_u32(0x80115E80u);
        w_u16(0x8012D97Au, flags & 0xFFFEu);
        if (active)
            sub_800DDC34(1, 0u, 0x80010F18u, 384);
    }
    return (uint32)sub_80015CF0(0x80115E74u, 14, (sint32)0x8002A254u);
}
