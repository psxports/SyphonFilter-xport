#include <string.h>
#include "game_draft.h"
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_80086540(uint16 item, uint32 delay);

extern sint32 sub_800F1624(sint32 mode);
extern sint32 sub_800F9AA4(sint16 left, sint16 right);
extern sint32 sub_800F9B34(sint16 mode);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800C5F18u 0x800c5f18
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800C5F18(sint32 sector, sint32 channel, sint32 enqueue, sint32 context)
{
    FUNCTION_MARKER(0x800C5F18, "SCUS_942.40");
    uint32 result = r_u32(0x8011642C);
    if (!result)
        result = r_u32(0x80116430);
    if (result && !enqueue)
        return result;
    result = r_u32(0x8011642C);
    w_u32(0x8011643C, 0);
    if (!result)
        result = r_u32(0x80116430);
    if (!result)
    {
        uint8 filter[2];
        w_u32(0x8011687C, 64);
        filter[0] = 1;
        filter[1] = channel;
        w_u32(0x80116878, sector);
        w_u32(0x80116424, 0);
        w_u32(0x80116880, (uint8)channel);
        w_u32(0x80116434, 0);
        CdControlF(13, filter);
        sint32 current_sector = r_s32(0x80116878);
        return sub_800C64C0(6, current_sector);
    }
    uint32 cue = r_u32(0x80116874);
    w_u32(cue, sector);
    w_u32(cue + 4, channel);
    w_u32(cue + 8, context);
    cue += 12;
    w_u32(0x80116874, cue);
    if (cue > 0x8012237C)
        w_u32(0x80116874, 0x80122328);
    return 0x80122328;
}

// FUNCTION_MARKER 0x800C956Cu 0x800c956c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C956C(uint8 pass)
{
    FUNCTION_MARKER(0x800C956C, "SCUS_942.40");
    uint32 count = r_u32(0x80116908);
    uint32 initial_packet = r_u32(0x8012C8A0);
    uint32 index = 0;
    uint32 descriptor = 0x80128058;
    if (count)
    {
        do
        {
            uint32 stopped = r_u32(0x8011649C);
            uint8 kind = r_u8(descriptor + 4);
            if (stopped)
                break;
            if ((kind == 3 || !(pass & 1)) && (pass != 0 || kind != 3))
                sub_800D59CC(descriptor, r_u32(descriptor + 16));
            count = r_u32(0x80116908);
            ++index;
            descriptor += 20;
        } while (index < count);
    }
    return (uint16)((r_u32(0x8012C8A0) - initial_packet) / 40);
}

// FUNCTION_MARKER 0x800CD824u 0x800cd824
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CD824(uint32 callback)
{
    FUNCTION_MARKER(0x800CD824, "SCUS_942.40");
    uint32 changed = 0;
    for (uint32 index = 0; index < 3; ++index)
    {
        uint32 rectangle = r_u32(0x8012D6A4 + 244 * index);
        if (callback)
        {
            sint32 height = r_s16(rectangle + 6);
            if (height < 240)
            {
                changed = 1;
                uint16 y = r_u16(rectangle + 2);
                w_u16(rectangle + 6, height + 4);
                w_u16(rectangle + 2, y - 2);
            }
        }
        else
        {
            sint32 height = r_s16(rectangle + 6);
            uint16 raw_height = r_u16(rectangle + 6);
            if (height < 240)
            {
                do
                {
                    w_u16(rectangle + 6, raw_height + 4);
                    raw_height = r_u16(rectangle + 6);
                    uint16 y = r_u16(rectangle + 2);
                    height = r_s16(rectangle + 6);
                    w_u16(rectangle + 2, y - 2);
                } while (height < 240);
            }
        }
    }
    if (!callback)
        return 0;
    if (changed)
        return sub_800C8A9C(0x800CD824, 2, callback);
    return sf_draft_call(callback, 0, NULL);
}

