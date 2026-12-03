#include "game_draft.h"
#include "batch.h"
#include <stdlib.h>

/* TODO Resolve external dependency signatures */
uint32 sub_80027DF8(void);
void sub_800C83C4(void);
uint32 sub_800CD734(uint32 object);

uint32 sub_800E90D4(uint32 parent, uint32 output);
sint32 sub_800E95D4(sint32 light, uint32 descriptor);
sint32 sub_800E9B44(sint32 mode);
void sub_800E9BC4(uint32 descriptor);

uint32 sub_800C973C(uint32 enabled, sint32 elapsed)
{
    FUNCTION_MARKER(0x800C973C, "SCUS_942.40");
    uint8 paused = r_u8(0x8012D69E) & 2;
    uint16 initial_views = r_u16(0x8011644C);
    uint8 frame = enabled;
    uint8 timeout = initial_views >= 3 ? r_u8(0x8012D97A) & 1 : 0;
    uint32 actor = frame ? r_u32(0x8012D734) : 0;
    uint32 node, item, source, destination, words[8], axis, group;
    uint32 first, second, limit, value, view, matrix[8], packet, descriptor;
    sint32 view_index, selected, available, count, deadline, stamp;
    if (r_u8(0x80116924) != timeout && initial_views >= 3)
    {
        first = r_u32(0x801164A4);
        second = r_u32(0x801168BC);
        limit = r_u32(timeout ? 0x8013D5FC : 0x8013D5D4);
        first += timeout ? 0 - (uint32)8188 : 8188;
        second += timeout ? 0 - (uint32)8188 : 8188;
        w_u32(0x801168BC, second);
        w_u32(0x801164A4, first);
        if (second + first >= limit)
            sub_800DDC34(1, 0, 0x800138A4, timeout ? 1378 : 1384);
        w_u8(0x80116924, timeout);
        sub_800E5000(0);
    }
    value = r_u32(0x80116598);
    w_u32(0x80116448, elapsed);
    w_u32(0x80116908, 0);
    w_u8(0x80116A28, 0);
    w_u32(0x8011649C, 0);
    w_u8(0x80116A90, frame);
    w_u32(0x80116594, value);
    if (actor)
    {
        VECTOR direction, constant;
        constant.vx = r_u32(0x800138B0);
        constant.vy = r_u32(0x800138B4);
        constant.vz = r_u32(0x800138B8);
        (void)r_u32(0x800138BC);
        direction.vx = r_s16(r_u32(actor + 12) + 4);
        direction.vy = r_s16(r_u32(actor + 12) + 10);
        direction.vz = r_s16(r_u32(actor + 12) + 16);
        direction.vy = 0;
        OuterProduct12(&direction, &constant, (VECTOR *)psx_addr(0x8013C628, 12));
        sub_800E95D4(0, 0x8010E00C);
        sub_800E95D4(1, 0x8013C628);
        sub_800E95D4(2, 0x8010E00C);
    }
    if (!paused)
    {
        sub_800C8BB0(frame);
        paused = r_u8(0x8012D69E) & 2;
    }
    sub_800E9F74(r_u32(0x801168B8 + 4 * (uint32)r_s16(0x80116460)));
    if (!paused)
    {
        node = r_u32(0x80116464);
        w_u32(0x80116A58, 0);
        w_u16(0x80116974, 65535);
        while (node)
        {
            sint32 x, z;
            uint16 angle;
            uint32 index;
            item = r_u32(node);
            x = r_s16(r_u32(item + 8) + 4);
            (void)r_s16(r_u32(item + 8) + 10);
            z = r_s16(r_u32(item + 8) + 16);
            if (r_u32(item + 4) & 1)
            {
                index = r_u32(0x80116A58);
                x = -x;
                z = -z;
                w_u16(0x80116974, index);
            }
            angle = sub_800EC124(z, x);
            index = r_u32(0x80116A58);
            destination = 0x8012FD08 + 16 * index;
            value = r_u32(r_u32(item + 8) + 20);
            w_u32(destination, value);
            value = r_u32(r_u32(item + 8) + 24);
            w_u32(0x80116A58, index + 1);
            w_u32(destination + 4, value);
            value = r_u32(r_u32(item + 8) + 28);
            second = r_u32(destination + 4);
            w_u32(destination + 4, 0 - second);
            w_u32(destination + 8, value);
            first = angle;
            if (r_u32(item + 28) == 255)
                first |= 0x80000000;
            w_u32(destination + 12, first);
            node = r_u32(node + 8);
        }
        if (r_u32(0x8011647C) && frame)
            sub_800C83C4();
        if (r_u32(0x801164F8))
        {
            for (group = 0; group < 8; group += 2)
            {
                first = r_u32(0x80130EE0 + 4 * group);
                second = r_u32(0x80130EE4 + 4 * group);
                w_u32(0x801311F0 + 4 * group, first);
                w_u32(0x801311F4 + 4 * group, second);
            }
            w_u32(0x801164F8, 0);
            sub_800E90D4(0, 0x8013C5D8);
            w_u32(0x80131210, 0x8013C5D8);
        }
    }
    for (view_index = (sint32)r_u16(0x8011644C) - 1; view_index >= 0; --view_index)
    {
        view = 0x8012D698 + 244 * (uint32)view_index;
        if (view_index && (r_u16(view + 6) & 1))
        {
            destination = r_u32(view);
            source = r_u32(0x8012D698);
            for (group = 0; group < 8; group += 4)
            {
                for (axis = 0; axis < 4; ++axis)
                    words[axis] = r_u32(source + 4 * (group + axis));
                for (axis = 0; axis < 4; ++axis)
                    w_u32(destination + 4 * (group + axis), words[axis]);
            }
        }
        if (r_s32(view + 20) > 0)
        {
            w_u32(view + 140, r_u32(0x8012D724));
            w_u32(view + 144, r_u32(0x8012D728));
            w_u32(view + 152, r_u32(0x8012D730));
        }
        first = r_u8(view + 9);
        selected = (sint16)(uint16)(r_u16(0x80116460) + 2 * first);
        value = r_u32(0x8013D560 + 20 * (uint32)selected);
        w_u16(0x80116462, selected);
        if (!value)
            continue;
        w_u16(0x8011644E, view_index);
        if (!paused)
        {
            node = r_u32(0x80116464);
            while (node)
            {
                item = r_u32(node);
                source = r_u32(item + 8);
                for (axis = 0; axis < 8; ++axis)
                    matrix[axis] = r_u32(source + 4 * axis);
                if (r_u32(item + 4) & 1)
                {
                    matrix[0] = (matrix[0] & 0xFFFF0000) | ((0 - matrix[0]) & 65535);
                    matrix[1] = (matrix[1] & 65535) | ((uint32)(uint16)(0 - (matrix[1] >> 16)) << 16);
                    matrix[3] = (matrix[3] & 0xFFFF0000) | ((0 - matrix[3]) & 65535);
                    matrix[1] = (matrix[1] & 0xFFFF0000) | ((0 - matrix[1]) & 65535);
                    matrix[2] = (matrix[2] & 65535) | ((uint32)(uint16)(0 - (matrix[2] >> 16)) << 16);
                    matrix[4] = (matrix[4] & 0xFFFF0000) | ((0 - matrix[4]) & 65535);
                }
                w_u32(0x8013C5D8, 0);
                for (axis = 0; axis < 8; ++axis)
                    w_u32(0x8013C5DC + 4 * axis, matrix[axis]);
                sub_800E9F84(0x801311F0);
                for (group = 0; group < 8; group += 3)
                {
                    count = group == 6 ? 2 : 3;
                    for (axis = 0; axis < (uint32)count; ++axis)
                        words[axis] = r_u32(0x80130CD8 + 4 * (group + axis));
                    for (axis = 0; axis < (uint32)count; ++axis)
                        w_u32(item + 32 + 4 * (group + axis), words[axis]);
                }
                node = r_u32(node + 8);
            }
        }
        if (paused && (view != 0x8012D78C || !(r_u16(0x8012D792) & 4)))
            continue;
        if (r_u16(view + 6) & 1)
            sub_800E9C44(0, 0, 0x8013D560 + 20 * (uint32)r_s16(0x80116462));
        if (r_s32(view + 20) >= 0)
        {
            sub_800E95B4(r_u16(view + 4));
            source = r_u32(view);
            w_u32(view + 24, 0);
            for (group = 0; group < 8; group += 4)
            {
                for (axis = 0; axis < 4; ++axis)
                    words[axis] = r_u32(source + 4 * (group + axis));
                for (axis = 0; axis < 4; ++axis)
                    w_u32(view + 28 + 4 * (group + axis), words[axis]);
            }
            sub_800E9F84(view + 104);
            if (r_u32(0x80116464) || r_s32(0x80116470) > 0 || (r_u16(view + 6) & 16))
            {
                for (group = 0; group < 8; group += 2)
                {
                    first = r_u32(0x80130CD8 + 4 * group);
                    second = r_u32(0x80130CDC + 4 * group);
                    w_u32(0x8013C688 + 4 * group, first);
                    w_u32(0x8013C68C + 4 * group, second);
                }
            }
            w_u32(0x80116450, r_u32(0x80116458));
            sub_800E9B44(1);
            sub_800E9BC4(0x8012D77C);
        }
        first = r_u8(view + 224);
        second = r_u8(view + 225);
        value = r_u8(view + 226);
        sub_800D1910(first << 4, second << 4, value << 4);
        if (r_u16(view + 6) & 1)
            sub_800C84F4((sint32)view, (sint8)frame);
    }
    selected = r_s16(0x80116460);
    packet = 0x8012CD10 + 20 * (uint32)selected;
    first = r_u32(0x801168B8 + 4 * (uint32)selected);
    second = r_u32(0x801164A4);
    value = r_u32(0x8012C8A0);
    available = first + second - value;
    sub_800E9C44(0, 0, packet);
    if (r_s32(0x80116448) < 8 || available >= 101)
        sub_800C8EE8(packet);
    if (!paused && r_u8(0x8011646E) && r_u8(0x80116A90) && available >= 5201)
    {
        uint32 alternate = r_u8(0x8012D69E) & 16;
        if (alternate)
        {
            descriptor = r_u32(0x80116A78);
            second = r_u32(descriptor + 40);
        }
        if (!alternate || !second)
        {
            second = r_u32(r_u32(0x80116A78) + 36);
            descriptor = r_u32(0x80116A78);
        }
        first = r_u32(descriptor + 28);
        value = r_u32(descriptor + 20);
        sub_800C9140(first, second, value, 0, packet, 0);
        descriptor = r_u32(0x80116A78);
        if (r_u32(descriptor + 44) && r_u8(0x8011645C))
        {
            w_u8(0x8011645C, 0);
            if (alternate)
                second = r_u32(descriptor + 48);
            if (!alternate || !second)
                second = r_u32(r_u32(0x80116A78) + 44);
            selected = r_s16(0x80116462);
            descriptor = r_u32(0x80116A78);
            first = r_u32(descriptor + 32);
            sub_800C9140(first, second, 4, 2047, 0x8013D560 + 20 * (uint32)selected, 1);
            sub_800CD6D8(0x80135DB8);
            sub_800CD710(0x80135DB8, r_u32(0x8012D698), 0);
            value = randPSX();
            sub_800CD724(0x80135DB8, value % 30 + 60, 31, 31);
            sub_800CD734(0x80135DB8);
            value = randPSX();
            sub_800C8A9C(0x800C9714, value % 2 + 2, 0);
        }
    }
    count = r_s32(0x80116448);
    if (count != 0x7FFFFFFF)
    {
        sub_800C964C();
        count = r_s32(0x80116448);
    }
    if (count < 60)
    {
        count = r_s16(0x80116968);
        w_u16(0x80116498, count >= 10000 ? 9999 : count);
    }
    else
    {
        selected = r_s16(0x80116460);
        first = r_u32(0x8012C8A0);
        second = r_u32(0x801168B8 + 4 * (uint32)selected);
        w_u16(0x80116498, (sint32)(first - second) / 40);
    }
    first = r_u16(0x80116460);
    second = r_u16(0x8011645E);
    w_u16(0x8011645E, first);
    w_u16(0x80116460, second);
    if (!paused && r_u32(0x8013D560))
    {
        sub_800E3F54(1);
        sub_800E5000(0);
        if (r_u16(0x8012D69E) & 16)
        {
            uint32 trail;
            for (trail = 1; trail < 4; ++trail)
            {
                sint32 index = (sint32)(r_u32(0x80116538) + trail) % 5;
                uint32 record = 0x8012DFD8 + 68 * (uint32)index;
                uint32 active = r_u32(record + 64);
                uint32 current = r_u32(record + 4);
                uint32 boundary;
                if (!active || !current)
                    continue;
                limit = r_u32(record + 8);
                if (current == limit)
                    continue;
                boundary = r_u32(record + 16);
                if ((sint32)current >= (sint32)limit)
                    continue;
                do
                {
                    uint32 depth;
                    if (current == boundary)
                        boundary = r_u32(record + 16);
                    depth = r_u32(current + 20) - 8 * trail;
                    if (depth < 4)
                        depth = 4;
                    w_u32(current + 4, r_u32(0x8010E194 + 4 * trail));
                    if ((sint32)depth < 8189)
                    {
                        selected = r_s16(0x8011645E);
                        first = r_u32(0x8013D564 + 20 * (uint32)selected);
                        sub_800E7F54(first + (depth & 0xFFFFFFFC), current);
                    }
                    limit = r_u32(record + 8);
                    current += 24;
                } while ((sint32)current < (sint32)limit);
            }
        }
    }
    if (paused)
    {
        actor = r_u32(0x8012D734);
        if (actor)
        {
            w_u32(actor + 40, 0);
            actor = r_u32(0x8012D734);
            value = r_u8(actor + 10);
            w_u8(actor + 10, value & 253);
        }
        sub_800E5000(0);
        sub_800E3F54(0);
        sub_800D769C();
        return 1;
    }
    if (r_u8(0x80116A90))
    {
        do
        {
            stamp = sub_800E3F54(-1);
            if (frame)
            {
                count = r_s16(0x80116484);
                deadline = r_u32(0x801164FC) + (uint32)count;
            }
            else
                deadline = r_u32(0x801164FC) + 2;
        } while (stamp < deadline);
    }
    else
        sub_800E3F54(2);
    w_u32(0x801164FC, sub_800E3F54(-1));
    if (timeout)
    {
        count = r_s16(0x80116498);
        selected = r_s16(0x80116968);
    }
    if (timeout && count >= selected)
    {
        sub_80027DF8();
        w_u16(0x8012D97A, r_u16(0x8012D97A) & 65534);
        sub_800E5000(0);
    }
    else
        sub_800D769C();
    value = r_u32(0x80116488);
    w_u32(0x80116488, value + 1);
    return 0;
}

