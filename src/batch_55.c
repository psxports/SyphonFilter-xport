#include "game_draft.h"
#include "batch.h"

static uint32 sub_801468E8(void)
{
    uint32 result;
    FUNCTION_MARKER(0x801468E8, "FULL.MUSEUM2.OVL");
    result = sub_800CC7C4(0x80147B24, 0x80147B3C, 9, 60, 0);
    w_u8(result + 9, 32);
    return result;
}

static uint32 sub_80146924(void)
{
    uint32 result;
    FUNCTION_MARKER(0x80146924, "FULL.MUSEUM2.OVL");
    result = sub_800CC7C4(0x80147B38, 0x80147BF0, 9, 60, 5);
    w_u8(result + 9, 32);
    return result;
}

static uint32 sub_80146964(void)
{
    uint32 result;
    FUNCTION_MARKER(0x80146964, "FULL.MUSEUM2.OVL");
    result = sub_800CC7C4(0x80147B28, 0x80147B60, 9, 60, 1);
    w_u8(result + 9, 32);
    return result;
}

static uint32 sub_801469A4(void)
{
    uint32 result;
    FUNCTION_MARKER(0x801469A4, "FULL.MUSEUM2.OVL");
    result = sub_800CC7C4(0x80147B30, 0x80147BA8, 9, 60, 3);
    w_u8(result + 9, 32);
    return result;
}

static uint32 sub_801469E4(void)
{
    uint32 result;
    FUNCTION_MARKER(0x801469E4, "FULL.MUSEUM2.OVL");
    result = sub_800CC7C4(0x80147B2C, 0x80147B84, 9, 60, 2);
    w_u8(result + 9, 32);
    return result;
}

static uint32 sub_80146A24(uint32 sound)
{
    FUNCTION_MARKER(0x80146A24, "FULL.MUSEUM2.OVL");
    if ((uint8)sub_8006C180() != 0)
        sub_8006C7CC();
    return sub_8006C620(sound, 0, 1);
}

static uint32 sub_80146C30(sint16 object_index)
{
    uint32 result, player;
    FUNCTION_MARKER(0x80146C30, "FULL.MUSEUM2.OVL");
    result = r_s16(0x80116AAE);
    if (object_index == (sint32)result)
    {
        player = r_u32(0x8011699C);
        if (player != 0)
        {
            result = r_u32(player + 36) & 0xFFFFFFFE;
            w_u32(player + 36, result);
        }
    }
    return result;
}

static uint32 sub_80146C74(void)
{
    FUNCTION_MARKER(0x80146C74, "FULL.MUSEUM2.OVL");
    return sub_8006BC98(0, 12, 0, 0);
}

static uint32 sub_80146CA0(void)
{
    FUNCTION_MARKER(0x80146CA0, "FULL.MUSEUM2.OVL");
    return sub_8006BE10(0, 12);
}

static uint32 sub_80146D30(sint16 object_index)
{
    sint16 current_index;
    FUNCTION_MARKER(0x80146D30, "FULL.MUSEUM2.OVL");
    current_index = r_s16(0x80116B00);
    if (object_index == current_index)
        return sub_80146B50();
    return current_index;
}

static uint32 sub_80146D64(void)
{
    uint32 player;
    FUNCTION_MARKER(0x80146D64, "FULL.MUSEUM2.OVL");
    if (r_u8(0x80116B24) != 0)
        return 0;
    player = r_u32(0x8011699C);
    if (player != 0 && (r_u32(player + 16) & 2) != 0)
        return 0;
    return 1;
}

static uint32 sub_80146E68(sint16 object_index)
{
    uint32 resource, objects, descriptor, health;
    sint32 linked_index;
    FUNCTION_MARKER(0x80146E68, "FULL.MUSEUM2.OVL");
    resource = sub_80082044(0x80146834);
    sub_8002CFAC(object_index, resource);
    objects = r_u32(0x80115CCC);
    linked_index = r_s32(objects + 76 * (uint32)(sint32)object_index + 48);
    if (linked_index != -1)
    {
        descriptor = r_u32(objects + 76 * (uint32)linked_index + 52);
        health = r_u32(descriptor + 24);
        w_u16(health + 8, 0xFFFF);
        w_u8(descriptor + 35, r_u8(descriptor + 35) | 2);
    }
    return sub_800201F0();
}

const SF_MUSEUM2_BATCH_55 sf_museum2_batch_55 =
{
    sub_801468E8, sub_80146924, sub_80146964, sub_801469A4,
    sub_801469E4, sub_80146A24, sub_80146C30, sub_80146C74,
    sub_80146CA0, sub_80146D30, sub_80146D64, sub_80146E68
};
