#include "game_draft.h"
__declspec(noreturn) void sf_draft_unbound_stack_field(uint32 function, uint32 offset);
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */
extern sint32 sub_800EA3A4(sint32 angle);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8004EC5Cu 0x8004ec5c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8004EC5C(sint32 a1, sint32 a2, uint32 a3, sint32 a4)
{
    _DWORD *native_a3 = SF_DRAFT_PTR(_DWORD, a3);
    FUNCTION_MARKER(0x8004EC5Cu, "SCUS_942.40");
    char v8;
    int v9;
    int v10;
    int result;
    int v12;
    int v13;
    int v14;
    int v15 = SF_DRAFT_GP;
    int v16;
    int v17;
    int v18 = SF_DRAFT_GP;
    int v19;
    int v20;
    __int16 v21;
    int v22 = SF_DRAFT_GP;
    bool v23;
    int v24;
    int v25 = SF_DRAFT_GP;
    int v26;
    int v27 = SF_DRAFT_GP;
    int v28;
    int v29;
    int v30;
    __int16 v31;
    int v32 = SF_DRAFT_GP;
    int v33;
    sint32 direction[3];
    sint32 position[3];
    int v39;
    int v40;
    int v41;

    v8 = -16;
    v9 = 0;
    v10 = 0;
    if (a2 >= 0)
        v10 = *SF_DRAFT_PTR(_DWORD, (76 * a2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52));
    if (!(*SF_DRAFT_PTR(uint32, 0x80115E80u)) || (result = 0, a2 != (*SF_DRAFT_PTR(uint32, 0x80116AB0u))))
    {
        v12 = a4;
        if (v10)
        {
            v8 = sub_800D0028(*SF_DRAFT_PTR(_DWORD, (v10 + 8)));
            v12 = a4;
        }
        sub_800C720C(v12, sf_draft_guest_address(direction));
        position[0] = *native_a3 + (direction[0] >> 10);
        position[1] = native_a3[1] + (direction[1] >> 10);
        position[2] = native_a3[2] + (direction[2] >> 10);
        sub_8004C354(sf_draft_guest_address(&position[0]));
        sub_8004C5C8(1365, 0, 255);
        sub_8004C654(15, 200);
        if (a2 == (*SF_DRAFT_PTR(uint32, 0x80116AB0u)))
        {
            v13 = direction[0] * *SF_DRAFT_PTR(__int16, (*(_DWORD *)(*SF_DRAFT_PTR(uint32, r_u32(0x80115D84u))) + 4));
            v39 = *SF_DRAFT_PTR(__int16, (*(_DWORD *)(*SF_DRAFT_PTR(uint32, r_u32(0x80115D84u))) + 4));
            v40 = *SF_DRAFT_PTR(__int16, (*(_DWORD *)(*SF_DRAFT_PTR(uint32, r_u32(0x80115D84u))) + 10));
            v14 = *SF_DRAFT_PTR(__int16, (*(_DWORD *)(*SF_DRAFT_PTR(uint32, r_u32(0x80115D84u))) + 16));
            v9 = 8;
            v40 = -v40;
            v41 = v14;
            if (v13 + direction[2] * v14 <= 0)
                v8 -= 20;
            else
                v8 += 50;
        }
        sub_8004C70C(sf_draft_guest_address(direction), 0x1FFF, 1);
        if (v10)
            v16 = v9 | 0x10430;
        else
            v16 = v9 | 0x430;
        *SF_DRAFT_PTR(_DWORD, (v15 + 3348)) = v16;
        v17 = sub_8004C0E8(20, 0);
        v19 = v17;
        v20 = v17;
        if (!v17)
            return v19;
        *SF_DRAFT_PTR(_BYTE, (v17 + 35)) = 8;
        *SF_DRAFT_PTR(_WORD, (v17 + 26)) = -1024;
        v21 = *SF_DRAFT_PTR(_WORD, (v18 + 3824));
        *SF_DRAFT_PTR(_DWORD, (v19 + 44)) = 7;
        *SF_DRAFT_PTR(_DWORD, (v19 + 48)) = 3;
        *SF_DRAFT_PTR(_WORD, (v19 + 28)) = v21;
        sub_8004C7B0(v20, 20);
        result = v19;
        if (a1 >= 0)
        {
            if (v10)
            {
                v23 = a2 == (*SF_DRAFT_PTR(uint32, 0x80116AB0u));
                *SF_DRAFT_PTR(_WORD, (v19 + 20)) = a2;
                if (v23)
                {
                    *SF_DRAFT_PTR(_BYTE, (v19 + 38)) = v8;
                    result = v19;
                    if ((*SF_DRAFT_PTR(_DWORD, r_u32((v10 + 16))) & 2) == 0)
                        return result;
                    sub_8004C354(sf_draft_guest_address(&position[0]));
                    sub_8004C5C8(1365, 0, 255);
                    sub_8004C654(8, 128);
                    *SF_DRAFT_PTR(_DWORD, (v32 + 3348)) = 131624;
                    sub_8004C70C(sf_draft_guest_address(direction), 511, 0);
                    v33 = sub_8004C0E8(6, 0);
                    v28 = v33;
                    v29 = v33;
                    if (!v33)
                        return v19;
                    v30 = 6;
                    *SF_DRAFT_PTR(_BYTE, (v33 + 35)) = 6;
                    *SF_DRAFT_PTR(_WORD, (v33 + 26)) = -16;
                    *SF_DRAFT_PTR(_WORD, (v33 + 28)) = 0;
                    *SF_DRAFT_PTR(_DWORD, (v33 + 44)) = 9;
                    *SF_DRAFT_PTR(_DWORD, (v33 + 48)) = 0;
                    goto LABEL_26;
                }
                v24 = *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (v10 + 24)) + 12));
                *SF_DRAFT_PTR(_BYTE, (v19 + 38)) = v8;
                if (v24 >= 51 || (result = v19, v24 >= *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (v10 + 24)) + 8))))
                {
                    if (*SF_DRAFT_PTR(__int16, (v22 + 3824)) >= position[1])
                        return v19;
                    sub_8004C5F0(12, 0xC8u);
                    *SF_DRAFT_PTR(_DWORD, (v25 + 3348)) = 66704;
                    sub_8004C70C(sf_draft_guest_address(direction), 0x7FFF, 0);
                    v26 = sub_8004C0E8(8, 0);
                    v28 = v26;
                    v29 = v26;
                    if (!v26)
                        return v19;
                    v30 = 8;
                    *SF_DRAFT_PTR(_BYTE, (v26 + 35)) = 3;
                    v31 = *SF_DRAFT_PTR(_WORD, (v27 + 3824));
                    *SF_DRAFT_PTR(_WORD, (v26 + 26)) = -5259;
                    *SF_DRAFT_PTR(_DWORD, (v26 + 44)) = 7;
                    *SF_DRAFT_PTR(_DWORD, (v26 + 48)) = 3;
                    *SF_DRAFT_PTR(_WORD, (v26 + 28)) = v31;
                LABEL_26:
                    sub_8004C7B0(v29, v30);
                    *SF_DRAFT_PTR(_BYTE, (v28 + 38)) = v8;
                    *SF_DRAFT_PTR(_WORD, (v28 + 20)) = a2;
                    return v19;
                }
            }
        }
    }
    return result;
}

// FUNCTION_MARKER 0x80031488u 0x80031488
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_control_angle_80031488(sint32 difference)
{
    if (difference < 0)
        difference = (sint32)((uint32)difference + 4096u);
    if (difference >= 2049)
        difference = (sint32)(4096u - (uint32)difference);
    return difference;
}

