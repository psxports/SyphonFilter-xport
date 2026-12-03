#include "game_draft.h"
#include "psx_gpu.h"
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_8002FC5C(sint32 *output);

extern uint32 sub_80089440(uint32 unused, uint32 buckets, uint32 bounds);
extern uint32 sub_8008A3BC(uint32 actor, uint32 state);
extern uint32 sub_8008A3FC(uint32 actor, uint32 state);
extern uint32 sub_8008C464(sint16 identity);

sint32 sub_800E4C84(sint32 mode);
void sub_800E4F68(sint32 mask);
extern sint32 sub_800E5184(uint32 rectangle, uint8 red, uint8 green, uint8 blue);

extern uint32 sub_800E5DC4(uint32 packet, uint32 rectangle);

void sub_800E81D4(uint32 box, uint32 ordering_table, uint16 depth);

sint32 sub_800ED558(sint32 mode, uint32 result);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8009498Cu 0x8009498c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_plane_aligned_matrix_values(uint32 direction, uint32 output, const sint32 *native_direction)
{
    uint32 first[8], second[8], plane[8], index, first_height, second_height;
    uint8 valid;
    for (index = 0; index < 4; ++index)
        first[index] = r_u32(0x80013564 + 4 * index);
    for (index = 0; index < 4; ++index)
        first[index + 4] = r_u32(0x80013554 + 4 * index);
    for (index = 0; index < 4; ++index)
        second[index] = r_u32(0x80013574 + 4 * index);
    for (index = 0; index < 4; ++index)
        second[index + 4] = r_u32(0x80013584 + 4 * index);
    for (index = 0; index < 3; ++index)
        first[index] = (sint32)first[index] / 32;
    for (index = 0; index < 8; ++index)
        plane[index] = r_u32(0x80013594 + 4 * index);
    for (index = 0; index < 4; ++index)
        plane[index + 4] = (native_direction ? native_direction[index] : r_u32(direction + 4 * index));
    sf_plane_height_native(first, plane, &valid, &first_height);
    if (!valid)
        return valid;
    first[0] <<= 5;
    first[1] = first_height << 5;
    first[2] <<= 5;
    for (index = 0; index < 3; ++index)
        second[index] = (sint32)second[index] / 32;
    for (index = 0; index < 8; ++index)
        plane[index] = r_u32(0x80013594 + 4 * index);
    for (index = 0; index < 4; ++index)
        plane[index + 4] = (native_direction ? native_direction[index] : r_u32(direction + 4 * index));
    sf_plane_height_native(second, plane, &valid, &second_height);
    if (!valid)
        return valid;
    second[0] <<= 5;
    second[1] = second_height << 5;
    second[2] <<= 5;
    if (first[0] + 32358 > 0xFCCC || first[1] + 32358 > 0xFCCC || first[2] + 32358 > 0xFCCC)
        sf_vector_rescale_native(first, 32358, first);
    if (second[0] + 32358 > 0xFCCC || second[1] + 32358 > 0xFCCC || second[2] + 32358 > 0xFCCC)
        sf_vector_rescale_native(second, 32358, second);
    w_u16(output, first[0]);
    w_u16(output + 6, first[1]);
    w_u16(output + 12, first[2]);
    w_u16(output + 2, first[4]);
    w_u16(output + 8, first[5]);
    w_u16(output + 14, first[6]);
    w_u16(output + 4, second[0]);
    w_u16(output + 10, second[1]);
    w_u16(output + 16, second[2]);
    w_u32(output + 20, second[4]);
    w_u32(output + 24, second[5]);
    w_u32(output + 28, second[6]);
    return valid;
}

sint32 sub_8009498C(uint32 direction, uint32 output)
{
    FUNCTION_MARKER(0x8009498C, "SCUS_942.40");
    return sf_plane_aligned_matrix_values(direction, output, NULL);
}

sint32 sf_plane_aligned_matrix_native(const sint32 direction[4], uint32 output)
{
    return sf_plane_aligned_matrix_values(0, output, direction);
}

// FUNCTION_MARKER 0x800CA7FCu 0x800ca7fc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint8 sf_frame_display_y_low_native(void)
{
    DISPENV environment;
    if (!gpu_get_display_env(&environment))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Native GPU display environment is unavailable\n"));
        abort();
    }
    return (uint8)environment.disp.y;
}

