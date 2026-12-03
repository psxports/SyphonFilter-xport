#include "batch.h"

/* full SUBWAY2 originals and audit: subway2-controller-entry-audit.json */
static uint32 sub_80146C70(uint32 pending)
{
    FUNCTION_MARKER(0x80146C70, "FULL.SUBWAY2.OVL");
    if (pending == 0)
    {
        uint32 controller = r_u32(0x8011699C);
        if (controller != 0 && (r_u32(controller + 16) & 2) != 0)
        {
            sub_8006C620(231, 0, 1);
            return 1;
        }
    }
    if (r_u8(0x80116B24) != 0)
        sub_8008B974();
    else
    {
        sub_80085D04(r_u32(0x80147888), 0);
        sub_80091B9C(1, 122, 1);
    }
    return 0;
}

static uint32 sub_80146C68(void)
{
    FUNCTION_MARKER(0x80146C68, "FULL.SUBWAY2.OVL");
    return sub_80146C70(r_u8(0x80116B24));
}

const SF_SUBWAY2_BATCH_264 sf_subway2_batch_264 =
{
    sub_80146C68, sub_80146C70
};
