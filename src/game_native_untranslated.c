#include "game_draft.h"
#include "psx_spu.h"
#include <stdlib.h>
#include <stdio.h>

void sub_80017890(void);
sint32 sub_80017844(void);
uint32 sub_8003CE88(void);
uint32 sub_80084CC0(uint8 window, sint32 mode);
uint32 sub_800861AC(uint16 item, uint8 enabled);
void sub_800C2AA8(uint32 resource);
sint32 sub_800818D8(void);

uint32 sub_800D8EB0(uint32 object, uint32 output)
{
    FUNCTION_MARKER(0x800D8EB0u, "SCUS_942.40");
    if (!object)
        return 1u;
    *SF_DRAFT_PTR(uint32, output) = r_u32(object + 12u);
    return 0u;
}

uint32 sub_80016D34(uint32 entity)
{
    uint16 count;
    uint32 offset;
    FUNCTION_MARKER(0x80016D34u, "SCUS_942.40");
    if (r_s16(0x80115CB2u) >= 30)
        sub_800DDC34(1, 0u, 0x800100FCu, 415);
    count = r_u16(0x80115CB2u);
    offset = (uint32)(sint32)(sint16)count * 4u;
    w_u16(0x80115CB2u, (uint16)(count + 1u));
    w_u32(0x80118330u + offset, entity);
    return offset;
}

uint32 sub_80022D10(uint32 entity, uint32 request, uint32 mode, uint8 pingpong, sint16 first, sint16 last, uint32 changed_output)
{
    uint32 body, auxiliary, vertices = 0u, model = 0u, table, vertex, object;
    sint32 speed, distance, minimum, maximum, index, amount;
    sint32 position[3], target[3], direction[3];
    uint8 *changed = SF_DRAFT_PTR(uint8, changed_output);
    FUNCTION_MARKER(0x80022D10u, "SCUS_942.40");
    body = r_u32(entity + 12u);
    if (!body)
        sub_800DDC34(1, 0u, 0x8001026Cu, 467);
    if ((uint8)sub_80017140(r_s16(entity + 2u), sf_draft_guest_address(&auxiliary), sf_draft_guest_address(&vertices)) != 1u)
        sub_800DDC34(1, 0u, 0x8001026Cu, 471);
    object = r_u32(entity + 8u);
    speed = r_s32(body + 384u);
    if (sub_800D8EB0(object, sf_draft_guest_address(&model)))
        return 0u;
    if (sub_800DC780(model, 0u, sf_draft_guest_address(position)))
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
    sub_800E0220(sf_draft_guest_address(position), sf_draft_guest_address(target), sf_draft_guest_address(&distance));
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
            if (sub_800DC780(model, 0u, sf_draft_guest_address(position)))
                return 0u;
        }
        sub_800E0220(sf_draft_guest_address(position), sf_draft_guest_address(target), sf_draft_guest_address(&distance));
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
        sub_800C720C(sf_draft_guest_address(direction), sf_draft_guest_address(direction));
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
    struct
    {
        char path[128];
        sint16 width;
        sint16 height;
        sint16 x;
        sint16 y;
        uint8 flag;
        uint8 reserved;
        uint8 tail[18];
    } request = {0};

    uint32 name;
    FUNCTION_MARKER(0x800173ECu, "SCUS_942.40");
    name = r_u32(0x80102D1Cu + 4u * (uint32)r_s16(0x80130C88u));
    sub_800EC924(sf_draft_guest_address(request.path), 0x80115D60u, name);
    request.width = 320;
    request.height = 240;
    request.y = 40;
    request.x = 0;
    request.flag = 1u;
    request.reserved = 0u;
    /* Native request owns padding; reserved zero disables the tail callback */
    return sub_80016568(sf_draft_guest_address(&request));
}

void sub_8014C834(void)
{
    char data_path[32];
    char overlay_path[24];
    uint32 name;
    uint32 data;
    sint16 level;
    sint16 value = 392;
    FUNCTION_MARKER(0x8014C834u, "INIT.DEP.OVL");
    name = r_u32(0x80102D1Cu + 4u * (uint32)(sint32)r_s16(0x80130C88u));
    sub_800EC924(sf_draft_guest_address(data_path), 0x8014C21Cu, name, name);
    w_u32(0x80116A60u, 0x8012F148u);
    sub_80015850(data_path, 0x80116A60u, 2048u);
    name = r_u32(0x801545F4u + 4u * (uint32)(sint32)r_s16(0x80130C88u));
    sub_800EC924(sf_draft_guest_address(overlay_path), 0x8014C22Cu, name);
    sub_80015A00(overlay_path, 0x80146630u, 1u);
    data = r_u32(0x80116A60u);
    sub_800CD808(r_s16(data + 78u), r_s16(data + 80u));
    level = r_s16(0x80130C88u);
    if (level == 6 || (uint16)(level - 11) < 2u || level == 13)
        value = 456;
    sub_800CD818(value);
}

uint32 sub_80145ACC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80145ACC (MENU.MAIN.OVL)\n");
    abort();
}

uint32 sub_80148804(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80148804 (PARK.OVL)\n");
    abort();
}

sint32 sub_80014CF0(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80014CF0 (SCUS_942.40)\n");
    abort();
}

sint32 sub_80015CF0(uint32 a1, sint32 a2, sint32 a3)
{
    fprintf(stderr, "Untranslated native boundary sub_80015CF0 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80015DC8(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80015DC8 (SCUS_942.40)\n");
    abort();
}

void sub_80016DA0(uint32 entity)
{
    uint32 body, model, x, y, z;
    sint32 position[3];
    FUNCTION_MARKER(0x80016DA0u, "SCUS_942.40");
    body = r_u32(entity + 12u);
    if (!body)
        return;
    if (!r_u32(body + 388u) && !r_u32(body + 392u) && !r_u32(body + 396u))
        return;
    model = r_u32(r_u32(entity + 8u) + 12u);
    x = r_u32(model + 20u);
    y = r_u32(model + 24u);
    z = r_u32(model + 28u);
    y = 0u - y;
    x += r_u32(body + 388u);
    y += r_u32(body + 392u);
    z += r_u32(body + 396u);
    position[0] = (sint32)x;
    position[1] = (sint32)y;
    position[2] = (sint32)z;
    sub_800DC8AC(model, 0u, sf_draft_guest_address(position));
}

sint32 sub_80017530(uint32 text, sint32 width)
{
    uint8 window;
    uint16 item;
    FUNCTION_MARKER(0x80017530u, "SCUS_942.40");
    window = (uint8)sub_80084998(0u - 140u, 0u - 6u, 280u, 25u);
    sub_80084CC0(window, 0);
    item = (uint16)sub_8008582C(window, text, width, 0);
    sub_80086E44(item, (sint8)255, (sint8)255, (sint8)255);
    sub_800861AC(item, 1u);
    return width;
}

uint32 sub_80017698(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80017698 (SCUS_942.40)\n");
    abort();
}

void sub_80017904(void)
{
    FUNCTION_MARKER(0x80017904u, "SCUS_942.40");
    if (!r_u8(0x80115CC9u) && !r_u8(0x80115CC8u))
        sub_80017890();
}

void sub_80017890(void)
{
    uint8 active;
    FUNCTION_MARKER(0x80017890u, "SCUS_942.40");
    if (r_u8(0x80115CC9u))
        return;
    active = r_u8(0x80115CC8u);
    w_u8(0x80115CC9u, 1u);
    if (!active)
    {
        uint32 length = (uint32)sub_800EC8A4(r_u32(0x801162DCu));
        sub_80017530(r_u32(0x801162DCu), (sint32)((length << 1) + 224u));
    }
    sub_80017844();
    sub_80016834((sint32)0x8001793Cu, 0, 0);
}

sint32 sub_80017844(void)
{
    uint8 active;
    FUNCTION_MARKER(0x80017844u, "SCUS_942.40");
    active = r_u8(0x80115CCAu);
    if (active)
        return active;
    w_u8(0x80115CCAu, 1u);
    sub_8003CE88();
    sub_80044848(0);
    return sub_800CA780(1u, 8u, (sint32)0x80017778u);
}

uint32 sub_80017FF0(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80017FF0 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80018BCC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80018BCC (SCUS_942.40)\n");
    abort();
}

sint32 sub_80018CFC(uint32 a1, sint32 a2, uint32 a3, uint32 a4)
{
    fprintf(stderr, "Untranslated native boundary sub_80018CFC (SCUS_942.40)\n");
    abort();
}

uint32 sub_80018EF4(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80018EF4 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80019580(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80019580 (SCUS_942.40)\n");
    abort();
}

sint32 sub_8001CBD0(uint8 a1, sint32 a2, sint8 a3)
{
    fprintf(stderr, "Untranslated native boundary sub_8001CBD0 (SCUS_942.40)\n");
    abort();
}

sint32 sub_8001CC64(uint8 a1, sint32 a2, uint32 a3, sint32 a4, sint8 a9)
{
    uint8 active = a1, flag = (uint8)a9;
    uint32 result, camera, selected;
    sint32 position[3];
    FUNCTION_MARKER(0x8001CC64u, "SCUS_942.40");
    result = sub_80020990(sf_draft_guest_address(&active), 4u, a3, (uint32)a4);
    if (!(uint8)result)
        return 1;
    if (a2)
        w_u32(0x80119194u, (uint32)a2);
    if (!a3)
    {
        camera = r_u32(SF_DRAFT_GP + 284u);
        position[0] = (sint32)r_u32(r_u32(r_u32(camera)) + 20u);
        position[1] = (sint32)r_u32(r_u32(r_u32(camera)) + 24u);
        position[2] = (sint32)r_u32(r_u32(r_u32(camera)) + 28u);
        position[1] = (sint32)(0u - (uint32)position[1]);
        a3 = sf_draft_guest_address(position);
    }
    sub_800DC8AC(0x801191C8u, 0, (sint32)a3);
    w_u32(0x801191A0u, 0x801191C8u);
    result = (uint32)sub_8001C780(4, (sint8)active, (sint32)sf_draft_guest_address(&flag), sf_draft_guest_address(&selected));
    if ((uint8)result == 1u)
        sub_8001B584((sint32)selected, active, (sint8)flag);
    sub_8001C838(4, (sint8)active);
    return 1;
}

uint32 sub_8001D1F0(uint8 enabled, uint32 entity, uint32 other, uint8 flag)
{
    sint32 camera_mode;
    FUNCTION_MARKER(0x8001D1F0u, "SCUS_942.40");
    if ((uint8)sub_8001C780(11, (sint8)enabled, (sint32)sf_draft_guest_address(&flag), sf_draft_guest_address(&camera_mode)) == 1u)
    {
        if (entity)
            w_u32(0x80119194u, entity);
        if (other)
            w_u32(0x80119198u, other);
        sub_8001B584(camera_mode, enabled, (sint8)flag);
    }
    return (uint32)sub_8001C838(11, (sint8)enabled);
}

sint32 sub_80020210(void)
{
    FUNCTION_MARKER(0x80020210u, "SCUS_942.40");
    w_u32(0x801191F4u, 5u);
    return 5;
}

uint32 sub_80020224(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80020224 (SCUS_942.40)\n");
    abort();
}

void sub_80020724(uint32 slot, sint32 priority, sint32 type, uint32 payload, uint32 external_transform, uint32 position)
{
    uint32 selected = slot, candidate, index, a, b, c, d, transform, state, result;
    sint32 candidate_priority, selected_priority;
    FUNCTION_MARKER(0x80020724u, "SCUS_942.40");
    if (!priority || !type || !payload || (priority < 0 && !slot))
        return;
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
    a = sf_character_event_read(payload, 4u);
    b = sf_character_event_read(payload + 4u, 4u);
    c = sf_character_event_read(payload + 8u, 4u);
    d = sf_character_event_read(payload + 12u, 4u);
    w_u32(selected + 12u, a);
    w_u32(selected + 16u, b);
    w_u32(selected + 20u, c);
    w_u32(selected + 24u, d);
    if (external_transform)
        w_u32(selected + 28u, external_transform);
    else if (position)
    {
        transform = selected + 32u;
        state = r_u32(selected + 64u);
        w_u32(selected + 28u, transform);
        if (state)
            sub_800DC8AC(transform, 0, (sint32)position);
        else
        {
            a = sf_character_event_read(position, 4u);
            w_u32(selected + 52u, a);
            b = sf_character_event_read(position + 4u, 4u);
            transform = r_u32(selected + 28u);
            w_u32(transform + 24u, 0u - b);
            transform = r_u32(selected + 28u);
            c = sf_character_event_read(position + 8u, 4u);
            w_u32(transform + 28u, c);
        }
    }
    else
        w_u32(selected + 28u, 0u);
    result = (uint32)sub_800DE5A0(0x80119238u, 0, (sint32)selected);
    if (!(uint8)result)
    {
        result = (uint32)sub_800DE5E0(0x80119238u, (sint32)selected);
        w_u32(0x80119238u, result);
    }
}

uint32 sub_80020BC0(uint32 entity)
{
    uint32 result, owner, model, camera, body, linked, record, table, offset;
    uint32 auxiliary, vertices = 0u;
    sint32 index;
    uint32 matrix[8];
    sint16 angles[4];
    sint32 origin[4], transformed[4], rotation_offset[4];
    sint32 extension[4], start[4], middle[4];
    sint32 endpoint[4], displacement[4], direction[4];
    uint32 x, y, z;
    uint16 *halves = (uint16 *)matrix;
    FUNCTION_MARKER(0x80020BC0u, "SCUS_942.40");
    index = r_s32(0x801169D4u);
    result = r_u32(0x80115CCCu);
    owner = r_u32(result + 76u * (uint32)index + 52u);
    if (!owner)
        return result;
    model = r_u32(r_u32(owner + 8u) + 12u);
    camera = r_u32(0x80119204u);
    origin[0] = r_s32(model + 20u);
    origin[1] = r_s32(model + 24u);
    origin[2] = r_s32(model + 28u);
    origin[1] = (sint32)(0u - (uint32)origin[1]);
    sub_800DD950((sint32)camera, model, 0u, (sint32)sf_draft_guest_address(transformed));
    body = r_u32(owner + 12u);
    x = r_u32(body + 128u);
    y = r_u32(body + 132u);
    z = r_u32(body + 136u);
    (void)r_u32(body + 140u);
    x = r_u32(camera + 48u);
    y += r_u32(camera + 52u);
    z = r_u32(camera + 56u);
    (void)r_u32(camera + 60u);
    angles[1] = (sint16)y;
    angles[2] = (sint16)(uint16)(0u - z);
    angles[0] = (sint16)(uint16)(0u - x);
    sub_800EBE94(sf_draft_guest_address(angles), sf_draft_guest_address(matrix));
    halves[1] = (uint16)(0u - halves[1]);
    halves[3] = (uint16)(0u - halves[3]);
    halves[5] = (uint16)(0u - halves[5]);
    halves[7] = (uint16)(0u - halves[7]);
    sub_800EADF4(sf_draft_guest_address(matrix), camera + 32u, sf_draft_guest_address(rotation_offset));
    extension[0] = 0;
    extension[1] = 0;
    extension[2] = (sint32)(0u - r_u32(camera + 64u));
    sub_800EADF4(sf_draft_guest_address(matrix), sf_draft_guest_address(extension), sf_draft_guest_address(extension));
    start[0] = (sint32)((uint32)origin[0] + (uint32)transformed[0]);
    start[2] = (sint32)((uint32)origin[2] + (uint32)transformed[2]);
    start[1] = (sint32)((uint32)origin[1] + (uint32)transformed[1]);
    middle[0] = (sint32)((uint32)start[0] + (uint32)rotation_offset[0]);
    middle[1] = (sint32)((uint32)start[1] + (uint32)rotation_offset[1]);
    endpoint[0] = (sint32)((uint32)middle[0] + (uint32)extension[0]);
    endpoint[1] = (sint32)((uint32)middle[1] + (uint32)extension[1]);
    middle[2] = (sint32)((uint32)start[2] + (uint32)rotation_offset[2]);
    endpoint[2] = (sint32)((uint32)middle[2] + (uint32)extension[2]);
    for (index = 0; index < 3; ++index)
    {
        displacement[index] = (sint32)((uint32)endpoint[index] - (uint32)start[index]);
        direction[index] = (sint32)((uint32)middle[index] - (uint32)endpoint[index]);
    }
    sub_800C720C(sf_draft_guest_address(direction), sf_draft_guest_address(direction));
    /* TODO Original fourth words are unwritten; native vector padding is zero */
    start[3] = 0;
    endpoint[3] = 0;
    sub_800959EC(sf_draft_guest_address(start), sf_draft_guest_address(displacement), sf_draft_guest_address(direction), sf_draft_guest_address(endpoint));
    sub_80017140(r_s16(entity + 2u), sf_draft_guest_address(&auxiliary), sf_draft_guest_address(&vertices));
    if (vertices)
    {
        index = (sint32)(r_u32(vertices) - 1u);
        offset = (uint32)index << 3;
        if (index >= 0)
        {
            w_u16(r_u32(vertices + 4u) + offset, (uint16)endpoint[0]);
            w_u16(r_u32(vertices + 4u) + offset + 2u, (uint16)endpoint[1]);
            w_u16(r_u32(vertices + 4u) + offset + 4u, (uint16)endpoint[2]);
        }
    }
    index = r_s16(entity + 2u);
    table = r_u32(0x80115CCCu);
    linked = r_u32(table + 76u * (uint32)index + 48u);
    result = linked << 2;
    if (linked == 0xFFFFFFFFu)
        return result;
    result = table + 76u * linked;
    record = r_u32(result + 52u);
    if (!record)
        return result;
    result = r_u32(record + 12u);
    if (!result)
        return result;
    result = (uint32)sub_80017140(r_s16(record + 2u), sf_draft_guest_address(&auxiliary), sf_draft_guest_address(&vertices));
    if (vertices)
    {
        result = r_u32(vertices) - 1u;
        offset = result << 3;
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
            count = (sint32)((uint32)sub_80022994((sint32)source) - 1u);
            if (previous >= count)
                previous = (sint32)((uint32)sub_80022994((sint32)source) - 1u);
        }
        else
        {
            previous = (sint32)((uint32)current - 1u);
            if (previous < 0)
                previous = 0;
        }
    }
    sub_800229F0((sint32)source, previous, sf_draft_guest_address(first));
    sub_800229F0((sint32)source, current, sf_draft_guest_address(second));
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
    sub_800E0220(sf_draft_guest_address(first), sf_draft_guest_address(position), sf_draft_guest_address(&distance));
    sub_800E0220(sf_draft_guest_address(first), sf_draft_guest_address(second), sf_draft_guest_address(&length));
    sub_800229F0((sint32)follower, previous, sf_draft_guest_address(first));
    sub_800229F0((sint32)follower, current, sf_draft_guest_address(second));
    if (length)
    {
        for (index = 0; index < 3; ++index)
        {
            product = (sint32)(((uint32)second[index] - (uint32)first[index]) * (uint32)distance);
            if (length == -1 && (uint32)product == 0x80000000u)
            {
                static const uint32 overflow_sites[3] = {0x80021134u, 0x80021180u, 0x800211CCu};
                sf_native_arithmetic_exception(0x80020F48u, overflow_sites[index]);
            }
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

uint32 sub_800224AC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800224AC (SCUS_942.40)\n");
    abort();
}

uint32 sub_80023130(uint32 entity, uint32 request, uint32 mode, uint32 complete_output, uint32 changed_output)
{
    uint32 body, result;
    uint8 *complete = SF_DRAFT_PTR(uint8, complete_output);
    uint8 *changed = SF_DRAFT_PTR(uint8, changed_output);
    FUNCTION_MARKER(0x80023130u, "SCUS_942.40");
    if (!entity || !(body = r_u32(entity + 12u)))
    {
        *changed = 0u;
        *complete = 1u;
        return 0u;
    }
    result = (uint32)sub_80022994((sint32)entity);
    if (r_u32(body + 356u) == result - 1u && r_u32(body + 364u) == 1u)
    {
        *changed = 0u;
        *complete = 1u;
        return 1u;
    }
    result = sub_80022D10(entity, request, mode, 1u, -1, -1, changed_output);
    *complete = *changed;
    return result & 0xFFu;
}

uint32 sub_80024190(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80024190 (SCUS_942.40)\n");
    abort();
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
    if (r_u32(SF_DRAFT_GP + 3480u) != 2u)
        return 2u;
    block = sub_8003A02C(0);
    model = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 28u);
    sub_800CD15C((sint32)model, block, (sint32)sf_draft_guest_address(vector));
    block = sub_8003A02C(1);
    model = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 4u);
    return (uint32)sub_800CD15C((sint32)model, block, (sint32)sf_draft_guest_address(vector));
}

void sub_80024C8C(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_80024C8C (SCUS_942.40)\n");
    abort();
}

sint32 sub_80027094(uint32 a1, uint32 a2, sint32 a3, sint32 a4, uint32 output)
{
    fprintf(stderr, "Untranslated native boundary sub_80027094 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8002A890(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8002A890 (SCUS_942.40)\n");
    abort();
}

void sub_8002AF78(sint32 entity)
{
    FUNCTION_MARKER(0x8002AF78u, "SCUS_942.40");
    if (!r_u8(0x8011692Cu))
        sub_80029F74(0x8010B694u, 2u, 29u, (uint32)entity);
}

sint32 sub_8002BA08(sint32 a1, sint32 a2)
{
    uint32 entity = (uint32)a1, table, limits, linked, cursor, ordinal = 0xFFFFFFFFu;
    uint32 model, flags, record, owner, type_index, types, script, result, args[3];
    sint32 identity, current, bound, type;
    FUNCTION_MARKER(0x8002BA08u, "SCUS_942.40");
    identity = r_s16(entity + 2u);
    current = r_s16(0x80116946u);
    table = r_u32(0x80115CCCu);
    limits = r_u32(0x80116A60u);
    linked = r_u32(table + 76u * (uint32)identity + 48u);
    cursor = limits + 15u * (uint32)current + 143u;
    if (a2)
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
                sub_800C67CC(script, (sint32)linked);
            else
            {
                args[0] = script;
                args[1] = linked;
                args[2] = (uint8)a2;
                sf_draft_call(0x800C6AC0u, 3u, args);
            }
        }
        cursor += 1u;
        ordinal += 1u;
    }
}

sint32 sub_8002C264(uint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_8002C264 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8002CFAC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8002CFAC (SCUS_942.40)\n");
    abort();
}

