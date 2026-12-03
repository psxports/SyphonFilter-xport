#include "batch.h"

uint32 sub_8008E5D4(uint32 actor)
{
    uint32 table, first_table, types, related, steps = 1, row, entity, kind, actor_kind;
    sint32 identity, type;
    FUNCTION_MARKER(0x8008E5D4, "SCUS_942.40");
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    related = r_u32(table + 76 * (uint32)identity + 48);
    if ((sint16)related == -1)
        return 0;
    types = r_u32(0x80116B98);
    first_table = table;
    for (;;)
    {
        identity = (sint16)related;
        type = 666;
        if (identity != 666)
        {
            row = r_u32(table + 76 * (uint32)identity);
            type = r_s16(types + 20 * row);
        }
        if (type == 14)
        {
            sub_80017698(0);
            return 1;
        }
        if (type != 34)
        {
            ++steps;
            if ((sint16)steps >= 3)
                return 0;
            entity = r_u32(first_table + 76 * (uint32)identity + 52);
            if (!entity)
                return 0;
            kind = r_u8(entity + 34);
            actor_kind = r_u8(actor + 34);
            if (kind != actor_kind)
                return 0;
        }
        table = r_u32(0x80115CCC);
        related = r_u32(table + 76 * (uint32)identity + 48);
        if ((sint16)related == -1)
            return 0;
    }
}
