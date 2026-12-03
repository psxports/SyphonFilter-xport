#include "game_draft.h"
#include "batch.h"
sint32 sf_native_cd_get_sector(uint32 destination, uint32 words);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_800EF034();
extern sint32 sub_800F9BE4(sint32 enabled);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800CA718u 0x800ca718
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800CA718(void)
{
    FUNCTION_MARKER(0x800CA718, "SCUS_942.40");
    w_u16(0x801164D8, 1);
    w_u16(0x801164DA, 255);
    sub_800CA618();
    return sub_800CA6EC();
}

// FUNCTION_MARKER 0x800201A8u 0x800201a8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800201A8(uint8 enabled, uint32 object)
{
    FUNCTION_MARKER(0x800201A8u, "SCUS_942.40");
    sub_80020100(enabled, object);
    return sub_80020180(enabled);
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_80077B48_stage1(sint32 input1, sint32 input2, sint32 *output3);

// FUNCTION_MARKER 0x80077B48u 0x80077b48
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80077B48(uint16 x, sint32 y, sint32 z)
{
    FUNCTION_MARKER(0x80077B48u, "SCUS_942.40");
    uint32 packed;
    if (y == (sint32)0x80000000u)
        sf_native_arithmetic_exception(0x80077B48u, 0x80077B4Cu);
    packed = ((0u - (uint32)y) << 16) | x;
    sf_gte_write_data(0u, packed);
    sf_gte_write_data(1u, (uint32)z);
    sf_gte_execute(0x180001u);
    return (sint32)sf_gte_read_data(19u);
}

// FUNCTION_MARKER 0x80046550u 0x80046550
uint32 sub_80046550(sint16 identity, sint16 kind)
{
    uint32 callback;
    FUNCTION_MARKER(0x80046550, "SCUS_942.40");
    callback = r_u32(0x80115F90);
    if (callback)
        return sf_draft_call(callback, 2, (const uint32[]){(uint32)(sint32)identity, (uint32)(sint32)kind});
    return 0;
}

// FUNCTION_MARKER 0x800CBF10u 0x800cbf10
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CBF10(uint32 object, uint32 parent)
{
    FUNCTION_MARKER(0x800CBF10, "SCUS_942.40");
    uint32 link = r_u32(object + 32);
    w_u32(link + 32, parent);
    uint32 parent_link = r_u32(parent + 32);
    link = r_u32(object + 32);
    uint32 previous = r_u32(parent_link + 40);
    w_u32(link + 36, previous);
    parent_link = r_u32(parent + 32);
    w_u32(parent_link + 40, object);
    return 0;
}

// FUNCTION_MARKER 0x8006E084u 0x8006e084
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_actor_animation_state_values(sint32 actor_address, uint32 output, uint32 *native_output)
{
    uint32 pose;
    uint32 state;
    if (actor_address == 0)
        return 0;
    pose = r_u32((uint32)actor_address + 12u);
    if (pose == 0u)
        return 0;
    state = r_u32(pose + 416u);
    if (native_output)
        *native_output = state;
    else
        w_u32(output, state);
    return 1;
}

sint32 sub_8006E084(sint32 actor_address, uint32 output)
{
    FUNCTION_MARKER(0x8006E084u, "SCUS_942.40");
    return sf_actor_animation_state_values(actor_address, output, NULL);
}

sint32 sf_actor_animation_state_native(sint32 actor, uint32 *state)
{
    return sf_actor_animation_state_values(actor, 0, state);
}

// FUNCTION_MARKER 0x8006D388u 0x8006d388
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8006D388(void)
{
    FUNCTION_MARKER(0x8006D388u, "SCUS_942.40");
    w_u8(0x801167FCu, 1u);
    return sub_800C8A9C(0x8006D37Cu, 10, 0u);
}

// FUNCTION_MARKER 0x8006725Cu 0x8006725c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_8006725C(uint32 node, sint32 predecessor)
{
    uint32 result, next;
    FUNCTION_MARKER(0x8006725C, "SCUS_942.40");
    result = (uint32)predecessor << 5;
    if (predecessor == 16)
    {
        result = r_u8(node + 29);
        w_u8(0x801167E0, result);
    }
    else
    {
        next = r_u8(node + 29);
        w_u8(0x8011E69D + result, next);
    }
    return result;
}

// FUNCTION_MARKER 0x8008B3B4u 0x8008b3b4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8008B3B4(uint32 object)
{
    FUNCTION_MARKER(0x8008B3B4, "SCUS_942.40");
    return sub_80087FE4(object, 1);
}

// FUNCTION_MARKER 0x80018964u 0x80018964
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80018964(sint32 owner, sint32 source)
{
    uint32 value;
    FUNCTION_MARKER(0x80018964u, "SCUS_942.40");
    if (owner == 0)
        return 0;
    value = 0u;
    if (source != 0)
        value = r_u32((uint32)source + 12u);
    w_u32((uint32)owner + 144u, value);
    return 1;
}

// FUNCTION_MARKER 0x800CA750u 0x800ca750
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800CA750(void)
{
    FUNCTION_MARKER(0x800CA750, "SCUS_942.40");
    uint8 minimum = r_u8(0x800D37F4);
    w_u16(0x801164D8, 0);
    w_u16(0x801164DA, minimum);
    return sub_800CA6EC();
}

// FUNCTION_MARKER 0x80040128u 0x80040128
sint32 sub_80040128(void)
{
    sint16 start, limit;
    uint32 callback;
    FUNCTION_MARKER(0x80040128, "SCUS_942.40");
    start = r_s16(0x8011669C);
    limit = r_s16(0x801166A0);
    callback = r_u32(0x801166A4);
    return (sint32)sub_800401A0(start, limit, callback);
}

// FUNCTION_MARKER 0x800D0028u 0x800d0028
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800D0028(uint32 object)
{
    FUNCTION_MARKER(0x800D0028, "SCUS_942.40");
    // original sha256: e8e972754c38444761e45039cdf6951348186362f6b9230c40628f8f2dbf9385
    uint32 flags = r_u16(0x8012D69E);
    sint32 bias = r_s16(object + 22);
    if (flags & 0x40)
        return (sint16)(bias - 20);
    return bias;
}

// FUNCTION_MARKER 0x80018430u 0x80018430
sint32 sub_80018430(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x80018430u, "SCUS_942.40");
    uint32 value;
    if (!a1 || !a2)
        return 0;
    value = r_u32(a1);
    w_u32(a2, value);
    return 1;
}

