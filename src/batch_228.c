#include "game_draft.h"
#include "batch.h"

void sub_80017E60(void)
{
    FUNCTION_MARKER(0x80017E60u, "SCUS_942.40");
    sub_8008BCAC(0u);
    if (r_u8(0x80116A91u) != 0u)
    {
        w_u8(0x80116A91u, 0u);
        sub_80016834(0x80017E18u, 40, 0u, 0u);
    }
}
