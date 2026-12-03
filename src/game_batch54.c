#include "game_draft.h"
#include "batch.h"
#include "psx_gpu.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern sint32 sub_800E5184(uint32 rectangle, uint8 red, uint8 green, uint8 blue);
extern uint32 sub_800E9DB4(uint32 data, uint32 descriptor);

extern uint32 sub_800ED830(uint8 command, uint32 parameter, uint32 result);
extern sint32 sub_800FE7B4(sint16 mode);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8004532Cu 0x8004532c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8004532C(sint32 index, sint32 count)
{
    uint32 address, result;
    FUNCTION_MARKER(0x8004532C, "SCUS_942.40");
    address = 0x80115FBC + 4 * (uint32)(index >> 5);
    result = r_u32(address) | (1u << ((uint32)index & 31));
    w_u32(address, result);
    if (count)
        return sub_80045554(index, count);
    return (sint32)result;
}

uint32 sub_8002C378(uint32 actor)
{
    uint32 linked;
    uint8 enabled = 0;
    FUNCTION_MARKER(0x8002C378u, "SCUS_942.40");
    linked = sub_8002BF74(actor, 111);
    if (linked == 0)
        return linked;
    if ((r_u32(actor + 32) & 0x0A000000) == 0)
        enabled = (r_u8(actor) & 0x20) != 0;
    return sub_8002C2E8(linked, actor, enabled);
}

// FUNCTION_MARKER 0x800C5E64u 0x800c5e64
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C5E64(void)
{
    FUNCTION_MARKER(0x800C5E64, "SCUS_942.40");
    sint32 result = r_s32(0x80116428);
    if (!result)
    {
        uint32 previous = sub_800ED5AC(0x800C6298);
        if (previous != 0x800C6298)
            w_u32(0x80116440, previous);
        uint8 mode = 200;
        CdControlB(14, &mode, NULL);
        sub_800C6264();
        result = 1;
        w_u32(0x8011642C, 0);
        w_u32(0x80116430, 0);
        w_u32(0x80116428, result);
    }
    return result;
}