static uint32 sf_control_offset_80031488(sint32 identity, sint32 player)
{
    uint32 row, offset, kind;
    if (identity == player)
        return r_u32(0x80115FB8u) << 5;
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    offset = (uint32)r_u8(row + 36u) << 5;
    if (offset)
        return offset;
    kind = r_u32(row + 36u) & 0x3000u;
    return kind == 0x1000u ? 608u : (kind == 0x2000u ? 640u : 0u);
}

sint32 sub_80031488(sint32 a1)
{
    uint32 actor = (uint32)a1;
    uint32 control, target, body, position_address, player, offset, result;
    uint32 position[4], target_position[3], heading[3];
    sint32 angle, target_angle, difference, score = 0;
    FUNCTION_MARKER(0x80031488u, "SCUS_942.40");
    control = r_u32(actor + 20u);
    target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)r_s16(control) + 52u);
    body = r_u32(r_u32(actor + 8u) + 12u);
    position_address = r_u32(actor + 12u);
    position[0] = r_u32(position_address);
    position[1] = r_u32(position_address + 4u);
    position[2] = r_u32(position_address + 8u);
    position[3] = r_u32(position_address + 12u);
    target_position[0] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 20u);
    target_position[1] = 0u - r_u32(r_u32(r_u32(target + 8u) + 12u) + 24u);
    target_position[2] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 28u);
    heading[0] = (uint32)r_s16(body + 4u);
    heading[1] = 0u - (uint32)r_s16(body + 10u);
    heading[2] = (uint32)r_s16(body + 16u);
    angle = sub_800EC124((sint32)heading[2], (sint32)heading[0]);
    target_angle = sub_800EC124((sint32)(target_position[2] - position[2]), (sint32)(target_position[0] - position[0]));
    difference = sf_control_angle_80031488((sint32)((uint32)angle - (uint32)target_angle));
    if (r_u8(actor + 34u) == 2)
        sub_80061F78(r_s16(actor + 2u), difference);
    player = r_u32(0x80116AB0u);
    if ((uint32)r_s16(actor + 2u) == player)
    {
        if (difference < 113)
            score = (sint32)(113u - (uint32)difference) >> 1;
        else if (difference >= 1025)
            score = (sint32)(1024u - (uint32)difference) >> 5;
        offset = sf_control_offset_80031488(r_s16(actor + 2u), (sint32)r_u32(0x80116AB0u));
        result = difference < 1201;
        if (((r_u32(0x8010C390u + offset) >> 3) & 7u) == 2 && !result)
            score = -3000;
        w_u16(control + 56u, (uint16)score);
        return (sint32)result;
    }
    if (r_u8(0x80116944u) && (uint32)r_s16(target + 2u) == player)
    {
        w_u16(control + 54u, (uint16)-5000);
        return -5000;
    }
    result = r_u32(target + 16u);
    if (result)
        result = r_u32(result) & 8u;
    if (!result)
    {
        w_u16(control + 54u, 0);
        return (sint32)result;
    }
    {
        uint32 target_motion[4], actor_motion[4], i;
        position_address = r_u32(target + 12u);
        for (i = 0; i < 4u; ++i)
            target_motion[i] = r_u32(position_address + 32u + 4u * i);
        position_address = r_u32(actor + 12u);
        for (i = 0; i < 4u; ++i)
            actor_motion[i] = r_u32(position_address + 32u + 4u * i);
        angle = sub_800EC124((sint32)(target_motion[2] - actor_motion[2]), (sint32)(target_motion[0] - actor_motion[0]));
        difference = sf_control_angle_80031488((sint32)((uint32)target_angle - (uint32)angle));
    }
    if (difference >= 1025)
        difference = (sint32)(2048u - (uint32)difference);
    result = (uint32)difference << 4;
    result = (uint32)((sint32)((result - (uint32)difference) << 3) >> 11);
    w_u16(control + 54u, (uint16)(0u - result));
    return (sint32)result;
}

sint32 sub_800340AC(sint32 a1, uint32 a2, uint32 a3, uint32 a4)
{
    const volatile uint32 *point = a2 != 0u ? SF_DRAFT_PTR(uint32, a2) : NULL;
    volatile uint32 *position = SF_DRAFT_PTR(uint32, a3);
    volatile uint32 *direction = SF_DRAFT_PTR(uint32, a4);
    uint32 node, selected, count = 0u, index, packet, flag_address;
    uint32 vertex, normal, valid, accepted = 0u, iterator, factor;
    uint32 dx, dy, dz, product_x, product_y, product_z, value;
    sint32 random, remainder, scaled_x, scaled_y, scaled_z;
    FUNCTION_MARKER(0x800340ACu, "SCUS_942.40");
    node = r_u32(r_u32((uint32)a1 + 8u) + 40u);
    while (node != 0u)
    {
        node = r_u32(node + 4u);
        ++count;
    }
    if (count == 0u)
        return 0;
    random = sub_800EC8F4();
    if (count == 0xFFFFFFFFu && (uint32)random == 0x80000000u)
    {
        fprintf(stderr, "Original BREAK6 polygon selection at sub_800340AC\n");
        abort();
    }
    remainder = random % (sint32)count;
    node = r_u32(r_u32((uint32)a1 + 8u) + 40u);
    for (index = 0u; (sint32)index < remainder; ++index)
        node = r_u32(node + 4u);
    selected = node;
    if (point != NULL)
    {
        do
        {
            packet = r_u32(node + 12u);
            valid = 0u;
            if ((packet & 3u) == 0u)
            {
                flag_address = r_u32(node + 8u) == 4u ? packet - 1u : packet - 12u;
                if ((r_u8(flag_address) & 64u) == 0u)
                    valid = r_u32(packet - 4u) & 0x7FFFFFFFu;
            }
            if (valid != 0u)
            {
                vertex = r_u32(node + 28u);
                value = point[0];
                dx = (uint32)(sint32)r_s16(vertex);
                normal = r_u32(node + 16u);
                dx -= value;
                dy = (uint32)(sint32)r_s16(vertex + 2u);
                value = point[1];
                dy = 0u - dy - value;
                dz = (uint32)(sint32)r_s16(vertex + 4u);
                value = point[2];
                dz -= value;
                product_x = (uint32)(sint32)r_s16(normal) * dx;
                product_y = (uint32)(sint32)r_s16(normal + 2u) * dy;
                product_z = (uint32)(sint32)r_s16(normal + 4u) * dz;
                if ((sint32)(product_x - product_y + product_z) <= 0)
                {
                    accepted = 1u;
                    selected = node;
                }
            }
            node = r_u32(node + 4u);
            if (node == 0u)
                node = r_u32(r_u32((uint32)a1 + 8u) + 40u);
        } while (accepted == 0u && node != 0u && node != selected);
    }
    else
        accepted = 1u;
    if (accepted != 1u)
        return (sint32)accepted;
    position[0] = (uint32)(sint32)r_s16(r_u32(selected + 28u));
    position[1] = (uint32)(sint32)r_s16(r_u32(selected + 28u) + 2u);
    position[2] = (uint32)(sint32)r_s16(r_u32(selected + 28u) + 4u);
    index = 1u;
    if ((sint32)r_u32(selected + 8u) > 1)
    {
        iterator = selected + 12u;
        do
        {
            vertex = r_u32(iterator + 20u);
            value = position[0];
            dx = (uint32)(sint32)r_s16(vertex) - value;
            vertex = r_u32(iterator + 20u);
            value = position[1];
            dy = (uint32)(sint32)r_s16(vertex + 2u) - value;
            vertex = r_u32(iterator + 20u);
            value = position[2];
            dz = (uint32)(sint32)r_s16(vertex + 4u) - value;
            factor = (uint32)sub_800EC8F4() & 4095u;
            scaled_x = sub_800C6D4C((sint32)dx, (sint32)factor);
            scaled_y = sub_800C6D4C((sint32)dy, (sint32)factor);
            scaled_z = sub_800C6D4C((sint32)dz, (sint32)factor);
            position[0] = position[0] + (uint32)scaled_x;
            position[1] = position[1] + (uint32)scaled_y;
            ++index;
            position[2] = position[2] + (uint32)scaled_z;
            count = r_u32(selected + 8u);
            iterator += 4u;
        } while ((sint32)index < (sint32)count);
    }
    position[1] = 0u - position[1];
    direction[0] = (uint32)(sint32)r_s16(r_u32(selected + 16u));
    direction[1] = 0u - (uint32)(sint32)r_s16(r_u32(selected + 16u) + 2u);
    direction[2] = (uint32)(sint32)r_s16(r_u32(selected + 16u) + 4u);
    return (sint32)accepted;
}

