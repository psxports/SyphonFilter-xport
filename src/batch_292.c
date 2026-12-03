#include "batch.h"

uint32 sub_801414A0(void)
{
    FUNCTION_MARKER(0x801414A0, "FULL.MENU.OVL");
    return sub_801414A8(r_u32(0x80145DA4));
}

uint32 sub_801414A8(uint32 selection)
{
    uint32 owner = 0x80145E9Cu + 12u * selection;
    FUNCTION_MARKER(0x801414A8, "FULL.MENU.OVL");
    if (r_u32(owner) != 3)
        return 0;
    sf_menu_batch_41.sub_8013F298(owner, 1, 1);
    sub_8006BC98(5, 2, 0, 0);
    switch (r_u32(0x80145DA4))
    {
    case 4:
        sub_8005A67C(0);
        break;
    case 7:
        w_u8(0x80115C8A, 0);
        break;
    case 9:
        w_u32(0x801164B4, 1);
        break;
    case 10:
        sub_8005ABC8(1);
        break;
    case 11:
        w_u32(0x80115FF0, 1);
        break;
    default:
        break;
    }
    return 1;
}

uint32 sub_80141590(void)
{
    FUNCTION_MARKER(0x80141590, "FULL.MENU.OVL");
    return sub_80141598(r_u32(0x80145DA4));
}

uint32 sub_80141598(uint32 selection)
{
    uint32 owner = 0x80145E9Cu + 12u * selection;
    FUNCTION_MARKER(0x80141598, "FULL.MENU.OVL");
    if (r_u32(owner) != 3)
        return 0;
    sf_menu_batch_41.sub_8013F298(owner, 0, 1);
    sub_8006BC98(5, 2, 0, 0);
    switch (r_u32(0x80145DA4))
    {
    case 4:
        sub_8005A67C(1);
        break;
    case 7:
        w_u8(0x80115C8A, 1);
        break;
    case 9:
        w_u32(0x801164B4, 0);
        break;
    case 10:
        sub_8005ABC8(0);
        break;
    case 11:
        w_u32(0x80115FF0, 0);
        break;
    default:
        break;
    }
    return 1;
}