// FUNCTION_MARKER 0x80087194u 0x80087194
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80087194(uint32 object)
{
    FUNCTION_MARKER(0x80087194, "SCUS_942.40");
    while (object)
    {
        uint32 count = r_u16(object + 12);
        uint32 packet = r_u32(object);
        while (count)
        {
            uint32 red = r_u8(packet + 20);
            uint32 green = r_u8(packet + 21);
            uint32 blue;
            --count;
            w_u8(packet + 20, red - (red >> 2));
            blue = r_u8(packet + 22);
            w_u8(packet + 21, green - (green >> 2));
            w_u8(packet + 22, blue - (blue >> 2));
            packet += 44;
        }
        object = r_u32(object + 24);
    }
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077B84_stage1(sint32 input1, sint32 input2, sint32 *output3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077B84_stage2(sint32 *output1);

// FUNCTION_MARKER 0x80077B84u 0x80077b84
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80077B84(sint32 maximum_depth, sint32 maximum_x)
{
    FUNCTION_MARKER(0x80077B84u, "SCUS_942.40");
    uint32 depth;
    uint32 difference;
    sint32 x;
    sf_gte_write_data(0u, 0u);
    sf_gte_write_data(1u, 0u);
    sf_gte_execute(0x180001u);
    depth = sf_gte_read_data(19u);
    if ((sint32)depth <= 0)
        return 0u;
    difference = depth - (uint32)maximum_depth;
    if ((depth ^ (uint32)maximum_depth) & (depth ^ difference) & 0x80000000u)
        sf_native_arithmetic_exception(0x80077B84u, 0x80077BB0u);
    if ((sint32)difference > 0)
        return 0u;
    x = (sint16)sf_gte_read_data(14u);
    if (x < 0)
        x = -x;
    difference = (uint32)x - (uint32)maximum_x;
    if (((uint32)x ^ (uint32)maximum_x) & ((uint32)x ^ difference) & 0x80000000u)
        sf_native_arithmetic_exception(0x80077B84u, 0x80077BDCu);
    if ((sint32)difference >= 0)
        return 0u;
    return (3u * depth) >> 2;
}

// FUNCTION_MARKER 0x80032BA8u 0x80032ba8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80032BA8(sint16 identity, sint32 event)
{
    uint32 actor;
    FUNCTION_MARKER(0x80032BA8u, "SCUS_942.40");
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    if (event != 66)
        return (sint32)sub_8003320C(actor, 2);
    w_u8(0x80115EACu, 1);
    return sub_800C8A9C(0x800329E8u, 5, 0x80115EACu);
}

// FUNCTION_MARKER 0x8008BAB8u 0x8008bab8
/* remaining counts wrap before the unit and plural choices */
sint32 sub_8008BAB8(uint32 output, uint32 format, uint32 unit, uint32 detail, uint32 completed, uint32 total)
{
    FUNCTION_MARKER(0x8008BAB8, "SCUS_942.40");
    uint32 remaining = completed == total ? total : total - completed;
    uint32 unit_text = remaining == total ? 0x80116140 : unit;
    uint32 plural = remaining == 1 ? 0x80116140 : 0x80116378;
    return sub_800EC924(output, format, remaining, unit_text, plural, detail);
}

// FUNCTION_MARKER 0x800282C4u 0x800282c4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800282C4(uint32 data, sint32 selector, sint32 parameter)
{
    FUNCTION_MARKER(0x800282C4u, "SCUS_942.40");
    uint32 table = r_u32(data + 24u);
    uint32 index = 0u;
    if (!table)
        return 0x8010B67Cu;
    for (;;)
    {
        uint32 property = table + 24u * index;
        sint16 kind = r_s16(property);
        if (kind <= 0)
            return property;
        if (kind == selector)
        {
            sint16 variant = r_s16(property + 2u);
            if (!variant || variant == parameter)
                return property;
        }
        ++index;
    }
}

// FUNCTION_MARKER 0x8003545Cu 0x8003545c
sint32 sub_8003545C(sint32 mode)
{
    FUNCTION_MARKER(0x8003545Cu, "SCUS_942.40");
    uint32 previous = r_u32(0x8010BB40u);
    uint32 source = 384u * previous;
    uint32 offset = 0u;
    uint32 index;
    w_u32(0x8010BB40u, (uint32)mode);
    w_u32(0x8010BB48u, 0x80128E90u + 384u * (uint32)mode);
    for (index = 0u; index < 16u; ++index)
    {
        uint32 counter = r_u32(0x80128EA0u + source);
        source += 24u;
        w_u32(r_u32(0x8010BB48u) + offset + 16u, counter);
        offset += 24u;
    }
    return (sint32)previous;
}

// FUNCTION_MARKER 0x8001B51Cu 0x8001b51c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8001B51C(void)
{
    uint32 camera, form, input[3];
    FUNCTION_MARKER(0x8001B51Cu, "SCUS_942.40");
    camera = r_u32(0x80115D84u);
    form = r_u32(camera + 0x2F8u);
    input[0] = r_u32(camera + 0x300u);
    /* sf-camera-scalar-form-vector-use repair */
    if (!form)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: 8001B51C requires vector-form camera motion\n"));
        abort();
    }
    input[1] = r_u32(camera + 0x304u);
    input[2] = r_u32(camera + 0x308u);
    (void)r_u32(camera + 0x30Cu);
    return sf_camera_move_native(input, 0x8011921Cu);
}

// FUNCTION_MARKER 0x800BF09Cu 0x800bf09c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800BF09C(uint32 object)
{
    FUNCTION_MARKER(0x800BF09C, "SCUS_942.40");
    if (!r_u32(0x80116404))
        return 0;
    sint32 slot = (sint16)sub_800C3074();
    if (slot == -1)
        return 0;
    w_u32(0x8012FBF0 + slot * 4, object);
    uint32 file = sub_8006AF74(object + 4);
    w_u32(object + 132, file);
    return object;
}

// FUNCTION_MARKER 0x800808C4u 0x800808c4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800808C4(sint16 identity, uint32 list, uint8 accept_separator)
{
    uint32 index;
    uint8 value;
    FUNCTION_MARKER(0x800808C4u, "SCUS_942.40");
    for (index = 0u;; ++index)
    {
        value = r_u8(list);
        if (value == 255u || index == 14u || (accept_separator == 0u && value == 254u))
            return 0;
        ++list;
        if (value == identity)
            return 1;
    }
}

// FUNCTION_MARKER 0x800DDD24u 0x800ddd24
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DDD24(sint32 object)
{
    uint32 data;
    FUNCTION_MARKER(0x800DDD24, "SCUS_942.40");
    data = r_u32(object);
    if (!data || r_u32(data) != 16)
        return 19;
    sub_800E9DB4(data + 4, (uint32)object + 12);
    w_u32((uint32)object + 40, 0);
    w_u8((uint32)object + 9, 0);
    w_u8((uint32)object + 8, 0);
    return 0;
}

sint32 sf_texture_decode_native(uint32 data, SF_TEXTURE_RESOURCE *output)
{
    GpuTimImage image;
    size_t available;
    const uint8 *body;
    if (!output)
        abort();
    output->data = data;
    if (!data || r_u32(data) != 16u)
        return 19;
    body = psx_addr_available(data + 4u, &available);
    if (!body || !gpu_read_tim_body(body, available, &image))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Invalid TIM body at %08X\n", data));
        abort();
    }
    output->mode = image.mode;
    output->pixels = image.pixels;
    output->pixel_data = data + 4u + (uint32)(image.pixel_data - body);
    output->palette = image.clut;
    output->palette_data = (image.mode & 8u) ? data + 4u + (uint32)(image.clut_data - body) : 0u;
    output->extra = 0;
    output->uploaded = 0;
    output->state = 0;
    return 0;
}

