#include "game_draft.h"

uint32 sub_80150E9C(uint32 record, sint32 kind)
{
    uint32 object, state;
    uint8 flags, secondary;
    sint16 index;
    FUNCTION_MARKER(0x80150E9C, "FULL.INIT.OVL");
    index = r_s16(record + 2);
    w_u8(record + 34, 0);
    sub_8014C94C(index, 0);
    flags = r_u8(record);
    secondary = r_u8(record + 1);
    w_u8(record, flags & 0x9F);
    w_u8(record + 1, secondary & 0x7F);
    if (kind == 46)
    {
        sub_80032784(record, 0x8012C8B0, 0, 0);
        w_u8(r_u32(record + 8) + 9, 64);
        w_u8(record + 32, r_u8(record + 32) | 0x80);
    }
    else
    {
        object = r_u32(record + 8);
        w_u8(object + 8, r_u8(object + 8) | 8);
        state = r_u32(record + 24);
        w_u16(state + 6, 0x7FFF);
        w_u16(state + 8, 0x7FFF);
    }
    sub_80016834(0x8002C378, 1, record, 0);
    return sub_8014EB54(record);
}

static const char *sf_init_model_name_view_native(uint32 address)
{
    const char *text = sf_file_string_native(address);
    if (!text)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: INIT model name exceeds a contiguous guest string span\n"));
        abort();
    }
    return text;
}

static uint32 sf_init_model_name_length_native(uint32 address)
{
    return (uint32)strlen(sf_init_model_name_view_native(address));
}

static void sf_init_model_append_han_native(uint32 address)
{
    const char *suffix = sf_init_model_name_view_native(0x8014C234u);
    const char *name = sf_init_model_name_view_native(address);
    size_t count = strlen(name) + strlen(suffix) + 1u;
    char *destination = (char *)psx_addr(address, count);
    if (!destination)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: INIT model name append exceeds guest storage\n"));
        abort();
    }
    strcat(destination, suffix);
}

static void sf_init_model_output_failure_native(sint16 index, const char *operation)
{
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF: INIT model %d: %s did not produce required output\n", (int)index, operation));
    abort();
}

uint32 sub_8014C94C(sint16 index, uint32 animation)
{
    uint32 level_offset, level, definition_offset, definition, name, record;
    uint32 resource, alternate, object, loaded_animation, payload, length, result, archive;
    uint32 position[3], matrix[8], coefficient;
    uint16 rotation[9];
    sint16 identity;
    uint8 extension;
    FUNCTION_MARKER(0x8014C94Cu, "FULL.INIT.OVL");
    level_offset = 76u * (uint32)(sint32)index;
    level = r_u32(0x80115CCCu) + level_offset;
    definition_offset = 20u * r_u32(level);
    definition = r_u32(0x80116B98u) + definition_offset;
    name = r_u32(definition + 4u);
    result = r_u8(name);
    record = r_u32(level + 52u);
    if (!result)
    {
        w_u32(record + 8u, 0u);
        return result;
    }
    resource = r_u32(definition + 8u);
    alternate = r_u32(definition + 16u);
    if (resource)
    {
        length = sf_init_model_name_length_native(name);
        extension = r_u8(r_u32(definition + 4u) + length - 3u);
        if (extension == 'H')
        {
            if (animation)
                sf_actor_model_create_native(resource, (sint32)animation, 1u, &object, 5);
            else
            {
                definition = r_u32(0x80116B98u) + definition_offset;
                name = r_u32(definition + 4u);
                length = sf_init_model_name_length_native(name);
                w_u8(r_u32(definition + 4u) + length - 4u, 0u);
                definition = r_u32(0x80116B98u) + definition_offset;
                sf_init_model_append_han_native(r_u32(definition + 4u));
                definition = r_u32(0x80116B98u) + definition_offset;
                archive = r_u32(0x801169C8u);
                name = r_u32(definition + 4u);
                /* authorized sf-init-model-load-output-errors repair */
                if (sf_archive_find_native(archive, name, &loaded_animation))
                    sf_init_model_output_failure_native(index, "HAN lookup");
                sf_actor_model_create_native(resource, (sint32)loaded_animation, 0u, &object, 0);
                w_u8(object + 8u, r_u8(object + 8u) | 0x20u);
            }
        }
        else if (extension == 'E')
        {
            level = r_u32(0x80115CCCu) + level_offset;
            sf_static_model_create_native(resource, level + 4u, 0x01100000u, &object);
            sub_80082234(resource, object);
            if (alternate)
                sub_80082234(alternate, object);
        }
        else
        {
            level = r_u32(0x80115CCCu) + level_offset;
            w_u32(level + 36u, 0u);
            sf_static_model_create_native(resource, level + 4u, 0x04000000u, &object);
        }
        if (object)
        {
            payload = r_u32(object + 12u);
            w_u16(object + 20u, (uint16)((uint32)(sint32)index + 0x2000u));
            /* authorized sf-init-model-load-output-errors repair */
            if (!sf_level_position_native(index, position))
                sf_init_model_output_failure_native(index, "position lookup");
            sf_model_set_position_native(payload, 0u, position);
            /* authorized sf-init-model-load-output-errors repair */
            if (!sf_level_transform_native(index, matrix))
                sf_init_model_output_failure_native(index, "matrix lookup");
            for (coefficient = 0u; coefficient < 9u; ++coefficient)
                rotation[coefficient] = (uint16)(matrix[coefficient >> 1u] >> ((coefficient & 1u) * 16u));
            sf_model_rotation_native(payload, 0u, rotation);
            sub_800C777C(payload);
        }
    }
    else
        object = 0u;
    w_u32(record + 8u, object);
    if (object && alternate)
    {
        w_u32(r_u32(object + 16u) + 36u, alternate);
        object = r_u32(record + 8u);
        w_u8(object + 10u, r_u8(object + 10u) | 8u);
    }
    identity = r_s16(record + 2u);
    level = r_u32(0x80115CCCu);
    result = level + 76u * (uint32)(sint32)identity + 56u;
    w_u32(record + 24u, result);
    return result;
}

