#include "game_draft.h"
#include "batch.h"
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */

extern uint32 sub_800D8E60(uint32 object, uint32 output);

extern uint32 sub_800E90D4(uint32 parent, uint32 output);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8008B164u 0x8008b164
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8008B164(uint32 actor, uint32 requested, uint8 publish)
{
    uint32 mode = requested, variant = 0, selected = 0;
    uint32 body, flags, tracking, index, group, source, words[4];
    FUNCTION_MARKER(0x8008B164, "SCUS_942.40");
    if (requested == 15)
    {
        variant = 1;
        mode = 6;
    }
    else if (requested == 14)
    {
        variant = 2;
        mode = 6;
    }
    else if (requested == 6)
        variant = 3;
    sub_8008AD30(actor, mode);
    body = r_u32(actor + 12);
    flags = r_u32(body + 404);
    if (!(flags & ((uint32)1 << (mode & 31))) || !actor)
        return 0;
    if (!body)
        return 0;
    tracking = r_u32(body + 408);
    if (!tracking)
        return 0;
    switch (mode)
    {
        case 3:
            selected = r_u32(0x8010D0A0);
            break;
        case 4:
            selected = r_u32(0x8010D10C);
            break;
        case 5:
            selected = r_u32(0x8010D178);
            break;
        case 6:
            if ((variant == 1 && (r_u32(r_u32(actor + 12) + 404) & 0x8000)) || (variant == 2 && (r_u32(r_u32(actor + 12) + 404) & 0x4000)) || variant == 3)
                selected = r_u32(0x8010D1E4);
            break;
        case 7:
            selected = r_u32(0x8010D250);
            break;
    }
    if (!selected)
        return 0;
    if (publish)
    {
        for (group = 0; group < 3; ++group)
        {
            source = selected + (group ? group * 16 + 16 : 0);
            for (index = 0; index < 4; ++index)
                words[index] = r_u32(source + 4 * index);
            for (index = 0; index < 4; ++index)
                w_u32(tracking + 124 + group * 16 + index * 4, words[index]);
        }
    }
    return 1;
}

void sub_800F60F4(sint32 a1)
{
    uint32 counter = 0xF2000002u, callback, previous;
    uint16 target = 17640u;
    sint32 mode, divisor, irq, delay;
    FUNCTION_MARKER(0x800F60F4u, "SCUS_942.40");
    for (delay = 998; delay >= 0; --delay)
        ;
    mode = (sint32)r_u32(0x80115658u);
    w_u8(0x8011566Au, 6u);
    w_u8(0x80115668u, 0u);
    w_u8(0x80115669u, 0u);
    w_u32(0x80115664u, 0u);
    if (mode == 3)
        target = 35280u;
    else if (mode == 5)
    {
        w_u8(0x8011566Au, 0u);
        if (a1 != 0)
        {
            counter = 0xF2000003u;
            target = 1u;
        }
        else
            w_u8(0x80115668u, 1u);
    }
    else if (mode == 0)
    {
        w_u8(0x8011566Au, 127u);
        return;
    }
    else if (mode != 2)
    {
        if (r_u32(0x8011565Cu) != 0u)
            return;
        divisor = (sint32)r_u32(0x80115658u);
        if (divisor == 0)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "Original BREAK7 timer division at sub_800F60F4\n"));
            abort();
        }
        if (divisor < 70)
        {
            target = (uint16)(2116800 / divisor);
            w_u8(0x80115669u, (uint8)(r_u8(0x80115669u) + 1u));
        }
        else
            target = (uint16)(4233600 / divisor);
    }
    if ((sint8)r_u8(0x80115668u) != 0)
    {
        sub_800E3F34();
        sub_800E4214(r_u32(0x80115660u));
    }
    else
    {
        sub_800E3F34();
        sub_800F653C(counter);
        sub_800F6404(counter, target, 4096u);
        irq = (sint8)r_u8(0x8011566Au);
        if (irq == 0)
        {
            previous = sub_800E41B4(0, 0u);
            irq = (sint8)r_u8(0x8011566Au);
            callback = 0x800F6364u;
            w_u32(0x80115664u, previous);
        }
        else
            callback = (sint8)r_u8(0x80115669u) != 0 ? 0x800F63B0u : r_u32(0x80115660u);
        sub_800E41B4(irq, callback);
    }
    sub_800E3F44();
}