// FUNCTION_MARKER 0x800447E4u 0x800447e4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800447E4(uint8 enabled)
{
    FUNCTION_MARKER(0x800447E4, "SCUS_942.40");
    if ((uint8)sub_80040B50(enabled, 0x8010C380) == 0)
        return 0;
    return (uint8)sub_80146DE8(enabled, r_s32(0x8010C380));
}

// FUNCTION_MARKER 0x800C6E48u 0x800c6e48
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C6E48(uint32 destination, uint32 source, sint32 words)
{
    FUNCTION_MARKER(0x800C6E48, "SCUS_942.40");
    for (;;)
    {
        if (words < -2147483644)
            sf_native_arithmetic_exception(0x800C6E48, 0x800C6E48);
        words -= 4;
        if (words < 0)
            break;
        uint32 first = r_u32(source);
        uint32 second = r_u32(source + 4);
        uint32 third = r_u32(source + 8);
        uint32 fourth = r_u32(source + 12);
        w_u32(destination, first);
        w_u32(destination + 4, second);
        w_u32(destination + 8, third);
        w_u32(destination + 12, fourth);
        destination += 16;
        source += 16;
        if (!words)
            return 0;
    }
    words += 4;
    do
    {
        uint32 value = r_u32(source);
        source += 4;
        w_u32(destination, value);
        if (words == (-2147483647 - 1))
            sf_native_arithmetic_exception(0x800C6E48, 0x800C6E98);
        --words;
        destination += 4;
    } while (words);
    return 0;
}

// FUNCTION_MARKER 0x800C4978u 0x800c4978
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800C4978(uint32 task)
{
    FUNCTION_MARKER(0x800C4978, "SCUS_942.40");
    if (!task)
        return 0;
    uint32 previous = r_u32(0x801163F0);
    if (previous == task)
    {
        uint32 next = r_u32(task + 24);
        w_u16(task + 2, -1);
        w_u32(0x801163F0, next);
        return next;
    }
    uint32 next = r_u32(previous + 24);
    while (next != task)
    {
        previous = next;
        next = r_u32(previous + 24);
    }
    next = r_u32(task + 24);
    w_u32(previous + 24, next);
    w_u16(task + 2, -1);
    return r_u32(previous + 24);
}

// FUNCTION_MARKER 0x80086E44u 0x80086e44
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80086E44(uint16 item, uint8 red, uint8 green, uint8 blue)
{
    FUNCTION_MARKER(0x80086E44, "SCUS_942.40");
    uint32 object = sub_80083584(item);
    if (!object)
        return 0;
    w_u8(object + 16, red);
    w_u8(object + 17, green);
    w_u8(object + 18, blue);
    return sub_800834D8();
}

// FUNCTION_MARKER 0x80019D60u 0x80019d60
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80019D60(uint32 context)
{
    uint32 transform, position[4];
    FUNCTION_MARKER(0x80019D60, "SCUS_942.40");
    transform = r_u32(context + 152);
    if (!transform)
        return;
    sf_motion_position_guest_native(context + 268, transform, position);
    /* authorized initialization of the unproduced fourth word */
    position[3] = 0;
    sf_motion_component_update_native(context + 156, position);
    sub_800DC730(r_u32(context + 152), 0, context + 252);
}

