#include "psx_stream.h"
#include "game_draft.h"
#include "batch.h"
#include "../../xport/src/psx_stream.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

sint32 sub_80039718(uint32 archive, uint32 name, uint32 output)
{
    FUNCTION_MARKER(0x80039718u, "SCUS_942.40");
    if (sub_800DFD64(archive, name, output) != 0)
        return 0;
    return sub_800DDD24(output) == 0;
}

static uint32 sf_texture_find_values(uint32 archive, uint32 data, uint32 name, SF_TEXTURE_RESOURCE *output)
{
    if (!output)
        abort();
    if (data ? sf_archive_find_data_native(data, name, &output->data) : sf_archive_find_native(archive, name, &output->data))
        return 0;
    return sf_texture_decode_native(output->data, output) == 0;
}

uint32 sf_texture_find_native(uint32 archive, uint32 name, SF_TEXTURE_RESOURCE *output)
{
    return sf_texture_find_values(archive, 0, name, output);
}

uint32 sf_texture_find_data_native(uint32 data, uint32 name, SF_TEXTURE_RESOURCE *output)
{
    return sf_texture_find_values(0, data, name, output);
}

sint32 sf_texture_find_data_guest(uint32 data, uint32 name, uint32 output)
{
    uint32 entry;
    if (sf_archive_find_data_native(data, name, output ? &entry : NULL))
        return 0;
    w_u32(output, entry);
    return sub_800DDD24(output) == 0;
}

static sint32 sf_contact_response_values(uint32 contact, SF_NATIVE_CONTACT *native_query)
{
    if (native_query)
        sf_contact_plane_native(native_query);
    else
        sub_80096708(contact);
    uint8 valid = (native_query ? native_query->valid : r_u8(contact + 56));
    if (!valid)
        return valid;
    uint32 polygon = (native_query ? native_query->polygon : r_u32(contact + 36));
    sint32 radius = (native_query ? native_query->projection_radius : r_s32(contact + 48));
    valid = native_query ? sf_collision_polygon_point_native(native_query->intersection, polygon, radius) : sub_80095464(contact + 68, polygon, radius);
    {
        if (native_query)
            native_query->valid = valid;
        else
            w_u8(contact + 56, valid);
    }
    if (valid)
        return native_query ? sf_contact_finish_native(native_query) : sub_800950C4(contact);
    return valid;
}

sint32 sub_80096A30(uint32 contact)
{
    FUNCTION_MARKER(0x80096A30, "SCUS_942.40");
    return sf_contact_response_values(contact, NULL);
}

uint8 sf_contact_response_native(const uint32 center[3], sint32 radius, const uint32 velocity[3], uint32 polygon, sint32 motion_limit, sint32 tolerance, sint32 projection_radius, sint32 separation_limit, sint32 *distance, uint32 response[3], uint32 residual[3])
{
    SF_NATIVE_CONTACT query;
    uint32 axis;
    query.center = center;
    query.velocity = velocity;
    query.radius = radius;
    query.polygon = polygon;
    query.motion_limit = motion_limit;
    query.tolerance = tolerance;
    query.projection_radius = projection_radius;
    query.separation_limit = separation_limit;
    sf_contact_response_values(0, &query);
    if (query.valid)
    {
        *distance = (sint32)query.distance;
        for (axis = 0; axis < 3; ++axis)
            response[axis] = query.response[axis];
        for (axis = 0; axis < 3; ++axis)
            residual[axis] = query.residual[axis];
    }
    return query.valid;
}

uint8 sf_contact_query_native(const uint32 center[3], sint32 radius, const uint32 velocity[3], uint32 polygon, sint32 motion_limit, sint32 tolerance, sint32 projection_radius, sint32 separation_limit, uint32 correction[3])
{
    SF_NATIVE_CONTACT query;
    query.center = center;
    query.velocity = velocity;
    query.radius = radius;
    query.polygon = polygon;
    query.motion_limit = motion_limit;
    query.tolerance = tolerance;
    query.projection_radius = projection_radius;
    query.separation_limit = separation_limit;
    sf_contact_response_values(0, &query);
    if (query.valid)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
            correction[axis] = query.correction[axis];
    }
    return query.valid;
}

sint32 sub_80018C0C(sint32 mode, sint32 source, sint32 related, sint32 format, sint32 output)
{
    FUNCTION_MARKER(0x80018C0Cu, "SCUS_942.40");
    if (mode == 0)
        return (uint8)sub_80018CFC((uint32)source, related, (uint32)format, (uint32)output);
    if (mode == 1)
        return (uint8)sub_80018D68((uint32)source, (uint32)related, (uint32)format, output);
    return 0;
}

sint32 sub_8006590C(sint32 actor)
{
    uint32 index = 0u, cursor = 0x8012F120u;
    sint32 slot = -1, actor_id;
    FUNCTION_MARKER(0x8006590Cu, "SCUS_942.40");
    for (;;)
    {
        if (r_s32(cursor) < 0)
        {
            slot = (sint32)index;
            break;
        }
        ++index;
        cursor += 4u;
        if (index >= 6u)
            break;
    }
    actor_id = r_s16((uint32)actor + 2u);
    w_u32(0x8012F120u + ((uint32)slot << 2), (uint32)actor_id);
    return sub_800654F4(actor, slot);
}

