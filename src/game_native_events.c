#include "game_draft.h"
#include "batch.h"

uint32 sf_event_restore_read_native(const uint8 storage[4], uint32 offset, uint32 width)
{
    uint32 value = 0;
    if (!storage || (width != 1u && width != 2u && width != 4u) || offset > 4u - width)
    {
        SF_DEBUG_OUTPUT(fputs("SF: Invalid native event restore span\n", stderr));
        abort();
    }
    memcpy(&value, storage + offset, width);
    return value;
}

static void sf_event_require_image_native(uint32 address, const uint32 prefix[3], const char *image)
{
    if (r_u32(address) != prefix[0] || r_u32(address + 4u) != prefix[1] || r_u32(address + 8u) != prefix[2])
        sf_callback_image_error(address, image);
}

static sint32 sf_event_overlay_dispatch_native(uint32 callback, uint32 guest_event, const SF_LOCAL_EVENT *event, uint8 *restore, uint32 *result)
{
    switch (callback)
    {
        case 0x8014960Cu:
        {
            static const uint32 prefix[3] = {0x27BDFFB0u, 0xAFBF0048u, 0xAFB10044u};
            sf_event_require_image_native(callback, prefix, "FULL.CAVE.OVL");
            *result = event ? sf_event_cave_8014960C_native(event, restore) : sf_cave_batch_29.sub_8014960C(guest_event);
            return 1;
        }
        case 0x80149A64u:
        {
            static const uint32 prefix[3] = {0x27BDFFB8u, 0xAFBF0044u, 0xAFB20040u};
            sf_event_require_image_native(callback, prefix, "FULL.BASEEXT.OVL");
            *result = event ? sf_event_baseext_80149A64_native(event, restore) : sf_baseext_batch_12.sub_80149A64(guest_event);
            return 1;
        }
        case 0x80147E68u:
        {
            static const uint32 prefix[3] = {0x27BDFFA0u, 0xAFBF0058u, 0xAFB10054u};
            sf_event_require_image_native(callback, prefix, "FULL.WHOUSE.OVL");
            *result = event ? sf_event_whouse_80147E68_native(event, restore) : sf_whouse_batch_269.sub_80147E68(guest_event);
            return 1;
        }
        case 0x8014797Cu:
        {
            static const uint32 prefix[3] = {0x27BDFFC0u, 0x00802821u, 0xAFBF003Cu};
            sf_event_require_image_native(callback, prefix, "FULL.MUSEUM.OVL");
            *result = event ? sf_event_museum_8014797C_native(event, restore) : sf_museum_batch_54.sub_8014797C(guest_event);
            return 1;
        }
        case 0x80149790u:
        {
            static const uint32 prefix[3] = {0x27BDFFD8u, 0xAFBF0020u, 0xAFB1001Cu};
            sf_event_require_image_native(callback, prefix, "FULL.BASEEXT.OVL");
            *result = event ? sf_event_baseext_80149790_native(event, restore) : sf_baseext_batch_13.sub_80149790(guest_event);
            return 1;
        }
        case 0x8014A098u:
        {
            static const uint32 prefix[3] = {0x27BDFFE0u, 0xAFBF001Cu, 0xAFB00018u};
            sf_event_require_image_native(callback, prefix, "FULL.BASEEXT.OVL");
            *result = event ? sf_event_baseext_8014A098_native(event, restore) : sf_baseext_batch_13.sub_8014A098(guest_event);
            return 1;
        }
        case 0x801478C8u:
        {
            static const uint32 prefix[3] = {0x27BDFFD0u, 0xAFBF002Cu, 0xAFB00028u};
            sf_event_require_image_native(callback, prefix, "FULL.MUSEUM2.OVL");
            *result = event ? sf_event_museum2_801478C8_native(event, restore) : sf_museum2_batch_58.sub_801478C8(guest_event);
            return 1;
        }
        case 0x8014A738u:
        {
            static const uint32 prefix[3] = {0x27BDFFA8u, 0x00805021u, 0xAFBF0054u};
            sf_event_require_image_native(callback, prefix, "FULL.CHOPPER.OVL");
            *result = event ? sf_event_chopper_8014A738_native(event, restore) : sub_8014A738(guest_event);
            return 1;
        }
        case 0x80147144u:
        {
            static const uint32 prefix[3] = {0x27BDFF90u, 0x00802821u, 0xAFBF006Cu};
            sf_event_require_image_native(callback, prefix, "FULL.SUBWAY.OVL");
            *result = event ? sf_event_subway_80147144_native(event, restore) : sf_subway_80147144(guest_event);
            return 1;
        }
        case 0x80147004u:
        {
            static const uint32 prefix[3] = {0x27BDFFC0u, 0xAFB10034u, 0x00808821u};
            sf_event_require_image_native(callback, prefix, "FULL.PARK2.OVL");
            *result = event ? sf_event_park2_80147004_native(event, restore) : sf_park2_80147004(guest_event);
            return 1;
        }
        case 0x80146F10u:
        {
            static const uint32 prefix[3] = {0x27BDFF90u, 0x00802821u, 0xAFBF0068u};
            sf_event_require_image_native(callback, prefix, "FULL.SUBWAY3.OVL");
            *result = event ? sf_event_subway3_80146F10_native(event, restore) : sf_subway3_80146F10(guest_event);
            return 1;
        }
        default:
            return 0;
    }
}