static uint32 sf_triangle_signed_add(uint32 left, uint32 right, uint32 site)
{
    sint64 sum = (sint64)(sint32)left + (sint32)right;
    if (sum < (-2147483647 - 1) || sum > 2147483647)
        xport_mips_overflow_exception(site);
    return (uint32)sum;
}

static void sf_triangle_load_position(uint32 value, uint32 shift, uint32 index)
{
    if (shift == 3u)
    {
        sf_gte_write_data(index * 2u, r_u32(value));
        sf_gte_write_data(index * 2u + 1u, r_u32(value + 4u));
    }
    else
    {
        uint32 x = (uint32)((sint32)(value << 22) >> 22) & 0xffffu;
        uint32 y = (uint32)((sint32)(value << 12) >> 6) & 0xffff0000u;
        sf_gte_write_data(index * 2u, x | y);
        sf_gte_write_data(index * 2u + 1u, (uint32)((sint32)value >> 20));
    }
}

sint32 sub_800CF0E4(uint32 geometry, uint32 object_flags, uint32 ordering, sint32 render_flags)
{
    FUNCTION_MARKER(0x800CF0E4, "SCUS_942.40");
    // original sha256: ba469508bfae6f48c5c856130d169f57889d9a03f0d16c90b2306b51806b9937
    uint32 limit = r_u32(0x801164A0);
    uint32 minimum = r_u32(0x80116518);
    uint32 packet, remaining, positions, normals, polygon, shift, indices;
    uint32 next_vertex[3];
    uint32 i;
    limit = sf_triangle_signed_add(limit, 0xffffffe2, 0x800CF120);
    w_u32(0x1F800010, limit);
    w_u32(0x1F800014, minimum);
    packet = r_u32(0x8012C8A0);
    remaining = r_u16(geometry + 4);
    positions = r_u16(geometry + 6);
    normals = r_u16(geometry + 8);
    positions = sf_triangle_signed_add(positions, geometry, 0x800CF150);
    normals = sf_triangle_signed_add(normals, geometry, 0x800CF154);
    polygon = geometry + 24;
    indices = r_u32(polygon + 8);
    shift = (sint32)indices < 0 ? 2 : 3;
    for (i = 0; i < 3; ++i)
        next_vertex[i] = positions + (((indices >> (8 * i)) & 255) << shift);
    if (shift != 3)
        for (i = 0; i < 3; ++i)
            next_vertex[i] = r_u32(next_vertex[i]);
    for (;;)
    {
        uint32 color, flags = (uint32)render_flags, depth, texture, uv, bucket;
        sint32 facing;
        int exhausted = 0;
        for (i = 0; i < 3; ++i)
            sf_triangle_load_position(next_vertex[i], shift, i);
        sf_gte_execute(0x280030);
        indices = r_u32(polygon + 24);
        color = xport_gte_read_control(13) ? 0x34ffffff : 0x3400ff00;
        for (i = 0; i < 3; ++i)
            next_vertex[i] = positions + (((indices >> (8 * i)) & 255) << shift);
        if (shift != 3)
            for (i = 0; i < 3; ++i)
                next_vertex[i] = r_u32(next_vertex[i]);
        indices = r_u32(polygon + 8);
        depth = sf_gte_read_data(16);
        depth = sf_triangle_signed_add(depth, sf_gte_read_data(17), 0x800CF2C8);
        depth = sf_triangle_signed_add(depth, sf_gte_read_data(18), 0x800CF2D4) >> 2;
        sf_gte_execute(0x1400006);
        if (((indices >> 24) & 127) == 1 && (object_flags & 128))
            goto next_polygon;
        if (((indices >> 24) & 127) == 0)
        {
            if (!(object_flags & 16))
                goto next_polygon;
            flags = 0x80000000;
        }
        facing = (sint32)sf_gte_read_data(24);
        if (facing < 0)
            goto next_polygon;
        w_u32(packet + 20, sf_gte_read_data(13));
        w_u32(packet + 32, sf_gte_read_data(14));
        w_u32(packet + 8, sf_gte_read_data(12));
        texture = r_u32(polygon);
        if (((uint32)render_flags & 32) || (sint32)texture < 0)
            color |= 0x02000000;
        if ((sint32)flags >= 0)
        {
            uint32 normal_indices = r_u32(polygon + 12);
            for (i = 0; i < 3; ++i)
            {
                uint32 normal = r_u32(normals + (((normal_indices >> (8 * i)) & 255) << shift));
                uint32 x = (uint32)((sint32)((normal & 255) << 24) >> 18) & 0xffff;
                uint32 y = (uint32)((sint32)((normal & 0xff00) << 16) >> 2);
                sf_gte_write_data(i * 2, x | y);
                sf_gte_write_data(i * 2 + 1, (uint32)((sint32)(normal << 8) >> 18));
            }
            sf_gte_write_data(6, color);
            sf_gte_write_data(8, 0);
            sf_gte_execute(0xF80416);
        }
        else
        {
            sf_gte_write_data(20, color);
            sf_gte_write_data(21, color);
            sf_gte_write_data(22, color);
            texture = (texture & 0xff9fffff) | 0x00200000;
        }
        uv = r_u32(polygon + 4);
        w_u32(packet + 12, (texture & 0xffff) | ((((texture >> 24) & 127) + 480) << 22) | 0x00300000);
        texture = (uv & 0xffff) | (texture & 0x00ff0000);
        if (((texture >> 16) & 15) < 6)
            texture = sf_triangle_signed_add(texture, 0x00060000, 0x800CF4C0);
        w_u32(packet + 24, texture);
        w_u32(packet + 36, uv >> 16);
        bucket = (depth & 0xfffc) + ordering;
        minimum = r_u32(0x1F800014);
        if ((sint32)bucket < (sint32)minimum)
            bucket = minimum;
        w_u32(packet, r_u32(bucket));
        w_u8(packet + 3, 9);
        w_u32(bucket, packet);
        w_u8(bucket + 3, 0);
        w_u32(packet + 4, sf_gte_read_data(20));
        w_u32(packet + 16, sf_gte_read_data(21));
        w_u32(packet + 28, sf_gte_read_data(22));
        packet += 40;
        exhausted = (sint32)r_u32(0x1F800010) < (sint32)packet;
    next_polygon:
        remaining -= 1;
        if (exhausted)
        {
            w_u32(0x8011649C, 1);
            break;
        }
        polygon += 16;
        if ((sint32)remaining <= 0)
            break;
    }
    w_u32(0x8012C8A0, packet);
    return 0;
}

