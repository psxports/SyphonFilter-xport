#include "game_draft.h"
#include "batch.h"

static uint32 sub_80149244(uint8 aiming, uint32 active)
{
    FUNCTION_MARKER(0x80149244, "FULL.CHOPPER.OVL");
    uint32 point[4];
    sint32 direction[3];
    sint32 step[3];
    uint32 distance_word;
    sint32 distance;
    uint32 fallback = 1;

    point[0] = r_u32(0x8014BB14u);
    point[1] = r_u32(0x8014BB18u);
    point[2] = r_u32(0x8014BB1Cu);
    point[3] = r_u32(0x8014BB20u);
    w_u8(0x8014AFD9u, 0);
    if (active)
    {
        uint32 angle = r_u32(0x8014BB48u) + 284u;
        uint8 firing = 0;

        w_u32(0x8014BB48u, angle);
        if ((sint32)angle > 2048)
            w_u32(0x8014BB48u, angle - 4096u);
        else if ((sint32)angle < -2048)
            w_u32(0x8014BB48u, angle + 4096u);
        angle = r_u32(0x8014BB78u) - 284u;
        w_u32(0x8014BB78u, angle);
        if ((sint32)angle > 2048)
            w_u32(0x8014BB78u, angle - 4096u);
        else if ((sint32)angle < -2048)
            w_u32(0x8014BB78u, angle + 4096u);
        sub_800DBF98(r_u32(0x8014AFC4u), 0x8014BB44u);
        sub_800DBF98(r_u32(0x8014AFC8u), 0x8014BB74u);
        sf_vector_planar_distance_native(point, psx_addr(0x8014BAD4u, 16u), &distance_word);
        distance = distance_word;
        if (r_u8(0x8014AFD8u) && aiming)
        {
            direction[0] = r_u32(0x8014BAD4u) - point[0];
            direction[1] = r_u32(0x8014BAD8u) - point[1];
            direction[2] = r_u32(0x8014BADCu) - point[2];
            if (distance < 225)
            {
                sint32 limit = distance < 23 ? distance : 23;
                sf_vector_normalize_native(direction);
                step[0] = sub_800C6D4C(direction[0], limit);
                step[1] = sub_800C6D4C(direction[1], limit);
                step[2] = sub_800C6D4C(direction[2], limit);
                w_u8(0x8014AFD9u, distance < 32);
            }
            else
                sf_vector_shift_native(direction, 5, step);
            w_u32(0x8014BB14u, point[0] + step[0]);
            w_u32(0x8014BB18u, point[1] + step[1]);
            w_u32(0x8014BB1Cu, point[2] + step[2]);
            w_u32(0x8014BB24u, point[0] + step[0] - r_u32(0x8014BB04u));
            w_u32(0x8014BB28u, point[1] + step[1] - r_u32(0x8014BB08u));
            w_u32(0x8014BB2Cu, point[2] + step[2] - r_u32(0x8014BB0Cu));
            sub_800C720C(0x8014BB24u, 0x8014BB24u);
        }
        else
        {
            step[0] = sub_800C6D4C(r_s32(0x8014BB24u), 6400);
            step[1] = sub_800C6D4C(r_s32(0x8014BB28u), 6400);
            step[2] = sub_800C6D4C(r_s32(0x8014BB2Cu), 6400);
            w_u32(0x8014BB14u, r_u32(0x8014BB04u) + step[0]);
            w_u32(0x8014BB18u, r_u32(0x8014BB08u) + step[1]);
            w_u32(0x8014BB1Cu, r_u32(0x8014BB0Cu) + step[2]);
        }
        if (aiming
            && r_s16(r_u32(r_u32(0x8014BA80u) + 24u) + 8u) > 0
            && r_s32(0x8014BB08u) >= r_s32(0x8014BB94u)
            && (distance < 6401 || r_u32(0x8014BBF4u)))
            firing = 1;
        w_u8(0x8014AFCCu, firing);
        if (firing)
        {
            w_u8(0x8014BA20u, 2);
            w_u32(0x8014BB84u, 4096);
        }
    }
    else
    {
        w_u8(0x8014AFCCu, 0);
        step[0] = sub_800C6D4C(r_s32(0x8014BB24u), 6400);
        step[1] = sub_800C6D4C(r_s32(0x8014BB28u), 6400);
        step[2] = sub_800C6D4C(r_s32(0x8014BB2Cu), 6400);
        w_u32(0x8014BB14u, r_u32(0x8014BB04u) + step[0]);
        w_u32(0x8014BB18u, r_u32(0x8014BB08u) + step[1]);
        w_u32(0x8014BB1Cu, r_u32(0x8014BB0Cu) + step[2]);
    }
    sub_800DD464(r_u32(0x8014AFC0u), 0, 0x8014BB14u, 0);
    if (r_u8(0x8014AFCEu) && aiming)
    {
        point[0] = r_u32(0x8014BAF4u);
        point[1] = r_u32(0x8014BAF8u);
        point[2] = r_u32(0x8014BAFCu);
        point[3] = r_u32(0x8014BB00u);
        sf_vector_planar_distance_native(point, psx_addr(0x8014BAD4u, 16u), &distance_word);
        distance = distance_word;
        if (distance < 1601 || r_u32(0x8014BBF4u))
        {
            direction[0] = r_u32(0x8014BAD4u) - point[0];
            direction[1] = r_u32(0x8014BAD8u) - point[1];
            direction[2] = r_u32(0x8014BADCu) - point[2];
            if (distance < 161)
            {
                sint32 limit = distance < 64 ? distance : 64;
                sf_vector_normalize_native(direction);
                step[0] = sub_800C6D4C(direction[0], limit);
                step[1] = sub_800C6D4C(direction[1], limit);
                step[2] = sub_800C6D4C(direction[2], limit);
            }
            else
                sf_vector_shift_native(direction, 2, step);
            w_u32(0x8014BAF4u, point[0] + step[0]);
            w_u32(0x8014BAF8u, point[1] + step[1]);
            w_u32(0x8014BAFCu, point[2] + step[2]);
        }
        else
        {
            step[0] = sub_800C6D4C(r_s32(0x8014BAE4u), 3200);
            step[1] = sub_800C6D4C(r_s32(0x8014BAE8u), 3200);
            step[2] = sub_800C6D4C(r_s32(0x8014BAECu), 3200);
            w_u32(0x8014BAF4u, r_u32(0x8014BC00u) + step[0]);
            w_u32(0x8014BAF8u, r_u32(0x8014BC04u) + step[1]);
            w_u32(0x8014BAFCu, r_u32(0x8014BC08u) + step[2]);
            w_u32(0x8014BAF8u, r_u32(0x8014BAD8u));
        }
        fallback = 0;
    }
    if (fallback)
    {
        uint32 y = r_u32(0x8014BAD8u);
        uint32 x = r_u32(0x8014BC00u);
        uint32 old_y = r_u32(0x8014BC04u);
        w_u32(0x8014BAF4u, x);
        w_u32(0x8014BAF8u, old_y);
        x = r_u32(0x8014BC08u);
        old_y = r_u32(0x8014BC0Cu);
        w_u32(0x8014BAFCu, x);
        w_u32(0x8014BB00u, old_y);
        w_u32(0x8014BAF8u, y);
    }
    return sub_800DD464(r_u32(0x8014AFBCu), 0, 0x8014BAF4u, 0);
}

