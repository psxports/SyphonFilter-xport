#include "game_draft.h"
#include "batch.h"
/* TODO Resolve exact missing SDK declarations and adapters */

extern uint32 sub_800EA904(sint32 value);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800D9580u 0x800d9580
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_vector_abs_800D9580(sint32 value)
{
    return value < 0 ? (uint32)0 - (uint32)value : value;
}

static sint32 sf_vector_length_value(uint32 vector, const uint32 *native_vector)
{
    uint32 squares[4], origin[4];
    for (uint32 index = 0; index != 4; ++index)
        squares[index] = r_u32(0x8001392C + index * 4);
    for (uint32 index = 0; index != 4; ++index)
        origin[index] = r_u32(0x8001392C + index * 4);
    sint32 x = (native_vector ? (sint32)native_vector[0] : r_s32(vector));
    sint32 absolute_x = sf_vector_abs_800D9580(x);
    if (absolute_x > 1712317)
        goto approximate;
    sint32 y = (native_vector ? (sint32)native_vector[1] : r_s32(vector + 4));
    sint32 absolute_y = sf_vector_abs_800D9580(y);
    if (absolute_y > 1712317)
        goto approximate;
    sint32 z = (native_vector ? (sint32)native_vector[2] : r_s32(vector + 8));
    sint32 absolute_z = sf_vector_abs_800D9580(z);
    if (absolute_z > 1712317)
        goto approximate;
    if (absolute_x < 26755 && absolute_y < 26755 && absolute_z < 26755)
    {
        uint32 sum = (uint32)x * (uint32)x;
        sum += (uint32)y * (uint32)y;
        sum += (uint32)z * (uint32)z;
        return SquareRoot0(sum);
    }
    else
    {
        for (uint32 index = 0; index != 3; ++index)
        {
            sint32 component = native_vector ? (sint32)native_vector[index] : r_s32(vector + index * 4);
            if (component)
                squares[index] = sub_800C6D4C(component, component);
        }
        uint32 sum = squares[0] + squares[1] + squares[2];
        return SquareRoot12(sum);
    }

approximate:
{
    uint32 distance;
    if (native_vector)
        sf_spatial_distance_native(origin, native_vector, &distance);
    else
        sf_spatial_distance_native_guest(origin, vector, &distance);
    return (sint32)distance;
}
}

sint32 sub_800D9580(uint32 vector, uint32 output)
{
    sint32 length;
    FUNCTION_MARKER(0x800D9580, "SCUS_942.40");
    length = sf_vector_length_value(vector, NULL);
    w_u32(output, (uint32)length);
    return 0;
}

void sf_vector_length_native(const uint32 vector[3], sint32 *length)
{
    if (!vector || !length)
        abort();
    *length = sf_vector_length_value(0, vector);
}

void sf_vector_length_guest_native(uint32 vector, sint32 *length)
{
    if (!length)
        abort();
    *length = sf_vector_length_value(vector, NULL);
}

sint32 sub_800D6F50(uint32 descriptor, uint32 ordering_head)
{
    FUNCTION_MARKER(0x800D6F50, "SCUS_942.40");
    uint32 packet = r_u32(0x8012C8A0);
    uint32 colours = r_u32(descriptor + 4);
    uint32 vertices = r_u32(descriptor);
    uint32 counts = r_u32(descriptor + 12);
    uint32 scratch = 0x1F800000;
    sint32 groups = ((counts >> 16) + 2) / 3;
    do
    {
        for (uint32 component = 0; component != 6; ++component)
            sf_gte_write_data(component, r_u32(vertices + component * 4));
        sf_gte_execute(0x280030);
        vertices += 24;
        groups = sf_polygon_checked_add(groups, 0xFFFFFFFF, 0x800D6FD8);
        uint32 colour0 = r_u32(colours);
        uint32 colour1 = r_u32(colours + 4);
        uint32 colour2 = r_u32(colours + 8);
        w_u32(scratch, sf_gte_read_data(12));
        w_u32(scratch + 4, colour0);
        w_u32(scratch + 8, sf_gte_read_data(13));
        w_u32(scratch + 12, colour1);
        w_u32(scratch + 16, sf_gte_read_data(14));
        w_u32(scratch + 20, colour2);
        colours += 12;
        scratch += 24;
    } while (groups != 0);

    sint32 polygons = r_s16(descriptor + 12);
    uint32 indices = r_u32(descriptor + 8);
    do
    {
        uint32 packed_indices = r_u32(indices);
        for (uint32 vertex = 0; vertex != 4; ++vertex)
        {
            uint32 cached = 0x1F800000 + (((packed_indices >> (vertex * 8)) & 255) << 3);
            uint32 colour = r_u32(cached + 4);
            uint32 screen = r_u32(cached);
            w_u32(packet + 4 + vertex * 8, colour);
            w_u32(packet + 8 + vertex * 8, screen);
        }
        uint32 previous = r_u32(ordering_head);
        w_u32(packet, previous);
        w_u8(packet + 3, 8);
        w_u32(ordering_head, packet);
        w_u8(ordering_head + 3, 0);
        packet += 36;
        --polygons;
        indices += 4;
    } while (polygons > 0);
    w_u32(0x8012C8A0, packet);
    return 0;
}

// FUNCTION_MARKER 0x80094668u 0x80094668
sint32 sub_80094668(uint32 actor, uint32 packets, sint32 count)
{
    FUNCTION_MARKER(0x80094668, "SCUS_942.40");
    uint32 body, route, mode, camera, index;
    uint32 center[3], vertices[8][3], projected_center[3], projected[8][3];
    uint32 position[4];
    uint8 colour[3];
    if (!actor)
        return 0;
    body = r_u32(actor + 12);
    if (!body || !r_u32(body + 408))
        return 0;
    if (!(uint8)sf_shadow_bounds_native(actor, center, vertices, count))
        return 0;
    if (!(uint8)sf_shadow_colour_native(actor, colour))
        return 0;
    body = r_u32(actor + 12);
    position[0] = r_u32(body);
    position[1] = r_u32(body + 4);
    position[2] = r_u32(body + 8);
    position[3] = r_u32(body + 12);
    position[1] = r_u32(r_u32(actor + 12) + 300);
    body = r_u32(actor + 12);
    mode = r_u32(0x80115E80);
    route = r_u32(body + 408);
    w_u32(route + 332, position[0]);
    w_u32(route + 336, position[1]);
    w_u32(route + 340, position[2]);
    camera = 0;
    if (mode == 2)
        camera = r_u32(0x8013C730);
    if (!camera)
        camera = r_u32(r_u32(0x80115D84));
    sub_800C8C8C(camera, route + 312);
    sf_project_world_native(center, projected_center);
    if ((sint32)projected_center[2] <= 0)
        return 0;
    for (index = 0; (sint32)index < count; ++index)
        sf_project_world_native(vertices[index], projected[index]);
    sf_shadow_draw_native(packets, projected_center, projected, count, colour);
    return 1;
}