static void sf_event_restore_prepare_native(uint32 callback, uint32 slot, uint8 storage[4])
{
    if (callback == 0x8002AB2Cu)
    {
        sub_8002AB2C(callback);
        return;
    }
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Missing native restore prehook adapter %08X (slot %08X, storage %p)\n", callback, slot, (void *)storage));
    abort();
}

static uint32 sf_event_send_values(uint32 a1, uint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11, sint32 a12, uint8 *restore)
{
    uint32 count, slot, callback, table, arguments[5], i;
    uint32 owner_record, model_index, model_record;

    SF_LOCAL_EVENT event;

    a1 &= 255u;
    a2 &= 255u;
    if (!a1)
    {
        return 0;
    }
    count = r_u32(0x80116C68u);
    if ((sint32)count >= 100)
        return count << 3;
    slot = 0x80116C6Cu + count * 28u;
    arguments[0] = slot;
    arguments[1] = (uint32)a9;
    arguments[2] = (uint32)a10;
    arguments[3] = (uint32)a11;
    arguments[4] = (uint32)a12;
    if (a3 == 65535)
    {
        table = 0x80102AE4u + 12u * a1;
        callback = r_u32(table);
        if (callback)
        {
            callback = r_u32(table);
            if (restore)
                sf_event_restore_prepare_native(callback, slot, restore);
            else
                sf_draft_call(callback, 5, arguments);
        }
    }
    else if (a3 == 65534)
    {
        table = r_u32(0x80130C8Cu) + 12u * a1 + 8u;
        callback = r_u32(table);
        if (callback)
        {
            callback = r_u32(table);
            if (restore)
                sf_event_restore_prepare_native(callback, slot, restore);
            else
                sf_draft_call(callback, 5, arguments);
        }
    }
    if (a2 == 5)
    {
        if (a4 == 65535)
        {
            w_u32(slot + 12u, (uint32)a9);
            callback = r_u32(0x80102AE0u + 12u * a1);
            if (callback == 0x80016CE4u)
                return sub_80016CE4(callback);
            return sf_draft_call(callback, 1, arguments);
        }
        if (a4 == 65534)
        {
            callback = r_u32(r_u32(0x80130C8Cu) + 12u * a1 + 4u);
            if (callback == 0x80016CE4u)
                return sub_80016CE4(callback);
            return sf_draft_call(callback, 1, arguments);
        }
        if (a4 == 65533)
        {
            event.kind = a1;
            event.mode = a2;
            event.subject = a3;
            event.owner = a4;
            callback = r_u32(r_u32(0x80130C8Cu) + 12u * a1 + 4u);
            event.payload[0] = 0;
            event.payload[1] = 0;
            event.payload[2] = 0;
            event.payload[3] = 0;
            return sf_event_local_restore_dispatch_native(callback, &event, restore);
        }
        if (a4 == 666)
            table = 0x8010330Cu;
        else
        {
            owner_record = r_u32(0x80115CCCu) + 76u * (uint32)a4;
            model_index = r_u32(owner_record);
            model_record = r_u32(0x80116B98u) + 20u * model_index;
            table = 0x801028A4u + 4u * (uint32)r_s16(model_record);
        }
        callback = r_u32(table);
        event.kind = a1;
        event.mode = a2;
        event.subject = a3;
        event.owner = a4;
        event.payload[0] = a9;
        event.payload[1] = a10;
        event.payload[2] = a11;
        event.payload[3] = a12;
        if (callback)
        {
            return sf_event_local_restore_dispatch_native(callback, &event, restore);
        }
        return a2;
    }
    count = r_u32(0x80116C68u);
    for (i = 0; (sint32)i < (sint32)count; ++i)
    {
        uint32 existing = 0x80116C6Cu + 28u * i;
        if (r_u16(existing) == a1 && r_u32(existing + 4u) == (uint32)a3 && r_u32(existing + 8u) == (uint32)a4 && a4 != 65534)
            return (uint32)a4;
    }
    w_u16(slot, (uint16)a1);
    w_u16(slot + 2u, (uint16)a2);
    w_u32(slot + 4u, (uint32)a3);
    w_u32(slot + 8u, (uint32)a4);
    w_u32(slot + 12u, (uint32)a9);
    count = r_u32(0x80116C68u) + 1u;
    w_u32(0x80116C68u, count);
    return count;
}

