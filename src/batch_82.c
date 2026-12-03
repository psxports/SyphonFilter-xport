#include "game_draft.h"

/* original sha256: 78ddae615236f314d0b857f8c2d45513b5a46595e1c98e8cb453ebf1d04a8ad1 */
uint32 sub_8002BCC4(sint32 mode, uint32 previous_result)
{
    uint32 index = 0, offset = 0;
    FUNCTION_MARKER(0x8002BCC4, "SCUS_942.40");
    if ((sint32)previous_result <= 0)
        return previous_result;
    do
    {
        uint32 row = r_u32(0x80115CCC) + offset;
        uint32 actor = r_u32(row + 52);
        uint16 type_bits = 666;
        if (index != 666)
        {
            uint32 type_index = r_u32(row);
            uint32 types = r_u32(0x80116B98);
            type_bits = r_u16(types + type_index * 20u);
        }
        if (actor != 0)
        {
            uint32 health = r_u32(actor + 24);
            if (r_s16(health + 8) > 0 && r_u8(actor + 34) == 4)
            {
                sint16 kind = type_bits;
                if (kind != 20 && kind != 40 && kind != 109 && kind != 52)
                    sub_8002BA08(actor, mode);
            }
        }
        {
            sint32 count = r_s32(0x80116A5C);
            index += 1;
            offset += 76;
            if ((sint32)index >= count)
                return 0;
        }
    } while (1);
}