// FUNCTION_MARKER 0x80039B44u 0x80039b44
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80039B44(uint32 packets, sint32 count, sint32 center, sint16 y)
{
    uint32 x = (uint32)center;
    uint32 first_width, second_width, second_half, third_width, third_half, fourth_half;
    uint32 left, right, result;
    FUNCTION_MARKER(0x80039B44u, "SCUS_942.40");
    switch (count)
    {
        case 2:
            first_width = r_u16(packets + 8u);
            second_width = r_u16(packets + 52u);
            w_u16(packets + 6u, (uint16)y);
            w_u16(packets + 50u, (uint16)y);
            left = x - (first_width >> 1);
            result = x + (second_width >> 1);
            w_u16(packets + 4u, left);
            w_u16(packets + 48u, result);
            break;
        case 3:
            second_width = r_u16(packets + 52u);
            first_width = r_u16(packets + 8u);
            third_width = r_u16(packets + 96u);
            w_u16(packets + 6u, (uint16)y);
            w_u16(packets + 48u, x);
            w_u16(packets + 50u, (uint16)y);
            w_u16(packets + 94u, (uint16)y);
            result = second_width >> 1;
            left = x - (first_width >> 1) - result;
            right = x + (third_width >> 1) + result;
            w_u16(packets + 4u, left);
            w_u16(packets + 92u, right);
            break;
        case 1:
            w_u16(packets + 4u, x);
            w_u16(packets + 6u, (uint16)y);
            result = 4u;
            break;
        case 4:
            first_width = r_u16(packets + 8u);
            second_width = r_u16(packets + 52u);
            second_half = r_u16(packets + 52u) >> 1;
            w_u16(packets + 6u, (uint16)y);
            w_u16(packets + 50u, (uint16)y);
            w_u16(packets + 94u, (uint16)y);
            w_u16(packets + 138u, (uint16)y);
            w_u16(packets + 4u, x - (first_width >> 1) - second_width);
            third_width = r_u16(packets + 96u);
            w_u16(packets + 48u, x - second_half);
            fourth_half = r_u16(packets + 140u) >> 1;
            w_u16(packets + 92u, x + (third_width >> 1));
            third_width = r_u16(packets + 96u);
            result = third_width + x + fourth_half;
            w_u16(packets + 136u, result);
            break;
        case 5:
            first_width = r_u16(packets + 8u);
            second_width = r_u16(packets + 52u);
            third_half = r_u16(packets + 96u) >> 1;
            left = x - (first_width >> 1) - second_width - third_half;
            second_half = r_u16(packets + 52u) >> 1;
            third_half = r_u16(packets + 96u) >> 1;
            w_u16(packets + 6u, (uint16)y);
            w_u16(packets + 50u, (uint16)y);
            w_u16(packets + 92u, x);
            w_u16(packets + 94u, (uint16)y);
            w_u16(packets + 138u, (uint16)y);
            w_u16(packets + 182u, (uint16)y);
            w_u16(packets + 4u, left);
            fourth_half = r_u16(packets + 140u) >> 1;
            right = x + fourth_half;
            w_u16(packets + 48u, x - second_half - third_half);
            third_half = r_u16(packets + 96u) >> 1;
            third_width = r_u16(packets + 96u);
            right += third_half;
            left = x + (third_width >> 1);
            w_u16(packets + 136u, right);
            second_width = r_u16(packets + 140u);
            result = r_u16(packets + 184u) >> 1;
            w_u16(packets + 180u, second_width + left + result);
            break;
        default:
            result = 5u;
            break;
    }
    return (sint32)result;
}

// FUNCTION_MARKER 0x80049E1Cu 0x80049e1c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80049E1C(void)
{
    FUNCTION_MARKER(0x80049E1Cu, "SCUS_942.40");
    uint32 entity = r_u32(0x80115FD4u);
    while (entity)
    {
        uint32 body = r_u32(entity + 12u);
        uint32 enabled = r_u8(body + 352u);
        uint32 next = r_u32(body + 420u);
        if (enabled)
        {
            uint32 quiet = 0u;
            uint32 inactive = 0u;
            if ((r_u8(body + 264u) && (r_u32(body + 404u) & 0x100000u)) || !r_u8(body + 257u))
            {
                quiet = r_u32(body + 32u) + 0x2000u < 0x4001u && r_u32(body + 36u) + 0x2000u < 0x4001u && r_u32(body + 40u) + 0x2000u < 0x4001u && r_u32(body + 160u) + 0x2000u < 0x4001u && r_u32(body + 164u) + 0x2000u < 0x4001u && r_u32(body + 168u) + 0x2000u < 0x4001u;
            }
            if (quiet)
            {
                uint32 model = r_u32(entity + 8u);
                if (r_u32(r_u32(model + 16u) + 40u) & 0x400000u)
                {
                    if ((r_u8(model + 8u) & 0x10u) || !r_u32(entity + 12u))
                        inactive = 1u;
                }
                if (!inactive && r_u8(body + 256u))
                    inactive = 1u;
            }
            if (!quiet || inactive)
                w_u8(body + 353u, 0u);
            else
            {
                uint32 count = r_u8(body + 353u);
                w_u8(body + 353u, (uint8)(count + 1u));
            }
            {
                uint32 count = r_u8(body + 353u);
                uint32 limit = r_u8(body + 352u);
                if (count >= limit)
                    sub_80048A70(entity);
            }
        }
        entity = next;
    }
}

static sint32 sf_text_icon_values(uint32 text, const char *native_text, uint32 packet)
{
    uint32 icon = 0u;
    uint32 suffix;
    switch ((native_text ? (uint8)native_text[0] : r_u8(text)))
    {
        case 'c':
        case 'o':
            icon = 0x800124C7u;
            break;
        case 'l':
            suffix = (native_text ? (uint8)native_text[1] : r_u8(text + 1u));
            if (suffix == '1')
                icon = 0x800124BEu;
            else if (suffix == '2')
                icon = 0x800124B8u;
            break;
        case 'r':
            suffix = (native_text ? (uint8)native_text[1] : r_u8(text + 1u));
            if (suffix == '1')
                icon = 0x800124C1u;
            else if (suffix == '2')
                icon = 0x800124BBu;
            break;
        case 's':
            suffix = (native_text ? (uint8)native_text[1] : r_u8(text + 1u));
            if (suffix == 'q')
                icon = 0x800124CDu;
            else if (suffix == 't')
                icon = 0x800124D9u;
            else if (suffix == 'e')
                icon = 0x800124D0u;
            break;
        case 't':
            icon = 0x800124C4u;
            break;
        case 'x':
            icon = 0x800124CAu;
            break;
        default:
            break;
    }
    if (icon == 0u)
        return 0;
    uint32 width = r_u8(icon + 2u);
    uint32 u = r_u8(icon);
    uint32 v = r_u8(icon + 1u);
    w_u16(packet + 10u, 8u);
    w_u16(packet + 8u, width);
    w_u8(packet + 14u, u);
    w_u8(packet + 15u, v);
    return width + 2u;
}

