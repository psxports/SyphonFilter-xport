#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

sint32 sub_8006D3C8(void);

/* TODO Resolve external dependency signatures */
uint32 sub_800224AC(uint32 entity);
uint32 sub_80070F74(uint32 entity);
uint32 sub_800D8E60(uint32 object, uint32 output);
sint32 sub_800E29B0(uint32 bounds, uint32 output, uint32 matrix);

static sint32 sf_collision_finish_values(sint32 a1, uint32 a2, uint32 a3, uint32 *native_query)
{
    uint32 index = 0u;
    uint32 slot;
    uint32 packet;
    uint32 type;
    uint32 pool_index;
    uint32 result;
    uint32 vertex_offset;
    uint32 base;
    if (r_u32(0x80116A38u))
    {
        do
        {
            slot = 0x8012FC08u + index * 8u;
            packet = r_u32(slot);
            type = r_s32(packet) < 0 ? 4u : 3u;
            pool_index = r_u32(0x801169ACu);
            w_u32(0x80128E20u, type);
            w_u32(0x80128E28u, 0x80128E2Cu);
            result = 0x8012C170u + pool_index * 80u;
            vertex_offset = (8u * r_u8(packet + 7u)) / 3u;
            base = r_u32(slot + 4u);
            w_u32(0x80128E34u, base + vertex_offset);
            vertex_offset = (8u * r_u8(packet + 10u)) / 3u;
            base = r_u32(slot + 4u);
            w_u32(0x80128E38u, base + vertex_offset);
            vertex_offset = (8u * r_u8(packet + (type == 3u ? 11u : 8u))) / 3u;
            base = r_u32(slot + 4u);
            w_u32(0x80128E3Cu, base + vertex_offset);
            if (type == 4u)
            {
                vertex_offset = (8u * r_u8(packet + 11u)) / 3u;
                base = r_u32(slot + 4u);
                w_u32(0x80128E40u, base + vertex_offset);
            }
            if (!sub_80078724(0x8012C7B8u, (sint32)0x80128E20u, result + 32u, result + 16u))
            {
                pool_index = r_u32(0x801169ACu);
                w_u32(result + 76u, packet);
                w_u32(result + 8u, 0u);
                w_u32(result + 12u, 0u);
                if (pool_index < 19u)
                    w_u32(0x801169ACu, pool_index + 1u);
            }
            ++index;
        } while (index < r_u32(0x80116A38u));
    }
    if (native_query)
        sf_collision_objects_native(native_query, 1);
    else
        sub_80077FD8(a1, 1);
    if ((uint8)a2)
    {
        if (native_query)
            sf_collision_objects_native(native_query, 2);
        else
            sub_80077FD8(a1, 2);
    }
    return native_query ? sf_collision_select_native(native_query) : sub_8007903C(a1);
}

sint32 sub_800769CC(sint32 a1, uint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800769CCu, "SCUS_942.40");
    return sf_collision_finish_values(a1, a2, a3, NULL);
}

sint32 sf_collision_finish_native(uint32 query[73], uint8 mode)
{
    return sf_collision_finish_values(0, mode, 0, query);
}

static sint32 sf_voice_mix_values(uint32 resource, sint16 program_index, sint16 tone_index, sint16 input_left, sint16 input_right, uint32 output_left, uint32 output_right, sint16 *native_left, sint16 *native_right)
{
    sint16 peak;
    sint32 pan;
    if (input_right < input_left)
    {
        peak = input_left;
        pan = input_right * 64 / (input_left ? input_left : 1);
    }
    else
    {
        peak = input_right;
        pan = 127 - input_left * 63 / (input_right ? input_right : 1);
    }
    uint32 program = resource + 32 + program_index * 16;
    uint8 bank_gain = r_u8(resource + 24);
    uint8 program_gain = r_u8(program + 1);
    uint32 tone_base = resource + 32 + (r_u32(program + 8) << 9) + 2048;
    uint32 tone = tone_base + tone_index * 32;
    uint8 tone_gain = r_u8(tone + 2);
    uint32 volume = 129 * bank_gain * program_gain;
    volume = (volume / 127) * tone_gain;
    volume = (volume / 127) * peak;
    uint8 bank_pan = r_u8(resource + 25);
    uint32 right = volume / 127;
    uint32 left = right;
    if (bank_pan < 65)
        right = (right * bank_pan) >> 6;
    else
        left = (left * (127 - bank_pan)) >> 6;
    uint8 program_pan = r_u8(program + 4);
    if (program_pan < 65)
        right = (right * program_pan) >> 6;
    else
        left = (left * (127 - program_pan)) >> 6;
    uint8 tone_pan = r_u8(tone + 3);
    if (tone_pan < 65)
        right = (right * tone_pan) >> 6;
    else
        left = (left * (127 - tone_pan)) >> 6;
    sint16 input_pan = (sint16)pan;
    sint32 result = 1;
    if (input_pan < 65)
        right = (right * input_pan) >> 6;
    else
    {
        result = 127 - input_pan;
        left = (left * result) >> 6;
    }
    if (native_left)
        *native_left = (sint16)(uint16)left;
    else
        w_u16(output_left, left);
    if (native_right)
        *native_right = (sint16)(uint16)right;
    else
        w_u16(output_right, right);
    return result;
}

sint32 sub_800C31E8(uint32 resource, sint16 program_index, sint16 tone_index, sint16 input_left, sint16 input_right, uint32 output_left, uint32 output_right)
{
    FUNCTION_MARKER(0x800C31E8u, "SCUS_942.40");
    return sf_voice_mix_values(resource, program_index, tone_index, input_left, input_right, output_left, output_right, NULL, NULL);
}

void sf_voice_mix_native(uint32 resource, sint16 program, sint16 tone, sint16 left, sint16 right, sint16 *output_left, sint16 *output_right)
{
    sf_voice_mix_values(resource, program, tone, left, right, 0, 0, output_left, output_right);
}

sint32 sub_80061F78(sint32 a1, sint32 a2)
{
    uint32 actor, state, initial_table, row, offset, kind, result;
    sint32 selected, identity, limit = 1024;
    FUNCTION_MARKER(0x80061F78u, "SCUS_942.40");
    if (r_s16(0x80130C88u) == 4)
        return (sint32)((uint32)a1 << 2);
    initial_table = r_u32(0x80115CCCu);
    actor = r_u32(initial_table + 76u * (uint32)a1 + 52u);
    state = r_u32(actor + 28u);
    if (r_u32(state + 32u) & 0x10u)
        goto publish_actor;
    selected = r_s16(0x8011679Cu);
    if (selected >= 0)
        goto existing_selection;
    if (((r_u32(r_u32(actor + 16u)) & 2u) && r_u8(0x801168E4u) != 1) || r_s16(r_u32(actor + 24u) + 8u) <= 0 || r_u8(state + 72u) != 2)
    {
        selected = r_s16(0x8011679Cu);
        goto existing_selection;
    }
    identity = r_s16(actor + 2u);
    if ((uint32)identity != r_u32(0x80116AB0u))
    {
        row = initial_table + 76u * (uint32)identity;
        if (!r_u8(row + 36u))
        {
            kind = r_u32(row + 36u) & 0x3000u;
            if (kind != 0x1000u && kind != 0x2000u)
                goto angle_flags;
        }
    }
    else if (!r_u32(0x80115FB8u))
        goto angle_flags;
    if (a1 != 666)
    {
        uint32 index = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a1);
        if (r_s16(r_u32(0x80116B98u) + 20u * index) == 76)
            goto angle_flags;
    }
publish_actor:
    w_u16(0x8011679Cu, a1);
    goto angle_flags;
existing_selection:
    if (a1 == selected)
    {
        if (a2 < 819 && (r_u32(r_u32(actor + 16u)) & 2u))
        {
            limit = 8192;
            if (r_u8(0x801168E4u) < 2u)
                goto angle_flags;
            w_u16(0x8011679Cu, 0xFFFFu);
        }
        limit = 8192;
    }
angle_flags:
    identity = r_s16(actor + 2u);
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    offset = (uint32)r_u8(row + 36u) << 5;
    if (!offset)
    {
        kind = r_u32(row + 36u) & 0x3000u;
        offset = kind == 0x1000u ? 608u : (kind == 0x2000u ? 640u : 0u);
    }
    if (((r_u32(0x8010C390u + offset) >> 3) & 7u) == 2u)
        limit = 819;
    result = r_u32(state + 32u);
    result = a2 > limit ? result & 0xFFFFDFFFu : result | 0x2000u;
    w_u32(state + 32u, result);
    return (sint32)result;
}

