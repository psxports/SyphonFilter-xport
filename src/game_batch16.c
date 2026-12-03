#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>

uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

/* TODO Resolve external dependency signatures */

static sint32 sf_paired_motion_values(sint32 a1, sint32 a2, uint32 a3, uint32 a4, uint32 *native_relative, uint32 *native_velocity)
{
    uint32 actor = (uint32)a1;
    uint32 other = (uint32)a2;
    uint32 pose = r_u32(actor + 12u);
    uint32 first[4];
    uint32 velocity[4];
    uint32 second[4];
    uint32 other_velocity[4];
    sint32 weighted_first[3];
    sint32 weighted_second[3];
    sint32 common[3];
    uint32 change[3];
    sint32 factor;
    sint32 other_factor;
    sint32 ratio;
    uint32 next_y;
    uint32 old_z;

    first[0] = r_u32(pose + 0x60u);
    first[1] = r_u32(pose + 0x64u);
    first[2] = r_u32(pose + 0x68u);
    first[3] = r_u32(pose + 0x6Cu);
    pose = r_u32(actor + 12u);
    velocity[0] = r_u32(pose + 0x70u);
    velocity[1] = r_u32(pose + 0x74u);
    velocity[2] = r_u32(pose + 0x78u);
    velocity[3] = r_u32(pose + 0x7Cu);
    factor = r_s32(r_u32(actor + 12u) + 0x104u);
    if (factor == 4096)
    {
        weighted_first[0] = (sint32)first[0];
        weighted_first[1] = (sint32)first[1];
        weighted_first[2] = (sint32)first[2];
    }
    else
    {
        weighted_first[0] = sub_800C6D4C((sint32)first[0], factor);
        weighted_first[1] = sub_800C6D4C((sint32)first[1], factor);
        weighted_first[2] = sub_800C6D4C((sint32)first[2], factor);
    }
    if (other && (pose = r_u32(other + 12u)) != 0)
    {
        second[0] = r_u32(pose + 0x60u);
        second[1] = r_u32(pose + 0x64u);
        second[2] = r_u32(pose + 0x68u);
        second[3] = r_u32(pose + 0x6Cu);
        pose = r_u32(other + 12u);
        other_velocity[0] = r_u32(pose + 0x70u);
        other_velocity[1] = r_u32(pose + 0x74u);
        other_velocity[2] = r_u32(pose + 0x78u);
        other_velocity[3] = r_u32(pose + 0x7Cu);
        {
            if (native_relative)
                native_relative[0] = first[0] - second[0];
            else
                w_u32(a3, first[0] - second[0]);
        }
        {
            if (native_relative)
                native_relative[1] = first[1] - second[1];
            else
                w_u32(a3 + 4u, first[1] - second[1]);
        }
        {
            if (native_relative)
                native_relative[2] = first[2] - second[2];
            else
                w_u32(a3 + 8u, first[2] - second[2]);
        }
        other_factor = r_s32(r_u32(other + 12u) + 0x104u);
        if (other_factor > 0)
        {
            if (other_factor == 4096)
            {
                weighted_second[0] = (sint32)second[0];
                weighted_second[1] = (sint32)second[1];
                weighted_second[2] = (sint32)second[2];
            }
            else
            {
                weighted_second[0] = sub_800C6D4C((sint32)second[0], other_factor);
                weighted_second[1] = sub_800C6D4C((sint32)second[1], other_factor);
                weighted_second[2] = sub_800C6D4C((sint32)second[2], other_factor);
            }
            common[0] = (sint32)((uint32)weighted_first[0] + (uint32)weighted_second[0]);
            common[1] = (sint32)((uint32)weighted_first[1] + (uint32)weighted_second[1]);
            common[2] = (sint32)((uint32)weighted_first[2] + (uint32)weighted_second[2]);
            ratio = sub_800C6D90(factor, (sint32)((uint32)factor + (uint32)other_factor));
            common[0] = sub_800C6D4C(common[0], ratio);
            common[1] = sub_800C6D4C(common[1], ratio);
            common[2] = sub_800C6D4C(common[2], ratio);
        }
        else if (factor == 4096)
        {
            common[0] = (sint32)second[0];
            common[1] = (sint32)second[1];
            common[2] = (sint32)second[2];
        }
        else
        {
            common[0] = sub_800C6D4C((sint32)second[0], factor);
            common[1] = sub_800C6D4C((sint32)second[1], factor);
            common[2] = sub_800C6D4C((sint32)second[2], factor);
        }
    }
    else
    {
        {
            if (native_relative)
                native_relative[0] = first[0];
            else
                w_u32(a3, first[0]);
        }
        {
            if (native_relative)
                native_relative[1] = first[1];
            else
                w_u32(a3 + 4u, first[1]);
        }
        {
            if (native_relative)
                native_relative[2] = first[2];
            else
                w_u32(a3 + 8u, first[2]);
        }
        {
            if (native_relative)
                native_relative[3] = first[3];
            else
                w_u32(a3 + 12u, first[3]);
        }
        common[0] = 0;
        common[1] = 0;
        common[2] = 0;
    }
    change[0] = (uint32)common[0] - (uint32)weighted_first[0];
    change[1] = (uint32)common[1] - (uint32)weighted_first[1];
    change[2] = (uint32)common[2] - (uint32)weighted_first[2];
    if (factor == 4096)
    {
        {
            if (native_velocity)
                native_velocity[0] = velocity[0];
            else
                w_u32(a4, velocity[0]);
        }
        {
            if (native_velocity)
                native_velocity[1] = velocity[1];
            else
                w_u32(a4 + 4u, velocity[1]);
        }
        {
            if (native_velocity)
                native_velocity[2] = velocity[2];
            else
                w_u32(a4 + 8u, velocity[2]);
        }
        {
            if (native_velocity)
                native_velocity[3] = velocity[3];
            else
                w_u32(a4 + 12u, velocity[3]);
        }
    }
    else
    {
        {
            if (native_velocity)
                native_velocity[0] = (uint32)sub_800C6D4C((sint32)velocity[0], factor);
            else
                w_u32(a4, (uint32)sub_800C6D4C((sint32)velocity[0], factor));
        }
        {
            if (native_velocity)
                native_velocity[1] = (uint32)sub_800C6D4C((sint32)velocity[1], factor);
            else
                w_u32(a4 + 4u, (uint32)sub_800C6D4C((sint32)velocity[1], factor));
        }
        {
            if (native_velocity)
                native_velocity[2] = (uint32)sub_800C6D4C((sint32)velocity[2], factor);
            else
                w_u32(a4 + 8u, (uint32)sub_800C6D4C((sint32)velocity[2], factor));
        }
    }
    {
        if (native_velocity)
            native_velocity[0] = (native_velocity ? native_velocity[0] : r_u32(a4)) - change[0];
        else
            w_u32(a4, (native_velocity ? native_velocity[0] : r_u32(a4)) - change[0]);
    }
    next_y = (native_velocity ? native_velocity[1] : r_u32(a4 + 4u)) - change[1];
    old_z = (native_velocity ? native_velocity[2] : r_u32(a4 + 8u));
    {
        if (native_velocity)
            native_velocity[1] = next_y;
        else
            w_u32(a4 + 4u, next_y);
    }
    {
        if (native_velocity)
            native_velocity[2] = old_z - change[2];
        else
            w_u32(a4 + 8u, old_z - change[2]);
    }
    return 1;
}

sint32 sub_80072274(sint32 a1, sint32 a2, uint32 a3, uint32 a4)
{
    FUNCTION_MARKER(0x80072274u, "SCUS_942.40");
    return sf_paired_motion_values(a1, a2, a3, a4, NULL, NULL);
}

