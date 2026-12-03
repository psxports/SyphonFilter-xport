#include "game_draft.h"
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

/* TODO Resolve external dependency signatures */
uint32 sub_8002FC5C(sint32 *output);
uint32 sub_8003C718(void);
uint32 sub_8004D278(uint32 position);
uint32 sub_8008C358(sint16 identity, sint16 event);
uint32 sub_8008C464(sint16 identity);

static sint32 sf_route_distance_80059574(uint32 node, uint32 goal, sint32 desired)
{
    uint32 position[3], distance;
    uint32 difference;
    position[0] = (uint32)r_s16(node);
    position[1] = (uint32)r_s16(node + 2u);
    position[2] = (uint32)r_s16(node + 4u);
    sf_spatial_distance_native_guest(position, goal, &distance);
    difference = distance - (uint32)desired;
    if ((sint32)difference < 0)
        difference = 0u - difference;
    return (sint32)difference;
}

sint32 sub_80059574(sint32 a1, sint32 a2)
{
    uint32 actor = (uint32)a1, graph = (uint32)a2;
    uint32 state, goal, mode, row, initial_row, flags, i, distance;
    sint32 desired = 0, initial, selected, excluded = -1, best;
    FUNCTION_MARKER(0x80059574u, "SCUS_942.40");
    state = r_u32(actor + 28u);
    goal = state + 16u;
    mode = r_u8(0x8011691Cu);
    if (mode)
    {
        if (mode & 1u)
        {
            sf_spatial_distance_guest_native(r_u32(r_u32(0x801169D8u) + 12u), 0x8011E660u, &distance);
            if ((sint32)distance < 2560)
            {
                goal = r_u32(r_u32(0x801169D8u) + 12u);
                desired = 1920;
            }
        }
        else if (mode & 2u)
        {
            sf_spatial_distance_guest_native(r_u32(r_u32(0x801169DCu) + 12u), 0x8011E660u, &distance);
            if ((sint32)distance < 1280)
            {
                goal = r_u32(r_u32(0x801169DCu) + 12u);
                desired = 960;
            }
        }
    }
    else if (r_u8(0x80116961u))
    {
        sf_spatial_distance_guest_native(0x80127DA8u, 0x8011E660u, &distance);
        if ((sint32)distance < 960)
        {
            goal = 0x80127DA8u;
            desired = 32000;
        }
    }
    if (desired)
    {
        uint32 x = r_u32(goal);
        uint32 midpoint_x = (uint32)((sint32)(x + r_u32(0x8011E650u)) >> 1);
        uint32 y, z, player_z;
        w_u32(0x8011CEC8u, midpoint_x);
        y = r_u32(goal + 4u);
        player_z = r_u32(0x8011E658u);
        w_u32(0x8011CECCu, y);
        z = r_u32(goal + 8u);
        goal = 0x8011CEC8u;
        w_u32(0x8011CED0u, (uint32)((sint32)(z + player_z) >> 1));
    }
    else
    {
        uint32 side = r_u8(state + 71u);
        if (side < 10u)
            desired = 32000;
        else if (r_u32(state + 32u) & 1u)
        {
            sint32 target_id;
            if (r_s16(0x80130C88u) == 13)
                return r_s8(graph + 12u * r_u8(state + 67u) + 8u);
            target_id = r_s16(r_u32(actor + 20u));
            if (target_id < 0)
                desired = 32000;
            else
            {
                uint32 target = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)target_id + 52u);
                goal = r_u32(target + 12u);
                desired = 32;
            }
        }
        else
        {
            desired = 32;
            if (r_u8(state + 72u) != 1)
            {
                uint32 player = r_u32(0x80116AB0u);
                uint32 target = r_u32(r_u32(0x80115CCCu) + 76u * player + 52u);
                if (r_s16(r_u32(target + 24u) + 8u) > 0)
                    desired = (sint32)((100u - side) << 5);
            }
        }
    }
    initial = r_u8(state + 67u);
    selected = initial;
    initial_row = graph + 12u * (uint32)initial;
    best = sf_route_distance_80059574(initial_row, goal, desired);
    if (((r_u16(initial_row + 6u) & 0xF00u) >> 8) == 7)
        excluded = 7;
    for (i = 0; i < 3u; ++i)
    {
        sint32 candidate = r_s8(initial_row + 8u + i);
        uint32 j, candidate_mode;
        sint32 candidate_best;
        row = graph + 12u * (uint32)candidate;
        /* original reads node flags before checking the signed link */
        candidate_mode = (r_u16(row + 6u) & 0xF00u) >> 8;
        if (candidate < 0 || candidate == initial || candidate_mode == 1u || (sint32)candidate_mode == excluded)
            continue;
        candidate_best = sf_route_distance_80059574(row, goal, desired);
        for (j = 0; j < 3u; ++j)
        {
            sint32 next = r_s8(row + 8u + j);
            if (next >= 0 && next != initial && next != candidate && next != 1 && next != excluded)
            {
                sint32 next_best = sf_route_distance_80059574(graph + 12u * (uint32)next, goal, desired);
                if (next_best < candidate_best)
                    candidate_best = next_best;
            }
        }
        if (candidate_best < best)
        {
            selected = candidate;
            best = candidate_best;
            w_u32(state + 32u, r_u32(state + 32u) & 0xFFFFBFFFu);
        }
    }
    if (selected != initial && selected != r_u8(state + 68u))
        return selected;
    flags = r_u32(state + 32u);
    if (flags & 2u)
    {
        sub_80069CB0(-1, -1, r_s16(actor + 2u), 0x7FFF, 77);
        return selected;
    }
    mode = r_u8(state + 72u);
    if (mode == 1)
        goto random_route;
    if (flags & 1u)
    {
        uint32 control = r_u32(actor + 20u);
        if (r_s16(control) >= 0 && !(r_u32(control + 4u) & 2u) && r_u8(state + 74u) >= 41u)
        {
            sint32 level = r_s16(0x80130C88u);
            if (!level || level == 3)
                goto random_route;
        }
        mode = r_u8(state + 72u);
    }
    if (mode != 2 || desired >= 961 || (r_u32(r_u32(actor + 20u) + 4u) & 2u))
        return selected;
    {
        uint32 delta[3];
        uint32 gx = r_u32(goal);
        uint32 player_x = r_u32(0x8011E660u);
        uint32 player_z = r_u32(0x8011E668u);
        delta[0] = gx - player_x;
        delta[1] = r_u32(goal + 4u) - r_u32(0x8011E664u);
        delta[2] = r_u32(goal + 8u) - player_z;
        for (i = 0; i < 3u; ++i)
        {
            sint32 candidate = r_s8(initial_row + 8u + i);
            uint32 candidate_mode, point[3], difference[3], product;
            row = graph + 12u * (uint32)candidate;
            candidate_mode = (r_u16(row + 6u) & 0xF00u) >> 8;
            if (candidate < 0 || candidate == initial || candidate_mode == 1u || (sint32)candidate_mode == excluded)
                continue;
            point[0] = (uint32)r_s16(row);
            point[1] = (uint32)r_s16(row + 2u);
            point[2] = (uint32)r_s16(row + 4u);
            difference[0] = r_u32(goal) - point[0];
            product = difference[0] * delta[0];
            difference[1] = r_u32(goal + 4u) - point[1];
            difference[2] = r_u32(goal + 8u) - point[2];
            product += difference[2] * delta[2];
            if ((sint32)product < 0)
            {
                w_u32(state + 32u, r_u32(state + 32u) | 0x4000u);
                return candidate;
            }
        }
    }
    return selected;