sint32 sub_8008798C(uint32 text, uint32 packet)
{
    FUNCTION_MARKER(0x8008798Cu, "SCUS_942.40");
    return sf_text_icon_values(text, NULL, packet);
}

sint32 sf_text_icon_native(const char *text, uint32 packet)
{
    return sf_text_icon_values(0, text, packet);
}

// FUNCTION_MARKER 0x80067294u 0x80067294
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80067294(void)
{
    uint32 current, previous, node, value, position[4], direction[3], table, actor, model, mode, enabled;
    sint32 identity, source, effect, damage;
    FUNCTION_MARKER(0x80067294u, "SCUS_942.40");
    current = r_u8(0x801167E0u);
    previous = 16u;
    while (current != 16u)
    {
        node = 0x8011E680u + 32u * current;
        value = r_u8(node + 28u) - 1u;
        w_u8(node + 28u, value);
        if (value & 0xFFu)
            previous = current;
        else
        {
            position[0] = r_u32(node);
            position[1] = r_s16(node + 8u);
            position[2] = r_u32(node + 4u);
            direction[0] = r_s16(node + 10u);
            direction[1] = r_s16(node + 12u);
            direction[2] = r_s16(node + 14u);
            position[3] = 0u;
            identity = r_s16(node + 16u);
            if (identity < 0)
            {
                source = r_s16(node + 20u);
                effect = r_s32(node + 24u);
                sf_actor_impact_vectors_native(source, 0u, effect, position, direction);
            }
            else
            {
                table = r_u32(0x80115CCCu);
                actor = r_u32(table + 76u * (uint32)identity + 52u);
                model = r_u32(actor + 8u);
                if (r_u32(model) || (uint32)identity == r_u32(0x80116AB0u))
                {
                    if (r_u8(actor + 34u) != 2u || (r_u32(r_u32(actor + 28u) + 32u) & 0x200u))
                    {
                        mode = r_u32(node + 24u);
                        source = r_s16(node + 20u);
                        effect = r_s16(node + 22u);
                        damage = r_s16(node + 18u);
                        enabled = r_u8(node + 30u);
                        sf_actor_damage_vectors_native(identity, source, effect, damage, mode, enabled, position, direction);
                    }
                }
            }
            sub_8006725C(node, previous);
        }
        current = r_u8(node + 29u);
    }
}

static sint32 sf_sprite_texture_values(uint32 image, const SF_TEXTURE_RESOURCE *texture, uint32 output, sint32 x, sint32 y, uint32 width, uint16 height)
{
    if (!image && !texture)
        return 19;
    uint32 format = (texture ? texture->mode : r_u32(image + 12)) & 3;
    sint32 image_x = (texture ? texture->pixels.x : r_s16(image + 16));
    sint32 image_y = (texture ? texture->pixels.y : r_s16(image + 18));
    uint32 page = GetTPage(format, 0, image_x, image_y) & 31;
    uint32 shift = (2 - format) & 31;
    w_u32(output, format << 24);
    uint32 origin_x = r_u16(0x8012C7B0);
    w_u16(output + 4, (uint16)((uint32)x - origin_x));
    uint32 origin_y = r_u16(0x8012C7B2);
    w_u16(output + 6, (uint16)((uint32)y - origin_y));
    if ((uint16)width)
        w_u16(output + 8, (uint16)width);
    else
        w_u16(output + 8, (uint16)((uint32)(texture ? (uint16)texture->pixels.w : r_u16(image + 20)) << shift));
    if (height)
        w_u16(output + 10, height);
    else
        w_u16(output + 10, (texture ? (uint16)texture->pixels.h : r_u16(image + 22)));
    uint32 actual_width = r_u16(output + 8);
    uint32 actual_height = r_u16(output + 10);
    w_u16(output + 12, (uint16)page);
    w_u16(output + 24, (uint16)(actual_width >> 1));
    w_u16(output + 26, (uint16)(actual_height >> 1));
    uint32 column = page < 16 ? page : page - 16;
    uint32 texture_x = (uint32)(texture ? texture->pixels.x : r_s16(image + 16)) - (column << 6);
    w_u8(output + 14, (uint8)(texture_x << shift));
    uint32 texture_y = (texture ? (uint16)texture->pixels.y : r_u16(image + 18));
    w_u8(output + 15, (uint8)texture_y);
    uint32 palette_x = (texture ? (uint16)texture->palette.x : r_u16(image + 28));
    w_u16(output + 16, (uint16)palette_x);
    uint32 palette_y = (texture ? (uint16)texture->palette.y : r_u16(image + 30));
    w_u8(output + 20, 128);
    w_u8(output + 21, 128);
    w_u8(output + 22, 128);
    w_u32(output + 32, 0);
    w_u16(output + 28, 4096);
    w_u16(output + 30, 4096);
    w_u32(output + 36, 0);
    w_u16(output + 18, (uint16)palette_y);
    return 0;
}

sint32 sub_800DE120(uint32 image, uint32 output, sint32 x, sint32 y, uint32 width, uint16 height)
{
    FUNCTION_MARKER(0x800DE120, "SCUS_942.40");
    return sf_sprite_texture_values(image, NULL, output, x, y, width, height);
}

sint32 sf_sprite_texture_native(const SF_TEXTURE_RESOURCE *texture, uint32 sprite, sint32 x, sint32 y, uint32 width, uint16 height)
{
    return sf_sprite_texture_values(0, texture, sprite, x, y, width, height);
}

// FUNCTION_MARKER 0x800CB7B0u 0x800cb7b0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800CB7B0(uint32 object, sint32 identity, uint32 flags, uint32 channel, sint16 duration)
{
    FUNCTION_MARKER(0x800CB7B0, "SCUS_942.40");
    uint32 metadata = r_u32(object + 16);
    uint32 animation;
    if (r_u32(metadata + 40) & 0x02000000)
        animation = r_u32(metadata + 44);
    else
        animation = r_u32(r_u32(metadata + 44) + 4 * (uint32)identity);
    uint8 command = r_u8(animation);
    uint32 node = r_u32(object + 32);
    if (command == 0xEA)
    {
        uint32 high = r_u8(animation + 2);
        uint32 low = r_u8(animation + 1);
        animation += (high << 8) + low;
    }
    while (node)
    {
        uint32 payload = r_u32(node);
        uint32 existing_animation = r_u32(payload + 12);
        uint32 next = r_u32(node + 8);
        if (existing_animation == animation)
            return 0;
        uint32 existing_channel = r_u32(payload + 40);
        if (existing_channel == channel || !channel || !existing_channel)
            sub_800CB994(object, r_s16(payload + 4));
        node = next;
    }
    uint32 payload = sub_800CB61C();
    if (!payload)
        return 0;
    w_u32(payload, sub_800DE5E0(object + 32, payload));
    w_u32(payload + 8, 0x40000000);
    if (flags)
        w_u32(payload + 8, 0x50000000);
    w_u32(payload + 12, animation);
    w_u32(payload + 16, animation);
    w_u32(payload + 20, 0xFFFFFFFF);
    w_u32(payload + 24, 0xFFFFFFFF);
    w_u16(payload + 4, identity);
    w_u16(payload + 6, duration);
    w_u32(payload + 48, 0);
    w_u32(payload + 32, 0);
    w_u32(payload + 28, 0);
    w_u32(payload + 36, 0);
    w_u32(payload + 40, channel);
    w_u32(payload + 44, flags);
    sub_800CD230(object, identity, 1);
    return payload;
}

