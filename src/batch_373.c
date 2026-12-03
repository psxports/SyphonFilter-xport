#include "batch.h"

static sint32 sf_planar_distance_components(uint32 first_x, uint32 second_x, uint32 first_z, uint32 second_z)
{
    sint32 dx = (sint32)(first_x - second_x);
    sint32 dz, sum, difference, half, quarter;
    if (dx < 0)
        dx = (sint32)(second_x - first_x);
    dz = (sint32)(first_z - second_z);
    if (dz < 0)
        dz = (sint32)(second_z - first_z);
    sum = (sint32)((uint32)dx + (uint32)dz);
    difference = (sint32)((uint32)dx - (uint32)dz);
    half = sum >> 1;
    quarter = sum >> 2;
    if (difference < 0)
        difference = (sint32)((uint32)dz - (uint32)dx);
    if (difference < half)
        sum = (sint32)((uint32)sum - (uint32)quarter);
    else if ((sint32)((uint32)half + (uint32)quarter) >= difference)
        sum = (sint32)((uint32)sum - (uint32)(sum >> 3));
    return sum;
}

sint32 sub_80016B14(uint32 first, uint32 second)
{
    uint32 first_x, second_x, first_z, second_z;
    FUNCTION_MARKER(0x80016B14, "SCUS_942.40");
    first_x = r_u32(first);
    second_x = r_u32(second);
    first_z = r_u32(first + 8);
    second_z = r_u32(second + 8);
    return sf_planar_distance_components(first_x, second_x, first_z, second_z);
}

sint32 sf_planar_distance_value_native(const uint32 first[3], const uint32 second[3])
{
    uint32 first_x = first[0];
    uint32 second_x = second[0];
    uint32 first_z = first[2];
    uint32 second_z = second[2];
    return sf_planar_distance_components(first_x, second_x, first_z, second_z);
}

sint32 sf_planar_distance_value_native_guest(const uint32 first[3], uint32 second)
{
    uint32 first_x = first[0];
    uint32 second_x = r_u32(second);
    uint32 first_z = first[2];
    uint32 second_z = r_u32(second + 8);
    return sf_planar_distance_components(first_x, second_x, first_z, second_z);
}

uint32 sub_80017FFC(void)
{
    FUNCTION_MARKER(0x80017FFC, "SCUS_942.40");
    return r_u32(0x80116AF4);
}

uint32 sub_800208A4(uint32 slot, uint32 payload)
{
    uint32 first, second, third, fourth;
    FUNCTION_MARKER(0x800208A4, "SCUS_942.40");
    first = r_u32(payload);
    second = r_u32(payload + 4);
    third = r_u32(payload + 8);
    fourth = r_u32(payload + 12);
    w_u32(slot + 12, first);
    w_u32(slot + 16, second);
    w_u32(slot + 20, third);
    w_u32(slot + 24, fourth);
    return first;
}

void sub_800208CC(uint32 slot)
{
    FUNCTION_MARKER(0x800208CC, "SCUS_942.40");
    w_u32(slot + 4, 0);
}

void sub_8005653C(uint8 flag)
{
    FUNCTION_MARKER(0x8005653C, "SCUS_942.40");
    w_u8(0x80116ACE, flag);
}

void sub_8005A67C(uint32 enabled)
{
    FUNCTION_MARKER(0x8005A67C, "SCUS_942.40");
    w_u32(0x80115FEC, enabled);
}

uint32 sub_80066768(sint32 identity)
{
    sint32 slot = -1;
    uint32 actor, index;
    FUNCTION_MARKER(0x80066768, "SCUS_942.40");
    actor = r_u32(r_u32(0x80115CCC) + 76u * (uint32)identity + 52);
    for (index = 0; index < 6; ++index)
    {
        if (r_s32(0x8012F120 + 4u * index) < 0)
        {
            slot = index;
            break;
        }
    }
    w_u32(0x8012F120 + 4u * (uint32)slot, identity);
    w_u32(actor + 20, 0x8011CF28 + 216u * (uint32)slot);
    w_u32(actor + 12, 0x8011D438 + 424u * (uint32)slot);
    return slot;
}

uint32 sub_80066A74(sint16 object_index)
{
    uint32 objects, row, definition;
    sint32 kind;
    FUNCTION_MARKER(0x80066A74, "SCUS_942.40");
    objects = r_u32(0x80115CCC);
    row = objects + 76u * (uint32)(sint32)object_index;
    if (object_index == 666)
        kind = 666;
    else
    {
        definition = r_u32(row);
        kind = r_s16(r_u32(0x80116B98) + 20u * definition);
    }
    if (r_u8(0x801167C0) != 0)
        return 53;
    if (kind == 53 || kind == 76)
    {
        w_u8(0x801167C0, 1);
        return 1;
    }
    return 76;
}

void sub_800923E8(uint32 deadline)
{
    FUNCTION_MARKER(0x800923E8, "SCUS_942.40");
    w_u32(0x8012194C, deadline);
}

uint32 sub_800934DC(void)
{
    uint32 state;
    sint32 level;
    FUNCTION_MARKER(0x800934DC, "SCUS_942.40");
    state = r_u32(0x801217BC);
    level = r_s16(0x80130C88);
    if ((sint32)((state >> 18) & 31) < level)
        w_u32(0x801217BC, (state & 0xFF83FFFF) | ((uint32)level & 31) << 18);
    return (r_u32(0x801217BC) >> 18) & 31;
}

void sub_800D0D9C(uint32 model)
{
    FUNCTION_MARKER(0x800D0D9C, "SCUS_942.40");
    w_u32(0x80116524, model);
}
