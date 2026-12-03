#include "game_draft.h"

sint32 sub_8013E83C(void);
void sub_8013E9D0(sint32 enabled);
uint32 sub_8013EC6C(uint32 source);



uint32 sub_800834D8(void)
{
    FUNCTION_MARKER(0x800834D8u, "SCUS_942.40");
    uint32 flag = sub_80016160() & 0xFFu;
    uint32 current = r_u32(0x801169A4u);
    uint32 cached = r_u32(0x80116828);

    if (!((current + 1u < cached && flag == 0u) || cached < current))
        return 0xFFFFFFFFu;
    /* the less-than branch reloads the cached value before cancellation */
    if (!(current + 1u < cached && flag == 0u))
        cached = r_u32(0x80116828);
    if (cached != 0xFFFFFFFFu)
        sub_800C8A9C((sint32)0x80086830u, 0, 0);
    sub_80015364(0x1Fu, 4u, 65534, 65534, 0, 0, 0, 0);
    current = r_u32(0x801169A4u) + 1u;
    w_u32(0x80116828, current);
    return current;
}

uint32 sub_800CA6EC(void)
{
    FUNCTION_MARKER(0x800CA6EC, "SCUS_942.40");
    uint32 callback = r_u32(0x801164E0);
    if (!callback)
        return 0;
    w_u32(0x801164E0, 0);
    return sf_draft_call(callback, 0, NULL);
}
