#include "game_draft.h"
#include "batch.h"

sint32 sub_80015CD0(void)
{
    FUNCTION_MARKER(0x80015CD0u, "SCUS_942.40");
    w_u8(0x801169F0u, 1u);
    return 1;
}

sint32 sub_80015CE0(void)
{
    FUNCTION_MARKER(0x80015CE0u, "SCUS_942.40");
    w_u8(0x80116940u, 1u);
    return 1;
}

void sub_80017FF0(uint32 value)
{
    FUNCTION_MARKER(0x80017FF0u, "SCUS_942.40");
    w_u16(0x80116B00u, (uint16)value);
}