static uint32 sub_8014923C(uint8 aiming)
{
    FUNCTION_MARKER(0x8014923C, "FULL.CHOPPER.OVL");
    return sub_80149244(aiming, r_u8(0x8014AFCDu));
}

static uint32 sub_80149970(uint32 enabled)
{
    FUNCTION_MARKER(0x80149970, "FULL.CHOPPER.OVL");
    uint32 settings;
    uint32 previous;
    uint32 result;
    uint32 actor;
    uint32 weapon;

    if (!enabled)
        return enabled;
    settings = r_u32(0x8010C658u);
    previous = r_u32(0x8014B9FCu);
    result = (uint8)sub_80016AE0(previous, (settings >> 26) & 31u);
    if (!result)
        return result;
    previous = r_u32(0x80116A88u);
    actor = r_u32(0x8014BA80u);
    w_u32(0x8014B9FCu, previous);
    sub_800CCC08(r_u32(actor + 8u), 3);
    actor = r_u32(0x8014BA80u);
    weapon = r_u32(actor + 20u);
    if (r_s16(weapon + 90u) >= 0)
    {
        uint16 category = sub_80046A3C(22);
        sint16 identity;
        sint16 amount;
        actor = r_u32(0x8014BA80u);
        identity = r_s16(actor + 2u);
        weapon = r_u32(actor + 20u);
        amount = r_s16(0x8014AFDCu);
        sub_80069CB0(identity, identity, r_s16(weapon + 90u), amount, category);
    }
    else
    {
        sint16 identity = r_s16(actor + 2u);
        uint32 origin = weapon + 100u;
        uint32 transform = weapon + 132u;
        uint32 resource = sub_80039F84(9);
        if (resource)
            sub_800CCDD0(origin, transform, 0x8014BAE4u, resource, 0);
        sub_80069A40(identity, origin, transform, 0x8014BAE4u, 9);
    }
    return sub_8006BC98(1, 9, 0, 0);
}

static uint32 sub_80149968(void)
{
    FUNCTION_MARKER(0x80149968, "FULL.CHOPPER.OVL");
    return sub_80149970(r_u8(0x8014AFDBu));
}

const SF_CHOPPER_BATCH_32 sf_chopper_batch_32 = {
    sub_8014923C, sub_80149244, sub_80149968, sub_80149970
};