random_route:
    selected = (sint32)sub_80059488(graph, initial, -1);
    if (r_u8(state + 72u) != 1)
        w_u8(state + 74u, 0);
    sub_80059FCC(a1, 2, 1, 0);
    w_u32(state + 32u, r_u32(state + 32u) | 0x4000u);
    return selected;
}

static uint32 sf_panel_animation_point(uint32 x, uint32 y)
{
    return ((x - 153) & 0xFFFF) | ((y + 80) << 16);
}

sint32 sub_800410D0(uint32 enabled)
{
    uint32 mode, phase, index, packet, left, right, radius, half_width;
    uint32 x, y, table_offset, center_x, handle;
    sint32 extent, width, height, span, length;
    uint8 active = (uint8)enabled;
    FUNCTION_MARKER(0x800410D0, "SCUS_942.40");
    mode = r_u32(0x80115F3C);
    if (!r_u8(0x80011BA8 + mode) && !active)
    {
        sub_8003E87C();
        return 0;
    }
    if (!(uint8)sub_80040B50(active, 0x8010C368))
        return 0;
    phase = r_u32(0x8010C368);
    if (active)
    {
        if (!phase)
        {
            if (r_u8(0x80115F17))
                sub_8003C8F0();
            sub_80040FDC((sint32)0x8011BC70, 4, 0xE77E6B, 1);
        }
    }
    else
    {
        if ((sint32)phase < 0)
        {
            if (r_u8(0x80115F17))
                sub_8003C718();
            for (index = 0; index < 4; ++index)
            {
                packet = 0x8011BC70 + 24 * index;
                if (r_u32(packet))
                    sub_800C7BF8(r_s32(0x80116998), packet);
            }
            return 0;
        }
        sub_8003E87C();
    }
    left = 0 - 2 * phase;
    right = 2 * phase;
    extent = (sint32)(20 * phase) / 12;
    w_u32(0x8011BB54, sf_panel_animation_point(left, 0 - (uint32)extent));
    w_u32(0x8011BB58, sf_panel_animation_point(right, 0 - (uint32)extent));
    w_u32(0x8011BB5C, sf_panel_animation_point(left, (uint32)extent));
    width = (sint32)(18 * phase) / 12;
    width = (sint32)((uint32)width * phase) / 12;
    w_u32(0x8011BB60, sf_panel_animation_point(right, (uint32)extent));
    w_u32(0x8011BBEC, sf_panel_animation_point(left, 0 - (uint32)extent));
    w_u32(0x8011BBF4, sf_panel_animation_point(right, 0 - (uint32)extent));
    w_u32(0x8011BC08, sf_panel_animation_point(left, 0));
    height = (sint32)(15 * phase) / 12;
    height = (sint32)((uint32)height * phase) / 12;
    w_u32(0x8011BC0C, sf_panel_animation_point(right - 1, 0));
    w_u32(0x8011BB78, sf_panel_animation_point(0 - (uint32)width, 0 - (uint32)height));
    w_u32(0x8011BB7C, sf_panel_animation_point((uint32)width, 0 - (uint32)height));
    w_u32(0x8011BB80, sf_panel_animation_point(0 - (uint32)width, (uint32)height));
    w_u32(0x8011BB84, sf_panel_animation_point((uint32)width, (uint32)height));
    radius = height > 7 ? (uint32)(height - 7) : 0;
    half_width = radius ? 9 : 0;
    for (index = 1; index < 5; ++index)
    {
        packet = 0x8011BC10 + 24 * (index - 1);
        x = index & 1 ? half_width : 0 - half_width;
        y = index & 1 ? radius : 0 - radius;
        w_u32(packet + 16, sf_panel_animation_point(x, y));
        x = index & 2 ? half_width : 0 - half_width;
        y = index & 2 ? 0 - radius : radius;
        w_u32(packet + 20, sf_panel_animation_point(x, y));
    }
    w_u32(0x8011BC80, 0xFFA2FF4A);
    extent = (sint32)(30 * phase) / 12;
    w_u32(0x8011BC84, (((uint32)extent - 94) << 16) | 0xFF4A);
    for (index = 0; index < 3; ++index)
    {
        table_offset = 4 + 4 * index;
        span = r_s16(0x80011B78 + table_offset) + 178;
        extent = (sint32)((uint32)span * phase) / 12;
        length = (sint32)(4 * (uint32)extent - 3 * (uint32)span);
        packet = 0x8011BC88 + 24 * index;
        if (length > 0)
        {
            y = (uint32)r_u16(0x80011B7A + table_offset) << 16;
            w_u32(packet + 16, y | 0xFF4B);
            w_u32(packet + 20, y | (((uint32)length - 182) & 0xFFFF));
        }
        else
        {
            w_u32(packet + 20, 0x04000400);
            w_u32(packet + 16, 0x04000400);
        }
    }
    extent = (sint32)(271 * phase) / 12;
    center_x = 404 - (uint32)extent;
    for (index = 0; index < 23; ++index)
        sub_800398A8(0x8011B38C + 12 * index, (sint16)center_x, 91);
    handle = r_u16(0x80115F20);
    sub_80086208(handle, center_x - 15, 94);
    handle = r_u16(0x80115F22);
    if (handle != 0xFFFF)
    {
        extent = (sint32)(80 * phase) / 12;
        sub_80086208(handle, (uint32)-153, 130u - (uint32)extent);
    }
    return 1;
}