static void sf_actor_motion_values(sint32 actor, uint32 request, const uint32 *native_request, const uint32 *native_position, const uint32 *native_direction, uint32 *native_matrix)
{
    uint32 entity = (uint32)actor;
    uint32 body, model, transform, mode, input, index, value;
    uint32 position[4], angles[4];
    uint16 rotation[9];
    if (!entity)
        return;
    body = r_u32(entity + 12u);
    if (!body)
        return;
    model = r_u32(entity + 8u);
    mode = (native_request ? native_request[0] : r_u32(request));
    transform = r_u32(model + 12u);
    switch (mode)
    {
        case 0u:
            input = (native_request ? native_request[1] : r_u32(request + 4u));
            if (native_matrix)
            {
                MATRIX matrix;
                if (transform)
                    memcpy(&matrix, native_matrix, sizeof(matrix));
                sf_model_matrix_set_native(transform, 0u, &matrix);
                if (transform)
                    memcpy(native_matrix, &matrix, sizeof(matrix));
            }
            else if (input)
                sub_800DC40C(transform, 0u, input);
            break;
        case 1u:
            input = (native_request ? native_request[1] : r_u32(request + 4u));
            if (native_position)
                sf_model_set_position_native(transform, 0u, native_position);
            else if (input)
                sub_800DC8AC(transform, 0u, input);
            input = (native_request ? native_request[2] : r_u32(request + 8u));
            if (input)
                sub_800DC0B8(transform, 0u, input);
            break;
        case 2u:
            input = (native_request ? native_request[1] : r_u32(request + 4u));
            if (native_position)
                sf_model_set_position_native(transform, 0u, native_position);
            else if (input)
                sub_800DC8AC(transform, 0u, input);
            input = (native_request ? native_request[2] : r_u32(request + 8u));
            if (input)
                sub_800DBFD4(transform, 0u, input);
            break;
        case 3u:
            input = (native_request ? native_request[1] : r_u32(request + 4u));
            if (native_position)
                sf_model_set_position_native(transform, 0u, native_position);
            else if (input)
                sub_800DC8AC(transform, 0u, input);
            input = (native_request ? native_request[2] : r_u32(request + 8u));
            if (native_direction)
                sf_model_direction_native(transform, 0u, native_direction, (native_request ? native_request[3] : r_u32(request + 12u)));
            else if (input)
                sub_800DD0DC(transform, 0u, input, (native_request ? native_request[3] : r_u32(request + 12u)));
            break;
    }
    if (r_u32(transform + 32u))
        sub_800C777C(transform);
    position[0] = r_u32(transform + 20u);
    position[1] = r_u32(transform + 24u);
    position[2] = r_u32(transform + 28u);
    position[1] = 0u - position[1];
    position[3] = 0u;
    sf_motion_state_init_native(body, position);
    for (index = 0u; index < 9u; ++index)
    {
        value = r_u16(transform + index * 2u);
        rotation[index] = (uint16)((index & 1u) ? 0u - value : value);
    }
    angles[3] = 0u;
    sf_matrix_angles_native(rotation, angles);
    sf_motion_state_init_native(body + 128u, angles);
    w_u8(body + 256u, 0u);
    sub_80048D58(actor);
    w_u8(body + 264u, 0u);
    w_u32(body + 404u, 0u);
    w_u32(body + 320u, 0u);
    w_u32(body + 324u, 0u);
    w_u32(body + 328u, 0u);
    w_u32(body + 336u, 0u);
    w_u32(body + 340u, 4096u);
    w_u32(body + 344u, 0u);
    w_u32(body + 300u, 0x80000001u);
}

void sub_80048628(sint32 actor, uint32 request)
{
    FUNCTION_MARKER(0x80048628u, "SCUS_942.40");
    sf_actor_motion_values(actor, request, NULL, NULL, NULL, NULL);
}

void sf_actor_motion_request_native(uint32 entity, const uint32 request[3])
{
    sf_actor_motion_values((sint32)entity, 0, request, NULL, NULL, NULL);
}

void sf_actor_motion_request4_native(uint32 actor, const uint32 request[4])
{
    sf_actor_motion_values((sint32)actor, 0, request, NULL, NULL, NULL);
}

void sf_actor_motion_buffers_native(uint32 actor, const uint32 *request, const uint32 position[3], const uint32 direction[3])
{
    sf_actor_motion_values((sint32)actor, 0, request, position, direction, NULL);
}

void sf_actor_motion_matrix_native(uint32 actor, uint32 matrix[8])
{
    const uint32 request[2] = {0, 0};
    sf_actor_motion_values((sint32)actor, 0, request, NULL, NULL, matrix);
}

void sf_actor_reset_native(uint32 actor, const uint32 request[2])
{
    sf_actor_motion_values((sint32)actor, 0, request, NULL, NULL, NULL);
}

static sint32 sf_collision_objects_values(uint32 query, uint32 category, const uint32 *native_query)
{
    uint32 node = r_u32(0x80128E78u + 4u * category);
    uint32 excluded_first = (native_query ? native_query[40] : r_u32(query + 160u));
    uint32 excluded_second = (native_query ? native_query[41] : r_u32(query + 164u));
    uint32 count = r_u32(0x801169ACu);
    uint32 output;
    sint32 result;
    w_u32(0x80128E20u, 3u);
    w_u32(0x80128E28u, 0x80128E2Cu);
    result = (sint32)(80u * count);
    output = 0x8012C170u + 80u * count;
    while (node)
    {
        uint32 entity = r_u32(node);
        uint32 object = r_u32(entity + 8u);
        sint32 identity = r_s16(entity + 2u);
        uint32 model = r_u32(object + 16u);
        sint32 kind = 666;
        uint8 flags;
        uint8 special;
        if (identity != 666)
        {
            uint32 actors = r_u32(0x80115CCCu);
            uint32 index = r_u32(actors + 76u * (uint32)identity);
            uint32 kinds = r_u32(0x80116B98u);
            kind = r_s16(kinds + 20u * index);
        }
        flags = r_u8(entity + 34u);
        special = kind == 44 || kind == 98 || kind == 56 || kind == 30 || kind == 108 || kind == 32 || flags == 9;
        if (r_s32(model + 116u) == -1)
            sub_80076990(model);
        result = special;
        w_u32(model + 48u, special ? 0u : 0xFFFFFFFFu);
        if (entity != excluded_second && entity != excluded_first)
        {
            object = r_u32(entity + 8u);
            sub_80077BFC(r_u32(object + 12u));
            result = (sint32)sub_80077B84(6000, 150);
            if (!result)
                result = special;
            if (result)
            {
                sint32 threshold = r_s16(0x80116A04u);
                uint16 rendered = r_u16(0x80116B38u);
                object = r_u32(entity + 8u);
                w_u16(0x80116B38u, (uint16)(rendered + 1u));
                w_u32(output + 72u, object);
                result = sub_80077278(model + 48u, threshold, output, 0x8012C7B8u);
                if (result)
                {
                    count = r_u32(0x801169ACu);
                    w_u32(output + 76u, node);
                    w_u32(output + 8u, category);
                    w_u32(output + 12u, model + 48u);
                    if (count < 19u)
                        w_u32(0x801169ACu, count + 1u);
                    count = r_u32(0x801169ACu);
                    result = (sint32)0x8012C170u;
                    output = 0x8012C170u + 80u * count;
                }
            }
        }
        node = r_u32(node + 16u);
    }
    return result;
}

sint32 sub_80077FD8(uint32 query, uint32 category)
{
    FUNCTION_MARKER(0x80077FD8u, "SCUS_942.40");
    return sf_collision_objects_values(query, category, NULL);
}

sint32 sf_collision_objects_native(const uint32 query[73], uint32 category)
{
    return sf_collision_objects_values(0, category, query);
}