sint32 sf_paired_motion_native(uint32 actor, uint32 other, uint32 relative[4], uint32 velocity[4])
{
    return sf_paired_motion_values((sint32)actor, (sint32)other, 0, 0, relative, velocity);
}

sint32 sub_8005A694(sint32 a1)
{
    uint32 actor = (uint32)a1, state, flags, record, category, distance = 3200;
    uint32 x, y, z, origin_x, origin_y, origin_z, dot, random;
    sint32 selected, target, identity, range, decision;
    FUNCTION_MARKER(0x8005A694u, "SCUS_942.40");
    state = r_u32(actor + 28u);
    flags = r_u32(state + 32u);
    if ((flags & 0x4000u) && r_s16(r_u32(actor + 20u)) >= 0)
    {
        selected = 6;
        goto finish;
    }
    if (!(flags & 3u) && (!(flags & 0x08000000u) || !r_u8(state + 72u)) && !(flags & 8u))
    {
        selected = 6;
        if (r_u8(state + 72u))
        {
            selected = 7;
            if (r_s16(state + 44u) < 800 && (r_u32(state + 32u) & 0x2000u) && r_u8(state + 71u) >= 80u && (r_u16(actor + 2u) & 1u) && !r_u8(0x8011691Cu))
                selected = 6;
        }
        goto finish;
    }
    selected = 7;
    if (r_s16(0x80130C88u) != 13)
        goto finish;
    target = r_s16(r_u32(actor + 20u));
    if (target >= 0)
    {
        record = r_u32(0x80115CCCu) + 76u * (uint32)target;
        sf_spatial_distance_guest_native(0x8011E660u, r_u32(r_u32(record + 52u) + 12u), &distance);
    }
    identity = r_s16(actor + 2u);
    record = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    if (!r_u8(record + 36u))
    {
        category = r_u32(record + 36u) & 0x3000u;
        if (category != 0x1000u && category != 0x2000u && ((sint32)distance < 480 || (sint32)(r_u32(r_u32(r_u32(0x80116B9Cu) + 20u) + 212u) & 0xFFFF3FFFu) >= 2744))
        {
            if (r_s16(r_u32(actor + 20u)) < 0)
                goto facing;
            category = r_u8(0x801167C8u);
            w_u32(0x80115FF8u, 1);
            selected = 5;
            if (!category)
            {
                random = (uint32)randPSX();
                if ((random & 15u) < 13u)
                    sub_8006C620((random & 1u) | 0x120u, a1, 0);
                w_u8(0x801167C8u, 1);
            }
            goto publish;
        }
    }
    if (r_s16(r_u32(actor + 20u)) < 0 || (sint32)distance >= 1601)
    {
    facing:
        x = r_u32(0x8011E660u);
        origin_x = r_u32(0x8011E650u);
        origin_y = r_u32(0x8011E654u);
        origin_z = r_u32(0x8011E658u);
        w_u32(0x8011CEB8u, x - origin_x);
        y = r_u32(0x8011E664u);
        z = r_u32(0x8011E668u);
        w_u32(0x8011CEBCu, y - origin_y);
        w_u32(0x8011CEC0u, z - origin_z);
        w_u32(0x8011CEBCu, 0);
        sub_800C720C(0x8011CEB8u, 0x8011CEB8u);
        x = r_u32(0x8011CEB8u);
        dot = x * r_u32(state);
        z = r_u32(0x8011CEC0u);
        dot += z * r_u32(state + 8u);
        if ((sint32)dot < 0 || r_s16(state + 44u) < 320)
        {
            w_u32(0x80115FF8u, 0xFFFFFFFFu);
            selected = 7;
            goto publish;
        }
    }
    range = r_s16(state + 44u);
    selected = 5;
    if (range < 1601)
    {
        selected = 7;
        if (range >= 641)
        {
            w_u32(0x80115FF8u, 1);
            selected = 6;
        }
    }
publish:
    identity = r_s16(actor + 2u);
    record = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    category = r_u8(record + 36u);
    if (!category)
    {
        flags = r_u32(record + 36u) & 0x3000u;
        category = flags == 0x1000u || flags == 0x2000u;
    }
    if (category && r_s32(0x80115FF8u) >= 0)
        goto finish;
    decision = r_s32(0x80115FF8u);
    if (decision > 0)
    {
        if (r_u8(r_u32(actor + 16u) + 8u) != 2u && !(r_u32(state + 32u) & 0x10000u))
        {
            sub_80028F3C(r_s16(actor + 2u), 10);
            w_u32(state + 32u, r_u32(state + 32u) | 0x10000u);
        }
    }
    else if (decision < 0)
        sub_80059108(a1);
finish:
    w_u8(state + 70u, (uint8)selected);
    return selected;
}

static void sf_inventory_copy_matrix(uint32 destination, uint32 source)
{
    uint32 first, second, third, fourth, offset;
    for (offset = 0; offset < 32; offset += 16)
    {
        first = r_u32(source + offset);
        second = r_u32(source + offset + 4);
        third = r_u32(source + offset + 8);
        fourth = r_u32(source + offset + 12);
        w_u32(destination + offset, first);
        w_u32(destination + offset + 4, second);
        w_u32(destination + offset + 8, third);
        w_u32(destination + offset + 12, fourth);
    }
    w_u32(destination + 32, r_u32(source + 32));
}

sint32 sub_80045F84(sint32 entity, uint8 mode)
{
    uint32 index, slot, object, flags, root, found, source, matrix, row, kind, value, selected;
    uint32 record = (uint32)entity;
    sint32 retained = -1, identity, result;
    FUNCTION_MARKER(0x80045F84, "SCUS_942.40");
    for (index = 0; index < 30; ++index)
    {
        slot = 0x8012B828 + 4 * index;
        matrix = 0x8011C97C + 36 * index;
        if (r_u32(slot) != record)
            continue;
        object = r_u32(0x80127CE8 + 4 * index);
        flags = r_u8(object + 10);
        w_u32(object + 24, 0);
        w_u8(object + 9, 17);
        w_u32(object + 24, 0);
        w_u8(object + 10, (uint8)(flags & 0xEF));
        if (!mode)
        {
            root = r_u32(0x80115D84);
            w_u32(slot, 0xFFFFFFFF);
            w_u32(object + 12, 0);
            sub_800C8218(r_s32(root), object);
            continue;
        }
        found = (uint32)sub_800CCCD4(r_u32(object + 12) + 20);
        if (found)
        {
            source = r_u32(r_u32(found + 16) + 32);
            retained = r_s16(source + 2);
            w_u32(slot, (uint32)retained);
            source = r_u32(object + 12);
            sf_inventory_copy_matrix(matrix, source);
            w_u32(matrix + 32, 0);
            w_u32(object + 12, matrix);
            w_u16(matrix, 0);
            w_u16(matrix + 12, 0);
            w_u16(matrix + 8, 0);
            w_u16(matrix + 10, 0);
            sub_800EA514(matrix, matrix);
            value = r_u32(r_u32(record + 12) + 300);
            w_u32(matrix + 24, 0 - (value + 40));
            identity = r_s16(record + 2);
            row = r_u32(0x80115CCC) + 76 * (uint32)identity;
            kind = r_u8(row + 36);
            if (!kind)
            {
                flags = r_u32(row + 36) & 0x3000;
                kind = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
            }
            w_u16(object + 22, (uint16)kind);
        }
        else
        {
            root = r_u32(0x80115D84);
            w_u32(slot, 0xFFFFFFFF);
            w_u32(object + 12, 0);
            sub_800C8218(r_s32(root), object);
        }
        identity = r_s16(record + 2);
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        w_u8(row + 36, 0);
    }
    if (!mode)
        return 0;
    identity = r_s16(record + 2);
    if ((uint32)identity != r_u32(0x80116AB0))
    {
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        if (!(r_u32(row + 36) & 0x4000))
            return 0;
    }
    source = r_u32(record + 24);
    result = r_s16(source + 6);
    if (!result)
        return result;
    result = r_s16(source + 8);
    if (result > 0)
        return result;
    if (retained < 0)
    {
        source = r_u32(r_u32(record + 8) + 12);
        result = sub_800CCCD4(source + 20);
        if (result)
        {
            source = r_u32(r_u32((uint32)result + 16) + 32);
            result = (sint32)source;
            retained = r_s16(source + 2);
        }
        if (retained < 0)
            return result;
    }
    object = sf_inventory_slot_native(retained, &selected);
    source = r_u32(r_u32(r_u32(record + 8) + 24) + 52);
    matrix = 0x8011C97C + 36 * selected;
    sf_inventory_copy_matrix(matrix, source);
    root = r_u32(record + 12);
    value = r_u32(root + 300);
    w_u32(matrix + 32, 0);
    w_u32(matrix + 24, 0 - (value + 40));
    w_u16(object + 22, 128);
    identity = r_s16(record + 2);
    if ((uint32)identity != r_u32(0x80116AB0))
    {
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        flags = r_u32(row + 36);
        w_u32(row + 36, flags & 0xFFFFBFFF);
    }
    value = r_u32(0x801168E0);
    root = r_u32(0x80115D84);
    w_u32(object + 16, value);
    return sub_800C818C(r_s32(root), (sint32)object);
}

