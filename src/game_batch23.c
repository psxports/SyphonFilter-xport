#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

uint32 sub_80030FA4(uint32 actor)
{
    uint32 control, matched = 0, progress, result;
    sint32 identity, rate;
    FUNCTION_MARKER(0x80030FA4u, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    result = r_u32(0x80116AB0u);
    control = r_u32(actor + 20u);
    if ((uint32)identity == result)
    {
        sint32 target_id = r_s16(control);
        uint32 table = r_u32(0x80115CCCu);
        uint32 flags = r_u32(control + 4u);
        uint32 target = r_u32(table + 76u * (uint32)target_id + 52u);
        if (flags & 2u)
            matched = r_s16(target + 2u) == r_s16(control + 90u);
    }
    else if ((r_u32(control + 4u) & 2u) && r_s16(control) == r_s16(control + 90u) && (r_u32(r_u32(actor + 28u) + 32u) & 0x100u))
        matched = 1;
    if (!matched)
    {
        uint32 table = r_u32(control + 48u);
        progress = r_u32(control + 168u);
        result = r_u16(table + 40u);
        w_u16(control + 66u, (uint16)result);
        if ((sint32)progress >= 0)
        {
            uint32 now = r_u32(0x80116A88u);
            result = progress | 0x80000000u;
            w_u32(control + 168u, result);
            w_u32(control + 164u, now);
        }
        return result;
    }
    if ((uint32)r_s16(actor + 2u) == r_u32(0x80116AB0u))
    {
        if (r_u8(0x801168D1u))
            w_u16(control + 66u, 200);
        return 200;
    }
    progress = r_u32(control + 168u);
    if ((sint32)progress < 0)
    {
        uint32 now = r_u32(0x80116A88u);
        uint32 elapsed = now - r_u32(control + 164u);
        if ((sint32)elapsed >= 40)
            w_u32(control + 164u, now);
        else
        {
            uint32 product = ((progress & 0x7FFFFFFFu) << 2) * (40u - elapsed);
            w_u32(control + 164u, now - product / 40u);
        }
    }
    progress = (r_u32(0x80116A88u) - r_u32(control + 164u)) >> 2;
    if (progress >= 129u)
        progress = 128u;
    w_u32(control + 168u, progress);
    identity = r_s16(actor + 2u);
    matched = 0;
    if (identity != 666)
    {
        uint32 index = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
        matched = r_s16(r_u32(0x80116B98u) + 20u * index) == 2;
    }
    if (matched || (r_u32(r_u32(actor + 28u) + 32u) & 0x20000000u))
        rate = r_u8(r_u32(actor + 28u) + 82u) == 3 ? 4 : 10;
    else if (r_s16(0x80130C88u) || (uint32)r_s16(control) == r_u32(0x80116AB0u))
        rate = r_s16(r_u32(0x80116A60u) + 76u);
    else
        rate = 3;
    result = (uint32)rate * progress;
    if (r_u8(0x801168D0u) && (uint32)r_s16(control) == r_u32(0x80116AB0u))
        result = ((uint32)rate + 6u) * progress;
    {
        uint32 table = r_u32(control + 48u);
        sint32 maximum, score = (sint16)result;
        w_u16(control + 66u, (uint16)result);
        maximum = r_s16(table + 26u);
        result = maximum < score;
        if (result)
            w_u16(control + 66u, (uint16)maximum);
    }
    return result;
}

sint32 sub_8006FC48(sint32 actor_address)
{
    uint32 actor = (uint32)actor_address;
    uint32 pose;
    uint32 vector[4];
    uint32 index;
    uint32 result;
    FUNCTION_MARKER(0x8006FC48u, "SCUS_942.40");
    if ((uint32)r_u8(actor + 34u) - 1u < 2u)
    {
        uint32 y;
        pose = r_u32(actor + 12u);
        for (index = 0u; index < 4u; ++index)
            vector[index] = r_u32(pose + 160u + 4u * index);
        y = 0u - vector[1];
        pose = r_u32(actor + 12u);
        w_u32(pose + 240u, r_u32(pose + 240u));
        pose = r_u32(actor + 12u);
        w_u32(pose + 244u, r_u32(pose + 244u) + y);
        pose = r_u32(actor + 12u);
        result = r_u32(pose + 248u);
        w_u32(pose + 248u, result);
        return (sint32)result;
    }
    pose = r_u32(actor + 12u);
    if ((r_u32(pose + 404u) & 4u) == 0u)
        return 0;
    for (index = 0u; index < 3u; ++index)
    {
        uint32 first = r_u32(pose + 224u + 4u * index);
        uint32 second = r_u32(pose + 240u + 4u * index);
        vector[index] = first + second;
        if (index < 2u)
            pose = r_u32(actor + 12u);
    }
    pose = r_u32(actor + 12u);
    {
        uint32 factor = r_u32(pose + 316u);
        if (factor == 0u)
        {
            vector[0] = 0u;
            vector[1] = 0u;
            vector[2] = 0u;
        }
        else if (factor != 4096u)
        {
            for (index = 0u; index < 3u; ++index)
                vector[index] = (uint32)sub_800C6D4C((sint32)vector[index], (sint32)factor);
        }
    }
    pose = r_u32(actor + 12u);
    {
        uint32 extra = r_u32(pose + 312u);
        if (extra == 4096u)
        {
            vector[0] <<= 1;
            vector[2] <<= 1;
            vector[1] <<= 1;
        }
        else if (extra != 0u)
        {
            uint32 factor = extra + 4096u;
            for (index = 0u; index < 3u; ++index)
                vector[index] = (uint32)sub_800C6D4C((sint32)vector[index], (sint32)factor);
        }
    }
    for (index = 0u; index < 3u; ++index)
    {
        pose = r_u32(actor + 12u);
        result = r_u32(pose + 240u + 4u * index) - vector[index];
        w_u32(pose + 240u + 4u * index, result);
    }
    return (sint32)result;
}

sint32 sub_80056994(sint32 a1)
{
    uint32 entity, model, flags, table, parent, result, node, sound, identity;
    FUNCTION_MARKER(0x80056994u, "SCUS_942.40");
    entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a1 + 52u);
    model = r_u32(entity + 28u);
    flags = r_u32(model + 32u);
    if ((flags & 0x80000u) != 0u)
    {
        w_u32(model + 32u, flags & 0xFFFFFFEFu);
        model = r_u32(entity + 28u);
        w_u32(model + 32u, r_u32(model + 32u) & 0xFFF7FFFFu);
        sound = r_u32(entity + 12u);
        identity = (uint32)r_s16(entity + 2u);
        sub_80057BB4(5, (sint32)sound, 32000, (sint32)identity);
    }
    else
    {
        w_u32(model + 32u, flags | 0x10u);
        model = r_u32(entity + 28u);
        w_u32(model + 32u, r_u32(model + 32u) | 0x80000u);
        w_u8(entity + 33u, 100u);
    }
    w_u8(r_u32(entity + 28u) + 71u, 99u);
    identity = (uint32)r_s16(entity + 2u);
    table = r_u32(0x80115CCCu);
    node = r_u32(entity + 20u);
    w_u16(node, (uint16)r_u32(table + 76u * identity + 48u));
    for (;;)
    {
        identity = (uint32)r_s16(entity + 2u);
        table = r_u32(0x80115CCCu);
        parent = r_u32(table + 76u * identity + 48u);
        result = parent << 2;
        if ((sint32)parent < 0)
            return (sint32)result;
        result = table + 76u * parent;
        entity = r_u32(result + 52u);
        model = r_u32(entity + 28u);
        if (model == 0u)
            return (sint32)result;
        if (r_s16(r_u32(entity + 24u) + 8u) <= 0)
            continue;
        flags = r_u32(model + 32u);
        w_u32(model + 32u, (flags & 0x80000u) != 0u ? flags & 0xFFF7FFFFu : flags | 0x80000u);
        model = r_u32(entity + 28u);
        flags = r_u32(model + 32u);
        if ((flags & 0x80000u) != 0u)
        {
            w_u32(model + 32u, flags | 0x400000u);
            node = r_u32(entity + 24u);
            w_u8(entity + 33u, 1u);
            w_u16(node + 6u, 50u);
            w_u16(node + 8u, 50u);
        }
        else
        {
            w_u32(model + 32u, flags & 0xFFBFFFFFu);
            sub_80028F3C(r_s16(entity + 2u), 87);
            w_u8(entity + 33u, r_u8(r_u32(entity + 28u) + 82u) == 4u ? 80u : 0u);
            w_u8(entity + 35u, r_u8(entity + 35u) | 8u);
        }
        model = r_u32(entity + 28u);
        w_u8(model + 71u, r_u8(model + 71u) & 0xFEu);
        w_u8(r_u32(entity + 28u) + 72u, 0u);
        w_u8(r_u32(entity + 28u) + 69u, 0u);
        model = r_u32(entity + 28u);
        w_u32(model + 32u, r_u32(model + 32u) | 8u);
        model = r_u32(entity + 28u);
        w_u32(model + 32u, r_u32(model + 32u) | 0x8000u);
    }
}