// FUNCTION_MARKER 0x8003CA74u 0x8003ca74
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8003CA74(sint32 primary, sint32 secondary, sint32 text_colour)
{
    uint32 first = (uint32)primary & 0xFFFFFFu;
    uint32 second = (uint32)secondary & 0xFFFFFFu;
    uint32 index, record, flag;
    uint16 handle;
    uint8 red, green, blue;
    FUNCTION_MARKER(0x8003CA74u, "SCUS_942.40");
    w_u32(0x801168E8u, first);
    for (index = 0u; index < 2u; ++index)
    {
        record = 0x8011BB44u + 36u * index;
        w_u32(record + 12u, first | 0x28000000u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
    }
    w_u32(0x8011BBE0u, 0x30000000u);
    flag = r_u8(0x8011BBE3u);
    w_u32(0x8011BBE8u, first);
    w_u32(0x8011BBF0u, first);
    w_u32(0x80116918u, second);
    w_u8(0x8011BBE3u, flag | 2u);
    for (index = 0u; index < 5u; ++index)
    {
        record = 0x8011BBF8u + 24u * index;
        w_u32(record + 12u, second | 0x40000000u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
    }
    for (index = 0u; index < 4u; ++index)
    {
        record = 0x8011BC70u + 24u * index;
        w_u32(record + 12u, second | 0x40000000u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
    }
    for (index = 0u; index < 6u; ++index)
    {
        record = 0x8011B874u + 24u * index;
        w_u32(record + 12u, second | 0x40000000u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
    }
    for (index = 0u; index < 2u; ++index)
    {
        record = 0x8011BB8Cu + 36u * index;
        w_u32(record + 12u, second | 0x28000000u);
        w_u8(record + 15u, r_u8(record + 15u) | 2u);
    }
    handle = r_u16(0x80115F10u);
    w_u32(0x80115F40u, (uint32)text_colour);
    red = (uint8)text_colour;
    green = (uint8)((uint32)text_colour >> 8);
    blue = (uint8)((uint32)text_colour >> 16);
    if (handle != 0xFFFFu)
        sub_80086E44(handle, red, green, blue);
    handle = r_u16(0x80115F12u);
    if (handle != 0xFFFFu)
        sub_80086E44(handle, red, green, blue);
    handle = r_u16(0x80115F14u);
    if (handle != 0xFFFFu)
        sub_80086E44(handle, red, green, blue);
    handle = r_u16(0x80115F20u);
    sub_80086E44(handle, red, green, blue);
    w_u32(0x80115F24u, 5u);
    return 5;
}

// FUNCTION_MARKER 0x800498B4u 0x800498b4
void sub_800498B4(void)
{
    uint32 node, body, transform, index, value, bounds[8], high_y, low_y;
    sint32 selected[3];
    sint16 corners[8][3];

    union
    {
        uint16 halves[16];
        uint32 words[8];
    } matrix;

    FUNCTION_MARKER(0x800498B4u, "SCUS_942.40");
    node = r_u32(0x80115FD4u);
    while (node)
    {
        body = r_u32(node + 12u);
        if ((uint32)r_u8(node + 34u) - 1u < 2u)
            sub_80048B0C(node);
        else if (r_u8(body + 265u) == 3u)
        {
            transform = r_u32(r_u32(node + 8u) + 12u);
            for (index = 0u; index < 9u; ++index)
            {
                value = r_u16(transform + 2u * index);
                matrix.halves[index] = (uint16)((index & 1u) ? 0u - value : value);
            }
            matrix.halves[9] = 0u;
            matrix.words[5] = r_u32(transform + 20u);
            matrix.words[6] = 0u - r_u32(transform + 24u);
            matrix.words[7] = r_u32(transform + 28u);
            sf_model_bounds_native(r_u32(node + 8u), bounds);
            high_y = 0u - bounds[5];
            low_y = 0u - bounds[1];
            bounds[1] = high_y;
            bounds[5] = low_y;
            sf_bounds_corners_native(bounds, corners, matrix.words);
            selected[0] = corners[0][0];
            selected[1] = corners[0][1];
            selected[2] = corners[0][2];
            for (index = 1u; index < 8u; ++index)
            {
                if (corners[index][1] < selected[1])
                {
                    selected[0] = corners[index][0];
                    selected[1] = corners[index][1];
                    selected[2] = corners[index][2];
                }
            }
            w_u32(body + 268u, selected[0]);
            w_u32(body + 272u, selected[1]);
            w_u32(body + 276u, selected[2]);
            w_u32(body + 280u, 0u);
        }
        node = r_u32(body + 420u);
    }
}

// FUNCTION_MARKER 0x8003BE84u 0x8003be84
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8003BE84(sint32 a1, sint32 a2)
{
    uint32 packet = 0x8011B904u + 36u * (uint32)a1;
    uint32 colour, previous, component, old_component, index, weight, result, sum, owner;
    sint32 identity, target_identity;
    FUNCTION_MARKER(0x8003BE84u, "SCUS_942.40");
    w_u32(0x8011BB2Cu + 4u * (uint32)a1, (uint32)a2);
    if (a2 < 0)
        colour = 0x00FA6464u;
    else if (a2 < 1363)
        colour = (((uint32)a2 * 768u / 4096u) & 255u) | 0xFF00u;
    else if (a2 < 2727)
        colour = ((~(((uint32)a2 - 1363u) * 768u / 4096u) & 255u) << 8) | 255u;
    else
        colour = 255u;
    previous = r_u32(packet + 12u);
    for (index = 0u; index < 3u; ++index)
    {
        component = (colour >> (8u * index)) & 255u;
        old_component = (previous >> (8u * index)) & 255u;
        if (component >= old_component)
        {
            if (component > old_component + 10u)
                component = old_component + 10u;
        }
        else if ((sint32)component < (sint32)old_component - 10)
            component = old_component - 10u;
        colour = (colour & ~(255u << (8u * index))) | (component << (8u * index));
    }
    owner = r_u32(0x80116B9Cu);
    w_u32(packet + 12u, colour | 0x28000000u);
    identity = r_s16(r_u32(owner + 20u));
    target_identity = r_s16(0x8011BA00u + 2u * (uint32)a1);
    result = (uint32)target_identity;
    if (identity == target_identity)
    {
        result = 0x00500000u;
        if (r_u8(0x80116B7Cu))
        {
            weight = (uint32)((rcos((sint32)(r_u32(0x801169A4u) << 8)) + 4096) >> 5);
            result = 0u;
            for (index = 0u; index < 3u; ++index)
            {
                component = (colour >> (8u * index)) & 255u;
                old_component = (0x00503028u >> (8u * index)) & 255u;
                sum = weight * component + (256u - weight) * old_component;
                result |= ((uint32)((sint32)sum >> 8) & 255u) << (8u * index);
            }
            result |= 0x28000000u;
            w_u32(0x8011B9E8u, result);
        }
    }
    return (sint32)result;
}

// FUNCTION_MARKER 0x800C6298u 0x800c6298
/* full static MIPS/pseudocode audit: audio-ready-callback-audit.json */
uint32 sub_800C6298(sint32 event)
{
    FUNCTION_MARKER(0x800C6298, "SCUS_942.40");
    uint32 result, elapsed, threshold, bound, cue, next, sector;
    sint16 failures;
    uint8 filter[2];

    if (event == 1)
    {
        result = r_u32(0x8011642C);
        if (!result)
            return result;
        elapsed = r_u32(0x80116424);
        threshold = r_u32(0x8011687C);
        elapsed += 32;
        w_u32(0x80116424, elapsed);
        if (threshold < elapsed)
        {
            bound = r_u32(0x801165F4) & 0xFFFFFF;
            cue = r_u32(0x80116870);
            if ((cue & 0xFFFFFF) <= 0xFFFF || bound < (cue & 0xFFFFFF) || (cue & 3))
            {
                sub_800EC914((const char *)psx_addr(0x8001388C, 24));
                w_u32(0x80116870, 0x80122328);
            }
            cue = r_u32(0x80116870);
            if (r_u32(cue))
            {
                (void)r_s16(cue + 4);
                (void)r_u32(cue + 8);
                if (!sub_8006AFD0())
                {
                    sub_800ED6FC(9, 0);
                    w_u32(0x8011642C, 0);
                    return sub_800C6264();
                }
                cue = r_u32(0x80116870);
                w_u32(0x8011687C, 64);
                sector = r_u32(cue);
                w_u32(0x80116424, 0);
                w_u32(0x80116434, 0);
                filter[0] = 1;
                w_u32(0x80116878, sector);
                filter[1] = r_u8(cue + 4);
                w_u32(0x80116880, filter[1]);
                CdControlF(13, filter);
                sector = r_u32(0x80116878);
                sub_800C64C0(6, sector);
                cue = r_u32(0x80116870);
                w_u32(cue, 0);
                next = cue + 12;
                w_u32(0x80116870, next);
                result = 0x80122328;
                if (next > 0x8012237C)
                    w_u32(0x80116870, result);
            }
            else
            {
                sub_800ED6FC(9, 0);
                result = 1;
                w_u32(0x8011642C, 0);
                w_u32(0x8011643C, result);
            }
        }
        else
        {
            result = r_u32(0x80116434);
            if (!result)
            {
                w_u32(0x80116434, 1);
                sub_800ED99C(0x80122388, 16);
                uint32 channel = r_u32(0x80116880);
                result = r_s16(0x80122388 + 2 * channel);
                w_u32(0x8011687C, result);
            }
        }
        return result;
    }
    result = 5;
    if (event == 5)
    {
        failures = r_u16(0x80116438) + 1;
        w_u16(0x80116438, failures);
        result = failures < 6;
        if (!result)
        {
            sub_800ED6FC(9, 0);
            w_u32(0x8011642C, 0);
            result = sub_800C6264();
            w_u16(0x80116438, 0);
        }
    }
    return result;
}

// FUNCTION_MARKER 0x800558C0u 0x800558c0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800558C0(sint32 a1)
{
    uint32 effect = (uint32)a1, particle, value, x, dx, y, z, dz, velocity, motion;
    uint32 point[3], projected[3], end_x, end_y, end_z;
    sint32 current, next, previous = 0, depth, result;
    FUNCTION_MARKER(0x800558C0u, "SCUS_942.40");
    current = r_s16(effect + 30u);
    while (current >= 0)
    {
        particle = 0x80137740u + 104u * (uint32)current;
        value = r_u16(particle + 36u);
        next = r_s16(particle + 38u);
        value -= 1u;
        w_u16(particle + 36u, (uint16)value);
        if (!(uint16)value)
        {
            sub_8004BEDC(a1, (sint32)particle, previous, current);
            current = next;
            continue;
        }
        point[0] = (uint32)r_s16(particle + 80u);
        point[1] = (uint32)r_s16(particle + 82u);
        point[2] = (uint32)r_s16(particle + 84u);
        sf_project_world_guest_native(particle, projected);
        if ((sint32)projected[2] <= 0)
            goto clipped;
        w_u32(particle + 64u, (uint16)projected[0] - (projected[1] << 16));
        sf_project_world_native(point, projected);
        if ((sint32)projected[2] <= 0)
            goto clipped;
        w_u32(particle + 56u, (uint16)projected[0] - (projected[1] << 16));
        depth = (sint32)projected[2];
        value = (uint32)(depth >> 2) - (uint32)(depth >> 4);
        value += (uint32)r_s8(effect + 38u) - 16u;
        w_u32(particle + 44u, (sint32)value < 0 ? 0u : value);
        goto move_particle;
    clipped:
        w_u32(particle + 64u, 0x04000400u);
        w_u32(particle + 56u, 0x04000400u);
    move_particle:
        x = r_u32(particle);
        dx = r_u32(particle + 16u);
        x += dx;
        dx = r_u32(particle + 16u);
        w_u32(particle, x);
        end_x = r_u16(particle + 80u);
        velocity = r_u32(particle + 20u);
        w_u16(particle + 80u, (uint16)(end_x + dx));
        motion = (sint32)velocity < 0 ? 0u - (uint32)((sint32)(0u - velocity) >> 12) : (uint32)((sint32)velocity >> 12);
        y = r_u32(particle + 4u);
        end_y = r_u16(particle + 82u);
        dz = r_u32(particle + 24u);
        y += motion;
        w_u16(particle + 82u, (uint16)(end_y + motion));
        z = r_u32(particle + 8u);
        velocity = r_u32(particle + 24u);
        previous = current;
        w_u32(particle + 4u, y);
        end_z = r_u16(particle + 84u);
        w_u32(particle + 8u, z + velocity);
        w_u16(particle + 84u, (uint16)(end_z + dz));
        current = next;
    }
    result = r_s16(effect + 30u);
    if (result < 0)
        w_u32(0x801166E4u, 0u);
    return result;
}

static void sf_region_colour_store(uint32 output, uint16 *native_output, uint32 channel, uint16 value)
{
    if (native_output)
        native_output[channel] = value;
    else
        w_u16(output + 2 * channel, value);
}

static sint32 sf_region_colour_core(uint32 head, uint32 object, uint32 output, uint16 *native_output)
{
    // original sha256: dc8713d46f64571163883f9efb7289697de9b1f0105d7fb2d7ca09b92dcc0ed5
    sint16 coordinates[3];
    sint32 position[3];
    uint32 totals[4] = {0, 0, 0, 0};
    uint32 model = r_u32(object + 12);
    coordinates[0] = (sint16)r_u32(model + 20);
    coordinates[1] = (sint16)r_u32(model + 24);
    coordinates[2] = (sint16)r_u32(model + 28);
    model = r_u32(object + 12);
    sf_model_position_native(model, 0, position);

    uint32 node = head;
    while (node)
    {
        uint32 candidate = r_u32(node);
        uint32 bounds = r_u32(candidate + 16);
        if ((r_u32(bounds + 40) & 0x01000000) && r_s32(bounds) < position[0] && position[0] < r_s32(bounds + 16) && r_s32(bounds + 8) < position[2] && position[2] < r_s32(bounds + 24))
        {
            uint32 colours = r_u32(bounds + 32);
            sf_region_colour_accumulate_native(colours, coordinates, totals);
        }
        node = r_u32(node + 8);
    }

    sint32 count = (sint32)totals[0];
    if (!count)
    {
        sf_region_colour_store(output, native_output, 2, 450);
        sf_region_colour_store(output, native_output, 1, 450);
        sf_region_colour_store(output, native_output, 0, 450);
        return 0;
    }
    for (uint32 channel = 0; channel < 3; ++channel)
    {
        sint32 sum = (sint32)totals[channel + 1];
        if (count == -1 && sum == (-2147483647 - 1))
            xport_mips_break(6);
        uint32 average = (uint32)(sum / count);
        sf_region_colour_store(output, native_output, channel, (uint16)(average << 4));
    }
    return 0;
}

sint32 sub_800CF77C(uint32 head, uint32 object, uint32 output)
{
    FUNCTION_MARKER(0x800CF77C, "SCUS_942.40");
    return sf_region_colour_core(head, object, output, NULL);
}

sint32 sf_region_colour_native(uint32 head, uint32 object, uint16 output[3])
{
    return sf_region_colour_core(head, object, 0, output);
}

// FUNCTION_MARKER 0x80075F98u 0x80075f98
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80075F98(uint32 model)
{
    FUNCTION_MARKER(0x80075F98, "SCUS_942.40");
    sint32 last = r_s32(r_u32(r_u32(model + 16) + 32) + 4);
    uint8 geometry[72];
    uint32 projection[20];
    uint32 result = 0;
    sint32 part;

    w_u32(0x80128E20, 3);
    w_u32(0x80128E28, 0x80128E2C);
    projection[7] = 0;
    projection[11] = 0;
    for (part = last; part >= 0; --part)
    {
        uint32 array = r_u32(model + 24);
        uint32 metadata = r_u32(model + 16);
        uint32 header = r_u32(metadata + 32);
        uint32 matrix = r_u32(array + 4 * (uint32)part);
        uint32 relative = r_u32(header + 20);
        uint32 bounds = header + relative + 32 * (uint32)part;

        if (part == last)
        {
            uint32 slot = r_u16(model + 20) & 0x3FF;
            uint32 actors = r_u32(0x80115CCC);
            uint32 actor = r_u32(actors + 76 * slot + 52);
            sint32 id = r_s16(actor + 2);
            uint32 related = actors + 76 * (uint32)id;
            uint32 program = r_u8(related + 36);
            uint32 offset = program << 5;
            if (!program)
            {
                uint32 flags = r_u32(related + 36) & 0x3000;
                if (flags == 0x1000)
                    offset = 0x260;
                else
                    offset = flags == 0x2000 ? 0x280 : 0;
            }
            bounds = r_u32(0x8010C388 + offset);
            if (!bounds)
            {
                result <<= 1;
                continue;
            }
            matrix = r_u32(r_u32(model + 24) + 32);
        }

        sf_bounds_mesh_guest_native(geometry, bounds, 0, 0);
        sub_80077BFC(matrix);
        result <<= 1;
        if (sf_box_projection_matrix_native(geometry, r_s16(0x80116A04), projection, 0x8012C7B8, matrix))
        {
            uint32 object = r_u32(0x801168F0);
            uint32 x = projection[8];
            uint32 y = projection[9];
            uint32 z = projection[10];
            uint32 fourth = projection[11];
            w_u32(object + 32, x);
            w_u32(object + 36, y);
            w_u32(object + 40, z);
            w_u32(object + 44, fourth);
            object = r_u32(0x801168F0);
            result |= 1;
            x = projection[4];
            y = projection[5];
            z = projection[6];
            fourth = projection[7];
            w_u32(object + 16, x);
            w_u32(object + 20, y);
            w_u32(object + 24, z);
            w_u32(object + 28, fourth);
        }
    }
    return (sint32)result;
}

// FUNCTION_MARKER 0x800CB250u 0x800cb250
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_view_create_core_native(uint32 reference, uint32 offset, const uint32 *native_offset, uint16 projection, uint32 ordering, uint8 layer, uint8 exponent, uint32 unused, uint32 output)
{
    uint16 count = r_u16(0x8011644C);
    w_u16(0x8011644C, count + 1);
    uint32 view = 0x8012D698 + 244 * (uint32)(sint32)(sint16)count;
    sint32 result = sub_800DB558(view);
    if (result)
        return result;
    w_u32(view + 20, 0xFFFFFFFF);
    w_u16(view + 4, projection);
    w_u8(view + 8, layer);
    w_u32(view + 12, ordering);
    w_u8(view + 9, count);
    w_u8(view + 10, exponent);
    w_u16(view + 6, 0);
    w_u32(view + 140, 0);
    w_u32(view + 144, 0);
    w_u32(view + 148, 0);
    w_u32(view + 152, 0);
    w_u32(view + 156, 0);
    w_u8(view + 18, 0);
    w_u8(view + 17, 0);
    w_u8(view + 16, 0);
    w_u8(view + 240, 0);
    w_u8(view + 224, 128);
    w_u8(view + 225, 128);
    w_u8(view + 226, 128);
    uint32 first = r_u32(0x80130EE0);
    uint32 second = r_u32(0x80130EE4);
    uint32 third = r_u32(0x80130EE8);
    w_u32(view + 104, first);
    w_u32(view + 108, second);
    w_u32(view + 112, third);
    first = r_u32(0x80130EEC);
    second = r_u32(0x80130EF0);
    third = r_u32(0x80130EF4);
    w_u32(view + 116, first);
    w_u32(view + 120, second);
    w_u32(view + 124, third);
    first = r_u32(0x80130EF8);
    second = r_u32(0x80130EFC);
    w_u32(view + 128, first);
    w_u32(view + 132, second);
    sub_800E90D4(0, view + 24);
    uint32 model = r_u32(view);
    w_u32(view + 136, view + 24);
    sint32 position[3];
    sf_model_position_native(model, reference, position);
    position[0] = (uint32)position[0] + (native_offset ? native_offset[0] : r_u32(offset));
    position[1] = (uint32)position[1] + (native_offset ? native_offset[1] : r_u32(offset + 4));
    position[2] = (uint32)position[2] + (native_offset ? native_offset[2] : r_u32(offset + 8));
    uint32 translated[3];
    translated[0] = position[0];
    translated[1] = position[1];
    translated[2] = position[2];
    sf_model_set_position_native(r_u32(view), reference, translated);
    w_u32(output, view);
    return 0;
}

sint32 sub_800CB250(uint32 reference, uint32 offset, uint16 projection, uint32 ordering, uint8 layer, uint8 exponent, uint32 unused, uint32 output)
{
    FUNCTION_MARKER(0x800CB250, "SCUS_942.40");
    return sf_view_create_core_native(reference, offset, NULL, projection, ordering, layer, exponent, unused, output);
}

sint32 sf_view_create_position_native(uint32 reference, const uint32 offset[3], uint16 projection, uint32 ordering, uint8 layer, uint8 exponent, uint32 unused, uint32 output)
{
    if (!offset)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Native view creation requires a position vector\n"));
        abort();
    }
    return sf_view_create_core_native(reference, 0, offset, projection, ordering, layer, exponent, unused, output);
}

// FUNCTION_MARKER 0x80019B94u 0x80019b94
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80019B94(sint32 input, sint32 transform, uint32 output)
{
    FUNCTION_MARKER(0x80019B94, "SCUS_942.40");
    uint32 matrix = transform;
    uint32 constant_x = r_u32(0x80010168);
    uint32 constant_y = r_u32(0x8001016C);
    uint32 constant_z = r_u32(0x80010170);
    uint16 original_rotation[9];
    sint16 rotation[9];
    sint32 direction[3];
    uint32 translation[3], value, i;
    (void)r_u32(0x80010174);
    for (i = 0; i < 9; ++i)
        original_rotation[i] = r_u16(matrix + 2 * i);
    direction[0] = (sint16)original_rotation[2];
    direction[1] = (sint16)(uint16)(0 - original_rotation[5]);
    direction[2] = (sint16)original_rotation[8];
    if (direction[1])
    {
        direction[1] = 0;
        sf_vector_normalize_native(direction);
    }
    rotation[0] = direction[2];
    rotation[1] = constant_x;
    rotation[2] = direction[0];
    rotation[3] = 0;
    rotation[4] = constant_y;
    rotation[5] = direction[1];
    rotation[6] = 0 - (uint32)direction[0];
    rotation[7] = constant_z;
    rotation[8] = direction[2];
    translation[0] = r_u32(matrix + 20);
    translation[1] = r_u32(matrix + 24);
    translation[2] = r_u32(matrix + 28);
    translation[1] = 0 - translation[1];
    sf_apply_rotation_components_guest_native(rotation, input, output);
    value = r_u32(output);
    w_u32(output, value + translation[0]);
    value = r_u32(output + 4);
    w_u32(output + 4, value + translation[1]);
    value = r_u32(output + 8) + translation[2];
    w_u32(output + 8, value);
    return (sint32)value;
}

// FUNCTION_MARKER 0x800CC47Cu 0x800cc47c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800CC47C(void)
{
    FUNCTION_MARKER(0x800CC47C, "SCUS_942.40");
    sint32 count = r_s32(0x801164C4);
    sint32 index = 0;
    uint32 offset = 0;
    if (count > 0)
    {
        do
        {
            uint32 record = 0x8012FA38 + offset;
            uint32 object = r_u32(record + 40);
            uint32 camera = r_u32(record + 8);
            if (index == 1 || object)
            {
                uint32 selected = index == 1 ? camera : object;
                uint32 transform = r_u32(selected + 12);
                uint32 published_transform = r_u32(selected + 12);
                uint8 flags = r_u8(selected + 10);
                w_u32(selected + 40, 0);
                w_u8(selected + 10, flags | 2);
                w_u32(record + 4, published_transform);
                w_u32(record + 12, 0);
                w_u16(record + 16, r_u32(transform + 20));
                uint32 y = r_u32(transform + 24);
                w_u16(record + 18, y + (index ? 128 : 40));
                uint32 z = r_u32(transform + 28);
                w_u32(record + 24, 0);
                w_u32(record + 36, 0);
                w_u32(record + 32, 0);
                w_u32(record + 28, 0);
                w_u16(record + 20, z);
                uint32 depth = r_u32(0x801164B8);
                if (index == 1)
                    w_u16(record + 22, depth + 64);
                else
                {
                    w_u16(record + 22, depth);
                    if (index)
                        w_u16(record + 22, depth - 140);
                }
                if (object && (r_u8(object + 10) & 0x10))
                {
                    uint32 metadata = r_u32(object + 16);
                    w_u32(record + 12, r_u32(metadata + 28));
                    if (index)
                    {
                        uint32 reference = r_u32(r_u32(object + 24));
                        sint32 x = (sint16)r_u16(reference + 4);
                        reference = r_u32(r_u32(object + 24));
                        (void)r_s16(reference + 10);
                        reference = r_u32(r_u32(object + 24));
                        sint32 z_offset = r_s16(reference + 16);
                        uint16 x_position = r_u16(record + 16);
                        w_u16(record + 16, x_position - (uint32)(x >> 5));
                        uint16 z_position = r_u16(record + 20);
                        w_u16(record + 20, z_position - (uint32)(z_offset >> 5));
                    }
                }
            }
            count = r_s32(0x801164C4);
            ++index;
            offset += 44;
        } while (index < count);
    }
    uint32 final_count = r_u32(0x801164C4);
    w_u32(0x8012FA3C + 44 * final_count, 0);
    sub_800CC700();
}

// FUNCTION_MARKER 0x800C0A78u 0x800c0a78
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800C0A78(sint32 paused)
{
    FUNCTION_MARKER(0x800C0A78, "SCUS_942.40");
    uint32 records = r_u32(0x801163C4);
    if (!records)
        return;
    sint16 index = r_s16(0x801163CC);
    uint32 row = records + index * 24;
    if (r_s8(row + 4) == -1 || r_s32(0x801163D0) == paused)
        return;
    if (paused)
    {
        w_u32(0x801163D4, 0);
        uint8 sequence = r_u8(row + 3);
        uint32 slot = 0x8012FF98 + (uint32)sub_800C302C(sequence) * 4;
        sint32 count = r_s16(r_u32(slot) + 6);
        for (sint32 track = 0; track < count; ++track)
        {
            index = r_s16(0x801163CC);
            records = r_u32(0x801163C4);
            sequence = r_u8(records + index * 24 + 3);
            if ((uint16)sub_800F2C24(sequence, track))
            {
                uint32 saved_count = r_u32(0x801163D4);
                w_u32(0x801163D0, 1);
                w_u8(0x80130D08 + saved_count, track);
                saved_count = r_u32(0x801163D4);
                index = r_s16(0x801163CC);
                w_u32(0x801163D4, saved_count + 1);
                records = r_u32(0x801163C4);
                sequence = r_u8(records + index * 24 + 3);
                sub_800F58E8(sequence, track);
            }
            count = r_s16(r_u32(slot) + 6);
        }
    }
    else
    {
        uint32 saved_count = r_u32(0x801163D4);
        w_u32(0x801163D0, 0);
        if (saved_count)
        {
            sub_800E3F34();
            sint32 count = r_s32(0x801163D4);
            for (sint32 cursor = 0; cursor < count; ++cursor)
            {
                index = r_s16(0x801163CC);
                uint8 track = r_u8(0x80130D08 + cursor);
                records = r_u32(0x801163C4);
                uint8 sequence = r_u8(records + index * 24 + 3);
                sub_800F5B18(sequence, track);
                count = r_s32(0x801163D4);
            }
            w_u32(0x801163D4, 0);
            sub_800E3F44();
        }
        else
        {
            uint32 resource = r_u32(0x801163C8);
            uint8 volume = r_u8(row + 9);
            sint16 pan = r_s16(row + 10);
            if (sub_800BFC68(resource, index, volume, pan) == -1)
                w_u32(0x801163D0, 1);
        }
    }
}

// FUNCTION_MARKER 0x80045138u 0x80045138
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80045138(void)
{
    uint32 index, slot, object, node, root, source, position[4], distance, shade;
    sint32 identity;
    sint16 variant, kind;
    FUNCTION_MARKER(0x80045138, "SCUS_942.40");
    for (index = 0; index < 30; ++index)
    {
        slot = 0x8012B828 + 4 * index;
        identity = r_s32(slot);
        object = r_u32(0x80127CE8 + 4 * index);
        if (identity < 0)
            continue;
        node = r_u32(r_u32(0x80116994) + 60 * (uint32)identity);
        if (!r_u32(node))
        {
            if (r_u32(object + 12))
            {
                root = r_u32(0x80115D84);
                w_u32(object + 12, 0);
                sub_800C8218(r_s32(root), object);
            }
            continue;
        }
        if (!r_u32(object + 12))
        {
            root = r_u32(0x80115D84);
            w_u32(object + 12, 0x8011C97C + 36 * index);
            sub_800C818C(r_s32(root), (sint32)object);
        }
        source = r_u32(r_u32(0x80116B9C) + 12);
        position[0] = r_u32(source);
        position[1] = r_u32(source + 4);
        position[2] = r_u32(source + 8);
        position[3] = r_u32(source + 12);
        position[1] = 0 - position[1];
        sf_spatial_distance_native_guest(position, r_u32(object + 12) + 20, &distance);
        if ((sint32)distance >= 192)
            continue;
        sf_decode_inventory_flags_native(r_u8(object + 22), &variant, &kind);
        shade = kind ? r_u8(0x8010C38F + 32 * (uint32)(sint32)kind) : 0;
        if (kind == 15)
            continue;
        sub_8008CC68(0xFFFFFFFF, (uint32)(sint32)variant, (uint32)(sint32)kind, shade, 0);
        if ((uint8)sub_8008CF8C(0))
        {
            root = r_u32(0x80115D84);
            w_u32(slot, 0xFFFFFFFF);
            sub_800C8218(r_s32(root), object);
        }
    }
    return 0;
}

// FUNCTION_MARKER 0x8001629Cu 0x8001629c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_8001629C(void)
{
    FUNCTION_MARKER(0x8001629C, "SCUS_942.40");
    sint32 saved = sub_8006B854(2);
    uint32 object, mode, event, callback;
    sub_8006B824(2, 0);
    object = r_u32(r_u32(0x80115D84));
    w_u8(0x80116962, 1);
    sub_800C7A8C(object);
    sub_800D7A28(384, 240);
    sub_800D79E8(0);
    sub_800CADE4(0, 0);
    sf_movie_close_native();
    sub_80082EC0();
    sub_80082EC0();
    if (r_u32(0x80115C78) == 3)
        sub_80016094();
    if (r_u8(0x8013D558) != 0)
    {
        sub_800CA618();
        if (r_u32(0x80115C78) == 4)
            goto dispatch;
        if (r_u8(0x8013D549) != 33)
        {
            uint32 i;
            for (i = 0; i < 12; ++i)
            {
                uint32 resource = r_u8(0x80102AE8 + i);
                if (r_u8(0x80127CA8 + resource) != 0)
                    sub_8008040C(resource, 0);
            }
            sub_80082724();
        }
    }
    mode = r_u32(0x80115C78);
    if (mode != 4)
    {
        sub_80016F90(2);
        sub_800E5000(0);
        sub_800CA718();
        sub_800E5000(0);
        sub_800CA780(-1, 7, 0x8001625C);
    }
dispatch:
    event = r_u8(0x8013D549);
    w_u8(0x8013D558, 0);
    if (event != 0)
    {
        if (event == 33)
            sub_800C8A9C(0x80016BFC, 2, 0);
        else
        {
            uint32 subject = r_u32(0x8013D54C);
            uint32 owner = r_u32(0x8013D550);
            sub_80015364(event, 3, subject, owner, 0, 0, 0, 0);
        }
    }
    sub_8006B824(2, saved);
    sub_800CA618();
    callback = r_u32(0x80115C80);
    if (callback != 0)
    {
        w_u32(0x80115C80, 0);
        return sf_scene_callback_native(callback);
    }
    return 0;
}

// FUNCTION_MARKER 0x80035D58u 0x80035d58
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80035D58(uint32 state)
{
    uint32 player, records, table, actor, previous, kind, index, record;
    uint32 first, second, active, mode, result;
    FUNCTION_MARKER(0x80035D58u, "SCUS_942.40");
    player = r_u32(0x801169D4u);
    records = r_u32(0x8010BB9Cu);
    table = r_u32(0x80115CCCu);
    previous = r_u32(state + 356u);
    actor = r_u32(table + 76u * player + 52u);
    w_u32(state + 352u, previous);
    kind = r_u8(r_u32(actor + 16u) + 8u);
    if (kind == 8u)
    {
        w_u32(state + 356u, 0u);
        return 8;
    }
    active = 0u;
    record = records;
    for (index = 0u; index < 4u; ++index, record += 28u)
    {
        first = r_u32(record);
        second = r_u32(record + 4u);
        /* bit clearing affects unused local copies, not these captured words */
        if (index != 3u && (first != 0u || second != 0u) && (r_u32(record + 8u) != 0u || r_u32(record + 12u) != 0u || r_u32(record + 16u) != 0u))
        {
            active = 1u;
            break;
        }
    }
    mode = r_u32(state + 24u);
    if (mode != 0u)
    {
        if (active != 0u)
        {
            w_u32(state + 356u, 1u);
            return 1;
        }
        w_u32(state + 356u, mode == 2u ? 2u : 3u);
        return 3;
    }
    if (active != 0u)
    {
        w_u32(state + 356u, 0u);
        return 1;
    }
    kind = r_u8(r_u32(actor + 16u) + 8u);
    result = kind - 1u < 2u;
    if (result != 0u)
        result = r_u32(state + 356u) - 2u < 2u;
    if (result == 0u)
        w_u32(state + 356u, 0u);
    return (sint32)result;
}

void sf_motion_position_guest_native(uint32 input, uint32 transform, uint32 output[3])
{
    uint32 constant_x = r_u32(0x80010168);
    uint32 constant_y = r_u32(0x8001016C);
    uint32 constant_z = r_u32(0x80010170);
    uint16 original_rotation[9];
    sint32 direction[3];
    uint32 translation[3], index;
    MATRIX rotation;
    VECTOR position, result;
    (void)r_u32(0x80010174);
    for (index = 0; index < 9; ++index)
        original_rotation[index] = r_u16(transform + 2 * index);
    direction[0] = (sint16)original_rotation[2];
    direction[1] = (sint16)(uint16)(0 - original_rotation[5]);
    direction[2] = (sint16)original_rotation[8];
    if (direction[1])
    {
        direction[1] = 0;
        sf_vector_normalize_native(direction);
    }
    rotation.m[0][0] = direction[2];
    rotation.m[0][1] = constant_x;
    rotation.m[0][2] = direction[0];
    rotation.m[1][0] = 0;
    rotation.m[1][1] = constant_y;
    rotation.m[1][2] = direction[1];
    rotation.m[2][0] = 0 - (uint32)direction[0];
    rotation.m[2][1] = constant_z;
    rotation.m[2][2] = direction[2];
    /* only the low half of GTE rotation control four is consumed */
    ((uint8 *)&rotation)[18] = 0;
    ((uint8 *)&rotation)[19] = 0;
    translation[0] = r_u32(transform + 20);
    translation[1] = r_u32(transform + 24);
    translation[2] = r_u32(transform + 28);
    translation[1] = 0 - translation[1];
    position.vx = r_s32(input);
    position.vy = r_s32(input + 4);
    position.vz = r_s32(input + 8);
    ApplyMatrixLV(&rotation, &position, &result);
    output[0] = result.vx;
    output[1] = result.vy;
    output[2] = result.vz;
    output[0] += translation[0];
    output[1] += translation[1];
    output[2] += translation[2];
}
