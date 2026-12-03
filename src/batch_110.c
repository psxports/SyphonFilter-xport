#include "batch.h"

sint32 sub_80055ACC(uint32 effect)
{
    uint32 particle, value, angle, step, x, dx, z, dz, y, velocity;
    uint32 point[3], projected[3];
    sint32 current, next, previous = 0, trig, acceleration, depth, floor, result;
    FUNCTION_MARKER(0x80055ACCu, "SCUS_942.40");
    current = r_s16(effect + 30u);
    while (current >= 0)
    {
        particle = 0x80137740u + 104u * (uint32)current;
        value = r_u16(particle + 36u);
        next = r_s16(particle + 38u);
        value -= 1u;
        w_u16(particle + 36u, (uint16)value);
        if (!(uint16)value)
            goto remove_particle;
        angle = r_u16(particle + 98u);
        step = r_u16(particle + 100u);
        angle += step;
        w_u16(particle + 98u, (uint16)angle);
        trig = rcos((sint16)angle);
        x = r_u32(particle);
        point[0] = x + (uint32)(trig >> 10);
        point[1] = r_u32(particle + 4u);
        trig = rsin(r_s16(particle + 98u));
        z = r_u32(particle + 8u);
        point[2] = z + (uint32)(trig >> 10);
        angle = r_u16(particle + 98u);
        step = r_u16(particle + 100u);
        w_u16(particle + 98u, (uint16)(angle + step));
        sf_project_world_guest_native(particle, projected);
        if ((sint32)projected[2] <= 0)
            goto remove_particle;
        w_u32(particle + 60u, (uint16)projected[0] - (projected[1] << 16));
        sf_project_world_native(point, projected);
        if ((sint32)projected[2] <= 0)
            goto remove_particle;
        w_u32(particle + 56u, (uint16)projected[0] - (projected[1] << 16));
        depth = (sint32)projected[2];
        value = (uint32)(depth >> 2) - (uint32)(depth >> 4);
        value += (uint32)r_s8(effect + 38u) - 16u;
        w_u32(particle + 44u, (sint32)value < 0 ? 0u : value);
        x = r_u32(particle); dx = r_u32(particle + 16u); dz = r_u32(particle + 24u);
        w_u32(particle, x + dx);
        acceleration = r_s16(effect + 26u);
        z = r_u32(particle + 8u);
        velocity = r_u32(particle + 20u);
        w_u32(particle + 8u, z + dz);
        y = r_u32(particle + 4u);
        velocity += (uint32)acceleration;
        w_u32(particle + 20u, velocity);
        w_u32(particle + 4u, y + (uint32)((sint32)velocity >> 12));
        floor = r_s16(effect + 28u);
        y = r_u32(particle + 4u);
        if ((sint32)y < floor)
        {
            sub_8004BEDC((sint32)effect, (sint32)particle, previous, current);
            w_u32(0x801166F4u, particle);
        }
        else
            previous = current;
        current = next;
        continue;
remove_particle:
        sub_8004BEDC((sint32)effect, (sint32)particle, previous, current);
        current = next;
    }
    result = r_s16(effect + 30u);
    if (result < 0)
        w_u32(0x801166E0u, 0u);
    return result;
}