sint32 sub_8001E350(void)
{
    MATRIX matrix;
    uint32 camera, index, orientation[4], rotation_flag, scale_flag;
    uint32 rotation_x, rotation_y, rotation_z, scale, base_flag;
    uint32 offsets[3], position[4], base[4], current[4];
    SVECTOR angles;
    sint16 basis[3];
    uint32 delta[3];
    sint32 length;
    FUNCTION_MARKER(0x8001E350u, "SCUS_942.40");
    camera = r_u32(0x80115D84u);
    for (index = 0u; index < 4u; ++index)
        orientation[index] = r_u32(0x800101D0u + 4u * index);
    rotation_flag = r_u32(camera + 0x94Cu);
    rotation_x = r_u32(camera + 0x954u);
    if (rotation_flag)
    {
        rotation_y = r_u32(camera + 0x958u);
        rotation_z = r_u32(camera + 0x95Cu);
        r_u32(camera + 0x960u);
    }
    else
    {
        /* authorized repair: scalar rotation does not produce y and z */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001E350: camera rotation requires a vector record\n"));
        abort();
    }
    angles.vx = (sint16)(0u - rotation_x);
    angles.vy = (sint16)rotation_y;
    angles.vz = (sint16)(0u - rotation_z);
    RotMatrixYXZ(&angles, &matrix);
    basis[0] = matrix.m[0][2];
    camera = r_u32(0x80115D84u);
    matrix.m[0][1] = (sint16)(0u - (uint32)(uint16)matrix.m[0][1]);
    matrix.m[1][2] = (sint16)(0u - (uint32)(uint16)matrix.m[1][2]);
    matrix.m[1][0] = (sint16)(0u - (uint32)(uint16)matrix.m[1][0]);
    matrix.m[2][1] = (sint16)(0u - (uint32)(uint16)matrix.m[2][1]);
    basis[1] = matrix.m[1][2];
    basis[2] = matrix.m[2][2];
    scale_flag = r_u32(camera + 0x808u);
    scale = r_u32(camera + 0x810u);
    if (scale_flag)
    {
        /* retain guest reads without the original saved-register overwrite */
        (void)r_u32(camera + 0x814u);
        (void)r_u32(camera + 0x818u);
        (void)r_u32(camera + 0x81Cu);
    }
    for (index = 0u; index < 3u; ++index)
        offsets[index] = (uint32)sub_800C6D4C(basis[index], (sint32)scale);
    sub_800189FC((sint32)r_u32(0x80115D84u), 0, 1, 1);
    camera = r_u32(0x80115D84u);
    for (index = 0u; index < 4u; ++index)
        current[index] = r_u32(camera + 0xD1Cu + 4u * index);
    uint32 global_x = r_u32(0x8011921Cu);
    uint32 global_y = r_u32(0x80119220u);
    uint32 global_z = r_u32(0x80119224u);
    position[0] = current[0] + global_x - offsets[0];
    position[1] = current[1] + global_y - offsets[1];
    position[2] = current[2] + global_z - offsets[2];
    /* authorized repair: define the otherwise unproduced fourth word */
    position[3] = 0u;
    if (r_u32(0x801191ECu) == 1u)
    {
        camera = r_u32(0x80115D84u);
        base_flag = r_u32(camera + 0x1B4u);
        /* scalar base reuses produced rotation words in the original */
        base[0] = r_u32(camera + 0x1ECu);
        if (base_flag)
        {
            base[1] = r_u32(camera + 0x1F0u);
            base[2] = r_u32(camera + 0x1F4u);
            base[3] = r_u32(camera + 0x1F8u);
        }
        else
        {
            uint32 rotation_words[4];
            memcpy(rotation_words, &matrix, sizeof(rotation_words));
            base[1] = rotation_words[1];
            base[2] = rotation_words[2];
            base[3] = rotation_words[3];
        }
        for (index = 0u; index < 3u; ++index)
            delta[index] = base[index] - position[index];
        sf_vector_length_native(delta, &length);
        if (length < 17)
        {
            for (index = 0u; index < 4u; ++index)
                position[index] = base[index];
        }
        else
        {
            sint32 normalized[3];
            for (index = 0u; index < 3u; ++index)
                normalized[index] = (sint32)delta[index];
            sf_vector_normalize_native(normalized);
            for (index = 0u; index < 3u; ++index)
                delta[index] = (uint32)sub_800C6D4C(normalized[index], 16);
            for (index = 0u; index < 3u; ++index)
                position[index] += delta[index];
        }
    }
    camera = r_u32(0x80115D84u);
    orientation[0] = orientation[1] = orientation[2] = 1u;
    for (index = 0u; index < 4u; ++index)
        w_u32(camera + 0xD1Cu + 4u * index, position[index]);
    camera = r_u32(0x80115D84u);
    for (index = 0u; index < 4u; ++index)
        w_u32(camera + 0xD30u + 4u * index, orientation[index]);
    w_u8(r_u32(0x80115D84u) + 0xD40u, 0u);
    sub_80018994((sint32)r_u32(0x80115D84u), 1, 0, 1);
    return 1;
}