// FUNCTION_MARKER 0x80034870u 0x80034870
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80034870(void)
{
    uint32 index, source, destination, first, second, third, fourth;
    FUNCTION_MARKER(0x80034870u, "SCUS_942.40");
    for (index = 0u; index < 16u; ++index)
    {
        source = 0x80128E90u + 24u * index;
        destination = 0x80129310u + 24u * index;
        first = r_u32(source);
        second = r_u32(source + 4u);
        third = r_u32(source + 8u);
        fourth = r_u32(source + 12u);
        w_u32(destination, first);
        w_u32(destination + 4u, second);
        w_u32(destination + 8u, third);
        w_u32(destination + 12u, fourth);
        first = r_u32(source + 16u);
        second = r_u32(source + 20u);
        w_u32(destination + 16u, first);
        w_u32(destination + 20u, second);
    }
    return 0;
}

// FUNCTION_MARKER 0x80020578u 0x80020578
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80020578(sint32 mode, uint32 output)
{
    uint32 table, index, profile, x, y, z, extra;
    FUNCTION_MARKER(0x80020578u, "SCUS_942.40");
    table = r_u32(0x80119208u);
    index = r_u32(table + 60u * (uint32)mode);
    profile = r_u32(0x80119204u) + 168u * index;
    x = r_u32(profile + 16u);
    y = r_u32(profile + 20u);
    z = r_u32(profile + 24u);
    extra = r_u32(profile + 28u);
    w_u32(output, x);
    w_u32(output + 4u, y);
    w_u32(output + 8u, z);
    w_u32(output + 12u, extra);
    return profile;
}

// FUNCTION_MARKER 0x80049854u 0x80049854
void sub_80049854(void)
{
    uint32 node, transform, body, dirty;
    FUNCTION_MARKER(0x80049854u, "SCUS_942.40");
    node = r_u32(0x80115FD4u);
    while (node)
    {
        transform = r_u32(r_u32(node + 8u) + 12u);
        dirty = r_u32(transform + 32u);
        body = r_u32(node + 12u);
        if (dirty)
            sub_800C777C(transform);
        node = r_u32(body + 420u);
    }
}

// FUNCTION_MARKER 0x800DB5ECu 0x800db5ec
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DB5EC(uint32 object, sint32 parent)
{
    FUNCTION_MARKER(0x800DB5EC, "SCUS_942.40");
    sint32 result = sub_800DB558((sint32)object);
    if (result)
        return result;
    return sub_800DB648(r_u32(object), parent);
}

// FUNCTION_MARKER 0x80016B98u 0x80016b98
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80016B98(void)
{
    FUNCTION_MARKER(0x80016B98, "SCUS_942.40");
    sub_80080930(0);
    sub_8008294C(0);
    return sub_80015364(17, 0, 65534, 65534, 0, 0, 0, 0);
}

// FUNCTION_MARKER 0x800CF98Cu 0x800cf98c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800CF98C(uint32 object)
{
    FUNCTION_MARKER(0x800CF98C, "SCUS_942.40");
    // original sha256: e498fba7e6a1d860d67c5130de1901a1c90405fd9b08b2b373ae28a3353c2156
    uint32 position[3];
    uint32 matrix = r_u32(object + 12);
    position[0] = r_u32(matrix + 20);
    matrix = r_u32(object + 12);
    uint32 y = r_u32(matrix + 24);
    matrix = r_u32(object + 12);
    position[1] = 0 - y;
    position[2] = r_u32(matrix + 28);
    return sf_region_at_native(position);
}

// FUNCTION_MARKER 0x800DD950u 0x800dd950
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_direction_components(uint32 vector, const uint32 *native_vector, uint32 first, uint32 second, VECTOR *output)
{
    MATRIX matrix;
    VECTOR native_input;
    sint32 result = sf_relative_rotation_guest_native(first, second, &matrix);
    /* padding is discarded by the GTE rotation register */
    ((uint8 *)&matrix)[18] = 0;
    ((uint8 *)&matrix)[19] = 0;
    VECTOR *input;
    if (native_vector)
    {
        native_input.vx = (sint32)native_vector[0];
        native_input.vy = (sint32)native_vector[1];
        native_input.vz = (sint32)native_vector[2];
        input = &native_input;
    }
    else
        input = (VECTOR *)psx_addr(vector, 12);
    if (!input)
        abort();
    ApplyMatrixLV(&matrix, input, output);
    return result;
}

sint32 sf_transform_direction_guest_native(uint32 vector, uint32 first, uint32 second, uint32 output[3])
{
    VECTOR transformed;
    sint32 result = sf_direction_components(vector, NULL, first, second, &transformed);
    output[0] = transformed.vx;
    output[1] = transformed.vy;
    output[2] = transformed.vz;
    return result;
}