// FUNCTION_MARKER 0x80014B3Cu 0x80014b3c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80014B3C(void)
{
    FUNCTION_MARKER(0x80014B3C, "SCUS_942.40");
    uint32 demo = r_u8(0x80116AF0);
    uint16 handle;
    uint8 red, green, blue;
    if (demo == 0)
        return 0;
    if (r_u8(0x80115C89) == 255)
    {
        sint32 item = sub_80084998(-20, -90, 50, 45);
        w_u8(0x80115C89, item);
        sub_800848D4(0x80118250, 5);
        handle = sub_8008582C(r_u8(0x80115C89), 0x80115C8C, 0xFFFFFFFF, 0x80118250);
        w_u16(0x80116628, handle);
        red = 255;
        green = 96;
        blue = 160;
    }
    else
    {
        uint32 phase = r_u32(0x801169A4) & 7;
        if (phase != 0)
            return phase;
        if (r_u8(0x8011662C) != 0)
        {
            uint32 result;
            handle = r_u16(0x80116628);
            w_u8(0x8011662C, 0);
            result = sub_80086EA0(handle, 0x80115C70);
            w_u16(0x80116628, result);
            return result;
        }
        handle = sub_80086EA0(r_u16(0x80116628), 0x80115C8C);
        w_u16(0x80116628, handle);
        red = randPSX() % 255;
        green = randPSX() % 255;
        blue = randPSX() % 255;
        handle = r_u16(0x80116628);
    }
    sub_80086E44(handle, red, green, blue);
    w_u8(0x8011662C, 1);
    return 1;
}

static sint32 sf_file_read_core_native(uint32 descriptor, uint32 destination, void *native_buffer, uint32 requested, uint32 transferred, uint32 *native_transferred)
{
    uint32 remaining, sectors, reported, sector;
    sint32 result;
    if (!descriptor || (!destination && !native_buffer))
    {
        result = 1;
        goto no_bytes;
    }
    if ((r_s32(descriptor + 8) >= 0 && requested < 2048) || (!transferred && !native_transferred))
    {
        result = 1;
        goto no_bytes;
    }
    if (!r_u32(descriptor + 16))
    {
        result = 0;
        goto no_bytes;
    }
    if (r_u8(0x80116604) == 1)
    {
        result = sub_800DF6EC(0);
        if (result)
            goto no_bytes;
    }
    remaining = r_u32(descriptor + 16);
    sectors = requested >> 11;
    reported = sectors << 11;
    if (remaining < reported)
    {
        sectors = (remaining + 2047) >> 11;
        reported = remaining;
    }
    if (native_transferred)
        *native_transferred = reported;
    else
        w_u32(transferred, reported);
    if (sf_file_read_sectors_native(descriptor, destination, native_buffer, requested, sectors) != 0)
    {
        if (native_transferred)
            *native_transferred = 0;
        else
            w_u32(transferred, 0);
        sub_800DF43C(36);
        return 36;
    }
    sector = (uint32)sub_800EDB24(descriptor + 12);
    sub_800EDA20((sint32)(sector + sectors), descriptor + 12);
    remaining = r_u32(descriptor + 16);
    reported = native_transferred ? *native_transferred : r_u32(transferred);
    w_u32(descriptor + 16, remaining - reported);
    return 0;
no_bytes:
    if (native_transferred)
        *native_transferred = 0;
    else
        w_u32(transferred, 0);
    return result;
}

sint32 sub_800DF198(uint32 descriptor, uint32 destination, uint32 requested, uint32 transferred)
{
    FUNCTION_MARKER(0x800DF198, "SCUS_942.40");
    return sf_file_read_core_native(descriptor, destination, NULL, requested, transferred, NULL);
}

sint32 sf_file_read_guest_native(uint32 descriptor, uint32 destination, uint32 requested, uint32 *transferred)
{
    return sf_file_read_core_native(descriptor, destination, NULL, requested, 0, transferred);
}

sint32 sf_file_read_buffer_native(uint32 descriptor, void *buffer, uint32 requested, uint32 *transferred)
{
    return sf_file_read_core_native(descriptor, 0, buffer, requested, 0, transferred);
}

// FUNCTION_MARKER 0x8006C440u 0x8006c440
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8006C440(void)
{
    sint32 state;
    sint32 actor_index;
    FUNCTION_MARKER(0x8006C440u, "SCUS_942.40");
    state = r_s32(0x80128DA0u);
    if (state == -1)
    {
        if (sub_800C60B4() == 0)
        {
            sint32 event = r_s16(0x80128DA4u);
            if (event != -1)
            {
                actor_index = r_s16(0x80128DA6u);
                if (actor_index != -1)
                    sub_80015364((uint8)event, 4u, 0xFFFF, actor_index, 0, 0, 0, 0);
            }
            sub_800C5ED4();
            sub_80082EC0();
            w_u16(0x80128DA4u, 0xFFFFu);
            w_u16(0x80128DA6u, 0xFFFFu);
            w_u16(0x80128DA8u, 0xFFFFu);
            return -1;
        }
        actor_index = r_s16(0x80128DA6u);
        if (actor_index != -1 && r_s16(0x80128DA8u) != -1)
        {
            sint16 volume;
            sint16 angle;
            uint32 actors = r_u32(0x80115CCCu);
            uint32 actor = r_u32(actors + 76u * (uint32)actor_index + 52u);
            sint32 bank;
            sint32 track;
            sf_sound_spatial_native(4, 0xFFFFFFFFu, actor, 0u, &volume, &angle);
            bank = r_s32(0x801167F8u);
            track = r_s16(0x80128DA8u);
            sub_800C1234(bank, track, volume, angle);
        }
        w_u32(0x80128DA0u, 0xFFFFFFFFu);
        return sub_800C8A9C(0x8006C440u, 1, 0xE0C00000u);
    }
    if (state == -2)
    {
        uint32 actor = 0u;
        actor_index = r_s16(0x80128DA6u);
        if (actor_index != -1)
        {
            uint32 actors = r_u32(0x80115CCCu);
            actor = r_u32(actors + 76u * (uint32)actor_index + 52u);
        }
        return sub_8006C620((uint32)r_s16(0x80128DA8u), (sint32)actor, 1);
    }
    return -2;
}

