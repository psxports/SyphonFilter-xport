#include "game_draft.h"

/* original sha256: bf70be5e44bc5907cba9f3f6940d54ce5e31be506e70f73bdb8856f3466c556a */
uint32 sub_8002AAEC(uint32 actor, sint32 ticks)
{
    uint32 descriptor;
    sint16 object_index;
    uint16 health;
    uint32 subject;
    FUNCTION_MARKER(0x8002AAEC, "SCUS_942.40");
    descriptor = r_u32(actor + 24);
    object_index = r_s16(actor + 2);
    health = r_u16(descriptor + 8);
    w_u16(descriptor + 8, 0x7FFF);
    subject = health | ((uint32)(uint16)object_index << 16);
    return sub_800C8A9C(0x8002AAB4, ticks, subject);
}

/* original sha256: 0d9dd42afb61f9d5f9641ee82f0a5e156432ceaa7aafdc8dcd28087b3a7b8550 */
static uint32 sub_80146958(uint32 actor, uint16 health)
{
    sint16 object_index, linked_index;
    uint32 row, linked_word, linked_actor, descriptor;
    FUNCTION_MARKER(0x80146958, "FULL.PARK2.OVL");
    object_index = r_s16(actor + 2);
    row = r_u32(0x80115CCC) + (uint32)object_index * 76u;
    linked_word = r_u32(row + 48);
    sub_8002AAEC(actor, 40);
    sf_park2_batch_63.sub_801468D8(actor);
    row = r_u32(0x80115CCC);
    linked_index = linked_word;
    row += (uint32)linked_index * 76u;
    linked_actor = r_u32(row + 52);
    descriptor = r_u32(linked_actor + 24);
    w_u16(descriptor + 4, health);
    descriptor = r_u32(linked_actor + 24);
    w_u16(descriptor + 10, health);
    descriptor = r_u32(linked_actor + 24);
    w_u16(descriptor + 12, 0);
    descriptor = r_u32(linked_actor + 24);
    w_u16(descriptor + 14, 89);
    sub_80028F3C(linked_index, 14);
    if (r_u8(0x80116B24) == 0)
        sub_8006C7CC();
    return sub_8006CB74(0x80148DFC, linked_actor);
}

const SF_PARK2_BATCH_80 sf_park2_batch_80 = { sub_80146958 };
