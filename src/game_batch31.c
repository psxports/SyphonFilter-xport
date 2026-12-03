#include "game_draft.h"
#include "batch.h"
void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

void sf_draft_missing_gte_800D1898_1(sint32 *output1);
void sf_draft_missing_gte_800D1898_2(sint32 *output1);
void sf_draft_missing_gte_800D3CB4_1(sint32 input1, sint32 *output2);
/* TODO Resolve external dependency signatures */
void sub_80016DA0(uint32 entity);

sint32 sub_800EA3A4(sint32 angle);
uint32 sub_800EA904(sint32 value);

void sub_80087DA0(void)
{
    FUNCTION_MARKER(0x80087DA0, "SCUS_942.40");
    uint32 index;
    uint32 row = 0x8012CD3C;
    for (index = 0; index < 30; ++index)
    {
        uint32 vertex;
        uint32 base = 0x8012D264 + 32 * index;
        w_u32(row + 8, 0);
        for (vertex = 0; vertex < 4; ++vertex)
        {
            uint32 position = base + 8 * vertex;
            w_u32(row + 28 + 4 * vertex, position);
            w_u16(position, 0);
            w_u16(position + 2, 0);
            w_u16(position + 4, 0);
        }
        w_u32(row + 16, row + 20);
        w_u16(row + 20, 0);
        w_u16(row + 22, 0);
        w_u16(row + 24, 0);
        w_u32(row + 12, 0x8012D624 + index);
        w_u8(0x8012D624 + index, 0);
        w_u32(row, 0);
        w_u32(row + 4, 0);
        row += 44;
    }
    sub_80087E64();
}

uint32 sub_80092308(uint32 a1, uint32 a2)
{
    uint32 timer, result;
    FUNCTION_MARKER(0x80092308u, "SCUS_942.40");
    w_u32(0x8011699Cu, a1);
    if (a1 != 0u)
    {
        w_u32(a1 + 16u, r_u32(0x80121930u));
        w_u32(a1 + 20u, r_u32(0x80121934u));
        w_u32(a1 + 24u, r_u32(0x80121938u));
        w_u32(a1 + 28u, r_u32(0x8012193Cu));
        w_u32(a1 + 32u, r_u32(0x80121940u));
        w_u32(a1 + 36u, r_u32(0x80121944u));
    }
    timer = r_u32(0x80121948u);
    if (timer == 0u)
        result = sub_8004024C();
    else
    {
        result = 0x7FFFFFFF;
        if (timer != 0x7FFFFFFFu)
            sub_8004027C(timer);
    }
    if (a2 != 0u)
    {
        result = r_u32(0x8012194Cu);
        w_u32(a2, result);
    }
    return result;
}

void sub_8006DA20(sint32 a1, sint32 a2)
{
    uint32 state, node, index;
    sint32 best, score;
    FUNCTION_MARKER(0x8006DA20u, "SCUS_942.40");
    if (!a1)
        return;
    state = r_u32((uint32)a1 + 12u);
    if (!state)
        return;
    state = r_u32(state + 416u);
    if (!state)
        return;
    if (a2 < 0)
    {
        best = 0x7FFFFFFF;
        node = r_u32(state + 56u);
        while (node)
        {
            uint32 end = r_u32(node + 64u);
            uint32 start = r_u32(node + 20u);
            score = (sint32)(end - start);
            if (score < best)
            {
                best = score;
                w_u32(state + 40u, node);
            }
            node = r_u32(node + 372u);
        }
    }
    else if (!a2)
        w_u32(state + 40u, 0u);
    else
    {
        index = 1u;
        node = r_u32(state + 56u);
        while (index != (uint32)a2 && node)
        {
            ++index;
            node = r_u32(node + 372u);
        }
        w_u32(state + 40u, node);
    }
}

sint32 sub_800232E0(sint16 identity, sint32 event)
{
    uint32 entity, state, selector, result;
    FUNCTION_MARKER(0x800232E0u, "SCUS_942.40");
    result = (uint32)(sint32)identity << 2;
    if ((sint32)identity == r_s32(0x80116AB0u))
        return (sint32)result;
    entity = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)(sint32)identity + 52u);
    selector = (uint32)event - 10u;
    result = selector << 2;
    if (selector >= 76)
        return (sint32)result;
    switch (event)
    {
        case 10:
        case 11:
        case 46:
        case 47:
        case 48:
        case 62:
        case 72:
        case 76:
        case 85:
            result = 0x80023340u;
            state = r_u32(entity + 28u);
            if (state)
            {
                result = r_u32(state + 60u);
                if (result == (uint32)event)
                    w_u32(state + 60u, 0);
            }
            break;
        case 51:
            result = r_u32(entity + 28u);
            w_u32(result + 60u, 0);
            break;
        default:
            result = 0x80023374u;
            break;
    }
    return (sint32)result;
}

sint32 sub_800FFC10(void)
{
    FUNCTION_MARKER(0x800FFC10u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int v0;
    int result;

    (*SF_DRAFT_PTR(uint32, 0x80115BE8u)) = 0;
    sub_800E3F34();
    sub_801005F4(2u, 0x801279A8u);
    sub_801005E4(2u, 0x801279A8u);
    v0 = (*SF_DRAFT_PTR(uint32, 0x80115C10u));
    *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(uint32, 0x80115C10u))) = -2;
    *SF_DRAFT_PTR(_DWORD, (v0 + 4)) |= 1u;
    sub_800E4174(3u, 0u);
    sub_800E3F44();
    sf_draft_call((uint32)((*SF_DRAFT_PTR(uint32, 0x80115BB4u))), 1u, (const uint32[]){(uint32)((*SF_DRAFT_PTR(uint32, 0x80115BE4u)))});
    sf_draft_call((uint32)((*SF_DRAFT_PTR(uint32, 0x80115BB4u))), 1u, (const uint32[]){(uint32)((*SF_DRAFT_PTR(uint32, 0x80115BE4u)) + 240)});
    (*SF_DRAFT_PTR(uint32, 0x801279BCu)) = 0;
    (*SF_DRAFT_PTR(uint32, 0x801279B8u)) = 0;
    result = 1;
    (*SF_DRAFT_PTR(uint32, 0x80115BE8u)) = 1;
    return result;
}

sint32 sub_80016EDC(void)
{
    FUNCTION_MARKER(0x80016EDC, "SCUS_942.40");
    uint32 x = r_u32(0x80010108);
    uint32 y = r_u32(0x8001010C);
    uint32 z = r_u32(0x80010110);
    uint32 fourth = r_u32(0x80010114);
    sint32 result = r_s16(0x80115CB2);
    uint32 index = 0;
    if (result > 0)
    {
        do
        {
            sint32 offset = 4 * (sint16)index;
            uint32 entity = r_u32(0x80118330 + (uint32)offset);
            uint32 body;
            ++index;
            body = r_u32(entity + 12);
            w_u32(body + 388, x);
            w_u32(body + 392, y);
            w_u32(body + 396, z);
            w_u32(body + 400, fourth);
        } while ((sint16)index < r_s16(0x80115CB2));
        result = (sint32)(index << 16);
    }
    w_u16(0x80115CB2, 0);
    return result;
}

sint32 sub_800C964C(void)
{
    FUNCTION_MARKER(0x800C964C, "SCUS_942.40");
    uint8 alternate = r_u8(0x8012D97A) & 1;
    uint32 initial_packet = r_u32(0x8012C8A0);
    if (alternate)
    {
        uint32 arena = r_s16(0x8011645E) ? 0x8013D630 : 0x80141E30;
        w_u32(0x8012C8A0, arena);
        w_u32(0x801164A0, arena + 0x4730);
    }
    sub_800C956C(1);
    if (alternate)
        w_u32(0x8012C8A0, initial_packet);
    else
        sub_800C956C(0);
    if (r_u32(0x8011649C))
        return sub_800EC924(0x80116A28, 0x801164F0);
    return 0;
}

