#include "game_draft.h"
#include "batch.h"

static uint32 sub_80148B8C(sint16 object_index)
{
    FUNCTION_MARKER(0x80148B8C, "FULL.CAVE.OVL");
    uint32 controller;
    uint32 record;
    uint32 link;
    uint32 resource;
    uint32 target;
    uint32 flags;

    if ((sint32)object_index == r_s32(0x80149E50u))
    {
        if (r_u8(0x80116B24u))
            goto clear_object_flag;
        controller = r_u32(0x8011699Cu);
        if (!controller || !(r_u32(controller + 16u) & 1u))
            goto clear_object_flag;
        w_u8(0x80149E6Cu, 1);
        return sub_8002A2A0(0x80146FB0u, 45, object_index, object_index);
    }
    if ((sint32)object_index == r_s32(0x80149E54u))
    {
        if (r_u8(0x80116B24u))
            goto clear_object_flag;
        controller = r_u32(0x8011699Cu);
        if (!controller || !(r_u32(controller + 16u) & 1u))
            goto clear_object_flag;
        sub_80016834(0x80147E68u, 0, 0, 1);
        resource = sub_80082044(0x80146FB8u);
        sub_8002CFAC(object_index, resource);
        sf_cave_pending.sub_80147D48();
        target = r_u32(0x80149E58u);
        return sub_80015364(18, 3, target, target, 0, 0, 0, 0);
    }
    record = r_u32(0x80115CCCu) + (uint32)(sint32)object_index * 76u;
    link = r_u32(record + 48u);
    if (link == 0xFFFFFFFFu)
        return 0xFFFFFFFFu;
    return sub_80015364(24, 3, object_index, link, 0, 0, 0, 0);

clear_object_flag:
    record = r_u32(0x80115CCCu) + (uint32)(sint32)object_index * 76u;
    flags = r_u16(record + 36u) & 0xFFDFu;
    w_u16(record + 36u, flags);
    return flags;
}

static uint32 sub_80148D5C(sint16 object_index)
{
    FUNCTION_MARKER(0x80148D5C, "FULL.CAVE.OVL");
    sint32 kind = 666;
    uint32 type;
    uint32 controller;

    if (object_index != 666)
    {
        type = r_u32(r_u32(0x80115CCCu) + (uint32)(sint32)object_index * 76u);
        kind = r_s16(r_u32(0x80116B98u) + type * 20u);
    }
    if (kind == 34)
    {
        uint32 resource;
        w_u8(0x80149E6Cu, 0);
        resource = sub_80082044(0x80146FB8u);
        sub_8002CFAC(object_index, resource);
        sf_cave_batch_24.sub_801481F4();
        controller = r_u32(0x8011699Cu);
        if (controller)
            w_u32(controller + 36u, r_u32(controller + 36u) & ~2u);
        return sub_80017C24(0);
    }
    else
    {
        sint16 player_index = r_s16(0x80116B00u);
        uint32 actor = r_u32(r_u32(0x80115CCCu) + (uint32)(sint32)player_index * 76u + 52u);
        uint32 flags = r_u8(actor + 35u) & 0xFDu;
        uint16 item;
        uint32 resource;
        uint32 result = 0xFFFF;

        w_u8(actor + 35u, flags);
        sub_80017ED8(2, -1, flags);
        controller = r_u32(0x8011699Cu);
        if (controller)
            w_u32(controller + 36u, r_u32(controller + 36u) & ~4u);
        sub_80017C24(1);
        resource = r_u32(0x801162E4u);
        w_u32(0x801168D4u, 0x80149C90u);
        item = sub_80085D04(resource, 0);
        if (item != 0xFFFFu)
            result = sub_800861AC(item, 1);
        sub_8006D3BC(50);
        return result;
    }
}

static sint32 sub_80148F04(void)
{
    FUNCTION_MARKER(0x80148F04, "FULL.CAVE.OVL");
    return -1;
}

static uint32 sub_80148F0C(sint16 object_index, sint16 event)
{
    FUNCTION_MARKER(0x80148F0C, "FULL.CAVE.OVL");
    if (event == 4)
    {
        uint32 objects = r_u32(0x80115CCCu);
        uint32 link = r_u32(objects + (uint32)(sint32)object_index * 76u + 48u);
        sint32 kind;

        if (link == 0xFFFFFFFFu)
            kind = -1;
        else if (link == 666)
            kind = 666;
        else
        {
            uint32 type = r_u32(objects + link * 76u);
            kind = r_s16(r_u32(0x80116B98u) + type * 20u);
        }
        return kind == 11 ? r_u32(0x80116308u) : 0;
    }
    if (event == 1)
        return r_u32(0x80149CE8u);
    if (event == 3)
        return r_u32(0x80149CE4u);
    return 0;
}

static uint32 sub_80149000(uint32 unused, sint16 event)
{
    FUNCTION_MARKER(0x80149000, "FULL.CAVE.OVL");
    return event == 5 ? r_u32(0x80149CE0u) : r_u32(0x80116304u);
}

const SF_CAVE_BATCH_27 sf_cave_batch_27 = {sub_80148B8C, sub_80148D5C, sub_80148F04, sub_80148F0C, sub_80149000};
