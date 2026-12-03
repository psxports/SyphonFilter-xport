#include "game_draft.h"
#include "batch.h"

uint32 sub_8003C8C4(void)
{
    uint32 visible;
    FUNCTION_MARKER(0x8003C8C4u, "SCUS_942.40");
    visible = r_u8(0x80115F17u);
    if (visible != 0u)
    {
        w_u8(0x80115F17u, 0u);
        return sub_8003C718();
    }
    return visible;
}

uint32 sub_8003CA38(void)
{
    uint32 visible;
    FUNCTION_MARKER(0x8003CA38u, "SCUS_942.40");
    visible = r_u8(0x80115F17u);
    if (visible == 0u)
    {
        w_u8(0x80115F17u, 1u);
        return (uint32)sub_8003C8F0();
    }
    return visible;
}

uint32 sub_8003CA68(void)
{
    FUNCTION_MARKER(0x8003CA68u, "SCUS_942.40");
    return r_u8(0x80115F17u);
}
