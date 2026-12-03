#include "game_draft.h"
#include "batch.h"

sint32 sub_80027DA4(void)
{
    FUNCTION_MARKER(0x80027DA4, "SCUS_942.40");
    return sub_8006CB54(0x8010B58C);
}

sint32 sub_800DC6E0(uint32 model, uint32 reference)
{
    FUNCTION_MARKER(0x800DC6E0, "SCUS_942.40");
    return sub_800DC0B8(model, reference, 0x8010E1EC);
}

sint32 sub_800DC708(uint32 model, uint32 reference)
{
    FUNCTION_MARKER(0x800DC708, "SCUS_942.40");
    return sub_800DC40C(model, reference, 0x8010E1EC);
}

uint32 sub_80149300(void)
{
    FUNCTION_MARKER(0x80149300, "FULL.TITLE.OVL");
    return sub_80016568(0x8014A768);
}
