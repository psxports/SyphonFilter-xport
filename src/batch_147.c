#include "batch.h"

sint32 sub_8008E3F0(uint32 actor)
{
    uint32 sound;
    FUNCTION_MARKER(0x8008E3F0, "SCUS_942.40");
    if (r_u8(actor) & 64)
    {
        if (r_u8(actor + 1) & 128)
        {
            if (r_s16(0x80130C88) == 8)
            {
                sub_8006BC98(0, 19, actor, 0);
                sound = 21;
            }
            else
            {
                sub_8006BC98(0, 8, actor, 0);
                sound = 9;
            }
        }
        else if (r_s16(0x80130C88) == 8)
        {
            sub_8006BC98(0, 30, actor, 0);
            sound = 21;
        }
        else
        {
            sub_8006BC98(0, 27, actor, 0);
            sound = 28;
        }
    }
    else if (r_u8(actor + 1) & 128)
        sound = r_s16(0x80130C88) == 5 ? 27 : 19;
    else
        sound = 30;
    return sub_8006BC98(0, sound, actor, 0);
}

sint32 sub_8008E51C(uint32 actor)
{
    uint32 sound;
    FUNCTION_MARKER(0x8008E51C, "SCUS_942.40");
    if (!(r_u8(actor) & 64))
        return 0;
    if (r_u8(actor + 1) & 128)
    {
        if (r_s16(0x80130C88) == 8)
            return sub_8006BE10(0, 21);
        sub_8006BE10(0, 9);
        sound = 6;
    }
    else
    {
        if (r_s16(0x80130C88) == 8)
            return sub_8006BE10(0, 21);
        sub_8006BE10(0, 28);
        sound = 29;
    }
    return sub_8006BC98(0, sound, actor, 0);
}