// FUNCTION_MARKER 0x8001ABE4u 0x8001abe4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_1abe4_motion_step(sint32 velocity)
{
    sint32 adjusted = (sint32)((uint32)velocity + (velocity < 0 ? 0xfffff001u : 4095u));
    if (adjusted >= 0)
        return adjusted >> 12;
    return (sint32)(0u - (uint32)((sint32)(0u - (uint32)adjusted) >> 12));
}

sint32 sub_8001ABE4(uint32 a1)
{
    uint32 axis, current, target, first, second, third, updated;
    sint32 displacement[3], direction[3], velocity[3], motion[9];
    FUNCTION_MARKER(0x8001ABE4u, "SCUS_942.40");
    for (axis = 0u; axis < 3u; ++axis)
    {
        current = r_u32(a1 + 4u * axis);
        target = r_u32(a1 + 48u + 4u * axis);
        if (current != target)
            break;
        if (r_u32(a1 + 16u + 4u * axis) != 0u)
            break;
        if (r_u32(a1 + 32u + 4u * axis) != 0u)
            break;
    }
    if (axis == 3u)
        return 0;
    for (axis = 0u; axis < 3u; ++axis)
    {
        target = r_u32(a1 + 48u + 4u * axis);
        current = r_u32(a1 + 4u * axis);
        displacement[axis] = (sint32)(target - current);
    }
    if (displacement[0] != 0 || displacement[1] != 0 || displacement[2] != 0)
    {
        sub_800C720C(sf_draft_guest_address(displacement), sf_draft_guest_address(direction));
        motion[0] = 0;
        first = (uint32)sub_800C6D4C(displacement[0], direction[0]);
        second = (uint32)sub_800C6D4C(displacement[1], direction[1]);
        third = (uint32)sub_800C6D4C(displacement[2], direction[2]);
        motion[3] = (sint32)(first + second + third);
        first = (uint32)sub_800C6D4C(r_s32(a1 + 16u), direction[0]);
        second = (uint32)sub_800C6D4C(r_s32(a1 + 20u), direction[1]);
        third = (uint32)sub_800C6D4C(r_s32(a1 + 24u), direction[2]);
        motion[1] = (sint32)(first + second + third);
        first = (uint32)sub_800C6D4C(r_s32(a1 + 32u), direction[0]);
        second = (uint32)sub_800C6D4C(r_s32(a1 + 36u), direction[1]);
        third = (uint32)sub_800C6D4C(r_s32(a1 + 40u), direction[2]);
        motion[2] = (sint32)(first + second + third);
        /* The original helper does not read motion words4/5 */
        motion[6] = r_s32(a1 + 96u);
        motion[7] = r_s32(a1 + 100u);
        motion[8] = r_s32(a1 + 104u);
        sub_8001A7AC(sf_draft_guest_address(motion));
        velocity[0] = sub_800C6D4C(direction[0], motion[1]);
        velocity[1] = sub_800C6D4C(direction[1], motion[1]);
        velocity[2] = sub_800C6D4C(direction[2], motion[1]);
    }
    else
    {
        velocity[0] = 0;
        velocity[1] = 0;
        velocity[2] = 0;
    }
    for (axis = 0u; axis < 3u; ++axis)
    {
        current = r_u32(a1 + 16u + 4u * axis);
        w_u32(a1 + 32u + 4u * axis, (uint32)velocity[axis] - current);
    }
    /* Native padding is outside the reviewed XYZ velocity arithmetic */
    updated = 0u;
    w_u32(a1 + 16u, (uint32)velocity[0]);
    w_u32(a1 + 20u, (uint32)velocity[1]);
    w_u32(a1 + 24u, (uint32)velocity[2]);
    w_u32(a1 + 28u, updated);
    for (axis = 0u; axis < 3u; ++axis)
        velocity[axis] = sf_1abe4_motion_step(velocity[axis]);
    for (axis = 0u; axis < 3u; ++axis)
    {
        current = r_u32(a1 + 4u * axis);
        updated = current + (uint32)velocity[axis];
        w_u32(a1 + 4u * axis, updated);
    }
    return (sint32)updated;
}

// FUNCTION_MARKER 0x8005AE20u 0x8005ae20
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8005AE20(sint32 a1)
{
    uint32 actor = (uint32)a1;
    uint32 state, row, mode, control, target, action, offset, multiplier;
    sint32 identity, target_id, result;
    FUNCTION_MARKER(0x8005AE20u, "SCUS_942.40");
    result = r_s16(r_u32(actor + 20u));
    state = r_u32(actor + 28u);
    action = 0;
    if (result < 0)
        return result;
    result = r_u8(state + 65u);
    if (result)
        return result;
    identity = r_s16(actor + 2u);
    if ((uint32)identity == r_u32(0x80116AB0u))
    {
        result = (sint32)r_u32(0x80115FB8u);
        if (!result)
            return result;
    }
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        if (!r_u8(row + 36u))
        {
            uint32 kind = r_u32(row + 36u) & 0x3000u;
            if (kind != 0x1000u && kind != 0x2000u)
                return 0x2000;
        }
    }
    mode = r_u8(state + 75u);
    if (mode == 1 || r_s16(0x80130C88u) == 4)
        return 4;
    result = r_s16(r_u32(actor + 24u) + 8u);
    if (result <= 0)
        return result;
    if (r_u8(state + 76u))
        return 2;
    if (mode == 2)
        action = 1;
    if ((r_u32(state + 32u) & 0x100u) && r_s16(r_u32(actor + 20u) + 88u) > 0)
    {
        row = r_u32(0x80115CCCu) + 76u * r_u32(0x80116AB0u);
        result = r_s16(r_u32(r_u32(row + 52u) + 24u) + 8u);
        if (result > 0)
            action = 1;
    }
    else
    {
        control = r_u32(actor + 20u);
        result = r_s16(control);
        if (result >= 0)
        {
            target_id = r_s16(control + 92u);
            if (target_id >= 0)
            {
                uint32 target_flags = r_u32(control + 4u);
                result = (sint32)((uint32)target_id << 2);
                if (target_flags & 8u)
                {
                    target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)target_id + 52u);
                    result = r_s16(r_u32(target + 24u) + 8u);
                    if (result > 0)
                    {
                        result = (sint32)r_u32(target + 28u);
                        if (!result)
                        {
                            uint32 position[3];
                            sint32 distance;
                            position[0] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 20u);
                            position[1] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 24u);
                            position[2] = r_u32(r_u32(r_u32(target + 8u) + 12u) + 28u);
                            position[1] = 0u - position[1];
                            sub_800E0364(0x8011E660u, sf_draft_guest_address(position), sf_draft_guest_address(&distance));
                            result = distance < 641;
                            if (distance >= 641)
                                action = 1;
                        }
                    }
                }
            }
        }
    }
    if (!action)
        return result;
    identity = r_s16(actor + 2u);
    if ((uint32)identity == r_u32(0x80116AB0u))
        offset = r_u32(0x80115FB8u) << 5;
    else
    {
        row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
        offset = (uint32)r_u8(row + 36u) << 5;
        if (!offset)
        {
            uint32 kind = r_u32(row + 36u) & 0x3000u;
            offset = kind == 0x1000u ? 608u : (kind == 0x2000u ? 640u : 0u);
        }
    }
    /* C390 is the literal table base, not its first stored word */
    multiplier = ((r_u32(0x8010C390u + offset) >> 8) & 7u) ? 3u : 1u;
    if (!(r_u32(r_u32(actor + 16u)) & 0x20u))
        sub_80059108(a1);
    control = r_u32(actor + 16u);
    if (!(r_u32(control) & 0x100u) && control)
    {
        sub_80028F3C(r_s16(actor + 2u), 43);
        w_u8(state + 76u, 10);
    }
    result = (sub_800EC8F4() & 3) + 1;
    w_u8(state + 65u, (uint8)(multiplier * (uint32)result));
    return result;
}

