#include "batch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *sf_message_string_native(uint32 address)
{
    uint32 length = 0;
    while (r_u8(address + length))
        ++length;
    return psx_addr(address, (size_t)length + 1);
}

static void sf_format_mission_message_native(char output[32], uint8 first, uint8 second)
{
    uint32 format_address, prefix, first_word, second_word;
    const char *format, *prefix_text, *first_text, *second_text;
    sint32 length;
    if (first && second)
    {
        format_address = r_u32(0x80116194);
        first_word = r_u32(0x801161AC);
        second_word = r_u32(0x801161C0);
        format = sf_message_string_native(format_address);
        if (strcmp(format, "%s %s"))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native mission message format at %08X\n", format_address));
            abort();
        }
        first_text = sf_message_string_native(first_word);
        second_text = sf_message_string_native(second_word);
        length = snprintf(output, 32, format, first_text, second_text);
    }
    else
    {
        format_address = r_u32(0x8011619C);
        prefix = r_u32(0x801161A8);
        first_word = r_u32(first ? 0x801161AC : 0x801161B0);
        second_word = r_u32(second ? 0x801161C0 : 0x801161BC);
        format = sf_message_string_native(format_address);
        if (strcmp(format, "%s %s %s"))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native mission message format at %08X\n", format_address));
            abort();
        }
        prefix_text = sf_message_string_native(prefix);
        first_text = sf_message_string_native(first_word);
        second_text = sf_message_string_native(second_word);
        length = snprintf(output, 32, format, prefix_text, first_text, second_text);
    }
    if (length < 0 || length >= 32)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native mission message output length\n"));
        abort();
    }
}

uint32 sub_80017970(sint16 event, sint32 sound, uint8 mode)
{
    uint32 player, record, flags, mask, offset, level, prior = 0;
    uint32 clock, deadline;
    sint32 health, duration;
    char text[32];
    FUNCTION_MARKER(0x80017970, "SCUS_942.40");
    player = r_u32(0x80116B9C);
    health = r_s16(r_u32(player + 24) + 8);
    if (health <= 0)
        return health;
    record = r_u32(0x8011699C);
    if (record)
    {
        offset = mode ? 20 : 32;
        flags = r_u32(record + offset);
        mask = 1u << ((uint32)event & 31);
        if (flags & mask)
            return flags | mask;
        w_u32(record + offset, flags | mask);
    }
    if (!r_u8(0x80116B24))
        w_u8(0x80116B24, 1);
    if (!r_u8(0x80115CC8))
        w_u8(0x80115CC8, 1);
    if (sound != -1)
    {
        if ((uint8)sub_8006C180())
            sub_8006C7CC();
        if (sound == -2)
        {
            level = r_u16(0x80130C88);
            if (level - 10 < 2 || level - 12 < 2)
                sub_80027DA4();
            else
                sub_8006C620(269, 0, 1);
        }
        else
            sub_8006C620(sound, 0, 1);
    }
    sf_format_mission_message_native(text, mode, 0);
    clock = r_u32(0x80116A88);
    deadline = r_u32(0x801168C0);
    if (deadline < clock)
    {
        duration = sf_text_notice_native(text, 200);
        clock = r_u32(0x80116A88);
        deadline = clock + (uint32)duration + 16;
        w_u32(0x801168C0, deadline);
        prior = sub_8008BE60(deadline);
    }
    return sub_80016834(0x8001793C, 200, 0, prior);
}

uint32 sub_80017C24(uint32 value)
{
    uint32 player, record, flags, mask, deadline, length, checkpoint;
    uint8 inhibited;
    sint16 event;
    sint32 health, duration;
    char text[32];
    FUNCTION_MARKER(0x80017C24, "SCUS_942.40");
    player = r_u32(0x80116B9C);
    health = r_s16(r_u32(player + 24) + 8);
    if (health <= 0)
        return health;
    event = (sint16)value;
    record = r_u32(0x8011699C);
    if (record)
    {
        mask = 1u << ((uint32)event & 31);
        flags = r_u32(record + 24);
        if (!(flags & mask))
            sub_80017ED8((sint32)event, -1, 0);
        record = r_u32(0x8011699C);
        flags = r_u32(record + 16);
        w_u32(record + 16, flags | mask);
    }
    sf_format_mission_message_native(text, 1, 1);
    length = (uint32)strlen(text);
    duration = (sint32)(2 * length + 24);
    deadline = r_u32(0x80116A88) + (uint32)duration + 16;
    sub_8008BE60(deadline);
    sf_timed_text_native(text, duration);
    inhibited = r_u8(0x80116B24);
    if (inhibited)
        return inhibited;
    player = r_u32(0x80116B9C);
    health = r_s16(r_u32(player + 24) + 8);
    if (health <= 0)
        return health;
    if (r_u8(r_u32(player + 16) + 8) == 6)
        return 6;
    checkpoint = r_u32(0x801162E0);
    length = (uint32)strlen(sf_message_string_native(checkpoint));
    checkpoint = r_u32(0x801162E0);
    sub_80017530(checkpoint, (sint32)(2 * length + 24));
    return sub_80092808();
}