uint32 sf_model_object_native(uint32 object, uint32 *model)
{
    if (!object || !model)
        return 0u;
    *model = r_u32(object);
    return 1u;
}


// FUNCTION_MARKER 0x800C7A58u 0x800c7a58
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C7A58(uint32 object)
{
    FUNCTION_MARKER(0x800C7A58, "SCUS_942.40");
    uint16 flags = r_u16(object + 6);
    if (flags & 2)
        return 29;
    w_u16(object + 6, flags | 2);
    return 0;
}

// FUNCTION_MARKER 0x800C6264u 0x800c6264
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800C6264(void)
{
    FUNCTION_MARKER(0x800C6264, "SCUS_942.40");
    for (sint32 offset = 84; offset >= 0; offset -= 12)
        w_u32(0x80122328 + offset, 0);
    w_u32(0x80116870, 0x80122328);
    w_u32(0x80116874, 0x80122328);
    return 0x80122328;
}

// FUNCTION_MARKER 0x80020180u 0x80020180
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80020180(uint8 enabled)
{
    FUNCTION_MARKER(0x80020180u, "SCUS_942.40");
    return sub_80018388(r_u32(0x80115D84u), enabled);
}

// FUNCTION_MARKER 0x8002462Cu 0x8002462c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8002462C(sint16 identity)
{
    FUNCTION_MARKER(0x8002462Cu, "SCUS_942.40");
    return sub_800243FC(identity, 0);
}

