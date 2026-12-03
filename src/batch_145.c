#include "batch.h"

uint32 sub_8008D56C(sint16 identity, sint16 message)
{
    uint32 callback, args[2], text, checksum, stored;
    FUNCTION_MARKER(0x8008D56C, "SCUS_942.40");
    callback = r_u32(0x8011638C);
    if (!callback)
        return 0;
    args[0] = identity;
    args[1] = message;
    text = sf_draft_call(callback, 2, args);
    if (!text)
        return 0;
    if (sub_80086104(r_u16(0x80116834)))
    {
        checksum = sub_800865BC(text);
        stored = r_u8(0x80116838);
        if (stored == (checksum & 0xFF))
        {
            sub_80086540(r_u16(0x80116834), 60);
            return 0;
        }
    }
    w_u16(0x80116834, sub_80085D04(text, 0));
    checksum = sub_800865BC(text);
    w_u8(0x80116838, checksum);
    return checksum;
}

uint32 sub_8008D8F0(uint32 actor)
{
    uint32 table, related, object, result;
    sint32 identity;
    FUNCTION_MARKER(0x8008D8F0, "SCUS_942.40");
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    related = r_u32(table + 76 * (uint32)identity + 48);
    object = r_u32(table + 76 * related + 52);
    if (r_u8(object) & 16)
    {
        result = r_u8(actor) & 0xDF;
        w_u8(actor, result);
    }
    else
    {
        w_u8(actor, r_u8(actor) | 32);
        result = r_u32(0x80116B20) + 1;
        w_u32(0x80116B20, result);
    }
    return result;
}