// FUNCTION_MARKER 0x800C8BB0u 0x800c8bb0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800C8BB0(uint8 advance)
{
    uint32 node, generation;
    FUNCTION_MARKER(0x800C8BB0, "SCUS_942.40");
    node = r_u32(0x801164CC);
    generation = r_u32(0x8012D734);
    while (node)
    {
        uint32 timer = r_u32(node);
        uint32 next = r_u32(node + 8);
        uint32 remaining = 666;
        if (advance || r_u32(timer + 8) == 0xE0C00000)
        {
            remaining = r_u32(timer + 4) - 1;
            w_u32(timer + 4, remaining);
        }
        if (!remaining)
        {
            uint32 callback = r_u32(timer);
            w_u32(timer, 0);
            sub_800DE6E0(0x801164CC, node);
            if (r_u32(0x8012D734) == generation)
                sf_timer_callback_native(callback, r_u32(timer + 8), next);
        }
        node = next;
    }
}

// FUNCTION_MARKER 0x80080674u 0x80080674
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80080674(uint32 identity)
{
    sint32 result, count;
    uint32 index, offset, record, available;
    FUNCTION_MARKER(0x80080674u, "SCUS_942.40");
    result = r_s32(0x80116950u);
    if (result <= 0)
        return result;
    index = 0u;
    offset = 0u;
    do
    {
        record = r_u32(0x80116A8Cu) + offset;
        if (r_u32(record + 12u) == identity)
        {
            if (r_s32(record + 16u) >= 0)
                sub_800DDC34(1, 0u, 0x80012350u, 387);
            record = r_u32(0x80116A8Cu) + offset;
            if (r_u32(record + 16u) == 1u)
            {
                available = r_u32(0x80116A50u);
                w_u32(0x80116A50u, available - 1u);
            }
            w_u32(record + 16u, 0u);
        }
        count = r_s32(0x80116950u);
        ++index;
        result = (sint32)index < count;
        offset += 20u;
    } while (result);
    return result;
}

// FUNCTION_MARKER 0x80048354u 0x80048354
static sint32 sf_motion_state_update_values(uint32 state, uint32 target, const uint32 *native_position)
{
    uint32 end_x, end_y, end_z, start_x, start_y, start_z, fourth;
    end_x = (native_position ? native_position[0] : r_u32(target));
    end_y = (native_position ? native_position[1] : r_u32(target + 4));
    end_z = (native_position ? native_position[2] : r_u32(target + 8));
    fourth = (native_position ? native_position[3] : r_u32(target + 12));
    w_u32(state + 64, end_x);
    w_u32(state + 68, end_y);
    w_u32(state + 72, end_z);
    w_u32(state + 76, fourth);
    end_x = r_u32(state + 64);
    start_x = r_u32(state);
    end_y = r_u32(state + 68);
    start_y = r_u32(state + 4);
    w_u32(state + 80, end_x - start_x);
    end_z = r_u32(state + 72);
    start_z = r_u32(state + 8);
    w_u32(state + 84, end_y - start_y);
    end_x = r_u32(state + 80);
    w_u32(state + 88, end_z - start_z);
    end_y = r_u32(state + 84);
    w_u32(state + 80, end_x << 12);
    end_z = r_u32(state + 88);
    w_u32(state + 84, end_y << 12);
    w_u32(state + 88, end_z << 12);
    end_x = r_u32(state + 80);
    end_y = r_u32(state + 84);
    end_z = r_u32(state + 88);
    fourth = r_u32(state + 92);
    w_u32(state + 96, end_x);
    w_u32(state + 100, end_y);
    w_u32(state + 104, end_z);
    w_u32(state + 108, fourth);
    end_x = r_u32(state + 96);
    start_x = r_u32(state + 32);
    start_y = r_u32(state + 36);
    start_z = r_u32(state + 40);
    w_u32(state + 112, end_x - start_x);
    end_y = r_u32(state + 100);
    end_z = r_u32(state + 104);
    w_u32(state + 116, end_y - start_y);
    w_u32(state + 120, end_z - start_z);
    return 1;
}

// FUNCTION_MARKER 0x8008CD00u 0x8008cd00
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80048354(uint32 state, uint32 target)
{
    FUNCTION_MARKER(0x80048354, "SCUS_942.40");
    return sf_motion_state_update_values(state, target, NULL);
}