uint32 sub_8002DE00(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8002DE00 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8002FF6C(sint32 actor)
{
    uint32 position[4], direction[4], first[4], second[4], request[13], words[4];
    uint32 mode, kind, camera, active_first, active_second, source, hit, sound, index, count, destination;
    sint32 previous;
    FUNCTION_MARKER(0x8002FF6Cu, "SCUS_942.40");
    mode = r_u32(SF_DRAFT_GP + 536u);
    kind = r_u32(0x80115FB8u);
    if (mode - 2u < 2u || mode == 4u)
    {
        camera = r_u32(0x80115D84u);
        position[0] = r_u32(r_u32(r_u32(camera)) + 20u);
        position[1] = r_u32(r_u32(r_u32(camera)) + 24u);
        position[2] = r_u32(r_u32(r_u32(camera)) + 28u);
        position[1] = 0u - position[1];
        direction[0] = (uint32)(sint32)r_s16(r_u32(r_u32(camera)) + 4u);
        direction[1] = (uint32)(sint32)r_s16(r_u32(r_u32(camera)) + 10u);
        direction[2] = (uint32)(sint32)r_s16(r_u32(r_u32(camera)) + 16u);
        direction[1] = 0u - direction[1];
        position[3] = sf_native_target_query_input(actor, camera, 8u);
        direction[3] = sf_native_target_query_input(actor, camera, 9u);
        request[0] = sf_draft_guest_address(position);
        request[1] = sf_native_target_query_input(actor, camera, 10u);
        request[2] = (uint32)actor;
        request[3] = 0u;
        request[4] = sf_draft_guest_address(direction);
        request[5] = sf_native_target_query_input(actor, camera, 11u);
        request[6] = 6400u;
        request[7] = 0x8011665Cu;
        request[8] = 0x80119550u;
        request[9] = 0x80119560u;
        request[10] = 0u;
        request[11] = 0x80116660u;
        request[12] = 0x801195C0u;
        sub_8003A7FC((sint32)sf_draft_guest_address(request));
    }
    else
    {
        camera = r_u32(0x80115D84u);
        active_first = r_u32(camera + 0x94Cu);
        first[0] = r_u32(camera + 0x984u);
        if (active_first)
        {
            first[1] = r_u32(camera + 0x988u);
            first[2] = r_u32(camera + 0x98Cu);
            first[3] = r_u32(camera + 0x990u);
        }
        if (kind - 19u < 2u)
        {
            direction[0] = first[0];
            direction[1] = active_first ? first[1] : sf_native_target_query_input(actor, camera, 1u);
            direction[2] = active_first ? first[2] : sf_native_target_query_input(actor, camera, 2u);
            direction[3] = active_first ? first[3] : sf_native_target_query_input(actor, camera, 3u);
            sub_800189FC((sint32)r_u32(0x80115D84u), 0, 1, 1);
            camera = r_u32(0x80115D84u);
            position[0] = r_u32(camera + 0xD1Cu);
            position[1] = r_u32(camera + 0xD20u);
            position[2] = r_u32(camera + 0xD24u);
            position[3] = r_u32(camera + 0xD28u);
        }
        else
        {
            camera = r_u32(0x80115D84u);
            active_second = r_u32(camera + 0xA90u);
            second[0] = r_u32(camera + 0xAC8u);
            if (active_second)
            {
                second[1] = r_u32(camera + 0xACCu);
                second[2] = r_u32(camera + 0xAD0u);
                second[3] = r_u32(camera + 0xAD4u);
            }
            direction[0] = first[0] - second[0];
            direction[1] = (active_first ? first[1] : sf_native_target_query_input(actor, camera, 1u))
                - (active_second ? second[1] : sf_native_target_query_input(actor, camera, 5u));
            direction[2] = (active_first ? first[2] : sf_native_target_query_input(actor, camera, 2u))
                - (active_second ? second[2] : sf_native_target_query_input(actor, camera, 6u));
            camera = r_u32(0x80115D84u);
            position[0] = r_u32(r_u32(r_u32(camera)) + 20u);
            position[1] = r_u32(r_u32(r_u32(camera)) + 24u);
            position[2] = r_u32(r_u32(r_u32(camera)) + 28u);
            position[1] = 0u - position[1];
            position[3] = sf_native_target_query_input(actor, camera, 8u);
            direction[3] = sf_native_target_query_input(actor, camera, 9u);
        }
        request[0] = sf_draft_guest_address(position);
        request[1] = sf_native_target_query_input(actor, camera, 10u);
        request[2] = (uint32)actor;
        request[3] = 0u;
        request[4] = sf_native_target_query_input(actor, camera, 12u);
        request[5] = sf_draft_guest_address(direction);
        request[6] = 6400u;
        request[7] = 0x8011665Cu;
        request[8] = 0x80119550u;
        request[9] = 0x80119560u;
        request[10] = 0u;
        request[11] = 0x80116660u;
        request[12] = 0x801195C0u;
        sub_8003A8BC((sint32)sf_draft_guest_address(request));
        sub_8007E848(actor, 0x80119550u, 0u, 0u);
    }
    sub_8002FD18((sint32)kind);
    sound = r_u16(SF_DRAFT_GP + 560u);
    if (sound != 65535u)
    {
        if (!sub_80086104(sound))
            w_u16(SF_DRAFT_GP + 560u, 65535u);
        else if (r_s16(SF_DRAFT_GP + 556u) == -1 || !(r_u32(SF_DRAFT_GP + 552u) & 1u))
        {
            sub_80086018(r_u16(SF_DRAFT_GP + 560u));
            w_u16(SF_DRAFT_GP + 560u, 65535u);
        }
    }
    hit = r_u32(0x801168F0u);
    if (!hit)
        w_u8(SF_DRAFT_GP + 2548u, 1u);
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
        if (r_u16(SF_DRAFT_GP + 560u) != 65535u && r_u32(0x80119578u) == 1u)
        {
            previous = -1;
            if (r_u32(hit + 8u) == 1u)
                previous = (sint32)(r_u16(r_u32(hit + 72u) + 20u) & 1023u);
            /* The original presence branch tests constant address 80119570 */
            if (r_u32(0x80119578u) == 1u)
            {
                if (previous != (sint32)(r_u16(r_u32(0x801195B8u) + 20u) & 1023u))
                {
                    sub_80086018(r_u16(SF_DRAFT_GP + 560u));
                    w_u16(SF_DRAFT_GP + 560u, 65535u);
                }
            }
            else if (previous != -1)
            {
                sub_80086018(r_u16(SF_DRAFT_GP + 560u));
                w_u16(SF_DRAFT_GP + 560u, 65535u);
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
        w_u32(SF_DRAFT_GP + 2544u, (uint32)r_s16(r_u32(r_u32(0x801168F0u) + 76u) + 2u) & 63u);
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
    w_u32(SF_DRAFT_GP + 572u, count);
    return count;
}

uint32 sub_80030684(void)
{
    uint32 origin[4], target[3], delta[3], words[3], args[3];
    uint32 root, source, object, effect, table, node, index, count, value, callback, flags;
    sint32 kind, amount, identity, selected, result, distance, mode;
    sint16 sender, receiver, reason;
    FUNCTION_MARKER(0x80030684u, "SCUS_942.40");
    root = r_u32(0x80116B9Cu);
    source = r_u32(root + 12u);
    root = r_u32(0x80116B9Cu);
    origin[0] = r_u32(source);
    origin[1] = r_u32(source + 4u);
    origin[2] = r_u32(source + 8u);
    origin[3] = r_u32(source + 12u);
    effect = r_u32(root + 20u);
    kind = (sint32)r_u32(0x80115FB8u);
    words[0] = r_u32(0x80119550u);
    words[1] = r_u32(0x80119554u);
    words[2] = r_u32(0x80119558u);
    w_u32(effect + 100u, words[0]);
    w_u32(effect + 104u, words[1]);
    w_u32(effect + 108u, words[2]);
    w_u32(effect + 112u, r_u32(0x8011955Cu));
    effect = r_u32(r_u32(0x80116B9Cu) + 20u);
    words[0] = r_u32(0x80119560u);
    words[1] = r_u32(0x80119564u);
    words[2] = r_u32(0x80119568u);
    w_u32(effect + 132u, words[0]);
    w_u32(effect + 136u, words[1]);
    w_u32(effect + 140u, words[2]);
    w_u32(effect + 144u, r_u32(0x8011956Cu));
    amount = 0;
    count = r_u32(SF_DRAFT_GP + 572u);
    index = 0u;
    table = 0x8012FCC8u;
    while (index < count)
    {
        node = r_u32(table);
        table += 4u;
        sender = r_s16(0x80116AB0u);
        value = r_u32(0x8010C398u + 32u * (uint32)kind);
        receiver = r_s16(node + 2u);
        sub_80069CB0(sender, sender, receiver, (sint16)((value >> 6) & 1023u), 2194u);
        count = r_u32(SF_DRAFT_GP + 572u);
        index += 1u;
    }
    if (kind == 16)
        return (uint32)sub_80050724((sint32)r_u32(0x80116AB0u), 0x80119550u);
    if (r_u8(SF_DRAFT_GP + 2548u))
    {
        root = r_u32(0x80116B9Cu);
        w_u16(r_u32(root + 20u) + 96u, 25u);
        sub_8004E1F0((sint32)root, 0x80119550u);
        goto decrease_counter;
    }
    if (kind == 19)
        return sub_8006AAF0((sint32)r_u32(0x80116AB0u), 0x80119550u, 1u);
    if (kind == 20)
    {
        args[0] = r_u32(0x80116AB0u);
        args[1] = 0x80119550u;
        args[2] = 1u;
        return sf_draft_call(0x8006AE14u, 3u, args);
    }
    if (r_u32(0x80119578u) != 1u)
    {
        delta[0] = origin[0] - r_u32(0x80119550u);
        delta[1] = origin[1] - r_u32(0x80119554u);
        value = r_u32(0x80119558u);
        mode = (sint32)r_u32(SF_DRAFT_GP + 2544u);
        delta[2] = origin[2] - value;
        if (!mode)
            w_u32(SF_DRAFT_GP + 2544u, (uint32)(sint32)r_s16(0x80116A20u));
        root = r_u32(0x80116B9Cu);
        mode = (sint32)r_u32(SF_DRAFT_GP + 2544u);
        identity = (sint32)r_u32(0x80116AB0u);
        w_u16(r_u32(root + 20u) + 96u, (uint16)mode);
        value = sub_80039F84((uint32)mode);
        if (value)
            sub_800CCDD0((sint32)0x80119550u, (sint32)0x80119560u,
                (sint32)sf_draft_guest_address(delta), value, 0);
        sub_80069A40(identity, 0x80119550u, (sint32)0x80119560u, sf_draft_guest_address(delta), mode);
        goto decrease_counter;
    }
    /* The original branch tests constant address 80119570 */
    selected = (sint32)(r_u16(r_u32(0x801195B8u) + 20u) & 1023u);
    object = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)selected + 52u);
    if (r_u8(object + 34u) == 2u)
    {
        flags = r_u32(SF_DRAFT_GP + 552u);
        if (flags)
        {
            if (r_s16(r_u32(object + 24u) + 8u) == 32767)
                amount = -(sint32)((r_u32(0x8010C398u + 32u * (uint32)kind) >> 6) & 1023u);
            else
            {
                callback = r_u32(0x80116B0Cu);
                if (callback)
                {
                    args[0] = (uint32)(sint32)r_s16(object + 2u);
                    args[1] = flags;
                    sf_draft_call(callback, 2u, args);
                }
                flags = r_u32(SF_DRAFT_GP + 552u);
                if (flags & 1u)
                    amount = (sint32)((r_u32(0x8010C398u + 32u * (uint32)kind) >> 1) & 0x7FE0u);
                else if (flags & 0x6000u)
                {
                    value = r_u32(0x8010C398u + 32u * (uint32)kind);
                    identity = r_s16(object + 2u);
                    selected = (sint32)r_u32(0x80116AB0u);
                    amount = (sint32)((value >> 6) & 1023u);
                    if (identity == selected || (r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity + 36u) & 0x4000u))
                        amount = -amount;
                }
                else if (flags & 0x8000u)
                    sub_80050D1C((sint32)r_u32(0x80116AB0u), 0x80119550u, (sint32)0x80119560u, 0xC0FFFF);
                else
                    amount = (sint32)(r_u16(0x8010C39Au + 32u * (uint32)kind) & 1023u);
            }
        }
        else
        {
            selected = r_s16(SF_DRAFT_GP + 558u);
            if (selected >= 0)
            {
                node = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)selected + 52u);
                identity = (sint32)r_u32(0x80116AB0u);
                source = r_u32(node + 12u);
                sub_80057EF0(1, identity, (sint32)source, 480);
            }
        }
    }
    else
    {
        target[0] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 20u);
        target[1] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 24u);
        value = r_u32(r_u32(r_u32(object + 8u) + 12u) + 28u);
        target[1] = 0u - target[1];
        target[2] = value;
        sub_800E0364(sf_draft_guest_address(origin), sf_draft_guest_address(target), sf_draft_guest_address(&distance));
        if (distance < 961)
            amount = (sint32)((r_u32(0x8010C398u + 32u * (uint32)kind) >> 6) & 1023u);
        else
            amount = (sint32)(r_u16(0x8010C39Au + 32u * (uint32)kind) & 1023u);
    }
    result = (sint32)((uint32)kind << 5);
    if (!amount)
        return (uint32)result;
    value = (r_u32(0x8010C398u + 32u * (uint32)kind) >> 6) & 1023u;
    if ((sint32)value < amount)
    {
        sender = r_s16(0x80116AB0u);
        receiver = r_s16(object + 2u);
        reason = 89;
        amount = 32767;
    }
    else
    {
        reason = (sint16)sub_80046A3C(kind);
        amount = (sint16)amount;
        sender = r_s16(0x80116AB0u);
        receiver = r_s16(object + 2u);
    }
    sub_80069CB0(sender, sender, receiver, (sint16)amount, (uint16)reason);
    if (r_u8(object + 34u) != 2u)
        return 2u;
    value = r_u32(0x80116938u);
    result = (sint32)value < 0 ? 1 : (sint32)(value + 1u);
    w_u32(0x80116938u, (uint32)result);
    return (uint32)result;
decrease_counter:
    value = r_u32(0x80116938u);
    result = (sint32)value > 0 ? -1 : (sint32)(value - 1u);
    w_u32(0x80116938u, (uint32)result);
    return (uint32)result;
}

sint32 sub_800354E8(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800354E8 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8003A02C(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_8003A02C (SCUS_942.40)\n");
    abort();
}

sint32 sub_8003B138(uint32 a1, sint32 a2, sint16 a3, sint32 a4)
{
    fprintf(stderr, "Untranslated native boundary sub_8003B138 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8003C718(void)
{
    uint32 i;
    uint32 packet;
    FUNCTION_MARKER(0x8003C718u, "SCUS_942.40");
    sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), 0x8011BB44u);
    sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), 0x8011BB68u);
    sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), 0x8011BBD4u);
    for (i = 0; i < 5u; ++i)
        sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), 0x8011BBF8u + 24u * i);
    for (i = 0; i < 6u; ++i)
    {
        packet = 0x8011B904u + 36u * i;
        if (r_u32(packet))
            sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), packet);
        packet = 0x8011BA0Cu + 48u * i;
        if (r_u32(packet))
            sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), packet);
    }
    for (i = 0; i < 2u; ++i)
    {
        packet = 0x8011BB8Cu + 36u * i;
        if (r_u32(packet))
            sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), packet);
    }
    if (r_u32(0x8011B9DCu))
        sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), 0x8011B9DCu);
    sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), 0x8011B318u);
    if (r_u32(0x8011B33Cu))
        sub_800C7BF8(r_u32(SF_DRAFT_GP + 3376u), 0x8011B33Cu);
    w_u32(0x80135E08u, 0x04000400u);
    w_u32(0x80135E0Cu, 0x04000400u);
    w_u32(0x80135E10u, 0x04000400u);
    w_u32(0x80135E14u, 0x04000400u);
    return 0x04000400u;
}

uint32 sub_8003CDCC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8003CDCC (SCUS_942.40)\n");
    abort();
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

