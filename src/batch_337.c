#include "batch.h"

void sub_8006F288(uint32 actor, uint32 request)
{
    uint32 pose, property, plane, role, table, model, value, other, index;
    uint32 basis[4], position[3], origin[3], axis[4], intersection[4], products[3];
    uint32 transform[9] = {0}; /* sf-animation-plane-private-initialization repair */
    uint32 negative_x, negative_z, first, second, numerator, denominator, y;
    sint32 normal[3], ratio;
    volatile uint32 unused_axis_word;
    FUNCTION_MARKER(0x8006F288, "SCUS_942.40");
    if (!request || !actor)
        return;
    pose = r_u32(actor + 12);
    if (!pose)
        return;
    property = r_u32(pose + 408);
    role = r_u32(request + 104);
    plane = property + 124;
    basis[3] = 0; /* sf-animation-plane-private-initialization repair */
    if (role)
    {
        if (role == 1)
        {
            basis[0] = 0 - r_u32(property + 156);
            basis[1] = 0 - r_u32(property + 160);
            basis[2] = 0 - r_u32(property + 164);
        }
        else
        {
            for (index = 0; index < 4; ++index)
                basis[index] = r_u32(property + 156 + 4 * index);
        }
    }
    if (r_u8(request + 100) == 1 && !r_u8(request + 40))
    {
        table = r_u32(actor + 8);
        index = r_u32(request + 60);
        table = r_u32(table + 24);
        value = r_u32(request + 8);
        model = r_u32(table + 4 * index);
        if (!value && !r_u32(request + 12) && !r_u32(request + 16))
        {
            position[0] = r_u32(model + 20);
            value = r_u32(model + 24);
            position[2] = r_u32(model + 28);
            position[1] = 0 - value;
        }
        else
            sf_transform_position_guest_native(request + 8, model, 0, position);
        if (r_u32(request + 104))
        {
            origin[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
            value = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
            origin[2] = r_u32(r_u32(r_u32(actor + 8) + 12) + 28);
            origin[1] = 0 - value;
            sf_local_transform_set_position_native(transform, 0, origin);
            sf_local_transform_set_direction_native(transform, 0, basis, 0);
            value = r_u32(r_u32(actor + 8) + 12);
            sf_transform_position_native(0, value, position, position);
            sf_transform_position_local_native(transform, position, position);
        }
        for (index = 0; index < 4; ++index)
            axis[index] = r_u32(plane + 32 + 4 * index);
        negative_x = 0 - axis[0];
        first = negative_x * r_u32(plane + 24);
        negative_z = 0 - axis[2];
        second = negative_z * r_u32(plane + 16);
        value = r_u32(plane + 8);
        numerator = (position[2] - value) * negative_x;
        value = r_u32(plane);
        numerator -= (position[0] - value) * negative_z;
        denominator = first - second;
        if (denominator)
        {
            ratio = sub_800C6D90((sint32)numerator, (sint32)denominator);
            value = r_u32(plane + 20);
            y = sub_800C6D4C((sint32)value, ratio);
            value = r_u32(plane + 16);
            other = r_u32(plane + 4);
            y += other;
            intersection[0] = sub_800C6D4C((sint32)value, ratio);
            unused_axis_word = r_u32(plane + 20);
            value = r_u32(plane + 24);
            intersection[2] = sub_800C6D4C((sint32)value, ratio);
            intersection[0] += r_u32(plane);
            intersection[2] += r_u32(plane + 8);
            intersection[1] = y + r_u32(request + 88);
            intersection[3] = 0; /* sf-animation-plane-private-initialization repair */
            if (r_u32(request + 84) || r_u32(request + 92))
            {
                normal[0] = r_s32(plane + 16);
                normal[1] = r_s32(plane + 20);
                normal[2] = r_s32(plane + 24);
                unused_axis_word = r_u32(plane + 28);
                normal[1] = 0;
                sf_vector_normalize_native(normal);
                for (index = 0; index < 3; ++index)
                {
                    value = r_u32(request + 84);
                    products[index] = sub_800C6D4C(normal[index], (sint32)value);
                }
                for (index = 0; index < 3; ++index)
                    intersection[index] += products[index];
                if (r_u32(request + 92))
                {
                    value = r_u32(request + 92);
                    products[0] = sub_800C6D4C((sint32)(0 - (uint32)normal[2]), (sint32)value);
                    value = r_u32(request + 92);
                    products[1] = sub_800C6D4C(0, (sint32)value);
                    value = r_u32(request + 92);
                    products[2] = sub_800C6D4C(normal[0], (sint32)value);
                    for (index = 0; index < 3; ++index)
                        intersection[index] += products[index];
                }
            }
            for (index = 0; index < 4; ++index)
                w_u32(request + 44 + 4 * index, intersection[index]);
            w_u8(request + 40, 1);
            value = r_u32(model + 20);
            w_u32(request + 64, value);
            value = r_u32(model + 24);
            w_u32(request + 68, value);
            value = r_u32(request + 68);
            other = r_u32(model + 28);
            w_u32(request + 72, other);
            w_u32(request + 68, 0 - value);
        }
    }
    if (r_u32(request + 104))
    {
        pose = r_u32(actor + 12);
        if (pose)
        {
            property = r_u32(pose + 408);
            if (property)
                for (index = 0; index < 4; ++index)
                    w_u32(property + 44 + 4 * index, basis[index]);
        }
    }
}