sint32 sub_80081DBC(uint32 element)
{
    uint32 primary, secondary;
    FUNCTION_MARKER(0x80081DBCu, "SCUS_942.40");
    primary = r_u32(r_u32(0x80115D84u));
    secondary = r_u32(0x8013C730u);
    sub_800C818C((sint32)primary, (sint32)element);
    if (r_u32(0x80115E80u) == 2u)
        return sub_800C818C((sint32)secondary, (sint32)element);
    return 2;
}

sint32 sub_800349F8(void)
{
    uint32 index, source, destination, first, second, third, fourth;
    FUNCTION_MARKER(0x800349F8u, "SCUS_942.40");
    for (index = 0u; index < 16u; ++index)
    {
        source = 0x80128E90u + 24u * index;
        destination = 0x80129910u + 24u * index;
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
    return 0;
}

sint32 sub_8006AF74(uint32 filename)
{
    CdlFILE file;
    FUNCTION_MARKER(0x8006AF74, "SCUS_942.40");
    if (sf_find_data_file_native(filename, &file))
        return CdPosToInt(&file.pos);
    sf_print_one_guest_string(0x80012144, filename);
    return 0;
}

sint32 sub_800826C0(void)
{
    uint32 head;
    FUNCTION_MARKER(0x800826C0, "SCUS_942.40");
    if (r_u8(0x801160A0))
        return 0;
    head = r_u32(r_u32(0x80115C78) ? 0x80116B3C : 0x80116A08);
    if (head)
        return 0;
    sub_80082DE0();
    return 1;
}

sint32 sub_80073CD8(sint32 object, sint8 category, sint32 context, sint8 option)
{
    uint32 request[5];
    uint8 *fields = (uint8 *)request;
    FUNCTION_MARKER(0x80073CD8, "SCUS_942.40");
    fields[9] = 0; /* sf-actor-list-request-private-bytes repair */
    fields[10] = 0;
    fields[11] = 0;
    request[0] = (uint32)object;
    fields[5] = (uint8)category;
    fields[4] = 2;
    fields[6] = 2 * ((uint8)option != 0);
    fields[7] = 0;
    request[3] = (uint32)context;
    fields[8] = 0;
    request[4] = 0;
    sf_actor_list_request_native(request, 0x80128E7C);
    return 1;
}

sint32 sub_80073D30(sint32 object, sint8 category, sint32 context, sint8 option)
{
    uint32 request[5];
    uint8 *fields = (uint8 *)request;
    FUNCTION_MARKER(0x80073D30, "SCUS_942.40");
    fields[9] = 0; /* sf-actor-list-request-private-bytes repair */
    fields[10] = 0;
    fields[11] = 0;
    request[0] = (uint32)object;
    fields[5] = (uint8)category;
    fields[4] = 2;
    fields[6] = 2 * ((uint8)option != 0);
    fields[7] = 0;
    request[3] = (uint32)context;
    fields[8] = 0;
    request[4] = 0;
    sf_actor_list_request_native(request, 0x80128E80);
    return 1;
}

void sub_800D5624(uint32 scratch, sint16 output[4], uint32 *descriptor, uint32 *fourth_vertex)
{
    uint32 flags, first, second, offsets[4], fourth;
    sint16 depths[4];
    FUNCTION_MARKER(0x800D5624, "SCUS_942.40");
    flags = r_u32(scratch + 0x3B0);
    first = r_u32(scratch + 0x3B4);
    second = r_u32(scratch + 0x3B8);
    offsets[0] = (first >> 22) & 0x3FC;
    offsets[1] = (second >> 14) & 0x3FC;
    offsets[2] = (second >> 22) & 0x3FC;
    offsets[3] = (second << 2) & 0x3FC;
    fourth = scratch + offsets[3];
    depths[0] = r_s16(scratch + offsets[0] + 4);
    depths[1] = r_s16(scratch + offsets[1] + 4);
    depths[2] = r_s16(scratch + offsets[2] + 4);
    depths[3] = 0;
    if ((sint32)flags < 0)
        depths[3] = r_s16(fourth + 4);
    output[0] = depths[0];
    output[1] = depths[1];
    output[2] = depths[2];
    output[3] = depths[3];
    *descriptor = flags;
    *fourth_vertex = fourth;
}

sint32 sub_8003566C(uint32 actor)
{
    sint32 identity;
    uint32 player, state;
    FUNCTION_MARKER(0x8003566Cu, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    player = r_u32(0x801169D4u);
    if ((uint32)identity != player)
        return 0;
    state = r_u32(actor + 16u);
    if (r_u8(state + 8u) != 1u)
        return 0;
    return (uint8)sub_80035638(actor) != 0u;
}

uint32 sf_controller_record_native(uint32 *output, uint32 port)
{
    if (port >= 8u)
    {
        sub_800DDC34(1, 0u, 0x800138DCu, 692);
        return 1u;
    }
    *output = 0x80122478u + 60u * port;
    return 0u;
}

uint32 sub_800D84E8(uint32 *output, uint32 port)
{
    FUNCTION_MARKER(0x800D84E8, "SCUS_942.40");
    return sf_controller_record_native(output, port);
}

static sint32 sf_animation_insert_values(sint32 node_address, sint32 ordinal, uint32 head_address, uint32 *native_head)
{
    uint32 node = (uint32)node_address;
    uint32 previous = 0u;
    uint32 current;
    uint32 index = 0u;
    current = native_head ? *native_head : r_u32(head_address);
    while (current != 0u)
    {
        if ((sint32)index >= ordinal && ordinal >= 0)
            break;
        previous = current;
        current = r_u32(current + 372u);
        ++index;
    }
    if (previous != 0u)
        w_u32(previous + 372u, node);
    else if (native_head)
        *native_head = node;
    else
        w_u32(head_address, node);
    w_u32(node + 372u, current);
    return 1;
}

sint32 sub_8006E54C(sint32 node_address, sint32 ordinal, uint32 head_address)
{
    FUNCTION_MARKER(0x8006E54Cu, "SCUS_942.40");
    return sf_animation_insert_values(node_address, ordinal, head_address, NULL);
}

sint32 sf_animation_insert_native(uint32 node, sint32 ordinal, uint32 *head)
{
    return sf_animation_insert_values((sint32)node, ordinal, 0, head);
}

static sint32 sf_contact_magnitude_values(sint32 a1, uint32 a2, sint32 *native_magnitude)
{
    uint32 descriptor = (uint32)a1;
    sint32 length;
    sint32 value;
    sf_vector_length_guest_native(descriptor + 0x68u, &length);
    value = sub_800C6D4C(r_s32(descriptor + 0x84u), length);
    {
        if (native_magnitude)
            *native_magnitude = value;
        else
            w_u32(a2, (uint32)value);
    }
    return 1;
}

sint32 sub_80073190(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x80073190u, "SCUS_942.40");
    return sf_contact_magnitude_values(a1, a2, NULL);
}

sint32 sf_contact_magnitude_native(uint32 descriptor, sint32 *magnitude)
{
    return sf_contact_magnitude_values((sint32)descriptor, 0, magnitude);
}

sint32 sub_800195D8(uint32 owner, uint32 output)
{
    uint32 value, displacement;
    FUNCTION_MARKER(0x800195D8u, "SCUS_942.40");
    value = r_u32(output + 8u);
    displacement = r_u32(owner + 60u);
    w_u32(output + 8u, value + displacement);
    value = r_u32(output + 12u);
    displacement = r_u32(owner + 64u);
    w_u32(output + 12u, value + displacement);
    value = r_u32(output + 16u);
    displacement = r_u32(owner + 68u);
    w_u32(output + 16u, value + displacement);
    return (uint8)sub_800191F0(owner, (sint32)output);
}

static sint32 sf_text_packet_count_values(uint32 text, const char *native_text)
{
    uint32 value = (native_text ? (uint8)native_text[text] : r_u8(text));
    uint32 count = 0;
    while (value)
    {
        if (value != 32 && value - 9 >= 2 && value != 13)
            ++count;
        ++text;
        value = (native_text ? (uint8)native_text[text] : r_u8(text));
    }
    return (sint32)count;
}

sint32 sub_80085024(uint32 text)
{
    FUNCTION_MARKER(0x80085024, "SCUS_942.40");
    return sf_text_packet_count_values(text, NULL);
}

uint32 sf_text_packet_count_native(const char *text)
{
    return (uint32)sf_text_packet_count_values(0, text);
}

sint32 sub_8006CF68(sint32 desired)
{
    sint32 current;
    FUNCTION_MARKER(0x8006CF68u, "SCUS_942.40");
    current = (uint8)sub_800C5D28();
    if (desired < current)
        current -= 5;
    if (current < desired)
        current = desired;
    return sub_800C5D04((uint8)current);
}

sint32 sub_80022940(sint32 a1)
{
    FUNCTION_MARKER(0x80022940u, "SCUS_942.40");
    sint32 identity = r_s16((uint32)a1 + 2u);
    uint32 auxiliary;
    uint32 vertices = 0u;
    if ((uint8)sf_path_record_native(identity, &auxiliary, &vertices) != 1u)
    {
        sub_800DDC34(1, 0, 0x8001026Cu, 284);
        /* authorized repair: the diagnostic callback may return */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 80022940: path lookup did not produce its result\n"));
        abort();
    }
    return (sint32)auxiliary;
}

void sub_800828A4(uint32 a1)
{
    FUNCTION_MARKER(0x800828A4u, "SCUS_942.40");
    uint32 node = r_u32(a1);
    while (node != 0u)
    {
        uint32 next = r_u32(node + 8u);
        sub_800DE6E0(a1, node);
        node = next;
    }
}

static sint32 sf_texture_pair_values(uint32 archive, uint32 data)
{
    uint32 name;
    name = r_u32(0x80115EF4u);
    if (data)
        sf_texture_find_data_guest(data, name, 0x8011AAD0u);
    else
        sub_80039718(archive, name, 0x8011AAD0u);
    name = r_u32(0x80115EF8u);
    return data ? sf_texture_find_data_guest(data, name, 0x8011AAFCu) : sub_80039718(archive, name, 0x8011AAFCu);
}

sint32 sub_80039FDC(uint32 archive)
{
    FUNCTION_MARKER(0x80039FDCu, "SCUS_942.40");
    return sf_texture_pair_values(archive, 0);
}

sint32 sf_texture_pair_data_native(uint32 archive_data)
{
    return sf_texture_pair_values(0, archive_data);
}

sint32 sub_8001987C(sint32 mode, uint32 source, sint8 writable, uint32 output)
{
    uint32 value;
    FUNCTION_MARKER(0x8001987Cu, "SCUS_942.40");
    if (mode == 0)
    {
        value = r_u32(source);
        w_u32(output + 4u, source);
        w_u32(output, value);
        return 1;
    }
    if (mode != 1 || writable != 1)
        return 0;
    value = r_u32(output);
    w_u32(source, value);
    return 1;
}

uint32 sub_800FE4A4(uint32 source, uint32 bytes)
{
    uint32 count = bytes > 0x7EFF0u ? 0x7EFF0u : bytes;
    FUNCTION_MARKER(0x800FE4A4u, "SCUS_942.40");
    sub_800F1FF8(source, count);
    if (r_u32(0x80115130u) == 0u)
        w_u32(0x8011512Cu, 0u);
    return count;
}

sint32 sub_8007EC08(uint32 actor, uint8 active, uint8 mode)
{
    FUNCTION_MARKER(0x8007EC08u, "SCUS_942.40");
    sint32 index = sf_aim_record_admit_native(actor, &mode);
    uint32 offset;
    if (index < 0)
        return (sint32)(2u * (uint32)index);
    offset = 96u * (uint32)index;
    w_u8(0x8011F359u + offset, active);
    return (sint32)offset;
}

uint32 sub_800CB764(uint32 object)
{
    FUNCTION_MARKER(0x800CB764, "SCUS_942.40");
    uint32 animation = r_u32(object + 12);
    uint32 marker = r_u32(animation - 4);
    if ((marker & 0xFFFF) != 0xEFEF)
        return 0;
    uint32 offset = ((marker >> 8) & 0xFF00) + (marker >> 24);
    uint32 header = animation - offset;
    if (r_u8(header) == 0xEA)
        return header + 4;
    return 0;
}

static sint32 sf_file_length_core_native(uint32 descriptor, uint32 output, uint32 *native_output)
{
    sint32 end_sector;
    uint32 size;
    if (!descriptor || (!output && !native_output))
        return 1;
    end_sector = r_s32(descriptor + 8);
    size = r_u32(descriptor + 4);
    if (end_sector >= 0)
        size = (size + 2047) & 0xFFFFF800;
    if (native_output)
        *native_output = size;
    else
        w_u32(output, size);
    return 0;
}

sint32 sub_800DF148(uint32 descriptor, uint32 output)
{
    FUNCTION_MARKER(0x800DF148, "SCUS_942.40");
    return sf_file_length_core_native(descriptor, output, NULL);
}

sint32 sf_file_length_native(uint32 descriptor, uint32 *output)
{
    return sf_file_length_core_native(descriptor, 0, output);
}

static sint32 sf_effect_inward_velocity_values(uint32 a1, const uint32 *velocity, sint32 a2, sint32 a3)
{
    uint32 half = (uint32)(a2 >> 1u);
    uint32 value = (velocity ? velocity[0] : r_u32(a1));
    uint32 result;
    w_u32(0x8011CE78u, 0u - value - half);
    value = (velocity ? velocity[1] : r_u32(a1 + 4u));
    w_u32(0x8011CE7Cu, 0u - value - half);
    value = (velocity ? velocity[2] : r_u32(a1 + 8u));
    w_u32(0x80116724u, (uint32)(a2 >> 8u));
    w_u32(0x80116728u, (uint32)a3);
    result = 0u - value - half;
    w_u32(0x8011CE80u, result);
    return (sint32)result;
}

sint32 sub_8004C758(uint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x8004C758u, "SCUS_942.40");
    return sf_effect_inward_velocity_values(a1, NULL, a2, a3);
}