sint32 sub_800CA7FC(void)
{
    FUNCTION_MARKER(0x800CA7FCu, "SCUS_942.40");
    uint32 frame_ordering = 0x8012CD10u + 20u * (uint32)r_s16(0x8011645Eu);
    uint16 width, height;
    sint32 result;
    uint8 cleared = 0u;
    ResetGraph(1);
    if (r_u8(0x801165BBu) == 0u)
        sub_800C77F4(0x800E9024u, 3, 0x80027DF8u, 0);
    else
        sub_800E9024();
    sf_display_dimensions_native(&width, &height);
    SetDispMask(r_s32(0x80116448u) >= 8);
    if ((r_u16(0x8012D69Eu) & 2u) != 0u)
    {
        result = sf_movie_tick_native();
        if (result != 0)
            return result;
        if ((r_u16(0x8012D792u) & 4u) != 0u)
        {
            sint16 index = (sint16)(r_u16(0x8011645Eu) + 2u);
            sub_800E9C14(0x8013D560u + 20u * (uint32)index);
        }
    }
    else
    {
        uint8 display_y = sf_frame_display_y_low_native();
        uint32 layer;
        for (layer = 0u; layer < 5u; ++layer)
        {
            uint32 number = 0u;
            uint32 record = 0x8012D698u;
            if (r_u16(0x8011644Cu) == 0u)
                continue;
            do
            {
                uint32 page = r_u8(record + 9u);
                uint32 frame = r_u16(0x8011645Eu);
                sint16 index = (sint16)(frame + 2u * page);
                uint32 ordering = 0x8013D560u + 20u * (uint32)index;
                uint32 rectangle;
                if (r_u32(ordering) == 0u || r_u8(record + 8u) != layer)
                    goto next_record;
                rectangle = r_u32(record + 12u);
                if (r_s16(rectangle + 4u) == 0 || r_s16(rectangle + 6u) == 0)
                    goto next_record;
                if (display_y == 0u)
                {
                    sint32 y = r_s16(rectangle + 2u);
                    if (y < 240)
                        w_u16(rectangle + 2u, y + 240);
                    else
                    {
                        uint32 current = r_u32(record + 12u);
                        w_u16(current + 2u, r_u16(current + 2u) - 240u);
                    }
                }
                else if (r_s16(rectangle + 2u) >= 240)
                {
                    uint32 current = r_u32(record + 12u);
                    w_u16(current + 2u, r_u16(current + 2u) - 240u);
                }
                if ((r_u16(record + 6u) & 1u) != 0u)
                {
                    uint32 packet = 0x80122400u + 12u * (uint32)index;
                    uint32 length, tail, slot;
                    rectangle = r_u32(record + 12u);
                    SetDrawArea((DR_AREA *)psx_addr(packet, sizeof(DR_AREA)), (const PSX_RECT *)psx_addr(rectangle, sizeof(PSX_RECT)));
                    length = r_u32(ordering);
                    tail = r_u32(ordering + 4u);
                    slot = tail + (4u << (length & 31u)) - 4u;
                    if ((r_u32(slot) & 0x00FFFFFFu) != (packet & 0x00FFFFFFu))
                        AddPrim(psx_addr(slot, 4u), psx_addr(packet, sizeof(DR_AREA)));
                    if (cleared == 0u)
                    {
                        uint32 first, second;
                        PSX_RECT clear_rectangle;
                        uint8 red, green, blue;
                        rectangle = r_u32(record + 12u);
                        first = r_u32(rectangle);
                        second = r_u32(rectangle + 4u);
                        clear_rectangle.x = (sint16)first;
                        clear_rectangle.y = (sint16)(first >> 16);
                        clear_rectangle.w = (sint16)second;
                        clear_rectangle.h = (sint16)(second >> 16);
                        if (clear_rectangle.h != 240)
                        {
                            clear_rectangle.h = 240;
                            clear_rectangle.y = clear_rectangle.y < 240 ? 0 : 240;
                        }
                        if ((r_u16(record + 6u) & 0x10u) != 0u)
                        {
                            uint32 colour = r_u32(0x80116B28u);
                            uint32 filter = r_u32(0x80116540u);
                            if (colour == filter)
                            {
                                red = colour;
                                green = colour >> 8;
                                blue = colour >> 16;
                                goto clear;
                            }
                        }
                        red = r_u8(record + 16u);
                        green = r_u8(record + 17u);
                        blue = r_u8(record + 18u);
                    clear:
                        cleared = 1u;
                        ClearImage(&clear_rectangle, red, green, blue);
                    }
                    else if ((r_u16(record + 6u) & 8u) != 0u)
                    {
                        struct
                        {
                            uint32 attribute;
                            uint16 x, y, width, height;
                            uint8 red, green, blue;
                        } box;

                        uint32 origin, value;
                        sint32 y;
                        box.attribute = 0u;
                        rectangle = r_u32(record + 12u);
                        origin = r_u16(0x8012C7B0u);
                        value = r_u16(rectangle);
                        box.x = value - origin;
                        rectangle = r_u32(record + 12u);
                        y = r_s16(rectangle + 2u);
                        if (y >= 240)
                            w_u16(rectangle + 2u, y - 240);
                        rectangle = r_u32(record + 12u);
                        origin = r_u16(0x8012C7B2u);
                        value = r_u16(rectangle + 2u);
                        box.y = value - origin;
                        rectangle = r_u32(record + 12u);
                        box.width = r_u16(rectangle + 4u);
                        rectangle = r_u32(record + 12u);
                        box.height = r_u16(rectangle + 6u);
                        box.red = r_u8(record + 16u);
                        box.green = r_u8(record + 17u);
                        box.blue = r_u8(record + 18u);
                        length = r_u32(ordering);
                        const GsSpriteGuestBinding binding = {0u, 0x8012F9F8u, 0x8012C8A0u};
                        GsSortBoxFillGuest(&binding, &box, ordering, (uint16)((1u << (length & 31u)) - 2u));
                    }
                    sub_800E9C14(ordering);
                }
            next_record:
                ++number;
                record += 244u;
            } while (number < r_u16(0x8011644Cu));
        }
    }
    if ((r_u16(0x8012D69Eu) & 2u) == 0u)
    {
        if (r_s16(0x801164DAu) != 0 || r_u8(0x8011646Eu) != 0u)
            sub_800E9C14(frame_ordering);
    }
    return 0;
}

// FUNCTION_MARKER 0x80027E50u 0x80027e50
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80027E50(uint32 mask, uint32 event)
{
    FUNCTION_MARKER(0x80027E50u, "SCUS_942.40");
    uint32 identity = r_u32(event);
    uint32 objects = r_u32(0x80115CCCu);
    uint32 actor = r_u32(objects + 76u * identity + 52u);
    uint32 part = r_u32(event + 4u);
    uint32 object = r_u32(actor + 8u);
    uint32 model = (uint32)sub_800CB6DC(object, (sint32)part);
    uint32 controller;
    uint32 state;
    uint32 actions;
    uint32 entry;
    uint32 head;
    sint32 selected = -1;
    uint32 index;
    w_u32(model + 32u, r_u32(model + 32u) & ~mask);
    controller = r_u32(actor + 16u);
    state = r_u32(controller + 12u) + 8u;
    actions = r_u32(controller + 20u);
    if (!actions)
        return controller;
    part = r_u32(event + 4u);
    entry = actions + (part << 5);
    head = r_u32(entry + 28u);
    if (r_u8(entry))
    {
        if (mask == 0x80000000u)
            sub_80028720((sint32)actor, (sint32)part, -1);
        if (head && r_u32(head) != 0xFFFFFFFFu)
        {
            uint32 cursor = head;
            uint32 category = mask & 0xFFFF0000u;
            index = 0u;
            for (;;)
            {
                uint8 matched = 0u;
                if (category == 0x04000000u && (mask & 255u) == r_u32(cursor))
                {
                    uint32 next = 0xFFFFFFFFu;
                    matched = 1u;
                    if (r_u32(cursor + 8u) != 0xFFFFFFFFu)
                        next = index + 1u;
                    else
                    {
                        uint32 data = r_u32(event + 16u);
                        uint8 format = r_u8(event + 9u);
                        uint32 payload = r_u32(event + 12u);
                        uint32 property = sub_800282C4(data, format, (sint32)payload);
                        uint32 kind = r_u32(model + 40u);
                        if ((kind == 0x8000u && r_s8(property + 9u) == -1) || (kind == 0x4000u && r_s8(property + 10u) == -1) || r_s8(property + 11u) == -1)
                            next = 0u;
                    }
                    if (next != 0xFFFFFFFFu)
                    {
                        uint32 flags = r_u32(model + 32u);
                        uint32 code = r_u32(head + (next << 3));
                        w_u32(model + 32u, (flags & 0xFFFFFF00u) | code | 0x04000000u);
                    }
                }
                else if (category == 0x80000000u && r_u32(cursor) == 0xFFFFFFFFu)
                    matched = 1u;
                if (matched)
                {
                    uint32 data = r_u32(event + 16u);
                    sint16 sender = r_s16(actor + 2u);
                    uint8 frame = r_u8(data + 4u);
                    uint32 callback = r_u32(cursor + 4u);
                    sf_model_event_callback_native(callback, sender, frame, index);
                    break;
                }
                cursor += 8u;
                ++index;
                if (r_u32(cursor) == 0xFFFFFFFFu)
                    break;
            }
        }
    }
    for (index = 0u; index < 3u; ++index)
    {
        uint32 candidate = r_u32(state + 4u * index + 4u);
        if (candidate != 255u && candidate == r_u32(event + 4u))
        {
            selected = (sint32)index;
            break;
        }
    }
    if (selected != -1)
    {
        uint32 slot = state + 4u * (uint32)selected;
        if (r_u32(slot + 16u) == 1u && (mask & 0xFFFF0000u) == r_u32(entry + 24u))
        {
            uint32 bytes = state + 2u * (uint32)selected;
            w_u32(slot + 16u, 2u);
            w_u32(slot + 28u, r_u8(r_u32(event + 16u) + 4u));
            w_u8(bytes + 40u, r_u8(event + 8u));
            w_u8(bytes + 41u, r_u8(event + 9u));
            w_u32(slot + 48u, r_u32(event + 12u));
            sub_80028F3C(r_s16(actor + 2u), 91);
        }
    }
    if (mask == 0x80000000u)
    {
        uint32 data = r_u32(event + 16u);
        uint8 format = r_u8(event + 9u);
        uint32 payload = r_u32(event + 12u);
        uint32 property = sub_800282C4(data, format, (sint32)payload);
        uint8 action = r_u8(property + 15u);
        uint32 queued;
        if (action)
            sub_80028F3C(r_s16(actor + 2u), action);
        queued = r_u32(property + 16u);
        if (!queued)
        {
            queued = r_u8(property + 20u);
            if (!queued)
                return 0u;
        }
        index = (uint32)(sint32)r_s16(state + 100u);
        queued = state + 20u * index;
        w_u32(queued + 104u, r_u32(event));
        w_u8(queued + 112u, r_u8(event + 8u));
        w_u8(queued + 113u, r_u8(event + 9u));
        w_u32(queued + 116u, r_u32(event + 12u));
        w_u32(queued + 120u, r_u32(event + 16u));
        w_u16(state + 100u, (uint16)(r_u16(state + 100u) + 1u));
        return (uint32)sub_80028F3C(r_s16(actor + 2u), 91);
    }
    return 0x80000000u;
}