sint32 sub_8001EE00(void)
{
    uint32 camera, timer, index, event;
    uint32 position[4], orientation[4], alternate[4], neutral[4];
    uint32 output[4];
    FUNCTION_MARKER(0x8001EE00u, "SCUS_942.40");
    if (r_u8(0x8011921Au) == 1u)
        sub_8001E8A4();
    else
    {
        sub_8001D9A4();
        sub_8001E314();
        sub_8001B51C();
        sub_8001E350();
        /* authorized repair: define the original unproduced fourth input */
        output[3] = 0u;
        sf_camera_offset_position_native(output);
        sub_80020258();
    }
    if (r_u32(0x801191F4u) == 7u && r_u32(0x801191ECu) == 0u)
    {
        for (index = 0u; index < 4u; ++index)
            position[index] = r_u32(0x800101F0u + 4u * index);
        for (index = 0u; index < 4u; ++index)
            orientation[index] = r_u32(0x80010200u + 4u * index);
        camera = r_u32(0x80115D84u);
        for (index = 0u; index < 4u; ++index)
            alternate[index] = r_u32(0x80010210u + 4u * index);
        for (event = 0u; event < 2u; ++event)
        {
            if (event != 0u)
                camera = r_u32(0x80115D84u);
            for (index = 0u; index < 4u; ++index)
                w_u32(camera + 3356u + 4u * index, position[index]);
            camera = r_u32(0x80115D84u);
            for (index = 0u; index < 4u; ++index)
                w_u32(camera + 3376u + 4u * index, orientation[index]);
            w_u8(r_u32(0x80115D84u) + 3392u, 0u);
            sub_80018994((sint32)r_u32(0x80115D84u), 1, event == 0u ? 0 : 3, 5);
        }
        for (index = 0u; index < 4u; ++index)
            neutral[index] = r_u32(0x800101C0u + 4u * index);
        camera = r_u32(0x80115D84u);
        /* authorized repair: the original local fourth word has no producer */
        position[3] = 0u;
        position[0] = position[1] = position[2] = 0xFFFFFFFFu;
        for (index = 0u; index < 4u; ++index)
            w_u32(camera + 3356u + 4u * index, position[index]);
        camera = r_u32(0x80115D84u);
        for (index = 0u; index < 4u; ++index)
            w_u32(camera + 3376u + 4u * index, neutral[index]);
        w_u8(r_u32(0x80115D84u) + 3392u, 0u);
        sub_80018994((sint32)r_u32(0x80115D84u), 1, 2, 5);
        for (event = 0u; event < 2u; ++event)
        {
            camera = r_u32(0x80115D84u);
            position[3] = 0u;
            position[0] = 0u;
            position[1] = event == 0u ? 1630208u : 0xFFFFFFFFu;
            position[2] = 0u;
            for (index = 0u; index < 4u; ++index)
                w_u32(camera + 3356u + 4u * index, position[index]);
            camera = r_u32(0x80115D84u);
            for (index = 0u; index < 4u; ++index)
                w_u32(camera + 3376u + 4u * index, alternate[index]);
            w_u8(r_u32(0x80115D84u) + 3392u, 0u);
            sub_80018994((sint32)r_u32(0x80115D84u), 1, 6, event == 0u ? 4 : 5);
        }
    }
    timer = r_u32(0x80119394u);
    if ((sint32)timer > 0)
        w_u32(0x80119394u, timer - 1u);
    w_u8(0x8011921Au, 0u);
    return 1;
}

sint32 sub_800654F4(uint32 object, uint32 slot)
{
    uint32 routes, state, position, flags, result;
    uint32 first[3], second[3], origin[3], direction[3], i;
    sint32 neighbour;
    volatile sint16 unused_origin_y, unused_neighbour_y;
    uint32 handle;

    FUNCTION_MARKER(0x800654F4u, "SCUS_942.40");
    w_u8(r_u32(object + 28u) + 77u, slot);
    sub_80032784(object, 0x8011CF28u + 216u * slot, 2, 2);
    w_u16(r_u32(object + 20u) + 2u, 1);
    w_u32(r_u32(object + 20u) + 180u, 0);
    w_u32(r_u32(object + 20u) + 184u, 0);
    w_u32(object + 12u, 0x8011D438u + 424u * slot);
    sub_80048884(object, 0, 0, 0, 0);
    w_u32(r_u32(object + 12u) + 408u, 0x8011DE28u + 344u * slot);
    sub_8004A240(object, 30144, 99584, 4096, 819, 819);
    sub_800223E0(object, -1, 1);
    sub_8006E0D8(object, -2147483647, 0, 0, -1, -1);
    w_u32(0x8011E638u + 4u * slot, 160);
    sf_path_record_native_guest(r_s16(object + 2u), &handle, 0x80116798u);

    position = r_u8(r_u32(object + 28u) + 68u);
    routes = r_u32(0x80116798u);
    first[0] = r_s16(routes + 12u * position);
    position = r_u8(r_u32(object + 28u) + 68u);
    first[1] = r_s16(routes + 12u * position + 2u);
    position = r_u8(r_u32(object + 28u) + 68u);
    first[2] = r_s16(routes + 12u * position + 4u);
    position = r_u8(r_u32(object + 28u) + 67u);
    second[0] = r_s16(routes + 12u * position);
    position = r_u8(r_u32(object + 28u) + 67u);
    second[1] = r_s16(routes + 12u * position + 2u);
    position = r_u8(r_u32(object + 28u) + 67u);
    second[2] = r_s16(routes + 12u * position + 4u);
    state = r_u32(r_u32(object + 12u) + 408u);
    w_u8(state + 68u, 1);
    state = r_u32(r_u32(object + 12u) + 408u);
    w_u32(state + 72u, first[0]);
    w_u32(state + 76u, first[1]);
    w_u32(state + 80u, first[2]);
    w_u32(state + 84u, 0u);
    state = r_u32(r_u32(object + 12u) + 408u);
    w_u32(state + 88u, second[0]);
    w_u32(state + 92u, second[1]);
    w_u32(state + 96u, second[2]);
    w_u32(state + 100u, 0u);
    state = r_u32(object + 28u);
    if ((r_u32(state + 32u) & 0x20u) && !r_u8(state + 67u))
    {
        routes = r_u32(0x80116798u);
        origin[0] = r_s16(routes);
        unused_origin_y = r_s16(routes + 2u);
        origin[2] = r_s16(routes + 4u);
        neighbour = 0;
        for (i = 0; i < 3; ++i)
        {
            neighbour = r_s8(routes + 8u + i);
            if (neighbour > 0)
                break;
        }
        if (neighbour <= 0)
        {
            SF_DEBUG_OUTPUT(fputs("800654F4: required positive route neighbor unavailable\n", stderr));
            abort();
        }
        else
        {
            position = routes + 12u * (uint32)neighbour;
            direction[0] = r_s16(position);
            unused_neighbour_y = r_s16(position + 2u);
            direction[2] = r_s16(position + 4u);
        }
        direction[1] = 0;
        direction[0] = origin[0] - direction[0];
        direction[2] = origin[2] - direction[2];
        sf_model_direction_native(r_u32(r_u32(object + 8u) + 12u), 0u, direction, 0u);
    }
    state = r_u32(object + 28u);
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags & ~0x400u);
    result = r_u32(object + 28u);
    w_u8(result + 69u, 0);
    w_u8(0x8011678Cu + slot, 0);
    return (sint32)result;
}