void sf_effect_inward_velocity_native(const sint32 velocity[3], sint32 spread, sint32 mode)
{
    sf_effect_inward_velocity_values(0, (const uint32 *)velocity, spread, mode);
}

sint32 sub_800C7B68(uint32 owner, uint32 object)
{
    FUNCTION_MARKER(0x800C7B68, "SCUS_942.40");
    if (object)
    {
        uint32 node = r_u32(object + 40);
        if (node)
        {
            sub_800DE6E0(owner + 144, node);
            w_u32(object + 40, 0);
        }
    }
    return 0;
}

sint32 sub_800C7BB0(uint32 owner, uint32 object)
{
    FUNCTION_MARKER(0x800C7BB0, "SCUS_942.40");
    if (r_s32(owner + 20) > 0)
        w_u32(object, 0);
    else
    {
        uint32 node = sub_800DE5E0(owner + 152, object);
        w_u32(object, node);
    }
    return 0;
}

uint32 sub_800C2FA8(sint32 identity)
{
    FUNCTION_MARKER(0x800C2FA8, "SCUS_942.40");
    uint32 slot = 0x8012FF98;
    while (r_u32(slot))
    {
        uint32 resource = r_u32(slot);
        if (r_s32(resource) == identity)
            return resource;
        slot += 4;
    }
    return 0;
}