sint32 sub_800C04A4(uint32 resource, sint16 track, sint16 volume, sint16 pan, sint16 group, sint32 repeat, sint32 mode)
{
    FUNCTION_MARKER(0x800C04A4, "SCUS_942.40");
    sint32 page = track / 15;
    sint16 local_track = track - page * 15;
    uint32 stream = r_u32(resource + 132);
    if (page)
    {
        uint32 offset = r_u32(resource + 136 + page * 4);
        stream += offset;
    }
    if (!r_u32(0x80116404) || !sub_8006AFD0())
        return 0;
    w_u16(0x80116408, volume);
    w_u16(0x8011640A, pan);
    sint32 scaled = volume * 60 / 100;
    if (scaled >= 128)
        scaled = 127;
    sint16 left, right;
    sf_audio_mix_native(scaled, pan, &left, &right, 2);
    if (mode)
    {
        sint32 previous = r_s32(0x80116414);
        if (previous != 1)
        {
            if (previous != 2)
            {
                uint16 first = r_u16(0x80116858);
                uint16 second = r_u16(0x8011685A);
                w_u16(0x80116AAC, first);
                w_u16(0x80116948, second);
            }
            sint32 value = r_s16(0x80116AAC);
            sub_800C3814(0, value - value / 4);
            value = r_s16(0x80116948);
            sub_800C3814(1, value - value / 4);
            w_u32(0x80116414, mode);
        }
    }
    sub_800F5C64(0, 1, 1);
    sub_800F74F4(0, left, right);
    sub_800C5E64();
    sint32 previous_group = r_s32(0x80116410);
    sub_800C5F18(stream, local_track, previous_group, repeat);
    sint16 update = r_s16(0x80116400);
    w_u32(0x80116410, group);
    if (update)
        sub_800C2C38();
    return 1;
}

uint32 sub_800D1608(uint32 angles, uint32 matrix)
{
    const sint16 *rotation;
    sint16 *output;
    FUNCTION_MARKER(0x800D1608u, "SCUS_942.40");
    if ((angles | matrix) & 1u)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Unaligned scalar YXZ matrix %08X -> %08X\n", angles, matrix));
        abort();
    }
    rotation = psx_addr(angles, 6u);
    output = psx_addr(matrix, 18u);
    if (!rotation || !output)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Unmapped scalar YXZ matrix %08X -> %08X\n", angles, matrix));
        abort();
    }
    gte_rot_matrix_yxz_scalar(rotation, output);
    return matrix;
}

void sf_animation_rotation_native(uint32 angles, uint16 rotation[9])
{
    const sint16 *input;
    if (angles & 1u)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Unaligned animation angles %08X\n", angles));
        abort();
    }
    input = psx_addr(angles, 6u);
    if (!input || !rotation)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Unmapped animation rotation %08X\n", angles));
        abort();
    }
    gte_rot_matrix_yxz_scalar(input, (sint16 *)rotation);
}

static sint32 sf_aim_position_core(uint32 actor, uint32 guest_position, const uint32 *position, uint8 mode, uint8 flag)
{
    uint32 offset, tracking, target, transform, vector[4], origin[3];
    sint32 slot, identity, direction[3], scaled[3];
    uint8 status = flag;
    slot = sf_aim_record_admit_native(actor, &status);
    if (slot < 0)
        return (sint32)(2u * (uint32)slot);
    offset = 96u * (uint32)slot;
    w_u32(0x8011F364u + offset, 1u);
    w_u8(0x8011F368u + offset, mode);
    w_u32(0x8011F36Cu + offset, 2u);
    if (position)
    {
        vector[0] = position[0];
        vector[1] = position[1];
        vector[2] = position[2];
        vector[3] = position[3];
    }
    else if (guest_position)
    {
        vector[0] = r_u32(guest_position);
        vector[1] = r_u32(guest_position + 4);
        vector[2] = r_u32(guest_position + 8);
        vector[3] = r_u32(guest_position + 12);
    }
    else
    {
        tracking = r_u32(actor + 20u);
        identity = tracking ? r_s16(tracking) : -1;
        if (identity >= 0)
        {
            target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
            sf_actor_query_origin_native(target, vector);
        }
        else
        {
            transform = r_u32(r_u32(actor + 8u) + 12u);
            origin[0] = r_u32(transform + 20u);
            transform = r_u32(r_u32(actor + 8u) + 12u);
            origin[1] = r_u32(transform + 24u);
            transform = r_u32(r_u32(actor + 8u) + 12u);
            origin[2] = r_u32(transform + 28u);
            origin[1] = 0u - origin[1];
            transform = r_u32(r_u32(actor + 8u) + 12u);
            direction[0] = r_s16(transform + 4u);
            transform = r_u32(r_u32(actor + 8u) + 12u);
            direction[1] = r_s16(transform + 10u);
            transform = r_u32(r_u32(actor + 8u) + 12u);
            direction[2] = r_s16(transform + 16u);
            direction[1] = -direction[1];
            scaled[0] = sub_800C6D4C(direction[0], 1600);
            scaled[1] = sub_800C6D4C(direction[1], 1600);
            scaled[2] = sub_800C6D4C(direction[2], 1600);
            vector[0] = origin[0] + (uint32)scaled[0];
            vector[1] = origin[1] + (uint32)scaled[1];
            vector[2] = origin[2] + (uint32)scaled[2];
        }
        /* sf-aim-target-private-fourth-word repair */
        vector[3] = 0;
    }
    w_u32(0x8011F370u + offset, vector[0]);
    w_u32(0x8011F374u + offset, vector[1]);
    w_u32(0x8011F378u + offset, vector[2]);
    w_u32(0x8011F37Cu + offset, vector[3]);
    return (sint32)offset;
}

sint32 sub_8007E848(sint32 a1, uint32 a2, uint32 a3, uint32 a4)
{
    FUNCTION_MARKER(0x8007E848u, "SCUS_942.40");
    return sf_aim_position_core((uint32)a1, a2, NULL, (uint8)a3, (uint8)a4);
}

sint32 sf_aim_position_native(uint32 actor, const uint32 position[4], uint8 mode, uint8 flag)
{
    return sf_aim_position_core(actor, 0, position, mode, flag);
}

sint32 sub_800CC214(uint32 value)
{
    FUNCTION_MARKER(0x800CC214, "SCUS_942.40");
    sint32 count = r_s32(0x801164C4);
    uint32 node = r_u32(0x80116478);
    if (count > 0)
    {
        uint8 enabled = r_u8(0x80116A14);
        uint32 entry = 0x8012FA38;
        for (sint32 index = 0; index < count; ++index)
        {
            uint32 object = r_u32(entry + 40);
            if (object)
            {
                sint32 denominator = r_s32(entry + 24);
                uint32 output = r_u32(object + 28);
                if (denominator && (index || enabled))
                {
                    for (uint32 component = 0; component < 3; ++component)
                    {
                        sint32 numerator = r_s32(entry + 28 + 4 * component);
                        if (denominator == -1 && numerator == (-2147483647 - 1))
                            xport_mips_break(6);
                        uint32 scaled = (uint32)(numerator / denominator) << 3;
                        w_u16(output + 4 + 2 * component, scaled + 500);
                    }
                }
            }
            entry += 44;
        }
    }
    w_u32(0x8012FA40, value);
    uint32 first = r_u32(0x8012D698);
    w_u32(0x801164C4, 2);
    w_u32(0x8012FA60, value);
    w_u32(0x8012FA6C, 0x80128DC0);
    w_u32(0x8012FA8C, 0);
    w_u16(0x80128DD4, 0);
    w_u32(0x80128DCC, first);
    while (node)
    {
        uint32 current_count = r_u32(0x801164C4);
        uint32 next_count = current_count + 1;
        if ((sint32)next_count >= 10)
            break;
        uint32 object = r_u32(node);
        uint32 matrix = r_u32(object + 4);
        if (matrix)
        {
            uint32 record = 0x8012FA38 + 44 * current_count;
            w_u16(object + 16, r_u32(matrix + 20));
            w_u16(object + 18, r_u32(matrix + 24));
            uint32 z = r_u32(matrix + 28);
            w_u32(0x801164C4, next_count);
            w_u32(object + 8, 0);
            w_u32(object + 40, 0);
            w_u16(object + 20, z);
            for (uint32 offset = 0; offset < 32; offset += 16)
            {
                uint32 a = r_u32(object + offset);
                uint32 b = r_u32(object + offset + 4);
                uint32 c = r_u32(object + offset + 8);
                uint32 d = r_u32(object + offset + 12);
                w_u32(record + offset, a);
                w_u32(record + offset + 4, b);
                w_u32(record + offset + 8, c);
                w_u32(record + offset + 12, d);
            }
            uint32 a = r_u32(object + 32);
            uint32 b = r_u32(object + 36);
            uint32 c = r_u32(object + 40);
            w_u32(record + 32, a);
            w_u32(record + 36, b);
            w_u32(record + 40, c);
        }
        node = r_u32(node + 8);
    }
    uint32 result = r_u32(0x801164C4);
    w_u32(0x80116B68, result);
    return result;
}

