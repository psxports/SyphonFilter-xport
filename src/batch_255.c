#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146DAC(uint32 identity, sint16 context)
{
    sint16 identity_index;
    sint32 kind, linked_index;
    uint32 objects, record, type_index, types, actor, controller, flags, result;
    FUNCTION_MARKER(0x80146DAC, "FULL.PARK.OVL");
    identity_index = identity;
    if (identity_index == 666)
        kind = 666;
    else
    {
        objects = r_u32(0x80115CCC);
        type_index = r_u32(objects + 76u * (uint32)(sint32)identity_index);
        types = r_u32(0x80116B98);
        kind = r_s16(types + 20u * type_index);
    }
    if (kind == 1)
    {
        if (r_u8(0x80116960) != 0)
            return identity << 16;
        if (identity_index == r_s16(0x80116AAE))
        {
            sub_8006C9D4(-1, 74);
            sub_8008BBCC();
            return sub_80017C24(3);
        }
        actor = r_u32(0x80149E00);
        linked_index = r_s16(actor + 2);
        if (identity_index != linked_index)
            return linked_index;
        return sf_park_batch_59.sub_80146CF4();
    }
    if (kind == 53)
    {
        if (r_u8(0x80116960) != 0)
            return identity << 16;
        objects = r_u32(0x80115CCC);
        record = objects + 76u * (uint32)(sint32)identity_index;
        linked_index = r_s32(record + 48);
        if (linked_index != -1 && linked_index != 666)
        {
            type_index = r_u32(objects + 76u * (uint32)linked_index);
            types = r_u32(0x80116B98);
            if (r_s16(types + 20u * type_index) == 46)
                return sub_80066B08(identity_index, context, linked_index, 0, 0);
        }
        result = r_u8(0x80149E14);
        if (result != 0)
            return 1;
        w_u8(0x80149E14, 1);
        return sub_80017970(1, 66, 1);
    }
    if (kind == 46)
    {
        controller = r_u32(0x8011699C);
        if (controller != 0)
        {
            flags = r_u32(controller + 32);
            result = flags & 4;
            /* the bit2 branch returns the bit4 delay-slot result */
            if ((flags & 2) != 0 || result != 0)
                return result;
        }
        objects = r_u32(0x80115CCC);
        actor = r_u32(objects + 76u * (uint32)(sint32)identity_index + 52);
        result = r_u8(actor + 1) & 0x80;
        if (result != 0)
            return result;
        sub_8004027C(0);
        return sub_80091B9C(1, 107, 0);
    }
    if (kind != 4)
        return 4;
    controller = r_u32(0x8011699C);
    if (controller != 0)
    {
        result = r_u32(controller + 16) & 4;
        if (result != 0)
            return result;
        result = r_u32(controller + 32) & 8;
        if (result != 0)
            return result;
    }
    sub_8006C9D4(-1, 72);
    sub_8008BBCC();
    return sub_80017970(3, -1, 0);
}

static uint32 sub_80147094(uint32 pending)
{
    uint32 controller, flags;
    FUNCTION_MARKER(0x80147094, "FULL.PARK.OVL");
    if (pending == 0)
    {
        controller = r_u32(0x8011699C);
        if (controller != 0)
        {
            flags = r_u32(controller + 16);
            if ((flags & 1) != 0 && (flags & 2) != 0 && (flags & 8) != 0)
            {
                sub_8006C620(75, 0, 1);
                return 1;
            }
        }
    }
    sub_80017BB0();
    return 0;
}

static uint32 sub_8014708C(void)
{
    FUNCTION_MARKER(0x8014708C, "FULL.PARK.OVL");
    return sub_80147094(r_u8(0x80116B24));
}

static uint32 sub_80147178(uint32 identity, uint32 pending)
{
    sint16 identity_index;
    sint32 actor_index;
    uint32 actor;
    FUNCTION_MARKER(0x80147178, "FULL.PARK.OVL");
    if (pending != 0)
        return pending;
    actor = r_u32(0x80149E00);
    identity_index = identity;
    actor_index = r_s16(actor + 2);
    if (identity_index != actor_index)
        return actor_index;
    sub_80066F40(0);
    actor = r_u32(0x80149E00);
    return sub_80056F0C(r_s16(actor + 2));
}