static sint32 sf_actor_motion_mode_values(sint32 a1, uint32 a2, sint32 a3, const sint32 *native_direction)
{
    uint32 body, motion, previous_mode;
    if (!a1)
        return 0;
    body = r_u32((uint32)a1 + 12u);
    if (!body)
        return 0;
    motion = r_u32(body + 408u);
    if (!motion)
        return 0;
    if (a2 || native_direction)
    {
        uint32 x = (native_direction ? (uint32)native_direction[0] : r_u32(a2));
        uint32 y = (native_direction ? (uint32)native_direction[1] : r_u32(a2 + 4u));
        uint32 z = (native_direction ? (uint32)native_direction[2] : r_u32(a2 + 8u));
        uint32 fourth = (native_direction ? (uint32)native_direction[3] : r_u32(a2 + 12u));
        w_u32(motion + 24u, x);
        w_u32(motion + 28u, y);
        w_u32(motion + 32u, z);
        w_u32(motion + 36u, fourth);
    }
    else
    {
        w_u32(motion + 24u, 0);
        w_u32(motion + 28u, 0);
        w_u32(motion + 32u, 0);
    }
    if (!r_u32(motion + 24u) && !r_u32(motion + 28u) && !r_u32(motion + 32u))
        a3 = 5;
    previous_mode = r_u32(motion + 60u);
    w_u32(motion + 60u, (uint32)a3);
    w_u32(motion + 64u, previous_mode);
    return 1;
}

sint32 sub_8004A18C(sint32 a1, uint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x8004A18Cu, "SCUS_942.40");
    return sf_actor_motion_mode_values(a1, a2, a3, NULL);
}

sint32 sf_actor_motion_mode_native(uint32 actor, const sint32 direction[4], sint32 mode)
{
    return sf_actor_motion_mode_values((sint32)actor, 0, mode, direction);
}

sint32 sub_80029CC4(uint32 a1)
{
    uint32 count = 0u, offset = 0u, flag;
    sint32 result;
    FUNCTION_MARKER(0x80029CC4u, "SCUS_942.40");
    w_u8(0x8010B5D0u, r_u8(a1));
    result = r_u8(a1);
    if (result)
    {
        do
        {
            flag = 0x80119440u + r_u32(r_u32(a1 + 4u) + offset);
            if (r_u8(flag))
                w_u32(r_u32(0x8010B5D4u) + offset, 0u);
            else
            {
                uint32 source, destination, value;
                w_u8(flag, 1u);
                source = r_u32(a1 + 4u);
                destination = r_u32(0x8010B5D4u);
                value = r_u32(source + offset);
                w_u32(destination + offset, value);
            }
            ++count;
            w_u32(r_u32(a1 + 4u) + offset, 0u);
            result = count < r_u8(a1);
            offset += 4u;
        } while (result);
    }
    w_u8(a1, 0u);
    return result;
}

static sint32 sf_fog_load_values(uint32 filename, const char *native_filename)
{
    uint32 header[512], transferred, handle, sector, index;
    sub_800DEC48();
    if ((native_filename ? sf_file_open_text_native(native_filename, 0x80116618) : sub_800DEEF4((sint32)filename, 0x80116618)) != 0)
        return 0;
    handle = r_u32(0x80116618);
    sf_file_read_buffer_native(handle, header, 2048, &transferred);
    if (transferred != 2048)
    {
        sub_800DDC34(1, 0, 0x800139D4, 132);
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 800DEC7C: archive header read is incomplete\n"));
        abort();
    }
    for (index = 0; index < 100; ++index)
        w_u32(0x80135BE8 + 4 * index, header[index]);
    handle = r_u32(0x80116618);
    w_u32(0x8011661C, 0x80135BE8);
    sector = (uint32)sub_800EDB24(handle);
    w_u32(r_u32(0x8011661C) + 8, sector);
    return 1;
}

sint32 sub_800DEC7C(uint32 filename)
{
    FUNCTION_MARKER(0x800DEC7Cu, "SCUS_942.40");
    return sf_fog_load_values(filename, NULL);
}

sint32 sf_fog_load_text_native(const char *filename)
{
    return sf_fog_load_values(0, filename);
}

void sf_angles_forward_native(const uint32 angles[3], sint32 output[3])
{
    SVECTOR rotation_angles;
    rotation_angles.vx = (sint16)(0 - angles[0]);
    rotation_angles.vy = (sint16)angles[1];
    rotation_angles.vz = (sint16)(0 - angles[2]);
    rotation_angles.pad = 0;
    MATRIX rotation;
    RotMatrixYXZ(&rotation_angles, &rotation);
    rotation.m[0][1] = (sint16)(0 - (uint16)rotation.m[0][1]);
    rotation.m[1][2] = (sint16)(0 - (uint16)rotation.m[1][2]);
    rotation.m[1][0] = (sint16)(0 - (uint16)rotation.m[1][0]);
    rotation.m[2][1] = (sint16)(0 - (uint16)rotation.m[2][1]);
    output[0] = rotation.m[0][2];
    output[1] = rotation.m[1][2];
    output[2] = rotation.m[2][2];
}

sint32 sub_800E0FE8(uint32 angles, uint32 output)
{
    uint32 input[3];
    sint32 forward[3];
    FUNCTION_MARKER(0x800E0FE8, "SCUS_942.40");
    input[0] = r_u32(angles);
    input[1] = r_u32(angles + 4);
    input[2] = r_u32(angles + 8);
    sf_angles_forward_native(input, forward);
    w_u32(output, forward[0]);
    w_u32(output + 4, forward[1]);
    w_u32(output + 8, forward[2]);
    return 0;
}

sint32 sub_80030EEC(uint32 actor)
{
    uint32 control, target, result;
    FUNCTION_MARKER(0x80030EECu, "SCUS_942.40");
    control = r_u32(actor + 20u);
    target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)r_s16(control) + 52u);
    if ((uint32)r_s16(actor + 2u) == r_u32(0x80116AB0u))
    {
        if ((r_u32(r_u32(actor + 16u)) & 0x100002u) == 0x100002u)
            w_u16(control + 72u, r_u16(r_u32(control + 48u) + 44u));
    }
    else
        w_u16(control + 72u, 0);
    result = r_u32(target + 16u);
    if (result)
    {
        uint32 mode = r_u8(result + 8u);
        result = 2;
        if (mode == 2)
        {
            result = r_u16(r_u32(control + 48u) + 44u);
            w_u16(control + 72u, (uint16)result);
        }
    }
    return (sint32)result;
}

void sub_80086050(uint32 head)
{
    FUNCTION_MARKER(0x80086050u, "SCUS_942.40");
    uint32 row, offset, index, value, deadline, current;
    while (head != 0u)
    {
        index = 1u;
        if (r_u16(head + 12u) > 1u)
        {
            offset = 44u;
            do
            {
                row = r_u32(head) + offset;
                value = r_u8(row - 24u);
                w_u8(row + 20u, value);
                row = r_u32(head) + offset;
                value = r_u8(row - 23u);
                w_u8(row + 21u, value);
                row = r_u32(head) + offset;
                value = r_u8(row - 22u);
                ++index;
                w_u8(row + 22u, value);
                current = r_u16(head + 12u);
                offset += 44u;
            } while (index < current);
        }
        deadline = r_u32(head + 8u);
        current = r_u32(0x801169A4u);
        if (current < deadline)
            w_u32(head + 8u, current);
        head = r_u32(head + 24u);
    }
}