static sint32 sf_polygon_height_values(uint32 point, uint32 polygon, uint32 valid, uint32 height, const uint32 *native_point, const sint32 (*native_vertices)[3], uint8 *native_valid, sint32 *native_height)
{
    uint32 base_x = (native_vertices ? (uint32)native_vertices[1][0] : r_u32(polygon + 20));
    uint32 base_y = (native_vertices ? (uint32)native_vertices[1][1] : r_u32(polygon + 24));
    uint32 base_z = (native_vertices ? (uint32)native_vertices[1][2] : r_u32(polygon + 28));
    uint32 dx1;
    uint32 dy1;
    uint32 dz1;
    uint32 dx2;
    uint32 dy2;
    uint32 dz2;
    uint32 value;
    uint32 origin;
    uint32 first;
    uint32 second;
    uint32 determinant;
    uint32 numerator;
    if (!native_vertices)
        r_u32(polygon + 32);
    value = (native_vertices ? (uint32)native_vertices[2][0] : r_u32(polygon + 36));
    origin = (native_vertices ? (uint32)native_vertices[1][0] : r_u32(polygon + 20));
    dx1 = value - origin;
    value = (native_vertices ? (uint32)native_vertices[2][1] : r_u32(polygon + 40));
    origin = (native_vertices ? (uint32)native_vertices[1][1] : r_u32(polygon + 24));
    dy1 = value - origin;
    value = (native_vertices ? (uint32)native_vertices[2][2] : r_u32(polygon + 44));
    origin = (native_vertices ? (uint32)native_vertices[1][2] : r_u32(polygon + 28));
    dz1 = value - origin;
    value = (native_vertices ? (uint32)native_vertices[0][0] : r_u32(polygon + 4));
    origin = (native_vertices ? (uint32)native_vertices[1][0] : r_u32(polygon + 20));
    dx2 = value - origin;
    value = (native_vertices ? (uint32)native_vertices[0][1] : r_u32(polygon + 8));
    origin = (native_vertices ? (uint32)native_vertices[1][1] : r_u32(polygon + 24));
    dy2 = value - origin;
    value = (native_vertices ? (uint32)native_vertices[0][2] : r_u32(polygon + 12));
    origin = (native_vertices ? (uint32)native_vertices[1][2] : r_u32(polygon + 28));
    dz2 = value - origin;
    value = (native_point ? native_point[2] : r_u32(point + 8));
    first = (value - base_z) * dx2;
    value = (native_point ? native_point[0] : r_u32(point));
    first -= (value - base_x) * dz2;
    value = (native_point ? native_point[0] : r_u32(point));
    second = (value - base_x) * dz1;
    value = (native_point ? native_point[2] : r_u32(point + 8));
    second -= (value - base_z) * dx1;
    determinant = dx2 * dz1 - dz2 * dx1;
    if (determinant)
    {
        sint32 quotient;
        numerator = first * dy1 + second * dy2;
        if (determinant == 0xFFFFFFFF && numerator == 0x80000000)
            xport_mips_break(6);
        quotient = (sint32)numerator / (sint32)determinant;
        if (native_height)
            *native_height = (sint32)(base_y + (uint32)quotient);
        else
            w_u32(height, base_y + quotient);
        if (native_valid)
            *native_valid = 1;
        else
            w_u8(valid, 1);
    }
    else if (native_valid)
        *native_valid = 0;
    else
        w_u8(valid, 0);
    return 0;
}

sint32 sub_800E1E64(uint32 point, uint32 polygon, uint32 valid, uint32 height)
{
    FUNCTION_MARKER(0x800E1E64, "SCUS_942.40");
    return sf_polygon_height_values(point, polygon, valid, height, NULL, NULL, NULL, NULL);
}

void sf_polygon_height_native(const uint32 point[3], const sint32 vertices[][3], uint8 *valid, sint32 *height)
{
    sf_polygon_height_values(0, 0, 0, 0, point, vertices, valid, height);
}

// FUNCTION_MARKER 0x800CFE64u 0x800cfe64
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800CFE64(uint32 model, sint32 packed_mode, uint32 ordering, uint32 object)
{
    FUNCTION_MARKER(0x800CFE64, "SCUS_942.40");
    // original sha256: 645c869366d636994968584b3895a5eacbc0f1441624d4b0879d9da030ac6f63
    uint32 format = r_u32(model) & 1;
    if (r_u32(object + 8) & 0xA0)
    {
        sub_800C777C(r_u32(object + 12));
        uint32 flags = r_u8(object + 8);
        w_u8(object + 8, flags & 0x7F);
    }
    uint32 flags = r_u8(object + 8);
    if (flags & 0x14)
    {
        if (flags & 4)
            w_u8(object + 8, flags & 0xFB);
        return;
    }
    if (r_u8(object + 10) & 0x10)
    {
        uint32 matrices = r_u32(object + 24);
        uint32 lights = r_u32(object + 28);
        uint32 matrix = r_u32(matrices);
        uint32 light = r_u32(lights);
        sint32 x = r_s16(matrix + 4);
        sint32 y = r_s16(matrix + 10);
        sint32 z = r_s16(matrix + 16);
        if (light == 0x8010E0E0)
        {
            x = -x;
            z = -z;
        }
        else
            y = -y;
        w_u32(0x8011651C, light);
        w_u16(0x8012DB98, x);
        w_u16(0x8012DB9A, y);
        w_u16(0x8012DB9C, z);
    }
    sub_800CFDB0(model, object);
    if (format)
        sub_800D2424(model, packed_mode, ordering, object);
    else
        sub_800D1BE0(model, packed_mode, ordering, object);
    flags = r_u8(object + 8);
    w_u8(object + 8, flags | 0x40);
    w_u32(0x8011651C, 0x8010E02C);
}

// FUNCTION_MARKER 0x80019F24u 0x80019f24
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80019F24(sint32 context)
{
    uint32 owner, index, slot, offset, limit, group, first, second, third, fourth, value;
    sint8 vector_mode;
    FUNCTION_MARKER(0x80019F24u, "SCUS_942.40");
    owner = (uint32)context;
    offset = 432u;
    for (index = 0u; index < 9u; ++index)
    {
        slot = owner + offset;
        if (slot != 0u && r_u8(slot) == 1u)
        {
            vector_mode = r_u32(slot + 4u) != 0u;
            sub_80019A3C(slot + 92u, slot + 60u, vector_mode);
            sub_8001A0A4((sint32)slot);
            limit = vector_mode != 0 ? 12u : 4u;
            for (group = 0u; group < limit; group += 4u)
            {
                if (r_u32(slot + 140u + group) != 0u)
                    w_u32(slot + 140u + group, 0u);
                else
                {
                    value = r_u32(slot + 76u + group);
                    w_u32(slot + 60u + group, value);
                }
            }
            for (group = 0u; group < 32u; group += 16u)
            {
                first = r_u32(slot + 188u + group);
                second = r_u32(slot + 192u + group);
                third = r_u32(slot + 196u + group);
                fourth = r_u32(slot + 200u + group);
                w_u32(slot + 156u + group, first);
                w_u32(slot + 160u + group, second);
                w_u32(slot + 164u + group, third);
                w_u32(slot + 168u + group, fourth);
            }
            sub_800C6E48(slot + 220u, slot + 268u, 12);
        }
        offset += 324u;
    }
    return 1;
}

