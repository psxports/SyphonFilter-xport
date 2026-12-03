#include "game_draft.h"

sint32 sub_80147924(void)
{
    uint32 allocation, scene, index;
    FUNCTION_MARKER(0x80147924u, "FULL.TITLE.OVL");
    sub_8003B030();
    w_u8(0x8014A810u, sub_80084998(-106, -38, 204, 79));
    w_u8(0x8014A811u, sub_80084998(0, -22, 98, 63));
    sub_800CA718();
    sub_800CA780(0xFFFFFFFFu, 51u, 0);
    w_u32(0x8014A8ECu, 0u);
    /* native save actions are synchronous and need no card-event startup */
    w_u32(0x8014A818u, 0u);
    allocation = sub_800CB118(0xF000);
    w_u32(0x8014B5A0u, allocation);
    sub_800848D4(allocation, 210);
    sub_800848D4(0x8014B088u, 10);
    sub_800C7CEC(0x8014B064u, 0xB46450, 0, 0, 0, 0);
    scene = r_u32(0x80116964u);
    uint8 flags = r_u8(0x8014B073u);
    w_u32(0x8014B068u, 1u);
    w_u8(0x8014B073u, flags | 2u);
    sub_800C7BB0((sint32)scene, 0x8014B064u);
    for (index = 0u; index < 3u; ++index)
    {
        w_u32(0x8014B244u + 8u * index, 0u);
        w_u32(0x8014B240u + 8u * index, 0u);
    }
    return 0;
}