sint32 sub_800CAD98(uint32 view, sint32 angle)
{
    FUNCTION_MARKER(0x800CAD98, "SCUS_942.40");
    sint32 scale;
    sint32 result = sf_projection_scale_native(angle, &scale);
    if (!result)
        w_u16(view + 4, scale);
    return result;
}

static sint32 sf_trigger_prefilter_values(sint32 a1, sint32 a2, uint32 a3, uint8 *native_output)
{
    uint32 object = r_u32((uint32)a1);
    uint32 bounds = r_u32(object + 16u);
    uint32 record = r_u32(bounds + 32u);
    sint16 index;
    uint8 active;
    if (record == 0xFFFFFFFFu)
        if (native_output)
            *native_output = 0u;
        else
            w_u8(a3, 0u);
    else
    {
        index = r_s16(record + 2u);
        active = r_u8(0x8012C7D8u + (uint32)(sint32)index);
        if (native_output)
            *native_output = active != 0u;
        else
            w_u8(a3, active != 0u);
    }
    return 1;
}

sint32 sub_80074D08(sint32 a1, sint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x80074D08u, "SCUS_942.40");
    return sf_trigger_prefilter_values(a1, a2, a3, NULL);
}

void sf_trigger_prefilter_native(uint32 callback, uint32 group_payload, uint32 query_payload, uint8 *accepted)
{
    if (callback == 0x80074D08u)
    {
        sf_trigger_prefilter_values((sint32)group_payload, (sint32)query_payload, 0, accepted);
        return;
    }
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF: unbound native trigger prefilter %08X\n", callback));
    abort();
}