// FUNCTION_MARKER 0x800835C8u 0x800835c8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800835C8(uint32 object)
{
    uint32 start, cursor, group_last, end, height_pointer, count, flags, result;
    sint32 next_height, height, base_height, target, delta;
    uint32 extent;
    FUNCTION_MARKER(0x800835C8, "SCUS_942.40");
    start = r_u32(object);
    count = r_u16(object + 12);
    end = start + 44 * count;
    result = start < end;
    group_last = start;
    if (!result)
        return result;
    cursor = start + 8;
    do
    {
        next_height = r_s16(cursor + 40);
        height = r_s16(cursor - 4);
        if (height < next_height)
        {
            count = r_u16(object + 12);
            height_pointer = group_last + 4;
            end = r_u32(object) + 44 * count - 44;
            while (group_last < end)
            {
                height_pointer += 44;
                cursor += 44;
                next_height = r_s16(height_pointer + 44);
                height = r_s16(height_pointer);
                group_last += 44;
                if (height >= next_height)
                    break;
            }
        }
        flags = r_u8(object + 20);
        if (flags & 64)
        {
            height = r_s16(cursor - 4);
            extent = r_u16(cursor);
            target = r_s16(object + 14);
            delta = target - (height + (sint32)extent);
        }
        else if (flags & 8)
        {
            height = r_s16(cursor - 4);
            extent = r_u16(cursor);
            base_height = r_s16(start + 4);
            height = (height + (sint32)extent - base_height) / 2 + base_height;
            target = r_s16(object + 14);
            delta = target - height;
        }
        else
        {
            target = r_s16(object + 14);
            height = r_s16(start + 4);
            delta = target - height;
        }
        if (delta)
        {
            if (group_last >= start)
            {
                height_pointer = start + 4;
                do
                {
                    height = r_u16(height_pointer);
                    start += 44;
                    w_u16(height_pointer, (uint16)(height + delta));
                    height_pointer += 44;
                } while (group_last >= start);
            }
        }
        else
            start = group_last + 44;
        cursor += 44;
        count = r_u16(object + 12);
        end = r_u32(object) + 44 * count;
        result = start < end;
        group_last += 44;
    } while (result);
    return result;
}

// FUNCTION_MARKER 0x80015E80u 0x80015e80
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80015E80(uint32 mode, sint32 push)
{
    FUNCTION_MARKER(0x80015E80, "SCUS_942.40");
    w_u32(0x80115C78, mode);
    switch (mode)
    {
        case 0:
            sub_8006C12C(0);
            sub_80082EC0();
            break;
        case 1:
        case 2:
        case 5:
        case 6:
        case 8:
        case 9:
            break;
        case 3:
            sub_80082DE0();
            break;
        case 4:
            if (push != 0)
            {
                uint32 resource;
                sub_8006C7CC();
                sub_80082724();
                resource = r_u32(0x80115CD4);
                w_u32(0x80115C80, 0);
                if (resource != 0)
                {
                    w_u32(0x80116B9C, 0);
                    sub_800CCABC();
                    sub_800CA618();
                    sub_800E5000(0);
                }
                sub_80015A00((const char *)psx_addr(0x80010090, 10), 0x80146630, 1);
                sub_80015B68((const char *)psx_addr(0x80010050, 10), 0);
                if (r_u32(0x80115CD4) != 0)
                {
                    sub_800CA618();
                    sub_800DE4EC(r_u32(0x80115CD4));
                    sub_800CDB80();
                    sub_800CB000(sub_800DE3FC());
                }
            }
            break;
        case 7:
            if (push != 0)
            {
                uint32 flags = r_u16(0x8012D97A);
                w_u16(0x8012D97A, flags & 0xFFFE);
                sub_80015CF0(0x80115CA8, 14, 0x80015CA0);
            }
            break;
        case 10:
            sub_800DDC34(1, 0, 0x8001009C, 1462);
            break;
        default:
            sub_800DDC34(1, 0, 0x8001009C, 1467);
            break;
    }
}

// FUNCTION_MARKER 0x8007903Cu 0x8007903c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_collision_select_values(uint32 query, uint32 *native_query)
{
    uint32 count;
    uint32 result;
    w_u32(0x80116B84u, 0u);
    sub_80078DF4();
    count = r_u32(0x80116B74u);
    if (!count)
        return 0;
    {
        uint32 first = r_u32(0x80130F10u);
        uint32 threshold = (uint32)r_s16(0x80116A04u);
        uint32 depth = r_u32(first + 4u);
        if (depth < threshold)
        {
            uint32 selected = r_u32(0x80130F10u);
            uint32 node;
            uint32 words[4];
            uint32 index;
            if (native_query)
                ((uint8 *)native_query)[236] = 1u;
            else
                w_u8(query + 236u, 1u);
            if (native_query)
                native_query[58] = r_u32(selected + 4u);
            else
                w_u32(query + 232u, r_u32(selected + 4u));
            node = r_u32(selected + 76u);
            for (index = 0u; index < 4u; ++index)
                words[index] = r_u32(node + 4u * index);
            for (index = 0u; index < 4u; ++index)
                if (native_query)
                    native_query[68u + index] = words[index];
                else
                    w_u32(query + 272u + 4u * index, words[index]);
            if (native_query)
                native_query[72] = r_u32(node + 16u);
            else
                w_u32(query + 288u, r_u32(node + 16u));
            for (index = 0u; index < 4u; ++index)
                words[index] = r_u32(selected + 32u + 4u * index);
            for (index = 0u; index < 4u; ++index)
                if (native_query)
                    native_query[60u + index] = words[index];
                else
                    w_u32(query + 240u + 4u * index, words[index]);
            for (index = 0u; index < 4u; ++index)
                words[index] = r_u32(selected + 16u + 4u * index);
            for (index = 0u; index < 4u; ++index)
                if (native_query)
                    native_query[64u + index] = words[index];
                else
                    w_u32(query + 256u + 4u * index, words[index]);
        }
    }
    count = r_u32(0x80116B74u);
    result = count;
    if (count)
    {
        uint32 index = 0u;
        uint32 threshold = (uint32)r_s16(0x80116A04u);
        uint32 upper = threshold + 20u;
        uint32 slot = 0x80130F10u;
        do
        {
            uint32 selected = r_u32(slot);
            uint32 depth = r_u32(selected + 4u);
            result = threshold < depth;
            if (!result)
            {
                uint32 category = r_u32(selected + 8u);
                result = depth < upper;
                if (category == 2u)
                {
                    if (result)
                    {
                        uint32 accepted = r_u32(0x80116B84u);
                        uint32 node;
                        w_u32(0x80116B84u, accepted + 1u);
                        node = r_u32(selected + 76u);
                        w_u32(0x8013C5B8u + 4u * accepted, r_u32(node));
                    }
                    ++index;
                    result = index < count;
                    slot += 4u;
                    continue;
                }
            }
            w_u32(0x801168F0u, selected);
            return (sint32)result;
        } while (result);
    }
    return (sint32)result;
}

sint32 sub_8007903C(uint32 query)
{
    FUNCTION_MARKER(0x8007903Cu, "SCUS_942.40");
    return sf_collision_select_values(query, NULL);
}