static sint32 sf_plane_height_values(uint32 point, uint32 plane, uint32 valid, uint32 height, const uint32 *native_point, const uint32 *native_plane, uint8 *native_valid, uint32 *native_height)
{
    uint32 origin[4], normal[4], first[3], second[3];
    uint32 index, determinant, numerator, point_x, point_z, u, v;
    sint32 abs_x, abs_y, abs_z, maximum, quotient;
    for (index = 0u; index < 4u; ++index)
        origin[index] = native_plane ? native_plane[index] : r_u32(plane + index * 4u);
    for (index = 0u; index < 4u; ++index)
        normal[index] = native_plane ? native_plane[4 + index] : r_u32(plane + 16u + index * 4u);
    abs_x = (sint32)normal[0];
    abs_z = (sint32)normal[2];
    if (abs_x < 0)
        abs_x = (sint32)(0u - normal[0]);
    abs_y = (sint32)normal[1];
    if (abs_z < 0)
        abs_z = (sint32)(0u - normal[2]);
    if (abs_y < 0)
        abs_y = (sint32)(0u - normal[1]);
    if (abs_y < abs_z)
        maximum = abs_x >= abs_z ? abs_x : abs_z;
    else
        maximum = abs_x >= abs_y ? abs_x : abs_y;
    if (maximum == abs_x)
    {
        first[0] = 0u - normal[1];
        first[1] = normal[0];
        first[2] = 0u;
        second[0] = 0u - normal[2];
        second[1] = 0u;
        second[2] = normal[0];
    }
    else if (maximum == abs_y)
    {
        first[0] = 0u;
        first[1] = 0u - normal[2];
        first[2] = normal[1];
        second[0] = normal[1];
        second[1] = 0u - normal[0];
        second[2] = 0u;
    }
    else
    {
        first[0] = normal[2];
        first[1] = 0u;
        first[2] = 0u - normal[0];
        second[0] = 0u;
        second[1] = normal[2];
        second[2] = 0u - normal[1];
    }
    determinant = second[0] * first[2] - second[2] * first[0];
    point_z = (native_point ? native_point[2] : r_u32(point + 8u)) - origin[2];
    u = point_z * second[0];
    point_x = (native_point ? native_point[0] : r_u32(point)) - origin[0];
    u -= point_x * second[2];
    point_x = (native_point ? native_point[0] : r_u32(point)) - origin[0];
    v = point_x * first[2];
    point_z = (native_point ? native_point[2] : r_u32(point + 8u)) - origin[2];
    v -= point_z * first[0];
    if (determinant == 0u)
    {
        if (native_valid)
            *native_valid = 0;
        else
            w_u8(valid, 0);
        return 0;
    }
    numerator = u * first[1] + v * second[1];
    if (determinant == 0xffffffffu && numerator == 0x80000000u)
        xport_mips_break(6);
    quotient = (sint32)numerator / (sint32)determinant;
    if (native_height)
        *native_height = origin[1] + quotient;
    else
        w_u32(height, origin[1] + quotient);
    if (native_valid)
        *native_valid = 1;
    else
        w_u8(valid, 1);
    return 0;
}

sint32 sub_800E2004(uint32 point, uint32 plane, uint32 valid, uint32 height)
{
    FUNCTION_MARKER(0x800E2004u, "SCUS_942.40");
    return sf_plane_height_values(point, plane, valid, height, NULL, NULL, NULL, NULL);
}

void sf_plane_height_native(const uint32 point[3], const uint32 plane[8], uint8 *valid, uint32 *height)
{
    sf_plane_height_values(0, 0, 0, 0, point, plane, valid, height);
}

void sub_800CD35C(uint32 matrix)
{
    FUNCTION_MARKER(0x800CD35C, "SCUS_942.40");
    w_u32(0x8013C5D8, 0);
    for (uint32 pass = 0; pass < 2; ++pass)
    {
        uint32 first = r_u16(matrix + 4);
        uint32 second = r_u16(matrix + 10);
        w_u16(matrix + 4, 0 - first);
        first = r_u16(matrix + 16);
        w_u16(matrix + 10, 0 - second);
        second = r_u16(matrix);
        w_u16(matrix + 16, 0 - first);
        first = r_u16(matrix + 6);
        w_u16(matrix, 0 - second);
        second = r_u16(matrix + 12);
        w_u16(matrix + 6, 0 - first);
        w_u16(matrix + 12, 0 - second);
        for (uint32 offset = 0; offset < 24; offset += 12)
        {
            uint32 a = r_u32(matrix + offset);
            uint32 b = r_u32(matrix + offset + 4);
            uint32 c = r_u32(matrix + offset + 8);
            w_u32(0x8013C5DC + offset, a);
            w_u32(0x8013C5E0 + offset, b);
            w_u32(0x8013C5E4 + offset, c);
        }
        first = r_u32(matrix + 24);
        second = r_u32(matrix + 28);
        w_u32(0x8013C5F4, first);
        w_u32(0x8013C5F8, second);
        sub_800E9F84(0x801311F0);
        if (!pass)
            sub_800C6F44(0x8010E1EC);
        uint32 destination = pass ? 0x8012FD48 : 0x8012DB60;
        for (uint32 offset = 0; offset < 24; offset += 12)
        {
            uint32 a = r_u32(0x80130CD8 + offset);
            uint32 b = r_u32(0x80130CDC + offset);
            uint32 c = r_u32(0x80130CE0 + offset);
            w_u32(destination + offset, a);
            w_u32(destination + offset + 4, b);
            w_u32(destination + offset + 8, c);
        }
        first = r_u32(0x80130CF0);
        second = r_u32(0x80130CF4);
        w_u32(destination + 24, first);
        w_u32(destination + 28, second);
    }
    sub_800C6F44(0x8010E1EC);
}