static sint32 sf_motion_state_init_values(uint32 state, uint32 position, const uint32 *native_position)
{
    uint32 x, y, z, fourth, group, offset;
    static const uint32 groups[6] = {16, 32, 48, 80, 96, 112};
    if (position || native_position)
    {
        x = (native_position ? native_position[0] : r_u32(position));
        y = (native_position ? native_position[1] : r_u32(position + 4));
        z = (native_position ? native_position[2] : r_u32(position + 8));
        fourth = (native_position ? native_position[3] : r_u32(position + 12));
        w_u32(state, x);
        w_u32(state + 4, y);
        w_u32(state + 8, z);
        w_u32(state + 12, fourth);
        x = (native_position ? native_position[0] : r_u32(position));
        y = (native_position ? native_position[1] : r_u32(position + 4));
        z = (native_position ? native_position[2] : r_u32(position + 8));
        fourth = (native_position ? native_position[3] : r_u32(position + 12));
        w_u32(state + 64, x);
        w_u32(state + 68, y);
        w_u32(state + 72, z);
        w_u32(state + 76, fourth);
    }
    for (group = 0; group < 6; ++group)
    {
        offset = groups[group];
        w_u32(state + offset, 0);
        w_u32(state + offset + 4, 0);
        w_u32(state + offset + 8, 0);
    }
    return 1;
}

sint32 sub_800482B8(uint32 state, uint32 position)
{
    FUNCTION_MARKER(0x800482B8, "SCUS_942.40");
    return sf_motion_state_init_values(state, position, NULL);
}

sint32 sf_motion_state_init_native(uint32 state, const uint32 position[4])
{
    return sf_motion_state_init_values(state, 0, position);
}

sint32 sub_800C8218(uint32 owner, uint32 object)
{
    FUNCTION_MARKER(0x800C8218, "SCUS_942.40");
    if (r_u32(owner + 20))
        return 0;
    if (!object)
        return 1;
    uint32 model = r_u32(object + 16);
    uint32 node = r_u32(object);
    uint32 flags = r_u32(model + 40);
    if (!node)
        return 0;
    if (flags & 0x00400000)
    {
        for (;;)
        {
            uint32 entry = sub_800CB6DC(object, -1);
            if (!entry)
                break;
            sint16 identity = r_s16(entry + 4);
            sub_800CB994(object, identity);
        }
    }
    node = r_u32(object);
    sub_800DE6E0(owner + 140, node);
    w_u32(object, 0);
    return 0;
}

static uint32 sf_action_condition_values(uint32 entity, uint32 data, uint32 state, const uint8 *native_selector, sint32 parameter)
{
    uint32 slots = r_u32(r_u32(entity + 16u) + 12u) + 8u;
    uint32 selected = r_u32(slots);
    uint32 property;
    uint32 controller;
    uint32 flags;
    uint8 required;
    uint8 selector;
    if (selected != 0xFFFFFFFFu && r_u32(slots + (selected << 2) + 16u) == 2u)
        return 0u;
    selector = native_selector ? *native_selector : r_u8(state + 1u);
    property = sub_800282C4(data, selector, parameter);
    controller = r_u32(entity + 16u);
    required = r_u8(property + 4u);
    flags = r_u32(controller + 4u);
    if (!(flags & required))
        return 1u;
    return (flags & r_u8(property + 5u)) == 0u;
}

uint32 sub_8002833C(uint32 entity, uint32 data, uint32 state, sint32 parameter)
{
    FUNCTION_MARKER(0x8002833Cu, "SCUS_942.40");
    return sf_action_condition_values(entity, data, state, NULL, parameter);
}

uint32 sf_action_condition_native(uint32 actor, uint32 data, uint8 selector, sint32 parameter)
{
    return sf_action_condition_values(actor, data, 0, &selector, parameter);
}

sint32 sub_800171A8(uint32 names, sint32 output, sint32 first)
{
    FUNCTION_MARKER(0x800171A8, "SCUS_942.40");
    sint32 archive = first ? r_s32(0x80116AD0) : r_s32(0x80116910);
    uint32 index = 0;
    if (!r_u32(names))
        return 0;
    do
    {
        sint32 name = r_s32(names);
        uint32 slot = (uint32)output + 4 * ((uint32)first + index);
        names += 4;
        sub_800DFD64(archive, name, slot);
        ++index;
    } while (r_u32(names));
    return 0;
}

static sint32 sf_actor_pose_values(sint32 entity, uint32 output, uint32 *native_output)
{
    uint32 record = (uint32)entity;
    uint32 source, x, y, z, fourth;
    if (!record)
        return 0;
    source = r_u32(record + 12);
    if (source)
    {
        x = r_u32(source);
        y = r_u32(source + 4);
        z = r_u32(source + 8);
        fourth = r_u32(source + 12);
        if (native_output)
            native_output[0] = x;
        else
            w_u32(output, x);
        if (native_output)
            native_output[1] = y;
        else
            w_u32(output + 4, y);
        if (native_output)
            native_output[2] = z;
        else
            w_u32(output + 8, z);
        if (native_output)
            native_output[3] = fourth;
        else
            w_u32(output + 12, fourth);
    }
    else
    {
        x = r_u32(r_u32(r_u32(record + 8) + 12) + 20);
        if (native_output)
            native_output[0] = x;
        else
            w_u32(output, x);
        y = r_u32(r_u32(r_u32(record + 8) + 12) + 24);
        if (native_output)
            native_output[1] = y;
        else
            w_u32(output + 4, y);
        source = r_u32(r_u32(record + 8) + 12);
        y = native_output ? native_output[1] : r_u32(output + 4);
        z = r_u32(source + 28);
        if (native_output)
            native_output[1] = 0 - y;
        else
            w_u32(output + 4, 0 - y);
        if (native_output)
            native_output[2] = z;
        else
            w_u32(output + 8, z);
    }
    return 1;
}

sint32 sub_80048210(sint32 entity, uint32 output)
{
    FUNCTION_MARKER(0x80048210, "SCUS_942.40");
    return sf_actor_pose_values(entity, output, NULL);
}

sint32 sf_actor_pose_native(uint32 actor, uint32 position[4])
{
    return sf_actor_pose_values((sint32)actor, 0, position);
}

static uint32 sf_vector_metric_value(uint32 vector, const uint32 *native_vector)
{
    sint32 x = native_vector ? (sint32)native_vector[0] : r_s32(vector);
    if (x < 0)
        x = 0 - (uint32)x;
    sint32 y = native_vector ? (sint32)native_vector[1] : r_s32(vector + 4);
    sint32 z = native_vector ? (sint32)native_vector[2] : r_s32(vector + 8);
    if (y < 0)
        y = 0 - (uint32)y;
    if (z < 0)
        z = 0 - (uint32)z;
    if (x < y)
    {
        sint32 previous = x;
        x = y;
        y = previous;
    }
    if (x < z)
    {
        sint32 previous = x;
        x = z;
        z = previous;
    }
    uint32 sum = (uint32)y + (uint32)z;
    sint32 quarter = (sint32)sum >> 2;
    return (uint32)x + (uint32)quarter;
}

sint32 sub_800D9738(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800D9738, "SCUS_942.40");
    w_u32(output, sf_vector_metric_value(vector, NULL));
    return 1;
}

void sf_vector_metric_native(const uint32 vector[3], uint32 *metric)
{
    *metric = sf_vector_metric_value(0, vector);
}