// FUNCTION_MARKER 0x8005554Cu 0x8005554c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8005554C(sint32 a1)
{
    FUNCTION_MARKER(0x8005554Cu, "SCUS_942.40");
    int v2;
    int v3;
    int *v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int result;
    int v10 = SF_DRAFT_GP;
    int *v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int v17;
    int *v18;
    int v19;
    int v20;
    int v21;
    int v22;
    int v23 = SF_DRAFT_GP;
    int v24;
    int v25;
    int v26 = SF_DRAFT_GP;
    int v27;
    int v28 = SF_DRAFT_GP;
    int v29;
    int v30;
    int v31 = SF_DRAFT_GP;
    int v32;
    int v33 = SF_DRAFT_GP;
    int v34;
    int v35;
    int v36 = SF_DRAFT_GP;
    int v37[4];
    sint32 projected_initial[3];
    sint32 projected_current[3];
    int v43;

    v2 = *SF_DRAFT_PTR(__int16, (a1 + 30));
    v3 = *SF_DRAFT_PTR(uint8, (a1 + 35));
    v4 = SF_DRAFT_PTR(int, 0x80137740u + 104u * (uint32)v2);
    sub_800C6EAC(sf_draft_guest_address(v4), sf_draft_guest_address(projected_initial));
    v37[0] = *v4;
    v5 = 0;
    v6 = v4[1] + v3;
    v7 = projected_initial[1];
    v37[1] = v6;
    v37[2] = v4[2];
    sub_800C6EAC(sf_draft_guest_address(v37), sf_draft_guest_address(projected_initial));
    v8 = projected_initial[1] - v7;
    if (*SF_DRAFT_PTR(uint8, (a1 + 36)) < v8)
        v8 = *SF_DRAFT_PTR(uint8, (a1 + 36));
    result = sub_80055530(v8);
    *SF_DRAFT_PTR(_DWORD, (v10 + 2652)) = result;
    if (v2 >= 0)
    {
        result = 2 * v2;
        while (1)
        {
            v11 = SF_DRAFT_PTR(int, 0x80137740u + 104u * (uint32)v2);
            v12 = *((__int16 *)v11 + 49);
            v13 = *SF_DRAFT_PTR(_DWORD, (a1 + 44));
            v43 = *((__int16 *)v11 + 19);
            if (v13 == 9)
            {
                v14 = sub_80054FBC(a1, sf_draft_guest_address(v11));
                v15 = a1;
                if (!v14)
                    goto LABEL_19;
            }
            v16 = v11[8];
            v17 = (v16 & 0xFF000000) != 0 ? v16 & 0xFFFFFF | 0x20000000 : v16 | 0x20000000;
            v11[13] = v17;
            v18 = v11;
            if ((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) & 2) != 0 && (((_BYTE)(*SF_DRAFT_PTR(uint32, 0x801169A4u)) + (_BYTE)v2) & 0xF) == 0)
                break;
        LABEL_17:
            sub_800C6EAC(sf_draft_guest_address(v18), sf_draft_guest_address(&projected_current[0]));
            if (projected_current[2] > 0)
            {
                if ((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) & 0x100) == 0)
                {
                    v21 = (projected_current[2] >> 2) - (projected_current[2] >> 4) + *SF_DRAFT_PTR(char, (a1 + 38)) - 16;
                    if (v21 < 0)
                        v11[11] = 0;
                    else
                        v11[11] = v21;
                }
                v22 = sub_800EA474(v12);
                v25 = projected_current[0] + (v22 >> (12 - *SF_DRAFT_PTR(_BYTE, (v23 + 2652))));
                v24 = sub_800EA3A4(v12);
                v11[14] = (uint16)v25 - ((projected_current[1] + (v24 >> (12 - *SF_DRAFT_PTR(_DWORD, (v26 + 2652))))) << 16);
                v27 = sub_800EA474(v12 + *((__int16 *)v11 + 43));
                v30 = projected_current[0] + (v27 >> (12 - *SF_DRAFT_PTR(_DWORD, (v28 + 2652))));
                v29 = sub_800EA3A4(v12 + *((__int16 *)v11 + 43));
                v11[15] = (uint16)v30 - ((projected_current[1] + (v29 >> (12 - *SF_DRAFT_PTR(_DWORD, (v31 + 2652))))) << 16);
                v32 = sub_800EA474(v12 + *((__int16 *)v11 + 46));
                v35 = projected_current[0] + (v32 >> (12 - *SF_DRAFT_PTR(_DWORD, (v33 + 2652))));
                v34 = sub_800EA3A4(v12 + *((__int16 *)v11 + 46));
                v11[16] = (uint16)v35 - ((projected_current[1] + (v34 >> (12 - *SF_DRAFT_PTR(_DWORD, (v36 + 2652))))) << 16);
                v5 = v2;
                if ((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) & 0x200) != 0)
                    *((_BYTE *)v11 + 55) |= 2u;
                goto LABEL_26;
            }
            v15 = a1;
        LABEL_19:
            sub_8004BEDC(v15, sf_draft_guest_address(v11), v5, v2);
        LABEL_26:
            v2 = v43;
            result = 2 * v43;
            if (v43 < 0)
                return result;
        }
        v19 = 0xFFFFFF;
        if ((*SF_DRAFT_PTR(uint32, 0x80115E80u)))
        {
            v20 = 553648127;
            if ((*SF_DRAFT_PTR(uint32, 0x80115FB8u)) != 12)
            {
            LABEL_16:
                v11[13] = v20;
                v18 = v11;
                goto LABEL_17;
            }
            v19 = 65280;
        }
        v20 = v19 | 0x20000000;
        goto LABEL_16;
    }
    return result;
}

// FUNCTION_MARKER 0x8003194Cu 0x8003194c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static uint32 sf_control_offset_8003194C(sint32 identity, sint32 player)
{
    uint32 row, offset, kind;
    if (identity == player)
        return r_u32(0x80115FB8u) << 5;
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    offset = (uint32)r_u8(row + 36u) << 5;
    if (offset)
        return offset;
    kind = r_u32(row + 36u) & 0x3000u;
    return kind == 0x1000u ? 608u : (kind == 0x2000u ? 640u : 0u);
}