static uint32 sub_80147170(uint32 identity)
{
    FUNCTION_MARKER(0x80147170, "FULL.PARK.OVL");
    return sub_80147178(identity, r_u8(0x80149E14));
}

static uint32 sub_801471D0(sint16 identity, sint16 context)
{
    uint32 found_actor, objects, type_index, types, count, controller;
    uint32 current_count, total, result, actor, model, text, duration;
    sint32 linked_index, health;
    FUNCTION_MARKER(0x801471D0, "FULL.PARK.OVL");
    found_actor = sub_8002A634(identity, 53);
    if ((uint32)(sint32)context == r_u32(0x80116AB0))
    {
        linked_index = r_s16(found_actor + 2);
        if (linked_index != identity && linked_index != 666)
        {
            objects = r_u32(0x80115CCC);
            type_index = r_u32(objects + 76u * (uint32)linked_index);
            types = r_u32(0x80116B98);
            if (r_s16(types + 20u * type_index) == 53)
            {
                sub_8006C620(67, 0, 1);
                return sub_80066934(r_s16(found_actor + 2));
            }
        }
    }
    count = r_u8(0x80149E08);
    controller = r_u32(0x8011699C);
    current_count = (uint8)(count + 1);
    w_u8(0x80149E08, current_count);
    if (controller != 0)
    {
        result = r_u32(controller + 32) & 4;
        if (result != 0)
            return result;
    }
    total = r_u8(0x80149E04);
    if (current_count < total)
    {
        text = r_u32(0x80148BD4);
        sub_8008B9B4(text, total - current_count);
        sub_801469E8();
        result = r_u8(0x80116B24);
        if (result != 0)
            return result;
        actor = r_u32(0x80116B9C);
        model = r_u32(actor + 24);
        health = r_s16(model + 8);
        if (health <= 0)
            return health;
        model = r_u32(actor + 16);
        if (r_u8(model + 8) == 6)
            return 6;
        text = r_u32(0x801162E0);
        duration = sub_800EC8A4(text) * 2u + 24u;
        text = r_u32(0x801162E0);
        sub_80017530(text, duration);
        return sub_80092808();
    }
    sub_8004024C();
    sub_801469E8();
    sub_8006C9D4(-1, 78);
    sub_8008BBCC();
    controller = r_u32(0x8011699C);
    if (controller != 0)
        w_u32(controller + 36, r_u32(controller + 36) & 0xFFFFFFFBu);
    return sub_80017C24(0);
}

static uint32 sub_801473FC(uint32 controller)
{
    uint32 actor, objects;
    sint32 actor_index;
    FUNCTION_MARKER(0x801473FC, "FULL.PARK.OVL");
    if (controller != 0 && (r_u32(controller + 32) & 8) != 0)
        sub_80085D04(r_u32(0x80148BD8), 0);
    else
    {
        sub_8006C9D4(-1, 73);
        sub_80016F90(1);
        sub_800354E8();
        sub_80028F3C(r_s32(0x80116AB0), 92);
        w_u8(0x80116944, 1);
        sub_80017ED8(3, -1, 1);
        actor_index = r_s16(0x80116AAE);
        objects = r_u32(0x80115CCC);
        actor = r_u32(objects + 76u * (uint32)actor_index + 52);
        w_u8(actor + 35, r_u8(actor + 35) & 0xFD);
        controller = r_u32(0x8011699C);
        if (controller != 0)
            w_u32(controller + 36, r_u32(controller + 36) & 0xFFFFFFF7u);
        sub_80017C24(2);
    }
    return 1;
}

static uint32 sub_801473F4(void)
{
    FUNCTION_MARKER(0x801473F4, "FULL.PARK.OVL");
    return sub_801473FC(r_u32(0x8011699C));
}

static void sub_80147690(uint8 flag)
{
    FUNCTION_MARKER(0x80147690, "FULL.PARK.OVL");
    sub_8005653C(flag);
}

const SF_PARK_BATCH_255 sf_park_batch_255 =
{
    sub_80146DAC,
    sub_8014708C,
    sub_80147094,
    sub_80147170,
    sub_80147178,
    sub_801471D0,
    sub_801473F4,
    sub_801473FC,
    sub_80147690
};
