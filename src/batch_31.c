#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146F88(uint32 object_index)
{
    FUNCTION_MARKER(0x80146F88, "FULL.CHOPPER.OVL");
    uint32 record = r_u32(0x80115CCCu) + object_index * 76u;
    uint32 link = r_u32(record + 48u);
    uint32 result;

    sub_8005FD04(link);
    result = sub_8005F834();
    sub_8005FCD0(link);
    return (uint8)result;
}

static uint32 sub_801472E4(void)
{
    FUNCTION_MARKER(0x801472E4, "FULL.CHOPPER.OVL");
    return sf_chopper_pending.sub_801472EC(r_u32(0x80116B9Cu));
}

static uint32 sub_80146FEC(uint32 object_index)
{
    uint32 offset = 76u * object_index;
    uint32 actor, table, object, field, first, second, third, fourth, fifth;
    uint32 left, right, value, auxiliary, vertices = 0, status, factor, weight, frame, destination;
    FUNCTION_MARKER(0x80146FEC, "FULL.CHOPPER.OVL");
    actor = r_u32(r_u32(0x80115CCC) + offset + 52);
    w_u32(0x8014BA80, actor);
    w_u8(actor + 34, 8);
    sf_init_shared.sub_8014C94C(r_s16(r_u32(0x8014BA80) + 2), 0);
    table = r_u32(0x80115CCC);
    actor = r_u32(0x8014BA80);
    w_u32(actor + 16, 0);
    actor = r_u32(table + offset + 52);
    w_u32(0x8014BA80, actor);
    w_u8(actor + 1, r_u8(actor + 1) & 0x80);
    actor = r_u32(0x8014BA80);
    w_u8(actor + 1, r_u8(actor + 1));
    object = r_u32(r_u32(0x8014BA80) + 8);
    w_u8(object + 10, r_u8(object + 10) | 0x20);
    actor = r_u32(0x8014BA80);
    field = r_u32(r_u32(actor + 8) + 16);
    w_u32(field + 40, r_u32(field + 40) | 0x8000);
    w_u8(actor + 33, 255);
    object = r_u32(r_u32(0x8014BA80) + 8);
    w_u8(object + 10, r_u8(object + 10) | 0x40);
    actor = r_u32(0x8014BA80);
    vertices = 0;
    status = sf_path_record_native(r_s16(actor + 2), &auxiliary, &vertices);
    if (status)
        w_u32(0x8014BBB0, auxiliary);
    value = sub_80066768(r_s16(r_u32(0x8014BA80) + 2));
    actor = r_u32(0x8014BA80);
    field = r_u32(actor + 20);
    w_u32(0x8014BBE0, value);
    sub_80032784(actor, field, 3, 2);
    actor = r_u32(0x8014BA80);
    field = r_u32(actor + 20);
    w_u16(field + 2, 1);
    sub_80048884((sint32)actor, 0, 0x8014BC00, 0x8014BAE4, 0);
    sub_800489F8((sint32)r_u32(0x8014BA80));
    actor = r_u32(0x8014BA80);
    left = r_u32(actor + 8);
    right = r_u32(actor + 8);
    left = r_u32(left + 24);
    right = r_u32(right + 24);
    first = r_u32(left);
    left = r_u32(actor + 8);
    second = r_u32(right + 8);
    left = r_u32(left + 24);
    right = r_u32(actor + 8);
    third = r_u32(left + 4);
    left = r_u32(actor + 8);
    right = r_u32(right + 24);
    left = r_u32(left + 24);
    fourth = r_u32(right + 16);
    fifth = r_u32(left + 12);
    w_u32(0x8014BB78, 489);
    w_u32(0x8014BB44, 0);
    w_u32(0x8014BB48, 0);
    w_u32(0x8014BB4C, 0);
    w_u32(0x8014BB74, 0);
    w_u32(0x8014BB7C, 0);
    w_u32(actor + 28, 0x8014B9D8);
    factor = r_u32(0x8010C650);
    weight = r_u8(0x8010C64D);
    weight *= (factor & 7) + 1;
    frame = r_u32(0x801169A4);
    w_u32(0x8014AFB8, first);
    w_u32(0x8014AFC8, second);
    w_u32(0x8014AFC4, third);
    w_u32(0x8014AFC0, fourth);
    w_u32(0x8014AFBC, fifth);
    w_u32(0x8014B9FC, frame);
    w_u16(0x8014BA10, weight);
    object = r_u32(actor + 8);
    destination = r_u32(object + 16);
    /* sf-chopper-setup-bounds-fourth-words repair */
    w_u32(destination, (uint32)-224);
    w_u32(destination + 4, (uint32)-416);
    w_u32(destination + 8, (uint32)-1760);
    w_u32(destination + 12, 0);
    w_u32(destination + 16, 224);
    w_u32(destination + 20, 96);
    w_u32(destination + 24, 768);
    w_u32(destination + 28, 0);
    return 0;
}