uint32 sub_8003194C(sint32 a1)
{
    uint32 table, actor, control, target, result, offset, sum, i;
    sint32 target_id, identity, penalty = 0;
    FUNCTION_MARKER(0x8003194Cu, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)a1 + 52u);
    result = (uint32)r_s16(r_u32(actor + 24u) + 8u);
    control = r_u32(actor + 20u);
    if ((sint32)result <= 0 || r_s16(0x801169A0u) == a1)
    {
        sub_80031918((sint32)control);
        w_u16(control, 0xFFFFu);
        return 0xFFFFFFFFu;
    }
    target_id = r_s16(control);
    if (target_id < 0)
        return sub_80031918((sint32)control);
    target = r_u32(table + 76u * (uint32)target_id + 52u);
    for (i = 0; i < 15u; ++i)
        w_u16(control + 52u + 2u * i, 0);
    for (i = 0; i < 10u; ++i)
    {
        uint32 callback = r_u32(control + 8u + 4u * i);
        uint32 args[1];
        if (!callback)
            break;
        args[0] = actor;
        sf_draft_call(callback, 1u, args);
    }
    if ((uint32)r_u8(target + 34u) - 1u < 2u)
    {
        uint32 rotation = r_u32(r_u32(target + 8u) + 28u);
        sint32 rotation_sum = r_s16(rotation + 4u);
        rotation_sum += r_s16(rotation + 6u);
        rotation_sum += r_s16(rotation + 8u);
        if (rotation_sum < 1024)
        {
            identity = r_s16(actor + 2u);
            if ((uint32)identity == r_u32(0x80116AB0u))
            {
                if (!r_u32(0x8012F9B8u))
                    penalty = -20;
                goto score_table;
            }
            penalty = -40;
        }
    }
    identity = r_s16(actor + 2u);
score_table:
    offset = sf_control_offset_8003194C(identity, (sint32)r_u32(0x80116AB0u));
    w_u16(control + 88u, (uint16)((r_u8(0x8010C398u + offset) & 0x3Fu) + (uint32)penalty));
    for (i = 0; i < 15u; ++i)
    {
        sum = r_u16(control + 88u);
        sum += r_u16(control + 52u + 2u * i);
        w_u16(control + 88u, (uint16)sum);
    }
    if ((sint32)(sum << 16) < 0)
        w_u16(control + 88u, 0);
    result = r_u32(0x80116AB0u);
    if ((uint32)a1 != result)
        return result;
    result = r_s16(control + 88u) < 15;
    if (!result)
        return result;
    result = r_u32(control + 4u) & 2u;
    if (!result)
        return result;
    result = r_u8(0x80116B7Cu);
    if (!result)
        return result;
    identity = r_s16(actor + 2u);
    offset = sf_control_offset_8003194C(identity, a1);
    if (((r_u32(0x8010C390u + offset) >> 3) & 7u) == 1u)
        w_u16(control + 88u, 15);
    return 15u;
}

// FUNCTION_MARKER 0x8001D5ACu 0x8001d5ac
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8001D5AC(void)
{
    FUNCTION_MARKER(0x8001D5ACu, "SCUS_942.40");
    int v0 = SF_DRAFT_GP;
    int v1;
    int v2 = SF_DRAFT_GP;
    int v3;
    int v4 = SF_DRAFT_GP;
    int v5;
    int v6;
    int v7;
    int v8 = SF_DRAFT_GP;
    int v9;
    _DWORD *v10;
    int v11;
    int v12;
    int v13;
    int v14;
    BOOL v15;
    _DWORD *v16;
    int v17;
    int v18;
    int v19;
    _DWORD *v20;
    int v21;
    int v22;
    int v23;
    BOOL result;
    int v25;
    sint32 position[4];
    int v30;
    int v31;

    v1 = *SF_DRAFT_PTR(_DWORD, (v0 + 284));
    v30 = 0;
    v31 = 0;
    sub_800189FC(v1, 0, 1, 0);
    v3 = *SF_DRAFT_PTR(_DWORD, (v2 + 284));
    v30 = *SF_DRAFT_PTR(_DWORD, (v3 + 3348));
    sub_800189FC(v3, 0, 2, 0);
    v5 = 0;
    v6 = 0;
    v31 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v4 + 284)) + 3348));
    do
    {
        if (v6)
        {
            if (v6 == 1)
                v5 = (*SF_DRAFT_PTR(uint32, 0x80119198u));
        }
        else
        {
            v5 = (*SF_DRAFT_PTR(uint32, 0x80119194u));
        }
        if (!v5)
            goto LABEL_42;
        v7 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v5 + 8)) + 12));
        if (v7 != v30 && v7 != v31)
            goto LABEL_42;
        if (!*SF_DRAFT_PTR(_DWORD, (v5 + 12)) || (unsigned int)*SF_DRAFT_PTR(uint8, (v5 + 34)) - 1 >= 2)
            goto LABEL_42;
        if (v7 == v30)
            sub_80020514((*SF_DRAFT_PTR(uint32, 0x801191ECu)), sf_draft_guest_address(&position[0]));
        else
            sub_80020578((*SF_DRAFT_PTR(uint32, 0x801191ECu)), sf_draft_guest_address(&position[0]));
        if (sub_8001C960(6) || sub_8001C960(7) || sub_8001C960(8))
            goto LABEL_39;
        v9 = *SF_DRAFT_PTR(_DWORD, (v5 + 12));
        if (v9)
        {
            v10 = SF_DRAFT_PTR(_DWORD, r_u32((v9 + 416)));
            if (v10 && *v10 == 1)
                goto LABEL_39;
            v9 = *SF_DRAFT_PTR(_DWORD, (v5 + 12));
        }
        if (!*SF_DRAFT_PTR(_BYTE, (v9 + 264)))
            goto LABEL_39;
        if (!v9 || !*SF_DRAFT_PTR(_DWORD, (v9 + 416)))
        {
            v11 = (0u - *SF_DRAFT_PTR(_DWORD, (v7 + 24))) - *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v5 + 12)) + 300));
            if (v11 < 234)
                position[1] = position[1] + 105 - v11;
            if ((*SF_DRAFT_PTR(uint32, 0x801191ECu)) != 5)
                goto LABEL_39;
            v12 = *SF_DRAFT_PTR(_DWORD, (v5 + 16));
            if (*SF_DRAFT_PTR(_BYTE, (v12 + 8)) != 2 && (*SF_DRAFT_PTR(_DWORD, v12) & 0x100000) == 0)
                goto LABEL_39;
            v13 = position[1] - 32;
            goto LABEL_38;
        }
        v25 = (0u - *SF_DRAFT_PTR(_DWORD, (v7 + 24)));
        v14 = v25 - sub_80088ACC(v5, 1);
        if (!v6)
        {
            v15 = v14 < 234;
            if ((*SF_DRAFT_PTR(uint32, 0x801191ECu)) != 12)
                goto LABEL_36;
            if ((*SF_DRAFT_PTR(uint32, 0x801191F0u)) != 9)
            {
                v13 = position[1] - 32;
            LABEL_38:
                position[1] = v13;
                goto LABEL_39;
            }
        }
        v15 = v14 < 234;
    LABEL_36:
        if (v15)
        {
            v13 = position[1] + 105 - v14;
            goto LABEL_38;
        }
    LABEL_39:
        if (v7 == v30)
        {
            v16 = SF_DRAFT_PTR(_DWORD, r_u32((v8 + 284)));
            v17 = position[1];
            v18 = position[2];
            v19 = position[3];
            v16[67] = position[0];
            v16[68] = v17;
            v16[69] = v18;
            v16[70] = v19;
            ++v6;
            goto LABEL_43;
        }
        v20 = SF_DRAFT_PTR(_DWORD, r_u32((v8 + 284)));
        v21 = position[1];
        v22 = position[2];
        v23 = position[3];
        v20[102] = position[0];
        v20[103] = v21;
        v20[104] = v22;
        v20[105] = v23;
    LABEL_42:
        ++v6;
    LABEL_43:
        result = v6 < 2;
    } while (v6 < 2);
    return result;
}

