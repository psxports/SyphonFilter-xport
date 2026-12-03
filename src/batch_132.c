#include "batch.h"

sint32 sub_8007619C(uint32 first_output, uint32 second_output)
{
    FUNCTION_MARKER(0x8007619Cu, "SCUS_942.40");
    uint32 index = 0u;
    uint32 selected = 0u;
    uint32 cursor;
    uint32 entry;
    uint32 actor_table;
    uint32 info_table;
    uint32 limit;
    uint32 kind;
    uint32 model;
    uint32 actor;
    uint32 actor_index;
    uint32 values[4];
    sint16 tag;
    sint32 identity;
    uint8 category;
    if (r_u32(0x80116B74u))
    {
        cursor = 0x80130F10u;
        limit = (uint32)(sint32)r_s16(0x80116A04u);
        actor_table = r_u32(0x80115CCCu);
        info_table = r_u32(0x80116B98u);
        do
        {
            entry = r_u32(cursor);
            if (r_u32(entry + 4u) >= limit)
                break;
            kind = r_u32(entry + 8u);
            if (!kind)
            {
                selected = entry;
                break;
            }
            if (kind == 1u)
            {
                model = r_u32(entry + 0x48u);
                tag = r_s16(model + 0x14u);
                if (tag)
                {
                    actor = r_u32(actor_table + 76u * ((uint32)(sint32)tag & 0x3FFu) + 0x34u);
                    identity = r_s16(actor + 2u);
                    if (identity != 666)
                    {
                        actor_index = r_u32(actor_table + 76u * (uint32)identity);
                        identity = r_s16(info_table + 20u * actor_index);
                    }
                    model = r_u32(entry + 0x48u);
                    actor_index = r_u16(model + 0x14u) & 0x3FFu;
                    actor = r_u32(actor_table + 76u * actor_index + 0x34u);
                    category = r_u8(actor + 0x22u);
                    if (identity == 44 || identity == 98 || identity == 56 || identity == 30 || category == 9u)
                    {
                        selected = entry;
                        break;
                    }
                }
            }
            ++index;
            cursor += 4u;
        } while (index < r_u32(0x80116B74u));
    }
    if (!selected)
        return 0;
    values[0] = r_u32(selected + 0x20u);
    values[1] = r_u32(selected + 0x24u);
    values[2] = r_u32(selected + 0x28u);
    values[3] = r_u32(selected + 0x2Cu);
    w_u32(first_output, values[0]);
    w_u32(first_output + 4u, values[1]);
    w_u32(first_output + 8u, values[2]);
    w_u32(first_output + 12u, values[3]);
    values[0] = r_u32(selected + 0x10u);
    values[1] = r_u32(selected + 0x14u);
    values[2] = r_u32(selected + 0x18u);
    values[3] = r_u32(selected + 0x1Cu);
    w_u32(second_output, values[0]);
    w_u32(second_output + 4u, values[1]);
    w_u32(second_output + 8u, values[2]);
    w_u32(second_output + 12u, values[3]);
    return 1;
}