static uint32 sf_event_dispatch_values(uint32 callback, uint32 guest_event, const SF_LOCAL_EVENT *event, uint8 *restore)
{
    uint32 result;
    if (sf_event_overlay_dispatch_native(callback, guest_event, event, restore, &result))
        return result;
    if (!event)
    {
        // the queued caller discards the raw carry of this empty function
        if (callback == 0x8002AB2Cu)
            return 0;
        if (callback == 0x80016CE4u)
            return sub_80016CE4(callback);
        return sf_draft_call(callback, 1, &guest_event);
    }
    switch (callback)
    {
        case 0x80016BFCu:
            return sub_80016BFC();
        case 0x80016B98u:
        case 0x80034C28u:
        case 0x8003FB0Cu:
        case 0x80040088u:
        case 0x80055F5Cu:
        case 0x80086830u:
        case 0x801537ACu:
            return sf_draft_call(callback, 0, NULL);
        case 0x8002AB2Cu:
            // the two sender paths leave different scalar values in the result carrier
            return sub_8002AB2C(event->owner == 65533 ? callback : event->mode);
        case 0x80016CE4u:
            return sub_80016CE4(event->owner == 65533 ? callback : event->mode);
        case 0x8002134Cu:
            sf_camera_transition_native(event);
            return 0;
        case 0x8002337Cu:
            sf_event_8002337C_native(event, restore);
            return 0;
        case 0x8002AB34u:
            sf_event_8002AB34_native(event, restore);
            return 0;
        case 0x8002AD54u:
            sf_character_effect_event_local_native(event, restore);
            return 0;
        case 0x8002AFF0u:
            sf_event_8002AFF0_native(event, restore);
            return 0;
        case 0x8002B2C0u:
            return sf_event_8002B2C0_native(event, restore);
        case 0x8002B38Cu:
            sf_event_8002B38C_native(event, restore);
            return 0;
        case 0x8002B820u:
            sf_event_8002B820_native(event, restore);
            return 0;
        case 0x8002C3E8u:
            sf_event_8002C3E8_native(event, restore);
            return 0;
        case 0x8002CE64u:
            return sf_actor_health_event_local_native(event, restore);
        case 0x8002D58Cu:
            sf_event_8002D58C_native(event, restore);
            return 0;
        case 0x8002EB38u:
            sf_event_8002EB38_native(event, restore);
            return 0;
        case 0x8005EC90u:
            return (uint32)sf_event_8005EC90_native(event, restore);
        case 0x80061874u:
            return sf_actor_event_local_native(event, restore);
        case 0x8008D990u:
            return sf_event_8008D990_native(event, restore);
        case 0x8008DE28u:
            return sf_event_8008DE28_native(event, restore);
        case 0x8008EDECu:
            return sf_event_8008EDEC_native(event, restore);
        case 0x8008FD64u:
            return sf_event_8008FD64_native(event, restore);
        case 0x80090624u:
            sf_item_event_local_native(event, restore);
            return 0;
        case 0x80090D88u:
            return sf_event_80090D88_native(event, restore);
        case 0x800912A4u:
            return sf_character_action_event_local_native(event, restore);
        case 0x80091D08u:
            return sf_event_80091D08_native(event, restore);
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Missing typed native event callback %08X (kind %u, owner %d)\n", callback, event->kind, event->owner));
            abort();
    }
}

uint32 sf_event_local_dispatch_native(uint32 callback, SF_LOCAL_EVENT *event)
{
    return sf_event_dispatch_values(callback, 0, event, NULL);
}

uint32 sf_event_local_restore_dispatch_native(uint32 callback, const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_dispatch_values(callback, 0, event, restore);
}

void sf_event_guest_dispatch_native(uint32 callback, uint32 event)
{
    sf_event_dispatch_values(callback, event, NULL, NULL);
}
