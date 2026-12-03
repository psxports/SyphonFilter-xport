#include "game_draft.h"
#include "batch.h"
#include "psx_spu.h"
#include <stdlib.h>
#include <stdio.h>

void sub_80017890(void);
sint32 sub_80017844(void);
uint32 sub_80084CC0(uint8 window, sint32 mode);
uint32 sub_800861AC(uint16 item, uint8 enabled);
void sub_800C2AA8(uint32 resource);
sint32 sub_800818D8(void);

uint32 sub_800D8EB0(uint32 object, uint32 output)
{
    FUNCTION_MARKER(0x800D8EB0, "SCUS_942.40");
    if (!object)
        return 1;
    uint32 value = r_u32(object + 12);
    w_u32(output, value);
    return 0;
}

uint32 sf_model_transform_native(uint32 object, uint32 *transform)
{
    if (!object)
        return 1;
    *transform = r_u32(object + 12);
    return 0;
}

uint32 sub_80016D34(uint32 entity)
{
    FUNCTION_MARKER(0x80016D34, "SCUS_942.40");
    uint16 count;
    sint32 offset;
    if (r_s16(0x80115CB2) >= 30)
        sub_800DDC34(1, 0, 0x800100FC, 415);
    count = r_u16(0x80115CB2);
    offset = 4 * (sint16)count;
    w_u16(0x80115CB2, count + 1);
    w_u32(0x80118330 + (uint32)offset, entity);
    return offset;
}

uint32 sub_80022D10(uint32 entity, uint32 request, uint32 mode, uint8 pingpong, sint16 first, sint16 last, uint8 *changed)
{
    uint32 body, auxiliary, vertices = 0u, model = 0u, table, vertex, object;
    sint32 speed, distance, minimum, maximum, index, amount;
    sint32 position[3], target[3], direction[3];
    FUNCTION_MARKER(0x80022D10u, "SCUS_942.40");
    body = r_u32(entity + 12u);
    if (!body)
        sub_800DDC34(1, 0u, 0x8001026Cu, 467);
    if ((uint8)sf_path_record_native(r_s16(entity + 2u), &auxiliary, &vertices) != 1u)
        sub_800DDC34(1, 0u, 0x8001026Cu, 471);
    object = r_u32(entity + 8u);
    speed = r_s32(body + 384u);
    if (sf_model_transform_native(object, &model))
        return 0u;
    if (sf_model_position_native(model, 0, position))
        return 0u;
    index = r_s32(body + 356u);
    table = r_u32(vertices + 4u);
    target[0] = r_s16(table + ((uint32)index << 3));
    index = r_s32(body + 356u);
    table = r_u32(vertices + 4u);
    target[1] = r_s16(table + ((uint32)index << 3) + 2u);
    index = r_s32(body + 356u);
    table = r_u32(vertices + 4u);
    vertex = table + ((uint32)index << 3) + 4u;
    target[2] = r_s16(vertex);
    sf_vector_distance_native(position, target, &distance);
    minimum = first == -1 ? 0 : first;
    maximum = last;
    *changed = 0u;
    if (last == -1)
        maximum = (sint32)(r_u32(vertices) - 1u);
    if (speed >= distance)
    {
        if (pingpong)
        {
            if (!r_u32(body + 364u))
            {
                index = (sint32)(r_u32(body + 356u) + 1u);
                w_u32(body + 356u, (uint32)index);
                if (maximum < index)
                {
                    *changed = 1u;
                    w_u32(body + 356u, (uint32)maximum);
                    w_u32(body + 364u, 1u);
                }
            }
            else
            {
                index = (sint32)(r_u32(body + 356u) - 1u);
                w_u32(body + 356u, (uint32)index);
                if (index < minimum)
                {
                    *changed = 1u;
                    w_u32(body + 356u, (uint32)minimum);
                    w_u32(body + 364u, 0u);
                }
            }
        }
        else
        {
            if (!r_u32(body + 364u))
            {
                index = (sint32)(r_u32(body + 356u) + 1u);
                w_u32(body + 356u, (uint32)index);
                if (maximum < index)
                {
                    *changed = 1u;
                    w_u32(body + 356u, (uint32)minimum);
                    sub_80022AA8((sint32)entity, minimum);
                }
            }
            else
            {
                index = (sint32)(r_u32(body + 356u) - 1u);
                w_u32(body + 356u, (uint32)index);
                if (index < minimum)
                {
                    *changed = 1u;
                    w_u32(body + 356u, (uint32)maximum);
                    sub_80022AA8((sint32)entity, maximum);
                }
            }
            if (sf_model_position_native(model, 0, position))
                return 0u;
        }
        sf_vector_distance_native(position, target, &distance);
        w_u32(body + 360u, 0u);
    }
    else
        w_u32(body + 360u, r_u32(body + 360u) + 1u);
    if (*changed)
    {
        w_u32(body + 388u, (uint32)target[0] - (uint32)position[0]);
        w_u32(body + 392u, (uint32)target[1] - (uint32)position[1]);
        w_u32(body + 396u, (uint32)target[2] - (uint32)position[2]);
    }
    else
    {
        direction[0] = (sint32)((uint32)target[0] - (uint32)position[0]);
        direction[1] = (sint32)((uint32)target[1] - (uint32)position[1]);
        direction[2] = (sint32)((uint32)target[2] - (uint32)position[2]);
        sf_vector_normalize_native(direction);
        amount = speed < distance ? speed : distance;
        w_u32(body + 388u, (uint32)sub_800C6D4C(direction[0], amount));
        w_u32(body + 392u, (uint32)sub_800C6D4C(direction[1], amount));
        w_u32(body + 396u, (uint32)sub_800C6D4C(direction[2], amount));
    }
    if (r_u32(body + 388u) || r_u32(body + 392u) || r_u32(body + 396u))
    {
        if (mode == 2u)
            sub_800DD0DC((sint32)r_u32(r_u32(entity + 8u) + 12u), 0u, body + 388u, 0);
        sub_80016D34(entity);
    }
    return 1u;
}

sint32 sub_80017778(void)
{
    FUNCTION_MARKER(0x80017778u, "SCUS_942.40");
    sub_8006C7CC();
    sub_8003B030();
    return sub_80016184(3);
}

sint32 sub_8001625C(void)
{
    sint32 result;
    FUNCTION_MARKER(0x8001625Cu, "SCUS_942.40");
    result = r_u8(0x80116944u);
    if (!result)
    {
        result = sub_8001C950();
        if (result != 11)
            return sub_80016F90(0);
    }
    return result;
}

uint32 sub_800173EC(void)
{
    SF_MOVIE_REQUEST request = {0};
    uint32 name;
    FUNCTION_MARKER(0x800173ECu, "SCUS_942.40");
    name = r_u32(0x80102D1Cu + 4u * (uint32)r_s16(0x80130C88u));
    const char *name_view = sf_file_string_native(name);
    if (!name_view || strlen(name_view) + sizeof("\\SOL\\") > sizeof(request.path))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800173EC: movie request name exceeds path capacity\n"));
        abort();
    }
    sf_sprintf_one_string_native(request.path, 0x80115D60u, name);
    request.width = 320;
    request.height = 240;
    request.y = 40;
    request.x = 0;
    request.flag = 1u;
    request.event = 0u;
    return sf_movie_request_native(&request);
}

uint32 sub_8014C834(void)
{
    char data_path[32];
    char overlay_path[24];
    uint32 name;
    uint32 data;
    sint16 level;
    sint16 value = 392;
    uint32 result;
    FUNCTION_MARKER(0x8014C834u, "FULL.INIT.OVL");
    name = r_u32(0x80102D1Cu + 4u * (uint32)(sint32)r_s16(0x80130C88u));
    sf_sprintf_two_strings_native(data_path, 0x8014C21Cu, name, name);
    w_u32(0x80116A60u, 0x8012F148u);
    sub_80015850(data_path, 0x80116A60u, 2048u);
    name = r_u32(0x801545F4u + 4u * (uint32)(sint32)r_s16(0x80130C88u));
    sf_sprintf_one_string_native(overlay_path, 0x8014C22Cu, name);
    sub_80015A00(overlay_path, 0x80146630u, 1u);
    data = r_u32(0x80116A60u);
    sub_800CD808(r_s16(data + 78u), r_s16(data + 80u));
    level = r_s16(0x80130C88u);
    if (level == 6)
    {
        value = 456;
        result = 6;
    }
    else if ((uint16)(level - 11) < 2u)
    {
        value = 456;
        result = 1;
    }
    else
    {
        if (level == 13)
            value = 456;
        result = 13;
    }
    sub_800CD818(value);
    return result;
}

uint32 sub_80145ACC(void)
{
    uint32 time, started, active, deadline;
    FUNCTION_MARKER(0x80145ACC, "FULL.MENU.OVL");
    time = r_u32(0x801169A4);
    started = r_u32(0x8014628C);
    if (time < started)
    {
        sub_80145354();
        active = r_u32(0x801164AC);
        if (active != 0)
        {
            sub_80044848(0);
            active = r_u32(0x801164AC);
        }
    }
    else
        active = r_u32(0x801164AC);
    if (active == 0)
    {
        sub_80044848(4);
        sub_80144F1C();
        w_u32(0x80146290, r_u32(0x801169A4));
    }
    time = r_u32(0x801169A4);
    deadline = r_u32(0x80146290);
    if (time == deadline)
        sub_8014573C(0xFFFFFFFF);
    time = r_u32(0x801169A4);
    started = r_u32(0x8014628C);
    if (time < started)
        return 7;
    if (r_u32(0x8014629C) == 7)
        sub_8013E664();
    if (r_u32(0x8014647C) != 0 || r_u32(0x80146480) != 0)
        sub_80144C18();
    sub_80142950();
    sub_80086830();
    return sub_8003B1FC();
}

sint32 sub_80014CF0(void)
{
    uint8 window;
    FUNCTION_MARKER(0x80014CF0u, "SCUS_942.40");
    window = r_u8(0x80115C89u);
    if (window != 255u)
    {
        sub_80084BD8(window);
        w_u8(0x80115C89u, 255u);
    }
    return 255;
}

uint32 sub_80015CF0(uint32 short_name, uint32 priority, uint32 callback)
{
    char filename[24];
    uint32 index;
    uint8 character;
    FUNCTION_MARKER(0x80015CF0, "SCUS_942.40");
    sub_80016020(9);
    w_u8(0x801169F0, 0);
    w_u8(0x80116940, 0);
    w_u32(0x80116B04, callback);
    w_u16(0x80116978, 0);
    sub_80016F90(3);
    sub_800CA780(1, priority, 0x80015CE0);
    sub_8006C7CC();
    w_u16(0x8012D97A, r_u16(0x8012D97A) & 0xFFFE);
    if (!short_name)
    {
        w_u8(0x801169F0, 1);
        return 1;
    }
    sf_overlay_name_native(filename, short_name);
    index = 0;
    do
    {
        character = filename[index];
        w_u8(0x8013C720 + index, character);
        ++index;
    } while (character);
    return sub_80015BEC(filename, 0x80015CD0);
}

static void sf_transition_callback_native(uint32 callback)
{
    if (callback == 0x80015CA0)
        sub_80015CA0();
    else
        sf_scene_callback_native(callback);
}

void sub_80015DC8(void)
{
    uint16 previous, next;
    uint8 started;
    FUNCTION_MARKER(0x80015DC8, "SCUS_942.40");
    previous = r_u16(0x80116978);
    started = r_u8(0x80116940);
    next = previous + 1;
    w_u16(0x80116978, next);
    if (!started && (sint16)next >= 31)
    {
        w_u8(0x80116940, 1);
        sub_800CA718();
    }
    else if (r_s16(0x80116978) >= 76)
    {
        sf_overlay_load_guest_native(0x8013C720, 0x8013D630, 0);
        w_u8(0x801169F0, 1);
    }
    if (!r_u8(0x801169F0))
        return;
    if (!r_u8(0x80116940))
        return;
    sf_transition_callback_native(r_u32(0x80116B04));
}

void sub_80016DA0(uint32 entity)
{
    FUNCTION_MARKER(0x80016DA0, "SCUS_942.40");
    uint32 body = r_u32(entity + 12);
    uint32 model, position[3];
    if (!body)
        return;
    if (!r_u32(body + 388) && !r_u32(body + 392) && !r_u32(body + 396))
        return;
    model = r_u32(r_u32(entity + 8) + 12);
    position[0] = r_u32(model + 20);
    position[1] = r_u32(model + 24);
    position[2] = r_u32(model + 28);
    position[1] = 0 - position[1];
    position[0] += r_u32(body + 388);
    position[1] += r_u32(body + 392);
    position[2] += r_u32(body + 396);
    sf_model_set_position_native(model, 0, position);
}

static uint8 sf_text_notice_window_native(void)
{
    uint8 window = sub_80084998(-140, -6, 280, 25);
    sub_80084CC0(window, 0);
    return window;
}

static void sf_text_notice_finish_native(uint16 item)
{
    sub_80086E44(item, 255, 255, 255);
    sub_800861AC(item, 1);
}

sint32 sub_80017530(uint32 text, sint32 width)
{
    uint8 window;
    uint16 item;
    FUNCTION_MARKER(0x80017530, "SCUS_942.40");
    window = sf_text_notice_window_native();
    item = sub_8008582C(window, text, width, 0);
    sf_text_notice_finish_native(item);
    return width;
}

sint32 sf_text_notice_native(const char *text, sint32 duration)
{
    uint8 window = sf_text_notice_window_native();
    uint16 item = (uint16)sf_text_add_native(window, text, duration, 0);
    sf_text_notice_finish_native(item);
    return duration;
}

uint32 sub_80017698(uint32 value)
{
    FUNCTION_MARKER(0x80017698, "SCUS_942.40");
    uint32 callback, player, health_state, other_state;
    sint32 health, other;
    if ((uint8)value == 0)
    {
        callback = r_u32(0x80115CBC);
        if (callback && (uint8)sf_scene_callback_native(callback) == 0)
            return 0;
    }
    if (r_u8(0x80115CC9))
        return 0;
    if (r_u8(0x80115CC8))
        return 0;
    w_u8(0x80115CC8, 1);
    w_u8(0x80115CC9, 1);
    sub_80044848(0);
    player = r_u32(0x80116B9C);
    health_state = r_u32(player + 24);
    other_state = r_u32(player + 24);
    health = r_s16(health_state + 8);
    other = r_s16(other_state + 6);
    w_u32(0x801169CC, health);
    w_u32(0x80116A0C, other);
    sub_800D85BC(2, 0, 0);
    sub_8003558C(1);
    w_u8(0x80116B25, 1);
    sub_800CA780(1, 4, 0x80017630);
    return 1;
}

void sub_80017904(void)
{
    FUNCTION_MARKER(0x80017904u, "SCUS_942.40");
    if (!r_u8(0x80115CC9u) && !r_u8(0x80115CC8u))
        sub_80017890();
}

void sub_80017890(void)
{
    FUNCTION_MARKER(0x80017890, "SCUS_942.40");
    uint8 active;
    uint32 previous_result;
    if (r_u8(0x80115CC9))
        return;
    active = r_u8(0x80115CC8);
    w_u8(0x80115CC9, 1);
    if (!active)
    {
        uint32 length = sub_800EC8A4(r_u32(0x801162DC));
        sub_80017530(r_u32(0x801162DC), (sint32)((length << 1) + 224));
    }
    previous_result = sub_80017844();
    sub_80016834(0x8001793C, 0, 0, previous_result);
}

sint32 sub_80017844(void)
{
    FUNCTION_MARKER(0x80017844, "SCUS_942.40");
    uint8 active = r_u8(0x80115CCA);
    if (active)
        return active;
    w_u8(0x80115CCA, 1);
    sub_8003CE88();
    sub_80044848(0);
    return sub_800CA780(1, 8, 0x80017778);
}

uint32 sub_80018BCC(uint32 mode, uint32 source, sint32 unused, uint32 format, uint32 output)
{
    FUNCTION_MARKER(0x80018BCCu, "SCUS_942.40");
    if (mode != 0u)
        return 0u;
    return (uint8)sub_80018CFC(source, unused, format, output);
}

sint32 sub_80018CFC(uint32 source, sint32 unused, uint32 format, uint32 output)
{
    uint32 x, y, z, extra;
    FUNCTION_MARKER(0x80018CFCu, "SCUS_942.40");
    if (format == 0u)
    {
        x = r_u32(source);
        w_u32(output + 8u, x);
    }
    else if (format < 3u)
    {
        x = r_u32(source);
        y = r_u32(source + 4u);
        z = r_u32(source + 8u);
        extra = r_u32(source + 12u);
        w_u32(output + 8u, x);
        w_u32(output + 12u, y);
        w_u32(output + 16u, z);
        w_u32(output + 20u, extra);
    }
    else
        return 0;
    w_u32(output + 24u, source);
    return 1;
}

uint32 sub_80018EF4(uint32 owner, uint32 settings)
{
    FUNCTION_MARKER(0x80018EF4u, "SCUS_942.40");
    if (r_u32(owner + 4u) != 2u)
        return 0u;
    sub_800193EC(owner, settings);
    return 1u;
}

uint32 sub_80019580(uint32 owner, uint32 output)
{
    uint32 value, displacement;
    FUNCTION_MARKER(0x80019580u, "SCUS_942.40");
    value = r_u32(output + 8u);
    displacement = r_u32(owner + 60u);
    w_u32(output + 8u, value + displacement);
    value = r_u32(output + 12u);
    displacement = r_u32(owner + 64u);
    w_u32(output + 12u, value + displacement);
    value = r_u32(output + 16u);
    displacement = r_u32(owner + 68u);
    w_u32(output + 16u, value + displacement);
    return (uint8)sub_8001902C(owner, (sint32)output);
}

sint32 sub_8001CBD0(uint8 enabled, uint32 context, uint8 mode)
{
    uint32 selected;
    FUNCTION_MARKER(0x8001CBD0, "SCUS_942.40");
    if (sub_8001C780(3, enabled, &selected) == 1)
    {
        if (context != 0)
            w_u32(0x80119194, context);
        sub_8001B584((sint32)selected, enabled, (sint8)mode);
    }
    sub_8001C838(3, (sint8)enabled);
    return 1;
}

static sint32 sf_camera_effect_position_values(uint8 enabled, uint32 property, uint32 position, uint32 payload, uint8 flag, const uint32 *native_position)
{
    uint8 active = enabled;
    uint32 camera, selected, local_position[3];
    if (!(native_position ? sf_camera_event_gate_coordinates_native(&active, 4, native_position, payload) : sf_camera_event_gate_native(&active, 4, position, payload)))
        return 1;
    if (property != 0)
        w_u32(0x80119194, property);
    if (native_position)
        sf_model_set_position_native(0x801191C8, 0, native_position);
    else if (position != 0)
        sub_800DC8AC(0x801191C8, 0, position);
    else
    {
        camera = r_u32(0x80115D84);
        local_position[0] = r_u32(r_u32(r_u32(camera)) + 20);
        local_position[1] = r_u32(r_u32(r_u32(camera)) + 24);
        local_position[2] = r_u32(r_u32(r_u32(camera)) + 28);
        local_position[1] = 0 - local_position[1];
        sf_model_set_position_native(0x801191C8, 0, local_position);
    }
    w_u32(0x801191A0, 0x801191C8);
    if (sub_8001C780(4, active, &selected) == 1)
        sub_8001B584((sint32)selected, active, flag);
    sub_8001C838(4, active);
    return 1;
}

sint32 sub_8001CC64(uint8 enabled, uint32 property, uint32 position, uint32 payload, uint8 flag)
{
    FUNCTION_MARKER(0x8001CC64, "SCUS_942.40");
    return sf_camera_effect_position_values(enabled, property, position, payload, flag, NULL);
}

uint32 sf_camera_effect_position_native(uint8 enabled, uint32 property, const uint32 position[3], uint32 payload, uint8 flag)
{
    if (position)
    {
        uint32 coordinates[4];
        coordinates[0] = position[0];
        coordinates[1] = position[1];
        coordinates[2] = position[2];
        /* sf-camera-position-event-native-fourth repair */
        coordinates[3] = 0;
        return (uint32)sf_camera_effect_position_values(enabled, property, 0, payload, flag, coordinates);
    }
    return (uint32)sf_camera_effect_position_values(enabled, property, 0, payload, flag, NULL);
}

uint32 sub_8001D1F0(uint8 enabled, uint32 entity, uint32 other, uint8 flag)
{
    uint32 selected;
    FUNCTION_MARKER(0x8001D1F0, "SCUS_942.40");
    if (sub_8001C780(11, enabled, &selected) == 1)
    {
        if (entity)
            w_u32(0x80119194, entity);
        if (other)
            w_u32(0x80119198, other);
        sub_8001B584((sint32)selected, enabled, flag);
    }
    return sub_8001C838(11, enabled);
}

sint32 sub_80020210(void)
{
    FUNCTION_MARKER(0x80020210u, "SCUS_942.40");
    w_u32(0x801191F4u, 5);
    return 5;
}

uint32 sub_80020224(uint8 enabled)
{
    FUNCTION_MARKER(0x80020224u, "SCUS_942.40");
    w_u8(0x80119218u, enabled);
    return 1;
}

static uint32 sf_task_enqueue_core(uint32 slot, sint32 priority, sint32 type, uint32 payload, const uint32 *native_payload, uint32 external_transform, uint32 position, const uint32 *native_position, uint32 previous_result)
{
    uint32 selected = slot, candidate, index, a, b, c, d, transform, state, result;
    sint32 candidate_priority, selected_priority;
    if (!priority || !type || (!payload && !native_payload) || (priority < 0 && !slot))
        return previous_result;
    if (!selected)
    {
        for (index = 0u; index < 5u; ++index)
        {
            candidate = 0x8011923Cu + 68u * index;
            if (!r_u8(candidate))
            {
                selected = candidate;
                break;
            }
            if (!selected)
                selected = candidate;
            else
            {
                candidate_priority = r_s32(candidate + 4u);
                selected_priority = r_s32(selected + 4u);
                if (candidate_priority < selected_priority)
                    selected = candidate;
            }
        }
    }
    w_u8(selected, 1u);
    w_u32(selected + 4u, (uint32)priority);
    w_u32(selected + 8u, (uint32)type);
    a = native_payload ? native_payload[0] : r_u32(payload);
    b = native_payload ? native_payload[1] : r_u32(payload + 4u);
    c = native_payload ? native_payload[2] : r_u32(payload + 8u);
    d = native_payload ? native_payload[3] : r_u32(payload + 12u);
    w_u32(selected + 12u, a);
    w_u32(selected + 16u, b);
    w_u32(selected + 20u, c);
    w_u32(selected + 24u, d);
    if (external_transform)
        w_u32(selected + 28u, external_transform);
    else if (position || native_position)
    {
        transform = selected + 32u;
        state = r_u32(selected + 64u);
        w_u32(selected + 28u, transform);
        if (state)
        {
            if (native_position)
                sf_model_set_position_native(transform, 0, native_position);
            else
                sub_800DC8AC(transform, 0, position);
        }
        else
        {
            a = native_position ? native_position[0] : r_u32(position);
            w_u32(selected + 52u, a);
            b = native_position ? native_position[1] : r_u32(position + 4u);
            transform = r_u32(selected + 28u);
            w_u32(transform + 24u, 0u - b);
            transform = r_u32(selected + 28u);
            c = native_position ? native_position[2] : r_u32(position + 8u);
            w_u32(transform + 28u, c);
        }
    }
    else
        w_u32(selected + 28u, 0u);
    result = (uint8)sub_800DE5A0(0x80119238u, 0, (sint32)selected);
    if (!(uint8)result)
    {
        result = (uint32)sub_800DE5E0(0x80119238u, (sint32)selected);
        w_u32(0x80119238u, result);
    }
    return result;
}

uint32 sub_80020724(uint32 slot, sint32 priority, sint32 type, uint32 payload, uint32 external_transform, uint32 position, uint32 previous_result)
{
    FUNCTION_MARKER(0x80020724u, "SCUS_942.40");
    return sf_task_enqueue_core(slot, priority, type, payload, NULL, external_transform, position, NULL, previous_result);
}

void sf_task_enqueue_payload_native(uint32 slot, sint32 priority, sint32 type, const uint32 payload[4], uint32 external_transform, uint32 position)
{
    sf_task_enqueue_core(slot, priority, type, 0, payload, external_transform, position, NULL, 0);
}

void sf_task_enqueue_position_native(uint32 slot, sint32 priority, sint32 type, uint32 payload, uint32 external_transform, const uint32 position[3])
{
    sf_task_enqueue_core(slot, priority, type, payload, NULL, external_transform, 0, position, 0);
}

uint32 sub_80020BC0(uint32 entity)
{
    FUNCTION_MARKER(0x80020BC0u, "SCUS_942.40");
    uint32 selected = r_u32(0x801169D4u);
    uint32 table = r_u32(0x80115CCCu);
    uint32 owner = r_u32(table + 76u * selected + 52u);
    if (!owner)
        return table;
    uint32 model = r_u32(r_u32(owner + 8u) + 12u);
    uint32 camera = r_u32(0x80119204u);
    uint32 origin[3];
    origin[0] = r_u32(model + 20u);
    uint32 y = r_u32(model + 24u);
    origin[2] = r_u32(model + 28u);
    origin[1] = 0u - y;
    uint32 transformed[3];
    sf_transform_direction_guest_native(camera, model, 0u, transformed);
    uint32 body = r_u32(owner + 12u);
    (void)r_u32(body + 128u);
    uint32 body_y = r_u32(body + 132u);
    (void)r_u32(body + 136u);
    (void)r_u32(body + 140u);
    uint32 rotation_x = r_u32(camera + 48u);
    uint32 rotation_y = r_u32(camera + 52u);
    uint32 rotation_z = r_u32(camera + 56u);
    (void)r_u32(camera + 60u);
    rotation_y += body_y;
    SVECTOR angles;
    angles.vx = (sint16)(0u - rotation_x);
    angles.vy = (sint16)rotation_y;
    angles.vz = (sint16)(0u - rotation_z);
    MATRIX matrix = {0};
    RotMatrixYXZ(&angles, &matrix);
    matrix.m[0][1] = (sint16)(0u - (uint32)(uint16)matrix.m[0][1]);
    matrix.m[1][0] = (sint16)(0u - (uint32)(uint16)matrix.m[1][0]);
    matrix.m[1][2] = (sint16)(0u - (uint32)(uint16)matrix.m[1][2]);
    matrix.m[2][1] = (sint16)(0u - (uint32)(uint16)matrix.m[2][1]);
    VECTOR rotation_offset;
    ApplyMatrixLV(&matrix, (VECTOR *)psx_addr(camera + 32u, 12u), &rotation_offset);
    VECTOR extension;
    extension.vx = 0;
    extension.vy = 0;
    extension.vz = (sint32)(0u - r_u32(camera + 64u));
    ApplyMatrixLV(&matrix, &extension, &extension);
    uint32 start[4], middle[3], endpoint[4], displacement[3];
    start[0] = origin[0] + transformed[0];
    start[2] = origin[2] + transformed[2];
    start[1] = origin[1] + transformed[1];
    middle[0] = start[0] + (uint32)rotation_offset.vx;
    middle[1] = start[1] + (uint32)rotation_offset.vy;
    endpoint[0] = middle[0] + (uint32)extension.vx;
    endpoint[1] = middle[1] + (uint32)extension.vy;
    middle[2] = start[2] + (uint32)rotation_offset.vz;
    endpoint[2] = middle[2] + (uint32)extension.vz;
    sint32 direction[3];
    for (uint32 index = 0u; index < 3u; ++index)
    {
        displacement[index] = endpoint[index] - start[index];
        direction[index] = (sint32)(middle[index] - endpoint[index]);
    }
    sf_vector_normalize_native(direction);
    uint32 normal[3] = {(uint32)direction[0], (uint32)direction[1], (uint32)direction[2]};
    /* authorized repair: both private fourth words have no original producer */
    start[3] = 0u;
    endpoint[3] = 0u;
    sf_camera_collision_native(start, displacement, normal, endpoint);
    uint32 auxiliary;
    uint32 vertices = 0u;
    sf_path_record_native(r_s16(entity + 2u), &auxiliary, &vertices);
    if (vertices)
    {
        uint32 last = r_u32(vertices) - 1u;
        uint32 offset = last << 3;
        if ((sint32)last >= 0)
        {
            w_u16(r_u32(vertices + 4u) + offset, (uint16)endpoint[0]);
            w_u16(r_u32(vertices + 4u) + offset + 2u, (uint16)endpoint[1]);
            w_u16(r_u32(vertices + 4u) + offset + 4u, (uint16)endpoint[2]);
        }
    }
    sint32 identity = r_s16(entity + 2u);
    table = r_u32(0x80115CCCu);
    uint32 linked = r_u32(table + 76u * (uint32)identity + 48u);
    uint32 result = linked << 2;
    if (linked == 0xFFFFFFFFu)
        return result;
    result = table + 76u * linked;
    uint32 record = r_u32(result + 52u);
    if (!record)
        return result;
    result = r_u32(record + 12u);
    if (!result)
        return result;
    /* the original reuses the first path pointer when this lookup fails */
    result = sf_path_record_native(r_s16(record + 2u), &auxiliary, &vertices);
    if (vertices)
    {
        result = r_u32(vertices) - 1u;
        uint32 offset = result << 3;
        if ((sint32)result >= 0)
        {
            w_u16(r_u32(vertices + 4u) + offset, (uint16)middle[0]);
            w_u16(r_u32(vertices + 4u) + offset + 2u, (uint16)middle[1]);
            result = r_u32(vertices + 4u);
            w_u16(result + offset + 4u, (uint16)middle[2]);
        }
    }
    return result;
}

uint32 sub_80020F48(uint32 source, uint32 follower)
{
    uint32 body, x, y, z;
    sint32 current = 0, previous = 0, count, distance, length, index, product;
    sint32 first[3], second[3], position[3], delta[3], desired[3];
    FUNCTION_MARKER(0x80020F48u, "SCUS_942.40");
    if (source && (body = r_u32(source + 12u)))
    {
        current = r_s32(body + 356u);
        if (r_u32(body + 364u))
        {
            previous = (sint32)((uint32)current + 1u);
            count = (sint32)((uint32)sub_80022994(source) - 1u);
            if (previous >= count)
                previous = (sint32)((uint32)sub_80022994(source) - 1u);
        }
        else
        {
            previous = (sint32)((uint32)current - 1u);
            if (previous < 0)
                previous = 0;
        }
    }
    sf_path_position_native(source, (uint32)previous, first);
    sf_path_position_native(source, (uint32)current, second);
    x = r_u32(r_u32(r_u32(source + 8u) + 12u) + 20u);
    y = r_u32(r_u32(r_u32(source + 8u) + 12u) + 24u);
    z = r_u32(r_u32(r_u32(source + 8u) + 12u) + 28u);
    y = 0u - y;
    x += r_u32(r_u32(source + 12u) + 388u);
    y += r_u32(r_u32(source + 12u) + 392u);
    z += r_u32(r_u32(source + 12u) + 396u);
    position[0] = (sint32)x;
    position[1] = (sint32)y;
    position[2] = (sint32)z;
    sf_vector_distance_native(first, position, &distance);
    sf_vector_distance_native(first, second, &length);
    sf_path_position_native(follower, (uint32)previous, first);
    sf_path_position_native(follower, (uint32)current, second);
    if (length)
    {
        for (index = 0; index < 3; ++index)
        {
            product = (sint32)(((uint32)second[index] - (uint32)first[index]) * (uint32)distance);
            if (length == -1 && (uint32)product == 0x80000000u)
                xport_mips_break(6);
            delta[index] = product / length;
        }
    }
    else
        delta[0] = delta[1] = delta[2] = 0;
    desired[0] = (sint32)((uint32)first[0] + (uint32)delta[0]);
    desired[2] = (sint32)((uint32)first[2] + (uint32)delta[2]);
    desired[1] = (sint32)((uint32)first[1] + (uint32)delta[1]);
    x = r_u32(r_u32(r_u32(follower + 8u) + 12u) + 20u);
    y = r_u32(r_u32(r_u32(follower + 8u) + 12u) + 24u);
    z = r_u32(r_u32(r_u32(follower + 8u) + 12u) + 28u);
    y = 0u - y;
    w_u32(r_u32(follower + 12u) + 388u, (uint32)desired[0] - x);
    w_u32(r_u32(follower + 12u) + 392u, (uint32)desired[1] - y);
    w_u32(r_u32(follower + 12u) + 396u, (uint32)desired[2] - z);
    return sub_80016D34(follower);
}

uint32 sub_800224AC(uint32 entity)
{
    uint32 body, value, increment;
    FUNCTION_MARKER(0x800224ACu, "SCUS_942.40");
    if (!entity)
        return 0;
    body = r_u32(entity + 12u);
    if (!body || !r_u32(body + 412u))
        return 0;
    if (r_u8(body + 257u) == 1)
    {
        value = r_u32(body + 112u);
        increment = r_u32(0x80103F04u);
        w_u32(body + 112u, value + increment);
        body = r_u32(entity + 12u);
        increment = r_u32(0x80103F08u);
        value = r_u32(body + 116u);
        w_u32(body + 116u, value + increment);
        body = r_u32(entity + 12u);
        increment = r_u32(0x80103F0Cu);
        value = r_u32(body + 120u);
        w_u32(body + 120u, value + increment);
    }
    return 1;
}

static void sf_path_completion_store(uint32 guest, uint8 *native, uint8 value)
{
    if (native)
        *native = value;
    else
        w_u8(guest, value);
}

static uint32 sf_path_completion_core(uint32 entity, uint32 request, uint32 mode, uint32 complete_guest, uint32 changed_guest, uint8 *complete_native, uint8 *changed_native)
{
    uint32 body = 0, result;
    uint8 changed;
    if (entity)
        body = r_u32(entity + 12);
    if (!body)
    {
        result = 0;
        goto completed;
    }
    result = sub_80022994(entity);
    if (r_u32(body + 356) == result - 1 && r_u32(body + 364) == 1)
    {
        result = 1;
        goto completed;
    }
    result = sub_80022D10(entity, request, mode, 1, -1, -1, changed_native ? changed_native : psx_addr(changed_guest, 1));
    changed = changed_native ? *changed_native : r_u8(changed_guest);
    sf_path_completion_store(complete_guest, complete_native, changed);
    return (uint8)result;
completed:
    sf_path_completion_store(changed_guest, changed_native, 0);
    sf_path_completion_store(complete_guest, complete_native, 1);
    return result;
}

uint32 sub_80023130(uint32 entity, uint32 request, uint32 mode, uint32 complete_output, uint32 changed_output)
{
    FUNCTION_MARKER(0x80023130, "SCUS_942.40");
    return sf_path_completion_core(entity, request, mode, complete_output, changed_output, NULL, NULL);
}

uint32 sf_path_completion_native(uint32 entity, uint32 request, uint32 mode, uint8 *complete, uint8 *changed)
{
    return sf_path_completion_core(entity, request, mode, 0, 0, complete, changed);
}

uint32 sub_80024190(uint8 enabled)
{
    uint32 object, callback;
    FUNCTION_MARKER(0x80024190u, "SCUS_942.40");
    if (enabled)
    {
        sub_800CD734(0x8012F9B8u);
        sub_800CD630(0x80135D88u);
        object = r_u32(r_u32(0x80116B9Cu) + 8u);
        sub_800CCC08(object, 666);
    }
    else
    {
        sub_800CD790(0x8012F9B8u);
        sub_800CD68C(0x80135D88u);
        object = r_u32(r_u32(0x80116B9Cu) + 8u);
        w_u8(object + 10u, r_u8(object + 10u) & 0xEF);
        object = r_u32(r_u32(0x80116B9Cu) + 8u);
        sub_800CCBE8(object);
    }
    sub_8008C720();
    callback = r_u32(0x8011694Cu);
    if (callback)
        return sf_visibility_callback_native(callback, enabled);
    return 0;
}

uint32 sub_80024284(sint16 identity)
{
    uint32 entity, body, player_id, vector[4], contact, kind, material, channel, block, model;
    FUNCTION_MARKER(0x80024284u, "SCUS_942.40");
    entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)identity + 52u);
    body = r_u32(entity + 12u);
    player_id = r_u32(0x80116AB0u);
    vector[0] = r_u32(body + 336u);
    vector[1] = r_u32(body + 340u);
    vector[2] = r_u32(body + 344u);
    vector[3] = r_u32(body + 348u);
    if ((uint32)(sint32)identity == player_id)
    {
        contact = r_u32(r_u32(r_u32(entity + 12u) + 416u) + 60u);
        if (contact)
        {
            kind = r_u32(contact);
            material = r_u32(contact + 4u);
            material -= kind == 4u ? 2u : 13u;
            channel = r_u8(0x8013C590u + (r_u8(material) & 31u)) + 2u;
            sub_8006BC98(0, channel, (sint32)entity, 0u);
        }
        sub_800D85BC(0, 1u, 3u);
        sub_800D85BC(1, 200u, 3u);
    }
    else
    {
        channel = r_u8(0x8013C590u) + 2u;
        sub_8006BC98(0, channel, (sint32)entity, 0u);
    }
    if (r_u32(0x80116A00u) != 2u)
        return 2u;
    block = sub_8003A02C(0);
    model = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 28u);
    sf_transform_quad_native(model, block, vector);
    block = sub_8003A02C(1);
    model = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 4u);
    return (uint32)sf_transform_quad_native(model, block, vector);
}

void sub_80024C8C(uint32 entity)
{
    FUNCTION_MARKER(0x80024C8Cu, "SCUS_942.40");
    if (entity)
    {
        uint32 body = r_u32(entity + 12u);
        if (body && r_u32(body + 416u))
            sub_8006F818(entity, 0x8010B4DCu);
    }
}

static sint32 sf_ballistic_values(uint32 first, uint32 second, sint32 reach, sint32 limit, uint32 output, const uint32 *native_first, const uint32 *native_second, uint32 *native_output)
{
    uint32 delta[3];
    uint32 flat[3];
    uint32 horizontal_velocity;
    uint32 vertical_velocity;
    sint32 horizontal;
    uint32 index;
    for (index = 0u; index < 3u; ++index)
    {
        uint32 target = native_second ? native_second[index] : r_u32(second + 4u * index);
        uint32 origin = native_first ? native_first[index] : r_u32(first + 4u * index);
        delta[index] = target - origin;
    }
    flat[0] = delta[0];
    flat[1] = 0u;
    flat[2] = delta[2];
    sf_vector_length_native(flat, &horizontal);
    if (!horizontal)
    {
        horizontal_velocity = 0u;
        vertical_velocity = (sint32)delta[1] > 0 ? SquareRoot12((sint32)(21036u * delta[1])) : 0u;
    }
    else
    {
        sint32 pitch;
        sint32 angle;
        sint32 bias;
        uint32 product;
        uint32 square = (uint32)horizontal * (uint32)horizontal;
        sf_vector_integer_pitch_native(delta, &pitch);
        angle = (sint32)(0u - (uint32)pitch);
        if (angle > 0)
            product = (uint32)reach * (1024u - (uint32)angle);
        else
            product = (uint32)reach << 10;
        if ((sint32)product >= 0)
            bias = (sint32)product >> 12;
        else if (product == 0x80000000u)
            bias = 524288;
        else
            bias = 0;
        angle = (sint32)((uint32)angle + (uint32)bias);
        if (angle < limit)
            angle = limit;
        if (angle < -1023)
            angle = -1023;
        if (angle > 1023)
            angle = 1023;
        if (!angle)
        {
            uint32 numerator = (0u - 10518u) * (uint32)horizontal;
            sint32 denominator = (sint32)(delta[1] << 1);
            sint32 quotient;
            if ((sint32)square <= 204172)
                numerator *= (uint32)horizontal;
            if (!denominator)
                xport_mips_break(7u);
            if (denominator == -1 && numerator == 0x80000000u)
                xport_mips_break(6u);
            quotient = (sint32)numerator / denominator;
            if ((sint32)square > 204172)
                numerator = (uint32)quotient * (uint32)horizontal;
            else
                numerator = (uint32)quotient;
            horizontal_velocity = SquareRoot12((sint32)numerator);
            vertical_velocity = 0u;
        }
        else
        {
            sint32 sine = rsin(angle);
            sint32 cosine = rcos(angle);
            sint32 tangent = sub_800C6D90(sine, cosine);
            uint32 residual = (delta[1] << 12) - (uint32)horizontal * (uint32)tangent;
            sint32 denominator = (sint32)(residual << 1);
            uint32 numerator = (0u - 10518u) * (uint32)horizontal;
            uint32 energy;
            if (denominator >= 0)
                denominator = -1;
            if ((sint32)square > 204172)
                energy = (uint32)sub_800C6D90((sint32)numerator, denominator) * (uint32)horizontal;
            else
                energy = (uint32)sub_800C6D90((sint32)(numerator * (uint32)horizontal), denominator);
            energy = (uint32)sub_800C6D4C((sint32)energy, tangent);
            energy = (uint32)sub_800C6D4C((sint32)energy, tangent);
            vertical_velocity = SquareRoot12((sint32)energy);
            if (tangent < 0)
                vertical_velocity = 0u - vertical_velocity;
            horizontal_velocity = (uint32)sub_800C6D90((sint32)vertical_velocity, tangent);
        }
    }
    sf_vector_normalize_native((sint32 *)flat);
    uint32 component_0 = (uint32)sub_800C6D4C((sint32)flat[0], (sint32)horizontal_velocity);
    if (native_output)
        native_output[0] = component_0;
    else
        w_u32(output, component_0);
    uint32 component_1 = (uint32)sub_800C6D4C((sint32)flat[1], (sint32)horizontal_velocity);
    if (native_output)
        native_output[1] = component_1;
    else
        w_u32(output + 4u, component_1);
    uint32 component_2 = (uint32)sub_800C6D4C((sint32)flat[2], (sint32)horizontal_velocity);
    if (native_output)
        native_output[2] = component_2;
    else
        w_u32(output + 8u, component_2);
    if (native_output)
        native_output[1] = vertical_velocity;
    else
        w_u32(output + 4u, vertical_velocity);
    return (sint32)vertical_velocity;
}

sint32 sub_80027094(uint32 first, uint32 second, sint32 reach, sint32 limit, uint32 output)
{
    FUNCTION_MARKER(0x80027094u, "SCUS_942.40");
    return sf_ballistic_values(first, second, reach, limit, output, NULL, NULL, NULL);
}

sint32 sf_ballistic_vector_native(const uint32 first[3], const uint32 second[3], sint32 reach, sint32 limit, uint32 output[3])
{
    return sf_ballistic_values(0, 0, reach, limit, 0, first, second, output);
}

sint32 sf_ballistic_target_native(uint32 first, const uint32 second[3], sint32 reach, sint32 limit, uint32 output)
{
    return sf_ballistic_values(first, 0, reach, limit, output, NULL, second, NULL);
}

sint32 sf_ballistic_output_native(uint32 first, const uint32 second[3], sint32 reach, sint32 limit, uint32 output[3])
{
    return sf_ballistic_values(first, 0, reach, limit, 0, NULL, second, output);
}

uint32 sub_8002AF78(sint32 entity)
{
    uint32 result;
    FUNCTION_MARKER(0x8002AF78u, "SCUS_942.40");
    result = r_u8(0x8011692Cu);
    if (result == 0)
        return sub_80029F74(0x8010B694u, 2u, 29u, (uint32)entity);
    return result;
}

sint32 sub_8002BA08(uint32 entity, sint32 mode)
{
    uint32 table, limits, linked, cursor, ordinal = 0xFFFFFFFFu;
    uint32 model, flags, record, owner, type_index, types, script, result;
    sint32 identity, current, bound, type;
    FUNCTION_MARKER(0x8002BA08u, "SCUS_942.40");
    identity = r_s16(entity + 2u);
    current = r_s16(0x80116946u);
    table = r_u32(0x80115CCCu);
    limits = r_u32(0x80116A60u);
    linked = r_u32(table + 76u * (uint32)identity + 48u);
    cursor = limits + 15u * (uint32)current + 143u;
    if (mode)
    {
        result = r_u8(entity) & 2u;
        if (result)
            return (sint32)result;
        flags = r_u8(entity);
        model = r_u32(entity + 8u);
        w_u8(entity, (uint8)(flags | 2u));
        w_u32(model + 24u, 0);
        model = r_u32(entity + 8u);
        w_u8(model + 9u, 23);
        model = r_u32(entity + 8u);
        if (r_u8(model + 10u) & 8u)
            sub_800D8FD4((sint32)model);
    }
    else
    {
        flags = r_u8(entity);
        result = flags & 0xFDu;
        if (!(flags & 2u))
            return (sint32)result;
        model = r_u32(entity + 8u);
        w_u8(entity, (uint8)result);
        w_u8(model + 9u, 64);
        model = r_u32(entity + 8u);
        if (r_u8(model + 10u) & 8u)
            sub_800D8F60((sint32)model);
    }
    for (;;)
    {
        if (ordinal == 0xFFFFFFFFu)
            current = r_s16(0x80116946u);
        else
            current = r_u8(cursor);
        bound = r_s32(0x801169B0u);
        result = (uint32)(current < bound);
        record = 0u;
        if (result)
        {
            result = (uint32)current << 4;
            if (current >= 0)
            {
                result = 60u * (uint32)current;
                record = r_u32(0x80116994u) + result;
            }
        }
        if (!record)
            return (sint32)result;
        owner = r_u32(record);
        if (!sub_800C8328(owner, (sint32)linked))
        {
            identity = r_s16(entity + 2u);
            type = 666;
            if (identity != 666)
            {
                table = r_u32(0x80115CCCu);
                type_index = r_u32(table + 76u * (uint32)identity);
                types = r_u32(0x80116B98u);
                type = r_s16(types + 20u * type_index);
            }
            script = r_u32(owner + 16u);
            script = r_u32(script + 32u);
            if (type == 20 || type == 40 || type == 109 || type == 52)
                sub_800C67CC(script, (sint32)linked, cursor, mode);
            else
                sub_800C6AC0(script, (sint32)linked, (uint8)mode, cursor);
        }
        cursor += 1u;
        ordinal += 1u;
    }
}

uint32 sub_8002C264(uint32 actor)
{
    uint32 flags, result;
    FUNCTION_MARKER(0x8002C264, "SCUS_942.40");
    flags = r_u8(actor);
    if (flags & 8)
    {
        result = r_u8(actor + 35) & 0xFD;
        w_u8(actor + 35, result);
        sub_8002BA08(actor, 1);
        result = r_u8(actor) | 0x40;
        w_u8(actor, result);
    }
    else
    {
        w_u8(actor, flags & 0xBF);
        sub_8002BA08(actor, 0);
        result = r_u8(actor + 35) | 2;
        w_u8(actor + 35, result);
    }
    return result;
}

uint32 sub_8002CFAC(sint16 object_index, uint32 resource)
{
    uint32 row, position[3], direction[3], player_position[4];
    uint32 linked, transform, normal[3], origin[3], temporary[3];
    uint32 player_side, destination_side, identity = resource;
    uint8 use_direction = 1;
    FUNCTION_MARKER(0x8002CFAC, "SCUS_942.40");
    row = r_u32(0x80115CCC) + 76u * (uint32)(sint32)object_index;
    direction[0] = (uint32)(sint32)r_s16(row + 8);
    direction[1] = (uint32)(sint32)r_s16(row + 14);
    direction[2] = (uint32)(sint32)r_s16(row + 20);
    position[0] = r_u32(row + 24);
    position[1] = r_u32(row + 28);
    position[2] = r_u32(row + 32);
    if ((sint32)resource < 0)
    {
        transform = r_u32(r_u32(0x80116B9C) + 12);
        player_position[0] = r_u32(transform);
        player_position[1] = r_u32(transform + 4);
        player_position[2] = r_u32(transform + 8);
        player_position[3] = r_u32(transform + 12);
        position[1] = player_position[1];
        if ((sint32)resource < -1)
            use_direction = 0;
        else
        {
            linked = sub_8002A784(object_index, 9);
            if (linked && object_index != r_s16(linked + 2))
            {
                transform = r_u32(r_u32(linked + 8) + 12);
                normal[0] = (uint32)(sint32)r_s16(transform + 4);
                normal[1] = 0u - (uint32)(sint32)r_s16(transform + 10);
                normal[2] = (uint32)(sint32)r_s16(transform + 16);
                origin[0] = r_u32(transform + 20);
                origin[1] = 0u - r_u32(transform + 24);
                origin[2] = r_u32(transform + 28);
                player_side = (player_position[0] - origin[0]) * normal[0] + (player_position[2] - origin[2]) * normal[2];
                destination_side = (position[0] - origin[0]) * normal[0] + (position[2] - origin[2]) * normal[2];
                if (((sint32)player_side > 0) != ((sint32)destination_side > 0))
                {
                    transform = r_u32(r_u32(linked + 8) + 12);
                    sf_transform_position_native(0, transform, position, temporary);
                    temporary[2] = 0u - temporary[2];
                    transform = r_u32(r_u32(linked + 8) + 12);
                    sf_transform_position_native(transform, 0, temporary, position);
                    direction[0] = 0u - direction[0];
                    direction[2] = 0u - direction[2];
                    direction[1] = 0u - direction[1];
                }
            }
        }
        identity = (uint32)(sint32)r_s16(0x80116946);
    }
    if (use_direction)
        return (uint32)sf_player_relocate_native(position, direction, (sint32)identity);
    return (uint32)sf_player_relocate_position_native(position, (sint32)identity);
}

uint32 sub_8002DE00(uint32 actor)
{
    uint32 position[3], model, z, y;
    FUNCTION_MARKER(0x8002DE00, "SCUS_942.40");
    model = r_u32(r_u32(actor + 8) + 12);
    position[0] = r_u32(model + 20);
    model = r_u32(r_u32(actor + 8) + 12);
    y = r_u32(model + 24);
    model = r_u32(r_u32(actor + 8) + 12);
    z = r_u32(model + 28);
    position[1] = 0u - y;
    position[2] = z;
    sf_effect_burst_native(-1, position, 1433, 1);
    model = r_u32(actor + 8);
    if (r_u8(model + 10) & 8)
        sub_800D8F60((sint32)model);
    return sub_8002DDBC(actor);
}

static void sf_target_ray_vector_required(uint32 active, uint32 property)
{
    if (!active)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8002FF6C: scalar camera property %03X used as vector\n", property));
        abort();
    }
}

uint32 sub_8002FF6C(sint32 actor)
{
    uint32 position[4], direction[4], first[4], second[4], words[4];
    uint32 mode, kind, camera, active, source, hit, sound, index, count, destination;
    sint32 previous;
    SF_TARGET_RAY request;
    FUNCTION_MARKER(0x8002FF6C, "SCUS_942.40");
    mode = r_u32(0x80115E80);
    kind = r_u32(0x80115FB8);
    request.origin = position;
    request.vector = direction;
    request.actor = actor;
    request.excluded = 0;
    request.length = 6400;
    request.status = 0x8011665C;
    request.point = 0x80119550;
    request.normal = 0x80119560;
    request.metadata = 0;
    request.collection_status = 0x80116660;
    request.collection = 0x801195C0;
    if (mode - 2 < 2 || mode == 4)
    {
        camera = r_u32(0x80115D84);
        position[0] = r_u32(r_u32(r_u32(camera)) + 20);
        position[1] = r_u32(r_u32(r_u32(camera)) + 24);
        position[2] = r_u32(r_u32(r_u32(camera)) + 28);
        position[1] = 0 - position[1];
        direction[0] = r_s16(r_u32(r_u32(camera)) + 4);
        direction[1] = r_s16(r_u32(r_u32(camera)) + 10);
        direction[2] = r_s16(r_u32(r_u32(camera)) + 16);
        direction[1] = 0 - direction[1];
        // define only the originally missing model-origin word
        position[3] = 0;
        sf_target_direction_ray_native(&request);
    }
    else
    {
        camera = r_u32(0x80115D84);
        active = r_u32(camera + 0x94C);
        first[0] = r_u32(camera + 0x984);
        sf_target_ray_vector_required(active, 0x94C);
        first[1] = r_u32(camera + 0x988);
        first[2] = r_u32(camera + 0x98C);
        first[3] = r_u32(camera + 0x990);
        if (kind - 19 < 2)
        {
            for (index = 0; index < 4; ++index)
                direction[index] = first[index];
            sub_800189FC(r_u32(0x80115D84), 0, 1, 1);
            camera = r_u32(0x80115D84);
            for (index = 0; index < 4; ++index)
                position[index] = r_u32(camera + 0xD1C + 4 * index);
        }
        else
        {
            camera = r_u32(0x80115D84);
            active = r_u32(camera + 0xA90);
            second[0] = r_u32(camera + 0xAC8);
            sf_target_ray_vector_required(active, 0xA90);
            second[1] = r_u32(camera + 0xACC);
            second[2] = r_u32(camera + 0xAD0);
            second[3] = r_u32(camera + 0xAD4);
            direction[0] = first[0] - second[0];
            direction[1] = first[1] - second[1];
            camera = r_u32(0x80115D84);
            direction[2] = first[2] - second[2];
            position[0] = r_u32(r_u32(r_u32(camera)) + 20);
            position[1] = r_u32(r_u32(r_u32(camera)) + 24);
            position[2] = r_u32(r_u32(r_u32(camera)) + 28);
            position[1] = 0 - position[1];
            position[3] = 0;
        }
        sf_target_angle_ray_native(&request);
        sub_8007E848(actor, 0x80119550, 0, 0);
    }
    sub_8002FD18((sint32)kind);
    sound = r_u16(0x80115E98);
    if (sound != 65535u)
    {
        if (!sub_80086104(sound))
            w_u16(0x80115E98, 65535u);
        else if (r_s16(0x80115E94) == -1 || !(r_u32(0x80115E90) & 1u))
        {
            sub_80086018(r_u16(0x80115E98));
            w_u16(0x80115E98, 65535u);
        }
    }
    hit = r_u32(0x801168F0u);
    if (!hit)
        w_u8(0x8011665C, 1u);
    else
    {
        words[0] = r_u32(hit + 32u);
        words[1] = r_u32(hit + 36u);
        words[2] = r_u32(hit + 40u);
        w_u32(0x80119550u, words[0]);
        w_u32(0x80119554u, words[1]);
        w_u32(0x80119558u, words[2]);
        w_u32(0x8011955Cu, r_u32(hit + 44u));
        words[0] = r_u32(hit + 16u);
        words[1] = r_u32(hit + 20u);
        words[2] = r_u32(hit + 24u);
        w_u32(0x80119560u, words[0]);
        w_u32(0x80119564u, words[1]);
        w_u32(0x80119568u, words[2]);
        w_u32(0x8011956Cu, r_u32(hit + 28u));
        if (r_u16(0x80115E98) != 65535u && r_u32(0x80119578u) == 1u)
        {
            previous = -1;
            if (r_u32(hit + 8u) == 1u)
                previous = (sint32)(r_u16(r_u32(hit + 72u) + 20u) & 1023u);
            /* the original presence branch tests constant address 80119570 */
            if (r_u32(0x80119578u) == 1u)
            {
                if (previous != (sint32)(r_u16(r_u32(0x801195B8u) + 20u) & 1023u))
                {
                    sub_80086018(r_u16(0x80115E98));
                    w_u16(0x80115E98, 65535u);
                }
            }
            else if (previous != -1)
            {
                sub_80086018(r_u16(0x80115E98));
                w_u16(0x80115E98, 65535u);
            }
        }
        source = hit;
        destination = 0x80119570u;
        for (index = 0u; index < 5u; ++index)
        {
            words[0] = r_u32(source);
            words[1] = r_u32(source + 4u);
            words[2] = r_u32(source + 8u);
            words[3] = r_u32(source + 12u);
            w_u32(destination, words[0]);
            w_u32(destination + 4u, words[1]);
            w_u32(destination + 8u, words[2]);
            w_u32(destination + 12u, words[3]);
            source += 16u;
            destination += 16u;
        }
        w_u32(0x80116658, (uint32)r_s16(r_u32(r_u32(0x801168F0u) + 76u) + 2u) & 63u);
    }
    count = r_u32(0x80116B84u);
    source = 0x8013C5B8u;
    destination = 0x8012FCC8u;
    for (index = 0u; index < count; ++index)
    {
        w_u32(destination, r_u32(source));
        source += 4u;
        destination += 4u;
    }
    count = r_u32(0x80116B84u);
    w_u32(0x80115EA4, count);
    return count;
}

uint32 sub_80030684(void)
{
    uint32 origin[4], target[3], delta[3], words[3], distance;
    uint32 root, source, object, effect, table, node, index, count, value, callback, flags;
    sint32 kind, amount, identity, selected, result, mode;
    sint16 sender, receiver, reason;
    FUNCTION_MARKER(0x80030684, "SCUS_942.40");
    root = r_u32(0x80116B9C);
    source = r_u32(root + 12);
    root = r_u32(0x80116B9C);
    origin[0] = r_u32(source);
    origin[1] = r_u32(source + 4);
    origin[2] = r_u32(source + 8);
    origin[3] = r_u32(source + 12);
    effect = r_u32(root + 20);
    kind = (sint32)r_u32(0x80115FB8);
    words[0] = r_u32(0x80119550);
    words[1] = r_u32(0x80119554);
    words[2] = r_u32(0x80119558);
    w_u32(effect + 100, words[0]);
    w_u32(effect + 104, words[1]);
    w_u32(effect + 108, words[2]);
    w_u32(effect + 112, r_u32(0x8011955C));
    effect = r_u32(r_u32(0x80116B9C) + 20);
    words[0] = r_u32(0x80119560);
    words[1] = r_u32(0x80119564);
    words[2] = r_u32(0x80119568);
    w_u32(effect + 132, words[0]);
    w_u32(effect + 136, words[1]);
    w_u32(effect + 140, words[2]);
    w_u32(effect + 144, r_u32(0x8011956C));
    amount = 0;
    count = r_u32(SF_DRAFT_GP + 572);
    index = 0;
    table = 0x8012FCC8;
    while (index < count)
    {
        node = r_u32(table);
        table += 4;
        sender = r_s16(0x80116AB0);
        value = r_u32(0x8010C398 + 32 * (uint32)kind);
        receiver = r_s16(node + 2);
        sub_80069CB0(sender, sender, receiver, (sint16)((value >> 6) & 1023), 2194);
        count = r_u32(SF_DRAFT_GP + 572);
        index += 1;
    }
    if (kind == 16)
        return (uint32)sub_80050724((sint32)r_u32(0x80116AB0), 0x80119550);
    if (r_u8(SF_DRAFT_GP + 2548))
    {
        root = r_u32(0x80116B9C);
        w_u16(r_u32(root + 20) + 96, 25);
        sub_8004E1F0((sint32)root, 0x80119550);
        goto decrease_counter;
    }
    if (kind == 19)
        return sub_8006AAF0((sint32)r_u32(0x80116AB0), 0x80119550, 1);
    if (kind == 20)
        return sub_8006AE14(r_s32(0x80116AB0), 0x80119550, 1);
    if (r_u32(0x80119578) != 1)
    {
        delta[0] = origin[0] - r_u32(0x80119550);
        delta[1] = origin[1] - r_u32(0x80119554);
        value = r_u32(0x80119558);
        mode = (sint32)r_u32(SF_DRAFT_GP + 2544);
        delta[2] = origin[2] - value;
        if (!mode)
            w_u32(SF_DRAFT_GP + 2544, (uint32)(sint32)r_s16(0x80116A20));
        root = r_u32(0x80116B9C);
        mode = (sint32)r_u32(SF_DRAFT_GP + 2544);
        identity = (sint32)r_u32(0x80116AB0);
        w_u16(r_u32(root + 20) + 96, (uint16)mode);
        value = sub_80039F84((uint32)mode);
        if (value)
            sf_facing_quad_guest_native(0x80119550, 0x80119560, delta, value, 0);
        sf_actor_impact_queue_native(identity, 0x80119550, delta, mode);
        goto decrease_counter;
    }
    /* the original branch tests constant address 80119570 */
    selected = (sint32)(r_u16(r_u32(0x801195B8) + 20) & 1023);
    object = r_u32(r_u32(0x80115CCC) + 76 * (uint32)selected + 52);
    if (r_u8(object + 34) == 2)
    {
        flags = r_u32(SF_DRAFT_GP + 552);
        if (flags)
        {
            if (r_s16(r_u32(object + 24) + 8) == 32767)
                amount = -(sint32)((r_u32(0x8010C398 + 32 * (uint32)kind) >> 6) & 1023);
            else
            {
                callback = r_u32(0x80116B0C);
                if (callback)
                {
                    sf_actor_pair_callback_native(callback, r_s16(object + 2), flags);
                }
                flags = r_u32(SF_DRAFT_GP + 552);
                if (flags & 1)
                    amount = (sint32)((r_u32(0x8010C398 + 32 * (uint32)kind) >> 1) & 0x7FE0);
                else if (flags & 0x6000)
                {
                    value = r_u32(0x8010C398 + 32 * (uint32)kind);
                    identity = r_s16(object + 2);
                    selected = (sint32)r_u32(0x80116AB0);
                    amount = (sint32)((value >> 6) & 1023);
                    if (identity == selected || (r_u32(r_u32(0x80115CCC) + 76 * (uint32)identity + 36) & 0x4000))
                        amount = -amount;
                }
                else if (flags & 0x8000)
                    sub_80050D1C((sint32)r_u32(0x80116AB0), 0x80119550, (sint32)0x80119560, 0xC0FFFF);
                else
                    amount = (sint32)(r_u16(0x8010C39A + 32 * (uint32)kind) & 1023);
            }
        }
        else
        {
            selected = r_s16(SF_DRAFT_GP + 558);
            if (selected >= 0)
            {
                node = r_u32(r_u32(0x80115CCC) + 76 * (uint32)selected + 52);
                identity = (sint32)r_u32(0x80116AB0);
                source = r_u32(node + 12);
                sub_80057EF0(1, identity, (sint32)source, 480);
            }
        }
    }
    else
    {
        target[0] = r_u32(r_u32(r_u32(object + 8) + 12) + 20);
        target[1] = r_u32(r_u32(r_u32(object + 8) + 12) + 24);
        value = r_u32(r_u32(r_u32(object + 8) + 12) + 28);
        target[1] = 0 - target[1];
        target[2] = value;
        sf_spatial_distance_native(origin, target, &distance);
        if ((sint32)distance < 961)
            amount = (sint32)((r_u32(0x8010C398 + 32 * (uint32)kind) >> 6) & 1023);
        else
            amount = (sint32)(r_u16(0x8010C39A + 32 * (uint32)kind) & 1023);
    }
    result = (sint32)((uint32)kind << 5);
    if (!amount)
        return (uint32)result;
    value = (r_u32(0x8010C398 + 32 * (uint32)kind) >> 6) & 1023;
    if ((sint32)value < amount)
    {
        sender = r_s16(0x80116AB0);
        receiver = r_s16(object + 2);
        reason = 89;
        amount = 32767;
    }
    else
    {
        reason = (sint16)sub_80046A3C(kind);
        amount = (sint16)amount;
        sender = r_s16(0x80116AB0);
        receiver = r_s16(object + 2);
    }
    sub_80069CB0(sender, sender, receiver, (sint16)amount, (uint16)reason);
    if (r_u8(object + 34) != 2)
        return 2;
    value = r_u32(0x80116938);
    result = (sint32)value < 0 ? 1 : (sint32)(value + 1);
    w_u32(0x80116938, (uint32)result);
    return (uint32)result;
decrease_counter:
    value = r_u32(0x80116938);
    result = (sint32)value > 0 ? -1 : (sint32)(value - 1);
    w_u32(0x80116938, (uint32)result);
    return (uint32)result;
}

sint32 sub_800354E8(void)
{
    FUNCTION_MARKER(0x800354E8u, "SCUS_942.40");
    w_u8(0x8010BB4Cu, 1u);
    return 1;
}

uint32 sub_8003A02C(sint32 index)
{
    FUNCTION_MARKER(0x8003A02Cu, "SCUS_942.40");
    return 0x8011AAD0u + 44u * (uint32)index;
}

sint32 sub_8003B138(uint32 packet, sint32 center, sint16 half_width, sint32 half_height)
{
    uint32 x, y, left, right, top, bottom;
    FUNCTION_MARKER(0x8003B138u, "SCUS_942.40");
    if (r_u32(packet) == 0u)
        sub_800C7BB0(r_s32(0x80116998u), packet);
    x = (uint16)center;
    y = (uint32)(sint32)(sint16)((uint32)center >> 16);
    left = (x - (uint32)half_width) & 0xFFFFu;
    right = (x + (uint32)half_width) & 0xFFFFu;
    top = (y - (uint32)half_height) << 16;
    w_u32(packet + 16u, left | top);
    w_u32(packet + 20u, right | top);
    bottom = (y + (uint32)half_height) << 16;
    w_u32(packet + 24u, left | bottom);
    w_u32(packet + 28u, right | bottom);
    return (sint32)bottom;
}

uint32 sub_8003C718(void)
{
    uint32 i;
    uint32 packet;
    FUNCTION_MARKER(0x8003C718u, "SCUS_942.40");
    sub_800C7BF8(r_s32(0x80116998u), 0x8011BB44u);
    sub_800C7BF8(r_s32(0x80116998u), 0x8011BB68u);
    sub_800C7BF8(r_s32(0x80116998u), 0x8011BBD4u);
    for (i = 0; i < 5u; ++i)
        sub_800C7BF8(r_s32(0x80116998u), 0x8011BBF8u + 24u * i);
    for (i = 0; i < 6u; ++i)
    {
        packet = 0x8011B904u + 36u * i;
        if (r_u32(packet))
            sub_800C7BF8(r_s32(0x80116998u), packet);
        packet = 0x8011BA0Cu + 48u * i;
        if (r_u32(packet))
            sub_800C7BF8(r_s32(0x80116998u), packet);
    }
    for (i = 0; i < 2u; ++i)
    {
        packet = 0x8011BB8Cu + 36u * i;
        if (r_u32(packet))
            sub_800C7BF8(r_s32(0x80116998u), packet);
    }
    if (r_u32(0x8011B9DCu))
        sub_800C7BF8(r_s32(0x80116998u), 0x8011B9DCu);
    sub_800C7BF8(r_s32(0x80116998u), 0x8011B318u);
    if (r_u32(0x8011B33Cu))
        sub_800C7BF8(r_s32(0x80116998u), 0x8011B33Cu);
    w_u32(0x80135E08u, 0x04000400u);
    w_u32(0x80135E0Cu, 0x04000400u);
    w_u32(0x80135E10u, 0x04000400u);
    w_u32(0x80135E14u, 0x04000400u);
    return 0x04000400u;
}

uint32 sub_8003CDCC(sint32 identity)
{
    uint32 actor, transform, x, y, z, result;
    FUNCTION_MARKER(0x8003CDCCu, "SCUS_942.40");
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    transform = r_u32(r_u32(actor + 8u) + 12u);
    x = r_u32(transform + 20u);
    w_u32(0x80130D28u, x);
    transform = r_u32(r_u32(actor + 8u) + 12u);
    y = r_u32(transform + 24u);
    w_u32(0x80130D2Cu, y);
    transform = r_u32(r_u32(actor + 8u) + 12u);
    z = r_u32(transform + 28u);
    y = 0u - y;
    w_u32(0x80130D2Cu, y);
    w_u32(0x80130D30u, z);
    result = z;
    if (x == 0u && y == 0u)
    {
        result = 1u;
        if (z == 0u)
            w_u32(0x80130D2Cu, 1u);
    }
    w_u32(0x80130D34u, (uint32)identity);
    return result;
}

uint32 sub_8003CE88(void)
{
    FUNCTION_MARKER(0x8003CE88u, "SCUS_942.40");
    w_u32(0x80135E14u, 0x04000400u);
    w_u32(0x80135E10u, 0x04000400u);
    w_u32(0x80135E0Cu, 0x04000400u);
    w_u32(0x80135E08u, 0x04000400u);
    w_u32(0x80130D28u, 0u);
    w_u32(0x80130D2Cu, 0u);
    w_u32(0x80130D30u, 0u);
    return 0x04000400u;
}

static uint32 sf_reticle_variant_values(uint32 position, sint32 changed, sint32 kind, const uint32 *native_position)
{
    uint32 packet, index, x, y, kind_word, factor, count;
    sint32 depth, horizontal, product, vertical, half, quarter, sixth, result;
    packet = 0x8011C3F0u;
    for (index = 0u; index < 12u; ++index)
    {
        x = r_u32(packet - 128u);
        kind_word = r_u32(packet - 140u) + 4u;
        y = r_u32(packet - 124u);
        w_u32(packet + 16u, x);
        w_u32(packet + 20u, y);
        w_u32(packet + 4u, kind_word);
        packet -= 24u;
    }
    packet = 0x8011C2D0u;
    for (index = 0u; index < 6u; ++index)
    {
        if (changed != 0)
        {
            x = r_u32(packet - 176u);
            kind_word = r_u32(packet - 188u) + 4u;
            y = r_u32(packet - 172u);
            w_u32(packet + 16u, x);
            w_u32(packet + 20u, y);
            w_u32(packet + 4u, kind_word);
        }
        else
        {
            w_u32(packet + 20u, 0x04000400u);
            w_u32(packet + 16u, 0x04000400u);
        }
        packet -= 24u;
    }
    depth = (native_position ? (sint32)native_position[2] : r_s32(position + 8u));
    if (depth <= 0)
    {
        for (index = 0u; index < 12u; ++index)
        {
            packet = 0x8011C138u + 24u * index;
            w_u32(packet + 20u, 0x04000400u);
            w_u32(packet + 16u, 0x04000400u);
        }
        return 0u;
    }
    factor = 30u * r_u16(r_u32(r_u32(0x80115D84u)) + 4u) / (uint32)depth;
    if (factor < 4u)
        factor = 4u;
    count = r_u32(0x80116674u);
    horizontal = (sint32)(factor * count) / 4;
    product = (sint32)((uint32)horizontal * count);
    vertical = product / 4;
    half = vertical / 2;
    quarter = half / 2;
    sixth = half / 6;
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C148u, ((x + (0u - 2u * (uint32)horizontal)) & 0xFFFFu) | (y << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C14Cu, ((x + (0u - (uint32)horizontal)) & 0xFFFFu) | (y << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C160u, ((x + ((uint32)horizontal)) & 0xFFFFu) | (y << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C164u, ((x + (2u * (uint32)horizontal)) & 0xFFFFu) | (y << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C178u, (x & 0xFFFFu) | ((y + (0u - (uint32)vertical)) << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C17Cu, (x & 0xFFFFu) | ((y + (0u - (uint32)half)) << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C190u, (x & 0xFFFFu) | ((y + ((uint32)half)) << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C194u, (x & 0xFFFFu) | ((y + ((uint32)vertical)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C1A8u, ((x + (0u - (uint32)horizontal)) & 0xFFFFu) | ((y + (0u - (uint32)half)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C1ACu, ((x + ((uint32)horizontal)) & 0xFFFFu) | ((y + (0u - (uint32)half)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C1C0u, ((x + (0u - (uint32)horizontal)) & 0xFFFFu) | ((y + ((uint32)half)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C1C4u, ((x + ((uint32)horizontal)) & 0xFFFFu) | ((y + ((uint32)half)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C1D8u, ((x + (0u - (uint32)horizontal)) & 0xFFFFu) | ((y + (0u - (uint32)half)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C1DCu, ((x + (0u - (uint32)horizontal)) & 0xFFFFu) | ((y + (0u - (uint32)quarter)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C1F0u, ((x + (0u - (uint32)horizontal)) & 0xFFFFu) | ((y + ((uint32)half)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C1F4u, ((x + (0u - (uint32)horizontal)) & 0xFFFFu) | ((y + ((uint32)quarter)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C208u, ((x + ((uint32)horizontal)) & 0xFFFFu) | ((y + (0u - (uint32)half)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C20Cu, ((x + ((uint32)horizontal)) & 0xFFFFu) | ((y + (0u - (uint32)quarter)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C220u, ((x + ((uint32)horizontal)) & 0xFFFFu) | ((y + ((uint32)half)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    w_u32(0x8011C224u, ((x + ((uint32)horizontal)) & 0xFFFFu) | ((y + ((uint32)quarter)) << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C238u, (x & 0xFFFFu) | ((y + (0u - (uint32)sixth)) << 16));
    y = (native_position ? native_position[1] : r_u32(position + 4u));
    x = (native_position ? (uint16)native_position[0] : r_u16(position));
    w_u32(0x8011C23Cu, (x & 0xFFFFu) | ((y + ((uint32)sixth)) << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C250u, ((x + (0u - (uint32)(horizontal / 8))) & 0xFFFFu) | (y << 16));
    x = (native_position ? native_position[0] : r_u32(position));
    y = (native_position ? (uint16)native_position[1] : r_u16(position + 4u));
    w_u32(0x8011C254u, ((x + ((uint32)(horizontal / 8))) & 0xFFFFu) | (y << 16));
    result = (sint32)((uint32)((native_position ? (sint32)native_position[2] : r_s32(position + 8u)) >> 3) + (uint32)kind - 18u);
    if (result < 0)
        result = 0;
    for (index = 0u; index < 12u; ++index)
        w_u32(0x8011C244u - 24u * index, (uint32)result);
    return (uint32)result;
}

uint32 sub_8003EE3C(uint32 position, sint32 changed, sint32 kind)
{
    FUNCTION_MARKER(0x8003EE3Cu, "SCUS_942.40");
    return sf_reticle_variant_values(position, changed, kind, NULL);
}

uint32 sf_reticle_variant_native(const sint32 position[3], sint32 changed, sint32 kind)
{
    return sf_reticle_variant_values(0, changed, kind, (const uint32 *)position);
}

uint32 sub_8004024C(void)
{
    uint32 handle;
    FUNCTION_MARKER(0x8004024C, "SCUS_942.40");
    handle = r_u16(0x80115F22);
    sub_80086018(handle);
    w_u16(0x80115F22, 0xFFFF);
    w_u32(0x80116690, 0);
    return 0xFFFF;
}

void sub_8004027C(uint32 timer)
{
    FUNCTION_MARKER(0x8004027C, "SCUS_942.40");
    w_u32(0x80116690, timer);
}

uint32 sub_80040328(uint32 mode)
{
    uint32 iteration, row, block, source, count, item, chunk, group;
    uint32 first, second, third, fourth;
    sint16 x = -294;
    FUNCTION_MARKER(0x80040328, "SCUS_942.40");
    for (iteration = 0; iteration < 3; ++iteration)
        mode = sub_800459F8(mode);
    for (iteration = 0; iteration < 7; ++iteration)
    {
        row = 0x80011B38 + 2 * r_u8(0x8010C38C + (mode << 5));
        block = sub_8003A090(6);
        if (!block)
            sub_800DDC34(1, 0, 0x80011CC4, 2847);
        source = sub_80039F60(r_u8(row));
        count = r_u8(row + 1);
        for (item = 0; item < count; ++item)
        {
            for (chunk = 0; chunk < 32; chunk += 16)
            {
                first = r_u32(source + chunk);
                second = r_u32(source + chunk + 4);
                third = r_u32(source + chunk + 8);
                fourth = r_u32(source + chunk + 12);
                w_u32(block + 44 * item + chunk, first);
                w_u32(block + 44 * item + chunk + 4, second);
                w_u32(block + 44 * item + chunk + 8, third);
                w_u32(block + 44 * item + chunk + 12, fourth);
            }
            first = r_u32(source + 32);
            second = r_u32(source + 36);
            third = r_u32(source + 40);
            w_u32(block + 44 * item + 32, first);
            w_u32(block + 44 * item + 36, second);
            w_u32(block + 44 * item + 40, third);
            w_u32(block + 44 * item + 36, 0);
            w_u32(block + 44 * item + 40, 0);
            source += 44;
        }
        group = 0x8011C8F0 + 12 * iteration;
        sub_80039778(group, (sint32)count, (sint32)block);
        sub_80039920(r_u32(0x80116998), group);
        sub_800398A8(group, x, -80);
        mode = (uint32)sub_80045A84((sint32)mode);
        x = (sint16)(x + 98);
    }
    return 0;
}

uint32 sub_800404D0(void)
{
    uint32 index, group, block;
    FUNCTION_MARKER(0x800404D0, "SCUS_942.40");
    for (index = 0; index < 7; ++index)
    {
        group = 0x8011C8F0 + 12 * index;
        sub_800399AC(r_u32(0x80116998), group);
        block = r_u32(group + 8);
        sub_8003A1A8(block);
        sub_800398A0(group);
    }
    return 0;
}

uint32 sub_80040548(uint32 mode, sint32 direction)
{
    uint32 index, position;
    FUNCTION_MARKER(0x80040548, "SCUS_942.40");
    sub_800404D0();
    if (direction > 0)
        mode = (uint32)sub_80045A84((sint32)mode);
    else
        mode = sub_800459F8(mode);
    sub_80040328(mode);
    for (index = 0; index < 7; ++index)
    {
        position = 98 * (index - 3 + (uint32)direction);
        sub_800398A8(0x8011C8F0 + 12 * index, (sint16)position, -80);
    }
    return 0;
}

static void sf_native_interface_copy44(uint32 destination, uint32 source)
{
    uint32 index, first, second, third, fourth;
    for (index = 0u; index < 2u; ++index)
    {
        first = r_u32(source);
        second = r_u32(source + 4u);
        third = r_u32(source + 8u);
        fourth = r_u32(source + 12u);
        w_u32(destination, first);
        w_u32(destination + 4u, second);
        w_u32(destination + 8u, third);
        w_u32(destination + 12u, fourth);
        source += 16u;
        destination += 16u;
    }
    first = r_u32(source);
    second = r_u32(source + 4u);
    third = r_u32(source + 8u);
    w_u32(destination, first);
    w_u32(destination + 4u, second);
    w_u32(destination + 8u, third);
}

uint32 sub_80040BA8(sint32 mode)
{
    uint32 y, x, first, second, base, source, record, index, result;
    FUNCTION_MARKER(0x80040BA8u, "SCUS_942.40");
    if (mode == 2)
    {
        first = (uint32)(sint32)r_s16(0x80115F2E);
        second = (uint32)(sint32)r_s16(0x80115F32);
        x = (uint32)(sint32)r_s16(0x80115F2C) - 27u;
        y = first + second + 25u;
    }
    else if (mode == 3)
    {
        y = 0u - 60u;
        x = 150u;
    }
    else
        return 3u;
    base = sub_8003A090(5);
    w_u32(0x80115F48, base);
    if (!base)
        sub_800DDC34(1, 0u, 0x80011CC4u, 3149);
    source = sub_80039F60(53);
    base = r_u32(0x80115F48);
    sf_native_interface_copy44(base + 176u, source);
    sf_native_interface_copy44(base, base + 176u);
    source = sub_80039F60(52);
    base = r_u32(0x80115F48);
    sf_native_interface_copy44(base + 132u, source);
    sf_native_interface_copy44(base + 44u, base + 132u);
    source = sub_80039F60(51);
    base = r_u32(0x80115F48);
    sf_native_interface_copy44(base + 88u, source);
    for (index = 0u; index < 5u; ++index)
    {
        source = r_u32(0x80116998);
        base = r_u32(0x80115F48);
        result = (uint32)sub_800DE5E0(source + 144u, (sint32)(base + 44u * index));
        base = r_u32(0x80115F48);
        record = base + 44u * index;
        w_u32(record + 40u, result);
        w_u16(record + 4u, (uint16)x);
    }
    for (index = 0u; index < 8u; ++index)
    {
        source = r_u32(0x80116998);
        base = r_u32(0x80115F4C);
        result = (uint32)sub_800DE5E0(source + 144u, (sint32)(base + 44u * index));
        base = r_u32(0x80115F4C);
        record = base + 44u * index;
        w_u32(record + 40u, result);
        w_u16(record + 6u, (uint16)y);
    }
    return 0u;
}

uint32 sub_80040F04(uint32 phase)
{
    uint32 delta, index, primitive;
    sint32 coordinate;
    FUNCTION_MARKER(0x80040F04u, "SCUS_942.40");
    delta = 180u - 15u * phase;
    for (index = 0u; index < 5u; ++index)
    {
        primitive = r_u32(0x80115F48) + 44u * index;
        sub_800DE31C(primitive, 1);
        coordinate = r_s16(primitive + 6u);
        if (coordinate >= -255)
            w_u16(primitive + 6u, (uint16)((uint32)coordinate + delta));
    }
    for (index = 0u; index < 8u; ++index)
    {
        primitive = r_u32(0x80115F4C) + 44u * index;
        sub_800DE31C(primitive, 1);
        coordinate = r_s16(primitive + 4u);
        if (coordinate >= -255)
            w_u16(primitive + 4u, (uint16)((uint32)coordinate - delta));
    }
    return 0u;
}

uint32 sub_80044900(void)
{
    uint32 random, window, shifted, text;
    FUNCTION_MARKER(0x80044900, "SCUS_942.40");
    random = sub_800EC8F4();
    window = r_u8(0x80115F16);
    if (window == 255)
        return 255;
    shifted = (uint32)((sint32)random >> 6);
    if ((random & 63) != (r_u32(0x801169A4) & 63))
        return shifted;
    text = r_u32(0x8010DE90 + (shifted & 12));
    return (uint32)sub_8008582C((uint8)window, text, 20, 0);
}

sint32 sub_80044968(sint32 a1, sint32 a2, sint32 a3)
{
    uint32 mode, packet, index, flags, sound_name, format, time, scheduled, square;
    sint32 width, height, upper, lower, vertical_upper, vertical_lower, spacing;
    sint32 vertical_offset, horizontal_offset, center, value, cycle, threshold, actor, result;
    uint8 state;
    char text[16];
    FUNCTION_MARKER(0x80044968u, "SCUS_942.40");
    mode = r_u32(0x80115F3Cu);
    if (mode == 2u)
    {
        width = (sint16)r_u16(0x80115F30u);
        height = r_s16(0x80115F32u);
        upper = width / 2;
        lower = -width / 2;
    }
    else if (mode == 3u)
    {
        upper = 0;
        lower = -140;
        height = 100;
    }
    else
        return 3;
    spacing = (3 * (upper - lower)) / 10;
    center = (upper + lower) / 2;
    vertical_offset = (sint32)((uint32)a1 * 60u) / -1024;
    packet = r_u32(0x80115F48u);
    if (packet)
    {
        vertical_upper = height / 2;
        vertical_lower = -height / 2;
        for (index = 0u; index < 5u; ++index)
        {
            value = (sint32)((uint32)vertical_offset - 60u + 30u * index);
            w_u16(packet + 6u, (uint16)(value > vertical_upper || value < vertical_lower ? -256 : value));
            packet += 44u;
        }
    }
    horizontal_offset = (sint32)(((uint32)a2 << 3) * (uint32)spacing) / -4096;
    cycle = (sint32)((uint32)spacing << 3);
    packet = r_u32(0x80115F4Cu);
    value = 0;
    for (index = 0u; index < 8u; ++index)
    {
        threshold = (sint32)((uint32)horizontal_offset + (uint32)value + (uint32)center);
        if (threshold > upper)
        {
            threshold = (sint32)((uint32)threshold - (uint32)cycle);
            horizontal_offset = (sint32)((uint32)horizontal_offset - (uint32)cycle);
        }
        w_u16(packet + 4u, (uint16)(threshold > upper || threshold < lower ? -256 : threshold));
        packet += 44u;
        value = (sint32)((uint32)value + (uint32)spacing);
    }
    if (r_u32(0x80115F3Cu) == 3u)
    {
        threshold = (sint32)(8u - (uint32)((sint32)(((uint32)a3 - 215u) << 3) / 612));
        packet = 0x8011C5B8u;
        for (index = 0u; index < 8u; ++index)
        {
            w_u32(packet + 12u, (sint32)index < threshold ? 0x2840FF40u : 0x28106010u);
            packet += 36u;
        }
        return 0;
    }
    actor = r_s16(0x80115E94u);
    if (actor < 0 || r_u8(r_u32(r_u32(0x80115CCCu) + 76u * (uint32)actor + 52u) + 34u) != 2u)
    {
        if (sub_80086104(r_u16(0x80115F84u)))
            sub_80086018(r_u16(0x80115F84u));
        w_u16(0x80115F84u, 0xFFFFu);
        w_u32(0x80115F80u, 0xFFFFFFFFu);
        w_u8(0x80115F89u, 0u);
    }
    else
    {
        scheduled = r_u32(0x80115F80u);
        if (scheduled == 0xFFFFFFFFu)
            w_u32(0x80115F80u, r_u32(0x801169A4u) + 10u);
        else
        {
            time = r_u32(0x801169A4u);
            if (scheduled == time)
            {
                state = r_u8(0x80115F16u);
                sound_name = r_u32(0x80116288u);
                sub_8008582C(state, sound_name, 60, 0);
            }
            else if (time >= scheduled + 10u)
            {
                flags = r_u32(0x80115E90u);
                if (flags & 1u)
                {
                    state = 1u;
                    format = 0x80116298u;
                }
                else if (flags & 0x8000u)
                {
                    state = 5u;
                    format = 0x801162A4u;
                }
                else if (flags & 0x104u)
                {
                    state = 3u;
                    format = 0x801162B0u;
                }
                else if (flags & 0x6000u)
                {
                    state = 2u;
                    format = 0x801162BCu;
                }
                else
                {
                    state = 4u;
                    format = 0x801162C8u;
                }
                sound_name = 0u;
                if (r_u8(0x80115F89u) != state)
                {
                    sound_name = r_u32(format);
                    w_u8(0x80115F89u, state);
                }
                if (sound_name)
                {
                    format = r_u32(0x801162D4u);
                    sf_sprintf_one_string_native(text, format, sound_name);
                    if (sub_80086104(r_u16(0x80115F84u)))
                        sub_80086018(r_u16(0x80115F84u));
                    result = sf_text_add_native(r_u8(0x80115F16u), text, -1, 0);
                    w_u16(0x80115F84u, (uint16)result);
                }
                w_u32(0x80115F80u, 0xFFFFFFFEu);
            }
        }
    }
    result = r_u16(0x80115F86u);
    if (a3 != result)
    {
        w_u16(0x80115F86u, (uint16)a3);
        w_u8(0x80115F88u, 0u);
        return result;
    }
    result = r_u8(0x80115F88u);
    if (result)
        return result;
    square = (uint32)a3 * (uint32)a3;
    if (!square)
        xport_mips_break(7);
    value = 683929 / (sint32)square;
    format = r_u32(0x801162D8u);
    w_u8(0x80115F88u, 1u);
    sf_sprintf_one_signed_native(text, format, value);
    return sf_text_add_native(r_u8(0x80115F16u), text, 50, 0);
}

uint32 sub_80044E68(void)
{
    sint32 projected[3], target, current, delta, value;
    uint32 color, packet, first, second, result;
    uint16 item;
    sint32 index;
    FUNCTION_MARKER(0x80044E68, "SCUS_942.40");
    color = 0x404DAEFF;
    target = 0;
    if (r_u32(0x80130D28) || r_u32(0x80130D2C) || r_u32(0x80130D30))
    {
        sf_project_position_native(0x80130D28, r_u32(r_u32(0x80115D84)), projected);
        if (projected[2] > 0)
        {
            value = projected[0];
            if (value < 0)
                value = (sint32)(0 - (uint32)value);
            if (value < 51)
            {
                value = projected[1];
                if (value < 0)
                    value = (sint32)(0 - (uint32)value);
                if (value < 21)
                    target = 30;
            }
        }
    }
    first = r_u32(0x8011C238);
    second = r_u32(0x8011C2E0);
    current = (sint16)(first - second);
    current /= 2;
    if (target > current + 5)
        target = current + 5;
    if (target < current - 5)
        target = current - 5;
    if (target == 30)
    {
        if (r_u32(0x801169A4) & 4)
            color = 0x40070EDB;
        if (r_u16(0x80115F8A) == 0xFFFF)
        {
            first = r_u8(0x80115F16);
            second = r_u32(0x80116370);
            item = (uint16)sub_8008582C((uint8)first, second, -1, 0);
            w_u16(0x80115F8A, item);
            sub_800861AC(item, 1);
        }
    }
    else
    {
        item = r_u16(0x80115F8A);
        if (item != 0xFFFF)
        {
            sub_80086018(item);
            w_u16(0x80115F8A, 0xFFFF);
        }
    }
    result = r_u32(0x8011C234);
    delta = target - current;
    if (result != color)
    {
        packet = 0x8011C3C0;
        for (index = 0; index < 18; ++index)
        {
            w_u32(packet + 12, color);
            packet -= 24;
        }
        result = packet;
    }
    if (!delta)
        return result;
    packet = 0x8011C228;
    for (index = 0; index < 5; ++index)
    {
        first = r_u16(packet + 16);
        second = r_u16(packet + 20);
        w_u16(packet + 16, (uint16)(first + (uint32)delta));
        w_u16(packet + 20, (uint16)(second + (uint32)delta));
        packet += 24;
    }
    packet = 0x8011C2A0;
    for (index = 0; index < 5; ++index)
    {
        first = r_u16(packet + 16);
        second = r_u16(packet + 20);
        w_u16(packet + 16, (uint16)(first - (uint32)delta));
        w_u16(packet + 20, (uint16)(second - (uint32)delta));
        packet += 24;
    }
    first = r_u16(0x8011C1DC);
    second = r_u16(0x8011C1F4);
    w_u16(0x8011C1DC, (uint16)(first + (uint32)delta));
    first = r_u16(0x8011C208);
    w_u16(0x8011C1F4, (uint16)(second - (uint32)delta));
    second = r_u16(0x8011C20C);
    w_u16(0x8011C208, (uint16)(first + (uint32)delta));
    first = r_u16(0x8011C220);
    w_u16(0x8011C20C, (uint16)(second + (uint32)delta));
    second = r_u16(0x8011C224);
    result = first - (uint32)delta;
    w_u16(0x8011C220, (uint16)result);
    w_u16(0x8011C224, (uint16)(second - (uint32)delta));
    return result;
}

uint32 sub_800459F8(uint32 mode)
{
    uint32 candidate, current;
    FUNCTION_MARKER(0x800459F8, "SCUS_942.40");
    candidate = r_u8(0x8010C6E0 + mode);
    current = r_u32(0x80115FB8);
    while (candidate != current)
    {
        if (r_u32(0x80115FBC + 4 * (candidate >> 5)) & (1u << (candidate & 31)))
            break;
        candidate = r_u8(0x8010C6E0 + candidate);
    }
    return candidate;
}

static uint32 sf_46a74_entity(sint32 identity)
{
    return r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
}

static sint32 sf_46a74_type(sint32 identity)
{
    uint32 index = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
    return r_s16(r_u32(0x80116B98u) + 20u * index);
}

static uint32 sf_46a74_friendly(sint32 identity)
{
    if (identity == r_s32(0x80116AB0u))
        return 1u;
    return r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 36u) & 0x4000u;
}

static void sf_46a74_initial_hit(sint32 identity)
{
    sint16 player = r_s16(0x80116AB0u);
    sint16 strength = (sint16)((r_u32(0x8010C558u) >> 6) & 0x3FFu);
    sub_80069CB0(player, player, identity, strength, 15u);
}

static sint32 sf_46a74_scale(uint32 distance)
{
    sint32 scale = (sint32)(3u * distance) / 4;
    if (scale < 17)
        return 16;
    return scale >= 129 ? 128 : scale;
}

void sub_80046A74(sint32 a1, uint8 enabled)
{
    uint32 actor = (uint32)a1, release = 0u, target = 0u, point, state, model, callback, base;
    uint32 flags, index, position[4], target_position[4];
    sint32 direction[3], rotated[3];
    uint32 orientation[4], output[3], distance, counter, next_counter, camera;
    uint64 converted;
    sint32 identity, candidate, slot, health;
    uint32 camera_active, special;
    FUNCTION_MARKER(0x80046A74u, "SCUS_942.40");
    if (!enabled)
    {
        w_u8(0x80116A74, 1u);
        release = 1u;
        goto release_target;
    }
    if (!r_s16(0x80116AE6u) && r_u8(0x80116A74))
    {
        flags = r_u32(0x80115E80u);
        w_u32(0x80115FC8, 0xFFFFFFFFu);
        w_u8(0x80116A74, 0u);
        if (flags && r_s16(0x801169A0) == -1)
        {
            point = sub_8002FC5C(&candidate);
            sub_8003550C(-1, 0);
            if (candidate >= 0)
                target = sf_46a74_entity(candidate);
            if (!target)
                goto reject_candidate;
            identity = r_s16(target + 2u);
            if (sf_46a74_friendly(identity))
            {
                flags = r_u32(0x80115E90u);
                if (!(flags & 1u) && (flags & 0x6000u))
                    goto reject_candidate;
            }
            if (r_u32(r_u32(target + 16u)) & 0x400u)
                goto reject_candidate;
            model = r_u32(target + 28u);
            if (model && (r_u32(model + 32u) & 2u))
                goto reject_candidate;
            if (candidate != 666 && sf_46a74_type(candidate) == 2)
                goto reject_candidate;
            health = r_s16(r_u32(target + 24u) + 8u);
            if (health == 32767 || health <= 0)
                goto reject_candidate;
            flags = r_u32(0x80115E90u);
            w_u16(0x801169A0, (uint16)candidate);
            slot = -1;
            for (index = 0u; index < 15u; ++index)
            {
                if (flags & 1u)
                {
                    slot = (sint32)index;
                    break;
                }
                flags >>= 1;
            }
            sub_8004D114(target, slot);
            sub_8004D278(point);
            sub_80066D74(r_s16(0x801169A0));
            model = r_u32(0x80116B9Cu);
            callback = r_u32(0x80115F94);
            w_u16(r_u32(model + 20u), (uint16)candidate);
            if (callback)
                sf_draft_call(callback, 1u, (const uint32[]){(uint32)(sint32)r_s16(target + 2u)});
            goto candidate_hits;
        reject_candidate:
            w_u16(0x801169A0, 0xFFFFu);
            sub_8004D278(point);
            if (candidate >= 0)
            {
                base = r_u32(0x80115CCC);
                model = r_u32(base + 76 * (uint32)candidate + 52);
                identity = r_s16(model + 2);
                if ((uint32)identity == r_u32(0x80116AB0) || (r_u32(base + 76 * (uint32)identity + 36) & 0x4000))
                    sub_80068720((uint16)candidate);
            }
        candidate_hits:
            if (r_u32(0x80115EA4u))
            {
                index = 0;
                do
                {
                    identity = r_s16(r_u32(0x8012FCC8 + 4 * index) + 2);
                    if (identity == 666 || sf_46a74_type(identity) != 109)
                        sf_46a74_initial_hit(identity);
                    ++index;
                } while (index < r_u32(0x80115EA4));
            }
        }
        else
        {
            state = r_u32(actor + 20u);
            identity = r_s16(state);
            if (identity >= 0 && r_s16(state + 88u) > 0 && r_s16(0x801169A0) == -1)
            {
                base = r_u32(0x80115CCC);
                model = r_u32(base + 76 * (uint32)identity + 52);
                if (r_u8(model + 34u) - 1u < 2u && r_s16(r_u32(model + 24u) + 8u) > 0 && !(r_u32(r_u32(model + 16u)) & 0x400u))
                {
                    point = r_u32(model + 28u);
                    if (!point || !(r_u32(point + 32u) & 2u))
                    {
                        identity = r_s16(r_u32(model + 20u));
                        special = 1;
                        if (identity >= 0 && identity != 666)
                        {
                            point = r_u32(base + 76 * (uint32)identity);
                            special = r_s16(r_u32(0x80116B98) + 20 * point) != 2;
                        }
                        if (identity >= 0 && special)
                        {
                            identity = r_s16(model + 2u);
                            if ((uint32)identity == r_u32(0x80116AB0) || (r_u32(base + 76 * (uint32)identity + 36) & 0x4000))
                                sub_80068720((uint16)identity);
                            else
                            {
                                callback = r_u32(0x80115F94);
                                target = model;
                                if (callback)
                                    sf_draft_call(callback, 1u, (const uint32[]){(uint32)identity});
                            }
                        }
                    }
                }
            }
            if (target)
            {
                sub_8004D114(target, -1);
                state = r_u32(actor + 20u);
                w_u16(0x801169A0, r_u16(target + 2u));
                point = state + 100u;
            }
            else
            {
                state = r_u32(actor + 20u);
                point = state + ((r_u32(state + 4u) & 2u) ? 100u : 116u);
            }
            sub_8004D278(point);
            identity = r_s16(r_u32(actor + 20u) + 94u);
            if (identity >= 0 && (identity == 666 || sf_46a74_type(identity) != 109))
                sf_46a74_initial_hit(identity);
        }
        sub_8006BC98(1, 17, a1, 0);
        goto finish_update;
    }
    if (r_s16(0x80116AE6u) != 2)
        goto finish_update;
    identity = r_s16(0x801169A0);
    if (identity == -1)
        goto request_release;
    target = sf_46a74_entity(identity);
    model = r_u32(target + 28u);
    if (!model || !(r_u32(model + 32u) & 0x200u))
        goto request_release;
    if (r_s32(0x80115FC8) == -1)
    {
        if (r_s16(r_u32(target + 24u) + 8u) > 0)
        {
            sub_80028F3C(identity, 81);
            sub_80057EF0(1, r_s16(0x801169A0), 0, 3200);
            w_u32(0x80115FC8, 0u);
        }
        goto finish_update;
    }
    if (r_u32(0x80115E80u))
        sub_8003550C(-1, 0);
    else
    {
        identity = r_s16(0x801169A0);
        orientation[0] = r_u32(0x80011F10u);
        orientation[1] = r_u32(0x80011F14u);
        orientation[2] = r_u32(0x80011F18u);
        orientation[3] = r_u32(0x80011F1Cu);
        target = sf_46a74_entity(identity);
        model = r_u32(target + 16u);
        special = r_u8(model + 8u) == 2u || (r_u32(model) & 0x100000u);
        point = r_u32(actor + 12u);
        for (index = 0u; index < 4u; ++index)
            position[index] = r_u32(point + 4u * index);
        point = r_u32(target + 12u);
        for (index = 0u; index < 4u; ++index)
            target_position[index] = r_u32(point + 4u * index);
        sf_vector_flat_length_native(position, target_position, &distance);
        direction[0] = (sint32)(position[0] - target_position[0]);
        direction[1] = (sint32)(position[1] - target_position[1]);
        direction[2] = (sint32)(position[2] - target_position[2]);
        sf_vector_normalize_native(direction);
        sf_vector_orient_native(direction, orientation, rotated);
        output[0] = (uint32)sub_800C6D4C(rotated[0], sf_46a74_scale(distance));
        output[1] = (uint32)sub_800C6D4C(rotated[1], sf_46a74_scale(distance));
        output[2] = (uint32)sub_800C6D4C(rotated[2], sf_46a74_scale(distance));
        sf_vector_distance_native((const sint32 *)position, (const sint32 *)target_position, (sint32 *)&distance);
        output[0] += position[0];
        output[2] += position[2];
        output[1] += position[1] + 160u;
        if (!(uint8)sub_8001C960(10) && !(uint8)sub_8001C960(5))
        {
            if (((sint32)distance < 321 && (sub_800EC8F4() & 1)) || ((sint32)distance < 481 && special))
                sf_camera_effect_position_native(1, actor, output, 0x8011C968, 1);
            else
            {
                sub_8001CDAC(1u, target, actor, 1u);
                if ((sint32)distance < 321 || special)
                {
                    camera = r_u32(0x80115D84u);
                    w_u8(camera + 3392u, 1u);
                    point = r_u32(0x80115D84u);
                    w_u32(camera + 3356u, 156u);
                    sub_80018994((sint32)point, 1, 5, 1);
                }
            }
            w_u16(0x8012D69Eu, r_u16(0x8012D69Eu) | 0x40u);
        }
    }
    counter = r_u32(0x80115FC8);
    next_counter = counter + 1u;
    converted = sub_800FEFE4((sint32)counter);
    w_u32(0x80115FC8, next_counter);
    if (sub_800FEDD4((uint32)converted, (uint32)(converted >> 32), 0u, 0x403E0000u))
    {
        converted = sub_800FEFE4((sint32)next_counter);
        if (!sub_800FEDD4((uint32)converted, (uint32)(converted >> 32), 0u, 0x40468000u))
            sub_8004D044();
    }
    else
    {
        sub_8005898C(r_s16(0x801169A0));
        sub_80057EF0(1, r_s16(0x801169A0), 0, 16000);
        sub_80056698(r_s16(0x801169A0));
    }
    if (r_s16(0x80115FC4) == -1)
    {
        point = (uint32)sub_8006BC98(1, 25, (sint32)sf_46a74_entity(r_s16(0x801169A0)), 0);
        w_u16(0x80115FC4, (uint16)point);
    }
    sub_8007EFD0(sf_46a74_entity(r_s16(0x801169A0)));
    state = r_u32(actor + 20u);
    candidate = r_s16(0x801169A0);
    identity = r_s16(state + 90u);
    if (identity != candidate || (r_u32(state + 4u) & 2u))
        goto finish_update;
request_release:
    release = 1u;
finish_update:
    if (r_u8(0x80116A74))
        sub_8003550C(-1, 0);
release_target:
    if (!release)
        return;
    if (r_s16(0x80116AE6u))
    {
        if (!r_u32(0x80115E80u))
        {
            camera_active = (uint8)sub_8001C960(10) || (uint8)sub_8001C960(5);
            sub_8001D0AC(0u, actor, 0u, 0x8011C968u, 1u);
            sub_8001CDAC(0u, actor, 0u, 1u);
            if (camera_active)
                sub_80020210();
            w_u16(0x8012D69Eu, r_u16(0x8012D69Eu) & 0xFFBFu);
        }
        sub_8004D0CC();
        identity = r_s16(0x801169A0);
        if (identity != -1)
        {
            if (r_s16(r_u32(sf_46a74_entity(identity) + 24u) + 8u) > 0)
            {
                converted = sub_800FEFE4(r_s32(0x80115FC8));
                if (sub_800FF1A4((uint32)converted, (uint32)(converted >> 32), 0, 0x403E0000) < 0)
                    sub_80028F3C(identity, 83);
                else
                {
                    sint16 owner = r_s16(actor + 2u);
                    sub_80069CB0(owner, owner, identity, 32767, 82u);
                }
            }
            w_u16(0x801169A0, 0xFFFFu);
        }
        sub_8003550C(0, 0);
        w_u32(0x80115FC8, 0xFFFFFFFFu);
    }
    identity = r_s16(0x80115FC4);
    if (identity != -1)
    {
        sub_8006BE10(1, identity);
        w_u16(0x80115FC4, 0xFFFFu);
    }
}

uint32 sub_8004AC64(sint16 identity)
{
    FUNCTION_MARKER(0x8004AC64u, "SCUS_942.40");
    uint32 table = r_u32(0x80115CCCu);
    uint32 actor = r_u32(table + 76u * (uint32)(sint32)identity + 52u);
    uint32 body, motion, x, y, z, fourth, mode, definition;
    sint32 event, actor_identity;
    if (!actor)
        return 0u;
    body = r_u32(actor + 12u);
    if (!body)
        return 0u;
    motion = r_u32(body + 408u);
    if (!motion)
        return 0u;
    x = r_u32(motion + 8u);
    y = r_u32(motion + 12u);
    z = r_u32(motion + 16u);
    fourth = r_u32(motion + 20u);
    if (!x && !y && !z)
    {
        definition = r_u32(actor + 16u);
        if (r_u8(definition + 8u) != 8u)
            return 1u;
        event = 31;
        goto emit_event;
    }
    mode = r_u32(motion + 60u);
    if (mode == 5u || mode - 8u < 2u)
    {
        if ((sint32)z > 0)
        {
            definition = r_u32(actor + 16u);
            if (r_u32(definition) & 0x200000u)
                return 1u;
            event = 26;
        }
        else if ((sint32)z < 0)
        {
            definition = r_u32(actor + 16u);
            if (r_u32(definition) & 0x400000u)
                return 1u;
            event = 69;
        }
        else
            return 1u;
    }
    else if ((sint32)x < 0)
    {
        definition = r_u32(actor + 16u);
        if (r_u8(definition + 8u) != 8u)
            return 1u;
        event = (uint8)sub_8008B164((sint32)actor, 15, 1) ? 29 : 31;
    }
    else if ((sint32)x > 0)
    {
        definition = r_u32(actor + 16u);
        if (r_u8(definition + 8u) != 8u)
            return 1u;
        event = (uint8)sub_8008B164((sint32)actor, 14, 1) ? 30 : 31;
    }
    else
        return 1u;
emit_event:
    actor_identity = r_s16(actor + 2u);
    sub_80028F3C(actor_identity, event);
    return 1u;
}

uint32 sub_8004D278(uint32 position)
{
    sint32 identity, distance, direction[3];
    uint32 raw_distance;
    uint32 player = 0u, table, actor, mode, model, points, point, point_index = 0u, axis;
    uint32 selected[4], result, magnitude, first, second, third, fourth, effect;
    FUNCTION_MARKER(0x8004D278u, "SCUS_942.40");
    identity = r_s16(0x801169A0u);
    if (identity >= 0)
    {
        table = r_u32(0x80115CCCu);
        player = r_u32(table + 76u * (uint32)identity + 52u);
    }
    actor = r_u32(0x80116B9Cu);
    sub_800456D0((sint32)actor, 0x8011CE88u);
    actor = r_u32(0x80116B9Cu);
    mode = r_u32(0x80115E80u);
    w_u32(0x80116740u, actor);
    w_u8(0x8011674Cu, (uint8)mode);
    if (player)
    {
        model = r_u32(player + 8u);
        point_index = r_u8(0x80116744u);
        points = r_u32(model + 24u);
        point = r_u32(points + 4u * point_index);
        selected[0] = r_u32(point + 20u);
        for (axis = 1u; axis < 3u; ++axis)
        {
            model = r_u32(player + 8u);
            points = r_u32(model + 24u);
            point = r_u32(points + 4u * point_index);
            selected[axis] = r_u32(point + 20u + 4u * axis);
        }
        selected[1] = 0u - selected[1];
    }
    else
        for (axis = 0u; axis < 4u; ++axis)
            selected[axis] = r_u32(position + 4u * axis);
    direction[0] = r_u32(0x8011CE88u) - selected[0];
    first = r_u32(0x8011CE8Cu);
    second = r_u32(0x8011CE90u);
    direction[1] = first - selected[1];
    direction[2] = second - selected[2];
    sf_vector_normalize_native(direction);
    sf_spatial_distance_guest_vector_native(0x8011CE88u, selected, &raw_distance);
    distance = (sint32)raw_distance;
    w_u16(0x80116734u, (uint16)(distance < 2561 ? distance / 20 : 128));
    w_u32(0x8011CEA8u, (sint32)(0u - (uint32)direction[0]) >> 4);
    w_u32(0x8011CEACu, (sint32)(0u - (uint32)direction[1]) >> 4);
    magnitude = distance >> 8;
    w_u16(0x8011672Cu, (uint16)magnitude);
    w_u32(0x8011CEB0u, (sint32)(0u - (uint32)direction[2]) >> 4);
    if (magnitude & 0x8000u)
        w_u16(0x8011672Cu, 0);
    magnitude = r_u16(0x8011672Cu);
    w_u32(0x8011697Cu, 0x100000u);
    w_u16(0x80116730u, (uint16)magnitude);
    if (player)
        selected[3] = 0u;
    sf_effect_origin_native(selected);
    sub_8004C5F0(1, 0xFFFFFFu);
    sub_8004C70C(0x8011CEA8u, 0, 0);
    effect = sub_8004C0E8(32, 0);
    if (effect)
    {
        w_u8(effect + 35u, 10);
        w_u32(effect + 44u, 5u);
        w_u16(effect + 28u, 0);
        w_u16(effect + 26u, 0);
        w_u32(effect + 48u, 3u);
        sub_8004C7B0(effect, 32);
        w_u8(effect + 39u, 0);
        w_u8(effect + 38u, 251);
        first = r_u32(0x8011CE88u);
        second = r_u32(0x8011CE8Cu);
        third = r_u32(0x8011CE90u);
        w_u32(0x8011CE98u, first);
        w_u32(0x8011CE9Cu, second);
        w_u32(0x8011CEA0u, third);
        fourth = r_u32(0x8011CE94u);
        w_u32(0x8011CEA4u, fourth);
        actor = r_u32(0x8011CE04u);
        w_u16(0x80116AE6u, 1);
        w_u32(0x8011673Cu, effect);
        sub_800DC8AC(actor, 0, (sint32)0x8011CE88u);
        sub_800CD624((sint32)0x8011CDD8u, 100, 0xFF0000);
        if (!r_u32(0x8011CDD8u))
            sub_800CD630(0x8011CDD8u);
    }
    actor = r_u32(0x80116B9Cu);
    model = r_u32(actor + 20u);
    result = r_u16(model + 96u);
    w_u8(0x80116748u, (uint8)result);
    return result;
}

static sint32 sf_impact_spray_values(sint32 a1, sint32 a2, uint32 a3, sint32 a4, const uint32 *native_position, const uint32 *native_direction)
{
    uint32 entity = 0u, mode = 0u, origin[4], velocity[4];
    sint32 direction[3];
    uint32 index;
    uint32 camera_root, camera, product, primary, secondary;
    sint32 shade = 0, axis;
    if (a2 >= 0)
        entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2 + 52u);
    if (r_u32(0x80115E80u) && (uint32)a2 == r_u32(0x80116AB0u))
        return 0;
    if (native_direction)
    {
        for (index = 0u; index < 3u; ++index)
            direction[index] = (sint32)native_direction[index];
        sf_vector_normalize_native(direction);
    }
    else
        sf_vector_normalize_guest_output_native((uint32)a4, direction);
    for (index = 0u; index < 3u; ++index)
        velocity[index] = direction[index];
    origin[0] = (native_position ? native_position[0] : r_u32(a3)) + (direction[0] >> 10);
    origin[1] = (native_position ? native_position[1] : r_u32(a3 + 4u)) + (direction[1] >> 10);
    origin[2] = (native_position ? native_position[2] : r_u32(a3 + 8u)) + (direction[2] >> 10);
    origin[3] = 0u;
    sf_effect_origin_native(origin);
    sub_8004C5C8(1365, 0, 255);
    sub_8004C654(8, 0x406080);
    if (entity)
        shade = (sint16)sub_800D0028(r_u32(entity + 8u));
    if ((uint32)a2 == r_u32(0x80116AB0u))
    {
        camera_root = r_u32(0x80115D84u);
        camera = r_u32(r_u32(camera_root));
        axis = r_s16(camera + 4u);
        product = (uint32)direction[0] * (uint32)axis;
        camera = r_u32(r_u32(camera_root));
        r_s16(camera + 10u);
        camera = r_u32(r_u32(camera_root));
        axis = r_s16(camera + 16u);
        product += (uint32)direction[2] * (uint32)axis;
        mode = 8u;
        shade += (sint32)product <= 0 ? -20 : 50;
    }
    w_u32(0x8011697Cu, mode | (entity ? 0x10420u : 0x420u));
    sf_effect_velocity_native(velocity, 8191, 2);
    primary = sub_8004C0E8(8, 0);
    if (!primary)
        return 0;
    w_u8(primary + 35u, 5u);
    w_u16(primary + 26u, 0xFFC0u);
    w_u32(primary + 44u, 7u);
    w_u16(primary + 28u, 0u);
    w_u32(primary + 48u, 3u);
    sub_8004C7B0(primary, 8);
    w_u16(primary + 20u, a2);
    w_u8(primary + 36u, 3u);
    w_u8(primary + 38u, shade);
    if (a1 < 0)
        return primary;
    if (!(r_u32(r_u32(entity + 16u)) & 2u))
        return primary;
    sf_effect_origin_native(origin);
    sub_8004C5C8(1365, 0, 255);
    sub_8004C654(5, 0x808080);
    w_u32(0x8011697Cu, mode | (entity ? 0x20220u : 0x220u));
    sf_effect_velocity_native(velocity, 511, 0);
    secondary = sub_8004C0E8(6, 0);
    if (secondary)
    {
        w_u8(secondary + 35u, 6u);
        w_u16(secondary + 26u, 0xFFF0u);
        w_u16(secondary + 28u, 0u);
        w_u32(secondary + 44u, 9u);
        w_u32(secondary + 48u, 0u);
        sub_8004C7B0(secondary, 6);
        w_u8(secondary + 38u, shade);
        w_u16(secondary + 20u, a2);
    }
    return primary;
}

sint32 sub_8004F048(sint32 a1, sint32 a2, uint32 a3, sint32 a4)
{
    FUNCTION_MARKER(0x8004F048u, "SCUS_942.40");
    return sf_impact_spray_values(a1, a2, a3, a4, NULL, NULL);
}

sint32 sf_impact_spray_native(sint32 source, sint32 identity, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction)
{
    return sf_impact_spray_values(source, identity, position, (sint32)direction, native_position, native_direction);
}

static sint32 sf_actor_missile_target_values(sint32 identity, uint32 target, const uint32 *native_target)
{
    uint32 actor, origin[3], distance, velocity[3], effect, record, value;
    sint32 direction[3], steps, node, result;
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 52u);
    if (!sf_inventory_world_position_native(actor, origin))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "80050724: required inventory origin is unavailable\n"));
        abort();
    }
    direction[0] = (native_target ? native_target[0] : r_u32(target)) - origin[0];
    direction[1] = (native_target ? native_target[1] : r_u32(target + 4u)) - origin[1];
    direction[2] = (native_target ? native_target[2] : r_u32(target + 8u)) - origin[2];
    sf_vector_normalize_native(direction);
    if (native_target)
        sf_spatial_distance_native(origin, native_target, &distance);
    else
        sf_spatial_distance_native_guest(origin, target, &distance);
    steps = (sint32)distance / 128;
    if (steps <= 0)
        steps = 1;
    velocity[0] = (uint32)direction[0] << 7;
    velocity[2] = (uint32)direction[2] << 7;
    velocity[1] = (uint32)direction[1] << 7;
    effect = sub_8004C0E8(1, 0);
    if (!effect)
        return 0;
    value = (native_target ? native_target[0] : r_u32(target));
    node = r_s16(effect + 30u);
    w_u16(effect + 8u, value);
    w_u16(effect + 10u, (native_target ? native_target[1] : r_u32(target + 4u)));
    value = (native_target ? native_target[2] : r_u32(target + 8u));
    w_u16(effect + 22u, 0xFFFFu);
    w_u32(effect + 44u, 8u);
    w_u32(effect + 48u, 5u);
    w_u16(effect + 24u, identity);
    w_u8(effect + 39u, steps);
    w_u16(effect + 12u, value);
    record = 0x80137740u + 104u * (uint32)node;
    w_u32(record, origin[0] << 12);
    w_u32(record + 4u, origin[1] << 12);
    w_u32(record + 8u, origin[2] << 12);
    w_u32(record + 16u, velocity[0]);
    w_u32(record + 20u, velocity[1]);
    w_u32(record + 24u, velocity[2]);
    w_u32(record + 28u, 0u);
    w_u16(record + 36u, 1u);
    sf_model_set_position_native(r_u32(0x8011CE04u), 0u, origin);
    sub_800CD624(0x8011CDD8u, 100, 0xFFFF);
    if (!r_u32(0x8011CDD8u))
        sub_800CD630(0x8011CDD8u);
    result = (sint32)distance >> 5;
    w_u16(effect + 26u, result);
    w_u16(record + 98u, 0u);
    w_u16(record + 100u, 2048 / steps);
    return result;
}

sint32 sub_80050724(sint32 identity, uint32 target)
{
    FUNCTION_MARKER(0x80050724u, "SCUS_942.40");
    return sf_actor_missile_target_values(identity, target, NULL);
}

sint32 sf_actor_missile_target_native(sint32 identity, const uint32 target[3])
{
    return sf_actor_missile_target_values(identity, 0, target);
}

uint32 sub_80050980(uint32 effect)
{
    uint32 record, phase, increment, dx, dy, dz, x, y, z, product, position[4], colour;
    sint32 wave, amplitude;
    FUNCTION_MARKER(0x80050980u, "SCUS_942.40");
    record = 0x80137740u + 104u * (uint32)r_s16(effect + 30u);
    phase = r_u16(record + 98u);
    increment = r_u16(record + 100u);
    dx = r_u32(record + 16u);
    dy = r_u32(record + 20u);
    dz = r_u32(record + 24u);
    phase += increment;
    x = r_u32(record);
    w_u16(record + 98u, phase);
    w_u32(record, x + dx);
    y = r_u32(record + 4u);
    z = r_u32(record + 8u);
    w_u32(record + 4u, y + dy);
    w_u32(record + 8u, z + dz);
    wave = rsin((sint16)phase);
    amplitude = r_s16(effect + 26u);
    product = (uint32)amplitude * (uint32)wave;
    position[0] = r_s32(record) >> 12;
    position[1] = (sint32)(r_u32(record + 4u) + product) >> 12;
    position[2] = r_s32(record + 8u) >> 12;
    position[3] = 0u;
    colour = (((randPSX() & 127u) + 32u) << 8) + 255u;
    sf_effect_ray_native(-1, position, record + 16u, colour);
    sub_800CD624(0x8011CDD8u, 100, colour);
    return sf_model_set_position_native(r_u32(0x8011CE04u), 0u, position);
}

static sint32 sf_52480_type(sint32 identity)
{
    uint32 index = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
    return r_s16(r_u32(0x80116B98u) + 20u * index);
}

static sint32 sf_effect_grid_bounds_values(sint32 a1, sint32 a2, uint32 a3, uint32 a4, uint32 fallbackvector, const uint32 *native_first, const uint32 *native_second, const uint32 *native_fallback)
{
    uint32 direction[4], extent[4], midpoint[3], relative[4], position[3], delta[3];
    uint16 texture[6];
    uint32 special = 0u, property = 0u, model, dx, dy, dz, primary, secondary;
    uint32 index, particle, second_particle, count, kind, reference, value;
    uint32 second_x, first_x, second_y, first_y, second_z, first_z;
    sint32 identity, height, vertical_steps, horizontal_steps, step_x, step_y, step_z;
    sint32 particle_index, next_index, random_offset, scale, wobble;
    direction[0] = r_u32(0x80011F60u);
    direction[1] = r_u32(0x80011F64u);
    direction[2] = r_u32(0x80011F68u);
    direction[3] = r_u32(0x80011F6Cu);
    identity = r_s16((uint32)a2 + 2u);
    if (a2)
    {
        model = r_u32(r_u32((uint32)a2 + 8u) + 16u);
        if ((r_u32(model + 40u) & 0x4000000u) && !sf_texture_metrics_native(r_u32(model + 32u), texture))
        {
            special = 0x8000u;
            w_u16(0x8011675Cu, texture[1]);
            w_u16(0x80116758u, texture[0]);
            w_u16(0x80116760u, texture[2] - 1u);
            w_u16(0x80116764u, texture[3] - 1u);
            value = GetTPage(1, 1, (sint16)texture[0], (sint16)texture[1]);
            w_u16(0x80116750u, value);
            w_u16(0x80116754u, ((uint32)texture[5] << 6) | ((texture[4] >> 4) & 63u));
        }
    }
    second_x = (native_second ? native_second[0] : r_u32(a4));
    first_x = (native_first ? native_first[0] : r_u32(a3));
    second_y = (native_second ? native_second[1] : r_u32(a4 + 4u));
    first_y = (native_first ? native_first[1] : r_u32(a3 + 4u));
    dx = second_x - first_x;
    if ((sint32)dx < 0)
        dx = 0u - dx;
    dy = second_y - first_y;
    if (identity == 666 || sf_52480_type(identity) != 49)
    {
        height = (native_first ? (sint32)((sint32)dy <= 0 ? native_second[1] : native_first[1]) : r_s32((sint32)dy <= 0 ? a4 + 4u : a3 + 4u));
        if ((uint32)a1 == r_u32(0x80116AB0u) && r_s16(0x80116B58u) < (sint32)((uint32)height - 32u))
            property = 16u;
        height = sub_800511A0(height);
    }
    else
        height = (sint32)((sint32)dy <= 0 ? second_y : first_y);
    second_z = (native_second ? native_second[2] : r_u32(a4 + 8u));
    first_z = (native_first ? native_first[2] : r_u32(a3 + 8u));
    dz = second_z - first_z;
    if ((sint32)dz < 0)
        dz = 0u - dz;
    extent[0] = sub_80052448((sint32)dx);
    extent[1] = sub_80052448((sint32)dy);
    extent[2] = sub_80052448((sint32)dz);
    first_x = (native_first ? native_first[0] : r_u32(a3));
    second_x = (native_second ? native_second[0] : r_u32(a4));
    midpoint[0] = (sint32)(first_x + second_x) >> 1;
    first_y = (native_first ? native_first[1] : r_u32(a3 + 4u));
    second_y = (native_second ? native_second[1] : r_u32(a4 + 4u));
    midpoint[1] = (sint32)(first_y + second_y) >> 1;
    first_z = (native_first ? native_first[2] : r_u32(a3 + 8u));
    second_z = (native_second ? native_second[2] : r_u32(a4 + 8u));
    midpoint[2] = (sint32)(first_z + second_z) >> 1;
    extent[3] = 0u;
    if (a1 < 0)
    {
        for (index = 0u; index < (native_fallback ? 3u : 4u); ++index)
            relative[index] = native_fallback ? native_fallback[index] : r_u32(fallbackvector + 4u * index);
    }
    else
    {
        reference = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a1 + 52u);
        position[0] = r_u32(r_u32(r_u32(reference + 8u) + 12u) + 20u);
        position[1] = r_u32(r_u32(r_u32(reference + 8u) + 12u) + 24u);
        position[2] = r_u32(r_u32(r_u32(reference + 8u) + 12u) + 28u);
        position[1] = 0u - position[1];
        relative[0] = position[0] - midpoint[0];
        relative[1] = position[1] - midpoint[1];
        relative[2] = position[2] - midpoint[2];
    }
    kind = (sint32)dz < (sint32)dx ? 3u : 6u;
    if (identity == 666 || sf_52480_type(identity) != 49)
    {
        if (kind == 3u)
            direction[2] = (sint32)relative[2] > 0 ? (uint32)-16384 : 16384u;
        else
            direction[0] = (sint32)relative[0] > 0 ? (uint32)-16384 : 16384u;
    }
    if (special)
    {
        uint32 x = (native_first ? native_first[kind == 3u ? 0u : 2u] : r_u32(kind == 3u ? a3 : a3 + 8u));
        uint32 y = (native_first ? native_first[1] : r_u32(a3 + 4u));
        w_u16(0x80116770u, kind == 3u ? dx : dz);
        w_u16(0x80116774u, dy);
        w_u16(0x80116768u, x);
        w_u16(0x8011676Cu, y);
    }
    vertical_steps = (randPSX() & 1) + 2;
    horizontal_steps = vertical_steps - (randPSX() & 1);
    if (horizontal_steps < 2)
        horizontal_steps = 1;
    if (native_first)
        sf_segment_extent_native(native_first, native_second, extent);
    else
        sf_segment_extent_guest_native(a3, a4, extent);
    sub_8004C5C8(1365, 0, 0);
    sub_8004C5F0(1, special ? 0x3F3F3Fu : 0xEF9F9Fu);
    w_u32(0x8011697Cu, special | 0x202u);
    sf_effect_velocity_native(direction, 511, 0);
    count = 2u * ((uint32)vertical_steps + (uint32)horizontal_steps);
    primary = sub_8004C0E8(count, 0);
    if (primary)
    {
        w_u8(primary + 35u, 16u);
        w_u16(primary + 26u, 0xD6EAu);
        w_u32(primary + 44u, 3u);
        w_u16(primary + 28u, height);
        w_u32(primary + 48u, 1u);
        sub_8004C7B0(primary, count);
        w_u8(primary + 38u, property);
    }
    if (r_s16(0x80116AE4u) + 12 < 120)
    {
        sf_effect_bounds_native(midpoint, extent);
        sub_8004C5C8(512, 3, 31);
        w_u32(0x8011697Cu, 642u);
        sf_effect_velocity_native(direction, 0, 0);
        secondary = sub_8004C0E8(6, 0);
        if (secondary)
        {
            w_u16(secondary + 26u, 0xD66Au);
            w_u16(secondary + 28u, height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            w_u8(secondary + 35u, (sint32)extent[1] >> 3);
            sub_8004C7B0(secondary, 6);
            w_u8(secondary + 38u, property);
        }
        secondary = sub_8004C0E8(6, 0);
        if (secondary)
        {
            w_u16(secondary + 26u, 0xD7EAu);
            w_u16(secondary + 28u, height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            w_u8(secondary + 35u, (sint32)extent[1] >> 3);
            sub_8004C7B0(secondary, 6);
            w_u8(secondary + 38u, property);
        }
    }
    if (!primary)
        return 0;
    particle_index = r_s16(primary + 30u);
    if (particle_index < 0)
        return primary;
    w_u8(primary + 37u, kind);
    random_offset = (randPSX() & 63) - 31;
    second_y = (native_second ? native_second[1] : r_u32(a4 + 4u));
    first_y = (native_first ? native_first[1] : r_u32(a3 + 4u));
    step_y = (sint32)(second_y - first_y) / vertical_steps;
    position[1] = first_y;
    for (index = 0u; (sint32)index < vertical_steps; ++index)
    {
        particle = 0x80137740u + 104u * (uint32)particle_index;
        scale = (randPSX() & 7) + 7;
        position[0] = (native_first ? native_first[0] : r_u32(a3));
        position[2] = (native_first ? native_first[2] : r_u32(a3 + 8u));
        delta[0] = 0u;
        delta[2] = 0u;
        delta[1] = (sint32)((uint32)scale * (uint32)step_y) >> 4;
        sf_effect_grid_particle_native(particle, position, delta, midpoint, kind, special);
        w_u32(particle + 20u, (uint32)((randPSX() & 15) + 1) << 11);
        wobble = random_offset >> (scale & 1);
        w_u16(particle + 100u, wobble);
        next_index = r_s16(particle + 38u);
        if (next_index < 0)
            return primary;
        position[0] = (native_second ? native_second[0] : r_u32(a4));
        position[2] = (native_second ? native_second[2] : r_u32(a4 + 8u));
        second_particle = 0x80137740u + 104u * (uint32)next_index;
        sf_effect_grid_particle_native(second_particle, position, delta, midpoint, kind, special);
        position[1] += (uint32)step_y;
        w_u16(second_particle + 100u, wobble);
        particle_index = r_s16(second_particle + 38u);
        if (particle_index < 0)
            return primary;
    }
    second_x = (native_second ? native_second[0] : r_u32(a4));
    first_x = (native_first ? native_first[0] : r_u32(a3));
    step_x = (sint32)(second_x - first_x) / horizontal_steps;
    second_z = (native_second ? native_second[2] : r_u32(a4 + 8u));
    first_z = (native_first ? native_first[2] : r_u32(a3 + 8u));
    step_z = (sint32)(second_z - first_z) / horizontal_steps;
    position[0] = first_x;
    position[2] = (native_first ? native_first[2] : r_u32(a3 + 8u));
    for (index = 0u; (sint32)index < horizontal_steps; ++index)
    {
        particle = 0x80137740u + 104u * (uint32)particle_index;
        position[1] = (native_first ? native_first[1] : r_u32(a3 + 4u));
        scale = (randPSX() & 7) + 7;
        delta[1] = 0u;
        delta[0] = (sint32)((uint32)scale * (uint32)step_x) >> 4;
        delta[2] = (sint32)((uint32)scale * (uint32)step_z) >> 4;
        sf_effect_grid_particle_native(particle, position, delta, midpoint, kind, special);
        w_u32(particle + 20u, (uint32)((randPSX() & 15) + 1) << 11);
        wobble = random_offset >> (scale & 1);
        w_u16(particle + 100u, wobble);
        position[1] = (native_second ? native_second[1] : r_u32(a4 + 4u));
        next_index = r_s16(particle + 38u);
        if (next_index < 0)
            return primary;
        second_particle = 0x80137740u + 104u * (uint32)next_index;
        sf_effect_grid_particle_native(second_particle, position, delta, midpoint, kind, special);
        position[0] += (uint32)step_x;
        position[2] += (uint32)step_z;
        w_u16(second_particle + 100u, wobble);
        particle_index = r_s16(second_particle + 38u);
        if (particle_index < 0)
            return primary;
    }
    return primary;
}

sint32 sub_80052480(sint32 a1, sint32 a2, uint32 a3, uint32 a4, uint32 fallbackvector)
{
    FUNCTION_MARKER(0x80052480u, "SCUS_942.40");
    return sf_effect_grid_bounds_values(a1, a2, a3, a4, fallbackvector, NULL, NULL, NULL);
}

uint32 sf_effect_grid_bounds_native(sint32 source, uint32 actor, const uint32 first[4], const uint32 second[4], uint32 direction)
{
    return (uint32)sf_effect_grid_bounds_values(source, (sint32)actor, 0, 0, direction, first, second, NULL);
}

uint32 sf_effect_grid_bounds_vectors_native(sint32 source, uint32 actor, const uint32 first[4], const uint32 second[4], const uint32 direction[3])
{
    return (uint32)sf_effect_grid_bounds_values(source, (sint32)actor, 0, 0, 0, first, second, direction);
}

static sint32 sf_paired_effect_grid_values(sint32 a1, sint32 a2, uint32 a3, uint32 a4, const uint32 *native_first, const uint32 *native_second)
{
    uint32 auxiliary, vertices = 0u;
    uint32 midpoint[3], extent[4], position[3], delta[3];
    uint32 special = 0u, primary, secondary, index, particle, second_particle;
    uint32 dx, dy, dz, count, first_x, second_x, first_y, second_y, first_z, second_z;
    sint32 height, x_steps, z_steps, random_offset, step_x, step_y, step_z;
    sint32 particle_index, next_index, scale, wobble;
    sf_path_record_native(a2, &auxiliary, &vertices);
    if (vertices)
        height = r_s16(r_u32(vertices + 4u) + 10u);
    else
        height = sub_800511A0((sint32)(native_first ? native_first[1] : r_u32(a3 + 4u)));
    if (a2 != 666)
    {
        index = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2);
        if (r_s16(r_u32(0x80116B98u) + 20u * index) == 86)
        {
            special = 0x8000u;
            height = -444;
        }
    }
    first_x = (native_first ? native_first[0] : r_u32(a3));
    second_x = (native_second ? native_second[0] : r_u32(a4));
    second_y = (native_second ? native_second[1] : r_u32(a4 + 4u));
    first_y = (native_first ? native_first[1] : r_u32(a3 + 4u));
    first_z = (native_first ? native_first[2] : r_u32(a3 + 8u));
    second_z = (native_second ? native_second[2] : r_u32(a4 + 8u));
    dx = second_x - first_x;
    if ((sint32)dx < 0)
        dx = 0u - dx;
    dy = second_y - first_y;
    if ((sint32)dy < 0)
        dy = 0u - dy;
    dz = second_z - first_z;
    if ((sint32)dz < 0)
        dz = 0u - dz;
    extent[0] = sub_80052448((sint32)dx);
    extent[1] = sub_80052448((sint32)dy);
    extent[2] = sub_80052448((sint32)dz);
    first_x = (native_first ? native_first[0] : r_u32(a3));
    second_x = (native_second ? native_second[0] : r_u32(a4));
    midpoint[0] = (sint32)(first_x + second_x) >> 1;
    first_y = (native_first ? native_first[1] : r_u32(a3 + 4u));
    second_y = (native_second ? native_second[1] : r_u32(a4 + 4u));
    midpoint[1] = (sint32)(first_y + second_y) >> 1;
    first_z = (native_first ? native_first[2] : r_u32(a3 + 8u));
    second_z = (native_second ? native_second[2] : r_u32(a4 + 8u));
    midpoint[2] = (sint32)(first_z + second_z) >> 1;
    extent[3] = 0u;
    if (special)
    {
        uint32 x = (native_first ? native_first[0] : r_u32(a3));
        uint32 z = (native_first ? native_first[2] : r_u32(a3 + 8u));
        w_u16(0x80116770u, dx);
        w_u16(0x80116774u, dz);
        w_u16(0x80116768u, x);
        w_u16(0x8011676Cu, z);
    }
    x_steps = (randPSX() & 3) + 1;
    z_steps = (randPSX() & 3) + 1;
    sf_effect_bounds_native(midpoint, extent);
    sub_8004C5C8(1365, 0, 0);
    sub_8004C5F0(1, 0xEF9F9Fu);
    w_u32(0x8011697Cu, special | 0x202u);
    sub_8004C70C(0x8010C888u, 0, 0);
    count = 2u * ((uint32)x_steps + (uint32)z_steps);
    primary = sub_8004C0E8(count, 0);
    if (primary)
    {
        w_u8(primary + 35u, 16u);
        w_u16(primary + 26u, 0xD6EAu);
        w_u32(primary + 44u, 3u);
        w_u16(primary + 28u, height);
        w_u32(primary + 48u, 1u);
        sub_8004C7B0(primary, count);
    }
    if (r_s16(0x80116AE4u) + 12 < 120)
    {
        sf_effect_bounds_native(midpoint, extent);
        sub_8004C5C8(512, 3, 31);
        w_u32(0x8011697Cu, 642u);
        secondary = sub_8004C0E8(6, 0);
        if (secondary)
        {
            w_u16(secondary + 26u, 0xD66Au);
            w_u16(secondary + 28u, height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            w_u8(secondary + 35u, (sint32)extent[0] >> 4);
            sub_8004C7B0(secondary, 6);
        }
        secondary = sub_8004C0E8(6, 0);
        if (secondary)
        {
            w_u16(secondary + 26u, 0xD7EAu);
            w_u16(secondary + 28u, height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            w_u8(secondary + 35u, (sint32)extent[0] >> 3);
            sub_8004C7B0(secondary, 6);
        }
    }
    if (!primary)
        return 0;
    particle_index = r_s16(primary + 30u);
    if (particle_index < 0)
        return primary;
    w_u8(primary + 37u, 3u);
    random_offset = randPSX();
    first_y = (native_first ? native_first[1] : r_u32(a3 + 4u));
    second_y = (native_second ? native_second[1] : r_u32(a4 + 4u));
    step_y = (sint32)(second_y - first_y) / x_steps;
    first_x = (native_first ? native_first[0] : r_u32(a3));
    second_x = (native_second ? native_second[0] : r_u32(a4));
    first_y = (native_first ? native_first[1] : r_u32(a3 + 4u));
    position[0] = first_x;
    step_x = (sint32)(second_x - first_x) / x_steps;
    position[1] = first_y;
    random_offset = (random_offset & 63) - 31;
    for (index = 0u; (sint32)index < x_steps; ++index)
    {
        particle = 0x80137740u + 104u * (uint32)particle_index;
        position[2] = (native_first ? native_first[2] : r_u32(a3 + 8u));
        scale = (randPSX() & 7) + 7;
        delta[2] = 0u;
        delta[0] = (sint32)((uint32)scale * (uint32)step_x) >> 4;
        delta[1] = (sint32)((uint32)scale * (uint32)step_y) >> 4;
        sf_effect_grid_particle_native(particle, position, delta, midpoint, 3, special);
        w_u32(particle + 20u, (uint32)((randPSX() & 15) + 1) << 11);
        wobble = random_offset >> (scale & 1);
        w_u16(particle + 100u, wobble);
        position[2] = (native_second ? native_second[2] : r_u32(a4 + 8u));
        next_index = r_s16(particle + 38u);
        if (next_index < 0)
            return primary;
        second_particle = 0x80137740u + 104u * (uint32)next_index;
        sf_effect_grid_particle_native(second_particle, position, delta, midpoint, 3, special);
        position[0] += (uint32)step_x;
        position[1] += (uint32)step_y;
        w_u32(second_particle + 20u, (uint32)((randPSX() & 15) + 1) << 11);
        w_u16(second_particle + 100u, wobble);
        particle_index = r_s16(second_particle + 38u);
        if (particle_index < 0)
            return primary;
    }
    first_y = (native_first ? native_first[1] : r_u32(a3 + 4u));
    second_y = (native_second ? native_second[1] : r_u32(a4 + 4u));
    step_y = (sint32)(second_y - first_y) / z_steps;
    first_z = (native_first ? native_first[2] : r_u32(a3 + 8u));
    second_z = (native_second ? native_second[2] : r_u32(a4 + 8u));
    step_z = (sint32)(second_z - first_z) / z_steps;
    position[1] = first_y;
    position[2] = (native_first ? native_first[2] : r_u32(a3 + 8u));
    for (index = 0u; (sint32)index < z_steps; ++index)
    {
        particle = 0x80137740u + 104u * (uint32)particle_index;
        position[0] = (native_first ? native_first[0] : r_u32(a3));
        scale = (randPSX() & 7) + 7;
        delta[0] = 0u;
        delta[1] = (sint32)((uint32)scale * (uint32)step_y) >> 4;
        delta[2] = (sint32)((uint32)scale * (uint32)step_z) >> 4;
        sf_effect_grid_particle_native(particle, position, delta, midpoint, 6, special);
        w_u32(particle + 20u, (uint32)((randPSX() & 15) + 1) << 11);
        wobble = random_offset >> (scale & 1);
        w_u16(particle + 100u, wobble);
        position[0] = (native_second ? native_second[0] : r_u32(a4));
        next_index = r_s16(particle + 38u);
        if (next_index < 0)
            return primary;
        second_particle = 0x80137740u + 104u * (uint32)next_index;
        sf_effect_grid_particle_native(second_particle, position, delta, midpoint, 6, special);
        position[1] += (uint32)step_y;
        position[2] += (uint32)step_z;
        w_u32(second_particle + 20u, (uint32)((randPSX() & 15) + 1) << 11);
        w_u16(second_particle + 100u, wobble);
        particle_index = r_s16(second_particle + 38u);
        if (particle_index < 0)
            return primary;
    }
    return primary;
}

sint32 sub_80052EF8(sint32 a1, sint32 a2, uint32 a3, uint32 a4)
{
    FUNCTION_MARKER(0x80052EF8u, "SCUS_942.40");
    return sf_paired_effect_grid_values(a1, a2, a3, a4, NULL, NULL);
}

uint32 sf_paired_effect_grid_native(sint32 source, sint32 identity, const uint32 first[4], const uint32 second[4])
{
    return (uint32)sf_paired_effect_grid_values(source, identity, 0, 0, first, second);
}

sint32 sub_80056C3C(sint32 a1, sint32 a2)
{
    uint32 entity = (uint32)a1, table, identity, parent, state, value, source;
    FUNCTION_MARKER(0x80056C3Cu, "SCUS_942.40");
    state = r_u32(entity + 28u);
    value = r_u32(state + 32u) & 16u;
    if (!value)
        return 0;
    for (;;)
    {
        identity = (uint32)r_s16(entity + 2u);
        table = r_u32(0x80115CCCu);
        parent = r_u32(table + 76u * identity + 48u);
        value = parent << 2;
        if ((sint32)parent < 0)
            return (sint32)value;
        entity = r_u32(table + 76u * parent + 52u);
        state = r_u32(entity + 28u);
        if (!state)
            return 0;
        if (r_s16(r_u32(entity + 24u) + 8u) <= 0)
            continue;
        if (a2)
        {
            value = r_u8(entity + 35u);
            w_u8(entity + 33u, 255u);
            w_u8(entity + 35u, (uint8)(value & 0xFDu));
            source = r_u32(0x80115D84u);
            source = r_u32(source);
            (void)source;
            sub_8008187C(entity);
        }
        else
            w_u8(entity + 33u, 1u);
    }
}

uint32 sub_80056D40(sint32 identity, sint32 activate)
{
    uint32 table, entity, record, flags, control, current, state, candidate;
    sint32 found = -1;
    FUNCTION_MARKER(0x80056D40u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    entity = r_u32(table + 76u * (uint32)identity + 52u);
    record = table + 76u * (uint32)r_s16(entity + 2u);
    if (!r_u8(record + 36u))
    {
        flags = r_u32(record + 36u) & 0x3000u;
        if (flags != 0x1000u && flags != 0x2000u)
            return 0xFFFFFFFFu;
    }
    control = r_u32(entity + 16u);
    flags = r_u32(control);
    w_u16(0x8011679Cu, (uint16)identity);
    current = entity;
    if (!(flags & 0x100u))
        sub_80028F3C(identity, 43);
    for (;;)
    {
        table = r_u32(0x80115CCCu);
        record = table + 76u * (uint32)r_s16(current + 2u);
        candidate = r_u32(record + 48u);
        if ((sint32)candidate < 0)
            break;
        current = r_u32(table + 76u * candidate + 52u);
        state = r_u32(current + 28u);
        if (!state)
            continue;
        if (r_s16(r_u32(current + 24u) + 8u) <= 0)
            continue;
        found = (sint32)candidate;
        break;
    }
    if (found >= 0 || !activate)
        return (uint32)found;
    state = r_u32(entity + 28u);
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags & 0xFFFFFFFEu);
    state = r_u32(entity + 28u);
    candidate = r_u32(0x80116AB0u);
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags & 0xFFFFFFEFu);
    state = r_u32(entity + 28u);
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags & 0xFFF7FFFFu);
    sub_80059FCC((sint32)entity, 2, 1, 1);
    sub_80059F4C(entity);
    return candidate;
}

static sint32 sf_target_slot_80056F8C(sint32 cursor)
{
    sint32 candidate = -1;
    while (cursor < 6)
    {
        candidate = r_s32(0x8012F120u + ((uint32)cursor << 2));
        if (candidate >= 0)
        {
            w_u16(0x8011690Eu, (uint16)((uint32)cursor + 1u));
            break;
        }
        ++cursor;
    }
    return candidate;
}

static void sf_target_position_80056F8C(uint32 body, uint32 *position)
{
    position[0] = r_u32(body);
    position[1] = r_u32(body + 4u);
    position[2] = r_u32(body + 8u);
    position[3] = r_u32(body + 12u);
}

uint32 sub_80056F8C(sint32 identity)
{
    uint32 table, actor, control, state, other, other_state, flags, value;
    uint32 position[4], candidate_position[4], distance, product, increment;
    sint32 target, candidate, previous, level, nearest = 0x07FFFFFF;
    sint32 friendly_min = 0x07FFFFFF, hostile_min = 0x07FFFFFF;
    FUNCTION_MARKER(0x80056F8Cu, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)identity + 52u);
    level = r_s16(0x80130C88u);
    control = r_u32(actor + 20u);
    state = r_u32(actor + 28u);
    target = r_s16(control);
    if (level == 14)
    {
        if (r_s16(r_u32(actor + 24u) + 8u) <= 0)
            return (uint32)target;
        other = target >= 0 ? r_u32(table + 76u * (uint32)target + 52u) : 0u;
        if (r_u32(state + 32u) & 0x100000u)
        {
            if (!other || r_s16(r_u32(other + 24u) + 8u) <= 0 || ((other_state = r_u32(other + 28u)) && !(r_u32(other_state + 32u) & 0x200u)))
            {
                target = -1;
                w_u32(state + 32u, r_u32(state + 32u) & ~0x100000u);
            }
        }
        else
        {
            sf_target_position_80056F8C(r_u32(actor + 12u), position);
            w_u16(0x8011690Eu, 0u);
            candidate = sf_target_slot_80056F8C(0);
            w_u8(0x801167B8u, 0u);
            w_u8(0x801167BCu, 0u);
            sf_spatial_distance_native_guest(position, 0x8011E650u, &distance);
            target = -1;
            if ((sint32)distance < 481)
            {
                target = r_s32(0x80116AB0u);
                nearest = (sint32)distance;
            }
            while (candidate >= 0)
            {
                other = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)candidate + 52u);
                if (r_s16(r_u32(other + 24u) + 8u) > 0)
                {
                    other_state = r_u32(other + 28u);
                    if (r_u32(other_state + 32u) & 1u)
                    {
                        if (r_u8(other_state + 71u) & 1u)
                            w_u8(0x801167BCu, r_u8(0x801167BCu) + 1u);
                        else
                            w_u8(0x801167B8u, r_u8(0x801167B8u) + 1u);
                        value = (r_u8(r_u32(actor + 28u) + 71u) ^ 1u) & 1u;
                        if (value != ((r_u8(r_u32(other + 28u) + 71u) ^ 1u) & 1u))
                        {
                            sf_spatial_distance_native_guest(position, r_u32(other + 12u), &distance);
                            if ((sint32)distance < nearest)
                            {
                                target = candidate;
                                nearest = (sint32)distance;
                            }
                        }
                    }
                }
                candidate = sf_target_slot_80056F8C(r_s16(0x8011690Eu));
            }
            if (target < 0 && !(r_u32(r_u32(r_u32(0x80116B9Cu) + 16u)) & 0x200000u))
                target = r_s32(0x80116AB0u);
        }
        w_u8(state + 75u, 0u);
        return (uint32)target;
    }
    if (level == 13)
    {
        if (r_u8(state + 82u) < 3u)
        {
            previous = r_s16(0x8011679Cu);
            flags = r_u32(state + 32u);
            if (!(flags & 0x100000u))
                return (uint32)previous;
            other = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)target + 52u);
            w_u32(state + 32u, flags | 1u);
            if (other && r_s16(r_u32(other + 24u) + 8u) > 0)
            {
                other_state = r_u32(other + 28u);
                if (!other_state || (r_u32(other_state + 32u) & 0x200u))
                {
                    control = r_u32(actor + 20u);
                    if (target != r_s16(control + 90u) || r_s16(control + 88u) > 0)
                        return (uint32)target;
                }
            }
            target = -1;
            flags = r_u32(state + 32u);
            value = r_u8(state + 71u);
            w_u32(state + 32u, flags & 0xFFEFFFFEu);
            w_u8(state + 71u, value | 1u);
            return (uint32)target;
        }
        target = -1;
        if (r_s16(r_u32(actor + 24u) + 8u) <= 0)
            return (uint32)target;
        value = r_u16(actor + 2u);
        other = r_u32(actor + 12u);
        w_u16(0x8011679Cu, (uint16)value);
        sf_target_position_80056F8C(other, position);
        w_u16(0x8011690Eu, 0u);
        candidate = sf_target_slot_80056F8C(0);
        while (candidate >= 0)
        {
            if (candidate != r_s16(actor + 2u))
            {
                other = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)candidate + 52u);
                sf_target_position_80056F8C(r_u32(other + 12u), candidate_position);
                sf_spatial_distance_native(position, candidate_position, &distance);
                if (r_s16(r_u32(other + 24u) + 8u) != -1)
                {
                    w_u32(0x8011CEB8u, position[0] - candidate_position[0]);
                    w_u32(0x8011CEBCu, position[1] - candidate_position[1]);
                    w_u32(0x8011CEC0u, position[2] - candidate_position[2]);
                    w_u32(0x8011CEBCu, 0u);
                    sub_800C720C(0x8011CEB8u, 0x8011CEB8u);
                    value = r_u32(0x8011CEB8u);
                    increment = r_u32(state);
                    product = value * increment;
                    value = r_u32(0x8011CEC0u);
                    increment = r_u32(state + 8u);
                    product += value * increment;
                    if (((sint32)product < 0 || (sint32)distance < 480) && (sint32)distance < nearest)
                    {
                        target = candidate;
                        nearest = (sint32)distance;
                    }
                }
            }
            candidate = sf_target_slot_80056F8C(r_s16(0x8011690Eu));
        }
        w_u8(state + 75u, 0u);
        if (target < 0 && r_u8(state + 65u))
            w_u8(state + 65u, 0u);
        return (uint32)target;
    }
    if (r_u32(state + 32u) & 0x10u)
        return sub_80056D40(identity, 1);
    if (r_s16(r_u32(actor + 24u) + 8u) <= 0)
        return (uint32)target;
    if ((r_u8(state + 71u) & 1u) && (r_u32(control + 4u) & 2u) && target >= 0 && r_s16(r_u32(r_u32(table + 76u * (uint32)target + 52u) + 24u) + 8u) > 0)
        return (uint32)target;
    previous = r_s16(r_u32(actor + 20u) + 92u);
    other = previous >= 0 ? r_u32(r_u32(0x80115CCCu) + 76u * (uint32)previous + 52u) : 0u;
    w_u16(state + 52u, 100u);
    value = r_u8(r_u32(actor + 28u) + 71u) & 1u;
    if (!value)
    {
        if (r_s16(0x801167B4u) == identity && r_u8(0x80116976u))
            return r_u32(0x80116AB0u);
        value = r_u8(r_u32(actor + 28u) + 71u) & 1u;
    }
    if (value && other)
    {
        previous = r_s16(other + 2u);
        if (previous == r_s32(0x80116AB0u))
            return (uint32)previous;
        other_state = r_u32(other + 28u);
        if (!(r_u8(other_state + 71u) & 1u) && (r_u32(other_state + 32u) & 1u))
            return (uint32)previous;
    }
    sf_target_position_80056F8C(r_u32(actor + 12u), position);
    w_u16(0x8011690Eu, 0u);
    candidate = sf_target_slot_80056F8C(0);
    value = r_u32(actor + 28u);
    w_u8(0x801167B8u, 0u);
    if (r_u8(value + 71u) & 1u)
    {
        if (r_s16(0x80130C88u) != 3 || (r_u16(actor + 2u) & 1u))
        {
            other = r_u32(r_u32(0x80116B9Cu) + 12u);
            target = r_s32(0x80116AB0u);
            sf_spatial_distance_native_guest(position, other, &distance);
            nearest = (sint32)distance;
        }
        else
            target = -1;
    }
    else
        target = -1;
    while (candidate >= 0)
    {
        other = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)candidate + 52u);
        if (r_s16(r_u32(other + 24u) + 8u) > 0)
        {
            other_state = r_u32(other + 28u);
            if (r_u32(other_state + 32u) & 1u)
            {
                if (r_u8(other_state + 71u) & 1u)
                {
                    if (r_s16(other_state + 44u) < hostile_min)
                    {
                        hostile_min = r_s16(r_u32(other + 28u) + 44u);
                        w_u16(0x801167B0u, r_u16(other + 2u));
                    }
                    if (!(r_u8(r_u32(actor + 28u) + 71u) & 1u))
                    {
                        sf_spatial_distance_native_guest(position, r_u32(other + 12u), &distance);
                        if ((sint32)distance < nearest)
                        {
                            target = candidate;
                            nearest = (sint32)distance;
                        }
                    }
                }
                else
                {
                    value = r_u32(other + 28u);
                    increment = r_u8(0x801167B8u);
                    previous = r_s16(value + 44u);
                    w_u8(0x801167B8u, increment + 1u);
                    if (previous < friendly_min)
                    {
                        friendly_min = r_s16(r_u32(other + 28u) + 44u);
                        w_u16(0x801167B4u, r_u16(other + 2u));
                    }
                    if (r_u8(r_u32(actor + 28u) + 71u) & 1u)
                    {
                        sf_spatial_distance_native_guest(position, r_u32(other + 12u), &distance);
                        if ((sint32)distance < nearest)
                        {
                            target = candidate;
                            nearest = (sint32)distance;
                        }
                    }
                }
            }
        }
        candidate = sf_target_slot_80056F8C(r_s16(0x8011690Eu));
    }
    if (target >= 0)
        return (uint32)target;
    if ((r_u8(r_u32(actor + 28u) + 71u) & 1u) || r_u8(0x80116976u))
        return r_u32(0x80116AB0u);
    sub_80059108((sint32)actor);
    w_u8(state + 65u, 0u);
    w_u8(state + 69u, 0u);
    if (r_s16(actor + 2u) == r_s16(0x80116ACCu))
    {
        sf_spatial_distance_native_guest(position, 0x8011E650u, &distance);
        if ((sint32)distance < 640)
        {
            sub_8006C620(68, 0, 1);
            w_u16(0x80116ACCu, 0xFFFFu);
        }
    }
    return (uint32)target;
}

void sub_80057B14(sint32 first, sint32 second)
{
    uint32 table, actor, other, kind, control, state, flags;
    FUNCTION_MARKER(0x80057B14u, "SCUS_942.40");
    if (first < 0 || second < 0)
        return;
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)first + 52u);
    kind = r_u8(actor + 34u);
    other = r_u32(table + 76u * (uint32)second + 52u);
    if (kind != 2u)
        return;
    kind = r_u8(other + 34u);
    if (kind - 1u >= 2u)
        return;
    control = r_u32(actor + 20u);
    w_u16(control, (uint16)second);
    state = r_u32(actor + 28u);
    flags = r_u32(state + 32u);
    w_u32(state + 32u, flags | 0x100000u);
}

sint32 sub_800588A8(sint32 a1)
{
    uint32 actor = (uint32)a1, state, table, record, flags, result;
    sint32 health, identity;
    FUNCTION_MARKER(0x800588A8u, "SCUS_942.40");
    health = r_s16(r_u32(actor + 24u) + 8u);
    state = r_u32(actor + 28u);
    if (health <= 0)
        return health;
    result = r_u32(state + 32u) & 0x400000u;
    if (result)
        return (sint32)result;
    sub_80028F3C(r_s16(actor + 2u), 86);
    identity = r_s16(actor + 2u);
    table = r_u32(0x80115CCCu);
    record = table + 76u * (uint32)identity;
    flags = r_u8(record + 36u);
    if (!flags)
    {
        flags = r_u32(record + 36u) & 0x3000u;
        flags = flags == 0x1000u || flags == 0x2000u;
    }
    if (flags)
    {
        sub_80045F84(a1, 1);
        sub_80028F3C(r_s16(actor + 2u), 37);
        w_u8(state + 65u, 0u);
    }
    result = r_u32(state + 32u) | 0x400000u;
    w_u32(state + 32u, result);
    return (sint32)result;
}

sint32 sub_8005898C(sint32 a1)
{
    uint32 entity, state, models, slot, selection, index, position[3], result;
    sint32 health, identity;
    sint16 effect_identity;
    FUNCTION_MARKER(0x8005898Cu, "SCUS_942.40");
    entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a1 + 52u);
    health = r_s16(r_u32(entity + 24u) + 8u);
    if (health <= 0)
        return health;
    if ((uint32)a1 != r_u32(0x80116AB0u))
    {
        result = r_u32(r_u32(entity + 28u) + 32u) & 512u;
        if (!result)
            return (sint32)result;
    }
    for (index = 0u; index < 4u; ++index)
    {
        slot = 0x8010CE28u + 4u * index;
        models = r_u32(entity + 8u);
        selection = r_u8(slot);
        models = r_u32(models + 24u);
        position[0] = r_u32(r_u32(models + 4u * selection) + 20u);
        models = r_u32(entity + 8u);
        selection = r_u8(slot);
        models = r_u32(models + 24u);
        position[1] = r_u32(r_u32(models + 4u * selection) + 24u);
        position[1] = 0u - position[1];
        models = r_u32(entity + 8u);
        selection = r_u8(slot);
        models = r_u32(models + 24u);
        position[2] = r_u32(r_u32(models + 4u * selection) + 28u);
        effect_identity = (sint16)(r_u16(entity + 2u) | (index << 12));
        sf_effect_marker_native(effect_identity, position, (index & 1u) ? 1024 : 512);
    }
    state = r_u32(entity + 28u);
    result = 0u;
    if (state)
    {
        w_u32(state + 32u, r_u32(state + 32u) | 4u);
        identity = r_s16(entity + 2u);
        result = (uint32)r_s16(0x801169A0u);
        if ((uint32)identity != result)
            return sub_80028F3C(identity, 80);
    }
    return (sint32)result;
}

uint32 sub_80058BC0(sint32 a1)
{
    uint32 table, actor, state, index, last, model, choice, vertices, point, axis, random;
    uint32 position[4], last_result = 0u, result;
    sint16 effect_identity;
    FUNCTION_MARKER(0x80058BC0u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)a1 + 52u);
    state = r_u32(actor + 28u);
    if (state)
    {
        if (!(r_u32(state + 32u) & 4u))
            sub_8005898C(a1);
        if (!r_u8(0x801169C0u) && sub_800501F8((sint16)a1))
        {
            state = r_u32(actor + 28u);
            if (r_s16(state + 44u) < 128)
                sub_80015364(13u, 4u, 666, (sint32)r_u32(0x80116AB0u), 0, 0, 0, 0);
        }
        state = r_u32(actor + 24u);
        if (r_s16(state + 8u) != -1)
        {
            state = r_u32(actor + 28u);
            w_u16(state + 52u, 100);
        }
        last = (r_u32(0x80116A88u) + (uint32)a1) & 3u;
        index = last;
    }
    else
    {
        index = 0u;
        last = 3u;
    }
    while ((sint32)index <= (sint32)last)
    {
        for (axis = 0u; axis < 3u; ++axis)
        {
            random = randPSX() & 3u;
            model = r_u32(actor + 8u);
            choice = r_u8(0x8010CE28u + 4u * index + random);
            vertices = r_u32(model + 24u);
            point = r_u32(vertices + 4u * choice);
            position[axis] = r_u32(point + 20u + 4u * axis);
        }
        effect_identity = (sint16)((uint32)a1 | (index << 12));
        position[1] = 0u - position[1];
        position[3] = 0u;
        last_result = sf_actor_effect_position_native(effect_identity, position);
        state = r_u32(actor + 24u);
        if (r_s16(state + 8u) == -1 || ((uint32)a1 == r_u32(0x80116AB0u) && r_u8(0x801169C0u) == 2u))
            sub_800504CC(effect_identity);
        index += 1u;
    }
    result = 1u;
    if (last_result)
    {
        state = r_u32(actor + 28u);
        if (state)
        {
            result = r_u32(state + 32u) & 0xFFFFFFFDu;
            w_u32(state + 32u, result);
        }
    }
    return result;
}

uint32 sub_80059488(uint32 graph, sint32 node, sint32 excluded)
{
    uint32 start, row, attempt;
    FUNCTION_MARKER(0x80059488u, "SCUS_942.40");
    start = (uint32)randPSX() & 3u;
    row = graph + 12u * (uint32)node;
    for (attempt = 0; attempt < 3u; ++attempt)
    {
        uint32 slot = start + attempt;
        sint32 candidate;
        uint32 mode;
        if (slot >= 3u)
            slot -= 3u;
        candidate = r_s8(row + 8u + slot);
        mode = (r_u16(graph + 12u * (uint32)candidate + 6u) & 0xF00u) >> 8;
        if (candidate >= 0 && candidate != node && candidate != excluded && mode != 1u && mode != 7u)
            return (uint32)candidate;
    }
    return (uint32)node;
}

sint32 sub_8005BA6C(sint32 a1)
{
    uint32 state, table, row, index, distance;
    sint32 candidate;
    FUNCTION_MARKER(0x8005BA6Cu, "SCUS_942.40");
    state = r_u32((uint32)a1 + 28u);
    for (index = 0; index < 3u; ++index)
    {
        uint32 current = r_u8(state + 67u);
        table = r_u32(0x80116798u);
        candidate = r_s8(table + 12u * current + index + 8u);
        if (candidate < 0)
            continue;
        row = table + 12u * (uint32)candidate;
        if (((r_u16(row + 6u) & 0xF00u) >> 8) != 1u)
            continue;
        w_u32(0x80127DA8u, (uint32)r_s16(row));
        w_u32(0x80127DACu, (uint32)r_s16(row + 2u));
        w_u32(0x80127DB0u, (uint32)r_s16(row + 4u));
        sf_spatial_distance_guest_native(0x8011E650u, 0x80127DA8u, &distance);
        if ((sint32)distance < 768)
            return candidate;
    }
    return -1;
}

uint32 sub_8005DC08(uint32 entity, uint32 direction)
{
    uint32 model, geometry, state, angle, difference, magnitude;
    uint32 body, flags, first, second, result, copy[4];
    sint32 initial_x, initial_z;
    FUNCTION_MARKER(0x8005DC08u, "SCUS_942.40");
    model = r_u32(entity + 8u);
    geometry = r_u32(model + 12u);
    state = r_u32(entity + 28u);
    initial_x = r_s16(geometry + 4u);
    model = r_u32(entity + 8u);
    geometry = r_u32(model + 12u);
    r_s16(geometry + 10u);
    model = r_u32(entity + 8u);
    geometry = r_u32(model + 12u);
    initial_z = r_s16(geometry + 16u);
    angle = (uint32)ratan2(initial_z, initial_x);
    first = r_u32(direction + 8u);
    second = r_u32(direction);
    difference = (uint32)ratan2((sint32)first, (sint32)second) - angle;
    if ((sint32)difference >= 2049)
        difference -= 4096u;
    if ((sint32)difference < -2048)
        difference += 4096u;
    magnitude = (sint32)difference < 0 ? 0u - difference : difference;
    if ((sint32)magnitude < 819)
    {
        flags = r_u32(state + 32u);
        w_u32(state + 32u, flags & ~0x1000u);
        body = r_u32(entity + 12u);
        sub_800E0C00(direction, body + 192u);
        first = r_u32(direction);
        second = r_u32(direction + 8u);
        result = (uint32)ratan2((sint32)first, (sint32)second);
        body = r_u32(entity + 12u);
        w_u32(body + 196u, result);
        body = r_u32(entity + 12u);
        w_u32(body + 200u, 0);
        sub_8004A18C((sint32)entity, 0u, 5);
        return 1u;
    }
    angle += (sint32)difference > 0 ? 819u : 0u - 819u;
    result = (uint32)rcos((sint32)angle);
    w_u32(0x8011CEE8u, result);
    w_u32(0x8011CEECu, 0);
    result = (uint32)rsin((sint32)angle);
    w_u32(0x8011CEF0u, result);
    body = r_u32(entity + 12u);
    sub_800E0C00(0x8011CEE8u, body + 192u);
    first = r_u32(0x8011CEE8u);
    second = r_u32(0x8011CEF0u);
    result = (uint32)ratan2((sint32)first, (sint32)second);
    body = r_u32(entity + 12u);
    w_u32(body + 196u, result);
    body = r_u32(entity + 12u);
    w_u32(body + 200u, 0);
    sub_8004A18C((sint32)entity, 0u, 5);
    flags = r_u32(state + 32u);
    if (!(flags & 0x1000u))
    {
        copy[0] = r_u32(direction);
        copy[1] = r_u32(direction + 4u);
        copy[2] = r_u32(direction + 8u);
        copy[3] = r_u32(direction + 12u);
        w_u32(state, copy[0]);
        w_u32(state + 4u, copy[1]);
        w_u32(state + 8u, copy[2]);
        w_u32(state + 12u, copy[3]);
        flags = r_u32(state + 32u);
        w_u32(state + 32u, flags | 0x1000u);
    }
    return 0u;
}

sint32 sub_8005EE00(void)
{
    sint16 base_index, cursor;
    uint32 table, actor, index, attempt;
    FUNCTION_MARKER(0x8005EE00u, "SCUS_942.40");
    base_index = r_s16(0x801168C4u);
    table = r_u32(0x80115CCCu);
    for (attempt = 0u; attempt < 5u; ++attempt)
    {
        cursor = (sint16)(r_u16(0x80116A92u) + 1u);
        w_u16(0x80116A92u, (uint16)cursor);
        if (cursor >= 5)
            w_u16(0x80116A92u, 0u);
        cursor = r_s16(0x80116A92u);
        index = (uint32)base_index + (uint32)cursor;
        actor = r_u32(table + 76u * index + 52u);
        if ((r_u32(r_u32(actor + 28u) + 32u) & 0x200u) == 0u)
            return r_s16(actor + 2u);
    }
    return -1;
}

sint32 sub_8005EEA4(sint32 a1)
{
    uint32 record, point, index, actor_record, actor, table;
    sint32 count, excluded = -1, candidate, random_value, remainder;
    uint32 vector[3], distance;
    sint32 base_index;
    sint32 attempt, occupied;
    FUNCTION_MARKER(0x8005EEA4u, "SCUS_942.40");
    record = r_u32(0x80116ADCu) + 16u * (uint32)a1;
    count = r_u8(record + 4u);
    for (attempt = 0; attempt < count; ++attempt)
    {
        point = r_u32(r_u32(record + 8u) + 4u * (uint32)attempt);
        if (r_s8(point + 8u) <= 0 && r_s8(point + 9u) <= 0 && r_s8(point + 10u) <= 0)
        {
            vector[0] = (uint32)r_s16(point);
            vector[1] = (uint32)r_s16(point + 2u);
            vector[2] = (uint32)r_s16(point + 4u);
            sf_spatial_distance_native_guest(vector, 0x8011E650u, &distance);
            if ((sint32)distance >= 2241)
                return -1;
            excluded = attempt;
        }
    }
    random_value = randPSX();
    if (count == 0)
        sf_native_arithmetic_exception(0x8005EEA4u, 0x8005EF8Cu);
    remainder = random_value % count;
    base_index = r_s16(0x801168C4u);
    table = r_u32(0x80115CCCu);
    for (attempt = 0; attempt < count; ++attempt)
    {
        candidate = attempt + remainder;
        if (candidate >= count)
            candidate -= count;
        if (candidate == excluded)
            continue;
        point = r_u32(r_u32(record + 8u) + 4u * (uint32)candidate);
        for (occupied = 0; occupied < 5; ++occupied)
        {
            index = (uint32)base_index + (uint32)occupied;
            actor_record = table + 76u * index;
            actor = r_u32(actor_record + 52u);
            if (r_s16(r_u32(actor + 24u) + 8u) > 0 && r_u32(actor_record + 44u) == point)
                candidate = -1;
        }
        if (candidate >= 0)
            return candidate;
    }
    return -1;
}

sint32 sub_800D9284(uint32 owner, uint32 records)
{
    FUNCTION_MARKER(0x800D9284, "SCUS_942.40");
    sint32 count = r_s16(0x801165C8);
    if (count <= 0)
        return 15;
    uint32 objects = r_u32(0x801168AC);
    uint32 identities = r_u32(0x801168A8);
    for (sint32 index = 0; index < count; ++index)
    {
        uint32 identity = r_u32(identities);
        if (!identity)
            return 15;
        if (identity == records)
        {
            uint32 object = r_u32(objects);
            w_u32(owner + 16, object);
            return 0;
        }
        objects += 4;
        identities += 4;
    }
    return 15;
}

sint32 sub_8008187C(uint32 actor)
{
    FUNCTION_MARKER(0x8008187Cu, "SCUS_942.40");
    return sub_80081790(r_s16(actor + 2u), 1);
}

sint32 sub_8005F204(uint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    uint32 actor_record, actor, point, variants, type, kind, flags;
    uint32 state, context = 0u, model, variant_model, scene, mode;
    uint16 selected_kind, health;
    sint32 special = 0;
    FUNCTION_MARKER(0x8005F204u, "SCUS_942.40");
    actor_record = r_u32(0x80115CCCu) + 76u * (uint32)a2;
    point = r_u32(a1 + 8u) + 4u * (uint32)a3;
    variants = r_u32(a1 + 12u);
    point = r_u32(point);
    actor = r_u32(actor_record + 52u);
    type = r_u8(variants + (uint32)a4);
    w_u32(actor_record + 40u, 99u);
    w_u32(actor_record + 44u, point);
    w_u32(actor_record, type);
    selected_kind = 9u;
    if (r_s16(0x80130C88u) == 14)
        selected_kind = (randPSX() & 1u) ? 8u : 6u;
    flags = r_u16(a1 + 2u);
    kind = flags & 0x1Fu;
    if (kind == 1u)
    {
        if ((uint32)r_u16(0x80130C88u) - 14u < 2u && r_u8(0x801167B8u) >= 3u)
            return 0;
        if (r_s16(0x80130C88u) == 0 && r_u8(0x801167B8u) >= 2u)
            return 0;
        if (r_s16(0x80130C88u) == 15)
            selected_kind = 16u;
        w_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2 + 40u, 0u);
        flags = (r_u16(a1 + 2u) & 0xFFE0u) | selected_kind;
    }
    else if (kind == 15u)
    {
        if ((uint32)r_u16(0x80130C88u) - 14u < 2u && r_u8(0x801167BCu) >= 3u)
            return 0;
        if (r_s16(0x80130C88u) == 0 && r_u8(0x801167BCu) >= 3u)
            return 0;
        w_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2 + 40u, 1u);
        mode = (uint32)r_s16(0x80130C88u);
        if (mode == 3u)
            selected_kind = 4u;
        else
        {
            if (mode == 0u)
                selected_kind = 2u;
            mode = (uint32)r_s16(0x80130C88u);
        }
        if (mode == 15u)
            selected_kind = 10u;
        flags = (r_u16(a1 + 2u) & 0xFFE0u) | selected_kind;
    }
    else if (kind == 3u)
    {
        special = 1;
        flags &= 0xFFE0u;
    }
    w_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2 + 36u, flags & 0x7FFFu);
    variants = r_u32(0x80116B98u);
    model = r_u32(actor + 8u);
    variant_model = r_u32(variants + 20u * type + 8u);
    sub_800D9284(model, variant_model);
    mode = (uint32)r_s16(0x80130C88u);
    state = r_u32(actor + 24u);
    health = r_u16(0x8010C898u + 2u * mode);
    w_u16(state + 6u, health);
    w_u16(state + 8u, health);
    sub_8005805C((sint32)actor);
    if (special)
    {
        state = r_u32(actor + 24u);
        w_u16(state + 6u, 500u);
        w_u16(state + 8u, 500u);
        state = r_u32(actor + 28u);
        w_u32(state + 32u, r_u32(state + 32u) | 2u);
    }
    state = r_u32(actor + 28u);
    flags = r_u32(state + 32u);
    mode = r_u32(0x80115E80u);
    w_u32(state + 32u, flags | 0x20u);
    if (mode != 0u)
    {
        mode = r_u32(0x80115FB8u);
        if (mode - 12u < 2u || mode == 18u)
            context = r_u32(0x8013C730u);
    }
    w_u8(actor + 35u, r_u8(actor + 35u) & 0xFDu);
    scene = r_u32(r_u32(0x80115D84u));
    /* the original loads extra carriers that the one-argument callee ignores */
    (void)scene;
    (void)context;
    sub_8008187C(actor);
    return 1;
}

sint32 sub_8005F58C(sint32 a1)
{
    uint32 record, actor, point, now, history, limits, points;
    sint32 actor_index, point_index, random_value, variant;
    sint32 bypass;
    uint32 divisor, distance;
    sint16 previous_index;
    uint8 count;
    uint16 actor_id;
    sint16 level;
    FUNCTION_MARKER(0x8005F58Cu, "SCUS_942.40");
    bypass = r_u32(0x80116A88u) < 100u;
    record = r_u32(0x80116ADCu) + 16u * (uint32)a1;
    limits = r_u32(0x80116A60u);
    count = r_u8(0x80116988u);
    if ((sint32)count >= r_s16(limits + 82u))
    {
        sub_80060334();
        return 0;
    }
    actor_index = sub_8005EE00();
    if (actor_index < 0)
        return 0;
    actor = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)actor_index + 52u);
    point_index = sub_8005EEA4(a1);
    if (point_index < 0)
        return 0;
    points = r_u32(record + 8u);
    level = r_s16(0x80130C88u);
    point = r_u32(points + 4u * (uint32)point_index);
    if (level == 9)
    {
        bypass = 1;
        w_u16(point + 2u, (uint16)r_u32(0x8014BC04u));
    }
    w_u32(0x8011CF08u, (uint32)r_s16(point));
    w_u32(0x8011CF0Cu, (uint32)r_s16(point + 2u));
    w_u32(0x8011CF10u, (uint32)r_s16(point + 4u));
    sf_spatial_distance_guest_native(0x8011CF08u, 0x8011E650u, &distance);
    if (!bypass && distance - 961u >= 0x1B7Fu)
        return 0;
    sub_800CB424((sint32)0x8011CF08u, (sint32)r_u32(r_u32(0x80115D84u)), 0x8011CF18u);
    if (!bypass && (sint32)distance < 1601 && r_s32(0x8011CF20u) > 0 && r_u32(0x8011CF18u) + 200u < 0x311u)
        return 0;
    random_value = (sint32)randPSX();
    divisor = r_u8(record + 5u);
    if (divisor == 0u)
        sf_native_arithmetic_exception(0x8005F58Cu, 0x8005F748u);
    variant = random_value % (sint32)divisor;
    if (!sub_8005F204(record, actor_index, point_index, variant))
        return 0;
    point = r_u32(actor + 28u);
    now = r_u32(0x80116A88u);
    w_u16(point + 44u, (uint16)distance);
    previous_index = r_s16(0x801168C4u);
    count = r_u8(0x80116988u);
    actor_id = r_u16(actor + 2u);
    w_u32(0x801168CCu, now);
    w_u32(0x801167A8u, now);
    w_u8(0x80116988u, (uint8)(count + 1u));
    history = 3u * ((uint32)actor_index - (uint32)previous_index);
    w_u16(0x801167A4u, actor_id);
    w_u8(0x8012D688u + history, (uint8)a1);
    w_u8(0x8012D689u + history, (uint8)point_index);
    w_u8(0x8012D68Au + history, (uint8)variant);
    return 1;
}

uint32 sub_8005FBCC(uint32 actor)
{
    uint32 camera, mode;
    FUNCTION_MARKER(0x8005FBCCu, "SCUS_942.40");
    camera = r_u32(0x80115D84u);
    /* 18430 only copies a word into an output ignored by 818a0 */
    if (camera != 0u)
        (void)r_u32(camera);
    if (!r_u32(r_u32(actor + 8u)))
        return 0u;
    if (r_u32(0x80115E80u))
    {
        mode = r_u32(0x80115FB8u);
        if (mode - 12u < 2u || mode == 18u)
            (void)r_u32(0x8013C730u);
    }
    sub_800818A0(actor);
    return 1u;
}

sint32 sub_8005FCD0(sint32 a1)
{
    uint32 record, flags, result;
    sint32 count;
    FUNCTION_MARKER(0x8005FCD0u, "SCUS_942.40");
    record = r_u32(0x80116ADCu) + ((uint32)a1 << 4);
    flags = r_u16(record);
    count = r_s32(0x801167CCu);
    result = flags & 0xBFFFu;
    w_u16(record, result);
    if (count > 0)
    {
        result = (uint32)count - 1u;
        w_u32(0x801167CCu, result);
    }
    return (sint32)result;
}

sint32 sub_8005FD04(sint32 a1)
{
    uint32 record, flags, result, uses;
    FUNCTION_MARKER(0x8005FD04u, "SCUS_942.40");
    record = r_u32(0x80116ADCu) + ((uint32)a1 << 4);
    flags = r_u16(record);
    result = flags & 0x7ffu;
    if (flags & 0x4000u)
        return (sint32)result;
    result = flags & 0xc7ffu;
    if (flags & 0x7ffu)
    {
        uses = r_u32(0x801167CCu);
        result |= 0x4000u;
        w_u16(record, result);
        w_u32(0x801167CCu, uses + 1u);
    }
    return (sint32)result;
}

sint32 sub_8005FD4C(sint32 force, sint32 fallback)
{
    uint32 frame, last, selection, table, row, type_index, actor, state;
    uint32 chosen = 0u, best = 0u, slot, cursor, flags, score, value, health;
    sint32 protected_actor, identity = -1, type, parent, actor_id;
    FUNCTION_MARKER(0x8005FD4Cu, "SCUS_942.40");
    frame = r_u32(0x80116A88u);
    last = r_u32(0x801167ACu);
    selection = r_u32(0x80116B9Cu);
    selection = r_u32(selection + 20u);
    protected_actor = r_s16(selection);
    if (frame - last < 6u)
        return 1;
    if (r_s16(0x801167A4u) >= 0)
    {
        last = r_u32(0x801167A8u);
        if (frame - last < 21u)
            return 1;
    }
    w_u16(0x8011690Eu, 0u);
    for (slot = 0u; slot < 6u; ++slot)
    {
        identity = r_s32(0x8012F120u + 4u * slot);
        if (identity >= 0)
        {
            w_u16(0x8011690Eu, slot + 1u);
            break;
        }
    }
    while (identity >= 0)
    {
        type = 666;
        if (identity != 666)
        {
            table = r_u32(0x80115CCCu);
            type_index = r_u32(table + 76u * (uint32)identity);
            row = r_u32(0x80116B98u) + 20u * type_index;
            type = r_s16(row);
        }
        table = r_u32(0x80115CCCu);
        actor = r_u32(table + 76u * (uint32)identity + 52u);
        state = r_u32(actor + 28u);
        if (type == 101 || type == 92 || type == 3)
            goto next_candidate;
        actor_id = r_s16(actor + 2u);
        parent = r_s32(table + 76u * (uint32)actor_id + 48u);
        if (parent != -1 && parent != 666)
        {
            type_index = r_u32(table + 76u * (uint32)parent);
            row = r_u32(0x80116B98u) + 20u * type_index;
            if (r_s16(row) == 28)
                goto next_candidate;
        }
        if (r_u8(actor + 35u) & 1u)
            goto next_candidate;
        if (identity == r_s16(0x80116AAEu))
            goto next_candidate;
        if (identity == r_s16(0x80116B00u))
            goto next_candidate;
        if (force == 0 && !(r_u32(state + 32u) & 0x20u))
        {
            health = r_u32(actor + 24u);
            if (r_s16(health + 8u) != -1 || r_u8(actor + 34u) == 8u || (r_u8(r_u32(actor + 8u) + 8u) & 0x40u))
            {
                if ((uint32)sub_800CF9E8(r_u32(actor + 8u)) & 0xFFu)
                    goto next_candidate;
            }
        }
        if (identity == protected_actor)
            goto next_candidate;
        flags = r_u32(state + 32u);
        score = (uint32)r_s16(state + 44u);
        if (flags & 0x20u)
            score += 100u;
        if (!((uint32)sub_800CF9E8(r_u32(actor + 8u)) & 0xFFu))
            score += 1000000u;
        else
        {
            if (r_u8(actor + 34u) != 8u && !(r_u8(r_u32(actor + 8u) + 8u) & 0x40u))
                score += 100000u;
            health = r_u32(actor + 24u);
            if (r_s16(health + 8u) == -1)
                score += 10000u;
            if (!(r_u32(state + 32u) & 0x100u))
                score += 1000u;
        }
        if ((sint32)best < (sint32)score)
        {
            best = score;
            chosen = actor;
        }
    next_candidate:
        cursor = (uint32)r_s16(0x8011690Eu);
        identity = -1;
        if ((sint32)cursor < 6)
        {
            do
            {
                identity = r_s32(0x8012F120u + 4u * cursor);
                if (identity >= 0)
                {
                    w_u16(0x8011690Eu, cursor + 1u);
                    break;
                }
                ++cursor;
            } while ((sint32)cursor < 6);
        }
    }
    if (chosen != 0u)
    {
        state = r_u32(chosen + 28u);
        w_u8(state + 65u, 0u);
        state = r_u32(chosen + 28u);
        if (r_u32(state + 32u) & 0x20u)
        {
            value = sub_8005FBCC(chosen);
            if (value == 0u)
                return 0;
        }
        else
            w_u8(chosen + 35u, r_u8(chosen + 35u) | 2u);
        value = r_u16(chosen + 2u);
        frame = r_u32(0x80116A88u);
        w_u16(0x80116B44u, fallback);
        w_u16(0x80116A7Cu, value);
        w_u32(0x801167ACu, frame);
        return (sint32)value;
    }
    type = 666;
    if (fallback != 666)
    {
        table = r_u32(0x80115CCCu);
        type_index = r_u32(table + 76u * (uint32)fallback);
        row = r_u32(0x80116B98u) + 20u * type_index;
        type = r_s16(row);
    }
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)fallback + 52u);
    if (type == 101)
        return 92;
    if (type == 92 || type == 3)
        return 3;
    actor_id = r_s16(actor + 2u);
    parent = r_s32(table + 76u * (uint32)actor_id + 48u);
    if (parent != -1 && parent != 666)
    {
        type_index = r_u32(table + 76u * (uint32)parent);
        row = r_u32(0x80116B98u) + 20u * type_index;
        if (r_s16(row) == 28)
            return 1;
    }
    state = r_u32(actor + 28u);
    value = r_u32(state + 32u) & 8u;
    if (value != 0u)
        return (sint32)value;
    flags = r_u8(actor + 35u);
    value = flags & 1u;
    if (value != 0u)
        return (sint32)value;
    actor_id = r_s16(0x80116AAEu);
    if (fallback == actor_id)
        return actor_id;
    actor_id = r_s16(0x80116B00u);
    value = flags | 2u;
    if (fallback != actor_id)
        w_u8(actor + 35u, value);
    return (sint32)value;
}

uint32 sub_80065FA0(sint32 identity)
{
    uint32 table, entity, state, value, tick, resource, resource_index, callback;
    uint32 control, player, other, definition;
    sint32 first_index, linked, entity_identity;
    FUNCTION_MARKER(0x80065FA0u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    entity = r_u32(table + 76u * (uint32)identity + 52u);
    state = r_u32(entity + 28u);
    if (r_u32(state + 32u) & 0x200u)
    {
        if (state)
        {
            if (r_s16(0x80116A7Cu) == identity)
            {
                value = r_u16(0x80116B44u);
                tick = r_u32(0x80116A88u);
                w_u16(0x80116A7Cu, 0xFFFFu);
                w_u16(0x801167A4u, value);
                w_u32(0x801167A8u, tick);
            }
            if (r_u32(0x80115FE8u))
                sub_8003CCD8(r_s16(entity + 2u));
            first_index = r_s16(0x801168C4u);
            if (identity >= first_index)
            {
                table = r_u32(0x80115CCCu);
                w_u32(table + 76u * (uint32)identity + 44u, 0u);
                if (r_s16(r_u32(entity + 24u) + 8u) > 0)
                {
                    resource_index = r_u8(0x8012D688u + 3u * ((uint32)identity - (uint32)first_index));
                    resource = r_u32(0x80116ADCu) + 16u * resource_index;
                    value = r_u16(resource);
                    if (!(value & 0x7FFu))
                    {
                        if (value & 0x8000u)
                            sub_8005FD04(resource_index);
                        else
                            w_u16(resource, value | 0x4000u);
                    }
                    value = r_u16(resource);
                    w_u16(resource, (value & 0xF800u) | (((value & 0x7FFu) + 1u) & 0x7FFu));
                }
            }
            entity_identity = r_s16(entity + 2u);
            table = r_u32(0x80115CCCu);
            linked = r_s32(table + 76u * (uint32)entity_identity + 48u);
            if (linked != -1 && linked != 666)
            {
                definition = r_u32(table + 76u * (uint32)linked);
                value = r_u32(0x80116B98u);
                if (r_s16(value + 20u * definition) == 28 && r_s16(r_u32(entity + 24u) + 8u) <= 0)
                    sub_8008D6E8(entity);
            }
            sub_800CBA34(r_u32(entity + 8u), 0);
            sub_80048A70(entity);
            sub_80045F84(entity, 0u);
            sub_80073DF8(entity);
            if (r_u32(state + 32u) & 0x20000u)
            {
                sub_80073DD8(entity);
                w_u32(state + 32u, r_u32(state + 32u) & 0xFFFDFFFFu);
            }
            sub_8005AD04(entity, 0);
            sub_80065978(entity);
            value = r_u32(state + 32u);
            w_u32(state + 32u, value & 0xFFFFFDFFu);
            if (value & 4u)
                sub_80058B28(identity);
            if (!(r_u32(state + 32u) & 0x20u) && r_s16(r_u32(entity + 24u) + 8u) == -1)
                w_u8(entity + 35u, r_u8(entity + 35u) | 2u);
            entity_identity = r_s16(entity + 2u);
            table = r_u32(0x80115CCCu);
            linked = r_s32(table + 76u * (uint32)entity_identity + 48u);
            other = r_u32(table + 76u * (uint32)linked + 52u);
            if (linked >= 0 && other && r_u32(other + 28u))
                sub_80056C3C(entity, 0);
            if (r_s16(0x80116ACCu) == identity)
                w_u16(0x80116ACCu, 0xFFFFu);
        }
        callback = r_u32(0x80115FE4u);
        if (callback)
            sf_actor_identity_callback_native(callback, (sint16)identity);
    }
    control = r_u32(entity + 20u);
    value = r_u32(control + 4u);
    player = r_u32(0x80116B9Cu);
    w_u32(control + 4u, value & 0xFFFFFFFEu);
    if (identity == r_s16(r_u32(player + 20u)))
        sub_8003320C(player, 2);
    entity_identity = r_s16(entity + 2u);
    if (entity_identity == r_s16(0x8011679Cu))
    {
        w_u16(0x8011679Cu, 0xFFFFu);
        entity_identity = r_s16(entity + 2u);
    }
    if (entity_identity == r_s16(0x801167A0u))
        w_u16(0x801167A0u, 0xFFFFu);
    return sub_8005F090();
}

uint32 sub_800663A8(sint32 identity, uint8 mode, uint32 flags, uint8 node)
{
    uint32 table, actor, state, type, result, row, model, root;
    sint32 actor_identity, parent;
    sint32 position[3];
    uint32 auxiliary;
    FUNCTION_MARKER(0x800663A8, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)identity + 52);
    state = r_u32(actor + 28);
    if (!(flags & 0x40))
    {
        result = r_u8(actor + 35);
        actor_identity = r_s16(actor + 2);
        w_u8(actor + 35, result | 2);
        result = (uint32)actor_identity << 2;
        if (actor_identity == 666)
            return result;
        table = r_u32(0x80115CCC);
        type = r_u32(table + 76 * (uint32)actor_identity);
        type = r_u32(0x80116B98) + 20 * type;
        if (r_s16(type) != 92)
            return 92;
        result = (uint32)r_u16(0x80130C88) - 11;
        if (result >= 2)
            return 0;
        result = flags & 0x80;
        if (result)
        {
            result = r_u8(actor) | 0x20;
            w_u8(actor, result);
        }
        return result;
    }
    actor_identity = r_s16(actor + 2);
    parent = r_s32(table + 76 * (uint32)actor_identity + 48);
    if (parent >= 0)
    {
        row = table + 76 * (uint32)parent;
        root = r_u32(row + 52);
        if (root)
        {
            sint32 parent_type = 666;
            if (parent != 666)
            {
                type = r_u32(row);
                parent_type = r_s16(r_u32(0x80116B98) + 20 * type);
            }
            if (parent_type == 46 && (r_u8(root + 1) & 0x80))
            {
                result = r_u8(actor + 35) | 2;
                w_u8(actor + 35, result);
                return result;
            }
        }
    }
    result = r_u8(actor + 35) & 0xFD;
    w_u8(actor + 35, result);
    result = r_u8(actor);
    if (flags & 0x80)
        result |= 0x20;
    else
        result &= 0xDF;
    w_u8(actor, result);
    if ((flags & 0x20) && identity >= 0)
    {
        uint32 group = (flags >> 8) & 0xFF;
        if (group != 255)
            sub_8005F204(r_u32(0x80116ADC) + 16 * group, identity, (flags >> 16) & 0xFF, flags >> 24);
    }
    sf_path_record_native_guest(identity, &auxiliary, 0x80116798);
    if (node)
    {
        uint32 point = r_u32(0x80116798) + 12 * node;
        position[0] = r_s16(point);
        position[1] = r_s16(point + 2);
        position[2] = r_s16(point + 4);
        table = r_u32(0x80115CCC);
        row = table + 76 * (uint32)identity;
        w_u32(row + 24, position[0]);
        w_u32(row + 28, position[1]);
        w_u32(row + 32, position[2]);
        model = r_u32(actor + 8);
        sf_model_translation_native(r_u32(model + 12), 0, position);
        model = r_u32(actor + 8);
        sub_800C777C(r_u32(model + 12));
    }
    result = r_u32(state + 32);
    w_u8(state + 72, mode);
    w_u8(state + 67, node);
    w_u8(state + 68, node);
    w_u32(state + 32, (result & 0xFFFFFFC0) | (flags & 0x3F));
    if (mode)
    {
        root = r_u32(0x80116B9C);
        model = r_u32(r_u32(root + 8) + 12);
        w_u32(state + 16, r_u32(model + 20));
        model = r_u32(r_u32(root + 8) + 12);
        w_u32(state + 20, r_u32(model + 24));
        model = r_u32(r_u32(root + 8) + 12);
        result = r_u32(state + 20);
        type = r_u32(model + 28);
        w_u32(state + 20, 0 - result);
        w_u8(state + 72, 2);
        w_u32(state + 24, type);
    }
    result = r_u32(0x80116A88);
    w_u32(state + 36, result);
    return result;
}

uint32 sub_800669B4(sint32 identity)
{
    uint32 table, actor, result;
    FUNCTION_MARKER(0x800669B4, "SCUS_942.40");
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * (uint32)identity + 52);
    result = (r_u8(actor + 35) & 0xFE) | 8;
    w_u8(actor + 35, result);
    return result;
}

void sub_80066F90(uint32 entity)
{
    uint32 player, body, own[3], origin[3], distance, state, flags, previous, current, callback;
    sint32 slot, identity, player_identity;
    volatile uint32 unused_fourth;
    FUNCTION_MARKER(0x80066F90u, "SCUS_942.40");
    if (r_u8(entity) & 0x20u)
        return;
    player = r_u32(0x80116B9Cu);
    body = r_u32(player + 12u);
    origin[0] = r_u32(body + 268u);
    origin[1] = r_u32(body + 272u);
    origin[2] = r_u32(body + 276u);
    unused_fourth = r_u32(body + 280u);
    own[0] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
    own[1] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
    own[2] = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
    own[1] = 0u - own[1];
    sf_spatial_distance_native(own, origin, &distance);
    state = r_u32(entity + 28u);
    slot = r_s8(state + 77u);
    previous = r_u8(0x8011678Cu + (uint32)slot);
    w_u8(0x8011678Cu + (uint32)slot, (sint32)distance < 160);
    state = r_u32(entity + 28u);
    flags = r_u32(state + 32u);
    if ((sint32)distance < 320)
        w_u32(state + 32u, flags | 0x80000u);
    else
        w_u32(state + 32u, flags & ~0x80000u);
    state = r_u32(entity + 28u);
    slot = r_s8(state + 77u);
    current = r_u8(0x8011678Cu + (uint32)slot);
    if (previous == current)
    {
        callback = r_u32(0x80116788u);
        if (callback)
            sf_actor_identity_callback_native(callback, r_s16(entity + 2u));
        return;
    }
    if (previous)
    {
        callback = r_u32(0x80116784u);
        if (callback)
            sf_actor_identity_callback_native(callback, r_s16(entity + 2u));
        sub_8008C464(r_s16(entity + 2u));
        identity = r_s16(entity + 2u);
        player_identity = r_s32(0x80116AB0u);
        sub_80015364(25u, 3u, identity, player_identity, 0, 0, 0, 0);
    }
    else
    {
        callback = r_u32(0x80116780u);
        if (callback)
            sf_actor_identity_callback_native(callback, r_s16(entity + 2u));
        sub_8008C358(r_s16(entity + 2u), 3);
        identity = r_s16(entity + 2u);
        player_identity = r_s32(0x80116AB0u);
        sub_80015364(20u, 4u, identity, player_identity, 0, 0, 0, 0);
    }
}

uint32 sub_80068720(uint16 identity)
{
    uint32 text;
    sint32 level;
    FUNCTION_MARKER(0x80068720, "SCUS_942.40");
    level = r_s16(0x80130C88);
    if (level == 4)
        text = r_u32(0x8011631C);
    else
        text = r_u32(0x8010DE80);
    return sub_80085EB0(identity, text, 40, 0);
}

static sint32 sf_area_damage_values(sint16 owner, uint32 input, const uint32 *native_input, sint32 damage, sint32 inner_radius, sint32 outer_radius, sint32 reason, sint8 include_owner)
{
    uint32 origin[4], candidate[4], node, model, row, object, flags, value;
    uint32 index, entry, list, cached_root, seen_player, actor_type, blocked, distance_word;
    uint32 published_x, published_y, published_z;
    sint32 identity, distance, count, target, numerator, denominator, amount;
    object = r_u32(r_u32(0x80115CCC) + 76 * (uint32)(sint32)owner + 52);
    seen_player = 0;
    count = 0;
    if (native_input)
    {
        origin[0] = native_input[0];
        origin[1] = native_input[1];
        origin[2] = native_input[2];
        origin[3] = 0; /* sf-radial-query-private-fourths repair */
    }
    else if (input)
    {
        origin[0] = r_u32(input);
        origin[1] = r_u32(input + 4);
        origin[2] = r_u32(input + 8);
        origin[3] = r_u32(input + 12);
    }
    else
    {
        origin[0] = r_u32(r_u32(r_u32(object + 8) + 12) + 20);
        origin[1] = r_u32(r_u32(r_u32(object + 8) + 12) + 24);
        value = r_u32(r_u32(r_u32(object + 8) + 12) + 28);
        origin[1] = 0 - origin[1];
        origin[2] = value;
        origin[3] = 0; /* sf-radial-query-private-fourths repair */
    }
    node = r_u32(r_u32(r_u32(0x80115D84)) + 140);
    for (;;)
    {
        if (!node && seen_player)
            return count;
        model = node ? r_u32(node) : r_u32(r_u32(0x80116B9C) + 8);
        flags = r_u16(model + 20);
        identity = (sint32)(flags & 1023);
        if (!(flags & 0x2000))
            goto next_target;
        row = r_u32(0x80115CCC) + 76 * (uint32)identity;
        object = r_u32(row + 52);
        value = r_u8(object + 34);
        actor_type = value - 1 < 2;
        if (identity == (sint32)r_u32(0x80116AB0))
            seen_player = 1;
        if (!include_owner && owner == identity)
            goto next_target;
        if (r_s16(r_u32(object + 24) + 8) <= 0 || !r_u32(object + 20))
            goto next_target;
        if (identity != 666)
        {
            value = r_u32(row);
            if (r_s16(r_u32(0x80116B98) + 20 * value) == 2)
                goto next_target;
        }
        if (reason == 18 && !actor_type)
            goto next_target;
        if (seen_player && r_u32(0x8012F144))
        {
            candidate[0] = r_u32(0x8012F138);
            candidate[1] = r_u32(0x8012F13C);
            candidate[2] = r_u32(0x8012F140);
            candidate[3] = r_u32(0x8012F144);
        }
        else
        {
            candidate[0] = r_u32(r_u32(model + 12) + 20);
            candidate[1] = r_u32(r_u32(model + 12) + 24);
            value = r_u32(r_u32(model + 12) + 28);
            candidate[1] = 0 - candidate[1];
            candidate[2] = value;
            candidate[3] = 0; /* sf-radial-query-private-fourths repair */
        }
        sf_spatial_distance_native(candidate, origin, &distance_word);
        distance = (sint32)distance_word;
        if (distance <= 0)
            distance = 1;
        if (distance > outer_radius)
            goto next_target;
        blocked = 0;
        if (identity == (sint32)r_u32(0x80116AB0))
        {
            sf_radial_segment_query_native(candidate, origin);
            value = r_u32(0x80116B74);
            if (value)
            {
                index = 0;
                list = 0x80130F10;
                cached_root = r_u32(0x80115CCC);
                do
                {
                    entry = r_u32(list);
                    if ((uint32)distance < r_u32(entry + 4))
                        break;
                    value = r_u32(entry + 8);
                    if (!value)
                    {
                        blocked = 1;
                        break;
                    }
                    target = -1;
                    if (entry && value == 1)
                        target = (sint32)(r_u16(r_u32(entry + 72) + 20) & 1023);
                    if (target != -1 && (r_u32(r_u32(cached_root + 76 * (uint32)target + 52) + 32) & 0xFF0010) == 0x90000)
                    {
                        blocked = 1;
                        break;
                    }
                    value = r_u32(0x80116B74);
                    index += 1;
                    list += 4;
                } while (index < value);
            }
        }
        if (blocked)
            goto next_target;
        if (distance > inner_radius)
        {
            numerator = (sint32)((uint32)damage * ((uint32)outer_radius - (uint32)distance));
            denominator = (sint32)((uint32)outer_radius - (uint32)inner_radius);
            if (!denominator)
                sf_native_arithmetic_exception(0x8006A4B8, 0x8006AA14);
            if (denominator == -1 && (uint32)numerator == 0x80000000)
                sf_native_arithmetic_exception(0x8006A4B8, 0x8006AA2C);
            amount = numerator / denominator;
            if (amount <= 0)
                amount = 1;
            sub_80069CB0(-1, owner, identity, (sint16)amount, (uint16)reason);
        }
        else
        {
            sub_80069CB0(-1, owner, identity, (sint16)damage, (uint16)reason);
            if (inner_radius >= 256 && distance < (inner_radius >> 1) && reason == 17)
            {
                if (actor_type && !(r_u32(r_u32(object + 28) + 32) & 4) && r_s16(r_u32(object + 24) + 8) != 32767)
                    sub_80058BC0(identity);
                if (r_s16(r_u32(object + 24) + 8) >= 2)
                    count = (sint32)((uint32)count + 1);
            }
        }
        published_x = origin[0];
        published_y = origin[1];
        published_z = origin[2];
        w_u32(0x80135D78, published_x);
        w_u32(0x80135D7C, published_y);
        w_u32(0x80135D80, published_z);
        if (reason == 18)
            return 1;
    next_target:
        if (node)
            node = r_u32(node + 8);
    }
}

sint32 sub_8006A4B8(sint16 owner, uint32 input, sint32 damage, sint32 inner_radius, sint32 outer_radius, sint32 reason, sint8 include_owner)
{
    FUNCTION_MARKER(0x8006A4B8, "SCUS_942.40");
    return sf_area_damage_values(owner, input, NULL, damage, inner_radius, outer_radius, reason, include_owner);
}

uint32 sf_area_damage_native(sint16 identity, const uint32 position[3], uint32 damage, sint32 inner_radius, sint32 outer_radius, sint32 cause, uint8 enabled)
{
    return (uint32)sf_area_damage_values(identity, 0, position, (sint32)damage, inner_radius, outer_radius, cause, (sint8)enabled);
}

static uint32 sf_explosion_values(sint32 identity, uint32 position, const uint32 *native_position, uint8 enabled)
{
    uint32 payload[4], table, actor, state, damage, player, flags;
    sint32 extent = 640, affected, effect_identity;
    (void)r_u32(0x800120B4);
    (void)r_u32(0x800120B8);
    (void)r_u32(0x800120BC);
    (void)r_u32(0x800120C0);
    payload[0] = r_u32(0x800120C4);
    payload[1] = r_u32(0x800120C8);
    payload[2] = r_u32(0x800120CC);
    payload[3] = r_u32(0x800120D0);
    if (enabled)
    {
        sub_80046550((sint16)identity, 19);
        if (identity != -1)
        {
            table = r_u32(0x80115CCC);
            actor = r_u32(table + 76 * (uint32)identity + 52);
            state = r_u32(actor + 28);
            if (state && r_u8(state + 82) == 9)
                extent = 320;
        }
    }
    damage = (r_u32(0x8010C5F8) >> 6) & 0x3FF;
    affected = native_position ? sf_area_damage_values((sint16)identity, 0, native_position, (sint32)damage, extent, extent, 17, 1) : sub_8006A4B8((sint16)identity, position, damage, extent, extent, 17, 1);
    effect_identity = affected > 0 || !enabled ? 666 : -1;
    if (native_position)
        sf_effect_trail_native(effect_identity, native_position, 4096, 1);
    else
        sub_8004F6DC(effect_identity, position, 0, 4096, 1);
    if (affected > 0)
    {
        if (native_position)
            sf_effect_colour_native(-1, native_position, 4096, -1, 0, 50, 75);
        else
            sub_8004FBA0(-1, position, 4096, -1, 0, 50, 75);
    }
    if (native_position)
        sf_task_enqueue_core(0, 5, 1, 0, payload, 0, 0, native_position, 0);
    else
        sf_task_enqueue_payload_native(0, 5, 1, payload, 0, position);
    if (!enabled)
        return 0;
    player = r_u32(0x80116AB0);
    flags = r_u8(0x8011691C);
    flags &= identity == (sint32)player ? 0xFE : 0xFD;
    w_u8(0x8011691C, flags);
    return flags;
}

uint32 sub_8006AAF0(sint32 identity, uint32 position, uint8 enabled)
{
    FUNCTION_MARKER(0x8006AAF0, "SCUS_942.40");
    return sf_explosion_values(identity, position, NULL, enabled);
}

uint32 sf_explosion_native(sint32 identity, const uint32 position[3], uint8 enabled)
{
    return sf_explosion_values(identity, 0, position, enabled);
}

sint32 sub_8006BF1C(void)
{
    uint32 index;
    FUNCTION_MARKER(0x8006BF1C, "SCUS_942.40");
    if (!r_u8(0x80116024))
        return 0;
    for (index = 0; index < 6; ++index)
    {
        if (index == 3)
            sub_800C0C74();
        else if (index != 4)
            sub_800C2AA8(r_u32(0x8011E8A0 + 4 * index));
    }
    for (index = 0; index < 10; ++index)
    {
        w_u32(0x8011E8C8 + 12 * index, 0xFFFFFFFF);
        w_u32(0x8011E8CC + 12 * index, 0xFFFFFFFF);
        w_u32(0x8011E8D0 + 12 * index, 0);
    }
    w_u32(0x80116804, 0);
    return 0;
}

uint32 sf_resource_stop_all_result_native(uint32 resource, uint32 empty_result)
{
    uint8 count = r_u8(resource + 12);
    for (sint32 index = 0; index < count; ++index)
        sub_800C2900((sint32)resource, index);
    return count ? 0 : empty_result;
}

void sub_800C2AA8(uint32 resource)
{
    FUNCTION_MARKER(0x800C2AA8, "SCUS_942.40");
    sf_resource_stop_all_result_native(resource, 0);
}

void sub_8006BFF0(sint32 mode, uint32 channel, sint32 entity, sint32 left, sint16 right)
{
    sint16 volume;
    sint16 angle;
    uint32 bank_address = 0x8011E8A0u + 4u * (uint32)mode;
    uint32 sequence;
    FUNCTION_MARKER(0x8006BFF0u, "SCUS_942.40");
    sf_sound_spatial_native(mode, channel, (uint32)entity, 0u, &volume, &angle);
    if (left != -1)
        volume = (sint16)left;
    if (angle != -1)
        angle = right;
    sequence = r_u32(bank_address);
    sub_800C1CE0(sequence, (sint16)channel, angle, 0, 0);
    sequence = r_u32(bank_address);
    sub_800C12E4((sint32)sequence, (sint16)channel, volume, 0, 0);
}

sint32 sub_8006C328(sint32 a1)
{
    static const sint16 ranges[12][2] = {{386, 475}, {386, 475}, {316, 381}, {206, 217}, {277, 296}, {244, 276}, {137, 149}, {234, 243}, {218, 233}, {297, 315}, {482, 495}, {476, 481}};
    sint32 lower = 0, upper = 0, result, current;
    FUNCTION_MARKER(0x8006C328u, "SCUS_942.40");
    if ((uint32)a1 < 12u)
    {
        lower = ranges[a1][0];
        upper = ranges[a1][1];
    }
    result = sub_800C60B4();
    if (!result)
        return result;
    current = r_s16(0x80128DA8u);
    result = upper < current;
    if (current >= lower && current <= upper)
        return sub_8006C7CC();
    return result;
}

sint32 sub_8006C5F0(void)
{
    FUNCTION_MARKER(0x8006C5F0u, "SCUS_942.40");
    w_u32(0x80128DACu, 0xFFFFFFFFu);
    w_u16(0x80128DB4u, 0xFFFFu);
    w_u16(0x80128DB0u, 0xFFFFu);
    w_u16(0x80128DB2u, 0xFFFFu);
    return -1;
}

uint32 sub_8006C9D4(sint32 mode, sint32 entity_index)
{
    FUNCTION_MARKER(0x8006C9D4u, "SCUS_942.40");
    if (mode == -1)
        w_u16(0x80128DB4u, (uint16)entity_index);
    else
        w_u16(0x80128DB4u, (uint16)sub_8006C874((uint32)entity_index));
    w_u32(0x80128DACu, 0xFFFFFFFDu);
    w_u16(0x80128DB0u, 0xFFFFu);
    w_u16(0x80128DB2u, 0xFFFFu);
    return (uint32)sub_800C8A9C(0x8006C5F0u, 100, 0u);
}

sint32 sub_8006CE48(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    uint32 combined = (uint32)a2 + (uint32)a4;
    uint32 slot = 0x8011E8A0u + 4u * (uint32)a1;
    uint32 resource;
    sint16 index = (sint16)combined, base, adjusted;
    sint32 random, result;
    FUNCTION_MARKER(0x8006CE48u, "SCUS_942.40");
    resource = r_u32(slot);
    base = (sint16)sub_800C277C(resource, index, -1);
    random = randPSX();
    resource = r_u32(slot);
    adjusted = (sint16)((uint32)(sint32)base + (uint32)(random % 3) - 1u);
    sub_800C2234(resource, index, adjusted, 0, 0);
    result = sub_8006BC98(a1, combined, a3, 0u);
    resource = r_u32(slot);
    return sf_sound_pitch_restore_native(resource, index, result);
}

static uint32 sf_axis_limits_values(uint32 actor, sint32 radius, sint32 alternate_radius, uint32 offset, uint32 point, uint32 axis, uint32 first_output, uint32 second_output, uint32 correction, const uint32 *native_offset, uint8 *native_first, uint8 *native_second, uint32 *native_correction)
{
    uint32 first[3];
    uint32 second[3];
    uint32 endpoint[3];
    uint32 delta[3];
    sint32 normal[3];
    uint32 matrix;
    uint32 sum;
    uint32 negative;
    uint32 first_hit = 0u;
    uint32 second_hit = 0u;
    uint32 result;
    uint32 index;
    if (native_correction || correction != 0u)
    {
        if (native_correction)
            native_correction[0] = 0u;
        else
            w_u32(correction, 0u);
        if (native_correction)
            native_correction[1] = 0u;
        else
            w_u32(correction + 4u, 0u);
        if (native_correction)
            native_correction[2] = 0u;
        else
            w_u32(correction + 8u, 0u);
    }
    if (r_u8(r_u32(actor + 16u) + 8u) == 8u)
    {
        matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 32u);
        first[0] = r_u32(matrix + 20u);
        matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 32u);
        first[1] = r_u32(matrix + 24u);
        matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 32u);
        first[2] = r_u32(matrix + 28u);
        first[1] = 0u - first[1];
        for (index = 0u; index < 3u; ++index)
            first[index] += (native_offset ? native_offset[index] : r_u32(offset + 4u * index));
        matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 8u);
        second[0] = r_u32(matrix + 20u);
        matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 8u);
        second[1] = r_u32(matrix + 24u);
        matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 8u);
        second[2] = r_u32(matrix + 28u);
        second[1] = 0u - second[1];
        for (index = 0u; index < 3u; ++index)
            second[index] += (native_offset ? native_offset[index] : r_u32(offset + 4u * index));
        radius = alternate_radius;
    }
    else
    {
        matrix = r_u32(r_u32(actor + 8u) + 12u);
        first[0] = r_u32(matrix + 20u);
        matrix = r_u32(r_u32(actor + 8u) + 12u);
        first[1] = r_u32(matrix + 24u);
        matrix = r_u32(r_u32(actor + 8u) + 12u);
        first[2] = r_u32(matrix + 28u);
        first[1] = 0u - first[1];
        for (index = 0u; index < 3u; ++index)
        {
            first[index] += (native_offset ? native_offset[index] : r_u32(offset + 4u * index));
            second[index] = first[index];
        }
    }
    sf_vector_normalize_guest_output_native(axis, normal);
    for (index = 0u; index < 3u; ++index)
    {
        uint32 start = r_u32(point + 4u * index);
        uint32 extent = r_u32(axis + 4u * index);
        endpoint[index] = start + extent;
    }
    for (index = 0u; index < 3u; ++index)
        delta[index] = r_u32(point + 4u * index) - first[index];
    sum = (uint32)sub_800C6D4C((sint32)delta[0], normal[0]);
    sum += (uint32)sub_800C6D4C((sint32)delta[1], normal[1]);
    sum += (uint32)sub_800C6D4C((sint32)delta[2], normal[2]);
    negative = 0u - sum;
    if ((sint32)negative < radius)
    {
        first_hit = 1u;
        if (native_correction || correction != 0u)
        {
            for (index = 0u; index < 3u; ++index)
            {
                sint32 value = sub_800C6D4C(normal[index], (sint32)((uint32)radius + sum));
                if (native_correction)
                    native_correction[index] = (uint32)value;
                else
                    w_u32(correction + 4u * index, (uint32)value);
            }
        }
    }
    for (index = 0u; index < 3u; ++index)
        delta[index] = endpoint[index] - second[index];
    sum = (uint32)sub_800C6D4C((sint32)delta[0], normal[0]);
    sum += (uint32)sub_800C6D4C((sint32)delta[1], normal[1]);
    sum += (uint32)sub_800C6D4C((sint32)delta[2], normal[2]);
    if ((sint32)sum < radius)
    {
        second_hit = 1u;
        if (native_correction || correction != 0u)
        {
            for (index = 0u; index < 3u; ++index)
            {
                sint32 value = sub_800C6D4C(normal[index], (sint32)(sum - (uint32)radius));
                if (native_correction)
                    native_correction[index] = (uint32)value;
                else
                    w_u32(correction + 4u * index, (uint32)value);
            }
        }
    }
    if (!native_correction && correction == 0u)
        result = first_hit | second_hit;
    else
    {
        result = second_hit;
        if (first_hit != 0u && second_hit != 0u)
        {
            sint32 x = (native_correction ? (sint32)native_correction[0] : r_s32(correction));
            sint32 y = (native_correction ? (sint32)native_correction[1] : r_s32(correction + 4u));
            sint32 z;
            if (native_correction)
                native_correction[0] = (uint32)(x / 2);
            else
                w_u32(correction, (uint32)(x / 2));
            z = (native_correction ? (sint32)native_correction[2] : r_s32(correction + 8u));
            if (native_correction)
                native_correction[1] = (uint32)(y / 2);
            else
                w_u32(correction + 4u, (uint32)(y / 2));
            result = (uint32)(z / 2);
            if (native_correction)
                native_correction[2] = result;
            else
                w_u32(correction + 8u, result);
        }
    }
    if (native_first)
        *native_first = (uint8)first_hit;
    else if (first_output != 0u)
        w_u8(first_output, (uint8)first_hit);
    if (native_second)
        *native_second = (uint8)second_hit;
    else if (second_output != 0u)
        w_u8(second_output, (uint8)second_hit);
    return result;
}

uint32 sub_8006E6A8(uint32 actor, sint32 radius, sint32 alternate_radius, uint32 offset, uint32 point, uint32 axis, uint32 first_output, uint32 second_output, uint32 correction)
{
    FUNCTION_MARKER(0x8006E6A8u, "SCUS_942.40");
    return sf_axis_limits_values(actor, radius, alternate_radius, offset, point, axis, first_output, second_output, correction, NULL, NULL, NULL, NULL);
}

uint32 sf_axis_limits_native(uint32 actor, sint32 radius, sint32 alternate, const uint32 offset[3], uint32 point, uint32 axis, uint8 *first, uint8 *second, uint32 correction[3])
{
    return sf_axis_limits_values(actor, radius, alternate, 0, point, axis, 0, 0, 0, offset, first, second, correction);
}

sint32 sf_axis_limits_guest_native(uint32 actor, sint32 radius, sint32 alternate, uint32 offset, uint32 point, uint32 axis, uint8 *first, uint8 *second, uint32 correction)
{
    return (sint32)sf_axis_limits_values(actor, radius, alternate, offset, point, axis, 0, 0, correction, NULL, first, second, NULL);
}

sint32 sub_8006ED44(uint32 actor)
{
    uint32 pose, state, selected, request, table, model, callback, payload;
    uint32 snapshot[4], transformed[3], offset[3], correction[3], delta[4], movement[3];
    uint32 index, value, other, point, axis, current_x;
    sint32 limit;
    FUNCTION_MARKER(0x8006ED44, "SCUS_942.40");
    if (!actor)
        return 0;
    pose = r_u32(actor + 12);
    if (!pose || !r_u32(pose + 416))
        return 0;
    sub_8006DAE0((sint32)actor);
    sub_8006DDEC((sint32)actor, 1);
    sub_8006DDEC((sint32)actor, 0);
    for (index = 0; index < 3; ++index)
    {
        pose = r_u32(actor + 12);
        state = r_u32(pose + 416);
        selected = r_u32(state + 44);
        value = r_u32(pose + 4 * index);
        other = r_u32(selected + 60 + 4 * index);
        w_u32(selected + 316 + 4 * index, value + other);
    }
    request = r_u32(r_u32(r_u32(actor + 12) + 416) + 8);
    if (!request)
        return 0;
    limit = r_s32(request + 24);
    if (limit >= 0 && r_s32(request + 80) >= limit)
    {
        sub_8006EC64(actor, 0);
        return 1;
    }
    if (!r_u32(request + 80))
    {
        callback = r_u32(request + 32);
        if (callback)
        {
            payload = r_u32(request + 36);
            sf_animation_movement_callback_native(callback, actor, payload);
        }
    }
    sub_800482B8(r_u32(actor + 12), 0);
    sub_800482B8(r_u32(actor + 12) + 128, 0);
    table = r_u32(actor + 8);
    index = r_u32(request + 60);
    table = r_u32(table + 24);
    model = r_u32(table + 4 * index);
    snapshot[0] = r_u32(model + 20);
    value = r_u32(model + 24);
    snapshot[2] = r_u32(model + 28);
    snapshot[1] = 0 - value;
    snapshot[3] = 0; /* sf-animation-movement-private-fourths repair */
    if (!r_u32(request + 80) && !r_u8(request + 40))
    {
        for (index = 0; index < 4; ++index)
            w_u32(request + 44 + 4 * index, snapshot[index]);
        w_u8(request + 40, 1);
        for (index = 0; index < 4; ++index)
            w_u32(request + 64 + 4 * index, snapshot[index]);
    }
    if (r_u32(request + 8) || r_u32(request + 12) || r_u32(request + 16))
    {
        sf_transform_direction_guest_native(request + 8, model, 0, transformed);
        for (index = 0; index < 3; ++index)
        {
            value = r_u32(request + 44 + 4 * index);
            w_u32(request + 44 + 4 * index, value + transformed[index]);
        }
    }
    if (r_u8(request + 28))
    {
        for (index = 0; index < 3; ++index)
            offset[index] = r_u32(request + 44 + 4 * index) - snapshot[index];
        point = r_u32(r_u32(actor + 12) + 408) + 124;
        axis = r_u32(r_u32(actor + 12) + 408) + 140;
        sf_axis_limits_native(actor, 32, 4, offset, point, axis, NULL, NULL, correction);
        for (index = 0; index < 3; ++index)
        {
            value = r_u32(request + 44 + 4 * index);
            w_u32(request + 44 + 4 * index, value + correction[index]);
        }
    }
    for (index = 0; index < 3; ++index)
    {
        value = r_u32(request + 44 + 4 * index);
        other = r_u32(request + 64 + 4 * index);
        delta[index] = value - other;
    }
    delta[3] = 0; /* sf-animation-movement-private-fourths repair */
    if (r_u8(r_u32(actor + 16) + 8) == 8)
    {
        for (index = 0; index < 3; ++index)
        {
            value = delta[index];
            if ((sint32)value < 0)
                delta[index] = 0 - (uint32)((sint32)(0 - value) >> 1);
            else
                delta[index] = (uint32)((sint32)value >> 1);
        }
    }
    else
        sf_vector_clamp_native(delta, 11, delta);
    value = r_u32(request + 64);
    w_u32(request + 64, value + delta[0]);
    value = r_u32(request + 68);
    w_u32(request + 68, value + delta[1]);
    value = r_u32(request + 72);
    current_x = r_u32(request + 64);
    w_u32(request + 72, value + delta[2]);
    movement[0] = ((current_x - snapshot[0]) * 3) << 10;
    value = r_u32(request + 68);
    movement[1] = ((value - snapshot[1]) * 3) << 10;
    value = r_u32(request + 72);
    movement[2] = ((value - snapshot[2]) * 3) << 10;
    for (index = 0; index < 3; ++index)
    {
        pose = r_u32(actor + 12);
        value = r_u32(pose + 80 + 4 * index);
        w_u32(pose + 80 + 4 * index, value + movement[index]);
    }
    value = r_u32(request + 80);
    if ((sint32)value <= 0x7FFFFFFE)
        w_u32(request + 80, value + 1);
    return 1;
}

uint32 sub_80070F74(uint32 entity)
{
    uint32 body, active, flags, constants[4], snapshot[4], local[4], external[4], correction[4];
    uint32 combined[3], index, offset, target, velocity, gap, magnitude, elasticity, friction, value;
    FUNCTION_MARKER(0x80070F74u, "SCUS_942.40");
    body = r_u32(entity + 12u);
    for (index = 0u; index < 4u; ++index)
        constants[index] = r_u32(0x800122B4u + 4u * index);
    active = r_u32(entity + 12u);
    flags = r_u32(active + 404u);
    w_u32(active + 404u, flags & ~4u);
    active = r_u32(entity + 12u);
    flags = r_u32(active + 404u);
    w_u32(active + 404u, flags & ~0x100000u);
    offset = r_u8(body + 265u) == 3u ? 268u : 0u;
    for (index = 0u; index < 4u; ++index)
        snapshot[index] = r_u32(body + offset + 4u * index);
    target = r_u32(body + 300u);
    velocity = r_u32(body + 84u);
    gap = target - snapshot[1];
    if ((sint32)velocity < 0)
        gap += (uint32)((sint32)(0u - velocity) >> 12);
    else
        gap -= (uint32)((sint32)velocity >> 12);
    magnitude = (sint32)gap < 0 ? 0u - gap : gap;
    if ((sint32)magnitude > 524286)
        goto finish;
    constants[1] = gap << 12;
    if ((sint32)constants[1] < -19648 || r_s32(body + 84u) >= 21697)
        goto finish;
    for (index = 0u; index < 3u; ++index)
    {
        active = r_u32(entity + 12u);
        value = r_u32(active + 96u + 4u * index);
        combined[index] = value + r_u32(active + 112u + 4u * index);
    }
    if ((sint32)combined[1] < 21697)
    {
        active = r_u32(entity + 12u);
        flags = r_u32(active + 404u);
        w_u32(active + 404u, flags | 4u);
        active = r_u32(entity + 12u);
        flags = r_u32(active + 404u);
        w_u32(active + 404u, flags | 0x100000u);
    }
    for (index = 0u; index < 3u; ++index)
    {
        value = r_u32(body + 80u + 4u * index);
        w_u32(body + 80u + 4u * index, value + constants[index]);
    }
    active = r_u32(entity + 12u);
    if (!(r_u32(active + 404u) & 4u))
        goto finish;
    for (index = 0u; index < 4u; ++index)
        correction[index] = r_u32(0x800122B4u + 4u * index);
    for (index = 0u; index < 4u; ++index)
        local[index] = r_u32(body + 96u + 4u * index);
    for (index = 0u; index < 4u; ++index)
        external[index] = r_u32(body + 112u + 4u * index);
    for (index = 0u; index < 3u; ++index)
        combined[index] = local[index] + external[index];
    elasticity = r_u32(body + 304u);
    friction = r_u32(body + 308u);
    correction[1] = (sint32)combined[1] < 0 ? 0u - combined[1] : 0u;
    if (elasticity && (sint32)combined[1] < 0)
        correction[1] += (uint32)sub_800C6D4C((sint32)combined[1], (sint32)(0u - elasticity));
    if (friction && (sint32)combined[1] < 0)
    {
        friction = 0u - friction;
        value = (uint32)sub_800C6D4C((sint32)combined[0], (sint32)friction);
        local[1] = (uint32)sub_800C6D4C(0, (sint32)friction);
        external[2] = (uint32)sub_800C6D4C((sint32)combined[2], (sint32)friction);
        correction[0] += value;
        correction[1] += local[1];
        correction[2] += external[2];
    }
    for (index = 0u; index < 3u; ++index)
    {
        value = r_u32(body + 112u + 4u * index);
        w_u32(body + 112u + 4u * index, value + correction[index]);
    }
finish:
    sub_80048F3C((sint32)entity, 1, 0);
    sub_800493F0((sint32)entity, 1, 0);
    sub_80049690((sint32)entity, 1, 0);
    return (uint32)sub_8006FC48((sint32)entity);
}

uint32 sub_80079228(uint32 object, uint32 owner, sint32 slot, uint8 flag)
{
    uint32 bounds[2][4], translation[3], scaled[2][3][3], base[3], edges[3][3];
    sint32 columns[3][3];
    uint32 source, row, column, side, outer, middle, inner, component;
    uint32 vertex_base, vertex, target, plane, flags, bit, aligned, value;
    FUNCTION_MARKER(0x80079228u, "SCUS_942.40");
    source = r_u32(r_u32(object + 8u) + 16u);
    bounds[0][0] = r_u32(source);
    bounds[0][1] = r_u32(source + 4u);
    bounds[0][2] = r_u32(source + 8u);
    bounds[0][3] = r_u32(source + 12u);
    bounds[1][0] = r_u32(source + 16u);
    bounds[1][1] = r_u32(source + 20u);
    bounds[1][2] = r_u32(source + 24u);
    bounds[1][3] = r_u32(source + 28u);
    value = bounds[0][1];
    bounds[0][1] = 0u - bounds[1][1];
    bounds[1][1] = 0u - value;
    columns[0][0] = r_s16(r_u32(r_u32(object + 8u) + 12u));
    columns[1][0] = (sint16)(0u - r_u16(r_u32(r_u32(object + 8u) + 12u) + 2u));
    columns[2][0] = r_s16(r_u32(r_u32(object + 8u) + 12u) + 4u);
    columns[0][1] = (sint16)(0u - r_u16(r_u32(r_u32(object + 8u) + 12u) + 6u));
    columns[1][1] = r_s16(r_u32(r_u32(object + 8u) + 12u) + 8u);
    columns[2][1] = (sint16)(0u - r_u16(r_u32(r_u32(object + 8u) + 12u) + 10u));
    columns[0][2] = r_s16(r_u32(r_u32(object + 8u) + 12u) + 12u);
    columns[1][2] = (sint16)(0u - r_u16(r_u32(r_u32(object + 8u) + 12u) + 14u));
    columns[2][2] = r_s16(r_u32(r_u32(object + 8u) + 12u) + 16u);
    translation[0] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 20u);
    translation[1] = 0u - r_u32(r_u32(r_u32(object + 8u) + 12u) + 24u);
    translation[2] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 28u);
    for (side = 0u; side < 2u; ++side)
        for (column = 0u; column < 3u; ++column)
            for (component = 0u; component < 3u; ++component)
                scaled[side][column][component] = (uint32)sub_800C6D4C(columns[column][component], (sint32)bounds[side][column]);
    for (component = 0u; component < 3u; ++component)
    {
        base[component] = translation[component] + scaled[0][0][component] + scaled[0][1][component] + scaled[0][2][component];
        for (column = 0u; column < 3u; ++column)
            edges[column][component] = scaled[1][column][component] - scaled[0][column][component];
    }
    vertex_base = 0x8012CA90u + 64u * (uint32)slot;
    for (outer = 0u; outer < 2u; ++outer)
    {
        for (middle = 0u; middle < 2u; ++middle)
        {
            for (inner = 0u; inner < 2u; ++inner)
            {
                vertex = vertex_base + 32u * outer + 16u * middle + 8u * inner;
                for (component = 0u; component < 3u; ++component)
                    w_u16(vertex + 2u * component, (uint16)base[component]);
                if (outer == 1u)
                {
                    target = vertex_base + 32u + 16u * middle + 8u * inner;
                    for (component = 0u; component < 3u; ++component)
                        w_u16(target + 2u * component, (uint16)(r_u16(target + 2u * component) + edges[0][component]));
                }
                if (middle == 1u)
                {
                    target = vertex_base + 32u * outer + 16u + 8u * inner;
                    for (component = 0u; component < 3u; ++component)
                        w_u16(target + 2u * component, (uint16)(r_u16(target + 2u * component) + edges[1][component]));
                }
                if (inner == 1u)
                {
                    target = vertex_base + 32u * outer + 16u * middle + 8u;
                    for (component = 0u; component < 3u; ++component)
                        w_u16(target + 2u * component, (uint16)(r_u16(target + 2u * component) + edges[2][component]));
                }
            }
        }
    }
    for (column = 0u; column < 3u; ++column)
    {
        for (side = 0u; side < 2u; ++side)
        {
            plane = 0x8013024Cu + 264u * (uint32)slot + 88u * column + 44u * side;
            for (component = 0u; component < 3u; ++component)
            {
                value = (uint32)columns[column][component];
                if (!side)
                    value = 0u - value;
                w_u16(plane + 2u * component, (uint16)value);
            }
            flags = plane + 6u;
            w_u16(flags, 0u);
            value = r_u16(flags) & 0xC00Fu;
            value |= (((uint32)r_s16(object + 2u) + 1u) & 0x3FFu) << 4;
            w_u16(flags, (uint16)value);
            bit = 14u + 8u * (flags & 3u);
            aligned = (flags & ~3u) + 4u * (bit >> 5);
            value = r_u32(aligned);
            if (flag)
                value |= 1u << (bit & 31u);
            else
                value &= ~(1u << (bit & 31u));
            w_u32(aligned, value);
        }
    }
    for (row = 0u; row < 3u; ++row)
    {
        for (side = 0u; side < 2u; ++side)
        {
            w_u8(0x8012D648u + 6u * (uint32)slot + 2u * row + side, 0u);
            sub_800791E8(owner, 0x80130238u + 264u * (uint32)slot + 88u * row + 44u * side);
        }
    }
    return 1u;
}

uint32 sub_8007EFD0(uint32 entity)
{
    FUNCTION_MARKER(0x8007EFD0, "SCUS_942.40");
    MATRIX matrices[2];
    uint32 kind = r_u8(entity + 34);
    uint32 result = kind - 1 < 2;
    uint32 model, source, slot, index, offset, value, node;
    uint32 angles[3];
    sint32 jitter[3], z;

    if (!result)
        return result;
    model = r_u32(entity + 8);
    result = r_u32(r_u32(model + 16) + 40) & 0x400000;
    if (!result)
        return result;
    result = r_u8(model + 8) & 16;
    if (result)
        return result;
    result = r_u32(entity + 12);
    if (!result)
        return result;

    sub_8007ED18(r_u32(r_u32(model + 24) + 56), 0x8011F298, 0x8011F2F8);
    sub_8007ED18(r_u32(r_u32(r_u32(entity + 8) + 24) + 24), 0x8011F2B8, 0x8011F318);
    sub_8007ED18(r_u32(r_u32(r_u32(entity + 8) + 24) + 48), 0x8011F2D8, 0x8011F338);
    sub_800C777C(r_u32(r_u32(entity + 8) + 12));
    for (slot = 0; slot < 2; ++slot)
    {
        offset = slot ? 48 : 24;
        for (index = 0; index < 9; ++index)
        {
            source = r_u32(r_u32(r_u32(entity + 8) + 24) + offset);
            value = r_u16(source + 2 * index);
            if (index & 1)
                value = 0 - value;
            matrices[slot].m[index / 3][index % 3] = (sint16)value;
        }
        for (index = 0; index < 3; ++index)
        {
            source = r_u32(r_u32(r_u32(entity + 8) + 24) + offset);
            value = r_u32(source + 20 + 4 * index);
            matrices[slot].t[index] = index == 1 ? 0 - value : value;
        }
        ((uint8 *)&matrices[slot])[18] = 0;
        ((uint8 *)&matrices[slot])[19] = 0;
    }
    for (index = 0; index < 15; ++index)
    {
        node = r_u32(r_u32(r_u32(entity + 8) + 24) + 4 * index);
        jitter[0] = (sint32)(sub_800EC8F4() & 255) - 128;
        jitter[1] = (sint32)(sub_800EC8F4() & 255) - 128;
        jitter[2] = (sint32)(sub_800EC8F4() & 255) - 128;
        if (index == 1 || index == 7 || index == 4 || index == 10 || index == 6 || index == 12)
            continue;
        source = r_u32(r_u32(entity + 8) + 36);
        angles[0] = 0 - (uint32)r_s16(source + 8 * index);
        source = r_u32(r_u32(entity + 8) + 36);
        angles[1] = r_s16(source + 8 * index + 2);
        source = r_u32(r_u32(entity + 8) + 36);
        z = r_s16(source + 8 * index + 4);
        angles[1] += jitter[1];
        angles[0] += jitter[0];
        angles[2] = jitter[2] - z;
        source = r_u32(node + 32);
        sf_model_set_angles_native(node, source ? r_u32(source + 32) : 0, angles);
    }
    sub_800C777C(r_u32(r_u32(entity + 8) + 12));
    node = r_u32(r_u32(r_u32(entity + 8) + 24) + 24);
    sf_model_matrix_set_native(node, 0, &matrices[0]);
    node = r_u32(r_u32(r_u32(entity + 8) + 24) + 48);
    sf_model_matrix_set_native(node, 0, &matrices[1]);
    sub_800C777C(r_u32(r_u32(entity + 8) + 12));
    sub_8007EC58(r_u32(r_u32(r_u32(entity + 8) + 24) + 56), 0x8011F298);
    sub_8007EC58(r_u32(r_u32(r_u32(entity + 8) + 24) + 24), 0x8011F2B8);
    return (uint32)sub_8007EC58(r_u32(r_u32(r_u32(entity + 8) + 24) + 48), 0x8011F2D8);
}

static uint32 sf_83df8_half(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - (uint32)((sint32)(0u - value) >> 1);
    return (uint32)((sint32)value >> 1);
}

static sint32 sf_83df8_divide(sint32 numerator, sint32 denominator)
{
    if (!denominator)
        _break(7u, 0);
    if (denominator == -1 && numerator == (sint32)0x80000000u)
        _break(6u, 0);
    return numerator / denominator;
}

sint32 sub_80083DF8(uint32 record, sint32 index)
{
    uint32 entity, state, table, definition, packet, identity, type_flag;
    uint32 first[3], second[3], centre[3], node, bounds, transform;
    uint32 translation_x, translation_y, translation_z, label_x, label_y;
    uint32 colour, row, magnitude, denominator, extent, packet_x, offset;
    sint32 width, quotient, base_x, left_x;
    uint32 expiry, frame, red, green, blue;
    uint16 right_x;
    uint32 special = 0;
    FUNCTION_MARKER(0x80083DF8, "SCUS_942.40");
    identity = r_u16(record + 22);
    table = r_u32(0x80115CCC);
    entity = r_u32(table + 76 * identity + 52);
    state = table + 76 * (uint32)r_s16(entity + 2);
    node = r_u32(state);
    table = r_u32(0x80116B98);
    node = r_u32(table + 20 * node + 4);
    type_flag = r_u8(node);
    definition = r_u32(record);
    packet = 0x80120F84 + 48 * (uint32)index;
    if (!type_flag)
    {
        first[0] = r_u32(state + 24);
        first[1] = r_u32(state + 28);
        first[2] = r_u32(state + 32);
        sf_project_world_native(first, first);
        second[0] = first[0];
        second[1] = first[1];
        second[2] = first[2];
        goto projected;
    }
    if (r_u8(entity + 34) == 2)
    {
        if (!(r_u32(r_u32(entity + 28) + 32) & 0x200))
        {
            expiry = r_u32(record + 8);
            frame = r_u32(0x801169A4);
            if (frame < expiry)
                sub_80086050(record);
            return 0;
        }
        second[0] = r_u32(r_u32(r_u32(r_u32(entity + 8) + 24) + 56) + 20);
        second[1] = r_u32(r_u32(r_u32(r_u32(entity + 8) + 24) + 56) + 24);
        second[2] = r_u32(r_u32(r_u32(r_u32(entity + 8) + 24) + 56) + 28);
        second[1] = 0 - second[1];
        transform = r_u32(r_u32(r_u32(entity + 8) + 24));
        first[0] = r_u32(transform + 20);
        first[1] = r_u32(transform + 24);
        first[2] = r_u32(transform + 28);
        first[1] = 0 - first[1];
        first[0] -= (uint32)(r_s16(transform + 2) / 128);
        first[1] += (uint32)(r_s16(transform + 8) / 128);
        first[2] -= (uint32)(r_s16(transform + 14) / 128);
        special = 1;
    }
    else
    {
        node = r_u32(entity + 8);
        if (!r_u32(node))
            return 0;
        bounds = r_u32(node + 16);
        translation_x = r_u32(bounds);
        translation_y = r_u32(bounds + 16);
        second[0] = (uint32)((sint32)(translation_x + translation_y) / 2);
        first[0] = second[0];
        first[1] = 0 - r_u32(bounds + 4);
        second[1] = 0 - r_u32(bounds + 20);
        translation_x = r_u32(bounds + 8);
        translation_y = r_u32(bounds + 24);
        second[2] = (uint32)((sint32)(translation_x + translation_y) / 2);
        first[2] = second[2];
        sf_transform_direction_native(r_u32(r_u32(entity + 8) + 12), 0, first, first);
        sf_transform_direction_native(r_u32(r_u32(entity + 8) + 12), 0, second, second);
        node = r_u32(0x80115D84);
        if (!sf_model_object_native(node, &transform))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Required camera output is missing during object-label update\n"));
            abort();
        }
        sub_800C8D98(transform);
        translation_x = r_u32(r_u32(r_u32(entity + 8) + 12) + 20);
        translation_y = r_u32(r_u32(r_u32(entity + 8) + 12) + 24);
        translation_z = r_u32(r_u32(r_u32(entity + 8) + 12) + 28);
        first[1] -= translation_y;
        first[0] += translation_x;
        second[1] -= translation_y;
        second[0] += translation_x;
        first[2] += translation_z;
        second[2] += translation_z;
    }
    sf_project_world_native(first, first);
    sf_project_world_native(second, second);
projected:
    if ((sint32)first[2] <= 0 && (sint32)second[2] <= 0)
    {
        frame = r_u32(0x801169A4);
        expiry = r_u32(record + 4);
        if (frame - expiry < 100)
        {
            expiry = r_u32(record + 8);
            if (expiry != 0xFFFFFFFF)
                w_u32(record + 8, expiry + 1);
        }
        label_y = 300;
        if (r_u32(packet))
        {
            sub_800C7BF8(r_u32(0x80116964), packet);
            sub_800C7BF8(r_u32(0x80116964), packet + 24);
        }
        // define the original hidden branch's unproduced label coordinate
        label_x = 0;
    }
    else
    {
        if ((sint32)second[2] >= (sint32)first[2])
            first[2] = second[2];
        second[2] = first[2];
        row = definition + 44 * r_u16(record + 12);
        base_x = r_s16(definition + 4);
        left_x = r_s16(row - 40);
        right_x = r_u16(row - 36);
        width = left_x + right_x - base_x;
        if (first[0] != second[0] || first[1] != second[1])
            sf_label_segment_clip_native(first, second);
        if (special)
        {
            centre[0] = first[0];
            centre[1] = first[1];
            centre[2] = first[2];
        }
        else
        {
            centre[0] = sf_83df8_half(first[0] + second[0]);
            centre[1] = sf_83df8_half(first[1] + second[1]);
            centre[2] = sf_83df8_half(first[2] + second[2]);
        }
        label_y = centre[1] + 8;
        if ((sint32)label_y < -80)
            label_y = (uint32)-80;
        if ((sint32)label_y >= 81)
            label_y = 80;
        if ((sint32)(centre[0] + (uint32)width + 8) < 143)
        {
            w_u8(record + 20, r_u8(record + 20) & 0xBF);
            label_x = centre[0] + 8;
            if ((sint32)label_x < -142)
                label_x = (uint32)-142;
            packet_x = label_x;
            extent = 6;
        }
        else
        {
            magnitude = 150 - centre[0];
            denominator = (uint32)width + 16;
            quotient = sf_83df8_divide((sint32)(6 * magnitude), (sint32)denominator);
            label_x = 142;
            extent = quotient < 0 ? 0 : (uint32)quotient;
            quotient = sf_83df8_divide((sint32)((uint32)width * magnitude), (sint32)denominator);
            if (quotient < 0)
                quotient = 0;
            packet_x = 142 - (uint32)quotient;
            w_u8(record + 20, r_u8(record + 20) | 0x40);
        }
        expiry = r_u32(record + 8);
        frame = r_u32(0x801169A4);
        if (frame < expiry)
        {
            offset = (0 - centre[1]) << 16;
            w_u32(packet + 16, (uint16)centre[0] | offset);
            offset = (0 - label_y) << 16;
            w_u32(packet + 20, (uint16)packet_x | offset);
            w_u32(packet + 40, (uint16)(packet_x + extent) | offset);
            w_u32(packet + 44, (uint16)(packet_x - 6 + extent) | offset);
            blue = r_u8(definition + 22);
            green = r_u8(definition + 21);
            red = r_u8(definition + 20);
            colour = (blue << 16) + (green << 8) + red;
            colour |= 0x40000000;
            w_u32(packet + 36, colour);
            w_u32(packet + 12, colour);
            if (!r_u32(packet))
            {
                sub_800C7BB0(r_u32(0x80116964), packet);
                sub_800C7BB0(r_u32(0x80116964), packet + 24);
            }
        }
        label_y += 8;
    }
    sub_80083750(record, (uint16)label_x, (uint16)(0 - label_y));
    expiry = r_u32(record + 8);
    frame = r_u32(0x801169A4);
    return frame < expiry;
}

uint32 sub_80084CC0(uint8 window, sint32 mode)
{
    uint32 result = 4u * window;
    uint32 flags;
    FUNCTION_MARKER(0x80084CC0u, "SCUS_942.40");
    if (window >= 7u)
        return result;
    result = 20u * window;
    flags = 0x80120EF8u + result;
    if (!mode)
        result = (r_u32(flags) | 4u) & ~8u;
    else if (mode < 0)
    {
        result = 0xFFFFFFFFu;
        if (mode != -1)
            return result;
        result = (r_u32(flags) & ~4u) & ~8u;
    }
    else
    {
        result = 1u;
        if (mode != 1)
            return result;
        result = (r_u32(flags) & ~4u) | 8u;
    }
    w_u32(flags, result);
    return result;
}

uint32 sub_800861AC(uint16 item, uint8 enabled)
{
    uint32 object, result;
    FUNCTION_MARKER(0x800861ACu, "SCUS_942.40");
    object = sub_80083584(item);
    result = enabled;
    if (object)
    {
        result = r_u8(object + 20u);
        if (enabled)
            result |= 4u;
        else
            result &= 0xFBu;
        w_u8(object + 20u, result);
    }
    return result;
}

static sint32 sf_actor_text_values(uint16 identity, uint32 text, uint32 lifetime, uint32 packets, const char *native_text)
{
    uint32 node = r_u32(0x801160D8);
    uint32 object;
    uint32 flags;
    uint16 position[2] = {0, 300};
    uint16 item;
    while (node)
    {
        object = r_u32(node);
        if (r_u8(object + 20) & 2)
        {
            if (r_u16(object + 22) == identity)
                return 0xFFFF;
            ++position[0];
        }
        node = r_u32(node + 8);
    }
    if ((sint16)position[0] >= 5)
        sub_800DDC34(1, 0, 0x800124EC, 2087);
    position[0] = 0;
    item = native_text ? sf_text_layout_string_native(0, native_text, lifetime, packets, &position[0], &position[1]) : sf_text_layout_native(0, text, lifetime, packets, &position[0], &position[1]);
    if (item == 0xFFFF)
        return item;
    object = sub_80083584(item);
    sub_800834D8();
    sub_800DE5E0(0x801160D8, object);
    flags = r_u8(object + 20);
    w_u8(object + 20, (flags & 0x7F) | 2);
    sub_800835C8((sint32)object);
    w_u16(object + 22, identity);
    w_u8(object + 16, 0xE0);
    w_u8(object + 17, 0xE0);
    w_u8(object + 18, 0xE0);
    return item;
}

sint32 sub_80085EB0(uint16 identity, uint32 text, uint32 lifetime, uint32 packets)
{
    FUNCTION_MARKER(0x80085EB0u, "SCUS_942.40");
    return sf_actor_text_values(identity, text, lifetime, packets, NULL);
}

sint32 sf_actor_text_native(uint16 identity, const char *text, uint32 lifetime, uint32 packets)
{
    return sf_actor_text_values(identity, 0, lifetime, packets, text);
}

static uint32 sf_geometry_packet_values(uint32 object, uint32 input, uint8 flag, const uint32 *native_input)
{
    uint32 allocated = r_u32(0x8012CD38);
    uint32 row;
    uint32 count;
    uint32 index = 0;
    uint32 value;
    uint32 flag_address;
    uint32 owner;
    if ((sint32)allocated >= 30)
        return 0;
    row = 0x8012CD3C + 44 * allocated;
    count = native_input ? native_input[0] : r_u32(input);
    w_u32(row + 8, count);
    count = native_input ? native_input[0] : r_u32(input);
    if ((sint32)count > 0)
    {
        do
        {
            uint32 output = r_u32(row + 28 + 4 * index);
            value = native_input ? native_input[1 + 4 * index] : r_u32(input + 4 + 16 * index);
            w_u16(output, value);
            output = r_u32(row + 28 + 4 * index);
            value = native_input ? native_input[2 + 4 * index] : r_u32(input + 8 + 16 * index);
            w_u16(output + 2, value);
            output = r_u32(row + 28 + 4 * index);
            value = native_input ? native_input[3 + 4 * index] : r_u32(input + 12 + 16 * index);
            ++index;
            w_u16(output + 4, value);
            count = native_input ? native_input[0] : r_u32(input);
        } while ((sint32)index < (sint32)count);
    }
    value = native_input ? native_input[17] : r_u32(input + 68);
    flag_address = r_u32(row + 12);
    w_u16(row + 20, value);
    value = native_input ? native_input[18] : r_u32(input + 72);
    w_u16(row + 22, value);
    value = native_input ? native_input[19] : r_u32(input + 76);
    w_u32(row + 16, row + 20);
    w_u16(row + 24, value);
    w_u8(flag_address, flag);
    w_u16(row + 26, 0);
    value = r_u32(row + 24);
    w_u32(row + 24, value | 0x80000000);
    w_u32(row, 0);
    owner = r_u32(object + 8);
    value = r_u32(owner + 40);
    w_u32(row + 4, value);
    owner = r_u32(object + 8);
    w_u32(owner + 40, row);
    value = r_u32(row + 4);
    if (value)
        w_u32(value, row);
    value = r_u32(0x8012CD38) + 1;
    w_u32(0x8012CD38, value);
    return value;
}

uint32 sub_80087E74(uint32 object, uint32 input, uint8 flag)
{
    FUNCTION_MARKER(0x80087E74, "SCUS_942.40");
    return sf_geometry_packet_values(object, input, flag, NULL);
}

uint32 sf_geometry_packet_guest_native(uint32 object, const uint32 input[20], uint8 flag)
{
    return sf_geometry_packet_values(object, 0, flag, input);
}

uint32 sub_80089440(uint32 unused, uint32 buckets, uint32 bounds)
{
    uint32 first, second, origin, midpoint, centre, lower, upper, threshold;
    uint32 count, offset, result, slot;
    FUNCTION_MARKER(0x80089440, "SCUS_942.40");
    first = r_u32(bounds + 4);
    second = r_u32(bounds + 20);
    origin = r_u32(buckets + 596);
    midpoint = first + second;
    if ((sint32)midpoint < 0)
        midpoint = 0 - (uint32)((sint32)(0 - midpoint) >> 1);
    else
        midpoint = (sint32)midpoint >> 1;
    centre = midpoint - origin;
    first = r_u32(bounds + 4);
    second = r_u32(bounds + 20);
    lower = ((sint32)first < (sint32)second ? first : second) - origin;
    upper = ((sint32)first < (sint32)second ? second : first) - origin;
    if (r_u32(bounds + 76) >= 3)
    {
        threshold = r_u32(buckets + 580);
        if ((sint32)threshold >= 0 && (sint32)upper >= 200 && (sint32)(threshold + 224) >= (sint32)lower)
        {
            offset = 360;
            goto append;
        }
        threshold = r_u32(buckets + 580);
        if ((sint32)upper >= (sint32)(threshold + 200) && (sint32)lower < 225)
        {
            offset = 360;
            goto append;
        }
    }
    if (r_u32(bounds + 76) >= 2)
    {
        if ((sint32)lower < 80)
        {
            if ((sint32)lower < 33 && (sint32)upper >= -48)
            {
                count = r_u32(buckets + 36);
                result = count + 1;
                if ((sint32)count >= 16)
                    return result;
                w_u32(buckets + 36, result);
                slot = buckets + 4 * count;
                w_u32(slot + 40, bounds);
                w_u32(bounds + 64, centre);
            }
            offset = 144;
            goto append;
        }
        if ((sint32)upper >= 80 && (sint32)lower < 201)
        {
            offset = 252;
            goto append;
        }
    }
    result = r_u32(bounds + 76) < 3;
    if (result)
        return (sint32)upper < 224;
    result = (sint32)lower < 417;
    if ((sint32)upper < 224)
        return result;
    if (!result)
        return result;
    offset = 468;
append:
    count = r_u32(buckets + offset);
    result = count + 1;
    if ((sint32)count >= 16)
        return result;
    w_u32(buckets + offset, result);
    result = buckets + 4 * count;
    w_u32(result + offset + 4, bounds);
    w_u32(bounds + 64, centre);
    return result;
}

sint32 sub_8008B7C8(uint32 output, sint16 item, uint8 flag, uint8 flag2)
{
    FUNCTION_MARKER(0x8008B7C8, "SCUS_942.40");
    uint32 category = sub_8008B668(item, flag, flag2);
    uint32 format = r_u32(0x80116154);
    uint32 name = r_u32(0x8010DE20 + (uint32)(sint32)item * 4);
    return sub_800EC924(output, format, name, category);
}

sint32 sub_8008B8B0(uint32 output)
{
    FUNCTION_MARKER(0x8008B8B0, "SCUS_942.40");
    uint32 format = r_u32(0x80116158);
    uint32 name = r_u32(0x8010DE80);
    return sub_800EC924(output, format, name);
}

uint32 sub_8008BEA0(sint16 identity)
{
    sint32 count;
    uint32 index, slot;
    FUNCTION_MARKER(0x8008BEA0, "SCUS_942.40");
    if (identity == -1)
        return 0;
    count = r_s32(0x8011683C);
    if (count <= 0)
        return 0;
    index = 0;
    slot = 0x8012175A;
    do
    {
        if (identity == r_s16(slot))
            return 1;
        ++index;
        slot += 6;
    } while ((sint32)index < count);
    return 0;
}

uint32 sub_8008C358(sint16 identity, sint16 event)
{
    uint32 index, count, slot, result;
    sint32 existing;
    FUNCTION_MARKER(0x8008C358, "SCUS_942.40");
    if (r_u32(0x801169E0))
    {
        for (index = 0; index < 2; ++index)
        {
            if (r_s16(0x80116830 + 2 * index) == -1)
            {
                result = 0x80116830 + 2 * index;
                w_u16(result, identity);
                return result;
            }
        }
        return 4;
    }
    count = r_u32(0x8011683C);
    index = 0;
    while ((sint32)index < (sint32)count)
    {
        existing = r_s16(0x8012175A + 6 * index);
        ++index;
        if (existing == identity)
            return existing;
    }
    count = r_u32(0x8011683C);
    result = count << 1;
    if ((sint32)count < 2)
    {
        slot = 6 * count;
        w_u16(0x8012175C + slot, event);
        w_u16(0x8012175A + slot, identity);
        sub_8008C10C(identity, event, count);
        result = r_u32(0x8011683C) + 1;
        w_u32(0x8011683C, result);
    }
    return result;
}

uint32 sub_8008C464(sint16 identity)
{
    uint32 count, index = 0, item, type, table, types, type_index, result;
    FUNCTION_MARKER(0x8008C464, "SCUS_942.40");
    count = r_u32(0x8011683C);
    if ((sint32)count > 0)
    {
        do
        {
            if (r_s16(0x8012175A + 6 * index) == identity)
            {
                item = r_u16(0x80121758 + 6 * index);
                if (item != 0xFFFF)
                    sub_80086018(item);
                sub_8008BF10(index);
                break;
            }
            count = r_u32(0x8011683C);
            ++index;
        } while ((sint32)index < (sint32)count);
    }
    if (identity == 666)
        type = 666;
    else
    {
        table = r_u32(0x80115CCC);
        type_index = r_u32(table + 76 * (uint32)identity);
        types = r_u32(0x80116B98);
        type = r_u16(types + 20 * type_index);
    }
    result = type << 16;
    if (type - 79 >= 2)
    {
        result = (sint16)type;
        if ((sint16)type != 44)
            return result;
    }
    count = r_u32(0x80116840);
    if ((sint32)count <= 0)
        return result;
    index = 0;
    do
    {
        if (r_s16(0x80121738 + 8 * index) == identity)
            return sub_8008BFEC(index);
        ++index;
        result = (sint32)index < (sint32)count;
    } while (result);
    return result;
}

uint32 sub_8008C5E0(void)
{
    uint32 index = 0, source = 0x8012175A, destination = 0x80116830;
    uint32 result;
    sint32 id;
    FUNCTION_MARKER(0x8008C5E0, "SCUS_942.40");
    if (r_s32(0x8011683C) > 0)
    {
        do
        {
            ++index;
            w_u16(destination, r_u16(source));
            id = r_s16(source);
            source += 6;
            /* four semantic payload words are zero */
            sub_80015364(19, 5, id, id, 0, 0, 0, 0);
            destination += 2;
        } while ((sint32)index < r_s32(0x8011683C));
    }
    result = (sint32)index < 2;
    if (result)
    {
        destination = 0x80116830 + index * 2;
        do
        {
            w_u16(destination, 0xffff);
            ++index;
            result = (sint32)index < 2;
            destination += 2;
        } while (result);
    }
    return result;
}

void sub_8008C6A4(void)
{
    uint32 index;
    sint32 identity;
    FUNCTION_MARKER(0x8008C6A4, "SCUS_942.40");
    for (index = 0; index < 2; ++index)
    {
        identity = r_s16(0x80116830 + 2 * index);
        if (identity == -1)
            break;
        /* four semantic payload words are zero */
        sub_80015364(18, 5, identity, identity, 0, 0, 0, 0);
    }
}

uint32 sub_8008C928(uint32 entity, uint8 flags)
{
    sint16 first, second, identity, event;
    uint32 stride, value, multiplier, delay = 0;
    FUNCTION_MARKER(0x8008C928, "SCUS_942.40");
    sf_decode_inventory_flags_native(flags, &first, &second);
    if (second)
    {
        stride = 32 * second;
        identity = r_s16(entity + 2);
        event = r_s16(0x8010C39C + stride);
        sub_8008C358(identity, event);
        if ((uint32)second - 19 < 2 || second == 16)
            delay = r_u8(0x8010C38E + 32 * second);
        else
        {
            stride = 32 * second;
            multiplier = r_u32(0x8010C390 + stride);
            value = r_u8(0x8010C38D + stride);
            delay = value * ((multiplier & 7) + 1);
        }
    }
    if (first)
    {
        identity = r_s16(entity + 2);
        event = r_s16(0x80116384 + 2 * first);
        sub_8008C358(identity, event);
    }
    identity = r_s16(entity + 2);
    return sub_8008CC68(identity, first, second, delay, 1);
}

uint32 sub_8008CA44(sint16 identity)
{
    FUNCTION_MARKER(0x8008CA44, "SCUS_942.40");
    uint32 index = r_u32(0x8011683C) - 1;
    uint32 cursor, found = 0, result, subject;
    sint32 other;
    while ((sint32)index >= 0)
    {
        if (identity == r_s16(0x8012175A + 6 * index))
        {
            found = 1;
            break;
        }
        --index;
    }
    if (!found)
        return 0;
    index = r_u32(0x8011683C) - 1;
    result = (uint32)identity << 16;
    cursor = 0x8012175A + 6 * index;
    while ((sint32)index >= 0)
    {
        other = r_s16(cursor);
        if (other == identity)
        {
            sub_8008C464(identity);
            subject = r_u32(0x80116AB0);
            result = sub_80015364(25, 3, identity, subject, 0, 0, 0, 0);
        }
        else
        {
            subject = r_u32(0x80116AB0);
            result = sub_80015364(39, 3, subject, other, 0, 0, 0, 0);
        }
        --index;
        cursor -= 6;
    }
    return result;
}

uint32 sub_8008CB5C(sint16 identity)
{
    FUNCTION_MARKER(0x8008CB5C, "SCUS_942.40");
    uint32 table = r_u32(0x80115CCC);
    uint32 object = r_u32(table + 76 * (uint32)identity + 52);
    uint32 flags = r_u8(object);
    uint32 result = flags | 0x20;
    uint32 type_index, types, pointer;
    sint32 owner;
    if (flags & 0x20)
        return result;
    w_u8(object, result);
    sub_8008CA44(identity);
    owner = r_s16(object + 2);
    table = r_u32(0x80115CCC);
    type_index = r_u32(table + 76 * (uint32)owner);
    types = r_u32(0x80116B98);
    pointer = r_u32(types + 20 * type_index + 4);
    result = r_u8(pointer);
    if (!result)
        return result;
    pointer = r_u32(object + 8);
    result = r_u8(pointer + 10) & 8;
    if (!result)
        return 11;
    flags = r_u8(object + 34);
    if (flags != 11)
        return 11;
    sub_800CD1EC(object);
    pointer = r_u32(object + 8);
    return sub_800D8F60(pointer);
}

uint32 sub_8008D634(void)
{
    uint32 index = 0, offset = 0, found;
    sint32 expected, actual;
    FUNCTION_MARKER(0x8008D634, "SCUS_942.40");
    if (r_s32(0x8011683C) <= 0)
        return 0;
    do
    {
        if (r_s16(0x8012175C + offset) == 4)
        {
            found = sub_8002A634(r_s16(0x8012175A + offset), 99);
            expected = r_s16(found + 2);
            actual = r_s16(0x8012175A + offset);
            if (expected != actual)
            {
                sub_80025204(r_s16(0x80116AB0), 34);
                return 1;
            }
        }
        ++index;
        offset += 6;
    } while ((sint32)index < r_s32(0x8011683C));
    return 0;
}

uint32 sub_8008D6E8(uint32 actor)
{
    uint32 table, related, object, flags, source, destination, matrix, model;
    uint32 copy[4];
    sint32 identity, other_identity, position[3];
    FUNCTION_MARKER(0x8008D6E8, "SCUS_942.40");
    identity = r_s16(actor + 2);
    table = r_u32(0x80115CCC);
    related = r_u32(table + 76 * (uint32)identity + 48);
    if (related == 0xFFFFFFFF)
        return related;
    object = sub_8002A634(related, 99);
    other_identity = r_s16(object + 2);
    identity = r_s16(actor + 2);
    if (other_identity == identity)
        return identity;
    flags = r_u32(object) & 0x22;
    if (flags)
        return flags;
    w_u8(object, r_u8(object) | 2);
    source = r_u32(actor + 8);
    source = r_u32(source + 24);
    table = r_u32(0x80115CCC);
    source = r_u32(source + 8);
    destination = table + 76 * (uint32)other_identity;
    copy[0] = r_u32(source);
    copy[1] = r_u32(source + 4);
    copy[2] = r_u32(source + 8);
    copy[3] = r_u32(source + 12);
    w_u32(destination + 4, copy[0]);
    w_u32(destination + 8, copy[1]);
    w_u32(destination + 12, copy[2]);
    w_u32(destination + 16, copy[3]);
    copy[0] = r_u32(source + 16);
    copy[1] = r_u32(source + 20);
    copy[2] = r_u32(source + 24);
    copy[3] = r_u32(source + 28);
    w_u32(destination + 20, copy[0]);
    w_u32(destination + 24, copy[1]);
    w_u32(destination + 28, copy[2]);
    w_u32(destination + 32, copy[3]);
    other_identity = r_s16(object + 2);
    table = r_u32(0x80115CCC);
    destination = table + 76 * (uint32)other_identity;
    matrix = destination + 4;
    w_u16(destination + 4, 0);
    w_u16(destination + 16, 0);
    w_u16(destination + 12, 0);
    w_u16(destination + 14, 0);
    sub_800EA514(matrix, matrix);
    source = r_u32(actor + 12);
    flags = r_u32(source + 300);
    w_u32(destination + 28, 0 - (flags + 40));
    model = r_u32(object + 8);
    w_u32(model + 12, matrix);
    position[0] = r_s32(destination + 24);
    position[1] = 0 - r_u32(destination + 28);
    position[2] = r_s32(destination + 32);
    model = r_u32(object + 8);
    sf_model_translation_native(r_u32(model + 12), 0, position);
    model = r_u32(object + 8);
    w_u8(model + 8, r_u8(model + 8) & 0xF7);
    identity = r_s16(object + 2);
    return sub_80015364(6, 5, identity, identity, 0, 0, 0, 0);
}

uint32 sub_80090490(void)
{
    uint32 actor, table, record, mode, flags, index = 0, offset = 0, type_index, types;
    sint32 identity, type;
    FUNCTION_MARKER(0x80090490, "SCUS_942.40");
    actor = r_u32(0x80116B9C);
    identity = r_s16(actor + 2);
    if (identity == r_s32(0x80116AB0))
        mode = r_u32(0x80115FB8);
    else
    {
        table = r_u32(0x80115CCC);
        record = table + 76 * (uint32)identity;
        mode = r_u8(record + 36);
        if (!mode)
        {
            flags = r_u32(record + 36) & 0x3000;
            mode = flags == 0x1000 ? 19 : (flags == 0x2000 ? 20 : 0);
        }
    }
    if (r_s32(0x8011683C) <= 0)
        return 0;
    do
    {
        if (r_s16(0x8012175C + offset) == 3)
        {
            identity = r_s16(0x8012175A + offset);
            type = 666;
            if (identity != 666)
            {
                table = r_u32(0x80115CCC);
                type_index = r_u32(table + 76 * (uint32)identity);
                types = r_u32(0x80116B98);
                type = r_s16(types + 20 * type_index);
            }
            if ((mode == 25 && type == 92) || (mode == 24 && type == 88))
            {
                sub_80025204(r_s16(0x80116AB0), 34);
                return 1;
            }
        }
        ++index;
        offset += 6;
    } while ((sint32)index < r_s32(0x8011683C));
    return 0;
}

uint32 sub_80090CDC(uint32 event)
{
    uint32 actor, source, position[4], sound = 42, level, result;
    FUNCTION_MARKER(0x80090CDC, "SCUS_942.40");
    actor = r_u32(0x80116B9C);
    source = r_u32(actor + 12);
    position[0] = r_u32(source);
    position[1] = r_u32(source + 4);
    position[2] = r_u32(source + 8);
    position[3] = r_u32(source + 12);
    if (event != 36)
    {
        level = r_u16(0x80130C88);
        if (level - 5 < 2 || level - 7 < 2)
            sound = 43;
    }
    result = sf_sound_play_position_native(2, sound, 0, position);
    return sub_80016834(0x8008CF34, 8, 0, result);
}

uint32 sub_80091C14(uint32 actor)
{
    uint32 node, position[3], state, model, result;
    FUNCTION_MARKER(0x80091C14, "SCUS_942.40");
    node = r_u32(r_u32(actor + 8) + 12);
    position[0] = r_u32(node + 20);
    node = r_u32(r_u32(actor + 8) + 12);
    position[1] = r_u32(node + 24);
    node = r_u32(r_u32(actor + 8) + 12);
    position[2] = r_u32(node + 28);
    position[1] = 0 - position[1];
    sf_effect_colour_native(-1, position, 5120, 0x203C5A14, 100, 0, 100);
    sub_8003CE88();
    sub_8008C464(r_s16(actor + 2));
    state = r_u32(actor + 24);
    if (r_s16(state + 8) > 0)
        w_u16(state + 8, 0);
    model = r_u32(actor + 8);
    result = r_u8(model + 10) & 8;
    if (result)
        return sub_800D8F60(model);
    return result;
}

uint32 sub_800932DC(void)
{
    uint32 index, value, mode, inventory, first, second, packed, colour, volume;
    uint32 xor_checksum = 0, sum_checksum = 0;
    FUNCTION_MARKER(0x800932DC, "SCUS_942.40");
    for (index = 0; index < 62; ++index)
    {
        value = r_u32(0x801217B8 + 4 * index);
        sum_checksum += value;
        xor_checksum ^= value;
    }
    if (r_u32(0x801218B0) != xor_checksum)
        return 0;
    if (r_u32(0x801218B4) != sum_checksum)
        return 0;
    mode = r_u8(0x801217BD);
    inventory = r_u32(0x801217CC);
    w_u32(0x801218C0, mode);
    w_u32(0x801218C4, inventory);
    for (index = 0; index < 25; ++index)
    {
        value = r_u32(0x801217D0 + 4 * index);
        w_u32(0x801218CC + 4 * index, value);
    }
    first = r_u16(0x801217B8);
    second = r_u16(0x801217BA);
    w_u16(0x80121974, first);
    w_u16(0x80121976, second);
    for (index = 0; index < 8; ++index)
    {
        value = r_u8(0x801217C3 + index);
        w_u32(0x8010BAF4 + 4 * index, value);
    }
    sub_80039708((r_u32(0x801217BC) >> 17) & 1);
    colour = r_u8(0x801217BF) & 63;
    volume = r_u8(0x801217C0);
    w_u32(0x800D37F4, (colour << 16) + (colour << 8) + colour);
    sub_8006B824(0, volume);
    sub_8006B824(1, r_u8(0x801217C1));
    sub_8006B824(2, r_u8(0x801217C2));
    sub_8006B7EC((r_u32(0x801217BC) >> 23) & 1);
    packed = r_u32(0x801217BC);
    first = r_u16(0x80121834);
    second = r_u16(0x80121836);
    w_u8(0x801168D0, (packed >> 30) & 1);
    w_u16(0x8011658C, first);
    w_u16(0x8011658E, second);
    sub_800924D0();
    sub_80014D24(r_u8(0x801217BC));
    value = r_u32(0x80121838);
    w_u32(0x801163B4, value);
    return 1;
}

uint32 sub_800BF108(uint32 object)
{
    FUNCTION_MARKER(0x800BF108, "SCUS_942.40");
    for (uint32 slot = 0; slot < 6; ++slot)
    {
        uint32 value = r_u32(0x8012FBF0 + slot * 4);
        if (value == object)
        {
            w_u32(0x8012FBF0 + slot * 4, 0);
            return value;
        }
    }
    return 0;
}

uint32 sub_800BF9E4(uint32 resource)
{
    FUNCTION_MARKER(0x800BF9E4, "SCUS_942.40");
    sub_800C2AA8(resource);
    sub_800FDB94(r_s16(resource + 8));
    uint32 bank = r_u32(resource + 8);
    uint32 offset = bank << 2;
    w_u32(0x801311B0 + offset, 0);
    return offset;
}

uint32 sub_800BFA30(uint32 object)
{
    FUNCTION_MARKER(0x800BFA30, "SCUS_942.40");
    uint32 index = 0;
    uint32 value = r_u32(0x8012FF98);
    while (value != object && index < 6)
    {
        ++index;
        // the original also reads slot six before reporting no match
        value = r_u32(0x8012FF98 + index * 4);
    }
    if (index == 6)
        return 6;
    uint32 slot = 0x8012FF98 + index * 4;
    uint32 descriptor = r_u32(slot);
    if (!r_s16(descriptor + 4))
    {
        sub_800F7494(r_s16(descriptor + 12));
        sub_800F2750(r_s16(r_u32(slot) + 12));
    }
    else
    {
        sint32 count = r_s16(descriptor + 6);
        sint32 track = 0;
        while (track < count)
        {
            sub_800F74BC(r_s16(r_u32(slot) + 12), track);
            sub_800F2C64(r_s16(r_u32(slot) + 12), track, 0);
            ++track;
            count = r_s16(r_u32(slot) + 6);
        }
        sub_800F2774(r_s16(r_u32(0x8012FF98 + index * 4) + 12));
    }
    while (index < 5)
    {
        uint32 next = r_u32(0x8012FF98 + (index + 1) * 4);
        w_u32(0x8012FF98 + index * 4, next);
        ++index;
    }
    uint32 offset = index * 4;
    w_u32(0x8012FF98 + offset, 0);
    return offset;
}

void sub_800C0D4C(void)
{
    FUNCTION_MARKER(0x800C0D4C, "SCUS_942.40");
    uint32 records = r_u32(0x801163C4);
    if (!records)
        return;
    sint16 index = r_s16(0x801163CC);
    uint32 row = records + index * 24;
    uint8 volume = r_u8(row + 9);
    sint16 pan = r_s16(row + 10);
    sub_800C5D58(volume, pan);
    index = r_s16(0x801163CC);
    records = r_u32(0x801163C4);
    row = records + index * 24;
    volume = r_u8(row + 9);
    pan = r_s16(row + 10);
    uint8 bus = r_u8(row + 18);
    sint16 left, right;
    sf_audio_mix_native(volume, pan, &left, &right, bus);
    index = r_s16(0x801163CC);
    records = r_u32(0x801163C4);
    row = records + index * 24;
    uint8 sequence = r_u8(row + 3);
    sint32 selected = sub_800C302C(sequence);
    if (selected != -1)
    {
        uint32 slot = 0x8012FF98 + selected * 4;
        sint32 count = r_s16(r_u32(slot) + 6);
        for (sint32 track = 0; track < count; ++track)
        {
            index = r_s16(0x801163CC);
            records = r_u32(0x801163C4);
            sequence = r_u8(records + index * 24 + 3);
            sub_800F7AFC(sequence, track, left, right);
            count = r_s16(r_u32(slot) + 6);
        }
    }
    sub_800C0A78(!left && !right);
}

uint32 sub_800C46F0(sint16 kind, uint32 owner, sint16 index)
{
    FUNCTION_MARKER(0x800C46F0, "SCUS_942.40");
    uint32 task = r_u32(0x801163F0);
    if (!task)
    {
        w_u32(0x801163F0, 0x80135E20);
        w_u32(0x80135E38, 0);
        w_u16(0x80135E20, kind);
        w_u16(0x80135E22, index);
        w_u32(0x80135E24, owner);
        return 0x80135E20;
    }
    if (r_s16(task + 2) == index && r_s16(task) == kind && r_u32(task + 4) == owner)
        return task;
    if (r_u32(task + 24))
    {
        do
        {
            task = r_u32(task + 24);
            if (task && r_s16(task + 2) == index && r_s16(task) == kind && r_u32(task + 4) == owner)
                return task;
        } while (r_u32(task + 24));
    }
    uint32 allocated = sub_800C4910();
    w_u32(task + 24, allocated);
    if (allocated)
    {
        w_u32(allocated + 24, 0);
        uint32 next = r_u32(task + 24);
        w_u16(next, kind);
        next = r_u32(task + 24);
        w_u16(next + 2, index);
        next = r_u32(task + 24);
        w_u32(next + 4, owner);
    }
    return r_u32(task + 24);
}

void sub_800C4AC4(void)
{
    FUNCTION_MARKER(0x800C4AC4, "SCUS_942.40");
    uint32 task = r_u32(0x801163F0);
    while (task)
    {
        uint16 kind = r_u16(task);
        if (kind == 12 || kind == 13)
            task = sub_800C4978(task);
        else
            task = r_u32(task + 24);
    }
}

static uint32 sf_native_colour_script_add(uint32 first, uint32 second, uint32 site)
{
    uint32 result = first + second;
    if ((~(first ^ second) & (first ^ result)) & 0x80000000u)
        xport_mips_overflow_exception(site);
    return result;
}

static uint32 sf_native_colour_script_subtract(uint32 first, uint32 second, uint32 site)
{
    uint32 result = first - second;
    if (((first ^ second) & (first ^ result)) & 0x80000000u)
        xport_mips_overflow_exception(site);
    return result;
}

void sub_800C67CC(uint32 object, sint32 identity, uint32 palette_base, sint32 colour_sum)
{
    uint32 table, entry, remaining = 16, tag, block, offset, cursor, word, mode;
    uint32 base = palette_base, accumulator = (uint32)colour_sum;
    uint32 colour, value, packed, address, component, count, target, selected;
    FUNCTION_MARKER(0x800C67CC, "SCUS_942.40");
    entry = r_u32(object + 128);
    if (!entry)
        return;
next_entry:
    tag = r_u16(entry);
    if (!remaining || tag == 65535)
        return;
    entry += 4;
    remaining -= 1;
    if ((tag & 4095) != (uint32)identity || !(tag & 0x8000))
        goto next_entry;
    w_u16(entry - 4, 4095);
next_block:
    table = r_u32(object + 128);
    offset = r_u16(entry - 2);
    block = table + offset;
    cursor = r_u32(block + 8);
    if (!cursor)
    {
        cursor = block + 16;
        do
        {
            word = r_u32(cursor);
            cursor += 4;
        } while (word != 0xFF00C001);
        cursor = sf_native_colour_script_add(cursor, 0 - 4, 0x800C6888);
        w_u32(block + 8, cursor);
    }
    mode = r_u32(block + 12);
    word = r_u32(cursor);
    w_u32(block + 4, word & 255);
    cursor += 4;
next_command:
    word = r_u32(cursor);
    if ((sint32)word >= 0)
    {
        address = sf_native_colour_script_add((word >> 24) << 3, base, 0x800C68BC);
        colour = r_u16(address + 6);
        component = (uint32)(sint32)(sint8)(word >> 16);
        value = (colour >> 7) & 248;
        value = (sint32)mode < 0 ? value - component : value + component;
        if (value & 256)
            goto advance_command;
        packed = ((value + 4) >> 3) << 10;
        component = (uint32)(sint32)(sint8)(word >> 8);
        value = (colour >> 2) & 248;
        value = (sint32)mode < 0 ? value - component : value + component;
        accumulator = sf_native_colour_script_add(accumulator, value, 0x800C6924);
        if (value & 256)
            goto advance_command;
        packed |= ((value + 4) >> 3) << 5;
        component = (uint32)(sint32)(sint8)word;
        value = (colour << 3) & 248;
        value = (sint32)mode < 0 ? value - component : value + component;
        if (!(value & 256))
            w_u16(address + 6, (uint16)(packed | ((value + 4) >> 3)));
    advance_command:
        cursor += 4;
        goto next_command;
    }
    if (word & 0xFF00)
    {
        if (!(word & 0xA800))
        {
            xport_mips_break(0x80u);
            goto select_object;
        }
        count = sf_native_colour_script_add(r_u32(block + 4), 0 - 1, 0x800C69A4);
        if (word & 0x800)
        {
            mode = r_u32(block + 12);
            if ((sint32)mode >= 0)
            {
                mode = 0 - mode;
                w_u32(block + 12, mode);
                count += 1;
            }
        }
        mode = r_u32(block + 12);
        if ((sint32)mode <= 0)
        {
            if ((sint32)count < 0)
                return;
            cursor = sf_native_colour_script_add(cursor, 0 - 4, 0x800C69DC);
            target = count | 0xFF00C000;
            for (;;)
            {
                word = r_u32(cursor) & 0xFFFFDFFF;
                value = sf_native_colour_script_subtract(word, target, 0x800C6A00);
                cursor = sf_native_colour_script_add(cursor, 0 - 4, 0x800C6A08);
                if (!value)
                    break;
            }
            cursor = sf_native_colour_script_add(cursor, 4, 0x800C6A0C);
        }
        w_u32(block + 8, cursor);
        goto next_block;
    }
select_object:
    selected = word & 255;
    if (selected == 255)
        goto next_entry;
    address = sf_native_colour_script_add(object + 4, selected << 2, 0x800C6A40);
    address = r_u32(address);
    base = r_u32(address + 36);
    base = sf_native_colour_script_add(base, address, 0x800C6A54);
    cursor += 4;
    goto next_command;
}

static uint32 sf_palette_adjust_subtract(uint32 first, uint32 second, uint32 site)
{
    uint32 result = first - second;
    if (((first ^ second) & (first ^ result)) & 0x80000000)
        xport_mips_overflow_exception(site);
    return result;
}

uint32 sub_800C6AC0(uint32 object, sint32 identity, uint32 add, uint32 palette_base)
{
    FUNCTION_MARKER(0x800C6AC0, "SCUS_942.40");
    uint32 table, entry, script, word, selected, target, offset;
    uint16 colour;
    sint32 blue, green, red, delta_blue, delta_green, delta_red;
    if (identity <= 0 || object == 0xFFFFFFFF)
        return 1;
    table = r_u32(object + 128);
    entry = table;
    for (uint32 remaining = 16; remaining; --remaining)
    {
        uint32 candidate = (uint32)r_s16(entry);
        uint32 difference = sf_palette_adjust_subtract(candidate, (uint32)identity, 0x800C6B28);
        entry += 4;
        if (difference)
            continue;
        offset = r_u16(entry - 2);
        script = sf_polygon_checked_add(table, offset, 0x800C6B44);
        while (1)
        {
            word = r_u32(script);
            if ((sint32)word < 0)
            {
                selected = word & 255;
                if (selected == 255)
                    return 0;
                target = sf_polygon_checked_add(object + 4, selected << 2, 0x800C6C6C);
                target = r_u32(target);
                offset = r_u32(target + 36);
                palette_base = sf_polygon_checked_add(offset, target, 0x800C6C80);
            }
            else
            {
                target = sf_polygon_checked_add((word >> 24) << 3, palette_base, 0x800C6B60);
                colour = r_u16(target + 6);
                word &= 0xFFFFFF;
                blue = (colour >> 10) & 31;
                green = (colour >> 5) & 31;
                red = colour & 31;
                delta_blue = (word >> 19) & 31;
                delta_green = (word >> 11) & 31;
                delta_red = (word >> 3) & 31;
                if (add)
                {
                    blue += delta_blue;
                    if (blue >= 32)
                        blue = 31;
                    green += delta_green;
                    if (green >= 32)
                        green = 31;
                    red += delta_red;
                    if (red >= 32)
                        red = 31;
                }
                else
                {
                    blue -= delta_blue;
                    if (blue < 0)
                        blue = 0;
                    green -= delta_green;
                    if (green < 0)
                        green = 0;
                    red -= delta_red;
                    if (red < 0)
                        red = 0;
                }
                w_u16(target + 6, (blue << 10) | (green << 5) | red);
            }
            script += 4;
        }
    }
    return 1;
}

void sub_800C83C4(void)
{
    uint32 node;
    FUNCTION_MARKER(0x800C83C4, "SCUS_942.40");
    node = r_u32(0x8011647C);
    while (node)
    {
        uint32 animation = r_u32(node), period, timer, index, frame, destination;
        sint32 x, y, updated, count;
        PSX_RECT rectangle;
        rectangle.w = r_u8(animation + 8);
        rectangle.h = r_u8(animation + 9);
        period = r_u8(animation + 5);
        if (!period)
            return;
        frame = r_u32(animation + 12);
        timer = r_u32(0x80116488);
        if ((sint32)timer < (sint32)(frame + period))
            return;
        index = r_u16(animation + 6);
        w_u32(animation + 12, timer);
        frame = r_u32(animation + 20) + 4 * (uint32)(sint16)index;
        w_u16(animation + 6, index + 1);
        rectangle.x = r_u16(frame);
        rectangle.y = r_u16(frame + 2);
        destination = r_u32(animation + 16);
        x = r_s16(destination);
        y = r_s16(destination + 2);
        MoveImage(&rectangle, x, y);
        updated = r_s16(animation + 6);
        count = r_u8(animation + 4);
        if (updated == count)
            w_u16(animation + 6, 0);
        node = r_u32(node + 8);
    }
}

uint32 sub_800CCABC(void)
{
    FUNCTION_MARKER(0x800CCABC, "SCUS_942.40");
    uint16 flags = r_u16(0x8012D69E);
    w_u8(0x8011646E, 0);
    w_u32(0x8011647C, 0);
    w_u32(0x8012D734, 0);
    w_u32(0x80116464, 0);
    w_u32(0x80116478, 0);
    w_u32(0x80116470, 0);
    w_u16(0x8012D69E, flags & 0xFF2E);
    uint32 view = 0x8012D698;
    for (uint32 index = 0; index < 3; ++index)
    {
        sub_800CDAF0(view);
        view += 244;
    }
    return sub_800CA750();
}

static sint32 sf_transform_quad_values(uint32 matrix, uint32 texture, uint32 axis, const uint32 *native_axis)
{
    uint32 position[3];
    position[0] = r_u32(matrix + 20);
    uint32 y = r_u32(matrix + 24);
    position[2] = r_u32(matrix + 28);
    position[1] = 0 - y;
    uint32 normal[3];
    normal[0] = 0 - (uint32)r_s16(matrix + 4);
    normal[1] = r_s16(matrix + 10);
    normal[2] = 0 - (uint32)r_s16(matrix + 16);
    return native_axis ? sf_facing_quad_vectors_native(position, native_axis, normal, texture, 666) : sf_facing_quad_native(position, axis, normal, texture, 666);
}

sint32 sub_800CD15C(uint32 matrix, uint32 texture, uint32 axis)
{
    FUNCTION_MARKER(0x800CD15C, "SCUS_942.40");
    return sf_transform_quad_values(matrix, texture, axis, NULL);
}

sint32 sf_transform_quad_native(uint32 transform, uint32 texture, const uint32 vector[3])
{
    return sf_transform_quad_values(transform, texture, 0, vector);
}

uint32 sub_800CD734(uint32 object)
{
    FUNCTION_MARKER(0x800CD734, "SCUS_942.40");
    if (r_u32(object))
        return 0;
    if (!r_u32(object + 8))
        return 0;
    uint32 node = sub_800DE5E0(0x80116464, object);
    w_u32(object, node);
    return 1;
}

uint32 sub_800CDB80(void)
{
    FUNCTION_MARKER(0x800CDB80, "SCUS_942.40");
    uint32 count = 2 * r_u16(0x8011644C);
    uint32 descriptor = 0x8013D560;
    for (uint32 index = 0; index < count; ++index)
    {
        w_u32(descriptor, 0);
        descriptor += 20;
    }
    return 0;
}

void sub_800CDD04(uint32 object)
{
    FUNCTION_MARKER(0x800CDD04, "SCUS_942.40");
    // original sha256: 63a12862690bb54963110fa962fd97298b49cd63bce2fcaf30648449758f189c
    uint32 state = r_u32(object + 24);
    uint32 period = r_u8(state + 1);
    if (!period)
        return;

    uint32 last_frame = r_u32(state + 4);
    uint32 frame = r_u32(0x80116488);
    if ((sint32)frame < (sint32)(last_frame + period))
        return;

    w_u32(state + 4, frame);
    uint32 metadata = r_u32(object + 16);
    uint32 old_index = r_u16(state + 2);
    uint32 geometry = r_u32(metadata + 32);
    w_u16(state + 2, old_index + 1);
    uint32 frames = r_u32(state + 8);
    uint32 pair = frames + ((uint32)(sint32)(sint16)old_index << 2);
    uint32 x = (uint32)(sint32)r_s16(pair);
    uint32 y = (uint32)(sint32)r_s16(pair + 2);
    uint32 material = (uint32)(sint32)r_s16(geometry + 0x26);
    uint32 doubled_x = x << 1;
    uint32 upper_y = (y + 31) << 8;
    uint32 lower_y = y << 8;

    w_u32(geometry + 0x28, upper_y + doubled_x + 31);
    uint32 first_material = (uint32)(sint32)r_s16(geometry + 0x22);
    w_u32(geometry + 0x44, lower_y + doubled_x);
    uint32 second_material = (uint32)(sint32)r_s16(geometry + 0x3E);
    w_u32(geometry + 0x24, (material << 16) + lower_y + doubled_x);
    w_u32(geometry + 0x20, (first_material << 16) + upper_y + doubled_x);
    uint32 third_material = (uint32)(sint32)r_s16(geometry + 0x42);
    w_u32(geometry + 0x3C, (second_material << 16) + lower_y + doubled_x + 31);
    w_u32(geometry + 0x40, (third_material << 16) + upper_y + doubled_x + 31);

    sint32 index = r_s16(state + 2);
    uint32 count = r_u8(state);
    if (index == (sint32)count)
        w_u16(state + 2, 0);
}

static uint32 sf_render_planar_distance_core(uint32 first, const sint32 *native_first, uint32 second)
{
    uint32 first_x = native_first ? (uint32)native_first[0] : r_u32(first);
    uint32 second_x = r_u32(second);
    uint32 x = first_x - second_x;
    if ((sint32)x < 0)
        x = second_x - first_x;
    uint32 first_z = native_first ? (uint32)native_first[2] : r_u32(first + 8);
    uint32 second_z = r_u32(second + 8);
    uint32 z = first_z - second_z;
    if ((sint32)z < 0)
        z = second_z - first_z;
    uint32 sum = x + z;
    uint32 difference = x - z;
    sint32 half = (sint32)sum >> 1;
    sint32 quarter = (sint32)sum >> 2;
    if ((sint32)difference < 0)
        difference = z - x;
    if ((sint32)difference < half)
        sum -= quarter;
    else if ((sint32)((uint32)half + (uint32)quarter) >= (sint32)difference)
        sum -= (sint32)sum >> 3;
    return sum;
}

uint32 sub_800CDE04(uint32 first, uint32 second)
{
    FUNCTION_MARKER(0x800CDE04, "SCUS_942.40");
    return sf_render_planar_distance_core(first, NULL, second);
}

uint32 sf_render_planar_distance_native_guest(const sint32 first[3], uint32 second)
{
    return sf_render_planar_distance_core(0, first, second);
}

sint32 sub_800CFA20(uint32 object)
{
    FUNCTION_MARKER(0x800CFA20, "SCUS_942.40");
    // original sha256: b00ab5e9c61a0b8d05b131a5ef05b7badd764675de4873d49ec25a5829ca5ae2
    uint32 region = sub_800CF98C(object);
    if (!region || !r_u32(region))
        return -1;
    uint32 metadata = r_u32(region + 16);
    uint32 data = r_u32(metadata + 32);
    return r_s16(data + 2);
}

uint32 sub_800CFC9C(uint32 model, sint32 mode)
{
    uint32 allocation, flags, value, index;
    FUNCTION_MARKER(0x800CFC9C, "SCUS_942.40");
    allocation = (uint32)sub_800CB118(40000);
    if (!allocation)
        sub_800DDC34(1, 0, 0x800138D0, 262);
    if (mode >= 2)
        sub_800DDC34(1, 0, 0x800138D0, 263);
    flags = r_u16(model + 6);
    w_u16(model + 6, (uint16)(flags | 16));
    value = r_u32(0x80116544 + 4 * (uint32)mode);
    w_u32(0x80116B28, value);
    for (index = 0; index < 5; ++index)
    {
        w_u32(0x8012DFE4 + 68 * index, allocation);
        allocation += 8000;
        w_u32(0x8012DFDC + 68 * index, 0);
        w_u32(0x8012E018 + 68 * index, 0);
    }
    w_u32(0x80116538, 0);
    return 0;
}

uint32 sub_800CFD84(uint32 model)
{
    uint16 flags;
    FUNCTION_MARKER(0x800CFD84, "SCUS_942.40");
    flags = r_u16(model + 6) & 0xFFEF;
    w_u16(model + 6, flags);
    return sf_graphics_buffer_commit_native(flags);
}

uint32 sub_800D0E94(uint32 angle, uint32 target)
{
    FUNCTION_MARKER(0x800D0E94, "SCUS_942.40");
    // original sha256: 432b41d2fbd190504f8bd0dc8d87654052701227920ed55ccca74453ecafa1cb
    uint32 difference = angle - target;
    uint32 reverse = target - angle;
    sint32 magnitude = (sint32)difference < 0 ? (sint32)reverse : (sint32)difference;
    if (magnitude >= 2049)
    {
        if ((sint32)angle < 0)
            target -= 4096;
        else
            angle -= 4096;
        reverse = target - angle;
    }
    angle += (uint32)((sint32)reverse >> 2);
    if ((sint32)angle < -2048)
        angle += 4096;
    if ((sint32)angle >= 2049)
        angle -= 4096;
    return angle;
}

static uint32 sf_part_light_world_values(uint32 owner, sint32 index, uint32 output, uint32 point, uint32 *native_output, const uint32 *native_point)
{
    // original sha256: d24b076cb77d492710a158c1affb83fbb48b98d7fca2a82d084f41c25fa806b8
    uint32 winner = 0;
    if (index >= 0 && index < 15)
    {
        {
            if (native_output)
                native_output[3] = 255;
            else
                w_u32(output + 12, 255);
        }
        if (native_output)
        {
            GsF_LIGHT light;
            memcpy(&light, native_output, sizeof(light));
            sf_set_flat_light_native(2, &light);
        }
        else
            sub_800E95D4(2, output);
        sub_800C6F44(0x8010E1EC);
        uint32 metadata = r_u32(owner + 16);
        uint32 model = r_u32(metadata + 32);
        uint32 x = (native_point ? native_point[0] : r_u32(point));
        uint32 y = (native_point ? native_point[1] : r_u32(point + 4));
        sf_gte_write_data(1, (native_point ? native_point[2] : r_u32(point + 8)));
        if (y == 0x80000000)
            xport_mips_overflow_exception(0x800D2E74);
        sf_gte_write_data(0, (x & 0xFFFF) | ((0 - y) << 16));
        sf_gte_execute(0x180001);
        uint32 reference = sf_gte_read_data(14);
        uint32 colour = xport_gte_read_control(17) & 0xFFFF;
        for (uint32 control = 13; control <= 20; ++control)
            xport_gte_write_control(control, control == 17 ? colour : 0);
        uint32 section_base = model + 36;
        uint32 offset = r_u32(model + 8) << 2;
        sint64 section_sum = (sint64)(sint32)section_base + (sint32)offset;
        if (section_sum < (-2147483647 - 1) || section_sum > 2147483647)
            xport_mips_overflow_exception(0x800D2ED4);
        uint32 section = (uint32)section_sum;
        uint32 table = r_u32(owner + 24);
        (void)r_u32(model + 4);
        while (index)
        {
            uint32 next = r_u32(section);
            table += 4;
            --index;
            section += next;
        }
        sub_800C6F44(r_u32(table));
        uint32 normals = r_u32(section + 52);
        uint32 vertices = section + 68;
        if (normals)
        {
            uint32 projected = r_u32(section + 8);
            uint32 normal_start = vertices;
            do
            {
                --projected;
                normal_start += 24;
            } while (projected);
            uint32 normal = normal_start;
            sint32 count = r_s16(section + 52);
            sf_gte_write_data(6, 0x34FFFFFF);
            sf_gte_write_data(8, 0);
            sint32 best = 32767;
            do
            {
                sf_gte_write_data(0, r_u32(normal));
                sf_gte_write_data(1, r_u32(normal + 4));
                sf_gte_execute(0xE80413);
                uint32 intensity = sf_gte_read_data(22) & 0xFF;
                if (count == (-2147483647 - 1))
                    xport_mips_overflow_exception(0x800D2F7C);
                --count;
                if (intensity)
                {
                    sint64 difference = (sint64)(sint32)normal - (sint32)normal_start;
                    if (difference < (-2147483647 - 1) || difference > 2147483647)
                        xport_mips_overflow_exception(0x800D2F80);
                    sint64 address = difference + (sint32)vertices;
                    if (address < (-2147483647 - 1) || address > 2147483647)
                        xport_mips_overflow_exception(0x800D2F84);
                    uint32 vertex = (uint32)address;
                    sf_gte_write_data(0, r_u32(vertex));
                    sf_gte_write_data(1, r_u32(vertex + 4));
                    sf_gte_execute(0x180001);
                    uint32 screen = sf_gte_read_data(14);
                    sint32 dx = (sint16)screen - (sint16)reference;
                    sint32 dy = (sint32)screen >> 16;
                    dy -= (sint32)reference >> 16;
                    if (dx < 0)
                        dx = -dx;
                    if (dy < 0)
                        dy = -dy;
                    sint32 distance = dx + dy;
                    if (distance <= best)
                    {
                        winner = normal;
                        best = distance;
                    }
                }
                normal += 8;
            } while (count);
        }
    }
    sub_800E95D4(2, 0x800D2BD4);
    return winner;
}

uint32 sub_800D2DD4(uint32 owner, sint32 index, uint32 output, uint32 point)
{
    FUNCTION_MARKER(0x800D2DD4, "SCUS_942.40");
    return sf_part_light_world_values(owner, index, output, point, NULL, NULL);
}

uint32 sf_part_light_world_native(uint32 owner, sint32 index, uint32 output[4], uint32 point, const uint32 native_point[3])
{
    return sf_part_light_world_values(owner, index, 0, point, output, native_point);
}

void sub_800D37FC(uint32 matrix, uint32 base_matrix)
{
    uint32 rotation[5], translated[3], offsets[3];
    uint32 first[3], second[3], final[3], xy, z, index;
    sint64 sum;
    FUNCTION_MARKER(0x800D37FC, "SCUS_942.40");
    for (index = 0; index < 5; ++index)
        rotation[index] = r_u32(base_matrix + 4 * index);
    for (index = 0; index < 5; ++index)
        xport_gte_write_control(index, rotation[index]);
    sf_gte_write_data(9, r_u32(matrix + 20));
    sf_gte_write_data(10, r_u32(matrix + 24));
    sf_gte_write_data(11, r_u32(matrix + 28));
    sf_gte_execute(0x49E012);
    translated[0] = sf_gte_read_data(25);
    translated[1] = sf_gte_read_data(26);
    translated[2] = sf_gte_read_data(27);
    xy = r_u16(matrix);
    xy |= r_u32(matrix + 4) & 0xFFFF0000;
    z = r_u32(matrix + 12);
    sf_gte_write_data(0, xy);
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);
    xy = r_u16(matrix + 2);
    xy |= r_u32(matrix + 8) << 16;
    z = r_s16(matrix + 14);
    first[0] = sf_gte_read_data(9);
    first[1] = sf_gte_read_data(10);
    first[2] = sf_gte_read_data(11);
    sf_gte_write_data(0, xy);
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);
    xy = r_u16(matrix + 4);
    xy |= r_u32(matrix + 8) & 0xFFFF0000;
    z = r_u32(matrix + 16);
    second[0] = sf_gte_read_data(9);
    second[1] = sf_gte_read_data(10);
    second[2] = sf_gte_read_data(11);
    sf_gte_write_data(0, xy);
    sf_gte_write_data(1, z);
    sf_gte_execute(0x486012);
    rotation[0] = (second[0] << 16) | (first[0] & 0xFFFF);
    rotation[3] = (second[2] << 16) | (first[2] & 0xFFFF);
    final[0] = sf_gte_read_data(9);
    final[1] = sf_gte_read_data(10);
    rotation[1] = (first[1] << 16) | (final[0] & 0xFFFF);
    rotation[2] = (final[1] << 16) | (second[1] & 0xFFFF);
    final[2] = sf_gte_read_data(11);
    rotation[4] = final[2];
    for (index = 0; index < 3; ++index)
        offsets[index] = r_u32(base_matrix + 20 + 4 * index);
    for (index = 0; index < 3; ++index)
    {
        sum = (sint64)(sint32)translated[index] + (sint32)offsets[index];
        if (sum < -2147483648LL || sum > 2147483647LL)
            xport_mips_overflow_exception(0x800D3968 + 4 * index);
        translated[index] = sum;
    }
    for (index = 0; index < 5; ++index)
        xport_gte_write_control(index, rotation[index]);
    for (index = 0; index < 3; ++index)
        xport_gte_write_control(5 + index, translated[index]);
}

static sint32 sf_point_light_difference(uint32 left, uint32 right, uint32 site)
{
    sint64 difference = (sint64)(sint32)left - (sint32)right;
    if (difference < -2147483648LL || difference > 2147483647LL)
        xport_mips_overflow_exception(site);
    return difference;
}

uint32 sub_800D3B8C(uint32 packed_color, uint32 packed_xy, sint32 depth, uint32 falloff, sint32 intensity, sint32 threshold, uint32 light_mask, uint32 channel_mask)
{
    uint32 shift, distance_depth, increment;
    sint32 horizontal, vertical, brightness;
    FUNCTION_MARKER(0x800D3B8C, "SCUS_942.40");
    if ((sint32)packed_color < 0)
        return packed_color;
    if (depth >= 256)
    {
        horizontal = (sint32)packed_xy >> (falloff & 31);
        if (!falloff)
        {
            increment = packed_xy;
            goto apply_light;
        }
        if (horizontal <= 0)
        {
            if (horizontal == (-2147483647 - 1))
                xport_mips_overflow_exception(0x800D3BB0);
            horizontal = -horizontal;
        }
        vertical = ((sint32)(packed_xy << 16) >> (falloff & 31)) >> 1;
        distance_depth = depth;
    }
    else
    {
        if (!depth)
            return packed_color;
        shift = (falloff & 0xFF) + 1;
        if (depth < 128)
            ++shift;
        distance_depth = shift;
        horizontal = (sint32)packed_xy >> (shift & 31);
        if (horizontal <= 0)
        {
            if (horizontal == (-2147483647 - 1))
                xport_mips_overflow_exception(0x800D3C44);
            horizontal = -horizontal;
        }
        vertical = ((sint32)(packed_xy << 16) >> (shift & 31)) >> 1;
    }
    if (vertical <= 0)
        vertical = -vertical;
    brightness = sf_point_light_difference(intensity, vertical, 0x800D3BCC);
    brightness = sf_point_light_difference(brightness, distance_depth >> ((falloff >> 16) & 31), 0x800D3BD8);
    brightness = sf_point_light_difference(brightness, horizontal, 0x800D3BDC);
    if (brightness < 0 || brightness < threshold)
        return packed_color;
    increment = (uint32)brightness << 1;
    if ((sint32)increment >= 255)
        increment = 255;
apply_light:
    increment |= increment << 8;
    increment |= increment << 8;
    return sub_800D3CB4(packed_color, increment & light_mask, channel_mask);
}

void sub_800D3C6C(uint32 matrix)
{
    uint32 words[4], index;
    FUNCTION_MARKER(0x800D3C6C, "SCUS_942.40");
    for (index = 0; index < 4; ++index)
        words[index] = r_u32(matrix + 4 * index);
    for (index = 0; index < 4; ++index)
        xport_gte_write_control(index, words[index]);
    for (index = 0; index < 4; ++index)
        words[index] = r_u32(matrix + 16 + 4 * index);
    for (index = 0; index < 4; ++index)
        xport_gte_write_control(4 + index, words[index]);
}

sint32 sub_800D86C4(void)
{
    FUNCTION_MARKER(0x800D86C4, "SCUS_942.40");
    uint32 time = r_u32(0x80116598);
    w_u8(0x801165B8, 0);
    w_u32(0x801165A0, 0);
    w_u32(0x801165A4, 0);
    w_u32(0x8011659C, 0);
    w_u32(0x80116594, time);
    return time;
}

sint32 sub_800D8FD4(uint32 object)
{
    FUNCTION_MARKER(0x800D8FD4, "SCUS_942.40");
    uint8 flags = r_u8(object + 10);
    uint32 descriptor = r_u32(object + 16);
    w_u8(object + 10, flags & 0xFB);
    uint32 records = r_u32(descriptor + 32);
    return sub_800D8ED0(descriptor, records);
}

static uint32 sf_vector_rescale_outputs(uint32 vector, const uint32 *native_vector, sint32 scale, uint32 output, uint32 *native_output)
{
    sint32 length;
    if (native_vector)
        sf_vector_length_native(native_vector, &length);
    else
        sf_vector_length_guest_native(vector, &length);
    if (!length)
        return 7;
    sint32 normalized[3];
    for (uint32 index = 0; index != 3; ++index)
    {
        sint32 component = native_vector ? (sint32)native_vector[index] : r_s32(vector + index * 4);
        normalized[index] = sub_800C6D90(component, length);
    }
    for (uint32 index = 0; index != 3; ++index)
    {
        sint32 product = sub_800C6D4C(normalized[index], scale);
        if (native_output)
            native_output[index] = product;
        else
            w_u32(output + index * 4, product);
    }
    return 0;
}

uint32 sub_800D990C(uint32 vector, sint32 scale, uint32 output)
{
    FUNCTION_MARKER(0x800D990C, "SCUS_942.40");
    return sf_vector_rescale_outputs(vector, NULL, scale, output, NULL);
}

void sf_vector_rescale_native(const uint32 input[3], sint32 scale, uint32 output[3])
{
    sf_vector_rescale_outputs(0, input, scale, 0, output);
}

sint32 sf_vector_rescale_guest_native(uint32 input, sint32 scale, uint32 output[3])
{
    return sf_vector_rescale_outputs(input, NULL, scale, 0, output);
}

static uint32 sf_assertion_diagnostic(uint32 text, uint32 file, sint32 line)
{
    sint32 result = sf_printf_guest_string_native("Assertion Failed in file %s on line %d:\n", file, line);
    if (text)
        result = sf_printf_guest_string_native("\t%s\n", text, 0);
    return (uint32)result;
}

uint32 sub_800DDC34(sint8 condition, uint32 text, uint32 file, sint32 line)
{
    uint32 callback;
    FUNCTION_MARKER(0x800DDC34, "SCUS_942.40");
    if (condition)
    {
        sf_assertion_diagnostic(text, file, line);
        SF_DEBUG_OUTPUT(fputs("Program Halted!\n", stderr));
        callback = r_u32(0x801165D4);
        if (!callback)
            _break(0, 0x80);
        sf_delayed_callback_native(callback);
    }
    if (r_u8(0x801165D0) == 1)
        return sf_assertion_diagnostic(text, file, line);
    return 1;
}

static uint32 sf_flat_distance_components(uint32 dx, uint32 dz)
{
    if ((sint32)dx < 0)
        dx = 0u - dx;
    if ((sint32)dz < 0)
        dz = 0u - dz;
    uint32 sum = dx + dz;
    uint32 difference = dx - dz;
    sint32 half = (sint32)sum >> 1;
    sint32 quarter = (sint32)sum >> 2;
    if ((sint32)difference < 0)
        difference = dz - dx;
    if ((sint32)difference < half)
        sum -= (uint32)quarter;
    else if ((sint32)((uint32)half + (uint32)quarter) >= (sint32)difference)
        sum -= (uint32)((sint32)sum >> 3);
    return sum;
}

void sf_vector_flat_length_native(const uint32 first[3], const uint32 second[3], uint32 *distance)
{
    uint32 ax = first[0];
    uint32 bx = second[0];
    uint32 az = first[2];
    uint32 bz = second[2];
    *distance = sf_flat_distance_components(ax - bx, az - bz);
}

uint32 sub_800E02DC(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800E02DCu, "SCUS_942.40");
    uint32 ax = r_u32(first);
    uint32 bx = r_u32(second);
    uint32 az = r_u32(first + 8u);
    uint32 bz = r_u32(second + 8u);
    w_u32(output, sf_flat_distance_components(ax - bx, az - bz));
    return 0;
}

sint32 sf_vector_flat_distance_guest_native(uint32 first, uint32 second)
{
    uint32 ax = r_u32(first);
    uint32 bx = r_u32(second);
    uint32 az = r_u32(first + 8);
    uint32 bz = r_u32(second + 8);
    return (sint32)sf_flat_distance_components(ax - bx, az - bz);
}

sint32 sf_vector_flat_distance_native_guest(const uint32 first[3], uint32 second)
{
    uint32 ax = first[0];
    uint32 bx = r_u32(second);
    uint32 az = first[2];
    uint32 bz = r_u32(second + 8);
    return (sint32)sf_flat_distance_components(ax - bx, az - bz);
}

sint32 sub_800E2338(uint32 vector, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2338, "SCUS_942.40");
    sub_800EC68C(matrix, vector, output);
    return 0;
}

static sint32 sf_bounds_vertices_values(uint32 vertices, const uint32 (*native_vertices)[4], sint32 count, uint32 bounds[8], const uint32 *native_first, const uint32 *native_second)
{
    uint32 minimum[4], maximum[4], axis, current, end, value, ordinal = 1;
    if ((!vertices && !native_vertices && !native_first) || count <= 0 || !bounds)
        return 1;
    for (axis = 0u; axis < (native_first ? 3u : 4u); ++axis)
        minimum[axis] = native_first ? native_first[axis] : native_vertices ? native_vertices[0][axis] : r_u32(vertices + 4u * axis);
    for (axis = 0u; axis < (native_first ? 3u : 4u); ++axis)
        maximum[axis] = native_first ? native_first[axis] : native_vertices ? native_vertices[0][axis] : r_u32(vertices + 4u * axis);
    if (count > 1)
    {
        current = vertices + 16u;
        end = vertices + 16u * (uint32)count;
        do
        {
            for (axis = 0u; axis < 3u; ++axis)
            {
                value = native_first ? native_second[axis] : native_vertices ? native_vertices[ordinal][axis] : r_u32(current + 4u * axis);
                if ((sint32)value < (sint32)minimum[axis])
                    minimum[axis] = value;
            }
            for (axis = 0u; axis < 3u; ++axis)
            {
                value = native_first ? native_second[axis] : native_vertices ? native_vertices[ordinal][axis] : r_u32(current + 4u * axis);
                if ((sint32)value >= (sint32)maximum[axis])
                    maximum[axis] = value;
            }
            current += 16u;
            ++ordinal;
        } while (native_vertices || native_first ? ordinal < (uint32)count : (sint32)current < (sint32)end);
    }
    for (axis = 0u; axis < (native_first ? 3u : 4u); ++axis)
        bounds[axis] = minimum[axis];
    for (axis = 0u; axis < (native_first ? 3u : 4u); ++axis)
        bounds[axis + 4u] = maximum[axis];
    return 0;
}

sint32 sf_bounds_vertices_guest_native(uint32 vertices, sint32 count, uint32 bounds[8])
{
    return sf_bounds_vertices_values(vertices, NULL, count, bounds, NULL, NULL);
}

sint32 sf_vertex_bounds_native(const uint32 points[][4], sint32 count, uint32 bounds[8])
{
    return sf_bounds_vertices_values(0, points, count, bounds, NULL, NULL);
}

void sf_sweep_minmax_native(const uint32 first[3], const uint32 second[3], uint32 bounds[8])
{
    sf_bounds_vertices_values(0, NULL, 2, bounds, first, second);
}

sint32 sub_800E2814(uint32 vertices, sint32 count, uint32 output)
{
    uint32 bounds[8], axis;
    FUNCTION_MARKER(0x800E2814u, "SCUS_942.40");
    if (!vertices || count <= 0 || !output)
        return 1;
    sf_bounds_vertices_guest_native(vertices, count, bounds);
    for (axis = 0u; axis < 4u; ++axis)
        w_u32(output + 4u * axis, bounds[axis]);
    for (axis = 0u; axis < 4u; ++axis)
        w_u32(output + 16u + 4u * axis, bounds[axis + 4u]);
    return 0;
}

static sint32 sf_bounds_corners_values(uint32 bounds, uint32 output, uint32 matrix, const uint32 *native_bounds, sint16 (*native_points)[3], const uint32 *native_matrix)
{
    if ((!bounds && !native_bounds) || (!output && !native_points))
        return 1;
    for (uint32 component = 0; component < 3; ++component)
    {
        uint32 value = native_bounds ? native_bounds[component] : r_u32(bounds + component * 4u);
        if (native_points)
            native_points[0][component] = (sint16)(uint16)value;
        else
            w_u16(output + component * 2u, value);
    }
    MATRIX scaled;
    VECTOR extent;
    uint32 words[8];
    if (matrix || native_matrix)
    {
        MATRIX native_rotation;
        SVECTOR native_corner;
        MATRIX *rotation;
        SVECTOR *corner;
        if (native_matrix)
        {
            memcpy(&native_rotation, native_matrix, sizeof(native_rotation));
            rotation = &native_rotation;
        }
        else
            rotation = (MATRIX *)psx_addr(matrix, 20);
        if (native_points)
        {
            native_corner.vx = native_points[0][0];
            native_corner.vy = native_points[0][1];
            native_corner.vz = native_points[0][2];
            native_corner.pad = 0;
            corner = &native_corner;
        }
        else
            corner = (SVECTOR *)psx_addr(output, 8);
        if (!rotation || !corner)
            abort();
        ApplyMatrixSV(rotation, corner, corner);
        if (native_points)
        {
            native_points[0][0] = corner->vx;
            native_points[0][1] = corner->vy;
            native_points[0][2] = corner->vz;
        }
        for (uint32 component = 0; component < 3; ++component)
        {
            uint32 translation = native_matrix ? native_matrix[5 + component] : r_u32(matrix + 20u + component * 4u);
            uint32 value = native_points ? (uint16)native_points[0][component] : r_u16(output + component * 2u);
            if (native_points)
                native_points[0][component] = (sint16)(uint16)(value + translation);
            else
                w_u16(output + component * 2u, value + translation);
        }
        uint32 upper = native_bounds ? native_bounds[4] : r_u32(bounds + 16u);
        uint32 lower = native_bounds ? native_bounds[0] : r_u32(bounds);
        extent.vx = (sint32)(upper - lower);
        upper = native_bounds ? native_bounds[5] : r_u32(bounds + 20u);
        lower = native_bounds ? native_bounds[1] : r_u32(bounds + 4u);
        extent.vy = (sint32)(upper - lower);
        upper = native_bounds ? native_bounds[6] : r_u32(bounds + 24u);
        lower = native_bounds ? native_bounds[2] : r_u32(bounds + 8u);
        extent.vz = (sint32)(upper - lower);
        extent.pad = 0;
        for (uint32 index = 0; index < 8; ++index)
            words[index] = native_matrix ? native_matrix[index] : r_u32(matrix + index * 4u);
        memcpy(&scaled, words, sizeof(scaled));
        ScaleMatrix(&scaled, &extent);
    }
    else
    {
        for (uint32 index = 0; index < 8; ++index)
            words[index] = r_u32(0x8010E1ECu + index * 4u);
        memcpy(&scaled, words, sizeof(scaled));
        uint32 upper = native_bounds ? native_bounds[4] : r_u32(bounds + 16u);
        uint32 lower = native_bounds ? native_bounds[0] : r_u32(bounds);
        extent.vx = (sint32)(upper - lower);
        upper = native_bounds ? native_bounds[5] : r_u32(bounds + 20u);
        lower = native_bounds ? native_bounds[1] : r_u32(bounds + 4u);
        extent.vy = (sint32)(upper - lower);
        upper = native_bounds ? native_bounds[6] : r_u32(bounds + 24u);
        lower = native_bounds ? native_bounds[2] : r_u32(bounds + 8u);
        extent.vz = (sint32)(upper - lower);
        scaled.m[0][0] = (sint16)extent.vx;
        scaled.m[1][1] = (sint16)extent.vy;
        scaled.m[2][2] = (sint16)extent.vz;
    }
    for (uint32 mask = 1; mask < 8; ++mask)
    {
        uint32 corner = output + mask * 8u;
        uint32 copied[2];
        if (native_points)
        {
            for (uint32 component = 0; component < 3; ++component)
                native_points[mask][component] = native_points[0][component];
        }
        else
        {
            for (uint32 word = 0; word < 2; ++word)
            {
                uint32 source = output + word * 4u;
                uint32 lane = source & 3u;
                uint32 left_lane = (source + 3u) & 3u;
                uint32 left = r_masked_u32((source + 3u) & ~3u, (1u << (left_lane + 1u)) - 1u);
                uint32 right = r_masked_u32(source & ~3u, (0xFu << lane) & 0xFu);
                copied[word] = lane ? (left << ((4u - lane) * 8u)) | (right >> (lane * 8u)) : right;
            }
            for (uint32 word = 0; word < 2; ++word)
            {
                uint32 destination = corner + word * 4u;
                uint32 lane = destination & 3u;
                uint32 left_lane = (destination + 3u) & 3u;
                uint32 value = copied[word];
                uint32 left = lane ? value >> ((4u - lane) * 8u) : value;
                w_masked_u32((destination + 3u) & ~3u, left, (1u << (left_lane + 1u)) - 1u);
                w_masked_u32(destination & ~3u, value << (lane * 8u), (0xFu << lane) & 0xFu);
            }
        }
        for (uint32 column = 0; column < 3; ++column)
        {
            if (!(mask & (1u << column)))
                continue;
            sint32 x = scaled.m[0][column];
            sint32 y = scaled.m[1][column];
            sint32 z = scaled.m[2][column];
            if (native_points)
            {
                native_points[mask][0] = (sint16)(uint16)((uint16)native_points[mask][0] + x);
                native_points[mask][1] = (sint16)(uint16)((uint16)native_points[mask][1] + y);
                native_points[mask][2] = (sint16)(uint16)((uint16)native_points[mask][2] + z);
            }
            else
            {
                uint32 value = r_u16(corner);
                w_u16(corner, value + x);
                value = r_u16(corner + 2u);
                w_u16(corner + 2u, value + y);
                value = r_u16(corner + 4u);
                w_u16(corner + 4u, value + z);
            }
        }
    }
    return 0;
}

sint32 sub_800E29B0(uint32 bounds, uint32 output, uint32 matrix)
{
    FUNCTION_MARKER(0x800E29B0u, "SCUS_942.40");
    return sf_bounds_corners_values(bounds, output, matrix, NULL, NULL, NULL);
}

sint32 sf_bounds_corners_native(const uint32 bounds[8], sint16 points[8][3], const uint32 matrix[8])
{
    return sf_bounds_corners_values(0, 0, 0, bounds, points, matrix);
}

uint32 sub_800F58E8(sint16 sequence, sint16 track)
{
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_request_pause(sequence, track);
}

uint32 sub_800F5B18(sint16 sequence, sint16 track)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_replay_mode(sequence, track);
}

uint32 sub_800FDB74(void)
{
    FUNCTION_MARKER(0x800FDB74u, "SCUS_942.40");
    w_u16(0x8012EE54u, 1);
    return 1;
}

uint32 sub_800FF3E8(uint32 callback)
{
    return DsReadyCallbackPSX(0x8013100Cu, callback);
}

uint32 sub_80080580(void)
{
    uint32 index = 0, offset = 0, record, object, state, identity, value;
    sint32 count, kind;
    /* original occurrences
     * SCUS_942.40:0x80080584
     * SCUS_942.40.DEP:0x80080580
     */
    count = r_s32(0x80116950);
    if (count > 0)
    {
        do
        {
            record = r_u32(0x80116A8C) + offset;
            object = r_u32(record + 4);
            kind = r_s32(record + 16);
            identity = r_u32(record + 12);
            if (kind == 0 && r_u32(r_u32(object + 16) + 32) == 0)
                sub_80080494(identity);
            if (kind >= 2)
            {
                state = r_u32(object + 16);
                if (r_u32(state + 32) == 0)
                {
                    value = r_u32(r_u32(0x80116994) + 60 * identity + 4);
                    w_u32(state + 32, value & 0x7FFFFFFF);
                }
            }
            count = r_s32(0x80116950);
            ++index;
            offset += 20;
        } while ((sint32)index < count);
    }
    return sub_800818D8();
}

sint32 sub_800818D8(void)
{
    uint32 neighbourhood = r_u32(0x80116A60u) + 108u;
    uint32 offset = 0;
    uint32 iteration = 0u;
    sint32 selected;
    sint32 result;
    FUNCTION_MARKER(0x800818D8u, "SCUS_942.40");
    do
    {
        sint32 level = r_s16(0x80116946u);
        selected = r_u8(neighbourhood + 15u * (uint32)level + offset + 36u);
        if (selected == 255 || iteration == 14)
            selected = level;
        if (selected != 254)
        {
            uint32 list = r_u32(0x80116A30u) + 8u * (uint32)selected;
            sint32 i = 0;
            sub_80081CB4(selected);
            while (i < r_s32(list))
            {
                uint32 object = r_u32(r_u32(list + 4u) + 4u * (uint32)i);
                uint32 actor = r_u32(object + 52u);
                if (actor)
                {
                    sint32 id = r_s16(actor + 2u);
                    if (id != r_s32(0x80116AB0u) && r_u32(r_u32(actor + 8u)))
                        sub_80081790(id, 0);
                }
                ++i;
            }
            w_u8(0x8012C7D8u + (uint32)selected, 0u);
        }
        ++offset;
        result = r_s16(0x80116946u);
        ++iteration;
    } while (selected != result);
    return result;
}

sint32 sub_800ED234(uint32 first, uint32 second, uint32 count)
{
    uint32 left, right;
    FUNCTION_MARKER(0x800ED234, "SCUS_942.40.DEP");
    for (;;)
    {
        left = r_u8(first);
        right = r_u8(second);
        ++first;
        if (left != right)
        {
            --first;
            left = r_u8(first);
            right = r_u8(second);
            return (sint32)left - (sint32)right;
        }
        --count;
        ++second;
        if ((sint32)count <= 0)
            return 0;
    }
}

uint32 sub_8014785C(void)
{
    uint32 previous, offset;
    sint32 selection, mode;
    uint8 group;
    FUNCTION_MARKER(0x8014785Cu, "FULL.TITLE.OVL");
    if (r_s32(0x8014A8ECu) < 2)
        return 1u;
    previous = r_u32(0x8014A8ECu) - 1u;
    offset = previous << 2;
    selection = r_s16(0x8014B5D0u + offset);
    mode = r_s16(0x8014B5D2u + offset);
    w_u32(0x8014B468u, 1u);
    w_u32(0x8014A8F0u, selection);
    group = r_u8(0x8014A810u);
    w_u32(0x8014A8ECu, previous);
    w_u32(0x8014A8B0u, mode);
    if (group == 255u)
        return 255u;
    sub_80084C30(group);
    return sub_80084C30(r_u8(0x8014A811u));
}

sint32 sub_80146DE8(uint8 enabled, sint32 progress)
{
    FUNCTION_MARKER(0x80146DE8u, "FULL.TITLE.OVL");
    uint32 index;
    sint32 filled, grid;
    if (progress <= 0)
    {
        if (enabled != 0u)
        {
            uint32 quad = 0x8014A950u;
            uint32 line = 0x8014AB24u;
            uint32 table = 0x80146C94u;
            uint32 next = 0x80146C98u;
            uint32 grid_line = 0x8014AD94u;
            for (index = 0u; index < 13u; ++index)
            {
                uint32 first = r_u32(table);
                uint32 second = r_u32(next);
                uint32 third = r_u32(next + 4u);
                uint32 fourth = r_u32(next + 8u);
                sub_800C7CEC(quad, 0x5A281E, first, second, third, fourth);
                w_u32(quad + 4u, 2u);
                quad += 36u;
                first = r_u32(table);
                sub_800C8148(line, 0xB4645A, first, third);
                table += 8u;
                w_u32(line + 4u, 1u);
                line += 24u;
                second = r_u32(next);
                sub_800C8148(line, 0xB4645A, second, fourth);
                next += 8u;
                w_u32(line + 4u, 1u);
                line += 24u;
            }
            for (index = 0u; index < 20u; ++index)
            {
                uint32 x = (0xFFFFFF8Au + 12u * index) & 0xFFFFu;
                sub_800C8148(grid_line, 0x461E28, x | 0xFFD60000u, x | 0x00260000u);
                w_u32(grid_line + 4u, 7u);
                grid_line += 24u;
            }
            for (index = 0u; index < 8u; ++index)
            {
                uint32 y = (0xFFFFFFDBu + 10u * index) << 16;
                sub_800C8148(grid_line, 0x461E28, y | 0xFF84u, y | 0x78u);
                w_u32(grid_line + 4u, 7u);
                grid_line += 24u;
            }
            sub_800C8148(grid_line, 0xB4645A, 0x0030FFF5, 0x00300080);
            grid_line += 24u;
            sub_800C8148(grid_line, 0xB4645A, 0x00230080, 0x00300080);
        }
        if (progress < 0)
            return enabled;
    }
    if (enabled != 0u)
    {
        uint16 item = r_u16(0x8014A812u);
        if (item == 0xFFFFu)
        {
            sint32 created = sub_80085E04(0x80146998u, 0x8014B088u, -66, 42);
            w_u16(0x8014A812u, created);
            item = created;
            if (item != 0xFFFFu)
            {
                sub_80086254(item, 0);
                item = r_u16(0x8014A812u);
                sub_80086E44(item, 110u, 130u, 200u);
            }
        }
        filled = (13u * (uint32)progress) / 12u;
        grid = (30u * (uint32)progress) / 12u;
        if (filled != 0)
        {
            for (index = 0u; (sint32)index < filled; ++index)
            {
                uint32 quad = 0x8014A950u + 36u * index;
                uint32 line = 0x8014AB24u + 48u * index;
                if (r_u32(quad) == 0u)
                    sub_800C7BB0(r_u32(0x80116964u), quad);
                else
                    w_u32(quad + 12u, 0x285A281Eu);
                if (r_u32(line) == 0u)
                {
                    sub_800C7BB0(r_u32(0x80116964u), line);
                    sub_800C7BB0(r_u32(0x80116964u), line + 24u);
                }
            }
        }
        if (grid > 0)
        {
            for (index = 0u; (sint32)index < grid; ++index)
            {
                uint32 line = 0x8014AD94u + 24u * index;
                if (r_u32(line) == 0u)
                    sub_800C7BB0(r_u32(0x80116964u), line);
                else
                    w_u32(line + 12u, 0x40461E28u);
            }
        }
    }
    else
    {
        uint16 item = r_u16(0x8014A812u);
        if (item != 0xFFFFu)
        {
            uint32 changed = sub_80086EA0(item, 0x80146634u);
            w_u16(0x8014A812u, changed);
            sub_80086018((uint16)changed);
            w_u16(0x8014A812u, 0xFFFFu);
        }
        filled = 13 - (sint32)((13u * (uint32)progress) / 12u);
        grid = 30 - (sint32)((30u * (uint32)progress) / 12u);
        if (filled > 0)
        {
            for (index = 0u; (sint32)index < filled; ++index)
            {
                uint32 quad = 0x8014A950u + 36u * index;
                uint32 line = 0x8014AB24u + 48u * index;
                if (r_u32(quad) != 0u)
                {
                    sub_800C7BF8(r_u32(0x80116964u), quad);
                    sub_800C7BF8(r_u32(0x80116964u), line);
                    sub_800C7BF8(r_u32(0x80116964u), line + 24u);
                }
            }
        }
        if (grid > 0)
        {
            for (index = 0u; (sint32)index < grid; ++index)
            {
                uint32 line = 0x8014AD94u + 24u * index;
                if (r_u32(line) != 0u)
                    sub_800C7BF8(r_u32(0x80116964u), line);
            }
        }
    }
    if ((uint32)filled < 13u)
    {
        uint32 quad = 0x8014A950u + 36u * (uint32)filled;
        w_u32(quad + 12u, 0x28FFB478u);
        if (r_u32(quad) == 0u)
            sub_800C7BB0(r_u32(0x80116964u), quad);
    }
    if ((uint32)grid < 30u)
    {
        uint32 line = 0x8014AD94u + 24u * (uint32)grid;
        uint32 node = r_u32(line);
        w_u32(line + 12u, 0x40F0B478u);
        if (node == 0u)
            sub_800C7BB0(r_u32(0x80116964u), line);
    }
    return 1;
}

uint32 sub_80017DD4(void)
{
    uint16 item;
    uint32 result;
    FUNCTION_MARKER(0x80017DD4u, "SCUS_942.40");
    item = (uint16)sub_80085D04(r_u32(0x801162E8u), 0);
    result = 65535u;
    if (item != 65535u)
        result = sub_800861AC(item, 1u);
    w_u8(0x80116A91u, 0u);
    return result;
}

uint32 sub_80017E18(void)
{
    FUNCTION_MARKER(0x80017E18u, "SCUS_942.40");
    if (r_u8(0x80116944u) != 0u)
        return sub_80016834(0x80017E18u, 1, 0u, 0u);
    return sub_80017DD4();
}

static sint32 sf_camera_mode_record_values(sint32 kind, uint32 subtype, uint32 entity, uint32 other, uint32 first, uint32 second, uint32 payload, uint8 enabled, uint8 flag, const uint32 *native_first, const uint32 *native_second)
{
    uint8 active = enabled;
    uint32 index, selected;
    if (subtype == 2)
    {
        if (!(native_first ? sf_camera_event_gate_coordinates_native(&active, (uint32)kind, native_first, payload) : sf_camera_event_gate_native(&active, (uint32)kind, first, payload)))
            return 0;
    }
    index = r_u32(r_u32(0x8011920C) + 4 * (uint32)kind);
    if (native_first || native_second)
        sf_camera_vectors_store_native(index, subtype, entity, other, native_first, native_second, flag);
    else
        sub_8001D29C(index, subtype, entity, other, first, second, flag);
    if (sub_8001C780(kind, active, &selected) == 1)
        sub_8001B584((sint32)selected, active, flag);
    return sub_8001C838(kind, active);
}

sint32 sub_8001D384(sint32 kind, uint32 subtype, uint32 entity, uint32 other, uint32 first, uint32 second, uint32 payload, uint8 enabled, uint8 flag)
{
    FUNCTION_MARKER(0x8001D384, "SCUS_942.40");
    return sf_camera_mode_record_values(kind, subtype, entity, other, first, second, payload, enabled, flag, NULL, NULL);
}

sint32 sf_camera_mode_record_native(sint32 kind, uint32 subtype, uint32 entity, uint32 other, const uint32 first[4], const uint32 second[4], uint32 payload, uint8 enabled, uint8 flag)
{
    return sf_camera_mode_record_values(kind, subtype, entity, other, 0, 0, payload, enabled, flag, first, second);
}

uint32 sub_800C9714(void)
{
    FUNCTION_MARKER(0x800C9714, "SCUS_942.40");
    return sub_800CD790(0x80135DB8);
}

uint32 sub_800E4174(uint32 counter, uint32 mode)
{
    return ChangeClearRCnt(counter, mode);
}

uint32 sub_800E4214(uint32 callback)
{
    return sub_800E4958(4u, callback);
}

sint32 sf_set_flat_light_native(sint32 light, const GsF_LIGHT *descriptor)
{
    MATRIX directions, colors;
    GsF_LIGHT source;
    uint32 offset, word;
    sint32 result;
    memcpy(&source, descriptor, sizeof(source));
    for (offset = 0; offset < sizeof(MATRIX); offset += 4u)
    {
        word = r_u32(0x8012DB98u + offset);
        memcpy((uint8 *)&directions + offset, &word, sizeof(word));
        word = r_u32(0x8012FA00u + offset);
        memcpy((uint8 *)&colors + offset, &word, sizeof(word));
    }
    gte_bind_gs_light_matrices(&directions, &colors);
    result = GsSetFlatLight(light, &source);
    gte_bind_gs_light_matrices(NULL, NULL);
    if (result == 0)
    {
        for (offset = 0; offset < sizeof(MATRIX); offset += 4u)
        {
            memcpy(&word, (uint8 *)&directions + offset, sizeof(word));
            w_u32(0x8012DB98u + offset, word);
        }
        for (offset = 0; offset < sizeof(MATRIX); offset += 4u)
        {
            memcpy(&word, (uint8 *)&colors + offset, sizeof(word));
            w_u32(0x8012FA00u + offset, word);
        }
    }
    return result;
}

sint32 sub_800E95D4(sint32 light, uint32 descriptor)
{
    return sf_set_flat_light_native(light, (const GsF_LIGHT *)psx_addr(descriptor, sizeof(GsF_LIGHT)));
}

uint32 sub_800E9CA4(uint32 source_ot, uint32 destination_ot)
{
    return GsSortOtPSX(source_ot, destination_ot);
}

uint32 sub_800EAF54(uint32 input, uint32 output)
{
    VECTOR native_result;
    FUNCTION_MARKER(0x800EAF54u, "SCUS_942.40");
    ApplyRotMatrix((SVECTOR *)psx_addr(input, 8u), &native_result);
    /* the original publishes saturated IR values rather than the API's MAC result */
    w_u32(output, xport_gte_read_data(9u));
    w_u32(output + 4u, xport_gte_read_data(10u));
    w_u32(output + 8u, xport_gte_read_data(11u));
    return output;
}

uint32 sub_800ED598(uint32 callback)
{
    return CdSyncCallbackPSX(callback);
}

uint32 sub_800ED830(uint8 command, uint32 parameter, uint32 result)
{
    return (uint32)CdControlB(command, SF_DRAFT_PTR(uint8, parameter), SF_DRAFT_PTR(uint8, result));
}

uint32 sub_800EF034(uint32 destination, uint32 words)
{
    if (!sf_native_cd_get_sector(destination, words))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: CD_getsector failed for %08X (%u words)\n", destination, words));
        abort();
    }
    return 0u;
}

uint32 sub_800F27A4(sint32 sequence, sint32 track, uint32 mask)
{
    return SsChannelMute((sint16)sequence, (sint16)track, (uint16)mask);
}

uint32 sub_800F2C24(sint16 sequence, sint16 track)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_playback_latch(sequence, track);
}

static uint32 sf_sequence_open_delta_native(sint16 sequence, sint16 separation)
{
    return sub_800F4D74(sequence, separation);
}

static void sf_sequence_open_error_native(uint32 reason)
{
    static const uint32 messages[] = {0x8001444Cu, 0x8001447Cu, 0x80014494u};
    sub_800EC914(SF_DRAFT_PTR(char, messages[reason]));
}

uint32 sub_800F5204(uint32 data, sint16 bank)
{
    const SpuSequenceGuestOpenBinding binding = {0x80130F00u, 0x8013770Cu, sf_sequence_open_delta_native, sf_sequence_publish_callbacks_native, sf_sequence_open_error_native};
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_open(&binding, data, bank);
}

uint32 sub_800F5914(sint16 sequence, sint8 mode, sint16 repeats)
{
    return sub_800F5B44(sequence, 0, mode, (sint8)repeats);
}

static uint32 sf_sequence_eof_key_off(sint16 identity)
{
    return (uint32)sub_800FD36C(identity);
}

void sf_bind_audio_vm(void)
{
    spu_sequence_callbacks()->sequence_key_off = sf_sequence_eof_key_off;
    const SpuVmGuestBinding vm = {0x80130FD8u, 0x80128880u, 0x8012FA30u, 0x8012FCDCu, 0x8012FD00u, 0x80130FF8u, 0x8012F948u, 0x8012CA08u, 0x8012C988u, 0x8012CA50u, 0x8012FF90u, 0x80115618u, 0x8013D478u, 0x8012CA48u, 0x8012EE54u, 0x80127D64u, 0x8013D628u};
    if (!spu_bind_vm_guest(&vm))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Cannot bind original libsnd voice records\n"));
        abort();
    }
}

uint32 sub_800F6AC4(sint16 sequence, sint16 separation)
{
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    xport_libsnd_bind_sequence_handlers(0x801287E0u);
    xport_libsnd_bind_sequence_mark_table(0x8013B988u);
    xport_libsnd_bind_voice_volume(0x80131028u, 0x8012B7B8u);
    return _SsSeqPlay(sequence, separation);
}

uint32 sub_800F4824(sint16 sequence, sint16 separation, uint8 control)
{
    FUNCTION_MARKER(0x800F4824u, "SCUS_942.40");
    return _SsSetControlChange(sequence, separation, control);
}

uint32 sub_800F3874(sint16 sequence, sint16 separation, uint8 value)
{
    FUNCTION_MARKER(0x800F3874u, "SCUS_942.40");
    return _SsContNrpn2(sequence, separation, value);
}

uint32 sub_800F3774(sint16 sequence, sint16 separation, uint8 value)
{
    FUNCTION_MARKER(0x800F3774u, "SCUS_942.40");
    return _SsContNrpn1(sequence, separation, value);
}

uint32 sub_800F4D04(sint16 sequence, sint16 separation, uint8 program)
{
    FUNCTION_MARKER(0x800F4D04u, "SCUS_942.40");
    return _SsSetProgramChange(sequence, separation, program);
}

uint32 sub_800F4C24(sint16 sequence, sint16 separation, uint8 note, uint8 velocity)
{
    FUNCTION_MARKER(0x800F4C24u, "SCUS_942.40");
    return _SsNoteOn(sequence, separation, note, velocity);
}

uint32 xport_libsnd_sequence_call(uint32 target, uint32 argc, const uint32 *arguments)
{
    return sf_draft_call(target, argc, arguments);
}

uint32 sub_800F7494(sint16 sequence)
{
    FUNCTION_MARKER(0x800F7494, "SCUS_942.40");
    return sub_800F7314(sequence, 0);
}

uint32 sub_800F7974(uint32 bank_program, uint32 note_volume)
{
    FUNCTION_MARKER(0x800F7974u, "SCUS_942.40");
    sf_bind_audio_vm();
    return SsVoKeyOff(bank_program, note_volume);
}

uint32 sub_800F79B4(uint32 bank_program, uint32 note_fine, uint32 left, uint32 right)
{
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    xport_libsnd_bind_voice_volume(0x80131028u, 0x8012B7B8u);
    return spu_voice_key_on_guest(bank_program, note_fine, (uint16)left, (uint16)right);
}

uint32 sub_800F7A94(sint16 sequence, uint16 left, uint16 right)
{
    return sub_800F7AFC(sequence, 0, left, right);
}

uint32 sub_800F8794(uint16 voice, sint16 bank, sint16 program, sint16 note, sint16 left, sint16 right)
{
    sf_bind_audio_vm();
    xport_libsnd_bind_voice_volume(0x80131028u, 0x8012B7B8u);
    return (uint32)spu_voice_set_adsr_guest(voice, bank, program, note, (uint16)left, (uint16)right);
}

uint32 sub_800F903C(uint16 voice)
{
    sf_bind_audio_vm();
    return (uint32)spu_voice_key_off_guest(voice, 0x8012F118u);
}

sint32 sub_800F9F40(uint32 voice, sint32 left, sint32 right)
{
    xport_libsnd_bind_voice_volume(0x80131028u, 0x8012B7B8u);
    return SsUtSetDetVVol((uint16)voice, (sint16)left, (sint16)right);
}

sint32 sub_800FED54(uint32 voice, sint32 bank_program, sint16 note)
{
    return SsVoiceCheck(voice, bank_program, note);
}

uint64 sub_800FEFE4(sint32 value)
{
    return psx_double_bits(__floatsidf(value));
}

sint32 sub_800FF284(uint32 left_low, uint32 left_high, uint32 right_low, uint32 right_high)
{
    return __gtdf2PSX(((uint64)left_high << 32) | left_low, ((uint64)right_high << 32) | right_low);
}

sint32 sub_8010011C(uint32 owner, sint32 value)
{
    return psx_pad_serial_transfer(owner, value, r_u32(0x80115BF0u), 0u, -20);
}

uint32 sub_801005E4(uint32 priority, uint32 node)
{
    return SysEnqIntRP(priority, node);
}

uint32 sub_801005F4(uint32 priority, uint32 node)
{
    return SysDeqIntRP(priority, node);
}

sint32 sub_800F67E4(sint32 sequence, sint16 track)
{
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return (sint32)spu_sequence_guest_crescendo((sint16)sequence, track, sf_sequence_set_volume_native);
}

static uint32 sf_sequence_key_off_native(sint16 handle)
{
    return (uint32)sub_800FD36C(handle);
}

uint32 sub_800F69F4(sint32 sequence, sint16 track)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_pause((sint16)sequence, track, sf_sequence_key_off_native);
}

sint32 sub_800EA514(uint32 input_address, uint32 output_address)
{
    MATRIX *input = (MATRIX *)psx_addr(input_address, sizeof(MATRIX));
    MATRIX *output = (MATRIX *)psx_addr(output_address, sizeof(MATRIX));
    MatrixNormal(input, output);
    return r_u16(output_address + 16);
}

uint32 sub_800EACE4(uint32 a1, uint32 a2, uint32 a3)
{
    MulMatrix0(SF_DRAFT_PTR(MATRIX, a1), SF_DRAFT_PTR(MATRIX, a2), SF_DRAFT_PTR(MATRIX, a3));
    return a3;
}

uint32 sub_800EB0D4(uint32 a1, uint32 a2, uint32 a3)
{
    CompMatrixLV(SF_DRAFT_PTR(MATRIX, a1), SF_DRAFT_PTR(MATRIX, a2), SF_DRAFT_PTR(MATRIX, a3));
    return a3;
}

uint32 sub_800F28C4(sint16 sequence, sint16 amount, uint32 duration)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_set_crescendo(sequence, 0, amount, duration);
}

uint32 sub_800F2940(sint16 sequence, sint16 track, sint16 amount, uint32 duration)
{
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_set_crescendo(sequence, track, amount, duration);
}

sint32 sub_800FF410(uint32 value)
{
    return (sint32)sub_800ED9DC(value);
}

sint32 sub_800FF814(sint32 port, uint32 alignment)
{
    return (sint32)PadSetActAlignPSX((uint32)port, alignment);
}

void sub_800FF894(sint32 port, uint32 actuator, uint32 length)
{
    PadSetActPSX((uint32)port, actuator, length);
}

static uint32 sf_effect_impact_values(sint16 identity, uint32 position, sint32 magnitude, sint32 mode, const uint32 *native_position)
{
    uint32 auxiliary, vertices = 0u, result, source, random_value;
    uint32 point[3];
    sint32 delta[3], node, ordinal, level;
    sint32 divisor = 9;
    if (identity < r_s32(0x80116A5Cu))
        sf_path_record_native(identity, &auxiliary, &vertices);
    sub_8004C5DC(16u, 0x808080u);
    if (!vertices)
    {
        point[0] = (native_position ? native_position[0] : r_u32(position + 0u));
        w_u32(0x8011697Cu, 0x201010u);
        point[1] = (native_position ? native_position[1] : r_u32(position + 4u));
        if (magnitude >= 410)
            point[1] += 112u;
        point[2] = (native_position ? native_position[2] : r_u32(position + 8u));
        result = sf_effect_spawn_native(-1, point, 2, mode, identity, magnitude, 0);
        if (mode == 3 && result)
            w_u8(result + 38u, 12u);
        return result;
    }
    source = r_u32(vertices + 4u);
    point[0] = r_s16(source);
    source = r_u32(vertices + 4u);
    point[1] = r_s16(source + 2u);
    source = r_u32(vertices + 4u);
    point[2] = r_s16(source + 4u);
    w_u32(0x8011697Cu, 0x41010u);
    level = r_s16(0x80130C88u);
    if (level == 19 && mode == 0)
    {
        sint32 scaled = (sint32)((uint32)magnitude + (uint32)(magnitude / 2));
        result = sf_effect_spawn_native(-1, point, 2, 0, 0, scaled, 0);
        random_value = randPSX();
        random_value = (random_value & 15u) + (randPSX() & 7u);
        divisor = 2;
        if (!result)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "8004FD20: required level19 effect allocation failed\n"));
            abort();
        }
        w_u8(result + 39u, random_value);
        w_u32(result, ((identity & 1) ? 0x80000000u : 0x801F0000u) | 0x7F7Fu);
    }
    else
    {
        if (level == 19)
            magnitude >>= 1;
        result = sf_effect_spawn_native(-1, point, 9, mode, identity, magnitude >> 1, 0);
    }
    if (!result)
        return result;
    source = r_u32(vertices + 4u);
    delta[0] = (sint32)((uint32)r_s16(source + 8u) - point[0]) >> 4;
    source = r_u32(vertices + 4u);
    delta[1] = (sint32)(((uint32)r_s16(source + 10u) - point[1]) << 8);
    source = r_u32(vertices + 4u);
    delta[2] = (sint32)((uint32)r_s16(source + 12u) - point[2]) >> 4;
    node = r_s16(result + 30u);
    ordinal = 1;
    while (node >= 0)
    {
        uint32 record = 0x80137740u + 104u * (uint32)node;
        w_u32(record + 16u, delta[0]);
        w_u32(record + 20u, delta[1]);
        w_u32(record + 24u, delta[2]);
        w_u32(record + 28u, 0u);
        w_u16(record + 96u, 18u);
        node = r_s16(record + 96u);
        w_u16(record + 36u, ordinal);
        ordinal = (sint32)((uint32)ordinal + (uint32)(node / divisor));
        node = r_s16(record + 38u);
    }
    w_u16(result + 14u, delta[0]);
    w_u16(result + 16u, delta[1] >> 12);
    w_u16(result + 26u, 0u);
    w_u16(result + 18u, delta[2]);
    return result;
}

uint32 sub_8004FD20(sint16 identity, uint32 position, sint32 magnitude, sint32 mode)
{
    FUNCTION_MARKER(0x8004FD20u, "SCUS_942.40");
    return sf_effect_impact_values(identity, position, magnitude, mode, NULL);
}

uint32 sf_effect_impact_native(sint16 identity, const uint32 position[3], sint32 magnitude, sint32 mode)
{
    return sf_effect_impact_values(identity, 0, magnitude, mode, position);
}

void sub_8004C5DC(uint32 first, uint32 second)
{
    FUNCTION_MARKER(0x8004C5DC, "SCUS_942.40");
    w_u32(0x801166D0, first);
    w_u32(0x801166D4, second);
    w_u32(0x801166D8, 0);
}

static uint32 sf_effect_spawn_core(uint32 position, const uint32 native_position[3], sint32 kind, sint32 mode, sint32 identity, sint32 magnitude, sint32 spread)
{
    uint32 camera_root, camera, effect, record, value, wide_magnitude;
    sint32 direction[4], colour[4], camera_x, camera_y, camera_z;
    sint32 node, next, y, point_y, base, random_step;
    uint32 velocity[4], bounds[4], axis;
    camera_root = r_u32(0x80115D84u);
    direction[0] = r_s32(0x80011F60u);
    direction[1] = r_s32(0x80011F64u);
    direction[2] = r_s32(0x80011F68u);
    direction[3] = r_s32(0x80011F6Cu);
    camera = r_u32(r_u32(camera_root));
    camera_x = r_s32(camera + 20u);
    camera = r_u32(r_u32(camera_root));
    camera_y = r_s32(camera + 24u);
    camera = r_u32(r_u32(camera_root));
    camera_z = r_s32(camera + 28u);
    camera_y = (sint32)(0u - (uint32)camera_y);
    if (identity < 0)
    {
        direction[0] = (sint32)((native_position ? native_position[0] : r_u32(position + 0u)) - (uint32)camera_x);
        direction[1] = (sint32)((native_position ? native_position[1] : r_u32(position + 4u)) - (uint32)camera_y);
        direction[2] = (sint32)((native_position ? native_position[2] : r_u32(position + 8u)) - (uint32)camera_z);
        sf_vector_normalize_native(direction);
        spread = 1023;
        direction[0] = (sint32)(0u - (uint32)direction[0]) >> 5;
        direction[1] = (sint32)(0u - (uint32)direction[1]) >> 5;
        direction[2] = (sint32)(0u - (uint32)direction[2]) >> 5;
    }
    wide_magnitude = (uint32)magnitude << 6;
    colour[0] = (sint32)(wide_magnitude - (uint32)magnitude) >> 12;
    colour[1] = colour[0];
    colour[2] = colour[0];
    colour[3] = 0;
    for (axis = 0u; axis < 4u; ++axis)
    {
        velocity[axis] = direction[axis];
        bounds[axis] = colour[axis];
    }
    if (native_position)
        sf_effect_bounds_native(native_position, bounds);
    else
        sf_effect_bounds_guest_native(position, bounds);
    sf_effect_velocity_native(velocity, spread, 0);
    effect = sub_8004C0E8(kind, 0);
    if (!effect)
        return effect;
    w_u8(effect + 35u, 0x80u);
    w_u16(effect + 26u, (0u - (uint32)magnitude) << 8);
    w_u16(effect + 28u, 0u);
    w_u32(effect + 44u, 0u);
    w_u32(effect + 48u, 4u);
    sub_8004C7B0(effect, kind);
    node = r_s16(effect + 30u);
    value = wide_magnitude + ((uint32)magnitude << 5);
    w_u8(effect + 35u, (sint32)value >> 12);
    w_u8(effect + 37u, 0u);
    if (!mode)
    {
        w_u16(effect + 28u, 2u);
        base = r_s16(0x8010C258u) - (identity >= 0 ? 5 : 1);
        random_step = 1;
    }
    else if (mode == 3)
    {
        w_u16(effect + 28u, 1u);
        base = r_s16(0x8010C24Cu);
        random_step = 1;
        w_u16(effect + 26u, 0u);
        --base;
    }
    else
    {
        w_u16(effect + 28u, mode == 1 ? 3u : 4u);
        base = r_s16(0x8010C240u + 12u * (uint32)r_s16(effect + 28u)) - 1;
        random_step = 3;
    }
    while (node >= 0)
    {
        record = 0x80137740u + 104u * (uint32)node;
        y = r_s32(record + 4u);
        point_y = native_position ? (sint32)native_position[1] : r_s32(position + 4u);
        next = r_s16(record + 38u);
        if (y < point_y)
            w_u32(record + 4u, ((uint32)point_y << 1) - (uint32)y);
        value = r_u32(record + 20u);
        if ((sint32)value < 0)
            value = 0u - value;
        w_u32(record + 20u, value);
        value = (randPSX() & 7u) + (uint32)base;
        w_u16(record + 36u, value);
        w_u16(record + 96u, value);
        sub_800DE31C(record + 40u, random_step);
        w_u16(record + 100u, base);
        w_u16(record + 98u, r_u16(effect + 28u));
        node = next;
    }
    w_u16(effect + 8u, r_u32(0x8011CE48u));
    w_u16(effect + 10u, r_u32(0x8011CE4Cu));
    value = r_u32(0x8011CE50u);
    w_u16(effect + 32u, identity);
    w_u32(effect, 0u);
    w_u8(effect + 38u, 0xF0u);
    w_u16(effect + 12u, value);
    return effect;
}

uint32 sub_8004F378(sint32 unused, uint32 position, sint32 kind, sint32 mode, sint32 identity, sint32 magnitude, sint32 spread)
{
    FUNCTION_MARKER(0x8004F378u, "SCUS_942.40");
    return sf_effect_spawn_core(position, NULL, kind, mode, identity, magnitude, spread);
}

uint32 sf_effect_spawn_native(sint32 unused, const uint32 position[3], uint32 count, uint32 mode, sint32 link, sint32 scale, sint32 spread)
{
    return sf_effect_spawn_core(0u, position, count, mode, link, scale, spread);
}

uint32 sub_80029F74(uint32 queue, uint32 channel, uint32 event, uint32 entity)
{
    uint32 count;
    sint32 identity;
    FUNCTION_MARKER(0x80029F74u, "SCUS_942.40");
    count = r_u32(queue + 4u);
    w_u32(queue + 56u, channel);
    w_u32(queue + 60u, event);
    if (count != 12u)
    {
        identity = r_s16(entity + 2u);
        w_u32(queue + (count << 2) + 8u, (uint32)identity);
        count = r_u32(queue + 4u) + 1u;
        w_u32(queue + 4u, count);
        return sub_80016834(0x8002A0A4, 1, queue, count);
    }
    return 12;
}

void sub_8002A0A4(uint32 queue)
{
    FUNCTION_MARKER(0x8002A0A4u, "SCUS_942.40");
    if (r_u32(queue + 4u))
    {
        uint32 origin[4];
        uint32 point[4];
        uint32 source = r_u32(r_u32(0x80116B9Cu) + 12u);
        sint32 count;
        sint32 index;
        origin[0] = r_u32(source);
        origin[1] = r_u32(source + 4u);
        origin[2] = r_u32(source + 8u);
        origin[3] = r_u32(source + 12u);
        count = r_s32(queue + 4u);
        for (index = 0; index < count; ++index)
        {
            uint32 identity = r_u32(queue + 8u + 4u * (uint32)index);
            uint32 table = r_u32(0x80115CCCu);
            uint32 actor = r_u32(table + 76u * identity + 52u);
            uint32 row = table + 76u * (uint32)(sint32)(sint16)identity;
            uint32 distance;
            point[0] = r_u32(row + 24u);
            point[1] = r_u32(row + 28u);
            point[2] = r_u32(row + 32u);
            sf_vector_planar_distance_native(origin, point, &distance);
            if ((r_u8(actor) & 0x40u) && (sint32)distance < 960 && !(r_u8(actor + 1u) & 0x7Fu))
            {
                sint32 channel = r_s32(queue + 56u);
                uint32 event = r_u32(queue + 60u);
                sub_80029EF4(channel, event, actor);
            }
            if ((sint32)distance >= 961 && (r_u8(actor + 1u) & 0x7Fu))
            {
                sint32 channel = r_s32(queue + 56u);
                sub_80029F34(channel, actor);
            }
        }
        sub_80016834(0x8002A0A4u, 5, queue, 0u);
    }
}
