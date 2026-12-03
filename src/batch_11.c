#include "game_draft.h"
#include "batch.h"

static uint32 sub_80149734(uint32 actor)
{
    sint32 object_index;
    uint32 record;
    FUNCTION_MARKER(0x80149734, "FULL.BASEEXT.OVL");
    sub_80048A70(actor);
    object_index = r_s16(actor + 2);
    record = r_u32(0x80115CCC) + 76 * (uint32)object_index;
    return sub_800CD790(r_u32(record + 48));
}

static sint32 sub_8014A2CC(sint32 angle)
{
    sint32 first_cosine, second_sine, phase, amplitude, phase_cosine, phase_sine;
    uint32 sum, second_angle, first_angle;
    sint32 x, z;
    FUNCTION_MARKER(0x8014A2CC, "FULL.BASEEXT.OVL");
    first_cosine = rcos(angle);
    second_sine = rsin(r_s32(0x8014B948));
    phase = (second_sine >> 5) + 512;
    sum = (uint32)second_sine + (uint32)first_cosine + 0x4000;
    amplitude = (sint32)sum >> 6;
    phase_cosine = rcos(phase);
    phase_sine = rsin(phase);
    x = (sint32)((uint32)amplitude * (uint32)phase_cosine) >> 12;
    z = (sint32)((uint32)amplitude * (uint32)phase_sine) >> 12;
    second_angle = r_u32(0x8014B948);
    first_angle = r_u32(0x8014B944);
    w_u32(0x8014B948, second_angle + 4);
    w_u32(0x8014B944, first_angle + 3);
    w_u32(0x8012FA20, x);
    w_u32(0x8012FA28, z);
    return z;
}

static sint32 sub_8014A2C4(void)
{
    FUNCTION_MARKER(0x8014A2C4, "FULL.BASEEXT.OVL");
    return sub_8014A2CC(r_s32(0x8014B944));
}

static sint32 sub_8014A394(uint32 object)
{
    sint32 first_sine, second_sine;
    uint32 rotation, first_angle, second_angle;
    FUNCTION_MARKER(0x8014A394, "FULL.BASEEXT.OVL");
    first_sine = rsin(r_s32(0x8014B94C));
    second_sine = rsin(r_s32(0x8014B950));
    rotation = (uint32)(first_sine >> 3) + (uint32)(second_sine >> 3) - 24576;
    first_angle = r_u32(0x8014B94C);
    second_angle = r_u32(0x8014B950);
    w_u16(object + 26, rotation);
    w_u32(0x8014B94C, first_angle + 192);
    w_u32(0x8014B950, second_angle + 256);
    return sub_8014A2C4();
}

static uint32 sub_8014A42C(uint32 existing)
{
    uint32 bounds[4], position[4], velocity[4];
    uint32 context, actor, source, effect;
    FUNCTION_MARKER(0x8014A42C, "FULL.BASEEXT.OVL");
    if (existing)
        return existing;
    bounds[0] = r_u32(0x80147080);
    bounds[1] = r_u32(0x80147084);
    bounds[2] = r_u32(0x80147088);
    bounds[3] = r_u32(0x8014708C);
    context = r_u32(0x80116AB0);
    velocity[0] = r_u32(0x80147090);
    velocity[1] = r_u32(0x80147094);
    velocity[2] = r_u32(0x80147098);
    velocity[3] = r_u32(0x8014709C);
    actor = r_u32(r_u32(0x80115CCC) + 76 * context + 52);
    source = r_u32(actor + 12);
    position[0] = r_u32(source);
    position[1] = r_u32(source + 4);
    position[2] = r_u32(source + 8);
    position[3] = r_u32(source + 12);
    position[1] = 755;
    w_u32(0x8011697C, 512);
    sf_effect_bounds_native(position, bounds);
    sub_8004C5C8(1365, 1023, 255);
    sub_8004C5F0(3, 0xFFFFFF);
    sf_effect_velocity_native(velocity, 0, 0);
    effect = sub_8004C0E8(80, 0);
    if (!effect)
        return 0;
    w_u8(effect + 35, 8);
    w_u16(effect + 26, -2630);
    w_u16(effect + 28, 0);
    w_u32(effect + 44, 2);
    w_u32(effect + 48, 0);
    sub_8004C7B0(effect, 80);
    w_u32(effect + 48, 5);
    w_u32(0x80116B80, effect);
    return 5;
}

