#include "batch.h"
#include <string.h>

sint32 sub_800DFEB0(uint32 archive, uint32 name)
{
    uint32 header, offset = 0u, index = 0u, names;
    sint32 count;
    uint8 character;
    FUNCTION_MARKER(0x800DFEB0u, "SCUS_942.40");
    header = r_u32(archive);
    if (r_s32(header + 4u) > 0)
    {
        do
        {
            names = r_u32(header + 12u);
            if (sf_archive_names_match_native(name, header + names + offset))
                break;
            header = r_u32(archive);
            names = header + r_u32(header + 12u);
            do
            {
                character = r_u8(names + offset);
                ++offset;
            } while (character);
            header = r_u32(archive);
            count = r_s32(header + 4u);
            ++index;
        } while ((sint32)index < count);
    }
    header = r_u32(archive);
    return (sint32)index < r_s32(header + 4u) ? (sint32)index : -1;
}

static uint32 sf_archive_header_entry_values(uint32 header, uint32 name, const char *native_name, uint32 *selected, uint32 *ordinal)
{
    uint32 names = header + r_u32(header + 12u);
    uint32 table = header + r_u32(header + 8u);
    uint32 count = r_u32(header + 4u);
    uint32 index = 0u;
    uint8 character;
    if (!count)
        return 0u;
    do
    {
        uint32 matches;
        if (native_name)
        {
            const char *candidate = sf_file_string_native(names);
            if (!candidate)
                abort();
            matches = strcmp(native_name, candidate) == 0;
        }
        else
            matches = sf_archive_names_match_native(name, names);
        if (matches)
            break;
        do
        {
            character = r_u8(names);
            ++names;
        } while (character);
        count = r_u32(header + 4u);
        ++index;
    } while (index < count);
    if (index >= r_u32(header + 4u))
        return 0u;
    *selected = table + 4u * index;
    *ordinal = index;
    return 1u;
}

static uint32 sf_archive_header_entry_native(uint32 header, uint32 name, uint32 *selected, uint32 *ordinal)
{
    return sf_archive_header_entry_values(header, name, NULL, selected, ordinal);
}

static uint32 sf_archive_entry_extent_native(uint32 header, uint32 entry, uint32 index)
{
    uint32 count = r_u32(header + 4u);
    uint32 next, current;
    if (index == count - 1u)
    {
        next = r_u32(header + 0x7FCu);
        current = r_u32(entry);
        return next - current - 0x800u;
    }
    next = r_u32(entry + 4u);
    current = r_u32(entry);
    return next - current;
}

uint32 sub_800E0070(uint32 header, uint32 name, uint32 output_offset, uint32 output_length)
{
    uint32 entry, index, data, offset, length;
    FUNCTION_MARKER(0x800E0070u, "SCUS_942.40");
    if (!sf_archive_header_entry_native(header, name, &entry, &index))
        return 0u;
    data = r_u32(header + 16u);
    offset = r_u32(entry);
    w_u32(output_offset, data + offset);
    length = sf_archive_entry_extent_native(header, entry, index);
    w_u32(output_length, length);
    return 1u;
}

static uint32 sf_archive_range_values(uint32 archive, uint32 name, const char *native_name, uint32 *offset, uint32 *length)
{
    uint32 entry, index, data, relative;
    if (!sf_archive_header_entry_values(archive, name, native_name, &entry, &index))
        return 0u;
    data = r_u32(archive + 16u);
    relative = r_u32(entry);
    *offset = data + relative;
    *length = sf_archive_entry_extent_native(archive, entry, index);
    return 1u;
}

uint32 sf_archive_range_native(uint32 archive, uint32 name, uint32 *offset, uint32 *length)
{
    return sf_archive_range_values(archive, name, NULL, offset, length);
}

sint32 sf_archive_file_request_text_native(const char *filename, uint32 destination, uint32 capacity, uint32 payload, uint32 callback)
{
    uint32 archive = r_u32(0x80116B78u), offset, length, source;
    if (!sf_archive_range_values(archive, 0u, filename, &offset, &length))
        return 5;
    if (capacity < length)
        return 31;
    source = r_u32(0x801169F4u) + (offset >> 11);
    sub_80082568(destination, source, (sint32)(length >> 11), payload, callback);
    return 0;
}