sint32 sub_8003FE58(void)
{
    sint32 ticks, minutes = 0, seconds = 0, thirds = 0, remainder;
    uint32 previous, digit, handle;
    uint8 red, green, blue;
    char text[9];
    FUNCTION_MARKER(0x8003FE58, "SCUS_942.40");
    ticks = r_s32(0x80116690);
    if (ticks <= 0)
        w_u32(0x80115F70, 0);
    else
    {
        minutes = ticks / 1200;
        remainder = ticks % 1200;
        seconds = remainder / 20;
        thirds = remainder % 20 / 3;
        if (!thirds && !seconds)
            w_u32(0x80115F70, 0);
        else
        {
            previous = r_u32(0x80115F70);
            digit = previous - 7;
            w_u32(0x80115F70, digit);
            if ((sint32)digit < 0)
                w_u32(0x80115F70, previous + 3);
        }
    }
    handle = r_u16(0x80115F22);
    digit = r_u32(0x80115F70);
    text[2] = ':';
    text[5] = ':';
    text[6] = (char)(thirds + '0');
    text[8] = 0;
    text[7] = (char)(digit + '0');
    text[0] = (char)(minutes / 10 + '0');
    text[1] = (char)(minutes % 10 + '0');
    text[3] = (char)(seconds / 10 + '0');
    text[4] = (char)(seconds % 10 + '0');
    handle = sf_text_update_native((uint16)handle, text);
    w_u16(0x80115F22, (uint16)handle);
    if (minutes <= 0)
    {
        if (r_u32(0x80115F24) == 1)
            return 1;
        w_u32(0x80115F24, 1);
        red = 192;
        green = 80;
        blue = 96;
    }
    else
    {
        if (r_u32(0x80115F24) == 2)
            return 1;
        w_u32(0x80115F24, 2);
        if (r_u32(0x80115F3C) == 1)
        {
            red = r_u8(0x80115F08);
            green = r_u8(0x80115F09);
            blue = r_u8(0x80115F0A);
            red = (uint8)(red + 20);
            green = (uint8)(green + 30);
            blue = (uint8)(blue + 40);
        }
        else
        {
            red = r_u8(0x80115F40);
            green = r_u8(0x80115F41);
            blue = r_u8(0x80115F42);
        }
    }
    return (sint32)sub_80086E44((uint16)handle, red, green, blue);
}

static sint32 sf_triangle_transform_values(uint32 descriptor, uint32 matrix, uint8 *native_vertices)
{
    uint32 point[3];
    uint32 offset;
    for (offset = 20u; offset <= 28u; offset += 4u)
    {
        if (native_vertices)
        {
            sint16 xyz[3];
            memcpy(xyz, native_vertices + 2u * (offset - 20u), sizeof(xyz));
            point[0] = (uint32)(sint32)xyz[0];
            point[1] = (uint32)(sint32)xyz[1];
            point[2] = (uint32)(sint32)xyz[2];
        }
        else
        {
            point[0] = (uint32)r_s16(r_u32(descriptor + offset));
            point[1] = (uint32)r_s16(r_u32(descriptor + offset) + 2u);
            point[2] = (uint32)r_s16(r_u32(descriptor + offset) + 4u);
        }
        sf_rotate_guest_matrix_native(matrix, point);
        point[0] += r_u32(matrix + 20u);
        point[1] += r_u32(matrix + 24u);
        point[2] += r_u32(matrix + 28u);
        if (native_vertices)
        {
            uint16 xyz[3];
            xyz[0] = (uint16)point[0];
            xyz[1] = (uint16)point[1];
            xyz[2] = (uint16)point[2];
            memcpy(native_vertices + 2u * (offset - 20u), xyz, sizeof(xyz));
        }
        else
        {
            w_u16(r_u32(descriptor + offset), (uint16)point[0]);
            w_u16(r_u32(descriptor + offset) + 2u, (uint16)point[1]);
            w_u16(r_u32(descriptor + offset) + 4u, (uint16)point[2]);
        }
    }
    return (sint32)point[2];
}

sint32 sub_80078BD0(uint32 descriptor, uint32 matrix)
{
    FUNCTION_MARKER(0x80078BD0u, "SCUS_942.40");
    return sf_triangle_transform_values(descriptor, matrix, NULL);
}

void sf_triangle_transform_native(uint8 vertices[24], uint32 matrix)
{
    sf_triangle_transform_values(0, matrix, vertices);
}