uint32 sub_800170D8(sint32 index, uint32 output)
{
    uint32 row;
    FUNCTION_MARKER(0x800170D8u, "SCUS_942.40");
    if (index >= r_s32(0x80116A5Cu) || index < 0)
        return 0u;
    row = r_u32(0x80115CCCu) + 76u * (uint32)index;
    w_u32(output, r_u32(row + 24u));
    w_u32(output + 4u, r_u32(row + 28u));
    w_u32(output + 8u, r_u32(row + 32u));
    return 1u;
}

uint32 sf_level_position_native(sint32 index, uint32 position[3])
{
    uint32 row;
    if (index >= r_s32(0x80116A5Cu) || index < 0)
        return 0u;
    row = r_u32(0x80115CCCu) + 76u * (uint32)index;
    position[0] = r_u32(row + 24u);
    position[1] = r_u32(row + 28u);
    position[2] = r_u32(row + 32u);
    return 1u;
}

sint32 sub_8014EB54(uint32 record)
{
    sint16 index, owner, target;
    FUNCTION_MARKER(0x8014EB54, "FULL.INIT.OVL");
    index = r_s16(record + 2);
    w_u32(record + 4, 0xFFFFFFFF);
    owner = sub_8002A528(index, 119);
    if (r_s16(record + 2) == owner || r_u8(record + 34) == 2)
        return 2;
    target = sub_8002A528(owner, 34);
    if (target != owner)
        w_u32(record + 4, target);
    return target;
}

uint32 sub_8015389C(uint32 record, uint8 mode)
{
    uint32 owner, resource = 0, state;
    FUNCTION_MARKER(0x8015389C, "FULL.INIT.OVL");
    if (r_u32(record + 12))
        return 1;
    if ((uint8)sf_path_record_native(r_s16(record + 2), &owner, &resource) != 1)
        sub_800DDC34(1, 0, 0x8014C284, 0x963);
    if (!resource)
        return 1;
    if (!owner || (mode && r_s32(resource) < 2))
        return 1;
    w_u32(resource + 4, resource + 8);
    if (!(uint8)sub_80016A64(record + 12))
        sub_800DDC34(1, 0, 0x8014C284, 0x983);
    state = r_u32(record + 12);
    w_u32(state + 356, 0);
    w_u32(state + 360, 0);
    w_u32(state + 384, owner);
    return 1;
}

const SF_INIT_SHARED sf_init_shared = {sub_8014C94C, sub_8015389C};