uint32 sub_800C5ED4(void)
{
    FUNCTION_MARKER(0x800C5ED4, "SCUS_942.40");
    uint32 result = r_u32(0x80116428);
    if (result)
    {
        if (r_u32(0x8011642C))
            sub_800C6058();
        result = sub_800ED5AC(0);
        w_u32(0x80116428, 0);
    }
    return result;
}

sint32 sub_8003559C(uint32 actor)
{
    sint32 identity;
    uint32 player;
    FUNCTION_MARKER(0x8003559Cu, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    player = r_u32(0x801169D4u);
    if ((uint32)identity != player)
        return 0;
    if (r_u32(0x8010BB40u) == 5u)
        return 0;
    return r_u32(0x8010BCA0u) - 2u < 2u;
}

sint32 sub_8001E314(void)
{
    FUNCTION_MARKER(0x8001E314, "SCUS_942.40");
    (void)r_u32(0x800101D0);
    (void)r_u32(0x800101D4);
    (void)r_u32(0x800101D8);
    return r_s32(0x800101DC);
}

uint32 sub_800C2F28(sint32 identity)
{
    FUNCTION_MARKER(0x800C2F28, "SCUS_942.40");
    for (uint32 index = 0; index < 16; ++index)
    {
        uint32 resource = r_u32(0x801311B0 + index * 4);
        if (resource && r_s32(resource + 8) == identity)
            return resource;
    }
    return 0;
}

sint32 sub_800CDAB0(void)
{
    FUNCTION_MARKER(0x800CDAB0, "SCUS_942.40");
    uint32 configuration = r_u32(0x80116458);
    uint32 minimum = configuration & 0xFFFF;
    if (minimum >= 4096)
        return 15000;
    uint32 shift = ((configuration >> 16) - 1) & 31;
    uint32 maximum = minimum + ((4096 - minimum) >> shift);
    return maximum + (maximum >> 3);
}

sint32 sub_8004BE10(sint32 a1)
{
    FUNCTION_MARKER(0x8004BE10u, "SCUS_942.40");
    uint32 actor = (uint32)a1;
    uint32 index = (uint32)(sint32)r_s16(0x801166E8u);
    uint32 table = r_u32(0x80116930u);
    uint32 kind = r_u8(actor + 40u);
    uint32 result, count;
    w_u8(table + index, (uint8)kind);
    index = r_u16(0x801166E8u);
    w_u8(actor + 41u, (uint8)index);
    result = r_u16(0x801166E8u);
    count = r_u16(0x801166F0u);
    result += 1u;
    count += 1u;
    w_u16(0x801166E8u, (uint16)result);
    w_u16(0x801166F0u, (uint16)count);
    return (sint32)result;
}

uint32 sub_800D7AAC(void)
{
    FUNCTION_MARKER(0x800D7AACu, "SCUS_942.40");
    /* card-library initialization is omitted by the native save contract */
    PadInitDirectPSX(0x80122658u, 0x8012267Au);
    PadStartComPSX();
    w_u8(0x8011688Cu, 1u);
    return 0u;
}

uint32 sub_800CB61C(void)
{
    FUNCTION_MARKER(0x800CB61C, "SCUS_942.40");
    uint32 record = 0x8012AE50;
    for (uint32 index = 0; index < 14; ++index)
    {
        if (!r_u32(record))
            return record;
        record += 172;
    }
    return 0;
}

static void sf_target_position_override_values(uint32 position, const uint32 *native_position)
{
    uint32 value;
    if (position != 0u || native_position)
    {
        value = (native_position ? native_position[0] : r_u32(position));
        w_u32(0x8012F138u, value);
        value = (native_position ? native_position[1] : r_u32(position + 4u));
        w_u32(0x8012F13Cu, value);
        value = (native_position ? native_position[2] : r_u32(position + 8u));
        w_u32(0x8012F144u, 1u);
        w_u32(0x8012F140u, value);
    }
    else
        w_u32(0x8012F144u, 0u);
}

void sub_800628C8(uint32 position)
{
    FUNCTION_MARKER(0x800628C8u, "SCUS_942.40");
    sf_target_position_override_values(position, NULL);
}

void sf_target_position_override_native(const uint32 position[3])
{
    sf_target_position_override_values(0, position);
}

sint32 sub_800DBF98(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x800DBF98u, "SCUS_942.40");
    uint32 parent = r_u32((uint32)a1 + 32u);
    uint32 reference = 0u;
    if (parent)
        reference = r_u32(parent + 32u);
    return sub_800DBFD4(a1, (sint32)reference, a2);
}