sint32 sub_80084698(sint32 create_object)
{
    FUNCTION_MARKER(0x80084698, "SCUS_942.40");
    uint32 offset[4];
    uint32 record;
    uint32 flags;
    uint32 index;

    offset[0] = r_u32(0x800124DC);
    offset[1] = r_u32(0x800124E0);
    offset[2] = r_u32(0x800124E4);
    offset[3] = r_u32(0x800124E8);
    if (create_object)
    {
        sf_view_create_position_native(0, offset, 1, 0x80116128, 4, 2, 0, 0x80116964);
        record = r_u32(0x80116964);
        flags = r_u16(record + 6);
        w_u16(record + 6, flags | 1);
    }
    w_u32(0x801160D0, 0);
    w_u16(0x801160D4, 0);
    w_u32(0x80116828, 0xFFFFFFFF);
    record = 0x80120EF8;
    for (index = 0; index < 6; ++index)
    {
        w_u16(record + 10, 0);
        w_u16(record + 8, 0);
        w_u16(record + 14, 0);
        w_u16(record + 12, 0);
        w_u32(record + 16, 0);
        w_u32(record, 0);
        w_u8(record + 6, 0x80);
        w_u8(record + 5, 0x80);
        w_u8(record + 4, 0x80);
        w_u8(record + 7, 0);
        record += 20;
    }
    flags = r_u32(record);
    w_u16(record + 8, -122);
    w_u16(record + 10, 90);
    w_u16(record + 12, 210);
    w_u16(record + 14, 60);
    w_u32(record + 16, 0);
    w_u8(record + 6, 0x80);
    w_u8(record + 5, 0x80);
    w_u8(record + 4, 0x80);
    w_u8(record + 7, 0);
    w_u32(record + 36, 0);
    w_u32(record, flags | 4);
    record = 0x80120A98;
    for (index = 0; index < 40; ++index)
    {
        w_u16(record + 12, 0);
        w_u32(record + 8, 0);
        w_u32(record + 4, 0);
        w_u32(record, 0);
        w_u32(record + 24, 0);
        w_u8(record + 20, 0);
        record += 28;
    }
    w_u32(0x801160D8, 0);
    sub_800848D4(0x8011F5F8, 120);
    record = 0x80120F84;
    for (index = 0; index < 10; ++index)
    {
        sub_800C8148(record, 0, 0x04000400, 0x04000400);
        w_u32(record, 0);
        record += 24;
    }
    sub_800C7CEC(0x80121074, 0x00503028, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
    w_u32(0x80121074, 0);
    w_u32(0x80121078, 3);
    return 3;
}

sint32 sub_80038098(uint32 a1)
{
    FUNCTION_MARKER(0x80038098u, "SCUS_942.40");
    uint32 index = r_u32(0x801169D4u);
    uint32 old_mode = r_u32(a1 + 0x15Cu);
    uint32 actor = r_u32(r_u32(0x80115CCCu) + 76u * index + 52u);
    sint32 vector[4];
    uint32 next_mode = 0;
    sint32 result;
    vector[0] = (sint32)r_u32(a1 + 0x128u);
    vector[1] = (sint32)r_u32(a1 + 0x12Cu);
    vector[2] = (sint32)r_u32(a1 + 0x130u);
    vector[3] = (sint32)r_u32(a1 + 0x134u);
    /* Retain original descriptor reads whose flag is unused */
    r_u32(r_u32(r_u32(actor + 12u) + 0x198u) + 0x3Cu);
    if (r_u32(a1 + 0x15Cu) >= 2u && r_u32(a1 + 0x168u) == 3u)
    {
        result = 5;
        next_mode = old_mode == 5u ? 5u : 4u;
        goto publish;
    }
    result = (uint32)(r_u8(r_u32(actor + 16u) + 8u) - 1u) < 2u;
    if (!result)
        goto publish;
    result = (uint8)sub_8001C960(0);
    if (!result)
        goto publish;
    result = (sint32)r_u32(a1 + 0x164u);
    if (result)
        goto publish;
    if (vector[0] || vector[1] || vector[2])
    {
        if (old_mode < 2u)
        {
            result = 1;
            if (vector[2] >= -2633)
                goto publish;
        }
        else
        {
            result = vector[2] > 2633;
            if (result)
                goto publish;
        }
        if (old_mode == 1u)
        {
            result = -1;
            w_u32(a1 + 0x14Cu, (uint32)result);
            next_mode = 2;
        }
        else if (old_mode == 2u)
        {
            sint32 countdown = (sint32)r_u32(a1 + 0x14Cu);
            double encoded = __floatsidf(countdown);
            sint32 greater = encoded > -3.0;
            result = (sint32)((uint32)countdown - 1u);
            if (greater > 0)
            {
                w_u32(a1 + 0x14Cu, (uint32)result);
                next_mode = 2;
            }
            else
                next_mode = 4;
        }
        else
        {
            result = 4;
            next_mode = old_mode == 4u ? 4u : 5u;
        }
    }
    else
    {
        result = 2;
        next_mode = old_mode == 2u ? 3u : 1u;
    }
publish:
    w_u32(a1 + 0x158u, old_mode);
    w_u32(a1 + 0x15Cu, next_mode);
    return result;
}

static sint32 sf_contact_vector_projection_values(uint32 a1, sint32 a2, sint32 a3, uint32 a4, uint32 a9, uint32 a10, const uint32 *native_input, const uint32 *native_axis, uint32 *native_output, sint32 *native_length)
{
    uint32 list = (uint32)a2;
    uint32 descriptor;
    sint32 x;
    sint32 y;
    sint32 z;
    sint32 input;
    sint32 normal;
    sint32 dot;
    sint32 result;
    if (a3 == 1)
    {
        descriptor = r_u32(list);
        input = (native_input ? (sint32)native_input[0] : r_s32(a1));
        normal = r_s32(descriptor + 0x44u);
        x = sub_800C6D4C(input, normal);
        descriptor = r_u32(list);
        input = (native_input ? (sint32)native_input[1] : r_s32(a1 + 4u));
        normal = r_s32(descriptor + 0x48u);
        y = sub_800C6D4C(input, normal);
        descriptor = r_u32(list);
        input = (native_input ? (sint32)native_input[2] : r_s32(a1 + 8u));
        normal = r_s32(descriptor + 0x4Cu);
        z = sub_800C6D4C(input, normal);
        dot = (sint32)((uint32)x + (uint32)y + (uint32)z);
        x = sub_800C6D4C(r_s32(r_u32(list) + 0x44u), dot);
        y = sub_800C6D4C(r_s32(r_u32(list) + 0x48u), dot);
        z = sub_800C6D4C(r_s32(r_u32(list) + 0x4Cu), dot);
        {
            if (native_output)
                native_output[0] = (native_input ? native_input[0] : r_u32(a1)) - (uint32)x;
            else
                w_u32(a9, (native_input ? native_input[0] : r_u32(a1)) - (uint32)x);
        }
        {
            if (native_output)
                native_output[1] = (native_input ? native_input[1] : r_u32(a1 + 4u)) - (uint32)y;
            else
                w_u32(a9 + 4u, (native_input ? native_input[1] : r_u32(a1 + 4u)) - (uint32)y);
        }
        result = (sint32)((native_input ? native_input[2] : r_u32(a1 + 8u)) - (uint32)z);
        {
            if (native_output)
                native_output[2] = (uint32)result;
            else
                w_u32(a9 + 8u, (uint32)result);
        }
        if (native_length)
        {
            sf_vector_length_native(native_output, native_length);
            return 0;
        }
        if (a10)
            return sub_800D9580(a9, a10);
        return result;
    }
    if (a3 == 2)
    {
        input = (native_input ? (sint32)native_input[0] : r_s32(a1));
        normal = (native_axis ? (sint32)native_axis[0] : r_s32(a4));
        x = sub_800C6D4C(input, normal);
        input = (native_input ? (sint32)native_input[1] : r_s32(a1 + 4u));
        normal = (native_axis ? (sint32)native_axis[1] : r_s32(a4 + 4u));
        y = sub_800C6D4C(input, normal);
        input = (native_input ? (sint32)native_input[2] : r_s32(a1 + 8u));
        normal = (native_axis ? (sint32)native_axis[2] : r_s32(a4 + 8u));
        z = sub_800C6D4C(input, normal);
        dot = (sint32)((uint32)x + (uint32)y + (uint32)z);
        {
            if (native_output)
                native_output[0] = (uint32)sub_800C6D4C((native_axis ? (sint32)native_axis[0] : r_s32(a4)), dot);
            else
                w_u32(a9, (uint32)sub_800C6D4C((native_axis ? (sint32)native_axis[0] : r_s32(a4)), dot));
        }
        {
            if (native_output)
                native_output[1] = (uint32)sub_800C6D4C((native_axis ? (sint32)native_axis[1] : r_s32(a4 + 4u)), dot);
            else
                w_u32(a9 + 4u, (uint32)sub_800C6D4C((native_axis ? (sint32)native_axis[1] : r_s32(a4 + 4u)), dot));
        }
        result = sub_800C6D4C((native_axis ? (sint32)native_axis[2] : r_s32(a4 + 8u)), dot);
        {
            if (native_output)
                native_output[2] = (uint32)result;
            else
                w_u32(a9 + 8u, (uint32)result);
        }
        if (a10 || native_length)
        {
            result = dot < 0 ? (sint32)(0u - (uint32)dot) : dot;
            {
                if (native_length)
                    *native_length = result;
                else
                    w_u32(a10, (uint32)result);
            }
        }
        return result;
    }
    if (a3 == 3)
    {
        {
            if (native_output)
                native_output[0] = 0u;
            else
                w_u32(a9, 0u);
        }
        {
            if (native_output)
                native_output[1] = 0u;
            else
                w_u32(a9 + 4u, 0u);
        }
        {
            if (native_output)
                native_output[2] = 0u;
            else
                w_u32(a9 + 8u, 0u);
        }
        if (a10 || native_length)
        {
            if (native_length)
                *native_length = 0;
            else
                w_u32(a10, 0u);
        }
    }
    return 3;
}

sint32 sub_80072F84(uint32 a1, sint32 a2, sint32 a3, uint32 a4, uint32 a9, uint32 a10)
{
    FUNCTION_MARKER(0x80072F84u, "SCUS_942.40");
    return sf_contact_vector_projection_values(a1, a2, a3, a4, a9, a10, NULL, NULL, NULL, NULL);
}

uint32 sf_contact_vector_projection_native(const uint32 input[3], uint32 contacts, sint32 count, const uint32 axis[3], uint32 output[3], sint32 *length)
{
    return (uint32)sf_contact_vector_projection_values(0, (sint32)contacts, count, 0, 0, 0, input, axis, output, length);
}

static void sf_matrix_flip_axis(uint32 matrix)
{
    uint16 second = r_u16(matrix + 2);
    uint16 tenth = r_u16(matrix + 10);
    uint16 sixth, fourteenth;
    uint32 position;
    w_u16(matrix + 2, 0 - second);
    sixth = r_u16(matrix + 6);
    w_u16(matrix + 10, 0 - tenth);
    position = r_u32(matrix + 24);
    w_u16(matrix + 6, 0 - sixth);
    fourteenth = r_u16(matrix + 14);
    w_u32(matrix + 24, 0 - position);
    w_u16(matrix + 14, 0 - fourteenth);
}

static void sf_matrix_copy_words(uint32 destination, uint32 source)
{
    uint32 group, first, second, third, fourth;
    for (group = 0; group < 32; group += 16)
    {
        first = r_u32(source + group);
        second = r_u32(source + group + 4);
        third = r_u32(source + group + 8);
        fourth = r_u32(source + group + 12);
        w_u32(destination + group, first);
        w_u32(destination + group + 4, second);
        w_u32(destination + group + 8, third);
        w_u32(destination + group + 12, fourth);
    }
}

sint32 sub_800DC40C(uint32 object, uint32 reference, sint32 input)
{
    uint32 matrix = input, owner, parent;
    MATRIX inverse, composed;
    FUNCTION_MARKER(0x800DC40C, "SCUS_942.40");
    if (!object)
        return 24;
    sf_matrix_flip_axis(matrix);
    owner = r_u32(object + 32);
    if (owner)
    {
        parent = r_u32(owner + 32);
        if (reference == parent)
            sf_matrix_copy_words(owner, matrix);
        else if (reference && !parent)
            CompMatrixLV(psx_addr(reference, 32), psx_addr(matrix, 32), psx_addr(owner, 32));
        else if (!reference && parent)
        {
            sf_inverse_matrix_guest_native(parent, &inverse);
            ((uint8 *)&inverse)[18] = 0;
            ((uint8 *)&inverse)[19] = 0;
            owner = r_u32(object + 32);
            CompMatrixLV(&inverse, psx_addr(matrix, 32), psx_addr(owner, 32));
        }
        else
        {
            CompMatrixLV(psx_addr(reference, 32), psx_addr(matrix, 32), &composed);
            owner = r_u32(object + 32);
            parent = r_u32(owner + 32);
            sf_inverse_matrix_guest_native(parent, &inverse);
            ((uint8 *)&inverse)[18] = 0;
            ((uint8 *)&inverse)[19] = 0;
            owner = r_u32(object + 32);
            CompMatrixLV(&inverse, &composed, psx_addr(owner, 32));
        }
        w_u8(r_u32(object + 32) + 44, 1);
    }
    else if (!reference)
        sf_matrix_copy_words(object, matrix);
    else
        CompMatrixLV(psx_addr(reference, 32), psx_addr(matrix, 32), psx_addr(object, 32));
    sf_matrix_flip_axis(matrix);
    return 0;
}

static void sf_matrix_flip_native(MATRIX *matrix)
{
    sint16 second = matrix->m[0][1];
    sint16 tenth = matrix->m[1][2];
    sint16 sixth, fourteenth;
    uint32 position;
    matrix->m[0][1] = -second;
    sixth = matrix->m[1][0];
    matrix->m[1][2] = -tenth;
    position = matrix->t[1];
    matrix->m[1][0] = -sixth;
    fourteenth = matrix->m[2][1];
    matrix->t[1] = 0 - position;
    matrix->m[2][1] = -fourteenth;
}

static void sf_matrix_native_to_guest(uint32 destination, const MATRIX *matrix)
{
    uint32 group, words[4], index;
    for (group = 0; group < 32; group += 16)
    {
        memcpy(words, (const uint8 *)matrix + group, sizeof(words));
        for (index = 0; index < 4; ++index)
            w_u32(destination + group + 4 * index, words[index]);
    }
}

sint32 sf_model_matrix_set_native(uint32 object, uint32 reference, MATRIX *matrix)
{
    uint32 owner, parent;
    MATRIX inverse, composed;
    if (!object)
        return 24;
    sf_matrix_flip_native(matrix);
    owner = r_u32(object + 32);
    if (owner)
    {
        parent = r_u32(owner + 32);
        if (reference == parent)
            sf_matrix_native_to_guest(owner, matrix);
        else if (reference && !parent)
            CompMatrixLV(psx_addr(reference, 32), matrix, psx_addr(owner, 32));
        else if (!reference && parent)
        {
            sf_inverse_matrix_guest_native(parent, &inverse);
            ((uint8 *)&inverse)[18] = 0;
            ((uint8 *)&inverse)[19] = 0;
            owner = r_u32(object + 32);
            CompMatrixLV(&inverse, matrix, psx_addr(owner, 32));
        }
        else
        {
            CompMatrixLV(psx_addr(reference, 32), matrix, &composed);
            owner = r_u32(object + 32);
            parent = r_u32(owner + 32);
            sf_inverse_matrix_guest_native(parent, &inverse);
            ((uint8 *)&inverse)[18] = 0;
            ((uint8 *)&inverse)[19] = 0;
            owner = r_u32(object + 32);
            CompMatrixLV(&inverse, &composed, psx_addr(owner, 32));
        }
        w_u8(r_u32(object + 32) + 44, 1);
    }
    else if (!reference)
        sf_matrix_native_to_guest(object, matrix);
    else
        CompMatrixLV(psx_addr(reference, 32), matrix, psx_addr(object, 32));
    sf_matrix_flip_native(matrix);
    return 0;
}

static sint32 sf_actor_alert_distribute_values(sint32 a1, sint32 a2, sint32 a3, sint32 a4, const uint32 *native_position)
{
    uint32 entity, state, distance;
    sint32 cursor = 0, candidate = -1, result, limited;
    w_u16(0x8011690Eu, 0u);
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
    result = a3 < 3200;
    limited = result && a1;
    while (candidate >= 0)
    {
        if (candidate != a4)
        {
            entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)candidate + 52u);
            state = r_u32(entity + 28u);
            if (limited)
            {
                if (!r_s16(state + 54u) && state)
                {
                    if (native_position)
                        sf_spatial_distance_native_guest(native_position, r_u32(entity + 12u), &distance);
                    else
                        sf_spatial_distance_guest_native((uint32)a2, r_u32(entity + 12u), &distance);
                    if ((sint32)distance < a3)
                    {
                        w_u16(state + 54u, (uint16)a3);
                        w_u8(state + 64u, (uint8)a1);
                    }
                }
            }
            else
            {
                w_u16(state + 54u, (uint16)a3);
                w_u8(state + 64u, (uint8)a1);
            }
        }
        cursor = r_s16(0x8011690Eu);
        result = cursor < 6;
        candidate = -1;
        while (cursor < 6)
        {
            candidate = r_s32(0x8012F120u + 4u * (uint32)cursor);
            result = cursor + 1;
            if (candidate >= 0)
            {
                w_u16(0x8011690Eu, (uint16)result);
                break;
            }
            ++cursor;
            result = cursor < 6;
        }
    }
    return result;
}