uint32 sub_800CCB40(void)
{
    FUNCTION_MARKER(0x800CCB40, "SCUS_942.40");
    w_u16(0x8011644C, 0);
    w_u16(0x80116942, 0);
    w_u32(0x801164CC, 0);
    w_u32(0x8011647C, 0);
    w_u32(0x80116464, 0);
    w_u32(0x80116468, 0);
    w_u8(0x8011646C, 1);
    w_u32(0x80116470, 0);
    w_u32(0x80116478, 0);
    w_u32(0x801164DC, 0);
    w_u8(0x8011646D, 0);
    w_u8(0x8011646E, 0);
    w_u16(0x801164D8, 0);
    w_u16(0x801164DA, 0);
    w_u32(0x801164E0, 0);
    for (sint32 offset = 132; offset >= 0; offset -= 12)
        w_u32(0x80130078 + (uint32)offset, 0);
    w_u32(0x801164C4, 0);
    w_u16(0x80128DD4, 0);
    w_u32(0x80128DE8, 0);
    w_u16(0x801165CA, 0xFFFF);
    sub_800CBC7C();
    sub_800D0000();
    return sub_800CCDA8();
}

sint32 sub_800D89D8(uint32 node)
{
    FUNCTION_MARKER(0x800D89D8, "SCUS_942.40");
    if (!node)
        return 1;
    uint32 current = r_u32(0x801168A0);
    uint8 previous_lock = r_u8(0x801168A4);
    w_u8(0x801168A4, 1);
    uint32 previous = 0;
    while (current && current != node)
    {
        previous = current;
        current = r_u32(current + 12);
    }
    if (!current)
    {
        w_u8(0x801168A4, previous_lock);
        return 1;
    }
    uint32 next = r_u32(current + 12);
    if (previous)
        w_u32(previous + 12, next);
    else
        w_u32(0x801168A0, next);
    w_u32(current + 4, 0xCACACACA);
    w_u8(0x801168A4, previous_lock);
    return 0;
}

static sint32 sf_actor_relative_position_values(uint32 position, sint32 actor_address, uint32 output, sint32 *native_output, const uint32 *native_position)
{
    uint32 actor = (uint32)actor_address;
    uint32 model, x, y, z, result;
    model = r_u32(r_u32(actor + 8) + 12);
    x = r_u32(model + 20);
    model = r_u32(r_u32(actor + 8) + 12);
    y = r_u32(model + 24);
    model = r_u32(r_u32(actor + 8) + 12);
    z = r_u32(model + 28);
    y = 0 - y;
    result = (native_position ? native_position[0] : r_u32(position)) - x;
    if (native_output)
        native_output[0] = (sint32)result;
    else
        w_u32(output, result);
    result = (native_position ? native_position[1] : r_u32(position + 4)) - y;
    if (native_output)
        native_output[1] = (sint32)result;
    else
        w_u32(output + 4, result);
    result = (native_position ? native_position[2] : r_u32(position + 8)) - z;
    if (native_output)
        native_output[2] = (sint32)result;
    else
        w_u32(output + 8, result);
    return (sint32)result;
}

sint32 sub_80067448(uint32 position, sint32 actor_address, uint32 output)
{
    FUNCTION_MARKER(0x80067448, "SCUS_942.40");
    return sf_actor_relative_position_values(position, actor_address, output, NULL, NULL);
}

sint32 sf_actor_relative_position_native(uint32 position, uint32 actor, sint32 output[3])
{
    return sf_actor_relative_position_values(position, (sint32)actor, 0, output, NULL);
}

sint32 sf_actor_relative_vectors_native(const uint32 position[3], uint32 actor, sint32 output[3])
{
    return sf_actor_relative_position_values(0, (sint32)actor, 0, output, position);
}

uint32 sub_800D3CB4(uint32 packed_color, uint32 increment, uint32 channel_mask)
{
    uint32 color, overflow;
    sint64 sum;
    FUNCTION_MARKER(0x800D3CB4, "SCUS_942.40");
    sf_gte_write_data(25, packed_color & 0xFF000000);
    sum = (sint64)(sint32)(packed_color & channel_mask) + (sint32)(increment & channel_mask);
    if (sum < -2147483648LL || sum > 2147483647LL)
        xport_mips_overflow_exception(0x800D3CD8);
    color = sum;
    overflow = color & 0x01010100;
    if (overflow & 0x100)
        color = (color & ~0x1FF) | 0xFF;
    if (overflow & 0x10000)
        color = (color & ~0x1FF00) | 0xFF00;
    if (overflow & 0x1000000)
        color = (color & ~0x1FF0000) | 0xFF0000;
    return color | sf_gte_read_data(25);
}

sint32 sub_80039920(uint32 owner, uint32 group)
{
    uint32 index, offset, record, node;
    sint32 result;
    FUNCTION_MARKER(0x80039920u, "SCUS_942.40");
    result = r_s32(group + 4u);
    if (result <= 0)
        return result;
    index = 0u;
    offset = 0u;
    do
    {
        ++index;
        record = r_u32(group + 8u) + offset;
        node = (uint32)sub_800DE5E0(owner + 144u, record);
        w_u32(record + 40u, node);
        result = (sint32)index < r_s32(group + 4u);
        offset += 44u;
    } while (result != 0);
    return result;
}

void sub_80018804(uint32 context, sint32 value, uint32 position)
{
    FUNCTION_MARKER(0x80018804, "SCUS_942.40");
    uint32 x, y, z, fourth;
    if (!context)
        return;
    w_u32(context + 152, value);
    if (position)
    {
        x = r_u32(position);
        y = r_u32(position + 4);
        z = r_u32(position + 8);
        fourth = r_u32(position + 12);
        w_u32(context + 268, x);
        w_u32(context + 272, y);
        w_u32(context + 276, z);
        w_u32(context + 280, fourth);
    }
    sub_80019D60(context);
    w_u32(context + 172, 0);
    w_u32(context + 176, 0);
    w_u32(context + 180, 0);
    w_u32(context + 188, 0);
    w_u32(context + 192, 0);
    w_u32(context + 196, 0);
    w_u32(context + 220, 0);
    w_u32(context + 224, 0);
    w_u32(context + 228, 0);
    w_u32(context + 236, 0);
    w_u32(context + 240, 0);
    w_u32(context + 244, 0);
}

sint32 sub_80018C6C(sint32 mode, sint32 owner, sint32 settings)
{
    FUNCTION_MARKER(0x80018C6Cu, "SCUS_942.40");
    switch (mode)
    {
        case 0:
            return (uint8)sub_80018CFC((uint32)owner + 60u, 0, r_u32((uint32)owner + 4u), (uint32)settings);
        case 1:
            return (uint8)sub_80018E78(owner, (uint32)settings);
        case 2:
            return (uint8)sub_80018EF4((uint32)owner, (uint32)settings);
        case 3:
            return (uint8)sub_80018F3C(owner, (uint32)settings);
        default:
            return 0;
    }
}

sint32 sub_800463D0(sint32 index)
{
    uint32 entry, reserve, capacity, current, refreshed;
    sint32 space;
    FUNCTION_MARKER(0x800463D0, "SCUS_942.40");
    entry = 0x8012F0B0 + 4 * (uint32)index;
    reserve = r_u16(entry);
    if (!reserve)
        return 0;
    capacity = r_u8(0x8010C38D + 32 * (uint32)index);
    current = r_u16(entry + 2);
    space = (sint32)capacity - (sint32)current;
    if (space <= 0)
        return 0;
    if ((uint32)space < reserve)
    {
        refreshed = r_u16(entry + 2);
        w_u16(entry, (uint16)(reserve - (uint32)space));
        w_u16(entry + 2, (uint16)(refreshed + (uint32)space));
    }
    else
    {
        w_u16(entry + 2, (uint16)(current + reserve));
        w_u16(entry, 0);
    }
    sub_8003FDD0();
    return 1;
}

