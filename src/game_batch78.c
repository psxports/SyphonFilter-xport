#include "game_draft.h"
#include "batch.h"

sint32 sub_80148474(void)
{
    FUNCTION_MARKER(0x80148474, "FULL.TITLE.OVL");
    SF_TEXTURE_RESOURCE texture;
    uint32 filenames[4], handle, directory, data, index;
    uint32 color = r_u32(0x80146D88);
    sint32 status;
    for (index = 0; index < 4; ++index)
        filenames[index] = r_u32(0x80146DB8 + 4 * index);
    status = sf_file_open_native(0x80146DC8, &handle);
    if (status != 0)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: TITLE.HOG open failed (%d)\n", status));
        abort();
    }
    status = sf_file_load_descriptor_native(handle, 0, &directory, r_u32(0x8014B5A0), 0xF000);
    if (status != 0)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: TITLE.HOG load failed (%d)\n", status));
        abort();
    }
    for (index = 0; index < 4; ++index)
    {
        sint32 x, y;
        uint32 record;
        status = sf_archive_find_native(directory, filenames[index], &data);
        if (status != 0)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: TITLE texture %s lookup failed (%d)\n", sf_file_string_native(filenames[index]), status));
            abort();
        }
        status = sf_texture_decode_native(data, &texture);
        if (status != 0)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: TITLE texture %s decode failed (%d)\n", sf_file_string_native(filenames[index]), status));
            abort();
        }
        sf_texture_upload_native(&texture);
        if (index == 0)
        {
            x = 42;
            y = 157;
        }
        else if (index == 1)
        {
            x = 131;
            y = 157;
        }
        else if (index == 2)
        {
            x = 233;
            y = 157;
        }
        else
        {
            x = 133;
            y = 166;
        }
        record = 0x8014B4F0 + 44 * index;
        sf_sprite_texture_native(&texture, record, x, y, 0, 0);
        w_u8(record + 20, color);
        w_u8(record + 21, color >> 8);
        w_u8(record + 22, color >> 16);
        sub_800DE31C(record, 1);
    }
    return 0;
}

sint32 sub_8014775C(uint32 value)
{
    FUNCTION_MARKER(0x8014775Cu, "FULL.TITLE.OVL");
    uint32 current;
    uint32 depth;
    uint8 first;
    sint32 result;

    if (r_s32(0x8014A8ECu) >= 10)
        sub_800DDC34(1, 0u, 0x80146D04u, 956);
    if (value >= 7u)
        sub_800DDC34(1, 0u, 0x80146D04u, 957);
    current = r_u32(0x8014A8B0u);
    if (current != 3u)
    {
        uint32 previous;
        depth = r_u32(0x8014A8ECu);
        previous = r_u32(0x8014A8F0u);
        w_u16(0x8014B5D2u + (depth << 2), current);
        w_u16(0x8014B5D0u + (depth << 2), previous);
        w_u32(0x8014A8ECu, depth + 1u);
    }
    first = r_u8(0x8014A810u);
    w_u32(0x8014B468u, 1u);
    result = 255u;
    w_u32(0x8014A8B0u, value);
    if (first != 255u)
    {
        sub_80084C30(first);
        result = sub_80084C30(r_u8(0x8014A811u));
    }
    w_u32(0x8014A8F0u, 0u);
    return result;
}