static sint32 sf_audio_mix_outputs(sint16 volume, sint16 pan, uint32 output_left, uint32 output_right, sint16 bus, sint16 *native_left, sint16 *native_right)
{
    sint16 coefficient = r_s16(0x80116858 + bus * 2);
    sint16 scaled = (sint16)(volume * coefficient / 127);
    if (!scaled)
    {
        if (native_right)
            *native_right = 0;
        else
            w_u16(output_right, 0);
        if (native_left)
            *native_left = 0;
        else
            w_u16(output_left, 0);
        return 0;
    }
    sint32 depth = 0;
    sint32 folded_pan = pan;
    if ((uint16)(pan - 91) < 179)
    {
        sint32 distance = pan - 180;
        if (distance < 0)
            distance = -distance;
        depth = 90 - distance;
        folded_pan = 180 - pan;
        if (folded_pan < 0)
            folded_pan += 360;
    }
    if (folded_pan >= 91)
        folded_pan -= 360;
    sint32 factor = (folded_pan + 91) * 127 / 180;
    if (!r_s16(0x801163C0))
    {
        sint32 value = depth ? scaled * 95 / 100 : scaled;
        if (native_right)
            *native_right = (sint16)value;
        else
            w_u16(output_right, value);
        if (native_left)
            *native_left = (sint16)value;
        else
            w_u16(output_left, value);
    }
    else
    {
        if (factor < 64)
        {
            if (native_left)
                *native_left = scaled;
            else
                w_u16(output_left, scaled);
            if (native_right)
                *native_right = (sint16)(scaled * factor / 64);
            else
                w_u16(output_right, scaled * factor / 64);
        }
        else
        {
            sint32 value = factor == 64 ? scaled : scaled * (127 - factor) / 64;
            if (native_left)
                *native_left = (sint16)value;
            else
                w_u16(output_left, value);
            if (native_right)
                *native_right = scaled;
            else
                w_u16(output_right, scaled);
        }
        if (depth)
        {
            sint16 left = (native_left ? *native_left : r_s16(output_left));
            if (native_left)
                *native_left = (sint16)(left - (left / 4 * depth) / 90);
            else
                w_u16(output_left, left - (left / 4 * depth) / 90);
            sint16 right = (native_right ? *native_right : r_s16(output_right));
            if (native_right)
                *native_right = (sint16)(right - (right / 4 * depth) / 90);
            else
                w_u16(output_right, right - (right / 4 * depth) / 90);
        }
    }
    if (!(native_left ? *native_left : r_s16(output_left)))
    {
        if (native_left)
            *native_left = 1;
        else
            w_u16(output_left, 1);
    }
    if (!(native_right ? *native_right : r_s16(output_right)))
    {
        if (native_right)
            *native_right = 1;
        else
            w_u16(output_right, 1);
    }
    return 1;
}

sint32 sub_800C34C0(sint16 volume, sint16 pan, uint32 output_left, uint32 output_right, sint16 bus)
{
    FUNCTION_MARKER(0x800C34C0, "SCUS_942.40");
    return sf_audio_mix_outputs(volume, pan, output_left, output_right, bus, NULL, NULL);
}

void sf_audio_mix_native(sint16 volume, sint16 pan, sint16 *left, sint16 *right, sint16 bus)
{
    if (!left || !right)
        abort();
    sf_audio_mix_outputs(volume, pan, 0, 0, bus, left, right);
}

sint32 sub_800C3814(sint32 bus, sint16 volume)
{
    FUNCTION_MARKER(0x800C3814, "SCUS_942.40");
    uint32 mode = r_u32(0x80116414);
    if (mode && mode != 3 && bus != 2)
    {
        if (mode == 2)
            sub_800C4AC4();
        sint16 first = r_s16(0x80116AAC);
        w_u32(0x80116414, 0);
        sub_800C3814(0, first);
        sint16 second = r_s16(0x80116948);
        sub_800C3814(1, second);
    }
    uint32 coefficient = 0x80116858 + (uint32)bus * 2;
    w_u16(coefficient, volume);
    if (volume >= 128)
        w_u16(coefficient, 127);
    uint32 active = r_u32(0x801163C4);
    if (active)
    {
        sint16 index = r_s16(0x801163CC);
        if (bus == r_u8(active + index * 24 + 18))
            sub_800C0D4C();
    }
    if (bus == 2)
    {
        sint32 scaled = r_s16(0x80116408) * 60 / 100;
        if (scaled >= 128)
            scaled = 127;
        sint16 pan = r_s16(0x8011640A);
        sint16 left, right;
        sf_audio_mix_native(scaled, pan, &left, &right, 2);
        sub_800F74F4(0, left, right);
    }
    for (uint32 bank = 0; bank < 16; ++bank)
    {
        uint32 slot = 0x801311B0 + bank * 4;
        uint32 resource = r_u32(slot);
        if (!resource)
            continue;
        uint8 count = r_u8(resource + 12);
        uint32 records = r_u32(resource + 4);
        for (sint32 index = 0; index < count; ++index)
        {
            uint32 row = records + index * 24;
            uint16 kind = r_u16(row) & 31;
            if (((kind == 1 || kind == 3) && r_s8(row + 16) != -1) || kind == 2)
            {
                uint8 current_volume = r_u8(row + 9);
                resource = r_u32(slot);
                sub_800C12E4(resource, index, current_volume, 0, 2);
            }
        }
    }
    return 0;
}

uint32 sub_80028C7C(sint32 identity)
{
    FUNCTION_MARKER(0x80028C7Cu, "SCUS_942.40");
    uint32 offset = 76u * (uint32)identity;
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + offset + 52u);
    uint32 record = (uint32)sub_800CB720(r_u32(actor + 8u), 0x4000);
    uint32 frame;
    uint32 palette;
    uint32 model;
    uint32 header;
    uint32 texture;
    if (!record)
    {
        record = (uint32)sub_800CB720(r_u32(actor + 8u), 0);
        if (!record)
            return 0u;
    }
    frame = r_u32(record + 20u);
    palette = sub_800CB764(record);
    if (!palette)
        return 0u;
    if (identity != 666)
    {
        uint32 kind;
        uint32 kinds;
        objects = r_u32(0x80115CCCu);
        kind = r_u32(objects + offset);
        kinds = r_u32(0x80116B98u);
        if (r_s16(kinds + 20u * kind) == 60)
            goto ordinary_palette;
    }
    model = r_u32(actor + 8u);
    header = r_u32(model + 16u);
    if (r_u32(header + 40u) & 0x2000000u)
        texture = r_u32(header + 44u);
    else
        texture = r_u32(r_u32(header + 44u) + 348u);
    if (r_u8(texture) == 234u)
    {
        uint32 high = r_u8(texture + 2u);
        uint32 low = r_u8(texture + 1u);
        texture += low + (high << 8);
    }
    if (r_u32(record + 12u) == texture)
    {
        if (r_u8(0x80115E4Cu))
        {
            uint32 index;
            for (index = 0u; index < 14u; ++index)
            {
                sint32 phase = (sint32)((index + 1u) << 12);
                sint32 product_high = (sint32)(((sint64)phase * -1840700269LL) >> 32);
                sint32 scaled = product_high + phase;
                sint32 angle = scaled >> 2;
                sint32 value = rcos(scaled >> 3);
                w_u8(0x80119408u + 4u * index, value / 4096);
                value = rcos(angle);
                w_u8(0x80119409u + 4u * index, 98 - value / 2048);
                value = rcos(angle);
                w_u8(0x8011940Au + 4u * index, 25 - value / 1024);
            }
            w_u8(0x80115E4Cu, 0u);
        }
        return 0x80119404u + (frame << 2);
    }
ordinary_palette:
    if (frame == 1u && !r_u32(record + 44u))
        return palette + 4u;
    return palette + (frame << 2) - 4u;
}