static sint32 sf_actor_event_values(uint32 record, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 source, event, actor, state, table, row, type, types, health;
    uint32 value, flags, packed, output, node, byte, history;
    sint32 identity, parent, parent_identity;
    uint32 transform[8];
    MATRIX matrix;
    source = (local_event ? (uint32)local_event->owner : r_u32(record + 8u));
    event = (local_event ? local_event->kind : r_u16(record));
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * source + 52u);
    if (event - 2u >= 41u)
        return (sint32)((event - 2u) << 2);
    switch (event)
    {
        case 2:
            if (!r_u32(actor + 28u))
            {
                sf_init_shared.sub_8014C94C(r_s16(actor + 2u), 0x80127DC0u);
                state = sub_800DE414(88);
                if (!state)
                    sub_800DDC34(1, 0, 0x80116000u, 5470);
                identity = r_s16(actor + 2u);
                w_u32(actor + 28u, state);
                if (!sf_level_transform_native(identity, transform))
                {
                    SF_DEBUG_OUTPUT(fputs("80061874: required actor transform unavailable\n", stderr));
                    abort();
                }
                w_u16(state + 50u, transform[6]);
                output = r_u32(r_u32(actor + 8u) + 12u);
                memcpy(&matrix, transform, sizeof(matrix));
                sf_model_matrix_set_native(output, 0u, &matrix);
                byte = r_u8(actor + 32u);
                w_u8(actor + 32u, byte | 0x40u);
                sub_8005805C(actor);
                w_u8(actor + 33u, 0u);
            }
            w_u32(actor + 4u, 0xFFFFFFFFu);
            return -1;
        case 5:
            return sub_80065FA0(r_u16(actor + 2u));
        case 6:
            sub_800659B8(r_u16(actor + 2u));
            if (r_u8(r_u32(actor + 16u) + 8u) == 10u)
                sub_80028F3C(r_s16(actor + 2u), 63);
            return sub_80028F3C(r_s16(actor + 2u), 5);
        case 10:
            if (!(r_u8(actor + 35u) & 2u))
                sub_8006075C(actor);
            state = r_u32(actor + 28u);
            value = r_u32(state + 32u) & 0xFFFEFFFFu;
            w_u32(state + 32u, value);
            return (sint32)value;
        case 13:
            value = (local_event ? (uint32)local_event->subject : r_u32(record + 4u));
            w_u16(0x8011690Cu, value);
            return sub_80061410(actor);
        case 18:
            health = r_u32(actor + 24u);
            identity = r_s16(health + 8u);
            if (identity <= 0)
                return identity;
            identity = r_s16(actor + 2u);
            if (identity != 666)
            {
                table = r_u32(0x80115CCCu);
                type = r_u32(table + 76u * (uint32)identity);
                types = r_u32(0x80116B98u);
                if (r_s16(types + 20u * type) == 92)
                    return 92;
            }
            table = r_u32(0x80115CCCu);
            row = table + 76u * (uint32)identity;
            parent = r_s32(row + 48u);
            if (parent >= 0)
            {
                row = r_u32(table + 76u * (uint32)parent + 52u);
                if (row)
                {
                    parent_identity = r_s16(row + 2u);
                    type = 666u;
                    if (parent_identity != 666)
                    {
                        type = r_u32(table + 76u * (uint32)parent_identity);
                        types = r_u32(0x80116B98u);
                        type = r_s16(types + 20u * type);
                    }
                    if (type == 46u)
                    {
                        value = r_u8(row + 1u) & 0x80u;
                        if (value)
                            return (sint32)value;
                    }
                }
            }
            value = r_u8(actor + 35u) & 0xFDu;
            w_u8(actor + 35u, value);
            return (sint32)value;
        case 20:
        case 39:
            byte = r_u8(actor);
            value = byte | 0x20u;
            if (byte & 0x20u)
                return (sint32)value;
            identity = r_s16(actor + 2u);
            w_u8(actor, value);
            output = r_u32(0x801163ACu);
            sf_actor_identity_callback_native(output, identity);
            return sub_8008CA44(r_s16(actor + 2u));
        case 26:
            value = (local_event ? (uint32)local_event->subject : r_u32(record + 4u));
            if (value != r_u32(0x80116AB0u))
                return 666;
            identity = r_s16(actor + 2u);
            if (identity != 666)
            {
                table = r_u32(0x80115CCCu);
                row = table + 76u * (uint32)identity;
                type = r_u32(row);
                types = r_u32(0x80116B98u);
                if (r_s16(types + 20u * type) == 101 && !r_u8(row + 36u))
                {
                    flags = r_u32(row + 36u) & 0x3000u;
                    if (flags != 0x1000u && flags != 0x2000u)
                        return sub_800588A8(actor);
                }
            }
            state = r_u32(actor + 28u);
            flags = r_u32(state + 32u);
            if (flags & 2u)
                return 0x40000000;
            value = flags | 0x40000000u;
            w_u32(state + 32u, value);
            return (sint32)value;
        case 41:
            identity = r_s16(actor + 2u);
            packed = 0u;
            if (identity != 666)
            {
                table = r_u32(0x80115CCCu);
                type = r_u32(table + 76u * (uint32)identity);
                types = r_u32(0x80116B98u);
                if (r_s16(types + 20u * type) == 92 && (uint32)r_u16(0x80130C88u) - 11u < 2u && (r_u8(actor) & 0x20u))
                {
                    health = r_u32(actor + 24u);
                    w_u16(health + 8u, 0xFFFFu);
                    output = (local_event ? (uint32)local_event->payload[0] : r_u32(record + 12u));
                    w_u32(output, 128u);
                    output = (local_event ? (uint32)local_event->payload[1] : r_u32(record + 16u));
                    w_u16(output, 0u);
                    return (sint32)output;
                }
            }
            health = r_u32(actor + 24u);
            if (r_s16(health + 8u) <= 0)
                return 255;
            state = r_u32(actor + 28u);
            if (r_u8(state + 67u) == 255u)
                return 255;
            if (r_u8(actor + 35u) & 2u)
                w_u16(health + 8u, 0xFFFFu);
            else
            {
                packed = r_u32(state + 32u);
                byte = r_u8(actor);
                packed |= 0x40u;
                if (byte & 0x20u)
                    packed |= 0x80u;
                else
                    packed &= ~0x80u;
                if (packed & 0x20u)
                {
                    flags = packed & 0x200u;
                    packed &= 0xFFu;
                    if (flags)
                    {
                        identity = r_s16(actor + 2u);
                        parent = r_s16(0x801168C4u);
                        history = 3u * ((uint32)identity - (uint32)parent);
                        value = r_u8(0x8012D688u + history);
                        byte = r_u8(0x8012D689u + history);
                        packed |= value << 8;
                        packed |= byte << 16;
                        value = r_u8(0x8012D68Au + history);
                        packed |= value << 24;
                    }
                    else
                        packed = 0u;
                }
                output = (local_event ? (uint32)local_event->payload[0] : r_u32(record + 12u));
                w_u32(output, packed);
                state = r_u32(actor + 28u);
                output = (local_event ? (uint32)local_event->payload[1] : r_u32(record + 16u));
                node = r_u8(state + 67u);
                byte = r_u8(state + 72u);
                value = byte | (node << 8);
                w_u16(output, value);
            }
            state = r_u32(actor + 28u);
            value = r_u32(state + 32u) & 0x20u;
            if (!value)
                return 0;
            if (!packed)
            {
                health = r_u32(actor + 24u);
                w_u16(health + 8u, 0xFFFFu);
            }
            return -1;
        case 42:
            output = (local_event ? (uint32)local_event->payload[0] : r_u32(record + 12u));
            packed = restore ? sf_event_restore_read_native(restore, 0, 4) : r_u32(output);
            if (packed)
            {
                output = (local_event ? (uint32)local_event->payload[1] : r_u32(record + 16u));
                identity = r_s16(actor + 2u);
                byte = restore ? sf_event_restore_read_native(restore, 0, 1) : r_u8(output);
                node = restore ? sf_event_restore_read_native(restore, 1, 1) : r_u8(output + 1u);
                return sub_800663A8(identity, byte, packed, node);
            }
            health = r_u32(actor + 24u);
            if (r_s16(health + 8u) > 0)
                return -1;
            w_u16(health + 8u, 0xFFFFu);
            value = r_u8(actor + 35u) | 2u;
            w_u8(actor + 35u, value);
            return (sint32)value;
        default:
            return (sint32)0x80061F5Cu;
    }
}