sint32 sub_80029924(uint32 actor, uint32 queue)
{
    FUNCTION_MARKER(0x80029924u, "SCUS_942.40");
    uint32 controller = r_u32(actor + 16u);
    uint32 slots = r_u32(controller + 12u) + 8u;
    uint32 actions = r_u32(controller + 20u);
    uint32 changed;
    do
    {
        uint32 index = 0u;
        changed = 0u;
        if (r_u8(queue))
        {
            for (;;)
            {
                uint32 storage = r_u32(queue + 4u);
                uint32 data_index = r_u32(storage + (index << 2));
                if (data_index)
                {
                    sint32 parameter = 0;
                    uint32 table;
                    uint32 data;
                    uint32 state;
                    uint32 slot_index;
                    sint32 count;
                    controller = r_u32(actor + 16u);
                    table = r_u32(controller + 16u);
                    w_u8(0x80119440u + data_index, 0u);
                    data = table + 44u * data_index;
                    state = controller + 8u;
                    if (r_u32(data + 24u))
                        parameter = sub_800287AC(actor, data, state);
                    w_u32(slots, 0xFFFFFFFFu);
                    for (slot_index = 0u; slot_index < 3u; ++slot_index)
                    {
                        uint32 slot = slots + (slot_index << 2);
                        uint32 component;
                        if (r_u32(slot + 4u) == 255u)
                            continue;
                        for (component = 6u; component < 9u; ++component)
                        {
                            uint8 selector = r_u8(state + 1u);
                            uint32 property = sub_800282C4(data, selector, parameter);
                            uint32 animation = r_u8(property + component);
                            uint32 current = r_u32(slot + 4u);
                            if (current == animation)
                            {
                                w_u32(slots, slot_index);
                                goto slot_found;
                            }
                        }
                    }
                slot_found:
                    if ((uint8)sub_800283E0(actor, data, state))
                    {
                        uint32 immediate = 0u;
                        sub_80029048(actor, data, state, parameter);
                        sub_800284C8(actor, data, state, parameter);
                        if (!actions)
                            immediate = 1u;
                        else
                        {
                            uint32 selected = r_u32(slots);
                            if (selected == 0xFFFFFFFFu || r_u32(slots + (selected << 2) + 16u) != 1u)
                                immediate = 1u;
                        }
                        if (immediate)
                        {
                            uint32 callback = r_u32(data + 28u);
                            if (callback)
                            {
                                sint16 identity = r_s16(actor + 2u);
                                sf_actor_pair_callback_native(callback, identity, data_index);
                            }
                            {
                                uint32 effect = r_u32(data + 32u);
                                if (effect)
                                {
                                    sint32 identity = r_s16(actor + 2u);
                                    sub_80015364(effect & 255u, 2u, identity, identity, 0, 0, 0, 0);
                                }
                            }
                        }
                        changed = 1u;
                        storage = r_u32(queue + 4u);
                        w_u32(storage + (index << 2), 0u);
                    }
                    count = r_s16(slots + 100u);
                    if (count)
                    {
                        if (count > 0)
                        {
                            sint32 event_index = 0;
                            uint32 offset = 104u;
                            do
                            {
                                uint32 entry = slots + offset;
                                uint32 event_data = r_u32(entry + 16u);
                                uint8 selector = r_u8(entry + 9u);
                                sint32 event_parameter = r_s32(entry + 12u);
                                uint32 property = sub_800282C4(event_data, selector, event_parameter);
                                uint32 callback = r_u32(property + 16u);
                                uint32 effect;
                                if (callback)
                                {
                                    uint32 source = r_u32(entry + 16u);
                                    sint16 identity = r_s16(entry);
                                    uint32 kind = r_u8(source + 4u);
                                    sf_actor_pair_callback_native(callback, identity, kind);
                                }
                                effect = r_u8(property + 20u);
                                if (effect)
                                {
                                    sint32 identity = r_s16(actor + 2u);
                                    sub_80015364(effect, 5u, identity, identity, 0, 0, 0, 0);
                                }
                                count = r_s16(slots + 100u);
                                ++event_index;
                                offset += 20u;
                            } while (event_index < count);
                        }
                        w_u16(slots + 100u, 0u);
                    }
                }
                {
                    uint32 count = r_u8(queue);
                    ++index;
                    if (index >= count)
                        break;
                }
            }
        }
    } while (changed);
    w_u8(queue, 0u);
    return 0;
}

sint32 sub_80032340(uint32 actor)
{
    sint32 primary = -1, secondary = -1, candidate, cursor, kind, identity, allowed, facing, distance;
    sint16 primary_limit, secondary_limit = 32000;
    uint32 state, row, target, callback, control, flags, args[1];
    FUNCTION_MARKER(0x80032340u, "SCUS_942.40");
    primary_limit = (sint16)r_u16(0x80116B54u);
    if (r_u8(actor + 34u) == 2)
    {
        state = r_u32(actor + 28u);
        primary = r_s32(0x80116AB0u);
        if (state && (r_u32(state + 32u) & 1u))
            return (sint32)sub_80056F8C(r_s16(actor + 2u));
        if ((r_u32(state + 32u) & 0x100000u) && r_s16(0x80130C88u) == 13)
            return (sint32)sub_80056F8C(r_s16(actor + 2u));
        return primary;
    }
    identity = r_s16(0x801169A0u);
    if (identity >= 0)
        return identity;
    w_u16(0x8011690Eu, 0);
    candidate = -1;
    for (cursor = 0; cursor < 6; ++cursor)
    {
        candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
        if (candidate >= 0)
        {
            w_u16(0x8011690Eu, (uint16)(cursor + 1));
            break;
        }
    }
    while (candidate >= 0)
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)candidate;
        target = r_u32(row + 52u);
        if (target && r_u32(target + 24u))
        {
            kind = candidate == 666 ? 666 : r_s16(r_u32(0x80116B98u) + 20u * r_u32(row));
            allowed = 1;
            if ((uint32)r_s16(actor + 2u) == r_u32(0x80116AB0u))
            {
                allowed = 0;
                if (kind != 53 && kind != 76 && kind != 92)
                {
                    callback = r_u32(0x801169BCu);
                    if (!callback)
                        allowed = 1;
                    else
                    {
                        args[0] = (uint32)(sint32)r_s16(target + 2u);
                        allowed = (uint8)sf_draft_call(callback, 1, args) != 0;
                    }
                }
            }
            if (r_s16(r_u32(target + 24u) + 8u) <= 0 || !allowed)
            {
                control = r_u32(target + 20u);
                flags = r_u32(control + 4u);
                w_u32(control + 4u, flags & 0xFFFFFFFEu);
            }
            if (r_u32(r_u32(target + 20u) + 4u) & 8u)
            {
                identity = r_s16(target + 2u);
                if (identity != r_s16(actor + 2u) && (!r_u8(0x80116B7Cu) || identity != r_s16(r_u32(actor + 20u))))
                {
                    facing = (uint8)sub_80031F2C(actor, identity, 1);
                    if (facing == 1 && r_u8(0x80116B7Cu) && !(r_u32(r_u32(target + 20u) + 4u) & 0x10u))
                        facing = 2;
                    if (facing == 1)
                    {
                        distance = r_s16(r_u32(target + 28u) + 44u);
                        if (distance < primary_limit)
                        {
                            primary = r_s16(target + 2u);
                            primary_limit = (sint16)distance;
                        }
                    }
                    else if (r_u8(0x80116B7Cu) && facing)
                    {
                        distance = r_s16(r_u32(target + 28u) + 44u);
                        if (distance < secondary_limit)
                        {
                            secondary = r_s16(target + 2u);
                            secondary_limit = (sint16)distance;
                        }
                    }
                }
            }
        }
        candidate = -1;
        for (cursor = r_s16(0x8011690Eu); cursor < 6; ++cursor)
        {
            candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
            if (candidate >= 0)
            {
                w_u16(0x8011690Eu, (uint16)(cursor + 1));
                break;
            }
        }
    }
    return primary == -1 && secondary != -1 ? secondary : primary;
}

