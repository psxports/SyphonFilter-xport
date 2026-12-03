#include "psx.h"
#include "xport.h"
#include "batch.h"

sint32 sub_80027584(uint32 actor, uint32 target, sint32 reach, sint32 jitter, uint32 point)
{
    FUNCTION_MARKER(0x80027584, "SCUS_942.40");
    uint32 position[4], destination[4], velocity[4], base[4];
    uint32 reset[2] = {0, 0};
    uint32 owner_address = 0x801169D8;
    uint32 owner, model, body, camera, camera_object, player, scaled, axis;
    sint32 identity, direction[3], tilt, yaw, result, random;
    SVECTOR rotation;
    MATRIX matrix;

    identity = r_s16(actor + 2);
    player = r_u32(0x80116AB0);
    if ((uint32)identity != player)
        owner_address = 0x801169DC;
    model = r_u32(r_u32(r_u32(actor + 8) + 24) + 32);
    owner = r_u32(owner_address);
    position[0] = r_u32(model + 20);
    position[1] = r_u32(r_u32(r_u32(r_u32(actor + 8) + 24) + 32) + 24);
    position[2] = r_u32(r_u32(r_u32(r_u32(actor + 8) + 24) + 32) + 28);
    position[1] = 0 - position[1];
    // define only the originally unproduced publication words
    position[3] = 0;
    velocity[3] = 0;
    if (target || point)
    {
        if (point)
        {
            destination[0] = r_u32(point);
            destination[1] = r_u32(point + 4);
            destination[2] = r_u32(point + 8);
        }
        else
        {
            body = r_u32(target + 12);
            model = body ? body + 0x10C : 0;
            for (axis = 0; axis < 4; ++axis)
                destination[axis] = r_u32(model + axis * 4);
            if (jitter)
            {
                // shared randPSX yields 0..32767, excluding signed division overflow
                random = randPSX();
                destination[0] += (uint32)(random % jitter) - (uint32)(jitter >> 1);
                random = randPSX();
                destination[2] += (uint32)(random % jitter) - (uint32)(jitter >> 1);
            }
        }
        sf_ballistic_vector_native(position, destination, reach, -1024, velocity);
    }
    else
    {
        if (r_u32(r_u32(actor + 16)) & 0x02000000)
        {
            direction[0] = r_s16(r_u32(r_u32(r_u32(actor + 8) + 24)) + 4);
            direction[1] = r_s16(r_u32(r_u32(r_u32(actor + 8) + 24)) + 10);
            direction[2] = r_s16(r_u32(r_u32(r_u32(actor + 8) + 24)) + 16);
            direction[0] = -direction[0];
            direction[2] = -direction[2];
        }
        else
        {
            direction[0] = r_s16(r_u32(r_u32(actor + 8) + 12) + 4);
            direction[1] = r_s16(r_u32(r_u32(actor + 8) + 12) + 10);
            direction[2] = r_s16(r_u32(r_u32(actor + 8) + 12) + 16);
            direction[1] = -direction[1];
        }
        yaw = ratan2(direction[0], direction[2]);
        scaled = (uint32)reach << 10;
        if ((sint32)scaled < 0)
            tilt = (sint32)(0 - (uint32)((sint32)(0 - scaled) >> 12));
        else
            tilt = (sint32)scaled >> 12;
        rotation.vx = (sint16)tilt;
        rotation.vy = (sint16)yaw;
        rotation.vz = 0;
        rotation.pad = 0;
        RotMatrixYXZ(&rotation, &matrix);
        matrix.m[0][1] = (sint16)(0 - (uint16)matrix.m[0][1]);
        matrix.m[1][0] = (sint16)(0 - (uint16)matrix.m[1][0]);
        matrix.m[1][2] = (sint16)(0 - (uint16)matrix.m[1][2]);
        matrix.m[2][1] = (sint16)(0 - (uint16)matrix.m[2][1]);
        direction[0] = matrix.m[0][2];
        direction[1] = matrix.m[1][2];
        direction[2] = matrix.m[2][2];
        velocity[0] = sub_800C6D4C(direction[0], 0x40000);
        velocity[1] = sub_800C6D4C(direction[1], 0x40000);
        velocity[2] = sub_800C6D4C(direction[2], 0x40000);
        body = r_u32(actor + 12);
        for (axis = 0; axis < 4; ++axis)
            base[axis] = r_u32(body + 32 + axis * 4);
        for (axis = 0; axis < 3; ++axis)
            velocity[axis] += base[axis];
    }
    sf_actor_reset_native(owner, reset);
    body = r_u32(owner + 12);
    for (axis = 0; axis < 4; ++axis)
        w_u32(body + 64 + axis * 4, position[axis]);
    body = r_u32(owner + 12);
    for (axis = 0; axis < 4; ++axis)
        w_u32(body + 96 + axis * 4, velocity[axis]);
    sub_800489F8(owner);
    camera = r_u32(0x80115D84);
    model = r_u32(owner + 8);
    camera_object = r_u32(camera);
    w_u8(owner + 1, 0);
    sub_800C818C(camera_object, model);
    result = sub_800C8A9C(0x80026808, 1, owner);
    w_u8(owner, 0);
    return result;
}