uint32 sub_8003EE3C(const sint32 *position, sint32 changed, sint32 kind)
{
    uint32 packet, first, second, depth, scale_bits, x, y;
    sint32 index, distance, scale, horizontal, product, vertical, half, quarter, sixth, result;
    FUNCTION_MARKER(0x8003EE3Cu, "SCUS_942.40");
    packet = 0x8011C3F0u;
    for (index = 0; index < 12; ++index)
    {
        first = r_u32(packet - 128u);
        depth = r_u32(packet - 140u);
        second = r_u32(packet - 124u);
        w_u32(packet + 16u, first);
        w_u32(packet + 20u, second);
        w_u32(packet + 4u, depth + 4u);
        packet -= 24u;
    }
    packet = 0x8011C2D0u;
    for (index = 0; index < 6; ++index)
    {
        if (changed)
        {
            first = r_u32(packet - 176u);
            depth = r_u32(packet - 188u);
            second = r_u32(packet - 172u);
            w_u32(packet + 16u, first);
            w_u32(packet + 20u, second);
            w_u32(packet + 4u, depth + 4u);
        }
        else
        {
            w_u32(packet + 20u, 0x04000400u);
            w_u32(packet + 16u, 0x04000400u);
        }
        packet -= 24u;
    }
    distance = position[2];
    if (distance <= 0)
    {
        packet = 0x8011C138u;
        for (index = 0; index < 12; ++index)
        {
            w_u32(packet + 20u, 0x04000400u);
            w_u32(packet + 16u, 0x04000400u);
            packet += 24u;
        }
        return 0u;
    }
    scale = 30 * (sint32)r_u16(r_u32(r_u32(0x80115D84u)) + 4u) / distance;
    if (scale < 4)
        scale = 4;
    scale_bits = r_u32(SF_DRAFT_GP + 2572u);
    horizontal = (sint32)((uint32)scale * scale_bits) / 4;
    product = (sint32)((uint32)horizontal * scale_bits);
    if (product < 0)
        product = (sint32)((uint32)product + 3u);
    vertical = product >> 2;
    half = (sint32)((uint32)vertical + ((uint32)product >> 31)) >> 1;
    quarter = (half - ((sint32)((uint32)vertical + ((uint32)product >> 31)) >> 31)) >> 1;
    sixth = half / 6;
    x = (uint32)position[0];
    y = (uint16)position[1];
    w_u32(0x8011C148u, ((x + ((0u - 2u * (uint32)horizontal))) & 65535u) | ((y + (0)) << 16));
    x = (uint32)position[0];
    y = (uint16)position[1];
    w_u32(0x8011C14Cu, ((x + ((0u - (uint32)horizontal))) & 65535u) | ((y + (0)) << 16));
    x = (uint32)position[0];
    y = (uint16)position[1];
    w_u32(0x8011C160u, ((x + ((uint32)horizontal)) & 65535u) | ((y + (0)) << 16));
    x = (uint32)position[0];
    y = (uint16)position[1];
    w_u32(0x8011C164u, ((x + (2 * (uint32)horizontal)) & 65535u) | ((y + (0)) << 16));
    y = (uint32)position[1];
    x = (uint16)position[0];
    w_u32(0x8011C178u, ((x + (0)) & 65535u) | ((y + ((0u - (uint32)vertical))) << 16));
    y = (uint32)position[1];
    x = (uint16)position[0];
    w_u32(0x8011C17Cu, ((x + (0)) & 65535u) | ((y + ((0u - (uint32)half))) << 16));
    y = (uint32)position[1];
    x = (uint16)position[0];
    w_u32(0x8011C190u, ((x + (0)) & 65535u) | ((y + ((uint32)half)) << 16));
    y = (uint32)position[1];
    x = (uint16)position[0];
    w_u32(0x8011C194u, ((x + (0)) & 65535u) | ((y + ((uint32)vertical)) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C1A8u, ((x + ((0u - (uint32)horizontal))) & 65535u) | ((y + ((0u - (uint32)half))) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C1ACu, ((x + ((uint32)horizontal)) & 65535u) | ((y + ((0u - (uint32)half))) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C1C0u, ((x + ((0u - (uint32)horizontal))) & 65535u) | ((y + ((uint32)half)) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C1C4u, ((x + ((uint32)horizontal)) & 65535u) | ((y + ((uint32)half)) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C1D8u, ((x + ((0u - (uint32)horizontal))) & 65535u) | ((y + ((0u - (uint32)half))) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C1DCu, ((x + ((0u - (uint32)horizontal))) & 65535u) | ((y + ((0u - (uint32)quarter))) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C1F0u, ((x + ((0u - (uint32)horizontal))) & 65535u) | ((y + ((uint32)half)) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C1F4u, ((x + ((0u - (uint32)horizontal))) & 65535u) | ((y + ((uint32)quarter)) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C208u, ((x + ((uint32)horizontal)) & 65535u) | ((y + ((0u - (uint32)half))) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C20Cu, ((x + ((uint32)horizontal)) & 65535u) | ((y + ((0u - (uint32)quarter))) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C220u, ((x + ((uint32)horizontal)) & 65535u) | ((y + ((uint32)half)) << 16));
    x = (uint32)position[0];
    y = (uint32)position[1];
    w_u32(0x8011C224u, ((x + ((uint32)horizontal)) & 65535u) | ((y + ((uint32)quarter)) << 16));
    y = (uint32)position[1];
    x = (uint16)position[0];
    w_u32(0x8011C238u, ((x + (0)) & 65535u) | ((y + ((0u - (uint32)sixth))) << 16));
    y = (uint32)position[1];
    x = (uint16)position[0];
    w_u32(0x8011C23Cu, ((x + (0)) & 65535u) | ((y + ((uint32)sixth)) << 16));
    x = (uint32)position[0];
    y = (uint16)position[1];
    w_u32(0x8011C250u, ((x + ((0u - (uint32)(horizontal / 8)))) & 65535u) | ((y + (0)) << 16));
    x = (uint32)position[0];
    y = (uint16)position[1];
    w_u32(0x8011C254u, ((x + ((uint32)(horizontal / 8))) & 65535u) | ((y + (0)) << 16));
    result = (sint32)((uint32)(position[2] >> 3) + (uint32)kind - 18u);
    if (result < 0)
        result = 0;
    packet = 0x8011C240u;
    for (index = 0; index < 12; ++index)
    {
        w_u32(packet + 4u, (uint32)result);
        packet -= 24u;
    }
    return (uint32)result;
}

uint32 sub_8004024C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8004024C (SCUS_942.40)\n");
    abort();
}

uint32 sub_8004027C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8004027C (SCUS_942.40)\n");
    abort();
}

uint32 sub_80040328(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80040328 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800404D0(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800404D0 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80040548(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80040548 (SCUS_942.40)\n");
    abort();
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
        first = (uint32)(sint32)r_s16(SF_DRAFT_GP + 710u);
        second = (uint32)(sint32)r_s16(SF_DRAFT_GP + 714u);
        x = (uint32)(sint32)r_s16(SF_DRAFT_GP + 708u) - 27u;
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
    w_u32(SF_DRAFT_GP + 736u, base);
    if (!base)
        sub_800DDC34(1, 0u, 0x80011CC4u, 3149);
    source = sub_80039F60(53);
    base = r_u32(SF_DRAFT_GP + 736u);
    sf_native_interface_copy44(base + 176u, source);
    sf_native_interface_copy44(base, base + 176u);
    source = sub_80039F60(52);
    base = r_u32(SF_DRAFT_GP + 736u);
    sf_native_interface_copy44(base + 132u, source);
    sf_native_interface_copy44(base + 44u, base + 132u);
    source = sub_80039F60(51);
    base = r_u32(SF_DRAFT_GP + 736u);
    sf_native_interface_copy44(base + 88u, source);
    for (index = 0u; index < 5u; ++index)
    {
        source = r_u32(SF_DRAFT_GP + 3376u);
        base = r_u32(SF_DRAFT_GP + 736u);
        result = (uint32)sub_800DE5E0(source + 144u, (sint32)(base + 44u * index));
        base = r_u32(SF_DRAFT_GP + 736u);
        record = base + 44u * index;
        w_u32(record + 40u, result);
        w_u16(record + 4u, (uint16)x);
    }
    for (index = 0u; index < 8u; ++index)
    {
        source = r_u32(SF_DRAFT_GP + 3376u);
        base = r_u32(SF_DRAFT_GP + 740u);
        result = (uint32)sub_800DE5E0(source + 144u, (sint32)(base + 44u * index));
        base = r_u32(SF_DRAFT_GP + 740u);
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
        primitive = r_u32(SF_DRAFT_GP + 736u) + 44u * index;
        sub_800DE31C(primitive, 1);
        coordinate = r_s16(primitive + 6u);
        if (coordinate >= -255)
            w_u16(primitive + 6u, (uint16)((uint32)coordinate + delta));
    }
    for (index = 0u; index < 8u; ++index)
    {
        primitive = r_u32(SF_DRAFT_GP + 740u) + 44u * index;
        sub_800DE31C(primitive, 1);
        coordinate = r_s16(primitive + 4u);
        if (coordinate >= -255)
            w_u16(primitive + 4u, (uint16)((uint32)coordinate - delta));
    }
    return 0u;
}

uint32 sub_80044900(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80044900 (SCUS_942.40)\n");
    abort();
}

sint32 sub_80044968(sint32 a1, sint32 a2, sint32 a3)
{
    uint32 mode, packet, index, flags, sound_name, format, time, scheduled, square;
    sint32 width, height, upper, lower, vertical_upper, vertical_lower, spacing;
    sint32 vertical_offset, horizontal_offset, center, value, cycle, threshold, actor, result;
    uint8 state;
    char text[16];
    FUNCTION_MARKER(0x80044968u, "SCUS_942.40");
    mode = r_u32(SF_DRAFT_GP + 724u);
    if (mode == 2u)
    {
        width = (sint16)r_u16(SF_DRAFT_GP + 712u);
        height = r_s16(SF_DRAFT_GP + 714u);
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
    packet = r_u32(SF_DRAFT_GP + 736u);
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
    packet = r_u32(SF_DRAFT_GP + 740u);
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
    if (r_u32(SF_DRAFT_GP + 724u) == 3u)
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
        if (sub_80086104(r_u16(SF_DRAFT_GP + 796u)))
            sub_80086018(r_u16(SF_DRAFT_GP + 796u));
        w_u16(SF_DRAFT_GP + 796u, 0xFFFFu);
        w_u32(SF_DRAFT_GP + 792u, 0xFFFFFFFFu);
        w_u8(SF_DRAFT_GP + 801u, 0u);
    }
    else
    {
        scheduled = r_u32(SF_DRAFT_GP + 792u);
        if (scheduled == 0xFFFFFFFFu)
            w_u32(SF_DRAFT_GP + 792u, r_u32(0x801169A4u) + 10u);
        else
        {
            time = r_u32(0x801169A4u);
            if (scheduled == time)
            {
                state = r_u8(SF_DRAFT_GP + 686u);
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
                if (r_u8(SF_DRAFT_GP + 801u) != state)
                {
                    sound_name = r_u32(format);
                    w_u8(SF_DRAFT_GP + 801u, state);
                }
                if (sound_name)
                {
                    format = r_u32(0x801162D4u);
                    sub_800EC924(sf_draft_guest_address(text), format, sound_name);
                    if (sub_80086104(r_u16(SF_DRAFT_GP + 796u)))
                        sub_80086018(r_u16(SF_DRAFT_GP + 796u));
                    result = sub_8008582C(r_u8(SF_DRAFT_GP + 686u), sf_draft_guest_address(text), -1, 0);
                    w_u16(SF_DRAFT_GP + 796u, (uint16)result);
                }
                w_u32(SF_DRAFT_GP + 792u, 0xFFFFFFFEu);
            }
        }
    }
    result = r_u16(SF_DRAFT_GP + 798u);
    if (a3 != result)
    {
        w_u16(SF_DRAFT_GP + 798u, (uint16)a3);
        w_u8(SF_DRAFT_GP + 800u, 0u);
        return result;
    }
    result = r_u8(SF_DRAFT_GP + 800u);
    if (result)
        return result;
    square = (uint32)a3 * (uint32)a3;
    if (!square)
        sf_native_arithmetic_exception(0x80044968u, 0x80044DF8u);
    value = 683929 / (sint32)square;
    format = r_u32(0x801162D8u);
    w_u8(SF_DRAFT_GP + 800u, 1u);
    sub_800EC924(sf_draft_guest_address(text), format, value);
    return sub_8008582C(r_u8(SF_DRAFT_GP + 686u), sf_draft_guest_address(text), 50, 0);
}

uint32 sub_80044E68(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80044E68 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800459F8(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800459F8 (SCUS_942.40)\n");
    abort();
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

void sub_80046A74(sint32 a1, sint8 a2)
{
    uint32 actor = (uint32)a1, release = 0u, target = 0u, point, state, model, callback;
    uint32 flags, index, position[4], target_position[4], direction[4], rotated[4];
    uint32 orientation[4], output[3], distance, counter, next_counter, camera;
    uint64 converted;
    sint32 identity, candidate, slot, health;
    uint32 camera_active, special;
    FUNCTION_MARKER(0x80046A74u, "SCUS_942.40");
    if (!(uint8)a2)
    {
        w_u8(SF_DRAFT_GP + 3596u, 1u);
        release = 1u;
        goto release_target;
    }
    if (!r_s16(0x80116AE6u) && r_u8(SF_DRAFT_GP + 3596u))
    {
        flags = r_u32(0x80115E80u);
        w_u32(SF_DRAFT_GP + 864u, 0xFFFFFFFFu);
        w_u8(SF_DRAFT_GP + 3596u, 0u);
        if (flags && r_s16(SF_DRAFT_GP + 3384u) == -1)
        {
            point = sub_8002FC5C(sf_draft_guest_address(&candidate));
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
            w_u16(SF_DRAFT_GP + 3384u, (uint16)candidate);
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
            sub_80066D74(r_s16(SF_DRAFT_GP + 3384u));
            model = r_u32(0x80116B9Cu);
            callback = r_u32(SF_DRAFT_GP + 812u);
            w_u16(r_u32(model + 20u), (uint16)candidate);
            if (callback)
                sf_draft_call(callback, 1u, (const uint32[]){(uint32)(sint32)r_s16(target + 2u)});
            goto candidate_hits;
reject_candidate:
            w_u16(SF_DRAFT_GP + 3384u, 0xFFFFu);
            sub_8004D278(point);
            if (candidate >= 0 && sf_46a74_friendly(r_s16(sf_46a74_entity(candidate) + 2u)))
                sf_draft_call(0x80068720u, 0u, NULL);
candidate_hits:
            if (r_u32(0x80115EA4u))
            {
                for (index = 0u; index < r_u32(0x80115EA4u); ++index)
                {
                    identity = r_s16(r_u32(0x8012FCC8u + 4u * index) + 2u);
                    if (identity == 666 || sf_46a74_type(identity) != 109)
                        sf_46a74_initial_hit(identity);
                }
            }
        }
        else
        {
            state = r_u32(actor + 20u);
            identity = r_s16(state);
            if (identity >= 0 && r_s16(state + 88u) > 0 && r_s16(SF_DRAFT_GP + 3384u) == -1)
            {
                model = sf_46a74_entity(identity);
                if (r_u8(model + 34u) - 1u < 2u && r_s16(r_u32(model + 24u) + 8u) > 0 && !(r_u32(r_u32(model + 16u)) & 0x400u))
                {
                    point = r_u32(model + 28u);
                    if (!point || !(r_u32(point + 32u) & 2u))
                    {
                        identity = r_s16(r_u32(model + 20u));
                        if (identity >= 0 && (identity == 666 || sf_46a74_type(identity) != 2))
                        {
                            identity = r_s16(model + 2u);
                            if (sf_46a74_friendly(identity))
                                sf_draft_call(0x80068720u, 0u, NULL);
                            else
                            {
                                callback = r_u32(SF_DRAFT_GP + 812u);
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
                w_u16(SF_DRAFT_GP + 3384u, r_u16(target + 2u));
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
    identity = r_s16(SF_DRAFT_GP + 3384u);
    if (identity == -1)
        goto request_release;
    target = sf_46a74_entity(identity);
    model = r_u32(target + 28u);
    if (!model || !(r_u32(model + 32u) & 0x200u))
        goto request_release;
    if (r_s32(SF_DRAFT_GP + 864u) == -1)
    {
        if (r_s16(r_u32(target + 24u) + 8u) > 0)
        {
            sub_80028F3C(identity, 81);
            sub_80057EF0(1, r_s16(SF_DRAFT_GP + 3384u), 0, 3200);
            w_u32(SF_DRAFT_GP + 864u, 0u);
        }
        goto finish_update;
    }
    if (r_u32(0x80115E80u))
        sub_8003550C(-1, 0);
    else
    {
        identity = r_s16(SF_DRAFT_GP + 3384u);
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
        sub_800E027C(sf_draft_guest_address(position), sf_draft_guest_address(target_position), sf_draft_guest_address(&distance));
        direction[0] = position[0] - target_position[0];
        direction[1] = position[1] - target_position[1];
        direction[2] = position[2] - target_position[2];
        sub_800C720C(sf_draft_guest_address(direction), sf_draft_guest_address(direction));
        if (!direction[0] && !direction[1] && !direction[2])
        {
            /* TODO Bind the fourth direction word copied by the zero-vector helper */
            direction[3] = sf_native_grab_direction_input(actor, target);
        }
        sub_800E098C(sf_draft_guest_address(direction), (sint32)sf_draft_guest_address(orientation), sf_draft_guest_address(rotated));
        output[0] = (uint32)sub_800C6D4C((sint32)rotated[0], sf_46a74_scale(distance));
        output[1] = (uint32)sub_800C6D4C((sint32)rotated[1], sf_46a74_scale(distance));
        output[2] = (uint32)sub_800C6D4C((sint32)rotated[2], sf_46a74_scale(distance));
        sub_800E0220(sf_draft_guest_address(position), sf_draft_guest_address(target_position), sf_draft_guest_address(&distance));
        output[0] += position[0];
        output[2] += position[2];
        output[1] += position[1] + 160u;
        if (!(uint8)sub_8001C960(10) && !(uint8)sub_8001C960(5))
        {
            if (((sint32)distance < 321 && (sub_800EC8F4() & 1)) || ((sint32)distance < 481 && special))
                sub_8001D0AC(1u, actor, sf_draft_guest_address(output), 0x8011C968u, 1u);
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
    counter = r_u32(SF_DRAFT_GP + 864u);
    next_counter = counter + 1u;
    converted = sub_800FEFE4((sint32)counter);
    w_u32(SF_DRAFT_GP + 864u, next_counter);
    if (sub_800FEDD4((uint32)converted, (uint32)(converted >> 32), 0u, 0x403E0000u))
    {
        converted = sub_800FEFE4((sint32)next_counter);
        if (!sub_800FEDD4((uint32)converted, (uint32)(converted >> 32), 0u, 0x40468000u))
            sub_8004D044();
    }
    else
    {
        sub_8005898C(r_s16(SF_DRAFT_GP + 3384u));
        sub_80057EF0(1, r_s16(SF_DRAFT_GP + 3384u), 0, 16000);
        sub_80056698(r_s16(SF_DRAFT_GP + 3384u));
    }
    if (r_s16(SF_DRAFT_GP + 860u) == -1)
    {
        point = (uint32)sub_8006BC98(1, 25, (sint32)sf_46a74_entity(r_s16(SF_DRAFT_GP + 3384u)), 0);
        w_u16(SF_DRAFT_GP + 860u, (uint16)point);
    }
    sub_8007EFD0(sf_46a74_entity(r_s16(SF_DRAFT_GP + 3384u)));
    state = r_u32(actor + 20u);
    if (r_s16(state + 90u) != r_s16(SF_DRAFT_GP + 3384u) || (r_u32(state + 4u) & 2u))
        goto finish_update;
request_release:
    release = 1u;
finish_update:
    if (r_u8(SF_DRAFT_GP + 3596u))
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
        identity = r_s16(SF_DRAFT_GP + 3384u);
        if (identity != -1)
        {
            if (r_s16(r_u32(sf_46a74_entity(identity) + 24u) + 8u) > 0)
            {
                converted = sub_800FEFE4(r_s32(SF_DRAFT_GP + 864u));
                /* TODO Link the unrecorded four-word floating comparison */
                if ((sint32)sf_draft_call(0x800FF1A4u, 4u, (const uint32[]){(uint32)converted, (uint32)(converted >> 32), 0u, 0x403E0000u}) < 0)
                    sub_80028F3C(identity, 83);
                else
                {
                    sint16 owner = r_s16(actor + 2u);
                    sub_80069CB0(owner, owner, identity, 32767, 82u);
                }
            }
            w_u16(SF_DRAFT_GP + 3384u, 0xFFFFu);
        }
        sub_8003550C(0, 0);
        w_u32(SF_DRAFT_GP + 864u, 0xFFFFFFFFu);
    }
    identity = r_s16(SF_DRAFT_GP + 860u);
    if (identity != -1)
    {
        sub_8006BE10(1, identity);
        w_u16(SF_DRAFT_GP + 860u, 0xFFFFu);
    }
}

uint32 sub_8004AC64(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8004AC64 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8004D278(uint32 position)
{
    sint32 identity, distance;
    uint32 player = 0u, table, actor, mode, model, points, point, point_index = 0u, axis;
    uint32 selected[4], direction[3], token, result, magnitude, first, second, third, fourth, effect;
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
    w_u32(SF_DRAFT_GP + 2776u, actor);
    w_u8(SF_DRAFT_GP + 2788u, (uint8)mode);
    if (player)
    {
        model = r_u32(player + 8u);
        point_index = r_u8(SF_DRAFT_GP + 2780u);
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
            selected[axis] = sf_character_event_read(position + 4u * axis, 4);
    direction[0] = r_u32(0x8011CE88u) - selected[0];
    first = r_u32(0x8011CE8Cu);
    second = r_u32(0x8011CE90u);
    direction[1] = first - selected[1];
    direction[2] = second - selected[2];
    token = sf_draft_guest_address(direction);
    sub_800C720C(token, token);
    sub_800E0364(0x8011CE88u, sf_draft_guest_address(selected), sf_draft_guest_address(&distance));
    w_u16(SF_DRAFT_GP + 2764u, (uint16)(distance < 2561 ? distance / 20 : 128));
    w_u32(0x8011CEA8u, (uint32)((sint32)(0u - direction[0]) >> 4));
    w_u32(0x8011CEACu, (uint32)((sint32)(0u - direction[1]) >> 4));
    magnitude = (uint32)(distance >> 8);
    w_u16(SF_DRAFT_GP + 2756u, (uint16)magnitude);
    w_u32(0x8011CEB0u, (uint32)((sint32)(0u - direction[2]) >> 4));
    if (magnitude & 0x8000u)
        w_u16(SF_DRAFT_GP + 2756u, 0);
    magnitude = r_u16(SF_DRAFT_GP + 2756u);
    w_u32(SF_DRAFT_GP + 3348u, 0x100000u);
    w_u16(SF_DRAFT_GP + 2760u, (uint16)magnitude);
    if (player)
        selected[3] = sf_native_directed_effect_padding(player, point_index);
    sub_8004C354(sf_draft_guest_address(selected));
    sub_8004C5F0(1, 0xFFFFFFu);
    sub_8004C70C(0x8011CEA8u, 0, 0);
    effect = (uint32)sub_8004C0E8(32, 0);
    if (effect)
    {
        w_u8(effect + 35u, 10);
        w_u32(effect + 44u, 5u);
        w_u16(effect + 28u, 0);
        w_u16(effect + 26u, 0);
        w_u32(effect + 48u, 3u);
        sub_8004C7B0((sint32)effect, 32);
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
        w_u16(SF_DRAFT_GP + 3710u, 1);
        w_u32(SF_DRAFT_GP + 2772u, effect);
        sub_800DC8AC(actor, 0, (sint32)0x8011CE88u);
        sub_800CD624((sint32)0x8011CDD8u, 100, 0xFF0000);
        if (!r_u32(0x8011CDD8u))
            sub_800CD630(0x8011CDD8u);
    }
    actor = r_u32(0x80116B9Cu);
    model = r_u32(actor + 20u);
    result = r_u16(model + 96u);
    w_u8(SF_DRAFT_GP + 2784u, (uint8)result);
    return result;
}

sint32 sub_8004F048(sint32 a1, sint32 a2, uint32 a3, sint32 a4)
{
    uint32 entity = 0u, mode = 0u, origin[4], direction[3];
    uint32 camera_root, camera, product, primary, secondary;
    sint32 shade = 0, axis;
    FUNCTION_MARKER(0x8004F048u, "SCUS_942.40");
    if (a2 >= 0)
        entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2 + 52u);
    if (r_u32(0x80115E80u) && (uint32)a2 == r_u32(0x80116AB0u))
        return 0;
    sub_800C720C((uint32)a4, sf_draft_guest_address(direction));
    origin[0] = sf_character_event_read(a3, 4u) + (uint32)((sint32)direction[0] >> 10);
    origin[1] = sf_character_event_read(a3 + 4u, 4u) + (uint32)((sint32)direction[1] >> 10);
    origin[2] = sf_character_event_read(a3 + 8u, 4u) + (uint32)((sint32)direction[2] >> 10);
    /* TODO Bind the original unwritten fourth impact origin word */
    origin[3] = sf_native_directional_impact_padding(a3, (uint32)a4);
    sub_8004C354(sf_draft_guest_address(origin));
    sub_8004C5C8(1365, 0, 255);
    sub_8004C654(8, 0x406080);
    if (entity)
        shade = (sint16)sub_800D0028((sint32)r_u32(entity + 8u));
    if ((uint32)a2 == r_u32(0x80116AB0u))
    {
        camera_root = r_u32(0x80115D84u);
        camera = r_u32(r_u32(camera_root));
        axis = r_s16(camera + 4u);
        product = direction[0] * (uint32)axis;
        camera = r_u32(r_u32(camera_root));
        r_s16(camera + 10u);
        camera = r_u32(r_u32(camera_root));
        axis = r_s16(camera + 16u);
        product += direction[2] * (uint32)axis;
        mode = 8u;
        shade = (sint32)((uint32)shade + ((sint32)product <= 0 ? (uint32)-20 : 50u));
    }
    w_u32(SF_DRAFT_GP + 3348u, mode | (entity ? 0x10420u : 0x420u));
    sub_8004C70C(sf_draft_guest_address(direction), 8191, 2);
    primary = (uint32)sub_8004C0E8(8, 0);
    if (!primary)
        return 0;
    w_u8(primary + 35u, 5u);
    w_u16(primary + 26u, 0xFFC0u);
    w_u32(primary + 44u, 7u);
    w_u16(primary + 28u, 0u);
    w_u32(primary + 48u, 3u);
    sub_8004C7B0((sint32)primary, 8);
    w_u16(primary + 20u, (uint16)a2);
    w_u8(primary + 36u, 3u);
    w_u8(primary + 38u, (uint8)shade);
    if (a1 < 0)
        return (sint32)primary;
    if (!(r_u32(r_u32(entity + 16u)) & 2u))
        return (sint32)primary;
    sub_8004C354(sf_draft_guest_address(origin));
    sub_8004C5C8(1365, 0, 255);
    sub_8004C654(5, 0x808080);
    w_u32(SF_DRAFT_GP + 3348u, mode | (entity ? 0x20220u : 0x220u));
    sub_8004C70C(sf_draft_guest_address(direction), 511, 0);
    secondary = (uint32)sub_8004C0E8(6, 0);
    if (secondary)
    {
        w_u8(secondary + 35u, 6u);
        w_u16(secondary + 26u, 0xFFF0u);
        w_u16(secondary + 28u, 0u);
        w_u32(secondary + 44u, 9u);
        w_u32(secondary + 48u, 0u);
        sub_8004C7B0((sint32)secondary, 6);
        w_u8(secondary + 38u, (uint8)shade);
        w_u16(secondary + 20u, (uint16)a2);
    }
    return (sint32)primary;
}

sint32 sub_8004F6DC(sint32 a1, uint32 a2, sint32 a3, sint32 a4, sint32 a9)
{
    sint32 identity = a1 == 666 ? -1 : a1;
    uint32 special = 0u, effect, table, type, types, node, value, flags, index;
    uint32 direction[3], token, camera, point, model, x, y, z, old_x, old_z;
    FUNCTION_MARKER(0x8004F6DCu, "SCUS_942.40");
    sub_8004C5DC(16u, 0x808080u);
    w_u32(SF_DRAFT_GP + 3348u, 16u);
    if (identity >= 0 && identity != 666)
    {
        table = r_u32(0x80115CCCu);
        type = r_u32(table + 76u * (uint32)identity);
        types = r_u32(0x80116B98u);
        if (r_s16(types + 20u * type) == 108)
        {
            special = 1u;
            identity = -1;
        }
    }
    effect = sub_8004F378(identity, a2, a9 ? 3 : 1, 0, 0, a4, 0);
    if (!effect)
        return 0;
    w_u32(effect, 0x80000F00u);
    if (special)
    {
        for (index = 0u; index < 3u; ++index)
        {
            node = (uint32)(sint32)r_s16(effect + 30u);
            value = sf_character_event_read(a2 + 4u * index, 4);
            w_u32(0x80137740u + 104u * node + 4u * index, value);
        }
        node = (uint32)(sint32)r_s16(effect + 30u);
        w_u32(0x80137750u + 104u * node, 0);
        node = (uint32)(sint32)r_s16(effect + 30u);
        w_u32(0x80137754u + 104u * node, 0xFFFF8000u);
        node = (uint32)(sint32)r_s16(effect + 30u);
        w_u32(0x80137758u + 104u * node, 0);
    }
    if (!a9)
        return (sint32)effect;
    sub_8006BC98(0, 0u, 0, a2);
    flags = r_u32(effect + 4u);
    w_u32(effect + 4u, flags | 0x80000u);
    if (a1 != 666 || (sint32)r_s16(SF_DRAFT_GP + 3708u) + 24 >= 120)
        return (sint32)effect;
    sub_8004C5DC(16u, 0xFFFFFFu);
    w_u32(SF_DRAFT_GP + 3348u, 2064u);
    index = 0u;
    token = sf_draft_guest_address(direction);
    while ((sint32)index < (sint32)((sub_800EC8F4() & 1u) + 2u))
    {
        effect = sub_8004F378(-1, a2, 9, 0, 666, 256, 0);
        if (effect)
        {
            direction[0] = (sub_800EC8F4() & 4095u) - 2047u;
            direction[2] = (sub_800EC8F4() & 4095u) - 2047u;
            direction[1] = 0u;
            sub_800C720C(token, token);
            w_u16(effect + 14u, (uint16)((sint32)direction[0] >> 2));
            camera = r_u32(0x80115D84u);
            w_u16(effect + 18u, (uint16)((sint32)direction[2] >> 2));
            model = r_u32(camera);
            point = r_u32(model);
            x = r_u32(point + 20u);
            model = r_u32(camera);
            point = r_u32(model);
            y = r_u32(point + 24u);
            model = r_u32(camera);
            point = r_u32(model);
            z = r_u32(point + 28u);
            y = 0u - y;
            direction[0] = x - sf_character_event_read(a2, 4);
            direction[1] = y - sf_character_event_read(a2 + 4u, 4);
            direction[2] = z - sf_character_event_read(a2 + 8u, 4);
            sub_800C720C(token, token);
            old_x = r_u16(effect + 14u);
            w_u16(effect + 14u, (uint16)(old_x + (uint32)((sint32)direction[0] >> 1)));
            old_z = r_u16(effect + 18u);
            old_x = r_u16(effect + 14u);
            w_u16(effect + 18u, (uint16)(old_z + (uint32)((sint32)direction[2] >> 1)));
            old_z = r_u16(effect + 18u);
            w_u16(effect + 14u, (uint16)((sint32)(old_x << 16) >> 17));
            w_u16(effect + 18u, (uint16)((sint32)(old_z << 16) >> 17));
            value = ((sub_800EC8F4() & 511u) + 700u) << 1;
            w_u16(effect + 16u, (uint16)value);
            w_u16(effect + 26u, 0xD6EAu);
            w_u32(effect, 0x800007FFu);
        }
        index += 1u;
    }
    return (sint32)effect;
}

uint32 sub_8004FBA0(sint32 a1, uint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11)
{
    fprintf(stderr, "Untranslated native boundary sub_8004FBA0 (SCUS_942.40)\n");
    abort();
}

sint32 sub_80050724(sint32 a1, uint32 a2)
{
    fprintf(stderr, "Untranslated native boundary sub_80050724 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80050980(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80050980 (SCUS_942.40)\n");
    abort();
}

sint32 sub_80050ED8(sint32 a1, uint32 a2)
{
    fprintf(stderr, "Untranslated native boundary sub_80050ED8 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800510E4(sint32 a1, uint32 a2)
{
    fprintf(stderr, "Untranslated native boundary sub_800510E4 (SCUS_942.40)\n");
    abort();
}

sint32 sub_80051104(sint32 a1, uint32 a2, uint32 a3)
{
    fprintf(stderr, "Untranslated native boundary sub_80051104 (SCUS_942.40)\n");
    abort();
}

void sub_800513AC(uint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    fprintf(stderr, "Untranslated native boundary sub_800513AC (SCUS_942.40)\n");
    abort();
}

sint32 sub_80051430(uint32 a1, sint32 a2)
{
    fprintf(stderr, "Untranslated native boundary sub_80051430 (SCUS_942.40)\n");
    abort();
}

sint32 sub_80051684(uint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_80051684 (SCUS_942.40)\n");
    abort();
}

sint32 sub_80051878(sint32 a1, sint32 a2, uint32 a3)
{
    uint32 direction[4], extent[4], entity, state, primary, secondary, value, index;
    sint32 type, height, limit, scale;
    FUNCTION_MARKER(0x80051878u, "SCUS_942.40");
    direction[0] = r_u32(0x80011F80u);
    direction[1] = r_u32(0x80011F84u);
    direction[2] = r_u32(0x80011F88u);
    direction[3] = r_u32(0x80011F8Cu);
    entity = r_u32(0x80115CCCu) + 76u * (uint32)a2;
    state = r_u32(entity + 52u);
    type = -1;
    if (a2 != 666)
    {
        index = r_u32(entity);
        type = r_s16(r_u32(0x80116B98u) + 20u * index);
    }
    if (type == 77)
    {
        sub_8004C354(a3);
        sub_8004C5C8(512, 255, 255);
        sub_8004C5F0(12, 0x204080u);
        w_u32(SF_DRAFT_GP + 3348u, 642u);
        sub_8004C70C(sf_draft_guest_address(direction), 32767, 2);
        primary = (uint32)sub_8004C0E8(8, 0);
        if (primary)
        {
            w_u8(primary + 35u, 4u);
            value = r_u32(a3 + 4u);
            w_u16(primary + 26u, (uint16)-10518);
            w_u32(primary + 44u, 9u);
            w_u32(primary + 48u, 0u);
            w_u16(primary + 28u, (uint16)(value - 16u));
            sub_8004C7B0((sint32)primary, 8);
        }
        direction[1] = 8192u;
        sub_8004C5C8(1365, 0, 255);
        sub_8004C5F0(7, 0x6080C0u);
        sub_8004C70C(sf_draft_guest_address(direction), 4095, 1);
        primary = (uint32)sub_8004C0E8(8, 0);
        if (primary)
        {
            w_u8(primary + 35u, 5u);
            value = r_u32(a3 + 4u);
            w_u16(primary + 26u, (uint16)-10518);
            w_u32(primary + 44u, 9u);
            w_u32(primary + 48u, 0u);
            w_u16(primary + 28u, (uint16)(value - 16u));
            sub_8004C7B0((sint32)primary, 8);
            w_u8(primary + 36u, 3u);
        }
        return (sint32)primary;
    }
    if (type == 85)
    {
        extent[0] = r_u32(0x80011F90u);
        extent[1] = r_u32(0x80011F94u);
        extent[2] = r_u32(0x80011F98u);
        extent[3] = r_u32(0x80011F9Cu);
        direction[1] = 16384u;
        sub_8004C38C(a3, sf_draft_guest_address(extent));
        sub_8004C5C8(1365, 255, 255);
        sub_8004C5F0(10, 0x102040u);
        w_u32(SF_DRAFT_GP + 3348u, 128u);
        value = r_u32(a3 + 4u);
        limit = r_s16(SF_DRAFT_GP + 3824u);
        height = (sint32)(value - 64u);
        if (height > limit)
            height = limit;
        sub_8004C70C(sf_draft_guest_address(direction), 32767, 1);
        primary = (uint32)sub_8004C0E8(20, 0);
        if (primary)
        {
            w_u8(primary + 35u, 5u);
            w_u16(primary + 26u, (uint16)-10518);
            w_u16(primary + 28u, (uint16)height);
            w_u32(primary + 44u, 9u);
            w_u32(primary + 48u, 0u);
            sub_8004C7B0((sint32)primary, 20);
            w_u8(primary + 38u, (uint8)-10);
        }
        sub_8004C5F0(10, 0x0A152Au);
        primary = (uint32)sub_8004C0E8(20, 0);
        if (primary)
        {
            w_u8(primary + 35u, 5u);
            w_u16(primary + 26u, (uint16)-10518);
            w_u16(primary + 28u, (uint16)height);
            w_u32(primary + 44u, 9u);
            w_u32(primary + 48u, 0u);
            sub_8004C7B0((sint32)primary, 20);
            w_u8(primary + 36u, 3u);
            w_u8(primary + 38u, (uint8)-10);
        }
        return (sint32)primary;
    }
    if (type == 114)
    {
        extent[0] = r_u32(0x80011FA0u);
        extent[1] = r_u32(0x80011FA4u);
        extent[2] = r_u32(0x80011FA8u);
        extent[3] = r_u32(0x80011FACu);
        entity = r_u32(0x80115CCCu) + 76u * (uint32)a2;
        scale = (sint32)r_u32(0x8010C868u + 4u * r_u32(entity));
        sub_8004C38C(a3, sf_draft_guest_address(extent));
        sub_8004C5C8(1365, 0, 255);
        sub_8004C654(4, scale);
        w_u32(SF_DRAFT_GP + 3348u, 48u);
        sub_8004C70C(sf_draft_guest_address(direction), 65535, 2);
        primary = (uint32)sub_8004C0E8(20, 0);
        if (primary)
        {
            w_u8(primary + 35u, 8u);
            w_u16(primary + 26u, (uint16)-5259);
            w_u16(primary + 28u, 0u);
            w_u32(primary + 44u, 9u);
            w_u32(primary + 48u, 0u);
            sub_8004C7B0((sint32)primary, 20);
            w_u8(primary + 36u, 2u);
        }
        sub_8004C654(4, (sint32)((uint32)scale + (uint32)(scale >> 1)));
        w_u32(SF_DRAFT_GP + 3348u, 32u);
        primary = (uint32)sub_8004C0E8(20, 0);
        if (primary)
        {
            w_u8(primary + 35u, 8u);
            w_u16(primary + 26u, (uint16)-3506);
            w_u16(primary + 28u, 0u);
            w_u32(primary + 44u, 9u);
            w_u32(primary + 48u, 0u);
            sub_8004C7B0((sint32)primary, 20);
            w_u8(primary + 36u, 1u);
        }
        return (sint32)primary;
    }
    sub_8004C354(a3);
    height = (sint16)sub_800511A0((sint32)r_u32(a3 + 4u));
    sub_8004C5C8(512, 255, 255);
    sub_8004C5F0(12, 0xEF9F9Fu);
    w_u32(SF_DRAFT_GP + 3348u, 514u);
    sub_8004C70C(sf_draft_guest_address(direction), 32767, 0);
    primary = (uint32)sub_8004C0E8(16, 0);
    if (primary)
    {
        w_u8(primary + 35u, 8u);
        w_u16(primary + 26u, (uint16)-10518);
        w_u16(primary + 28u, (uint16)height);
        w_u32(primary + 44u, 3u);
        w_u32(primary + 48u, 0u);
        sub_8004C7B0((sint32)primary, 16);
    }
    if (r_u8(state) & 2u)
    {
        sub_8004C5C8(1365, 0, 255);
        sub_8004C654(8, 65535);
        w_u32(SF_DRAFT_GP + 3348u, 2u);
        sub_8004C70C(sf_draft_guest_address(direction), 65535, 1);
        value = (uint32)sub_800EC8F4();
        secondary = (uint32)sub_8004C0E8((sint32)(value & 15u) + 15, 0);
        if (secondary)
        {
            w_u8(secondary + 35u, 3u);
            w_u16(secondary + 26u, (uint16)-5259);
            w_u16(secondary + 28u, (uint16)height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            value = (uint32)sub_800EC8F4();
            sub_8004C7B0((sint32)secondary, (sint32)(value & 15u) + 15);
        }
    }
    return (sint32)primary;
}

static sint32 sf_52480_divide(sint32 numerator, sint32 denominator)
{
    if (!denominator)
        _break(7u, 0);
    if (denominator == -1 && numerator == (sint32)0x80000000u)
        _break(6u, 0);
    return numerator / denominator;
}

static sint32 sf_52480_type(sint32 identity)
{
    uint32 index = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
    return r_s16(r_u32(0x80116B98u) + 20u * index);
}

sint32 sub_80052480(sint32 a1, sint32 a2, uint32 a3, uint32 a4, uint32 fallbackvector)
{
    uint32 direction[4], extent[4], midpoint[3], relative[4], position[3], delta[3];
    uint16 texture[6];
    uint32 special = 0u, property = 0u, model, dx, dy, dz, primary, secondary;
    uint32 index, particle, second_particle, count, kind, reference, value;
    sint32 identity, height, vertical_steps, horizontal_steps, step_x, step_y, step_z;
    sint32 particle_index, next_index, random_offset, scale, wobble;
    FUNCTION_MARKER(0x80052480u, "SCUS_942.40");
    direction[0] = r_u32(0x80011F60u);
    direction[1] = r_u32(0x80011F64u);
    direction[2] = r_u32(0x80011F68u);
    direction[3] = r_u32(0x80011F6Cu);
    identity = r_s16((uint32)a2 + 2u);
    if (a2)
    {
        model = r_u32(r_u32((uint32)a2 + 8u) + 16u);
        if ((r_u32(model + 40u) & 0x4000000u) && !sub_800CF5AC(r_u32(model + 32u), sf_draft_guest_address(texture)))
        {
            special = 0x8000u;
            w_u16(SF_DRAFT_GP + 2804u, texture[1]);
            w_u16(SF_DRAFT_GP + 2800u, texture[0]);
            w_u16(SF_DRAFT_GP + 2808u, (uint16)(texture[2] - 1u));
            w_u16(SF_DRAFT_GP + 2812u, (uint16)(texture[3] - 1u));
            value = (uint32)sub_800E7F14(1, 1, (sint16)texture[0], (sint16)texture[1]);
            w_u16(SF_DRAFT_GP + 2792u, (uint16)value);
            w_u16(SF_DRAFT_GP + 2796u, (uint16)(((uint32)texture[5] << 6) | ((texture[4] >> 4) & 63u)));
        }
    }
    dx = sf_character_event_read(a4, 4u) - sf_character_event_read(a3, 4u);
    if ((sint32)dx < 0)
        dx = 0u - dx;
    dy = sf_character_event_read(a4 + 4u, 4u) - sf_character_event_read(a3 + 4u, 4u);
    if (identity == 666 || sf_52480_type(identity) != 49)
    {
        height = (sint32)sf_character_event_read((sint32)dy <= 0 ? a4 + 4u : a3 + 4u, 4u);
        if ((uint32)a1 == r_u32(0x80116AB0u) && r_s16(SF_DRAFT_GP + 3824u) < (sint32)((uint32)height - 32u))
            property = 16u;
        height = sub_800511A0(height);
    }
    else
        height = (sint32)sf_character_event_read((sint32)dy <= 0 ? a4 + 4u : a3 + 4u, 4u);
    dz = sf_character_event_read(a4 + 8u, 4u) - sf_character_event_read(a3 + 8u, 4u);
    if ((sint32)dz < 0)
        dz = 0u - dz;
    extent[0] = (uint32)sub_80052448((sint32)dx);
    extent[1] = (uint32)sub_80052448((sint32)dy);
    extent[2] = (uint32)sub_80052448((sint32)dz);
    midpoint[0] = (uint32)((sint32)(sf_character_event_read(a3, 4u) + sf_character_event_read(a4, 4u)) >> 1);
    midpoint[1] = (uint32)((sint32)(sf_character_event_read(a3 + 4u, 4u) + sf_character_event_read(a4 + 4u, 4u)) >> 1);
    midpoint[2] = (uint32)((sint32)(sf_character_event_read(a3 + 8u, 4u) + sf_character_event_read(a4 + 8u, 4u)) >> 1);
    if (a1 < 0)
    {
        for (index = 0u; index < 4u; ++index)
            relative[index] = sf_character_event_read(fallbackvector + 4u * index, 4u);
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
        uint32 x = sf_character_event_read(kind == 3u ? a3 : a3 + 8u, 4u);
        uint32 y = sf_character_event_read(a3 + 4u, 4u);
        w_u16(SF_DRAFT_GP + 2824u, (uint16)(kind == 3u ? dx : dz));
        w_u16(SF_DRAFT_GP + 2828u, (uint16)dy);
        w_u16(SF_DRAFT_GP + 2816u, (uint16)x);
        w_u16(SF_DRAFT_GP + 2820u, (uint16)y);
    }
    vertical_steps = (sub_800EC8F4() & 1) + 2;
    horizontal_steps = vertical_steps - (sub_800EC8F4() & 1);
    if (horizontal_steps < 2)
        horizontal_steps = 1;
    sub_8004C414(a3, a4, sf_draft_guest_address(extent));
    sub_8004C5C8(1365, 0, 0);
    sub_8004C5F0(1, special ? 0x3F3F3Fu : 0xEF9F9Fu);
    w_u32(SF_DRAFT_GP + 3348u, special | 0x202u);
    sub_8004C70C(sf_draft_guest_address(direction), 511, 0);
    count = 2u * ((uint32)vertical_steps + (uint32)horizontal_steps);
    primary = (uint32)sub_8004C0E8((sint32)count, 0);
    if (primary)
    {
        w_u8(primary + 35u, 16u);
        w_u16(primary + 26u, (uint16)-10518);
        w_u32(primary + 44u, 3u);
        w_u16(primary + 28u, (uint16)height);
        w_u32(primary + 48u, 1u);
        sub_8004C7B0((sint32)primary, (sint32)count);
        w_u8(primary + 38u, (uint8)property);
    }
    if (r_s16(SF_DRAFT_GP + 3708u) + 12 < 120)
    {
        /* TODO Bind the supplementary constructor's unwritten fourth extent */
        extent[3] = sf_native_textured_particle_extent_input(a2, a3, a4);
        sub_8004C38C(sf_draft_guest_address(midpoint), sf_draft_guest_address(extent));
        sub_8004C5C8(512, 3, 31);
        w_u32(SF_DRAFT_GP + 3348u, 642u);
        sub_8004C70C(sf_draft_guest_address(direction), 0, 0);
        secondary = (uint32)sub_8004C0E8(6, 0);
        if (secondary)
        {
            w_u16(secondary + 26u, (uint16)-10646);
            w_u16(secondary + 28u, (uint16)height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            w_u8(secondary + 35u, (uint8)((sint32)extent[1] >> 3));
            sub_8004C7B0((sint32)secondary, 6);
            w_u8(secondary + 38u, (uint8)property);
        }
        secondary = (uint32)sub_8004C0E8(6, 0);
        if (secondary)
        {
            w_u16(secondary + 26u, (uint16)-10262);
            w_u16(secondary + 28u, (uint16)height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            w_u8(secondary + 35u, (uint8)((sint32)extent[1] >> 3));
            sub_8004C7B0((sint32)secondary, 6);
            w_u8(secondary + 38u, (uint8)property);
        }
    }
    if (!primary)
        return 0;
    particle_index = r_s16(primary + 30u);
    if (particle_index < 0)
        return (sint32)primary;
    w_u8(primary + 37u, (uint8)kind);
    random_offset = (sub_800EC8F4() & 63) - 31;
    step_y = sf_52480_divide((sint32)(sf_character_event_read(a4 + 4u, 4u) - sf_character_event_read(a3 + 4u, 4u)), vertical_steps);
    position[1] = sf_character_event_read(a3 + 4u, 4u);
    for (index = 0u; (sint32)index < vertical_steps; ++index)
    {
        particle = 0x80137740u + 104u * (uint32)particle_index;
        scale = (sub_800EC8F4() & 7) + 7;
        position[0] = sf_character_event_read(a3, 4u);
        position[2] = sf_character_event_read(a3 + 8u, 4u);
        delta[0] = 0u;
        delta[2] = 0u;
        delta[1] = (uint32)((sint32)((uint32)scale * (uint32)step_y) >> 4);
        sub_800520B0(particle, sf_draft_guest_address(position), sf_draft_guest_address(delta), sf_draft_guest_address(midpoint), (sint32)kind, special);
        w_u32(particle + 20u, (uint32)((sub_800EC8F4() & 15) + 1) << 11);
        wobble = random_offset >> (scale & 1);
        w_u16(particle + 100u, (uint16)wobble);
        next_index = r_s16(particle + 38u);
        if (next_index < 0)
            return (sint32)primary;
        position[0] = sf_character_event_read(a4, 4u);
        position[2] = sf_character_event_read(a4 + 8u, 4u);
        second_particle = 0x80137740u + 104u * (uint32)next_index;
        sub_800520B0(second_particle, sf_draft_guest_address(position), sf_draft_guest_address(delta), sf_draft_guest_address(midpoint), (sint32)kind, special);
        position[1] += (uint32)step_y;
        w_u16(second_particle + 100u, (uint16)wobble);
        particle_index = r_s16(second_particle + 38u);
        if (particle_index < 0)
            return (sint32)primary;
    }
    step_x = sf_52480_divide((sint32)(sf_character_event_read(a4, 4u) - sf_character_event_read(a3, 4u)), horizontal_steps);
    step_z = sf_52480_divide((sint32)(sf_character_event_read(a4 + 8u, 4u) - sf_character_event_read(a3 + 8u, 4u)), horizontal_steps);
    position[0] = sf_character_event_read(a3, 4u);
    position[2] = sf_character_event_read(a3 + 8u, 4u);
    for (index = 0u; (sint32)index < horizontal_steps; ++index)
    {
        particle = 0x80137740u + 104u * (uint32)particle_index;
        position[1] = sf_character_event_read(a3 + 4u, 4u);
        scale = (sub_800EC8F4() & 7) + 7;
        delta[1] = 0u;
        delta[0] = (uint32)((sint32)((uint32)scale * (uint32)step_x) >> 4);
        delta[2] = (uint32)((sint32)((uint32)scale * (uint32)step_z) >> 4);
        sub_800520B0(particle, sf_draft_guest_address(position), sf_draft_guest_address(delta), sf_draft_guest_address(midpoint), (sint32)kind, special);
        w_u32(particle + 20u, (uint32)((sub_800EC8F4() & 15) + 1) << 11);
        wobble = random_offset >> (scale & 1);
        w_u16(particle + 100u, (uint16)wobble);
        position[1] = sf_character_event_read(a4 + 4u, 4u);
        next_index = r_s16(particle + 38u);
        if (next_index < 0)
            return (sint32)primary;
        second_particle = 0x80137740u + 104u * (uint32)next_index;
        sub_800520B0(second_particle, sf_draft_guest_address(position), sf_draft_guest_address(delta), sf_draft_guest_address(midpoint), (sint32)kind, special);
        position[0] += (uint32)step_x;
        position[2] += (uint32)step_z;
        w_u16(second_particle + 100u, (uint16)wobble);
        particle_index = r_s16(second_particle + 38u);
        if (particle_index < 0)
            return (sint32)primary;
    }
    return (sint32)primary;
}

static sint32 sf_52ef8_divide(sint32 numerator, sint32 denominator)
{
    if (!denominator)
        _break(7u, 0);
    if (denominator == -1 && numerator == (sint32)0x80000000u)
        _break(6u, 0);
    return numerator / denominator;
}

sint32 sub_80052EF8(sint32 a1, sint32 a2, uint32 a3, uint32 a4)
{
    uint32 auxiliary, vertices = 0u;
    uint32 midpoint[3], extent[4], position[3], delta[3];
    uint32 special = 0u, primary, secondary, index, particle, second_particle;
    uint32 dx, dy, dz, count;
    sint32 height, x_steps, z_steps, random_offset, step_x, step_y, step_z;
    sint32 particle_index, next_index, scale, wobble;
    FUNCTION_MARKER(0x80052EF8u, "SCUS_942.40");
    sub_80017140(a2, sf_draft_guest_address(&auxiliary), sf_draft_guest_address(&vertices));
    if (vertices)
        height = r_s16(r_u32(vertices + 4u) + 10u);
    else
        height = sub_800511A0((sint32)sf_character_event_read(a3 + 4u, 4u));
    if (a2 != 666)
    {
        index = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2);
        if (r_s16(r_u32(0x80116B98u) + 20u * index) == 86)
        {
            special = 0x8000u;
            height = -444;
        }
    }
    dx = sf_character_event_read(a4, 4u) - sf_character_event_read(a3, 4u);
    dy = sf_character_event_read(a4 + 4u, 4u) - sf_character_event_read(a3 + 4u, 4u);
    dz = sf_character_event_read(a4 + 8u, 4u) - sf_character_event_read(a3 + 8u, 4u);
    if ((sint32)dx < 0)
        dx = 0u - dx;
    if ((sint32)dy < 0)
        dy = 0u - dy;
    if ((sint32)dz < 0)
        dz = 0u - dz;
    extent[0] = (uint32)sub_80052448((sint32)dx);
    extent[1] = (uint32)sub_80052448((sint32)dy);
    extent[2] = (uint32)sub_80052448((sint32)dz);
    midpoint[0] = (uint32)((sint32)(sf_character_event_read(a3, 4u) + sf_character_event_read(a4, 4u)) >> 1);
    midpoint[1] = (uint32)((sint32)(sf_character_event_read(a3 + 4u, 4u) + sf_character_event_read(a4 + 4u, 4u)) >> 1);
    midpoint[2] = (uint32)((sint32)(sf_character_event_read(a3 + 8u, 4u) + sf_character_event_read(a4 + 8u, 4u)) >> 1);
    if (special)
    {
        uint32 x = sf_character_event_read(a3, 4u);
        uint32 z = sf_character_event_read(a3 + 8u, 4u);
        w_u16(SF_DRAFT_GP + 2824u, (uint16)dx);
        w_u16(SF_DRAFT_GP + 2828u, (uint16)dz);
        w_u16(SF_DRAFT_GP + 2816u, (uint16)x);
        w_u16(SF_DRAFT_GP + 2820u, (uint16)z);
    }
    x_steps = (sub_800EC8F4() & 3) + 1;
    z_steps = (sub_800EC8F4() & 3) + 1;
    /* TODO Bind the fourth extent word copied by the native constructor */
    extent[3] = sf_native_paired_particle_extent_input(a2, a3, a4);
    sub_8004C38C(sf_draft_guest_address(midpoint), sf_draft_guest_address(extent));
    sub_8004C5C8(1365, 0, 0);
    sub_8004C5F0(1, 0xEF9F9Fu);
    w_u32(SF_DRAFT_GP + 3348u, special | 0x202u);
    sub_8004C70C(0x8010C888u, 0, 0);
    count = 2u * ((uint32)x_steps + (uint32)z_steps);
    primary = (uint32)sub_8004C0E8((sint32)count, 0);
    if (primary)
    {
        w_u8(primary + 35u, 16u);
        w_u16(primary + 26u, (uint16)-10518);
        w_u32(primary + 44u, 3u);
        w_u16(primary + 28u, (uint16)height);
        w_u32(primary + 48u, 1u);
        sub_8004C7B0((sint32)primary, (sint32)count);
    }
    if (r_s16(SF_DRAFT_GP + 3708u) + 12 < 120)
    {
        sub_8004C38C(sf_draft_guest_address(midpoint), sf_draft_guest_address(extent));
        sub_8004C5C8(512, 3, 31);
        w_u32(SF_DRAFT_GP + 3348u, 642u);
        secondary = (uint32)sub_8004C0E8(6, 0);
        if (secondary)
        {
            w_u16(secondary + 26u, (uint16)-10646);
            w_u16(secondary + 28u, (uint16)height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            w_u8(secondary + 35u, (uint8)((sint32)extent[0] >> 4));
            sub_8004C7B0((sint32)secondary, 6);
        }
        secondary = (uint32)sub_8004C0E8(6, 0);
        if (secondary)
        {
            w_u16(secondary + 26u, (uint16)-10262);
            w_u16(secondary + 28u, (uint16)height);
            w_u32(secondary + 44u, 9u);
            w_u32(secondary + 48u, 0u);
            w_u8(secondary + 35u, (uint8)((sint32)extent[0] >> 3));
            sub_8004C7B0((sint32)secondary, 6);
        }
    }
    if (!primary)
        return 0;
    particle_index = r_s16(primary + 30u);
    if (particle_index < 0)
        return (sint32)primary;
    w_u8(primary + 37u, 3u);
    random_offset = sub_800EC8F4();
    step_y = sf_52ef8_divide((sint32)(sf_character_event_read(a4 + 4u, 4u) - sf_character_event_read(a3 + 4u, 4u)), x_steps);
    position[0] = sf_character_event_read(a3, 4u);
    step_x = sf_52ef8_divide((sint32)(sf_character_event_read(a4, 4u) - position[0]), x_steps);
    position[1] = sf_character_event_read(a3 + 4u, 4u);
    random_offset = (random_offset & 63) - 31;
    for (index = 0u; (sint32)index < x_steps; ++index)
    {
        particle = 0x80137740u + 104u * (uint32)particle_index;
        position[2] = sf_character_event_read(a3 + 8u, 4u);
        scale = (sub_800EC8F4() & 7) + 7;
        delta[2] = 0u;
        delta[0] = (uint32)((sint32)((uint32)scale * (uint32)step_x) >> 4);
        delta[1] = (uint32)((sint32)((uint32)scale * (uint32)step_y) >> 4);
        sub_800520B0(particle, sf_draft_guest_address(position), sf_draft_guest_address(delta), sf_draft_guest_address(midpoint), 3, special);
        w_u32(particle + 20u, (uint32)((sub_800EC8F4() & 15) + 1) << 11);
        wobble = random_offset >> (scale & 1);
        w_u16(particle + 100u, (uint16)wobble);
        position[2] = sf_character_event_read(a4 + 8u, 4u);
        next_index = r_s16(particle + 38u);
        if (next_index < 0)
            return (sint32)primary;
        second_particle = 0x80137740u + 104u * (uint32)next_index;
        sub_800520B0(second_particle, sf_draft_guest_address(position), sf_draft_guest_address(delta), sf_draft_guest_address(midpoint), 3, special);
        position[0] += (uint32)step_x;
        position[1] += (uint32)step_y;
        w_u32(second_particle + 20u, (uint32)((sub_800EC8F4() & 15) + 1) << 11);
        w_u16(second_particle + 100u, (uint16)wobble);
        particle_index = r_s16(second_particle + 38u);
        if (particle_index < 0)
            return (sint32)primary;
    }
    step_y = sf_52ef8_divide((sint32)(sf_character_event_read(a4 + 4u, 4u) - sf_character_event_read(a3 + 4u, 4u)), z_steps);
    step_z = sf_52ef8_divide((sint32)(sf_character_event_read(a4 + 8u, 4u) - sf_character_event_read(a3 + 8u, 4u)), z_steps);
    position[1] = sf_character_event_read(a3 + 4u, 4u);
    position[2] = sf_character_event_read(a3 + 8u, 4u);
    for (index = 0u; (sint32)index < z_steps; ++index)
    {
        particle = 0x80137740u + 104u * (uint32)particle_index;
        position[0] = sf_character_event_read(a3, 4u);
        scale = (sub_800EC8F4() & 7) + 7;
        delta[0] = 0u;
        delta[1] = (uint32)((sint32)((uint32)scale * (uint32)step_y) >> 4);
        delta[2] = (uint32)((sint32)((uint32)scale * (uint32)step_z) >> 4);
        sub_800520B0(particle, sf_draft_guest_address(position), sf_draft_guest_address(delta), sf_draft_guest_address(midpoint), 6, special);
        w_u32(particle + 20u, (uint32)((sub_800EC8F4() & 15) + 1) << 11);
        wobble = random_offset >> (scale & 1);
        w_u16(particle + 100u, (uint16)wobble);
        position[0] = sf_character_event_read(a4, 4u);
        next_index = r_s16(particle + 38u);
        if (next_index < 0)
            return (sint32)primary;
        second_particle = 0x80137740u + 104u * (uint32)next_index;
        sub_800520B0(second_particle, sf_draft_guest_address(position), sf_draft_guest_address(delta), sf_draft_guest_address(midpoint), 6, special);
        position[1] += (uint32)step_y;
        position[2] += (uint32)step_z;
        w_u32(second_particle + 20u, (uint32)((sub_800EC8F4() & 15) + 1) << 11);
        w_u16(second_particle + 100u, (uint16)wobble);
        particle_index = r_s16(second_particle + 38u);
        if (particle_index < 0)
            return (sint32)primary;
    }
    return (sint32)primary;
}

sint32 sub_80056C3C(sint32 a1, sint32 a2)
{
    fprintf(stderr, "Untranslated native boundary sub_80056C3C (SCUS_942.40)\n");
    abort();
}

uint32 sub_80056D40(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80056D40 (SCUS_942.40)\n");
    abort();
}

static sint32 sf_target_slot_80056F8C(sint32 cursor)
{
    sint32 candidate = -1;
    while (cursor < 6)
    {
        candidate = r_s32(0x8012F120u + ((uint32)cursor << 2));
        if (candidate >= 0)
        {
            w_u16(SF_DRAFT_GP + 0xCA6u, (uint16)((uint32)cursor + 1u));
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
            w_u16(SF_DRAFT_GP + 0xCA6u, 0u);
            candidate = sf_target_slot_80056F8C(0);
            w_u8(SF_DRAFT_GP + 0xB50u, 0u);
            w_u8(SF_DRAFT_GP + 0xB54u, 0u);
            sub_800E0364(sf_draft_guest_address(position), 0x8011E650u, sf_draft_guest_address(&distance));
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
                            w_u8(SF_DRAFT_GP + 0xB54u, r_u8(SF_DRAFT_GP + 0xB54u) + 1u);
                        else
                            w_u8(SF_DRAFT_GP + 0xB50u, r_u8(SF_DRAFT_GP + 0xB50u) + 1u);
                        value = (r_u8(r_u32(actor + 28u) + 71u) ^ 1u) & 1u;
                        if (value != ((r_u8(r_u32(other + 28u) + 71u) ^ 1u) & 1u))
                        {
                            sub_800E0364(sf_draft_guest_address(position), r_u32(other + 12u), sf_draft_guest_address(&distance));
                            if ((sint32)distance < nearest)
                            {
                                target = candidate;
                                nearest = (sint32)distance;
                            }
                        }
                    }
                }
                candidate = sf_target_slot_80056F8C(r_s16(SF_DRAFT_GP + 0xCA6u));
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
            previous = r_s16(SF_DRAFT_GP + 0xB34u);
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
        w_u16(SF_DRAFT_GP + 0xB34u, (uint16)value);
        sf_target_position_80056F8C(other, position);
        w_u16(SF_DRAFT_GP + 0xCA6u, 0u);
        candidate = sf_target_slot_80056F8C(0);
        while (candidate >= 0)
        {
            if (candidate != r_s16(actor + 2u))
            {
                other = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)candidate + 52u);
                sf_target_position_80056F8C(r_u32(other + 12u), candidate_position);
                sub_800E0364(sf_draft_guest_address(position), sf_draft_guest_address(candidate_position), sf_draft_guest_address(&distance));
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
            candidate = sf_target_slot_80056F8C(r_s16(SF_DRAFT_GP + 0xCA6u));
        }
        w_u8(state + 75u, 0u);
        if (target < 0 && r_u8(state + 65u))
            w_u8(state + 65u, 0u);
        return (uint32)target;
    }
    if (r_u32(state + 32u) & 0x10u)
        return sf_draft_call(0x80056D40u, 2u, (uint32[]){(uint32)identity, 1u});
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
        if (r_s16(SF_DRAFT_GP + 0xB4Cu) == identity && r_u8(SF_DRAFT_GP + 0xD0Eu))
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
    w_u16(SF_DRAFT_GP + 0xCA6u, 0u);
    candidate = sf_target_slot_80056F8C(0);
    value = r_u32(actor + 28u);
    w_u8(SF_DRAFT_GP + 0xB50u, 0u);
    if (r_u8(value + 71u) & 1u)
    {
        if (r_s16(0x80130C88u) != 3 || (r_u16(actor + 2u) & 1u))
        {
            target = r_s32(0x80116AB0u);
            sub_800E0364(sf_draft_guest_address(position), r_u32(r_u32(0x80116B9Cu) + 12u), sf_draft_guest_address(&distance));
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
                        w_u16(SF_DRAFT_GP + 0xB48u, r_u16(other + 2u));
                    }
                    if (!(r_u8(r_u32(actor + 28u) + 71u) & 1u))
                    {
                        sub_800E0364(sf_draft_guest_address(position), r_u32(other + 12u), sf_draft_guest_address(&distance));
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
                    increment = r_u8(SF_DRAFT_GP + 0xB50u);
                    previous = r_s16(value + 44u);
                    w_u8(SF_DRAFT_GP + 0xB50u, increment + 1u);
                    if (previous < friendly_min)
                    {
                        friendly_min = r_s16(r_u32(other + 28u) + 44u);
                        w_u16(SF_DRAFT_GP + 0xB4Cu, r_u16(other + 2u));
                    }
                    if (r_u8(r_u32(actor + 28u) + 71u) & 1u)
                    {
                        sub_800E0364(sf_draft_guest_address(position), r_u32(other + 12u), sf_draft_guest_address(&distance));
                        if ((sint32)distance < nearest)
                        {
                            target = candidate;
                            nearest = (sint32)distance;
                        }
                    }
                }
            }
        }
        candidate = sf_target_slot_80056F8C(r_s16(SF_DRAFT_GP + 0xCA6u));
    }
    if (target >= 0)
        return (uint32)target;
    if ((r_u8(r_u32(actor + 28u) + 71u) & 1u) || r_u8(SF_DRAFT_GP + 0xD0Eu))
        return r_u32(0x80116AB0u);
    sub_80059108((sint32)actor);
    w_u8(state + 65u, 0u);
    w_u8(state + 69u, 0u);
    if (r_s16(actor + 2u) == r_s16(SF_DRAFT_GP + 0xE64u))
    {
        sub_800E0364(sf_draft_guest_address(position), 0x8011E650u, sf_draft_guest_address(&distance));
        if ((sint32)distance < 640)
        {
            sub_8006C620(68, 0, 1);
            w_u16(SF_DRAFT_GP + 0xE64u, 0xFFFFu);
        }
    }
    return (uint32)target;
}

uint32 sub_80057B14(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80057B14 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800588A8(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_800588A8 (SCUS_942.40)\n");
    abort();
}

sint32 sub_8005898C(sint32 a1)
{
    uint32 entity, state, models, slot, selection, index, position[3], arguments[3], result;
    sint32 health, identity;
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
        identity = (sint16)(r_u16(entity + 2u) | (index << 12));
        arguments[0] = (uint32)identity;
        arguments[1] = sf_draft_guest_address(position);
        arguments[2] = (index & 1u) ? 1024u : 512u;
        sf_draft_call(0x80050258u, 3u, arguments);
    }
    state = r_u32(entity + 28u);
    result = 0u;
    if (state)
    {
        w_u32(state + 32u, r_u32(state + 32u) | 4u);
        identity = r_s16(entity + 2u);
        result = (uint32)(sint32)r_s16(0x801169A0u);
        if ((uint32)identity != result)
            return sub_80028F3C(identity, 80);
    }
    return (sint32)result;
}

uint32 sub_80058BC0(sint32 a1)
{
    uint32 table, actor, state, index, last, model, choice, vertices, point, axis, random;
    uint32 position[4], last_result = 0u, result, composite;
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
            random = sub_800EC8F4() & 3u;
            model = r_u32(actor + 8u);
            choice = r_u8(0x8010CE28u + 4u * index + random);
            vertices = r_u32(model + 24u);
            point = r_u32(vertices + 4u * choice);
            position[axis] = r_u32(point + 20u + 4u * axis);
        }
        composite = (uint32)(sint32)(sint16)((uint32)a1 | (index << 12));
        position[1] = 0u - position[1];
        position[3] = sf_native_actor_effect_position_padding(actor, index);
        last_result = sub_80050584((sint16)composite, sf_draft_guest_address(position));
        state = r_u32(actor + 24u);
        if (r_s16(state + 8u) == -1 ||
            ((uint32)a1 == r_u32(0x80116AB0u) && r_u8(0x801169C0u) == 2u))
            sub_800504CC((sint16)composite);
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
    start = (uint32)sub_800EC8F4() & 3u;
    row = graph + 12u * (uint32)node;
    for (attempt = 0; attempt < 3u; ++attempt)
    {
        uint32 slot = start + attempt;
        sint32 candidate;
        uint32 mode;
        if (slot >= 3u)
            slot -= 3u;
        candidate = (sint8)r_u8(row + 8u + slot);
        mode = (r_u16(graph + 12u * (uint32)candidate + 6u) & 0xF00u) >> 8;
        if (candidate >= 0 && candidate != node && candidate != excluded && mode != 1u && mode != 7u)
            return (uint32)candidate;
    }
    return (uint32)node;
}

sint32 sub_8005BA6C(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_8005BA6C (SCUS_942.40)\n");
    abort();
}

uint32 sub_8005DC08(uint32 entity, uint32 direction)
{
    uint32 model, geometry, state, initial_x, initial_z, angle, difference, magnitude;
    uint32 body, flags, first, second, result, copy[4];
    FUNCTION_MARKER(0x8005DC08u, "SCUS_942.40");
    model = r_u32(entity + 8u);
    geometry = r_u32(model + 12u);
    state = r_u32(entity + 28u);
    initial_x = (uint32)(sint32)r_s16(geometry + 4u);
    model = r_u32(entity + 8u);
    geometry = r_u32(model + 12u);
    r_s16(geometry + 10u);
    model = r_u32(entity + 8u);
    geometry = r_u32(model + 12u);
    initial_z = (uint32)(sint32)r_s16(geometry + 16u);
    angle = (uint32)sub_800EC124((sint32)initial_z, (sint32)initial_x);
    first = sf_character_event_read(direction + 8u, 4);
    second = sf_character_event_read(direction, 4);
    difference = (uint32)sub_800EC124((sint32)first, (sint32)second) - angle;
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
        first = sf_character_event_read(direction, 4);
        second = sf_character_event_read(direction + 8u, 4);
        result = (uint32)sub_800EC124((sint32)first, (sint32)second);
        body = r_u32(entity + 12u);
        w_u32(body + 196u, result);
        body = r_u32(entity + 12u);
        w_u32(body + 200u, 0);
        sub_8004A18C((sint32)entity, 0u, 5);
        return 1u;
    }
    angle += (sint32)difference > 0 ? 819u : 0u - 819u;
    result = (uint32)sub_800EA474((sint32)angle);
    w_u32(0x8011CEE8u, result);
    w_u32(0x8011CEECu, 0);
    result = (uint32)sub_800EA3A4((sint32)angle);
    w_u32(0x8011CEF0u, result);
    body = r_u32(entity + 12u);
    sub_800E0C00(0x8011CEE8u, body + 192u);
    first = r_u32(0x8011CEE8u);
    second = r_u32(0x8011CEF0u);
    result = (uint32)sub_800EC124((sint32)first, (sint32)second);
    body = r_u32(entity + 12u);
    w_u32(body + 196u, result);
    body = r_u32(entity + 12u);
    w_u32(body + 200u, 0);
    sub_8004A18C((sint32)entity, 0u, 5);
    flags = r_u32(state + 32u);
    if (!(flags & 0x1000u))
    {
        copy[0] = sf_character_event_read(direction, 4);
        copy[1] = sf_character_event_read(direction + 4u, 4);
        copy[2] = sf_character_event_read(direction + 8u, 4);
        copy[3] = sf_character_event_read(direction + 12u, 4);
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
    /* Unverified native dependency draft */
    base_index = r_s16(SF_DRAFT_GP + 3164u);
    table = r_u32(0x80115CCCu);
    for (attempt = 0u; attempt < 5u; ++attempt)
    {
        cursor = (sint16)(uint16)(r_u16(SF_DRAFT_GP + 3626u) + 1u);
        w_u16(SF_DRAFT_GP + 3626u, (uint16)cursor);
        if (cursor >= 5)
            w_u16(SF_DRAFT_GP + 3626u, 0u);
        cursor = r_s16(SF_DRAFT_GP + 3626u);
        index = (uint32)(sint32)base_index + (uint32)(sint32)cursor;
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
    sint32 vector[3], distance, base_index;
    sint32 attempt, occupied;
    FUNCTION_MARKER(0x8005EEA4u, "SCUS_942.40");
    /* Unverified native dependency draft */
    record = r_u32(0x80116ADCu) + 16u * (uint32)a1;
    count = r_u8(record + 4u);
    for (attempt = 0; attempt < count; ++attempt)
    {
        point = r_u32(r_u32(record + 8u) + 4u * (uint32)attempt);
        if (r_s8(point + 8u) <= 0 && r_s8(point + 9u) <= 0 && r_s8(point + 10u) <= 0)
        {
            vector[0] = r_s16(point);
            vector[1] = r_s16(point + 2u);
            vector[2] = r_s16(point + 4u);
            sub_800E0364(sf_draft_guest_address(vector), 0x8011E650u, sf_draft_guest_address(&distance));
            if (distance >= 2241)
                return -1;
            excluded = attempt;
        }
    }
    random_value = (sint32)sub_800EC8F4();
    if (count == 0)
        _break(7u, 0u);
    remainder = random_value % count;
    base_index = r_s16(SF_DRAFT_GP + 3164u);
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

sint32 sub_800D9284(uint32 a1, uint32 a2)
{
    sint32 count, index;
    uint32 models, identities, identity;
    FUNCTION_MARKER(0x800D9284u, "SCUS_942.40");
    /* Unverified native dependency draft */
    count = r_s16(SF_DRAFT_GP + 2400u);
    if (count <= 0)
        return 15;
    models = r_u32(SF_DRAFT_GP + 3140u);
    identities = r_u32(SF_DRAFT_GP + 3136u);
    for (index = 0; index < count; ++index)
    {
        identity = r_u32(identities);
        if (identity == 0u)
            return 15;
        if (identity == a2)
        {
            w_u32(a1 + 16u, r_u32(models));
            return 0;
        }
        models += 4u;
        identities += 4u;
    }
    return 15;
}

sint32 sub_8008187C(uint32 actor)
{
    FUNCTION_MARKER(0x8008187Cu, "SCUS_942.40");
    return sub_80081790((sint32)r_s16(actor + 2u), 1);
}

sint32 sub_8005F204(uint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    uint32 actor_record, actor, point, variants, type, kind, flags;
    uint32 state, context = 0u, args[3], mode;
    uint16 selected_kind, health;
    sint32 special = 0;
    FUNCTION_MARKER(0x8005F204u, "SCUS_942.40");
    /* Unverified native dependency draft */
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
        selected_kind = (sub_800EC8F4() & 1u) ? 8u : 6u;
    flags = r_u16(a1 + 2u);
    kind = flags & 0x1Fu;
    if (kind == 1u)
    {
        if ((uint32)r_u16(0x80130C88u) - 14u < 2u && r_u8(SF_DRAFT_GP + 2896u) >= 3u)
            return 0;
        if (r_s16(0x80130C88u) == 0 && r_u8(SF_DRAFT_GP + 2896u) >= 2u)
            return 0;
        if (r_s16(0x80130C88u) == 15)
            selected_kind = 16u;
        w_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2 + 40u, 0u);
        flags = (r_u16(a1 + 2u) & 0xFFE0u) | selected_kind;
    }
    else if (kind == 15u)
    {
        if ((uint32)r_u16(0x80130C88u) - 14u < 2u && r_u8(SF_DRAFT_GP + 2900u) >= 3u)
            return 0;
        if (r_s16(0x80130C88u) == 0 && r_u8(SF_DRAFT_GP + 2900u) >= 3u)
            return 0;
        w_u32(r_u32(0x80115CCCu) + 76u * (uint32)a2 + 40u, 1u);
        mode = (uint32)(sint32)r_s16(0x80130C88u);
        if (mode == 3u)
            selected_kind = 4u;
        else
        {
            if (mode == 0u)
                selected_kind = 2u;
            mode = (uint32)(sint32)r_s16(0x80130C88u);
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
    args[0] = r_u32(actor + 8u);
    args[1] = r_u32(variants + 20u * type + 8u);
    sub_800D9284(args[0], args[1]);
    mode = (uint32)(sint32)r_s16(0x80130C88u);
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
    args[1] = r_u32(r_u32(0x80115D84u));
    args[0] = actor;
    args[2] = context;
    sub_8008187C(actor);
    return 1;
}

sint32 sub_8005F58C(sint32 a1)
{
    uint32 record, actor, point, now, history, limits, points;
    sint32 actor_index, point_index, random_value, variant, distance;
    sint32 bypass;
    uint32 divisor;
    sint16 previous_index;
    uint8 count;
    uint16 actor_id;
    sint16 level;
    FUNCTION_MARKER(0x8005F58Cu, "SCUS_942.40");
    /* Unverified native dependency draft */
    bypass = r_u32(0x80116A88u) < 100u;
    record = r_u32(0x80116ADCu) + 16u * (uint32)a1;
    limits = r_u32(0x80116A60u);
    count = r_u8(SF_DRAFT_GP + 3360u);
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
    w_u32(0x8011CF08u, (uint32)(sint32)r_s16(point));
    w_u32(0x8011CF0Cu, (uint32)(sint32)r_s16(point + 2u));
    w_u32(0x8011CF10u, (uint32)(sint32)r_s16(point + 4u));
    sub_800E0364(0x8011CF08u, 0x8011E650u, sf_draft_guest_address(&distance));
    if (!bypass && (uint32)distance - 961u >= 0x1B7Fu)
        return 0;
    sub_800CB424((sint32)0x8011CF08u, (sint32)r_u32(r_u32(0x80115D84u)), 0x8011CF18u);
    if (!bypass && distance < 1601 && r_s32(0x8011CF20u) > 0 && r_u32(0x8011CF18u) + 200u < 0x311u)
        return 0;
    random_value = (sint32)sub_800EC8F4();
    divisor = r_u8(record + 5u);
    if (divisor == 0u)
        sf_native_arithmetic_exception(0x8005F58Cu, 0x8005F748u);
    variant = random_value % (sint32)divisor;
    if (!sub_8005F204(record, actor_index, point_index, variant))
        return 0;
    point = r_u32(actor + 28u);
    now = r_u32(0x80116A88u);
    w_u16(point + 44u, (uint16)distance);
    previous_index = r_s16(SF_DRAFT_GP + 3164u);
    count = r_u8(SF_DRAFT_GP + 3360u);
    actor_id = r_u16(actor + 2u);
    w_u32(SF_DRAFT_GP + 3172u, now);
    w_u32(SF_DRAFT_GP + 2880u, now);
    w_u8(SF_DRAFT_GP + 3360u, (uint8)(count + 1u));
    history = 3u * ((uint32)actor_index - (uint32)(sint32)previous_index);
    w_u16(SF_DRAFT_GP + 2876u, actor_id);
    w_u8(0x8012D688u + history, (uint8)a1);
    w_u8(0x8012D689u + history, (uint8)point_index);
    w_u8(0x8012D68Au + history, (uint8)variant);
    return 1;
}

uint32 sub_8005FBCC(uint32 actor)
{
    uint32 camera_value, secondary = 0u, mode;
    FUNCTION_MARKER(0x8005FBCCu, "SCUS_942.40");
    sub_80018430(r_u32(0x80115D84u), sf_draft_guest_address(&camera_value));
    if (!r_u32(r_u32(actor + 8u)))
        return 0u;
    if (r_u32(0x80115E80u))
    {
        mode = r_u32(0x80115FB8u);
        if (mode - 12u < 2u || mode == 18u)
            sub_80018430(0x8013C730u, sf_draft_guest_address(&secondary));
    }
    /* The complete818A0 body ignores original camera output carriers */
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
    count = r_s32(SF_DRAFT_GP + 0xB64u);
    result = flags & 0xBFFFu;
    w_u16(record, (uint16)result);
    if (count > 0)
    {
        result = (uint32)count - 1u;
        w_u32(SF_DRAFT_GP + 0xB64u, result);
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
        uses = r_u32(SF_DRAFT_GP + 0xB64u);
        result |= 0x4000u;
        w_u16(record, (uint16)result);
        w_u32(SF_DRAFT_GP + 0xB64u, uses + 1u);
    }
    return (sint32)result;
}

sint32 sub_8005FD4C(sint32 a1, sint32 a2)
{
    fprintf(stderr, "Untranslated native boundary sub_8005FD4C (SCUS_942.40)\n");
    abort();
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
            if (r_s16(SF_DRAFT_GP + 3604u) == identity)
            {
                value = r_u16(SF_DRAFT_GP + 3804u);
                tick = r_u32(0x80116A88u);
                w_u16(SF_DRAFT_GP + 3604u, 0xFFFFu);
                w_u16(SF_DRAFT_GP + 2876u, (uint16)value);
                w_u32(SF_DRAFT_GP + 2880u, tick);
            }
            if (r_u32(SF_DRAFT_GP + 896u))
                sub_8003CCD8(r_s16(entity + 2u));
            first_index = r_s16(SF_DRAFT_GP + 3164u);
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
                            sub_8005FD04((sint32)resource_index);
                        else
                            w_u16(resource, (uint16)(value | 0x4000u));
                    }
                    value = r_u16(resource);
                    w_u16(resource, (uint16)((value & 0xF800u) | (((value & 0x7FFu) + 1u) & 0x7FFu)));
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
                    sf_draft_call(0x8008D6E8u, 1u, &entity);
            }
            sub_800CBA34(r_u32(entity + 8u), 0);
            sub_80048A70((sint32)entity);
            sub_80045F84((sint32)entity, 0u);
            sub_80073DF8((sint32)entity);
            if (r_u32(state + 32u) & 0x20000u)
            {
                sub_80073DD8((sint32)entity);
                w_u32(state + 32u, r_u32(state + 32u) & 0xFFFDFFFFu);
            }
            sf_draft_call(0x8005AD04u, 3u, (uint32[]){entity, 0u, 0u});
            sub_80065978(entity);
            value = r_u32(state + 32u);
            w_u32(state + 32u, value & 0xFFFFFDFFu);
            if (value & 4u)
                sf_draft_call(0x80058B28u, 1u, (uint32[]){(uint32)identity});
            if (!(r_u32(state + 32u) & 0x20u) && r_s16(r_u32(entity + 24u) + 8u) == -1)
                w_u8(entity + 35u, r_u8(entity + 35u) | 2u);
            entity_identity = r_s16(entity + 2u);
            table = r_u32(0x80115CCCu);
            linked = r_s32(table + 76u * (uint32)entity_identity + 48u);
            other = r_u32(table + 76u * (uint32)linked + 52u);
            if (linked >= 0 && other && r_u32(other + 28u))
                sub_80056C3C((sint32)entity, 0);
            if (r_s16(SF_DRAFT_GP + 3684u) == identity)
                w_u16(SF_DRAFT_GP + 3684u, 0xFFFFu);
        }
        callback = r_u32(SF_DRAFT_GP + 892u);
        if (callback)
            sf_draft_call(callback, 1u, (uint32[]){(uint32)(sint32)(sint16)identity});
    }
    control = r_u32(entity + 20u);
    value = r_u32(control + 4u);
    player = r_u32(0x80116B9Cu);
    w_u32(control + 4u, value & 0xFFFFFFFEu);
    if (identity == r_s16(r_u32(player + 20u)))
        sub_8003320C((sint32)player, 2);
    entity_identity = r_s16(entity + 2u);
    if (entity_identity == r_s16(SF_DRAFT_GP + 2868u))
    {
        w_u16(SF_DRAFT_GP + 2868u, 0xFFFFu);
        entity_identity = r_s16(entity + 2u);
    }
    if (entity_identity == r_s16(SF_DRAFT_GP + 2872u))
        w_u16(SF_DRAFT_GP + 2872u, 0xFFFFu);
    return (uint32)sub_8005F090();
}

uint32 sub_800663A8(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800663A8 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800669B4(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800669B4 (SCUS_942.40)\n");
    abort();
}

void sub_80066F90(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_80066F90 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80068720(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80068720 (SCUS_942.40)\n");
    abort();
}

sint32 sub_8006A4B8(sint16 owner, uint32 input, sint32 damage, sint32 inner_radius, sint32 outer_radius, sint32 reason, sint8 include_owner)
{
    uint32 origin[4], candidate[4], query[13], node, model, row, object, flags, value;
    uint32 index, entry, list, cached_root, seen_player, actor_type, blocked, origin_bound, candidate_bound;
    uint8 hit_flag;
    sint32 identity, distance, count, target, numerator, denominator, amount;
    FUNCTION_MARKER(0x8006A4B8u, "SCUS_942.40");
    object = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)owner + 52u);
    seen_player = 0u;
    count = 0;
    origin_bound = input != 0u;
    candidate_bound = 0u;
    if (input)
    {
        origin[0] = sf_character_event_read(input, 4);
        origin[1] = sf_character_event_read(input + 4u, 4);
        origin[2] = sf_character_event_read(input + 8u, 4);
        origin[3] = sf_character_event_read(input + 12u, 4);
    }
    else
    {
        origin[0] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 20u);
        origin[1] = r_u32(r_u32(r_u32(object + 8u) + 12u) + 24u);
        value = r_u32(r_u32(r_u32(object + 8u) + 12u) + 28u);
        origin[1] = 0u - origin[1];
        origin[2] = value;
    }
    node = r_u32(r_u32(r_u32(0x80115D84u)) + 140u);
    for (;;)
    {
        if (!node && seen_player)
            return count;
        model = node ? r_u32(node) : r_u32(r_u32(0x80116B9Cu) + 8u);
        flags = r_u16(model + 20u);
        identity = (sint32)(flags & 1023u);
        if (!(flags & 0x2000u))
            goto next_target;
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        object = r_u32(row + 52u);
        value = r_u8(object + 34u);
        actor_type = value - 1u < 2u;
        if (identity == (sint32)r_u32(0x80116AB0u))
            seen_player = 1u;
        if (!include_owner && owner == identity)
            goto next_target;
        if (r_s16(r_u32(object + 24u) + 8u) <= 0 || !r_u32(object + 20u))
            goto next_target;
        if (identity != 666)
        {
            value = r_u32(row);
            if (r_s16(r_u32(0x80116B98u) + 20u * value) == 2)
                goto next_target;
        }
        if (reason == 18 && !actor_type)
            goto next_target;
        if (seen_player && r_u32(0x8012F144u))
        {
            candidate[0] = r_u32(0x8012F138u);
            candidate[1] = r_u32(0x8012F13Cu);
            candidate[2] = r_u32(0x8012F140u);
            candidate[3] = r_u32(0x8012F144u);
            candidate_bound = 1u;
        }
        else
        {
            candidate[0] = r_u32(r_u32(model + 12u) + 20u);
            candidate[1] = r_u32(r_u32(model + 12u) + 24u);
            value = r_u32(r_u32(model + 12u) + 28u);
            candidate[1] = 0u - candidate[1];
            candidate[2] = value;
        }
        sub_800E0364(sf_draft_guest_address(candidate), sf_draft_guest_address(origin), sf_draft_guest_address(&distance));
        if (distance <= 0)
            distance = 1;
        if (distance > outer_radius)
            goto next_target;
        blocked = 0u;
        if (identity == (sint32)r_u32(0x80116AB0u))
        {
            if (!origin_bound)
            {
                origin[3] = sf_native_radial_position_padding(owner, 0u);
                origin_bound = 1u;
            }
            if (!candidate_bound)
            {
                candidate[3] = sf_native_radial_position_padding(owner, model);
                candidate_bound = 1u;
            }
            query[0] = sf_draft_guest_address(candidate);
            query[1] = sf_draft_guest_address(origin);
            query[2] = 0u;
            query[3] = 0u;
            /* TODO Unproduced words 4 through 6 remain unused by 3A3C8 */
            query[7] = sf_draft_guest_address(&hit_flag);
            memset(&query[8], 0, 20u);
            sub_8003A3C8((sint32)sf_draft_guest_address(query));
            value = r_u32(0x80116B74u);
            if (value)
            {
                index = 0u;
                list = 0x80130F10u;
                cached_root = r_u32(0x80115CCCu);
                do
                {
                    entry = r_u32(list);
                    if ((uint32)distance < r_u32(entry + 4u))
                        break;
                    value = r_u32(entry + 8u);
                    if (!value)
                    {
                        blocked = 1u;
                        break;
                    }
                    target = -1;
                    if (entry && value == 1u)
                        target = (sint32)(r_u16(r_u32(entry + 72u) + 20u) & 1023u);
                    if (target != -1 && (r_u32(r_u32(cached_root + 76u * (uint32)target + 52u) + 32u) & 0xFF0010u) == 0x90000u)
                    {
                        blocked = 1u;
                        break;
                    }
                    value = r_u32(0x80116B74u);
                    index += 1u;
                    list += 4u;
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
                sf_native_arithmetic_exception(0x8006A4B8u, 0x8006AA14u);
            if (denominator == -1 && (uint32)numerator == 0x80000000u)
                sf_native_arithmetic_exception(0x8006A4B8u, 0x8006AA2Cu);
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
                if (actor_type && !(r_u32(r_u32(object + 28u) + 32u) & 4u)
                    && r_s16(r_u32(object + 24u) + 8u) != 32767)
                    sub_80058BC0(identity);
                if (r_s16(r_u32(object + 24u) + 8u) >= 2)
                    count = (sint32)((uint32)count + 1u);
            }
        }
        w_u32(0x80135D78u, origin[0]);
        w_u32(0x80135D7Cu, origin[1]);
        w_u32(0x80135D80u, origin[2]);
        if (reason == 18)
            return 1;
next_target:
        if (node)
            node = r_u32(node + 8u);
    }
}

uint32 sub_8006AAF0(sint32 identity, uint32 position, uint8 enabled)
{
    uint32 colour[4], payload[4], args[7], index, table, entity, state, extent = 640u;
    uint32 result = enabled, player, flags;
    sint32 spawned;
    FUNCTION_MARKER(0x8006AAF0u, "SCUS_942.40");
    for (index = 0u; index < 4u; ++index)
        colour[index] = r_u32(0x800120B4u + 4u * index);
    for (index = 0u; index < 4u; ++index)
        payload[index] = r_u32(0x800120C4u + 4u * index);
    if (enabled)
    {
        sub_80046550((sint16)identity, 19);
        if (identity != -1)
        {
            table = r_u32(0x80115CCCu);
            entity = r_u32(table + 76u * (uint32)identity + 52u);
            state = r_u32(entity + 28u);
            if (state && r_u8(state + 82u) == 9u)
                extent = 320u;
        }
    }
    args[0] = (uint32)(sint32)(sint16)identity;
    args[1] = position;
    args[2] = (r_u32(0x8010C5F8u) >> 6) & 1023u;
    args[3] = extent;
    args[4] = extent;
    args[5] = 17u;
    args[6] = 1u;
    spawned = (sint32)sf_draft_call(0x8006A4B8u, 7u, args);
    args[0] = spawned <= 0 && enabled ? 0xFFFFFFFFu : 666u;
    args[1] = position;
    args[2] = sf_draft_guest_address(colour);
    args[3] = 4096u;
    args[4] = 1u;
    sub_8004F6DC((sint32)args[0], position, (sint32)args[2], 4096, 1);
    if (spawned > 0)
        sub_8004FBA0(-1, position, 4096, -1, 0, 50, 75);
    sub_80020724(0u, 5, 1, sf_draft_guest_address(payload), 0u, position);
    if (enabled)
    {
        player = r_u32(0x80116AB0u);
        flags = r_u8(0x8011691Cu);
        result = flags & (identity == (sint32)player ? 0xFEu : 0xFDu);
        w_u8(0x8011691Cu, (uint8)result);
    }
    return result;
}

sint32 sub_8006BF1C(void)
{
    uint32 i;
    FUNCTION_MARKER(0x8006BF1Cu, "SCUS_942.40");
    if (!r_u8(SF_DRAFT_GP + 956u))
        return 0;
    for (i = 0; i < 6u; ++i)
    {
        if (i == 3u)
            sub_800C0C74();
        else if (i != 4u)
            sub_800C2AA8(r_u32(0x8011E8A0u + 4u * i));
    }
    for (i = 0; i < 10u; ++i)
    {
        w_u32(0x8011E8C8u + 12u * i, 0xFFFFFFFFu);
        w_u32(0x8011E8CCu + 12u * i, 0xFFFFFFFFu);
        w_u32(0x8011E8D0u + 12u * i, 0u);
    }
    w_u32(SF_DRAFT_GP + 2972u, 0u);
    return 0;
}

void sub_800C2AA8(uint32 resource)
{
    uint32 count;
    sint16 index;
    FUNCTION_MARKER(0x800C2AA8u, "SCUS_942.40");
    /* Native sequence cleanup caller ignores incidental original results */
    count = r_u8(resource + 12u);
    for (index = 0; index < (sint32)count; ++index)
        sub_800C2900((sint32)resource, index);
}

void sub_8006BFF0(sint32 mode, uint32 channel, sint32 entity, sint32 left, sint16 right)
{
    sint16 output[2];
    uint32 sequence;
    FUNCTION_MARKER(0x8006BFF0u, "SCUS_942.40");
    sub_8006B90C(mode, channel, entity, 0u,
        sf_draft_guest_address(&output[0]), sf_draft_guest_address(&output[1]));
    if (left != -1)
        output[0] = (sint16)left;
    if (output[1] != -1)
        output[1] = right;
    sequence = r_u32(0x8011E8A0u + 4u * (uint32)mode);
    sub_800C1CE0(sequence, (sint16)channel, output[1], 0, 0);
    sequence = r_u32(0x8011E8A0u + 4u * (uint32)mode);
    sub_800C12E4((sint32)sequence, (sint16)channel, output[0], 0, 0);
}

sint32 sub_8006C328(sint32 a1)
{
    static const sint16 ranges[12][2] = {
        {386, 475}, {386, 475}, {316, 381}, {206, 217},
        {277, 296}, {244, 276}, {137, 149}, {234, 243},
        {218, 233}, {297, 315}, {482, 495}, {476, 481}
    };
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
    return (uint32)sub_800C8A9C((sint32)0x8006C5F0u, 100, 0);
}

sint32 sub_8006CE48(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    uint32 combined = (uint32)a2 + (uint32)a4;
    uint32 slot = 0x8011E8A0u + 4u * (uint32)a1;
    uint32 resource, arguments[5];
    sint16 index = (sint16)combined, base, adjusted;
    sint32 random;
    FUNCTION_MARKER(0x8006CE48u, "SCUS_942.40");
    resource = r_u32(slot);
    base = (sint16)sub_800C277C(resource, index, -1);
    random = (sint32)sub_800EC8F4();
    resource = r_u32(slot);
    adjusted = (sint16)((uint32)(sint32)base + (uint32)(random % 3) - 1u);
    arguments[0] = resource;
    arguments[1] = (uint32)(sint32)index;
    arguments[2] = (uint32)(sint32)adjusted;
    arguments[3] = 0u;
    arguments[4] = 0u;
    sf_draft_call(0x800C2234u, 5u, arguments);
    sub_8006BC98(a1, combined, a3, 0u);
    arguments[0] = r_u32(slot);
    arguments[1] = (uint32)(sint32)index;
    arguments[2] = 0xFFFFFFFFu;
    arguments[3] = 0u;
    arguments[4] = 0u;
    return (sint32)sf_draft_call(0x800C2234u, 5u, arguments);
}

uint32 sub_8006E6A8(uint32 a0, sint32 a1, sint32 a2, uint32 a3, uint32 extra0, uint32 extra1, uint32 extra2, uint32 extra3, uint32 extra4)
{
    fprintf(stderr, "Untranslated native boundary sub_8006E6A8 (SCUS_942.40)\n");
    abort();
}

sint32 sub_8006ED44(uint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_8006ED44 (SCUS_942.40)\n");
    abort();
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
    struct { uint16 basis[10]; uint32 translation[3]; } matrices[2];
    uint32 body, result, source, slot, index, offset, value, node;
    uint32 random[3], angles[3];
    FUNCTION_MARKER(0x8007EFD0u, "SCUS_942.40");
    result = r_u8(entity + 34u) - 1u < 2u;
    if (!result)
        return result;
    body = r_u32(entity + 8u);
    result = r_u32(r_u32(body + 16u) + 40u) & 0x400000u;
    if (!result)
        return result;
    result = r_u8(body + 8u) & 16u;
    if (result)
        return result;
    result = r_u32(entity + 12u);
    if (!result)
        return result;
    sub_8007ED18(r_u32(r_u32(body + 24u) + 56u), 0x8011F298u, 0x8011F2F8u);
    sub_8007ED18(r_u32(r_u32(r_u32(entity + 8u) + 24u) + 24u), 0x8011F2B8u, 0x8011F318u);
    sub_8007ED18(r_u32(r_u32(r_u32(entity + 8u) + 24u) + 48u), 0x8011F2D8u, 0x8011F338u);
    sub_800C777C(r_u32(r_u32(entity + 8u) + 12u));
    for (slot = 0u; slot < 2u; ++slot)
    {
        offset = slot ? 48u : 24u;
        for (index = 0u; index < 9u; ++index)
        {
            source = r_u32(r_u32(r_u32(entity + 8u) + 24u) + offset);
            value = r_u16(source + 2u * index);
            matrices[slot].basis[index] = (uint16)(index & 1u ? 0u - value : value);
        }
        for (index = 0u; index < 3u; ++index)
        {
            source = r_u32(r_u32(r_u32(entity + 8u) + 24u) + offset);
            value = r_u32(source + 20u + 4u * index);
            matrices[slot].translation[index] = index == 1u ? 0u - value : value;
        }
    }
    for (index = 0u; index < 15u; ++index)
    {
        node = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 4u * index);
        random[0] = ((uint32)sub_800EC8F4() & 255u) - 128u;
        random[1] = ((uint32)sub_800EC8F4() & 255u) - 128u;
        random[2] = ((uint32)sub_800EC8F4() & 255u) - 128u;
        if (index == 1u || index == 7u || index == 4u || index == 10u || index == 6u || index == 12u)
            continue;
        source = r_u32(r_u32(entity + 8u) + 36u);
        angles[0] = 0u - (uint32)(sint32)r_s16(source + 8u * index);
        source = r_u32(r_u32(entity + 8u) + 36u);
        angles[1] = (uint32)(sint32)r_s16(source + 8u * index + 2u);
        source = r_u32(r_u32(entity + 8u) + 36u);
        value = (uint32)(sint32)r_s16(source + 8u * index + 4u);
        angles[1] += random[1];
        angles[0] += random[0];
        angles[2] = random[2] - value;
        sub_800DBF98((sint32)node, (sint32)sf_draft_guest_address(angles));
    }
    sub_800C777C(r_u32(r_u32(entity + 8u) + 12u));
    node = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 24u);
    matrices[0].basis[9] = sf_native_model_jitter_padding(entity, 0u);
    sub_800DC40C(node, 0u, (sint32)sf_draft_guest_address(&matrices[0]));
    node = r_u32(r_u32(r_u32(entity + 8u) + 24u) + 48u);
    matrices[1].basis[9] = sf_native_model_jitter_padding(entity, 1u);
    sub_800DC40C(node, 0u, (sint32)sf_draft_guest_address(&matrices[1]));
    sub_800C777C(r_u32(r_u32(entity + 8u) + 12u));
    sub_8007EC58(r_u32(r_u32(r_u32(entity + 8u) + 24u) + 56u), 0x8011F298u);
    sub_8007EC58(r_u32(r_u32(r_u32(entity + 8u) + 24u) + 24u), 0x8011F2B8u);
    return (uint32)sub_8007EC58(r_u32(r_u32(r_u32(entity + 8u) + 24u) + 48u), 0x8011F2D8u);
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

sint32 sub_80083DF8(sint32 a1, sint32 a2)
{
    uint32 record = (uint32)a1, entity, state, table, definition, packet;
    uint32 first[3], second[3], centre[3], node, bounds, transform;
    uint32 translation_x, translation_y, translation_z, label_x, label_y;
    uint32 colour, row, magnitude, denominator, extent, packet_x, offset;
    sint32 width, quotient;
    uint32 special = 0u;
    FUNCTION_MARKER(0x80083DF8u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    entity = r_u32(table + 76u * r_u16(record + 22u) + 52u);
    state = table + 76u * (uint32)r_s16(entity + 2u);
    definition = r_u32(record);
    packet = 0x80120F84u + 48u * (uint32)a2;
    node = r_u32(r_u32(0x80116B98u) + 20u * r_u32(state) + 4u);
    if (!r_u8(node))
    {
        first[0] = r_u32(state + 24u);
        first[1] = r_u32(state + 28u);
        first[2] = r_u32(state + 32u);
        sub_800C6EAC(sf_draft_guest_address(first), sf_draft_guest_address(first));
        second[0] = first[0];
        second[1] = first[1];
        second[2] = first[2];
        goto projected;
    }
    if (r_u8(entity + 34u) == 2u)
    {
        if (!(r_u32(r_u32(entity + 28u) + 32u) & 0x200u))
        {
            if (r_u32(0x801169A4u) < r_u32(record + 8u))
                sub_80086050(a1);
            return 0;
        }
        second[0] = r_u32(r_u32(r_u32(r_u32(entity + 8u) + 24u) + 56u) + 20u);
        second[1] = r_u32(r_u32(r_u32(r_u32(entity + 8u) + 24u) + 56u) + 24u);
        second[2] = r_u32(r_u32(r_u32(r_u32(entity + 8u) + 24u) + 56u) + 28u);
        second[1] = 0u - second[1];
        transform = r_u32(r_u32(r_u32(entity + 8u) + 24u));
        first[0] = r_u32(transform + 20u);
        first[1] = 0u - r_u32(transform + 24u);
        first[2] = r_u32(transform + 28u);
        first[0] -= (uint32)(r_s16(transform + 2u) / 128);
        first[1] += (uint32)(r_s16(transform + 8u) / 128);
        first[2] -= (uint32)(r_s16(transform + 14u) / 128);
        special = 1u;
    }
    else
    {
        node = r_u32(entity + 8u);
        if (!r_u32(node))
            return 0;
        bounds = r_u32(node + 16u);
        second[0] = (uint32)((sint32)(r_u32(bounds) + r_u32(bounds + 16u)) / 2);
        first[0] = second[0];
        first[1] = 0u - r_u32(bounds + 4u);
        second[1] = 0u - r_u32(bounds + 20u);
        second[2] = (uint32)((sint32)(r_u32(bounds + 8u) + r_u32(bounds + 24u)) / 2);
        first[2] = second[2];
        sub_800DD950((sint32)sf_draft_guest_address(first), r_u32(r_u32(entity + 8u) + 12u), 0u, (sint32)sf_draft_guest_address(first));
        sub_800DD950((sint32)sf_draft_guest_address(second), r_u32(r_u32(entity + 8u) + 12u), 0u, (sint32)sf_draft_guest_address(second));
        node = r_u32(0x80115D84u);
        if (!node)
        {
            /* TODO Bind the camera output consumed when the camera list is absent */
            transform = sf_native_object_label_input(record, 1u);
            sub_80018430(node, sf_draft_guest_address(&transform));
        }
        else
            sub_80018430(node, sf_draft_guest_address(&transform));
        sub_800C8D98((sint32)transform);
        translation_x = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 20u);
        translation_y = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 24u);
        translation_z = r_u32(r_u32(r_u32(entity + 8u) + 12u) + 28u);
        first[1] -= translation_y;
        first[0] += translation_x;
        second[1] -= translation_y;
        second[0] += translation_x;
        first[2] += translation_z;
        second[2] += translation_z;
    }
    sub_800C6EAC(sf_draft_guest_address(first), sf_draft_guest_address(first));
    sub_800C6EAC(sf_draft_guest_address(second), sf_draft_guest_address(second));
projected:
    if ((sint32)first[2] <= 0 && (sint32)second[2] <= 0)
    {
        if (r_u32(0x801169A4u) - r_u32(record + 4u) < 100u)
        {
            uint32 expiry = r_u32(record + 8u);
            if (expiry != 0xFFFFFFFFu)
                w_u32(record + 8u, expiry + 1u);
        }
        label_y = 300u;
        if (r_u32(packet))
        {
            sub_800C7BF8(r_s32(SF_DRAFT_GP + 3324u), packet);
            sub_800C7BF8(r_s32(SF_DRAFT_GP + 3324u), packet + 24u);
        }
        /* TODO Bind the unwritten X consumed by the hidden-label update */
        label_x = sf_native_object_label_input(record, 0u);
    }
    else
    {
        if ((sint32)second[2] >= (sint32)first[2])
            first[2] = second[2];
        second[2] = first[2];
        row = definition + 44u * r_u16(record + 12u);
        width = r_s16(row - 40u) + (sint32)r_u16(row - 36u) - r_s16(definition + 4u);
        if (first[0] != second[0] || first[1] != second[1])
            sub_80083B1C(sf_draft_guest_address(first), sf_draft_guest_address(second));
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
        label_y = centre[1] + 8u;
        if ((sint32)label_y < -80)
            label_y = (uint32)-80;
        if ((sint32)label_y >= 81)
            label_y = 80u;
        if ((sint32)(centre[0] + (uint32)width + 8u) < 143)
        {
            w_u8(record + 20u, r_u8(record + 20u) & 0xBFu);
            label_x = centre[0] + 8u;
            if ((sint32)label_x < -142)
                label_x = (uint32)-142;
            packet_x = label_x;
            extent = 6u;
        }
        else
        {
            magnitude = 150u - centre[0];
            denominator = (uint32)width + 16u;
            quotient = sf_83df8_divide((sint32)(6u * magnitude), (sint32)denominator);
            label_x = 142u;
            extent = quotient < 0 ? 0u : (uint32)quotient;
            quotient = sf_83df8_divide((sint32)((uint32)width * magnitude), (sint32)denominator);
            if (quotient < 0)
                quotient = 0;
            packet_x = 142u - (uint32)quotient;
            w_u8(record + 20u, r_u8(record + 20u) | 0x40u);
        }
        if (r_u32(0x801169A4u) < r_u32(record + 8u))
        {
            offset = (0u - centre[1]) << 16;
            w_u32(packet + 16u, (uint16)centre[0] | offset);
            offset = (0u - label_y) << 16;
            w_u32(packet + 20u, (uint16)packet_x | offset);
            w_u32(packet + 40u, (uint16)(packet_x + extent) | offset);
            w_u32(packet + 44u, (uint16)(packet_x - 6u + extent) | offset);
            colour = ((uint32)r_u8(definition + 22u) << 16) + ((uint32)r_u8(definition + 21u) << 8) + r_u8(definition + 20u);
            colour |= 0x40000000u;
            w_u32(packet + 36u, colour);
            w_u32(packet + 12u, colour);
            if (!r_u32(packet))
            {
                sub_800C7BB0(r_s32(SF_DRAFT_GP + 3324u), packet);
                sub_800C7BB0(r_s32(SF_DRAFT_GP + 3324u), packet + 24u);
            }
        }
        label_y += 8u;
    }
    sub_80083750(a1, (sint16)label_x, (sint16)(0u - label_y));
    return r_u32(0x801169A4u) < r_u32(record + 8u);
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
        w_u8(object + 20u, (uint8)result);
    }
    return result;
}

sint32 sub_80085EB0(uint16 a1, uint32 a2, sint32 a3, sint32 a4)
{
    uint32 node, object, flags;
    uint16 bounds[2] = {0u, 300u}, item;
    FUNCTION_MARKER(0x80085EB0u, "SCUS_942.40");
    node = r_u32(SF_DRAFT_GP + 1136u);
    while (node)
    {
        object = r_u32(node);
        if (r_u8(object + 20u) & 2u)
        {
            if (r_u16(object + 22u) == a1)
                return 65535;
            bounds[0] = (uint16)(bounds[0] + 1u);
        }
        node = r_u32(node + 8u);
    }
    if ((sint16)bounds[0] >= 5)
        sub_800DDC34(1, 0u, 0x800124ECu, 2087);
    bounds[0] = 0u;
    item = (uint16)sub_8008507C(0, a2, a3, a4, sf_draft_guest_address(bounds), sf_draft_guest_address(bounds + 1));
    if (item == 65535u)
        return item;
    object = sub_80083584(item);
    sub_800834D8();
    sub_800DE5E0(0x801160D8u, (sint32)object);
    flags = r_u8(object + 20u);
    w_u8(object + 20u, (flags & 127u) | 2u);
    sub_800835C8((sint32)object);
    w_u16(object + 22u, a1);
    w_u8(object + 16u, 224u);
    w_u8(object + 17u, 224u);
    w_u8(object + 18u, 224u);
    return item;
}

uint32 sub_80087E74(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80087E74 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80089440(uint32 unused, uint32 buckets, uint32 bounds)
{
    uint32 first, second, origin, midpoint, centre, lower, upper, threshold;
    uint32 count, offset, result, slot;
    FUNCTION_MARKER(0x80089440u, "SCUS_942.40");
    first = r_u32(bounds + 4u);
    second = r_u32(bounds + 20u);
    origin = r_u32(buckets + 596u);
    midpoint = first + second;
    if ((sint32)midpoint < 0)
        midpoint = 0u - (uint32)((sint32)(0u - midpoint) >> 1);
    else
        midpoint = (uint32)((sint32)midpoint >> 1);
    centre = midpoint - origin;
    first = r_u32(bounds + 4u);
    second = r_u32(bounds + 20u);
    lower = ((sint32)first < (sint32)second ? first : second) - origin;
    upper = ((sint32)first < (sint32)second ? second : first) - origin;
    if (r_u32(bounds + 76u) >= 3u)
    {
        threshold = r_u32(buckets + 580u);
        if ((sint32)threshold >= 0 && (sint32)upper >= 200 &&
            (sint32)(threshold + 224u) >= (sint32)lower)
        {
            offset = 360u;
            goto append;
        }
        threshold = r_u32(buckets + 580u);
        if ((sint32)upper >= (sint32)(threshold + 200u) && (sint32)lower < 225)
        {
            offset = 360u;
            goto append;
        }
    }
    if (r_u32(bounds + 76u) >= 2u)
    {
        if ((sint32)lower < 80)
        {
            if ((sint32)lower < 33 && (sint32)upper >= -48)
            {
                count = r_u32(buckets + 36u);
                result = count + 1u;
                if ((sint32)count >= 16)
                    return result;
                w_u32(buckets + 36u, result);
                slot = buckets + 4u * count;
                w_u32(slot + 40u, bounds);
                w_u32(bounds + 64u, centre);
            }
            offset = 144u;
            goto append;
        }
        if ((sint32)upper >= 80 && (sint32)lower < 201)
        {
            offset = 252u;
            goto append;
        }
    }
    result = r_u32(bounds + 76u) < 3u;
    if (result)
        return (uint32)((sint32)upper < 224);
    result = (uint32)((sint32)upper < 224);
    if (result)
        return result;
    result = (uint32)((sint32)lower < 417);
    if (!result)
        return result;
    offset = 468u;
append:
    count = r_u32(buckets + offset);
    result = count + 1u;
    if ((sint32)count >= 16)
        return result;
    w_u32(buckets + offset, result);
    result = buckets + 4u * count;
    w_u32(result + offset + 4u, bounds);
    w_u32(bounds + 64u, centre);
    return result;
}

uint32 sub_8008B7C8(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8008B7C8 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8008B8B0(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8008B8B0 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8008BEA0(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8008BEA0 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8008C358(sint16 identity, sint16 event)
{
    uint32 index, count, slot, result;
    sint32 existing;
    FUNCTION_MARKER(0x8008C358u, "SCUS_942.40");
    if (r_u32(0x801169E0u))
    {
        for (index = 0u; index < 2u; ++index)
        {
            if (r_s16(0x80116830u + 2u * index) == -1)
            {
                result = 0x80116830u + 2u * index;
                w_u16(result, (uint16)identity);
                return result;
            }
        }
        return 4u;
    }
    count = r_u32(SF_DRAFT_GP + 3028u);
    index = 0u;
    while ((sint32)index < (sint32)count)
    {
        existing = r_s16(0x8012175Au + 6u * index);
        ++index;
        if (existing == identity)
            return (uint32)existing;
    }
    count = r_u32(SF_DRAFT_GP + 3028u);
    result = count << 1;
    if ((sint32)count < 2)
    {
        slot = 6u * count;
        w_u16(0x8012175Cu + slot, (uint16)event);
        w_u16(0x8012175Au + slot, (uint16)identity);
        sf_draft_call(0x8008C10Cu, 3u, (uint32[]){(uint32)(sint32)identity, (uint32)(sint32)event, count});
        result = r_u32(SF_DRAFT_GP + 3028u) + 1u;
        w_u32(SF_DRAFT_GP + 3028u, result);
    }
    return result;
}

uint32 sub_8008C464(sint16 identity)
{
    uint32 count, index = 0u, item, type, table, types, type_index, result;
    FUNCTION_MARKER(0x8008C464u, "SCUS_942.40");
    count = r_u32(SF_DRAFT_GP + 3028u);
    if ((sint32)count > 0)
    {
        do
        {
            if (r_s16(0x8012175Au + 6u * index) == identity)
            {
                item = r_u16(0x80121758u + 6u * index);
                if (item != 0xFFFFu)
                    sub_80086018(item);
                sub_8008BF10((sint32)index);
                break;
            }
            count = r_u32(SF_DRAFT_GP + 3028u);
            ++index;
        } while ((sint32)index < (sint32)count);
    }
    if (identity == 666)
        type = 666u;
    else
    {
        table = r_u32(0x80115CCCu);
        type_index = r_u32(table + 76u * (uint32)(sint32)identity);
        types = r_u32(0x80116B98u);
        type = r_u16(types + 20u * type_index);
    }
    result = type << 16;
    if (type - 79u >= 2u)
    {
        result = (uint32)(sint32)(sint16)type;
        if ((sint16)type != 44)
            return result;
    }
    count = r_u32(SF_DRAFT_GP + 3032u);
    if ((sint32)count <= 0)
        return result;
    index = 0u;
    do
    {
        if (r_s16(0x80121738u + 8u * index) == identity)
            return (uint32)sub_8008BFEC((sint32)index);
        ++index;
        result = (sint32)index < (sint32)count;
    } while (result);
    return result;
}

uint32 sub_8008C5E0(void)
{
    uint32 index = 0u, source = 0x8012175Au, destination = 0x80116830u;
    uint32 result;
    sint32 id;
    FUNCTION_MARKER(0x8008C5E0u, "SCUS_942.40");
    if (r_s32(0x8011683Cu) > 0)
    {
        do
        {
            ++index;
            w_u16(destination, r_u16(source));
            id = r_s16(source);
            source += 6u;
            /* Four semantic payload words are zero */
            sub_80015364(19, 5, id, id, 0, 0, 0, 0);
            destination += 2u;
        } while ((sint32)index < r_s32(0x8011683Cu));
    }
    result = (sint32)index < 2;
    if (result)
    {
        destination = 0x80116830u + index * 2u;
        do
        {
            w_u16(destination, 0xffffu);
            ++index;
            result = (sint32)index < 2;
            destination += 2u;
        } while (result);
    }
    return result;
}

void sub_8008C6A4(void)
{
    uint32 index;
    sint32 identity;
    FUNCTION_MARKER(0x8008C6A4u, "SCUS_942.40");
    for (index = 0u; index < 2u; ++index)
    {
        identity = r_s16(0x80116830u + 2u * index);
        if (identity == -1)
            break;
        /* Four semantic payload words are zero */
        sub_80015364(18u, 5u, identity, identity, 0, 0, 0, 0);
    }
}

uint32 sub_8008C928(uint32 entity, uint8 flags)
{
    sint16 first, second, identity, event;
    uint32 stride, value, multiplier, delay = 0u;
    FUNCTION_MARKER(0x8008C928u, "SCUS_942.40");
    sub_8008C900(flags, sf_draft_guest_address(&first), sf_draft_guest_address(&second));
    if (second)
    {
        stride = 32u * (uint32)(sint32)second;
        identity = r_s16(entity + 2u);
        event = r_s16(0x8010C39Cu + stride);
        sub_8008C358(identity, event);
        if ((uint32)(uint16)second - 19u < 2u || second == 16)
            delay = r_u8(0x8010C38Eu + 32u * (uint32)(sint32)second);
        else
        {
            stride = 32u * (uint32)(sint32)second;
            multiplier = r_u32(0x8010C390u + stride);
            value = r_u8(0x8010C38Du + stride);
            delay = value * ((multiplier & 7u) + 1u);
        }
    }
    if (first)
    {
        identity = r_s16(entity + 2u);
        event = r_s16(0x80116384u + 2u * (uint32)(sint32)first);
        sub_8008C358(identity, event);
    }
    identity = r_s16(entity + 2u);
    return (uint32)sub_8008CC68((uint32)(sint32)identity, (uint32)(sint32)first, (uint32)(sint32)second, delay, 1u);
}

uint32 sub_8008CA44(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8008CA44 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8008CB5C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8008CB5C (SCUS_942.40)\n");
    abort();
}

uint32 sub_8008D634(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8008D634 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8008D6E8(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8008D6E8 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80090490(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80090490 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80090CDC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80090CDC (SCUS_942.40)\n");
    abort();
}

uint32 sub_80091C14(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80091C14 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80092808(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80092808 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800932DC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800932DC (SCUS_942.40)\n");
    abort();
}

sint32 sub_800BF108(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_800BF108 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800BF9E4(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_800BF9E4 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800BFA30(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_800BFA30 (SCUS_942.40)\n");
    abort();
}

void sub_800C0D4C(void)
{
    uint32 sequence, record, slot, index, volume, bank;
    sint32 sequence_id, selected, count;
    sint16 pan, left, right;
    FUNCTION_MARKER(0x800C0D4Cu, "SCUS_942.40");
    sequence = r_u32(SF_DRAFT_GP + 1884u);
    if (!sequence)
        return;
    record = sequence + 24u * (uint32)(sint32)r_s16(SF_DRAFT_GP + 1892u);
    volume = r_u8(record + 9u);
    pan = r_s16(record + 10u);
    sub_800C5D58(volume, (uint32)(sint32)pan);
    selected = r_s16(SF_DRAFT_GP + 1892u);
    sequence = r_u32(SF_DRAFT_GP + 1884u);
    record = sequence + 24u * (uint32)selected;
    volume = r_u8(record + 9u);
    pan = r_s16(record + 10u);
    bank = r_u8(record + 18u);
    sub_800C34C0((sint16)volume, pan, sf_draft_guest_address(&left), sf_draft_guest_address(&right), (sint16)bank);
    selected = r_s16(SF_DRAFT_GP + 1892u);
    sequence = r_u32(SF_DRAFT_GP + 1884u);
    record = sequence + 24u * (uint32)selected;
    sequence_id = sub_800C302C((sint16)r_u8(record + 3u));
    if (sequence_id != -1)
    {
        slot = 0x8012FF98u + 4u * (uint32)sequence_id;
        count = r_s16(r_u32(slot) + 6u);
        index = 0u;
        if (count > 0)
        {
            do
            {
                selected = r_s16(SF_DRAFT_GP + 1892u);
                sequence = r_u32(SF_DRAFT_GP + 1884u);
                record = sequence + 24u * (uint32)selected;
                volume = r_u8(record + 3u);
                sub_800F7AFC((sint32)volume, (sint16)index, (uint16)left, (uint16)right);
                count = r_s16(r_u32(slot) + 6u);
                ++index;
            } while ((sint32)index < count);
        }
    }
    sub_800C0A78(!left && !right);
}

uint32 sub_800C46F0(sint16 a1, sint32 a2, sint16 a3)
{
    fprintf(stderr, "Untranslated native boundary sub_800C46F0 (SCUS_942.40)\n");
    abort();
}

void sub_800C4AC4(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800C4AC4 (SCUS_942.40)\n");
    abort();
}

static uint32 sf_native_colour_script_add(uint32 first, uint32 second, uint32 site)
{
    uint32 result = first + second;
    if ((~(first ^ second) & (first ^ result)) & 0x80000000u)
        sf_native_arithmetic_exception(0x800C67CCu, site);
    return result;
}

static uint32 sf_native_colour_script_subtract(uint32 first, uint32 second, uint32 site)
{
    uint32 result = first - second;
    if (((first ^ second) & (first ^ result)) & 0x80000000u)
        sf_native_arithmetic_exception(0x800C67CCu, site);
    return result;
}

void sub_800C67CC(uint32 object, sint32 identity)
{
    uint32 table, entry, remaining = 16u, tag, block, offset, cursor, word, mode;
    uint32 base = 0u, base_known = 0u, accumulator = 0u, accumulator_known = 0u;
    uint32 colour, value, packed, address, component, count, target, selected;
    FUNCTION_MARKER(0x800C67CCu, "SCUS_942.40");
    entry = r_u32(object + 128u);
    if (!entry)
        return;
next_entry:
    tag = r_u16(entry);
    if (!remaining || tag == 65535u)
        return;
    entry += 4u;
    remaining -= 1u;
    if ((tag & 4095u) != (uint32)identity || !(tag & 0x8000u))
        goto next_entry;
    w_u16(entry - 4u, 4095);
next_block:
    table = r_u32(object + 128u);
    offset = r_u16(entry - 2u);
    block = table + offset;
    cursor = r_u32(block + 8u);
    if (!cursor)
    {
        cursor = block + 16u;
        do
        {
            word = r_u32(cursor);
            cursor += 4u;
        } while (word != 0xFF00C001u);
        cursor = sf_native_colour_script_add(cursor, 0u - 4u, 0x800C6888u);
        w_u32(block + 8u, cursor);
    }
    mode = r_u32(block + 12u);
    word = r_u32(cursor);
    w_u32(block + 4u, word & 255u);
    cursor += 4u;
next_command:
    word = r_u32(cursor);
    if ((sint32)word >= 0)
    {
        if (!base_known)
        {
            base = sf_native_colour_script_base(object, identity);
            base_known = 1u;
        }
        address = sf_native_colour_script_add((word >> 24) << 3, base, 0x800C68BCu);
        colour = r_u16(address + 6u);
        component = (uint32)(sint32)(sint8)(word >> 16);
        value = (colour >> 7) & 248u;
        value = (sint32)mode < 0 ? value - component : value + component;
        if (value & 256u)
            goto advance_command;
        packed = ((value + 4u) >> 3) << 10;
        component = (uint32)(sint32)(sint8)(word >> 8);
        value = (colour >> 2) & 248u;
        value = (sint32)mode < 0 ? value - component : value + component;
        if (!accumulator_known)
        {
            accumulator = sf_native_colour_script_accumulator(object, identity);
            accumulator_known = 1u;
        }
        accumulator = sf_native_colour_script_add(accumulator, value, 0x800C6924u);
        if (value & 256u)
            goto advance_command;
        packed |= ((value + 4u) >> 3) << 5;
        component = (uint32)(sint32)(sint8)word;
        value = (colour << 3) & 248u;
        value = (sint32)mode < 0 ? value - component : value + component;
        if (!(value & 256u))
            w_u16(address + 6u, (uint16)(packed | ((value + 4u) >> 3)));
advance_command:
        cursor += 4u;
        goto next_command;
    }
    if (word & 0xFF00u)
    {
        if (!(word & 0xA800u))
        {
            sf_native_arithmetic_exception(0x800C67CCu, 0x800C6A28u);
            goto select_object;
        }
        count = sf_native_colour_script_add(r_u32(block + 4u), 0u - 1u, 0x800C69A4u);
        if (word & 0x800u)
        {
            mode = r_u32(block + 12u);
            if ((sint32)mode >= 0)
            {
                mode = 0u - mode;
                w_u32(block + 12u, mode);
                count += 1u;
            }
        }
        mode = r_u32(block + 12u);
        if ((sint32)mode <= 0)
        {
            if ((sint32)count < 0)
                return;
            cursor = sf_native_colour_script_add(cursor, 0u - 4u, 0x800C69DCu);
            target = count | 0xFF00C000u;
            for (;;)
            {
                word = r_u32(cursor) & 0xFFFFDFFFu;
                value = sf_native_colour_script_subtract(word, target, 0x800C6A00u);
                cursor = sf_native_colour_script_add(cursor, 0u - 4u, 0x800C6A08u);
                if (!value)
                    break;
            }
            cursor = sf_native_colour_script_add(cursor, 4u, 0x800C6A0Cu);
        }
        w_u32(block + 8u, cursor);
        goto next_block;
    }
select_object:
    selected = word & 255u;
    if (selected == 255u)
        goto next_entry;
    address = sf_native_colour_script_add(object + 4u, selected << 2, 0x800C6A40u);
    address = r_u32(address);
    base = r_u32(address + 36u);
    base = sf_native_colour_script_add(base, address, 0x800C6A54u);
    base_known = 1u;
    cursor += 4u;
    goto next_command;
}

uint32 sub_800C6AC0(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800C6AC0 (SCUS_942.40)\n");
    abort();
}

void sub_800C83C4(void)
{
    uint32 node;
    FUNCTION_MARKER(0x800C83C4u, "SCUS_942.40");
    node = r_u32(SF_DRAFT_GP + 2068u);
    while (node)
    {
        uint32 animation = r_u32(node), period, timer, index, frame, destination;
        sint32 x, y, updated;
        uint32 count;
        PSX_RECT rectangle;
        rectangle.w = (sint16)r_u8(animation + 8u);
        rectangle.h = (sint16)r_u8(animation + 9u);
        period = r_u8(animation + 5u);
        if (!period)
            return;
        frame = r_u32(animation + 12u);
        timer = r_u32(SF_DRAFT_GP + 2080u);
        if ((sint32)timer < (sint32)(frame + period))
            return;
        index = r_u16(animation + 6u);
        w_u32(animation + 12u, timer);
        frame = r_u32(animation + 20u) + 4u * (uint32)(sint32)(sint16)index;
        w_u16(animation + 6u, (uint16)(index + 1u));
        rectangle.x = (sint16)r_u16(frame);
        rectangle.y = (sint16)r_u16(frame + 2u);
        destination = r_u32(animation + 16u);
        x = r_s16(destination);
        y = r_s16(destination + 2u);
        MoveImage(&rectangle, x, y);
        updated = r_s16(animation + 6u);
        count = r_u8(animation + 4u);
        if (updated == (sint32)count)
            w_u16(animation + 6u, 0u);
        node = r_u32(node + 8u);
    }
}

uint32 sub_800CCABC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800CCABC (SCUS_942.40)\n");
    abort();
}

sint32 sub_800CD15C(sint32 a1, uint32 a2, sint32 a3)
{
    fprintf(stderr, "Untranslated native boundary sub_800CD15C (SCUS_942.40)\n");
    abort();
}

uint32 sub_800CD734(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800CD734 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800CDB80(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800CDB80 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800CDD04(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800CDD04 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800CDE04(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800CDE04 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800CFA20(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_800CFA20 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800CFC9C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800CFC9C (SCUS_942.40)\n");
    abort();
}

uint32 sub_800CFD84(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800CFD84 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800D0E94(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800D0E94 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800D2DD4(sint32 a1, sint32 a2, sint32 a3, uint32 a4)
{
    PsxGteSnapshot snapshot;
    uint32 result = 0u, data, model, section, tables, count, cursor, origin, candidate;
    uint32 x, y, z, screen, reference, colour, first, second, distance, best;
    sint32 dx, dy;
    FUNCTION_MARKER(0x800D2DD4u, "SCUS_942.40");
    if (a2 >= 0 && a2 < 15)
    {
        sf_character_event_write((uint32)a3 + 12u, 255u, 4);
        sub_800E95D4(2, (uint32)a3);
        sub_800C6F44(0x8010E1ECu);
        data = r_u32((uint32)a1 + 16u);
        data = r_u32(data + 32u);
        x = sf_character_event_read(a4, 4);
        y = sf_character_event_read(a4 + 4u, 4);
        z = sf_character_event_read(a4 + 8u, 4);
        sf_gte_write_data(1u, z);
        if (y == 0x80000000u)
            sf_native_arithmetic_exception(0x800D2DD4u, 0x800D2E74u);
        sf_gte_write_data(0u, (x & 65535u) | ((0u - y) << 16));
        sf_gte_execute(0x180001u);
        reference = sf_gte_read_data(14u);
        psx_gte_snapshot(&snapshot);
        colour = (uint16)snapshot.color.m[0][2];
        xport_gte_write_control(13u, 0u);
        xport_gte_write_control(14u, 0u);
        xport_gte_write_control(15u, 0u);
        xport_gte_write_control(16u, 0u);
        xport_gte_write_control(17u, colour);
        xport_gte_write_control(18u, 0u);
        xport_gte_write_control(19u, 0u);
        xport_gte_write_control(20u, 0u);
        count = r_u32(data + 8u);
        section = data + 36u;
        first = section + (count << 2);
        if ((~(section ^ (count << 2)) & (section ^ first)) & 0x80000000u)
            sf_native_arithmetic_exception(0x800D2DD4u, 0x800D2ED4u);
        section = first;
        tables = r_u32((uint32)a1 + 24u);
        r_u32(data + 4u);
        while (a2)
        {
            first = r_u32(section);
            tables += 4u;
            a2 -= 1;
            section += first;
        }
        sub_800C6F44(r_u32(tables));
        count = r_u32(section + 52u);
        origin = section + 68u;
        if (count)
        {
            count = r_u32(section + 8u);
            cursor = origin;
            do
            {
                count -= 1u;
                cursor += 24u;
            } while (count);
            candidate = cursor;
            count = (uint32)(sint32)r_s16(section + 52u);
            sf_gte_write_data(6u, 0x34FFFFFFu);
            sf_gte_write_data(8u, 0u);
            best = 32767u;
            do
            {
                first = r_u32(cursor);
                sf_gte_write_data(0u, first);
                second = r_u32(cursor + 4u);
                sf_gte_write_data(1u, second);
                sf_gte_execute(0xE80413u);
                colour = sf_gte_read_data(22u) & 255u;
                count -= 1u;
                if (colour)
                {
                    first = cursor - candidate;
                    if (((cursor ^ candidate) & (cursor ^ first)) & 0x80000000u)
                        sf_native_arithmetic_exception(0x800D2DD4u, 0x800D2F80u);
                    model = first + origin;
                    if ((~(first ^ origin) & (first ^ model)) & 0x80000000u)
                        sf_native_arithmetic_exception(0x800D2DD4u, 0x800D2F84u);
                    first = r_u32(model);
                    sf_gte_write_data(0u, first);
                    second = r_u32(model + 4u);
                    sf_gte_write_data(1u, second);
                    sf_gte_execute(0x180001u);
                    screen = sf_gte_read_data(14u);
                    dx = (sint16)screen - (sint16)reference;
                    dy = (sint16)(screen >> 16) - (sint16)(reference >> 16);
                    distance = (uint32)(dx < 0 ? -dx : dx) + (uint32)(dy < 0 ? -dy : dy);
                    if (best >= distance)
                    {
                        result = cursor;
                        best = distance;
                    }
                }
                cursor += 8u;
            } while (count);
        }
    }
    sub_800E95D4(2, 0x800D2BD4u);
    return (sint32)result;
}

uint32 sub_800D37FC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800D37FC (SCUS_942.40)\n");
    abort();
}

uint32 sub_800D3B8C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800D3B8C (SCUS_942.40)\n");
    abort();
}

uint32 sub_800D3C6C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800D3C6C (SCUS_942.40)\n");
    abort();
}

sint32 sub_800D86C4(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800D86C4 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800D8FD4(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_800D8FD4 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800D990C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800D990C (SCUS_942.40)\n");
    abort();
}

void sub_800DDC34(sint8 a1, uint32 a2, uint32 a3, sint32 a4)
{
    fprintf(stderr, "Untranslated native boundary sub_800DDC34 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800E02DC(uint32 first, uint32 second, uint32 output)
{
    const uint32 *a = SF_DRAFT_PTR(uint32, first);
    const uint32 *b = SF_DRAFT_PTR(uint32, second);
    uint32 *destination = SF_DRAFT_PTR(uint32, output);
    uint32 ax, bx, az, bz, dx, dz, sum, difference;
    sint32 half, quarter;
    FUNCTION_MARKER(0x800E02DCu, "SCUS_942.40");
    ax = a[0];
    bx = b[0];
    dx = ax - bx;
    if ((sint32)dx < 0)
        dx = bx - ax;
    az = a[2];
    bz = b[2];
    dz = az - bz;
    sum = dx + dz;
    if ((sint32)dz < 0)
    {
        dz = bz - az;
        sum = dx + dz;
    }
    difference = dx - dz;
    half = (sint32)sum >> 1;
    quarter = (sint32)sum >> 2;
    if ((sint32)difference < 0)
        difference = dz - dx;
    if ((sint32)difference < half)
        sum -= (uint32)quarter;
    else if ((sint32)((uint32)half + (uint32)quarter) >= (sint32)difference)
        sum -= (uint32)((sint32)sum >> 3);
    destination[0] = sum;
    return 0u;
}

sint32 sub_800E2338(sint32 a1, sint32 a2, uint32 output)
{
    fprintf(stderr, "Untranslated native boundary sub_800E2338 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800E2814(uint32 a1, sint32 a2, uint32 a3)
{
    uint32 minimum[4], maximum[4], axis, current, end, value;
    FUNCTION_MARKER(0x800E2814u, "SCUS_942.40");
    if (!a1 || a2 <= 0 || !a3)
        return 1;
    for (axis = 0u; axis < 4u; ++axis)
        minimum[axis] = sf_character_event_read(a1 + 4u * axis, 4u);
    for (axis = 0u; axis < 4u; ++axis)
        maximum[axis] = sf_character_event_read(a1 + 4u * axis, 4u);
    if (a2 > 1)
    {
        current = a1 + 16u;
        end = a1 + 16u * (uint32)a2;
        do
        {
            for (axis = 0u; axis < 3u; ++axis)
            {
                value = sf_character_event_read(current + 4u * axis, 4u);
                if ((sint32)value < (sint32)minimum[axis])
                    minimum[axis] = value;
            }
            for (axis = 0u; axis < 3u; ++axis)
            {
                value = sf_character_event_read(current + 4u * axis, 4u);
                if ((sint32)value >= (sint32)maximum[axis])
                    maximum[axis] = value;
            }
            current += 16u;
        } while ((sint32)current < (sint32)end);
    }
    for (axis = 0u; axis < 4u; ++axis)
        sf_character_event_write(a3 + 4u * axis, minimum[axis], 4u);
    for (axis = 0u; axis < 4u; ++axis)
        sf_character_event_write(a3 + 16u + 4u * axis, maximum[axis], 4u);
    return 0;
}

uint32 sub_800E29B0(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800E29B0 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F58E8(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F58E8 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F5B18(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F5B18 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800FDB74(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800FDB74 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800FF3E8(sint32 a1)
{
    fprintf(stderr, "Untranslated native boundary sub_800FF3E8 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80080580(void)
{
    sint32 i = 0;
    uint32 offset = 0;
    FUNCTION_MARKER(0x80080580u, "SCUS_942.40.DEP");
    while (i < r_s32(SF_DRAFT_GP + 3304u))
    {
        uint32 record = r_u32(SF_DRAFT_GP + 3620u) + offset;
        uint32 object = r_u32(record + 4u);
        sint32 kind = r_s32(record + 16u);
        sint32 index = r_s32(record + 12u);
        if (!kind && !r_u32(r_u32(object + 16u) + 32u))
            sub_80080494(index);
        if (kind >= 2)
        {
            uint32 state = r_u32(object + 16u);
            if (!r_u32(state + 32u))
                w_u32(state + 32u, r_u32(r_u32(SF_DRAFT_GP + 3372u) + 60u * (uint32)index + 4u) & 0x7FFFFFFFu);
        }
        ++i;
        offset += 20u;
    }
    return (uint32)sub_800818D8();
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

uint32 sub_800ED234(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800ED234 (SCUS_942.40.DEP)\n");
    abort();
}

uint32 sub_8014748C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8014748C (TITLE.DEP.OVL)\n");
    abort();
}

uint32 sub_8014785C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8014785C (TITLE.DEP.OVL)\n");
    abort();
}

uint32 sub_80147F28(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80147F28 (TITLE.DEP.OVL)\n");
    abort();
}

uint32 sub_80149BEC(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80149BEC (TITLE.DEP.OVL)\n");
    abort();
}

uint32 sub_80146DE8(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80146DE8 (TITLE.MAIN.OVL)\n");
    abort();
}

uint32 sub_80017DD4(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80017DD4 (SCUS_942.40)\n");
    abort();
}

uint32 sub_80017E18(void)
{
    fprintf(stderr, "Untranslated native boundary sub_80017E18 (SCUS_942.40)\n");
    abort();
}

sint32 sub_8001D384(sint32 kind, sint32 a1, sint32 a2, sint32 a3, sint32 extra16, sint32 extra20, sint32 extra24, uint8 mode, uint8 flag)
{
    uint8 flags[2];
    uint32 index, selected, result;
    FUNCTION_MARKER(0x8001D384u, "SCUS_942.40");
    flags[1] = flag;
    flags[0] = mode;
    if (a1 == 2)
    {
        result = sub_80020990(sf_draft_guest_address(flags), (uint32)kind, (uint32)extra16, (uint32)extra24);
        if (!(uint8)result)
            return 0;
    }
    index = r_u32(r_u32(0x8011920Cu) + 4u * (uint32)kind);
    sub_8001D29C(index, (uint32)a1, (uint32)a2, (uint32)a3, (uint32)extra16, (uint32)extra20, flags[1]);
    result = (uint32)sub_8001C780(kind, (sint8)flags[0], (sint32)sf_draft_guest_address(flags + 1), sf_draft_guest_address(&selected));
    if ((uint8)result == 1u)
        sub_8001B584((sint32)selected, flags[0], (sint8)flags[1]);
    return sub_8001C838(kind, (sint8)flags[0]);
}

uint32 sub_800C9714(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800C9714 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800E4174(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800E4174 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800E4214(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800E4214 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800E95D4(sint32 light, uint32 descriptor)
{
    MATRIX directions, colors;
    GsF_LIGHT source;
    uint32 offset, word;
    sint32 result;
    memcpy(&source, SF_DRAFT_PTR(uint8, descriptor), sizeof(source));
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

uint32 sub_800E9CA4(uint32 source_ot, uint32 destination_ot)
{
    return GsSortOtPSX(source_ot, destination_ot);
}

uint32 sub_800EAF54(uint32 input, uint32 output)
{
    volatile uint32 *packed = SF_DRAFT_PTR(uint32, input);
    volatile uint32 *result = SF_DRAFT_PTR(uint32, output);
    uint32 xy = packed[0];
    uint32 z = packed[1];
    FUNCTION_MARKER(0x800EAF54u, "SCUS_942.40");
    sf_gte_write_data(0u, xy);
    sf_gte_write_data(1u, z);
    sf_gte_execute(0x486012u);
    result[0] = sf_gte_read_data(9u);
    result[1] = sf_gte_read_data(10u);
    result[2] = sf_gte_read_data(11u);
    return output;
}

uint32 sub_800ED598(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800ED598 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800ED830(uint8 command, uint32 parameter, uint32 result)
{
    return (uint32)CdControlB(command, SF_DRAFT_PTR(uint8, parameter), SF_DRAFT_PTR(uint8, result));
}

uint32 sub_800EF034(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800EF034 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F27A4(sint32 sequence, sint32 track, uint32 mask)
{
    return SsChannelMute((sint16)sequence, (sint16)track, (uint16)mask);
}

uint32 sub_800F2C24(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F2C24 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F5204(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F5204 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F5914(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F5914 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F6AC4(sint16 sequence, sint16 separation)
{
    const SpuVmGuestBinding vm = {0x80130FD8u, 0x80128880u, 0x8012FA30u, 0x8012FCDCu, 0x8012FD00u, 0x80130FF8u, 0x8012F948u, 0x8012CA08u, 0x8012C988u, 0x8012CA50u, 0x8012FF90u, 0x80115618u, 0x8013D478u, 0x8012CA48u, 0x8012EE54u, 0x80127D64u, 0x8013D628u};
    if (!spu_bind_vm_guest(&vm))
    {
        fprintf(stderr, "SF: Cannot bind original libsnd voice records\n");
        abort();
    }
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

uint32 sub_800F7494(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F7494 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F7974(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F7974 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F79B4(uint32 bank_program, uint32 note_fine, uint32 left, uint32 right)
{
    xport_libsnd_bind_voice_limits(0x80115618u, 0x8012FF90u);
    return SsVoKeyOn(bank_program, note_fine, (uint16)left, (uint16)right);
}

uint32 sub_800F7A94(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F7A94 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F8794(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F8794 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F903C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_800F903C (SCUS_942.40)\n");
    abort();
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
    fprintf(stderr, "Missing PsyQ __floatsidf boundary sub_800FEFE4 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800FF284(uint32 left_low, uint32 left_high, uint32 right_low, uint32 right_high)
{
    fprintf(stderr, "Missing PsyQ __gtdf2 boundary sub_800FF284 (SCUS_942.40)\n");
    abort();
}

uint32 sub_8010011C(void)
{
    fprintf(stderr, "Untranslated native boundary sub_8010011C (SCUS_942.40)\n");
    abort();
}

uint32 sub_801005E4(void)
{
    fprintf(stderr, "Untranslated native boundary sub_801005E4 (SCUS_942.40)\n");
    abort();
}

uint32 sub_801005F4(void)
{
    fprintf(stderr, "Untranslated native boundary sub_801005F4 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800F67E4(sint32 sequence, sint16 track)
{
    fprintf(stderr, "Untranslated native boundary sub_800F67E4 (SCUS_942.40)\n");
    abort();
}

uint32 sub_800F69F4(sint32 sequence, sint16 track)
{
    fprintf(stderr, "Untranslated native boundary sub_800F69F4 (SCUS_942.40)\n");
    abort();
}

sint32 sub_800EA514(uint32 a1, uint32 a2)
{
    sint16 *input = SF_DRAFT_PTR(sint16, a1);
    sint16 *output = SF_DRAFT_PTR(sint16, a2);
    VECTOR first = {input[0], input[1], input[2], 0};
    VECTOR second = {input[3], input[4], input[5], 0};
    VECTOR third;
    OuterProduct12(&first, &second, &third);
    OuterProduct12(&second, &third, &first);
    VectorNormal(&first, &first);
    VectorNormal(&second, &second);
    VectorNormal(&third, &third);
    output[0] = (sint16)first.vx;
    output[1] = (sint16)first.vy;
    output[2] = (sint16)first.vz;
    output[3] = (sint16)second.vx;
    output[4] = (sint16)second.vy;
    output[5] = (sint16)second.vz;
    output[6] = (sint16)third.vx;
    output[7] = (sint16)third.vy;
    output[8] = (sint16)third.vz;
    return (uint16)third.vz;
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

uint32 sub_800F28C4(sint16 a1, sint16 a2, uint32 a3)
{
    fprintf(stderr, "Missing native SDK adapter sub_800F28C4\n");
    abort();
}

uint32 sub_800F2940(sint16 a1, sint16 a2, sint16 a3, uint32 a4)
{
    fprintf(stderr, "Missing native SDK adapter sub_800F2940\n");
    abort();
}

sint32 sub_800FF410(uint32 value)
{
    fprintf(stderr, "Missing native SDK adapter sub_800FF410\n");
    abort();
}

sint32 sub_800FF814(sint32 a1, sint32 a2)
{
    fprintf(stderr, "Missing native SDK adapter sub_800FF814\n");
    abort();
}

sint32 sub_800FF894(sint32 a1, sint32 a2, sint32 a3)
{
    fprintf(stderr, "Missing native SDK adapter sub_800FF894\n");
    abort();
}

uint32 sub_8004FD20(sint16 identity, uint32 position, sint32 magnitude, sint32 mode)
{
    uint32 auxiliary, vertices = 0u, result, source, random_value, fourth;
    sint32 point[3], delta[3], node, ordinal, level;
    sint32 divisor = 9;
    const sint32 *position_view;
    FUNCTION_MARKER(0x8004FD20u, "SCUS_942.40");
    if ((sint32)identity < r_s32(0x80116A5Cu))
        sub_80017140(identity, sf_draft_guest_address(&auxiliary), sf_draft_guest_address(&vertices));
    sub_8004C5DC(16u, 0x808080u);
    if (!vertices)
    {
        position_view = SF_DRAFT_PTR(sint32, position);
        point[0] = position_view[0];
        w_u32(SF_DRAFT_GP + 0xD14u, 0x201010u);
        point[1] = position_view[1];
        if (magnitude >= 410)
            point[1] = (sint32)((uint32)point[1] + 112u);
        point[2] = position_view[2];
        result = sub_8004F378(-1, sf_draft_guest_address(point), 2, mode, identity, magnitude, 0);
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
    w_u32(SF_DRAFT_GP + 0xD14u, 0x41010u);
    level = r_s16(0x80130C88u);
    if (level == 19 && mode == 0)
    {
        sint32 scaled = (sint32)((uint32)magnitude + (uint32)(magnitude / 2));
        result = sub_8004F378(-1, sf_draft_guest_address(point), 2, 0, 0, scaled, 0);
        random_value = sub_800EC8F4();
        random_value = (random_value & 15u) + (sub_800EC8F4() & 7u);
        divisor = 2;
        w_u8(result + 39u, random_value);
        w_u32(result, ((identity & 1) ? 0x80000000u : 0x801F0000u) | 0x7F7Fu);
    }
    else
    {
        if (level == 19 && r_s16(0x80130C88u) == 19)
            magnitude >>= 1;
        result = sub_8004F378(-1, sf_draft_guest_address(point), 9, mode, identity, magnitude >> 1, 0);
    }
    if (!result)
        return result;
    source = r_u32(vertices + 4u);
    delta[0] = (sint32)((uint32)(sint32)r_s16(source + 8u) - (uint32)point[0]) >> 4;
    source = r_u32(vertices + 4u);
    delta[1] = (sint32)(((uint32)(sint32)r_s16(source + 10u) - (uint32)point[1]) << 8);
    source = r_u32(vertices + 4u);
    delta[2] = (sint32)((uint32)(sint32)r_s16(source + 12u) - (uint32)point[2]) >> 4;
    node = r_s16(result + 30u);
    ordinal = 1;
    while (node >= 0)
    {
        uint32 record = 0x80137740u + 104u * (uint32)node;
        fourth = sf_native_effect_velocity_padding(result, node);
        w_u32(record + 16u, (uint32)delta[0]);
        w_u32(record + 20u, (uint32)delta[1]);
        w_u32(record + 24u, (uint32)delta[2]);
        w_u32(record + 28u, fourth);
        w_u16(record + 96u, 18u);
        node = r_s16(record + 96u);
        w_u16(record + 36u, (uint16)ordinal);
        ordinal = (sint32)((uint32)ordinal + (uint32)(node / divisor));
        node = r_s16(record + 38u);
    }
    w_u16(result + 14u, (uint16)delta[0]);
    w_u16(result + 16u, (uint16)(delta[1] >> 12));
    w_u16(result + 26u, 0u);
    w_u16(result + 18u, (uint16)delta[2]);
    return result;
}

void sub_8004C5DC(uint32 first, uint32 second)
{
    FUNCTION_MARKER(0x8004C5DCu, "SCUS_942.40");
    w_u32(SF_DRAFT_GP + 0xA68u, first);
    w_u32(SF_DRAFT_GP + 0xA6Cu, second);
    w_u32(SF_DRAFT_GP + 0xA70u, 0u);
}

uint32 sub_8004F378(sint32 unused, uint32 position, sint32 kind, sint32 mode, sint32 identity, sint32 magnitude, sint32 spread)
{
    uint32 camera_root, camera, effect, record, value, wide_magnitude;
    sint32 direction[4], colour[4], camera_x, camera_y, camera_z;
    sint32 node, next, y, point_y, base, random_step;
    const sint32 *point;
    FUNCTION_MARKER(0x8004F378u, "SCUS_942.40");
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
        point = SF_DRAFT_PTR(sint32, position);
        direction[0] = (sint32)((uint32)point[0] - (uint32)camera_x);
        direction[1] = (sint32)((uint32)point[1] - (uint32)camera_y);
        direction[2] = (sint32)((uint32)point[2] - (uint32)camera_z);
        sub_800C720C(sf_draft_guest_address(direction), sf_draft_guest_address(direction));
        spread = 1023;
        direction[0] = (sint32)(0u - (uint32)direction[0]) >> 5;
        direction[1] = (sint32)(0u - (uint32)direction[1]) >> 5;
        direction[2] = (sint32)(0u - (uint32)direction[2]) >> 5;
    }
    wide_magnitude = (uint32)magnitude << 6;
    colour[0] = (sint32)(wide_magnitude - (uint32)magnitude) >> 12;
    colour[1] = colour[0];
    colour[2] = colour[0];
    /* Native XYZ extent padding does not affect effect geometry */
    colour[3] = 0;
    sub_8004C38C(position, sf_draft_guest_address(colour));
    sub_8004C70C(sf_draft_guest_address(direction), spread, 0);
    effect = (uint32)sub_8004C0E8(kind, 0);
    if (!effect)
        return effect;
    w_u8(effect + 35u, 0x80u);
    w_u16(effect + 26u, (uint16)((0u - (uint32)magnitude) << 8));
    w_u16(effect + 28u, 0u);
    w_u32(effect + 44u, 0u);
    w_u32(effect + 48u, 4u);
    sub_8004C7B0((sint32)effect, kind);
    node = r_s16(effect + 30u);
    value = wide_magnitude + ((uint32)magnitude << 5);
    w_u8(effect + 35u, (uint8)((sint32)value >> 12));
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
        base = r_s16(0x8010C240u + 12u * (uint32)(sint32)r_s16(effect + 28u)) - 1;
        random_step = 3;
    }
    while (node >= 0)
    {
        record = 0x80137740u + 104u * (uint32)node;
        y = r_s32(record + 4u);
        point = SF_DRAFT_PTR(sint32, position);
        point_y = point[1];
        next = r_s16(record + 38u);
        if (y < point_y)
            w_u32(record + 4u, ((uint32)point_y << 1) - (uint32)y);
        value = r_u32(record + 20u);
        if ((sint32)value < 0)
            value = 0u - value;
        w_u32(record + 20u, value);
        value = (sub_800EC8F4() & 7u) + (uint32)base;
        w_u16(record + 36u, (uint16)value);
        w_u16(record + 96u, (uint16)value);
        sub_800DE31C(record + 40u, random_step);
        w_u16(record + 100u, (uint16)base);
        w_u16(record + 98u, r_u16(effect + 28u));
        node = next;
    }
    w_u16(effect + 8u, (uint16)r_u32(0x8011CE48u));
    w_u16(effect + 10u, (uint16)r_u32(0x8011CE4Cu));
    value = r_u32(0x8011CE50u);
    w_u16(effect + 32u, (uint16)identity);
    w_u32(effect, 0u);
    w_u8(effect + 38u, 0xF0u);
    w_u16(effect + 12u, (uint16)value);
    return effect;
}

void sub_80029F74(uint32 queue, uint32 channel, uint32 event, uint32 entity)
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
        count = r_u32(queue + 4u);
        w_u32(queue + 4u, count + 1u);
        sub_80016834((sint32)0x8002A0A4u, 1, (sint32)queue);
    }
}

void sub_8002A0A4(uint32 queue)
{
    uint32 origin[4], point[3], distance, source, table, identity, entity, row, channel, event;
    sint32 count, index;
    FUNCTION_MARKER(0x8002A0A4u, "SCUS_942.40");
    if (!r_u32(queue + 4u))
        return;
    source = r_u32(r_u32(0x80116B9Cu) + 12u);
    origin[0] = r_u32(source);
    origin[1] = r_u32(source + 4u);
    origin[2] = r_u32(source + 8u);
    origin[3] = r_u32(source + 12u);
    count = r_s32(queue + 4u);
    for (index = 0; index < count; ++index)
    {
        identity = r_u32(queue + 8u + 4u * (uint32)index);
        table = r_u32(0x80115CCCu);
        entity = r_u32(table + 76u * identity + 52u);
        row = table + 76u * (uint32)(sint32)(sint16)identity;
        point[0] = r_u32(row + 24u);
        point[1] = r_u32(row + 28u);
        point[2] = r_u32(row + 32u);
        sub_800E02DC(sf_draft_guest_address(origin), sf_draft_guest_address(point), sf_draft_guest_address(&distance));
        if ((r_u8(entity) & 0x40u) && (sint32)distance < 960 && !(r_u8(entity + 1u) & 0x7Fu))
        {
            channel = r_u32(queue + 56u);
            event = r_u32(queue + 60u);
            sub_80029EF4((sint32)channel, event, entity);
        }
        if ((sint32)distance >= 961 && (r_u8(entity + 1u) & 0x7Fu))
        {
            channel = r_u32(queue + 56u);
            sub_80029F34((sint32)channel, entity);
        }
    }
    sub_80016834((sint32)0x8002A0A4u, 5, (sint32)queue);
}