sint32 sub_80061874(uint32 record)
{
    FUNCTION_MARKER(0x80061874, "SCUS_942.40");
    return sf_actor_event_values(record, NULL, NULL);
}

uint32 sf_actor_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return (uint32)sf_actor_event_values(0, event, restore);
}

static void sf_impact_request_position_copy(uint32 source)
{
    uint32 x, y, z, fourth;
    x = r_u32(source);
    y = r_u32(source + 4u);
    z = r_u32(source + 8u);
    w_u32(0x8011E670u, x);
    w_u32(0x8011E674u, y);
    w_u32(0x8011E678u, z);
    fourth = r_u32(source + 12u);
    w_u32(0x8011E67Cu, fourth);
}

static uint32 sf_impact_request_direction_copy(uint32 source, sint32 output[3])
{
    output[0] = r_s32(source);
    output[1] = r_s32(source + 4u);
    output[2] = r_s32(source + 8u);
    return r_u32(source + 12u);
}

static void sf_impact_request_model_position(uint32 actor, uint32 model)
{
    uint32 x, y, z;
    x = r_u32(r_u32(model + 12u) + 20u);
    w_u32(0x8011E670u, x);
    y = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 24u);
    w_u32(0x8011E674u, y);
    z = r_u32(r_u32(r_u32(actor + 8u) + 12u) + 28u);
    w_u32(0x8011E674u, 0u - y);
    w_u32(0x8011E678u, z);
}

