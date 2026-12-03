#include "game_draft.h"
#include "batch.h"

static sint32 sub_80146A08(uint32 count, uint32 completed, uint32 format, uint32 unit)
{
    uint32 detail, current_completed, current_count;
    FUNCTION_MARKER(0x80146A08, "FULL.PARK.OVL");
    detail = r_u32(completed == count - 1u ? 0x80148BD0u : 0x80148BCCu);
    current_completed = r_u8(0x80149E08);
    current_count = r_u8(0x80149E04);
    return sub_8008BAB8(0x80149DA0, format, unit, detail, current_completed, current_count);
}

static uint32 sub_80146A6C(uint32 controller)
{
    uint32 flags, resource, object, node, record, types, type_index, actor;
    uint16 node_flags, identity;
    FUNCTION_MARKER(0x80146A6C, "FULL.PARK.OVL");
    if (controller != 0)
    {
        flags = r_u32(controller + 32) & 2;
        if (flags != 0)
            return flags;
    }
    resource = r_u32(0x80115D84);
    object = r_u32(resource);
    node = r_u32(object + 140);
    while (node != 0)
    {
        object = r_u32(node);
        node_flags = r_u16(object + 20);
        identity = node_flags & 0x3FF;
        if ((node_flags & 0x2000) != 0 && identity != 666)
        {
            record = r_u32(0x80115CCC) + 76u * identity;
            type_index = r_u32(record);
            types = r_u32(0x80116B98);
            if (r_s16(types + 20u * type_index) == 46)
            {
                actor = r_u32(record + 52);
                if ((r_u8(actor + 1) & 0x80) == 0)
                {
                    object = r_u32(actor + 24);
                    if (r_s16(object + 8) > 0)
                        sub_80091C14(actor);
                }
            }
        }
        node = r_u32(node + 8);
    }
    return sub_80091B9C(2, 63, 0);
}

static uint32 sub_80146A64(void)
{
    FUNCTION_MARKER(0x80146A64, "FULL.PARK.OVL");
    return sub_80146A6C(r_u32(0x8011699C));
}

static uint32 sub_80146B94(sint16 identity, sint16 context)
{
    uint32 result, record, type_index, types, controller;
    FUNCTION_MARKER(0x80146B94, "FULL.PARK.OVL");
    result = r_u32(0x80116AB0);
    if ((uint32)(sint32)context != result)
        return result;
    if (identity != 666)
    {
        record = r_u32(0x80115CCC) + 76u * (uint32)(sint32)identity;
        type_index = r_u32(record);
        types = r_u32(0x80116B98);
        if (r_s16(types + 20u * type_index) == 4)
        {
            result = r_u8(0x80149E10);
            if (result != 0)
                return result;
            controller = r_u32(0x8011699C);
            if (controller != 0)
            {
                result = r_u32(controller + 16) & 4;
                if (result != 0)
                    return result;
            }
            w_u8(0x80149E10, 1);
            return sub_8006C620(71, 0, 1);
        }
    }
    sub_80066A74(identity);
    return sub_80091AEC(identity);
}

static uint32 sub_80146CC8(uint32 actor)
{
    FUNCTION_MARKER(0x80146CC8, "FULL.PARK.OVL");
    w_u8(actor + 35, r_u8(actor + 35) | 8);
    return sub_80017C24(1);
}

uint32 sub_80146CC0(void)
{
    FUNCTION_MARKER(0x80146CC0, "FULL.PARK.OVL");
    return sub_80146CC8(r_u32(0x80149E00));
}

const SF_PARK_BATCH_254 sf_park_batch_254 =
{
    sub_80146A08,
    sub_80146A64,
    sub_80146A6C,
    sub_80146B94,
    sub_80146CC0,
    sub_80146CC8
};
