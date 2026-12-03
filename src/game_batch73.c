#include "game_draft.h"
#include "batch.h"

static uint32 sf_scene_add_73(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left + (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

static sint32 sf_scene_subtract_73(uint32 left, uint32 right, uint32 site)
{
    sint64 value = (sint64)(sint32)left - (sint32)right;
    if (value < -2147483648LL || value > 2147483647LL)
        xport_mips_overflow_exception(site);
    return value;
}

static uint32 sf_scene_visible_73(uint32 depth_register, uint32 screen_register, uint32 limit, sint32 lateral, uint32 site)
{
    sint32 depth, difference, x;
    depth = sf_gte_read_data(depth_register);
    difference = sf_scene_subtract_73(depth, limit, site);
    if (depth <= 0 || difference > 0)
        return 0;
    x = (sint16)sf_gte_read_data(screen_register);
    if (x < 0)
        x = -x;
    return sf_scene_subtract_73(x, lateral, site + 0x28) <= 0;
}

sint32 sub_800D40A4(uint32 model, uint32 packed_mode, uint32 ordering, uint32 object)
{
    uint32 main_depth, packet_limit, h, flags, packet, cursor, block, block_mode;
    uint32 head, light_node, light, base, remaining, vertex_pool, vertex, cache;
    uint32 packed, color, index, vertices[3], descriptor, word1, word2, record;
    uint32 a, b, c, fourth, da, db, dc, sum, mask, leading, region, clip_descriptor;
    uint32 depth, uv, uv1, uv2, step, height, destination, triangle_end, mode;
    uint32 far_limit, fog_start, fog_shift, pending, shifted, queue_count, queue_row;
    uint32 fourth_sxy, kind, packet_start, depth_descriptor, fourth_output, colour_index;
    sint32 identifier, scaled, lateral, object_mode, x0, z0, x1, z1, middle_y;
    sint32 near_x, near_y, near_z, region_count, radius, vertical_radius, count, intensity, threshold;
    sint32 fog_distance, facing, queue_bias, queue_depth, marker, visibility;
    uint32 light_falloff, light_mask, adjustment, lit, channel, value0, value1, value2;
    sint16 depths[4];
    FUNCTION_MARKER(0x800D40A4, "SCUS_942.40");
    w_u8(0x1F8003F4, 0);
    main_depth = r_u32(0x80116528);
    packet_limit = r_u32(0x801164A0);
    identifier = r_s16(model + 2);
    w_u16(0x1F8003FA, main_depth);
    packet_limit = sf_scene_add_73(packet_limit, -40, 0x800D40F4);
    w_u32(0x1F8003F0, packet_limit);
    w_u8(0x1F8003F7, identifier);
    h = xport_gte_read_control(26);
    scaled = (sint32)(h * (packed_mode & 0xFFFF)) / 38;
    if (scaled >= 65536)
        scaled = 65535;
    packed_mode = (packed_mode & 0xFFFF0000) | (uint32)scaled;
    object_mode = r_s16(object + 20);
    base = r_u32(object + 16);
    visibility = r_s8(0x80116A14);
    packed = r_u32(base + 40);
    w_u32(0x1F80039C, object_mode);
    w_u8(0x1F8003F6, ((uint32)visibility << 7) | ((packed >> 20) & 1));
    w_u32(0x1F8003AC, 0);
    packed = h * 5;
    packed = sf_scene_add_73(packed, packed >> 1, 0x800D418C);
    w_u16(0x1F8003F8, packed);
    adjustment = object_mode ? packed_mode & 0xFFFF : 192;
    h = xport_gte_read_control(26);
    scaled = (sint32)(h * adjustment) / 38;
    if (scaled >= 1024)
        scaled = 1023;
    packed = (uint32)((sint32)(h * 120) / 38) << 16;
    w_u32(0x1F8003A0, (uint32)scaled | packed);
    packed = r_u32(0x80116450);
    packet = r_u32(0x8012C8A0);
    w_u32(0x1F8003A8, packed);
    flags = packed_mode >> 16;
    lateral = (sint32)(h * (packed_mode & 0xFFFF)) / 38;
    cursor = model;
    for (;; cursor += 4)
    {
        block_mode = flags;
        block = r_u32(cursor + 4);
        if (block == 0xFFFFFFFF)
            break;
        near_x = r_s16(0x8012FA48);
        near_z = r_s16(0x8012FA4C);
        radius = r_s16(0x8012FA4E);
        vertical_radius = r_s16(0x801164BC);
        middle_y = r_s16(block + 16);
        identifier = r_s16(block + 18);
        middle_y = identifier - ((identifier - middle_y) >> 1);
        packed = (uint32)middle_y << 16;
        far_limit = r_u32(0x80116454);
        adjustment = far_limit >> 2;
        far_limit = sf_scene_add_73(far_limit, adjustment, 0x800D42C0);
        far_limit = sf_scene_add_73(far_limit, adjustment >> 1, 0x800D42C8);
        x0 = r_s16(block + 8);
        z0 = r_s16(block + 10);
        x1 = r_s16(block + 12);
        z1 = r_s16(block + 14);
        sf_gte_write_data(0, (uint16)x0 | packed);
        sf_gte_write_data(1, (uint16)z0);
        sf_gte_write_data(2, (uint16)x0 | packed);
        sf_gte_write_data(3, (uint16)z1);
        sf_gte_write_data(4, (uint16)x1 | packed);
        sf_gte_write_data(5, (uint16)z1);
        sf_gte_execute(0x280030);
        region_count = 0;
        object_mode = r_s32(0x1F80039C);
        if (!object_mode && x0 - near_x <= 304 && x1 - near_x >= -304
            && z0 - near_z <= 304 && z1 - near_z >= -304)
        {
            region_count = 1;
            w_u32(0x1F8003C0, 0x8012FA38);
            near_y = r_s16(0x8012FA4A);
            w_u16(0x1F8003C4, near_x);
            w_u16(0x1F8003C6, near_y);
            w_u16(0x1F8003C8, near_z);
            w_u16(0x1F8003CA, radius);
        }
        object_mode = r_s32(0x1F80039C);
        packed = r_u32(0x1F8003FC);
        if (!(object_mode & 0x1000))
        {
            near_z = (sint32)packed >> 16;
            near_x = (sint16)packed;
            if (!(x0 - near_x <= 304 && x1 - near_x >= -304
                && z0 - near_z <= 304 && z1 - near_z >= -304))
            {
                packed = r_u32(0x1F8003A8);
                (void)sf_scene_add_73(packed, -0x3FFF, 0x800D43E0);
                if (lateral != 2048 && packed != 0x3FFF && !region_count)
                {
                    if (!sf_scene_visible_73(17, 12, far_limit, lateral, 0x800D4400)
                        && !sf_scene_visible_73(18, 13, far_limit, lateral, 0x800D4440)
                        && !sf_scene_visible_73(19, 14, far_limit, lateral, 0x800D4480))
                    {
                        sf_gte_write_data(0, (uint16)x1 | ((uint32)middle_y << 16));
                        sf_gte_write_data(1, (uint16)z0);
                        sf_gte_execute(0x180001);
                        if (!sf_scene_visible_73(19, 14, far_limit, lateral, 0x800D44E0))
                            continue;
                    }
                }
            }
            else
                (void)r_u32(0x1F8003A8);
        }
        object_mode = r_s32(0x1F80039C);
        identifier = r_s16(0x8011644E);
        head = 0x8012FA38;
        if (!object_mode)
        {
            for (;;)
            {
                head += 44;
                if (identifier)
                    break;
                packed = r_u32(head + 4);
                near_x = r_s16(head + 16);
                near_z = r_s16(head + 20);
                if (!packed)
                    break;
                if (x0 - near_x > 304 || x1 - near_x < -304 || z0 - near_z > 304)
                    continue;
                near_y = r_s16(head + 18);
                if (z1 - near_z < -304)
                    continue;
                base = 0x1F8003C0 + 16 * region_count;
                radius = r_s16(head + 22);
                w_u32(base, head);
                w_u16(base + 4, near_x);
                w_u16(base + 6, near_y);
                w_u16(base + 8, near_z);
                w_u16(base + 10, radius);
                if (++region_count == 3)
                    break;
            }
        }
        count = r_s16(block + 6);
        remaining = (count + 2) / 3;
        vertex_pool = sf_scene_add_73(r_u32(block + 36), block, 0x800D45CC);
        vertex = vertex_pool;
        count = r_s16(block + 6);
        cache = 0x1F800000;
        colour_index = 0;
        do
        {
            packed = r_u16(vertex + 6);
            count = sf_scene_add_73(count, -1, 0x800D45E4);
            color = ((((packed >> 7) & 0xF8) | colour_index) << 16)
                | (((packed >> 2) & 0xF8) << 8) | ((packed << 3) & 0xF8);
            w_u32(cache + 4, 0);
            w_u32(cache + 8, color);
            vertex += 8;
            colour_index += 256;
            cache += 12;
        } while (count);
        if ((block_mode & 0x8000) && (light_node = r_u32(0x80116464)) != 0)
        {
            do
            {
                light = r_u32(light_node);
                packed = r_u32(light + 4);
                base = light + 32;
                marker = r_s8(0x1F8003F6);
                if (!(packed & 1) && (marker & 1))
                    goto next_light;
                if (packed & 1)
                    w_u8(0x1F8003F6, marker | 2);
                if (r_s8(0x1F8003F7) < 0)
                    sub_800D37FC(r_u32(object + 12), base);
                else
                    sub_800D3C6C(base);
                vertex = vertex_pool;
                count = remaining;
                cache = 0x1F800000;
                intensity = r_s32(light + 12);
                light_falloff = r_u32(light + 16);
                light_falloff |= r_u32(light + 20) << 16;
                threshold = r_s32(light + 24);
                light_mask = r_u32(light + 28);
                do
                {
                    for (index = 0; index < 6; ++index)
                        sf_gte_write_data(index, r_u32(vertex + 4 * index));
                    sf_gte_execute(0x280030);
                    vertex += 24;
                    count = sf_scene_add_73(count, -1, 0x800D4720);
                    for (index = 0; index < 3; ++index)
                    {
                        identifier = sf_gte_read_data(17 + index);
                        packed = sf_gte_read_data(12 + index);
                        if (identifier > 0)
                        {
                            base = cache + 8 + 12 * index;
                            color = sub_800D3B8C(r_u32(base), packed, identifier,
                                light_falloff, intensity, threshold, light_mask, 0x00FEFEFE);
                            w_u32(base, color);
                        }
                    }
                    cache += 36;
                } while (count);
next_light:
                light_node = r_u32(light_node + 8);
            } while (light_node);
            if (r_s8(0x1F8003F7) < 0)
                sub_800D37FC(r_u32(object + 12), 0x8013C688);
            else
                sub_800D3C6C(0x8013C688);
        }
        vertex = vertex_pool;
        count = remaining;
        cache = 0x1F800000;
        (void)r_u32(0x801164B8);
        do
        {
            for (index = 0; index < 6; ++index)
                sf_gte_write_data(index, r_u32(vertex + 4 * index));
            vertices[0] = sf_gte_read_data(0);
            vertices[1] = sf_gte_read_data(2);
            vertices[2] = sf_gte_read_data(4);
            sf_gte_execute(0x280030);
            if (region_count)
                sub_800D3EF4(region_count, vertical_radius, vertices[0], vertices[1], vertices[2],
                    block, cache, count, vertex_pool, 0x00FEFEFE, &vertex);
            vertex += 24;
            count = sf_scene_add_73(count, -1, 0x800D4840);
            w_u32(cache, sf_gte_read_data(12));
            w_u32(cache + 12, sf_gte_read_data(13));
            w_u32(cache + 24, sf_gte_read_data(14));
            if (region_count)
            {
                for (index = 0; index < 3; ++index)
                {
                    base = cache + 4 + 12 * index;
                    packed = r_u32(base);
                    depth = sf_gte_read_data(17 + index);
                    w_u32(base, depth | packed);
                }
            }
            else
            {
                radius = r_s16(0x1F8003A0);
                for (index = 0; index < 3; ++index)
                {
                    identifier = r_s16(cache + 12 * index);
                    depth = sf_gte_read_data(17 + index);
                    if (identifier < 0)
                        identifier = -identifier;
                    if (radius < identifier)
                        depth |= 0x10000;
                    w_u32(cache + 4 + 12 * index, depth);
                }
            }
            cache += 36;
        } while (count);
        if (block_mode & 0x2000)
        {
            cache = 0x1F800000;
            channel = r_u32(0x80116B28);
            if ((sint32)channel > 0)
                w_u8(0x1F8003F4, 2);
            count = remaining;
            do
            {
                value0 = r_u32(cache + 8);
                value1 = r_u32(cache + 20);
                value2 = r_u32(cache + 32);
                if ((sint32)channel > 0)
                {
                    value0 = (value0 & 0xFF000000) | (channel & 0xFFFFFF);
                    value1 = (value1 & 0xFF000000) | (channel & 0xFFFFFF);
                    value2 = (value2 & 0xFF000000) | (channel & 0xFFFFFF);
                }
                else
                {
                    value0 &= channel;
                    value1 &= channel;
                    value2 &= channel;
                }
                w_u32(cache + 8, value0);
                w_u32(cache + 20, value1);
                w_u32(cache + 32, value2);
                count = (uint32)count - 1;
                cache += 36;
            } while (count);
        }
        if (block_mode & 0x1000)
        {
            cache = 0x1F800000;
            count = remaining;
            do
            {
                value0 = r_u32(cache + 8);
                value1 = r_u32(cache + 20);
                value2 = r_u32(cache + 32);
                if ((value0 & 0xFF) >= 24)
                {
                    value0 = sf_scene_add_73(value0 & 0xFF000000, 0x181818, 0x800D4A64);
                    value1 = sf_scene_add_73(value1 & 0xFF000000, 0x181818, 0x800D4A68);
                    value2 = sf_scene_add_73(value2 & 0xFF000000, 0x181818, 0x800D4A6C);
                    w_u32(cache + 8, value0);
                    w_u32(cache + 20, value1);
                    w_u32(cache + 32, value2);
                }
                count = (uint32)count - 1;
                cache += 36;
            } while (count);
        }
        if (block_mode & 0x4000)
        {
            count = r_s16(block + 6);
            cache = 0x1F800000;
            intensity = r_s32(0x800D37F0);
            do
            {
                color = sub_800D3B8C(r_u32(cache + 20), 0, 1, 0x00100010, intensity, 0, 255, 0x00FEFEFE);
                w_u32(cache + 20, color);
                count = sf_scene_add_73(count, -1, 0x800D4994);
                cache += 12;
            } while (count);
        }
        packed = r_u32(0x1F8003A8);
        remaining = r_s16(block + 4);
        record = block + 44;
        fog_start = 2047;
        fog_shift = 0;
        if (packed)
        {
            fog_start = packed & 0xFFFF;
            fog_shift = packed >> 16;
        }
        if (fog_start < 4096)
        {
            count = r_s16(block + 6);
            cache = 0x1F800000;
            pending = 0;
            do
            {
                depth = r_u32(cache + 4) & 0xFFFF;
                fog_distance = (3 * depth >> 2) - fog_start;
                base = sf_scene_add_73(cache, -12, 0x800D4AEC);
                if (pending)
                    w_u32(base + 8, sf_gte_read_data(22));
                pending = 0;
                shifted = (uint32)fog_distance << (fog_shift & 31);
                if (fog_distance > 0 && (sint32)shifted < 5377)
                {
                    sf_gte_write_data(6, r_u32(cache + 8));
                    sf_gte_write_data(8, shifted);
                    pending = 1;
                    sf_gte_execute(0x780010);
                }
                cache += 12;
                count = sf_scene_add_73(count, -1, 0x800D4B24);
            } while (count);
            base = sf_scene_add_73(cache, -12, 0x800D4B34);
            if (pending)
                w_u32(base + 8, sf_gte_read_data(22));
        }
        do
        {
            descriptor = r_u32(record);
            word1 = r_u32(record + 4);
            word2 = r_u32(record + 8);
            w_u32(0x1F8003B0, descriptor);
            w_u32(0x1F8003B4, word1);
            w_u32(0x1F8003B8, word2);
            a = 0x1F800000 + ((word1 >> 22) & 0x3FC);
            b = 0x1F800000 + ((word2 >> 14) & 0x3FC);
            c = 0x1F800000 + ((word2 >> 22) & 0x3FC);
            fourth = 0x1F800000 + ((word2 << 2) & 0x3FC);
            da = r_u32(a + 4);
            db = r_u32(b + 4);
            dc = r_u32(c + 4);
            packed = (sint32)descriptor < 0 ? r_u32(fourth + 4) : 0x10000;
            sum = da + db + dc;
            mask = sum + packed;
            da = r_u32(a + 4);
            if ((sint32)(mask << 13) < 0)
            {
                remaining = sf_scene_add_73(remaining, -1, 0x800D4D18);
                goto next_polygon;
            }
            sf_gte_write_data(12, r_u32(a));
            sf_gte_write_data(13, r_u32(b));
            sf_gte_write_data(14, r_u32(c));
            mask = da & db & dc & 0xFFF00000;
            sf_gte_execute(0x1400006);
            w_u8(0x1F8003F5, 0);
            sum &= 0xFFFF;
            marker = r_s8(0x1F8003F4);
            sf_gte_write_data(26, 0);
            color = r_u32(a + 8);
            sf_gte_write_data(21, r_u32(b + 8));
            sf_gte_write_data(22, r_u32(c + 8));
            color = (color & 0xFFFFFF) | 0x34000000 | ((uint32)marker << 24);
            sf_gte_write_data(20, color);
            if (mask)
            {
                w_u32(0x1F8003A4, fourth);
                sf_gte_write_data(25, sum);
                radius = r_s32(0x801164C0);
                do
                {
                    sf_gte_write_data(30, mask);
                    leading = sf_gte_read_data(31);
                    mask &= ~(0x80000000 >> (leading & 31));
                    sf_gte_write_data(27, mask);
                    base = sf_scene_add_73((leading - 1) << 4, 0x1F800000, 0x800D50D0);
                    region = r_u32(base + 0x3C0);
                    sub_800D5100(region, 0x1F800000, a, b, c, radius, record, vertex_pool, &fourth, &clip_descriptor);
                    descriptor = clip_descriptor;
                    mask = sf_gte_read_data(27);
                } while (mask);
                sum = sf_gte_read_data(25);
            }
            remaining = sf_scene_add_73(remaining, -1, 0x800D4C24);
            if (!descriptor)
                goto next_polygon;
            depth = sum >> 2;
            fog_distance = depth - fog_start;
            shifted = (uint32)fog_distance << (fog_shift & 31);
            if (fog_shift && (sint32)shifted >= 4097)
                goto next_polygon;
            facing = sf_gte_read_data(24);
            if (facing < 0)
            {
                sf_scene_reject_polygon(0x1F800000);
                goto next_polygon;
            }
            if (!ordering || !depth)
                goto next_polygon;
            if ((sint32)descriptor >= 0)
            {
                if (r_u8(0x1F8003F7) == 240)
                    depth = 8184;
                destination = ordering + (depth & 0xFFFC);
                packed = r_u32(destination);
                w_u32(packet, packed | 0x09000000);
                uv1 = r_u32(0x1F8003B4) & 0xFEFFFFFF;
                uv2 = r_u32(0x1F8003B8);
                uv = (descriptor & 0xFFFF) | ((((descriptor >> 16) & 0x7C0) | 0x7830) << 16);
                w_u32(packet + 4, sf_gte_read_data(20));
                w_u32(packet + 8, sf_gte_read_data(12));
                w_u32(packet + 12, uv);
                w_u32(packet + 16, sf_gte_read_data(21));
                w_u32(packet + 20, sf_gte_read_data(13));
                w_u32(packet + 24, uv1);
                w_u32(packet + 28, sf_gte_read_data(22));
                w_u32(packet + 32, sf_gte_read_data(14));
                w_u32(packet + 36, uv2);
                w_u32(destination, packet);
                packet += 40;
                triangle_end = packet;
                w_u8(destination + 3, 0);
                fourth = 0;
                fourth_sxy = 0;
            }
            else
            {
                packed = r_u32(fourth + 4);
                if (!(descriptor & 0x7FFF0000))
                    goto next_polygon;
                uv = (descriptor & 0xFFFF) | ((((descriptor >> 16) & 0x7C0) | 0x7830) << 16);
                depth = sf_scene_add_73(depth, (packed & 0xFFFF) >> 2, 0x800D4D5C);
                adjustment = sf_scene_add_73(depth, depth, 0x800D4D60);
                depth = sf_scene_add_73(depth, adjustment, 0x800D4D64) >> 2;
                if (r_u8(0x1F8003F7) == 240)
                    depth = 8188;
                if (depth >= 8185)
                    depth = 8184;
                if (!depth)
                    goto next_polygon;
                destination = ordering + (depth & 0xFFFC);
                packed = r_u32(destination);
                uv1 = r_u32(0x1F8003B4);
                w_u32(packet, packed | 0x0C000000);
                uv1 &= 0xFEFFFFFF;
                uv2 = r_u32(0x1F8003B8);
                color = sf_gte_read_data(20);
                w_u32(packet + 4, color | 0x08000000);
                w_u32(packet + 8, sf_gte_read_data(12));
                step = uv2 & 0x800 ? 15 : 31;
                w_u32(packet + 12, uv);
                if (uv2 & 0x200)
                    w_u32(packet + 12, uv + step);
                w_u32(packet + 16, sf_gte_read_data(21));
                w_u32(packet + 20, sf_gte_read_data(13));
                uv &= 0xFFFF;
                packed = uv2 & 0x200 ? uv : uv + step;
                w_u32(packet + 24, (uv1 & 0xFFFF0000) | packed);
                w_u32(packet + 28, sf_gte_read_data(22));
                w_u32(packet + 32, sf_gte_read_data(14));
                height = uv2 & 0x100 ? 0x1F00 : 0x3F00;
                w_u32(packet + 36, uv + height + (uv2 & 0x200 ? step : 0));
                color = r_u32(fourth + 8);
                packed = r_u32(fourth);
                w_u32(packet + 40, color);
                w_u32(packet + 44, packed);
                w_u32(packet + 48, uv + height + (uv2 & 0x200 ? 0 : step));
                w_u32(destination, packet);
                packet += 52;
                w_u8(destination + 3, 0);
                triangle_end = 0;
                fourth_sxy = 0;
            }
            identifier = r_s16(0x1F8003B2);
            radius = r_s16(0x1F8003F8);
            marker = r_s8(0x1F8003F5);
            mode = identifier & 0x2000;
            if (marker)
            {
                mode |= (uint32)marker << 8;
                radius = (uint32)radius << 1;
            }
            sf_gte_write_data(6, mode);
            radius = (uint32)radius << 1;
            if (mode)
                radius = (uint32)radius << 1;
            packet_limit = r_u32(0x1F8003F0);
            if (fourth)
                fourth_sxy = r_u32(fourth);
            if (!depth)
                goto next_polygon;
            if ((sint32)packet_limit < (sint32)packet)
            {
                w_u32(0x8011649C, 1);
                goto finish;
            }
            if (radius < (sint32)depth)
                goto next_polygon;
            lit = sub_800D5824(fourth_sxy, triangle_end);
            kind = 3;
            if (!lit)
            {
                if (!sf_gte_read_data(6))
                    goto next_polygon;
                lit = sub_800D5680(0x1F800000, triangle_end, &fourth);
                kind = 2;
                if (!lit)
                    goto next_polygon;
            }
            packet_start = sf_scene_add_73(packet, -52, 0x800D4FAC);
            if (triangle_end)
                packet_start = sf_scene_add_73(packet_start, 12, 0x800D4FB0);
            visibility = r_s8(0x1F8003F6);
            if ((sint32)depth <= 80)
            {
                fourth_sxy = triangle_end ? 0 : r_u32(fourth);
                if (visibility < 0 && sub_800D57A4(fourth_sxy, triangle_end) == 3)
                    goto next_polygon;
            }
            queue_count = r_u32(0x80116908);
            queue_bias = r_s8(0x8011655D);
            if ((sint32)queue_count >= 95)
                goto next_polygon;
            queue_row = sf_scene_add_73(0x80128058, queue_count << 4, 0x800D5010);
            if (queue_bias && (sint32)depth < 31)
                goto next_polygon;
            queue_row = sf_scene_add_73(queue_row, queue_count << 2, 0x800D5020);
            queue_depth = sf_scene_add_73(queue_bias, depth, 0x800D5024);
            mode = sf_gte_read_data(6);
            w_u32(0x80116908, queue_count + 1);
            w_u32(queue_row, packet_start);
            w_u32(queue_row + 4, kind | ((uint32)queue_depth << 16) | mode);
            marker = r_s8(0x1F8003F5);
            w_u32(queue_row + 8, 0);
            if (marker)
            {
                sub_800D5624(0x1F800000, depths, &depth_descriptor, &fourth_output);
                w_u16(queue_row + 8, depths[0] + queue_bias);
                w_u16(queue_row + 10, depths[1] + queue_bias);
                w_u16(queue_row + 12, depths[2] + queue_bias);
                w_u16(queue_row + 14, depths[3] + queue_bias);
            }
            w_u32(queue_row + 16, ordering);
next_polygon:
            record += 16;
        } while ((sint32)remaining > 0);
    }
finish:
    base = r_u32(0x80116490);
    identifier = r_s16(model + 2);
    destination = sf_scene_add_73(base, identifier, 0x800D5588);
    if (base && identifier >= 0)
    {
        packed = r_u32(0x1F8003AC);
        if ((sint32)packed >= 0)
            w_u8(destination, packed);
    }
    w_u32(0x8012C8A0, packet);
    return 0;
}
