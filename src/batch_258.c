#include "game_draft.h"
#include "batch.h"

static sint32 sf_park2_effect_queue_position_values(sint32 index, uint32 position, uint32 owner, const uint32 *native_position)
{
    sint32 group, first_index;
    uint32 handle_slot, handle, offset, model, slot, value, count;
    uint32 objects, actor, record, flags;
    if ((index & 7) == 0)
    {
        group = index >> 3;
        handle_slot = 0x8014B8A0u + 4u * (uint32)group;
        handle = r_u32(handle_slot);
        if (handle != 0)
            sub_80050178((sint16)handle);
        handle = r_u16(0x801169A4);
        w_u32(handle_slot, handle | 0x7FFF0000u);
        if ((native_position ? sf_effect_impact_native((sint16)handle, native_position, 2048, 0) : sub_8004FD20((sint16)handle, position, 2048, 0)) != 0)
        {
            offset = 44u * (uint32)group;
            model = r_u32(0x8014A410u + offset);
            if (r_u32(model + 32) == 0)
            {
                w_u32(model + 20, (native_position ? native_position[0] : r_u32(position)));
                value = (native_position ? native_position[1] : r_u32(position + 4));
                model = r_u32(0x8014A410u + offset);
                w_u32(model + 24, 0u - value);
                model = r_u32(0x8014A410u + offset);
                w_u32(model + 28, (native_position ? native_position[2] : r_u32(position + 8)));
            }
            else if (native_position)
                sf_model_set_position_native(model, 0, native_position);
            else
                sub_800DC8AC(model, 0, position);
            slot = 0x8014A40Cu + offset;
            if (r_u32(slot) == 0)
                sub_800CD630(slot);
            count = r_u8(0x8014A408) + 1u;
            w_u8(0x8014A408, count);
            if ((uint8)count >= 3)
                w_u8(0x8014A408, 0);
            count = r_u8(0x8014A408);
            first_index = r_s16(0x801168C4);
            offset = 76u * (count + (uint32)first_index);
            objects = r_u32(0x80115CCC);
            actor = r_u32(objects + offset + 52);
            if (r_u32(actor + 4) != 0)
                sub_8002AFB4(actor);
            objects = r_u32(0x80115CCC);
            w_u32(actor + 8, 0);
            value = (native_position ? native_position[0] : r_u32(position));
            record = objects + offset;
            w_u32(record + 24, value);
            w_u32(record + 28, (native_position ? native_position[1] : r_u32(position + 4)) + 96u);
            w_u32(record + 32, (native_position ? native_position[2] : r_u32(position + 8)));
            flags = r_u8(actor);
            w_u32(actor + 4, 1);
            w_u8(actor, flags | 0x40);
            sub_8002AF78(actor);
        }
        else
            w_u32(handle_slot, 0);
    }
    if ((index & 15) == 3)
    {
        group = index >> 4;
        slot = 0x8014A598u + 44u * (uint32)group;
        if (r_u32(slot) != 0)
            sub_800CD68C(slot);
    }
    return sub_800C7BF8(owner, 0x8014AB20u + 48u * (uint32)index);
}

static sint32 sub_801477E0(sint32 index, uint32 position, uint32 owner)
{
    FUNCTION_MARKER(0x801477E0u, "FULL.PARK2.OVL");
    return sf_park2_effect_queue_position_values(index, position, owner, NULL);
}

sint32 sf_park2_effect_queue_position_native(sint32 index, const uint32 position[3], uint32 owner)
{
    return sf_park2_effect_queue_position_values(index, 0, owner, position);
}

const SF_PARK2_BATCH_258 sf_park2_batch_258 = {sub_801477E0};