sint32 sf_collision_select_native(uint32 query[73])
{
    return sf_collision_select_values(0, query);
}

// FUNCTION_MARKER 0x80018A70u 0x80018a70
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80018A70(sint32 mode, uint32 owner, sint32 property, sint32 settings)
{
    uint32 source, related;
    uint8 result;
    FUNCTION_MARKER(0x80018A70u, "SCUS_942.40");
    switch (property)
    {
        case 0:
            result = (uint8)sub_80018C0C(mode, (sint32)(owner + 12u), 0, r_s32(owner + 4u), settings);
            if (mode == 1)
            {
                w_u32(owner + 28u, 0u);
                w_u32(owner + 32u, 0u);
                w_u32(owner + 36u, 0u);
                w_u32(owner + 44u, 0u);
                w_u32(owner + 48u, 0u);
                w_u32(owner + 52u, 0u);
            }
            return result;
        case 1:
            return (uint8)sub_80018C6C(mode, (sint32)owner, settings);
        case 2:
            source = owner + 156u;
            related = owner + 188u;
            break;
        case 3:
            source = owner + 172u;
            related = owner + 204u;
            break;
        case 4:
            source = owner + 220u;
            related = owner + 268u;
            break;
        case 5:
            source = owner + 236u;
            related = owner + 284u;
            break;
        case 6:
            source = owner + 252u;
            related = owner + 300u;
            break;
        case 7:
            return (uint8)sub_80018BCC((uint32)mode, owner + 140u, 0, r_u32(owner + 4u), (uint32)settings);
        default:
            return 0;
    }
    return (uint8)sub_80018C0C(mode, (sint32)source, (sint32)related, r_s32(owner + 4u), settings);
}

static sint32 sf_text_add_values(uint8 index, uint32 text, const char *native_text, uint32 lifetime, uint32 supplied_packets)
{
    uint16 position[2];
    uint16 item;
    uint32 window;
    uint32 object;
    uint32 flags;
    uint32 offset;
    uint32 adjustment;
    if (index >= 7)
        return 0xFFFF;
    window = 0x80120EF8 + 20 * index;
    sf_text_position_native(window, &position[0], &position[1]);
    item = native_text ? sf_text_layout_string_native(window, native_text, lifetime, supplied_packets, &position[0], &position[1]) : sf_text_layout_native(window, text, lifetime, supplied_packets, &position[0], &position[1]);
    if (item == 0xFFFF)
        return item;
    object = sub_80083584(item);
    w_u32(object + 24, 0);
    sub_800DE644(window + 16, 0, object);
    flags = r_u32(window);
    if (flags & 4)
    {
        sint32 width;
        flags = r_u8(object + 20);
        w_u8(object + 20, flags | 8);
        width = r_s16(window + 12);
        offset = r_u16(object + 14);
        adjustment = width / 2;
    }
    else if (flags & 8)
    {
        flags = r_u8(object + 20);
        w_u8(object + 20, flags | 0x40);
        offset = r_u16(object + 14);
        adjustment = r_u16(window + 12);
    }
    else
    {
        sub_800834D8();
        return item;
    }
    w_u16(object + 14, offset + adjustment);
    sub_800835C8((sint32)object);
    sub_800834D8();
    return item;
}

sint32 sub_8008582C(uint8 index, uint32 text, uint32 lifetime, uint32 supplied_packets)
{
    FUNCTION_MARKER(0x8008582C, "SCUS_942.40");
    return sf_text_add_values(index, text, NULL, lifetime, supplied_packets);
}

sint32 sf_text_add_native(uint8 window, const char *text, sint32 lifetime, sint32 supplied_packets)
{
    if (window < 7 && !text)
        abort();
    return sf_text_add_values(window, 0, text, (uint32)lifetime, (uint32)supplied_packets);
}

static sint32 sf_reticle_clamp_values(uint32 position, uint32 *native_position)
{
    uint32 dx, dy, dz, squared, result;
    sint32 center, length, step_x, step_y, step_z;
    center = r_s16(0x801169E8);
    dx = (native_position ? native_position[0] : r_u32(position)) - (uint32)center;
    center = r_s16(0x801169EA);
    dy = (native_position ? native_position[1] : r_u32(position + 4)) - (uint32)center;
    center = r_s16(0x801169EC);
    dz = (native_position ? native_position[2] : r_u32(position + 8)) - (uint32)center;
    squared = dx * dx + dy * dy + dz * dz;
    length = (sint32)SquareRoot0PSX(squared, 0x8010FDB8);
    if (length < 321)
        return 1;
    step_x = (sint32)(320 * dx) / length;
    step_y = (sint32)(320 * dy) / length;
    step_z = (sint32)(320 * dz) / length;
    result = (uint32)r_s16(0x801169E8) + (uint32)step_x;
    if (native_position)
        native_position[0] = result;
    else
        w_u32(position, result);
    result = (uint32)r_s16(0x801169EA) + (uint32)step_y;
    if (native_position)
        native_position[1] = result;
    else
        w_u32(position + 4, result);
    result = (uint32)r_s16(0x801169EC) + (uint32)step_z;
    if (native_position)
        native_position[2] = result;
    else
        w_u32(position + 8, result);
    return (sint32)result;
}

sint32 sub_8003F4B0(uint32 position)
{
    FUNCTION_MARKER(0x8003F4B0u, "SCUS_942.40");
    return sf_reticle_clamp_values(position, NULL);
}

sint32 sf_reticle_clamp_native(sint32 position[3])
{
    return sf_reticle_clamp_values(0, (uint32 *)position);
}

// FUNCTION_MARKER 0x80031D00u 0x80031d00
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80031D00(sint32 index)
{
    uint32 table, actor, control, value, row, flags, parked, result;
    sint32 identity, score;
    FUNCTION_MARKER(0x80031D00u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)index + 52u);
    control = r_u32(actor + 20u);
    flags = r_u32(control + 212u);
    identity = r_s16(control);
    value = flags & 0xFFFF3FFFu;
    if (identity < 0)
        goto inactive;
    identity = r_s16(actor + 2u);
    if ((uint32)identity == r_u32(0x80116AB0u))
    {
        if (!r_u32(0x80115FB8u))
            goto inactive;
    }
    else
    {
        row = table + 76u * (uint32)identity;
        if (!r_u8(row + 36u))
        {
            flags = r_u32(row + 36u) & 0x3000u;
            if (flags != 0x1000u && flags != 0x2000u)
                goto inactive;
        }
    }
    if (r_u8(actor + 34u) == 2 && r_u8(r_u32(actor + 28u) + 72u) != 2)
    {
        value = 1;
        goto clamp;
    }
    if ((sint32)value < 2744)
        w_u32(control + 184u, 0);
    score = r_s16(control + 88u) * 4096 / 100;
    value = score <= 0 ? 1u : (uint32)score;
    goto clamp;
inactive:
    flags = r_u32(control + 4u);
    parked = r_u32(control + 172u);
    w_u32(control + 184u, 0);
    w_u32(control + 4u, flags & 0xFFFFFFFDu);
    w_u32(control + 176u, parked);
    value = 0;
