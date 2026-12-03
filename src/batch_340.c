#include "batch.h"

sint32 sub_8008CDE4(sint32 identity)
{
    FUNCTION_MARKER(0x8008CDE4, "SCUS_942.40");
    char item_text[64], health_text[64];
    uint32 player, table, actor, format, arguments[2], category;
    sint32 health, kind, check_kind, result = 1;
    sint16 item;
    uint8 encoded, variant;
    player = r_u32(0x80116B9C);
    table = r_u32(0x80115CCC);
    health = r_s16(r_u32(player + 24) + 8);
    actor = r_u32(table + 76 * (uint32)identity + 52);
    if (health <= 0)
        return 0;
    encoded = r_u8(actor + 1);
    variant = (encoded & 0x80) != 0;
    kind = encoded & 0x3F;
    check_kind = kind == 2 ? 1 : kind;
    if (check_kind && (uint8)sub_800454C4(check_kind))
    {
        result = 0;
        item = r_s16(0x8010C39C + 32 * (uint32)kind);
        category = sub_8008B668(item, (uint32)(check_kind - 19) >= 2, (uint32)(check_kind - 6) >= 2);
        format = r_u32(0x80116154);
        arguments[0] = r_u32(0x8010DE20 + 4 * (uint32)(sint32)item);
        arguments[1] = category;
        sf_format_words_bounded_native(item_text, sizeof(item_text), format, arguments, 2);
        sf_item_message_native(item_text, kind);
    }
    if (variant == 1)
    {
        player = r_u32(0x80116B9C);
        if (r_s16(r_u32(player + 24) + 6) >= 600)
        {
            format = r_u32(0x80116158);
            arguments[0] = r_u32(0x8010DE80);
            sf_format_words_bounded_native(health_text, sizeof(health_text), format, arguments, 1);
            sf_item_message_native(health_text, 26);
            return 0;
        }
    }
    return result;
}