sint32 sub_80057BB4(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    FUNCTION_MARKER(0x80057BB4u, "SCUS_942.40");
    return sf_actor_alert_distribute_values(a1, a2, a3, a4, NULL);
}

sint32 sf_actor_alert_distribute_native(sint32 mode, const uint32 position[3], sint32 radius, sint32 excluded)
{
    return sf_actor_alert_distribute_values(mode, 0, radius, excluded, position);
}

sint32 sub_800191F0(uint32 owner, sint32 settings)
{
    uint32 input, offset;
    sint32 coordinate, selected, angle, reference;
    FUNCTION_MARKER(0x800191F0u, "SCUS_942.40");
    input = (uint32)settings;
    for (offset = 0u; offset < 12u; offset += 4u)
    {
        if (r_u32(input + 28u + offset) == 1u)
        {
            coordinate = r_s32(input + 8u + offset);
            selected = r_s32(owner + 156u + offset);
            if (coordinate >= selected)
            {
                selected = r_s32(owner + 172u + offset);
                if (selected >= coordinate)
                    selected = coordinate;
            }
            w_u32(input + 8u + offset, (uint32)selected);
            if (selected != r_s32(owner + 60u + offset))
            {
                sub_80019630(selected, owner + 60u + offset);
                angle = r_s32(owner + 12u + offset);
                sub_80019630(angle, owner + 12u + offset);
                angle = r_s32(owner + 12u + offset);
                reference = r_s32(owner + 60u + offset);
                sub_800196AC(angle, reference, owner + 12u + offset);
            }
            w_u32(owner + 140u + offset, 1u);
        }
    }
    if (r_u8(input + 44u) == 1u)
        return (uint8)sub_800196E4(owner, input + 28u);
    return 1;
}