static sint32 sf_controller_vector_values(uint32 source, uint32 direction, uint8 mode, sint32 *native_source, sint32 *native_direction)
{
    uint32 camera_slot, matrix, index, values[6], result;
    sint32 rotation[9], x_basis[3], z_basis[3], pitch;
    uint16 packed;
    if (mode == 1u && (native_source ? (uint32)native_source[0] : r_u32(source)) == 0u && (native_source ? (uint32)native_source[2] : r_u32(source + 8u)) == 0u)
    {
        {
            if (native_direction)
                native_direction[0] = (sint32)(0u);
            else
                w_u32(direction, 0u);
        }
        {
            if (native_direction)
                native_direction[1] = (sint32)(0u);
            else
                w_u32(direction + 4u, 0u);
        }
        {
            if (native_direction)
                native_direction[2] = (sint32)(0u);
            else
                w_u32(direction + 8u, 0u);
        }
        return 1;
    }
    if (mode == 0u && (native_direction ? (uint32)native_direction[0] : r_u32(direction)) == 0u && (native_direction ? (uint32)native_direction[2] : r_u32(direction + 8u)) == 0u)
    {
        {
            if (native_source)
                native_source[0] = (sint32)(0u);
            else
                w_u32(source, 0u);
        }
        {
            if (native_source)
                native_source[1] = (sint32)(0u);
            else
                w_u32(source + 4u, 0u);
        }
        {
            if (native_source)
                native_source[2] = (sint32)(0u);
            else
                w_u32(source + 8u, 0u);
        }
        return 0;
    }
    camera_slot = r_u32(0x80115D84u);
    for (index = 0u; index < 9u; ++index)
    {
        matrix = r_u32(r_u32(camera_slot));
        packed = r_u16(matrix + 2u * index);
        if ((index & 1u) != 0u)
            packed = (uint16)(0u - (uint32)packed);
        rotation[index] = (sint16)packed;
    }
    x_basis[0] = rotation[0];
    x_basis[1] = 0;
    x_basis[2] = rotation[6];
    z_basis[0] = rotation[2];
    z_basis[1] = 0;
    z_basis[2] = rotation[8];
    pitch = rotation[3];
    if (pitch < 0)
        pitch = -pitch;
    if (pitch < 2896)
    {
        z_basis[0] = -rotation[6];
        z_basis[2] = rotation[0];
    }
    else
    {
        x_basis[0] = rotation[8];
        x_basis[2] = -rotation[2];
    }
    if (mode == 1u)
    {
        values[0] = (uint32)sub_800C6D4C(x_basis[0], (native_source ? native_source[0] : r_s32(source)));
        values[1] = (uint32)sub_800C6D4C(x_basis[1], (native_source ? native_source[0] : r_s32(source)));
        values[2] = (uint32)sub_800C6D4C(x_basis[2], (native_source ? native_source[0] : r_s32(source)));
        values[3] = (uint32)sub_800C6D4C(z_basis[0], (native_source ? native_source[2] : r_s32(source + 8u)));
        values[4] = (uint32)sub_800C6D4C(z_basis[1], (native_source ? native_source[2] : r_s32(source + 8u)));
        values[5] = (uint32)sub_800C6D4C(z_basis[2], (native_source ? native_source[2] : r_s32(source + 8u)));
        {
            if (native_direction)
                native_direction[0] = (sint32)(values[0] + values[3]);
            else
                w_u32(direction, values[0] + values[3]);
        }
        {
            if (native_direction)
                native_direction[1] = (sint32)(values[1] + values[4]);
            else
                w_u32(direction + 4u, values[1] + values[4]);
        }
        result = values[2] + values[5];
        {
            if (native_direction)
                native_direction[2] = (sint32)(result);
            else
                w_u32(direction + 8u, result);
        }
    }
    else
    {
        values[0] = (uint32)sub_800C6D4C((native_direction ? native_direction[0] : r_s32(direction)), x_basis[0]);
        values[1] = (uint32)sub_800C6D4C((native_direction ? native_direction[1] : r_s32(direction + 4u)), x_basis[1]);
        values[2] = (uint32)sub_800C6D4C((native_direction ? native_direction[2] : r_s32(direction + 8u)), x_basis[2]);
        {
            if (native_source)
                native_source[0] = (sint32)(values[0] + values[1] + values[2]);
            else
                w_u32(source, values[0] + values[1] + values[2]);
        }
        {
            if (native_source)
                native_source[1] = (sint32)(0u);
            else
                w_u32(source + 4u, 0u);
        }
        values[3] = (uint32)sub_800C6D4C((native_direction ? native_direction[0] : r_s32(direction)), z_basis[0]);
        values[4] = (uint32)sub_800C6D4C((native_direction ? native_direction[1] : r_s32(direction + 4u)), z_basis[1]);
        result = (uint32)sub_800C6D4C((native_direction ? native_direction[2] : r_s32(direction + 8u)), z_basis[2]);
        {
            if (native_source)
                native_source[2] = (sint32)(values[3] + values[4] + result);
            else
                w_u32(source + 8u, values[3] + values[4] + result);
        }
    }
    return (sint32)result;
}

sint32 sub_80035F4C(uint32 source, uint32 direction, uint8 mode)
{
    FUNCTION_MARKER(0x80035F4Cu, "SCUS_942.40");
    return sf_controller_vector_values(source, direction, mode, NULL, NULL);
}

sint32 sf_controller_vector_guest_native(uint32 movement, sint32 direction[3], uint8 mode)
{
    return sf_controller_vector_values(movement, 0, mode, NULL, direction);
}

sint32 sf_controller_vector_native(sint32 movement[3], sint32 direction[3], uint8 mode)
{
    return sf_controller_vector_values(0, 0, mode, movement, direction);
}

sint32 sub_8006CFBC(sint32 actor_address)
{
    uint32 position[3];
    uint32 distances[6];
    uint32 count = 0u;
    sint32 nearest = 21312;
    sint32 category = 0;
    uint32 matrix;
    sint32 candidate = -1;
    uint32 scan;
    sint32 base = 0;
    uint32 total = 0u;
    FUNCTION_MARKER(0x8006CFBCu, "SCUS_942.40");
    matrix = r_u32(r_u32((uint32)actor_address + 8u) + 12u);
    position[0] = r_u32(matrix + 20u);
    w_u16(0x8011690Eu, 0u);
    position[1] = r_u32(matrix + 24u);
    position[2] = r_u32(matrix + 28u);
    position[1] = 0u - position[1];
    for (scan = 0u; scan < 6u; ++scan)
    {
        candidate = r_s32(0x8012F120u + 4u * scan);
        if (candidate >= 0)
        {
            w_u16(0x8011690Eu, (uint16)(scan + 1u));
            break;
        }
    }
    while (candidate >= 0)
    {
        uint32 other[3];
        uint32 actors = r_u32(0x80115CCCu);
        uint32 actor = r_u32(actors + 76u * (uint32)candidate + 52u);
        uint32 metadata;
        uint32 model;
        uint32 flags;
        sint32 value;
        matrix = r_u32(r_u32(actor + 8u) + 12u);
        other[0] = r_u32(matrix + 20u);
        other[1] = r_u32(matrix + 24u);
        other[2] = r_u32(matrix + 28u);
        other[1] = 0u - other[1];
        metadata = r_u32(actor + 20u);
        model = r_u32(actor + 28u);
        value = (sint32)(r_u32(metadata + 212u) & 0xFFFF3FFFu);
        flags = r_u32(model + 32u);
        if ((flags & 2u) != 0u)
            value = 2744;
        if (category < value)
            category = value;
        if (value > 0)
        {
            uint32 health = r_u32(actor + 24u);
            if (r_s16(health + 8u) > 0)
            {
                uint32 distance;
                sf_spatial_distance_native(position, other, &distance);
                if ((sint32)distance < nearest)
                {
                    nearest = (sint32)distance;
                    if (count != 0u)
                        distances[count] = distances[0];
                    distances[0] = distance;
                }
                else
                    distances[count] = distance;
                if (count < 5u)
                    ++count;
            }
        }
        {
            sint32 cursor = r_s16(0x8011690Eu);
            candidate = -1;
            while (cursor < 6)
            {
                candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
                if (candidate >= 0)
                {
                    w_u16(0x8011690Eu, (uint16)(cursor + 1));
                    break;
                }
                ++cursor;
            }
        }
    }
    if (category == 0)
        base = r_s8(0x8010D01Du);
    else if (category == 1)
        base = r_s8(0x8010D01Eu);
    else if ((uint32)category - 1351u < 0x571u)
        base = r_s8(0x8010D01Fu);
    else if ((uint32)category - 2744u < 0x548u)
        base = r_s8(0x8010D020u);
    else if (category == 4096)
        base = r_s8(0x8010D021u);
    if (count != 0u)
    {
        sint32 divisor = r_s8(0x8010D01Cu);
        uint32 index;
        for (index = 0u; index < count; ++index)
        {
            sint32 scaled = (sint32)(3200u - distances[index]) >> 5;
            sint32 quotient;
            sint32 product;
            if (divisor == 0)
                xport_mips_break(7u);
            quotient = scaled / divisor;
            if (quotient < 0)
                quotient = 0;
            product = (sint32)((uint32)(sint32)r_s8(0x8010D018u + index) * (uint32)quotient);
            if (divisor == -1 && product == (sint32)0x80000000u)
                xport_mips_break(6u);
            total += (uint32)(product / divisor);
        }
    }
    {
        uint32 offset = r_u32(0x80116800u);
        uint8 active = r_u8(0x801167FCu);
        sint32 volume = (sint32)((uint32)base + total + offset);
        if (active != 0u)
            volume = (sint32)((uint32)volume + (uint32)(sint32)r_s8(0x8010D022u));
        if (volume >= 101)
            volume = 100;
        else if (volume <= 0)
            volume = 1;
        return sub_8006CF68(volume);
    }
}

