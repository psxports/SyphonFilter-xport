#include "game_draft.h"
#include "batch.h"

static sint32 sf_subway3_path_position_core(uint32 output, uint32 *native_output)
{
    uint32 actor = r_u32(0x80148B7Cu);
    uint32 state = r_u32(actor + 28u);
    sint32 identity = r_s16(actor + 2u);
    sint32 index = r_u8(state + 67u);
    uint32 auxiliary;
    uint32 vertices;
    uint32 success = sf_path_record_native(identity, &auxiliary, &vertices);
    if (!success)
    {
        /* authorized repair: reject an unproduced required path pointer */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF SUBWAY3 80147E60: invalid path identity %d\n", identity));
        abort();
    }
    sint32 next = r_s8(vertices + 12u * (uint32)index + 8u);
    if (next != -1)
        index = next;
    uint32 point = vertices + 12u * (uint32)index;
    sint32 x = r_s16(point);
    if (native_output)
        native_output[0] = (uint32)x;
    else
        w_u32(output, (uint32)x);
    sint32 y = r_s16(point + 2u);
    if (native_output)
        native_output[1] = (uint32)y;
    else
        w_u32(output + 4u, (uint32)y);
    sint32 z = r_s16(point + 4u);
    if (native_output)
        native_output[2] = (uint32)z;
    else
        w_u32(output + 8u, (uint32)z);
    return z;
}

/* original: FULL.SUBWAY3.OVL 80147E60..80147F08, complete MIPS and pseudocode */
static sint32 sub_80147E60(uint32 output)
{
    FUNCTION_MARKER(0x80147E60u, "FULL.SUBWAY3.OVL");
    return sf_subway3_path_position_core(output, NULL);
}

sint32 sf_subway3_path_position_native(uint32 output[3])
{
    return sf_subway3_path_position_core(0u, output);
}

static uint32 sf_subway3_group_near_core(uint32 group, uint32 position, const uint32 *native_position)
{
    uint32 count = r_u8(0x80148CCCu + group);
    uint32 identity = r_u16(0x80148CB4u + 10u * group + 2u * count - 2u);
    uint32 table = r_u32(0x80115CCCu);
    uint32 actor = r_u32(table + 76u * identity + 52u);
    uint32 origin[3];
    origin[0] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 20u);
    uint32 y = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
    origin[2] = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 28u);
    origin[1] = 0u - y;
    uint32 path[3];
    sf_subway3_path_position_native(path);
    uint32 center_x = r_u32(0x80148B0Cu);
    uint32 axis_x = r_u32(0x80148B6Cu);
    uint32 product_x = (path[0] - center_x) * axis_x;
    uint32 center_z = r_u32(0x80148B14u);
    uint32 axis_z = r_u32(0x80148B74u);
    uint32 dot = product_x + (path[2] - center_z) * axis_z;
    uint32 negative = dot >> 31;
    if ((!group && negative) || (group == 1u && !negative))
        return 0u;
    uint32 current = r_u32(0x80148B7Cu);
    if (actor != sf_subway3_batch_76.sub_80146C50(group, current))
        return 1u;
    uint32 distance;
    if (native_position)
        sf_vector_flat_length_native(origin, native_position, &distance);
    else
    {
        /* the reviewed planar helper reads x and z only */
        uint32 target[3];
        target[0] = r_u32(position);
        target[2] = r_u32(position + 8u);
        sf_vector_flat_length_native(origin, target, &distance);
    }
    return (sint32)distance < 320;
}

/* original: FULL.SUBWAY3.OVL 80147F08..801480AC, complete MIPS and pseudocode */
static uint32 sub_80147F08(uint32 group, uint32 position)
{
    FUNCTION_MARKER(0x80147F08u, "FULL.SUBWAY3.OVL");
    return sf_subway3_group_near_core(group, position, NULL);
}

uint32 sf_subway3_group_near_native(uint32 group, const uint32 position[3])
{
    return sf_subway3_group_near_core(group, 0u, position);
}

const SF_SUBWAY3_PATH_327 sf_subway3_path_327 = {sub_80147E60, sub_80147F08};