sint32 sub_8001704C(sint32 index, uint32 output)
{
    FUNCTION_MARKER(0x8001704C, "SCUS_942.40");
    uint32 source, a, b, c, d;
    if (index >= r_s32(0x80116A5C) || index < 0)
        return 0;
    source = r_u32(0x80115CCC) + 76 * (uint32)index;
    a = r_u32(source + 4);
    b = r_u32(source + 8);
    c = r_u32(source + 12);
    d = r_u32(source + 16);
    w_u32(output, a);
    w_u32(output + 4, b);
    w_u32(output + 8, c);
    w_u32(output + 12, d);
    a = r_u32(source + 20);
    b = r_u32(source + 24);
    c = r_u32(source + 28);
    d = r_u32(source + 32);
    w_u32(output + 16, a);
    w_u32(output + 20, b);
    w_u32(output + 24, c);
    w_u32(output + 28, d);
    return 1;
}

sint32 sf_level_transform_native(sint32 index, uint32 matrix[8])
{
    uint32 row, first, second, third, fourth;
    if (index >= r_s32(0x80116A5Cu) || index < 0)
        return 0;
    row = r_u32(0x80115CCCu) + 76u * (uint32)index;
    first = r_u32(row + 4u);
    second = r_u32(row + 8u);
    third = r_u32(row + 12u);
    fourth = r_u32(row + 16u);
    matrix[0] = first;
    matrix[1] = second;
    matrix[2] = third;
    matrix[3] = fourth;
    first = r_u32(row + 20u);
    second = r_u32(row + 24u);
    third = r_u32(row + 28u);
    fourth = r_u32(row + 32u);
    matrix[4] = first;
    matrix[5] = second;
    matrix[6] = third;
    matrix[7] = fourth;
    return 1;
}

sint32 sub_800DA080(uint32 vector, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800DA080, "SCUS_942.40");
    MATRIX inverse;
    uint8 *padding = (uint8 *)&inverse;
    padding[18] = 0;
    padding[19] = 0;
    sf_inverse_matrix_guest_native(matrix, &inverse);
    VECTOR *input = (VECTOR *)psx_addr(vector, 12);
    VECTOR result;
    if (!input)
        abort();
    ApplyMatrixLV(&inverse, input, &result);
    w_u32(output, result.vx);
    w_u32(output + 4, result.vy);
    w_u32(output + 8, result.vz);
    uint32 x = r_u32(output);
    w_u32(output, x + (uint32)inverse.t[0]);
    uint32 y = r_u32(output + 4);
    uint32 z = r_u32(output + 8);
    w_u32(output + 4, y + (uint32)inverse.t[1]);
    w_u32(output + 8, z + (uint32)inverse.t[2]);
    return 0;
}

uint32 sub_8004BE50(sint32 a1)
{
    FUNCTION_MARKER(0x8004BE50u, "SCUS_942.40");
    uint32 actor = (uint32)a1;
    uint32 count = r_u16(0x801166F0u);
    uint32 index = r_u16(0x801166E8u);
    uint32 table, destination, kind, objects, result;
    count -= 1u;
    index -= 1u;
    w_u16(0x801166E8u, (uint16)index);
    index = (uint32)(sint32)(sint16)(uint16)index;
    w_u16(0x801166F0u, (uint16)count);
    table = r_u32(0x80116930u);
    destination = r_u8(actor + 41u);
    kind = r_u8(table + index);
    w_u8(table + destination, (uint8)kind);
    index = (uint32)(sint32)r_s16(0x801166E8u);
    table = r_u32(0x80116930u);
    kind = r_u8(table + index);
    destination = r_u8(actor + 41u);
    objects = r_u32(0x80116920u);
    w_u8(objects + kind * 52u + 41u, (uint8)destination);
    index = (uint32)(sint32)r_s16(0x801166E8u);
    table = r_u32(0x80116930u);
    result = table + index;
    w_u8(result, 255u);
    return result;
}

sint32 sub_800C818C(uint32 owner, uint32 object)
{
    FUNCTION_MARKER(0x800C818C, "SCUS_942.40");
    if (r_u32(owner + 20))
        return 0;
    if (!object)
        return 1;
    if (r_u32(object))
        return 0;
    uint32 model = r_u32(object + 16);
    if ((r_u32(model + 40) & 0x02400000) == 0x00400000)
    {
        uint8 flags = r_u8(object + 8);
        w_u8(object + 8, flags | 0x10);
    }
    uint32 node = sub_800DE5E0(owner + 140, object);
    w_u32(object, node);
    return 0;
}