// FUNCTION_MARKER 0x8004B20Cu 0x8004b20c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_actor_turn_step_8004B20C(sint32 value)
{
    if (value >= 0)
        return value >> 12;
    return (sint32)(0u - (uint32)((sint32)(0u - (uint32)value) >> 12));
}

static sint32 sf_actor_turn_wrap_8004B20C(sint32 value)
{
    if (value > 2048)
        return (sint32)((uint32)value - 4096u);
    if (value < -2048)
        return (sint32)((uint32)value + 4096u);
    return value;
}

uint32 sub_8004B20C(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8004B20Cu, "SCUS_942.40");
    uint32 actor = (uint32)a1, body = r_u32(actor + 12u);
    uint32 route = r_u32(body + 408u), result = body, mode, next_mode;
    sint32 *output = SF_DRAFT_PTR(sint32, a2);
    sint32 heading, target, factor, applied, remaining, unused_pitch, unused_roll;
    uint32 delta, destination;
    if ((r_u32(body + 404u) & 0x104u) != 4u)
        return result;
    if (actor == r_u32(r_u32(0x80115CCCu) + 76u * r_u32(0x801169D4u) + 52u))
        return sub_80038E1C(a2);
    result = r_u32(route + 24u);
    {
        uint32 y = r_u32(route + 28u), z = r_u32(route + 32u), fourth = r_u32(route + 36u);
        output[0] = (sint32)result;
        output[1] = (sint32)y;
        output[2] = (sint32)z;
        output[3] = (sint32)fourth;
    }
    if (!output[0] && !output[1] && !output[2])
        return 0;
    unused_pitch = sf_actor_turn_step_8004B20C(r_s32(r_u32(actor + 12u) + 208u));
    heading = sf_actor_turn_step_8004B20C(r_s32(r_u32(actor + 12u) + 212u));
    unused_roll = sf_actor_turn_step_8004B20C(r_s32(r_u32(actor + 12u) + 216u));
    unused_pitch = sf_actor_turn_wrap_8004B20C((sint32)(r_u32(r_u32(actor + 12u) + 192u) + (uint32)unused_pitch));
    heading = sf_actor_turn_wrap_8004B20C((sint32)(r_u32(r_u32(actor + 12u) + 196u) + (uint32)heading));
    unused_roll = sf_actor_turn_wrap_8004B20C((sint32)(r_u32(r_u32(actor + 12u) + 200u) + (uint32)unused_roll));
    (void)unused_pitch;
    (void)unused_roll;
    target = sub_800EC124(output[0], output[2]);
    if (r_u32(r_u32(actor + 16u)) & 0x4000000u)
        factor = 0;
    else
    {
        mode = r_u32(route + 60u);
        if (mode == 5u || mode - 8u < 2u)
        {
            next_mode = r_u32(route + 64u);
            if (next_mode != 5u && next_mode - 8u >= 2u)
                factor = 0;
            else
                factor = 1;
        }
        else
            factor = 1;
        if (factor)
        {
            if (r_u8(r_u32(actor + 16u) + 8u) == 9u)
                factor = 0;
            else
            {
                mode = r_u32(route + 60u);
                if (mode == 5u || mode - 8u < 2u)
                {
                    next_mode = r_u32(route + 64u);
                    if (next_mode == 5u || next_mode - 8u < 2u)
                        factor = r_s32(route);
                    else
                        factor = r_s32(route + 4u);
                }
                else
                    factor = r_s32(route + 4u);
            }
        }
    }
    sub_800E1480(heading, target, factor, 1u, sf_draft_guest_address(&applied), sf_draft_guest_address(&remaining));
    delta = (uint32)applied << 12;
    body = r_u32(actor + 12u);
    destination = body + (factor == 4096 ? 212u : 228u);
    result = r_u32(destination) + delta;
    w_u32(destination, result);
    return result;
}

// FUNCTION_MARKER 0x80096708u 0x80096708
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80096708(sint32 a1)
{
    FUNCTION_MARKER(0x80096708u, "SCUS_942.40");
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int result;
    int v11;
    int v12;
    int v13;
    int v14;
    BOOL v15;
    int v16;
    int v17;
    int v18;
    int v19;
    int v20;
    int v21;
    int v22;
    int v23;
    int v24;
    int v25;
    int v26;
    int v27;
    int v28;
    int v29;
    int v30;
    int v31;
    int v32;
    int v33;
    int v34;

    v2 = *SF_DRAFT_PTR(_DWORD, (a1 + 36));
    *SF_DRAFT_PTR(_BYTE, (a1 + 56)) = 0;
    v16 = *SF_DRAFT_PTR(__int16, r_u32((v2 + 8)));
    v17 = *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 36)) + 8)) + 2));
    v18 = *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 36)) + 8)) + 4));
    v3 = *SF_DRAFT_PTR(_DWORD, (a1 + 20));
    if (v3 < 0)
        v4 = -(-v3 >> 12);
    else
        v4 = v3 >> 12;
    v19 = v4;
    v5 = *SF_DRAFT_PTR(_DWORD, (a1 + 24));
    if (v5 < 0)
        v6 = -(-v5 >> 12);
    else
        v6 = v5 >> 12;
    v20 = v6;
    v7 = *SF_DRAFT_PTR(_DWORD, (a1 + 28));
    v8 = v7 >> 12;
    if (v7 < 0)
        v8 = -(-v7 >> 12);
    v9 = -(v19 * v16 + v20 * v17 + v8 * v18);
    result = v9 < -21696;
    v32 = v9;
    if (v9 >= -21696)
    {
        v21 = *SF_DRAFT_PTR(_DWORD, a1) - *SF_DRAFT_PTR(__int16, r_u32((*SF_DRAFT_PTR(_DWORD, (a1 + 36)) + 20)));
        v11 = v21 * v16;
        v23 = *SF_DRAFT_PTR(_DWORD, (a1 + 4)) - *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 36)) + 20)) + 2));
        v12 = v23 * v17;
        v13 = *SF_DRAFT_PTR(_DWORD, (a1 + 8)) - *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 36)) + 20)) + 4));
        v22 = v21 << 12;
        v24 = v23 << 12;
        v25 = v13 << 12;
        v14 = v11 + v12 + v13 * v18;
        v33 = v14;
        result = v14 + v19 * v16 + v20 * v17 + v8 * v18 - (*SF_DRAFT_PTR(_DWORD, (a1 + 16)) << 12);
        if (*SF_DRAFT_PTR(sint32, (a1 + 40)) >= result)
        {
            result = 1;
            if (v14 >= (sint32)(0u - (uint32)*SF_DRAFT_PTR(sint32, (a1 + 44))))
            {
                *SF_DRAFT_PTR(_BYTE, (a1 + 56)) = 1;
                v15 = *SF_DRAFT_PTR(sint32, (a1 + 52)) < v9;
                *SF_DRAFT_PTR(_DWORD, (a1 + 60)) = v14;
                *SF_DRAFT_PTR(_DWORD, (a1 + 64)) = v9;
                if (v15)
                {
                    v34 = sub_800C6D90(v14, v9);
                    v29 = sub_800C6D4C(*SF_DRAFT_PTR(_DWORD, (a1 + 20)), v34);
                    v30 = sub_800C6D4C(*SF_DRAFT_PTR(_DWORD, (a1 + 24)), v34);
                    v31 = sub_800C6D4C(*SF_DRAFT_PTR(_DWORD, (a1 + 28)), v34);
                }
                else
                {
                    v26 = sub_800C6D4C(v16, v9 - v14);
                    v27 = sub_800C6D4C(v17, v32 - v33);
                    v28 = sub_800C6D4C(v18, v32 - v33);
                    v29 = *SF_DRAFT_PTR(_DWORD, (a1 + 20)) + v26;
                    v30 = *SF_DRAFT_PTR(_DWORD, (a1 + 24)) + v27;
                    v31 = *SF_DRAFT_PTR(_DWORD, (a1 + 28)) + v28;
                }
                *SF_DRAFT_PTR(_DWORD, (a1 + 68)) = v22 + v29;
                *SF_DRAFT_PTR(_DWORD, (a1 + 72)) = v24 + v30;
                result = v25 + v31;
                *SF_DRAFT_PTR(_DWORD, (a1 + 76)) = v25 + v31;
            }
        }
    }
    return result;
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6C14_stage1(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, sint32 input6, sint32 *output7, sint32 *output8, sint32 *output9, sint32 *output10, sint32 *output11, sint32 *output12, sint32 input13, sint32 input14, sint32 *output15);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6C14_stage2(sint32 *output1);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6C14_stage3(uint32 memory1, uint32 memory2, uint32 memory3, uint32 memory4, uint32 memory5, uint32 memory6);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D6C14_stage4(uint32 memory1, uint32 memory2, uint32 memory3, uint32 memory4, uint32 memory5, uint32 memory6);