// FUNCTION_MARKER 0x8003F634u 0x8003f634
sint32 sub_8003F634(void)
{
    uint32 active = 0u, enabled = 0u, changed = 0u;
    uint32 entity, descriptor, owner_root, row, state_byte, state_bits;
    uint32 camera, source, object, random, colour;
    sint32 id, mode, result, target = -1, kind, offset;
    sint32 position[4];
    FUNCTION_MARKER(0x8003F634u, "SCUS_942.40");
    if (r_u8(0x80116B7Cu))
    {
        entity = r_u32(0x80116B9Cu);
        active = r_s16(r_u32(entity + 20u)) >= 0;
    }
    if (r_u32(0x80115E80u) != 1u)
        goto process;
    entity = r_u32(0x80116B9Cu);
    descriptor = r_u32(entity + 16u);
    if (r_u8(descriptor + 8u) != 8u)
        goto enable;
    if (!(r_u32(descriptor) & 0x200000u))
        goto process;
    id = r_s16(entity + 2u);
    if ((uint32)id == r_u32(0x80116AB0u))
    {
        if (r_u32(0x80115FB8u) == 19u)
            goto process;
    }
    else
    {
        owner_root = r_u32(0x80115CCCu);
        row = owner_root + 76u * (uint32)id;
        state_byte = r_u8(row + 36u);
        if (state_byte)
        {
            if (state_byte == 19u)
                goto process;
        }
        else if ((r_u32(row + 36u) & 0x3000u) == 0x1000u)
            goto process;
    }
    entity = r_u32(0x80116B9Cu);
    id = r_s16(entity + 2u);
    if ((uint32)id == r_u32(0x80116AB0u))
    {
        if (r_u32(0x80115FB8u) == 20u)
            goto process;
        goto enable;
    }
    owner_root = r_u32(0x80115CCCu);
    row = owner_root + 76u * (uint32)id;
    state_byte = r_u8(row + 36u);
    if (state_byte)
    {
        if (state_byte == 20u)
            goto process;
    }
    else
    {
        state_bits = r_u32(row + 36u) & 0x3000u;
        if (state_bits == 0x2000u)
            goto process;
    }
enable:
    enabled = 1u;
process:
    if ((active || enabled) && r_s16(r_u32(r_u32(0x80116B9Cu) + 24u) + 8u) > 0)
    {
        mode = r_s16(0x801169EEu);
        if (mode == 0)
            sub_8003E6E0((sint8)active);
        else if (r_s16(0x801169EEu) == (active ? 2 : 1))
        {
            sub_8003E87C();
            sub_8003E6E0((sint8)active);
        }
        mode = r_s16(0x801169EEu);
        if (!mode)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "8003F634: reticle initialization did not produce a live mode\n"));
            abort();
        }
        sub_8003E908(1);
        if (active)
            sf_reticle_position_native(position);
        else
        {
            source = sub_8002FC5C(&target);
            position[0] = r_s32(source);
            position[1] = r_s32(source + 4u);
            position[2] = r_s32(source + 8u);
        }
        if (active && r_s32(0x80116674u) >= 4)
            sf_reticle_clamp_native(position);
        if ((uint32)position[0] - (uint32)(sint32)r_s16(0x801169E8u) + 16u >= 33u || (uint32)position[1] - (uint32)(sint32)r_s16(0x801169EAu) + 16u >= 33u || (uint32)position[2] - (uint32)(sint32)r_s16(0x801169ECu) + 16u >= 33u)
        {
            w_u16(0x801169E8u, (uint16)position[0]);
            w_u16(0x801169EAu, (uint16)position[1]);
            w_u16(0x801169ECu, (uint16)position[2]);
            changed = 1u;
        }
        else if (r_s32(0x80116674u) < 4)
            changed = 1u;
    }
    else
    {
        result = sub_8003E908(-1);
        changed = 1u;
        if (!result)
            return result;
        position[0] = r_s16(0x801169E8u);
        position[1] = r_s16(0x801169EAu);
        position[2] = r_s16(0x801169ECu);
    }
    camera = r_u32(0x80115D84u);
    sf_project_position_inplace_native(position, r_u32(camera));
    result = (sint32)(0u - (uint32)position[1]);
    mode = r_s16(0x801169EEu);
    position[1] = result;
    if (!mode)
        return result;
    if (mode == 1)
        sf_reticle_trail_native(position, changed);
    else
    {
        kind = 0;
        if (target >= 0)
        {
            owner_root = r_u32(0x80115CCCu);
            object = r_u32(owner_root + 76u * (uint32)target + 52u);
            kind = (sint16)sub_800D0028(r_u32(object + 8u));
        }
        sf_reticle_variant_native(position, (sint32)changed, kind);
    }
    random = randPSX() & 31u;
    colour = ((random + 33u) << 16) | ((random | 0xE0u) << 8) | (random + 33u) | 0x40000000u;
    for (offset = 264; offset >= 0; offset -= 24)
        w_u32(0x8011C144u + (uint32)offset, colour);
    return offset;
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D5100_stage1(sint32 input1, sint32 input2, sint32 input3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D5100_stage2(sint32 input1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D5100_stage3(sint32 input1);

// FUNCTION_MARKER 0x800D5100u 0x800d5100
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint32 sf_scene_clip_add(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left + (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

static sint32 sf_scene_clip_subtract(sint32 left, sint32 right, uint32 site)
{
    sint64 value = (sint64)left - right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

static uint32 sf_scene_clip_vertex(uint32 vertex, uint32 pool, sint32 center_x, sint32 center_y, sint32 center_z, sint32 extent, uint32 site)
{
    uint32 position = pool + ((uint32)r_s8(vertex + 11) << 3);
    sint32 x, y, z, distance_x, distance_y, distance_z;
    x = r_s16(position);
    z = r_s16(position + 4);
    distance_x = x - center_x;
    distance_z = z - center_z;
    if (distance_x < 0)
        distance_x = -distance_x;
    distance_x = sf_scene_clip_subtract(distance_x, extent, site);
    y = r_s16(position + 2);
    if (distance_x > 0)
        return 0;
    distance_y = y - center_y;
    if (distance_z < 0)
        distance_z = -distance_z;
    distance_z = sf_scene_clip_subtract(distance_z, extent, site + 0x18);
    if (distance_z > 0)
        return 0;
    if (distance_y < 0)
        distance_y = -distance_y;
    distance_y = sf_scene_clip_subtract(distance_y, extent, site + 0x30);
    return distance_y <= 0 ? 2 : 1;
}

void sf_scene_reject_polygon(uint32 scratch)
{
    uint32 contribution, count;
    contribution = sf_gte_read_data(26);
    count = r_u32(scratch + 0x3AC);
    if (contribution && count)
        w_u32(scratch + 0x3AC, count - 1);
}

uint32 sub_800D5100(uint32 region, uint32 scratch, uint32 vertex0, uint32 vertex1, uint32 vertex2, sint32 extent, uint32 record, uint32 vertex_pool, uint32 *fourth_vertex, uint32 *descriptor)
{
    uint32 record_data, resource, classification, crossing = 0, packed, flags;
    uint32 free_record, next_free, list_slot, previous_head, increment, address;
    uint32 first_index, second_index, third_index, fourth_index, contribution;
    sint32 center_x, center_y, center_z, depth0, depth1, depth2;
    sint32 minimum, maximum, reference_depth, upper, lower;
    FUNCTION_MARKER(0x800D5100, "SCUS_942.40");
    record_data = r_u32(record + 12);
    resource = r_u32(region + 8);
    if (!record_data)
        goto finish;
    center_x = r_s16(region + 16);
    if (!resource)
        goto finish;
    center_z = r_s16(region + 20);
    center_y = r_s16(region + 18);
    classification = sf_scene_clip_vertex(vertex0, vertex_pool, center_x, center_y, center_z, extent, 0x800D514C);
    if (classification == 2)
        goto inside;
    crossing |= classification;
    classification = sf_scene_clip_vertex(vertex1, vertex_pool, center_x, center_y, center_z, extent, 0x800D51B8);
    if (classification == 2)
        goto inside;
    crossing |= classification;
    classification = sf_scene_clip_vertex(vertex2, vertex_pool, center_x, center_y, center_z, extent, 0x800D5224);
    if (classification == 2)
        goto inside;
    crossing |= classification;
    flags = r_u32(scratch + 0x3B0);
    packed = r_u32(scratch + 0x3B8);
    if ((sint32)flags <= 0)
    {
        classification = sf_scene_clip_vertex(scratch + 4 * (packed & 0xFF), vertex_pool, center_x, center_y, center_z, extent, 0x800D52B0);
        if (classification == 2)
            goto inside;
        crossing |= classification;
    }
    if (!crossing)
        goto finish;
    goto select_depth;
inside:
    crossing = 0;
select_depth:
    depth0 = r_s16(vertex0 + 4);
    depth1 = r_s16(vertex1 + 4);
    depth2 = r_s16(vertex2 + 4);
    minimum = maximum = depth0;
    if (depth1 >= maximum)
        maximum = depth1;
    if (minimum >= depth1)
        minimum = depth1;
    if (depth2 >= maximum)
        maximum = depth2;
    if (minimum >= depth2)
        minimum = depth2;
    reference_depth = r_s16(scratch + 0x3FA);
    upper = maximum + 12;
    lower = minimum - 12;
    if (upper >= reference_depth)
    {
        classification = reference_depth < lower;
        reference_depth = 1;
        if (!classification)
            w_u8(scratch + 0x3F5, 1);
    }
    if ((r_s8(scratch + 0x3F6) & 2) && reference_depth < lower)
        w_u8(scratch + 0x3F5, 3);
    if (r_u32(0x801164B4))
    {
        packed = ((record << 10) >> 8) | 0x34000000;
        sf_gte_write_data(20, packed);
        sf_gte_write_data(21, packed);
        sf_gte_write_data(22, packed);
    }
    resource = r_u32(region + 8);
    free_record = r_u32(0x801164D0);
    list_slot = resource + 40;
    previous_head = r_u32(list_slot);
    if (!free_record)
        goto finish;
    sf_gte_write_data(27, 0);
    next_free = r_u32(free_record + 4);
    w_u32(list_slot, free_record);
    w_u32(0x801164D0, next_free);
    w_u32(free_record + 4, previous_head);
    flags = r_u32(scratch + 0x3B0);
    if ((sint32)flags < 0)
    {
        w_u32(free_record + 8, 4);
        first_index = (uint32)r_s8(vertex0 + 11) << 3;
        second_index = (uint32)r_s8(vertex1 + 11) << 3;
        w_u32(free_record + 28, vertex_pool + first_index);
        third_index = (uint32)r_s8(vertex2 + 11) << 3;
        w_u32(free_record + 32, vertex_pool + second_index);
        w_u32(free_record + 40, vertex_pool + third_index);
        packed = r_u32(scratch + 0x3B8);
        address = scratch + 4 * (packed & 0xFF);
        fourth_index = (uint32)r_s8(address + 11) << 3;
        w_u32(free_record + 36, vertex_pool + fourth_index);
        address = sf_scene_clip_add(record, 4, 0x800D5530);
        increment = 2;
        w_u32(free_record + 12, address);
    }
    else
    {
        w_u32(free_record + 8, 3);
        first_index = (uint32)r_s8(vertex0 + 11) << 3;
        second_index = (uint32)r_s8(vertex1 + 11) << 3;
        w_u32(free_record + 28, vertex_pool + first_index);
        third_index = (uint32)r_s8(vertex2 + 11) << 3;
        w_u32(free_record + 32, vertex_pool + second_index);
        w_u32(free_record + 36, vertex_pool + third_index);
        address = sf_scene_clip_add(record, 15, 0x800D5450);
        w_u32(free_record + 12, address);
        increment = 1;
    }
    w_u32(free_record + 16, free_record + 20);
    packed = r_u32(record + 12);
    w_u16(free_record + 20, (sint32)(packed << 24) >> 18);
    w_u16(free_record + 22, (sint32)((packed & 0xFF00) << 16) >> 18);
    w_u16(free_record + 24, ((sint32)(packed << 8) >> 18) & 0xFFC0);
    w_u16(free_record + 26, crossing);
    resource = r_u32(region + 8);
    contribution = r_u32(scratch + 0x3AC);
    if (r_s16(resource + 20))
    {
        w_u32(scratch + 0x3AC, contribution + increment);
        sf_gte_write_data(26, increment);
    }
finish:
    *fourth_vertex = r_u32(scratch + 0x3A4);
    *descriptor = r_u32(record);
    return region;
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage1(sint32 input1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage2(sint32 input1, sint32 input2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage3(sint32 input1, sint32 input2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage4(uint32 memory1, uint32 memory2, uint32 memory3, uint32 memory4, uint32 memory5, uint32 memory6);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage5(uint32 memory1, uint32 memory2, uint32 memory3, uint32 memory4, uint32 memory5, uint32 memory6);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage6(uint32 memory1, sint32 input2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage7(sint32 input1, sint32 input2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage8(uint32 memory1, uint32 memory2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage9(uint32 memory1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage10(void);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage11(sint32 *output1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage12(sint32 *output1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage13(uint32 memory1, uint32 memory2, uint32 memory3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage14(uint32 memory1, uint32 memory2);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage15(uint32 memory1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage16(uint32 memory1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D2424_stage17(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);

// FUNCTION_MARKER 0x800D2424u 0x800d2424
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint32 sf_triangle_add_24(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < (-2147483647 - 1) || sum > 2147483647)
        xport_mips_overflow_exception(site);
    return (uint32)sum;
}

void sub_800D2424(uint32 model, sint32 packed_mode, uint32 ordering, uint32 descriptor)
{
    uint32 polygon, chunk, matrices, colors, packet, scratch, chunks, batches;
    uint32 words[8], index, floor, replicated, vertices, output, next_chunk;
    uint32 packed0, packed1, position0, position1, position2, depth0, depth1, depth2;
    uint32 depth, slot, uv0, uv1, link, triangles;
    sint32 facing, x, y, unused_color;
    uint32 mode = packed_mode >> 16, bias = (uint16)packed_mode;
    FUNCTION_MARKER(0x800D2424, "SCUS_942.40");
    // original sha256: beb71ddf71cb5de09b460d6476a46bccdc460e762c236cff03720147f73c5146
    words[0] = r_u32(0x8011652C);
    words[1] = r_u32(0x80116530);
    w_u32(0x1F8000BC, 0x1F8000C0);
    w_u32(0x1F8003F0, words[0]);
    w_u32(0x1F8003F4, words[1]);
    unused_color = r_s16(0x8011644E);
    (void)unused_color;
    colors = r_u32(0x8011651C);
    for (index = 0; index < 5; ++index)
        words[index] = r_u32(0x8012DB98 + 4 * index);
    for (index = 0; index < 5; ++index)
        w_u32(0x1F8003B0 + 4 * index, words[index]);
    for (index = 0; index < 8; ++index)
        words[index] = r_u32(0x80130CD8 + 4 * index);
    for (index = 0; index < 8; ++index)
        w_u32(0x1F8003D0 + 4 * index, words[index]);
    polygon = model + 36;
    packet = r_u32(0x8012C8A0);
    uint32 section_offset = r_u32(model + 8) << 2;
    chunk = sf_triangle_add_24(model + 36, section_offset, 0x800D254C);
    matrices = r_u32(descriptor + 24);
    chunks = r_u32(model + 4);
    scratch = 0x1F800000;
    for (;;)
    {
        sub_800D2168(r_u32(matrices));
        floor = r_u32(0x1F8003F4);
        replicated = (floor << 16) | floor;
        words[0] = r_u32(colors);
        words[1] = r_u32(colors + 4);
        words[2] = r_u32(colors + 8);
        xport_gte_write_control(16, words[0] | (floor << 16));
        xport_gte_write_control(17, words[1] | floor);
        xport_gte_write_control(18, replicated);
        xport_gte_write_control(19, words[2] | (floor << 16));
        xport_gte_write_control(20, replicated);
        colors += 12;
        batches = r_u32(chunk + 8);
        vertices = chunk + 68;
        output = scratch;
        do
        {
            for (index = 0; index < 6; ++index)
                sf_gte_write_data(index, r_u32(vertices + 4 * index));
            sf_gte_execute(0x280030);
            --batches;
            vertices += 24;
            w_u32(output, sf_gte_read_data(12));
            w_u32(output + 4, sf_gte_read_data(17));
            w_u32(output + 8, sf_gte_read_data(13));
            w_u32(output + 12, sf_gte_read_data(18));
            w_u32(output + 16, sf_gte_read_data(14));
            w_u32(output + 20, sf_gte_read_data(19));
            output += 24;
        } while (batches);
        --chunks;
        next_chunk = r_u32(chunk);
        if (!chunks)
            break;
        matrices += 4;
        uint32 cache_stride = r_u16(chunk + 52) << 3;
        scratch = sf_triangle_add_24(scratch, cache_stride, 0x800D2638);
        chunk += next_chunk;
    }
    sf_gte_write_data(6, 0x24FFFFFF);
    sf_gte_write_data(8, 0);
    sf_gte_write_data(0, 4095);
    sf_gte_write_data(1, 4095);
    sf_gte_execute(0xE80413);
    triangles = r_u32(chunk + 4) - 1;
    do
    {
        packed0 = r_u32(polygon + 8);
        packed1 = r_u32(polygon + 12);
        position0 = 0x1F800000 + (packed0 >> 16);
        position1 = 0x1F800000 + (uint16)packed1;
        position2 = 0x1F800000 + (packed1 >> 16);
        sf_gte_write_data(12, r_u32(position0));
        depth0 = r_u32(position0 + 4);
        sf_gte_write_data(13, r_u32(position1));
        depth1 = r_u32(position1 + 4);
        sf_gte_write_data(14, r_u32(position2));
        depth2 = r_u32(position2 + 4);
        uint32 depth_sum = sf_triangle_add_24(depth0, depth1, 0x800D26C8);
        sf_gte_execute(0x1400006);
        depth = sf_triangle_add_24(depth_sum, depth2, 0x800D26D0) >> 2;
        if (depth)
        {
            slot = sf_triangle_add_24((depth - bias) & 0xFFFFFFFC, ordering, 0x800D26F0);
            facing = (sint32)sf_gte_read_data(24);
            uv0 = r_u32(polygon);
            uv1 = r_u32(polygon + 4);
            if (facing > 0)
            {
                uint32 visible = 1;
                if (facing < 65)
                {
                    uint32 screen = sf_gte_read_data(12);
                    x = (sint16)screen;
                    y = (sint32)screen >> 16;
                    if (x <= 0)
                        x = -x;
                    if (y <= 0)
                        y = -y;
                    visible = x < 195 && y < 123;
                }
                if (visible)
                {
                    link = r_u32(slot) & 0xFFFFFF;
                    if (mode & 0x10)
                    {
                        if ((sint32)packet < r_s32(0x1F8003F0))
                        {
                            w_u32(packet, link | 0x04000000);
                            w_u32(packet + 4, 0x2000FF48);
                            w_u32(packet + 8, sf_gte_read_data(12));
                            w_u32(packet + 12, sf_gte_read_data(13));
                            w_u32(packet + 16, sf_gte_read_data(14));
                            w_u32(packet + 20, depth);
                            w_u32(slot, packet);
                            w_u8(slot + 3, 0);
                            packet += 24;
                        }
                    }
                    else
                    {
                        w_u32(packet, link | 0x07000000);
                        w_u32(packet + 4, sf_gte_read_data(22));
                        w_u32(packet + 8, sf_gte_read_data(12));
                        w_u32(packet + 12, uv0);
                        w_u32(packet + 16, sf_gte_read_data(13));
                        w_u32(packet + 20, uv1);
                        w_u32(packet + 24, sf_gte_read_data(14));
                        w_u16(packet + 28, packed0);
                        w_u32(slot, packet);
                        w_u8(slot + 3, 0);
                        packet += 32;
                    }
                }
            }
        }
        polygon += 16;
    } while (triangles-- != 0);
    w_u32(0x8012C8A0, packet);
    for (index = 16; index <= 20; ++index)
        xport_gte_write_control(index, 0);
}

static void sf_stream_request_complete(uint32 callback, uint32 request)
{
    switch (callback)
    {
        case 0x80080748:
            sub_80080748(request);
            return;
        case 0x80080758:
            sub_80080758(request);
            return;
        case 0x8007FEC8:
            sub_8007FEC8(request);
            return;
        case 0x8008250C:
            sub_8008250C(request);
            return;
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported file request callback %08X\n", callback));
            abort();
    }
}

uint32 sub_8008294C(uint8 skip_submit)
{
    FUNCTION_MARKER(0x8008294C, "SCUS_942.40");
    uint32 result = r_u16(0x8012D97A);
    uint32 mode = r_u32(0x80115C78);
    uint32 node, request, head, callback, source, previous, word, deadline, now;
    sint32 status;
    sint16 half;
    sint8 byte;
    uint8 carry = 1;
    result &= 1;
    if (result)
        return result;
    if (mode != r_u32(0x801160AC))
    {
        sf_file_queue_stop_native();
        if (!mode)
            sub_800828A4(0x80116B3C);
        w_u32(0x8011609C, 0);
        w_u8(0x801160A0, 0);
        w_u32(0x801160AC, r_u32(0x80115C78));
    }
    node = r_u32(0x8011609C);
    if (node)
    {
        result = r_u32(node);
        if (!result)
            goto clear_current;
    }
    if (r_u8(0x801160A0) || r_u32(0x80115E80) == 2)
    {
        mode = r_u32(0x80115C78);
        result = r_u32(mode ? 0x80116B3C : 0x80116A08);
        if (!result)
            return result;
        result = r_u8(0x80116944);
        if (result)
            return result;
        word = (uint32)(r_s32(0x801160A8) >> 3) + 1;
        sprintfPSX(0x8010D024, 0x801160B0, word);
        result = r_u32(0x801160A8) + 1;
        w_u32(0x801160A8, result);
        if (result == 61)
        {
            result = sub_8006C7CC();
            w_u32(0x801160A8, 0);
        }
        return result;
    }
    w_u32(0x801160A8, 0);
    while (1)
    {
        if (r_u32(0x8011609C))
        {
            status = sf_file_queue_read_status_native(0x80116AB8);
            request = r_u32(r_u32(0x8011609C));
            result = (uint32)status;
            if (!request)
                goto clear_current;
            if (status)
            {
                if (status < 0)
                    goto clear_current;
                result = carry;
                if (!r_u8(request + 12))
                    return result;
                continue;
            }
            w_u8(0x8010D024, 0);
            sf_file_queue_stop_native();
            source = r_u32(request + 4);
            previous = r_u32(0x801160A4);
            if (source != previous)
            {
                w_u8(request + 12, 0);
                mode = r_u32(0x80115C78);
                w_u32(request + 28, 0xFFFFFFFF);
                head = mode ? 0x80116B3C : 0x80116A08;
                node = r_u32(0x8011609C);
                result = sf_list_release_result_native(head, node, 0xFFFFFFFF);
                goto clear_current;
            }
            callback = r_u32(request + 16);
            if (callback)
                sf_stream_request_complete(callback, request);
            mode = r_u32(0x80115C78);
            head = mode ? 0x80116B3C : 0x80116A08;
            node = r_u32(0x8011609C);
            sf_list_release_result_native(head, node, mode);
            w_u32(0x8011609C, 0);
            w_u32(request + 28, 0xFFFFFFFF);
            w_u8(request + 12, 0);
            node = r_u32(0x8011609C);
            if (node)
            {
                result = r_u8(r_u32(node) + 12);
                if (!result)
                    return result;
            }
        }
        mode = r_u32(0x80115C78);
        head = r_u32(mode ? 0x80116B3C : 0x80116A08);
        result = skip_submit;
        if (!head || result)
            return result;
        status = sf_file_queue_ready_status_native(0x80116AB8);
        w_u8(0x8010D024, 0);
        if (!status)
        {
            deadline = r_u32(0x80116098);
            if (!deadline)
            {
                now = VSync(-1);
                w_u32(0x80116098, now + 120);
                word = r_u32(0x801160B8);
                half = r_s16(0x801160BC);
                byte = r_s8(0x801160BE);
                w_u32(0x8010D024, word);
                w_u16(0x8010D028, half);
                w_u8(0x8010D02A, byte);
                return word;
            }
            now = VSync(-1);
            deadline = r_u32(0x80116098);
            result = now < deadline;
            if (result)
                return result;
            status = 5;
        }
        if (status == 5)
        {
            word = r_u32(0x801160C0);
            half = r_s16(0x801160C4);
            w_u32(0x8010D024, word);
            w_u16(0x8010D028, half);
            sf_file_queue_stop_native();
        }
        node = r_u32(0x8011609C);
        w_u32(0x80116098, 0);
        if (!node)
        {
            mode = r_u32(0x80115C78);
            node = r_u32(mode ? 0x80116B3C : 0x80116A08);
            w_u32(0x8011609C, node);
            if (!node)
                sub_800DDC34(1, 0, 0x8001236C, 489);
        }
        node = r_u32(0x8011609C);
        if (!node)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Required file queue head is missing after diagnostic\n"));
            abort();
        }
        request = r_u32(node);
        sf_file_queue_submit_native(request);
        w_u32(0x801160A4, r_u32(request + 4));
        result = carry;
        if (!r_u8(request + 12))
        {
            carry = 0;
            result = carry;
        }
        if (!result)
            return result;
    }
clear_current:
    w_u32(0x8011609C, 0);
    return result;
}

// FUNCTION_MARKER 0x8008AD30u 0x8008ad30
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_8008AD30(uint32 actor, uint32 mode)
{
    uint32 body, value, y, z, values[4], index, count, edge, left, right, speed_x;
    uint32 normalized, flag_address;
    FUNCTION_MARKER(0x8008AD30, "SCUS_942.40");
    if (!r_u8(0x8010D254))
    {
        w_u8(0x8010D254, 1);
        body = r_u32(actor + 12);
        values[0] = r_u32(body);
        values[1] = r_u32(body + 4);
        values[2] = r_u32(body + 8);
        for (index = 0; index < 3; ++index)
            w_u32(0x8010D258 + 4 * index, values[index]);
        value = r_u32(body + 12);
        w_u32(0x8010D264, value);
        value = r_u32(r_u32(r_u32(r_u32(actor + 8) + 24) + 32) + 20);
        w_u32(0x8010D298, value);
        y = r_u32(r_u32(r_u32(r_u32(actor + 8) + 24) + 32) + 24);
        w_u32(0x8010D29C, y);
        z = r_u32(r_u32(r_u32(r_u32(actor + 8) + 24) + 32) + 28);
        w_u32(0x8010D29C, 0 - y);
        w_u32(0x8010D2A0, z);
        value = r_u32(r_u32(r_u32(r_u32(actor + 8) + 24) + 8) + 20);
        w_u32(0x8010D2A8, value);
        y = r_u32(r_u32(r_u32(r_u32(actor + 8) + 24) + 8) + 24);
        w_u32(0x8010D2AC, y);
        z = r_u32(r_u32(r_u32(r_u32(actor + 8) + 24) + 8) + 28);
        w_u32(0x8010D2B0, z);
        w_u32(0x8010D2AC, 0 - y);
        for (index = 0; index < 4; index += 2)
        {
            values[0] = r_u32(0x8010D258 + 4 * index);
            values[1] = r_u32(0x8010D25C + 4 * index);
            w_u32(0x8010D288 + 4 * index, values[0]);
            w_u32(0x8010D28C + 4 * index, values[1]);
        }
        value = sub_80088ACC(actor, 0);
        w_u32(0x8010D28C, value);
        value = r_s16(r_u32(r_u32(actor + 8) + 12) + 4);
        w_u32(0x8010D268, value);
        y = r_s16(r_u32(r_u32(actor + 8) + 12) + 10);
        w_u32(0x8010D26C, y);
        z = r_s16(r_u32(r_u32(actor + 8) + 12) + 16);
        w_u32(0x8010D26C, 0 - y);
        w_u32(0x8010D270, z);
        body = r_u32(actor + 12);
        left = r_u32(body + 96);
        right = r_u32(body + 112);
        speed_x = left + right;
        w_u32(0x8010D278, speed_x);
        for (index = 1; index < 3; ++index)
        {
            body = r_u32(actor + 12);
            left = r_u32(body + 96 + index * 4);
            right = r_u32(body + 112 + index * 4);
            w_u32(0x8010D278 + index * 4, left + right);
        }
        value = speed_x;
        for (index = 0; index < 3; ++index)
        {
            if ((sint32)value < 0)
                normalized = 0 - (uint32)((sint32)(0 - value) >> 12);
            else
                normalized = (sint32)value >> 12;
            if (index < 2)
                value = r_u32(0x8010D27C + 4 * index);
            w_u32(0x8010D278 + 4 * index, normalized);
        }
        sub_80088FB4(0x8010D038);
        count = r_u32(0x8010DDB8);
        for (index = 0; index < 5; ++index)
            w_u8(0x8010D058 + 108 * index, 0);
        for (index = 0; index < 5; ++index)
            w_u32(0x8010D05C + 108 * index, 0);
        index = 0;
        edge = 0x8010D2B8;
        if ((sint32)count > 0)
        {
            do
            {
                sub_80089440(actor, 0x8010D038, edge);
                count = r_u32(0x8010DDB8);
                ++index;
                edge += 88;
            } while ((sint32)index < (sint32)count);
        }
    }
    if (mode - 3 >= 5)
        return;
    flag_address = 0x8010D058 + (mode - 3) * 108;
    if (r_u8(flag_address))
        return;
    w_u8(flag_address, 1);
    switch (mode)
    {
        case 3:
            sub_8008A31C(actor, 0x8010D038);
            break;
        case 4:
            sub_8008A3B4();
            break;
        case 5:
            sub_8008A3BC(actor, 0x8010D038);
            break;
        case 6:
            sub_8008A3DC(actor, 0x8010D038);
            break;
        case 7:
            sub_8008A3FC(actor, 0x8010D038);
            break;
    }
}

// FUNCTION_MARKER 0x80061410u 0x80061410
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80061410(sint32 a1)
{
    uint32 actor = (uint32)a1, health, state, model, matrix, x, y, z;
    uint32 flags, row, type_index, value, voice, control;
    sint32 identity, current, maximum, radius, target, reason;
    FUNCTION_MARKER(0x80061410u, "SCUS_942.40");
    health = r_u32(actor + 24u);
    identity = r_s16(actor + 2u);
    state = r_u32(actor + 28u);
    current = r_s16(health + 8u);
    maximum = r_s16(health + 6u);
    if (maximum < 100)
        maximum = 100;
    radius = 64000 * current / maximum + 640;
    sub_80057EF0(4, identity, 0, radius);
    health = r_u32(actor + 24u);
    if (r_s16(health + 8u) > 0)
    {
        value = r_u16(0x80130C88u);
        if (value - 13u < 2u)
        {
            target = r_s16(0x8011690Cu);
            if (target >= 0 && target < r_s32(0x80116A5Cu))
                sub_80057B14(r_s16(actor + 2u), target);
        }
        model = r_u32(actor + 8u);
        matrix = r_u32(model + 12u);
        x = r_u32(matrix + 20u);
        w_u32(0x8011E660u, x);
        model = r_u32(actor + 8u);
        matrix = r_u32(model + 12u);
        y = r_u32(matrix + 24u);
        w_u32(0x8011E664u, y);
        model = r_u32(actor + 8u);
        matrix = r_u32(model + 12u);
        z = r_u32(matrix + 28u);
        w_u32(0x8011E664u, 0u - y);
        w_u32(0x8011E668u, z);
        sub_80059F4C(actor);
        sub_80059FCC(a1, 2, 1, 0);
        if (r_u8(state + 78u) == 0u)
        {
            health = r_u32(actor + 24u);
            if (r_s16(health + 12u) != 0)
            {
                identity = r_s16(actor + 2u);
                if (identity != 666)
                {
                    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
                    type_index = r_u32(row);
                    row = r_u32(0x80116B98u) + 20u * type_index;
                    if (r_s16(row) == 92)
                        sub_8008C464(identity);
                }
                value = r_u8(state + 71u);
                if (value >= 41u && !(r_u32(state + 32u) & 2u))
                    w_u8(state + 71u, value - 20u);
            }
        }
        if (!((uint32)sub_8006C180() & 0xFFu))
        {
            if (r_u8(state + 82u) == 9u)
                sub_80056740(a1, 4);
            else if ((r_u32(state + 80u) & 0xFF00FFu) == 0x20000u)
            {
                health = r_u32(actor + 24u);
                identity = r_s16(health + 4u);
                target = r_s32(0x80116AB0u);
                if (identity != target)
                {
                    control = r_u32(0x80116B9Cu);
                    control = r_u32(control + 16u);
                    if (r_u32(control) & 2u)
                    {
                        voice = (randPSX() & 1u) ? 338u : 326u;
                        value = r_u16(actor + 2u);
                        sub_8006C620(voice + (value & 3u), a1, 0);
                        w_u8(state + 80u, 255u);
                    }
                }
            }
        }
        value = r_u8(r_u32(actor + 28u) + 82u);
        if (value < 3u || r_u8(state + 82u) - 10u < 2u)
        {
            reason = (sint32)randPSX();
            return sub_8006BC98(2, reason % 5 + 37, a1, 0u);
        }
        return sub_80056740(a1, 0);
    }
    if ((uint32)sub_8006C180() & 0xFFu)
    {
        flags = r_u32(state + 32u);
        if ((flags & 2u) && r_u8(state + 82u) == 12u)
            return sub_8006C7CC();
        return sub_8006C328(r_u8(state + 82u));
    }
    value = r_u8(state + 82u);
    if (value == 3u)
        return 3;
    health = r_u32(actor + 24u);
    reason = r_s16(health + 14u);
    if (reason == 18)
    {
        if (value == 9u)
            return 9;
        voice = (randPSX() & 3u) ? 151u : 150u;
        return sub_8006C620(voice, a1, 0);
    }
    if (reason == 89)
        return 89;
    return sub_80056740(a1, 1);
}

// FUNCTION_MARKER 0x8001FCC4u 0x8001fcc4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
/* the original identity copy publishes groups of three, three and two words */
static void sf_camera_copy_identity(uint32 destination)
{
    uint32 a, b, c;
    a = r_u32(0x8010E1EC);
    b = r_u32(0x8010E1F0);
    c = r_u32(0x8010E1F4);
    w_u32(destination, a);
    w_u32(destination + 4, b);
    w_u32(destination + 8, c);
    a = r_u32(0x8010E1F8);
    b = r_u32(0x8010E1FC);
    c = r_u32(0x8010E200);
    w_u32(destination + 12, a);
    w_u32(destination + 16, b);
    w_u32(destination + 20, c);
    a = r_u32(0x8010E204);
    b = r_u32(0x8010E208);
    w_u32(destination + 24, a);
    w_u32(destination + 28, b);
}

sint32 sub_8001FCC4(void)
{
    uint32 position[4], angles[4], product, camera, target, slot, field;
    sint32 cosine, sine, projection, index;
    static const uint32 cleared_offsets[11] = {4, 8, 12, 16, 20, 24, 28, 32, 40, 44, 48};
    FUNCTION_MARKER(0x8001FCC4, "SCUS_942.40");
    position[0] = r_u32(0x80010220);
    position[1] = r_u32(0x80010224);
    position[2] = r_u32(0x80010228);
    position[3] = r_u32(0x8001022C);
    angles[0] = r_u32(0x80010230);
    angles[1] = r_u32(0x80010234);
    angles[2] = r_u32(0x80010238);
    angles[3] = r_u32(0x8001023C);
    w_u32(0x801169E0, 0);
    cosine = rcos(413);
    sine = rsin(413);
    product = 192 * (uint32)cosine;
    if (!sine)
        xport_mips_break(7);
    if (sine == -1 && product == 0x80000000)
        xport_mips_break(6);
    projection = (sint32)product / sine;
    sf_motion_object_create_native(r_u32(0x80115D84), 0, position, angles, projection, 0x80115D88, 0, 2400, 0x80103B78, 0x80103C80, 0, 0);
    memset(psx_addr(0x80119194, 600), 0, 600);
    sf_camera_copy_identity(0x801191A4);
    w_u32(0x801191C4, 0);
    sf_camera_copy_identity(0x801191C8);
    w_u32(0x801191EC, 0xFFFFFFFF);
    w_u32(0x801191FC, 5);
    w_u32(0x80119204, 0x80102F48);
    w_u32(0x80119208, 0x801037D0);
    w_u32(0x8011920C, 0x80103ADC);
    w_u32(0x80119210, 0x80103B10);
    w_u32(0x80119214, 0x80103B44);
    w_u32(0x801191E8, 0);
    w_u32(0x801191F0, 0);
    w_u32(0x801191F4, 0);
    w_u32(0x801191F8, 0);
    w_u32(0x80119200, 0);
    w_u8(0x80119218, 1);
    w_u8(0x80119219, 0);
    w_u8(0x8011921A, 1);
    for (slot = 0; slot < 13; ++slot)
    {
        for (field = 0; field < 11; ++field)
            w_u32(r_u32(0x80119208) + 60 * slot + cleared_offsets[field], 0);
        w_u8(r_u32(0x80119208) + 60 * slot + 56, 0);
    }
    w_u32(0x8011922C, 0);
    for (index = 272; index >= 0; index -= 68)
        w_u8(0x8011923C + index, 0);
    w_u32(0x80119238, 0);
    w_u8(0x80119390, 1);
    w_u8(0x80119391, 1);
    w_u8(0x80119392, 1);
    w_u32(0x80119394, 0);
    for (index = 15; index >= 0; index -= 5)
        w_u32(0x8011939C + 4 * index, 0xFFFFFFFF);
    camera = r_u32(0x80115D84);
    w_u32(0x80119398, 0);
    w_u8(camera + 3392, 1);
    target = r_u32(0x80115D84);
    w_u32(camera + 3356, 215);
    sub_80018994(target, 1, 8, 2);
    camera = r_u32(0x80115D84);
    w_u8(camera + 3392, 1);
    target = r_u32(0x80115D84);
    w_u32(camera + 3356, 827);
    return sub_80018994(target, 1, 8, 3);
}