sint32 sub_80069224(sint16 victim)
{
    uint32 table, actor, initial_health, model, model_word, source_actor, tracking, root, point;
    uint32 enabled = 0u, node = 0u, index, value, x, y, z, origin_x, origin_y, origin_z;
    sint32 source, target, identity, player, delay, damage, impact;
    sint32 vector[3];
    volatile uint32 unused_fourth;
    FUNCTION_MARKER(0x80069224u, "SCUS_942.40");
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * (uint32)victim + 52u);
    initial_health = r_u32(actor + 24u);
    model = r_u32(actor + 8u);
    source = r_s16(initial_health + 4u);
    model_word = r_u32(model);
    target = r_s16(initial_health + 10u);
    if (!model_word)
    {
        identity = r_s16(actor + 2u);
        player = r_s32(0x80116AB0u);
        if (identity != player)
            return player;
    }
    if (r_s16(initial_health + 14u) == 2194)
    {
        sf_impact_request_model_position(actor, model);
        tracking = r_u32(actor + 20u);
        unused_fourth = sf_impact_request_direction_copy(tracking + 132u, vector);
        goto dispatch;
    }
    if (source != -1)
    {
        source_actor = r_u32(table + 76u * (uint32)source + 52u);
        player = r_s32(0x80116AB0u);
        tracking = r_u32(source_actor + 20u);
        enabled = 1u;
        if (source == player && r_u32(0x80115E80u))
        {
            point = sub_8002FC5C(0);
            sf_impact_request_position_copy(point);
            unused_fourth = sf_impact_request_direction_copy(tracking + 132u, vector);
            goto dispatch;
        }
        if (victim == r_s16(tracking))
        {
            sf_impact_request_position_copy(tracking + 100u);
            unused_fourth = sf_impact_request_direction_copy(tracking + 132u, vector);
        }
        else if (victim == r_s16(tracking + 92u))
        {
            sf_impact_request_position_copy(tracking + 116u);
            unused_fourth = sf_impact_request_direction_copy(tracking + 148u, vector);
        }
        else
        {
            model = r_u32(actor + 8u);
            sf_impact_request_model_position(actor, model);
            enabled = 0u;
            sf_actor_relative_position_native(0x8011E670u, source_actor, vector);
        }
        goto dispatch;
    }
    value = r_u8(actor + 34u);
    if (value - 1u < 2u)
    {
        index = randPSX() % 15;
        model = r_u32(actor + 8u);
        point = r_u32(r_u32(model + 24u) + 4u * index);
        x = r_u32(point + 20u);
        w_u32(0x8011E670u, x);
        index = randPSX() % 15;
        model = r_u32(actor + 8u);
        point = r_u32(r_u32(model + 24u) + 4u * index);
        y = r_u32(point + 24u);
        w_u32(0x8011E674u, y);
        index = randPSX() % 15;
        model = r_u32(actor + 8u);
        point = r_u32(r_u32(model + 24u) + 4u * index);
        y = r_u32(0x8011E674u);
        z = r_u32(point + 28u);
        w_u32(0x8011E674u, 0u - y);
        w_u32(0x8011E678u, z);
    }
    else
        sf_impact_request_model_position(actor, model);
    if (target != -1)
    {
        table = r_u32(0x80115CCCu);
        source_actor = r_u32(table + 76u * (uint32)target + 52u);
        sf_actor_relative_position_native(0x8011E670u, source_actor, vector);
    }
    else
    {
        root = r_u32(0x80115D84u);
        x = r_u32(r_u32(r_u32(root)) + 20u);
        y = r_u32(r_u32(r_u32(root)) + 24u);
        z = r_u32(r_u32(r_u32(root)) + 28u);
        origin_x = r_u32(0x8011E670u);
        origin_y = r_u32(0x8011E674u);
        origin_z = r_u32(0x8011E678u);
        vector[0] = (sint32)(x - origin_x);
        vector[1] = (sint32)(0u - y - origin_y);
        vector[2] = (sint32)(z - origin_z);
    }
dispatch:
    player = r_s32(0x80116AB0u);
    if (source == player && r_u32(0x80115FB8u) == 14u && !r_s16(0x80116AE6u))
    {
        sub_8004D278(0x8011E670u);
        goto reset_health;
    }
    if (source < 0)
        goto immediate_damage;
    delay = sub_8004CD24(source, 0x8011E670u);
    if (delay > 0)
        node = sub_800671AC();
    if (node)
    {
        w_u8(node + 28u, (uint32)delay + 1u);
        impact = r_s16(r_u32(actor + 24u) + 2u);
        w_u16(node + 16u, victim);
        w_u16(node + 20u, source);
        w_u16(node + 22u, target);
        w_u32(node + 24u, impact);
        value = r_u16(initial_health + 12u);
        w_u8(node + 30u, enabled);
        w_u16(node + 18u, value);
        value = r_u32(0x8011E670u);
        w_u32(node, value);
        value = r_u32(0x8011E674u);
        w_u16(node + 8u, value);
        value = r_u32(0x8011E678u);
        w_u32(node + 4u, value);
        w_u16(node + 10u, vector[0]);
        w_u16(node + 12u, vector[1]);
        w_u16(node + 14u, vector[2]);
    }
    else
    {
    immediate_damage:
        model = r_u32(actor + 24u);
        damage = r_s16(initial_health + 12u);
        impact = r_s16(model + 2u);
        sf_actor_damage_direction_native(victim, source, target, damage, impact, enabled, 0x8011E670u, vector);
    }
    if (source >= 0)
    {
        table = r_u32(0x80115CCCu);
        source_actor = r_u32(table + 76u * (uint32)source + 52u);
        sub_8004E1F0(source_actor, 0x8011E670u);
    }
reset_health:
    w_u16(initial_health + 10u, 0xFFFFu);
    w_u16(initial_health + 4u, 0xFFFFu);
    return -1;
}