static uint32 sf_movie_request_word(uint32 address, const uint8 *native_request, uint32 offset)
{
    uint32 word;
    if (!native_request)
        return r_u32(address + offset);
    memcpy(&word, native_request + offset, sizeof(word));
    return word;
}

static uint8 sf_movie_request_byte(uint32 address, const uint8 *native_request, uint32 offset)
{
    return native_request ? native_request[offset] : r_u8(address + offset);
}

static sint16 sf_movie_request_short(uint32 address, const uint8 *native_request, uint32 offset)
{
    sint16 value;
    if (!native_request)
        return r_s16(address + offset);
    memcpy(&value, native_request + offset, sizeof(value));
    return value;
}

static uint32 sf_movie_request_core(uint32 a1, const uint8 *native_request)
{
    char path[56];
    const char *prefix_view, *name_view;
    uint32 prefix = 0x80115C70u;
    uint32 offset;
    sint32 status = 5;
    uint8 initial;

    sub_800CDA74(0);
    sub_800405F4(0, 0);
    if ((uint8)sub_800826C0() == 0u)
    {
        if ((uint8)sub_8006C180() != 0u)
            sub_8006C7CC();
        else
        {
            sub_80082DE0();
            sub_80082EC0();
            sub_800826C0();
        }
    }
    sub_80015B68(sf_file_string_native(0x80010050u), 0);
    if (r_u8(0x8013D558u) != 0u)
    {
        sub_8001629C();
        w_u8(0x8013D558u, 0u);
    }
    initial = sf_movie_request_byte(a1, native_request, 0u);
    if (initial != 92u && initial != 47u)
        prefix = 0x800100B4u;
    prefix_view = sf_file_string_native(prefix);
    name_view = native_request ? (const char *)native_request : sf_file_string_native(a1);
    /* authorized sf-movie-request-path-capacity repair */
    if (!prefix_view || !name_view || strlen(prefix_view) + strlen(name_view) + sizeof(".STR;1") > sizeof(path))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Movie request exceeds private path capacity\n"));
        abort();
    }
    if (native_request)
        snprintf(path, sizeof(path), "%s%s.STR;1", prefix_view, name_view);
    else
        sf_sprintf_two_strings_native(path, 0x800100A8u, prefix, a1);
    /* copy nine sixteen-byte groups then three words */
    for (offset = 0u; offset < 144u; offset += 16u)
    {
        uint32 word0 = sf_movie_request_word(a1, native_request, offset);
        uint32 word1 = sf_movie_request_word(a1, native_request, offset + 4u);
        uint32 word2 = sf_movie_request_word(a1, native_request, offset + 8u);
        uint32 word3 = sf_movie_request_word(a1, native_request, offset + 12u);
        w_u32(0x8013D4C0u + offset, word0);
        w_u32(0x8013D4C4u + offset, word1);
        w_u32(0x8013D4C8u + offset, word2);
        w_u32(0x8013D4CCu + offset, word3);
    }
    {
        uint32 word0 = sf_movie_request_word(a1, native_request, 144u);
        uint32 word1 = sf_movie_request_word(a1, native_request, 148u);
        uint32 word2 = sf_movie_request_word(a1, native_request, 152u);
        w_u32(0x8013D550u, word0);
        w_u32(0x8013D554u, word1);
        w_u32(0x8013D558u, word2);
    }
    if (r_u8(0x80115C88u) == 0u && sf_movie_source_exists_native(path))
    {
        sf_movie_set_format_native(0u);
        if (sf_movie_request_byte(a1, native_request, 136u) != 0u)
            sub_800D79E8(1);
        w_u32(0x8013D554u, sf_movie_request_short(a1, native_request, 134u) != 0 ? 135000u : 155000u);
        {
            sint32 x = sf_movie_request_short(a1, native_request, 132u);
            sint32 y = sf_movie_request_short(a1, native_request, 134u);
            uint32 capacity = r_u32(0x8013D554u);
            status = sf_movie_start_native(path, x, y, -1, 0x8001629Cu, 0x8014C0A8u, capacity);
        }
    }
    if (status != 0)
    {
        uint32 mode = r_u32(0x80115C78u);
        w_u8(0x8013D558u, 0u);
        if (mode != 4u)
            sub_800CA718();
        if (r_u32(0x80115C78u) == 3u)
            sub_80016094();
        return sub_8001629C();
    }
    if (r_u32(0x80115C78u) != 4u)
        sub_800CA718();
    return (uint32)sub_800164AC();
}

uint32 sub_80016568(uint32 request)
{
    FUNCTION_MARKER(0x80016568u, "SCUS_942.40");
    return sf_movie_request_core(request, NULL);
}

uint32 sf_movie_request_native(const SF_MOVIE_REQUEST *request)
{
    return sf_movie_request_core(0u, (const uint8 *)request);
}

static sint32 sf_model_part_hit_values(uint32 object, sint32 identity, uint32 point, uint32 output, uint8 world, uint32 *native_direction, uint32 *native_position)
{
    uint32 metadata = r_u32(object + 16);
    uint32 context = r_u32(metadata + 32);
    uint32 current = r_u32(0x8012D734);
    uint32 queue = r_u32(context + 16);
    if (object == current)
    {
        uint32 initialized = r_u32(0x8011650C);
        if (!initialized)
            sub_800CBC7C();
        else
        {
            uint32 binding = r_u32(0x8013B94C);
            if (binding != r_u32(object + 24))
                sub_800CBC7C();
        }
        queue = 0x8011650C;
    }
    sub_800E95B4(300);
    if (!queue || r_s32(queue) <= 0)
        return 0;
    uint32 offset = 0;
    uint32 index = 0;
    uint32 slot, binding;
    for (;;)
    {
        slot = r_u32(queue + 4) + offset;
        binding = r_u32(slot + 4);
        if (binding == r_u32(object + 24))
            break;
        sint32 count = r_s32(queue);
        ++index;
        if ((sint32)index >= count)
            return 0;
        offset += 60;
    }
    uint32 matrix = r_u32(binding + 4 * (uint32)identity);
    uint32 token;
    if (world)
        token = native_direction ? sf_part_light_world_native(object, identity, native_direction, output, native_position) : sub_800D2DD4(object, identity, point, output);
    else
        token = native_direction ? sf_part_light_local_native(context, identity, native_direction, object) : sub_800D2BF0(context, identity, point, object);
    if (!token)
        return 0;
    sint32 count = r_s32(slot + 12);
    if (!world)
    {
        if (native_direction)
        {
            uint32 rotated[3];
            uint32 component;
            for (component = 0; component < 3; ++component)
                rotated[component] = native_direction[component];
            sf_rotate_guest_matrix_native(matrix, rotated);
            for (component = 0; component < 3; ++component)
            {
                if (native_position)
                    native_position[component] = rotated[component];
                else
                    w_u32(output + 4 * component, rotated[component]);
            }
        }
        else
            sub_800EADF4(matrix, point, output);
        uint32 coordinate = native_position ? native_position[0] : r_u32(output);
        uint32 translation = r_u32(matrix + 20);
        if (native_position)
            native_position[0] = coordinate + translation;
        else
            w_u32(output, coordinate + translation);
        coordinate = native_position ? native_position[1] : r_u32(output + 4);
        translation = r_u32(matrix + 24);
        if (native_position)
            native_position[1] = coordinate + translation;
        else
            w_u32(output + 4, coordinate + translation);
        coordinate = native_position ? native_position[2] : r_u32(output + 8);
        translation = r_u32(matrix + 28);
        uint32 y = native_position ? native_position[1] : r_u32(output + 4);
        if (native_position)
        {
            native_position[2] = coordinate + translation;
            native_position[1] = 0 - y;
        }
        else
        {
            w_u32(output + 8, coordinate + translation);
            w_u32(output + 4, 0 - y);
        }
    }
    if (count == 10)
        return 0;
    index = 0;
    uint32 element = slot + 16;
    while ((sint32)index < count)
    {
        uint32 existing = r_u32(element);
        if (token == existing)
            return 0;
        if (token < existing)
            break;
        ++index;
        element += 4;
    }
    sint32 tail = count;
    uint32 destination = slot + 4 * (uint32)tail;
    while ((sint32)index < tail)
    {
        uint32 previous = r_u32(destination + 12);
        --tail;
        w_u32(destination + 16, previous);
        destination -= 4;
    }
    w_u32(slot + 16 + 4 * index, token);
    uint32 fresh_count = r_u32(slot + 12);
    w_u32(slot + 12, fresh_count + 1);
    return 1;
}