clamp:
    if ((sint32)value >= 4097)
        value = 4096;
    result = r_u32(0x80115E80u);
    if (result)
    {
        result = r_u32(control + 212u) & 0xC000u;
        value |= result;
    }
    w_u32(control + 212u, value);
    return (sint32)result;
}

uint32 sub_80015A00(const char *filename, uint32 destination, uint32 buffered)
{
    char path[56];
    uint32 attempt, logical_size, size, selected, target;
    FUNCTION_MARKER(0x80015A00, "SCUS_942.40");
    DrawSync(0);
    for (attempt = 0; attempt < 6; ++attempt)
    {
        sf_file_path_native(path, filename, 3);
        if (sf_regular_file_info_native(path, &logical_size))
            continue;
        size = (logical_size + 2047) & ~2047;
        target = (uint8)buffered ? 0x8013D630 : destination;
        if (sf_regular_file_read_native(path, target, size, logical_size))
            continue;
        if ((uint8)buffered)
        {
            size = (size + 3) & ~3;
            selected = size < 0x5A78 ? size : 0x5A78;
            sub_800C6E48(destination, 0x8013D630, selected >> 2);
            sub_800DE3B4(0x80146630 + selected);
            w_u8(0x80102ACC, 0);
            size = selected;
        }
        return size;
    }
    return 0;
}

// FUNCTION_MARKER 0x80019A3Cu 0x80019a3c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80019A3C(uint32 owner, uint32 input, sint8 vector_mode)
{
    uint32 old_position[4], old_velocity[4], incoming[4], index, value, velocity, result;
    FUNCTION_MARKER(0x80019A3Cu, "SCUS_942.40");
    if (vector_mode == 0)
    {
        old_position[0] = r_u32(owner);
        old_velocity[0] = r_u32(owner + 16u);
        value = r_u32(input);
        w_u32(owner, value);
        velocity = (value - old_position[0]) << 12;
        w_u32(owner + 16u, velocity);
        result = velocity - old_velocity[0];
        w_u32(owner + 32u, result);
        return (sint32)result;
    }
    for (index = 0u; index < 4u; ++index)
        old_position[index] = r_u32(owner + 4u * index);
    for (index = 0u; index < 4u; ++index)
        old_velocity[index] = r_u32(owner + 16u + 4u * index);
    for (index = 0u; index < 4u; ++index)
        incoming[index] = r_u32(input + 4u * index);
    for (index = 0u; index < 4u; ++index)
        w_u32(owner + 4u * index, incoming[index]);
    for (index = 0u; index < 3u; ++index)
    {
        value = r_u32(owner + 4u * index);
        w_u32(owner + 16u + 4u * index, value - old_position[index]);
    }
    sub_800D94C8(owner + 16u, owner + 16u);
    for (index = 0u; index < 3u; ++index)
    {
        velocity = r_u32(owner + 16u + 4u * index);
        result = velocity - old_velocity[index];
        w_u32(owner + 32u + 4u * index, result);
    }
    return (sint32)result;
}

// FUNCTION_MARKER 0x80058E58u 0x80058e58
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80058E58(sint32 a1)
{
    uint32 origin, entity, state, distance;
    sint32 cursor = 0, candidate = -1;
    FUNCTION_MARKER(0x80058E58u, "SCUS_942.40");
    origin = r_u32((uint32)a1 + 12u);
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
    while (candidate >= 0)
    {
        entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)candidate + 52u);
        if (r_s16(r_u32(entity + 24u) + 8u) > 0)
        {
            state = r_u32(entity + 28u);
            if (state)
            {
                sf_spatial_distance_guest_native(r_u32(entity + 12u), origin, &distance);
                if ((sint32)distance < 480 && r_u8(state + 72u) != 2u)
                    sub_80059FCC((sint32)entity, 1, 0, 1);
            }
        }
        cursor = r_s16(0x8011690Eu);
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
    return (sint32)(4u * (uint32)candidate);
}

// FUNCTION_MARKER 0x80073E48u 0x80073e48
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80073E48(void)
{
    FUNCTION_MARKER(0x80073E48u, "SCUS_942.40");
    uint32 index;
    uint32 node = 0x8011E9ACu;
    uint32 offset;
    uint32 entry;
    uint32 next_entry;
    uint32 value;
    uint32 cursor;
    sint32 count;
    w_u32(0x80116058u, 0u);
    for (index = 1u; index < 115u; ++index, node += 20u)
        sub_80073B28((sint32)node, 0x80116058u);
    w_u32(0x801301F8u, 0u);
    w_u32(0x8013020Cu, 0u);
    for (index = 0u; index < 5u; ++index)
        w_u32(0x80130230u - index * 4u, 0u);
    w_u32(0x80128E50u, 0u);
    w_u32(0x80128E64u, 0u);
    for (index = 0u; index < 5u; ++index)
        w_u32(0x80128E88u - index * 4u, 0u);
    count = r_s32(0x801169B0u);
    if (count > 0)
    {
        index = 0u;
        offset = 0u;
        do
        {
            entry = r_u32(0x80116994u) + offset;
            w_u8(entry + 24u, 3u);
            next_entry = r_u32(0x80116994u) + offset;
            value = r_u32(entry);
            w_u32(entry + 20u, value);
            w_u8(next_entry + 25u, 1u);
            w_u8(r_u32(0x80116994u) + offset + 26u, 0u);
            w_u8(r_u32(0x80116994u) + offset + 27u, 0u);
            entry = r_u32(0x80116994u) + offset;
            w_u8(entry + 28u, 0u);
            next_entry = r_u32(0x80116994u) + offset;
            w_u32(entry + 32u, 0u);
            cursor = next_entry + 16u;
            w_u32(next_entry + 36u, 0u);
            for (node = 0u; node < 5u; ++node, cursor -= 4u)
                w_u32(cursor + 40u, 0u);
            count = r_s32(0x801169B0u);
            ++index;
            offset += 60u;
        } while ((sint32)index < count);
    }
    return 1;
}

sint32 sf_motion_component_update_native(uint32 owner, const uint32 input[4])
{
    uint32 old_position[4], old_velocity[4], incoming[4];
    uint32 index, value, result;
    for (index = 0; index < 4; ++index)
        old_position[index] = r_u32(owner + 4 * index);
    for (index = 0; index < 4; ++index)
        old_velocity[index] = r_u32(owner + 16 + 4 * index);
    for (index = 0; index < 4; ++index)
        incoming[index] = input[index];
    for (index = 0; index < 4; ++index)
        w_u32(owner + 4 * index, incoming[index]);
    for (index = 0; index < 3; ++index)
    {
        value = r_u32(owner + 4 * index);
        w_u32(owner + 16 + 4 * index, value - old_position[index]);
    }
    sub_800D94C8(owner + 16, owner + 16);
    for (index = 0; index < 3; ++index)
    {
        value = r_u32(owner + 16 + 4 * index);
        result = value - old_velocity[index];
        w_u32(owner + 32 + 4 * index, result);
    }
    return (sint32)result;
}
