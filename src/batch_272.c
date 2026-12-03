#include "batch.h"

/* main originals and audit: mission-transition-owners-audit.json */
uint32 sub_80016BFC(void)
{
    FUNCTION_MARKER(0x80016BFC, "SCUS_942.40");
    sub_800D85BC(2, 0, 0);
    sub_80084698(0);
    if (r_s16(0x80130C88) < 19)
    {
        uint32 player = r_u32(0x80116B9C);
        uint32 state = r_u32(player + 24);
        uint16 next;
        if (r_s16(state + 8) <= 0)
        {
            uint32 saved = r_u32(0x801169CC);
            w_u16(state + 8, saved);
            state = r_u32(player + 24);
            saved = r_u32(0x80116A0C);
            w_u16(state + 6, saved);
        }
        next = r_u16(0x80130C88) + 1;
        w_u16(0x80130C88, next);
        sub_80014D24((sint16)next);
        sub_80092590();
        return sub_80016128();
    }
    sub_80016F90(3);
    sub_8003B030();
    sub_800CCABC();
    return sub_80016184(5);
}