uint32 sub_80034964(void)
{
    uint32 index, source, destination, first, second, third, fourth;
    FUNCTION_MARKER(0x80034964u, "SCUS_942.40");
    for (index = 0u; index < 9u; ++index)
    {
        source = 0x8010BE70u + 24u * r_u32(0x8010BAF4u + 4u * index);
        destination = 0x80129790u + 24u * index;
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
    return sub_80034734(6);
}

sint32 sub_800C6D90(sint32 numerator, sint32 denominator)
{
    FUNCTION_MARKER(0x800C6D90, "SCUS_942.40");
    uint32 result;
    sint32 negative = (numerator < 0) != (denominator < 0);
    if (!denominator)
        result = 0x7FFFFFFF;
    else
    {
        if (numerator == (-2147483647 - 1))
            sf_native_arithmetic_exception(0x800C6D90, 0x800C6DB0);
        uint32 magnitude = numerator < 0 ? -numerator : numerator;
        if (denominator == (-2147483647 - 1))
            sf_native_arithmetic_exception(0x800C6D90, 0x800C6DBC);
        uint32 divisor = denominator < 0 ? -denominator : denominator;
        result = (magnitude << 12) / divisor;
        uint32 high = magnitude >> 20;
        if (high)
            result += (high << 1) * (0x80000000 / divisor);
    }
    if (negative)
    {
        if (result == 0x80000000)
            sf_native_arithmetic_exception(0x800C6D90, 0x800C6E18);
        result = 0 - result;
    }
    return result;
}

uint32 sub_80086254(uint16 a1, sint32 a2)
{
    FUNCTION_MARKER(0x80086254u, "SCUS_942.40");
    uint32 object = sub_80083584(a1);
    if (object == 0u)
        return 0u;
    uint32 flags = r_u8(object + 20u);
    if (a2 == 0)
        flags = (flags | 8u) & 0xBFu;
    else if (a2 == 1)
        flags = (flags | 0x40u) & 0xF7u;
    else
        flags &= 0xB7u;
    w_u8(object + 20u, flags);
    return (uint32)sub_800835C8((sint32)object);
}

void sub_8008040C(uint32 column, uint32 bank)
{
    uint32 row_offset, descriptor;
    sint32 resource;
    FUNCTION_MARKER(0x8008040Cu, "SCUS_942.40");
    row_offset = bank << 5;
    descriptor = 0x8012DBB8u + ((row_offset + bank) << 4) + (column << 4);
    resource = sub_800EDB24(descriptor + 4u);
    sub_800823B0(r_u32(0x80116AA4u), resource, 16, 0u, 0x8007FEC8u, column + row_offset);
    sub_80015B68(0, 0);
}

sint32 sub_800399AC(uint32 owner, uint32 group)
{
    uint32 index, offset, record;
    sint32 result;
    FUNCTION_MARKER(0x800399ACu, "SCUS_942.40");
    result = r_s32(group + 4u);
    if (result <= 0)
        return result;
    index = 0u;
    offset = 0u;
    do
    {
        ++index;
        record = r_u32(group + 8u) + offset;
        sub_800C7B68(owner, record);
        result = (sint32)index < r_s32(group + 4u);
        offset += 44u;
    } while (result != 0);
    return result;
}

sint32 sub_80040294(void)
{
    uint32 mode, group, owner;
    FUNCTION_MARKER(0x80040294, "SCUS_942.40");
    mode = r_u32(0x80116688);
    group = r_u8(0x8010C38C + (mode << 5));
    owner = r_u32(0x80116998);
    sub_800399AC(owner, 0x8011B38C + 12 * group);
    mode = r_u32(0x80115FB8);
    w_u32(0x80116688, mode);
    group = r_u8(0x8010C38C + (mode << 5));
    owner = r_u32(0x80116998);
    sub_80039920(owner, 0x8011B38C + 12 * group);
    return sub_8003FDD0();
}

sint32 sub_80059F4C(uint32 a1)
{
    uint32 state;
    uint32 x, y, z;
    sint32 health, result = 1;
    FUNCTION_MARKER(0x80059F4Cu, "SCUS_942.40");
    health = r_s16(r_u32(a1 + 24u) + 8u);
    state = r_u32(a1 + 28u);
    if (health > 0 && (r_u8(state + 72u) != 1u || (result = r_u32(r_u32(a1 + 20u) + 4u) & 2u) != 0))
    {
        x = r_u32(0x8011E650u);
        y = r_u32(0x8011E654u);
        z = r_u32(0x8011E658u);
        w_u32(state + 16u, x);
        w_u32(state + 20u, y);
        w_u32(state + 24u, z);
        w_u32(state + 28u, r_u32(0x8011E65Cu));
        result = 100;
        w_u16(state + 52u, 100u);
    }
    return result;
}

sint32 sub_800CA780(uint32 direction, uint32 rate, uint32 callback)
{
    FUNCTION_MARKER(0x800CA780, "SCUS_942.40");
    if (!rate || rate >= 256)
        rate = 0;
    uint32 previous = r_u32(0x801164E0);
    if (previous)
        sf_draft_call(previous, 0, NULL);
    w_u32(0x801164E0, callback);
    w_u16(0x801164D8, direction * rate);
    return 1;
}

sint32 sub_8007EAA8(uint32 actor, uint8 mode)
{
    FUNCTION_MARKER(0x8007EAA8u, "SCUS_942.40");
    sint32 index = sf_aim_record_admit_native(actor, &mode);
    uint32 offset;
    if (index < 0)
        return index;
    offset = 96u * (uint32)index;
    w_u32(0x8011F39Cu + offset, mode ? 10u : 0u);
    w_u8(0x8011F398u + offset, 1u);
    return (sint32)offset;
}

sint32 sub_800EDB24(uint32 a1)
{
    FUNCTION_MARKER(0x800EDB24u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    uint8 *a1_view = SF_DRAFT_PTR(uint8, a1);
    return 75 * (60 * (10 * (*a1_view >> 4) + (*a1_view & 0xF)) + 10 * (a1_view[1] >> 4) + (a1_view[1] & 0xF)) + 10 * (a1_view[2] >> 4) + (a1_view[2] & 0xF) - 150;
}

static sint32 sf_effect_bounds_values(uint32 a1, uint32 a2, const uint32 *position, const uint32 *bounds)
{
    uint32 first, second, third, fourth, coordinate, difference;
    sint32 half, next_bound;
    w_u32(0x80116714, 1);
    first = (bounds ? bounds[0] : r_u32(a2));
    second = (bounds ? bounds[1] : r_u32(a2 + 4));
    third = (bounds ? bounds[2] : r_u32(a2 + 8));
    fourth = (bounds ? bounds[3] : r_u32(a2 + 12));
    w_u32(0x8011CE68, first);
    w_u32(0x8011CE6C, second);
    w_u32(0x8011CE70, third);
    w_u32(0x8011CE74, fourth);
    half = r_s32(0x8011CE68);
    coordinate = (position ? position[0] : r_u32(a1));
    difference = coordinate - (uint32)(half >> 1);
    next_bound = r_s32(0x8011CE6C);
    w_u32(0x8011CE48, difference);
    coordinate = (position ? position[1] : r_u32(a1 + 4));
    difference = coordinate - (uint32)(next_bound >> 1);
    next_bound = r_s32(0x8011CE70);
    w_u32(0x8011CE4C, difference);
    coordinate = (position ? position[2] : r_u32(a1 + 8));
    half = next_bound >> 1;
    w_u32(0x8011CE50, coordinate - (uint32)half);
    return half;
}

sint32 sub_8004C38C(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8004C38Cu, "SCUS_942.40");
    return sf_effect_bounds_values(a1, a2, NULL, NULL);
}

void sf_effect_bounds_native(const uint32 position[3], const uint32 bounds[4])
{
    sf_effect_bounds_values(0, 0, position, bounds);
}

sint32 sf_segment_bounds_native(const uint32 midpoint[3], const uint32 extent[4])
{
    return sf_effect_bounds_values(0, 0, midpoint, extent);
}

void sf_effect_bounds_guest_native(uint32 position, const uint32 bounds[4])
{
    sf_effect_bounds_values(position, 0, NULL, bounds);
}

sint32 sub_800D9054(void)
{
    FUNCTION_MARKER(0x800D9054, "SCUS_942.40");
    sint32 count = r_s16(0x801165C8);
    uint32 identities = sub_800DE414(count * 4);
    count = r_s16(0x801165C8);
    w_u32(0x801168A8, identities);
    uint32 objects = sub_800DE414(count * 4);
    count = r_s16(0x801165C8);
    w_u32(0x801168AC, objects);
    w_u16(0x801165CA, 0);
    if (count <= 0)
        return objects;
    uint32 table = r_u32(0x801168A8);
    for (sint32 index = 0; index < count; ++index)
        w_u32(table + index * 4, 0);
    return (uint32)count << 16;
}

sint32 sub_80045A84(sint32 a1)
{
    uint32 candidate, current;
    FUNCTION_MARKER(0x80045A84, "SCUS_942.40");
    candidate = r_u8(0x8010C6C4 + (uint32)a1);
    current = r_u32(0x80115FB8);
    while (candidate != current)
    {
        if (r_u32(0x80115FBC + 4 * (candidate >> 5)) & (1u << (candidate & 31)))
            break;
        candidate = r_u8(0x8010C6C4 + candidate);
    }
    return (sint32)candidate;
}

uint32 sub_800D7614(void)
{
    sint32 offset;
    uint32 index, node;
    FUNCTION_MARKER(0x800D7614, "SCUS_942.40");
    if (!r_u8(0x80116590))
    {
        w_u8(0x80116590, 1);
        for (offset = 64; offset >= 0; offset -= 16)
            w_u32(0x801341E4 + offset, 0xCACACACA);
    }
    node = 0x801341E0;
    for (index = 0; index < 5; ++index, node += 16)
    {
        if (r_u32(node + 4) == 0xCACACACA)
        {
            w_u32(node + 4, 0);
            return node;
        }
    }
    return 0;
}

sint32 sub_800189FC(sint32 context, sint32 mode, sint32 channel, sint32 property)
{
    FUNCTION_MARKER(0x800189FC, "SCUS_942.40");
    uint32 owner = context;
    uint32 source;
    uint32 model = r_u32(owner + 12);
    w_u32(owner + 3348, model);
    switch (channel)
    {
        case 0:
            source = owner + 12;
            break;
        case 1:
            source = owner + 152;
            break;
        case 2:
            source = owner + 292;
            break;
        default:
            return 0;
    }
    return (uint8)sub_80019768(mode, source, property, owner + 3348);
}

sint32 sub_8008B4E0(uint8 update)
{
    FUNCTION_MARKER(0x8008B4E0, "SCUS_942.40");
    uint32 actor = r_u32(0x80116B9C);
    uint32 enabled;
    if (actor)
    {
        sub_8008B378(actor);
        if (update)
            sub_8008B3F0(r_u32(0x80116B9C));
    }
    enabled = r_u32(0x80128DE8) > 0x80000000;
    if (enabled)
        return sf_geometry_flip_model(0x80128DC0, 0);
    return enabled;
}

static uint32 sf_vector_integer_pitch_value(uint32 vector, const uint32 *native_vector)
{
    uint32 x = native_vector ? native_vector[0] : r_u32(vector);
    uint32 z = native_vector ? native_vector[2] : r_u32(vector + 8u);
    uint32 horizontal = SquareRoot0((sint32)(x * x + z * z));
    sint32 y = native_vector ? (sint32)native_vector[1] : r_s32(vector + 4u);
    uint32 pitch = ratan2(y, (sint32)horizontal);
    return 0u - pitch;
}

sint32 sub_800E0B8C(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800E0B8Cu, "SCUS_942.40");
    w_u32(output, sf_vector_integer_pitch_value(vector, NULL));
    return 0;
}