uint32 sub_80015364(uint32 a1, uint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11, sint32 a12)
{
    FUNCTION_MARKER(0x80015364, "SCUS_942.40");
    return sf_event_send_values(a1, a2, a3, a4, a9, a10, a11, a12, NULL);
}

void sf_restore_empty_event_native(sint32 actor, uint8 empty[4])
{
    sf_event_send_values(42, 5, 65534, actor, 0, 0, 0, 0, empty);
}

static uint32 sf_text_update_values(uint16 item, uint32 text, const char *native_text)
{
    uint32 object = sub_80083584(item);
    uint32 glyphs = 0;
    uint32 checksum = 0;
    uint32 packet;
    uint32 expiry;
    uint32 frame;
    uint32 x;
    uint32 y;
    uint32 initial_x;
    uint32 length;
    uint16 count;
    if (!object)
        return 0xFFFF;
    expiry = r_u32(object + 8);
    frame = r_u32(0x801169A4);
    if (frame >= expiry)
        return 0xFFFF;
    packet = r_u32(object);
    if (!packet)
        return 0xFFFF;
    x = r_s16(packet + 4);
    y = r_s16(packet + 6);
    length = native_text ? (uint32)strlen(native_text) : (uint32)sub_800EC8A4(text);
    initial_x = x;
    if ((sint32)length > 0)
    {
        uint32 cursor = text;
        do
        {
            uint32 character = (native_text ? (uint8)native_text[cursor] : r_u8(cursor));
            checksum += character;
            if (character == 32)
                x += 4;
            else if (character == 9)
                x += 25;
            else if (character == 10)
            {
                uint32 height = r_u16(packet + 10);
                x = initial_x;
                y += height;
            }
            else
            {
                uint32 glyph = (native_text ? (uint8)native_text[cursor] : r_u8(cursor));
                w_u16(packet + 4, x);
                w_u16(packet + 6, y);
                if (glyph == 37)
                {
                    uint32 advance;
                    uint32 selector;
                    ++cursor;
                    advance = native_text ? sf_text_icon_native(native_text + cursor, packet) : sub_8008798C(cursor, packet);
                    selector = (native_text ? (uint8)native_text[cursor] : r_u8(cursor));
                    x += advance;
                    if (selector == 108 || selector - 114 < 2)
                        ++cursor;
                }
                else
                {
                    uint32 flags = r_u8(object + 20);
                    uint32 advance = (uint8)sub_800876F0(glyph, packet, flags >> 7);
                    x += advance;
                }
                ++glyphs;
                packet += 44;
            }
            ++cursor;
        } while ((sint32)cursor < (sint32)(text + length));
    }
    count = r_u16(object + 12);
    if ((sint32)glyphs < count)
    {
        do
        {
            uint32 ordering = r_u32(0x80116964);
            sub_800C7B68(ordering, packet);
            count = r_u16(object + 12) - 1;
            w_u16(object + 12, count);
            packet += 44;
        } while ((sint32)glyphs < count);
    }
    count = r_u16(object + 12);
    if (count < (sint32)glyphs)
    {
        do
        {
            uint32 base = r_u32(object);
            uint32 tag;
            packet = base + 44 * count;
            tag = r_u32(packet + 40);
            if (!tag)
            {
                uint32 ordering = r_u32(0x80116964);
                tag = sub_800DE5E0(ordering + 144, packet);
                w_u32(packet + 40, tag);
            }
            count = r_u16(object + 12);
            if (count)
            {
                uint32 red = r_u8(packet - 24);
                uint32 green = r_u8(packet - 23);
                uint32 blue = r_u8(packet - 22);
                w_u8(packet + 20, red);
                w_u8(packet + 21, green);
                w_u8(packet + 22, blue);
            }
            else
            {
                uint32 color = r_u8(object + 16);
                w_u8(packet + 20, color);
                color = r_u8(object + 17);
                w_u8(packet + 21, color);
                color = r_u8(object + 18);
                w_u8(packet + 22, color);
            }
            w_u16(packet + 28, 0x1000);
            w_u16(packet + 30, 0x1000);
            count = r_u16(object + 12) + 1;
            w_u16(object + 12, count);
        } while (count < (sint32)glyphs);
    }
    sub_800835C8((sint32)object);
    w_u8(object + 21, checksum);
    return ((checksum & 0xFF) << 8) | (uint8)item;
}

