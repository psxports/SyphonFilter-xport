#include "batch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static sint32 sf_file_open_parts_output(uint32 prefix, uint32 suffix, uint32 output_slot, uint32 *native_output)
{
    char path[80], *delimiter;
    const char *part;
    size_t prefix_length, suffix_length;
    sint32 result;
    part = sf_file_string_native(prefix);
    prefix_length = strlen(part);
    if (prefix_length >= sizeof(path))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800DF084: path prefix exceeds the private 80-byte buffer\n"));
        abort();
    }
    memcpy(path, part, prefix_length + 1);
    part = sf_file_string_native(suffix);
    suffix_length = strlen(part);
    if (suffix_length >= sizeof(path) - prefix_length)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800DF084: combined path exceeds the private 80-byte buffer\n"));
        abort();
    }
    memcpy(path + prefix_length, part, suffix_length + 1);
    delimiter = strchr(path, ';');
    if (!delimiter)
    {
        sub_800DDC34(1, 0, 0x800139D4, 298);
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800DF084: required path semicolon is missing\n"));
        abort();
    }
    *delimiter = 0;
    w_u8(0x80116606, 0);
    result = native_output ? sf_file_open_text_output_native(path, native_output) : sf_file_open_text_native(path, output_slot);
    w_u8(0x80116606, 1);
    return result;
}

sint32 sub_800DF084(uint32 prefix, uint32 suffix, uint32 output_slot)
{
    FUNCTION_MARKER(0x800DF084, "SCUS_942.40");
    return sf_file_open_parts_output(prefix, suffix, output_slot, NULL);
}

sint32 sf_file_open_parts_native(uint32 prefix, uint32 suffix, uint32 *output)
{
    return sf_file_open_parts_output(prefix, suffix, 0, output);
}