sint32 sub_800CBCB8(uint32 object, sint32 identity, uint32 point, uint32 output, uint8 world)
{
    FUNCTION_MARKER(0x800CBCB8, "SCUS_942.40");
    return sf_model_part_hit_values(object, identity, point, output, world, NULL, NULL);
}

uint32 sf_model_part_hit_vectors_native(uint32 model, sint32 part, uint32 direction[4], uint32 point[3], uint8 mode)
{
    return (uint32)sf_model_part_hit_values(model, part, 0, 0, mode, direction, point);
}

uint32 sf_model_part_hit_direction_native(uint32 model, sint32 part, uint32 direction[4], uint32 point, uint8 mode)
{
    return (uint32)sf_model_part_hit_values(model, part, 0, point, mode, direction, NULL);
}

sint32 sub_8004C0E8(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x8004C0E8u, "SCUS_942.40");
    uint32 object = (uint32)a2;
    uint32 table, count, cursor, candidate, attempts, allocated = 0u, value;
    sint32 active, capacity, index, first = -1, last = 0;
    if (!object)
    {
        active = r_s16(0x801166F0u);
        capacity = r_s32(0x801166DCu);
        if (active < capacity && capacity > 0)
        {
            table = r_u32(0x80116920u);
            attempts = 0u;
            do
            {
                cursor = r_u16(0x801166FCu) + 1u;
                w_u16(0x801166FCu, (uint16)cursor);
                if ((sint32)(sint16)(uint16)cursor >= capacity)
                    w_u16(0x801166FCu, 0u);
                index = r_s16(0x801166FCu);
                candidate = table + 52u * (uint32)index;
                value = (uint32)(sint32)r_s16(candidate + 30u);
                ++attempts;
                if (value == 0xFFFFFFFFu)
                {
                    object = candidate;
                    break;
                }
            } while ((sint32)attempts < capacity);
        }
    }
    if (!object)
        return 0;
    if (!(r_u32(0x8011697Cu) & 0x100000u))
    {
        if (a1 >= 9)
        {
            active = r_s16(0x80116AE4u);
            if ((sint32)((uint32)active + (uint32)a1) >= 129)
                a1 >>= 2;
        }
        if (a1 >= 4)
        {
            active = r_s16(0x80116AE4u);
            if ((sint32)((uint32)active + (uint32)a1) >= 121)
                a1 >>= 1;
        }
    }
    index = r_s16(0x801166ECu);
    if (index < 160)
    {
        do
        {
            if (r_s16(0x80137764u + 104u * (uint32)index) == -32768)
            {
                if (first >= 0)
                    w_u16(0x80137766u + 104u * (uint32)last, (uint16)index);
                else
                    first = index;
                ++allocated;
                count = r_u16(0x80116AE4u);
                w_u16(0x80116AE4u, (uint16)(count + 1u));
                last = index;
                if (allocated == (uint32)a1)
                    break;
            }
            ++index;
        } while (index < 160);
    }
    if (first < 0)
        return 0;
    if (a2)
    {
        value = r_u16(object + 30u);
        w_u16(0x80137766u + 104u * (uint32)last, (uint16)value);
    }
    else
    {
        w_u16(0x80137766u + 104u * (uint32)last, 65535u);
        sub_8004BE10((sint32)object);
    }
    index = r_s16(0x801166ECu);
    w_u16(object + 30u, (uint16)first);
    if (index < last)
        w_u16(0x801166ECu, (uint16)last);
    return (sint32)object;
}