sint32 sf_motion_state_update_native(uint32 state, const uint32 position[4])
{
    return sf_motion_state_update_values(state, 0, position);
}

static sint32 sf_item_message_values(uint32 text, sint32 index, const char *native_text)
{
    uint32 slot = 0x80121764 + ((uint32)index << 1);
    uint32 checksum, stored, length, result;
    uint16 handle;
    handle = r_u16(slot);
    if (sub_80086104(handle))
    {
        checksum = (native_text ? sf_text_checksum_native(native_text) : sub_800865BC(text));
        stored = r_u8(0x8012179C + (uint32)index);
        if (stored == (checksum & 0xFF))
        {
            length = (native_text ? (uint32)strlen(native_text) : sub_800EC8A4(text));
            handle = r_u16(slot);
            sub_80086540(handle, (length << 1) + 24);
            return 0;
        }
        sub_80086018(r_u16(slot));
    }
    result = (native_text ? sf_timed_text_native(native_text, 0) : sub_80085D04(text, 0));
    w_u16(slot, result);
    result = (native_text ? sf_text_checksum_native(native_text) : sub_800865BC(text));
    w_u8(0x8012179C + (uint32)index, result);
    return result;
}

sint32 sub_8008CD00(uint32 text, sint32 index)
{
    FUNCTION_MARKER(0x8008CD00u, "SCUS_942.40");
    return sf_item_message_values(text, index, NULL);
}

sint32 sf_item_message_native(const char *text, sint32 index)
{
    return sf_item_message_values(0, index, text);
}

// FUNCTION_MARKER 0x800DFF9Cu 0x800dff9c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_archive_name_output(uint32 handle, sint32 index, uint32 output, uint32 *native_output)
{
    if (!handle)
        return 1;
    uint32 archive = r_u32(handle);
    if (!archive || (!output && !native_output))
        return 1;
    if (index < 0)
        return 14;
    if (index >= r_s32(archive + 4u))
        return 14;
    uint32 offset = 0;
    if (index > 0)
    {
        uint32 cursor = archive + r_u32(archive + 12u);
        for (sint32 skipped = 0; skipped < index; ++skipped)
        {
            uint8 character = r_u8(cursor);
            ++cursor;
            ++offset;
            if (character)
            {
                archive = r_u32(handle);
                uint32 names = archive + r_u32(archive + 12u);
                uint32 scan = names + offset;
                do
                {
                    character = r_u8(scan);
                    ++scan;
                    ++cursor;
                    ++offset;
                } while (character);
            }
        }
    }
    archive = r_u32(handle);
    uint32 names = archive + r_u32(archive + 12u);
    if (native_output)
        *native_output = names + offset;
    else
        w_u32(output, names + offset);
    return 0;
}

sint32 sub_800DFF9C(uint32 handle, sint32 index, uint32 output)
{
    FUNCTION_MARKER(0x800DFF9Cu, "SCUS_942.40");
    return sf_archive_name_output(handle, index, output, NULL);
}

sint32 sf_archive_name_native(uint32 archive, sint32 index, uint32 *output)
{
    return sf_archive_name_output(archive, index, 0, output);
}

uint32 sub_800C77F4(uint32 target, sint32 mode, uint32 cancellation, uint32 argument)
{
    FUNCTION_MARKER(0x800C77F4, "SCUS_942.40");
    return sf_protected_call_native(target, mode, cancellation, argument);
}

// FUNCTION_MARKER 0x80023214u 0x80023214
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80023214(uint32 entity, sint32 mode)
{
    uint32 controller;
    FUNCTION_MARKER(0x80023214u, "SCUS_942.40");
    if (r_u32(entity + 16u))
        sub_80028A98(r_s16(entity + 2u));
    else
        sub_800288BC(r_s16(entity + 2u), 0x801097D4u, 0x80129A90u, 20);
    controller = r_u32(entity + 16u);
    w_u8(controller + 8u, 1);
    if (mode == 2)
    {
        w_u8(r_u32(entity + 16u) + 9u, 3);
        return 3;
    }
    if (mode == 1)
    {
        w_u8(r_u32(entity + 16u) + 9u, 2);
        return 2;
    }
    if (mode == 0)
    {
        controller = r_u32(entity + 16u);
        w_u8(controller + 9u, 1);
        return (sint32)controller;
    }
    if (mode == 4)
        w_u8(r_u32(entity + 16u) + 9u, 4);
    return 4;
}

