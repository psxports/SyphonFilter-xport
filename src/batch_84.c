#include "game_draft.h"

/* original sha256: d705fb783991a68db49e55e3cd6ae65379ea4e99b12825468b0b399c035d0b4e */
uint32 sub_8002DD98(sint32 sound)
{
    FUNCTION_MARKER(0x8002DD98, "SCUS_942.40");
    return sub_8006BE10(1, sound);
}

/* original sha256: 978bf97f0f0d1c3b9c4e033540fcd13810b28411953e1ad0ad2eb6d40bf06123 */
uint32 sub_8002DDBC(uint32 actor)
{
    sint16 handle;
    uint32 shifted;
    FUNCTION_MARKER(0x8002DDBC, "SCUS_942.40");
    handle = sub_8006BC98(1, 24, (sint32)actor, 0);
    shifted = (uint32)handle << 16;
    return sub_80016834(0x8002DD98, 10, (uint32)handle, shifted);
}