uint32 sub_800C8EE8(uint32 ordering)
{
    FUNCTION_MARKER(0x800C8EE8, "SCUS_942.40");
    sint16 selected = r_s16(0x8011645E);
    uint32 head = r_u32(ordering + 4);
    uint32 tile = 0x801223C8 + 16 * selected;
    uint32 draw_mode = 0x801223E8 + 12 * selected;
    uint8 initialize = r_u8(0x801164ED);
    sint32 minimum = r_u8(0x800D37F4);
    if (initialize)
    {
        w_u8(0x801164ED, 0);
        w_u16(0x801164DA, minimum);
        for (uint32 index = 0; index < 2; ++index)
        {
            uint32 packet = 0x801223C8 + 16 * index;
            w_u8(packet + 3, 3);
            w_u8(packet + 7, 96);
            uint8 command = r_u8(packet + 7);
            w_u16(packet + 8, -208);
            w_u16(packet + 10, -136);
            w_u16(packet + 12, 416);
            w_u16(packet + 14, 272);
            w_u8(packet + 7, command | 2);
            uint16 page = sub_800E7F14(1, 2, 0, 0);
            sub_800E5ED4(0x801223E8 + 12 * index, 0, 1, page, 0);
        }
    }
    sint32 current = r_s16(0x801164DA);
    uint8 colour;
    if ((current == 255 && r_s16(0x801164D8) > 0) || (current == minimum && r_s16(0x801164D8) < 0))
    {
        sub_800CA6EC();
        colour = r_s16(0x801164DA);
    }
    else
    {
        uint16 before = r_u16(0x801164DA);
        uint16 step = r_u16(0x801164D8);
        sint16 updated = before + step;
        w_u16(0x801164DA, updated);
        if (updated >= 256)
            w_u16(0x801164DA, 255);
        else if (updated < minimum)
            w_u16(0x801164DA, minimum);
        colour = 255;
        if (r_s32(0x80116448) >= 8)
        {
            sint16 active_step = r_s16(0x801164D8);
            colour = minimum;
            if (active_step)
                colour = r_s16(0x801164DA);
        }
    }
    uint32 tile_tag = r_u32(tile);
    w_u8(tile + 4, colour);
    w_u8(tile + 5, colour);
    w_u8(tile + 6, colour);
    uint32 head_tag = r_u32(head);
    w_u32(tile, (tile_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(head);
    uint32 link = (head_tag & 0xFF000000) | (tile & 0x00FFFFFF);
    w_u32(head, link);
    uint32 mode_tag = r_u32(draw_mode);
    w_u32(draw_mode, (mode_tag & 0xFF000000) | (link & 0x00FFFFFF));
    head_tag = r_u32(head);
    uint32 result = (head_tag & 0xFF000000) | (draw_mode & 0x00FFFFFF);
    w_u32(head, result);
    return result;
}

sint32 sub_800358DC(uint32 input, sint8 analog, uint32 output)
{
    uint32 words[4], scale, index;
    sint32 length, denominator, quotients[3], x, z, magnitude;
    FUNCTION_MARKER(0x800358DCu, "SCUS_942.40");
    if ((uint8)analog == 0u)
    {
        w_u32(output + 4u, 0u);
        x = r_s32(input);
        if (x != 0 && r_s32(input + 8u) != 0)
        {
            w_u32(output, (uint32)(x > 0 ? 2896 : -2896));
            magnitude = 2896;
        }
        else
        {
            if (x > 0)
                w_u32(output, 4096u);
            else
                w_u32(output, (uint32)(r_s32(input) >> 31) & 0xFFFFF000u);
            magnitude = 4096;
        }
        z = r_s32(input + 8u);
        if (z > 0)
        {
            w_u32(output + 8u, (uint32)magnitude);
            return z;
        }
        w_u32(output + 8u, (uint32)(z >> 31) & (uint32)(-magnitude));
        return -magnitude;
    }
    words[0] = r_u32(input);
    words[1] = r_u32(input + 4u);
    words[2] = r_u32(input + 8u);
    words[3] = r_u32(input + 12u);
    w_u32(output, words[0]);
    w_u32(output + 4u, words[1]);
    w_u32(output + 8u, words[2]);
    w_u32(output + 12u, words[3]);
    w_u32(output + 4u, 0u);
    sf_vector_length_guest_native(output, &length);
    if (length < 56)
    {
        w_u32(output, 0u);
        w_u32(output + 4u, 0u);
        w_u32(output + 8u, 0u);
        return 1;
    }
    if (length >= 127)
        return sub_800C720C(output, output);
    scale = (uint32)(length - 55);
    /* length 56..126 gives a positive denominator, excluding both MIPS div traps */
    denominator = 72 * length;
    for (index = 0u; index < 3u; ++index)
    {
        w_u32(output + 4u * index, (r_u32(output + 4u * index) << 12) * scale);
        quotients[index] = r_s32(output + 4u * index) / denominator;
    }
    w_u32(output, (uint32)quotients[0]);
    w_u32(output + 4u, (uint32)quotients[1]);
    w_u32(output + 8u, (uint32)quotients[2]);
    return quotients[2];
}

uint32 sub_800865EC(uint32 node)
{
    FUNCTION_MARKER(0x800865EC, "SCUS_942.40");
    uint32 object = r_u32(node);
    uint32 bounds = sub_8008634C(object, 1);
    uint16 left = r_u16(bounds);
    uint16 top = r_u16(bounds + 2);
    uint16 width = r_u16(bounds + 4);
    uint16 height = r_u16(bounds + 6);
    uint16 right;
    uint16 bottom;
    uint32 value;
    for (;;)
    {
        sint32 position;
        sint32 extent;
        node = r_u32(node + 8);
        if (!node)
            break;
        object = r_u32(node);
        bounds = sub_8008634C(object, 1);
        position = r_s16(bounds);
        if (position < (sint16)left)
        {
            width += (sint16)left - position;
            left = r_u16(bounds);
        }
        position = r_s16(bounds + 2);
        if (position < (sint16)top)
        {
            height += (sint16)top - position;
            top = r_u16(bounds + 2);
        }
        position = r_s16(bounds);
        extent = r_s16(bounds + 4);
        if ((sint16)left + (sint16)width < position + extent)
            width = position + extent - (sint16)left;
        position = r_s16(bounds + 2);
        extent = r_s16(bounds + 6);
        if ((sint16)top + (sint16)height < position + extent)
            height = position + extent - (sint16)top;
    }
    left -= 3;
    top -= 2;
    width += 7;
    height += 4;
    right = left + width;
    bottom = top + height;
    w_u32(0x80121084, left | ((uint32)top << 16));
    w_u32(0x80121088, left | ((uint32)bottom << 16));
    w_u32(0x8012108C, right | ((uint32)top << 16));
    w_u32(0x80121090, right | ((uint32)bottom << 16));
    value = r_u32(0x80121074);
    if (!value)
    {
        uint32 ordering = r_u32(0x80116964);
        sub_800C7BB0(ordering, 0x80121074);
    }
    value = r_u32(0x801168E8);
    w_u32(0x80121080, value | 0x28000000);
    value = r_u8(0x80121083);
    value |= 2;
    w_u8(0x80121083, value);
    return value;
}

sint32 sub_8004B57C(sint16 a1)
{
    uint32 actor, body, route, next, mode;
    sint32 actor_id;
    uint32 output[4];
    FUNCTION_MARKER(0x8004B57Cu, "SCUS_942.40");
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)a1 + 52u);
    if (!actor)
        return 0;
    body = r_u32(actor + 12u);
    if (!body)
        return 0;
    route = r_u32(body + 408u);
    if (!route)
        return 0;
    sf_actor_turn_direction_native(actor, output);
    next = r_u32(route + 64u);
    if (next - 6u < 2u)
    {
        mode = r_u32(route + 60u);
        if (mode == 5u || mode - 8u < 2u)
        {
            if (r_u32(r_u32(actor + 16u)) & 0x100000u)
                sub_80028F3C(r_s16(actor + 2u), 57);
            if (!(r_u32(r_u32(actor + 16u) + 4u) & 0x30u))
                return 1;
            actor_id = r_s16(actor + 2u);
            mode = r_u32(route + 60u);
            sub_80028F3C(actor_id, (sint32)mode);
            sub_80028F3C(r_s16(actor + 2u), 5);
            sub_80028F3C(r_s16(actor + 2u), 100);
            return 1;
        }
    }
    next = r_u32(route + 64u);
    if (next == 5u || next - 8u < 2u)
    {
        mode = r_u32(route + 60u);
        if (mode - 6u < 2u)
        {
            if (r_u32(r_u32(actor + 16u)) & 0x100000u)
            {
                actor_id = r_s16(actor + 2u);
                if ((uint32)actor_id != r_u32(0x80116AB0u) || r_s32(route + 16u) >= 0)
                    sub_80028F3C(actor_id, 58);
            }
            if (!(r_u32(r_u32(actor + 16u) + 4u) & 0x30u))
                return 1;
            actor_id = r_s16(actor + 2u);
            mode = r_u32(route + 60u);
            sub_80028F3C(actor_id, (sint32)mode);
            sub_80028F3C(r_s16(actor + 2u), 7);
            sub_80028F3C(r_s16(actor + 2u), 100);
            return 1;
        }
    }
    mode = r_u32(route + 60u);
    actor_id = r_s16(actor + 2u);
    if ((mode == 5u || mode - 8u < 2u) && (uint32)actor_id != r_u32(0x801169D4u))
        sub_80028F3C(actor_id, 5);
    else
        sub_80028F3C(actor_id, (sint32)r_u32(route + 60u));
    return 1;
}