static sint32 sf_contact_finish_values(uint32 contact, SF_NATIVE_CONTACT *native_query)
{
    uint32 radius = (native_query ? (uint32)native_query->radius : r_u32(contact + 16));
    uint32 amount = (native_query ? native_query->amount : r_u32(contact + 64));
    uint32 polygon = (native_query ? native_query->polygon : r_u32(contact + 36));
    uint32 distance = (native_query ? native_query->distance : r_u32(contact + 60));
    uint32 radius_scaled = radius << 12;
    sint32 threshold = (native_query ? native_query->motion_limit : r_s32(contact + 52));
    uint32 normal = r_u32(polygon + 8);

    if (threshold < (sint32)amount)
    {
        sint32 direction_x = sub_800C6D90((native_query ? (sint32)native_query->velocity[0] : r_s32(contact + 20)), amount);
        sint32 direction_y = sub_800C6D90((native_query ? (sint32)native_query->velocity[1] : r_s32(contact + 24)), amount);
        sint32 direction_z = sub_800C6D90((native_query ? (sint32)native_query->velocity[2] : r_s32(contact + 28)), amount);
        uint32 extent = distance - radius_scaled;
        uint32 x = sub_800C6D4C(direction_x, (sint32)extent);
        uint32 y = sub_800C6D4C(direction_y, (sint32)extent);
        uint32 z = sub_800C6D4C(direction_z, (sint32)extent);
        {
            if (native_query)
                native_query->correction[0] = x - (native_query ? native_query->velocity[0] : r_u32(contact + 20));
            else
                w_u32(contact + 84, x - (native_query ? native_query->velocity[0] : r_u32(contact + 20)));
        }
        {
            if (native_query)
                native_query->correction[1] = y - (native_query ? native_query->velocity[1] : r_u32(contact + 24));
            else
                w_u32(contact + 88, y - (native_query ? native_query->velocity[1] : r_u32(contact + 24)));
        }
        {
            if (native_query)
                native_query->correction[2] = z - (native_query ? native_query->velocity[2] : r_u32(contact + 28));
            else
                w_u32(contact + 92, z - (native_query ? native_query->velocity[2] : r_u32(contact + 28)));
        }
        x = (native_query ? native_query->correction[0] : r_u32(contact + 84));
        y = (native_query ? native_query->correction[1] : r_u32(contact + 88));
        z = (native_query ? native_query->correction[2] : r_u32(contact + 92));
        if (native_query)
        {
            native_query->response[0] = x;
            native_query->response[1] = y;
            native_query->response[2] = z;
        }
        else
        {
            uint32 extra = r_u32(contact + 96);
            w_u32(contact + 100, x);
            w_u32(contact + 104, y);
            w_u32(contact + 108, z);
            w_u32(contact + 112, extra);
        }
        {
            if (native_query)
                native_query->residual[0] = 0;
            else
                w_u32(contact + 116, 0);
        }
        {
            if (native_query)
                native_query->residual[1] = 0;
            else
                w_u32(contact + 120, 0);
        }
        {
            if (native_query)
                native_query->residual[2] = 0;
            else
                w_u32(contact + 124, 0);
        }
        return (sint32)x;
    }

    sint32 normal_x = r_s16(normal);
    uint32 extent = amount - distance;
    sint32 normal_y = r_s16(normal + 2);
    extent += radius_scaled;
    sint32 normal_z = r_s16(normal + 4);
    {
        if (native_query)
            native_query->correction[0] = sub_800C6D4C(normal_x, (sint32)extent);
        else
            w_u32(contact + 84, sub_800C6D4C(normal_x, (sint32)extent));
    }
    {
        if (native_query)
            native_query->correction[1] = sub_800C6D4C(normal_y, (sint32)extent);
        else
            w_u32(contact + 88, sub_800C6D4C(normal_y, (sint32)extent));
    }
    {
        if (native_query)
            native_query->correction[2] = sub_800C6D4C(normal_z, (sint32)extent);
        else
            w_u32(contact + 92, sub_800C6D4C(normal_z, (sint32)extent));
    }
    {
        if (native_query)
            native_query->response[0] = sub_800C6D4C(normal_x, (sint32)amount);
        else
            w_u32(contact + 100, sub_800C6D4C(normal_x, (sint32)amount));
    }
    {
        if (native_query)
            native_query->response[1] = sub_800C6D4C(normal_y, (sint32)amount);
        else
            w_u32(contact + 104, sub_800C6D4C(normal_y, (sint32)amount));
    }
    uint32 projected_z = sub_800C6D4C(normal_z, (sint32)amount);
    uint32 x = (native_query ? native_query->correction[0] : r_u32(contact + 84));
    uint32 projected_x = (native_query ? native_query->response[0] : r_u32(contact + 100));
    {
        if (native_query)
            native_query->response[2] = projected_z;
        else
            w_u32(contact + 108, projected_z);
    }
    uint32 y = (native_query ? native_query->correction[1] : r_u32(contact + 88));
    projected_z = (native_query ? native_query->response[2] : r_u32(contact + 108));
    uint32 delta_x = x - projected_x;
    uint32 projected_y = (native_query ? native_query->response[1] : r_u32(contact + 104));
    {
        if (native_query)
            native_query->residual[0] = delta_x;
        else
            w_u32(contact + 116, delta_x);
    }
    uint32 z = (native_query ? native_query->correction[2] : r_u32(contact + 92));
    uint32 delta_y = y - projected_y;
    uint32 delta_z = z - projected_z;
    {
        if (native_query)
            native_query->residual[1] = delta_y;
        else
            w_u32(contact + 120, delta_y);
    }
    {
        if (native_query)
            native_query->residual[2] = delta_z;
        else
            w_u32(contact + 124, delta_z);
    }
    return (sint32)delta_y;
}

sint32 sub_800950C4(uint32 contact)
{
    FUNCTION_MARKER(0x800950C4, "SCUS_942.40");
    return sf_contact_finish_values(contact, NULL);
}

sint32 sf_contact_finish_native(SF_NATIVE_CONTACT *query)
{
    return sf_contact_finish_values(0, query);
}

static uint32 sf_shadow_draw_values(uint32 primitive, uint32 metric, uint32 vertices, sint32 count, uint32 colour, const uint32 *native_centre, const uint32 (*native_vertices)[3], const uint8 *native_colour)
{
    uint32 first = 0, current, index, model, active;
    uint32 x0, y0, x1, y1, x2, y2, x3, y3, blue, green, red;
    sint32 shade;
    if (count != 4)
        return 4;
    if ((native_vertices ? (sint32)native_vertices[0][2] : r_s32(vertices + 8)) > 0 && (native_vertices ? (sint32)native_vertices[1][2] : r_s32(vertices + 24)) > 0 && (native_vertices ? (sint32)native_vertices[2][2] : r_s32(vertices + 40)) > 0 && (native_vertices ? (sint32)native_vertices[3][2] : r_s32(vertices + 56)) > 0)
    {
        const SF_QUAD_TEXTURE texture = {2, 768, 160, 16, 32, 768, 483};
        y0 = (native_vertices ? native_vertices[0][1] : r_u32(vertices + 4));
        x0 = (native_vertices ? native_vertices[0][0] : r_u32(vertices));
        y2 = (native_vertices ? native_vertices[2][1] : r_u32(vertices + 36));
        y1 = (native_vertices ? native_vertices[1][1] : r_u32(vertices + 20));
        x1 = (native_vertices ? native_vertices[1][0] : r_u32(vertices + 16));
        y3 = (native_vertices ? native_vertices[3][1] : r_u32(vertices + 52));
        x3 = (native_vertices ? native_vertices[3][0] : r_u32(vertices + 48));
        x2 = (native_vertices ? native_vertices[2][0] : r_u32(vertices + 32));
        blue = (native_colour ? native_colour[2] : r_u8(colour + 2));
        green = (native_colour ? native_colour[1] : r_u8(colour + 1));
        red = (native_colour ? native_colour[0] : r_u8(colour));
        sf_quad_build_native(primitive, x0 - (y0 << 16), x1 - (y1 << 16), x3 - (y3 << 16), x2 - (y2 << 16), ((blue >> 2) << 16) + ((green >> 2) << 8) + (red >> 2), &texture, 2);
        w_u8(primitive + 15, r_u8(primitive + 15) | 2);
        shade = (sint32)(((native_centre ? native_centre[2] : r_u32(metric + 8)) - 128) * 3) / 16;
        if (shade < 0)
            shade = 0;
        active = r_u32(primitive);
        w_u32(primitive + 4, shade);
        if (!active)
        {
            model = r_u32(0x80115D84);
            sub_800C7BB0(r_u32(model), primitive);
        }
        first = 1;
    }
    current = primitive + 48 * first;
    for (index = first; index < 4; ++index)
    {
        if (r_u32(current))
        {
            model = r_u32(0x80115D84);
            sub_800C7BF8(r_u32(model), current);
        }
        current += 48;
    }
    return 0;
}

uint32 sub_800938CC(uint32 primitive, uint32 metric, uint32 vertices, sint32 count, uint32 colour)
{
    FUNCTION_MARKER(0x800938CC, "SCUS_942.40");
    return sf_shadow_draw_values(primitive, metric, vertices, count, colour, NULL, NULL, NULL);
}

uint32 sf_shadow_draw_native(uint32 packets, const uint32 center[3], const uint32 vertices[][3], sint32 count, const uint8 colour[3])
{
    return sf_shadow_draw_values(packets, 0, 0, count, 0, center, vertices, colour);
}

sint32 sub_80048D58(sint32 actor)
{
    uint32 entity = (uint32)actor;
    uint32 flags, body, source, value, index, bounds[8], high_y, low_y;

    union
    {
        uint16 halves[16];
        uint32 words[8];
    } matrix;

    sint32 best[3];
    sint16 points[8][3];
    FUNCTION_MARKER(0x80048D58u, "SCUS_942.40");
    flags = r_u8(entity + 34u);
    body = r_u32(entity + 12u);
    if (flags - 1u < 2u)
        return sub_80048B0C(actor);
    if (r_u8(body + 265u) != 3u)
        return 3;
    source = r_u32(r_u32(entity + 8u) + 12u);
    for (index = 0u; index < 9u; ++index)
    {
        value = r_u16(source + 2u * index);
        matrix.halves[index] = (uint16)((index & 1u) ? 0u - value : value);
    }
    matrix.halves[9] = 0u;
    matrix.words[5] = r_u32(source + 20u);
    matrix.words[6] = 0u - r_u32(source + 24u);
    matrix.words[7] = r_u32(source + 28u);
    sf_model_bounds_native(r_u32(entity + 8u), bounds);
    high_y = 0u - bounds[5];
    low_y = 0u - bounds[1];
    bounds[1] = high_y;
    bounds[5] = low_y;
    sf_bounds_corners_native(bounds, points, matrix.words);
    best[0] = points[0][0];
    best[1] = points[0][1];
    best[2] = points[0][2];
    for (index = 1u; index < 8u; ++index)
    {
        if (points[index][1] < best[1])
        {
            best[0] = points[index][0];
            best[1] = points[index][1];
            best[2] = points[index][2];
        }
    }
    w_u32(body + 268u, best[0]);
    w_u32(body + 272u, best[1]);
    w_u32(body + 276u, best[2]);
    w_u32(body + 280u, 0u);
    return best[0];
}

