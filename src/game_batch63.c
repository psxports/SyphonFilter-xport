#include "game_draft.h"

/* TODO Resolve exact missing SDK declarations and adapters */

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800CB5F8u 0x800cb5f8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CB5F8(void)
{
    FUNCTION_MARKER(0x800CB5F8, "SCUS_942.40");
    sint32 offset;
    for (offset = 2236; offset >= 0; offset -= 172)
        w_u32(0x8012AE50 + (uint32)offset, 0);
    return offset;
}

// FUNCTION_MARKER 0x800658F4u 0x800658f4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800658F4(uint32 actor)
{
    uint32 state;
    FUNCTION_MARKER(0x800658F4u, "SCUS_942.40");
    state = r_u32(actor + 28u);
    w_u8(state + 77u, 255u);
    w_u32(actor + 20u, 0u);
    w_u32(actor + 12u, 0u);
    return -1;
}

// FUNCTION_MARKER 0x80016AE0u 0x80016ae0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80016AE0(sint32 origin, uint32 duration)
{
    FUNCTION_MARKER(0x80016AE0u, "SCUS_942.40");
    return r_u32(0x80116A88u) - (uint32)origin >= duration;
}

void sub_8004C5C8(sint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x8004C5C8, "SCUS_942.40");
    w_u32(0x80116718, a1);
    w_u32(0x8011671C, a2);
    w_u32(0x80116720, a3);
}

sint32 sub_8001C960(sint32 identity)
{
    FUNCTION_MARKER(0x8001C960u, "SCUS_942.40");
    return r_u32(0x801191ECu) == (uint32)identity;
}

// FUNCTION_MARKER 0x800DE3FCu 0x800de3fc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800DE3FC(void)
{
    FUNCTION_MARKER(0x800DE3FC, "SCUS_942.40");
    uint32 end = r_u32(0x801165EC);
    uint32 begin = r_u32(0x801165E8);
    return end - begin;
}

sint32 sub_80046A3C(sint32 kind)
{
    FUNCTION_MARKER(0x80046A3Cu, "SCUS_942.40");
    return r_s16(0x8010C396u + ((uint32)kind << 5));
}

uint32 sub_8003B020(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x8003B020, "SCUS_942.40");
    previous = r_u32(0x80115F54);
    w_u32(0x80115F54, value);
    return previous;
}

// FUNCTION_MARKER 0x80066F40u 0x80066f40
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80066F40(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x80066F40, "SCUS_942.40");
    previous = r_u32(0x80115FE0);
    w_u32(0x80115FE0, value);
    return previous;
}

// FUNCTION_MARKER 0x80066F70u 0x80066f70
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80066F70(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x80066F70, "SCUS_942.40");
    previous = r_u32(0x80116784);
    w_u32(0x80116784, value);
    return previous;
}

// FUNCTION_MARKER 0x8008BE90u 0x8008be90
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_8008BE90(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x8008BE90, "SCUS_942.40");
    previous = r_u32(0x80116390);
    w_u32(0x80116390, value);
    return previous;
}

// FUNCTION_MARKER 0x8008DE18u 0x8008de18
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_8008DE18(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x8008DE18, "SCUS_942.40");
    previous = r_u32(0x80116398);
    w_u32(0x80116398, value);
    return previous;
}

// FUNCTION_MARKER 0x8002A3F4u 0x8002a3f4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_8002A3F4(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x8002A3F4, "SCUS_942.40");
    previous = r_u32(0x80115E68);
    w_u32(0x80115E68, value);
    return previous;
}

// FUNCTION_MARKER 0x8002D2E8u 0x8002d2e8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_8002D2E8(uint32 callback)
{
    uint32 previous;
    FUNCTION_MARKER(0x8002D2E8u, "SCUS_942.40");
    previous = r_u32(0x80115E5C);
    w_u32(0x80115E5C, callback);
    return previous;
}

// FUNCTION_MARKER 0x800201DCu 0x800201dc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800201DC(void)
{
    FUNCTION_MARKER(0x800201DCu, "SCUS_942.40");
    w_u8(0x8011921Au, 1);
    return 1;
}

// FUNCTION_MARKER 0x800CD624u 0x800cd624
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800CD624(uint32 object, uint16 flags, uint32 value)
{
    FUNCTION_MARKER(0x800CD624, "SCUS_942.40");
    w_u16(object + 22, flags);
    w_u32(object + 12, value);
}

// FUNCTION_MARKER 0x80087E64u 0x80087e64
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_80087E64(void)
{
    FUNCTION_MARKER(0x80087E64, "SCUS_942.40");
    w_u32(0x8012CD38, 0);
}

// FUNCTION_MARKER 0x8001C978u 0x8001c978
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8001C978(void)
{
    FUNCTION_MARKER(0x8001C978, "SCUS_942.40");
    return r_s32(0x801191F0);
}

sint32 sub_800354D8(void)
{
    FUNCTION_MARKER(0x800354D8u, "SCUS_942.40");
    return r_s32(0x8010BB40u);
}

// FUNCTION_MARKER 0x800489ECu 0x800489ec
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800489EC(void)
{
    FUNCTION_MARKER(0x800489ECu, "SCUS_942.40");
    w_u32(0x80115FD4, 0);
}

// FUNCTION_MARKER 0x800DE4F8u 0x800de4f8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800DE4F8(void)
{
    FUNCTION_MARKER(0x800DE4F8u, "SCUS_942.40");
    return r_s32(0x801165EC);
}

// FUNCTION_MARKER 0x800C831Cu 0x800c831c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800C831C(sint32 a1)
{
    FUNCTION_MARKER(0x800C831Cu, "SCUS_942.40");
    w_u32(0x80116490, a1);
}

// FUNCTION_MARKER 0x800EB8D4u 0x800eb8d4
sint32 sub_800EB8D4(void)
{
    FUNCTION_MARKER(0x800EB8D4u, "SCUS_942.40");
    return (sint32)xport_gte_read_control(26u);
}

// FUNCTION_MARKER 0x800CD61Cu 0x800cd61c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800CD61C(uint32 object, uint32 value)
{
    FUNCTION_MARKER(0x800CD61C, "SCUS_942.40");
    w_u32(object + 4, value);
}

// FUNCTION_MARKER 0x8005ABC0u 0x8005abc0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8005ABC0(void)
{
    FUNCTION_MARKER(0x8005ABC0u, "SCUS_942.40");
    return 0;
}

/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_8008AD28(void)
{
    FUNCTION_MARKER(0x8008AD28u, "SCUS_942.40");
    ;
}

// FUNCTION_MARKER nullsub_11 0x80016f88
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void nullsub_11(void)
{
    FUNCTION_MARKER(0x80016F88u, "SCUS_942.40");
    ;
}
