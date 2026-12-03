#include "game_draft.h"

/* original sha256: 180fb6440712141013ff2eee57a151fae1f29b7e843993d185e129dc60991c95 */
sint32 sub_8001CE5C(uint8 enabled, uint32 context, uint8 mode)
{
    uint32 selected;
    FUNCTION_MARKER(0x8001CE5C, "SCUS_942.40");
    if (sub_8001C780(6, enabled, &selected) == 1)
    {
        if (context != 0)
            w_u32(0x80119194, context);
        sub_8001B584((sint32)selected, enabled, (sint8)mode);
    }
    sub_8001C838(6, (sint8)enabled);
    return 1;
}

/* original sha256: 8098e7c07d597cafd6403488f8e483321785bdb68e691efaa5783a52a2b3858a */
uint32 sub_8001D018(uint8 enabled, uint32 context, uint8 mode)
{
    uint32 selected;
    FUNCTION_MARKER(0x8001D018, "SCUS_942.40");
    if (sub_8001C780(9, enabled, &selected) == 1)
    {
        if (context != 0)
            w_u32(0x80119194, context);
        sub_8001B584((sint32)selected, enabled, (sint8)mode);
    }
    sub_8001C838(9, (sint8)enabled);
    return 1;
}