static uint32 sub_801472EC(uint32 input_actor)
{
    uint32 actor, field, row, x, y, z, value, speed, body, first, second, third, fourth;
    uint32 first_step, second_step, third_step, heading, controller;
    sint32 identity, health, i, distance;
    FUNCTION_MARKER(0x801472EC, "FULL.CHOPPER.OVL");
    value = r_u32(r_u32(r_u32(input_actor + 8) + 12) + 20);
    w_u32(0x8014BAD4, value);
    y = r_u32(r_u32(r_u32(input_actor + 8) + 12) + 24);
    w_u32(0x8014BAD8, y);
    field = r_u32(r_u32(input_actor + 8) + 12);
    actor = r_u32(0x8014BA80);
    value = r_u32(field + 28);
    w_u32(0x8014BAD8, 0u - y);
    w_u32(0x8014BADC, value);
    identity = r_s16(actor + 2);
    row = r_u32(0x80115CCC) + 76u * (uint32)identity;
    x = r_u32(row + 24);
    y = r_u32(row + 28);
    z = r_u32(row + 32);
    if (!r_u8(0x8014BBFC))
    {
        actor = r_u32(0x8014BA80);
        w_u32(0x8014BC00, x);
        w_u32(0x8014BC04, y);
        w_u32(0x8014BC08, z);
        /* sf-chopper-setup-position-fourth repair */
        w_u32(0x8014BC0C, 0);
        identity = r_s16(actor + 2);
        row = r_u32(0x80115CCC) + 76u * (uint32)identity;
        w_u32(0x8014BAE4, r_s16(row + 8));
        w_u32(0x8014BAE8, r_s16(row + 14));
        w_u32(0x8014BAEC, r_s16(row + 20));
    }
    actor = r_u32(0x8014BA80);
    w_u32(actor + 4, 0);
    field = r_u32(actor + 24);
    w_u16(field + 6, 4000);
    health = r_s16(field + 6);
    w_u16(field + 8, 4000);
    w_u32(0x8014BBC8, health);
    w_u32(0x8014BBCC, health);
    for (i = 3; i > 0; --i)
        w_u32(0x8014BBCC + 4u * (uint32)i, health * (4 - i) / 4);
    speed = r_u32(0x8014BBB0);
    w_u32(0x8014BBAC, 7488);
    w_u32(0x8014BB9C, y - 2880);
    w_u32(0x8014BBA8, y - 720);
    w_u32(0x8014BBA0, y - 1440);
    w_u32(0x8014BBA4, y - 2160);
    w_u32(0x8014BB90, y);
    w_u32(0x8014BB94, y - 1664);
    w_u32(0x8014BBBC, (sint32)speed >> 4);
    w_u32(0x8014BB98, y + 60);
    actor = r_u32(0x8014BA80);
    w_u32(0x8014BBB8, (sint32)speed >> 1);
    body = r_u32(actor + 12);
    w_u32(0x8014BBB4, (uint32)((sint32)speed >> 1) - (uint32)((sint32)speed >> 3));
    w_u32(body + 384, speed);
    sub_8003B2A4(335);
    if (!r_u8(0x8014BBFC))
    {
        if (r_u32(0x8014BBF4) == 2)
        {
            value = r_u32(0x8014BB9C);
            actor = r_u32(0x8014BA80);
            w_u32(0x8014BC04, value);
            field = r_u32(actor + 8);
            w_u8(field + 8, r_u8(field + 8) | 8);
        }
        else
        {
            sf_vector_distance_guest_native(0x8014BC00, 0x8014BAD4, &distance);
            value = r_u32(0x8014BB90);
            w_u32(0x8014BC04, value + (uint32)(distance / 5));
        }
        body = r_u32(r_u32(0x8014BA80) + 12);
        first = r_u32(0x8014BC00);
        second = r_u32(0x8014BC04);
        third = r_u32(0x8014BC08);
        w_u32(body + 64, first);
        w_u32(body + 68, second);
        w_u32(body + 72, third);
        fourth = r_u32(0x8014BC0C);
        w_u32(body + 76, fourth);
    }
    body = r_u32(r_u32(0x8014BA80) + 12);
    sub_800E0C00(0x8014BAE4, body + 192);
    first = r_u32(0x8014BAE4);
    second = r_u32(0x8014BAEC);
    heading = (uint32)sub_800EC124((sint32)first, (sint32)second);
    actor = r_u32(0x8014BA80);
    body = r_u32(actor + 12);
    w_u32(body + 196, heading);
    body = r_u32(actor + 12);
    w_u32(body + 200, 0);
    first_step = r_u32(0x8014BB24);
    value = r_u32(0x8014BAD8);
    first = r_u32(0x8014BC00);
    second = r_u32(0x8014BC04);
    w_u32(0x8014BAF4, first);
    w_u32(0x8014BAF8, second);
    third = r_u32(0x8014BC08);
    fourth = r_u32(0x8014BC0C);
    w_u32(0x8014BAFC, third);
    w_u32(0x8014BB00, fourth);
    w_u32(0x8014BAF8, value);
    first_step = (uint32)sub_800C6D4C((sint32)first_step, 6400);
    second_step = (uint32)sub_800C6D4C(r_s32(0x8014BB28), 6400);
    third_step = (uint32)sub_800C6D4C(r_s32(0x8014BB2C), 6400);
    first = r_u32(0x8014BB04);
    second = r_u32(0x8014BB08);
    w_u32(0x8014BB14, first + first_step);
    third = r_u32(0x8014BB0C);
    w_u32(0x8014BB18, second + second_step);
    actor = r_u32(0x8014BA80);
    w_u32(0x8014BB1C, third + third_step);
    identity = r_s16(actor + 2);
    row = r_u32(0x80115CCC) + 76u * (uint32)identity;
    w_u8(row + 36, 22);
    sub_80045C04((sint32)r_u32(0x8014BA80));
    sub_800C777C(r_u32(r_u32(r_u32(0x8014BA80) + 8) + 12));
    sub_800CD6D8(0x8014BA84);
    sub_800CD724(0x8014BA84, 150, 12, 6);
    value = r_u32(0x8014AFBC);
    w_u32(0x8014BA9C, 40);
    sub_800CD710(0x8014BA84, value, 0);
    controller = r_u32(0x8011699C);
    if (!controller || !(r_u32(controller + 16) & 1))
        return sf_chopper_batch_30.sub_80146D30();
    sub_80016834(0x80146DF8, 120, 0, 0);
    w_u8(0x8014AFDA, 1);
    return 1;
}

const SF_CHOPPER_PENDING sf_chopper_pending = {sub_801472EC};

const SF_CHOPPER_BATCH_31 sf_chopper_batch_31 = {
    sub_80146F88,
    sub_801472E4,
    sub_80146FEC
};