// FUNCTION_MARKER 0x800D6C14u 0x800d6c14
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800D6C14(sint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x800D6C14u, "SCUS_942.40");
    uint32 row = (uint32)a1 - 4u;

    for (;;)
    {
        uint32 geometry;
        sint32 lower_y;
        row += 4u;
        geometry = r_u32(row + 4u);
        if (geometry == 0xFFFFFFFFu)
            break;
        w_u32(0x800D6C0Cu, r_u32(0x800D6C0Cu) + 1u);
        lower_y = (sint16)r_u16(geometry + 16u);
        if (!a2)
        {
            sint32 upper_y = (sint16)r_u16(geometry + 18u);
            uint32 left = r_u16(geometry + 8u);
            sint32 near_z = (sint16)r_u16(geometry + 10u);
            uint32 right = r_u16(geometry + 12u);
            sint32 far_z = (sint16)r_u16(geometry + 14u);
            uint32 height = (uint32)((upper_y + lower_y) >> 1) << 16;
            sint32 depth0, depth1, depth2, depth3;
            sint32 screen0, screen1, screen2, screen3;
            left |= height;
            right |= height;
            sf_draft_geometry_800D6C14_stage1((sint32)left, near_z, (sint32)left, far_z, (sint32)right, near_z, &depth0, &depth1, &depth2, &screen0, &screen1, &screen2, (sint32)right, far_z, &depth3);
            if (((uint32)depth0 + (uint32)depth1 + (uint32)depth2 + (uint32)depth3) == 0u)
                continue;
            if (depth0 && depth1)
            {
                sf_draft_geometry_800D6C14_stage2(&screen3);
                if (depth2 && depth3 && (((uint32)screen0 ^ (uint32)screen1) & 0x8000u) == 0u && (((uint32)screen0 ^ (uint32)screen2) & 0x8000u) == 0u && (((uint32)screen0 ^ (uint32)screen3) & 0x8000u) == 0u)
                    continue;
            }
        }

        w_u32(0x800D6C10u, r_u32(0x800D6C10u) + 1u);
        {
            sint32 groups = ((sint16)r_u16(geometry + 6u) + 2) / 3;
            uint32 vertices = geometry + r_u32(geometry + 36u);
            uint32 triangle = geometry + 44u;
            uint32 vertex_cursor = vertices;
            uint32 scratch_cursor = 0x1F800000u;
            sint32 triangles;
            do
            {
                sf_draft_geometry_800D6C14_stage3(vertex_cursor, vertex_cursor + 4u, vertex_cursor + 8u, vertex_cursor + 12u, vertex_cursor + 16u, vertex_cursor + 20u);
                vertex_cursor += 24u;
                --groups;
                sf_draft_geometry_800D6C14_stage4(scratch_cursor, scratch_cursor + 4u, scratch_cursor + 12u, scratch_cursor + 16u, scratch_cursor + 24u, scratch_cursor + 28u);
                scratch_cursor += 36u;
            } while (groups);
            triangles = (sint16)r_u16(geometry + 4u);
            do
            {
                uint32 flags = r_u32(triangle);
                uint32 indices0 = r_u32(triangle + 4u);
                uint32 indices1 = r_u32(triangle + 8u);
                uint32 screen0 = r_u32(0x1F800000u + ((indices0 >> 22) & 0x3FCu));
                uint32 screen1 = r_u32(0x1F800000u + ((indices1 >> 14) & 0x3FCu));
                uint32 screen2 = r_u32(0x1F800000u + ((indices1 >> 22) & 0x3FCu));
                uint32 screen3 = r_u32(0x1F800000u + ((indices1 << 2) & 0x3FCu));
                uint32 quad = flags & 0x80000000u;
                if ((flags & 0x7FFFFFFFu) && (((screen0 ^ screen1) & 0x80000000u) || ((screen0 ^ screen2) & 0x80000000u) || (quad && ((screen0 ^ screen3) & 0x80000000u))) && (((screen0 ^ screen1) & 0x8000u) || ((screen0 ^ screen2) & 0x8000u) || (quad && ((screen0 ^ screen3) & 0x8000u))))
                {
                    uint32 count = r_u32(0x80116A38u);
                    uint32 current_flags = r_u32(triangle);
                    if ((sint32)count < 20 && (a3 || !(current_flags & 0x40000000u)))
                    {
                        uint32 result = 0x8012FC08u + (count << 3);
                        w_u32(result, triangle);
                        w_u32(result + 4u, vertices);
                        w_u32(0x80116A38u, count + 1u);
                    }
                }
                --triangles;
                triangle += 16u;
            } while (triangles > 0);
        }
    }
    return 0;
}