sint32 sub_800CDA74(uint8 enabled)
{
    FUNCTION_MARKER(0x800CDA74, "SCUS_942.40");
    uint32 flags = r_u16(0x8012D792);
    if (enabled)
        flags |= 4;
    else
        flags &= 0xFFFB;
    w_u16(0x8012D792, flags);
    return flags;
}

sint32 sub_80077FA0(uint32 query)
{
    FUNCTION_MARKER(0x80077FA0u, "SCUS_942.40");
    sub_80077FD8(query, 2u);
    return sub_8007903C(query);
}

void sf_collision_segment_collect_native(uint8 query[292])
{
    sf_collision_objects_native((const uint32 *)query, 2);
    sf_collision_select_native((uint32 *)query);
}

sint32 sub_800CF9E8(uint32 object)
{
    FUNCTION_MARKER(0x800CF9E8, "SCUS_942.40");
    // original sha256: b2fbdb41a11194d3b8139f8a5842363b2f56935066e03204ef07cf98652af215
    uint32 region = sub_800CF98C(object);
    if (!region)
        return 0;
    return r_u32(region) != 0;
}

sint32 sub_800CB580(uint32 view, uint32 colour)
{
    FUNCTION_MARKER(0x800CB580, "SCUS_942.40");
    uint8 component = r_u8(colour);
    w_u8(view + 16, component);
    w_u8(view + 236, component);
    component = r_u8(colour + 1);
    w_u8(view + 17, component);
    w_u8(view + 237, component);
    component = r_u8(colour + 2);
    w_u8(view + 18, component);
    w_u8(view + 238, component);
    return 0;
}

sint32 sub_8006C824(void)
{
    FUNCTION_MARKER(0x8006C824u, "SCUS_942.40");
    w_u32(0x80128DA0u, 0xFFFFFFFFu);
    w_u16(0x80128DA8u, 0xFFFFu);
    w_u16(0x80128DA4u, 0xFFFFu);
    w_u16(0x80128DA6u, 0xFFFFu);
    w_u32(0x80128DACu, 0xFFFFFFFFu);
    w_u16(0x80128DB4u, 0xFFFFu);
    w_u16(0x80128DB0u, 0xFFFFu);
    w_u16(0x80128DB2u, 0xFFFFu);
    return -1;
}

sint32 sub_800D94C8(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800D94C8, "SCUS_942.40");
    uint32 value = r_u32(input);
    w_u32(output, value << 12);
    value = r_u32(input + 4);
    w_u32(output + 4, value << 12);
    value = r_u32(input + 8);
    w_u32(output + 8, value << 12);
    return 0;
}

sint32 sub_800C2FF4(void)
{
    FUNCTION_MARKER(0x800C2FF4, "SCUS_942.40");
    for (sint32 index = 0; index < 6; ++index)
    {
        if (!r_u32(0x8012FF98 + index * 4))
            return index;
    }
    return -1;
}

sint32 sub_8002F568(void)
{
    FUNCTION_MARKER(0x8002F568u, "SCUS_942.40");
    w_u32(0x8011664C, 0xFFFFFFFF);
    w_u16(0x80115E98, 0xFFFF);
    w_u32(0x80116648, 0);
    w_u32(0x80116650, 0);
    w_u32(0x80116654, 0);
    w_u32(0x80115E80, 0);
    w_u8(0x80116925, 1);
    return 1;
}

sint32 sub_800DEC48(void)
{
    FUNCTION_MARKER(0x800DEC48u, "SCUS_942.40");
    sint32 result = 0;
    if (r_u32(0x8011661Cu))
    {
        result = sub_800DF3B0(0x80116618u);
        w_u32(0x8011661Cu, 0);
    }
    return result;
}

sint32 sub_8008B378(uint32 object)
{
    FUNCTION_MARKER(0x8008B378, "SCUS_942.40");
    return sub_80087FE4(object, 0);
}

