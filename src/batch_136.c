#include "game_draft.h"

uint32 sub_80082044(uint32 filename)
{
    uint32 index = 0, table, name;
    sint32 count;
    FUNCTION_MARKER(0x80082044, "SCUS_942.40");
    count = r_s32(0x801169B0);
    if (count <= 0)
        return 0xFFFFFFFF;
    do
    {
        table = r_u32(0x80116BA4);
        name = r_u32(table + (index << 4));
        if (sub_800EC884(name, filename) == 0)
            return index;
        count = r_s32(0x801169B0);
        ++index;
    } while ((sint32)index < count);
    return 0xFFFFFFFF;
}

uint32 sub_80082568(uint32 destination, uint32 source, sint32 length, uint32 payload, uint32 callback)
{
    uint32 request;
    FUNCTION_MARKER(0x80082568, "SCUS_942.40");
    if (r_u32(0x8011609C) == 0xCACACACA)
        sub_800DDC34(1, 0, 0x8001236C, 138);
    request = sub_800823B0(destination, source, length, 0, 0x8008250C, payload);
    w_u32(request + 20, callback);
    return request;
}

static sint32 sf_file_request_metadata_native(CdlFILE *file, uint32 destination, uint32 capacity, uint32 payload, uint32 callback)
{
    uint32 rounded = ((file->size + 2047u) >> 11) << 11;
    uint32 sector;
    if (capacity < rounded)
        return 0;
    sector = (uint32)CdPosToInt(&file->pos);
    sub_80082568(destination, sector, (sint32)(rounded >> 11), payload, callback);
    return 1;
}

sint32 sub_8008260C(uint32 filename, uint32 destination, uint32 capacity, uint32 payload, uint32 callback)
{
    CdlFILE file;
    FUNCTION_MARKER(0x8008260C, "SCUS_942.40");
    if (!sf_find_data_file_native(filename, &file))
        return 0;
    return sf_file_request_metadata_native(&file, destination, capacity, payload, callback);
}

sint32 sf_file_request_native(const char *filename, uint32 destination, uint32 capacity, uint32 payload, uint32 callback)
{
    CdlFILE file;
    if (!sf_find_data_file_text_native(filename, &file))
        return 0;
    return sf_file_request_metadata_native(&file, destination, capacity, payload, callback);
}

static sint32 sf_archive_directory_values(uint32 filename, const char *native_filename, uint32 directory)
{
    CdlFILE file;
    sint32 sector;
    if ((native_filename ? sf_find_data_file_text_native(native_filename, &file) : sf_find_data_file_native(filename, &file)) == 0)
        return 5;
    w_u32(0x80116B78, directory);
    sector = CdPosToInt(&file.pos);
    w_u32(0x801169F4, (uint32)sector);
    return 0;
}

sint32 sub_800827A4(uint32 filename, uint32 directory)
{
    FUNCTION_MARKER(0x800827A4, "SCUS_942.40");
    return sf_archive_directory_values(filename, NULL, directory);
}

sint32 sf_archive_directory_native(const char *filename, uint32 directory)
{
    return sf_archive_directory_values(0, filename, directory);
}