static sint32 sf_sound_spatial_values(sint32 channel, uint32 program, sint32 actor_address, uint32 position, const uint32 *native_position, uint16 *volume_output, uint16 *angle_output)
{
    uint32 actor = (uint32)actor_address;
    uint32 model, row, root, product, volume, angle, raw;
    sint32 point[3], camera[3], transformed[3], distance, base_volume, scale, quotient;
    sint32 spatial = position != 0 || native_position != NULL;
    if (actor)
    {
        sint32 identity = r_s16(actor + 2);
        uint32 player = r_u32(0x80116AB0);
        if (identity != (sint32)player)
            spatial = 1;
    }
    if (!spatial)
    {
        volume = 0xFFFF;
        angle = 0xFFFF;
        raw = 4;
        if (channel == 4)
        {
            volume = r_u8(0x80116022);
            raw = volume << 24;
            volume = (uint32)(sint32)(sint8)volume;
        }
        *volume_output = (uint16)volume;
        *angle_output = (uint16)angle;
        return (sint32)raw;
    }
    if (actor)
    {
        model = r_u32(actor + 8);
        if (!model)
        {
            sint32 identity = r_s16(actor + 2);
            row = r_u32(0x80115CCC) + 76 * (uint32)identity;
            point[0] = r_s32(row + 24);
            point[1] = r_s32(row + 28);
            point[2] = r_s32(row + 32);
        }
        else
        {
            point[0] = r_s32(r_u32(model + 12) + 20);
            model = r_u32(r_u32(actor + 8) + 12);
            point[1] = r_s32(model + 24);
            model = r_u32(r_u32(actor + 8) + 12);
            point[2] = r_s32(model + 28);
            point[1] = (sint32)(0 - (uint32)point[1]);
        }
    }
    else
    {
        point[0] = native_position ? (sint32)native_position[0] : r_s32(position);
        point[1] = native_position ? (sint32)native_position[1] : r_s32(position + 4);
        point[2] = native_position ? (sint32)native_position[2] : r_s32(position + 8);
    }
    root = r_u32(0x80115D84);
    model = r_u32(r_u32(root));
    camera[0] = r_s32(model + 20);
    model = r_u32(r_u32(root));
    camera[1] = r_s32(model + 24);
    model = r_u32(r_u32(root));
    camera[2] = r_s32(model + 28);
    camera[1] = (sint32)(0 - (uint32)camera[1]);
    sf_vector_distance_native(camera, point, &distance);
    if (channel == 4)
        base_volume = 127;
    else
        base_volume = sub_800C19D0(r_s32(0x8011E8A0 + 4 * (uint32)channel), (sint16)program, -1);
    distance = (sint32)((uint32)distance - 640);
    if (distance < 0)
        distance = 0;
    if (channel == 2 && program - 29 < 4 && r_s16(0x80130C88) != 18)
        scale = 1600;
    else if (channel == 1 && program - 38 < 4 && r_s16(0x80130C88) == 0)
        scale = 1600;
    else if (channel == 0 && program == 11)
        scale = 1600;
    else
        scale = channel == 4 ? 1920 : 3840;
    product = (uint32)(sint32)(sint16)base_volume * (uint32)distance;
    quotient = (sint32)product / scale;
    volume = (uint32)base_volume - (uint32)quotient;
    if ((sint16)volume <= 0)
        volume = channel == 0 && program < 2 ? 30 : 0;
    root = r_u32(0x80115D84);
    model = r_u32(r_u32(root));
    sf_transform_point_native(point, 0, model, transformed);
    product = (uint32)ratan2(transformed[0], transformed[2]) * 360;
    if ((sint32)product < 0)
        angle = 0 - (uint32)((sint32)(0 - product) >> 12);
    else
        angle = product >> 12;
    raw = angle << 16;
    if ((sint16)angle < 0)
        angle += 360;
    *volume_output = (uint16)volume;
    *angle_output = (uint16)angle;
    return (sint32)raw;
}

sint32 sub_8006B90C(sint32 channel, uint32 program, sint32 actor_address, uint32 position, uint32 volume_output, uint32 angle_output)
{
    uint16 volume, angle;
    sint32 result;
    FUNCTION_MARKER(0x8006B90C, "SCUS_942.40");
    result = sf_sound_spatial_values(channel, program, actor_address, position, NULL, &volume, &angle);
    w_u16(volume_output, volume);
    w_u16(angle_output, angle);
    return result;
}

sint32 sf_sound_spatial_native(sint32 channel, uint32 program, uint32 actor, uint32 position, sint16 *volume, sint16 *angle)
{
    return sf_sound_spatial_values(channel, program, (sint32)actor, position, NULL, (uint16 *)volume, (uint16 *)angle);
}

sint32 sf_sound_spatial_position_native(sint32 channel, uint32 program, uint32 actor, const uint32 position[3], sint16 *volume, sint16 *angle)
{
    return sf_sound_spatial_values(channel, program, (sint32)actor, 0, position, (uint16 *)volume, (uint16 *)angle);
}

static uint32 sf_input_vector_bit(uint32 address, uint32 bit)
{
    uint32 adjusted = bit + 8u * (address & 3u);
    uint32 word = (address & ~3u) + 4u * (uint32)((sint32)adjusted >> 5);
    return r_u32(word) & (1u << (adjusted & 31u));
}