sint32 sub_8005D5B0(sint32 a1)
{
    uint32 actor = (uint32)a1;
    uint32 state, initial_flags, active, flags, mode, row, side, result, player;
    sint32 identity;
    FUNCTION_MARKER(0x8005D5B0u, "SCUS_942.40");
    state = r_u32(actor + 28u);
    initial_flags = r_u32(state + 32u);
    if (!(initial_flags & 0x400u))
        sub_8005A694(a1);
    identity = r_s16(actor + 2u);
    if (identity != 666)
    {
        uint32 type = r_u32(r_u32(0x80115CCCu) + 76u * (uint32)identity);
        uint32 types = r_u32(0x80116B98u);
        if (r_s16(types + 20u * type) == 2)
        {
            sub_80059FCC(a1, 2, 0, 0);
            w_u16(0x8011679Cu, r_u16(actor + 2u));
        }
    }
    active = initial_flags & 0x100u;
    if (r_u8(0x80115FF0u))
    {
        active = 0;
        flags = r_u32(state + 32u);
        w_u16(state + 54u, 0);
        w_u32(state + 32u, flags & 0xFFFFFEFFu);
    }
    if (r_s16(state + 54u) > 0)
    {
        mode = r_u8(state + 72u);
        if (!mode)
        {
            sub_80059FCC(a1, 2, 0, 1);
            if (r_u8(state + 67u) != r_u8(state + 68u))
            {
                flags = r_u32(state + 32u);
                if (!(flags & 0x08000000u))
                    w_u32(state + 32u, flags | 0x200000u);
            }
        }
        else if (mode == 1)
            sub_80059FCC(a1, 2, 0, 0);
        else
            sub_80059F4C(actor);
    }
    if (!r_u8(state + 72u) && active)
    {
        sub_80059FCC(a1, 2, 0, 1);
        if (r_u8(state + 67u) != r_u8(state + 68u))
        {
            flags = r_u32(state + 32u);
            if (!(flags & 0x08000000u))
                w_u32(state + 32u, flags | 0x200000u);
        }
    }
    mode = r_u8(state + 72u);
    if (mode == 1)
    {
        if (active)
        {
            sub_80059FCC(a1, 2, 0, 1);
            if (r_u8(state + 67u) != r_u8(state + 68u))
            {
                flags = r_u32(state + 32u);
                if (!(flags & 0x08000000u))
                    w_u32(state + 32u, flags | 0x200000u);
            }
        }
        else
        {
            uint32 count = (uint32)r_u16(state + 52u) - 1u;
            w_u16(state + 52u, (uint16)count);
            if ((sint32)(count << 16) <= 0 && !(initial_flags & 0x400u))
            {
                sub_80059F4C(actor);
                if (initial_flags & 0x4000u)
                {
                    sub_80059FCC(a1, 2, 1, 0);
                    w_u32(state + 32u, r_u32(state + 32u) & 0xFFFFBFFFu);
                }
            }
        }
        mode = r_u8(state + 72u);
    }
    if (mode == 2)
    {
        if (r_u32(state + 32u) & 0x20000000u)
        {
            uint32 current_state = r_u32(actor + 28u);
            flags = r_u32(current_state + 32u);
            if (flags & 0x80000u)
            {
                uint32 control = r_u32(r_u32(actor + 20u) + 212u);
                if (r_s16(0x80116A22u) < (sint32)(control & 0xFFFF3FFFu) || (control & 0x8000u))
                {
                    w_u32(current_state + 32u, flags & 0xFFF7FFFFu);
                    w_u8(state + 65u, 0);
                    sub_80059108(a1);
                    w_u8(state + 65u, 127);
                    w_u8(state + 76u, 0);
                }
            }
        }
        else if (r_u32(r_u32(actor + 20u) + 4u) & 8u)
        {
            uint32 count = (uint32)r_u16(state + 52u) - 1u;
            w_u16(state + 52u, (uint16)count);
            if ((sint32)(count << 16) <= 0 && !(initial_flags & 0x400u))
                sub_80059FCC(a1, 1, 0, 0);
        }
        else if (active && (r_u8(r_u32(actor + 8u) + 8u) & 0x40u))
            sub_8005AD04(a1, 1);
        if (!(initial_flags & 0x8000u))
        {
            /* preserve the unused original a1 load */
            r_s16(r_u32(actor + 20u) + 88u);
            sub_8005AE20(a1);
        }
    }
    result = r_u8(state + 84u);
    w_u16(state + 54u, 0);
    if (result)
        return (sint32)result;
    w_u32(state + 32u, r_u32(state + 32u) & 0xFFFBFFFFu);
    if (initial_flags & 0x40000000u)
    {
        uint32 distance;
        if (!r_u8(state + 72u))
            sub_80059FCC(a1, 2, 0, 1);
        sf_spatial_distance_guest_native(0x8011E650u, 0x8011E660u, &distance);
        if ((sint32)distance < 512)
        {
            w_u8(state + 84u, 40);
            w_u32(state + 32u, r_u32(state + 32u) | 0x40000u);
        }
    }
    flags = r_u32(state + 32u);
    result = (flags & 0xBFFFFFFFu) & 0x40000u;
    w_u32(state + 32u, flags & 0xBFFFFFFFu);
    if (result)
        return (sint32)result;
    mode = r_u8(state + 72u);
    result = flags & 0x400u;
    if (!mode)
        return (sint32)result;
    /* preserve return values from branch delay slots */
    if (result)
        return (sint32)(initial_flags & 0x800u);
    result = initial_flags & 0x800u;
    if (result)
        return 0x08000000;
    result = flags & 0x08000000u;
    if (result)
        return (sint32)result;
    mode = r_u8(0x8011691Cu);
    result = initial_flags & 0x100u;
    if (mode || !result)
        return (sint32)result;
    identity = r_s16(actor + 2u);
    row = r_u32(0x80115CCCu) + 76u * (uint32)identity;
    if (!r_u8(row + 36u))
    {
        uint32 kind = r_u32(row + 36u) & 0x3000u;
        if (kind != 0x1000u && kind != 0x2000u)
            return 0x2000;
    }
    side = r_u8(state + 71u);
    if (side < 51u || r_u8(state + 75u) == 1)
        return 1;
    if (r_s16(r_u32(actor + 20u) + 88u) < 80 && (r_u32(state + 32u) & 0x2000u))
    {
        result = (100u - side) << 5;
        if (r_s16(state + 44u) >= (sint32)result)
            return (sint32)result;
    }
    player = r_u32(0x80116AB0u);
    row = r_u32(0x80115CCCu) + 76u * player;
    result = (uint32)r_s16(r_u32(r_u32(row + 52u) + 24u) + 8u);
    if ((sint32)result > 0)
    {
        if (!(r_u32(state + 32u) & 0x40000u) && (r_u32(r_u32(actor + 16u)) & 8u) && !r_u32(r_u32(actor + 28u) + 60u))
        {
            sub_80028F3C(r_s16(actor + 2u), 76);
            w_u32(state + 60u, 76);
        }
        w_u8(state + 84u, 40);
        result = r_u32(state + 32u) | 0x40000u;
        w_u32(state + 32u, result);
    }
    return (sint32)result;
}