void sf_vector_integer_pitch_native(const uint32 vector[3], sint32 *pitch)
{
    *pitch = (sint32)sf_vector_integer_pitch_value(0, vector);
}

void sf_vector_integer_pitch_guest_native(uint32 vector, sint32 *pitch)
{
    *pitch = (sint32)sf_vector_integer_pitch_value(vector, NULL);
}

sint32 sub_80016E68(void)
{
    FUNCTION_MARKER(0x80016E68, "SCUS_942.40");
    sint32 count = r_s16(0x80115CB2);
    uint32 index = 0;
    if (count <= 0)
        return count;
    do
    {
        sint32 offset = 4 * (sint16)index;
        sub_80016DA0(r_u32(0x80118330 + (uint32)offset));
        ++index;
    } while ((sint16)index < r_s16(0x80115CB2));
    return (sint32)(index << 16);
}

sint32 sub_8008CC68(uint32 identity, uint32 variant, uint32 kind, uint32 delay, uint8 option)
{
    uint32 player, health, count, next_count, offset, result;
    sint32 alive;
    FUNCTION_MARKER(0x8008CC68, "SCUS_942.40");
    player = r_u32(0x80116B9C);
    health = r_u32(player + 24);
    alive = r_s16(health + 8);
    if (alive <= 0)
        return alive;
    count = r_u32(0x80116840);
    if ((sint32)count >= 4)
        return 0;
    offset = count << 3;
    w_u8(0x8012173A + offset, variant);
    next_count = r_u32(0x80116840);
    w_u16(0x80121738 + offset, identity);
    w_u8(0x8012173B + (next_count << 3), kind);
    count = r_u32(0x80116840);
    offset = count << 3;
    result = count + 1;
    w_u16(0x8012173C + offset, delay);
    w_u16(0x8012173E + offset, option);
    w_u32(0x80116840, result);
    return result;
}

static sint32 sf_animation_request_values(uint32 a1, uint32 a2, sint32 a3, const uint32 *native_input)
{
    uint32 object;
    if (!a1)
        return 0;
    object = sub_800DE414(376);
    w_u32(a1, object);
    if (!object)
        return 0;
    if (native_input)
        sf_animation_descriptor_native(object, native_input, a3);
    else
        sub_8006E28C(object, a2, a3);
    return 1;
}

sint32 sub_8006E438(uint32 a1, uint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x8006E438u, "SCUS_942.40");
    return sf_animation_request_values(a1, a2, a3, NULL);
}

sint32 sf_animation_request_native(uint32 output, const uint32 request[15], uint32 actor)
{
    return sf_animation_request_values(output, 0, (sint32)actor, request);
}

uint32 sub_800D1898(sint32 maximum_depth, sint32 horizontal_limit)
{
    FUNCTION_MARKER(0x800D1898, "SCUS_942.40");
    // original sha256: 12ba1bd3a06a37d0025dd7fe30e6df3c1ee39846903c5f0ee23699058482c5aa
    sf_gte_write_data(0, 0);
    sf_gte_write_data(1, 0);
    sf_gte_execute(0x180001);
    sint32 depth = (sint32)sf_gte_read_data(19);
    if (depth <= 0)
        return 0;

    sint64 depth_difference = (sint64)depth - maximum_depth;
    if (depth_difference < (-2147483647 - 1) || depth_difference > 2147483647)
        xport_mips_overflow_exception(0x800D18C4);
    if (depth_difference > 0)
        return 0;

    sint32 horizontal = (sint16)sf_gte_read_data(14);
    if (horizontal < 0)
        horizontal = -horizontal;
    sint64 horizontal_difference = (sint64)horizontal - horizontal_limit;
    if (horizontal_difference < (-2147483647 - 1) || horizontal_difference > 2147483647)
        xport_mips_overflow_exception(0x800D18F0);
    if (horizontal_difference >= 0)
        return 0;

    sint64 doubled_depth = (sint64)depth + depth;
    if (doubled_depth > 2147483647)
        xport_mips_overflow_exception(0x800D18FC);
    sint64 tripled_depth = doubled_depth + depth;
    if (tripled_depth > 2147483647)
        xport_mips_overflow_exception(0x800D1900);
    return (uint32)tripled_depth >> 2;
}

static sint32 sf_profile_counts_output(sint32 kind, uint32 magazine, uint32 reserve, uint32 *native_magazine, uint32 *native_reserve)
{
    uint32 result, value;
    if (kind == 14)
    {
        result = 14;
        if (magazine || native_magazine)
        {
            value = r_s16(0x80116AE6) == 0;
            result = 1;
            if (native_magazine)
                *native_magazine = value;
            else
                w_u32(magazine, value);
        }
        if (native_reserve)
            *native_reserve = 0;
        else if (reserve)
            w_u32(reserve, 0);
    }
    else
    {
        if (magazine || native_magazine)
        {
            value = r_u16(0x8012F0B2 + 4 * (uint32)kind);
            if (native_magazine)
                *native_magazine = value;
            else
                w_u32(magazine, value);
        }
        result = 4 * (uint32)kind;
        if (reserve || native_reserve)
        {
            result = r_u16(0x8012F0B0 + result);
            if (native_reserve)
                *native_reserve = result;
            else
                w_u32(reserve, result);
        }
    }
    return (sint32)result;
}

sint32 sub_800469B8(sint32 kind, uint32 magazine, uint32 reserve)
{
    FUNCTION_MARKER(0x800469B8, "SCUS_942.40");
    return sf_profile_counts_output(kind, magazine, reserve, NULL, NULL);
}

void sf_profile_counts_native(uint32 profile, uint32 *available, uint32 *reserve)
{
    sf_profile_counts_output((sint32)profile, 0, 0, available, reserve);
}