static void sf_sector_position_core(uint32 sector, uint32 guest_position, uint8 *native_position)
{
    uint32 absolute = sector + 150;
    uint32 seconds = absolute / 75;
    uint32 frames = absolute % 75;
    uint32 minutes = seconds / 60;
    uint8 frame_bcd, second_bcd, minute_bcd;
    seconds %= 60;
    frame_bcd = 16 * (frames / 10) + frames % 10;
    second_bcd = 16 * (seconds / 10) + seconds % 10;
    minute_bcd = 16 * (minutes / 10) + minutes % 10;
    if (native_position)
    {
        native_position[2] = frame_bcd;
        native_position[1] = second_bcd;
        native_position[0] = minute_bcd;
    }
    else
    {
        w_u8(guest_position + 2, frame_bcd);
        w_u8(guest_position + 1, second_bcd);
        w_u8(guest_position, minute_bcd);
    }
}

uint32 sub_800C618C(sint32 sector, uint32 position)
{
    FUNCTION_MARKER(0x800C618C, "SCUS_942.40");
    sf_sector_position_core((uint32)sector, position, NULL);
    return position;
}

void sf_sector_position_native(uint32 sector, uint8 position[3])
{
    sf_sector_position_core(sector, 0, position);
}

// FUNCTION_MARKER 0x8008BFECu 0x8008bfec
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8008BFEC(sint32 index)
{
    uint32 current = index, count, source, destination, value, offset, next_offset;
    FUNCTION_MARKER(0x8008BFEC, "SCUS_942.40");
    count = r_u32(0x80116840) - 1;
    w_u32(0x80116840, count);
    if ((sint32)current < (sint32)count)
    {
        source = 0x80121738 + ((current + 1) << 3);
        destination = 0x80121738 + (current << 3);
        do
        {
            value = r_u16(source);
            w_u16(destination, value);
            value = r_u8(source + 2);
            w_u8(destination + 2, value);
            value = r_u8(source + 3);
            w_u8(destination + 3, value);
            value = r_u16(source + 4);
            ++current;
            w_u16(destination + 4, value);
            value = r_u16(source + 6);
            source += 8;
            w_u16(destination + 6, value);
            count = r_u32(0x80116840);
            destination += 8;
        } while ((sint32)current < (sint32)count);
    }
    offset = r_u32(0x80116840) << 3;
    w_u8(0x8012173A + offset, 0);
    next_offset = r_u32(0x80116840) << 3;
    w_u16(0x80121738 + offset, 0xFFFF);
    w_u8(0x8012173B + next_offset, 0);
    offset = r_u32(0x80116840) << 3;
    w_u16(0x8012173C + offset, 0);
    w_u16(0x8012173E + offset, 0);
    return offset;
}

// FUNCTION_MARKER 0x800C484Cu 0x800c484c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800C484C(sint16 kind, uint32 owner, sint16 index)
{
    FUNCTION_MARKER(0x800C484C, "SCUS_942.40");
    uint32 task = r_u32(0x801163F0);
    if (!task)
        return 0;
    if (r_s16(task + 2) == index && r_s16(task) == kind && r_u32(task + 4) == owner)
        return task;
    if (!r_u32(task + 24))
        return 0;
    do
    {
        task = r_u32(task + 24);
        if (task && r_s16(task + 2) == index && r_s16(task) == kind && r_u32(task + 4) == owner)
            return task;
    } while (r_u32(task + 24));
    return 0;
}

