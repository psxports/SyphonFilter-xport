#include "game_draft.h"
#include "batch.h"

void sub_80029E40(void)
{
    FUNCTION_MARKER(0x80029E40u, "SCUS_942.40");
}

static sint32 sf_init_archive_entry_native(uint32 data, sint32 index, uint32 *output)
{
    uint32 names, entry_data, offset;
    if (!data || !output)
        return 1;
    if (index < 0 || index >= r_s32(data + 4))
        return 14;
    names = r_u32(data + 8);
    names = data + names + 4u * (uint32)index;
    entry_data = r_u32(data + 16);
    offset = r_u32(names);
    *output = data + entry_data + offset;
    return 0;
}

sint32 sub_8014D270(uint32 path)
{
    uint32 data, entry;
    SF_TEXTURE_RESOURCE texture;
    sint32 count, index, result;
    FUNCTION_MARKER(0x8014D270, "FULL.INIT.OVL");
    data = r_u8(path + 8) == 'I' ? 0x80160000u : 0x80187B00u;
    count = r_s32(data + 4);
    for (index = 0; index < count; ++index)
    {
        /* sf-init-texture-loader-unproduced-descriptor repair */
        if (sf_init_archive_entry_native(data, index, &entry))
        {
            sub_800DDC34(1, 0, 0x8014C284u, 840);
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8014D270: archive entry did not produce required texture\n"));
            abort();
        }
        if (sf_texture_decode_native(entry, &texture))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8014D270: texture parse did not produce required image\n"));
            abort();
        }
        sf_texture_upload_native(&texture);
    }
    result = sub_800EC884(path, 0x8014C290);
    if (!result)
        return (sint32)sf_interface_textures_data_native(data);
    result = sub_800EC884(path, 0x8014C2A4);
    if (!result)
    {
        sf_texture_groups_data_native(data, 5, 0x8010C240);
        result = sf_texture_pair_data_native(data);
        sub_80029E40();
        return result;
    }
    return result;
}

sint32 sub_801539A0(uint8 common)
{
    uint32 index;
    FUNCTION_MARKER(0x801539A0, "FULL.INIT.OVL");
    if (common)
        return sub_800171A8(0x8010AA64, 0x80127DC0, 0);
    for (index = 0; index < 8; ++index)
    {
        sint32 stage = r_s16(0x80130C88);
        w_u32(0x8013C6B0 + index * 4, r_u32(0x8010ACC0 + (uint32)stage * 32 + index * 4));
    }
    return sub_800171A8(0x8013C6B0, 0x80127DC0, 150);
}
