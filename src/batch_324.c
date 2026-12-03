#include "game_draft.h"
#include "batch.h"

uint32 sub_801432F8(uint32 payload)
{
    SF_TEXTURE_RESOURCE texture;
    uint32 output, data, weapon, delta, result, destination, cursor, table, index, value;
    uint16 x, y;
    char filename[24];
    const char *name;
    char *extension;
    size_t length;
    FUNCTION_MARKER(0x801432F8u, "FULL.MENU.OVL");
    if (payload >= 26u)
    {
        table = r_u32(0x80146460u);
        cursor = table + 104u;
        for (index = 0u; index < 26u; ++index)
        {
            for (;; ++cursor)
            {
                value = r_u8(cursor);
                if (value - 48u < 10u || value - 65u < 26u || value == 46u)
                    break;
            }
            w_u32(table, cursor);
            table += 4u;
            value = r_u8(cursor);
            if (value != 42u)
            {
                do
                {
                    ++cursor;
                    value = r_u8(cursor);
                } while (value != 42u);
            }
            w_u8(cursor, 0u);
        }
        w_u16(0x80145DAAu, 1u);
        return 1u;
    }
    delta = r_u32(0x80145DB4u + 12u * payload) - 0x80146408u;
    weapon = (uint32)((sint32)delta >> 1u);
    output = r_u32(0x801464B4u) + 44u * payload;
    data = r_u32(0x80146460u);
    /* authorized sf-menu-stream-texture-and-filename-errors repair */
    if (sf_texture_decode_native(data, &texture))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: MENU weapon texture decode failed\n"));
        abort();
    }
    x = r_u16(0x8012C7B0u);
    y = r_u16(0x8012C7B2u);
    sf_sprite_texture_native(&texture, output, (sint16)(uint16)(x + 99u), (sint16)(uint16)(y - 45u), 0u, 0u);
    sf_texture_upload_native(&texture);
    w_u32(output + 36u, 3u);
    DrawSync(0);
    if (r_s16(0x80145DA8u) != 6)
        return 6u;
    for (;;)
    {
        weapon = (uint32)sub_80045A84((sint32)weapon);
        ++payload;
        if (weapon == 1u)
        {
            destination = r_u32(0x80146460u) + 104u;
            return (uint32)sub_800827FC(0x8013DF10u, destination, 0xF000u, 0xFFFFFFFFu, 0x801432F8u);
        }
        if (weapon == 18u)
            memcpy(filename, "VIRLSCAN.TIM", sizeof("VIRLSCAN.TIM"));
        else if (weapon == 20u)
            memcpy(filename, "GASGREN.TIM", sizeof("GASGREN.TIM"));
        else
        {
            name = sf_file_string_native(r_u32(0x8010C384u + 32u * weapon));
            if (!name)
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF: MENU weapon filename has no bounded native view\n"));
                abort();
            }
            length = strlen(name);
            if (length >= sizeof(filename))
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF: MENU weapon filename exceeds private buffer\n"));
                abort();
            }
            memcpy(filename, name, length + 1u);
            extension = strchr(filename, '.');
            if (!extension)
            {
                sub_800DDC34(1, 0u, 0x8013DD84u, 3683);
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF: MENU weapon filename has no extension\n"));
                abort();
            }
            if ((size_t)(extension - filename) + 5u > sizeof(filename))
            {
                SF_DEBUG_OUTPUT(fprintf(stderr, "SF: MENU TIM extension exceeds private buffer\n"));
                abort();
            }
            memcpy(extension + 1, "TIM", sizeof("TIM"));
        }
        destination = r_u32(0x80146460u);
        result = (uint32)sf_archive_file_request_text_native(filename, destination, 0xF000u, payload, 0x801432F8u);
        if (!result)
            return result;
    }
}

uint32 sub_80143B50(uint32 payload)
{
    SF_TEXTURE_RESOURCE texture;
    uint32 output, next, destination, result;
    uint16 x, y;
    char filename[24];
    FUNCTION_MARKER(0x80143B50u, "FULL.MENU.OVL");
    output = r_u32(0x801464B4u) + 44u * payload;
    if (r_s16(0x80145DA8u) != 7)
        return 7u;
    next = payload + 1u;
    if (sf_texture_decode_native(r_u32(0x80146460u), &texture))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: MENU map texture decode failed\n"));
        abort();
    }
    x = r_u16(0x8012C7B0u);
    y = r_u16(0x8012C7B2u);
    sf_sprite_texture_native(&texture, output, (sint16)(uint16)(x - 57u), (sint16)(uint16)(y - 5u), 0u, 0u);
    DrawSync(0);
    sf_texture_upload_native(&texture);
    w_u32(output + 36u, 3u);
    snprintf(filename, sizeof(filename), "MAP%lu.TIM", (unsigned long)(next + 1u));
    destination = r_u32(0x80146460u);
    result = (uint32)sf_archive_file_request_text_native(filename, destination, 0xF000u, next, 0x80143B50u);
    if (result)
        return sub_80143780(next);
    return result;
}
