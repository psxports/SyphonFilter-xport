#include "game_draft.h"

uint32 sub_8008C720(void)
{
    uint32 result = r_u32(0x8011683C);
    uint32 index = 0, offset = 0, table, type_index, types;
    sint32 identity, type;
    uint16 handle;
    FUNCTION_MARKER(0x8008C720, "SCUS_942.40");
    if ((sint32)result > 0)
    {
        do
        {
            identity = r_s16(0x8012175A + offset);
            if (identity == 666)
                type = 666;
            else
            {
                table = r_u32(0x80115CCC);
                type_index = r_u32(table + (uint32)identity * 76);
                types = r_u32(0x80116B98);
                type = r_s16(types + type_index * 20);
            }
            if (type == 79 || type == 120 || type == 87 ||
                (uint32)type - 121 < 2 || (uint32)type - 123 < 2)
            {
                handle = r_u16(0x80121758 + offset);
                if (handle != 0xFFFF)
                    sub_80086018(handle);
                identity = r_s16(0x8012175A + offset);
                type = r_s16(0x8012175C + offset);
                sub_8008C10C(identity, type, index);
            }
            result = r_u32(0x8011683C);
            ++index;
            result = (sint32)index < (sint32)result;
            offset += 6;
        } while (result);
    }
    return result;
}