// FUNCTION_MARKER 0x8007DFD4u 0x8007dfd4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8007DFD4(sint32 a1)
{
    FUNCTION_MARKER(0x8007DFD4u, "SCUS_942.40");
    int v1;
    int *v2;
    int v3;
    int result;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;

    v1 = *SF_DRAFT_PTR(_DWORD, (a1 + 4));
    v2 = SF_DRAFT_PTR(int, r_u32((v1 + 16)));
    v3 = *((uint8 *)v2 + 8);
    result = 0;
    if (v3 == 7)
        return result;
    v5 = *v2;
    result = 0;
    if ((v5 & 0x2000) != 0)
        return result;
    if (v3 == 9 || (v5 & 0x400) != 0)
        return 0;
    if (v3 == 8)
    {
        if ((v5 & 0x200000) != 0)
        {
            v6 = 76 * *SF_DRAFT_PTR(__int16, (v1 + 2)) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu));
            if (*SF_DRAFT_PTR(_BYTE, (v6 + 36)))
            {
                if (*SF_DRAFT_PTR(_BYTE, (v6 + 36)) == 19)
                {
                    *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 0;
                LABEL_42:
                    *SF_DRAFT_PTR(_BYTE, (a1 + 44)) = 0;
                    goto LABEL_43;
                }
            }
            else if ((*SF_DRAFT_PTR(_DWORD, (v6 + 36)) & 0x3000) == 4096)
            {
                goto LABEL_41;
            }
            v7 = 76 * *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (a1 + 4)) + 2)) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu));
            if (*SF_DRAFT_PTR(_BYTE, (v7 + 36)))
            {
                if (*SF_DRAFT_PTR(_BYTE, (v7 + 36)) == 20)
                {
                    *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 0;
                    goto LABEL_42;
                }
            LABEL_17:
                *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 1;
                goto LABEL_42;
            }
            v8 = *SF_DRAFT_PTR(_DWORD, (v7 + 36)) & 0x3000;
            if (v8 == 4096 || v8 != 0x2000)
                goto LABEL_17;
        }
    LABEL_41:
        *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 0;
        goto LABEL_42;
    }
    v9 = 76 * *SF_DRAFT_PTR(__int16, (v1 + 2)) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu));
    if (*SF_DRAFT_PTR(_BYTE, (v9 + 36)))
    {
        if (*SF_DRAFT_PTR(_BYTE, (v9 + 36)) == 19)
            goto LABEL_28;
    }
    else
    {
        v10 = *SF_DRAFT_PTR(_DWORD, (v9 + 36)) & 0x3000;
        if (v10 == 4096 || v10 != 0x2000)
            goto LABEL_28;
    }
    v11 = 76 * *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (a1 + 4)) + 2)) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu));
    if (!*SF_DRAFT_PTR(_BYTE, (v11 + 36)))
    {
        v12 = *SF_DRAFT_PTR(_DWORD, (v11 + 36)) & 0x3000;
        if (v12 == 4096 || v12 != 0x2000)
            goto LABEL_31;
    LABEL_28:
        v13 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 4)) + 16));
        if (*SF_DRAFT_PTR(_BYTE, (v13 + 8)) == 2 && (*SF_DRAFT_PTR(_DWORD, v13) & 2) == 0)
            goto LABEL_41;
        *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 0;
        *SF_DRAFT_PTR(_BYTE, (a1 + 44)) = 1;
        goto LABEL_43;
    }
    if (*SF_DRAFT_PTR(_BYTE, (v11 + 36)) == 20)
        goto LABEL_28;
LABEL_31:
    v14 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 4)) + 16));
    v15 = *SF_DRAFT_PTR(uint8, (v14 + 9));
    if (v15 == 2)
    {
    LABEL_34:
        *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 1;
        *SF_DRAFT_PTR(_BYTE, (a1 + 44)) = 1;
        goto LABEL_43;
    }
    if (v15 == 6)
    {
        if ((*SF_DRAFT_PTR(_DWORD, v14) & 2) == 0)
        {
            *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 1;
            goto LABEL_42;
        }
        goto LABEL_34;
    }
    if (v15 != 3)
    {
        if (v15 != 7)
            goto LABEL_41;
        if ((*SF_DRAFT_PTR(_DWORD, v14) & 2) == 0)
        {
            *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 2;
            goto LABEL_42;
        }
    }
    *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 2;
    *SF_DRAFT_PTR(_BYTE, (a1 + 44)) = 1;
LABEL_43:
    result = 1;
    if ((*SF_DRAFT_PTR(_DWORD, r_u32((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) + 16))) & 0x1000000) != 0)
    {
        if (*SF_DRAFT_PTR(_DWORD, (a1 + 40)) != 1)
            return result;
        *SF_DRAFT_PTR(_DWORD, (a1 + 40)) = 0;
    }
    return 1;
}

// FUNCTION_MARKER 0x8004CD24u 0x8004cd24
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8004CD24(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x8004CD24u, "SCUS_942.40");
    int v2;
    int v3;
    int v5;
    int v6;
    unsigned int v7;
    int result;
    bool v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int v17;
    int v18;
    int v19;
    int v20;
    int v21;
    int v22;

    v2 = *SF_DRAFT_PTR(_DWORD, (76 * a1 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52));
    v3 = 76 * *SF_DRAFT_PTR(__int16, (v2 + 2)) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu));
    if (*SF_DRAFT_PTR(_BYTE, (v3 + 36)))
    {
        v5 = *SF_DRAFT_PTR(uint8, (v3 + 36));
    }
    else
    {
        v6 = *SF_DRAFT_PTR(_DWORD, (v3 + 36)) & 0x3000;
        if (v6 == 4096)
            v5 = 19;
        else
            v5 = v6 == 0x2000 ? 0x14 : 0;
    }
    v7 = v5 - 6;
    if (!(*SF_DRAFT_PTR(uint32, 0x80115E80u)))
        goto LABEL_10;
    v7 = v5 - 6;
    if (a1 != (*SF_DRAFT_PTR(uint32, 0x80116AB0u)))
        goto LABEL_10;
    result = 0;
    if ((unsigned int)(v5 - 12) < 2)
        return result;
    v7 = v5 - 6;
    if (v5 != 18)
    {
    LABEL_10:
        v9 = v7 < 2;
        result = 0;
        if (v9)
            return result;
        if ((unsigned int)*SF_DRAFT_PTR(uint8, (v2 + 34)) - 1 < 2 && (a1 == (*SF_DRAFT_PTR(uint32, 0x80116AB0u)) || (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v2 + 28)) + 32)) & 0x200) != 0))
        {
            sub_800456D0(v2, sf_draft_guest_address(&v16));
            goto LABEL_18;
        }
        v10 = *SF_DRAFT_PTR(__int16, (v2 + 2));
        if (v10 != 666)
        {
            result = 0;
            if (*SF_DRAFT_PTR(_WORD, (20 * *SF_DRAFT_PTR(_DWORD, (76 * v10 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)))) + (*SF_DRAFT_PTR(uint32, 0x80116B98u)))) != 3)
                return result;
            v11 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v2 + 8)) + 24)) + 16));
            v16 = *SF_DRAFT_PTR(_DWORD, (v11 + 20));
            v17 = *SF_DRAFT_PTR(_DWORD, (v11 + 24));
            v12 = *SF_DRAFT_PTR(_DWORD, (v11 + 28));
            v17 = -v17;
            v18 = v12;
            v13 = *SF_DRAFT_PTR(__int16, (v11 + 4));
            v19 = v13;
            v20 = *SF_DRAFT_PTR(__int16, (v11 + 10));
            v21 = *SF_DRAFT_PTR(__int16, (v11 + 16));
            v19 = sub_800C6D4C(v13, 256);
            v20 = sub_800C6D4C(-v20, 256);
            v21 = sub_800C6D4C(v21, 256);
            v16 += v19;
            v17 += v20;
            v18 += v21;
        LABEL_18:
            sub_800E0364(sf_draft_guest_address(&v16), a2, sf_draft_guest_address(&v22));
            v14 = *SF_DRAFT_PTR(__int16, (v2 + 2));
            if (v14 == (*SF_DRAFT_PTR(uint32, 0x80116AB0u)))
            {
                if ((*SF_DRAFT_PTR(uint32, 0x80115FB8u)) != 16)
                {
                LABEL_23:
                    result = (v22 - 512) >> 9;
                    goto LABEL_25;
                }
            }
            else
            {
                v15 = 76 * v14 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu));
                if (!*SF_DRAFT_PTR(_BYTE, (v15 + 36)) || *SF_DRAFT_PTR(_BYTE, (v15 + 36)) != 16)
                    goto LABEL_23;
            }
            result = v22 >> 7;
        LABEL_25:
            if (result >= 0)
                return result;
        }
    }
    return 0;
}