// FUNCTION_MARKER 0x8007EB38u 0x8007eb38
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_actor_aim_direction_values(uint32 actor, uint32 direction, uint8 mode, const sint32 *native_direction)
{
    sint32 index = sf_aim_record_admit_native(actor, &mode);
    uint32 offset;
    uint32 target;
    uint32 words[4];
    uint32 component;
    if (index < 0)
        return index;
    offset = 96u * (uint32)index;
    w_u32(0x8011F3A4u + offset, mode ? 10u : 0u);
    w_u8(0x8011F3A0u + offset, 1u);
    target = 0x8011F3A8u + offset;
    for (component = 0u; component < 4u; ++component)
        words[component] = (native_direction ? native_direction[component] : r_u32(direction + 4u * component));
    for (component = 0u; component < 4u; ++component)
        w_u32(target + 4u * component, words[component]);
    return sub_800C720C(target, target);
}

sint32 sub_8007EB38(uint32 actor, uint32 direction, uint8 mode)
{
    FUNCTION_MARKER(0x8007EB38u, "SCUS_942.40");
    return sf_actor_aim_direction_values(actor, direction, mode, NULL);
}

sint32 sf_actor_aim_direction_native(uint32 actor, const sint32 direction[4], uint8 mode)
{
    return sf_actor_aim_direction_values(actor, 0, mode, direction);
}

// FUNCTION_MARKER 0x800C2C94u 0x800c2c94
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C2C94(sint16 bank, sint16 volume)
{
    FUNCTION_MARKER(0x800C2C94, "SCUS_942.40");
    if (bank == -1)
        return sub_800C2C68();
    if (bank != r_s16(0x801163F4))
    {
        sub_800F9CF4();
        sub_800F9AA4(0, 0);
        sub_800F9B34(bank);
        sub_800F1624(bank);
        w_u16(0x80116400, 1);
        sub_800F9D14();
        w_u16(0x801163F4, bank);
    }
    sint16 pending = r_s16(0x80116400);
    w_u16(0x801163F6, volume);
    if (pending)
        return pending;
    return sub_800C2C38();
}

// FUNCTION_MARKER 0x80097ED8u 0x80097ed8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80097ED8(uint32 polygon, uint32 output)
{
    FUNCTION_MARKER(0x80097ED8, "SCUS_942.40");
    uint32 count = r_u32(polygon);
    w_u32(output, count);
    sint32 current_count = r_s32(polygon);
    uint32 index = 0;
    uint32 source = polygon;
    uint32 destination = output;
    while ((sint32)index < current_count)
    {
        sint32 x = r_s16(r_u32(source + 20));
        w_u32(destination + 4, x);
        sint32 y = r_s16(r_u32(source + 20) + 2);
        w_u32(destination + 8, y);
        uint32 vertex = r_u32(source + 20);
        ++index;
        sint32 z = r_s16(vertex + 4);
        source += 4;
        w_u32(destination + 12, z);
        current_count = r_s32(polygon);
        destination += 16;
    }
    sint32 normal_x = r_s16(r_u32(polygon + 8));
    w_u32(output + 68, normal_x);
    sint32 normal_y = r_s16(r_u32(polygon + 8) + 2);
    w_u32(output + 72, normal_y);
    sint32 normal_z = r_s16(r_u32(polygon + 8) + 4);
    w_u8(output + 84, 1);
    w_u32(output + 76, normal_z);
    return 1;
}

// FUNCTION_MARKER 0x800C2B84u 0x800c2b84
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800C2B84(uint32 resource, sint16 index)
{
    FUNCTION_MARKER(0x800C2B84, "SCUS_942.40");
    if (index == -1)
        return -1;
    if (r_u8(resource + 12) - 1 < index)
        return 0;
    uint32 records = r_u32(resource + 4);
    if ((r_u16(records + index * 24) & 31) == 11)
        ++index;
    uint32 row = records + index * 24;
    uint16 kind = r_u16(row) & 31;
    if (kind == 1)
        return 1;
    if (kind == 2)
        return r_u8(row + 5) == 0;
    return 0;
}