uint32 sub_80086EA0(uint16 item, uint32 text)
{
    FUNCTION_MARKER(0x80086EA0, "SCUS_942.40");
    return sf_text_update_values(item, text, NULL);
}

uint32 sf_text_update_native(uint16 handle, const char *text)
{
    if (!text)
        abort();
    return sf_text_update_values(handle, 0, text);
}

uint32 sub_800CB000(sint32 bytes)
{
    FUNCTION_MARKER(0x800CB000, "SCUS_942.40");
    sint32 objects = r_s16(0x80116942);
    w_u32(0x801164B0, 0);
    uint32 used = (uint32)(objects + 4) * 36;
    uint32 allocation = sub_800DE414(used);
    uint32 count = r_u16(0x8011644C);
    w_u32(0x800D304C, allocation);
    uint32 index = 0;
    uint32 view = 0x8012D698;
    if (count)
    {
        do
        {
            if (index == count - 1)
                used += sub_800CFC08();
            used += sub_800CAED0(view, 0);
            count = r_u16(0x8011644C);
            ++index;
            view += 244;
        } while (index < count);
    }
    uint32 remaining = (uint32)bytes - used - 2048;
    sint32 half = (sint32)remaining >> 1;
    uint32 block_size = (uint32)half & 0xFFFFFFF8;
    sint32 capacity = half / 40;
    w_u32(0x801164A4, block_size);
    w_u8(0x80116924, 1);
    w_u32(0x801164A8, block_size);
    allocation = sub_800DE414(block_size);
    block_size = r_u32(0x801164A4);
    w_u32(0x801168BC, allocation);
    allocation = sub_800DE414(block_size);
    w_u32(0x801168B8, allocation);
    w_u16(0x80116968, capacity);
    return capacity;
}