sint32 sf_transform_direction_native(uint32 first, uint32 second, const uint32 vector[3], uint32 output[3])
{
    VECTOR transformed;
    sint32 result = sf_direction_components(0, vector, first, second, &transformed);
    output[0] = (uint32)transformed.vx;
    output[1] = (uint32)transformed.vy;
    output[2] = (uint32)transformed.vz;
    return result;
}

sint32 sub_800DD950(uint32 vector, uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800DD950, "SCUS_942.40");
    VECTOR transformed;
    sint32 result = sf_direction_components(vector, NULL, first, second, &transformed);
    w_u32(output, transformed.vx);
    w_u32(output + 4, transformed.vy);
    w_u32(output + 8, transformed.vz);
    return result;
}

// FUNCTION_MARKER 0x800C777Cu 0x800c777c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C777C(uint32 target)
{
    FUNCTION_MARKER(0x800C777C, "SCUS_942.40");
    if (!target)
        return 0;
    for (;;)
    {
        uint32 matrix = r_u32(target + 32);
        if (!matrix)
            return 43;
        uint32 parent = r_u32(matrix + 32);
        if (!parent)
            return sub_800C7628(target, 0);
        target = parent;
    }
}

// FUNCTION_MARKER 0x800C82B8u 0x800c82b8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C82B8(void)
{
    FUNCTION_MARKER(0x800C82B8, "SCUS_942.40");
    uint16 width, height;
    sf_display_dimensions_native(&width, &height);
    PSX_RECT rectangle;
    rectangle.y = 0;
    rectangle.x = 0;
    rectangle.w = width;
    rectangle.h = 2 * height;
    return ClearImage(&rectangle, 0, 0, 0);
}

// FUNCTION_MARKER 0x800CC678u 0x800cc678
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800CC678(uint32 records, sint16 count)
{
    FUNCTION_MARKER(0x800CC678, "SCUS_942.40");
    uint32 record = records;
    for (sint32 index = 0; index < count; ++index)
    {
        w_u32(record + 4, index < count - 1 ? record + 44 : 0);
        record += 44;
    }
}

// FUNCTION_MARKER 0x800E0C00u 0x800e0c00
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800E0C00(uint32 vector, uint32 output)
{
    sint32 length, angle;
    FUNCTION_MARKER(0x800E0C00u, "SCUS_942.40");
    sf_vector_planar_fixed_length_guest_native(vector, &length);
    angle = sub_800EC124(r_s32(vector + 4u), length);
    w_u32(output, 0u - (uint32)angle);
    return 0;
}

// FUNCTION_MARKER 0x800BF02Cu 0x800bf02c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800BF02C(void)
{
    FUNCTION_MARKER(0x800BF02C, "SCUS_942.40");
    sint16 status = (sint16)sub_800FE7B4(0);
    if (status)
    {
        uint32 bank = r_u32(0x801163E8);
        if (bank != 0xFFFFFFFF)
        {
            w_u32(0x801163E8, 0xFFFFFFFF);
            uint32 header = r_u32(0x801163EC);
            w_u32(0x801311B0 + (bank << 2), header);
        }
    }
    return status;
}

void sf_vector_planar_fixed_length_guest_native(uint32 vector, sint32 *length)
{
    sint32 x, z;
    uint32 square_x, square_z;
    x = r_s32(vector);
    square_x = (uint32)sub_800C6D4C(x, x);
    z = r_s32(vector + 8u);
    square_z = (uint32)sub_800C6D4C(z, z);
    *length = (sint32)SquareRoot12((sint32)(square_x + square_z));
}

uint32 sf_vector_fixed_pitch_native(const uint32 vector[3])
{
    sint32 x, z, length, angle;
    uint32 square_x, square_z;
    x = (sint32)vector[0];
    square_x = (uint32)sub_800C6D4C(x, x);
    z = (sint32)vector[2];
    square_z = (uint32)sub_800C6D4C(z, z);
    length = (sint32)SquareRoot12((sint32)(square_x + square_z));
    angle = sub_800EC124((sint32)vector[1], length);
    return 0u - (uint32)angle;
}

void sf_vector_fixed_pitch_native_guest(const uint32 vector[3], uint32 output)
{
    w_u32(output, sf_vector_fixed_pitch_native(vector));
}

void sf_vector_fixed_pitch_guest_native(uint32 vector, sint32 *pitch)
{
    sint32 length, angle;
    sf_vector_planar_fixed_length_guest_native(vector, &length);
    angle = ratan2(r_s32(vector + 4), length);
    *pitch = 0 - (uint32)angle;
}