static uint32 sf_event_80091D08_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 owner, table, actor, definition, kind, flags, state, result, player, sender;
    uint32 model, other, node, position[3], callback, is_player, enabled, output, second;
    sint16 identity, type, sibling, health;
    owner = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * owner + 52);
    identity = r_s16(actor + 2);
    type = 666;
    if (identity != 666)
    {
        definition = r_u32(table + 76 * (uint32)identity);
        type = r_s16(r_u32(0x80116B98) + 20 * definition);
    }
    kind = (local_event ? local_event->kind : r_u16(event));
    if (kind < 2 || kind > 42)
        return (kind - 2) << 2;
    switch (kind)
    {
        case 2:
            return sub_80150E9C(actor, type);
        case 5:
            flags = r_u8(actor);
            w_u8(actor, flags & 0xBF);
            if (type != 46)
            {
                if (flags & 0x20)
                    return 0x20;
                return sub_8003CE88();
            }
            sub_80073DF8(actor);
            sub_80073DD8(actor);
            result = r_u8(actor + 1) & 0x80;
            if (result)
                return result;
            state = r_u32(actor + 24);
            health = r_s16(state + 8);
            if (health <= 0)
                return (uint32)health;
            return sub_8003CE88();
        case 6:
            flags = r_u8(actor) | 0x40;
            w_u8(actor, flags);
            if (type != 46)
            {
                if (flags & 0x20)
                    return 0x20;
                return sub_8003CDCC(r_s16(actor + 2));
            }
            sub_80073CD8(actor, 1, 0, 0);
            sub_80073D88(actor, 1, 0, 1, 0);
            result = r_u8(actor + 1) & 0x80;
            if (result)
                return result;
            state = r_u32(actor + 24);
            health = r_s16(state + 8);
            if (health <= 0)
                return (uint32)health;
            return sub_8003CDCC(r_s16(actor + 2));
        case 13:
            result = r_u8(actor + 1) & 0x80;
            if (result)
                return result;
            state = r_u32(actor + 24);
            health = r_s16(state + 8);
            if (health > 0 || type != 46)
                return 46;
            return sub_80091C14(actor);
        case 18:
            if (r_u8(actor) & 0x20)
                return 0x20;
            state = r_u32(actor + 24);
            health = r_s16(state + 8);
            if (health <= 0)
                return (uint32)health;
            sub_8008C358(r_s16(actor + 2), 0);
            identity = r_s16(actor + 2);
            player = r_u32(0x80116AB0);
            return sub_80015364(36, 4, identity, player, 0, 0, 0, 0);
        case 19:
            if (r_u8(actor) & 0x20)
                return 0x20;
            sub_8008C464(r_s16(actor + 2));
            identity = r_s16(actor + 2);
            player = r_u32(0x80116AB0);
            return sub_80015364(25, 3, identity, player, 0, 0, 0, 0);
        case 20:
            if (type != 46)
                goto ACTION_EVENT;
            result = r_u8(actor + 1) & 0x80;
            if (result)
                return result;
            identity = r_s16(actor + 2);
            table = r_u32(0x80115CCC);
            sibling = r_s16(table + 76 * (uint32)identity + 48);
            if (sibling == -1)
                return (uint32)sibling << 2;
            other = r_u32(table + 76 * (uint32)sibling + 52);
            w_u8(other + 35, r_u8(other + 35) & 0xFE);
            return sub_8005FD04(sibling);
        case 36:
        case 39:
        ACTION_EVENT:
            sender = (local_event ? (uint32)local_event->subject : r_u32(event + 4));
            player = r_u32(0x80116AB0);
            is_player = sender == player;
            if (is_player)
                enabled = ((r_u8(actor) >> 5) ^ 1) & 1;
            else
                enabled = (r_u8(actor + 1) >> 7) ^ 1;
            if (!enabled)
                return is_player;
            if (is_player)
            {
                w_u8(actor, r_u8(actor) | 0x20);
                sub_8002C378(actor);
                sub_8008CA44(r_s16(actor + 2));
                if (type != 46)
                    sub_8003CE88();
            }
            else
            {
                flags = r_u8(actor + 1) | 0x80;
                second = r_u8(actor + 35) | 8;
                w_u8(actor + 1, flags);
                w_u8(actor + 35, second);
                sub_8002C378(actor);
                sub_800669B4((local_event ? (uint32)local_event->subject : r_u32(event + 4)));
                sub_8003CE88();
                model = r_u32(actor + 8);
                if (r_u8(model + 10) & 8)
                    sub_800D8F60(model);
            }
            node = r_u32(r_u32(actor + 8) + 12);
            position[0] = r_u32(node + 20);
            node = r_u32(r_u32(actor + 8) + 12);
            position[1] = r_u32(node + 24);
            node = r_u32(r_u32(actor + 8) + 12);
            position[2] = r_u32(node + 28);
            position[1] = 0 - position[1];
            sf_sound_play_position_native(1, 20, 0, position);
            state = r_u32(actor + 24);
            health = r_s16(state + 8);
            if (health <= 0)
                return (uint32)health;
            callback = r_u32(0x801163A0);
            if (callback)
            {
                uint32 args[2];
                args[0] = r_s16(actor + 2);
                args[1] = (local_event ? (sint16)(uint16)(uint32)local_event->subject : r_s16(event + 4));
                return sf_draft_call(callback, 2, args);
            }
            return 0;
        case 41:
            flags = (r_u8(actor + 35) >> 1) & 1;
            output = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            w_u32(output, flags);
            second = r_u8(actor + 1);
            flags = r_u8(actor);
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            result = flags | (second << 8);
            w_u16(output, result);
            return result;
        case 42:
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            w_u8(actor, (restore ? sf_event_restore_read_native(restore, 0, 1) : r_u8(output)));
            output = (local_event ? (uint32)local_event->payload[1] : r_u32(event + 16));
            flags = (restore ? sf_event_restore_read_native(restore, 1, 1) : r_u8(output + 1));
            w_u8(actor + 1, flags);
            if (!(flags & 0x80))
                return 0;
            flags = r_u8(actor + 35);
            second = r_u8(actor + 1) & 0x80;
            result = flags | 2;
            w_u8(actor + 35, result);
            if (!second)
                return result;
            model = r_u32(actor + 8);
            result = r_u8(model + 10) & 8;
            if (result)
                return sub_800D8F60(model);
            return result;
        default:
            return 0x8009229C;
    }
}