sint32 sub_800CD90C(uint32 callback)
{
    FUNCTION_MARKER(0x800CD90C, "SCUS_942.40");
    uint32 changed = 0;
    for (uint32 index = 0; index < 3; ++index)
    {
        uint32 rectangle = r_u32(0x8012D6A4 + 244 * index);
        if (callback)
        {
            sint32 height = r_s16(rectangle + 6);
            if (height >= 161)
            {
                changed = 1;
                uint16 y = r_u16(rectangle + 2);
                w_u16(rectangle + 6, height - 4);
                w_u16(rectangle + 2, y + 2);
            }
        }
        else
        {
            sint32 height = r_s16(rectangle + 6);
            uint16 raw_height = r_u16(rectangle + 6);
            if (height >= 161)
            {
                do
                {
                    w_u16(rectangle + 6, raw_height - 4);
                    raw_height = r_u16(rectangle + 6);
                    uint16 y = r_u16(rectangle + 2);
                    height = r_s16(rectangle + 6);
                    w_u16(rectangle + 2, y + 2);
                } while (height >= 161);
            }
        }
    }
    if (!callback)
        return 0;
    if (changed)
        return sub_800C8A9C(0x800CD90C, 2, callback);
    return sf_draft_call(callback, 0, NULL);
}

uint32 sub_800212E4(uint32 callback)
{
    FUNCTION_MARKER(0x800212E4, "SCUS_942.40");
    uint32 result = r_u32(0x801169E0);
    if (!result)
    {
        uint32 phase = r_u32(0x80116984);
        result = 9;
        if (phase && phase != 9)
        {
            if (callback)
                return sf_scene_callback_native(callback);
            return result;
        }
    }
    return sub_80016834(0x800212E4, 1, callback, result);
}

uint32 sub_80086018(uint16 item)
{
    FUNCTION_MARKER(0x80086018, "SCUS_942.40");
    uint32 object = sub_80083584(item);
    if (!object)
        return 0;
    sub_80086050(object);
    return sub_800834D8();
}