sint32 sub_8008B410(uint32 actor)
{
    FUNCTION_MARKER(0x8008B410, "SCUS_942.40");
    return sub_8008A41C(actor);
}

sint32 sub_800C811C(uint32 packet, uint32 colour0, uint32 xy0, uint32 xy1, uint32 colour1)
{
    FUNCTION_MARKER(0x800C811C, "SCUS_942.40");
    w_u32(packet + 8, 0x04000000);
    w_u32(packet + 4, 0);
    w_u32(packet + 12, colour0 | 0x50000000);
    w_u32(packet + 16, xy0);
    w_u32(packet + 24, xy1);
    w_u32(packet + 20, colour1);
    return 0x50000000;
}

sint32 sub_80017244(sint32 name, sint32 output)
{
    FUNCTION_MARKER(0x80017244u, "SCUS_942.40");
    return sub_800DFD64(r_s32(0x801169C8u), name, (uint32)output);
}

sint32 sub_800F74BC(sint16 sequence, sint16 track)
{
    FUNCTION_MARKER(0x800F74BC, "SCUS_942.40");
    return sub_800F7314(sequence, track);
}

sint32 sub_80035638(uint32 actor)
{
    sint32 identity;
    uint32 player;
    FUNCTION_MARKER(0x80035638u, "SCUS_942.40");
    identity = r_s16(actor + 2u);
    player = r_u32(0x801169D4u);
    if ((uint32)identity != player)
        return 0;
    return r_u32(0x8010BC98u) >= 2u;
}

void sub_800CC700(void)
{
    FUNCTION_MARKER(0x800CC700, "SCUS_942.40");
    w_u32(0x801164D0, 0x80131218);
    sub_800CC678(0x80131218, 150);
}

sint32 sub_800C5D68(void)
{
    FUNCTION_MARKER(0x800C5D68, "SCUS_942.40");
    return sub_800C4B1C(-1, 0, 0);
}

sint32 sub_80094DC0(sint32 payload)
{
    FUNCTION_MARKER(0x80094DC0, "SCUS_942.40");
    return sub_800DE5E0(0x80116AE8, payload);
}

sint32 sub_80024604(sint16 identity)
{
    FUNCTION_MARKER(0x80024604u, "SCUS_942.40");
    return sub_800243FC(identity, 1);
}

sint32 sub_800C5D04(uint8 value)
{
    FUNCTION_MARKER(0x800C5D04, "SCUS_942.40");
    sint32 result = value < 128 ? value : 127;
    w_u32(0x80116418, result);
    return result;
}

uint32 sub_800EB5A4(uint32 matrix, uint32 input)
{
    VECTOR translation;
    FUNCTION_MARKER(0x800EB5A4u, "SCUS_942.40");
    translation.vx = r_s32(input);
    translation.vy = r_s32(input + 4u);
    translation.vz = r_s32(input + 8u);
    TransMatrix((MATRIX *)psx_addr(matrix, 32u), &translation);
    return matrix;
}

uint32 sub_80027E2C(void)
{
    FUNCTION_MARKER(0x80027E2Cu, "SCUS_942.40");
    w_u32(0x8010B5D4u, 0u);
    w_u32(0x80115E40u, 0u);
    w_u16(0x80116630u, 0xFFFFu);
    w_u32(0x80116634u, 0u);
    w_u32(0x80116638u, 0u);
    return 0xFFFFFFFFu;
}

sint32 sub_8008A3DC(uint32 actor, uint32 state)
{
    FUNCTION_MARKER(0x8008A3DC, "SCUS_942.40");
    return sub_80089684(actor, state, state + 324);
}

void sub_800F2BC4(void)
{
    FUNCTION_MARKER(0x800F2BC4u, "SCUS_942.40");
    sub_800F2314(0);
}

uint32 sub_800CDB60(void)
{
    FUNCTION_MARKER(0x800CDB60, "SCUS_942.40");
    return sub_800E5000(0);
}

sint32 sub_8006C180(void)
{
    FUNCTION_MARKER(0x8006C180u, "SCUS_942.40");
    return (uint8)sub_800C60B4();
}

sint32 sub_8006F8A0(sint32 actor)
{
    FUNCTION_MARKER(0x8006F8A0u, "SCUS_942.40");
    sub_8006D708(actor);
    return 1;
}

sint32 sub_8008B3F0(uint32 actor)
{
    FUNCTION_MARKER(0x8008B3F0, "SCUS_942.40");
    return sub_80088244(actor);
}

static sint32 sf_actor_animation_mode_values(sint32 actor_address, uint32 input, const uint32 *native_input)
{
    uint32 pose;
    uint32 state;
    uint32 value;
    pose = r_u32((uint32)actor_address + 12u);
    state = r_u32(pose + 416u);
    value = native_input ? *native_input : r_u32(input);
    w_u32(state, value);
    return 1;
}

sint32 sub_8006E0B8(sint32 actor_address, uint32 input)
{
    FUNCTION_MARKER(0x8006E0B8u, "SCUS_942.40");
    return sf_actor_animation_mode_values(actor_address, input, NULL);
}

sint32 sf_actor_animation_mode_native(sint32 actor, const uint32 value[1])
{
    return sf_actor_animation_mode_values(actor, 0, value);
}