sint32 sub_8006D408(sint32 unused)
{
    uint8 phase;
    sint32 random;
    sint32 interval;
    sint32 remainder;
    uint32 clock;
    uint32 result;
    FUNCTION_MARKER(0x8006D408u, "SCUS_942.40");
    phase = r_u8(0x80116818u);
    random = randPSX();
    remainder = phase != 0u ? random % 360 : random % 40;
    phase = r_u8(0x80116818u);
    interval = remainder + (phase != 0u ? 180 : 60);
    phase = r_u8(0x80116818u);
    if (phase == 1u)
    {
        sint32 channel = r_s32(0x80116810u);
        sint32 voice = r_s32(0x80116814u);
        sub_8006BE10(channel, voice);
    }
    else
    {
        if (r_s16(0x80130C88u) == 3 && r_u32(0x80116A88u) >= 151u)
        {
            w_u8(0x8011645Cu, 1u);
            randPSX();
            random = randPSX();
            sub_800C8A9C(0x8006D3C8u, random % 40 + 2, 0u);
        }
        else
        {
            sint32 channel = r_s32(0x80116810u);
            uint32 program = r_u32(0x80116814u);
            sub_8006BC98(channel, program, 0, 0u);
        }
        random = randPSX();
        if (random % 10 >= 6)
        {
            random = randPSX();
            w_u8(0x80116818u, 1u);
            interval = random % 20 + 5;
        }
    }
    clock = r_u32(0x801169A4u);
    phase = r_u8(0x80116818u);
    w_u32(0x8011680Cu, (uint32)interval);
    result = phase ^ 1u;
    w_u32(0x80116808u, clock);
    w_u8(0x80116818u, (uint8)result);
    return (sint32)result;
}

void sub_80049B24(void)
{
    FUNCTION_MARKER(0x80049B24u, "SCUS_942.40");
    uint32 actor = r_u32(0x80115FD4u);
    uint32 model, data, flags, motion, position, delta, value;
    uint32 reset;

    while (actor)
    {
        model = r_u32(actor + 8u);
        data = r_u32(model + 16u);
        motion = r_u32(actor + 12u);
        flags = r_u32(data + 40u);
        reset = ((flags & 0x400000u) && ((r_u8(model + 8u) & 0x10u) || !motion)) || r_u8(motion + 256u);
        if (reset)
        {
            sub_800482B8(motion, 0);
            w_u32(motion + 404u, 0);
            w_u8(motion + 264u, 0);
        }
        else
        {
            if (r_u8(motion + 265u))
            {
                if (r_u32(motion + 416u))
                    sub_80071384((sint32)actor);
                else if ((uint32)r_u8(actor + 34u) - 1u >= 2u)
                    sub_80070F74(actor);
                else
                    sub_8006FED0((sint32)actor);
            }
            else
            {
                sub_80048F3C((sint32)actor, 1, 0);
                sub_800493F0((sint32)actor, 1, 0);
                sub_80049690((sint32)actor, 1, 0);
            }
            w_u8(motion + 264u, 1);
        }
        if (r_u32(motion + 412u))
            sub_800224AC((sint32)actor);
        else if (r_u8(motion + 257u) && (!r_u32(motion + 416u) || (r_u8(r_u32(actor + 8u) + 10u) & 2u)))
        {
            position = r_u32(actor + 12u);
            delta = r_u32(0x80103F04u);
            value = r_u32(position + 112u);
            w_u32(position + 112u, value + delta);
            position = r_u32(actor + 12u);
            delta = r_u32(0x80103F08u);
            value = r_u32(position + 116u);
            w_u32(position + 116u, value + delta);
            position = r_u32(actor + 12u);
            delta = r_u32(0x80103F0Cu);
            value = r_u32(position + 120u);
            w_u32(position + 120u, value + delta);
        }
        actor = r_u32(motion + 420u);
    }
}

sint32 sf_direction_basis_native(const sint32 direction[3], sint16 output[3][3])
{
    /* native projection of E1088 with zero twist and private XYZ input */
    VECTOR forward, up;
    sint32 side[3];
    if (!direction || !(direction[0] || direction[1] || direction[2]))
        return 1;
    forward.vx = direction[0];
    forward.vy = direction[1];
    forward.vz = direction[2];
    side[0] = forward.vz;
    side[1] = 0;
    side[2] = (sint32)(0u - (uint32)forward.vx);
    if (!forward.vz && !side[2])
        side[2] = 4096;
    sf_vector_normalize_native(side);
    VECTOR native_side = {side[0], side[1], side[2], 0};
    OuterProduct12(&forward, &native_side, &up);
    output[0][0] = (sint16)side[0];
    output[1][0] = (sint16)side[1];
    output[2][0] = (sint16)side[2];
    output[0][1] = (sint16)up.vx;
    output[1][1] = (sint16)up.vy;
    output[2][1] = (sint16)up.vz;
    output[0][2] = (sint16)forward.vx;
    output[1][2] = (sint16)forward.vy;
    output[2][2] = (sint16)forward.vz;
    return 1;
}

static sint32 sf_direction_basis_core_native(VECTOR *forward, sint32 twist, uint32 output)
{
    sint32 side[3];
    side[0] = forward->vz;
    side[1] = 0;
    side[2] = (sint32)(0 - (uint32)forward->vx);
    if (!forward->vz && !side[2])
        side[2] = 4096;
    sf_vector_normalize_native(side);
    VECTOR native_side = {side[0], side[1], side[2], 0};
    VECTOR up;
    OuterProduct12(forward, &native_side, &up);
    w_u16(output, side[0]);
    w_u16(output + 6, side[1]);
    w_u16(output + 12, side[2]);
    w_u16(output + 2, up.vx);
    w_u16(output + 8, up.vy);
    w_u16(output + 14, up.vz);
    w_u16(output + 4, forward->vx);
    w_u16(output + 10, forward->vy);
    w_u16(output + 16, forward->vz);
    if (twist)
    {
        SVECTOR angles = {0, 0, (sint16)(0 - (uint32)twist), 0};
        /* private matrix pad is ignored by GTE vertex Z input */
        MATRIX rotation = {0};
        RotMatrixYXZ(&angles, &rotation);
        rotation.m[0][1] = (sint16)(0 - (uint16)rotation.m[0][1]);
        rotation.m[1][0] = (sint16)(0 - (uint16)rotation.m[1][0]);
        rotation.m[1][2] = (sint16)(0 - (uint16)rotation.m[1][2]);
        rotation.m[2][1] = (sint16)(0 - (uint16)rotation.m[2][1]);
        MATRIX *matrix = (MATRIX *)psx_addr(output, 20);
        if (!matrix)
            abort();
        MulMatrix0(matrix, &rotation, matrix);
    }
    return 1;
}

sint32 sub_800E1088(uint32 direction, sint32 twist, uint32 output)
{
    VECTOR forward;
    FUNCTION_MARKER(0x800E1088, "SCUS_942.40");
    if (!direction || !(r_u32(direction) || r_u32(direction + 4) || r_u32(direction + 8)))
        return 1;
    forward.vx = r_s32(direction);
    forward.vy = r_s32(direction + 4);
    forward.vz = r_s32(direction + 8);
    forward.pad = r_s32(direction + 12);
    return sf_direction_basis_core_native(&forward, twist, output);
}

sint32 sf_direction_twisted_basis_native(const sint32 direction[3], sint32 twist, uint32 output)
{
    VECTOR forward;
    if (!direction || !(direction[0] || direction[1] || direction[2]))
        return 1;
    forward.vx = direction[0];
    forward.vy = direction[1];
    forward.vz = direction[2];
    /* forward.pad is never read by the core or OuterProduct12 */
    return sf_direction_basis_core_native(&forward, twist, output);
}