void sub_80038AB4(uint32 state, uint32 pad)
{
    FUNCTION_MARKER(0x80038AB4u, "SCUS_942.40");
    uint32 bit = r_u32(state + 28u);
    uint32 table = r_u32(state + 96u);
    uint32 vectors = state + 100u;
    uint32 source, destination, row, column, first, second, both, mode;
    uint32 values[4];
    w_u8(state + 20u, sf_input_vector_bit(pad + 4u, bit) != 0u);
    sub_800357CC(state, pad);
    destination = vectors;
    for (row = 0; row < 4u; ++row, destination += 60u)
    {
        w_u32(destination, 0);
        w_u32(destination + 4u, 0);
        w_u32(destination + 8u, 0);
        w_u32(destination + 40u, 0xFFFFFFFFu);
        w_u32(destination + 36u, 0xFFFFFFFFu);
    }
    sub_800358DC(pad + 12u, 0, table + 64u);
    mode = r_u32(state + 24u);
    w_u32(table + 92u, mode == 1u ? 4096u : mode == 2u ? (uint32)-4096 : 0u);
    w_u32(table + 96u, 0);
    w_u32(table + 100u, 0);
    if (r_u8(pad + 2u))
    {
        sub_800358DC(pad + 28u, 1, table + 36u);
        sub_800358DC(pad + 44u, 1, table + 8u);
    }
    else
    {
        w_u32(table + 36u, 0);
        w_u32(table + 40u, 0);
        w_u32(table + 44u, 0);
        w_u32(table + 8u, 0);
        w_u32(table + 12u, 0);
        w_u32(table + 16u, 0);
    }
    sub_80035B24(state);
    sub_80035C04(state);
    source = table;
    for (row = 0; row < 4u; ++row, source += 28u)
    {
        destination = vectors;
        for (column = 0; column < 4u; ++column, destination += 60u)
        {
            first = sf_input_vector_bit(source, column);
            second = sf_input_vector_bit(source + 4u, column);
            both = first && second && (r_u32(source + 8u) || r_u32(source + 16u));
            if (both || (first && r_u32(source + 8u)))
            {
                values[0] = r_u32(source + 8u);
                w_u32(destination + 36u, row);
                w_u32(destination, values[0]);
            }
            if (both || (second && r_u32(source + 16u)))
            {
                values[0] = r_u32(source + 16u);
                w_u32(destination + 40u, row);
                w_u32(destination + 8u, values[0]);
            }
        }
    }
    destination = vectors;
    do
    {
        sub_800D9580(destination, destination + 32u);
        if (r_u32(destination + 32u))
            sub_800C720C(destination, destination + 16u);
        else
        {
            w_u32(destination + 16u, 0);
            w_u32(destination + 20u, 0);
            w_u32(destination + 24u, 0);
        }
        if (r_s32(destination + 32u) >= 4097)
        {
            for (column = 0; column < 4u; ++column)
                values[column] = r_u32(destination + 16u + 4u * column);
            for (column = 0; column < 4u; ++column)
                w_u32(destination + 4u * column, values[column]);
        }
        destination += 60u;
    } while ((sint32)destination < (sint32)(vectors + 240u));
    sub_80035D58(state);
    sub_80035F44(state);
    sub_80038098(state);
    sub_800362C4(state);
    sub_80036A1C((sint32)state);
    sub_800382B0(state);
}

static sint32 sf_trigger_query_values(uint32 query, SF_TRIGGER_QUERY *native_query)
{
    sint32 group_index = -3;
    sint32 sector = (native_query ? (sint16)native_query->sector : r_s16(query));
    uint32 neighbours = r_u32(0x80116A60) + 15 * (uint32)sector + 144;
    uint8 accepted = 0;
    uint32 descriptor[5];
    uint8 *bytes = (uint8 *)descriptor;

    for (;; group_index = (sint32)((uint32)group_index + 1))
    {
        uint32 group = 0;
        uint32 callback, mode, item = 0, index = 0, offset = 0;
        uint32 count, records;
        sint32 enumerate;

        if (group_index == -3)
            group = 0x80128E50;
        else if (group_index == -2)
            group = 0x801301F8;
        else
        {
            sint32 id = group_index == -1 ? (native_query ? (sint16)native_query->sector : r_s16(query)) : r_u8(neighbours + (uint32)group_index);
            if (id < r_s32(0x801169B0) && (group_index != -1 || id >= 0))
                group = r_u32(0x80116994) + 60 * (uint32)id;
        }
        if (!group)
            return 1;

        callback = (native_query ? native_query->prefilter.callback : r_u32(query + 12));
        if (callback && r_u32(group + 20))
            sf_trigger_prefilter_native(callback, group + 20, native_query ? 0 : query + 12, &accepted);
        else
            accepted = 1;
        if (!accepted)
            continue;

        mode = (native_query ? native_query->mode : r_u32(query + 4));
        bytes[4] = 1;
        bytes[5] = 1;
        descriptor[0] = 0;
        bytes[6] = 0;
        bytes[7] = 0;
        descriptor[3] = 0;
        bytes[8] = 0;
        descriptor[4] = 0;
        bytes[9] = 0;
        bytes[10] = 0;
        bytes[11] = 0;
        enumerate = group_index >= -1 && (mode == 4 || mode == 0);
        if (enumerate)
            sf_model_primitives_native(r_u32(group), &count, &records);
        else
            item = r_u32(group + 40 + 4 * mode);

        while (enumerate || item)
        {
            if (enumerate)
            {
                sint32 found = 0;
                while (index < count)
                {
                    uint32 record = records + offset;
                    descriptor[0] = record;
                    if (mode == 0 && (r_u32(record) & 1))
                    {
                        descriptor[3] = 0;
                        found = 1;
                        break;
                    }
                    if (mode == 4 && (r_u32(record) & 16))
                    {
                        descriptor[3] = 0x800830AC;
                        bytes[8] = (r_u32(record) >> 9) & 1;
                        found = 1;
                        break;
                    }
                    offset += 72;
                    ++index;
                }
                if (!found)
                    break;
            }

            callback = (native_query ? native_query->test.callback : r_u32(query + 152));
            if (callback)
            {
                callback = (native_query ? native_query->test.callback : r_u32(query + 152));
                accepted = 0;
                if (native_query)
                {
                    if (callback != 0x80074D54u)
                    {
                        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: unbound semantic trigger volume %08X\n", callback));
                        abort();
                    }
                    sf_trigger_point_test_native(item, enumerate ? descriptor : NULL, 0, &native_query->test, &accepted);
                }
                else
                    sf_trigger_test_native(callback, item, enumerate ? descriptor : NULL, query + 152, &accepted);
                callback = enumerate ? descriptor[3] : r_u32(item + 12);
                if (callback)
                {
                    uint8 flag = enumerate ? bytes[8] : r_u8(item + 8);
                    if ((accepted && flag == 0) || (!accepted && flag == 1))
                    {
                        uint32 selected_mode = (native_query ? native_query->mode : r_u32(query + 4));
                        uint32 payload = (native_query ? native_query->test.context : r_u32(query + 156));
                        sf_trigger_action_native(callback, item, enumerate ? descriptor : 0, selected_mode, payload);
                    }
                }
                if (accepted && (native_query ? native_query->stop_on_accept : r_u8(query + 8)) == 1)
                    return 1;
            }
            if (enumerate)
            {
                offset += 72;
                ++index;
            }
            else
                item = r_u32(item + 16);
        }
    }
}

sint32 sub_80075B08(uint32 query)
{
    FUNCTION_MARKER(0x80075B08u, "SCUS_942.40");
    return sf_trigger_query_values(query, NULL);
}

sint32 sf_trigger_query_native(SF_TRIGGER_QUERY *query)
{
    return sf_trigger_query_values(0, query);
}

void sf_trigger_test_native(uint32 callback, uint32 guest_item, uint32 *native_item, uint32 query_payload, uint8 *accepted)
{
    if (callback == 0x80074D54u)
        sf_trigger_point_test_native(guest_item, native_item, query_payload, NULL, accepted);
    else if (callback == 0x80073FC8u)
        sf_trigger_horizontal_test_native(guest_item, native_item, query_payload, accepted);
    else
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: unbound native trigger test %08X\n", callback));
        abort();
    }
}
