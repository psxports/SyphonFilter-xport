#include "batch.h"

uint32 sf_subway_80147F5C(uint32 actor, sint16 context)
{
    FUNCTION_MARKER(0x80147F5C, "FULL.SUBWAY.OVL");
    uint32 result = r_u8(actor) & 0x80;
    uint32 source[3], position[3], scene, resource, transform, node;
    if (result != 0)
        return result;
    source[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
    source[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
    transform = r_u32(r_u32(actor + 8) + 12);
    resource = r_u32(0x80115D84);
    source[2] = r_u32(transform + 28);
    source[1] = 0 - source[1];
    if (!sf_model_object_native(resource, &scene))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: SUBWAY nearby query requires a scene resource\n"));
        abort();
    }
    result = scene;
    for (node = r_u32(scene + 140); node; node = r_u32(node + 8))
    {
        uint32 object = r_u32(node);
        uint16 attributes = r_u16(object + 20);
        uint32 matrix = r_u32(object + 12);
        uint32 identity = attributes & 0x3FF;
        result = object;
        if (attributes & 0x2000)
        {
            sint16 source_identity = r_s16(actor + 2);
            result = 666;
            if (source_identity != identity)
            {
                result = identity << 2;
                if (identity != 666)
                {
                    uint32 row = r_u32(0x80115CCC) + 76 * identity;
                    uint32 type = r_u32(row);
                    uint32 types = r_u32(0x80116B98);
                    result = 77;
                    if (r_s16(types + 20 * type) == 77)
                    {
                        uint32 candidate = r_u32(row + 52);
                        sint16 health = r_s16(r_u32(candidate + 24) + 8);
                        result = (uint32)(sint32)health;
                        if (health > 0)
                        {
                            uint32 distance;
                            position[0] = r_u32(matrix + 20);
                            position[1] = r_u32(matrix + 24);
                            position[2] = r_u32(matrix + 28);
                            position[1] = 0 - position[1];
                            sf_spatial_distance_native(position, source, &distance);
                            result = (sint32)distance < 32;
                            if (result != 0)
                            {
                                uint8 flags = r_u8(candidate);
                                result = flags & 0x80;
                                if (result == 0)
                                {
                                    uint32 descriptor = r_u32(candidate + 24);
                                    w_u8(candidate, flags | 0x80);
                                    health = r_s16(descriptor + 8);
                                    sub_80069CB0(-1, context, identity, health, 15);
                                    result = r_u8(candidate + 35) | 2;
                                    w_u8(candidate + 35, result);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

const SF_SUBWAY_PENDING sf_subway_pending = {sf_subway_80147F5C};