sint32 sub_80060500(sint32 identity)
{
    uint32 unused, descriptor, actor, frame, last_frame, root, counter, type_index;
    sint32 recent, limit, type;
    uint16 level;
    uint32 force = 0;
    sint32 allowed = 1;
    FUNCTION_MARKER(0x80060500u, "SCUS_942.40");
    /* sf-actor-admission-required-lookup repair */
    if (!sf_path_record_native(identity, &unused, &descriptor))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 80060500: actor lookup failed for %d\n", identity));
        abort();
    }
    if (!descriptor)
    {
        root = r_u32(0x80115CCC);
        actor = r_u32(root + 76u * (uint32)identity + 52);
        counter = r_u8(actor + 35);
        w_u8(actor + 35, counter | 2);
        return 0;
    }
    if (r_u8(0x80116B1C))
        return 0;
    recent = r_s16(0x801167A4);
    if (recent >= 0)
    {
        frame = r_u32(0x80116A88);
        last_frame = r_u32(0x801167A8);
        if (frame - last_frame < 20u)
        {
            if (recent != identity)
                return 0;
            w_u16(0x801167A4, 0xFFFF);
            goto publish;
        }
    }
    if (r_u8(0x801169FC) && r_s16(0x80130C88) == 7)
    {
        allowed = 0;
        if (identity != r_s16(0x80116AAE))
            return 0;
        root = r_u32(0x80116A60);
        counter = r_u8(0x80116988);
        limit = r_s16(root + 82);
        if ((sint32)counter < limit)
            allowed = 1;
        else if (r_s16(0x80116A7C) < 0)
            sub_8005FD4C(0, identity);
        goto publish;
    }
    root = r_u32(0x80116A60);
    counter = r_u8(0x80116988);
    limit = r_s16(root + 82);
    if ((sint32)counter < limit)
        goto publish;
    if (r_s16(0x80116A7C) < 0)
    {
        level = r_u16(0x80130C88);
        if ((uint32)level - 11u < 2u || (sint16)level == 13)
        {
            type = 666;
            if (identity != 666)
            {
                root = r_u32(0x80115CCC);
                type_index = r_u32(root + 76u * (uint32)identity);
                root = r_u32(0x80116B98);
                type = r_s16(root + 20u * type_index);
            }
            if (type == 101 || type == 92)
                force = 1;
        }
        sub_8005FD4C(force, identity);
    }
    allowed = 0;
publish:
    if (allowed)
    {
        counter = r_u8(0x80116988);
        frame = r_u32(0x80116A88);
        w_u8(0x80116988, counter + 1);
        w_u32(0x801168CC, frame);
    }
    return allowed;
}

static sint32 sf_contact_separation_values(sint32 a1, sint32 a2, sint32 a3, uint32 a4, uint32 *native_response)
{
    uint32 actor = (uint32)a1;
    uint32 list = (uint32)a2;
    uint32 cursor = list;
    uint32 sum[4];
    uint32 selected = 0u;
    uint32 index;
    uint32 item;
    uint32 values[3];
    sint32 threshold;
    sint32 length;
    sint32 factor = 52428;
    sint32 result;
    sum[0] = r_u32(0x800122D4u);
    sum[1] = r_u32(0x800122D8u);
    sum[2] = r_u32(0x800122DCu);
    sum[3] = r_u32(0x800122E0u);
    for (index = 0u; (sint32)index < a3; ++index, cursor += 4u)
    {
        item = r_u32(cursor);
        threshold = r_s32(actor + 0x24u);
        if (r_s32(item + 0x48u) >= threshold)
        {
            sum[0] += r_u32(item + 0x44u);
            item = r_u32(cursor);
            sum[1] += r_u32(item + 0x48u);
            item = r_u32(cursor);
            ++selected;
            sum[2] += r_u32(item + 0x4Cu);
        }
    }
    result = (sint32)selected < 2;
    if ((sint32)selected <= 0)
        return result;
    if ((sint32)selected >= 2)
    {
        sf_vector_length_native(sum, &length);
        if (!length)
            xport_mips_break(7u);
        factor = 214745088 / length;
    }
    factor = (sint32)(0u - (uint32)factor);
    cursor = list;
    for (index = 0u; (sint32)index < a3; ++index, cursor += 4u)
    {
        item = r_u32(cursor);
        threshold = r_s32(actor + 0x24u);
        if (r_s32(item + 0x48u) >= threshold)
        {
            values[0] = (uint32)sub_800C6D4C(r_s32(item + 0x44u), factor);
            item = r_u32(cursor);
            values[1] = (uint32)sub_800C6D4C(r_s32(item + 0x48u), factor);
            item = r_u32(cursor);
            values[2] = (uint32)sub_800C6D4C(r_s32(item + 0x4Cu), factor);
            {
                if (native_response)
                    native_response[0] = (native_response ? native_response[0] : r_u32(a4)) + values[0];
                else
                    w_u32(a4, (native_response ? native_response[0] : r_u32(a4)) + values[0]);
            }
            {
                if (native_response)
                    native_response[1] = (native_response ? native_response[1] : r_u32(a4 + 4u)) + values[1];
                else
                    w_u32(a4 + 4u, (native_response ? native_response[1] : r_u32(a4 + 4u)) + values[1]);
            }
            {
                if (native_response)
                    native_response[2] = (native_response ? native_response[2] : r_u32(a4 + 8u)) + values[2];
                else
                    w_u32(a4 + 8u, (native_response ? native_response[2] : r_u32(a4 + 8u)) + values[2]);
            }
        }
        result = (sint32)(index + 1u) < a3;
    }
    return result;
}

sint32 sub_800732D8(sint32 a1, sint32 a2, sint32 a3, uint32 a4)
{
    FUNCTION_MARKER(0x800732D8u, "SCUS_942.40");
    return sf_contact_separation_values(a1, a2, a3, a4, NULL);
}

uint32 sf_contact_separation_native(uint32 properties, uint32 contacts, sint32 count, uint32 response[3])
{
    return (uint32)sf_contact_separation_values((sint32)properties, (sint32)contacts, count, 0, response);
}

sint32 sub_80022120(void)
{
    FUNCTION_MARKER(0x80022120u, "SCUS_942.40");
    if ((uint8)(r_u8(0x80119234u) + 1u) >= 2u)
    {
        uint32 camera = r_u32(0x80115D84u);
        uint32 position[3];
        position[0] = r_u32(r_u32(r_u32(camera)) + 20u);
        uint32 y = r_u32(r_u32(r_u32(camera)) + 24u);
        position[2] = r_u32(r_u32(r_u32(camera)) + 28u);
        position[1] = 0u - y;
        sint32 coefficient_x = r_s16(r_u32(r_u32(camera)) + 4u);
        sint32 coefficient_y = r_s16(r_u32(r_u32(camera)) + 10u);
        sint32 coefficient_z = r_s16(r_u32(r_u32(camera)) + 16u);
        coefficient_y = -coefficient_y;
        uint32 dx = (uint32)sub_800C6D4C(coefficient_x, 32);
        uint32 dy = (uint32)sub_800C6D4C(coefficient_y, 32);
        uint32 dz = (uint32)sub_800C6D4C(coefficient_z, 32);
        position[0] += dx;
        position[1] += dy;
        position[2] += dz;
        uint32 object = r_u32(0x8011922Cu);
        sf_model_set_position_native(r_u32(object + 12u), 0u, position);
    }
    uint32 mode = r_u32(0x80119230u);
    if (!mode)
        return 0;
    uint32 model;
    uint32 have_model = sf_model_object_native(r_u32(0x80115D84u), &model);
    mode = r_u32(0x80119230u);
    if (!mode)
        return 0;
    if (!have_model)
    {
        /* authorized repair: reject an unproduced model before first use */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80022120: missing required camera model\n"));
        abort();
    }
    if ((sint32)mode < 0)
    {
        for (uint32 index = 0u; index < 13u; ++index)
            sub_800C7BB0(model, 0x80130D38u + 32u * index);
        mode = r_u32(0x80119230u);
        if ((sint32)mode < 0)
            mode = 0u - mode;
    }
    else
    {
        for (uint32 index = 0u; index < 13u; ++index)
            sub_800C7BF8(model, 0x80130D38u + 32u * index);
        mode = 0u - r_u32(0x80119230u);
    }
    w_u32(0x80119230u, mode);
    return (sint32)mode;
}

