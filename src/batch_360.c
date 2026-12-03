#include "batch.h"

static uint32 sf_projectile_fixed(uint32 value)
{
    if ((sint32)value < 0)
        return 0 - (uint32)((sint32)(0 - value) >> 12);
    return (uint32)((sint32)value >> 12);
}

static uint32 sf_projectile_metric(const uint32 vector[3])
{
    uint32 x = vector[0], y = vector[1], z = vector[2], swap;
    if ((sint32)x < 0) x = 0 - x;
    if ((sint32)y < 0) y = 0 - y;
    if ((sint32)z < 0) z = 0 - z;
    if ((sint32)x < (sint32)y) { swap = x; x = y; y = swap; }
    if ((sint32)x < (sint32)z) { swap = x; x = z; z = swap; }
    return x + (uint32)((sint32)(y + z) >> 2);
}

static void sf_projectile_body_add(uint32 actor, uint32 offset, uint32 value)
{
    uint32 body = r_u32(actor + 12);
    uint32 previous = r_u32(body + offset);
    w_u32(body + offset, previous + value);
}

sint32 sub_80026808(uint32 actor)
{
    uint32 camera, body, position[4], velocity[4], predicted[3], endpoint[4];
    uint32 point[4], normal[3], total[3], projection[3], tangent[3];
    uint32 age, kind, axis, owner, other, first, second, dot, damping, ratio, scale;
    sint32 direction[3], identity;
    sint16 source, victim;
    uint8 status;
    FUNCTION_MARKER(0x80026808, "SCUS_942.40");
    camera = r_u32(0x80115D84);
    body = r_u32(actor + 12);
    camera = r_u32(camera);
    for (axis = 0; axis < 4; ++axis)
        position[axis] = r_u32(body + 4 * axis);
    age = r_u8(actor + 1);
    kind = r_u32(actor + 4);
    w_u8(actor + 1, age + 1);
    if (age >= 61)
    {
        sub_800C8218(camera, r_u32(actor + 8));
        body = r_u32(actor + 12);
        owner = r_u32(0x801169D8);
        for (axis = 0; axis < 4; ++axis)
            position[axis] = r_u32(body + 4 * axis);
        if (actor == owner)
            identity = (sint32)r_u32(0x80116AB0);
        else
            identity = r_s16(0x80116B02);
        if (kind == 20)
            sf_persistent_explosion_native(identity, position, 1);
        else
            sf_explosion_native(identity, position, 1);
        sub_80048A70(actor);
        w_u8(actor, 1);
        return 1;
    }
    body = r_u32(actor + 12);
    for (axis = 0; axis < 4; ++axis)
        velocity[axis] = r_u32(body + 80 + 4 * axis);
    for (axis = 0; axis < 3; ++axis)
    {
        predicted[axis] = position[axis] + sf_projectile_fixed(velocity[axis]);
        direction[axis] = (sint32)velocity[axis];
    }
    sf_vector_normalize_native(direction);
    for (axis = 0; axis < 3; ++axis)
        endpoint[axis] = predicted[axis] + sf_projectile_fixed(19 * (uint32)direction[axis]);
    endpoint[3] = 0;
    sf_projectile_collision_native(position, endpoint, actor, &status, point, normal);
    if (position[0] == endpoint[0] && position[1] == endpoint[1] && position[2] == endpoint[2])
        goto finish;
    if (r_u32(0x80116B84))
    {
        owner = r_u32(0x8013C5B8);
        source = r_s16(0x80116AB0);
        victim = r_s16(owner + 2);
        sub_80069CB0(source, source, victim, 100, 0);
        goto finish;
    }
    if (status)
        goto finish;
    owner = r_u32(0x80130F10);
    other = 0;
    identity = -1;
    if (owner && r_u32(owner + 8) == 1)
        identity = r_u16(r_u32(owner + 72) + 20) & 0x3FF;
    if (identity >= 0)
        other = r_u32(r_u32(0x80115CCC) + 76 * (uint32)identity + 52);
    if (other && (uint32)r_u8(other + 34) - 1 < 2
        && r_s16(r_u32(other + 24) + 8) != -1)
        goto finish;
    sub_800591FC(actor != r_u32(0x801169D8));
    for (axis = 0; axis < 3; ++axis)
        tangent[axis] = (point[axis] - predicted[axis]) << 12;
    for (axis = 0; axis < 3; ++axis)
        sf_projectile_body_add(actor, 80 + 4 * axis, tangent[axis]);
    for (axis = 0; axis < 3; ++axis)
        tangent[axis] = normal[axis] << 4;
    for (axis = 0; axis < 3; ++axis)
        sf_projectile_body_add(actor, 80 + 4 * axis, tangent[axis]);
    for (axis = 0; axis < 3; ++axis)
    {
        body = r_u32(actor + 12);
        first = r_u32(body + 96 + 4 * axis);
        second = r_u32(body + 112 + 4 * axis);
        total[axis] = first + second;
    }
    dot = (uint32)sub_800C6D4C((sint32)total[0], (sint32)normal[0]);
    dot += (uint32)sub_800C6D4C((sint32)total[1], (sint32)normal[1]);
    dot += (uint32)sub_800C6D4C((sint32)total[2], (sint32)normal[2]);
    for (axis = 0; axis < 3; ++axis)
        projection[axis] = (uint32)sub_800C6D4C((sint32)normal[axis], (sint32)dot);
    for (axis = 0; axis < 3; ++axis)
        tangent[axis] = total[axis] - projection[axis];
    body = r_u32(actor + 12);
    damping = r_u32(body + 308);
    first = sf_projectile_metric(projection);
    second = sf_projectile_metric(total);
    ratio = (uint32)sub_800C6D90((sint32)first, (sint32)(second + 1));
    scale = 0 - sf_projectile_fixed(damping * ratio);
    for (axis = 0; axis < 3; ++axis)
        tangent[axis] = (uint32)sub_800C6D4C((sint32)tangent[axis], (sint32)scale);
    for (axis = 0; axis < 3; ++axis)
        sf_projectile_body_add(actor, 112 + 4 * axis, tangent[axis]);
    body = r_u32(actor + 12);
    scale = 0 - r_u32(body + 304) - 4096;
    for (axis = 0; axis < 3; ++axis)
        projection[axis] = (uint32)sub_800C6D4C((sint32)projection[axis], (sint32)scale);
    for (axis = 0; axis < 3; ++axis)
        sf_projectile_body_add(actor, 112 + 4 * axis, projection[axis]);
    if (projection[0] + 52416 > 0x19980 || projection[1] + 52416 > 0x19980
        || projection[2] + 52416 > 0x19980)
        sub_8006BC98(1, 11, (sint32)actor, 0);
    if (kind == 20)
        w_u8(actor + 1, 61);
finish:
    sf_projectile_trail_native(position);
    return sub_800C8A9C(0x80026808, 1, actor);
}