uint32 sub_80091D08(uint32 event)
{
    FUNCTION_MARKER(0x80091D08, "SCUS_942.40");
    return sf_event_80091D08_values(event, NULL, NULL);
}

uint32 sf_event_80091D08_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_80091D08_values(0, event, restore);
}

static uint32 sf_38e1c_angle_offset(uint32 angle, uint32 velocity)
{
    if ((sint32)velocity < 0)
        return angle - (uint32)((sint32)(0u - velocity) >> 12);
    return angle + (velocity >> 12);
}

static uint32 sf_player_turn_direction_values(uint32 output, uint32 *native_output)
{
    uint32 player, table, actor, body, driver, source, words[4], index;
    uint32 velocity[4], orientation[4], delta[4], kind, mode, value, total;
    sint32 heading, target_x, target_z, factor, applied, remaining, magnitude;
    sint32 adjustment;
    SVECTOR angles;
    MATRIX matrix;
    player = r_u32(0x801169D4u);
    table = r_u32(0x80115CCCu);
    actor = r_u32(table + 76u * player + 52u);
    if (actor == 0u)
        return table;
    body = r_u32(actor + 12u);
    if (body == 0u)
        return 0u;
    driver = r_u32(body + 408u);
    if (driver == 0u)
        return 0u;
    if (r_u32(driver + 44u) != 0u || r_u32(driver + 48u) != 0u || r_u32(driver + 52u) != 0u)
        source = driver + 44u;
    else
        source = driver + 24u;
    for (index = 0u; index < 4u; ++index)
        words[index] = r_u32(source + 4u * index);
    for (index = 0u; index < 4u; ++index)
    {
        if (native_output)
            native_output[index] = words[index];
        else
            w_u32(output + 4u * index, words[index]);
    }
    value = r_u32(r_u32(actor + 16u));
    w_u32(driver + 4u, (value & 0x0C000000u) != 0u ? 3072u : 1024u);
    w_u32(driver, 3072u);
    w_u32(driver + 4u, 3072u);
    w_u32(driver, 3072u);
    w_u32(driver + 4u, 3072u);
    body = r_u32(actor + 12u);
    for (index = 0u; index < 4u; ++index)
        velocity[index] = r_u32(body + 160u + 4u * index);
    body = r_u32(actor + 12u);
    for (index = 0u; index < 4u; ++index)
        orientation[index] = r_u32(body + 128u + 4u * index);
    for (index = 0u; index < 3u; ++index)
        orientation[index] = sf_38e1c_angle_offset(orientation[index], velocity[index]);
    angles.vx = (sint16)(uint16)(0u - orientation[0]);
    angles.vy = (sint16)(uint16)orientation[1];
    angles.vz = (sint16)(uint16)(0u - orientation[2]);
    /* the SDK reads six angle bytes; its matrix output is only used locally */
    RotMatrixYXZ(&angles, &matrix);
    for (index = 0u; index < 4u; ++index)
        delta[index] = r_u32(0x80011450u + 4u * index);
    if ((native_output ? native_output[0] : r_u32(output)) != 0u || (native_output ? native_output[1] : r_u32(output + 4u)) != 0u || (native_output ? native_output[2] : r_u32(output + 8u)) != 0u)
    {
        target_x = (native_output ? (sint32)native_output[0] : r_s32(output));
        target_z = (native_output ? (sint32)native_output[2] : r_s32(output + 8u));
        heading = ratan2(target_x, target_z);
        mode = r_u32(driver + 60u);
        if (mode == 5u || mode - 8u < 2u || mode == 6u)
            factor = r_s32(driver);
        else
            factor = r_s32(driver + 4u);
        sf_angle_step_native((sint32)orientation[1], heading, factor, 1u, &applied, &remaining);
        total = (uint32)applied + (uint32)remaining;
        magnitude = (sint32)total;
        if (magnitude < 0)
            magnitude = (sint32)(0u - total);
        kind = r_u8(r_u32(actor + 16u) + 8u);
        if (kind == 9u)
        {
            if (magnitude >= 1935)
                applied = 0;
        }
        else if (magnitude >= 1935 && r_u32(0x8010BCA0u) - 2u < 2u)
        {
            mode = r_u32(0x8010BB54u);
            if ((mode == 1u && (sint32)total < 0) || (mode == 2u && (sint32)total > 0))
                applied = (sint32)(0u - (uint32)applied);
        }
        body = r_u32(actor + 12u);
        source = r_u32(body + 408u);
        value = (uint32)applied << 12;
        mode = r_u32(source + 60u);
        if (mode == 5u || mode - 8u < 2u)
            adjustment = (sint32)(2u * (5u * value + 3u * velocity[1])) / 22;
        else if ((uint8)sub_8001C960(0) == 0u)
            adjustment = (sint32)(8u * velocity[1] + 4u * value) / 32;
        else if (r_u32(0x8010BCA0u) != 0u)
            adjustment = (sint32)(8u * velocity[1] + 4u * value) / 28;
        else
            adjustment = (sint32)(8u * velocity[1] + 4u * value) / 20;
        delta[1] = (uint32)adjustment;
        for (index = 0u; index < 3u; ++index)
        {
            body = r_u32(actor + 12u);
            value = r_u32(body + 240u + 4u * index);
            w_u32(body + 240u + 4u * index, value + delta[index]);
        }
    }
    if (r_u32(driver + 44u) != 0u || r_u32(driver + 48u) != 0u || r_u32(driver + 52u) != 0u)
        source = driver + 44u;
    else
        source = driver + 24u;
    for (index = 0u; index < 4u; ++index)
        words[index] = r_u32(source + 4u * index);
    for (index = 0u; index < 4u; ++index)
    {
        if (native_output)
            native_output[index] = words[index];
        else
            w_u32(output + 4u * index, words[index]);
    }
    return words[0];
}

uint32 sub_80038E1C(uint32 output)
{
    FUNCTION_MARKER(0x80038E1Cu, "SCUS_942.40");
    return sf_player_turn_direction_values(output, NULL);
}

uint32 sf_player_turn_direction_native(uint32 output[4])
{
    return sf_player_turn_direction_values(0, output);
}