sint32 sub_800456AC(sint32 entity)
{
    FUNCTION_MARKER(0x800456AC, "SCUS_942.40");
    if ((uint32)entity == r_u32(0x80116B9C))
        return r_s32(0x80127D60);
    return 0;
}

void sub_800F0B14(uint32 mask, uint32 start, uint32 end)
{
    FUNCTION_MARKER(0x800F0B14, "SCUS_942.40");
    StSetMaskFieldsNative(mask, start, end);
}

void sub_800CD710(uint32 object, uint32 value, uint8 enabled)
{
    FUNCTION_MARKER(0x800CD710, "SCUS_942.40");
    w_u32(object + 4, enabled != 0);
    w_u32(object + 8, value);
}

sint32 sub_8001C9D8(sint32 identity)
{
    FUNCTION_MARKER(0x8001C9D8u, "SCUS_942.40");
    return r_u32(0x801191FCu) == (uint32)identity;
}

void sub_800CD724(uint32 object, uint32 first, uint32 second, uint32 third)
{
    FUNCTION_MARKER(0x800CD724, "SCUS_942.40");
    w_u32(object + 12, first);
    w_u32(object + 16, second);
    w_u32(object + 20, third);
}

uint32 sub_80016AFC(void)
{
    FUNCTION_MARKER(0x80016AFCu, "SCUS_942.40");
    w_u32(0x80130C8Cu, 0x80102AF4u);
    return 0x80102AF4u;
}

sint32 sub_800CB570(uint32 view)
{
    FUNCTION_MARKER(0x800CB570, "SCUS_942.40");
    w_u8(view + 240, 1);
    return 0;
}

uint32 sub_80066F50(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x80066F50, "SCUS_942.40");
    previous = r_u32(0x80115FE4);
    w_u32(0x80115FE4, value);
    return previous;
}

uint32 sub_80066F80(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x80066F80, "SCUS_942.40");
    previous = r_u32(0x80116788);
    w_u32(0x80116788, value);
    return previous;
}

uint32 sub_8008D624(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x8008D624, "SCUS_942.40");
    previous = r_u32(0x80116394);
    w_u32(0x80116394, value);
    return previous;
}

uint32 sub_80090614(uint32 value)
{
    uint32 previous;
    FUNCTION_MARKER(0x80090614, "SCUS_942.40");
    previous = r_u32(0x801163AC);
    w_u32(0x801163AC, value);
    return previous;
}

uint32 sub_8002D2C8(uint32 callback)
{
    uint32 previous;
    FUNCTION_MARKER(0x8002D2C8u, "SCUS_942.40");
    previous = r_u32(0x80115E54);
    w_u32(0x80115E54, callback);
    return previous;
}

uint32 sub_8002D56C(uint32 callback)
{
    uint32 previous;
    FUNCTION_MARKER(0x8002D56Cu, "SCUS_942.40");
    previous = r_u32(0x80115E60);
    w_u32(0x80115E60, callback);
    return previous;
}

void sub_800FDB84(void)
{
    FUNCTION_MARKER(0x800FDB84u, "SCUS_942.40");
    w_u16(0x8012EE54u, 0);
}

void sub_800E9F74(uint32 work)
{
    FUNCTION_MARKER(0x800E9F74, "SCUS_942.40");
    w_u32(0x8012C8A0, work);
}

sint32 sub_80020714(void)
{
    FUNCTION_MARKER(0x80020714u, "SCUS_942.40");
    return r_s32(0x80119194u);
}

sint32 sub_8001C9A0(void)
{
    FUNCTION_MARKER(0x8001C9A0, "SCUS_942.40");
    return r_s32(0x801191F4);
}

void sub_80039708(sint8 value)
{
    FUNCTION_MARKER(0x80039708u, "SCUS_942.40");
    w_u8(0x8010BCBCu, (uint8)value);
}

void sub_8006D37C(void)
{
    FUNCTION_MARKER(0x8006D37Cu, "SCUS_942.40");
    w_u8(0x801167FCu, 0u);
}

void sub_800DE4EC(sint32 a1)
{
    FUNCTION_MARKER(0x800DE4ECu, "SCUS_942.40");
    w_u32(0x801165EC, a1);
}

sint32 sub_800C5D28(void)
{
    FUNCTION_MARKER(0x800C5D28, "SCUS_942.40");
    return r_u8(0x80116418);
}

sint32 sub_80030CB8(void)
{
    FUNCTION_MARKER(0x80030CB8u, "SCUS_942.40");
    return 1;
}

void nullsub_15(void)
{
    FUNCTION_MARKER(0x80062218u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    ;
}

/* Native calls preserve the actual overlay and SDK ownership */
sint32 sub_8013F060(uint32 destination);
void sub_8013E9D0(sint32 value);
uint32 sub_8013EC6C(uint32 source);
sint32 sub_800D7A14(uint32 result);
void sub_800ED284(uint32 source, uint32 sectors);
void sub_800F0704(void);
void sub_800F08D4(uint32 mode, uint32 start_frame, uint32 end_frame, uint32 complete_callback, uint32 limit_callback);