// FUNCTION_MARKER 0x80019954u 0x80019954
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80019954(sint32 object)
{
    uint32 context = object;
    uint32 callback;
    FUNCTION_MARKER(0x80019954, "SCUS_942.40");
    /* native call frames replace the original scratchpad stack switches */
    sub_80019D60(context);
    sub_80019DBC(object);
    callback = r_u32(r_u32(context + 8) + 4);
    sf_motion_update_callback_native(callback, context);
    sub_80019F24(object);
    callback = r_u32(r_u32(context + 8) + 8);
    sf_motion_update_callback_native(callback, context);
    return sub_80019E18(context);
}

// FUNCTION_MARKER 0x8001CB20u 0x8001cb20
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8001CB20(uint8 enabled, uint32 context, uint32 target, uint8 mode)
{
    uint32 selected;
    FUNCTION_MARKER(0x8001CB20u, "SCUS_942.40");
    if (sub_8001C780(2, enabled, &selected) == 1)
    {
        if (context)
            w_u32(0x80119194u, context);
        if (target)
            w_u32(0x80119198u, target);
        sub_8001B584((sint32)selected, enabled, (sint8)mode);
    }
    sub_8001C838(2, (sint8)enabled);
    return 1;
}

// FUNCTION_MARKER 0x8001C780u 0x8001c780
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8001C780(sint32 kind, uint8 enabled, uint32 *selected)
{
    uint32 flags, mask;
    sint32 priority;
    FUNCTION_MARKER(0x8001C780u, "SCUS_942.40");
    mask = 1u << ((uint32)kind & 31);
    flags = r_u32(0x801191F8);
    if (enabled)
        w_u32(0x801191F8, flags | mask);
    else
    {
        if ((flags & mask) == 0)
            return 0;
        w_u32(0x801191F8, flags & ~mask);
    }
    for (priority = 12; priority >= 0; --priority)
    {
        flags = r_u32(0x801191F8);
        if (flags & (1u << priority))
        {
            uint32 table, value;
            if (kind < priority)
                return 0;
            table = r_u32(0x8011920C);
            value = r_u32(table + 4u * (uint32)priority);
            *selected = value;
            return 1;
        }
    }
    return 0;
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_8004C654_stage1(sint32 input1, sint32 *output2);

// FUNCTION_MARKER 0x8004C654u 0x8004c654
sint32 sub_8004C654(sint32 A0, sint32 a2)
{
    FUNCTION_MARKER(0x8004C654u, "SCUS_942.40");
    uint32 active = r_u32(0x80115E80u);
    uint32 color = (uint32)a2;
    uint32 shift, red, green, blue;
    w_u32(0x801166D0u, (uint32)A0);
    if (active && r_u32(0x80115FB8u) == 12u)
        color = ((((color >> 16u) & 255u) + ((color >> 8u) & 255u) + (color & 255u)) >> 2u) << 8u;
    w_u32(0x801166D4u, color);
    xport_gte_write_data(30u, (uint32)A0);
    shift = (31u - xport_gte_read_data(31u)) & 31u;
    red = color & 0xFF0000u;
    red = ((red - (red >> 2u)) >> shift) & 0xFF0000u;
    green = color & 0xFF00u;
    green = ((green - (green >> 2u)) >> shift) & 0xFF00u;
    blue = color & 255u;
    blue = ((blue - (blue >> 2u)) >> shift) & 255u;
    w_u32(0x801166D8u, red | green | blue);
    return (sint32)blue;
}

// FUNCTION_MARKER 0x80085E04u 0x80085e04
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80085E04(uint32 text, uint32 packets, sint16 x, sint16 y)
{
    FUNCTION_MARKER(0x80085E04, "SCUS_942.40");
    uint16 position[2];
    uint16 item;
    uint32 object;
    uint32 flags;
    position[0] = x;
    position[1] = y;
    if (!packets)
        return 0xFFFF;
    item = sf_text_layout_native(0, text, 0xFFFFFFFF, packets, &position[0], &position[1]);
    if (item == 0xFFFF)
        return item;
    sub_800834D8();
    object = sub_80083584(item);
    sub_800DE5E0(0x801160D8, object);
    object = sub_80083584(item);
    flags = r_u8(object + 20);
    w_u8(object + 20, flags & 0x7F);
    return item;
}

static sint32 sf_interface_palette_values(uint32 texture, const SF_TEXTURE_RESOURCE *native_texture)
{
    uint32 source, length, index;
    uint16 coordinate, width, colour;
    coordinate = (native_texture ? (uint16)native_texture->palette.x : r_u16(texture + 28));
    w_u16(0x80116680, coordinate);
    coordinate = (native_texture ? (uint16)native_texture->palette.y : r_u16(texture + 30));
    w_u16(0x80116682, coordinate);
    width = (native_texture ? (uint16)native_texture->palette.w : r_u16(texture + 32));
    w_u16(0x80116684, width);
    coordinate = (native_texture ? (uint16)native_texture->palette.h : r_u16(texture + 34));
    w_u16(0x80116686, coordinate);
    source = (native_texture ? native_texture->palette_data : r_u32(texture + 36));
    length = (uint32)((sint32)(sint16)width * 2);
    if (length != 0)
        memcpy(psx_addr(0x8011BCD0, length), psx_addr(source, length), length);
    for (index = 0; index < 256; ++index)
    {
        uint32 address = 0x8011BCD0 + index * 2;
        colour = r_u16(address);
        if ((colour & 0x7FFF) != 0)
            w_u16(address, colour | 0x8000);
    }
    colour = r_u16(0x8011BE6A) & 0x7FFF;
    w_u16(0x8011BE6A, colour);
    return colour;
}

sint32 sub_8003FD24(sint32 texture)
{
    FUNCTION_MARKER(0x8003FD24, "SCUS_942.40");
    return sf_interface_palette_values((uint32)texture, NULL);
}

void sf_interface_palette_native(const SF_TEXTURE_RESOURCE *texture)
{
    if (!texture)
        abort();
    sf_interface_palette_values(0, texture);
}

// FUNCTION_MARKER 0x80016F90u 0x80016f90
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80016F90(sint32 mode)
{
    FUNCTION_MARKER(0x80016F90, "SCUS_942.40");
    uint32 callback_state;
    switch (mode)
    {
        case 0:
            sub_80044848(1);
            return sub_800CD9F4(0x80016F88);
        case 1:
            sub_80044848(0);
            return sub_800CDA34(0x80016F88);
        case 2:
            sub_80044848(0);
            return sub_800CDA34(0);
        case 3:
            sub_800CD9F4(0);
            callback_state = r_u32(0x80116984);
            if (callback_state)
                return (sint32)callback_state;
            return sub_80044848(1);
        default:
            return 3;
    }
}

// FUNCTION_MARKER 0x8003B1FCu 0x8003b1fc
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8003B1FC(void)
{
    uint32 status = 0u;
    uint32 index, selected, target, argument;
    FUNCTION_MARKER(0x8003B1FCu, "SCUS_942.40");
    if (r_u8(0x801166A8u) != 0u)
    {
        for (index = 1u; index < 8u; ++index)
        {
            selected = r_u32(0x80115F3Cu);
            target = r_u32(0x80011B8Cu + 4u * (index - 1u));
            argument = index == selected;
            status |= sf_draft_call(target, 1u, &argument);
        }
        if ((status & 0xFFu) == 0u)
        {
            selected = r_u32(0x80115F3Cu);
            w_u8(0x801166A8u, 0u);
            w_u32(0x80116984u, selected);
        }
    }
    sub_8003DB64();
    return status & 0xFFu;
}

// FUNCTION_MARKER 0x800DB558u 0x800db558
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_transform_allocate_output(uint32 output, uint32 *native_output)
{
    uint32 object, first, second, third;
    object = sub_800DE414(36);
    if (native_output)
        *native_output = object;
    else
        w_u32(output, object);
    if (!object)
        return 3;
    first = r_u32(0x8010E1EC);
    second = r_u32(0x8010E1F0);
    third = r_u32(0x8010E1F4);
    w_u32(object, first);
    w_u32(object + 4, second);
    w_u32(object + 8, third);
    first = r_u32(0x8010E1F8);
    second = r_u32(0x8010E1FC);
    third = r_u32(0x8010E200);
    w_u32(object + 12, first);
    w_u32(object + 16, second);
    w_u32(object + 20, third);
    first = r_u32(0x8010E204);
    second = r_u32(0x8010E208);
    w_u32(object + 24, first);
    w_u32(object + 28, second);
    object = native_output ? *native_output : r_u32(output);
    w_u32(object + 32, 0);
    return 0;
}

sint32 sub_800DB558(sint32 a1)
{
    FUNCTION_MARKER(0x800DB558, "SCUS_942.40");
    return sf_transform_allocate_output((uint32)a1, NULL);
}

sint32 sf_transform_allocate_native(uint32 *output)
{
    return sf_transform_allocate_output(0, output);
}

// FUNCTION_MARKER 0x800CBBD8u 0x800cbbd8
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CBBD8(uint32 model)
{
    FUNCTION_MARKER(0x800CBBD8, "SCUS_942.40");
    uint32 offset = r_u32(model + 8);
    sint32 count = r_s32(model + 4);
    uint32 entry = model + (offset << 2) + 36;
    uint32 total = 0;
    for (sint32 index = 0; index < count; ++index)
    {
        uint32 amount = r_u32(entry + 8);
        uint32 stride = r_u32(entry);
        total += amount;
        entry += stride;
    }
    if (r_s16(0x80116942) < (sint32)total)
        w_u16(0x80116942, total);
    if (r_u32(model + 4) != 15)
        return 15;
    uint32 result = model + r_u32(model + 20);
    w_u32(result + 420, 0xFFFFFFCD);
    w_u32(result + 436, 0xFFFFFFF6);
    result = model + r_u32(model + 20);
    w_u32(result + 452, 0xFFFFFFEC);
    w_u32(result + 468, 20);
    return result;
}

// FUNCTION_MARKER 0x80031E7Cu 0x80031e7c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80031E7C(void)
{
    sint32 previous, identity;
    uint32 target = 0;
    uint8 enabled = 0;
    FUNCTION_MARKER(0x80031E7Cu, "SCUS_942.40");
    previous = sub_800354D8();
    if (r_u8(0x80116B7Cu))
    {
        identity = r_s16(r_u32(r_u32(0x80116B9Cu) + 20u));
        if (identity >= 0)
        {
            target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
            enabled = 1;
        }
    }
    sub_8001CB20(enabled, 0, target, 0);
    if (previous == 6)
        return sub_8003545C(6);
    return 6;
}

// FUNCTION_MARKER 0x8001CA84u 0x8001ca84
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8001CA84(uint8 enabled, uint32 object, sint8 reset)
{
    uint32 selected;
    FUNCTION_MARKER(0x8001CA84, "SCUS_942.40");
    if (sub_8001C780(1, enabled, &selected) == 1)
    {
        if (object != 0)
            w_u32(0x80119194, object);
        sub_8001B584((sint32)selected, enabled, reset);
    }
    sub_8001C838(1, enabled);
    return 1;
}

// FUNCTION_MARKER 0x800CB994u 0x800cb994
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CB994(uint32 object, sint32 identity)
{
    FUNCTION_MARKER(0x800CB994, "SCUS_942.40");
    uint32 record = sub_800CB6DC(object, identity);
    if (!record)
        return 45;
    if (r_s32(record + 32) < 0)
    {
        uint32 callback = r_u32(record + 28);
        if (callback)
        {
            uint32 arguments[3];
            arguments[0] = object;
            arguments[1] = 0x80000000;
            arguments[2] = r_u32(record + 36);
            sf_draft_call(callback, 3, arguments);
        }
    }
    sub_800DE6E0(object + 32, r_u32(record));
    w_u16(record + 4, 0xFFFF);
    uint32 flags = r_u32(record + 8);
    w_u32(record, 0);
    w_u32(record + 44, 0xFFFFFFFF);
    w_u32(record + 8, flags & 0xAFFFFFFF);
    return 0;
}