static uint32 sub_8014A424(void)
{
    FUNCTION_MARKER(0x8014A424, "FULL.BASEEXT.OVL");
    return sub_8014A42C(r_u32(0x80116B80));
}

static uint32 sub_8014A5A4(uint32 object, uint32 previous_result)
{
    uint32 result;
    FUNCTION_MARKER(0x8014A5A4, "FULL.BASEEXT.OVL");
    if (!object)
        return previous_result;
    result = sub_8004C06C(object, previous_result);
    w_u32(0x80116B80, 0);
    return result;
}

static uint32 sub_8014A59C(uint32 previous_result)
{
    FUNCTION_MARKER(0x8014A59C, "FULL.BASEEXT.OVL");
    return sub_8014A5A4(r_u32(0x80116B80), previous_result);
}

static uint32 sub_8014A5D0(uint32 effect)
{
    uint32 camera, definition, record, value, center_x, center_z, projected[3];
    uint32 x, y, colour, phase, offset;
    sint32 index, light, fall, floor, spin, counter, depth, amount, shade, angle;
    FUNCTION_MARKER(0x8014A5D0, "FULL.BASEEXT.OVL");
    /* sf-baseext-camera-output-error repair */
    if (!sf_model_object_native(r_u32(0x80115D84), &camera))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8014A5D0: camera object was not produced\n"));
        abort();
    }
    index = r_s16(effect + 30);
    sub_8014A394(effect);
    value = r_u32(0x80116AB0);
    definition = r_u32(r_u32(r_u32(r_u32(0x80115CCC) + 76u * value + 52) + 8) + 28);
    light = r_s16(definition + 4);
    light += r_s16(definition + 6);
    light += r_s16(definition + 8);
    light >>= 1;
    spin = r_s16(effect + 26);
    fall = (spin >> 12) + (spin >> 13);
    if (light >= 4097)
        light = 4096;
    light = (light >> 7) + 16;
    floor = r_s16(0x80116B58) < 0 ? 0 : r_s16(0x8010C714 + 14u * (uint32)r_s16(0x80130C88));
    center_x = r_u32(r_u32(camera) + 20);
    value = r_u32(r_u32(camera) + 24);
    center_z = r_u32(r_u32(camera) + 28);
    value = 0u - value;
    spin = r_s16(r_u32(camera) + 4);
    value = r_u32(camera);
    amount = r_s16(value + 10);
    value = r_u16(r_u32(camera) + 16);
    amount = (sint32)(0u - (uint32)amount);
    center_x += (uint32)(spin >> 2) - (uint32)(spin >> 4);
    spin = (sint16)value;
    amount = (spin >> 2) - (spin >> 4);
    center_z += (uint32)amount;
    if (index < 0)
        return (uint32)amount;
    do
    {
        record = 0x80137740u + 104u * (uint32)index;
        if (r_s32(record + 4) < floor)
        {
            value = (uint32)randPSX();
            w_u32(record + 4, (uint32)floor + 4u * (uint32)index + 500);
            w_u32(record, center_x + (value & 1023) - 511);
            value = (uint32)randPSX();
            w_u32(record + 8, center_z + (value & 1023) - 511);
        }
        value = r_u32(record);
        if ((sint32)value < (sint32)(center_x - 511))
            w_u32(record, value + 1023);
        value = r_u32(record);
        if ((sint32)(center_x + 511) < (sint32)value)
            w_u32(record, value - 1023);
        value = r_u32(record + 8);
        if ((sint32)value < (sint32)(center_z - 511))
            w_u32(record + 8, value + 1023);
        value = r_u32(record + 8);
        if ((sint32)(center_z + 511) < (sint32)value)
            w_u32(record + 8, value - 1023);
        phase = r_u32(0x8012FA20);
        value = r_u32(record);
        angle = r_u16(record + 98);
        w_u32(record, value + (uint32)((sint32)(phase - (uint32)index + 40) >> 4));
        value = r_u32(record + 4);
        w_u32(record + 4, value + (uint32)fall - (uint32)((index - 40) >> 4));
        angle += r_u16(record + 100);
        phase = r_u32(0x8012FA28);
        w_u16(record + 98, angle);
        value = r_u32(record + 8);
        angle = (sint16)angle;
        w_u32(record + 8, value + (uint32)((sint32)(phase - (uint32)index + 40) >> 4));
        sf_project_world_guest_native(record, projected);
        depth = (sint32)projected[2];
        if (r_u8(0x80116ACE))
        {
            counter = r_s16(0x8014B940);
            depth = 2048;
            if (counter < 16)
            {
                ++counter;
                w_u16(0x8014B940, counter);
                depth = (sint32)((uint32)counter << 16) >> 9;
                depth = (sint32)((uint32)depth + 2048);
            }
        }
        else
        {
            counter = r_s16(0x8014B940);
            if (counter > 0)
            {
                --counter;
                w_u16(0x8014B940, counter);
                depth = (sint32)((uint32)depth + (uint32)((sint32)((uint32)counter << 16) >> 9));
            }
            w_u16(0x8014B940, 0);
        }
        value = (uint32)(depth >> 2) - (uint32)(depth >> 4);
        value += (uint32)r_s8(effect + 38) - 16;
        w_u32(record + 44, (sint32)value < 0 ? 0 : value);
        if (depth >= 2049)
            depth = 2048;
        value = (uint32)light * (uint32)((sint32)(2048u - (uint32)depth) >> 3);
        shade = (sint32)(((uint32)((sint32)value >> 6)) + 16);
        if (shade >= 256)
            shade = 255;
        colour = ((uint32)shade << 16) + ((uint32)shade << 8) + (uint32)shade;
        value = (uint32)rcos(angle);
        x = projected[0] + (uint32)((sint32)value >> 11);
        value = (uint32)rsin(angle);
        y = projected[1] + (uint32)((sint32)value >> 11);
        w_u32(record + 56, (x & 0xFFFF) - (y << 16));
        offset = (uint32)r_s16(record + 86);
        value = (uint32)rcos((sint32)((uint32)angle + offset));
        offset = (uint32)r_s16(record + 86);
        x = projected[0] + (uint32)((sint32)value >> 11);
        value = (uint32)rsin((sint32)((uint32)angle + offset));
        y = projected[1] + (uint32)((sint32)value >> 11);
        w_u32(record + 60, (x & 0xFFFF) - (y << 16));
        offset = (uint32)r_s16(record + 92);
        value = (uint32)rcos((sint32)((uint32)angle + offset));
        offset = (uint32)r_s16(record + 92);
        x = projected[0] + (uint32)((sint32)value >> 11);
        value = (uint32)rsin((sint32)((uint32)angle + offset));
        y = projected[1] + (uint32)((sint32)value >> 11);
        w_u32(record + 64, (x & 0xFFFF) - (y << 16));
        w_u32(record + 52, (colour & 0xFFFFFF) | 0x20000000);
        w_u8(record + 55, r_u8(record + 55) | 2);
        index = r_s16(record + 38);
    } while (index >= 0);
    return (uint32)index << 1;
}

const SF_BASEEXT_SWITCHES sf_baseext_switches = {sub_8014A424, sub_8014A59C};

const SF_BASEEXT_BATCH_11 sf_baseext_batch_11 = {sub_80149734, sub_8014A2C4, sub_8014A2CC, sub_8014A394, sub_8014A42C, sub_8014A5A4, sub_8014A5D0};