sint32 sub_8003CD50(void)
{
    sint32 owner;
    FUNCTION_MARKER(0x8003CD50u, "SCUS_942.40");
    sub_800C7CEC(0x80135DF8u, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
    owner = r_s32(0x80116998u);
    w_u32(0x80135DF8u, 0u);
    w_u32(0x80135DFCu, 2u);
    sub_800C7BB0(owner, 0x80135DF8u);
    w_u32(0x80115F1Cu, 1u);
    return 1;
}

static sint32 sf_archive_entry_output(uint32 handle, sint32 index, uint32 output, uint32 *native_output)
{
    if (!handle)
        return 1;
    uint32 archive = r_u32(handle);
    if (!archive || (!output && !native_output))
        return 1;
    if (index < 0)
        return 14;
    sint32 count = r_s32(archive + 4u);
    if (index >= count)
        return 14;
    uint32 table_offset = r_u32(archive + 8u);
    uint32 entry = archive + table_offset + ((uint32)index << 2);
    uint32 data_offset = r_u32(archive + 16u);
    uint32 item_offset = r_u32(entry);
    if (native_output)
        *native_output = archive + data_offset + item_offset;
    else
        w_u32(output, archive + data_offset + item_offset);
    return 0;
}

sint32 sub_800DFCF4(uint32 handle, sint32 index, uint32 output)
{
    FUNCTION_MARKER(0x800DFCF4u, "SCUS_942.40");
    return sf_archive_entry_output(handle, index, output, NULL);
}

sint32 sf_archive_entry_native(uint32 archive, sint32 index, uint32 *output)
{
    return sf_archive_entry_output(archive, index, 0, output);
}

uint32 sub_80055D14(uint32 effect)
{
    uint32 selector, result;
    FUNCTION_MARKER(0x80055D14u, "SCUS_942.40");
    selector = r_u32(effect + 44u);
    if (selector != 9u)
        sf_effect_object_callback_native(r_u32(0x8010C83Cu + 4u * selector), effect);
    selector = r_u32(effect + 48u);
    result = 4u * selector;
    if (selector != 5u)
    {
        result = r_u32(0x8010C860u + result);
        if (result)
            return sf_effect_object_callback_native(result, effect);
    }
    return result;
}

sint32 sub_800DA15C(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800DA15C, "SCUS_942.40");
    sint32 x = r_s32(vector);
    uint32 square_x = sub_800C6D4C(x, x);
    sint32 z = r_s32(vector + 8);
    uint32 square_z = sub_800C6D4C(z, z);
    uint32 result = SquareRoot12(square_x + square_z);
    w_u32(output, result);
    return 0;
}

sint32 sub_80018994(sint32 context, sint32 mode, sint32 index, sint32 property)
{
    FUNCTION_MARKER(0x80018994, "SCUS_942.40");
    uint32 owner = (uint32)context + 324 * (uint32)index + 432;
    if (!owner || r_u8(owner) != 1)
        return 0;
    return (uint8)sub_80018A70(mode, owner, property, (sint32)((uint32)context + 3348));
}

uint32 sub_80094820(uint32 primitives)
{
    uint32 index, model;
    FUNCTION_MARKER(0x80094820, "SCUS_942.40");
    for (index = 0; index < 4; ++index)
    {
        if (r_u32(primitives))
        {
            model = r_u32(0x80115D84);
            sub_800C7BF8(r_u32(model), primitives);
        }
        primitives += 48;
    }
    return 0;
}

sint32 sub_800D9464(sint32 angle, uint32 output)
{
    FUNCTION_MARKER(0x800D9464, "SCUS_942.40");
    sint32 sine = rsin(angle);
    sint32 cosine = rcos(angle);
    if (!cosine)
    {
        w_u32(output, 0);
        return 7;
    }
    sint32 result = sub_800C6D90(sine, cosine);
    w_u32(output, result);
    return 0;
}

sint32 sf_tangent_native(sint32 angle, sint32 *tangent)
{
    sint32 sine = rsin(angle);
    sint32 cosine = rcos(angle);
    if (!cosine)
    {
        *tangent = 0;
        return 7;
    }
    *tangent = sub_800C6D90(sine, cosine);
    return 0;
}

sint32 sub_80017140(sint32 index, uint32 auxiliary, uint32 vertices)
{
    FUNCTION_MARKER(0x80017140u, "SCUS_942.40");
    uint32 offset, base, value;
    if (index >= r_s32(0x80116A5Cu) || index < 0)
        return 0;
    offset = 76u * (uint32)index;
    base = r_u32(0x80115CCCu);
    value = r_u32(base + offset + 44u);
    w_u32(vertices, value);
    base = r_u32(0x80115CCCu);
    value = r_u32(base + offset + 40u);
    w_u32(auxiliary, value);
    return 1;
}

uint32 sf_path_record_native(sint32 index, uint32 *auxiliary, uint32 *vertices)
{
    uint32 offset, base;
    if (index >= r_s32(0x80116A5Cu) || index < 0)
        return 0u;
    offset = 76u * (uint32)index;
    base = r_u32(0x80115CCCu);
    *vertices = r_u32(base + offset + 44u);
    base = r_u32(0x80115CCCu);
    *auxiliary = r_u32(base + offset + 40u);
    return 1u;
}

uint32 sf_path_record_native_guest(sint32 index, uint32 *auxiliary, uint32 vertices)
{
    uint32 offset, base;
    if (index >= r_s32(0x80116A5Cu) || index < 0)
        return 0u;
    offset = 76u * (uint32)index;
    base = r_u32(0x80115CCCu);
    w_u32(vertices, r_u32(base + offset + 44u));
    base = r_u32(0x80115CCCu);
    *auxiliary = r_u32(base + offset + 40u);
    return 1u;
}

sint32 sub_80057FEC(uint32 a1)
{
    sint32 identity = (sint16)a1, result;
    uint32 control;
    FUNCTION_MARKER(0x80057FECu, "SCUS_942.40");
    result = r_s32(0x80116AB0u);
    if (identity != result)
        return result;
    result = (sint32)(r_u32(0x80116A88u) & 7u);
    if (result)
        return result;
    control = r_u32(r_u32(0x80116B9Cu) + 16u);
    if (r_u8(control + 8u) == 2u)
        return 2;
    return sub_80057DD4(2, 480);
}

sint32 sub_80086104(uint16 item)
{
    FUNCTION_MARKER(0x80086104, "SCUS_942.40");
    uint32 object;
    uint32 generation;
    uint32 expiry;
    if (item == 0xFFFF)
        return 0;
    object = 0x80120A98 + 28 * (uint8)item;
    generation = r_u8(object + 21);
    expiry = r_u32(object + 8);
    if (expiry != 0xFFFFFFFF)
    {
        uint32 frame = r_u32(0x801169A4);
        if (frame >= expiry)
            return 0;
    }
    return generation == (item >> 8);
}

void sub_80019DBC(sint32 object)
{
    uint32 context = object;
    uint32 transform, position[4];
    FUNCTION_MARKER(0x80019DBC, "SCUS_942.40");
    transform = r_u32(context + 292);
    if (!transform)
        return;
    sf_motion_position_guest_native(context + 408, transform, position);
    /* authorized initialization of the unproduced fourth word */
    position[3] = 0;
    sf_motion_component_update_native(context + 296, position);
    sub_800DC730(r_u32(context + 292), 0, context + 392);
}

uint32 sub_800DE5E0(uint32 head, uint32 payload)
{
    FUNCTION_MARKER(0x800DE5E0, "SCUS_942.40");
    uint32 node = r_u32(0x801165F8);
    if (!node)
        return 0;
    uint32 next = r_u32(node + 8);
    w_u32(0x801165F8, next);
    w_u32(next + 4, 0);
    w_u32(node, payload);
    uint32 previous_head = r_u32(head);
    w_u32(node + 4, 0);
    w_u32(node + 8, previous_head);
    previous_head = r_u32(head);
    if (previous_head)
        w_u32(previous_head + 4, node);
    w_u32(head, node);
    uint32 count = r_u16(0x801165FC);
    w_u16(0x801165FC, (uint16)(count + 1));
    return r_u32(head);
}