// FUNCTION_MARKER 0x800E4250u 0x800e4250
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800E4250(uint32 callback_table, uint32 slot, uint32 callback)
{
    FUNCTION_MARKER(0x800E4250u, "SCUS_942.40");
    return sf_draft_call(r_u32(callback_table + 20u), 2u, (const uint32[]){slot, callback});
}

// FUNCTION_MARKER 0x800C8148u 0x800c8148
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C8148(uint32 packet, sint32 colour, sint32 first, sint32 second)
{
    FUNCTION_MARKER(0x800C8148, "SCUS_942.40");
    w_u32(packet + 8, 0x03000000);
    w_u32(packet + 4, 0);
    w_u32(packet + 12, colour | 0x40000000);
    w_u32(packet + 16, first);
    w_u32(packet + 20, second);
    return 0x40000000;
}

uint32 sub_800E9C14(uint32 ordering)
{
    FUNCTION_MARKER(0x800E9C14, "SCUS_942.40");
    return sub_800E55F4(r_u32(ordering + 16));
}

// FUNCTION_MARKER 0x800DFCD0u 0x800dfcd0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DFCD0(uint32 handle)
{
    FUNCTION_MARKER(0x800DFCD0u, "SCUS_942.40");
    if (!handle)
        return 1;
    uint32 archive = r_u32(handle);
    if (!archive)
        return 1;
    return r_s32(archive + 4u);
}

// FUNCTION_MARKER 0x800CCDA8u 0x800ccda8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CCDA8(void)
{
    FUNCTION_MARKER(0x800CCDA8, "SCUS_942.40");
    sint32 offset;
    for (offset = 3304; offset >= 0; offset -= 56)
        w_u32(0x8012E150 + (uint32)offset, 0);
    w_u32(0x801164D4, 0);
    return offset;
}

// FUNCTION_MARKER 0x800BED04u 0x800bed04
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800BED04(uint32 header, uint32 source)
{
    FUNCTION_MARKER(0x800BED04, "SCUS_942.40");
    return sub_800BED9C(header, source, 0);
}

// FUNCTION_MARKER 0x8006CF48u 0x8006cf48
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8006CF48(uint8 enabled)
{
    FUNCTION_MARKER(0x8006CF48u, "SCUS_942.40");
    return sub_800C5D04(enabled);
}

// FUNCTION_MARKER 0x800ED99Cu 0x800ed99c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800ED99C(uint32 destination, uint32 words)
{
    FUNCTION_MARKER(0x800ED99Cu, "SCUS_942.40");
    return sf_native_cd_get_sector(destination, words);
}

// FUNCTION_MARKER 0x800F9D14u 0x800f9d14
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800F9D14(void)
{
    FUNCTION_MARKER(0x800F9D14u, "SCUS_942.40");
    return sub_800F9BE4(1);
}

// FUNCTION_MARKER 0x80039F60u 0x80039f60
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80039F60(sint32 a1)
{
    FUNCTION_MARKER(0x80039F60u, "SCUS_942.40");
    return 0x801195D8u + 44u * (uint32)a1;
}

sint32 sub_800DB9C0(uint32 object)
{
    FUNCTION_MARKER(0x800DB9C0, "SCUS_942.40");
    return sub_800DB41C(object);
}

// FUNCTION_MARKER 0x80073DD8u 0x80073dd8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80073DD8(sint32 a1)
{
    FUNCTION_MARKER(0x80073DD8u, "SCUS_942.40");
    uint32 model = r_u32((uint32)a1 + 8u);
    uint8 flags = r_u8(model + 11u);
    w_u8(model + 11u, flags & 0xF9u);
    return 1;
}
