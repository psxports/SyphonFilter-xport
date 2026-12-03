#include "batch.h"

uint32 sub_800246C0(uint32 entity, uint32 kind)
{
    FUNCTION_MARKER(0x800246C0u, "SCUS_942.40");
    uint32 request[4];
    uint32 state;
    uint32 latch;
    uint32 scale;
    uint32 result = 4096u;
    request[0] = r_u32(0x80010B44u);
    request[1] = r_u32(0x80010B48u);
    request[2] = r_u32(0x80010B4Cu);
    request[3] = r_u32(0x80010B50u);
    latch = r_u32(0x80115E2Cu);
    state = r_u32(r_u32(entity + 12u) + 416u);
    if (state)
        w_u8(state + 28u, 1u);
    if (kind == 6u || kind == 7u)
    {
        if (state && (kind == 6u || (r_u32(r_u32(entity + 16u)) & 0x100000u)))
        {
            w_u8(state + 29u, 0u);
            w_u8(state + 30u, 0u);
            w_u8(state + 31u, 0u);
        }
    }
    else if (kind == 24u)
    {
        uint32 body;
        uint32 shape;
        uint32 position[4];
        uint32 shifted[4];
        uint32 axis[4];
        uint32 offset[4];
        uint32 correction[3];
        uint32 point;
        uint32 direction;
        uint32 negative_x;
        uint32 negative_z;
        uint32 left;
        uint32 right;
        uint32 numerator_left;
        uint32 numerator_right;
        uint32 determinant;
        if (state)
        {
            uint32 address = state + 32u;
            uint32 count = (address & 3u) + 1u;
            uint32 index;
            /* preserve the high partial store before the low partial store */
            for (index = 0u; index < count; ++index)
                w_u8((address & ~3u) + index, (uint8)(latch >> (8u * (4u - count + index))));
            address = state + 29u;
            count = 4u - (address & 3u);
            for (index = 0u; index < count; ++index)
                w_u8(address + index, (uint8)(latch >> (8u * index)));
        }
        sub_8006BC98(0, 38u, (sint32)entity, 0u);
        body = r_u32(entity + 12u);
        shape = r_u32(body + 408u);
        position[0] = r_u32(body);
        position[1] = r_u32(body + 4u);
        position[2] = r_u32(body + 8u);
        position[3] = r_u32(body + 12u);
        shifted[0] = position[0];
        shifted[1] = position[1];
        shifted[2] = position[2];
        shifted[3] = position[3];
        axis[0] = r_u32(shape + 156u);
        axis[1] = r_u32(shape + 160u);
        axis[2] = r_u32(shape + 164u);
        axis[3] = r_u32(shape + 168u);
        offset[0] = r_u32(0x80010B44u);
        offset[1] = r_u32(0x80010B48u);
        offset[2] = r_u32(0x80010B4Cu);
        offset[3] = r_u32(0x80010B50u);
        point = r_u32(r_u32(entity + 12u) + 408u) + 124u;
        direction = r_u32(r_u32(entity + 12u) + 408u) + 140u;
        sf_axis_limits_native(entity, 48, 4, offset, point, direction, NULL, NULL, correction);
        shifted[0] += correction[0];
        shifted[2] += correction[2];
        shifted[1] += correction[1];
        left = r_u32(shape + 148u);
        negative_x = 0u - axis[0];
        left *= negative_x;
        right = r_u32(shape + 140u);
        negative_z = 0u - axis[2];
        right *= negative_z;
        numerator_left = (shifted[2] - r_u32(shape + 132u)) * negative_x;
        numerator_right = (shifted[0] - r_u32(shape + 124u)) * negative_z;
        determinant = left - right;
        if (determinant)
        {
            sint32 ratio = sub_800C6D90((sint32)(numerator_left - numerator_right), (sint32)determinant);
            uint32 height = (uint32)sub_800C6D4C(r_s32(shape + 144u), ratio);
            sint32 axis_x = r_s32(shape + 140u);
            uint32 product_x;
            uint32 product_z;
            uint32 cross_x;
            uint32 cross_z;
            uint32 height_delta;
            uint32 duration_bits;
            sint32 duration;
            uint32 delta_x;
            uint32 delta_z;
            uint32 velocity_x;
            uint32 velocity_y;
            uint32 velocity_z;
            height += r_u32(shape + 128u);
            product_x = (uint32)sub_800C6D4C(axis_x, ratio);
            (void)r_u32(shape + 144u);
            product_z = (uint32)sub_800C6D4C(r_s32(shape + 148u), ratio);
            cross_x = product_x + r_u32(shape + 124u);
            cross_z = product_z + r_u32(shape + 132u);
            height_delta = height - r_u32(r_u32(entity + 12u) + 272u) - 165u;
            if ((sint32)height_delta < 0)
                height_delta = 0u;
            duration_bits = SquareRoot12((sint32)(84144u * height_delta + 27008u)) - 10518u;
            duration = (sint32)(duration_bits + (duration_bits >> 31)) >> 1;
            if (duration < 0)
                duration = 0;
            delta_x = position[0] - cross_x;
            delta_z = position[2] - cross_z;
            velocity_x = (uint32)sub_800C6D4C(r_s32(shape + 156u), 8);
            velocity_y = r_u32(shape + 160u);
            velocity_z = (uint32)sub_800C6D4C(r_s32(shape + 164u), 8);
            velocity_x -= delta_x;
            velocity_z -= delta_z;
            request[0] = (uint32)sub_800C6D90((sint32)((0u - 14462u) * velocity_x), duration);
            request[2] = (uint32)sub_800C6D90((sint32)((0u - 14462u) * velocity_z), duration);
            request[1] = velocity_y - (uint32)duration;
            w_u8(state + 28u, 0u);
        }
    }
    scale = r_u32(r_u32(entity + 12u) + 260u);
    if (scale != 4096u)
    {
        request[0] = (uint32)sub_800C6D4C((sint32)request[0], (sint32)scale);
        request[1] = (uint32)sub_800C6D4C((sint32)request[1], (sint32)scale);
        request[2] = (uint32)sub_800C6D4C((sint32)request[2], (sint32)scale);
        result = request[2];
    }
    if (state)
    {
        result = request[0];
        w_u32(state + 12u, request[0]);
        w_u32(state + 16u, request[1]);
        w_u32(state + 20u, request[2]);
        w_u32(state + 24u, request[3]);
    }
    else if (entity)
    {
        uint32 body = r_u32(entity + 12u);
        if (body)
        {
            uint32 shape = r_u32(body + 408u);
            if (shape)
            {
                w_u32(shape + 172u, 0u - request[2]);
                result = 0u - request[1];
                w_u32(shape + 176u, result);
            }
        }
    }
    return result;
}