sint32 sub_80078DF4(void)
{
    FUNCTION_MARKER(0x80078DF4u, "SCUS_942.40");
    uint32 index = 0u;
    uint32 output = 0x8012C170u;
    uint32 count;
    w_u32(0x80116B74u, 0u);
    sub_80077BFC(0x8010E1ECu);
    count = r_u32(0x801169ACu);
    if (count)
    {
        do
        {
            uint32 x = r_u32(output + 32u);
            sint32 y = r_s32(output + 36u);
            uint32 category = r_u32(output + 8u);
            sint32 z = r_s32(output + 40u);
            uint8 special = category == 1u;
            uint32 depth = (uint32)sub_80077B48((uint16)x, y, z);
            uint8 near_filter = r_u8(0x80116B88u);
            w_u32(output + 4u, depth);
            if (!near_filter || r_u32(output + 8u) != 0u || depth >= 80u)
            {
                if (special)
                {
                    uint32 object = r_u32(output + 72u);
                    uint32 identity = r_u16(object + 20u) & 0x3FFu;
                    uint32 actors = r_u32(0x80115CCCu);
                    uint32 actor = r_u32(actors + 76u * identity + 52u);
                    if (actor && r_u8(actor + 34u) - 1u < 2u)
                    {
                        uint32 actor_object = r_u32(actor + 8u);
                        uint32 matrix = r_u32(actor_object + 12u);
                        x = r_u32(matrix + 20u);
                        y = r_s32(matrix + 24u);
                        z = r_s32(matrix + 28u);
                        depth = (uint32)sub_80077B48((uint16)x, (sint32)(0u - (uint32)y), z);
                        w_u32(output + 4u, depth);
                    }
                }
                depth = r_u32(output + 4u);
                if (depth >= 33u && special)
                    w_u32(output + 4u, depth - 32u);
                if (r_u32(output + 4u))
                {
                    uint32 accepted = r_u32(0x80116B74u);
                    w_u32(0x80116B74u, accepted + 1u);
                    w_u32(0x80130F10u + 4u * accepted, output);
                }
            }
            count = r_u32(0x801169ACu);
            ++index;
            output += 80u;
        } while (index < count);
    }
    count = r_u32(0x80116B74u);
    if (count < 2u)
        return 1;
    for (;;)
    {
        uint32 swaps = 0u;
        uint32 left = 0x80130F10u;
        uint32 right = 0x80130F14u;
        uint32 limit = r_u32(0x80116B74u) - 1u;
        index = 0u;
        do
        {
            uint32 first = r_u32(left);
            uint32 second = r_u32(right);
            uint32 first_depth = r_u32(first + 4u);
            uint32 second_depth = r_u32(second + 4u);
            if (second_depth < first_depth)
            {
                ++swaps;
                w_u32(left, second);
                w_u32(right, first);
            }
            right += 4u;
            ++index;
            left += 4u;
        } while (index < limit);
        if (!swaps)
            return 0;
    }
}

sint32 sub_80071384(uint32 actor)
{
    uint32 pose;
    uint32 state;
    uint32 mode;
    uint32 pending;
    FUNCTION_MARKER(0x80071384u, "SCUS_942.40");
    if (actor == 0u)
        return 0;
    pose = r_u32(actor + 12u);
    if (pose == 0u)
        return 0;
    if (r_u32(pose + 416u) == 0u)
        return 0;
    w_u32(pose + 404u, r_u32(pose + 404u) & 0xFFEFFFFFu);
    pose = r_u32(actor + 12u);
    w_u32(pose + 404u, r_u32(pose + 404u) & 0xFFFFFFFBu);
    pose = r_u32(actor + 12u);
    w_u32(pose + 404u, r_u32(pose + 404u) & 0xFFFFFFFDu);
    state = r_u32(r_u32(actor + 12u) + 416u);
    mode = r_u32(state);
    if (mode == 1u)
        sub_8006ED44(actor);
    else if (mode == 3u)
        sub_8006F8A0((sint32)actor);
    else
        return 0;
    sub_8006F8C0((sint32)actor);
    state = r_u32(r_u32(actor + 12u) + 416u);
    w_u32(state + 12u, 0u);
    w_u32(state + 16u, 0u);
    w_u32(state + 20u, 0u);
    w_u8(state + 28u, 1u);
    w_u8(state + 29u, 1u);
    w_u8(state + 30u, 1u);
    w_u8(state + 31u, 1u);
    pose = r_u32(actor + 12u);
    pending = pose + 388u;
    if (r_u32(pending) != 0u || r_u32(pending + 4u) != 0u || r_u32(pending + 8u) != 0u)
    {
        uint32 x = r_u32(pending);
        uint32 z = r_u32(pending + 8u);
        uint32 y;
        uint32 index;
        w_u32(pending, x << 12);
        y = r_u32(pending + 4u);
        w_u32(pending + 8u, z << 12);
        w_u32(pending + 4u, y << 12);
        for (index = 0u; index < 3u; ++index)
        {
            uint32 addition;
            uint32 velocity;
            pose = r_u32(actor + 12u);
            addition = r_u32(pending + 4u * index);
            velocity = r_u32(pose + 80u + 4u * index);
            w_u32(pose + 80u + 4u * index, velocity + addition);
        }
        w_u32(pending, 0u);
        w_u32(pending + 4u, 0u);
        w_u32(pending + 8u, 0u);
    }
    if ((r_u8(r_u32(actor + 8u) + 10u) & 2u) != 0u || r_u32(r_u32(r_u32(actor + 12u) + 416u)) == 1u)
        sub_80048F3C((sint32)actor, 1, 0);
    sub_8006FC48((sint32)actor);
    return 1;
}

sint32 sub_800243FC(sint16 identity, uint8 enabled)
{
    uint32 objects, player, entity, flags, contact, kind, material, channel, phase;
    uint32 block, model, body, vector[4];
    sint16 volume, pan;
    FUNCTION_MARKER(0x800243FCu, "SCUS_942.40");
    objects = r_u32(0x80115CCCu);
    player = r_u32(0x80116AB0u);
    entity = r_u32(objects + 76u * (uint32)(sint32)identity + 52u);
    if ((uint32)(sint32)identity == player)
    {
        flags = r_u32(r_u32(entity + 16u));
        if (!(flags & 0x100000u))
        {
            contact = r_u32(r_u32(r_u32(entity + 12u) + 416u) + 60u);
            if (contact)
            {
                kind = r_u32(contact);
                material = r_u32(contact + 4u);
                material -= kind == 4 ? 2u : 13u;
                channel = r_u8(0x8013C590u + (r_u8(material) & 31u)) + (enabled != 0);
                sub_8006BC98(0, channel, entity, 0);
            }
        }
        phase = r_u32(0x80116A00u);
        if (phase == 1)
        {
            sf_park_batch_62.sub_80148804(enabled);
            phase = r_u32(0x80116A00u);
        }
    }
    else
    {
        flags = r_u32(r_u32(entity + 16u));
        if (!(flags & 0x100000u))
        {
            channel = r_u8(0x8013C590u) + (enabled != 0);
            if (flags & 4)
            {
                sf_sound_spatial_native(0, channel, entity, 0, &volume, &pan);
                volume = (sint16)(volume >> 1);
                sub_8006C0E8(0, channel, (uint32)(sint32)volume, (uint32)(sint32)pan);
            }
            else
                sub_8006BC98(0, channel, entity, 0);
        }
        phase = r_u32(0x80116A00u);
    }
    if (phase != 2)
        return 2;
    block = r_u32(r_u32(entity + 8u) + 24u);
    model = r_u32(block + (enabled ? 28u : 4u));
    block = sub_8003A02C(enabled == 0);
    body = r_u32(entity + 12u);
    vector[0] = r_u32(body + 336u);
    vector[1] = r_u32(body + 340u);
    vector[2] = r_u32(body + 344u);
    vector[3] = r_u32(body + 348u);
    return sf_transform_quad_native(model, block, vector);
}
